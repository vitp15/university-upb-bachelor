import json, random
from channels.generic.websocket import AsyncWebsocketConsumer
from channels.db import database_sync_to_async
from django.contrib.auth import get_user_model
from django.urls import reverse
from .models import Game, GamePlayer, GameCard, Card, GameType
from the_game.utils.loby_tracker import lobby_trackers, LobbyTracker

User = get_user_model()

class LobbyConsumer(AsyncWebsocketConsumer):
	async def connect(self):
		self.user_id   = str(self.scope["user"].id)
		game_type_id = self.scope['url_route']['kwargs']['game_type_id']
		self.group_name = "waiting_users" + str(game_type_id)
		self.loby_tracker = lobby_trackers.get(game_type_id)
		if not self.loby_tracker:
			self.loby_tracker = lobby_trackers[game_type_id] = LobbyTracker()

		try:
			self.game_type = await database_sync_to_async(
				lambda: GameType.objects.get(pk=game_type_id)
			)()
		except GameType.DoesNotExist:
			await self.close(code=4003)
			return

		await self.channel_layer.group_add(self.group_name, self.channel_name)
		await self.loby_tracker.add(self.user_id)
		await self.broadcast_count()
		await self.accept()
		await self.check_and_start_game()

	async def disconnect(self, code):
		await self.channel_layer.group_discard(self.group_name, self.channel_name)
		await self.loby_tracker.remove(self.user_id)
		await self.broadcast_count()

	async def broadcast_count(self):
		count = len(await self.loby_tracker.get_active_users())
		await self.channel_layer.group_send(
			self.group_name,
			{"type": "update_count", "count": count}
		)

	async def check_and_start_game(self):
		players = await self.loby_tracker.get_active_users()
		if len(players) == self.game_type.total_players:
			game = await self.create_game(players)
			url  = reverse("game_view", args=[game.id])
			await self.channel_layer.group_send(
				self.group_name,
				{"type": "start_game", "url": url, "players": players}
			)

	@database_sync_to_async
	def create_game(self, players):
		game = Game.objects.create()
		for idx, user_id in enumerate(players, start=1):
			user = User.objects.get(pk=int(user_id))
			GamePlayer.objects.create(game=game, user=user, order=idx)
			if idx == self.game_type.total_players:
				break
		game.curr_player = GamePlayer.objects.get(game=game, order=1).user
		game.save()

		cards = Card.objects.all()
		cards = [card for card in list(cards) if card.rank >= self.game_type.min_rank]
		cards = cards[:len(cards) // self.game_type.total_players * self.game_type.total_players]
		random.shuffle(cards)
		
		for idx, player in enumerate(game.players.all()):
			for card in cards[idx::self.game_type.total_players]:
				GameCard.objects.create(game=game, card=card, owner=player)
		
		return game

	async def update_count(self, event):
		await self.send(text_data=json.dumps({
			"action": "waiting",
			"count": event["count"]
		}))

	async def start_game(self, event):
		await self.send(text_data=json.dumps({
			"action": "start",
			"url": event["url"]
		}))

class GameConsumer(AsyncWebsocketConsumer):
	async def connect(self):
		self.game_id   = self.scope['url_route']['kwargs']['game_id']
		self.group_name = f"game_{self.game_id}"
		await self.channel_layer.group_add(self.group_name, self.channel_name)
		await self.accept()
		# Trimite starea inițială a jocului
		await self.send_game_state()

	async def disconnect(self, code):
		await self.channel_layer.group_discard(self.group_name, self.channel_name)

	async def receive(self, text_data):
		data   = json.loads(text_data)
		action = data.get("action")
		if action == "play":
			await self.handle_play(data)
		elif action == "skip":
			await self.handle_skip()

	@database_sync_to_async
	def do_play(self, user, rank, suit, count):
		game      = Game.objects.get(pk=self.game_id)
		gp        = GamePlayer.objects.get(game=game, user=user)
		card      = Card.objects.get(rank=rank, suit=suit)
		# actualizează curr_card și last_cards_count
		game.curr_card       = card
		game.last_cards_count = count
		# eliberează cărțile
		owned = GameCard.objects.filter(game=game, owner=gp)[:count]
		owned.update(owner=None)
		# stabilește următorul jucător
		players = list(game.players.order_by("order"))
		idx     = players.index(gp)
		next_gp = players[(idx + 1) % len(players)]
		game.curr_player = next_gp
		game.save()
		return game

	async def handle_play(self, data):
		user  = self.scope["user"]
		rank  = data["rank"]
		suit  = data["suit"]
		count = data["count"]
		game = await self.do_play(user, rank, suit, count)
		state = await self.get_state()
		# broadcast tuturor din grupa jocului
		await self.channel_layer.group_send(
			self.group_name,
			{"type": "game_update", "state": state}
		)

	async def handle_skip(self):
		# similar cu do_play, dar fără a elibera cărți
		game = await database_sync_to_async(Game.objects.get)(pk=self.game_id)
		gp   = await database_sync_to_async(GamePlayer.objects.get)(
				game=game, user=self.scope["user"])
		players = list(await database_sync_to_async(lambda: list(game.players.order_by("order")))())
		idx      = players.index(gp)
		next_gp  = players[(idx + 1) % len(players)]
		await database_sync_to_async(lambda: setattr(game, "curr_player", next_gp))()
		await database_sync_to_async(game.save)()
		state = await self.get_state()
		await self.channel_layer.group_send(
			self.group_name,
			{"type": "game_update", "state": state}
		)

	@database_sync_to_async
	def get_state(self):
		game = Game.objects.get(pk=self.game_id)
		players = list(game.players.select_related("user")
						.order_by("order")
						.values_list("user__username", flat=True))
		remaining = game.time_remaining()
		return {
			"players": players,
			"current": game.curr_player.user.username,
			"curr_card": str(game.curr_card) if game.curr_card else None,
			"last_count": game.last_cards_count,
			"remaining": remaining
		}

	async def game_update(self, event):
		await self.send(text_data=json.dumps({
			"action": "update",
			**event["state"]
		}))

	async def send_game_state(self):
		state = await self.get_state()
		await self.send(text_data=json.dumps({
			"action": "init",
			**state
		}))

# class GameConsumer(AsyncWebsocketConsumer):
#     async def connect(self):
#         self.user = self.scope["user"]
#         self.game_id = self.scope['url_route']['kwargs']['game_id']
#         self.room_group_name = f'game_{self.game_id}'

#         # Adaugă utilizatorul în grupul jocului
#         await self.channel_layer.group_add(
#             self.room_group_name,
#             self.channel_name
#         )

#         await self.accept()

#         # Trimite starea actuală a jocului
#         await self.send_game_state()

#     async def disconnect(self, close_code):
#         # Elimină utilizatorul din grup
#         await self.channel_layer.group_discard(
#             self.room_group_name,
#             self.channel_name
#         )

#     async def receive(self, text_data):
#         data = json.loads(text_data)
#         action = data.get('action')

#         if action == 'play_card':
#             await self.handle_play_card(data)
#         elif action == 'start_game':
#             await self.handle_start_game()
#         # Adaugă alte acțiuni după necesitate

#     async def handle_play_card(self, data):
#         card_id = data.get('card_id')
#         count = data.get('count')

#         # Obține instanțele relevante din baza de date
#         game = await database_sync_to_async(Game.objects.get)(id=self.game_id)
#         card = await database_sync_to_async(Card.objects.get)(id=card_id)
#         game_player = await database_sync_to_async(GamePlayer.objects.get)(game=game, user=self.user)

#         # Verifică dacă este rândul jucătorului
#         if game.curr_player != self.user:
#             await self.send(text_data=json.dumps({'error': 'Nu este rândul tău.'}))
#             return

#         # Verifică dacă jucătorul are suficiente cărți
#         owned_cards = await database_sync_to_async(GameCard.objects.filter)(
#             game=game, card=card, owner=game_player
#         )
#         if owned_cards.count() < count:
#             await self.send(text_data=json.dumps({'error': 'Nu ai suficiente cărți.'}))
#             return

#         # Actualizează starea jocului
#         await database_sync_to_async(self.update_game_state)(game, card, count, owned_cards, game_player)

#         # Trimite actualizarea către toți jucătorii
#         await self.channel_layer.group_send(
#             self.room_group_name,
#             {
#                 'type': 'game_update',
#                 'message': f'{self.user.username} a jucat {count} {card}.',
#             }
#         )

#     def update_game_state(self, game, card, count, owned_cards, game_player):
#         # Elimină cărțile jucate
#         owned_cards[:count].update(owner=None)

#         # Actualizează cartea curentă și numărul de cărți
#         game.curr_card = card
#         game.last_cards_count = count

#         # Determină următorul jucător
#         players = list(GamePlayer.objects.filter(game=game).order_by('order'))
#         current_index = players.index(game_player)
#         next_player = players[(current_index + 1) % len(players)]
#         game.curr_player = next_player.user

#         # Actualizează timpul de început al turei
#         game.turn_started_at = timezone.now()

#         game.save()

#     async def handle_start_game(self):
#         # Inițializează jocul și distribuie cărțile
#         # Această funcție trebuie implementată conform logicii jocului tău
#         pass

#     async def game_update(self, event):
#         message = event['message']
#         await self.send(text_data=json.dumps({'message': message}))

#     async def send_game_state(self):
#         # Trimite starea actuală a jocului către client
#         # Această funcție trebuie implementată pentru a trimite informațiile necesare
#         pass

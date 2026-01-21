import uuid
from django.db import models
from django.contrib.auth import get_user_model
from django.utils import timezone

# Create your models here.

# INDEPENDENT USER DATA
# used now: profile image, frame, title, username
# lists: friends, images, frames, titles, messages read/unread, coins(may be more than 1 type), card skins
# settings preferences
#--lobby data, refreshes after match

# GLOBAL CHAT DATA

# FEEDBACKS DATA

class Card(models.Model):
	class Rank(models.IntegerChoices):
		ACE   = 14,  'Ace'
		TWO   = 2,  'Two'
		THREE = 3,  'Three'
		FOUR  = 4,  'Four'
		FIVE  = 5,  'Five'
		SIX   = 6,  'Six'
		SEVEN = 7,  'Seven'
		EIGHT = 8,  'Eight'
		NINE  = 9,  'Nine'
		TEN   = 10, 'Ten'
		JACK  = 11, 'Jack'
		QUEEN = 12, 'Queen'
		KING  = 13, 'King'

	class Suit(models.IntegerChoices):
		DIAMOND = 1, 'Diamond'
		SPADE   = 2, 'Spade'
		HEART   = 3, 'Heart'
		CLUB    = 4, 'Club'

	rank = models.IntegerField(choices=Rank.choices)
	suit = models.IntegerField(choices=Suit.choices)

	class Meta:
		constraints = [
			models.UniqueConstraint(fields=['rank','suit'], name='unique_card_rank_suit'),
		]

	def __str__(self):
		ranks = {
			14: 'Ace', 11: 'Jack', 12: 'Queen', 13: 'King'
		}
		suits = {
			1: 'Diamonds',
			2: 'Spades',
			3: 'Hearts',
			4: 'Clubs'
		}

		rank_name = ranks.get(self.rank, str(self.rank))
		suit_name = suits.get(self.suit, f'Suit {self.suit}')
		return f'{rank_name} of {suit_name}'

class Game(models.Model):
	id = models.UUIDField(primary_key=True, default=uuid.uuid4, editable=False)
	curr_player = models.ForeignKey(get_user_model(), null=True, on_delete=models.SET_NULL, related_name='current_games')
	curr_card = models.ForeignKey(Card, null=True, on_delete=models.SET_NULL)
	last_cards_count = models.IntegerField(default=0)
	created_at = models.DateTimeField(auto_now_add=True)
	updated_at = models.DateTimeField(auto_now=True)

	def __str__(self):
		return f"Game {self.id} ({self.get_status_display()})"

class GamePlayer(models.Model):
	game = models.ForeignKey(Game, on_delete=models.CASCADE, related_name='players')
	user = models.ForeignKey(get_user_model(), on_delete=models.CASCADE, related_name='game_entries')
	order = models.IntegerField()

	class Meta:
		unique_together = ('game', 'user')

class GameCard(models.Model):
	game = models.ForeignKey(Game, on_delete=models.CASCADE, related_name='cards')
	card = models.ForeignKey(Card, on_delete=models.CASCADE, related_name='game_cards')
	owner = models.ForeignKey(GamePlayer, null=True, blank=True, on_delete=models.SET_NULL, related_name='cards')
	
	class Meta:
		unique_together = ('game', 'card', 'owner')

class GameType(models.Model):
	total_players = models.IntegerField(db_default=2)
	min_rank = models.IntegerField(db_default=1) # from 1 to 13
	name = models.CharField(max_length=50, unique=True)

	def __str__(self):
		return self.name

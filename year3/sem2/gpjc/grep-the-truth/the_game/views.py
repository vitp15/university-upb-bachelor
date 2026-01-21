from django.shortcuts import render, get_object_or_404
from django.contrib.auth.decorators import login_required
from .models import Game, GameCard, GameType

# Create your views here.
@login_required
def dashboard(request):
    gametypes = GameType.objects.all()
    return render(request, 'dashboard.html', {'gametypes': gametypes})

@login_required
def game_view(request, game_id):
    game = Game.objects.get(pk=game_id)
    players = game.players.select_related('user').order_by('order')
    my_hand = GameCard.objects.filter(game=game, owner__user=request.user)
    return render(request, 'game_play.html', {
        'game': game,
        'players': players,
        'my_hand': my_hand,
    })

@login_required
def lobby(request):
    gametype_id = request.GET.get("gametype_id")
    gametype = get_object_or_404(GameType, id=gametype_id)
    return render(request, 'lobby.html', {'gametype': gametype})

from django.contrib import admin
from .models import Game, GamePlayer, Card, GameCard, GameType

# Register your models here.

admin.site.register(Game)
admin.site.register(GamePlayer)
admin.site.register(Card)
admin.site.register(GameCard)
admin.site.register(GameType)

# @admin.register(GamePlayer)
# class GamePlayerAdmin(admin.ModelAdmin):
#     list_display = ('game', 'user', 'order')
#     list_filter = ('game', 'user')
#     search_fields = ('user__username',)

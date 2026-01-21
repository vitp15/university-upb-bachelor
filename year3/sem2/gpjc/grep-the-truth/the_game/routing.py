from django.urls import re_path
from . import consumers

websocket_urlpatterns = [
    re_path(r"ws/lobby/(?P<game_type_id>\d+)/$", consumers.LobbyConsumer.as_asgi()),
    re_path(r"ws/game/(?P<game_id>[0-9A-Fa-f\-]+)/$", consumers.GameConsumer.as_asgi()),
]

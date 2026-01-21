from django.urls import path
from django.shortcuts import redirect
from . import views

urlpatterns = [
    path('', lambda request: redirect('dashboard', permanent=True)),
	path('lobby/', views.lobby, name='lobby'),
    path('dashboard/', views.dashboard, name='dashboard'),
    path('game/<uuid:game_id>/', views.game_view, name='game_view'),
]

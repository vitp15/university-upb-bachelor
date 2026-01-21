from collections import defaultdict
from asyncio import Lock

class LobbyTracker:
    def __init__(self):
        self.users = set()
        self.lock = Lock()

    async def add(self, user):
        async with self.lock:
            self.users.add(user)

    async def remove(self, user):
        async with self.lock:
            self.users.discard(user)

    async def get_active_users(self):
        async with self.lock:
            return list(self.users)

lobby_trackers: dict = {}

import unittest
from unittest.mock import MagicMock
from app import models, schemas
from app.routers import rooms

class TestRoomService(unittest.TestCase):

    def setUp(self):
        self.mock_db = MagicMock()

    def test_get_rooms_empty(self):
        """Test retrieving rooms when DB is empty"""
        self.mock_db.query.return_value.all.return_value = []

        result = rooms.list_rooms(db=self.mock_db)
        
        self.assertEqual(result, [])
        self.mock_db.query.assert_called()

    def test_get_rooms_with_data(self):
        """Test retrieving rooms with data"""
        room1 = models.Room(id=1, name="Sala 1", capacity=30, building="A", has_projector=True)
        room2 = models.Room(id=2, name="Sala 2", capacity=50, building="B", has_whiteboard=True)
        
        self.mock_db.query.return_value.all.return_value = [room1, room2]

        result = rooms.list_rooms(db=self.mock_db)
        
        self.assertEqual(len(result), 2)
        self.assertEqual(result[0].name, "Sala 1")
        self.assertEqual(result[1].building, "B")

    def test_create_room_logic(self):
        """Test creation logic"""
        room_data = schemas.RoomCreate(name="Lab 1", capacity=15, building="C", facilities="PC")
        
        mock_user = MagicMock()
        mock_user.username = "admin_user"
        mock_user.roles = ["admin"]

        self.mock_db.query.return_value.filter.return_value.first.return_value = None

        rooms.create_room(
            room=room_data, 
            db=self.mock_db, 
            current_user=mock_user
        )

        self.mock_db.add.assert_called_once()
        args, _ = self.mock_db.add.call_args
        added_room = args[0]
        
        self.assertIsInstance(added_room, models.Room)
        self.assertEqual(added_room.name, "Lab 1")
        self.assertEqual(added_room.capacity, 15)
        
        self.mock_db.commit.assert_called_once()
        self.mock_db.refresh.assert_called_once() 

if __name__ == '__main__':
    unittest.main()

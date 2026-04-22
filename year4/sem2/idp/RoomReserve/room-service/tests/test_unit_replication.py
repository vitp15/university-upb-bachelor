import unittest
from unittest.mock import MagicMock, patch
from app import models, schemas
from app.routers import reservations
from datetime import datetime

class TestReplicationUnit(unittest.TestCase):
    
    def setUp(self):
        self.mock_db = MagicMock()
        self.mock_user = MagicMock()
        self.mock_user.username = "test_user"
        self.mock_user.roles = ["admin"]

    @patch("requests.post")
    def test_create_reservation_acquires_lock(self, mock_notify):
        """
        Verify that creating a reservation acquires a row lock.
        """
        # Data
        res_data = schemas.ReservationCreate(
            room_id=101,
            start_time=datetime(2025, 1, 1, 10, 0),
            end_time=datetime(2025, 1, 1, 12, 0),
            purpose="Replication Test"
        )

        mock_query_room = self.mock_db.query.return_value
        mock_filter_room = mock_query_room.filter.return_value
        mock_lock = mock_filter_room.with_for_update.return_value
        s
        mock_room = models.Room(id=101, name="Locked Room")
        mock_lock.first.return_value = mock_room


        def query_side_effect(model):
            if model == models.Room:
                return mock_query_room
            elif model == models.Reservation:
                mock_query_res = MagicMock()
                mock_query_res.filter.return_value.first.return_value = None # No conflict
                return mock_query_res
            return MagicMock()
        
        self.mock_db.query.side_effect = query_side_effect

        reservations.create_reservation(
            reservation=res_data,
            current_user=self.mock_user,
            db=self.mock_db
        )

        mock_filter_room.with_for_update.assert_called_once()
        
        self.mock_db.add.assert_called()
        self.mock_db.commit.assert_called()

        mock_notify.assert_called_once()
        args, kwargs = mock_notify.call_args
        self.assertIn("notification-service", args[0])
        self.assertIn("Reservation created", kwargs['json']['message'])

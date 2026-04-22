from pydantic import BaseModel
from datetime import datetime
from typing import Optional,List

class RoomBase(BaseModel):
    name: str
    capacity: int
    building: str
    has_projector: bool = False
    has_whiteboard: bool = False
    is_lab: bool = False


class RoomCreate(RoomBase):
    pass

class RoomOut(RoomBase):
    id: int

    class Config:
        orm_mode = True



class ReservationBase(BaseModel):
    room_id: int
    start_time: datetime
    end_time: datetime
    purpose: Optional[str] = None

class ReservationCreate(ReservationBase):
    pass 

class ReservationOut(ReservationBase):
    id: int
    user_id: str
    status: str
    created_at: datetime

    class Config:
        orm_mode = True 

class ReservationStatusUpdate(BaseModel):
    status: str
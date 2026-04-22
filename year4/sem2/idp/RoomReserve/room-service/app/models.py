from sqlalchemy import Column , Integer , String , Boolean , DateTime , ForeignKey
from sqlalchemy.orm import relationship
from .database import Base
import datetime

class Room(Base):
    __tablename__ = "rooms" 

    id = Column(Integer,primary_key=True, index=True)
    name = Column(String(100),unique=True, index = True, nullable=False)
    capacity = Column(Integer, nullable= False)
    building = Column(String(100),nullable=False)
    has_projector = Column(Boolean,default = False)
    has_whiteboard = Column(Boolean, default=False)
    is_lab = Column(Boolean,default=False)

    reservations = relationship("Reservation", back_populates="room")

class Reservation(Base):
    __tablename__ = "reservations" 

    id = Column(Integer, primary_key=True, index=True)
    room_id = Column(Integer, ForeignKey("rooms.id"), nullable=False)
    user_id = Column(String(100), nullable=False)
    start_time = Column(DateTime, nullable=False)
    end_time = Column(DateTime, nullable=False)
    status = Column(String(20), default="pending")
    purpose = Column(String(255), nullable=True)
    created_at = Column(DateTime, default=datetime.datetime.utcnow)

    #legatura inapoi spre Room
    room = relationship("Room", back_populates="reservations")
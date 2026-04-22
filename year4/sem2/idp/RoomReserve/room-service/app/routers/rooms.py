from typing import List

from fastapi import APIRouter, Depends, HTTPException
from sqlalchemy.orm import Session

from .. import models, schemas
from ..database import get_db
from ..auth import CurrentUser, get_current_user, require_role

router = APIRouter(
    prefix="/rooms",
    tags=["rooms"],
)


@router.get("/", response_model=List[schemas.RoomOut])
def list_rooms(
    db: Session = Depends(get_db),
    # current_user: CurrentUser = Depends(get_current_user),
):
    """
    Returneaza lista tuturor salilor.
    In acest moment endpoint-ul este public.
    """
    return db.query(models.Room).all()


@router.get("/{room_id}", response_model=schemas.RoomOut)
def get_room(room_id: int, db: Session = Depends(get_db)):
    """
    Returneaza detalii despre o singura sala.
    """
    room = db.query(models.Room).get(room_id)
    if not room:
        raise HTTPException(status_code=404, detail="Room not found")
    return room


@router.post("/", response_model=schemas.RoomOut, status_code=201)
def create_room(
    room: schemas.RoomCreate,
    db: Session = Depends(get_db),
    current_user: CurrentUser = Depends(require_role("admin")),
):
    """
    Creeaza o sala noua.
    Doar utilizatorii cu rol 'admin' au voie.
    """
    existing = (
        db.query(models.Room)
        .filter(models.Room.name == room.name)
        .first()
    )
    if existing:
        raise HTTPException(
            status_code=400,
            detail="Room with this name already exists",
        )

    db_room = models.Room(
        name=room.name,
        capacity=room.capacity,
        building=room.building,
        has_projector=room.has_projector,
        has_whiteboard=room.has_whiteboard,
        is_lab=room.is_lab,
    )
    db.add(db_room)
    db.commit()
    db.refresh(db_room)
    return db_room


@router.delete("/{room_id}", status_code=204)
def delete_room(
    room_id: int,
    db: Session = Depends(get_db),
    current_user: CurrentUser = Depends(require_role("admin")),
):
    """
    Șterge o sală.
    Doar admin are voie să șteargă.
    """
    room = db.query(models.Room).get(room_id)
    if not room:
        raise HTTPException(status_code=404, detail="Room not found")

    db.delete(room)
    db.commit()
    return

from typing import List

from fastapi import APIRouter, Depends, HTTPException
from sqlalchemy.orm import Session

from .. import models, schemas
from ..database import get_db
from ..auth import CurrentUser, get_current_user, require_role 

router = APIRouter(
    prefix="/reservations",
    tags=["reservations"],
)


@router.post("/", response_model=schemas.ReservationOut)
def create_reservation(
    reservation: schemas.ReservationCreate,
    current_user: CurrentUser = Depends(require_role("admin")),
    db: Session = Depends(get_db),
):
    """
    Creeaza o rezervare noua pentru userul curent.
    Reguli:
      - start_time < end_time
      - fara suprapuneri pentru aceeasi sala (pending/approved)
    """
    if reservation.start_time >= reservation.end_time:
        raise HTTPException(
            status_code=400,
            detail="start_time must be before end_time",
        )

    room = (
        db.query(models.Room)
        .filter(models.Room.id == reservation.room_id)
        .with_for_update()
        .first()
    )
    if not room:
        raise HTTPException(status_code=404, detail="Room not found")

    conflict = (
        db.query(models.Reservation)
        .filter(
            models.Reservation.room_id == reservation.room_id,
            models.Reservation.status.in_(["pending", "approved"]),
            models.Reservation.start_time < reservation.end_time,
            models.Reservation.end_time > reservation.start_time,
        )
        .first()
    )

    if conflict:
        raise HTTPException(
            status_code=400,
            detail="Room already booked for this interval",
        )

    db_res = models.Reservation(
        room_id=reservation.room_id,
        user_id=current_user.username,
        start_time=reservation.start_time,
        end_time=reservation.end_time,
        purpose=reservation.purpose,
        status="pending",
    )
    db.add(db_res)
    db.commit()
    db.refresh(db_res)

    try:
        import requests
        requests.post(
            "http://notification-service:8000/internal",
            json={
                "user_id": current_user.username,
                "message": f"Reservation created for Room {reservation.room_id} from {reservation.start_time} to {reservation.end_time}."
            },
            timeout=2
        )
    except Exception as e:
        print(f"Failed to send notification: {e}")

    return db_res


@router.get("/my", response_model=List[schemas.ReservationOut])
def get_my_reservations(
    current_user: CurrentUser = Depends(get_current_user),
    db: Session = Depends(get_db),
):
    """
    Intoarce toate rezervarile userului curent.
    """
    return (
        db.query(models.Reservation)
        .filter(models.Reservation.user_id == current_user.username)
        .order_by(models.Reservation.start_time.desc())
        .all()
    )


@router.get("/", response_model=List[schemas.ReservationOut])
def list_all_reservations(
    current_user: CurrentUser = Depends(require_role("admin")),
    db: Session = Depends(get_db),
):
    """
    Lista tuturor rezervarilor - doar pentru admin.
    """
    return (
        db.query(models.Reservation)
        .order_by(models.Reservation.start_time.desc())
        .all()
    )


@router.patch("/{reservation_id}", response_model=schemas.ReservationOut)
def update_reservation_status(
    reservation_id: int,
    data: schemas.ReservationStatusUpdate,
    current_user: CurrentUser = Depends(require_role("admin")),
    db: Session = Depends(get_db),
):
    """
    Admin poate schimba statusul unei rezervari: pending -> approved/denied.
    """
    res = db.query(models.Reservation).get(reservation_id)
    if not res:
        raise HTTPException(status_code=404, detail="Reservation not found")

    res.status = data.status
    db.commit()
    db.refresh(res)
    
    try:
        import requests
        requests.post(
            "http://notification-service:8000/internal",
            json={
                "user_id": res.user_id,
                "message": f"Your reservation {reservation_id} status changed to {data.status}."
            },
            timeout=2
        )
    except Exception as e:
        print(f"Failed to send notification: {e}")

    return res


@router.delete("/{reservation_id}", status_code=204)
def delete_reservation(
    reservation_id: int,
    db: Session = Depends(get_db),
    current_user: CurrentUser = Depends(get_current_user),
):
    """
    - admin poate sterge orice rezervare
    - un user normal poate sterge doar propriile rezervari
    """
    res = db.query(models.Reservation).get(reservation_id)
    if not res:
        raise HTTPException(status_code=404, detail="Reservation not found")

    if "admin" not in current_user.roles and res.user_id != current_user.username:
        raise HTTPException(
            status_code=403,
            detail="Not allowed to delete this reservation",
        )

    user_to_notify = res.user_id
    db.delete(res)
    db.commit()

    try:
        import requests
        requests.post(
            "http://notification-service:8000/internal",
            json={
                "user_id": user_to_notify,
                "message": f"Reservation {reservation_id} was cancelled."
            },
            timeout=2
        )
    except Exception as e:
        print(f"Failed to send notification: {e}")

    return

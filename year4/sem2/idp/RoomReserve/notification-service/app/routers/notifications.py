from typing import List
from fastapi import APIRouter, Depends
from sqlalchemy.orm import Session
from .. import models, schemas
from ..database import get_db
from ..auth import CurrentUser, get_current_user

router = APIRouter(
    prefix="",
    tags=["notifications"],
)

@router.post("/internal", response_model=schemas.NotificationRead, status_code=201)
def create_notification_internal(
    notification: schemas.NotificationCreate,
    db: Session = Depends(get_db),
):
    """
    Internal Endpoint used by other services (Room Service) to post events.
    No auth required for simplicity in this demo environment (internal network).
    """
    db_notif = models.Notification(
        user_id=notification.user_id,
        message=notification.message,
    )
    db.add(db_notif)
    db.commit()
    db.refresh(db_notif)
    return db_notif

@router.get("/", response_model=List[schemas.NotificationRead])
def get_my_notifications(
    db: Session = Depends(get_db),
    current_user: CurrentUser = Depends(get_current_user),
):
    """
    Get notifications for the logged-in user.
    """
    return (
        db.query(models.Notification)
        .filter(models.Notification.user_id == current_user.username)
        .order_by(models.Notification.created_at.desc())
        .all()
    )

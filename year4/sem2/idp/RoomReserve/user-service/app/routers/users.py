from fastapi import APIRouter, Depends, HTTPException, Header
from sqlalchemy.orm import Session

from .. import models, schemas
from ..database import get_db
from ..auth import CurrentUser, get_current_user, require_role

router = APIRouter(
    prefix="/profiles",
    tags=["profiles"],
)


@router.post("/", response_model=schemas.UserProfileRead)
def create_profile(
    profile: schemas.UserProfileCreate,
    db: Session = Depends(get_db),
    current_user: CurrentUser = Depends(get_current_user),
):
    """
    Creeaza un profil nou de utilizator.
    Verifica daca exista deja username sau keycloak_id duplicat.
    """
    existing = (
        db.query(models.UserProfile)
        .filter(
            (models.UserProfile.username == profile.username)
            | (models.UserProfile.keycloak_id == profile.keycloak_id)
        )
        .first()
    )
    if existing:
        raise HTTPException(
            status_code=400,
            detail="User with this username or keycloak_id already exists",
        )

    db_profile = models.UserProfile(
        username=profile.username,
        full_name=profile.full_name,
        role=profile.role,
        keycloak_id=profile.keycloak_id,
    )
    db.add(db_profile)
    db.commit()
    db.refresh(db_profile)
    return db_profile


@router.get("/", response_model=list[schemas.UserProfileRead])
def list_profiles(db: Session = Depends(get_db)):
    """
    Returneaza lista tuturor profilurilor.
    """
    return db.query(models.UserProfile).all()


@router.get("/me", response_model=schemas.UserProfileRead)
def get_my_profile(
    db: Session = Depends(get_db),
    current_user: CurrentUser = Depends(get_current_user),
):
    """
    Returneaza profilul utilizatorului curent, pe baza token-ului Keycloak.
    """
    profile = (
        db.query(models.UserProfile)
        .filter(models.UserProfile.keycloak_id == current_user.sub)
        .first()
    )

    if not profile:
        existing_by_name = (
            db.query(models.UserProfile)
            .filter(models.UserProfile.username == current_user.username)
            .first()
        )
        
        if existing_by_name:
            existing_by_name.keycloak_id = current_user.sub
            existing_by_name.full_name = current_user.full_name or current_user.username
            db.commit()
            db.refresh(existing_by_name)
            return existing_by_name

        role = "student"
        if "admin" in current_user.roles or "realm-admin" in current_user.roles:
            role = "admin"
            

        full_name = current_user.full_name or current_user.username
        
        profile = models.UserProfile(
            username=current_user.username,
            full_name=full_name,
            role=role,
            keycloak_id=current_user.sub,
        )
        db.add(profile)
        try:
            db.commit()
            db.refresh(profile)
        except Exception as e:
            db.rollback()
            profile = (
                db.query(models.UserProfile)
                .filter(models.UserProfile.keycloak_id == current_user.sub)
                .first()
            )
            if not profile:
                raise HTTPException(status_code=500, detail=f"Failed to create profile: {str(e)}")

    return profile


@router.get("/id/{user_id}", response_model=schemas.UserProfileRead)
def get_profile(user_id: int, db: Session = Depends(get_db)):
    """
    Returneaza un profil dupa id numeric.
    """
    profile = db.query(models.UserProfile).get(user_id)
    if not profile:
        raise HTTPException(status_code=404, detail="Profile not found")
    return profile


@router.patch("/id/{user_id}", response_model=schemas.UserProfileRead)
def update_profile(
    user_id: int,
    data: schemas.UserProfileUpdate,
    db: Session = Depends(get_db),
):
    """
    Actualizeaza partial un profil (full_name / role).
    """
    profile = db.query(models.UserProfile).get(user_id)
    if not profile:
        raise HTTPException(status_code=404, detail="Profile not found")

    if data.full_name is not None:
        profile.full_name = data.full_name
    if data.role is not None:
        profile.role = data.role

    db.commit()
    db.refresh(profile)
    return profile

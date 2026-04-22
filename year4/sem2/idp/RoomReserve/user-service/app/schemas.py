from pydantic import BaseModel


class UserProfileBase(BaseModel):
    username: str
    full_name: str
    role: str


class UserProfileCreate(UserProfileBase):
    keycloak_id: str


class UserProfileRead(UserProfileBase):
    id: int
    keycloak_id: str

    class Config:
        from_attributes = True 


class UserProfileUpdate(BaseModel):
    full_name: str | None = None
    role: str | None = None

    class Config:
        from_attributes = True

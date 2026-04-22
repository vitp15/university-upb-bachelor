from fastapi import FastAPI, HTTPException
from pydantic import BaseModel
import httpx
import os

app = FastAPI(
    title="Auth Service (Keycloak Wrapper)",
    root_path="/api/auth"
)

KEYCLOAK_URL = os.environ.get("KEYCLOAK_URL", "http://keycloak:8080")
REALM = os.environ.get("KEYCLOAK_REALM", "roomreserve")
CLIENT_ID = os.environ.get("KEYCLOAK_CLIENT_ID", "roomreserve-backend")
CLIENT_SECRET = os.environ.get("KEYCLOAK_CLIENT_SECRET", "secret123")

class LoginRequest(BaseModel):
    username: str
    password: str

@app.post("/login")
async def login(credentials: LoginRequest):
    token_url = f"{KEYCLOAK_URL}/realms/{REALM}/protocol/openid-connect/token"
    
    payload = {
        "client_id": CLIENT_ID,
        "client_secret": CLIENT_SECRET,
        "grant_type": "password",
        "username": credentials.username,
        "password": credentials.password
    }
    
    headers = {
        "Content-Type": "application/x-www-form-urlencoded"
    }
    
    async with httpx.AsyncClient() as client:
        try:
            response = await client.post(token_url, data=payload, headers=headers)
        except Exception as e:
            raise HTTPException(status_code=500, detail=str(e))
            
        if response.status_code != 200:
            raise HTTPException(status_code=401, detail="Invalid username or password")
            
        return response.json()

@app.get("/health")
def health_check():
    return {"status": "ok"}

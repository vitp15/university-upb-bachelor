import os
from typing import List
from functools import lru_cache

import requests
from fastapi import Depends, HTTPException, status
from fastapi.security import HTTPAuthorizationCredentials, HTTPBearer
from pydantic import BaseModel
import jwt
from jwt import PyJWTError

# Configuration from environment variables
KEYCLOAK_URL = os.getenv("KEYCLOAK_URL", "http://localhost:8080")
KEYCLOAK_REALM = os.getenv("KEYCLOAK_REALM", "roomreserve")
KEYCLOAK_CLIENT_ID = os.getenv("KEYCLOAK_CLIENT_ID", "roomreserve-backend")
KEYCLOAK_CLIENT_SECRET = os.getenv("KEYCLOAK_CLIENT_SECRET", "7LdyTMiFDQSNz9tXCUxlCJgRRx3nm0er")

class CurrentUser(BaseModel):
    username: str
    sub: str  # User ID from Keycloak
    roles: List[str]
    full_name: str = None

security = HTTPBearer(auto_error=False)

@lru_cache(maxsize=1)
def get_keycloak_jwks():
    """
    Get all public keys from Keycloak JWKS endpoint.
    Uses caching to avoid frequent requests.
    """
    try:
        url = f"{KEYCLOAK_URL}/realms/{KEYCLOAK_REALM}/protocol/openid-connect/certs"
        response = requests.get(url, timeout=5)
        response.raise_for_status()
        return response.json()
    except Exception as e:
        print(f"Error fetching Keycloak JWKS: {e}")
        raise HTTPException(
            status_code=status.HTTP_503_SERVICE_UNAVAILABLE,
            detail="Cannot verify tokens - authentication service unavailable"
        )

def verify_token(token: str) -> dict:
    """
    Verify JWT token using Keycloak's public key.
    """
    try:
        # Get Key ID from token header
        unverified_header = jwt.get_unverified_header(token)
        kid = unverified_header.get("kid")
        
        jwks = get_keycloak_jwks()
        
        # Find the key with matching kid
        public_key = None
        for key in jwks.get("keys", []):
            if key.get("kid") == kid:
                public_key = jwt.algorithms.RSAAlgorithm.from_jwk(key)
                break
                
        if not public_key:
            print(f"Warning: Could not find key with kid {kid}, trying first RS256 key")
            for key in jwks.get("keys", []):
                if key.get("alg") == "RS256":
                     public_key = jwt.algorithms.RSAAlgorithm.from_jwk(key)
                     break

        if not public_key:
             raise Exception("Public key not found in JWKS")

        # Decode and verify the token
        payload = jwt.decode(
            token,
            public_key,
            algorithms=["RS256"],
            audience="account",
            options={"verify_aud": False}
        )
        return payload
    except PyJWTError as e:
        print(f"JWT validation failed: {e}")
        raise HTTPException(
            status_code=status.HTTP_401_UNAUTHORIZED,
            detail=f"Invalid token: {str(e)}"
        )
    except Exception as e:
        print(f"Token verification error: {e}")
        raise HTTPException(
            status_code=status.HTTP_401_UNAUTHORIZED,
            detail="Token verification failed"
        )

def get_current_user(
    credentials: HTTPAuthorizationCredentials = Depends(security),
) -> CurrentUser:
    if credentials is None or credentials.scheme.lower() != "bearer":
        raise HTTPException(
            status_code=status.HTTP_401_UNAUTHORIZED,
            detail="Missing bearer token",
        )

    token = credentials.credentials
    
    # Verify token with JWT
    data = verify_token(token)

    username = data.get("preferred_username") or data.get("username") or data.get("sub")
    if not username:
        raise HTTPException(
            status_code=status.HTTP_401_UNAUTHORIZED,
            detail="Token payload missing username",
        )

    # Extract full name
    full_name = data.get("name")
    if not full_name:
        given_name = data.get("given_name", "")
        family_name = data.get("family_name", "")
        if given_name or family_name:
            full_name = f"{given_name} {family_name}".strip()
        else:
            full_name = username

    # Extract roles from realm_access and client roles
    roles = []
    
    # Realm roles
    realm_roles = data.get("realm_access", {}).get("roles", [])
    if isinstance(realm_roles, list):
        roles.extend(realm_roles)
    
    # Client roles
    resource_access = data.get("resource_access", {})
    if KEYCLOAK_CLIENT_ID in resource_access:
        client_roles = resource_access[KEYCLOAK_CLIENT_ID].get("roles", [])
        if isinstance(client_roles, list):
            roles.extend(client_roles)

    return CurrentUser(
        username=username, 
        sub=data.get("sub"), 
        roles=roles,
        full_name=full_name
    )

def require_role(role: str):
    def dependency(user: CurrentUser = Depends(get_current_user)) -> CurrentUser:
        if role not in user.roles:
            raise HTTPException(
                status_code=status.HTTP_403_FORBIDDEN,
                detail=f"Not enough permissions, required role '{role}'",
            )
        return user
    return dependency


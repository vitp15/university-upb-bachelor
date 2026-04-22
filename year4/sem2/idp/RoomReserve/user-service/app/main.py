from fastapi import FastAPI
from fastapi.middleware.cors import CORSMiddleware

from .database import Base, engine
from .routers import users

Base.metadata.create_all(bind=engine)

import os
root_path = os.getenv("ROOT_PATH", "")
app = FastAPI(title="User Profile Service", root_path=root_path)

from prometheus_fastapi_instrumentator import Instrumentator

Instrumentator().instrument(app).expose(app)


app.add_middleware(
    CORSMiddleware,
    allow_origins=["*"],
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)

app.include_router(users.router)


@app.get("/")
def read_root():
    return {"message": "UserProfile Service is up!"}

from fastapi import FastAPI
from fastapi.middleware.cors import CORSMiddleware

from .database import Base, engine
from . import models
from .routers import rooms, reservations

Base.metadata.create_all(bind=engine)

import os
root_path = os.getenv("ROOT_PATH", "")
app = FastAPI(title="Room Reservation Service", root_path=root_path)

from prometheus_fastapi_instrumentator import Instrumentator

Instrumentator().instrument(app).expose(app)


app.add_middleware(
    CORSMiddleware,
    allow_origins=["*"],
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)

app.include_router(rooms.router)
app.include_router(reservations.router)


@app.get("/")
def read_root():
    return {"message": "RoomReservation Service is up!"}

from fastapi import FastAPI
from .database import engine, Base
from .routers import notifications

# Create tables
Base.metadata.create_all(bind=engine)

import os
root_path = os.getenv("ROOT_PATH", "")
app = FastAPI(title="Notification Service", root_path=root_path)

from prometheus_fastapi_instrumentator import Instrumentator
Instrumentator().instrument(app).expose(app)

app.include_router(notifications.router)

@app.get("/health")
def health_check():
    return {"status": "healthy"}

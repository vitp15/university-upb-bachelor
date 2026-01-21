### for venv:
- python3 -m venv venv
- source venv/bin/activate
- pip install -r requirements.txt (without venv also)

### for redis server (you need to have redis server started to handle the game logic *(comunicating between users)*, it it running on backend on redis server):
- `sudo apt install redis` install redis server
- `systemctl start redis` start redis server

### Pentru rulare:
- `uvicorn grep_the_truth.asgi:application --host 0.0.0.0 --port 8000`: Asta se foloseste si pe server in productie

### manage.py options:
- `runserver` run the server default on localhost:8000
- `makemigrations` make migrations (momentarily i understand it as updating the database structure)
- `migrate` apply the migrations to the database (create the tables)

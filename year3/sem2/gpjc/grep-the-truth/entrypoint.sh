#!/bin/sh
# entrypoint.sh
set -e

echo "Running migrations..."
python manage.py migrate --noinput

echo "Collecting static files..."
python manage.py collectstatic --noinput

# Preia comanda principală (Gunicorn) din CMD
exec "$@"

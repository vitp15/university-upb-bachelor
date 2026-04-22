# RoomReserve - Documentatie Backend

Sistem de backend pentru aplicatia RoomReserve, bazat pe microservicii si orchestrat cu Docker Swarm.

---

## Arhitectura Sistemului

Sistemul este compus din urmatoarele entitati:

1. **API Gateway (Nginx):** Punctul unic de intrare. Ruteaza cererile catre serviciile interne si serveste documentatia Swagger.
2. **Auth Service:** Un wrapper peste Keycloak care faciliteaza login-ul si eliberarea token-urilor JWT.
3. **Room Service:** Gestioneaza camerele si rezervarile. (Setat la 2 replici pentru disponibilitate).
4. **User Service:** Gestioneaza profilurile utilizatorilor.
5. **Notification Service:** Sistem pentru trimiterea notificarilor (simulat).
6. **Keycloak:** Identity Provider-ul care asigura securitatea bazata pe roluri (RBAC).
7. **Monitorizare (Prometheus & Grafana):** Colecteaza si afiseaza metrici de performanta.
8. **Management (Portainer & Adminer):** Interfete vizuale pentru containere si baza de date.

---

## Instructiuni de Pornire

Daca este prima data cand rulezi pe acest sistem, asigura-te ca Docker Swarm este activ:

```bash
# Initializare Swarm
docker swarm init --advertise-addr 127.0.0.1

# Construirea imaginilor
docker compose -f stack.yml build

# Pornirea intregului sistem
docker stack deploy -c stack.yml roomreserve
```

Pentru a opri sistemul: `docker stack rm roomreserve`

---

## Link-uri Utile si Acces Servicii

| Serviciu | URL | Descriere |
| :--- | :--- | :--- |
| **Camere API** | [http://127.0.0.1/api/rooms/docs](http://127.0.0.1/api/rooms/docs) | Testare Business Logic (Swagger) |
| **Profiluri API** | [http://127.0.0.1/api/profiles/docs](http://127.0.0.1/api/profiles/docs) | Gestionare date utilizatori |
| **Auth API** | [http://127.0.0.1/api/auth/docs](http://127.0.0.1/api/auth/docs) | Login si obtinere Token |
| **Portainer** | [http://127.0.0.1:9000](http://127.0.0.1:9000) | Management Containere si Replici |
| **Grafana** | [http://127.0.0.1:3000](http://127.0.0.1:3000) | Monitorizare performanta |
| **Adminer** | [http://127.0.0.1:8080](http://127.0.0.1:8080) | Vizualizare Baze de Date SQL |
| **Keycloak** | [http://127.0.0.1:8082](http://127.0.0.1:8082) | Admin Consola Securitate |

---

## Date de Autentificare

### Utilizatori Aplicatie (Swagger/Login)
* **Admin:** `admin` / `admin123` (Drepturi de scriere/admin)
* **User:** `user` / `user123` (Drepturi de citire)

### Administrare Infrastructura
* **Adminer (DB):** Server: `rooms-db`, User: `root`, Parola: `root`
* **Grafana:** `admin` / `admin`
* **Portainer:** Se creeaza la prima accesare (minim 12 caractere)
* **Keycloak Admin:** `admin` / `admin`

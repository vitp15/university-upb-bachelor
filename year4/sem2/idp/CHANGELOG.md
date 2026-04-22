# Changelog

Acest fișier documentează toate modificările notabile făcute proiectului **RoomReserve**.


## [1.0.0] - 2026-04-15

### Added
- **Arhitectura de bază a microserviciilor.** S-au implementat containerele izolate pentru un management clar și descentralizat:
  - `room-service` - pentru manipularea sălilor și rezervărilor,microserviciu care se ocupă de „business logic” (*contribuție Andra*).
  - `user-service` - pentru gestionarea profilurilor utilizatorilor și interacțiunea cu o parte din baza de date. (*contribuție Vadim*).
- **Integrarea API Gateway (Nginx).** Expunerea către client-side s-a securizat și centralizat printr-un API Gateway funcțional pe portul `80` care rutează strict către microserviciile interioare (*contribuție Andra*).
- **Sistem de Baze de Date și Utilitare.** S-a introdus un serviciu izolat de tip `mysql:8.0` cu mapare a datelor și pre-configurare prin fișiere `init.sql`. (*contribuție Vadim*).
- **Observabilitate și Monitorizare.** A fost creat un ecosistem bazat pe `Prometheus` (pe portul `9090`) și `Grafana` (port `3000`) importându-se dashboard-uri gata făcute în format JSON (*contribuție Vadim*).
- **Teste Unitare.** Implementarea primelor teste automatizate folosind framework-ul `unittest` la nivel de `room-service` și simularea concurenței pentru *race-conditions* în rezervări (*contribuție Vadim + Andra*).

## [0.1.0] - 2026-04-10

### Added
- Definirea rețelelor și a containerelor în fișierul principal de configurare Docker (`stack.yml`) pentru a lega serviciile între ele (*contribuție Vadim*).
- Crearea structurii inițiale de foldere pentru codul Python, incluzând rutele de API și modelele pentru baza de date (*contribuție Andra*).

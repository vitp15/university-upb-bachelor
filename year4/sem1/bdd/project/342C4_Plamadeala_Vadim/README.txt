Am utilizat acest docker pentru a porni baza de date:

-- docker-compose.yaml --
version: "3.9"

services:
  oracle-db:
    image: container-registry.oracle.com/database/express:latest
    container_name: my-oracle-db
    ports:
      - "1521:1521"
      - "5500:5500"
    environment:
      ORACLE_PWD: "password"
    volumes:
      - oracle_data:/opt/oracle/oradata

volumes:
  oracle_data:

Dupa care am creat un utilizator asa:

docker exec -it my-oracle-db sqlplus sys/password as sysdba

CREATE USER student IDENTIFIED BY student;
GRANT CONNECT, RESOURCE, DBA TO student;
GRANT CREATE SESSION TO student;
GRANT UNLIMITED TABLESPACE TO student;
EXIT;

Urmatorul pas ar fi executarea scripturilor pentru crearea bazei procedurilor si completarea lor cu date in felul urmator:
cat db_create.sql | docker exec -i my-oracle-db sqlplus student/student@//localhost:1521/XE
cat db_procedures.sql | docker exec -i my-oracle-db sqlplus student/student@//localhost:1521/XE
cat db_sample_data.sql | docker exec -i my-oracle-db sqlplus student/student@//localhost:1521/XE

Acum baza de date e gata de utilizat
(scripturile pot fi rerulate vor sterge ce tine de ele si crea din nou)

Pentru a rula aplicatia aveti nevoie de python eu am rulat in enviroment separat (venv)
si instalati cu pip oracledb, iar tkinter cu apt pentru python: apt-get install python3.12-tk

aplicatia se ruleaza cu python app.py

e destul de intuitiv tot ce e acolo rapoartele sunt in ultimul tab

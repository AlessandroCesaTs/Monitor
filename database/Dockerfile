FROM postgres:latest

COPY seed.sql /docker-entrypoint-initdb.d/

ENV POSTGRES_USER=postgres
ENV POSTGRES_PASSWORD=postgres_pass
ENV POSTGRES_DB=monitordb

EXPOSE 5432:5432

VOLUME ["/var/lib/postgresql"]

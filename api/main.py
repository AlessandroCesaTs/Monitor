import logging
from datetime import datetime
from typing import Annotated

from fastapi import FastAPI, Depends
from pydantic import BaseModel
import psycopg


class Reading(BaseModel):
    sensor_id: str
    reading: float
    timestamp: int = 0


def get_connection():
    with psycopg.connect(
            "dbname='monitordb' user='postgres' host='localhost' port='5432' password='postgres_pass'"
    ) as conn:
        yield conn


Conn = Annotated[psycopg.Connection, Depends(get_connection)]


app = FastAPI()

logger = logging.getLogger(__name__)


@app.post("/")
async def get_reading(conn: Conn, reading: Reading) -> Reading:
    logger.info('Data received')
    write_reading(conn=conn, reading=reading)
    return reading


def write_reading(conn: Conn, reading: Reading) -> None:
    id = reading.sensor_id
    measurement = reading.reading
    time = datetime.fromtimestamp(reading.timestamp)
    query = t"""
    INSERT INTO readings (sensorid, reading, time)
    VALUES
    ({id}, {measurement}, {time})
    """

    with conn.cursor() as cur:
        cur.execute(query)



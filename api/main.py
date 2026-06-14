import logging

from fastapi import FastAPI
from pydantic import BaseModel


class Measurement(BaseModel):
    sensor_id: str
    measurement: float


app = FastAPI()

logger = logging.getLogger(__name__)

@app.post("/measurement/")
async def get_measurement(data: Measurement):
    logger.info('Data received')
    return data


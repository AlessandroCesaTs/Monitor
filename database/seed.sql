CREATE TYPE sensor_type AS ENUM ('temperature', 'light');

CREATE TABLE IF NOT EXISTS sensors ( 
    sensorId SERIAL PRIMARY KEY, name VARCHAR(50), station INT,
    sensorType sensor_type
);

CREATE TABLE IF NOT EXISTS readings (
    readingID SERIAL PRIMARY KEY,
    sensorID INT,
    reading FLOAT,
    time TIMESTAMP,
    CONSTRAINT fk_sensor
    FOREIGN KEY (sensorID)
    REFERENCES sensors(sensorID)
);

INSERT INTO sensors (name, station, sensorType)
VALUES
('temperatureSensor1', 1, 'temperature'),
('lightSensor1', 1, 'light');


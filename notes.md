# Arduino

Compiling: arduino-cli compile --fqbn arduino:renesas_uno:unor4wifi arduino

Uploading: arduino-cli upload -p /dev/cu.usbmodem90706925747C2 --fqbn arduino:renesas_uno:unor4wifi arduino 

Connecting to serial port: arduino-cli monitor -p /dev/cu.usbmodem90706925747C2

# Docker

Starting: docker start monitor_db_container

Accessing: docker exec -it monitor_db_container psql -U postgres -d monitordb

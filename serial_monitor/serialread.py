import serial

def read():
    ser = serial.Serial()
    ser.baudrate = 9600
    ser.port = '/dev/cu.usbmodem90706925747C2'

    ser.open()

    return ser.readline().decode('utf-8').strip()

x = read()

print(x)

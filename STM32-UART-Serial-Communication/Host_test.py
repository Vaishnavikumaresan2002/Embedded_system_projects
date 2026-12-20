# Host-side test . Install: pip install pyserial
# Change PORT to ST-LINK virtual COM port (Windows: COM3, Linux: /dev/ttyACM0).
import serial

PORT = "COM3"
ser = serial.Serial(PORT, 115200, timeout=1)

def packet(cmd, data=b""):
    chk = cmd ^ len(data)
    for b in data:
        chk ^= b
    return bytes([0xAA, cmd, len(data)]) + data + bytes([chk])

ser.write(packet(0x01))                       # PING
print("PING reply:", ser.read(4).hex())       # expect aa 06 00 06
ser.write(packet(0x02, b"hello"))             # ECHO
print("ECHO reply:", ser.read(9).hex())
bad = bytearray(packet(0x02, b"hi")); bad[-1] ^= 0xFF   # corrupt the checksum
ser.write(bad)
print("Bad checksum reply:", ser.read(4).hex())  # expect aa 15 00 15

# esp32s3-bitbang-uart-gps
Bit-banged UART on ESP32-S3 (ESP-IDF, C) to read NMEA data from a NEO-6M GPS module, without using the UART driver.

# ESP32-S3 Bit-Banged UART with NEO-6M GPS

Reading NMEA sentences from a NEO-6M GPS module using a UART receiver written by hand in C (ESP-IDF), without the UART driver for the GPS.

## Hardware

- ESP32-S3 board
- NEO-6M GPS module with antenna
- Jumper wires

## Wiring

| NEO-6M | ESP32-S3 |
|---|---|
| VCC | 5V (use 3V3 if your module requires it) |
| GND | GND |
| TX | GPIO 41 |
| RX | Not connected |

## How it works

UART format: 9600 baud, 8N1. One bit lasts about 104 µs.

1. Wait while RX is HIGH (idle).
2. When RX goes LOW (start bit), wait 156 µs to reach the middle of the first data bit.
3. Read 8 bits, 104 µs apart, lowest bit first.
4. Collect 500 bytes, then print them.

## Build and flash

Tested with ESP-IDF v6.1.1. `main/CMakeLists.txt` must require `esp_driver_gpio`.

```bash
idf.py set-target esp32s3
idf.py build
idf.py flash monitor
```

## Sample output (no fix yet)

```
$GPGGA,161854.00,,,,,0,00,99.99,,,,,,*69
$GPGSA,A,1,,,,,,,,,,,,,99.99,99.99,99.99*30
```

A location appears only after a satellite fix. Test outdoors with a clear view of the sky.

## Limitations

- Bytes are lost while printing.
- The receive function waits forever if no data arrives.
- No start bit, stop bit or checksum verification.
- Latitude and longitude are not parsed yet.

## What I learned

- UART framing: start bit, data bits, stop bit
- Why the receiver samples in the middle of each bit
- Building a byte with shift and OR

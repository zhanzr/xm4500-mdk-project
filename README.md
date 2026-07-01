0.96' 160x80 ST7735S LCD module.
Backlight(Could be left unconnected, if don't need to control the intensity of backlight, it is default on):
### LCM
BL  <-> P0.12

CS  <-> P0.6
DC  <-> P0.2
RST <-> P0.11

MOSI    <-> P5.0
SCLK    <-> P5.2

3V3
GND

This is a pure soft spi flavour for easy testing and porting.

## Hardware Setup
### LED
LD1 <-> P1.1
LD2 <-> P1.0

### Button
BT1 <-> P1.14
BT2 <-> P1.15

### UART2
TX  <-> P0.5
RX  <-> P0.4
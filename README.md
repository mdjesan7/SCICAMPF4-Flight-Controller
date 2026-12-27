# SCICAMPF4-Flight-Controller
Custom STM32F405-based flight controller featuring a BMI270 IMU, designed and manufactured for FPV drones with Betaflight firmware support.
SciCamp F405 Flight Controller
Custom quadcopter PCB · STM32F405RGT6 · EasyEDA Pro · Schematic V1.0

I designed and assembled this flight controller to bring four motor outputs, motion sensing, flight logging and analog FPV video onto one board. My work covered the schematic, PCB layout, assembly and initial testing with STM32CubeProgrammer and Betaflight.
<!-- After uploading the photo, remove the comment markers around the next line. -->
<!-- ![Assembled SciCamp F405 flight controller, component side](Images/Assembled.jpg) -->How the board works
The receiver sends pilot commands to the STM32. The BMI270 measures rotation and acceleration so the flight software can adjust the four motor commands. The S1–S4 signals go to external electronic speed controllers (ESCs), which drive the motors.

The analog video follows a separate path. The camera feeds the AT7456E on-screen display (OSD) chip, which can overlay flight data before sending video to the transmitter. The STM32 controls the overlay over SPI.
Hardware overview
Function	Component or circuit	Design detail
Flight processor	STM32F405RGT6	Arm Cortex-M4 with a 12 MHz external crystal
Motion sensing	Bosch BMI270	Three-axis gyroscope and three-axis accelerometer on SPI1
Air pressure	Infineon DPS368	I²C barometer for altitude estimation
Flight logging	Winbond W25Q128JVSIQ	16 MiB SPI flash intended for Blackbox logs
Analog video	AT7456E	SPI3 control and a separate 27 MHz crystal
Power conversion	Two SY8205FCC buck converters	Rails labeled 5 V and 9 V in the schematic
Logic and sensor power	Two RT9013-33 regulators	Separate 3.3 V supplies for the main logic and IMU
Receiver	S8050 inverter	SBUS input routed to UART1 RX
USB	USB-C connector and BOOT0 button	Access to the STM32 USB bootloader
Design decisions
- Separate SPI buses. The IMU, flash and OSD each have their own bus. A flash write or display update can use its own clock and data lines while the flight software reads the IMU.
- Dedicated IMU supply. I gave the BMI270 its own 3.3 V regulator to reduce the impact of noise from other loads on the board.
- Two ESC connection options. The four motor signals appear on individual pads and on the eight-pin connector for a 4-in-1 ESC. Both connections share the same four MCU outputs.
Pin map
These tables follow the V1.0 schematic. Pin names refer to STM32 GPIOs. They do not specify connector orientation, cable order or motor positions on the frame.
Motors, sensors and video
Function	STM32 pins
Motor signals	S1 → PC8, S2 → PC9, S3 → PA8, S4 → PA9
BMI270 · SPI1	CS → PA4, SCK → PA5, MISO → PA6, MOSI → PA7
BMI270 interrupt	INT1 → PC4 (labeled GYRO_INIT in the schematic)
DPS368 · I²C	SCL → PB8, SDA → PB9
Flash · SPI2	CS → PB12, SCK → PB13, MISO → PB14, MOSI → PB15
OSD · SPI3	CS → PA15, SCK → PB3, MISO → PB4, MOSI → PB5
Analog inputs	Battery voltage → PC1, RSSI → PC2, current sense → PC3
Indicators	Buzzer → PC13, LED0 → PC14, LED1 → PC15
USB	D− → PA11, D+ → PA12
Serial ports
Port	TX	RX	Shared connection
UART1	PB6	PB7	RX also receives the inverted SBUS signal
UART2	PA2	PA3	RX also goes to the ESC connector
UART3	PB10	PB11	—
UART4	PA0	PA1	—
UART5	PC12	PD2	—
UART6	PC6	PC7	—
TX and RX are listed from the MCU's perspective. When tracing a pad, follow its net name back to the MCU on sheet 1.
What I learned during bring-up
USB detection. Windows identified the assembled board as an STM32 bootloader, and STM32CubeProgrammer connected over USB. That gave me a way to check the USB connection before troubleshooting the Betaflight configuration.

IMU communication. During early SPI tests, the returned byte changed from 0xFF with the MISO pull-up enabled to 0x00 with the pull-down enabled. This suggested that the sensor might not be driving the data line. The test narrowed the investigation to sensor power, chip select and the SPI connections. It did not identify a single root cause.
Betaflight integration
The pin map above is a reference for configuring a custom Betaflight target. For this board, the settings to check against the physical assembly are the 12 MHz clock, BMI270 orientation and interrupt pin, motor output order, and voltage and current calibration.

The schematic documents the intended hardware. It does not establish the board's maximum battery voltage, regulator load limits or a flight-tested firmware release.
Reading the schematic
Sheet	What to look for
1 · MCU and power	STM32 pin assignments, USB-C, crystal and regulator circuits
2 · Sensors	BMI270, barometer, flash, OSD, SBUS inverter and voltage divider
3 · Connectors	ESC connector, individual motor pads, receiver, camera and video transmitter
<!-- Enable each link after uploading the matching file. Adjust the path if needed. -->
<!-- [View the schematic](Hardware/Schematic.pdf) -->
<!-- [Download the EasyEDA Pro project](Hardware/Flight_Controller.epro2) -->
<!-- [View the PCB render](Images/3D_Render.png) -->References
- STM32F405RG product page and datasheet
- Bosch BMI270 datasheet
- Betaflight firmware
Jesanul Haq · Electrical and Electronics Engineer
Hardware design, PCB layout, assembly and testing

# CE201 - Team 19

## Project Description
Walter is designed to work as an autonomous system in a restaurant, to provide quality service to the customers whilst performing various tasks such as avoid obstacles, recognising RFID tags on the right tables, measuring temperature to determine the heat dissipated from the food and drinks, and an application to run and manage the car remotely in case of emergencies. 

## Software Stack

- IDE: 
    - Visual Studio Code
    - Arduino IDE
- Compile toolchain:
    - PlatformIO IDE
    - Arduino
- Languages: C/C++
- App: [MIT App Inventor](https://appinventor.mit.edu)

## Directory Structure

- [archives](./archives/) - Discarded code snippets
- [docs](./docs/) - Relevant Documentation
- [Final_Product_Reports](./Final_Product_Reports/) - Documentation for final product report assignment
- [MVP](./MVP/) - Documentation for MVP assignment
- [source_code](./source_code/) - Production source code for the project
- [tests](./tests/) - Code to test individual project components

## Part's List

- HCSR04 Ultrasonic sensor
- RFID RC522 
- ESP32 Dev Kit
- Raspberry Pi Pico RP2040
- MLX90614 Temperature sensor

## Compilation Steps

1. Install Visual Studio Code text editor from [here](https://code.visualstudio.com/download).
2. Install PlatformIO IDE from VSCode extension market place [here](https://marketplace.visualstudio.com/items?itemName=platformio.platformio-ide).
3. Open a project from [tests](./tests/) or [source_code](./source_code/). 
4. There are two ways to complie:

![PIO buttons](./Final_Product_Reports/images/compliation%20steps.png)

5. GUI Method:
    - Use the buttons annotated above to complie, uplaod and use the serial monitor to view the messages.
6. Terminal Method:
    - Open the CLI, using the CLI button annotated above.
    - In the CLI run `pio run --target upload`


## Libraries Used

- Servo Motors: https://github.com/arduino-libraries/Servo
- HCSR04 Sensor: https://github.com/Martinsos/arduino-lib-hc-sr04.git
- MFRC522 Sensor: https://github.com/miguelbalboa/rfid.git
- MLX90614 Sensor: https://github.com/stevemarple/MLX90614.git

## Contributions

This project contributors are currently: Rakshitha, Fergus, Lee, Pristine, Khalid, Hasheem, Joshua. This project takes contributions only from the members listed above.

## Licenses

This project is licenced by University of Essex.

## Acknowledgements
We have used libraries from GitHub and Dr. Manoj has supervised us for this project.
# Product Demo


The purpose of Walter the Waiter is to be able to deliver food to the customer in a careful manner, in which it can communicate with them.

## ESP32 Dev Kit

<img src="./images/esp32_bluetooth_module.jpeg" alt="drawing" width="200"/><br>

The ESP32 is a Bluetooth and wifi module. It is used in our project with the RFID sensor to serially communicate with the pico to send the RFID readings and indicate the car to stop when the UID is read properly.

## Raspberry Pi Pico RP2040


The Raspberry Pi Pico board is a microcontroller that is used to connect the software domain into the hardware domain. It offers great performance, affordability, and user-friendliness to the microcontroller market. A critical understanding of PWM, SPI, and I2C was needed in order to progress with the board and its features.


## App for the car

The team's mobile application for the project's product, Walter the Waiter, was a task undertaken with the support of MIT. Leveraging MIT App Inventor, the mobile application was crafted to enhance functionality and improve user experience. The project's entire success can be attributed to the use of code blocks and coding abilities to implement essential features.

Adding a "Connect to Bluetooth" button was part of the initial integration. By pressing this button, mobile devices and Walter the Waiter may communicate seamlessly and operate together. By adding this capability, the product's overall adaptability is increased and its compatibility with a wide variety of devices is guaranteed. Furthermore, the "Start" button was engineered to initiate Walter's progress towards designated restaurant tables, thereby optimizing the food delivery procedure for maximum effectiveness. A crucial safety element was added by adding a "Stop" button in order to address safety issues.

<img src="./images/screen2_buttons_screen_WTW_App.png" alt="drawing" width="400"/><br>
<!-- ![App](./images/screen2_buttons_screen_WTW_App.png) -->

This feature prioritizes safety in restaurant contexts by allowing the robot to stop immediately in an emergency or to avoid possible collisions. Moreover, the application's dynamic text updates were implemented with great care and attention to detail. With this function, the robot's status automatically changes from "Searching" to "Detected" or "Error," providing real-time feedback on its current state of development.

Many UI prototypes were created during the development process to investigate a range of design options and improve the user interface for maximum usability. Even though multiple prototypes were made, the design process was still ongoing and required improvement, therefore the prototypes remained incomplete. In the end, the user interface was more advanced and better than in earlier versions.

<img src="./images/old_ui_prototype_WTW_App.png" alt="drawing" width="200"/><br>
<!-- ![Old version of the App](./images/old_ui_prototype_WTW_App.png) -->


## MLX90614 Temperature sensor

The MLX90614 temperature sensor’s capability is to produce Two temperature readings. An object temperature and an ambient temperature. The ambient temperature gauges the temperature on the sensor die, whereas the object temperature is the non-contact value "observed" from the sensor [2]. Its main purpose is to measure the temperature of the food inside the box.
The following is the code for the temperature sensor in C++:

```C++
#include <Adafruit_MLX90614.h>

Adafruit_MLX90614 mlx = Adafruit_MLX90614();

void setup() {
    Serial.begin(9600);
    while (!Serial);

    if (!mlx.begin()) {
        Serial.println("Error connecting to MLX sensor. Check wiring.");
        while (1);
    };
}

void loop() {
    Serial.print("Ambient = "); Serial.print(mlx.readAmbientTempC());
    Serial.print("*C\tObject = "); Serial.print(mlx.readObjectTempC()); Serial.println("*C");
    Serial.print("Ambient = "); Serial.print(mlx.readAmbientTempF());
    Serial.print("*F\tObject = "); Serial.print(mlx.readObjectTempF()); Serial.println("*F");

    Serial.println();
    delay(500);
}
```

<img src="./images/Temp_sensor_test.png" alt="drawing" width="400"/><br>
<!-- ![temp sensor](./images/Temp_sensor_test.png) -->

## HCSR04 Ultrasonic sensor

<img src="./images/HCSR04_sensor.jpeg" alt="drawing" width="200"/><br>
Walter the Waiter is supposed to be able to move around on his own, say, from one table to another or from one to the kitchen. This is achieved by measuring distances using ultrasonic waves and ultrasonic sensors with the help of an Arduino IDE and software. Here, by timing the wave's emission and receipt, the ultrasonic sensor determines the distance to the target point. They can be used to detect the presence of barriers without physically touching them because they function as proximity sensors effectively. The RS car will be having six ultrasonic sensors, this way the car will be able to observe the different obstacles from all major directions. These ultrasonic sensors will be held by a 3D printed cover.

## 3D Printing

For 3D printing,  we worked on a prototype using 3D simulation in TinkerCAD. Different measurements were taken for the trolley, hook, and wheels. A cover to hold the sensors was also created and measured. 

<img src="./images/3D_design_1.png" alt="drawing" width="400"/><br>
<!-- ![3D design 1](./images/3D_design_1.png) -->

<img src="./images/3D_design_2.png" alt="drawing" width="400"/><br>
<!-- ![3D design 2](./images/3D_design_2.png) -->

## RFID RC522

The two primary parts of an RFID system are a tag that is affixed to the object that needs to be recognised and a reader that scans the tag [1]. An antenna that produces a high frequency electromagnetic field and a radio frequency module make up a reader [1]. On the other hand, the tag is often a passive device—that is, it lacks a battery. It is made up of an antenna for signal reception and transmission and a microchip for information processing and storing [1]. 

The main objective of the RFID in our project is for the car to identify and locate the tables using those tags. When the card is positioned in close proximity to a table, the car's sensor detects it and initiates a stop. To put it briefly, the device is a reader that scans the card upon being tapped and presents the data on the screen. 
The following is the code for it on Arduino:
```cpp
#include <SPI.h>
#include <MFRC522.h>

#define RST_PIN         22          
#define SS_PIN          21         

MFRC522 mfrc522(SS_PIN, RST_PIN);  

const byte UID_check[4] = {67,90,67,4};

void setup() 
{
	Serial.begin(9600);		
	while (!Serial);		
	SPI.begin();			
	mfrc522.PCD_Init();		
	delay(4);				 
	mfrc522.PCD_DumpVersionToSerial();	
	Serial.println(F("Scan PICC to see UID, SAK, type, and data blocks..."));
}

void loop() 
{
	if ( ! mfrc522.PICC_IsNewCardPresent())
    {
		return;
	}
	if ( ! mfrc522.PICC_ReadCardSerial()) 
    {
		return;
	}
  Serial.print(F("Card UID:"));
	for (byte i = 0; i < mfrc522.uid.size; i++) 
    {
		Serial.print(mfrc522.uid.uidByte[i]);
		if(mfrc522.uid.uidByte[i] == UID_check[i]) 
        {
      		Serial.println("Same!");
    	} 
        else 
        {
			Serial.println("Not Same!");
		}
	} 
	Serial.println();
}
```

<img src="./images/RFID_image.png" alt="drawing" width="400"/><br>
<!-- ![rfid](./images/RFID_image.png) -->

The code first prints : Scan PICC to see UID, SAK, type, and data blocks.
When the program starts, it will show the information of the card after tapping it.


Library used:


https://github.com/miguelbalboa/rfid


Data sheet with more detail:


https://www.handsontec.com/dataspecs/RC522.pdf


References:

[1] “In-Depth: What is RFID? How It Works? Interface RC522 with Arduino,” Last Minute Engineers, Jul. 30, 2018. https://lastminuteengineers.com/how-rfid-works-rc522-arduino-tutorial/?utm_content=cmp-true
[2] “In-Depth: Interface MLX90614 IR Temperature Sensor with Arduino,” Last Minute Engineers, Feb. 05, 2022. https://lastminuteengineers.com/mlx90614-ir-temperature-sensor-arduino-tutoria (accessed Mar. 07, 2024). 











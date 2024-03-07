# Test Report

## Testing Performed

### [Understanding the autonomous system Traxxas:](../tests/trax_motor_test/src/main.cpp)

**Goal: Understanding the control motor and the steering using onboard variable resisitor.**

**Test:** 
- Test code: [trax_motor_test](../tests/trax_motor_test/)
- Movement Test: From the initial code, `Servo esc` is used to control the direction of movement. Range of values that determine the direction is from 0 to 180, reverse to drive forward respectively and value 90 indicates a stop. `Servo steer` on the other hand is used to change the direction towards the sides. 
- Working: Adapted the test code to programmatically set the angke and direction rather than using the potentiometer. 


### [Single and Two HCSR04 Sensor(s) Test:](../tests/multiple_hcsr04_test/)

**Goal: Getting a single HCSR04 sensor to measure distances and print it on the Serial Monitor.**

#### Test:
- Test code: [HCSR04_1_Test](../tests/multiple_hcsr04_test/)
- Working: Tested an open source HCSR04 library to read the distance measured by the ultrasonic sensors. Connect one sensor to the Raspberry Pi Pico.

#### Results:
<img src="./images/Single_HCSR04_Test.png" alt="drawing" width="600"/><br> 
<!-- ![Single HC-SR04 Test on Serial Monitor](./images/Single_HCSR04_Test.png) -->

<img src="./images/Single_Sensor_on_the_car.png" alt="drawing" width="400"/><br> 
<!-- ![Single Sensor on the car](./images/Single_Sensor_on_the_car.png) -->

<img src="./images/Two_HCSR04_Test.png" alt="drawing" width="600"/><br> 


<img src="./images/Two_sensors_on_the_car.png" alt="drawing" width="400"/><br> 


<!-- ![Two Sensors on the car](./images/Two_sensors_on_the_car.png) -->

### [Multiple HCSR04 Sensors Test:](../tests/multi_sensor_test_6_HCSR04/)

**Goal: To get the readings from all the sensors simultaneously.**

#### Test:
- Test code: [Multiple_Sensor_Test](../tests/multi_sensor_test_6_HCSR04/)
- Working: Tested the library with multiple sensors to check the capability of the library.


### [Obstacle Avoidance for a Single Sensor Test:](../tests/Obstacle_avoidance_1HCSR04/)

**Goal: To program the motors to react with the sensor readings.**

#### Test:
- Test code: [Obstacle_avoidance_1_HCSR04](../tests/Obstacle_avoidance_1HCSR04/)
- Working: The ultrasonic sensor reads the distance and changes the motor direction when the distance is below the thershold.

#### Results:
[Video of the Test](./images/obstacle_avoidacnce_1_sensor.mp4)

<img src="./images/Obstacle_avoidance_1_sensor.png" alt="drawing" width="600"/><br> 
<!-- ![Obstacle Avoidance for a Single Sensor Test: Safe Distance](./images/Obstacle_avoidance_1_sensor.png) -->

<img src="./images/obstacle_avoidance_1_sensor_test.png" alt="drawing" width="400"/><br> 
<!-- ![Obstacle Avoidance for a Single Sensor Test: Unsafe Distance](./images/obstacle_avoidance_1_sensor_test.png) -->



### [Obstacle Avoidance for Two Sensors:](../tests/obstacle_avoidance_test_2/)

**Goal: To program the motors to react with the front and left sensors and testing all the cases successfully.**

#### Test:
- Test code: [2_sensors_obstacle_avoidance](../tests/obstacle_avoidance_test_2/)
- Working: The program covers all the cases for two sensors and the corresponding motor direction.

#### Results:
[Video for the 2 Sensors Test](./images/Two_sensors_obstacle_avoidance.mp4)

<img src="./images/obstacle_avoidance_2sensors_test1.png" alt="drawing" width="600"/><br> 
<!-- ![Obstacle Avoidance for 2 Sensors Test 1](./images/obstacle_avoidance_2sensors_test1.png) -->

<img src="./images/obstacle_avoidance_2sensors_test2.png" alt="drawing" width="600"/><br> 
<!-- ![Obstacle Avoidance for 2 Sensors Test 2](./images/obstacle_avoidance_2sensors_test2.png) -->

### [Obstacle Avoidance with 3 Sensors:](../tests/obstacle_avoidance_test_3/)

**Goal: To program the motors to with 3 sensors, front, left and right sensors.**

#### Test:
- Test code: [3_sensors_obstacle_avoidance](../tests/obstacle_avoidance_test_3/)
- Working: The program evaluates the distances received from all the three sensors and change the directions of the motors correspondingly.

#### Results:
[Video for 3 Sensors Test](./images/3sensors_test.mp4)

<img src="./images/3_sensors_obstacle_avoidance_test.png" alt="drawing" width="600"/><br> 
<!-- ![Obstacle Avoidance 3 Sensors Test](./images/3_sensors_obstacle_avoidance_test.png) -->

### [Obstacle Avoidance with 4 Sensors:](../tests/obstacle_avoidance_test_4/)

**Goal: To program all the four motors to control the car for basic obstacle avoidance.**

#### Test:
- Test code: [4_sensors_obstacle_avoidance](/tests/obstacle_avoidance_test_4/)
- Working: The program avoids obstacles from all the four directions and changes the directions accordingly. 

#### Results:
[Video for obstacle avoidance with 4 sensors: Test 1](./images/4_sensors_obstacle_avoidance.mp4)

[Video for obstacle avoidance with 4 sensors: Test 2](./images/4_sensors_obstacle_avoidance_2.mp4)

### [RFID RC522 Test with ESP32 Developer Kit](/tests/RFID_test_ESP/)

**Goal: To receive and match the UID of the RFID card**

#### Test:
- Test code: [rfid_esp32_test](/tests/RFID_test_ESP/)
- Working: Reads the UID and dump the information using the library. Used the library source code to extract the UID only, and match it with a constant.

#### Results:
<img src="./images/RFID_ESP32_TEST_1.png" alt="drawing" width="600"/><br> 
<!-- ![RFID RC522 test with ESP23 for a correct match UID](./images/RFID_ESP32_TEST_1.png) -->

<img src="./images/RFID_ESP32_TEST_2.png" alt="drawing" width="600"/><br> 
<!-- ![RFID RC522 test with ESP32 for an in-correct match of UID](./images/RFID_ESP32_TEST_2.png) -->

<img src="./images/RFID_ESP32_1.png" alt="drawing" width="400"/><br> 
<!-- ![RFID_ESP32](./images/RFID_ESP32_1.png) -->

### [Walter MIT App Test 1](../tests/apks/WalterTheWaiter_app_test1.apk)

#### Test: 
- Test apk: [Test_1_apk](../tests/apks/WalterTheWaiter_app_test1.apk) 
- Working: Displayed the app's initial user interface (UI), which had a straightforward green background with straightforward buttons for robot activation and deactivation as well as Bluetooth connectivity. This prototype showed successful Bluetooth device pairing performance, despite its lack of visual flare.

#### Results:
<img src="./images/old_ui_prototype_1_WTW_App.jpg" alt="drawing" width="400"/><br>
<!-- ![Test 1](./images/old_ui_prototype_1_WTW_App.jpg) -->

### [Walter MIT App Test 2](../tests/apks/WalterTheWaiter_app_test2.apk)

#### Test:
- Test apk: [Test_2_apk](../tests/apks/WalterTheWaiter_app_test2.apk)
- Working: A new user interface design was shown, featuring symbolic buttons for the start and stop functions. But because both symbols were the same, it became confusing and impossible to tell the two functions apart. Not only that, but the symbols selected were inconsistent with the app's intended use, they looked like the ones used for music listening. The general look was still dull, with simple backdrops adding to the lacklustre style. The Bluetooth connection held steady. Bluetooth connectivity remained consistent, though.

#### Results:
<img src="./images/old_ui_prototype_WTW_App.png" alt="drawing" width="400"/><br>
<!-- ![Test 2](./images/old_ui_prototype_WTW_App.png) -->

### [Walter MIT App Test 3](../tests/apks/WalterTheWaiter_app_test3.apk)

#### Test:
- Test apk: [Test_3_apk](../tests/apks/WalterTheWaiter_app_test3.apk)
- Working: The user interface was further improved by adding a splash screen with the name of the application and appropriate robotic and restaurant-themed visuals. Bright buttons were added when the screen changed to the main one. Each button had a clear label with text explaining what it did as well as matching symbols for the functions of start, stop, and Bluetooth connection. Despite these enhancements, testing revealed problems with button proportions, giving the appearance of being stretched, which negatively impacted the user experience overall. The Bluetooth connection held steady. Bluetooth connectivity remained consistent.


### [Walter MIT App Test 4](../tests/apks/WalterTheWaiter_app_test4.apk)

#### Test:
- Test apk: [Test_4_apk](../tests/apks/WalterTheWaiter_app_test4.apk)
- Working: Button sizes were modified to fit the screen properly, addressing the dimensional concerns from the previous iteration. The Bluetooth connection held steady. Bluetooth connectivity remained consistent.

#### Results:
<img src="./images/screen1_splash_screen_WTW_App.png" alt="drawing" width="400"/><br>
<!-- ![Test image](./images/screen1_splash_screen_WTW_App.png) -->

<img src="./images/screen2_buttons_screen_WTW_App.png" alt="drawing" width="400"/><br>
<!-- ![Test image 2](./images/screen2_buttons_screen_WTW_App.png) -->

### [ESP32 Bluetooth Setup](../tests/esp32_test_bt/)

**Goal: To setup the ESP32 Bluetooth**

#### Test:
- Test code: [ESP32_bluetooth_setup](../tests/esp32_test_bt/)
- Working: The ESP32 connects to the Andriod phone using a bluetooth serial monitor. 

#### Results:
<img src="./images/esp32_bt_setup.png" alt="drawing" width="600"/><br>
<!-- ![ESP32 bt setup 1](./images/esp32_bt_setup.png) -->

<img src="./images/bt_setup_2.jpeg" alt="drawing" width="400"/><br>
<!-- ![ESP32 bt setup 2](./images/bt_setup_2.jpeg) -->

### [ESP32 and Pico UART Communication](../tests/obstacle_avoidance_and_rfid_2/) 

**Goal: To communicate bytes between the ESP32 and the Pico.**

#### Test:
- Test code:[UART_communication](../tests/obstacle_avoidance_and_rfid_2/)
[UART_Communication_code_2](../tests/obstacle_avoidance_and_rfid_test3/)
- Working: The messages sent from the ESP32 is communicated with the Pico and is displayed on the Serial Monitor. 
- To work until demo week: We aim to communicate the match message to the Pico in order to halt the car when the card is read.

#### Results: 
<img src="./images/esp_pico_uart.png" alt="drawing" width="600"/><br>
<!-- ![Test 1](./images/esp_pico_uart.png) -->



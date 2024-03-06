# Test Report

## Testing Performed

### [Understanding the autonomous system Traxxas:](../tests/trax_motor_test/src/main.cpp)

**Goal: Understanding the control motor and the steering using onboard variable resisitor.**

**Test:** 
- Test code: [trax_motor_test](../tests/trax_motor_test/)
- Movement Test: From the initial code, `Servo esc` is used to control the direction of movement. Range of values that determine the direction is from 0 to 180, reverse to drive forward respectively and value 90 indicates a stop. `Servo steer` on the other hand is used to change the direction towards the sides. 
- Working: Adapted the test code to programmatically set the angke and direction rather than using the potentiometer. 
- Results:

### [Single and Two HCSR04 Sensor(s) Test:](../tests/multiple_hcsr04_test/)

**Goal: Getting a single HCSR04 sensor to measure distances and print it on the Serial Monitor.**

#### Test:
- Test code: [HCSR04_1_Test](../tests/multiple_hcsr04_test/)
- Working: Tested an open source HCSR04 library to read the distance measured by the ultrasonic sensors. Connect one sensor to the Raspberry Pi Pico.

#### Results:
![Single HC-SR04 Test on Serial Monitor](./images/Single_HCSR04_Test.png)

![Single Sensor on the car](./images/Single_Sensor_on_the_car.png)

![Two HC-SR04 Test on Serial Monitor](./images/Two_HCSR04_Test.png)

![Two Sensors on the car](./images/Two_sensors_on_the_car.png)

### [Multiple HCSR04 Sensors Test:](../tests/multi_sensor_test_6_HCSR04/)

**Goal: To get the readings from all the sensors simultaneously.**

#### Test:
- Test code: [Multiple_Sensor_Test](../tests/multi_sensor_test_6_HCSR04/)
- Working: Tested the library with multiple sensors to check the capability of the library.

#### Results:

### [Obstacle Avoidance for a Single Sensor Test:](../tests/Obstacle_avoidance_1HCSR04/)

**Goal: To program the motors to react with the sensor readings.**

#### Test:
- Test code: [Obstacle_avoidance_1_HCSR04](../tests/Obstacle_avoidance_1HCSR04/)
- Working: The ultrasonic sensor reads the distance and changes the motor direction when the distance is below the thershold.

#### Results:
[Video of the Test](./images/obstacle_avoidacnce_1_sensor.mp4)

![Obstacle Avoidance for a Single Sensor Test: Safe Distance](./images/Obstacle_avoidance_1_sensor.png)

![Obstacle Avoidance for a Single Sensor Test: Unsafe Distance](./images/obstacle_avoidance_1_sensor_test.png)



### [Obstacle Avoidance for Two Sensors:](../tests/obstacle_avoidance_test_2/)

**Goal: To program the motors to react with the front and left sensors and testing all the cases successfully.**

#### Test:
- Test code: [2_sensors_obstacle_avoidance](../tests/obstacle_avoidance_test_2/)
- Working: The program covers all the cases for two sensors and the corresponding motor direction.

#### Results:
[Video for the 2 Sensors Test](./images/Two_sensors_obstacle_avoidance.mp4)

![Obstacle Avoidance for 2 Sensors Test 1](./images/obstacle_avoidance_2sensors_test1.png)

![Obstacle Avoidance for 2 Sensors Test 2](./images/obstacle_avoidance_2sensors_test2.png)

### [Obstacle Avoidance with 3 Sensors:](../tests/obstacle_avoidance_test_3/)

**Goal: To program the motors to with 3 sensors, front, left and right sensors.**

#### Test:
- Test code: [3_sensors_obstacle_avoidance](../tests/obstacle_avoidance_test_3/)
- Working: The program evaluates the distances received from all the three sensors and change the directions of the motors correspondingly.

#### Results:

### [Obstacle Avoidance with 4 Sensors:](../tests/obstacle_avoidance_test_4/)

**Goal: To program all the four motors to control the car for basic obstacle avoidance.**

#### Test:
- Test code: [4_sensors_obstacle_avoidance](/tests/obstacle_avoidance_test_4/)
- Working: The program avoids obstacles from all the four directions and changes the directions accordingly. 

#### Results:

### [RFID RC522 Test with ESP32 Developer Kit](/tests/RFID_test_ESP/)

**Goal: To receive and match the UID of the RFID card**

#### Test:
- Test code: [rfid_esp32_test](/tests/RFID_test_ESP/)
- Working: Reads the UID and dump the information using the library. Used the library source code to extract the UID only, and match it with a constant.

#### Results:
![RFID RC522 test with ESP23 for a correct match UID](./images/RFID_ESP32_TEST_1.png)

![RFID RC522 test with ESP32 for an in-correct match of UID](./images/RFID_ESP32_TEST_2.png)

![RFID_ESP32](./images/RFID_ESP32_1.png)
# PRODUCT DEMONSTRATION 
product demonstration by hashem and rakshitha:
## Include screenshots (actual screenshots, not mock ups) of all of the facets of the product working:

Working with and understanding the concepts that relate majorly to the project development is a key issue. The team at first started to work on the topic of **Pulse Width Modulation (PWM)**. PWM is a key topic to get a basic electronic device to be be controlled by the user's will. Taking the advantage of the concpet and functionality of PWM, the team started to work on the LEDs to control its the brightness during its connection time to the power supply. In order to get PWM implemented, we have used two differnt apporaches to achieve the goal.

1. **Using model code in Arduino IDE**:
Using this implementation technique, the Arduino IDE, which comes with the Arduino Pico Core Library, must be loaded with error-free code. The team began configuring the physical components, which include the Raspberry Pi Pico Board, LED, resistor, jumper wires, and a USB cable, as soon as the team was verified with an error-free code. In order to make the connections electrically common and enable current to flow from one end of the board to the other, the Pico Board was mounted to the breadboard along the rows. The Pico Board was linked serially to a 51-ohm resistor, and the LED was connected in parallel. The positive and negative of the breadboard were connected to the Pico Board using jumper wires. Next, a USB cable was used to load the code onto the Pico Board.Double-clicking the reset button on the board causes it to be reset from its prior upload state, enabling the application of the new code[1].
**Observations**: The code provided works on the Pico Borad but does not transfer the analogue properties onto the LED, this was due to incorrect connections of the jumper wires to the pin numbers on the Pico Board.
CODE: When the duty cycle is increased, the signal spends more time in the "on" state compared to the "off" state. This typically results in a brighter LED and when the duty cycle is decreased, the signal spends more time in the "off" state, resulting in a dimmer LED.

![Circuit connections](Rakshitha/LED_working_by_uploading_the_code.jpeg)
![Circuit Diagram](Rakshitha/Screenshot_2023-11-30_at_1.54.47_PM.png)
![Code](Rakshitha/Screenshot_2023-11-30_at_1.55.22_PM.png)

2. **Using direct power connections**: This results in the selection of this implementation strategy, which is simple to use but not particularly effective. Using this approach, the power source's positive end is linked to one of the jumper wires on the breadboard's marking for positive, and the power source's negative end is connected to a jumper wire on the board's marking for negative. Next, the resistor of 100 ohm is connected in series with the negative end of the LED and the negative of the breadboard, and the positive end of the LED is linked in series with the positive. When the LED receives a sufficient quantity of electricity, it turns "ON" and its brightness may be changed to suit the needs. 
This feature will be primarily utilised by the product to notify the user when their order is ready and will be incorporated into the alert system.
**Changes**: The team focuses to incorporate on using this circuitry connections and implementing a more efficient code to allow the modulation of the brightness to happen in a more autonomous manner.

![Working LED](Rakshitha/challenge1-week5-LED.jpeg)









**RAKSHITHA**











****Initial Thoughts and Design**

In the beginning of our project, we were trying to come up with an idea and design for our autonomous robot car. We thought of trying to make the RC car act as a security in buildings, but we found that major issues will occur during implementation in the future. Therefore, we decided on a more working design which would be having the car behave as a waiter in a restaurant. The purpose of Walter the Waiter is to be able to deliver food to the customer in a careful manner, in which he can communicate with them. 

**3D implementation**
This will be done by 3D printing a carrier or trolley that will be attached to the back of the car, responsible for carrying the service to the customer.
Furthermore, we intend to 3D print a latch that attaches the back of the car to the trolley, and a latch to open the lid of the box. We also plan on 3D printing a box shaped tray covered by a lid so that the food is kept warm and safe. In addition, we will be either ordering wheels for the trolley or 3D printing it. This will be a more appropriate measure since having the tray being dragged on the ground may cause damage. Initially, we had intended to design Walter with a tray on top of him with 3D printing, but we realized that the weight of the car would make it impossible; hence, causing difficulty in movement. For communication, a speaker that is incorporated in an LED sensor, will let the customer know that his food has arrived. This is done by making an alarm system sound to catch the attention of the customer.

**Sensors and Features**
 Our car is designed to have multiple sensors that will help create such a service. These components include: a total of 10 Ultrasonic sensors, a temperature sensor, LED speakers, NFC tags, and a GUI for performing the action of user application and backend programmer interface. The temperature sensor’s purpose is to measure the heat of the food. This will be attached to the tray/trolley holding the food. Walter is intended to be able to move independently from one given point to another such as from table to table or table to kitchen. This is accomplished by utilizing an Arduino IDE and software to measure distances using ultrasonic waves and ultrasonic sensors. Here, the ultrasonic sensor calculates the target location's distance by timing the wave's emission and reception. They effectively serve as proximity sensors, which means they may be used to determine whether barriers are close by or not without encountering them. Furthermore, the use of NFC tags will help the car identify and locate the tables. The design also includes the feature of GUIs (essentially an app) to provide clients the ability to place orders and view the order for verification. A future feature we intend to have in the GUI is the ability to track the order, although this will be difficult to create since a GPS is hard to implement inside a building. Initially, the first step in our project was to make the car move. This was done by having Arduino code connected on the car.
 
 
 
 **What was done so far**
 
 
  It was also noted that we tried the LEDs using the breadboard, but we had issues with knowing what transistor to use. After successfully making the RC car move, one future objective of ours is to manipulate the speed of the car. We decided to connect the ultrasonic sensor on the robot car again since it didn't work last time. We connected the pins to the breadboard and added a resistor to it, hence allowing the LED to light up. This is an important concept that needed to be understood since it will be utilized in our main project. Understanding and engaging with project-related concepts like we did is a critical aspect of the team's work. The team focused on exploring Pulse Width Modulation (PWM), a crucial technique enabling users to control basic electronic devices. PWM serves as a foundational concept in adjusting the behavior of electronic devices according to user preferences. Leveraging the capabilities of PWM, the team began their work by applying it to LEDs. This was also talked about in Rakshitha's section in more detail. Another two essential components in the creation of our project, are Eagle software and PCB design. Sensors, motors, and CPUs are arranged in a dependable and space-efficient manner using PCBs. Eagle software helps with circuit simulation, design validation, component integration, and schematic and PCB layout creation. This makes it easier to integrate sensors for communication modules, motor control, and navigation and obstacle detection. The team's ability to construct a customised electronic system with PCB design and Eagle software is essential to the car's accurate functioning as a waiter in a restaurant setting. Our work is found on gitlab and jira, where progress of our team is constantly uploaded there.


By hashem.

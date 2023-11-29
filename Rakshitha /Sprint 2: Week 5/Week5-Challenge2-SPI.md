# Challenge 2 - Serial Peripheral Interface (SPI)

The team's goal in this assignment was to connect a Raspberry PI Pico board to the sonar sensor that was installed in the labs. The connections were done in accordance with the instructions on the supplied YouTube video, which demonstrated how to connect a USB cable to a bread board and get a sensor to function. Using the supplied pinout as a guide, we connected the sensor's GND to the PICO board and its VDD to the appropriate pin on the board. The CLK (clock) of the board was connected to the trigger on the sensor. The video said that the physical pins 16, 17, and 19 and 20 might be utilised; however, after investigating deeper and examining the pinout, we discovered that the pins indicated for connection should actually be used. 

The new and correct pins that were used are:
GND on board - pin 23
VDD - pin 36 (3V3 out)
Trig on sensor was connected to pin 10 on the board 
Echo was connected to pin 9 on the board.

These were the inital connections. The first code is the MBed code found through this [link](https://os.mbed.com/users/ejteb/code/HC_SR04_Ultrasonic_Library/)
![](Rakshitha/Challenge2_week5.png)
CODE: [code1](https://cseegit.essex.ac.uk/23-24-ce201-col/23-24_CE201-col_team-19/-/blob/master/Rakshitha%20/Sprint%202:%20Week%205/code-spy.ino?ref_type=heads)
This was a little bit modified from the webiste code to compile to our requirements.

The second code was changed accordingly to be compatible with the PICO board code that could be run directly on the car, as suggested by the professor. The code after many connections, works and compliles perfectly, but due to time constraints we could not upload and test the code on the car.
CODE 2: [code2](https://cseegit.essex.ac.uk/23-24-ce201-col/23-24_CE201-col_team-19/-/blob/master/Rakshitha%20/Sprint%202:%20Week%205/code2-spi.ino)

![image](Rakshitha/Screenshot_2023-11-29_at_8.51.52_PM.png)

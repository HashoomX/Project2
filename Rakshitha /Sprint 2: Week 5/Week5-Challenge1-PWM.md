**Rakshitha's Observation and Working**
# PWM (Pulse Width Modulation)

RAKSHITHA's observation:
As a team we tried using the reference of the connections that were given in the [link](https://projects.raspberrypi.org/en/projects/getting-started-with-the-pico/7), but these connections had some complication errors and could not be loaded onto the board to test the working, thus we tried connecting to see if it was the problem with the LEDs, but on direct connection, it was working.
The board was working as well, but the inter connections on the breadboard were not correct as we followed the GP pins instead of the actual board pins. 
On the 28th of November we tried again and this time we did according to the YouTube video link provided and the LED was working perfectly.

**Observation made**: The Positive side of the LED is connected with a jumper wire to the positive side of the power supply. The negative side of the LED is connected to a 100 ohm resistor and this resistor is then connected to the negative side of the breadboard which is being supplied with power.
When a voltage of more than 1.5 V is provided the LED turns on, and on changing the voltage, the Brightness of the LED changes.
We tried once again with the code from the [link](https://projects.raspberrypi.org/en/projects/getting-started-with-the-pico/7) that was given to us, but it did not work as expected. But a fair picture and idea of PWM is taken in.

**Understanding**: Due to the analogue behaviour of the PWM to digital devices, here the LED allows us to increase and decrease the brightness, other than just turning ON or OFF the LED. This feature of PWM helps in controlling the communications in most of the other applications. Using this knowledge we can also use this property of PWM in sonar sensors to control the speed of the car during any time of movement based on necessities. It can also be used to control the direction of the servo motor that is used in the car to make some sharp / blunt turns on its path of travel.  

![](Rakshitha/challenge1-week5-LED.jpeg)
![](Rakshitha/power_supply.jpeg)

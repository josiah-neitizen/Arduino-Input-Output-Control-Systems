ARDUINO-BASED INPUT & OUTPUT CONTROL SYSTEMS Introduction 

This project demonstrates the application of Arduino microcontrollers in input and output control systems. It explores the use of push buttons as input devices, LEDs as output devices, and serial communication between two Arduino boards.

Project 1: Button-Controlled LED System 

This project uses an Arduino Uno to control four LEDs using four push buttons. Each button corresponds to a particular LED. When a button is pressed, its corresponding LED turns ON, and when released, the LED turns OFF.

Main components:

Arduino Uno Four push buttons Four LEDs Current-limiting resistors Connecting wires 

Code file: Button_Controlled_LED.ino

Project 2: Serial Button-to-LED System 

This project uses two Arduino Uno boards. The first Arduino reads button inputs and transmits commands through serial communication. The second Arduino receives the commands and controls the corresponding LEDs.

Main components:

Two Arduino Uno boards Four push buttons Four LEDs Current-limiting resistors Connecting wires 

Code files:

Transmitter.ino Receiver.ino Technologies Used Arduino programming (C/C++) Arduino Uno Serial communication Digital input and output control Conclusion 

The projects demonstrate basic microcontroller programming, digital input processing, output control, and communication between two Arduino boards.



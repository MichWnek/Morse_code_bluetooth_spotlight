# The Bluetooth enabled spotlight for transmitting morse code messages
This hobby project was developed around the year 2021 as a result of experimentation with the arduino microcontroller platform.
What started as a simple breadboard setup with a blinking LED transmitting text messages in morse code, in the process of iterative
exploration and consecutive improvments resulted in a prototype device capable of receiving text messages sent over Bluetooth via a
specially written desktop application, translating it into morse code and transmitting the message in the form of consecutive light pulses using an integrated spotlight. This was my first experience with writing desktop GUI applications as well as the Microsoft Foundation Classes library
### Disclaimer:
This is a legacy project developed around the year 2021, showcased for portfolio purposes. It represents a proof of concept, contains oudtated dependencies and is not intended for industrial deployment or distribution.
### Architecture
The system consists of two environements communicating via the Bluetooth RFCOMM protocol
1. __The transmitter :__ 
A custom GUI application for a Windows laptop/Destktop with Bluetooth capability. Implemented in C++ with Microsoft Foundation Classes library, utilizing the WinSock API to establish a Bluetooth Serial Port Profile Connection with the HC-05 module. The application enabled viewing paired devices, connecting to the HC-05 bluetooth module and sending text messages.
2. __The receiver :__
A device consisting of a HC-05 Bluetooth module, an arduino nano microcontroller and a relay switch for controlling a high voltage spotlight. The arduino runs a program receiving messages from the HC-05 buffer, encoding them into morse code and controlling the relay switch as to transmit encoded messages as pulses of light.
### Select implementation details
#### Receiver
![The receiver](<Receiver_demo/transmitter.jpg>)
![Receiver inside look](Receiver_demo/transmitter_inside.jpg)

_The receiver device with integrated spotlight_
- A constant lookup table was used for translating messages into morse code symbols. The lookup table as well as translation and transmission functionality was wrapped inside of a class
- Processing and incoming message consisted of checking the serial buffer for data, reading the first byte from the buffer, translating the message into morse code and transmitting the message
- The millis() function was used for controlling the duration of light pulses, the relay switch was controlled via the control pins on the arduino microcontroller
#### Transmitter
![The transmitter application window](Receiver_demo/Application_window.png)

_The transtmitter application window_
- The Bluetooth SPP functionality was implemented using the offical Bluetooth connection sample code from the msdn-code-gallery-microsoft repository. The code was modified for the purpose of forming a connection and sending text messages, this functionallity was also implemented as a class, which allowed easy integration with MFC message handlers.

# README.md

Goals: 
- Use Arduino to act as our Mitsibushio AC Remoate
- need: IR Emitter, able to translate code to signal data, and transmit signal

- Use Raspberry PI as our server to communicate with Arduino
- act as a web server interface, to toggle remote
- Able to communicate to toggle power



How to Arduino-CLI

Know which USB Port connected to: 


Create Sketch:
arduino-cli sketch new HelloArduinoPiSketch


Build Sketch: 
HelloArduinoPiSketch <- is the directory that holds the .ino file
arduino-cli compile --fqbn arduino:avr:uno HelloArduinoPiSketch

Upload Sketch to Board: 
arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno HelloArduinoPiSketch


Monitor Serial: 

arduino-cli monitor -p /dev/ttyACM0 -b arduino:avr:uno

How to USB SERIAL TO ARDUINO VIA PI


how to fast api?


Need to start web server
Turn on ngrok <- retrieve url, or if it is static, just use it

turn on client, and toggle on/off
Done :)

Challenge: is the signal transmission
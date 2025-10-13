# Dev
## Monitoring
1. Install the recommended [Arduino Extension](https://marketplace.visualstudio.com/items?itemName=vscode-arduino.vscode-arduino-community)
1. Press `ctrl + ~`
1. Choose `Serial Monitor`
1. Choose the correct port (will say Arduino) and Baud rate (probably 9600)
1. Choose start monitoring 

Note, only one can be open at a time. If you have one open in Arduino studio, this won't connect

# Bread Board Setup Notes
1. Gennerally follow this picture from the servo doc ![diagram](https://docs.arduino.cc/static/9521df5ddacc221dd7560ba80e2acc3e/29114/servo_circuit_knob.png)
1. Make sure that the microcontroler (R4 is connected to ground). This is whatI think was causing the unexpected behavior where the motors weren't moving as expected.
1. The includedcapacitorshavea grey section with a negativefor understanding polarity.

# Specs
## Servo Specs
[https://github.com/microrobotics/DS3240](https://github.com/microrobotics/DS3240)

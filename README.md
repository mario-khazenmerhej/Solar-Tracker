# ESP32 Single-Axis Solar Tracker

I built this tracker in order to solve a crucial problem in the energy sector: wasted solar energy a fixed panel misses as the sun moves. The ESP32 compares readings from two LDRs and drives a single servo to turn the panel toward the brighter side.

<img width="1280" height="960" alt="Solar Tracker" src="https://github.com/user-attachments/assets/913fd414-52af-47e1-bfe8-45bd61f43085" />

## How it works

The servo starts at 90°. About every 300 ms, the ESP32 reads both sensors at 12-bit resolution and subtracts the right reading from the left.

- **Within 150 counts of each other**, the sensors are close enough for the servo to hold its last position. This helps prevent jitter.
- **Above that threshold**, the controller calculates a new angle relative to 90°, using 0.04° per count of difference. It limits the command to 50°–130°.

For example, a left reading of 2,500 and a right reading of 2,000 give a difference of 500 counts. The servo receives a command of **70°**.

## Demonstration
https://github.com/user-attachments/assets/c591af82-263e-40ae-aa58-928024b3f400
## Wiring

| Connection | ESP32 pin |
| --- | --- |
| Left LDR voltage divider output | GPIO 32 |
| Right LDR voltage divider output | GPIO 33 |
| Servo signal | GPIO 18 |

For each sensor, connect the LDR between 3.3 V and the input pin, then connect a 10 kΩ resistor between that pin and ground. This arrangement gives a higher reading in brighter light.

Power the servo from a supply rated for the servo and connect its ground to the ESP32 ground.

<img width="3200" height="1860" alt="ESP32-Solar-Tracker-Wiring" src="https://github.com/user-attachments/assets/eacfea0b-db3f-4247-ac31-fafe7d587a8b" />

## Run the tracker

1. Install ESP32 board support and the `ESP32Servo` library in the Arduino IDE.
2. Open [SolarTracker.ino](SolarTracker.ino). If prompted, let the IDE create a matching sketch folder.
3. Select the ESP32 board and port, then upload the sketch.
4. Open the Serial Monitor at **115200 baud** to see both sensor readings and the commanded angle.

## Check the response

Move a flashlight from left to right across the sensors. The commanded angle should be below 90° when the left sensor is brighter and above 90° when the right sensor is brighter, once the difference exceeds 150 counts.

If the panel moves away from the light, check the sensor connections. For a reversed servo mount, change the minus sign after `CENTER` to a plus sign in the target angle calculation.

## Measuring performance

The firmware reports light readings and the commanded angle. To quantify any energy gain, the next step is to compare the watt-hours produced by the tracker and an identical fixed panel over the same period under matching conditions.

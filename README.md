# Final Project

**Team Number: 27**

**Team Name: At Capacity**

| Team Member Name | Email Address                  |
| ---------------- | ------------------------------ |
| Yen-Chang Lee    | goodtest@engineering.upenn.edu |
| Nikhil Sheth     | nsheth1@engineering.upenn.edu  |
| Daniel Price     | daprice@engineering.upenn.edu  |

**GitHub Repository URL: [https://github.com/upenn-embedded/ese5190f26-finalproject-t27.git](https://github.com/upenn-embedded/ese5190f26-finalproject-t27.git)**

**GitHub Pages Website URL: [https://upenn-embedded.github.io/ese5190f26-finalproject-t27/](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/)**

## Final Project Proposal

### 1. Abstract

Our project is a remote controlled rover that searches for people trapped inside collapsed or dangerous buildings. It uses a thermal camera to detect body heat, a microphone to hear voices or tapping, and an ultrasonic sensor to avoid walls and debris. When it finds someone, the onboard LCD shows “PERSON FOUND” and an alert is sent over Wi-Fi to the operator’s phone.

### 2. Motivation

After an earthquake or building collapse, trapped survivors have the best chance of living if they are found within the first few hours, but the area is often too unstable for rescuers to enter safely. Picture a firefighter outside a collapsed apartment building who sends our rover through a gap in the rubble, where it detects a body and faint tapping in a back room so the team knows exactly where to dig. Our goal is a low cost scout that goes in first so rescuers don’t have to risk their lives searching blind.

### 3. System Block Diagram

![Diagram](Diagram.png)

### 4. Design Sketches

*Sketches were initially drawn by hand and then given to generative AI to improve, in addition to detailed description of how rover functions, and will look.*
![Sketch](Design_Sketch.png)

### 5. Software Requirements Specification (SRS)

- **Remote Control (RC):** Rover shall receive directional commands from a phone/laptop over Wi-Fi through the ESP32. The ATmega328PB shall translate commands into motor direction and PWM signals.

  - **Validation:** Send commands from a connected device and verify that the vehicle moves as intended.
- **Thermal Detection:** Rover shall periodically read temperature data from the AMG8833 thermal camera over I2C and identify potential human heat signatures.

  - **Validation:** Place a warm object within the camera's field of view and verify that the rover detects its heat signature.
- **Obstacle Detection:** Rover shall measure distance to nearby obstacles using the HC-SR04 ultrasonic sensor and automatically stop the motors when an obstacle is detected within a specified distance.

  - **Validation:** Drive the vehicle forward and verify that it stops before making contact with an obstacle placed at a known distance.
- **Sound Detection:** Rover shall sample the microphone's analog output using ADC and identify sounds exceeding a preset amplitude threshold.

  - **Validation:** Play sounds at different amplitudes and verify that the system correctly identifies those exceeding the specified threshold.
- **LCD Feedback:** Upon detecting a potential human heat signature or sound, the rover shall display "PERSON FOUND" on the ST7735 LCD using SPI. The LCD shall also display the rover's current operating state when no person has been detected.

  - **Validation:** Simulate detection events and verify that the LCD displays the corresponding messages.
- **Wireless Telemetry:** Rover shall transmit sensor readings and detection alerts to a phone/laptop over Wi-Fi using the ESP32.

  - **Validation:** Verify that sensor readings and detection alerts appear correctly on the connected device.
- **Timer and Interrupt Handling:** Rover shall use hardware timers and interrupts to measure ultrasonic echo pulses, generate PWM signals for motor control, and periodically update sensor readings without compromising the rover's responsiveness.

  - **Validation:** Verify that the rover continues responding to directional commands as intended while simultaneously collecting sensor data.

**5.1 Definitions, Abbreviations**

- RC: Remote Control
- US: ultrasonic sensor

**5.2 Functionality**

| ID     | Description                                                                                                                                                                                         |
| ------ | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| SRS-01 | The rover shall receive directional commands (forward, backward, left, right, stop) over Wi-Fi and translate them into motor direction and PWM signals.                                             |
| SRS-02 | The rover shall periodically read the AMG8833 thermal camera over I2C and detect potential human heat signatures based on a predefined temperature threshold.                                       |
| SRS-03 | The rover shall measure the distance to obstacles using the HC-SR04 ultrasonic sensor and automatically stop forward movement when an obstacle is detected within a predefined distance.            |
| SRS-04 | The rover shall sample the MAX4466 microphone output using ADC and detect sounds exceeding a predefined amplitude threshold.                                                                        |
| SRS-05 | The rover shall display "PERSON FOUND" on the ST7735 LCD when a potential human heat signature or qualifying sound is detected, and display its operating state otherwise.                          |
| SRS-06 | The rover shall transmit sensor readings and detection alerts to a connected phone or laptop over Wi-Fi using the ESP32.                                                                            |
| SRS-07 | The rover shall use hardware timers and interrupts for ultrasonic pulse measurement, motor PWM generation, and periodic sensor updates while maintaining responsiveness to remote-control commands. |

### 6. Hardware Requirements Specification (HRS)

- **MCU:** Rover will use ATmega328PB as the primary controller, interfacing with sensors via ADC, GPIO, I2C, SPI, UART, and PWM.

  - **Validation:** Verify communication with each peripheral and signals via firmware testing or a logic analyzer.
- **Thermal Imaging:** Rover shall incorporate an AMG8833 8x8 thermal camera connected via I2C, operating from a regulated 3.3V PSU.

  - **Validation:** Read the camera's 64 temperature measurements and verify they change when a warm object enters its FOV.
- **Distance and Audio Sensing:** Rover shall integrate an HC-SR04 ultrasonic sensor for distance measurement and a MAX4466 microphone amplifier for analog audio sensing.

  - **Validation:** Compare ultrasonic measurements against known distances and microphone ADC readings against known volumes/sounds.
- **Motor Drive System:** The rover shall use two independently controlled DC gear motors driven by a TB6612FNG motor driver, enabling differential steering through PWM and direction-control signals.

  - **Validation:** Verify each direction of movement for each motor (forward and backward) and measure PWM signals at different speed settings.
- **Display Interface:** Rover shall incorporate an ST7735 TFT LCD connected to ATmega328PB via SPI to provide visual feedback about detection events and operating status.

  - **Validation:** Check that the appropriate text appears when corresponding events occur and that the text is legible.
- **Wireless Communication:** Rover shall include a Feather ESP32 connected via UART to ATmega328PB, allowing for Wi-Fi communication for remote control and telemetry.

  - **Validation:** Establish a connection to a Wi-Fi device (phone/laptop) and verify correct communication between ESP32 and ATmega328PB.
- **Power Distribution:** Rover shall be powered by a rechargeable USB power bank with USB-C PD providing a nominal 9V supply for motors, regulated 5V for MCU and compatible peripherals, and a regulated 3.3V rail for low-voltage components.

  - **Validation:** Measure each supply rail under idle and motor-load conditions and verify voltages fall within the operating tolerances of each component.
- **Mechanical Integration:** Rover shall mount all electronics, sensors, and motors on a mobile chassis. The thermal camera, ultrasonic sensor, and microphone will be oriented forward, and the LCD shall be visible to onlookers.

  - **Validation:** Inspect component mounting to verify stability, confirm sensors are unobstructed, and verify that the rover can drive forward, backward, and turn without components falling off.

**6.1 Definitions, Abbreviations**

- MCU: microcontroller
- PSU: powersupply

**6.2 Functionality**

| ID     | Description                                                                                                                                                                                          |
| ------ | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| HRS-01 | The rover shall use an ATmega328PB microcontroller as its primary controller, interfacing with peripherals through ADC, GPIO, I2C, SPI, UART, and PWM.                                               |
| HRS-02 | The rover shall incorporate an AMG8833 8x8 thermal camera powered by a regulated 3.3V supply and connected to the ATmega328PB via I2C.                                                               |
| HRS-03 | The rover shall incorporate an HC-SR04 ultrasonic distance sensor for forward obstacle detection.                                                                                                    |
| HRS-04 | The rover shall incorporate a MAX4466 microphone amplifier that provides an analog audio signal to the ATmega328PB ADC.                                                                              |
| HRS-05 | The rover shall use two independently controlled DC gear motors driven by a TB6612FNG motor driver to support forward movement, reverse movement, and differential steering.                         |
| HRS-06 | The rover shall incorporate an ST7735 TFT LCD connected to the ATmega328PB via SPI for displaying detection alerts and operating status.                                                             |
| HRS-07 | The rover shall incorporate a Feather ESP32 connected to the ATmega328PB via UART to provide Wi-Fi communication with a phone or laptop.                                                             |
| HRS-08 | The rover shall use a rechargeable USB power bank with USB-C PD to supply nominal 9V motor power and regulated 5V and 3.3V rails for the appropriate electronic components.                          |
| HRS-09 | The rover shall securely mount all electronics, sensors, and motors to a mobile chassis, with the thermal camera, ultrasonic sensor, and microphone facing forward and the LCD visible to onlookers. |

### 7. Bill of Materials (BOM)

[Google Sheets](https://docs.google.com/spreadsheets/d/19bleuvpClf89hPwmkpFZTJIC-TqN11TJ/edit?usp=sharing&ouid=103657767060615226477&rtpof=true&sd=true)

**Component 1**: Main Processor ATmega328PB Xplained Mini

purpose of the device: To process all data acquired from input sources, make decisions, and control output actuators and the LCD

**Component 2**: USB Type-C Power Delivery Dummy Breakout, AMS1117-3.3

purpose of the device: To convert power from the power bank and provide miscellaneous required voltages

**Component 3**: Grid-EYE Infrared Array Breakout (AMG-8833)

purpose of the device: An 8x8 infrared thermal sensor array that measures 64 individual temperature points to capture infrared signals from the surroundings, form an IR image, and detect a living body

**Component 4**:  Electret Microphone Amplifier (MAX4466 AMP)

purpose of the device: An electret microphone with a MAX4466 low-noise, micropower operational amplifier used to capture ambient audio signals

**Component 5**:  Ultrasonic Distance Sensor (HC-SR04)

purpose of the device: A non-contact ultrasonic distance measurement module used to detect the distance of obstacles in front of our RC car

**Component 6**:  Motor Driver (TB6612FNG)

purpose of the device: A dual-channel MOSFET H-bridge motor driver IC used to control the direction and speed of two DC motors of our RC car

**Component 7**:  Feather ESP32

purpose of the device: To provide Wi-Fi communication between mobile phone and the ATMega328PB microprocessor

### 8. Final Demo Goals

We plan to demonstrate our project on the raised platform in the classroom. All of our devices will be mounted on an RC model car, which has a surface area comparable to an 11-inch iPad. We will control the car and receive the data from it via a mobile phone. A variety of functions integrated into the car will be demonstrated. We will place obstacles in front of the car along with a human body for detection. The sound of the environment will be picked and transmitted to the mobile phone. A human body will be used as a heat source for thermal detection.

### 9. Sprint Planning

| Milestone         | Functionality Achieved                                                                   | Distribution of Work                                                                       |
| ----------------- | ---------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------ |
| Sprint #1 (11/13) | HRS-01 through HRS-08: Individual hardware components tested and operational.            | Daniel: HRS-01, HRS-05; Yen-Chang: HRS-02, HRS-03, HRS-04, HRS-06; Nikhil: HRS-07, HRS-08. |
| Sprint #2 (11/20) | SRS-01 through SRS-07: Software functionality implemented and integrated.                | Daniel: SRS-01, SRS-03, SRS-07; Yen-Chang: SRS-02, SRS-04, SRS-05; Nikhil: SRS-06.         |
| MVP Demo (11/25)  | HRS-09 and SRS-01 through SRS-07: Integrated rover with core functionality demonstrated. | All members: Hardware assembly, integration, debugging, and testing.                       |
| Final Demo (12/4) | All HRS and SRS requirements validated; final rover demonstration.                       | All members: Final validation, documentation, and presentation.                            |

**This is the end of the Project Proposal section. The remaining sections will be filled out based on the milestone schedule.**

## Sprint Review #1

### Last week's progress

1.Complete ultrasonic sensor hardware and firmware(HRS-03, SRS-03)
2.Complete microphone module hardware and firmware(HRS-04, SRS-04)
3.Complete LCD setup and display pattern(HRS-01, HRS-06, SRS-05)

### Current state of project

Complete 2/3 sensor modules and basic display setup. Waiting for arrival of other parts.

### Next week's plan

1.Complete PWM motor control hardware and firmware (HRS-05, SRS-07)
2.Complete thermal sensor module hardware and firmware (HRS-02, SRS-02)
3.Complete power module (HRS-08)

## Sprint Review #2

### Last week's progress

1.Complete PWM motor control hardware and firmware for forward, reverse, left, right, and stop functionality (HRS-05, SRS-07)
2.Complete AMG8833 thermal sensor hardware and firmware, including 8x8 thermal array readings over I2C (HRS-02, SRS-02)
3.Complete and test the 3.3V power module for low-voltage components (HRS-08)

### Current state of project

Complete all three sensor modules, motor control, LCD setup, and power module. Individual components are functional.

### Next week's plan

1.Integrate thermal, ultrasonic, and microphone sensor firmware so all three sensors operate together on the rover
2.Integrate sensor detection with motor control and LCD feedback, including obstacle stopping and "PERSON FOUND" alerts
3.Assemble the components on the rover chassis and complete Wi-Fi control/telemetry for the MVP demonstration

## MVP Demo

Block Diagram

![1795717656162](image/README/1795717656162.png)

| ID     | Software Requirement                                                                                                                                               | How Validated                                                                                                                | Current Status |
| ------ | ------------------------------------------------------------------------------------------------------------------------------------------------------------------ | ---------------------------------------------------------------------------------------------------------------------------- | -------------- |
| SRS-01 | The firmware shall respond to forward, backward, left, right, and stop commands within 1s of receiving the command.                                                | Send each of the 5 commands and verify the correct motor action occurs within 500 ms.                                        | Completed      |
| SRS-02 | The firmware shall read the ultrasonic sensor at least once every 200 ms.                                                                                          | Command forward motion, place an object 30 cm, and verify the ultrasonic sensor readings update accurately and in real time. | Completed      |
| SRS-03 | The firmware shall read the 8x8 thermal sensor at least 2 times per second and trigger a detection when a measured temperature exceeds the selected threshold.     | Place a warm object in front of the thermal sensor and verify a detection is triggered within 500 ms.                        | Completed      |
| SRS-04 | The firmware shall sample the microphone at least 100 times per second and trigger a sound event when the measured ADC amplitude exceeds the selected threshold.   | Generate quiet and loud sounds and verify only the loud sound triggers the detection state.                                  | Completed      |
| SRS-05 | The firmware shall update the LCD within 1 s of a rover-state change and display "PERSON FOUND" when either the thermal or sound detection condition is triggered. | Trigger the thermal and microphone detection conditions and verify the LCD changes to "PERSON FOUND" within 500 ms.          | Completed      |

| ID     | Hardware Requirement                                                                                                                                                                      | How Validated                                                                                                             | Current Status |
| ------ | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------- | -------------- |
| HRS-01 | The motor-driver hardware shall accept PWM motor-control signals between approximately 30% and 90% duty cycle.                                                                            | Measure PWM signals of approximately 31%, 63%, and 90% duty cycle using an oscilloscope.                                  | Completed      |
| HRS-02 | The drive hardware shall use 4 DC motors arranged as 2 left-side and 2 right-side motors, and each side shall support forward and reverse rotation.                                       | Run each motor pair forward and backward for at least 3 seconds and record a video showing the direction of all 4 motors. | Completed      |
| HRS-03 | The ultrasonic sensor hardware shall provide usable distance measurements between 10 cm and 100 cm with an error of no more than 5 cm.                                                    | Place an object at 10 cm, 20 cm, 50 cm, and 100 cm and compare the sensor reading with the measured distance.             | Completed      |
| HRS-04 | The thermal sensor hardware shall provide an 8x8 array of 64 temperature readings and update at least 2 times per second.                                                                 | Read all 64 values and verify that a warm object causes a visible temperature change in the array within 500 ms.          | Completed      |
| HRS-05 | The microphone hardware shall provide an analog signal readable by the ATmega ADC and show at least a 20% increase in amplitude between quiet conditions and a nearby clap or loud voice. | Record ADC amplitude during quiet conditions and during a clap or loud voice and compare the two values.                  | Completed      |

- HRS-01 validates PWM motor speed control using the oscilloscope.
- HRS-02 validates the 4-motor drive hardware and forward/reverse direction.
- HRS-03 validates ultrasonic distance sensing.
- HRS-04 validates the 8x8 thermal sensor.
- HRS-05 validates the analog microphone hardware.
- SRS-01 validates rover movement commands.
- SRS-02 validates automatic obstacle stopping.
- SRS-03 validates thermal-based human detection.
- SRS-04 validates sound-event detection.
- SRS-05 validates LCD status and "PERSON FOUND" behavior.

| Course Requirement       | How the Project Fulfills It                                                                            |
| ------------------------ | ------------------------------------------------------------------------------------------------------ |
| Timers / PWM             | Timer-generated PWM controls motor speed and ultrasonic timing.                                        |
| Interrupts               | Interrupts/timers are used for time-sensitive sensor and motor functions.                              |
| Advanced Topic           | ESP32 Wi-Fi communication and browser-based telemetry/control.                                         |
| Two Output Devices       | Four DC motors and ST7735 LCD.                                                                         |
| Two Input Devices        | AMG8833 thermal sensor, ultrasonic sensor, and microphone.                                             |
| Analog Sensor            | MAX4466 microphone produces an analog signal read by the ATmega ADC.                                   |
| I2C / SPI                | AMG8833 uses I2C and the LCD uses a serial display interface.                                          |
| Complexity / Integration | Motors, multiple sensors, LCD, ESP32, power system, and browser interface operate as one rover system. |

Photos and videos should be included for:

- Thermal sensor readings
- Ultrasonic distance testing
- Microphone ADC response
- Motor forward/reverse testing
- PWM oscilloscope measurements
- LCD status screens
- Power module / power wiring
- Browser dashboard and ESP32 communication
- Final integrated rover

Note that below are photos for the motor requirements and there are videos for the other requirements in the github under MVP

![1795717719442](image/README/1795717719442.jpg)

Thermal Camera

![1795717746860](image/README/1795717746860.jpg)

MotorTest_OCRA=160

![1795717793688](image/README/1795717793688.jpg)

MotorTest_OCRA=230

![1795717847376](image/README/1795717847376.jpg)

MotorTest_OCRA=80

![1795717871180](image/README/1795717871180.jpg)

Ultrasonic_Sensor

![1795717906575](image/README/1795717906575.jpg)

Microphone_Test

![1795717930279](image/README/1795717930279.jpg)

Link for demo video:

[github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/MVP_DEMO_ANNO.mp4](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/MVP_DEMO_ANNO.mp4)

Presentation Slides
[ESE 5190 MVP T27.pdf](https://github.com/user-attachments/files/35369985/ESE.5190.MVP.T27.pdf)


## Final Report

### 1. Video

[https://drive.google.com/file/d/1l7yP7jGt2GlPu9iO4Vb3KVa1wCwDXmPs/view](https://drive.google.com/file/d/1l7yP7jGt2GlPu9iO4Vb3KVa1wCwDXmPs/view)

### 2. Images

Final assembled rover from four angles, followed by an earlier integration-stage view of its electronics.

[![Front view of the final rover with ultrasonic sensor, microphone, thermal camera, and LCD](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/Final_Front.jpg)](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/Final_Front.jpg)
Final rover · front

[![Rear view of the final rover with power bank and four wheels](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/Final_Back.jpg)](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/Final_Back.jpg)
Final rover · back

[![Left side of the final rover showing the chassis, wiring, wheels, and power bank](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/Final_Left.jpg)](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/Final_Left.jpg)
Final rover · left

[![Right side of the final rover showing the electronics and chassis](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/Final_Right.jpg)](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/Final_Right.jpg)
Final rover · right

[![Earlier prototype with exposed wiring and controller boards](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/MVP_Closeup.jpeg)](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/MVP_Closeup.jpeg)
Earlier prototype · electronics

The final photographs show the externally visible components; the prototype close-up shows the wiring before final assembly. An interior photo of the finished assembly would document its final wiring more clearly.


### 3. Results

#### 3.1 Software Requirements Specification (SRS) Results

#### SRS-01 Rover control

**Target:** Respond to forward, backward, left, right, and stop within 1 s (test plan: within 500 ms). The final presentation reports that the rover follows the browser joystick; the [MVP drive video](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/HRS02%26SRS01.MOV) shows motor commands and direction changes. No command-to-motion timing measurement is saved.

#### SRS-02 Obstacle safety

**Target:** Read the ultrasonic sensor at least every 200 ms; the proposal also calls for stopping before an obstacle. The final presentation reports live dashboard updates and says the rover stops within **10 cm** of a wall. The [MVP firmware](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/Code/newmain.c) sets a 10 cm *display-warning* threshold, but that branch does not itself show a motor stop. The [ultrasonic test video](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/SRS_02_HRS_03.mov) and [test still](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/Ultrasonic_Test.jpg) show distance telemetry near a ruler; one frame displays  **30 cm** . Neither sampling interval nor stopping distance is independently measured here.

[![Ultrasonic range test with ruler and phone dashboard showing 30 cm](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/Ultrasonic_Test.jpg)](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/Ultrasonic_Test.jpg)

#### SRS-03 Thermal detection

**Target:** Read the 8×8 array at least twice per second and detect a warm object within 500 ms. The final presentation reports a hot region appearing when a hand was held in front of the sensor; the [thermal test video](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/SRS_03_HRS_04.MOV) and [test still](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/Thermal_Test.jpg) show the heat map. Frame rate, detection latency, and temperature threshold are not recorded here.

[![Warm hand near the rover and a red thermal pattern on the phone heat map](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/Thermal_Test.jpg)](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/Thermal_Test.jpg)

#### SRS-04 Sound detection

**Target:** Sample the microphone at least 100 times per second and trigger above a selected amplitude threshold. Timer1 in the [integration firmware](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/Intergration/newmain.c) is configured to trigger the 8-bit ADC at approximately  **11 kHz** ; this is a configured rate, not a measured detection rate. The final presentation reports that only loud sounds triggered during a quiet/loud test. The [audio test video](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/SRS_04_HRS_05.MOV) and [test still](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/Microphone_Test.jpg) show the dashboard waveform, but no quiet/loud ADC values or trigger threshold are saved.

[![Microphone module next to phone dashboard displaying an audio waveform](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/Microphone_Test.jpg)](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/Microphone_Test.jpg)

#### SRS-05 Status display

**Target:** Update the LCD within 1 s of a state change and show a detection alert (test plan: within 500 ms). The MVP requirement and [MVP LCD code](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/Code/newmain.c) say  **PERSON FOUND** ; the team reports that the final display used  **OBJECT DETECTED** . The final presentation reports boot, status, obstacle, and alert screens. The [MVP demo video](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/MVP_DEMO_ANNO.mp4) provides context, but no timed transition or clearly labeled final alert capture is saved.

**Still needed for quantitative SRS validation:** Time five commands from receipt to motion; log ultrasonic timestamps and the distance at which the rover stops; timestamp a warm-object detection and LCD alert; record quiet/loud microphone samples with the chosen threshold. Report measured values alongside the targets above rather than treating the planned test as proof.

#### 3.2 Hardware Requirements Specification (HRS) Results

#### HRS-01 Motor PWM

**Measured:** The three [oscilloscope captures](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/#pwm-evidence) display  **31.64%** ,  **62.89%** , and **90.23%** duty cycle (OCR settings 80, 160, and 230). This supports the planned approximately 30%–90% PWM operating range.

#### HRS-02 Drive system

**Target:** Four motors, in left and right pairs, each supporting forward and reverse for at least 3 s. The final presentation reports both sides ran in both directions, with two motor drivers for the four wheels. The [drive test video](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/HRS02%26SRS01.MOV) is labeled HRS-02/SRS-01; the [final rover photos](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/#images) show four wheels. No per-motor duration or rotation log is saved.

#### HRS-03 Distance sensing

**Target:** Read 10–100 cm with error no greater than 5 cm at 10, 20, 50, and 100 cm. The final presentation says the team placed an object at all four distances and checked readings against a ruler. The [ultrasonic test still](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/Ultrasonic_Test.jpg) displays 30 cm; a [second test frame](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/IMG_4787.png) displays 11 cm. Without a recorded table of reference and sensor values, the ≤5 cm error cannot be calculated from these stills.

#### HRS-04 Thermal array

**Target:** Read all 64 pixels at least twice per second and observe a warm-object change within 500 ms. The final presentation reports that the full 64-pixel heat map streamed. The [thermal test still](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/Thermal_Test.jpg) and [video](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/SRS_03_HRS_04.MOV) show the map, but no timestamped 64-value log or update-rate measurement.

#### HRS-05 Audio input

**Target:** At least a 20% ADC-amplitude increase between quiet and clap/voice conditions. The final presentation reports a clear amplitude jump; the [microphone test still](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/Microphone_Test.jpg) and [video](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/SRS_04_HRS_05.MOV) show a waveform, but not the two numeric amplitudes needed to calculate that increase.

[![Oscilloscope measurement at OCR 80 showing 31.64 percent duty cycle](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/PWM_80.jpg)](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/PWM_80.jpg)
OCR 80 · 31.64% duty

[![Oscilloscope measurement at OCR 160 showing 62.89 percent duty cycle](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/PWM_160.jpg)](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/PWM_160.jpg)
OCR 160 · 62.89% duty

[![Oscilloscope measurement at OCR 230 showing 90.23 percent duty cycle](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/PWM_230.jpg)](https://upenn-embedded.github.io/ese5190f26-finalproject-t27/images/PWM_230.jpg)
OCR 230 · 90.23% duty

**Still needed for quantitative HRS validation:** Record four reference distances and sensor readings, calculate each absolute error; timestamp consecutive thermal frames; measure quiet and clap/voice ADC peak-to-peak amplitudes and compute their percentage change. The three PWM captures are three settings for **one** hardware requirement, not three independently validated HRS requirements.

**Suggested follow-up (not measured results):** The team identified fixed detection thresholds as a source of possible false alarms in warm or noisy surroundings. Measure braking distance before choosing a safe stop threshold; calibrate thermal detection to the ambient background and sound detection to quiet-room ADC amplitude. Record those settings and the resulting measurements in the final report.


### 4. Conclusion

As a team, we are proud of how the final rover turned out. It came out looking similar to our initial prototype, both in terms of aesthetics and functionality. We did not need to make any sacrifices for our final product! We are also proud of the interface we built for controlling the rover. It is intuitive to use and presents all of our sensor data without appearing too noisy.

We learned a lot from working together as a team. We began by using a divide-and-conquer approach; initially, we gave each one of us ownership over some of the inputs/outputs and then met together to combine them. One struggle this led to during integration was pin mapping: unfortunately, some components required the same pins, and required modifying our code. If we were to repeat this project, it would have helped to sit down together at the beginning and assign pins before building the individual parts. Another obstacle that we did not predict was that some parts arrived late, which delayed integration until later than anticipated.

Some next steps would be to transition from a breadboard to either a protoboard or PCB so that the wiring is more secure—given that our wires disconnected on numerous occasions and were troublesome to reconnect every time. Another improvement we could make is to move away from using Wi-Fi to control the rover. Instead, we would like to explore other communication methods when Wi-Fi is unavailable. Some options include Bluetooth, or cellular connectivity. We would need to compare their range and ability to carry the rover’s live telemetry. Lastly, we could work on improving the detection thresholds to reduce the number of false positives.

# Final Project

**Team Number: 27**

**Team Name: At Capacity**

| Team Member Name | Email Address                  |
| ---------------- | ------------------------------ |
| Yen-Chang Lee    | goodtest@engineering.upenn.edu |
| Nikhil Sheth     | nsheth1@engineering.upenn.edu  |
| Daniel Price     | daprice@engineering.upenn.edu  |

**GitHub Repository URL: [git@github.com:upenn-embedded/ese5190f26-finalproject-t27.git](git@github.com:upenn-embedded/ese5190f26-finalproject-t27.git)**

**GitHub Pages Website URL:** [for final submission]*

## Final Project Proposal

### 1. Abstract
Our project is a remote controlled rover that searches for people trapped inside collapsed or dangerous buildings. It uses a thermal camera to detect body heat, a microphone to hear voices or tapping, and an ultrasonic sensor to avoid walls and debris. When it finds someone, the onboard LCD shows “PERSON FOUND” and an alert is sent over Wi-Fi to the operator’s phone.
### 2. Motivation
After an earthquake or building collapse, trapped survivors have the best chance of living if they are found within the first few hours, but the area is often too unstable for rescuers to enter safely. Picture a firefighter outside a collapsed apartment building who sends our rover through a gap in the rubble, where it detects a body and faint tapping in a back room so the team knows exactly where to dig. Our goal is a low cost scout that goes in first so rescuers don’t have to risk their lives searching blind.
### 3. System Block Diagram
<img width="2400" height="1620" alt="image" src="https://github.com/user-attachments/assets/ce4b3363-2567-45c9-8299-5923f9f1ac89" />

### 4. Design Sketches

### 5. Software Requirements Specification (SRS)

**5.1 Definitions, Abbreviations**

Here, you will define any special terms, acronyms, or abbreviations you plan to use for hardware

**5.2 Functionality**

| ID     | Description                                                                                                                                                                                                              |
| ------ | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| SRS-01 | The IMU 3-axis acceleration will be measured with 16-bit depth every 100 milliseconds +/-10 milliseconds                                                                                                                 |
| SRS-02 | The distance sensor shall operate and report values at least every .5 seconds.                                                                                                                                           |
| SRS-03 | Upon non-nominal distance detected (i.e., the trap mechanism has changed at least 10 cm from the nominal range), the system shall be able to detect the change and alert the user in a timely manner (within 5 seconds). |
| SRS-04 | Upon a request from the user, the system shall get an image from the internal camera and upload the image to the user system within 10s.                                                                                 |

### 6. Hardware Requirements Specification (HRS)

**6.1 Definitions, Abbreviations**

Here, you will define any special terms, acronyms, or abbreviations you plan to use for hardware

**6.2 Functionality**

| ID     | Description                                                                                                                        |
| ------ | ---------------------------------------------------------------------------------------------------------------------------------- |
| HRS-01 | A distance sensor shall be used for obstacle detection. The sensor shall detect obstacles at a maximum distance of at least 10 cm. |
| HRS-02 | A noisemaker shall be inside the trap with a strength of at least 55 dB.                                                           |
| HRS-03 | An electronic motor shall be used to reset the trap remotely and have a torque of 40 Nm in order to reset the trap mechanism.      |
| HRS-04 | A camera sensor shall be used to capture images of the trap interior. The resolution shall be at least 480p.                       |

### 7. Bill of Materials (BOM)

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

| Milestone  | Functionality Achieved | Distribution of Work |
| ---------- | ---------------------- | -------------------- |
| Sprint #1  | 11/13                  |                      |
| Sprint #2  | 11/20                  |                      |
| MVP Demo   | 11/25                  |                      |
| Final Demo | 12/4                   |                      |

**This is the end of the Project Proposal section. The remaining sections will be filled out based on the milestone schedule.**

## Sprint Review #1

### Last week's progress

### Current state of project

### Next week's plan

## Sprint Review #2

### Last week's progress

### Current state of project

### Next week's plan

## MVP Demo

## Final Report

Don't forget to make the GitHub pages public website!
If you’ve never made a GitHub pages website before, you can follow this webpage (though, substitute your final project repository for the GitHub username one in the quickstart guide):  [https://docs.github.com/en/pages/quickstart](https://docs.github.com/en/pages/quickstart)

### 1. Video

### 2. Images

### 3. Results

#### 3.1 Software Requirements Specification (SRS) Results

| ID     | Description                                                                                               | Validation Outcome                                                                          |
| ------ | --------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------- |
| SRS-01 | The IMU 3-axis acceleration will be measured with 16-bit depth every 100 milliseconds +/-10 milliseconds. | Confirmed, logged output from the MCU is saved to "validation" folder in GitHub repository. |

#### 3.2 Hardware Requirements Specification (HRS) Results

| ID     | Description                                                                                                                        | Validation Outcome                                                                                                      |
| ------ | ---------------------------------------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------- |
| HRS-01 | A distance sensor shall be used for obstacle detection. The sensor shall detect obstacles at a maximum distance of at least 10 cm. | Confirmed, sensed obstacles up to 15cm. Video in "validation" folder, shows tape measure and logged output to terminal. |
|        |                                                                                                                                    |                                                                                                                         |

### 4. Conclusion

## References

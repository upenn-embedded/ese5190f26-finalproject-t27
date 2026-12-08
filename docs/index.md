---
layout: default
---

<section class="hero">
  <div class="eyebrow">ESE 5190 · Team 27 · At Capacity</div>
  <h1>Search &amp; Rescue Rover</h1>
  <p class="hero-copy">A remote-controlled rover designed to search hazardous spaces, detect signs of life, and keep human responders out of harm's way.</p>
  <div class="tag-list" aria-label="Project features">
    <span>Thermal sensing</span>
    <span>Sound detection</span>
    <span>Obstacle avoidance</span>
    <span>Wi-Fi control</span>
  </div>
</section>

<nav class="page-nav" aria-label="Report sections">
  <a href="#how-it-works">System</a>
  <a href="#video">Video</a>
  <a href="#images">Images</a>
  <a href="#specification-results">Results</a>
  <a href="#conclusion">Conclusion</a>
</nav>

## How It Works

<p class="section-lead">The final demonstration brought the rover's sensing, drive, display, and wireless control together on one four-wheel chassis.</p>

<div class="system-grid">
  <article>
    <h3>Sense</h3>
    <p>The AMG8833 sends an 8×8 (64-pixel) thermal image over I²C. An ultrasonic sensor measures distance ahead, while a MAX4466 microphone feeds 8-bit samples to the ATmega328PB ADC.</p>
  </article>
  <article>
    <h3>Drive &amp; alert</h3>
    <p>Four gear motors are driven through two TB6612FNG drivers with timer-generated PWM. The ST7735 LCD shows rover status and obstacle/alert screens.</p>
  </article>
  <article>
    <h3>Connect</h3>
    <p>The ATmega sends sensor packets to an ESP32 over UART. The ESP32 connects over Wi-Fi to a Python WebSocket server, which relays telemetry and joystick commands to the browser dashboard. The dashboard displays the heat map, distance, and live audio.</p>
  </article>
</div>

The final presentation describes a single **5 V, 2 A portable charger** powering the assembled rover. This differs from the original proposal's planned 9 V motor / 5 V / 3.3 V supply arrangement; The currently recorded measurement is a power-bank output display reading of 5V and 0.2A.

## Video

<p class="section-lead">See the rover's key sensing, control, and safety features working together.</p>

{% include gdrive.html id="1l7yP7jGt2GlPu9iO4Vb3KVa1wCwDXmPs" %}

[Open the final video in Google Drive](https://drive.google.com/file/d/1l7yP7jGt2GlPu9iO4Vb3KVa1wCwDXmPs/view?usp=drivesdk) if the embedded player does not load. Viewers need access to the file in Drive.

## Images

<p class="section-lead">Final assembled rover from four angles, followed by an earlier integration-stage view of its electronics.</p>

<div class="photo-grid">
  <figure>
    <a href="images/Final_Front.jpg">
      <img src="images/Final_Front.jpg" alt="Front view of the final rover with ultrasonic sensor, microphone, thermal camera, and LCD" loading="lazy">
    </a>
    <figcaption>Final rover · front</figcaption>
  </figure>
  <figure>
    <a href="images/Final_Back.jpg">
      <img src="images/Final_Back.jpg" alt="Rear view of the final rover with power bank and four wheels" loading="lazy">
    </a>
    <figcaption>Final rover · back</figcaption>
  </figure>
  <figure>
    <a href="images/Final_Left.jpg">
      <img src="images/Final_Left.jpg" alt="Left side of the final rover showing the chassis, wiring, wheels, and power bank" loading="lazy">
    </a>
    <figcaption>Final rover · left</figcaption>
  </figure>
  <figure>
    <a href="images/Final_Right.jpg">
      <img src="images/Final_Right.jpg" alt="Right side of the final rover showing the electronics and chassis" loading="lazy">
    </a>
    <figcaption>Final rover · right</figcaption>
  </figure>
  <figure>
    <a href="images/MVP_Closeup.jpeg">
      <img src="images/MVP_Closeup.jpeg" alt="Earlier prototype with exposed wiring and controller boards" loading="lazy">
    </a>
    <figcaption>Earlier prototype · electronics</figcaption>
  </figure>
</div>

The final photographs show the externally visible components; the prototype close-up shows the wiring before final assembly. An interior photo of the finished assembly would document its final wiring more clearly.

## Specification Results

<p class="section-lead">MVP requirement IDs and test criteria from the <a href="https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/README.md#mvp-demo">project README</a>, with the final presentation's reported outcomes and the evidence saved in the repository.</p>

> **How to read these results:** A *target* is a test criterion, not a measured result. The team's final presentation reports all five MVP SRS and HRS items as met; where timestamps or readings are not recorded, that reported outcome does not establish the numerical limit independently. The earlier proposal in the README uses different SRS/HRS numbering; the IDs here follow its **MVP Demo** tables.

### Software Requirements

<div class="requirement-grid" markdown="1">

<article class="requirement-card" markdown="1">
#### <span class="req-id">SRS-01</span> Rover control

**Target:** Respond to forward, backward, left, right, and stop within 1 s (test plan: within 500 ms). The final presentation reports that the rover follows the browser joystick; the [MVP drive video](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/HRS02%26SRS01.MOV) shows motor commands and direction changes. No command-to-motion timing measurement is saved.
</article>

<article class="requirement-card" markdown="1">
#### <span class="req-id">SRS-02</span> Obstacle safety

**Target:** Read the ultrasonic sensor at least every 200 ms; the proposal also calls for stopping before an obstacle. The final presentation reports live dashboard updates and says the rover stops within **10 cm** of a wall. The [MVP firmware](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/Code/newmain.c) sets a 10 cm *display-warning* threshold, but that branch does not itself show a motor stop. The [ultrasonic test video](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/SRS_02_HRS_03.mov) and [test still](images/Ultrasonic_Test.jpg) show distance telemetry near a ruler; one frame displays **30 cm**. Neither sampling interval nor stopping distance is independently measured here.

<a href="images/Ultrasonic_Test.jpg"><img class="evidence-thumb" src="images/Ultrasonic_Test.jpg" alt="Ultrasonic range test with ruler and phone dashboard showing 30 cm" loading="lazy"></a>
</article>

<article class="requirement-card" markdown="1">
#### <span class="req-id">SRS-03</span> Thermal detection

**Target:** Read the 8×8 array at least twice per second and detect a warm object within 500 ms. The final presentation reports a hot region appearing when a hand was held in front of the sensor; the [thermal test video](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/SRS_03_HRS_04.MOV) and [test still](images/Thermal_Test.jpg) show the heat map. Frame rate, detection latency, and temperature threshold are not recorded here.

<a href="images/Thermal_Test.jpg"><img class="evidence-thumb" src="images/Thermal_Test.jpg" alt="Warm hand near the rover and a red thermal pattern on the phone heat map" loading="lazy"></a>
</article>

<article class="requirement-card" markdown="1">
#### <span class="req-id">SRS-04</span> Sound detection

**Target:** Sample the microphone at least 100 times per second and trigger above a selected amplitude threshold. Timer1 in the [integration firmware](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/Intergration/newmain.c) is configured to trigger the 8-bit ADC at approximately **11 kHz**; this is a configured rate, not a measured detection rate. The final presentation reports that only loud sounds triggered during a quiet/loud test. The [audio test video](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/SRS_04_HRS_05.MOV) and [test still](images/Microphone_Test.jpg) show the dashboard waveform, but no quiet/loud ADC values or trigger threshold are saved.

<a href="images/Microphone_Test.jpg"><img class="evidence-thumb" src="images/Microphone_Test.jpg" alt="Microphone module next to phone dashboard displaying an audio waveform" loading="lazy"></a>
</article>

<article class="requirement-card" markdown="1">
#### <span class="req-id">SRS-05</span> Status display

**Target:** Update the LCD within 1 s of a state change and show a detection alert (test plan: within 500 ms). The MVP requirement and [MVP LCD code](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/Code/newmain.c) say **PERSON FOUND**; the team reports that the final display used **OBJECT DETECTED**. The final presentation reports boot, status, obstacle, and alert screens. The [MVP demo video](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/MVP_DEMO_ANNO.mp4) provides context, but no timed transition or clearly labeled final alert capture is saved.
</article>

</div>

**Still needed for quantitative SRS validation:** Time five commands from receipt to motion; log ultrasonic timestamps and the distance at which the rover stops; timestamp a warm-object detection and LCD alert; record quiet/loud microphone samples with the chosen threshold. Report measured values alongside the targets above rather than treating the planned test as proof.

### Hardware Requirements

<div class="requirement-grid" markdown="1">

<article class="requirement-card" markdown="1">
#### <span class="req-id hardware">HRS-01</span> Motor PWM

**Measured:** The three [oscilloscope captures](#pwm-evidence) display **31.64%**, **62.89%**, and **90.23%** duty cycle (OCR settings 80, 160, and 230). This supports the planned approximately 30%–90% PWM operating range.
</article>

<article class="requirement-card" markdown="1">
#### <span class="req-id hardware">HRS-02</span> Drive system

**Target:** Four motors, in left and right pairs, each supporting forward and reverse for at least 3 s. The final presentation reports both sides ran in both directions, with two motor drivers for the four wheels. The [drive test video](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/HRS02%26SRS01.MOV) is labeled HRS-02/SRS-01; the [final rover photos](#images) show four wheels. No per-motor duration or rotation log is saved.
</article>

<article class="requirement-card" markdown="1">
#### <span class="req-id hardware">HRS-03</span> Distance sensing

**Target:** Read 10–100 cm with error no greater than 5 cm at 10, 20, 50, and 100 cm. The final presentation says the team placed an object at all four distances and checked readings against a ruler. The [ultrasonic test still](images/Ultrasonic_Test.jpg) displays 30 cm; a [second test frame](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/IMG_4787.png) displays 11 cm. Without a recorded table of reference and sensor values, the ≤5 cm error cannot be calculated from these stills.
</article>

<article class="requirement-card" markdown="1">
#### <span class="req-id hardware">HRS-04</span> Thermal array

**Target:** Read all 64 pixels at least twice per second and observe a warm-object change within 500 ms. The final presentation reports that the full 64-pixel heat map streamed. The [thermal test still](images/Thermal_Test.jpg) and [video](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/SRS_03_HRS_04.MOV) show the map, but no timestamped 64-value log or update-rate measurement.
</article>

<article class="requirement-card" markdown="1">
#### <span class="req-id hardware">HRS-05</span> Audio input

**Target:** At least a 20% ADC-amplitude increase between quiet and clap/voice conditions. The final presentation reports a clear amplitude jump; the [microphone test still](images/Microphone_Test.jpg) and [video](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/SRS_04_HRS_05.MOV) show a waveform, but not the two numeric amplitudes needed to calculate that increase.
</article>

</div>

<div id="pwm-evidence" class="evidence-gallery">
  <figure><a href="images/PWM_80.jpg"><img src="images/PWM_80.jpg" alt="Oscilloscope measurement at OCR 80 showing 31.64 percent duty cycle" loading="lazy"></a><figcaption>OCR 80 · 31.64% duty</figcaption></figure>
  <figure><a href="images/PWM_160.jpg"><img src="images/PWM_160.jpg" alt="Oscilloscope measurement at OCR 160 showing 62.89 percent duty cycle" loading="lazy"></a><figcaption>OCR 160 · 62.89% duty</figcaption></figure>
  <figure><a href="images/PWM_230.jpg"><img src="images/PWM_230.jpg" alt="Oscilloscope measurement at OCR 230 showing 90.23 percent duty cycle" loading="lazy"></a><figcaption>OCR 230 · 90.23% duty</figcaption></figure>
</div>

**Still needed for quantitative HRS validation:** Record four reference distances and sensor readings, calculate each absolute error; timestamp consecutive thermal frames; measure quiet and clap/voice ADC peak-to-peak amplitudes and compute their percentage change. The three PWM captures are three settings for **one** hardware requirement, not three independently validated HRS requirements.

**Suggested follow-up (not measured results):** The team identified fixed detection thresholds as a source of possible false alarms in warm or noisy surroundings. Measure braking distance before choosing a safe stop threshold; calibrate thermal detection to the ambient background and sound detection to quiet-room ADC amplitude. Record those settings and the resulting measurements in the final report.

## Conclusion

As a team, we are proud of how the final rover turned out. It came out looking similar to our initial prototype, both in terms of aesthetics and functionality. We did not need to make any sacrifices for our final product! We are also proud of the interface we built for controlling the rover. It is intuitive to use and presents all of our sensor data without appearing too noisy.

We learned a lot from working together as a team. We began by using a divide-and-conquer approach; initially, we gave each one of us ownership over some of the inputs/outputs and then met together to combine them. One struggle this led to during integration was pin mapping: unfortunately, some components required the same pins, and required modifying our code. If we were to repeat this project, it would have helped to sit down together at the beginning and assign pins before building the individual parts. Another obstacle that we did not predict was that some parts arrived late, which delayed integration until later than anticipated.

Some next steps would be to transition from a breadboard to either a protoboard or PCB so that the wiring is more secure—given that our wires disconnected on numerous occasions and were troublesome to reconnect every time. Another improvement we could make is to move away from using Wi-Fi to control the rover. Instead, we would like to explore other communication methods when Wi-Fi is unavailable. Some options include Bluetooth, or cellular connectivity. We would need to compare their range and ability to carry the rover's live telemetry. Lastly, we could work on improving the detection thresholds to reduce the number of false positives.

<footer class="report-footer">
  <strong>Team At Capacity</strong>
  <span>Yen-Chang Lee · Nikhil Sheth · Daniel Price</span>
  <a href="https://github.com/upenn-embedded/ese5190f26-finalproject-t27">View the project on GitHub →</a>
</footer>

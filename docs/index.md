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
  <a href="#video">Video</a>
  <a href="#images">Images</a>
  <a href="#specification-results">Results</a>
  <a href="#conclusion">Conclusion</a>
</nav>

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

<p class="section-lead">MVP requirement IDs and test criteria from the <a href="https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/README.md#mvp-demo">project README</a>, paired with the evidence actually saved in the repository.</p>

> **How to read these results:** A *target* is a test criterion, not a measured result. Only numbers visible in a saved photo are reported as measurements below. The earlier proposal in the README uses different SRS/HRS numbering; the IDs here follow its **MVP Demo** tables.

### Software Requirements

<div class="requirement-grid" markdown="1">

<article class="requirement-card" markdown="1">
#### <span class="req-id">SRS-01</span> Rover control

**Target:** Respond to forward, backward, left, right, and stop within 1 s (test plan: within 500 ms). [MVP drive video](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/HRS02%26SRS01.MOV) shows motor commands and direction changes. No command-to-motion timing measurement is saved.
</article>

<article class="requirement-card" markdown="1">
#### <span class="req-id">SRS-02</span> Obstacle safety

**Target:** Read the ultrasonic sensor at least every 200 ms; the proposal also calls for stopping before an obstacle. The [MVP firmware](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/Code/newmain.c) sets a **10 cm obstacle-warning threshold**, but the shown branch updates the LCD rather than demonstrating an automatic motor stop. The [ultrasonic test video](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/SRS_02_HRS_03.mov) and [test still](images/Ultrasonic_Test.jpg) show distance telemetry near a ruler; one frame displays **30 cm**. Neither sampling interval nor stopping distance is measured.

<a href="images/Ultrasonic_Test.jpg"><img class="evidence-thumb" src="images/Ultrasonic_Test.jpg" alt="Ultrasonic range test with ruler and phone dashboard showing 30 cm" loading="lazy"></a>
</article>

<article class="requirement-card" markdown="1">
#### <span class="req-id">SRS-03</span> Thermal detection

**Target:** Read the 8×8 array at least twice per second and detect a warm object within 500 ms. The [thermal test video](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/SRS_03_HRS_04.MOV) and [test still](images/Thermal_Test.jpg) show a warm hand producing a heat-map pattern on the phone. Frame rate, detection latency, and temperature threshold are not recorded here.

<a href="images/Thermal_Test.jpg"><img class="evidence-thumb" src="images/Thermal_Test.jpg" alt="Warm hand near the rover and a red thermal pattern on the phone heat map" loading="lazy"></a>
</article>

<article class="requirement-card" markdown="1">
#### <span class="req-id">SRS-04</span> Sound detection

**Target:** Sample the microphone at least 100 times per second and trigger above a selected amplitude threshold. The [audio test video](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/SRS_04_HRS_05.MOV) and [test still](images/Microphone_Test.jpg) show microphone telemetry and a waveform on the phone. No quiet/loud ADC values or threshold are recorded.

<a href="images/Microphone_Test.jpg"><img class="evidence-thumb" src="images/Microphone_Test.jpg" alt="Microphone module next to phone dashboard displaying an audio waveform" loading="lazy"></a>
</article>

<article class="requirement-card" markdown="1">
#### <span class="req-id">SRS-05</span> Status display

**Target:** Update the LCD within 1 s of a state change and display **PERSON FOUND** for a thermal or sound detection (test plan: within 500 ms). The [MVP demo video](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/MVP_DEMO_ANNO.mp4) provides system context; the repo does not include a labeled LCD alert capture or a timed display transition.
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

**Target:** Four motors, in left and right pairs, each supporting forward and reverse for at least 3 s. The [drive test video](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/HRS02%26SRS01.MOV) is labeled HRS-02/SRS-01; the [final rover photos](#images) show four wheels. No per-motor duration or rotation log is saved.
</article>

<article class="requirement-card" markdown="1">
#### <span class="req-id hardware">HRS-03</span> Distance sensing

**Target:** Read 10–100 cm with error no greater than 5 cm at 10, 20, 50, and 100 cm. The [ultrasonic test still](images/Ultrasonic_Test.jpg) displays 30 cm; a [second test frame](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/IMG_4787.png) displays 11 cm. These are individual dashboard readings, not a four-point accuracy measurement.
</article>

<article class="requirement-card" markdown="1">
#### <span class="req-id hardware">HRS-04</span> Thermal array

**Target:** Read all 64 pixels at least twice per second and observe a warm-object change within 500 ms. The [thermal test still](images/Thermal_Test.jpg) and [video](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/SRS_03_HRS_04.MOV) show a changing 8×8 heat map, but no timestamped 64-value log or update-rate measurement.
</article>

<article class="requirement-card" markdown="1">
#### <span class="req-id hardware">HRS-05</span> Audio input

**Target:** At least a 20% ADC-amplitude increase between quiet and clap/voice conditions. The [microphone test still](images/Microphone_Test.jpg) and [video](https://github.com/upenn-embedded/ese5190f26-finalproject-t27/blob/main/MVP/SRS_04_HRS_05.MOV) show an audio waveform, but not the two numeric amplitudes needed to calculate that increase.
</article>

</div>

<div id="pwm-evidence" class="evidence-gallery">
  <figure><a href="images/PWM_80.jpg"><img src="images/PWM_80.jpg" alt="Oscilloscope measurement at OCR 80 showing 31.64 percent duty cycle" loading="lazy"></a><figcaption>OCR 80 · 31.64% duty</figcaption></figure>
  <figure><a href="images/PWM_160.jpg"><img src="images/PWM_160.jpg" alt="Oscilloscope measurement at OCR 160 showing 62.89 percent duty cycle" loading="lazy"></a><figcaption>OCR 160 · 62.89% duty</figcaption></figure>
  <figure><a href="images/PWM_230.jpg"><img src="images/PWM_230.jpg" alt="Oscilloscope measurement at OCR 230 showing 90.23 percent duty cycle" loading="lazy"></a><figcaption>OCR 230 · 90.23% duty</figcaption></figure>
</div>

**Still needed for quantitative HRS validation:** Record four reference distances and sensor readings, calculate each absolute error; timestamp consecutive thermal frames; measure quiet and clap/voice ADC peak-to-peak amplitudes and compute their percentage change. The three PWM captures are three settings for **one** hardware requirement, not three independently validated HRS requirements.

**Suggested criteria to agree on before another test (not measured results):** For a forward-moving rover, a **20 cm** stop threshold would give more clearance than the MVP's 10 cm display warning; confirm actual braking distance first. For thermal detection, try a pixel at least **5 °C above the measured ambient background** and verify it against a known-temperature target. For sound, log quiet ADC peak-to-peak amplitude and try a trigger at **1.2× that baseline**, then check false alarms and nearby claps/voice. Record the chosen values and the resulting measurements in the final report.

## Conclusion

<p class="section-lead">Reflect on the finished rover, the engineering process, and where the project could go next.</p>

Use this section to discuss:

- what the team learned and which accomplishments you are most proud of;
- what worked well and what had to change during development;
- any unexpected technical or project-management obstacles;
- what you would do differently with more time; and
- the most promising next step for the rover.

<footer class="report-footer">
  <strong>Team At Capacity</strong>
  <span>Yen-Chang Lee · Nikhil Sheth · Daniel Price</span>
  <a href="https://github.com/upenn-embedded/ese5190f26-finalproject-t27">View the project on GitHub →</a>
</footer>

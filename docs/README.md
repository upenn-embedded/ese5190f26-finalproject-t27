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

{% include gdrive.html id="S4be1K6JF78" %}

> **Final video checklist**
> - Demonstrate the project's key functionality in five minutes or less.
> - Make sure the link is accessible to the teaching team.
> - Record in a quiet environment so the narration is easy to understand.

## Images

<p class="section-lead">The integrated rover and a closer look at its onboard electronics.</p>

<div class="photo-grid">
  <figure>
    <a href="images/MVP_Further.png">
      <img src="images/MVP_Further.png" alt="Full view of the search and rescue rover" loading="lazy">
    </a>
    <figcaption>Integrated rover</figcaption>
  </figure>
  <figure>
    <a href="images/MVP_Closeup.jpeg">
      <img src="images/MVP_Closeup.jpeg" alt="Close-up view of the rover electronics" loading="lazy">
    </a>
    <figcaption>Electronics close-up</figcaption>
  </figure>
</div>

> **Photo checklist:** Add final views from several angles, including both the exterior and the electronics inside the enclosure.

## Specification Results

<p class="section-lead">Validation of the rover's sensing, movement, and feedback systems.</p>

### Software Requirements

<div class="requirement-grid" markdown="1">

<article class="requirement-card" markdown="1">
#### <span class="req-id">SRS-01</span> Rover control

Validates forward, reverse, left, right, and stop commands.
</article>

<article class="requirement-card" markdown="1">
#### <span class="req-id">SRS-02</span> Obstacle safety

Validates automatic stopping when an obstacle enters the safety range.
</article>

<article class="requirement-card" markdown="1">
#### <span class="req-id">SRS-03</span> Thermal detection

Validates detection of a potential person from the thermal sensor data.
</article>

<article class="requirement-card" markdown="1">
#### <span class="req-id">SRS-04</span> Sound detection

Validates detection of sound events above the configured threshold.
</article>

<article class="requirement-card" markdown="1">
#### <span class="req-id">SRS-05</span> Status display

Validates LCD status updates and the **PERSON FOUND** alert behavior.
</article>

</div>

> **Validation needed:** For at least three software requirements, report the measured result and include proof such as a video, photo, log, or oscilloscope capture.

### Hardware Requirements

<div class="requirement-grid" markdown="1">

<article class="requirement-card" markdown="1">
#### <span class="req-id hardware">HRS-01</span> Motor PWM

Validates PWM motor speed control using an oscilloscope.
</article>

<article class="requirement-card" markdown="1">
#### <span class="req-id hardware">HRS-02</span> Drive system

Validates forward and reverse operation of the four-motor drivetrain.
</article>

<article class="requirement-card" markdown="1">
#### <span class="req-id hardware">HRS-03</span> Distance sensing

Validates ultrasonic measurements across the required operating range.
</article>

<article class="requirement-card" markdown="1">
#### <span class="req-id hardware">HRS-04</span> Thermal array

Validates acquisition of the 8×8 thermal sensor data.
</article>

<article class="requirement-card" markdown="1">
#### <span class="req-id hardware">HRS-05</span> Audio input

Validates the microphone's analog output and ADC response.
</article>

</div>

> **Validation needed:** For at least three hardware requirements, report the measured result and include proof such as a video, photo, log, or oscilloscope capture.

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

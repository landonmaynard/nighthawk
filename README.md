
<div align="center">

# N I G H T H A W K

**A Student Designed High-Power Rocket**

*Mechanics · Avionics · Software*

![Nighthawk Concept](docs/media/images/nighthawk-banner.png)

<sub>Concept visualization of Nighthawk</sub>

</div>

---

## The Project

Nighthawk is my independently developed Level 1 high-power model rocket, combining mechanical design, electronics, and software. My main technical goal is to earn my Level 1 rocketry certification, but I also want to create something I'm genuinely proud of: a rocket that's thoughtfully designed, feature-rich, and polished from the electronics to the finished appearance.

## Design & Simulation

Nighthawk takes its name and visual inspiration from the Lockheed F-117 Nighthawk. I wanted to capture the aircraft's angular geometry and sleek black appearance while developing a functional high-power rocket.


<p align="center">
  <img src="docs/media/images/nighthawk-cad.png" alt="Nighthawk CAD" width="100%">
  <br>
  <sub><i>Nighthawk 3D assembly modeled in Onshape.</i></sub>
</p>

<p align="center">
  <img src="docs/media/images/simulation.png" alt="Nighthawk Simulation" width="100%">
  <br>
  <sub><i>Nighthawk flight simulation in OpenRocket.</i></sub>
</p>


## Electronics & Software

Right now I'm putting together the flight electronics using a Teensy 4.1, an ExpressLRS radio link, and sensor breakouts (barometer, GPS, magnetometer, voltage/current, and high-g IMU). The plan is to have it transmit to a Python script that can display live telemetry and announce important aspects (inspiration from KATE). It's also using a custom packet format I'm developing that should be ultra-efficient for this type of data.

## Progress & Roadmap

- [x] Modeled the rocket in Onshape and ran OpenRocket sims
- [x] Updated the parts list and checked prices
- [ ] Fixed issues from the design review
- [ ] Finalize fin shape and avionics sled
- [ ] Order parts and build the rocket
- [ ] Get all sensors transmitting and logging

[View the full project roadmap →](docs/roadmap.md)

## Funding & Support

### Sponsors

- **$400 - Vern Knowles and Multitronix**
- **$250 - Dmitriy Yavid**
- **$100 - Aaron Clarke and Embedded Systems Consulting**
- **$50 - Robert Yarbrough**

### Material Contributions

- **Richard Grimmett** — Avionics sensors
- **[b2 Rocketry Co.](https://b2rocketry.com)** — Recovery parachute

Thank you so much to everyone supporting this project through funding, materials, and even technical advice. I never thought I would reach my funding goal, let alone as quick as I did (10 DAYS!). I'm so grateful for the opportunity your support has given me to continue building this project out.
[View the detailed budget and bill of materials →](budget/bom.csv)

I'm Landon Maynard, a high school student from Idaho.
For questions, contact me at **[landonmaynard13@gmail.com](mailto:landonmaynard13@gmail.com)**.


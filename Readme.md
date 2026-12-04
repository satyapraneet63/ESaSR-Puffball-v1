# Puffball v1: a soft robot for cute aggression

Satya Praneet Challapilla · Group B · Embedded Systems and Soft Robotics · 2026/27

Full code, test sketches, sensor logs and this report are also published at github repository:[ essr-puffball-v1](https://git.arts.ac.uk/s-challapilla0220261/essr-puffball-v1/)

## 1. Purpose and context

Puffball v1 is a soft robot with a palm-sized body (an 80 mm ball), built as an outlet for cute aggression. It is characterised as a helpless, waddling victim. It has a fabric-on-foam dome on top, which is the squeeze interface, and four pneumatic silicone legs. People press, pinch and push the dome down, and it answers with a chirp. The feeling I want people to have is amusement and a little pity.

I started with the idea of an anxiety-calming toy. I thought it to be squid-like, with PneuNets tentacles that grip and squeeze you, for reassurance. It had the same aim as the *Haptic Creature*, developed for companionship and anxiety management (Yohanan and MacLean, 2009). I was advised to think more and expand the scope, so I considered locomotion and sensing. I kept the zoomorphic theme so it has four smooth silicone legs,  rounded body and a dome.

Then I asked who squeezes small creatures, and why. Most commonly, a kitten or a hamster out of cute aggression. That flipped my perspective, from a robot that squeezes you to a robot that gets squeezed, and the emotion, from anxiety to cute aggression. I looked up different papers on that theme. Intense positive feelings towards cute things are often expressed through aggressive-adjacent behaviour, which may help people recover from being overwhelmed (Aragón et al., 2015). Neural evidence ties cute aggression to both the brain's reward and emotion systems (Stavropoulos and Alba, 2018). Cuteness is also a common design outcome in zoomorphic robots (Voysey et al., 2025).

The touch-based companion robots I looked at are built for comfort, and their responses are gentle. The *Haptic Creature*, a big inspiration, shows its state by stiffening its ears, purring and breathing (Yohanan and MacLean, 2011). *Qoobo* (Yukai Engineering, no date) and *Moflin* (Casio, no date) are furry companions. I wanted Puffball to respond clearly and loudly to the squeeze.

I set the feature scope for Version 1 accordingly: the squeeze reaction first, walking second, reaction to sound stimulus last.

|v1 goal|Status|
|---|---|
|Squeeze sensing (Fabric sensor) |Met: characterised, logged, thresholds tuned|
|Squeeze reaction (Piezo) |Met: chirp and LED bar (one reaction, not the planned two)|
|Pneumatic legs|Met: four legs inflate and deflate on command|
|Walking gait|Partly: code written, untested on final hardware. Body wobbles |
|Sound trigger|Dropped for v1, as planned (last in priority)|

## 2. How it works

Puffball v1 has five subsystems. The Arduino Uno R4 WiFi, pumps and valves sit off the body, joined to it by an umbilical cord of pipes and wires.

| Subsystem | Components | Key values |
|---|---|---|
| Sensing | Knitted conductive fabric in a voltage divider, read on A0 (10-bit) | 1.5 MΩ fixed resistor. ADC reads ON 150 / OFF 50 |
| Actuation | 2 diaphragm pumps, 2 manifolds, 4 × 3-way valves, 4 cast silicone legs | Valves and deflate pump on 5 V 3 A. Inflate pump on 12 V |
| Switching | 6 × IRL540N logic-level MOSFETs, low-side | 220 Ω gate resistor, 10 kΩ pull-down, flyback diode each |
| Control | Arduino Uno R4 WiFi. Layered, non-blocking code | Pump, Leg, Pneumatics, Behaviour, Gaits |
| Output | Piezo, LED matrix | Rising chirp 1.8–4.2 kHz. Squeeze-strength bar |

**Sensing.** I built the squeeze sensor as a separate module from the locomotion. The circuit is a simple voltage divider, with the fabric sensor as one of the resistors. The Arduino reads voltage, not resistance, so the divider turns the fabric's change in resistance into a change in voltage. The other resistor starts from `√(Rmax × Rmin)` of the fabric's resistance, to maximise the measured swing. The analog input reads the voltage as 0–1023 for further processing.

<div style="page-break-before: always"></div>
<table><tr>
<td><img src="assets/IMG_6088.jpg" width="450"></td>
<td><img src="assets/Fig3b.png" width="375"></td>
</tr></table>


*Fig. 1: Left, the knitted conductive fabric clipped to the Arduino. Right, the voltage divider it sits in.*

**Actuation.** Locomotion is pneumatic. Two pumps feed two manifolds, inflate and deflate, which sit in parallel to four 3-way valves. Each valve connects its leg to one manifold at a time (Fig. 2). Inflating a leg extends it.

<div style="page-break-before: always"></div>
<table><tr>
<td><img src="assets/Fig2a.png" width="550"></td>
<td><img src="assets/Fig1.jpeg" width="300"></td>
</tr></table>

*Fig. 2: Left, the pneumatic layout: dotted lines are each valve's choice of manifold; solid lines are always connected. Each 3-way valve joins its leg to one manifold at a time and never closes. Right, the valves, pumps and Arduino on the bench. (first four-valve build, 16 Nov, H-bridge stage)*

**Switching.** Each valve and pump is switched by an IRL540N MOSFET on the low side (Fig. 3). It is logic-level, so it switches fully on from the Arduino's 5 V output. Valves and pumps are coils, and a coil kicks back a voltage spike when it switches off, so each has a flyback diode across it to protect the MOSFET. The pull-down holds the gate off while the Arduino boots.

<div style="page-break-before: always"></div>
<img src="assets/Fig2.png" width="325">

*Fig. 3: One switching channel. Each of the six loads (valves on pins 13, 12, 11, 10. Inflate pump on pin 6. Deflate pump on pin 5) has its own MOSFET wired this way.*

**Control.** The code is non-blocking: it uses millis() instead of delay(), so legs, pumps and sensors can run together. It is split into layers: Pump, Leg, Pneumatics, Behaviour and Gaits.

<!-- [CHECK 4 Dec: Fig. 3 matches the board: diode stripe to +V, 220 Ω, 10 kΩ] -->
## 3. Key design decisions

**Shared pumps.** Two pumps serve all four legs, with one valve per leg, which kept the parts count down. Started with two 4.5 V pumps. Later the inflate pump was switched for a 12 V pump. Resulting change inconclusive.

**H-bridge to MOSFETs.** I initially started with a dual H-bridge as it was familiar to me. But I realised I was not using it for direction and speed control. I was just switching the pumps fully on and off. I consulted the technicians (Chris) and decided that a MOSFET as a switch was enough. It helped miniaturise the circuit, and it became a template, as the circuit controlling the valves is the same as the one controlling the pumps.

**Valve logic in software.** The single-leg test showed the valves were wired the other way round. I could change the plumbing or invert the logic. I chose the software fix as I did not have to redo the connections. But it means the coils stay powered at rest.

**A fabric sensor.** A knitted conductive fabric meant the body could be any soft material. Chandler confirmed it need not be cast in silicone. Rosie, in the Embroidery and Knitting workshop, lent me the fabric and advised me on the voltage divider circuit.

**The tether.** Untethered soft robots carry their own air supply (Tolley et al., 2014). For v1, I kept the pumps and power off the body and focused on a small footprint for the electronics.

v1 → v2: the 3-way valves, a design oversight (Section 5).

## 4. Iteration: the squeeze sensor

Measuring the fabric's resistance range was a challenge: it varied with the position of the croc clips and how much fabric was pinched in the jaws. I expected 1 kΩ–4 MΩ, but at rest it measured in the tens of MΩ. One clip at the centre and one on an edge reduced the range, so I measured from the diagonals for everything, to keep a semblance of consistency. The calculated divider resistor of 68 kΩ became 1.5 MΩ.

The behaviour was consistent on the graph: a clear rise in the reading from the floor whenever squeezed (Fig. 4). The values were not so. At ON 600 / OFF 400, no squeeze registered. With the piezo attached, it sometimes chirped without much input and sometimes stayed silent under pressure, as the resting value drifted between sessions (ON 350 / OFF 200). At ON 150 / OFF 50, all five squeezes registered. Two thresholds stop a reading at the line from flickering, so we get clear chirping. The resistor and the thresholds were my two dials for calibration. Averaging over one 20 ms mains cycle removed the 50 Hz hum.

<div style="page-break-before: always"></div>
<table>
<tr><td><b>22 Nov</b><br>ON 600<br>OFF 400</td><td><img src="assets/squeeze_log_20261122_210833.png" width="520"></td></tr>
<tr><td><b>27 Nov<br>16:59</b><br>ON 350<br>OFF 200</td><td><img src="assets/squeeze_log_20261127_165914.png" width="520"></td></tr>
<tr><td><b>27 Nov<br>17:01</b><br>ON 150<br>OFF 50</td><td><img src="assets/squeeze_log_20261127_170112.png" width="520"></td></tr>
</table>

*Fig. 4: Squeeze logs. 22 Nov: no squeeze registers; grey is the raw, noisy reading. 27 Nov 16:59: firm squeezes register, but the resting value wanders up to about 230. 27 Nov 17:01: all five squeezes register. From 27 Nov the reading is averaged over 20 ms, so raw and smoothed overlap.*

<div style="page-break-before: always"></div>

```C++
// Average over one 50 Hz mains cycle (20 ms): the hum cancels out
int readSensor() {
  long sum = 0;
  for (int i = 0; i < 20; i++) {
    sum += analogRead(A0);
    delayMicroseconds(900);   // ~1 ms per sample
  }
  return sum / 20;
}

// Two thresholds (ON 150, OFF 50): no flicker at a line
if (!squeezed && value > ON_THRESHOLD)  squeezed = true;
if (squeezed  && value < OFF_THRESHOLD) squeezed = false;
```
*Listing 1: Sensor reading and switching (from Testing/04_SqueezeSqueak).*

At heart, this fabric is just a variable resistor, the same class as a force-sensitive resistor. It is versatile, but not something that gives an intelligent response. Any inference is left to the designer. I can measure how hard and how long the squeeze was, but not the location or nature of the touch. It is a solid baseline and more sensors would give a more holistic picture of the touch.
RobotSweater (Si et al., 2023), a knitted skin that locates touch as well as measuring pressure, is my inspiration for expanding the scope of the fabric sensor.

## 5. Locomotion: results, limits and next steps

Locomotion was a primary feature alongside sensing. A clumsy, waddling walk is a great tool to make it read as cute and sympathetic, and to have people squeeze it. In v1, the four legs inflate and deflate in the body and it wobbles, but it currently does not walk.

A bench test of four valves and two pumps, and a single-leg test with the first cast leg, both passed. Each valve and pump was controlled from the serial monitor, with the pump time adjustable live in 100 ms steps. Creating a movement pattern on real-life pumps and valves was surprisingly hard. It came down to compounding issues with hardware, timings and design.

**Hardware.** The pumps are not terribly powerful and do not generate much air pressure, but they are sufficient to quickly inflate a leg, since it does not have much volume. The tubing is a tangle of silicone pipes, wires and valves, with six T-connectors (three per manifold), and there is pressure loss across the circuit.

**Design.** The valves are not self-sealing. A 3-way valve never closes. It joins its leg to one manifold or the other. So legs on the same side are connected through the manifold, and pressure leaks and normalises with it when the pumps stop (Fig. 2). This was a design oversight that blindsided me. The feature which helps a leg inflate quickly also makes it deflate quickly. The body is also symmetric, so any motion due to a leg or two gets cancelled by the next motion. To counteract this, we stuck tape to two legs to make it asymmetric and allow a crawl. Test inconclusive on the legs.

**Timing.** Timing the valves alongside the pumps was harder than expected. I wrote the gait logic for four legs, but it is still theoretical. It has not been run on the final hardware, and our testing window on the assembled robot was short.

**The legs.** Our first mould was a cylinder with a rounded end, and the phallic legs ballooned on inflation. We wrapped solder wire around them to restrain the sideways growth. It worked at first, but the wire is very bendy and loosened with repeated inflation and air leaked where it pressed into the silicone.. We ended up banding each leg with three zip ties, so only the tip expands and gives a push.

v1 → v2:
- Run the gait code.
- Valves that can hold a leg's air pressure.
- Fewer joints and shorter tubing.
- Accordion or telescopic legs, simulated first.
- Asymmetric legs or directional feet.
- Then an input to trigger movement: one microphone to sense a spike like a clap and make a predetermined motion, ignored while the pumps run so it doesn't hear itself.
- Then two microphones, to sense direction and turn.

## 6. Interaction and touch

Touch can harm or heal (Puig de la Bellacasa, 2009). We communicate through touch, and it holds enormous contextual meaning: a squeeze can signal excitement (Silvera-Tawil, Rye and Velonaki, 2015) or a negative, high-arousal state (Huisman, 2017). Puffball reads force only, so it cannot tell an affectionate squeeze from a hostile one. The *Haptic Creature* shows the same gap from the robot's side: people could read how intense its state was, but less so whether it was good or bad (Yohanan and MacLean, 2011).

Passers-by mostly reacted with amusement to the chirp and squeezed repeatedly, and their questions were mostly about the fabric sensor and the live squeeze chart. This was informal observation, with no recordings or personal data. One reaction to every squeeze reads as play, not pity.

Puffball also plays on empathy, as cute robots do, and cuteness in robot design has its own problems (Voysey et al., 2025). Takayuki Todo's *Dynamics of a Dog on a Leash* irritated me and I called it manipulation. It made me ask of my own work when playing on empathy is critique, and when it is just spectacle.

v1 → v2: the sensor already separates light, medium and firm squeezes (Fig. 4), so the next step is different responses to petting, holding and squeezing, and a trust spectrum built from logged interactions. At first it does not squeal until a hard press. Later, even a light touch spooks it. Then it goes from being an agent of release to an active participant, creating connection rather than a one-note feeling of pity.

## 7. My contribution and learning

I proposed the idea and the scope. I worked on the "guts" - electronics, pneumatics and code, including the squeeze sensor, its logger and the tests. Li Jiang (Alex) designed the leg mould and the body, each through four versions, and led the leg fixes, first wire and then cable ties. Hongwu Jiang (Jeff) researched and selected the materials, organised the evidence for the leg iterations, filmed our tests and built the presentation. Casting and testing the legs was a team effort. Chris in the Electronics Lab and the technicians advised on the MOSFET and pump drive. Rosie in the Embroidery and Knitting workshop lent the fabric, helped measure it and advised on the voltage divider. Chandler and Ruiyang's feedback shaped the idea.

I do not have much experience with actual fabrication, and I was surprised by the wait times and inconsistency of building something ourselves, and by how different real-life constraints are from simulated or assumed ones. When my first circuit gave no serial output, I rebuilt it one part at a time, which taught me to bring hardware up in stages. I also learned to make code modular so features can scale. My insistence on logging and graphing came from wanting to quantify interactions, and it is what made the sensor iteration objective. Testing on the assembled robot came late; next time I would plan that time with the team from the start.
Dated entries for each stage are in my Moodle contribution timeline.


## Conclusion

Puffball v1 is a working first version. Squeezing the dome makes it chirp, and its four legs inflate and deflate in the body. It wobbles but does not walk yet, because of compounding issues with hardware, timing and design. The fabric sensor is a solid baseline. It reads how hard a squeeze is, but not what is meant, and one reaction to every squeeze reads as play rather than pity.

V2 starts with valves that hold air, accordion legs and an asymmetric body. Beyond that, I want to lean into the touch-based sensing that started with a fabric sensor, and expand it through multiple sensors and greater inference from collected data.

## References

- Aragón, O.R., Clark, M.S., Dyer, R.L. and Bargh, J.A. (2015) 'Dimorphous expressions of positive emotion: displays of both care and aggression in response to cute stimuli', _Psychological Science_, 26(3), pp. 259–273. doi:10.1177/0956797614561044.
- Casio (no date) _Moflin_. Available at: https://www.casio.com/uk/moflin.(Accessed: 29 October 2026)
- Huisman, G. (2017) 'Social touch technology: a survey of haptic technology for social touch', _IEEE Transactions on Haptics_, 10(3), pp. 391–408. doi:10.1109/TOH.2017.2650221.
- Puig de la Bellacasa, M. (2009) 'Touching technologies, touching visions. The reclaiming of sensorial experience and the politics of speculative thinking', _Subjectivity_, 28(1), pp. 297–315.
- Si, Z., Yu, T.C., Morozov, K., McCann, J. and Yuan, W. (2023) 'RobotSweater: scalable, generalizable, and customizable machine-knitted tactile skins for robots', _2023 IEEE International Conference on Robotics and Automation (ICRA)_, pp. 10352–10358.
- Silvera-Tawil, D., Rye, D. and Velonaki, M. (2015) 'Artificial skin and tactile sensing for socially interactive robots: a review', _Robotics and Autonomous Systems_, 63(3), pp. 230–243. doi:10.1016/j.robot.2014.09.008.
- Stavropoulos, K.K.M. and Alba, L.A. (2018) '"It's so cute I could crush it!": understanding neural mechanisms of cute aggression', _Frontiers in Behavioral Neuroscience_, 12, 300. doi:10.3389/fnbeh.2018.00300.
- Todo, T. (2025) _Dynamics of a Dog on a Leash_ [installation]. Available at: https://ars.electronica.art/panic/en/view/dynamics-of-a-dog-on-a-leash-23838ddb450c8091a7cefbf322daeec4 (Accessed: 3 December 2026).
- Tolley, M.T., Shepherd, R.F., Mosadegh, B., Galloway, K.C., Wehner, M., Karpelson, M., Wood, R.J. and Whitesides, G.M. (2014) 'A resilient, untethered soft robot', _Soft Robotics_, 1(3), pp. 213–223. doi:10.1089/soro.2014.0008.
- Voysey, I., Baillie, L., Williams, J. and Herrmann, M. (2025) 'The prevalence and potential problem of cuteness in zoomorphic robots', _ACM Transactions on Human-Robot Interaction_, 15(2), article 26. doi:10.1145/3767724.
- Yohanan, S. and MacLean, K.E. (2009) 'A tool to study affect touch: goals & design of the Haptic Creature', _CHI '09 Extended Abstracts on Human Factors in Computing Systems_ (Works in Progress). Boston, MA, pp. 4153–4158.
- Yohanan, S. and MacLean, K.E. (2011) 'Design and assessment of the Haptic Creature's affect display', _Proceedings of the 6th ACM/IEEE International Conference on Human-Robot Interaction (HRI '11)_, pp. 473–480. doi:10.1145/1957656.1957820.
- Yukai Engineering (no date) _Qoobo: a tailed cushion that heals your heart_. Available at: https://qoobo.info/index-en/.(Accessed: 29 October 2026)

## Declaration of AI use
AI was used during this project as a tool. I specifically used Claude (Anthropic).
It was used to help me break down the conceptual idea to actionable tasks and was used to log my progress to help with the timeline.
It was used to find sources during literature research during the project.
AI was also used to generate citations in Harvard formatting.
It helped me assemble the draft report from my own logs and writings. The final report was rewritten and edited by me.
AI generated code was used during iterations, debugging and testing of the individual modules of the project.
It was used to advise on circuit design.
AI-generated code that was used and schematic figures were checked against the hardware and can be defended by me.

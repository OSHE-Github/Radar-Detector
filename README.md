<div align="center">

![Michigan Tech Open Source Hardware](Media/oshe-logo.png)

# OSHE Wifi (Radar) Detector

**Fall 2026**  
**Evan Howard, Jordan Chopskie, Hank Van Ast**

![Main Wifi (Radar) Detector](Media/detector-front.jpg)

</div>

> [!NOTE]
> **Current Project Status:** *Completed Prototype & Characterized (Fall 2026)*

---

## Table of Contents
- [Documentation](#documentation)
- [Repository Structure](#repository-structure)
- [Executive Summary](#executive-summary)
  - [Core Techniques](#core-techniques)
  - [Development This Semester](#development-this-semester)
  - [Impact](#impact)
  - [Spring 2026 Work](#spring-2026-work)
- [Project Description](#project-description)
- [Methodology](#methodology)
  - [RF PCB Design](#rf-pcb-design)
  - [Antenna](#antenna)
  - [Front-End](#front-end)
  - [Powering This Device](#powering-this-device)
  - [Driving the Meter](#driving-the-meter)
  - [Programming](#programming)
- [Bill of Materials](#bill-of-materials)
- [Tools Used](#tools-used)
- [Assembly Instructions](#assembly-instructions)
- [Characterization Data](#characterization-data)
- [Future Work](#future-work)
- [Sponsors / Acknowledgements](#sponsors--acknowledgements)
- [References](#references)
- [License](#license)

---

## Documentation

| Document / Section | Link |
|---|---|
| Design Decisions & Methodology | [Methodology](#methodology) |
| Bill of Materials (BoM) | `[PLACEHOLDER: Link to BOM file]` |
| PCB Assembly & Flashing | [Assembly Instructions](#assembly-instructions) |
| Characterization Data | [Characterization Data](#characterization-data) |
| Future Work | [Future Work](#future-work) |

---

## Repository Structure

> **TODO:** Update the folder paths and descriptions below to match the exact directories in this repository.

| Folder | Contents |
|---|---|
| [`BoMs/`](BoMs) | `[PLACEHOLDER: Bill of Materials spreadsheet]` |
| [`Hardware/`](Hardware) | `[PLACEHOLDER: 3D-printed case/stand CAD/STL files & Gerber files]` |
| [`KiCad/`](KiCad) | `[PLACEHOLDER: KiCad schematic and RF PCB layout files]` |
| [`Media/`](Media) | PCB/Schematic renders, photos, and IDE screenshots |
| [`Software/`](Software) | `[PLACEHOLDER: Arduino Nano firmware (.ino)]` |

---

## Executive Summary

The goal of this project was to develop a fully open-source radar detector that can be easily replicated by others. This radar detector will collect the Ka, K, or X band signals and be able to break them down into a signal that some of our electronics can detect and inform the user that these signals are present. We made a lot of progress on research and developing a solution that was way too expensive and did not make sense to continue with this project. A revised goal was set and that was to keep all the same specifications except for the frequency detected. So we landed on 2.4GHz which is the operation frequency of wifi.

### Core Techniques
The main technique for the wifi detection was collecting the signal with a 2.4GHz antenna connected through SMA, which is then routed into an AD8317 (RF demodulating logarithmic amplifier) which returns a 0.4–1.6VDC signal based on the strength of the selected frequency. This could be easily routed into an Arduino Nano's ADC after we set the sampling rate of the AD8317.

### Development This Semester
This semester we breadboarded a new circuit for the radar detection based on the module we found at the end of last semester. Once we developed a PCB and did some testing with the module that gave us no clear results we realized we might need to switch things up. So we reached out to our advisor around the half way point and we landed on reducing the RF frequency to 2.4GHz. We developed a whole PCB to collect and process the signal, we coded the Arduino nano to handle this, used our device to interface with a very old volt-ammeter to display the "presence" of wifi energy in the area of the device, and created a 3D printed case to button everything together.

### Impact
By creating an open source wifi detector, hobbyists will be able to take this design and repurpose it into whatever case they may need to work with Wifi signals. Building this device could also be a good introduction into RF signal processing and RF PCB design.

### Spring 2026 Work
During the Spring 2026 semester, the Open Source Hardware Enterprise (OSHE) team focused on designing and building a fully open-source Ka-band (26.5–40 GHz) radar detector structured around a two-PCB vertical stack and a custom CNC-machined 6061 aluminum horn antenna with a WR-28 waveguide. To validate the antenna prior to fabrication, the team ran electromagnetic simulations using openEMS and GNU Octave to analyze its reflection coefficient ($S_{11}$), impedance matching, and far-field directivity. On the RF PCB incoming Ka-band signals enter through a 2.92 mm coaxial connector, pass through an amplifier and an etched microstrip bandpass filter, and feed into a mixer. Because direct Ka-band synthesizers are cost-prohibitive, the team engineered a custom Local Oscillator chain generating 33.3–35.9 GHz: a Texas Instruments LMX2592 fractional-N PLL synthesizer (referenced to a 100 MHz crystal oscillator) drives a MACOM MAAM-011100-TR1000 amplifier and two frequency-doubling stages built from antiparallel pairs of MACOM MA4E1317 GaAs PIN diodes, separated by custom microstrip bandpass filters, quarter-wave stubs, and a final Mini-Circuits PMA3-15453+ amplifier.

To process the down-converted Intermediate Frequency (IF) signal (100 MHz–2.7 GHz) produced by the mixer, the team implemented a multi-stage amplification and filtering chain designed to raise the signal from roughly -110 to -130 dB above the -45 dB threshold of an AD8314ARMZ RF detector. This chain begins with a low-noise PMA-5451+ amplifier to establish a low system noise floor, followed by three high-gain ERA-3+ amplifiers separated by 3 GHz LC low-pass filters. Beneath the RF board, the custom Control Board manages power distribution via USB-C, buck converters, LDOs, and negative voltage rails, while housing a Teensy 4.1 microcontroller. The Teensy 4.1 was programmed through the Arduino IDE to configure the LMX2592 synthesizer over SPI—monitoring its MUXOUT pin with automatic retries to verify PLL lock—and to read the AD8314ARMZ's 0–1 V analog output to trigger an alert LED whenever a signal exceeds a 0.3 V threshold.

In parallel, because shipping delays on the CNC-machined antenna and waveguide prevented full Ka-band testing before the semester checkpoint, the team developed a low-cost K-band prototype on a breadboard using a 24 GHz CDM324 Doppler radar module, a 100x op-amp gain stage, an Arduino Nano, a 0.91-inch OLED display, a buzzer, and an LED. Proof-of-concept testing with a standard-issue Genesis K-band police radar gun demonstrated that the breadboarded unit could detect radar at close range during the gun's calibration cycle, though it required further tuning and refinement. Ultimately, evaluating the Spring 2026 work made it clear that the Ka-band architecture—totaling over $641 in specialized RF components, Rogers PTFE boards, and precision hardware—was too expensive and difficult to replicate as an accessible open-source project. As a result, the team pivoted away from police radar frequencies in the following semester to focus on detecting 2.4 GHz WiFi signals, preserving the core RF sensing methodology while enabling the use of standard PCB substrates and significantly more affordable components.

---

## Project Description

This project aims to develop an open-source wifi detector that can be easily replicated and modified by others. This device can be used to detect the RF energy spikes in a room, and the user can decide what to do with this, whether that is determine the coverage of your network in a room or whatever else you can think of.

<div align="center">

| Front View | Rear / Enclosure View |
| :---: | :---: |
| ![Main Wifi Detector Front](Media/detector-front.jpg) | ![Main Wifi Detector Back](Media/detector-back.jpg) |

*Figure 1: Main Wifi(Radar) Detector Images*

</div>

---

## Methodology

### RF PCB Design
The most important thing to think about working with high frequencies is the amount of parasitic inductances that can be caused by them. Here are the main ideas focused on for this wifi detector's design:
- Via fencing around the traces
- GND vias placed near GND pads on devices
- Traces sized to meet 50 ohms of impedance to match
- Decoupling capacitors placed as close as possible to respective pads

One thing to note is that as the frequency gets lower you can get more freedom, so since we switched to 2.4GHz we could use a more standard dielectric instead of a more expensive special kind. All of the techniques mentioned are shown in the figure below.

<div align="center">

![RF PCB Section](Media/rf-pcb-section.png)

*Figure 2: RF PCB section*

</div>

### Antenna
For the antenna, since we are just detecting wifi, we landed on a 2.4GHz centered antenna shown below (**Taoglas GW.26.0151**, DigiKey Part Number `931-1063-ND`, RP-SMA Male). The reason a single SMA connected antenna was chosen is primarily due to signal gain and noise. Other considerations included microstrip antennas of varying styles (for example a meander antenna) however these were not tested as it was deemed too challenging to test and confirm their viability before ordering the pcb. The choice of single band antenna will be shown in the front end design since we are only using 1 AD8317 that operates at 2.4GHz. If you wanted to detect dual band 2.4 and 5GHz you would need to include a second antenna and a second AD8317.

<div align="center">

![Wifi Antenna](Media/wifi-antenna.png)

*Figure 3: Wifi antenna*

</div>

### Front-End

#### The AD8317
We chose this neat device over any other demodulating logarithmic amplifier because it takes any frequency from 1–10GHz and breaks it down into a readable 0.4–1.6V based on the strength of the signal. This makes the device very configurable for future expansions like 5GHz, and we can configure this to our specifications using the CLPF and TADJ pins on the device. In our case we needed to detect 2.4GHz rf signal from our antenna.

<div align="center">

![AD8317 Schematic](Media/ad8317-schematic.png)

*Figure 4: AD8317 schematic*

</div>

#### CLPF Pin
Between the CLPF Pin and GND you put a capacitor ($C_{FLT}$) of a chosen value if you want to select a specific output rate. We chose a 100nF cap based on this equation below when we wanted a video bandwidth of around 1kHz to make something that is easily readable by the Arduino nano we use.

$$C_{FLT} = \frac{1}{(2\pi \times 1.5\text{ k}\Omega \times \text{Video Bandwidth})} - 3.5\text{ pF}$$

<div align="center">

![CFLT Calculation](Media/cflt-calc.png)

*Figure 5: CFLT calc*

</div>

#### TADJ Pin
Between the TADJ pin and GND you put a resistor ($R_{\text{TADJ}}$) of a chosen value to select the RF frequency that is being collected at the input. Shown in the table below. We needed 2.4GHz to be collected so we landed on a value of 8.06kΩ.

| Frequency | Recommended $R_{\text{TADJ}}$ |
|---|---|
| 50 MHz | 18 kΩ |
| 100 MHz | 18 kΩ |
| 900 MHz | 18 kΩ |
| 1.8 GHz | 8 kΩ |
| 1.9 GHz | 8 kΩ |
| 2.2 GHz | 8 kΩ |
| 3.6 GHz | 8 kΩ |
| 5.3 GHz | 500 Ω |
| 5.8 GHz | 500 Ω |
| 8 GHz | Open |

<div align="center">

![RTADJ Selection Table](Media/rtadj-table.png)

*Figure 6: RTADJ selection table*

</div>

This device is very easily configurable using these pins and can really be edited for any frequency use case as long as you have a compatible receiver and components! A very dynamic little device.

### Powering This Device
Everything on this PCB is powered by 5V. For simplicity and universal use we opted to include a USB-C connection (`USB4125-GF-A-0190`) so we only needed a very simple circuit with 2 5.1k ohm pull down resistors, appropriate fusing (`1206L050/15YR`), and some filtering from a TVS diode (`SMF6.0A`) for spikes. There is also a power indicator light (`CR1`). This is all shown in figure 7 below.

<div align="center">

![USB-C Power Circuit](Media/usbc-power-circuit.png)

*Figure 7: USB-C power circuit*

</div>

### Driving the Meter
The meter that was used as an output display was a Central Scientific Company DC Volt-Ammeter from Pre-WWII (approx). This particular unit has an internal resistance of 183 Ohms which is relevant for controlling it. Given that an arduino nano operates its GPIO pins on 5 volt logic it can be estimated that this meter will never draw more than 28 milliamps of current. The safe maximum operating limit of a single GPIO pin is 50 milliamps. The maximum combined limit of all GPIO is 200 milliamps. The recommended working maximum is 20 milliamps. Driving this meter directly with no external power source or isolated switching is slightly outside the recommendations but within the safe maximums.

<div align="center">

![CENCO Volt-Ammeter](Media/cenco-volt-ammeter.jpg)

*Figure 8: CENCO Volt-Ammeter*

</div>

To keep the meter from browning out the nano an array of resistors in parallel and connected to multiple GPIO pins was used. After some fiddling and napkin sketching this method allowed for fine tuned control of the output voltage given the correct combo of pins was used.

<div align="center">

![Dunkin Bag Napkin Sketch](Media/dunkin-napkin-sketch.jpg)

*Figure 9: Dunkin Bag Napkin Sketch*

</div>

An unexpected issue was also solved here; the voltage output from a GPIO pin is only 5 volts at no current and drops as current rises. This is to be expected from a microcontroller that was never intended to be a power source but in our case it made display through voltage measurement slightly more challenging. After more napkin sketching and fiddling with the resistors we were able to get the voltmeter to go as high as 4 volts after which adding more GPIO pins would no longer increase the voltage.

### Programming
We switched back to an Arduino nano from the teensy 4.1 because we no longer needed so much processing power for this project with the switch to wifi. Also the Arduino is a lot cheaper and a lot more user friendly.

For the programming of the Arduino Nano we took a fairly simple running average of the output from the AD8317 to the ADC and used this value to dictate when there is a spike in RF energy. For the board in its current state this can be used to set a threshold for a buzzer to go off, or send information to the connected screen.

For the use case of driving the really old volt meter, we utilized 4 of the digital pins on the arduino to set off 9 different states based on what the average voltage is, and these state values can be changed based on the average noise of your environment.

```cpp
// -------------------------------------
// METER VOLTAGE THRESHOLDS
// Lower voltage = higher meter state
// -------------------------------------
const float thresholds[9] = {
  1.60, // State 1
  1.56, // State 2
  1.51, // State 3
  1.45, // State 4
  1.39, // State 5
  1.29, // State 6
  1.16, // State 7
  1.00, // State 8
  0.80  // State 9
};

// -------------------------------------
// METER OUTPUT COMBINATIONS
// Bits correspond to D5 D4 D3 D2
// -------------------------------------
const byte meterStates[10] = {
  0b0000, // State 0: None
  0b0010, // State 1: D3
  0b0101, // State 2: D2, D4
  0b0011, // State 3: D2, D3
  0b0111, // State 4: D2, D3, D4
  0b1000, // State 5: D5
  0b1001, // State 6: D2, D5
  0b1010, // State 7: D3, D5
  0b1011, // State 8: D2, D3, D5
  0b1111  // State 9: All HIGH
};
```

<div align="center">

![Threshold Settings in Code](Media/code-thresholds.png)

*Figure 10: Threshold settings in the code*

</div>

---

## Bill of Materials

> **TODO:** Replace the placeholder below with the direct link to your BOM file in this repository.

Visit `[PLACEHOLDER: Link to BOM]` for the full Bill of Materials for this project.

---

## Tools Used

### Software
| Software | Cost |
|---|---|
| GitHub | Free |
| KiCad | Free |
| OpenSCAD | Free |
| Arduino IDE | Free |

### Hardware
| Tool | Estimated Cost |
|---|---|
| Soldering Iron | ~$50 |
| Multimeter | ~$30 |
| Tweezers | ~$5 |
| Solder Paste | ~$15 |
| 3D Printer | Depends |
| Reflow Oven *(optional)* | $150–$500 |
| Manual Pick and Place *(optional)* | $500–$5,000 |

---

## Assembly Instructions

### 1. Gather Materials
- Refer to the BOM for parts on the GitHub (`[PLACEHOLDER: Link to BOM]`).

### 2. Order the PCB
- PCB gerber files can be found on the GitHub (`[PLACEHOLDER: Link to Gerbers]`).
- We used **JLCPCB**.

### 3. Solder Parts to Board
- **If using Reflow oven:**
  - Place all SMD components on appropriate solder paste for the oven.
  - After you reflow all SMD components: solder on the SMA connector, pins for the Arduino Nano, the buzzer, etc.
  - Clean up any pins that may have bridged connections (especially on the AD8317).
- **If hand soldering:**
  - Start with the AD8317 and work out from there with all of the small components.
  - If inexperienced with hand soldering small components, look into YouTube tutorials on best methods for the specific footprint.

### 4. Flash the Code to the Arduino Nano
- Arduino code is provided in the GitHub (`[PLACEHOLDER: Link to Software folder]`).
- Download the newest version of Arduino IDE: https://www.arduino.cc/en/software/
- Download the **Arduino AVR Boards** library:

<div align="center">

![Arduino AVR Boards Library](Media/arduino-avr-boards.png)

</div>

- Select the **Arduino Nano**:

<div align="center">

![Select Arduino Nano in Arduino IDE](Media/arduino-select-nano.png)

</div>

- Finally, make sure you have the right COM port and board selected and click **Upload**:

<div align="center">

![Arduino IDE Upload Button](Media/arduino-upload-button.png)

</div>

### 5. Print Out the Case
- The files for the case can be found in the Hardware section (`[PLACEHOLDER: Link to Hardware folder]`).
- We created the case and stand to drive this old meter.
- Modify the case however you need for your use case.

### 6. Getting the Noise Level in the Room
You can test either way. We have it set up for serial monitor testing. Since we are using the old meter as a display for this project we did not include code for the display.

- **If using Arduino serial monitor:**
  1. Power Arduino from your laptop.
  2. Flash the code we provided.
  3. Open the serial monitor and you will see a running average of the room.
  4. Edit the threshold values or display values to your liking based on these findings.
- **If using display:**
  1. Repurpose the program so that you can get the current running average displayed.
  2. Flash your code and then unplug your computer from the Arduino.
  3. Power the device by USB-C and go to the area you will be testing.
  4. Edit the threshold values or display values to your liking based on these findings.

---

## Characterization Data

We tested the average voltage output in an area in the woods with very little wifi activity. When testing this the high point was around **1.6V** and when we sent out Wifi energy from our devices it dropped all the way down to **0.5V** average which is very close to the absolute minimum.

---

## Future Work

There are many directions you could take for this project. If you want to add 5GHz compatibility you could include a second 5GHz antenna and second AD8317 setup for this frequency. This could also be modified for many different use cases other than driving an old volt-ammeter. For example, most LCD and small OLED displays are very easy to drive from an arduino and the USB-C power source is more than enough to support them as well. This is meant to be a device you can modify to your liking.

---

## Sponsors / Acknowledgements

- **The Miller Fund**

---

## References

1. "Nano," *docs.arduino.cc*, https://docs.arduino.cc/hardware/nano/ (accessed Nov. 12, 2026).
2. M. Yamamoto, "AD8317 1mhz~10ghz RF log ampを試してみる｜Tsuyoshi Yamamoto," *note（ノート）*, https://note.com/yamamoto_amigos/n/n660a06d96dc8 (accessed Oct. 16, 2026).

---

## License
Every file in this repository is covered by one of the licenses below:

### LICENSE-HARDWARE (CERN-OHL-S v2)
All hardware design files and documentation anywhere in this repository, including this README, are licensed under the [CERN Open Hardware Licence Version 2 – Strongly Reciprocal](LICENSE-HARDWARE.txt).

### LICENSE-SOFTWARE (GNU GPL v3)
All source code, firmware, scripts, and additional software related files anywhere in this repository are licensed under the [GNU General Public License v3.0](LICENSE-SOFTWARE.txt).

### Any Additional Files
Media, Photos, Videos, and other images, documents, and files not clearly covered fall under CERN-OHL-S v2.

---
*Developed under the Michigan Technological University Open Source Hardware Enterprise ([oshe.io](https://oshe.io)).*

*OSHE Quality Standards: [Standards Checklist](https://docs.google.com/spreadsheets/d/1csbmov5Imvk_13BEx19rVKwj1BgEOQzZxlSaAJ4pj2A/edit?usp=sharing)*

*ABET Accreditation: [Checklist](https://docs.google.com/document/d/1KxXBK_V_BIsL4TcsQ3cXqV2waUZBP0PM/edit?usp=sharing&ouid=100511070471001018849&rtpof=true&sd=true)*

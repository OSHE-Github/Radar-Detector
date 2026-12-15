# OSHE WiFi (Radar) Detector

<div align="center">

![OSHE WiFi (Radar) Detector](Documents/Media/Meter_image_1.png)

</div>

## Summary

The **OSHE WiFi (Radar) Detector** is a fully open-source, easily replicable 2.4 GHz RF energy detector developed by **Evan Howard, Jordan Chopskie, and Hank Van Ast** within the **[Open Source Hardware Enterprise (oshe.io)](https://oshe.io)** at Michigan Technological University.

Originally scoped as a Ka, K, and X band radar detector, the project pivoted mid-semester to the **2.4 GHz WiFi band** to keep hardware costs accessible while preserving the core RF detection architecture. Using a 2.4 GHz antenna, an **AD8317** RF demodulating logarithmic amplifier, and an **Arduino Nano**, the device converts ambient WiFi energy into a readable analog voltage and drives an antique **Central Scientific Company (CENCO) DC Volt-Ammeter** mounted in a custom 3D-printed enclosure.

Link to full report HERE

> [!NOTE]
> **Current Project Status:** *Completed Prototype & Characterized (Fall 2026)*

---

## Documentation

| Document / Section | Link |
|---|---|
| Design & Methodology | [Technical Overview](#technical-overview--methodology) |
| Bill of Materials (BoM) | [`BoMs/`](Documents/WiFi_Detector_BOM.md) *(update link to your BOM file)* |
| PCB Assembly & Flashing | [Assembly & Setup Guide](#pcb-assembly-pcba--setup-guide) |
| Characterization Results | [Characterization & Testing Results](#characterization--testing-results) |
| References | [References](#references) |

---

## Repository Structure

| Folder | Contents |
|---|---|
| [`BoMs/`](Documents/WiFi_Detector_BOM.md) | Bill of Materials spreadsheet *(update folder name if different)* |
| [`Hardware/`](Documents/Hardware) | 3D-printed enclosure & meter stand CAD/STL files, Gerber files |
| [`KiCad/`](Documents/KiCAD) | KiCad schematic and RF PCB layout files |
| [`Media/`](Media) | PCB/schematic renders, build photos, and IDE screenshots |
| [`Software/`](Software) | Arduino Nano firmware (`.ino`) |

---

## Technical Overview & Methodology

### RF PCB Design
To minimize parasitic inductance and impedance mismatches at 2.4 GHz, the PCB layout incorporates:
- **Via fencing** around RF traces
- **GND vias** placed immediately adjacent to component ground pads
- **50 Ω impedance-matched** RF traces
- **Decoupling capacitors** placed as close as possible to their power pins

Operating at 2.4 GHz (rather than higher radar bands) allowed the use of a standard FR-4 PCB dielectric instead of a specialized, high-cost RF substrate.

<div align="center">

![RF PCB Section](Documents/Media/RF_PCB.png)

*Figure 1: RF section of the PCB layout showing via fencing and 50 Ω trace routing.*

</div>

### Antenna
We selected a single-band 2.4 GHz whip antenna (**Taoglas GW.26.0151**, DigiKey `931-1063-ND`, RP-SMA Male) to match our single AD8317 front-end. Expanding to dual-band (2.4 GHz + 5 GHz) would require a dual-band antenna and potentially a second AD8317 channel.

### Front-End (`AD8317`)
The **AD8317** converts incoming 2.4 GHz RF energy into a **0.4–1.6 VDC** signal read by the Arduino Nano's ADC (**stronger RF signals produce a lower output voltage**).

<div align="center">

![AD8317 Schematic](Documents/Media/AD8317_SCH.png)

*Figure 2: AD8317 RF front-end schematic.*

</div>

- **`CLPF` Pin (Output Bandwidth):** A capacitor ($C_{FLT}$) between `CLPF` and `GND` sets the video bandwidth:

  $$C_{FLT} = \frac{1}{2\pi \times 1.5\text{ k}\Omega \times \text{Video Bandwidth}} - 3.5\text{ pF}$$

  We used a **100 nF** capacitor (`C5`) for a ~1 kHz video bandwidth that the Arduino Nano can sample cleanly.

- **`TADJ` Pin (Frequency Compensation):** A resistor ($R_{\text{TADJ}}$) between `TADJ` and `GND` tunes the detector for the target frequency. For 2.4 GHz, we used **8.06 kΩ** (`R3`).

| Frequency | Recommended $R_{\text{TADJ}}$ |
|---|---|
| 50 MHz – 900 MHz | 18 kΩ |
| 1.8 GHz – 3.6 GHz | 8 kΩ |
| 5.3 GHz – 5.8 GHz | 500 Ω |
| 8 GHz | Open |

### Power Circuit (USB-C 5 V)
The board runs entirely on **5 V** via a USB-C receptacle (`USB4125-GF-A-0190`) with two **5.1 kΩ** CC pull-down resistors (`R5`, `R6`), a resettable fuse (`F1`, `1206L050/15YR`), a TVS protection diode (`D1`, `SMF6.0A`), and a power indicator LED (`CR1` with 240 Ω resistor `R7`).

<div align="center">

![USB-C Power Circuit](Documents/Media/Power_Supply.png)

*Figure 3: USB-C 5 V power supply schematic.*

</div>

### Driving the Antique Volt-Ammeter
The output display is an approx. pre-WWII **Central Scientific Company DC Volt-Ammeter** with an internal resistance of **183 Ω**. At 5 V, it draws up to ~28 mA—above an Arduino Nano pin's recommended 20 mA working limit (though below the 50 mA absolute max per pin / 200 mA total), causing GPIO voltage sag under load.

To prevent brownouts and achieve fine needle control, we drove the meter through an array of parallel resistors connected across four digital GPIO pins (`D2`–`D5`), stepping the output up to ~4 V across 9 discrete active states.

### Programming
The Arduino Nano maintains a running average of the AD8317's ADC readings to detect RF energy spikes. These thresholds can be adjusted to match your room's ambient noise floor or repurposed to drive a buzzer or digital display:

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

---

## Bill of Materials (BoM) & Tools Used

Visit the [`BoMs/`](Documents/WiFi_Detector_BOM.md) page for the full component Bill of Materials for this project.

### Software Tools
| Software | Cost |
|---|---|
| GitHub | Free |
| KiCad | Free |
| OpenSCAD | Free |
| Arduino IDE | Free |

### Hardware Tools
| Tool | Estimated Cost |
|---|---|
| Soldering Iron | ~$50 |
| Multimeter | ~$30 |
| Tweezers | ~$5 |
| Solder Paste | ~$15 |
| 3D Printer | Varies |
| Reflow Oven *(optional)* | $150–$500 |
| Manual Pick and Place *(optional)* | $500–$5,000 |

---

## PCB Assembly (PCBA) & Setup Guide

1. **Gather Materials:** Order all parts listed in the [`BoMs/`](Documents/WiFi_Detector_BOM.md) folder.
2. **Order the PCB:** Download the Gerber files from this repository and submit them to a PCB fab house (we used **JLCPCB**).
3. **Solder Components to the Board:**
   - **Reflow Oven:** Apply solder paste, place all SMD components, and reflow. Afterward, hand-solder through-hole parts (SMA connector, Arduino Nano headers, buzzer, etc.) and inspect for solder bridges—especially around the **AD8317**.
   - **Hand Soldering:** Start with the **AD8317** and work outward to the remaining SMD components.
4. **Flash the Arduino Nano:**
   - Download the latest [Arduino IDE](https://www.arduino.cc/en/software/) and install the **Arduino AVR Boards** package via Boards Manager.
   - Select **Tools → Board → Arduino AVR Boards → Arduino Nano** and choose the correct **COM Port**.
   - Open the sketch from [`Software/`](Software) and click **Upload**.
5. **3D Print the Case:** Print the enclosure and meter stand files from [`Hardware/`](Documents/Hardware) (or modify them to fit your own display).
6. **Calibrate for Room Noise:**
   - **Via Serial Monitor (default):** Power the Nano over USB from your computer, open the Serial Monitor to observe the room's running average voltage, and tune `thresholds[]` accordingly.
   - **Via External Display:** Modify the sketch to print the running average to your display, power the unit via USB-C in the test area, and tune `thresholds[]` based on those readings.

---

## Characterization & Testing Results

The detector was tested in a wooded area with minimal ambient WiFi interference:

| Test Condition | Average AD8317 Output |
|---|---|
| Low-WiFi Baseline (Woods) | ~1.6 V |
| Active WiFi Transmission (Nearby Devices) | ~0.5 V *(near minimum floor)* |

---

## Project Sponsors
**The Miller Fund:** This project was made possible through the funding and support of The Miller Fund.

---

## References
1. Arduino, "Nano," *Arduino Documentation*, https://docs.arduino.cc/hardware/nano/ (accessed Nov. 12, 2026).
2. M. Yamamoto, "AD8317 1MHz~10GHz RF log ampを試してみる｜Tsuyoshi Yamamoto," *note（ノート）*, https://note.com/yamamoto_amigos/n/n660a06d96dc8 (accessed Oct. 16, 2026).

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

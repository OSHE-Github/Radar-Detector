# Assembly Instructions

## 1. Gather Materials

* Refer to the **Bill of Materials (BOM)** in the documents section.

---

## 2. Order PCBs

1. Use a PCB manufacturer of your choice.
2. Gerber files are provided in the GitHub repository under the Hardware section.
3. Two versions exist:

   * **Coax Antenna Style**
   * **Meander Antenna Style** (Has not been tested yet)

---

## 3. Solder Components

We went with the reflow oven route.

### 3a. If using reflow oven

1. Place all SMD components on appropriate solder paste for the oven
2. After you reflow all smd components: 
   solder on the SMA connector, pins for the arduino nano, the buzzer, etc.
3. Clean up any pins that may have bridges connections(especially on the AD8317)

---

### 3b. If hand soldering

1. Start with the AD8317 and work out from there with all of the small components
2. If inexperienced with hand soldering small components look into youtube tutorials on best methods for the specific footprint.

---

## 4. Upload Software

1. Install **Arduino IDE**.
2. upload the code from the software section to the arduino nano

---

## 5. Print out the case

1. The files for the case can be found in the Hardware section
2. We created the case and stand to drive this old meter
3. modify the case however you need for your use case

---

## 6. Getting the noise level in the room

You can test either way. We have it set up for serial monitor testing
Since we are using the old meter as a display for this project we did not include code for the display.

### 6a. If using Arduino serial monitor

1. Power arduino from your laptop
2. Flash the code we provided
3. Open the serial monitor and you will see a running average of the room
4. edit the threshold values or display values to your liking based on these findings.

---

### 6b. If Using Display

1. Repurpose the program so that you can get the current running average displayed
2. flash your code and then unplug your computer from the arduino
3. power the device by usb-C and go to the area you will be testing
4. edit the threshold values or display values to your liking based on these findings.

---

**Your Wifi detector is now ready to use!**

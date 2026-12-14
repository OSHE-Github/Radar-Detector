# WiFi-Detector

## Project Details
#### an open-source WiFi detector that can be easily replicated by others. This device can read the strength of a 2.4GHz WiFi signal in the room. Whether you want to check the coverage of your wifi or want to drive an old Volt-Ammeter from pre WWII for display we have you covered.

#### This device is powered by a standard USB-C connection, and operates entirely on 5V.

## Current State
#### The current Design includes
#### - Completed Board Centered around the AD8317 Device
#### - displays relative data based on Strength of WiFi
#### - Case that can be modified for your use case
#### - Through holes to add Buzzer and/or display

## Project Structure
#### Everything is organized in folders as follows:
#### Software - Code for the Arduino for processing the signal
#### Hardware - Gerber files for PCB, Files for the case we created
#### Documents - Assembly instructions, Bill Of Materials, Semester Report

## Tools Used
### Hardware
#### - Soldering Iron
#### - Multimeter
#### - Tweezers
#### - Solder Paste
#### - 3D Printer
#### - Reflow Oven (Optional)
#### - Manual Pick and Place (Optional)
### Software
#### - Github
#### - KiCad
#### - OpenSCAD
#### - ArduinoIDE

## Things that may need work
#### We built our design around interfacing with a very old voltmeter which you will most likely not have. There will need to be some adjustments to the PCB and/or case design based on your individual needs for this device. Also there is no support for 5GHz WiFi detection currently, this would require another AD8317 in parallel with the other with the CLPF value adjusted and a dual band WiFi antenna on the input.

## Where to Start?
#### Head to the Assembly Instructions located in the Documents Folder

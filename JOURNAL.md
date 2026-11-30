---
title: "Simple FC"
author: "Someonelse"
description: "An RP2350 based flight controller with an IMU and barometer"
created_at: "2026-10-7"
---

# October 7: Selected Parts

### About the project
For this board I chose to make a flight controller as it is something I'm sort of familiar with and have designed a couple in the past.  I chose to base it of the RP2350. I've been working with a RP2040 board I made recently and I kinda like it so I chose to go with the new chip in the series. There are some similarities so I copied over the usb c, power regulator, memory, and oscillator circuits of my previous design because if it ain't broke don't fix it.

### Memory
I did want to change up the memory to something cheaper, the memory IC on my other board is about $5 for 128MBits but I chose to stick with it because I know it works and I'm not very familiar with external memory in general.

![Memory Circuit](images/mem_circuit.png)

### Sensors
For the IMU I chose the LSM6DSM because I've used similar sensors before. For the magnetometer and barometer I chose the MMC5983MA and BMP384 respectively because I've used them before.

### Storage
I decided to add a micro sd card for data logging. At first I wasn't sure because I'm using SPI for all the senors and I didn't know how many SPI modules the RP3250 has and if it will interrupt polling the sensors. After looking into it some more the RP3250 has two SPI modules so I decided to add one. I found a socket on digikey that kicad already has a footprint for and went with it.

![First schematic draft](images/schematic-1.png)


**Total time spent: 2 hours**

# October 7: Routed Sensors and Micro SD Card

### Sensors
I looked through the datasheets of each of the sensors and routed them up accordingly. This was pretty routine but for the magnetic sensor the datasheet called for only one 1uF cap for both power pins but I decided to add one for each power pin.

![Sensors circuit](images/sensor_circuit-1.png)

### Micro SD Card
I wasn't sure how to wire up the micro sd card at first since the rp2350 can only communicate with it with spi. I found the pinout for it and added 10k pullup resistors for each pin. I didn't need a logic shifter as the mcu and the card both use 3.3v.

![Micro SD circuit](images/microsd_circuit-1.png)

**Total time spent: 1 hour**

# October 8: Switched to Buck-Boost Regulator

### Why the switch
I was thinking more about how this would work with other boards and I decided it needs a wider input voltage range and a higher output current so it can power other boards as well. So I went looking for a buck-boost regulator and found the TPS631000.

### Changes to the schematic
Kicad didn't have the symbol for the TPS631000 so I copied the symbol for the TPS63000 and made the changes myself.

![TPS63000 symbol](images/TPS63000_sym.png)

The example schematic already had the requirements I needed so I pretty much copied that and called it a day.

![TPS631000 circuti](images/TPS63000_circuit-1.png)

**Total time spent: 1 hour**

# October 8: Made MCU Power Circuit

I went to start routing up the RP2350 and started with the power circuit. After reading the datasheet I was a little confused but I started trying to recreate the example power circuit for the build in 1.1v regulator it needs.

![Power reference circuit](images/power_ref_circuit.png)

The default kicad symbol was making it confusing so I edited the symbol and grouped the power pins together to be closer to the datasheet.
![MCU power circuit](images/MCU_power_circuit-1.png)

I also changed the regulator circuit to a pull down resistor so it defaults to low power mode but can be toggled with a gpio.
![TPS63000 circuit](images/TPS63000_circuit-2.png)

**Total time spent: 1 hour**

# October 10: Routed MCU and added pin headers

### Routing MCU 

I spent a while looking at the pintout for the RP2350 so I can wire up the spi, i2c, uart, adc, and gpio correctly.

![MCU pin functions](images/MCU_pin_funcs.png)

After a few tries of reorganizing the layout I came up with this that has two SPIs, an I2c, two UARTs, four PWMs, one ADC, and a few GPIOs.

![MCU circuit](images/MCU_circuit-1.png)

I also added an ADC to read the vbus voltage and a resistor divider so it can read volages above 3.3v.

![USB circuit](images/USB_circuit-1.png)

### Pin headers

The flight controller needs pinouts so it can communicate with other boards. I added two UART headers in a special format so it can communicated with other boards I have made. I also added two I2C headers because the MCU only has two UARTs and with I2C it can communicate with many more boards. I added a serial wire debug header so it can be easily debugged and programmed. I also added one more header so it can communicate with an ESC. I then added two status LEDs, one that shows if the board is powered and another connected to a GPIO for software status.

![Pin headers](images/header_circuit-1.png)

**Total time spent: 2 hours**

# October 10: Drafted PCB layout

I added footprints to everything and opened up the pcb editor I started with the mcu in the middle and the external connections on the outside. I first tried making the headers jst but it wouldn't fit on the board well and I would have to put things on both sides.

![PCB layout 1](images/pcb-1.png)

I switched over to simple pin headers and was able to get everything to fit better.

![PCB layout 2](images/pcb-2.png)

I then started adding the rest of the chips and to make things fit I also had to move the mounting holes closer to the corners. I tried to place the magnetic sensor (the one in the corner near the micro sd) away from the power circuit to reduce noise.

![PCB layout 3](images/pcb-3.png)

**Total time spent: 1.5 hours**

# October 11: Routed power and MCU for PCB

### Routing power
Per the RP2350 datasheet I started with routing the mcu's regulator. The example layout had a power trace running between two capacitors which I couldn't do without changing the spacing tolerances in kicad. I found a way to route it but ran into problems when I then tried routing the usb and qspi traces since they are all on that same side of the mcu. I kept tweaking things until they fit although I'm a little uncomfortable with how close everything is.

![MCU power layout](images/mcu_power_pcb-1.png)

I then went and routed the power regulator. Last journal I forgot to mention I added copper pads for an additial power input other than usb. I was unable to find a place to put it closer to the regulator but I think I can get away with a longer trace for it. The regulator layout was fairly simple and wasn't to complicated.

![Power layout](images/power_pcb-1.png)

Finally I placed all the decoupling capacitors and the oscillator. The only part that gave me trouble was the oscillator. I couldn't fit it as close as I would have liked because of the micro sd card slot. After looking at the pico 2 for reference I decided it will be ok to place it a little further.

![MCU capacitors / oscillator](images/mcu_caps_pcb-1.png)

**Total time spent: 3 hours**

# October 11: Routed other ICs

I went to route together all the other circuits. First I noticed that I forgot to add the decoupling capacitors to the regulator so I did that and tried to compact it a little more.

![New power PCB](images/power_pcb-2.png)

I also forgot to add the snubber circuit to the anaglog voltage reference so I did that too. Then I added the decoupling capacitors to each of the sensors and added the pull up resistors to the micro sd card.

![Sensors PCB](images/sensors_pcb-1.png)

![Magnetometer PCB](images/magnetometer_pcb-1.png)

**Total time spent: 2 hours**

# October 12: Finished routing PCB

After routing each of the separate circuits I starting routing them all together. Once I started I noticed I forgot to wire up the interrupt pins on the schematic which I quickly fixed. At first I tried to make it a two layer board but I ran out of space. I changed it to four layers and even now it's a bit crowded around the MCU. The pico 2 gets away with easier routing because it uses 0201 isntead of 0402 capacitors which I can't do. I did make the vias smaller which helped a lot but it still took a few tries to get everything to fit. Also around the magnetometer I added a zone with no copper fill for less magnetic noise. I tried to keep most of the signal traces to one layer so I could have ground and power layers. Below is the final result with and without the copper fills.

![PCB no fills](images/pcb-4.png)

![PCB with fills](images/pcb-5.png)

**Total time spent: 2.5 hours**

# October 12: Added 3D models and silkscreen

### 3D models
To pretty up the board I went around and found the 3d files for all the components that didn't have one. While doing this I noticed that the micro sd slot was backwards. So I fixed that and reajusted the pull up resistors. 

![Micro SD PCB](images/microsd_pcb-1.png)

I then added nice silkscreen labels to all the pin headers. I tried adding nice boxes to the headers to make it more clear.

![3D back](images/3d-1.png)

I then wanted to make a label to show which direction the sensor axes are. While double checking the datasheets I noticed that the magnetometer axes aren't aligned with the IMU's so I rotated the magnetometer until they did. While the x and y axes align the magnetometer has the z axis going down while the IMU's z axis goes up. Still it's much better and makes software easier.

![Rotated magnetometer PCB](images/magnetometer_pcb-2.png)

Here's the full 3D render:

![Full 3D](images/3d-2.png)

**Total time spent: 2 hours**

# October 13: Got project ready to ship

To get this ready to ship I started making the BOM. For this I went to the symbol fields spreadsheet in kicad and digikey and copied the part name into the spreadsheet. For some of the parts like resistors and capacitors I rounded up the quantity to 10 or so. This was because the price was about the same or in some cases even cheaper. This was pretty tedious but I got it all done. I then wrote up a readme with what this project is and how it works and grabbed some screenshots for images.

![readme file](images/readme.png)

Now it's ready to ship!

**Total time spent: 2 hours**

# November 9: Wrote firmware

I got feedback for this project to reorganize the files and write firmware. I moved the kicad files into their own folder. I decided to try my hand at writing the firmware in rust. I found a rust library for the RP2350 and copied their template. I don't really know rust and I tried using this as an excuse to learn it. But I ran into so many problems on getting it to compile. I gave up on writing it in rust and started in c. This didn't take me nearly as long and I wrote up some code which will check the device id of the IMU and blink the led if it isn't right and will keep the led on if it is correct. Here's a picture of the new file structure because pictures of code are boring.

![File structure](images/folder_tree.png)

**Total time spent: 3 hours**

# November 30: Wrote sensor drivers

## LSM6DSM Driver

While I've been waiting for feedback, I started writing the firmware drivers for the sensors. I decided to write my own drivers so I can read from the sensors as fast as possible and to learn more about how the chips work. I started with the LSM6DSM. I started with the example spi code for the mcu. I went back and forth on weather to put the actual spi code into its own separate file or put it in each driver. I eventually settled on to have the functions in each of the drivers because otherwise they would need to take in a bunch of extra arguments. After that I went on to the part I least understood, writing setting to registers. I eventually got something that hopefully works with lots of bitwise operators to edit specific bits in a byte. 


```c
static void write_mask(uint8_t reg, uint8_t value, uint8_t mask) {
	uint8_t buf = 0x00;

	read_regs(reg, &buf, 1); // Read the register as it is

	buf &= ~mask; // Clear out the bits I want to change
	buf |= value; // Write the new bits

	write_reg(reg, buf); // Write the new register
}
```

To read the actual data I chose to use the FIFO so the sensor collects all the data into a single buffer, then sends an interrupt to the mcu, which then reads all the data at once. I set it up so that it reads the data after each interrupt and saves it to memory. Then when the rest of the code needs the data, it will just read the memory rather than poll the sensor each time. That way the sensor can be read as fast as possible without having to wait for the flight controller logic, and vice versa.

## MMC5983MA Driver

After writing the LSM6DSM driver I went on to writing the magnetic sensor driver. I have already modified someonelse's driver for this chip, but for an STM32. I used that driver for a reference and I copied the functions for spi and register operations. From there it was similar to the other driver. The MMC5983MA doesn't have a FIFO so I just poll it when the mcu gets an interrupt for new data. It runs on interrupts and saves the data to memory the same way as the LSM6DSM driver.

## BMP384 Driver

I started working on the BMP384 driver after the MMC5983MA driver. Again I copied the common functions I needed. I still think I should have separate spi functions, but I might move the register functions to a common file because they don't change between drivers. For the BMP384 I decided against using the FIFO for now because reading the datasheet it seems more complicated. I may go back on this later. I finished the function to poll the sensor but stopped there for now. It still needs the code to set settings and run on interrupts. The datasheet also includes example code to compensate the temperature and pressure which I will use.

![Temp comp example](images/bmp_datasheet-1.png)

**Total time spent: 5 hours**


# Noise Meter for tinySA: note and manual

Firmware modified by DC-Lab, version v1.4-356, 25 December 2026. Unofficial version: the original firmware is by Erik Kaashoek and the other tinySA authors.

![The tinySA Ultra+ with the Noise Meter page open](tinysa-noise-meter-photo.jpg)

## The change in short

Why do it? Because all you need to carry is a small, battery-powered instrument and a single cable. Connect it to the IF output of your setup and measure on the spot, right at the dish: move the feed and see straight away how it's doing.

Noise Meter shows in real time how many dB the noise from the IF of a transverter changes. It helps you find the best position of the feed of a dish pointed at the Sun, moving it by hand and watching a single number.

It starts from the official firmware V1.4354 of 13 December 2026. Everything else in the instrument works as before. Three things changed:

- the start screen has a fourth line, **Noise Meter**, below Calibration Output;
- the same function also opens from MEASURE > NOISE METER;
- the USB console has the command `measure noise_meter {frequency}`.

## What you see

![The Noise Meter page](noise-meter.png)

What you see when the feed comes into alignment: the noise rises and the number turns green. Real screenshot, signal simulated on the bench.

| On screen | Meaning |
| --- | --- |
| Large number | Level in dB relative to zero. Green while rising, red while falling, white when steady |
| Arrow | Up or down as soon as the change exceeds the measurement noise |
| MAX | Highest level reached since the last zero |
| Number next to MAX | How far you are below the maximum |
| Small line | Level in dBm, chart scale, chart duration |
| Chart | Level over time. The white line is zero, the dashed line is the maximum |

![The start screen with the Noise Meter line](start-screen.png)

![The signal falls and the maximum stays marked](noise-meter-falling.png)

Here the signal has just fallen: number and arrow are red, MAX remembers +2.17 dB and next to it you read that 2 dB are missing. This too is a bench test.

## How to use it

1. Connect the IF output of the transverter to the RF input of the tinySA. First check that there is no DC voltage on the connector and that the transverter cannot go into transmit. The input limits are printed on the instrument: +6 dBm and 5 V DC.
2. Point the dish at the Sun and leave tracking on.
3. Tap **Noise Meter** on the start screen. The page opens at 144 MHz.
4. Wait a few seconds and tap **ZERO**.
5. Move the feed a little at a time. If the number is green and the arrow points up, the direction is right.
6. When the number starts to fall you have passed the best point. Go back until the number next to MAX is close to zero.
7. Lock the feed and check that the value has not changed.

If you change anything in the chain, for example a cable or an attenuator, tap **ZERO** again.

### The three speeds

The third button on the right changes the speed. The jog wheel does it too.

| Speed | Averaging | Chart duration | When to use it |
| --- | --- | --- | --- |
| FAST | 0.3 s | 30 s | While moving the feed |
| MEDIUM | 1 s | 90 s | To refine the position |
| SLOW | 5 s | 450 s | To compare two close positions |

### The page menu

Tap the chart to open it.

| Item | What it does |
| --- | --- |
| ZERO | The present level becomes 0 dB and the maximum restarts |
| MAX RESET | Restarts only the maximum |
| SPEED | Changes the speed |
| AUTO SCALE | Fits the chart scale by itself |
| SCALE | Selects a fixed scale, from 0.1 to 10 dB per division |
| IF FREQ | Changes the IF frequency. It is remembered until you switch off |
| LNA | Switches the internal preamplifier on or off |
| EXIT | Returns to the start screen |

### Settings in use

The page measures at a fixed frequency with the 850 kHz filter, the preamplifier on and the attenuator at 0 dB. The attenuator is not automatic, so the gain does not change during the measurement. If the input level is high and the number hardly moves, try switching LNA off.

## Installation

> ⚠️ You install it at your own risk. Make the backup first: it is the only way back to exactly how your instrument was.

**Suitable instruments:** tinySA Ultra and Ultra+ only. It is not for the tinySA basic. It was tested only on an Ultra+ ZS407, hardware V0.5.4.

If you still have to buy one, this is the model we tested: [tinySA Ultra+ ZS407 at Eleshop](https://eleshop.eu/tinysa-ultra-zs-407-spectrum-analyser.html). Always check the model before ordering, because the tinySA basic has a very similar name.

> 📘 **Official tinySA guide:** [Updating the firmware](https://tinysa.org/wiki/pmwiki.php?n=Main.UpdatingTheFirmware). It also covers Ultra and Ultra+. Below are the steps for this firmware, with the backup that the official guide does not explain.

### What you need

- a PC with 64-bit Windows 10 or 11
- a USB cable that carries data, not only charging
- a short SMA cable, for the final calibration
- the tinySA battery charged

We use two free programs: **STM32CubeProgrammer** by ST brings the USB driver and makes the backup, **dfu-util** writes the firmware.

### 1. Prepare the folder and download the firmware

1. Open File Explorer, go to drive C: and create a folder called `tinysa`.
2. Download the [Noise Meter firmware v1.4-356](https://github.com/IZ0JNY/noise-meter-tinysa/raw/main/firmware/tinySA4_NoiseMeter_v1.4-356.bin).
3. Move the file `tinySA4_NoiseMeter_v1.4-356.bin` to `C:\tinysa`.

### 2. Download STM32CubeProgrammer from the ST site

1. Open the [STM32CubeProgrammer page on the ST site](https://www.st.com/en/development-tools/stm32cubeprog.html).
2. Press **Get Software**.
3. In the row for 64-bit Windows (**STM32CubePrg-W64**) press **Get latest**.
4. Accept the licence.
5. Log in with your ST account, or register. If **Download as a guest** is offered, name and email are enough.
6. If ST sends you the link by email, open the message and download from there. If it does not arrive, look in the spam folder.

ST changes this page often, so some buttons may have a different name. If the site refuses the request, switch off your VPN and try again.

### 3. Install STM32CubeProgrammer

1. Right-click the downloaded .zip file and choose **Extract All**.
2. Open the extracted folder and start the installer, whose name begins with `SetupSTM32CubeProgrammer`.
3. Go on with **Next**, accept the licence and keep the suggested choices.
4. If Windows asks to install an STMicroelectronics driver, accept: it is needed to see the tinySA.

### 4. Download dfu-util 0.11

1. Download [dfu-util-0.11-binaries.tar.xz](https://dfu-util.sourceforge.net/releases/dfu-util-0.11-binaries.tar.xz) from the official site.
2. Extract the archive. On an up-to-date Windows 11, right-click and **Extract All** is enough. On Windows 10 use [7-Zip](https://www.7-zip.org/): extract the .xz file, then the .tar file that comes out of it.
3. Open the folder `dfu-util-0.11-binaries`, then `win64`.
4. Copy the files `dfu-util.exe` and `libusb-1.0.dll` to `C:\tinysa`.

Now `C:\tinysa` holds three files: the firmware, `dfu-util.exe` and `libusb-1.0.dll`.

### 5. Put the tinySA in DFU mode

1. Switch the tinySA off.
2. Connect it to the PC with the USB cable.
3. Hold the jog wheel pressed and, without releasing it, switch it on.
4. Release the jog wheel. The screen stays black: this is normal.

![Illustration: how to enter DFU mode](install-dfu-en.png)

*Illustration, not a photo.*

### 6. Make the backup

1. Open STM32CubeProgrammer.
2. At the top right, in the menu that shows ST-LINK, choose **USB**.
3. Next to **Port** press the refresh button. A port must appear, for example USB1.
4. Press **Connect**.
5. In **Address** type `0x08000000` and in **Size** type `0x40000`.
6. Press **Read** and wait until reading ends.
7. Open the menu of the **Read** button, choose **Save As** and save to `C:\tinysa` as `tinySA_original.bin`.
8. Read again and save a second copy, `tinySA_original_2.bin`.
9. Press **Disconnect** and close the program.

![Illustration: the STM32CubeProgrammer controls for the backup](install-backup-en.png)

*Simplified illustration, not a screenshot of the program.*

Each file must be 262144 bytes long: right-click it and look in **Properties**. It also holds your calibration. Keep a copy outside this PC too.

> ⚠️ Do not use **Full chip erase** in STM32CubeProgrammer: it erases everything, including configuration and presets.

The same reading can be done from the command line, which is how we did it:

```
STM32_Programmer_CLI -c port=USB1 -u 0x08000000 0x40000 tinySA_original.bin
```

### 7. Open the command prompt in the folder

1. In File Explorer open `C:\tinysa`.
2. Click the address bar at the top, type `cmd` and press Enter.
3. A black window opens. The line must begin with `C:\tinysa>`.

Check that the two backup copies are the same:

```
fc /b tinySA_original.bin tinySA_original_2.bin
```

If it reports no differences, go on. Otherwise make the backup again.

### 8. Write the firmware

Check that dfu-util sees the tinySA:

```
dfu-util -l
```

Lines with `Found DFU: [0483:df11]` must appear. If they do not, put the tinySA in DFU mode again as in step 5 and retry.

Then copy this command into the window and press Enter:

```
dfu-util -d 0483:df11 -a 0 -s 0x08000000 -D tinySA4_NoiseMeter_v1.4-356.bin
```

Do not unplug the cable and wait for `File downloaded successfully`. A warning about the "DFU suffix" is normal.

![Illustration: the command window with dfu-util](install-write-en.png)

*Illustration with shortened text, not a screenshot.*

Do not use STM32CubeProgrammer for writing: version 2.24.0 stopped with "Operation exceeds memory limits", because it sees only 128 KB of memory.

### 9. Restart and check

1. Switch the tinySA off and on again without pressing the jog wheel.
2. The start screen must show the fourth line, **Noise Meter**.
3. In CONFIG > VERSION check that `v1.4-356` appears.

![The start screen with the Noise Meter line](start-screen.png)

### 10. Calibrate

1. Connect CAL to RF with the SMA cable.
2. Run CONFIG > SELF TEST and wait until it ends.
3. Open CONFIG > LEVEL CAL and choose the first line, **CALIBRATE 100kHz to 7.370GHz**. The frequency shown depends on the model.
4. "Calibration busy" appears while it works. Wait until it ends and remove the cable.

![The LEVEL CAL menu, with the cable between CAL and RF](level-cal-menu.jpg)

*The LEVEL CAL menu, with the cable between CAL and RF.*

![Calibration in progress](level-cal-running.jpg)

*Calibration in progress.*

If you come from an old version, the settings may return to factory values. If touch is inaccurate, use CONFIG > TOUCH > TOUCH CAL.

### If something goes wrong

| Problem | What to do |
| --- | --- |
| No USB port appears in STM32CubeProgrammer | Check that the screen is black, try another cable and another USB socket, then press refresh again |
| The PC still does not see the tinySA | Run `STM32 Bootloader.bat`, in the `Drivers\DFU_Driver` folder of STM32CubeProgrammer, and reconnect the tinySA |
| `dfu-util` is not recognized as a command | The window is not open in `C:\tinysa`, or `dfu-util.exe` is missing |
| dfu-util sees the tinySA but cannot open it | Close STM32CubeProgrammer and retry |
| Writing stops halfway | Put the tinySA in DFU mode again and repeat step 8. DFU mode works even if the firmware is incomplete |
| The screen stays black after the restart | Switch off and on without touching the jog wheel. If it stays black, write the backup back |

### If the USB port changes

Recent versions identify themselves to the PC with a different USB ID (VID 1781, PID 0A44), so Windows may assign a new COM port. The official tinySA-App accepts both. Other programs may need an update.

### Updating from the SD card

If the tinySA already runs version 1.4-245 or later, the official firmware can update without a PC. Copy the file to the root folder of the SD card and select STORAGE > MORE > UPDATE FIRMWARE. This has not been tested with this firmware yet.

### Going back

Put the tinySA in DFU mode again and write your backup file with dfu-util, from the folder `C:\tinysa`:

```
dfu-util -d 0483:df11 -a 0 -s 0x08000000 -D tinySA_original.bin
```

## What was tested

- **On the instrument:** start-up, opening the page, USB connection and LEVEL CAL on an Ultra+ ZS407.
- **In simulation:** changes of 0.5 and 1 dB read with an error of about 0.05 dB. In FAST the arrow lights up in less than 0.3 seconds.
- **Not measured yet:** the accuracy of the dB differences on the real instrument.

## Licence and credits

The firmware is free software under the GNU GPL version 3 or later, without any warranty. The tinySA firmware is by Erik Kaashoek, based on the NanoVNA work of TAKAHASHI Tomohiro (edy555) and with contributions by Dmitry (DiSlord). It uses ChibiOS by Giovanni Di Sirio and FatFs by ChaN. The Noise Meter page is by DC-Lab.

DC-Lab is not connected with the tinySA authors. For problems with this version write to info@dc-lab.it, not to the original authors. The official firmware is at [github.com/erikkaashoek/tinySA](https://github.com/erikkaashoek/tinySA).

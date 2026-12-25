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

### 1. Put the tinySA in DFU mode

Switch it off, connect the USB cable, hold the jog wheel pressed and switch it on. The screen stays black: this is normal.

### 2. Make the backup

Install STM32CubeProgrammer, select USB and press Connect. Read `0x40000` bytes from address `0x08000000` and save the file. From the command line:

```
STM32_Programmer_CLI -c port=USB1 -u 0x08000000 0x40000 tinySA_original.bin
```

The file must be 262144 bytes long. Read it twice and check that the two copies are identical. It also holds your calibration.

### 3. Write the firmware

Close STM32CubeProgrammer and use dfu-util 0.11 from the folder of the file:

```
dfu-util -d 0483:df11 -a 0 -s 0x08000000 -D tinySA4_NoiseMeter_v1.4-356.bin
```

It must end with "File downloaded successfully".

Writing with STM32CubeProgrammer 2.24.0 failed: it sees only 128 KB of memory and stops with "Operation exceeds memory limits". Reading works. Do not use full chip erase: you would lose configuration and presets.

On the test PC the tinySA in DFU mode used the STMicroelectronics WinUSB driver and there was no need to change it.

### 4. Restart and calibrate

1. Switch the tinySA off and on again without pressing the jog wheel.
2. In CONFIG > VERSION check that `v1.4-356` appears.
3. Connect CAL to RF with a short SMA cable.
4. Run CONFIG > SELF TEST, then CONFIG > LEVEL CAL.

If you come from an old version, the settings may return to factory values. If touch is inaccurate, use CONFIG > TOUCH > TOUCH CAL.

### If the USB port changes

Recent versions identify themselves to the PC with a different USB ID (VID 1781, PID 0A44), so Windows may assign a new COM port. The official tinySA-App accepts both. Other programs may need an update.

### Updating from the SD card

If the tinySA already runs version 1.4-245 or later, the official firmware can update without a PC. Copy the file to the root folder of the SD card and select STORAGE > MORE > UPDATE FIRMWARE. This has not been tested with this firmware yet.

### Going back

Put the tinySA in DFU mode again and write your backup file with dfu-util, using the same command as in step 3.

## What was tested

- **On the instrument:** start-up, opening the page, USB connection and LEVEL CAL on an Ultra+ ZS407.
- **In simulation:** changes of 0.5 and 1 dB read with an error of about 0.05 dB. In FAST the arrow lights up in less than 0.3 seconds.
- **Not measured yet:** the accuracy of the dB differences on the real instrument.

## Licence and credits

The firmware is free software under the GNU GPL version 3 or later, without any warranty. The tinySA firmware is by Erik Kaashoek, based on the NanoVNA work of TAKAHASHI Tomohiro (edy555) and with contributions by Dmitry (DiSlord). It uses ChibiOS by Giovanni Di Sirio and FatFs by ChaN. The Noise Meter page is by DC-Lab.

DC-Lab is not connected with the tinySA authors. For problems with this version write to info@dc-lab.it, not to the original authors. The official firmware is at [github.com/erikkaashoek/tinySA](https://github.com/erikkaashoek/tinySA).

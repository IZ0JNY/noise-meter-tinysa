# Noise Meter for tinySA

### 📖 [Manual in English](docs/MANUAL_EN.md) · [Manuale in italiano](docs/MANUALE_IT.md)

### 🔧 [Install it step by step, from zero](docs/MANUAL_EN.md#installation) · [Installazione passo passo, da zero](docs/MANUALE_IT.md#installazione)

### ⬇️ [Download the firmware, v1.4-356](https://github.com/IZ0JNY/noise-meter-tinysa/raw/main/firmware/tinySA4_NoiseMeter_v1.4-356.bin)

![tinySA Ultra+ with the Noise Meter page open](docs/tinysa-noise-meter-photo.jpg)

An unofficial firmware for the tinySA Ultra and Ultra+ with one more page: **Noise Meter**. It shows in real time how many dB the noise from the IF of a transverter changes, to peak the feed of a dish on the Sun.

Why do it? Because all you need to carry is a small, battery-powered instrument and a single cable. Connect it to the IF output of your setup and measure on the spot, right at the dish: move the feed and see straight away how it's doing.

![The Noise Meter page](docs/noise-meter.png)

*What you see when the feed comes into alignment: the noise rises and the number turns green. Real screenshot, signal simulated on the bench.*

- Large dB number, green while rising and red while falling
- Maximum always on screen, zero with one touch
- Chart over time, automatic or fixed scale, three averaging speeds
- Opens from the start screen at 144 MHz, any other IF can be set

| Start screen, with the new line | Signal falling, maximum still marked |
| --- | --- |
| ![Start screen with Noise Meter](docs/start-screen.png) | ![Noise Meter while the signal falls](docs/noise-meter-falling.png) |

Read the [manual](docs/MANUAL_EN.md) before installing: make a backup first. Tested only on an Ultra+ ZS407, hardware V0.5.4. Not for the tinySA basic. No warranty.

## In italiano

Firmware non ufficiale per tinySA Ultra e Ultra+ con una pagina in più, **Noise Meter**. Mostra in tempo reale di quanti dB cambia il rumore che esce dalla IF di un transverter, per ottimizzare l'illuminatore di una parabola sul Sole.

Perché farlo? Perché così ti porti dietro uno strumento piccolo, a batteria, con un solo cavetto. Lo colleghi all'uscita IF del tuo setup e misuri al volo, lì davanti alla parabola: sposti il feed e vedi subito come va.

Prima di installare leggi il [manuale](docs/MANUALE_IT.md) e fai la copia di sicurezza.

## Source code

This repository holds the complete source of the firmware, with the history of the official project. The base is the official [erikkaashoek/tinySA](https://github.com/erikkaashoek/tinySA) at commit `d17726a` (V1.4354). The published file is built from commit `ed33211`. The new page is in `continuum.c`.

ChibiOS is a submodule. The exact version used is also in `firmware/ChibiOS-source-0cfe7f5.tar.xz`.

Build with Arm GNU Toolchain **11.3.Rel1**, as the author requires:

```
git clone --recurse-submodules <this repository>
git checkout ed33211
make TARGET=F303
```

The original README is in [README_tinySA.md](README_tinySA.md).

## Licence and credits

GNU GPL version 3 or later, see [LICENSE](LICENSE). The tinySA firmware is by Erik Kaashoek, based on the NanoVNA work of TAKAHASHI Tomohiro (edy555) and with contributions by Dmitry (DiSlord). ChibiOS is by Giovanni Di Sirio, FatFs by ChaN. Some radio files are by Silicon Laboratories. The Noise Meter page is by DC-Lab.

DC-Lab is not connected with the tinySA authors. Report problems with this version here, not to them. More about DC-Lab: [dc-lab.it](https://dc-lab.it/).

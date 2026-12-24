<p align="center"><img src="brandkit/farmer.png" alt="Yellow Belly: a farmer asleep on a couch with his belly out" width="420"></p>

# Yellow Belly Clean Downsampler

Lowers the sample rate without the usual gritty aliasing. One knob: the target rate, from 44100 Hz down to 20 Hz.

**[Download the latest version](https://github.com/Yeldor/Yellow-Belly-Clean-Downsampler/releases/latest)** (Windows 64-bit, VST3)

![Screenshot](docs/screenshot.png)

## Install

1. Close your DAW.
2. Copy the `Yellow Belly Clean Downsampler.vst3` folder from the zip into `C:\Program Files\Common Files\VST3`.
3. Open your DAW and rescan plugins. In FL Studio: *Options > Manage plugins > Find more plugins*.

Every plugin in the family starts with **Yellow Belly**, so searching for that finds them all.

## Update

Press the yellow **UPDATE** button at the bottom of the plugin, then restart your DAW. The button fetches the newest
release from this page, checks its SHA-256 and swaps the plugin file. It contacts GitHub only when you press it.

## Use

- Drag the knob to set the rate. The middle of the knob is 2000 Hz.
- Click the number to type an exact rate.
- Double-click the knob to go back to 44100 Hz.

## How it works

A 6th-order Butterworth low-pass at 0.44 x the target rate removes what the lower rate can't carry. The signal is then sampled at
the target rate and joined back up with straight lines. A target above your project's sample rate leaves the rate alone.

Version 1.1.0 is a rewrite of the original 1.0.0, whose source was lost. It uses the same plugin ID, so projects saved with the
old one can load it.

## Build

Visual Studio 2022 with "Desktop development with C++" and CMake. JUCE 8.0.14 is fetched automatically.

```
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --target CleanDownsampler_VST3
```

## Licence

[AGPL-3.0](LICENSE), because it is built with the open-source edition of [JUCE](https://juce.com). Provided as is, without
warranty. VST is a trademark of Steinberg Media Technologies GmbH.

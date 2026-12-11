# NanoVNA-App — ozzysv fork

**Automatic filter markers · Interactive graph navigation · Improved offline analysis**

[![Version](https://img.shields.io/badge/version-1.2.7-blue)](CHANGELOG.md)
[![Platform](https://img.shields.io/badge/platform-Windows%20Win32-0078D4)](#building-from-source)
[![License](https://img.shields.io/badge/license-WTFPL%20v2-green)](WTFPL.txt)

NanoVNA-App is a Windows desktop application for controlling NanoVNA vector network analyzers and visualizing RF measurements. This independent fork extends the original application with automatic filter analysis, mouse-driven graph navigation and improved handling of saved measurements.

Based on **NanoVNA-App v1.1.209 (+OD18)** from [Owen Duffy's repository](https://github.com/owenduffy/NanoVNA-App). The original measurement and calibration algorithms are retained. The fork has been built and used with a NanoVNA-H4; compatibility with other instruments has not been independently verified by this fork.

## Features

### Automatic filter markers

Analyze S21 measurements directly on the logarithmic magnitude graph, either live or from a saved memory trace.

| Feature | BPF | LPF | HPF | BSF |
| --- | :---: | :---: | :---: | :---: |
| Peak S21 | Yes | Yes | Yes | Yes |
| Lower cutoff (F1) | Yes | — | Yes | Yes |
| Upper cutoff (F2) | Yes | Yes | — | Yes |
| Bandwidth (BW) | Yes | — | — | Yes |
| Center frequency (Fc) | Yes | — | — | Yes |
| Q at relative −3 dB | Yes | — | — | — |
| Notch frequency and depth | — | — | — | Yes |

- Preset cutoff levels: −3, −6, −10, −20 and −40 dB, plus a custom depth from 0.1 to 120 dB.
- Relative-to-peak and absolute cutoff modes.
- Linear interpolation between adjacent frequency samples.
- Select Live, m1–m4, or the first enabled trace as the analysis source.
- Automatic updates and caching of unchanged analysis results.

### Graph navigation

| Mouse action | Result |
| --- | --- |
| Mouse wheel | Zoom along the frequency axis (X) |
| Ctrl + mouse wheel | Zoom along the vertical axis (Y) |
| Shift + mouse wheel | Zoom both axes |
| Middle-button drag | Pan the graph |
| Middle-button double-click | Reset the view |

Zoom is centered on the cursor. Frequency views are synchronized, while vertical zoom is independent for each graph. Navigation changes the displayed view, not the instrument sweep or calibration. Explicit sweep controls remain available.

### Offline measurements and file handling

- Open saved S1P/S2P measurements in memory slots m1–m4 without connecting an instrument.
- Validate and sort imported frequency samples; reject duplicate frequencies and invalid numeric data.
- Automatically determine the frequency range from actual samples, rather than relying on header comments.
- Optionally fit all visible traces to a common frequency range.
- Preserve dots in filenames, such as `BPF.7.1MHz.s2p`.
- Retain the original memory data when an import fails.

### Interface improvements

- Native Windows window positioning and improved redraw after maximize/restore.
- Dark graph palette available with the standard Windows GUI style.
- Green highlighting of active Live and memory buttons **only in Amethyst Kamri**.
- Existing GUI styles and manual graph color customization remain available.

## Download

Visit the repository's [Releases](../../releases) page for published Windows builds, when available. The source code is also available through GitHub's **Code → Download ZIP** option.

## Quick start

1. Launch `NanoVNA-App.exe` from a complete Windows build.
2. Connect your NanoVNA and select its connection, or work offline with a saved measurement.
3. For offline analysis, right-click a memory button (m1–m4) and load a Touchstone file. Enable the memory trace.
4. Display a **Log mag S21** or combined **Log mag S11/S21** graph.
5. Right-click the graph and choose **Auto filter analysis (S21)**.
6. Select BPF, LPF, HPF or BSF, the desired cutoff level, reference mode and data source.

For automatic offline frequency range selection, use the memory button context menu:

| Auto frequency range | Fit frq to all visible traces | Behavior on file import |
| --- | --- | --- |
| Off | Off or On | Keep current frequency range |
| On | Off | Fit the newly loaded file |
| On | On | Fit all enabled traces with valid data |

Automatic fitting is disabled when the instrument is connected. Both options are saved in the application's INI settings.

## Building from source

### Requirements

- Windows with Embarcadero C++Builder.
- Win32 C++ compiler and VCL libraries.
- A valid C++Builder license (Community Edition may be used subject to its license terms).

The development build of this fork uses **C++Builder 13 Florence, Win32 Release**. The modern Win64x target is not currently supported by this fork. Use the 32-bit IDE (`bin\bds.exe`) if the 64-bit IDE hides the Win32 target.

1. Clone the repository or extract its source archive.
2. Open `NanoVNA-App.cbproj` in C++Builder.
3. Select **Windows 32-bit / Release**, using the classic Borland compiler (BCC32).
4. Run **Project → Clean**, then **Project → Build**.
5. Run the resulting executable with its required resources and runtime dependencies.

Always perform a clean build after switching versions or changing project files. If the resource compiler reports a missing `NanoVNA-App_Icon1.ico`, check the configured application icon and the included icon resources.

C++Builder: <https://www.embarcadero.com/products/cbuilder/starter/free-download>

## Analysis details and limitations

- Relative cutoff levels are measured below the sampled S21 maximum. For example, a peak of −0.7 dB gives a relative −3 dB threshold of −3.7 dB.
- BPF and BSF center frequency is the arithmetic mean of F1 and F2. BPF Q is Fc/BW for relative −3 dB only.
- BSF uses the deepest sampled notch and the sampled passband maximum as its reference. The sweep must include both sides of the notch.
- The analysis uses the displayed S21 data, including applicable normalization and smoothing. Insertion loss should be interpreted using calibrated, unnormalized data.
- Cutoffs outside the sampled range are not extrapolated. For rippled or multiband filters, restrict the sweep to the band of interest.
- The inherited Touchstone reader uses S11 and S21; this fork does not claim full four-parameter analysis of imported S12/S22.
- Synthetic test data are useful for algorithm validation but do not represent the physical instrument's dynamic range.

## Testing

Standalone numerical tests are included in `tests/AutoFilter_test.cpp`. They can be built with a C++98-compatible compiler independently of VCL. The four filter modes have been checked with synthetic S2P data at relative −3 dB. The Windows build and selected UI features have been manually exercised during development; this is not a comprehensive hardware or regression test suite.

## Firmware upload drivers

The inherited application includes NanoVNA flash upload/download facilities. The upstream documentation refers to ST's `STTub30.sys` driver and [DfuseDemo](https://www.st.com/en/development-tools/stsw-stm32080.html). Use a driver appropriate to your device and firmware update procedure. The firmware upload subsystem has not been modified or independently validated in this fork.

## Credits and license

This project is a fork, not a replacement for the original authors' work.

- [OneOfEleven](https://github.com/OneOfEleven/) — original NanoVNA-App development.
- [DiSLord](https://github.com/DiSLord) — upstream contributions.
- [Owen Duffy](https://github.com/owenduffy/) — upstream fork and contributions.
- [ozzysv](https://github.com/ozzysv) — this fork and its enhancements.

Upstream repository: <https://github.com/owenduffy/NanoVNA-App>

The original project includes the **WTFPL Version 2** license; see [WTFPL.txt](WTFPL.txt). Existing copyright notices and any applicable third-party license terms remain in effect.

## Version history

See [CHANGELOG.md](CHANGELOG.md) for the changes introduced by this fork. Fork version numbers are independent of upstream version numbers.

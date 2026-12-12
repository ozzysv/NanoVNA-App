# NanoVNA-App — ozzysv fork

**Automatic filter markers · Interactive graph navigation · Dual-axis graphs · Improved offline analysis · Portable storage**

[![Version](https://img.shields.io/badge/version-1.2.12-blue)](CHANGELOG.md)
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

### Combined graphs (dual Y axes)

Select one of the following graph types in the Graph Type menu, in the main or separate graph window:

| Graph type | Left axis (default) | Right axis (default) | Setup colors (left / right) |
| --- | --- | --- | --- |
| S21 LogMag + S11 VSWR | −60…0 dB | 1…10 | Line 2 / Line 1 |
| S21 LogMag + S11 Return Loss | −60…0 dB | 0…60 dB | Line 2 / Line 1 |
| S21 LogMag + S21 Phase | −60…0 dB | −180…+180° | Line 2 / Line 3 |

- Independent vertical scales, automatic limits, manual Min/Max and peak-hold extrema for each axis; shared frequency axis.
- Solid curves use the existing per-memory Setup colors. Wrapped phase is split at ±180° discontinuities rather than joined by false vertical lines.
- Live and m1–m4 are supported. S1P supplies reflection data only; transmission curves are not drawn for S1P imports.
- Automatic filter analysis operates on S21 LogMag only. Its result panel uses a palette-matched background with 70% transparency (30% opacity), while text remains fully opaque (v1.2.12).
- Right-click the corresponding scale or half of the plot to adjust its limits. Ctrl + wheel targets the selected vertical axis; Shift + wheel zooms frequency and both vertical axes.

See [COMBINED_GRAPH_README.md](COMBINED_GRAPH_README.md) for additional details.

### Frequency cursor readouts

- Separate, horizontally arranged readout blocks for each enabled memory; widths are measured from the text and blocks wrap in narrow windows.
- Each memory is sampled independently at the cursor frequency, using its nearest measured sample. Out-of-range, unavailable and non-finite values display an em dash rather than extrapolated values.
- With Snap to Nearest Point disabled, the cursor retains its actual X frequency. Calibration and time-domain header layouts remain unchanged.
- See [CURSOR_README.md](CURSOR_README.md) for details.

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

- Amethyst Kamri is the default GUI style for new configurations; a saved user-selected style is retained.

- Native Windows window positioning and improved redraw after maximize/restore.
- Dark graph palette available with the standard Windows GUI style.
- Green highlighting of active Live and memory buttons **only in Amethyst Kamri**.
- Existing GUI styles and manual graph color customization remain available.

## Download

Visit the repository's [Releases](../../releases) page for published Windows builds, when available. The source code is also available through GitHub's **Code → Download ZIP** option.

## Quick start

1. Extract the complete Windows build into a writable folder and launch `NanoVNA-App.exe`. No installer is required.
2. Connect your NanoVNA and select its connection, or work offline with a saved measurement.
3. For offline analysis, right-click a memory button (m1–m4) and load a Touchstone file. Enable the memory trace.
4. Display **Log mag S21**, **Log mag S11 and S21**, or one of the new dual-axis S21 LogMag graphs.
5. Right-click the graph and choose **Auto filter analysis (S21)**.
6. Select BPF, LPF, HPF or BSF, the desired cutoff level, reference mode and data source.

For automatic offline frequency range selection, use the memory button context menu:

| Auto frequency range | Fit frq to all visible traces | Behavior on file import |
| --- | --- | --- |
| Off | Off or On | Keep current frequency range |
| On | Off | Fit the newly loaded file |
| On | On | Fit all enabled traces with valid data |

Automatic fitting is disabled when the instrument is connected. Both options are saved in the application's INI settings.

## Portable storage (v1.2.8)

The application stores its own configuration and working data alongside the executable, without requiring a fixed drive letter or an installation in Program Files. Choose a writable directory; startup checks that the required subdirectories can be created and written to.

```text
NanoVNA-App/
├── NanoVNA-App.exe
├── Config/
│   ├── NanoVNA-App.ini
│   └── NanoVNA-App.ini.bak
├── Memory/
│   ├── mem_0.s2p ... mem_4.s2p
│   └── norm.s2p
├── Calibrations/
├── Recordings/
├── Commands/
└── Logs/
```

Directories are created automatically; individual files appear as needed. The settings filename follows the executable name.

- Internal paths are saved relative to the application directory; intentionally selected external absolute paths are retained.
- The last open and save directories are remembered separately and persisted on normal exit.
- Configuration updates use a temporary file and retain a backup of the preceding settings file.
- Unicode path handling has been improved; support for every inherited file operation and very long paths has not been fully validated.
- Command history export respects the destination selected in the save dialog.

### Upgrading from an older version

Back up the existing application folder, then test the new executable in a copy of that folder. On first launch, known legacy files are copied into the new directories only when the destination does not already exist. Original files are retained. The existing `Calibrations` and `Recordings` directory names are unchanged.

The configuration stores `storage_version 1` in its existing text format after successful migration. No separate migration marker is created. If a marker from an earlier development build of v1.2.8 exists alongside its configuration, the application transfers the migration status to the INI and attempts to remove the obsolete marker. Invalid or unsupported storage versions are rejected. Deleting the INI may trigger migration again, without overwriting existing destination files.

If an older installation was moved between drives before upgrading, review previously saved absolute calibration and recording paths manually. The application cannot reliably distinguish such paths from intentionally selected external directories.

For portability details, see [PORTABLE_README.md](PORTABLE_README.md).

### Optional USB dependency

The inherited `libusb-1.0.dll` loading mechanism is unchanged. The DLL is not bundled in the source archive and is not required for offline analysis or ordinary serial COM-port operation with NanoVNA-H/H4. Direct USB modes that use libusb require an appropriate compatible DLL. Other runtime dependencies depend on the build and instrument.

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

Standalone numerical tests are included in `tests/AutoFilter_test.cpp` and `tests/CursorLookup_test.cpp`. They can be built with a C++98-compatible compiler independently of VCL.

Manual Windows offline testing of v1.2.11 confirmed all three combined graph types, independent scaling, BPF markers, separate memory readouts, handling of unequal sweep ranges and point counts, missing-data readouts, and S1P/S2P imports. Synthetic test data were used. This is not a comprehensive hardware or regression test suite.

The v1.2.12 translucent analysis background still requires a Windows build and visual check. Live operation of the new graphs, scale persistence after restart, separate-window regression tests, legacy storage migration and Unicode path edge cases have not been fully verified.

The current application remains Windows/VCL-only. A native Linux/Qt port has been discussed but is not implemented.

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

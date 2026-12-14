# Changelog

All notable changes to the ozzysv fork of NanoVNA-App are documented here. Version numbers refer to this fork, not upstream NanoVNA-App. Earlier internal AutoFilter builds are summarized under 1.2.0.

## v1.2.14

- Rename the existing impedance magnitude graph to `|Impedance S11| (S11 |Zs|)` in the main and separate graph windows; retain its existing graph type ID (13).
- Compute physical impedance magnitude directly from complex 50-ohm S11 using double-precision intermediates, independently of Port-Z and display normalisation.
- Correct ideal open-circuit handling in the magnitude graph and S11 impedance information readout, without changing the shared impedance conversion used by other graphs.
- Retain the existing 200 kOhm plotting limit; label open/overrange traces and saturated markers, and avoid undefined delta values at the limit.
- Add explicit ohm units to the magnitude graph and its readouts.
- Add a standalone C++98 mathematical regression test and a 50-ohm Touchstone reference file.
- Synchronise application and project version metadata. No changes to DFM layouts, calibration, communication, S21 or stored Touchstone data.

## v1.2.13

- Add display-only Port-Z renormalisation for reflection quantities and update interface layout. Stored S-parameters and Touchstone import/export remain referenced to 50 ohms.

## [1.2.12]

### Changed
- Render the automatic filter analysis result panel with a 70% transparent background (30% opacity), using the configured graph background color.
- Keep result text fully opaque and preserve the existing panel position, dimensions and analysis logic for BPF, LPF, HPF and BSF.
- Resolve the Windows GDI alpha-blending function dynamically; no additional linked DLL dependency is introduced. If blending is unavailable, the text is drawn without erasing the underlying graph.

### Unchanged
- S1P header labels, cursor behavior, graph colors, scaling and calibration.

### Verification
- Windows build and visual verification of the translucent panel remain pending.

## [1.2.11]

### Added
- S21 LogMag + S11 Return Loss and S21 LogMag + S21 Phase dual-axis graphs.
- Independent secondary-axis limits, scaling and cursor readouts for both new graph types.

### Changed
- Group the three dual-axis graph types separately from TDR in the Graph Type menu.
- Use Setup Line 2 for S21 magnitude, Line 1 for Return Loss and Line 3 for phase.
- Split wrapped phase at ±180° discontinuities and avoid linear smoothing of the wrapped phase curve.
- Preserve existing graph IDs and S21-only automatic filter analysis.

### Verification
- Manual Windows offline tests confirmed the three combined graph types, scaling, BPF results, multiple-memory comparison, missing-data cursor readouts and S1P/S2P import behavior.
- Live instrument testing and persistence after restart remain unverified.

## [1.2.10]

### Fixed
- Prevent overlapping cursor readouts by arranging enabled memories in separate columns, using measured text widths and wrapping when necessary.
- Resolve cursor samples independently for each memory, including unequal frequency spans and sample counts.
- Show an em dash for missing, out-of-range or non-finite data; do not extrapolate.
- Preserve the actual cursor frequency when Snap to Nearest Point is disabled.
- Add bounds checks for frequency cursor and Smith/Polar sample lookup.

### Added
- Standalone C++98 cursor lookup tests in `tests/CursorLookup_test.cpp`.

## [1.2.9]

### Added
- S21 LogMag + S11 VSWR combined graph in the main and separate graph windows, with independent Y scales and shared frequency axis.
- Independent automatic and manual scale limits, secondary-axis zoom and peak-hold extrema.
- Combined cursor readouts and S21-only automatic filter markers.
- Track missing S21 data for newly imported S1P files so that transmission curves are not drawn.

### Changed
- Use solid curves and existing Setup Line 2 (S21) and Line 1 (VSWR) colors, including matching cursor text colors.
- Preserve existing graph IDs for configuration compatibility.

### Fixed
- Recognize the right VSWR scale for context-menu actions, wheel zoom and dragging; enforce a minimum VSWR of 1.
- Complete peak-hold handling for the secondary axis.

## [1.2.8]

### Added
- Centralized executable-relative path handling and automatic creation of `Config`, `Memory`, `Calibrations`, `Recordings`, `Commands` and `Logs` directories.
- Startup checks for directory creation and write access.
- Non-destructive migration of known legacy files, preserving existing destination files and original source files.
- Persistent `storage_version 1` configuration entry to track the storage layout; reject invalid or unsupported versions.
- Separate persistent last-open and last-save directories.
- Configuration backups and temporary-file-based settings updates.
- Portable storage documentation in `PORTABLE_README.md`.

### Changed
- Store internal paths relative to the executable directory while retaining external absolute paths.
- Improve Unicode support in file operations.
- Store logs, memory traces, normalization data and command files in dedicated directories.
- Replace the development-build migration marker with an INI entry, retaining migration compatibility with the earlier v1.2.8 layout.
- Set Amethyst Kamri as the default GUI style, retaining saved user-selected styles and active memory-button highlighting.
- Remove the earlier forced switch to the Windows style during palette migration; retain the palette migration itself.

### Fixed
- Honor the destination path selected when exporting command history.
- Resolve log filenames relative to the application rather than the process working directory.

### Unchanged
- The original libusb loading mechanism and measurement/calibration algorithms.

### Verification
- Windows runtime verification of the new storage layout, migration, Unicode paths and default theme is pending; back up legacy data before upgrading.

## [1.2.7]

### Changed
- Highlight active Live and m1–m4 buttons with a light-green background (`#80DB80`) and black text in the Amethyst Kamri GUI style only.
- Keep inactive buttons and all other GUI styles unchanged; preserve button behavior and context menus.

## [1.2.6]

### Added
- Cache automatic filter analysis results using exact input comparison.
- Validate Touchstone numeric data and frequency samples before replacing memory contents.

### Changed
- Sort imported samples by frequency and reject duplicate frequencies after rounding to Hz.
- Maintain compatibility with legacy five-column S2P files.
- Make vertical zoom independent for each graph slot and graph window.

### Fixed
- Remove remaining instrument sweep changes from graph wheel zoom and frequency-axis drag handlers.
- Restore native VCL window positioning and redraw behavior for the separate graph window.

## [1.2.5]

### Fixed
- Resolve clipping and overlap of top-row controls after maximizing and restoring the main window.
- Restore standard VCL window positioning and invalidate the frame, client area and child controls after resize.
- Remove the main window's custom edge-snapping handler and forced opaque drawing. Native Windows snapping remains available.

## [1.2.4]

### Changed
- Use the native Windows GUI style by default with a dark graph palette.
- Migrate the saved Amethyst Kamri graph palette into the Windows profile once when loading older settings.
- Preserve manual color customization and other available GUI styles.

## [1.2.3]

### Added
- Display-only frequency zoom with the mouse wheel, centered on the cursor.
- Ctrl + wheel for vertical zoom; Shift + wheel for combined X/Y zoom.
- Middle-button drag for panning and middle-button double-click to reset the view.
- Shared frequency viewport across frequency graphs, including the separate graph window.

### Changed
- Reset the view when the sweep endpoints change or an offline automatic-range import occurs.
- Keep automatic filter analysis based on the original sweep rather than the zoomed viewport.

## [1.2.2]

### Added
- Persistent **Auto frequency range** and **Fit frq to all visible traces** options in the memory context menu.

### Changed
- Determine minimum and maximum frequencies by examining all valid samples.
- Fit the last imported trace or the combined range of enabled traces, depending on settings.
- Preserve the existing point count when combining traces with different sample counts.
- Disable automatic range changes while connected to an instrument.

## [1.2.1]

### Added
- Automatically set Start, Stop, Center, Span and point count from manually imported S1P/S2P data while offline.
- Update the window title to include `(automatic filter markers)` and increment executable version metadata.

### Changed
- Derive frequency settings from measurement samples instead of optional Touchstone comments.
- Leave connected imports and startup memory restoration unchanged.

## [1.2.0]

Initial versioned ozzysv fork (displayed as v1.2), based on upstream NanoVNA-App v1.1.209 (+OD18) and the internal AutoFilter prototypes.

### Added
- Automatic BPF, LPF, HPF and BSF analysis of logarithmic S21 graphs.
- F1/F2 cutoff markers, bandwidth, arithmetic center frequency, BPF Q at relative −3 dB, and BSF notch frequency/depth, where applicable.
- Relative and absolute cutoff modes with −3, −6, −10, −20, −40 dB presets and custom values.
- Linear interpolation between samples; Live and m1–m4 source selection; persistent analysis settings.
- Standalone numerical tests for filter analysis.

### Fixed
- Preserve dots in export filenames and append the required format extension when missing (S1P, S2P, CSV, CAL and image exports).
- Confirm overwriting existing output files during interactive exports.
- Create automatic analysis menus at runtime without modifying the original DFM resources.

### Changed
- Identify the application and executable version as the ozzysv fork while retaining upstream credits and licensing.

## Upstream baseline

NanoVNA-App v1.1.209 (+OD18), maintained in [owenduffy/NanoVNA-App](https://github.com/owenduffy/NanoVNA-App), with original development by OneOfEleven and upstream contributors. Refer to the upstream repository for its earlier history.

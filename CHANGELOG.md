# Changelog

All notable changes to the ozzysv fork of NanoVNA-App are documented here. Version numbers refer to this fork, not upstream NanoVNA-App. Earlier internal AutoFilter builds are summarized under 1.2.0.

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

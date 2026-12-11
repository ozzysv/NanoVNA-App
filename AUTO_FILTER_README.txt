NanoVNA-App fork ozzysv v1.2.1 (automatic filter markers)
Upstream: NanoVNA-App by OneOfEleven et al v1.1.209 (+OD18).
Based on tested AutoFilter v0.4. All four filter modes retained.

1.2.1: Manual S1P/S2P memory import while disconnected automatically sets
Start, Stop, Center, Span and point count from parsed samples. Last loaded
file determines the displayed range; other memories are retained. Connected
imports and startup memory restoration do not change the sweep.

1.2: version metadata and title updated; S1P/S2P, CSV, CAL and image
exports preserve dots in names and append the selected format suffix if
missing. Existing final files require confirmation for interactive exports.
Firmware and communication log export paths are unchanged.

NanoVNA-App - Auto Filter Analysis, source modification v0.4 (BSF, based on working v0.2)
Based on the supplied working Win32 project. Project settings, calibration,
serial communications and resources are unchanged.

BUILD: Open NanoVNA-App.cbproj in the 32-bit C++Builder IDE, select the
same Win32 Release configuration and compiler used for the working original.
Project > Clean, Project > Build. No new packages or libraries required.

USE: Right-click a graph > Auto filter analysis (S21).
Select BPF, LPF, HPF, BSF, or Off. Select a cutoff depth (3, 6, 10, 20, 40 dB,
or custom 0.1 to 120 dB), Relative to peak or Absolute level, and the source
Live, m1-m4, or first enabled. The source must have data and be enabled.
The overlay appears on Log mag S21 and Log mag S11/S21 graphs (not Return Loss).
Settings are shared by all graphs and saved in the existing application INI.

Results refresh when the graph repaints. Uses displayed S21 samples, including
normalization and the existing smoothing/filter settings. Cutoff search starts
at the maximum and finds the nearest outward crossing on the required side(s).
Linear interpolation is in frequency and dB. BPF center is arithmetic mean;
Q is displayed only for relative 3 dB. For rippled or multiband filters,
restrict the sweep to the desired passband; the algorithm does not distinguish
multiple bands. Missing cutoffs are not extrapolated. A saved S2P may be analyzed
using a loaded, enabled memory and a sweep that covers its frequencies.
Peak is the measured sample maximum; insertion loss is its negative when S21
is calibrated, unnormalized, and passive. With normalization it is relative.

VALIDATION: Standalone numeric tests passed with g++ -std=c++98 (Linux).
The C++Builder/VCL project and physical instrument were not built/tested here.
The original archive remains unchanged. This is a first integration build.

V0.2: Restore both original DFM resources and published declarations.
Create the Auto Filter submenu at runtime, with private event handlers.
VCL designer and full Windows build still require verification.

V0.4: BSF uses the deepest measured notch and the measured passband maximum
as reference (or absolute level). Searches outward for rising crossings.
Shows notch frequency, minimum S21, depth relative to maximum, F1/F2, BW
and arithmetic center. No Q for BSF. Sweep must include both passbands;
multiple notches: deepest is selected. Levels at or below notch minimum
are not reported as a finite rejection bandwidth.

1.2.2: Offline memory popup: Auto frequency range (default on), Fit frq to all visible traces (default off). Both settings persist. On import scan all positive frequency samples of imported memory or all enabled memories. No automatic changes online or when auto range is off. Combined mode retains point count because traces may have different sample counts.

1.2.3: Display-only mouse wheel zoom for frequency graphs (main and separate graph windows). Wheel: X, Ctrl+wheel: Y, Shift+wheel: X+Y. Middle drag: X pan (and Y if manually zoomed); middle double-click: reset view. X viewport is shared; Y override is shared by graph type. Zoom is bounded by the current sweep and resets when its frequency endpoints change or an offline auto-range import occurs. Automatic filter calculations retain the original sweep range. Existing controls for changing the actual instrument sweep remain available. No DFM changes. Tested view navigation logic with a C++98 mock; VCL build and physical mouse handling require Windows testing.

1.2.4: Native Windows GUI is the default with the existing dark graph palette. On first loading older settings, copy the complete saved Amethyst Kamri graph palette to Windows (including all trace and marker colours). An old Amethyst GUI selection switches to Windows; other explicitly selected themes remain available. Migration is marked in the INI on save so later manual customizations are retained. No measurement, navigation or DFM changes. Windows/VCL build not tested here.

1.2.5: Main form uses normal VCL window positioning instead of custom WM_WINDOWPOSCHANGING snapping/clamping. Remove main-form csOpaque and invalidate frame/client/children after non-minimized WM_SIZE. Native Windows snapping remains available; custom edge snapping for the main form is removed. Palette and measurement functions unchanged. Windows/VCL runtime verification pending.

1.2.6: Display-only frequency navigation for wheel and axis drag, local vertical ranges by graph slot and graph window. Exact-input cache for automatic filter results. Touchstone loader validates numeric fields, sorts frequencies and rejects duplicate rounded Hz. Native VCL window positioning for separate graph window. Legacy 5-column S2P accepted; S12/S22 not imported by existing reader. No changes to calibration or offline scan settings. Windows/VCL verification pending.

1.2.7: Active Live/m1-m4 buttons have a green interior and black text only in Amethyst Kamri. Native VCL painting, controls and event handlers retained. Windows UI verification pending.

1.2.8: Portable data folders, non-destructive legacy migration, relative internal paths, Unicode file operations, INI backup, remembered file dialogs. libusb unchanged. See PORTABLE_README.md.

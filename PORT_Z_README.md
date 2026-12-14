# Port-Z (v1.2.13)

Port-Z is an S11 **display reference impedance** (ohms), not a change to the physical VNA port. The editable combo box is directly below Output power. Select a preset or enter a value from 1 to 10000 and press Enter (or leave the field). Invalid values revert to the previous setting. The default is 50; the value is stored as `port_z` in Config/NanoVNA-App.ini on normal settings save.

For complex S11 measured at 50 ohms, the displayed reflection is

    k = (50 - PortZ) / (50 + PortZ)
    Gamma_display = (Gamma_50 + k) / (1 + k*Gamma_50)

The original data, calibration and instrument commands are not modified. The existing 50-ohm Touchstone importer/exporter is unchanged (it retains its legacy tolerance of 49.5 <= R < 50.5 when reading headers; exports use R 50). No S21 renormalisation is performed. The physical R, X, Z, capacitance, inductance, physical matching calculations, coax loss and TDR stay at their existing 50-ohm interpretation. S11 magnitude, reflection phase, VSWR, return loss, Smith/admittance and polar plots, reflection group delay and real/imaginary display use the selected reference. S21-only plots and filter-analysis calculations are unchanged. Graph titles indicate non-50-ohm display references. A perfect match has a finite -200 dB log-magnitude plotting floor (+200 dB return loss). Standalone normalized return loss now uses the same sign as the combined return-loss chart.

## Offline verification

Open `tests/PortZ_reference_50.s2p` into m1 and select S21 LogMag + S11 VSWR. The test data are synthetic, use a 50-ohm source reference and have 601 samples from 1 to 7 MHz. S21 is -6 dB throughout. Check the following values using the cursor on exact frequencies:

| Frequency | Load | VSWR at Port-Z 50 | VSWR at Port-Z 75 | VSWR at Port-Z 100 |
|---|---|---:|---:|---:|
| 1 MHz | 25 ohms | 2 | 3 | 4 |
| 2 MHz | 50 ohms | 1 | 1.5 | 2 |
| 3 MHz | 75 ohms | 1.5 | 1 | 1.333333 |
| 4 MHz | 100 ohms | 2 | 1.333333 | 1 |
| 5 MHz | 150 ohms | 3 | 2 | 1.5 |

At 3 MHz and Port-Z=50, return loss is about 13.9794 dB. At Port-Z=75 it approaches the plotting floor for a perfect match. Actual rounding depends on the single-precision input samples. At Port-Z=75, the Smith chart should put the 3 MHz point at the centre, with the physical resistance still 75 ohms. Test the same fixture as S1P, and confirm the S21 data are absent. Save to a new S1P/S2P file at Port-Z=75 and reopen at 50; the stored header and S11 samples should be based on 50 ohms. Restart the application and verify the setting is restored.

## Main window

Both status bars start at the graph panel's left edge and end at its right edge. The Windows/locale and date/time panels are removed. The frequency marker group extends to the bottom of the window. The left-side controls below Output power are moved down to make room for Port-Z.

## Testing status

The standalone C++98 Port-Z, AutoFilter/cache, and CursorLookup tests pass using GCC. Windows VCL build, DPI scaling, live instrument operation, layout, and import/export round-trip in the actual GUI require manual verification. No external runtime library was added.

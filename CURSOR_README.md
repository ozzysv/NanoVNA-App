# v1.2.10 — Frequency cursor readouts

- Frequency-domain graph headers show separate columns for enabled measurement memories (Live, m1–m4) with existing Setup colors. Columns use measured text widths; narrow layouts wrap into the plot area.
- Each memory is sampled independently at the cursor frequency. Out-of-span, unavailable and non-finite values display an em dash; no extrapolation. Values are the nearest measured samples, not interpolated values.
- With Snap to Nearest Point disabled, the cursor keeps its actual X frequency instead of substituting the first memory's sample frequency.
- Additional bounds checks for nearest-point selection and Smith/polar sample lookup. Calibration and time-domain header layouts remain unchanged.
- Independent C++98 lookup tests: `tests/CursorLookup_test.cpp`.

Windows/VCL build and UI verification remain necessary. Test two memories with different sweep ranges and point counts, including the exact endpoints, and a narrow graph window.

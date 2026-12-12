# Combined graphs (v1.2.11)

The Graph Type menu includes S21 LogMag + S11 VSWR, S21 LogMag + S11 Return Loss, and S21 LogMag + S21 Phase. Each has a separate primary and secondary scale. The primary scale defaults to -60 to 0 dB; the secondary scales default to 1 to 10, 0 to 60 dB, and -180 to +180 degrees respectively.

S21 uses Setup Line 2, VSWR and Return Loss use Line 1, and phase uses Line 3. Lines are solid; wrapped phase is split at phase discontinuities. Automatic filter markers operate on S21 only. Cursor readouts use the frequency range of each memory independently. S1P provides reflection measurements only, not transmission magnitude or phase.

Ctrl+wheel zooms the selected vertical axis; Shift+wheel zooms both vertical axes and frequency. Use the context menu on the corresponding half or scale to adjust its limits. Existing graph IDs are preserved.

Build using C++Builder Win32 Release. The VCL UI must be tested on Windows.

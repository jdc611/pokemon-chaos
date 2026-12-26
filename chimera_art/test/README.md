# Project Chimera: Morfex visual test

This is an artwork-only prototype, not combat or progression implementation.
The existing engine's branch startup calls the preview before normal initialization.
A toggles the signature Energy Blades modification; B switches summary/battle
placement. START dismisses the viewer and continues normal boot in the branch.
The independent test ROM has no original game code, save data, BIOS logo or music;
A/B work the same, and START has no effect. Use an emulator that skips BIOS
logo verification. Hardware boot and Delta compatibility have not been verified.
Each battle sprite is drawn 1:1 at 64x64. Portraits are 112x112, RGB555 displayed.
Stats are conceptual species baselines and do not affect gameplay yet.
The approved four 4-bit PNGs are stored unchanged under battle/.
The master JPEG is stored byte-for-byte. build_preview.py generates portraits,
four screens and a standalone viewer ROM. RLE screens are embedded in the branch
with INCBIN_U16. The integrated branch still requires a compile and runtime test.

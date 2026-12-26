# Chimera two-Ling artwork viewer

A toggles signature modification; B toggles summary/battle; SELECT switches Morfex/Ursarok. START exits only in integrated build. Standalone ROM uses original art and original viewer code, no game assets or music. Emulator should skip BIOS logo verification. User verified prior single-Ling builds in Delta; eight-screen standalone build passed instruction-level checks, not yet Delta. Not a combat implementation.

Build: python3 chimera_art/test/build_preview.py
Ursarok sprites can be regenerated from the pixel-identical lossless WebP master with node chimera_art/test/convert_ursarok.js (requires ImageMagick).

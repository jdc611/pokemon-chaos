# Chimera three-Ling artwork viewer

A toggles signature modification; B toggles summary/battle; SELECT cycles Morfex, Ursarok, and Solraith. START exits only in integrated build. Standalone ROM uses original art and original viewer code, no game assets or music. Emulator should skip BIOS logo verification. All twelve screens and input cycling passed instruction-level checks; the latest build has not been checked in Delta. Not a combat implementation.

Build: python3 chimera_art/test/build_preview.py
Ursarok and Solraith sprites can be regenerated from pixel-identical lossless WebP masters with node chimera_art/test/convert_ursarok.js and node chimera_art/test/convert_solraith.js (requires ImageMagick).

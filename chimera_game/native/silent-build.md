# Native silent playtest build

The original Greywake opening passes the object compile check. A separate workflow attempts the full native link with no music or cry asset sources. The workflow deliberately does not upload a full ROM to the public source repository.

For a locally authorized source checkout, use a disposable sparse working tree excluding `sound/`, with GCC ARM bare-metal, newlib, binutils, libpng development headers, Python and Pillow installed. Run:

    python3 chimera_game/native/prepare_silent_build.py
    make BUILD=firered TITLE=CHIMERA GAME_CODE=CHIM -j2 rom

The preparation script overwrites audio inputs in that disposable tree only. It does not recreate or download music. The resulting gameplay is silent, including cries. The link check validates size and GBA header checksum, but is not an emulator gameplay test.

Use a new save to test Greywake and the three permanent starter terminals. The new original title screen accepts SELECT for a direct Greywake test on a fresh save. The ordinary main menu and name/setup screen remain temporary. Existing saves are not migrated.

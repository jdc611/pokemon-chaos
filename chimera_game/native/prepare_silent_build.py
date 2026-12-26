#!/usr/bin/env python3
"""Generate silent sound-engine data in a disposable sparse checkout.

Never copy legacy music/cry samples into the test build. No audio asset is required.
This changes only generated build inputs, not the committed game audio sources.
"""
from pathlib import Path

assert not Path("sound").exists(), "Use the documented checkout excluding sound/"
Path("data/sound_data.s").write_text("\t.section .rodata\n")
Path("src/chimera_silent_audio.c").write_text(r'''
#include "global.h"
#include "gba/m4a_internal.h"
#include "m4a.h"

/* One immediate end command, no musical notes, samples, or voice banks. */
const struct ToneData voicegroup_dummy = {0};
struct ToneData gCryTable[1] = {0};
struct ToneData gCryTable_Reverse[1] = {0};
static const u8 sEndTrack[] = {0xB1};
static const struct SongHeader sSilentSong = {
    .trackCount = 1, .blockCount = 0, .priority = 0, .reverb = 0,
    .tone = (struct ToneData *)&voicegroup_dummy, .part = {(u8 *)sEndTrack},
};
static struct MusicPlayerTrack sTracks[4];
const struct MusicPlayer gMPlayTable[] = {
    { .info = &gMPlayInfo_BGM, .track = &sTracks[0], .numTracks = 1 },
    { .info = &gMPlayInfo_SE1, .track = &sTracks[1], .numTracks = 1 },
    { .info = &gMPlayInfo_SE2, .track = &sTracks[2], .numTracks = 1 },
    { .info = &gMPlayInfo_SE3, .track = &sTracks[3], .numTracks = 1 },
};
const struct Song gSongTable[1024] = {
    [0 ... 1023] = { .header = (struct SongHeader *)&sSilentSong, .ms = 0, .me = 0 },
};
''')
p=Path("src/m4a.c")
s=p.read_text()
assert s.count("&songTable[n]") == 5
s=s.replace("&songTable[n]", "&songTable[n < 1024 ? n : 0]")
# Skip actual cry synthesis: the silence build contains no cry sample banks.
a="struct MusicPlayerInfo *SetPokemonCryTone(struct ToneData *tone)\n{"
assert a in s
s=s.replace(a,a+"\n    return &gPokemonCryMusicPlayers[0];")
a="bool32 IsPokemonCryPlaying(struct MusicPlayerInfo *mplayInfo)\n{"
assert a in s
s=s.replace(a,a+"\n    return FALSE;")
a="void m4aMPlayStop(struct MusicPlayerInfo *mplayInfo)\n{"
assert a in s
s=s.replace(a,a+"\n    if (mplayInfo == NULL)\n        return;")
p.write_text(s)
p=Path("src/sound.c")
s=p.read_text()
a="void PlayCryInternal(enum Species species, s8 pan, s8 volume, u8 priority, u8 mode)\n{"
assert a in s
s=s.replace(a,a+"\n    gMPlay_PokemonCry = &gPokemonCryMusicPlayers[0];\n    return;")
p.write_text(s)
print("Silent audio inputs generated; no music or sample assets present.")

extern const u32 gMonFrontPic_Lunimp[];
extern const u32 gMonBackPic_Lunimp[];
extern const u16 gMonPalette_Lunimp[];
extern const u16 gMonShinyPalette_Lunimp[];
extern const u32 gMonFrontPic_Veylup[];
extern const u32 gMonBackPic_Veylup[];
extern const u16 gMonPalette_Veylup[];
extern const u16 gMonShinyPalette_Veylup[];
extern const u32 gMonFrontPic_Nocthar[];
extern const u32 gMonBackPic_Nocthar[];
extern const u16 gMonPalette_Nocthar[];
extern const u16 gMonShinyPalette_Nocthar[];
extern const u32 gMonFrontPic_NoctharMega[];
extern const u32 gMonBackPic_NoctharMega[];
extern const u16 gMonPalette_NoctharMega[];
extern const u16 gMonShinyPalette_NoctharMega[];
static const struct LevelUpMove sNoctharLineLearnset[] = {
    { .level = 1, .move = MOVE_SCRATCH },
    { .level = 1, .move = MOVE_LEER },
    { .level = 5, .move = MOVE_BITE },
    { .level = 10, .move = MOVE_QUICK_ATTACK },
    { .level = 14, .move = MOVE_CONFUSION },
    { .level = 18, .move = MOVE_PSYCHO_CUT },
    { .level = 22, .move = MOVE_SLASH },
    { .level = 27, .move = MOVE_CRUNCH },
    { .level = 32, .move = MOVE_PSYCHIC_FANGS },
    { .level = 36, .move = MOVE_PSYCHO_REND },
    { .level = 44, .move = MOVE_SWORDS_DANCE },
    { .level = 52, .move = MOVE_SUCKER_PUNCH },
    { .level = 0, .move = LEVEL_UP_MOVE_END },
};
static const u16 sNoctharLineTeachable[] = {
    MOVE_PROTECT, MOVE_REST, MOVE_SHADOW_CLAW, MOVE_PSYCHO_CUT,
    MOVE_CRUNCH, MOVE_SWORDS_DANCE, MOVE_ZEN_HEADBUTT, MOVE_UNAVAILABLE
};
static const u16 sNoctharLineForms[] = {
    SPECIES_NOCTHAR, SPECIES_NOCTHAR_MEGA, FORM_SPECIES_END
};
static const struct FormChange sNoctharLineChange[] = {
    {FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM, SPECIES_NOCTHAR_MEGA, ITEM_NOCTHARITE},
    {FORM_CHANGE_FAINT, SPECIES_NOCTHAR},
    {FORM_CHANGE_END_BATTLE, SPECIES_NOCTHAR},
    {FORM_CHANGE_TERMINATOR},
};
extern const u8 gMonIcon_Lunimp[];
extern const u8 gMonIcon_Veylup[];
extern const u8 gMonIcon_Nocthar[];
extern const u8 gMonIcon_NoctharMega[];

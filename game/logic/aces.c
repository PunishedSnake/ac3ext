/*
 * logic/aces.c - named enemies (docs/ACES.md).
 *
 * Most missions of the story have one of ours, and some a guest of another Ace
 * Combat as well. Each is an aircraft of the player's disc in colours of his
 * own (paint.c), comes when a condition is met, and is nobody's target: the
 * mission does not wait for him. RECORDS says who there is, what brings him, and
 * who has been shot down (ports/o2_a/aces_page.c).
 *
 *   On EASY nobody comes. Ours come from NORMAL up; a guest on HARD and VERY
 *   HARD, once the mission's own ace is on the list of those shot down.
 *
 * The colours of the guests: docs/ACES.md says where each was looked up. The converted
 * pixel insignia live in guest_marks.h.
 */
#include "logic/aces.h"
#include "logic/roster.h"
#include "logic/extra_units.h"
#include "logic/hud_draw.h"
#include "logic/menu_words.h"
#include "logic/own_mission.h"
#include "logic/seat.h"
#include "logic/settings.h"
#include "logic/wing_planes.h"

#include <stdlib.h>

enum { FT_500 = 773, FT_1000 = 1547 };  /* world units, by what the HUD says */
enum { E_HP = 78, TARGET = 0x100, TICKS = 30, FAR = 12000 };

/* The paint: docs/ACES.md, "The paint". What is behind each of ours is a real one, which the line above it names.
 * The last five numbers: how his aircraft differs once the player flies it (skins.c). */
static const Ace k_ace[] = {
    /* ours */
    /* US Navy until the 1970s: light gull grey over white, coloured fin */
    { "DIALTONE",   NULL, 1, 18, 1, 0, WHEN_KILLS, 3, 90,
      { "all A9A797; under all F0F0EC; sides y0-40 all F0F0EC; fin all 24509A; x84-200 all 24509A; body sides num 24282C 101 24 52 5", "DIALTONE" }, { 0, 0, 1, 0, 0 } },
    /* Ghost Grey in the desert storage at Tucson, sealed with white spraylat */
    { "MOTHBALL",   NULL, 2, 19, 1, 0, WHEN_LOW, 15, 0,
      { "all 8B979F; clouds A6B1B7 34 42 3; under all A6B1B7; top z6-44 clouds ECECE6 22 60 5; top z40-60 x0-24 clouds ECECE6 22 60 5", "MOTHBALL" }, { 0, 0, 0, -1, 2 } },
    /* test aircraft: white with international orange */
    { "CRASHDIET",  NULL, 3, 18, 1, 0, WHEN_TIME, 120, 0,
      { "all ECECE8; z0-13 all E2541C; top x52-200 all E2541C; under x52-200 all E2541C; fin all E2541C; z88-200 all E2541C; body sides num 24282C 003 24 52 5", "CRASHDIET" }, { 2, 0, 0, 0, -1 } },
    /* Swedish splinter ("Fields and Meadows") */
    { "LANTERN",    NULL, 4, 21, 1, 0, WHEN_OTHERS, 3, 0,
      { "all 5E7A3E; splinter 2F4632 17 0 28 4; splinter 1E2621 17 28 48 4; splinter A98C5C 17 48 70 4; under all 9AA4A6", "LANTERN" }, { 0, 1, 0, 0, 0 } },
    /* as it leaves the works: primer, before any paint */
    { "GREENHORN",  NULL, 5, 2, 1, 0, WHEN_CLEAN, 3, 0,
      { "all 9A9C52; splinter AEB06C 20 0 30 2; splinter 828B60 20 30 44 2; under all 9A9C52; z0-12 all 3A3C3A; fin all B4B480; fin y84-200 all 8C5038", "GREENHORN" }, { 0, 0, -1, 2, 0 } },
    /* the first F-117, 1981: three pastel shades */
    { "CANDLE",     NULL, 6, 5, 1, 0, WHEN_LOW, 20, 0,
      { "all BFB291; clouds 9DAA8C 32 36 3; clouds A08B6B 32 30 8; under all BFB291", "CANDLE" }, { 0, 0, 1, 0, 0 } },
    /* Japanese F-2: two sea blues */
    { "NIGHTBUS",   NULL, 7, 1, 1, 0, WHEN_GUN, 1, 0,
      { "all 3E6389; clouds 27405E 36 46 4; under all 8C9CA6; z0-8 all 5A6166", "NIGHTBUS" }, { 1, 0, 0, 0, 0 } },
    /* NATO Tiger Meet */
    { "HAZMAT",     NULL, 8, 19, 1, 0, WHEN_SAVE, 4, 6,
      { "all E6A81C; tiger 1C1B1A 15 42 3; under all E6A81C; under tiger 1C1B1A 15 42 3", "HAZMAT" }, { 0, 2, 0, -1, 0 } },
    /* US Air Force F-15: Mod Eagle */
    { "FERRYMAN",   NULL, 9, 4, 2, 0, WHEN_GUN, 1, 0,
      { "all 8D979B; clouds 6A7478 40 45 6; under all 8D979B; under clouds 6A7478 40 45 6; body sides num 3C4246 209 19 21 5", "FERRYMAN" }, { 2, 0, 0, -1, 0 } },
    /* RAF Harriers in Norway: white distemper over grey and green */
    { "SNOWBLIND",  NULL, 10, 20, 2, 0, WHEN_TIME, 90, 0,
      { "all E8EAEA; clouds 59636A 26 26 3; clouds 47543F 26 18 8; under all A8AEB0", "SNOWBLIND" }, { 0, 0, 2, 0, -1 } },
    /* US Air Force F-16: Hill Grey */
    { "PADLOCK",    NULL, 11, 7, 2, 0, WHEN_OTHERS, 3, 0,
      { "all 7E858A; clouds 5A6369 60 46 4; under all A1ABB0; z0-9 all 8A9196; fin all 7E858A", "PADLOCK" }, { 0, 2, -1, 0, 0 } },
    /* Israeli F-16 */
    { "STOWAWAY",   NULL, 12, 3, 2, 0, WHEN_LOW, 15, 0,
      { "all CBB283; clouds A37F56 34 34 5; clouds B0BC9A 34 30 2; under all A1ABB0; z0-11 all 8A8F90; body sides num 2A2622 957 24 50 5", "STOWAWAY" }, { 0, 0, 0, 1, 0 } },
    /* Slovak MiG-29: digital */
    { "CHECKSUM",   NULL, 13, 18, 2, 0, WHEN_LOW, 10, 0,
      { "all A9B0B3; pixels 7C868C 24 46 3 8; pixels 555E64 24 24 7 8; under all B4BCC0", "CHECKSUM" }, { 0, 0, 2, -1, 0 } },
    /* RAF interceptors in barley grey, a chequered fin */
    { "EN PASSANT", NULL, 14, 10, 2, 0, WHEN_KILLS, 3, 60,
      { "all A0AAAD; under all A9B2B4; fin all EDEDEA; fin check 1D1E20 4.2; z0-10 all 8A9396", "EN PASSANT" }, { 0, 1, 0, 0, 0 } },
    /* US Air Force in Alaska: grey, with red to be found by */
    { "BYSTANDER",  NULL, 15, 22, 2, 0, WHEN_OTHERS, 4, 0,
      { "all AEB2B0; under all AEB2B0; top x60-200 all B42A22; under x60-200 all B42A22; fin all B42A22; z84-200 x0-30 all B42A22", "BYSTANDER" }, { 0, 0, 0, -1, 2 } },
    /* the real Su-47: black, white nose and fin tips */
    { "BLACK ICE",  NULL, 16, 17, 2, 0, WHEN_CLEAN, 4, 0,
      { "all 1F232B; under all 262A32; z0-9 all ECECEC; fin y80-200 all ECECEC", "BLACK ICE" }, { 0, -1, 0, 2, 0 } },
    /* Royal Navy: dark sea grey over white */
    { "PILOTFISH",   NULL, 17, 23, 2, 0, WHEN_LOW, 15, 0,
      { "all 47515A; under all ECEDEA; sides y0-52 all ECEDEA; body sides num ECEDEA 114 34 66 5", "PILOTFISH" }, { 0, 0, 1, 0, 0 } },
    /* German night fighters, 1943: light grey, mottled */
    { "CURFEW",     NULL, 18, 16, 3, 0, WHEN_GUN, 1, 0,
      { "all A3AFB4; clouds 6C6E78 9 38 4; clouds 5B6A5C 9 14 9; under all A3AFB4; fin all 6C6E78; z0-9 all A3AFB4", "CURFEW" }, { 0, 2, 0, 0, -1 } },
    /* Polish MiG-29: two greys */
    { "OVERDRAFT",  NULL, 20, 20, 1, 0, WHEN_TIME, 120, 0,
      { "all A9B0B2; clouds 7B868C 38 44 6; under all A9B0B2; z0-8 all 8D969A; fin y78-200 all B02028", "OVERDRAFT" }, { 2, -1, 0, 0, 0 } },
    /* Su-27: three blues */
    { "TIDEMARK",   NULL, 21, 21, 1, 0, WHEN_TIME, 120, 0,
      { "all 8FB0C4; clouds 6B8DA6 34 40 4; clouds 4F6B80 34 22 9; under all A9C4D2; z0-7 all E4E6E2", "TIDEMARK" }, { 0, 0, 0, 1, 0 } },
    /* SR-71: black, red lines round what must not be trodden on */
    { "APERTURE",   NULL, 22, 9, 2, 0, WHEN_HIGH, 25, 0,
      { "all 1C1E24; under all 1C1E24; top z40-101 rim 9C1C22 26 33; body sides num 9C1C22 972 30 50 5", "APERTURE" }, { 2, 0, -1, 0, 0 } },
    /* US aggressors: Flogger */
    { "THIRDWHEEL", NULL, 23, 15, 1, 0, WHEN_WINGS, 1, 0,
      { "all C0A070; clouds 6B5136 30 36 5; clouds 4E5D3C 30 28 2; under all A9B4B8", "THIRDWHEEL" }, { 1, 0, 0, 0, 0 } },
    /* NASA chase aircraft: white, a blue line */
    { "WITNESS",    NULL, 24, 12, 2, 0, WHEN_SAVE, 3, 4,
      { "all F0F0EE; under all E6E8E8; sides y34-40 all 1E4C9A; fin y78-200 all 1E4C9A; fin y74-78 all 9A9EA2", "WITNESS" }, { 0, -1, 2, 0, 0 } },
    /* RAF photo reconnaissance: one blue all over */
    { "THIN AIR",   NULL, 25, 23, 2, 0, WHEN_KILLS, 3, 60,
      { "all 6F8FA6; under all 6F8FA6; body sides num D4D8DA 542 34 60 5", "THIN AIR" }, { 2, 0, 0, 0, -1 } },
    /* RAF Tornados in the Gulf, 1991: desert pink */
    { "DOORBELL",   NULL, 26, 18, 2, 0, WHEN_KILLS, 3, 60,
      { "all CDA287; under all CDA287; fin all C49A80; body sides num 26262A 060 24 52 5", "DOORBELL" }, { 0, 2, 0, -1, 0 } },
    /* Su-57: pixels */
    { "PATENT",     NULL, 27, 22, 2, 0, WHEN_LOW, 15, 0,
      { "all B4BFC4; pixels 6C7B85 40 52 5 9; pixels 46525B 34 26 8 9; under all A8C0CE; z0-8 all E6E8E6", "PATENT" }, { 0, 0, -1, 2, 0 } },
    /* RAF trainer yellow, black before the pilot */
    { "CANARY",     NULL, 28, 20, 2, 0, WHEN_KILLS, 3, 90,
      { "all E8B41E; under all E8B41E; top z8-34 x0-16 all 1E1E20; top x52-62 all 1E1E20; under x52-62 all 1E1E20; body sides num 1E1E20 028 26 44 5", "CANARY" }, { 0, 0, 0, 2, -1 } },
    /* bare metal with the stripes of June 1944 */
    { "COINTOSS",   NULL, 29, 21, 2, 0, WHEN_GUN, 1, 0,
      { "all AEB4B8; clouds A2A8AD 30 40 3; under all AEB4B8; top x54-84 all F0F0EE; top x60-66 all 1C1C1E; top x72-78 all 1C1C1E; under x54-84 all F0F0EE; "
        "under x60-66 all 1C1C1E; under x72-78 all 1C1C1E; fin all AEB4B8", "COINTOSS" }, { 1, 1, -1, 0, 0 } },
    /* US Air Force, 1980s: European One */
    { "GALLOWS",    NULL, 30, 23, 2, 0, WHEN_OTHERS, 4, 0,
      { "all 4B5A3E; clouds 35463B 34 36 4; clouds 4A4F50 34 32 9; under all 4A4F50; under clouds 35463B 34 40 4", "GALLOWS" }, { 0, 1, 0, -1, 1 } },
    /* US aggressors: Snake */
    { "ANTIVENOM",  NULL, 31, 6, 3, 0, WHEN_CLEAN, 4, 0,
      { "all C9B48A; clouds 6E5D42 30 34 7; clouds 7C8F4A 30 30 3; under all A9B4B8", "ANTIVENOM" }, { 0, 1, 0, 1, -1 } },
    /* Su-35 prototype 701: greys and white, torn */
    { "EPITAPH",    NULL, 33, 17, 3, 0, WHEN_SAVE, 4, 6,
      { "all C9CDCE; splinter 7F878B 15 0 26 6; splinter 555C60 15 26 42 6; splinter E9EAEA 15 42 60 6; under all B4BCC0; z0-8 all E9EAEA", "EPITAPH" }, { 1, 0, 0, 1, -1 } },
    /* US Navy: tactical greys */
    { "PIGEON",     NULL, 34, 25, 3, 0, WHEN_KILLS, 4, 60,
      { "all 7C8A92; clouds 6A7A84 40 40 4; under all A6B1B7; top x80-200 all 8B979F", "PIGEON" }, { 0, 1, 1, -1, 0 } },
    /* US Navy F-4, 1977: Keith Ferris's splinter */
    { "BYPASS",     NULL, 35, 19, 2, 0, WHEN_LOW, 20, 0,
      { "all A3A49C; splinter 737F88 16 0 28 3; splinter 4A565F 16 28 50 3; splinter C6CACB 16 50 66 3; under all A3A49C; under splinter 737F88 16 0 40 3", "BYPASS" }, { 1, 0, -1, 1, 0 } },
    /* US Air Force over Vietnam */
    { "FIRESALE",   NULL, 36, 20, 2, 0, WHEN_TIME, 120, 0,
      { "all 98775A; clouds 57663F 32 40 4; clouds 3B4A36 32 28 9; under all C6C7BE", "FIRESALE" }, { 1, 1, 0, 0, -1 } },
    /* RAF: barley grey, red fin and spine */
    { "NOTARY",     NULL, 37, 10, 3, 0, WHEN_OTHERS, 3, 0,
      { "all A0AAAD; under all A9B2B4; fin all B01822; top z26-101 x0-9 all B01822; z0-10 all 8A9396; fin y88-200 all EDEDEA", "NOTARY" }, { 0, 1, 1, 0, -1 } },
    /* Ukrainian Su-27: grey pixels */
    { "PARITY",     NULL, 38, 16, 3, 0, WHEN_CLEAN, 4, 0,
      { "all A7ABA6; pixels 7D8486 26 44 5 8; pixels 535A5C 26 26 8 8; under all B9C0C2; z0-9 all E2E4E0; body sides num 2C58A8 058 19 27 7", "PARITY" }, { 0, 0, 1, 1, -1 } },
    /* US Air Force: two ghost greys */
    { "GHOSTBIT",   NULL, 39, 27, 3, 0, WHEN_HIGH, 20, 0,
      { "all 8B979F; clouds A6B1B7 40 45 3; under all A6B1B7; body sides num 5A6369 054 30 56 5", "GHOSTBIT" }, { 1, 0, 1, -1, 0 } },
    /* Japanese aggressor F-15: bold patches over grey */
    { "METER",      NULL, 40, 4, 2, 0, WHEN_TIME, 120, 0,
      { "all 9AA5AB; splinter 2F4C38 30 0 30 8; splinter 1F2224 30 30 52 8; under all 9AA5AB; body sides num ECECEC 095 19 21 5", "METER" }, { 1, 1, 0, -1, 0 } },
    /* the first F-15s, 1973: air superiority blue */
    { "HALO",       NULL, 41, 6, 2, 0, WHEN_WINGS, 1, 0,
      { "all 7FA3BC; clouds 91B3C9 40 46 4; under all 91B3C9", "HALO" }, { -1, 0, 1, 1, 0 } },
    /* Iranian F-14: "Asia Minor" */
    { "SALVAGE",    NULL, 43, 7, 2, 0, WHEN_CLEAN, 3, 0,
      { "all BE9A5E; clouds 7C5638 34 34 4; clouds 3B4A36 34 28 9; under all C6C7BE", "SALVAGE" }, { -1, 0, 0, 0, 2 } },
    /* the "Gray Dragon" F-117, 2004: two greys */
    { "SNOOZE",     NULL, 44, 5, 2, 0, WHEN_LOW, 15, 0,
      { "all 8B979F; clouds 6E7A82 44 48 6; under all 8B979F", "SNOOZE" }, { 0, -1, 1, 0, 1 } },
    /* French Mirage 2000: two blue greys */
    { "MIRAGE 2",   NULL, 45, 1, 2, 0, WHEN_KILLS, 3, 90,
      { "all 7E9DB2; clouds 4A6076 44 46 7; under all 9DB4C2; z0-9 all 24282C", "MIRAGE 2" }, { 0, 0, -1, 1, 1 } },
    /* Italian display team: blue, the flag under the wings */
    { "ENCORE",     NULL, 46, 21, 3, 0, WHEN_OTHERS, 4, 0,
      { "all 1E3F8A; under all 1E3F8A; under x30-52 all 1E8A4A; under x52-74 all F0F0EE; under x74-200 all C81E22; fin y80-200 all F0F0EE", "ENCORE" }, { -1, 0, 0, 2, 0 } },
    /* RAF V-bombers: anti-flash white */
    { "TURING",     NULL, 48, 25, 3, 0, WHEN_GUN, 1, 0,
      { "all F2F3F1; under all F2F3F1; top x84-200 all E4E8EA", "TURING" }, { -1, 2, 0, 0, 0 } },
    /* target tugs: silver over black and yellow */
    { "OHM",        NULL, 50, 20, 3, 0, WHEN_TIME, 120, 0,
      { "all B4B9BC; under all E8B41E; under stripe 1C1C1E 13 50 45; sides y0-46 all E8B41E; sides y0-46 stripe 1C1C1E 13 50 45; fin all E8B41E", "OHM" }, { 1, -1, 0, 0, 1 } },
    /* RAF trainers today: black all over */
    { "MUTE",       NULL, 51, 18, 3, 0, WHEN_SAVE, 4, 5,
      { "all 1A1B1E; under all 1A1B1E", "MUTE" }, { 0, 1, -1, 1, 0 } },
    /* RAF until the 1990s: dark green and dark sea grey */
    { "INTEREST",   NULL, 52, 6, 3, 0, WHEN_KILLS, 4, 90,
      { "all 5C666D; clouds 3F4B38 38 48 5; under all 8D989C; z0-8 all 24282C", "INTEREST" }, { 1, 1, 0, 0, 0 } },
    /* guests */
    { "CIPHER",     "ZERO", 5, 4, 3, 0, WHEN_CLEAN, 5, 0,
      { "all AFB9C1; clouds 929EA9 33 34 5; under all B9BEBC; z0-9 all 979D9C; top z50-86 x42-200 all 293F64; under z50-86 x42-200 all 293F64; fin all 9AA7B1; fin y62-200 all 293F64; "
        "z86-101 x34-200 all 293F64; body sides num 26282A 032 19 21 5; fin sides num 292D35 032 88 45 5", "CIPHER" }, { 1, 1, 0, 1, 0 } },
    { "GRABACR 1",  "5", 9, 17, 3, 1, WHEN_GUN, 2, 0,
      { "all 1E2026; clouds 978C77 16 31 19; clouds DBDAD5 18 36 13; under all 25272A; under z40-58 x14-34 all C1A356; "
        "under z67-78 x8-23 all C1A356; z0-24 all 1E2026; body sides num E0DFD7 609 18 30 5", "GRABACR 1" }, { 0, 1, 0, 1, 1 } },
    { "ZOE",        "2", 14, 4, 3, 0, WHEN_TIME, 90, 0,
      { "all B81D29; under all 971829; z0-9 all 8B1823; top rim A11B28 0 8", "ZOE" }, { 2, 0, 0, 1, 0 } },
    { "PIXY",       "ZERO", 16, 4, 3, 0, WHEN_KILLS, 4, 60,
      { "all B9C0C2; clouds 889398 42 42 5; under all C2C8C8; z0-9 all DADDDC; top z50-86 x41-200 starboard all B52834; "
        "under z50-86 x41-200 starboard all B52834; body sides num 26282A 011 19 21 5; fin sides num 26282A 011 88 45 5", "PIXY" }, { 0, 2, 0, 1, 0 } },
    { "ARCHANGE",   "7", 17, 16, 3, 0, WHEN_GUN, 2, 0,
      { "all 2E323B; under all DADDDD; sides body y0-34 all DADDDD; z0-10 all E6E8E8; x68-71 z54-90 all D3D9D9; x71-200 z54-90 all E76524; "
        "fin all E76524; fin y90-200 all E6E8E8; body sides num EF621D 09 17 30 5", "ARCHANGE" }, { 0, 0, 1, 2, 0 } },
    { "YELLOW 13",  "04", 21, 16, 3, 1, WHEN_KILLS, 4, 90,
      { "all AAB1B5; splinter 7D8891 11 0 34 4; splinter 606D79 11 34 53 4; under all B6C1C9; z0-11 all C4CBCD; x78-200 z58-90 all EDC52B; "
        "fin y87-200 all EDC52B; x0-9 z93-200 all EDC52B; body sides num F9D853 013 16.5 30 5", "YELLOW 13" }, { 1, 0, 0, 2, 0 } },
    { "MOBIUS 1",   "04", 27, 6, 3, 0, WHEN_CLEAN, 5, 0,
      { "all B6C2CC; clouds 899AA9 30 40 4; under all 758796; sides body y0-36 all 758796; top rim C9D2D7 0 14; fin all 93A2AE; fin y92-200 all ACBBC6; "
        "fin sides num 2C3238 118 79 46 5", "MOBIUS 1" }, { 1, 1, 0, 1, 0 } },
    { "OFNIR 1",    "5", 28, 16, 3, 1, WHEN_SAVE, 5, 5,
      { "all 919CA5; top z22-101 x0-52 all 59626D; top x35-200 edge BCC5CD 0 24; under all BCC5CD; "
        "sides body y0-38 all BCC5CD; z0-10 all 757E87", "OFNIR 1" }, { 2, 1, 0, 0, 0 } },
    { "PASTERNAK",  "6", 33, 8, 3, 0, WHEN_OTHERS, 4, 0,
      { "all 90382E; clouds 231E21 18 38 7; clouds 5E2B29 14 29 3; z0-26 all 1B1C20; under all 3A2022; under clouds 1B1C20 26 50 7; "
        "x44-200 z54-88 edge CCD1D5 0 22; body sides num CBD36A 009 21 54 5", "PASTERNAK" }, { 0, 2, 1, 0, 0 } },
    { "HUGIN",      "7", 34, 27, 3, 0, WHEN_TIME, 60, 0,
      { "all 242326; splinter 343033 15 0 34 6; under all 18181B; top z14-46 x11-15 all B3B7BF; top z60-61.2 x15-62 all B3B7BF; "
        "top z60-81 x62-64 all B3B7BF; fin y70-200 all 343033", "HUGIN" }, { 2, 0, -1, 2, 0 } },
    { "ARES",       "8", 35, 6, 3, 1, WHEN_SAVE, 5, 6,
      { "all 1D2026; top z13-52 x0-34 rim DB8A31 14 27; top z12-13.5 x0-20 all DB8A31; top z36-101 x34-96 edge DB8A31 34 48; "
        "under z36-101 x34-96 edge DB8A31 34 48; top x44-46 z58-74 all B6222D; top x60-62 z64-76 all B6222D; top x44-62 z73-75 all B6222D; "
        "fin sides edge DB8A31 24 38; top num E4E6E8 022 33 13 5 1", "ARES" }, { 0, 1, 1, 0, 1 } },
    { "SELENE",     "8", 36, 26, 3, 0, WHEN_HIGH, 30, 0,
      { "all EBEEF1; top rim A6B0BC 0 19; top x88-200 all A6B0BC; under all D7DEE5; under rim A6B0BC 0 22; top num 24282C 011 19 10 5 1", "SELENE" }, { 1, 0, 2, 0, 0 } },
    { "WIT",        "7", 38, 16, 3, 1, WHEN_TIME, 90, 0,
      { "all 202731; under all 85B6D1; sides body y0-34 all 85B6D1; z0-10 all 191E26", "WIT" }, { 1, 0, 1, 1, 0 } },
    { "TRIGGER",    "7", 46, 6, 3, 0, WHEN_KILLS, 5, 90,
      { "all 9AA5AB; clouds 7A858B 36 42 9; clouds 58656E 26 18 2; under all A9B3B8; top rim B9C1C4 0 13; fin all 7A858B; "
        "body sides num 2C3238 015 18 30 5", "TRIGGER" }, { 0, 2, -1, 2, 0 } },
    { "BLAZE",      "5", 52, 4, 3, 3, WHEN_CLEAN, 5, 0,
      { "all 1F2129; under all 292C35; z0-9 all 17191D; fin y91-200 all B02231; body sides num 939CA4 016 19 21 5", "BLAZE" }, { 0, 1, 1, 0, 1 } },
};
_Static_assert(AC3_COUNT(k_ace) <= ACE_LIMIT, "two words of the file");
static u32 s_beaten[2];

u32 aces(void) { return AC3_COUNT(k_ace); }
const Ace *ace(u32 k) { return k < AC3_COUNT(k_ace) ? &k_ace[k] : NULL; }
bool ace_beaten(u32 k) { return k < AC3_COUNT(k_ace) && s_beaten[k / 32] >> k % 32 & 1u; }
bool ace_guest(u32 k) { return k < AC3_COUNT(k_ace) && k_ace[k].game != NULL; }
static u32 number(const Ace *a) { return (u32)(a - k_ace); }
const Ace *ace_before(const Ace *guest)
{
    for (u32 k = 0; k < AC3_COUNT(k_ace); ++k) if (!k_ace[k].game && k_ace[k].mission == guest->mission) return &k_ace[k];
    return NULL;
}
const char *ace_plane_name(const Ace *a) { return a->plane == 27 ? "UI-4054" : k_aircraft[a->plane].model; }

void ace_condition(const Ace *a, char *to, u32 size)
{
    static const char *const k_says[] = {
        [WHEN_KILLS] = "SHOOT DOWN %u ENEMIES WITHIN %u SECONDS", [WHEN_TIME] = "DESTROY A TARGET IN THE FIRST %u SECONDS",
        [WHEN_CLEAN] = "SHOOT DOWN %u ENEMIES WITHOUT BEING HIT", [WHEN_OTHERS] = "DESTROY %u ENEMIES THAT ARE NOT TARGETS",
        [WHEN_GUN] = "SHOOT DOWN %u ENEMIES WITH THE GUN", [WHEN_SAVE] = "DESTROY %u ENEMIES WITH %u MISSILES AT MOST",
        [WHEN_LOW] = "FLY BELOW 500 FT FOR %u SECONDS IN ALL", [WHEN_HIGH] = "CLIMB ABOVE %u000 FT", [WHEN_WINGS] = "LET A WINGMAN SHOOT DOWN AN ENEMY" };
    snprintf(to, size, menu_word(a->when == WHEN_GUN && a->n == 1 ? "SHOOT DOWN AN ENEMY WITH THE GUN" : k_says[a->when]), a->n, a->m);
}

/* ---- a mission ---- */

enum { RECENT = 8 };
static struct {
    const Ace *who;                     /* who may come */
    bool ready, met, came, beaten;
    u32 ticks, low, hp, missiles;
    u32 kills, others, guns, wings;     /* what has been done so far */
    bool hit, target;                   /* the player has been hit; a target is down */
    u32 at[RECENT];                     /* when: the last eight */
    u32 said;                           /* ticks his name is still shown */
    u32 again;                          /* ticks until he tries to come once more */
} s_ace;

const Ace *ace_of_mission(s32 mission)
{
    const s32 level = mem_r32s(mem_r32(G_SCENE) + 916);         /* 0 EASY, 1 NORMAL, 2 HARD, 3 VERY HARD */
    const Ace *own = NULL, *guest = NULL;
    if (level < 1) return NULL;
    for (u32 k = 0; k < AC3_COUNT(k_ace); ++k) if (k_ace[k].mission == mission) { if (k_ace[k].game) guest = &k_ace[k]; else own = &k_ace[k]; }
    return own && guest && level >= 2 && ace_beaten(number(own)) ? guest : own;
}
void aces_fit(const Ace *a)
{
    memset(&s_ace, 0, sizeof s_ace);
    s_ace.who = a;
}
void aces_ready(void)
{
    if (!s_ace.who || !extra_slot(EXTRA_ACE)) { s_ace.who = NULL; return; }
    s_ace.ready = extra_ready(EXTRA_ACE, s_ace.who->plane, &s_ace.who->paint);
    if (!s_ace.ready) s_ace.who = NULL;                         /* (no UNITS.BIN, or no such aircraft in it) */
}

static u32 of_his(u32 i)                                     /* 1: he himself, 2 and on those with him, 0: neither */
{
    for (u32 k = EXTRA_ACE; s_ace.came && k < EXTRAS; ++k) if (i && extra_slot(k) == i) return k - EXTRA_ACE + 1;
    return 0;
}
const char *ace_name(u32 i) { return of_his(i) == 1 ? s_ace.who->name : NULL; }

void aces_shot(void) { ++s_ace.missiles; }
void aces_down(u32 i, u32 by, u32 hits)
{
    if (!s_ace.who) return;
    if (of_his(i)) {
        if (of_his(i) != 1) return;
        s_ace.beaten = true; s_ace.said = 5 * TICKS;
        s_beaten[number(s_ace.who) / 32] |= 1u << number(s_ace.who) % 32;
        g_settings_dirty = 1;                                   /* (written once there is time: aces_format) */
        sound_play(62);
        return;
    }
    if (!(mem_r32(slot(i)) & 0x80u)) return;                 /* (no enemy) */
    if (by) { if (by < 32 && (mem_r32(slot(by)) & 0x40u)) ++s_ace.wings; return; }
    s_ace.at[s_ace.kills++ % RECENT] = s_ace.ticks;
    if (mem_r32(G_SLOT_FLAGS + 4 * i) & TARGET) s_ace.target = true; else ++s_ace.others;
    if ((hits & 0x3Fu) && !(hits & 0x7FC0u)) ++s_ace.guns;
}

static bool met(void)
{
    const Ace *const a = s_ace.who;
    switch (a->when) {
    case WHEN_KILLS:  return s_ace.kills >= a->n && s_ace.at[(s_ace.kills - 1) % RECENT] - s_ace.at[(s_ace.kills - a->n) % RECENT] <= (u32)a->m * TICKS;
    case WHEN_TIME:   return s_ace.target && s_ace.ticks <= (u32)a->n * TICKS;
    case WHEN_CLEAN:  return s_ace.kills >= a->n && !s_ace.hit;
    case WHEN_OTHERS: return s_ace.others >= a->n;
    case WHEN_GUN:    return s_ace.guns >= a->n;
    case WHEN_SAVE:   return s_ace.kills >= a->n && s_ace.missiles <= a->m;
    case WHEN_LOW:    return s_ace.low >= (u32)a->n * TICKS;
    case WHEN_HIGH:   return -(mem_r32s(slot(0) + 12) >> 12) >= a->n * FT_1000;
    default:          return s_ace.wings >= a->n;
    }
}

/* From ahead and to one side, those with him behind him */
static bool comes(void)
{
    const Ace *const a = s_ace.who;
    const u32 p = slot(0);
    const float turn = (float)(mem_r16(p + 26) & 0x3FFFu) * 0.000383495f + ((s_ace.ticks & 1u) ? 0.7f : -0.7f);
    GUEST_FRAME(f, 0x20);
    const u32 at = FRAME_AT(f, 0x10);
    for (u32 k = 0; k <= a->others; ++k) {
        const u32 who = EXTRA_ACE + k;
        if (!extra_slot(who)) break;
        ExtraUnit u = { .plane = a->plane, .side = SIDE_ENEMY, .skill = k ? 2 : a->skill, .pilot = 255, .seeks = 0, .paint = &a->paint };
        const float back = FAR + 500.0f * (float)((k + 1) / 2), side = (k & 1u ? 500.0f : -500.0f) * (float)((k + 1) / 2);
        u.at[0] = mem_r32s(p + 8) + (s32)((sinf(turn) * back + cosf(turn) * side) * 4096);
        u.at[2] = mem_r32s(p + 16) + (s32)((cosf(turn) * back - sinf(turn) * side) * 4096);
        mem_w32(at, (u32)u.at[0]); mem_w32(at + 4, 0xF0000000u); mem_w32(at + 8, (u32)u.at[2]);
        u.at[1] = AC3_MIN(mem_r32s(p + 12) - 300 * 4096, ground_height(at, 0, 0) - 1800 * 4096);
        u.turn = (u16)((s32)(turn * 2607.5945f) + 0x2000) & 0x3FFFu;            /* (towards the player) */
        const s32 lib = wing_plane_lib(a->plane);
        const UnitModel *const m = lib < 0 ? NULL : unit_model((u32)lib);
        const u32 usual = m ? m->hit[0] | (u32)m->hit[1] << 8 : 140;
        u.points = (s16)(k ? 0 : AC3_CLAMP(usual, 100u, 200u) * (a->game ? 3 : 2));
        if (!extra_comes(who, &u)) return k != 0;
    }
    return true;
}

void aces_tick(void)
{
    if (!s_ace.who || (mem_r32(slot(0)) & 0x1C000u) != 0x1C000u || mem_r32(mem_r32(G_WORLD) + 4) != 4) return;
    const u32 hp = (u32)mem_r16s(slot(0) + E_HP);
    if (s_ace.said) --s_ace.said;
    if (s_ace.came) return;
    if (!s_ace.ticks++) s_ace.hp = hp;
    if (hp < s_ace.hp) s_ace.hit = true;
    s_ace.hp = hp;
    if (s_ace.who->when == WHEN_LOW && ground_height(slot(0) + 8, 0, 0) - mem_r32s(slot(0) + 12) < FT_500 * 4096) ++s_ace.low;
    if (!s_ace.met && !(s_ace.met = met())) return;
    if (s_ace.again) { --s_ace.again; return; }
    if (comes()) { s_ace.came = true; s_ace.said = 5 * TICKS; sound_play(62); }
    else s_ace.again = 2 * TICKS;
}

void aces_draw(void)
{
    if (!s_ace.said || !s_ace.who || (mem_r32(mem_r32(G_SCENE)) & 0x20000000u) || g_seat) return;
    if (s_ace.said > 4 * TICKS && s_ace.said / 4 % 2) return;                   /* (blinks at first) */
    char line[48];
    if (s_ace.beaten) snprintf(line, sizeof line, "%s %s", s_ace.who->name, menu_hud_word("SHOT DOWN"));
    else snprintf(line, sizeof line, "%s  %s", menu_hud_word("ACE"), s_ace.who->name);
    const u32 world = mem_r32(G_WORLD), rgb = (hud_rgb_at(HUD_COLOR) >> 1) & 0x7F7F7Fu;
    mem_w32(world + 20, text_chars(mem_r32(world + 16), mem_r32(world + 20), 160 - 4 * (u32)strlen(line), 50, rgb, line));
}

/* ---- AC3EXT.CFG ---- */

int aces_format(char *to, int size)
{
    if (!s_beaten[0] && !s_beaten[1]) { if (size) *to = 0; return 0; }
    const int n = snprintf(to, (size_t)size, "aces=%X %X\n", (unsigned)s_beaten[0], (unsigned)s_beaten[1]);
    return n < size ? n : size - 1;
}
int aces_parse_line(const char *line)
{
    unsigned a, b;
    if (strncmp(line, "aces=", 5) || sscanf(line + 5, "%x %x", &a, &b) != 2) return 0;
    s_beaten[0] = a; s_beaten[1] = b;
    return 1;
}

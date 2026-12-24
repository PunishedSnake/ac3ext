/*
 * logic/menu_words.h - what the port's own menu pages say, in the languages
 * the translation patches bring (menu_words.c).
 */
#ifndef AC3_LOGIC_MENU_WORDS_H
#define AC3_LOGIC_MENU_WORDS_H

enum { TONGUE_ENGLISH, TONGUE_JAPANESE, TONGUE_ITALIAN };
int menu_tongue(void);
/* the pictures of KEY CONFIG are the original's: their letters are where control_page.c looks for them */
int menu_english_art(void);

/* A word of the buttons and panels, given in English: capitals of the game's
 * own fonts. The Japanese original has English ones there too. */
const char *menu_word(const char *english);
const char *menu_hud_word(const char *english);        /* for the HUD's letters, which have no apostrophe */
/* The same word as the boxes with sentences have it, in UTF-8 (kit_say). */
const char *menu_say(const char *english);
const char *menu_pair(const char *name, const char *value);          /* "Name: value", for such a box */
int menu_nemo(void);                    /* Project NEMO's translation */

#endif

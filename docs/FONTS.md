# Letters of the port's menu pages

The boxes with sentences and the circles in the game's menus are pictures, and
each translation patch drew its own. The port's pages need words that none of
those have, so `game/logic/menu_faces.c` holds a few typefaces of its own, one
like each translation's: letters of 10 to 23 lines with 16 greys, drawn by
`tools/menu_faces.py` from fonts under the SIL Open Font License 1.1. The fonts
themselves are not in the repository.

| Face | For | From |
| --- | --- | --- |
| `SAY_LWT` | the boxes of Load Word Team's English and Italian patches (and of any other) | Open Sans ExtraBold, Copyright 2020 The Open Sans Project Authors (https://github.com/googlefonts/opensans) |
| `SAY_NEMO` | those of Project NEMO's | Barlow Semi Condensed SemiBold, Copyright 2017 The Barlow Project Authors (https://github.com/jpt/barlow) |
| `SAY_JP` | those of the Japanese original; only the letters `menu_words.c` needs | M PLUS 1p Medium, Copyright 2016 The M+ Project Authors |
| `RING` | FREE FLIGHT in the simulator's third circle | Oswald Bold, Copyright 2016 The Oswald Project Authors (https://github.com/googlefonts/OswaldFont) |
| `LABEL` | KEY CONFIG's MODERN and its notes, where a patch drew that page anew | Oswald Bold |
| `HEAD` | in the hangar: the number of the version beside MODEL-ID, the words of the wingmen's page | Open Sans ExtraBold |
| `CLASS` | MODEL DISPLAY's class of what nobody can fly, English and Italian | Barlow Semi Condensed SemiBold |

The hangar's name plates for aircraft of another game (`tools/ac3lib/plate_data.py`, drawn
by `tools/plate_letters.py`) are in Anton, Copyright 2020 The Anton Project Authors
(https://github.com/googlefonts/AntonFont); the TLS's weapon card (`game/logic/tls_card.h`)
has its name in Barlow Semi Condensed Bold. JAILBREAK's key (`game/logic/jailbreak_art.h`) has
its J in Anton and its name in Barlow.

The words are in `game/logic/menu_words.c`. After a change there, run the tool
again: it draws the Japanese letters it finds in that file. The page of texture
memory they go to has room for eight or nine lines of 25 Japanese letters
(`menu_kit.c`, `FACES_AT`).

The Mission Builder's editor in the air has letters of its own
(`game/logic/editor_letters.c`, drawn by `tools/editor_letters.py`): Barlow Semi
Condensed SemiBold for text, Oswald Medium for headings, M PLUS 1p Medium for the
Japanese letters its words need (`game/logic/editor_words.c`), and signs for the pad's
buttons, which the tool draws itself. After a change to a Japanese word there, run it
again.

These letters are a derivative of the fonts above and stay under the same
licence:

```
-----------------------------------------------------------
SIL OPEN FONT LICENSE Version 1.1 - 26 February 2007
-----------------------------------------------------------

PREAMBLE
The goals of the Open Font License (OFL) are to stimulate worldwide
development of collaborative font projects, to support the font
creation efforts of academic and linguistic communities, and to
provide a free and open framework in which fonts may be shared and
improved in partnership with others.

The OFL allows the licensed fonts to be used, studied, modified and
redistributed freely as long as they are not sold by themselves. The
fonts, including any derivative works, can be bundled, embedded,
redistributed and/or sold with any software provided that any reserved
names are not used by derivative works. The fonts and derivatives,
however, cannot be released under any other type of license. The
requirement for fonts to remain under this license does not apply to
any document created using the fonts or their derivatives.

DEFINITIONS
"Font Software" refers to the set of files released by the Copyright
Holder(s) under this license and clearly marked as such. This may
include source files, build scripts and documentation.

"Reserved Font Name" refers to any names specified as such after the
copyright statement(s).

"Original Version" refers to the collection of Font Software
components as distributed by the Copyright Holder(s).

"Modified Version" refers to any derivative made by adding to,
deleting, or substituting -- in part or in whole -- any of the
components of the Original Version, by changing formats or by porting
the Font Software to a new environment.

"Author" refers to any designer, engineer, programmer, technical
writer or other person who contributed to the Font Software.

PERMISSION & CONDITIONS
Permission is hereby granted, free of charge, to any person obtaining
a copy of the Font Software, to use, study, copy, merge, embed,
modify, redistribute, and sell modified and unmodified copies of the
Font Software, subject to the following conditions:

1) Neither the Font Software nor any of its individual components, in
Original or Modified Versions, may be sold by itself.

2) Original or Modified Versions of the Font Software may be bundled,
redistributed and/or sold with any software, provided that each copy
contains the above copyright notice and this license. These can be
included either as stand-alone text files, human-readable headers or
in the appropriate machine-readable metadata fields within text or
binary files as long as those fields can be easily viewed by the user.

3) No Modified Version of the Font Software may use the Reserved Font
Name(s) unless explicit written permission is granted by the
corresponding Copyright Holder. This restriction only applies to the
primary font name as presented to the users.

4) The name(s) of the Copyright Holder(s) or the Author(s) of the Font
Software shall not be used to promote, endorse or advertise any
Modified Version, except to acknowledge the contribution(s) of the
Copyright Holder(s) and the Author(s) or with their explicit written
permission.

5) The Font Software, modified or unmodified, in part or in whole,
must be distributed entirely under this license, and must not be
distributed under any other license. The requirement for fonts to
remain under this license does not apply to any document created using
the Font Software.

TERMINATION
This license becomes null and void if any of the above conditions are
not met.

DISCLAIMER
THE FONT SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO ANY WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT
OF COPYRIGHT, PATENT, TRADEMARK, OR OTHER RIGHT. IN NO EVENT SHALL THE
COPYRIGHT HOLDER BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,
INCLUDING ANY GENERAL, SPECIAL, INDIRECT, INCIDENTAL, OR CONSEQUENTIAL
DAMAGES, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
FROM, OUT OF THE USE OR INABILITY TO USE THE FONT SOFTWARE OR FROM
OTHER DEALINGS IN THE FONT SOFTWARE.
```

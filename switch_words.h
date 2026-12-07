/* Zax.exe's LAN switch words left out of a typed value (the player name, the host's address), as zax-redone's port launcher does
 * (portlauncher/options.c text_value, batches RV-7 and RV-13): the game finds -connect, -host, -name and -hostname by a case-insensitive
 * substring search over its whole command line, inside a quoted value too (zax-decomp app_base.cpp CommandLine_Has), so a name
 * "Bob -connect 10.0.0.9" joined that host and "Zax --host" hosted. Every '-' of a run directly before such a word is left out, so no
 * switch word follows a '-' in the result; every other character stays. In place. Own header so a native test includes this very code. */
#pragma once

static void drop_switch_words(char *s)
{
    static const char *const WORDS[] = {"connect", "host", "name"};
    char *w = s;
    for (const char *p = s; *p; p++) {
        int word = 0;
        if (*p == '-')
            for (unsigned k = 0; k < sizeof WORDS / sizeof *WORDS && !word; k++) {
                int n = 0;
                while (WORDS[k][n] && p[1 + n] && (p[1 + n] | 0x20) == WORDS[k][n])
                    n++;
                word = !WORDS[k][n];
            }
        if (!word)
            *w++ = *p;
        else
            while (w > s && w[-1] == '-')
                w--;
    }
    *w = 0;
}

/* The DLL's own switches with a value (/Map, /Spawn, /Difficulty, /NoPack, /Fix, /Fix:Name) and their values, overwritten
 * with blanks in the buffer GetCommandLineA returns once DllMain has read them. Zax.exe looks for its own options
 * (-connect, -host, -name, /SkipMovies, /ScreenWidth, ...) as case-insensitive substrings anywhere in that line, inside a
 * quoted value too: a map "Eigene/Re-Connect 2" made the game try a LAN join at its start (review5 P77-1). Its start
 * code reads the line after every DllMain; the length stays the same, so nothing else of the line moves (the game
 * copies it to its heap, which the replays compare by size). The log keeps the line as it was given.
 * A next token that starts with / or - is a switch of its own, not a value (/Spawn -connect x keeps -connect). A value
 * with an unterminated quote is blanked only up to the next " /" or " -" (the rest stays Zax.exe's); the return value
 * counts such values. Own header so the native tests include this very code. */
#pragma once
#include "mini.h"

static int blank_own_switches(char *cmd)
{
    static const char *const OWN[] = {"/Map", "/Spawn", "/Difficulty", "/NoPack", "/Fix"};
    int unterminated = 0;
    const char *e;
    for (const char *t = next_token(cmd, &e); t; t = next_token(e, &e)) {
        int own = e - t > 5 && str_nieq(t, "/Fix:", 5) == 0, with_value = 0;
        for (int i = 0; !own && i < (int)(sizeof OWN / sizeof OWN[0]); i++)
            own = with_value = token_is(t, e, OWN[i]);
        if (!own)
            continue;
        for (char *w = (char *)t; w < e; w++)
            *w = ' ';
        if (!with_value)
            continue;
        const char *v = next_token(e, &e);
        if (!v)
            break;
        if (*v == '/' || *v == '-') {   /* no value: the next token is a switch of its own */
            e = v;
            continue;
        }
        int quotes = 0;
        for (const char *q = v; q < e; q++)
            quotes += *q == '"';
        if (quotes & 1) {   /* unterminated: next_token ran to the line's end */
            const char *stop = v;
            while (stop < e && !(stop[0] == ' ' && (stop[1] == '/' || stop[1] == '-')))
                stop++;
            unterminated++;
            e = stop;
        }
        for (char *w = (char *)v; w < e; w++)
            *w = ' ';
    }
    return unterminated;
}

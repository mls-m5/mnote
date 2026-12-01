# MNote

A small Android app (2014) for writing notes (music) on a staff: the
buttons at the bottom add notes of seven heights, the row under them chooses
the note value (whole note to a 32nd note). The settings screen switches
between classic notation ("Klassisk notskrift", on a staff) and the
author's own note shapes without staff lines.

The Android project is in `src/` and `res/`, as it was. `cpp/` has a port of
it to C++ with matgui (SDL2 and OpenGL), which builds on Linux and with
Emscripten.

## Building

The matgui submodule (with its own submodules) is needed:

    git submodule update --init --recursive

Native (needs SDL2, SDL2_image and OpenGL):

    cmake -S . -B build
    cmake --build build
    ./build/mnote

Web (Emscripten):

    emcmake cmake -S . -B build-web
    cmake --build build-web

This gives `build-web/mnote.html` (with its `.js` and `.wasm`), to be served
over http. `-DWEB_SHELL_FILE=<file>` uses another HTML shell.

The Android version needs the old Android SDK with the support libraries
(`ActionBarActivity`, API 19); it is not built here.

## The C++ port

- `NoteView`, `NoteButton`, `Note` and `FileManager` are the Java classes,
  with the drawing done by a small `Canvas` and `Path` in `canvas.h` (lines,
  arcs and filled triangles with matgui).
- The navigation drawer ("Redigera", "Öppna", "Section 3") and the action
  bar's menu ("Settings", "spara") are a row of buttons at the top, with
  the title of the page first. "Example action", which did nothing, is left
  out.
- "Settings" shows the check box in place of the page, "Tillbaka" goes back.
  The setting is kept while the program runs (Android kept it in its
  preferences).
- Saving writes `mnotes/apa.bepa.note` in the home folder (on Android on
  the external storage; on the web in the browser's memory, lost when the
  page is closed).
- The buttons are drawn in matgui's style; the note buttons are light grey
  like Android's so that the black notes show.

## Status

What the app did, the port does too, including what was unfinished:

- Works: adding notes with the note buttons, choosing the note value,
  wrapping to a new staff when the line is full, the list of ten staffs
  under "Öppna" and "Section 3", and the two note styles.
- Saving writes the text `a1 b4`, not the notes (`getDataString` was a
  placeholder), and nothing loads it (`load` and `parseString` were never
  finished).
- The erase button and the "3" (triplet) button do nothing; they had no
  listeners.
- Going to another page and back starts again with the four example notes
  (the page was recreated). A new note style shows on the next page made
  after the setting is changed, not on the page already shown.
- The notes are not clipped to their staff as on Android: the stems of the
  highest notes reach above it.
- Tested natively under Xvfb (the pages, adding notes, the setting and
  saving were checked with screenshots). The web build has not been tested
  in a browser yet.

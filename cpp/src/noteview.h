#pragma once

#include "canvas.h"
#include "matgui/button.h"
#include "matgui/view.h"
#include "note.h"
#include <list>
#include <string>

// NoteView.java: a staff with the notes written so far. The notes are
// added to the newest NoteView (globalNoteView) by the note buttons.
class NoteView : public matgui::View {
public:
    static const int widthUnit = 20;
    static const int heightUnit = 20;
    static const int noteHeight = heightUnit * 5;

    static double noteValue;
    std::list<Note> noteList;

    static NoteView *globalNoteView;

    static double scale;

    static const int NOTESTYLE_M = 0;
    static const int NOTESTYLE_CLASSIC = 1;
    static bool showClaves;
    static int NoteStyle;

    // The setting "Klassisk notskrift" (pref_classic_mode), true by default.
    // On Android it was kept in the shared preferences; here it lasts as
    // long as the program runs.
    static bool classicModePreference;

    NoteView();
    ~NoteView() override;

    void draw() override;

    static void drawNote(Canvas &canvas,
                         double x,
                         double y,
                         int noteNum,
                         double noteLength,
                         bool centerMiddle,
                         bool flip);

    static void setNoteValue(double noteValue);
    static void createNote(int note);
    static void save();
    void load(std::string name);
    std::string getDataString();
    static void checkForPreferenceChange();

    // setMinimumHeight
    static double minimumHeight() {
        return (noteHeight + heightUnit * 2) * scale;
    }

private:
    void parseString(std::string load);
    static void tryInitStaticStuff();
};

// The light grey of Android's buttons, so that the black notes are seen
void setButtonStyle(matgui::View &button);

// NoteButton.java: a button with a note drawn on it. noteNum -1 draws note
// 1 (the value buttons).
class NoteButton : public matgui::Button {
public:
    int noteNum = -1;
    double noteValue = 1. / 8;

    NoteButton();

    void draw() override;
};

// The erase button (an ImageButton with ic_erase, a waste bin). Like on
// Android, nothing happens when it is pressed.
class EraseButton : public matgui::Button {
public:
    EraseButton();

    void draw() override;
};

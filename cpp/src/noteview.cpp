#include "noteview.h"
#include "filemanager.h"
#include <cmath>

namespace {

Path paths[7];
Path flagPath;
bool pathsMade = false;

// Paint: anti aliased black strokes of width 3, round caps
const int strokeWidth = 3;

void setBlack(Canvas &canvas) {
    canvas.paint.line.color(0, 0, 0);
    canvas.paint.fill.color(0, 0, 0);
}

const RectF noteRect = {-(float)(NoteView::heightUnit * 1.1),
                        0,
                        0,
                        (float)NoteView::heightUnit};

} // namespace

double NoteView::noteValue = 1. / 4.;
NoteView *NoteView::globalNoteView = nullptr;
double NoteView::scale = .5;
bool NoteView::showClaves = true;
int NoteView::NoteStyle = NOTESTYLE_CLASSIC;
bool NoteView::classicModePreference = true;

NoteView::NoteView() {
    tryInitStaticStuff();
    globalNoteView = this;

    noteList.push_back({1, .25});
    noteList.push_back({4, .25});
    noteList.push_back({2, 1. / 8});
    noteList.push_back({7, .25});

    checkForPreferenceChange();
}

NoteView::~NoteView() {
    // onDetachedFromWindow
    if (globalNoteView == this) {
        globalNoteView = nullptr;
    }
}

void NoteView::tryInitStaticStuff() {
    if (pathsMade) {
        return;
    }
    pathsMade = true;

    paths[0].moveTo(0, 0);

    paths[1].moveTo(0, 0);
    paths[1].arcTo({0, -heightUnit, widthUnit, 0}, 180, 180);
    paths[1].lineTo(widthUnit, 0);

    paths[2] = paths[1];
    paths[2].arcTo({widthUnit, -heightUnit, widthUnit * 2, 0}, 180, 180);
    paths[2].lineTo(widthUnit * 2, 0);

    paths[3].moveTo(0, 0);
    paths[3].lineTo(-widthUnit, -heightUnit);
    paths[3].lineTo(widthUnit, -heightUnit);

    paths[4].moveTo(0, 0);
    paths[4].lineTo(widthUnit, 0);
    paths[4].arcTo({widthUnit, -heightUnit, widthUnit * 2, 0}, 180, 180);
    paths[4].lineTo(widthUnit * 2, 0);

    paths[5].moveTo(0, 0);
    paths[5].arcTo(
        {0, -heightUnit / 3, widthUnit, heightUnit / 3}, 180, 359);

    paths[6].moveTo(0, 0);
    paths[6].lineTo(widthUnit, -heightUnit / 2);

    flagPath.moveTo(0, 0);
    flagPath.lineTo(widthUnit * 2, heightUnit);
    flagPath.lineTo(0, heightUnit / 2);
}

void NoteView::draw() {
    // The background of the light theme
    matgui::Paint background;
    background.line.style(matgui::DrawStyle::None);
    background.fill.color(1, 1, 1);
    background.drawRect(x(), y(), width(), height());

    Canvas canvas;
    setBlack(canvas);
    canvas.translate(x(), y());
    canvas.save();
    canvas.scale((float)scale, (float)scale);
    double drawX = widthUnit;
    double drawY = noteHeight + heightUnit;

    if (showClaves) {
        for (int i = 0; i < 5; ++i) {
            float y = heightUnit * i + noteHeight;
            canvas.drawLine(0, y, width(), y, strokeWidth);
        }
    }

    for (auto &n : noteList) {
        double offsetY = 0;
        bool flipY = false;
        if (showClaves) {
            offsetY = -n.note * heightUnit / 2;
            if (offsetY > 1) {
                flipY = true;
            }
        }
        drawNote(canvas, drawX, drawY + offsetY, n.note, n.value, false, flipY);
        double width = n.value * widthUnit * 16;
        if (width < widthUnit * 2.2) {
            width = widthUnit * 2.2;
        }
        drawX += width;
        if (drawX > this->width() / scale) {
            drawX = widthUnit;
            drawY += noteHeight + heightUnit;
        }
    }
    canvas.restore();
}

void NoteView::drawNote(Canvas &canvas,
                        double x,
                        double y,
                        int noteNum,
                        double noteLength,
                        bool centerMiddle,
                        bool flip) {
    tryInitStaticStuff();
    canvas.save();
    canvas.translate((float)x, (float)y);
    if (flip) {
        canvas.rotate(180);
    }

    if (centerMiddle) {
        canvas.translate(0, noteHeight / 2);
    }

    noteNum = noteNum % 7;
    if (NoteStyle == NOTESTYLE_M) {
        canvas.drawPath(paths[noteNum], strokeWidth);
    }
    else if (NoteStyle == NOTESTYLE_CLASSIC) {
        canvas.drawArc(noteRect, 0, 360, true, strokeWidth); // TODO: Add
                                                             // skewing to make
                                                             // it look better
    }

    int partial = (int)(1 / noteLength);
    int renderNum = (int)(std::log(partial) / std::log(2));

    if (partial == 2) {
        canvas.drawLine((float)-widthUnit / 2,
                        -(float)(heightUnit * 1.5),
                        (float)(widthUnit / 2),
                        -(float)(heightUnit * 1.5),
                        strokeWidth);
    }

    if (partial > 1) {
        canvas.drawLine(0, -noteHeight, 0, 0, strokeWidth);

        canvas.save();
        canvas.translate(0, -noteHeight);
        for (int i = 0; i < renderNum - 2; ++i) {
            canvas.drawPath(flagPath, strokeWidth, true);
            canvas.translate(0, heightUnit);
        }
        canvas.restore();
    }
    else {
        canvas.drawLine(0, -heightUnit, 0, 0, strokeWidth);
    }

    canvas.restore();
}

void NoteView::setNoteValue(double noteValue) {
    NoteView::noteValue = noteValue;
}

void NoteView::createNote(int note) {
    if (globalNoteView) {
        globalNoteView->noteList.push_back({note, noteValue});
        globalNoteView->invalidate();
    }
}

void NoteView::save() {
    if (globalNoteView) {
        FileManager::save("apa.bepa.note", globalNoteView->getDataString());
    }
}

void NoteView::load(std::string name) {
    std::string input;
    if (FileManager::load("apa.bepa.note", input)) {
        parseString(input);
    }
}

void NoteView::parseString(std::string load) {
}

std::string NoteView::getDataString() {
    return "a1 b4";
}

void NoteView::checkForPreferenceChange() {
    bool isClassicStyle = classicModePreference;

    if (isClassicStyle) {
        NoteStyle = NOTESTYLE_CLASSIC;
        showClaves = true;
    }
    else {
        NoteStyle = NOTESTYLE_M;
        showClaves = false;
    }

    if (globalNoteView) {
        globalNoteView->invalidate();
    }
}

void setButtonStyle(matgui::View &button) {
    button.style.fill.color(.85, .85, .85);
    button.style.line.color(.6, .6, .6);
    button.hoverStyle.fill.color(.92, .92, .92);
    button.updateStyle();
}

NoteButton::NoteButton() {
    setButtonStyle(*this);
}

EraseButton::EraseButton() {
    setButtonStyle(*this);
}

void NoteButton::draw() {
    Button::draw();

    Canvas canvas;
    setBlack(canvas);
    canvas.translate(x() + width() / 2, y() + height() / 2);
    float scale = (float)height() / NoteView::noteHeight / 2;
    canvas.scale(scale, scale);

    if (noteNum != -1) {
        NoteView::drawNote(canvas, 0, 0, noteNum, noteValue, true, false);
    }
    else {
        NoteView::drawNote(canvas, 0, 0, 1, noteValue, true, false);
    }
}

void EraseButton::draw() {
    Button::draw();

    // ic_erase: a black bin with a lid and a handle
    matgui::Paint paint;
    paint.line.style(matgui::DrawStyle::None);
    paint.fill.color(0, 0, 0);
    double size = std::min(width(), height()) / 2;
    double left = x() + width() / 2 - size / 2;
    double top = y() + height() / 2 - size / 2;
    paint.drawRect(left + size * .3, top, size * .4, size * .12);
    paint.drawRect(left, top + size * .12, size, size * .14);
    paint.drawRect(left + size * .1, top + size * .3, size * .8, size * .7);
}

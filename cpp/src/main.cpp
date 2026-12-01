// MNote: write notes on a staff with buttons. A C++ port (with matgui) of
// the Android app in ../src/com/mls/mnote. The navigation drawer and the
// action bar's menu are a row of buttons at the top, the settings screen
// replaces the page until "Tillbaka" is pressed.

#include "matgui/application.h"
#include "matgui/button.h"
#include "matgui/label.h"
#include "matgui/linearlayout.h"
#include "matgui/window.h"
#include "noteview.h"
#include <cmath>
#include <functional>
#include <memory>

using namespace matgui;

namespace {

// strings.xml
const char *titleSection1 = "Redigera";
const char *titleSection2 = "Öppna";
const char *titleSection3 = "Section 3";
const char *actionSettings = "Settings";
const char *prefClassicMode = "Klassisk notskrift";
const char *prefClassicModeSummary =
    "Visar noter som de ser ut i konventionell notskrift";

// A layout that runs what was asked for since the last frame before it is
// drawn: views are not removed while one of them handles a click.
class TopBar : public LinearLayout {
public:
    std::function<void()> pending;

    void draw() override {
        if (pending) {
            auto action = pending;
            pending = nullptr;
            action();
        }
        LinearLayout::draw();
    }
};

class MainActivity {
public:
    MainActivity()
        // Resizable, but not in a browser: there a resizable window takes the
        // size of the canvas on the page, which may have none
#ifdef __EMSCRIPTEN__
        : window("MNote", 480, 760, false) {
#else
        : window("MNote", 480, 760, true) {
#endif
        topBar = window.createChild<TopBar>();
        topBar->orientation(LAYOUT_HORIZONTAL);
        topBar->weight(1);

        title = topBar->createChild<Label>(titleSection1);
        title->weight(1.4);

        // The navigation drawer
        addButton(titleSection1, [this] { onNavigationDrawerItemSelected(0); });
        addButton(titleSection2, [this] { onNavigationDrawerItemSelected(1); });
        addButton(titleSection3, [this] { onNavigationDrawerItemSelected(2); });

        // The menu (main.xml); "Example action" did nothing and is left out
        addButton(actionSettings, [this] { showSettings(); });
        addButton("spara", [] { NoteView::save(); });

        container = window.createChild<LinearLayout>();
        container->weight(19);

        onNavigationDrawerItemSelected(0);
        window.refresh();
    }

    void run() {
        Application::ContinuousUpdates(true);
        application.mainLoop();
    }

private:
    Application application;
    Window window;
    TopBar *topBar = nullptr;
    Label *title = nullptr;
    LinearLayout *container = nullptr;
    // The page shown under the settings screen
    std::unique_ptr<View> hiddenPage;
    int section = 1;

    void addButton(const char *text, std::function<void()> action) {
        auto button = topBar->createChild<Button>(text);
        button->weight(1);
        button->clicked.connect([this, action](View::PointerArgument) {
            topBar->pending = action;
        });
    }

    void onNavigationDrawerItemSelected(int position) {
        hiddenPage = nullptr;
        container->deleteAll();
        auto page = std::unique_ptr<LinearLayout>(new LinearLayout);
        createView(*page, position + 1);
        page->refresh();
        container->addChild(std::move(page));
        section = position + 1;
        onSectionAttached(section);
    }

    void onSectionAttached(int number) {
        switch (number) {
        case 1:
            title->label(titleSection1);
            break;
        case 2:
            title->label(titleSection2);
            break;
        case 3:
            title->label(titleSection3);
            break;
        }
    }

    // PlaceholderFragment.onCreateView
    void createView(LinearLayout &rootView, int viewIndex) {
        if (viewIndex == 1) {
            // fragment_main.xml
            auto noteView = rootView.createChild<NoteView>();
            noteView->weight(15);

            auto noteButtonLayout = rootView.createChild<LinearLayout>();
            noteButtonLayout->orientation(LAYOUT_HORIZONTAL);
            noteButtonLayout->weight(2);

            for (int i = 0; i < 7; ++i) {
                auto button = noteButtonLayout->createChild<NoteButton>();
                button->weight(1);
                button->noteNum = i;
                const int noteNum = i;

                button->clicked.connect([noteNum](View::PointerArgument) {
                    NoteView::createNote(noteNum);
                });
            }
            noteButtonLayout->createChild<EraseButton>()->weight(1);

            auto valueLayout = rootView.createChild<LinearLayout>();
            valueLayout->orientation(LAYOUT_HORIZONTAL);
            valueLayout->weight(2);

            for (int i = 0; i < 6; ++i) {
                auto button = valueLayout->createChild<NoteButton>();
                button->weight(1);
                const double noteValue = 1. / std::pow(2, i);
                button->noteValue = noteValue;

                button->clicked.connect([noteValue](View::PointerArgument) {
                    NoteView::setNoteValue(noteValue);
                });
            }
            // noteValueButtonTriad, without a listener
            valueLayout->createChild<Button>("3")->weight(1);
        }
        else {
            // fragment_list.xml: a list of NoteViews
            for (int i = 0; i < 10; ++i) {
                rootView.createChild<NoteView>()->weight(1);
            }
        }
    }

    // SettingsActivity with preferences.xml: one check box
    void showSettings() {
        if (hiddenPage) {
            return;
        }
        hiddenPage = container->removeChild(container->getChild(size_t{0}));
        title->label(actionSettings);

        auto page = container->createChild<LinearLayout>();
        auto checkBox = page->createChild<Button>(checkBoxText());
        checkBox->weight(1);
        auto summary = page->createChild<Label>(prefClassicModeSummary);
        summary->weight(1);
        auto back = page->createChild<Button>("Tillbaka");
        back->weight(1);
        page->createChild<View>()->weight(12);
        page->refresh();

        checkBox->clicked.connect([checkBox](View::PointerArgument) {
            NoteView::classicModePreference =
                !NoteView::classicModePreference;
            checkBox->label(checkBoxText());
        });
        back->clicked.connect(
            [this](View::PointerArgument) { topBar->pending = [this] {
                hideSettings();
            }; });
    }

    // Back to the page that was shown. As on Android, the notes drawn there
    // follow the new setting only when a new NoteView is made (when a page
    // is chosen).
    void hideSettings() {
        container->deleteAll();
        container->addChild(std::move(hiddenPage));
        onSectionAttached(section);
    }

    static std::string checkBoxText() {
        return std::string(NoteView::classicModePreference ? "[x] " : "[ ] ") +
               prefClassicMode;
    }
};

} // namespace

int main(int argc, char **argv) {
    static MainActivity activity;
    activity.run();
    return 0;
}

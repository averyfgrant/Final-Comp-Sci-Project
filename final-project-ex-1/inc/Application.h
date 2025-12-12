#ifndef APPLICATION_H
#define APPLICATION_H

#include <bobcat_ui/all.h>
#include <bobcat_ui/list_box.h>
#include <bobcat_ui/menu.h>
#include <bobcat_ui/bobcat_ui.h>
#include <bobcat_ui/button.h>
#include <bobcat_ui/int_input.h>
#include <bobcat_ui/textbox.h>
#include <bobcat_ui/window.h>
#include <RandomSupport.h>
#include <Stats.h>

//After every game round, the statistics (word played, score, win/loss, etc.) should be written to a CSV file.
//When the user launches the Statistics Screen, the game should read from this file and display the saved statistics from previous rounds.

class Application: public bobcat::Application_{
    // DECLARE APP COMPONENTS HERE

    // declaring windows
    bobcat::Window *window;
    bobcat::Window *helpWindow;
    bobcat::Window *wordWindow;
    bobcat::Window *statsWindow;

    // declaring the menu, menu items
    bobcat::Menu *mainMenu;
    bobcat::MenuItem *file;
    bobcat::MenuItem *help;
    bobcat::MenuItem *game;
    bobcat::MenuItem *info;

    // declaring instruction contents
    bobcat::TextBox *scrambleInstructions;

    // declaring game contents
    bobcat::TextBox *scrambledWord;
    bobcat::TextBox *yourGuessBox;
    std::string yourGuess;
    bobcat::Input *userInput;
    bobcat::Button *submitButton;

    // declaring stats contents
    bobcat::TextBox *statsTitle;
    std::string statsString;
    bobcat::ListBox *statsList;
    std::vector<Stat> stats;

    // main window
    bobcat::TextBox *instructions;

    // DECLARE FUNCTIONS HERE (SIGNATURE ONLY)
    void handleMenuClicks(bobcat::Widget *sender);
    void handleSubmitClick(bobcat::Widget *sender);

    // for the words
    std::vector<std::string> words;
    std::string secretWord;
    std::string getRandomWord();
    std::string makeScrambled(const std::string &s);
    std::vector<int> numbers;
    RNG generator;
    std::string makeUpper(const std::string &s);

   // saving past statistics to a csv file
   void updateStats();
   void readStatsFromFile();

public:
    Application();

    friend struct ::AppTest;
};

#endif
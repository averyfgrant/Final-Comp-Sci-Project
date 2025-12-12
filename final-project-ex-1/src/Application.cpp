#include <Application.h>
#include <FL/Fl_Menu_Item.H>
#include <bobcat_ui/list_box.h>
#include <bobcat_ui/menu.h>
#include <bobcat_ui/bobcat_ui.h>
#include <bobcat_ui/button.h>
#include <bobcat_ui/textbox.h>
#include <bobcat_ui/window.h>
#include <linux/stat.h>
#include <fstream>
#include <RandomSupport.h>
#include <vector>

using namespace std;
using namespace bobcat;

Application::Application(){
    // INITIALIZE YOUR APP HERE
    yourGuess = "Your guess:";
    statsString = "Your statistics:";
    secretWord = makeUpper(getRandomWord());

    // initialize the main window
    window = new Window(100, 100, 400, 400, "Word Scramble");

    // initialize the help window
    helpWindow = new Window(0, 25, 400, 375);

    scrambleInstructions = new TextBox(10, 10, 400, 200, "How to play Word Scramble:\n\n1. A random word will be selected by the program.\n\n2. The letters from the word will be scrambled.\n\n3. You simply have to guess what the word is!\n\nYou will only have 3 attempts.\n\n*P.S.: The answer is shown in the task runner.\nDon't look unless you're truly stuck!");

    helpWindow->end();

    // initialize the word game window
    wordWindow = new Window(0, 25, 400, 375);

    scrambledWord = new TextBox(25, 30, 300, 200, makeScrambled(secretWord));
    yourGuessBox = new TextBox(25, 90, 300, 200, yourGuess);
    userInput = new Input(25, 200, 300, 25);
    submitButton = new Button(25, 240, 65, 25, "Submit");

    wordWindow->end();

    // initialize the statistics window
    statsWindow = new Window(0, 25, 400, 375);
    statsTitle = new TextBox(25, 20, 100, 25, statsString);
    statsList = new ListBox(25, 50, 350, 300);

    statsWindow->end();

    // initialize the main menu
    mainMenu = new Menu();

    // initialize all the menu items
    file = new MenuItem("File/Exit");
    help = new MenuItem("Game/Instructions");
    game = new MenuItem("Game/Word Scramble");
    info = new MenuItem("Game/Statistics");

    mainMenu->addItem(file);
    mainMenu->addItem(help);
    mainMenu->addItem(game);
    mainMenu->addItem(info);

    wordWindow->hide();
    statsWindow->hide();
    helpWindow->show();
    window->show();

    // ALL ON_CLICK FUNCTIONS

    ON_CLICK(file, Application::handleMenuClicks);
    ON_CLICK(help, Application::handleMenuClicks);
    ON_CLICK(game, Application::handleMenuClicks);
    ON_CLICK(info, Application::handleMenuClicks);

    ON_CLICK(submitButton, Application::handleSubmitClick);

    readStatsFromFile();
}

// DEFINE OTHER FUNCS HERE
void Application::handleMenuClicks(Widget *sender){
    if (sender == file) {
        exit(0);
    } if (sender == help) {
        wordWindow->hide();
        statsWindow->hide();
        helpWindow->show();
    } if (sender == game) {
        cout << "!!!SPOILERS!!!\nThe unscrambled word is: " << secretWord << endl;
        helpWindow->hide();
        statsWindow->hide();
        wordWindow->show();
    } if (sender == info) {
        helpWindow->hide();
        wordWindow->hide();
        statsWindow->show();
    }
}

int attempts = 0;
void Application::handleSubmitClick(Widget *sender){
    string userGuess = userInput->value();

    if (makeUpper(userGuess) == makeUpper(secretWord)) {
        showMessage("You guessed the word!");
        string word = "Word: " + secretWord;
        string winLose = "Status: Win";

        Stat s = {word, winLose};
        stats.push_back(s);
        updateStats();

        attempts = 0;
        
        secretWord = makeUpper(getRandomWord());
        scrambledWord->label(makeScrambled(secretWord));

        userInput->clear();

        cout << "!!!SPOILERS!!!\nThe unscrambled word is: " << secretWord << endl;
    } else {
        if (attempts == 2) {
            showMessage("You've used up your 3 attempts! You lose!");
            
            string word = "Word: " + secretWord;
            string winLose = "Status: Lose";

            Stat s = {word, winLose};
            stats.push_back(s);
            updateStats();

            attempts = 0;
            
            secretWord = makeUpper(getRandomWord());
            scrambledWord->label(makeScrambled(secretWord));

            userInput->clear();

            cout << "!!!SPOILERS!!!\nThe unscrambled word is: " << secretWord << endl;
        } else {
            showMessage("Wrong!");
            attempts++;
        }
    }
}

std::string Application::getRandomWord(){
    ifstream file("assets/english.txt");

    if (!file.is_open()){
        cout << "Error with opening file..." << endl;
        exit(1);
    }

    string word;
    while (getline(file, word)){
        words.push_back(word);
    }

    file.close();

    // Create a random number generator
    // that will give values from 0 to the number of words
    RNG rng(0, words.size() - 1);

    int index = rng.get();

    string chosenWord = words[index];

    return chosenWord;
}

string Application::makeScrambled(const string &s){
    string result = "";
    numbers.clear();
 
    generator.setLimits(0, s.length()-1);

    while (numbers.size() < s.length()) {
        int randomNum = generator.get();

        bool isInNumbers = false;
        for (size_t i = 0; i < numbers.size(); i++) {
            if (randomNum == numbers[i]) {
                isInNumbers = true;
                break;
            }
        }

        if (!isInNumbers) {
            numbers.push_back(randomNum);
        }
    }

    for (size_t i = 0; i < s.length(); i++) {
        result += s[numbers[i]];
    }

    return result;
}
 

string Application::makeUpper(const string &s){
    string result = "";
    for (size_t i = 0; i < s.length(); i++){
        result += toupper(s[i]);
    }

    return result;
}

void Application::updateStats(){
    ofstream file("data/stats.csv");
    
    statsList->clear();

    for (size_t i = 0; i < stats.size(); i++) {
        string item = stats[i].word + "        -        " + stats[i].winLose;
        statsList->add(item);
        file << stats[i].word << "," << stats[i].winLose << "," << endl;
    }

    file.close();
}

void Application::readStatsFromFile() {
    ifstream file("data/stats.csv");

    if(!file.is_open()) {
        cout << "No data file for stats" << endl;
        return;
    }

    string line;

    while (getline(file, line)) {
        string wordField;
        string winLoseField;

        stringstream ss(line);
        getline(ss, wordField, ',');
        getline(ss, winLoseField, ',');
        
        string word = wordField;
        string winLose = winLoseField;

        Stat i = {word, winLose};
        stats.push_back(i);
    }

    file.close();
    updateStats();
}
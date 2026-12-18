// ============================================================
//  Task 10 - Interface / Display layer (Treasure Hunt Game)
//  Single file: UI class + test main.
//  When merging with the team: copy the UI class into UI.h
//  and delete the main() at the bottom.
// ============================================================

// Works whether or not the project uses a precompiled header
#if __has_include("pch.h")
#include "pch.h"
#endif

#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
using namespace std;

class UI {
public:
    // ---------- Basic building blocks ----------
    static void line(char c = '=', int n = 56) {
        cout << string(n, c) << "\n";
    }

    static void title(const string& text) {
        cout << "\n";
        line('=');
        cout << "  " << text << "\n";
        line('=');
    }

    static void clearScreen() {
        system("cls");
    }

    static void pause() {
        cout << "\n  Press Enter to continue...";
        cin.get();
    }

    // ---------- Input helpers ----------
    static int readInt(int minVal, int maxVal) {
        int x;
        while (true) {
            if (cin >> x && x >= minVal && x <= maxVal) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return x;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            showError("Invalid input. Enter a number from " +
                      to_string(minVal) + " to " + to_string(maxVal) + ".");
            cout << "  Your choice: ";
        }
    }

    static string readLine() {
        string s;
        getline(cin, s);
        return s;
    }

    static string askPlayerName() {
        cout << "\n  Enter your name: ";
        string name = readLine();
        if (name.empty()) name = "Player";
        return name;
    }

    // ---------- Menus ----------
    static void showMainMenu() {
        title("TREASURE HUNT GAME");
        cout << "  1. New Game\n";
        cout << "  2. Continue Game\n";
        cout << "  3. Instructions\n";
        cout << "  4. Exit\n";
        line('-');
        cout << "  Your choice: ";
    }

    static void showInstructions() {
        title("INSTRUCTIONS");
        cout << "  - Solve each challenge to earn points.\n";
        cout << "  - A wrong answer costs you one life.\n";
        cout << "  - Each completed challenge gives you a map piece.\n";
        cout << "  - Collect all map pieces to unlock the final puzzle.\n";
        cout << "  - Lose all your lives and the game is over.\n";
        line('-');
    }

    static void showGoodbye() {
        cout << "\n  Thanks for playing. Goodbye!\n\n";
    }

    // ---------- Challenge display ----------
    static string stars(int difficulty) {
        if (difficulty < 1) difficulty = 1;
        if (difficulty > 3) difficulty = 3;
        return string(difficulty, '*');
    }

    static void showChallengeHeader(int num, int total,
                                    const string& name, int difficulty) {
        cout << "\n";
        line('-');
        cout << "  Challenge " << num << "/" << total
             << "  |  " << name
             << "  |  Difficulty: " << stars(difficulty) << "\n";
        line('-');
    }

    static void showQuestion(const string& q) {
        cout << "\n  Q: " << q << "\n";
    }

    static void showOptions(const string options[], int count) {
        for (int i = 0; i < count; i++)
            cout << "     " << (i + 1) << ") " << options[i] << "\n";
    }

    static void promptAnswer() {
        cout << "  Your answer: ";
    }

    static void showHint(const string& hint) {
        cout << "  Hint: " << hint << "\n";
    }

    static void showMemorySequence(const string& seq) {
        cout << "\n  Memorize this sequence:\n\n";
        cout << "      " << seq << "\n";
    }

    static void hideMemorySequence() {
        cout << string(30, '\n');
        cout << "  (Sequence hidden)\n";
    }

    // ---------- Status ----------
    static string mapBar(int pieces, int total) {
        string bar = "[";
        for (int i = 0; i < total; i++) bar += (i < pieces ? '#' : '.');
        bar += "]";
        return bar;
    }

    static string heartsBar(int lives) {
        string h;
        for (int i = 0; i < lives; i++) h += "<3 ";
        if (h.empty()) h = "-";
        return h;
    }

    static void showStatus(const string& player, int score,
                           int lives, int pieces, int totalPieces) {
        line('-');
        cout << "  Player: " << player << "   Score: " << score << "\n";
        cout << "  Lives : " << heartsBar(lives) << "\n";
        cout << "  Map   : " << mapBar(pieces, totalPieces)
             << " " << pieces << "/" << totalPieces << "\n";
        line('-');
    }

    // ---------- Results ----------
    static void showCorrect(int points) {
        cout << "\n  [OK] Correct! +" << points << " points\n";
    }

    static void showWrong(int livesLeft) {
        cout << "\n  [X] Wrong answer! Lives left: " << livesLeft << "\n";
    }

    static void showCorrectAnswer(const string& ans) {
        cout << "  The correct answer was: " << ans << "\n";
    }

    static void showMapPiece(int n, int total) {
        cout << "  *** Map piece collected (" << n << "/" << total << ") ***\n";
    }

    static void showFinalLocked(int have, int need) {
        showError("The treasure is locked. You have " + to_string(have) +
                  " of " + to_string(need) + " map pieces.");
    }

    static void showFinalUnlocked() {
        title("THE MAP IS COMPLETE!");
        cout << "  Solve the final puzzle to reach the treasure.\n";
        line('-');
    }

    // ---------- Win / Lose ----------
    static void showWin(const string& player, int score) {
        title("CONGRATULATIONS!");
        cout << "  " << player << " found the treasure!\n";
        cout << "  Final score: " << score << "\n";
        line('=');
    }

    static void showLose(const string& player, int score) {
        title("GAME OVER");
        cout << "  " << player << " ran out of lives.\n";
        cout << "  Final score: " << score << "\n";
        line('=');
    }

    static void showFinalSummary(const string& player, int score,
                                 int completed, int totalChallenges,
                                 int pieces, int totalPieces) {
        cout << "\n  ----- Summary -----\n";
        cout << "  Player     : " << player << "\n";
        cout << "  Score      : " << score << "\n";
        cout << "  Challenges : " << completed << "/" << totalChallenges << "\n";
        cout << "  Map pieces : " << pieces << "/" << totalPieces << "\n";
    }

    // ---------- Files ----------
    static void showSaved() { showMessage("Game saved successfully."); }
    static void showLoaded(const string& player) {
        showMessage("Welcome back, " + player + "! Progress loaded.");
    }
    static void showNoSaveFound() {
        showError("No saved game found. Start a new game instead.");
    }

    // ---------- Messages ----------
    static void showMessage(const string& msg) {
        cout << "  >> " << msg << "\n";
    }

    static void showError(const string& msg) {
        cout << "  [!] " << msg << "\n";
    }
};

// ============================================================
//  TEST MAIN  (delete when merging with the team's project)
// ============================================================
int main() {
    string player = "Player";
    int score = 0, lives = 3, pieces = 0;
    const int totalPieces = 4;
    bool running = true;

    while (running) {
        UI::showMainMenu();
        int choice = UI::readInt(1, 4);

        if (choice == 1) {
            player = UI::askPlayerName();
            score = 0; lives = 3; pieces = 0;

            // Challenge 1: text answer
            UI::clearScreen();
            UI::showStatus(player, score, lives, pieces, totalPieces);
            UI::showChallengeHeader(1, 4, "Logic Puzzle", 1);
            UI::showQuestion("What has keys but can't open locks?");
            UI::promptAnswer();
            string ans = UI::readLine();

            if (ans == "piano") {
                score += 10; pieces++;
                UI::showCorrect(10);
                UI::showMapPiece(pieces, totalPieces);
            } else {
                lives--;
                UI::showWrong(lives);
                UI::showCorrectAnswer("piano");
            }

            // Challenge 2: multiple choice
            UI::showChallengeHeader(2, 4, "Math Challenge", 2);
            UI::showQuestion("What is 7 x 8 ?");
            string opts[3] = { "54", "56", "58" };
            UI::showOptions(opts, 3);
            UI::showHint("It is between 50 and 60.");
            UI::promptAnswer();
            int pick = UI::readInt(1, 3);

            if (pick == 2) {
                score += 20; pieces++;
                UI::showCorrect(20);
                UI::showMapPiece(pieces, totalPieces);
            } else {
                lives--;
                UI::showWrong(lives);
                UI::showCorrectAnswer("56");
            }

            // Challenge 3: memory display
            UI::showChallengeHeader(3, 4, "Memory Challenge", 3);
            UI::showMemorySequence("7 3 9 1 4");
            UI::pause();
            UI::hideMemorySequence();
            UI::promptAnswer();
            string memAns = UI::readLine();

            if (memAns == "73914") {
                score += 30; pieces++;
                UI::showCorrect(30);
                UI::showMapPiece(pieces, totalPieces);
            } else {
                lives--;
                UI::showWrong(lives);
                UI::showCorrectAnswer("73914");
            }

            // Challenge 4: pattern
            UI::showChallengeHeader(4, 4, "Pattern Challenge", 2);
            UI::showQuestion("2, 4, 6, ?");
            UI::promptAnswer();
            int patAns = UI::readInt(0, 100);

            if (patAns == 8) {
                score += 20; pieces++;
                UI::showCorrect(20);
                UI::showMapPiece(pieces, totalPieces);
            } else {
                lives--;
                UI::showWrong(lives);
                UI::showCorrectAnswer("8");
            }

            // Result: win only if all map pieces are collected
            UI::showStatus(player, score, lives, pieces, totalPieces);

            if (pieces < totalPieces) {
                UI::showFinalLocked(pieces, totalPieces);
                UI::showLose(player, score);
            } else {
                UI::showFinalUnlocked();
                UI::showWin(player, score);
            }
            UI::showFinalSummary(player, score, pieces, 4, pieces, totalPieces);
            UI::pause();
        }
        else if (choice == 2) {
            UI::showNoSaveFound();
            UI::showSaved();
            UI::showLoaded(player);
        }
        else if (choice == 3) {
            UI::showInstructions();
        }
        else {
            UI::showGoodbye();
            running = false;
        }
    }
    return 0;
}

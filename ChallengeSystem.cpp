// The Island of Ten Trials
// Person 3: Challenge base class

#include <iostream>
#include <string>
using namespace std;

class Challenge {
protected:
    string name;
    int difficulty;     // 1 easy, 2 medium, 3 hard
    bool completed;
    int maxTries;

public:
    Challenge(string n, int d) {
        name = n;
        difficulty = d;
        completed = false;
        maxTries = 3;
    }

    virtual ~Challenge() {}

    // every challenge writes its own version
    virtual void display() = 0;
    virtual bool checkAnswer(string answer) = 0;

    bool play() {
        cout << "Trial: " << name << endl;
        cout << "Level: ";
        if (difficulty == 1)
            cout << "Easy" << endl;
        else if (difficulty == 2)
            cout << "Medium" << endl;
        else
            cout << "Hard" << endl;

        display();

        string answer;
        for (int tries = 1; tries <= maxTries; tries++) {
            cout << "\nYour answer (try " << tries << " of " << maxTries << "): ";
            cin >> answer;

            if (checkAnswer(answer)) {
                completed = true;
                cout << "Correct!" << endl;
                cout << "Congratulations! You got a piece of the map." << endl;
                return true;
            }
            cout << "Wrong answer" << endl;
        }

        cout << "\nNo more tries, you lost this trial" << endl;
        return false;
    }

    string getName() { return name; }
    int getDifficulty() { return difficulty; }
    bool isCompleted() { return completed; }
};


// ------- test: one medium challenge to check inheritance -------

class TreasureCode : public Challenge {
public:
    TreasureCode() : Challenge("The Treasure Chest Code", 2) {}

    void display() {
        cout << "\nThe chest opens with the next number in this line:" << endl;
        cout << "2, 3, 5, 9, 17, ..." << endl;
    }

    bool checkAnswer(string answer) {
        return answer == "33";
    }
};

int main() {
    Challenge* c = new TreasureCode();

    bool passed = c->play();

    if (passed)
        cout << "The chest opens!" << endl;
    else
        cout << "The chest stays locked." << endl;

    delete c;
    return 0;
}

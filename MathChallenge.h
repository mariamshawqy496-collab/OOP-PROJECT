#pragma once
#include <iostream>
#include <sstream>
#include "Challenge.h"
using namespace std;

class MathChallenge : public Challenge {
    static const int COUNT = 2;
    static const int MAX_ATTEMPTS = 3;
    string questions[COUNT] = {
        "What is 12 * 8 - 16 ?",
        "A number doubled plus 6 equals 40. What is it?"
    };
    int answers[COUNT] = { 80, 17 };
    int current = 0;
    int attempts = 0;
    int points = 0;

    // Accepts a whole number only: rejects "abc", "12x", "3.5", ""
    static bool parse(const string& text, int& value) {
        istringstream in(text);
        if (!(in >> value)) return false;
        char extra;
        return !(in >> extra);
    }

    void nextQuestion() {
        attempts = 0;
        if (++current == COUNT) completed = true;
    }

public:
    MathChallenge() : Challenge("Math Challenge", 2) {}

    void display() const override {
        if (current < COUNT)
            cout << "[" << name << "] " << questions[current] << "\n";
    }

    bool checkAnswer(const string& answer) override {
        if (current >= COUNT) return false;
        int value;
        if (!parse(answer, value)) {   // invalid input costs no attempt
            cout << "Please enter a whole number.\n";
            return false;
        }
        ++attempts;
        if (value == answers[current]) {
            points += (MAX_ATTEMPTS - attempts + 1) * 10;  // 30, 20, 10
            nextQuestion();
            return true;
        }
        if (attempts == MAX_ATTEMPTS) nextQuestion();      // no points
        return false;
    }

    int getPoints() const { return points; }

    // Runs both puzzles and returns the earned points
    int play() {
        string line;
        while (!completed) {
            display();
            if (!getline(cin, line)) break;
            cout << (checkAnswer(line) ? "Correct!\n" : "Not solved yet.\n");
        }
        return points;
    }
};
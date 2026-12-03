/*
Game.h - Controls menus, the mystery, scoring, and saved records.
Student Name: Mandeep Sriramaneni
Requirement 5i: an STL vector holds the town's Location objects.
Every class in this project has its own header and is instantiated.
*/

#ifndef GAME_H
#define GAME_H

#include <string>
#include <vector>
#include "Player.h"
#include "Location.h"
using namespace std;

class Game
{
private:
    // The Game owns the player and the five locations used in the current case.
    Player detective;
    vector<Location> town;
    // The Case numbers and suspect numbers start at 1 in the menus.
    int caseNumber;
    int lockerCode;
    int culprit;
    // These totals are kept between runs in the binary records file.
    int casesPlayed;
    int casesSolved;
    int bestScore;
    // The finished ends a case; won determines whether the player earns points.
    bool finished;
    bool won;
    string recordFile;

    int readNumber(int low, int high);
    // The Input and case setup are private because the menus control their use.
    void startCase();
    void buildTown();
    void playCase();
    // The Player's actions either reveal information or change the case's state.
    void explore();
    void showNotebook() const;
    void showSuspects() const;
    void accuse();
    void finishCase();
    // The Store only the record totals, but not an unfinished case or its objects.
    void loadRecords();
    void saveRecords() const;

public:
    Game();
    ~Game();
    int getCaseNumber() const;
    void setCaseNumber(int newCase);
    // Main.cpp calls run(); the display functions explain play and records.
    void run();
    void showRules() const;
    void showRecords() const;
};

#endif






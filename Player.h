/*
Player.h - Stores the detective's name, resources, and notebook.
Student Name: Mandeep Sriramaneni
Requirement 5i: vector<string> stores the clues collected during a case.
Requirement 5f: operator<< displays a Player's current status.
*/

#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Player
{
private:
    string name;
    // Turns limit the case length; energy limits searches between rests.
    int turns;
    int energy;
    // Keep clues in the order they were discovered for the notebook display.
    vector<string> clues;

public:
    Player(string newName = "Detective");
    ~Player();
    // The Read-only access keeps other classes from changing resources directly.
    string getName() const;
    int getTurns() const;
    int getEnergy() const;
    const vector<string>& getClues() const;
    void setName(string newName);
    // These functions reset or change the player's state during a case.
    void reset();
    void useTurn();
    void useEnergy();
    void rest();
    void addClue(string clue);
    // A friend can read private fields to print a complete status line if needed.
    friend ostream& operator<<(ostream& output, const Player& player);
};

#endif

/*
Main.cpp
Name: Mandeep Sriramaneni
Game: Midnight at Lantern Hollow

Problem Statement:
Create an original command-line mystery game. The player searches a town,
solves a locker puzzle, and identifies a lighthouse saboteur before the
last ferry leaves. Save completed-case statistics in a local binary file.

Algorithm:
1. Create a Game object and load any existing player records.
2. Display a menu for starting a case, reading rules, or viewing records.
3. Start a selected or randomly chosen case with ten turns and four energy.
4. Let the player search locations, read clues, rest, and compare suspects.
5. Check the locker code and require evidence before accepting an accusation.
6. End the case after a final accusation, running out of turns, or giving up.
7. Calculate the score and update the binary records file.
8. Return to the main menu until the player chooses to quit.

Selected requirements:
5c Binary file I/O: Game::loadRecords() and Game::saveRecords().
5e Exceptions: Game::readNumber(), Player actions, and the game loops.
5f Overloaded operator: operator<< for Player in Player.cpp.
5i STL data structure: vectors of locations and notebook clues.
*/

#include <iostream>
#include <exception>
#include "Game.h"
using namespace std;

int main()
{
    try
    {   // The Game object loads saved records and manages the menu until quit.
        Game game;
        game.run();
    }
    catch (const exception& error)
    {
        // This is an input stream that closes ends the program without looping.
        cout << "\nGame closed: " << error.what() << endl;
    }

    return 0;
}







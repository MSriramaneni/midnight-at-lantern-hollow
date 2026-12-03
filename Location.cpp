/*
Location.cpp - Initializes locations and provides access to their details.
Student Name: Mandeep Sriramaneni
Algorithm: store a place's story and clue, then track whether it was searched.
*/

#include "Location.h"

// The game will copy this case's story details into a new, unexplored location.
Location::Location(string newName, string newDescription, string newClue)
{
    name = newName;
    description = newDescription;
    clue = newClue;
    searched = false;
}

Location::~Location()
{
    // No manual allocation is needed for the string members.
}

string Location::getName() const { return name; }
string Location::getDescription() const { return description; }
string Location::getClue() const { return clue; }
bool Location::isSearched() const { return searched; }

// This line will remember that the clue was found so that later visits can be free.
void Location::setSearched(bool newValue)
{
    searched = newValue;
}





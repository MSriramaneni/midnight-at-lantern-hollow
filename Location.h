/*
Location.h - Defines one searchable place in Lantern Hollow.
Student Name: Mandeep Sriramaneni
Each location has a name, a description, a clue, and a searched flag.
*/

#ifndef LOCATION_H
#define LOCATION_H

#include <string>
using namespace std;

class Location
{
private:
    string name;
    string description;
    string clue;
    // This flag stops repeated visits from awarding the same clue again.
    bool searched;

public:
    Location(string newName, string newDescription, string newClue);
    ~Location();
    // The Game reads the location details when showing the menu and discoveries.
    string getName() const;
    string getDescription() const;
    string getClue() const;
    bool isSearched() const;
    // The Game marks a location searched only after its clue has been collected.
    void setSearched(bool newValue);
};

#endif




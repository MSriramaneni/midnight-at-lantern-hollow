/*
Player.cpp - Player member functions and the status output operator.
Student Name: Mandeep Sriramaneni
Algorithm: validate a player's name, track available turns and energy,
collect clue strings, and format the detective's status for the console.
*/

#include <stdexcept>
#include "Player.h"
using namespace std;

Player::Player(string newName)
{
    setName(newName);
    reset();
}

Player::~Player()
{
    // The string and vector members release their own memory here.
}

string Player::getName() const { return name; }
int Player::getTurns() const { return turns; }
int Player::getEnergy() const { return energy; }
const vector<string>& Player::getClues() const { return clues; }

void Player::setName(string newName)
{
    // Requirement 5e: rejects names that would not fit the status display.
    if (newName.empty() || newName.length() > 24)
    {
        throw invalid_argument("Use a detective name with 1 to 24 characters.");
    }
    name = newName;
}

void Player::reset()
{
    turns = 10;
    energy = 4;
    clues.clear();
}

void Player::useTurn()
{
    if (turns == 0)
    {
        throw logic_error("There are no turns left before the ferry departs.");
    }
    turns--;
}
// Searching in this game needs energy. The game catches this error and lets the player rest.
void Player::useEnergy()
{
    if (energy == 0)
    {
        throw logic_error("You are exhausted. Rest before searching again.");
    }
    energy--;
}
// Rest trades one turn for energy. A full-energy player pays no turn cost.
void Player::rest()
{
    if (energy == 4)
    {
        throw logic_error("Your energy is already full. No turn was used.");
    }
    useTurn();
    energy += 3;
    // A rest can restore three energy, but the player can never hold over four.
    if (energy > 4)
    {
        energy = 4;
    }
}

void Player::addClue(string clue)
{
    clues.push_back(clue);
}

// Requirement 5f: the game uses cout << detective to display this object.
ostream& operator<<(ostream& output, const Player& player)
{
    output << player.name << " | Turns: " << player.turns
           << "/10 | Energy: " << player.energy << "/4 | Clues: "
           << player.clues.size() << "/5";
    return output;
}






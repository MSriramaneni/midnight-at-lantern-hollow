/*
Game.cpp - Midnight at Lantern Hollow game logic.
Student Name: Mandeep Sriramaneni


Algorithm:
1. Read whole-number menu choices and recover from invalid input.
2. Build five locations using the selected case's clues and locker code.
3. Charge turns and energy only for valid searches or code attempts.
4. Let the player inspect collected clues and suspect profiles for free.
5. Require witness, workshop, and locker evidence before a final accusation.
6. Calculate a winning score and save local completed-case statistics.

Requirement 5c: binary record functions at the end of this file.
Requirement 5e: input, gameplay, and file errors use exceptions.
Requirement 5f: playCase() displays the Player with operator<<.
Requirement 5i: buildTown() and showNotebook() use STL vectors.
*/

#include <fstream>
#include <sstream>
#include <random>
#include <stdexcept>
#include "Game.h"
using namespace std;

// Starts with empty records, then try to load totals from an earlier run.
// buildTown() sets the actual culprit and clues before any case is played.
Game::Game()
{
    caseNumber = 1;
    lockerCode = 426;
    culprit = 1;
    casesPlayed = 0;
    casesSolved = 0;
    bestScore = 0;
    finished = false;
    won = false;
    recordFile = "LanternRecords.dat";
    loadRecords();
}

Game::~Game()
{
    // Player, Location, and vector members clean up automatically.
}

int Game::getCaseNumber() const { return caseNumber; }

// Keeps the case number within the range used by the clue arrays.
void Game::setCaseNumber(int newCase)
{
    if (newCase < 1 || newCase > 3)
    {
        throw invalid_argument("Choose case 1, 2, or 3.");
    }
    caseNumber = newCase;
}

// Read one complete line and return an integer in the requested range.
// Bad entries are handled by the calling menu; closed input ends the program.
int Game::readNumber(int low, int high)
{
    string line;
    int choice;
    char extra;
    if (!getline(cin, line))
    {
        throw runtime_error("The input stream was closed.");
    }
    istringstream input(line);

    // Rejects letters, decimals, extra tokens, and out-of-range integers.
    // Reading an extra character catches entries such as "2abc" or "2 3".
    if (!(input >> choice) || (input >> extra) || choice < low || choice > high)
    {
        throw invalid_argument("Enter a whole number from " + to_string(low)
                               + " through " + to_string(high) + ".");
    }
    return choice;
}

// Keeps showing the main menu so several cases can be played in one run.
void Game::run()
{
    cout << "\nMIDNIGHT AT LANTERN HOLLOW\n";
    cout << "A foggy-town mystery in three case files.\n";
    bool running = true;
    while (running)
    {
        cout << "\n1. Start a case\n2. How to play\n3. Saved records\n4. Quit\nChoice: ";
        try
        {
            int choice = readNumber(1, 4);
            if (choice == 1) { startCase(); }
            else if (choice == 2) { showRules(); }
            else if (choice == 3) { showRecords(); }
            else { running = false; }
        }
        catch (const invalid_argument& error)
        {
            // A bad menu choice or name returns here without closing the game.
            cout << "Input error: " << error.what() << endl;
        }
    }
    cout << "The diner leaves a light on for you. Goodbye!\n";
}

// Reading the rules only prints information; it does not use game resources.
void Game::showRules() const
{
    cout << "\nTHE CASE\nSomeone sabotaged the lighthouse. Catch them before the last ferry leaves.\n";
    cout << "You have 10 turns and at most 4 energy.\n";
    cout << "Search the diner, clock tower, and arcade for three locker-dial hints.\n";
    cout << "The diner also has a witness. The workshop holds physical evidence.\n";
    cout << "Open the ferry locker, compare the suspects, and make your accusation.\n";
    cout << "\nCOSTS\nA new search or locker-code attempt costs 1 turn and 1 energy.\n";
    cout << "Resting costs 1 turn and restores 3 energy, up to a maximum of 4.\n";
    cout << "The final accusation costs 1 turn. A wrong accusation ends the case.\n";
    cout << "Notes, suspects, help, canceled actions, and revisits are free.\n";
    cout << "You may finish a correct accusation on your final turn.\n";
    cout << "A wrong code costs resources; an invalid menu entry does not.\n";
    cout << "\nSCORE\nSolved case: 100 + 10 per turn left + 5 per energy + 5 per clue.\n";
    cout << "Unsolved or abandoned cases score 0. Completed cases update saved records.\n";
}

// Choose a case, prepare a fresh player and town, then begin the action loop.
void Game::startCase()
{
    cout << "\nCase file (1-3), or 0 for a random case: ";
    int selectedCase = readNumber(0, 3);
    if (selectedCase == 0)
    {
        // A uniform distribution gives each of the three cases an equal chance.
        random_device seed;
        default_random_engine engine(seed());
        uniform_int_distribution<int> choice(1, 3);
        selectedCase = choice(engine);
    }
    cout << "Detective name (blank for Detective): ";
    string name;
    if (!getline(cin, name))
    {
        throw runtime_error("The input stream was closed.");
    }
    if (name.empty()) { name = "Detective"; }
    detective.setName(name);
    // Clear old clues and restore resources, while keeping the saved totals.
    detective.reset();
    setCaseNumber(selectedCase);
    buildTown();
    finished = false;
    won = false;

    cout << "\nCASE FILE " << getCaseNumber() << " - THE DARK LIGHTHOUSE\n";
    cout << "The beacon goes dark. A ferry horn sounds somewhere beyond the fog.\n";
    cout << "Someone left evidence in a locker, but its three dials are scrambled.\n";
    cout << "Search the town, protect your energy, and decide whom to accuse.\n";
    playCase();
}

// Builds a matching set of dial hints, physical evidence, and a motive.
void Game::buildTown()
{
    // Removes the previous case's locations and their searched flags.
    town.clear();
    // Subtract 1 because menus count from 1, while array positions start at 0.
    // Cases 1, 2, and 3 use culprits 2, 3, and 1, respectively.
    int culprits[] = {2, 3, 1};
    culprit = culprits[caseNumber - 1];
    int codes[] = {426, 731, 584};
    lockerCode = codes[caseNumber - 1];

    // The coat and key must agree with the culprit's fixed suspect profile.
    string coat = "blue";
    string key = "brass";
    if (culprit == 3) { coat = "green"; }
    if (culprit == 2) { key = "silver"; }

    // Each set of three hints produces that case's three-digit locker code.
    string firstHints[] = {"First dial: two plus two.",
                           "First dial: the number of days in a week.",
                           "First dial: half of ten."};
    string middleHints[] = {"Middle dial: half the number of sides on a square.",
                            "Middle dial: the number of sides on a triangle.",
                            "Middle dial: twice the number of wheels on a car."};
    string lastHints[] = {"Last dial: two rows of three glowing buttons.",
                          "Last dial: the only positive digit unchanged when squared.",
                          "Last dial: the number of suits in a standard card deck."};
    // Motive notes follow suspect order (Nora, Eli, June), not case order.
    string notes[] = {
        "Locker note: 'During the blackout, replace the ferry cargo log.'",
        "Locker note: an emergency clockmaker's repair invoice dated BEFORE the blackout.",
        "Locker note: 'Cancel the ferry and send the stranded tourists to my arcade.'"
    };

    // Requirement 5i: store real Location objects in an STL vector.
    // Keep this order: diner, tower, arcade, workshop, locker. Later checks
    // use these positions to decide which evidence has already been found.
    town.push_back(Location("Moonlight Diner",
        "Rain taps the windows while the waitress folds a mysterious napkin.",
        "Diner witness: the person leaving the lighthouse wore a " + coat
        + " coat.\n" + firstHints[caseNumber - 1]));
    town.push_back(Location("Clock Tower",
        "The town clock is stopped. A note is tucked behind its hands.",
        middleHints[caseNumber - 1]));
    town.push_back(Location("Old Arcade",
        "A single puzzle cabinet glows in the dark arcade.",
        lastHints[caseNumber - 1]));
    town.push_back(Location("Lighthouse Workshop",
        "The beacon's power switch was forced open. Something caught in the lock.",
        "Workshop evidence: a fragment from a " + key + " key was left behind."));
    town.push_back(Location("Ferry Locker",
        "A three-digit lock protects an envelope beneath the ferry schedule.",
        notes[culprit - 1]));
}

// Process actions until an accusation, abandonment, or the turn deadline.
void Game::playCase()
{
    while (!finished && detective.getTurns() > 0)
    {
        // Requirement 5f: call our overloaded output operator.
        cout << "\n" << detective << endl;
        cout << "1. Explore town   2. Notebook   3. Suspects\n";
        cout << "4. Rest           5. Accuse     6. Help\n";
        cout << "7. Abandon case (counts as unsolved)\nAction: ";
        try
        {
            // The action functions apply their own costs after checking input.
            // Notebook, suspect, and help displays do not change resources.
            int action = readNumber(1, 7);
            if (action == 1) { explore(); }
            else if (action == 2) { showNotebook(); }
            else if (action == 3) { showSuspects(); }
            else if (action == 4)
            {
                detective.rest();
                cout << "Hot chocolate at the diner restores your energy.\n";
            }
            else if (action == 5) { accuse(); }
            else if (action == 6) { showRules(); }
            else
            {
                cout << "You leave the unfinished case with the harbor patrol.\n";
                finished = true;
            }
        }
        catch (const logic_error& error)
        {
            // Requirement 5e: invalid choices/actions return to the menu.
            // invalid_argument also derives from logic_error, so it is caught.
            cout << "Action not completed: " << error.what() << endl;
        }
    }
    if (!finished)
    {
        // Reaching zero turns without a final accusation means time ran out.
        cout << "\nThe final ferry departs. You ran out of turns.\n";
    }
    // Record the result once, after the action loop has ended.
    finishCase();
}

// Search a chosen location, collect its clue, and charge the appropriate cost.
void Game::explore()
{
    cout << "\nTOWN LOCATIONS (0 to return)\n";
    for (size_t i = 0; i < town.size(); i++)
    {
        cout << i + 1 << ". " << town[i].getName();
        if (town[i].isSearched()) { cout << " [searched]"; }
        cout << endl;
    }
    cout << "Location: ";
    int selection = readNumber(0, 5);
    if (selection == 0) { return; }
    // A reference lets setSearched() update the location stored in the vector.
    Location& place = town[selection - 1];
    cout << place.getDescription() << endl;

    if (place.isSearched())
    {
        // Repeated visits show the clue without spending resources or adding it.
        cout << "You already collected this clue; revisiting is free.\n";
        cout << place.getClue() << endl;
        return;
    }
    if (detective.getEnergy() == 0)
    {
        // Stop before charging a turn when the player cannot perform a search.
        throw logic_error("You are exhausted. Rest before searching again.");
    }
    if (selection == 5)
    {
        // Requires all three dial hints before allowing a locker-code attempt.
        if (!town[0].isSearched() || !town[1].isSearched() || !town[2].isSearched())
        {
            throw logic_error("Collect the diner, clock tower, and arcade dial hints first.");
        }
        cout << "Enter the three-digit code (0 to cancel): ";
        int code = readNumber(0, 999);
        if (code == 0) { return; }
        if (code < 100)
        {
            throw invalid_argument("The locker needs a three-digit code. No turn was used.");
        }
        // A valid three-digit guess costs resources even if the code is wrong.
        // Canceled or malformed entries return/throw before reaching this point.
        detective.useTurn();
        detective.useEnergy();
        if (code != lockerCode)
        {
            cout << "Wrong code. The lock stays shut. You used 1 turn and 1 energy.\n";
            return;
        }
        cout << "The locker clicks open!\n";
    }
    else
    {
        // A first search at an ordinary location costs one turn and one energy.
        detective.useTurn();
        detective.useEnergy();
    }

    // Only a successful search reaches here, including a correct locker code.
    // Mark the place first so the same clue cannot be collected twice.
    place.setSearched(true);
    detective.addClue(place.getName() + ": " + place.getClue());
    cout << "CLUE FOUND: " << place.getClue() << endl;
}

// Display only collected clues so unexplored locations do not reveal answers.
void Game::showNotebook() const
{
    cout << "\nDETECTIVE NOTEBOOK\n";
    // Read the existing notebook through a const reference instead of a copy.
    const vector<string>& clues = detective.getClues();
    if (clues.empty()) { cout << "No clues yet. Try searching the diner.\n"; }
    for (size_t i = 0; i < clues.size(); i++)
    {
        cout << i + 1 << ". " << clues[i] << endl;
    }
    cout << "Compare the coat, key material, and locker evidence with the suspects.\n";
}

// Profiles stay the same across cases; the evidence tells which suspect fits.
void Game::showSuspects() const
{
    cout << "\nSUSPECT BOARD\n";
    cout << "1. Nora Reed - ferry clerk; BLUE coat; BRASS key.\n";
    cout << "2. Eli Moss - clockmaker; BLUE coat; SILVER key.\n";
    cout << "3. June Pike - arcade owner; GREEN coat; BRASS key.\n";
    cout << "Nora handles cargo logs. Eli sells repairs. June needs arcade customers.\n";
}

// Require the main evidence before accepting one final, decisive accusation.
void Game::accuse()
{
    // Positions 0, 3, and 4 contain the witness, key evidence, and motive note.
    if (!town[0].isSearched() || !town[3].isSearched() || !town[4].isSearched())
    {
        throw logic_error("Find the diner witness, workshop evidence, and locker note first.");
    }
    showSuspects();
    cout << "This accusation is final and costs 1 turn. Choose 1-3, or 0 to cancel: ";
    int suspect = readNumber(0, 3);
    if (suspect == 0) { return; }
    // Decide the result after spending the turn, so the last turn can still win.
    detective.useTurn();
    won = (suspect == culprit);
    finished = true;
    if (won) { cout << "\nCASE SOLVED! The harbor patrol stops the saboteur at the gangway.\n"; }
    else { cout << "\nWrong accusation. The real saboteur slips aboard the ferry.\n"; }
}

// Explain the solution, calculate points, and update the completed-case totals.
void Game::finishCase()
{
    string names[] = {"Nora Reed", "Eli Moss", "June Pike"};
    cout << "The saboteur was " << names[culprit - 1] << ".\n";
    cout << "The coat and key identify the suspect; the locker note supplies the motive.\n";
    int score = 0;
    if (won)
    {
        // Only a solved case earns points. More remaining resources earn more.
        // Convert the vector's size to int to match the score's data type.
        score = 100 + detective.getTurns() * 10 + detective.getEnergy() * 5
                + static_cast<int>(detective.getClues().size()) * 5;
        casesSolved++;
    }
    // Losses and abandoned cases also count as completed, but their score is 0.
    casesPlayed++;
    if (score > bestScore) { bestScore = score; }
    cout << detective << "\nFinal score: " << score << endl;
    try
    {
        saveRecords();
        cout << "Records saved to " << recordFile << ".\n";
    }
    catch (const runtime_error& error)
    {
        // A disk error should not prevent another case from being played.
        cout << "Record warning: " << error.what() << "\nYou can still keep playing.\n";
    }
    showRecords();
}

// Print the totals currently held in memory, including this session's results.
void Game::showRecords() const
{
    cout << "\nSAVED RECORDS\nCompleted cases: " << casesPlayed
         << "\nSolved cases: " << casesSolved
         << "\nBest score: " << bestScore << endl;
}

// Load one records snapshot. Missing or invalid data leaves the initial zeros.
void Game::loadRecords()
{
    // Requirement 5c: read binary fields, never the bytes of a string/vector.
    ifstream input(recordFile.c_str(), ios::binary);
    if (!input)
    {
        return; // A first-time player does not have a records file yet.
    }
    char marker[4];
    int played = 0, solved = 0, best = 0;
    // Read into temporary variables so incomplete data never changes the totals.
    // Binary read/write use char pointers to access each integer's stored bytes.
    input.read(marker, 4);
    input.read(reinterpret_cast<char*>(&played), sizeof(played));
    input.read(reinterpret_cast<char*>(&solved), sizeof(solved));
    input.read(reinterpret_cast<char*>(&best), sizeof(best));
    // Check the file marker, read success, and basic ranges for corrupt data.
    // A player cannot have solved more cases than the number completed.
    bool valid = input && string(marker, 4) == "LH01"
                 && played >= 0 && played < 1000000 && solved >= 0
                 && solved <= played && best >= 0 && best <= 245;
    if (!valid || input.peek() != char_traits<char>::eof())
    {
        // Extra trailing bytes also mean the file does not match this format.
        cout << "Record warning: invalid records file; starting fresh.\n";
        return;
    }
    // Copy the temporary values only after the whole record passes validation.
    casesPlayed = played;
    casesSolved = solved;
    bestScore = best;
}

// Save the latest totals; trunc replaces the old snapshot instead of appending.
// The native int format is intended for use with the same platform/compiler.
void Game::saveRecords() const
{
    // Requirement 5c: write a format marker followed by three integer fields.
    ofstream output(recordFile.c_str(), ios::binary | ios::trunc);
    if (!output)
    {
        // finishCase() handles this exception and shows a friendly warning.
        throw runtime_error("Could not open the records file for writing.");
    }
    output.write("LH01", 4);
    output.write(reinterpret_cast<const char*>(&casesPlayed), sizeof(casesPlayed));
    output.write(reinterpret_cast<const char*>(&casesSolved), sizeof(casesSolved));
    output.write(reinterpret_cast<const char*>(&bestScore), sizeof(bestScore));
    // Closing flushes buffered data; but checks again in case the write failed.
    output.close();
    if (!output)
    {
        throw runtime_error("Could not finish writing the records file.");
    }
}

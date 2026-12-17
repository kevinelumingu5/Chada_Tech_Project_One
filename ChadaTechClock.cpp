/*
 * Kevine Lumingu
 * Chada Tech Clock Project One
 * Purpose: Display 12-hour and 24-hour clocks side by side and allow the
 * user to add an hour, minute, or second to both clocks.
 */
#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <sstream>
#include <cctype>

using namespace std;

const int LOWEST_VALID_SELECTION{ 1 };   // Lowest menu option accepted
const int HIGHEST_VALID_SELECTION{ 4 };  // Highest menu option accepted
const int EXIT_SELECTION{ 4 };           // Menu option that exits the program
const int CLOCK_WIDTH{ 26 };             // Width of each clock display box

// Stores one time value in 24-hour format; AM/PM is used for the 12-hour clock.
struct TimeClock
{
    int hour{ 0 };       // Hour of the day in 24-hour format (0-23)
    int minutes{ 0 };    // Minute value (0-59)
    int seconds{ 0 };    // Second value (0-59)
    string ampm{ "AM" }; // Period shown by the 12-hour clock
};

void displayMenu();
int getMenuSelection(const string& prompt);
void processSelection(int selection, TimeClock& oneClock);
TimeClock getInitialTime();
int getInteger(string prompt, int lowest, int highest);
void incHour(TimeClock& oneClock);
void incMinutes(TimeClock& oneClock);
void incSeconds(TimeClock& oneClock);
void clearScreen();
void displayClock(const TimeClock& theClock);
string centerText(string text, int length, char fill = ' ');

int main()
{
    TimeClock theTime; // Holds the time shared by both clock displays
    int selection{ 0 }; // Stores the user's menu selection

    // Collect the starting time before entering the menu loop.
    theTime = getInitialTime();

    // Repeat the menu and clock display until the user chooses Exit.
    do
    {
        displayClock(theTime); // Show both clock formats at the same time
        selection = getMenuSelection("Please make your selection: ");

        if (selection != EXIT_SELECTION)
        {
            processSelection(selection, theTime); // Update the shared time
            clearScreen(); // Refresh the display before the next loop
        }
    } while (selection != EXIT_SELECTION);

    cout << "Thank you for using the Chada Tech Clock.\n";
    return 0;
}

// Displays all four menu actions in a bordered menu.
void displayMenu()
{
    const int menuWidth{ 30 }; // Total width of each menu border line
    const int itemWidth{ menuWidth - 4 }; // Space available for each menu label
    string stars(menuWidth, '*'); // Creates the top and bottom menu borders

    cout << stars << '\n';
    cout << "* " << left << setw(itemWidth) << "1 - Add one hour" << " *\n";
    cout << "* " << left << setw(itemWidth) << "2 - Add one minute" << " *\n";
    cout << "* " << left << setw(itemWidth) << "3 - Add one second" << " *\n";
    cout << "* " << left << setw(itemWidth) << "4 - Exit program" << " *\n";
    cout << stars << '\n';
}

// Displays the menu and returns a validated selection from 1 through 4.
int getMenuSelection(const string& prompt)
{
    displayMenu();
    return getInteger(prompt, LOWEST_VALID_SELECTION, HIGHEST_VALID_SELECTION);
}

// Calls the correct increment function based on the user's menu choice.
void processSelection(int selection, TimeClock& oneClock)
{
    switch (selection)
    {
    case 1:
        incHour(oneClock); // Add one hour to both displayed clock formats
        break;
    case 2:
        incMinutes(oneClock); // Add one minute, carrying into the hour if needed
        break;
    case 3:
        incSeconds(oneClock); // Add one second, carrying as needed
        break;
    case 4:
        break; // Exit is handled by the loop in main
    default:
        cout << "Invalid menu selection.\n";
        break;
    }
}

// Prompts separately for each time component and returns the initial time.
TimeClock getInitialTime()
{
    TimeClock theTime; // Stores the initial hour, minute, second, and AM/PM

    theTime.hour = getInteger("Enter the hour (0-23): ", 0, 23);
    theTime.minutes = getInteger("Enter the minutes (0-59): ", 0, 59);
    theTime.seconds = getInteger("Enter the seconds (0-59): ", 0, 59);

    // Set AM/PM from the 24-hour value; noon and later are PM.
    if (theTime.hour >= 12)
    {
        theTime.ampm = "PM";
    }
    else
    {
        theTime.ampm = "AM";
    }

    return theTime;
}

// Reads an integer, rejects non-integers and trailing characters, and checks its range.
int getInteger(string prompt, int lowest, int highest)
{
    int number{ 0 }; // Stores the user's numeric input
    bool validNumber{ false }; // Tracks whether the input is valid

    do
    {
        cout << prompt;

        if (!(cin >> number))
        {
            cout << "Invalid input. Please enter a whole number.\n";
            cin.clear(); // Reset the input stream after a failed extraction
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard invalid input
            continue;
        }

        // Reject extra non-whitespace characters such as 12abc.
        char extraCharacter{ '\0' }; // Holds any unexpected character after the integer
        if (cin.get(extraCharacter) && extraCharacter != '\n')
        {
            if (!isspace(static_cast<unsigned char>(extraCharacter)))
            {
                cout << "Invalid input. Enter numbers only.\n";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        validNumber = (number >= lowest && number <= highest);
        if (!validNumber)
        {
            cout << "Please enter a value between " << lowest << " and " << highest << ".\n";
        }
    } while (!validNumber);

    return number;
}

// Adds one hour and wraps 23:xx:xx to 00:xx:xx on the next day.
void incHour(TimeClock& oneClock)
{
    oneClock.hour = (oneClock.hour + 1) % 24;

    // Keep the AM/PM label synchronized with the 24-hour value.
    oneClock.ampm = (oneClock.hour >= 12) ? "PM" : "AM";
}

// Adds one minute and carries into the hour when minutes reach 60.
void incMinutes(TimeClock& oneClock)
{
    oneClock.minutes++;
    if (oneClock.minutes == 60)
    {
        oneClock.minutes = 0; // Reset minutes after reaching 60
        incHour(oneClock); // Carry the extra minute into the hour
    }
}

// Adds one second and carries into minutes, then hours, when needed.
void incSeconds(TimeClock& oneClock)
{
    oneClock.seconds++;
    if (oneClock.seconds == 60)
    {
        oneClock.seconds = 0; // Reset seconds after reaching 60
        incMinutes(oneClock); // Carry the extra second into minutes
    }
}

// Clears the console using a common ANSI escape sequence.
void clearScreen()
{
    cout << "\033[2J\033[1;1H";
}

// Displays the 12-hour and 24-hour clocks next to each other.
void displayClock(const TimeClock& theClock)
{
    int hour12{ theClock.hour % 12 }; // Converts 24-hour value to 12-hour value
    if (hour12 == 0)
    {
        hour12 = 12; // Midnight and noon display as 12, not 0
    }

    cout << '\n';
    cout << string(CLOCK_WIDTH * 2 + 5, '*') << '\n';
    cout << '*' << centerText("12-Hour Clock", CLOCK_WIDTH) << "   *"
         << centerText("24-Hour Clock", CLOCK_WIDTH) << "*\n";
    cout << '*' << centerText("", CLOCK_WIDTH) << "   *"
         << centerText("", CLOCK_WIDTH) << "*\n";

    // Format each clock with two digits for hours, minutes, and seconds.
    ostringstream leftClock;
    leftClock << setfill('0') << setw(2) << hour12 << ':'
              << setw(2) << theClock.minutes << ':'
              << setw(2) << theClock.seconds << ' ' << theClock.ampm;

    ostringstream rightClock;
    rightClock << setfill('0') << setw(2) << theClock.hour << ':'
               << setw(2) << theClock.minutes << ':'
               << setw(2) << theClock.seconds;

    cout << '*' << centerText(leftClock.str(), CLOCK_WIDTH) << "   *"
         << centerText(rightClock.str(), CLOCK_WIDTH) << "*\n";
    cout << string(CLOCK_WIDTH * 2 + 5, '*') << "\n\n";
}

// Centers text within a fixed width, padding both sides with the chosen character.
string centerText(string text, int length, char fill)
{
    int textLength = static_cast<int>(text.length()); // Number of characters in the text
    if (textLength >= length)
    {
        return text; // Do not truncate text that already fills the available width
    }

    int paddingNeeded = length - textLength; // Total number of padding characters
    int leftPadding = paddingNeeded / 2; // Padding placed before the text
    int rightPadding = paddingNeeded - leftPadding; // Padding placed after the text
    return string(leftPadding, fill) + text + string(rightPadding, fill);
}

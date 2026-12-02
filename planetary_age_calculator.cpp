// Planetary age calculator using enumerated types, functions, and input validation.
// Academic project: CSIS 111, Lab 5

//Include statements
#include <iostream>
#include <string>
#include <iomanip>
#include <algorithm>

using namespace std;

//Global declarations: Constants and type definitions only -- no variables 
enum planetType { MERCURY, VENUS, EARTH, MOON, MARS, JUPITER, SATURN, URANUS, NEPTUNE, INVALID };

// Function prototypes
void GetUserInput(double& earthAge, string& planetName);
planetType ConvertInputToPlanetType(const string& planetName);
void OutputWeight(planetType planet, double earthAge);

int main()
{
    // In cout statement below SUBSTITUTE your name and lab number
    cout << "Evan Mundo -- Lab 5" << endl << endl;

    //Variable declarations
    double earthAge = 0.0;
    string planetName = "";
    planetType selectedPlanet;

    // Program logic
    GetUserInput(earthAge, planetName);
    selectedPlanet = ConvertInputToPlanetType(planetName);

    // Handle invalid planet names.
    if (selectedPlanet == INVALID) {
        cout << "\n[ERROR] '" << planetName << "' is not a valid planet name.\n";
        cout << "Please run the program again and enter a valid planet (e.g., Venus).\n";
    }
    else {
        OutputWeight(selectedPlanet, earthAge);
    }

    //Closing program statements
    cout << endl;
    system("pause");
    return 0;
}

//Function definitions 

/**
 * Asks the user to enter their age and the name of a planet[cite: 5, 16].
 * Passes values back using reference parameters.
 */
void GetUserInput(double& earthAge, string& planetName) {
    cout << "Please enter your current age on Earth: ";
        while (!(cin >> earthAge) || earthAge < 0) {
            cout << "Invalid age. Please enter a positive number: ";
            cin.clear();
            cin.ignore(123, '\n');
        }

    cout << "\nEnter the name of a planet\n";
        cout << "(Mercury, Venus, Earth, Moon, Mars, Jupiter, Saturn, Uranus, Neptune): ";
        cin >> planetName;
}

/**
 * Converts the user's string input into a corresponding planetType enum.
 * Uses lowercase transformation to make the entry case-insensitive.
 */
planetType ConvertInputToPlanetType(const string& planetName) {
    string lowerName = planetName;
    transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);

    if (lowerName == "mercury") return MERCURY;
    if (lowerName == "venus")   return VENUS;
    if (lowerName == "earth")   return EARTH;
    if (lowerName == "moon")    return MOON;
    if (lowerName == "mars")    return MARS;
    if (lowerName == "jupiter") return JUPITER;
    if (lowerName == "saturn")  return SATURN;
    if (lowerName == "uranus")  return URANUS;
    if (lowerName == "neptune") return NEPTUNE;

    return INVALID;
}

/**
 * Uses a switch statement to determine orbital days and output results[cite: 11, 18].
 * Even though it calculates age, the assignment dictates this function name.
 */
void OutputWeight(planetType planet, double earthAge) {
    double planetDays = 0.0;
    string targetPlanetName = "";

    // Switch statement taking a planetType variable as its condition 
    switch (planet) {
    case MERCURY: planetDays = 77.0; targetPlanetName = "Mercury"; break;
    case VENUS:   planetDays = 225.0; targetPlanetName = "Venus"; break;
    case EARTH:   planetDays = 365.0; targetPlanetName = "Earth"; break;
    case MOON:    planetDays = 365.0; targetPlanetName = "the Moon"; break;
    case MARS:    planetDays = 687.0; targetPlanetName = "Mars"; break;
    case JUPITER: planetDays = 4333.0; targetPlanetName = "Jupiter"; break;
    case SATURN:  planetDays = 10759.0; targetPlanetName = "Saturn"; break;
    case URANUS:  planetDays = 30687.0; targetPlanetName = "Uranus"; break;
    case NEPTUNE: planetDays = 60190.0; targetPlanetName = "Neptune"; break;
    default:      planetDays = 365.0; targetPlanetName = "Earth"; break;
    }

    // Calculates how old they would be on that planet [cite: 3, 5]
    double planetaryAge = (earthAge * 365.0) / planetDays;

    // Formats output nicely to match assignment examples (e.g., 32.4) [cite: 6, 33]
    cout << fixed << setprecision(1);
    cout << "\nYour age on Earth: " << earthAge << " years.\n";
        cout << "Your age on " << targetPlanetName << " would be: " << planetaryAge << " years.\n";
}
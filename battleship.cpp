// Battleship grid game using a two-dimensional array and file input.
// Academic project: CSIS 111, Lab 7
//Sources: Assignment instructions and template outline
//Include statements
#include <iostream>
#include <fstream>
#include <string>
#include <limits>

using namespace std;

//Global declarations: Constants and type definitions only -- no variables
const int SIZE = 25;

//Function prototypes
void DisplayRules();
bool LoadBoard(char board[SIZE][SIZE], const string& filename);
void DisplayBoard(const char board[SIZE][SIZE]);
void Fire(char board[SIZE][SIZE], int x, int y);
bool FleetSunk(const char board[SIZE][SIZE]);

int main()
{
    cout << "Even Mundo -- Lab 7" << endl << endl;

    //Variable declarations
    char board[SIZE][SIZE];
    string filename = "board.txt";
    bool gameOver = false;

    //Program logic
    DisplayRules();

    // Load the map file into the 2-D array
    if (!LoadBoard(board, filename)) {
        cout << "Error: Could not open or read '" << filename << "'. Make sure it's in the correct directory.\n";
        system("pause");
        return 1;
    }

    // Main gameplay loop
    while (!gameOver) {
        DisplayBoard(board);

        int x = -1, y = -1;
        cout << "\nEnter coordinates to fire a torpedo (Row and Column 0 to 24), or enter -1 to quit:\n";

        cout << "Enter Row (0-24): ";
        if (!(cin >> x)) {
            cout << "Invalid input! Please enter numbers only.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (x == -1) {
            cout << "Quitting game. Thank you for playing!\n";
            break;
        }

        cout << "Enter Column (0-24): ";
        if (!(cin >> y)) {
            cout << "Invalid input! Please enter numbers only.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
            cout << "Coordinates out of bounds! Must be between 0 and 24. Try again.\n";
            continue;
        }

        Fire(board, x, y);

        if (FleetSunk(board)) {
            cout << "\n====================================\n";
            cout << "The fleet was destroyed!\n";
            cout << "====================================\n";
            gameOver = true;
        }
    }

    // End the game by printing the final board state showing all hits and misses
    cout << "\nFinal Game Board (Hits & Misses):\n";
    DisplayBoard(board);

    //Closing program statements
    system("pause");
    return 0;
}

//Function definitions

// Explains the rules of the game to the player
void DisplayRules() {
    cout << "=================== BATTLESHIP ===================\n";
    cout << "Rules:\n";
    cout << "1. The grid is 25x25 lines (Indices 0 to 24).\n";
    cout << "2. Enter a Row and Column coordinate to fire a torpedo.\n";
    cout << "3. HITS will turn to 'H', MISSES will turn to 'M'.\n";
    cout << "4. Destroy all hidden ships (#) to win!\n";
    cout << "5. Enter -1 at the Row prompt anytime to quit.\n";
    cout << "==================================================\n\n";
}

// Reads the text file into the 2D matrix array
bool LoadBoard(char board[SIZE][SIZE], const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (!(file >> board[i][j])) {
                return false;
            }
        }
    }
    file.close();
    return true;
}

// Displays the map to the screen hiding the actual ships ('#')
void DisplayBoard(const char board[SIZE][SIZE]) {
    cout << "\n   ";
    for (int i = 0; i < SIZE; ++i) {
        cout << (i % 10) << " ";
    }
    cout << "\n";

    for (int i = 0; i < SIZE; ++i) {
        if (i < 10) cout << " " << i << " ";
        else cout << i << " ";

        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] == '#') {
                cout << "~ ";
            }
            else {
                cout << board[i][j] << " ";
            }
        }
        cout << "\n";
    }
}

// Processes the attack coordinate tracking hits, misses, and repeated hits
void Fire(char board[SIZE][SIZE], int x, int y) {
    if (board[x][y] == '#') {
        cout << "\n>>> HIT! <<<\n";
        board[x][y] = 'H';
    }
    else if (board[x][y] == '~') {
        cout << "\n>>> MISS! <<<\n";
        board[x][y] = 'M';
    }
    else if (board[x][y] == 'H') {
        cout << "\n>>> HIT AGAIN! <<<\n";
    }
    else if (board[x][y] == 'M') {
        cout << "\n>>> You already missed here before! <<<\n";
    }
}

// Scans the map to see if any hidden ship cells ('#') are left remaining
bool FleetSunk(const char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] == '#') {
                return false;
            }
        }
    }
    return true;
}
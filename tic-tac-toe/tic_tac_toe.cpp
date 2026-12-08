#include <iostream>
#include <string>
#include <vector>
#include <fstream>

using namespace std;

// Class for managing user accounts
class AccountManager {
public:
    // Method to create a new account
    void createAccount(string& username, string& password) {
        cout << "Create Account" << endl;
        cout << "Enter a username: ";
        cin >> username;
        cout << "Enter a password: ";
        cin >> password;
        cout << "Account created successfully!" << endl;
        // Store username and password in a file
        ofstream outFile("accounts.txt");
        if (outFile.is_open()) {
            outFile << username << " " << password << endl;
            outFile.close();
        }
        else {
            cout << "Unable to open file!" << endl;
        }
    }
};
// Function to log in with a username and password
bool logIn(const string& username, const string& password) {
    cout << "Log In" << endl;
    string loginusername;
    cout << "Enter your username: ";
    cin >> loginusername;
    string loginpassword;
    cout << "Enter your password: ";
    cin >> loginpassword;
     // Read usernames and passwords from file
    ifstream inFile("accounts.txt");
    if (inFile.is_open()) {
        string usernameFromFile;
        string passwordFromFile;
        while (inFile >> usernameFromFile >> passwordFromFile) {
            // Check if provided username and password match
            if (loginusername == usernameFromFile && loginpassword == passwordFromFile) {
                cout << "Logged in successfully!" << endl;
                inFile.close();
                return true;
            }
        }
        inFile.close();
    }
    cout << "Invalid username or password." << endl;
    return false;
}
// Function to quit the program
void Quit() {
    cout << "Goodbye!";
}
// Function to play the Tic Tac Toe game
void playGame(const int gridsize, const string& player1, const string& player2) {
    // Initialize the game board
    vector<vector<char>> board(gridsize, vector<char>(gridsize, '-'));

    int currentPlayer = 1;
    int moves = 0;
    bool gameOver = false;
    // Main game loop
    while (!gameOver && moves < gridsize * gridsize) {
        cout << "\nCurrent Board:\n";
        for (int i = 0; i < gridsize; i++) {
            for (int j = 0; j < gridsize; j++) {
                cout << board[i][j] << ' ';
            }
            cout << '\n';
        }

        int row, col;
        cout << "\n" << (currentPlayer == 1 ? player1 : player2) << ", enter your move (row column): ";
        cin >> row >> col;

        if (row < 0 || row >= gridsize || col < 0 || col >= gridsize || board[row][col] != '-') {
            cout << "Invalid move. Try again.\n";
            continue;
        }

        board[row][col] = (currentPlayer == 1 ? 'X' : 'O');
        moves++;

        char symbol = (currentPlayer == 1 ? 'X' : 'O');
        bool rowWin = true;
        bool colWin = true;
        bool diagonalWin1 = true;
        bool diagonalWin2 = true;
        // Check for win conditions
        for (int i = 0; i < gridsize; i++) {
            if (board[row][i] != symbol) {
                rowWin = false;
            }
            if (board[i][col] != symbol) {
                colWin = false;
            }
            if (board[i][i] != symbol) {
                diagonalWin1 = false;
            }
            if (board[i][gridsize - 1 - i] != symbol) {
                diagonalWin2 = false;
            }
        }

        if (rowWin || colWin || diagonalWin1 || diagonalWin2) {
            gameOver = true;
            cout << "\n" << (currentPlayer == 1 ? player1 : player2) << " wins!\n";
        }

        currentPlayer = (currentPlayer == 1 ? 2 : 1);
    }

    if (!gameOver) {
        cout << "\nThe game is a draw!\n";
    }
}
// Main function
int main() {
    string username;
    string password;
    bool loggedIn = false;
    AccountManager accountManager;// Create an instance of the AccountManager class

    cout << "Welcome to the Tic Tac Toe game!" << endl;
    cout << "1 - Create Account" << endl;
    cout << "2 - Log In" << endl;
    cout << "3 - Quit" << endl;

    int choice;
    cout << "Please enter your choice: ";
    cin >> choice;
    // Validate user choice
    if (choice < 1 || choice > 3) {
        cout << "Invalid input. Please enter a number from 1 to 3: ";
        cin >> choice;
    }
    // Process user choice
    if (choice == 1) {
        accountManager.createAccount(username, password);

        int accchoice;
        cout << "1 - Log in" << endl;
        cout << "2 - Quit" << endl;
        cout << "Enter your choice: ";
        cin >> accchoice;

        if (accchoice < 1 || accchoice > 2) {
            cout << "Invalid input. Please enter 1 or 2: ";
            cin >> accchoice;
        }

        if (accchoice == 1) {
            loggedIn = logIn(username, password);
            int loginchoice;
            cout << "1 - Play game" << endl;
            cout << "2 - Quit" << endl;
            cout << "Enter your choice: ";
            cin >> loginchoice;

            if (loginchoice < 1 || loginchoice > 2) {
                cout << "Invalid input. Please enter 1 or 2: ";
                cin >> loginchoice;
            }

            if (loginchoice == 1) {
                string player1, player2;
                cout << "Enter player 1 name: ";
                cin >> player1;
                cout << "Enter player 2 name: ";
                cin >> player2;
                int gridsize;
                cout << "Enter the gridsize(3 or 4):";
                cin >> gridsize;
                if (gridsize != 3 && gridsize != 4) {
                    cout << "Invalid grid size. Please choose 3 or 4: ";
                    cin >> gridsize;
                }
                if (gridsize == 3 || gridsize == 4) {
                    playGame(gridsize, player1, player2);
                }
            }
            else if (loginchoice == 2) {
                Quit();
            }
        }
    }
    else if (choice == 2) {
        loggedIn = logIn(username, password);
        if (!loggedIn) {
            cout << "You must log in first." << endl;
            return 0;
        }
        int loginchoice;
        cout << "1 - Play game" << endl;
        cout << "2 - Quit" << endl;
        cout << "Enter your choice: ";
        cin >> loginchoice;

        if (loginchoice < 1 || loginchoice > 2) {
            cout << "Invalid input. Please enter 1 or 2: ";
            cin >> loginchoice;
        }

        if (loginchoice == 1) {
            string player1, player2;
            cout << "Enter player 1 name: ";
            cin >> player1;
            cout << "Enter player 2 name: ";
            cin >> player2;
            int gridsize;
            cout << "Enter the gridsize(3 or 4):";
            cin >> gridsize;
            playGame(gridsize, player1, player2);
        }
        else if (loginchoice == 2) {
            Quit();
        }
    }
    else if (choice == 3) {
        Quit();
    }

    return 0;
}


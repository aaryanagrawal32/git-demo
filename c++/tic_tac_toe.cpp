#include <iostream>
#include <limits> // For numeric limits
#include <vector>

using namespace std;

// Global variables for the game state
char board[3][3] = { {'1', '2', '3'}, {'4', '5', '6'}, {'7', '8', '9'} };
char current_marker;
int current_player;

// Function to draw the board nicely
void drawBoard() {
    // Clear screen command (works on most Windows/Linux terminals)
    // If it doesn't work on your specific IDE, you can remove the next line.
    cout << "\033[2J\033[1;1H"; 

    cout << "\n   Tic Tac Toe\n";
    cout << "Player 1 (X)  -  Player 2 (O)\n\n";

    cout << "     |     |     " << endl;
    cout << "  " << board[0][0] << "  |  " << board[0][1] << "  |  " << board[0][2] << endl;
    cout << "_____|_____|_____" << endl;
    cout << "     |     |     " << endl;
    cout << "  " << board[1][0] << "  |  " << board[1][1] << "  |  " << board[1][2] << endl;
    cout << "_____|_____|_____" << endl;
    cout << "     |     |     " << endl;
    cout << "  " << board[2][0] << "  |  " << board[2][1] << "  |  " << board[2][2] << endl;
    cout << "     |     |     " << endl << endl;
}

// Function to place the marker on the board
// Returns true if placement was successful, false if the spot is taken
bool placeMarker(int slot) {
    int row = (slot - 1) / 3;
    int col = (slot - 1) % 3;

    if (board[row][col] != 'X' && board[row][col] != 'O') {
        board[row][col] = current_marker;
        return true;
    } else {
        return false;
    }
}

// Function to check for a winner
// Returns the winning player ID, or 0 if no winner yet
int checkWinner() {
    // Check Rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) return current_player;
    }
    // Check Columns
    for (int i = 0; i < 3; i++) {
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) return current_player;
    }
    // Check Diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) return current_player;
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) return current_player;

    return 0; // No winner
}

// Function to switch player turns
void swapPlayerAndMarker() {
    if (current_marker == 'X') {
        current_marker = 'O';
        current_player = 2;
    } else {
        current_marker = 'X';
        current_player = 1;
    }
}

// Helper to reset the game
void resetBoard() {
    char start = '1';
    for(int i=0; i<3; i++) {
        for(int j=0; j<3; j++) {
            board[i][j] = start++;
        }
    }
    current_marker = 'X';
    current_player = 1;
}

int main() {
    resetBoard();
    drawBoard();

    int winner = 0;
    int slot;
    int turns = 0;

    // Game Loop
    while (winner == 0 && turns < 9) {
        cout << "Player " << current_player << "'s turn. Enter a slot (1-9): ";
        
        // Input validation loop
        while (!(cin >> slot) || slot < 1 || slot > 9) {
            cout << "Invalid input. Please enter a number between 1 and 9: ";
            cin.clear(); // clear error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard bad input
        }

        if (placeMarker(slot)) {
            turns++;
            drawBoard();
            winner = checkWinner();
            
            if (winner == 0) {
                swapPlayerAndMarker();
            }
        } else {
            cout << "That slot is already occupied! Try again.\n";
            // Wait for user to read message before redrawing (optional)
            cin.ignore(); 
            cin.get();
            drawBoard();
        }
    }

    if (winner != 0) {
        cout << "Congratulations! Player " << winner << " wins!" << endl;
    } else {
        cout << "It's a draw!" << endl;
    }

    return 0;
}
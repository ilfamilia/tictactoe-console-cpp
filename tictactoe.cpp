// Simple console-based Tic-Tac-Toe game.
// Two players (X and O) take turns choosing a position from 1 to 9.
// The game ends when a player wins or when all positions are filled.

#include <iostream>
#include <string>
#include <windows.h>
#include <ctype.h>
#include <limits>

using namespace std;

void initializeBoard();
void displayBoard();
int applyMove(char player, int pos);
char getWinner();
void readInt(char player, int& n);
void showTurnInfo(char player, string message="");

// Game board represented as a 3x3 grid.
// Each cell initially contains a number (1–9) indicating available moves.
char board[3][3];

// Main game loop:
// - Displays the board
// - Reads and validates player input
// - Applies the move and handles invalid attempts
// - Checks for a winner or a tie
int main()
{
    SetConsoleOutputCP(CP_UTF8);

    initializeBoard();

    // Stores the winner of the game ('X', 'O', or '\0' if no winner yet)
    char winner = '\0';
    int turn = 1;
    char player = 'X';
    int move;

    // The game runs for a maximum of 9 turns (full board)
    while(turn <= 9){

        showTurnInfo(player);
        
        readInt(player, move);

        int moveResult = applyMove(player, move);

        while(moveResult != 0){
            string message;
            if(moveResult == 1)
                message = "Spot " + to_string(move) + " is occupied!";
            else
                message = "Choose a spot from 1 to 9";

            showTurnInfo(player, message);
            readInt(player, move);
            moveResult = applyMove(player, move);
        }

        winner = getWinner();

        // Stop the game immediately if a winner is detected
        if(winner != '\0')
            break;
        
        // Switch to the other player if no winner was found
        if(player == 'X')
            player = 'O';
        else
            player = 'X';

        turn++;
    }

    system("cls");

    cout << endl;
    displayBoard();
    cout << endl;

    if(winner != '\0')
        cout << winner << " won!" << endl;
    else 
        cout << "It's a tie!" << endl;

    system("pause");
    return 0;
}

// Initializes the board with numbers from 1 to 9.
// These numbers represent the available positions for each move.
void initializeBoard(){
    int num = '1';
    for(int i = 0; i < 3; i++){
        for(int j = 0; j < 3; j++){
            board[i][j] = num;
            num++;
        }
    }
}

// Displays the current state of the board in a 3x3 grid format.
void displayBoard(){
    int verticalBarCount = 0;
    int horizontalBarCount = 0;

    for(int i = 0; i < 3; i++){
        for(int j = 0; j < 3; j++){
            if(verticalBarCount != 2){
                cout << board[i][j] << "|";
                verticalBarCount++;
            } 
            else {
                cout << board[i][j] << endl;
                verticalBarCount = 0;
            }
        }
        if(horizontalBarCount != 2) {
            cout << "—————" << endl;
            horizontalBarCount++;
        }
    }
}

// Attempts to apply a move to the board.
// Returns:
//  0  -> move applied successfully
//  1  -> position is already occupied
// -1  -> invalid position (outside range 1–9)
int applyMove(char player, int pos){
    if(pos >= 1 && pos <= 3){
        if(isdigit(board[0][pos - 1])){
            board[0][pos - 1] = player;
            return 0;
        }
        else {
            return 1;
        }
    }
    else if (pos >= 4 && pos <= 6){
        if(isdigit(board[1][pos - 4])){
            board[1][pos - 4] = player;
            return 0;
        }
        else {
            return 1;
        }
    }
    else if(pos >= 7 && pos <= 9){
        if(isdigit(board[2][pos - 7])){
            board[2][pos - 7] = player;
            return 0;
        }
        else {
            return 1;
        }
    }

    return -1;
}

// Checks the board for a winning combination.
// Returns the winning player ('X' or 'O') if found.
// Returns '\0' if there is no winner.
char getWinner(){
    // Check all rows for a winning combination
    for(int i = 0; i < 3; i++){
        if(board[i][0] == board[i][1] && board[i][0] == board[i][2]){
            return board[i][0];
        }
    }

    // Check all columns for a winning combination
    for(int j = 0; j < 3; j++){
        if(board[0][j] == board[1][j] && board[0][j] == board[2][j]){
            return board[0][j];
        }
    }

    // Check the main diagonal for a winning combination
    if(board[0][0] == board[1][1] && board[0][0] == board[2][2]){
        return board[0][0];
    }

    // Check the secondary diagonal for a winning combination
    if(board[0][2] == board[1][1] && board[0][2] == board[2][0]){
        return board[0][2];
    }

    return '\0';
}

// Reads an integer from the user.
// Ensures that the input is a valid integer with no extra characters.
// If the input is invalid, it clears the input buffer and asks again.
void readInt(char player, int& n) {
    while (true) {
        cin >> n;

        if (!cin.fail() && cin.peek() == '\n') break; 

        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        showTurnInfo(player, "Invalid input. Please enter a number.");
    }
}

// Clears the screen and displays the current player's turn,
// the game board, and an optional message.
void showTurnInfo(char player, string message){
    system("cls");
    cout << player << " turn\n\n";
    displayBoard();

    if(message != "")
        cout << "\n" << message << endl;

    cout << "\nChoose an available spot: ";
}
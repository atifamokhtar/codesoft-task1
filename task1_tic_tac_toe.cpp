#include <iostream>
using namespace std;

// 3x3 game board
char board[3][3];

// Current player and marker
char currentMarker;
int currentPlayer;

// Initialize board with 1-9
void resetBoard()
{
    char num = '1';
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = num++;
}

// Display current board
void displayBoard()
{
    cout << "\n";
    cout << " " << board[0][0] << " | " << board[0][1] << " | " << board[0][2] << "\n";
    cout << "---|---|---\n";
    cout << " " << board[1][0] << " | " << board[1][1] << " | " << board[1][2] << "\n";
    cout << "---|---|---\n";
    cout << " " << board[2][0] << " | " << board[2][1] << " | " << board[2][2] << "\n";
    cout << "\n";
}

// Place the marker if valid
bool placeMarker(int slot)
{
    int row = (slot - 1) / 3;
    int col = (slot - 1) % 3;

    if (slot >= 1 && slot <= 9 && board[row][col] != 'X' && board[row][col] != 'O')
    {
        board[row][col] = currentMarker;
        return true;
    }
    return false;
}

// Check if the current player wins
bool checkWin()
{
    for (int i = 0; i < 3; i++)
    {
        // Rows & Columns
        if ((board[i][0] == board[i][1] && board[i][1] == board[i][2]) ||
            (board[0][i] == board[1][i] && board[1][i] == board[2][i]))
            return true;
    }
    // Diagonals
    if ((board[0][0] == board[1][1] && board[1][1] == board[2][2]) ||
        (board[0][2] == board[1][1] && board[1][1] == board[2][0]))
        return true;

    return false;
}

// Check for draw
bool checkDraw()
{
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] != 'X' && board[i][j] != 'O')
                return false;
    return true;
}

// Switch player
void switchPlayer()
{
    if (currentMarker == 'X')
    {
        currentMarker = 'O';
        currentPlayer = 2;
    }
    else
    {
        currentMarker = 'X';
        currentPlayer = 1;
    }
}

// Ask to play again
bool playAgain()
{
    char choice;
    cout << "Do you want to play again? (y/n): ";
    cin >> choice;
    return (choice == 'y' || choice == 'Y');
}

// Main game logic
void playGame()
{
    currentPlayer = 1;
    currentMarker = 'X';
    int slot;

    resetBoard();
    displayBoard();

    while (true)
    {
        cout << "Player " << currentPlayer << " (" << currentMarker << "), enter your move (1-9): ";
        cin >> slot;

        if (!placeMarker(slot))
        {
            cout << "Invalid move! Try again.\n";
            continue;
        }

        displayBoard();

        if (checkWin())
        {
            cout << " Player " << currentPlayer << " (" << currentMarker << ") wins the game!\n";
            break;
        }

        if (checkDraw())
        {
            cout << "It's a draw! \n";
            break;
        }

        switchPlayer();
    }
}

int main()
{
    cout << "=== TIC TAC TOE GAME ===\n";
    cout << "Player 1: X  |  Player 2: O\n";

    do
    {
        playGame();
    } while (playAgain());

    cout << "Thanks for playing!\n";
    return 0;
}
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

char board[3][3];
int playerScore = 0, aiScore = 0, drawScore = 0;

// Function to initialize the board
void initializeBoard() {
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            board[i][j] = ' ';
}

// Function to display the board
void displayBoard() {
    cout << "\n";
    for(int i=0;i<3;i++) {
        cout << " " << board[i][0] << " | " << board[i][1] << " | " << board[i][2] << endl;
        if(i<2) cout << "---|---|---" << endl;
    }
    cout << "\n";
}

// Check if someone has won
char checkWinner() {
    // Rows and columns
    for(int i=0;i<3;i++) {
        if(board[i][0]==board[i][1] && board[i][1]==board[i][2] && board[i][0]!=' ') return board[i][0];
        if(board[0][i]==board[1][i] && board[1][i]==board[2][i] && board[0][i]!=' ') return board[0][i];
    }
    // Diagonals
    if(board[0][0]==board[1][1] && board[1][1]==board[2][2] && board[0][0]!=' ') return board[0][0];
    if(board[0][2]==board[1][1] && board[1][1]==board[2][0] && board[0][2]!=' ') return board[0][2];
    
    // Check for draw
    bool draw = true;
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            if(board[i][j]==' ') draw = false;
    if(draw) return 'D';
    
    return ' '; // Game continues
}

// Function for AI move (random empty spot)
void aiMove() {
    int i, j;
    srand(time(0));
    do {
        i = rand()%3;
        j = rand()%3;
    } while(board[i][j]!=' ');
    board[i][j] = 'O';
    cout << "AI placed O at position (" << i+1 << "," << j+1 << ")\n";
}

// Player move
void playerMove() {
    int row, col;
    do {
        cout << "Enter your move (row and column: 1-3 each): ";
        cin >> row >> col;
        if(row<1 || row>3 || col<1 || col>3 || board[row-1][col-1]!=' ')
            cout << "Invalid move. Try again.\n";
        else break;
    } while(true);
    board[row-1][col-1] = 'X';
}

int main() {
    char playAgain;
    cout << "=== Tic-Tac-Toe Game ===\nPlayer: X | AI: O\n";
    
    do {
        initializeBoard();
        displayBoard();
        char winner = ' ';
        
        while(winner==' ') {
            playerMove();
            displayBoard();
            winner = checkWinner();
            if(winner!=' ') break;
            
            aiMove();
            displayBoard();
            winner = checkWinner();
        }
        
        if(winner=='X') {
            cout << "You win!\n";
            playerScore++;
        } else if(winner=='O') {
            cout << "AI wins!\n";
            aiScore++;
        } else {
            cout << "It's a draw!\n";
            drawScore++;
        }
        
        cout << "\nScores:\nPlayer: " << playerScore << " | AI: " << aiScore << " | Draws: " << drawScore << "\n";
        cout << "Do you want to play again? (y/n): ";
        cin >> playAgain;
        
    } while(playAgain=='y' || playAgain=='Y');
    
    cout << "Thanks for playing!\n";
    return 0;
}
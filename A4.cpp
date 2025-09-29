#include <bits/stdc++.h>
using namespace std;

const char PLAYER = 'X'; // Human
const char AI = 'O';     // Computer

// Print the board
void printBoard(vector<vector<char>>& board) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << board[i][j] << " ";
        }
        cout << endl;
    }
    cout << endl;
}

// Check if moves are left
bool isMovesLeft(vector<vector<char>>& board) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == '_')
                return true;
    return false;
}

// Evaluate board state
int evaluate(vector<vector<char>>& b) {
    // Rows
    for (int row = 0; row < 3; row++) {
        if (b[row][0] == b[row][1] && b[row][1] == b[row][2]) {
            if (b[row][0] == AI) return +10;
            else if (b[row][0] == PLAYER) return -10;
        }
    }
    // Columns
    for (int col = 0; col < 3; col++) {
        if (b[0][col] == b[1][col] && b[1][col] == b[2][col]) {
            if (b[0][col] == AI) return +10;
            else if (b[0][col] == PLAYER) return -10;
        }
    }
    // Diagonals
    if (b[0][0] == b[1][1] && b[1][1] == b[2][2]) {
        if (b[0][0] == AI) return +10;
        else if (b[0][0] == PLAYER) return -10;
    }
    if (b[0][2] == b[1][1] && b[1][1] == b[2][0]) {
        if (b[0][2] == AI) return +10;
        else if (b[0][2] == PLAYER) return -10;
    }
    return 0; // No winner
}

// Minimax algorithm
int minimax(vector<vector<char>>& board, int depth, bool isMax) {
    int score = evaluate(board);

    // If AI wins
    if (score == 10) return score - depth; 
    // If Player wins
    if (score == -10) return score + depth;
    // If no moves left -> draw
    if (!isMovesLeft(board)) return 0;

    if (isMax) {
        int best = -1000;
        // Try all moves
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == '_') {
                    board[i][j] = AI;
                    best = max(best, minimax(board, depth + 1, false));
                    board[i][j] = '_';
                }
            }
        }
        return best;
    } else {
        int best = 1000;
        // Try all moves
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == '_') {
                    board[i][j] = PLAYER;
                    best = min(best, minimax(board, depth + 1, true));
                    board[i][j] = '_';
                }
            }
        }
        return best;
    }
}

// Find best move for AI
pair<int,int> findBestMove(vector<vector<char>>& board) {
    int bestVal = -1000;
    pair<int,int> bestMove = {-1, -1};

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == '_') {
                board[i][j] = AI;
                int moveVal = minimax(board, 0, false);
                board[i][j] = '_';
                if (moveVal > bestVal) {
                    bestMove = {i, j};
                    bestVal = moveVal;
                }
            }
        }
    }
    return bestMove;
}

int main() {
    vector<vector<char>> board = {
        { '_', '_', '_' },
        { '_', '_', '_' },
        { '_', '_', '_' }
    };

    cout << "Tic Tac Toe (You = X, AI = O)\n";
    printBoard(board);

    while (true) {
        int x, y;
        cout << "Enter your move (row col): ";
        cin >> x >> y;
        if (board[x][y] != '_') {
            cout << "Invalid move! Try again.\n";
            continue;
        }
        board[x][y] = PLAYER;
        printBoard(board);

        if (evaluate(board) == -10) {
            cout << "You win!\n"; break;
        }
        if (!isMovesLeft(board)) {
            cout << "Draw!\n"; break;
        }

        cout << "AI is making a move...\n";
        pair<int,int> bestMove = findBestMove(board);
        board[bestMove.first][bestMove.second] = AI;
        printBoard(board);

        if (evaluate(board) == 10) {
            cout << "AI wins!\n"; break;
        }
        if (!isMovesLeft(board)) {
            cout << "Draw!\n"; break;
        }
    }
    return 0;
}
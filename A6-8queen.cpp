#include <iostream>
#include <vector>

using namespace std;

class EightQueens {
private:
    void printBoard(vector<int>& board) {
        cout << "\nSolution:\n";
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                if (board[i] == j) {
                    cout << "Q ";
                } else {
                    cout << ". ";
                }
            }
            cout << "\n";
        }
        cout << "\n";
    }
    
    bool isSafe(vector<int>& board, int row, int col) {
        for (int i = 0; i < row; i++) {
            if (board[i] == col || 
                board[i] - i == col - row || 
                board[i] + i == col + row) {
                return false;
            }
        }
        return true;
    }
    
    bool backtrack(vector<int>& board, int row) {
        if (row == 8) {
            return true;
        }
        
        for (int col = 0; col < 8; col++) {
            if (isSafe(board, row, col)) {
                board[row] = col;
                
                if (backtrack(board, row + 1)) {
                    return true;
                }
                
                board[row] = -1;
            }
        }
        
        return false;
    }
    
public:
    bool solve() {
        vector<int> board(8, -1);
        
        if (backtrack(board, 0)) {
            printBoard(board);
            return true;
        }
        return false;
    }
};

int main() {
    EightQueens solver;
    solver.solve();
    return 0;
}

#include <iostream>
#include <vector>
#include <stack>
#include <map>
#include <string>

using namespace std;

struct Node {
    vector<int> state;
    
    Node(vector<int> s = {}) : state(s) {}
};

class PuzzleDFS {
private:
    vector<int> goal = {1, 2, 3, 4, 5, 6, 7, 8, 0};
    
    string stateToString(vector<int>& state) {
        string s = "";
        for (int x : state) s += to_string(x);
        return s;
    }
    
    void printPuzzle(vector<int>& state) {
        for (int i = 0; i < 9; i++) {
            if (i % 3 == 0) cout << "\n";
            cout << (state[i] == 0 ? "_" : to_string(state[i])) << " ";
        }
        cout << "\n";
    }
    
    vector<Node> getNeighbors(Node current) {
        vector<Node> neighbors;
        int blank = 0;
        
        for (int i = 0; i < 9; i++) {
            if (current.state[i] == 0) {
                blank = i;
                break;
            }
        }
        
        vector<int> moves;
        
        if (blank >= 3) moves.push_back(blank - 3);
        if (blank < 6) moves.push_back(blank + 3);
        if (blank % 3 != 0) moves.push_back(blank - 1);
        if (blank % 3 != 2) moves.push_back(blank + 1);
        
        for (int i = 0; i < moves.size(); i++) {
            vector<int> newState = current.state;
            swap(newState[blank], newState[moves[i]]);
            Node neighbor(newState);
            neighbors.push_back(neighbor);
        }
        
        return neighbors;
    }
    
public:
    bool solve(vector<int> start) {
        stack<Node> st;
        map<string, bool> visited;
        
        Node startNode(start);
        st.push(startNode);
        
        while (!st.empty()) {
            Node current = st.top();
            st.pop();
            
            string currentStr = stateToString(current.state);
            if (visited[currentStr]) continue;
            visited[currentStr] = true;
            
            if (current.state == goal) {
                cout << "Final state:";
                printPuzzle(current.state);
                return true;
            }
            
            vector<Node> neighbors = getNeighbors(current);
            for (Node neighbor : neighbors) {
                string neighborStr = stateToString(neighbor.state);
                if (!visited[neighborStr]) {
                    st.push(neighbor);
                }
            }
        }
        return false;
    }
    
    void printState(vector<int>& state) {
        printPuzzle(state);
    }
};

int main() {
    PuzzleDFS solver;
    vector<int> puzzle = {1, 2, 3, 4, 0, 6, 7, 5, 8};
    cout << "Start state:";
    solver.printState(puzzle);
    solver.solve(puzzle);
    
    return 0;
}

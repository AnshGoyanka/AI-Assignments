#include <iostream>
#include <queue>
#include <unordered_set>
#include <vector>
#include <string>
using namespace std;

const string goal = "123456780"; // Goal state (0 = blank)
int dx[] = { -1, 1, 0, 0 }; // directions: up, down, left, right
int dy[] = { 0, 0, -1, 1 };

struct Node {
    string state;
    int blank_pos;
    int level;
};

bool isValid(int x, int y) {
    return x >= 0 && x < 3 && y >= 0 && y < 3;
}

void printState(string s) {
    for (int i = 0; i < 9; ++i) {
        if (i % 3 == 0) cout << endl;
        cout << (s[i] == '0' ? '_' : s[i]) << " ";
    }
    cout << "\n---------\n";
}

void bfs(string start) {
    queue<Node> q;
    unordered_set<string> visited;

    Node startNode;
    startNode.state = start;
    startNode.blank_pos = start.find('0');
    startNode.level = 0;
    q.push(startNode);
    visited.insert(start);

    while (!q.empty()) {
        Node curr = q.front(); q.pop();

        if (curr.state == goal) {
            cout << "Solved in " << curr.level << " moves." << endl;
            printState(curr.state);
            return;
        }

        int x = curr.blank_pos / 3;
        int y = curr.blank_pos % 3;

        for (int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if (isValid(nx, ny)) {
                int new_pos = nx * 3 + ny;
                string new_state = curr.state;
                swap(new_state[curr.blank_pos], new_state[new_pos]);

                if (visited.find(new_state) == visited.end()) {
                    visited.insert(new_state);
                    q.push({ new_state, new_pos, curr.level + 1 });
                }
            }
        }
    }

    cout << "No solution found.\n";
}

int main() {
    string start;
    cout << "Enter 8-puzzle start state (9 digits, 0 for blank): ";
    cin >> start;

    if (start.length() != 9) {
        cout << "Invalid input.\n";
        return 1;
    }

    bfs(start);
    return 0;
}

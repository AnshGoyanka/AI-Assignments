#include <bits/stdc++.h>
using namespace std;

struct Node {
    int x, y;
    int g, h, f;
    Node* parent;

    Node(int x, int y, Node* parent = nullptr) {
        this->x = x;
        this->y = y;
        this->parent = parent;
        g = h = f = 0;
    }
};

// Manhattan heuristic
int heuristic(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

vector<pair<int,int>> astar(vector<vector<int>>& grid, pair<int,int> start, pair<int,int> end) {
    int rows = grid.size();
    int cols = grid[0].size();

    auto cmp = [](Node* a, Node* b) { return a->f > b->f; };
    priority_queue<Node*, vector<Node*>, decltype(cmp)> openList(cmp);
    set<pair<int,int>> closedSet;

    Node* startNode = new Node(start.first, start.second);
    Node* endNode = new Node(end.first, end.second);

    openList.push(startNode);

    while (!openList.empty()) {
        Node* current = openList.top();
        openList.pop();
        closedSet.insert({current->x, current->y});

        // Goal check
        if (current->x == endNode->x && current->y == endNode->y) {
            vector<pair<int,int>> path;
            while (current) {
                path.push_back({current->x, current->y});
                current = current->parent;
            }
            reverse(path.begin(), path.end());
            return path;
        }

        // 4 moves
        vector<pair<int,int>> directions = {{0,1},{0,-1},{1,0},{-1,0}};
        for (auto d : directions) {
            int nx = current->x + d.first;
            int ny = current->y + d.second;

            if (nx < 0 || nx >= rows || ny < 0 || ny >= cols) continue; // out of bounds
            if (grid[nx][ny] == 1) continue; // obstacle
            if (closedSet.count({nx, ny})) continue; // already visited

            Node* neighbor = new Node(nx, ny, current);
            neighbor->g = current->g + 1;
            neighbor->h = heuristic(nx, ny, endNode->x, endNode->y);
            neighbor->f = neighbor->g + neighbor->h;

            bool skip = false;
            priority_queue<Node*, vector<Node*>, decltype(cmp)> temp = openList;
            while (!temp.empty()) {
                Node* n = temp.top(); temp.pop();
                if (n->x == nx && n->y == ny && n->f <= neighbor->f) {
                    skip = true;
                    break;
                }
            }
            if (!skip) openList.push(neighbor);
        }
    }
    return {}; // no path
}

int main() {
    int rows, cols;
    cout << "Enter grid size (rows cols): ";
    cin >> rows >> cols;

    vector<vector<int>> grid(rows, vector<int>(cols));
    cout << "Enter grid (0 = free, 1 = obstacle):\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cin >> grid[i][j];
        }
    }

    int sx, sy, ex, ey;
    cout << "Enter start point (row col): ";
    cin >> sx >> sy;
    cout << "Enter end point (row col): ";
    cin >> ex >> ey;

    auto path = astar(grid, {sx, sy}, {ex, ey});

    if (!path.empty()) {
        cout << "Path found:\n";
        for (auto p : path) cout << "(" << p.first << "," << p.second << ") ";
        cout << endl;

        // Optional: print grid with path marked as '*'
        cout << "\nGrid with path:\n";
        for (auto p : path) {
            if (!(p.first == sx && p.second == sy) && !(p.first == ex && p.second == ey))
                grid[p.first][p.second] = 2; // mark path
        }
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (i == sx && j == sy) cout << "S ";
                else if (i == ex && j == ey) cout << "E ";
                else if (grid[i][j] == 1) cout << "# ";
                else if (grid[i][j] == 2) cout << "* ";
                else cout << ". ";
            }
            cout << endl;
        }
    } else {
        cout << "No path found.\n";
    }

    return 0;
}

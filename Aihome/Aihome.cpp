#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <set>
#include <cmath>
#include <string>

using namespace std;

struct Node {
    int r, c;
    int h;
    string path;
};

struct cmp {
    bool operator()(Node a, Node b) {
        if (a.h == b.h)
            return a.path.back() > b.path.back();
        return a.h > b.h;
    }
};

int manhattan(int r1, int c1, int r2, int c2) {
    return abs(r1 - r2) + abs(c1 - c2);
}

int main() {

    string filename;

    cout << "Enter name of text file: ";
    getline(cin, filename);

    ifstream file(filename);

    if (!file) {
        cout << "File not found" << endl;
        return 0;
    }

    char maze[3][7];

    for (int i = 0;i < 3;i++)
        for (int j = 0;j < 7;j++)
            file >> maze[i][j];

    int rowBorder[3][6];
    int colBorder[7][2];

    for (int i = 0;i < 3;i++)
        for (int j = 0;j < 6;j++)
            file >> rowBorder[i][j];

    for (int i = 0;i < 7;i++)
        for (int j = 0;j < 2;j++)
            file >> colBorder[i][j];

    char start, goal;

    cout << "Enter initial state: ";
    cin >> start;

    cout << "Enter goal state: ";
    cin >> goal;

    start = toupper(start);
    goal = toupper(goal);

    int sr = -1, sc = -1, gr = -1, gc = -1;

    for (int i = 0;i < 3;i++) {
        for (int j = 0;j < 7;j++) {

            if (maze[i][j] == start) {
                sr = i;
                sc = j;
            }

            if (maze[i][j] == goal) {
                gr = i;
                gc = j;
            }
        }
    }

    if (sr == -1 || gr == -1) {
        cout << "Error: Start or goal state not found in maze." << endl;
        return 1;
    }

    priority_queue<Node, vector<Node>, cmp> open;
    set<char> visited;

    Node s;

    s.r = sr;
    s.c = sc;
    s.h = manhattan(sr, sc, gr, gc);
    s.path = string(1, start);

    open.push(s);

    int expanded = 0;

    while (!open.empty()) {

        Node cur = open.top();
        open.pop();

        char state = maze[cur.r][cur.c];

        if (visited.count(state))
            continue;

        visited.insert(state);

        if (state == goal) {
            cout << "The solution is: " << cur.path << endl;
            cout << "Number of nodes expanded: " << expanded << endl;
            return 0;
        }

        expanded++;

        int r = cur.r;
        int c = cur.c;

        if (c < 6 && rowBorder[r][c] == 0) {
            char next = maze[r][c + 1];

            if (!visited.count(next)) {

                Node n;

                n.r = r;
                n.c = c + 1;
                n.h = manhattan(r, c + 1, gr, gc);
                n.path = cur.path + next;

                open.push(n);
            }
        }

        if (c > 0 && rowBorder[r][c - 1] == 0) {
            char next = maze[r][c - 1];

            if (!visited.count(next)) {

                Node n;

                n.r = r;
                n.c = c - 1;
                n.h = manhattan(r, c - 1, gr, gc);
                n.path = cur.path + next;

                open.push(n);
            }
        }

        if (r < 2 && colBorder[c][r] == 0) {
            char next = maze[r + 1][c];

            if (!visited.count(next)) {

                Node n;

                n.r = r + 1;
                n.c = c;
                n.h = manhattan(r + 1, c, gr, gc);
                n.path = cur.path + next;

                open.push(n);
            }
        }

        if (r > 0 && colBorder[c][r - 1] == 0) {
            char next = maze[r - 1][c];

            if (!visited.count(next)) {

                Node n;

                n.r = r - 1;
                n.c = c;
                n.h = manhattan(r - 1, c, gr, gc);
                n.path = cur.path + next;

                open.push(n);
            }
        }
    }

    cout << "No path found" << endl;

    return 0;
}
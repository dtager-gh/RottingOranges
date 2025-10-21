#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int orangesRotting(vector<vector<int>>& grid) {
    int rows = grid.size();
    int cols = grid[0].size();
    queue<pair<int, int>> q; // store positions of rotten oranges
    int freshCount = 0;

    // Step 1: Find all rotten oranges and count fresh ones
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (grid[i][j] == 2) {
                q.push(make_pair(i, j));
            }
            else if (grid[i][j] == 1) {
                freshCount++;
            }
        }
    }

    if (freshCount == 0) return 0; // no fresh oranges

    int minutes = -1;
    int directions[4][2] = { {-1,0}, {1,0}, {0,-1}, {0,1} };

    // Step 2: BFS
    while (!q.empty()) {
        int size = q.size();
        minutes++;

        for (int i = 0; i < size; i++) {
            pair<int, int> cell = q.front();
            q.pop();

            int r = cell.first;
            int c = cell.second;

            for (int d = 0; d < 4; d++) {
                int newR = r + directions[d][0];
                int newC = c + directions[d][1];

                if (newR >= 0 && newR < rows && newC >= 0 && newC < cols && grid[newR][newC] == 1) {
                    grid[newR][newC] = 2; // make it rotten
                    freshCount--;
                    q.push(make_pair(newR, newC));
                }
            }
        }
    }

    return (freshCount == 0) ? minutes : -1;
}

int main() {
    vector<vector<int>> grid = {
        {2, 1, 1},
        {1, 1, 0},
        {0, 1, 1}
    };

    cout << "Minutes until all oranges rot: " << orangesRotting(grid) << endl;
    return 0;
}
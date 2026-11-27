#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int INF = 99999;

int tsp(int mask, int pos, const vector<vector<int>>& graph, vector<vector<int>>& dp) {
    int n = graph.size();
    int visitedAll = (1 << n) - 1;

    // If all cities are visited, return cost to return to start (city 0)
    if (mask == visitedAll) {
        return graph[pos][0];
    }

    if (dp[mask][pos] != -1) {
        return dp[mask][pos];
    }

    int ans = INF;

    // Try visiting every unvisited city
    for (int city = 0; city < n; city++) {
        if ((mask & (1 << city)) == 0) {
            int newAns = graph[pos][city] + tsp(mask | (1 << city), city, graph, dp);
            ans = min(ans, newAns);
        }
    }

    return dp[mask][pos] = ans;
}

int main() {
    vector<vector<int>> graph = {
        {0,  10, 15, 20},
        {10, 0,  35, 25},
        {15, 35, 0,  30},
        {20, 25, 30, 0}
    };

    int n = graph.size();
    vector<vector<int>> dp(1 << n, vector<int>(n, -1));

    // Start from city 0 with mask 1 (binary 0001)
    cout << "Minimum travelling cost: " << tsp(1, 0, graph, dp) << "\n";
    return 0;
}

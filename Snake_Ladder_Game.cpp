#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
using namespace std;

class SnakeLadderSolver {
private:
    // Graph representation using adjacency list
    vector<vector<int>> graph;
    int boardSize;
    
    // Store snakes and ladders positions
    unordered_map<int, int> snakes;
    unordered_map<int, int> ladders;
    
public:
    // Constructor to initialize the board
    SnakeLadderSolver(int size = 100) : boardSize(size) {
        graph.resize(boardSize + 1); // 1-based indexing for simplicity
        initializeBoard();
    }
    
    // Add a snake from head to tail
    void addSnake(int head, int tail) {
        if (head > tail && head <= boardSize && tail >= 1) {
            snakes[head] = tail;
        }
    }
    
    // Add a ladder from bottom to top
    void addLadder(int bottom, int top) {
        if (bottom < top && bottom >= 1 && top <= boardSize) {
            ladders[bottom] = top;
        }
    }
    
private:
    // Initialize the game board with possible moves
    void initializeBoard() {
        for (int position = 1; position <= boardSize; position++) {
            // From each position, you can reach next 6 positions (dice roll 1-6)
            for (int dice = 1; dice <= 6; dice++) {
                int nextPos = position + dice;
                if (nextPos <= boardSize) {
                    // Check if the position has a snake or ladder
                    if (snakes.find(nextPos) != snakes.end()) {
                        graph[position].push_back(snakes[nextPos]);
                    } else if (ladders.find(nextPos) != ladders.end()) {
                        graph[position].push_back(ladders[nextPos]);
                    } else {
                        graph[position].push_back(nextPos);
                    }
                }
            }
        }
    }
    
public:
    // BFS implementation to find minimum moves
    int findMinimumMoves() {
        vector<bool> visited(boardSize + 1, false);
        vector<int> distance(boardSize + 1, -1);
        queue<int> q;
        
        // Start from position 1
        q.push(1);
        visited[1] = true;
        distance[1] = 0;
        
        while (!q.empty()) {
            int currentPos = q.front();
            q.pop();
            
            // If we reached the destination
            if (currentPos == boardSize) {
                return distance[currentPos];
            }
            
            // Explore all possible moves from current position
            for (int nextPos : graph[currentPos]) {
                if (!visited[nextPos]) {
                    visited[nextPos] = true;
                    distance[nextPos] = distance[currentPos] + 1;
                    q.push(nextPos);
                    
                    // Early exit if we reach the destination
                    if (nextPos == boardSize) {
                        return distance[nextPos];
                    }
                }
            }
        }
        
        return -1; // No path found (shouldn't happen in valid board)
    }
    
    // Get the shortest path sequence
    vector<int> getShortestPath() {
        vector<bool> visited(boardSize + 1, false);
        vector<int> parent(boardSize + 1, -1);
        vector<int> distance(boardSize + 1, -1);
        queue<int> q;
        
        q.push(1);
        visited[1] = true;
        distance[1] = 0;
        parent[1] = -1;
        
        while (!q.empty()) {
            int currentPos = q.front();
            q.pop();
            
            if (currentPos == boardSize) break;
            
            for (int nextPos : graph[currentPos]) {
                if (!visited[nextPos]) {
                    visited[nextPos] = true;
                    distance[nextPos] = distance[currentPos] + 1;
                    parent[nextPos] = currentPos;
                    q.push(nextPos);
                }
            }
        }
        
        // Reconstruct the path
        vector<int> path;
        if (visited[boardSize]) {
            int current = boardSize;
            while (current != -1) {
                path.push_back(current);
                current = parent[current];
            }
            reverse(path.begin(), path.end());
        }
        
        return path;
    }
    
    // Print the board configuration
    void printBoard() {
        cout << "Board Configuration:\n";
        cout << "Snakes:\n";
        for (auto& snake : snakes) {
            cout << "  " << snake.first << " -> " << snake.second << endl;
        }
        cout << "Ladders:\n";
        for (auto& ladder : ladders) {
            cout << "  " << ladder.first << " -> " << ladder.second << endl;
        }
    }
    
    // Time Complexity: O(N + M) where:
    //   N = number of cells on board (boardSize)
    //   M = number of edges = 6 * N (since each cell connects to max 6 next cells)
    // Space Complexity: O(N + M) for graph storage and BFS data structures
};

int main() {
    // Create solver for standard 100-cell board
    SnakeLadderSolver solver(100);
    
    // Add some snakes (head -> tail)
    solver.addSnake(16, 6);
    solver.addSnake(47, 26);
    solver.addSnake(49, 11);
    solver.addSnake(56, 53);
    solver.addSnake(62, 19);
    solver.addSnake(64, 60);
    solver.addSnake(87, 24);
    solver.addSnake(93, 73);
    solver.addSnake(95, 75);
    solver.addSnake(98, 78);
    
    // Add some ladders (bottom -> top)
    solver.addLadder(1, 38);
    solver.addLadder(4, 14);
    solver.addLadder(9, 31);
    solver.addLadder(21, 42);
    solver.addLadder(28, 84);
    solver.addLadder(36, 44);
    solver.addLadder(51, 67);
    solver.addLadder(71, 91);
    solver.addLadder(80, 100);
    
    cout << "=== Snake and Ladder Optimal Moves Calculator ===\n\n";
    
    // Print board configuration
    solver.printBoard();
    
    // Calculate minimum moves
    int minMoves = solver.findMinimumMoves();
    cout << "\nMinimum moves required to win: " << minMoves << endl;
    
    // Get and display the optimal path
    vector<int> optimalPath = solver.getShortestPath();
    cout << "Optimal path (" << optimalPath.size() << " moves): ";
    for (size_t i = 0; i < optimalPath.size(); i++) {
        cout << optimalPath[i];
        if (i < optimalPath.size() - 1) cout << " -> ";
    }
    cout << endl;
    
    // Time complexity analysis
    cout << "\n=== Algorithm Analysis ===\n";
    cout << "Time Complexity: O(N + M)\n";
    cout << "Where:\n";
    cout << "  N = Number of cells on board = 100\n";
    cout << "  M = Number of edges = 6 * N = 600\n";
    cout << "Total operations: O(700) ≈ O(N + M)\n";
    
    return 0;
}
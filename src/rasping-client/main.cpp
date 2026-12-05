// #include "EthernetInterface.hpp"
// #include <thread>

// int main(int argc, char *argv[])
// {
//     UDPClient client;
//     client.SetupClient(2002, "127.0.0.1");

//     UDPServer server;
//     server.SetupServer(2002);

//     if (!server.IsSetup()) {
//         printf("[Server] Setup failed\n");
//         return 1;
//     } else if (!client.IsSetup()) {
//         printf("[Client] Setup failed\n");
//         return 1;
//     }

//     char buffer[1024];
//     int rec = 0;

//     std::thread thread([&](){
//         char buffer[1024];
//         printf("[Client] Thread Started\n");
//         std::this_thread::sleep_for(std::chrono::seconds(2));
//         printf("[Client] Sending message\n");
//         client.Send("Message", 8);
//         while(!rec) {}
//         rec = 0;
//         while(!rec) {
//             rec = client.Receive(buffer, sizeof(buffer));
//             if (rec > 0) {
//                 printf("[Client] Received message: \"%s\"\n", buffer);
//             }
//         }
//         printf("[Client] Thread Ended\n");
//     });

//     printf("[Server] Waiting for message\n");
//     while (!rec) {
//         rec = server.Receive(buffer, sizeof(buffer));
//         if (rec > 0) {
//             printf("[Server] Received message: \"%s\"\n", buffer);
//             break;
//         }
//     }
//     printf("[Server] Sending reply\n");
//     server.Send("Reply", 6);

//     thread.join();
//     printf("[Server] Thread Ended\n");
//     return 0;
// }

#include <iostream>
#include <vector>
#include <algorithm>

const int INF = 1e9;

// Solves the assignment problem (minimum cost) using the Hungarian algorithm.
// cost: n x m cost matrix. Returns the minimum cost and the matching.
struct HungarianResult {
    int min_cost;
    std::vector<int> assignment; // assignment[i] = column assigned to row i
};

HungarianResult solveHungarian(const std::vector<std::vector<int>>& cost_matrix) {
    int n = cost_matrix.size();
    int m = cost_matrix[0].size();
    
    std::vector<int> u(n + 1, 0), v(m + 1, 0), p(m + 1, 0), way(m + 1, 0);
    
    for (int i = 1; i <= n; ++i) {
        p[0] = i;
        int j0 = 0;
        std::vector<int> minv(m + 1, INF);
        std::vector<bool> visited(m + 1, false);
        
        do {
            visited[j0] = true;
            int i0 = p[j0], delta = INF, j1 = 0;
            
            for (int j = 1; j <= m; ++j) {
                if (!visited[j]) {
                    int cur = cost_matrix[i0 - 1][j - 1] - u[i0] - v[j];
                    if (cur < minv[j]) {
                        minv[j] = cur;
                        way[j] = j0;
                    }
                    if (minv[j] < delta) {
                        delta = minv[j];
                        j1 = j;
                    }
                }
            }
            
            for (int j = 0; j <= m; ++j) {
                if (visited[j]) {
                    u[p[j]] += delta;
                    v[j] -= delta;
                } else {
                    minv[j] -= delta;
                }
            }
            j0 = j1;
        } while (p[j0] != 0);
        
        do {
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0);
    }
    
    std::vector<int> assignment(n);
    for (int j = 1; j <= m; ++j) {
        if (p[j] != 0) {
            assignment[p[j] - 1] = j - 1;
        }
    }
    
    int min_cost = -v[0];
    return {min_cost, assignment};
}

int main() {
    // Example cost matrix (3 workers, 3 tasks)
    std::vector<std::vector<int>> cost_matrix = {
        {9, 2, 7},
        {6, 4, 3},
        {5, 8, 1}
    };

    HungarianResult result = solveHungarian(cost_matrix);

    std::cout << "Minimum Cost: " << result.min_cost << "\n";
    std::cout << "Assignments (Row -> Col):\n";
    for (size_t i = 0; i < result.assignment.size(); ++i) {
        std::cout << "Worker " << i << " -> Task " << result.assignment[i] 
                  << " (Cost: " << cost_matrix[i][result.assignment[i]] << ")\n";
    }

    return 0;
}
#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <limits>

using namespace std;

#define NUM_POINTS 5
#define INF numeric_limits<int>::max()

// 点的名称
char points[NUM_POINTS] = {'E', 'A', 'B', 'C', 'D'};
// 点的value值
int values[NUM_POINTS] = {0, 20, 90, 70, 60};
// 距离矩阵，0表示两点之间没有直接相连的路
int graph[NUM_POINTS][NUM_POINTS] = {
  {0, 175, 200, 210, 600},
  {175, 0, 100, 300, 245},
  {200, 100, 0, 600, 300},
  {210, 300, 600, 0, 540},
  {600, 245, 300, 540, 0}
};

// 信息素矩阵
float pheromone[NUM_POINTS][NUM_POINTS] = {0};

// 参数
float alpha = 1.0; // 信息素重要性
float beta = 2.0;  // 启发式因子重要性
float evaporation = 0.5; // 信息素蒸发率
float Q = 1.0;     // 信息素强度
int numAnts = 5;
int numIterations = 100;

// Dijkstra算法计算从起点到所有点的最短距离
vector<int> dijkstra(int start) {
    vector<int> dist(NUM_POINTS, INF);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        int u = pq.top().second;
        int d = pq.top().first;
        pq.pop();

        if (d > dist[u]) continue;

        for (int v = 0; v < NUM_POINTS; ++v) {
            if (graph[u][v] && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                pq.push({dist[v], v});
            }
        }
    }

    return dist;
}

// 蚁群算法选择下一个点
int selectNextPoint(int current, const vector<bool>& visited, const vector<int>& dijkstraDist) {
    vector<float> probabilities(NUM_POINTS, 0);
    float sum = 0.0;

    for (int i = 0; i < NUM_POINTS; ++i) {
        if (!visited[i] && values[i] >= 70 && graph[current][i] != 0) {
            probabilities[i] = pow(pheromone[current][i], alpha) * pow(1.0 / (dijkstraDist[i] + 1), beta);
            sum += probabilities[i];
        }
    }

    if (sum == 0) return -1;

    for (int i = 0; i < NUM_POINTS; ++i) {
        if (!visited[i] && values[i] >= 70 && graph[current][i] != 0) {
            probabilities[i] /= sum;
        }
    }

    float r = static_cast<float>(rand()) / RAND_MAX;
    for (int i = 0; i < NUM_POINTS; ++i) {
        if (!visited[i] && values[i] >= 70 && graph[current][i] != 0) {
            r -= probabilities[i];
            if (r <= 0) return i;
        }
    }

    return -1;
}

void initializePheromone() {
    for (int i = 0; i < NUM_POINTS; ++i) {
        for (int j = 0; j < NUM_POINTS; ++j) {
            if (graph[i][j] != 0) {
                pheromone[i][j] = 1.0;
            } else {
                pheromone[i][j] = 0.0;
            }
        }
    }
}

void printPath(const vector<int>& path) {
    cout << "Optimal path: E -> ";
    for (size_t i = 1; i < path.size(); ++i) {
        cout << points[path[i]] << " -> ";
    }
    cout << "End" << endl;
}

int main() {
	for ( int myint = 1 ; myint <= 25 ; myint++ )
	{ 
    srand(time(0));

    // 使用Dijkstra算法计算从E点到所有点的最短距离
    vector<int> dijkstraDist = dijkstra(0);

    // 使用蚁群算法进行路径规划
    initializePheromone();

    for (int iteration = 0; iteration < numIterations; ++iteration) {
        for (int ant = 0; ant < numAnts; ++ant) {
            vector<int> path;
            vector<bool> visited(NUM_POINTS, false);
            int current = 0; // E点为起点
            visited[current] = true;
            path.push_back(current);

            while (true) {
                int next = selectNextPoint(current, visited, dijkstraDist);
                if (next == -1) break;
                visited[next] = true;
                path.push_back(next);
                current = next;
            }

            // 更新信息素
            for (size_t i = 0; i < path.size() - 1; ++i) {
                pheromone[path[i]][path[i + 1]] += Q / graph[path[i]][path[i + 1]];
            }
        }

        // 信息素蒸发
        for (int i = 0; i < NUM_POINTS; ++i) {
            for (int j = 0; j < NUM_POINTS; ++j) {
                pheromone[i][j] *= (1 - evaporation);
            }
        }
    }

    // 输出结果
    vector<int> bestPath;
    vector<bool> visited(NUM_POINTS, false);
    int current = 0; // E点为起点
    visited[current] = true;
    bestPath.push_back(current);

    while (true) {
        int next = selectNextPoint(current, visited, dijkstraDist);
        if (next == -1) break;
        visited[next] = true;
        bestPath.push_back(next);
        current = next;
    }

    printPath(bestPath);
	}
    return 0;
}


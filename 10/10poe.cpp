#include <bits/stdc++.h>
using namespace std;

// --- Function to read a CSV distance matrix ---
vector<vector<double>> readDistanceMatrix(const string &filename, vector<string> &points) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Cannot open file " << filename << endl;
        exit(1);
    }

    string line;
    getline(file, line); // header row
    stringstream ss(line);
    string temp;
    getline(ss, temp, ','); // skip first column (labels)
    while (getline(ss, temp, ',')) points.push_back(temp);

    int n = points.size();
    vector<vector<double>> dist(n, vector<double>(n, 0));

    int row = 0;
    while (getline(file, line) && row < n) {
        stringstream s(line);
        string rowName;
        getline(s, rowName, ','); // skip row label
        string cell;
        int col = 0;
        while (getline(s, cell, ',')) {
            if (!cell.empty())
                dist[row][col] = stod(cell);
            else
                dist[row][col] = 0;
            col++;
        }
        row++;
    }

    file.close();
    return dist;
}

// --- Helper: Find all neighbors of a point within eps distance ---
vector<int> findNeighbors(const vector<vector<double>> &dist, int p, double eps) {
    int n = dist.size();
    vector<int> neighbors;
    for (int i = 0; i < n; i++) {
        if (dist[p][i] <= eps)
            neighbors.push_back(i);
    }
    return neighbors;
}

// --- DBSCAN algorithm using distance matrix ---
void dbscan(const vector<vector<double>> &dist, double eps, int minPts, vector<int> &labels) {
    int n = dist.size();
    labels.assign(n, -1); // -1 = unvisited
    int clusterId = 0;

    for (int i = 0; i < n; i++) {
        if (labels[i] != -1) continue;

        vector<int> neigh = findNeighbors(dist, i, eps);
        if (neigh.size() < minPts) {
            labels[i] = 0; // mark as noise
            continue;
        }
        
        clusterId++;
        labels[i] = clusterId;
        queue<int> q;
        for (int nb : neigh) q.push(nb);

        while (!q.empty()) {
            int cur = q.front();
            q.pop();

            if (labels[cur] == 0) labels[cur] = clusterId;
            if (labels[cur] != -1) continue;

            labels[cur] = clusterId;

            vector<int> neigh2 = findNeighbors(dist, cur, eps);
            if (neigh2.size() >= minPts) {
                for (int nb : neigh2)
                    if (labels[nb] == -1 || labels[nb] == 0)
                        q.push(nb);
            }
        }
    }
}

// --- Main program ---
int main() {
    string filename;
    cout << "Enter CSV filename: ";
    cin >> filename;

    vector<string> points;
    vector<vector<double>> dist = readDistanceMatrix(filename, points);

    double eps;
    int minPts;
    cout << "Enter epsilon (radius): ";
    cin >> eps;
    cout << "Enter minimum points (MinPts): ";
    cin >> minPts;

    vector<int> labels;
    dbscan(dist, eps, minPts, labels);

    cout << "\nDBSCAN Clustering Result:\n";
    for (int i = 0; i < points.size(); i++) {
        if (labels[i] <= 0)
            cout << points[i] << " --> Noise\n";
        else
            cout << points[i] << " --> Cluster " << labels[i] << "\n";
    }

    return 0;
}

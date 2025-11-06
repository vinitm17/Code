#include <bits/stdc++.h>
using namespace std;

vector<vector<double>> readDistanceMatrix(const string &filename, vector<string> &points) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Cannot open file " << filename << endl;
        exit(1);
    }

    string line;
    getline(file, line); 
    stringstream ss(line);
    string temp;
    getline(ss, temp, '\t'); 
    while (getline(ss, temp, '\t')) points.push_back(temp);

    int n = points.size();
    vector<vector<double>> dist(n, vector<double>(n, 0));

    int row = 0;
    while (getline(file, line) && row < n) {
        stringstream s(line);
        string rowName;
        getline(s, rowName, '\t'); 
        string cell;
        int col = 0;
        while (getline(s, cell, '\t')) {
            double value;
            if (!cell.empty()) {
                value = stod(cell);
            } else {
                value = (row == col) ? 0 : 1e9; 
            }
            dist[row][col] = value;
            dist[col][row] = value; 
            col++;
        }
        row++;
    }

    file.close();
    return dist;
}

void dbscan(const vector<vector<double>> &dist, double eps, int minPts, vector<int> &labels) {
    int n = dist.size();
    labels.assign(n, -1);
    int clusterId = 0;

    auto findNeighbors = [&](int point) {
        vector<int> neighbors;
        for (int i = 0; i < n; i++) {
            if (dist[point][i] <= eps)
                neighbors.push_back(i);
        }
        return neighbors;
    };

    auto growCluster = [&](int startPoint, int cluster) {
        queue<int> q;
        q.push(startPoint);
        labels[startPoint] = cluster;

        while (!q.empty()) {
            int current = q.front(); q.pop();
            vector<int> neighbors = findNeighbors(current);

            if (neighbors.size() >= minPts) {
                for (int neighbor : neighbors) {
                    if (labels[neighbor] == -1) {  
                        labels[neighbor] = cluster;
                        q.push(neighbor);
                    }
                }
            }
        }
    };

    for (int i = 0; i < n; i++) {
        if (labels[i] != -1) continue; 

        vector<int> neighbors = findNeighbors(i);

        if (neighbors.size() < minPts) {
            labels[i] = -1;
        } else {
            clusterId++;
            growCluster(i, clusterId);
        }
    }
}

int main() {
    string filename;
    cout<<"Enter filename(with extension): ";
    cin>>filename;
   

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
        if (labels[i] == -1)
            cout << points[i] << " --> Noise\n";
        else
            cout << points[i] << " --> Cluster " << labels[i] << "\n";
    }

    return 0;
}

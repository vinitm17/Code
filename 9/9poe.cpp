#include <bits/stdc++.h>
using namespace std;

// Function to combine distances based on linkage choice
int combine(int d1, int d2, int choice) {
    if (choice == 1) return min(d1, d2);      // Single linkage
    if (choice == 2) return max(d1, d2);      // Complete linkage
    return (d1 + d2) / 2;                     // Average linkage
}

int main() {
    string filename = "data.csv";
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Cannot open file " << filename << endl;
        return 1;
    }

    // Read header (point names)
    string line;
    getline(file, line);
    stringstream ss(line);
    string temp;
    getline(ss, temp, ','); // skip first cell
    vector<string> points;
    while (getline(ss, temp, ',')) points.push_back(temp);

    int n = points.size();
    vector<vector<int>> dist(n, vector<int>(n, 0));

    // Read distance matrix
    for (int i = 0; i < n && getline(file, line); i++) {
        stringstream s(line);
        getline(s, temp, ','); // row label
        for (int j = 0; j < n; j++) {
            string val;
            getline(s, val, ',');
            if (!val.empty()) dist[i][j] = stoi(val);
        }
    }
    file.close();

    cout << "Select linkage method:\n";
    cout << "1. Single linkage\n";
    cout << "2. Complete linkage\n";
    cout << "3. Average linkage\n";
    int choice;
    cin >> choice;

    vector<string> clusters = points;

    // Perform hierarchical clustering
    while (clusters.size() > 1) {
        int minDist = INT_MAX;
        int a = -1, b = -1;

        // Find closest pair
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (dist[i][j] < minDist && dist[i][j] != 0) {
                    minDist = dist[i][j];
                    a = i; b = j;
                }
            }
        }

        if (a == -1 || b == -1) break;

        cout << "Merging clusters: " << clusters[a]
             << " & " << clusters[b]
             << "  (Distance = " << minDist << ")\n";

        // Create new cluster name
        string newCluster = "(" + clusters[a] + "," + clusters[b] + ")";

        // Compute new distances
        vector<int> newDist;
        for (int i = 0; i < n; i++) {
            if (i == a || i == b) continue;
            int d = combine(dist[a][i], dist[b][i], choice);
            newDist.push_back(d);
        }

        // Remove old rows/columns
        vector<vector<int>> newMatrix;
        vector<string> newClusters;
        for (int i = 0; i < n; i++) {
            if (i == a || i == b) continue;
            vector<int> row;
            for (int j = 0; j < n; j++) {
                if (j == a || j == b) continue;
                row.push_back(dist[i][j]);
            }
            newMatrix.push_back(row);
            newClusters.push_back(clusters[i]);
        }

        // Add new cluster
        newClusters.push_back(newCluster);
        for (int i = 0; i < (int)newMatrix.size(); i++)
            newMatrix[i].push_back(newDist[i]);
        newDist.push_back(0);
        newMatrix.push_back(newDist);

        dist = newMatrix;
        clusters = newClusters;
        n = clusters.size();
    }

    cout << "\nFinal cluster: " << clusters[0] << endl;
    cout << "Clustering complete.\n";
    return 0;
}

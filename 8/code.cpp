#include <bits/stdc++.h>
using namespace std;

struct Point {
    string label;
    vector<double> coords;
    int cluster;
};

double euclideanDistance( vector<double>& a,  vector<double>& b) {
    double sum = 0.0;
    for (int i = 0; i < a.size(); i++)
        sum += pow(a[i] - b[i], 2);
    return sqrt(sum);
}

vector<double> computeCentroid( vector<Point>& points, int cluster_id, int dim) {
    vector<double> centroid(dim, 0.0);
    int count = 0;

    for (auto p : points) {
        if (p.cluster == cluster_id) {
            for (int i = 0; i < dim; i++)
                centroid[i] += p.coords[i];
            count++;
        }
    }

    if (count > 0)
        for (int i = 0; i < dim; i++)
            centroid[i] /= count;

    return centroid;
}

int main() {
    ifstream file("data.csv");
    if (!file.is_open()) {
        cout << "Error: Cannot open data.csv\n";
        return 1;
    }

    string line;
    getline(file, line); 
    vector<Point> points;

    while (getline(file, line)) {
        stringstream ss(line);
        string label, value;
        getline(ss, label, ',');
        vector<double> coords;

        while (getline(ss, value, ',')) {
            coords.push_back(stod(value));
        }
        points.push_back({label, coords, -1});
    }
    file.close();

    int n = points.size();
    int dim = points[0].coords.size();

    int k;
    cout << "Enter number of clusters (k): ";
    cin >> k;

    vector<vector<double>> centroids;
    for (int i = 0; i < k; i++)
        centroids.push_back(points[i].coords);

    bool changed = true;
    int iteration = 0;

    while (changed) {
        changed = false;
        iteration++;

        for (auto p : points) {
            double minDist = 1e18;
            int bestCluster = -1;
            for (int i = 0; i < k; i++) {
                double dist = euclideanDistance(p.coords, centroids[i]);
                if (dist < minDist) {
                    minDist = dist;
                    bestCluster = i;
                }
            }
            if (p.cluster != bestCluster) {
                p.cluster = bestCluster;
                changed = true;
            }
        }

        for (int i = 0; i < k; i++)
            centroids[i] = computeCentroid(points, i, dim);

        cout << "\nIteration " << iteration << " Centroids:\n";
        for (int i = 0; i < k; i++) {
            cout << "C" << i + 1 << ": (";
            for (int j = 0; j < dim; j++) {
                cout << centroids[i][j];
                if (j < dim - 1) cout << ", ";
            }
            cout << ")\n";
        }
    }

    cout << "\nFinal Cluster Assignments:\n";
    for (auto& p : points) {
        cout << p.label << " (";
        for (int i = 0; i < dim; i++) {
            cout << p.coords[i];
            if (i < dim - 1) cout << ", ";
        }
        cout << ") --> Cluster " << p.cluster + 1 << "\n";
    }

    return 0;
}

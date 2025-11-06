#include <bits/stdc++.h>
using namespace std;

int computeNewDistance(int choice, int d1, int d2) {
    switch (choice) {
        case 1: return min(d1, d2);       
        case 2: return max(d1, d2);       
        case 3: return (d1 + d2) / 2;     
        default: return min(d1, d2);
    }
}

string agglomerative(const string& input, int choice, ofstream &logFile, int &op) {
    ifstream file(input);
    if (!file.is_open()) {
        cerr << "Error: Could not open file: " << input << endl;
        exit(1);
    }

    string line, temp;
    getline(file, line);  
    stringstream st(line);
    getline(st, temp, '\t');  
    vector<string> points;
    while (getline(st, temp, '\t')) if (!temp.empty()) points.push_back(temp);
    int n = points.size();

    vector<vector<int>> dist(n, vector<int>(n, 0));
    int row = 0;

    while (getline(file, line) && row < n) {
        stringstream ss(line);
        string rowName;
        getline(ss, rowName, '\t');
        string cell;
        int col = 0;
        while (getline(ss, cell, '\t')) {
            if (!cell.empty()) {
                dist[row][col] = stoi(cell);
                dist[col][row] = dist[row][col];  
            }
            col++;
        }
        row++;
    }
    file.close();

    string c1, c2;
    int min_dist = INT_MAX, i1 = -1, i2 = -1;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (dist[i][j] > 0 && dist[i][j] < min_dist) {
                min_dist = dist[i][j];
                c1 = points[i];
                c2 = points[j];
                i1 = i;
                i2 = j;
            }
        }
    }

    cout << "Merging clusters: " << c1 << " and " << c2
         << " (Distance = " << min_dist << ")\n";

    logFile << c1 << " & " << c2 << " merged (distance " << min_dist << ")\n";

    string newCluster = (c1 < c2) ? c1 + c2 : c2 + c1;

    vector<string> newPoints;
    for (auto &p : points)
        if (p != c1 && p != c2) newPoints.push_back(p);
    newPoints.push_back(newCluster);
    int newN = newPoints.size();

    vector<vector<int>> newDist(newN, vector<int>(newN, 0));

    // Build new distance matrix
    for (int i = 0; i < newN; i++) {
        for (int j = 0; j < i; j++) {
            string pi = newPoints[i], pj = newPoints[j];
            int d = 0;

            if (pi == newCluster) {
                // distance(newCluster, pj)
                int idx1 = i1, idx2 = i2;
                int d1 = dist[idx1][find(points.begin(), points.end(), pj) - points.begin()];
                int d2 = dist[idx2][find(points.begin(), points.end(), pj) - points.begin()];
                d = computeNewDistance(choice, d1, d2);
            } else if (pj == newCluster) {
                int idx1 = i1, idx2 = i2;
                int d1 = dist[idx1][find(points.begin(), points.end(), pi) - points.begin()];
                int d2 = dist[idx2][find(points.begin(), points.end(), pi) - points.begin()];
                d = computeNewDistance(choice, d1, d2);
            } else {
                // copy old distance
                int idx1 = find(points.begin(), points.end(), pi) - points.begin();
                int idx2 = find(points.begin(), points.end(), pj) - points.begin();
                d = dist[idx1][idx2];
            }

            newDist[i][j] = newDist[j][i] = d;
        }
    }

    string output = "merge_" + to_string(op++) + ".csv";
    ofstream fout(output);
    if (!fout.is_open()) {
        cerr << " Error: Could not open output file: " << output << endl;
        exit(1);
    }

    fout << "\t";
    for (auto &p : newPoints) fout << p << "\t";
    fout << "\n";

    for (int i = 0; i < newN; i++) {
        fout << newPoints[i] << "\t";
        for (int j = 0; j < i; j++) fout << newDist[i][j] << "\t";
        fout << "0\n"; 
    }
    fout.close();

    return output;
}

int main() {
    string input = "data.csv";
    int choice;
    cout << "Select Linkage Method:\n";
    cout << "1. Single Linkage\n";
    cout << "2. Complete Linkage\n";
    cout << "3. Average Linkage\n";
    cout << "Enter choice: ";
    cin >> choice;

    if (choice < 1 || choice > 3) {
        cerr << " Invalid choice. Please enter 1, 2, or 3.\n";
        return 1;
    }

    ofstream logFile("a.csv", ios::out);
    int op = 1;

    ifstream fin(input);
    string header;
    getline(fin, header);
    fin.close();
    stringstream ss(header);
    string temp;
    int clusterCount = -1;
    while (getline(ss, temp, '\t')) clusterCount++;

    for (int i = 0; i < clusterCount - 2; i++) {
        input = agglomerative(input, choice, logFile, op);
    }

    logFile.close();
    cout << "\n Clustering complete. Check 'a.csv' for merge log and individual 'merge_x.csv' files.\n";
    return 0;
}

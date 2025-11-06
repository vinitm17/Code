#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> readCSV(const string &filename, vector<string> &headers) {
    vector<vector<int>> data;
    ifstream file(filename);
    string line;

    if (!file.is_open()) {
        cerr << "Error opening file!" << endl;
        exit(1);
    }

    if (getline(file, line)) {
        stringstream ss(line);
        string col;
        while (getline(ss, col, ',')) headers.push_back(col);
    }

    while (getline(file, line)) {
        stringstream ss(line);
        string cell;
        vector<int> row;
        while (getline(ss, cell, ',')) {
            row.push_back(stoi(cell));
        }
        data.push_back(row);
    }

    return data;
}

double correlation(const vector<int> &x, const vector<int> &y) {
    int n = x.size();
    double meanX=0 ;
    double meanY=0 ;
    for(int i=0;i<n;i++){
        meanX+=x[i];
        meanY+=y[i];
    }
    meanX = meanX/n;
    meanY = meanY/n;

    double numerator = 0, denomX = 0, denomY = 0;

    for (int i = 0; i < n; i++) {
        numerator += (x[i] - meanX) * (y[i] - meanY);
        denomX += (x[i] - meanX) * (x[i] - meanX);
        denomY += (y[i] - meanY) * (y[i] - meanY);
    }

    double denominator = sqrt(denomX * denomY);
    if (denominator == 0) return 0; 
    return numerator / denominator;
}

int main() {
    string filename = "data.csv";
    vector<string> headers;
    vector<vector<int>> data = readCSV(filename, headers);

    ofstream outFile("correlation.csv");
    outFile << "Attribute1,Attribute2,Correlation,Relation\n";

    int m = headers.size();
    for (int i = 0; i < m; i++) {
        for (int j = i + 1; j < m; j++) {
            vector<int> attr1, attr2;
            for (auto row : data) {
                attr1.push_back(row[i]);
                attr2.push_back(row[j]);
            }
            double corr = correlation(attr1, attr2);
            string relation = "no relation";
            if (corr > 0) relation = "+ve";
            else if (corr < 0) relation = "-ve";

            outFile << headers[i] << "," << headers[j] << "," 
                    << corr << "," << relation << "\n";
        }
    }

    outFile.close();
    cout << "Correlation results written to correlation.csv\n";
    return 0;
}

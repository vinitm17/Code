#include <bits/stdc++.h>
using namespace std;

// Utility: check if a string is numeric
bool isNumeric(const string &s) {
    if (s.empty()) return false;
    char* endptr = nullptr;
    strtod(s.c_str(), &endptr);
    return (*endptr == '\0');
}

void readCsv(string file, vector<string>& headers, vector<vector<double>>& data) {
    ifstream f(file);
    string line, cell;

    // Read header row
    getline(f, line);
    stringstream ssHeader(line);
    while (getline(ssHeader, cell, ',')) {
        headers.push_back(cell);
    }

    // Read data rows
    while (getline(f, line)) {
        stringstream ss(line);
        vector<double> row;
        while (getline(ss, cell, ',')) {
            if (isNumeric(cell)) {
                row.push_back(stod(cell));
            }
        }
        if (!row.empty()) data.push_back(row);
    }
    f.close();
}

void tWeight_dWeight(vector<vector<double>>& data, vector<vector<double>>& tweight, vector<vector<double>>& dweight) {
    int rows = data.size(), columns = data[0].size();

    // Calculate column sums
    vector<double> colSum(columns, 0);
    for (int j = 0; j < columns; j++) {
        for (int i = 0; i < rows; i++) {
            colSum[j] += data[i][j];
        }
    }

    // Calculate row sums
    vector<double> rowSum(rows, 0);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            rowSum[i] += data[i][j];
        }
    }

    // Calculate weights
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (colSum[j] != 0)
                tweight[i][j] = (data[i][j] / colSum[j]) * 100;
            else
                tweight[i][j] = 0;

            if (rowSum[i] != 0)
                dweight[i][j] = (data[i][j] / rowSum[i]) * 100;
            else
                dweight[i][j] = 0;
        }
    }
}

void writeCsv(string file, vector<string>& headers, vector<vector<double>>& data,
              vector<vector<double>>& tweight, vector<vector<double>>& dweight) {
    ofstream fout(file);

    int rows = data.size(), cols = data[0].size();

    fout << "Original Data,,,,,t-weight (%),,,,,d-weight (%)\n";

    // Write headers
    for (int j = 0; j < cols; j++) fout << headers[j] << ",";
    fout << ",";
    for (int j = 0; j < cols; j++) fout << headers[j] << ",";
    fout << ",";
    for (int j = 0; j < cols; j++) fout << headers[j] << ",";
    fout << "\n";

    // Write rows
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) fout << data[i][j] << ",";
        fout << ",";
        for (int j = 0; j < cols; j++) fout << fixed << setprecision(2) << tweight[i][j] << ",";
        fout << ",";
        for (int j = 0; j < cols; j++) fout << fixed << setprecision(2) << dweight[i][j] << ",";
        fout << "\n";
    }
    fout.close();
}

int main() {
    string filename;
    cout << "Enter CSV filename: ";
    cin >> filename;

    vector<string> headers;
    vector<vector<double>> data;

    readCsv(filename, headers, data);

    if (data.empty()) {
        cout << "No numeric data found in file.\n";
        return 0;
    }

    int rows = data.size(), columns = data[0].size();
    vector<vector<double>> tweight(rows, vector<double>(columns, 0));
    vector<vector<double>> dweight(rows, vector<double>(columns, 0));

    tWeight_dWeight(data, tweight, dweight);

    writeCsv("output.csv", headers, data, tweight, dweight);

    cout << "Processing complete. Results written to output.csv\n";
    return 0;
}

#include <bits/stdc++.h>
using namespace std;

vector<string> splitCSV(const string &line) {
    vector<string> result;
    string token;
    stringstream ss(line);
    while (getline(ss, token, ',')) {
        result.push_back(token);
    }
    return result;
}

int main() {
    string filename;
    cout << "Enter CSV filename: ";
    cin >> filename;

    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Cannot open file.\n";
        return 1;
    }

    string line;
    getline(file, line); // Read header line
    vector<string> headers = splitCSV(line);

    // Read data rows
    vector<string> categories;
    vector<vector<double>> data;

    while (getline(file, line)) {
        if (line.empty()) continue;
        vector<string> row = splitCSV(line);
        categories.push_back(row[0]);

        vector<double> values;
        for (size_t i = 1; i < row.size(); i++) {
            values.push_back(stod(row[i]));
        }
        data.push_back(values);
    }
    file.close();

    int rows = data.size();
    int cols = data[0].size();

    // Compute column totals
    vector<double> colTotal(cols, 0);
    for (int j = 0; j < cols; j++) {
        for (int i = 0; i < rows; i++) {
            colTotal[j] += data[i][j];
        }
    }

    // Compute row totals
    vector<double> rowTotal(rows, 0);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            rowTotal[i] += data[i][j];
        }
    }

    // Compute t-weight and d-weight
    vector<vector<double>> tweight(rows, vector<double>(cols, 0));
    vector<vector<double>> dweight(rows, vector<double>(cols, 0));

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (colTotal[j] != 0)
                tweight[i][j] = (data[i][j] / colTotal[j]) * 100;
            if (rowTotal[i] != 0)
                dweight[i][j] = (data[i][j] / rowTotal[i]) * 100;
        }
    }

    // Write results to CSV
    ofstream out("output.csv");
    out << "Category";
    for (auto &h : headers) if (h != headers[0]) out << "," << h;
    for (auto &h : headers) if (h != headers[0]) out << "," << h << " (t-weight %)";
    for (auto &h : headers) if (h != headers[0]) out << "," << h << " (d-weight %)";
    out << "\n";

    for (int i = 0; i < rows; i++) {
        out << categories[i];
        for (int j = 0; j < cols; j++) out << "," << data[i][j];
        for (int j = 0; j < cols; j++) out << "," << tweight[i][j];
        for (int j = 0; j < cols; j++) out << "," << dweight[i][j];
        out << "\n";
    }

    out.close();
    cout << "Process complete. Output saved to output.csv\n";
    return 0;
}

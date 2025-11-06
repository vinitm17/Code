#include<bits/stdc++.h>
using namespace std;

// ----------- Utility Functions ------------
vector<string> split(const string& line, char delimiter) {
    vector<string> tokens;
    string token;
    istringstream stream(line);
    while (getline(stream, token, delimiter)) tokens.push_back(token);
    return tokens;
}

double decimalScaling(double x, int j) {
    return x / pow(10.0, j);
}

double zScore(double x, double mean, double stddev) {
    if (stddev == 0) return 0.0;
    return (x - mean) / stddev;
}

double minMax(double x, double minF, double maxF, double newMinF, double newMaxF) {
    if (maxF == minF) return newMinF;
    return ((x - minF) / (maxF - minF)) * (newMaxF - newMinF) + newMinF;
}

// ----------- Main Program ------------
int main() {
    string filename;
    cout << "Enter input CSV file name: ";
    cin >> filename;

    ifstream fin(filename);
    if (!fin.is_open()) {
        cerr << "Error: Could not open " << filename << endl;
        return 1;
    }

    string header;
    string temp;
    getline(fin, header);
    stringstream ss(header);
    vector<string>headers;
    while(getline(ss,temp,',')){
        headers.push_back(temp);
    }
    // Map header name → index
    map<string, int> colIndex;
    for (int i = 0; i < headers.size(); ++i)
        colIndex[headers[i]] = i;

    cout << "\nAvailable Columns:\n";
    for (auto h : headers)
        cout << " - " << h << endl;

    string columnName;
    cout << "\nEnter column name to normalize: ";
    cin >> columnName;

    if (colIndex.find(columnName) == colIndex.end()) {
        cerr << "Invalid column name.\n";
        return 1;
    }

    int targetCol = colIndex[columnName];
    vector<vector<string>> data;
    string line;

    // Read CSV data into 2D matrix
    while (getline(fin, line)) {
        vector<string> row = split(line, ',');
        if (row.size() < headers.size())
            row.resize(headers.size(), "");
        data.push_back(row);
    }
    fin.close();

    // Extract numeric values
    vector<double> values;
    for (auto r : data) {
        try { values.push_back(stod(r[targetCol])); }
        catch (...) { cout<<"No numeric values"<<endl; }
    }

    if (values.empty()) {
        cerr << "No numeric data in selected column.\n";
        return 1;
    }

    // Compute statistics
    double minVal = INT_MAX;
    double maxVal = INT_MIN;
    double sum = 0;
    for (double v : values) {
        minVal = min(minVal, v);
        maxVal = max(maxVal, v);
        sum += v;
    }
    double mean = sum / values.size();
    double stddev = 0;
    for (double v : values) stddev += (v - mean) * (v - mean);
    stddev = sqrt(stddev / values.size());

    double maxAbs = 0;
    for (double v : values) maxAbs = max(maxAbs, fabs(v));
    int j = 0;
    while (maxAbs / pow(10, j) >= 1) j++;

    // Ask user for normalization method
    cout << "\nSelect normalization method (DecimalScaling / ZScore / MinMax): ";
    string method;
    cin >> method;

    double newMin = 0, newMax = 1;
    if (method == "MinMax") {
        cout << "Enter new minimum value: ";
        cin >> newMin;
        cout << "Enter new maximum value: ";
        cin >> newMax;
    }

    // Prepare output file
    string outFile = "Normalizd_" + columnName + "_" + method + ".csv";
    ofstream fout(outFile);
    fout << columnName << "_Normalized\n";

    for (auto r : data) {
        try {
            double x = stod(r[targetCol]);
            double norm = 0.0;
            if (method == "DecimalScaling") norm = decimalScaling(x, j);
            else if (method == "ZScore") norm = zScore(x, mean, stddev);
            else if (method == "MinMax") norm = minMax(x, minVal, maxVal, newMin, newMax);
            else { cerr << "Invalid method!\n"; return 1; }

            fout << norm << "\n";
        } catch (...) {
            fout << r[targetCol] << "\n";
        }
    }
    fout.close();

    cout << "\nNormalization complete.\nOutput file: " << outFile << endl;
    return 0;
}

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <cmath>
#include <limits>
#include <iomanip>
using namespace std;

vector<string> split(const string& line, char delimiter) {
    vector<string> tokens;
    string token;
    istringstream stream(line);
    while (getline(stream, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

double decimalScaling(double x, int j) {
    return x / pow(10.0, j);
}

double zScore(double x, double mean, double stddev) {
    if (stddev == 0.0) return 0.0; 
    return (x - mean) / stddev;
}

double minMax(double x, double minF, double maxF, double newMinF, double newMaxF) {
    if (maxF == minF) return newMinF; 
    return ((x - minF) / (maxF - minF)) * (newMaxF - newMinF) + newMinF;
}

string sanitizeFileName(const string &s) {
    string out;
    for (char c : s) {
        if (isalnum((unsigned char)c) || c == '_' || c == '.' ) out.push_back(c);
        else out.push_back('_');
    }
    return out;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string inputFile;
    cout << "Enter input CSV file name :  " << flush;
    cin >> inputFile;

    ifstream fin(inputFile);
    if (!fin.is_open()) {
        cerr << "Error: Could not open input file '" << inputFile << "'.\n";
        return 1;
    }

    string headerLine;
    if (!getline(fin, headerLine)) {
        cerr << "Error: Empty file or unable to read header.\n";
        return 1;
    }

    vector<string> headers = split(headerLine, ',');
    int numCols = (int)headers.size();
    if (numCols == 0) {
        cerr << "No columns found in header.\n";
        return 1;
    }

    cout << "\nColumns in file:\n";
    for (int i = 0; i < numCols; ++i) {
        cout << i << ": " << headers[i] << "\n";
    }

    int colIndex;
    cout << "\nEnter column index to normalize: " << flush;
    cin >> colIndex;
    if (colIndex < 0 || colIndex >= numCols) {
        cerr << "Invalid column index!\n";
        return 1;
    }

    vector<vector<string>> dataRows;
    string line;
    while (getline(fin, line)) {
        vector<string> row = split(line, ',');
        if ((int)row.size() < numCols) row.resize(numCols, "");
        dataRows.push_back(row);
    }
    fin.close();

    if (dataRows.empty()) {
        cerr << "No data rows found in file.\n";
        return 1;
    }

    vector<double> numericValues;
    for (const auto &r : dataRows) {
        try {
            double v = stod(r[colIndex]);
            numericValues.push_back(v);
        } catch (...) {
        }
    }

    if (numericValues.empty()) {
        cerr << "Selected column appears non-numeric or has no numeric entries.\n";
        return 1;
    }

    cout << "\nSelect normalization method:\n"
         << "1. Decimal Scaling\n"
         << "2. Z-Score Normalization\n"
         << "3. Min-Max Normalization\n"
         << "Choice: " << flush;
    int choice;
    cin >> choice;

    double newMin = 0.0, newMax = 1.0;
    if (choice == 3) {
        cout << "Enter new minimum value (e.g., 0): " << flush;
        cin >> newMin;
        cout << "Enter new maximum value (e.g., 1): " << flush;
        cin >> newMax;
    }

    double minVal = numeric_limits<double>::max();
    double maxVal = numeric_limits<double>::lowest();
    double sum = 0.0;
    for (double v : numericValues) {
        if (v < minVal) minVal = v;
        if (v > maxVal) maxVal = v;
        sum += v;
    }
    double mean = sum / numericValues.size();
    double stddev = 0.0;
    for (double v : numericValues) stddev += (v - mean) * (v - mean);
    stddev = sqrt(stddev / numericValues.size());

    double maxAbs = 0.0;
    for (double v : numericValues) if (fabs(v) > maxAbs) maxAbs = fabs(v);
    int scaleFactorJ = 0;
    while (maxAbs / pow(10.0, scaleFactorJ) >= 1.0) ++scaleFactorJ;

    string methodName;
    if (choice == 1) methodName = "DecimalScaling";
    else if (choice == 2) methodName = "ZScore";
    else if (choice == 3) methodName = "MinMax";
    else {
        cerr << "Invalid normalization choice.\n";
        return 1;
    }

    string baseColName = headers[colIndex].empty() ? ("col" + to_string(colIndex)) : headers[colIndex];
    string outFile = "Normalized_" + sanitizeFileName(baseColName) + "_" + methodName + ".csv";

    ofstream fout(outFile);
    if (!fout.is_open()) {
        cerr << "Error: Could not create output file '" << outFile << "'.\n";
        return 1;
    }

    fout << baseColName << "\n";
    fout << fixed << setprecision(6);

    for (const auto &r : dataRows) {
        string cell = r[colIndex];
        try {
            double v = stod(cell);
            double normVal = v;
            if (choice == 1) normVal = decimalScaling(v, scaleFactorJ);
            else if (choice == 2) normVal = zScore(v, mean, stddev);
            else if (choice == 3) normVal = minMax(v, minVal, maxVal, newMin, newMax);
            fout << normVal << "\n";
        } catch (...) {
            fout << cell << "\n"; 
        }
    }

    fout.close();
    cout << "\n Done. Normalized column written to '" << outFile << "'.\n";
    return 0;
}

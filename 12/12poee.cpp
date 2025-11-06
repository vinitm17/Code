#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <map>
using namespace std;

int main() {
    ifstream file("data.csv");
    if (!file.is_open()) {
        cout << "Error: Cannot open file!" << endl;
        return 1;
    }

    vector<vector<string>> data;
    string line;

    // Read header
    getline(file, line);
    stringstream header(line);
    vector<string> attributes;
    string col;
    while (getline(header, col, ',')) {
        attributes.push_back(col);
    }

    // Read data rows
    while (getline(file, line)) {
        stringstream ss(line);
        string value;
        vector<string> row;
        while (getline(ss, value, ',')) {
            row.push_back(value);
        }
        if (!row.empty())
            data.push_back(row);
    }
    file.close();

    int n = data.size();
    int m = attributes.size();
    cout << "\nDataset loaded with " << n << " records and " << m << " columns.\n";

    // Identify the two class labels automatically
    string class1 = data[0][m - 1], class2 = "";
    for (auto &row : data) {
        if (row[m - 1] != class1) {
            class2 = row[m - 1];
            break;
        }
    }

    if (class2 == "") {
        cout << "Error: Only one class found in data!" << endl;
        return 1;
    }

    cout << "\nDetected Classes: " << class1 << " and " << class2 << endl;

    // Count occurrences
    double count1 = 0.0, count2 = 0.0;
    for (auto &row : data) {
        if (row[m - 1] == class1) count1++;
        else if (row[m - 1] == class2) count2++;
    }

    double pClass1 = count1 / n;
    double pClass2 = count2 / n;

    cout << "\nPrior probabilities:\n";
    cout << "P(" << class1 << ") = " << pClass1 << endl;
    cout << "P(" << class2 << ") = " << pClass2 << endl;

    // Take new test record
    vector<string> prob;
    cout << "\nEnter new record values:\n";
    for (int j = 0; j < m - 1; j++) {
        cout << attributes[j] << ": ";
        string val;
        cin >> val;
        prob.push_back(val);
    }

    // Calculate conditional probabilities
    vector<double> p1, p2;
    for (int i = 0; i < m - 1; i++) {
        double c1 = 0, c2 = 0;

        for (auto &row : data) {
            if (row[i] == prob[i] && row[m - 1] == class1)
                c1++;
            if (row[i] == prob[i] && row[m - 1] == class2)
                c2++;
        }

        double cond1 = c1 / count1;
        double cond2 = c2 / count2;

        cout << "\nP(" << attributes[i] << "=" << prob[i] << "|" << class1 << ") = " << cond1;
        cout << "\nP(" << attributes[i] << "=" << prob[i] << "|" << class2 << ") = " << cond2 << endl;

        p1.push_back(cond1);
        p2.push_back(cond2);
    }

    // Multiply to get posterior probabilities
    double final1 = pClass1, final2 = pClass2;
    for (int i = 0; i < p1.size(); i++) {
        final1 *= p1[i];
        final2 *= p2[i];
    }

    cout << "\nFinal P(" << class1 << "|X) = " << final1 << endl;
    cout << "Final P(" << class2 << "|X) = " << final2 << endl;

    cout << "\nPrediction: ";
    if (final1 > final2)
        cout << class1 << endl;
    else
        cout << class2 << endl;

    return 0;
}

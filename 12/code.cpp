#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
using namespace std;

int main() {
    ifstream file("data.csv");
    if (!file.is_open()) {
        cout << "Error: Cannot open file!" << endl;
        return 1;
    }

    vector<vector<string>> data;
    string line;

    getline(file, line); // skip header if present

    while (getline(file, line)) {
        stringstream ss(line);
        string value;
        vector<string> row;

        while (getline(ss, value, ',')) {
            row.push_back(value);
        }
        data.push_back(row);
    }
    file.close();

    int n = data.size();

    // Display data
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < data[i].size(); j++) {
            cout << data[i][j] << " ";
        }
        cout << endl;
    }

    // --- Take user input ---
    vector<string> prob;
    for (int j = 0; j < data[0].size() - 1; j++) {
        cout << data[0][j] << ": ";
        string p;
        cin >> p;
        prob.push_back(p);
    }

    // --- Prior probabilities ---
    double countYes = 0.0, countNo = 0.0;
    for (int j = 0; j < n; j++) {
        if (data[j][data[0].size() - 1] == "Yes") countYes++;
        else if (data[j][data[0].size() - 1] == "No") countNo++;
    }

    cout << "\nP(Yes) = " << countYes / n << endl;
    cout << "P(No) = " << countNo / n << endl;

    // --- Conditional probabilities ---
    vector<double> pYes, pNo;
    for (int i = 0; i < prob.size(); i++) {
        double countY = 0.0, countN = 0.0;

        for (int j = 0; j < n; j++) {
            if (data[j][i] == prob[i] && data[j][data[0].size() - 1] == "Yes")
                countY++;
            if (data[j][i] == prob[i] && data[j][data[0].size() - 1] == "No")
                countN++;
        }

        double pY = countY / countYes;
        double pN = countN / countNo;

        cout << "P(" << data[0][i] << "=" << prob[i] << "|Yes) = " << pY << endl;
        cout << "P(" << data[0][i] << "=" << prob[i] << "|No) = " << pN << endl;

        pYes.push_back(pY);
        pNo.push_back(pN);
    }

    // --- Final probability computation ---
    double finalYes = 1.0;
    for (int i = 0; i < pYes.size(); i++)
        finalYes *= pYes[i];
    finalYes *= (countYes / n);

    double finalNo = 1.0;
    for (int i = 0; i < pNo.size(); i++)
        finalNo *= pNo[i];
    finalNo *= (countNo / n);

    cout << "\nFinal P(Yes|X) = " << finalYes << endl;
    cout << "Final P(No|X) = " << finalNo << endl;

    cout << "\nPrediction: ";
    if (finalYes > finalNo)
        cout << "YES " << endl;
    else
        cout << "NO " << endl;

    return 0;
}
#include<bits/stdc++.h>
using namespace std;

int main() {
   

    string filename;
    cout << "Enter CSV file name (with extension): ";
    cin >> filename;
     ifstream file(filename);

    if (!file.is_open()) {
        cout << "Error: Could not open file " << filename << endl;
        return 1;
    }

    vector<double> x, y;
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string xVal, yVal;

        if (getline(ss, xVal, ',') && getline(ss, yVal, ',')) {
            x.push_back(stod(xVal));
            y.push_back(stod(yVal));
        }
    }

    file.close();

    int n = x.size();
    if (n == 0) {
        cout << "No valid data found in file." << endl;
        return 1;
    }

    double sumX = 0, sumY = 0, sumXY = 0, sumX2 = 0;

    for (int i = 0; i < n; i++) {
        sumX += x[i];
        sumY += y[i];
        sumXY += x[i] * y[i];
        sumX2 += x[i] * x[i];
    }

    double m = (n * sumXY - sumX * sumY) / (n * sumX2 - sumX * sumX);
    double c = (sumY * sumX2 - sumX * sumXY) / (n * sumX2 - sumX * sumX);

    cout << "Slope (m): " << m << endl;
    cout << "Intercept (c): " << c << endl;
    cout << "Linear Regression Equation: y = " << m << "x + " << c << endl;

    return 0;
}

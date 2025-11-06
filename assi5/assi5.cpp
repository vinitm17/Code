#include<bits/stdc++.h>
using namespace std;

// Function to calculate median in a subarray [start..end]
double median( vector<double>& data, int start, int end) {
    int length = end - start + 1;
    int mid = start + length / 2;

    if (length % 2 == 0) {
        return (data[mid - 1] + data[mid]) / 2.0;
    } else {
        return data[mid];
    }
}

int main() {

    string filename;
    cout << "Enter CSV file name (with extension): ";
    cin >> filename;

    vector<double> data;
    ifstream infile(filename);
    if (!infile) {
        cerr << "Error opening file " << filename << endl;
        return -1;
    }

    string line;
    while (getline(infile, line)) {
        stringstream ss(line);
        string cell;

        while (getline(ss, cell, ',')) {  // handle CSV (comma separated)
            try {
                double num = stod(cell);  // convert string to double
                data.push_back(num);
            } catch (...) {
                // skip non-numeric cells
            }
        }
    }
    infile.close();

    if (data.empty()) {
        cerr << "No numeric data found in file." << endl;
        return 1;
    }
    double mini=INT_MAX;
    double maxi=INT_MIN;
    cout << "DATA (as read): ";
    for (double val : data){ cout << val << " ";
        mini=min(mini,val);
        maxi = max(maxi,val);
    }
    cout << endl;

    // Sort data for quartile calculation
    sort(data.begin(), data.end());
    int n = data.size();

    double Q2 = median(data, 0, n - 1);
    double Q1, Q3;
    if (n % 2 == 0) {
        Q1 = median(data, 0, n / 2 - 1);
        Q3 = median(data, n / 2, n - 1);
    } else {
        Q1 = median(data, 0, n / 2 - 1);
        Q3 = median(data, n / 2 + 1, n - 1);
    }

    double IQR = Q3 - Q1;

    double lower_whisker = Q1 - 1.5 * IQR;
    double upper_whisker = Q3 + 1.5 * IQR;
    
    if(lower_whisker<mini)lower_whisker=mini;
    if(upper_whisker>maxi)upper_whisker=maxi;

    vector<double> outliers;
    for (double val : data) {
        if (val < lower_whisker || val > upper_whisker) {
            outliers.push_back(val);
        }
    }

    cout << "Sorted DATA: ";
    for (double val : data) cout << val << " ";
    cout << endl;

    cout << "Q1: " << Q1 << endl;
    cout << "Median (Q2): " << Q2 << endl;
    cout << "Q3: " << Q3 << endl;
    cout << "IQR: " << IQR << endl;

    cout << "Lower whisker: " << lower_whisker << endl;
    cout << "Upper whisker: " << upper_whisker << endl;

    if (!outliers.empty()) {
        cout << "Outliers: ";
        for (double val : outliers) cout << val << " ";
        cout << endl;
    } else {
        cout << "No outliers detected." << endl;
    }

    return 0;
}

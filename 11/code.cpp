#include <bits/stdc++.h>
using namespace std;

vector<string> splitCSVLine(const string &line) {
    vector<string> result;
    string token;
    stringstream ss(line);
    while (getline(ss, token, ',')) {
        token.erase(remove_if(token.begin(), token.end(), ::isspace), token.end());
        result.push_back(token);
    }
    return result;
}

double entropy(const vector<string> &classes) {
    unordered_map<string, int> freq;
    for (size_t i = 0; i < classes.size(); i++)
        freq[classes[i]]++;

    double total = (double)classes.size();
    double ent = 0.0;

    for (auto it = freq.begin(); it != freq.end(); ++it) {
        double p = it->second / total;
        ent -= p * log2(p);
    }
    return ent;
}

double gini(const vector<string> &classes) {
    unordered_map<string, int> freq;
    for (size_t i = 0; i < classes.size(); i++)
        freq[classes[i]]++;

    double total = (double)classes.size();
    double g = 1.0;

    for (auto it = freq.begin(); it != freq.end(); ++it) {
        double p = it->second / total;
        g -= p * p;
    }
    return g;
}

void computeGains(const vector<vector<string>> &data, const vector<string> &headers, int attrIndex) {
    int n = data.size();
    int targetIndex = headers.size() - 1;
    vector<string> targetClasses;
    for (size_t i = 0; i < data.size(); i++)
        targetClasses.push_back(data[i][targetIndex]);

    double parentEntropy = entropy(targetClasses);
    double parentGini = gini(targetClasses);

    unordered_map<string, vector<string>> subsets;
    for (size_t i = 0; i < data.size(); i++)
        subsets[data[i][attrIndex]].push_back(data[i][targetIndex]);

    double weightedEntropy = 0.0, weightedGini = 0.0;
    for (auto it = subsets.begin(); it != subsets.end(); ++it) {
        double weight = (double)it->second.size() / n;
        weightedEntropy += weight * entropy(it->second);
        weightedGini += weight * gini(it->second);
    }

    double infoGain = parentEntropy - weightedEntropy;
    double giniGain = parentGini - weightedGini;

    cout << "\nAttribute Selected: " << headers[attrIndex] << "\n";
    cout << "----------------------------------------------------\n";
    cout << "Parent Entropy: " << parentEntropy << "\n";
    cout << "Parent Gini Index: " << parentGini << "\n\n";

    cout << "Subset Details:\n";
    for (auto it = subsets.begin(); it != subsets.end(); ++it) {
        cout << "  Value = " << it->first
             << " | Count = " << it->second.size()
             << " | Entropy = " << entropy(it->second)
             << " | Gini = " << gini(it->second)
             << "\n";
    }

    cout << "\nWeighted Entropy: " << weightedEntropy << "\n";
    cout << "Weighted Gini: " << weightedGini << "\n";
    cout << "Information Gain: " << infoGain << "\n";
    cout << "Gini Gain: " << giniGain << "\n";
}

int main() {
    string filename;
    cout << "Enter CSV file name (with extension): ";
    cin >> filename;

    ifstream file(filename.c_str());
    if (!file.is_open()) {
        cerr << "Could not open file.\n";
        return 1;
    }

    string line;
    getline(file, line);
    vector<string> headers = splitCSVLine(line);
    vector<vector<string>> data;

    while (getline(file, line)) {
        if (line.empty()) continue;
        data.push_back(splitCSVLine(line));
    }

    cout << "\nAttributes available:\n";
    for (size_t i = 0; i < headers.size() - 1; ++i)
        cout << i + 1 << ") " << headers[i] << "\n";

    int choice;
    cout << "\nEnter the number of the attribute to analyze: ";
    cin >> choice;
    choice--; 

    if (choice < 0 || choice >= (int)headers.size() - 1) {
        cerr << " Invalid attribute choice.\n";
        return 1;
    }

    computeGains(data, headers, choice);
    return 0;
}

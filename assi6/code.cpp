
#include <bits/stdc++.h>
using namespace std;

struct Itemset {
    set<int> items;
    double support;
};

vector<vector<int>> readCSV(string filename, vector<string> &headers) {
    vector<vector<int>> transactions;
    ifstream file(filename);
    string line;

    if (!file.is_open()) {
        cerr << "Error opening file!" << endl;
        exit(1);
    }

    if (getline(file, line)) {
        stringstream ss(line);
        string col;
        while (getline(ss, col, ',')) {
            headers.push_back(col);
        }
    }

    while (getline(file, line)) {
        stringstream ss(line);
        string cell;
        vector<int> row;
        int colIndex = 0;
        while (getline(ss, cell, ',')) {
            if (colIndex > 0) { 
                row.push_back(stoi(cell));
            }
            colIndex++;
        }
        transactions.push_back(row);
    }

    return transactions;
}

vector<set<int>> generateCandidates(vector<set<int>> prevFrequent, int k) {
    vector<set<int>> candidates;
    int n = prevFrequent.size();

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            set<int> u;
            set_union(prevFrequent[i].begin(), prevFrequent[i].end(),
                      prevFrequent[j].begin(), prevFrequent[j].end(),
                      inserter(u, u.begin()));

            if (u.size() == k) {
                candidates.push_back(u);
            }
        }
    }

    sort(candidates.begin(), candidates.end());
    candidates.erase(unique(candidates.begin(), candidates.end()), candidates.end());
    return candidates;
}

vector<Itemset> countSupport(vector<set<int>> candidates, vector<vector<int>> &transactions, double minSupport) {
    vector<Itemset> frequent;
    int totalTrans = transactions.size();

    for (auto &cand : candidates) {
        int count = 0;
        for (auto &t : transactions) {
            bool contains = true;
            for (auto item : cand) {
                if (t[item] == 0) {
                    contains = false;
                    break;
                }
            }
            if (contains) count++;
        }
        double support = (double)count / totalTrans;
        if (support >= minSupport) {
            frequent.push_back({cand, support});
        }
    }

    return frequent;
}

int main() {
    vector<string> headers;
    vector<vector<int>> transactions = readCSV("data.csv", headers);

    double minSupport;
    cout << "Enter minimum support (0-1): ";
    cin >> minSupport;

    vector<set<int>> prevFrequent;

    ofstream outFile("frequent_itemsets.csv");
    outFile << "Itemset,Support\n";

    vector<set<int>> oneItemsets;
    for (int i = 0; i < (int)headers.size() - 1; i++) { 
        set<int> s;
        s.insert(i);
        oneItemsets.push_back(s);
    }

    vector<Itemset> L = countSupport(oneItemsets, transactions, minSupport);
    int k = 2;

    while (!L.empty()) {
        for (auto &it : L) {
            stringstream itemStr;
            itemStr << "{";
            for (auto idx = it.items.begin(); idx != it.items.end(); ++idx) {
                itemStr << headers[*idx + 1];
                if (next(idx) != it.items.end()) itemStr << " ";
            }
            itemStr << "}";

            outFile << itemStr.str() << "," << it.support << "\n";
        }

        prevFrequent.clear();
        for (auto &it : L) prevFrequent.push_back(it.items);
        vector<set<int>> candidates = generateCandidates(prevFrequent, k);
        L = countSupport(candidates, transactions, minSupport);
        k++;
    }

    outFile.close();
    cout << "Frequent itemsets written to frequent_itemsets.csv\n";
    return 0;
}


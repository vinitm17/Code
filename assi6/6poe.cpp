#include <bits/stdc++.h>
using namespace std;

struct Itemset {
    set<string> items;
    double support;
};

// Read CSV of form: TID, item1, item2, item3 ...
vector<set<string>> readCSV(const string &filename) {
    vector<set<string>> transactions;
    ifstream file(filename);
    string line;

    if (!file.is_open()) {
        cerr << "Error: Cannot open file!" << endl;
        exit(1);
    }

    while (getline(file, line)) {
        stringstream ss(line);
        string cell;
        set<string> transaction;
        bool first = true;

        while (getline(ss, cell, ',')) {
            if (first) { 
                first = false;
                continue;
            }
            if (!cell.empty())
                transaction.insert(cell);
        }

        if (!transaction.empty())
            transactions.push_back(transaction);
    }

    return transactions;
}

// Generate candidate itemsets of size k
vector<set<string>> generateCandidates(const vector<set<string>> &prevFrequent, int k) {
    vector<set<string>> candidates;
    int n = prevFrequent.size();

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            set<string> u;
            set_union(prevFrequent[i].begin(), prevFrequent[i].end(),
                      prevFrequent[j].begin(), prevFrequent[j].end(),
                      inserter(u, u.begin()));

            if ((int)u.size() == k)
                candidates.push_back(u);
        }
    }

    sort(candidates.begin(), candidates.end());
    candidates.erase(unique(candidates.begin(), candidates.end()), candidates.end());
    return candidates;
}

// Count support for each candidate
vector<Itemset> countSupport(const vector<set<string>> &candidates,
                             const vector<set<string>> &transactions,
                             double minSupport) {
    vector<Itemset> frequent;
    int totalTrans = transactions.size();

    for (const auto &cand : candidates) {
        int count = 0;
        for (const auto &t : transactions) {
            bool contains = includes(t.begin(), t.end(), cand.begin(), cand.end());
            if (contains)
                count++;
        }
        double support = (double)count / totalTrans;
        if (support >= minSupport) {
            frequent.push_back({cand, support});
        }
    }

    return frequent;
}

// Generate all non-empty proper subsets of an itemset
vector<set<string>> generateSubsets(const set<string> &itemset) {
    vector<string> items(itemset.begin(), itemset.end());
    int n = items.size();
    vector<set<string>> subsets;

    // generate all combinations except empty set and full set
    for (int mask = 1; mask < (1 << n) - 1; mask++) {
        set<string> subset;
        for (int i = 0; i < n; i++) {
            if (mask & (1 << i))
                subset.insert(items[i]);
        }
        subsets.push_back(subset);
    }
    return subsets;
}

int main() {
    string filename = "trans.csv";
    vector<set<string>> transactions = readCSV(filename);

    double minSupport, minConfidence;
    cout << "Enter minimum support (0-1): ";
    cin >> minSupport;
    cout << "Enter minimum confidence (0-1): ";
    cin >> minConfidence;

    // Generate 1-itemsets
    set<string> allItems;
    for (auto &t : transactions)
        allItems.insert(t.begin(), t.end());

    vector<set<string>> oneItemsets;
    for (auto &item : allItems)
        oneItemsets.push_back({item});

    // map to store support of each frequent itemset (for later rule generation)
    map<set<string>, double> supportMap;

    vector<Itemset> L = countSupport(oneItemsets, transactions, minSupport);
    int k = 2;

    ofstream outFreq("frequent_itemsets.csv");
    outFreq << "Itemset,Support\n";

    // store all frequent itemsets in a single vector for later rule generation
    vector<Itemset> allFrequent;

    while (!L.empty()) {
        for (auto &it : L) {
            stringstream itemStr;
            itemStr << "{";
            for (auto iter = it.items.begin(); iter != it.items.end(); ++iter) {
                itemStr << *iter;
                if (next(iter) != it.items.end())
                    itemStr << " ";
            }
            itemStr << "}";
            outFreq << itemStr.str() << "," << it.support << "\n";

            // store support
            supportMap[it.items] = it.support;
            allFrequent.push_back(it);
        }

        vector<set<string>> prevFrequent;
        for (auto &it : L)
            prevFrequent.push_back(it.items);

        vector<set<string>> candidates = generateCandidates(prevFrequent, k);
        L = countSupport(candidates, transactions, minSupport);
        k++;
    }

    outFreq.close();
    cout << "Frequent itemsets written to frequent_itemsets.csv\n";

    // ---- Association Rules ----
    ofstream outRules("output.csv");
    outRules << "Rule,Confidence\n";

    for (auto &it : allFrequent) {
        if (it.items.size() < 2)
            continue; // need at least 2 items for a rule

        vector<set<string>> subsets = generateSubsets(it.items);

        for (auto &A : subsets) {
            set<string> B;
            set_difference(it.items.begin(), it.items.end(),
                           A.begin(), A.end(),
                           inserter(B, B.begin()));

            if (B.empty())
                continue;

            double supA = supportMap[A];
            double supAB = it.support;
            double confidence = supAB / supA;

            if (confidence >= minConfidence) {
                stringstream ruleStr;
                ruleStr << "{";
                for (auto iter = A.begin(); iter != A.end(); ++iter) {
                    ruleStr << *iter;
                    if (next(iter) != A.end())
                        ruleStr << " ";
                }
                ruleStr << "} => {";
                for (auto iter = B.begin(); iter != B.end(); ++iter) {
                    ruleStr << *iter;
                    if (next(iter) != B.end())
                        ruleStr << " ";
                }
                ruleStr << "}";
                outRules << ruleStr.str() << "," << confidence << "\n";
            }
        }
    }

    outRules.close();
    cout << "Association rules written to output.csv\n";
    return 0;
}

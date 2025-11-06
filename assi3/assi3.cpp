#include <bits/stdc++.h>
using namespace std;

// Function to split a CSV line into tokens
vector<string> splitCSVLine(const string &line) {
    vector<string> result;
    string token;
    stringstream ss(line);
    while (getline(ss, token, ',')) {
        // Remove spaces
        token.erase(remove_if(token.begin(), token.end(), ::isspace), token.end());
        result.push_back(token);
    }
    return result;
}

// Read CSV and return vector of maps
vector<map<string, string>> readCSV(const string &filename, vector<string> &columns) {
    vector<map<string, string>> data;
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Cannot open file " << filename << "\n";
        exit(1);
    }

    string line;
    if (getline(file, line)) {
        columns = splitCSVLine(line);
        for (auto &col : columns)
            transform(col.begin(), col.end(), col.begin(), ::tolower);
    }

    while (getline(file, line)) {
        auto values = splitCSVLine(line);
        map<string, string> row;
        for (size_t i = 0; i < columns.size() && i < values.size(); ++i)
            row[columns[i]] = values[i];
        data.push_back(row);
    }

    return data;
}

// Display rows
void showData(const vector<map<string, string>> &data, const vector<string> &cols) {
    for (auto &c : cols) cout << setw(12) << c;
    cout << "\n" << string(12 * cols.size(), '-') << "\n";

    for (auto &row : data) {
        for (auto &c : cols)
            cout << setw(12) << (row.count(c) ? row.at(c) : "");
        cout << "\n";
    }
}

// Convert string to lowercase
string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

// Sum numeric column
double getSum(const vector<map<string, string>> &data, const string &col) {
    double sum = 0;
    for (auto &row : data)
        if (row.count(col))
            sum += stod(row.at(col));
    return sum;
}

// Group by and aggregate
vector<map<string, string>> groupBy(const vector<map<string, string>> &data,
                                    const vector<string> &groupCols, const string &aggCol) {
    map<vector<string>, double> grouped;
    for (auto &row : data) {
        vector<string> key;
        for (auto &col : groupCols)
            key.push_back(row.at(col));
        grouped[key] += stod(row.at(aggCol));
    }

    vector<map<string, string>> result;
    for (auto &entry : grouped) {
        map<string, string> row;
        for (size_t i = 0; i < groupCols.size(); ++i)
            row[groupCols[i]] = entry.first[i];
        row[aggCol] = to_string(entry.second);
        result.push_back(row);
    }
    return result;
}

int main() {
    string filename;
    cout << "Enter CSV filename: ";
    getline(cin, filename);

    vector<string> columns;
    auto data = readCSV(filename, columns);
    cout << "\nAvailable Columns:\n";
    for (auto &c : columns) cout << "- " << c << "\n";

    while (true) {
        cout << "\nChoose OLAP Operation:\n";
        cout << "1. Slice (filter one column)\n";
        cout << "2. Dice (filter multiple columns)\n";
        cout << "3. Roll-up (group by & aggregate)\n";
        cout << "4. Drill-down (multi-level group by)\n";
        cout << "5. Cube (multi-dimensional aggregation)\n";
        cout << "6. Exit\n";
        cout << "Option: ";

        int opt;
        cin >> opt;
        cin.ignore();

        if (opt == 1) {
            string col, val;
            cout << "Enter column: "; getline(cin, col);
            cout << "Enter value: "; getline(cin, val);
            col = toLower(col);
            val = toLower(val);

            vector<map<string, string>> filtered;
            for (auto &row : data)
                if (toLower(row.at(col)) == val)
                    filtered.push_back(row);
            showData(filtered, columns);
        }

        else if (opt == 2) {
            int k;
            cout << "How many conditions? ";
            cin >> k; cin.ignore();
            vector<pair<string, string>> conds;
            for (int i = 0; i < k; ++i) {
                string c, v;
                cout << "Condition " << i + 1 << " - Column: "; getline(cin, c);
                cout << "Value: "; getline(cin, v);
                conds.push_back({toLower(c), toLower(v)});
            }
            vector<map<string, string>> filtered = data;
            for (auto &cond : conds) {
                vector<map<string, string>> temp;
                for (auto &row : filtered)
                    if (toLower(row.at(cond.first)) == cond.second)
                        temp.push_back(row);
                filtered = temp;
            }
            showData(filtered, columns);
        }

        else if (opt == 3) {
            string groupCol, aggCol;
            cout << "Group by column: "; getline(cin, groupCol);
            cout << "Aggregate column: "; getline(cin, aggCol);
            auto result = groupBy(data, {toLower(groupCol)}, toLower(aggCol));
            showData(result, {groupCol, aggCol});
        }

        else if (opt == 4) {
            string line, aggCol;
            cout << "Enter hierarchy columns (comma-separated): ";
            getline(cin, line);
            stringstream ss(line);
            vector<string> cols;
            string c;
            while (getline(ss, c, ',')) {
                c.erase(remove_if(c.begin(), c.end(), ::isspace), c.end());
                cols.push_back(toLower(c));
            }
            cout << "Aggregate column: "; getline(cin, aggCol);
            auto result = groupBy(data, cols, toLower(aggCol));
            showData(result, cols);
        }

        else if (opt == 5) {
            string line, aggCol;
            cout << "Enter columns for cube (comma-separated): ";
            getline(cin, line);
            stringstream ss(line);
            vector<string> cols;
            string c;
            while (getline(ss, c, ',')) {
                c.erase(remove_if(c.begin(), c.end(), ::isspace), c.end());
                cols.push_back(toLower(c));
            }
            cout << "Aggregate column: "; getline(cin, aggCol);

            cout << "\nCUBE Results:\n";
            for (int i = 1; i <= cols.size(); ++i) {
                vector<int> mask(cols.size());
                fill(mask.begin(), mask.begin() + i, 1);
                do {
                    vector<string> combo;
                    for (size_t j = 0; j < cols.size(); ++j)
                        if (mask[j]) combo.push_back(cols[j]);
                    auto result = groupBy(data, combo, toLower(aggCol));
                    cout << "\nGroup by [";
                    for (auto &x : combo) cout << x << " ";
                    cout << "]\n";
                    showData(result, combo);
                } while (prev_permutation(mask.begin(), mask.end()));
            }
            double total = getSum(data, toLower(aggCol));
            cout << "\nOverall Total (" << aggCol << "): " << total << "\n";
        }

        else if (opt == 6) {
            cout << "Exiting...\n";
            break;
        }

        else {
            cout << "Invalid option. Try again.\n";
        }
    }

    return 0;
}

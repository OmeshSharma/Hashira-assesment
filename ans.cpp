#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <cctype>

using namespace std;

int charToDigit(char c) {
    if (isdigit(c)) return c - '0';
    if (isalpha(c)) return toupper(c) - 'A' + 10;
    return 0;
}

long long toDecimal(const string& num, int base) {
    long long res = 0;
    for (char c : num) {
        res = res * base + charToDigit(c);
    }
    return res;
}

vector<long long> polyFromRoots(const vector<long long>& roots) {
    vector<long long> coeffs = {1};
    for (long long r : roots) {
        vector<long long> next(coeffs.size() + 1);
        for (size_t i = 0; i < coeffs.size(); ++i) {
            next[i] -= coeffs[i] * r;
            next[i + 1] += coeffs[i];
        }
        coeffs = move(next);
    }
    return coeffs;
}

int main() {
    map<int, pair<int, string>> data = {
        {1, {6, "13444211440455345511"}},
        {2, {15, "aed7015a346d635"}},
        {3, {15, "6aeeb69631c227c"}},
        {4, {16, "e1b5e05623d881f"}},
        {5, {8, "316034514573652620673"}},
        {6, {3, "2122212201122002221120200210011020220200"}},
        {7, {3, "20120221122211000100210021102001201112121"}}
    };

    int k = 7;
    vector<long long> roots;
    for (int i = 1; i <= k; ++i) {
        roots.push_back(toDecimal(data[i].second, data[i].first));
    }

    auto coeffs = polyFromRoots(roots);

    cout << "Polynomial coefficients:\n";
    for (auto it = coeffs.rbegin(); it != coeffs.rend(); ++it)
        cout << *it << " ";
    cout << "\nRoots in decimal:\n";
    for (const auto& r : roots) cout << r << " ";
    cout << '\n';

    return 0;
}

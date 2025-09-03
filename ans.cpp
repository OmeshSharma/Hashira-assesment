#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <cctype>

// Helper to convert single char to digit
int charToDigit(char c) {
    if (isdigit(c)) return c - '0';
    if (isalpha(c)) return toupper(c) - 'A' + 10;
    return 0;
}

// Convert string number in base 'base' to decimal integer
long long toDecimal(const std::string& num, int base) {
    long long res = 0;
    for (char c : num) {
        res = res * base + charToDigit(c);
    }
    return res;
}

// Compute coefficients for polynomial given roots
std::vector<long long> polyFromRoots(const std::vector<long long>& roots) {
    std::vector<long long> coeffs = {1};
    for (long long r : roots) {
        std::vector<long long> next(coeffs.size() + 1, 0);
        for (size_t i = 0; i < coeffs.size(); ++i) {
            next[i] -= coeffs[i] * r;
            next[i+1] += coeffs[i];
        }
        coeffs = next;
    }
    return coeffs;
}

int main() {
    // Fill this map with the base/value pairs from your test case JSON
    std::map<int, std::pair<int, std::string>> data = {
        {1, {6, "13444211440455345511"}},
        {2, {15, "aed7015a346d635"}},
        {3, {15, "6aeeb69631c227c"}},
        {4, {16, "e1b5e05623d881f"}},
        {5, {8,  "316034514573652620673"}},
        {6, {3,  "2122212201122002221120200210011020220200"}},
        {7, {3,  "20120221122211000100210021102001201112121"}}
    };
    int k = 7; // Example: from "keys": {"k": 7}
    
    // Collect all roots in decimal
    std::vector<long long> roots;
    for (int i = 1; i <= k; ++i) {
        int base = data[i].first;
        std::string val = data[i].second;
        roots.push_back(toDecimal(val, base));
    }
    
    // Compute coefficients (highest degree first)
    std::vector<long long> coeffs = polyFromRoots(roots);

    // Print coefficients
    std::cout << "Polynomial coefficients:\n";
    for (int i = coeffs.size() - 1; i >= 0; --i) {
        std::cout << coeffs[i] << " ";
    }
    std::cout << std::endl;

    // Print roots for verification
    std::cout << "Roots in decimal:\n";
    for (auto r : roots) std::cout << r << " ";
    std::cout << std::endl;

    return 0;
}

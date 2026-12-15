#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

vector<int> prefix(const string& pattern) {
    vector<int> lengths(pattern.size());
    for (int i = 1; i < static_cast<int>(pattern.size()); ++i) {
        int j = lengths[i - 1];
        // отступаем по префиксам
        while (j > 0 && pattern[i] != pattern[j])
            j = lengths[j - 1];
        if (pattern[i] == pattern[j])
            ++j;
        lengths[i] = j;
    }
    return lengths;
}

vector<int> matches(const string& text, const string& pattern, const vector<int>& lengths) {
    vector<int> result;
    int matched = 0;
    for (int i = 0; i < static_cast<int>(text.size()); ++i) {
        while (matched > 0 && text[i] != pattern[matched])
            matched = lengths[matched - 1];
        if (text[i] == pattern[matched])
            ++matched;
        if (matched == static_cast<int>(pattern.size())) {
            result.push_back(i - matched + 1);
            // следующий поиск без перекрытия
            matched = 0;
        }
    }
    return result;
}

int nearest(const vector<int>& numbers, int key) {
    auto high = lower_bound(numbers.begin(), numbers.end(), key);
    if (high == numbers.begin())
        return *high;
    if (high == numbers.end())
        return numbers.back();
    int low = *(high - 1);
    return static_cast<long long>(key) - low <= static_cast<long long>(*high) - key ? low : *high;
}

int main() {
    string text, pattern;
    if (!getline(cin, text) || !getline(cin, pattern) || pattern.empty())
        return 1;
    auto lengths = prefix(pattern);
    cout << "Prefix:";
    for (int x : lengths)
        cout << ' ' << x;
    cout << "\nPositions:";
    auto positions = matches(text, pattern, lengths);
    for (int x : positions)
        cout << ' ' << x;
    if (positions.empty())
        cout << " none";
    int n, target;
    if (!(cin >> n >> target) || n < 1 || n > 100000)
        return 1;
    vector<int> numbers(n);
    for (int& x : numbers)
        if (!(cin >> x))
            return 1;
    if (!is_sorted(numbers.begin(), numbers.end()))
        return 1;
    cout << "\nNearest to " << target << ": " << nearest(numbers, target) << '\n';
}

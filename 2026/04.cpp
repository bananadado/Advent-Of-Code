// Copy to NN.cpp (e.g. 01.cpp), then reload CMake. Input goes in inputs/example.txt otherwise input.txt
#include "aoc.h"
#include <numeric>
using namespace std;

constexpr bool EXAMPLE = false;  // true -> reads inputs/NN.example.txt

ll min_period(const string &line) {
    // all characters must have a unique residue mod p
    int n = line.size();
    if (n == 0) return 0;
    for (int p = 1; p <= n; ++p) {
        string pat(p, '?');
        bool ok = true;
        for (int i = 0; i < n && ok; ++i) {
            if (line[i] == '?') continue;
            char &s = pat[i % p];
            if (s == '?') s = line[i];
            else if (s != line[i]) ok = false;
        }
        if (ok) return p;
    }
    return n;
}

ll part1(const vector<string> &lines) {
    ll ans = 0;
    for (const auto &line : lines) ans += min_period(line);
    return ans;
}

ll part2(const vector<string> &lines) {
    string all;
    for (const auto &line : lines) all += line;
    return min_period(all);
}

int main(int argc, char **argv) {
    auto lines = aoc::read_lines(aoc::input_path(argc, argv, EXAMPLE));
    aoc::Timer t;
    cout << "Part 1: " << part1(lines) << '\n';
    cout << "Part 2: " << part2(lines) << '\n';
    cerr << t.ms() << " ms\n";
}

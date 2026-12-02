// Copy to NN.cpp (e.g. 01.cpp), then reload CMake. Input goes in inputs/example.txt otherwise input.txt
#include "aoc.h"
using namespace std;

constexpr bool EXAMPLE = false;  // true -> reads inputs/NN.example.txt

constexpr string_view ORDER = "roygbv";

// overflow of next idx
static int move(int idx, char next) {
    int n = ORDER.size();
    for (int i = 1; i <= n; ++i) {
        if (ORDER[(idx + i) % n] == next) return i;
    }
    return -1;
}

ll part1(const string input) {
    ll t = 0;
    int idx = 0;
    int n = ORDER.size();

    for (auto &c : input) {
        int next = move(idx, c);
        t += next;
        idx = (idx + next) % n;
    }
    return t;
}

ll part2(const string input) {
    // we want to counter cycle
    // ideally all r's, then all v's then all b's etc.
    unordered_map<char, ll> m;
    for (auto &c : input) m[c]++;

    ll ans = 0;
    int n = ORDER.size();
    int prev = n;
    for (int i = n; i > 0; --i) {
        char c = ORDER[i % n];

        if (!m.contains(c)) continue;

        // fencepost
        ans += (m[c] - 1) * n;

        // inter-letter fence
        ans += n - (prev - i);

        prev = i;
    }


    return ans;
}

int main(int argc, char **argv) {
    auto lines = aoc::read_lines(aoc::input_path(argc, argv, EXAMPLE));
    aoc::Timer t;


    string pattern = lines[0];

    cout << "Part 1: " << part1(pattern) << '\n';
    cout << "Part 2: " << part2(pattern) << '\n';
    cerr << t.ms() << " ms\n";
}

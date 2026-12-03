// Copy to NN.cpp (e.g. 01.cpp), then reload CMake. Input goes in inputs/example.txt otherwise input.txt
#include "aoc.h"
using namespace std;

constexpr bool EXAMPLE = false;  // true -> reads inputs/NN.example.txt

ll part1(const vector<string> &g) {
    int R = g.size();
    ll ans = 0;
    for (int r = 0; r < R; ++r) {
        vector<int> cols; // tree cols in this row
        for (int c = 0; c < (int)g[r].size(); ++c)
            if (g[r][c] == '#') cols.push_back(c);

        // just o(n^2 check if it makes a square on the grid)
        for (int i = 0; i < (int)cols.size(); ++i)
            for (int j = i + 1; j < (int)cols.size(); ++j) {
                int c1 = cols[i], c2 = cols[j], d = c2 - c1;
                if (r + d >= R) break;
                if (g[r + d][c1] == '#' && g[r + d][c2] == '#') ++ans;
            }
    }
    return ans;
}

ll part2(const vector<string> &g) {
    // the saem as part 1 but just check the vectors between points in o(n^2)
    int R = g.size(), C = g[0].size();
    auto tree = [&](int r, int c) {
        return r >= 0 && r < R && c >= 0 && c < C && g[r][c] == '#';
    };

    vector<pair<int,int>> t;
    for (int r = 0; r < R; ++r)
        for (int c = 0; c < C; ++c)
            if (g[r][c] == '#') t.push_back({r, c});

    ll ans = 0;
    for (size_t i = 0; i < t.size(); ++i) {
        auto [r1, c1] = t[i];
        for (size_t j = i + 1; j < t.size(); ++j) {
            auto [r2, c2] = t[j];
            int dr = r2 - r1, dc = c2 - c1; // dr >= 0 from ordering
            if (dc <= 0) continue; // canonical ordering
            if (tree(r1 - dc, c1 + dr) && tree(r2 - dc, c2 + dr)) ++ans;
        }
    }
    return ans;
}

int main(int argc, char **argv) {
    auto lines = aoc::read_lines(aoc::input_path(argc, argv, EXAMPLE));
    while (!lines.empty() && lines.back().empty()) lines.pop_back();
    aoc::Timer t;
    cout << "Part 1: " << part1(lines) << '\n';
    cout << "Part 2: " << part2(lines) << '\n';
    cerr << t.ms() << " ms\n";
}

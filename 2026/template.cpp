// Copy to NN.cpp (e.g. 01.cpp), then reload CMake. Input goes in inputs/example.txt otherwise input.txt
#include "aoc.h"
using namespace std;

constexpr bool EXAMPLE = false;  // true -> reads inputs/NN.example.txt

ll part1(const vector<string> &lines) {
    ll ans = 0;
    return ans;
}

ll part2(const vector<string> &lines) {
    ll ans = 0;
    return ans;
}

int main(int argc, char **argv) {
    auto lines = aoc::read_lines(aoc::input_path(argc, argv, EXAMPLE));
    aoc::Timer t;
    cout << "Part 1: " << part1(lines) << '\n';
    cout << "Part 2: " << part2(lines) << '\n';
    cerr << t.ms() << " ms\n";
}

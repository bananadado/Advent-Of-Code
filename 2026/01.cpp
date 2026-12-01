#include "aoc.h"
using namespace std;

constexpr bool EXAMPLE = false;  // true -> reads inputs/NN.example.txt

ll part1(const vector<ll> &nums) {
    unordered_map<ll, ll> cnt;

    for (ll x : nums) cnt[x]++;

    vector<pair<ll, ll>> items(cnt.begin(), cnt.end());
    ranges::partial_sort(items, items.begin() + 3,
                         [](const auto &a, const auto &b) { return a.second > b.second; });

    return items[0].first * items[1].first * items[2].first;
}

// ll part2(const vector<string> &lines) {
//     ll ans = 0;
//     return ans;
// }

int main(int argc, char **argv) {
    auto lines = aoc::read_lines(aoc::input_path(argc, argv, false));
    vector<ll> nums;
    for (const auto &line : lines) nums.push_back(stoll(line));
    const aoc::Timer t;
    cout << "Part 1: " << part1(nums) << '\n';
    // cout << "Part 2: " << part2(lines) << '\n';
    cerr << t.ms() << " ms\n";
}

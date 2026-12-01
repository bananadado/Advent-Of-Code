// Shared helpers for AoC solutions — C++ port of the bits of 2025/template.py that matter.
#pragma once

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <deque>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <ranges>
#include <regex>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using ll = long long;  // default to this: AoC answers overflow int constantly

namespace aoc {

// ---------- input ----------
// Reads <year>/inputs/<day>.txt, or <day>.example.txt if example == true.
// A path passed as the first program argument overrides both.
inline std::string input_path(int argc = 0, char **argv = nullptr, bool example = false) {
    if (argc > 1) return argv[1];
    return std::string(AOC_INPUT_DIR) + "/" + AOC_DAY + (example ? ".example.txt" : ".txt");
}

inline std::string read_all(const std::string &path) {
    std::ifstream f(path);
    if (!f) throw std::runtime_error("cannot open " + path);
    std::stringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

inline std::vector<std::string> read_lines(const std::string &path) {
    std::ifstream f(path);
    if (!f) throw std::runtime_error("cannot open " + path);
    std::vector<std::string> lines;
    for (std::string line; std::getline(f, line);) {
        if (!line.empty() && line.back() == '\r') line.pop_back();  // Windows line endings
        lines.push_back(std::move(line));
    }
    while (!lines.empty() && lines.back().empty()) lines.pop_back();
    return lines;
}

// ---------- parsing ----------
// Python's extract_integers: every integer in the string.
inline std::vector<ll> ints(const std::string &s, bool allow_negative = true) {
    std::vector<ll> out;
    for (size_t i = 0; i < s.size();) {
        bool neg = allow_negative && s[i] == '-' && i + 1 < s.size() && std::isdigit((unsigned char)s[i + 1]);
        if (neg || std::isdigit((unsigned char)s[i])) {
            size_t j = i + neg;
            ll v = 0;
            while (j < s.size() && std::isdigit((unsigned char)s[j])) v = v * 10 + (s[j++] - '0');
            out.push_back(neg ? -v : v);
            i = j;
        } else {
            ++i;
        }
    }
    return out;
}

// split("a,b,,c", ",") -> {"a","b","","c"}
inline std::vector<std::string> split(const std::string &s, const std::string &delim) {
    std::vector<std::string> out;
    size_t start = 0, pos;
    while ((pos = s.find(delim, start)) != std::string::npos) {
        out.push_back(s.substr(start, pos - start));
        start = pos + delim.size();
    }
    out.push_back(s.substr(start));
    return out;
}

// Splits on blank lines (multi-section inputs).
inline std::vector<std::vector<std::string>> blocks(const std::vector<std::string> &lines) {
    std::vector<std::vector<std::string>> out(1);
    for (const auto &l : lines) {
        if (l.empty()) out.emplace_back();
        else out.back().push_back(l);
    }
    return out;
}

// ---------- grids ----------
// (dr, dc) pairs, same order as template.py
constexpr std::array<std::pair<int, int>, 4> DIRS4{{{0, 1}, {1, 0}, {0, -1}, {-1, 0}}};
constexpr std::array<std::pair<int, int>, 8> DIRS8{{{0, 1}, {1, 0}, {0, -1}, {-1, 0}, {-1, -1}, {1, 1}, {1, -1}, {-1, 1}}};

inline bool in_bounds(const std::vector<std::string> &g, ll r, ll c) {
    return r >= 0 && c >= 0 && r < (ll)g.size() && c < (ll)g[r].size();
}

// Hash for pairs/tuples so they work as unordered_map/set keys:
//   std::unordered_set<std::pair<int,int>, aoc::hash> seen;
struct hash {
    template <class T> static void combine(size_t &h, const T &v) {
        h ^= std::hash<T>{}(v) + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
    }
    template <class A, class B> size_t operator()(const std::pair<A, B> &p) const {
        size_t h = 0; combine(h, p.first); combine(h, p.second); return h;
    }
    template <class... Ts> size_t operator()(const std::tuple<Ts...> &t) const {
        size_t h = 0;
        std::apply([&](const auto &...xs) { (combine(h, xs), ...); }, t);
        return h;
    }
};

// ---------- timing ----------
struct Timer {
    std::chrono::steady_clock::time_point t0 = std::chrono::steady_clock::now();
    double ms() const {
        return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    }
};

}  // namespace aoc

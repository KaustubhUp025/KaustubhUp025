// fleet/planner.cpp: multi-robot path planner that renders the animated SVG in my profile README.
//
// Prioritized planning: every robot runs a space-time A* against a reservation table
// holding the paths of the robots planned before it (vertex + swap conflicts, plus the goal
// cell staying occupied once a robot parks). The visitor's robot gets top priority.
// The finished plan is checked for collisions, then written out as CSS-keyframe SVGs.
//
// usage: planner --seed N [--goal H4|random] --light out.svg --dark out.svg
// Prints a one-line JSON summary on stdout.

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <queue>
#include <random>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "svg.hpp"

namespace fleet {

constexpr int W = 16, H = 10, ROBOTS = 10, HORIZON = 96;

struct Rect { int x, y, w, h; };
// Shelf blocks of a small warehouse; aisles run between them.
const std::array<Rect, 12> kShelves = {{
    {1, 1, 3, 2}, {5, 1, 3, 2}, {9, 1, 3, 2}, {13, 1, 2, 2},
    {1, 4, 3, 2}, {5, 4, 3, 2}, {9, 4, 3, 2}, {13, 4, 2, 2},
    {1, 7, 3, 2}, {5, 7, 3, 2}, {9, 7, 3, 2}, {13, 7, 2, 2},
}};

struct Map {
    std::vector<char> blocked = std::vector<char>(W * H, 0);
    Map() {
        for (auto& r : kShelves)
            for (int y = r.y; y < r.y + r.h; ++y)
                for (int x = r.x; x < r.x + r.w; ++x) blocked[y * W + x] = 1;
    }
    bool free(int c) const { return c >= 0 && c < W * H && !blocked[c]; }
    std::vector<int> neighbors(int c) const {
        std::vector<int> out;
        int x = c % W, y = c / W;
        if (x > 0 && free(c - 1)) out.push_back(c - 1);
        if (x < W - 1 && free(c + 1)) out.push_back(c + 1);
        if (y > 0 && free(c - W)) out.push_back(c - W);
        if (y < H - 1 && free(c + W)) out.push_back(c + W);
        return out;
    }
    std::vector<int> bfs(int src) const {  // exact distances = admissible A* heuristic
        std::vector<int> d(W * H, -1);
        std::queue<int> q;
        d[src] = 0;
        q.push(src);
        while (!q.empty()) {
            int c = q.front(); q.pop();
            for (int n : neighbors(c))
                if (d[n] < 0) { d[n] = d[c] + 1; q.push(n); }
        }
        return d;
    }
};

struct Reservations {
    std::unordered_set<long long> vertex;  // (cell, t)
    std::unordered_set<long long> edge;    // (from, to, t): someone moves from->to arriving at t
    std::vector<int> last = std::vector<int>(W * H, -1);   // last time each cell is reserved
    std::vector<int> parked = std::vector<int>(W * H, -1); // cell occupied forever from this t

    static long long vkey(int c, int t) { return (long long)t * W * H + c; }
    static long long ekey(int a, int b, int t) { return ((long long)t * W * H + a) * W * H + b; }

    bool blocked(int from, int to, int t) const {
        if (vertex.count(vkey(to, t))) return true;
        if (parked[to] >= 0 && t >= parked[to]) return true;
        return edge.count(ekey(to, from, t)) > 0;  // head-on swap
    }
    void add(const std::vector<int>& path) {
        for (int t = 0; t < (int)path.size(); ++t) {
            vertex.insert(vkey(path[t], t));
            last[path[t]] = std::max(last[path[t]], t);
            if (t > 0) edge.insert(ekey(path[t - 1], path[t], t));
        }
        parked[path.back()] = (int)path.size() - 1;
    }
};

// Space-time A*. Returns the cell at each time step, start..goal.
std::vector<int> plan_one(const Map& m, const Reservations& rs, int start, int goal) {
    const auto h = m.bfs(goal);
    if (h[start] < 0) return {};
    struct Node { int f, g, c, t; bool operator>(const Node& o) const { return f != o.f ? f > o.f : g < o.g; } };
    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> open;
    std::unordered_map<long long, long long> parent;  // (c,t) -> (c,t-1)
    std::vector<char> seen((size_t)W * H * (HORIZON + 1), 0);
    open.push({h[start], 0, start, 0});
    seen[start] = 1;
    while (!open.empty()) {
        Node n = open.top(); open.pop();
        // Goal: there, and no higher-priority robot passes through it later.
        if (n.c == goal && n.t > rs.last[goal]) {
            std::vector<int> path;
            long long k = Reservations::vkey(n.c, n.t);
            for (int t = n.t; t >= 0; --t) {
                path.push_back((int)(k % (W * H)));
                if (t) k = parent[k];
            }
            std::reverse(path.begin(), path.end());
            return path;
        }
        if (n.t >= HORIZON) continue;
        auto next = m.neighbors(n.c);
        next.push_back(n.c);  // wait in place
        for (int c : next) {
            int t = n.t + 1;
            size_t idx = (size_t)t * W * H + c;
            if (seen[idx] || rs.blocked(n.c, c, t)) continue;
            seen[idx] = 1;
            parent[Reservations::vkey(c, t)] = Reservations::vkey(n.c, n.t);
            open.push({n.g + 1 + h[c], n.g + 1, c, t});
        }
    }
    return {};
}

int count_collisions(const std::vector<std::vector<int>>& paths, int T) {
    auto at = [&](int i, int t) { return paths[i][std::min(t, (int)paths[i].size() - 1)]; };
    int bad = 0;
    for (int t = 0; t <= T; ++t)
        for (size_t i = 0; i < paths.size(); ++i)
            for (size_t j = i + 1; j < paths.size(); ++j) {
                if (at(i, t) == at(j, t)) ++bad;
                if (t && at(i, t) == at(j, t - 1) && at(j, t) == at(i, t - 1)) ++bad;
            }
    return bad;
}

int parse_cell(const char* s) {  // "H4" -> cell index, -1 if malformed
    if (!s || s[0] < 'A' || s[0] >= 'A' + W) return -1;
    char* end = nullptr;
    long row = std::strtol(s + 1, &end, 10);
    if (*end || row < 1 || row > H) return -1;
    return (int)(row - 1) * W + (s[0] - 'A');
}

std::string cell_name(int c) { return std::string(1, char('A' + c % W)) + std::to_string(c / W + 1); }

}  // namespace fleet

int main(int argc, char** argv) {
    using namespace fleet;
    unsigned seed = (unsigned)std::time(nullptr);
    std::string goal_arg = "random", light = "fleet-light.svg", dark = "fleet-dark.svg", stamp;
    for (int i = 1; i + 1 < argc; i += 2) {
        if (!std::strcmp(argv[i], "--seed")) seed = (unsigned)std::strtoul(argv[i + 1], nullptr, 10);
        else if (!std::strcmp(argv[i], "--goal")) goal_arg = argv[i + 1];
        else if (!std::strcmp(argv[i], "--light")) light = argv[i + 1];
        else if (!std::strcmp(argv[i], "--dark")) dark = argv[i + 1];
        else if (!std::strcmp(argv[i], "--stamp")) stamp = argv[i + 1];
    }

    const Map map;
    std::mt19937 rng(seed);
    std::vector<int> free_cells;
    for (int c = 0; c < W * H; ++c) if (map.free(c)) free_cells.push_back(c);
    auto pick = [&] { return free_cells[rng() % free_cells.size()]; };

    // Visitor goal: snap a shelf cell to the nearest aisle cell.
    int requested = goal_arg == "random" ? pick() : parse_cell(goal_arg.c_str());
    if (requested < 0) { std::fprintf(stderr, "bad --goal %s\n", goal_arg.c_str()); return 2; }
    int visitor_goal = requested;
    if (!map.free(visitor_goal)) {
        int best = -1, bd = 1 << 30;
        for (int c : free_cells) {
            int d = std::abs(c % W - requested % W) + std::abs(c / W - requested / W);
            if (d < bd) { bd = d; best = c; }
        }
        visitor_goal = best;
    }

    std::vector<int> starts, goals;
    std::vector<std::vector<int>> paths;
    double plan_ms = 0;
    int attempts = 0;
    for (; attempts < 200 && paths.empty(); ++attempts) {
        starts.clear(); goals.clear();
        std::unordered_set<int> used;
        for (int i = 0; i < ROBOTS; ++i) {
            int s; do { s = pick(); } while (used.count(s) || s == visitor_goal);
            starts.push_back(s); used.insert(s);
        }
        goals.push_back(visitor_goal); used.insert(visitor_goal);
        for (int i = 1; i < ROBOTS; ++i) {
            auto d = map.bfs(starts[i]);
            int g, tries = 0;
            // Send robots across the warehouse so their routes cross and they must yield.
            const bool left = starts[i] % W < W / 2;
            do { g = pick(); } while ((used.count(g) || d[g] < 10 || (g % W < W / 2) == left) && ++tries < 500);
            goals.push_back(g); used.insert(g);
        }
        if (map.bfs(starts[0])[visitor_goal] < 6) continue;  // make the visitor's robot travel

        std::vector<int> order(ROBOTS);
        for (int i = 0; i < ROBOTS; ++i) order[i] = i;
        for (int shuffle = 0; shuffle < 20; ++shuffle) {
            auto t0 = std::chrono::steady_clock::now();
            Reservations rs;
            std::vector<std::vector<int>> out(ROBOTS);
            bool ok = true;
            for (int i : order) {
                out[i] = plan_one(map, rs, starts[i], goals[i]);
                if (out[i].empty()) { ok = false; break; }
                rs.add(out[i]);
            }
            plan_ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
            if (ok) { paths = std::move(out); break; }
            std::shuffle(order.begin() + 1, order.end(), rng);  // visitor keeps priority 0
        }
    }
    if (paths.empty()) { std::fprintf(stderr, "no plan found\n"); return 1; }

    int makespan = 0, waits = 0, moves = 0;
    for (auto& p : paths) {
        makespan = std::max(makespan, (int)p.size() - 1);
        for (size_t t = 1; t < p.size(); ++t) (p[t] == p[t - 1] ? waits : moves)++;
    }
    const int collisions = count_collisions(paths, makespan);

    char buf[32];
    std::snprintf(buf, sizeof buf, "%.2f", plan_ms);
    svg::Scene scene{W, H, {}, starts, goals, paths, makespan, collisions, waits, buf, stamp, seed,
                     cell_name(visitor_goal)};
    for (auto& r : kShelves) scene.shelves.push_back({r.x, r.y, r.w, r.h});
    if (!svg::write(scene, svg::kLight, light) || !svg::write(scene, svg::kDark, dark)) return 1;

    std::printf("{\"seed\":%u,\"goal\":\"%s\",\"requested\":\"%s\",\"robots\":%d,\"makespan\":%d,"
                "\"moves\":%d,\"waits\":%d,\"collisions\":%d,\"plan_ms\":%s,\"attempts\":%d}\n",
                seed, cell_name(visitor_goal).c_str(), cell_name(requested).c_str(), ROBOTS, makespan,
                moves, waits, collisions, buf, attempts);
    return collisions ? 1 : 0;
}

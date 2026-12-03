// fleet/svg.hpp: renders a fleet plan as a looping, JS-free SVG (CSS keyframes only),
// which GitHub serves inside <img>.
//
// Per robot: the body drives and turns to face its heading, its trail draws in behind it,
// an amber ring shows while it is yielding to another robot, and its goal lights up on
// arrival. The loop runs the plan forward, holds, then rewinds it (a reversed
// collision-free plan is still collision-free).
#pragma once

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

namespace svg {

struct Theme {
    const char *bg, *stroke, *floor, *grid, *shelf, *pod, *text, *muted, *track;
    bool glow;
};
inline constexpr Theme kLight{"#ffffff", "#d0d7de", "#f6f8fa", "#eaeef2", "#d0d7de", "#bcc5ce",
                              "#1f2328", "#59636e", "#eaeef2", false};
inline constexpr Theme kDark{"#0d1117", "#30363d", "#010409", "#161b22", "#21262d", "#30363d",
                             "#e6edf3", "#9198a1", "#21262d", true};
// The visitor's robot first (orange), then the rest of the fleet.
inline const char* kRobot[] = {"#fb8f44", "#4493f8", "#3fb950", "#ab7df8", "#e3b341",
                               "#f778ba", "#39c5cf", "#8ddb8c", "#ff7b72", "#a5d6ff"};
inline const char* kYield = "#e3b341";

struct Shelf { int x, y, w, h; };
struct Scene {
    int W, H;
    std::vector<Shelf> shelves;
    std::vector<int> starts, goals;
    std::vector<std::vector<int>> paths;
    int makespan, collisions, waits;
    std::string plan_ms, stamp;
    unsigned seed;
    std::string visitor_cell;
};

constexpr int CELL = 40, LEFT = 44, TOP = 70, RIGHT = 24, BOTTOM = 100;
constexpr double STEP_S = 0.5;  // seconds per plan step
constexpr int HOLD_START = 3, HOLD_END = 8;

inline int px(int c, int W) { return LEFT + (c % W) * CELL + CELL / 2; }
inline int py(int c, int W) { return TOP + (c / W) * CELL + CELL / 2; }

// Writes @keyframes from one value per frame, dropping frames inside constant runs.
inline void keyframes(FILE* f, const std::string& name, const std::vector<std::string>& v) {
    const int n = (int)v.size() - 1;
    std::fprintf(f, "@keyframes %s{", name.c_str());
    for (int i = 0; i <= n; ++i) {
        if (i > 0 && i < n && v[i] == v[i - 1] && v[i] == v[i + 1]) continue;
        std::fprintf(f, "%.2f%%{%s}", 100.0 * i / n, v[i].c_str());
    }
    std::fprintf(f, "}\n");
}

inline bool write(const Scene& s, const Theme& th, const std::string& file) {
    FILE* f = std::fopen(file.c_str(), "w");
    if (!f) return false;
    const int W = s.W, gw = W * CELL, gh = s.H * CELL;
    const int width = LEFT + gw + RIGHT, height = TOP + gh + BOTTOM;
    const int T = s.makespan;
    const int frames = HOLD_START + T + HOLD_END + T;
    const double dur = frames * STEP_S;
    const size_t N = s.paths.size();
    char b[160];

    auto time_at = [&](int fr) {  // plan time shown at animation frame fr
        if (fr < HOLD_START) return 0;
        if (fr < HOLD_START + T) return fr - HOLD_START;
        if (fr < HOLD_START + T + HOLD_END) return T;
        return std::max(0, T - (fr - HOLD_START - T - HOLD_END));
    };
    auto cell = [&](size_t i, int t) { const auto& p = s.paths[i]; return p[std::min<int>(t, (int)p.size() - 1)]; };

    std::fprintf(f,
        "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%d\" height=\"%d\" viewBox=\"0 0 %d %d\" role=\"img\" "
        "aria-label=\"%zu warehouse robots driving collision-free routes planned by a C++ space-time A* planner\">\n",
        width, height, width, height, N);
    if (th.glow)
        std::fprintf(f, "<defs><filter id=\"glow\" x=\"-50%%\" y=\"-50%%\" width=\"200%%\" height=\"200%%\">"
                        "<feGaussianBlur stdDeviation=\"3\" result=\"b\"/><feMerge><feMergeNode in=\"b\"/>"
                        "<feMergeNode in=\"SourceGraphic\"/></feMerge></filter></defs>\n");

    std::fprintf(f, "<style>\n"
        "text{font-family:ui-monospace,SFMono-Regular,Menlo,Consolas,monospace;fill:%s;font-size:13px}\n"
        ".m{fill:%s}.t{font-size:16px;font-weight:700}.ax{font-size:12px;fill:%s}\n"
        ".a{animation-duration:%.2fs;animation-iteration-count:infinite;animation-timing-function:linear}\n"
        "@media (prefers-reduced-motion:reduce){.a{animation:none}}\n",
        th.text, th.muted, th.muted, dur);

    std::vector<std::vector<int>> moved_until(N);  // moves completed by time t
    for (size_t i = 0; i < N; ++i) {
        // Heading per plan step, unwrapped so rotations take the short way round.
        std::vector<double> ang(T + 1, 0);
        double a = 0;
        bool have = false;
        for (int t = 1; t <= T; ++t) {
            int c0 = cell(i, t - 1), c1 = cell(i, t);
            if (c0 != c1) {
                int dx = c1 % W - c0 % W, dy = c1 / W - c0 / W;
                double want = dx > 0 ? 0 : dx < 0 ? 180 : dy > 0 ? 90 : -90;
                if (!have) { a = want; have = true; std::fill(ang.begin(), ang.begin() + t, a); }
                while (want - a > 180) want -= 360;
                while (want - a < -180) want += 360;
                a = want;
            }
            ang[t] = a;
        }
        auto& mv = moved_until[i];
        mv.assign(T + 1, 0);
        for (int t = 1; t <= T; ++t) mv[t] = mv[t - 1] + (cell(i, t) != cell(i, t - 1));
        const int L = std::max(1, mv[T]) * CELL;
        const int arrive = (int)s.paths[i].size() - 1;

        std::vector<std::string> body, ring, trail, goal;
        for (int fr = 0; fr <= frames; ++fr) {
            int t = time_at(fr);
            int c = cell(i, t);
            std::snprintf(b, sizeof b, "transform:translate(%dpx,%dpx) rotate(%gdeg)", px(c, W), py(c, W), ang[t]);
            body.push_back(b);
            bool waiting = t > 0 && t < arrive && cell(i, t) == cell(i, t - 1);
            ring.push_back(waiting ? "opacity:1" : "opacity:0");
            std::snprintf(b, sizeof b, "stroke-dashoffset:%d", L - mv[t] * CELL);
            trail.push_back(b);
            goal.push_back(t >= arrive ? "fill-opacity:.9" : "fill-opacity:0");
        }
        keyframes(f, "b" + std::to_string(i), body);
        keyframes(f, "y" + std::to_string(i), ring);
        keyframes(f, "l" + std::to_string(i), trail);
        keyframes(f, "g" + std::to_string(i), goal);
        std::fprintf(f, ".b%zu{animation-name:b%zu}.y%zu{animation-name:y%zu;opacity:0}"
                        ".l%zu{animation-name:l%zu;stroke-dasharray:%d %d;stroke-dashoffset:%d}"
                        ".g%zu{animation-name:g%zu;fill-opacity:0}\n",
                     i, i, i, i, i, i, L, L, L, i, i);
    }
    // Status line and progress bar.
    {
        std::vector<std::string> run, rew, bar;
        for (int fr = 0; fr <= frames; ++fr) {
            bool rewinding = fr >= HOLD_START + T + HOLD_END && fr < frames;
            run.push_back(rewinding ? "opacity:0" : "opacity:1");
            rew.push_back(rewinding ? "opacity:1" : "opacity:0");
            std::snprintf(b, sizeof b, "transform:scaleX(%.4f)", T ? (double)time_at(fr) / T : 1.0);
            bar.push_back(b);
        }
        keyframes(f, "run", run);
        keyframes(f, "rew", rew);
        keyframes(f, "bar", bar);
        std::fprintf(f, ".run{animation-name:run}.rew{animation-name:rew;opacity:0}"
                        ".bar{animation-name:bar;transform-box:fill-box;transform-origin:left center}\n");
    }
    std::fprintf(f, "</style>\n");

    // Frame, title, status.
    std::fprintf(f, "<rect x=\"0.5\" y=\"0.5\" width=\"%d\" height=\"%d\" rx=\"12\" fill=\"%s\" stroke=\"%s\"/>\n",
                 width - 1, height - 1, th.bg, th.stroke);
    std::fprintf(f, "<text x=\"%d\" y=\"30\" class=\"t\">fleet://warehouse</text>\n", LEFT - 20);
    std::fprintf(f, "<text x=\"%d\" y=\"30\" text-anchor=\"end\"><tspan class=\"a run\" fill=\"#3fb950\">"
                    "● executing plan</tspan></text>", width - RIGHT);
    std::fprintf(f, "<text x=\"%d\" y=\"30\" text-anchor=\"end\"><tspan class=\"a rew\" fill=\"%s\">"
                    "◀◀ rewinding</tspan></text>\n", width - RIGHT, th.muted);

    // Floor, axes, grid.
    std::fprintf(f, "<rect x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\" rx=\"6\" fill=\"%s\"/>\n",
                 LEFT, TOP, gw, gh, th.floor);
    for (int x = 0; x < W; ++x)
        std::fprintf(f, "<text x=\"%d\" y=\"%d\" class=\"ax\" text-anchor=\"middle\">%c</text>",
                     LEFT + x * CELL + CELL / 2, TOP - 10, 'A' + x);
    for (int y = 0; y < s.H; ++y)
        std::fprintf(f, "<text x=\"%d\" y=\"%d\" class=\"ax\" text-anchor=\"end\">%d</text>",
                     LEFT - 10, TOP + y * CELL + CELL / 2 + 4, y + 1);
    std::fprintf(f, "\n<g fill=\"%s\">", th.grid);
    for (int y = 0; y < s.H; ++y)
        for (int x = 0; x < W; ++x)
            std::fprintf(f, "<circle cx=\"%d\" cy=\"%d\" r=\"1.6\"/>", LEFT + x * CELL + CELL / 2, TOP + y * CELL + CELL / 2);
    std::fprintf(f, "</g>\n");

    // Shelving racks: one storage pod per cell.
    for (auto& sh : s.shelves) {
        std::fprintf(f, "<rect x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\" rx=\"5\" fill=\"%s\"/>",
                     LEFT + sh.x * CELL + 3, TOP + sh.y * CELL + 3, sh.w * CELL - 6, sh.h * CELL - 6, th.shelf);
        for (int y = sh.y; y < sh.y + sh.h; ++y)
            for (int x = sh.x; x < sh.x + sh.w; ++x)
                std::fprintf(f, "<rect x=\"%d\" y=\"%d\" width=\"22\" height=\"22\" rx=\"3\" fill=\"%s\"/>",
                             LEFT + x * CELL + 9, TOP + y * CELL + 9, th.pod);
        std::fprintf(f, "\n");
    }

    // Planned routes: a faint full route, plus a trail that draws in as the robot drives.
    for (size_t i = 0; i < N; ++i) {
        std::string pts;
        int prev = -1;
        for (int c : s.paths[i])
            if (c != prev) { pts += std::to_string(px(c, W)) + "," + std::to_string(py(c, W)) + " "; prev = c; }
        std::fprintf(f, "<polyline fill=\"none\" stroke=\"%s\" stroke-opacity=\".18\" stroke-width=\"2\" "
                        "stroke-dasharray=\"2 5\" stroke-linecap=\"round\" points=\"%s\"/>\n", kRobot[i], pts.c_str());
        std::fprintf(f, "<polyline class=\"a l%zu\" fill=\"none\" stroke=\"%s\" stroke-opacity=\"%s\" stroke-width=\"%s\" "
                        "stroke-linejoin=\"round\" stroke-linecap=\"round\" points=\"%s\"%s/>\n",
                     i, kRobot[i], i ? ".45" : ".95", i ? "3" : "4", pts.c_str(), th.glow ? " filter=\"url(#glow)\"" : "");
    }
    // Goals: outlined until the robot arrives, then lit.
    for (size_t i = 0; i < N; ++i) {
        int g = s.goals[i], x = px(g, W), y = py(g, W);
        if (i == 0)
            std::fprintf(f, "<circle class=\"a g0\" cx=\"%d\" cy=\"%d\" r=\"9\" fill=\"%s\" stroke=\"%s\" stroke-width=\"2.5\"/>"
                            "<circle cx=\"%d\" cy=\"%d\" r=\"15\" fill=\"none\" stroke=\"%s\" stroke-opacity=\".5\" "
                            "stroke-dasharray=\"3 3\"/>\n", x, y, kRobot[0], kRobot[0], x, y, kRobot[0]);
        else
            std::fprintf(f, "<rect class=\"a g%zu\" x=\"%d\" y=\"%d\" width=\"11\" height=\"11\" fill=\"%s\" stroke=\"%s\" "
                            "stroke-width=\"2\" transform=\"rotate(45 %d %d)\"/>\n",
                         i, x - 5, y - 5, kRobot[i], kRobot[i], x, y);
    }
    // Robots: drawn facing +x around the origin; keyframes move and turn them.
    for (size_t i = 0; i < N; ++i) {
        int c0 = s.paths[i][0];
        std::fprintf(f, "<g class=\"a b%zu\" transform=\"translate(%d %d)\">"
                        "<circle class=\"a y%zu\" r=\"20\" fill=\"none\" stroke=\"%s\" stroke-width=\"2.5\"/>"
                        "<rect x=\"-14\" y=\"-13\" width=\"28\" height=\"26\" rx=\"7\" fill=\"%s\"%s%s/>"
                        "<rect x=\"-9\" y=\"-8\" width=\"14\" height=\"16\" rx=\"3\" fill=\"#000\" fill-opacity=\".18\"/>"
                        "<rect x=\"8\" y=\"-9\" width=\"3.5\" height=\"18\" rx=\"1.75\" fill=\"#fff\" fill-opacity=\".9\"/>"
                        "</g>\n",
                     i, px(c0, W), py(c0, W), i, kYield, kRobot[i], th.glow ? " filter=\"url(#glow)\"" : "",
                     i ? "" : (std::string(" stroke=\"") + (th.glow ? "#ffffff" : th.text) + "\" stroke-width=\"3\" transform=\"scale(1.15)\"").c_str());
    }

    // Progress through the plan.
    const int by = TOP + gh + 18;
    std::fprintf(f, "<rect x=\"%d\" y=\"%d\" width=\"%d\" height=\"4\" rx=\"2\" fill=\"%s\"/>"
                    "<rect class=\"a bar\" x=\"%d\" y=\"%d\" width=\"%d\" height=\"4\" rx=\"2\" fill=\"%s\"/>\n",
                 LEFT, by, gw, th.track, LEFT, by, gw, kRobot[0]);

    // Legend (left) and real numbers from this run (right).
    const int ly = by + 32;
    std::fprintf(f, "<circle cx=\"%d\" cy=\"%d\" r=\"6\" fill=\"%s\"/><text x=\"%d\" y=\"%d\">your robot → <tspan "
                    "font-weight=\"700\">%s</tspan></text>",
                 LEFT + 6, ly - 4, kRobot[0], LEFT + 18, ly, s.visitor_cell.c_str());
    std::fprintf(f, "<circle cx=\"%d\" cy=\"%d\" r=\"6\" fill=\"none\" stroke=\"%s\" stroke-width=\"2\"/>"
                    "<text x=\"%d\" y=\"%d\" class=\"m\">yielding</text>\n",
                 LEFT + 196, ly - 4, kYield, LEFT + 208, ly);
    std::fprintf(f, "<text x=\"%d\" y=\"%d\" class=\"m\">%zu robots · %d yield%s · %d collision%s · "
                    "planned in %s ms by space-time A* in C++</text>\n",
                 LEFT, ly + 24, N, s.waits, s.waits == 1 ? "" : "s", s.collisions, s.collisions == 1 ? "" : "s", s.plan_ms.c_str());
    std::fprintf(f, "<text x=\"%d\" y=\"%d\" class=\"m\" text-anchor=\"end\">re-planned %s</text>\n",
                 LEFT + gw, ly, s.stamp.c_str());
    std::fprintf(f, "</svg>\n");
    return std::fclose(f) == 0;
}

}  // namespace svg

// fleet/svg.hpp: renders a fleet plan as a looping, JS-free SVG (CSS keyframes only),
// which GitHub serves inside <img>. The loop plays forward, holds, then runs the plan
// backwards: a reversed collision-free plan is still collision-free.
#pragma once

#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

namespace svg {

struct Theme {
    const char *panel, *stroke, *shelf, *shelf_edge, *grid, *text, *muted;
};
inline constexpr Theme kLight{"#f6f8fa", "#d0d7de", "#d8dee4", "#c4ccd4", "#e6eaef", "#1f2328", "#656d76"};
inline constexpr Theme kDark{"#0d1117", "#30363d", "#21262d", "#30363d", "#161b22", "#e6edf3", "#7d8590"};
// Visitor's robot first (orange), then the rest of the fleet.
inline const char* kRobot[] = {"#fb8f44", "#2f81f7", "#3fb950", "#a371f7", "#d4a72c", "#db61a2"};

struct Shelf { int x, y, w, h; };
struct Scene {
    int W, H;
    std::vector<Shelf> shelves;
    std::vector<int> starts, goals;
    std::vector<std::vector<int>> paths;
    int makespan, collisions;
    std::string plan_ms, stamp;
    unsigned seed;
    std::string visitor_cell;
};

constexpr int CELL = 36, LEFT = 40, TOP = 54, RIGHT = 20, BOTTOM = 46;
constexpr double STEP_S = 0.42;          // seconds per time step
constexpr int HOLD_START = 3, HOLD_END = 7;

inline int px(int c, int W) { return LEFT + (c % W) * CELL + CELL / 2; }
inline int py(int c, int W) { return TOP + (c / W) * CELL + CELL / 2; }

inline bool write(const Scene& s, const Theme& th, const std::string& file) {
    FILE* f = std::fopen(file.c_str(), "w");
    if (!f) return false;
    const int gw = s.W * CELL, gh = s.H * CELL;
    const int width = LEFT + gw + RIGHT, height = TOP + gh + BOTTOM;
    const int T = s.makespan;
    const int frames = HOLD_START + T + HOLD_END + T;  // forward, hold, reverse
    const double dur = frames * STEP_S;
    auto pos = [&](size_t i, int frame) {  // cell of robot i at animation frame
        int t;
        if (frame < HOLD_START) t = 0;
        else if (frame < HOLD_START + T) t = frame - HOLD_START;
        else if (frame < HOLD_START + T + HOLD_END) t = T;
        else t = T - (frame - HOLD_START - T - HOLD_END);
        const auto& p = s.paths[i];
        return p[std::min<int>(t, (int)p.size() - 1)];
    };

    std::fprintf(f,
        "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%d\" height=\"%d\" viewBox=\"0 0 %d %d\" "
        "role=\"img\" aria-label=\"%zu warehouse robots following collision-free paths planned by a C++ "
        "space-time A* planner\">\n",
        width, height, width, height, s.paths.size());
    std::fprintf(f, "<style>\n"
        "text{font-family:ui-monospace,SFMono-Regular,Menlo,Consolas,monospace;fill:%s}\n"
        ".m{fill:%s;font-size:11px}.h{font-size:12px;font-weight:600}\n"
        ".r{animation-duration:%.2fs;animation-iteration-count:infinite;animation-timing-function:linear}\n"
        ".led{animation:blink 1.2s steps(2) infinite}@keyframes blink{50%%{opacity:.25}}\n"
        ".pin{animation:pulse 2.4s ease-in-out infinite;transform-box:fill-box;transform-origin:center}\n"
        "@keyframes pulse{50%%{transform:scale(1.35);opacity:.35}}\n"
        "@media (prefers-reduced-motion:reduce){.r,.led,.pin{animation:none}}\n",
        th.text, th.muted, dur);

    // One keyframe per animation frame, collapsing runs where the robot stands still.
    for (size_t i = 0; i < s.paths.size(); ++i) {
        std::fprintf(f, "@keyframes a%zu{", i);
        int prev = -1;
        for (int fr = 0; fr <= frames; ++fr) {
            int c = pos(i, fr);  // pos(frames) == pos(0): the loop closes on itself
            int nxt = fr < frames ? pos(i, fr + 1) : -2;
            if (c == prev && c == nxt) continue;  // interior of a pause: interpolation handles it
            prev = c;
            std::fprintf(f, "%.3f%%{transform:translate(%dpx,%dpx)}", 100.0 * fr / frames,
                         px(c, s.W), py(c, s.W));
        }
        std::fprintf(f, "}\n.r%zu{animation-name:a%zu}\n", i, i);
    }
    std::fprintf(f, "</style>\n");

    // Panel, header, grid.
    std::fprintf(f, "<rect x=\"0.5\" y=\"0.5\" width=\"%d\" height=\"%d\" rx=\"10\" fill=\"%s\" stroke=\"%s\"/>\n",
                 width - 1, height - 1, th.panel, th.stroke);
    std::fprintf(f, "<text x=\"%d\" y=\"22\" class=\"h\">fleet://warehouse-sim</text>\n", LEFT - 22);
    std::fprintf(f, "<text x=\"%d\" y=\"22\" class=\"m\" text-anchor=\"end\">seed %u · re-planned %s</text>\n",
                 width - RIGHT, s.seed, s.stamp.c_str());
    for (int x = 0; x < s.W; ++x)
        std::fprintf(f, "<text x=\"%d\" y=\"%d\" class=\"m\" text-anchor=\"middle\">%c</text>\n",
                     LEFT + x * CELL + CELL / 2, TOP - 8, 'A' + x);
    for (int y = 0; y < s.H; ++y)
        std::fprintf(f, "<text x=\"%d\" y=\"%d\" class=\"m\" text-anchor=\"end\">%d</text>\n",
                     LEFT - 8, TOP + y * CELL + CELL / 2 + 4, y + 1);
    std::fprintf(f, "<g stroke=\"%s\" stroke-width=\"1\">", th.grid);
    for (int x = 0; x <= s.W; ++x)
        std::fprintf(f, "<line x1=\"%d\" y1=\"%d\" x2=\"%d\" y2=\"%d\"/>", LEFT + x * CELL, TOP, LEFT + x * CELL, TOP + gh);
    for (int y = 0; y <= s.H; ++y)
        std::fprintf(f, "<line x1=\"%d\" y1=\"%d\" x2=\"%d\" y2=\"%d\"/>", LEFT, TOP + y * CELL, LEFT + gw, TOP + y * CELL);
    std::fprintf(f, "</g>\n");
    for (auto& sh : s.shelves)
        std::fprintf(f, "<rect x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\" rx=\"4\" fill=\"%s\" stroke=\"%s\"/>\n",
                     LEFT + sh.x * CELL + 3, TOP + sh.y * CELL + 3, sh.w * CELL - 6, sh.h * CELL - 6,
                     th.shelf, th.shelf_edge);

    // Planned routes (faint) and goals.
    for (size_t i = 0; i < s.paths.size(); ++i) {
        std::fprintf(f, "<polyline fill=\"none\" stroke=\"%s\" stroke-opacity=\"%s\" stroke-width=\"2\" "
                        "stroke-dasharray=\"%s\" stroke-linejoin=\"round\" points=\"",
                     kRobot[i], i ? "0.35" : "0.7", i ? "3 4" : "6 4");
        int prev = -1;
        for (int c : s.paths[i])
            if (c != prev) { std::fprintf(f, "%d,%d ", px(c, s.W), py(c, s.W)); prev = c; }
        std::fprintf(f, "\"/>\n");
        int g = s.goals[i];
        if (i == 0) {
            std::fprintf(f, "<circle class=\"pin\" cx=\"%d\" cy=\"%d\" r=\"13\" fill=\"%s\" fill-opacity=\".25\"/>\n",
                         px(g, s.W), py(g, s.W), kRobot[0]);
            std::fprintf(f, "<circle cx=\"%d\" cy=\"%d\" r=\"6\" fill=\"none\" stroke=\"%s\" stroke-width=\"2\"/>\n",
                         px(g, s.W), py(g, s.W), kRobot[0]);
        } else {
            std::fprintf(f, "<rect x=\"%d\" y=\"%d\" width=\"10\" height=\"10\" fill=\"none\" stroke=\"%s\" "
                            "stroke-width=\"1.5\" transform=\"rotate(45 %d %d)\"/>\n",
                         px(g, s.W) - 5, py(g, s.W) - 5, kRobot[i], px(g, s.W), py(g, s.W));
        }
    }

    // Robots: drawn around the origin, moved by the keyframes.
    for (size_t i = 0; i < s.paths.size(); ++i) {
        int c0 = s.paths[i][0];
        std::fprintf(f, "<g class=\"r r%zu\" transform=\"translate(%d %d)\">"
                        "<rect x=\"-12\" y=\"-12\" width=\"24\" height=\"24\" rx=\"6\" fill=\"%s\"/>"
                        "<rect x=\"-8\" y=\"-8\" width=\"16\" height=\"16\" rx=\"3\" fill=\"none\" "
                        "stroke=\"#ffffff\" stroke-opacity=\".45\"/>"
                        "<circle class=\"led\" cx=\"0\" cy=\"0\" r=\"3\" fill=\"#ffffff\"/></g>\n",
                     i, px(c0, s.W), py(c0, s.W), kRobot[i]);
    }

    // Footer: real numbers from this run.
    std::fprintf(f, "<circle cx=\"%d\" cy=\"%d\" r=\"5\" fill=\"%s\"/>", LEFT - 18, TOP + gh + 27, kRobot[0]);
    std::fprintf(f, "<text x=\"%d\" y=\"%d\" class=\"m\">your robot → %s</text>\n",
                 LEFT - 8, TOP + gh + 31, s.visitor_cell.c_str());
    std::fprintf(f, "<text x=\"%d\" y=\"%d\" class=\"m\" text-anchor=\"end\">space-time A* · %zu robots · "
                    "%d steps · %d collisions · planned in %s ms</text>\n",
                 width - RIGHT, TOP + gh + 31, s.paths.size(), s.makespan, s.collisions, s.plan_ms.c_str());
    std::fprintf(f, "</svg>\n");
    return std::fclose(f) == 0;
}

}  // namespace svg

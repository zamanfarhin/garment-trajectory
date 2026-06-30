#include <stdio.h>
#include <math.h>
#include "render.h"

/* Design language: restrained, low-saturation, generous whitespace.
 * Inspired by Rams/Fukasawa "as little design as possible" principle -
 * the data should read clearly without decoration. */
#define CANVAS_W 980
#define CANVAS_H 620
#define MARGIN_L 70
#define MARGIN_R 220
#define MARGIN_T 70
#define MARGIN_B 80
#define PLOT_W (CANVAS_W - MARGIN_L - MARGIN_R)
#define PLOT_H (CANVAS_H - MARGIN_T - MARGIN_B)

static const char *colors[NUM_COUNTRIES] = {
    "#2b6f5a", /* Bangladesh - muted green */
    "#5a4a8f", /* Vietnam - muted violet */
    "#b06a2b", /* India - muted ochre */
    "#7a7a7a"  /* Cambodia - neutral grey */
};

static double max_share(CountryTrajectory traj[NUM_COUNTRIES]) {
    double m = 0.0;
    for (int i = 0; i < NUM_COUNTRIES; i++)
        for (int y = 0; y < NUM_YEARS; y++)
            if (traj[i].export_share[y] > m) m = traj[i].export_share[y];
    return m;
}

static double px_x(int year_index) {
    return MARGIN_L + (double)year_index / (NUM_YEARS - 1) * PLOT_W;
}

static double px_y(double share, double max_val) {
    return MARGIN_T + PLOT_H - (share / max_val) * PLOT_H;
}

static void write_path(FILE *f, CountryTrajectory *traj, double max_val,
                        const char *color, double opacity, const char *dash) {
    fprintf(f, "<path d=\"M");
    for (int y = 0; y < NUM_YEARS; y++) {
        fprintf(f, " %.1f,%.1f%s", px_x(y), px_y(traj->export_share[y], max_val),
                y == 0 ? "" : " L");
    }
    fprintf(f, "\" fill=\"none\" stroke=\"%s\" stroke-width=\"2.5\" "
               "stroke-opacity=\"%.2f\" stroke-linecap=\"round\" "
               "stroke-linejoin=\"round\"%s/>\n",
            color, opacity, dash ? dash : "");
}

void render_svg(const char *filename,
                 Country countries[NUM_COUNTRIES],
                 CountryTrajectory baseline[NUM_COUNTRIES],
                 CountryTrajectory education[NUM_COUNTRIES]) {
    FILE *f = fopen(filename, "w");
    if (!f) { fprintf(stderr, "could not open %s for writing\n", filename); return; }

    double max_val = max_share(baseline);
    double max_val2 = max_share(education);
    if (max_val2 > max_val) max_val = max_val2;
    max_val *= 1.12; /* headroom */

    fprintf(f, "<svg viewBox=\"0 0 %d %d\" xmlns=\"http://www.w3.org/2000/svg\" "
               "font-family=\"Helvetica, Arial, sans-serif\">\n", CANVAS_W, CANVAS_H);
    fprintf(f, "<rect width=\"%d\" height=\"%d\" fill=\"#fafaf8\"/>\n", CANVAS_W, CANVAS_H);

    /* Title block */
    fprintf(f, "<text x=\"%d\" y=\"34\" font-size=\"19\" fill=\"#1a1a1a\" "
               "font-weight=\"600\">Global Apparel Export Share, 2025-2045</text>\n", MARGIN_L);
    fprintf(f, "<text x=\"%d\" y=\"54\" font-size=\"12.5\" fill=\"#6b6b6b\">"
               "Solid: baseline trajectory   ·   Dashed: Bangladesh education &amp; infrastructure investment scenario"
               "</text>\n", MARGIN_L);

    /* Gridlines (horizontal only, light) */
    int grid_steps = 5;
    for (int g = 0; g <= grid_steps; g++) {
        double val = max_val * g / grid_steps;
        double y = px_y(val, max_val);
        fprintf(f, "<line x1=\"%d\" y1=\"%.1f\" x2=\"%d\" y2=\"%.1f\" "
                   "stroke=\"#e3e1da\" stroke-width=\"1\"/>\n",
                MARGIN_L, y, MARGIN_L + PLOT_W, y);
        fprintf(f, "<text x=\"%d\" y=\"%.1f\" font-size=\"11\" fill=\"#8a8a8a\" "
                   "text-anchor=\"end\">%.1f%%</text>\n", MARGIN_L - 10, y + 4, val);
    }

    /* X axis labels every 5 years */
    for (int y = 0; y < NUM_YEARS; y += 5) {
        fprintf(f, "<text x=\"%.1f\" y=\"%d\" font-size=\"11\" fill=\"#8a8a8a\" "
                   "text-anchor=\"middle\">%d</text>\n",
                px_x(y), MARGIN_T + PLOT_H + 22, START_YEAR + y);
    }
    /* baseline axis line */
    fprintf(f, "<line x1=\"%d\" y1=\"%d\" x2=\"%d\" y2=\"%d\" stroke=\"#c9c7bd\" "
               "stroke-width=\"1\"/>\n", MARGIN_L, MARGIN_T + PLOT_H,
            MARGIN_L + PLOT_W, MARGIN_T + PLOT_H);

    /* Annotation: Rana Plaza / LDC graduation markers for context */
    /* (kept minimal - a single small tick, no heavy callout box) */

    for (int i = 0; i < NUM_COUNTRIES; i++) {
        write_path(f, &baseline[i], max_val, colors[i], 0.55, NULL);
        write_path(f, &education[i], max_val, colors[i], 0.95,
                    " stroke-dasharray=\"6,4\"");
    }

    /* Legend, right side, vertically stacked, minimal */
    double legend_y = MARGIN_T + 10;
    for (int i = 0; i < NUM_COUNTRIES; i++) {
        double ly = legend_y + i * 34;
        fprintf(f, "<line x1=\"%d\" y1=\"%.1f\" x2=\"%d\" y2=\"%.1f\" "
                   "stroke=\"%s\" stroke-width=\"3\"/>\n",
                MARGIN_L + PLOT_W + 24, ly, MARGIN_L + PLOT_W + 48, ly, colors[i]);
        fprintf(f, "<text x=\"%d\" y=\"%.1f\" font-size=\"13\" fill=\"#2a2a2a\">%s</text>\n",
                MARGIN_L + PLOT_W + 56, ly + 4, countries[i].name);
        double baseline_end = baseline[i].export_share[NUM_YEARS - 1];
        double edu_end = education[i].export_share[NUM_YEARS - 1];
        fprintf(f, "<text x=\"%d\" y=\"%.1f\" font-size=\"10.5\" fill=\"#8a8a8a\">"
                   "%.1f%% -&gt; %.1f%% (base) / %.1f%% (edu)</text>\n",
                MARGIN_L + PLOT_W + 24, ly + 17,
                countries[i].export_share_2025, baseline_end, edu_end);
    }

    /* Footer note */
    fprintf(f, "<text x=\"%d\" y=\"%d\" font-size=\"10\" fill=\"#9a9a9a\">"
               "Model: weighted competitiveness index (cost, tariff exposure, skill, "
               "infrastructure, automation vulnerability). Illustrative, not a forecast."
               "</text>\n", MARGIN_L, CANVAS_H - 16);

    fprintf(f, "</svg>\n");
    fclose(f);
}

# garment-trajectory

A small C simulation modeling how Bangladesh's share of the global apparel
export market could evolve over 20 years, depending on whether the country
makes a sustained investment in technical education and infrastructure.

Built in C with zero dependencies. Outputs an SVG chart directly from the
simulation, no plotting library involved.

## Why

Bangladesh's garment sector is the country's economic backbone: roughly
82% of total exports, ~11% of GDP, and 4.4 million direct jobs, with
ripple effects touching close to a tenth of the national population. That
dominance has been built almost entirely on low labor cost. Vietnam,
meanwhile, has been climbing the value chain through better infrastructure,
trade-bloc access (CPTPP, EVFTA), and higher workforce skill.

The model asks a simple question: if Bangladesh's main lever has been cheap
labor, and that advantage erodes as automation and new low-cost entrants
arrive, what happens to its export share over 20 years under the current
trajectory versus a scenario where the country invests heavily in technical
and vocational education?

This is not a forecast. It's a structural argument made legible: cost
advantage is a depleting asset, skill investment compounds.

## How it works

- `sim.c` / `sim.h` — country parameters (wage, wage growth, skill index,
  tariff exposure, automation vulnerability, infrastructure quality) and a
  simple weighted competitiveness index. As the simulation advances, the
  weight on skill/infrastructure rises relative to raw cost, reflecting
  that automation risk increasingly favors countries that can move up the
  value chain rather than just stay cheap. Market share each year drifts
  toward relative competitiveness with inertia, since real sourcing
  relationships shift gradually, not instantly.
- `render.c` / `render.h` — writes the simulation output directly to SVG.
  No charting library: paths, gridlines, and labels are computed and
  written by hand. Design is intentionally restrained (muted palette,
  minimal gridlines, no chart-junk) in the spirit of Dieter Rams' "as
  little design as possible."
- `main.c` — runs both scenarios (baseline and education-push), prints a
  summary table to the terminal, and writes `garment_trajectory.svg`.

## Build & run

```
gcc -Wall -Wextra -std=c11 -lm -o garment_sim main.c sim.c render.c
./garment_sim
```

Outputs a terminal summary table and `garment_trajectory.svg`.

## Data sources

Initial parameters anchored to 2025 figures from WTO, BGMEA, Bangladesh
Bank, and reporting on FY2024-2025 trade data:

- Bangladesh: ~82% of exports, ~11% of GDP, 4.4M direct jobs, min wage
  ~$107-133/mo, 37% US reciprocal tariff (2025), LDC graduation Nov 2026,
  WTO estimate of 60% of RMG jobs at automation risk by 2040 absent
  sector evolution.
- Vietnam: higher wage base, CPTPP/EVFTA trade access, up to 25% US
  tariff exposure on RMG in 2025-2026 trade actions.

Parameters for skill index, infrastructure quality, and automation
vulnerability are illustrative estimates, not official statistics — the
model is a structural argument, not a precise prediction.

## Limitations

This is a deliberately simple weighted-index model, not a general
equilibrium or econometric forecast. It doesn't account for currency
movements, demand-side shifts in global apparel consumption, climate
shocks, or political instability (which has materially affected Bangladesh
RMG output in 2024-2025). Treat the output as a way to reason about
direction and magnitude, not as point predictions.

#include <stdio.h>
#include <string.h>
#include <math.h>
#include "sim.h"

/*
 * Real-world anchored parameters (see project README for sources):
 * - Bangladesh: ~82% of exports are RMG, ~11% of GDP, 4.4M direct jobs,
 *   wage ~$107-133/mo, facing 37% US tariff, LDC graduation Nov 2026,
 *   high automation vulnerability per WTO (60% of jobs by 2040 at risk
 *   without sector evolution).
 * - Vietnam: higher wages, higher skill/infra index, CPTPP + EVFTA access,
 *   but exposed to up to 25% US tariffs on RMG in 2025-2026 trade actions.
 * - India: large domestic market cushion, moderate skill growth, growing
 *   technical textile push.
 * - Cambodia: lowest-cost entrant, similar dynamic to early Bangladesh,
 *   minimal infra/skill investment so far.
 */
void init_countries(Country countries[NUM_COUNTRIES]) {
    Country c[NUM_COUNTRIES] = {
        {
            .name = "Bangladesh",
            .export_share_2025 = 7.9,
            .wage_usd_month = 120.0,
            .wage_growth_rate = 0.06,
            .skill_index = 0.25,
            .skill_growth_rate = 0.010,  /* slow baseline investment */
            .tariff_rate = 0.37,
            .automation_vuln = 0.60,
            .infra_quality = 0.35
        },
        {
            .name = "Vietnam",
            .export_share_2025 = 6.5,
            .wage_usd_month = 280.0,
            .wage_growth_rate = 0.07,
            .skill_index = 0.55,
            .skill_growth_rate = 0.025,
            .tariff_rate = 0.25,
            .automation_vuln = 0.40,
            .infra_quality = 0.65
        },
        {
            .name = "India",
            .export_share_2025 = 3.5,
            .wage_usd_month = 160.0,
            .wage_growth_rate = 0.05,
            .skill_index = 0.40,
            .skill_growth_rate = 0.020,
            .tariff_rate = 0.20,
            .automation_vuln = 0.45,
            .infra_quality = 0.50
        },
        {
            .name = "Cambodia",
            .export_share_2025 = 1.8,
            .wage_usd_month = 200.0,
            .wage_growth_rate = 0.05,
            .skill_index = 0.20,
            .skill_growth_rate = 0.008,
            .tariff_rate = 0.19,
            .automation_vuln = 0.55,
            .infra_quality = 0.30
        }
    };
    memcpy(countries, c, sizeof(c));
}

/* Competitiveness score: rewards low cost and tariff exposure but
 * increasingly rewards skill/infra as automation risk rises.
 * This is intentionally a simple weighted index, not a structural model -
 * weights chosen to reflect that as automation threat compounds,
 * skill becomes the dominant term over raw wage advantage. */
static double competitiveness(const Country *c, int year_index) {
    double cost_factor = 1.0 / (1.0 + c->wage_usd_month / 100.0);
    double tariff_factor = 1.0 - c->tariff_rate;
    double automation_pressure = (double)year_index / (NUM_YEARS - 1);
    double skill_weight = 0.3 + 0.5 * automation_pressure; /* grows 0.3 -> 0.8 */
    double cost_weight = 1.0 - skill_weight;

    double skill_term = c->skill_index * (1.0 - c->automation_vuln * automation_pressure)
                         + c->infra_quality * 0.3;
    double cost_term = cost_factor * tariff_factor;

    return cost_weight * cost_term + skill_weight * skill_term;
}

void run_simulation(Country countries[NUM_COUNTRIES],
                     CountryTrajectory trajectories[NUM_COUNTRIES],
                     ScenarioType scenario) {
    Country sim[NUM_COUNTRIES];
    memcpy(sim, countries, sizeof(sim));

    /* Education push scenario: Bangladesh (index 0) triples its skill
     * growth rate and lifts infra investment, simulating a sustained
     * national push into technical/vocational training - this is the
     * core "what if" lever of the project. */
    if (scenario == SCENARIO_EDUCATION_PUSH) {
        sim[0].skill_growth_rate *= 3.2;
        sim[0].infra_quality += 0.02; /* will compound via small annual nudge below */
    }

    double raw_scores[NUM_COUNTRIES][NUM_YEARS];
    double total_share = 0.0;
    for (int i = 0; i < NUM_COUNTRIES; i++) total_share += sim[i].export_share_2025;

    for (int year = 0; year < NUM_YEARS; year++) {
        double score_sum = 0.0;
        for (int i = 0; i < NUM_COUNTRIES; i++) {
            raw_scores[i][year] = competitiveness(&sim[i], year);
            score_sum += raw_scores[i][year];
        }

        for (int i = 0; i < NUM_COUNTRIES; i++) {
            double relative_strength = raw_scores[i][year] / score_sum;
            /* Market share drifts toward relative competitiveness strength,
             * with inertia (existing share carries weight) so shifts are
             * gradual rather than instantaneous - matches how apparel
             * sourcing relationships actually move (slowly, contractually). */
            double inertia = 0.85;
            double target_share = relative_strength * total_share;
            if (year == 0) {
                trajectories[i].export_share[year] = sim[i].export_share_2025;
            } else {
                trajectories[i].export_share[year] =
                    inertia * trajectories[i].export_share[year - 1] +
                    (1.0 - inertia) * target_share;
            }
            trajectories[i].competitiveness[year] = raw_scores[i][year];
        }

        /* advance state for next year */
        for (int i = 0; i < NUM_COUNTRIES; i++) {
            sim[i].wage_usd_month *= (1.0 + sim[i].wage_growth_rate);
            sim[i].skill_index += sim[i].skill_growth_rate;
            if (sim[i].skill_index > 1.0) sim[i].skill_index = 1.0;
            if (scenario == SCENARIO_EDUCATION_PUSH && i == 0 && sim[i].infra_quality < 0.9) {
                sim[i].infra_quality += 0.01;
            }
        }
    }
}

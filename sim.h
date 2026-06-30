#ifndef SIM_H
#define SIM_H

#define NUM_COUNTRIES 4
#define NUM_YEARS 21   /* 2025..2045 inclusive */
#define START_YEAR 2025

typedef struct {
    char name[32];
    double export_share_2025;   /* % of global apparel export market, 2025 */
    double wage_usd_month;      /* current minimum/avg garment wage */
    double wage_growth_rate;    /* annual wage growth, fraction */
    double skill_index;         /* 0-1, technical/education capacity of workforce */
    double skill_growth_rate;   /* annual growth in skill_index under baseline */
    double tariff_rate;         /* effective tariff burden on exports to US/EU */
    double automation_vuln;     /* 0-1, fraction of jobs at automation risk by 2040 */
    double infra_quality;       /* 0-1, logistics/infrastructure index */
} Country;

typedef struct {
    double export_share[NUM_YEARS];
    double competitiveness[NUM_YEARS];
} CountryTrajectory;

typedef enum {
    SCENARIO_BASELINE = 0,
    SCENARIO_EDUCATION_PUSH = 1
} ScenarioType;

void init_countries(Country countries[NUM_COUNTRIES]);
void run_simulation(Country countries[NUM_COUNTRIES],
                     CountryTrajectory trajectories[NUM_COUNTRIES],
                     ScenarioType scenario);

#endif

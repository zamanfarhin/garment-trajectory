#include <stdio.h>
#include "sim.h"
#include "render.h"

static void print_table(Country countries[NUM_COUNTRIES],
                         CountryTrajectory baseline[NUM_COUNTRIES],
                         CountryTrajectory education[NUM_COUNTRIES]) {
    printf("\nGlobal Apparel Export Share -- 20-Year Projection\n");
    printf("==================================================\n\n");
    printf("%-12s %10s %14s %14s %10s\n",
           "Country", "2025", "2045 (base)", "2045 (edu push)", "Delta");
    printf("------------------------------------------------------------------\n");
    for (int i = 0; i < NUM_COUNTRIES; i++) {
        double start = countries[i].export_share_2025;
        double base_end = baseline[i].export_share[NUM_YEARS - 1];
        double edu_end = education[i].export_share[NUM_YEARS - 1];
        printf("%-12s %9.2f%% %13.2f%% %13.2f%% %9.2f%%\n",
               countries[i].name, start, base_end, edu_end, edu_end - base_end);
    }
    printf("\nNote: 'edu push' models Bangladesh tripling its skill-index growth\n");
    printf("rate and steadily raising infrastructure quality, simulating a\n");
    printf("sustained national investment in technical/vocational education.\n");
    printf("All other countries held at baseline trajectories in both runs.\n\n");
}

int main(void) {
    Country countries[NUM_COUNTRIES];
    CountryTrajectory baseline[NUM_COUNTRIES];
    CountryTrajectory education[NUM_COUNTRIES];

    init_countries(countries);
    run_simulation(countries, baseline, SCENARIO_BASELINE);
    run_simulation(countries, education, SCENARIO_EDUCATION_PUSH);

    print_table(countries, baseline, education);

    const char *outfile = "garment_trajectory.svg";
    render_svg(outfile, countries, baseline, education);
    printf("Chart written to %s\n\n", outfile);

    return 0;
}

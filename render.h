#ifndef RENDER_H
#define RENDER_H
#include "sim.h"

void render_svg(const char *filename,
                 Country countries[NUM_COUNTRIES],
                 CountryTrajectory baseline[NUM_COUNTRIES],
                 CountryTrajectory education[NUM_COUNTRIES]);

#endif

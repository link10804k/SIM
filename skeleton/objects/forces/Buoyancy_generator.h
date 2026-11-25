#ifndef BUOYANCY_GENERATOR
#define BUOYANCY_GENERATOR

#include "Force_generator.h"

class Buoyancy_generator : public Force_generator {
public:
	void apply_force(double dt, int index) override {}
};

#endif
#ifndef SPRING_FORCE_GENERATOR_H
#define SPRING_FORCE_GENERATOR_H

#include "Force_generator.h"

class Spring_force_generator : public Force_generator {
public:
	Spring_force_generator(Physics_scene& scene, float k, float rest_length);
	virtual ~Spring_force_generator() = default;

	void apply_force(double dt, int index) override;
private:
	float k;
	float rest_length;
};

#endif
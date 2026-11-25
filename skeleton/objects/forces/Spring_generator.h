#ifndef SPRING_GENERATOR_H
#define SPRING_GENERATOR_H

#include "Force_generator.h"

#include <vector>

class Spring_generator : public Force_generator {
public:
	Spring_generator(Physics_scene& scene, float k, float rest_length);
	virtual ~Spring_generator() = default;

	void apply_force(double dt, int index) override;
private:
	// N objetos
	float k;
	float rest_length;

	// N relaciones en un solo objeto
	struct Relation {
		int other_index;
		float k;
		float rest_length;
	};
	std::vector<Relation>* relations = nullptr;
};

#endif
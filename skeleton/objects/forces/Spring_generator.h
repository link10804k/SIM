#ifndef SPRING_GENERATOR_H
#define SPRING_GENERATOR_H

#include "Force_generator.h"

#include "../../globals.h"

#include <vector>

class Spring_generator : public Force_generator {
public:
	Spring_generator(Physics_scene& scene);
	virtual ~Spring_generator();

	void apply_force(double dt, int index) override;

	void add_spring(int p1, int p2, float k, float rest_length, float damp);
private:
	struct Relation {
		int other_index;
		float k;
		float rest_length;

		// 0: no amortiguado, 1: críticamento amortiguado, <1: subamortiguado, >1: sobreamortiguado
		float damp;
	};
	//using vr = std::vector<Relation>[MAX_PARTICLES];
	std::vector<Relation>* relations;
};

#endif
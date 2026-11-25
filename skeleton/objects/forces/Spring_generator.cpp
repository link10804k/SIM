#include "Spring_generator.h"

#include "../../utils/memory_allocator.h"
#include "../../globals.h"

Spring_generator::Spring_generator(Physics_scene& scene, float k, float rest_length) : Force_generator(scene), k(k), rest_length(rest_length) {
	relations = (std::vector<Relation>*)mem_alloc::heap_alloc(sizeof(std::vector<Relation>) * MAX_PARTICLES);
}

void Spring_generator::apply_force(double dt, int index) {
	for (Relation r : relations[index]) {

	}
}
#include "Spring_force_generator.h"

Spring_force_generator::Spring_force_generator(Physics_scene& scene, float k, float rest_length) : Force_generator(scene), k(k), rest_length(rest_length) {

}

void Spring_force_generator::apply_force(double dt, int index) {

}
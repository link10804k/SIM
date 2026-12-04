#include "Simple_gravity_generator.h"

#include "../../scenes/Physics_scene.h"

Simple_gravity_generator::Simple_gravity_generator(Physics_scene& scene, int index, float gravity_force) 
	: Force_generator(scene, index), gravity_force(gravity_force) {}

void Simple_gravity_generator::apply_force(double dt, int index) {
	scene.particles->forc.y[index] += gravity_force * scene.particles->mas[index];
}
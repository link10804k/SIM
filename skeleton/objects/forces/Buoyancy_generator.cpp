#include "Buoyancy_generator.h"

#include "../../scenes/Physics_scene.h"

#include <numbers>

Buoyancy_generator::Buoyancy_generator(Physics_scene& scene, int index, Vector3D pos, Vector3D size, float liquid_density) 
	: Force_generator(scene, index), pos(pos), size(size), liquid_density(liquid_density) {}

void Buoyancy_generator::apply_force(double dt, int index) {
	Vector3D part_pos = { scene.particles->tr.pos.x[index], scene.particles->tr.pos.y[index], scene.particles->tr.pos.z[index] };
	if (part_pos.x >= pos.x - size.x / 2 && part_pos.x <= pos.x + size.x / 2
		&& part_pos.y >= pos.y - size.y / 2 && part_pos.y <= pos.y + size.y / 2
		&& part_pos.z >= pos.z - size.z / 2 && part_pos.z <= pos.z + size.z / 2) 
	{
		float immersion_coef = ((pos.y + size.y / 2) - scene.particles->tr.pos.y[index]) / scene.particles->radius / 2 + 0.5;
		scene.particles->forc.y[index] += immersion_coef * liquid_density * std::pow(scene.particles->radius, 3) * std::numbers::pi;
	}
}
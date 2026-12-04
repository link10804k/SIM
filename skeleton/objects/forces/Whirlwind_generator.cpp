#include "Whirlwind_generator.h"

#include "../../scenes/Physics_scene.h"

Whirlwind_generator::Whirlwind_generator(Physics_scene& scene, int index, float k1, float k2, Vector3D pos, float radius)
	: Wind_generator(scene, index, k1, k2, pos, radius, Vector3D(0, 0, 0)) { }

void Whirlwind_generator::apply_force(double dt, int index) {
	if (((pos + Vector3D(radius, radius, radius)) - Vector3D(scene.particles->tr.pos.x[index], scene.particles->tr.pos.y[index], scene.particles->tr.pos.z[index])).magnitude() <= radius) {
		Vector3D whirlwind_velocity;

		whirlwind_velocity.x = -(scene.particles->tr.pos.z[index] - (pos.z + radius / 2));
		whirlwind_velocity.y = radius - (scene.particles->tr.pos.y[index] - (pos.y));
		//whirlwind_velocity.y = 0;
		whirlwind_velocity.z = scene.particles->tr.pos.x[index] - (pos.x + radius / 2);
		
		float relative_vel_mag = (whirlwind_velocity - Vector3D(scene.particles->vel.x[index], scene.particles->vel.y[index], scene.particles->vel.z[index])).magnitude();

		scene.particles->forc.x[index] += k1 * (whirlwind_velocity.x - scene.particles->vel.x[index]) + k2 * relative_vel_mag * (whirlwind_velocity.x - scene.particles->vel.x[index]);
		scene.particles->forc.y[index] += k1 * (whirlwind_velocity.y - scene.particles->vel.y[index]) + k2 * relative_vel_mag * (whirlwind_velocity.y - scene.particles->vel.y[index]);
		scene.particles->forc.z[index] += k1 * (whirlwind_velocity.z - scene.particles->vel.z[index]) + k2 * relative_vel_mag * (whirlwind_velocity.z - scene.particles->vel.z[index]);
	}
}
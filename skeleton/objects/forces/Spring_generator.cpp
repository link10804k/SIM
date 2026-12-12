#include "Spring_generator.h"

#include <Windows.h>

#include "../../utils/memory_allocator.h"
#include "../../utils/Vector3D.h"
#include "../../globals.h"

#include "../../scenes/Physics_scene.h"

Spring_generator::Spring_generator(Physics_scene& scene, int index) : Force_generator(scene, index) {
	relations = (std::vector<Relation>*)mem_alloc::heap_alloc(sizeof(std::vector<Relation>) * MAX_PARTICLES);
	//relations = new std::vector<Relation>[MAX_PARTICLES];
	//for (int i = 0; i < MAX_PARTICLES; ++i) {
	//	relations[i] = std::vector<Relation>();
	//	relations[i].push_back(Relation(i, i, i));
	//}
		

	//relations = new vr;
}

Spring_generator::~Spring_generator() {
	mem_alloc::heap_free(relations);

	//delete[] relations;
}

void Spring_generator::apply_force(double dt, int index) {
	for (const Relation& r : relations[index]) {
		Vector3D dist =
			Vector3D(scene.particles->tr.pos.x[r.other_index], scene.particles->tr.pos.y[r.other_index], scene.particles->tr.pos.z[r.other_index])
			- Vector3D(scene.particles->tr.pos.x[index], scene.particles->tr.pos.y[index], scene.particles->tr.pos.z[index]);

		float delta_x = dist.magnitude() - r.rest_length;
		Vector3 force = dist.normalize() * delta_x * r.k;
		Vector3 force1 = force - r.damp1 * Vector3(scene.particles->vel.x[index], scene.particles->vel.y[index], scene.particles->vel.z[index]);
		Vector3 force2 = -force - r.damp2 * Vector3(scene.particles->vel.x[r.other_index], scene.particles->vel.y[r.other_index], scene.particles->vel.z[r.other_index]);
		
		scene.particles->forc.x[index] += force1.x;
		scene.particles->forc.y[index] += force1.y;
		scene.particles->forc.z[index] += force1.z;

		if (scene.particles->subscribed_force_gens[r.other_index][gen_index]) {
			scene.particles->forc.x[r.other_index] += force2.x;
			scene.particles->forc.y[r.other_index] += force2.y;
			scene.particles->forc.z[r.other_index] += force2.z;
		}
	}
}

void Spring_generator::add_spring(int p1, int p2, float k, float rest_length, float damp) {
	float bc1 = 2 * std::sqrtf(k * scene.particles->mas[p1]);
	float bc2 = 2 * std::sqrtf(k * scene.particles->mas[p2]);

	if (p1 < p2) {
		if (scene.particles->subscribed_force_gens[p1][gen_index]) {
			relations[p1].push_back(Relation(p2, k, rest_length, damp * bc1, damp * bc2));
		}
		else {
			relations[p2].push_back(Relation(p1, k, rest_length, damp * bc2, damp * bc1));
		}
	}
	else {
		if (scene.particles->subscribed_force_gens[p2][gen_index]) {
			relations[p2].push_back(Relation(p1, k, rest_length, damp * bc2, damp * bc1));
		}
		else {
			relations[p1].push_back(Relation(p2, k, rest_length, damp * bc1, damp * bc2));
		}
	}
}
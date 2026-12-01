#include "Scene4.h"

void Scene4::init() {
	// Crear generadores de fuerzas
	add_force_generator<Simple_gravity_generator>(-50.0f);
	add_force_generator<Spring_generator>();

	// Muelle entre dos partículas
	int p1 = add_particle(Vector3(-20, 20, 0), Vector3(0, 0, 0), 0.98f, 1, 1000, Vector4(1, 0, 0, 1), { false, true });
	int p2 = add_particle(Vector3(20, 20, 0), Vector3(0, 0, 0), 0.98f, 1, 1000, Vector4(0, 0, 1, 1), { false, true });

	add_spring(p1, p2, 10, 35, 1);

	// Muelle entre una partícula estática y una normal
	int p4 = add_particle(Vector3(0, 20, 0), Vector3(0, 0, 0), 0.98f, 1, 1000, Vector4(0, 1, 0, 1), { true, true });
	int p3 = add_particle(Vector3(0, 50, 0), Vector3(0, 0, 0), 0.98f, 1, 1000, Vector4(0, 1, 1, 1), { false, false });

	add_spring(p3, p4, 100, 30, 1);

	set_active_force_generator(0, true);
	set_active_force_generator(1, true);
}

void Scene4::cleanup() {

}

void Scene4::scene_update(double dt) {

}

void Scene4::keyPress(unsigned char key, const physx::PxTransform& cameraTransform) {

}
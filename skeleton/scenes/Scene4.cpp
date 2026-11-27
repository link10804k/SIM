#include "Scene4.h"

void Scene4::init() {
	// Crear generadores de fuerzas
	add_force_generator<Simple_gravity_generator>(-50.0f);
	add_force_generator<Spring_generator>();

	int p1 = add_particle(Vector3(-20, 20, 0), Vector3(0, 0, 0), 0.98f, 1, 10, Vector4(1, 0, 0, 1), { true, true });
	int p2 = add_particle(Vector3(20, 20, 0), Vector3(0, 0, 0), 0.98f, 1, 10, Vector4(0, 1, 0, 1), { true, true });

	add_spring(p1, p2, 1, 10);
}

void Scene4::cleanup() {

}

void Scene4::scene_update(double dt) {

}

void Scene4::keyPress(unsigned char key, const physx::PxTransform& cameraTransform) {

}
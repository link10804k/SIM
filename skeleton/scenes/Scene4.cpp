#include "Scene4.h"

void Scene4::init() {
	// Crear generadores de fuerzas
	const int gravity_gen = add_force_generator<Simple_gravity_generator>(-50.0f);
	const int spring_gen = add_force_generator<Spring_generator>();
	const int buoyancy_gen = add_force_generator<Buoyancy_generator>(Vector3D(0, 0, 0), Vector3D(50, 50, 50), 1.0f);

	set_active_force_generator(gravity_gen, true);
	set_active_force_generator(spring_gen, true);
	set_active_force_generator(buoyancy_gen, true);
}

void Scene4::cleanup() {

}

void Scene4::scene_update(double dt) {

}

void Scene4::keyPress(unsigned char key, const physx::PxTransform& cameraTransform) {
	switch (key) {
	case 'm': {
		// Muelle entre dos partículas
		const int p1 = add_particle(Vector3(-20, 20, 0), Vector3(0, 0, 0), 0.98f, 1, 1000, Vector4(1, 0, 0, 1), { false, true });
		const int p2 = add_particle(Vector3(20, 20, 0), Vector3(0, 0, 0), 0.98f, 1, 1000, Vector4(0, 0, 1, 1), { false, true });

		add_spring(p1, p2, 100, 20, 0.1);

		// Muelle entre una partícula estática y una normal
		const int p4 = add_particle(Vector3(0, 20, 0), Vector3(0, 0, 0), 0.98f, 1, 1000, Vector4(0, 1, 0, 1), { true, true });
		const int p3 = add_particle(Vector3(0, 50, 0), Vector3(0, 0, 0), 0.98f, 1, 1000, Vector4(0, 1, 1, 1), { false, false });

		add_spring(p3, p4, 5, 30, 0.1);
		break;
	}
	case 'o': {
		const int p1 = add_particle(Vector3(-20, 50, 0), Vector3(0, 0, 0), 0.98f, 1, 1000, Vector4(1, 0, 0, 1), { true, false, true });
		const int p2 = add_particle(Vector3(20, 50, 0), Vector3(0, 0, 0), 0.98f, 1, 1000, Vector4(0, 0, 1, 1), { true, false, true });
		break;
	}
	}
}
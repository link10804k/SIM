#ifndef BUOYANCY_GENERATOR
#define BUOYANCY_GENERATOR

#include "Force_generator.h"

#include "../../utils/Vector3D.h"

class Buoyancy_generator : public Force_generator {
public:
	Buoyancy_generator(Physics_scene& scene, int index, Vector3D pos, Vector3D size, float liquid_density = 1.0f);
	virtual ~Buoyancy_generator() = default;

	void apply_force(double dt, int index) override;
private:
	Vector3D pos;
	Vector3D size;
	float liquid_density;
};

#endif
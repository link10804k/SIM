#ifndef SCENE4_H
#define SCENE4_H

#include "Physics_scene.h"

class Scene4 : public Physics_scene {
public:
	using Physics_scene::Physics_scene;
	virtual ~Scene4() = default;

	void init() override;
	void cleanup() override;
	void scene_update(double dt) override;
	void keyPress(unsigned char key, const physx::PxTransform& cameraTransform) override;
private:
	void generate_particles();
};

#endif

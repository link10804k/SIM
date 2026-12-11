#ifndef PHYSICS_SCENE_H
#define PHYSICS_SCENE_H

#include "../Scene.h"
#include "../RenderUtils.hpp"

#include "../globals.h"

#include "../objects/particle_systems/Particle_system.h"
#include "../objects/particle_systems/Stream_particle_system.h"
#include "../objects/particle_systems/Fog_particle_system.h"

#include "../objects/forces/Force_generator.h"
#include "../objects/forces/Simple_gravity_generator.h"
#include "../objects/forces/Wind_generator.h"
#include "../objects/forces/Whirlwind_generator.h"
#include "../objects/forces/Explosion_generator.h"

#include "../objects/forces/Buoyancy_generator.h"

#include "../objects/forces/Spring_generator.h"

#include <memory>
#include <array>
#include <type_traits>

class Physics_scene : public Scene {
    friend class Stream_particle_generator;
    friend class Fog_particle_generator;

    friend class Simple_gravity_generator;
    friend class Wind_generator;
    friend class Whirlwind_generator;
    friend class Explosion_generator;

    friend class Buoyancy_generator;
    
    friend class Spring_generator;
public:
    Physics_scene(std::string name);
    virtual ~Physics_scene();

    void update(double dt) final override;

    int add_particle(Vector3 p, Vector3 v, float d, float m, float l, Vector4 c, std::array<bool, MAX_FORCE_GENERATORS> force_gens_to_subscribe);
    void kill_all_particles();

    template<typename T, typename ...Ts>
    requires std::is_base_of_v<Particle_system, T>
    inline int add_particle_system(Ts... args) {
        if (num_particle_systems < MAX_PARTICLE_SYSTEMS) {
            particle_systems[num_particle_systems] = std::make_unique<T>(T(*this, std::forward<Ts>(args)...));
            return num_particle_systems++;
        }
    }

    template<typename T, typename ...Ts>
    requires std::is_base_of_v<Force_generator, T>
    inline int add_force_generator(Ts... args) {
        if (num_force_generators < MAX_FORCE_GENERATORS) {
            force_generators[num_force_generators] = std::make_unique<T>(T(*this, num_force_generators, std::forward<Ts>(args)...));
            return num_force_generators++;
        }
    }

    template<>
    inline int add_force_generator<Spring_generator>() {
        if (num_force_generators < MAX_FORCE_GENERATORS) {
            force_generators[num_force_generators] = std::make_unique<Spring_generator>(*this, num_force_generators);
            spring_generator = (Spring_generator*)force_generators[num_force_generators].get();

            return num_force_generators++;
        }
    }

    inline void add_spring(int p1, int p2, float k, float rest_length, float damp) {
        assert(spring_generator != nullptr);
        spring_generator->add_spring(p1, p2, k, rest_length, damp);
    }

    void set_active_force_generator(int index, bool active);
    void toggle_active_force_generator(int index);
    void reset_force_generator(int index);
protected:
    virtual void scene_update(double dt) = 0;
private:
    // Partículas
    int num_particles = 0;

    class Index_stack {
    private:
        int circular_stack[MAX_PARTICLES];
        int ini = 0;
        int fin = 0;
    public:
        void reset() {
            ini = 0;
            fin = 0;
        }
        void push(int index) {
            circular_stack[fin] = index;
            fin = (fin + 1) % MAX_PARTICLES;
        }
        int top() const {
            assert(size() > 0);
            return circular_stack[ini];
        }
        void pop() {
            assert(size() > 0);
            ini = (ini + 1) % MAX_PARTICLES;
        }
        int size() const { // TODO: Refactorizar Index_stack::size()
            if (fin < ini) {
                return fin + MAX_PARTICLES - ini;
            }
            return fin - ini;
        }
    };

    struct Quaternion_array {
        float x[MAX_PARTICLES], y[MAX_PARTICLES], z[MAX_PARTICLES], w[MAX_PARTICLES];
    };

    struct Vector3_array {
        float x[MAX_PARTICLES], y[MAX_PARTICLES], z[MAX_PARTICLES];
    };

    struct Vector4_array {
        float x[MAX_PARTICLES], y[MAX_PARTICLES], z[MAX_PARTICLES], w[MAX_PARTICLES];
    };

    struct Transform_array {
        Quaternion_array qua;
        Vector3_array pos;
    };

    struct Particles_struct {
        Transform_array tr;
        Vector3_array vel;
        Vector3_array forc;
        Vector3_array acc;
        float dam[MAX_PARTICLES];
        float mas[MAX_PARTICLES];
        float wmas[MAX_PARTICLES];
        float lif[MAX_PARTICLES];
        bool act[MAX_PARTICLES];
        Vector4_array col;
        bool subscribed_force_gens[MAX_PARTICLES][MAX_FORCE_GENERATORS];

        static constexpr float radius = 2.5f;

        Index_stack free_particle_index_stack;
    }; 
    Particles_struct* particles;

    physx::PxShape* particle_shape = CreateShape(physx::PxSphereGeometry(0.2f));

    void integrate(double dt, int index);

    // Sistemas de partículas
    int num_particle_systems = 0;
    std::unique_ptr<Particle_system> particle_systems[MAX_PARTICLE_SYSTEMS];
    bool act_particle_sys[MAX_PARTICLE_SYSTEMS];

    // Generadores de fuerzas
    int num_force_generators = 0;
    std::unique_ptr<Force_generator> force_generators[MAX_FORCE_GENERATORS];
    bool act_force_gens[MAX_FORCE_GENERATORS];

    //template<typename T>
    //typelist<T> get_typelist() {
    //    return typelist<T>;
    //}
    //
    //template<typename T, typename... Ts>
    //auto get_typelist(Ts ...args) {
    //    return push_front<get_typelist(Ts...), T>;
    //}

    // Muelles
    Spring_generator* spring_generator = nullptr; // NO HACER DELETE

    // Render
    void render(int count);

    float* positions;
    float* colors;
};

#endif
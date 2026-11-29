#include "Physics_scene.h"

#include <cmath>
#include <immintrin.h>
#include <cassert>
#include "../utils/memory_allocator.h"

Physics_scene::Physics_scene(std::string name) : Scene(name) {
    //particles_struct = std::make_unique<Particles_struct>();
    particles = (Particles_struct*)mem_alloc::heap_alloc(sizeof(Particles_struct));
    positions = new float[3 * MAX_PARTICLES];
    colors = new float[4 * MAX_PARTICLES];

    memset(particles->act, false, sizeof(particles->act));
    memset(act_force_gens, false, sizeof(act_force_gens));
    memset(act_particle_sys, false, sizeof(act_particle_sys));
}

Physics_scene::~Physics_scene() {
    mem_alloc::heap_free(particles);
    delete[] positions;
    delete[] colors;
}

//#include <iostream>
void Physics_scene::update(double dt) {
    scene_update(dt);

    int particles_removed = 0;

    memset(positions, 0, sizeof(positions));
    memset(colors, 0, sizeof(colors));
    int count = 0;

    // Sistemas de partículas
    for (int i = 0; i < num_particle_systems; ++i) {
        particle_systems[i]->update();
    }

    for (int i = 0; i < MAX_PARTICLES; ++i) {
        if (particles->act[i]) {
            // Eliminar partículas expiradas
            particles->lif[i] -= dt;
            if (particles->lif[i] <= 0) {
                particles->act[i] = false;
                ++particles_removed;
                particles->free_particle_index_stack.push(i);
                continue;
            }

            // Aplicar fuerzas
            for (int j = 0; j < num_force_generators; ++j) {
                if (act_force_gens[j] && particles->subscribed_force_gens[i][j])
                    force_generators[j]->apply_force(dt, i);
            }

            // Integrar
            integrate(dt, i);

            // Limpiar acumulador de fuerzas
            particles->forc.x[i] = 0;
            particles->forc.y[i] = 0;
            particles->forc.z[i] = 0;

            // Insertar en array para el renderizado
            positions[count * 3] = particles->tr.pos.x[i];
            positions[count * 3 + 1] = particles->tr.pos.y[i];
            positions[count * 3 + 2] = particles->tr.pos.z[i];

            colors[count * 4] = particles->col.x[i];
            colors[count * 4 + 1] = particles->col.y[i];
            colors[count * 4 + 2] = particles->col.z[i];
            colors[count * 4 + 3] = particles->col.w[i];

            ++count;
        }
    }
    num_particles -= particles_removed;

    // Renderizado
    render(count);

    //std::cout << "Num Particles: " << num_particles << "\n";
    //std::cout << "Particles: " << num_particles+particles_removed << "\nParticles removed: " << particles_removed << "\nParticles now: " << num_particles << "\n";
}

int Physics_scene::add_particle(Vector3 p, Vector3 v, float d, float m, float l, Vector4 c, std::array<bool, MAX_FORCE_GENERATORS> force_gens_to_subscribe) {
    if (num_particles >= MAX_PARTICLES) return -1;

    int index;
    if (particles->free_particle_index_stack.size() > 0) {
        index = particles->free_particle_index_stack.top();
        particles->free_particle_index_stack.pop();
    }
    else index = num_particles;

    particles->tr.pos.x[index] = p.x;
    particles->tr.pos.y[index] = p.y;
    particles->tr.pos.z[index] = p.z;

    particles->tr.qua.x[index] = 0;
    particles->tr.qua.y[index] = 0;
    particles->tr.qua.z[index] = 0;
    particles->tr.qua.w[index] = 1;

    particles->vel.x[index] = v.x;
    particles->vel.y[index] = v.y;
    particles->vel.z[index] = v.z;

    particles->forc.x[index] = 0.0f;
    particles->forc.y[index] = 0.0f;
    particles->forc.z[index] = 0.0f;

    particles->acc.x[index] = 0.0f;
    particles->acc.y[index] = 0.0f;
    particles->acc.z[index] = 0.0f;

    particles->dam[index] = d;

    particles->mas[index] = m;
    particles->wmas[index] = 1.0f / m;

    particles->lif[index] = l;

    particles->act[index] = true;

    particles->col.x[index] = c.x;
    particles->col.y[index] = c.y;
    particles->col.z[index] = c.z;
    particles->col.w[index] = c.w;

    for (int i = 0; i < MAX_FORCE_GENERATORS; ++i)
        particles->subscribed_force_gens[index][i] = force_gens_to_subscribe[i];

    ++num_particles;
    return index;
}

void Physics_scene::kill_all_particles() {
    memset(particles->act, false, sizeof(particles->act));
    num_particles = 0;
}

void Physics_scene::integrate(double dt, int index) {
    // TODO: usar simd (con la representación actual complicado, quizás hacer if (index % 8 == 0))
    // Integrador Euler Semi-implícito
    // Aplicación de la fuerza acumulada
    particles->acc.x[index] = particles->forc.x[index] * particles->wmas[index];
    particles->acc.y[index] = particles->forc.y[index] * particles->wmas[index];
    particles->acc.z[index] = particles->forc.z[index] * particles->wmas[index];

    particles->vel.x[index] = particles->vel.x[index] + (particles->acc.x[index] * dt);
    particles->vel.y[index] = particles->vel.y[index] + (particles->acc.y[index] * dt);
    particles->vel.z[index] = particles->vel.z[index] + (particles->acc.z[index] * dt);
    
    particles->tr.pos.x[index] = particles->tr.pos.x[index] + (particles->vel.x[index] * dt);
    particles->tr.pos.y[index] = particles->tr.pos.y[index] + (particles->vel.y[index] * dt);
    particles->tr.pos.z[index] = particles->tr.pos.z[index] + (particles->vel.z[index] * dt);
    
    // Damping
    particles->vel.x[index] = particles->vel.x[index] * std::pow(particles->dam[index], dt);
    particles->vel.y[index] = particles->vel.y[index] * std::pow(particles->dam[index], dt);
    particles->vel.z[index] = particles->vel.z[index] * std::pow(particles->dam[index], dt);

    // Cargar 8 valores de velocidad
    //__m256 avx_vel_x = _mm256_loadu_ps(&vel.x[i]);
    //__m256 avx_vel_y = _mm256_loadu_ps(&vel.y[i]);
    //__m256 avx_vel_z = _mm256_loadu_ps(&vel.z[i]);
    //
    // Cargar 8 valores de aceleración
    //__m256 avx_acc_x = _mm256_loadu_ps(&acc.x[i]);
    //__m256 avx_acc_y = _mm256_loadu_ps(&acc.y[i]);
    //__m256 avx_acc_z = _mm256_loadu_ps(&acc.z[i]);
}

void Physics_scene::set_active_force_generator(int index, bool active) {
    assert(index >= 0 && index < MAX_FORCE_GENERATORS);
    act_force_gens[index] = active;
}

void Physics_scene::toggle_active_force_generator(int index) {
    assert(index >= 0 && index < MAX_FORCE_GENERATORS);
    act_force_gens[index] = !act_force_gens[index];
}

void Physics_scene::reset_force_generator(int index) {
    assert(index >= 0 && index < MAX_FORCE_GENERATORS);
    force_generators[index]->reset();
}

void Physics_scene::render(int count) {
    startRender(GetCamera()->getEye(), GetCamera()->getDir());
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_LIGHTING);
    glPointSize(5.0f);
    glEnableClientState(GL_VERTEX_ARRAY);
    glVertexPointer(3, GL_FLOAT, 0, positions);
    glEnableClientState(GL_COLOR_ARRAY);
    glColorPointer(4, GL_FLOAT, 0, colors);
    glDrawArrays(GL_POINTS, 0, count);
    glDisableClientState(GL_COLOR_ARRAY);
    glDisableClientState(GL_VERTEX_ARRAY);
    glEnable(GL_LIGHTING);
    glDisable(GL_BLEND);
    finishRender();
}
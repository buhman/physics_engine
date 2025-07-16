#include "physics/particle.hpp"

namespace demo::ballistic {

  enum struct projectile_type {
    NONE,
    PISTOL,
    ARTILLERY,
    FIREBALL,
    LASER
  };

  struct projectile
  {
    physics::particle particle;
    projectile_type type;
    uint32_t start_time;

    void draw()
    {
    }
  };

  constexpr int max_projectiles = 32;
  projectile projectiles[max_projectiles];
  projectile_type current_projectile_type;

  void init()
  {
    current_projectile_type = PISTOL;

    for (int i = 0; i < max_projectiles; i++) {
      projectiles[i].type = projectile_type::NONE;
    }
  }

  void fire()
  {
    projectile * projectile;

    for (int i = 0; i < max_projectiles; i++) {
      projectile = &projectiles[i];
      if (projectile->type == UNUSED)
        break;
    }

    if (i >= max_projectiles)
      return; // too many projectiles

    switch (current_projectile_type) {
    case projectile_type::PISTOL:
      projectile->particle.inverse_mass = 1.0f / 2.0f;
      projectile->particle.velocity = vec3(0.0f, 0.0f, 35.0f);
      projectile->particle.acceleration = vec3(0.0f, -1.0f, 0.0f);
      projectile->particle.damping = 0.99f;
      break;
    case projectile_type::ARTILLERY:
      projectile->particle.inverse_mass = 1.0f / 1.0f;
      projectile->particle.velocity = vec3(0.0f, 30.0f, 40.0f);
      projectile->particle.acceleration = vec3(0.0f, -20.0f, 0.0f);
      projectile->particle.damping = 0.99f;
      break;
    case projectile_type::FIREBALL:
      projectile->particle.inverse_mass = 1.0f / 10.0f;
      projectile->particle.velocity = vec3(0.0f, 0.0f, 10.0f);
      projectile->particle.acceleration = vec3(0.0f, 0.6f, 0.0f);
      projectile->particle.damping = 0.9f;
      break;
    case projectile_type::LASER:
      projectile->particle.inverse_mass = 1.0f / 0.1f;
      projectile->particle.velocity = vec3(0.0f, 0.0f, 100.0f);
      projectile->particle.acceleration = vec3(0.0f, 0.0f, 0.0f);
      projectile->particle.damping = 0.99f;
      break;
    }

    projectile->particle.position = vec3(0.0f, 1.5f, 0.0f);
    //projectile->start_time = FIXME;
    projectile->type = current_projectile_type;
    //projectile->particle.clear_accumulator(); FIXME
  }

  void update()
  {
    float duration = 1.0f / 60.0f;

    for (int i = 0; i < max_projectiles; i++) {
      projectile * projectile = &projectiles[i];
      if (projectile->type == projectile_type::UNUSED)
        continue;

      projectile->integrate(duration);
    }
  }

  void draw()
  {
  }
}

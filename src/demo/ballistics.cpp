#include "math/float_types.hpp"
#include "math/transform.hpp"

#include "platform/graphics_primitive.hpp"

#include "physics/particle.hpp"

#include "demo/ballistics.hpp"

namespace demo {

  void ballistics::projectile::draw(ta_parameter_writer& writer, const mat4x4& trans)
  {
    const vec3 color(1.0, 1.0, 1.0);
    draw_cube(writer, trans * translate(particle.position) * scale(1.f), color);
  }

  void ballistics::init()
  {
    current_projectile_type = projectile_type::ARTILLERY;

    for (int i = 0; i < max_projectiles; i++) {
      projectiles[i].type = projectile_type::NONE;
    }
  }

  void ballistics::fire()
  {
    projectile * projectile;

    int i;
    for (i = 0; i < max_projectiles; i++) {
      projectile = &projectiles[i];
      if (projectile->type == projectile_type::NONE)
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
    default:
      break;
    }

    projectile->particle.position = vec3(0.0f, 1.5f, 0.0f);
    //projectile->start_time = FIXME;
    projectile->type = current_projectile_type;
    //projectile->particle.clear_accumulator(); FIXME
    projectile->particle.force_accum = vec3(0, 0, 0);
  }

  void ballistics::update()
  {
    float duration = 1.0f / 60.0f;

    for (int i = 0; i < max_projectiles; i++) {
      projectile * projectile = &projectiles[i];
      if (projectile->type == projectile_type::NONE)
        continue;

      projectile->particle.integrate(duration);

      if (projectile->particle.position.z > 200.0f ||
          projectile->particle.position.y < 0.0f) {
        projectile->type = projectile_type::NONE;
      }
    }
  }

  void ballistics::draw(ta_parameter_writer& writer, const mat4x4& trans)
  {
    draw_grid(writer, trans * translate(vec3(0, 0, 50)) * scale(vec3(20, 10, 100)));

    for (int i = 0; i < max_projectiles; i++) {
      projectile * projectile = &projectiles[i];
      if (projectile->type == projectile_type::NONE)
        continue;

      projectile->draw(writer, trans);
    }
  }
}

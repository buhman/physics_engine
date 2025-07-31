#include "math/float_types.hpp"
#include "math/transform.hpp"

#include "platform/graphics_primitive.hpp"
#include "platform/font.hpp"

#include "demo/lizard/main.hpp"
#include "demo/lizard/levels.hpp"

#include "texture/igh25_box_top_32.data.h"

#include "assert.h"

extern float alpha_mul;

const int lizard_walking_frames[] = {
  texture::offset::walking_frame0000,
  texture::offset::walking_frame0001,
  texture::offset::walking_frame0002,
  texture::offset::walking_frame0003,
  texture::offset::walking_frame0004,
  texture::offset::walking_frame0005,
  texture::offset::walking_frame0006,
};
const int lizard_walking_frames_count = (sizeof (lizard_walking_frames)) / (sizeof (lizard_walking_frames[0]));

const int lizard_turning_frames[] = {
  texture::offset::turning_frame0000,
  texture::offset::turning_frame0001,
  texture::offset::turning_frame0002,
  texture::offset::turning_frame0003,
  texture::offset::turning_frame0004,
  texture::offset::turning_frame0005,
  texture::offset::turning_frame0006,
};
const int lizard_turning_frames_count = (sizeof (lizard_turning_frames)) / (sizeof (lizard_turning_frames[0]));

int last_drawn_frame;

namespace demo {
  static inline void print_mat4x4(const mat4x4& mat)
  {
    for (int i = 0; i < 4; i++) {
      printf("%f %f %f %f\n", mat[i][0], mat[i][1], mat[i][2], mat[i][3]);
    }
  }

  mat4x4 lizard::init()
  {
    vx = -pi / 4;
    vy = -pi / 4;

    current_level = &demo::igh25_map1_level;

    world::table_build(*current_level);

    lizard_position = {2.5, 1, 2.5};
    //lizard_position = {218.5, 0, 65.5};
    lizard_velocity = {0, 0, 0};

    return view_trans;
  }

  static float sign(float n)
  {
    if (n > 0)
      return 1;
    else
      return -1;
  }

  void lizard::update()
  {
    lizard_rotation *= 0.8;

    lizard_turning_frame += lizard_rotation * 10;

    lizard_heading += lizard_rotation;

    if (abs(lizard_velocity.x) > 0.10)
      lizard_velocity.x = 0.10 * sign(lizard_velocity.x);
    if (abs(lizard_velocity.y) > 0.20)
      lizard_velocity.y = 0.20 * sign(lizard_velocity.y);
    if (abs(lizard_velocity.z) > 0.10)
      lizard_velocity.z = 0.10 * sign(lizard_velocity.z);

    lizard_velocity.x *= 0.8;
    lizard_velocity.y *= 0.99;
    lizard_velocity.z *= 0.8;

    lizard_walking_frame += magnitude(lizard_velocity) * 15;

    world::platform * p = lizard_collide();
    collided = (p != nullptr);
    if (!collided) {
      lizard_velocity.y -= 0.01;
    } else {
      last_platform = p;
      //lizard_position.y -= -lizard_velocity.y;
      float pp = p->position.y + p->scale.y * 0.5;
      //lizard_velocity.y *= 0.1;
      lizard_position.y = pp + 0.5;
    }

    lizard_position.x += lizard_velocity.x;
    lizard_position.y += lizard_velocity.y;
    lizard_position.z += lizard_velocity.z;

    view_trans
      = translate(vec3(0, 0, 3))
      * rotate_x(vy)
      * rotate_y(vx)
      * translate(-lizard_position);
  }

  void lizard::y()
  {
    //lizard_velocity.y += 0.01;
  }

  void lizard::a()
  {
    //lizard_velocity.y -= 0.01;
    if (collided) {
      lizard_velocity.y = 30;
    }
  }

  void lizard::start()
  {
    if (last_platform == nullptr)
      init();
    else {
      lizard_velocity = {0, 0, 0};
      lizard_position = last_platform->position;
      lizard_position.y += 0.5;
    }
  }

  void lizard::ra()
  {
    vx += 0.01f;
  }

  void lizard::la()
  {
    vx -= 0.01f;
  }

  void lizard::ua()
  {
    vy += 0.01f;
  }

  void lizard::da()
  {
    vy -= 0.01f;
  }

  void lizard::x()
  {
    //lizard_rotation += pi * (1.0f / 160);
  }

  void lizard::b()
  {
    //lizard_rotation -= pi * (1.0f / 160);
  }

  void lizard::analog(float dl, float dr, float dx, float dy)
  {
    //float forward = (dr - dl) * -0.001f;
    //alpha_mul += forward;
    float forward = (dr - dl) * -0.1f;
    //vx += forward * 0.5f;

    lizard_velocity.x += -cos(lizard_heading) * forward;
    lizard_velocity.z += sin(lizard_heading) * forward;

    lizard_rotation += -dx * 0.03f;

    //vy += dy * 0.03f;
    //vx += dx * 0.03f;
  }

  world::platform * lizard::lizard_collide()
  {
    world::platform * p = world::table_lookup(lizard_position.x, lizard_position.z);
    if (p == nullptr)
      return nullptr;

    float ym = lizard_position.y - 0.5;
    float yp = lizard_position.y + 0.5;

    float pm = p->position.y - p->scale.y * 0.5;
    float pp = p->position.y + p->scale.y * 0.5;

    if (ym < pp && yp > pm)
      return p;
    else
      return nullptr;
  }

  void lizard::draw_hud(ta_parameter_writer& writer)
  {
    const int title_length = 8;
    const int title_width_2 = (font::ter_u12n.hori_advance * title_length) >> 1;
    const int framebuffer_width_2 = framebuffer::framebuffer.px_width >> 1;
    const int x = framebuffer_width_2 - title_width_2;
    vec3 center_p = vec3(x, 5, 10);

    font::ter_u12n.global(writer);
    font::ter_u12n.draw_string(writer, center_p, "platform", 0xffffffff);

    vec3 status_p = vec3(10, 10, 10);
    /*
    if (collided)
      font::ter_u12n.draw_string(writer, status_p, "collide", 0xffffffff);
    else
      font::ter_u12n.draw_string(writer, status_p, "air", 0xffffffff);
    */

    font::ter_u12n.draw_float(writer, status_p, (float)lizard_position.x, 0xffffffff, 10);
    status_p.y += 12;
    font::ter_u12n.draw_float(writer, status_p, (float)lizard_position.y, 0xffffffff, 10);
    status_p.y += 12;
    font::ter_u12n.draw_float(writer, status_p, (float)lizard_position.z, 0xffffffff, 10);
    //font::ter_u12n.draw_float(writer, status_p, (float)last_drawn_frame, 0xffffffff, 10);
  }

  void lizard::draw_platform(ta_parameter_writer& writer, const mat4x4& trans, const world::platform& p)
  {
    mat4x4 t
      = trans
      * translate(p.position)
      * scale(p.scale);

    draw_textured_cube(writer,
                       t,
                       p.scale,
                       texture::cube_type_1);
  }

  void lizard::draw_lizard(ta_parameter_writer& writer, const mat4x4& trans)
  {
    mat4x4 t
      = trans
      * translate(lizard_position)
      * rotate_y(lizard_heading);

    /*
    draw_icosphere(writer,
                   t,
                   vec3(1, 0.5, 0));
    */
    if (abs(lizard_rotation) > 0.1) {
      int frame = ((int)lizard_turning_frame) % lizard_turning_frames_count;
      if (frame < 0)
        frame = lizard_turning_frames_count + frame;
      last_drawn_frame = frame;

      draw_textured_voxel(writer,
                          t,
                          lizard_turning_frames[frame]);
    } else {
      int frame = ((int)lizard_walking_frame) % lizard_walking_frames_count;
      if (frame < 0)
        frame = lizard_walking_frames_count + frame;
      last_drawn_frame = frame;

      draw_textured_voxel(writer,
                          t,
                          lizard_walking_frames[frame]);
    }
  }

  void lizard::draw(ta_parameter_writer& writer, const mat4x4& _)
  {
    // punch through
    const mat4x4& trans = view_trans;

    draw_hud(writer);
    draw_lizard(writer, trans);

    writer.append<ta_global_parameter::end_of_list>() =
      ta_global_parameter::end_of_list(para_control::para_type::end_of_list);

    // opaque

    //draw_axis(writer, trans * translate(lizard_position));

    for (int i = 0; i < current_level->platforms_length; i++) {
      draw_platform(writer, trans, current_level->platforms[i]);
    }

    writer.append<ta_global_parameter::end_of_list>() =
      ta_global_parameter::end_of_list(para_control::para_type::end_of_list);
  }
}

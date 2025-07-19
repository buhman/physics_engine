#include "math/math.hpp"
#include "holly/framebuffer.hpp"

#include "platform/ta_parameter_presets.hpp"

#define _fsrra(n) (1.0f / (sqrt<float>(n)))

static inline void draw_line(ta_parameter_writer& writer,
                             const vec3& p1,
                             const vec3& p2)
{
  float dy = p2.y - p1.y;
  float dx = p2.x - p1.x;
  float d = _fsrra(dx * dx + dy * dy) * 0.5f;
  float dy1 = dy * d;
  float dx1 = dx * d;

  vec3 ap = { p1.x +  dy1, p1.y + -dx1, p1.z };
  vec3 bp = { p1.x + -dy1, p1.y +  dx1, p1.z };
  vec3 cp = { p2.x + -dy1, p2.y +  dx1, p2.z };
  vec3 dp = { p2.x +  dy1, p2.y + -dx1, p2.z };

  const float intensity = 1.0f;
  quad_type_2(writer,
              ap,
              bp,
              cp,
              dp,
              intensity);
}

static inline vec3 screen_transform(const vec3& v)
{
  float tx = framebuffer::framebuffer.px_width / 2.f;
  float ty = framebuffer::framebuffer.px_height / 2.f;
  float s = framebuffer::framebuffer.px_height / 2.f;

  float z = _fsrra(v.z);
  float z2 = z * z;
  return {(v.x) * s * z2 + tx , (v.y) * s * z2 + ty , z2};
}

static inline void draw_grid(ta_parameter_writer& writer,
                             const mat4x4& trans)
{
  const vec3 color = {0, 1, 1};
  global_polygon_intensity(writer, color);

  for (int i = 1; i < 10; i++) {
    float x = (float)i * 0.1f - 0.5f;

    if (0) {
      vec3 p1 = screen_transform(trans * vec3(x, 0, 0.5));
      vec3 p2 = screen_transform(trans * vec3(x, 0, -0.5));
      draw_line(writer, p1, p2);
    }
    {
      vec3 p1 = screen_transform(trans * vec3(0.5, 0, x));
      vec3 p2 = screen_transform(trans * vec3(-0.5, 0, x));
      draw_line(writer, p1, p2);
    }
  }
}

static inline void draw_axis(ta_parameter_writer& writer,
                             const mat4x4& trans)
{

  vec3 origin = screen_transform(trans * vec3(0, 0, 0));
  vec3 x_axis = screen_transform(trans * vec3(1, 0, 0));
  vec3 y_axis = screen_transform(trans * vec3(0, 1, 0));
  vec3 z_axis = screen_transform(trans * vec3(0, 0, 1));

  global_polygon_intensity(writer, {1, 0, 0});
  draw_line(writer,
            origin,
            x_axis);

  global_polygon_intensity(writer, {0, 1, 0});
  draw_line(writer,
            origin,
            y_axis);

  global_polygon_intensity(writer, {0, 0, 1});
  draw_line(writer,
            origin,
            z_axis);
}

static inline void draw_cube(ta_parameter_writer& writer,
                             const mat4x4& trans,
                             const vec3& color)
{
  static const vec3 position[] = {
    {-1.0, -1.0, 1.0},
    {-1.0, 1.0, 1.0},
    {-1.0, -1.0, -1.0},
    {-1.0, 1.0, -1.0},
    {1.0, -1.0, 1.0},
    {1.0, 1.0, 1.0},
    {1.0, -1.0, -1.0},
    {1.0, 1.0, -1.0},
  };
  const int position_length = (sizeof (position)) / (sizeof (position[0]));

  struct quad {
    int a, b, c, d;
  };

  static const quad quads[] = {
    {0, 1, 3, 2},
    {2, 3, 7, 6},
    {6, 7, 5, 4},
    {4, 5, 1, 0},
    {2, 6, 4, 0},
    {7, 3, 1, 5}
  };

  vec3 cache[position_length];
  for (int i = 0; i < position_length; i++) {
    cache[i] = screen_transform(trans * position[i]);
  }

  global_polygon_intensity(writer, color);

  for (int i = 0; i < 6; i++) {
    const vec3& ap = cache[quads[i].a];
    const vec3& bp = cache[quads[i].b];
    const vec3& cp = cache[quads[i].c];
    const vec3& dp = cache[quads[i].d];

    quad_type_2(writer,
                ap,
                bp,
                cp,
                dp,
                1.0f);
  }
}

#include "ta_parameter_presets.hpp"
#include "math/math.hpp"

#define _fsrra(n) (1.0f / (sqrt<float>(n)))

static inline void draw_line(ta_parameter_writer& writer,
                             const vec3& p1,
                             const vec3& p2,
                             const vec3& color)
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
  return {v.x, v.y, _fsrra(v.z)};
}

static inline void draw_grid(ta_parameter_writer& writer,
                             const mat4x4& trans)
{
  const vec3 color = {0, 1, 0};
  global_polygon_intensity(writer, color);

  for (int i = 1; i < 10; i++) {
    float x = (float)i * 0.1f - 0.5f;

    {
      vec3 p1 = screen_transform(trans * vec3(x, 0.5, 0));
      vec3 p2 = screen_transform(trans * vec3(x, -0.5, 0));
      draw_line(writer, p1, p2, color);
    }
    {
      vec3 p1 = screen_transform(trans * vec3(0.5, x, 0));
      vec3 p2 = screen_transform(trans * vec3(-0.5, x, 0));
      draw_line(writer, p1, p2, color);
    }
  }
}

#include "math/transform.hpp"

#include "platform/graphics_primitive.hpp"

static inline float _intensity(const mat4x4& trans, const vec3& normal)
{
  const vec3 light_vec = {-1, -1, -10};

  vec3 n = normal_multiply(trans, normal);
  float n_dot_l = dot(n, light_vec);
  float intensity = 0.5f;
  if (n_dot_l > 0)
    intensity += 0.5f * n_dot_l * (inverse_length(n) * inverse_length(light_vec));
  return intensity;
}

void draw_cube(ta_parameter_writer& writer,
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
  const int quads_length = (sizeof (quads)) / (sizeof (quads[0]));

  vec3 cache[position_length];
  for (int i = 0; i < position_length; i++) {
    cache[i] = screen_transform(trans * position[i]);
  }

  global_polygon_intensity(writer, color);

  for (int i = 0; i < quads_length; i++) {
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

void draw_icosphere(ta_parameter_writer& writer,
                    const mat4x4& trans,
                    const vec3& color)
{
  static const vec3 position[] = {
    {0.000000, -1.000000, 0.000000},
    {0.723600, -0.447215, 0.525720},
    {-0.276385, -0.447215, 0.850640},
    {-0.894425, -0.447215, 0.000000},
    {-0.276385, -0.447215, -0.850640},
    {0.723600, -0.447215, -0.525720},
    {0.276385, 0.447215, 0.850640},
    {-0.723600, 0.447215, 0.525720},
    {-0.723600, 0.447215, -0.525720},
    {0.276385, 0.447215, -0.850640},
    {0.894425, 0.447215, 0.000000},
    {0.000000, 1.000000, 0.000000},
  };
  const int position_length = (sizeof (position)) / (sizeof (position[0]));
  static const vec3 normal[] = {
    {0.1876, -0.7947, 0.5774},
    {0.6071, -0.7947, -0.0000},
    {-0.4911, -0.7947, 0.3568},
    {-0.4911, -0.7947, -0.3568},
    {0.1876, -0.7947, -0.5774},
    {0.9822, -0.1876, -0.0000},
    {0.3035, -0.1876, 0.9342},
    {-0.7946, -0.1876, 0.5774},
    {-0.7946, -0.1876, -0.5774},
    {0.3035, -0.1876, -0.9342},
    {0.7946, 0.1876, 0.5774},
    {-0.3035, 0.1876, 0.9342},
    {-0.9822, 0.1876, -0.0000},
    {-0.3035, 0.1876, -0.9342},
    {0.7946, 0.1876, -0.5774},
    {0.4911, 0.7947, 0.3568},
    {-0.1876, 0.7947, 0.5774},
    {-0.6071, 0.7947, -0.0000},
    {-0.1876, 0.7947, -0.5774},
    {0.4911, 0.7947, -0.3568},
  };

  struct pn {
    int p, n;
  };

  struct tri {
    int a;
    int b;
    int c;
    int n;
  };

  static const tri tris[] = {
    {0, 1, 2, 0},
    {1, 0, 5, 1},
    {0, 2, 3, 2},
    {0, 3, 4, 3},
    {0, 4, 5, 4},
    {1, 5, 10, 5},
    {2, 1, 6, 6},
    {3, 2, 7, 7},
    {4, 3, 8, 8},
    {5, 4, 9, 9},
    {1, 10, 6, 10},
    {2, 6, 7, 11},
    {3, 7, 8, 12},
    {4, 8, 9, 13},
    {5, 9, 10, 14},
    {6, 10, 11, 15},
    {7, 6, 11, 16},
    {8, 7, 11, 17},
    {9, 8, 11, 18},
    {10, 9, 11, 19},
  };
  const int tris_length = (sizeof (tris)) / (sizeof (tris[0]));

  static vec3 position_cache[position_length];
  for (int i = 0; i < position_length; i++) {
    position_cache[i] = screen_transform(trans * position[i]);
  }

  global_polygon_intensity(writer, color);

  for (int i = 0; i < tris_length; i++) {
    const vec3& ap = position_cache[tris[i].a];
    const vec3& bp = position_cache[tris[i].b];
    const vec3& cp = position_cache[tris[i].c];
    const float& intensity = _intensity(trans, normal[tris[i].n]);

    tri_type_2(writer,
               ap,
               bp,
               cp,
               intensity);
  }
}

void draw_plane(ta_parameter_writer& writer,
                const vec3& k,
                const vec3& n,
                const mat4x4& trans,
                const vec3& color)
{
  static const vec3 position[] = {
    {-1.000000, 0.000000,  1.000000},
    { 1.000000, 0.000000,  1.000000},
    {-1.000000, 0.000000, -1.000000},
    { 1.000000, 0.000000, -1.000000},
  };

  //const vec3 normal = {0.0000 1.0000 0.0000};

  vec3 u = {0, 1, 0};
  if (dot(u, n) > 0.7071f) u = {0, 0, 1};
  vec3 r = normalize(cross(u, n));
  u = normalize(cross(n, r));

  mat4x4 m = {
    r.x, n.x, u.x, k.x,
    r.y, n.y, u.y, k.y,
    r.z, n.z, u.z, k.z,
    0, 0, 0, 1
  };
  mat4x4 t = trans * m;

  vec3 ap = screen_transform(t * position[0]);
  vec3 bp = screen_transform(t * position[1]);
  vec3 cp = screen_transform(t * position[3]);
  vec3 dp = screen_transform(t * position[2]);

  global_polygon_intensity(writer, color);
  quad_type_2(writer,
              ap,
              bp,
              cp,
              dp,
              1.0f);
}

void draw_halfspace(ta_parameter_writer& writer,
                    const vec3& k,
                    const vec3& n,
                    const mat4x4& trans,
                    const vec3& color)
{
  static const vec3 position[] = {
    {-1.000000, 0.000000,  1.000000},
    { 1.000000, 0.000000,  1.000000},
    {-1.000000, 0.000000, -1.000000},
    { 1.000000, 0.000000, -1.000000},
  };

  const vec3 red = {0.906, 0.369, 0.373};

  //const vec3 normal = {0.0000 1.0000 0.0000};

  vec3 u = {0, 1, 0};
  if (dot(u, n) > 0.7071f) u = {0, 0, 1};
  vec3 r = normalize(cross(u, n));
  u = normalize(cross(n, r));

  mat4x4 m = {
    r.x, n.x, u.x, k.x,
    r.y, n.y, u.y, k.y,
    r.z, n.z, u.z, k.z,
    0, 0, 0, 1
  };
  mat4x4 t = trans * m;

  vec3 ap = screen_transform(t * position[0]);
  vec3 bp = screen_transform(t * position[1]);
  vec3 cp = screen_transform(t * position[3]);
  vec3 dp = screen_transform(t * position[2]);

  global_polygon_intensity(writer,
                           color,
                           isp_tsp_instruction_word::culling_mode::cull_if_negative);
  quad_type_2(writer,
              ap,
              bp,
              cp,
              dp,
              1.0f);

  global_polygon_intensity(writer,
                           red,
                           isp_tsp_instruction_word::culling_mode::cull_if_positive);
  quad_type_2(writer,
              ap,
              bp,
              cp,
              dp,
              1.0f);
}

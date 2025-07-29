#include "demo/lizard/world.hpp"

namespace demo {

  world::platform level1_platforms[] = {
    {
      .position = vec3(   7.500,    0.000,    7.500),
      .scale    = vec3(   3.000,    1.000,    3.000),
    },
    {
      .position = vec3(  12.500,    0.000,    7.500),
      .scale    = vec3(   3.000,    1.000,    3.000),
    },
    {
      .position = vec3(  17.500,    0.000,    7.500),
      .scale    = vec3(   3.000,    1.000,    3.000),
    },
    {
      .position = vec3(  12.500,    0.000,   12.500),
      .scale    = vec3(   3.000,    1.000,    3.000),
    },
  };
  world::level level1_level = {
    .platforms = level1_platforms,
    .platforms_length = (sizeof (level1_platforms)) / (sizeof (world::platform)),
  };

}

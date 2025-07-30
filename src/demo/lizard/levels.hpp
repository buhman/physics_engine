#include "demo/lizard/world.hpp"

namespace demo {

  world::platform level1_platforms[] = {
    {
      .position = vec3(  23.500,  -28.000,    7.500),
      .scale    = vec3(   5.000,    1.000,    5.000),
    },
    {
      .position = vec3(  30.500,  -35.000,    7.500),
      .scale    = vec3(   5.000,    1.000,    5.000),
    },
    {
      .position = vec3(  37.500,  -42.000,    7.500),
      .scale    = vec3(   5.000,    1.000,    5.000),
    },
    {
      .position = vec3(  44.500,  -51.000,    7.500),
      .scale    = vec3(   5.000,    1.000,    5.000),
    },
    {
      .position = vec3(  51.500,  -58.000,    7.500),
      .scale    = vec3(   5.000,    1.000,    5.000),
    },
    {
      .position = vec3(  59.500,  -66.000,    7.500),
      .scale    = vec3(   5.000,    1.000,    5.000),
    },
    {
      .position = vec3(  68.500,  -77.000,    7.500),
      .scale    = vec3(   5.000,    1.000,    5.000),
    },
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
      .position = vec3(  77.500,  -91.000,    9.500),
      .scale    = vec3(   5.000,    1.000,    5.000),
    },
    {
      .position = vec3(  12.500,    0.000,   12.500),
      .scale    = vec3(   3.000,    1.000,    3.000),
    },
    {
      .position = vec3(  39.500,    3.000,   18.500),
      .scale    = vec3(  37.000,    1.000,   13.000),
    },
    {
      .position = vec3(  84.500, -101.000,   15.500),
      .scale    = vec3(   5.000,    1.000,    5.000),
    },
    {
      .position = vec3(   8.500,    1.000,   18.500),
      .scale    = vec3(   5.000,    1.000,    5.000),
    },
    {
      .position = vec3(  91.500, -109.000,   22.500),
      .scale    = vec3(   5.000,    1.000,    5.000),
    },
    {
      .position = vec3(  14.500,    2.000,   24.500),
      .scale    = vec3(   5.000,    1.000,    5.000),
    },
    {
      .position = vec3(  28.500,    4.000,   45.500),
      .scale    = vec3(   7.000,    1.000,   37.000),
    },
    {
      .position = vec3(  41.500,    2.000,   45.500),
      .scale    = vec3(   7.000,    1.000,   37.000),
    },
    {
      .position = vec3(  53.500,    0.000,   45.500),
      .scale    = vec3(   7.000,    1.000,   37.000),
    },
    {
      .position = vec3(  20.500,    3.000,   30.500),
      .scale    = vec3(   5.000,    1.000,    5.000),
    },
    {
      .position = vec3(  98.500, -117.000,   31.500),
      .scale    = vec3(   5.000,    1.000,    5.000),
    },
    {
      .position = vec3( 106.500, -117.000,   52.500),
      .scale    = vec3(  29.000,    1.000,   29.000),
    },
    {
      .position = vec3(  14.500,   -2.000,   73.500),
      .scale    = vec3(  11.000,    1.000,    3.000),
    },
    {
      .position = vec3(  27.500,   -2.000,   73.500),
      .scale    = vec3(  11.000,    1.000,    3.000),
    },
    {
      .position = vec3(  40.500,   -2.000,   73.500),
      .scale    = vec3(  11.000,    1.000,    3.000),
    },
    {
      .position = vec3(  53.500,   -2.000,   73.500),
      .scale    = vec3(  11.000,    1.000,    3.000),
    },
    {
      .position = vec3(  66.500,   -2.000,   73.500),
      .scale    = vec3(  11.000,    1.000,    3.000),
    },
    {
      .position = vec3(  27.500,   -5.000,   91.500),
      .scale    = vec3(  41.000,    1.000,   21.000),
    },
  };
  world::level level1_level = {
    .platforms = level1_platforms,
    .platforms_length = (sizeof (level1_platforms)) / (sizeof (world::platform)),
  };

}

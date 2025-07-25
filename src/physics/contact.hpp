#include "math/float_types.hpp"
#include "physics/body.hpp"

namespace physics {

  struct contact {
    rigid_body * body[2];

    float restitution;
    float friction;

    vec3 contact_point;
    vec3 contact_normal;
    float penetration;
  };
}

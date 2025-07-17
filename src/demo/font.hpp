#include <stdint.h>

#include "math/float_types.hpp"

#include "holly/ta_parameter.hpp"

namespace font {

  struct face {
    uint32_t texture_size;
    uint32_t texture_offset;
    int16_t texture_width;
    int16_t texture_height;
    int8_t hori_advance;
    int8_t width;
    int8_t height;
    int8_t row_stride;

    void global(ta_parameter_writer& writer) const;

    void draw_glyph(ta_parameter_writer& writer,
                    const vec3& p,
                    int c,
                    uint32_t base_color) const;
  };

  extern const face ter_u12n;
}

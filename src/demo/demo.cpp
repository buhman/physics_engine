#include "assert.h"
#include "interrupt.hpp"
//#include "aica/aica.hpp"

#include "holly/holly.hpp"
#include "holly/ta_bits.hpp"
#include "holly/region_array.hpp"
#include "holly/background.hpp"
#include "holly/core_bits.hpp"
#include "holly/core.hpp"
#include "holly/framebuffer.hpp"
#include "holly/texture_memory_alloc9.hpp"
#include "holly/ta_fifo_texture_memory_transfer.hpp"
#include "holly/ta_fifo_polygon_converter.hpp"

#include "ta_parameter_presets.hpp"

#include "printf/printf.h"

void vbr100()
{
  serial::string("vbr100\n");
  interrupt_exception();
}

void vbr400()
{
  serial::string("vbr400\n");
  interrupt_exception();
}

static volatile int ta_in_use = 0;
static volatile int core_in_use = 0;
static volatile int next_frame = 0;
static volatile int framebuffer_ix = 0;
static volatile int next_frame_ix = 0;

static inline void graphics_interrupt(uint32_t istnrm)
{
  if (istnrm & istnrm::v_blank_in) {
    system.ISTNRM = istnrm::v_blank_in;

    next_frame = 1;
    holly.FB_R_SOF1 = texture_memory_alloc.framebuffer[next_frame_ix].start;
    holly.FB_R_SOF2 = texture_memory_alloc.framebuffer[next_frame_ix].start;
  }

  if (istnrm & istnrm::end_of_render_tsp) {
    system.ISTNRM = istnrm::end_of_render_tsp
                  | istnrm::end_of_render_isp
                  | istnrm::end_of_render_video;

    next_frame_ix = framebuffer_ix;
    framebuffer_ix += 1;
    if (framebuffer_ix >= 3) framebuffer_ix = 0;

    core_in_use = 0;
  }

  if (istnrm & istnrm::end_of_transferring_opaque_list) {
    system.ISTNRM = istnrm::end_of_transferring_opaque_list;

    core_in_use = 1;
    core_start_render2(texture_memory_alloc.region_array.start,
                       texture_memory_alloc.isp_tsp_parameters.start,
                       texture_memory_alloc.background[0].start,
                       texture_memory_alloc.framebuffer[framebuffer_ix].start,
                       framebuffer::framebuffer.px_width);

    ta_in_use = 0;
  }
}

static bool inside_interrupt = false;

void vbr600()
{
  assert(inside_interrupt == false);
  inside_interrupt = true;
  uint32_t sr;
  asm volatile ("stc sr,%0" : "=r" (sr));
  sr |= sh::sr::imask(15);
  asm volatile ("ldc %0,sr" : : "r" (sr));

  if (sh7091.CCN.EXPEVT == 0 && sh7091.CCN.INTEVT == 0x320) { // Holly
    uint32_t istnrm = system.ISTNRM;
    uint32_t isterr = system.ISTERR;

    if (isterr) {
      serial::string("isterr: ");
      serial::integer<uint32_t>(system.ISTERR);
    }

    graphics_interrupt(istnrm);
  } else if (sh7091.CCN.EXPEVT == 0 && sh7091.CCN.INTEVT == 0x360) { // AICA
    //wait(); aica_sound.common.mcire = (1 << 6); // interrupt timer A

    //scene::current_scene->interrupt();
  } else {
    serial::string("vbr600\n");
    interrupt_exception();
  }

  sr &= ~sh::sr::imask(15);
  asm volatile ("ldc %0,sr" : : "r" (sr));
  inside_interrupt = false;
}

void draw(ta_parameter_writer& writer)
{
  global_polygon_intensity(writer, {1.0, 0.0, 0.0});

  quad_type_2(writer,
              {10, 10, 1},
              {90, 10, 1},
              {90, 90, 1},
              {10, 90, 1},
              1.0);

  writer.append<ta_global_parameter::end_of_list>() =
    ta_global_parameter::end_of_list(para_control::para_type::end_of_list);
}

void main()
{
  serial::init(0);

  core_init();
  framebuffer::scaler_init();

  // read
  while (spg_status::vsync(holly.SPG_STATUS));
  while (!spg_status::vsync(holly.SPG_STATUS));

  system.LMMODE0 = 1; // 32-bit address space
  system.LMMODE1 = 1; // 32-bit address space

  int length = texture_memory_alloc.framebuffer[2].start;
  ta_fifo_texture_memory_transfer::zeroize(&ta_fifo_texture_memory[0 / 4],
                                           length,
                                           0x00c0bebc);
  ta_fifo_texture_memory_transfer::zeroize(&ta_fifo_texture_memory[length / 4],
                                           720 * 480 * 2,
                                           0xc5f7c5f7);

  framebuffer::spg_set_mode_640x480_vga();
  framebuffer::init(640, 480,
                    texture_memory_alloc.framebuffer[0].start);
  core_param_init(texture_memory_alloc.region_array.start,
                  texture_memory_alloc.isp_tsp_parameters.start,
                  texture_memory_alloc.background[0].start,
                  framebuffer::framebuffer.px_width);

  holly.SOFTRESET = softreset::pipeline_soft_reset
		  | softreset::ta_soft_reset;
  holly.SOFTRESET = 0;

  uint32_t ta_alloc
    = ta_alloc_ctrl::pt_opb::no_list
    | ta_alloc_ctrl::tm_opb::no_list
    | ta_alloc_ctrl::t_opb::no_list
    | ta_alloc_ctrl::om_opb::no_list
    | ta_alloc_ctrl::o_opb::_32x4byte;

  struct opb_size opb_size = {
      .opaque = 32 * 4,
      .opaque_modifier = 0,
      .translucent = 0,
      .translucent_modifier = 0,
      .punch_through = 0
  };


  background_parameter2(texture_memory_alloc.background[0].start,
                        0x110012);

  region_array_multipass(framebuffer::framebuffer.tile_width(),
                         framebuffer::framebuffer.tile_height(),
                         &opb_size,
                         1,
                         texture_memory_alloc.region_array.start,
                         texture_memory_alloc.object_list.start);

  static uint8_t op_buf[1024 * 1024] __attribute__((aligned(32)));
  ta_parameter_writer writer(op_buf, (sizeof (op_buf)));

  interrupt_init();

  system.IML6NRM = istnrm::end_of_render_tsp
                 | istnrm::v_blank_in
                 | istnrm::end_of_transferring_opaque_list;

  while (1) {
    writer.offset = 0;
    draw(writer);

    while (ta_in_use);
    while (core_in_use);
    ta_in_use = 1;
    ta_polygon_converter_init2(texture_memory_alloc.isp_tsp_parameters.start,
                               texture_memory_alloc.isp_tsp_parameters.end,
                               texture_memory_alloc.object_list.start,
                               texture_memory_alloc.object_list.end,
                               opb_size.total(),
                               ta_alloc,
                               framebuffer::framebuffer.tile_width(),
                               framebuffer::framebuffer.tile_height());

    ta_polygon_converter_writeback(writer.buf, writer.offset);
    ta_polygon_converter_transfer(writer.buf, writer.offset);

    while (next_frame == 0);
    next_frame = 0;
  }
}

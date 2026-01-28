#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/pgmspace.h>
#include <stdio.h>
#include <string.h>

#include "uart.h"
#include "queue.h"
#include "utils.h"

/* clang-format off */
static PROGMEM const char heartbeat_code[]{
  0x00, 0x00, 0x80, 0x04, 0x00, 0x00, 0x00, 0x00,
  0x00,
};

static PROGMEM const char idle_code[]{
  0x00, 0x00, 0x20, 0x40, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char break_start_code[]{
  0x00, 0x00, 0x20, 0x40, 0x00, 0x20, 0x00, 0x00,
  0x40, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x10, 0x20, 0x00, 0x10, 0x00, 0x00,
};

static PROGMEM const char break_hold_code[]{
  0x00, 0x00, 0x20, 0x40, 0x00, 0x20, 0x00, 0x00,
};

static PROGMEM const char stop_start_code[]{
  0x00, 0x00, 0x20, 0x40, 0x00, 0x40, 0x00, 0x00,
  0x80, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x20, 0x40, 0x00, 0x40, 0x00, 0x00,
};

static PROGMEM const char stop_hold_code[]{
  0x00, 0x00, 0x20, 0x40, 0x00, 0x40, 0x00, 0x00,
};

static PROGMEM const char f3_start_code[]{
  0x00, 0x00, 0x60, 0x00, 0x00, 0x80, 0x04, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 0x40,
  0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char f3_hold_code[]{
  0x00, 0x00, 0x60, 0x40, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char f4_start_code[]{
  0x00, 0x40, 0x00, 0x00, 0x80, 0x04, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x40, 0x20, 0x40, 0x00,
  0x00, 0x00, 0x00,
};

static PROGMEM const char f4_hold_code[]{
  0x00, 0x40, 0x20, 0x40, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char menu_start_code[]{
  0x40, 0x00, 0x00, 0x80, 0x04, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x40, 0x00, 0x20, 0x40, 0x00, 0x00,
  0x00, 0x00,
};

static PROGMEM const char menu_hold_code[]{
  0x40, 0x00, 0x20, 0x40, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char system_start_code[]{
  0x20, 0x00, 0x00, 0x40, 0x02, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x10, 0x00, 0x10, 0x20, 0x00, 0x00,
  0x00, 0x00,
};

static PROGMEM const char system_hold_code[]{
  0x20, 0x00, 0x20, 0x40, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char f5_start_code[]{
  0x00, 0x00, 0x80, 0x04, 0x00, 0x00, 0x00, 0x00,
  0x20, 0x00, 0x00, 0x40, 0x02, 0x00, 0x00, 0x00,
  0x00, 0x10,
};

static PROGMEM const char f5_hold_code[]{
  0x00, 0x00, 0x80, 0x04, 0x00, 0x00, 0x00, 0x00,
  0x20
};

static PROGMEM const char f6_start_code[]{
  0x00, 0x00, 0x80, 0x04, 0x00, 0x00, 0x00, 0x00,
  0x40, 0x00, 0x00, 0x80, 0x04, 0x00, 0x00, 0x00,
  0x00, 0x40,
};

static PROGMEM const char f6_hold_code[]{
  0x00, 0x00, 0x80, 0x04, 0x00, 0x00, 0x00, 0x00,
  0x40,
};

static PROGMEM const char f7_start_code[]{
  0x00, 0x00, 0x80, 0x04, 0x00, 0x00, 0x20, 0x00,
  0x00, 0x40, 0x02, 0x00, 0x00, 0x10, 0x00, 0x00,
};

static PROGMEM const char f7_hold_code[]{
  0x00, 0x00, 0x80, 0x04, 0x00, 0x00, 0x20, 0x00,
  0x00,
};

static PROGMEM const char f8_start_code[]{
  0x00, 0x00, 0x80, 0x04, 0x00, 0x00, 0x40, 0x00,
  0x00, 0x80, 0x04, 0x00, 0x00, 0x40, 0x00, 0x00,
};

static PROGMEM const char f8_hold_code[]{
  0x00, 0x00, 0x80, 0x04, 0x00, 0x00, 0x40, 0x00,
  0x00,
};

static PROGMEM const char left_shift_start_code[]{
  0x00, 0x00, 0x20, 0x40, 0x02, 0x00, 0x00, 0x24,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x01, 0x12, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char left_shift_hold_code[]{
  0x00, 0x00, 0x20, 0x40, 0x02, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_0_start_code[]{
  0x00, 0x00, 0x80, 0x04, 0x00, 0x00, 0x00, 0x00,
  0x10, 0x00, 0x00, 0x20, 0x01, 0x00, 0x00, 0x00,
  0x00, 0x04,
};

static PROGMEM const char key_0_hold_code[]{
  0x00, 0x00, 0x80, 0x04, 0x00, 0x00, 0x00, 0x00,
  0x10,
};

static PROGMEM const char key_1_start_code[]{
  0x00, 0x00, 0x20, 0x40, 0x10, 0x00, 0x00, 0x20,
  0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x08, 0x10, 0x04, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_1_hold_code[]{
  0x00, 0x00, 0x20, 0x40, 0x10, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_2_start_code[]{
  0x00, 0x00, 0x20, 0x40, 0x20, 0x00, 0x00, 0x40,
  0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x10, 0x20, 0x10, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_2_hold_code[]{
  0x00, 0x00, 0x20, 0x40, 0x20, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_3_start_code[]{
  0x00, 0x00, 0x20, 0x60, 0x00, 0x00, 0x40, 0x02,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10,
  0x30, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_3_hold_code[]{
  0x00, 0x00, 0x20, 0x60, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_4_start_code[]{
  0x00, 0x00, 0x08, 0x00, 0x00, 0x90, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x08,
  0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_4_hold_code[]{
  0x00, 0x00, 0x28, 0x40, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_5_start_code[]{
  0x00, 0x00, 0x30, 0x00, 0x00, 0x20, 0x01, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x10,
  0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_5_hold_code[]{
  0x00, 0x00, 0x30, 0x40, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_6_start_code[]{
  0x00, 0x20, 0x00, 0x00, 0x40, 0x02, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x10, 0x10, 0x20, 0x00,
  0x00, 0x00, 0x00,
};

static PROGMEM const char key_6_hold_code[]{
  0x00, 0x20, 0x20, 0x040, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_7_start_code[]{
  0x10, 0x00, 0x00, 0x20, 0x01, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x04, 0x00, 0x08, 0x10, 0x00, 0x00,
  0x00, 0x00,
};

static PROGMEM const char key_7_hold_code[]{
  0x10, 0x00, 0x20, 0x40, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_8_start_code[]{
  0x08, 0x00, 0x00, 0x90, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x01, 0x00, 0x04, 0x08, 0x00, 0x00,
  0x00, 0x00,
};

static PROGMEM const char key_8_hold_code[]{
  0x08, 0x00, 0x20, 0x40, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_9_start_code[]{
  0x00, 0x00, 0x80, 0x04, 0x00, 0x00, 0x00, 0x00,
  0x08, 0x00, 0x00, 0x90, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x01,
};

static PROGMEM const char key_9_hold_code[]{
  0x00, 0x00, 0x80, 0x04, 0x00, 0x00, 0x00, 0x00,
  0x08,
};

static PROGMEM const char key_q_start_code[]{
  0x00, 0x00, 0x20, 0x40, 0x08, 0x00, 0x00, 0x90,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x04, 0x08, 0x01, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_q_hold_code[]{
  0x00, 0x00, 0x20, 0x40, 0x08, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_w_start_code[]{
  0x00, 0x00, 0x20, 0x10, 0x00, 0x00, 0x20, 0x01,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08,
  0x14, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_w_hold_code[]{
  0x00, 0x00, 0x20, 0x50, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_e_start_code[]{
  0x00, 0x00, 0x20, 0x08, 0x00, 0x00, 0x90, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04,
  0x09, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_e_hold_code[]{
  0x00, 0x00, 0x20, 0x48, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_r_start_code[]{
  0x00, 0x00, 0x04, 0x00, 0x00, 0x48, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x02, 0x04,
  0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_r_hold_code[]{
  0x00, 0x00, 0x24, 0x40, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_t_start_code[]{
  0x00, 0x10, 0x00, 0x00, 0x20, 0x01, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x04, 0x08, 0x10, 0x00,
  0x00, 0x00, 0x00,
};

static PROGMEM const char key_t_hold_code[]{
  0x00, 0x10, 0x20, 0x40, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_y_start_code[]{
  0x00, 0x08, 0x00, 0x00, 0x90, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x01, 0x04, 0x08, 0x00,
  0x00, 0x00, 0x00,
};

static PROGMEM const char key_y_hold_code[]{
  0x00, 0x08, 0x20, 0x40, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_u_start_code[]{
  0x04, 0x00, 0x00, 0x48, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x40, 0x00, 0x00, 0x02, 0x04, 0x00, 0x00,
  0x00, 0x00,
};

static PROGMEM const char key_u_hold_code[]{
  0x04, 0x00, 0x20, 0x40, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_i_start_code[]{
  0x00, 0x00, 0x80, 0x04, 0x00, 0x00, 0x00, 0x00,
  0x02, 0x00, 0x00, 0x24, 0x00, 0x00, 0x00, 0x00,
  0x10, 0x00,
};

static PROGMEM const char key_i_hold_code[]{
  0x00, 0x00, 0x80, 0x04, 0x00, 0x00, 0x00, 0x00,
  0x02,
};

static PROGMEM const char key_o_start_code[]{
  0x00, 0x00, 0x80, 0x04, 0x00, 0x00, 0x00, 0x00,
  0x04, 0x00, 0x00, 0x48, 0x00, 0x00, 0x00, 0x00,
  0x40, 0x00,
};

static PROGMEM const char key_o_hold_code[]{
  0x00, 0x00, 0x80, 0x04, 0x00, 0x00, 0x00, 0x00,
  0x04,
};

static PROGMEM const char key_p_start_code[]{
  0x00, 0x00, 0x80, 0x04, 0x00, 0x00, 0x00, 0x10,
  0x00, 0x00, 0x20, 0x01, 0x00, 0x00, 0x00, 0x04,
  0x00,
};

static PROGMEM const char key_p_hold_code[]{
  0x00, 0x00, 0x80, 0x04, 0x00, 0x00, 0x00, 0x10,
  0x00,
};

static PROGMEM const char key_a_start_code[]{
  0x00, 0x00, 0x20, 0x40, 0x04, 0x00, 0x00, 0x48,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x02, 0x44, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_a_hold_code[]{
  0x00, 0x00, 0x20, 0x40, 0x04, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_s_start_code[]{
  0x00, 0x00, 0x20, 0x04, 0x00, 0x00, 0x48, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x42,
  0x04, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_s_hold_code[]{
  0x00, 0x00, 0x20, 0x44, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_d_start_code[]{
  0x00, 0x00, 0x20, 0x02, 0x00, 0x00, 0x24, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x11,
  0x02, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_d_hold_code[]{
  0x00, 0x00, 0x20, 0x42, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_f_start_code[]{
  0x00, 0x00, 0x02, 0x00, 0x00, 0x24, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x01, 0x02,
  0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_f_hold_code[]{
  0x00, 0x00, 0x22, 0x40, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_g_start_code[]{
  0x00, 0x04, 0x00, 0x00, 0x48, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x40, 0x00, 0x02, 0x04, 0x00,
  0x00, 0x00, 0x00,
};

static PROGMEM const char key_g_hold_code[]{
  0x00, 0x04, 0x20, 0x40, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_h_start_code[]{
  0x00, 0x02, 0x00, 0x00, 0x24, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x10, 0x00, 0x01, 0x02, 0x00,
  0x00, 0x00, 0x00,
};

static PROGMEM const char key_h_hold_code[]{
  0x00, 0x02, 0x20, 0x40, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_j_start_code[]{
  0x02, 0x00, 0x00, 0x24, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x10, 0x00, 0x00, 0x01, 0x02, 0x00, 0x00,
  0x00, 0x00,
};

static PROGMEM const char key_j_hold_code[]{
  0x02, 0x00, 0x20, 0x40, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_k_start_code[]{
  0x01, 0x00, 0x00, 0x12, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x04, 0x00, 0x80, 0x00, 0x01, 0x00, 0x00,
  0x00, 0x00,
};

static PROGMEM const char key_k_hold_code[]{
  0x01, 0x00, 0x20, 0x40, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_l_start_code[]{
  0x00, 0x00, 0x80, 0x04, 0x00, 0x00, 0x00, 0x00,
  0x01, 0x00, 0x00, 0x12, 0x00, 0x00, 0x00, 0x00,
  0x04, 0x00,
};

static PROGMEM const char key_l_hold_code[]{
  0x00, 0x00, 0x80, 0x04, 0x00, 0x00, 0x00, 0x00,
  0x01
};

static PROGMEM const char key_z_start_code[]{
  0x00, 0x00, 0x20, 0x40, 0x01, 0x00, 0x00, 0x12,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80,
  0x00, 0x05, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_z_hold_code[]{
  0x00, 0x00, 0x20, 0x40, 0x01, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_x_start_code[]{
  0x00, 0x00, 0x20, 0x01, 0x00, 0x00, 0x12, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x04,
  0x01, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_x_hold_code[]{
  0x00, 0x00, 0x20, 0x41, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_c_start_code[]{
  0x00, 0x00, 0xA0, 0x00, 0x00, 0x00, 0x09, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x81,
  0x00, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_c_hold_code[]{
  0x00, 0x00, 0xA0, 0x40, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_v_start_code[]{
  0x00, 0x80, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x41, 0x80, 0x00,
  0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_v_hold_code[]{
  0x00, 0x80, 0x20, 0x40, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_b_start_code[]{
  0x00, 0x00, 0x01, 0x00, 0x00, 0x12, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x84, 0x00, 0x01,
  0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_b_hold_code[]{
  0x00, 0x00, 0x21, 0x40, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_n_start_code[]{
  0x00, 0x01, 0x00, 0x00, 0x12, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x04, 0x80, 0x00, 0x01, 0x00,
  0x00, 0x00, 0x00,
};

static PROGMEM const char key_n_hold_code[]{
  0x00, 0x01, 0x20, 0x40, 0x00, 0x00, 0x00, 0x00,
};

static PROGMEM const char key_m_start_code[]{
  0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x01, 0x00, 0x40, 0x80, 0x00, 0x00, 0x00,
  0x00, 0x00,
};

static PROGMEM const char key_m_hold_code[]{
  0x00, 0x00, 0x80, 0x04, 0x00, 0x00, 0x00, 0x00,
  0x80,
};
/* Clang-Format on */

enum class Signal : uint16_t {
  kNone,
  kHeartbeat,
  kIdle,

  kBreakStart,
  kBreakHold,
  kStopStart,
  kStopHold,

  kF3Start,
  kF3Hold,
  kF4Start,
  kF4Hold,
  kMenuStart,
  kMenuHold,
  kSystemStart,
  kSystemHold,
  kF5Start,
  kF5Hold,
  kF6Start,
  kF6Hold,
  kF7Start,
  kF7Hold,
  kF8Start,
  kF8Hold,

  kLeftShiftStart,
  kLeftShiftHold,

  kKey0Start,
  kKey0Hold,
  kKey1Start,
  kKey1Hold,
  kKey2Start,
  kKey2Hold,
  kKey3Start,
  kKey3Hold,
  kKey4Start,
  kKey4Hold,
  kKey5Start,
  kKey5Hold,
  kKey6Start,
  kKey6Hold,
  kKey7Start,
  kKey7Hold,
  kKey8Start,
  kKey8Hold,
  kKey9Start,
  kKey9Hold,

  kKeyQStart,
  kKeyQHold,
  kKeyWStart,
  kKeyWHold,
  kKeyEStart,
  kKeyEHold,
  kKeyRStart,
  kKeyRHold,
  kKeyTStart,
  kKeyTHold,
  kKeyYStart,
  kKeyYHold,
  kKeyUStart,
  kKeyUHold,
  kKeyIStart,
  kKeyIHold,
  kKeyOStart,
  kKeyOHold,
  kKeyPStart,
  kKeyPHold,

  kKeyAStart,
  kKeyAHold,
  kKeySStart,
  kKeySHold,
  kKeyDStart,
  kKeyDHold,
  kKeyFStart,
  kKeyFHold,
  kKeyGStart,
  kKeyGHold,
  kKeyHStart,
  kKeyHHold,
  kKeyJStart,
  kKeyJHold,
  kKeyKStart,
  kKeyKHold,
  kKeyLStart,
  kKeyLHold,

  kKeyZStart,
  kKeyZHold,
  kKeyXStart,
  kKeyXHold,
  kKeyCStart,
  kKeyCHold,
  kKeyVStart,
  kKeyVHold,
  kKeyBStart,
  kKeyBHold,
  kKeyNStart,
  kKeyNHold,
  kKeyMStart,
  kKeyMHold,
};

const char *getSignalName(Signal sig) {
  switch (sig) {
  case Signal::kBreakStart:
  case Signal::kBreakHold:
    return PSTR("break");
  case Signal::kStopStart:
  case Signal::kStopHold:
    return PSTR("stop");
  case Signal::kF3Start:
  case Signal::kF3Hold:
    return PSTR("f3");
  case Signal::kF4Start:
  case Signal::kF4Hold:
    return PSTR("f4");
  case Signal::kMenuStart:
  case Signal::kMenuHold:
    return PSTR("menu");
  case Signal::kSystemStart:
  case Signal::kSystemHold:
    return PSTR("system");
  case Signal::kF5Start:
  case Signal::kF5Hold:
    return PSTR("f5");
  case Signal::kF6Start:
  case Signal::kF6Hold:
    return PSTR("f6");
  case Signal::kF7Start:
  case Signal::kF7Hold:
    return PSTR("f7");
  case Signal::kF8Start:
  case Signal::kF8Hold:
    return PSTR("f8");
  case Signal::kLeftShiftStart:
  case Signal::kLeftShiftHold:
    return PSTR("left shift");
  case Signal::kKey0Start:
  case Signal::kKey0Hold:
    return PSTR("0");
  case Signal::kKey1Start:
  case Signal::kKey1Hold:
    return PSTR("1");
  case Signal::kKey2Start:
  case Signal::kKey2Hold:
    return PSTR("2");
  case Signal::kKey3Start:
  case Signal::kKey3Hold:
    return PSTR("3");
  case Signal::kKey4Start:
  case Signal::kKey4Hold:
    return PSTR("4");
  case Signal::kKey5Start:
  case Signal::kKey5Hold:
    return PSTR("5");
  case Signal::kKey6Start:
  case Signal::kKey6Hold:
    return PSTR("6");
  case Signal::kKey7Start:
  case Signal::kKey7Hold:
    return PSTR("7");
  case Signal::kKey8Start:
  case Signal::kKey8Hold:
    return PSTR("8");
  case Signal::kKey9Start:
  case Signal::kKey9Hold:
    return PSTR("9");
  case Signal::kKeyQStart:
  case Signal::kKeyQHold:
    return PSTR("Q");
  case Signal::kKeyWStart:
  case Signal::kKeyWHold:
    return PSTR("W");
  case Signal::kKeyEStart:
  case Signal::kKeyEHold:
    return PSTR("E");
  case Signal::kKeyRStart:
  case Signal::kKeyRHold:
    return PSTR("R");
  case Signal::kKeyTStart:
  case Signal::kKeyTHold:
    return PSTR("T");
  case Signal::kKeyYStart:
  case Signal::kKeyYHold:
    return PSTR("Y");
  case Signal::kKeyUStart:
  case Signal::kKeyUHold:
    return PSTR("U");
  case Signal::kKeyIStart:
  case Signal::kKeyIHold:
    return PSTR("I");
  case Signal::kKeyOStart:
  case Signal::kKeyOHold:
    return PSTR("O");
  case Signal::kKeyPStart:
  case Signal::kKeyPHold:
    return PSTR("P");
  case Signal::kKeyAStart:
  case Signal::kKeyAHold:
    return PSTR("A");
  case Signal::kKeySStart:
  case Signal::kKeySHold:
    return PSTR("S");
  case Signal::kKeyDStart:
  case Signal::kKeyDHold:
    return PSTR("D");
  case Signal::kKeyFStart:
  case Signal::kKeyFHold:
    return PSTR("F");
  case Signal::kKeyGStart:
  case Signal::kKeyGHold:
    return PSTR("G");
  case Signal::kKeyHStart:
  case Signal::kKeyHHold:
    return PSTR("H");
  case Signal::kKeyJStart:
  case Signal::kKeyJHold:
    return PSTR("J");
  case Signal::kKeyKStart:
  case Signal::kKeyKHold:
    return PSTR("K");
  case Signal::kKeyLStart:
  case Signal::kKeyLHold:
    return PSTR("L");
  case Signal::kKeyZStart:
  case Signal::kKeyZHold:
    return PSTR("Z");
  case Signal::kKeyXStart:
  case Signal::kKeyXHold:
    return PSTR("X");
  case Signal::kKeyCStart:
  case Signal::kKeyCHold:
    return PSTR("C");
  case Signal::kKeyVStart:
  case Signal::kKeyVHold:
    return PSTR("V");
  case Signal::kKeyBStart:
  case Signal::kKeyBHold:
    return PSTR("B");
  case Signal::kKeyNStart:
  case Signal::kKeyNHold:
    return PSTR("N");
  case Signal::kKeyMStart:
  case Signal::kKeyMHold:
    return PSTR("M");
  default:
    break;
  }

  return nullptr;
}

const char *getSignalType(Signal sig) {
  switch (sig) {
  case Signal::kBreakStart:
  case Signal::kStopStart:
  case Signal::kF3Start:
  case Signal::kF4Start:
  case Signal::kMenuStart:
  case Signal::kSystemStart:
  case Signal::kF5Start:
  case Signal::kF6Start:
  case Signal::kF7Start:
  case Signal::kF8Start:
  case Signal::kLeftShiftStart:
  case Signal::kKey0Start:
  case Signal::kKey1Start:
  case Signal::kKey2Start:
  case Signal::kKey3Start:
  case Signal::kKey4Start:
  case Signal::kKey5Start:
  case Signal::kKey6Start:
  case Signal::kKey7Start:
  case Signal::kKey8Start:
  case Signal::kKey9Start:
  case Signal::kKeyQStart:
  case Signal::kKeyWStart:
  case Signal::kKeyEStart:
  case Signal::kKeyRStart:
  case Signal::kKeyTStart:
  case Signal::kKeyYStart:
  case Signal::kKeyUStart:
  case Signal::kKeyIStart:
  case Signal::kKeyOStart:
  case Signal::kKeyPStart:
  case Signal::kKeyAStart:
  case Signal::kKeySStart:
  case Signal::kKeyDStart:
  case Signal::kKeyFStart:
  case Signal::kKeyGStart:
  case Signal::kKeyHStart:
  case Signal::kKeyJStart:
  case Signal::kKeyKStart:
  case Signal::kKeyLStart:
  case Signal::kKeyZStart:
  case Signal::kKeyXStart:
  case Signal::kKeyCStart:
  case Signal::kKeyVStart:
  case Signal::kKeyBStart:
  case Signal::kKeyNStart:
  case Signal::kKeyMStart:
    return PSTR("start");
  case Signal::kBreakHold:
  case Signal::kStopHold:
  case Signal::kF4Hold:
  case Signal::kMenuHold:
  case Signal::kSystemHold:
  case Signal::kF5Hold:
  case Signal::kF6Hold:
  case Signal::kF7Hold:
  case Signal::kF8Hold:
  case Signal::kLeftShiftHold:
  case Signal::kKey0Hold:
  case Signal::kKey1Hold:
  case Signal::kKey2Hold:
  case Signal::kKey3Hold:
  case Signal::kKey4Hold:
  case Signal::kKey5Hold:
  case Signal::kKey6Hold:
  case Signal::kKey7Hold:
  case Signal::kKey8Hold:
  case Signal::kKey9Hold:
  case Signal::kKeyQHold:
  case Signal::kKeyWHold:
  case Signal::kKeyEHold:
  case Signal::kKeyRHold:
  case Signal::kKeyTHold:
  case Signal::kKeyYHold:
  case Signal::kKeyUHold:
  case Signal::kKeyIHold:
  case Signal::kKeyOHold:
  case Signal::kKeyPHold:
  case Signal::kKeyAHold:
  case Signal::kKeySHold:
  case Signal::kKeyDHold:
  case Signal::kKeyFHold:
  case Signal::kKeyGHold:
  case Signal::kKeyHHold:
  case Signal::kKeyJHold:
  case Signal::kKeyKHold:
  case Signal::kKeyLHold:
  case Signal::kKeyZHold:
  case Signal::kKeyXHold:
  case Signal::kKeyCHold:
  case Signal::kKeyVHold:
  case Signal::kKeyBHold:
  case Signal::kKeyNHold:
  case Signal::kKeyMHold:
    return PSTR("hold");
  default:
    break;
  }

  return nullptr;
}

size_t getSignalDescription(Signal sig, char *buf, size_t len) {
  const char *name{};
  const char *type{};

  switch (sig) {
  case Signal::kNone:
    return snprintf(buf, len, "none");
  case Signal::kHeartbeat:
    return snprintf(buf, len, "heartbeat");
  case Signal::kIdle:
    return snprintf(buf, len, "idle");
  default:
    break;
  }

  name = getSignalName(sig);
  type = getSignalType(sig);

  if (!type || !name) {
    return snprintf(buf, len, "unknown");
  }

  return snprintf_P(buf, len, PSTR("key %S %S"), name, type);
}

struct SignalInfo {
  const char *buf;
  uint8_t bytes;
  uint8_t bits;
  Signal signal;
};

#define DECLARE_SIGNAL(_signal, array, _bits) \
  { .buf = array, .bytes = ARRAY_SIZE(array), .bits = _bits, .signal = _signal, }

#define DECLARE_SIGNAL_NOBITS(signal, array) DECLARE_SIGNAL(signal, array, 0)

static PROGMEM const SignalInfo infos[]{
  DECLARE_SIGNAL_NOBITS(Signal::kHeartbeat, heartbeat_code),
  DECLARE_SIGNAL_NOBITS(Signal::kIdle, idle_code),

  DECLARE_SIGNAL(Signal::kBreakStart, break_start_code, 7),
  DECLARE_SIGNAL_NOBITS(Signal::kBreakHold, break_hold_code),
  DECLARE_SIGNAL_NOBITS(Signal::kStopStart, stop_start_code),
  DECLARE_SIGNAL_NOBITS(Signal::kStopHold, stop_hold_code),
  DECLARE_SIGNAL_NOBITS(Signal::kF3Start, f3_start_code),
  DECLARE_SIGNAL_NOBITS(Signal::kF3Hold, f3_hold_code),
  DECLARE_SIGNAL_NOBITS(Signal::kF4Start, f4_start_code),
  DECLARE_SIGNAL_NOBITS(Signal::kF4Hold, f4_hold_code),
  DECLARE_SIGNAL_NOBITS(Signal::kMenuStart, menu_start_code),
  DECLARE_SIGNAL_NOBITS(Signal::kMenuHold, menu_hold_code),
  DECLARE_SIGNAL(Signal::kSystemStart, system_start_code, 7),
  DECLARE_SIGNAL_NOBITS(Signal::kSystemHold, system_hold_code),
  DECLARE_SIGNAL(Signal::kF5Start, f5_start_code, 7),
  DECLARE_SIGNAL_NOBITS(Signal::kF5Hold, f5_hold_code),
  DECLARE_SIGNAL_NOBITS(Signal::kF6Start, f6_start_code),
  DECLARE_SIGNAL_NOBITS(Signal::kF6Hold, f6_hold_code),
  DECLARE_SIGNAL(Signal::kF7Start, f7_start_code, 7),
  DECLARE_SIGNAL_NOBITS(Signal::kF7Hold, f7_hold_code),
  DECLARE_SIGNAL_NOBITS(Signal::kF8Start, f8_start_code),
  DECLARE_SIGNAL_NOBITS(Signal::kF8Hold, f8_hold_code),

  DECLARE_SIGNAL(Signal::kLeftShiftStart, left_shift_start_code, 3),
  DECLARE_SIGNAL_NOBITS(Signal::kLeftShiftHold, left_shift_hold_code),

  DECLARE_SIGNAL(Signal::kKey0Start, key_0_start_code, 6),
  DECLARE_SIGNAL_NOBITS(Signal::kKey0Hold, key_0_hold_code),
  DECLARE_SIGNAL(Signal::kKey1Start, key_1_start_code, 6),
  DECLARE_SIGNAL_NOBITS(Signal::kKey1Hold, key_1_hold_code),
  DECLARE_SIGNAL(Signal::kKey2Start, key_2_start_code, 7),
  DECLARE_SIGNAL_NOBITS(Signal::kKey2Hold, key_2_hold_code),
  DECLARE_SIGNAL(Signal::kKey3Start, key_3_start_code, 7),
  DECLARE_SIGNAL_NOBITS(Signal::kKey3Hold, key_3_hold_code),
  DECLARE_SIGNAL(Signal::kKey4Start, key_4_start_code, 5),
  DECLARE_SIGNAL_NOBITS(Signal::kKey4Hold, key_4_hold_code),
  DECLARE_SIGNAL(Signal::kKey5Start, key_5_start_code, 6),
  DECLARE_SIGNAL_NOBITS(Signal::kKey5Hold, key_5_hold_code),
  DECLARE_SIGNAL(Signal::kKey6Start, key_6_start_code, 7),
  DECLARE_SIGNAL_NOBITS(Signal::kKey6Hold, key_6_hold_code),
  DECLARE_SIGNAL(Signal::kKey7Start, key_7_start_code, 6),
  DECLARE_SIGNAL_NOBITS(Signal::kKey7Hold, key_7_hold_code),
  DECLARE_SIGNAL(Signal::kKey8Start, key_8_start_code, 5),
  DECLARE_SIGNAL_NOBITS(Signal::kKey8Hold, key_8_hold_code),
  DECLARE_SIGNAL(Signal::kKey9Start, key_9_start_code, 5),
  DECLARE_SIGNAL_NOBITS(Signal::kKey9Hold, key_9_hold_code),

  DECLARE_SIGNAL(Signal::kKeyQStart, key_q_start_code, 5),
  DECLARE_SIGNAL_NOBITS(Signal::kKeyQHold, key_q_hold_code),
  DECLARE_SIGNAL(Signal::kKeyWStart, key_w_start_code, 6),
  DECLARE_SIGNAL_NOBITS(Signal::kKeyWHold, key_w_hold_code),
  DECLARE_SIGNAL(Signal::kKeyEStart, key_e_start_code, 5),
  DECLARE_SIGNAL_NOBITS(Signal::kKeyEHold, key_e_hold_code),
  DECLARE_SIGNAL(Signal::kKeyRStart, key_r_start_code, 4),
  DECLARE_SIGNAL_NOBITS(Signal::kKeyRHold, key_r_hold_code),
  DECLARE_SIGNAL(Signal::kKeyTStart, key_t_start_code, 6),
  DECLARE_SIGNAL_NOBITS(Signal::kKeyTHold, key_t_hold_code),
  DECLARE_SIGNAL(Signal::kKeyYStart, key_y_start_code, 5),
  DECLARE_SIGNAL_NOBITS(Signal::kKeyYHold, key_y_hold_code),
  DECLARE_SIGNAL(Signal::kKeyUStart, key_u_start_code, 4),
  DECLARE_SIGNAL_NOBITS(Signal::kKeyUHold, key_u_hold_code),
  DECLARE_SIGNAL(Signal::kKeyIStart, key_i_start_code, 3),
  DECLARE_SIGNAL_NOBITS(Signal::kKeyIHold, key_i_hold_code),
  DECLARE_SIGNAL(Signal::kKeyOStart, key_o_start_code, 4),
  DECLARE_SIGNAL_NOBITS(Signal::kKeyOHold, key_o_hold_code),
  DECLARE_SIGNAL(Signal::kKeyPStart, key_p_start_code, 6),
  DECLARE_SIGNAL_NOBITS(Signal::kKeyPHold, key_p_hold_code),

  DECLARE_SIGNAL(Signal::kKeyAStart, key_a_start_code, 4),
  DECLARE_SIGNAL_NOBITS(Signal::kKeyAHold, key_a_hold_code),
  DECLARE_SIGNAL(Signal::kKeySStart, key_s_start_code, 4),
  DECLARE_SIGNAL_NOBITS(Signal::kKeySHold, key_s_hold_code),
  DECLARE_SIGNAL(Signal::kKeyDStart, key_d_start_code, 3),
  DECLARE_SIGNAL_NOBITS(Signal::kKeyDHold, key_d_hold_code),
  DECLARE_SIGNAL(Signal::kKeyFStart, key_f_start_code, 3),
  DECLARE_SIGNAL_NOBITS(Signal::kKeyFHold, key_f_hold_code),
  DECLARE_SIGNAL(Signal::kKeyGStart, key_g_start_code, 4),
  DECLARE_SIGNAL_NOBITS(Signal::kKeyGHold, key_g_hold_code),
  DECLARE_SIGNAL(Signal::kKeyHStart, key_h_start_code, 3),
  DECLARE_SIGNAL_NOBITS(Signal::kKeyHHold, key_h_hold_code),
  DECLARE_SIGNAL(Signal::kKeyJStart, key_j_start_code, 3),
  DECLARE_SIGNAL_NOBITS(Signal::kKeyJHold, key_j_hold_code),
  DECLARE_SIGNAL(Signal::kKeyKStart, key_k_start_code, 2),
  DECLARE_SIGNAL_NOBITS(Signal::kKeyKHold, key_k_hold_code),
  DECLARE_SIGNAL(Signal::kKeyLStart, key_l_start_code, 2),
  DECLARE_SIGNAL_NOBITS(Signal::kKeyLHold, key_l_hold_code),

  DECLARE_SIGNAL(Signal::kKeyZStart, key_z_start_code, 2),
  DECLARE_SIGNAL_NOBITS(Signal::kKeyZHold, key_z_hold_code),
  DECLARE_SIGNAL(Signal::kKeyXStart, key_x_start_code, 2),
  DECLARE_SIGNAL_NOBITS(Signal::kKeyXHold, key_x_hold_code),
  DECLARE_SIGNAL(Signal::kKeyCStart, key_c_start_code, 1),
  DECLARE_SIGNAL_NOBITS(Signal::kKeyCHold, key_c_hold_code),
  DECLARE_SIGNAL(Signal::kKeyVStart, key_v_start_code, 1),
  DECLARE_SIGNAL_NOBITS(Signal::kKeyVHold, key_v_hold_code),
  DECLARE_SIGNAL(Signal::kKeyBStart, key_b_start_code, 2),
  DECLARE_SIGNAL_NOBITS(Signal::kKeyBHold, key_b_hold_code),
  DECLARE_SIGNAL(Signal::kKeyNStart, key_n_start_code, 2),
  DECLARE_SIGNAL_NOBITS(Signal::kKeyNHold, key_n_hold_code),
  DECLARE_SIGNAL(Signal::kKeyMStart, key_m_start_code, 1),
  DECLARE_SIGNAL_NOBITS(Signal::kKeyMHold, key_m_hold_code),
};

/**
 * check if the code matches a signal
 */
template <size_t N> class StaticHashTable {
  static_assert(is_power_of_2(N),
                "static hash table size must be a power of 2");

public:
  StaticHashTable() {
  }

  bool init(const SignalInfo *arr, size_t len) {
    for (size_t i{}; i < len; i++) {
      SignalInfo info{  };
      char buf[32]{};

      memcpy_P(&info, &arr[i], sizeof(info));

      if (!info.buf)
        return false;

      if (info.bytes >= ARRAY_SIZE(buf))
        trap("insufficient buffer space\n");

      memcpy_P(buf, info.buf, info.bytes);

      unsigned long hash{calculateHash(buf, info.bytes, info.bits)};
      unsigned long idx{ hash & (N - 1) };

      if (idx >= N)
        trap("invalid index\n");

      if (buf_[idx].signal == Signal::kNone) {
        buf_[idx].signal = info.signal;
        buf_[idx].hash = static_cast<uint16_t>(hash & 0xFFFF);
      } else {
        collisions_++;

        unsigned long i{};
        for (; i < N; i++) {
          unsigned long new_idx{ (idx + i) & (N - 1) };

          if (buf_[new_idx].signal == Signal::kNone) {
            buf_[new_idx].signal = info.signal;
            buf_[new_idx].hash = hash;
            break;
          }

          collisions_++;
        }

        if (i == N) {
          printf("signal table full\n");
          return false;
        }
      }
    }

    printf_P(PSTR("table fill level: %u/%u\n"), len, N);
    return true;
  }

  Signal get(const void *buf, size_t bytes, size_t bits) {
    unsigned long hash{ calculateHash(buf, bytes, bits) & 0xFFFF};
    unsigned long idx{ hash & (N - 1) };

    if (idx >= N)
      trap("invalid index\n");

    for (unsigned long i{}; i < N; i++) {
      const unsigned long new_idx{ (idx + i) & (N - 1) };

      if (buf_[new_idx].signal == Signal::kNone)
        continue;

      if (buf_[new_idx].hash != static_cast<uint16_t>(hash & 0xFFFF))
        continue;

      return buf_[new_idx].signal;
    }

    return Signal::kNone;
  }

  unsigned int collisions() const {
    return collisions_;
  }

private:
  static unsigned long calculateHash(const void *buf, size_t bytes, size_t bits) {
    unsigned long val{djb2(buf, bytes)};

    if (bits) {
      const char c{ static_cast<char>(bits & 0x7) };

      val = djb2(val, &c, 1);
    }

    return val;
  }

  struct Data {
    uint16_t hash{};
    Signal signal{Signal::kNone};
  };

  unsigned int collisions_{};
  Data buf_[N]{};
};

static DatagramBitQueue<32U> rxdbq{};
static volatile unsigned int pulses{};
static volatile char frame[32U]{};

ISR(INT0_vect) {
  const unsigned int byte{ (pulses - 1) >> 3 };

  if (byte < ARRAY_SIZE(frame))
    frame[byte] |= 0x80;
}

ISR(TIMER1_CAPT_vect) {
  TCNT1 = 0;

  ++pulses;

  const unsigned int byte{ (pulses - 1) >> 3 };

  if (byte < ARRAY_SIZE(frame))
    frame[byte] >>= 1;
}

/* expiration */
ISR(TIMER1_COMPB_vect) {
  if (pulses) {
    const unsigned int byte{ (pulses - 1) >> 3 };
    const unsigned int bits{ pulses & 0x7 };

    if (bits)
      frame[byte] >>= (8 - (bits));

    rxdbq.push(const_cast<const char *>(frame), byte + 1, bits);
    pulses = 0;
  }
}

static FILE _stdio{};
static StaticHashTable<256U> code_table{};

int main() {
  sei();

  uart::init(&_stdio, 38400);

  stdout = &_stdio;
  stdin = &_stdio;

  DDRB |= (1 << DDB5);
  PORTB |= (1 << PORTB5);

  TCCR1B |= (1 << ICNC1) | (1 << ICES1) | (0 << CS12) | (1 << CS11) |
            (0 << CS10);
  OCR1B = 4000; /* 2ms */
  TIMSK1 |= (1 << ICIE1) | (1 << OCIE1B);

  EICRA |= (1 << ISC01 | 1 << ISC00);
  EIMSK |= (1 << INT0);

  if (!code_table.init(infos, ARRAY_SIZE(infos))) {
    trap("unable to initialize code map\n");
  }

  printf_P(PSTR("initialized code map: %u collisions\n"),
         code_table.collisions());

  printf_P(PSTR("starting main loop\n"));

  Signal prev_sig{ Signal::kNone };

  while (1) {
    {
      int c{};

      while ((c = getchar()) != EOF) {
        putchar(c);
      }
    }

    while (true) {
      DatagramBitQueueCount count{};
      char buf[32]{};

      DatagramQueueError err{ rxdbq.pop(buf, ARRAY_SIZE(buf), count) };
      if (err != DatagramQueueError::kNone) {
        switch (err) {
        case DatagramQueueError::kEmpty:
        case DatagramQueueError::kInsufficientData:
          break;
        default:
          printf_P(PSTR("dgram err: %s\n"),
                 DatagramQueueBase::getErrorString(err));
          break;
        }

        break;
      }

      const Signal sig{ code_table.get(buf, count.bytes, count.bits) };

      /* clang-format off */
      if (sig != prev_sig &&
          sig != Signal::kHeartbeat &&
          sig != Signal::kNone) {
        char sig_desc[32U];
        char prev_sig_desc[32U];

        getSignalDescription(sig, sig_desc, ARRAY_SIZE(sig_desc));
        getSignalDescription(prev_sig, prev_sig_desc, ARRAY_SIZE(prev_sig_desc));

        printf_P(PSTR("signal change: %s->%s\n"),
               prev_sig_desc,
               sig_desc);
        prev_sig = sig;
      }
      /* clang-format on */

      switch (sig) {
      case Signal::kHeartbeat:
        break;
      case Signal::kIdle:
        break;
      case Signal::kBreakStart:
      case Signal::kBreakHold:
      case Signal::kStopStart:
      case Signal::kStopHold:
      case Signal::kF3Start:
      case Signal::kF3Hold:
      case Signal::kF4Start:
      case Signal::kF4Hold:
      case Signal::kMenuStart:
      case Signal::kMenuHold:
      case Signal::kSystemStart:
      case Signal::kSystemHold:
      case Signal::kF5Start:
      case Signal::kF5Hold:
      case Signal::kF6Start:
      case Signal::kF6Hold:
      case Signal::kF7Start:
      case Signal::kF7Hold:
      case Signal::kF8Start:
      case Signal::kF8Hold:
        break;
      case Signal::kLeftShiftStart:
      case Signal::kLeftShiftHold:
      case Signal::kKey0Start:
      case Signal::kKey0Hold:
      case Signal::kKey1Start:
      case Signal::kKey1Hold:
      case Signal::kKey2Start:
      case Signal::kKey2Hold:
      case Signal::kKey3Start:
      case Signal::kKey3Hold:
      case Signal::kKey4Start:
      case Signal::kKey4Hold:
      case Signal::kKey5Start:
      case Signal::kKey5Hold:
      case Signal::kKey6Start:
      case Signal::kKey6Hold:
      case Signal::kKey7Start:
      case Signal::kKey7Hold:
      case Signal::kKey8Start:
      case Signal::kKey8Hold:
      case Signal::kKey9Start:
      case Signal::kKey9Hold:
        break;
      case Signal::kKeyQStart:
      case Signal::kKeyQHold:
      case Signal::kKeyWStart:
      case Signal::kKeyWHold:
      case Signal::kKeyEStart:
      case Signal::kKeyEHold:
      case Signal::kKeyRStart:
      case Signal::kKeyRHold:
      case Signal::kKeyTStart:
      case Signal::kKeyTHold:
      case Signal::kKeyYStart:
      case Signal::kKeyYHold:
      case Signal::kKeyUStart:
      case Signal::kKeyUHold:
      case Signal::kKeyIStart:
      case Signal::kKeyIHold:
      case Signal::kKeyOStart:
      case Signal::kKeyOHold:
      case Signal::kKeyPStart:
      case Signal::kKeyPHold:
      case Signal::kKeyAStart:
      case Signal::kKeyAHold:
      case Signal::kKeySStart:
      case Signal::kKeySHold:
      case Signal::kKeyDStart:
      case Signal::kKeyDHold:
      case Signal::kKeyFStart:
      case Signal::kKeyFHold:
      case Signal::kKeyGStart:
      case Signal::kKeyGHold:
      case Signal::kKeyHStart:
      case Signal::kKeyHHold:
      case Signal::kKeyJStart:
      case Signal::kKeyJHold:
      case Signal::kKeyKStart:
      case Signal::kKeyKHold:
      case Signal::kKeyLStart:
      case Signal::kKeyLHold:
      case Signal::kKeyZStart:
      case Signal::kKeyZHold:
      case Signal::kKeyXStart:
      case Signal::kKeyXHold:
      case Signal::kKeyCStart:
      case Signal::kKeyCHold:
      case Signal::kKeyVStart:
      case Signal::kKeyVHold:
      case Signal::kKeyBStart:
      case Signal::kKeyBHold:
      case Signal::kKeyNStart:
      case Signal::kKeyNHold:
      case Signal::kKeyMStart:
      case Signal::kKeyMHold:
        break;
      default:
        for (size_t i{}; i < count.bytes; i++) {
          if (i) {
            printf(" ");
          }
          printf("%02x", buf[i]);
          if (i && ((i & 0x7) == 0x7)) {
            printf(",");
          }
        }

        printf(" : %02x\n", count.bits);

        break;
      }
    }
  }

  return 0;
}

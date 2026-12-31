// The input runtime of unk_0051e8d0.cpp (saga-pc nu2api/PCInput.h; LB1 offsets
// confirmed against the disassembly of its members). Namespaced because that
// file's older partial views reuse the names.

#ifndef LB1_BATMAN_PCINPUT_UNK_H
#define LB1_BATMAN_PCINPUT_UNK_H

#include "../nu2api/nucore/common.h"
#include <guiddef.h>

namespace pcfull {

struct PC_INPUT_SAMPLE {
  u8 analog[8];
  u32 buttons;
};

struct PC_INPUT_RAW_SAMPLE {
  i16 axes[32];
  u8 buttons[132];
};

struct PC_INPUT_CAPTURE {
  i8 kind[3];
  u8 unknown_03;
  i16 value[3];
};

struct PC_INPUT_MOUSE_RUNTIME {
  i16 current[3];
  i16 previous[3];
  f32 accumulated[3];
  f32 delta[3];
  f32 smoothed[3];
  f32 position[2];
  u8 buttons[16];
  u8 clear_end;
  u8 port_activity[14];
  u8 unknown_57;
  i32 custom_bindings_active;
};

#pragma pack(push, 2)
struct PC_INPUT_CONFIG {
  char name[64];
  u32 product_id;
  union {
    u8 unknown_44[0x1a];
    struct {
      u32 guid_data2;
      u32 guid_data3;
      u8 guid_data4[8];
      i16 button_count;
      i16 pov_count;
      i16 axis_count;
      i16 deadzone;
      i16 alternate_deadzone;
    };
  };
  i16 key;
  u8 unknown_60[4];
  // Capture indexes both as one run of eight rows through axes.
  u8 axes[4][3];
  u8 axis_bindings[4][3];
  u8 buttons[16][2];
};
#pragma pack(pop)

struct PC_INPUT_COMMAND {
  i8 active;
  i8 axis;
  i8 button;
  u8 unknown_03;
  u16 value;
};

struct PC_INPUT_BINDING {
  u8 kind;
  u8 unknown_01;
  i16 value;
};

struct PC_INPUT_DEVICE {
  i32 kind;
  void *device;
  GUID product;
  i16 button_count;
  i8 axis_count;
  i8 pov_count;
  u8 deadzone;
  u8 alternate_deadzone;
  u8 unknown_1e[2];
  i32 left_trigger;
  i32 right_trigger;
  u8 action_keys_active;
  u8 back_pressed;
  u8 config_dirty;
  u8 config_installed;
  u8 config_present;
  u8 capabilities_valid;
  char name[64];
  PC_INPUT_BINDING bindings[32];
  struct {
    u16 first;
    u16 second;
  } reset_pairs[32];
  u8 unknown_16e[2];
  PC_INPUT_SAMPLE sample;
};

struct PC_INPUT_RUNTIME {
  PC_INPUT_CONFIG primary[64];
  PC_INPUT_CONFIG secondary[64];
  i32 pending_binding;
  u32 read_mask;
  u32 action_mask;
  u32 completed_mask;
  u8 keyboard_polled;
  u8 mouse_polled;
  u8 suppress_key_1;
  char blocked_keys[33];
  PC_INPUT_DEVICE devices[14];
  PC_INPUT_MOUSE_RUNTIME mouse;
  PC_INPUT_BINDING auxiliary_bindings[4][32];
  i32 auxiliary_ports[4];
  i32 axis_threshold;
  i32 motion_threshold;
  f32 ramp_seconds;
  u8 capture_available;
  u8 unknown_6575;
  PC_INPUT_CAPTURE staged_capture[14];
  u8 unknown_6602[2];
  i32 preferred_key;
  i32 captured_port;
  PC_INPUT_CAPTURE captures[14];
  u8 unknown_6698[0x82];
  u8 first_mouse;
  u8 unknown_671b;
  PC_INPUT_RAW_SAMPLE raw_sample;
  i8 keyboard_ui_override;
  u8 mouse_ui_override;
  u8 unknown_67e2[2];
  i32 shutdown_state;
  i32 replay_frame;
  i32 replay_length;
  PC_INPUT_COMMAND commands[32];
  u8 *keyboard_state;

  PC_INPUT_RUNTIME();
  i32 UpdateMouse();
  i32 ResolveAuxiliaryConflicts(i32 auxiliary_index, i32 bank_count);
  void FormatConfigText(char *destination, PC_INPUT_CONFIG *config);
  void InitKeyboardProfiles();
  void PromoteConfig(PC_INPUT_CONFIG *configs, i32 count,
                     PC_INPUT_CONFIG *config);
  PC_INPUT_CONFIG *FindConfig(u8 mask, i32 port, i32 key);
  PC_INPUT_CONFIG *FindConfigByName(u8 mask, const char *name);
  void InstallConfig(PC_INPUT_CONFIG *config, i32 port, i32 key, i32 auxiliary,
                     i32 auxiliary_port);
  void ExportConfig(i32 port, PC_INPUT_CONFIG *config, i32 auxiliary, i32 bank,
                    i32 key);
  void CaptureBinding(i32 port);
  void ApplyMouseAxis(PC_INPUT_SAMPLE *sample);
  i32 ButtonName(i32 device, i32 button, char *destination, i32 custom,
                 i32 custom_index, i32 use_callback, i32 alternate_labels,
                 char *delimiters);
  i32 ButtonNameDefault(i32 device, i32 button, char *destination, i32 custom,
                        i32 custom_index);
  i32 TranslateBindings(i32 port, PC_INPUT_SAMPLE *out, i32 valid,
                        PC_INPUT_RAW_SAMPLE *raw,
                        PC_INPUT_MOUSE_RUNTIME *motion, u8 **keys);
  i32 SampleDevice(i32 port, PC_INPUT_RAW_SAMPLE *sample);
  u32 MergeKeyMouseButton(i32 port, u32 buttons, i32 key, i32 mouse_button,
                          i32 axis, i32 direction, u32 bit);
};

} // namespace pcfull

#endif

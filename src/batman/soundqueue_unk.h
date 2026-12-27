// The streamed-sound queue, defined in unk_0053a4b0.cpp and driven by
// pc/nusound.cpp.
#pragma once

#include "../nu2api/nucore/common.h"
#include <windows.h>

class WavReader;

// IDirectSoundBuffer, reduced to the slots the stream queue calls.
struct SqSoundBuffer {
  virtual HRESULT __stdcall QueryInterface(const void *iid, void **out);
  virtual u32 __stdcall AddRef();
  virtual u32 __stdcall Release();
  virtual HRESULT __stdcall GetCaps(void *caps);
  virtual HRESULT __stdcall GetCurrentPosition(u32 *play, u32 *write);
  virtual HRESULT __stdcall GetFormat(void *fmt, u32 size, u32 *written);
  virtual HRESULT __stdcall GetVolume(i32 *volume);
  virtual HRESULT __stdcall GetPan(i32 *pan);
  virtual HRESULT __stdcall GetFrequency(u32 *freq);
  virtual HRESULT __stdcall GetStatus(u32 *status);
  virtual HRESULT __stdcall Initialize(void *ds, void *desc);
  virtual HRESULT __stdcall Lock(u32 offset, u32 bytes, void **ptr1,
                                 u32 *bytes1, void **ptr2, u32 *bytes2,
                                 u32 flags);
  virtual HRESULT __stdcall Play(u32 reserved, u32 priority, u32 flags);
  virtual HRESULT __stdcall SetCurrentPosition(u32 position);
  virtual HRESULT __stdcall SetFormat(void *fmt);
  virtual HRESULT __stdcall SetVolume(i32 volume);
  virtual HRESULT __stdcall SetPan(i32 pan);
  virtual HRESULT __stdcall SetFrequency(u32 freq);
  virtual HRESULT __stdcall Stop();
  virtual HRESULT __stdcall Unlock(void *ptr1, u32 bytes1, void *ptr2,
                                   u32 bytes2);
  virtual HRESULT __stdcall Restore();
};

// DSBUFFERDESC.
struct SqBufferDesc {
  u32 size;     // 0x00
  u32 flags;    // 0x04
  u32 bytes;    // 0x08
  u32 reserved; // 0x0c
  void *format; // 0x10
  u32 guid[4];  // 0x14
};

// IDirectSound, reduced to CreateSoundBuffer.
struct SqSound {
  virtual HRESULT __stdcall QueryInterface(const void *iid, void **out);
  virtual u32 __stdcall AddRef();
  virtual u32 __stdcall Release();
  virtual HRESULT __stdcall CreateSoundBuffer(SqBufferDesc *desc,
                                              SqSoundBuffer **out, void *outer);
};

#pragma pack(push, 1)
struct SqFormat {
  u16 tag;
  u16 channels;
  u32 samples_per_sec;
  u32 avg_bytes_per_sec;
  u16 block_align;
  u16 bits_per_sample;
  u16 cb_size;
};
#pragma pack(pop)

// The streamed-music queue: one thread (Run) per object, size 0x400. The
// public calls queue a command for that thread and do nothing on a null queue.
struct SoundQueue {
  i32 active;                    // 0x000
  u32 decoder_state;             // 0x004
  volatile i32 stream_state;     // 0x008
  i32 stream_flags;              // 0x00c
  volatile i32 requested_volume; // 0x010
  volatile i32 applied_volume;   // 0x014
  i32 format_mode;               // 0x018
  SqFormat wave_format;          // 0x01c
  u16 pad02e;                    // 0x02e
  SqBufferDesc descriptor;       // 0x030
  SqSoundBuffer *volume_sink;    // 0x054
  i32 buffer_seconds;            // 0x058
  i32 wait_events[2];            // 0x05c, [0] timer callback, [1] wake event
  u32 timer_id;                  // 0x064
  i32 thread;                    // 0x068
  u32 thread_id;                 // 0x06c
  u32 lock[6];                   // 0x070
  u32 operation_lock[6];         // 0x088
  u32 volume_lock[6];            // 0x0a0
  i32 command[0x20];             // 0x0b8
  i32 argument[0x20];            // 0x138
  i32 count;                     // 0x1b8
  i32 read_index;                // 0x1bc
  i32 write_index;               // 0x1c0
  i32 unk1c4;                    // 0x1c4
  volatile i32 decoded_bytes;    // 0x1c8
  i32 buffer_write_position;     // 0x1cc
  i32 loop_flags;                // 0x1d0
  i32 unk1d4;                    // 0x1d4
  i32 pending_bytes;             // 0x1d8
  WavReader *decoder;            // 0x1dc
  char stream_path[0x105];       // 0x1e0
  char current_path[0x105];      // 0x2e5
  u16 pad3ea;                    // 0x3ea
  f32 start_offset;              // 0x3ec
  f32 current_offset;            // 0x3f0
  i32 stream_running;            // 0x3f4
  i32 serial;                    // 0x3f8
  SqSound *factory;              // 0x3fc

  SoundQueue(SqSound *factory_value, i32 mode);
  ~SoundQueue() { Shutdown(); }
  void *ScalarDelete(u32 flags);
  void Shutdown();
  u32 Run();
  i32 FillBuffer(i32 bytes, u32 flags);
  i32 CreateBuffer(const SqFormat *format);
  i32 Push(i32 a, i32 b);
  i32 Pop(i32 *out);
  bool Contains(i32 v);
  i32 Load(const char *path, f32 offset);
  i32 Play(i32 flags);
  i32 Stop();
  i32 Pause();
  i32 Unpause();
  int SetVolume(i32 v);
  __declspec(noinline) int Check();
  int GetStatus();
  void Suspend();
  void Resume();
  void StartTimer();
  void StopTimer();
};

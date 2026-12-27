// batman/, file unknown: WavReader (RTTI .?AVWavReader@@, vtable 0x8675cc),
// 0x53a4b0..0x53aaf4. Slots: deleting dtor, Open(nudathdr_s*, ...),
// Open(char*, ...), Close, GetFormat, GetSize, ResetFile, Read, SetOffset.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nucore/nustub.h"
#include <stdio.h>
#include <string.h>
// windows.h
#include "../nu2api/numath/nuinline_unk.h"
#include "soundqueue_unk.h"
#include <windows.h>

// GLOBAL: LEGOBATMAN 0x009e7c18
static i32 g_unk009e7c18 = 0;
// GLOBAL: LEGOBATMAN 0x009e7c1c
i32 g_unk009e7c1c = 0;
// GLOBAL: LEGOBATMAN 0x009e7c20
i32 g_unk009e7c20 = 0;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00539220
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

// The Ogg Vorbis seek callback (vorbisfile.h _ov_header_fseek_wrap).
// FUNCTION: LEGOBATMAN 0x00539240
i32 Unk_00539240(FILE *f, __int64 offset, i32 whence) {
  if (f == NULL) {
    return -1;
  }
  return fseek(f, (long)offset, whence);
}

struct Unk539260Format {
  u16 pad00;
  u16 v02; // 0x2
  u32 v04; // 0x4
};

struct Unk539260 {
  u8 pad00[0x1e];
  u16 v1e; // 0x1e
  u32 v20; // 0x20
  i32 Differs(const Unk539260Format *format);
};

// FUNCTION: LEGOBATMAN 0x00539260
i32 Unk539260::Differs(const Unk539260Format *format) {
  if (v20 != format->v04) {
    return 1;
  }
  return v1e != format->v02;
}

// Raw view of the dat header: only the archive file name is evidenced.
struct nudathdr_s {
  u8 pad00[0xbc];
  char *file_name; // 0xbc
};

// Looks a file up in the dat; returns its offset and size.
int NuDatGetFileInfo(struct NUDATHDR *header, char *name,
                     union _LARGE_INTEGER *offset, int *length);

// Raw view of the WAVEFORMATEX at 0x18.
struct WRFORMAT_s {
  u16 format_tag;        // 0x18
  u16 channels;          // 0x1a
  u32 samples_per_sec;   // 0x1c
  u32 avg_bytes_per_sec; // 0x20
  u16 block_align;       // 0x24
  u16 bits_per_sample;   // 0x26
  u16 cb_size;           // 0x28
};

// The 8-byte base at 0x10 does not pad the vfptr: 4-byte packing.
#pragma pack(push, 4)
class WavReader {
public:
  WavReader();
  virtual ~WavReader();
  virtual HRESULT Open(char *name, WAVEFORMATEX *wfx);
  virtual HRESULT Open(nudathdr_s *hdr, char *name, WAVEFORMATEX *wfx);
  virtual HRESULT Close();
  virtual WRFORMAT_s *GetFormat();
  virtual u32 GetSize();
  virtual HRESULT ResetFile();
  virtual HRESULT Read(u8 *buf, u32 size, u32 *read);
  virtual i32 SetOffset(f32 offset);

  struct CHUNKINFO {
    u32 id;     // 0x00
    u32 size;   // 0x04
    u32 offset; // 0x08, data start relative to base
  };

  u32 MakeFourCC(char *s);
  BOOL FindChunk(HANDLE file, char *id, CHUNKINFO *ck);
  BOOL LeaveChunk(HANDLE file, CHUNKINFO *ck);
  BOOL SetFilePointer64(HANDLE file, LONGLONG distance, LONGLONG *new_pos,
                        DWORD method);

  u32 u04;     // 0x04
  HANDLE file; // 0x08
  u8 pad0c[0x10 - 0xc];
  LARGE_INTEGER base; // 0x10, start of the wave data in the file
  WRFORMAT_s format;  // 0x18
  i32 data_start;     // 0x2c
  i32 data_end;       // 0x30
  i32 position;       // 0x34
  i32 data_offset;    // 0x38
  u32 data_size;      // 0x3c
};
#pragma pack(pop)

// GLOBAL: LEGOBATMAN 0x008a6ad4
extern "C" const GUID IID_IDirectSoundBuffer8;

// FUNCTION: LEGOBATMAN 0x005393a0
i32 SoundQueue::Push(i32 a, i32 b) {
  i32 r = 0;
  EnterCriticalSection((CRITICAL_SECTION *)lock);
  if (count < 0x20) {
    command[write_index] = a;
    argument[write_index] = b;
    r = 1;
    write_index = (write_index + 1) & 0x1f;
    count++;
  }
  LeaveCriticalSection((CRITICAL_SECTION *)lock);
  if (r) {
    SetEvent((HANDLE)wait_events[1]);
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x00539420
i32 SoundQueue::Pop(i32 *out) {
  i32 r = 0;
  EnterCriticalSection((CRITICAL_SECTION *)lock);
  if (count > 0) {
    r = command[read_index];
    if (out != NULL) {
      *out = argument[read_index];
    }
    read_index = (read_index + 1) & 0x1f;
    count += -1;
  }
  LeaveCriticalSection((CRITICAL_SECTION *)lock);
  return r;
}

// FUNCTION: LEGOBATMAN 0x00539480
bool SoundQueue::Contains(i32 v) {
  bool found = false;
  EnterCriticalSection((CRITICAL_SECTION *)lock);
  for (i32 i = 0; i != count; i++) {
    if (command[i] == v) {
      found = true;
      break;
    }
  }
  LeaveCriticalSection((CRITICAL_SECTION *)lock);
  return found;
}

// FUNCTION: LEGOBATMAN 0x00539290
i32 SoundQueue::CreateBuffer(const SqFormat *format) {
  if (volume_sink != NULL) {
    EnterCriticalSection((CRITICAL_SECTION *)volume_lock);
    volume_sink->Release();
    volume_sink = NULL;
    wave_format.samples_per_sec = format->samples_per_sec;
    wave_format.channels = format->channels;
    wave_format.block_align = format->block_align;
    wave_format.bits_per_sample = format->bits_per_sample;
    wave_format.avg_bytes_per_sec = format->avg_bytes_per_sec;
    buffer_seconds = 4;
    memset(&descriptor, 0, sizeof(descriptor));
    descriptor.size = sizeof(descriptor);
    descriptor.flags = 0x10080;
    descriptor.bytes = buffer_seconds * wave_format.avg_bytes_per_sec;
    descriptor.format = &wave_format;
    SqSoundBuffer *buffer = NULL;
    volume_sink = NULL;
    if (factory->CreateSoundBuffer(&descriptor, &buffer, NULL) >= 0) {
      if (buffer->QueryInterface(&IID_IDirectSoundBuffer8,
                                 (void **)&volume_sink) >= 0) {
        volume_sink->SetVolume(requested_volume);
        applied_volume;
        requested_volume;
        applied_volume = requested_volume;
      }
      buffer->Release();
    }
    LeaveCriticalSection((CRITICAL_SECTION *)volume_lock);
  }
  return 0;
}

// The compiled-out sprintf leaves only its buffer's security cookie (that there
// was a message is a guess: only the cookie is evidenced).
// FUNCTION: LEGOBATMAN 0x005394e0
i32 SoundQueue::FillBuffer(i32 bytes, u32 flags) {
  u32 read_count;
  if (stream_state != 1 && stream_state != 2) {
    return 0;
  }
  if (volume_sink == NULL) {
    return 0;
  }
  u32 play_cursor;
  i32 filled = 0;
  HRESULT result = volume_sink->GetCurrentPosition(&play_cursor, NULL);
  if (result >= 0) {
    i32 total = wave_format.avg_bytes_per_sec * buffer_seconds;
    i32 available = (i32)play_cursor - buffer_write_position;
    if (available < 0) {
      available += total;
    }
    if ((flags & 2) == 0) {
      bytes = MIN(available, 2 * (i32)wave_format.avg_bytes_per_sec);
      i32 &position = buffer_write_position;
      if (bytes + position > total) {
        bytes = total - position;
      }
    }
  }
  if ((flags & 2) == 0 && (i32)play_cursor >= buffer_write_position &&
      (i32)play_cursor < bytes + buffer_write_position) {
    return 0;
  }
  i32 amount = decoder->GetSize() - decoded_bytes;
  i32 decoded;
  if (bytes < amount) {
    decoded = bytes;
  } else {
    decoded = decoder->GetSize() - decoded_bytes;
  }
  void *ptr[2];
  u32 size[2];
  if (0) {
    char message[256];
    sprintf(message, "");
  }
  result = volume_sink->Lock(buffer_write_position, bytes, &ptr[0], &size[0],
                             &ptr[1], &size[1], 0);
  if (result == (HRESULT)0x88780096) {
    if (volume_sink->Restore() >= 0) {
      result = volume_sink->Lock(buffer_write_position, bytes, &ptr[0],
                                 &size[0], &ptr[1], &size[1], 0);
    }
  }
  if (result >= 0) {
    if (size[0] < (u32)bytes) {
      volume_sink->Unlock(ptr[0], 0, ptr[1], 0);
    } else {
      if ((flags & 1) != 0) {
        decoded = 0;
      } else if (decoded != 0) {
        if (decoder->Read((u8 *)ptr[0], decoded, &read_count) < 0) {
          decoded_bytes = decoder->GetSize();
          decoded = 0;
          if (volume_sink->Stop() >= 0) {
            stream_state = 0;
          }
        } else if (read_count != (u32)decoded) {
          decoded_bytes = decoder->GetSize();
          decoded = 0;
          if (volume_sink->Stop() >= 0) {
            stream_state = 0;
          }
        }
      }
      if ((loop_flags & 1) != 0) {
        if (decoded < bytes) {
          i32 block;
          do {
            decoder->ResetFile();
            decoded_bytes = 0;
            block =
                MIN((i32)(decoder->GetSize() - decoded_bytes), bytes - decoded);
            if (decoder->Read((u8 *)ptr[0] + decoded, block, &read_count) < 0 ||
                read_count != (u32)block) {
              decoded_bytes = decoder->GetSize();
              memset(ptr[0], 0, bytes);
              if (volume_sink->Stop() >= 0) {
                stream_state = 0;
              }
              break;
            }
            decoded += block;
          } while (decoded < bytes);
          decoded = block;
        }
      } else if (decoded < bytes) {
        memset((u8 *)ptr[0] + decoded, 0, bytes - decoded);
        i32 total = buffer_seconds * wave_format.avg_bytes_per_sec;
        if (decoded != 0) {
          g_unk009e7c20 = total;
          g_unk009e7c1c = play_cursor;
        } else {
          i32 elapsed;
          if ((i32)play_cursor >= g_unk009e7c1c) {
            elapsed = (i32)play_cursor - g_unk009e7c1c;
          } else {
            elapsed = total - g_unk009e7c1c + play_cursor;
          }
          g_unk009e7c20 -= elapsed;
          g_unk009e7c1c = play_cursor;
          if (g_unk009e7c20 <= 0) {
            ++pending_bytes;
          }
        }
      }
      volume_sink->Unlock(ptr[0], bytes, ptr[1], 0);
    }
    decoded_bytes += decoded;
    buffer_write_position =
        (u32)(buffer_write_position + bytes) %
        (u32)(buffer_seconds * wave_format.avg_bytes_per_sec);
    filled = 1;
  }
  return filled;
}

// FUNCTION: LEGOBATMAN 0x00539860
i32 SoundQueue::Load(const char *path, f32 offset) {
  if (this == 0)
    return 0;
  if (active == 0)
    return 0;
  NuStrNCpy(stream_path, path, 0x104);
  start_offset = offset;
  return Push(1, 0);
}

// FUNCTION: LEGOBATMAN 0x005398b0
i32 SoundQueue::Play(i32 flags) {
  if (this == 0)
    return 0;
  if (active == 0)
    return 0;
  return Push(2, flags);
}

// FUNCTION: LEGOBATMAN 0x005398d0
i32 SoundQueue::Stop() {
  if (this == 0)
    return 0;
  if (active == 0)
    return 0;
  return Push(3, 0);
}

// FUNCTION: LEGOBATMAN 0x005398f0
i32 SoundQueue::Pause() {
  if (this == 0)
    return 0;
  if (active == 0)
    return 0;
  return Push(4, 0);
}

// FUNCTION: LEGOBATMAN 0x00539910
i32 SoundQueue::Unpause() {
  if (this == 0)
    return 0;
  if (active == 0)
    return 0;
  return Push(5, 0);
}

// IDirectSoundBuffer as its C vtable: SetVolume below reads the table through
// one load of the pointer and passes a second.
struct SqBufferCVtbl {
  void *slots[15];
  void(__stdcall *SetVolume)(SqSoundBuffer *self, i32 volume);
};
struct SqBufferC {
  SqBufferCVtbl *vtbl;
};

// FUNCTION: LEGOBATMAN 0x00539930
int SoundQueue::SetVolume(i32 v) {
  if (this == NULL) {
    return 0;
  }
  applied_volume;
  EnterCriticalSection((CRITICAL_SECTION *)volume_lock);
  SqBufferC *s = (SqBufferC *)volume_sink;
  requested_volume = v;
  if (s != NULL) {
    s->vtbl->SetVolume(volume_sink, requested_volume);
    applied_volume = requested_volume;
  }
  LeaveCriticalSection((CRITICAL_SECTION *)volume_lock);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00539990
int SoundQueue::Check() {
  if (this == NULL)
    return 1;
  if (count == 0) {
    if (stream_state == 0)
      return 1;
    if (stream_state == 3)
      return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005399c0
int SoundQueue::GetStatus() {
  if (this == NULL)
    return 0;
  if (Contains(3))
    return 2;
  if (stream_state == 2 || (stream_state == 3 && stream_flags != 0))
    return 1;
  return Check() ? 0 : 2;
}

// FUNCTION: LEGOBATMAN 0x00539a10
void SoundQueue::Suspend() {
  if (this != NULL) {
    EnterCriticalSection((CRITICAL_SECTION *)operation_lock);
    EnterCriticalSection((CRITICAL_SECTION *)volume_lock);
    if (stream_state == 2 && volume_sink != NULL) {
      volume_sink->Stop();
    }
    LeaveCriticalSection((CRITICAL_SECTION *)volume_lock);
    stream_running = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x00539a60
void SoundQueue::Resume() {
  if (this != NULL && stream_running != 0) {
    EnterCriticalSection((CRITICAL_SECTION *)volume_lock);
    if (stream_state == 2 && volume_sink != NULL) {
      volume_sink->Play(0, 0, 1);
    }
    LeaveCriticalSection((CRITICAL_SECTION *)volume_lock);
    stream_running = 0;
    LeaveCriticalSection((CRITICAL_SECTION *)operation_lock);
  }
}

// FUNCTION: LEGOBATMAN 0x00539ac0
void SoundQueue::StartTimer() {
  if (timer_id) {
    timeKillEvent(timer_id);
  }
  timer_id = timeSetEvent(0x1f4, 0x64, (LPTIMECALLBACK)wait_events[0], 0, 0x21);
}

// FUNCTION: LEGOBATMAN 0x00539af0
void SoundQueue::StopTimer() {
  if (timer_id)
    timeKillEvent(timer_id);
  timer_id = 0;
}

// FUNCTION: LEGOBATMAN 0x00539b10
void SoundQueue::Shutdown() {
  if (this != NULL) {
    if (active != 0) {
      if (stream_running != 0) {
        Resume();
      }
      if (active != 0) {
        Push(3, 0);
      }
      Push(6, 0);
      if (thread != 0) {
        do {
          Sleep(10);
        } while (thread != 0);
      }
    }
    if (decoder != NULL) {
      delete decoder;
    }
    decoder = NULL;
    DeleteCriticalSection((CRITICAL_SECTION *)volume_lock);
    DeleteCriticalSection((CRITICAL_SECTION *)operation_lock);
    DeleteCriticalSection((CRITICAL_SECTION *)lock);
    if (wait_events[1] != -1) {
      CloseHandle((HANDLE)wait_events[1]);
    }
    if (wait_events[0] != -1) {
      CloseHandle((HANDLE)wait_events[0]);
    }
    u32 t = timer_id;
    wait_events[1] = -1;
    wait_events[0] = -1;
    if (t != 0) {
      timeKillEvent(t);
    }
    SqSoundBuffer *sink = volume_sink;
    timer_id = 0;
    if (sink != NULL) {
      sink->Release();
    }
    volume_sink = NULL;
    active = 0;
  }
}

// Debug log, compiled out except for its arguments.

// FUNCTION: LEGOBATMAN 0x00539c00
u32 SoundQueue::Run() {
  i32 quitting = 0;
  i32 command_arg;
  do {
    u32 wait =
        WaitForMultipleObjects(2, (HANDLE *)wait_events, FALSE, INFINITE);
    switch (wait) {
    case 1: {
      ResetEvent((HANDLE)wait_events[1]);
      i32 cmd = Pop(&command_arg);
      while (cmd != 0) {
        EnterCriticalSection((CRITICAL_SECTION *)operation_lock);
        switch (cmd) {
        case 1: {
          NuStrNCpy(current_path, stream_path, 0x104);
          current_offset = start_offset;
          if (stream_state == 2) {
            if (timer_id != 0) {
              timeKillEvent(timer_id);
            }
            timer_id = 0;
            SqSoundBuffer *buffer = volume_sink;
            if (buffer != NULL) {
              buffer->Stop();
            }
            Unk_00539210();
          }
          stream_flags = 0;
          stream_state = 0;
          pending_bytes = 0;
          decoded_bytes = 0;
          buffer_write_position = 0;
          decoder_state = -1;
          decoder->Close();
          WAVEFORMATEX format;
          if (decoder->Open(NULL, current_path, &format) >= 0) {
            if (wave_format.samples_per_sec != format.nSamplesPerSec ||
                wave_format.channels != format.nChannels) {
              CreateBuffer((SqFormat *)&format);
            }
            decoder_state = 1;
            Unk_00539210();
          }
          break;
        }
        case 2:
          if ((i32)decoder_state >= 0) {
            if (stream_state == 2) {
              break;
            }
            Unk_00539210(current_path);
            pending_bytes = 0;
            stream_flags = 0;
            decoded_bytes = 0;
            buffer_write_position = 0;
            loop_flags = 0;
            decoder->ResetFile();
            i32 duration = buffer_seconds * 1000;
            if (duration < 2000) {
              duration = 2000;
            }
            u32 preload =
                (u32)(wave_format.avg_bytes_per_sec * duration) / 1000;
            stream_state = 1;
            decoded_bytes = decoder->SetOffset(current_offset);
            SqSoundBuffer *buffer = volume_sink;
            if (buffer != NULL) {
              buffer->SetCurrentPosition(0);
            }
            FillBuffer(preload, 2);
            buffer = volume_sink;
            if (buffer != NULL && buffer->SetCurrentPosition(0) >= 0) {
              if ((command_arg & 2) != 0) {
                stream_state = 3;
                loop_flags = command_arg;
                Unk_00539210(this);
                StartTimer();
                break;
              }
              buffer = volume_sink;
              if (buffer->Play(0, 0, 1) >= 0) {
                stream_flags = 1;
                stream_state = 2;
                loop_flags = command_arg;
                Unk_00539210(this);
                StartTimer();
                break;
              }
            }
            Unk_00539210();
            if (timer_id != 0) {
              timeKillEvent(timer_id);
            }
            timer_id = 0;
          } else {
            if (timer_id != 0) {
              timeKillEvent(timer_id);
            }
            timer_id = 0;
            Unk_00539210(this);
          }
          break;
        case 3: {
          if (timer_id != 0) {
            timeKillEvent(timer_id);
          }
          timer_id = 0;
          SqSoundBuffer *buffer = volume_sink;
          if (buffer != NULL && buffer->Stop() >= 0) {
            Unk_00539210();
            buffer_write_position = 0;
            FillBuffer(buffer_seconds * wave_format.avg_bytes_per_sec, 3);
          }
          stream_state = 0;
          break;
        }
        case 4:
          if (stream_state == 2) {
            if (timer_id != 0) {
              timeKillEvent(timer_id);
            }
            timer_id = 0;
            SqSoundBuffer *buffer = volume_sink;
            if (buffer != NULL && buffer->Stop() >= 0) {
              stream_state = 3;
              Unk_00539210(this);
            }
          }
          break;
        case 5:
          if (stream_state == 3 && volume_sink != NULL &&
              volume_sink->Play(0, 0, 1) >= 0) {
            stream_state = 2;
            stream_flags = 1;
            Unk_00539210(this);
            if (timer_id != 0) {
              timeKillEvent(timer_id);
            }
            timer_id =
                timeSetEvent(500, 100, (LPTIMECALLBACK)wait_events[0], 0, 0x21);
          }
          break;
        case 6:
          thread = 0;
          quitting = 1;
          break;
        }
        LeaveCriticalSection((CRITICAL_SECTION *)operation_lock);
        cmd = Pop(&command_arg);
        i32 volume = applied_volume;
        if (volume != requested_volume || applied_volume == 1) {
          EnterCriticalSection((CRITICAL_SECTION *)volume_lock);
          if (volume_sink != NULL) {
            volume_sink->SetVolume(requested_volume);
            Unk_00539210(serial, requested_volume, applied_volume);
            applied_volume = requested_volume;
          }
          LeaveCriticalSection((CRITICAL_SECTION *)volume_lock);
        }
      }
      break;
    }
    case 0:
      if ((i32)decoder_state >= 0) {
        FillBuffer((u32)(buffer_seconds * wave_format.avg_bytes_per_sec) >> 2,
                   0);
        if (pending_bytes > 0 && stream_state == 2) {
          if (volume_sink != NULL) {
            volume_sink->Stop();
          }
          stream_state = 0;
          Unk_00539210();
          if (timer_id != 0) {
            timeKillEvent(timer_id);
          }
          timer_id = 0;
        }
      }
      break;
    }
    i32 volume = applied_volume;
    if (volume != requested_volume || applied_volume == 1) {
      EnterCriticalSection((CRITICAL_SECTION *)volume_lock);
      if (volume_sink != NULL) {
        volume_sink->SetVolume(requested_volume);
        Unk_00539210(serial, requested_volume, applied_volume);
        applied_volume = requested_volume;
      }
      LeaveCriticalSection((CRITICAL_SECTION *)volume_lock);
    }
  } while (quitting == 0);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0053a160
static u32 __stdcall SoundQueueThread(void *context) {
  return ((SoundQueue *)context)->Run();
}

// Concrete decoder: only its constructor and size matter here.
class OggReader : public WavReader {
public:
  OggReader();
  u32 pad040[(0x338 - 0x40) / 4];
};

// FUNCTION: LEGOBATMAN 0x0053a170
SoundQueue::SoundQueue(SqSound *factory_value, i32 mode) {
  i32 counter = g_unk009e7c18;
  serial = counter;
  g_unk009e7c18 = counter + 1;
  factory = factory_value;
  active = 0;
  format_mode = mode;
  memset(&wave_format, 0, sizeof(wave_format));
  memset(stream_path, 0, 0x105);
  memset(current_path, 0, 0x105);
  wave_format.tag = 1;
  switch (format_mode) {
  case 1:
    wave_format.channels = 1;
    wave_format.samples_per_sec = 22050;
    wave_format.block_align = 1;
    wave_format.bits_per_sample = 8;
    buffer_seconds = 4;
    break;
  case 2:
    wave_format.channels = 1;
    wave_format.samples_per_sec = 22050;
    wave_format.block_align = 2;
    wave_format.bits_per_sample = 16;
    buffer_seconds = 3;
    break;
  case 3:
    wave_format.channels = 2;
    wave_format.samples_per_sec = 22050;
    wave_format.block_align = 2;
    wave_format.bits_per_sample = 8;
    buffer_seconds = 3;
    break;
  case 4:
    wave_format.channels = 2;
    wave_format.samples_per_sec = 22050;
    wave_format.block_align = 4;
    wave_format.bits_per_sample = 16;
    buffer_seconds = 3;
    break;
  case 5:
    wave_format.channels = 1;
    wave_format.samples_per_sec = 44100;
    wave_format.block_align = 2;
    wave_format.bits_per_sample = 16;
    buffer_seconds = 3;
    break;
  case 6:
    wave_format.channels = 2;
    wave_format.samples_per_sec = 44100;
    wave_format.block_align = 4;
    wave_format.bits_per_sample = 16;
    buffer_seconds = 4;
    break;
  case 7:
    wave_format.channels = 1;
    wave_format.samples_per_sec = 48000;
    wave_format.block_align = 2;
    wave_format.bits_per_sample = 16;
    buffer_seconds = 3;
    break;
  case 8:
    wave_format.channels = 2;
    wave_format.samples_per_sec = 48000;
    wave_format.block_align = 4;
    wave_format.bits_per_sample = 16;
    buffer_seconds = 3;
    break;
  }
  wave_format.avg_bytes_per_sec =
      wave_format.block_align * wave_format.samples_per_sec;
  memset(&descriptor, 0, sizeof(descriptor));
  descriptor.size = sizeof(descriptor);
  descriptor.flags = 0x10080;
  descriptor.bytes = buffer_seconds * wave_format.avg_bytes_per_sec;
  descriptor.format = &wave_format;
  SqSoundBuffer *temporary = NULL;
  volume_sink = NULL;
  wait_events[0] = wait_events[1] = -1;
  count = read_index = write_index = 0;
  decoder_state = -1;
  loop_flags = 0;
  stream_running = 0;
  requested_volume = 0;
  applied_volume = 1;
  decoder = new OggReader;
  if (decoder == NULL) {
    Unk_00539210();
  }
  stream_state = 0;
  InitializeCriticalSection((CRITICAL_SECTION *)lock);
  InitializeCriticalSection((CRITICAL_SECTION *)operation_lock);
  InitializeCriticalSection((CRITICAL_SECTION *)volume_lock);
  if (factory_value->CreateSoundBuffer(&descriptor, &temporary, NULL) >= 0) {
    if (temporary->QueryInterface(&IID_IDirectSoundBuffer8,
                                  (void **)&volume_sink) >= 0) {
      wait_events[0] = (i32)CreateEventA(NULL, FALSE, FALSE, NULL);
      wait_events[1] = (i32)CreateEventA(NULL, TRUE, FALSE, NULL);
      if (wait_events[0] != -1 && wait_events[1] != -1) {
        thread =
            (i32)CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)SoundQueueThread,
                              this, CREATE_SUSPENDED, (LPDWORD)&thread_id);
        if (thread != 0) {
          ResumeThread((HANDLE)thread);
          Unk_00539210();
          active = 1;
        }
      }
    }
    temporary->Release();
  }
  if (active == 0) {
    Unk_00539210();
  }
}

// FUNCTION: LEGOBATMAN 0x0053a480
// Debug report, compiled out.
static void WavDebugUnk0053a480(...) {}

// FUNCTION: LEGOBATMAN 0x0053a4b0
WavReader::WavReader() { file = 0; }

// FUNCTION: LEGOBATMAN 0x0053a4c0
HRESULT WavReader::Open(char *name, WAVEFORMATEX *wfx) { return E_FAIL; }

// FUNCTION: LEGOBATMAN 0x0053a4d0
WRFORMAT_s *WavReader::GetFormat() { return &format; }

// FUNCTION: LEGOBATMAN 0x0053a4e0
u32 WavReader::MakeFourCC(char *s) {
  return ((((s[3] << 8) | s[2]) << 8 | s[1]) << 8) | s[0];
}

// FUNCTION: LEGOBATMAN 0x0053a510
u32 WavReader::GetSize() {
  if (file != 0)
    return (data_end - data_start) * format.block_align;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0053a530
HRESULT WavReader::ResetFile() {
  if (file != 0) {
    position = data_start;
    return S_OK;
  }
  return E_FAIL;
}

// FUNCTION: LEGOBATMAN 0x0053a550
HRESULT WavReader::Close() {
  if (file != 0) {
    CloseHandle(file);
    file = 0;
    return S_OK;
  }
  return E_FAIL;
}

// FUNCTION: LEGOBATMAN 0x0053a580
i32 WavReader::SetOffset(f32 offset) {
  u32 align = format.block_align;
  position = (i32)((f32)(format.avg_bytes_per_sec / align) * offset);
  position = MAX(data_start, MIN(data_end, position));
  return format.block_align * position;
}

// FUNCTION: LEGOBATMAN 0x0053a5f0
BOOL WavReader::SetFilePointer64(HANDLE file, LONGLONG distance,
                                 LONGLONG *new_pos, DWORD method) {
  LARGE_INTEGER dist;
  LARGE_INTEGER pos;
  dist.QuadPart = distance;
  BOOL ok = SetFilePointerEx(file, dist, &pos, method);
  if (new_pos != 0)
    *new_pos = pos.QuadPart;
  return ok;
}

// FUNCTION: LEGOBATMAN 0x0053a630
WavReader::~WavReader() {
  if (file != 0) {
    CloseHandle(file);
    file = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0053a650
BOOL WavReader::FindChunk(HANDLE file, char *id, CHUNKINFO *ck) {
  u32 fourcc = MakeFourCC(id);
  DWORD read;
  LARGE_INTEGER pos;
  LARGE_INTEGER dist;
  while (ReadFile(file, ck, 8, &read, NULL) && read == 8) {
    if (ck->id == fourcc) {
      dist.QuadPart = 0;
      SetFilePointerEx(file, dist, &pos, FILE_CURRENT);
      ck->offset = pos.LowPart - base.LowPart;
      return TRUE;
    }
    dist.QuadPart = ck->size;
    if (SetFilePointerEx(file, dist, &pos, FILE_CURRENT) == -1)
      break;
  }
  return FALSE;
}

// FUNCTION: LEGOBATMAN 0x0053a710
BOOL WavReader::LeaveChunk(HANDLE file, CHUNKINFO *ck) {
  LARGE_INTEGER pos;
  LARGE_INTEGER dist;
  dist.QuadPart = (LONGLONG)ck->offset + ck->size + base.QuadPart;
  return SetFilePointerEx(file, dist, &pos, FILE_BEGIN) != -1;
}

// FUNCTION: LEGOBATMAN 0x0053a760
HRESULT WavReader::Open(nudathdr_s *hdr, char *name, WAVEFORMATEX *wfx) {
  struct {
    u32 riff;
    u32 size;
    u32 wave;
  } riff;
  DWORD read;
  CHUNKINFO ck;
  file = 0;
  base.QuadPart = 0;
  if (hdr != NULL) {
    u32 size;
    if (NuDatGetFileInfo((struct NUDATHDR *)hdr, name,
                         (union _LARGE_INTEGER *)&base, (i32 *)&size)) {
      WavDebugUnk0053a480(name);
      file = CreateFileA(hdr->file_name, GENERIC_READ, FILE_SHARE_READ, NULL,
                         OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
      if (file != INVALID_HANDLE_VALUE)
        SetFilePointer64(file, base.QuadPart, NULL, FILE_BEGIN);
      else {
        WavDebugUnk0053a480(hdr->file_name);
      }
    }
  } else {
    WavDebugUnk0053a480(name);
    file =
        CreateFileA(name, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                    FILE_FLAG_SEQUENTIAL_SCAN | FILE_ATTRIBUTE_READONLY, NULL);
  }
  if (file != INVALID_HANDLE_VALUE) {
    if (ReadFile(file, &riff, 12, &read, NULL) && read == 12 &&
        riff.riff == 0x46464952 && riff.wave == 0x45564157 &&
        FindChunk(file, "fmt ", &ck) && ck.size >= 16) {
      memset(&format, 0, sizeof(WAVEFORMATEX));
      if (ReadFile(file, &format, 16, &read, NULL) && read == 16) {
        format.cb_size = 0;
        if (wfx != NULL)
          *wfx = *(WAVEFORMATEX *)&format;
        if (format.format_tag == 1) {
          LeaveChunk(file, &ck);
          if (FindChunk(file, "data", &ck)) {
            data_offset = ck.offset;
            data_size = ck.size;
            if (ck.size != 0) {
              data_end = (i32)ck.size / format.block_align - 1;
              data_start = 0;
              position = 0;
              return S_OK;
            }
          }
        }
      }
    }
    CloseHandle(file);
    file = 0;
    return E_FAIL;
  }
  WavDebugUnk0053a480(name);
  return E_FAIL;
}

// FUNCTION: LEGOBATMAN 0x0053a990
HRESULT WavReader::Read(u8 *buf, u32 size, u32 *read) {
  if (file != 0) {
    i32 blocks = size / format.block_align;
    if (blocks >= data_end - position)
      blocks = data_end - position;
    i32 amount = blocks * format.block_align;
    i32 offset = position * format.block_align;
    if ((u32)amount != size) {
      WavDebugUnk0053a480();
      WavDebugUnk0053a480(size, amount);
    }
    DWORD got;
    if (SetFilePointer64(file, base.QuadPart + (i64)offset + data_offset, NULL,
                         FILE_BEGIN)) {
      if (ReadFile(file, buf, amount, &got, NULL) && (u32)amount == got) {
        if (read != 0)
          *read = got;
        position += blocks;
        return S_OK;
      }
      WavDebugUnk0053a480();
      WavDebugUnk0053a480(amount);
      WavDebugUnk0053a480(got);
      WavDebugUnk0053a480(size);
    } else {
      WavDebugUnk0053a480();
      WavDebugUnk0053a480(offset);
      WavDebugUnk0053a480(data_offset);
      WavDebugUnk0053a480(GetSize());
    }
  }
  if (read != 0)
    *read = 0;
  return E_FAIL;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_0053a4b0(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

// SYNTHETIC: LEGOBATMAN 0x0053aac0 WavReader::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x0053ab00
void Unk_0053ab00(void) {}

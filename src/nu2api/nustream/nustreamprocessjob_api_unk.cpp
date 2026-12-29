// nustream/, file unknown: what the game calls to run a job.
// Compiled without optimisation (UNOPTIMISED in tools/match.py).
#include "../numath/nuinline_unk.h"
#include "nustreamprocess_unk.h"
#include <string.h>

template <class T> inline T AlignUp(T n, u32 align) {
  return (T)((n + (align - 1)) & ~(T)(align - 1));
}

// FUNCTION: LEGOBATMAN 0x00590950
NuStreamProcessJob::NuStreamProcessJob() { InitializeFirst(); }

// FUNCTION: LEGOBATMAN 0x00590970
NuStreamProcessJob *NuStreamProcessJob::Create(u32 binary_id) {
  return NuStreamProcessManager::CreateJob(binary_id);
}

// FUNCTION: LEGOBATMAN 0x00590990
void NuStreamProcessJob::Destroy() {
  NuStreamProcessManager::RegisterAvailableJob(this);
}

// FUNCTION: LEGOBATMAN 0x005909b0
void NuStreamProcessJob::Run() {
  if (sync) {
    NuStreamProcessManager::SubmitSyncCommand();
  }
  NuStreamProcessManager::Submit(this);
}

// FUNCTION: LEGOBATMAN 0x005909e0
void NuStreamProcessJob::AddArgument(const void *pointer, u32 size, u32 unk30,
                                     const void *data, u32 data_size,
                                     bool unk34, bool unk38) {
  NuStreamProcessArgument *block;
  i32 ident;
  NuStreamProcessPacketEntry *chunk;
  chunk = &entries[argument_count];
  ident = size;
  block = arguments[argument_count];
  if (same_binary == 0) {
    chunk->header_size = AlignUp<i32>(0x40, 0x10);
    block->data.address = 0;
    block->next = 0;
    block->unk34 = unk34;
    block->unk38 = unk38;
    chunk->data = (char *)block + chunk->header_size;
    chunk->data_size = AlignUp<i32>(data_size, 0x10);
    if (argument_count != 0) {
      arguments[argument_count - 1]->next =
          (char *)block - (char *)arguments[argument_count - 1];
    }
    arguments[argument_count] = block;
    packet_end = (char *)arguments[argument_count] + chunk->header_size +
                 chunk->data_size;
    if (argument_count + 1 < 9) {
      arguments[argument_count + 1] = (NuStreamProcessArgument *)packet_end;
    }
  }
  block->unk28 = 0;
  block->unk30 = unk30;
  block->size = ident;
  block->source = (i32)pointer;
  block->offset = chunk->header_size;
  if (data != 0) {
    memcpy(chunk->data, data, data_size);
  }
  argument_count++;
}

// SYNTHETIC: LEGOBATMAN 0x00590b70 AlignUp<int>
// SYNTHETIC: LEGOBATMAN 0x00590b90 NuVec4Set

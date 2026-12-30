// nustream/, file unknown: preparing and running a job.
// Compiled without optimisation (UNOPTIMISED in tools/match.py).
#include "../numath/nuinline_unk.h"
#include "nustreamprocess_unk.h"

void NuStreamProcessJob::Initialize() {
  InitializeFirst();
  binary = 0;
  same_binary = 0;
  arguments[0] = (NuStreamProcessArgument *)packet;
}

void NuStreamProcessJob::InitializeFirst() {
  control_job = 0;
  sync = 0;
  argument_count = 0;
  unkac = 0;
}

void NuStreamProcessJob::SetToControlJob() {
  control_job = 1;
  SetBinary(NuStreamProcessManager::GetBinary(0)->id);
}

void NuStreamProcessJob::SetBinary(u32 binary_id) {
  same_binary = (binary && binary->id == binary_id) ? 1 : 0;
  if (!same_binary) {
    binary = NuStreamProcessManager::GetBinaryById(binary_id);
    do {
    } while (0);
  }
  unka8 = 0;
  unkb0 = 0;
  unka4 = 0x40000;
}

u32 GetJobArguments(NuStreamProcessArgument **&args, NuStreamProcessJob *job) {
  args = job->GetArguments();
  u32 n = job->GetArgumentCount();
  for (u32 i = 0; i < n; i++) {
    args[i]->data = args[i]->source_pointer;
    if (args[i]->offset) {
      args[i]->offset = args[i]->offset + (i32)args[i];
    }
  }
  return n;
}

void NuStreamProcessJob::ResolvePacketInfo() {
  i32 unused = 0;
  for (u32 i = 0; i < GetArgumentCount(); i++) {
    NuStreamProcessArgument *item = arguments[i];
    item->unk20 = item->size;
    item->unk24 = item->unk20;
    item->unk2c = 1;
    item->index = i;
  }
}

void NuStreamProcessJob::ExecuteHere(i32 destroy) {
  NuStreamProcessArgument **p;
  if (!control_job) {
    ResolvePacketInfo();
  }
  u32 n = GetJobArguments(p, this);
  SetStatus(NUSTREAMPROCESSJOB_RUNNING);
  GetBinary()->run(p, n);
  SetStatus(NUSTREAMPROCESSJOB_FINISHED);
  NuStreamProcessManager::NotifyJobFinished();
  if (destroy) {
    Destroy();
  }
}

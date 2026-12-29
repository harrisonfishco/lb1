// nustream/, file unknown: starting and stopping the stream process manager,
// its binaries and jobs.
// Compiled without optimisation (UNOPTIMISED in tools/match.py).
#include "../nucore/nuthread.h"
#include "../numath/nuinline_unk.h"
#include "nustreamprocess_unk.h"
#include <stdio.h>

// GLOBAL: LEGOBATMAN 0x00a374a0
static u32 s_lastBinary = 0;
NuStreamProcessBinary theStreamProcessBinaries[16] = {0};
u8 theStreamProcessManagerRunning = 0;
u32 theStreamProcessBinaryCount = 0;

// FUNCTION: LEGOBATMAN 0x0058f670
u32 NuUtilNameToHash(const char *name) {
  u32 h = 0x811c9dc5;
  const u32 prime = 0x199933;
  while (*name) {
    h ^= *name;
    h *= prime;
    name++;
  }
  return h;
}

// FUNCTION: LEGOBATMAN 0x0058f6c0
void NuStreamProcessManagerInit(u32 thread_count) {
  NuStreamProcessManager::Initialize(thread_count);
}

// FUNCTION: LEGOBATMAN 0x0058f6e0
i32 NuStreamProcessManagerExit() { return NuStreamProcessManager::Shutdown(); }

// FUNCTION: LEGOBATMAN 0x0058f6f0
NuStreamProcessBinary *NuStreamProcessManager::GetBinaryById(u32 id) {
  for (u32 i = 0; i < theStreamProcessBinaryCount; i++) {
    u32 idx = (s_lastBinary + i) % theStreamProcessBinaryCount;
    if (id == theStreamProcessBinaries[idx].id) {
      s_lastBinary = idx;
      return &theStreamProcessBinaries[idx];
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0058f760
NuStreamProcessBinary *NuStreamProcessManager::GetBinary(u32 index) {
  do {
  } while (0);
  return &theStreamProcessBinaries[index];
}

// FUNCTION: LEGOBATMAN 0x0058f780
void NuStreamProcessManager::RegisterAvailableJob(NuStreamProcessJob *job) {
  if (theStreamProcessManager.first_available == 0) {
    theStreamProcessManager.last_available = job;
    theStreamProcessManager.first_available =
        theStreamProcessManager.last_available;
  } else {
    theStreamProcessManager.last_available->next_available = job;
    theStreamProcessManager.last_available = job;
  }
  job->SetStatus(NUSTREAMPROCESSJOB_AVAILABLE);
  job->next_available = 0;
}

// SYNTHETIC: LEGOBATMAN 0x0058f7e0 NuStreamProcessJob::SetStatus
// SYNTHETIC: LEGOBATMAN 0x0058f800 NuStreamProcessJob::GetStatusPointer

// FUNCTION: LEGOBATMAN 0x0058f820
void NuStreamProcessManager::InitializeJobsPool() {
  first_available = 0;
  last_available = 0;
  for (u32 i = 0; i < 0x100; i++) {
    jobs[i].Initialize();
    RegisterAvailableJob(&jobs[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x0058f8a0
void NuStreamProcessManager::DebugPrintJobStatuses() {
  // /Od assigns stack slots by name: keep these names.
  i32 a, n, active, b, idle;
  a = 0;
  b = 0;
  active = 0;
  idle = 0;
  n = 0;
  for (u32 index = 0; index < 0x100; index++) {
    a += Get().commands[index].NumJobsWithStatus(
        NUSTREAMPROCESSJOB_NOTSUBMITTED, false);
    b += Get().commands[index].NumJobsWithStatus(NUSTREAMPROCESSJOB_WAITING,
                                                 false);
    active += Get().commands[index].NumJobsWithStatus(
        NUSTREAMPROCESSJOB_RUNNING, false);
    idle += Get().commands[index].NumJobsWithStatus(NUSTREAMPROCESSJOB_FINISHED,
                                                    false);
  }
  n = a + b + active + idle + n;
  printf("[%u] Jobs: not submitted [%u] waiting [%u] running [%u] finished "
         "[%u] total [%u] (%u wait-cycles)\n",
         Get().GetSubmittedCount(), a, b, active, idle, n,
         (u32)theStreamProcessManager.wait_cycles);
}

// SYNTHETIC: LEGOBATMAN 0x0058f9a0 NuStreamProcessManager::GetSubmittedCount
// SYNTHETIC: LEGOBATMAN 0x0058f9b0 NuStreamProcessManager::Get

// FUNCTION: LEGOBATMAN 0x0058f9c0
i32 NuStreamProcessManager::NumJobsWithStatus(_NuStreamProcessJobStatus status,
                                              bool invert) {
  i32 sum = 0;
  for (u32 i = 0; i < 0x100; i++) {
    sum += Get().commands[i].NumJobsWithStatus(status, invert);
  }
  return sum;
}

// FUNCTION: LEGOBATMAN 0x0058fa10
NuStreamProcessJob *NuStreamProcessManager::CreateJob() {
  NuStreamProcessJob *job = 0;
  NuThreadCriticalSectionBegin(theStreamProcessManager.critical_section);
  job = theStreamProcessManager.first_available;
  theStreamProcessManager.first_available = job->next_available;
  job->InitializeFirst();
  return job;
}

// FUNCTION: LEGOBATMAN 0x0058fa50
NuStreamProcessJob *NuStreamProcessManager::CreateJob(u32 binary_id) {
  NuStreamProcessJob *job = CreateJob();
  job->SetBinary(binary_id);
  return job;
}

// FUNCTION: LEGOBATMAN 0x0058fa70
void NuStreamProcessCommandInfo::Set(CommandType new_type,
                                     NuStreamProcessJob *new_job) {
  if (job) {
    job->Destroy();
  }
  type = new_type;
  job = new_job;
}

// FUNCTION: LEGOBATMAN 0x0058fab0
i32 NuStreamProcessCommandInfo::NumJobsWithStatus(
    _NuStreamProcessJobStatus status, bool invert) {
  i32 result = 0;
  if (job == 0) {
    return 0;
  }
  bool equal = job->GetStatus() == status;
  if (invert) {
    equal = !equal;
  }
  result = equal;
  return result;
}

// SYNTHETIC: LEGOBATMAN 0x0058fb10 NuStreamProcessJob::GetStatus

// FUNCTION: LEGOBATMAN 0x0058fb30
void NuStreamProcessManager::WaitForJob(unsigned id) {
  NuStreamProcessJob *obj = 0;
  for (u32 i = 0; i < 0x100; i++) {
    NuStreamProcessCommandInfo *entry = &Get().commands[i];
    obj = entry->GetJob();
    if (obj && obj->id == id) {
      break;
    }
    obj = 0;
  }
  WaitForJob(obj);
}

// SYNTHETIC: LEGOBATMAN 0x0058fba0 NuStreamProcessCommandInfo::GetJob

// FUNCTION: LEGOBATMAN 0x0058fbc0
void NuStreamProcessManager::WaitForJob(NuStreamProcessJob *job) {
  while (job && job->IsUnfinished()) {
    WaitForJobFinishedEvent(1);
    theStreamProcessManager.wait_cycles++;
  }
}

// SYNTHETIC: LEGOBATMAN 0x0058fc00 NuStreamProcessJob::IsUnfinished

// FUNCTION: LEGOBATMAN 0x0058fc20
void NuStreamProcessManager::WaitForJobs() {
  NuStreamProcessJob *obj;
  NuStreamProcessCommandInfo *entry;
  u32 i;
  for (i = 0; i < 0x100; i++) {
    entry = &Get().commands[i];
    obj = entry->GetJob();
    WaitForJob(obj);
  }
}

// FUNCTION: LEGOBATMAN 0x0058fc70
void NuStreamProcessManager::WaitForJobs(u32 binary_id) {
  NuStreamProcessJob *obj;
  NuStreamProcessCommandInfo *entry;
  u32 i;
  for (i = 0; i < 0x100; i++) {
    entry = &Get().commands[i];
    obj = entry->GetJob();
    if (obj && obj->GetBinary()->id == binary_id && obj->IsUnfinished()) {
      WaitForJob(obj);
    }
  }
}

// SYNTHETIC: LEGOBATMAN 0x0058fce0 NuStreamProcessJob::GetBinary
// SYNTHETIC: LEGOBATMAN 0x0058fd00 NuVec4Set

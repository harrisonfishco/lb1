// nustream/, file unknown: starting and stopping the stream process manager,
// its binaries and jobs.
// Compiled without optimisation (UNOPTIMISED in tools/match.py).
#include "../nucore/nuthread.h"
#include "../numath/nuinline_unk.h"
#include "nustreamprocess_unk.h"
#include <stdio.h>

static u32 s_lastBinary = 0;
NuStreamProcessBinary theStreamProcessBinaries[16] = {0};
u8 theStreamProcessManagerRunning = 0;
u32 theStreamProcessBinaryCount = 0;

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

void NuStreamProcessManagerInit(u32 thread_count) {
  NuStreamProcessManager::Initialize(thread_count);
}

i32 NuStreamProcessManagerExit() { return NuStreamProcessManager::Shutdown(); }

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

NuStreamProcessBinary *NuStreamProcessManager::GetBinary(u32 index) {
  do {
  } while (0);
  return &theStreamProcessBinaries[index];
}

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

void NuStreamProcessManager::InitializeJobsPool() {
  first_available = 0;
  last_available = 0;
  for (u32 i = 0; i < 0x100; i++) {
    jobs[i].Initialize();
    RegisterAvailableJob(&jobs[i]);
  }
}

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

i32 NuStreamProcessManager::NumJobsWithStatus(_NuStreamProcessJobStatus status,
                                              bool invert) {
  i32 sum = 0;
  for (u32 i = 0; i < 0x100; i++) {
    sum += Get().commands[i].NumJobsWithStatus(status, invert);
  }
  return sum;
}

NuStreamProcessJob *NuStreamProcessManager::CreateJob() {
  NuStreamProcessJob *job = 0;
  NuThreadCriticalSectionBegin(theStreamProcessManager.critical_section);
  job = theStreamProcessManager.first_available;
  theStreamProcessManager.first_available = job->next_available;
  job->InitializeFirst();
  return job;
}

NuStreamProcessJob *NuStreamProcessManager::CreateJob(u32 binary_id) {
  NuStreamProcessJob *job = CreateJob();
  job->SetBinary(binary_id);
  return job;
}

void NuStreamProcessCommandInfo::Set(CommandType new_type,
                                     NuStreamProcessJob *new_job) {
  if (job) {
    job->Destroy();
  }
  type = new_type;
  job = new_job;
}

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

void NuStreamProcessManager::WaitForJob(NuStreamProcessJob *job) {
  while (job && job->IsUnfinished()) {
    WaitForJobFinishedEvent(1);
    theStreamProcessManager.wait_cycles++;
  }
}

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

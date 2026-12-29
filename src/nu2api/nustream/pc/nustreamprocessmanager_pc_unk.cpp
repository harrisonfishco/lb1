// nustream/pc/, file unknown: the threads that run the jobs, and their list of
// commands.
// Compiled without optimisation (UNOPTIMISED in tools/match.py).
#include "../../nucore/nuthread.h"
#include "../../numath/nuinline_unk.h"
#include "../nustreamprocess_unk.h"
#include <stdio.h>
#include <string.h>

#pragma intrinsic(strlen)

extern "C" __declspec(dllimport) u32 __stdcall
CreateSemaphoreA(void *attributes, i32 initial, i32 maximum, void *name);
extern "C" __declspec(dllimport) i32 __stdcall
ReleaseSemaphore(u32 handle, i32 count, i32 *previous);
extern "C" __declspec(dllimport) u32 __stdcall WaitForSingleObject(u32 handle,
                                                                   u32 ms);
i32 NuThreadCreate(unsigned long(__stdcall *)(void *), void *param,
                   i32 priority);
void NuThreadSignalRecieveTimeout(i32 thread, i32 timeout);

NuStreamProcessManager theStreamProcessManager;

static u32 IsManagerRunning();

// FUNCTION: LEGOBATMAN 0x0058fd30
void NuStreamProcessClientFn(void *arg) {
  i32 thread = *(i32 *)arg;
  NuStreamProcessJob *job = 0;
  while (IsManagerRunning()) {
    job = 0;
    while (IsManagerRunning() &&
           !NuStreamProcessManager::GetNextPendingJob(job)) {
      NuThreadSignalRecieveTimeout(thread, 1);
    }
    if (job == 0) {
      continue;
    }
    job->ExecuteHere(0);
  }
}

// FUNCTION: LEGOBATMAN 0x0058fda0
static u32 IsManagerRunning() { return theStreamProcessManagerRunning; }

// FUNCTION: LEGOBATMAN 0x0058fdb0
i32 NuStreamProcessRegisterBinary(const char *name, NuStreamProcessFn run) {
  do {
  } while (0);
  theStreamProcessBinaries[theStreamProcessBinaryCount].id =
      NuUtilNameToHash(name);
  theStreamProcessBinaries[theStreamProcessBinaryCount].run = run;
  theStreamProcessBinaryCount++;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0058fe00
i32 NuStreamProcessManager::Initialize(u32 count) {
  do {
  } while (0);
  do {
  } while (0);
  if (theStreamProcessManagerRunning) {
    return 0;
  }
  theStreamProcessManager.InitializeCommandList();
  theStreamProcessManager.InitializeJobsPool();
  theStreamProcessManagerRunning = 1;
  theStreamProcessManager.thread_count = count;
  for (u32 i = 0; i < count; i++) {
    theStreamProcessManager.threads[i] = NuThreadCreate(
        (unsigned long(__stdcall *)(void *))((void *)NuStreamProcessClientFn),
        &theStreamProcessManager.threads[i], 1);
  }
  theStreamProcessManager.finished_event = CreateSemaphoreA(0, 0, 8, 0);
  printf("Initialized NuStreamProcessManager [%ukB]", 0x172);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0058feb0
i32 NuStreamProcessManager::InitializeCommandList() {
  critical_section = NuThreadCreateCriticalSection();
  write_index = 0;
  read_index = 0;
  for (u32 i = 0; i < 0xff; i++) {
    commands[i].Set(NuStreamProcessCommandInfo::COMMAND_END, 0);
  }
  commands[0xff].Set(NuStreamProcessCommandInfo::COMMAND_WRAP, 0);
  submitted_count = 0;
  unk5c80c = 0;
  wait_cycles = 0;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0058ff60
i32 NuStreamProcessManager::Shutdown() {
  theStreamProcessManagerRunning = 0;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0058ff70
void NuStreamProcessManager::CommandListSync() {
  for (u32 i = write_index; i != read_index; i = (i + 1) % 0x100) {
    NuStreamProcessCommandInfo *e = &Get().commands[i];
    NuStreamProcessJob *o = e->GetJob();
    WaitForJob(o);
  }
}

// FUNCTION: LEGOBATMAN 0x0058ffe0
i32 NuStreamProcessManager::ProcessNextPendingCommand() {
  NuStreamProcessCommandInfo *e = &commands[read_index];
  switch (e->GetType()) {
  case NuStreamProcessCommandInfo::COMMAND_END:
    return 0;
  case NuStreamProcessCommandInfo::COMMAND_WRAP:
    read_index = 0;
    return 1;
  case NuStreamProcessCommandInfo::COMMAND_SYNC:
    CommandListSync();
    read_index = read_index + 1;
    return 1;
  case NuStreamProcessCommandInfo::COMMAND_SKIP:
    read_index = read_index + 1;
    return 1;
  }
  return 0;
}

// SYNTHETIC: LEGOBATMAN 0x00590090 NuStreamProcessCommandInfo::GetType

// FUNCTION: LEGOBATMAN 0x005900a0
i32 NuStreamProcessManager::GetNextPendingJob(NuStreamProcessJob *&job) {
  i32 claimed = 0;
  job = 0;
  NuStreamProcessCommandInfo *cur;
  NuThreadCriticalSectionBegin(Get().critical_section);
  while (Get().ProcessNextPendingCommand()) {
  }
  cur = &Get().commands[Get().read_index];
  if (cur->GetType() == NuStreamProcessCommandInfo::COMMAND_JOB) {
    job = cur->GetJob();
    theStreamProcessManager.read_index = theStreamProcessManager.read_index + 1;
    claimed = 1;
  }
  NuThreadCriticalSectionEnd(Get().critical_section);
  return claimed;
}

// FUNCTION: LEGOBATMAN 0x00590140
i32 NuStreamProcessManager::SubmitCommand(
    NuStreamProcessCommandInfo::CommandType type, NuStreamProcessJob *job) {
  u32 idx;
  idx = write_index;
  write_index = write_index + 1;
  if (write_index == 0xff) {
    write_index = 0;
  }
  if (commands[write_index].NumJobsWithStatus(NUSTREAMPROCESSJOB_FINISHED,
                                              true)) {
    NuThreadCriticalSectionEnd(critical_section);
    WaitForJob(commands[write_index].GetJob());
    NuThreadCriticalSectionBegin(critical_section);
  }
  commands[idx].Set(type, job);
  commands[write_index].Set(NuStreamProcessCommandInfo::COMMAND_END, 0);
  for (u32 i = 0; i < thread_count; i++) {
    NuThreadSignalSend(threads[i]);
  }
  NuThreadCriticalSectionEnd(critical_section);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00590260
u32 NuStreamProcessManager::Submit(NuStreamProcessJob *job) {
  job->id = Get().submitted_count;
  job->SetStatus(NUSTREAMPROCESSJOB_WAITING);
  Get().submitted_count++;
  Get().SubmitCommand(NuStreamProcessCommandInfo::COMMAND_JOB, job);
  return job->id;
}

// FUNCTION: LEGOBATMAN 0x005902c0
i32 NuStreamProcessManager::SubmitSyncCommand() {
  return Get().SubmitCommand(NuStreamProcessCommandInfo::COMMAND_SYNC, 0);
}

// FUNCTION: LEGOBATMAN 0x005902e0
void NuStreamProcessManager::NotifyJobFinished() {
  ReleaseSemaphore(theStreamProcessManager.finished_event, 1, 0);
}

// FUNCTION: LEGOBATMAN 0x00590300
void NuStreamProcessManager::WaitForJobFinishedEvent(u32 milliseconds) {
  WaitForSingleObject(theStreamProcessManager.finished_event, milliseconds);
}

static void NuDebugMsg(char *);

struct DebugLine {
  char text[0x200];
};

// FUNCTION: LEGOBATMAN 0x00590320
void NuStreamProcessManager::DebugPrintCommandList() {
  // /Od assigns stack slots by name: keep these names.
  u32 headId;
  i32 sentCount;
  i32 size_;
  char page_[0x200];
  char logLen[0x2800];

  logLen[0] = 0;
  headId = Get().read_index;
  for (u32 y = 0; y < 0x100; y++) {
    NuStreamProcessCommandInfo *commandLen = &Get().commands[y];
    i32 refs_;
    i32 secondEnd;
    if (y == headId) {
      if (commandLen->GetJob() != 0) {
        refs_ = commandLen->GetJob()->GetStatus();
      } else {
        refs_ = 0;
      }
      sprintf(logLen, "%s%u*%u|", logLen, commandLen->GetType(), refs_);
    } else {
      if (commandLen->GetJob() != 0) {
        secondEnd = commandLen->GetJob()->GetStatus();
      } else {
        secondEnd = 0;
      }
      sprintf(logLen, "%s%u:%u|", logLen, commandLen->GetType(), secondEnd);
    }
  }
  sprintf(logLen, "%s[%u - pc: %u na: %u]\n", logLen,
          Get().NumJobsWithStatus(NUSTREAMPROCESSJOB_RUNNING, false), headId,
          Get().write_index);
  size_ = strlen(logLen);
  sentCount = 0;
  while (size_ > 0) {
    *(DebugLine *)page_ = *(DebugLine *)(logLen + sentCount);
    page_[0x1ff] = 0;
    NuDebugMsg(page_);
    sentCount += 0x200;
  }
}

// FUNCTION: LEGOBATMAN 0x00590550
static void NuDebugMsg(char *) {}

// SYNTHETIC: LEGOBATMAN 0x00590560 NuVec4Set
// SYNTHETIC: LEGOBATMAN 0x00590590 NuStreamProcessManager::NuStreamProcessManager
// SYNTHETIC: LEGOBATMAN 0x005905e0 NuStreamProcessCommandInfo::NuStreamProcessCommandInfo

#pragma once
// NuStreamProcess*: jobs that run on worker threads (SPU programs on the PS3).
// Class and function names are the Mac build's, member names are ours. The four
// files that define them were compiled without optimisation, one after another.

#include "../nucore/common.h"

struct NuStreamProcessArgument;
typedef void (*NuStreamProcessFn)(NuStreamProcessArgument **args, u32 count);

// A program that jobs can run, found by the hash of its name.
struct NuStreamProcessBinary {
  u32 id;
  NuStreamProcessFn run;
};

enum _NuStreamProcessJobStatus {
  NUSTREAMPROCESSJOB_NOTSUBMITTED,
  NUSTREAMPROCESSJOB_WAITING,
  NUSTREAMPROCESSJOB_RUNNING,
  NUSTREAMPROCESSJOB_FINISHED,
  NUSTREAMPROCESSJOB_AVAILABLE
};

// Block in the packet of a job, in front of the argument's data.
struct NuStreamProcessArgument {
  union Pointer {
    i32 address;
    void *ptr;
  };
  Pointer data; // 0x0
  u32 size;     // 0x4
  i32 offset;   // 0x8, of the data in the block, then its address
  u32 unk0c;
  u32 next; // 0x10, offset of the next block
  u32 unk14;
  union {
    i64 source; // 0x18
    Pointer source_pointer;
  };
  u32 unk20;
  u32 unk24;
  u32 unk28;
  u32 unk2c;
  u32 unk30;
  u32 unk34;
  u32 unk38;
  u32 index; // 0x3c
};

struct NuStreamProcessPacketEntry {
  i32 header_size;
  char *data;
  i32 data_size;
};

class NuStreamProcessJob {
public:
  u32 id;                                // 0x0, set on submission
  u8 sync;                               // 0x4
  u8 argument_count;                     // 0x5
  NuStreamProcessArgument *arguments[9]; // 0x8
  NuStreamProcessPacketEntry entries[9]; // 0x2c
  char *packet_end;                      // 0x98
  u8 control_job;                        // 0x9c
  i32 unka0;
  i32 unka4;
  i32 unka8;
  i32 unkac;
  i32 unkb0;
  _NuStreamProcessJobStatus status; // 0xb4
  u8 unkb8[0x134 - 0xb8];
  u8 packet[0x5b4 - 0x134];           // 0x134
  NuStreamProcessJob *next_available; // 0x5b4
  NuStreamProcessBinary *binary;      // 0x5b8
  u8 same_binary;                     // 0x5bc

  NuStreamProcessJob();
  static NuStreamProcessJob *Create(u32 binary_id);
  void Destroy();
  void Run();
  void AddArgument(const void *pointer, u32 size, u32 unk30, const void *data,
                   u32 data_size, bool unk34, bool unk38);

  void Initialize();
  void InitializeFirst();
  void SetToControlJob();
  void SetBinary(u32 binary_id);
  void ResolvePacketInfo();
  void ExecuteHere(i32 destroy);

  // Our names from here on: the Mac build has these inlined.
  void SetStatus(_NuStreamProcessJobStatus value) {
    *GetStatusPointer() = value;
  }
  _NuStreamProcessJobStatus *GetStatusPointer() { return &status; }
  _NuStreamProcessJobStatus GetStatus() { return *GetStatusPointer(); }
  i32 IsUnfinished() { return GetStatus() != NUSTREAMPROCESSJOB_FINISHED; }
  NuStreamProcessBinary *GetBinary() { return binary; }
  NuStreamProcessArgument **GetArguments() { return arguments; }
  u32 GetArgumentCount() { return argument_count; }
};

// What the worker threads take from the manager's list.
struct NuStreamProcessCommandInfo {
  enum CommandType {
    COMMAND_JOB,
    COMMAND_END,
    COMMAND_WRAP,
    COMMAND_SYNC,
    COMMAND_SKIP
  };
  CommandType type;
  NuStreamProcessJob *job;

  NuStreamProcessCommandInfo() {
    type = COMMAND_END;
    job = 0;
  }
  void Set(CommandType new_type, NuStreamProcessJob *new_job);
  i32 NumJobsWithStatus(_NuStreamProcessJobStatus status, bool invert);
  NuStreamProcessJob *GetJob() { return job; }
  CommandType GetType() { return type; }
};

class NuStreamProcessManager {
public:
  i32 critical_section;                     // 0x0
  NuStreamProcessCommandInfo commands[256]; // 0x4
  u32 write_index;                          // 0x804
  NuStreamProcessJob jobs[256];             // 0x808
  u32 submitted_count;                      // 0x5c808
  u32 unk5c80c;
  NuStreamProcessJob *first_available; // 0x5c810
  NuStreamProcessJob *last_available;  // 0x5c814
  u64 wait_cycles;                     // 0x5c818
  u32 read_index;                      // 0x5c820
  u32 threads[3];                      // 0x5c824
  u32 thread_count;                    // 0x5c830
  u32 finished_event;                  // 0x5c834

  NuStreamProcessManager() {}

  static NuStreamProcessBinary *GetBinaryById(u32 id);
  static NuStreamProcessBinary *GetBinary(u32 index);
  static void RegisterAvailableJob(NuStreamProcessJob *job);
  void InitializeJobsPool();
  static void DebugPrintJobStatuses();
  static i32 NumJobsWithStatus(_NuStreamProcessJobStatus status, bool invert);
  static NuStreamProcessJob *CreateJob();
  static NuStreamProcessJob *CreateJob(u32 binary_id);
  static void WaitForJob(u32 id);
  static void WaitForJob(NuStreamProcessJob *job);
  static void WaitForJobs();
  static void WaitForJobs(u32 binary_id);

  static i32 Initialize(u32 thread_count);
  i32 InitializeCommandList();
  static i32 Shutdown();
  void CommandListSync();
  i32 ProcessNextPendingCommand();
  static i32 GetNextPendingJob(NuStreamProcessJob *&job);
  i32 SubmitCommand(NuStreamProcessCommandInfo::CommandType type,
                    NuStreamProcessJob *job);
  static u32 Submit(NuStreamProcessJob *job);
  static i32 SubmitSyncCommand();
  static void NotifyJobFinished();
  static void WaitForJobFinishedEvent(u32 milliseconds);
  static void DebugPrintCommandList();

  // Our names: the Mac build has these inlined.
  static u32 GetSubmittedCount();
  static NuStreamProcessManager &Get();
};

// GLOBAL: LEGOBATMAN 0x00a375d8
extern NuStreamProcessManager theStreamProcessManager;

inline u32 NuStreamProcessManager::GetSubmittedCount() {
  return theStreamProcessManager.submitted_count;
}
inline NuStreamProcessManager &NuStreamProcessManager::Get() {
  return theStreamProcessManager;
}

// GLOBAL: LEGOBATMAN 0x00a37550
extern NuStreamProcessBinary theStreamProcessBinaries[16];
// GLOBAL: LEGOBATMAN 0x00a375d0
extern u8 theStreamProcessManagerRunning;
// GLOBAL: LEGOBATMAN 0x00a375d4
extern u32 theStreamProcessBinaryCount;

u32 NuUtilNameToHash(const char *name);
void NuStreamProcessManagerInit(u32 thread_count);
i32 NuStreamProcessManagerExit();
// Our name.
i32 NuStreamProcessRegisterBinary(const char *name, NuStreamProcessFn run);

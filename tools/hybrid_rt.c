/* The runtime of `make hybrid`: tools/hybrid.py links this into its copy of the
   exe. It logs the first call of every stub and undecompiled function (or, with
   --crash, stops at an undecompiled one), names the function a crash or hang
   happened in, and records or replays the pad. No CRT: it may only use what the
   game itself imports, or ask kernel32 for it. */
#define _WIN32_WINNT 0x0501
#include <windows.h>

struct Watch {
  BYTE *entry;
  const char *text;
  DWORD crash;
  BYTE head[8]; /* the 5 bytes the entry has once it was called */
};

struct Range {
  DWORD lo, hi;
  const char *text; /* "0x<original address> name" */
}; /* sorted by lo */

/* hybrid.py defines these */
extern const char lb1_log_path[];
extern const char lb1_rec_path[];
extern const char lb1_replay_path[]; /* "": nothing to replay */
extern const DWORD lb1_time_limit;   /* seconds; 0: someone is playing */

/* The engine's own pad recorder, nuapi.pad_record
   (src/nu2api/nucore/nuapi_unk.h). Nothing in the exe calls NuPadRecordInit, so
   we set the fields. Each frame NuFrameEnd reads or writes the frame time, then
   NuPadUpdatePads every device: u32 valid, if valid 8 analog bytes and u32
   buttons. */
struct PadRec {
  int mode; /* 0 off, 1 record, 2 play */
  BYTE *buf_start, *buf_end, *record;
};
/* The original's own: hybrid.py says where this build of it has them. */
extern volatile struct PadRec lb1_pad_record; /* nuapi.pad_record */
extern DWORD lb1_frame_time;                  /* nuapi.frametime, f32 */
extern DWORD lb1_forced_time;                 /* nuapi.forced_frame_time */
extern BYTE *lb1_world;                       /* ->current_level at 0x12c */
extern int __cdecl lb1_menu_id(void);         /* GetMenuID */
#define PADREC (&lb1_pad_record)
#define FRAME_TIME lb1_frame_time
#define FORCED_TIME lb1_forced_time
#define WORLD lb1_world
#define SIXTIETH 0x3c888889 /* 1.0f / 60 */
#define DEVICES 14
#define KEYBOARD 11 /* the one device there is without a gamepad */
/* The movie loop reads the pads once per screen swap and ends no frame, and the
   recorder never checks buf_end: room for 99 s of it at thousands a second. */
#define PAD_SIZE (32 << 20)

struct Chunk {
  DWORD loop, size; /* then the size bytes the recorder used in one frame */
};

static struct Range *ranges;
static DWORD nranges;
static HANDLE logfile, recfile;
static DWORD started; /* GetTickCount */
static BYTE *pad; /* the recorder's buffer, a struct Chunk in front of it */
static DWORD pad_len;
static LONG pending;         /* pad has a frame's data not yet in recfile */
static DWORD loop;           /* who called NuFrameEnd for that frame */
static volatile DWORD frames, stopped;
static int in_level; /* one the pad walks around in, not the title menus */
static DWORD position; /* in the recording: the same frame in every run */
static BYTE *rec;            /* the recording being replayed */
static DWORD rec_size;
static HANDLE game_thread;
static const NT_TIB *game_tib;
static DWORD game_thread_id;

struct Line {
  char s[240];
  DWORD n;
};

static void add(struct Line *l, const char *s) {
  while (*s && l->n < sizeof l->s - 2)
    l->s[l->n++] = *s++;
}

static void add_hex(struct Line *l, DWORD v) {
  char s[9];
  int i;
  for (i = 7; i >= 0; i--, v >>= 4)
    s[i] = "0123456789abcdef"[v & 15];
  s[8] = 0;
  add(l, s);
}

static void add_dec(struct Line *l, DWORD v) {
  char s[11];
  int i = 10;
  s[10] = 0;
  do
    s[--i] = (char)('0' + v % 10);
  while (v /= 10);
  add(l, s + i);
}

/* one WriteFile a line: threads log at once */
static void emit(struct Line *l) {
  DWORD done;
  l->s[l->n++] = '\r';
  l->s[l->n++] = '\n';
  WriteFile(logfile, l->s, l->n, &done, 0);
}

/* Seconds into the session, to match a screen recording against. */
static void add_time(struct Line *l) {
  DWORD ms = GetTickCount() - started;
  add(l, " t=");
  add_dec(l, ms / 1000);
  add(l, ".");
  add_dec(l, ms / 100 % 10);
}

static void say(const char *a, const char *b) {
  struct Line l;
  l.n = 0;
  add(&l, a);
  add(&l, b);
  emit(&l);
}

/* Write the pending frame: after a crash too, so the recording reaches it. */
static void flush(void) {
  DWORD n, done;
  if (!InterlockedExchange(&pending, 0))
    return;
  n = (DWORD)(PADREC->record - pad);
  if (n > PAD_SIZE)
    return;
  ((struct Chunk *)pad)[-1].loop = loop;
  ((struct Chunk *)pad)[-1].size = n;
  WriteFile(recfile, pad - sizeof(struct Chunk), sizeof(struct Chunk) + n,
            &done, 0);
}

static void quit(UINT code) {
  flush();
  TerminateProcess(GetCurrentProcess(), code);
}

static void stop(const char *title, const char *text) {
  stopped = 1;
  flush();
  if (!lb1_time_limit)
    MessageBoxA(0, text, title, MB_ICONERROR | MB_SYSTEMMODAL);
  quit(1);
}

/* Called by the trampoline in front of a function: write its entry, so it is
   logged once and then runs at full speed. */
void __cdecl lb1_first_call(struct Watch *w) {
  DWORD error = GetLastError(); /* the caller may be about to read it */
  if (w->crash)
    stop("LB1: not decompiled yet", w->text);
  *(DWORD *)w->entry = *(DWORD *)w->head;
  w->entry[4] = w->head[4];
  say(w->text, "");
  SetLastError(error);
}

static const char *range_text(DWORD a) {
  DWORD lo = 0, hi = nranges;
  while (lo < hi) {
    DWORD mid = (lo + hi) / 2;
    if (a < ranges[mid].lo)
      hi = mid;
    else if (a >= ranges[mid].hi)
      lo = mid + 1;
    else
      return ranges[mid].text;
  }
  return 0;
}

/* The original address of the function a is in, the same in every build. */
static DWORD original(DWORD a) {
  const char *s = range_text(a);
  DWORD v = 0;
  int i;
  for (i = 2; s && i < 10; i++)
    v = v * 16 + (s[i] <= '9' ? s[i] - '0' : s[i] - 'a' + 10);
  return v;
}

/* The functions the stack at sp has addresses in, nearest first: who was
   calling. Stale words show up too. */
static void callers(DWORD sp, const NT_TIB *tib) {
  const char *last = 0;
  int found = 0;
  if (sp < (DWORD)tib->StackLimit)
    return;
  /* the whole stack: one frame can be many KB of locals */
  for (; sp < (DWORD)tib->StackBase && found < 8; sp += 4) {
    const char *text = range_text(*(const DWORD *)sp);
    if (text && text != last) {
      say("  from ", text);
      last = text;
      found++;
    }
  }
}

static LONG CALLBACK on_fault(EXCEPTION_POINTERS *x) {
  DWORD code = x->ExceptionRecord->ExceptionCode, eip = x->ContextRecord->Eip;
  const IMAGE_DOS_HEADER *dos = (const IMAGE_DOS_HEADER *)0x400000;
  const char *text;
  struct Line l;

  if (code != EXCEPTION_ACCESS_VIOLATION &&
      code != EXCEPTION_INT_DIVIDE_BY_ZERO && code != EXCEPTION_BREAKPOINT)
    return EXCEPTION_CONTINUE_SEARCH;

  text = range_text(eip);
  if (!text) {
    const IMAGE_NT_HEADERS *nt =
        (const IMAGE_NT_HEADERS *)(0x400000 + dos->e_lfanew);
    const NT_TIB *tib = (const NT_TIB *)NtCurrentTeb();
    DWORD low = (DWORD)tib->StackLimit, top = (DWORD)tib->StackBase;
    /* a wild jump: into the image, onto the stack or through null. A fault
       inside a DLL may be one it handles itself */
    if (eip < 0x10000 || (eip >= low && eip < top) ||
        (eip >= 0x400000 && eip < 0x400000 + nt->OptionalHeader.SizeOfImage)) {
      DWORD sp = x->ContextRecord->Esp;
      int i;
      for (i = 0; i < 64 && sp >= low && sp < top && !text; i++, sp += 4)
        text = range_text(*(const DWORD *)sp);
      if (!text)
        text = "?"; /* a broken stack names nothing: log eip all the same */
    }
  }
  if (!text)
    return EXCEPTION_CONTINUE_SEARCH;

  l.n = 0;
  add(&l, "crash ");
  add(&l, text);
  add(&l, " eip=");
  add_hex(&l, eip);
  add_time(&l);
  emit(&l);
  callers(x->ContextRecord->Esp, (const NT_TIB *)NtCurrentTeb());
  if (*text != '?' || lb1_time_limit)
    stop("LB1: crashed in", text);
  flush();
  return EXCEPTION_CONTINUE_SEARCH;
}

static void put(DWORD v) {
  *(DWORD *)(pad + pad_len) = v;
  pad_len += 4;
}

/* One read of every device, only the keyboard plugged in. */
static void put_pads(BYTE x, BYTE y, DWORD buttons) {
  int i;
  for (i = 0; i < DEVICES; i++) {
    put(i == KEYBOARD);
    if (i == KEYBOARD) {
      put(0x80800000 | y << 8 | x); /* left x, y, right x, y */
      put(0);                       /* l1 l2 r1 r2 */
      put(buttons);
    }
  }
}

/* The same state for every read of one frame. */
static void hold(BYTE x, BYTE y, DWORD buttons) {
  int i;
  for (i = 0; i < 64; i++)
    put_pads(x, y, buttons);
}

/* Nobody and no recording: tap through menus (cross, now and then start) and
   in a level walk a square. The stick stays put in the titles, where it would
   wander into submenus. */
static void autopilot(DWORD n) {
  static const BYTE stick[4][2] = {
      {0x80, 0}, {0xff, 0x80}, {0x80, 0xff}, {0, 0x80}};
  DWORD buttons = 0, way = n / 120 % 4;
  if (n % 40 < 4)
    buttons = n / 40 % 8 == 7 ? 0x800 : 0x40;
  if (in_level)
    hold(stick[way][0], stick[way][1], buttons);
  else
    hold(0x80, 0x80, buttons);
}

static struct Chunk *chunk_at(DWORD at) {
  struct Chunk *c = (struct Chunk *)(rec + at);
  if (at + sizeof *c > rec_size || c->size > rec_size - at - sizeof *c)
    return 0; /* the end, or a frame cut short */
  return c;
}

static struct Chunk *after(struct Chunk *c) {
  return chunk_at((DWORD)((BYTE *)(c + 1) - rec) + c->size);
}

/* The recording's frame for the loop that just ran NuFrameEnd, *skipped frames
   further on than the last one. Loading takes a varying number of frames: a
   loop that runs longer than recorded waits (*wait) and one that ends sooner
   skips the rest of its recording. 0 when it is over, or lost. */
static struct Chunk *next_chunk(int *wait, DWORD *skipped) {
  static DWORD at, waited;
  static int entered; /* some of the current loop's frames are played */
  struct Chunk *c = chunk_at(at), *n;
  *wait = 0;
  if (!c)
    return 0;
  if (c->loop != loop) {
    DWORD run = 1;
    for (n = after(c); n && n->loop == c->loop; n = after(n))
      run++;
    /* a loop of a few frames may not run at all this time */
    if (!n || n->loop != loop || (!entered && waited < 600)) {
      if (++waited > 3600) {
        say("replay lost: the game is in another loop", "");
        return 0;
      }
      *wait = 1;
      return c;
    }
    c = n;
    *skipped = run;
  }
  waited = 0;
  n = after(c);
  entered = n && n->loop == c->loop;
  at = (DWORD)((BYTE *)(c + 1) - rec) + c->size;
  return c;
}

/* The buttons held in the first read of the frame's pad data. */
static DWORD held_buttons(void) {
  DWORD buttons = 0, at = 4;
  int i;
  for (i = 0; i < DEVICES && at + 4 <= pad_len; i++) {
    DWORD valid = *(const DWORD *)(pad + at);
    at += 4;
    if (valid) {
      buttons |= *(const DWORD *)(pad + at + 8);
      at += 12;
    }
  }
  return buttons;
}

/* The "press a key" menu scans the devices itself, not the pad data, so a
   replayed or autopilot cross or start has to be a real Enter there. */
static void press_enter(DWORD buttons) {
  typedef UINT(WINAPI * Send)(UINT, INPUT *, int);
  static int held;
  /* "press a key" is menu 0 */
  int down = (buttons & 0x840) && lb1_menu_id() == 0;
  INPUT in;
  Send send;
  if (down == held)
    return;
  send = (Send)GetProcAddress(GetModuleHandleA("user32.dll"), "SendInput");
  held = down;
  in.type = INPUT_KEYBOARD;
  in.ki.wVk = 0;
  in.ki.wScan = 0x1c; /* Enter */
  in.ki.dwFlags = KEYEVENTF_SCANCODE | (down ? 0 : KEYEVENTF_KEYUP);
  in.ki.time = 0;
  in.ki.dwExtraInfo = 0;
  send(1, &in, sizeof in);
}

static void log_level(void) {
  static const BYTE *last;
  BYTE *world = WORLD;
  const BYTE *level = world ? *(const BYTE **)(world + 0x12c) : 0;
  if (level && level != last) {
    struct Line l;
    int i;
    l.n = 0;
    add(&l, "level ");
    for (i = 0x40; i < 0x60 && level[i]; i++) /* LEVELDATA::name */
      l.s[l.n++] = level[i];
    add(&l, " frame ");
    add_dec(&l, position);
    add_time(&l);
    emit(&l);
    last = level;
    in_level = *(const DWORD *)(level + 0x40) != 0x6c746974; /* "titl" */
  }
}

/* Keep a handle to the thread that runs the frames, for the watchdog. */
static void watch_thread(void) {
  typedef BOOL(WINAPI * Duplicate)(HANDLE, HANDLE, HANDLE, HANDLE *, DWORD,
                                   BOOL, DWORD);
  Duplicate duplicate = (Duplicate)GetProcAddress(
      GetModuleHandleA("kernel32.dll"), "DuplicateHandle");
  if (game_thread)
    CloseHandle(game_thread);
  game_thread_id = GetCurrentThreadId();
  game_tib = (const NT_TIB *)NtCurrentTeb();
  duplicate(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(),
            &game_thread, 0, FALSE, DUPLICATE_SAME_ACCESS);
}

/* Called in front of NuFrameEnd: write out the last frame's pad data and set up
   where this frame's comes from. */
void __cdecl lb1_frame(DWORD caller) {
  static int handed_over;
  DWORD error = GetLastError(), used = 0, mode = 1, skipped = 0;
  struct Chunk *c = 0;
  int wait = 0;

  flush();
  if (PADREC->buf_start == pad)
    used = (DWORD)(PADREC->record - pad);
  if (used < pad_len)
    used = pad_len; /* what an earlier frame left in the buffer */
  if (used > PAD_SIZE)
    used = PAD_SIZE;
  loop = original(caller);
  frames++;
  if (GetCurrentThreadId() != game_thread_id)
    watch_thread();
  log_level();

  pad_len = 0;
  put(FRAME_TIME); /* what this frame ran with */
  if (rec && !handed_over) {
    c = next_chunk(&wait, &skipped);
    if (c)
      mode = 2;
    else {
      struct Line l;
      l.n = 0;
      add(&l, "replay done at frame ");
      add_dec(&l, frames);
      emit(&l);
      handed_over = 1;
      FORCED_TIME = 0;
    }
  }
  if (c && !wait) {
    const BYTE *data = (const BYTE *)(c + 1);
    struct Chunk *n = after(c);
    DWORD i;
    for (i = 4; i < c->size && i < PAD_SIZE / 2; i++)
      pad[pad_len++] = data[i];
    hold(0x80, 0x80, 0); /* in case it reads more often than recorded */
    FORCED_TIME = n && n->size >= 4 ? *(const DWORD *)(n + 1) : SIXTIETH;
  } else if (wait) {
    hold(0x80, 0x80, 0);
    FORCED_TIME = SIXTIETH;
  } else if (lb1_time_limit) {
    mode = 2;
    autopilot(position);
    FORCED_TIME = SIXTIETH;
  }
  press_enter(mode == 2 ? held_buttons() : 0);
  while (used > pad_len)
    pad[--used] = 0; /* invalid pads for reads past the frame */

  position += skipped;
  if (!wait && ++position % 300 < skipped + 1) {
    struct Line l;
    l.n = 0;
    add(&l, "frame ");
    add_dec(&l, position);
    add(&l, " loop 0x");
    add_hex(&l, loop);
    add_time(&l);
    emit(&l);
  }
  PADREC->buf_start = pad;
  PADREC->buf_end = pad + PAD_SIZE;
  PADREC->record = pad;
  PADREC->mode = mode;
  if (mode == 1)
    pad_len = 0; /* the recorder writes it all */
  InterlockedExchange(&pending, 1);
  SetLastError(error);
}

/* No frame and no pad read for a minute is a hang. An unattended run ends here
   at its time limit, "end" if it was still going. */
static DWORD WINAPI watchdog(void *unused) {
  typedef DWORD(WINAPI * Suspend)(HANDLE);
  typedef BOOL(WINAPI * GetContext)(HANDLE, CONTEXT *);
  HMODULE kernel = GetModuleHandleA("kernel32.dll");
  Suspend suspend = (Suspend)GetProcAddress(kernel, "SuspendThread");
  GetContext context =
      (GetContext)GetProcAddress(kernel, "GetThreadContext");
  DWORD moved = started, seen = 0;
  const BYTE *record = 0;
  int hung = 0;

  while (!stopped) {
    DWORD now;
    int over;
    Sleep(500);
    now = GetTickCount();
    if (frames != seen || PADREC->record != record) {
      seen = frames;
      record = PADREC->record;
      moved = now;
      hung = 0;
    }
    over = lb1_time_limit && now - started >= lb1_time_limit * 1000;
    if (!stopped && !hung &&
        (now - moved >= 60000 || (over && (!seen || now - moved >= 20000)))) {
      CONTEXT x;
      struct Line l;
      hung = 1;
      suspend(game_thread);
      x.ContextFlags = CONTEXT_CONTROL;
      l.n = 0;
      add(&l, "hang ");
      if (context(game_thread, &x)) {
        /* as in a crash line: the function it is in, or the nearest caller */
        const char *text = range_text(x.Eip);
        DWORD sp = x.Esp;
        for (; !text && sp >= (DWORD)game_tib->StackLimit &&
               sp < (DWORD)game_tib->StackBase;
             sp += 4)
          text = range_text(*(const DWORD *)sp);
        add(&l, text ? text : "?");
        add(&l, " eip=");
        add_hex(&l, x.Eip);
        add(&l, " frame ");
        add_dec(&l, seen);
        emit(&l);
        callers(x.Esp, game_tib);
      } else {
        add(&l, "? frame ");
        add_dec(&l, seen);
        emit(&l);
      }
      ResumeThread(game_thread);
      if (lb1_time_limit)
        quit(1);
    }
    if (!stopped && over) {
      struct Line l;
      l.n = 0;
      add(&l, "end at frame ");
      add_dec(&l, seen);
      emit(&l);
      quit(0);
    }
  }
  return 0;
}

static HANDLE open_file(const char *path, DWORD access, DWORD how) {
  return CreateFileA(path, access, FILE_SHARE_READ, 0, how,
                     FILE_ATTRIBUTE_NORMAL, 0);
}

static void load_replay(void) {
  HANDLE f = open_file(lb1_replay_path, GENERIC_READ, OPEN_EXISTING);
  DWORD size, done;
  if (f == INVALID_HANDLE_VALUE)
    stop("LB1: cannot open the recording", lb1_replay_path);
  size = GetFileSize(f, 0);
  rec = (BYTE *)VirtualAlloc(0, size + 1, MEM_COMMIT, PAGE_READWRITE);
  if (!rec || !ReadFile(f, rec, size, &done, 0) || done != size)
    stop("LB1: cannot read the recording", lb1_replay_path);
  rec_size = size;
  CloseHandle(f);
  say("replay ", lb1_replay_path);
}

typedef PVOID(WINAPI *AddHandler)(ULONG, PVECTORED_EXCEPTION_HANDLER);

/* Run before the exe's own entry point. */
void __cdecl lb1_init(struct Range *table, DWORD count) {
  ranges = table;
  nranges = count;
  started = GetTickCount();
  logfile = open_file(lb1_log_path, GENERIC_WRITE, OPEN_ALWAYS);
  SetFilePointer(logfile, 0, 0, FILE_END);
  recfile = open_file(lb1_rec_path, GENERIC_WRITE, CREATE_ALWAYS);
  pad = (BYTE *)VirtualAlloc(0, sizeof(struct Chunk) + PAD_SIZE, MEM_COMMIT,
                             PAGE_READWRITE) +
        sizeof(struct Chunk);
  /* not among the game's imports */
  ((AddHandler)GetProcAddress(GetModuleHandleA("kernel32.dll"),
                              "AddVectoredExceptionHandler"))(1, on_fault);
  if (*lb1_replay_path)
    load_replay();
  watch_thread();
  CreateThread(0, 0, watchdog, 0, 0, 0);
}

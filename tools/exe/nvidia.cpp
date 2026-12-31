// The NVIDIA functions the game calls that no public library has. In the
// original they are hand-written stubs from NVIDIA's own libraries, so they are
// not in src/; tools/exe.py links this file in their place. It is C++ only
// because src/batman/pc/d3dCore.cpp declares them so: the names and parameters
// here have to be the ones there.
#include <windows.h>

#define NVAPI_NO_IMPLEMENTATION -3

// An nvapi function that the public nvapi.lib does not export, by its id. The
// game has called NvAPI_Initialize by then, which loads nvapi.dll.
static void *Query(unsigned int id) {
  HMODULE dll = GetModuleHandleA("nvapi.dll");
  if (dll == NULL)
    return NULL;
  typedef void *(__cdecl * QueryInterface)(unsigned int id);
  QueryInterface query =
      (QueryInterface)GetProcAddress(dll, "nvapi_QueryInterface");
  return query != NULL ? query(id) : NULL;
}

// The three below read and set how the frames are split between several GPUs
// (SLI). CD3DCore::FUN_0052bea0 is their only caller.

int FUN_0053265c(void *device, unsigned int *state) {
  typedef int(__cdecl * Function)(void *, unsigned int *);
  Function function = (Function)Query(0x694bff4d);
  return function != NULL ? function(device, state) : NVAPI_NO_IMPLEMENTATION;
}

int FUN_00532662(void *device, int value) {
  typedef int(__cdecl * Function)(void *, int);
  Function function = (Function)Query(0xbfdc062c);
  return function != NULL ? function(device, value) : NVAPI_NO_IMPLEMENTATION;
}

int FUN_00532668(void *device, unsigned int *state) {
  typedef int(__cdecl * Function)(void *, unsigned int *);
  Function function = (Function)Query(0xa8f2daa6);
  return function != NULL ? function(device, state) : NVAPI_NO_IMPLEMENTATION;
}

// From the library of NVIDIA PerfKit (nvpmapi.dll), a profiler for developers.
// Players do not have it, and then the original does nothing either.
void FUN_00532896() {}

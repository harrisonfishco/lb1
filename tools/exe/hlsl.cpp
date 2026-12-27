// tools/shaders.py runs this to compile the game's shaders with the compiler
// they were made with, which is a DLL: d3dx9_35.dll, beside this program.
//
//     hlsl JOBS
//
// JOBS has one shader per line, tab-separated: source, entry point, profile,
// D3DXSHADER_ flags, output, and the macros as NAME=VALUE.
#include <stdio.h>
#include <windows.h>

#include <d3dx9.h>

typedef HRESULT(WINAPI *Compile)(LPCSTR, UINT, const D3DXMACRO *, LPD3DXINCLUDE,
                                 LPCSTR, LPCSTR, DWORD, LPD3DXBUFFER *,
                                 LPD3DXBUFFER *, LPD3DXCONSTANTTABLE *);

int main(int argc, char **argv) {
  HMODULE dll = LoadLibraryA("d3dx9_35.dll");
  Compile compile =
      dll ? (Compile)GetProcAddress(dll, "D3DXCompileShader") : NULL;
  FILE *jobs = argc == 2 ? fopen(argv[1], "r") : NULL;
  if (compile == NULL || jobs == NULL) {
    printf("no %s\n", compile == NULL ? "d3dx9_35.dll" : "list of shaders");
    return 1;
  }
  int failed = 0;
  char line[4096];
  while (fgets(line, sizeof(line), jobs)) {
    char *source = strtok(line, "\t\n"), *entry = strtok(NULL, "\t\n"),
         *profile = strtok(NULL, "\t\n");
    DWORD flags = strtoul(strtok(NULL, "\t\n"), NULL, 0);
    char *output = strtok(NULL, "\t\n");
    D3DXMACRO macros[32] = {0};
    for (int i = 0; i < 31 && (macros[i].Name = strtok(NULL, "\t\n")) != NULL;
         i++) {
      char *value = strchr((char *)macros[i].Name, '=');
      *value = 0;
      macros[i].Definition = value + 1;
    }
    static char text[1 << 20];
    FILE *file = fopen(source, "rb");
    UINT size = file != NULL ? fread(text, 1, sizeof(text), file) : 0;
    if (file != NULL)
      fclose(file);
    LPD3DXBUFFER code = NULL, errors = NULL;
    HRESULT result = compile(text, size, macros, NULL, entry, profile, flags,
                             &code, &errors, NULL);
    if (FAILED(result)) {
      printf("%s: %s %s: %08x\n%s", source, profile, entry, (unsigned)result,
             errors != NULL ? (char *)errors->GetBufferPointer() : "");
      failed = 1;
      continue;
    }
    file = fopen(output, "wb");
    fwrite(code->GetBufferPointer(), 1, code->GetBufferSize(), file);
    fclose(file);
    code->Release();
  }
  return failed;
}

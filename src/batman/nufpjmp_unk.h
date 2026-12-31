#pragma once

typedef struct nufpar_s NUFPAR;

// A script keyword and the parser it runs.
typedef struct nufpcomjmp_s {
  char *name;
  void (*fn)(NUFPAR *parser);
} nufpcomjmp_s, NUFPCOMJMP;

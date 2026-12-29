// Linked lists whose links lie in the items (saga nu2api/nucore/nulist.cpp).

#include "nulist.h"
#include "common.h"

#include <stddef.h>

// FUNCTION: LEGOBATMAN 0x006d40d0
extern "C" int NuListCheck(NULISTHDR *list) {
  int count = 0;
  for (NULISTLNK *node = list->head; node != NULL; node = node->next)
    count++;
  return count;
}

// FUNCTION: LEGOBATMAN 0x006d40f0
extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node) {
  node->next = NULL;
  node->prev = list->tail;
  if (list->tail != NULL)
    list->tail->next = node;
  list->tail = node;
  if (list->head == NULL)
    list->head = node;
}

// FUNCTION: LEGOBATMAN 0x006d4120
extern "C" void NuListInsert(NULISTHDR *list, NULISTLNK *node) {
  node->next = list->head;
  node->prev = NULL;
  if (list->head != NULL)
    list->head->prev = node;
  if (list->tail == NULL)
    list->tail = node;
  list->head = node;
}

// FUNCTION: LEGOBATMAN 0x006d4150
extern "C" void NuListInsertBefore(NULISTHDR *list, NULISTLNK *position,
                                   NULISTLNK *node) {
  if (position != NULL) {
    node->next = position;
    node->prev = position->prev;
    if (position->prev != NULL)
      position->prev->next = node;
    else
      list->head = node;
    position->prev = node;
  } else {
    NuListInsert(list, node);
  }
}

// FUNCTION: LEGOBATMAN 0x006d41a0
extern "C" void NuListInsertAfter(NULISTHDR *list, NULISTLNK *position,
                                  NULISTLNK *node) {
  if (position != NULL) {
    node->prev = position;
    node->next = position->next;
    if (position->next != NULL)
      position->next->prev = node;
    else
      list->tail = node;
    position->next = node;
  } else {
    NuListAppend(list, node);
  }
}

// FUNCTION: LEGOBATMAN 0x006d41f0
extern "C" void NuListRemove(NULISTHDR *list, NULISTLNK *node) {
  if (node->next != NULL)
    node->next->prev = node->prev;
  else
    list->tail = node->prev;
  if (node->prev != NULL)
    node->prev->next = node->next;
  else
    list->head = node->next;
}

// FUNCTION: LEGOBATMAN 0x006d4220
NULISTLNK *NuListGetHead(NULISTHDR *list) { return list->head; }

// FUNCTION: LEGOBATMAN 0x006d4230
NULISTLNK *NuListGetTail(NULISTHDR *list) { return list->tail; }

// FUNCTION: LEGOBATMAN 0x006d4240
NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *node) {
  if (node)
    return node->next;
  return list->head;
}

// FUNCTION: LEGOBATMAN 0x006d4250
extern "C" NULISTLNK *NuListGetPrev(NULISTHDR *list, NULISTLNK *node) {
  if (node)
    return node->prev;
  return list->tail;
}

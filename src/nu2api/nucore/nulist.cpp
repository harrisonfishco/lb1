// Linked lists whose links lie in the items (saga nu2api/nucore/nulist.cpp).

#include "nulist.h"
#include "common.h"

#include <stddef.h>

extern "C" int NuListCheck(NULISTHDR *list) {
  int count = 0;
  for (NULISTLNK *node = list->head; node != NULL; node = node->next)
    count++;
  return count;
}

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node) {
  node->next = NULL;
  node->prev = list->tail;
  if (list->tail != NULL)
    list->tail->next = node;
  list->tail = node;
  if (list->head == NULL)
    list->head = node;
}

extern "C" void NuListInsert(NULISTHDR *list, NULISTLNK *node) {
  node->next = list->head;
  node->prev = NULL;
  if (list->head != NULL)
    list->head->prev = node;
  if (list->tail == NULL)
    list->tail = node;
  list->head = node;
}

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

NULISTLNK *NuListGetHead(NULISTHDR *list) { return list->head; }

NULISTLNK *NuListGetTail(NULISTHDR *list) { return list->tail; }

NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *node) {
  if (node)
    return node->next;
  return list->head;
}

extern "C" NULISTLNK *NuListGetPrev(NULISTHDR *list, NULISTLNK *node) {
  if (node)
    return node->prev;
  return list->tail;
}

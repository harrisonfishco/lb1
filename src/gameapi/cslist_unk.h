#pragma once
// gameapi: the intrusive list of the text parser and the editor. The class
// names are the Mac's (CSListHeader<ParseNode>::Clear); the header's is not
// known.

#include "../nu2api/nucore/common.h"
#include <stddef.h>

template <class T> class CSListLink {
public:
  CSListLink() {
    CSListLink *link = this;
    if (link != NULL) {
      link->next = NULL;
      link->previous = NULL;
    }
  }
  T *Next() { return next; }
  T *Previous() { return previous; }

  T *next;
  T *previous;
};

template <class T> class CSListHeader {
public:
  CSListHeader() : first(NULL), last(NULL), count(0) {}
  T *First() const { return first; }
  T *Last() const { return last; }
  // Forgets the entries; name unproven.
  void Reset() {
    last = NULL;
    first = NULL;
    count = 0;
  }
  // A NULL position appends at the tail.
  void InsertAfter(T *entry, T *position) {
    if (position != NULL) {
      entry->previous = position;
      entry->next = position->next;
      if (position->next != NULL) {
        position->next->previous = entry;
      } else {
        last = entry;
      }
      position->next = entry;
      count++;
    } else {
      entry->next = NULL;
      entry->previous = last;
      if (last != NULL) {
        last->next = entry;
      }
      last = entry;
      if (first == NULL) {
        first = entry;
      }
      count++;
    }
  }
  void Remove(T *entry) {
    if (entry->next != NULL) {
      entry->next->previous = entry->previous;
    } else {
      last = entry->previous;
    }
    if (entry->previous != NULL) {
      entry->previous->next = entry->next;
    } else {
      first = entry->next;
    }
    entry->next = NULL;
    entry->previous = NULL;
    count--;
  }
  i32 Count() const { return count; }
  // Deletes every entry.
  void Clear() {
    if (first != NULL) {
      for (CSListLink<T> *link = first; link != NULL;) {
        CSListLink<T> *entry = link;
        link = entry->next;
        delete (T *)entry;
      }
    }
    count = 0;
    first = NULL;
    last = NULL;
  }
  void Add(T *entry, T *position) { InsertAfter(entry, position); }

  T *first;
  T *last;
  i32 count;
};

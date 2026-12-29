// Quad trees: build, load and save.

#include "common.h"
#include "nufile.h"
#include "numem.h"

#include <stddef.h>
#include <string.h>

struct nuqtdim_s {
  f32 x0;
  f32 x1;
  f32 y0;
  f32 y1;
};

struct nuqtentry_s {
  i16 count;
  i16 child;
  union {
    struct {
      u8 *data;
      u32 field_08;
    };
    u16 children[4];
  };
};

struct nuqthdr_s {
  union {
    u32 field_00[5];
    f32 bounds_values[5];
  };
  nuqtentry_s *entries;
  i32 entry_count;
  i32 entry_capacity;
  u8 *data;
  i32 data_used;
  i32 data_capacity;
  i32 element_size;
  i32 field_30;
  i32 field_34;
};

extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size);

// FUNCTION: LEGOBATMAN 0x006d4510
static int ElOverlaps(nuqtdim_s *a, nuqtdim_s *b) {
  if (b->x0 < a->x1 && b->x1 > a->x0 && b->y1 < a->y0 && b->y0 > a->y1)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006d4560
static i32 InsertData(nuqthdr_s *header, i32 index, void *item) {
  u8 *destination = header->entries[index].data;
  if (destination == NULL) {
    // The original tests the remaining capacity in this direction and copies
    // through the cached null pointer, even after assigning the entry data.
    if (header->data_capacity - header->data_used <= header->element_size) {
      header->entries[index].data = header->data + header->data_used;
      memcpy(destination, item, header->element_size);
      header->data_used += header->element_size;
      ++header->entries[index].count;
      return 1;
    }
  } else {
    u8 *source = header->data + header->data_used;
    u8 *target = source + header->element_size;
    if (target <= header->data + header->data_capacity) {
      while (source != destination) {
        --target;
        --source;
        *target = *source;
      }
      memcpy(destination, item, header->element_size);
      header->data_used += header->element_size;
      ++header->entries[index].count;
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006d4620
static void RemoveData(nuqthdr_s *header, char *data, i32 count) {
  char *source;
  char *destination;
  i32 length = header->element_size * count;
  char *end = (char *)header->data + header->data_used;
  destination = data;
  source = destination + length;
  while (source < end) {
    *destination = *source;
    ++destination;
    ++source;
  }
}

// FUNCTION: LEGOBATMAN 0x006d4650
static i32 AddNode(nuqthdr_s *header, i32 child) {
  i32 index = 0;
  if (header->entry_count < header->entry_capacity) {
    index = header->entry_count;
    memset(&header->entries[index], 0, sizeof(nuqtentry_s));
    header->entries[index].child = child;
    header->entries[index].count = -1;
    ++header->entry_count;
  }
  return index;
}

// FUNCTION: LEGOBATMAN 0x006d46a0
static i32 AddElementR(nuqthdr_s *header, i32 index, nuqtdim_s *bounds,
                       nuqtdim_s *item_bounds, void *item, i32 depth) {
  i32 result = 0;
  --depth;
  nuqtdim_s q0 = {bounds->x0, (bounds->x0 + bounds->x1) / 2.0f, bounds->y0,
                  (bounds->y0 + bounds->y1) / 2.0f};
  nuqtdim_s q1 = {(bounds->x0 + bounds->x1) / 2.0f, bounds->x1, bounds->y0,
                  (bounds->y0 + bounds->y1) / 2.0f};
  nuqtdim_s q2 = {bounds->x0, (bounds->x0 + bounds->x1) / 2.0f,
                  (bounds->y0 + bounds->y1) / 2.0f, bounds->y1};
  nuqtdim_s q3 = {(bounds->x0 + bounds->x1) / 2.0f, bounds->x1,
                  (bounds->y0 + bounds->y1) / 2.0f, bounds->y1};
  if (header->entries[index].count >= 0) {
    if (header->entries[index].count < header->field_30 || depth == 0) {
      result = InsertData(header, index, item);
      return result;
    }

    u8 *old_data = header->entries[index].data;
    header->entries[index].children[0] = AddNode(header, index);
    header->entries[index].children[1] = AddNode(header, index);
    header->entries[index].children[2] = AddNode(header, index);
    header->entries[index].children[3] = AddNode(header, index);
    // The original rejects a nonzero first child, unlike the other three
    // children.
    if (header->entries[index].children[0] != 0 ||
        header->entries[index].children[1] == 0 ||
        header->entries[index].children[2] == 0 ||
        header->entries[index].children[3] == 0) {
      header->entries[index].data = old_data;
      result = InsertData(header, index, item);
      return result;
    }
    i32 i;
    u8 *old_item = old_data;
    for (i = 0; i < header->entries[index].count; ++i) {
      // The original tests the incoming item's bounds when redistributing
      // existing data, and uses the saved data pointer for each recursive item.
      if (ElOverlaps(&q0, item_bounds))
        result = AddElementR(header, header->entries[index].children[0], &q0,
                             item_bounds, old_item, depth);
      if (ElOverlaps(&q1, item_bounds))
        result = AddElementR(header, header->entries[index].children[1], &q1,
                             item_bounds, old_item, depth);
      if (ElOverlaps(&q2, item_bounds))
        result = AddElementR(header, header->entries[index].children[2], &q2,
                             item_bounds, old_item, depth);
      if (ElOverlaps(&q3, item_bounds))
        result = AddElementR(header, header->entries[index].children[3], &q3,
                             item_bounds, old_item, depth);
      old_item += header->element_size;
    }
    RemoveData(header, reinterpret_cast<char *>(old_data),
               header->entries[index].count);
    header->entries[index].count = -1;
  }
  if (header->entries[index].count < 0) {
    if (ElOverlaps(&q0, item_bounds)) {
      if (header->entries[index].children[0] != 0)
        result = AddElementR(header, header->entries[index].children[0], &q0,
                             item_bounds, item, depth);
    }
    if (ElOverlaps(&q1, item_bounds)) {
      if (header->entries[index].children[1] != 0)
        result = AddElementR(header, header->entries[index].children[1], &q1,
                             item_bounds, item, depth);
    }
    if (ElOverlaps(&q2, item_bounds)) {
      if (header->entries[index].children[2] != 0)
        result = AddElementR(header, header->entries[index].children[2], &q2,
                             item_bounds, item, depth);
    }
    if (ElOverlaps(&q3, item_bounds)) {
      if (header->entries[index].children[3] != 0)
        result = AddElementR(header, header->entries[index].children[3], &q3,
                             item_bounds, item, depth);
    }
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x006d4a70
extern "C" void NuQTAddElement(nuqthdr_s *header, void *item, f32 x0, f32 x1,
                               f32 y0, f32 y1) {
  u16 root = 0;
  nuqtdim_s bounds;
  bounds.y0 = header->bounds_values[1];
  bounds.y1 = header->bounds_values[2];
  bounds.x0 = header->bounds_values[3];
  bounds.x1 = header->bounds_values[4];
  nuqtdim_s item_bounds;
  item_bounds.y0 = y0;
  item_bounds.y1 = y1;
  item_bounds.x0 = x0;
  item_bounds.x1 = x1;
  AddElementR(header, root, &bounds, &item_bounds, item, header->field_34);
}

// FUNCTION: LEGOBATMAN 0x006d4ae0
extern "C" i32 NuQTCreate(i32 entry_capacity, i32 data_capacity,
                          i32 element_size, i32 field_34, i32 field_30,
                          f32 field_04, f32 field_0c, f32 field_08,
                          f32 field_10, u8 **cursor, u8 **end) {
  *cursor = reinterpret_cast<u8 *>(
      (reinterpret_cast<unsigned int>(*cursor) + 15) & ~unsigned int(15));
  i32 required_size = sizeof(nuqthdr_s) + sizeof(nuqtentry_s) * entry_capacity +
                      16 + data_capacity;
  if (reinterpret_cast<unsigned int>(*cursor) + required_size <=
      reinterpret_cast<unsigned int>(*end)) {
    nuqthdr_s *header = reinterpret_cast<nuqthdr_s *>(*cursor);
    *cursor += sizeof(nuqthdr_s);
    header->field_00[0] = 0;
    header->entry_count = 0;
    header->entry_capacity = entry_capacity;
    header->data_used = 0;
    header->data_capacity = data_capacity;
    header->bounds_values[1] = field_04;
    header->bounds_values[3] = field_0c;
    header->bounds_values[2] = field_08;
    header->bounds_values[4] = field_10;
    header->element_size = element_size;
    header->field_34 = field_34;
    header->field_30 = field_30;
    header->entries = reinterpret_cast<nuqtentry_s *>(*cursor);
    *cursor += sizeof(nuqtentry_s) * entry_capacity;
    *cursor = reinterpret_cast<u8 *>(
        (reinterpret_cast<unsigned int>(*cursor) + 15) & ~unsigned int(15));
    header->data = *cursor;
    *cursor += data_capacity;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006d4b70
static void NuQTUnfixAddress(nuqthdr_s *header) {
  unsigned int base = -(unsigned int)header;
  for (i32 index = 0; index < header->entry_count; ++index) {
    if (header->entries[index].count > 0)
      header->entries[index].data = header->entries[index].data + base;
  }
  header->entries = (nuqtentry_s *)((u8 *)header->entries + base);
  header->data = header->data + base;
}

// FUNCTION: LEGOBATMAN 0x006d4bb0
static void NuQTFixAddress(nuqthdr_s *header) {
  unsigned int base = (unsigned int)header;
  header->entries = (nuqtentry_s *)((u8 *)header->entries + base);
  header->data = header->data + base;
  for (i32 index = 0; index < header->entry_count; ++index) {
    if (header->entries[index].count > 0)
      header->entries[index].data = header->entries[index].data + base;
  }
}

// FUNCTION: LEGOBATMAN 0x006ddc00
extern "C" i32 NuQTWrite(char *path, nuqthdr_s *header) {
  int file = NuFileOpen(path, 1);
  if (file != 0) {
    unsigned int size = 0 - (unsigned int)header;
    size += (unsigned int)header->data;
    size += header->data_capacity;
    NuQTUnfixAddress(header);
    NuFileWrite(file, header, (i32)size);
    NuQTFixAddress(header);
    NuFileClose(file);
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006e0e20
extern "C" nuqthdr_s *NuQTRead(char *path, u8 **cursor, u8 **end) {
  nuqthdr_s *header = (nuqthdr_s *)(((unsigned int)*cursor + 15) & ~15u);
  *cursor = (u8 *)header;
  i32 size = NuFileLoadBuffer(path, *cursor, *end - *cursor);
  if (size != 0) {
    *cursor += size;
    NuQTFixAddress(header);
    return header;
  }
  return NULL;
}

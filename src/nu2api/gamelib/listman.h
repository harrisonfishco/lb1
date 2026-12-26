#pragma once
// Lists of fixed-size nodes (gamelib/listman_gen.cpp).

struct nulst_s;

struct nulstnode_s {
  nulst_s *owner;
  nulstnode_s *next;
  nulstnode_s *prev;
  unsigned short id;       // 0xc
  unsigned short used : 1; // 0xe
};

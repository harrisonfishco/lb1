// gameapi: BaseThing (vtable 0x86855c) and the manager that runs a list of
// them (vtable 0x868590). Bodies in unk_005912b0.cpp.

#pragma once

#include "../nu2api/nucore/common.h"

struct ThingRemoveData;
struct ThingLevelData;
struct ThingResetData;
struct ThingProcessData;
struct ThingRenderData;

class BaseThing {
public:
  BaseThing();
  virtual ~BaseThing();                                       // 0
  virtual const char *GetName() = 0;                          // 1
  virtual i32 RemoveDependancies(ThingRemoveData *data);      // 2
  virtual void EnterLevel(ThingLevelData *data);              // 3
  virtual void ExitLevel(ThingLevelData *data);               // 4
  virtual void Reset(ThingResetData *data);                   // 5
  virtual void Process(ThingProcessData *data);               // 6
  virtual void ProcessEvenWhenPaused(ThingProcessData *data); // 7
  virtual void ProcessOnlyWhenPaused(ThingProcessData *data); // 8
  virtual void Render(ThingRenderData *data);                 // 9
  virtual void Display(ThingRenderData *data);                // 10
  virtual void Effects(ThingRenderData *data);                // 11

  u32 u04; // 0x04
  // 0x08: bit 0 no RemoveDependancies, 1 no EnterLevel, 2 no ExitLevel,
  // 3 no Reset
  u32 flags; // 0x08
  i32 timed; // 0x0c, wrap the calls in timing bars

  i32 IsActionEnabled(i32 action);
  i32 IsTimed(); // name unproven
};

class ThingManager {
public:
  ThingManager();
  virtual ~ThingManager() {}
  virtual BaseThing *AddThing(BaseThing *thing);
  virtual BaseThing *AddThingAfterThis(BaseThing *thing);
  virtual void RemoveTemporaryThings();
  virtual i32 RemoveDependanciesThings(ThingRemoveData *data);
  virtual void ResetThings(ThingResetData *data);
  virtual void EnterLevelThings(ThingLevelData *data);
  virtual void ExitLevelThings(ThingLevelData *data);
  virtual void ProcessThings(ThingProcessData *data);
  virtual void RenderThings(ThingRenderData *data);
  virtual void DisplayThings(ThingRenderData *data);
  virtual void EffectsThings(ThingRenderData *data);
  void RenderTimingBars() const;
  void EnableActions(u32 id, u32 flags, i32 clear);

  BaseThing *things[0x40]; // 0x004
  i32 count;               // 0x104
  i32 permanent;           // 0x108, things below this survive
  i32 pending;             // 0x10c
  i32 timer;               // 0x110
  i32 show_timing;         // 0x114
};

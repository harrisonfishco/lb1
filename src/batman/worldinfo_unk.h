#pragma once
// WORLDINFO_s and the globals of its type.

#include "../gameapi/gameobject_unk.h"
#include "worldinfo_type_unk.h"

extern WORLDINFO_s *WORLD;
extern GAMECAMERA_s *GameCam;
extern i32 g_unk0095db8c; // language
extern i32 g_unk00a95070;

i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);
extern "C" nugscn_s *NuGScnRead(variptr_u *buf, variptr_u buf_end, char *path);
GIZMO_s *GizmoFindByName(GIZMOSYS_s *sys, i32 type_id, char *name);
GIZMOBLOWUP_s *GizmoBlowUp_FindByName(WORLDINFO_s *wi, char *name);
GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name,
                                  GIZAIMESSAGE_s *out);
AILOCATOR_s *AIPathFindLocator(AISYS_s *aisys, char *name);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);

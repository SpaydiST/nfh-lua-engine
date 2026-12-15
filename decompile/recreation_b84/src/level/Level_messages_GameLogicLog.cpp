// Сообщения GameLogicLog (*Msg -> XML)
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x43c040–0x43e4c0, функций: 52.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x43c040  FUN_0043c040  (130 байт)
undefined4 * __thiscall
FUN_0043c040(void *this,undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,
            undefined4 *param_4,undefined4 *param_5)

{
  void *this_00;
  undefined4 *puVar1;
  
  this_00 = operator_new(0x9c);
  if (this_00 == (void *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1 = RefWorld::constructFromLevel(this_00,param_1,param_2,param_3,param_4,param_5);
  }
  *(undefined4 **)this = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return this;
}

// ===== 0x43c0d0  FUN_0043c0d0  (130 байт)
undefined4 * __thiscall
FUN_0043c0d0(void *this,undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,
            undefined4 *param_4,undefined4 *param_5)

{
  void *this_00;
  undefined4 *puVar1;
  
  this_00 = operator_new(0x9c);
  if (this_00 == (void *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1 = RefWorld::constructFromReplay(this_00,param_1,param_2,param_3,param_4,param_5);
  }
  *(undefined4 **)this = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return this;
}

// ===== 0x43c160  FUN_0043c160  (140 байт)
int * __cdecl FUN_0043c160(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_10;
  
  piVar2 = FUN_0043c040(&local_10,(undefined4 *)&stack0x00000008,(undefined4 *)&stack0x0000000c,
                        (undefined4 *)&stack0x00000010,(undefined4 *)&stack0x00000014,
                        (undefined4 *)&stack0x00000018);
  puVar1 = (undefined4 *)*piVar2;
  local_4._0_1_ = 6;
  *param_1 = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  return param_1;
}

// ===== 0x43c1f0  FUN_0043c1f0  (140 байт)
int * __cdecl FUN_0043c1f0(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_10;
  
  piVar2 = FUN_0043c0d0(&local_10,(undefined4 *)&stack0x00000008,(undefined4 *)&stack0x0000000c,
                        (undefined4 *)&stack0x00000010,(undefined4 *)&stack0x00000014,
                        (undefined4 *)&stack0x00000018);
  puVar1 = (undefined4 *)*piVar2;
  local_4._0_1_ = 6;
  *param_1 = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  return param_1;
}

// ===== 0x43c280  FUN_0043c280  (35 байт)
void __thiscall FUN_0043c280(void *this,uint param_1,char param_2)

{
  *(uint *)((int)this + 0x14) =
       (param_2 == '\0') - 1 & param_1 | ~param_1 & *(uint *)((int)this + 0x14);
  return;
}

// ===== 0x43c2b0  FUN_0043c2b0  (10 байт)
uint __thiscall FUN_0043c2b0(void *this,uint param_1)

{
  return *(uint *)((int)this + 0x14) & param_1;
}

// ===== 0x43c2c0  FUN_0043c2c0  (237 байт)
int __thiscall FUN_0043c2c0(void *this,void *param_1,undefined4 *param_2)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  int *piVar4;
  int *local_1c;
  int *local_18;
  void *local_14;
  undefined1 *local_10;
  
  if (*(undefined4 **)((int)this + 0xc) == (undefined4 *)0x0) {
    piVar4 = (int *)0x0;
  }
  else {
    piVar4 = (int *)**(undefined4 **)((int)this + 0xc);
  }
  local_14 = this;
  if (piVar4 != *(int **)((int)this + 0xc)) {
    do {
      if (param_2 == (undefined4 *)0x0) {
        return piVar4[2];
      }
      piVar2 = FUN_00418130(param_1,(int *)&local_18);
      local_4._0_1_ = 2;
      Level::findCombination((void *)*piVar2,(int *)&local_1c);
      local_4._0_1_ = 4;
      if (local_18 != (int *)0x0) {
        (**(code **)(*local_18 + 4))();
      }
      local_10 = &stack0xffffffd0;
      local_18 = (int *)0x0;
      uVar3 = FUN_0044a300(local_1c,param_2);
      if ((char)uVar3 != '\0') {
        iVar1 = piVar4[2];
        if (local_1c == (int *)0x0) {
          return iVar1;
        }
        (**(code **)(*local_1c + 4))();
        return iVar1;
      }
      if (local_1c != (int *)0x0) {
        (**(code **)(*local_1c + 4))();
      }
      piVar4 = (int *)*piVar4;
      local_1c = (int *)0x0;
    } while (piVar4 != (int *)*(int *)((int)local_14 + 0xc));
  }
  return -1;
}

// ===== 0x43c3b0  FUN_0043c3b0  (126 байт)
undefined4 * __thiscall FUN_0043c3b0(void *this,undefined4 *param_1)

{
  undefined4 uVar1;
  
  *(undefined ***)this = &PTR_LAB_004e106c;
  *(undefined4 *)((int)this + 4) = 0;
  uStack_3 = 0;
  uVar1 = FUN_00441090();
  *(undefined4 *)((int)this + 0xc) = uVar1;
  *(undefined4 *)((int)this + 0x10) = 0;
  _local_4 = CONCAT31(uStack_3,2);
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 4) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 4) + 4))();
  }
  *(undefined4 **)((int)this + 4) = param_1;
  *(undefined4 *)((int)this + 0x14) = 0;
  return this;
}

// ===== 0x43c430  FUN_0043c430  (171 байт)
void __thiscall FUN_0043c430(void *this,uint param_1)

{
  char *pcVar1;
  char *pcVar2;
  undefined1 local_50 [4];
  undefined1 local_4c;
  undefined4 local_3c;
  undefined4 local_38;
  undefined **local_34 [10];
  
  if (0x3fffffffU - *(int *)((int)this + 8) < param_1) {
    local_38 = 0xf;
    local_3c = 0;
    local_4c = 0;
    pcVar1 = "list<T> too long";
    do {
      pcVar2 = pcVar1;
      pcVar1 = pcVar2 + 1;
    } while (*pcVar2 != '\0');
    FUN_00404530(local_50,(undefined4 *)"list<T> too long",(uint)(pcVar2 + -0x4e0a64));
    FUN_00403fa0(local_34,local_50);
    local_34[0] = &PTR_FUN_004e5c64;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_34,&DAT_4f7ff4);
  }
  *(uint *)((int)this + 8) = *(int *)((int)this + 8) + param_1;
  return;
}

// ===== 0x43c4e0  FUN_0043c4e0  (51 байт)
void __fastcall FUN_0043c4e0(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)(param_1 + 0xc);
  iVar2 = FUN_004452a0(iVar1,*(undefined4 *)(iVar1 + 4),(undefined4 *)&stack0x00000004);
  FUN_0043c430((void *)(param_1 + 8),1);
  *(int *)(iVar1 + 4) = iVar2;
  **(int **)(iVar2 + 4) = iVar2;
  return;
}

// ===== 0x43c520  FUN_0043c520  (106 байт)
undefined4 * __thiscall FUN_0043c520(void *this,undefined4 *param_1)

{
  
  *(undefined ***)this = &PTR_LAB_004e1078;
  *(undefined4 *)((int)this + 4) = 0;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 4) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 4) + 4))();
  }
  *(undefined4 **)((int)this + 4) = param_1;
  return this;
}

// ===== 0x43c590  FUN_0043c590  (192 байт)
void __thiscall FUN_0043c590(void *this,undefined4 *param_1,int param_2)

{
  int *unaff_ESI;
  undefined4 *puVar1;
  
  FUN_00417370(*(int **)((int)this + 4),STR_level);
  puVar1 = (undefined4 *)&stack0xffffffe0;
  FUN_00417600(*(int **)((int)this + 4),STR_value,param_1);
  FUN_00417810(*(undefined4 *)((int)this + 4),STR_seed,param_2,unaff_ESI,puVar1);
  FUN_00417460(*(int **)((int)this + 4));
  return;
}

// ===== 0x43c650  FUN_0043c650  (107 байт)
void __thiscall FUN_0043c650(void *this,undefined4 param_1)

{
  int *unaff_ESI;
  undefined4 *unaff_retaddr;
  
  *(undefined4 *)((int)this + 8) = param_1;
  FUN_00417370(*(int **)((int)this + 4),STR_time);
  FUN_00417810(*(undefined4 *)((int)this + 4),STR_value,*(int *)((int)this + 8),unaff_ESI,
               unaff_retaddr);
  FUN_00417460(*(int **)((int)this + 4));
  return;
}

// ===== 0x43c6c0  GameLogicLog::write_CreateGLObjMsg  (188 байт)  [high: пишет XML-сообщение CreateGLObjMsg]
undefined4 __thiscall GameLogicLog::write_CreateGLObjMsg(void *this,int param_1)

{
  undefined4 uVar1;
  undefined4 *unaff_ESI;
  int *unaff_EDI;
  
  FUN_004173e0(*(int **)((int)this + 4),L"CreateGLObjMsg");
  FUN_00417600(*(int **)((int)this + 4),STR_name,*(undefined4 **)(param_1 + 4));
  FUN_00417810(*(undefined4 *)((int)this + 4),STR_flag,*(int *)(param_1 + 8),unaff_EDI,unaff_ESI
              );
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43c780  GameLogicLog::write_AddObjectMsg  (268 байт)  [high: пишет XML-сообщение AddObjectMsg]
undefined4 __thiscall GameLogicLog::write_AddObjectMsg(void *this,int param_1)

{
  undefined4 uVar1;
  undefined4 *unaff_ESI;
  int *unaff_EDI;
  
  FUN_004173e0(*(int **)((int)this + 4),L"AddObjectMsg");
  FUN_00417600(*(int **)((int)this + 4),STR_object,*(undefined4 **)(param_1 + 4));
  FUN_00417810(*(undefined4 *)((int)this + 4),STR_layer,*(int *)(param_1 + 0x10),unaff_EDI,
               unaff_ESI);
  FUN_00417ad0(*(int **)((int)this + 4),STR_offset,(undefined4 *)(param_1 + 8));
  FUN_00417b30(*(int **)((int)this + 4),STR_visible,*(char *)(param_1 + 0x14));
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43c890  GameLogicLog::write_CreateRoomMsg  (266 байт)  [high: пишет XML-сообщение CreateRoomMsg]
undefined4 __thiscall GameLogicLog::write_CreateRoomMsg(void *this,int param_1)

{
  undefined4 uVar1;
  
  FUN_004173e0(*(int **)((int)this + 4),L"CreateRoomMsg");
  FUN_00417600(*(int **)((int)this + 4),STR_name,*(undefined4 **)(param_1 + 4));
  FUN_00417ad0(*(int **)((int)this + 4),STR_offset,(undefined4 *)(param_1 + 8));
  FUN_00417ad0(*(int **)((int)this + 4),STR_path1,(undefined4 *)(param_1 + 0x10));
  FUN_00417ad0(*(int **)((int)this + 4),STR_path2,(undefined4 *)(param_1 + 0x18));
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43c9a0  GameLogicLog::write_BeginRoomMsg  (147 байт)  [high: пишет XML-сообщение BeginRoomMsg]
undefined4 __thiscall GameLogicLog::write_BeginRoomMsg(void *this,int param_1)

{
  undefined4 uVar1;
  
  FUN_004173e0(*(int **)((int)this + 4),L"BeginRoomMsg");
  FUN_00417600(*(int **)((int)this + 4),STR_name,*(undefined4 **)(param_1 + 4));
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43ca40  GameLogicLog::write_EndRoomMsg  (97 байт)  [high: пишет XML-сообщение EndRoomMsg]
undefined4 __fastcall GameLogicLog::write_EndRoomMsg(int param_1)

{
  undefined4 uVar1;
  
  FUN_004173e0(*(int **)(param_1 + 4),L"EndRoomMsg");
  uVar1 = FUN_00417460(*(int **)(param_1 + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43cab0  GameLogicLog::write_SetPosMsg  (188 байт)  [high: пишет XML-сообщение SetPosMsg]
undefined4 __thiscall GameLogicLog::write_SetPosMsg(void *this,int param_1)

{
  undefined4 uVar1;
  
  FUN_004173e0(*(int **)((int)this + 4),L"SetPosMsg");
  FUN_00417600(*(int **)((int)this + 4),STR_object,*(undefined4 **)(param_1 + 4));
  FUN_00417ad0(*(int **)((int)this + 4),STR_position,(undefined4 *)(param_1 + 8));
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43cb70  GameLogicLog::write_AddNeighborMsg  (280 байт)  [high: пишет XML-сообщение AddNeighborMsg]
undefined4 __thiscall GameLogicLog::write_AddNeighborMsg(void *this,int param_1)

{
  undefined4 uVar1;
  undefined4 *unaff_ESI;
  int *unaff_EDI;
  
  FUN_004173e0(*(int **)((int)this + 4),L"AddNeighborMsg");
  FUN_00417600(*(int **)((int)this + 4),STR_neighbor,*(undefined4 **)(param_1 + 4));
  FUN_00417600(*(int **)((int)this + 4),STR_doorin,*(undefined4 **)(param_1 + 8));
  FUN_00417600(*(int **)((int)this + 4),STR_doorout,*(undefined4 **)(param_1 + 0xc));
  FUN_00417810(*(undefined4 *)((int)this + 4),STR_costs,*(int *)(param_1 + 0x10),unaff_EDI,
               unaff_ESI);
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43cc90  GameLogicLog::write_AddHotSpotMsg  (188 байт)  [high: пишет XML-сообщение AddHotSpotMsg]
undefined4 __thiscall GameLogicLog::write_AddHotSpotMsg(void *this,int param_1)

{
  undefined4 uVar1;
  
  FUN_004173e0(*(int **)((int)this + 4),L"AddHotSpotMsg");
  FUN_00417600(*(int **)((int)this + 4),STR_name,*(undefined4 **)(param_1 + 0xc));
  FUN_00417ad0(*(int **)((int)this + 4),STR_offset,(undefined4 *)(param_1 + 4));
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43cd50  GameLogicLog::write_EndGLObjMsg  (97 байт)  [high: пишет XML-сообщение EndGLObjMsg]
undefined4 __fastcall GameLogicLog::write_EndGLObjMsg(int param_1)

{
  undefined4 uVar1;
  
  FUN_004173e0(*(int **)(param_1 + 4),L"EndGLObjMsg");
  uVar1 = FUN_00417460(*(int **)(param_1 + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43cdc0  GameLogicLog::write_SetSpeedMsg  (266 байт)  [high: пишет XML-сообщение SetSpeedMsg]
undefined4 __thiscall GameLogicLog::write_SetSpeedMsg(void *this,int param_1)

{
  undefined4 uVar1;
  undefined4 *unaff_ESI;
  int *unaff_EDI;
  
  FUN_004173e0(*(int **)((int)this + 4),L"SetSpeedMsg");
  FUN_00417600(*(int **)((int)this + 4),STR_animation,*(undefined4 **)(param_1 + 4));
  FUN_00417810(*(undefined4 *)((int)this + 4),STR_noise,*(int *)(param_1 + 0x10),unaff_EDI,
               unaff_ESI);
  FUN_00417810(*(undefined4 *)((int)this + 4),STR_speed,*(int *)(param_1 + 8),unaff_EDI,unaff_ESI
              );
  FUN_00417810(*(undefined4 *)((int)this + 4),STR_start,*(int *)(param_1 + 0xc),unaff_EDI,
               unaff_ESI);
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43ced0  GameLogicLog::write_AddActionMsg  (457 байт)  [high: пишет XML-сообщение AddActionMsg]
undefined4 __thiscall GameLogicLog::write_AddActionMsg(void *this,int param_1)

{
  undefined4 uVar1;
  undefined4 *unaff_ESI;
  int *unaff_EDI;
  
  FUN_004173e0(*(int **)((int)this + 4),L"AddActionMsg");
  FUN_00417600(*(int **)((int)this + 4),STR_actor,*(undefined4 **)(param_1 + 8));
  FUN_00417600(*(int **)((int)this + 4),STR_actoranim,*(undefined4 **)(param_1 + 0xc));
  FUN_00417600(*(int **)((int)this + 4),STR_actornextanim,*(undefined4 **)(param_1 + 0x10));
  FUN_00417600(*(int **)((int)this + 4),STR_name,*(undefined4 **)(param_1 + 4));
  FUN_00417600(*(int **)((int)this + 4),STR_objanim,*(undefined4 **)(param_1 + 0x14));
  FUN_00417600(*(int **)((int)this + 4),STR_objnextanim,*(undefined4 **)(param_1 + 0x18));
  FUN_00417810(*(undefined4 *)((int)this + 4),STR_time,*(int *)(param_1 + 0x28),unaff_EDI,
               unaff_ESI);
  FUN_00417810(*(undefined4 *)((int)this + 4),STR_noise,*(int *)(param_1 + 0x2c),unaff_EDI,
               unaff_ESI);
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43d0a0  GameLogicLog::write_ChangeActorMsg  (97 байт)  [high: пишет XML-сообщение ChangeActorMsg]
undefined4 __fastcall GameLogicLog::write_ChangeActorMsg(int param_1)

{
  undefined4 uVar1;
  
  FUN_004173e0(*(int **)(param_1 + 4),L"ChangeActorMsg");
  uVar1 = FUN_00417460(*(int **)(param_1 + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43d110  GameLogicLog::write_AddContentMsg  (188 байт)  [high: пишет XML-сообщение AddContentMsg]
undefined4 __thiscall GameLogicLog::write_AddContentMsg(void *this,int param_1)

{
  undefined4 uVar1;
  undefined4 *unaff_ESI;
  int *unaff_EDI;
  
  FUN_004173e0(*(int **)((int)this + 4),L"AddContentMsg");
  FUN_00417600(*(int **)((int)this + 4),STR_name,*(undefined4 **)(param_1 + 4));
  FUN_00417810(*(undefined4 *)((int)this + 4),STR_count,*(int *)(param_1 + 8),unaff_EDI,unaff_ESI
              );
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43d1d0  GameLogicLog::write_SetFlagMsg  (183 байт)  [high: пишет XML-сообщение SetFlagMsg]
undefined4 __thiscall GameLogicLog::write_SetFlagMsg(void *this,int param_1)

{
  undefined4 uVar1;
  undefined4 *unaff_ESI;
  int *unaff_EDI;
  
  FUN_004173e0(*(int **)((int)this + 4),L"SetFlagMsg");
  FUN_00417810(*(undefined4 *)((int)this + 4),STR_mask,*(int *)(param_1 + 4),unaff_EDI,unaff_ESI
              );
  FUN_00417b30(*(int **)((int)this + 4),STR_value,*(char *)(param_1 + 8));
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43d290  GameLogicLog::write_CreateInvObjMsg  (147 байт)  [high: пишет XML-сообщение CreateInvObjMsg]
undefined4 __thiscall GameLogicLog::write_CreateInvObjMsg(void *this,int param_1)

{
  undefined4 uVar1;
  
  FUN_004173e0(*(int **)((int)this + 4),L"CreateInvObjMsg");
  FUN_00417600(*(int **)((int)this + 4),STR_name,*(undefined4 **)(param_1 + 4));
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43d330  GameLogicLog::write_EndInvObjMsg  (97 байт)  [high: пишет XML-сообщение EndInvObjMsg]
undefined4 __fastcall GameLogicLog::write_EndInvObjMsg(int param_1)

{
  undefined4 uVar1;
  
  FUN_004173e0(*(int **)(param_1 + 4),L"EndInvObjMsg");
  uVar1 = FUN_00417460(*(int **)(param_1 + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43d3a0  GameLogicLog::write_AddInvObjImgMsg  (195 байт)  [high: пишет XML-сообщение AddInvObjImgMsg]
undefined4 __thiscall GameLogicLog::write_AddInvObjImgMsg(void *this,int param_1)

{
  undefined4 uVar1;
  
  FUN_004173e0(*(int **)((int)this + 4),L"AddInvObjImgMsg");
  FUN_00417600(*(int **)((int)this + 4),STR_name,*(undefined4 **)(param_1 + 4));
  FUN_00417600(*(int **)((int)this + 4),STR_gfx,*(undefined4 **)(param_1 + 8));
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43d470  GameLogicLog::write_CreateCombinationMsg  (355 байт)  [high: пишет XML-сообщение CreateCombinationMsg]
undefined4 __thiscall GameLogicLog::write_CreateCombinationMsg(void *this,int param_1)

{
  undefined4 uVar1;
  undefined4 *unaff_ESI;
  int *unaff_EDI;
  
  FUN_004173e0(*(int **)((int)this + 4),L"CreateCombinationMsg");
  FUN_00417600(*(int **)((int)this + 4),STR_name,*(undefined4 **)(param_1 + 8));
  FUN_00417600(*(int **)((int)this + 4),STR_animation,*(undefined4 **)(param_1 + 0xc));
  FUN_00417810(*(undefined4 *)((int)this + 4),STR_layer,*(int *)(param_1 + 0x10),unaff_EDI,
               unaff_ESI);
  FUN_00417b30(*(int **)((int)this + 4),STR_trick,*(char *)(param_1 + 0x15));
  FUN_00417b30(*(int **)((int)this + 4),STR_wrong,*(char *)(param_1 + 0x14));
  FUN_00417810(*(undefined4 *)((int)this + 4),STR_id,*(int *)(param_1 + 4),unaff_EDI,unaff_ESI
              );
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43d5e0  GameLogicLog::write_AddIngredientMsg  (190 байт)  [high: пишет XML-сообщение AddIngredientMsg]
undefined4 __thiscall GameLogicLog::write_AddIngredientMsg(void *this,int param_1)

{
  undefined4 uVar1;
  
  FUN_004173e0(*(int **)((int)this + 4),L"AddIngredientMsg");
  FUN_00417600(*(int **)((int)this + 4),STR_name,*(undefined4 **)(param_1 + 4));
  FUN_00417b30(*(int **)((int)this + 4),STR_remove,*(char *)(param_1 + 8));
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43d6a0  GameLogicLog::write_EndCombinationMsg  (97 байт)  [high: пишет XML-сообщение EndCombinationMsg]
undefined4 __fastcall GameLogicLog::write_EndCombinationMsg(int param_1)

{
  undefined4 uVar1;
  
  FUN_004173e0(*(int **)(param_1 + 4),L"EndCombinationMsg");
  uVar1 = FUN_00417460(*(int **)(param_1 + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43d710  GameLogicLog::write_ChangeMoveTypeMsg  (142 байт)  [high: пишет XML-сообщение ChangeMoveTypeMsg]
undefined4 __thiscall GameLogicLog::write_ChangeMoveTypeMsg(void *this,int param_1)

{
  undefined4 uVar1;
  
  FUN_004173e0(*(int **)((int)this + 4),L"ChangeMoveTypeMsg");
  FUN_00417b30(*(int **)((int)this + 4),STR_sneaking,*(char *)(param_1 + 4));
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43d7a0  GameLogicLog::write_AddObjectTriggerMsg  (326 байт)  [high: пишет XML-сообщение AddObjectTriggerMsg]
undefined4 __thiscall GameLogicLog::write_AddObjectTriggerMsg(void *this,int param_1)

{
  undefined4 uVar1;
  undefined4 *unaff_ESI;
  int *unaff_EDI;
  
  FUN_004173e0(*(int **)((int)this + 4),L"AddObjectTriggerMsg");
  FUN_00417600(*(int **)((int)this + 4),STR_object,*(undefined4 **)(param_1 + 0x14));
  FUN_00417600(*(int **)((int)this + 4),STR_actor,*(undefined4 **)(param_1 + 4));
  FUN_00417600(*(int **)((int)this + 4),STR_behavior,*(undefined4 **)(param_1 + 0xc));
  FUN_00417810(*(undefined4 *)((int)this + 4),STR_flag,*(int *)(param_1 + 0x10),unaff_EDI,
               unaff_ESI);
  FUN_00417600(*(int **)((int)this + 4),STR_actionactor,*(undefined4 **)(param_1 + 8));
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43d8f0  GameLogicLog::write_AddNoiseTriggerMsg  (273 байт)  [high: пишет XML-сообщение AddNoiseTriggerMsg]
undefined4 __thiscall GameLogicLog::write_AddNoiseTriggerMsg(void *this,int param_1)

{
  undefined4 uVar1;
  undefined4 *unaff_ESI;
  int *unaff_EDI;
  
  FUN_004173e0(*(int **)((int)this + 4),L"AddNoiseTriggerMsg");
  FUN_00417600(*(int **)((int)this + 4),STR_actor,*(undefined4 **)(param_1 + 4));
  FUN_00417600(*(int **)((int)this + 4),STR_behavior,*(undefined4 **)(param_1 + 0xc));
  FUN_00417810(*(undefined4 *)((int)this + 4),STR_flag,*(int *)(param_1 + 0x10),unaff_EDI,
               unaff_ESI);
  FUN_00417810(*(undefined4 *)((int)this + 4),STR_noise,*(int *)(param_1 + 0x14),unaff_EDI,
               unaff_ESI);
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43da10  GameLogicLog::write_SetStdActionMsg  (147 байт)  [high: пишет XML-сообщение SetStdActionMsg]
undefined4 __thiscall GameLogicLog::write_SetStdActionMsg(void *this,int param_1)

{
  undefined4 uVar1;
  
  FUN_004173e0(*(int **)((int)this + 4),L"SetStdActionMsg");
  FUN_00417600(*(int **)((int)this + 4),STR_name,*(undefined4 **)(param_1 + 4));
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43dab0  GameLogicLog::write_SetLevelSizeMsg  (181 байт)  [high: пишет XML-сообщение SetLevelSizeMsg]
undefined4 __thiscall GameLogicLog::write_SetLevelSizeMsg(void *this,int param_1)

{
  undefined4 uVar1;
  undefined4 *unaff_ESI;
  int *unaff_EDI;
  
  FUN_004173e0(*(int **)((int)this + 4),L"SetLevelSizeMsg");
  FUN_00417810(*(undefined4 *)((int)this + 4),STR_angrytime,*(int *)(param_1 + 0xc),unaff_EDI,
               unaff_ESI);
  FUN_00417ad0(*(int **)((int)this + 4),STR_size,(undefined4 *)(param_1 + 4));
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43db70  GameLogicLog::write_SetAnimMsg  (195 байт)  [high: пишет XML-сообщение SetAnimMsg]
undefined4 __thiscall GameLogicLog::write_SetAnimMsg(void *this,int param_1)

{
  undefined4 uVar1;
  
  FUN_004173e0(*(int **)((int)this + 4),L"SetAnimMsg");
  FUN_00417600(*(int **)((int)this + 4),STR_object,*(undefined4 **)(param_1 + 4));
  FUN_00417600(*(int **)((int)this + 4),STR_animation,*(undefined4 **)(param_1 + 8));
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43dc40  GameLogicLog::write_StopJobMsg  (97 байт)  [high: пишет XML-сообщение StopJobMsg]
undefined4 __fastcall GameLogicLog::write_StopJobMsg(int param_1)

{
  undefined4 uVar1;
  
  FUN_004173e0(*(int **)(param_1 + 4),L"StopJobMsg");
  uVar1 = FUN_00417460(*(int **)(param_1 + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43dcb0  GameLogicLog::write_PauseActorMsg  (147 байт)  [high: пишет XML-сообщение PauseActorMsg]
undefined4 __thiscall GameLogicLog::write_PauseActorMsg(void *this,int param_1)

{
  undefined4 uVar1;
  
  FUN_004173e0(*(int **)((int)this + 4),L"PauseActorMsg");
  FUN_00417600(*(int **)((int)this + 4),STR_actor,*(undefined4 **)(param_1 + 4));
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43dd50  GameLogicLog::write_AddIconMsg  (195 байт)  [high: пишет XML-сообщение AddIconMsg]
undefined4 __thiscall GameLogicLog::write_AddIconMsg(void *this,int param_1)

{
  undefined4 uVar1;
  
  FUN_004173e0(*(int **)((int)this + 4),L"AddIconMsg");
  FUN_00417600(*(int **)((int)this + 4),STR_name,*(undefined4 **)(param_1 + 4));
  FUN_00417600(*(int **)((int)this + 4),STR_gfx,*(undefined4 **)(param_1 + 8));
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43de20  GameLogicLog::write_GameOverAnimMsg  (142 байт)  [high: пишет XML-сообщение GameOverAnimMsg]
undefined4 __thiscall GameLogicLog::write_GameOverAnimMsg(void *this,int param_1)

{
  undefined4 uVar1;
  
  FUN_004173e0(*(int **)((int)this + 4),L"GameOverAnimMsg");
  FUN_00417b30(*(int **)((int)this + 4),STR_won,*(char *)(param_1 + 4));
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43deb0  GameLogicLog::write_StartLevelMsg  (97 байт)  [high: пишет XML-сообщение StartLevelMsg]
undefined4 __fastcall GameLogicLog::write_StartLevelMsg(int param_1)

{
  undefined4 uVar1;
  
  FUN_004173e0(*(int **)(param_1 + 4),L"StartLevelMsg");
  uVar1 = FUN_00417460(*(int **)(param_1 + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43df20  GameLogicLog::write_CombineMsg  (321 байт)  [high: пишет XML-сообщение CombineMsg]
undefined4 __thiscall GameLogicLog::write_CombineMsg(void *this,int param_1)

{
  undefined4 uVar1;
  
  FUN_004173e0(*(int **)((int)this + 4),L"CombineMsg");
  FUN_00417600(*(int **)((int)this + 4),STR_object,*(undefined4 **)(param_1 + 4));
  FUN_00417600(*(int **)((int)this + 4),STR_object2,*(undefined4 **)(param_1 + 8));
  FUN_00417600(*(int **)((int)this + 4),STR_text,*(undefined4 **)(param_1 + 0xc));
  FUN_00417ad0(*(int **)((int)this + 4),STR_offset,(undefined4 *)(param_1 + 0x10));
  FUN_00417b30(*(int **)((int)this + 4),STR_sneaking,*(char *)(param_1 + 0x18));
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43e070  GameLogicLog::write_UseObjectMsg  (236 байт)  [high: пишет XML-сообщение UseObjectMsg]
undefined4 __thiscall GameLogicLog::write_UseObjectMsg(void *this,int param_1)

{
  undefined4 uVar1;
  
  FUN_004173e0(*(int **)((int)this + 4),L"UseObjectMsg");
  FUN_00417600(*(int **)((int)this + 4),STR_name,*(undefined4 **)(param_1 + 4));
  FUN_00417600(*(int **)((int)this + 4),STR_text,*(undefined4 **)(param_1 + 8));
  FUN_00417b30(*(int **)((int)this + 4),STR_sneaking,*(char *)(param_1 + 0xc));
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43e160  GameLogicLog::write_LookAtObjectMsg  (236 байт)  [high: пишет XML-сообщение LookAtObjectMsg]
undefined4 __thiscall GameLogicLog::write_LookAtObjectMsg(void *this,int param_1)

{
  undefined4 uVar1;
  
  FUN_004173e0(*(int **)((int)this + 4),L"LookAtObjectMsg");
  FUN_00417600(*(int **)((int)this + 4),STR_name,*(undefined4 **)(param_1 + 4));
  FUN_00417600(*(int **)((int)this + 4),STR_text,*(undefined4 **)(param_1 + 8));
  FUN_00417b30(*(int **)((int)this + 4),STR_sneaking,*(char *)(param_1 + 0xc));
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43e250  GameLogicLog::write_GoToPosMsg  (316 байт)  [high: пишет XML-сообщение GoToPosMsg]
undefined4 __thiscall GameLogicLog::write_GoToPosMsg(void *this,int param_1)

{
  undefined4 uVar1;
  
  FUN_004173e0(*(int **)((int)this + 4),L"GoToPosMsg");
  FUN_00417600(*(int **)((int)this + 4),STR_room,*(undefined4 **)(param_1 + 4));
  FUN_00417ad0(*(int **)((int)this + 4),STR_position,(undefined4 *)(param_1 + 0xc));
  FUN_00417b30(*(int **)((int)this + 4),STR_sneaking,*(char *)(param_1 + 0x14));
  FUN_00417b30(*(int **)((int)this + 4),STR_door,*(char *)(param_1 + 0x15));
  FUN_00417600(*(int **)((int)this + 4),STR_text,*(undefined4 **)(param_1 + 8));
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43e390  GameLogicLog::write_ActivateAnimMsg  (234 байт)  [high: пишет XML-сообщение ActivateAnimMsg]
undefined4 __thiscall GameLogicLog::write_ActivateAnimMsg(void *this,int param_1)

{
  undefined4 uVar1;
  undefined4 *unaff_ESI;
  int *unaff_EDI;
  
  FUN_004173e0(*(int **)((int)this + 4),L"ActivateAnimMsg");
  FUN_00417600(*(int **)((int)this + 4),STR_object,*(undefined4 **)(param_1 + 4));
  FUN_00417600(*(int **)((int)this + 4),STR_animation,*(undefined4 **)(param_1 + 8));
  FUN_00417810(*(undefined4 *)((int)this + 4),STR_frame,*(int *)(param_1 + 0xc),unaff_EDI,
               unaff_ESI);
  uVar1 = FUN_00417460(*(int **)((int)this + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x43e480  FUN_0043e480  (29 байт)
void __cdecl FUN_0043e480(int param_1)

{
  char cVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 8);
  cVar1 = *(char *)(iVar2 + 0x19);
  while (cVar1 == '\0') {
    iVar2 = *(int *)(iVar2 + 8);
    cVar1 = *(char *)(iVar2 + 0x19);
  }
  return;
}

// ===== 0x43e4a0  FUN_0043e4a0  (28 байт)
void __cdecl FUN_0043e4a0(int *param_1)

{
  char cVar1;
  int *piVar2;
  
  piVar2 = (int *)*param_1;
  cVar1 = *(char *)((int)piVar2 + 0x19);
  while (cVar1 == '\0') {
    piVar2 = (int *)*piVar2;
    cVar1 = *(char *)((int)piVar2 + 0x19);
  }
  return;
}

// ===== 0x43e4c0  FUN_0043e4c0  (89 байт)
void __thiscall FUN_0043e4c0(void *this,int *param_1)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = *param_1;
  *param_1 = *(int *)(iVar1 + 8);
  if (*(char *)(*(int *)(iVar1 + 8) + 0x19) == '\0') {
    *(int **)(*(int *)(iVar1 + 8) + 4) = param_1;
  }
  *(int *)(iVar1 + 4) = param_1[1];
  if (param_1 == *(int **)(*(int *)((int)this + 4) + 4)) {
    *(int *)(*(int *)((int)this + 4) + 4) = iVar1;
    *(int **)(iVar1 + 8) = param_1;
    param_1[1] = iVar1;
    return;
  }
  piVar2 = (int *)param_1[1];
  if (param_1 == (int *)piVar2[2]) {
    piVar2[2] = iVar1;
    *(int **)(iVar1 + 8) = param_1;
    param_1[1] = iVar1;
    return;
  }
  *piVar2 = iVar1;
  *(int **)(iVar1 + 8) = param_1;
  param_1[1] = iVar1;
  return;
}

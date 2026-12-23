// Скрипты уровня; создатели: tut3 HAL, tut3 neighbor
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x459120–0x45a2e0, функций: 17.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x459120  FUN_00459120  (37 байт)
void __fastcall FUN_00459120(void *param_1)

{
  *(int *)((int)param_1 + 0xc) = *(int *)((int)param_1 + 0xc) + -1;
  if ((*(int *)((int)param_1 + 0xc) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_00457010((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x459150  FUN_00459150  (5 байт)
void __fastcall thunk_FUN_00457010(int param_1)

{
  undefined4 uStack_4;
  
  uStack_4 = 0;
  if (*(int **)(param_1 + 8) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 8) + 4))();
  }
  *(undefined4 *)(param_1 + 8) = 0;
  uStack_4 = 0xffffffff;
  if (*(int **)(param_1 + 4) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 4) + 4))();
  }
  *(undefined4 *)(param_1 + 4) = 0;
  return;
}

// ===== 0x459160  AlarmState::isActiveTutorial3  (24 байт)  [high: Level_Tutorial3.cpp:38. AL = (+0x0c в 2..4); проверки STR_alarm в 0x459eb0/0x459a90]
int __fastcall AlarmState::isActiveTutorial3(int param_1)

{
  int iVar1;
  uint3 uVar2;
  
  iVar1 = *(int *)(param_1 + 0xc);
  uVar2 = (uint3)((uint)iVar1 >> 8);
  if (((iVar1 != 2) && (iVar1 != 3)) && (iVar1 != 4)) {
    return (uint)uVar2 << 8;
  }
  return CONCAT31(uVar2,1);
}

// ===== 0x459180  Level_Tutorial3_HAL::initFields  (27 байт)  [high: Level_Tutorial3.cpp:53. 0x45a240 create_Level_Tutorial3_HAL: new(0x20) → инициализация с PTR_LAB_004e2a10 → PTR_FUN_004e2a40]
void __fastcall Level_Tutorial3_HAL::initFields(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[2] = 1;
  *param_1 = &PTR_LAB_004e2a10;
  param_1[4] = 0;
  param_1[3] = 0;
  return;
}

// ===== 0x4591a0  Level_Tutorial3_Neighbor::initFields  (33 байт)  [high: Level_Tutorial3.cpp:65. 0x45a2e0 create_Level_Tutorial3_Neighbor: new(0x1c) → инициализация с PTR_LAB_004e2a28 → PTR_FUN_004e2a58]
void __fastcall Level_Tutorial3_Neighbor::initFields(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[2] = 1;
  *param_1 = &PTR_LAB_004e2a28;
  param_1[4] = 0;
  param_1[3] = 0;
  *(undefined1 *)(param_1 + 5) = 0;
  *(undefined1 *)((int)param_1 + 0x15) = 0;
  return;
}

// ===== 0x4591d0  FUN_004591d0  (75 байт)
undefined4 * __thiscall FUN_004591d0(void *this,int *param_1)

{
  int iVar1;
  
  iVar1 = *param_1;
  param_1 = (int *)&stack0xfffffff8;
  if (iVar1 != 0) {
    param_1 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&param_1,&DAT_4f8030);
  }
  FUN_00479a60(this,(undefined4 *)0x0);
  *(undefined ***)this = &PTR_FUN_004e2a70;
  *(undefined4 *)((int)this + 8) = 0;
  return this;
}

// ===== 0x459220  Level_Tutorial3_HAL::isNeighborInLivingRoom  (333 байт)  [high: Level_Tutorial3.cpp:98. ищет STR_neighbor через 0x448bf0; сравнивает имя результата 0x444b00 с STR_lir; вызывается 0x459520]
undefined4 Level_Tutorial3_HAL::isNeighborInLivingRoom(void *param_1)

{
  bool bVar1;
  int *piVar2;
  undefined3 extraout_var;
  undefined4 *puVar3;
  int *local_20;
  int *local_1c;
  int *local_18;
  int *local_14;
  undefined1 *puStack_10;
  
  local_14 = (int *)&stack0xffffffd4;
  local_4._0_1_ = 1;
  local_4._1_3_ = 0;
  puVar3 = STR_neighbor;
  piVar2 = FUN_00418130(param_1,(int *)&local_18);
  local_4._0_1_ = 3;
  Level::findGLObject((void *)*piVar2,&local_1c,puVar3);
  local_4._0_1_ = 5;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  local_18 = (int *)0x0;
  piVar2 = GLObject::getRoom(local_1c,(int *)&local_20);
  if (local_20 != (int *)0x0) {
    puStack_10 = &stack0xffffffd4;
    local_4._0_1_ = 7;
    puVar3 = STR_lir;
    piVar2 = FUN_00418130(local_20,(int *)&local_14);
    puStack_10 = &stack0xffffffd0;
    local_4._0_1_ = 9;
    bVar1 = wstring_equals((undefined4 *)*piVar2,puVar3);
    piVar2 = (int *)CONCAT31(extraout_var,bVar1);
    local_4._0_1_ = 6;
    if (local_14 != (int *)0x0) {
      piVar2 = (int *)(**(code **)(*local_14 + 4))();
    }
    if (bVar1) {
      local_4._0_1_ = 5;
      if (local_20 != (int *)0x0) {
        piVar2 = (int *)(**(code **)(*local_20 + 4))();
      }
      local_20 = (int *)0x0;
      if (local_1c != (int *)0x0) {
        piVar2 = (int *)(**(code **)(*local_1c + 4))();
      }
      return CONCAT31((int3)((uint)piVar2 >> 8),1);
    }
  }
  local_4._0_1_ = 5;
  if (local_20 != (int *)0x0) {
    piVar2 = (int *)(**(code **)(*local_20 + 4))();
  }
  local_20 = (int *)0x0;
  if (local_1c != (int *)0x0) {
    piVar2 = (int *)(**(code **)(*local_1c + 4))();
  }
  return (uint)piVar2 & 0xffffff00;
}

// ===== 0x459370  onBehavior_459370  (294 байт)  [medium: сравнивает: target, take, marbles, anc, hide]
void __thiscall onBehavior_459370(void *this,undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  bool bVar1;
  undefined4 uVar2;
  
  bVar1 = wstring_equals(param_3,STR_target);
  if ((bVar1) && (*(int *)((int)this + 0xc) == 3)) {
    uVar2 = 4;
  }
  else {
    bVar1 = wstring_equals(param_3,STR_take);
    if ((bVar1) && (*(int *)((int)this + 0x10) == 5)) {
      uVar2 = *(undefined4 *)((int)this + 0x14);
    }
    else {
      bVar1 = wstring_equals(param_3,STR_marbles);
      if (((!bVar1) || (*(int *)((int)this + 0x10) != 6)) &&
         ((bVar1 = wstring_equals(param_3,STR_anc), !bVar1 || (*(int *)((int)this + 0x10) != 7)))
         ) {
        bVar1 = wstring_equals(param_3,STR_hide);
        if (!bVar1) {
          return;
        }
        if (*(int *)((int)this + 0x10) != 8) {
          return;
        }
      }
      uVar2 = *(undefined4 *)((int)this + 0x14);
    }
  }
  TutorialState::advanceSavingPrevious(this,uVar2);
  return;
}

// ===== 0x4594a0  Level_Tutorial3_HAL::acceptAncTrigger  (118 байт)  [medium: Level_Tutorial3.cpp:197. при STR_anc требует +0x10 == 7; другие строки пропускает; соседний run 0x459520]
bool __thiscall Level_Tutorial3_HAL::acceptAncTrigger(void *this,undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  bool bVar1;
  
  bVar1 = wstring_equals(param_3,STR_anc);
  if (bVar1) {
    return *(int *)((int)this + 0x10) == 7;
  }
  return true;
}

// ===== 0x459520  Level_Tutorial3_HAL::run  (1336 байт)  [high: слот 2 vtable = run]
uint __thiscall Level_Tutorial3_HAL::run(void *this,int *param_1)

{
  int *piVar1;
  int *piVar2;
  uint uVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  int *local_38;
  int *piStack_34;
  int *local_30;
  int *local_2c;
  int *local_28;
  int *local_24;
  int *local_20;
  int *piStack_1c;
  undefined1 *local_18;
  undefined1 *local_14;
  undefined1 *local_10;
  
  uVar3 = *(uint *)((int)this + 0xc);
  switch(uVar3) {
  case 0:
    *(undefined4 *)((int)this + 0x18) = 0xc;
    uVar6 = 1;
    break;
  case 1:
    if (0 < *(int *)((int)this + 0x18)) {
      uVar3 = *(int *)((int)this + 0x18) - 1;
      *(uint *)((int)this + 0x18) = uVar3;
      goto switchD_00459552_caseD_3;
    }
    uVar6 = 2;
    break;
  case 2:
    piVar2 = FUN_00413f70((int *)&local_38,L"introduction");
    local_18 = &stack0xffffffb4;
    local_4._0_1_ = 2;
    FUN_0047b150(param_1,(undefined4 *)*piVar2);
    local_4._0_1_ = 1;
    if (local_38 != (int *)0x0) {
      (**(code **)(*local_38 + 4))();
    }
    local_18 = &stack0xffffffb8;
    local_38 = (int *)0x0;
    local_14 = &stack0xffffffb4;
    local_10 = &stack0xffffffb0;
    local_4._0_1_ = 5;
    piVar2 = STR_whistle;
    puVar4 = STR_dog;
    puVar5 = STR_neighbor;
    piVar1 = FUN_00424150(param_1,(int *)&local_30);
    local_4._0_1_ = 7;
    ScriptQueue::sendBehavior((void *)*piVar1,piVar2,puVar4,puVar5);
    if (local_30 != (int *)0x0) {
      (**(code **)(*local_30 + 4))();
    }
    uVar6 = 3;
    break;
  default:
    goto switchD_00459552_caseD_3;
  case 4:
    local_10 = &stack0xffffffb4;
    FUN_0047b250(param_1,STR_woody);
    uVar6 = 5;
    break;
  case 5:
    local_10 = &stack0xffffffb8;
    World::removeObject(param_1,STR_anc_ark_dummy);
    local_10 = &stack0xffffffb0;
    World::placeObjectInRoom(param_1,STR_anc_ark,STR_anc);
    piVar2 = FUN_00413f70((int *)&local_2c,L"tut_take_marbles");
    local_10 = &stack0xffffffb4;
    local_4._0_1_ = 8;
    FUN_0047b150(param_1,(undefined4 *)*piVar2);
    if (local_2c != (int *)0x0) {
      (**(code **)(*local_2c + 4))();
    }
    *(undefined4 *)((int)this + 0x14) = 6;
    uVar6 = 0xd;
    break;
  case 6:
    local_10 = &stack0xffffffb8;
    World::removeObject(param_1,STR_anc_kit_dummy);
    local_10 = &stack0xffffffb0;
    World::placeObjectInRoom(param_1,STR_anc_kit,STR_anc);
    local_10 = &stack0xffffffb8;
    World::removeObject(param_1,STR_kit_anc_dummy);
    local_10 = &stack0xffffffb0;
    World::placeObjectInRoom(param_1,STR_kit_anc,STR_kit);
    piVar2 = FUN_00413f70((int *)&local_28,L"tut_put_marbles");
    local_10 = &stack0xffffffb4;
    local_4._0_1_ = 9;
    FUN_0047b150(param_1,(undefined4 *)*piVar2);
    if (local_28 != (int *)0x0) {
      (**(code **)(*local_28 + 4))();
    }
    *(undefined4 *)((int)this + 0x14) = 7;
    uVar6 = 0xd;
    break;
  case 7:
    piVar2 = FUN_00413f70((int *)&local_24,L"tut_hiding");
    local_10 = &stack0xffffffb4;
    local_4._0_1_ = 10;
    FUN_0047b150(param_1,(undefined4 *)*piVar2);
    if (local_24 != (int *)0x0) {
      (**(code **)(*local_24 + 4))();
    }
    *(undefined4 *)((int)this + 0x14) = 8;
    uVar6 = 0xd;
    break;
  case 8:
    piVar2 = FUN_00413f70((int *)&local_20,L"tut_hiding2");
    local_10 = &stack0xffffffb4;
    local_4._0_1_ = 0xb;
    FUN_0047b150(param_1,(undefined4 *)*piVar2);
    if (local_20 != (int *)0x0) {
      (**(code **)(*local_20 + 4))();
    }
    *(undefined4 *)((int)this + 0x14) = 9;
    uVar6 = 0xd;
    break;
  case 9:
    local_10 = &stack0xffffffb8;
    uVar3 = Level_Tutorial3_HAL::isNeighborInLivingRoom(param_1);
    if ((char)uVar3 == '\0') goto switchD_00459552_caseD_3;
    uVar6 = 10;
    break;
  case 10:
    local_10 = &stack0xffffffb4;
    (**(code **)(*param_1 + 0x40))();
    local_10 = &stack0xffffffb8;
    World::removeObject(param_1,STR_lir_anc_dummy);
    local_10 = &stack0xffffffb0;
    World::placeObjectInRoom(param_1,STR_lir_anc,STR_lir);
    local_10 = &stack0xffffffb8;
    World::removeObject(param_1,STR_anc_lir_dummy);
    local_10 = &stack0xffffffb0;
    World::placeObjectInRoom(param_1,STR_anc_lir,STR_anc);
    local_10 = &stack0xffffffb8;
    World::removeObject(param_1,STR_lir_kit);
    local_10 = &stack0xffffffb0;
    World::placeObjectInRoom(param_1,STR_lir_kit_dummy,STR_lir);
    local_10 = &stack0xffffffb8;
    World::removeObject(param_1,STR_kit_lir);
    local_10 = &stack0xffffffb0;
    World::placeObjectInRoom(param_1,STR_kit_lir_dummy,STR_kit);
    local_10 = &stack0xffffffb8;
    local_14 = &stack0xffffffb4;
    local_18 = &stack0xffffffb0;
    local_4._0_1_ = 0xe;
    piVar2 = STR_start;
    puVar4 = STR_neighbor;
    puVar5 = STR_aux;
    piVar1 = FUN_00424150(param_1,(int *)&piStack_34);
    local_4._0_1_ = 0x10;
    ScriptQueue::sendBehavior((void *)*piVar1,piVar2,puVar4,puVar5);
    local_4._0_1_ = 1;
    if (piStack_34 != (int *)0x0) {
      (**(code **)(*piStack_34 + 4))();
    }
    piStack_34 = (int *)0x0;
    piVar2 = FUN_00413f70((int *)&piStack_1c,L"tut_watch");
    local_10 = &stack0xffffffb4;
    local_4._0_1_ = 0x11;
    FUN_0047b150(param_1,(undefined4 *)*piVar2);
    if (piStack_1c != (int *)0x0) {
      (**(code **)(*piStack_1c + 4))();
    }
    uVar6 = 0xc;
  }
  uVar3 = TutorialState::advanceSavingPrevious(this,uVar6);
switchD_00459552_caseD_3:
  return uVar3 & 0xffffff00;
}

// ===== 0x459a90  Level_Tutorial3_Neighbor::acceptAlarmTrigger  (124 байт)  [medium: Level_Tutorial3.cpp:388. AL = 0 только для STR_alarm при 0x459160(this) != 0 по младшему байту; иначе AL = 1; класс по окружению]
uint __thiscall Level_Tutorial3_Neighbor::acceptAlarmTrigger(void *this,undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  bool bVar1;
  undefined3 extraout_var;
  uint uVar2;
  
  bVar1 = wstring_equals(param_3,STR_alarm);
  uVar2 = CONCAT31(extraout_var,bVar1);
  if (bVar1) {
    uVar2 = AlarmState::isActiveTutorial3((int)this);
    if ((char)uVar2 != '\0') {
      return uVar2 & 0xffffff00;
    }
  }
  return CONCAT31((int3)(uVar2 >> 8),1);
}

// ===== 0x459b10  Level_Tutorial3_Neighbor::run  (646 байт)  [high: слот 2 vtable = run]
uint __thiscall Level_Tutorial3_Neighbor::run(void *this,int *param_1,void *param_2)

{
  uint uVar1;
  int *piVar2;
  int *piVar3;
  undefined4 *puVar4;
  int iVar5;
  char cVar6;
  undefined4 uVar7;
  undefined4 *puVar8;
  int *piStack_20;
  int *local_1c;
  undefined1 *local_18;
  undefined1 *local_14;
  undefined1 *local_10;
  
  uVar1 = *(int *)((int)this + 0xc) - 2;
  switch(uVar1) {
  case 0:
    if (*(char *)((int)this + 0x15) == '\0') {
      local_1c = (int *)&stack0xffffffc8;
      (**(code **)(*param_1 + 0x40))();
    }
    local_18 = &stack0xffffffc4;
    World::postNeighborIcon(param_1,STR_noise,(int *)0x0,(int *)0x0);
    local_18 = &stack0xffffffc8;
    (**(code **)(*param_1 + 0x20))();
    cVar6 = '\0';
    local_18 = &stack0xffffffc8;
    *(undefined4 *)((int)param_2 + 0x38) = 2;
    local_14 = &stack0xffffffc4;
    local_4._0_1_ = 2;
    piVar2 = makeWalkToRoomJob((int *)&piStack_20);
    local_14 = &stack0xffffffc4;
    local_4._0_1_ = 4;
    Actor::queueJob(param_2,(int *)*piVar2,param_1,cVar6);
    if (piStack_20 != (int *)0x0) {
      (**(code **)(*piStack_20 + 4))();
    }
    uVar7 = *(undefined4 *)((int)this + 0xc);
    iVar5 = 3;
    break;
  case 1:
    local_14 = &stack0xffffffc4;
    FUN_0047a690(param_1,param_2);
    uVar7 = 4;
    iVar5 = 4;
    break;
  case 2:
    if (*(char *)((int)this + 0x15) == '\0') {
      local_14 = &stack0xffffffc8;
      (**(code **)(*param_1 + 0x40))();
    }
    uVar7 = 5;
    *(undefined1 *)((int)this + 0x15) = 1;
    iVar5 = 5;
    break;
  case 3:
    local_14 = &stack0xffffffc4;
    World::postNeighborIcon(param_1,STR_sign1,(int *)0x0,(int *)0x0);
    local_14 = &stack0xffffffc0;
    FUN_00479da0(param_1,param_2);
    uVar7 = *(undefined4 *)((int)this + 0xc);
    iVar5 = 6;
    break;
  case 4:
    local_14 = &stack0xffffffcc;
    local_18 = &stack0xffffffc8;
    local_10 = &stack0xffffffc4;
    local_4._0_1_ = 7;
    local_4._1_3_ = 0;
    piVar2 = STR_target;
    puVar4 = STR_HAL;
    puVar8 = STR_neighbor;
    piVar3 = FUN_00424150(param_1,(int *)&local_1c);
    local_4._0_1_ = 9;
    ScriptQueue::sendBehavior((void *)*piVar3,piVar2,puVar4,puVar8);
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
    uVar7 = *(undefined4 *)((int)this + 0xc);
    iVar5 = 1;
    break;
  case 5:
    local_10 = &stack0xffffffc4;
    World::postNeighborIcon(param_1,STR_sign2,(int *)0x0,(int *)0x0);
    local_10 = &stack0xffffffc0;
    FUN_00479da0(param_1,param_2);
    uVar7 = *(undefined4 *)((int)this + 0xc);
    iVar5 = 8;
    break;
  default:
    goto switchD_00459b46_default;
  }
  uVar1 = ScriptState::setStateAndResume(this,iVar5,uVar7);
switchD_00459b46_default:
  return uVar1 & 0xffffff00;
}

// ===== 0x459db0  FUN_00459db0  (136 байт)
undefined4 * __thiscall FUN_00459db0(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0xc);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00479a60(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004e2a70;
    this_00[2] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x459e40  FUN_00459e40  (107 байт)
undefined4 * __thiscall FUN_00459e40(void *this,int *param_1)

{
  void *this_00;
  undefined4 *puVar1;
  
  this_00 = operator_new(0xc);
  if (this_00 == (void *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1 = FUN_004591d0(this_00,param_1);
  }
  *(undefined4 **)this = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return this;
}

// ===== 0x459eb0  onBehavior_459eb0  (901 байт)  [medium: сравнивает: alarm, start, marbles]
void __thiscall onBehavior_459eb0(void *this,int param_1,void *param_2,undefined4 *param_3)

{
  bool bVar1;
  int iVar2;
  int *piVar3;
  undefined4 *puVar4;
  void *this_00;
  int *piVar5;
  undefined4 uStack_48;
  char cVar6;
  int *local_20;
  int *local_1c;
  int *local_18;
  int *local_14;
  undefined1 *puStack_10;
  
  piVar5 = (int *)0x0;
  local_1c = (int *)0x0;
  local_20 = (int *)0x0;
  *(undefined4 *)((int)this + 0xc) = *(undefined4 *)((int)this + 0x10);
  local_14 = (int *)&stack0xffffffc8;
  uStack_3 = 0;
  bVar1 = wstring_equals(param_3,STR_alarm);
  if (bVar1) {
    iVar2 = AlarmState::isActiveTutorial3((int)this);
    if ((char)iVar2 == '\0') {
      ScriptState::setStateAndResume(this_00,2,2);
    }
  }
  else {
    local_14 = (int *)&stack0xffffffc8;
    bVar1 = wstring_equals(param_3,STR_start);
    if (bVar1) {
      ScriptState::setStateAndResume(this,7,*(undefined4 *)((int)this + 0xc));
    }
    else {
      local_14 = (int *)&stack0xffffffc8;
      bVar1 = wstring_equals(param_3,STR_marbles);
      if (bVar1) {
        piVar5 = makeSequenceJob((int *)&local_18);
        RefSlot::assignRetaining(&local_1c,piVar5);
        if (local_18 != (int *)0x0) {
          (**(code **)(*local_18 + 4))();
        }
        piVar3 = makeFunctionCallbackJob((int *)&local_18,FUN_0047b350);
        piVar5 = local_1c;
        local_14 = (int *)&stack0xffffffcc;
        SequenceJob::append(local_1c,(int *)*piVar3);
        if (local_18 != (int *)0x0) {
          (**(code **)(*local_18 + 4))();
        }
        piVar3 = FUN_00413f70((int *)&local_14,L"tut_laugh");
        piVar3 = FUN_00459db0(&local_18,piVar3);
        RefSlot::assignRetaining(&local_20,piVar3);
        if (local_18 != (int *)0x0) {
          (**(code **)(*local_18 + 4))();
        }
        local_18 = (int *)0x0;
        if (local_14 != (int *)0x0) {
          (**(code **)(*local_14 + 4))();
        }
        local_14 = (int *)&stack0xffffffcc;
        piVar3 = makeCallbackJob((int *)&local_14);
        local_18 = (int *)&stack0xffffffcc;
        SequenceJob::append(piVar5,(int *)*piVar3);
        if (local_14 != (int *)0x0) {
          (**(code **)(*local_14 + 4))();
        }
        local_14 = (int *)&stack0xffffffcc;
        iVar2 = getActorMotionClass(param_2);
        local_14 = (int *)&stack0xffffffc4;
        if (iVar2 == 1) {
          local_18 = (int *)&stack0xffffffc0;
          uStack_48 = 0x45a0d9;
          local_14 = (int *)&stack0xffffffc4;
          puVar4 = makeUseJob(&local_14,STR_neighbor,STR_slip1);
        }
        else {
          local_18 = (int *)&stack0xffffffc0;
          uStack_48 = 0x45a101;
          puVar4 = makeUseJob(&local_14,STR_neighbor,STR_slip3);
        }
        local_18 = (int *)&stack0xffffffcc;
        SequenceJob::append(piVar5,(int *)*puVar4);
        if (local_14 != (int *)0x0) {
          (**(code **)(*local_14 + 4))();
        }
        piVar3 = FUN_00459e40(&local_14,(int *)&DAT_4e2a0c);
        RefSlot::assignRetaining(&local_20,piVar3);
        if (local_14 != (int *)0x0) {
          (**(code **)(*local_14 + 4))();
        }
        local_14 = (int *)&stack0xffffffcc;
        piVar3 = makeCallbackJob((int *)&local_14);
        local_18 = (int *)&stack0xffffffcc;
        SequenceJob::append(piVar5,(int *)*piVar3);
        if (local_14 != (int *)0x0) {
          (**(code **)(*local_14 + 4))();
        }
        cVar6 = '\0';
        local_18 = (int *)&stack0xffffffc8;
        puStack_10 = (undefined1 *)&uStack_48;
        uStack_48 = STR_marbles;
        piVar3 = makeTrickReactionJobWithSequence((int *)&local_14);
        puStack_10 = &stack0xffffffc4;
        Actor::queueJob(param_2,(int *)*piVar3,param_1,cVar6);
        if (local_14 != (int *)0x0) {
          (**(code **)(*local_14 + 4))();
        }
      }
    }
  }
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,3);
  if (piVar5 != (int *)0x0) {
    (**(code **)(*piVar5 + 4))();
  }
  return;
}

// ===== 0x45a240  create_Level_Tutorial3_HAL  (155 байт)  [high: создатель класса из LevelFactory::createLevel]
undefined4 * __cdecl create_Level_Tutorial3_HAL(undefined4 *param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(0x20);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    Level_Tutorial3_HAL::initFields(piVar1);
    *piVar1 = (int)&PTR_FUN_004e2a40;
    piVar1[7] = 0;
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  *param_1 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return param_1;
}

// ===== 0x45a2e0  create_Level_Tutorial3_Neighbor  (155 байт)  [high: создатель класса из LevelFactory::createLevel]
undefined4 * __cdecl create_Level_Tutorial3_Neighbor(undefined4 *param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(0x1c);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    Level_Tutorial3_Neighbor::initFields(piVar1);
    *piVar1 = (int)&PTR_FUN_004e2a58;
    piVar1[6] = 0;
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  *param_1 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return param_1;
}

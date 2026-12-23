// Скрипты уровня; создатели: DIY, DIY aux
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x450b40–0x454460, функций: 15.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x450b40  GameLogicLog::write_CreateGLObjMsg_2  (2698 байт)  [high: пишет XML-сообщение CreateGLObjMsg]
void __thiscall GameLogicLog::write_CreateGLObjMsg_2(void *this,undefined4 *param_1,int *param_2)

{
  bool bVar1;
  int *piVar2;
  int iVar3;
  int *unaff_EBP;
  int *piStack_14;
  
  bVar1 = FUN_00413840(param_1,(ushort *)L"level");
  if (bVar1) {
    piVar2 = (int *)(**(code **)(*param_2 + 0x14))();
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    if (*(int **)((int)this + 0x18) != (int *)0x0) {
      (**(code **)(**(int **)((int)this + 0x18) + 4))();
    }
    *(int *)((int)this + 0x18) = *piVar2;
    if (unaff_EBP != (int *)0x0) {
      (**(code **)(*unaff_EBP + 4))();
    }
    (**(code **)(*param_2 + 0x14))(&stack0xffffffe4);
    local_4._0_1_ = 3;
    if (piStack_14 != (int *)0x0) {
      iVar3 = FUN_004139f0(piStack_14);
      *(int *)((int)this + 0x1c) = iVar3;
    }
    if (piStack_14 != (int *)0x0) {
      (**(code **)(*piStack_14 + 4))();
      return;
    }
  }
  else {
    bVar1 = FUN_00413840(param_1,(ushort *)L"time");
    if (bVar1) {
      FUN_004509e0(this,param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"CreateGLObjMsg");
    if (bVar1) {
      FUN_0044d0e0(param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"AddObjectMsg");
    if (bVar1) {
      GameLogicXml::read_AddObjectMsg(param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"CreateRoomMsg");
    if (bVar1) {
      GameLogicXml::read_CreateRoomMsg(param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"BeginRoomMsg");
    if (bVar1) {
      GameLogicXml::read_BeginRoomMsg(this,param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"EndRoomMsg");
    if (bVar1) {
      GameLogicXml::read_EndRoomMsg((int)this);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"SetPosMsg");
    if (bVar1) {
      GameLogicXml::read_SetPosMsg(this,param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"AddNeighborMsg");
    if (bVar1) {
      GameLogicXml::read_AddNeighborMsg(param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"AddHotSpotMsg");
    if (bVar1) {
      GameLogicXml::read_AddHotSpotMsg(param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"EndGLObjMsg");
    if (bVar1) {
      FUN_0044dc70((int)this);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"SetSpeedMsg");
    if (bVar1) {
      GameLogicXml::read_SetSpeedMsg(param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"AddActionMsg");
    if (bVar1) {
      GameLogicXml::read_AddActionMsg(param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"ChangeActorMsg");
    if (bVar1) {
      FUN_0044e240((int)this);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"AddContentMsg");
    if (bVar1) {
      FUN_0044e2f0(param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"SetFlagMsg");
    if (bVar1) {
      GameLogicXml::read_SetFlagMsg(param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"CreateInvObjMsg");
    if (bVar1) {
      FUN_0044e5a0(this,param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"EndInvObjMsg");
    if (bVar1) {
      FUN_0044e6a0((int)this);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"AddInvObjImgMsg");
    if (bVar1) {
      FUN_0044e750(param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"CreateCombinationMsg");
    if (bVar1) {
      GameLogicXml::read_CreateCombinationMsg(param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"AddIngredientMsg");
    if (bVar1) {
      GameLogicXml::read_AddIngredientMsg(param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"EndCombinationMsg");
    if (bVar1) {
      FUN_0044ecb0((int)this);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"CombineMsg");
    if (bVar1) {
      GameLogicXml::read_CombineMsg(param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"ChangeMoveTypeMsg");
    if (bVar1) {
      GameLogicXml::read_ChangeMoveTypeMsg(this,param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"AddObjectTriggerMsg");
    if (bVar1) {
      GameLogicXml::read_AddObjectTriggerMsg(param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"AddNoiseTriggerMsg");
    if (bVar1) {
      GameLogicXml::read_AddNoiseTriggerMsg(param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"SetStdActionMsg");
    if (bVar1) {
      FUN_0044f0d0(this,param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"SetLevelSizeMsg");
    if (bVar1) {
      GameLogicXml::read_SetLevelSizeMsg(param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"SetAnimMsg");
    if (bVar1) {
      GameLogicXml::read_SetAnimMsg(param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"StopJobMsg");
    if (bVar1) {
      FUN_0044f480((int)this);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"PauseActorMsg");
    if (bVar1) {
      GameLogicXml::read_PauseActorMsg(this,param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"AddIconMsg");
    if (bVar1) {
      FUN_0044f630(param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"GameOverAnimMsg");
    if (bVar1) {
      GameLogicXml::read_GameOverAnimMsg(this,param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"StartLevelMsg");
    if (bVar1) {
      FUN_0044f8a0((int)this);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"ActivateAnimMsg");
    if (bVar1) {
      GameLogicXml::read_ActivateAnimMsg(param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"GoToPosMsg");
    if (bVar1) {
      GameLogicXml::read_GoToPosMsg(param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"UseObjectMsg");
    if (bVar1) {
      FUN_0044f950(param_2);
      return;
    }
    bVar1 = FUN_00413840(param_1,(ushort *)L"LookAtObjectMsg");
    if (bVar1) {
      FUN_0044fb00(param_2);
    }
  }
  return;
}

// ===== 0x4515d0  AlarmState::isActiveDIY  (24 байт)  [high: Level_DIY.cpp:230. AL = (+0x0c в 22..24); проверки STR_alarm в 0x4516a0/0x451880]
int __fastcall AlarmState::isActiveDIY(int param_1)

{
  int iVar1;
  uint3 uVar2;
  
  iVar1 = *(int *)(param_1 + 0xc);
  uVar2 = (uint3)((uint)iVar1 >> 8);
  if (((iVar1 != 0x16) && (iVar1 != 0x17)) && (iVar1 != 0x18)) {
    return (uint)uVar2 << 8;
  }
  return CONCAT31(uVar2,1);
}

// ===== 0x4515f0  Level_DIY_Aux::initFields  (28 байт)  [high: Level_DIY.cpp:245. 0x4543c0 create_Level_DIY_Aux: new(0x14) → инициализация с PTR_LAB_004e1ba0 → PTR_FUN_004e1bb8]
void __fastcall Level_DIY_Aux::initFields(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[2] = 1;
  *param_1 = &PTR_LAB_004e1ba0;
  *(undefined1 *)(param_1 + 3) = 0;
  *(undefined1 *)((int)param_1 + 0xd) = 1;
  return;
}

// ===== 0x451610  FUN_00451610  (91 байт)
void __fastcall FUN_00451610(int param_1)

{
  
  if (*(int **)(param_1 + 8) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 8) + 4))();
  }
  *(undefined4 *)(param_1 + 8) = 0;
  if (*(int **)(param_1 + 4) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 4) + 4))();
  }
  *(undefined4 *)(param_1 + 4) = 0;
  return;
}

// ===== 0x451670  Level_DIY::initFields  (36 байт)  [high: Level_DIY.cpp:273. 0x454460 create_Level_DIY: new(0x24) → инициализация с PTR_LAB_004e1bf4 → PTR_FUN_004e1c3c]
void __fastcall Level_DIY::initFields(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[2] = 1;
  *param_1 = &PTR_LAB_004e1bf4;
  param_1[6] = 0;
  param_1[3] = 0;
  param_1[5] = 0;
  param_1[4] = 0;
  *(undefined1 *)(param_1 + 7) = 0;
  return;
}

// ===== 0x4516a0  Level_DIY::handleTrigger  (479 байт)  [medium: Level_DIY.cpp:288. 0x47b930 → STR_alarm → 0x4515d0 → 0x45c600(22/22); группа DIY по состояниям и адресам; строка ошибки указывает Fitness]
void __thiscall
Level_DIY::handleTrigger(void *this,void *param_1,void *param_2,undefined4 *param_3,int *param_4,int *param_5)

{
  bool bVar1;
  int *piVar2;
  int *piVar3;
  undefined4 uVar4;
  int iVar5;
  void *this_00;
  int *local_24;
  int *local_20;
  int *piStack_1c;
  int *local_18;
  undefined4 local_14;
  undefined4 local_10;
  
  local_14 = 0;
  local_10 = 0;
  local_20 = (int *)0x0;
  if (((uint)param_5 & 0x100) == 0) {
    local_18 = (int *)&stack0xffffffc8;
    local_4._0_1_ = 7;
    local_4._1_3_ = 0;
    piVar3 = param_4;
    piVar2 = FUN_00418130(param_1,(int *)&local_24);
    local_4._0_1_ = 9;
    Level::findGLObject((void *)*piVar2,&param_5,piVar3);
    local_4._0_1_ = 0xb;
    if (local_24 != (int *)0x0) {
      (**(code **)(*local_24 + 4))();
    }
    local_24 = (int *)0x0;
    FUN_00422c40(param_5 != (int *)0x0,"Level_Fitness::handleTrigger : Object not found");
    piVar3 = GLObject::getRoom(param_5,(int *)&local_18);
    local_4._0_1_ = 0xc;
    piVar3 = FUN_00418130((void *)*piVar3,(int *)&piStack_1c);
    local_4._0_1_ = 0xd;
    if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar3)();
    }
    piVar3 = (int *)*piVar3;
    local_4._0_1_ = 0xc;
    local_20 = piVar3;
    if (piStack_1c != (int *)0x0) {
      (**(code **)(*piStack_1c + 4))();
    }
    piStack_1c = (int *)0x0;
    local_4._0_1_ = 0xb;
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
    if (param_5 != (int *)0x0) {
      (**(code **)(*param_5 + 4))();
    }
  }
  else {
    if (param_4 != (int *)0x0) {
      (**(code **)*param_4)();
    }
    local_20 = param_4;
    piVar3 = param_4;
  }
  *(undefined4 *)((int)this + 0xc) = *(undefined4 *)((int)this + 0x10);
  param_5 = (int *)&stack0xffffffbc;
  uVar4 = onBehavior_47b930(param_1,param_2,param_3,param_4);
  if ((char)uVar4 == '\0') {
    param_5 = (int *)&stack0xffffffc4;
    bVar1 = wstring_equals(param_3,STR_alarm);
    if (bVar1) {
      if (piVar3 != (int *)0x0) {
        (**(code **)*piVar3)();
      }
      if (*(int **)((int)this + 0x18) != (int *)0x0) {
        (**(code **)(**(int **)((int)this + 0x18) + 4))();
      }
      *(int **)((int)this + 0x18) = piVar3;
      iVar5 = AlarmState::isActiveDIY((int)this);
      if ((char)iVar5 == '\0') {
        ScriptState::setStateResumeAndAux(this_00,0x16,0x16,*(undefined4 *)((int)this + 0x14));
      }
    }
  }
  if (piVar3 != (int *)0x0) {
    (**(code **)(*piVar3 + 4))();
  }
  return;
}

// ===== 0x451880  Level_DIY::acceptAlarmTrigger  (124 байт)  [medium: Level_DIY.cpp:378. AL = 0 только для STR_alarm при 0x4515d0(this) != 0 по младшему байту; иначе AL = 1; класс по окружению]
uint __thiscall Level_DIY::acceptAlarmTrigger(void *this,undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  bool bVar1;
  undefined3 extraout_var;
  uint uVar2;
  
  bVar1 = wstring_equals(param_3,STR_alarm);
  uVar2 = CONCAT31(extraout_var,bVar1);
  if (bVar1) {
    uVar2 = AlarmState::isActiveDIY((int)this);
    if ((char)uVar2 != '\0') {
      return uVar2 & 0xffffff00;
    }
  }
  return CONCAT31((int3)(uVar2 >> 8),1);
}

// ===== 0x451900  onBehavior_451900  (466 байт)  [medium: сравнивает: heater_on, heater_off, water_on, water_off, change_outlet, made_electrotrap]
void __thiscall onBehavior_451900(void *this,void *param_1,undefined4 param_2,undefined4 *param_3)

{
  bool bVar1;
  
  bVar1 = wstring_equals(param_3,STR_heater_on);
  if (bVar1) {
    *(undefined1 *)((int)this + 0xc) = 1;
    return;
  }
  bVar1 = wstring_equals(param_3,STR_heater_off);
  if (bVar1) {
    *(undefined1 *)((int)this + 0xc) = 0;
    return;
  }
  bVar1 = wstring_equals(param_3,STR_water_on);
  if (bVar1) {
    *(undefined1 *)((int)this + 0xd) = 1;
    return;
  }
  bVar1 = wstring_equals(param_3,STR_water_off);
  if (bVar1) {
    *(undefined1 *)((int)this + 0xd) = 0;
    return;
  }
  bVar1 = wstring_equals(param_3,STR_change_outlet);
  if (bVar1) {
    World::removeObject(param_1,STR_bas_outlet_no_water);
    World::placeObjectInRoom(param_1,STR_bas_outlet,STR_bas);
    return;
  }
  bVar1 = wstring_equals(param_3,STR_made_electrotrap);
  if (bVar1) {
    World::removeObject(param_1,STR_bas_water);
  }
  return;
}

// ===== 0x451ae0  Level_DIY_Aux::run  (757 байт)  [high: слот 2 vtable = run]
uint __thiscall Level_DIY_Aux::run(void *this,void *param_1)

{
  bool bVar1;
  char cVar2;
  int *piVar3;
  undefined4 *puVar4;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  uint uVar5;
  int *piVar6;
  int *local_24;
  int *local_20;
  int *local_1c;
  int *local_18;
  undefined1 *local_14;
  undefined1 *local_10;
  
  local_18 = (int *)&stack0xffffffc4;
  FUN_0047a0b0((int *)&local_20,param_1,STR_kit_heater);
  local_18 = (int *)&stack0xffffffc8;
  local_4._0_1_ = 2;
  bVar1 = wstring_equals(local_20,STR_kit_heater_hot);
  if (bVar1 != (bool)*(char *)((int)this + 0xc)) {
    local_14 = &stack0xffffffcc;
    local_10 = &stack0xffffffc8;
    local_4._0_1_ = 4;
    puVar4 = STR_neighbor;
    piVar6 = local_20;
    piVar3 = FUN_00418130(param_1,(int *)&local_18);
    local_4._0_1_ = 6;
    puVar4 = Level::findGLObject((void *)*piVar3,&local_1c,puVar4);
    local_10 = &stack0xffffffc4;
    local_4._0_1_ = 9;
    cVar2 = isActorAtObject(param_1,(void *)*puVar4,piVar6);
    local_4._0_1_ = 8;
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
    local_1c = (int *)0x0;
    local_4._0_1_ = 2;
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
    if (cVar2 == '\0') {
      local_10 = &stack0xffffffcc;
      World::removeObject(param_1,local_20);
      puVar4 = &STR_kit_heater_hot;
      if (*(char *)((int)this + 0xc) == '\0') {
        puVar4 = &STR_kit_heater;
      }
      local_10 = &stack0xffffffc4;
      World::placeObjectInRoom(param_1,(undefined4 *)*puVar4,STR_kit);
    }
  }
  local_10 = &stack0xffffffc4;
  FUN_0047a0b0((int *)&local_24,param_1,STR_toi_basin);
  local_10 = &stack0xffffffc8;
  local_4._0_1_ = 10;
  bVar1 = wstring_equals(local_24,STR_toi_basin_flooded);
  uVar5 = CONCAT31(extraout_var,bVar1);
  if (bVar1 != (bool)*(char *)((int)this + 0xd)) {
    local_10 = &stack0xffffffcc;
    local_14 = &stack0xffffffc8;
    local_4._0_1_ = 0xc;
    puVar4 = STR_neighbor;
    piVar6 = local_24;
    piVar3 = FUN_00418130(param_1,(int *)&local_18);
    local_4._0_1_ = 0xe;
    puVar4 = Level::findGLObject((void *)*piVar3,&local_1c,puVar4);
    local_10 = &stack0xffffffc4;
    local_4._0_1_ = 0x11;
    cVar2 = isActorAtObject(param_1,(void *)*puVar4,piVar6);
    uVar5 = CONCAT31(extraout_var_00,cVar2);
    local_4._0_1_ = 0x10;
    if (local_1c != (int *)0x0) {
      uVar5 = (**(code **)(*local_1c + 4))();
    }
    local_1c = (int *)0x0;
    local_4._0_1_ = 10;
    if (local_18 != (int *)0x0) {
      uVar5 = (**(code **)(*local_18 + 4))();
    }
    if (cVar2 == '\0') {
      local_10 = &stack0xffffffcc;
      World::removeObject(param_1,local_24);
      puVar4 = &STR_toi_basin_flooded;
      if (*(char *)((int)this + 0xd) == '\0') {
        puVar4 = &STR_toi_basin;
      }
      local_10 = &stack0xffffffc4;
      uVar5 = World::placeObjectInRoom(param_1,(undefined4 *)*puVar4,STR_toi);
    }
  }
  local_4._0_1_ = 2;
  if (local_24 != (int *)0x0) {
    uVar5 = (**(code **)(*local_24 + 4))();
  }
  local_24 = (int *)0x0;
  if (local_20 != (int *)0x0) {
    uVar5 = (**(code **)(*local_20 + 4))();
  }
  return uVar5 & 0xffffff00;
}

// ===== 0x451de0  FUN_00451de0  (153 байт)
undefined4 * __thiscall FUN_00451de0(void *this,undefined4 *param_1,undefined4 *param_2)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x14);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    SwitchObjectsJobCallback::init(this_00,(undefined4 *)*param_1,(undefined4 *)*param_2,1);
    *this_00 = &PTR_FUN_004e1bd0;
    this_00[4] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x451e80  FUN_00451e80  (136 байт)
undefined4 * __thiscall FUN_00451e80(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0xc);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00479510(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004e1bdc;
    this_00[2] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x451f10  FUN_00451f10  (153 байт)
undefined4 * __thiscall FUN_00451f10(void *this,undefined4 *param_1,undefined4 *param_2)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x14);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00479420(this_00,(undefined4 *)*param_1,(undefined4 *)*param_2,1);
    *this_00 = &PTR_FUN_004e1be8;
    this_00[4] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x451fb0  Level_DIY::run  (9128 байт)  [high: слот 2 vtable = run]
uint __thiscall Level_DIY::run(void *this,int *param_1,void *param_2)

{
  undefined3 uVar1;
  bool bVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  int *piVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  char cVar10;
  int *local_16c;
  undefined1 *local_168;
  int *local_164;
  int *local_160;
  undefined1 *local_15c;
  char local_155;
  int local_154;
  int local_150;
  int local_14c;
  int local_148;
  int local_144;
  int local_140;
  int local_13c;
  int local_138;
  int local_134;
  int local_130;
  int local_12c;
  int local_128;
  int local_124;
  int local_120;
  int local_11c;
  int local_118;
  int local_114;
  int local_110;
  int local_10c;
  int local_108;
  int local_104;
  int local_100;
  int local_fc;
  int local_f8;
  int local_f4;
  int local_f0;
  int local_ec;
  int local_e8;
  int local_e4;
  int local_e0;
  int local_dc;
  int local_d8;
  int local_d4;
  int local_d0;
  int local_cc;
  int local_c8;
  int local_c4;
  int local_c0;
  int local_bc;
  int local_b8;
  int local_b4;
  int local_b0;
  int local_ac;
  int local_a8;
  int local_a4;
  int local_a0;
  int local_9c;
  int local_98;
  int local_94;
  int local_90;
  int local_8c;
  int local_88;
  int local_84;
  int local_80;
  int local_7c;
  int local_78;
  int local_74;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  
  piVar6 = (int *)0x0;
  local_164 = (int *)0x0;
  local_160 = (int *)0x0;
  uStack_3 = 0;
  uVar1 = uStack_3;
  uStack_3 = 0;
  piVar5 = *(int **)((int)this + 0xc);
  switch(*(int **)((int)this + 0xc)) {
  case (int *)0x0:
  case (int *)0x12:
    local_15c = &stack0xfffffe78;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_chairkit,(int *)0x0,(int *)0x0);
    local_16c = (int *)&stack0xfffffe74;
    FUN_00479da0(param_1,param_2);
    iVar9 = *(int *)((int)this + 0xc);
    iVar7 = 0x12;
    iVar8 = 0x13;
    break;
  case (int *)0x1:
    local_15c = &stack0xfffffe78;
    World::postNeighborIcon(param_1,STR_valve,(int *)0x0,(int *)0x0);
    local_16c = (int *)&stack0xfffffe74;
    FUN_00479da0(param_1,param_2);
    iVar9 = *(int *)((int)this + 0xc);
    iVar7 = 1;
    iVar8 = 2;
    break;
  case (int *)0x2:
    piVar6 = makeSequenceJob(&local_bc);
    RefSlot::assignRetaining(&local_164,piVar6);
    FUN_0044bb80(&local_bc);
    local_16c = (int *)&stack0xfffffe7c;
    bVar2 = isObjectPresent(param_1,STR_bas_valve_on);
    if (bVar2) {
      local_16c = (int *)&stack0xfffffe74;
      puVar4 = makeUseJob(&local_18,STR_bas_valve_on,STR_switch_off);
      piVar6 = local_164;
      local_16c = (int *)&stack0xfffffe80;
      SequenceJob::append(local_164,(int *)*puVar4);
      FUN_0044bb80(&local_18);
      piVar5 = FUN_00451de0(&local_10,&STR_bas_valve_on,&STR_bas_valve_off);
      RefSlot::assignRetaining(&local_160,piVar5);
      FUN_0044bb80(&local_10);
      local_16c = (int *)&stack0xfffffe80;
      piVar5 = makeCallbackJob(&local_14c);
      local_16c = (int *)&stack0xfffffe80;
      _local_4 = CONCAT31(uStack_3,7);
      SequenceJob::append(piVar6,(int *)*piVar5);
      piVar5 = &local_14c;
    }
    else {
      local_16c = (int *)&stack0xfffffe74;
      puVar4 = makeUseJob(&local_ac,STR_neighbor,STR_surprise);
      piVar6 = local_164;
      local_16c = (int *)&stack0xfffffe80;
      _local_4 = CONCAT31(uStack_3,8);
      SequenceJob::append(local_164,(int *)*puVar4);
      piVar5 = &local_ac;
    }
    FUN_0044bb80(piVar5);
    local_16c = (int *)&stack0xfffffe78;
    Actor::queueJob(param_2,piVar6,param_1,'\0');
    iVar9 = *(int *)((int)this + 0xc);
    iVar7 = 1;
    iVar8 = 7;
    break;
  case (int *)0x3:
    local_15c = &stack0xfffffe78;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_basin,(int *)0x0,(int *)0x0);
    local_16c = (int *)&stack0xfffffe74;
    FUN_00479da0(param_1,param_2);
    iVar9 = *(int *)((int)this + 0xc);
    iVar7 = 3;
    iVar8 = 4;
    break;
  case (int *)0x4:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_114);
    RefSlot::assignRetaining(&local_164,piVar6);
    FUN_0044bb80(&local_114);
    local_16c = (int *)&stack0xfffffe78;
    uVar3 = FUN_0047a130(param_1,STR_toi_basin,STR_toi_basin_flooded);
    if ((char)uVar3 == '\0') {
      local_16c = (int *)&stack0xfffffe74;
      puVar4 = makeUseJob(&local_104,STR_toi_basin,STR_repair);
      piVar6 = local_164;
      local_16c = (int *)&stack0xfffffe80;
      SequenceJob::append(local_164,(int *)*puVar4);
      FUN_0044bb80(&local_104);
    }
    else {
      piVar5 = makeFunctionCallbackJob(&local_14,FUN_0047b350);
      piVar6 = local_164;
      local_16c = (int *)&stack0xfffffe80;
      SequenceJob::append(local_164,(int *)*piVar5);
      FUN_0044bb80(&local_14);
      local_16c = (int *)&stack0xfffffe74;
      puVar4 = makeUseJob(&local_10c,STR_toi_basin_flooded,STR_repair);
      local_16c = (int *)&stack0xfffffe80;
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_10c);
      local_16c = (int *)&stack0xfffffe78;
      piVar5 = makeTrickReactionJob(&local_8c);
      local_16c = (int *)&stack0xfffffe80;
      SequenceJob::append(piVar6,(int *)*piVar5);
      FUN_0044bb80(&local_8c);
      *(undefined1 *)((int)this + 0x1c) = 1;
    }
    local_16c = (int *)&stack0xfffffe78;
    Actor::queueJob(param_2,piVar6,param_1,'\0');
    local_16c = (int *)&stack0xfffffe7c;
    bVar2 = isObjectPresent(param_1,STR_bas_valve_fixed);
    iVar7 = 3;
    if (bVar2) {
      iVar8 = 0xb;
      iVar9 = *(int *)((int)this + 0xc);
    }
    else {
      iVar8 = 5;
      iVar9 = *(int *)((int)this + 0xc);
    }
    break;
  case (int *)0x5:
    local_15c = &stack0xfffffe78;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_valve,(int *)0x0,(int *)0x0);
    if (*(char *)((int)this + 0x1c) != '\0') {
      *(undefined4 *)((int)param_2 + 0x38) = 2;
    }
    local_16c = (int *)&stack0xfffffe74;
    FUN_00479da0(param_1,param_2);
    iVar9 = *(int *)((int)this + 0xc);
    iVar7 = 5;
    iVar8 = 6;
    break;
  case (int *)0x6:
    *(undefined4 *)((int)param_2 + 0x38) = 0;
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_4c);
    RefSlot::assignRetaining(&local_164,piVar6);
    FUN_0044bb80(&local_4c);
    if (*(char *)((int)this + 0x1c) == '\0') {
      local_16c = (int *)&stack0xfffffe7c;
      bVar2 = isObjectPresent(param_1,STR_bas_valve_off);
      if (bVar2) {
        local_16c = (int *)&stack0xfffffe74;
        puVar4 = makeUseJob(&local_44,STR_bas_valve_off,STR_switch_on);
        piVar6 = local_164;
        local_16c = (int *)&stack0xfffffe80;
        SequenceJob::append(local_164,(int *)*puVar4);
        FUN_0044bb80(&local_44);
        piVar5 = FUN_00451de0(&local_dc,&STR_bas_valve_off,&STR_bas_valve_on);
        RefSlot::assignRetaining(&local_160,piVar5);
        FUN_0044bb80(&local_dc);
        local_16c = (int *)&stack0xfffffe80;
        piVar5 = makeCallbackJob(&local_74);
        local_16c = (int *)&stack0xfffffe80;
        _local_4 = CONCAT31(uStack_3,0x24);
        SequenceJob::append(piVar6,(int *)*piVar5);
        piVar5 = &local_74;
      }
      else {
        local_16c = (int *)&stack0xfffffe74;
        puVar4 = makeUseJob(&local_d4,STR_neighbor,STR_surprise);
        piVar6 = local_164;
        local_16c = (int *)&stack0xfffffe80;
        _local_4 = CONCAT31(uStack_3,0x25);
        SequenceJob::append(local_164,(int *)*puVar4);
        piVar5 = &local_d4;
      }
    }
    else {
      local_16c = (int *)&stack0xfffffe7c;
      bVar2 = isObjectPresent(param_1,STR_bas_valve_on);
      if (bVar2) {
        local_16c = (int *)&stack0xfffffe74;
        puVar4 = makeUseJob(&local_fc,STR_bas_valve_on,STR_switch_off);
        piVar6 = local_164;
        local_16c = (int *)&stack0xfffffe80;
        SequenceJob::append(local_164,(int *)*puVar4);
        FUN_0044bb80(&local_fc);
        piVar5 = FUN_00451de0(&local_84,&STR_bas_valve_on,&STR_bas_valve_fixed);
        RefSlot::assignRetaining(&local_160,piVar5);
        FUN_0044bb80(&local_84);
        local_16c = (int *)&stack0xfffffe80;
        piVar5 = makeCallbackJob(&local_f4);
        local_16c = (int *)&stack0xfffffe80;
        _local_4 = CONCAT31(uStack_3,0x1d);
        SequenceJob::append(piVar6,(int *)*piVar5);
        piVar5 = &local_f4;
      }
      else {
        local_16c = (int *)&stack0xfffffe74;
        puVar4 = makeUseJob(&local_2c,STR_neighbor,STR_surprise);
        piVar6 = local_164;
        local_16c = (int *)&stack0xfffffe80;
        SequenceJob::append(local_164,(int *)*puVar4);
        FUN_0044bb80(&local_2c);
        local_16c = (int *)&stack0xfffffe74;
        puVar4 = makeUseJob(&local_ec,STR_bas_valve_off,STR_switch_off);
        local_16c = (int *)&stack0xfffffe80;
        SequenceJob::append(piVar6,(int *)*puVar4);
        FUN_0044bb80(&local_ec);
        piVar5 = FUN_00451de0(&local_7c,&STR_bas_valve_off,&STR_bas_valve_fixed);
        RefSlot::assignRetaining(&local_160,piVar5);
        FUN_0044bb80(&local_7c);
        local_16c = (int *)&stack0xfffffe80;
        piVar5 = makeCallbackJob(&local_e4);
        local_16c = (int *)&stack0xfffffe80;
        _local_4 = CONCAT31(uStack_3,0x21);
        SequenceJob::append(piVar6,(int *)*piVar5);
        piVar5 = &local_e4;
      }
    }
    FUN_0044bb80(piVar5);
    local_16c = (int *)&stack0xfffffe78;
    Actor::queueJob(param_2,piVar6,param_1,'\0');
    iVar9 = *(int *)((int)this + 0xc);
    iVar7 = 5;
    iVar8 = 0xb;
    break;
  case (int *)0x7:
    local_15c = &stack0xfffffe78;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_heater,(int *)0x0,(int *)0x0);
    local_16c = (int *)&stack0xfffffe74;
    FUN_00479da0(param_1,param_2);
    iVar9 = *(int *)((int)this + 0xc);
    iVar7 = 7;
    iVar8 = 8;
    break;
  case (int *)0x8:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_144);
    RefSlot::assignRetaining(&local_164,piVar6);
    FUN_0044bb80(&local_144);
    local_16c = (int *)&stack0xfffffe78;
    uVar3 = FUN_0047a130(param_1,STR_kit_heater,STR_kit_heater_hot);
    if ((char)uVar3 == '\0') {
      local_16c = (int *)&stack0xfffffe70;
      FUN_00479c70(param_1,param_2,STR_kit_heater,STR_vent);
      piVar5 = (int *)ScriptState::setStateResumeAndAux(this,3,*(undefined4 *)((int)this + 0xc),7);
      piVar6 = local_164;
      uVar1 = uStack_3;
      goto switchD_00451ffa_default;
    }
    piVar5 = makeFunctionCallbackJob(&local_5c,FUN_0047b350);
    piVar6 = local_164;
    local_16c = (int *)&stack0xfffffe80;
    SequenceJob::append(local_164,(int *)*piVar5);
    FUN_0044bb80(&local_5c);
    local_16c = (int *)&stack0xfffffe74;
    puVar4 = makeUseJob(&local_13c,STR_kit_heater_hot,STR_vent);
    local_16c = (int *)&stack0xfffffe80;
    SequenceJob::append(piVar6,(int *)*puVar4);
    FUN_0044bb80(&local_13c);
    local_16c = (int *)&stack0xfffffe78;
    piVar5 = makeTrickReactionJob(&local_a4);
    local_16c = (int *)&stack0xfffffe80;
    SequenceJob::append(piVar6,(int *)*piVar5);
    FUN_0044bb80(&local_a4);
    local_16c = (int *)&stack0xfffffe78;
    Actor::queueJob(param_2,piVar6,param_1,'\0');
    iVar9 = *(int *)((int)this + 0xc);
    iVar7 = 7;
    iVar8 = 9;
    break;
  case (int *)0x9:
    local_15c = &stack0xfffffe78;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_heat_valve,(int *)0x0,(int *)0x0);
    *(undefined4 *)((int)param_2 + 0x38) = 2;
    local_16c = (int *)&stack0xfffffe74;
    FUN_00479da0(param_1,param_2);
    iVar9 = *(int *)((int)this + 0xc);
    iVar7 = 9;
    iVar8 = 10;
    break;
  case (int *)0xa:
    *(undefined4 *)((int)param_2 + 0x38) = 0;
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_134);
    RefSlot::assignRetaining(&local_164,piVar6);
    FUN_0044bb80(&local_134);
    local_16c = (int *)&stack0xfffffe7c;
    bVar2 = isObjectPresent(param_1,STR_bas_heatvalve_on);
    if (bVar2) {
      local_16c = (int *)&stack0xfffffe74;
      puVar4 = makeUseJob(&local_34,STR_bas_heatvalve_on,STR_switch_off);
      piVar6 = local_164;
      local_16c = (int *)&stack0xfffffe80;
      SequenceJob::append(local_164,(int *)*puVar4);
      FUN_0044bb80(&local_34);
      piVar5 = FUN_00451de0(&local_12c,&STR_bas_heatvalve_on,&STR_bas_heatvalve_fixed);
      RefSlot::assignRetaining(&local_160,piVar5);
      FUN_0044bb80(&local_12c);
      local_16c = (int *)&stack0xfffffe80;
      piVar5 = makeCallbackJob(&local_9c);
      local_16c = (int *)&stack0xfffffe80;
      _local_4 = CONCAT31(uStack_3,0x10);
      SequenceJob::append(piVar6,(int *)*piVar5);
      piVar5 = &local_9c;
    }
    else {
      local_16c = (int *)&stack0xfffffe74;
      puVar4 = makeUseJob(&local_124,STR_neighbor,STR_surprise);
      piVar6 = local_164;
      local_16c = (int *)&stack0xfffffe80;
      SequenceJob::append(local_164,(int *)*puVar4);
      FUN_0044bb80(&local_124);
      local_16c = (int *)&stack0xfffffe74;
      puVar4 = makeUseJob(&local_54,STR_bas_heatvalve_off,STR_switch_off);
      local_16c = (int *)&stack0xfffffe80;
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_54);
      piVar5 = FUN_00451de0(&local_11c,&STR_bas_heatvalve_off,&STR_bas_heatvalve_fixed);
      RefSlot::assignRetaining(&local_160,piVar5);
      FUN_0044bb80(&local_11c);
      local_16c = (int *)&stack0xfffffe80;
      piVar5 = makeCallbackJob(&local_94);
      local_16c = (int *)&stack0xfffffe80;
      _local_4 = CONCAT31(uStack_3,0x14);
      SequenceJob::append(piVar6,(int *)*piVar5);
      piVar5 = &local_94;
    }
    FUN_0044bb80(piVar5);
    local_16c = (int *)&stack0xfffffe78;
    Actor::queueJob(param_2,piVar6,param_1,'\0');
    iVar9 = *(int *)((int)this + 0xc);
    iVar7 = 9;
    iVar8 = 3;
    break;
  case (int *)0xb:
    local_15c = &stack0xfffffe78;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_fuse,(int *)0x0,(int *)0x0);
    local_16c = (int *)&stack0xfffffe74;
    FUN_00479da0(param_1,param_2);
    iVar9 = *(int *)((int)this + 0xc);
    iVar7 = 0xb;
    iVar8 = 0xc;
    break;
  case (int *)0xc:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_1c);
    RefSlot::assignRetaining(&local_164,piVar6);
    FUN_0044bb80(&local_1c);
    local_16c = (int *)&stack0xfffffe7c;
    bVar2 = isObjectPresent(param_1,STR_anc_fuse);
    if (bVar2) {
      local_16c = (int *)&stack0xfffffe74;
      puVar4 = makeUseJob(&local_cc,STR_anc_fuse,STR_get_fuse);
      piVar6 = local_164;
      local_16c = (int *)&stack0xfffffe80;
      SequenceJob::append(local_164,(int *)*puVar4);
      FUN_0044bb80(&local_cc);
      piVar5 = FUN_00451de0(&local_6c,&STR_anc_fuse,&STR_anc_no_fuse);
      RefSlot::assignRetaining(&local_160,piVar5);
      FUN_0044bb80(&local_6c);
      local_16c = (int *)&stack0xfffffe80;
      piVar5 = makeCallbackJob(&local_c4);
      local_16c = (int *)&stack0xfffffe80;
      _local_4 = CONCAT31(uStack_3,0x29);
      SequenceJob::append(piVar6,(int *)*piVar5);
      piVar5 = &local_c4;
    }
    else {
      local_16c = (int *)&stack0xfffffe74;
      puVar4 = makeUseJob(&local_3c,STR_neighbor,STR_surprise);
      piVar6 = local_164;
      local_16c = (int *)&stack0xfffffe80;
      _local_4 = CONCAT31(uStack_3,0x2a);
      SequenceJob::append(local_164,(int *)*puVar4);
      piVar5 = &local_3c;
    }
    FUN_0044bb80(piVar5);
    local_16c = (int *)&stack0xfffffe78;
    Actor::queueJob(param_2,piVar6,param_1,'\0');
    iVar9 = *(int *)((int)this + 0xc);
    iVar7 = 0xb;
    iVar8 = 0xd;
    break;
  case (int *)0xd:
    local_15c = &stack0xfffffe78;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_ladder,(int *)0x0,(int *)0x0);
    local_16c = (int *)&stack0xfffffe70;
    FUN_00479f10(param_1,param_2);
    iVar9 = *(int *)((int)this + 0xc);
    iVar7 = 0xd;
    iVar8 = 0xe;
    break;
  case (int *)0xe:
    local_15c = &stack0xfffffe80;
    local_16c = (int *)&stack0xfffffe78;
    uStack_3 = uVar1;
    uVar3 = FUN_0047a130(param_1,STR_wor_ladder,STR_wor_ladder_cut);
    if ((char)uVar3 != '\0') {
      piVar6 = makeSequenceJob(&local_154);
      RefSlot::assignRetaining(&local_164,piVar6);
      FUN_0044bb80(&local_154);
      piVar5 = makeFunctionCallbackJob(&local_64,FUN_0047b350);
      piVar6 = local_164;
      local_16c = (int *)&stack0xfffffe80;
      SequenceJob::append(local_164,(int *)*piVar5);
      FUN_0044bb80(&local_64);
      piVar5 = Actor::getUsedObjectName(param_2,&local_b4);
      local_155 = *piVar5 != 0;
      FUN_0044bb80(&local_b4);
      if (local_155 != '\0') {
        Actor::getUsedObjectName(param_2,&local_150);
        local_16c = (int *)&stack0xfffffe80;
        piVar5 = makeLeaveJob(&local_24);
        local_16c = (int *)&stack0xfffffe80;
        SequenceJob::append(piVar6,(int *)*piVar5);
        FUN_0044bb80(&local_24);
        FUN_0044bb80(&local_150);
      }
      local_16c = (int *)&stack0xfffffe78;
      piVar5 = makeTrickReactionJob(&local_148);
      local_16c = (int *)&stack0xfffffe80;
      SequenceJob::append(piVar6,(int *)*piVar5);
      FUN_0044bb80(&local_148);
      local_16c = (int *)&stack0xfffffe6c;
      AddRepairJobs(param_1,param_2,piVar6,STR_wor_ladder_cut);
      local_16c = (int *)&stack0xfffffe7c;
      piVar5 = makeEnterJob(&local_140);
      local_16c = (int *)&stack0xfffffe80;
      SequenceJob::append(piVar6,(int *)*piVar5);
      FUN_0044bb80(&local_140);
      local_16c = (int *)&stack0xfffffe78;
      Actor::queueJob(param_2,piVar6,param_1,'\0');
    }
    iVar9 = *(int *)((int)this + 0xc);
    iVar7 = 0xd;
    iVar8 = 0xf;
    break;
  case (int *)0xf:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_138);
    RefSlot::assignRetaining(&local_164,piVar6);
    FUN_0044bb80(&local_138);
    local_16c = (int *)&stack0xfffffe7c;
    bVar2 = isObjectPresent(param_1,STR_anc_fuse);
    if (bVar2) {
      piVar5 = makeFunctionCallbackJob(&local_130,FUN_0047b350);
      piVar6 = local_164;
      local_16c = (int *)&stack0xfffffe80;
      SequenceJob::append(local_164,(int *)*piVar5);
      FUN_0044bb80(&local_130);
      local_16c = (int *)&stack0xfffffe74;
      puVar4 = makeUseJob(&local_128,STR_wor_ladder,STR_drill);
      local_16c = (int *)&stack0xfffffe80;
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_128);
      local_16c = (int *)&stack0xfffffe74;
      puVar4 = makeUseJob(&local_120,STR_wor_ladder,STR_touch_electricity);
      local_16c = (int *)&stack0xfffffe80;
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_120);
      local_16c = (int *)&stack0xfffffe74;
      puVar4 = makeUseJob(&local_118,STR_wor_ladder,STR_climb_down);
      local_16c = (int *)&stack0xfffffe80;
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_118);
      local_16c = (int *)&stack0xfffffe74;
      puVar4 = makeUseJob(&local_110,STR_neighbor,STR_wheeze);
      local_16c = (int *)&stack0xfffffe80;
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_110);
      local_16c = (int *)&stack0xfffffe78;
      piVar5 = makeTrickReactionJob(&local_108);
      local_16c = (int *)&stack0xfffffe80;
      _local_4 = CONCAT31(uStack_3,0x37);
      SequenceJob::append(piVar6,(int *)*piVar5);
      piVar5 = &local_108;
    }
    else {
      local_16c = (int *)&stack0xfffffe74;
      puVar4 = makeUseJob(&local_100,STR_wor_ladder,STR_drill);
      piVar6 = local_164;
      local_16c = (int *)&stack0xfffffe80;
      SequenceJob::append(local_164,(int *)*puVar4);
      FUN_0044bb80(&local_100);
      local_16c = (int *)&stack0xfffffe74;
      puVar4 = makeUseJob(&local_f8,STR_wor_ladder,STR_touch);
      local_16c = (int *)&stack0xfffffe80;
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_f8);
      local_16c = (int *)&stack0xfffffe74;
      puVar4 = makeUseJob(&local_f0,STR_wor_ladder,STR_climb_down);
      local_16c = (int *)&stack0xfffffe80;
      _local_4 = CONCAT31(uStack_3,0x3a);
      SequenceJob::append(piVar6,(int *)*puVar4);
      piVar5 = &local_f0;
    }
    FUN_0044bb80(piVar5);
    local_16c = (int *)&stack0xfffffe78;
    Actor::queueJob(param_2,piVar6,param_1,'\0');
    iVar9 = *(int *)((int)this + 0xc);
    iVar7 = 0xd;
    iVar8 = 0x10;
    break;
  case (int *)0x10:
    local_15c = &stack0xfffffe78;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_fuse,(int *)0x0,(int *)0x0);
    local_16c = (int *)&stack0xfffffe74;
    FUN_00479da0(param_1,param_2);
    iVar9 = *(int *)((int)this + 0xc);
    iVar7 = 0x10;
    iVar8 = 0x11;
    break;
  case (int *)0x11:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_e8);
    RefSlot::assignRetaining(&local_164,piVar6);
    FUN_0044bb80(&local_e8);
    local_16c = (int *)&stack0xfffffe7c;
    bVar2 = isObjectPresent(param_1,STR_anc_fuse);
    if (bVar2) {
      local_16c = (int *)&stack0xfffffe74;
      puVar4 = makeUseJob(&local_e0,STR_neighbor,STR_surprise);
      piVar6 = local_164;
      local_16c = (int *)&stack0xfffffe80;
      _local_4 = CONCAT31(uStack_3,0x3c);
      SequenceJob::append(local_164,(int *)*puVar4);
      piVar5 = &local_e0;
    }
    else {
      local_16c = (int *)&stack0xfffffe74;
      puVar4 = makeUseJob(&local_d8,STR_anc_no_fuse,STR_put_fuse);
      piVar6 = local_164;
      local_16c = (int *)&stack0xfffffe80;
      SequenceJob::append(local_164,(int *)*puVar4);
      FUN_0044bb80(&local_d8);
      piVar5 = FUN_00451de0(&local_d0,&STR_anc_no_fuse,&STR_anc_fuse);
      RefSlot::assignRetaining(&local_160,piVar5);
      FUN_0044bb80(&local_d0);
      local_16c = (int *)&stack0xfffffe80;
      piVar5 = makeCallbackJob(&local_c8);
      local_16c = (int *)&stack0xfffffe80;
      _local_4 = CONCAT31(uStack_3,0x3f);
      SequenceJob::append(piVar6,(int *)*piVar5);
      piVar5 = &local_c8;
    }
    FUN_0044bb80(piVar5);
    local_16c = (int *)&stack0xfffffe78;
    Actor::queueJob(param_2,piVar6,param_1,'\0');
    iVar9 = *(int *)((int)this + 0xc);
    iVar7 = 0x10;
    iVar8 = 0x12;
    break;
  case (int *)0x13:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_c0);
    RefSlot::assignRetaining(&local_164,piVar6);
    FUN_0044bb80(&local_c0);
    local_16c = (int *)&stack0xfffffe78;
    uVar3 = FUN_0047a130(param_1,STR_lir_stoolkit,STR_lir_stoolkit_pain);
    if ((char)uVar3 == '\0') {
      local_16c = (int *)&stack0xfffffe74;
      puVar4 = makeUseJob(&local_98,STR_lir_pieces,STR_assemble);
      piVar6 = local_164;
      local_16c = (int *)&stack0xfffffe80;
      SequenceJob::append(local_164,(int *)*puVar4);
      FUN_0044bb80(&local_98);
      local_16c = (int *)&stack0xfffffe74;
      puVar4 = makeUseJob(&local_90,STR_neighbor,STR_surprise);
      local_16c = (int *)&stack0xfffffe80;
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_90);
    }
    else {
      piVar5 = makeFunctionCallbackJob(&local_b8,FUN_0047b350);
      piVar6 = local_164;
      local_16c = (int *)&stack0xfffffe80;
      SequenceJob::append(local_164,(int *)*piVar5);
      FUN_0044bb80(&local_b8);
      local_16c = (int *)&stack0xfffffe74;
      puVar4 = makeUseJob(&local_b0,STR_lir_pieces,STR_assemble_electrochair);
      local_16c = (int *)&stack0xfffffe80;
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_b0);
      local_16c = (int *)&stack0xfffffe78;
      piVar5 = makeTrickReactionJob(&local_a8);
      local_16c = (int *)&stack0xfffffe80;
      SequenceJob::append(piVar6,(int *)*piVar5);
      FUN_0044bb80(&local_a8);
      local_16c = (int *)&stack0xfffffe74;
      puVar4 = makeUseJob(&local_a0,STR_lir_pieces,STR_disassemble);
      local_16c = (int *)&stack0xfffffe80;
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_a0);
      local_16c = (int *)&stack0xfffffe6c;
      AddRepairJobs(param_1,param_2,piVar6,STR_lir_stoolkit_pain);
    }
    local_16c = (int *)&stack0xfffffe78;
    Actor::queueJob(param_2,piVar6,param_1,'\0');
    iVar9 = *(int *)((int)this + 0xc);
    iVar7 = 0x12;
    iVar8 = 0x14;
    break;
  case (int *)0x14:
    local_15c = &stack0xfffffe78;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_powertool,(int *)0x0,(int *)0x0);
    local_16c = (int *)&stack0xfffffe74;
    FUN_00479da0(param_1,param_2);
    iVar9 = *(int *)((int)this + 0xc);
    iVar7 = 0x14;
    iVar8 = 0x15;
    break;
  case (int *)0x15:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_88);
    RefSlot::assignRetaining(&local_164,piVar6);
    FUN_0044bb80(&local_88);
    local_168 = &stack0xfffffe78;
    FUN_0047a0b0((int *)&local_16c,param_1,STR_bal_anglegrinder);
    local_168 = &stack0xfffffe74;
    puVar4 = makeUseJob(&local_80,local_16c,STR_take);
    piVar6 = local_164;
    local_168 = &stack0xfffffe80;
    SequenceJob::append(local_164,(int *)*puVar4);
    FUN_0044bb80(&local_80);
    piVar5 = FUN_00451e80(&local_78,&local_16c);
    RefSlot::assignRetaining(&local_160,piVar5);
    FUN_0044bb80(&local_78);
    local_168 = &stack0xfffffe80;
    piVar5 = makeCallbackJob(&local_70);
    local_168 = &stack0xfffffe80;
    SequenceJob::append(piVar6,(int *)*piVar5);
    FUN_0044bb80(&local_70);
    local_168 = &stack0xfffffe7c;
    bVar2 = wstring_equals(local_16c,STR_bal_anglegrinder_manipulated);
    if (bVar2) {
      piVar5 = makeFunctionCallbackJob(&local_68,FUN_0047b350);
      local_168 = &stack0xfffffe80;
      SequenceJob::append(piVar6,(int *)*piVar5);
      FUN_0044bb80(&local_68);
      local_168 = &stack0xfffffe74;
      puVar4 = makeUseJob(&local_60,STR_bal_anglegrinder_manipulated,STR_grind);
      local_168 = &stack0xfffffe80;
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_60);
      local_168 = &stack0xfffffe78;
      piVar5 = makeTrickReactionJob(&local_58);
      local_168 = &stack0xfffffe80;
      SequenceJob::append(piVar6,(int *)*piVar5);
      FUN_0044bb80(&local_58);
      local_168 = &stack0xfffffe74;
      puVar4 = makeUseJob(&local_50,STR_bal_anglegrinder_manipulated,STR_give);
      local_168 = &stack0xfffffe80;
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_50);
      piVar5 = FUN_00451f10(&local_48,&STR_bal_anglegrinder_manipulated,&STR_bal);
      RefSlot::assignRetaining(&local_160,piVar5);
      FUN_0044bb80(&local_48);
      local_168 = &stack0xfffffe80;
      piVar5 = makeCallbackJob(&local_40);
      local_168 = &stack0xfffffe80;
      SequenceJob::append(piVar6,(int *)*piVar5);
      _local_4 = CONCAT31(uStack_3,0x48);
      FUN_0044bb80(&local_40);
      local_168 = &stack0xfffffe6c;
      AddRepairJobs(param_1,param_2,piVar6,STR_bal_anglegrinder_manipulated);
    }
    else {
      local_168 = &stack0xfffffe74;
      puVar4 = makeUseJob(&local_38,STR_bal_anglegrinder,STR_grind);
      local_168 = &stack0xfffffe80;
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_38);
      local_168 = &stack0xfffffe74;
      puVar4 = makeUseJob(&local_30,STR_bal_anglegrinder,STR_give);
      local_168 = &stack0xfffffe80;
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_30);
      piVar5 = FUN_00451f10(&local_28,&STR_bal_anglegrinder,&STR_bal);
      RefSlot::assignRetaining(&local_160,piVar5);
      FUN_0044bb80(&local_28);
      local_168 = &stack0xfffffe80;
      piVar5 = makeCallbackJob(&local_20);
      local_168 = &stack0xfffffe80;
      SequenceJob::append(piVar6,(int *)*piVar5);
      _local_4 = CONCAT31(uStack_3,0x48);
      FUN_0044bb80(&local_20);
    }
    local_168 = &stack0xfffffe78;
    Actor::queueJob(param_2,piVar6,param_1,'\0');
    local_168 = &stack0xfffffe7c;
    bVar2 = isObjectPresent(param_1,STR_bas_valve_fixed);
    if (bVar2) {
      iVar9 = *(int *)((int)this + 0xc);
      iVar7 = 7;
    }
    else {
      iVar9 = *(int *)((int)this + 0xc);
      iVar7 = 1;
    }
    ScriptState::setStateResumeAndAux(this,iVar7,iVar9,0x14);
    piVar5 = (int *)FUN_0044bb80((int *)&local_16c);
    uVar1 = uStack_3;
    goto switchD_00451ffa_default;
  case (int *)0x16:
    local_168 = &stack0xfffffe78;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_noise,(int *)0x0,(int *)0x0);
    local_168 = &stack0xfffffe7c;
    (**(code **)(*param_1 + 0x20))();
    cVar10 = '\0';
    local_168 = &stack0xfffffe7c;
    *(undefined4 *)((int)param_2 + 0x38) = 2;
    local_16c = (int *)&stack0xfffffe78;
    piVar5 = makeWalkToRoomJob((int *)&local_15c);
    local_168 = &stack0xfffffe78;
    Actor::queueJob(param_2,(int *)*piVar5,param_1,cVar10);
    FUN_0044bb80((int *)&local_15c);
    iVar7 = *(int *)((int)this + 0x14);
    iVar9 = 0x16;
    iVar8 = 0x17;
    break;
  case (int *)0x17:
    local_168 = &stack0xfffffe78;
    uStack_3 = uVar1;
    FUN_0047a690(param_1,param_2);
    iVar7 = *(int *)((int)this + 0x14);
    iVar9 = 0x18;
    iVar8 = 0x18;
    break;
  case (int *)0x18:
    iVar8 = *(int *)((int)this + 0x14);
    iVar9 = iVar8;
    iVar7 = iVar8;
    uStack_3 = uVar1;
    break;
  case (int *)0x19:
    param_1[0x20] = 1;
    piVar5 = param_1;
    uVar1 = uStack_3;
  default:
    goto switchD_00451ffa_default;
  }
  piVar5 = (int *)ScriptState::setStateResumeAndAux(this,iVar8,iVar9,iVar7);
  uVar1 = uStack_3;
switchD_00451ffa_default:
  uStack_3 = uVar1;
  if (local_160 != (int *)0x0) {
    piVar5 = (int *)(**(code **)(*local_160 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,1);
  if (piVar6 != (int *)0x0) {
    piVar5 = (int *)(**(code **)(*piVar6 + 4))();
  }
  return (uint)piVar5 & 0xffffff00;
}

// ===== 0x4543c0  create_Level_DIY_Aux  (155 байт)  [high: создатель класса из LevelFactory::createLevel]
undefined4 * __cdecl create_Level_DIY_Aux(undefined4 *param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(0x14);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    Level_DIY_Aux::initFields(piVar1);
    *piVar1 = (int)&PTR_FUN_004e1bb8;
    piVar1[4] = 0;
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

// ===== 0x454460  create_Level_DIY  (185 байт)  [high: создатель класса из LevelFactory::createLevel]
undefined4 * __cdecl create_Level_DIY(undefined4 *param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(0x24);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    Level_DIY::initFields(piVar1);
    *piVar1 = (int)&PTR_FUN_004e1c3c;
    piVar1[8] = 0;
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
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

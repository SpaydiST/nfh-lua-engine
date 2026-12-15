// Скрипты уровня; создатели: tut1 HAL
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x45b460–0x45bbb0, функций: 6.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x45b460  Level_Tutorial1_HAL::setState  (10 байт)  [high: Level_Tutorial1.cpp:7. пишет +0x0c; 0x45b4a0 передаёт поле +0x10; 0x45b600 устанавливает 1/2/9]
void __thiscall Level_Tutorial1_HAL::setState(void *this,undefined4 param_1)

{
  *(undefined4 *)((int)this + 0xc) = param_1;
  return;
}

// ===== 0x45b470  Level_Tutorial1_HAL::initFields  (27 байт)  [high: Level_Tutorial1.cpp:15. 0x45bbb0 create_Level_Tutorial1_HAL: new(0x20) → инициализация с PTR_LAB_004e2ec8 → PTR_FUN_004e2ee0]
void __fastcall Level_Tutorial1_HAL::initFields(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[2] = 1;
  *param_1 = &PTR_LAB_004e2ec8;
  param_1[3] = 0;
  *(undefined1 *)(param_1 + 6) = 0;
  return;
}

// ===== 0x45b490  FUN_0045b490  (11 байт)
void __fastcall FUN_0045b490(int param_1)

{
  *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + 1;
  return;
}

// ===== 0x45b4a0  Level_Tutorial1_HAL::handleTrigger  (334 байт)  [high: Level_Tutorial1.cpp:35. строка Level_Tutorial1::handleTrigger : Unexpected trigger; проверяет STR_target; передаёт +0x10 в 0x45b460]
void __thiscall Level_Tutorial1_HAL::handleTrigger(void *this,void *param_1,undefined4 param_2,undefined4 *param_3)

{
  bool bVar1;
  int *piVar2;
  uint uVar3;
  char *pcVar4;
  undefined4 *puVar5;
  int *local_1c;
  int *local_18;
  int *local_14;
  undefined1 *puStack_10;
  
  pcVar4 = "Level_Tutorial1::handleTrigger : Unexpected trigger";
  local_14 = (int *)&stack0xffffffd0;
  bVar1 = wstring_equals(param_3,STR_target);
  FUN_00422c40(bVar1,pcVar4);
  if (*(char *)((int)this + 0x18) != '\0') {
    local_14 = (int *)&stack0xffffffd8;
    local_4._0_1_ = 4;
    puVar5 = STR_woody;
    piVar2 = FUN_00418130(param_1,(int *)&local_18);
    local_4._0_1_ = 6;
    Level::findGLObject((void *)*piVar2,&local_1c,puVar5);
    local_4._0_1_ = 8;
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
    local_14 = (int *)&stack0xffffffd4;
    local_18 = (int *)0x0;
    uVar3 = Actor::canInterruptJobs(local_1c,param_1,1);
    if ((char)uVar3 != '\0') {
      local_14 = (int *)&stack0xffffffd4;
      create_ApproachJob((int *)&local_14);
      puStack_10 = &stack0xffffffd0;
      local_4._0_1_ = 9;
      Actor::interruptJobs(local_1c,param_1,local_14,(int *)0x1);
      local_4._0_1_ = 8;
      if (local_14 != (int *)0x0) {
        (**(code **)(*local_14 + 4))();
      }
    }
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
  }
  Level_Tutorial1_HAL::setState(this,*(undefined4 *)((int)this + 0x10));
  return;
}

// ===== 0x45b600  Level_Tutorial1_HAL::run  (1413 байт)  [high: слот 2 vtable = run]
uint __thiscall Level_Tutorial1_HAL::run(void *this,void *param_1)

{
  int *piVar1;
  uint uVar2;
  int *local_30;
  int *local_2c;
  int *local_28;
  int *local_24;
  int *local_20;
  int *local_1c;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  uVar2 = *(uint *)((int)this + 0xc);
  switch(uVar2) {
  case 0:
    *(undefined4 *)((int)this + 0x14) = 0xc;
    uVar2 = Level_Tutorial1_HAL::setState(this,1);
    break;
  case 1:
    if (*(int *)((int)this + 0x14) < 1) {
      uVar2 = Level_Tutorial1_HAL::setState(this,2);
    }
    else {
      uVar2 = *(int *)((int)this + 0x14) - 1;
      *(uint *)((int)this + 0x14) = uVar2;
    }
    break;
  case 2:
    local_14 = (int *)&stack0xffffffbc;
    local_2c = (int *)&stack0xffffffb8;
    World::placeObjectInRoom(param_1,STR_kit_sign,STR_kit);
    piVar1 = FUN_00413f70((int *)&local_24,L"tut_target1");
    local_2c = (int *)&stack0xffffffbc;
    local_4._0_1_ = 2;
    FUN_0047b150(param_1,(undefined4 *)*piVar1);
    if (local_24 != (int *)0x0) {
      (**(code **)(*local_24 + 4))();
    }
    *(undefined4 *)((int)this + 0x10) = 3;
    *(undefined1 *)((int)this + 0x18) = 1;
    uVar2 = Level_Tutorial1_HAL::setState(this,9);
    break;
  case 3:
    local_14 = (int *)&stack0xffffffc0;
    World::removeObject(param_1,STR_kit_sign);
    local_2c = (int *)&stack0xffffffc0;
    World::removeObject(param_1,STR_lir_kit_dummy);
    local_2c = (int *)&stack0xffffffb8;
    World::placeObjectInRoom(param_1,STR_lir_kit,STR_lir);
    local_2c = (int *)&stack0xffffffc0;
    World::removeObject(param_1,STR_kit_lir_dummy);
    local_2c = (int *)&stack0xffffffb8;
    World::placeObjectInRoom(param_1,STR_kit_lir,STR_kit);
    piVar1 = FUN_00413f70((int *)&local_20,L"tut_door");
    local_2c = (int *)&stack0xffffffbc;
    local_4._0_1_ = 3;
    FUN_0047b150(param_1,(undefined4 *)*piVar1);
    if (local_20 != (int *)0x0) {
      (**(code **)(*local_20 + 4))();
    }
    *(undefined4 *)((int)this + 0x10) = 4;
    *(undefined1 *)((int)this + 0x18) = 1;
    uVar2 = Level_Tutorial1_HAL::setState(this,9);
    break;
  case 4:
    local_14 = (int *)&stack0xffffffbc;
    local_2c = (int *)&stack0xffffffb8;
    World::placeObjectInRoom(param_1,STR_lir_sign,STR_lir);
    piVar1 = FUN_00413f70((int *)&local_1c,L"tut_target2");
    local_2c = (int *)&stack0xffffffbc;
    local_4._0_1_ = 4;
    FUN_0047b150(param_1,(undefined4 *)*piVar1);
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
    *(undefined4 *)((int)this + 0x10) = 5;
    *(undefined1 *)((int)this + 0x18) = 1;
    uVar2 = Level_Tutorial1_HAL::setState(this,9);
    break;
  case 5:
    local_14 = (int *)&stack0xffffffc0;
    World::removeObject(param_1,STR_lir_sign);
    local_2c = (int *)&stack0xffffffc0;
    World::removeObject(param_1,STR_lir_anc_dummy);
    local_2c = (int *)&stack0xffffffb8;
    World::placeObjectInRoom(param_1,STR_lir_anc,STR_lir);
    local_2c = (int *)&stack0xffffffc0;
    World::removeObject(param_1,STR_anc_lir_dummy);
    local_2c = (int *)&stack0xffffffb8;
    World::placeObjectInRoom(param_1,STR_anc_lir,STR_anc);
    local_2c = (int *)&stack0xffffffb8;
    World::placeObjectInRoom(param_1,STR_anc_sign,STR_anc);
    piVar1 = FUN_00413f70((int *)&local_18,L"tut_target3");
    local_2c = (int *)&stack0xffffffbc;
    local_4._0_1_ = 5;
    FUN_0047b150(param_1,(undefined4 *)*piVar1);
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
    *(undefined4 *)((int)this + 0x10) = 6;
    *(undefined1 *)((int)this + 0x18) = 0;
    uVar2 = Level_Tutorial1_HAL::setState(this,9);
    break;
  case 6:
    *(undefined4 *)((int)this + 0x10) = 7;
    *(undefined1 *)((int)this + 0x18) = 1;
    uVar2 = Level_Tutorial1_HAL::setState(this,9);
    break;
  case 7:
    local_14 = (int *)&stack0xffffffc0;
    World::removeObject(param_1,STR_anc_sign);
    local_2c = (int *)&stack0xffffffc0;
    World::removeObject(param_1,STR_fro_anc_dummy);
    local_2c = (int *)&stack0xffffffb8;
    World::placeObjectInRoom(param_1,STR_fro_anc,STR_fro);
    local_2c = (int *)&stack0xffffffc0;
    World::removeObject(param_1,STR_anc_fro_dummy);
    local_2c = (int *)&stack0xffffffb8;
    World::placeObjectInRoom(param_1,STR_anc_fro,STR_anc);
    piVar1 = FUN_00413f70((int *)&local_14,L"tut_exit");
    local_2c = (int *)&stack0xffffffbc;
    local_4._0_1_ = 6;
    FUN_0047b150(param_1,(undefined4 *)*piVar1);
    if (local_14 != (int *)0x0) {
      (**(code **)(*local_14 + 4))();
    }
    *(undefined4 *)((int)this + 0x10) = 8;
    *(undefined1 *)((int)this + 0x18) = 1;
    uVar2 = Level_Tutorial1_HAL::setState(this,9);
    break;
  case 8:
    local_14 = (int *)&stack0xffffffc0;
    local_10 = &stack0xffffffbc;
    FUN_0047b150(param_1,(undefined4 *)0x0);
    FUN_0041ae40(param_1,(int *)&local_2c);
    local_4._0_1_ = 7;
    piVar1 = FUN_00413f70((int *)&local_28,L"trick");
    local_10 = &stack0xffffffc0;
    local_4._0_1_ = 8;
    TrickTable::findByName(local_2c,(int *)&local_30,(undefined4 *)*piVar1);
    local_4._0_1_ = 10;
    if (local_28 != (int *)0x0) {
      (**(code **)(*local_28 + 4))();
    }
    local_28 = (int *)0x0;
    FUN_00422c40(local_30 != (int *)0x0,"Level_Tutorial1::run : Trick not found");
    local_10 = &stack0xffffffc0;
    TrickTable::recordExecution(local_2c,(int)local_30);
    World::addScore(param_1,100,(undefined4 *)0x0);
    local_10 = &stack0xffffffbc;
    uVar2 = markLevelModeDirty((int)param_1);
    local_4._0_1_ = 7;
    if (local_30 != (int *)0x0) {
      uVar2 = (**(code **)(*local_30 + 4))();
    }
    local_30 = (int *)0x0;
    if (local_2c != (int *)0x0) {
      uVar2 = (**(code **)(*local_2c + 4))();
    }
  }
  return uVar2 & 0xffffff00;
}

// ===== 0x45bbb0  create_Level_Tutorial1_HAL  (155 байт)  [high: создатель класса из LevelFactory::createLevel]
undefined4 * __cdecl create_Level_Tutorial1_HAL(undefined4 *param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(0x20);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    Level_Tutorial1_HAL::initFields(piVar1);
    *piVar1 = (int)&PTR_FUN_004e2ee0;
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

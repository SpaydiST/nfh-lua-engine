// Скрипты уровня; создатели: suntan (+ соседние скрипты tutorial_1)
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x45bc50–0x45e5a0, функций: 17.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x45bc50  PetScript::setState  (10 байт)  [high: Level_Suntan.cpp:7. запись +0x10; вызовы из 0x45bdd0 и 0x45bfa0; последний переключается по +0x10]
void __thiscall PetScript::setState(void *this,undefined4 param_1)

{
  *(undefined4 *)((int)this + 0x10) = param_1;
  return;
}

// ===== 0x45bc60  PetScript::isOutsideSleepState  (12 байт)  [high: Level_Suntan.cpp:15. AL = (+0x10 != 2); 0x45bfa0 в состоянии 2 использует STR_sleep; 0x45bdd0 и 0x45be80 проверяют перед wakeup]
bool __fastcall PetScript::isOutsideSleepState(int param_1)

{
  return *(int *)(param_1 + 0x10) != 2;
}

// ===== 0x45bc70  Level_DogChili::initFields  (39 байт)  [high: Level_Suntan.cpp:22. 0x45c560 инициализирует эту структуру до установки PTR_FUN_004e301c; временная таблица PTR_LAB_004e3004]
void __fastcall Level_DogChili::initFields(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[2] = 1;
  *param_1 = &PTR_LAB_004e3004;
  *(undefined1 *)(param_1 + 3) = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[6] = 0;
  *(undefined1 *)(param_1 + 7) = 0;
  *(undefined1 *)((int)param_1 + 0x1d) = 0;
  return;
}

// ===== 0x45bca0  FUN_0045bca0  (11 байт)
void __fastcall FUN_0045bca0(int param_1)

{
  *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + 1;
  return;
}

// ===== 0x45bcb0  PetScript::updateBarkVariant  (281 байт)  [high: Level_Suntan.cpp:46. при совпадении результатов 0x444b00 пишет 1 или 3 в +0x14 по сравнению координат; 0x45bfa0 выбирает bark1 либо bark3]
void __thiscall PetScript::updateBarkVariant(void *this,void *param_1,void *param_2,undefined4 *param_3)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  int *local_24;
  int *local_20;
  int *apiStack_1c [2];
  int *local_14 [2];
  
  local_14[0] = (int *)&stack0xffffffc8;
  uStack_3 = 0;
  piVar3 = FUN_00418130(param_1,(int *)&local_20);
  Level::findGLObject((void *)*piVar3,&local_24,param_3);
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
  }
  local_20 = (int *)0x0;
  piVar3 = GLObject::getRoom(local_24,(int *)local_14);
  _local_4 = CONCAT31(uStack_3,8);
  piVar4 = GLObject::getRoom(param_2,(int *)apiStack_1c);
  iVar1 = *piVar3;
  iVar2 = *piVar4;
  if (apiStack_1c[0] != (int *)0x0) {
    (**(code **)(*apiStack_1c[0] + 4))();
  }
  apiStack_1c[0] = (int *)0x0;
  _local_4 = CONCAT31(uStack_3,7);
  if (local_14[0] != (int *)0x0) {
    (**(code **)(*local_14[0] + 4))();
  }
  if (iVar2 == iVar1) {
    piVar3 = (int *)GLObject::getPosition(local_24,local_14);
    iVar1 = *piVar3;
    piVar3 = (int *)GLObject::getPosition(param_2,apiStack_1c);
    *(uint *)((int)this + 0x14) = (uint)(iVar1 <= *piVar3) * 2 + 1;
  }
  _local_4 = CONCAT31(uStack_3,2);
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  return;
}

// ===== 0x45bdd0  onBehavior_45bdd0  (176 байт)  [medium: сравнивает: wakeup, whistle]
void __thiscall onBehavior_45bdd0(void *this,undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  bool bVar1;
  void *this_00;
  void *this_01;
  undefined4 uVar2;
  
  if (*(char *)((int)this + 0xc) == '\0') {
    bVar1 = wstring_equals(param_3,STR_wakeup);
    if (bVar1) {
      bVar1 = PetScript::isOutsideSleepState((int)this);
      if (!bVar1) {
        PetScript::setState(this_00,3);
      }
    }
    bVar1 = wstring_equals(param_3,STR_whistle);
    if (bVar1) {
      bVar1 = PetScript::isOutsideSleepState((int)this);
      if (bVar1) {
        uVar2 = 4;
      }
      else {
        uVar2 = 3;
      }
      PetScript::setState(this_01,uVar2);
    }
  }
  return;
}

// ===== 0x45be80  onBehavior_45be80  (278 байт)  [medium: сравнивает: pause, wakeup, whistle, resume]
int __thiscall onBehavior_45be80(void *this,undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  bool bVar1;
  uint3 extraout_var;
  uint3 uVar2;
  uint3 extraout_var_00;
  uint3 extraout_var_01;
  uint3 extraout_var_02;
  uint3 extraout_var_03;
  
  if (*(char *)((int)this + 0xc) == '\0') {
    bVar1 = wstring_equals(param_3,STR_pause);
    if (bVar1) {
      *(undefined1 *)((int)this + 0xc) = 1;
      uVar2 = extraout_var_00;
      goto LAB_0045bed5;
    }
    bVar1 = wstring_equals(param_3,STR_wakeup);
    if (bVar1) {
      bVar1 = PetScript::isOutsideSleepState((int)this);
      uVar2 = extraout_var_01;
      if (!bVar1) goto LAB_0045bf81;
    }
    bVar1 = wstring_equals(param_3,STR_whistle);
    uVar2 = extraout_var_02;
    if (bVar1) {
      *(undefined1 *)((int)this + 0x1d) = 1;
      bVar1 = PetScript::isOutsideSleepState((int)this);
      uVar2 = extraout_var_03;
      if ((!bVar1) || (*(int *)((int)this + 0x10) != 4)) {
LAB_0045bf81:
        return CONCAT31(uVar2,1);
      }
    }
  }
  else {
    bVar1 = wstring_equals(param_3,STR_resume);
    uVar2 = extraout_var;
    if (bVar1) {
      *(undefined1 *)((int)this + 0xc) = 0;
    }
  }
LAB_0045bed5:
  return (uint)uVar2 << 8;
}

// ===== 0x45bfa0  Level_Tutorial1_Dog::run  (1446 байт)  [low: шлёт startle_woody; fallasleep/sleep/wakeup/bark1/bark3]
uint __thiscall Level_Tutorial1_Dog::run(void *this,void *param_1,void *param_2)

{
  int *piVar1;
  uint uVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined4 *puVar5;
  bool bVar6;
  bool bVar7;
  undefined4 *puVar8;
  int *local_58;
  int *local_54;
  int *piStack_50;
  int *piStack_4c;
  int *piStack_48;
  int *piStack_44;
  int *local_40;
  int *local_3c;
  int iStack_38;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  undefined1 *local_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  local_58 = (int *)0x0;
  uVar2 = CONCAT31((int3)((uint)ExceptionList >> 8),*(char *)((int)this + 0xc));
  if (*(char *)((int)this + 0xc) != '\0') goto LAB_0045c52f;
  local_1c = &stack0xffffff90;
  uStack_3 = 0;
  puVar5 = STR_woody;
  piVar1 = FUN_00418130(param_1,(int *)&local_40);
  Level::findGLObject((void *)*piVar1,&local_54,puVar5);
  if (local_40 != (int *)0x0) {
    (**(code **)(*local_40 + 4))();
  }
  local_1c = &stack0xffffff90;
  local_40 = (int *)0x0;
  puVar5 = STR_neighbor;
  piVar1 = FUN_00418130(param_1,(int *)&local_3c);
  Level::findGLObject((void *)*piVar1,&piStack_44,puVar5);
  if (local_3c != (int *)0x0) {
    (**(code **)(*local_3c + 4))();
  }
  local_3c = (int *)0x0;
  GLObject::getRoom(local_54,(int *)&piStack_48);
  GLObject::getRoom(piStack_44,(int *)&piStack_4c);
  GLObject::getRoom(param_2,(int *)&piStack_50);
  bVar6 = piStack_48 == piStack_50;
  bVar7 = piStack_4c == piStack_50;
  uVar2 = FUN_0043c2b0(local_54,4);
  if (uVar2 == 0) {
    if (!bVar6) goto LAB_0045c0d3;
  }
  else {
    bVar6 = false;
LAB_0045c0d3:
    *(undefined1 *)((int)this + 0x1c) = 0;
  }
  uVar2 = *(uint *)((int)this + 0x10);
  switch(uVar2) {
  case 0:
    local_1c = &stack0xffffff90;
    uVar3 = getActorMotionClass(param_2);
    *(undefined4 *)((int)this + 0x14) = uVar3;
    goto LAB_0045c4a4;
  case 1:
    puStack_10 = &stack0xffffff84;
    FUN_00479ba0(param_1,param_2,STR_fallasleep);
LAB_0045c4a4:
    uVar3 = 2;
LAB_0045c4a6:
    uVar2 = PetScript::setState(this,uVar3);
    break;
  case 2:
    local_1c = &stack0xffffff8c;
    puStack_18 = &stack0xffffff88;
    uVar2 = World::playAnimationIfChanged(param_2,STR_sleep,0);
    break;
  case 3:
    puStack_18 = &stack0xffffff84;
    FUN_00479ba0(param_1,param_2,STR_wakeup);
    *(undefined4 *)((int)this + 0x18) = 0x48;
    uVar3 = 4;
    goto LAB_0045c4a6;
  case 4:
    if (bVar6) {
      puStack_18 = &stack0xffffff88;
      PetScript::updateBarkVariant(this,param_1,param_2,STR_woody);
      puVar5 = &STR_bark1;
      if (*(int *)((int)this + 0x14) != 1) {
        puVar5 = &STR_bark3;
      }
      puVar5 = (undefined4 *)*puVar5;
      puStack_18 = &stack0xffffff88;
      piVar1 = FUN_00418130(param_2,&iStack_34);
      puStack_18 = &stack0xffffff84;
      piVar1 = makeUseJob(&iStack_38,(int *)*piVar1,puVar5);
      RefSlot::assignRetaining(&local_58,piVar1);
      FUN_0044bb80(&iStack_38);
      FUN_0044bb80(&iStack_34);
      puStack_18 = &stack0xffffff88;
      uVar3 = Actor::queueJob(param_2,local_58,param_1,'\0');
      uVar2 = CONCAT31((int3)((uint)uVar3 >> 8),*(char *)((int)this + 0x1c));
      if (*(char *)((int)this + 0x1c) == '\0') {
        piVar1 = FUN_00418130(param_2,&iStack_2c);
        puVar5 = (undefined4 *)*piVar1;
        puStack_18 = &stack0xffffff90;
        puStack_14 = &stack0xffffff8c;
        puStack_10 = &stack0xffffff88;
        piVar1 = STR_startle_woody;
        puVar8 = STR_woody;
        piVar4 = FUN_00424150(param_1,&iStack_30);
        ScriptQueue::sendBehavior((void *)*piVar4,piVar1,puVar8,puVar5);
        FUN_0044bb80(&iStack_30);
        uVar2 = FUN_0044bb80(&iStack_2c);
        *(undefined1 *)((int)this + 0x1c) = 1;
        *(undefined1 *)((int)this + 0x1d) = 0;
      }
      else {
LAB_0045c474:
        *(undefined1 *)((int)this + 0x1d) = 0;
      }
    }
    else if (*(char *)((int)this + 0x1d) == '\0') {
      if (bVar7) {
        puStack_10 = &stack0xffffff88;
        PetScript::updateBarkVariant(this,param_1,param_2,STR_neighbor);
        puVar5 = &STR_whine1;
        if (*(int *)((int)this + 0x14) != 1) {
          puVar5 = &STR_whine3;
        }
        puVar5 = (undefined4 *)*puVar5;
        puStack_10 = &stack0xffffff88;
        piVar1 = FUN_00418130(param_2,(int *)&local_1c);
        puStack_10 = &stack0xffffff84;
        piVar1 = makeUseJob(&iStack_20,(int *)*piVar1,puVar5);
        RefSlot::assignRetaining(&local_58,piVar1);
        FUN_0044bb80(&iStack_20);
        FUN_0044bb80((int *)&local_1c);
        puStack_10 = &stack0xffffff88;
        uVar2 = Actor::queueJob(param_2,local_58,param_1,'\0');
        *(undefined1 *)((int)this + 0x1d) = 0;
      }
      else {
        puVar5 = &STR_ms1;
        if (*(int *)((int)this + 0x14) != 1) {
          puVar5 = &STR_ms3;
        }
        puStack_10 = &stack0xffffff88;
        World::playAnimationIfChanged(param_2,(undefined4 *)*puVar5,0);
        if (*(int *)((int)this + 0x18) < 1) {
          uVar2 = PetScript::setState(this,1);
          goto LAB_0045c474;
        }
        uVar2 = *(int *)((int)this + 0x18) - 1;
        *(uint *)((int)this + 0x18) = uVar2;
        *(undefined1 *)((int)this + 0x1d) = 0;
      }
    }
    else {
      puVar5 = &STR_bark1;
      if (*(int *)((int)this + 0x14) != 1) {
        puVar5 = &STR_bark3;
      }
      puStack_10 = &stack0xffffff88;
      puVar5 = (undefined4 *)*puVar5;
      piVar1 = FUN_00418130(param_2,&iStack_24);
      puStack_10 = &stack0xffffff84;
      piVar1 = makeUseJob(&iStack_28,(int *)*piVar1,puVar5);
      RefSlot::assignRetaining(&local_58,piVar1);
      FUN_0044bb80(&iStack_28);
      FUN_0044bb80(&iStack_24);
      puStack_10 = &stack0xffffff88;
      uVar2 = Actor::queueJob(param_2,local_58,param_1,'\0');
      *(undefined1 *)((int)this + 0x1d) = 0;
    }
  }
  if (piStack_50 != (int *)0x0) {
    uVar2 = (**(code **)(*piStack_50 + 4))();
  }
  piStack_50 = (int *)0x0;
  if (piStack_4c != (int *)0x0) {
    uVar2 = (**(code **)(*piStack_4c + 4))();
  }
  piStack_4c = (int *)0x0;
  if (piStack_48 != (int *)0x0) {
    uVar2 = (**(code **)(*piStack_48 + 4))();
  }
  piStack_48 = (int *)0x0;
  if (piStack_44 != (int *)0x0) {
    uVar2 = (**(code **)(*piStack_44 + 4))();
  }
  piStack_44 = (int *)0x0;
  if (local_54 != (int *)0x0) {
    uVar2 = (**(code **)(*local_54 + 4))();
  }
  local_54 = (int *)0x0;
  _local_4 = CONCAT31(uStack_3,1);
  if (local_58 != (int *)0x0) {
    uVar2 = (**(code **)(*local_58 + 4))();
  }
LAB_0045c52f:
  return uVar2 & 0xffffff00;
}

// ===== 0x45c560  create_Level_DogChili  (155 байт)  [high: Level_Suntan.cpp:386. LevelFactory::createLevel 0x439fe0: роли dog и chili вызывают одну фабрику; new(0x24) → 0x45bc70 → PTR_FUN_004e301c]
undefined4 * __cdecl create_Level_DogChili(undefined4 *param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(0x24);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    Level_DogChili::initFields(piVar1);
    *piVar1 = (int)&PTR_FUN_004e301c;
    piVar1[8] = 0;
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

// ===== 0x45c600  ScriptState::setStateResumeAndAux  (24 байт)  [high: Level_Suntan.cpp:414. пишет аргументы 1/2/3 в +0x0c/+0x10/+0x14; вызывают run DIY и Piano и другие; 0x4516a0 копирует +0x10 в +0x0c]
void __thiscall ScriptState::setStateResumeAndAux(void *this,undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  *(undefined4 *)((int)this + 0x10) = param_2;
  *(undefined4 *)((int)this + 0xc) = param_1;
  *(undefined4 *)((int)this + 0x14) = param_3;
  return;
}

// ===== 0x45c620  Level_Suntan::initFields  (39 байт)  [high: Level_Suntan.cpp:424. 0x45e5a0 create_Level_Suntan: new(0x24) → инициализация с PTR_LAB_004e30e8 → PTR_FUN_004e3130]
void __fastcall Level_Suntan::initFields(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[2] = 1;
  *param_1 = &PTR_LAB_004e30e8;
  param_1[6] = 0;
  param_1[3] = 0;
  param_1[5] = 0;
  param_1[4] = 0;
  *(undefined1 *)(param_1 + 7) = 0;
  *(undefined1 *)((int)param_1 + 0x1d) = 0;
  return;
}

// ===== 0x45c650  Level_Suntan::areBothEwersAbsent  (147 байт)  [high: Level_Suntan.cpp:440. AL = 1 только когда 0x479ff0 ложно для STR_bal_ewer и STR_bal_ewer_poisoned; вызывает 0x45caf0]
undefined4 Level_Suntan::areBothEwersAbsent(void *param_1)

{
  bool bVar1;
  uint3 extraout_var;
  uint3 extraout_var_00;
  uint3 uVar2;
  
  bVar1 = isObjectPresent(param_1,STR_bal_ewer);
  uVar2 = extraout_var;
  if (!bVar1) {
    bVar1 = isObjectPresent(param_1,STR_bal_ewer_poisoned);
    uVar2 = extraout_var_00;
    if (!bVar1) {
      return CONCAT31(extraout_var_00,1);
    }
  }
  return (uint)uVar2 << 8;
}

// ===== 0x45c6f0  Level_Suntan::handleTrigger  (473 байт)  [high: Level_Suntan.cpp:461. строка Level_Suntan::handleTrigger; после 0x47d370 ветка STR_alarm проверяет 0x456fd0 и выставляет пару 19/19]
void __thiscall
Level_Suntan::handleTrigger(void *this,void *param_1,void *param_2,undefined4 *param_3,int *param_4,int *param_5)

{
  bool bVar1;
  int *piVar2;
  int *piVar3;
  undefined4 uVar4;
  int iVar5;
  void *this_00;
  int *local_1c;
  int *local_18;
  int *piStack_14;
  int *local_10;
  
  local_18 = (int *)0x0;
  if (((uint)param_5 & 0x100) == 0) {
    local_10 = (int *)&stack0xffffffd4;
    local_4._0_1_ = 5;
    local_4._1_3_ = 0;
    piVar3 = param_4;
    piVar2 = FUN_00418130(param_1,(int *)&local_1c);
    local_4._0_1_ = 7;
    Level::findGLObject((void *)*piVar2,&param_5,piVar3);
    local_4._0_1_ = 9;
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
    local_1c = (int *)0x0;
    FUN_00422c40(param_5 != (int *)0x0,"Level_Suntan::handleTrigger : Object not found");
    piVar3 = GLObject::getRoom(param_5,(int *)&local_10);
    local_4._0_1_ = 10;
    piVar3 = FUN_00418130((void *)*piVar3,(int *)&piStack_14);
    local_4._0_1_ = 0xb;
    if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar3)();
    }
    piVar3 = (int *)*piVar3;
    local_4._0_1_ = 10;
    local_18 = piVar3;
    if (piStack_14 != (int *)0x0) {
      (**(code **)(*piStack_14 + 4))();
    }
    piStack_14 = (int *)0x0;
    local_4._0_1_ = 9;
    if (local_10 != (int *)0x0) {
      (**(code **)(*local_10 + 4))();
    }
    if (param_5 != (int *)0x0) {
      (**(code **)(*param_5 + 4))();
    }
  }
  else {
    if (param_4 != (int *)0x0) {
      (**(code **)*param_4)();
    }
    local_18 = param_4;
    piVar3 = param_4;
  }
  *(undefined4 *)((int)this + 0xc) = *(undefined4 *)((int)this + 0x10);
  param_5 = (int *)&stack0xffffffc8;
  uVar4 = FUN_0047d370(param_1,param_2,param_3,param_4);
  if ((char)uVar4 == '\0') {
    param_5 = (int *)&stack0xffffffd0;
    bVar1 = wstring_equals(param_3,STR_alarm);
    if (bVar1) {
      if (piVar3 != (int *)0x0) {
        (**(code **)*piVar3)();
      }
      if (*(int **)((int)this + 0x18) != (int *)0x0) {
        (**(code **)(**(int **)((int)this + 0x18) + 4))();
      }
      *(int **)((int)this + 0x18) = piVar3;
      iVar5 = AlarmState::isActiveArtSuntan((int)this);
      if ((char)iVar5 == '\0') {
        ScriptState::setStateResumeAndAux(this_00,0x13,0x13,*(undefined4 *)((int)this + 0x14));
      }
    }
  }
  if (piVar3 != (int *)0x0) {
    (**(code **)(*piVar3 + 4))();
  }
  return;
}

// ===== 0x45c8d0  Level_Suntan::acceptAlarmTrigger  (124 байт)  [medium: Level_Suntan.cpp:547. AL = 0 только для STR_alarm при 0x456fd0(this) != 0 по младшему байту; иначе AL = 1; класс по окружению]
uint __thiscall Level_Suntan::acceptAlarmTrigger(void *this,undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  bool bVar1;
  undefined3 extraout_var;
  uint uVar2;
  
  bVar1 = wstring_equals(param_3,STR_alarm);
  uVar2 = CONCAT31(extraout_var,bVar1);
  if (bVar1) {
    uVar2 = AlarmState::isActiveArtSuntan((int)this);
    if ((char)uVar2 != '\0') {
      return uVar2 & 0xffffff00;
    }
  }
  return CONCAT31((int3)(uVar2 >> 8),1);
}

// ===== 0x45c950  Level_Suntan::queueEwerSequence  (403 байт)  [high: Level_Suntan.cpp:566. 0x45caf0 дважды вызывает этот помощник; добавляет neighbor/take_low и действие с bal/ewer и bal; передаёт очередь в 0x444d30]
void Level_Suntan::queueEwerSequence(undefined4 param_1,void *param_2)

{
  int *piVar1;
  undefined4 *puVar2;
  int *piVar3;
  int *piVar4;
  int *local_18;
  int *local_14;
  undefined1 *puStack_10;
  
  local_14 = (int *)0x0;
  uStack_3 = 0;
  piVar1 = makeSequenceJob((int *)&local_18);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  piVar1 = (int *)*piVar1;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  local_18 = (int *)&stack0xffffffcc;
  puStack_10 = &stack0xffffffc8;
  puVar2 = makeUseJob(&local_18,STR_neighbor,STR_take_low);
  puStack_10 = &stack0xffffffd4;
  SequenceJob::append(piVar1,(int *)*puVar2);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  piVar3 = FUN_00451f10(&local_18,&STR_bal_ewer,&STR_bal);
  if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar3)();
  }
  piVar3 = (int *)*piVar3;
  local_14 = piVar3;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  puStack_10 = &stack0xffffffd4;
  piVar4 = makeCallbackJob((int *)&local_18);
  puStack_10 = &stack0xffffffd4;
  SequenceJob::append(piVar1,(int *)*piVar4);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  puStack_10 = &stack0xffffffcc;
  Actor::queueJob(param_2,piVar1,param_1,'\0');
  if (piVar3 != (int *)0x0) {
    (**(code **)(*piVar3 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,1);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x45caf0  Level_Suntan::run  (6725 байт)  [high: слот 2 vtable = run]
uint __thiscall Level_Suntan::run(void *this,int *param_1,void *param_2)

{
  undefined3 uVar1;
  bool bVar2;
  undefined4 *puVar3;
  int *piVar4;
  int *piVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  char cVar8;
  undefined4 uVar9;
  undefined4 *local_10c;
  undefined1 *local_108;
  int *local_104;
  int *local_100;
  undefined1 *local_fc;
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
  
  piVar5 = (int *)0x0;
  local_104 = (int *)0x0;
  local_100 = (int *)0x0;
  uStack_3 = 0;
  uVar1 = uStack_3;
  uStack_3 = 0;
  piVar4 = *(int **)((int)this + 0xc);
  switch(*(int **)((int)this + 0xc)) {
  case (int *)0x0:
  case (int *)0x1:
    local_fc = &stack0xfffffed8;
    World::postNeighborIcon(param_1,STR_toothbrush,(int *)0x0,(int *)0x0);
    local_10c = (undefined4 *)&stack0xfffffed4;
    FUN_0047a0b0(&local_8c,param_1,STR_toi_toothbrushset);
    local_10c = (undefined4 *)&stack0xfffffed4;
    FUN_00479da0(param_1,param_2);
    FUN_0044bb80(&local_8c);
    uVar7 = *(undefined4 *)((int)this + 0xc);
    uVar9 = 1;
    uVar6 = 2;
    break;
  case (int *)0x2:
    *(undefined4 *)((int)param_2 + 0x38) = 0;
    uStack_3 = uVar1;
    piVar5 = makeSequenceJob(&local_18);
    RefSlot::assignRetaining(&local_104,piVar5);
    FUN_0044bb80(&local_18);
    local_10c = (undefined4 *)&stack0xfffffed8;
    uVar7 = FUN_0047a130(param_1,STR_toi_toothbrushset,STR_toi_shoebrushset);
    if ((char)uVar7 == '\0') {
      local_10c = (undefined4 *)&stack0xfffffed4;
      puVar3 = makeUseJob(&local_c4,STR_neighbor,STR_take3);
      piVar5 = local_104;
      local_10c = (undefined4 *)&stack0xfffffee0;
      SequenceJob::append(local_104,(int *)*puVar3);
      FUN_0044bb80(&local_c4);
      piVar4 = FUN_00457610(&local_3c,&STR_toi_toothbrushset,&STR_empty);
      RefSlot::assignRetaining(&local_100,piVar4);
      FUN_0044bb80(&local_3c);
      local_10c = (undefined4 *)&stack0xfffffee0;
      piVar4 = makeCallbackJob(&local_bc);
      local_10c = (undefined4 *)&stack0xfffffee0;
      SequenceJob::append(piVar5,(int *)*piVar4);
      FUN_0044bb80(&local_bc);
      local_10c = (undefined4 *)&stack0xfffffed4;
      puVar3 = makeUseJob(&local_64,STR_neighbor,STR_brush_teeth);
      local_10c = (undefined4 *)&stack0xfffffee0;
      SequenceJob::append(piVar5,(int *)*puVar3);
      FUN_0044bb80(&local_64);
      local_10c = (undefined4 *)&stack0xfffffed4;
      puVar3 = makeUseJob(&local_b4,STR_neighbor,STR_take3);
      local_10c = (undefined4 *)&stack0xfffffee0;
      SequenceJob::append(piVar5,(int *)*puVar3);
      FUN_0044bb80(&local_b4);
      piVar4 = FUN_00457610(&local_24,&STR_toi_toothbrushset,&STR_ms);
      RefSlot::assignRetaining(&local_100,piVar4);
      FUN_0044bb80(&local_24);
      local_10c = (undefined4 *)&stack0xfffffee0;
      piVar4 = makeCallbackJob(&local_ac);
      local_10c = (undefined4 *)&stack0xfffffee0;
      _local_4 = CONCAT31(uStack_3,0x18);
      SequenceJob::append(piVar5,(int *)*piVar4);
      piVar4 = &local_ac;
    }
    else {
      piVar4 = makeFunctionCallbackJob(&local_10,FUN_0047b350);
      piVar5 = local_104;
      local_10c = (undefined4 *)&stack0xfffffee0;
      SequenceJob::append(local_104,(int *)*piVar4);
      FUN_0044bb80(&local_10);
      local_10c = (undefined4 *)&stack0xfffffed4;
      puVar3 = makeUseJob(&local_2c,STR_neighbor,STR_take3);
      local_10c = (undefined4 *)&stack0xfffffee0;
      SequenceJob::append(piVar5,(int *)*puVar3);
      FUN_0044bb80(&local_2c);
      piVar4 = FUN_00457610(&local_ec,&STR_toi_shoebrushset,&STR_empty);
      RefSlot::assignRetaining(&local_100,piVar4);
      FUN_0044bb80(&local_ec);
      local_10c = (undefined4 *)&stack0xfffffee0;
      piVar4 = makeCallbackJob(&local_7c);
      local_10c = (undefined4 *)&stack0xfffffee0;
      SequenceJob::append(piVar5,(int *)*piVar4);
      FUN_0044bb80(&local_7c);
      local_10c = (undefined4 *)&stack0xfffffed4;
      puVar3 = makeUseJob(&local_e4,STR_neighbor,STR_brush_black_teeth);
      local_10c = (undefined4 *)&stack0xfffffee0;
      SequenceJob::append(piVar5,(int *)*puVar3);
      FUN_0044bb80(&local_e4);
      local_10c = (undefined4 *)&stack0xfffffed0;
      piVar4 = makeTrickReactionJobWithAction(&local_44);
      local_10c = (undefined4 *)&stack0xfffffee0;
      SequenceJob::append(piVar5,(int *)*piVar4);
      FUN_0044bb80(&local_44);
      local_10c = (undefined4 *)&stack0xfffffed4;
      puVar3 = makeUseJob(&local_dc,STR_neighbor,STR_brush_teeth);
      local_10c = (undefined4 *)&stack0xfffffee0;
      SequenceJob::append(piVar5,(int *)*puVar3);
      FUN_0044bb80(&local_dc);
      local_10c = (undefined4 *)&stack0xfffffed4;
      puVar3 = makeUseJob(&local_74,STR_neighbor,STR_take3);
      local_10c = (undefined4 *)&stack0xfffffee0;
      SequenceJob::append(piVar5,(int *)*puVar3);
      FUN_0044bb80(&local_74);
      piVar4 = FUN_00451de0(&local_d4,&STR_toi_shoebrushset,&STR_toi_toothbrushset);
      RefSlot::assignRetaining(&local_100,piVar4);
      FUN_0044bb80(&local_d4);
      local_10c = (undefined4 *)&stack0xfffffee0;
      piVar4 = makeCallbackJob(&local_1c);
      local_10c = (undefined4 *)&stack0xfffffee0;
      SequenceJob::append(piVar5,(int *)*piVar4);
      FUN_0044bb80(&local_1c);
      piVar4 = FUN_00457610(&local_cc,&STR_toi_toothbrushset,&STR_ms);
      RefSlot::assignRetaining(&local_100,piVar4);
      FUN_0044bb80(&local_cc);
      local_10c = (undefined4 *)&stack0xfffffee0;
      piVar4 = makeCallbackJob(&local_6c);
      _local_4 = CONCAT31(uStack_3,0x11);
      local_10c = (undefined4 *)&stack0xfffffee0;
      SequenceJob::append(piVar5,(int *)*piVar4);
      piVar4 = &local_6c;
    }
    FUN_0044bb80(piVar4);
    local_10c = (undefined4 *)&stack0xfffffed8;
    Actor::queueJob(param_2,piVar5,param_1,'\0');
    uVar7 = *(undefined4 *)((int)this + 0xc);
    uVar9 = 1;
    uVar6 = 3;
    break;
  case (int *)0x3:
    local_fc = &stack0xfffffed8;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_coffee,(int *)0x0,(int *)0x0);
    local_10c = (undefined4 *)&stack0xfffffed4;
    FUN_0047a0b0(&local_5c,param_1,STR_kit_coffeebox);
    local_10c = (undefined4 *)&stack0xfffffed4;
    FUN_00479da0(param_1,param_2);
    FUN_0044bb80(&local_5c);
    uVar7 = *(undefined4 *)((int)this + 0xc);
    uVar9 = 3;
    uVar6 = 4;
    break;
  case (int *)0x4:
    uStack_3 = uVar1;
    piVar5 = makeSequenceJob(&local_a4);
    RefSlot::assignRetaining(&local_104,piVar5);
    FUN_0044bb80(&local_a4);
    local_10c = (undefined4 *)&stack0xfffffed8;
    uVar7 = FUN_0047a130(param_1,STR_kit_coffeebox,STR_kit_coffeebox_soil);
    local_10c = (undefined4 *)&stack0xfffffed4;
    if ((char)uVar7 == '\0') {
      puVar3 = makeUseJob(&local_9c,STR_kit_coffeebox,STR_make_coffee);
      piVar5 = local_104;
      local_10c = (undefined4 *)&stack0xfffffee0;
      _local_4 = CONCAT31(uStack_3,0x1c);
      SequenceJob::append(local_104,(int *)*puVar3);
      piVar4 = &local_9c;
    }
    else {
      local_10c = (undefined4 *)&stack0xfffffed4;
      puVar3 = makeUseJob(&local_34,STR_kit_coffeebox_soil,STR_make_coffee);
      piVar5 = local_104;
      local_10c = (undefined4 *)&stack0xfffffee0;
      _local_4 = CONCAT31(uStack_3,0x1b);
      SequenceJob::append(local_104,(int *)*puVar3);
      piVar4 = &local_34;
    }
    FUN_0044bb80(piVar4);
    local_10c = (undefined4 *)&stack0xfffffed8;
    Actor::queueJob(param_2,piVar5,param_1,'\0');
    uVar7 = *(undefined4 *)((int)this + 0xc);
    uVar9 = 3;
    uVar6 = 5;
    break;
  case (int *)0x5:
    uStack_3 = uVar1;
    piVar5 = makeSequenceJob(&local_54);
    RefSlot::assignRetaining(&local_104,piVar5);
    FUN_0044bb80(&local_54);
    local_10c = (undefined4 *)&stack0xfffffed8;
    uVar7 = FUN_0047a130(param_1,STR_kit_coffeebox,STR_kit_coffeebox_soil);
    if ((char)uVar7 == '\0') {
      local_10c = (undefined4 *)&stack0xfffffed4;
      puVar3 = makeUseJob(&local_f4,STR_neighbor,STR_drink_coffee);
      piVar5 = local_104;
      local_10c = (undefined4 *)&stack0xfffffee0;
      SequenceJob::append(local_104,(int *)*puVar3);
      FUN_0044bb80(&local_f4);
      local_10c = (undefined4 *)&stack0xfffffed8;
      Actor::queueJob(param_2,piVar5,param_1,'\0');
      local_10c = (undefined4 *)&stack0xfffffee0;
      uVar7 = Level_Suntan::areBothEwersAbsent(param_1);
      uVar9 = 3;
      if ((char)uVar7 == '\0') {
        uVar7 = *(undefined4 *)((int)this + 0xc);
        uVar6 = 9;
      }
      else {
        uVar7 = *(undefined4 *)((int)this + 0xc);
        uVar6 = 7;
      }
    }
    else {
      piVar4 = makeFunctionCallbackJob(&local_94,FUN_0047b350);
      piVar5 = local_104;
      local_10c = (undefined4 *)&stack0xfffffee0;
      SequenceJob::append(local_104,(int *)*piVar4);
      FUN_0044bb80(&local_94);
      local_10c = (undefined4 *)&stack0xfffffed4;
      puVar3 = makeUseJob(&local_14,STR_neighbor,STR_drink_soil_coffee);
      local_10c = (undefined4 *)&stack0xfffffee0;
      SequenceJob::append(piVar5,(int *)*puVar3);
      FUN_0044bb80(&local_14);
      local_10c = (undefined4 *)&stack0xfffffed0;
      piVar4 = makeTrickReactionJobWithAction(&local_f8);
      local_10c = (undefined4 *)&stack0xfffffee0;
      SequenceJob::append(piVar5,(int *)*piVar4);
      FUN_0044bb80(&local_f8);
      piVar4 = FUN_00451de0(&local_4c,&STR_kit_coffeebox_soil,&STR_kit_coffeebox);
      RefSlot::assignRetaining(&local_100,piVar4);
      FUN_0044bb80(&local_4c);
      local_10c = (undefined4 *)&stack0xfffffee0;
      piVar4 = makeCallbackJob(&local_84);
      local_10c = (undefined4 *)&stack0xfffffee0;
      SequenceJob::append(piVar5,(int *)*piVar4);
      FUN_0044bb80(&local_84);
      local_10c = (undefined4 *)&stack0xfffffed8;
      Actor::queueJob(param_2,piVar5,param_1,'\0');
      uVar7 = *(undefined4 *)((int)this + 0xc);
      uVar9 = 3;
      uVar6 = 6;
    }
    break;
  case (int *)0x6:
    local_fc = &stack0xfffffed8;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_toothbrush,(int *)0x0,(int *)0x0);
    *(undefined4 *)((int)param_2 + 0x38) = 3;
    local_10c = (undefined4 *)&stack0xfffffed4;
    FUN_0047a0b0(&local_f0,param_1,STR_toi_toothbrushset);
    local_10c = (undefined4 *)&stack0xfffffed4;
    FUN_00479da0(param_1,param_2);
    FUN_0044bb80(&local_f0);
    uVar7 = *(undefined4 *)((int)this + 0xc);
    uVar9 = 6;
    uVar6 = 2;
    break;
  case (int *)0x7:
    local_fc = &stack0xfffffed8;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_foldingchair,(int *)0x0,(int *)0x0);
    local_10c = (undefined4 *)&stack0xfffffed4;
    FUN_00479da0(param_1,param_2);
    uVar7 = *(undefined4 *)((int)this + 0xc);
    uVar9 = 7;
    uVar6 = 8;
    break;
  case (int *)0x8:
    local_fc = &stack0xfffffee0;
    local_10c = (undefined4 *)&stack0xfffffedc;
    uStack_3 = uVar1;
    Level_Suntan::queueEwerSequence(param_1,param_2);
    uVar7 = *(undefined4 *)((int)this + 0xc);
    uVar9 = 7;
    uVar6 = 9;
    break;
  case (int *)0x9:
    local_fc = &stack0xfffffed8;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_foldingchair,(int *)0x0,(int *)0x0);
    local_10c = (undefined4 *)&stack0xfffffed4;
    FUN_00479da0(param_1,param_2);
    uVar7 = *(undefined4 *)((int)this + 0xc);
    uVar9 = 9;
    uVar6 = 10;
    break;
  case (int *)0xa:
    local_fc = &stack0xfffffee0;
    local_10c = (undefined4 *)&stack0xfffffed8;
    uStack_3 = uVar1;
    uVar7 = FUN_0047a130(param_1,STR_bal_foldingchair,STR_bal_foldingchair_pins);
    if ((char)uVar7 != '\0') {
      piVar5 = makeSequenceJob(&local_e8);
      RefSlot::assignRetaining(&local_104,piVar5);
      FUN_0044bb80(&local_e8);
      piVar4 = makeFunctionCallbackJob(&local_e0,FUN_0047b350);
      piVar5 = local_104;
      local_10c = (undefined4 *)&stack0xfffffee0;
      SequenceJob::append(local_104,(int *)*piVar4);
      FUN_0044bb80(&local_e0);
      local_10c = (undefined4 *)&stack0xfffffed4;
      puVar3 = makeUseJob(&local_d8,STR_bal_foldingchair_pins,STR_sunbath);
      local_10c = (undefined4 *)&stack0xfffffee0;
      SequenceJob::append(piVar5,(int *)*puVar3);
      FUN_0044bb80(&local_d8);
      local_10c = (undefined4 *)&stack0xfffffed4;
      puVar3 = makeUseJob(&local_d0,STR_neighbor,STR_hurt);
      local_10c = (undefined4 *)&stack0xfffffee0;
      SequenceJob::append(piVar5,(int *)*puVar3);
      FUN_0044bb80(&local_d0);
      local_10c = (undefined4 *)&stack0xfffffed8;
      piVar4 = makeTrickReactionJob(&local_c8);
      local_10c = (undefined4 *)&stack0xfffffee0;
      SequenceJob::append(piVar5,(int *)*piVar4);
      FUN_0044bb80(&local_c8);
      local_10c = (undefined4 *)&stack0xfffffecc;
      AddRepairJobs(param_1,param_2,piVar5,STR_bal_foldingchair_pins);
      local_10c = (undefined4 *)&stack0xfffffed8;
      Actor::queueJob(param_2,piVar5,param_1,'\0');
    }
    uVar7 = *(undefined4 *)((int)this + 0xc);
    uVar9 = 9;
    uVar6 = 0xb;
    break;
  case (int *)0xb:
    uVar9 = 9;
    uVar7 = 0xb;
    uVar6 = 0xc;
    break;
  case (int *)0xc:
    uStack_3 = uVar1;
    piVar5 = makeSequenceJob(&local_c0);
    RefSlot::assignRetaining(&local_104,piVar5);
    FUN_0044bb80(&local_c0);
    local_10c = (undefined4 *)&stack0xfffffed8;
    uVar7 = FUN_0047a130(param_1,STR_bal_sunshade,STR_bal_sunshade_closed);
    if ((char)uVar7 == '\0') {
      local_10c = (undefined4 *)&stack0xfffffed4;
      puVar3 = makeUseJob(&local_78,STR_bal_foldingchair,STR_sunbath);
      piVar5 = local_104;
      local_10c = (undefined4 *)&stack0xfffffee0;
      _local_4 = CONCAT31(uStack_3,0x33);
      SequenceJob::append(local_104,(int *)*puVar3);
      piVar4 = &local_78;
    }
    else {
      local_10c = (undefined4 *)&stack0xfffffed8;
      uVar7 = FUN_0047a130(param_1,STR_bal_suncream,STR_bal_suncream_sweet);
      if ((char)uVar7 == '\0') {
        local_10c = (undefined4 *)&stack0xfffffed4;
        puVar3 = makeUseJob(&local_80,STR_bal_foldingchair,STR_sunbath_cream);
        piVar5 = local_104;
        local_10c = (undefined4 *)&stack0xfffffee0;
        _local_4 = CONCAT31(uStack_3,0x32);
        SequenceJob::append(local_104,(int *)*puVar3);
        piVar4 = &local_80;
      }
      else {
        piVar4 = makeFunctionCallbackJob(&local_b8,FUN_0047b350);
        piVar5 = local_104;
        local_10c = (undefined4 *)&stack0xfffffee0;
        SequenceJob::append(local_104,(int *)*piVar4);
        FUN_0044bb80(&local_b8);
        local_10c = (undefined4 *)&stack0xfffffed4;
        puVar3 = makeUseJob(&local_b0,STR_bal_foldingchair,STR_sunbath_cream_sweet);
        local_10c = (undefined4 *)&stack0xfffffee0;
        SequenceJob::append(piVar5,(int *)*puVar3);
        FUN_0044bb80(&local_b0);
        local_10c = (undefined4 *)&stack0xfffffed4;
        puVar3 = makeUseJob(&local_a8,STR_bal_foldingchair,STR_beeattack);
        local_10c = (undefined4 *)&stack0xfffffee0;
        SequenceJob::append(piVar5,(int *)*puVar3);
        FUN_0044bb80(&local_a8);
        local_10c = (undefined4 *)&stack0xfffffed4;
        puVar3 = makeUseJob(&local_a0,STR_neighbor,STR_hurt);
        local_10c = (undefined4 *)&stack0xfffffee0;
        SequenceJob::append(piVar5,(int *)*puVar3);
        FUN_0044bb80(&local_a0);
        local_10c = (undefined4 *)&stack0xfffffed8;
        piVar4 = makeTrickReactionJob(&local_98);
        local_10c = (undefined4 *)&stack0xfffffee0;
        SequenceJob::append(piVar5,(int *)*piVar4);
        FUN_0044bb80(&local_98);
        piVar4 = FUN_00451de0(&local_90,&STR_bal_suncream_sweet,&STR_bal_suncream);
        RefSlot::assignRetaining(&local_100,piVar4);
        FUN_0044bb80(&local_90);
        local_10c = (undefined4 *)&stack0xfffffee0;
        piVar4 = makeCallbackJob(&local_88);
        local_10c = (undefined4 *)&stack0xfffffee0;
        _local_4 = CONCAT31(uStack_3,0x31);
        SequenceJob::append(piVar5,(int *)*piVar4);
        piVar4 = &local_88;
      }
    }
    FUN_0044bb80(piVar4);
    local_10c = (undefined4 *)&stack0xfffffed8;
    Actor::queueJob(param_2,piVar5,param_1,'\0');
    uVar9 = 9;
    if (*(char *)((int)this + 0x1d) == '\0') {
      uVar7 = *(undefined4 *)((int)this + 0xc);
      uVar6 = 0xd;
    }
    else {
      uVar7 = *(undefined4 *)((int)this + 0xc);
      uVar6 = 3;
    }
    break;
  case (int *)0xd:
    local_fc = &stack0xfffffed8;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_ewer,(int *)0x0,(int *)0x0);
    local_10c = (undefined4 *)&stack0xfffffed4;
    FUN_00479da0(param_1,param_2);
    uVar7 = *(undefined4 *)((int)this + 0xc);
    uVar9 = 0xd;
    uVar6 = 0xe;
    break;
  case (int *)0xe:
    local_fc = &stack0xfffffed8;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_ewer,(int *)0x0,(int *)0x0);
    local_108 = &stack0xfffffed8;
    FUN_0047a0b0((int *)&local_10c,param_1,STR_bal_ewer);
    local_108 = &stack0xfffffedc;
    bVar2 = wstring_equals(local_10c,STR_bal_ewer_poisoned);
    *(bool *)((int)this + 0x1c) = bVar2;
    piVar5 = makeSequenceJob(&local_70);
    RefSlot::assignRetaining(&local_104,piVar5);
    FUN_0044bb80(&local_70);
    local_108 = &stack0xfffffed4;
    puVar3 = makeUseJob(&local_68,STR_neighbor,STR_take_low);
    piVar5 = local_104;
    local_108 = &stack0xfffffee0;
    SequenceJob::append(local_104,(int *)*puVar3);
    FUN_0044bb80(&local_68);
    piVar4 = FUN_00451e80(&local_60,&local_10c);
    RefSlot::assignRetaining(&local_100,piVar4);
    FUN_0044bb80(&local_60);
    local_108 = &stack0xfffffee0;
    piVar4 = makeCallbackJob(&local_58);
    local_108 = &stack0xfffffee0;
    SequenceJob::append(piVar5,(int *)*piVar4);
    FUN_0044bb80(&local_58);
    local_108 = &stack0xfffffed8;
    Actor::queueJob(param_2,piVar5,param_1,'\0');
    ScriptState::setStateResumeAndAux(this,0xf,*(undefined4 *)((int)this + 0xc),0xd);
    piVar4 = (int *)FUN_0044bb80((int *)&local_10c);
    uVar1 = uStack_3;
    goto switchD_0045cb3c_default;
  case (int *)0xf:
    local_108 = &stack0xfffffed8;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_flower,(int *)0x0,(int *)0x0);
    local_108 = &stack0xfffffed4;
    FUN_00479da0(param_1,param_2);
    uVar7 = *(undefined4 *)((int)this + 0xc);
    uVar9 = 0xf;
    uVar6 = 0x10;
    break;
  case (int *)0x10:
    uStack_3 = uVar1;
    piVar5 = makeSequenceJob(&local_50);
    RefSlot::assignRetaining(&local_104,piVar5);
    FUN_0044bb80(&local_50);
    if (*(char *)((int)this + 0x1c) == '\0') {
      local_108 = &stack0xfffffed4;
      puVar3 = makeUseJob(&local_20,STR_neighbor,STR_water);
      piVar5 = local_104;
      local_108 = &stack0xfffffee0;
      SequenceJob::append(local_104,(int *)*puVar3);
      FUN_0044bb80(&local_20);
      uVar7 = *(undefined4 *)((int)this + 0xc);
      uVar9 = 0x11;
    }
    else {
      piVar4 = makeFunctionCallbackJob(&local_48,FUN_0047b350);
      piVar5 = local_104;
      local_108 = &stack0xfffffee0;
      SequenceJob::append(local_104,(int *)*piVar4);
      FUN_0044bb80(&local_48);
      local_108 = &stack0xfffffed4;
      puVar3 = makeUseJob(&local_40,STR_neighbor,STR_water_to_death);
      local_108 = &stack0xfffffee0;
      SequenceJob::append(piVar5,(int *)*puVar3);
      FUN_0044bb80(&local_40);
      piVar4 = FUN_00451de0(&local_38,&STR_anc_flower,&STR_anc_deadflower);
      RefSlot::assignRetaining(&local_100,piVar4);
      FUN_0044bb80(&local_38);
      local_108 = &stack0xfffffee0;
      piVar4 = makeCallbackJob(&local_30);
      local_108 = &stack0xfffffee0;
      SequenceJob::append(piVar5,(int *)*piVar4);
      FUN_0044bb80(&local_30);
      local_108 = &stack0xfffffed8;
      piVar4 = makeTrickReactionJob(&local_28);
      local_108 = &stack0xfffffee0;
      SequenceJob::append(piVar5,(int *)*piVar4);
      FUN_0044bb80(&local_28);
      uVar7 = *(undefined4 *)((int)this + 0xc);
      *(undefined1 *)((int)this + 0x1d) = 1;
      uVar9 = 3;
    }
    ScriptState::setStateResumeAndAux(this,uVar9,uVar7,0xf);
    local_108 = &stack0xfffffed8;
    piVar4 = (int *)Actor::queueJob(param_2,piVar5,param_1,'\0');
    uVar1 = uStack_3;
    goto switchD_0045cb3c_default;
  case (int *)0x11:
    local_108 = &stack0xfffffed8;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_ewer,(int *)0x0,(int *)0x0);
    local_108 = &stack0xfffffed4;
    FUN_00479da0(param_1,param_2);
    uVar7 = *(undefined4 *)((int)this + 0xc);
    uVar9 = 0x11;
    uVar6 = 0x12;
    break;
  case (int *)0x12:
    local_108 = &stack0xfffffedc;
    uStack_3 = uVar1;
    Level_Suntan::queueEwerSequence(param_1,param_2);
    uVar7 = *(undefined4 *)((int)this + 0xc);
    uVar9 = 0x11;
    uVar6 = 3;
    break;
  case (int *)0x13:
    local_108 = &stack0xfffffed8;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_noise,(int *)0x0,(int *)0x0);
    local_108 = &stack0xfffffedc;
    (**(code **)(*param_1 + 0x20))();
    cVar8 = '\0';
    local_108 = &stack0xfffffedc;
    *(undefined4 *)((int)param_2 + 0x38) = 2;
    local_10c = (undefined4 *)&stack0xfffffed8;
    piVar4 = makeWalkToRoomJob((int *)&local_fc);
    local_108 = &stack0xfffffed8;
    Actor::queueJob(param_2,(int *)*piVar4,param_1,cVar8);
    FUN_0044bb80((int *)&local_fc);
    uVar9 = *(undefined4 *)((int)this + 0x14);
    uVar7 = 0x13;
    uVar6 = 0x14;
    break;
  case (int *)0x14:
    local_108 = &stack0xfffffed8;
    uStack_3 = uVar1;
    FUN_0047a690(param_1,param_2);
    uVar9 = *(undefined4 *)((int)this + 0x14);
    uVar7 = 0x15;
    uVar6 = 0x15;
    break;
  case (int *)0x15:
    uVar6 = *(undefined4 *)((int)this + 0x14);
    uVar7 = uVar6;
    uVar9 = uVar6;
    uStack_3 = uVar1;
    break;
  case (int *)0x16:
    param_1[0x20] = 1;
    piVar4 = param_1;
    uVar1 = uStack_3;
  default:
    goto switchD_0045cb3c_default;
  }
  piVar4 = (int *)ScriptState::setStateResumeAndAux(this,uVar6,uVar7,uVar9);
  uVar1 = uStack_3;
switchD_0045cb3c_default:
  uStack_3 = uVar1;
  if (local_100 != (int *)0x0) {
    piVar4 = (int *)(**(code **)(*local_100 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,1);
  if (piVar5 != (int *)0x0) {
    piVar4 = (int *)(**(code **)(*piVar5 + 4))();
  }
  return (uint)piVar4 & 0xffffff00;
}

// ===== 0x45e5a0  create_Level_Suntan  (155 байт)  [high: создатель класса из LevelFactory::createLevel]
undefined4 * __cdecl create_Level_Suntan(undefined4 *param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(0x24);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    Level_Suntan::initFields(piVar1);
    *piVar1 = (int)&PTR_FUN_004e3130;
    piVar1[8] = 0;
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

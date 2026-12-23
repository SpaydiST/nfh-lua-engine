// Скрипты уровня; создатели: fitness
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x462c50–0x4651f0, функций: 8.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x462c50  AlarmState::isActiveFitnessBarbecue  (24 байт)  [high: Level_Fitness.cpp:7. AL = (+0x0c в 21..23); проверки STR_alarm в 0x462ea0/0x45f760/0x462e20/0x45f940]
int __fastcall AlarmState::isActiveFitnessBarbecue(int param_1)

{
  int iVar1;
  uint3 uVar2;
  
  iVar1 = *(int *)(param_1 + 0xc);
  uVar2 = (uint3)((uint)iVar1 >> 8);
  if (((iVar1 != 0x15) && (iVar1 != 0x16)) && (iVar1 != 0x17)) {
    return (uint)uVar2 << 8;
  }
  return CONCAT31(uVar2,1);
}

// ===== 0x462c70  Level_Fitness::initFields  (36 байт)  [high: Level_Fitness.cpp:22. 0x4651f0 create_Level_Fitness: new(0x24) → инициализация с PTR_LAB_004e3d24 → PTR_FUN_004e3d3c]
void __fastcall Level_Fitness::initFields(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[2] = 1;
  *param_1 = &PTR_LAB_004e3d24;
  param_1[6] = 0;
  param_1[3] = 0;
  param_1[5] = 0;
  param_1[4] = 0;
  *(undefined1 *)(param_1 + 7) = 0;
  return;
}

// ===== 0x462ca0  Level_Fitness::positionNeighborAtFrontOutside  (235 байт)  [medium: Level_Fitness.cpp:37. callback из 0x462ea0; STR_fro → STR_fro_outside → 0x445aa0 со STR_neighbor → 0x437550]
void __cdecl Level_Fitness::positionNeighborAtFrontOutside(void *param_1,void *param_2)

{
  int *piVar1;
  undefined4 *puVar2;
  int *local_20;
  int *local_1c;
  undefined1 *local_18;
  int local_14 [2];
  
  local_1c = (int *)&stack0xffffffd4;
  local_20 = (int *)&stack0xffffffd0;
  World::setObjectRoomAndNotify(param_1,param_2,STR_fro);
  local_18 = &stack0xffffffd4;
  local_4._0_1_ = 2;
  puVar2 = STR_fro_outside;
  piVar1 = FUN_00418130(param_1,(int *)&local_20);
  local_4._0_1_ = 4;
  Level::findGLObject((void *)*piVar1,&local_1c,puVar2);
  local_4._0_1_ = 6;
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
  }
  local_18 = &stack0xffffffd4;
  local_20 = (int *)0x0;
  GLObject::getHotspotPosition(local_1c,local_14,STR_neighbor);
  local_18 = &stack0xffffffd0;
  World::setObjectPositionAndNotify(param_2,local_14);
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  return;
}

// ===== 0x462d90  Level_Fitness::queueDogWakeup  (141 байт)  [high: Level_Fitness.cpp:72. 0x462ea0 передаёт callback в 0x47c6c0; вызов ScriptQueue::sendBehavior с wakeup/dog/neighbor]
void __cdecl Level_Fitness::queueDogWakeup(void *param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  int *local_1c;
  undefined1 *local_18;
  undefined1 *local_14;
  undefined1 *local_10;
  
  local_18 = &stack0xffffffe0;
  local_14 = &stack0xffffffdc;
  local_10 = &stack0xffffffd8;
  uStack_3 = 0;
  piVar2 = STR_wakeup;
  puVar3 = STR_dog;
  puVar4 = STR_neighbor;
  piVar1 = FUN_00424150(param_1,(int *)&local_1c);
  ScriptQueue::sendBehavior((void *)*piVar1,piVar2,puVar3,puVar4);
  _local_4 = CONCAT31(uStack_3,1);
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  return;
}

// ===== 0x462e20  Level_Fitness::acceptAlarmTrigger  (124 байт)  [medium: Level_Fitness.cpp:101. AL = 0 только для STR_alarm при 0x462c50(this) != 0 по младшему байту; иначе AL = 1; класс по окружению]
uint __thiscall Level_Fitness::acceptAlarmTrigger(void *this,undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  bool bVar1;
  undefined3 extraout_var;
  uint uVar2;
  
  bVar1 = wstring_equals(param_3,STR_alarm);
  uVar2 = CONCAT31(extraout_var,bVar1);
  if (bVar1) {
    uVar2 = AlarmState::isActiveFitnessBarbecue((int)this);
    if ((char)uVar2 != '\0') {
      return uVar2 & 0xffffff00;
    }
  }
  return CONCAT31((int3)(uVar2 >> 8),1);
}

// ===== 0x462ea0  onBehavior_462ea0  (1989 байт)  [medium: сравнивает: skate, alarm]
void __thiscall
onBehavior_462ea0(void *this,void *param_1,void *param_2,undefined4 *param_3,int *param_4,int *param_5)

{
  bool bVar1;
  undefined4 uVar2;
  int *piVar3;
  int *piVar4;
  undefined4 *puVar5;
  int iVar6;
  void *this_00;
  int *piVar7;
  int *local_28;
  int *local_24;
  int *local_20;
  int *piStack_1c;
  int *local_18;
  int *local_14;
  void *local_10;
  
  piVar7 = (int *)0x0;
  local_14 = (int *)0x0;
  local_28 = (int *)0x0;
  local_24 = (int *)0x0;
  uStack_3 = 0;
  local_10 = this;
  if (((uint)param_5 & 0x100) == 0) {
    local_18 = (int *)&stack0xffffffc4;
    uStack_3 = 0;
    piVar3 = param_4;
    piVar4 = FUN_00418130(param_1,(int *)&local_20);
    Level::findGLObject((void *)*piVar4,&param_5,piVar3);
    if (local_20 != (int *)0x0) {
      (**(code **)(*local_20 + 4))();
    }
    local_20 = (int *)0x0;
    FUN_00422c40(param_5 != (int *)0x0,"Level_Fitness::handleTrigger : Object not found");
    piVar3 = GLObject::getRoom(param_5,(int *)&local_18);
    piVar3 = FUN_00418130((void *)*piVar3,(int *)&piStack_1c);
    if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar3)();
    }
    local_24 = (int *)*piVar3;
    if (piStack_1c != (int *)0x0) {
      (**(code **)(*piStack_1c + 4))();
    }
    piStack_1c = (int *)0x0;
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
    local_24 = param_4;
  }
  *(undefined4 *)((int)this + 0xc) = *(undefined4 *)((int)this + 0x10);
  param_5 = (int *)&stack0xffffffb8;
  uVar2 = onBehavior_47b930(param_1,param_2,param_3,param_4);
  if ((char)uVar2 == '\0') {
    param_5 = (int *)&stack0xffffffc0;
    bVar1 = wstring_equals(param_3,STR_skate);
    if (bVar1) {
      piVar7 = makeSequenceJob((int *)&param_5);
      if ((undefined4 *)*piVar7 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar7)();
      }
      piVar7 = (int *)*piVar7;
      local_14 = piVar7;
      if (param_5 != (int *)0x0) {
        (**(code **)(*param_5 + 4))();
      }
      piVar3 = makeFunctionCallbackJob((int *)&param_5,FUN_0047b350);
      local_18 = (int *)&stack0xffffffc4;
      SequenceJob::append(piVar7,(int *)*piVar3);
      if (param_5 != (int *)0x0) {
        (**(code **)(*param_5 + 4))();
      }
      piVar3 = FUN_00451e80(&param_5,&STR_kit_skate);
      if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar3)();
      }
      piVar3 = (int *)*piVar3;
      if (param_5 != (int *)0x0) {
        (**(code **)(*param_5 + 4))();
      }
      param_5 = (int *)&stack0xffffffc4;
      piVar4 = makeCallbackJob((int *)&param_5);
      local_18 = (int *)&stack0xffffffc4;
      SequenceJob::append(piVar7,(int *)*piVar4);
      if (param_5 != (int *)0x0) {
        (**(code **)(*param_5 + 4))();
      }
      param_5 = (int *)&DAT_000005;
      piVar4 = FUN_0045f6b0(&local_18,&param_5);
      _local_4 = CONCAT31(uStack_3,0x12);
      if ((undefined4 *)*piVar4 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar4)();
      }
      if (piVar3 != (int *)0x0) {
        (**(code **)(*piVar3 + 4))();
      }
      piVar4 = (int *)*piVar4;
      if (local_18 != (int *)0x0) {
        (**(code **)(*local_18 + 4))();
      }
      param_5 = (int *)&stack0xffffffc4;
      piVar3 = makeCallbackJob((int *)&param_5);
      local_18 = (int *)&stack0xffffffc4;
      SequenceJob::append(piVar7,(int *)*piVar3);
      if (param_5 != (int *)0x0) {
        (**(code **)(*param_5 + 4))();
      }
      piVar3 = makeFunctionCallbackJob((int *)&param_5,Level_Fitness::queueDogWakeup);
      local_18 = (int *)&stack0xffffffc4;
      SequenceJob::append(piVar7,(int *)*piVar3);
      if (param_5 != (int *)0x0) {
        (**(code **)(*param_5 + 4))();
      }
      param_5 = (int *)&stack0xffffffb8;
      makeUseJob(&piStack_1c,STR_kit_window,STR_fallout);
      param_5 = (int *)&stack0xffffffc0;
      local_18 = (int *)&stack0xffffffbc;
      piVar3 = create_ApproachJobWithContinuation((int *)&param_5);
      local_18 = (int *)&stack0xffffffc4;
      SequenceJob::append(piVar7,(int *)*piVar3);
      if (param_5 != (int *)0x0) {
        (**(code **)(*param_5 + 4))();
      }
      puVar5 = makeTimedWaitJob(&param_5,0xc,0,2);
      local_18 = (int *)&stack0xffffffc4;
      SequenceJob::append(piVar7,(int *)*puVar5);
      if (param_5 != (int *)0x0) {
        (**(code **)(*param_5 + 4))();
      }
      piVar3 = makeFunctionCallbackJob((int *)&param_5,Level_Fitness::positionNeighborAtFrontOutside);
      local_18 = (int *)&stack0xffffffc4;
      SequenceJob::append(piVar7,(int *)*piVar3);
      if (param_5 != (int *)0x0) {
        (**(code **)(*param_5 + 4))();
      }
      param_5 = (int *)&stack0xffffffbc;
      piVar3 = makeTrickReactionJob((int *)&param_5);
      local_18 = (int *)&stack0xffffffc4;
      SequenceJob::append(piVar7,(int *)*piVar3);
      if (param_5 != (int *)0x0) {
        (**(code **)(*param_5 + 4))();
      }
      param_5 = (int *)0x2;
      piVar3 = FUN_0045f6b0(&local_18,&param_5);
      _local_4 = CONCAT31(uStack_3,0x1a);
      if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar3)();
      }
      if (piVar4 != (int *)0x0) {
        (**(code **)(*piVar4 + 4))();
      }
      piVar3 = (int *)*piVar3;
      if (local_18 != (int *)0x0) {
        (**(code **)(*local_18 + 4))();
      }
      param_5 = (int *)&stack0xffffffc4;
      piVar4 = makeCallbackJob((int *)&param_5);
      local_18 = (int *)&stack0xffffffc4;
      SequenceJob::append(piVar7,(int *)*piVar4);
      if (param_5 != (int *)0x0) {
        (**(code **)(*param_5 + 4))();
      }
      param_5 = (int *)&stack0xffffffc0;
      piVar4 = create_ApproachJob((int *)&param_5);
      local_18 = (int *)&stack0xffffffc4;
      SequenceJob::append(piVar7,(int *)*piVar4);
      if (param_5 != (int *)0x0) {
        (**(code **)(*param_5 + 4))();
      }
      param_5 = (int *)0x0;
      local_28 = FUN_0045f6b0(&local_18,&param_5);
      _local_4 = CONCAT31(uStack_3,0x1d);
      if ((undefined4 *)*local_28 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*local_28)();
      }
      if (piVar3 != (int *)0x0) {
        (**(code **)(*piVar3 + 4))();
      }
      local_28 = (int *)*local_28;
      if (local_18 != (int *)0x0) {
        (**(code **)(*local_18 + 4))();
      }
      param_5 = (int *)&stack0xffffffc4;
      piVar3 = makeCallbackJob((int *)&param_5);
      local_18 = (int *)&stack0xffffffc4;
      SequenceJob::append(piVar7,(int *)*piVar3);
      if (param_5 != (int *)0x0) {
        (**(code **)(*param_5 + 4))();
      }
      param_5 = (int *)&stack0xffffffbc;
      local_18 = (int *)&stack0xffffffb8;
      puVar5 = makeUseJob(&param_5,STR_neighbor,STR_wheeze);
      local_18 = (int *)&stack0xffffffc4;
      SequenceJob::append(piVar7,(int *)*puVar5);
      if (param_5 != (int *)0x0) {
        (**(code **)(*param_5 + 4))();
      }
      piVar3 = FUN_00413f70((int *)&local_18,L"shout2");
      local_20 = (int *)&stack0xffffffb8;
      puVar5 = makeUseJob(&param_5,STR_neighbor,(undefined4 *)*piVar3);
      local_20 = (int *)&stack0xffffffc4;
      SequenceJob::append(piVar7,(int *)*puVar5);
      if (param_5 != (int *)0x0) {
        (**(code **)(*param_5 + 4))();
      }
      param_5 = (int *)0x0;
      if (local_18 != (int *)0x0) {
        (**(code **)(*local_18 + 4))();
      }
      piVar3 = makeFunctionCallbackJob((int *)&param_5,markLevelModeDirty);
      local_18 = (int *)&stack0xffffffc4;
      SequenceJob::append(piVar7,(int *)*piVar3);
      if (param_5 != (int *)0x0) {
        (**(code **)(*param_5 + 4))();
      }
      param_5 = (int *)&stack0xffffffbc;
      Actor::queueJob(param_2,piVar7,param_1,'\0');
      uVar2 = *(undefined4 *)((int)local_10 + 0x14);
      ScriptState::setStateResumeAndAux(local_10,uVar2,uVar2,uVar2);
      if (piStack_1c != (int *)0x0) {
        (**(code **)(*piStack_1c + 4))();
      }
    }
    else {
      param_5 = (int *)&stack0xffffffc0;
      bVar1 = wstring_equals(param_3,STR_alarm);
      if (bVar1) {
        RefSlot::assignRetaining((void *)((int)this + 0x18),(int *)&local_24);
        iVar6 = AlarmState::isActiveFitnessBarbecue((int)this);
        if ((char)iVar6 == '\0') {
          ScriptState::setStateResumeAndAux(this_00,0x15,0x15,*(undefined4 *)((int)this + 0x14));
        }
      }
    }
  }
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  if (local_28 != (int *)0x0) {
    (**(code **)(*local_28 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,3);
  if (piVar7 != (int *)0x0) {
    (**(code **)(*piVar7 + 4))();
  }
  return;
}

// ===== 0x463670  Level_Fitness::run  (6932 байт)  [high: слот 2 vtable = run]
uint __thiscall Level_Fitness::run(void *this,int *param_1,void *param_2)

{
  undefined3 uVar1;
  bool bVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  int *piVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  char cVar9;
  int iVar10;
  int *local_104;
  int *local_100;
  int *local_fc;
  undefined1 *local_f8;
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
  local_104 = (int *)0x0;
  local_100 = (int *)0x0;
  uStack_3 = 0;
  uVar1 = uStack_3;
  uStack_3 = 0;
  piVar5 = *(int **)((int)this + 0xc);
  switch(*(int **)((int)this + 0xc)) {
  case (int *)0x0:
  case (int *)0x1:
    local_f8 = &stack0xfffffedc;
    World::postNeighborIcon(param_1,STR_book,(int *)0x0,(int *)0x0);
    local_fc = (int *)&stack0xfffffed8;
    FUN_00479da0(param_1,param_2);
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 1;
    iVar7 = 2;
    break;
  case (int *)0x2:
    local_f8 = &stack0xfffffee4;
    FUN_0047a0b0((int *)&local_fc,param_1,STR_wor_book);
    bVar2 = wstring_equals(local_fc,STR_wor_book_replaced);
    *(bool *)((int)this + 0x1c) = bVar2;
    piVar6 = makeSequenceJob(&local_4c);
    RefSlot::assignRetaining(&local_104,piVar6);
    FUN_0044bb80(&local_4c);
    puVar4 = makeUseJob(&local_18,local_fc,STR_take);
    piVar6 = local_104;
    SequenceJob::append(local_104,(int *)*puVar4);
    FUN_0044bb80(&local_18);
    piVar5 = FUN_00451e80(&local_10,&local_fc);
    RefSlot::assignRetaining(&local_100,piVar5);
    FUN_0044bb80(&local_10);
    piVar5 = makeCallbackJob(&local_ec);
    SequenceJob::append(piVar6,(int *)*piVar5);
    FUN_0044bb80(&local_ec);
    Actor::queueJob(param_2,piVar6,param_1,'\0');
    ScriptState::setStateResumeAndAux(this,3,*(undefined4 *)((int)this + 0xc),1);
    piVar5 = (int *)FUN_0044bb80((int *)&local_fc);
    uVar1 = uStack_3;
    goto switchD_004636bc_default;
  case (int *)0x3:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_aquarium,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 3;
    iVar7 = 4;
    break;
  case (int *)0x4:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_7c);
    RefSlot::assignRetaining(&local_104,piVar6);
    FUN_0044bb80(&local_7c);
    uVar3 = FUN_0047a130(param_1,STR_wor_fishfood,STR_wor_fishfood_steroid);
    if ((char)uVar3 == '\0') {
      piVar6 = FUN_00451e80(&local_1c,&STR_wor_fishfood);
      RefSlot::assignRetaining(&local_100,piVar6);
      FUN_0044bb80(&local_1c);
      piVar5 = makeCallbackJob(&local_cc);
      piVar6 = local_104;
      SequenceJob::append(local_104,(int *)*piVar5);
      FUN_0044bb80(&local_cc);
      puVar4 = makeUseJob(&local_6c,STR_wor_aquarium,STR_feed);
      _local_4 = CONCAT31(uStack_3,0x11);
      SequenceJob::append(piVar6,(int *)*puVar4);
      piVar5 = &local_6c;
    }
    else {
      piVar5 = makeFunctionCallbackJob(&local_e4,FUN_0047b350);
      piVar6 = local_104;
      SequenceJob::append(local_104,(int *)*piVar5);
      FUN_0044bb80(&local_e4);
      piVar5 = FUN_00451e80(&local_44,&STR_wor_fishfood_steroid);
      RefSlot::assignRetaining(&local_100,piVar5);
      FUN_0044bb80(&local_44);
      piVar5 = makeCallbackJob(&local_dc);
      SequenceJob::append(piVar6,(int *)*piVar5);
      FUN_0044bb80(&local_dc);
      puVar4 = makeUseJob(&local_74,STR_wor_aquarium,STR_feed_steroid);
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_74);
      piVar5 = makeTrickReactionJob(&local_d4);
      _local_4 = CONCAT31(uStack_3,0xe);
      SequenceJob::append(piVar6,(int *)*piVar5);
      piVar5 = &local_d4;
    }
    FUN_0044bb80(piVar5);
    piVar5 = FUN_00451f10(&local_c4,&STR_wor_fishfood,&STR_wor);
    RefSlot::assignRetaining(&local_100,piVar5);
    FUN_0044bb80(&local_c4);
    piVar5 = makeCallbackJob(&local_3c);
    SequenceJob::append(piVar6,(int *)*piVar5);
    FUN_0044bb80(&local_3c);
    Actor::queueJob(param_2,piVar6,param_1,'\0');
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 3;
    iVar7 = 5;
    break;
  case (int *)0x5:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_yoga_mat,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 5;
    iVar7 = 6;
    break;
  case (int *)0x6:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_bc);
    RefSlot::assignRetaining(&local_104,piVar6);
    FUN_0044bb80(&local_bc);
    if (*(char *)((int)this + 0x1c) == '\0') {
      puVar4 = makeUseJob(&local_ac,STR_lir_mat,STR_make_yoga);
      piVar6 = local_104;
      _local_4 = CONCAT31(uStack_3,0x18);
      SequenceJob::append(local_104,(int *)*puVar4);
      piVar5 = &local_ac;
    }
    else {
      piVar5 = makeFunctionCallbackJob(&local_64,FUN_0047b350);
      piVar6 = local_104;
      SequenceJob::append(local_104,(int *)*piVar5);
      FUN_0044bb80(&local_64);
      puVar4 = makeUseJob(&local_b4,STR_lir_mat,STR_knot_yoga);
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_b4);
      piVar5 = makeTrickReactionJob(&local_24);
      _local_4 = CONCAT31(uStack_3,0x17);
      SequenceJob::append(piVar6,(int *)*piVar5);
      piVar5 = &local_24;
    }
    FUN_0044bb80(piVar5);
    Actor::queueJob(param_2,piVar6,param_1,'\0');
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 5;
    iVar7 = 7;
    break;
  case (int *)0x7:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_book,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 7;
    iVar7 = 8;
    break;
  case (int *)0x8:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_5c);
    RefSlot::assignRetaining(&local_104,piVar6);
    FUN_0044bb80(&local_5c);
    puVar4 = makeUseJob(&local_a4,STR_wor_book,STR_take);
    piVar6 = local_104;
    SequenceJob::append(local_104,(int *)*puVar4);
    FUN_0044bb80(&local_a4);
    piVar5 = FUN_00451f10(&local_34,&STR_wor_book,&STR_wor);
    RefSlot::assignRetaining(&local_100,piVar5);
    FUN_0044bb80(&local_34);
    piVar5 = makeCallbackJob(&local_9c);
    SequenceJob::append(piVar6,(int *)*piVar5);
    FUN_0044bb80(&local_9c);
    Actor::queueJob(param_2,piVar6,param_1,'\0');
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 7;
    iVar7 = 0x13;
    break;
  case (int *)0x9:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_expander,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 9;
    iVar7 = 10;
    break;
  case (int *)0xa:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_54);
    RefSlot::assignRetaining(&local_104,piVar6);
    FUN_0044bb80(&local_54);
    uVar3 = FUN_0047a130(param_1,STR_bas_expander,STR_bas_expander_elastic);
    if ((char)uVar3 == '\0') {
      puVar4 = makeUseJob(&local_f4,STR_bas_expander,STR_train);
      piVar6 = local_104;
      SequenceJob::append(local_104,(int *)*puVar4);
      FUN_0044bb80(&local_f4);
    }
    else {
      piVar5 = makeFunctionCallbackJob(&local_94,FUN_0047b350);
      piVar6 = local_104;
      SequenceJob::append(local_104,(int *)*piVar5);
      FUN_0044bb80(&local_94);
      puVar4 = makeUseJob(&local_14,STR_bas_expander_elastic,STR_train);
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_14);
      piVar5 = makeTrickReactionJob(&local_8c);
      SequenceJob::append(piVar6,(int *)*piVar5);
      FUN_0044bb80(&local_8c);
      AddRepairJobs(param_1,param_2,piVar6,STR_bas_expander_elastic);
    }
    Actor::queueJob(param_2,piVar6,param_1,'\0');
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 9;
    iVar7 = 0x11;
    break;
  case (int *)0xb:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_home_trainer,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 0xb;
    iVar7 = 0xc;
    break;
  case (int *)0xc:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_84);
    RefSlot::assignRetaining(&local_104,piVar6);
    FUN_0044bb80(&local_84);
    uVar3 = FUN_0047a130(param_1,STR_lir_hometrainer,STR_lir_hometrainer_tonged);
    if ((char)uVar3 == '\0') {
      puVar4 = makeUseJob(&local_e0,STR_lir_hometrainer,STR_train);
      piVar6 = local_104;
      SequenceJob::append(local_104,(int *)*puVar4);
      FUN_0044bb80(&local_e0);
    }
    else {
      piVar5 = makeFunctionCallbackJob(&local_2c,FUN_0047b350);
      piVar6 = local_104;
      SequenceJob::append(local_104,(int *)*piVar5);
      FUN_0044bb80(&local_2c);
      puVar4 = makeUseJob(&local_f0,STR_lir_hometrainer_tonged,STR_train);
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_f0);
      piVar5 = makeTrickReactionJob(&local_e8);
      SequenceJob::append(piVar6,(int *)*piVar5);
      FUN_0044bb80(&local_e8);
      AddRepairJobs(param_1,param_2,piVar6,STR_lir_hometrainer_tonged);
    }
    Actor::queueJob(param_2,piVar6,param_1,'\0');
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 0xb;
    iVar7 = 0xd;
    break;
  case (int *)0xd:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_mixer,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 0xd;
    iVar7 = 0xe;
    break;
  case (int *)0xe:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_d8);
    RefSlot::assignRetaining(&local_104,piVar6);
    FUN_0044bb80(&local_d8);
    puVar4 = makeUseJob(&local_d0,STR_kit_mixer,STR_mix);
    piVar6 = local_104;
    SequenceJob::append(local_104,(int *)*puVar4);
    FUN_0044bb80(&local_d0);
    puVar4 = makeUseJob(&local_c8,STR_neighbor,STR_drink);
    SequenceJob::append(piVar6,(int *)*puVar4);
    FUN_0044bb80(&local_c8);
    Actor::queueJob(param_2,piVar6,param_1,'\0');
    iVar10 = 0xd;
    iVar8 = *(int *)((int)this + 0xc);
    iVar7 = 9;
    break;
  case (int *)0xf:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_skipping_rope,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 0xf;
    iVar7 = 0x10;
    break;
  case (int *)0x10:
    uStack_3 = uVar1;
    FUN_0047a0b0((int *)&local_fc,param_1,STR_anc_skippingrope);
    piVar6 = makeSequenceJob(&local_c0);
    RefSlot::assignRetaining(&local_104,piVar6);
    FUN_0044bb80(&local_c0);
    puVar4 = makeUseJob(&local_b8,local_fc,STR_take);
    piVar6 = local_104;
    SequenceJob::append(local_104,(int *)*puVar4);
    FUN_0044bb80(&local_b8);
    piVar5 = FUN_00451e80(&local_b0,&local_fc);
    RefSlot::assignRetaining(&local_100,piVar5);
    FUN_0044bb80(&local_b0);
    piVar5 = makeCallbackJob(&local_a8);
    SequenceJob::append(piVar6,(int *)*piVar5);
    FUN_0044bb80(&local_a8);
    bVar2 = wstring_equals(local_fc,STR_anc_skippingrope_knotted);
    if (bVar2) {
      piVar5 = makeFunctionCallbackJob(&local_a0,FUN_0047b350);
      SequenceJob::append(piVar6,(int *)*piVar5);
      FUN_0044bb80(&local_a0);
      puVar4 = makeUseJob(&local_98,STR_neighbor,STR_skip_knotted_rope);
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_98);
      piVar5 = makeTrickReactionJob(&local_90);
      _local_4 = CONCAT31(uStack_3,0x31);
      SequenceJob::append(piVar6,(int *)*piVar5);
      piVar5 = &local_90;
    }
    else {
      puVar4 = makeUseJob(&local_88,STR_neighbor,STR_skip_rope);
      _local_4 = CONCAT31(uStack_3,0x32);
      SequenceJob::append(piVar6,(int *)*puVar4);
      piVar5 = &local_88;
    }
    FUN_0044bb80(piVar5);
    puVar4 = makeUseJob(&local_80,STR_anc_skippingrope,STR_take);
    SequenceJob::append(piVar6,(int *)*puVar4);
    FUN_0044bb80(&local_80);
    piVar5 = FUN_00451f10(&local_78,&STR_anc_skippingrope,&STR_anc);
    RefSlot::assignRetaining(&local_100,piVar5);
    FUN_0044bb80(&local_78);
    piVar5 = makeCallbackJob(&local_70);
    SequenceJob::append(piVar6,(int *)*piVar5);
    FUN_0044bb80(&local_70);
    Actor::queueJob(param_2,piVar6,param_1,'\0');
    ScriptState::setStateResumeAndAux(this,1,*(undefined4 *)((int)this + 0xc),0xf);
    piVar5 = (int *)FUN_0044bb80((int *)&local_fc);
    uVar1 = uStack_3;
    goto switchD_004636bc_default;
  case (int *)0x11:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_barbell,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 0x11;
    iVar7 = 0x12;
    break;
  case (int *)0x12:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_68);
    RefSlot::assignRetaining(&local_104,piVar6);
    FUN_0044bb80(&local_68);
    uVar3 = FUN_0047a130(param_1,STR_bas_barbell,STR_bas_barbell_sawed);
    if ((char)uVar3 == '\0') {
      puVar4 = makeUseJob(&local_48,STR_bas_barbell,STR_use_barbell);
      piVar6 = local_104;
      SequenceJob::append(local_104,(int *)*puVar4);
      FUN_0044bb80(&local_48);
    }
    else {
      piVar5 = makeFunctionCallbackJob(&local_60,FUN_0047b350);
      piVar6 = local_104;
      SequenceJob::append(local_104,(int *)*piVar5);
      FUN_0044bb80(&local_60);
      puVar4 = makeUseJob(&local_58,STR_bas_barbell_sawed,STR_use_sawed_barbell);
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_58);
      piVar5 = makeTrickReactionJob(&local_50);
      SequenceJob::append(piVar6,(int *)*piVar5);
      FUN_0044bb80(&local_50);
      AddRepairJobs(param_1,param_2,piVar6,STR_bas_barbell_sawed);
    }
    Actor::queueJob(param_2,piVar6,param_1,'\0');
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 0x11;
    iVar7 = 0xf;
    break;
  case (int *)0x13:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_trampoline,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 0x13;
    iVar7 = 0x14;
    break;
  case (int *)0x14:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_40);
    RefSlot::assignRetaining(&local_104,piVar6);
    FUN_0044bb80(&local_40);
    uVar3 = FUN_0047a130(param_1,STR_bed_trampoline,STR_bed_trampoline_elastic);
    if ((char)uVar3 == '\0') {
      puVar4 = makeUseJob(&local_20,STR_bed_trampoline,STR_jump);
      piVar6 = local_104;
      SequenceJob::append(local_104,(int *)*puVar4);
      FUN_0044bb80(&local_20);
    }
    else {
      piVar5 = makeFunctionCallbackJob(&local_38,FUN_0047b350);
      piVar6 = local_104;
      SequenceJob::append(local_104,(int *)*piVar5);
      FUN_0044bb80(&local_38);
      puVar4 = makeUseJob(&local_30,STR_bed_trampoline_elastic,STR_jump);
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_30);
      piVar5 = makeTrickReactionJob(&local_28);
      SequenceJob::append(piVar6,(int *)*piVar5);
      FUN_0044bb80(&local_28);
      AddRepairJobs(param_1,param_2,piVar6,STR_bed_trampoline_elastic);
    }
    Actor::queueJob(param_2,piVar6,param_1,'\0');
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 0x13;
    iVar7 = 0xb;
    break;
  case (int *)0x15:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_noise,(int *)0x0,(int *)0x0);
    (**(code **)(*param_1 + 0x20))();
    cVar9 = '\0';
    *(undefined4 *)((int)param_2 + 0x38) = 2;
    local_fc = (int *)&stack0xfffffedc;
    piVar5 = makeWalkToRoomJob((int *)&local_f8);
    Actor::queueJob(param_2,(int *)*piVar5,param_1,cVar9);
    FUN_0044bb80((int *)&local_f8);
    iVar10 = *(int *)((int)this + 0x14);
    iVar8 = 0x15;
    iVar7 = 0x16;
    break;
  case (int *)0x16:
    uStack_3 = uVar1;
    FUN_0047a690(param_1,param_2);
    iVar10 = *(int *)((int)this + 0x14);
    iVar8 = 0x17;
    iVar7 = 0x17;
    break;
  case (int *)0x17:
    iVar7 = *(int *)((int)this + 0x14);
    iVar8 = iVar7;
    iVar10 = iVar7;
    uStack_3 = uVar1;
    break;
  case (int *)0x18:
    param_1[0x20] = 1;
    piVar5 = param_1;
    uVar1 = uStack_3;
  default:
    goto switchD_004636bc_default;
  }
  piVar5 = (int *)ScriptState::setStateResumeAndAux(this,iVar7,iVar8,iVar10);
  uVar1 = uStack_3;
switchD_004636bc_default:
  uStack_3 = uVar1;
  if (local_100 != (int *)0x0) {
    piVar5 = (int *)(**(code **)(*local_100 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,1);
  if (piVar6 != (int *)0x0) {
    piVar5 = (int *)(**(code **)(*piVar6 + 4))();
  }
  return (uint)piVar5 & 0xffffff00;
}

// ===== 0x4651f0  create_Level_Fitness  (155 байт)  [high: создатель класса из LevelFactory::createLevel]
undefined4 * __cdecl create_Level_Fitness(undefined4 *param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(0x24);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    Level_Fitness::initFields(piVar1);
    *piVar1 = (int)&PTR_FUN_004e3d3c;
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

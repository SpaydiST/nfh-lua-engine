// Скрипты уровня; создатели: pie
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x4617a0–0x462bb0, функций: 5.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x4617a0  Level_Pie::initFields  (33 байт)  [high: Level_Pie.cpp:7. 0x462bb0 create_Level_Pie: new(0x1c) → инициализация с PTR_LAB_004e3ab8 → PTR_FUN_004e3ad0]
void __fastcall Level_Pie::initFields(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[2] = 1;
  *param_1 = &PTR_LAB_004e3ab8;
  param_1[3] = 0;
  param_1[4] = 0;
  *(undefined1 *)(param_1 + 5) = 0;
  *(undefined1 *)((int)param_1 + 0x15) = 0;
  return;
}

// ===== 0x4617d0  Level_Pie::restoreAndDispatchBehavior  (110 байт)  [medium: Level_Pie.cpp:21. +0x0c ← +0x10; затем 0x47e120; форма совпадает с 0x470700; граница модуля выведена из адреса]
void __thiscall
Level_Pie::restoreAndDispatchBehavior(void *this,void *param_1,void *param_2,undefined4 *param_3,undefined4 *param_4)

{
  
  *(undefined4 *)((int)this + 0xc) = *(undefined4 *)((int)this + 0x10);
  onBehavior_47e120(param_1,param_2,param_3,param_4);
  return;
}

// ===== 0x4618b0  FUN_004618b0  (140 байт)
undefined4 * __thiscall FUN_004618b0(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x14);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_004795b0(this_00,(undefined4 *)*param_1,0,0);
    *this_00 = &PTR_FUN_004e3ae8;
    this_00[4] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x461940  Level_Pie::run  (4649 байт)  [high: слот 2 vtable = run]
uint __thiscall Level_Pie::run(void *this,void *param_1,void *param_2)

{
  undefined3 uVar1;
  bool bVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  int *piVar5;
  void *pvVar6;
  int *piVar7;
  int iVar8;
  char cVar9;
  int *local_c8;
  int *local_c4;
  int *local_c0;
  undefined1 *local_bc;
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
  
  piVar7 = (int *)0x0;
  local_c4 = (int *)0x0;
  local_c0 = (int *)0x0;
  uStack_3 = 0;
  uVar1 = uStack_3;
  uStack_3 = 0;
  pvVar6 = *(void **)((int)this + 0xc);
  switch(*(void **)((int)this + 0xc)) {
  case (void *)0x0:
  case (void *)0x1:
    local_bc = &stack0xffffff18;
    World::postNeighborIcon(param_1,STR_applepie,(int *)0x0,(int *)0x0);
    local_c8 = (int *)&stack0xffffff14;
    FUN_00479da0(param_1,param_2);
    uVar3 = *(undefined4 *)((int)this + 0xc);
    iVar8 = 2;
    break;
  case (void *)0x2:
    piVar7 = makeSequenceJob(&local_6c);
    RefSlot::assignRetaining(&local_c4,piVar7);
    FUN_0044bb80(&local_6c);
    local_c8 = (int *)&stack0xffffff14;
    puVar4 = makeUseJob(&local_18,STR_kit_applepie,STR_take);
    piVar7 = local_c4;
    local_c8 = (int *)&stack0xffffff20;
    SequenceJob::append(local_c4,(int *)*puVar4);
    FUN_0044bb80(&local_18);
    local_c8 = (int *)&stack0xffffff18;
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    uVar3 = *(undefined4 *)((int)this + 0xc);
    iVar8 = 3;
    break;
  case (void *)0x3:
    local_bc = &stack0xffffff18;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_microwave,(int *)0x0,(int *)0x0);
    cVar9 = '\0';
    local_c8 = (int *)&stack0xffffff1c;
    *(undefined4 *)((int)param_2 + 0x38) = 6;
    piVar5 = create_ApproachJob(&local_10);
    Actor::queueJob(param_2,(int *)*piVar5,param_1,cVar9);
    FUN_0044bb80(&local_10);
    uVar3 = *(undefined4 *)((int)this + 0xc);
    iVar8 = 4;
    break;
  case (void *)0x4:
    uStack_3 = uVar1;
    piVar7 = makeSequenceJob(&local_24);
    RefSlot::assignRetaining(&local_c4,piVar7);
    FUN_0044bb80(&local_24);
    uVar3 = FUN_0047a130(param_1,STR_kit_microwave,STR_kit_microwavedirty);
    piVar7 = local_c4;
    if ((char)uVar3 != '\0') {
      piVar5 = makeFunctionCallbackJob(&local_ac,FUN_0047b350);
      SequenceJob::append(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_ac);
      piVar5 = makeTrickReactionJob(&local_5c);
      SequenceJob::append(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_5c);
      AddRepairJobs(param_1,param_2,piVar7,STR_kit_microwavedirty);
      piVar5 = FUN_004618b0(&local_a4,&STR_applepie);
      RefSlot::assignRetaining(&local_c0,piVar5);
      FUN_0044bb80(&local_a4);
      piVar5 = makeCallbackJob(&local_34);
      SequenceJob::append(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_34);
    }
    puVar4 = makeUseJob(&local_9c,STR_kit_microwave,STR_put_apple_pie);
    SequenceJob::append(piVar7,(int *)*puVar4);
    FUN_0044bb80(&local_9c);
    puVar4 = makeUseJob(&local_54,STR_kit_microwave,STR_cook);
    SequenceJob::append(piVar7,(int *)*puVar4);
    FUN_0044bb80(&local_54);
    puVar4 = makeUseJob(&local_94,STR_kit_microwave,STR_take_apple_pie);
    SequenceJob::append(piVar7,(int *)*puVar4);
    FUN_0044bb80(&local_94);
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    uVar3 = *(undefined4 *)((int)this + 0xc);
    iVar8 = 5;
    break;
  case (void *)0x5:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_whippedcream,(int *)0x0,(int *)0x0);
    cVar9 = '\0';
    local_c8 = (int *)&stack0xffffff14;
    piVar5 = create_ApproachJob(&local_14);
    Actor::queueJob(param_2,(int *)*piVar5,param_1,cVar9);
    FUN_0044bb80(&local_14);
    uVar3 = *(undefined4 *)((int)this + 0xc);
    iVar8 = 6;
    break;
  case (void *)0x6:
    uStack_3 = uVar1;
    piVar7 = makeSequenceJob(&local_8c);
    RefSlot::assignRetaining(&local_c4,piVar7);
    FUN_0044bb80(&local_8c);
    *(undefined4 *)((int)param_2 + 0x38) = 0;
    FUN_0047a0b0((int *)&local_c8,param_1,STR_kit_whippedcream);
    puVar4 = makeUseJob(&local_4c,local_c8,STR_put_cream);
    piVar7 = local_c4;
    SequenceJob::append(local_c4,(int *)*puVar4);
    FUN_0044bb80(&local_4c);
    bVar2 = wstring_equals(local_c8,STR_kit_foamcream);
    if (bVar2) {
      piVar5 = makeFunctionCallbackJob(&local_84,FUN_0047b350);
      SequenceJob::append(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_84);
      puVar4 = makeUseJob(&local_2c,STR_neighbor,STR_eat_foam);
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_2c);
      piVar5 = makeTrickReactionJob(&local_7c);
      SequenceJob::append(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_7c);
      piVar5 = FUN_00451de0(&local_44,&STR_kit_foamcream,&STR_kit_whippedcream);
      RefSlot::assignRetaining(&local_c0,piVar5);
      FUN_0044bb80(&local_44);
      piVar5 = makeCallbackJob(&local_74);
      _local_4 = CONCAT31(uStack_3,0x1b);
      SequenceJob::append(piVar7,(int *)*piVar5);
      piVar5 = &local_74;
    }
    else {
      puVar4 = makeUseJob(&local_1c,STR_neighbor,STR_eat);
      _local_4 = CONCAT31(uStack_3,0x1c);
      SequenceJob::append(piVar7,(int *)*puVar4);
      piVar5 = &local_1c;
    }
    FUN_0044bb80(piVar5);
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    ScriptState::setStateAndResume(this,7,*(undefined4 *)((int)this + 0xc));
    pvVar6 = (void *)FUN_0044bb80((int *)&local_c8);
    uVar1 = uStack_3;
    goto switchD_0046198c_default;
  case (void *)0x7:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_basin,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    uVar3 = *(undefined4 *)((int)this + 0xc);
    iVar8 = 8;
    break;
  case (void *)0x8:
    uStack_3 = uVar1;
    piVar7 = makeSequenceJob(&local_b8);
    RefSlot::assignRetaining(&local_c4,piVar7);
    FUN_0044bb80(&local_b8);
    FUN_0047a0b0((int *)&local_c8,param_1,STR_toi_aftershave);
    bVar2 = wstring_equals(local_c8,STR_toi_aftershave_glue);
    *(bool *)((int)this + 0x14) = bVar2;
    piVar7 = FUN_00451e80(&local_3c,&local_c8);
    RefSlot::assignRetaining(&local_c0,piVar7);
    FUN_0044bb80(&local_3c);
    piVar5 = makeCallbackJob(&local_64);
    piVar7 = local_c4;
    SequenceJob::append(local_c4,(int *)*piVar5);
    FUN_0044bb80(&local_64);
    puVar4 = makeUseJob(&local_b4,local_c8,STR_take);
    SequenceJob::append(piVar7,(int *)*puVar4);
    FUN_0044bb80(&local_b4);
    piVar5 = FUN_0047a0b0(&local_b0,param_1,STR_toi_grease);
    RefSlot::assignRetaining(&local_c8,piVar5);
    FUN_0044bb80(&local_b0);
    bVar2 = wstring_equals(local_c8,STR_toi_grease_exchanged);
    *(bool *)((int)this + 0x15) = bVar2;
    piVar5 = FUN_00451e80(&local_a8,&local_c8);
    RefSlot::assignRetaining(&local_c0,piVar5);
    FUN_0044bb80(&local_a8);
    piVar5 = makeCallbackJob(&local_a0);
    SequenceJob::append(piVar7,(int *)*piVar5);
    FUN_0044bb80(&local_a0);
    puVar4 = makeUseJob(&local_98,local_c8,STR_take);
    SequenceJob::append(piVar7,(int *)*puVar4);
    FUN_0044bb80(&local_98);
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    ScriptState::setStateAndResume(this,9,*(undefined4 *)((int)this + 0xc));
    pvVar6 = (void *)FUN_0044bb80((int *)&local_c8);
    uVar1 = uStack_3;
    goto switchD_0046198c_default;
  case (void *)0x9:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_basin,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    uVar3 = *(undefined4 *)((int)this + 0xc);
    iVar8 = 10;
    break;
  case (void *)0xa:
    uStack_3 = uVar1;
    piVar7 = makeSequenceJob(&local_90);
    RefSlot::assignRetaining(&local_c4,piVar7);
    FUN_0044bb80(&local_90);
    if (*(char *)((int)this + 0x14) == '\0') {
      puVar4 = makeUseJob(&local_70,STR_toi_basin,STR_shave);
      piVar7 = local_c4;
      SequenceJob::append(local_c4,(int *)*puVar4);
      _local_4 = CONCAT31(uStack_3,3);
      FUN_0044bb80(&local_70);
    }
    else {
      piVar5 = makeFunctionCallbackJob(&local_88,FUN_0047b350);
      piVar7 = local_c4;
      SequenceJob::append(local_c4,(int *)*piVar5);
      FUN_0044bb80(&local_88);
      puVar4 = makeUseJob(&local_80,STR_toi_basin,STR_shave_glue);
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_80);
      piVar5 = makeTrickReactionJob(&local_78);
      SequenceJob::append(piVar7,(int *)*piVar5);
      _local_4 = CONCAT31(uStack_3,3);
      FUN_0044bb80(&local_78);
      *(undefined1 *)((int)this + 0x14) = 0;
    }
    if (*(char *)((int)this + 0x15) == '\0') {
      puVar4 = makeUseJob(&local_50,STR_toi_basin,STR_grease_hair);
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_50);
    }
    else {
      piVar5 = makeFunctionCallbackJob(&local_68,FUN_0047b350);
      SequenceJob::append(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_68);
      puVar4 = makeUseJob(&local_60,STR_toi_basin,STR_grow_hair);
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_60);
      piVar5 = makeTrickReactionJob(&local_58);
      SequenceJob::append(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_58);
      *(undefined1 *)((int)this + 0x15) = 0;
    }
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    uVar3 = *(undefined4 *)((int)this + 0xc);
    iVar8 = 0xb;
    break;
  case (void *)0xb:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_basin,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    uVar3 = *(undefined4 *)((int)this + 0xc);
    iVar8 = 0xc;
    break;
  case (void *)0xc:
    uStack_3 = uVar1;
    piVar7 = makeSequenceJob(&local_48);
    RefSlot::assignRetaining(&local_c4,piVar7);
    FUN_0044bb80(&local_48);
    puVar4 = makeUseJob(&local_40,STR_toi_aftershave,STR_give);
    piVar7 = local_c4;
    SequenceJob::append(local_c4,(int *)*puVar4);
    FUN_0044bb80(&local_40);
    piVar5 = FUN_00451f10(&local_38,&STR_toi_aftershave,&STR_toi);
    RefSlot::assignRetaining(&local_c0,piVar5);
    FUN_0044bb80(&local_38);
    piVar5 = makeCallbackJob(&local_30);
    SequenceJob::append(piVar7,(int *)*piVar5);
    FUN_0044bb80(&local_30);
    puVar4 = makeUseJob(&local_28,STR_toi_grease,STR_give);
    SequenceJob::append(piVar7,(int *)*puVar4);
    FUN_0044bb80(&local_28);
    piVar5 = FUN_00451f10(&local_20,&STR_toi_grease,&STR_toi);
    RefSlot::assignRetaining(&local_c0,piVar5);
    FUN_0044bb80(&local_20);
    piVar5 = makeCallbackJob((int *)&local_bc);
    SequenceJob::append(piVar7,(int *)*piVar5);
    FUN_0044bb80((int *)&local_bc);
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    uVar3 = *(undefined4 *)((int)this + 0xc);
    iVar8 = 1;
    break;
  case (void *)0xd:
    *(undefined4 *)((int)param_1 + 0x80) = 1;
    pvVar6 = param_1;
    uVar1 = uStack_3;
  default:
    goto switchD_0046198c_default;
  }
  pvVar6 = (void *)ScriptState::setStateAndResume(this,iVar8,uVar3);
  uVar1 = uStack_3;
switchD_0046198c_default:
  uStack_3 = uVar1;
  if (local_c0 != (int *)0x0) {
    pvVar6 = (void *)(**(code **)(*local_c0 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,1);
  if (piVar7 != (int *)0x0) {
    pvVar6 = (void *)(**(code **)(*piVar7 + 4))();
  }
  return (uint)pvVar6 & 0xffffff00;
}

// ===== 0x462bb0  create_Level_Pie  (155 байт)  [high: создатель класса из LevelFactory::createLevel]
undefined4 * __cdecl create_Level_Pie(undefined4 *param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(0x1c);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    Level_Pie::initFields(piVar1);
    *piVar1 = (int)&PTR_FUN_004e3ad0;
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

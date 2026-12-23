// Скрипты уровня; создатели: barbecue
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x45f670–0x461700, функций: 8.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x45f670  RefSlot::assignRetaining  (47 байт)  [high: Level_Barbecue.cpp:7. для нового указателя вызывает слот +0; для старого слот +4; затем заменяет значение; вызовы из 0x439fe0 и 0x470860]
void __thiscall RefSlot::assignRetaining(void *this,int *param_1)

{
  if ((undefined4 *)*param_1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*param_1)();
  }
  if (*(int **)this != (int *)0x0) {
    (**(code **)(**(int **)this + 4))();
    *(int *)this = *param_1;
    return;
  }
  *(int *)this = *param_1;
  return;
}

// ===== 0x45f6a0  FUN_0045f6a0  (11 байт)
void __fastcall FUN_0045f6a0(int param_1)

{
  *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + 1;
  return;
}

// ===== 0x45f6b0  FUN_0045f6b0  (126 байт)
undefined4 * __thiscall FUN_0045f6b0(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0xc);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00479210(this_00,*param_1);
    *this_00 = &PTR_FUN_004e3780;
    this_00[2] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x45f730  Level_Barbecue::initFields  (39 байт)  [high: Level_Barbecue.cpp:53. 0x461700 create_Level_Barbecue: new(0x24) → инициализация с PTR_LAB_004e378c → PTR_FUN_004e37a4]
void __fastcall Level_Barbecue::initFields(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[2] = 1;
  *param_1 = &PTR_LAB_004e378c;
  param_1[6] = 0;
  param_1[3] = 0;
  param_1[5] = 0;
  param_1[4] = 0;
  *(undefined1 *)(param_1 + 7) = 0;
  *(undefined1 *)((int)param_1 + 0x1d) = 0;
  return;
}

// ===== 0x45f760  Level_Barbecue::handleTrigger  (479 байт)  [medium: Level_Barbecue.cpp:69. 0x47d370 → STR_alarm → 0x462c50 → 0x45c600(21/21); группа Barbecue по адресам; строка ошибки указывает Fitness]
void __thiscall
Level_Barbecue::handleTrigger(void *this,void *param_1,void *param_2,undefined4 *param_3,int *param_4,int *param_5)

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
  uVar4 = FUN_0047d370(param_1,param_2,param_3,param_4);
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
      iVar5 = AlarmState::isActiveFitnessBarbecue((int)this);
      if ((char)iVar5 == '\0') {
        ScriptState::setStateResumeAndAux(this_00,0x15,0x15,*(undefined4 *)((int)this + 0x14));
      }
    }
  }
  if (piVar3 != (int *)0x0) {
    (**(code **)(*piVar3 + 4))();
  }
  return;
}

// ===== 0x45f940  Level_Barbecue::acceptAlarmTrigger  (124 байт)  [medium: Level_Barbecue.cpp:159. AL = 0 только для STR_alarm при 0x462c50(this) != 0 по младшему байту; иначе AL = 1; класс по окружению]
uint __thiscall Level_Barbecue::acceptAlarmTrigger(void *this,undefined4 param_1,undefined4 param_2,undefined4 *param_3)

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

// ===== 0x45f9c0  Level_Barbecue::run  (7388 байт)  [high: слот 2 vtable = run]
uint __thiscall Level_Barbecue::run(void *this,int *param_1,void *param_2)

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
  undefined1 *local_128;
  int *local_124;
  int *local_120;
  undefined1 *local_11c;
  int *local_118;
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
  local_120 = (int *)0x0;
  local_124 = (int *)0x0;
  uStack_3 = 0;
  uVar1 = uStack_3;
  uStack_3 = 0;
  piVar5 = *(int **)((int)this + 0xc);
  switch(*(int **)((int)this + 0xc)) {
  case (int *)0x0:
  case (int *)0x1:
    local_11c = &stack0xfffffebc;
    World::postNeighborIcon(param_1,STR_meatbowl,(int *)0x0,(int *)0x0);
    local_128 = &stack0xfffffeb8;
    FUN_00479da0(param_1,param_2);
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 1;
    iVar7 = 2;
    break;
  case (int *)0x2:
    local_11c = &stack0xfffffec0;
    local_128 = &stack0xfffffeb4;
    FUN_00479c70(param_1,param_2,STR_kit_meatbowl,STR_take);
    local_128 = &stack0xfffffebc;
    bVar2 = objHasAnim(param_1,STR_bal_barbecue,STR_empty);
    iVar10 = 1;
    if (bVar2) {
      iVar7 = 3;
      iVar8 = *(int *)((int)this + 0xc);
    }
    else {
      iVar7 = 5;
      iVar8 = *(int *)((int)this + 0xc);
    }
    break;
  case (int *)0x3:
    local_11c = &stack0xfffffebc;
    World::postNeighborIcon(param_1,STR_bbq,(int *)0x0,(int *)0x0);
    local_128 = &stack0xfffffeb8;
    FUN_00479da0(param_1,param_2);
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 3;
    iVar7 = 4;
    break;
  case (int *)0x4:
    local_11c = &stack0xfffffec0;
    local_128 = &stack0xfffffeb4;
    FUN_00479c70(param_1,param_2,STR_bal_barbecue,STR_give);
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 3;
    iVar7 = 5;
    break;
  case (int *)0x5:
    local_11c = &stack0xfffffebc;
    World::postNeighborIcon(param_1,STR_beer,(int *)0x0,(int *)0x0);
    local_128 = &stack0xfffffeb8;
    FUN_00479da0(param_1,param_2);
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 5;
    iVar7 = 6;
    break;
  case (int *)0x6:
    piVar6 = makeSequenceJob(&local_6c);
    RefSlot::assignRetaining(&local_120,piVar6);
    FUN_0044bb80(&local_6c);
    local_128 = &stack0xfffffebc;
    uVar3 = FUN_0047a130(param_1,STR_bal_beer,STR_bal_fuelbeer);
    if ((char)uVar3 == '\0') {
      local_128 = &stack0xfffffeb8;
      puVar4 = makeUseJob(&local_8c,STR_bal_beer,STR_take);
      piVar6 = local_120;
      local_128 = &stack0xfffffec4;
      _local_4 = CONCAT31(uStack_3,8);
      SequenceJob::append(local_120,(int *)*puVar4);
      piVar5 = &local_8c;
    }
    else {
      *(undefined1 *)((int)this + 0x1c) = 1;
      local_128 = &stack0xfffffeb8;
      puVar4 = makeUseJob(&local_54,STR_bal_fuelbeer,STR_take);
      piVar6 = local_120;
      local_128 = &stack0xfffffec4;
      SequenceJob::append(local_120,(int *)*puVar4);
      FUN_0044bb80(&local_54);
      piVar5 = FUN_00451de0(&local_10,&STR_bal_fuelbeer,&STR_bal_beer);
      RefSlot::assignRetaining(&local_124,piVar5);
      FUN_0044bb80(&local_10);
      local_128 = &stack0xfffffec4;
      piVar5 = makeCallbackJob(&local_10c);
      local_128 = &stack0xfffffec4;
      _local_4 = CONCAT31(uStack_3,7);
      SequenceJob::append(piVar6,(int *)*piVar5);
      piVar5 = &local_10c;
    }
    FUN_0044bb80(piVar5);
    local_128 = &stack0xfffffebc;
    Actor::queueJob(param_2,piVar6,param_1,'\0');
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 5;
    iVar7 = 7;
    break;
  case (int *)0x7:
    local_11c = &stack0xfffffebc;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_bbq,(int *)0x0,(int *)0x0);
    local_128 = &stack0xfffffeb8;
    FUN_00479da0(param_1,param_2);
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 7;
    iVar7 = 8;
    break;
  case (int *)0x8:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_104);
    RefSlot::assignRetaining(&local_120,piVar6);
    FUN_0044bb80(&local_104);
    if (*(char *)((int)this + 0x1c) == '\0') {
      local_128 = &stack0xfffffeb8;
      puVar4 = makeUseJob(&local_44,STR_bal_barbecue,STR_pour_beer);
      piVar6 = local_120;
      local_128 = &stack0xfffffec4;
      SequenceJob::append(local_120,(int *)*puVar4);
      FUN_0044bb80(&local_44);
      local_128 = &stack0xfffffebc;
      Actor::queueJob(param_2,piVar6,param_1,'\0');
      iVar10 = 7;
      if (*(char *)((int)this + 0x1d) == '\0') {
        iVar7 = 0xb;
        iVar8 = *(int *)((int)this + 0xc);
      }
      else {
        iVar7 = 10;
        iVar8 = *(int *)((int)this + 0xc);
      }
    }
    else {
      piVar5 = makeFunctionCallbackJob(&local_4c,FUN_0047b350);
      piVar6 = local_120;
      local_128 = &stack0xfffffec4;
      SequenceJob::append(local_120,(int *)*piVar5);
      FUN_0044bb80(&local_4c);
      local_128 = &stack0xfffffeb8;
      puVar4 = makeUseJob(&local_fc,STR_bal_barbecue,STR_pour_fuel);
      local_128 = &stack0xfffffec4;
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_fc);
      piVar5 = FUN_00451de0(&local_84,&STR_bal_barbecue,&STR_bal_barbecue_burn);
      RefSlot::assignRetaining(&local_124,piVar5);
      FUN_0044bb80(&local_84);
      local_128 = &stack0xfffffec4;
      makeCallbackJob(&local_2c);
      local_128 = &stack0xfffffeb8;
      piVar5 = makeTrickReactionJobWithSequence(&local_f4);
      local_128 = &stack0xfffffec4;
      SequenceJob::append(piVar6,(int *)*piVar5);
      FUN_0044bb80(&local_f4);
      FUN_0044bb80(&local_2c);
      local_118 = (int *)0x2;
      piVar5 = FUN_0045f6b0(&local_ec,&local_118);
      RefSlot::assignRetaining(&local_124,piVar5);
      FUN_0044bb80(&local_ec);
      local_128 = &stack0xfffffec4;
      piVar5 = makeCallbackJob(&local_7c);
      local_128 = &stack0xfffffec4;
      SequenceJob::append(piVar6,(int *)*piVar5);
      FUN_0044bb80(&local_7c);
      local_128 = &stack0xfffffec0;
      piVar5 = create_ApproachJob(&local_e4);
      local_128 = &stack0xfffffec4;
      SequenceJob::append(piVar6,(int *)*piVar5);
      FUN_0044bb80(&local_e4);
      local_128 = &stack0xfffffebc;
      Actor::queueJob(param_2,piVar6,param_1,'\0');
      iVar8 = *(int *)((int)this + 0xc);
      iVar10 = 7;
      *(undefined1 *)((int)this + 0x1c) = 0;
      iVar7 = 9;
    }
    break;
  case (int *)0x9:
    local_11c = &stack0xfffffec4;
    local_128 = &stack0xfffffebc;
    uStack_3 = uVar1;
    FUN_0047a0b0((int *)&local_118,param_1,STR_bed_extinguisher);
    piVar6 = makeSequenceJob(&local_dc);
    RefSlot::assignRetaining(&local_120,piVar6);
    FUN_0044bb80(&local_dc);
    local_128 = &stack0xfffffeb8;
    puVar4 = makeUseJob(&local_74,local_118,STR_take);
    piVar6 = local_120;
    local_128 = &stack0xfffffec4;
    SequenceJob::append(local_120,(int *)*puVar4);
    FUN_0044bb80(&local_74);
    piVar5 = FUN_00451e80(&local_d4,&local_118);
    RefSlot::assignRetaining(&local_124,piVar5);
    FUN_0044bb80(&local_d4);
    local_128 = &stack0xfffffec4;
    piVar5 = makeCallbackJob(&local_1c);
    local_128 = &stack0xfffffec4;
    SequenceJob::append(piVar6,(int *)*piVar5);
    FUN_0044bb80(&local_1c);
    local_128 = &stack0xfffffec0;
    piVar5 = create_ApproachJob(&local_cc);
    local_128 = &stack0xfffffec4;
    SequenceJob::append(piVar6,(int *)*piVar5);
    FUN_0044bb80(&local_cc);
    local_128 = (undefined1 *)0x0;
    piVar5 = FUN_0045f6b0(&local_c4,&local_128);
    RefSlot::assignRetaining(&local_124,piVar5);
    FUN_0044bb80(&local_c4);
    local_128 = &stack0xfffffec4;
    piVar5 = makeCallbackJob(&local_3c);
    local_128 = &stack0xfffffec4;
    SequenceJob::append(piVar6,(int *)*piVar5);
    FUN_0044bb80(&local_3c);
    local_128 = &stack0xfffffec0;
    bVar2 = wstring_equals(local_118,STR_bed_extinguisher_knotted);
    if (bVar2) {
      piVar5 = makeFunctionCallbackJob(&local_bc,FUN_0047b350);
      local_128 = &stack0xfffffec4;
      SequenceJob::append(piVar6,(int *)*piVar5);
      FUN_0044bb80(&local_bc);
      local_128 = &stack0xfffffeb8;
      puVar4 = makeUseJob(&local_64,STR_bal_barbecue_burn,STR_extinguish_explo);
      local_128 = &stack0xfffffec4;
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_64);
      local_128 = &stack0xfffffeb8;
      puVar4 = makeUseJob(&local_b4,STR_bal_barbecue_burn,STR_repair_extinguisher);
      local_128 = &stack0xfffffec4;
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_b4);
      local_128 = &stack0xfffffeb8;
      puVar4 = makeUseJob(&local_24,STR_bal_barbecue_burn,STR_extinguish);
      local_128 = &stack0xfffffec4;
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_24);
      piVar5 = FUN_00457610(&local_ac,&STR_bal_barbecue_burn,&STR_extinguished);
      RefSlot::assignRetaining(&local_124,piVar5);
      FUN_0044bb80(&local_ac);
      local_128 = &stack0xfffffec4;
      piVar5 = makeCallbackJob(&local_5c);
      local_128 = &stack0xfffffec4;
      SequenceJob::append(piVar6,(int *)*piVar5);
      FUN_0044bb80(&local_5c);
      local_128 = &stack0xfffffebc;
      piVar5 = makeTrickReactionJob(&local_a4);
      local_128 = &stack0xfffffec4;
      _local_4 = CONCAT31(uStack_3,0x21);
      SequenceJob::append(piVar6,(int *)*piVar5);
      piVar5 = &local_a4;
    }
    else {
      local_128 = &stack0xfffffeb8;
      puVar4 = makeUseJob(&local_34,STR_bal_barbecue_burn,STR_extinguish);
      local_128 = &stack0xfffffec4;
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_34);
      piVar5 = FUN_00457610(&local_9c,&STR_bal_barbecue_burn,&STR_extinguished);
      RefSlot::assignRetaining(&local_124,piVar5);
      FUN_0044bb80(&local_9c);
      local_128 = &stack0xfffffec4;
      piVar5 = makeCallbackJob(&local_114);
      local_128 = &stack0xfffffec4;
      SequenceJob::append(piVar6,(int *)*piVar5);
      FUN_0044bb80(&local_114);
      piVar5 = FUN_00413f70(&local_14,L"shout0_medium");
      local_128 = &stack0xfffffeb8;
      puVar4 = makeUseJob(&local_94,STR_neighbor,(undefined4 *)*piVar5);
      local_128 = &stack0xfffffec4;
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_94);
      FUN_0044bb80(&local_14);
      piVar5 = makeFunctionCallbackJob(&local_110,markLevelModeDirty);
      local_128 = &stack0xfffffec4;
      _local_4 = CONCAT31(uStack_3,0x27);
      SequenceJob::append(piVar6,(int *)*piVar5);
      piVar5 = &local_110;
    }
    FUN_0044bb80(piVar5);
    local_128 = &stack0xfffffeb8;
    puVar4 = makeUseJob(&local_108,STR_bal_barbecue_burn,STR_repair);
    local_128 = &stack0xfffffec4;
    SequenceJob::append(piVar6,(int *)*puVar4);
    FUN_0044bb80(&local_108);
    piVar5 = FUN_00451de0(&local_100,&STR_bal_barbecue_burn,&STR_bal_barbecue);
    RefSlot::assignRetaining(&local_124,piVar5);
    FUN_0044bb80(&local_100);
    local_128 = &stack0xfffffec4;
    piVar5 = makeCallbackJob(&local_f8);
    local_128 = &stack0xfffffec4;
    SequenceJob::append(piVar6,(int *)*piVar5);
    FUN_0044bb80(&local_f8);
    piVar5 = FUN_00457610(&local_f0,&STR_bal_barbecue,&STR_empty);
    RefSlot::assignRetaining(&local_124,piVar5);
    FUN_0044bb80(&local_f0);
    local_128 = &stack0xfffffec4;
    piVar5 = makeCallbackJob(&local_e8);
    local_128 = &stack0xfffffec4;
    SequenceJob::append(piVar6,(int *)*piVar5);
    FUN_0044bb80(&local_e8);
    local_128 = &stack0xfffffebc;
    Actor::queueJob(param_2,piVar6,param_1,'\0');
    if (*(char *)((int)this + 0x1d) == '\0') {
      uVar3 = *(undefined4 *)((int)this + 0xc);
      iVar8 = 0xb;
    }
    else {
      uVar3 = *(undefined4 *)((int)this + 0xc);
      iVar8 = 10;
    }
    ScriptState::setStateResumeAndAux(this,iVar8,uVar3,7);
    piVar5 = (int *)FUN_0044bb80((int *)&local_118);
    goto switchD_0045fa0c_caseD_12;
  case (int *)0xa:
    local_11c = &stack0xfffffec0;
    local_128 = &stack0xfffffeb4;
    uStack_3 = uVar1;
    FUN_00479c70(param_1,param_2,STR_bal_barbecue,STR_wait);
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 0xd;
    iVar7 = 0xe;
    break;
  case (int *)0xb:
    local_11c = &stack0xfffffebc;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_plant,(int *)0x0,(int *)0x0);
    local_128 = &stack0xfffffeb8;
    FUN_00479da0(param_1,param_2);
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 0xb;
    iVar7 = 0xc;
    break;
  case (int *)0xc:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_e0);
    RefSlot::assignRetaining(&local_120,piVar6);
    FUN_0044bb80(&local_e0);
    local_128 = &stack0xfffffebc;
    uVar3 = FUN_0047a130(param_1,STR_bal_spray,STR_bal_growspray);
    if ((char)uVar3 == '\0') {
      local_128 = &stack0xfffffeb8;
      puVar4 = makeUseJob(&local_a8,STR_bal_spray,STR_spray);
      piVar6 = local_120;
      local_128 = &stack0xfffffec4;
      SequenceJob::append(local_120,(int *)*puVar4);
      FUN_0044bb80(&local_a8);
    }
    else {
      piVar5 = makeFunctionCallbackJob(&local_d8,FUN_0047b350);
      piVar6 = local_120;
      local_128 = &stack0xfffffec4;
      SequenceJob::append(local_120,(int *)*piVar5);
      FUN_0044bb80(&local_d8);
      local_128 = &stack0xfffffeb8;
      puVar4 = makeUseJob(&local_d0,STR_bal_growspray,STR_growspray);
      local_128 = &stack0xfffffec4;
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_d0);
      local_128 = &stack0xfffffeb8;
      puVar4 = makeUseJob(&local_c8,STR_bal_plant,STR_grow);
      local_128 = &stack0xfffffec4;
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_c8);
      local_128 = &stack0xfffffeb4;
      piVar5 = makeTrickReactionJobWithAction(&local_c0);
      local_128 = &stack0xfffffec4;
      SequenceJob::append(piVar6,(int *)*piVar5);
      FUN_0044bb80(&local_c0);
      piVar5 = FUN_00451de0(&local_b8,&STR_bal_plant,&STR_bal_plant_dead);
      RefSlot::assignRetaining(&local_124,piVar5);
      FUN_0044bb80(&local_b8);
      local_128 = &stack0xfffffec4;
      piVar5 = makeCallbackJob(&local_b0);
      local_128 = &stack0xfffffec4;
      SequenceJob::append(piVar6,(int *)*piVar5);
      FUN_0044bb80(&local_b0);
      *(undefined1 *)((int)this + 0x1d) = 1;
    }
    local_128 = &stack0xfffffebc;
    Actor::queueJob(param_2,piVar6,param_1,'\0');
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 0xb;
    iVar7 = 0xd;
    break;
  case (int *)0xd:
    local_11c = &stack0xfffffebc;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_bbq,(int *)0x0,(int *)0x0);
    local_128 = &stack0xfffffeb8;
    FUN_00479da0(param_1,param_2);
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 0xd;
    iVar7 = 0xe;
    break;
  case (int *)0xe:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_a0);
    RefSlot::assignRetaining(&local_120,piVar6);
    FUN_0044bb80(&local_a0);
    local_128 = &stack0xfffffebc;
    bVar2 = objHasAnim(param_1,STR_bal_barbecue,STR_empty);
    piVar6 = local_120;
    if (!bVar2) {
      local_128 = &stack0xfffffeb8;
      puVar4 = makeUseJob(&local_98,STR_bal_barbecue,STR_take);
      local_128 = &stack0xfffffec4;
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_98);
    }
    local_128 = &stack0xfffffeb8;
    puVar4 = makeUseJob(&local_90,STR_bal_barbecue,STR_give);
    local_128 = &stack0xfffffec4;
    SequenceJob::append(piVar6,(int *)*puVar4);
    FUN_0044bb80(&local_90);
    local_128 = &stack0xfffffebc;
    Actor::queueJob(param_2,piVar6,param_1,'\0');
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 0xd;
    iVar7 = 0xf;
    break;
  case (int *)0xf:
    local_11c = &stack0xfffffebc;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_table,(int *)0x0,(int *)0x0);
    local_128 = &stack0xfffffeb8;
    FUN_00479da0(param_1,param_2);
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 0xf;
    iVar7 = 0x10;
    break;
  case (int *)0x10:
    local_11c = &stack0xfffffec0;
    local_128 = &stack0xfffffeb4;
    uStack_3 = uVar1;
    FUN_00479c70(param_1,param_2,STR_lir_table,STR_give);
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 0xf;
    iVar7 = 0x11;
    break;
  case (int *)0x11:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_88);
    RefSlot::assignRetaining(&local_120,piVar6);
    FUN_0044bb80(&local_88);
    local_128 = &stack0xfffffebc;
    uVar3 = FUN_0047a130(param_1,STR_lir_chair,STR_lir_chair_pins);
    piVar6 = local_120;
    if ((char)uVar3 != '\0') {
      piVar5 = makeFunctionCallbackJob(&local_80,FUN_0047b350);
      local_128 = &stack0xfffffec4;
      SequenceJob::append(piVar6,(int *)*piVar5);
      FUN_0044bb80(&local_80);
      local_128 = &stack0xfffffec0;
      piVar5 = makeEnterJob(&local_78);
      local_128 = &stack0xfffffec4;
      SequenceJob::append(piVar6,(int *)*piVar5);
      FUN_0044bb80(&local_78);
      local_128 = &stack0xfffffeb8;
      puVar4 = makeUseJob(&local_70,STR_lir_table,STR_cry);
      local_128 = &stack0xfffffec4;
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_70);
      local_128 = &stack0xfffffebc;
      piVar5 = makeTrickReactionJob(&local_68);
      local_128 = &stack0xfffffec4;
      SequenceJob::append(piVar6,(int *)*piVar5);
      FUN_0044bb80(&local_68);
      local_128 = &stack0xfffffeb8;
      puVar4 = makeUseJob(&local_60,STR_lir_table,STR_repair);
      local_128 = &stack0xfffffec4;
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_60);
      piVar5 = FUN_00451de0(&local_58,&STR_lir_chair_pins,&STR_lir_chair);
      RefSlot::assignRetaining(&local_124,piVar5);
      FUN_0044bb80(&local_58);
      local_128 = &stack0xfffffec4;
      piVar5 = makeCallbackJob(&local_50);
      local_128 = &stack0xfffffec4;
      SequenceJob::append(piVar6,(int *)*piVar5);
      FUN_0044bb80(&local_50);
    }
    local_128 = &stack0xfffffec0;
    piVar5 = makeEnterJob(&local_48);
    local_128 = &stack0xfffffec4;
    SequenceJob::append(piVar6,(int *)*piVar5);
    FUN_0044bb80(&local_48);
    local_128 = &stack0xfffffeb8;
    puVar4 = makeUseJob(&local_40,STR_lir_table,STR_eat);
    local_128 = &stack0xfffffec4;
    SequenceJob::append(piVar6,(int *)*puVar4);
    FUN_0044bb80(&local_40);
    local_128 = &stack0xfffffebc;
    Actor::queueJob(param_2,piVar6,param_1,'\0');
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 0xf;
    iVar7 = 0x13;
    break;
  default:
    goto switchD_0045fa0c_caseD_12;
  case (int *)0x13:
    local_11c = &stack0xfffffebc;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_wine,(int *)0x0,(int *)0x0);
    local_128 = &stack0xfffffeb8;
    FUN_00479da0(param_1,param_2);
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 0x13;
    iVar7 = 0x14;
    break;
  case (int *)0x14:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_38);
    RefSlot::assignRetaining(&local_120,piVar6);
    FUN_0044bb80(&local_38);
    local_128 = &stack0xfffffebc;
    uVar3 = FUN_0047a130(param_1,STR_lir_wine,STR_lir_vinegar);
    if ((char)uVar3 == '\0') {
      local_128 = &stack0xfffffeb8;
      puVar4 = makeUseJob(&local_18,STR_lir_wine,STR_drink);
      piVar6 = local_120;
      local_128 = &stack0xfffffec4;
      SequenceJob::append(local_120,(int *)*puVar4);
      FUN_0044bb80(&local_18);
    }
    else {
      piVar5 = makeFunctionCallbackJob(&local_30,FUN_0047b350);
      piVar6 = local_120;
      local_128 = &stack0xfffffec4;
      SequenceJob::append(local_120,(int *)*piVar5);
      FUN_0044bb80(&local_30);
      local_128 = &stack0xfffffeb8;
      puVar4 = makeUseJob(&local_28,STR_lir_vinegar,STR_drink);
      local_128 = &stack0xfffffec4;
      SequenceJob::append(piVar6,(int *)*puVar4);
      FUN_0044bb80(&local_28);
      local_128 = &stack0xfffffebc;
      piVar5 = makeTrickReactionJob(&local_20);
      local_128 = &stack0xfffffec4;
      SequenceJob::append(piVar6,(int *)*piVar5);
      FUN_0044bb80(&local_20);
      local_128 = &stack0xfffffeb0;
      AddRepairJobs(param_1,param_2,piVar6,STR_lir_vinegar);
    }
    local_128 = &stack0xfffffebc;
    Actor::queueJob(param_2,piVar6,param_1,'\0');
    iVar8 = *(int *)((int)this + 0xc);
    iVar10 = 0x13;
    iVar7 = 1;
    break;
  case (int *)0x15:
    local_11c = &stack0xfffffebc;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_noise,(int *)0x0,(int *)0x0);
    local_128 = &stack0xfffffec0;
    (**(code **)(*param_1 + 0x20))();
    cVar9 = '\0';
    local_128 = &stack0xfffffec0;
    *(undefined4 *)((int)param_2 + 0x38) = 2;
    local_118 = (int *)&stack0xfffffebc;
    piVar5 = makeWalkToRoomJob((int *)&local_11c);
    local_128 = &stack0xfffffebc;
    Actor::queueJob(param_2,(int *)*piVar5,param_1,cVar9);
    FUN_0044bb80((int *)&local_11c);
    iVar10 = *(int *)((int)this + 0x14);
    iVar8 = 0x15;
    iVar7 = 0x16;
    break;
  case (int *)0x16:
    local_11c = &stack0xfffffec4;
    local_128 = &stack0xfffffebc;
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
    goto switchD_0045fa0c_caseD_12;
  }
  piVar5 = (int *)ScriptState::setStateResumeAndAux(this,iVar7,iVar8,iVar10);
switchD_0045fa0c_caseD_12:
  if (local_124 != (int *)0x0) {
    piVar5 = (int *)(**(code **)(*local_124 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,1);
  if (piVar6 != (int *)0x0) {
    piVar5 = (int *)(**(code **)(*piVar6 + 4))();
  }
  return (uint)piVar5 & 0xffffff00;
}

// ===== 0x461700  create_Level_Barbecue  (155 байт)  [high: создатель класса из LevelFactory::createLevel]
undefined4 * __cdecl create_Level_Barbecue(undefined4 *param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(0x24);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    Level_Barbecue::initFields(piVar1);
    *piVar1 = (int)&PTR_FUN_004e37a4;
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

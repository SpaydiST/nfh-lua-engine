// Скрипты уровня; создатели: pig
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x468580–0x46b6e0, функций: 13.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x468580  Level_Pig::isWakeupState  (22 байт)  [high: Level_Pig.cpp:7. +0x0c равен 7 или 8; 0x468650 отбрасывает STR_wakeup в остальных состояниях; также проверяется в 0x4688e0]
undefined4 __fastcall Level_Pig::isWakeupState(int param_1)

{
  if ((*(int *)(param_1 + 0xc) != 7) && (*(int *)(param_1 + 0xc) != 8)) {
    return 0;
  }
  return 1;
}

// ===== 0x4685a0  Level_Pig::blocksAlarm  (31 байт)  [high: Level_Pig.cpp:17. AL учитывает +0x0c в 29..31 или 0x468580; фильтр 0x468650 отклоняет STR_alarm при этом условии]
int __fastcall Level_Pig::blocksAlarm(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0xc);
  if (((iVar1 != 0x1d) && (iVar1 != 0x1e)) && (iVar1 != 0x1f)) {
    iVar1 = Level_Pig::isWakeupState(param_1);
    if ((char)iVar1 == '\0') {
      return iVar1;
    }
  }
  return CONCAT31((int3)((uint)iVar1 >> 8),1);
}

// ===== 0x4685c0  FUN_004685c0  (91 байт)
void __fastcall FUN_004685c0(int param_1)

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

// ===== 0x468620  Level_Pig::initFields  (39 байт)  [high: Level_Pig.cpp:49. 0x46b6e0 create_Level_Pig: new(0x24) → инициализация с PTR_LAB_004e4694 → PTR_FUN_004e46ac]
void __fastcall Level_Pig::initFields(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[2] = 1;
  *param_1 = &PTR_LAB_004e4694;
  param_1[6] = 0;
  param_1[3] = 0;
  param_1[5] = 0;
  param_1[4] = 0;
  *(undefined1 *)(param_1 + 7) = 0;
  *(undefined1 *)((int)param_1 + 0x1d) = 0;
  return;
}

// ===== 0x468650  onBehavior_468650  (174 байт)  [medium: сравнивает: alarm, wakeup]
uint __thiscall onBehavior_468650(void *this,undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  bool bVar1;
  uint uVar2;
  undefined3 extraout_var;
  
  bVar1 = wstring_equals(param_3,STR_alarm);
  if (bVar1) {
    uVar2 = Level_Pig::blocksAlarm((int)this);
    if ((char)uVar2 != '\0') goto LAB_004686a5;
  }
  bVar1 = wstring_equals(param_3,STR_wakeup);
  uVar2 = CONCAT31(extraout_var,bVar1);
  if (bVar1) {
    uVar2 = Level_Pig::isWakeupState((int)this);
    if ((char)uVar2 == '\0') {
LAB_004686a5:
      return uVar2 & 0xffffff00;
    }
  }
  return CONCAT31((int3)(uVar2 >> 8),1);
}

// ===== 0x468700  FUN_00468700  (156 байт)
undefined4 * __thiscall
FUN_00468700(void *this,undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x14);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    SwitchObjectsJobCallback::init(this_00,(undefined4 *)*param_1,(undefined4 *)*param_2,*param_3);
    *this_00 = &PTR_FUN_004e1bd0;
    this_00[4] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x4687a0  FUN_004687a0  (151 байт)
undefined4 * __thiscall FUN_004687a0(void *this,undefined4 *param_1,undefined4 *param_2)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00479670(this_00,(undefined4 *)*param_1,(undefined4 *)*param_2);
    *this_00 = &PTR_FUN_004e467c;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x468840  FUN_00468840  (151 байт)
undefined4 * __thiscall FUN_00468840(void *this,undefined4 *param_1,undefined4 *param_2)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_004797c0(this_00,(undefined4 *)*param_1,(undefined4 *)*param_2);
    *this_00 = &PTR_FUN_004e4688;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x4688e0  onBehavior_4688e0  (856 байт)  [medium: сравнивает: alarm, wakeup]
void __thiscall
onBehavior_4688e0(void *this,void *param_1,void *param_2,undefined4 *param_3,int *param_4,int *param_5)

{
  bool bVar1;
  undefined4 uVar2;
  int *piVar3;
  undefined4 *puVar4;
  int *piVar5;
  int *local_20;
  int *local_1c;
  int *piStack_18;
  int *local_14;
  undefined1 *puStack_10;
  
  local_20 = (int *)0x0;
  uStack_3 = 0;
  if (((uint)param_5 & 0x100) == 0) {
    local_14 = (int *)&stack0xffffffd0;
    uStack_3 = 0;
    piVar3 = param_4;
    piVar5 = FUN_00418130(param_1,(int *)&local_1c);
    Level::findGLObject((void *)*piVar5,&param_5,piVar3);
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
    local_1c = (int *)0x0;
    FUN_00422c40(param_5 != (int *)0x0,"Level05::handleTrigger : Object not found");
    piVar3 = GLObject::getRoom(param_5,(int *)&local_14);
    piVar3 = FUN_00418130((void *)*piVar3,(int *)&piStack_18);
    if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar3)();
    }
    local_20 = (int *)*piVar3;
    if (piStack_18 != (int *)0x0) {
      (**(code **)(*piStack_18 + 4))();
    }
    piStack_18 = (int *)0x0;
    if (local_14 != (int *)0x0) {
      (**(code **)(*local_14 + 4))();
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
  }
  *(undefined4 *)((int)this + 0xc) = *(undefined4 *)((int)this + 0x10);
  param_5 = (int *)&stack0xffffffc4;
  uVar2 = FUN_0047d370(param_1,param_2,param_3,param_4);
  if ((char)uVar2 == '\0') {
    param_5 = (int *)&stack0xffffffcc;
    bVar1 = wstring_equals(param_3,STR_alarm);
    if (bVar1) {
      uVar2 = Level_Pig::isWakeupState((int)this);
      if ((char)uVar2 == '\0') {
        RefSlot::assignRetaining((void *)((int)this + 0x18),(int *)&local_20);
        uVar2 = Level_Pig::blocksAlarm((int)this);
        if ((char)uVar2 == '\0') {
          ScriptState::setStateResumeAndAux(this,0x1d,0x1d,*(undefined4 *)((int)this + 0x14));
        }
        goto LAB_00468c12;
      }
    }
    param_5 = (int *)&stack0xffffffcc;
    bVar1 = wstring_equals(param_3,STR_wakeup);
    if (bVar1) {
      uVar2 = Level_Pig::isWakeupState((int)this);
      if ((char)uVar2 != '\0') {
        makeSequenceJob((int *)&param_5);
        local_14 = (int *)&stack0xffffffd0;
        piVar3 = makeLeaveJob((int *)&local_14);
        piStack_18 = (int *)&stack0xffffffd0;
        SequenceJob::append(param_5,(int *)*piVar3);
        if (local_14 != (int *)0x0) {
          (**(code **)(*local_14 + 4))();
        }
        local_14 = (int *)0x2;
        puVar4 = FUN_00468700(&piStack_18,&STR_bed_bed_sleep,&STR_bed_bed,&local_14);
        piVar3 = (int *)*puVar4;
        local_1c = piVar3;
        if (piVar3 != (int *)0x0) {
          (**(code **)*piVar3)();
        }
        if (piStack_18 != (int *)0x0) {
          (**(code **)(*piStack_18 + 4))();
        }
        local_14 = (int *)&stack0xffffffd0;
        piStack_18 = (int *)0x0;
        piVar5 = makeCallbackJob((int *)&local_14);
        puStack_10 = &stack0xffffffd0;
        SequenceJob::append(param_5,(int *)*piVar5);
        if (local_14 != (int *)0x0) {
          (**(code **)(*local_14 + 4))();
        }
        puStack_10 = &stack0xffffffc8;
        Actor::queueJob(param_2,param_5,param_1,'\0');
        ScriptState::setStateResumeAndAux(this,10,10,10);
        if (piVar3 != (int *)0x0) {
          (**(code **)(*piVar3 + 4))();
        }
        if (param_5 != (int *)0x0) {
          (**(code **)(*param_5 + 4))();
        }
      }
    }
  }
LAB_00468c12:
  _local_4 = CONCAT31(uStack_3,3);
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
  }
  return;
}

// ===== 0x468c40  Level_Pig::run  (10691 байт)  [high: слот 2 vtable = run]
uint __thiscall Level_Pig::run(void *this,int *param_1,void *param_2)

{
  undefined3 uVar1;
  bool bVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined4 *puVar5;
  int *piVar6;
  int *piVar7;
  int *piVar8;
  int *piVar9;
  int iVar10;
  int *piVar11;
  int iVar12;
  char cVar13;
  int iVar14;
  undefined1 *local_1ac;
  int *local_1a8;
  undefined1 *local_1a4;
  int *local_1a0;
  int *local_19c;
  undefined1 *local_198;
  int local_194;
  int local_190;
  int local_18c;
  int local_188;
  int local_184;
  int local_180;
  int local_17c;
  int local_178;
  int local_174;
  int local_170;
  int local_16c;
  int local_168;
  int local_164;
  int local_160;
  int local_15c;
  int local_158;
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
  
  piVar8 = (int *)0x0;
  piVar9 = (int *)0x0;
  local_1a0 = (int *)0x0;
  local_19c = (int *)0x0;
  uStack_3 = 0;
  uVar1 = uStack_3;
  uStack_3 = 0;
  piVar7 = *(int **)((int)this + 0xc);
  switch(*(int **)((int)this + 0xc)) {
  case (int *)0x0:
  case (int *)0x3:
    local_198 = &stack0xfffffe38;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_teeth,(int *)0x0,(int *)0x0);
    local_1ac = &stack0xfffffe34;
    FUN_00479da0(param_1,param_2);
    iVar12 = *(int *)((int)this + 0xc);
    iVar14 = 3;
    iVar10 = 4;
    break;
  case (int *)0x1:
    local_198 = &stack0xfffffe40;
    iVar12 = GLObject::getContentCount(param_2,STR_pigkey);
    if (iVar12 < 1) {
      iVar12 = *(int *)((int)this + 0xc);
      iVar14 = 3;
      iVar10 = 3;
    }
    else {
      local_1ac = &stack0xfffffe38;
      World::postNeighborIcon(param_1,STR_pig_key,(int *)0x0,(int *)0x0);
      local_1ac = &stack0xfffffe34;
      FUN_00479da0(param_1,param_2);
      iVar12 = *(int *)((int)this + 0xc);
      iVar14 = 1;
      iVar10 = 2;
    }
    break;
  case (int *)0x2:
    local_198 = &stack0xfffffe40;
    iVar12 = GLObject::getContentCount(param_2,STR_pigkey);
    if (0 < iVar12) {
      piVar9 = makeSequenceJob(&local_134);
      RefSlot::assignRetaining(&local_1a0,piVar9);
      FUN_0044bb80(&local_134);
      local_1ac = &stack0xfffffe34;
      puVar5 = makeUseJob(&local_dc,STR_bed_keyboard,STR_give);
      piVar9 = local_1a0;
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(local_1a0,(int *)*puVar5);
      FUN_0044bb80(&local_dc);
      piVar8 = FUN_004687a0(&local_18,&STR_bed_keyboard,&STR_pigkey);
      RefSlot::assignRetaining(&local_19c,piVar8);
      FUN_0044bb80(&local_18);
      local_1ac = &stack0xfffffe40;
      piVar8 = makeCallbackJob(&local_10);
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(piVar9,(int *)*piVar8);
      FUN_0044bb80(&local_10);
      piVar8 = FUN_00457610(&local_18c,&STR_bed_keyboard,&STR_ms);
      RefSlot::assignRetaining(&local_19c,piVar8);
      FUN_0044bb80(&local_18c);
      piVar8 = local_19c;
      local_1ac = &stack0xfffffe40;
      piVar7 = makeCallbackJob(&local_cc);
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(piVar9,(int *)*piVar7);
      FUN_0044bb80(&local_cc);
      local_1ac = &stack0xfffffe38;
      Actor::queueJob(param_2,piVar9,param_1,'\0');
    }
    iVar12 = *(int *)((int)this + 0xc);
    iVar14 = 1;
    iVar10 = 3;
    break;
  case (int *)0x4:
    uStack_3 = uVar1;
    piVar9 = makeSequenceJob(&local_184);
    RefSlot::assignRetaining(&local_1a0,piVar9);
    FUN_0044bb80(&local_184);
    local_1ac = &stack0xfffffe34;
    puVar5 = makeUseJob(&local_6c,STR_bed_teeth_empty,STR_give);
    piVar9 = local_1a0;
    local_1ac = &stack0xfffffe40;
    SequenceJob::append(local_1a0,(int *)*puVar5);
    FUN_0044bb80(&local_6c);
    piVar8 = FUN_00451de0(&local_17c,&STR_bed_teeth_empty,&STR_bed_teeth);
    RefSlot::assignRetaining(&local_19c,piVar8);
    FUN_0044bb80(&local_17c);
    piVar8 = local_19c;
    local_1ac = &stack0xfffffe40;
    piVar7 = makeCallbackJob(&local_c4);
    local_1ac = &stack0xfffffe40;
    SequenceJob::append(piVar9,(int *)*piVar7);
    FUN_0044bb80(&local_c4);
    local_1ac = &stack0xfffffe38;
    Actor::queueJob(param_2,piVar9,param_1,'\0');
    iVar12 = *(int *)((int)this + 0xc);
    iVar14 = 3;
    iVar10 = 5;
    break;
  case (int *)0x5:
    local_198 = &stack0xfffffe38;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_bed,(int *)0x0,(int *)0x0);
    local_1ac = &stack0xfffffe34;
    FUN_00479da0(param_1,param_2);
    iVar12 = *(int *)((int)this + 0xc);
    iVar14 = 5;
    iVar10 = 6;
    break;
  case (int *)0x6:
    local_198 = &stack0xfffffe40;
    local_1ac = &stack0xfffffe38;
    uStack_3 = uVar1;
    uVar3 = FUN_0047a130(param_1,STR_bed_bed,STR_bed_bed_pins);
    if ((char)uVar3 != '\0') {
      piVar9 = makeSequenceJob(&local_174);
      RefSlot::assignRetaining(&local_1a0,piVar9);
      FUN_0044bb80(&local_174);
      piVar8 = makeFunctionCallbackJob(&local_3c,FUN_0047b350);
      piVar9 = local_1a0;
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(local_1a0,(int *)*piVar8);
      FUN_0044bb80(&local_3c);
      local_1ac = &stack0xfffffe34;
      puVar5 = makeUseJob(&local_16c,STR_bed_bed_pins,STR_sleep);
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(piVar9,(int *)*puVar5);
      FUN_0044bb80(&local_16c);
      local_1ac = &stack0xfffffe38;
      piVar8 = makeTrickReactionJob(&local_bc);
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(piVar9,(int *)*piVar8);
      FUN_0044bb80(&local_bc);
      local_1a8 = (int *)0x2;
      piVar8 = FUN_00468700(&local_164,&STR_bed_bed_pins,&STR_bed_bed,&local_1a8);
      RefSlot::assignRetaining(&local_19c,piVar8);
      FUN_0044bb80(&local_164);
      piVar8 = local_19c;
      local_1ac = &stack0xfffffe40;
      piVar7 = makeCallbackJob(&local_64);
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(piVar9,(int *)*piVar7);
      FUN_0044bb80(&local_64);
      local_1ac = &stack0xfffffe38;
      Actor::queueJob(param_2,piVar9,param_1,'\0');
    }
    iVar12 = *(int *)((int)this + 0xc);
    iVar14 = 5;
    iVar10 = 7;
    break;
  case (int *)0x7:
    local_198 = &stack0xfffffe38;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_sleep,(int *)0x0,(int *)0x0);
    piVar9 = makeSequenceJob(&local_15c);
    RefSlot::assignRetaining(&local_1a0,piVar9);
    FUN_0044bb80(&local_15c);
    local_1a8 = (int *)0x2;
    piVar9 = FUN_00468700(&local_b4,&STR_bed_bed,&STR_bed_bed_sleep,&local_1a8);
    RefSlot::assignRetaining(&local_19c,piVar9);
    FUN_0044bb80(&local_b4);
    piVar8 = local_19c;
    local_1ac = &stack0xfffffe40;
    piVar7 = makeCallbackJob(&local_154);
    piVar9 = local_1a0;
    local_1ac = &stack0xfffffe40;
    SequenceJob::append(local_1a0,(int *)*piVar7);
    FUN_0044bb80(&local_154);
    local_1ac = &stack0xfffffe3c;
    piVar7 = makeEnterJob(&local_24);
    local_1ac = &stack0xfffffe40;
    SequenceJob::append(piVar9,(int *)*piVar7);
    FUN_0044bb80(&local_24);
    local_1ac = &stack0xfffffe34;
    puVar5 = makeUseJob(&local_14c,STR_bed_bed_sleep,STR_sleep);
    local_1ac = &stack0xfffffe40;
    SequenceJob::append(piVar9,(int *)*puVar5);
    FUN_0044bb80(&local_14c);
    local_1ac = &stack0xfffffe38;
    Actor::queueJob(param_2,piVar9,param_1,'\0');
    iVar12 = *(int *)((int)this + 0xc);
    iVar14 = 10;
    iVar10 = 8;
    break;
  case (int *)0x8:
    iVar14 = 10;
    iVar12 = 8;
    iVar10 = 9;
    break;
  case (int *)0x9:
    local_198 = &stack0xfffffe38;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_alarm_clock,(int *)0x0,(int *)0x0);
    piVar9 = makeSequenceJob(&local_ac);
    RefSlot::assignRetaining(&local_1a0,piVar9);
    FUN_0044bb80(&local_ac);
    local_1ac = &stack0xfffffe38;
    uVar3 = FUN_0047a130(param_1,STR_bed_alarmclock,STR_bed_cactusclock);
    if ((char)uVar3 == '\0') {
      local_1ac = &stack0xfffffe34;
      puVar5 = makeUseJob(&local_11c,STR_bed_alarmclock,STR_ring);
      piVar9 = local_1a0;
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(local_1a0,(int *)*puVar5);
      FUN_0044bb80(&local_11c);
      local_1ac = &stack0xfffffe34;
      puVar5 = makeUseJob(&local_94,STR_bed_bed_sleep,STR_hit_alarm);
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(piVar9,(int *)*puVar5);
      FUN_0044bb80(&local_94);
      local_1ac = &stack0xfffffe40;
      piVar8 = makeLeaveJob(&local_114);
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(piVar9,(int *)*piVar8);
      FUN_0044bb80(&local_114);
      local_1ac = (undefined1 *)0x2;
      piVar8 = FUN_00468700(&local_14,&STR_bed_bed_sleep,&STR_bed_bed,&local_1ac);
      RefSlot::assignRetaining(&local_19c,piVar8);
      FUN_0044bb80(&local_14);
      piVar8 = local_19c;
      local_1ac = &stack0xfffffe40;
      piVar7 = makeCallbackJob(&local_10c);
      local_1ac = &stack0xfffffe40;
      _local_4 = CONCAT31(uStack_3,0x28);
      SequenceJob::append(piVar9,(int *)*piVar7);
      piVar7 = &local_10c;
    }
    else {
      piVar8 = makeFunctionCallbackJob(&local_144,FUN_0047b350);
      piVar9 = local_1a0;
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(local_1a0,(int *)*piVar8);
      FUN_0044bb80(&local_144);
      local_1ac = &stack0xfffffe34;
      puVar5 = makeUseJob(&local_5c,STR_bed_cactusclock,STR_ring);
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(piVar9,(int *)*puVar5);
      FUN_0044bb80(&local_5c);
      local_1ac = &stack0xfffffe34;
      puVar5 = makeUseJob(&local_13c,STR_bed_bed_sleep,STR_hit_cactus);
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(piVar9,(int *)*puVar5);
      FUN_0044bb80(&local_13c);
      makeSequenceJob((int *)&local_1a8);
      local_1ac = &stack0xfffffe40;
      piVar8 = makeLeaveJob(&local_a4);
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(local_1a8,(int *)*piVar8);
      FUN_0044bb80(&local_a4);
      local_1ac = (undefined1 *)0x2;
      piVar8 = FUN_00468700(&local_34,&STR_bed_bed_sleep,&STR_bed_bed,&local_1ac);
      RefSlot::assignRetaining(&local_19c,piVar8);
      FUN_0044bb80(&local_34);
      local_1ac = &stack0xfffffe40;
      piVar8 = makeCallbackJob(&local_12c);
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(local_1a8,(int *)*piVar8);
      FUN_0044bb80(&local_12c);
      local_1ac = &stack0xfffffe34;
      piVar8 = makeTrickReactionJobWithSequence(&local_9c);
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(piVar9,(int *)*piVar8);
      FUN_0044bb80(&local_9c);
      FUN_0044bb80((int *)&local_1a8);
      piVar8 = FUN_00451de0(&local_124,&STR_bed_cactusclock,&STR_bed_alarmclock);
      RefSlot::assignRetaining(&local_19c,piVar8);
      FUN_0044bb80(&local_124);
      piVar8 = local_19c;
      local_1ac = &stack0xfffffe40;
      piVar7 = makeCallbackJob(&local_54);
      local_1ac = &stack0xfffffe40;
      _local_4 = CONCAT31(uStack_3,0x23);
      SequenceJob::append(piVar9,(int *)*piVar7);
      piVar7 = &local_54;
    }
    FUN_0044bb80(piVar7);
    local_1ac = &stack0xfffffe38;
    Actor::queueJob(param_2,piVar9,param_1,'\0');
    iVar12 = *(int *)((int)this + 0xc);
    iVar14 = 10;
    iVar10 = 10;
    break;
  case (int *)0xa:
    local_198 = &stack0xfffffe38;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_teeth,(int *)0x0,(int *)0x0);
    local_1ac = &stack0xfffffe34;
    FUN_0047a0b0(&local_8c,param_1,STR_bed_teeth);
    local_1ac = &stack0xfffffe34;
    FUN_00479da0(param_1,param_2);
    FUN_0044bb80(&local_8c);
    iVar12 = *(int *)((int)this + 0xc);
    iVar14 = 10;
    iVar10 = 0xb;
    break;
  case (int *)0xb:
    local_198 = &stack0xfffffe40;
    local_1ac = &stack0xfffffe38;
    uStack_3 = uVar1;
    FUN_0047a0b0((int *)&local_1a8,param_1,STR_bed_teeth);
    local_1ac = &stack0xfffffe3c;
    bVar2 = wstring_equals(local_1a8,STR_bed_teeth_tabasco);
    if (bVar2) {
      piVar9 = makeSequenceJob(&local_104);
      RefSlot::assignRetaining(&local_1a0,piVar9);
      FUN_0044bb80(&local_104);
      piVar8 = makeFunctionCallbackJob(&local_4c,FUN_0047b350);
      piVar9 = local_1a0;
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(local_1a0,(int *)*piVar8);
      FUN_0044bb80(&local_4c);
      local_1ac = &stack0xfffffe34;
      puVar5 = makeUseJob(&local_fc,local_1a8,STR_take);
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(piVar9,(int *)*puVar5);
      FUN_0044bb80(&local_fc);
      piVar8 = FUN_00451de0(&local_84,&local_1a8,&STR_bed_teeth_empty);
      RefSlot::assignRetaining(&local_19c,piVar8);
      FUN_0044bb80(&local_84);
      piVar8 = local_19c;
      local_1ac = &stack0xfffffe40;
      piVar7 = makeCallbackJob(&local_f4);
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(piVar9,(int *)*piVar7);
      FUN_0044bb80(&local_f4);
      local_1ac = &stack0xfffffe30;
      piVar7 = makeTrickReactionJobWithAction(&local_2c);
      local_1ac = &stack0xfffffe40;
      _local_4 = CONCAT31(uStack_3,0x30);
      SequenceJob::append(piVar9,(int *)*piVar7);
      piVar7 = &local_2c;
    }
    else {
      piVar9 = makeSequenceJob(&local_ec);
      RefSlot::assignRetaining(&local_1a0,piVar9);
      FUN_0044bb80(&local_ec);
      local_1ac = &stack0xfffffe34;
      puVar5 = makeUseJob(&local_7c,local_1a8,STR_take);
      piVar9 = local_1a0;
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(local_1a0,(int *)*puVar5);
      FUN_0044bb80(&local_7c);
      piVar8 = FUN_00451de0(&local_e4,&local_1a8,&STR_bed_teeth_empty);
      RefSlot::assignRetaining(&local_19c,piVar8);
      FUN_0044bb80(&local_e4);
      piVar8 = local_19c;
      local_1ac = &stack0xfffffe40;
      piVar7 = makeCallbackJob(&local_44);
      local_1ac = &stack0xfffffe40;
      _local_4 = CONCAT31(uStack_3,0x34);
      SequenceJob::append(piVar9,(int *)*piVar7);
      piVar7 = &local_44;
    }
    FUN_0044bb80(piVar7);
    local_1ac = &stack0xfffffe38;
    Actor::queueJob(param_2,piVar9,param_1,'\0');
    ScriptState::setStateResumeAndAux(this,0xc,*(undefined4 *)((int)this + 0xc),10);
    piVar7 = (int *)FUN_0044bb80((int *)&local_1a8);
    uVar1 = uStack_3;
    goto switchD_00468c8c_default;
  case (int *)0xc:
    local_198 = &stack0xfffffe38;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_pig_key,(int *)0x0,(int *)0x0);
    local_1ac = &stack0xfffffe34;
    FUN_00479da0(param_1,param_2);
    iVar12 = *(int *)((int)this + 0xc);
    iVar14 = 0xc;
    iVar10 = 0xd;
    break;
  case (int *)0xd:
    uStack_3 = uVar1;
    piVar9 = makeSequenceJob(&local_194);
    RefSlot::assignRetaining(&local_1a0,piVar9);
    FUN_0044bb80(&local_194);
    local_1ac = &stack0xfffffe40;
    piVar9 = STR_bed_keyboard;
    piVar7 = FUN_00418130(param_1,&local_74);
    Level::findGLObject((void *)*piVar7,&local_1a8,piVar9);
    FUN_0044bb80(&local_74);
    local_1ac = &stack0xfffffe40;
    iVar12 = GLObject::getContentCount(local_1a8,STR_pigkey);
    if (iVar12 < 1) {
      local_1ac = &stack0xfffffe34;
      puVar5 = makeUseJob(&local_178,STR_neighbor,STR_surprise);
      piVar9 = local_1a0;
      local_1ac = &stack0xfffffe40;
      _local_4 = CONCAT31(uStack_3,0x40);
      SequenceJob::append(local_1a0,(int *)*puVar5);
      piVar7 = &local_178;
    }
    else {
      local_1ac = &stack0xfffffe34;
      puVar5 = makeUseJob(&local_d4,STR_bed_keyboard,STR_take);
      piVar9 = local_1a0;
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(local_1a0,(int *)*puVar5);
      FUN_0044bb80(&local_d4);
      piVar8 = FUN_00468840(&local_1c,&STR_bed_keyboard,&STR_pigkey);
      RefSlot::assignRetaining(&local_19c,piVar8);
      FUN_0044bb80(&local_1c);
      local_1ac = &stack0xfffffe40;
      piVar8 = makeCallbackJob(&local_190);
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(piVar9,(int *)*piVar8);
      FUN_0044bb80(&local_190);
      piVar8 = FUN_00457610(&local_188,&STR_bed_keyboard,&STR_empty);
      RefSlot::assignRetaining(&local_19c,piVar8);
      FUN_0044bb80(&local_188);
      piVar8 = local_19c;
      local_1ac = &stack0xfffffe40;
      piVar7 = makeCallbackJob(&local_180);
      local_1ac = &stack0xfffffe40;
      _local_4 = CONCAT31(uStack_3,0x3f);
      SequenceJob::append(piVar9,(int *)*piVar7);
      piVar7 = &local_180;
    }
    FUN_0044bb80(piVar7);
    local_1ac = &stack0xfffffe38;
    Actor::queueJob(param_2,piVar9,param_1,'\0');
    ScriptState::setStateResumeAndAux(this,0xe,*(undefined4 *)((int)this + 0xc),0xc);
    piVar7 = (int *)FUN_0044bb80((int *)&local_1a8);
    uVar1 = uStack_3;
    goto switchD_00468c8c_default;
  case (int *)0xe:
    local_198 = &stack0xfffffe38;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_milk_bottle,(int *)0x0,(int *)0x0);
    local_1ac = &stack0xfffffe34;
    FUN_0047a0b0(&local_170,param_1,STR_kit_babybottle);
    local_1ac = &stack0xfffffe34;
    FUN_00479da0(param_1,param_2);
    FUN_0044bb80(&local_170);
    iVar12 = *(int *)((int)this + 0xc);
    iVar14 = 0xe;
    iVar10 = 0xf;
    break;
  case (int *)0xf:
    local_198 = &stack0xfffffe40;
    local_1ac = &stack0xfffffe38;
    uStack_3 = uVar1;
    FUN_0047a0b0((int *)&local_1a8,param_1,STR_kit_babybottle);
    local_1ac = &stack0xfffffe3c;
    bVar2 = wstring_equals(local_1a8,STR_kit_babybottle_nitro);
    *(bool *)((int)this + 0x1c) = bVar2;
    piVar9 = makeSequenceJob(&local_168);
    RefSlot::assignRetaining(&local_1a0,piVar9);
    FUN_0044bb80(&local_168);
    local_1ac = &stack0xfffffe34;
    puVar5 = makeUseJob(&local_160,local_1a8,STR_take);
    piVar9 = local_1a0;
    local_1ac = &stack0xfffffe40;
    SequenceJob::append(local_1a0,(int *)*puVar5);
    FUN_0044bb80(&local_160);
    piVar8 = FUN_00451e80(&local_158,&local_1a8);
    RefSlot::assignRetaining(&local_19c,piVar8);
    FUN_0044bb80(&local_158);
    piVar8 = local_19c;
    local_1ac = &stack0xfffffe40;
    piVar7 = makeCallbackJob(&local_150);
    local_1ac = &stack0xfffffe40;
    SequenceJob::append(piVar9,(int *)*piVar7);
    FUN_0044bb80(&local_150);
    local_1ac = &stack0xfffffe38;
    Actor::queueJob(param_2,piVar9,param_1,'\0');
    ScriptState::setStateResumeAndAux(this,0x10,*(undefined4 *)((int)this + 0xc),0xe);
    piVar7 = (int *)FUN_0044bb80((int *)&local_1a8);
    uVar1 = uStack_3;
    goto switchD_00468c8c_default;
  case (int *)0x10:
    local_198 = &stack0xfffffe38;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_pig,(int *)0x0,(int *)0x0);
    cVar13 = '\0';
    local_1ac = &stack0xfffffe3c;
    local_1a8 = (int *)&stack0xfffffe38;
    piVar7 = makeWalkToRoomJob(&local_148);
    local_1ac = &stack0xfffffe38;
    Actor::queueJob(param_2,(int *)*piVar7,param_1,cVar13);
    FUN_0044bb80(&local_148);
    iVar12 = *(int *)((int)this + 0xc);
    iVar14 = 0x10;
    iVar10 = 0x11;
    break;
  case (int *)0x11:
    local_198 = &stack0xfffffe38;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_pig,(int *)0x0,(int *)0x0);
    local_1ac = &stack0xfffffe38;
    uVar3 = FUN_0047a130(param_1,STR_anc_pig,STR_anc_pigout);
    if ((char)uVar3 == '\0') {
      local_1ac = &stack0xfffffe34;
      FUN_00479da0(param_1,param_2);
      iVar12 = *(int *)((int)this + 0xc);
      iVar14 = 0x10;
      iVar10 = 0x13;
    }
    else {
      local_1ac = &stack0xfffffe34;
      FUN_00479da0(param_1,param_2);
      iVar12 = *(int *)((int)this + 0xc);
      iVar14 = 0x10;
      iVar10 = 0x12;
    }
    break;
  case (int *)0x12:
    uStack_3 = uVar1;
    piVar9 = makeSequenceJob(&local_140);
    RefSlot::assignRetaining(&local_1a0,piVar9);
    FUN_0044bb80(&local_140);
    piVar8 = makeFunctionCallbackJob(&local_138,FUN_0047b350);
    piVar9 = local_1a0;
    local_1ac = &stack0xfffffe40;
    SequenceJob::append(local_1a0,(int *)*piVar8);
    FUN_0044bb80(&local_138);
    local_1ac = &stack0xfffffe38;
    piVar8 = makeTrickReactionJob(&local_130);
    local_1ac = &stack0xfffffe40;
    SequenceJob::append(piVar9,(int *)*piVar8);
    FUN_0044bb80(&local_130);
    local_1ac = &stack0xfffffe34;
    puVar5 = makeUseJob(&local_128,STR_anc_pigout,STR_catch_pig);
    local_1ac = &stack0xfffffe40;
    SequenceJob::append(piVar9,(int *)*puVar5);
    FUN_0044bb80(&local_128);
    piVar8 = FUN_00451de0(&local_120,&STR_anc_pigout,&STR_anc_pig);
    RefSlot::assignRetaining(&local_19c,piVar8);
    FUN_0044bb80(&local_120);
    piVar8 = local_19c;
    local_1ac = &stack0xfffffe40;
    piVar7 = makeCallbackJob(&local_118);
    local_1ac = &stack0xfffffe40;
    SequenceJob::append(piVar9,(int *)*piVar7);
    FUN_0044bb80(&local_118);
    local_1ac = &stack0xfffffe38;
    Actor::queueJob(param_2,piVar9,param_1,'\0');
    local_1ac = &stack0xfffffe38;
    World::applyInventoryDelta(param_1,param_2,STR_pigkey,1);
    iVar12 = *(int *)((int)this + 0xc);
    iVar14 = 0x10;
    iVar10 = 0x11;
    break;
  case (int *)0x13:
    local_198 = &stack0xfffffe40;
    uStack_3 = uVar1;
    iVar12 = GLObject::getContentCount(param_2,STR_pigkey);
    if (iVar12 < 1) {
      local_1ac = &stack0xfffffe34;
      FUN_00479ba0(param_1,param_2,STR_surprise);
      iVar12 = *(int *)((int)this + 0xc);
      iVar14 = 0x15;
      iVar10 = 0x15;
    }
    else {
      iVar12 = *(int *)((int)this + 0xc);
      iVar14 = 0x10;
      iVar10 = 0x14;
    }
    break;
  case (int *)0x14:
    uStack_3 = uVar1;
    piVar9 = makeSequenceJob(&local_110);
    RefSlot::assignRetaining(&local_1a0,piVar9);
    FUN_0044bb80(&local_110);
    if (*(char *)((int)this + 0x1c) == '\0') {
      local_1ac = &stack0xfffffe34;
      puVar5 = makeUseJob(&local_e8,STR_neighbor,STR_shake_bottle);
      piVar9 = local_1a0;
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(local_1a0,(int *)*puVar5);
      FUN_0044bb80(&local_e8);
      local_1ac = &stack0xfffffe34;
      puVar5 = makeUseJob(&local_e0,STR_anc_pig,STR_feed);
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(piVar9,(int *)*puVar5);
      FUN_0044bb80(&local_e0);
    }
    else {
      piVar7 = makeFunctionCallbackJob(&local_108,FUN_0047b350);
      piVar9 = local_1a0;
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(local_1a0,(int *)*piVar7);
      FUN_0044bb80(&local_108);
      local_1ac = &stack0xfffffe34;
      puVar5 = makeUseJob(&local_100,STR_neighbor,STR_shake_bottle);
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(piVar9,(int *)*puVar5);
      FUN_0044bb80(&local_100);
      local_1ac = &stack0xfffffe34;
      puVar5 = makeUseJob(&local_f8,STR_neighbor,STR_bottle_explode);
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(piVar9,(int *)*puVar5);
      FUN_0044bb80(&local_f8);
      local_1ac = &stack0xfffffe38;
      piVar7 = makeTrickReactionJob(&local_f0);
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(piVar9,(int *)*piVar7);
      FUN_0044bb80(&local_f0);
      *(undefined1 *)((int)this + 0x1c) = 0;
    }
    local_1ac = &stack0xfffffe38;
    Actor::queueJob(param_2,piVar9,param_1,'\0');
    iVar12 = *(int *)((int)this + 0xc);
    iVar14 = 0x10;
    iVar10 = 0x15;
    break;
  case (int *)0x15:
    local_198 = &stack0xfffffe38;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_milk_bottle,(int *)0x0,(int *)0x0);
    local_1ac = &stack0xfffffe34;
    FUN_00479da0(param_1,param_2);
    iVar12 = *(int *)((int)this + 0xc);
    iVar14 = 0x15;
    iVar10 = 0x16;
    break;
  case (int *)0x16:
    uStack_3 = uVar1;
    piVar9 = makeSequenceJob(&local_d8);
    RefSlot::assignRetaining(&local_1a0,piVar9);
    FUN_0044bb80(&local_d8);
    local_1ac = &stack0xfffffe34;
    puVar5 = makeUseJob(&local_d0,STR_kit_babybottle,STR_give);
    piVar9 = local_1a0;
    local_1ac = &stack0xfffffe40;
    SequenceJob::append(local_1a0,(int *)*puVar5);
    FUN_0044bb80(&local_d0);
    puVar5 = &STR_kit_babybottle_nitro;
    if (*(char *)((int)this + 0x1c) == '\0') {
      puVar5 = &STR_kit_babybottle;
    }
    piVar8 = FUN_00451f10(&local_c8,puVar5,&STR_kit);
    RefSlot::assignRetaining(&local_19c,piVar8);
    FUN_0044bb80(&local_c8);
    piVar8 = local_19c;
    local_1ac = &stack0xfffffe40;
    piVar7 = makeCallbackJob(&local_c0);
    local_1ac = &stack0xfffffe40;
    SequenceJob::append(piVar9,(int *)*piVar7);
    FUN_0044bb80(&local_c0);
    local_1ac = &stack0xfffffe38;
    Actor::queueJob(param_2,piVar9,param_1,'\0');
    iVar12 = *(int *)((int)this + 0xc);
    iVar14 = 0x15;
    iVar10 = 0x17;
    break;
  case (int *)0x17:
    local_198 = &stack0xfffffe38;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_cookies,(int *)0x0,(int *)0x0);
    local_1ac = &stack0xfffffe34;
    FUN_0047a0b0(&local_b8,param_1,STR_kit_cookiebox);
    local_1ac = &stack0xfffffe34;
    FUN_00479da0(param_1,param_2);
    FUN_0044bb80(&local_b8);
    iVar12 = *(int *)((int)this + 0xc);
    iVar14 = 0x17;
    iVar10 = 0x18;
    break;
  case (int *)0x18:
    local_198 = &stack0xfffffe40;
    local_1ac = &stack0xfffffe38;
    uStack_3 = uVar1;
    FUN_0047a0b0((int *)&local_1a8,param_1,STR_kit_cookiebox);
    local_1ac = &stack0xfffffe3c;
    bVar2 = wstring_equals(local_1a8,STR_kit_cookiebox_hot);
    *(bool *)((int)this + 0x1d) = bVar2;
    piVar9 = makeSequenceJob(&local_b0);
    RefSlot::assignRetaining(&local_1a0,piVar9);
    FUN_0044bb80(&local_b0);
    local_1ac = &stack0xfffffe34;
    puVar5 = makeUseJob(&local_a8,local_1a8,STR_open);
    piVar9 = local_1a0;
    local_1ac = &stack0xfffffe40;
    SequenceJob::append(local_1a0,(int *)*puVar5);
    FUN_0044bb80(&local_a8);
    local_1ac = &stack0xfffffe34;
    puVar5 = makeUseJob(&local_a0,local_1a8,STR_take);
    local_1ac = &stack0xfffffe40;
    SequenceJob::append(piVar9,(int *)*puVar5);
    FUN_0044bb80(&local_a0);
    local_1ac = &stack0xfffffe34;
    puVar5 = makeUseJob(&local_98,local_1a8,STR_close);
    local_1ac = &stack0xfffffe40;
    SequenceJob::append(piVar9,(int *)*puVar5);
    FUN_0044bb80(&local_98);
    if (*(char *)((int)this + 0x1d) != '\0') {
      piVar8 = FUN_00451de0(&local_90,&STR_kit_cookiebox_hot,&STR_kit_cookiebox);
      RefSlot::assignRetaining(&local_19c,piVar8);
      FUN_0044bb80(&local_90);
      piVar8 = local_19c;
      local_1ac = &stack0xfffffe40;
      piVar7 = makeCallbackJob(&local_88);
      local_1ac = &stack0xfffffe40;
      SequenceJob::append(piVar9,(int *)*piVar7);
      FUN_0044bb80(&local_88);
    }
    local_1ac = &stack0xfffffe38;
    Actor::queueJob(param_2,piVar9,param_1,'\0');
    ScriptState::setStateResumeAndAux(this,0x19,*(undefined4 *)((int)this + 0xc),0x17);
    piVar7 = (int *)FUN_0044bb80((int *)&local_1a8);
    uVar1 = uStack_3;
    goto switchD_00468c8c_default;
  case (int *)0x19:
    local_198 = &stack0xfffffe38;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_parrot,(int *)0x0,(int *)0x0);
    cVar13 = '\0';
    local_1ac = &stack0xfffffe3c;
    local_1a8 = (int *)&stack0xfffffe38;
    piVar7 = makeWalkToRoomJob(&local_80);
    local_1ac = &stack0xfffffe38;
    Actor::queueJob(param_2,(int *)*piVar7,param_1,cVar13);
    FUN_0044bb80(&local_80);
    iVar12 = *(int *)((int)this + 0xc);
    iVar14 = 0x19;
    iVar10 = 0x1a;
    break;
  case (int *)0x1a:
    local_198 = &stack0xfffffe38;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_parrot,(int *)0x0,(int *)0x0);
    local_1ac = &stack0xfffffe40;
    local_1a8 = (int *)&stack0xfffffe3c;
    local_1a4 = &stack0xfffffe38;
    piVar7 = STR_wakeup;
    piVar11 = STR_chili;
    piVar4 = STR_neighbor;
    piVar6 = FUN_00424150(param_1,&local_78);
    ScriptQueue::sendBehavior((void *)*piVar6,piVar7,piVar11,piVar4);
    FUN_0044bb80(&local_78);
    local_1a4 = &stack0xfffffe34;
    FUN_00479da0(param_1,param_2);
    iVar12 = *(int *)((int)this + 0xc);
    iVar14 = 0x1a;
    iVar10 = 0x1b;
    break;
  case (int *)0x1b:
    local_1a4 = &stack0xfffffe40;
    local_1ac = &stack0xfffffe3c;
    local_1a8 = (int *)&stack0xfffffe38;
    uStack_3 = 0;
    piVar9 = STR_pause;
    piVar7 = STR_chili;
    piVar11 = STR_neighbor;
    piVar4 = FUN_00424150(param_1,&local_70);
    ScriptQueue::sendBehavior((void *)*piVar4,piVar9,piVar7,piVar11);
    FUN_0044bb80(&local_70);
    if (*(char *)((int)this + 0x1d) == '\0') {
      piVar9 = makeSequenceJob(&local_38);
      RefSlot::assignRetaining(&local_1a0,piVar9);
      FUN_0044bb80(&local_38);
      local_1a4 = &stack0xfffffe34;
      puVar5 = makeUseJob(&local_30,STR_chili,STR_give);
      piVar9 = local_1a0;
      local_1a4 = &stack0xfffffe40;
      SequenceJob::append(local_1a0,(int *)*puVar5);
      FUN_0044bb80(&local_30);
      local_1a4 = &stack0xfffffe34;
      puVar5 = makeUseJob(&local_28,STR_chili,STR_eat);
      local_1a4 = &stack0xfffffe40;
      SequenceJob::append(piVar9,(int *)*puVar5);
      FUN_0044bb80(&local_28);
    }
    else {
      piVar9 = makeSequenceJob(&local_68);
      RefSlot::assignRetaining(&local_1a0,piVar9);
      FUN_0044bb80(&local_68);
      piVar7 = makeFunctionCallbackJob(&local_60,FUN_0047b350);
      piVar9 = local_1a0;
      local_1a4 = &stack0xfffffe40;
      SequenceJob::append(local_1a0,(int *)*piVar7);
      FUN_0044bb80(&local_60);
      local_1a4 = &stack0xfffffe34;
      puVar5 = makeUseJob(&local_58,STR_chili,STR_give);
      local_1a4 = &stack0xfffffe40;
      SequenceJob::append(piVar9,(int *)*puVar5);
      FUN_0044bb80(&local_58);
      local_1a4 = &stack0xfffffe34;
      puVar5 = makeUseJob(&local_50,STR_chili,STR_eat);
      local_1a4 = &stack0xfffffe40;
      SequenceJob::append(piVar9,(int *)*puVar5);
      FUN_0044bb80(&local_50);
      local_1a4 = &stack0xfffffe34;
      puVar5 = makeUseJob(&local_48,STR_chili,STR_get_hot);
      local_1a4 = &stack0xfffffe40;
      SequenceJob::append(piVar9,(int *)*puVar5);
      FUN_0044bb80(&local_48);
      local_1a4 = &stack0xfffffe30;
      piVar7 = makeTrickReactionJobWithAction(&local_40);
      local_1a4 = &stack0xfffffe40;
      SequenceJob::append(piVar9,(int *)*piVar7);
      FUN_0044bb80(&local_40);
      *(undefined1 *)((int)this + 0x1d) = 0;
    }
    local_1a4 = &stack0xfffffe38;
    Actor::queueJob(param_2,piVar9,param_1,'\0');
    iVar12 = *(int *)((int)this + 0xc);
    iVar14 = 0x1a;
    iVar10 = 0x1c;
    break;
  case (int *)0x1c:
    local_1a4 = &stack0xfffffe40;
    local_1ac = &stack0xfffffe3c;
    local_1a8 = (int *)&stack0xfffffe38;
    uStack_3 = 0;
    piVar7 = STR_resume;
    piVar11 = STR_chili;
    piVar4 = STR_neighbor;
    piVar6 = FUN_00424150(param_1,&local_20);
    ScriptQueue::sendBehavior((void *)*piVar6,piVar7,piVar11,piVar4);
    FUN_0044bb80(&local_20);
    iVar12 = *(int *)((int)this + 0xc);
    iVar14 = 1;
    iVar10 = 1;
    break;
  case (int *)0x1d:
    local_1a4 = &stack0xfffffe38;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_noise,(int *)0x0,(int *)0x0);
    local_1a4 = &stack0xfffffe3c;
    (**(code **)(*param_1 + 0x20))();
    cVar13 = '\0';
    local_1a4 = &stack0xfffffe3c;
    *(undefined4 *)((int)param_2 + 0x38) = 2;
    local_1ac = &stack0xfffffe38;
    piVar7 = makeWalkToRoomJob((int *)&local_198);
    local_1a4 = &stack0xfffffe38;
    Actor::queueJob(param_2,(int *)*piVar7,param_1,cVar13);
    FUN_0044bb80((int *)&local_198);
    iVar14 = *(int *)((int)this + 0x14);
    iVar12 = 0x1d;
    iVar10 = 0x1e;
    break;
  case (int *)0x1e:
    local_1a4 = &stack0xfffffe38;
    uStack_3 = uVar1;
    FUN_0047a690(param_1,param_2);
    iVar14 = *(int *)((int)this + 0x14);
    iVar12 = 0x1f;
    iVar10 = 0x1f;
    break;
  case (int *)0x1f:
    iVar10 = *(int *)((int)this + 0x14);
    iVar12 = iVar10;
    iVar14 = iVar10;
    uStack_3 = uVar1;
    break;
  case (int *)0x20:
    param_1[0x20] = 1;
    piVar7 = param_1;
    uVar1 = uStack_3;
  default:
    goto switchD_00468c8c_default;
  }
  piVar7 = (int *)ScriptState::setStateResumeAndAux(this,iVar10,iVar12,iVar14);
  uVar1 = uStack_3;
switchD_00468c8c_default:
  uStack_3 = uVar1;
  if (piVar8 != (int *)0x0) {
    piVar7 = (int *)(**(code **)(*piVar8 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,1);
  if (piVar9 != (int *)0x0) {
    piVar7 = (int *)(**(code **)(*piVar9 + 4))();
  }
  return (uint)piVar7 & 0xffffff00;
}

// ===== 0x46b690  FUN_0046b690  (37 байт)
void __fastcall FUN_0046b690(void *param_1)

{
  *(int *)((int)param_1 + 0x20) = *(int *)((int)param_1 + 0x20) + -1;
  if ((*(int *)((int)param_1 + 0x20) == 0) && (param_1 != (void *)0x0)) {
    FUN_0046b6c0((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x46b6c0  FUN_0046b6c0  (24 байт)
void __fastcall FUN_0046b6c0(int param_1)

{
  if (*(int **)(param_1 + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x18) + 4))();
  }
  *(undefined4 *)(param_1 + 0x18) = 0;
  return;
}

// ===== 0x46b6e0  create_Level_Pig  (185 байт)  [high: создатель класса из LevelFactory::createLevel]
undefined4 * __cdecl create_Level_Pig(undefined4 *param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(0x24);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    Level_Pig::initFields(piVar1);
    *piVar1 = (int)&PTR_FUN_004e46ac;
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

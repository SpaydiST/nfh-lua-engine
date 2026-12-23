// Скрипты уровня; создатели: hunter
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x465290–0x4684c0, функций: 8.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x465290  AlarmState::isActiveHunter  (24 байт)  [high: Level_Hunter.cpp:7. AL = (+0x0c в 27..29); проверки STR_alarm в 0x465420/0x465600]
int __fastcall AlarmState::isActiveHunter(int param_1)

{
  int iVar1;
  uint3 uVar2;
  
  iVar1 = *(int *)(param_1 + 0xc);
  uVar2 = (uint3)((uint)iVar1 >> 8);
  if (((iVar1 != 0x1b) && (iVar1 != 0x1c)) && (iVar1 != 0x1d)) {
    return (uint)uVar2 << 8;
  }
  return CONCAT31(uVar2,1);
}

// ===== 0x4652b0  Level_Hunter::initFields  (42 байт)  [high: Level_Hunter.cpp:22. 0x4684c0 create_Level_Hunter: new(0x24) → инициализация с PTR_LAB_004e4158 → PTR_FUN_004e41cc]
void __fastcall Level_Hunter::initFields(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[2] = 1;
  *param_1 = &PTR_LAB_004e4158;
  param_1[6] = 0;
  param_1[3] = 0;
  param_1[5] = 0;
  param_1[4] = 0;
  *(undefined1 *)(param_1 + 7) = 0;
  *(undefined1 *)((int)param_1 + 0x1d) = 0;
  *(undefined1 *)((int)param_1 + 0x1e) = 0;
  return;
}

// ===== 0x4652e0  FUN_004652e0  (306 байт)
undefined4 * FUN_004652e0(undefined4 *param_1,void *param_2)

{
  bool bVar1;
  undefined4 *puVar2;
  char *pcVar3;
  
  bVar1 = isObjectPresent(param_2,STR_bas_gun);
  if (bVar1) {
    *param_1 = STR_bas_gun;
    puVar2 = STR_bas_gun;
  }
  else {
    bVar1 = isObjectPresent(param_2,STR_bas_gun_loaded);
    if (bVar1) {
      *param_1 = STR_bas_gun_loaded;
      puVar2 = STR_bas_gun_loaded;
    }
    else {
      bVar1 = isObjectPresent(param_2,STR_bas_gun_plugged);
      if (bVar1) {
        *param_1 = STR_bas_gun_plugged;
        puVar2 = STR_bas_gun_plugged;
      }
      else {
        pcVar3 = "Level_Hunter::getGunName : No gun present";
        bVar1 = isObjectPresent(param_2,STR_bas_gun_loaded_plugged);
        FUN_00422c40(bVar1,pcVar3);
        *param_1 = STR_bas_gun_loaded_plugged;
        puVar2 = STR_bas_gun_loaded_plugged;
      }
    }
  }
  if (puVar2 != (undefined4 *)0x0) {
    (**(code **)*puVar2)();
  }
  return param_1;
}

// ===== 0x465420  Level_Hunter::handleTrigger  (473 байт)  [high: Level_Hunter.cpp:79. строка Level_Hunter::handleTrigger; после 0x47b930 ветка STR_alarm проверяет 0x465290 и выставляет пару 27/27]
void __thiscall
Level_Hunter::handleTrigger(void *this,void *param_1,void *param_2,undefined4 *param_3,int *param_4,int *param_5)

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
    FUN_00422c40(param_5 != (int *)0x0,"Level_Hunter::handleTrigger : Object not found");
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
  uVar4 = onBehavior_47b930(param_1,param_2,param_3,param_4);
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
      iVar5 = AlarmState::isActiveHunter((int)this);
      if ((char)iVar5 == '\0') {
        ScriptState::setStateResumeAndAux(this_00,0x1b,0x1b,*(undefined4 *)((int)this + 0x14));
      }
    }
  }
  if (piVar3 != (int *)0x0) {
    (**(code **)(*piVar3 + 4))();
  }
  return;
}

// ===== 0x465600  Level_Hunter::acceptAlarmTrigger  (124 байт)  [medium: Level_Hunter.cpp:165. AL = 0 только для STR_alarm при 0x465290(this) != 0 по младшему байту; иначе AL = 1; класс по окружению]
uint __thiscall Level_Hunter::acceptAlarmTrigger(void *this,undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  bool bVar1;
  undefined3 extraout_var;
  uint uVar2;
  
  bVar1 = wstring_equals(param_3,STR_alarm);
  uVar2 = CONCAT31(extraout_var,bVar1);
  if (bVar1) {
    uVar2 = AlarmState::isActiveHunter((int)this);
    if ((char)uVar2 != '\0') {
      return uVar2 & 0xffffff00;
    }
  }
  return CONCAT31((int3)(uVar2 >> 8),1);
}

// ===== 0x465680  Level_Hunter::queueHatSequence  (789 байт)  [high: Level_Hunter.cpp:184. 0x4659a0 вызывает обработчик с действиями putbackhat или riphat и bed/hat; give]
void __thiscall Level_Hunter::queueHatSequence(void *this,undefined4 param_1,void *param_2)

{
  int *piVar1;
  int *piVar2;
  undefined4 *puVar3;
  int *piVar4;
  int *local_1c;
  int *local_18;
  void *local_14;
  undefined1 *puStack_10;
  
  local_18 = (int *)0x0;
  uStack_3 = 0;
  local_14 = this;
  piVar1 = makeSequenceJob((int *)&local_1c);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  piVar1 = (int *)*piVar1;
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  if (*(char *)((int)this + 0x1e) == '\0') {
    puStack_10 = &stack0xffffffc4;
    puVar3 = makeUseJob(&local_1c,STR_neighbor,STR_putbackhat);
    puStack_10 = &stack0xffffffd0;
    SequenceJob::append(piVar1,(int *)*puVar3);
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
  }
  else {
    piVar2 = makeFunctionCallbackJob((int *)&local_1c,FUN_0047b350);
    puStack_10 = &stack0xffffffd0;
    SequenceJob::append(piVar1,(int *)*piVar2);
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
    puStack_10 = &stack0xffffffc4;
    puVar3 = makeUseJob(&local_1c,STR_neighbor,STR_riphat);
    puStack_10 = &stack0xffffffd0;
    SequenceJob::append(piVar1,(int *)*puVar3);
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
    puStack_10 = &stack0xffffffc8;
    piVar2 = makeTrickReactionJob((int *)&local_1c);
    puStack_10 = &stack0xffffffd0;
    SequenceJob::append(piVar1,(int *)*piVar2);
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
  }
  puStack_10 = &stack0xffffffc4;
  puVar3 = makeUseJob(&local_1c,STR_bed_hat,STR_give);
  puStack_10 = &stack0xffffffd0;
  SequenceJob::append(piVar1,(int *)*puVar3);
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  piVar2 = FUN_00451f10(&local_1c,&STR_bed_hat,&STR_bed);
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  piVar2 = (int *)*piVar2;
  local_18 = piVar2;
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  puStack_10 = &stack0xffffffd0;
  piVar4 = makeCallbackJob((int *)&local_1c);
  puStack_10 = &stack0xffffffd0;
  SequenceJob::append(piVar1,(int *)*piVar4);
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  piVar4 = makeFunctionCallbackJob((int *)&local_1c,markLevelModeDirty);
  puStack_10 = &stack0xffffffd0;
  SequenceJob::append(piVar1,(int *)*piVar4);
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  puStack_10 = &stack0xffffffc8;
  Actor::queueJob(param_2,piVar1,param_1,'\0');
  *(undefined1 *)((int)local_14 + 0x1d) = 0;
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,1);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x4659a0  Level_Hunter::run  (10911 байт)  [high: слот 2 vtable = run]
uint __thiscall Level_Hunter::run(void *this,int *param_1,void *param_2)

{
  undefined3 uVar1;
  bool bVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  int *piVar5;
  int *piVar6;
  int *piVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  char cVar11;
  int *local_1b8;
  undefined1 *local_1b4;
  int *local_1b0;
  int *local_1ac;
  int *local_1a8;
  undefined1 *local_1a4;
  int local_1a0;
  int local_19c;
  int local_198;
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
  
  piVar6 = (int *)0x0;
  piVar7 = (int *)0x0;
  local_1a8 = (int *)0x0;
  local_1b0 = (int *)0x0;
  uStack_3 = 0;
  uVar1 = uStack_3;
  uStack_3 = 0;
  piVar5 = *(int **)((int)this + 0xc);
  switch(*(int **)((int)this + 0xc)) {
  case (int *)0x0:
  case (int *)0x1:
    local_1a4 = &stack0xfffffe2c;
    World::postNeighborIcon(param_1,STR_polish,(int *)0x0,(int *)0x0);
    local_1b8 = (int *)&stack0xfffffe28;
    FUN_00479da0(param_1,param_2);
    iVar10 = *(int *)((int)this + 0xc);
    iVar8 = 1;
    iVar9 = 2;
    break;
  case (int *)0x2:
    local_1a4 = &stack0xfffffe34;
    local_1b8 = (int *)&stack0xfffffe2c;
    FUN_0047a0b0((int *)&local_1ac,param_1,STR_kit_polish);
    local_1b8 = (int *)&stack0xfffffe30;
    bVar2 = wstring_equals(local_1ac,STR_kit_blackpolish);
    *(bool *)((int)this + 0x1c) = bVar2;
    piVar6 = makeSequenceJob(&local_44);
    RefSlot::assignRetaining(&local_1a8,piVar6);
    FUN_0044bb80(&local_44);
    local_1b8 = (int *)&stack0xfffffe28;
    puVar4 = makeUseJob(&local_18,local_1ac,STR_take);
    piVar7 = local_1a8;
    local_1b8 = (int *)&stack0xfffffe34;
    SequenceJob::append(local_1a8,(int *)*puVar4);
    FUN_0044bb80(&local_18);
    piVar6 = FUN_00451e80(&local_10,&local_1ac);
    RefSlot::assignRetaining(&local_1b0,piVar6);
    FUN_0044bb80(&local_10);
    piVar6 = local_1b0;
    local_1b8 = (int *)&stack0xfffffe34;
    piVar5 = makeCallbackJob(&local_d4);
    local_1b8 = (int *)&stack0xfffffe34;
    SequenceJob::append(piVar7,(int *)*piVar5);
    _local_4 = CONCAT31(uStack_3,4);
    FUN_0044bb80(&local_d4);
    local_1b8 = (int *)&stack0xfffffe2c;
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    iVar10 = *(int *)((int)this + 0xc);
    iVar9 = 1;
    iVar8 = 3;
    goto LAB_004682e3;
  case (int *)0x3:
    local_1a4 = &stack0xfffffe2c;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_cups,(int *)0x0,(int *)0x0);
    local_1b8 = (int *)&stack0xfffffe28;
    FUN_00479da0(param_1,param_2);
    iVar10 = *(int *)((int)this + 0xc);
    iVar8 = 3;
    iVar9 = 4;
    break;
  case (int *)0x4:
    uStack_3 = uVar1;
    piVar7 = makeSequenceJob(&local_194);
    RefSlot::assignRetaining(&local_1a8,piVar7);
    FUN_0044bb80(&local_194);
    if (*(char *)((int)this + 0x1c) == '\0') {
      local_1b8 = (int *)&stack0xfffffe28;
      puVar4 = makeUseJob(&local_17c,STR_wor_cups,STR_polish);
      piVar7 = local_1a8;
      local_1b8 = (int *)&stack0xfffffe34;
      SequenceJob::append(local_1a8,(int *)*puVar4);
      FUN_0044bb80(&local_17c);
    }
    else {
      piVar6 = makeFunctionCallbackJob(&local_1c,FUN_0047b350);
      piVar7 = local_1a8;
      local_1b8 = (int *)&stack0xfffffe34;
      SequenceJob::append(local_1a8,(int *)*piVar6);
      FUN_0044bb80(&local_1c);
      local_1b8 = (int *)&stack0xfffffe28;
      puVar4 = makeUseJob(&local_18c,STR_wor_cups,STR_blackpolish);
      local_1b8 = (int *)&stack0xfffffe34;
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_18c);
      piVar6 = FUN_00451de0(&local_cc,&STR_wor_cups,&STR_wor_cups_black);
      RefSlot::assignRetaining(&local_1b0,piVar6);
      FUN_0044bb80(&local_cc);
      piVar6 = local_1b0;
      local_1b8 = (int *)&stack0xfffffe34;
      piVar5 = makeCallbackJob(&local_184);
      local_1b8 = (int *)&stack0xfffffe34;
      SequenceJob::append(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_184);
      local_1b8 = (int *)&stack0xfffffe2c;
      piVar5 = makeTrickReactionJob(&local_6c);
      local_1b8 = (int *)&stack0xfffffe34;
      SequenceJob::append(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_6c);
      local_1b8 = (int *)&stack0xfffffe20;
      AddRepairJobs(param_1,param_2,piVar7,STR_wor_cups_black);
      *(undefined1 *)((int)this + 0x1c) = 0;
    }
    local_1b8 = (int *)&stack0xfffffe2c;
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    iVar10 = *(int *)((int)this + 0xc);
    iVar8 = 3;
    iVar9 = 5;
    break;
  case (int *)0x5:
    local_1a4 = &stack0xfffffe2c;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_polish,(int *)0x0,(int *)0x0);
    local_1b8 = (int *)&stack0xfffffe28;
    FUN_00479da0(param_1,param_2);
    iVar10 = *(int *)((int)this + 0xc);
    iVar8 = 5;
    iVar9 = 6;
    break;
  case (int *)0x6:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_c4);
    RefSlot::assignRetaining(&local_1a8,piVar6);
    FUN_0044bb80(&local_c4);
    local_1b8 = (int *)&stack0xfffffe28;
    puVar4 = makeUseJob(&local_174,STR_kit_polish,STR_give);
    piVar7 = local_1a8;
    local_1b8 = (int *)&stack0xfffffe34;
    SequenceJob::append(local_1a8,(int *)*puVar4);
    FUN_0044bb80(&local_174);
    piVar6 = FUN_00451f10(&local_3c,&STR_kit_polish,&STR_kit);
    RefSlot::assignRetaining(&local_1b0,piVar6);
    FUN_0044bb80(&local_3c);
    piVar6 = local_1b0;
    local_1b8 = (int *)&stack0xfffffe34;
    piVar5 = makeCallbackJob(&local_16c);
    local_1b8 = (int *)&stack0xfffffe34;
    SequenceJob::append(piVar7,(int *)*piVar5);
    FUN_0044bb80(&local_16c);
    local_1b8 = (int *)&stack0xfffffe2c;
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    iVar10 = *(int *)((int)this + 0xc);
    iVar8 = 5;
    iVar9 = 7;
    break;
  case (int *)0x7:
    local_1a4 = &stack0xfffffe2c;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_smoke,(int *)0x0,(int *)0x0);
    cVar11 = '\0';
    local_1b8 = (int *)&stack0xfffffe30;
    local_1ac = (int *)&stack0xfffffe20;
    piVar5 = CreateGoToObjectJob(&local_bc,param_1,param_2,STR_lir_tabacbox,STR_lir);
    local_1b8 = (int *)&stack0xfffffe2c;
    Actor::queueJob(param_2,(int *)*piVar5,param_1,cVar11);
    FUN_0044bb80(&local_bc);
    iVar10 = *(int *)((int)this + 0xc);
    iVar8 = 7;
    iVar9 = 8;
    break;
  case (int *)0x8:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_164);
    RefSlot::assignRetaining(&local_1a8,piVar6);
    FUN_0044bb80(&local_164);
    local_1b8 = (int *)&stack0xfffffe28;
    puVar4 = makeUseJob(&local_64,STR_neighbor,STR_give);
    piVar7 = local_1a8;
    local_1b8 = (int *)&stack0xfffffe34;
    SequenceJob::append(local_1a8,(int *)*puVar4);
    FUN_0044bb80(&local_64);
    piVar6 = FUN_00451f10(&local_15c,&STR_lir_tabacbox,&STR_lir);
    RefSlot::assignRetaining(&local_1b0,piVar6);
    FUN_0044bb80(&local_15c);
    piVar6 = local_1b0;
    local_1b8 = (int *)&stack0xfffffe34;
    piVar5 = makeCallbackJob(&local_b4);
    local_1b8 = (int *)&stack0xfffffe34;
    SequenceJob::append(piVar7,(int *)*piVar5);
    FUN_0044bb80(&local_b4);
    local_1b8 = (int *)&stack0xfffffe2c;
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    iVar10 = *(int *)((int)this + 0xc);
    iVar8 = 7;
    iVar9 = 9;
    break;
  case (int *)0x9:
    local_1a4 = &stack0xfffffe2c;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_phonograph,(int *)0x0,(int *)0x0);
    local_1b8 = (int *)&stack0xfffffe28;
    FUN_00479da0(param_1,param_2);
    iVar10 = *(int *)((int)this + 0xc);
    iVar8 = 9;
    iVar9 = 10;
    break;
  case (int *)0xa:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_154);
    RefSlot::assignRetaining(&local_1a8,piVar6);
    FUN_0044bb80(&local_154);
    local_1b8 = (int *)&stack0xfffffe28;
    puVar4 = makeUseJob(&local_24,STR_lir_lockedphono,STR_open);
    piVar7 = local_1a8;
    local_1b8 = (int *)&stack0xfffffe34;
    SequenceJob::append(local_1a8,(int *)*puVar4);
    FUN_0044bb80(&local_24);
    piVar6 = FUN_00451de0(&local_14c,&STR_lir_lockedphono,&STR_lir_phono_open);
    RefSlot::assignRetaining(&local_1b0,piVar6);
    FUN_0044bb80(&local_14c);
    piVar6 = local_1b0;
    local_1b8 = (int *)&stack0xfffffe34;
    piVar5 = makeCallbackJob(&local_ac);
    local_1b8 = (int *)&stack0xfffffe34;
    SequenceJob::append(piVar7,(int *)*piVar5);
    FUN_0044bb80(&local_ac);
    local_1b8 = (int *)&stack0xfffffe2c;
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    iVar10 = *(int *)((int)this + 0xc);
    iVar8 = 9;
    iVar9 = 0xb;
    break;
  case (int *)0xb:
    local_1a4 = &stack0xfffffe2c;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_records,(int *)0x0,(int *)0x0);
    local_1b8 = (int *)&stack0xfffffe28;
    FUN_00479da0(param_1,param_2);
    iVar10 = *(int *)((int)this + 0xc);
    iVar8 = 0xb;
    iVar9 = 0xc;
    break;
  case (int *)0xc:
    local_1a4 = &stack0xfffffe30;
    local_1b8 = (int *)&stack0xfffffe24;
    uStack_3 = uVar1;
    FUN_00479c70(param_1,param_2,STR_lir_records,STR_search_record);
    iVar10 = *(int *)((int)this + 0xc);
    iVar8 = 0xb;
    iVar9 = 0xd;
    break;
  case (int *)0xd:
    local_1a4 = &stack0xfffffe2c;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_phonograph,(int *)0x0,(int *)0x0);
    local_1b8 = (int *)&stack0xfffffe28;
    FUN_00479da0(param_1,param_2);
    iVar10 = *(int *)((int)this + 0xc);
    iVar8 = 0xd;
    iVar9 = 0xe;
    break;
  case (int *)0xe:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_144);
    RefSlot::assignRetaining(&local_1a8,piVar6);
    FUN_0044bb80(&local_144);
    local_1b8 = (int *)&stack0xfffffe2c;
    FUN_0047a0b0((int *)&local_1ac,param_1,STR_lir_phono_open);
    local_1b8 = (int *)&stack0xfffffe30;
    bVar2 = wstring_equals(local_1ac,STR_lir_phono_nail);
    if (bVar2) {
      piVar6 = makeFunctionCallbackJob(&local_5c,FUN_0047b350);
      piVar7 = local_1a8;
      local_1b8 = (int *)&stack0xfffffe34;
      SequenceJob::append(local_1a8,(int *)*piVar6);
      FUN_0044bb80(&local_5c);
      local_1b8 = (int *)&stack0xfffffe28;
      puVar4 = makeUseJob(&local_13c,local_1ac,STR_put_record);
      local_1b8 = (int *)&stack0xfffffe34;
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_13c);
      local_1b8 = (int *)&stack0xfffffe28;
      puVar4 = makeUseJob(&local_a4,STR_lir_phono_nail,STR_play);
      local_1b8 = (int *)&stack0xfffffe34;
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_a4);
      local_1b8 = (int *)&stack0xfffffe2c;
      piVar6 = makeTrickReactionJob(&local_134);
      local_1b8 = (int *)&stack0xfffffe34;
      SequenceJob::append(piVar7,(int *)*piVar6);
      FUN_0044bb80(&local_134);
      local_1b8 = (int *)&stack0xfffffe20;
      AddRepairJobs(param_1,param_2,piVar7,STR_lir_phono_nail);
      local_1b8 = (int *)&stack0xfffffe28;
      puVar4 = makeUseJob(&local_34,STR_lir_phono_open,STR_close);
      local_1b8 = (int *)&stack0xfffffe34;
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_34);
      piVar6 = FUN_00451de0(&local_12c,&STR_lir_phono_open,&STR_lir_lockedphono);
      RefSlot::assignRetaining(&local_1b0,piVar6);
      FUN_0044bb80(&local_12c);
      piVar6 = local_1b0;
      local_1b8 = (int *)&stack0xfffffe34;
      piVar5 = makeCallbackJob(&local_9c);
      local_1b8 = (int *)&stack0xfffffe34;
      _local_4 = CONCAT31(uStack_3,0x27);
      SequenceJob::append(piVar7,(int *)*piVar5);
      piVar5 = &local_9c;
    }
    else {
      local_1b8 = (int *)&stack0xfffffe28;
      puVar4 = makeUseJob(&local_124,local_1ac,STR_put_record);
      piVar7 = local_1a8;
      local_1b8 = (int *)&stack0xfffffe34;
      SequenceJob::append(local_1a8,(int *)*puVar4);
      FUN_0044bb80(&local_124);
      piVar6 = FUN_00451de0(&local_54,&STR_lir_phono_open,&STR_lir_phono_play);
      RefSlot::assignRetaining(&local_1b0,piVar6);
      FUN_0044bb80(&local_54);
      piVar6 = local_1b0;
      local_1b8 = (int *)&stack0xfffffe34;
      piVar5 = makeCallbackJob(&local_11c);
      local_1b8 = (int *)&stack0xfffffe34;
      _local_4 = CONCAT31(uStack_3,0x2a);
      SequenceJob::append(piVar7,(int *)*piVar5);
      piVar5 = &local_11c;
    }
    _local_4 = CONCAT31(uStack_3,0x20);
    FUN_0044bb80(piVar5);
    local_1b8 = (int *)&stack0xfffffe2c;
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    iVar10 = *(int *)((int)this + 0xc);
    iVar9 = 0xd;
    iVar8 = 0xf;
    goto LAB_004682e3;
  case (int *)0xf:
    local_1a4 = &stack0xfffffe2c;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_smoke,(int *)0x0,(int *)0x0);
    local_1b8 = (int *)&stack0xfffffe28;
    FUN_00479da0(param_1,param_2);
    iVar10 = *(int *)((int)this + 0xc);
    iVar8 = 0xf;
    iVar9 = 0x10;
    break;
  case (int *)0x10:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_94);
    RefSlot::assignRetaining(&local_1a8,piVar6);
    FUN_0044bb80(&local_94);
    local_1b8 = (int *)&stack0xfffffe2c;
    FUN_0047a0b0((int *)&local_1ac,param_1,STR_lir_tabacbox);
    local_1b8 = (int *)&stack0xfffffe30;
    bVar2 = wstring_equals(local_1ac,STR_lir_tabacbox_explosive);
    if (bVar2) {
      piVar6 = makeFunctionCallbackJob(&local_114,FUN_0047b350);
      piVar7 = local_1a8;
      local_1b8 = (int *)&stack0xfffffe34;
      SequenceJob::append(local_1a8,(int *)*piVar6);
      FUN_0044bb80(&local_114);
      local_1b8 = (int *)&stack0xfffffe28;
      puVar4 = makeUseJob(&local_14,local_1ac,STR_take);
      local_1b8 = (int *)&stack0xfffffe34;
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_14);
      piVar6 = FUN_00451e80(&local_10c,&local_1ac);
      RefSlot::assignRetaining(&local_1b0,piVar6);
      FUN_0044bb80(&local_10c);
      piVar6 = local_1b0;
      local_1b8 = (int *)&stack0xfffffe34;
      piVar5 = makeCallbackJob(&local_8c);
      local_1b8 = (int *)&stack0xfffffe34;
      SequenceJob::append(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_8c);
      local_1b8 = (int *)&stack0xfffffe28;
      puVar4 = makeUseJob(&local_104,STR_neighbor,STR_smokepipe_explosive);
      local_1b8 = (int *)&stack0xfffffe34;
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_104);
      local_1b8 = (int *)&stack0xfffffe2c;
      piVar5 = makeTrickReactionJob(&local_4c);
      local_1b8 = (int *)&stack0xfffffe34;
      _local_4 = CONCAT31(uStack_3,0x32);
      SequenceJob::append(piVar7,(int *)*piVar5);
      piVar5 = &local_4c;
    }
    else {
      local_1b8 = (int *)&stack0xfffffe28;
      puVar4 = makeUseJob(&local_fc,local_1ac,STR_take);
      piVar7 = local_1a8;
      local_1b8 = (int *)&stack0xfffffe34;
      SequenceJob::append(local_1a8,(int *)*puVar4);
      FUN_0044bb80(&local_fc);
      piVar6 = FUN_00451e80(&local_84,&local_1ac);
      RefSlot::assignRetaining(&local_1b0,piVar6);
      FUN_0044bb80(&local_84);
      piVar6 = local_1b0;
      local_1b8 = (int *)&stack0xfffffe34;
      piVar5 = makeCallbackJob(&local_f4);
      local_1b8 = (int *)&stack0xfffffe34;
      SequenceJob::append(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_f4);
      local_1b8 = (int *)&stack0xfffffe28;
      puVar4 = makeUseJob(&local_2c,STR_neighbor,STR_smokepipe);
      local_1b8 = (int *)&stack0xfffffe34;
      _local_4 = CONCAT31(uStack_3,0x36);
      SequenceJob::append(piVar7,(int *)*puVar4);
      piVar5 = &local_2c;
    }
    _local_4 = CONCAT31(uStack_3,0x2c);
    FUN_0044bb80(piVar5);
    local_1b8 = (int *)&stack0xfffffe2c;
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    local_1b8 = (int *)&stack0xfffffe30;
    bVar2 = isObjectPresent(param_1,STR_lir_phono_play);
    iVar9 = 0xf;
    if (bVar2) {
      iVar10 = *(int *)((int)this + 0xc);
      iVar8 = 0x11;
    }
    else {
      iVar10 = *(int *)((int)this + 0xc);
      iVar8 = 0x13;
    }
    goto LAB_004682e3;
  case (int *)0x11:
    local_1a4 = &stack0xfffffe2c;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_phonograph,(int *)0x0,(int *)0x0);
    local_1b8 = (int *)&stack0xfffffe28;
    FUN_00479da0(param_1,param_2);
    iVar10 = *(int *)((int)this + 0xc);
    iVar8 = 0x11;
    iVar9 = 0x12;
    break;
  case (int *)0x12:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_ec);
    RefSlot::assignRetaining(&local_1a8,piVar6);
    FUN_0044bb80(&local_ec);
    local_1b8 = (int *)&stack0xfffffe28;
    puVar4 = makeUseJob(&local_7c,STR_lir_phono_play,STR_close);
    piVar7 = local_1a8;
    local_1b8 = (int *)&stack0xfffffe34;
    SequenceJob::append(local_1a8,(int *)*puVar4);
    FUN_0044bb80(&local_7c);
    piVar6 = FUN_00451de0(&local_e4,&STR_lir_phono_play,&STR_lir_lockedphono);
    RefSlot::assignRetaining(&local_1b0,piVar6);
    FUN_0044bb80(&local_e4);
    piVar6 = local_1b0;
    local_1b8 = (int *)&stack0xfffffe34;
    piVar5 = makeCallbackJob(&local_1a0);
    local_1b8 = (int *)&stack0xfffffe34;
    SequenceJob::append(piVar7,(int *)*piVar5);
    FUN_0044bb80(&local_1a0);
    local_1b8 = (int *)&stack0xfffffe2c;
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    iVar10 = *(int *)((int)this + 0xc);
    iVar8 = 0x11;
    iVar9 = 0x13;
    break;
  case (int *)0x13:
    local_1a4 = &stack0xfffffe2c;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_gun,(int *)0x0,(int *)0x0);
    local_1b8 = (int *)&stack0xfffffe28;
    FUN_00479da0(param_1,param_2);
    iVar10 = *(int *)((int)this + 0xc);
    iVar8 = 0x13;
    iVar9 = 0x14;
    break;
  case (int *)0x14:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_dc);
    RefSlot::assignRetaining(&local_1a8,piVar6);
    FUN_0044bb80(&local_dc);
    local_1b8 = (int *)&stack0xfffffe34;
    FUN_004652e0(&local_1ac,param_1);
    FUN_00409860(&local_1b8,(int *)&local_1ac);
    local_1b4 = &stack0xfffffe30;
    bVar2 = wstring_equals(local_1ac,STR_bas_gun_loaded);
    if (bVar2) {
      piVar6 = makeFunctionCallbackJob(&local_74,FUN_0047b350);
      piVar7 = local_1a8;
      local_1b4 = &stack0xfffffe34;
      SequenceJob::append(local_1a8,(int *)*piVar6);
      FUN_0044bb80(&local_74);
      local_1b4 = &stack0xfffffe28;
      puVar4 = makeUseJob(&local_19c,local_1ac,STR_take);
      local_1b4 = &stack0xfffffe34;
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_19c);
      piVar6 = FUN_00451e80(&local_198,&local_1ac);
      RefSlot::assignRetaining(&local_1b0,piVar6);
      FUN_0044bb80(&local_198);
      local_1b4 = &stack0xfffffe34;
      piVar6 = makeCallbackJob(&local_190);
      local_1b4 = &stack0xfffffe34;
      SequenceJob::append(piVar7,(int *)*piVar6);
      FUN_0044bb80(&local_190);
      local_1b4 = &stack0xfffffe28;
      puVar4 = makeUseJob(&local_188,STR_neighbor,STR_shoot_loaded);
      local_1b4 = &stack0xfffffe34;
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_188);
      local_1b4 = &stack0xfffffe2c;
      piVar6 = makeTrickReactionJob(&local_180);
      local_1b4 = &stack0xfffffe34;
      _local_4 = CONCAT31(uStack_3,0x43);
      SequenceJob::append(piVar7,(int *)*piVar6);
      piVar6 = &local_180;
LAB_00467250:
      _local_4 = CONCAT31(uStack_3,0x3d);
      FUN_0044bb80(piVar6);
      RefSlot::assignRetaining(&local_1b8,(int *)&STR_bas_gun);
    }
    else {
      local_1b4 = &stack0xfffffe30;
      bVar2 = wstring_equals(local_1ac,STR_bas_gun_loaded_plugged);
      if (bVar2) {
        piVar6 = makeFunctionCallbackJob(&local_178,FUN_0047b350);
        piVar7 = local_1a8;
        local_1b4 = &stack0xfffffe34;
        SequenceJob::append(local_1a8,(int *)*piVar6);
        FUN_0044bb80(&local_178);
        local_1b4 = &stack0xfffffe28;
        puVar4 = makeUseJob(&local_170,local_1ac,STR_take);
        local_1b4 = &stack0xfffffe34;
        SequenceJob::append(piVar7,(int *)*puVar4);
        FUN_0044bb80(&local_170);
        piVar6 = FUN_00451e80(&local_168,&local_1ac);
        RefSlot::assignRetaining(&local_1b0,piVar6);
        FUN_0044bb80(&local_168);
        local_1b4 = &stack0xfffffe34;
        piVar6 = makeCallbackJob(&local_160);
        local_1b4 = &stack0xfffffe34;
        SequenceJob::append(piVar7,(int *)*piVar6);
        FUN_0044bb80(&local_160);
        local_1b4 = &stack0xfffffe28;
        puVar4 = makeUseJob(&local_158,STR_neighbor,STR_shoot_loaded_plugged);
        local_1b4 = &stack0xfffffe34;
        SequenceJob::append(piVar7,(int *)*puVar4);
        FUN_0044bb80(&local_158);
        local_1b4 = &stack0xfffffe2c;
        piVar6 = makeTrickReactionJob(&local_150);
        local_1b4 = &stack0xfffffe34;
        _local_4 = CONCAT31(uStack_3,0x49);
        SequenceJob::append(piVar7,(int *)*piVar6);
        piVar6 = &local_150;
        goto LAB_00467250;
      }
      local_1b4 = &stack0xfffffe30;
      bVar2 = wstring_equals(local_1ac,STR_bas_gun);
      if (bVar2) {
LAB_00467499:
        cVar11 = '\x01';
      }
      else {
        local_1b4 = &stack0xfffffe30;
        bVar2 = wstring_equals(local_1ac,STR_bas_gun_plugged);
        cVar11 = '\0';
        if (bVar2) goto LAB_00467499;
      }
      FUN_00422c40(cVar11,"Level_Hunter::Run : Unknown gun");
      local_1b4 = &stack0xfffffe28;
      puVar4 = makeUseJob(&local_148,local_1ac,STR_take);
      piVar7 = local_1a8;
      local_1b4 = &stack0xfffffe34;
      SequenceJob::append(local_1a8,(int *)*puVar4);
      FUN_0044bb80(&local_148);
      piVar6 = FUN_00451e80(&local_140,&local_1ac);
      RefSlot::assignRetaining(&local_1b0,piVar6);
      FUN_0044bb80(&local_140);
      local_1b4 = &stack0xfffffe34;
      piVar6 = makeCallbackJob(&local_138);
      local_1b4 = &stack0xfffffe34;
      SequenceJob::append(piVar7,(int *)*piVar6);
      FUN_0044bb80(&local_138);
      local_1b4 = &stack0xfffffe28;
      puVar4 = makeUseJob(&local_130,STR_neighbor,STR_shoot_klick);
      local_1b4 = &stack0xfffffe34;
      SequenceJob::append(piVar7,(int *)*puVar4);
      _local_4 = CONCAT31(uStack_3,0x3d);
      FUN_0044bb80(&local_130);
    }
    local_1b4 = &stack0xfffffe28;
    puVar4 = makeUseJob(&local_128,STR_neighbor,STR_give);
    local_1b4 = &stack0xfffffe34;
    SequenceJob::append(piVar7,(int *)*puVar4);
    FUN_0044bb80(&local_128);
    piVar6 = FUN_00451f10(&local_120,&local_1b8,&STR_bas);
    RefSlot::assignRetaining(&local_1b0,piVar6);
    FUN_0044bb80(&local_120);
    piVar6 = local_1b0;
    local_1b4 = &stack0xfffffe34;
    piVar5 = makeCallbackJob(&local_118);
    local_1b4 = &stack0xfffffe34;
    SequenceJob::append(piVar7,(int *)*piVar5);
    FUN_0044bb80(&local_118);
    local_1b4 = &stack0xfffffe2c;
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    ScriptState::setStateResumeAndAux(this,0x15,*(undefined4 *)((int)this + 0xc),0x13);
    FUN_0044bb80((int *)&local_1b8);
    piVar5 = (int *)FUN_0044bb80((int *)&local_1ac);
    uVar1 = uStack_3;
    goto switchD_004659ec_default;
  case (int *)0x15:
    local_1b4 = &stack0xfffffe2c;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_hat,(int *)0x0,(int *)0x0);
    local_1b4 = &stack0xfffffe28;
    FUN_00479da0(param_1,param_2);
    iVar10 = *(int *)((int)this + 0xc);
    iVar8 = 0x15;
    iVar9 = 0x16;
    break;
  case (int *)0x16:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_110);
    RefSlot::assignRetaining(&local_1a8,piVar6);
    FUN_0044bb80(&local_110);
    local_1b4 = &stack0xfffffe2c;
    FUN_0047a0b0((int *)&local_1b8,param_1,STR_bed_hat);
    local_1b4 = &stack0xfffffe30;
    bVar2 = wstring_equals(local_1b8,STR_bed_stickyhat);
    *(bool *)((int)this + 0x1e) = bVar2;
    *(undefined1 *)((int)this + 0x1d) = 1;
    local_1b4 = &stack0xfffffe28;
    puVar4 = makeUseJob(&local_108,local_1b8,STR_take);
    piVar7 = local_1a8;
    local_1b4 = &stack0xfffffe34;
    SequenceJob::append(local_1a8,(int *)*puVar4);
    FUN_0044bb80(&local_108);
    piVar6 = FUN_00451e80(&local_100,&local_1b8);
    RefSlot::assignRetaining(&local_1b0,piVar6);
    FUN_0044bb80(&local_100);
    piVar6 = local_1b0;
    local_1b4 = &stack0xfffffe34;
    piVar5 = makeCallbackJob(&local_f8);
    local_1b4 = &stack0xfffffe34;
    SequenceJob::append(piVar7,(int *)*piVar5);
    FUN_0044bb80(&local_f8);
    local_1b4 = &stack0xfffffe28;
    puVar4 = makeUseJob(&local_f0,STR_neighbor,STR_takehat);
    local_1b4 = &stack0xfffffe34;
    SequenceJob::append(piVar7,(int *)*puVar4);
    FUN_0044bb80(&local_f0);
    local_1b4 = &stack0xfffffe2c;
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    ScriptState::setStateResumeAndAux(this,0x17,*(undefined4 *)((int)this + 0xc),0x15);
    piVar5 = (int *)FUN_0044bb80((int *)&local_1b8);
    uVar1 = uStack_3;
    goto switchD_004659ec_default;
  case (int *)0x17:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_e8);
    RefSlot::assignRetaining(&local_1a8,piVar6);
    FUN_0044bb80(&local_e8);
    local_1b4 = &stack0xfffffe2c;
    uVar3 = FUN_0047a130(param_1,STR_bed_medalbox,STR_bed_medalbox_rat);
    if ((char)uVar3 == '\0') {
      piVar6 = FUN_00451e80(&local_b0,&STR_bed_medalbox);
      RefSlot::assignRetaining(&local_1b0,piVar6);
      FUN_0044bb80(&local_b0);
      local_1b4 = &stack0xfffffe34;
      piVar6 = makeCallbackJob(&local_a8);
      piVar7 = local_1a8;
      local_1b4 = &stack0xfffffe34;
      SequenceJob::append(local_1a8,(int *)*piVar6);
      FUN_0044bb80(&local_a8);
      local_1b4 = &stack0xfffffe28;
      puVar4 = makeUseJob(&local_a0,STR_neighbor,STR_wearmedals);
      local_1b4 = &stack0xfffffe34;
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_a0);
      piVar6 = FUN_00451f10(&local_98,&STR_bed_medalbox,&STR_bed);
      RefSlot::assignRetaining(&local_1b0,piVar6);
      FUN_0044bb80(&local_98);
      piVar6 = local_1b0;
      local_1b4 = &stack0xfffffe34;
      piVar5 = makeCallbackJob(&local_90);
      _local_4 = CONCAT31(uStack_3,0x62);
      local_1b4 = &stack0xfffffe34;
      SequenceJob::append(piVar7,(int *)*piVar5);
      piVar5 = &local_90;
    }
    else {
      piVar6 = makeFunctionCallbackJob(&local_e0,FUN_0047b350);
      piVar7 = local_1a8;
      local_1b4 = &stack0xfffffe34;
      SequenceJob::append(local_1a8,(int *)*piVar6);
      FUN_0044bb80(&local_e0);
      piVar6 = FUN_00451e80(&local_d8,&STR_bed_medalbox_rat);
      RefSlot::assignRetaining(&local_1b0,piVar6);
      FUN_0044bb80(&local_d8);
      local_1b4 = &stack0xfffffe34;
      piVar6 = makeCallbackJob(&local_d0);
      local_1b4 = &stack0xfffffe34;
      SequenceJob::append(piVar7,(int *)*piVar6);
      FUN_0044bb80(&local_d0);
      local_1b4 = &stack0xfffffe24;
      piVar6 = makeTrickReactionJobWithAction(&local_c8);
      local_1b4 = &stack0xfffffe34;
      SequenceJob::append(piVar7,(int *)*piVar6);
      FUN_0044bb80(&local_c8);
      piVar6 = FUN_00451f10(&local_c0,&STR_bed_medalbox,&STR_bed);
      RefSlot::assignRetaining(&local_1b0,piVar6);
      FUN_0044bb80(&local_c0);
      piVar6 = local_1b0;
      local_1b4 = &stack0xfffffe34;
      piVar5 = makeCallbackJob(&local_b8);
      local_1b4 = &stack0xfffffe34;
      _local_4 = CONCAT31(uStack_3,0x5d);
      SequenceJob::append(piVar7,(int *)*piVar5);
      piVar5 = &local_b8;
    }
    FUN_0044bb80(piVar5);
    local_1b4 = &stack0xfffffe2c;
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    iVar10 = *(int *)((int)this + 0xc);
    iVar8 = 0x15;
    iVar9 = 0x18;
    break;
  case (int *)0x18:
    local_1b4 = &stack0xfffffe30;
    uStack_3 = uVar1;
    Level_Hunter::queueHatSequence(this,param_1,param_2);
    iVar10 = *(int *)((int)this + 0xc);
    iVar8 = 0x15;
    iVar9 = 0x19;
    break;
  case (int *)0x19:
    local_1b4 = &stack0xfffffe2c;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_horn,(int *)0x0,(int *)0x0);
    local_1b4 = &stack0xfffffe28;
    FUN_00479da0(param_1,param_2);
    iVar10 = *(int *)((int)this + 0xc);
    iVar8 = 0x19;
    iVar9 = 0x1a;
    break;
  case (int *)0x1a:
    uStack_3 = uVar1;
    piVar6 = makeSequenceJob(&local_88);
    RefSlot::assignRetaining(&local_1a8,piVar6);
    FUN_0044bb80(&local_88);
    local_1b4 = &stack0xfffffe2c;
    FUN_0047a0b0((int *)&local_1ac,param_1,STR_bal_woodhorn);
    local_1b4 = &stack0xfffffe30;
    bVar2 = wstring_equals(local_1ac,STR_bal_balloonhorn);
    if (bVar2) {
      piVar6 = makeFunctionCallbackJob(&local_80,FUN_0047b350);
      piVar7 = local_1a8;
      local_1b4 = &stack0xfffffe34;
      SequenceJob::append(local_1a8,(int *)*piVar6);
      FUN_0044bb80(&local_80);
      local_1b4 = &stack0xfffffe28;
      puVar4 = makeUseJob(&local_78,local_1ac,STR_take);
      local_1b4 = &stack0xfffffe34;
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_78);
      piVar6 = FUN_00451e80(&local_70,&local_1ac);
      RefSlot::assignRetaining(&local_1b0,piVar6);
      FUN_0044bb80(&local_70);
      local_1b4 = &stack0xfffffe34;
      piVar6 = makeCallbackJob(&local_68);
      local_1b4 = &stack0xfffffe34;
      SequenceJob::append(piVar7,(int *)*piVar6);
      FUN_0044bb80(&local_68);
      local_1b4 = &stack0xfffffe28;
      puVar4 = makeUseJob(&local_60,STR_neighbor,STR_blowballoon);
      local_1b4 = &stack0xfffffe34;
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_60);
      local_1b4 = &stack0xfffffe2c;
      piVar6 = makeTrickReactionJob(&local_58);
      local_1b4 = &stack0xfffffe34;
      SequenceJob::append(piVar7,(int *)*piVar6);
      _local_4 = CONCAT31(uStack_3,100);
      FUN_0044bb80(&local_58);
      RefSlot::assignRetaining(&local_1ac,(int *)&STR_bal_woodhorn);
    }
    else {
      local_1b4 = &stack0xfffffe28;
      puVar4 = makeUseJob(&local_50,local_1ac,STR_take);
      piVar7 = local_1a8;
      local_1b4 = &stack0xfffffe34;
      SequenceJob::append(local_1a8,(int *)*puVar4);
      FUN_0044bb80(&local_50);
      piVar6 = FUN_00451e80(&local_48,&local_1ac);
      RefSlot::assignRetaining(&local_1b0,piVar6);
      FUN_0044bb80(&local_48);
      local_1b4 = &stack0xfffffe34;
      piVar6 = makeCallbackJob(&local_40);
      local_1b4 = &stack0xfffffe34;
      SequenceJob::append(piVar7,(int *)*piVar6);
      FUN_0044bb80(&local_40);
      local_1b4 = &stack0xfffffe28;
      puVar4 = makeUseJob(&local_38,STR_neighbor,STR_blowhorn);
      local_1b4 = &stack0xfffffe34;
      SequenceJob::append(piVar7,(int *)*puVar4);
      _local_4 = CONCAT31(uStack_3,100);
      FUN_0044bb80(&local_38);
    }
    local_1b4 = &stack0xfffffe28;
    puVar4 = makeUseJob(&local_30,STR_neighbor,STR_give);
    local_1b4 = &stack0xfffffe34;
    SequenceJob::append(piVar7,(int *)*puVar4);
    FUN_0044bb80(&local_30);
    piVar6 = FUN_00451f10(&local_28,&local_1ac,&STR_bal);
    RefSlot::assignRetaining(&local_1b0,piVar6);
    FUN_0044bb80(&local_28);
    piVar6 = local_1b0;
    local_1b4 = &stack0xfffffe34;
    piVar5 = makeCallbackJob(&local_20);
    local_1b4 = &stack0xfffffe34;
    SequenceJob::append(piVar7,(int *)*piVar5);
    _local_4 = CONCAT31(uStack_3,100);
    FUN_0044bb80(&local_20);
    local_1b4 = &stack0xfffffe2c;
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    iVar10 = *(int *)((int)this + 0xc);
    iVar9 = 0x19;
    iVar8 = 1;
LAB_004682e3:
    ScriptState::setStateResumeAndAux(this,iVar8,iVar10,iVar9);
    piVar5 = (int *)FUN_0044bb80((int *)&local_1ac);
    uVar1 = uStack_3;
    goto switchD_004659ec_default;
  case (int *)0x1b:
    local_1b4 = &stack0xfffffe2c;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_noise,(int *)0x0,(int *)0x0);
    local_1b4 = &stack0xfffffe30;
    (**(code **)(*param_1 + 0x20))();
    cVar11 = '\0';
    local_1b4 = &stack0xfffffe30;
    *(undefined4 *)((int)param_2 + 0x38) = 2;
    local_1b8 = (int *)&stack0xfffffe2c;
    piVar5 = makeWalkToRoomJob((int *)&local_1a4);
    local_1b4 = &stack0xfffffe2c;
    Actor::queueJob(param_2,(int *)*piVar5,param_1,cVar11);
    FUN_0044bb80((int *)&local_1a4);
    iVar8 = *(int *)((int)this + 0x14);
    iVar10 = 0x1b;
    iVar9 = 0x1c;
    break;
  case (int *)0x1c:
    local_1b4 = &stack0xfffffe2c;
    uStack_3 = uVar1;
    FUN_0047a690(param_1,param_2);
    iVar8 = *(int *)((int)this + 0x14);
    iVar10 = 0x1d;
    iVar9 = 0x1d;
    break;
  case (int *)0x1d:
    iVar9 = *(int *)((int)this + 0x14);
    iVar10 = iVar9;
    iVar8 = iVar9;
    uStack_3 = uVar1;
    break;
  case (int *)0x1e:
    param_1[0x20] = 1;
    piVar5 = param_1;
    uVar1 = uStack_3;
  default:
    goto switchD_004659ec_default;
  }
  piVar5 = (int *)ScriptState::setStateResumeAndAux(this,iVar9,iVar10,iVar8);
  uVar1 = uStack_3;
switchD_004659ec_default:
  uStack_3 = uVar1;
  if (piVar6 != (int *)0x0) {
    piVar5 = (int *)(**(code **)(*piVar6 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,1);
  if (piVar7 != (int *)0x0) {
    piVar5 = (int *)(**(code **)(*piVar7 + 4))();
  }
  return (uint)piVar5 & 0xffffff00;
}

// ===== 0x4684c0  create_Level_Hunter  (185 байт)  [high: создатель класса из LevelFactory::createLevel]
undefined4 * __cdecl create_Level_Hunter(undefined4 *param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(0x24);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    Level_Hunter::initFields(piVar1);
    *piVar1 = (int)&PTR_FUN_004e41cc;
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

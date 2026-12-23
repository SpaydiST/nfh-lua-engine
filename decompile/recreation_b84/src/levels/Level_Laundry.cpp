// Скрипты уровня; создатели: laundry, laundry aux
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x454520–0x456f30, функций: 12.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x454520  FUN_00454520  (37 байт)
void __fastcall FUN_00454520(void *param_1)

{
  *(int *)((int)param_1 + 0x10) = *(int *)((int)param_1 + 0x10) + -1;
  if ((*(int *)((int)param_1 + 0x10) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_00451610((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x454550  FUN_00454550  (5 байт)
void __fastcall thunk_FUN_00451610(int param_1)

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

// ===== 0x454560  FUN_00454560  (29 байт)
int __fastcall FUN_00454560(int param_1)

{
  int iVar1;
  uint3 uVar2;
  
  iVar1 = *(int *)(param_1 + 0xc);
  uVar2 = (uint3)((uint)iVar1 >> 8);
  if ((((iVar1 != 0x14) && (iVar1 != 0x15)) && (iVar1 != 0x16)) && (iVar1 != 0x17)) {
    return (uint)uVar2 << 8;
  }
  return CONCAT31(uVar2,1);
}

// ===== 0x454580  Level_Laundry_Aux::initFields  (20 байт)  [high: Level_Laundry.cpp:53. 0x456e90 create_Level_Laundry_Aux: new(0x10) → инициализация с PTR_LAB_004e2154 → PTR_FUN_004e216c; финальная запись через extraout_ECX]
void __fastcall Level_Laundry_Aux::initFields(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[2] = 1;
  *param_1 = &PTR_LAB_004e2154;
  return;
}

// ===== 0x4545a0  Level_Laundry::initFields  (36 байт)  [high: Level_Laundry.cpp:63. 0x456f30 create_Level_Laundry: new(0x24) → инициализация с PTR_LAB_004e2184 → PTR_FUN_004e21d4]
void __fastcall Level_Laundry::initFields(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[2] = 1;
  *param_1 = &PTR_LAB_004e2184;
  param_1[6] = 0;
  param_1[3] = 0;
  param_1[5] = 0;
  param_1[4] = 0;
  *(undefined1 *)(param_1 + 7) = 0;
  return;
}

// ===== 0x4545d0  FUN_004545d0  (35 байт)
int __fastcall FUN_004545d0(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0xc);
  if (((iVar1 != 0x11) && (iVar1 != 0x12)) && (iVar1 != 0x13)) {
    iVar1 = FUN_00454560(param_1);
    if ((char)iVar1 == '\0') {
      return iVar1;
    }
  }
  return CONCAT31((int3)((uint)iVar1 >> 8),1);
}

// ===== 0x454600  onBehavior_454600  (1158 байт)  [medium: сравнивает: ironing, alarm, dirtycarpet]
void __thiscall
onBehavior_454600(void *this,void *param_1,void *param_2,undefined4 *param_3,int *param_4,int *param_5)

{
  bool bVar1;
  int *piVar2;
  undefined4 uVar3;
  int *piVar4;
  int iVar5;
  undefined4 *puVar6;
  int *piVar7;
  int iVar8;
  int iVar9;
  int *local_24;
  int *local_20;
  int *piStack_1c;
  int *local_18;
  int *local_14;
  undefined4 local_10;
  
  piVar7 = (int *)0x0;
  local_14 = (int *)0x0;
  local_10 = 0;
  local_24 = (int *)0x0;
  uStack_3 = 0;
  if (((uint)param_5 & 0x100) == 0) {
    local_18 = (int *)&stack0xffffffc8;
    uStack_3 = 0;
    piVar4 = param_4;
    piVar2 = FUN_00418130(param_1,(int *)&local_20);
    Level::findGLObject((void *)*piVar2,&param_5,piVar4);
    if (local_20 != (int *)0x0) {
      (**(code **)(*local_20 + 4))();
    }
    local_20 = (int *)0x0;
    FUN_00422c40(param_5 != (int *)0x0,"Level_Laundry::handleTrigger : Object not found");
    piVar4 = GLObject::getRoom(param_5,(int *)&local_18);
    piVar4 = FUN_00418130((void *)*piVar4,(int *)&piStack_1c);
    if ((undefined4 *)*piVar4 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar4)();
    }
    local_24 = (int *)*piVar4;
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
  param_5 = (int *)&stack0xffffffbc;
  uVar3 = onBehavior_47b930(param_1,param_2,param_3,param_4);
  if ((char)uVar3 == '\0') {
    param_5 = (int *)&stack0xffffffc4;
    bVar1 = wstring_equals(param_3,STR_ironing);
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
      piVar4 = makeFunctionCallbackJob((int *)&param_5,FUN_0047b350);
      local_18 = (int *)&stack0xffffffc8;
      SequenceJob::append(piVar7,(int *)*piVar4);
      if (param_5 != (int *)0x0) {
        (**(code **)(*param_5 + 4))();
      }
      param_5 = (int *)&stack0xffffffc8;
      local_18 = (int *)&stack0xffffffc0;
      piVar4 = CreateGoToObjXJob((int *)&param_5,param_1,param_2,STR_bed_ironingboard_burn);
      local_18 = (int *)&stack0xffffffc8;
      SequenceJob::append(piVar7,(int *)*piVar4);
      if (param_5 != (int *)0x0) {
        (**(code **)(*param_5 + 4))();
      }
      param_5 = (int *)&stack0xffffffc8;
      iVar5 = getActorMotionClass(param_2);
      param_5 = (int *)&stack0xffffffc0;
      if (iVar5 == 1) {
        local_18 = (int *)&stack0xffffffbc;
        param_5 = (int *)&stack0xffffffc0;
        puVar6 = makeUseJob(&param_5,STR_neighbor,STR_doubletake1);
      }
      else {
        local_18 = (int *)&stack0xffffffbc;
        puVar6 = makeUseJob(&param_5,STR_neighbor,STR_doubletake3);
      }
      local_18 = (int *)&stack0xffffffc8;
      SequenceJob::append(piVar7,(int *)*puVar6);
      if (param_5 != (int *)0x0) {
        (**(code **)(*param_5 + 4))();
      }
      param_5 = (int *)&stack0xffffffc8;
      local_18 = (int *)&stack0xffffffb8;
      piVar4 = makeTrickReactionJobWithAction((int *)&param_5);
      local_18 = (int *)&stack0xffffffc8;
      SequenceJob::append(piVar7,(int *)*piVar4);
      if (param_5 != (int *)0x0) {
        (**(code **)(*param_5 + 4))();
      }
      param_5 = (int *)&stack0xffffffb4;
      AddRepairJobs(param_1,param_2,piVar7,STR_bed_ironingboard_burn);
      param_5 = (int *)&stack0xffffffc0;
      Actor::queueJob(param_2,piVar7,param_1,'\0');
    }
    else {
      param_5 = (int *)&stack0xffffffc4;
      bVar1 = wstring_equals(param_3,STR_alarm);
      if (bVar1) {
        RefSlot::assignRetaining((void *)((int)this + 0x18),(int *)&local_24);
        param_5 = (int *)&stack0xffffffc8;
        iVar5 = FUN_004545d0((int)this);
        if ((char)iVar5 != '\0') goto LAB_00454a4f;
        iVar5 = *(int *)((int)this + 0x14);
        iVar9 = 0x11;
        iVar8 = 0x11;
      }
      else {
        param_5 = (int *)&stack0xffffffc4;
        bVar1 = wstring_equals(param_3,STR_dirtycarpet);
        if (!bVar1) goto LAB_00454a4f;
        iVar5 = FUN_00454560((int)this);
        if ((char)iVar5 != '\0') goto LAB_00454a4f;
        iVar5 = *(int *)((int)this + 0x14);
        iVar9 = 0x14;
        iVar8 = 0x14;
      }
      ScriptState::setStateResumeAndAux(this,iVar8,iVar9,iVar5);
    }
  }
LAB_00454a4f:
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,3);
  if (piVar7 != (int *)0x0) {
    (**(code **)(*piVar7 + 4))();
  }
  return;
}

// ===== 0x454a90  onBehavior_454a90  (187 байт)  [medium: сравнивает: alarm, dirtycarpet]
uint __thiscall onBehavior_454a90(void *this,undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  bool bVar1;
  uint uVar2;
  undefined3 extraout_var;
  
  bVar1 = wstring_equals(param_3,STR_alarm);
  if (bVar1) {
    uVar2 = FUN_004545d0((int)this);
    if ((char)uVar2 != '\0') goto LAB_00454b21;
  }
  bVar1 = wstring_equals(param_3,STR_dirtycarpet);
  uVar2 = CONCAT31(extraout_var,bVar1);
  if (bVar1) {
    uVar2 = FUN_00454560((int)this);
    if ((char)uVar2 != '\0') {
LAB_00454b21:
      return uVar2 & 0xffffff00;
    }
  }
  return CONCAT31((int3)(uVar2 >> 8),1);
}

// ===== 0x454b50  Level_Laundry_Aux::run  (761 байт)  [high: слот 2 vtable = run]
uint Level_Laundry_Aux::run(void *param_1,void *param_2)

{
  bool bVar1;
  int *piVar2;
  undefined3 extraout_var;
  uint uVar3;
  undefined3 extraout_var_00;
  undefined4 *puVar4;
  ushort *puVar5;
  int *piStack_30;
  int *piStack_2c;
  int *piStack_28;
  int *local_24;
  int *local_20;
  int *piStack_1c;
  int *local_18;
  int *local_14;
  undefined1 *puStack_10;
  
  local_14 = (int *)&stack0xffffffb8;
  local_4._0_1_ = 2;
  local_4._1_3_ = 0;
  puVar4 = STR_woody;
  piVar2 = FUN_00418130(param_1,(int *)&local_24);
  local_4._0_1_ = 4;
  Level::findGLObject((void *)*piVar2,&local_18,puVar4);
  local_4._0_1_ = 6;
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  local_14 = (int *)&stack0xffffffb8;
  local_24 = (int *)0x0;
  local_4._0_1_ = 7;
  puVar4 = STR_neighbor;
  piVar2 = FUN_00418130(param_1,(int *)&local_20);
  local_4._0_1_ = 9;
  Level::findGLObject((void *)*piVar2,&piStack_2c,puVar4);
  local_4._0_1_ = 0xb;
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
  }
  local_20 = (int *)0x0;
  GLObject::getRoom(local_18,(int *)&piStack_30);
  local_4._0_1_ = 0xc;
  GLObject::getRoom(piStack_2c,(int *)&piStack_28);
  local_4._0_1_ = 0xd;
  if (piStack_30 == (int *)0x0) {
LAB_00454c90:
    if (piStack_28 != (int *)0x0) {
      puStack_10 = &stack0xffffffb8;
      local_4._0_1_ = 0x11;
      puVar4 = STR_bal;
      piVar2 = GLObject::getRoom(piStack_2c,(int *)&local_14);
      local_4._0_1_ = 0x12;
      piVar2 = FUN_00418130((void *)*piVar2,(int *)&piStack_1c);
      puStack_10 = &stack0xffffffb4;
      local_4._0_1_ = 0x15;
      bVar1 = wstring_equals((undefined4 *)*piVar2,puVar4);
      local_4._0_1_ = 0x14;
      if (piStack_1c != (int *)0x0) {
        (**(code **)(*piStack_1c + 4))();
      }
      piStack_1c = (int *)0x0;
      local_4._0_1_ = 0xd;
      if (local_14 != (int *)0x0) {
        (**(code **)(*local_14 + 4))();
      }
      if (bVar1) goto LAB_00454d19;
    }
    puVar5 = (ushort *)&DAT_4e18fc;
    piVar2 = GLObject::getAnimationName(param_2,(int *)&local_14);
    puStack_10 = &stack0xffffffb4;
    local_4._0_1_ = 0x17;
    bVar1 = FUN_00413840((undefined4 *)*piVar2,puVar5);
    uVar3 = CONCAT31(extraout_var_00,bVar1);
    puVar4 = STR_flyin;
    if (local_14 != (int *)0x0) {
      uVar3 = (**(code **)(*local_14 + 4))();
      puVar4 = STR_flyin;
    }
  }
  else {
    local_14 = (int *)&stack0xffffffb8;
    local_4._0_1_ = 0xe;
    puVar4 = STR_bal;
    piVar2 = FUN_00418130(piStack_30,(int *)&piStack_1c);
    local_14 = (int *)&stack0xffffffb4;
    local_4._0_1_ = 0x10;
    bVar1 = wstring_equals((undefined4 *)*piVar2,puVar4);
    local_4._0_1_ = 0xd;
    if (piStack_1c != (int *)0x0) {
      (**(code **)(*piStack_1c + 4))();
    }
    if (!bVar1) goto LAB_00454c90;
LAB_00454d19:
    puVar5 = (ushort *)&DAT_4e21cc;
    piVar2 = GLObject::getAnimationName(param_2,(int *)&local_14);
    puStack_10 = &stack0xffffffb4;
    local_4._0_1_ = 0x16;
    bVar1 = FUN_00413840((undefined4 *)*piVar2,puVar5);
    uVar3 = CONCAT31(extraout_var,bVar1);
    puVar4 = STR_flyout;
    if (local_14 != (int *)0x0) {
      uVar3 = (**(code **)(*local_14 + 4))();
      puVar4 = STR_flyout;
    }
  }
  if (bVar1) {
    puStack_10 = &stack0xffffffac;
    uVar3 = FUN_00479ba0(param_1,param_2,puVar4);
  }
  local_4._0_1_ = 0xc;
  if (piStack_28 != (int *)0x0) {
    uVar3 = (**(code **)(*piStack_28 + 4))();
  }
  piStack_28 = (int *)0x0;
  local_4._0_1_ = 0xb;
  if (piStack_30 != (int *)0x0) {
    uVar3 = (**(code **)(*piStack_30 + 4))();
  }
  piStack_30 = (int *)0x0;
  local_4._0_1_ = 6;
  if (piStack_2c != (int *)0x0) {
    uVar3 = (**(code **)(*piStack_2c + 4))();
  }
  piStack_2c = (int *)0x0;
  if (local_18 != (int *)0x0) {
    uVar3 = (**(code **)(*local_18 + 4))();
  }
  return uVar3 & 0xffffff00;
}

// ===== 0x454e50  Level_Laundry::run  (8144 байт)  [high: слот 2 vtable = run]
uint __thiscall Level_Laundry::run(void *this,int *param_1,void *param_2)

{
  undefined3 uVar1;
  bool bVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  int *piVar5;
  undefined1 **ppuVar6;
  int *piVar7;
  int iVar8;
  int iVar9;
  char cVar10;
  int iVar11;
  char *pcVar12;
  int *local_144;
  int *local_140;
  int *local_13c;
  undefined1 *local_138;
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
  int iStack_f0;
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
  undefined1 *local_70;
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
  local_13c = (int *)0x0;
  local_144 = (int *)0x0;
  uStack_3 = 0;
  uVar1 = uStack_3;
  uStack_3 = 0;
  piVar5 = *(int **)((int)this + 0xc);
  switch(*(int **)((int)this + 0xc)) {
  case (int *)0x0:
  case (int *)0x1:
    local_138 = &stack0xfffffe9c;
    World::postNeighborIcon(param_1,STR_detergent,(int *)0x0,(int *)0x0);
    local_140 = (int *)&stack0xfffffe98;
    FUN_00479da0(param_1,param_2);
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 1;
    iVar8 = 2;
    break;
  case (int *)0x2:
    local_138 = &stack0xfffffea0;
    local_140 = (int *)&stack0xfffffe94;
    FUN_00479c70(param_1,param_2,STR_kit_detergent,STR_take);
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 1;
    iVar8 = 3;
    break;
  case (int *)0x3:
    local_138 = &stack0xfffffe9c;
    World::postNeighborIcon(param_1,STR_washing_machine,(int *)0x0,(int *)0x0);
    local_140 = (int *)&stack0xfffffe98;
    FUN_00479da0(param_1,param_2);
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 3;
    iVar8 = 4;
    break;
  case (int *)0x4:
    piVar7 = makeSequenceJob(&local_5c);
    RefSlot::assignRetaining(&local_13c,piVar7);
    FUN_0044bb80(&local_5c);
    FUN_0047a0b0((int *)&local_140,param_1,STR_bas_washingmachine);
    bVar2 = wstring_equals(local_140,STR_bas_washingmachine_wine);
    if (bVar2) {
      piVar5 = makeFunctionCallbackJob(&local_18,FUN_0047b350);
      piVar7 = local_13c;
      SequenceJob::append(local_13c,(int *)*piVar5);
      FUN_0044bb80(&local_18);
      puVar4 = makeUseJob(&local_10,local_140,STR_give);
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_10);
      puVar4 = makeUseJob(&local_12c,local_140,STR_wash);
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_12c);
      puVar4 = makeUseJob(&local_9c,local_140,STR_get_clothes);
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_9c);
      piVar5 = makeTrickReactionJob(&local_124);
      SequenceJob::append(piVar7,(int *)*piVar5);
      _local_4 = CONCAT31(uStack_3,5);
      FUN_0044bb80(&local_124);
      AddRepairJobs(param_1,param_2,piVar7,STR_bas_washingmachine_wine);
    }
    else {
      puVar4 = makeUseJob(&local_54,local_140,STR_give);
      piVar7 = local_13c;
      SequenceJob::append(local_13c,(int *)*puVar4);
      FUN_0044bb80(&local_54);
      puVar4 = makeUseJob(&local_11c,local_140,STR_wash);
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_11c);
      puVar4 = makeUseJob(&local_94,local_140,STR_get_clothes);
      SequenceJob::append(piVar7,(int *)*puVar4);
      _local_4 = CONCAT31(uStack_3,5);
      FUN_0044bb80(&local_94);
    }
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    ScriptState::setStateResumeAndAux(this,5,*(undefined4 *)((int)this + 0xc),3);
    piVar5 = (int *)FUN_0044bb80((int *)&local_140);
    uVar1 = uStack_3;
    goto switchD_00454e9c_default;
  case (int *)0x5:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_tumble_drier,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 5;
    iVar8 = 6;
    break;
  case (int *)0x6:
    uStack_3 = uVar1;
    piVar7 = makeSequenceJob(&local_114);
    RefSlot::assignRetaining(&local_13c,piVar7);
    FUN_0044bb80(&local_114);
    FUN_0047a0b0((int *)&local_140,param_1,STR_bas_tumbledrier);
    bVar2 = wstring_equals(local_140,STR_bas_tumbledrier_smashed);
    if (bVar2) {
      piVar5 = makeFunctionCallbackJob(&local_14,FUN_0047b350);
      piVar7 = local_13c;
      SequenceJob::append(local_13c,(int *)*piVar5);
      FUN_0044bb80(&local_14);
      puVar4 = makeUseJob(&local_10c,local_140,STR_give);
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_10c);
      puVar4 = makeUseJob(&local_8c,local_140,STR_dry);
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_8c);
      piVar5 = makeTrickReactionJob(&local_104);
      SequenceJob::append(piVar7,(int *)*piVar5);
      _local_4 = CONCAT31(uStack_3,0xf);
      FUN_0044bb80(&local_104);
      AddRepairJobs(param_1,param_2,piVar7,STR_bas_tumbledrier_smashed);
    }
    else {
      puVar4 = makeUseJob(&local_4c,local_140,STR_give);
      piVar7 = local_13c;
      SequenceJob::append(local_13c,(int *)*puVar4);
      FUN_0044bb80(&local_4c);
      puVar4 = makeUseJob(&local_fc,local_140,STR_dry);
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_fc);
      puVar4 = makeUseJob(&local_84,STR_bas_tumbledrier,STR_take);
      SequenceJob::append(piVar7,(int *)*puVar4);
      _local_4 = CONCAT31(uStack_3,0xf);
      FUN_0044bb80(&local_84);
    }
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    ScriptState::setStateResumeAndAux(this,7,*(undefined4 *)((int)this + 0xc),5);
    piVar5 = (int *)FUN_0044bb80((int *)&local_140);
    uVar1 = uStack_3;
    goto switchD_00454e9c_default;
  case (int *)0x7:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_ironing,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 7;
    iVar8 = 8;
    break;
  case (int *)0x8:
    uStack_3 = uVar1;
    piVar7 = makeSequenceJob(&local_f4);
    RefSlot::assignRetaining(&local_13c,piVar7);
    FUN_0044bb80(&local_f4);
    puVar4 = makeUseJob(&local_2c,STR_bed_ironingboard,STR_give);
    piVar7 = local_13c;
    SequenceJob::append(local_13c,(int *)*puVar4);
    FUN_0044bb80(&local_2c);
    piVar5 = FUN_00451de0(&local_ec,&STR_bed_ironingboard,&STR_bed_ironingboard_clothes);
    RefSlot::assignRetaining(&local_144,piVar5);
    FUN_0044bb80(&local_ec);
    piVar5 = makeCallbackJob(&local_7c);
    SequenceJob::append(piVar7,(int *)*piVar5);
    FUN_0044bb80(&local_7c);
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 7;
    iVar8 = 9;
    break;
  case (int *)0x9:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_laundry_rack,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 9;
    iVar8 = 10;
    break;
  case (int *)0xa:
    uStack_3 = uVar1;
    piVar7 = makeSequenceJob(&local_e4);
    RefSlot::assignRetaining(&local_13c,piVar7);
    FUN_0044bb80(&local_e4);
    puVar4 = makeUseJob(&local_44,STR_bal_noclothes,STR_putclothes);
    piVar7 = local_13c;
    SequenceJob::append(local_13c,(int *)*puVar4);
    FUN_0044bb80(&local_44);
    piVar5 = FUN_00451de0(&local_dc,&STR_bal_noclothes,&STR_bal_clothes);
    RefSlot::assignRetaining(&local_144,piVar5);
    FUN_0044bb80(&local_dc);
    piVar5 = makeCallbackJob(&local_74);
    SequenceJob::append(piVar7,(int *)*piVar5);
    FUN_0044bb80(&local_74);
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 9;
    iVar8 = 0xb;
    break;
  case (int *)0xb:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_aquarium,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 0xb;
    iVar8 = 0xc;
    break;
  case (int *)0xc:
    uStack_3 = uVar1;
    piVar7 = makeSequenceJob(&local_d4);
    RefSlot::assignRetaining(&local_13c,piVar7);
    FUN_0044bb80(&local_d4);
    uVar3 = FUN_0047a130(param_1,STR_wor_fishfood,STR_wor_fishfood_soap);
    if ((char)uVar3 == '\0') {
      piVar7 = FUN_00451e80(&local_64,&STR_wor_fishfood);
      RefSlot::assignRetaining(&local_144,piVar7);
      FUN_0044bb80(&local_64);
      piVar5 = makeCallbackJob(&local_b4);
      piVar7 = local_13c;
      SequenceJob::append(local_13c,(int *)*piVar5);
      FUN_0044bb80(&local_b4);
      puVar4 = makeUseJob(&local_24,STR_wor_aquarium,STR_feed);
      _local_4 = CONCAT31(uStack_3,0x28);
      SequenceJob::append(piVar7,(int *)*puVar4);
      piVar5 = &local_24;
    }
    else {
      piVar5 = makeFunctionCallbackJob(&local_1c,FUN_0047b350);
      piVar7 = local_13c;
      SequenceJob::append(local_13c,(int *)*piVar5);
      FUN_0044bb80(&local_1c);
      piVar5 = FUN_00451e80(&local_cc,&STR_wor_fishfood_soap);
      RefSlot::assignRetaining(&local_144,piVar5);
      FUN_0044bb80(&local_cc);
      piVar5 = makeCallbackJob(&local_6c);
      SequenceJob::append(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_6c);
      puVar4 = makeUseJob(&local_c4,STR_wor_aquarium,STR_feedsoap);
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_c4);
      piVar5 = makeTrickReactionJob(&local_3c);
      SequenceJob::append(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_3c);
      puVar4 = makeUseJob(&local_bc,STR_wor_aquarium,STR_repair);
      _local_4 = CONCAT31(uStack_3,0x25);
      SequenceJob::append(piVar7,(int *)*puVar4);
      piVar5 = &local_bc;
    }
    FUN_0044bb80(piVar5);
    piVar5 = FUN_00451f10(&local_ac,&STR_wor_fishfood,&STR_wor);
    RefSlot::assignRetaining(&local_144,piVar5);
    FUN_0044bb80(&local_ac);
    piVar5 = makeCallbackJob(&local_134);
    SequenceJob::append(piVar7,(int *)*piVar5);
    FUN_0044bb80(&local_134);
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 0xb;
    iVar8 = 0xd;
    break;
  case (int *)0xd:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_laundry_rack,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 0xd;
    iVar8 = 0xe;
    break;
  case (int *)0xe:
    uStack_3 = uVar1;
    piVar7 = makeSequenceJob(&local_a4);
    RefSlot::assignRetaining(&local_13c,piVar7);
    FUN_0044bb80(&local_a4);
    uVar3 = FUN_0047a130(param_1,STR_bal_clothes,STR_bal_clothes_food);
    piVar7 = local_13c;
    if ((char)uVar3 != '\0') {
      piVar5 = makeFunctionCallbackJob(&local_34,FUN_0047b350);
      SequenceJob::append(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_34);
      piVar5 = makeTrickReactionJob(&local_130);
      SequenceJob::append(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_130);
      AddRepairJobs(param_1,param_2,piVar7,STR_bal_clothes_food);
    }
    puVar4 = makeUseJob(&local_128,STR_bal_clothes,STR_take);
    SequenceJob::append(piVar7,(int *)*puVar4);
    FUN_0044bb80(&local_128);
    piVar5 = FUN_00451de0(&local_120,&STR_bal_clothes,&STR_bal_noclothes);
    RefSlot::assignRetaining(&local_144,piVar5);
    FUN_0044bb80(&local_120);
    piVar5 = makeCallbackJob(&local_118);
    SequenceJob::append(piVar7,(int *)*piVar5);
    FUN_0044bb80(&local_118);
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    bVar2 = isObjectPresent(param_1,STR_bed_ironingboard);
    iVar11 = 0xd;
    if (bVar2) {
      iVar8 = 1;
      iVar9 = *(int *)((int)this + 0xc);
    }
    else {
      iVar8 = 0xf;
      iVar9 = *(int *)((int)this + 0xc);
    }
    break;
  case (int *)0xf:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_ironing,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 0xf;
    iVar8 = 0x10;
    break;
  case (int *)0x10:
    uStack_3 = uVar1;
    piVar7 = makeSequenceJob(&local_110);
    RefSlot::assignRetaining(&local_13c,piVar7);
    FUN_0044bb80(&local_110);
    bVar2 = isObjectPresent(param_1,STR_bed_ironingboard_clothes);
    piVar7 = local_13c;
    if (bVar2) {
      puVar4 = makeUseJob(&local_108,STR_bed_ironingboard_clothes,STR_iron);
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_108);
      piVar5 = FUN_00451de0(&local_100,&STR_bed_ironingboard_clothes,&STR_bed_ironingboard);
      RefSlot::assignRetaining(&local_144,piVar5);
      FUN_0044bb80(&local_100);
      piVar5 = makeCallbackJob(&local_f8);
      SequenceJob::append(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_f8);
    }
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 0xf;
    iVar8 = 1;
    break;
  case (int *)0x11:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_noise,(int *)0x0,(int *)0x0);
    (**(code **)(*param_1 + 0x20))();
    cVar10 = '\0';
    *(undefined4 *)((int)param_2 + 0x38) = 2;
    local_140 = (int *)&stack0xfffffe9c;
    piVar5 = makeWalkToRoomJob(&iStack_f0);
    Actor::queueJob(param_2,(int *)*piVar5,param_1,cVar10);
    FUN_0044bb80(&iStack_f0);
    iVar11 = *(int *)((int)this + 0x14);
    iVar9 = 0x11;
    iVar8 = 0x12;
    break;
  case (int *)0x12:
    uStack_3 = uVar1;
    FUN_0047a690(param_1,param_2);
    iVar11 = *(int *)((int)this + 0x14);
    iVar9 = 0x13;
    iVar8 = 0x13;
    break;
  case (int *)0x13:
  case (int *)0x17:
    iVar8 = *(int *)((int)this + 0x14);
    iVar9 = iVar8;
    iVar11 = iVar8;
    uStack_3 = uVar1;
    break;
  case (int *)0x14:
    pcVar12 = "Level_Laundry::run : Carpet is not dirty";
    uStack_3 = uVar1;
    uVar3 = FUN_0047a130(param_1,STR_lir_carpet,STR_lir_dirtycarpet);
    FUN_00422c40((char)uVar3,pcVar12);
    FUN_00479ba0(param_1,param_2,STR_search);
    iVar11 = *(int *)((int)this + 0x14);
    iVar9 = *(int *)((int)this + 0xc);
    iVar8 = 0x15;
    break;
  case (int *)0x15:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_vacuum,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    iVar11 = *(int *)((int)this + 0x14);
    iVar9 = *(int *)((int)this + 0xc);
    iVar8 = 0x16;
    break;
  case (int *)0x16:
    uStack_3 = uVar1;
    piVar7 = makeSequenceJob(&local_e8);
    RefSlot::assignRetaining(&local_13c,piVar7);
    FUN_0044bb80(&local_e8);
    uVar3 = FUN_0047a130(param_1,STR_lir_vacuum,STR_lir_vacuum_hole);
    if ((char)uVar3 == '\0') {
      puVar4 = makeUseJob(&local_68,STR_lir_vacuum,STR_take);
      piVar7 = local_13c;
      SequenceJob::append(local_13c,(int *)*puVar4);
      FUN_0044bb80(&local_68);
      piVar5 = FUN_00451e80(&local_60,&STR_lir_vacuum);
      RefSlot::assignRetaining(&local_144,piVar5);
      FUN_0044bb80(&local_60);
      piVar5 = makeCallbackJob(&local_58);
      SequenceJob::append(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_58);
      piVar5 = create_ApproachJob(&local_50);
      SequenceJob::append(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_50);
      puVar4 = makeUseJob(&local_48,STR_lir_dirtycarpet,STR_vacuum);
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_48);
      piVar5 = FUN_00451de0(&local_40,&STR_lir_dirtycarpet,&STR_lir_carpet);
      RefSlot::assignRetaining(&local_144,piVar5);
      FUN_0044bb80(&local_40);
      piVar5 = makeCallbackJob(&local_38);
      SequenceJob::append(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_38);
      piVar5 = create_ApproachJob(&local_30);
      SequenceJob::append(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_30);
      puVar4 = makeUseJob(&local_28,STR_lir_vacuum,STR_give);
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_28);
      piVar5 = FUN_00451f10(&local_20,&STR_lir_vacuum,&STR_lir);
      RefSlot::assignRetaining(&local_144,piVar5);
      FUN_0044bb80(&local_20);
      piVar5 = makeCallbackJob((int *)&local_138);
      _local_4 = CONCAT31(uStack_3,0x52);
      SequenceJob::append(piVar7,(int *)*piVar5);
      ppuVar6 = &local_138;
    }
    else {
      piVar5 = makeFunctionCallbackJob(&local_e0,FUN_0047b350);
      piVar7 = local_13c;
      SequenceJob::append(local_13c,(int *)*piVar5);
      FUN_0044bb80(&local_e0);
      puVar4 = makeUseJob(&local_d8,STR_lir_vacuum_hole,STR_take);
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_d8);
      piVar5 = FUN_00451e80(&local_d0,&STR_lir_vacuum_hole);
      RefSlot::assignRetaining(&local_144,piVar5);
      FUN_0044bb80(&local_d0);
      piVar5 = makeCallbackJob(&local_c8);
      SequenceJob::append(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_c8);
      piVar5 = create_ApproachJob(&local_c0);
      SequenceJob::append(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_c0);
      puVar4 = makeUseJob(&local_b8,STR_lir_dirtycarpet,STR_vacuum_hole);
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_b8);
      piVar5 = makeTrickReactionJobWithAction(&local_b0);
      SequenceJob::append(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_b0);
      puVar4 = makeUseJob(&local_a8,STR_lir_dirtycarpet,STR_repair);
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_a8);
      puVar4 = makeUseJob(&local_a0,STR_lir_dirtycarpet,STR_vacuum2);
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_a0);
      piVar5 = FUN_00451de0(&local_98,&STR_lir_dirtycarpet,&STR_lir_carpet);
      RefSlot::assignRetaining(&local_144,piVar5);
      FUN_0044bb80(&local_98);
      piVar5 = makeCallbackJob(&local_90);
      SequenceJob::append(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_90);
      piVar5 = create_ApproachJob(&local_88);
      SequenceJob::append(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_88);
      puVar4 = makeUseJob(&local_80,STR_lir_vacuum,STR_give);
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_80);
      piVar5 = FUN_00451f10(&local_78,&STR_lir_vacuum,&STR_lir);
      RefSlot::assignRetaining(&local_144,piVar5);
      FUN_0044bb80(&local_78);
      piVar5 = makeCallbackJob((int *)&local_70);
      _local_4 = CONCAT31(uStack_3,0x47);
      SequenceJob::append(piVar7,(int *)*piVar5);
      ppuVar6 = &local_70;
    }
    FUN_0044bb80((int *)ppuVar6);
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    iVar11 = *(int *)((int)this + 0x14);
    iVar9 = 0x17;
    iVar8 = 0x17;
    break;
  case (int *)0x18:
    param_1[0x20] = 1;
    piVar5 = param_1;
    uVar1 = uStack_3;
  default:
    goto switchD_00454e9c_default;
  }
  piVar5 = (int *)ScriptState::setStateResumeAndAux(this,iVar8,iVar9,iVar11);
  uVar1 = uStack_3;
switchD_00454e9c_default:
  uStack_3 = uVar1;
  if (local_144 != (int *)0x0) {
    piVar5 = (int *)(**(code **)(*local_144 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,1);
  if (piVar7 != (int *)0x0) {
    piVar5 = (int *)(**(code **)(*piVar7 + 4))();
  }
  return (uint)piVar5 & 0xffffff00;
}

// ===== 0x456e90  create_Level_Laundry_Aux  (155 байт)  [high: создатель класса из LevelFactory::createLevel]
undefined4 * __cdecl create_Level_Laundry_Aux(undefined4 *param_1)

{
  undefined4 *puVar1;
  int *extraout_ECX;
  int *piVar2;
  
  puVar1 = operator_new(0x10);
  if (puVar1 == (undefined4 *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    Level_Laundry_Aux::initFields(puVar1);
    *extraout_ECX = (int)&PTR_FUN_004e216c;
    extraout_ECX[3] = 0;
    piVar2 = extraout_ECX;
  }
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  *param_1 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  return param_1;
}

// ===== 0x456f30  create_Level_Laundry  (155 байт)  [high: создатель класса из LevelFactory::createLevel]
undefined4 * __cdecl create_Level_Laundry(undefined4 *param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(0x24);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    Level_Laundry::initFields(piVar1);
    *piVar1 = (int)&PTR_FUN_004e21d4;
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

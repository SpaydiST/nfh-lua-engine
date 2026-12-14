// Скрипты уровня; создатели: art, art aux
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x456fd0–0x459060, функций: 12.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x456fd0  FUN_00456fd0  (24 байт)
int __fastcall FUN_00456fd0(int param_1)

{
  int iVar1;
  uint3 uVar2;
  
  iVar1 = *(int *)(param_1 + 0xc);
  uVar2 = (uint3)((uint)iVar1 >> 8);
  if (((iVar1 != 0x13) && (iVar1 != 0x14)) && (iVar1 != 0x15)) {
    return (uint)uVar2 << 8;
  }
  return CONCAT31(uVar2,1);
}

// ===== 0x456ff0  FUN_00456ff0  (20 байт)
void __fastcall FUN_00456ff0(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[2] = 1;
  *param_1 = &PTR_LAB_004e2664;
  return;
}

// ===== 0x457010  FUN_00457010  (91 байт)
void __fastcall FUN_00457010(int param_1)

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

// ===== 0x457070  FUN_00457070  (11 байт)
void __fastcall FUN_00457070(int param_1)

{
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  return;
}

// ===== 0x457080  FUN_00457080  (36 байт)
void __fastcall FUN_00457080(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[2] = 1;
  *param_1 = &PTR_LAB_004e26a0;
  param_1[6] = 0;
  param_1[3] = 0;
  param_1[5] = 0;
  param_1[4] = 0;
  param_1[7] = 0;
  return;
}

// ===== 0x4570b0  FUN_004570b0  (479 байт)
void __thiscall
FUN_004570b0(void *this,void *param_1,void *param_2,undefined4 *param_3,int *param_4,int *param_5)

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
    FUN_00448bf0((void *)*piVar2,&param_5,piVar3);
    local_4._0_1_ = 0xb;
    if (local_24 != (int *)0x0) {
      (**(code **)(*local_24 + 4))();
    }
    local_24 = (int *)0x0;
    FUN_00422c40(param_5 != (int *)0x0,"Level_Fitness::handleTrigger : Object not found");
    piVar3 = FUN_00444b00(param_5,(int *)&local_18);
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
      iVar5 = FUN_00456fd0((int)this);
      if ((char)iVar5 == '\0') {
        FUN_0045c600(this_00,0x13,0x13,*(undefined4 *)((int)this + 0x14));
      }
    }
  }
  if (piVar3 != (int *)0x0) {
    (**(code **)(*piVar3 + 4))();
  }
  return;
}

// ===== 0x457290  FUN_00457290  (124 байт)
uint __thiscall FUN_00457290(void *this,undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  bool bVar1;
  undefined3 extraout_var;
  uint uVar2;
  
  bVar1 = wstring_equals(param_3,STR_alarm);
  uVar2 = CONCAT31(extraout_var,bVar1);
  if (bVar1) {
    uVar2 = FUN_00456fd0((int)this);
    if ((char)uVar2 != '\0') {
      return uVar2 & 0xffffff00;
    }
  }
  return CONCAT31((int3)(uVar2 >> 8),1);
}

// ===== 0x457310  Level_Art_Aux::run  (761 байт)  [high: слот 2 vtable = run]
uint Level_Art_Aux::run(void *param_1,void *param_2)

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
  FUN_00448bf0((void *)*piVar2,&local_18,puVar4);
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
  FUN_00448bf0((void *)*piVar2,&piStack_2c,puVar4);
  local_4._0_1_ = 0xb;
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
  }
  local_20 = (int *)0x0;
  FUN_00444b00(local_18,(int *)&piStack_30);
  local_4._0_1_ = 0xc;
  FUN_00444b00(piStack_2c,(int *)&piStack_28);
  local_4._0_1_ = 0xd;
  if (piStack_30 == (int *)0x0) {
LAB_00457450:
    if (piStack_28 != (int *)0x0) {
      puStack_10 = &stack0xffffffb8;
      local_4._0_1_ = 0x11;
      puVar4 = STR_bal;
      piVar2 = FUN_00444b00(piStack_2c,(int *)&local_14);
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
      if (bVar1) goto LAB_004574d9;
    }
    puVar5 = (ushort *)&DAT_4e26b8;
    piVar2 = FUN_00445070(param_2,(int *)&local_14);
    puStack_10 = &stack0xffffffb4;
    local_4._0_1_ = 0x17;
    bVar1 = FUN_00413840((undefined4 *)*piVar2,puVar5);
    uVar3 = CONCAT31(extraout_var_00,bVar1);
    puVar4 = STR_return;
    if (local_14 != (int *)0x0) {
      uVar3 = (**(code **)(*local_14 + 4))();
      puVar4 = STR_return;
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
    if (!bVar1) goto LAB_00457450;
LAB_004574d9:
    puVar5 = (ushort *)&DAT_4e21cc;
    piVar2 = FUN_00445070(param_2,(int *)&local_14);
    puStack_10 = &stack0xffffffb4;
    local_4._0_1_ = 0x16;
    bVar1 = FUN_00413840((undefined4 *)*piVar2,puVar5);
    uVar3 = CONCAT31(extraout_var,bVar1);
    puVar4 = STR_try_to_flee;
    if (local_14 != (int *)0x0) {
      uVar3 = (**(code **)(*local_14 + 4))();
      puVar4 = STR_try_to_flee;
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

// ===== 0x457610  FUN_00457610  (151 байт)
undefined4 * __thiscall FUN_00457610(void *this,undefined4 *param_1,undefined4 *param_2)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00479930(this_00,(undefined4 *)*param_1,(undefined4 *)*param_2);
    *this_00 = &PTR_FUN_004e2694;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x4576b0  Level_Art::run  (6321 байт)  [high: слот 2 vtable = run]
uint __thiscall Level_Art::run(void *this,int *param_1,void *param_2)

{
  undefined3 uVar1;
  bool bVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  int *piVar5;
  uint uVar6;
  int *piVar7;
  int iVar8;
  int iVar9;
  char cVar10;
  int iVar11;
  int *local_ec;
  int *local_e8;
  int *local_e4;
  char local_dd;
  undefined1 *local_dc;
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
  
  piVar7 = (int *)0x0;
  local_e8 = (int *)0x0;
  local_e4 = (int *)0x0;
  uVar6 = *(uint *)((int)this + 0xc);
  uStack_3 = 0;
  uVar1 = uStack_3;
  uStack_3 = 0;
  switch(uVar6) {
  case 0:
  case 0xe:
    uStack_3 = uVar1;
    FUN_00437f70(param_1,STR_painting,(int *)0x0,(int *)0x0);
    FUN_00479d10(param_1,param_2);
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 0xe;
    iVar8 = 0xf;
    break;
  case 1:
    local_dc = &stack0xfffffef4;
    FUN_00437f70(param_1,STR_camera,(int *)0x0,(int *)0x0);
    local_ec = (int *)&stack0xfffffef0;
    FUN_00479da0(param_1,param_2);
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 1;
    iVar8 = 2;
    break;
  case 2:
    piVar7 = FUN_00476770(&local_7c);
    FUN_0045f670(&local_e8,piVar7);
    FUN_0044bb80(&local_7c);
    local_ec = (int *)&stack0xfffffef4;
    uVar3 = FUN_0047a130(param_1,STR_bed_camera,STR_bed_camera_flashy);
    if ((char)uVar3 == '\0') {
      local_ec = (int *)&stack0xfffffef0;
      puVar4 = FUN_00477f60(&local_bc,STR_bed_camera,STR_flash);
      piVar7 = local_e8;
      local_ec = (int *)&stack0xfffffefc;
      _local_4 = CONCAT31(uStack_3,0xc);
      FUN_004766e0(local_e8,(int *)*puVar4);
      piVar5 = &local_bc;
    }
    else {
      piVar5 = FUN_0047c6c0(&local_18,FUN_0047b350);
      piVar7 = local_e8;
      local_ec = (int *)&stack0xfffffefc;
      FUN_004766e0(local_e8,(int *)*piVar5);
      FUN_0044bb80(&local_18);
      local_ec = (int *)&stack0xfffffef0;
      puVar4 = FUN_00477f60(&local_10,STR_bed_camera_flashy,STR_flash);
      local_ec = (int *)&stack0xfffffefc;
      FUN_004766e0(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_10);
      piVar5 = FUN_00451de0(&local_1c,&STR_bed_camera_flashy,&STR_bed_camera);
      FUN_0045f670(&local_e4,piVar5);
      FUN_0044bb80(&local_1c);
      local_ec = (int *)&stack0xfffffefc;
      piVar5 = FUN_0047c640(&local_cc);
      local_ec = (int *)&stack0xfffffefc;
      FUN_004766e0(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_cc);
      piVar5 = FUN_00457610(&local_6c,&STR_bed_camera,&STR_empty);
      FUN_0045f670(&local_e4,piVar5);
      FUN_0044bb80(&local_6c);
      local_ec = (int *)&stack0xfffffefc;
      piVar5 = FUN_0047c640(&local_c4);
      local_ec = (int *)&stack0xfffffefc;
      FUN_004766e0(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_c4);
      local_ec = (int *)&stack0xfffffef4;
      piVar5 = FUN_0047c290(&local_3c);
      local_ec = (int *)&stack0xfffffefc;
      _local_4 = CONCAT31(uStack_3,0xb);
      FUN_004766e0(piVar7,(int *)*piVar5);
      piVar5 = &local_3c;
    }
    FUN_0044bb80(piVar5);
    local_ec = (int *)&stack0xfffffef4;
    FUN_00444d30(param_2,piVar7,param_1,'\0');
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 1;
    iVar8 = 3;
    break;
  case 3:
    local_dc = &stack0xfffffef4;
    uStack_3 = uVar1;
    FUN_00437f70(param_1,STR_magnesium,(int *)0x0,(int *)0x0);
    local_ec = (int *)&stack0xfffffef0;
    FUN_00479da0(param_1,param_2);
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 3;
    iVar8 = 4;
    break;
  case 4:
    local_dc = &stack0xfffffef8;
    local_ec = (int *)&stack0xfffffeec;
    uStack_3 = uVar1;
    FUN_00479c70(param_1,param_2,STR_bed_magnesiumbottle,STR_take);
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 3;
    iVar8 = 5;
    break;
  case 5:
    local_dc = &stack0xfffffef4;
    uStack_3 = uVar1;
    FUN_00437f70(param_1,STR_camera,(int *)0x0,(int *)0x0);
    local_ec = (int *)&stack0xfffffef0;
    FUN_00479da0(param_1,param_2);
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 5;
    iVar8 = 6;
    break;
  case 6:
    local_dc = &stack0xfffffef8;
    local_ec = (int *)&stack0xfffffeec;
    uStack_3 = uVar1;
    FUN_00479c70(param_1,param_2,STR_bed_camera,STR_give);
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 5;
    iVar8 = 7;
    break;
  case 7:
    local_dc = &stack0xfffffef4;
    uStack_3 = uVar1;
    FUN_00437f70(param_1,STR_potterswheel,(int *)0x0,(int *)0x0);
    local_ec = (int *)&stack0xfffffef0;
    FUN_00479da0(param_1,param_2);
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 7;
    iVar8 = 8;
    break;
  case 8:
    uStack_3 = uVar1;
    piVar7 = FUN_00476770(&local_64);
    FUN_0045f670(&local_e8,piVar7);
    FUN_0044bb80(&local_64);
    FUN_0047a0b0((int *)&local_ec,param_1,STR_kit_potterswheel);
    uVar3 = FUN_0047a130(param_1,STR_kit_stool,STR_kit_stool_pins);
    piVar7 = local_e8;
    if ((char)uVar3 != '\0') {
      piVar5 = FUN_0047c6c0(&local_b4,FUN_0047b350);
      FUN_004766e0(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_b4);
      piVar5 = FUN_00473e20(&local_24);
      FUN_004766e0(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_24);
      puVar4 = FUN_00477f60(&local_ac,local_ec,STR_cry);
      FUN_004766e0(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_ac);
      puVar4 = FUN_00477f60(&local_5c,STR_neighbor,STR_hurt);
      FUN_004766e0(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_5c);
      piVar5 = FUN_0047c290(&local_a4);
      FUN_004766e0(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_a4);
      FUN_0047ae70(param_1,param_2,piVar7,STR_kit_stool_pins);
    }
    piVar5 = FUN_00473e20(&local_34);
    FUN_004766e0(piVar7,(int *)*piVar5);
    FUN_0044bb80(&local_34);
    FUN_00444d30(param_2,piVar7,param_1,'\0');
    FUN_0045c600(this,9,*(undefined4 *)((int)this + 0xc),7);
    uVar6 = FUN_0044bb80((int *)&local_ec);
    uVar1 = uStack_3;
    goto switchD_004576fc_default;
  case 9:
    uStack_3 = uVar1;
    piVar7 = FUN_00476770(&local_9c);
    FUN_0045f670(&local_e8,piVar7);
    FUN_0044bb80(&local_9c);
    uVar3 = FUN_0047a130(param_1,STR_kit_potterswheel,STR_kit_potterswheel_fast);
    if ((char)uVar3 == '\0') {
      puVar4 = FUN_00477f60(&local_d8,STR_kit_potterswheel,STR_potter);
      piVar7 = local_e8;
      FUN_004766e0(local_e8,(int *)*puVar4);
      FUN_0044bb80(&local_d8);
    }
    else {
      piVar5 = FUN_0047c6c0(&local_54,FUN_0047b350);
      piVar7 = local_e8;
      FUN_004766e0(local_e8,(int *)*piVar5);
      FUN_0044bb80(&local_54);
      puVar4 = FUN_00477f60(&local_94,STR_kit_potterswheel_fast,STR_potter_fast);
      FUN_004766e0(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_94);
      piVar5 = FUN_00444ad0(param_2,&local_14);
      local_dd = *piVar5 != 0;
      FUN_0044bb80(&local_14);
      if (local_dd != '\0') {
        FUN_00444ad0(param_2,&local_4c);
        piVar5 = FUN_00473ea0(&local_8c);
        FUN_004766e0(piVar7,(int *)*piVar5);
        FUN_0044bb80(&local_8c);
        FUN_0044bb80(&local_4c);
      }
      piVar5 = FUN_0047c290(&local_84);
      FUN_004766e0(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_84);
      piVar5 = FUN_0044ac80(&local_2c);
      FUN_004766e0(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_2c);
      FUN_0047ae70(param_1,param_2,piVar7,STR_kit_potterswheel_fast);
    }
    FUN_00444d30(param_2,piVar7,param_1,'\0');
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 7;
    iVar8 = 10;
    break;
  case 10:
    uStack_3 = uVar1;
    FUN_00437f70(param_1,STR_statue,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 10;
    iVar8 = 0xb;
    break;
  case 0xb:
    uStack_3 = uVar1;
    uVar3 = FUN_0047a130(param_1,STR_lir_statue,STR_lir_statue_broken);
    if ((char)uVar3 == '\0') {
      iVar9 = *(int *)((int)this + 0xc);
      iVar11 = 10;
      iVar8 = 0xc;
    }
    else {
      FUN_00479c70(param_1,param_2,STR_lir_statue_broken,STR_sigh);
      iVar9 = *(int *)((int)this + 0xc);
      iVar11 = 10;
      iVar8 = 0xe;
    }
    break;
  case 0xc:
    uStack_3 = uVar1;
    FUN_00437f70(param_1,STR_statue,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 0xc;
    iVar8 = 0xd;
    break;
  case 0xd:
    uStack_3 = uVar1;
    piVar7 = FUN_00476770(&local_44);
    FUN_0045f670(&local_e8,piVar7);
    FUN_0044bb80(&local_44);
    uVar3 = FUN_0047a130(param_1,STR_lir_footstool,STR_lir_footstool_unlocked);
    if ((char)uVar3 == '\0') {
      puVar4 = FUN_00477f60(&local_b8,STR_lir_footstool,STR_sculpt);
      piVar7 = local_e8;
      _local_4 = CONCAT31(uStack_3,0x23);
      FUN_004766e0(local_e8,(int *)*puVar4);
      piVar5 = &local_b8;
    }
    else {
      piVar5 = FUN_0047c6c0(&local_74,FUN_0047b350);
      piVar7 = local_e8;
      FUN_004766e0(local_e8,(int *)*piVar5);
      FUN_0044bb80(&local_74);
      puVar4 = FUN_00477f60(&local_d4,STR_lir_footstool_unlocked,STR_sculpt);
      FUN_004766e0(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_d4);
      piVar5 = FUN_00451de0(&local_d0,&STR_lir_statue,&STR_lir_statue_broken);
      FUN_0045f670(&local_e4,piVar5);
      FUN_0044bb80(&local_d0);
      piVar5 = FUN_0047c640(&local_c8);
      FUN_004766e0(piVar7,(int *)*piVar5);
      FUN_0044bb80(&local_c8);
      piVar5 = FUN_0047c290(&local_c0);
      _local_4 = CONCAT31(uStack_3,0x22);
      FUN_004766e0(piVar7,(int *)*piVar5);
      piVar5 = &local_c0;
    }
    FUN_0044bb80(piVar5);
    FUN_00444d30(param_2,piVar7,param_1,'\0');
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 0xc;
    iVar8 = 0xe;
    break;
  case 0xf:
    uStack_3 = uVar1;
    bVar2 = FUN_00479ff0(param_1,STR_aux);
    if (bVar2) {
      iVar9 = *(int *)((int)this + 0xc);
      iVar11 = 0xe;
      iVar8 = 0x11;
    }
    else {
      bVar2 = FUN_0047ad20(param_1,STR_bal_dove_free);
      iVar11 = 0xe;
      if (bVar2) {
        iVar8 = 0x11;
        iVar9 = *(int *)((int)this + 0xc);
      }
      else {
        iVar8 = 0x10;
        iVar9 = *(int *)((int)this + 0xc);
      }
    }
    break;
  case 0x10:
    uStack_3 = uVar1;
    piVar7 = FUN_00476770(&local_b0);
    FUN_0045f670(&local_e8,piVar7);
    FUN_0044bb80(&local_b0);
    piVar5 = FUN_0047c6c0(&local_a8,FUN_0047b350);
    piVar7 = local_e8;
    FUN_004766e0(local_e8,(int *)*piVar5);
    FUN_0044bb80(&local_a8);
    piVar5 = FUN_0044ac80(&local_a0);
    FUN_004766e0(piVar7,(int *)*piVar5);
    FUN_0044bb80(&local_a0);
    piVar5 = FUN_0047c290(&local_98);
    FUN_004766e0(piVar7,(int *)*piVar5);
    FUN_0044bb80(&local_98);
    FUN_00444d30(param_2,piVar7,param_1,'\0');
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 0xe;
    iVar8 = 0x11;
    break;
  case 0x11:
    uStack_3 = uVar1;
    FUN_00437f70(param_1,STR_painting,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 0x11;
    iVar8 = 0x12;
    break;
  case 0x12:
    uStack_3 = uVar1;
    piVar7 = FUN_00476770(&local_90);
    FUN_0045f670(&local_e8,piVar7);
    FUN_0044bb80(&local_90);
    bVar2 = FUN_00479ff0(param_1,STR_bal_picture_smeared);
    piVar7 = local_e8;
    if (bVar2) {
      bVar2 = FUN_00479ff0(param_1,STR_aux);
      if (bVar2) {
        piVar5 = FUN_0047c6c0(&local_88,FUN_0047b350);
        FUN_004766e0(piVar7,(int *)*piVar5);
        FUN_0044bb80(&local_88);
        piVar5 = FUN_0047c290(&local_80);
        FUN_004766e0(piVar7,(int *)*piVar5);
        FUN_0044bb80(&local_80);
        puVar4 = FUN_00477f60(&local_78,STR_bal_picture_smeared,STR_clean);
        FUN_004766e0(piVar7,(int *)*puVar4);
        FUN_0044bb80(&local_78);
        piVar5 = FUN_00451de0(&local_70,&STR_bal_picture_smeared,&STR_bal_picture_empty);
        FUN_0045f670(&local_e4,piVar5);
        FUN_0044bb80(&local_70);
        piVar5 = FUN_0047c640(&local_68);
        _local_4 = CONCAT31(uStack_3,0x2d);
        FUN_004766e0(piVar7,(int *)*piVar5);
        piVar5 = &local_68;
      }
      else {
        bVar2 = FUN_0047ad20(param_1,STR_bal_picture_smeared);
        if (!bVar2) {
          piVar5 = FUN_0047c6c0(&local_60,FUN_0047b350);
          FUN_004766e0(piVar7,(int *)*piVar5);
          FUN_0044bb80(&local_60);
          piVar5 = FUN_0047c290(&local_58);
          FUN_004766e0(piVar7,(int *)*piVar5);
          FUN_0044bb80(&local_58);
        }
        puVar4 = FUN_00477f60(&local_50,STR_bal_picture_smeared,STR_paint_nonsense);
        _local_4 = CONCAT31(uStack_3,0x30);
        FUN_004766e0(piVar7,(int *)*puVar4);
        piVar5 = &local_50;
      }
      FUN_0044bb80(piVar5);
    }
    bVar2 = FUN_00479ff0(param_1,STR_bal_picture_smeared);
    if (!bVar2) {
      bVar2 = FUN_00479ff0(param_1,STR_aux);
      if (bVar2) {
        bVar2 = FUN_00479ff0(param_1,STR_bal_picture);
        if ((bVar2) && (2 < *(int *)((int)this + 0x1c))) {
          puVar4 = FUN_00477f60(&local_48,STR_bal_picture,STR_clean);
          _local_4 = CONCAT31(uStack_3,0x31);
          FUN_004766e0(piVar7,(int *)*puVar4);
          piVar5 = &local_48;
LAB_00458cc6:
          FUN_0044bb80(piVar5);
          *(undefined4 *)((int)this + 0x1c) = 0;
        }
        else {
          bVar2 = FUN_00479ff0(param_1,STR_bal_picture_empty);
          if (bVar2) {
            piVar5 = FUN_00451de0(&local_40,&STR_bal_picture_empty,&STR_bal_picture);
            FUN_0045f670(&local_e4,piVar5);
            FUN_0044bb80(&local_40);
            piVar5 = FUN_0047c640(&local_38);
            _local_4 = CONCAT31(uStack_3,0x33);
            FUN_004766e0(piVar7,(int *)*piVar5);
            piVar5 = &local_38;
            goto LAB_00458cc6;
          }
        }
        iVar9 = *(int *)((int)this + 0x1c);
        *(int *)((int)this + 0x1c) = iVar9 + 1;
        puVar4 = FUN_00477f60(&local_30,STR_bal_picture,*(undefined4 **)(&STR_paint1 + iVar9 * 4));
        FUN_004766e0(piVar7,(int *)*puVar4);
        FUN_0044bb80(&local_30);
      }
      else {
        local_ec = (int *)&stack0xfffffee8;
        puVar4 = STR_paint_nonsense;
        piVar5 = FUN_0047a0b0(&local_20,param_1,STR_bal_picture);
        puVar4 = FUN_00477f60(&local_28,(int *)*piVar5,puVar4);
        FUN_004766e0(piVar7,(int *)*puVar4);
        FUN_0044bb80(&local_28);
        FUN_0044bb80(&local_20);
      }
    }
    FUN_00444d30(param_2,piVar7,param_1,'\0');
    iVar9 = *(int *)((int)this + 0xc);
    iVar11 = 0x11;
    iVar8 = 1;
    break;
  case 0x13:
    uStack_3 = uVar1;
    FUN_00437f70(param_1,STR_noise,(int *)0x0,(int *)0x0);
    (**(code **)(*param_1 + 0x20))();
    cVar10 = '\0';
    *(undefined4 *)((int)param_2 + 0x38) = 2;
    local_ec = (int *)&stack0xfffffef4;
    piVar5 = FUN_004764b0((int *)&local_dc);
    FUN_00444d30(param_2,(int *)*piVar5,param_1,cVar10);
    FUN_0044bb80((int *)&local_dc);
    iVar11 = *(int *)((int)this + 0x14);
    iVar9 = 0x13;
    iVar8 = 0x14;
    break;
  case 0x14:
    uStack_3 = uVar1;
    FUN_0047a690(param_1,param_2);
    iVar11 = *(int *)((int)this + 0x14);
    iVar9 = 0x15;
    iVar8 = 0x15;
    break;
  case 0x15:
    iVar8 = *(int *)((int)this + 0x14);
    iVar9 = iVar8;
    iVar11 = iVar8;
    uStack_3 = uVar1;
    break;
  case 0x16:
    param_1[0x20] = 1;
    uVar1 = uStack_3;
  default:
    goto switchD_004576fc_default;
  }
  uVar6 = FUN_0045c600(this,iVar8,iVar9,iVar11);
  uVar1 = uStack_3;
switchD_004576fc_default:
  uStack_3 = uVar1;
  if (local_e4 != (int *)0x0) {
    uVar6 = (**(code **)(*local_e4 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,1);
  if (piVar7 != (int *)0x0) {
    uVar6 = (**(code **)(*piVar7 + 4))();
  }
  return uVar6 & 0xffffff00;
}

// ===== 0x458fc0  create_Level_Art_Aux  (155 байт)  [high: создатель класса из LevelFactory::createLevel]
undefined4 * __cdecl create_Level_Art_Aux(undefined4 *param_1)

{
  undefined4 *puVar1;
  int *extraout_ECX;
  int *piVar2;
  
  puVar1 = operator_new(0x10);
  if (puVar1 == (undefined4 *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    FUN_00456ff0(puVar1);
    *extraout_ECX = (int)&PTR_FUN_004e267c;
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

// ===== 0x459060  create_Level_Art  (185 байт)  [high: создатель класса из LevelFactory::createLevel]
undefined4 * __cdecl create_Level_Art(undefined4 *param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(0x24);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    FUN_00457080(piVar1);
    *piVar1 = (int)&PTR_FUN_004e26c0;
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

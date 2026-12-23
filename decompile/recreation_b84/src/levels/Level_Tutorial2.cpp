// Скрипты уровня; создатели: tut2 HAL, tut2 neighbor
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x45a380–0x45b3c0, функций: 10.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x45a380  TutorialState::advanceSavingPrevious  (16 байт)  [high: Level_Tutorial2.cpp:7. +0x10 получает старое +0x0c; затем +0x0c получает аргумент; используется в HAL 0x45a550 и 0x459520]
void __thiscall TutorialState::advanceSavingPrevious(void *this,undefined4 param_1)

{
  *(undefined4 *)((int)this + 0x10) = *(undefined4 *)((int)this + 0xc);
  *(undefined4 *)((int)this + 0xc) = param_1;
  return;
}

// ===== 0x45a390  Level_Tutorial2_HAL::initFields  (27 байт)  [high: Level_Tutorial2.cpp:16. 0x45b320 create_Level_Tutorial2_HAL: new(0x20) → инициализация с PTR_LAB_004e2d20 → PTR_FUN_004e2d50]
void __fastcall Level_Tutorial2_HAL::initFields(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[2] = 1;
  *param_1 = &PTR_LAB_004e2d20;
  param_1[4] = 0;
  param_1[3] = 0;
  return;
}

// ===== 0x45a3b0  Level_Tutorial2_Neighbor::initFields  (27 байт)  [high: Level_Tutorial2.cpp:28. 0x45b3c0 create_Level_Tutorial2_Neighbor: new(0x1c) → инициализация с PTR_LAB_004e2d38 → PTR_FUN_004e2d68]
void __fastcall Level_Tutorial2_Neighbor::initFields(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[2] = 1;
  *param_1 = &PTR_LAB_004e2d38;
  param_1[4] = 0;
  param_1[3] = 0;
  return;
}

// ===== 0x45a3d0  onBehavior_45a3d0  (247 байт)  [medium: сравнивает: take, marker, anc, marbles]
void __thiscall onBehavior_45a3d0(void *this,undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  bool bVar1;
  
  bVar1 = wstring_equals(param_3,STR_take);
  if ((((!bVar1) || (*(int *)((int)this + 0x10) != 4)) &&
      ((bVar1 = wstring_equals(param_3,STR_marker), !bVar1 || (*(int *)((int)this + 0x10) != 5))))
     && ((bVar1 = wstring_equals(param_3,STR_anc), !bVar1 ||
         ((*(int *)((int)this + 0x10) != 6 && (*(int *)((int)this + 0x10) != 10)))))) {
    bVar1 = wstring_equals(param_3,STR_marbles);
    if (!bVar1) {
      return;
    }
    if (*(int *)((int)this + 0x10) != 9) {
      return;
    }
  }
  TutorialState::advanceSavingPrevious(this,*(undefined4 *)((int)this + 0x14));
  return;
}

// ===== 0x45a4d0  Level_Tutorial2_HAL::acceptAncTrigger  (126 байт)  [medium: Level_Tutorial2.cpp:63. при STR_anc требует +0x10 == 6 или 10; прочие строки пропускает; соседний run 0x45a550]
int __thiscall Level_Tutorial2_HAL::acceptAncTrigger(void *this,undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  bool bVar1;
  uint3 extraout_var;
  
  bVar1 = wstring_equals(param_3,STR_anc);
  if (((bVar1) && (*(int *)((int)this + 0x10) != 6)) && (*(int *)((int)this + 0x10) != 10)) {
    return (uint)extraout_var << 8;
  }
  return CONCAT31(extraout_var,1);
}

// ===== 0x45a550  Level_Tutorial2_HAL::run  (1861 байт)  [high: слот 2 vtable = run]
uint __thiscall Level_Tutorial2_HAL::run(void *this,int *param_1)

{
  char cVar1;
  bool bVar2;
  undefined4 *puVar3;
  undefined3 extraout_var;
  int *piVar4;
  undefined3 extraout_var_00;
  int *piVar5;
  uint uVar6;
  undefined4 *puVar7;
  undefined4 uVar8;
  int *local_4c;
  int *local_48;
  int *local_44;
  int *local_40;
  int *piStack_3c;
  int *local_38;
  int *local_34;
  int *local_30;
  int *local_2c;
  int *local_28;
  int *piStack_24;
  int *local_20;
  int *piStack_1c;
  undefined1 *local_18;
  undefined1 *local_14;
  undefined1 *local_10;
  
  uVar6 = *(uint *)((int)this + 0xc);
  switch(uVar6) {
  case 0:
    *(undefined4 *)((int)this + 0x18) = 0xc;
    uVar8 = 1;
    break;
  case 1:
    if (0 < *(int *)((int)this + 0x18)) {
      uVar6 = *(int *)((int)this + 0x18) - 1;
      *(uint *)((int)this + 0x18) = uVar6;
      goto switchD_0045a582_default;
    }
    uVar8 = 2;
    break;
  case 2:
    piVar5 = FUN_00413f70((int *)&local_4c,(short *)&DAT_4e18c0);
    local_18 = &stack0xffffff9c;
    local_4._0_1_ = 2;
    World::postObjectMarker(param_1,STR_anc_flower,(undefined4 *)*piVar5);
    local_4._0_1_ = 1;
    if (local_4c != (int *)0x0) {
      (**(code **)(*local_4c + 4))();
    }
    local_4c = (int *)0x0;
    piVar5 = FUN_00413f70((int *)&local_38,L"tut_lookat_plant");
    local_18 = &stack0xffffff9c;
    local_4._0_1_ = 3;
    FUN_0047b150(param_1,(undefined4 *)*piVar5);
    if (local_38 != (int *)0x0) {
      (**(code **)(*local_38 + 4))();
    }
    uVar8 = 3;
    break;
  case 3:
    local_18 = &stack0xffffffa0;
    local_14 = &stack0xffffff9c;
    local_4._0_1_ = 5;
    local_4._1_3_ = 0;
    puVar3 = STR_woody;
    puVar7 = STR_anc_flower;
    piVar5 = FUN_00418130(param_1,(int *)&local_34);
    local_4._0_1_ = 7;
    puVar3 = Level::findGLObject((void *)*piVar5,&local_48,puVar3);
    local_14 = &stack0xffffff98;
    local_4._0_1_ = 10;
    cVar1 = isActorAtObject(param_1,(void *)*puVar3,puVar7);
    uVar8 = CONCAT31(extraout_var,cVar1);
    local_4._0_1_ = 9;
    if (local_48 != (int *)0x0) {
      uVar8 = (**(code **)(*local_48 + 4))();
    }
    local_48 = (int *)0x0;
    if (local_34 != (int *)0x0) {
      uVar8 = (**(code **)(*local_34 + 4))();
    }
    uVar6 = CONCAT31((int3)((uint)uVar8 >> 8),cVar1);
    if (cVar1 == '\0') goto switchD_0045a582_default;
    uVar8 = 4;
    break;
  case 4:
    local_14 = &stack0xffffff9c;
    World::postObjectMarker(param_1,STR_anc_flower,(undefined4 *)0x0);
    local_14 = &stack0xffffffa0;
    World::removeObject(param_1,STR_anc_ark_dummy);
    local_14 = &stack0xffffff98;
    World::placeObjectInRoom(param_1,STR_anc_ark,STR_anc);
    piVar5 = FUN_00413f70((int *)&local_44,(short *)&DAT_4e18c0);
    local_14 = &stack0xffffff9c;
    local_4._0_1_ = 0xb;
    World::postObjectMarker(param_1,STR_anc_ark,(undefined4 *)*piVar5);
    local_4._0_1_ = 1;
    if (local_44 != (int *)0x0) {
      (**(code **)(*local_44 + 4))();
    }
    local_44 = (int *)0x0;
    piVar5 = FUN_00413f70((int *)&local_30,L"tut_take_objects");
    local_14 = &stack0xffffff9c;
    local_4._0_1_ = 0xc;
    FUN_0047b150(param_1,(undefined4 *)*piVar5);
    if (local_30 != (int *)0x0) {
      (**(code **)(*local_30 + 4))();
    }
    *(undefined4 *)((int)this + 0x14) = 5;
    uVar8 = 0xd;
    break;
  case 5:
    local_14 = &stack0xffffff9c;
    World::postObjectMarker(param_1,STR_anc_ark,(undefined4 *)0x0);
    local_14 = &stack0xffffffa0;
    World::removeObject(param_1,STR_lir_anc_dummy);
    local_14 = &stack0xffffff98;
    World::placeObjectInRoom(param_1,STR_lir_anc,STR_lir);
    local_14 = &stack0xffffffa0;
    World::removeObject(param_1,STR_anc_lir_dummy);
    local_14 = &stack0xffffff98;
    World::placeObjectInRoom(param_1,STR_anc_lir,STR_anc);
    piVar5 = FUN_00413f70((int *)&local_40,(short *)&DAT_4e18c0);
    local_14 = &stack0xffffff9c;
    local_4._0_1_ = 0xd;
    World::postObjectMarker(param_1,STR_lir_mum,(undefined4 *)*piVar5);
    local_4._0_1_ = 1;
    if (local_40 != (int *)0x0) {
      (**(code **)(*local_40 + 4))();
    }
    local_40 = (int *)0x0;
    piVar5 = FUN_00413f70((int *)&local_2c,L"tut_use_marker");
    local_14 = &stack0xffffff9c;
    local_4._0_1_ = 0xe;
    FUN_0047b150(param_1,(undefined4 *)*piVar5);
    if (local_2c != (int *)0x0) {
      (**(code **)(*local_2c + 4))();
    }
    *(undefined4 *)((int)this + 0x14) = 6;
    uVar8 = 0xd;
    break;
  case 6:
    local_14 = &stack0xffffff9c;
    World::postObjectMarker(param_1,STR_lir_mum,(undefined4 *)0x0);
    piVar5 = FUN_00413f70((int *)&local_28,L"tut_hallway1");
    local_14 = &stack0xffffff9c;
    local_4._0_1_ = 0xf;
    FUN_0047b150(param_1,(undefined4 *)*piVar5);
    if (local_28 != (int *)0x0) {
      (**(code **)(*local_28 + 4))();
    }
    *(undefined4 *)((int)this + 0x14) = 7;
    uVar8 = 0xd;
    break;
  case 7:
    local_14 = &stack0xffffff9c;
    (**(code **)(*param_1 + 0x40))();
    local_14 = &stack0xffffffa0;
    World::removeObject(param_1,STR_lir_kit_dummy);
    local_14 = &stack0xffffff98;
    World::placeObjectInRoom(param_1,STR_lir_kit,STR_lir);
    local_14 = &stack0xffffffa0;
    World::removeObject(param_1,STR_kit_lir_dummy);
    local_14 = &stack0xffffff98;
    World::placeObjectInRoom(param_1,STR_kit_lir,STR_kit);
    local_14 = &stack0xffffffa0;
    local_18 = &stack0xffffff9c;
    local_10 = &stack0xffffff98;
    local_4._0_1_ = 0x12;
    piVar5 = STR_start;
    puVar3 = STR_neighbor;
    puVar7 = STR_aux;
    piVar4 = FUN_00424150(param_1,(int *)&piStack_3c);
    local_4._0_1_ = 0x14;
    ScriptQueue::sendBehavior((void *)*piVar4,piVar5,puVar3,puVar7);
    local_4._0_1_ = 1;
    if (piStack_3c != (int *)0x0) {
      (**(code **)(*piStack_3c + 4))();
    }
    piStack_3c = (int *)0x0;
    piVar5 = FUN_00413f70((int *)&piStack_24,L"tut_watch2");
    local_10 = &stack0xffffff9c;
    local_4._0_1_ = 0x15;
    FUN_0047b150(param_1,(undefined4 *)*piVar5);
    if (piStack_24 != (int *)0x0) {
      (**(code **)(*piStack_24 + 4))();
    }
    uVar8 = 8;
    break;
  case 8:
    local_10 = &stack0xffffff9c;
    bVar2 = isObjectPresent(param_1,STR_lir_mum);
    uVar6 = CONCAT31(extraout_var_00,bVar2);
    if (!bVar2) goto switchD_0045a582_default;
    uVar8 = 9;
    break;
  case 9:
    local_10 = &stack0xffffff9c;
    (**(code **)(*param_1 + 0x40))();
    local_10 = &stack0xffffffa0;
    World::removeObject(param_1,STR_anc_kit_dummy);
    local_10 = &stack0xffffff98;
    World::placeObjectInRoom(param_1,STR_anc_kit,STR_anc);
    local_10 = &stack0xffffffa0;
    World::removeObject(param_1,STR_kit_anc_dummy);
    local_10 = &stack0xffffff98;
    World::placeObjectInRoom(param_1,STR_kit_anc,STR_kit);
    *(undefined4 *)((int)this + 0x14) = 10;
    uVar8 = 0xd;
    break;
  case 10:
    piVar5 = FUN_00413f70((int *)&local_20,L"tut_hallway2");
    local_10 = &stack0xffffff9c;
    local_4._0_1_ = 0x16;
    FUN_0047b150(param_1,(undefined4 *)*piVar5);
    if (local_20 != (int *)0x0) {
      (**(code **)(*local_20 + 4))();
    }
    *(undefined4 *)((int)this + 0x14) = 0xb;
    uVar8 = 0xd;
    break;
  case 0xb:
    local_10 = &stack0xffffff9c;
    (**(code **)(*param_1 + 0x40))();
    piVar5 = FUN_00413f70((int *)&piStack_1c,L"tut_watch3");
    local_10 = &stack0xffffff9c;
    local_4._0_1_ = 0x17;
    FUN_0047b150(param_1,(undefined4 *)*piVar5);
    if (piStack_1c != (int *)0x0) {
      (**(code **)(*piStack_1c + 4))();
    }
    uVar8 = 0xc;
    break;
  default:
    goto switchD_0045a582_default;
  }
  uVar6 = TutorialState::advanceSavingPrevious(this,uVar8);
switchD_0045a582_default:
  return uVar6 & 0xffffff00;
}

// ===== 0x45acd0  Level_Tutorial2_Neighbor::run  (280 байт)  [high: слот 2 vtable = run]
uint __thiscall Level_Tutorial2_Neighbor::run(void *this,void *param_1,void *param_2)

{
  uint uVar1;
  undefined4 uVar2;
  
  uVar1 = *(uint *)((int)this + 0xc);
  switch(uVar1) {
  case 2:
    World::postNeighborIcon(param_1,STR_sign1,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    uVar1 = *(uint *)((int)this + 0xc);
    *(undefined4 *)((int)this + 0x14) = 0x60;
    uVar2 = 3;
    break;
  case 3:
    if (0 < *(int *)((int)this + 0x14)) {
      *(int *)((int)this + 0x14) = *(int *)((int)this + 0x14) + -1;
      goto switchD_0045ad01_default;
    }
    uVar2 = 4;
    break;
  case 4:
    World::postNeighborIcon(param_1,STR_sign2,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    uVar1 = *(uint *)((int)this + 0xc);
    uVar2 = 5;
    break;
  case 5:
    uVar2 = 2;
    break;
  default:
    goto switchD_0045ad01_default;
  }
  uVar1 = ScriptState::setStateAndResume(this,uVar2,uVar1);
switchD_0045ad01_default:
  return uVar1 & 0xffffff00;
}

// ===== 0x45ae00  onBehavior_45ae00  (1298 байт)  [medium: сравнивает: start, mum_smeared, marbles]
void __thiscall onBehavior_45ae00(void *this,void *param_1,void *param_2,undefined4 *param_3)

{
  bool bVar1;
  int *piVar2;
  int iVar3;
  undefined4 *puVar4;
  int *piVar5;
  char cVar6;
  int *local_20;
  int *local_1c;
  int *local_18;
  int *local_14;
  undefined1 *puStack_10;
  
  piVar5 = (int *)0x0;
  local_1c = (int *)0x0;
  local_20 = (int *)0x0;
  *(undefined4 *)((int)this + 0xc) = *(undefined4 *)((int)this + 0x10);
  local_14 = (int *)&stack0xffffffc8;
  uStack_3 = 0;
  bVar1 = wstring_equals(param_3,STR_start);
  if (bVar1) {
    ScriptState::setStateAndResume(this,2,*(undefined4 *)((int)this + 0xc));
  }
  else {
    local_14 = (int *)&stack0xffffffc8;
    bVar1 = wstring_equals(param_3,STR_mum_smeared);
    if (bVar1) {
      piVar5 = makeSequenceJob((int *)&local_18);
      if ((undefined4 *)*piVar5 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar5)();
      }
      piVar5 = (int *)*piVar5;
      local_1c = piVar5;
      if (local_18 != (int *)0x0) {
        (**(code **)(*local_18 + 4))();
      }
      piVar2 = makeFunctionCallbackJob((int *)&local_18,FUN_0047b350);
      local_14 = (int *)&stack0xffffffcc;
      SequenceJob::append(piVar5,(int *)*piVar2);
      if (local_18 != (int *)0x0) {
        (**(code **)(*local_18 + 4))();
      }
      local_14 = (int *)&stack0xffffffc4;
      piVar2 = CreateGoToObjXJob((int *)&local_18,param_1,param_2,STR_lir_mum_smeared);
      local_14 = (int *)&stack0xffffffcc;
      SequenceJob::append(piVar5,(int *)*piVar2);
      if (local_18 != (int *)0x0) {
        (**(code **)(*local_18 + 4))();
      }
      local_14 = (int *)&stack0xffffffcc;
      iVar3 = getActorMotionClass(param_2);
      if (iVar3 == 1) {
        local_14 = (int *)&stack0xffffffc0;
        puVar4 = makeUseJob(&local_18,STR_neighbor,STR_doubletake1);
      }
      else {
        local_14 = (int *)&stack0xffffffc0;
        puVar4 = makeUseJob(&local_18,STR_neighbor,STR_doubletake3);
      }
      local_14 = (int *)&stack0xffffffcc;
      SequenceJob::append(piVar5,(int *)*puVar4);
      if (local_18 != (int *)0x0) {
        (**(code **)(*local_18 + 4))();
      }
      piVar2 = FUN_00413f70((int *)&local_14,L"tut_laugh1");
      local_20 = FUN_00459db0(&local_18,piVar2);
      if ((undefined4 *)*local_20 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*local_20)();
      }
      local_20 = (int *)*local_20;
      if (local_18 != (int *)0x0) {
        (**(code **)(*local_18 + 4))();
      }
      local_18 = (int *)0x0;
      if (local_14 != (int *)0x0) {
        (**(code **)(*local_14 + 4))();
      }
      local_14 = (int *)&stack0xffffffcc;
      piVar2 = makeCallbackJob((int *)&local_14);
      local_18 = (int *)&stack0xffffffcc;
      SequenceJob::append(piVar5,(int *)*piVar2);
      if (local_14 != (int *)0x0) {
        (**(code **)(*local_14 + 4))();
      }
      local_14 = (int *)&stack0xffffffc4;
      piVar2 = makeTrickReactionJob((int *)&local_14);
      local_18 = (int *)&stack0xffffffcc;
      SequenceJob::append(piVar5,(int *)*piVar2);
      if (local_14 != (int *)0x0) {
        (**(code **)(*local_14 + 4))();
      }
      local_14 = (int *)&stack0xffffffb8;
      AddRepairJobs(param_1,param_2,piVar5,STR_lir_mum_smeared);
      local_14 = (int *)&stack0xffffffc4;
      Actor::queueJob(param_2,piVar5,param_1,'\0');
    }
    else {
      local_14 = (int *)&stack0xffffffc8;
      bVar1 = wstring_equals(param_3,STR_marbles);
      if (bVar1) {
        piVar5 = makeSequenceJob((int *)&local_14);
        RefSlot::assignRetaining(&local_1c,piVar5);
        if (local_14 != (int *)0x0) {
          (**(code **)(*local_14 + 4))();
        }
        piVar2 = makeFunctionCallbackJob((int *)&local_14,FUN_0047b350);
        piVar5 = local_1c;
        local_18 = (int *)&stack0xffffffcc;
        SequenceJob::append(local_1c,(int *)*piVar2);
        if (local_14 != (int *)0x0) {
          (**(code **)(*local_14 + 4))();
        }
        local_14 = (int *)&stack0xffffffcc;
        iVar3 = getActorMotionClass(param_2);
        local_14 = (int *)&stack0xffffffc4;
        if (iVar3 == 1) {
          local_18 = (int *)&stack0xffffffc0;
          local_14 = (int *)&stack0xffffffc4;
          puVar4 = makeUseJob(&local_14,STR_neighbor,STR_slip1);
        }
        else {
          local_18 = (int *)&stack0xffffffc0;
          puVar4 = makeUseJob(&local_14,STR_neighbor,STR_slip3);
        }
        local_18 = (int *)&stack0xffffffcc;
        SequenceJob::append(piVar5,(int *)*puVar4);
        if (local_14 != (int *)0x0) {
          (**(code **)(*local_14 + 4))();
        }
        cVar6 = '\0';
        local_18 = (int *)&stack0xffffffc8;
        puStack_10 = &stack0xffffffb8;
        piVar2 = makeTrickReactionJobWithSequence((int *)&local_14);
        puStack_10 = &stack0xffffffc4;
        Actor::queueJob(param_2,(int *)*piVar2,param_1,cVar6);
        if (local_14 != (int *)0x0) {
          (**(code **)(*local_14 + 4))();
        }
      }
    }
  }
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,3);
  if (piVar5 != (int *)0x0) {
    (**(code **)(*piVar5 + 4))();
  }
  return;
}

// ===== 0x45b320  create_Level_Tutorial2_HAL  (155 байт)  [high: создатель класса из LevelFactory::createLevel]
undefined4 * __cdecl create_Level_Tutorial2_HAL(undefined4 *param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(0x20);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    Level_Tutorial2_HAL::initFields(piVar1);
    *piVar1 = (int)&PTR_FUN_004e2d50;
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

// ===== 0x45b3c0  create_Level_Tutorial2_Neighbor  (155 байт)  [high: создатель класса из LevelFactory::createLevel]
undefined4 * __cdecl create_Level_Tutorial2_Neighbor(undefined4 *param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(0x1c);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    Level_Tutorial2_Neighbor::initFields(piVar1);
    *piVar1 = (int)&PTR_FUN_004e2d68;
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

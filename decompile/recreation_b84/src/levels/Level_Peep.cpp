// Скрипты уровня; создатели: peep
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x4706a0–0x471fee, функций: 24.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x4706a0  ScriptState::setStateAndResume  (17 байт)  [high: Level_Peep.cpp:7. аргументы 1/2 в +0x0c/+0x10; вызовы из Peep и Sofa и Pie и учебных скриптов; 0x46f650 явно задаёт пару 0x0c/0x0c]
void __thiscall ScriptState::setStateAndResume(void *this,undefined4 param_1,undefined4 param_2)

{
  *(undefined4 *)((int)this + 0x10) = param_2;
  *(undefined4 *)((int)this + 0xc) = param_1;
  return;
}

// ===== 0x4706c0  Level_Peep::initFields  (30 байт)  [high: Level_Peep.cpp:16. 0x4712d0 create_Level_Peep: new(0x1c) → инициализация с PTR_LAB_004e514c → PTR_FUN_004e5164]
void __fastcall Level_Peep::initFields(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[2] = 1;
  *param_1 = &PTR_LAB_004e514c;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  return;
}

// ===== 0x4706e0  FUN_004706e0  (22 байт)
void __fastcall FUN_004706e0(void *param_1)

{
  *(int *)((int)param_1 + 0x18) = *(int *)((int)param_1 + 0x18) + -1;
  if (*(int *)((int)param_1 + 0x18) == 0) {
    _free(param_1);
  }
  return;
}

// ===== 0x470700  Level_Peep::restoreAndDispatchBehavior  (110 байт)  [medium: Level_Peep.cpp:40. +0x0c ← +0x10; затем 0x47e120; см. 0x4706a0 и switch в 0x470860; привязка без таблицы виртуальных вызовов]
void __thiscall
Level_Peep::restoreAndDispatchBehavior(void *this,void *param_1,void *param_2,undefined4 *param_3,undefined4 *param_4)

{
  
  *(undefined4 *)((int)this + 0xc) = *(undefined4 *)((int)this + 0x10);
  onBehavior_47e120(param_1,param_2,param_3,param_4);
  return;
}

// ===== 0x4707e0  Level_Peep::queueSofaSit  (127 байт)  [high: Level_Peep.cpp:51. 0x470860 case 2 вызывает перед инкрементом +0x14; 0x479c70 получает lir/sofa и sit_remo для 1 и 3 либо sit]
void __thiscall Level_Peep::queueSofaSit(void *this,undefined4 param_1,void *param_2)

{
  undefined4 *puVar1;
  
  if ((*(int *)((int)this + 0x14) == 1) || (puVar1 = STR_sit, *(int *)((int)this + 0x14) == 3))
  {
    puVar1 = STR_sit_remo;
  }
  FUN_00479c70(param_1,param_2,STR_lir_sofa,puVar1);
  return;
}

// ===== 0x470860  Level_Peep::run  (2618 байт)  [high: слот 2 vtable = run]
uint __thiscall Level_Peep::run(void *this,void *param_1,void *param_2)

{
  undefined3 uVar1;
  bool bVar2;
  void *pvVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  int *piVar6;
  int *piVar7;
  char cVar8;
  int iVar9;
  int *local_70;
  int *local_6c;
  undefined1 *local_68;
  int *local_64;
  int *local_60;
  int *piStack_5c;
  int *piStack_58;
  int *piStack_54;
  int *piStack_50;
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
  int *local_14;
  undefined1 *local_10;
  
  piVar7 = (int *)0x0;
  local_6c = (int *)0x0;
  local_70 = (int *)0x0;
  uStack_3 = 0;
  uVar1 = uStack_3;
  uStack_3 = 0;
  pvVar3 = *(void **)((int)this + 0xc);
  switch(*(void **)((int)this + 0xc)) {
  case (void *)0x0:
  case (void *)0x1:
    local_14 = (int *)&stack0xffffff74;
    World::postNeighborIcon(param_1,STR_sofa,(int *)0x0,(int *)0x0);
    *(undefined4 *)((int)this + 0x14) = 0;
    local_68 = &stack0xffffff6c;
    FUN_00479f10(param_1,param_2);
    pvVar3 = (void *)ScriptState::setStateAndResume(this,2,*(undefined4 *)((int)this + 0xc));
    uVar1 = uStack_3;
    break;
  case (void *)0x2:
    local_14 = (int *)&stack0xffffff7c;
    local_68 = &stack0xffffff74;
    uVar5 = FUN_0047a130(param_1,STR_lir_sofa,STR_lir_sofa_fartbag);
    if ((char)uVar5 != '\0') {
      piVar7 = makeSequenceJob(&local_4c);
      RefSlot::assignRetaining(&local_6c,piVar7);
      FUN_0044bb80(&local_4c);
      piVar6 = makeFunctionCallbackJob(&local_48,FUN_0047b350);
      piVar7 = local_6c;
      local_10 = &stack0xffffff7c;
      SequenceJob::append(local_6c,(int *)*piVar6);
      FUN_0044bb80(&local_48);
      local_10 = &stack0xffffff70;
      puVar4 = makeUseJob(&local_44,STR_lir_sofa_fartbag,STR_surprise);
      local_10 = &stack0xffffff7c;
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_44);
      local_10 = &stack0xffffff7c;
      makeLeaveJob((int *)&local_68);
      local_10 = &stack0xffffff70;
      piVar6 = makeTrickReactionJobWithSequence(&local_40);
      local_10 = &stack0xffffff7c;
      SequenceJob::append(piVar7,(int *)*piVar6);
      FUN_0044bb80(&local_40);
      piVar6 = FUN_00451de0(&local_3c,&STR_lir_sofa_fartbag,&STR_lir_sofa);
      RefSlot::assignRetaining(&local_70,piVar6);
      FUN_0044bb80(&local_3c);
      local_10 = &stack0xffffff7c;
      piVar6 = makeCallbackJob(&local_38);
      local_10 = &stack0xffffff7c;
      SequenceJob::append(piVar7,(int *)*piVar6);
      FUN_0044bb80(&local_38);
      local_10 = &stack0xffffff74;
      Actor::queueJob(param_2,piVar7,param_1,'\0');
      ScriptState::setStateAndResume(this,1,*(undefined4 *)((int)this + 0xc));
      pvVar3 = (void *)FUN_0044bb80((int *)&local_68);
      uVar1 = uStack_3;
      break;
    }
    local_10 = &stack0xffffff78;
    Level_Peep::queueSofaSit(this,param_1,param_2);
    pvVar3 = (void *)(*(int *)((int)this + 0x14) + 1);
    *(void **)((int)this + 0x14) = pvVar3;
    uVar1 = uStack_3;
    if ((int)pvVar3 < 5) break;
    iVar9 = *(int *)((int)this + 0xc);
    uVar5 = 3;
    goto LAB_00470b91;
  case (void *)0x3:
    local_10 = &stack0xffffff74;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_binoculars,(int *)0x0,(int *)0x0);
    local_10 = &stack0xffffff78;
    bVar2 = isObjectPresent(param_1,STR_kit_binoculars);
    if (!bVar2) {
      local_10 = &stack0xffffff78;
      bVar2 = isObjectPresent(param_1,STR_kit_binoculars_glue);
      if (!bVar2) {
        cVar8 = '\0';
        local_10 = &stack0xffffff78;
        local_68 = &stack0xffffff70;
        piVar6 = create_ApproachJob(&local_34);
        local_10 = &stack0xffffff74;
        Actor::queueJob(param_2,(int *)*piVar6,param_1,cVar8);
        FUN_0044bb80(&local_34);
        iVar9 = *(int *)((int)this + 0xc);
        uVar5 = 4;
        goto LAB_00470b91;
      }
    }
    cVar8 = '\0';
    local_10 = &stack0xffffff78;
    local_68 = &stack0xffffff70;
    piVar6 = create_ApproachJob(&local_30);
    local_10 = &stack0xffffff74;
    Actor::queueJob(param_2,(int *)*piVar6,param_1,cVar8);
    FUN_0044bb80(&local_30);
    iVar9 = *(int *)((int)this + 0xc);
    uVar5 = 4;
    goto LAB_00470b91;
  case (void *)0x4:
    local_10 = &stack0xffffff78;
    uStack_3 = uVar1;
    bVar2 = isObjectPresent(param_1,STR_kit_binoculars_glue);
    if (bVar2) {
      piVar7 = makeSequenceJob(&local_2c);
      RefSlot::assignRetaining(&local_6c,piVar7);
      FUN_0044bb80(&local_2c);
      piVar6 = makeFunctionCallbackJob(&local_28,FUN_0047b350);
      piVar7 = local_6c;
      local_10 = &stack0xffffff7c;
      SequenceJob::append(local_6c,(int *)*piVar6);
      FUN_0044bb80(&local_28);
      local_10 = &stack0xffffff70;
      puVar4 = makeUseJob(&local_24,STR_kit_binoculars_glue,STR_peep_glue);
      local_10 = &stack0xffffff7c;
      SequenceJob::append(piVar7,(int *)*puVar4);
      FUN_0044bb80(&local_24);
      local_10 = &stack0xffffff74;
      piVar6 = makeTrickReactionJob(&local_20);
      local_10 = &stack0xffffff7c;
      SequenceJob::append(piVar7,(int *)*piVar6);
      FUN_0044bb80(&local_20);
      piVar6 = FUN_00451e80(&local_1c,&STR_kit_binoculars_glue);
      RefSlot::assignRetaining(&local_70,piVar6);
      FUN_0044bb80(&local_1c);
      local_10 = &stack0xffffff7c;
      piVar6 = makeCallbackJob(&local_18);
      local_10 = &stack0xffffff7c;
      SequenceJob::append(piVar7,(int *)*piVar6);
      FUN_0044bb80(&local_18);
      local_10 = &stack0xffffff74;
      Actor::queueJob(param_2,piVar7,param_1,'\0');
      iVar9 = *(int *)((int)this + 0xc);
      uVar5 = 5;
    }
    else {
      local_10 = &stack0xffffff78;
      bVar2 = isObjectPresent(param_1,STR_kit_binoculars);
      piVar6 = STR_kit_window;
      puVar4 = STR_peep_no_binoculars;
      if (bVar2) {
        piVar6 = STR_kit_binoculars;
        puVar4 = STR_peep;
      }
      local_10 = &stack0xffffff6c;
      FUN_00479c70(param_1,param_2,piVar6,puVar4);
      iVar9 = *(int *)((int)this + 0xc);
      uVar5 = 5;
    }
    goto LAB_00470b91;
  case (void *)0x5:
    local_10 = &stack0xffffff74;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_sofa,(int *)0x0,(int *)0x0);
    cVar8 = '\0';
    local_10 = &stack0xffffff78;
    local_68 = &stack0xffffff74;
    piVar6 = makeWalkToRoomJob((int *)&local_14);
    local_10 = &stack0xffffff74;
    Actor::queueJob(param_2,(int *)*piVar6,param_1,cVar8);
    if (local_14 != (int *)0x0) {
      (**(code **)(*local_14 + 4))();
    }
    iVar9 = *(int *)((int)this + 0xc);
    uVar5 = 6;
LAB_00470b91:
    pvVar3 = (void *)ScriptState::setStateAndResume(this,uVar5,iVar9);
    uVar1 = uStack_3;
    break;
  case (void *)0x6:
    local_10 = &stack0xffffff74;
    uStack_3 = uVar1;
    uVar5 = FUN_0047a130(param_1,STR_lir_tv,STR_lir_twistedantenna);
    if ((char)uVar5 != '\0') {
      local_10 = &stack0xffffff70;
      FUN_00479ba0(param_1,param_2,STR_discover3);
      pvVar3 = (void *)ScriptState::setStateAndResume(this,7,*(undefined4 *)((int)this + 0xc));
      uVar1 = uStack_3;
      break;
    }
    goto LAB_00471288;
  case (void *)0x7:
    local_10 = &stack0xffffff74;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_shout,(int *)0x0,(int *)0x0);
    piVar7 = makeSequenceJob((int *)&local_64);
    RefSlot::assignRetaining(&local_6c,piVar7);
    if (local_64 != (int *)0x0) {
      (**(code **)(*local_64 + 4))();
    }
    local_64 = (int *)0x0;
    local_68 = (undefined1 *)0x2;
    piVar7 = FUN_0045f6b0(&local_60,&local_68);
    RefSlot::assignRetaining(&local_70,piVar7);
    if (local_60 != (int *)0x0) {
      (**(code **)(*local_60 + 4))();
    }
    local_10 = &stack0xffffff7c;
    local_60 = (int *)0x0;
    piVar6 = makeCallbackJob((int *)&piStack_5c);
    piVar7 = local_6c;
    local_10 = &stack0xffffff7c;
    SequenceJob::append(local_6c,(int *)*piVar6);
    if (piStack_5c != (int *)0x0) {
      (**(code **)(*piStack_5c + 4))();
    }
    local_10 = &stack0xffffff78;
    piStack_5c = (int *)0x0;
    piVar6 = create_ApproachJob((int *)&piStack_58);
    local_10 = &stack0xffffff7c;
    SequenceJob::append(piVar7,(int *)*piVar6);
    if (piStack_58 != (int *)0x0) {
      (**(code **)(*piStack_58 + 4))();
    }
    piStack_58 = (int *)0x0;
    local_68 = (undefined1 *)0x0;
    piVar6 = FUN_0045f6b0(&piStack_54,&local_68);
    RefSlot::assignRetaining(&local_70,piVar6);
    if (piStack_54 != (int *)0x0) {
      (**(code **)(*piStack_54 + 4))();
    }
    local_10 = &stack0xffffff7c;
    piStack_54 = (int *)0x0;
    piVar6 = makeCallbackJob((int *)&piStack_50);
    local_10 = &stack0xffffff7c;
    SequenceJob::append(piVar7,(int *)*piVar6);
    if (piStack_50 != (int *)0x0) {
      (**(code **)(*piStack_50 + 4))();
    }
    local_10 = &stack0xffffff74;
    piStack_50 = (int *)0x0;
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    pvVar3 = (void *)ScriptState::setStateAndResume(this,8,*(undefined4 *)((int)this + 0xc));
    uVar1 = uStack_3;
    break;
  case (void *)0x8:
    local_10 = &stack0xffffff78;
    uStack_3 = uVar1;
    FUN_0047dc70(param_1,param_2);
LAB_00471288:
    pvVar3 = (void *)ScriptState::setStateAndResume(this,1,*(undefined4 *)((int)this + 0xc));
    uVar1 = uStack_3;
    break;
  case (void *)0x9:
    *(undefined4 *)((int)param_1 + 0x80) = 1;
    pvVar3 = param_1;
    uVar1 = uStack_3;
  }
  uStack_3 = uVar1;
  if (local_70 != (int *)0x0) {
    pvVar3 = (void *)(**(code **)(*local_70 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,1);
  if (piVar7 != (int *)0x0) {
    pvVar3 = (void *)(**(code **)(*piVar7 + 4))();
  }
  return (uint)pvVar3 & 0xffffff00;
}

// ===== 0x4712d0  create_Level_Peep  (185 байт)  [high: создатель класса из LevelFactory::createLevel]
undefined4 * __cdecl create_Level_Peep(undefined4 *param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(0x1c);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    Level_Peep::initFields(piVar1);
    *piVar1 = (int)&PTR_FUN_004e5164;
    piVar1[6] = 0;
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

// ===== 0x471390  FUN_00471390  (115 байт)
undefined4 * __thiscall FUN_00471390(void *this,undefined4 *param_1)

{
  
  *(undefined1 *)((int)this + 4) = 0;
  *(undefined4 *)((int)this + 8) = 1;
  *(undefined ***)this = &PTR_LAB_004e5248;
  *(undefined4 *)((int)this + 0x10) = 0;
  *(undefined4 *)((int)this + 0xc) = 0;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 0x10) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x10) + 4))();
  }
  *(undefined4 **)((int)this + 0x10) = param_1;
  return this;
}

// ===== 0x471410  FUN_00471410  (129 байт)
void FUN_00471410(undefined4 param_1,void *param_2,int *param_3)

{
  
  makeTimedWaitJob(&param_3,param_3,0,1);
  local_4._0_1_ = 2;
  Actor::queueJob(param_2,param_3,param_1,'\0');
  if (param_3 != (int *)0x0) {
    (**(code **)(*param_3 + 4))();
  }
  return;
}

// ===== 0x4714a0  FUN_004714a0  (199 байт)
void FUN_004714a0(undefined4 param_1,void *param_2)

{
  int *piVar1;
  undefined4 *puVar2;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  local_10 = &stack0xffffffd8;
  uStack_3 = 0;
  puVar2 = STR_start;
  piVar1 = FUN_00418130(param_2,(int *)&local_18);
  local_10 = &stack0xffffffd4;
  makeUseJob(&local_14,(int *)*piVar1,puVar2);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  local_10 = &stack0xffffffd8;
  local_18 = (int *)0x0;
  Actor::queueJob(param_2,local_14,param_1,'\0');
  _local_4 = CONCAT31(uStack_3,1);
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  return;
}

// ===== 0x471570  FUN_00471570  (73 байт)
void FUN_00471570(int *param_1)

{
  undefined4 local_18;
  void *pvStack_14;
  undefined1 *local_10;
  
  pvStack_14 = (void *)0x0;
  local_10 = (undefined1 *)&local_18;
  local_18 = STR_normal;
  (**(code **)(*param_1 + 0x20))();
  return;
}

// ===== 0x4715c0  FUN_004715c0  (156 байт)
undefined4 __thiscall FUN_004715c0(void *this,int *param_1,void *param_2)

{
  undefined4 uVar1;
  uint uVar2;
  
  uVar2 = *(uint *)((int)this + 0xc);
  if (uVar2 == 0) {
    *(undefined4 *)((int)this + 0xc) = 3;
    uVar2 = FUN_00471410(param_1,param_2,(int *)&DAT_000024);
  }
  else if (uVar2 == 3) {
    uVar1 = FUN_00471570(param_1);
    return CONCAT31((int3)((uint)uVar1 >> 8),1);
  }
  return uVar2 & 0xffffff00;
}

// ===== 0x471660  FUN_00471660  (136 байт)
undefined4 * __thiscall FUN_00471660(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x18);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00471390(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004e5260;
    this_00[5] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x4716f0  FUN_004716f0  (440 байт)
void FUN_004716f0(int *param_1,void *param_2)

{
  bool bVar1;
  undefined4 *puVar2;
  int *piVar3;
  int *unaff_EBX;
  int *piVar4;
  int **ppiVar5;
  int *local_1c;
  int *local_18;
  int *piStack_14;
  void *pvStack_10;
  
  local_18 = (int *)&stack0xffffffd0;
  makeWalkToRoomJob((int *)&local_1c);
  local_18 = (int *)&stack0xffffffc8;
  Actor::queueJob(param_2,local_1c,param_1,'\0');
  World::playEventSfx(param_1,5);
  ppiVar5 = &local_18;
  puVar2 = (undefined4 *)(**(code **)(*param_1 + 0x1c))();
  local_18 = (int *)&stack0xffffffc8;
  puStack_8._0_1_ = 3;
  bVar1 = FUN_00413840((undefined4 *)*puVar2,(ushort *)ppiVar5);
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  if (!bVar1) {
    piVar3 = operator_new(0x10);
    piVar4 = (int *)0x0;
    if (piVar3 != (int *)0x0) {
      piVar3[1] = 0;
      *piVar3 = (int)&PTR_FUN_004e7990;
      piVar3[3] = 0;
      piVar4 = piVar3;
    }
    local_18 = piVar4;
    if (piVar4 != (int *)0x0) {
      (**(code **)*piVar4)();
    }
    puStack_8._0_1_ = 4;
    piStack_14 = piVar4;
    if (piVar4 != (int *)0x0) {
      (**(code **)*piVar4)();
    }
    puStack_8._0_1_ = 6;
    if (piVar4 != (int *)0x0) {
      (**(code **)(*piVar4 + 4))();
    }
    piVar3 = FUN_00418130(param_2,(int *)&local_1c);
    if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar3)();
    }
    if ((int *)piVar4[1] != (int *)0x0) {
      (**(code **)(*(int *)piVar4[1] + 4))();
    }
    piVar4[1] = *piVar3;
    puStack_8._0_1_ = 6;
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
    local_18 = (int *)&stack0xffffffcc;
    *(undefined1 *)(piVar4 + 2) = 0;
    puStack_8._0_1_ = 8;
    piVar3 = FUN_0042d7b0(param_1,(int *)&local_1c);
    (**(code **)(*(int *)*piVar3 + 8))();
    pvStack_c._0_1_ = 6;
    if (unaff_EBX != (int *)0x0) {
      (**(code **)(*unaff_EBX + 4))();
    }
    (**(code **)(*piVar4 + 4))();
  }
  if (unaff_EBX != (int *)0x0) {
    (**(code **)(*unaff_EBX + 4))();
  }
  return;
}

// ===== 0x4718b0  FUN_004718b0  (120 байт)
int * __cdecl FUN_004718b0(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_10;
  
  piVar2 = FUN_00471660(&local_10,(undefined4 *)&stack0x00000008);
  puVar1 = (undefined4 *)*piVar2;
  local_4._0_1_ = 2;
  *param_1 = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  return param_1;
}

// ===== 0x471930  FUN_00471930  (37 байт)
void __fastcall FUN_00471930(void *param_1)

{
  *(int *)((int)param_1 + 0x14) = *(int *)((int)param_1 + 0x14) + -1;
  if ((*(int *)((int)param_1 + 0x14) == 0) && (param_1 != (void *)0x0)) {
    FUN_0044b620((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x471960  FUN_00471960  (201 байт)
undefined1 __thiscall FUN_00471960(void *this,int *param_1,void *param_2)

{
  undefined1 uVar1;
  
  uVar1 = 0;
  switch(*(undefined4 *)((int)this + 0xc)) {
  case 0:
    *(undefined4 *)((int)this + 0xc) = 1;
    break;
  case 1:
    FUN_004716f0(param_1,param_2);
    *(undefined4 *)((int)this + 0xc) = 2;
    break;
  case 2:
    FUN_004714a0(param_1,param_2);
    *(undefined4 *)((int)this + 0xc) = 3;
    break;
  case 3:
    FUN_00471570(param_1);
    uVar1 = 1;
  }
  return uVar1;
}

// ===== 0x471a40  FUN_00471a40  (203 байт)
void __thiscall FUN_00471a40(void *this,int *param_1,void *param_2)

{
  bool bVar1;
  int *piVar2;
  undefined4 *puVar3;
  int *local_14;
  undefined1 *local_10;
  
  local_10 = &stack0xffffffdc;
  uStack_3 = 0;
  puVar3 = STR_woody;
  piVar2 = FUN_00418130(param_2,(int *)&local_14);
  local_10 = &stack0xffffffd8;
  bVar1 = wstring_equals((undefined4 *)*piVar2,puVar3);
  _local_4 = CONCAT31(uStack_3,1);
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  local_10 = &stack0xffffffd8;
  if (bVar1) {
    local_10 = &stack0xffffffd8;
    FUN_00471960(this,param_1,param_2);
    return;
  }
  FUN_004715c0(this,param_1,param_2);
  return;
}

// ===== 0x471b10  FUN_00471b10  (170 байт)
undefined4 __thiscall FUN_00471b10(void *this,undefined4 *param_1)

{
  bool bVar1;
  
  bVar1 = wstring_equals(*(undefined4 **)this,(undefined4 *)*param_1);
  if (bVar1) {
    bVar1 = wstring_equals(*(undefined4 **)((int)this + 4),(undefined4 *)param_1[1]);
    if (bVar1) {
      bVar1 = wstring_equals(*(undefined4 **)((int)this + 8),(undefined4 *)param_1[2]);
      if (bVar1) {
        bVar1 = wstring_equals(*(undefined4 **)((int)this + 0xc),(undefined4 *)param_1[3]);
        if (bVar1) {
          return 1;
        }
      }
    }
  }
  return 0;
}

// ===== 0x471bc0  FUN_00471bc0  (729 байт)
bool FUN_00471bc0(void *param_1,undefined4 *param_2,undefined4 *param_3,int *param_4)

{
  int iVar1;
  int iVar2;
  undefined1 uVar3;
  int *piVar4;
  uint uVar5;
  int *piVar6;
  int *piVar7;
  int *local_28;
  int *local_24;
  int *local_20;
  int *local_1c [2];
  undefined4 auStack_14 [2];
  
  piVar7 = (int *)0x0;
  local_24 = (int *)0x0;
  local_20 = (int *)0x0;
  local_1c[0] = (int *)&stack0xffffffc4;
  uStack_3 = 0;
  Level::findGLObject(param_1,&local_28,param_2);
  local_1c[0] = (int *)&stack0xffffffc4;
  uVar3 = local_4;
  if (((uint)param_4 & 0x100) == 0) {
    piVar7 = Level::findGLObject(param_1,local_1c,param_3);
    if ((undefined4 *)*piVar7 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar7)();
    }
    piVar7 = (int *)*piVar7;
    local_20 = piVar7;
    if (local_1c[0] != (int *)0x0) {
      (**(code **)(*local_1c[0] + 4))();
    }
    piVar4 = (int *)0x0;
    uVar3 = local_4;
    if (piVar7 != (int *)0x0) {
      uVar5 = FUN_0043c2b0(piVar7,0x20);
      if (uVar5 == 0) {
        (**(code **)(*piVar7 + 4))();
        piVar7 = (int *)0x0;
        local_20 = (int *)0x0;
        uVar3 = local_4;
      }
      else {
        piVar4 = GLObject::getRoom(piVar7,(int *)local_1c);
        RefSlot::assignRetaining(&local_24,piVar4);
        piVar4 = local_24;
        uVar3 = local_4;
        if (local_1c[0] != (int *)0x0) {
          (**(code **)(*local_1c[0] + 4))();
          piVar4 = local_24;
          uVar3 = local_4;
        }
      }
    }
  }
  else {
    local_1c[0] = (int *)&stack0xffffffc4;
    piVar4 = Level::findRoom(param_1,(int *)local_1c,param_3);
    if ((undefined4 *)*piVar4 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar4)();
    }
    piVar4 = (int *)*piVar4;
    uVar3 = local_4;
    local_24 = piVar4;
    if (local_1c[0] != (int *)0x0) {
      (**(code **)(*local_1c[0] + 4))();
      uVar3 = local_4;
    }
  }
  if (((local_28 != (int *)0x0) && (piVar4 != (int *)0x0)) &&
     ((piVar7 == (int *)0x0 || (uVar5 = FUN_0043c2b0(piVar7,4), uVar5 == 0)))) {
    if (((uint)param_4 & 1) != 0) {
      piVar6 = GLObject::getRoom(local_28,(int *)&param_4);
      piVar6 = (int *)*piVar6;
      if (param_4 != (int *)0x0) {
        (**(code **)(*param_4 + 4))();
      }
      param_4 = (int *)0x0;
      if (local_28 != (int *)0x0) {
        (**(code **)(*local_28 + 4))();
      }
      local_28 = (int *)0x0;
      if (piVar7 != (int *)0x0) {
        (**(code **)(*piVar7 + 4))();
      }
      _local_4 = CONCAT31(uStack_3,2);
      (**(code **)(*piVar4 + 4))();
      return piVar4 == piVar6;
    }
    if (((uint)param_4 & 4) != 0) {
      if (local_28 != (int *)0x0) {
        (**(code **)(*local_28 + 4))();
      }
      local_28 = (int *)0x0;
      if (piVar7 != (int *)0x0) {
        (**(code **)(*piVar7 + 4))();
      }
      _local_4 = CONCAT31(uStack_3,2);
      (**(code **)(*piVar4 + 4))();
      return true;
    }
    if ((((uint)param_4 & 2) != 0) && (piVar7 != (int *)0x0)) {
      piVar6 = GLObject::getRoom(local_28,(int *)&param_4);
      piVar6 = (int *)*piVar6;
      FUN_0044bb80((int *)&param_4);
      if (piVar4 == piVar6) {
        param_4 = (int *)&stack0xffffffc4;
        piVar7 = (int *)GLObject::getHotspotPosition(piVar7,(int *)local_1c,param_2);
        piVar4 = (int *)GLObject::getPosition(local_28,auStack_14);
        iVar1 = *piVar4;
        iVar2 = *piVar7;
        uVar5 = iVar2 - iVar1 >> 0x1f;
        FUN_0044bb80((int *)&local_28);
        FUN_0044bb80((int *)&local_20);
        _local_4 = CONCAT31(uStack_3,2);
        FUN_0044bb80((int *)&local_24);
        return (int)((iVar2 - iVar1 ^ uVar5) - uVar5) < 0xf;
      }
    }
  }
  if (local_28 != (int *)0x0) {
    (**(code **)(*local_28 + 4))();
  }
  local_28 = (int *)0x0;
  if (piVar7 != (int *)0x0) {
    (**(code **)(*piVar7 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,2);
  if (piVar4 != (int *)0x0) {
    (**(code **)(*piVar4 + 4))();
  }
  return false;
}

// ===== 0x471ea0  FUN_00471ea0  (139 байт)
int * __thiscall FUN_00471ea0(void *this,int *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)*param_1;
  *(undefined4 **)this = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  puVar1 = (undefined4 *)param_1[1];
  *(undefined4 **)((int)this + 4) = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  puVar1 = (undefined4 *)param_1[2];
  local_4._0_1_ = 1;
  *(undefined4 **)((int)this + 8) = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  puVar1 = (undefined4 *)param_1[3];
  *(undefined4 **)((int)this + 0xc) = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  *(int *)((int)this + 0x10) = param_1[4];
  *(int *)((int)this + 0x14) = param_1[5];
  return this;
}

// ===== 0x471f30  FUN_00471f30  (65 байт)
uint __thiscall FUN_00471f30(void *this,undefined4 *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  
  puVar1 = *(undefined4 **)((int)this + 0x20);
  if (puVar1 == (undefined4 *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*puVar1;
  }
  if (piVar2 != *(int **)((int)this + 0x20)) {
    do {
      puVar1 = (undefined4 *)FUN_00471b10(piVar2 + 2,param_1);
      if ((char)puVar1 != '\0') {
        return CONCAT31((int3)((uint)puVar1 >> 8),1);
      }
      piVar2 = (int *)*piVar2;
    } while (piVar2 != (int *)*(int *)((int)this + 0x20));
  }
  return (uint)puVar1 & 0xffffff00;
}

// ===== 0x471f80  FUN_00471f80  (110 байт)
undefined4 * FUN_00471f80(undefined4 param_1,undefined4 param_2,int *param_3)

{
  undefined4 *puVar1;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00492951;
  local_10 = ExceptionList;
  puVar1 = operator_new(0x20);
  local_8 = 1;
  if (puVar1 != (undefined4 *)0x0) {
    puVar1[1] = param_2;
    *puVar1 = param_1;
    FUN_00471ea0(puVar1 + 2,param_3);
  }
  return puVar1;
}

// ===== 0x471fee  FUN_00471fee  (21 байт)
void Catch_00471fee(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

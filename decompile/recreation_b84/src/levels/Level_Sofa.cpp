// Скрипты уровня; создатели: sofa
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x46f1a0–0x470600, функций: 8.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x46f1a0  Level_Sofa::initFields  (36 байт)  [high: Level_Sofa.cpp:7. 0x470600 create_Level_Sofa: new(0x24) → инициализация с PTR_LAB_004e4f78 → PTR_FUN_004e4f90]
void __fastcall Level_Sofa::initFields(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[2] = 1;
  *param_1 = &PTR_LAB_004e4f78;
  param_1[5] = 0;
  param_1[6] = 0;
  *(undefined1 *)(param_1 + 7) = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  return;
}

// ===== 0x46f1d0  FUN_0046f1d0  (22 байт)
void __fastcall FUN_0046f1d0(void *param_1)

{
  *(int *)((int)param_1 + 0x20) = *(int *)((int)param_1 + 0x20) + -1;
  if (*(int *)((int)param_1 + 0x20) == 0) {
    _free(param_1);
  }
  return;
}

// ===== 0x46f1f0  Level_Sofa::resolveSofaName  (109 байт)  [high: Level_Sofa.cpp:33. обёртка 0x47a0b0 с STR_lir_sofa; результат используется в 0x46f4c0 и 0x46f650 для sit и surprise]
int * Level_Sofa::resolveSofaName(int *param_1,void *param_2)

{
  
  FUN_0047a0b0(param_1,param_2,STR_lir_sofa);
  return param_1;
}

// ===== 0x46f260  Level_Sofa::resolveToiletName  (109 байт)  [high: Level_Sofa.cpp:42. обёртка 0x47a0b0 с STR_toi_toilet; 0x46f650 case 11 использует результат для действия с бумагой и без неё]
int * Level_Sofa::resolveToiletName(int *param_1,void *param_2)

{
  
  FUN_0047a0b0(param_1,param_2,STR_toi_toilet);
  return param_1;
}

// ===== 0x46f2d0  Level_Sofa::handleTrigger  (384 байт)  [medium: Level_Sofa.cpp:51. строка Level05::handleTrigger; +0x0c ← +0x10; затем 0x47e120; привязка к Sofa по блоку адресов и полям]
void __thiscall
Level_Sofa::handleTrigger(void *this,void *param_1,void *param_2,undefined4 *param_3,int *param_4,int *param_5)

{
  int *piVar1;
  int *piVar2;
  int *local_1c;
  int *local_18;
  int *piStack_14;
  int *local_10;
  
  local_18 = (int *)0x0;
  uStack_3 = 0;
  if (((uint)param_5 & 0x100) == 0) {
    local_10 = (int *)&stack0xffffffd4;
    uStack_3 = 0;
    piVar2 = param_4;
    piVar1 = FUN_00418130(param_1,(int *)&local_1c);
    Level::findGLObject((void *)*piVar1,&param_5,piVar2);
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
    local_1c = (int *)0x0;
    FUN_00422c40(param_5 != (int *)0x0,"Level05::handleTrigger : Object not found");
    piVar2 = GLObject::getRoom(param_5,(int *)&local_10);
    piVar2 = FUN_00418130((void *)*piVar2,(int *)&piStack_14);
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    piVar2 = (int *)*piVar2;
    local_18 = piVar2;
    if (piStack_14 != (int *)0x0) {
      (**(code **)(*piStack_14 + 4))();
    }
    piStack_14 = (int *)0x0;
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
    piVar2 = param_4;
  }
  *(undefined4 *)((int)this + 0xc) = *(undefined4 *)((int)this + 0x10);
  param_5 = (int *)&stack0xffffffc8;
  onBehavior_47e120(param_1,param_2,param_3,param_4);
  _local_4 = CONCAT31(uStack_3,3);
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  return;
}

// ===== 0x46f4c0  Level_Sofa::queueSofaSit  (388 байт)  [high: Level_Sofa.cpp:111. 0x46f650 case 1; индекс +0x14: 0/4 → sit_beer; 1 → sit_remo; прочие → sit; цель 0x46f1f0 передаётся в 0x479c70]
void __thiscall Level_Sofa::queueSofaSit(void *this,void *param_1,void *param_2)

{
  int iVar1;
  int *piVar2;
  undefined4 *puVar3;
  int *local_20;
  int *local_1c;
  int *local_18;
  undefined1 *local_14;
  undefined1 *local_10;
  
  iVar1 = *(int *)((int)this + 0x14);
  uStack_3 = 0;
  if (iVar1 != 0) {
    if (iVar1 == 1) {
      local_10 = &stack0xffffffd0;
      local_14 = &stack0xffffffcc;
      puVar3 = STR_sit_remo;
      piVar2 = Level_Sofa::resolveSofaName((int *)&local_1c,param_1);
      local_10 = &stack0xffffffc4;
      _local_4 = CONCAT31(uStack_3,4);
      FUN_00479c70(param_1,param_2,(int *)*piVar2,puVar3);
      local_20 = local_1c;
      goto LAB_0046f623;
    }
    if (iVar1 != 4) {
      local_14 = &stack0xffffffd0;
      local_10 = &stack0xffffffcc;
      puVar3 = STR_sit;
      piVar2 = Level_Sofa::resolveSofaName((int *)&local_20,param_1);
      local_10 = &stack0xffffffc4;
      _local_4 = CONCAT31(uStack_3,10);
      FUN_00479c70(param_1,param_2,(int *)*piVar2,puVar3);
      goto LAB_0046f623;
    }
  }
  local_10 = &stack0xffffffd0;
  local_14 = &stack0xffffffcc;
  puVar3 = STR_sit_beer;
  piVar2 = Level_Sofa::resolveSofaName((int *)&local_18,param_1);
  local_10 = &stack0xffffffc4;
  _local_4 = CONCAT31(uStack_3,7);
  FUN_00479c70(param_1,param_2,(int *)*piVar2,puVar3);
  local_20 = local_18;
LAB_0046f623:
  _local_4 = CONCAT31(uStack_3,1);
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
  }
  return;
}

// ===== 0x46f650  Level_Sofa::run  (3941 байт)  [high: слот 2 vtable = run]
uint __thiscall Level_Sofa::run(void *this,void *param_1,void *param_2)

{
  void **ppvVar1;
  undefined3 uVar2;
  bool bVar3;
  int *piVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 *puVar7;
  void *pvVar8;
  int *piVar9;
  undefined4 uVar10;
  char cVar11;
  int *local_a0;
  int *local_9c;
  int *local_98;
  undefined1 *local_94;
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
  
  piVar9 = (int *)0x0;
  local_9c = (int *)0x0;
  local_98 = (int *)0x0;
  uStack_3 = 0;
  uVar2 = uStack_3;
  uStack_3 = 0;
  pvVar8 = *(void **)((int)this + 0xc);
  ppvVar1 = &pvStack_c;
  switch(*(void **)((int)this + 0xc)) {
  case (void *)0x0:
  case (void *)0x6:
switchD_0046f6a1_caseD_0:
    uStack_3 = uVar2;
    World::postNeighborIcon(param_1,STR_sofa,(int *)0x0,(int *)0x0);
    FUN_00479f10(param_1,param_2);
    uVar6 = FUN_0047a130(param_1,STR_lir_sofa,STR_lir_sofa_broken);
    if ((char)uVar6 == '\0') {
      uVar6 = *(undefined4 *)((int)this + 0xc);
      *(undefined4 *)((int)this + 0x14) = 0;
      *(int *)((int)this + 0x18) = *(int *)((int)this + 0x18) + 1;
      uVar10 = 1;
    }
    else {
      uVar6 = *(undefined4 *)((int)this + 0xc);
      uVar10 = 0xe;
    }
    break;
  case (void *)0x1:
    uStack_3 = uVar2;
    Level_Sofa::queueSofaSit(this,param_1,param_2);
    if ((*(char *)((int)this + 0x1c) == '\0') || (*(int *)((int)this + 0x14) != 0)) {
      pvVar8 = (void *)(*(int *)((int)this + 0x14) + 1);
      *(void **)((int)this + 0x14) = pvVar8;
      if ((int)pvVar8 < 5) goto switchD_0046f6a1_caseD_f;
      uVar6 = *(undefined4 *)((int)this + 0xc);
      goto LAB_00470567;
    }
    uVar6 = *(undefined4 *)((int)this + 0xc);
    uVar10 = 7;
    break;
  case (void *)0x2:
    local_94 = &stack0xffffff3c;
    World::postNeighborIcon(param_1,STR_beer,(int *)0x0,(int *)0x0);
    local_a0 = (int *)&stack0xffffff38;
    FUN_00479da0(param_1,param_2);
    uVar6 = *(undefined4 *)((int)this + 0xc);
    uVar10 = 3;
    break;
  case (void *)0x3:
    local_94 = &stack0xffffff44;
    FUN_0047a0b0((int *)&local_a0,param_1,STR_kit_beer);
    bVar3 = wstring_equals(local_a0,STR_kit_laxativebeer);
    *(bool *)((int)this + 0x1c) = bVar3;
    piVar9 = makeSequenceJob(&local_34);
    RefSlot::assignRetaining(&local_9c,piVar9);
    FUN_0044bb80(&local_34);
    puVar7 = makeUseJob(&local_20,local_a0,STR_take);
    piVar9 = local_9c;
    SequenceJob::append(local_9c,(int *)*puVar7);
    FUN_0044bb80(&local_20);
    Actor::queueJob(param_2,piVar9,param_1,'\0');
    ScriptState::setStateAndResume(this,4,*(undefined4 *)((int)this + 0xc));
    pvVar8 = (void *)FUN_0044bb80((int *)&local_a0);
    goto switchD_0046f6a1_caseD_f;
  case (void *)0x4:
    uStack_3 = uVar2;
    World::postNeighborIcon(param_1,STR_sofa,(int *)0x0,(int *)0x0);
    cVar11 = '\0';
    local_a0 = (int *)&stack0xffffff3c;
    piVar4 = makeWalkToRoomJob(&local_18);
    Actor::queueJob(param_2,(int *)*piVar4,param_1,cVar11);
    FUN_0044bb80(&local_18);
    uVar6 = *(undefined4 *)((int)this + 0xc);
    uVar10 = 5;
    break;
  case (void *)0x5:
    uStack_3 = uVar2;
    uVar6 = FUN_0047a130(param_1,STR_lir_tv,STR_lir_twistedantenna);
    ppvVar1 = ExceptionList;
    uVar2 = uStack_3;
    if ((char)uVar6 == '\0') goto switchD_0046f6a1_caseD_0;
    FUN_00479ba0(param_1,param_2,STR_discover3);
    uVar6 = *(undefined4 *)((int)this + 0xc);
    uVar10 = 8;
    break;
  case (void *)0x7:
    uStack_3 = uVar2;
    piVar9 = makeSequenceJob(&local_2c);
    RefSlot::assignRetaining(&local_9c,piVar9);
    FUN_0044bb80(&local_2c);
    piVar4 = makeFunctionCallbackJob(&local_7c,FUN_0047b350);
    piVar9 = local_9c;
    SequenceJob::append(local_9c,(int *)*piVar4);
    FUN_0044bb80(&local_7c);
    local_a0 = (int *)&stack0xffffff38;
    puVar7 = STR_surprise;
    piVar4 = Level_Sofa::resolveSofaName(&local_74,param_1);
    puVar7 = makeUseJob(&local_44,(int *)*piVar4,puVar7);
    SequenceJob::append(piVar9,(int *)*puVar7);
    FUN_0044bb80(&local_44);
    FUN_0044bb80(&local_74);
    makeSequenceJob((int *)&local_a0);
    piVar4 = makeLeaveJob(&local_1c);
    SequenceJob::append(local_a0,(int *)*piVar4);
    FUN_0044bb80(&local_1c);
    puVar7 = makeUseJob(&local_6c,STR_neighbor,STR_spit);
    SequenceJob::append(local_a0,(int *)*puVar7);
    FUN_0044bb80(&local_6c);
    piVar4 = makeTrickReactionJobWithSequence(&local_3c);
    SequenceJob::append(piVar9,(int *)*piVar4);
    FUN_0044bb80(&local_3c);
    FUN_0044bb80((int *)&local_a0);
    Actor::queueJob(param_2,piVar9,param_1,'\0');
    uVar6 = *(undefined4 *)((int)this + 0xc);
    uVar10 = 10;
    break;
  case (void *)0x8:
    uStack_3 = uVar2;
    World::postNeighborIcon(param_1,STR_shout,(int *)0x0,(int *)0x0);
    piVar9 = makeSequenceJob(&local_64);
    RefSlot::assignRetaining(&local_9c,piVar9);
    FUN_0044bb80(&local_64);
    local_a0 = (int *)0x2;
    piVar9 = FUN_0045f6b0(&local_24,&local_a0);
    RefSlot::assignRetaining(&local_98,piVar9);
    FUN_0044bb80(&local_24);
    piVar4 = makeCallbackJob(&local_5c);
    piVar9 = local_9c;
    SequenceJob::append(local_9c,(int *)*piVar4);
    FUN_0044bb80(&local_5c);
    piVar4 = create_ApproachJob(&local_90);
    SequenceJob::append(piVar9,(int *)*piVar4);
    FUN_0044bb80(&local_90);
    local_a0 = (int *)0x0;
    piVar4 = FUN_0045f6b0(&local_54,&local_a0);
    RefSlot::assignRetaining(&local_98,piVar4);
    FUN_0044bb80(&local_54);
    piVar4 = makeCallbackJob(&local_14);
    SequenceJob::append(piVar9,(int *)*piVar4);
    FUN_0044bb80(&local_14);
    Actor::queueJob(param_2,piVar9,param_1,'\0');
    uVar6 = *(undefined4 *)((int)this + 0xc);
    uVar10 = 9;
    break;
  case (void *)0x9:
    uStack_3 = uVar2;
    FUN_0047dc70(param_1,param_2);
    uVar6 = *(undefined4 *)((int)this + 0xc);
    uVar10 = 6;
    break;
  case (void *)0xa:
    uStack_3 = uVar2;
    World::postNeighborIcon(param_1,STR_toilet,(int *)0x0,(int *)0x0);
    *(undefined4 *)((int)param_2 + 0x38) = 3;
    FUN_00479f10(param_1,param_2);
    uVar6 = *(undefined4 *)((int)this + 0xc);
    uVar10 = 0xb;
    break;
  case (void *)0xb:
    *(undefined4 *)((int)param_2 + 0x38) = 0;
    uStack_3 = uVar2;
    piVar9 = makeSequenceJob(&local_8c);
    RefSlot::assignRetaining(&local_9c,piVar9);
    FUN_0044bb80(&local_8c);
    puVar7 = STR_toi_paperbracket;
    piVar9 = FUN_00418130(param_1,&local_88);
    Level::findGLObject((void *)*piVar9,&local_a0,puVar7);
    FUN_0044bb80(&local_88);
    iVar5 = GLObject::getContentCount(local_a0,STR_toiletpaper);
    if (iVar5 < 1) {
      piVar4 = makeFunctionCallbackJob(&local_58,FUN_0047b350);
      piVar9 = local_9c;
      SequenceJob::append(local_9c,(int *)*piVar4);
      FUN_0044bb80(&local_58);
      puVar7 = STR_shit_without_paper;
      piVar4 = Level_Sofa::resolveToiletName(&local_48,param_1);
      puVar7 = makeUseJob(&local_50,(int *)*piVar4,puVar7);
      SequenceJob::append(piVar9,(int *)*puVar7);
      FUN_0044bb80(&local_50);
      FUN_0044bb80(&local_48);
      Level_Sofa::resolveToiletName(&local_38,param_1);
      piVar4 = makeTrickReactionJobWithAction(&local_40);
      SequenceJob::append(piVar9,(int *)*piVar4);
      FUN_0044bb80(&local_40);
      _local_4 = CONCAT31(uStack_3,0x22);
      FUN_0044bb80(&local_38);
    }
    else {
      puVar7 = STR_shit_with_paper;
      piVar9 = Level_Sofa::resolveToiletName(&local_78,param_1);
      puVar7 = makeUseJob(&local_80,(int *)*piVar9,puVar7);
      piVar9 = local_9c;
      SequenceJob::append(local_9c,(int *)*puVar7);
      FUN_0044bb80(&local_80);
      FUN_0044bb80(&local_78);
      puVar7 = STR_grabpaper;
      piVar4 = Level_Sofa::resolveToiletName(&local_68,param_1);
      puVar7 = makeUseJob(&local_70,(int *)*piVar4,puVar7);
      SequenceJob::append(piVar9,(int *)*puVar7);
      FUN_0044bb80(&local_70);
      FUN_0044bb80(&local_68);
      piVar4 = makeFunctionCallbackJob(&local_60,markLevelModeDirty);
      SequenceJob::append(piVar9,(int *)*piVar4);
      _local_4 = CONCAT31(uStack_3,0x22);
      FUN_0044bb80(&local_60);
    }
    Actor::queueJob(param_2,piVar9,param_1,'\0');
    ScriptState::setStateAndResume(this,0xc,0xc);
    pvVar8 = (void *)FUN_0044bb80((int *)&local_a0);
    goto switchD_0046f6a1_caseD_f;
  case (void *)0xc:
    cVar11 = '\0';
    uStack_3 = 0;
    pvVar8 = param_1;
    Level_Sofa::resolveToiletName(&local_28,param_1);
    piVar4 = makeLeaveJob(&local_30);
    Actor::queueJob(param_2,(int *)*piVar4,pvVar8,cVar11);
    FUN_0044bb80(&local_30);
    FUN_0044bb80(&local_28);
    uVar6 = FUN_0047a130(param_1,STR_toi_toilet,STR_toi_toiletstuffed);
    if ((char)uVar6 == '\0') goto LAB_00470563;
    uVar6 = *(undefined4 *)((int)this + 0xc);
    uVar10 = 0xd;
    break;
  case (void *)0xd:
    cVar11 = '\0';
    uStack_3 = 0;
    puVar7 = FUN_0047d9e0(&local_94,param_1,param_2);
    Actor::queueJob(param_2,(int *)*puVar7,param_1,cVar11);
    FUN_0044bb80((int *)&local_94);
LAB_00470563:
    uVar6 = *(undefined4 *)((int)this + 0xc);
LAB_00470567:
    uVar10 = 2;
    break;
  case (void *)0xe:
    uStack_3 = uVar2;
    piVar9 = makeSequenceJob(&local_10);
    RefSlot::assignRetaining(&local_9c,piVar9);
    FUN_0044bb80(&local_10);
    piVar4 = makeFunctionCallbackJob(&local_4c,FUN_0047b350);
    piVar9 = local_9c;
    SequenceJob::append(local_9c,(int *)*piVar4);
    FUN_0044bb80(&local_4c);
    piVar4 = makeTrickReactionJobWithAction(&local_84);
    SequenceJob::append(piVar9,(int *)*piVar4);
    FUN_0044bb80(&local_84);
    AddRepairJobs(param_1,param_2,piVar9,STR_lir_sofa_broken);
    Actor::queueJob(param_2,piVar9,param_1,'\0');
    uVar6 = *(undefined4 *)((int)this + 0xc);
    uVar10 = 6;
    break;
  default:
    goto switchD_0046f6a1_caseD_f;
  case (void *)0x10:
    *(undefined4 *)((int)param_1 + 0x80) = 1;
    pvVar8 = param_1;
    goto switchD_0046f6a1_caseD_f;
  }
  pvVar8 = (void *)ScriptState::setStateAndResume(this,uVar10,uVar6);
switchD_0046f6a1_caseD_f:
  if (local_98 != (int *)0x0) {
    pvVar8 = (void *)(**(code **)(*local_98 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,1);
  if (piVar9 != (int *)0x0) {
    pvVar8 = (void *)(**(code **)(*piVar9 + 4))();
  }
  return (uint)pvVar8 & 0xffffff00;
}

// ===== 0x470600  create_Level_Sofa  (155 байт)  [high: создатель класса из LevelFactory::createLevel]
undefined4 * __cdecl create_Level_Sofa(undefined4 *param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(0x24);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    Level_Sofa::initFields(piVar1);
    *piVar1 = (int)&PTR_FUN_004e4f90;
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

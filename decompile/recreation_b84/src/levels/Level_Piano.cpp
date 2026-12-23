// Скрипты уровня; создатели: piano
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x46c530–0x46f100, функций: 8.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x46c530  Level_Bath::run  (3596 байт)  [high: слот 2 vtable = run]
uint __thiscall Level_Bath::run(void *this,void *param_1,void *param_2)

{
  undefined3 uVar1;
  char cVar2;
  int *piVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  void *pvVar6;
  int *piVar7;
  undefined4 uVar8;
  int *local_98;
  int *local_94;
  undefined1 *local_90;
  undefined1 *local_8c;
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
  local_94 = (int *)0x0;
  local_98 = (int *)0x0;
  uStack_3 = 0;
  uVar1 = uStack_3;
  uStack_3 = 0;
  pvVar6 = *(void **)((int)this + 0xc);
  switch(*(void **)((int)this + 0xc)) {
  case (void *)0x0:
  case (void *)0x1:
    local_90 = &stack0xffffff48;
    World::postNeighborIcon(param_1,STR_photo_album,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    uVar4 = *(undefined4 *)((int)this + 0xc);
    uVar8 = 2;
    break;
  case (void *)0x2:
    Level_Bath::queueBookSequence(param_1,param_2);
    uVar4 = *(undefined4 *)((int)this + 0xc);
    uVar8 = 3;
    break;
  case (void *)0x3:
    World::postNeighborIcon(param_1,STR_candy,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    uVar4 = *(undefined4 *)((int)this + 0xc);
    uVar8 = 4;
    break;
  case (void *)0x4:
    uVar4 = Level_Bath::queueCandySequence(param_1,param_2);
    if ((char)uVar4 == '\0') {
      uVar4 = *(undefined4 *)((int)this + 0xc);
      goto LAB_0046d2ee;
    }
    uVar4 = *(undefined4 *)((int)this + 0xc);
    uVar8 = 0x10;
    break;
  case (void *)0x5:
    World::postNeighborIcon(param_1,STR_milk_bottle,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    uVar4 = *(undefined4 *)((int)this + 0xc);
    uVar8 = 6;
    break;
  case (void *)0x6:
    Level_Bath::queuePuddingSequence(param_1,param_2);
    uVar4 = *(undefined4 *)((int)this + 0xc);
    uVar8 = 7;
    break;
  case (void *)0x7:
    World::postNeighborIcon(param_1,STR_bath,(int *)0x0,(int *)0x0);
    cVar2 = Level_Bath::isBathFilled(param_1);
    if (cVar2 == '\0') {
      FUN_00479da0(param_1,param_2);
      uVar4 = *(undefined4 *)((int)this + 0xc);
      uVar8 = 8;
    }
    else {
      FUN_00479e30(param_1,param_2);
      uVar4 = *(undefined4 *)((int)this + 0xc);
      uVar8 = 0xe;
    }
    break;
  case (void *)0x8:
    piVar7 = makeSequenceJob(&local_54);
    RefSlot::assignRetaining(&local_94,piVar7);
    FUN_0044bb80(&local_54);
    puVar5 = makeUseJob(&local_20,STR_toi_tub_empty,STR_give);
    piVar7 = local_94;
    SequenceJob::append(local_94,(int *)*puVar5);
    FUN_0044bb80(&local_20);
    piVar3 = FUN_00451de0(&local_18,&STR_toi_tub_empty,&STR_toi_tub);
    RefSlot::assignRetaining(&local_98,piVar3);
    FUN_0044bb80(&local_18);
    piVar3 = makeCallbackJob(&local_10);
    SequenceJob::append(piVar7,(int *)*piVar3);
    FUN_0044bb80(&local_10);
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    uVar4 = *(undefined4 *)((int)this + 0xc);
    uVar8 = 1;
    break;
  default:
    goto switchD_0046c57c_caseD_9;
  case (void *)0xe:
    uStack_3 = uVar1;
    piVar7 = makeSequenceJob(&local_2c);
    RefSlot::assignRetaining(&local_94,piVar7);
    FUN_0044bb80(&local_2c);
    uVar4 = FUN_0047a130(param_1,STR_toi_tub,STR_toi_tub_hair);
    piVar7 = local_94;
    if ((char)uVar4 != '\0') {
      piVar3 = makeFunctionCallbackJob(&local_7c,FUN_0047b350);
      SequenceJob::append(piVar7,(int *)*piVar3);
      FUN_0044bb80(&local_7c);
      piVar3 = makeTrickReactionJobWithAction(&local_44);
      SequenceJob::append(piVar7,(int *)*piVar3);
      FUN_0044bb80(&local_44);
    }
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    uVar4 = *(undefined4 *)((int)this + 0xc);
    uVar8 = 0xf;
    break;
  case (void *)0xf:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_towel,(int *)0x0,(int *)0x0);
    piVar7 = makeSequenceJob(&local_74);
    RefSlot::assignRetaining(&local_94,piVar7);
    FUN_0044bb80(&local_74);
    uVar4 = FUN_0047a130(param_1,STR_toi_towel,STR_toi_dirtytowel);
    if ((char)uVar4 == '\0') {
      puVar5 = makeUseJob(&local_4c,STR_toi_shower,STR_take_towel);
      piVar7 = local_94;
      SequenceJob::append(local_94,(int *)*puVar5);
      FUN_0044bb80(&local_4c);
      piVar3 = FUN_00457610(&local_84,&STR_toi_towel,&STR_empty);
      RefSlot::assignRetaining(&local_98,piVar3);
      FUN_0044bb80(&local_84);
      piVar3 = makeCallbackJob(&local_80);
      SequenceJob::append(piVar7,(int *)*piVar3);
      FUN_0044bb80(&local_80);
      puVar5 = makeUseJob(&local_78,STR_toi_shower,STR_dry);
      SequenceJob::append(piVar7,(int *)*puVar5);
      FUN_0044bb80(&local_78);
      puVar5 = makeUseJob(&local_70,STR_toi_shower,STR_take_towel);
      SequenceJob::append(piVar7,(int *)*puVar5);
      FUN_0044bb80(&local_70);
      piVar3 = FUN_00457610(&local_68,&STR_toi_towel,&STR_ms);
      RefSlot::assignRetaining(&local_98,piVar3);
      FUN_0044bb80(&local_68);
      piVar3 = makeCallbackJob(&local_60);
      _local_4 = CONCAT31(uStack_3,0x1b);
      SequenceJob::append(piVar7,(int *)*piVar3);
      piVar3 = &local_60;
    }
    else {
      piVar3 = makeFunctionCallbackJob(&local_1c,FUN_0047b350);
      piVar7 = local_94;
      SequenceJob::append(local_94,(int *)*piVar3);
      FUN_0044bb80(&local_1c);
      puVar5 = makeUseJob(&local_6c,STR_toi_shower,STR_take_towel);
      SequenceJob::append(piVar7,(int *)*puVar5);
      FUN_0044bb80(&local_6c);
      piVar3 = FUN_00457610(&local_3c,&STR_toi_dirtytowel,&STR_empty);
      RefSlot::assignRetaining(&local_98,piVar3);
      FUN_0044bb80(&local_3c);
      piVar3 = makeCallbackJob(&local_64);
      SequenceJob::append(piVar7,(int *)*piVar3);
      FUN_0044bb80(&local_64);
      puVar5 = makeUseJob(&local_24,STR_toi_shower,STR_dry);
      SequenceJob::append(piVar7,(int *)*puVar5);
      FUN_0044bb80(&local_24);
      piVar3 = makeTrickReactionJobWithAction(&local_5c);
      SequenceJob::append(piVar7,(int *)*piVar3);
      FUN_0044bb80(&local_5c);
      puVar5 = makeUseJob(&local_34,STR_toi_shower,STR_take_towel);
      SequenceJob::append(piVar7,(int *)*puVar5);
      FUN_0044bb80(&local_34);
      piVar3 = FUN_00451de0(&local_88,&STR_toi_dirtytowel,&STR_toi_towel);
      RefSlot::assignRetaining(&local_98,piVar3);
      FUN_0044bb80(&local_88);
      piVar3 = makeCallbackJob(&local_14);
      _local_4 = CONCAT31(uStack_3,0x14);
      SequenceJob::append(piVar7,(int *)*piVar3);
      piVar3 = &local_14;
    }
    FUN_0044bb80(piVar3);
    puVar5 = &STR_toi_tub_empty;
    piVar3 = FUN_0047a0b0(&local_50,param_1,STR_toi_tub);
    piVar3 = FUN_00451de0(&local_58,piVar3,puVar5);
    RefSlot::assignRetaining(&local_98,piVar3);
    FUN_0044bb80(&local_58);
    FUN_0044bb80(&local_50);
    piVar3 = makeCallbackJob(&local_48);
    SequenceJob::append(piVar7,(int *)*piVar3);
    FUN_0044bb80(&local_48);
    piVar3 = makeFunctionCallbackJob(&local_40,markLevelModeDirty);
    SequenceJob::append(piVar7,(int *)*piVar3);
    FUN_0044bb80(&local_40);
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    uVar4 = *(undefined4 *)((int)this + 0xc);
    uVar8 = 1;
    break;
  case (void *)0x10:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_toilet,(int *)0x0,(int *)0x0);
    *(undefined4 *)((int)param_2 + 0x38) = 3;
    FUN_00479da0(param_1,param_2);
    uVar4 = *(undefined4 *)((int)this + 0xc);
    uVar8 = 0x11;
    break;
  case (void *)0x11:
    *(undefined4 *)((int)param_2 + 0x38) = 0;
    uStack_3 = uVar1;
    piVar7 = makeSequenceJob(&local_38);
    RefSlot::assignRetaining(&local_94,piVar7);
    FUN_0044bb80(&local_38);
    puVar5 = makeUseJob(&local_30,STR_neighbor,STR_puke);
    piVar7 = local_94;
    SequenceJob::append(local_94,(int *)*puVar5);
    FUN_0044bb80(&local_30);
    piVar3 = makeFunctionCallbackJob(&local_28,markLevelModeDirty);
    SequenceJob::append(piVar7,(int *)*piVar3);
    FUN_0044bb80(&local_28);
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    uVar4 = *(undefined4 *)((int)this + 0xc);
    uVar8 = 0x12;
    break;
  case (void *)0x12:
    uStack_3 = uVar1;
    uVar4 = FUN_0047a130(param_1,STR_toi_toilet,STR_toi_toiletstuffed);
    if ((char)uVar4 == '\0') {
      uVar4 = *(undefined4 *)((int)this + 0xc);
      uVar8 = 5;
    }
    else {
      uVar4 = *(undefined4 *)((int)this + 0xc);
      uVar8 = 0x14;
    }
    break;
  case (void *)0x14:
    cVar2 = '\0';
    local_8c = &stack0xffffff44;
    uStack_3 = 0;
    puVar5 = FUN_0047d9e0(&local_90,param_1,param_2);
    local_8c = &stack0xffffff48;
    Actor::queueJob(param_2,(int *)*puVar5,param_1,cVar2);
    FUN_0044bb80((int *)&local_90);
    uVar4 = *(undefined4 *)((int)this + 0xc);
LAB_0046d2ee:
    uVar8 = 5;
    break;
  case (void *)0x15:
    *(undefined4 *)((int)param_1 + 0x80) = 1;
    pvVar6 = param_1;
    goto switchD_0046c57c_caseD_9;
  }
  pvVar6 = (void *)ScriptState::setStateAndResume(this,uVar8,uVar4);
switchD_0046c57c_caseD_9:
  if (local_98 != (int *)0x0) {
    pvVar6 = (void *)(**(code **)(*local_98 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,1);
  if (piVar7 != (int *)0x0) {
    pvVar6 = (void *)(**(code **)(*piVar7 + 4))();
  }
  return (uint)pvVar6 & 0xffffff00;
}

// ===== 0x46d3a0  Level_Piano::blocksPhone  (39 байт)  [high: Level_Piano.cpp:301. AL = (+0x0c в 14..19); 0x46d5e0 отклоняет STR_phone; 0x46d420 проверяет перед переходом 17/17]
int __fastcall Level_Piano::blocksPhone(int param_1)

{
  int iVar1;
  uint3 uVar2;
  
  iVar1 = *(int *)(param_1 + 0xc);
  uVar2 = (uint3)((uint)iVar1 >> 8);
  if ((((iVar1 != 0x11) && (iVar1 != 0x12)) && (iVar1 != 0x13)) &&
     (((iVar1 != 0xe && (iVar1 != 0xf)) && (iVar1 != 0x10)))) {
    return (uint)uVar2 << 8;
  }
  return CONCAT31(uVar2,1);
}

// ===== 0x46d3d0  Level_Piano::initFields  (33 байт)  [high: Level_Piano.cpp:317. 0x46f100 create_Level_Piano: new(0x20) → инициализация с PTR_LAB_004e4d60 → PTR_FUN_004e4d78]
void __fastcall Level_Piano::initFields(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[2] = 1;
  *param_1 = &PTR_LAB_004e4d60;
  param_1[3] = 0;
  param_1[5] = 0;
  param_1[4] = 0;
  *(undefined1 *)(param_1 + 6) = 0;
  return;
}

// ===== 0x46d400  FUN_0046d400  (22 байт)
void __fastcall FUN_0046d400(void *param_1)

{
  *(int *)((int)param_1 + 0x1c) = *(int *)((int)param_1 + 0x1c) + -1;
  if (*(int *)((int)param_1 + 0x1c) == 0) {
    _free(param_1);
  }
  return;
}

// ===== 0x46d420  Level_Piano::handleTrigger  (448 байт)  [medium: Level_Piano.cpp:342. Level05::handleTrigger; +0x0c ← +0x10; затем 0x47e120 и проверка STR_phone через 0x46d3a0]
void __thiscall
Level_Piano::handleTrigger(void *this,void *param_1,void *param_2,undefined4 *param_3,int *param_4,int *param_5)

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
    FUN_00422c40(param_5 != (int *)0x0,"Level05::handleTrigger : Object not found");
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
  uVar4 = onBehavior_47e120(param_1,param_2,param_3,param_4);
  if ((char)uVar4 == '\0') {
    param_5 = (int *)&stack0xffffffd0;
    bVar1 = wstring_equals(param_3,STR_phone);
    if (bVar1) {
      iVar5 = Level_Piano::blocksPhone((int)this);
      if ((char)iVar5 == '\0') {
        ScriptState::setStateResumeAndAux(this_00,0x11,0x11,*(undefined4 *)((int)this + 0x14));
      }
    }
  }
  if (piVar3 != (int *)0x0) {
    (**(code **)(*piVar3 + 4))();
  }
  return;
}

// ===== 0x46d5e0  Level_Piano::filterPhoneTrigger  (186 байт)  [medium: Level_Piano.cpp:421. при STR_phone и 0x46d3a0 возвращает AL=0; иначе передаёт управление в 0x47d410]
uint __thiscall
Level_Piano::filterPhoneTrigger(void *this,void *param_1,undefined4 param_2,undefined4 *param_3,undefined4 *param_4)

{
  bool bVar1;
  uint uVar2;
  
  bVar1 = wstring_equals(param_3,STR_phone);
  if (bVar1) {
    uVar2 = Level_Piano::blocksPhone((int)this);
    if ((char)uVar2 != '\0') {
      return uVar2 & 0xffffff00;
    }
  }
  uVar2 = onBehavior_47d410(param_1,param_2,param_3,param_4);
  return uVar2;
}

// ===== 0x46d6a0  Level_Piano::run  (6662 байт)  [high: слот 2 vtable = run]
uint __thiscall Level_Piano::run(void *this,int *param_1,void *param_2)

{
  undefined3 uVar1;
  bool bVar2;
  undefined4 *puVar3;
  int *piVar4;
  undefined4 *puVar5;
  int *piVar6;
  uint uVar7;
  int *piVar8;
  int *piVar9;
  int iVar10;
  int *piVar11;
  int iVar12;
  char cVar13;
  undefined4 uVar14;
  int *local_11c;
  char local_115;
  int *local_114;
  int *local_110;
  undefined1 *local_10c;
  undefined1 *local_108;
  undefined1 *local_104;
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
  int iStack_68;
  int local_64;
  int iStack_60;
  int local_5c;
  int iStack_58;
  int local_54;
  int iStack_50;
  int local_4c;
  int iStack_48;
  int local_44;
  int iStack_40;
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
  local_114 = (int *)0x0;
  local_110 = (int *)0x0;
  uStack_3 = 0;
  uVar1 = uStack_3;
  uStack_3 = 0;
  piVar8 = *(int **)((int)this + 0xc);
  switch(*(int **)((int)this + 0xc)) {
  case (int *)0x0:
  case (int *)0x1:
    local_104 = &stack0xfffffec4;
    World::postNeighborIcon(param_1,STR_piano,(int *)0x0,(int *)0x0);
    local_11c = (int *)&stack0xfffffebc;
    FUN_00479f10(param_1,param_2);
    piVar8 = (int *)ScriptState::setStateResumeAndAux(this,2,*(undefined4 *)((int)this + 0xc),1);
    uVar1 = uStack_3;
    break;
  case (int *)0x2:
    local_104 = &stack0xfffffecc;
    local_11c = (int *)&stack0xfffffec4;
    uVar14 = FUN_0047a130(param_1,STR_lir_score,STR_lir_scoresmeared);
    if ((char)uVar14 == '\0') {
      piVar8 = (int *)ScriptState::setStateResumeAndAux(this,4,*(undefined4 *)((int)this + 0xc),1);
      uVar1 = uStack_3;
    }
    else {
      piVar9 = makeSequenceJob(&local_94);
      RefSlot::assignRetaining(&local_114,piVar9);
      FUN_0044bb80(&local_94);
      piVar8 = makeFunctionCallbackJob(&local_28,FUN_0047b350);
      piVar9 = local_114;
      local_11c = (int *)&stack0xfffffecc;
      SequenceJob::append(local_114,(int *)*piVar8);
      FUN_0044bb80(&local_28);
      local_11c = (int *)&stack0xfffffec0;
      puVar5 = makeUseJob(&local_20,STR_lir_scoresmeared,STR_play_piano_offkey);
      local_11c = (int *)&stack0xfffffecc;
      SequenceJob::append(piVar9,(int *)*puVar5);
      FUN_0044bb80(&local_20);
      piVar8 = Actor::getUsedObjectName(param_2,&local_18);
      local_115 = *piVar8 != 0;
      FUN_0044bb80(&local_18);
      if (local_115 != '\0') {
        Actor::getUsedObjectName(param_2,&local_84);
        local_11c = (int *)&stack0xfffffecc;
        piVar8 = makeLeaveJob(&local_10);
        local_11c = (int *)&stack0xfffffecc;
        SequenceJob::append(piVar9,(int *)*piVar8);
        FUN_0044bb80(&local_10);
        FUN_0044bb80(&local_84);
      }
      local_11c = (int *)&stack0xfffffec4;
      piVar8 = makeTrickReactionJob(&local_f4);
      local_11c = (int *)&stack0xfffffecc;
      SequenceJob::append(piVar9,(int *)*piVar8);
      FUN_0044bb80(&local_f4);
      local_11c = (int *)&stack0xfffffeb8;
      AddRepairJobs(param_1,param_2,piVar9,STR_lir_scoresmeared);
      local_11c = (int *)&stack0xfffffec4;
      Actor::queueJob(param_2,piVar9,param_1,'\0');
      piVar8 = (int *)ScriptState::setStateResumeAndAux(this,3,*(undefined4 *)((int)this + 0xc),1);
      uVar1 = uStack_3;
    }
    break;
  case (int *)0x3:
    uStack_3 = uVar1;
    piVar8 = (int *)ScriptState::setStateResumeAndAux(this,4,3,1);
    uVar1 = uStack_3;
    break;
  case (int *)0x4:
    uStack_3 = uVar1;
    piVar9 = makeSequenceJob(&local_2c);
    RefSlot::assignRetaining(&local_114,piVar9);
    FUN_0044bb80(&local_2c);
    if (*(char *)((int)this + 0x18) == '\0') {
      piVar9 = Actor::getUsedObjectName(param_2,&local_44);
      local_115 = *piVar9 == 0;
      FUN_0044bb80(&local_44);
      piVar9 = local_114;
      if (local_115 != '\0') {
        local_11c = (int *)&stack0xfffffec8;
        piVar8 = makeEnterJob(&local_dc);
        local_11c = (int *)&stack0xfffffecc;
        SequenceJob::append(piVar9,(int *)*piVar8);
        FUN_0044bb80(&local_dc);
      }
      local_11c = (int *)&stack0xfffffec0;
      puVar5 = makeUseJob(&local_74,STR_lir_score,STR_play_piano_normally);
      local_11c = (int *)&stack0xfffffecc;
      SequenceJob::append(piVar9,(int *)*puVar5);
      FUN_0044bb80(&local_74);
      local_11c = (int *)&stack0xfffffec4;
      World::placeObjectInRoom(param_1,STR_kit_football,STR_kit);
      iVar10 = 0;
      local_11c = (int *)&stack0xfffffec8;
      local_10c = &stack0xfffffec4;
      piVar8 = STR_kit_football;
      puVar5 = STR_inv;
      piVar6 = FUN_00418130(param_1,&local_1c);
      puVar3 = Level::findGLObject((void *)*piVar6,&local_d4,piVar8);
      local_10c = &stack0xfffffec4;
      World::playAnimationIfChanged((void *)*puVar3,puVar5,iVar10);
      FUN_0044bb80(&local_d4);
      FUN_0044bb80(&local_1c);
      makeSequenceJob((int *)&local_11c);
      local_10c = &stack0xfffffec0;
      puVar5 = makeUseJob(&local_cc,STR_kit_football,STR_inv);
      local_10c = &stack0xfffffecc;
      SequenceJob::append(local_11c,(int *)*puVar5);
      FUN_0044bb80(&local_cc);
      local_10c = &stack0xfffffec0;
      puVar5 = makeUseJob(&local_6c,STR_kit_football,STR_fly_into_kitchen);
      local_10c = &stack0xfffffecc;
      SequenceJob::append(local_11c,(int *)*puVar5);
      FUN_0044bb80(&local_6c);
      cVar13 = '\0';
      local_10c = &stack0xfffffec8;
      local_108 = &stack0xfffffec4;
      piVar8 = STR_kit_football;
      piVar6 = local_11c;
      piVar11 = param_1;
      piVar4 = FUN_00418130(param_1,&local_3c);
      puVar5 = Level::findGLObject((void *)*piVar4,&local_c4,piVar8);
      Actor::queueJob((void *)*puVar5,piVar6,piVar11,cVar13);
      FUN_0044bb80(&local_c4);
      FUN_0044bb80(&local_3c);
      FUN_0044bb80((int *)&local_11c);
      Actor::queueJob(param_2,piVar9,param_1,'\0');
      piVar8 = (int *)ScriptState::setStateResumeAndAux(this,5,*(undefined4 *)((int)this + 0xc),0x14);
      uVar1 = uStack_3;
    }
    else {
      piVar9 = Actor::getUsedObjectName(param_2,&local_ec);
      local_115 = *piVar9 == 0;
      FUN_0044bb80(&local_ec);
      piVar9 = local_114;
      if (local_115 != '\0') {
        local_11c = (int *)&stack0xfffffec8;
        piVar8 = makeEnterJob(&local_7c);
        local_11c = (int *)&stack0xfffffecc;
        SequenceJob::append(piVar9,(int *)*piVar8);
        FUN_0044bb80(&local_7c);
      }
      local_11c = (int *)&stack0xfffffec0;
      puVar5 = makeUseJob(&local_e4,STR_lir_score,STR_play_piano_noangry);
      local_11c = (int *)&stack0xfffffecc;
      SequenceJob::append(piVar9,(int *)*puVar5);
      FUN_0044bb80(&local_e4);
      local_11c = (int *)&stack0xfffffec4;
      Actor::queueJob(param_2,piVar9,param_1,'\0');
      piVar8 = (int *)ScriptState::setStateResumeAndAux(this,6,*(undefined4 *)((int)this + 0xc),1);
      uVar1 = uStack_3;
    }
    break;
  case (int *)0x5:
    uStack_3 = 0;
    piVar8 = STR_kit_football;
    piVar6 = FUN_00418130(param_1,&local_64);
    puVar5 = Level::findGLObject((void *)*piVar6,&local_bc,piVar8);
    bVar2 = Actor::hasCurrentJob((int *)*puVar5);
    local_115 = '\x01' - bVar2;
    FUN_0044bb80(&local_bc);
    uVar14 = FUN_0044bb80(&local_64);
    piVar8 = (int *)CONCAT31((int3)((uint)uVar14 >> 8),local_115);
    uVar1 = uStack_3;
    if (local_115 != '\0') {
      cVar13 = '\0';
      local_108 = &stack0xfffffeb8;
      puVar5 = makeUseJob(&local_b4,STR_lir_score,STR_look_angry);
      Actor::queueJob(param_2,(int *)*puVar5,param_1,cVar13);
      FUN_0044bb80(&local_b4);
      piVar8 = (int *)ScriptState::setStateResumeAndAux(this,8,*(undefined4 *)((int)this + 0xc),8);
      uVar1 = uStack_3;
    }
    break;
  case (int *)0x6:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_football,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    piVar8 = (int *)ScriptState::setStateResumeAndAux(this,7,*(undefined4 *)((int)this + 0xc),6);
    uVar1 = uStack_3;
    break;
  case (int *)0x7:
    uStack_3 = uVar1;
    FUN_00479c70(param_1,param_2,STR_kit_window,STR_shout);
    piVar8 = (int *)ScriptState::setStateResumeAndAux(this,0xc,*(undefined4 *)((int)this + 0xc),6);
    uVar1 = uStack_3;
    break;
  case (int *)0x8:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_football,(int *)0x0,(int *)0x0);
    FUN_0047a0b0(&local_24,param_1,STR_kit_football);
    FUN_00479da0(param_1,param_2);
    FUN_0044bb80(&local_24);
    piVar8 = (int *)ScriptState::setStateResumeAndAux(this,9,*(undefined4 *)((int)this + 0xc),8);
    uVar1 = uStack_3;
    break;
  case (int *)0x9:
    uStack_3 = uVar1;
    uVar14 = FUN_0047a130(param_1,STR_kit_football,STR_kit_bowlingball);
    if ((char)uVar14 == '\0') {
      piVar9 = makeSequenceJob(&local_9c);
      RefSlot::assignRetaining(&local_114,piVar9);
      FUN_0044bb80(&local_9c);
      puVar5 = makeUseJob(&local_54,STR_kit_football,STR_kick);
      piVar9 = local_114;
      SequenceJob::append(local_114,(int *)*puVar5);
      FUN_0044bb80(&local_54);
      piVar8 = FUN_00451e80(&local_100,&STR_kit_football);
      RefSlot::assignRetaining(&local_110,piVar8);
      FUN_0044bb80(&local_100);
      piVar8 = makeCallbackJob(&local_14);
      SequenceJob::append(piVar9,(int *)*piVar8);
      FUN_0044bb80(&local_14);
      Actor::queueJob(param_2,piVar9,param_1,'\0');
      piVar8 = (int *)ScriptState::setStateResumeAndAux(this,6,*(undefined4 *)((int)this + 0xc),8);
      uVar1 = uStack_3;
    }
    else {
      piVar9 = makeSequenceJob(&local_ac);
      RefSlot::assignRetaining(&local_114,piVar9);
      FUN_0044bb80(&local_ac);
      piVar8 = makeFunctionCallbackJob(&local_5c,FUN_0047b350);
      piVar9 = local_114;
      SequenceJob::append(local_114,(int *)*piVar8);
      FUN_0044bb80(&local_5c);
      puVar5 = makeUseJob(&local_a4,STR_kit_bowlingball,STR_kick);
      SequenceJob::append(piVar9,(int *)*puVar5);
      FUN_0044bb80(&local_a4);
      piVar8 = makeTrickReactionJob(&local_34);
      SequenceJob::append(piVar9,(int *)*piVar8);
      FUN_0044bb80(&local_34);
      Actor::queueJob(param_2,piVar9,param_1,'\0');
      *(undefined1 *)((int)this + 0x18) = 1;
      piVar8 = (int *)ScriptState::setStateResumeAndAux(this,10,*(undefined4 *)((int)this + 0xc),8);
      uVar1 = uStack_3;
    }
    break;
  case (int *)0xa:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_football,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    piVar8 = (int *)ScriptState::setStateResumeAndAux(this,0xb,*(undefined4 *)((int)this + 0xc),10);
    uVar1 = uStack_3;
    break;
  case (int *)0xb:
    uStack_3 = uVar1;
    piVar9 = makeSequenceJob(&local_8c);
    RefSlot::assignRetaining(&local_114,piVar9);
    FUN_0044bb80(&local_8c);
    puVar5 = makeUseJob(&local_4c,STR_neighbor,STR_take_low);
    piVar9 = local_114;
    SequenceJob::append(local_114,(int *)*puVar5);
    FUN_0044bb80(&local_4c);
    piVar8 = FUN_00451e80(&local_fc,&STR_kit_bowlingball);
    RefSlot::assignRetaining(&local_110,piVar8);
    FUN_0044bb80(&local_fc);
    piVar8 = makeCallbackJob(&local_f8);
    SequenceJob::append(piVar9,(int *)*piVar8);
    FUN_0044bb80(&local_f8);
    local_11c = (int *)0x4;
    piVar8 = FUN_0045f6b0(&local_f0,&local_11c);
    RefSlot::assignRetaining(&local_110,piVar8);
    FUN_0044bb80(&local_f0);
    piVar8 = makeCallbackJob(&local_e8);
    SequenceJob::append(piVar9,(int *)*piVar8);
    FUN_0044bb80(&local_e8);
    piVar8 = create_ApproachJob(&local_e0);
    SequenceJob::append(piVar9,(int *)*piVar8);
    FUN_0044bb80(&local_e0);
    local_11c = (int *)0x0;
    piVar8 = FUN_0045f6b0(&local_d8,&local_11c);
    RefSlot::assignRetaining(&local_110,piVar8);
    FUN_0044bb80(&local_d8);
    piVar8 = makeCallbackJob(&local_d0);
    SequenceJob::append(piVar9,(int *)*piVar8);
    FUN_0044bb80(&local_d0);
    puVar5 = makeUseJob(&local_c8,STR_kit_window,STR_throw_bowling);
    SequenceJob::append(piVar9,(int *)*puVar5);
    FUN_0044bb80(&local_c8);
    Actor::queueJob(param_2,piVar9,param_1,'\0');
    piVar8 = (int *)ScriptState::setStateResumeAndAux(this,7,*(undefined4 *)((int)this + 0xc),6);
    uVar1 = uStack_3;
    break;
  case (int *)0xc:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_flower,(int *)0x0,(int *)0x0);
    FUN_0047a0b0(&local_c0,param_1,STR_anc_flower);
    FUN_00479da0(param_1,param_2);
    FUN_0044bb80(&local_c0);
    piVar8 = (int *)ScriptState::setStateResumeAndAux(this,0xd,*(undefined4 *)((int)this + 0xc),0xc);
    uVar1 = uStack_3;
    break;
  case (int *)0xd:
    uStack_3 = uVar1;
    uVar14 = FUN_0047a130(param_1,STR_anc_flower,STR_anc_stinkflower);
    if ((char)uVar14 == '\0') {
      FUN_00479c70(param_1,param_2,STR_anc_flower,STR_sniff);
      piVar8 = (int *)ScriptState::setStateResumeAndAux(this,1,*(undefined4 *)((int)this + 0xc),0xc);
      uVar1 = uStack_3;
    }
    else {
      piVar9 = makeSequenceJob(&local_b8);
      RefSlot::assignRetaining(&local_114,piVar9);
      FUN_0044bb80(&local_b8);
      piVar8 = makeFunctionCallbackJob(&local_b0,FUN_0047b350);
      piVar9 = local_114;
      SequenceJob::append(local_114,(int *)*piVar8);
      FUN_0044bb80(&local_b0);
      puVar5 = makeUseJob(&local_a8,STR_anc_stinkflower,STR_sniff);
      SequenceJob::append(piVar9,(int *)*puVar5);
      FUN_0044bb80(&local_a8);
      piVar8 = makeTrickReactionJob(&local_a0);
      SequenceJob::append(piVar9,(int *)*piVar8);
      FUN_0044bb80(&local_a0);
      piVar8 = FUN_00451de0(&local_98,&STR_anc_stinkflower,&STR_anc_flower);
      RefSlot::assignRetaining(&local_110,piVar8);
      FUN_0044bb80(&local_98);
      piVar8 = makeCallbackJob(&local_90);
      SequenceJob::append(piVar9,(int *)*piVar8);
      FUN_0044bb80(&local_90);
      Actor::queueJob(param_2,piVar9,param_1,'\0');
      piVar8 = (int *)ScriptState::setStateResumeAndAux(this,0xe,*(undefined4 *)((int)this + 0xc),0xc);
      uVar1 = uStack_3;
    }
    break;
  case (int *)0xe:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_toilet,(int *)0x0,(int *)0x0);
    *(undefined4 *)((int)param_2 + 0x38) = 3;
    FUN_00479da0(param_1,param_2);
    piVar8 = (int *)ScriptState::setStateResumeAndAux(this,0xf,*(undefined4 *)((int)this + 0xc),0xe);
    uVar1 = uStack_3;
    break;
  case (int *)0xf:
    *(undefined4 *)((int)param_2 + 0x38) = 0;
    uStack_3 = uVar1;
    piVar9 = makeSequenceJob(&local_88);
    RefSlot::assignRetaining(&local_114,piVar9);
    FUN_0044bb80(&local_88);
    puVar5 = makeUseJob(&local_80,STR_neighbor,STR_puke);
    piVar9 = local_114;
    SequenceJob::append(local_114,(int *)*puVar5);
    FUN_0044bb80(&local_80);
    piVar8 = makeFunctionCallbackJob(&local_78,markLevelModeDirty);
    SequenceJob::append(piVar9,(int *)*piVar8);
    FUN_0044bb80(&local_78);
    Actor::queueJob(param_2,piVar9,param_1,'\0');
    piVar8 = (int *)ScriptState::setStateResumeAndAux(this,0x10,*(undefined4 *)((int)this + 0xc),0x10);
    uVar1 = uStack_3;
    break;
  case (int *)0x10:
    uStack_3 = uVar1;
    uVar14 = FUN_0047a130(param_1,STR_toi_toilet,STR_toi_toiletstuffed);
    if ((char)uVar14 != '\0') {
      cVar13 = '\0';
      local_108 = &stack0xfffffec0;
      puVar5 = FUN_0047d9e0(&local_70,param_1,param_2);
      Actor::queueJob(param_2,(int *)*puVar5,param_1,cVar13);
      FUN_0044bb80(&local_70);
    }
    piVar8 = (int *)ScriptState::setStateResumeAndAux(this,1,1,1);
    uVar1 = uStack_3;
    break;
  case (int *)0x11:
    *(undefined4 *)((int)param_2 + 0x38) = 0;
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_phone,(int *)0x0,(int *)0x0);
    (**(code **)(*param_1 + 0x20))();
    FUN_00479da0(param_1,param_2);
    piVar8 = (int *)ScriptState::setStateResumeAndAux(this,0x12,*(undefined4 *)((int)this + 0xc),
                                 *(undefined4 *)((int)this + 0x14));
    uVar1 = uStack_3;
    break;
  case (int *)0x12:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,(undefined4 *)0x0,(int *)0x0,(int *)0x0);
    (**(code **)(*param_1 + 0x20))();
    piVar9 = makeSequenceJob(&iStack_68);
    RefSlot::assignRetaining(&local_114,piVar9);
    FUN_0044bb80(&iStack_68);
    piVar8 = makeFunctionCallbackJob(&iStack_60,FUN_0047b350);
    piVar9 = local_114;
    SequenceJob::append(local_114,(int *)*piVar8);
    FUN_0044bb80(&iStack_60);
    puVar5 = makeUseJob(&iStack_58,STR_anc_phoneringing,STR_phone);
    SequenceJob::append(piVar9,(int *)*puVar5);
    FUN_0044bb80(&iStack_58);
    piVar8 = FUN_00451de0(&iStack_50,&STR_anc_phoneringing,&STR_anc_phone);
    RefSlot::assignRetaining(&local_110,piVar8);
    FUN_0044bb80(&iStack_50);
    piVar8 = makeCallbackJob(&iStack_48);
    SequenceJob::append(piVar9,(int *)*piVar8);
    FUN_0044bb80(&iStack_48);
    piVar8 = makeTrickReactionJob(&iStack_40);
    SequenceJob::append(piVar9,(int *)*piVar8);
    FUN_0044bb80(&iStack_40);
    Actor::queueJob(param_2,piVar9,param_1,'\0');
    piVar8 = (int *)ScriptState::setStateResumeAndAux(this,0x13,0x13,*(undefined4 *)((int)this + 0x14));
    uVar1 = uStack_3;
    break;
  case (int *)0x13:
    uVar14 = *(undefined4 *)((int)this + 0x14);
    uStack_3 = uVar1;
    piVar8 = (int *)ScriptState::setStateResumeAndAux(this,uVar14,uVar14,uVar14);
    uVar1 = uStack_3;
    break;
  case (int *)0x14:
    uStack_3 = 0;
    piVar8 = STR_kit_football;
    piVar6 = FUN_00418130(param_1,&local_38);
    Level::findGLObject((void *)*piVar6,&local_11c,piVar8);
    FUN_0044bb80(&local_38);
    uVar7 = FUN_0043c2b0(local_11c,0x20);
    if (uVar7 == 0) {
      piVar8 = STR_kit_bowlingball;
      piVar6 = FUN_00418130(param_1,(int *)&local_104);
      piVar8 = Level::findGLObject((void *)*piVar6,&local_30,piVar8);
      RefSlot::assignRetaining(&local_11c,piVar8);
      FUN_0044bb80(&local_30);
      FUN_0044bb80((int *)&local_104);
      uVar7 = FUN_0043c2b0(local_11c,0x20);
      if (uVar7 == 0) {
        uVar14 = 1;
        iVar12 = 1;
        iVar10 = 1;
      }
      else {
        uVar14 = 8;
        iVar12 = 8;
        iVar10 = 8;
      }
    }
    else {
      uVar14 = 8;
      iVar12 = 8;
      iVar10 = 8;
    }
    ScriptState::setStateResumeAndAux(this,iVar10,iVar12,uVar14);
    piVar8 = (int *)FUN_0044bb80((int *)&local_11c);
    uVar1 = uStack_3;
    break;
  case (int *)0x15:
    param_1[0x20] = 1;
    piVar8 = param_1;
    uVar1 = uStack_3;
  }
  uStack_3 = uVar1;
  if (local_110 != (int *)0x0) {
    piVar8 = (int *)(**(code **)(*local_110 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,1);
  if (piVar9 != (int *)0x0) {
    piVar8 = (int *)(**(code **)(*piVar9 + 4))();
  }
  return (uint)piVar8 & 0xffffff00;
}

// ===== 0x46f100  create_Level_Piano  (155 байт)  [high: создатель класса из LevelFactory::createLevel]
undefined4 * __cdecl create_Level_Piano(undefined4 *param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(0x20);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    Level_Piano::initFields(piVar1);
    *piVar1 = (int)&PTR_FUN_004e4d78;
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

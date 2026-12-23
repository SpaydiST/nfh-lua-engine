// Скрипты уровня; создатели: mail
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x45e640–0x45f5d0, функций: 5.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x45e640  Level_Mail::setStateAndResume  (17 байт)  [high: Level_Mail.cpp:7. аргументы 1/2 в +0x10/+0x14; 0x45e770 переключается по +0x10 и передаёт старое состояние вторым; 0x45e690 восстанавливает его]
void __thiscall Level_Mail::setStateAndResume(void *this,undefined4 param_1,undefined4 param_2)

{
  *(undefined4 *)((int)this + 0x14) = param_2;
  *(undefined4 *)((int)this + 0x10) = param_1;
  return;
}

// ===== 0x45e660  Level_Mail::initFields  (33 байт)  [high: Level_Mail.cpp:16. 0x45f5d0 create_Level_Mail: new(0x20) → инициализация с PTR_LAB_004e34e0 → PTR_FUN_004e34f8]
void __fastcall Level_Mail::initFields(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[2] = 1;
  *param_1 = &PTR_LAB_004e34e0;
  param_1[4] = 0;
  param_1[5] = 0;
  *(undefined1 *)(param_1 + 6) = 0;
  *(undefined1 *)((int)param_1 + 0x19) = 0;
  return;
}

// ===== 0x45e690  Level_Mail::restoreAndDispatchBehavior  (110 байт)  [medium: Level_Mail.cpp:30. +0x10 ← +0x14; затем 0x47e120; см. setter 0x45e640 и switch в 0x45e770]
void __thiscall
Level_Mail::restoreAndDispatchBehavior(void *this,void *param_1,void *param_2,undefined4 *param_3,undefined4 *param_4)

{
  
  *(undefined4 *)((int)this + 0x10) = *(undefined4 *)((int)this + 0x14);
  onBehavior_47e120(param_1,param_2,param_3,param_4);
  return;
}

// ===== 0x45e770  Level_Mail::run  (3626 байт)  [high: слот 2 vtable = run]
uint __thiscall Level_Mail::run(void *this,void *param_1,void *param_2)

{
  undefined3 uVar1;
  bool bVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined4 *puVar5;
  void *pvVar6;
  int *piVar7;
  undefined4 uVar8;
  int *local_98;
  int *local_94;
  int *local_90;
  undefined1 *local_8c;
  int *local_88;
  int *local_84;
  int *piStack_80;
  int *local_7c;
  int *local_78;
  int *local_74;
  int *local_70;
  int iStack_6c;
  int iStack_68;
  int iStack_64;
  int iStack_60;
  int iStack_5c;
  int iStack_58;
  int iStack_54;
  int iStack_50;
  int iStack_4c;
  int iStack_48;
  int iStack_44;
  int iStack_40;
  int iStack_3c;
  int iStack_38;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  int iStack_1c;
  int iStack_18;
  int iStack_14;
  int local_10;
  
  piVar7 = (int *)0x0;
  local_98 = (int *)0x0;
  local_90 = (int *)0x0;
  uStack_3 = 0;
  uVar1 = uStack_3;
  uStack_3 = 0;
  pvVar6 = *(void **)((int)this + 0x10);
  switch(*(void **)((int)this + 0x10)) {
  case (void *)0x0:
  case (void *)0x1:
    local_8c = &stack0xffffff48;
    World::postNeighborIcon(param_1,STR_candle,(int *)0x0,(int *)0x0);
    local_94 = (int *)&stack0xffffff44;
    FUN_00479da0(param_1,param_2);
    uVar3 = *(undefined4 *)((int)this + 0x10);
    uVar8 = 2;
    break;
  case (void *)0x2:
    local_8c = &stack0xffffff50;
    FUN_0047a0b0((int *)&local_94,param_1,STR_kit_candlebox);
    bVar2 = wstring_equals(local_94,STR_kit_candlebox_boom);
    *(bool *)((int)this + 0x18) = bVar2;
    piVar7 = makeSequenceJob((int *)&local_70);
    RefSlot::assignRetaining(&local_98,piVar7);
    if (local_70 != (int *)0x0) {
      (**(code **)(*local_70 + 4))();
    }
    local_70 = (int *)0x0;
    puVar5 = makeUseJob(&local_78,local_94,STR_take);
    piVar7 = local_98;
    SequenceJob::append(local_98,(int *)*puVar5);
    if (local_78 != (int *)0x0) {
      (**(code **)(*local_78 + 4))();
    }
    local_78 = (int *)0x0;
    if (*(char *)((int)this + 0x18) != '\0') {
      piVar4 = FUN_00451de0(&iStack_54,&STR_kit_candlebox_boom,&STR_kit_candlebox);
      RefSlot::assignRetaining(&local_90,piVar4);
      FUN_0044bb80(&iStack_54);
      piVar4 = makeCallbackJob(&iStack_18);
      SequenceJob::append(piVar7,(int *)*piVar4);
      FUN_0044bb80(&iStack_18);
    }
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    pvVar6 = (void *)Level_Mail::setStateAndResume(this,3,*(undefined4 *)((int)this + 0x10));
    uVar1 = uStack_3;
    if (local_94 != (int *)0x0) {
      pvVar6 = (void *)(**(code **)(*local_94 + 4))();
      uVar1 = uStack_3;
    }
    goto switchD_0045e7bc_default;
  case (void *)0x3:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_cake,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    uVar3 = *(undefined4 *)((int)this + 0x10);
    uVar8 = 4;
    break;
  case (void *)0x4:
    uStack_3 = uVar1;
    piVar7 = makeSequenceJob((int *)&local_88);
    RefSlot::assignRetaining(&local_98,piVar7);
    if (local_88 != (int *)0x0) {
      (**(code **)(*local_88 + 4))();
    }
    local_88 = (int *)0x0;
    if (*(char *)((int)this + 0x19) == '\0') {
      if (*(char *)((int)this + 0x18) == '\0') {
        puVar5 = makeUseJob(&iStack_44,STR_kit_cake,STR_put_candle);
        piVar7 = local_98;
        SequenceJob::append(local_98,(int *)*puVar5);
        FUN_0044bb80(&iStack_44);
        puVar5 = makeUseJob(&iStack_1c,STR_kit_cake,STR_light_candle);
        SequenceJob::append(piVar7,(int *)*puVar5);
        FUN_0044bb80(&iStack_1c);
        puVar5 = makeUseJob(&iStack_3c,STR_kit_cake,STR_celebrate);
        SequenceJob::append(piVar7,(int *)*puVar5);
        FUN_0044bb80(&iStack_3c);
        puVar5 = makeUseJob(&iStack_68,STR_kit_cake,STR_take_candle);
        _local_4 = CONCAT31(uStack_3,0x16);
        SequenceJob::append(piVar7,(int *)*puVar5);
        piVar4 = &iStack_68;
        goto LAB_0045eefd;
      }
      piVar4 = makeFunctionCallbackJob(&iStack_34,FUN_0047b350);
      piVar7 = local_98;
      SequenceJob::append(local_98,(int *)*piVar4);
      FUN_0044bb80(&iStack_34);
      puVar5 = makeUseJob(&iStack_6c,STR_kit_cake,STR_put_tnt);
      SequenceJob::append(piVar7,(int *)*puVar5);
      FUN_0044bb80(&iStack_6c);
      puVar5 = makeUseJob(&iStack_14,STR_kit_cake,STR_light_tnt);
      SequenceJob::append(piVar7,(int *)*puVar5);
      FUN_0044bb80(&iStack_14);
      puVar5 = makeUseJob(&iStack_4c,STR_kit_cake,STR_celebrate_boom);
      SequenceJob::append(piVar7,(int *)*puVar5);
      FUN_0044bb80(&iStack_4c);
      piVar4 = makeTrickReactionJob(&iStack_2c);
      SequenceJob::append(piVar7,(int *)*piVar4);
      FUN_0044bb80(&iStack_2c);
      *(undefined1 *)((int)this + 0x18) = 0;
      *(undefined1 *)((int)this + 0x19) = 1;
    }
    else {
      puVar5 = makeUseJob(&local_10,STR_kit_cake,STR_put_candle_dead);
      piVar7 = local_98;
      SequenceJob::append(local_98,(int *)*puVar5);
      FUN_0044bb80(&local_10);
      puVar5 = makeUseJob(&iStack_64,STR_kit_cake,STR_light_candle_dead);
      SequenceJob::append(piVar7,(int *)*puVar5);
      FUN_0044bb80(&iStack_64);
      puVar5 = makeUseJob(&iStack_24,STR_kit_cake,STR_celebrate);
      SequenceJob::append(piVar7,(int *)*puVar5);
      FUN_0044bb80(&iStack_24);
      puVar5 = makeUseJob(&iStack_5c,STR_kit_cake,STR_take_candle_dead);
      _local_4 = CONCAT31(uStack_3,0xd);
      SequenceJob::append(piVar7,(int *)*puVar5);
      piVar4 = &iStack_5c;
LAB_0045eefd:
      FUN_0044bb80(piVar4);
    }
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    uVar3 = *(undefined4 *)((int)this + 0x10);
    uVar8 = 5;
    break;
  case (void *)0x5:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_mail,(int *)0x0,(int *)0x0);
    FUN_00479da0(param_1,param_2);
    uVar3 = *(undefined4 *)((int)this + 0x10);
    uVar8 = 6;
    break;
  case (void *)0x6:
    uStack_3 = uVar1;
    piVar7 = makeSequenceJob((int *)&local_74);
    RefSlot::assignRetaining(&local_98,piVar7);
    if (local_74 != (int *)0x0) {
      (**(code **)(*local_74 + 4))();
    }
    local_74 = (int *)0x0;
    uVar3 = FUN_0047a130(param_1,STR_anc_mailbox,STR_anc_mailbox_trap);
    if ((char)uVar3 == '\0') {
      piVar4 = makeEnterJob(&iStack_30);
      piVar7 = local_98;
      SequenceJob::append(local_98,(int *)*piVar4);
      FUN_0044bb80(&iStack_30);
      puVar5 = makeUseJob(&iStack_28,STR_anc_mailbox,STR_search_mailbox);
      SequenceJob::append(piVar7,(int *)*puVar5);
      FUN_0044bb80(&iStack_28);
      puVar5 = makeUseJob(&iStack_20,STR_anc_mailbox,STR_read_mail);
      SequenceJob::append(piVar7,(int *)*puVar5);
      FUN_0044bb80(&iStack_20);
      puVar5 = makeUseJob(&local_8c,STR_anc_mailbox,STR_return_mail);
      SequenceJob::append(piVar7,(int *)*puVar5);
      FUN_0044bb80((int *)&local_8c);
      Actor::queueJob(param_2,piVar7,param_1,'\0');
      pvVar6 = (void *)Level_Mail::setStateAndResume(this,1,*(undefined4 *)((int)this + 0x10));
      uVar1 = uStack_3;
    }
    else {
      piVar4 = makeFunctionCallbackJob(&iStack_60,FUN_0047b350);
      piVar7 = local_98;
      SequenceJob::append(local_98,(int *)*piVar4);
      FUN_0044bb80(&iStack_60);
      piVar4 = makeEnterJob(&iStack_58);
      SequenceJob::append(piVar7,(int *)*piVar4);
      FUN_0044bb80(&iStack_58);
      puVar5 = makeUseJob(&iStack_50,STR_anc_mailbox_trap,STR_search_mailbox);
      SequenceJob::append(piVar7,(int *)*puVar5);
      FUN_0044bb80(&iStack_50);
      piVar4 = makeTrickReactionJobWithAction(&iStack_48);
      SequenceJob::append(piVar7,(int *)*piVar4);
      FUN_0044bb80(&iStack_48);
      piVar4 = FUN_00451de0(&iStack_40,&STR_anc_mailbox_trap,&STR_anc_mailbox);
      RefSlot::assignRetaining(&local_90,piVar4);
      FUN_0044bb80(&iStack_40);
      piVar4 = makeCallbackJob(&iStack_38);
      SequenceJob::append(piVar7,(int *)*piVar4);
      FUN_0044bb80(&iStack_38);
      Actor::queueJob(param_2,piVar7,param_1,'\0');
      pvVar6 = (void *)Level_Mail::setStateAndResume(this,7,*(undefined4 *)((int)this + 0x10));
      uVar1 = uStack_3;
    }
    goto switchD_0045e7bc_default;
  case (void *)0x7:
    uStack_3 = uVar1;
    World::postNeighborIcon(param_1,STR_first_aid,(int *)0x0,(int *)0x0);
    *(undefined4 *)((int)param_2 + 0x38) = 2;
    FUN_00479da0(param_1,param_2);
    uVar3 = *(undefined4 *)((int)this + 0x10);
    uVar8 = 8;
    break;
  case (void *)0x8:
    *(undefined4 *)((int)param_2 + 0x38) = 0;
    uStack_3 = uVar1;
    piVar7 = makeSequenceJob((int *)&local_7c);
    RefSlot::assignRetaining(&local_98,piVar7);
    if (local_7c != (int *)0x0) {
      (**(code **)(*local_7c + 4))();
    }
    local_7c = (int *)0x0;
    puVar5 = makeUseJob(&local_84,STR_toi_firstaid,STR_take3);
    piVar7 = local_98;
    SequenceJob::append(local_98,(int *)*puVar5);
    if (local_84 != (int *)0x0) {
      (**(code **)(*local_84 + 4))();
    }
    local_84 = (int *)0x0;
    puVar5 = makeUseJob(&piStack_80,STR_toi_firstaid,STR_put_plaster);
    SequenceJob::append(piVar7,(int *)*puVar5);
    if (piStack_80 != (int *)0x0) {
      (**(code **)(*piStack_80 + 4))();
    }
    piStack_80 = (int *)0x0;
    Actor::queueJob(param_2,piVar7,param_1,'\0');
    uVar3 = *(undefined4 *)((int)this + 0x10);
    uVar8 = 1;
    break;
  case (void *)0x9:
    *(undefined4 *)((int)param_1 + 0x80) = 1;
    pvVar6 = param_1;
    uVar1 = uStack_3;
  default:
    goto switchD_0045e7bc_default;
  }
  pvVar6 = (void *)Level_Mail::setStateAndResume(this,uVar8,uVar3);
  uVar1 = uStack_3;
switchD_0045e7bc_default:
  uStack_3 = uVar1;
  if (local_90 != (int *)0x0) {
    pvVar6 = (void *)(**(code **)(*local_90 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,1);
  if (piVar7 != (int *)0x0) {
    pvVar6 = (void *)(**(code **)(*piVar7 + 4))();
  }
  return (uint)pvVar6 & 0xffffff00;
}

// ===== 0x45f5d0  create_Level_Mail  (155 байт)  [high: создатель класса из LevelFactory::createLevel]
undefined4 * __cdecl create_Level_Mail(undefined4 *param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(0x20);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    Level_Mail::initFields(piVar1);
    *piVar1 = (int)&PTR_FUN_004e34f8;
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

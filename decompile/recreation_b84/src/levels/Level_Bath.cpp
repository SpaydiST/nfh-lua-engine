// Скрипты уровня; создатели: bath
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x46b7a0–0x46c490, функций: 10.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x46b7a0  FUN_0046b7a0  (37 байт)
void __fastcall FUN_0046b7a0(void *param_1)

{
  *(int *)((int)param_1 + 0xc) = *(int *)((int)param_1 + 0xc) + -1;
  if ((*(int *)((int)param_1 + 0xc) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_004685c0((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x46b7d0  FUN_0046b7d0  (5 байт)
void __fastcall thunk_FUN_004685c0(int param_1)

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

// ===== 0x46b7e0  Level_Bath::initFields  (27 байт)  [high: Level_Bath.cpp:38. 0x46c490 create_Level_Bath: new(0x18) → инициализация с PTR_LAB_004e4a18 → PTR_FUN_004e4a30]
void __fastcall Level_Bath::initFields(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[2] = 1;
  *param_1 = &PTR_LAB_004e4a18;
  param_1[3] = 0;
  param_1[4] = 0;
  return;
}

// ===== 0x46b800  FUN_0046b800  (22 байт)
void __fastcall FUN_0046b800(void *param_1)

{
  *(int *)((int)param_1 + 0x14) = *(int *)((int)param_1 + 0x14) + -1;
  if (*(int *)((int)param_1 + 0x14) == 0) {
    _free(param_1);
  }
  return;
}

// ===== 0x46b820  Level_Bath::handleTrigger  (394 байт)  [medium: Level_Bath.cpp:61. строка Level05::handleTrigger; +0x0c ← +0x10 через local_18; затем 0x47e120; привязка к Bath по блоку адресов]
void __thiscall
Level_Bath::handleTrigger(void *this,void *param_1,void *param_2,undefined4 *param_3,int *param_4,int *param_5)

{
  int *piVar1;
  int *piVar2;
  int *local_28;
  int *local_24;
  int *piStack_20;
  int *local_1c;
  void *local_18;
  undefined4 local_14;
  undefined4 local_10;
  
  local_14 = 0;
  local_10 = 0;
  local_24 = (int *)0x0;
  uStack_3 = 0;
  local_18 = this;
  if (((uint)param_5 & 0x100) == 0) {
    local_1c = (int *)&stack0xffffffc8;
    uStack_3 = 0;
    piVar2 = param_4;
    piVar1 = FUN_00418130(param_1,(int *)&local_28);
    Level::findGLObject((void *)*piVar1,&param_5,piVar2);
    if (local_28 != (int *)0x0) {
      (**(code **)(*local_28 + 4))();
    }
    local_28 = (int *)0x0;
    FUN_00422c40(param_5 != (int *)0x0,"Level05::handleTrigger : Object not found");
    piVar2 = GLObject::getRoom(param_5,(int *)&local_1c);
    piVar2 = FUN_00418130((void *)*piVar2,(int *)&piStack_20);
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    piVar2 = (int *)*piVar2;
    local_24 = piVar2;
    if (piStack_20 != (int *)0x0) {
      (**(code **)(*piStack_20 + 4))();
    }
    piStack_20 = (int *)0x0;
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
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
    piVar2 = param_4;
  }
  *(undefined4 *)((int)local_18 + 0xc) = *(undefined4 *)((int)local_18 + 0x10);
  param_5 = (int *)&stack0xffffffbc;
  onBehavior_47e120(param_1,param_2,param_3,param_4);
  _local_4 = CONCAT31(uStack_3,5);
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  return;
}

// ===== 0x46ba20  Level_Bath::queueBookSequence  (623 байт)  [high: Level_Bath.cpp:127. 0x46c530 вызывает обработчик с ветками read_book и read_stickybook по сравнению lir/book и lir/stickybook]
void Level_Bath::queueBookSequence(void *param_1,void *param_2)

{
  int *piVar1;
  undefined4 uVar2;
  int *piVar3;
  undefined4 *puVar4;
  int *local_18;
  undefined4 local_14;
  undefined1 *puStack_10;
  
  local_14 = 0;
  uStack_3 = 0;
  piVar1 = makeSequenceJob((int *)&local_18);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  piVar1 = (int *)*piVar1;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  local_18 = (int *)&stack0xffffffc8;
  uVar2 = FUN_0047a130(param_1,STR_lir_book,STR_lir_stickybook);
  if ((char)uVar2 == '\0') {
    puStack_10 = &stack0xffffffc4;
    puVar4 = makeUseJob(&local_18,STR_lir_book,STR_read_book);
    puStack_10 = &stack0xffffffd0;
    SequenceJob::append(piVar1,(int *)*puVar4);
    _local_4 = CONCAT31(uStack_3,3);
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
    puStack_10 = &stack0xffffffc8;
    Actor::queueJob(param_2,piVar1,param_1,'\0');
  }
  else {
    piVar3 = makeFunctionCallbackJob((int *)&local_18,FUN_0047b350);
    puStack_10 = &stack0xffffffd0;
    SequenceJob::append(piVar1,(int *)*piVar3);
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
    puStack_10 = &stack0xffffffc4;
    puVar4 = makeUseJob(&local_18,STR_lir_stickybook,STR_read_stickybook);
    puStack_10 = &stack0xffffffd0;
    SequenceJob::append(piVar1,(int *)*puVar4);
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
    puStack_10 = &stack0xffffffc8;
    piVar3 = makeTrickReactionJob((int *)&local_18);
    puStack_10 = &stack0xffffffd0;
    SequenceJob::append(piVar1,(int *)*piVar3);
    _local_4 = CONCAT31(uStack_3,3);
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
    puStack_10 = &stack0xffffffbc;
    AddRepairJobs(param_1,param_2,piVar1,STR_lir_stickybook);
    puStack_10 = &stack0xffffffc8;
    Actor::queueJob(param_2,piVar1,param_1,'\0');
  }
  _local_4 = CONCAT31(uStack_3,1);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x46bc90  Level_Bath::isBathFilled  (192 байт)  [high: Level_Bath.cpp:197. строка Level_Bath::isBathFilled : Empty bath tub not found; инвертирует флаг 0x20 объекта toi/tub_empty; вызов в 0x46c530]
char Level_Bath::isBathFilled(void *param_1)

{
  int *piVar1;
  uint uVar2;
  undefined4 *puVar3;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  local_10 = &stack0xffffffe0;
  local_4._0_1_ = 1;
  local_4._1_3_ = 0;
  puVar3 = STR_toi_tub_empty;
  piVar1 = FUN_00418130(param_1,(int *)&local_14);
  local_4._0_1_ = 3;
  Level::findGLObject((void *)*piVar1,&local_18,puVar3);
  local_4._0_1_ = 5;
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  local_14 = (int *)0x0;
  FUN_00422c40(local_18 != (int *)0x0,"Level_Bath::isBathFilled : Empty bath tub not found");
  uVar2 = FUN_0043c2b0(local_18,0x20);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  return '\x01' - (uVar2 != 0);
}

// ===== 0x46bd50  Level_Bath::queueCandySequence  (833 байт)  [high: Level_Bath.cpp:228. 0x46c530: выбор eat_candy либо eat_bathcandy со spit; младший байт результата отличает ветки]
undefined4 Level_Bath::queueCandySequence(void *param_1,void *param_2)

{
  int *piVar1;
  undefined4 uVar2;
  int *piVar3;
  undefined4 *puVar4;
  int *piVar5;
  uint uVar6;
  int *local_18;
  int *local_14;
  undefined1 *puStack_10;
  
  local_14 = (int *)0x0;
  uStack_3 = 0;
  piVar1 = makeSequenceJob((int *)&local_18);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  piVar1 = (int *)*piVar1;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  local_18 = (int *)&stack0xffffffcc;
  uVar2 = FUN_0047a130(param_1,STR_lir_candy,STR_lir_bathcandy);
  if ((char)uVar2 != '\0') {
    piVar3 = makeFunctionCallbackJob((int *)&local_18,FUN_0047b350);
    puStack_10 = &stack0xffffffd4;
    SequenceJob::append(piVar1,(int *)*piVar3);
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
    puStack_10 = &stack0xffffffc8;
    puVar4 = makeUseJob(&local_18,STR_lir_bathcandy,STR_eat_bathcandy);
    puStack_10 = &stack0xffffffd4;
    SequenceJob::append(piVar1,(int *)*puVar4);
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
    puStack_10 = &stack0xffffffcc;
    piVar3 = makeTrickReactionJob((int *)&local_18);
    puStack_10 = &stack0xffffffd4;
    SequenceJob::append(piVar1,(int *)*piVar3);
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
    puStack_10 = &stack0xffffffc8;
    puVar4 = makeUseJob(&local_18,STR_neighbor,STR_spit);
    puStack_10 = &stack0xffffffd4;
    SequenceJob::append(piVar1,(int *)*puVar4);
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
    piVar3 = FUN_00451de0(&local_18,&STR_lir_bathcandy,&STR_lir_candy);
    if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar3)();
    }
    piVar3 = (int *)*piVar3;
    local_14 = piVar3;
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
    puStack_10 = &stack0xffffffd4;
    piVar5 = makeCallbackJob((int *)&local_18);
    puStack_10 = &stack0xffffffd4;
    SequenceJob::append(piVar1,(int *)*piVar5);
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
    puStack_10 = &stack0xffffffcc;
    uVar2 = Actor::queueJob(param_2,piVar1,param_1,'\0');
    if (piVar3 != (int *)0x0) {
      uVar2 = (**(code **)(*piVar3 + 4))();
    }
    _local_4 = CONCAT31(uStack_3,1);
    if (piVar1 != (int *)0x0) {
      uVar2 = (**(code **)(*piVar1 + 4))();
    }
    return CONCAT31((int3)((uint)uVar2 >> 8),1);
  }
  puStack_10 = &stack0xffffffc8;
  puVar4 = makeUseJob(&local_18,STR_lir_candy,STR_eat_candy);
  puStack_10 = &stack0xffffffd4;
  SequenceJob::append(piVar1,(int *)*puVar4);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  puStack_10 = &stack0xffffffcc;
  uVar6 = Actor::queueJob(param_2,piVar1,param_1,'\0');
  _local_4 = CONCAT31(uStack_3,1);
  if (piVar1 != (int *)0x0) {
    uVar6 = (**(code **)(*piVar1 + 4))();
  }
  return uVar6 & 0xffffff00;
}

// ===== 0x46c0a0  Level_Bath::queuePuddingSequence  (1002 байт)  [high: Level_Bath.cpp:325. 0x46c530: ветви для milkbottle и foambottle с make_pudding либо make_foampudding и repair]
void Level_Bath::queuePuddingSequence(void *param_1,void *param_2)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int *piVar4;
  int *piVar5;
  int *local_14;
  undefined1 *puStack_10;
  
  piVar5 = (int *)0x0;
  uStack_3 = 0;
  piVar1 = makeSequenceJob((int *)&local_14);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  piVar1 = (int *)*piVar1;
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  local_14 = (int *)&stack0xffffffc8;
  uVar2 = FUN_0047a130(param_1,STR_kit_milkbottle,STR_kit_foambottle);
  if ((char)uVar2 == '\0') {
    puStack_10 = &stack0xffffffc4;
    puVar3 = makeUseJob(&local_14,STR_kit_milkbottle,STR_make_pudding);
    puStack_10 = &stack0xffffffd0;
    _local_4 = CONCAT31(uStack_3,0xf);
    SequenceJob::append(piVar1,(int *)*puVar3);
  }
  else {
    piVar5 = makeFunctionCallbackJob((int *)&local_14,FUN_0047b350);
    puStack_10 = &stack0xffffffd0;
    SequenceJob::append(piVar1,(int *)*piVar5);
    if (local_14 != (int *)0x0) {
      (**(code **)(*local_14 + 4))();
    }
    puStack_10 = &stack0xffffffc4;
    puVar3 = makeUseJob(&local_14,STR_kit_foambottle,STR_make_foampudding);
    puStack_10 = &stack0xffffffd0;
    SequenceJob::append(piVar1,(int *)*puVar3);
    if (local_14 != (int *)0x0) {
      (**(code **)(*local_14 + 4))();
    }
    piVar5 = FUN_00451f10(&local_14,&STR_kit_foampudding,&STR_kit);
    if ((undefined4 *)*piVar5 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar5)();
    }
    piVar5 = (int *)*piVar5;
    if (local_14 != (int *)0x0) {
      (**(code **)(*local_14 + 4))();
    }
    puStack_10 = &stack0xffffffd0;
    piVar4 = makeCallbackJob((int *)&local_14);
    puStack_10 = &stack0xffffffd0;
    SequenceJob::append(piVar1,(int *)*piVar4);
    if (local_14 != (int *)0x0) {
      (**(code **)(*local_14 + 4))();
    }
    puStack_10 = &stack0xffffffc8;
    piVar4 = makeTrickReactionJob((int *)&local_14);
    puStack_10 = &stack0xffffffd0;
    SequenceJob::append(piVar1,(int *)*piVar4);
    if (local_14 != (int *)0x0) {
      (**(code **)(*local_14 + 4))();
    }
    puStack_10 = &stack0xffffffc4;
    puVar3 = makeUseJob(&local_14,STR_kit_foampudding,STR_repair);
    puStack_10 = &stack0xffffffd0;
    SequenceJob::append(piVar1,(int *)*puVar3);
    if (local_14 != (int *)0x0) {
      (**(code **)(*local_14 + 4))();
    }
    piVar4 = FUN_00451e80(&local_14,&STR_kit_foampudding);
    _local_4 = CONCAT31(uStack_3,0xb);
    if ((undefined4 *)*piVar4 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar4)();
    }
    if (piVar5 != (int *)0x0) {
      (**(code **)(*piVar5 + 4))();
    }
    piVar4 = (int *)*piVar4;
    if (local_14 != (int *)0x0) {
      (**(code **)(*local_14 + 4))();
    }
    puStack_10 = &stack0xffffffd0;
    piVar5 = makeCallbackJob((int *)&local_14);
    puStack_10 = &stack0xffffffd0;
    SequenceJob::append(piVar1,(int *)*piVar5);
    if (local_14 != (int *)0x0) {
      (**(code **)(*local_14 + 4))();
    }
    piVar5 = FUN_00451de0(&local_14,&STR_kit_foambottle,&STR_kit_milkbottle);
    _local_4 = CONCAT31(uStack_3,0xd);
    if ((undefined4 *)*piVar5 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar5)();
    }
    if (piVar4 != (int *)0x0) {
      (**(code **)(*piVar4 + 4))();
    }
    piVar5 = (int *)*piVar5;
    if (local_14 != (int *)0x0) {
      (**(code **)(*local_14 + 4))();
    }
    puStack_10 = &stack0xffffffd0;
    piVar4 = makeCallbackJob((int *)&local_14);
    puStack_10 = &stack0xffffffd0;
    _local_4 = CONCAT31(uStack_3,0xe);
    SequenceJob::append(piVar1,(int *)*piVar4);
  }
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  puStack_10 = &stack0xffffffc8;
  Actor::queueJob(param_2,piVar1,param_1,'\0');
  if (piVar5 != (int *)0x0) {
    (**(code **)(*piVar5 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,1);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x46c490  create_Level_Bath  (155 байт)  [high: создатель класса из LevelFactory::createLevel]
undefined4 * __cdecl create_Level_Bath(undefined4 *param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(0x18);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    Level_Bath::initFields(piVar1);
    *piVar1 = (int)&PTR_FUN_004e4a30;
    piVar1[5] = 0;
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

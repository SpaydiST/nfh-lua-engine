// LevelFactory::createLevel, начало и конец уровня, джинглы
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x43ab40–0x43bfd0, функций: 23.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x43ab40  World::placeObjectInRoom  (1001 байт)  [high: Level_factory_start.cpp:7. Позиция 0x4e0974, начальная анимация ms и 0x439fe0. SwitchObjectsJobCallback передаёт имя замены и прежнюю комнату; ScriptActors.h:129–136.]
void __thiscall World::placeObjectInRoom(void *this,undefined4 *param_1,undefined4 *param_2)

{
  int *piVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  void *unaff_EBX;
  void *unaff_EBP;
  int unaff_ESI;
  int *piVar5;
  void *unaff_EDI;
  undefined4 *unaff_retaddr;
  int *this_00;
  int *local_30;
  int *local_2c;
  int *local_28;
  int *local_24;
  int *local_20;
  undefined4 uStack_1c;
  undefined1 auStack_18 [4];
  undefined1 uStack_14;
  undefined4 *puStack_10;
  undefined4 *puStack_c;
  int *local_4;
  
  puStack_c = ExceptionList;
  local_28 = (int *)&stack0xffffffbc;
  local_2c = this;
  Level::findGLObject(*(void **)((int)this + 4),&local_30,param_1);
  local_4._0_1_ = 2;
  if (local_30 != (int *)0x0) {
    local_28 = operator_new(0xc);
    if (local_28 == (int *)0x0) {
      local_28 = (int *)0x0;
    }
    else {
      local_28[1] = 0;
      *local_28 = (int)&PTR_FUN_004e728c;
      local_28[2] = 0;
    }
    this_00 = local_28;
    local_24 = local_28;
    if (local_28 != (int *)0x0) {
      (**(code **)*local_28)();
    }
    local_4._0_1_ = 3;
    local_20 = this_00;
    if (this_00 != (int *)0x0) {
      (**(code **)*this_00)();
    }
    if (this_00 != (int *)0x0) {
      (**(code **)(*this_00 + 4))();
    }
    if (param_2 != (undefined4 *)0x0) {
      (**(code **)*param_2)();
    }
    if ((int *)this_00[1] != (int *)0x0) {
      (**(code **)(*(int *)this_00[1] + 4))();
    }
    local_24 = (int *)&stack0xffffffbc;
    this_00[1] = (int)param_2;
    (**(code **)(**(int **)((int)this + 8) + 8))();
    piVar1 = operator_new(0x1c);
    if (piVar1 == (int *)0x0) {
      piVar1 = (int *)0x0;
    }
    else {
      piVar1[1] = 0;
      *piVar1 = (int)&PTR_FUN_004e0968;
      piVar1[6] = 0;
    }
    local_28 = piVar1;
    if (piVar1 != (int *)0x0) {
      (**(code **)*piVar1)();
    }
    puStack_8._0_1_ = 6;
    local_20 = piVar1;
    if (piVar1 != (int *)0x0) {
      (**(code **)*piVar1)();
    }
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 4))();
    }
    *(undefined1 *)(piVar1 + 5) = 1;
    if (unaff_retaddr != (undefined4 *)0x0) {
      (**(code **)*unaff_retaddr)();
    }
    if ((int *)piVar1[1] != (int *)0x0) {
      (**(code **)(*(int *)piVar1[1] + 4))();
    }
    piVar1[1] = (int)unaff_retaddr;
    piVar2 = (int *)GLObject::getPosition(unaff_EBX,(undefined4 *)auStack_18);
    piVar1[2] = *piVar2;
    piVar1[3] = piVar2[1];
    piVar1[4] = (int)param_2;
    (**(code **)(*(int *)local_30[2] + 8))();
    piVar2 = operator_new(0x14);
    if (piVar2 == (int *)0x0) {
      piVar2 = (int *)0x0;
    }
    else {
      piVar2[1] = 0;
      *piVar2 = (int)&PTR_FUN_004e0974;
      piVar2[4] = 0;
    }
    if (piVar2 != (int *)0x0) {
      (**(code **)*piVar2)();
    }
    puStack_c._0_1_ = 9;
    local_2c = piVar2;
    if (piVar2 != (int *)0x0) {
      (**(code **)*piVar2)();
    }
    puStack_c = (undefined4 *)CONCAT31(puStack_c._1_3_,0xb);
    if (piVar2 != (int *)0x0) {
      (**(code **)(*piVar2 + 4))();
    }
    if (unaff_retaddr != (undefined4 *)0x0) {
      (**(code **)*unaff_retaddr)();
    }
    if ((int *)piVar2[1] != (int *)0x0) {
      (**(code **)(*(int *)piVar2[1] + 4))();
    }
    piVar2[1] = (int)unaff_retaddr;
    piVar3 = (int *)GLObject::getPosition(unaff_EBP,&uStack_1c);
    piVar2[2] = *piVar3;
    piVar2[3] = piVar3[1];
    (**(code **)(**(int **)((int)unaff_EBX + 8) + 8))();
    piVar3 = operator_new(8);
    if (piVar3 == (int *)0x0) {
      piVar3 = (int *)0x0;
    }
    else {
      *piVar3 = (int)&PTR_FUN_004e0980;
      piVar3[1] = 0;
    }
    if (piVar3 != (int *)0x0) {
      (**(code **)*piVar3)();
    }
    puStack_10._0_1_ = 0xc;
    local_24 = piVar3;
    if (piVar3 != (int *)0x0) {
      (**(code **)*piVar3)();
    }
    puStack_10 = (undefined4 *)CONCAT31(puStack_10._1_3_,0xe);
    if (piVar3 != (int *)0x0) {
      (**(code **)(*piVar3 + 4))();
    }
    (**(code **)(**(int **)((int)unaff_EBP + 8) + 8))();
    piVar4 = operator_new(0x14);
    piVar5 = (int *)0x0;
    if (piVar4 != (int *)0x0) {
      piVar4[1] = 0;
      piVar4[2] = 0;
      *piVar4 = (int)&PTR_FUN_004e098c;
      piVar4[4] = 0;
      piVar5 = piVar4;
    }
    if (piVar5 != (int *)0x0) {
      (**(code **)*piVar5)();
    }
    uStack_14 = 0xf;
    local_24 = piVar5;
    if (piVar5 != (int *)0x0) {
      (**(code **)*piVar5)();
    }
    uStack_14 = 0x11;
    if (piVar5 != (int *)0x0) {
      (**(code **)(*piVar5 + 4))();
    }
    if (puStack_c != (undefined4 *)0x0) {
      (**(code **)*puStack_c)();
    }
    if ((int *)piVar5[1] != (int *)0x0) {
      (**(code **)(*(int *)piVar5[1] + 4))();
    }
    piVar5[1] = (int)puStack_c;
    if (STR_ms != (undefined4 *)0x0) {
      (**(code **)*STR_ms)();
    }
    if ((int *)piVar5[2] != (int *)0x0) {
      (**(code **)(*(int *)piVar5[2] + 4))();
    }
    piVar5[2] = (int)STR_ms;
    piVar5[3] = 0;
    piVar4 = piVar5;
    (**(code **)(**(int **)(unaff_ESI + 8) + 8))();
    GLObject::setAnimationName(this_00,STR_ms);
    LevelFactory::createLevel(unaff_EDI,puStack_10,puStack_c,(undefined4 *)0x1,piVar4);
    auStack_18[0] = 0xe;
    (**(code **)(*piVar5 + 4))();
    auStack_18[0] = 0xb;
    if (piVar3 != (int *)0x0) {
      (**(code **)(*piVar3 + 4))();
    }
    auStack_18[0] = 8;
    (**(code **)(*piVar2 + 4))();
    auStack_18[0] = 5;
    (**(code **)(*piVar1 + 4))();
    local_4._0_1_ = 2;
    if (local_28 != (int *)0x0) {
      (**(code **)(*local_28 + 4))();
    }
  }
  if (local_30 != (int *)0x0) {
    (**(code **)(*local_30 + 4))();
  }
  return;
}

// ===== 0x43af30  World::tick  (1272 байт)  [high: Level_factory_start.cpp:219. Читает лог либо обрабатывает сообщения; при кадре 0 звучит levelstart. Увеличивает +0x54 и при +0x88 вызывает 0x472390, 0x439cd0, 0x438a80.]
int * __thiscall World::tick(void *this,undefined4 param_1,int *param_2)

{
  undefined4 *puVar1;
  void *this_00;
  undefined1 uVar2;
  char cVar3;
  int *piVar4;
  int *unaff_EBX;
  int *unaff_EBP;
  int *unaff_retaddr;
  int *piStack_28;
  int *piStack_24;
  void *pvStack_20;
  int *local_1c;
  int *local_18;
  int *local_14;
  int *piStack_10;
  
  local_18 = (int *)0x0;
  if (*(int *)((int)this + 0x38) != 0) {
    (**(code **)(**(int **)((int)this + 0xc) + 0x1c))();
    piVar4 = FUN_0044cde0(*(void **)((int)this + 0x38),(int *)&local_14,*(int **)((int)this + 0x54))
    ;
    if ((undefined4 *)*piVar4 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar4)();
    }
    if (*(int **)((int)this + 0xc) != (int *)0x0) {
      (**(code **)(**(int **)((int)this + 0xc) + 4))();
    }
    *(int *)((int)this + 0xc) = *piVar4;
    if (local_14 != (int *)0x0) {
      (**(code **)(*local_14 + 4))();
    }
    if (*(int *)((int)this + 0xc) == 0) {
      piVar4 = operator_new(0x10);
      if (piVar4 == (int *)0x0) {
        piVar4 = (int *)0x0;
      }
      else {
        piVar4[2] = 0;
        *piVar4 = (int)&PTR_FUN_004e0998;
        piVar4[3] = 0;
      }
      local_14 = piVar4;
      if (piVar4 != (int *)0x0) {
        (**(code **)*piVar4)();
      }
      local_4._0_1_ = 3;
      local_1c = piVar4;
      if (piVar4 != (int *)0x0) {
        (**(code **)*piVar4)();
      }
      if (piVar4 != (int *)0x0) {
        (**(code **)(*piVar4 + 4))();
      }
      if (STR_logended_text != (undefined4 *)0x0) {
        (**(code **)*STR_logended_text)();
      }
      if ((int *)piVar4[2] != (int *)0x0) {
        (**(code **)(*(int *)piVar4[2] + 4))();
      }
      piVar4[2] = (int)STR_logended_text;
      local_14 = (int *)&stack0xffffffc4;
      piVar4[1] = 1;
      (**(code **)(**(int **)((int)this + 8) + 8))();
      puVar1 = *(undefined4 **)((int)this + 8);
      *unaff_retaddr = (int)puVar1;
      if (puVar1 != (undefined4 *)0x0) {
        (**(code **)*puVar1)();
      }
      local_1c = (int *)0x1;
      (**(code **)(*piVar4 + 4))();
      return unaff_retaddr;
    }
  }
  local_14 = this;
  local_14 = FUN_004370d0(&local_1c,&local_14);
  local_14 = (int *)*local_14;
  local_4._0_1_ = 6;
  if (local_14 != (int *)0x0) {
    (**(code **)*local_14)();
  }
  local_4._0_1_ = 8;
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  local_1c = (int *)0x0;
  pvStack_20 = (void *)0x0;
  local_4._0_1_ = 9;
  uVar2 = (undefined1)local_4;
  local_4._0_1_ = 9;
  if (*(int *)((int)this + 0x28) != 0) {
    piVar4 = makeGameLogicLogWriter(&piStack_24,(undefined4 *)((int)this + 0x28));
    local_4._0_1_ = 10;
    if ((undefined4 *)*piVar4 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar4)();
    }
    this_00 = (void *)*piVar4;
    local_4._0_1_ = 9;
    pvStack_20 = this_00;
    if (piStack_24 != (int *)0x0) {
      (**(code **)(*piStack_24 + 4))();
    }
    FUN_0043c650(this_00,*(undefined4 *)((int)this + 0x54));
    uVar2 = (undefined1)local_4;
  }
  local_4._0_1_ = uVar2;
  piVar4 = *(int **)((int)this + 0x50);
  if (piVar4 != (int *)0x0) {
    piStack_24 = piVar4;
    (**(code **)*piVar4)();
    piStack_10 = (int *)&stack0xffffffc4;
    local_4._0_1_ = 0xb;
    (**(code **)(*piVar4 + 8))();
    (**(code **)(*piVar4 + 4))();
  }
  createMsgList();
  while (cVar3 = (**(code **)(**(int **)((int)this + 0xc) + 0x10))(), cVar3 == '\0') {
    (**(code **)(**(int **)((int)this + 0xc) + 0xc))();
    if (param_2 != (int *)0x0) {
      (**(code **)(*param_2 + 0x10))();
    }
    if (piStack_24 != (int *)0x0) {
      local_14 = (int *)&stack0xffffffc0;
      (**(code **)(*piStack_28 + 8))();
    }
    local_14 = (int *)&stack0xffffffc0;
    cVar3 = (**(code **)(*piStack_28 + 8))();
    if (cVar3 == '\0') {
      piStack_10 = (int *)&stack0xffffffc4;
      (**(code **)(*piStack_28 + 8))();
    }
    if (piStack_24 != (int *)0x0) {
      (**(code **)(*piStack_24 + 4))();
    }
    piStack_24 = (int *)0x0;
  }
  cVar3 = (**(code **)(*piStack_28 + 0x10))();
  while (cVar3 == '\0') {
    (**(code **)(*piStack_28 + 0xc))();
    local_14 = (int *)&stack0xffffffc0;
    (**(code **)(**(int **)((int)this + 0xc) + 8))();
    if (unaff_EBX != (int *)0x0) {
      (**(code **)(*unaff_EBX + 4))();
    }
    unaff_EBX = (int *)0x0;
    cVar3 = (**(code **)(*unaff_EBP + 0x10))();
  }
  if (*(int *)((int)this + 0x54) == 0) {
    (**(code **)(*(int *)this + 0x28))();
    piStack_10 = (int *)&stack0xffffffc4;
    World::postMusicCue(this,STR_music_jingle_levelstart_mp3);
    piVar4 = operator_new(8);
    if (piVar4 == (int *)0x0) {
      piVar4 = (int *)0x0;
    }
    else {
      *piVar4 = (int)&PTR_FUN_004e09a4;
      piVar4[1] = 0;
    }
    piStack_10 = piVar4;
    if (piVar4 != (int *)0x0) {
      (**(code **)*piVar4)();
    }
    local_4._0_1_ = 0xf;
    piStack_24 = piVar4;
    if (piVar4 != (int *)0x0) {
      (**(code **)*piVar4)();
    }
    local_4._0_1_ = 0x11;
    if (piVar4 != (int *)0x0) {
      (**(code **)(*piVar4 + 4))();
    }
    piStack_10 = (int *)&stack0xffffffc4;
    (**(code **)(**(int **)((int)this + 8) + 8))();
    if (piVar4 != (int *)0x0) {
      (**(code **)(*piVar4 + 4))();
    }
  }
  *(int *)((int)this + 0x54) = *(int *)((int)this + 0x54) + 1;
  if (*(char *)((int)this + 0x88) != '\0') {
    piStack_10 = (int *)&stack0xffffffc4;
    FUN_00472390(*(void **)((int)this + 0x10),this);
    World::update(this);
    World::tickTimers(this);
    if (*(int *)((int)this + 0x48) != 0) {
      piVar4 = operator_new(0x10);
      if (piVar4 == (int *)0x0) {
        piVar4 = (int *)0x0;
      }
      else {
        piVar4[1] = 0;
        *piVar4 = (int)&PTR_FUN_004e7990;
        piVar4[3] = 0;
      }
      piStack_10 = piVar4;
      if (piVar4 != (int *)0x0) {
        (**(code **)*piVar4)();
      }
      local_4._0_1_ = 0x12;
      piStack_24 = piVar4;
      if (piVar4 != (int *)0x0) {
        (**(code **)*piVar4)();
      }
      if (piVar4 != (int *)0x0) {
        (**(code **)(*piVar4 + 4))();
      }
      if (*(undefined4 **)((int)this + 0x48) != (undefined4 *)0x0) {
        (**(code **)**(undefined4 **)((int)this + 0x48))();
      }
      if ((int *)piVar4[1] != (int *)0x0) {
        (**(code **)(*(int *)piVar4[1] + 4))();
      }
      piStack_10 = (int *)&stack0xffffffc4;
      piVar4[1] = *(int *)((int)this + 0x48);
      *(undefined1 *)(piVar4 + 2) = 0;
      (**(code **)(**(int **)((int)this + 8) + 8))();
      (**(code **)(*piVar4 + 4))();
    }
  }
  World::postMusicStateIfDue((int)this);
  piStack_10 = (int *)&stack0xffffffc4;
  (**(code **)(**(int **)((int)this + 8) + 0x18))();
  (**(code **)(**(int **)((int)this + 8) + 0x1c))();
  *unaff_retaddr = (int)unaff_EBX;
  if (unaff_EBX != (int *)0x0) {
    (**(code **)*unaff_EBX)();
  }
  local_1c = (int *)0x1;
  puStack_8._0_1_ = 9;
  if (unaff_EBX != (int *)0x0) {
    (**(code **)(*unaff_EBX + 4))();
  }
  puStack_8._0_1_ = 8;
  if (piStack_24 != (int *)0x0) {
    (**(code **)(*piStack_24 + 4))();
  }
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  return unaff_retaddr;
}

// ===== 0x43b430  makeReplayLog  (109 байт)  [high: Level_factory_start.cpp:464. Создаёт 0x24 байта с vtable 0x4e0ad0. Через 0x43b4d0 попадает в World+0x38, источник кадров 0x44cde0 и метаданных 0x43bd30.]
undefined4 * __fastcall makeReplayLog(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(0x24);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1[2] = 0;
    puVar1[3] = 0;
    puVar1[4] = 0;
    puVar1[5] = 0;
    puVar1[6] = 0;
    puVar1[7] = 0;
    *puVar1 = &PTR_FUN_004e0ad0;
    puVar1[8] = 0;
  }
  *param_1 = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x43b4a0  FUN_0043b4a0  (46 байт)
void __fastcall FUN_0043b4a0(void *param_1)

{
  void *local_4;
  
  local_4 = param_1;
  FUN_00439900(param_1,&local_4,(int *)**(int **)((int)param_1 + 4),*(int **)((int)param_1 + 4));
  _free(*(void **)((int)param_1 + 4));
  *(undefined4 *)((int)param_1 + 4) = 0;
  *(undefined4 *)((int)param_1 + 8) = 0;
  return;
}

// ===== 0x43b4d0  World::loadReplayLog  (249 байт)  [medium: Level_factory_start.cpp:505. Создаёт +0x38, 0x418230 и 0x417e60 связывают XML-ввод; 0x43bd30 забирает ключ и seed, tick читает кадры.]
void __fastcall World::loadReplayLog(int param_1)

{
  int *piVar1;
  int *unaff_ESI;
  int *unaff_EDI;
  int *unaff_retaddr;
  int *piStack_18;
  int *piStack_14;
  int *local_10;
  
  piVar1 = makeReplayLog(&local_10);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if (*(int **)(param_1 + 0x38) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x38) + 4))();
  }
  *(int *)(param_1 + 0x38) = *piVar1;
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  FUN_00418230(&piStack_14);
  local_10 = (int *)&stack0xffffffdc;
  (**(code **)(*piStack_14 + 0xc))();
  piStack_14 = (int *)&stack0xffffffd4;
  FUN_00417e60((int *)&stack0xffffffe4,unaff_retaddr,(void *)0x0);
  piStack_14 = (int *)&stack0xffffffd8;
  (**(code **)(*piStack_18 + 0x10))();
  pvStack_c._0_1_ = 2;
  if (unaff_EDI != (int *)0x0) {
    (**(code **)(*unaff_EDI + 4))();
  }
  if (unaff_ESI != (int *)0x0) {
    (**(code **)(*unaff_ESI + 4))();
  }
  return;
}

// ===== 0x43b5d0  makeScriptQueue  (117 байт)  [high: Level_factory_start.cpp:545. Выделяет 0x2c, вызывает 0x439e80; 0x43b9b0 кладёт результат в +0x10 для обработки в 0x472390.]
undefined4 * __fastcall makeScriptQueue(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(0x2c);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    ScriptQueue::initLists(puVar1);
    *puVar1 = &PTR_FUN_004e0ca8;
    puVar1[10] = 0;
  }
  *param_1 = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x43b650  ScriptQueue::release  (37 байт)  [medium: Level_factory_start.cpp:567. Декремент +0x28 до нуля вызывает деструктор списков 0x439f00 через thunk и освобождение; размер объекта подтверждён 0x43b5d0.]
void __fastcall ScriptQueue::release(void *param_1)

{
  *(int *)((int)param_1 + 0x28) = *(int *)((int)param_1 + 0x28) + -1;
  if ((*(int *)((int)param_1 + 0x28) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_00439f00((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x43b680  FUN_0043b680  (5 байт)
void __fastcall thunk_FUN_00439f00(int param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 uStack_10;
  uint uStack_4;
  
  piVar1 = *(int **)(param_1 + 0x20);
  uStack_4 = 1;
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*piVar1;
  }
  FUN_00438f10((void *)(param_1 + 0x1c),&uStack_10,piVar2,piVar1);
  _free(*(void **)(param_1 + 0x20));
  *(undefined4 *)(param_1 + 0x20) = 0;
  *(undefined4 *)(param_1 + 0x24) = 0;
  piVar1 = *(int **)(param_1 + 0x14);
  uStack_4 = uStack_4 & 0xffffff00;
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*piVar1;
  }
  FUN_00441890((void *)(param_1 + 0x10),&uStack_10,piVar2,piVar1);
  _free(*(void **)(param_1 + 0x14));
  *(undefined4 *)(param_1 + 0x14) = 0;
  *(undefined4 *)(param_1 + 0x18) = 0;
  piVar1 = *(int **)(param_1 + 8);
  uStack_4 = 0xffffffff;
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*piVar1;
  }
  FUN_00438f10((void *)(param_1 + 4),&uStack_10,piVar2,piVar1);
  _free(*(void **)(param_1 + 8));
  *(undefined4 *)(param_1 + 8) = 0;
  *(undefined4 *)(param_1 + 0xc) = 0;
  return;
}

// ===== 0x43b690  FUN_0043b690  (46 байт)
void __fastcall FUN_0043b690(void *param_1)

{
  void *local_4;
  
  local_4 = param_1;
  FUN_00439ac0(param_1,&local_4,(int *)**(int **)((int)param_1 + 4),*(int **)((int)param_1 + 4));
  _free(*(void **)((int)param_1 + 4));
  *(undefined4 *)((int)param_1 + 4) = 0;
  *(undefined4 *)((int)param_1 + 8) = 0;
  return;
}

// ===== 0x43b6c0  FUN_0043b6c0  (46 байт)
void __fastcall FUN_0043b6c0(void *param_1)

{
  void *local_4;
  
  local_4 = param_1;
  FUN_00439b80(param_1,&local_4,(int *)**(int **)((int)param_1 + 4),*(int **)((int)param_1 + 4));
  _free(*(void **)((int)param_1 + 4));
  *(undefined4 *)((int)param_1 + 4) = 0;
  *(undefined4 *)((int)param_1 + 8) = 0;
  return;
}

// ===== 0x43b6f0  Level::initRegistries  (246 байт)  [high: Level_factory_start.cpp:655. Четыре дерева с головами +8/+0x14/+0x20/+0x2c и нулевыми размерами. 0x43b8f0 помещает их в объект уровня.]
undefined4 * __fastcall Level::initRegistries(undefined4 *param_1)

{
  int iVar1;
  undefined1 local_11;
  
  *param_1 = &PTR_LAB_004e6e78;
  *(undefined1 *)(param_1 + 1) = local_11;
  iVar1 = TreeNode::allocate24();
  param_1[2] = iVar1;
  *(undefined1 *)(iVar1 + 0x15) = 1;
  *(undefined4 *)(param_1[2] + 4) = param_1[2];
  *(undefined4 *)param_1[2] = param_1[2];
  *(undefined4 *)(param_1[2] + 8) = param_1[2];
  param_1[3] = 0;
  *(undefined1 *)(param_1 + 4) = local_11;
  iVar1 = TreeNode::allocate24();
  param_1[5] = iVar1;
  *(undefined1 *)(iVar1 + 0x15) = 1;
  *(undefined4 *)(param_1[5] + 4) = param_1[5];
  *(undefined4 *)param_1[5] = param_1[5];
  *(undefined4 *)(param_1[5] + 8) = param_1[5];
  param_1[6] = 0;
  local_4._0_1_ = 1;
  *(undefined1 *)(param_1 + 7) = local_11;
  iVar1 = TreeNode::allocate24();
  param_1[8] = iVar1;
  *(undefined1 *)(iVar1 + 0x15) = 1;
  *(undefined4 *)(param_1[8] + 4) = param_1[8];
  *(undefined4 *)param_1[8] = param_1[8];
  *(undefined4 *)(param_1[8] + 8) = param_1[8];
  param_1[9] = 0;
  *(undefined1 *)(param_1 + 10) = local_11;
  iVar1 = TreeNode::allocate24();
  param_1[0xb] = iVar1;
  *(undefined1 *)(iVar1 + 0x15) = 1;
  *(undefined4 *)(param_1[0xb] + 4) = param_1[0xb];
  *(undefined4 *)param_1[0xb] = param_1[0xb];
  *(undefined4 *)(param_1[0xb] + 8) = param_1[0xb];
  param_1[0xc] = 0;
  return param_1;
}

// ===== 0x43b7f0  Level::destroyRegistries  (238 байт)  [high: Level_factory_start.cpp:699. Уничтожает четыре дерева из 0x43b6f0 в обратном порядке, освобождает головы и сбрасывает размеры; вызывается через 0x43b970.]
void __fastcall Level::destroyRegistries(int param_1)

{
  undefined4 local_10;
  
  FUN_00439a00((void *)(param_1 + 0x28),&local_10,(int *)**(int **)(param_1 + 0x2c),
               *(int **)(param_1 + 0x2c));
  _free(*(void **)(param_1 + 0x2c));
  *(undefined4 *)(param_1 + 0x2c) = 0;
  *(undefined4 *)(param_1 + 0x30) = 0;
  local_4._0_1_ = 1;
  FUN_00439900((void *)(param_1 + 0x1c),&local_10,(int *)**(int **)(param_1 + 0x20),
               *(int **)(param_1 + 0x20));
  _free(*(void **)(param_1 + 0x20));
  *(undefined4 *)(param_1 + 0x20) = 0;
  *(undefined4 *)(param_1 + 0x24) = 0;
  FUN_00439b80((void *)(param_1 + 0x10),&local_10,(int *)**(int **)(param_1 + 0x14),
               *(int **)(param_1 + 0x14));
  _free(*(void **)(param_1 + 0x14));
  *(undefined4 *)(param_1 + 0x14) = 0;
  *(undefined4 *)(param_1 + 0x18) = 0;
  FUN_00439ac0((void *)(param_1 + 4),&local_10,(int *)**(int **)(param_1 + 8),*(int **)(param_1 + 8)
              );
  _free(*(void **)(param_1 + 8));
  *(undefined4 *)(param_1 + 8) = 0;
  *(undefined4 *)(param_1 + 0xc) = 0;
  return;
}

// ===== 0x43b8e0  Level::addRef  (11 байт)  [medium: Level_factory_start.cpp:729. Инкремент счётчика +0x34; парный декремент в 0x43b970, инициализация нулём в 0x43b8f0.]
void __fastcall Level::addRef(int param_1)

{
  *(int *)(param_1 + 0x34) = *(int *)(param_1 + 0x34) + 1;
  return;
}

// ===== 0x43b8f0  makeLevel  (117 байт)  [high: Level_factory_start.cpp:737. Выделяет 0x38, инициализирует четыре дерева, vtable 0x4e0cb0; результат 0x43b9b0 кладёт в World+4 для поиска объектов и комнат.]
undefined4 * __fastcall makeLevel(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(0x38);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    Level::initRegistries(puVar1);
    *puVar1 = &PTR_FUN_004e0cb0;
    puVar1[0xd] = 0;
  }
  *param_1 = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x43b970  Level::release  (37 байт)  [medium: Level_factory_start.cpp:759. Декремент +0x34, при нуле вызов 0x43b7f0 через thunk и освобождение; 0x43b8f0 создаёт ссылку.]
void __fastcall Level::release(void *param_1)

{
  *(int *)((int)param_1 + 0x34) = *(int *)((int)param_1 + 0x34) + -1;
  if ((*(int *)((int)param_1 + 0x34) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_0043b7f0((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x43b9a0  FUN_0043b9a0  (5 байт)
void __fastcall thunk_FUN_0043b7f0(int param_1)

{
  undefined4 uStack_10;
  int iStack_4;
  
  iStack_4 = 2;
  FUN_00439a00((void *)(param_1 + 0x28),&uStack_10,(int *)**(int **)(param_1 + 0x2c),
               *(int **)(param_1 + 0x2c));
  _free(*(void **)(param_1 + 0x2c));
  *(undefined4 *)(param_1 + 0x2c) = 0;
  *(undefined4 *)(param_1 + 0x30) = 0;
  iStack_4._0_1_ = 1;
  FUN_00439900((void *)(param_1 + 0x1c),&uStack_10,(int *)**(int **)(param_1 + 0x20),
               *(int **)(param_1 + 0x20));
  _free(*(void **)(param_1 + 0x20));
  *(undefined4 *)(param_1 + 0x20) = 0;
  *(undefined4 *)(param_1 + 0x24) = 0;
  iStack_4 = (uint)iStack_4._1_3_ << 8;
  FUN_00439b80((void *)(param_1 + 0x10),&uStack_10,(int *)**(int **)(param_1 + 0x14),
               *(int **)(param_1 + 0x14));
  _free(*(void **)(param_1 + 0x14));
  *(undefined4 *)(param_1 + 0x14) = 0;
  *(undefined4 *)(param_1 + 0x18) = 0;
  iStack_4 = 0xffffffff;
  FUN_00439ac0((void *)(param_1 + 4),&uStack_10,(int *)**(int **)(param_1 + 8),
               *(int **)(param_1 + 8));
  _free(*(void **)(param_1 + 8));
  *(undefined4 *)(param_1 + 8) = 0;
  *(undefined4 *)(param_1 + 0xc) = 0;
  return;
}

// ===== 0x43b9b0  World::initCommon  (467 байт)  [high: Level_factory_start.cpp:805. Оба конструктора создают здесь уровень, две очереди сообщений и очередь скриптов; сбрасываются режим, прогресс и часы, +0x84 = 120.]
void __thiscall World::initCommon(void *this,undefined4 *param_1)

{
  int *piVar1;
  int *local_10;
  
  *(undefined1 *)((int)this + 0x8b) = 1;
  *(undefined1 *)((int)this + 0x4c) = 0;
  local_10 = this;
  piVar1 = makeLevel(&local_10);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if (*(int **)((int)this + 4) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 4) + 4))();
  }
  *(int *)((int)this + 4) = *piVar1;
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  piVar1 = (int *)createMsgList();
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if (*(int **)((int)this + 8) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 8) + 4))();
  }
  *(int *)((int)this + 8) = *piVar1;
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  piVar1 = (int *)createMsgList();
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if (*(int **)((int)this + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0xc) + 4))();
  }
  *(int *)((int)this + 0xc) = *piVar1;
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  piVar1 = makeScriptQueue(&local_10);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if (*(int **)((int)this + 0x10) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x10) + 4))();
  }
  *(int *)((int)this + 0x10) = *piVar1;
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  *(undefined4 *)((int)this + 0x58) = 0;
  *(undefined4 *)((int)this + 0x5c) = 0;
  *(undefined4 *)((int)this + 0x54) = 0;
  *(undefined4 *)((int)this + 0x60) = 0;
  *(undefined4 *)((int)this + 100) = 0;
  *(undefined4 *)((int)this + 0x6c) = 0;
  *(undefined4 *)((int)this + 0x70) = 0;
  *(undefined4 *)((int)this + 0x74) = 0;
  *(undefined4 *)((int)this + 0x78) = 0;
  *(undefined4 *)((int)this + 0x84) = 0x78;
  *(undefined1 *)((int)this + 0x7c) = 0;
  if (STR_normal != (undefined4 *)0x0) {
    (**(code **)*STR_normal)();
  }
  if (*(int **)((int)this + 0x3c) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x3c) + 4))();
  }
  *(undefined4 **)((int)this + 0x3c) = STR_normal;
  *(undefined4 *)((int)this + 0x80) = 0;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x18) + 4))();
  }
  *(undefined4 **)((int)this + 0x18) = param_1;
  *(undefined1 *)((int)this + 0x88) = 0;
  *(undefined1 *)((int)this + 0x89) = 0;
  *(undefined1 *)((int)this + 0x8a) = 0;
  if (*(int **)((int)this + 0x50) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x50) + 4))();
  }
  *(undefined4 *)((int)this + 0x50) = 0;
  *(undefined4 *)((int)this + 0x44) = 0;
  return;
}

// ===== 0x43bb90  World::constructFromLevel  (406 байт)  [high: Level_factory_start.cpp:896. vtable 0x4e0a78, ключ из аргумента в +0x68, 0x4357b0, 0x4360f0 и GetTickCount для seed в отличие от 0x43bd30.]
/* WARNING: Removing unreachable block (ram,0x0043bcd4) */

undefined4 * __thiscall
World::constructFromLevel(void *this,undefined4 *param_1,undefined4 *param_2,int *param_3,undefined4 param_4,
            undefined4 *param_5)

{
  undefined4 uVar1;
  int *piVar2;
  undefined1 *puVar3;
  undefined1 *puStack_10;
  
  *(undefined ***)this = &PTR_LAB_004e0a78;
  *(undefined4 *)((int)this + 4) = 0;
  *(undefined4 *)((int)this + 8) = 0;
  *(undefined4 *)((int)this + 0xc) = 0;
  *(undefined4 *)((int)this + 0x10) = 0;
  *(undefined4 *)((int)this + 0x14) = 0;
  *(undefined4 *)((int)this + 0x18) = 0;
  *(undefined4 *)((int)this + 0x1c) = 0;
  *(undefined4 *)((int)this + 0x20) = 0;
  *(undefined4 *)((int)this + 0x24) = 0;
  *(undefined4 *)((int)this + 0x28) = 0;
  uStack_3 = 0;
  uVar1 = FUN_00441090();
  *(undefined4 *)((int)this + 0x30) = uVar1;
  *(undefined4 *)((int)this + 0x34) = 0;
  *(undefined4 *)((int)this + 0x38) = 0;
  *(undefined4 *)((int)this + 0x3c) = 0;
  *(undefined4 *)((int)this + 0x40) = 0;
  *(undefined4 *)((int)this + 0x48) = 0;
  *(undefined4 *)((int)this + 0x50) = 0;
  *(undefined4 *)((int)this + 0x68) = 0;
  FUN_004198d0((undefined4 *)((int)this + 0x8c));
  _local_4 = CONCAT31(uStack_3,0x16);
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 0x24) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x24) + 4))();
  }
  *(undefined4 **)((int)this + 0x24) = param_1;
  if (param_5 != (undefined4 *)0x0) {
    (**(code **)*param_5)();
  }
  if (*(int **)((int)this + 0x1c) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x1c) + 4))();
  }
  *(undefined4 **)((int)this + 0x1c) = param_5;
  World::initCommon(this,param_3);
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
  }
  if (*(int **)((int)this + 0x68) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x68) + 4))();
  }
  *(undefined4 **)((int)this + 0x68) = param_2;
  if (*(char *)((int)param_5 + 5) == '\0') {
    uVar1 = 0;
  }
  else {
    piVar2 = (int *)(**(code **)(*param_3 + 0x10))();
    uVar1 = *(undefined4 *)(*piVar2 + 0x20);
  }
  puStack_10 = &stack0xffffffd4;
  FUN_004357b0(this,uVar1);
  World::loadTricksXml((int)this);
  puVar3 = (undefined1 *)GetTickCount();
  (*(code *)**(undefined4 **)((int)this + 0x8c))();
  if (param_3 != (int *)0x0) {
    World::beginLogicLog(this,param_3,puVar3);
  }
  return this;
}

// ===== 0x43bd30  World::constructFromReplay  (457 байт)  [high: Level_factory_start.cpp:972. После 0x43b4d0 читает ключ +0x18 и seed +0x1c из +0x38. Тот же 0x4360f0, что в обычном конструкторе.]
undefined4 * __thiscall
World::constructFromReplay(void *this,undefined4 *param_1,undefined4 param_2,int *param_3,undefined4 param_4,
            undefined4 *param_5)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int *piVar3;
  uint extraout_EDX;
  int *piStack_1c;
  int *local_18;
  undefined1 *local_14;
  undefined1 *puStack_10;
  
  local_18 = (int *)0x0;
  *(undefined ***)this = &PTR_LAB_004e0a78;
  *(undefined4 *)((int)this + 4) = 0;
  *(undefined4 *)((int)this + 8) = 0;
  *(undefined4 *)((int)this + 0xc) = 0;
  *(undefined4 *)((int)this + 0x10) = 0;
  *(undefined4 *)((int)this + 0x14) = 0;
  *(undefined4 *)((int)this + 0x18) = 0;
  *(undefined4 *)((int)this + 0x1c) = 0;
  *(undefined4 *)((int)this + 0x20) = 0;
  *(undefined4 *)((int)this + 0x24) = 0;
  *(undefined4 *)((int)this + 0x28) = 0;
  uStack_3 = 0;
  local_14 = this;
  uVar2 = FUN_00441090();
  *(undefined4 *)((int)this + 0x30) = uVar2;
  *(undefined4 *)((int)this + 0x34) = 0;
  *(undefined4 *)((int)this + 0x38) = 0;
  *(undefined4 *)((int)this + 0x3c) = 0;
  *(undefined4 *)((int)this + 0x40) = 0;
  *(undefined4 *)((int)this + 0x48) = 0;
  *(undefined4 *)((int)this + 0x50) = 0;
  *(undefined4 *)((int)this + 0x68) = 0;
  FUN_004198d0((undefined4 *)((int)this + 0x8c));
  _local_4 = CONCAT31(uStack_3,0x16);
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 0x24) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x24) + 4))();
  }
  *(undefined4 **)((int)this + 0x24) = param_1;
  if (param_5 != (undefined4 *)0x0) {
    (**(code **)*param_5)();
  }
  if (*(int **)((int)this + 0x1c) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x1c) + 4))();
  }
  puStack_10 = &stack0xffffffd0;
  *(undefined4 **)((int)this + 0x1c) = param_5;
  World::initCommon(this,param_3);
  puStack_10 = &stack0xffffffd0;
  World::loadReplayLog((int)this);
  piVar3 = RefField::copyAt18(*(void **)((int)this + 0x38),(int *)&piStack_1c);
  _local_4 = CONCAT31(uStack_3,0x17);
  if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar3)();
  }
  if (*(int **)((int)this + 0x68) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x68) + 4))();
  }
  *(int *)((int)this + 0x68) = *piVar3;
  _local_4 = CONCAT31(uStack_3,0x16);
  if (piStack_1c != (int *)0x0) {
    (**(code **)(*piStack_1c + 4))();
  }
  puVar1 = *(undefined1 **)(*(int *)((int)this + 0x38) + 0x1c);
  if (*(char *)((int)param_5 + 5) == '\0') {
    uVar2 = 0;
  }
  else {
    puStack_10 = &stack0xffffffd0;
    piVar3 = (int *)(**(code **)(*param_3 + 0x10))();
    uVar2 = *(undefined4 *)(*piVar3 + 0x20);
  }
  FUN_004357b0(this,uVar2);
  if (((extraout_EDX & 1) != 0) && (local_18 != (int *)0x0)) {
    (**(code **)(*local_18 + 4))();
  }
  World::loadTricksXml((int)this);
  (*(code *)**(undefined4 **)((int)this + 0x8c))();
  if (param_3 != (int *)0x0) {
    local_14 = &stack0xffffffc8;
    World::beginLogicLog(this,param_3,puVar1);
  }
  return this;
}

// ===== 0x43bf00  RefWorld::constructFromLevel  (109 байт)  [high: Level_factory_start.cpp:1065. Обёртка 0x43bb90: vtable 0x4e0cb8, refcount +0x98 = 0. Выделение 0x9c в 0x43c040.]
undefined4 * __thiscall
RefWorld::constructFromLevel(void *this,undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,
            undefined4 *param_4,undefined4 *param_5)

{
  World::constructFromLevel(this,(undefined4 *)*param_1,(undefined4 *)*param_2,(int *)*param_3,*param_4,
               (undefined4 *)*param_5);
  *(undefined ***)this = &PTR_LAB_004e0cb8;
  *(undefined4 *)((int)this + 0x98) = 0;
  return this;
}

// ===== 0x43bf90  RefWorld::release  (46 байт)  [high: Level_factory_start.cpp:1078. Декремент +0x98, при нуле thunk 0x439600 и освобождение; соответствует обеим обёрткам 0x43bf00 и 0x43bfd0.]
void __fastcall RefWorld::release(undefined4 *param_1)

{
  param_1[0x26] = param_1[0x26] + -1;
  if ((param_1[0x26] == 0) && (param_1 != (undefined4 *)0x0)) {
    thunk_FUN_00439600(param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x43bfc0  FUN_0043bfc0  (5 байт)
void __fastcall thunk_FUN_00439600(undefined4 *param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 uStack_10;
  int iStack_4;
  
  *param_1 = &PTR_LAB_004e0a78;
  iStack_4 = 0x10;
  FUN_004196e0(param_1 + 0x23);
  iStack_4._0_1_ = 0xf;
  if ((int *)param_1[0x1a] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0x1a] + 4))();
  }
  param_1[0x1a] = 0;
  iStack_4._0_1_ = 0xe;
  if ((int *)param_1[0x14] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0x14] + 4))();
  }
  param_1[0x14] = 0;
  iStack_4._0_1_ = 0xd;
  if ((int *)param_1[0x12] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0x12] + 4))();
  }
  param_1[0x12] = 0;
  iStack_4._0_1_ = 0xc;
  if ((int *)param_1[0x10] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0x10] + 4))();
  }
  param_1[0x10] = 0;
  iStack_4._0_1_ = 0xb;
  if ((int *)param_1[0xf] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0xf] + 4))();
  }
  param_1[0xf] = 0;
  iStack_4._0_1_ = 10;
  if ((int *)param_1[0xe] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0xe] + 4))();
  }
  param_1[0xe] = 0;
  piVar1 = (int *)param_1[0xc];
  iStack_4._0_1_ = 9;
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*piVar1;
  }
  FUN_00441890(param_1 + 0xb,&uStack_10,piVar2,piVar1);
  _free((void *)param_1[0xc]);
  param_1[0xc] = 0;
  param_1[0xd] = 0;
  iStack_4._0_1_ = 8;
  if ((int *)param_1[10] != (int *)0x0) {
    (**(code **)(*(int *)param_1[10] + 4))();
  }
  param_1[10] = 0;
  iStack_4._0_1_ = 7;
  if ((int *)param_1[9] != (int *)0x0) {
    (**(code **)(*(int *)param_1[9] + 4))();
  }
  param_1[9] = 0;
  iStack_4._0_1_ = 6;
  if ((int *)param_1[8] != (int *)0x0) {
    (**(code **)(*(int *)param_1[8] + 4))();
  }
  param_1[8] = 0;
  iStack_4._0_1_ = 5;
  if ((int *)param_1[7] != (int *)0x0) {
    (**(code **)(*(int *)param_1[7] + 4))();
  }
  param_1[7] = 0;
  iStack_4._0_1_ = 4;
  if ((int *)param_1[6] != (int *)0x0) {
    (**(code **)(*(int *)param_1[6] + 4))();
  }
  param_1[6] = 0;
  iStack_4._0_1_ = 3;
  if ((int *)param_1[5] != (int *)0x0) {
    (**(code **)(*(int *)param_1[5] + 4))();
  }
  param_1[5] = 0;
  iStack_4._0_1_ = 2;
  if ((int *)param_1[4] != (int *)0x0) {
    (**(code **)(*(int *)param_1[4] + 4))();
  }
  param_1[4] = 0;
  iStack_4._0_1_ = 1;
  if ((int *)param_1[3] != (int *)0x0) {
    (**(code **)(*(int *)param_1[3] + 4))();
  }
  param_1[3] = 0;
  iStack_4 = (uint)iStack_4._1_3_ << 8;
  if ((int *)param_1[2] != (int *)0x0) {
    (**(code **)(*(int *)param_1[2] + 4))();
  }
  param_1[2] = 0;
  iStack_4 = 0xffffffff;
  if ((int *)param_1[1] != (int *)0x0) {
    (**(code **)(*(int *)param_1[1] + 4))();
  }
  param_1[1] = 0;
  return;
}

// ===== 0x43bfd0  RefWorld::constructFromReplay  (109 байт)  [high: Level_factory_start.cpp:1197. Обёртка 0x43bd30: vtable 0x4e0cb8, refcount +0x98 = 0. Выделение 0x9c в 0x43c0d0.]
undefined4 * __thiscall
RefWorld::constructFromReplay(void *this,undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,
            undefined4 *param_4,undefined4 *param_5)

{
  World::constructFromReplay(this,(undefined4 *)*param_1,*param_2,(int *)*param_3,*param_4,(undefined4 *)*param_5)
  ;
  *(undefined ***)this = &PTR_LAB_004e0cb8;
  *(undefined4 *)((int)this + 0x98) = 0;
  return this;
}

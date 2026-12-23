// Ядро Level: действия, трюки, ИИ соседа, задачи
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x43e520–0x4509e0, функций: 394.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x43e520  FUN_0043e520  (29 байт)
void __cdecl FUN_0043e520(int param_1)

{
  char cVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 8);
  cVar1 = *(char *)(iVar2 + 0x3d);
  while (cVar1 == '\0') {
    iVar2 = *(int *)(iVar2 + 8);
    cVar1 = *(char *)(iVar2 + 0x3d);
  }
  return;
}

// ===== 0x43e540  FUN_0043e540  (28 байт)
void __cdecl FUN_0043e540(int *param_1)

{
  char cVar1;
  int *piVar2;
  
  piVar2 = (int *)*param_1;
  cVar1 = *(char *)((int)piVar2 + 0x3d);
  while (cVar1 == '\0') {
    piVar2 = (int *)*piVar2;
    cVar1 = *(char *)((int)piVar2 + 0x3d);
  }
  return;
}

// ===== 0x43e560  FUN_0043e560  (89 байт)
void __thiscall FUN_0043e560(void *this,int *param_1)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = *param_1;
  *param_1 = *(int *)(iVar1 + 8);
  if (*(char *)(*(int *)(iVar1 + 8) + 0x3d) == '\0') {
    *(int **)(*(int *)(iVar1 + 8) + 4) = param_1;
  }
  *(int *)(iVar1 + 4) = param_1[1];
  if (param_1 == *(int **)(*(int *)((int)this + 4) + 4)) {
    *(int *)(*(int *)((int)this + 4) + 4) = iVar1;
    *(int **)(iVar1 + 8) = param_1;
    param_1[1] = iVar1;
    return;
  }
  piVar2 = (int *)param_1[1];
  if (param_1 == (int *)piVar2[2]) {
    piVar2[2] = iVar1;
    *(int **)(iVar1 + 8) = param_1;
    param_1[1] = iVar1;
    return;
  }
  *piVar2 = iVar1;
  *(int **)(iVar1 + 8) = param_1;
  param_1[1] = iVar1;
  return;
}

// ===== 0x43e5c0  FUN_0043e5c0  (89 байт)
void __thiscall FUN_0043e5c0(void *this,int *param_1)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = *param_1;
  *param_1 = *(int *)(iVar1 + 8);
  if (*(char *)(*(int *)(iVar1 + 8) + 0x15) == '\0') {
    *(int **)(*(int *)(iVar1 + 8) + 4) = param_1;
  }
  *(int *)(iVar1 + 4) = param_1[1];
  if (param_1 == *(int **)(*(int *)((int)this + 4) + 4)) {
    *(int *)(*(int *)((int)this + 4) + 4) = iVar1;
    *(int **)(iVar1 + 8) = param_1;
    param_1[1] = iVar1;
    return;
  }
  piVar2 = (int *)param_1[1];
  if (param_1 == (int *)piVar2[2]) {
    piVar2[2] = iVar1;
    *(int **)(iVar1 + 8) = param_1;
    param_1[1] = iVar1;
    return;
  }
  *piVar2 = iVar1;
  *(int **)(iVar1 + 8) = param_1;
  param_1[1] = iVar1;
  return;
}

// ===== 0x43e620  FUN_0043e620  (29 байт)
void __cdecl FUN_0043e620(int param_1)

{
  char cVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 8);
  cVar1 = *(char *)(iVar2 + 0x1d);
  while (cVar1 == '\0') {
    iVar2 = *(int *)(iVar2 + 8);
    cVar1 = *(char *)(iVar2 + 0x1d);
  }
  return;
}

// ===== 0x43e640  FUN_0043e640  (28 байт)
void __cdecl FUN_0043e640(int *param_1)

{
  char cVar1;
  int *piVar2;
  
  piVar2 = (int *)*param_1;
  cVar1 = *(char *)((int)piVar2 + 0x1d);
  while (cVar1 == '\0') {
    piVar2 = (int *)*piVar2;
    cVar1 = *(char *)((int)piVar2 + 0x1d);
  }
  return;
}

// ===== 0x43e660  FUN_0043e660  (89 байт)
void __thiscall FUN_0043e660(void *this,int *param_1)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = *param_1;
  *param_1 = *(int *)(iVar1 + 8);
  if (*(char *)(*(int *)(iVar1 + 8) + 0x1d) == '\0') {
    *(int **)(*(int *)(iVar1 + 8) + 4) = param_1;
  }
  *(int *)(iVar1 + 4) = param_1[1];
  if (param_1 == *(int **)(*(int *)((int)this + 4) + 4)) {
    *(int *)(*(int *)((int)this + 4) + 4) = iVar1;
    *(int **)(iVar1 + 8) = param_1;
    param_1[1] = iVar1;
    return;
  }
  piVar2 = (int *)param_1[1];
  if (param_1 == (int *)piVar2[2]) {
    piVar2[2] = iVar1;
    *(int **)(iVar1 + 8) = param_1;
    param_1[1] = iVar1;
    return;
  }
  *piVar2 = iVar1;
  *(int **)(iVar1 + 8) = param_1;
  param_1[1] = iVar1;
  return;
}

// ===== 0x43e6c0  FUN_0043e6c0  (87 байт)
void __fastcall FUN_0043e6c0(int *param_1)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  
  iVar2 = *param_1;
  if (*(char *)(iVar2 + 0x19) == '\0') {
    piVar3 = *(int **)(iVar2 + 8);
    if (*(char *)((int)piVar3 + 0x19) == '\0') {
      cVar1 = *(char *)(*piVar3 + 0x19);
      piVar4 = (int *)*piVar3;
      while (cVar1 == '\0') {
        cVar1 = *(char *)(*piVar4 + 0x19);
        piVar3 = piVar4;
        piVar4 = (int *)*piVar4;
      }
      *param_1 = (int)piVar3;
      return;
    }
    iVar2 = *(int *)(iVar2 + 4);
    cVar1 = *(char *)(iVar2 + 0x19);
    while ((cVar1 == '\0' && (*param_1 == *(int *)(iVar2 + 8)))) {
      *param_1 = iVar2;
      iVar2 = *(int *)(iVar2 + 4);
      cVar1 = *(char *)(iVar2 + 0x19);
    }
    *param_1 = iVar2;
  }
  return;
}

// ===== 0x43e720  FUN_0043e720  (87 байт)
void __fastcall FUN_0043e720(int *param_1)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  
  iVar2 = *param_1;
  if (*(char *)(iVar2 + 0x3d) == '\0') {
    piVar3 = *(int **)(iVar2 + 8);
    if (*(char *)((int)piVar3 + 0x3d) == '\0') {
      cVar1 = *(char *)(*piVar3 + 0x3d);
      piVar4 = (int *)*piVar3;
      while (cVar1 == '\0') {
        cVar1 = *(char *)(*piVar4 + 0x3d);
        piVar3 = piVar4;
        piVar4 = (int *)*piVar4;
      }
      *param_1 = (int)piVar3;
      return;
    }
    iVar2 = *(int *)(iVar2 + 4);
    cVar1 = *(char *)(iVar2 + 0x3d);
    while ((cVar1 == '\0' && (*param_1 == *(int *)(iVar2 + 8)))) {
      *param_1 = iVar2;
      iVar2 = *(int *)(iVar2 + 4);
      cVar1 = *(char *)(iVar2 + 0x3d);
    }
    *param_1 = iVar2;
  }
  return;
}

// ===== 0x43e780  FUN_0043e780  (87 байт)
void __fastcall FUN_0043e780(int *param_1)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  
  iVar2 = *param_1;
  if (*(char *)(iVar2 + 0x1d) == '\0') {
    piVar3 = *(int **)(iVar2 + 8);
    if (*(char *)((int)piVar3 + 0x1d) == '\0') {
      cVar1 = *(char *)(*piVar3 + 0x1d);
      piVar4 = (int *)*piVar3;
      while (cVar1 == '\0') {
        cVar1 = *(char *)(*piVar4 + 0x1d);
        piVar3 = piVar4;
        piVar4 = (int *)*piVar4;
      }
      *param_1 = (int)piVar3;
      return;
    }
    iVar2 = *(int *)(iVar2 + 4);
    cVar1 = *(char *)(iVar2 + 0x1d);
    while ((cVar1 == '\0' && (*param_1 == *(int *)(iVar2 + 8)))) {
      *param_1 = iVar2;
      iVar2 = *(int *)(iVar2 + 4);
      cVar1 = *(char *)(iVar2 + 0x1d);
    }
    *param_1 = iVar2;
  }
  return;
}

// ===== 0x43e7e0  FUN_0043e7e0  (34 байт)
undefined4 * __thiscall FUN_0043e7e0(void *this,int *param_1)

{
  *(int **)this = param_1;
  if ((int *)*param_1 != (int *)0x0) {
    (**(code **)(*(int *)*param_1 + 4))();
  }
  *param_1 = 0;
  return this;
}

// ===== 0x43e810  FUN_0043e810  (85 байт)
void __thiscall FUN_0043e810(void *this,int param_1)

{
  int *piVar1;
  int *piVar2;
  
  piVar1 = *(int **)(param_1 + 8);
  *(int *)(param_1 + 8) = *piVar1;
  if (*(char *)(*piVar1 + 0x19) == '\0') {
    *(int *)(*piVar1 + 4) = param_1;
  }
  piVar1[1] = *(int *)(param_1 + 4);
  if (param_1 == *(int *)(*(int *)((int)this + 4) + 4)) {
    *(int **)(*(int *)((int)this + 4) + 4) = piVar1;
    *piVar1 = param_1;
    *(int **)(param_1 + 4) = piVar1;
    return;
  }
  piVar2 = *(int **)(param_1 + 4);
  if (param_1 == *piVar2) {
    *piVar2 = (int)piVar1;
    *piVar1 = param_1;
    *(int **)(param_1 + 4) = piVar1;
    return;
  }
  piVar2[2] = (int)piVar1;
  *piVar1 = param_1;
  *(int **)(param_1 + 4) = piVar1;
  return;
}

// ===== 0x43e870  FUN_0043e870  (85 байт)
void __thiscall FUN_0043e870(void *this,int param_1)

{
  int *piVar1;
  int *piVar2;
  
  piVar1 = *(int **)(param_1 + 8);
  *(int *)(param_1 + 8) = *piVar1;
  if (*(char *)(*piVar1 + 0x3d) == '\0') {
    *(int *)(*piVar1 + 4) = param_1;
  }
  piVar1[1] = *(int *)(param_1 + 4);
  if (param_1 == *(int *)(*(int *)((int)this + 4) + 4)) {
    *(int **)(*(int *)((int)this + 4) + 4) = piVar1;
    *piVar1 = param_1;
    *(int **)(param_1 + 4) = piVar1;
    return;
  }
  piVar2 = *(int **)(param_1 + 4);
  if (param_1 == *piVar2) {
    *piVar2 = (int)piVar1;
    *piVar1 = param_1;
    *(int **)(param_1 + 4) = piVar1;
    return;
  }
  piVar2[2] = (int)piVar1;
  *piVar1 = param_1;
  *(int **)(param_1 + 4) = piVar1;
  return;
}

// ===== 0x43e8d0  FUN_0043e8d0  (85 байт)
void __thiscall FUN_0043e8d0(void *this,int param_1)

{
  int *piVar1;
  int *piVar2;
  
  piVar1 = *(int **)(param_1 + 8);
  *(int *)(param_1 + 8) = *piVar1;
  if (*(char *)(*piVar1 + 0x15) == '\0') {
    *(int *)(*piVar1 + 4) = param_1;
  }
  piVar1[1] = *(int *)(param_1 + 4);
  if (param_1 == *(int *)(*(int *)((int)this + 4) + 4)) {
    *(int **)(*(int *)((int)this + 4) + 4) = piVar1;
    *piVar1 = param_1;
    *(int **)(param_1 + 4) = piVar1;
    return;
  }
  piVar2 = *(int **)(param_1 + 4);
  if (param_1 == *piVar2) {
    *piVar2 = (int)piVar1;
    *piVar1 = param_1;
    *(int **)(param_1 + 4) = piVar1;
    return;
  }
  piVar2[2] = (int)piVar1;
  *piVar1 = param_1;
  *(int **)(param_1 + 4) = piVar1;
  return;
}

// ===== 0x43e930  FUN_0043e930  (85 байт)
void __thiscall FUN_0043e930(void *this,int param_1)

{
  int *piVar1;
  int *piVar2;
  
  piVar1 = *(int **)(param_1 + 8);
  *(int *)(param_1 + 8) = *piVar1;
  if (*(char *)(*piVar1 + 0x1d) == '\0') {
    *(int *)(*piVar1 + 4) = param_1;
  }
  piVar1[1] = *(int *)(param_1 + 4);
  if (param_1 == *(int *)(*(int *)((int)this + 4) + 4)) {
    *(int **)(*(int *)((int)this + 4) + 4) = piVar1;
    *piVar1 = param_1;
    *(int **)(param_1 + 4) = piVar1;
    return;
  }
  piVar2 = *(int **)(param_1 + 4);
  if (param_1 == *piVar2) {
    *piVar2 = (int)piVar1;
    *piVar1 = param_1;
    *(int **)(param_1 + 4) = piVar1;
    return;
  }
  piVar2[2] = (int)piVar1;
  *piVar1 = param_1;
  *(int **)(param_1 + 4) = piVar1;
  return;
}

// ===== 0x43e990  FUN_0043e990  (68 байт)
void FUN_0043e990(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x98))();
  return;
}

// ===== 0x43e9e0  FUN_0043e9e0  (111 байт)
undefined4 * __thiscall FUN_0043e9e0(void *this,undefined4 *param_1)

{
  
  *(undefined ***)this = &PTR_LAB_004e1638;
  *(undefined4 *)((int)this + 4) = 0;
  *(undefined4 *)((int)this + 8) = 0;
  *(undefined4 *)((int)this + 0xc) = 0;
  *(undefined4 *)((int)this + 0x14) = 0;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 0x14) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x14) + 4))();
  }
  *(undefined4 **)((int)this + 0x14) = param_1;
  return this;
}

// ===== 0x43ea50  LevelScript::onAddObject  (233 байт)  [high: Level_core_neighbor_ai.cpp:444. L444: Имя из +4 и координаты из +8 идут в 0x448bf0 и 0x444670; видимость +0x14 соответствует 0x43c780]
undefined4 __thiscall LevelScript::onAddObject(void *this,int param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int *unaff_EDI;
  undefined4 *puVar3;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  local_10 = &stack0xffffffdc;
  puVar3 = *(undefined4 **)(param_1 + 4);
  local_4._0_1_ = 1;
  local_4._1_3_ = 0;
  piVar1 = FUN_00418130(*(void **)((int)this + 0x14),(int *)&local_14);
  local_4._0_1_ = 3;
  Level::findGLObject((void *)*piVar1,&local_18,puVar3);
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  local_14 = (int *)0x0;
  if (local_18 == (int *)0x0) {
    local_10 = &stack0xffffffdc;
    FUN_004356e0(*(undefined4 **)(param_1 + 4));
  }
  GLObject::setPosition(local_18,(undefined4 *)(param_1 + 8));
  local_10 = &stack0xffffffd4;
  uVar2 = LevelFactory::createLevel(*(void **)((int)this + 0x14),*(undefined4 **)(param_1 + 4),
                       *(undefined4 *)((int)this + 4),(undefined4 *)(uint)*(byte *)(param_1 + 0x14),
                       unaff_EDI);
  if (local_18 != (int *)0x0) {
    uVar2 = (**(code **)(*local_18 + 4))();
  }
  return CONCAT31((int3)((uint)uVar2 >> 8),1);
}

// ===== 0x43ebf0  LevelScript::onSetPos  (167 байт)  [high: Level_core_neighbor_ai.cpp:482. L482: 0x448bf0 по имени +4 и 0x444670 с парой +8; схема 0x43cab0]
undefined4 __thiscall LevelScript::onSetPos(void *this,int param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  puVar2 = *(undefined4 **)(param_1 + 4);
  local_10 = &stack0xffffffe0;
  local_4._0_1_ = 1;
  local_4._1_3_ = 0;
  piVar1 = FUN_00418130(*(void **)((int)this + 0x14),(int *)&local_18);
  local_4._0_1_ = 3;
  puVar2 = Level::findGLObject((void *)*piVar1,&local_14,puVar2);
  if (local_18 != (int *)0x0) {
    puVar2 = (undefined4 *)(**(code **)(*local_18 + 4))();
  }
  local_18 = (int *)0x0;
  if (local_14 != (int *)0x0) {
    puVar2 = (undefined4 *)GLObject::setPosition(local_14,(undefined4 *)(param_1 + 8));
  }
  if (local_14 != (int *)0x0) {
    puVar2 = (undefined4 *)(**(code **)(*local_14 + 4))();
  }
  return CONCAT31((int3)((uint)puVar2 >> 8),1);
}

// ===== 0x43eca0  LevelScript::onAddNeighbor  (205 байт)  [high: Level_core_neighbor_ai.cpp:512. L512: 0x448d70 берёт текущую комнату; 0x44bf30 добавляет соседа комнаты с двумя дверьми и стоимостью по схеме 0x43cb70]
undefined4 __thiscall LevelScript::onAddNeighbor(void *this,int param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  puVar2 = *(undefined4 **)((int)this + 4);
  local_10 = &stack0xffffffe4;
  local_4._0_1_ = 1;
  local_4._1_3_ = 0;
  piVar1 = FUN_00418130(*(void **)((int)this + 0x14),(int *)&local_14);
  local_4._0_1_ = 3;
  piVar1 = Level::findRoom((void *)*piVar1,(int *)&local_18,puVar2);
  if (local_14 != (int *)0x0) {
    piVar1 = (int *)(**(code **)(*local_14 + 4))();
  }
  local_14 = (int *)0x0;
  if (local_18 != (int *)0x0) {
    local_10 = &stack0xffffffd8;
    piVar1 = (int *)Room::addNeighborLink(local_18,*(undefined4 **)(param_1 + 4),
                                 *(undefined4 **)(param_1 + 8),*(undefined4 **)(param_1 + 0xc),
                                 *(int *)(param_1 + 0x10));
  }
  if (local_18 != (int *)0x0) {
    piVar1 = (int *)(**(code **)(*local_18 + 4))();
  }
  return CONCAT31((int3)((uint)piVar1 >> 8),1);
}

// ===== 0x43ed70  LevelScript::onAddHotSpot  (181 байт)  [high: Level_core_neighbor_ai.cpp:545. L545: Ключ +0x0c и смещение +4 переданы в 0x4475b0; схема 0x43cc90]
undefined4 __thiscall LevelScript::onAddHotSpot(void *this,int param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  puVar2 = *(undefined4 **)((int)this + 8);
  local_10 = &stack0xffffffe4;
  local_4._0_1_ = 1;
  local_4._1_3_ = 0;
  piVar1 = FUN_00418130(*(void **)((int)this + 0x14),(int *)&local_14);
  local_4._0_1_ = 3;
  puVar2 = Level::findGLObject((void *)*piVar1,&local_18,puVar2);
  if (local_14 != (int *)0x0) {
    puVar2 = (undefined4 *)(**(code **)(*local_14 + 4))();
  }
  local_14 = (int *)0x0;
  if (local_18 != (int *)0x0) {
    local_10 = &stack0xffffffe0;
    puVar2 = (undefined4 *)
             GLObject::setHotspotOffset(local_18,*(undefined4 **)(param_1 + 0xc),(undefined4 *)(param_1 + 4));
  }
  if (local_18 != (int *)0x0) {
    puVar2 = (undefined4 *)(**(code **)(*local_18 + 4))();
  }
  return CONCAT31((int3)((uint)puVar2 >> 8),1);
}

// ===== 0x43ee80  LevelScript::onSetSpeed  (189 байт)  [high: Level_core_neighbor_ai.cpp:577. L577: Имя анимации и три значения переданы в 0x447520; схема 0x43cdc0]
undefined4 __thiscall LevelScript::onSetSpeed(void *this,int param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  puVar2 = *(undefined4 **)((int)this + 8);
  local_10 = &stack0xffffffe4;
  local_4._0_1_ = 1;
  local_4._1_3_ = 0;
  piVar1 = FUN_00418130(*(void **)((int)this + 0x14),(int *)&local_14);
  local_4._0_1_ = 3;
  puVar2 = Level::findGLObject((void *)*piVar1,&local_18,puVar2);
  if (local_14 != (int *)0x0) {
    puVar2 = (undefined4 *)(**(code **)(*local_14 + 4))();
  }
  local_14 = (int *)0x0;
  if (local_18 != (int *)0x0) {
    local_10 = &stack0xffffffd8;
    puVar2 = (undefined4 *)
             Actor::setAnimationSpeed(local_18,*(undefined4 **)(param_1 + 4),*(int **)(param_1 + 8),
                          *(undefined4 *)(param_1 + 0xc),*(undefined4 *)(param_1 + 0x10));
  }
  if (local_18 != (int *)0x0) {
    puVar2 = (undefined4 *)(**(code **)(*local_18 + 4))();
  }
  return CONCAT31((int3)((uint)puVar2 >> 8),1);
}

// ===== 0x43ef40  ActionRecord::releaseFields  (212 байт)  [high: Level_core_neighbor_ai.cpp:610. L610: Обнуляет восемь ссылок от +0x1c до +0; освобождает временную запись действия в 0x446de0]
void __fastcall ActionRecord::releaseFields(int *param_1)

{
  
  if ((int *)param_1[7] != (int *)0x0) {
    (**(code **)(*(int *)param_1[7] + 4))();
  }
  param_1[7] = 0;
  local_4._0_1_ = 5;
  if ((int *)param_1[6] != (int *)0x0) {
    (**(code **)(*(int *)param_1[6] + 4))();
  }
  param_1[6] = 0;
  local_4._0_1_ = 4;
  if ((int *)param_1[5] != (int *)0x0) {
    (**(code **)(*(int *)param_1[5] + 4))();
  }
  param_1[5] = 0;
  local_4._0_1_ = 3;
  if ((int *)param_1[4] != (int *)0x0) {
    (**(code **)(*(int *)param_1[4] + 4))();
  }
  param_1[4] = 0;
  local_4._0_1_ = 2;
  if ((int *)param_1[3] != (int *)0x0) {
    (**(code **)(*(int *)param_1[3] + 4))();
  }
  param_1[3] = 0;
  local_4._0_1_ = 1;
  if ((int *)param_1[2] != (int *)0x0) {
    (**(code **)(*(int *)param_1[2] + 4))();
  }
  param_1[2] = 0;
  if ((int *)param_1[1] != (int *)0x0) {
    (**(code **)(*(int *)param_1[1] + 4))();
  }
  param_1[1] = 0;
  if ((int *)*param_1 != (int *)0x0) {
    (**(code **)(*(int *)*param_1 + 4))();
  }
  *param_1 = 0;
  return;
}

// ===== 0x43f0c0  LevelScript::onAddContent  (197 байт)  [high: Level_core_neighbor_ai.cpp:655. L655: 0x437ac0 меняет количество из +8 по имени из +4; схема 0x43d110]
undefined4 __thiscall LevelScript::onAddContent(void *this,int param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  local_10 = &stack0xffffffe0;
  puVar2 = *(undefined4 **)((int)this + 8);
  local_4._0_1_ = 1;
  local_4._1_3_ = 0;
  piVar1 = FUN_00418130(*(void **)((int)this + 0x14),(int *)&local_14);
  local_4._0_1_ = 3;
  puVar2 = Level::findGLObject((void *)*piVar1,&local_18,puVar2);
  if (local_14 != (int *)0x0) {
    puVar2 = (undefined4 *)(**(code **)(*local_14 + 4))();
  }
  local_14 = (int *)0x0;
  if (local_18 != (int *)0x0) {
    local_10 = &stack0xffffffd8;
    puVar2 = (undefined4 *)
             World::applyInventoryDelta(*(void **)((int)this + 0x14),local_18,*(undefined4 **)(param_1 + 4),
                          *(int *)(param_1 + 8));
  }
  if (local_18 != (int *)0x0) {
    puVar2 = (undefined4 *)(**(code **)(*local_18 + 4))();
  }
  return CONCAT31((int3)((uint)puVar2 >> 8),1);
}

// ===== 0x43f190  LevelScript::onSetFlag  (301 байт)  [high: Level_core_neighbor_ai.cpp:688. L688: Поиск объекта из +8 либо +0x0c; маска и байт из события в 0x43c280; схема 0x43d1d0]
undefined4 __thiscall LevelScript::onSetFlag(void *this,int param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 *puVar3;
  int *local_1c;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  piVar2 = (int *)0x0;
  local_18 = (int *)0x0;
  puVar3 = *(undefined4 **)((int)this + 8);
  local_4._1_3_ = 0;
  if (puVar3 == (undefined4 *)0x0) {
    puVar3 = *(undefined4 **)((int)this + 0xc);
    piVar1 = ExceptionList;
    if (puVar3 == (undefined4 *)0x0) goto LAB_0043f299;
    local_10 = &stack0xffffffdc;
    local_4._0_1_ = 6;
    piVar2 = FUN_00418130(*(void **)((int)this + 0x14),(int *)&local_14);
    local_4._0_1_ = 8;
    piVar2 = Level::findObject((void *)*piVar2,(int *)&local_1c,puVar3);
    local_4._0_1_ = 9;
    piVar1 = piVar2;
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      piVar1 = (int *)(*(code *)**(undefined4 **)*piVar2)();
    }
  }
  else {
    local_10 = &stack0xffffffdc;
    local_4._0_1_ = 2;
    piVar2 = FUN_00418130(*(void **)((int)this + 0x14),(int *)&local_14);
    local_4._0_1_ = 4;
    piVar2 = Level::findObject((void *)*piVar2,(int *)&local_1c,puVar3);
    local_4._0_1_ = 5;
    piVar1 = piVar2;
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      piVar1 = (int *)(*(code *)**(undefined4 **)*piVar2)();
    }
  }
  piVar2 = (int *)*piVar2;
  local_18 = piVar2;
  if (local_1c != (int *)0x0) {
    piVar1 = (int *)(**(code **)(*local_1c + 4))();
  }
  local_1c = (int *)0x0;
  if (local_14 != (int *)0x0) {
    piVar1 = (int *)(**(code **)(*local_14 + 4))();
  }
  if (piVar2 != (int *)0x0) {
    piVar1 = (int *)FUN_0043c280(piVar2,*(uint *)(param_1 + 4),*(char *)(param_1 + 8));
  }
LAB_0043f299:
  if (piVar2 != (int *)0x0) {
    piVar1 = (int *)(**(code **)(*piVar2 + 4))();
  }
  return CONCAT31((int3)((uint)piVar1 >> 8),1);
}

// ===== 0x43f310  LevelScript::onAddInvObjImg  (189 байт)  [high: Level_core_neighbor_ai.cpp:750. L750: 0x448e30 находит предмет; имя и gfx в 0x44c1e0; схема 0x43d3a0]
undefined4 __thiscall LevelScript::onAddInvObjImg(void *this,int param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  puVar2 = *(undefined4 **)((int)this + 0xc);
  local_10 = &stack0xffffffe4;
  local_4._0_1_ = 1;
  local_4._1_3_ = 0;
  piVar1 = FUN_00418130(*(void **)((int)this + 0x14),(int *)&local_14);
  local_4._0_1_ = 3;
  puVar2 = Level::findInventoryObject((void *)*piVar1,&local_18,puVar2);
  if (local_14 != (int *)0x0) {
    puVar2 = (undefined4 *)(**(code **)(*local_14 + 4))();
  }
  local_14 = (int *)0x0;
  if (local_18 != (int *)0x0) {
    local_10 = &stack0xffffffe0;
    puVar2 = (undefined4 *)
             InventoryObject::setImage(local_18,*(undefined4 **)(param_1 + 4),*(undefined4 **)(param_1 + 8));
  }
  if (local_18 != (int *)0x0) {
    puVar2 = (undefined4 *)(**(code **)(*local_18 + 4))();
  }
  return CONCAT31((int3)((uint)puVar2 >> 8),1);
}

// ===== 0x43f3d0  LevelScript::onAddIngredient  (281 байт)  [high: Level_core_neighbor_ai.cpp:782. L782: 0x448950 получает комбинацию; имя и remove в 0x44a590; схема 0x43d5e0]
undefined4 __thiscall LevelScript::onAddIngredient(void *this,int param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  int *local_20;
  int *local_1c;
  int *piStack_18;
  int *local_14;
  undefined1 *puStack_10;
  
  piVar1 = FUN_00418130(*(void **)((int)this + 0x14),(int *)&local_1c);
  local_4._0_1_ = 1;
  piVar1 = Level::findCombination((void *)*piVar1,(int *)&local_20);
  local_4._0_1_ = 3;
  if (local_1c != (int *)0x0) {
    piVar1 = (int *)(**(code **)(*local_1c + 4))();
  }
  local_1c = (int *)0x0;
  if (local_20 != (int *)0x0) {
    local_14 = (int *)&stack0xffffffcc;
    Combination::addIngredient(local_20,*(int **)(param_1 + 4),*(undefined1 *)(param_1 + 8));
    puStack_10 = &stack0xffffffd0;
    puVar2 = *(undefined4 **)(param_1 + 4);
    local_4._0_1_ = 4;
    piVar1 = FUN_00418130(*(void **)((int)this + 0x14),(int *)&piStack_18);
    local_4._0_1_ = 6;
    piVar1 = Level::findObject((void *)*piVar1,(int *)&local_14,puVar2);
    if (piStack_18 != (int *)0x0) {
      piVar1 = (int *)(**(code **)(*piStack_18 + 4))();
    }
    piStack_18 = (int *)0x0;
    if (local_14 != (int *)0x0) {
      piVar1 = (int *)FUN_0043c4e0((int)local_14);
    }
    local_4._0_1_ = 3;
    if (local_14 != (int *)0x0) {
      piVar1 = (int *)(**(code **)(*local_14 + 4))();
    }
  }
  if (local_20 != (int *)0x0) {
    piVar1 = (int *)(**(code **)(*local_20 + 4))();
  }
  return CONCAT31((int3)((uint)piVar1 >> 8),1);
}

// ===== 0x43f500  LevelScript::onChangeMoveType  (162 байт)  [high: Level_core_neighbor_ai.cpp:829. L829: Имя управляемого актёра из DAT_5195e0; sneaking записывается как 0 или 1 в +0x38; схема 0x43d710]
undefined4 __thiscall LevelScript::onChangeMoveType(void *this,int param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  local_10 = &stack0xffffffe4;
  local_4._0_1_ = 1;
  local_4._1_3_ = 0;
  puVar2 = DAT_5195e0;
  piVar1 = FUN_00418130(*(void **)((int)this + 0x14),(int *)&local_14);
  local_4._0_1_ = 3;
  puVar2 = Level::findGLObject((void *)*piVar1,&local_18,puVar2);
  local_4._0_1_ = 5;
  if (local_14 != (int *)0x0) {
    puVar2 = (undefined4 *)(**(code **)(*local_14 + 4))();
  }
  if (local_18 != (int *)0x0) {
    puVar2 = (undefined4 *)(uint)(*(char *)(param_1 + 4) != '\0');
    local_18[0xe] = (int)puVar2;
  }
  if (local_18 != (int *)0x0) {
    puVar2 = (undefined4 *)(**(code **)(*local_18 + 4))();
  }
  return CONCAT31((int3)((uint)puVar2 >> 8),1);
}

// ===== 0x43f5b0  LevelScript::onUseObject  (1201 байт)  [high: Слот приёмника +0x7c; тот же слот журнала 0x43e070 пишет UseObjectMsg]
undefined4 __thiscall LevelScript::onUseObject(void *this,undefined4 *param_1)

{
  int iVar1;
  bool bVar2;
  undefined4 *puVar3;
  uint uVar4;
  int *piVar5;
  int *piVar6;
  int *piVar7;
  int *piStack_40;
  int *piStack_3c;
  int *piStack_38;
  int *piStack_34;
  int *local_30;
  uint uStack_2c;
  int *piStack_28;
  int *piStack_24;
  int *piStack_20;
  int iStack_1c;
  int *piStack_18;
  int *piStack_14;
  undefined1 *puStack_10;
  
  iVar1 = *(int *)((int)this + 0x14);
  piVar5 = *(int **)(iVar1 + 0x50);
  if (piVar5 != (int *)0x0) {
    (**(code **)(*piVar5 + 4))();
  }
  *(undefined4 *)(iVar1 + 0x50) = 0;
  FUN_00418130(*(void **)((int)this + 0x14),(int *)&local_30);
  piStack_18 = (int *)&stack0xffffffac;
  local_4._0_1_ = 1;
  Level::findGLObject(local_30,&piStack_3c,DAT_5195e0);
  piStack_18 = (int *)&stack0xffffffac;
  local_4._0_1_ = 2;
  puVar3 = Level::findGLObject(local_30,&piStack_40,(undefined4 *)param_1[1]);
  local_4._0_1_ = 3;
  if (piStack_40 == (int *)0x0) goto LAB_0043fa02;
  piStack_18 = (int *)&stack0xffffffa8;
  uVar4 = Actor::canInterruptJobs(piStack_3c,*(undefined4 *)((int)this + 0x14),1);
  if ((char)uVar4 == '\0') {
LAB_0043fa47:
    iVar1 = *(int *)((int)this + 0x14);
    puVar3 = (undefined4 *)(**(code **)*param_1)();
    piVar5 = *(int **)(iVar1 + 0x50);
    if (piVar5 != (int *)0x0) {
      puVar3 = (undefined4 *)(**(code **)(*piVar5 + 4))();
    }
    *(undefined4 **)(iVar1 + 0x50) = param_1;
  }
  else {
    piVar5 = GLObject::getRoom(piStack_40,(int *)&piStack_20);
    piStack_18 = (int *)&stack0xffffffa8;
    local_4._0_1_ = 4;
    bVar2 = Actor::compareTransitionRoutes(piStack_3c,*(void **)((int)this + 0x14),(undefined4 *)*piVar5);
    local_4._0_1_ = 3;
    if (piStack_20 != (int *)0x0) {
      (**(code **)(*piStack_20 + 4))();
    }
    if (!bVar2) goto LAB_0043fa47;
    uStack_2c = uStack_2c & 0xffffff00;
    piStack_38 = (int *)0x0;
    piStack_24 = (int *)0x0;
    piVar5 = (int *)param_1[1];
    local_4._0_1_ = 6;
    piStack_14 = piVar5;
    if (piVar5 != (int *)0x0) {
      (**(code **)*piVar5)();
    }
    local_4._0_1_ = 7;
    GLObject::firstNonzeroContentName(piStack_40,(int *)&piStack_20);
    local_4._0_1_ = 8;
    uVar4 = FUN_0043c2b0(piStack_40,0x10);
    if (uVar4 == 0) {
      uVar4 = FUN_0043c2b0(piStack_40,2);
      if (uVar4 == 0) {
        uVar4 = FUN_0043c2b0(piStack_40,0x40);
        puStack_10 = &stack0xffffffac;
        if (uVar4 == 0) {
          piVar6 = FUN_00473690((int *)&piStack_18);
          local_4._0_1_ = 0x14;
          RefSlot::assignRetaining(&piStack_38,piVar6);
          local_4._0_1_ = 8;
          FUN_0044bb80((int *)&piStack_18);
        }
        else {
          local_4._0_1_ = 0x10;
          piVar6 = piVar5;
          puStack_10 = &stack0xffffffac;
          piVar7 = Actor::getUsedObjectName(piStack_3c,(int *)&piStack_18);
          puStack_10 = &stack0xffffffa8;
          local_4._0_1_ = 0x12;
          bVar2 = wstring_equals((undefined4 *)*piVar7,piVar6);
          local_4._0_1_ = 8;
          FUN_0044bb80((int *)&piStack_18);
          if (!bVar2) {
            puStack_10 = &stack0xffffffa8;
            piVar6 = makeEnterJob((int *)&piStack_18);
            local_4._0_1_ = 0x13;
            RefSlot::assignRetaining(&piStack_38,piVar6);
            local_4._0_1_ = 8;
            FUN_0044bb80((int *)&piStack_18);
            uStack_2c = CONCAT31(uStack_2c._1_3_,1);
          }
        }
      }
      else {
        piStack_18 = (int *)&stack0xffffffac;
        local_4._0_1_ = 10;
        piVar6 = piVar5;
        piVar7 = GLObject::getRoom(piStack_40,&iStack_1c);
        local_4._0_1_ = 0xc;
        FUN_0044bce0((void *)*piVar7,(int *)&piStack_34,piVar6);
        local_4._0_1_ = 0xe;
        FUN_0044bb80(&iStack_1c);
        if (piStack_34 == (int *)0x0) {
          piStack_38 = (int *)0x0;
          local_4._0_1_ = 8;
          FUN_0044bb80((int *)&piStack_34);
        }
        else {
          piStack_18 = (int *)&stack0xffffffac;
          puStack_10 = &stack0xffffffa4;
          piVar6 = makeRoomTransitionJob((int *)&piStack_18);
          local_4._0_1_ = 0xf;
          RefSlot::assignRetaining(&piStack_38,piVar6);
          local_4._0_1_ = 0xe;
          FUN_0044bb80((int *)&piStack_18);
          local_4._0_1_ = 8;
          FUN_0044bb80((int *)&piStack_34);
        }
      }
    }
    else {
      piStack_18 = (int *)&stack0xffffffac;
      piVar6 = FUN_004753e0((int *)&piStack_34);
      local_4._0_1_ = 9;
      RefSlot::assignRetaining(&piStack_38,piVar6);
      local_4._0_1_ = 8;
      if (piStack_34 != (int *)0x0) {
        (**(code **)(*piStack_34 + 4))();
      }
      uStack_2c = CONCAT31(uStack_2c._1_3_,1);
    }
    piVar6 = piStack_38;
    puStack_10 = &stack0xffffffa4;
    piVar7 = create_ApproachJobWithContinuation((int *)&piStack_18);
    local_4._0_1_ = 0x15;
    RefSlot::assignRetaining(&piStack_24,piVar7);
    local_4._0_1_ = 8;
    if (piStack_18 != (int *)0x0) {
      (**(code **)(*piStack_18 + 4))();
    }
    piVar7 = piStack_24;
    puStack_10 = &stack0xffffffa0;
    FUN_00472dc0((int *)&piStack_28);
    puStack_10 = &stack0xffffffa4;
    local_4._0_1_ = 0x16;
    puVar3 = (undefined4 *)
             Actor::interruptJobs(piStack_3c,*(undefined4 *)((int)this + 0x14),piStack_28,(int *)0x1);
    local_4._0_1_ = 8;
    if (piStack_28 != (int *)0x0) {
      puVar3 = (undefined4 *)(**(code **)(*piStack_28 + 4))();
    }
    piStack_28 = (int *)0x0;
    local_4._0_1_ = 7;
    if (piStack_20 != (int *)0x0) {
      puVar3 = (undefined4 *)(**(code **)(*piStack_20 + 4))();
    }
    piStack_20 = (int *)0x0;
    local_4._0_1_ = 6;
    if (piVar5 != (int *)0x0) {
      puVar3 = (undefined4 *)(**(code **)(*piVar5 + 4))();
    }
    local_4._0_1_ = 5;
    if (piVar7 != (int *)0x0) {
      puVar3 = (undefined4 *)(**(code **)(*piVar7 + 4))();
    }
    local_4._0_1_ = 3;
    if (piVar6 != (int *)0x0) {
      puVar3 = (undefined4 *)(**(code **)(*piVar6 + 4))();
    }
  }
  local_4._0_1_ = 2;
  if (piStack_40 != (int *)0x0) {
    puVar3 = (undefined4 *)(**(code **)(*piStack_40 + 4))();
  }
LAB_0043fa02:
  piStack_40 = (int *)0x0;
  local_4._0_1_ = 1;
  if (piStack_3c != (int *)0x0) {
    puVar3 = (undefined4 *)(**(code **)(*piStack_3c + 4))();
  }
  piStack_3c = (int *)0x0;
  if (local_30 != (int *)0x0) {
    puVar3 = (undefined4 *)(**(code **)(*local_30 + 4))();
  }
  return CONCAT31((int3)((uint)puVar3 >> 8),1);
}

// ===== 0x43fa70  LevelScript::onGoToPos  (641 байт)  [high: Level_core_neighbor_ai.cpp:1062. L1062: Находит комнату по +4 и проверяет door в +0x15 перед 0x4757a0; схема 0x43e250]
undefined4 __thiscall LevelScript::onGoToPos(void *this,undefined4 *param_1)

{
  int iVar1;
  undefined1 uVar2;
  bool bVar3;
  uint uVar4;
  int *piVar5;
  undefined4 uVar6;
  int *piStack_5c;
  int *piStack_3c;
  int *piStack_38;
  int *piStack_34;
  int *piStack_30;
  int *local_2c;
  int *piStack_28;
  int aiStack_24 [6];
  
  iVar1 = *(int *)((int)this + 0x14);
  piVar5 = *(int **)(iVar1 + 0x50);
  if (piVar5 != (int *)0x0) {
    (**(code **)(*piVar5 + 4))();
  }
  *(undefined4 *)(iVar1 + 0x50) = 0;
  FUN_00418130(*(void **)((int)this + 0x14),(int *)&local_2c);
  piStack_28 = (int *)&stack0xffffffb0;
  local_4._0_1_ = 1;
  Level::findGLObject(local_2c,&piStack_38,DAT_5195e0);
  piStack_28 = (int *)&stack0xffffffb0;
  local_4._0_1_ = 2;
  Level::findRoom(local_2c,(int *)&piStack_3c,(undefined4 *)param_1[1]);
  piStack_28 = (int *)&stack0xffffffac;
  local_4._0_1_ = 3;
  uVar4 = Actor::canInterruptJobs(piStack_38,*(undefined4 *)((int)this + 0x14),1);
  if ((char)uVar4 != '\0') {
    piStack_28 = (int *)&stack0xffffffac;
    bVar3 = Actor::compareTransitionRoutes(piStack_38,*(void **)((int)this + 0x14),piStack_3c);
    if (bVar3) {
      piStack_34 = (int *)0x0;
      local_4._0_1_ = 4;
      uVar2 = (undefined1)local_4;
      local_4._0_1_ = 4;
      if (*(char *)((int)param_1 + 0x15) == '\0') {
        local_4._0_1_ = uVar2;
        FUN_0044bac0(piStack_3c,aiStack_24 + 2);
        FUN_0044bae0(piStack_3c,aiStack_24 + 4);
        aiStack_24[0] = param_1[3];
        aiStack_24[1] = aiStack_24[3];
        piVar5 = aiStack_24 + 2;
        if (aiStack_24[2] <= (int)param_1[3]) {
          piVar5 = aiStack_24;
        }
        if (aiStack_24[4] <= *piVar5) {
          piVar5 = aiStack_24 + 4;
        }
        aiStack_24[0] = *piVar5;
        piStack_28 = (int *)&stack0xffffffac;
        piStack_5c = (int *)0x43fbe4;
        piVar5 = makeMoveToPointJob((int *)&piStack_28,param_1[1],aiStack_24);
        local_4._0_1_ = 6;
      }
      else {
        piStack_28 = (int *)&stack0xffffffb0;
        piVar5 = makeWalkToRoomJob((int *)&piStack_28);
        local_4._0_1_ = 5;
      }
      RefSlot::assignRetaining(&piStack_34,piVar5);
      local_4._0_1_ = 4;
      if (piStack_28 != (int *)0x0) {
        (**(code **)(*piStack_28 + 4))();
      }
      piVar5 = piStack_34;
      piStack_28 = (int *)&piStack_5c;
      piStack_5c = piStack_34;
      FUN_00472dc0((int *)&piStack_30);
      piStack_28 = (int *)&stack0xffffffa8;
      local_4._0_1_ = 7;
      piStack_5c = (int *)0x43fc5d;
      uVar6 = Actor::interruptJobs(piStack_38,*(undefined4 *)((int)this + 0x14),piStack_30,(int *)0x1);
      local_4._0_1_ = 4;
      if (piStack_30 != (int *)0x0) {
        uVar6 = (**(code **)(*piStack_30 + 4))();
      }
      piStack_30 = (int *)0x0;
      local_4._0_1_ = 3;
      if (piVar5 != (int *)0x0) {
        uVar6 = (**(code **)(*piVar5 + 4))();
      }
      goto LAB_0043fc9c;
    }
  }
  iVar1 = *(int *)((int)this + 0x14);
  uVar6 = (**(code **)*param_1)();
  piVar5 = *(int **)(iVar1 + 0x50);
  if (piVar5 != (int *)0x0) {
    uVar6 = (**(code **)(*piVar5 + 4))();
  }
  *(undefined4 **)(iVar1 + 0x50) = param_1;
LAB_0043fc9c:
  local_4._0_1_ = 2;
  if (piStack_3c != (int *)0x0) {
    uVar6 = (**(code **)(*piStack_3c + 4))();
  }
  piStack_3c = (int *)0x0;
  local_4._0_1_ = 1;
  if (piStack_38 != (int *)0x0) {
    uVar6 = (**(code **)(*piStack_38 + 4))();
  }
  piStack_38 = (int *)0x0;
  if (local_2c != (int *)0x0) {
    uVar6 = (**(code **)(*local_2c + 4))();
  }
  return CONCAT31((int3)((uint)uVar6 >> 8),1);
}

// ===== 0x43fd00  LevelScript::onCombine  (2787 байт)  [high: Level_core_neighbor_ai.cpp:1178. L1178: Разрешает оба имени через 0x448b30 и обрабатывает decline и wrong; схема 0x43df20]
undefined4 __thiscall LevelScript::onCombine(void *this,undefined4 *param_1)

{
  void *this_00;
  undefined1 uVar1;
  int *piVar2;
  uint uVar3;
  undefined4 uVar4;
  int *piVar5;
  int *extraout_ECX;
  int *extraout_ECX_00;
  int *piVar6;
  int **ppiVar7;
  int iVar8;
  bool bVar9;
  undefined4 *puVar10;
  int *piVar11;
  int *piVar12;
  void *pvVar13;
  undefined4 *puVar14;
  void *pvVar15;
  int *piStack_54;
  int *piStack_50;
  int *piStack_4c;
  int *piStack_48;
  int *piStack_44;
  int *piStack_40;
  int *piStack_3c;
  int *local_38;
  int *piStack_34;
  int *piStack_30;
  int *piStack_2c;
  int *piStack_28;
  int *piStack_24;
  int *piStack_20;
  int *piStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  iVar8 = *(int *)((int)this + 0x14);
  piVar2 = *(int **)(iVar8 + 0x50);
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  *(undefined4 *)(iVar8 + 0x50) = 0;
  FUN_00418130(*(void **)((int)this + 0x14),(int *)&local_38);
  piStack_1c = (int *)&stack0xffffff94;
  local_4._0_1_ = 1;
  Level::findRoom(local_38,(int *)&piStack_3c,(undefined4 *)param_1[2]);
  piStack_1c = (int *)&stack0xffffff94;
  iVar8 = 2;
  local_4._0_1_ = 2;
  Level::findObject(local_38,(int *)&piStack_4c,(undefined4 *)param_1[1]);
  piStack_1c = (int *)&stack0xffffff94;
  local_4._0_1_ = 3;
  Level::findObject(local_38,(int *)&piStack_44,(undefined4 *)param_1[2]);
  piStack_1c = (int *)&stack0xffffff94;
  local_4._0_1_ = 5;
  puVar10 = DAT_5195e0;
  piVar2 = FUN_00418130(*(void **)((int)this + 0x14),(int *)&piStack_24);
  local_4._0_1_ = 7;
  Level::findGLObject((void *)*piVar2,&piStack_50,puVar10);
  local_4._0_1_ = 9;
  if (piStack_24 != (int *)0x0) {
    (**(code **)(*piStack_24 + 4))();
  }
  piStack_24 = (int *)0x0;
  piStack_48 = (int *)0x0;
  piStack_40 = (int *)0x0;
  piStack_28 = (int *)0x0;
  piStack_2c = (int *)0x2;
  if (piStack_4c != (int *)0x0) {
    iVar8 = (**(code **)(*piStack_4c + 8))();
  }
  if (piStack_44 != (int *)0x0) {
    piStack_2c = (int *)(**(code **)(*piStack_44 + 8))();
  }
  piVar5 = piStack_44;
  piVar2 = piStack_4c;
  piStack_54 = (int *)0x0;
  local_4._0_1_ = 0xd;
  bVar9 = true;
  if ((param_1[1] == 0) || (param_1[2] == 0)) {
    if (iVar8 == 1) {
      piVar2 = FUN_00418130(piStack_4c,(int *)&piStack_20);
      local_4._0_1_ = 0x23;
      if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar2)();
      }
      piStack_40 = (int *)*piVar2;
      if (piStack_20 != (int *)0x0) {
        (**(code **)(*piStack_20 + 4))();
      }
      piVar2 = piStack_4c;
      piVar5 = param_1 + 4;
      piStack_1c = piStack_4c;
      if (piStack_4c != (int *)0x0) {
        (**(code **)*piStack_4c)();
      }
      piStack_20 = (int *)&stack0xffffff90;
      local_4._0_1_ = 0x24;
      piVar5 = FUN_004368d0(*(void **)((int)this + 0x14),&piStack_2c,piVar2,piVar5);
      local_4._0_1_ = 0x25;
      if ((undefined4 *)*piVar5 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar5)();
      }
    }
    else {
      if (iVar8 != 0) goto LAB_00440299;
      puVar10 = param_1 + 4;
      piStack_1c = piStack_4c;
      if (piStack_4c != (int *)0x0) {
        (**(code **)*piStack_4c)();
      }
      piStack_20 = (int *)&stack0xffffff90;
      local_4._0_1_ = 0x26;
      piVar5 = FUN_00436a30(*(void **)((int)this + 0x14),&piStack_2c,piVar2,puVar10);
      local_4._0_1_ = 0x27;
      if ((undefined4 *)*piVar5 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar5)();
      }
    }
    piStack_54 = (int *)*piVar5;
    if (piStack_2c != (int *)0x0) {
      (**(code **)(*piStack_2c + 4))();
    }
    if (piVar2 != (int *)0x0) {
      iVar8 = *piVar2;
LAB_0044028d:
      local_4._0_1_ = 0xd;
      piStack_2c = (int *)0x0;
      (**(code **)(iVar8 + 4))();
    }
LAB_00440290:
    bVar9 = piStack_54 == (int *)0x0;
  }
  else {
    if (piStack_3c != (int *)0x0) {
      if (iVar8 == 0) {
        piVar2 = FUN_00418130(piStack_3c,(int *)&piStack_20);
        local_4._0_1_ = 0xe;
        RefSlot::assignRetaining(&piStack_28,piVar2);
        local_4._0_1_ = 0xd;
        if (piStack_20 != (int *)0x0) {
          (**(code **)(*piStack_20 + 4))();
        }
        piVar6 = piStack_4c;
        piVar2 = param_1 + 4;
        piStack_1c = (int *)&stack0xffffff90;
        local_4._0_1_ = 0xf;
        piStack_20 = piStack_4c;
        piVar5 = (int *)0x0;
        piVar12 = piStack_3c;
        if (piStack_4c != (int *)0x0) {
          (**(code **)*piStack_4c)();
          piVar5 = extraout_ECX;
        }
        pvVar15 = *(void **)((int)this + 0x14);
        piStack_1c = (int *)&stack0xffffff88;
        local_4._0_1_ = 0x11;
        piVar11 = piVar6;
        FUN_0043e7e0(&stack0xffffff88,(int *)&piStack_48);
        piVar2 = FUN_004366e0(pvVar15,&piStack_2c,piVar5,piVar11,piVar12,piVar2);
        local_4._0_1_ = 0x12;
        RefSlot::assignRetaining(&piStack_54,piVar2);
        local_4._0_1_ = 0x11;
        if (piStack_2c != (int *)0x0) {
          (**(code **)(*piStack_2c + 4))();
        }
        if (piVar6 != (int *)0x0) {
          iVar8 = *piVar6;
          goto LAB_0044028d;
        }
      }
      else {
LAB_004400b3:
        if ((iVar8 != 1) || (piStack_2c != (int *)0x0)) goto LAB_00440299;
        piVar2 = FUN_00418130(piStack_4c,(int *)&piStack_20);
        local_4._0_1_ = 0x1d;
        RefSlot::assignRetaining(&piStack_40,piVar2);
        local_4._0_1_ = 0xd;
        FUN_0044bb80((int *)&piStack_20);
        piVar2 = param_1 + 4;
        piVar5 = FUN_00409860(&piStack_30,(int *)&piStack_4c);
        pvVar15 = (void *)*piVar5;
        piStack_1c = (int *)&stack0xffffff90;
        local_4._0_1_ = 0x1f;
        piVar5 = FUN_00409860(&piStack_2c,(int *)&piStack_44);
        pvVar13 = (void *)*piVar5;
        piVar5 = (int *)&stack0xffffff8c;
        this_00 = *(void **)((int)this + 0x14);
        piStack_1c = (int *)&stack0xffffff88;
        local_4._0_1_ = 0x21;
        FUN_0043e7e0(&stack0xffffff88,(int *)&piStack_48);
        piVar2 = FUN_004364f0(this_00,&piStack_20,piVar5,pvVar13,pvVar15,piVar2);
        local_4._0_1_ = 0x22;
        RefSlot::assignRetaining(&piStack_54,piVar2);
        local_4._0_1_ = 0x21;
        FUN_0044bb80((int *)&piStack_20);
        local_4._0_1_ = 0x1e;
LAB_00440175:
        FUN_0044bb80((int *)&piStack_2c);
        local_4._0_1_ = 0xd;
        FUN_0044bb80((int *)&piStack_30);
      }
      goto LAB_00440290;
    }
    if (iVar8 != 0) goto LAB_004400b3;
    if (piStack_2c == (int *)0x0) {
      piStack_20 = piStack_44;
      if (piStack_44 != (int *)0x0) {
        (**(code **)*piStack_44)();
      }
      piVar2 = piStack_4c;
      piStack_1c = (int *)&stack0xffffff94;
      local_4._0_1_ = 0x14;
      piStack_2c = piStack_4c;
      if (piStack_4c != (int *)0x0) {
        (**(code **)*piStack_4c)();
      }
      pvVar15 = *(void **)((int)this + 0x14);
      piStack_1c = (int *)&stack0xffffff88;
      local_4._0_1_ = 0x16;
      piVar6 = piStack_50;
      piVar12 = piStack_50;
      piVar11 = piVar2;
      FUN_0043e7e0(&stack0xffffff88,(int *)&piStack_48);
      uVar4 = FUN_004363a0(pvVar15,(undefined1 *)piVar6,piVar12,piVar11,piVar5);
      local_4._0_1_ = 0x13;
      if (piVar2 != (int *)0x0) {
        (**(code **)(*piVar2 + 4))();
      }
      local_4._0_1_ = 0xd;
      if (piStack_20 != (int *)0x0) {
        (**(code **)(*piStack_20 + 4))();
      }
      if ((char)uVar4 == '\0') {
        piVar2 = Actor::getUsedObjectName(piStack_50,(int *)&piStack_20);
        iVar8 = *piVar2;
        FUN_0044bb80((int *)&piStack_20);
        if (iVar8 == 0) {
          bVar9 = true;
          goto LAB_00440299;
        }
      }
      bVar9 = false;
    }
    else if (piStack_2c == (int *)0x1) {
      piVar2 = FUN_00418130(piStack_44,(int *)&piStack_20);
      local_4._0_1_ = 0x17;
      RefSlot::assignRetaining(&piStack_40,piVar2);
      FUN_0044bb80((int *)&piStack_20);
      piVar5 = piStack_44;
      piVar2 = param_1 + 4;
      piStack_30 = piStack_44;
      if (piStack_44 != (int *)0x0) {
        (**(code **)*piStack_44)();
      }
      piVar12 = piStack_4c;
      piStack_1c = (int *)&stack0xffffff90;
      local_4._0_1_ = 0x19;
      piStack_2c = piStack_4c;
      piVar6 = (int *)0x0;
      if (piStack_4c != (int *)0x0) {
        (**(code **)*piStack_4c)();
        piVar6 = extraout_ECX_00;
      }
      pvVar15 = *(void **)((int)this + 0x14);
      piStack_1c = (int *)&stack0xffffff88;
      local_4._0_1_ = 0x1b;
      FUN_0043e7e0(&stack0xffffff88,(int *)&piStack_48);
      piVar2 = FUN_004364f0(pvVar15,&piStack_20,piVar6,piVar12,piVar5,piVar2);
      local_4._0_1_ = 0x1c;
      RefSlot::assignRetaining(&piStack_54,piVar2);
      local_4._0_1_ = 0x1b;
      FUN_0044bb80((int *)&piStack_20);
      local_4._0_1_ = 0x18;
      goto LAB_00440175;
    }
  }
LAB_00440299:
  piStack_2c = (int *)0x0;
  piStack_20 = (int *)0x0;
  local_4._0_1_ = 0x29;
  uVar1 = (undefined1)local_4;
  local_4._0_1_ = 0x29;
  if (piStack_40 == (int *)0x0) {
    piVar2 = (int *)0x0;
    local_4._0_1_ = uVar1;
    if (piStack_3c != (int *)0x0) {
      (**(code **)*piStack_3c)();
      piStack_2c = piStack_3c;
      piVar2 = piStack_3c;
    }
  }
  else {
    piStack_1c = (int *)&stack0xffffff94;
    piVar2 = Level::findGLObject(local_38,&piStack_30,piStack_40);
    local_4._0_1_ = 0x2a;
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    piVar2 = (int *)*piVar2;
    local_4._0_1_ = 0x29;
    piStack_20 = piVar2;
    if (piStack_30 != (int *)0x0) {
      (**(code **)(*piStack_30 + 4))();
    }
    piVar2 = GLObject::getRoom(piVar2,(int *)&piStack_30);
    local_4._0_1_ = 0x2b;
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    piVar2 = (int *)*piVar2;
    local_4._0_1_ = 0x29;
    piStack_2c = piVar2;
    if (piStack_30 != (int *)0x0) {
      (**(code **)(*piStack_30 + 4))();
    }
  }
  if (piStack_54 != (int *)0x0) {
    piStack_1c = (int *)&stack0xffffff90;
    uVar3 = Actor::canInterruptJobs(piStack_50,*(undefined4 *)((int)this + 0x14),1);
    if ((char)uVar3 != '\0') {
      piStack_1c = (int *)&stack0xffffff90;
      bVar9 = Actor::compareTransitionRoutes(piStack_50,*(void **)((int)this + 0x14),piVar2);
      if (bVar9) {
        piStack_1c = (int *)&stack0xffffff88;
        FUN_00472dc0((int *)&piStack_30);
        piStack_1c = (int *)&stack0xffffff8c;
        local_4._0_1_ = 0x2c;
        uVar4 = Actor::interruptJobs(piStack_50,*(undefined4 *)((int)this + 0x14),piStack_30,(int *)0x1);
        local_4._0_1_ = 0x29;
        if (piStack_30 != (int *)0x0) {
          uVar4 = (**(code **)(*piStack_30 + 4))();
        }
        goto LAB_004406f0;
      }
    }
    goto LAB_004406d7;
  }
  uVar4 = 0;
  if (!bVar9) goto LAB_004406f0;
  piStack_1c = (int *)&stack0xffffff90;
  uVar3 = Actor::canInterruptJobs(piStack_50,*(undefined4 *)((int)this + 0x14),1);
  if ((char)uVar3 != '\0') {
    piStack_1c = (int *)&stack0xffffff90;
    bVar9 = Actor::compareTransitionRoutes(piStack_50,*(void **)((int)this + 0x14),piStack_2c);
    if (bVar9) {
      piStack_30 = (int *)0x0;
      puStack_10 = &stack0xffffff8c;
      if (piStack_48 == (int *)0x0) {
        local_4._0_1_ = 0x34;
        puVar10 = STR_decline;
        piVar2 = FUN_00418130(piStack_50,(int *)&piStack_34);
        puStack_10 = &stack0xffffff88;
        local_4._0_1_ = 0x36;
        piVar2 = makeUseJob(&piStack_1c,(int *)*piVar2,puVar10);
        local_4._0_1_ = 0x37;
        RefSlot::assignRetaining(&piStack_30,piVar2);
        FUN_0044bb80((int *)&piStack_1c);
        ppiVar7 = &piStack_34;
      }
      else {
        puStack_14 = &stack0xffffff88;
        puStack_10 = &stack0xffffff84;
        local_4._0_1_ = 0x30;
        puVar10 = STR_declinetext;
        piVar2 = piStack_48;
        puVar14 = STR_wrong;
        puStack_18 = &stack0xffffff8c;
        piVar5 = FUN_00418130(piStack_50,(int *)&piStack_1c);
        puStack_10 = &stack0xffffff80;
        local_4._0_1_ = 0x32;
        piVar2 = makeUseJobWithAuxRefs(&piStack_34,(int *)*piVar5,puVar10,piVar2,puVar14);
        local_4._0_1_ = 0x33;
        RefSlot::assignRetaining(&piStack_30,piVar2);
        FUN_0044bb80((int *)&piStack_34);
        ppiVar7 = &piStack_1c;
      }
      local_4._0_1_ = 0x2d;
      FUN_0044bb80((int *)ppiVar7);
      piVar2 = piStack_30;
      if (piStack_40 == (int *)0x0) {
        if (piStack_28 != (int *)0x0) {
          makeSequenceJob((int *)&piStack_34);
          puStack_10 = &stack0xffffff94;
          local_4._0_1_ = 0x39;
          piVar5 = makeWalkToRoomJob((int *)&piStack_1c);
          puStack_10 = &stack0xffffff94;
          local_4._0_1_ = 0x3a;
          SequenceJob::append(piStack_34,(int *)*piVar5);
          local_4._0_1_ = 0x39;
          FUN_0044bb80((int *)&piStack_1c);
          puStack_10 = &stack0xffffff94;
          SequenceJob::append(piStack_34,piVar2);
          RefSlot::assignRetaining(&piStack_54,(int *)&piStack_34);
          local_4._0_1_ = 0x2d;
          uVar4 = FUN_0044bb80((int *)&piStack_34);
          goto LAB_0044065d;
        }
        piVar5 = Actor::getUsedObjectName(piStack_50,(int *)&piStack_1c);
        iVar8 = *piVar5;
        uVar4 = FUN_0044bb80((int *)&piStack_1c);
        uVar4 = CONCAT31((int3)((uint)uVar4 >> 8),iVar8 == 0);
        if (iVar8 == 0) {
          uVar4 = RefSlot::assignRetaining(&piStack_54,(int *)&piStack_30);
          goto LAB_0044065d;
        }
      }
      else {
        puStack_10 = &stack0xffffff8c;
        piVar5 = create_ApproachJobWithContinuation((int *)&piStack_1c);
        local_4._0_1_ = 0x38;
        RefSlot::assignRetaining(&piStack_54,piVar5);
        local_4._0_1_ = 0x2d;
        uVar4 = FUN_0044bb80((int *)&piStack_1c);
LAB_0044065d:
        if (piStack_54 != (int *)0x0) {
          puStack_10 = &stack0xffffff88;
          FUN_00472dc0((int *)&piStack_34);
          puStack_10 = &stack0xffffff8c;
          local_4._0_1_ = 0x3b;
          Actor::interruptJobs(piStack_50,*(undefined4 *)((int)this + 0x14),piStack_34,(int *)0x1);
          local_4._0_1_ = 0x2d;
          uVar4 = FUN_0044bb80((int *)&piStack_34);
        }
      }
      local_4._0_1_ = 0x29;
      if (piVar2 != (int *)0x0) {
        uVar4 = (**(code **)(*piVar2 + 4))();
      }
      goto LAB_004406f0;
    }
  }
LAB_004406d7:
  iVar8 = *(int *)((int)this + 0x14);
  uVar4 = (**(code **)*param_1)();
  piVar2 = *(int **)(iVar8 + 0x50);
  if (piVar2 != (int *)0x0) {
    uVar4 = (**(code **)(*piVar2 + 4))();
  }
  *(undefined4 **)(iVar8 + 0x50) = param_1;
LAB_004406f0:
  local_4._0_1_ = 0x28;
  if (piStack_20 != (int *)0x0) {
    uVar4 = (**(code **)(*piStack_20 + 4))();
  }
  local_4._0_1_ = 0xd;
  if (piStack_2c != (int *)0x0) {
    uVar4 = (**(code **)(*piStack_2c + 4))();
  }
  local_4._0_1_ = 0xc;
  if (piStack_54 != (int *)0x0) {
    uVar4 = (**(code **)(*piStack_54 + 4))();
  }
  local_4._0_1_ = 0xb;
  if (piStack_28 != (int *)0x0) {
    uVar4 = (**(code **)(*piStack_28 + 4))();
  }
  local_4._0_1_ = 10;
  if (piStack_40 != (int *)0x0) {
    uVar4 = (**(code **)(*piStack_40 + 4))();
  }
  local_4._0_1_ = 9;
  if (piStack_48 != (int *)0x0) {
    uVar4 = (**(code **)(*piStack_48 + 4))();
  }
  piStack_48 = (int *)0x0;
  local_4._0_1_ = 4;
  if (piStack_50 != (int *)0x0) {
    uVar4 = (**(code **)(*piStack_50 + 4))();
  }
  piStack_50 = (int *)0x0;
  local_4._0_1_ = 3;
  if (piStack_44 != (int *)0x0) {
    uVar4 = (**(code **)(*piStack_44 + 4))();
  }
  piStack_44 = (int *)0x0;
  local_4._0_1_ = 2;
  if (piStack_4c != (int *)0x0) {
    uVar4 = (**(code **)(*piStack_4c + 4))();
  }
  piStack_4c = (int *)0x0;
  local_4._0_1_ = 1;
  if (piStack_3c != (int *)0x0) {
    uVar4 = (**(code **)(*piStack_3c + 4))();
  }
  piStack_3c = (int *)0x0;
  if (local_38 != (int *)0x0) {
    uVar4 = (**(code **)(*local_38 + 4))();
  }
  return CONCAT31((int3)((uint)uVar4 >> 8),1);
}

// ===== 0x4407f0  LevelScript::onAddObjectTrigger  (157 байт)  [high: Level_core_neighbor_ai.cpp:1675. L1675: Передаёт behavior actor actionactor object flag в 0x4726c0; схема 0x43d7a0]
undefined4 __thiscall LevelScript::onAddObjectTrigger(void *this,int param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int *piVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  int *local_20;
  undefined1 *local_1c;
  undefined1 *local_18;
  undefined1 *local_14;
  undefined1 *local_10;
  
  uVar2 = *(undefined4 *)(param_1 + 0x10);
  puVar6 = *(undefined4 **)(param_1 + 8);
  local_1c = &stack0xffffffd4;
  puVar5 = *(undefined4 **)(param_1 + 0x14);
  local_18 = &stack0xffffffd0;
  puVar4 = *(undefined4 **)(param_1 + 4);
  local_14 = &stack0xffffffcc;
  piVar3 = *(int **)(param_1 + 0xc);
  local_10 = &stack0xffffffc8;
  local_4._0_1_ = 4;
  local_4._1_3_ = 0;
  piVar1 = FUN_00424150(*(void **)((int)this + 0x14),(int *)&local_20);
  local_4._0_1_ = 6;
  uVar2 = FUN_004726c0((void *)*piVar1,piVar3,puVar4,puVar5,puVar6,uVar2);
  if (local_20 != (int *)0x0) {
    uVar2 = (**(code **)(*local_20 + 4))();
  }
  return CONCAT31((int3)((uint)uVar2 >> 8),1);
}

// ===== 0x440890  LevelScript::onAddNoiseTrigger  (149 байт)  [high: Level_core_neighbor_ai.cpp:1711. L1711: Передаёт число noise из +0x14 вместо ссылки на объект в 0x4727d0; схема 0x43d8f0]
undefined4 __thiscall LevelScript::onAddNoiseTrigger(void *this,int param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int *piVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  undefined4 *puVar6;
  int *local_1c;
  undefined1 *local_18;
  undefined1 *local_14;
  undefined1 *local_10;
  
  uVar2 = *(undefined4 *)(param_1 + 0x10);
  puVar6 = *(undefined4 **)(param_1 + 8);
  local_18 = &stack0xffffffd8;
  uVar5 = *(undefined4 *)(param_1 + 0x14);
  puVar4 = *(undefined4 **)(param_1 + 4);
  local_14 = &stack0xffffffd0;
  piVar3 = *(int **)(param_1 + 0xc);
  local_10 = &stack0xffffffcc;
  local_4._0_1_ = 3;
  local_4._1_3_ = 0;
  piVar1 = FUN_00424150(*(void **)((int)this + 0x14),(int *)&local_1c);
  local_4._0_1_ = 5;
  uVar2 = FUN_004727d0((void *)*piVar1,piVar3,puVar4,uVar5,puVar6,uVar2);
  if (local_1c != (int *)0x0) {
    uVar2 = (**(code **)(*local_1c + 4))();
  }
  return CONCAT31((int3)((uint)uVar2 >> 8),1);
}

// ===== 0x440930  LevelScript::onSetStdAction  (177 байт)  [medium: Level_core_neighbor_ai.cpp:1745. L1745: Берёт текущий объект и передаёт единственное поле имени в 0x444ca0; схема 0x43da10]
undefined4 __thiscall LevelScript::onSetStdAction(void *this,int param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  puVar2 = *(undefined4 **)((int)this + 8);
  local_10 = &stack0xffffffe4;
  local_4._0_1_ = 1;
  local_4._1_3_ = 0;
  piVar1 = FUN_00418130(*(void **)((int)this + 0x14),(int *)&local_14);
  local_4._0_1_ = 3;
  puVar2 = Level::findGLObject((void *)*piVar1,&local_18,puVar2);
  if (local_14 != (int *)0x0) {
    puVar2 = (undefined4 *)(**(code **)(*local_14 + 4))();
  }
  local_14 = (int *)0x0;
  if (local_18 != (int *)0x0) {
    local_10 = &stack0xffffffe4;
    puVar2 = (undefined4 *)GLObject::setStandardAction(local_18,*(undefined4 **)(param_1 + 4));
  }
  if (local_18 != (int *)0x0) {
    puVar2 = (undefined4 *)(**(code **)(*local_18 + 4))();
  }
  return CONCAT31((int3)((uint)puVar2 >> 8),1);
}

// ===== 0x440a40  LevelScript::onSetAnim  (197 байт)  [high: Level_core_neighbor_ai.cpp:1776. L1776: Для объекта из +4 воспроизводит анимацию +8 с кадра 0 через 0x4377f0; схема 0x43db70]
undefined4 __thiscall LevelScript::onSetAnim(void *this,int param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  local_10 = &stack0xffffffdc;
  puVar2 = *(undefined4 **)(param_1 + 4);
  local_4._0_1_ = 1;
  local_4._1_3_ = 0;
  piVar1 = FUN_00418130(*(void **)((int)this + 0x14),(int *)&local_14);
  local_4._0_1_ = 3;
  puVar2 = Level::findGLObject((void *)*piVar1,&local_18,puVar2);
  if (local_14 != (int *)0x0) {
    puVar2 = (undefined4 *)(**(code **)(*local_14 + 4))();
  }
  local_14 = (int *)0x0;
  if (local_18 != (int *)0x0) {
    local_10 = &stack0xffffffd4;
    puVar2 = (undefined4 *)World::playAnimationIfChanged(local_18,*(undefined4 **)(param_1 + 8),0);
  }
  if (local_18 != (int *)0x0) {
    puVar2 = (undefined4 *)(**(code **)(*local_18 + 4))();
  }
  return CONCAT31((int3)((uint)puVar2 >> 8),1);
}

// ===== 0x440b10  LevelScript::onStopJob  (243 байт)  [high: Level_core_neighbor_ai.cpp:1807. L1807: Для управляемого актёра проверяет 0x4454a0 и прерывает с приоритетом 1 без замены через 0x447730]
undefined4 __fastcall LevelScript::onStopJob(int param_1)

{
  int *piVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  local_10 = &stack0xffffffdc;
  local_4._0_1_ = 1;
  local_4._1_3_ = 0;
  puVar4 = DAT_5195e0;
  piVar1 = FUN_00418130(*(void **)(param_1 + 0x14),(int *)&local_14);
  local_4._0_1_ = 3;
  Level::findGLObject((void *)*piVar1,&local_18,puVar4);
  local_4._0_1_ = 5;
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  local_10 = &stack0xffffffd8;
  local_14 = (int *)0x0;
  uVar2 = Actor::canInterruptJobs(local_18,*(undefined4 *)(param_1 + 0x14),1);
  if ((char)uVar2 != '\0') {
    local_10 = &stack0xffffffd4;
    uVar3 = Actor::interruptJobs(local_18,*(undefined4 *)(param_1 + 0x14),(int *)0x0,(int *)0x1);
    if (local_18 != (int *)0x0) {
      uVar3 = (**(code **)(*local_18 + 4))();
    }
    return CONCAT31((int3)((uint)uVar3 >> 8),1);
  }
  if (local_18 != (int *)0x0) {
    uVar2 = (**(code **)(*local_18 + 4))();
  }
  return uVar2 & 0xffffff00;
}

// ===== 0x440c10  LevelScript::onPauseActor  (159 байт)  [high: Level_core_neighbor_ai.cpp:1847. L1847: Инвертирует байт +0x78 найденного актёра; проверяют 0x444db0 и 0x448180; схема 0x43dcb0]
undefined4 __thiscall LevelScript::onPauseActor(void *this,int param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  bool bVar3;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  puVar2 = *(undefined4 **)(param_1 + 4);
  local_10 = &stack0xffffffe4;
  local_4._0_1_ = 1;
  local_4._1_3_ = 0;
  piVar1 = FUN_00418130(*(void **)((int)this + 0x14),(int *)&local_14);
  local_4._0_1_ = 3;
  puVar2 = Level::findGLObject((void *)*piVar1,&local_18,puVar2);
  local_4._0_1_ = 5;
  if (local_14 != (int *)0x0) {
    puVar2 = (undefined4 *)(**(code **)(*local_14 + 4))();
  }
  if (local_18 != (int *)0x0) {
    bVar3 = (char)local_18[0x1e] == '\0';
    puVar2 = (undefined4 *)CONCAT31((int3)((uint)puVar2 >> 8),bVar3);
    *(bool *)(local_18 + 0x1e) = bVar3;
  }
  if (local_18 != (int *)0x0) {
    puVar2 = (undefined4 *)(**(code **)(*local_18 + 4))();
  }
  return CONCAT31((int3)((uint)puVar2 >> 8),1);
}

// ===== 0x440cb0  LevelScript::onAddIcon  (129 байт)  [medium: Level_core_neighbor_ai.cpp:1880. L1880: Две строки из +4 и +8 переданы 0x449be0 в карту уровня; схема 0x43dd50]
undefined4 __thiscall LevelScript::onAddIcon(void *this,int param_1)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  int *local_18;
  undefined1 *local_14;
  undefined1 *local_10;
  
  puVar4 = *(undefined4 **)(param_1 + 8);
  local_14 = &stack0xffffffe0;
  puVar3 = *(undefined4 **)(param_1 + 4);
  local_10 = &stack0xffffffdc;
  local_4._0_1_ = 2;
  local_4._1_3_ = 0;
  piVar1 = FUN_00418130(*(void **)((int)this + 0x14),(int *)&local_18);
  local_4._0_1_ = 4;
  uVar2 = Level::setIcon((void *)*piVar1,puVar3,puVar4);
  if (local_18 != (int *)0x0) {
    uVar2 = (**(code **)(*local_18 + 4))();
  }
  return CONCAT31((int3)((uint)uVar2 >> 8),1);
}

// ===== 0x440d40  LevelScript::onGameOverAnim  (635 байт)  [high: Level_core_neighbor_ai.cpp:1907. L1907: По mode +0x80 выбирает failed/caught/success и ставит задания 0x4787d0; слот 43 в capture-re.md]
undefined4 __fastcall LevelScript::onGameOverAnim(int param_1)

{
  int *piVar1;
  uint uVar2;
  undefined4 *puVar3;
  int *piStack_2c;
  int *piStack_28;
  int *local_24;
  int *local_20;
  int *local_1c;
  int *piStack_18;
  int *local_14;
  undefined1 *puStack_10;
  
  local_14 = (int *)&stack0xffffffc8;
  local_4._0_1_ = 1;
  local_4._1_3_ = 0;
  puVar3 = STR_woody;
  piVar1 = FUN_00418130(*(void **)(param_1 + 0x14),(int *)&local_20);
  local_4._0_1_ = 3;
  Level::findGLObject((void *)*piVar1,&local_24,puVar3);
  local_4._0_1_ = 5;
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
  }
  local_14 = (int *)&stack0xffffffc8;
  local_20 = (int *)0x0;
  local_4._0_1_ = 6;
  puVar3 = STR_neighbor;
  piVar1 = FUN_00418130(*(void **)(param_1 + 0x14),(int *)&local_1c);
  local_4._0_1_ = 8;
  Level::findGLObject((void *)*piVar1,&piStack_2c,puVar3);
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  local_1c = (int *)0x0;
  if ((piStack_2c != (int *)0x0) && (uVar2 = FUN_0043c2b0(piStack_2c,0x20), uVar2 == 0)) {
    if (piStack_2c != (int *)0x0) {
      (**(code **)(*piStack_2c + 4))();
    }
    piStack_2c = (int *)0x0;
  }
  local_14 = (int *)&stack0xffffffc8;
  local_4._0_1_ = 0xb;
  puVar3 = STR_HAL;
  piVar1 = FUN_00418130(*(void **)(param_1 + 0x14),(int *)&piStack_18);
  local_4._0_1_ = 0xd;
  puVar3 = Level::findGLObject((void *)*piVar1,&piStack_28,puVar3);
  local_4._0_1_ = 0xf;
  if (piStack_18 != (int *)0x0) {
    puVar3 = (undefined4 *)(**(code **)(*piStack_18 + 4))();
  }
  piStack_18 = (int *)0x0;
  if (local_24 != (int *)0x0) {
    if (piStack_28 != (int *)0x0) {
      local_14 = (int *)&stack0xffffffc0;
      Actor::interruptJobs(piStack_28,*(undefined4 *)(param_1 + 0x14),(int *)0x0,(int *)0x0);
    }
    piVar1 = (int *)0x0;
    puVar3 = FUN_004787d0(&local_14);
    puStack_10 = &stack0xffffffc0;
    local_4._0_1_ = 0x10;
    Actor::interruptJobs(local_24,*(undefined4 *)(param_1 + 0x14),(int *)*puVar3,piVar1);
    local_4._0_1_ = 0xf;
    if (local_14 != (int *)0x0) {
      (**(code **)(*local_14 + 4))();
    }
    if (piStack_2c != (int *)0x0) {
      piVar1 = (int *)0x0;
      puVar3 = FUN_004787d0(&local_14);
      puStack_10 = &stack0xffffffc0;
      local_4._0_1_ = 0x11;
      Actor::interruptJobs(piStack_2c,*(undefined4 *)(param_1 + 0x14),(int *)*puVar3,piVar1);
      local_4._0_1_ = 0xf;
      if (local_14 != (int *)0x0) {
        (**(code **)(*local_14 + 4))();
      }
    }
    (**(code **)(**(int **)(param_1 + 0x14) + 0x28))();
    puVar3 = (undefined4 *)(*(int *)(*(int *)(param_1 + 0x14) + 0x80) + -2);
    switch(puVar3) {
    case (undefined4 *)0x0:
    case (undefined4 *)0x2:
      puVar3 = STR_music_jingle_failed_mp3;
      break;
    case (undefined4 *)0x1:
      puVar3 = STR_music_jingle_caught_mp3;
      break;
    case (undefined4 *)0x3:
      puVar3 = STR_music_jingle_success_normal_mp3;
      break;
    default:
      goto switchD_00440f34_default;
    }
    puStack_10 = &stack0xffffffc8;
    puVar3 = (undefined4 *)World::postMusicCue(*(void **)(param_1 + 0x14),puVar3);
  }
switchD_00440f34_default:
  local_4._0_1_ = 10;
  if (piStack_28 != (int *)0x0) {
    puVar3 = (undefined4 *)(**(code **)(*piStack_28 + 4))();
  }
  piStack_28 = (int *)0x0;
  local_4._0_1_ = 5;
  if (piStack_2c != (int *)0x0) {
    puVar3 = (undefined4 *)(**(code **)(*piStack_2c + 4))();
  }
  piStack_2c = (int *)0x0;
  if (local_24 != (int *)0x0) {
    puVar3 = (undefined4 *)(**(code **)(*local_24 + 4))();
  }
  return CONCAT31((int3)((uint)puVar3 >> 8),1);
}

// ===== 0x440fd0  LevelScript::rememberActivatedAnimation  (179 байт)  [medium: Level_core_neighbor_ai.cpp:2023. L2023: В отличие от 0x440a40 лишь сохраняет имя +8 через 0x4450a0; схема 0x43e390]
undefined4 __thiscall LevelScript::rememberActivatedAnimation(void *this,int param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  puVar2 = *(undefined4 **)(param_1 + 4);
  local_10 = &stack0xffffffe0;
  local_4._0_1_ = 1;
  local_4._1_3_ = 0;
  piVar1 = FUN_00418130(*(void **)((int)this + 0x14),(int *)&local_14);
  local_4._0_1_ = 3;
  puVar2 = Level::findGLObject((void *)*piVar1,&local_18,puVar2);
  if (local_14 != (int *)0x0) {
    puVar2 = (undefined4 *)(**(code **)(*local_14 + 4))();
  }
  local_14 = (int *)0x0;
  if (local_18 != (int *)0x0) {
    local_10 = &stack0xffffffe0;
    puVar2 = (undefined4 *)GLObject::setAnimationName(local_18,*(undefined4 **)(param_1 + 8));
  }
  if (local_18 != (int *)0x0) {
    puVar2 = (undefined4 *)(**(code **)(*local_18 + 4))();
  }
  return CONCAT31((int3)((uint)puVar2 >> 8),1);
}

// ===== 0x441090  FUN_00441090  (26 байт)
void FUN_00441090(void)

{
  void *pvVar1;
  
  pvVar1 = operator_new(0xc);
  if (pvVar1 != (void *)0x0) {
    *(void **)pvVar1 = pvVar1;
  }
  if ((undefined4 *)((int)pvVar1 + 4) != (undefined4 *)0x0) {
    *(undefined4 *)((int)pvVar1 + 4) = pvVar1;
  }
  return;
}

// ===== 0x4410b0  FUN_004410b0  (86 байт)
void __fastcall FUN_004410b0(int *param_1)

{
  
  ActionRecord::releaseFields(param_1 + 1);
  if ((int *)*param_1 != (int *)0x0) {
    (**(code **)(*(int *)*param_1 + 4))();
  }
  *param_1 = 0;
  return;
}

// ===== 0x441110  LevelScript::onAddAction  (489 байт)  [high: Слот приёмника +0x13c; тот же слот журнала 0x43ced0 пишет AddActionMsg]
undefined4 __thiscall LevelScript::onAddAction(void *this,int param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  int *local_44;
  int *local_40;
  undefined1 *local_3c;
  int *local_38;
  int *local_34;
  int *local_30;
  int *local_2c;
  int *local_28;
  int *local_24;
  int *local_20;
  int *local_1c;
  undefined1 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  puVar2 = *(undefined4 **)((int)this + 8);
  local_3c = &stack0xffffffb0;
  local_4._0_1_ = 1;
  local_4._1_3_ = 0;
  piVar1 = FUN_00418130(*(void **)((int)this + 0x14),(int *)&local_40);
  local_4._0_1_ = 3;
  puVar2 = Level::findGLObject((void *)*piVar1,&local_44,puVar2);
  local_4._0_1_ = 5;
  if (local_40 != (int *)0x0) {
    puVar2 = (undefined4 *)(**(code **)(*local_40 + 4))();
  }
  local_40 = (int *)0x0;
  if (local_44 != (int *)0x0) {
    local_38 = (int *)0x0;
    local_34 = (int *)0x0;
    local_30 = (int *)0x0;
    local_2c = (int *)0x0;
    local_28 = (int *)0x0;
    local_24 = (int *)0x0;
    local_20 = (int *)0x0;
    local_1c = (int *)0x0;
    if (*(undefined4 **)(param_1 + 8) != (undefined4 *)0x0) {
      (**(code **)**(undefined4 **)(param_1 + 8))();
      if (local_34 != (int *)0x0) {
        (**(code **)(*local_34 + 4))();
      }
    }
    local_34 = *(int **)(param_1 + 8);
    if (*(undefined4 **)(param_1 + 0xc) != (undefined4 *)0x0) {
      (**(code **)**(undefined4 **)(param_1 + 0xc))();
    }
    if (local_30 != (int *)0x0) {
      (**(code **)(*local_30 + 4))();
    }
    local_30 = *(int **)(param_1 + 0xc);
    if (*(undefined4 **)(param_1 + 0x10) != (undefined4 *)0x0) {
      (**(code **)**(undefined4 **)(param_1 + 0x10))();
    }
    if (local_2c != (int *)0x0) {
      (**(code **)(*local_2c + 4))();
    }
    local_2c = *(int **)(param_1 + 0x10);
    if (*(undefined4 **)(param_1 + 4) != (undefined4 *)0x0) {
      (**(code **)**(undefined4 **)(param_1 + 4))();
    }
    if (local_38 != (int *)0x0) {
      (**(code **)(*local_38 + 4))();
    }
    local_38 = *(int **)(param_1 + 4);
    uStack_10 = *(undefined4 *)(param_1 + 0x2c);
    if (*(undefined4 **)(param_1 + 0x14) != (undefined4 *)0x0) {
      (**(code **)**(undefined4 **)(param_1 + 0x14))();
    }
    if (local_28 != (int *)0x0) {
      (**(code **)(*local_28 + 4))();
    }
    local_28 = *(int **)(param_1 + 0x14);
    if (*(undefined4 **)(param_1 + 0x18) != (undefined4 *)0x0) {
      (**(code **)**(undefined4 **)(param_1 + 0x18))();
    }
    if (local_24 != (int *)0x0) {
      (**(code **)(*local_24 + 4))();
    }
    local_24 = *(int **)(param_1 + 0x18);
    uStack_14 = *(undefined4 *)(param_1 + 0x28);
    if (*(undefined4 **)(param_1 + 0x1c) != (undefined4 *)0x0) {
      (**(code **)**(undefined4 **)(param_1 + 0x1c))();
    }
    if (local_20 != (int *)0x0) {
      (**(code **)(*local_20 + 4))();
    }
    local_20 = *(int **)(param_1 + 0x1c);
    if (*(undefined4 **)(param_1 + 0x20) != (undefined4 *)0x0) {
      (**(code **)**(undefined4 **)(param_1 + 0x20))();
    }
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
    local_1c = *(int **)(param_1 + 0x20);
    uStack_18 = *(undefined1 *)(param_1 + 0x24);
    GLObject::setAction(local_44,(int *)&local_38);
    local_4._0_1_ = 5;
    puVar2 = (undefined4 *)ActionRecord::releaseFields((int *)&local_38);
  }
  if (local_44 != (int *)0x0) {
    puVar2 = (undefined4 *)(**(code **)(*local_44 + 4))();
  }
  return CONCAT31((int3)((uint)puVar2 >> 8),1);
}

// ===== 0x441300  LevelScript::onLookAtObject  (1156 байт)  [high: Слот приёмника +0x74; тот же слот журнала 0x43e160 пишет LookAtObjectMsg]
undefined4 __thiscall LevelScript::onLookAtObject(void *this,undefined4 *param_1)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  int *piVar5;
  int *piVar6;
  int *piStack_3c;
  int *piStack_38;
  int *piStack_34;
  int *piStack_30;
  int *local_2c;
  int *piStack_28;
  int *piStack_24;
  int *piStack_20;
  int *piStack_1c;
  int *piStack_18;
  int *piStack_14;
  undefined1 *puStack_10;
  
  iVar2 = *(int *)((int)this + 0x14);
  piVar6 = *(int **)(iVar2 + 0x50);
  if (piVar6 != (int *)0x0) {
    (**(code **)(*piVar6 + 4))();
  }
  *(undefined4 *)(iVar2 + 0x50) = 0;
  FUN_00418130(*(void **)((int)this + 0x14),(int *)&local_2c);
  piStack_1c = (int *)&stack0xffffffac;
  local_4._0_1_ = 1;
  Level::findGLObject(local_2c,&piStack_3c,DAT_5195e0);
  piStack_1c = (int *)&stack0xffffffac;
  local_4._0_1_ = 2;
  Level::findObject(local_2c,(int *)&piStack_38,(undefined4 *)param_1[1]);
  iVar2 = (**(code **)(*piStack_38 + 8))();
  piVar6 = piStack_38;
  if (iVar2 != 0) {
    piStack_20 = piStack_38;
    if (piStack_38 != (int *)0x0) {
      (**(code **)*piStack_38)();
    }
    local_4._0_1_ = 9;
    piStack_18 = piVar6;
    if (piVar6 != (int *)0x0) {
      (**(code **)*piVar6)();
    }
    local_4._0_1_ = 0xb;
    if (piVar6 != (int *)0x0) {
      (**(code **)(*piVar6 + 4))();
    }
    piStack_1c = (int *)&stack0xffffffa8;
    uVar3 = Actor::canInterruptJobs(piStack_3c,*(undefined4 *)((int)this + 0x14),1);
    if ((char)uVar3 == '\0') {
LAB_00441767:
      iVar2 = *(int *)((int)this + 0x14);
      uVar4 = (**(code **)*param_1)();
      piVar5 = *(int **)(iVar2 + 0x50);
      if (piVar5 != (int *)0x0) {
        uVar4 = (**(code **)(*piVar5 + 4))();
      }
      *(undefined4 **)(iVar2 + 0x50) = param_1;
    }
    else {
      piVar5 = GLObject::getRoom(piVar6,(int *)&piStack_24);
      piStack_1c = (int *)&stack0xffffffa8;
      local_4._0_1_ = 0xc;
      bVar1 = Actor::compareTransitionRoutes(piStack_3c,*(void **)((int)this + 0x14),(undefined4 *)*piVar5);
      local_4._0_1_ = 0xb;
      if (piStack_24 != (int *)0x0) {
        (**(code **)(*piStack_24 + 4))();
      }
      if (!bVar1) goto LAB_00441767;
      piStack_30 = (int *)0x0;
      piStack_28 = (int *)0x0;
      piVar5 = (int *)param_1[1];
      local_4._0_1_ = 0xe;
      piStack_14 = piVar5;
      if (piVar5 != (int *)0x0) {
        (**(code **)*piVar5)();
      }
      local_4._0_1_ = 0xf;
      GLObject::firstNonzeroContentName(piVar6,(int *)&piStack_24);
      piStack_1c = (int *)&stack0xffffffac;
      local_4._0_1_ = 0x10;
      piVar6 = FUN_00473690((int *)&piStack_1c);
      local_4._0_1_ = 0x11;
      RefSlot::assignRetaining(&piStack_30,piVar6);
      local_4._0_1_ = 0x10;
      if (piStack_1c != (int *)0x0) {
        (**(code **)(*piStack_1c + 4))();
      }
      piStack_1c = (int *)&stack0xffffffa8;
      puStack_10 = &stack0xffffffa4;
      piVar6 = create_ApproachJobWithContinuation((int *)&piStack_1c);
      local_4._0_1_ = 0x12;
      RefSlot::assignRetaining(&piStack_28,piVar6);
      local_4._0_1_ = 0x10;
      if (piStack_1c != (int *)0x0) {
        (**(code **)(*piStack_1c + 4))();
      }
      piVar6 = piStack_28;
      puStack_10 = &stack0xffffffa0;
      FUN_00472dc0((int *)&piStack_34);
      puStack_10 = &stack0xffffffa4;
      local_4._0_1_ = 0x13;
      uVar4 = Actor::interruptJobs(piStack_3c,*(undefined4 *)((int)this + 0x14),piStack_34,(int *)0x1);
      local_4._0_1_ = 0x10;
      if (piStack_34 != (int *)0x0) {
        uVar4 = (**(code **)(*piStack_34 + 4))();
      }
      piStack_34 = (int *)0x0;
      local_4._0_1_ = 0xf;
      if (piStack_24 != (int *)0x0) {
        uVar4 = (**(code **)(*piStack_24 + 4))();
      }
      piStack_24 = (int *)0x0;
      local_4._0_1_ = 0xe;
      if (piVar5 != (int *)0x0) {
        uVar4 = (**(code **)(*piVar5 + 4))();
      }
      local_4._0_1_ = 0xd;
      if (piVar6 != (int *)0x0) {
        uVar4 = (**(code **)(*piVar6 + 4))();
      }
      local_4._0_1_ = 0xb;
      piVar6 = piStack_20;
      if (piStack_30 != (int *)0x0) {
        uVar4 = (**(code **)(*piStack_30 + 4))();
        piVar6 = piStack_20;
      }
    }
    local_4._0_1_ = 3;
    if (piVar6 != (int *)0x0) {
      uVar4 = (**(code **)(*piVar6 + 4))();
    }
    goto LAB_00441710;
  }
  piStack_1c = piStack_38;
  if (piStack_38 != (int *)0x0) {
    (**(code **)*piStack_38)();
  }
  local_4._0_1_ = 4;
  piStack_20 = piVar6;
  if (piVar6 != (int *)0x0) {
    (**(code **)*piVar6)();
  }
  local_4._0_1_ = 6;
  if (piVar6 != (int *)0x0) {
    (**(code **)(*piVar6 + 4))();
  }
  piStack_1c = (int *)&stack0xffffffa8;
  uVar3 = Actor::canInterruptJobs(piStack_3c,*(undefined4 *)((int)this + 0x14),1);
  if ((char)uVar3 == '\0') {
LAB_004414bd:
    iVar2 = *(int *)((int)this + 0x14);
    uVar4 = (**(code **)*param_1)();
    piVar5 = *(int **)(iVar2 + 0x50);
    if (piVar5 != (int *)0x0) {
      uVar4 = (**(code **)(*piVar5 + 4))();
    }
    *(undefined4 **)(iVar2 + 0x50) = param_1;
  }
  else {
    piStack_1c = (int *)&stack0xffffffa8;
    bVar1 = Actor::compareTransitionRoutes(piStack_3c,*(void **)((int)this + 0x14),(undefined4 *)0x0);
    if (!bVar1) goto LAB_004414bd;
    piStack_1c = (int *)&stack0xffffffac;
    FUN_00473690((int *)&piStack_30);
    local_4._0_1_ = 7;
    piStack_1c = (int *)&stack0xffffffa0;
    FUN_00472dc0((int *)&piStack_34);
    piStack_1c = (int *)&stack0xffffffa4;
    local_4._0_1_ = 8;
    uVar4 = Actor::interruptJobs(piStack_3c,*(undefined4 *)((int)this + 0x14),piStack_34,(int *)0x1);
    local_4._0_1_ = 7;
    if (piStack_34 != (int *)0x0) {
      uVar4 = (**(code **)(*piStack_34 + 4))();
    }
    piStack_34 = (int *)0x0;
    local_4._0_1_ = 6;
    if (piStack_30 != (int *)0x0) {
      uVar4 = (**(code **)(*piStack_30 + 4))();
    }
  }
  local_4._0_1_ = 3;
  if (piVar6 != (int *)0x0) {
    uVar4 = (**(code **)(*piVar6 + 4))();
  }
LAB_00441710:
  local_4._0_1_ = 2;
  if (piStack_38 != (int *)0x0) {
    uVar4 = (**(code **)(*piStack_38 + 4))();
  }
  piStack_38 = (int *)0x0;
  local_4._0_1_ = 1;
  if (piStack_3c != (int *)0x0) {
    uVar4 = (**(code **)(*piStack_3c + 4))();
  }
  piStack_3c = (int *)0x0;
  if (local_2c != (int *)0x0) {
    uVar4 = (**(code **)(*local_2c + 4))();
  }
  return CONCAT31((int3)((uint)uVar4 >> 8),1);
}

// ===== 0x441790  FUN_00441790  (8 байт)
void __fastcall FUN_00441790(int param_1)

{
  FUN_004410b0((int *)(param_1 + 0xc));
  return;
}

// ===== 0x4417a0  LevelScript::onStartLevel  (238 байт)  [high: Слот приёмника +0x94; тот же слот журнала 0x43deb0 пишет StartLevelMsg]
undefined4 __fastcall LevelScript::onStartLevel(int param_1)

{
  undefined4 uVar1;
  int *piVar2;
  int *piVar3;
  int *piStack_18;
  int *piStack_14;
  undefined1 *puStack_10;
  
  uVar1 = (**(code **)(**(int **)(param_1 + 0x14) + 0x30))();
  if ((char)uVar1 == '\0') {
    *(undefined1 *)(*(int *)(param_1 + 0x14) + 0x88) = 1;
    piVar2 = operator_new(8);
    if (piVar2 == (int *)0x0) {
      piVar2 = (int *)0x0;
    }
    else {
      *piVar2 = (int)&PTR_FUN_004e17cc;
      piVar2[1] = 0;
    }
    piStack_18 = piVar2;
    if (piVar2 != (int *)0x0) {
      (**(code **)*piVar2)();
    }
    local_4._0_1_ = 1;
    piStack_14 = piVar2;
    if (piVar2 != (int *)0x0) {
      (**(code **)*piVar2)();
    }
    local_4._0_1_ = 3;
    if (piVar2 != (int *)0x0) {
      (**(code **)(*piVar2 + 4))();
    }
    puStack_10 = &stack0xffffffdc;
    local_4._0_1_ = 4;
    piVar3 = FUN_0042d7b0(*(void **)(param_1 + 0x14),(int *)&piStack_18);
    local_4._0_1_ = 6;
    uVar1 = (**(code **)(*(int *)*piVar3 + 8))();
    local_4._0_1_ = 3;
    if (piStack_18 != (int *)0x0) {
      uVar1 = (**(code **)(*piStack_18 + 4))();
    }
    if (piVar2 != (int *)0x0) {
      uVar1 = (**(code **)(*piVar2 + 4))();
    }
  }
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x441890  FUN_00441890  (84 байт)
void __thiscall FUN_00441890(void *this,undefined4 *param_1,int *param_2,int *param_3)

{
  int *_Memory;
  
  while (_Memory = param_2, _Memory != param_3) {
    param_2 = (int *)*_Memory;
    if (_Memory != *(int **)((int)this + 4)) {
      *(int *)_Memory[1] = *_Memory;
      *(int *)(*_Memory + 4) = _Memory[1];
      FUN_004359c0((int)_Memory);
      _free(_Memory);
      *(int *)((int)this + 8) = *(int *)((int)this + 8) + -1;
    }
  }
  *param_1 = _Memory;
  return;
}

// ===== 0x4418f0  FUN_004418f0  (76 байт)
void __fastcall FUN_004418f0(int param_1)

{
  int *piVar1;
  int *piVar2;
  int local_4;
  
  piVar1 = *(int **)(param_1 + 0xc);
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*piVar1;
  }
  local_4 = param_1;
  FUN_00445250((void *)(param_1 + 8),&local_4,piVar2,piVar1);
  _free(*(void **)(param_1 + 0xc));
  *(undefined4 *)(param_1 + 0xc) = 0;
  *(undefined4 *)(param_1 + 0x10) = 0;
  if (*(int **)(param_1 + 4) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 4) + 4))();
  }
  *(undefined4 *)(param_1 + 4) = 0;
  return;
}

// ===== 0x441940  FUN_00441940  (122 байт)
void FUN_00441940(void)

{
  char *pcVar1;
  char *pcVar2;
  undefined1 local_50 [4];
  undefined1 local_4c;
  undefined4 local_3c;
  undefined4 local_38;
  undefined **local_34 [10];
  
  local_38 = 0xf;
  local_3c = 0;
  local_4c = 0;
  pcVar1 = "vector<T> too long";
  do {
    pcVar2 = pcVar1;
    pcVar1 = pcVar2 + 1;
  } while (*pcVar2 != '\0');
  FUN_00404530(local_50,(undefined4 *)"vector<T> too long",(uint)(pcVar2 + -0x4e7df0));
  FUN_00403fa0(local_34,local_50);
  local_34[0] = &PTR_FUN_004e5c64;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_34,&DAT_4f7ff4);
}

// ===== 0x4419c0  FUN_004419c0  (741 байт)
void __thiscall FUN_004419c0(void *this,undefined4 *param_1,int *param_2)

{
  int iVar1;
  int *_Memory;
  char *pcVar2;
  char *pcVar3;
  int *piVar4;
  undefined4 uVar5;
  int *piVar6;
  int *piVar7;
  int *piVar8;
  bool bVar9;
  undefined1 local_50 [4];
  undefined1 local_4c;
  undefined4 local_3c;
  undefined4 local_38;
  undefined **local_34 [10];
  
  _Memory = param_2;
  if (*(char *)((int)param_2 + 0x19) != '\0') {
    local_38 = 0xf;
    local_3c = 0;
    local_4c = 0;
    pcVar2 = "invalid map/set<T> iterator";
    do {
      pcVar3 = pcVar2;
      pcVar2 = pcVar3 + 1;
    } while (*pcVar3 != '\0');
    FUN_00404530(local_50,(undefined4 *)"invalid map/set<T> iterator",(uint)(pcVar3 + -0x4e6e88));
    FUN_00403fa0(local_34,local_50);
    local_34[0] = &PTR_FUN_004e5c70;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_34,&DAT_4f7f10);
  }
  FUN_0043e6c0((int *)&param_2);
  piVar7 = (int *)*_Memory;
  piVar6 = _Memory + 2;
  piVar4 = _Memory;
  if (*(char *)((int)piVar7 + 0x19) == '\0') {
    if (*(char *)(*piVar6 + 0x19) != '\0') goto LAB_00441a76;
    piVar6 = param_2 + 2;
    piVar4 = param_2;
  }
  piVar7 = (int *)*piVar6;
LAB_00441a76:
  if (piVar4 == _Memory) {
    piVar8 = (int *)_Memory[1];
    if (*(char *)((int)piVar7 + 0x19) == '\0') {
      piVar7[1] = (int)piVar8;
    }
    if (*(int **)(*(int *)((int)this + 4) + 4) == _Memory) {
      *(int **)(*(int *)((int)this + 4) + 4) = piVar7;
    }
    else if ((int *)*piVar8 == _Memory) {
      *piVar8 = (int)piVar7;
    }
    else {
      piVar8[2] = (int)piVar7;
    }
    piVar6 = *(int **)((int)this + 4);
    if ((int *)*piVar6 == _Memory) {
      piVar4 = piVar8;
      if (*(char *)((int)piVar7 + 0x19) == '\0') {
        piVar4 = (int *)FUN_0043e4a0(piVar7);
      }
      *piVar6 = (int)piVar4;
    }
    iVar1 = *(int *)((int)this + 4);
    if (*(int **)(iVar1 + 8) == _Memory) {
      if (*(char *)((int)piVar7 + 0x19) == '\0') {
        uVar5 = FUN_0043e480((int)piVar7);
        *(undefined4 *)(iVar1 + 8) = uVar5;
      }
      else {
        *(int **)(iVar1 + 8) = piVar8;
      }
    }
  }
  else {
    *(int **)(*_Memory + 4) = piVar4;
    *piVar4 = *_Memory;
    piVar8 = piVar4;
    if (piVar4 != (int *)_Memory[2]) {
      piVar8 = (int *)piVar4[1];
      if (*(char *)((int)piVar7 + 0x19) == '\0') {
        piVar7[1] = (int)piVar8;
      }
      *piVar8 = (int)piVar7;
      *piVar6 = _Memory[2];
      *(int **)(_Memory[2] + 4) = piVar4;
    }
    if (*(int **)(*(int *)((int)this + 4) + 4) == _Memory) {
      *(int **)(*(int *)((int)this + 4) + 4) = piVar4;
    }
    else {
      piVar6 = (int *)_Memory[1];
      if ((int *)*piVar6 == _Memory) {
        *piVar6 = (int)piVar4;
      }
      else {
        piVar6[2] = (int)piVar4;
      }
    }
    piVar4[1] = _Memory[1];
    iVar1 = piVar4[6];
    *(char *)(piVar4 + 6) = (char)_Memory[6];
    *(char *)(_Memory + 6) = (char)iVar1;
  }
  if ((char)_Memory[6] == '\x01') {
    if (piVar7 != *(int **)(*(int *)((int)this + 4) + 4)) {
      do {
        if ((char)piVar7[6] != '\x01') break;
        piVar6 = (int *)*piVar8;
        if (piVar7 == piVar6) {
          piVar6 = (int *)piVar8[2];
          if ((char)piVar6[6] == '\0') {
            *(undefined1 *)(piVar6 + 6) = 1;
            *(undefined1 *)(piVar8 + 6) = 0;
            FUN_0043e810(this,(int)piVar8);
            piVar6 = (int *)piVar8[2];
          }
          if (*(char *)((int)piVar6 + 0x19) == '\0') {
            if ((*(char *)(*piVar6 + 0x18) != '\x01') || (*(char *)(piVar6[2] + 0x18) != '\x01')) {
              if (*(char *)(piVar6[2] + 0x18) == '\x01') {
                *(undefined1 *)(*piVar6 + 0x18) = 1;
                *(undefined1 *)(piVar6 + 6) = 0;
                FUN_0043e4c0(this,piVar6);
                piVar6 = (int *)piVar8[2];
              }
              *(char *)(piVar6 + 6) = (char)piVar8[6];
              *(undefined1 *)(piVar8 + 6) = 1;
              *(undefined1 *)(piVar6[2] + 0x18) = 1;
              FUN_0043e810(this,(int)piVar8);
              break;
            }
LAB_00441c0a:
            *(undefined1 *)(piVar6 + 6) = 0;
          }
        }
        else {
          if ((char)piVar6[6] == '\0') {
            *(undefined1 *)(piVar6 + 6) = 1;
            *(undefined1 *)(piVar8 + 6) = 0;
            FUN_0043e4c0(this,piVar8);
            piVar6 = (int *)*piVar8;
          }
          if (*(char *)((int)piVar6 + 0x19) == '\0') {
            if ((*(char *)(piVar6[2] + 0x18) == '\x01') && (*(char *)(*piVar6 + 0x18) == '\x01'))
            goto LAB_00441c0a;
            if (*(char *)(*piVar6 + 0x18) == '\x01') {
              *(undefined1 *)(piVar6[2] + 0x18) = 1;
              *(undefined1 *)(piVar6 + 6) = 0;
              FUN_0043e810(this,(int)piVar6);
              piVar6 = (int *)*piVar8;
            }
            *(char *)(piVar6 + 6) = (char)piVar8[6];
            *(undefined1 *)(piVar8 + 6) = 1;
            *(undefined1 *)(*piVar6 + 0x18) = 1;
            FUN_0043e4c0(this,piVar8);
            break;
          }
        }
        bVar9 = piVar8 != *(int **)(*(int *)((int)this + 4) + 4);
        piVar7 = piVar8;
        piVar8 = (int *)piVar8[1];
      } while (bVar9);
    }
    *(undefined1 *)(piVar7 + 6) = 1;
  }
  if ((int *)_Memory[3] != (int *)0x0) {
    (**(code **)(*(int *)_Memory[3] + 4))();
  }
  _Memory[3] = 0;
  _free(_Memory);
  if (*(int *)((int)this + 8) != 0) {
    *(int *)((int)this + 8) = *(int *)((int)this + 8) + -1;
  }
  *param_1 = param_2;
  return;
}

// ===== 0x441cb0  FUN_00441cb0  (776 байт)
void __thiscall FUN_00441cb0(void *this,undefined4 *param_1,int *param_2)

{
  int iVar1;
  int *_Memory;
  char *pcVar2;
  char *pcVar3;
  int *piVar4;
  undefined4 uVar5;
  int *piVar6;
  int *piVar7;
  int *piVar8;
  bool bVar9;
  undefined1 local_50 [4];
  undefined1 local_4c;
  undefined4 local_3c;
  undefined4 local_38;
  undefined **local_34 [10];
  
  _Memory = param_2;
  if (*(char *)((int)param_2 + 0x3d) != '\0') {
    local_38 = 0xf;
    local_3c = 0;
    local_4c = 0;
    pcVar2 = "invalid map/set<T> iterator";
    do {
      pcVar3 = pcVar2;
      pcVar2 = pcVar3 + 1;
    } while (*pcVar3 != '\0');
    FUN_00404530(local_50,(undefined4 *)"invalid map/set<T> iterator",(uint)(pcVar3 + -0x4e6e88));
    FUN_00403fa0(local_34,local_50);
    local_34[0] = &PTR_FUN_004e5c70;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_34,&DAT_4f7f10);
  }
  FUN_0043e720((int *)&param_2);
  piVar7 = (int *)*_Memory;
  piVar6 = _Memory + 2;
  piVar4 = _Memory;
  if (*(char *)((int)piVar7 + 0x3d) == '\0') {
    if (*(char *)(*piVar6 + 0x3d) != '\0') goto LAB_00441d66;
    piVar6 = param_2 + 2;
    piVar4 = param_2;
  }
  piVar7 = (int *)*piVar6;
LAB_00441d66:
  if (piVar4 == _Memory) {
    piVar8 = (int *)_Memory[1];
    if (*(char *)((int)piVar7 + 0x3d) == '\0') {
      piVar7[1] = (int)piVar8;
    }
    if (*(int **)(*(int *)((int)this + 4) + 4) == _Memory) {
      *(int **)(*(int *)((int)this + 4) + 4) = piVar7;
    }
    else if ((int *)*piVar8 == _Memory) {
      *piVar8 = (int)piVar7;
    }
    else {
      piVar8[2] = (int)piVar7;
    }
    piVar6 = *(int **)((int)this + 4);
    if ((int *)*piVar6 == _Memory) {
      piVar4 = piVar8;
      if (*(char *)((int)piVar7 + 0x3d) == '\0') {
        piVar4 = (int *)FUN_0043e540(piVar7);
      }
      *piVar6 = (int)piVar4;
    }
    iVar1 = *(int *)((int)this + 4);
    if (*(int **)(iVar1 + 8) == _Memory) {
      if (*(char *)((int)piVar7 + 0x3d) == '\0') {
        uVar5 = FUN_0043e520((int)piVar7);
        *(undefined4 *)(iVar1 + 8) = uVar5;
      }
      else {
        *(int **)(iVar1 + 8) = piVar8;
      }
    }
  }
  else {
    *(int **)(*_Memory + 4) = piVar4;
    *piVar4 = *_Memory;
    piVar8 = piVar4;
    if (piVar4 != (int *)_Memory[2]) {
      piVar8 = (int *)piVar4[1];
      if (*(char *)((int)piVar7 + 0x3d) == '\0') {
        piVar7[1] = (int)piVar8;
      }
      *piVar8 = (int)piVar7;
      *piVar6 = _Memory[2];
      *(int **)(_Memory[2] + 4) = piVar4;
    }
    if (*(int **)(*(int *)((int)this + 4) + 4) == _Memory) {
      *(int **)(*(int *)((int)this + 4) + 4) = piVar4;
    }
    else {
      piVar6 = (int *)_Memory[1];
      if ((int *)*piVar6 == _Memory) {
        *piVar6 = (int)piVar4;
      }
      else {
        piVar6[2] = (int)piVar4;
      }
    }
    piVar4[1] = _Memory[1];
    iVar1 = piVar4[0xf];
    *(char *)(piVar4 + 0xf) = (char)_Memory[0xf];
    *(char *)(_Memory + 0xf) = (char)iVar1;
  }
  if ((char)_Memory[0xf] == '\x01') {
    if (piVar7 != *(int **)(*(int *)((int)this + 4) + 4)) {
      do {
        if ((char)piVar7[0xf] != '\x01') break;
        piVar6 = (int *)*piVar8;
        if (piVar7 == piVar6) {
          piVar6 = (int *)piVar8[2];
          if ((char)piVar6[0xf] == '\0') {
            *(undefined1 *)(piVar6 + 0xf) = 1;
            *(undefined1 *)(piVar8 + 0xf) = 0;
            FUN_0043e870(this,(int)piVar8);
            piVar6 = (int *)piVar8[2];
          }
          if (*(char *)((int)piVar6 + 0x3d) == '\0') {
            if ((*(char *)(*piVar6 + 0x3c) != '\x01') || (*(char *)(piVar6[2] + 0x3c) != '\x01')) {
              if (*(char *)(piVar6[2] + 0x3c) == '\x01') {
                *(undefined1 *)(*piVar6 + 0x3c) = 1;
                *(undefined1 *)(piVar6 + 0xf) = 0;
                FUN_0043e560(this,piVar6);
                piVar6 = (int *)piVar8[2];
              }
              *(char *)(piVar6 + 0xf) = (char)piVar8[0xf];
              *(undefined1 *)(piVar8 + 0xf) = 1;
              *(undefined1 *)(piVar6[2] + 0x3c) = 1;
              FUN_0043e870(this,(int)piVar8);
              break;
            }
LAB_00441f04:
            *(undefined1 *)(piVar6 + 0xf) = 0;
          }
        }
        else {
          if ((char)piVar6[0xf] == '\0') {
            *(undefined1 *)(piVar6 + 0xf) = 1;
            *(undefined1 *)(piVar8 + 0xf) = 0;
            FUN_0043e560(this,piVar8);
            piVar6 = (int *)*piVar8;
          }
          if (*(char *)((int)piVar6 + 0x3d) == '\0') {
            if ((*(char *)(piVar6[2] + 0x3c) == '\x01') && (*(char *)(*piVar6 + 0x3c) == '\x01'))
            goto LAB_00441f04;
            if (*(char *)(*piVar6 + 0x3c) == '\x01') {
              *(undefined1 *)(piVar6[2] + 0x3c) = 1;
              *(undefined1 *)(piVar6 + 0xf) = 0;
              FUN_0043e870(this,(int)piVar6);
              piVar6 = (int *)*piVar8;
            }
            *(char *)(piVar6 + 0xf) = (char)piVar8[0xf];
            *(undefined1 *)(piVar8 + 0xf) = 1;
            *(undefined1 *)(*piVar6 + 0x3c) = 1;
            FUN_0043e560(this,piVar8);
            break;
          }
        }
        bVar9 = piVar8 != *(int **)(*(int *)((int)this + 4) + 4);
        piVar7 = piVar8;
        piVar8 = (int *)piVar8[1];
      } while (bVar9);
    }
    *(undefined1 *)(piVar7 + 0xf) = 1;
  }
  ActionRecord::releaseFields(_Memory + 4);
  piVar6 = (int *)_Memory[3];
  if (piVar6 != (int *)0x0) {
    (**(code **)(*piVar6 + 4))();
  }
  _Memory[3] = 0;
  _free(_Memory);
  if (*(int *)((int)this + 8) != 0) {
    *(int *)((int)this + 8) = *(int *)((int)this + 8) + -1;
  }
  *param_1 = param_2;
  return;
}

// ===== 0x441fc0  FUN_00441fc0  (741 байт)
void __thiscall FUN_00441fc0(void *this,undefined4 *param_1,int *param_2)

{
  int iVar1;
  int *_Memory;
  char *pcVar2;
  char *pcVar3;
  int *piVar4;
  undefined4 uVar5;
  int *piVar6;
  int *piVar7;
  int *piVar8;
  bool bVar9;
  undefined1 local_50 [4];
  undefined1 local_4c;
  undefined4 local_3c;
  undefined4 local_38;
  undefined **local_34 [10];
  
  _Memory = param_2;
  if (*(char *)((int)param_2 + 0x15) != '\0') {
    local_38 = 0xf;
    local_3c = 0;
    local_4c = 0;
    pcVar2 = "invalid map/set<T> iterator";
    do {
      pcVar3 = pcVar2;
      pcVar2 = pcVar3 + 1;
    } while (*pcVar3 != '\0');
    FUN_00404530(local_50,(undefined4 *)"invalid map/set<T> iterator",(uint)(pcVar3 + -0x4e6e88));
    FUN_00403fa0(local_34,local_50);
    local_34[0] = &PTR_FUN_004e5c70;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_34,&DAT_4f7f10);
  }
  FUN_00435860((int *)&param_2);
  piVar7 = (int *)*_Memory;
  piVar6 = _Memory + 2;
  piVar4 = _Memory;
  if (*(char *)((int)piVar7 + 0x15) == '\0') {
    if (*(char *)(*piVar6 + 0x15) != '\0') goto LAB_00442076;
    piVar6 = param_2 + 2;
    piVar4 = param_2;
  }
  piVar7 = (int *)*piVar6;
LAB_00442076:
  if (piVar4 == _Memory) {
    piVar8 = (int *)_Memory[1];
    if (*(char *)((int)piVar7 + 0x15) == '\0') {
      piVar7[1] = (int)piVar8;
    }
    if (*(int **)(*(int *)((int)this + 4) + 4) == _Memory) {
      *(int **)(*(int *)((int)this + 4) + 4) = piVar7;
    }
    else if ((int *)*piVar8 == _Memory) {
      *piVar8 = (int)piVar7;
    }
    else {
      piVar8[2] = (int)piVar7;
    }
    piVar6 = *(int **)((int)this + 4);
    if ((int *)*piVar6 == _Memory) {
      piVar4 = piVar8;
      if (*(char *)((int)piVar7 + 0x15) == '\0') {
        piVar4 = (int *)FUN_00435840(piVar7);
      }
      *piVar6 = (int)piVar4;
    }
    iVar1 = *(int *)((int)this + 4);
    if (*(int **)(iVar1 + 8) == _Memory) {
      if (*(char *)((int)piVar7 + 0x15) == '\0') {
        uVar5 = FUN_00435820((int)piVar7);
        *(undefined4 *)(iVar1 + 8) = uVar5;
      }
      else {
        *(int **)(iVar1 + 8) = piVar8;
      }
    }
  }
  else {
    *(int **)(*_Memory + 4) = piVar4;
    *piVar4 = *_Memory;
    piVar8 = piVar4;
    if (piVar4 != (int *)_Memory[2]) {
      piVar8 = (int *)piVar4[1];
      if (*(char *)((int)piVar7 + 0x15) == '\0') {
        piVar7[1] = (int)piVar8;
      }
      *piVar8 = (int)piVar7;
      *piVar6 = _Memory[2];
      *(int **)(_Memory[2] + 4) = piVar4;
    }
    if (*(int **)(*(int *)((int)this + 4) + 4) == _Memory) {
      *(int **)(*(int *)((int)this + 4) + 4) = piVar4;
    }
    else {
      piVar6 = (int *)_Memory[1];
      if ((int *)*piVar6 == _Memory) {
        *piVar6 = (int)piVar4;
      }
      else {
        piVar6[2] = (int)piVar4;
      }
    }
    piVar4[1] = _Memory[1];
    iVar1 = piVar4[5];
    *(char *)(piVar4 + 5) = (char)_Memory[5];
    *(char *)(_Memory + 5) = (char)iVar1;
  }
  if ((char)_Memory[5] == '\x01') {
    if (piVar7 != *(int **)(*(int *)((int)this + 4) + 4)) {
      do {
        if ((char)piVar7[5] != '\x01') break;
        piVar6 = (int *)*piVar8;
        if (piVar7 == piVar6) {
          piVar6 = (int *)piVar8[2];
          if ((char)piVar6[5] == '\0') {
            *(undefined1 *)(piVar6 + 5) = 1;
            *(undefined1 *)(piVar8 + 5) = 0;
            FUN_0043e8d0(this,(int)piVar8);
            piVar6 = (int *)piVar8[2];
          }
          if (*(char *)((int)piVar6 + 0x15) == '\0') {
            if ((*(char *)(*piVar6 + 0x14) != '\x01') || (*(char *)(piVar6[2] + 0x14) != '\x01')) {
              if (*(char *)(piVar6[2] + 0x14) == '\x01') {
                *(undefined1 *)(*piVar6 + 0x14) = 1;
                *(undefined1 *)(piVar6 + 5) = 0;
                FUN_0043e5c0(this,piVar6);
                piVar6 = (int *)piVar8[2];
              }
              *(char *)(piVar6 + 5) = (char)piVar8[5];
              *(undefined1 *)(piVar8 + 5) = 1;
              *(undefined1 *)(piVar6[2] + 0x14) = 1;
              FUN_0043e8d0(this,(int)piVar8);
              break;
            }
LAB_0044220a:
            *(undefined1 *)(piVar6 + 5) = 0;
          }
        }
        else {
          if ((char)piVar6[5] == '\0') {
            *(undefined1 *)(piVar6 + 5) = 1;
            *(undefined1 *)(piVar8 + 5) = 0;
            FUN_0043e5c0(this,piVar8);
            piVar6 = (int *)*piVar8;
          }
          if (*(char *)((int)piVar6 + 0x15) == '\0') {
            if ((*(char *)(piVar6[2] + 0x14) == '\x01') && (*(char *)(*piVar6 + 0x14) == '\x01'))
            goto LAB_0044220a;
            if (*(char *)(*piVar6 + 0x14) == '\x01') {
              *(undefined1 *)(piVar6[2] + 0x14) = 1;
              *(undefined1 *)(piVar6 + 5) = 0;
              FUN_0043e8d0(this,(int)piVar6);
              piVar6 = (int *)*piVar8;
            }
            *(char *)(piVar6 + 5) = (char)piVar8[5];
            *(undefined1 *)(piVar8 + 5) = 1;
            *(undefined1 *)(*piVar6 + 0x14) = 1;
            FUN_0043e5c0(this,piVar8);
            break;
          }
        }
        bVar9 = piVar8 != *(int **)(*(int *)((int)this + 4) + 4);
        piVar7 = piVar8;
        piVar8 = (int *)piVar8[1];
      } while (bVar9);
    }
    *(undefined1 *)(piVar7 + 5) = 1;
  }
  if ((int *)_Memory[3] != (int *)0x0) {
    (**(code **)(*(int *)_Memory[3] + 4))();
  }
  _Memory[3] = 0;
  _free(_Memory);
  if (*(int *)((int)this + 8) != 0) {
    *(int *)((int)this + 8) = *(int *)((int)this + 8) + -1;
  }
  *param_1 = param_2;
  return;
}

// ===== 0x4422b0  FUN_004422b0  (741 байт)
void __thiscall FUN_004422b0(void *this,undefined4 *param_1,int *param_2)

{
  int iVar1;
  int *_Memory;
  char *pcVar2;
  char *pcVar3;
  int *piVar4;
  undefined4 uVar5;
  int *piVar6;
  int *piVar7;
  int *piVar8;
  bool bVar9;
  undefined1 local_50 [4];
  undefined1 local_4c;
  undefined4 local_3c;
  undefined4 local_38;
  undefined **local_34 [10];
  
  _Memory = param_2;
  if (*(char *)((int)param_2 + 0x1d) != '\0') {
    local_38 = 0xf;
    local_3c = 0;
    local_4c = 0;
    pcVar2 = "invalid map/set<T> iterator";
    do {
      pcVar3 = pcVar2;
      pcVar2 = pcVar3 + 1;
    } while (*pcVar3 != '\0');
    FUN_00404530(local_50,(undefined4 *)"invalid map/set<T> iterator",(uint)(pcVar3 + -0x4e6e88));
    FUN_00403fa0(local_34,local_50);
    local_34[0] = &PTR_FUN_004e5c70;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_34,&DAT_4f7f10);
  }
  FUN_0043e780((int *)&param_2);
  piVar7 = (int *)*_Memory;
  piVar6 = _Memory + 2;
  piVar4 = _Memory;
  if (*(char *)((int)piVar7 + 0x1d) == '\0') {
    if (*(char *)(*piVar6 + 0x1d) != '\0') goto LAB_00442366;
    piVar6 = param_2 + 2;
    piVar4 = param_2;
  }
  piVar7 = (int *)*piVar6;
LAB_00442366:
  if (piVar4 == _Memory) {
    piVar8 = (int *)_Memory[1];
    if (*(char *)((int)piVar7 + 0x1d) == '\0') {
      piVar7[1] = (int)piVar8;
    }
    if (*(int **)(*(int *)((int)this + 4) + 4) == _Memory) {
      *(int **)(*(int *)((int)this + 4) + 4) = piVar7;
    }
    else if ((int *)*piVar8 == _Memory) {
      *piVar8 = (int)piVar7;
    }
    else {
      piVar8[2] = (int)piVar7;
    }
    piVar6 = *(int **)((int)this + 4);
    if ((int *)*piVar6 == _Memory) {
      piVar4 = piVar8;
      if (*(char *)((int)piVar7 + 0x1d) == '\0') {
        piVar4 = (int *)FUN_0043e640(piVar7);
      }
      *piVar6 = (int)piVar4;
    }
    iVar1 = *(int *)((int)this + 4);
    if (*(int **)(iVar1 + 8) == _Memory) {
      if (*(char *)((int)piVar7 + 0x1d) == '\0') {
        uVar5 = FUN_0043e620((int)piVar7);
        *(undefined4 *)(iVar1 + 8) = uVar5;
      }
      else {
        *(int **)(iVar1 + 8) = piVar8;
      }
    }
  }
  else {
    *(int **)(*_Memory + 4) = piVar4;
    *piVar4 = *_Memory;
    piVar8 = piVar4;
    if (piVar4 != (int *)_Memory[2]) {
      piVar8 = (int *)piVar4[1];
      if (*(char *)((int)piVar7 + 0x1d) == '\0') {
        piVar7[1] = (int)piVar8;
      }
      *piVar8 = (int)piVar7;
      *piVar6 = _Memory[2];
      *(int **)(_Memory[2] + 4) = piVar4;
    }
    if (*(int **)(*(int *)((int)this + 4) + 4) == _Memory) {
      *(int **)(*(int *)((int)this + 4) + 4) = piVar4;
    }
    else {
      piVar6 = (int *)_Memory[1];
      if ((int *)*piVar6 == _Memory) {
        *piVar6 = (int)piVar4;
      }
      else {
        piVar6[2] = (int)piVar4;
      }
    }
    piVar4[1] = _Memory[1];
    iVar1 = piVar4[7];
    *(char *)(piVar4 + 7) = (char)_Memory[7];
    *(char *)(_Memory + 7) = (char)iVar1;
  }
  if ((char)_Memory[7] == '\x01') {
    if (piVar7 != *(int **)(*(int *)((int)this + 4) + 4)) {
      do {
        if ((char)piVar7[7] != '\x01') break;
        piVar6 = (int *)*piVar8;
        if (piVar7 == piVar6) {
          piVar6 = (int *)piVar8[2];
          if ((char)piVar6[7] == '\0') {
            *(undefined1 *)(piVar6 + 7) = 1;
            *(undefined1 *)(piVar8 + 7) = 0;
            FUN_0043e930(this,(int)piVar8);
            piVar6 = (int *)piVar8[2];
          }
          if (*(char *)((int)piVar6 + 0x1d) == '\0') {
            if ((*(char *)(*piVar6 + 0x1c) != '\x01') || (*(char *)(piVar6[2] + 0x1c) != '\x01')) {
              if (*(char *)(piVar6[2] + 0x1c) == '\x01') {
                *(undefined1 *)(*piVar6 + 0x1c) = 1;
                *(undefined1 *)(piVar6 + 7) = 0;
                FUN_0043e660(this,piVar6);
                piVar6 = (int *)piVar8[2];
              }
              *(char *)(piVar6 + 7) = (char)piVar8[7];
              *(undefined1 *)(piVar8 + 7) = 1;
              *(undefined1 *)(piVar6[2] + 0x1c) = 1;
              FUN_0043e930(this,(int)piVar8);
              break;
            }
LAB_004424fa:
            *(undefined1 *)(piVar6 + 7) = 0;
          }
        }
        else {
          if ((char)piVar6[7] == '\0') {
            *(undefined1 *)(piVar6 + 7) = 1;
            *(undefined1 *)(piVar8 + 7) = 0;
            FUN_0043e660(this,piVar8);
            piVar6 = (int *)*piVar8;
          }
          if (*(char *)((int)piVar6 + 0x1d) == '\0') {
            if ((*(char *)(piVar6[2] + 0x1c) == '\x01') && (*(char *)(*piVar6 + 0x1c) == '\x01'))
            goto LAB_004424fa;
            if (*(char *)(*piVar6 + 0x1c) == '\x01') {
              *(undefined1 *)(piVar6[2] + 0x1c) = 1;
              *(undefined1 *)(piVar6 + 7) = 0;
              FUN_0043e930(this,(int)piVar6);
              piVar6 = (int *)*piVar8;
            }
            *(char *)(piVar6 + 7) = (char)piVar8[7];
            *(undefined1 *)(piVar8 + 7) = 1;
            *(undefined1 *)(*piVar6 + 0x1c) = 1;
            FUN_0043e660(this,piVar8);
            break;
          }
        }
        bVar9 = piVar8 != *(int **)(*(int *)((int)this + 4) + 4);
        piVar7 = piVar8;
        piVar8 = (int *)piVar8[1];
      } while (bVar9);
    }
    *(undefined1 *)(piVar7 + 7) = 1;
  }
  if ((int *)_Memory[3] != (int *)0x0) {
    (**(code **)(*(int *)_Memory[3] + 4))();
  }
  _Memory[3] = 0;
  _free(_Memory);
  if (*(int *)((int)this + 8) != 0) {
    *(int *)((int)this + 8) = *(int *)((int)this + 8) + -1;
  }
  *param_1 = param_2;
  return;
}

// ===== 0x4425a0  FUN_004425a0  (62 байт)
void FUN_004425a0(int *param_1)

{
  char cVar1;
  int *piVar2;
  
  cVar1 = *(char *)((int)param_1 + 0x19);
  while (cVar1 == '\0') {
    FUN_004425a0((int *)param_1[2]);
    piVar2 = (int *)*param_1;
    FUN_00475460((int)param_1);
    _free(param_1);
    param_1 = piVar2;
    cVar1 = *(char *)((int)piVar2 + 0x19);
  }
  return;
}

// ===== 0x4425e0  FUN_004425e0  (62 байт)
void FUN_004425e0(int *param_1)

{
  char cVar1;
  int *piVar2;
  
  cVar1 = *(char *)((int)param_1 + 0x3d);
  while (cVar1 == '\0') {
    FUN_004425e0((int *)param_1[2]);
    piVar2 = (int *)*param_1;
    FUN_00441790((int)param_1);
    _free(param_1);
    param_1 = piVar2;
    cVar1 = *(char *)((int)piVar2 + 0x3d);
  }
  return;
}

// ===== 0x442620  FUN_00442620  (62 байт)
void FUN_00442620(int *param_1)

{
  char cVar1;
  int *piVar2;
  
  cVar1 = *(char *)((int)param_1 + 0x15);
  while (cVar1 == '\0') {
    FUN_00442620((int *)param_1[2]);
    piVar2 = (int *)*param_1;
    FUN_00475460((int)param_1);
    _free(param_1);
    param_1 = piVar2;
    cVar1 = *(char *)((int)piVar2 + 0x15);
  }
  return;
}

// ===== 0x442660  FUN_00442660  (62 байт)
void FUN_00442660(int *param_1)

{
  char cVar1;
  int *piVar2;
  
  cVar1 = *(char *)((int)param_1 + 0x1d);
  while (cVar1 == '\0') {
    FUN_00442660((int *)param_1[2]);
    piVar2 = (int *)*param_1;
    FUN_00475460((int)param_1);
    _free(param_1);
    param_1 = piVar2;
    cVar1 = *(char *)((int)piVar2 + 0x1d);
  }
  return;
}

// ===== 0x4426a0  FUN_004426a0  (57 байт)
void __fastcall FUN_004426a0(int param_1)

{
  if (*(int **)(param_1 + 4) != (int *)0x0) {
    FUN_00443d60(*(int **)(param_1 + 4),*(int **)(param_1 + 8));
    _free(*(void **)(param_1 + 4));
  }
  *(undefined4 *)(param_1 + 4) = 0;
  *(undefined4 *)(param_1 + 8) = 0;
  *(undefined4 *)(param_1 + 0xc) = 0;
  return;
}

// ===== 0x4426e0  FUN_004426e0  (128 байт)
void __fastcall FUN_004426e0(int param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 local_10;
  
  piVar1 = *(int **)(param_1 + 0xc);
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*piVar1;
  }
  FUN_00441890((void *)(param_1 + 8),&local_10,piVar2,piVar1);
  _free(*(void **)(param_1 + 0xc));
  *(undefined4 *)(param_1 + 0xc) = 0;
  *(undefined4 *)(param_1 + 0x10) = 0;
  if (*(int **)(param_1 + 4) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 4) + 4))();
  }
  *(undefined4 *)(param_1 + 4) = 0;
  return;
}

// ===== 0x442760  FUN_00442760  (183 байт)
void __thiscall FUN_00442760(void *this,undefined4 *param_1,int *param_2,int *param_3)

{
  char cVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  int *piVar5;
  int *piVar6;
  
  piVar4 = param_3;
  piVar6 = *(int **)((int)this + 4);
  piVar2 = param_2;
  if ((param_2 == (int *)*piVar6) && (param_3 == piVar6)) {
    FUN_004425a0((int *)piVar6[1]);
    *(int *)(*(int *)((int)this + 4) + 4) = *(int *)((int)this + 4);
    *(undefined4 *)((int)this + 8) = 0;
    *(undefined4 *)*(undefined4 *)((int)this + 4) = *(undefined4 *)((int)this + 4);
    *(int *)(*(int *)((int)this + 4) + 8) = *(int *)((int)this + 4);
    *param_1 = **(undefined4 **)((int)this + 4);
    return;
  }
  while (piVar2 != piVar4) {
    piVar6 = piVar2;
    if (*(char *)((int)piVar2 + 0x19) == '\0') {
      piVar6 = (int *)piVar2[2];
      if (*(char *)((int)piVar6 + 0x19) == '\0') {
        cVar1 = *(char *)(*piVar6 + 0x19);
        piVar3 = (int *)*piVar6;
        while (cVar1 == '\0') {
          cVar1 = *(char *)(*piVar3 + 0x19);
          piVar6 = piVar3;
          piVar3 = (int *)*piVar3;
        }
      }
      else {
        cVar1 = *(char *)(piVar2[1] + 0x19);
        piVar5 = (int *)piVar2[1];
        piVar3 = piVar2;
        while ((piVar6 = piVar5, cVar1 == '\0' && (piVar3 == (int *)piVar6[2]))) {
          cVar1 = *(char *)(piVar6[1] + 0x19);
          piVar5 = (int *)piVar6[1];
          piVar3 = piVar6;
        }
      }
    }
    FUN_004419c0(this,&param_2,piVar2);
    piVar2 = piVar6;
  }
  *param_1 = piVar2;
  return;
}

// ===== 0x442820  FUN_00442820  (183 байт)
void __thiscall FUN_00442820(void *this,undefined4 *param_1,int *param_2,int *param_3)

{
  char cVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  int *piVar5;
  int *piVar6;
  
  piVar4 = param_3;
  piVar6 = *(int **)((int)this + 4);
  piVar2 = param_2;
  if ((param_2 == (int *)*piVar6) && (param_3 == piVar6)) {
    FUN_004425e0((int *)piVar6[1]);
    *(int *)(*(int *)((int)this + 4) + 4) = *(int *)((int)this + 4);
    *(undefined4 *)((int)this + 8) = 0;
    *(undefined4 *)*(undefined4 *)((int)this + 4) = *(undefined4 *)((int)this + 4);
    *(int *)(*(int *)((int)this + 4) + 8) = *(int *)((int)this + 4);
    *param_1 = **(undefined4 **)((int)this + 4);
    return;
  }
  while (piVar2 != piVar4) {
    piVar6 = piVar2;
    if (*(char *)((int)piVar2 + 0x3d) == '\0') {
      piVar6 = (int *)piVar2[2];
      if (*(char *)((int)piVar6 + 0x3d) == '\0') {
        cVar1 = *(char *)(*piVar6 + 0x3d);
        piVar3 = (int *)*piVar6;
        while (cVar1 == '\0') {
          cVar1 = *(char *)(*piVar3 + 0x3d);
          piVar6 = piVar3;
          piVar3 = (int *)*piVar3;
        }
      }
      else {
        cVar1 = *(char *)(piVar2[1] + 0x3d);
        piVar5 = (int *)piVar2[1];
        piVar3 = piVar2;
        while ((piVar6 = piVar5, cVar1 == '\0' && (piVar3 == (int *)piVar6[2]))) {
          cVar1 = *(char *)(piVar6[1] + 0x3d);
          piVar5 = (int *)piVar6[1];
          piVar3 = piVar6;
        }
      }
    }
    FUN_00441cb0(this,&param_2,piVar2);
    piVar2 = piVar6;
  }
  *param_1 = piVar2;
  return;
}

// ===== 0x4428e0  FUN_004428e0  (183 байт)
void __thiscall FUN_004428e0(void *this,undefined4 *param_1,int *param_2,int *param_3)

{
  char cVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  int *piVar5;
  int *piVar6;
  
  piVar4 = param_3;
  piVar6 = *(int **)((int)this + 4);
  piVar2 = param_2;
  if ((param_2 == (int *)*piVar6) && (param_3 == piVar6)) {
    FUN_00442620((int *)piVar6[1]);
    *(int *)(*(int *)((int)this + 4) + 4) = *(int *)((int)this + 4);
    *(undefined4 *)((int)this + 8) = 0;
    *(undefined4 *)*(undefined4 *)((int)this + 4) = *(undefined4 *)((int)this + 4);
    *(int *)(*(int *)((int)this + 4) + 8) = *(int *)((int)this + 4);
    *param_1 = **(undefined4 **)((int)this + 4);
    return;
  }
  while (piVar2 != piVar4) {
    piVar6 = piVar2;
    if (*(char *)((int)piVar2 + 0x15) == '\0') {
      piVar6 = (int *)piVar2[2];
      if (*(char *)((int)piVar6 + 0x15) == '\0') {
        cVar1 = *(char *)(*piVar6 + 0x15);
        piVar3 = (int *)*piVar6;
        while (cVar1 == '\0') {
          cVar1 = *(char *)(*piVar3 + 0x15);
          piVar6 = piVar3;
          piVar3 = (int *)*piVar3;
        }
      }
      else {
        cVar1 = *(char *)(piVar2[1] + 0x15);
        piVar5 = (int *)piVar2[1];
        piVar3 = piVar2;
        while ((piVar6 = piVar5, cVar1 == '\0' && (piVar3 == (int *)piVar6[2]))) {
          cVar1 = *(char *)(piVar6[1] + 0x15);
          piVar5 = (int *)piVar6[1];
          piVar3 = piVar6;
        }
      }
    }
    FUN_00441fc0(this,&param_2,piVar2);
    piVar2 = piVar6;
  }
  *param_1 = piVar2;
  return;
}

// ===== 0x4429a0  FUN_004429a0  (183 байт)
void __thiscall FUN_004429a0(void *this,undefined4 *param_1,int *param_2,int *param_3)

{
  char cVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  int *piVar5;
  int *piVar6;
  
  piVar4 = param_3;
  piVar6 = *(int **)((int)this + 4);
  piVar2 = param_2;
  if ((param_2 == (int *)*piVar6) && (param_3 == piVar6)) {
    FUN_00442660((int *)piVar6[1]);
    *(int *)(*(int *)((int)this + 4) + 4) = *(int *)((int)this + 4);
    *(undefined4 *)((int)this + 8) = 0;
    *(undefined4 *)*(undefined4 *)((int)this + 4) = *(undefined4 *)((int)this + 4);
    *(int *)(*(int *)((int)this + 4) + 8) = *(int *)((int)this + 4);
    *param_1 = **(undefined4 **)((int)this + 4);
    return;
  }
  while (piVar2 != piVar4) {
    piVar6 = piVar2;
    if (*(char *)((int)piVar2 + 0x1d) == '\0') {
      piVar6 = (int *)piVar2[2];
      if (*(char *)((int)piVar6 + 0x1d) == '\0') {
        cVar1 = *(char *)(*piVar6 + 0x1d);
        piVar3 = (int *)*piVar6;
        while (cVar1 == '\0') {
          cVar1 = *(char *)(*piVar3 + 0x1d);
          piVar6 = piVar3;
          piVar3 = (int *)*piVar3;
        }
      }
      else {
        cVar1 = *(char *)(piVar2[1] + 0x1d);
        piVar5 = (int *)piVar2[1];
        piVar3 = piVar2;
        while ((piVar6 = piVar5, cVar1 == '\0' && (piVar3 == (int *)piVar6[2]))) {
          cVar1 = *(char *)(piVar6[1] + 0x1d);
          piVar5 = (int *)piVar6[1];
          piVar3 = piVar6;
        }
      }
    }
    FUN_004422b0(this,&param_2,piVar2);
    piVar2 = piVar6;
  }
  *param_1 = piVar2;
  return;
}

// ===== 0x442a60  LevelScript::collectMissingContents  (617 байт)  [high: Level_core_neighbor_ai.cpp:3600. L3600: 0x449c70 перечисляет объекты; 0x447b10 даёт ключи; если у получателя нет предмета то 0x437ac0 меняет количества на +1 и −1]
undefined4 __fastcall LevelScript::collectMissingContents(int param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 *extraout_EAX;
  int *unaff_EBX;
  int *piVar4;
  int *piVar5;
  int *piStack_40;
  int *local_3c;
  int *local_38;
  int *piStack_34;
  int *piStack_30;
  undefined1 auStack_2c [4];
  int *piStack_28;
  undefined4 uStack_24;
  undefined1 auStack_20 [4];
  int *piStack_1c;
  int *piStack_18;
  undefined4 uStack_14;
  void *pvStack_10;
  
  FUN_00418130(*(void **)(param_1 + 0x14),(int *)&local_3c);
  puVar2 = (undefined4 *)(**(code **)(**(int **)(param_1 + 0x14) + 0x10))();
  local_38 = (int *)&stack0xffffffa4;
  puStack_8._0_1_ = 2;
  puVar2 = Level::findGLObject(piStack_40,(undefined4 *)&stack0xffffffb8,(undefined4 *)*puVar2);
  puStack_8._0_1_ = 4;
  if (local_3c != (int *)0x0) {
    puVar2 = (undefined4 *)(**(code **)(*local_3c + 4))();
  }
  local_3c = (int *)0x0;
  if (unaff_EBX != (int *)0x0) {
    piStack_1c = (int *)0x0;
    piStack_18 = (int *)0x0;
    uStack_14 = 0;
    Level::appendObjects(piStack_40,auStack_20);
    local_38 = piStack_18;
    piVar4 = piStack_1c;
    if (piStack_1c != piStack_18) {
      do {
        iVar3 = (**(code **)(*(int *)*piVar4 + 8))();
        if (iVar3 == 1) {
          piVar1 = (int *)*piVar4;
          piStack_34 = piVar1;
          if (piVar1 != (int *)0x0) {
            (**(code **)*piVar1)();
          }
          puStack_8._0_1_ = 6;
          piStack_30 = piVar1;
          if (piVar1 != (int *)0x0) {
            (**(code **)*piVar1)();
          }
          puStack_8._0_1_ = 8;
          if (piVar1 != (int *)0x0) {
            (**(code **)(*piVar1 + 4))();
          }
          piStack_28 = (int *)FUN_00441090();
          uStack_24 = 0;
          GLObject::appendPositiveContentNames(piVar1,auStack_2c);
          if (piStack_28 == (int *)0x0) {
            piVar5 = (int *)0x0;
          }
          else {
            piVar5 = (int *)*piStack_28;
          }
          if (piVar5 != piStack_28) {
            do {
              piStack_34 = (int *)&stack0xffffffa4;
              iVar3 = GLObject::getContentCount(unaff_EBX,(undefined4 *)piVar5[2]);
              if (iVar3 == 0) {
                piStack_34 = (int *)&stack0xffffff9c;
                World::applyInventoryDelta(*(void **)(param_1 + 0x14),unaff_EBX,(undefined4 *)piVar5[2],1);
                piStack_34 = (int *)&stack0xffffff9c;
                World::applyInventoryDelta(*(void **)(param_1 + 0x14),piVar1,(undefined4 *)piVar5[2],-1);
              }
              piVar5 = (int *)*piVar5;
            } while (piVar5 != piStack_28);
          }
          puStack_8._0_1_ = 8;
          if (piStack_28 == (int *)0x0) {
            piVar5 = (int *)0x0;
          }
          else {
            piVar5 = (int *)*piStack_28;
          }
          FUN_00441890(auStack_2c,&piStack_34,piVar5,piStack_28);
          _free(piStack_28);
          piStack_28 = (int *)0x0;
          uStack_24 = 0;
          if (piVar1 != (int *)0x0) {
            (**(code **)(*piVar1 + 4))();
          }
        }
        piVar4 = piVar4 + 1;
      } while (piVar4 != local_38);
    }
    piVar1 = piStack_18;
    puStack_8._0_1_ = 4;
    puVar2 = (undefined4 *)0x0;
    piVar4 = piStack_1c;
    if (piStack_1c != (int *)0x0) {
      for (; piVar4 != piVar1; piVar4 = piVar4 + 1) {
        FUN_0044bb80(piVar4);
      }
      _free(piStack_1c);
      puVar2 = extraout_EAX;
    }
  }
  puStack_8._0_1_ = 1;
  if (unaff_EBX != (int *)0x0) {
    puVar2 = (undefined4 *)(**(code **)(*unaff_EBX + 4))();
  }
  if (piStack_40 != (int *)0x0) {
    puVar2 = (undefined4 *)(**(code **)(*piStack_40 + 4))();
  }
  return CONCAT31((int3)((uint)puVar2 >> 8),1);
}

// ===== 0x442cd0  create_Room  (144 байт)  [high: Level_core_neighbor_ai.cpp:3722. L3722: Объект 0x28 байт с vtable 0x4e17d8; 0x44be80 получает имя и две пары координат из 0x442e60]
undefined4 * __thiscall
create_Room(void *this,undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x28);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    Room::init(this_00,(undefined4 *)*param_1,param_2,param_3);
    *this_00 = &PTR_FUN_004e17d8;
    this_00[9] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x442d60  FUN_00442d60  (151 байт)
void __fastcall FUN_00442d60(int param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 local_10;
  
  piVar1 = *(int **)(param_1 + 0x14);
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*piVar1;
  }
  FUN_00441890((void *)(param_1 + 0x10),&local_10,piVar2,piVar1);
  _free(*(void **)(param_1 + 0x14));
  *(undefined4 *)(param_1 + 0x14) = 0;
  *(undefined4 *)(param_1 + 0x18) = 0;
  if (*(int **)(param_1 + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0xc) + 4))();
  }
  *(undefined4 *)(param_1 + 0xc) = 0;
  if (*(int **)(param_1 + 8) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 8) + 4))();
  }
  *(undefined4 *)(param_1 + 8) = 0;
  return;
}

// ===== 0x442e00  Combination::initFromRefs  (91 байт)  [high: Level_core_neighbor_ai.cpp:3775. L3775: Разыменовывает шесть полей 0x442fe0; вызывает 0x44a4d0 и устанавливает vtable 0x4e17e0]
undefined4 * __thiscall
Combination::initFromRefs(void *this,undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,
            undefined4 *param_4,undefined1 *param_5,undefined1 *param_6)

{
  Combination::init(this,*param_1,(undefined4 *)*param_2,(undefined4 *)*param_3,*param_4,*param_5,
               *param_6);
  *(undefined ***)this = &PTR_FUN_004e17e0;
  *(undefined4 *)((int)this + 0x24) = 0;
  return this;
}

// ===== 0x442e60  LevelScript::onCreateRoom  (226 байт)  [high: Level_core_neighbor_ai.cpp:3788. L3788: Сохраняет имя в +4; path1 и path2 в 0x442cd0; 0x449ac0 регистрирует комнату; схема 0x43c890]
undefined4 __thiscall LevelScript::onCreateRoom(void *this,int param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int *piVar3;
  int *piStack_1c;
  int *local_18;
  int *piStack_14;
  undefined1 *puStack_10;
  
  FUN_00418130(*(void **)((int)this + 0x14),(int *)&local_18);
  piVar3 = (int *)((int)this + 4);
  if (*(undefined4 **)(param_1 + 4) != (undefined4 *)0x0) {
    (**(code **)**(undefined4 **)(param_1 + 4))();
  }
  if ((int *)*piVar3 != (int *)0x0) {
    (**(code **)(*(int *)*piVar3 + 4))();
  }
  *piVar3 = *(int *)(param_1 + 4);
  puVar1 = create_Room(&piStack_1c,piVar3,(undefined4 *)(param_1 + 0x10),
                        (undefined4 *)(param_1 + 0x18));
  piVar3 = (int *)*puVar1;
  local_4._0_1_ = 2;
  piStack_14 = piVar3;
  if (piVar3 != (int *)0x0) {
    (**(code **)*piVar3)();
  }
  local_4._0_1_ = 4;
  if (piStack_1c != (int *)0x0) {
    (**(code **)(*piStack_1c + 4))();
  }
  puStack_10 = &stack0xffffffd8;
  piStack_1c = (int *)0x0;
  uVar2 = Level::registerRoom(local_18,piVar3);
  local_4._0_1_ = 1;
  if (piVar3 != (int *)0x0) {
    uVar2 = (**(code **)(*piVar3 + 4))();
  }
  if (local_18 != (int *)0x0) {
    uVar2 = (**(code **)(*local_18 + 4))();
  }
  return CONCAT31((int3)((uint)uVar2 >> 8),1);
}

// ===== 0x442f50  create_Combination  (132 байт)  [high: Level_core_neighbor_ai.cpp:3834. L3834: Создаёт объект 0x28 байт через 0x442e00 и возвращает ссылку вызывающему 0x442fe0]
undefined4 * __thiscall
create_Combination(void *this,undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,
            undefined4 *param_4,undefined1 *param_5,undefined1 *param_6)

{
  void *this_00;
  undefined4 *puVar1;
  
  this_00 = operator_new(0x28);
  if (this_00 == (void *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1 = Combination::initFromRefs(this_00,param_1,param_2,param_3,param_4,param_5,param_6);
  }
  *(undefined4 **)this = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return this;
}

// ===== 0x442fe0  LevelScript::onCreateCombination  (220 байт)  [high: Level_core_neighbor_ai.cpp:3857. L3857: Запоминает ID в +0x10 и передаёт поля сообщения из 0x43d470 в 0x442f50 и 0x449b80]
undefined4 __thiscall LevelScript::onCreateCombination(void *this,int param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 uVar3;
  int *piVar4;
  int *local_1c;
  int *piStack_18;
  int *local_14;
  undefined1 *puStack_10;
  
  *(undefined4 *)((int)this + 0x10) = *(undefined4 *)(param_1 + 4);
  piVar1 = create_Combination(&local_1c,(undefined4 *)(param_1 + 4),(undefined4 *)(param_1 + 8),
                        (undefined4 *)(param_1 + 0xc),(undefined4 *)(param_1 + 0x10),
                        (undefined1 *)(param_1 + 0x14),(undefined1 *)(param_1 + 0x15));
  piVar1 = (int *)*piVar1;
  local_4._0_1_ = 1;
  local_14 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 3;
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  puStack_10 = &stack0xffffffd8;
  local_1c = (int *)0x0;
  local_4._0_1_ = 4;
  piVar4 = piVar1;
  piVar2 = FUN_00418130(*(void **)((int)this + 0x14),(int *)&piStack_18);
  local_4._0_1_ = 6;
  uVar3 = Level::registerCombination((void *)*piVar2,piVar4);
  local_4._0_1_ = 3;
  if (piStack_18 != (int *)0x0) {
    uVar3 = (**(code **)(*piStack_18 + 4))();
  }
  if (piVar1 != (int *)0x0) {
    uVar3 = (**(code **)(*piVar1 + 4))();
  }
  return CONCAT31((int3)((uint)uVar3 >> 8),1);
}

// ===== 0x4430c0  FUN_004430c0  (37 байт)
void __fastcall FUN_004430c0(void *param_1)

{
  *(int *)((int)param_1 + 0x24) = *(int *)((int)param_1 + 0x24) + -1;
  if ((*(int *)((int)param_1 + 0x24) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_004426e0((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x4430f0  FUN_004430f0  (5 байт)
void __fastcall thunk_FUN_004426e0(int param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 uStack_10;
  undefined4 uStack_4;
  
  piVar1 = *(int **)(param_1 + 0xc);
  uStack_4 = 0;
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*piVar1;
  }
  FUN_00441890((void *)(param_1 + 8),&uStack_10,piVar2,piVar1);
  _free(*(void **)(param_1 + 0xc));
  *(undefined4 *)(param_1 + 0xc) = 0;
  *(undefined4 *)(param_1 + 0x10) = 0;
  uStack_4 = 0xffffffff;
  if (*(int **)(param_1 + 4) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 4) + 4))();
  }
  *(undefined4 *)(param_1 + 4) = 0;
  return;
}

// ===== 0x443100  FUN_00443100  (46 байт)
void __fastcall FUN_00443100(void *param_1)

{
  void *local_4;
  
  local_4 = param_1;
  FUN_00442760(param_1,&local_4,(int *)**(int **)((int)param_1 + 4),*(int **)((int)param_1 + 4));
  _free(*(void **)((int)param_1 + 4));
  *(undefined4 *)((int)param_1 + 4) = 0;
  *(undefined4 *)((int)param_1 + 8) = 0;
  return;
}

// ===== 0x443130  FUN_00443130  (46 байт)
void __fastcall FUN_00443130(void *param_1)

{
  void *local_4;
  
  local_4 = param_1;
  FUN_00442820(param_1,&local_4,(int *)**(int **)((int)param_1 + 4),*(int **)((int)param_1 + 4));
  _free(*(void **)((int)param_1 + 4));
  *(undefined4 *)((int)param_1 + 4) = 0;
  *(undefined4 *)((int)param_1 + 8) = 0;
  return;
}

// ===== 0x443160  FUN_00443160  (46 байт)
void __fastcall FUN_00443160(void *param_1)

{
  void *local_4;
  
  local_4 = param_1;
  FUN_004428e0(param_1,&local_4,(int *)**(int **)((int)param_1 + 4),*(int **)((int)param_1 + 4));
  _free(*(void **)((int)param_1 + 4));
  *(undefined4 *)((int)param_1 + 4) = 0;
  *(undefined4 *)((int)param_1 + 8) = 0;
  return;
}

// ===== 0x443190  FUN_00443190  (46 байт)
void __fastcall FUN_00443190(void *param_1)

{
  void *local_4;
  
  local_4 = param_1;
  FUN_004429a0(param_1,&local_4,(int *)**(int **)((int)param_1 + 4),*(int **)((int)param_1 + 4));
  _free(*(void **)((int)param_1 + 4));
  *(undefined4 *)((int)param_1 + 4) = 0;
  *(undefined4 *)((int)param_1 + 8) = 0;
  return;
}

// ===== 0x4431c0  FUN_004431c0  (37 байт)
void __fastcall FUN_004431c0(void *param_1)

{
  *(int *)((int)param_1 + 0x24) = *(int *)((int)param_1 + 0x24) + -1;
  if ((*(int *)((int)param_1 + 0x24) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_00442d60((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x4431f0  FUN_004431f0  (5 байт)
void __fastcall thunk_FUN_00442d60(int param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 uStack_10;
  uint uStack_4;
  
  piVar1 = *(int **)(param_1 + 0x14);
  uStack_4 = 1;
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
  uStack_4 = uStack_4 & 0xffffff00;
  if (*(int **)(param_1 + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0xc) + 4))();
  }
  *(undefined4 *)(param_1 + 0xc) = 0;
  uStack_4 = 0xffffffff;
  if (*(int **)(param_1 + 8) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 8) + 4))();
  }
  *(undefined4 *)(param_1 + 8) = 0;
  return;
}

// ===== 0x443200  GLObject::releaseMembers  (446 байт)  [high: Level_core_neighbor_ai.cpp:4044. L4044: Чистит карты +0x64/+0x58/+0x4c/+0x40 и базовые ссылки в порядке обратном 0x448320]
void __fastcall GLObject::releaseMembers(int param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 local_10;
  
  FUN_004429a0((void *)(param_1 + 100),&local_10,(int *)**(int **)(param_1 + 0x68),
               *(int **)(param_1 + 0x68));
  _free(*(void **)(param_1 + 0x68));
  *(undefined4 *)(param_1 + 0x68) = 0;
  *(undefined4 *)(param_1 + 0x6c) = 0;
  local_4._0_1_ = 9;
  FUN_004428e0((void *)(param_1 + 0x58),&local_10,(int *)**(int **)(param_1 + 0x5c),
               *(int **)(param_1 + 0x5c));
  _free(*(void **)(param_1 + 0x5c));
  *(undefined4 *)(param_1 + 0x5c) = 0;
  *(undefined4 *)(param_1 + 0x60) = 0;
  local_4._0_1_ = 8;
  FUN_00442820((void *)(param_1 + 0x4c),&local_10,(int *)**(int **)(param_1 + 0x50),
               *(int **)(param_1 + 0x50));
  _free(*(void **)(param_1 + 0x50));
  *(undefined4 *)(param_1 + 0x50) = 0;
  *(undefined4 *)(param_1 + 0x54) = 0;
  local_4._0_1_ = 7;
  FUN_00442760((void *)(param_1 + 0x40),&local_10,(int *)**(int **)(param_1 + 0x44),
               *(int **)(param_1 + 0x44));
  _free(*(void **)(param_1 + 0x44));
  *(undefined4 *)(param_1 + 0x44) = 0;
  *(undefined4 *)(param_1 + 0x48) = 0;
  local_4._0_1_ = 6;
  if (*(int **)(param_1 + 0x3c) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x3c) + 4))();
  }
  *(undefined4 *)(param_1 + 0x3c) = 0;
  local_4._0_1_ = 5;
  if (*(int **)(param_1 + 0x34) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x34) + 4))();
  }
  *(undefined4 *)(param_1 + 0x34) = 0;
  local_4._0_1_ = 4;
  if (*(int **)(param_1 + 0x30) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x30) + 4))();
  }
  *(undefined4 *)(param_1 + 0x30) = 0;
  local_4._0_1_ = 3;
  if (*(int **)(param_1 + 0x24) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x24) + 4))();
  }
  *(undefined4 *)(param_1 + 0x24) = 0;
  local_4._0_1_ = 2;
  if (*(int **)(param_1 + 0x20) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x20) + 4))();
  }
  *(undefined4 *)(param_1 + 0x20) = 0;
  local_4._0_1_ = 1;
  if (*(int **)(param_1 + 0x1c) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x1c) + 4))();
  }
  *(undefined4 *)(param_1 + 0x1c) = 0;
  if (*(int **)(param_1 + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x18) + 4))();
  }
  *(undefined4 *)(param_1 + 0x18) = 0;
  piVar1 = *(int **)(param_1 + 0xc);
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*piVar1;
  }
  FUN_00445250((void *)(param_1 + 8),&local_10,piVar2,piVar1);
  _free(*(void **)(param_1 + 0xc));
  *(undefined4 *)(param_1 + 0xc) = 0;
  *(undefined4 *)(param_1 + 0x10) = 0;
  if (*(int **)(param_1 + 4) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 4) + 4))();
  }
  *(undefined4 *)(param_1 + 4) = 0;
  return;
}

// ===== 0x4433c0  InventoryObject::releaseMembers  (168 байт)  [high: Level_core_neighbor_ai.cpp:4127. L4127: Чистит карту изображений +0x18 и базовые ссылки; парная инициализация 0x44c270]
void __fastcall InventoryObject::releaseMembers(int param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 local_10;
  
  FUN_00439a00((void *)(param_1 + 0x18),&local_10,(int *)**(int **)(param_1 + 0x1c),
               *(int **)(param_1 + 0x1c));
  _free(*(void **)(param_1 + 0x1c));
  *(undefined4 *)(param_1 + 0x1c) = 0;
  *(undefined4 *)(param_1 + 0x20) = 0;
  piVar1 = *(int **)(param_1 + 0xc);
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*piVar1;
  }
  FUN_00445250((void *)(param_1 + 8),&local_10,piVar2,piVar1);
  _free(*(void **)(param_1 + 0xc));
  *(undefined4 *)(param_1 + 0xc) = 0;
  *(undefined4 *)(param_1 + 0x10) = 0;
  if (*(int **)(param_1 + 4) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 4) + 4))();
  }
  *(undefined4 *)(param_1 + 4) = 0;
  return;
}

// ===== 0x443480  FUN_00443480  (11 байт)
void __fastcall FUN_00443480(int param_1)

{
  *(int *)(param_1 + 0x7c) = *(int *)(param_1 + 0x7c) + 1;
  return;
}

// ===== 0x4434a0  create_GLObject  (144 байт)  [high: Level_core_neighbor_ai.cpp:4166. L4166: Выделяет 0x80 байт и вызывает 0x448320; vtable 0x4e17e8; вызов из 0x4435c0]
undefined4 * __thiscall create_GLObject(void *this,undefined4 *param_1,undefined4 *param_2)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x80);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    GLObject::init(this_00,(undefined4 *)*param_1,*param_2);
    *this_00 = &PTR_FUN_004e17e8;
    this_00[0x1f] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x443530  create_InventoryObject  (136 байт)  [high: Level_core_neighbor_ai.cpp:4188. L4188: Выделяет 0x28 байт и вызывает 0x44c270; vtable 0x4e17f4; вызов из 0x4436e0]
undefined4 * __thiscall create_InventoryObject(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x28);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    InventoryObject::init(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004e17f4;
    this_00[9] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x4435c0  LevelScript::onCreateGLObj  (284 байт)  [high: Level_core_neighbor_ai.cpp:4210. L4210: Проверяет 0x448bf0; создаёт недостающий объект из name/flag и регистрирует 0x449a00; схема 0x43c6c0]
undefined4 __thiscall LevelScript::onCreateGLObj(void *this,int param_1)

{
  int *piVar1;
  undefined1 uVar2;
  int *piVar3;
  int *local_18;
  int *local_14;
  int *local_10;
  
  FUN_00418130(*(void **)((int)this + 0x14),(int *)&local_14);
  local_10 = (int *)&stack0xffffffd8;
  piVar1 = (int *)(param_1 + 4);
  local_4._0_1_ = 1;
  Level::findGLObject(local_14,&local_18,*(undefined4 **)(param_1 + 4));
  local_4._0_1_ = 2;
  uVar2 = (undefined1)local_4;
  local_4._0_1_ = 2;
  piVar3 = local_18;
  if (local_18 == (int *)0x0) {
    piVar3 = create_GLObject(&local_10,piVar1,(undefined4 *)(param_1 + 8));
    if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar3)();
    }
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
    local_18 = (int *)*piVar3;
    local_4._0_1_ = 2;
    if (local_10 != (int *)0x0) {
      (**(code **)(*local_10 + 4))();
    }
    local_10 = (int *)&stack0xffffffd8;
    piVar3 = (int *)Level::registerObject(local_14,local_18);
    uVar2 = (undefined1)local_4;
  }
  local_4._0_1_ = uVar2;
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    piVar3 = (int *)(*(code *)**(undefined4 **)*piVar1)();
  }
  if (*(int **)((int)this + 8) != (int *)0x0) {
    piVar3 = (int *)(**(code **)(**(int **)((int)this + 8) + 4))();
  }
  *(int *)((int)this + 8) = *piVar1;
  local_4._0_1_ = 1;
  if (local_18 != (int *)0x0) {
    piVar3 = (int *)(**(code **)(*local_18 + 4))();
  }
  local_18 = (int *)0x0;
  if (local_14 != (int *)0x0) {
    piVar3 = (int *)(**(code **)(*local_14 + 4))();
  }
  return CONCAT31((int3)((uint)piVar3 >> 8),1);
}

// ===== 0x4436e0  LevelScript::onCreateInvObj  (225 байт)  [high: Level_core_neighbor_ai.cpp:4266. L4266: Регистрирует новый предмет 0x443530 через 0x449a00 и запоминает имя в +0x0c; схема 0x43d290]
undefined4 __thiscall LevelScript::onCreateInvObj(void *this,int param_1)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  int *local_1c;
  int *piStack_18;
  int *local_14;
  undefined1 *puStack_10;
  
  piVar4 = (int *)(param_1 + 4);
  piVar1 = create_InventoryObject(&local_1c,piVar4);
  piVar1 = (int *)*piVar1;
  local_4._0_1_ = 1;
  local_14 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 3;
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  puStack_10 = &stack0xffffffd4;
  local_1c = (int *)0x0;
  local_4._0_1_ = 4;
  piVar5 = piVar1;
  piVar2 = FUN_00418130(*(void **)((int)this + 0x14),(int *)&piStack_18);
  local_4._0_1_ = 6;
  Level::registerObject((void *)*piVar2,piVar5);
  if (piStack_18 != (int *)0x0) {
    (**(code **)(*piStack_18 + 4))();
  }
  if ((undefined4 *)*piVar4 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar4)();
  }
  if (*(int **)((int)this + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0xc) + 4))();
  }
  iVar3 = *piVar4;
  *(int *)((int)this + 0xc) = iVar3;
  if (piVar1 != (int *)0x0) {
    iVar3 = (**(code **)(*piVar1 + 4))();
  }
  return CONCAT31((int3)((uint)iVar3 >> 8),1);
}

// ===== 0x4437d0  FUN_004437d0  (37 байт)
void __fastcall FUN_004437d0(void *param_1)

{
  *(int *)((int)param_1 + 0x7c) = *(int *)((int)param_1 + 0x7c) + -1;
  if ((*(int *)((int)param_1 + 0x7c) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_00443200((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x443800  FUN_00443800  (5 байт)
void __fastcall thunk_FUN_00443200(int param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 uStack_10;
  int iStack_4;
  
  iStack_4 = 10;
  FUN_004429a0((void *)(param_1 + 100),&uStack_10,(int *)**(int **)(param_1 + 0x68),
               *(int **)(param_1 + 0x68));
  _free(*(void **)(param_1 + 0x68));
  *(undefined4 *)(param_1 + 0x68) = 0;
  *(undefined4 *)(param_1 + 0x6c) = 0;
  iStack_4._0_1_ = 9;
  FUN_004428e0((void *)(param_1 + 0x58),&uStack_10,(int *)**(int **)(param_1 + 0x5c),
               *(int **)(param_1 + 0x5c));
  _free(*(void **)(param_1 + 0x5c));
  *(undefined4 *)(param_1 + 0x5c) = 0;
  *(undefined4 *)(param_1 + 0x60) = 0;
  iStack_4._0_1_ = 8;
  FUN_00442820((void *)(param_1 + 0x4c),&uStack_10,(int *)**(int **)(param_1 + 0x50),
               *(int **)(param_1 + 0x50));
  _free(*(void **)(param_1 + 0x50));
  *(undefined4 *)(param_1 + 0x50) = 0;
  *(undefined4 *)(param_1 + 0x54) = 0;
  iStack_4._0_1_ = 7;
  FUN_00442760((void *)(param_1 + 0x40),&uStack_10,(int *)**(int **)(param_1 + 0x44),
               *(int **)(param_1 + 0x44));
  _free(*(void **)(param_1 + 0x44));
  *(undefined4 *)(param_1 + 0x44) = 0;
  *(undefined4 *)(param_1 + 0x48) = 0;
  iStack_4._0_1_ = 6;
  if (*(int **)(param_1 + 0x3c) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x3c) + 4))();
  }
  *(undefined4 *)(param_1 + 0x3c) = 0;
  iStack_4._0_1_ = 5;
  if (*(int **)(param_1 + 0x34) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x34) + 4))();
  }
  *(undefined4 *)(param_1 + 0x34) = 0;
  iStack_4._0_1_ = 4;
  if (*(int **)(param_1 + 0x30) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x30) + 4))();
  }
  *(undefined4 *)(param_1 + 0x30) = 0;
  iStack_4._0_1_ = 3;
  if (*(int **)(param_1 + 0x24) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x24) + 4))();
  }
  *(undefined4 *)(param_1 + 0x24) = 0;
  iStack_4._0_1_ = 2;
  if (*(int **)(param_1 + 0x20) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x20) + 4))();
  }
  *(undefined4 *)(param_1 + 0x20) = 0;
  iStack_4._0_1_ = 1;
  if (*(int **)(param_1 + 0x1c) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x1c) + 4))();
  }
  *(undefined4 *)(param_1 + 0x1c) = 0;
  iStack_4 = (uint)iStack_4._1_3_ << 8;
  if (*(int **)(param_1 + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x18) + 4))();
  }
  *(undefined4 *)(param_1 + 0x18) = 0;
  piVar1 = *(int **)(param_1 + 0xc);
  iStack_4 = 0xffffffff;
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*piVar1;
  }
  FUN_00445250((void *)(param_1 + 8),&uStack_10,piVar2,piVar1);
  _free(*(void **)(param_1 + 0xc));
  *(undefined4 *)(param_1 + 0xc) = 0;
  *(undefined4 *)(param_1 + 0x10) = 0;
  if (*(int **)(param_1 + 4) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 4) + 4))();
  }
  *(undefined4 *)(param_1 + 4) = 0;
  return;
}

// ===== 0x443810  FUN_00443810  (37 байт)
void __fastcall FUN_00443810(void *param_1)

{
  *(int *)((int)param_1 + 0x24) = *(int *)((int)param_1 + 0x24) + -1;
  if ((*(int *)((int)param_1 + 0x24) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_004433c0((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x443840  FUN_00443840  (5 байт)
void __fastcall thunk_FUN_004433c0(int param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 uStack_10;
  undefined4 uStack_4;
  
  uStack_4 = 0;
  FUN_00439a00((void *)(param_1 + 0x18),&uStack_10,(int *)**(int **)(param_1 + 0x1c),
               *(int **)(param_1 + 0x1c));
  _free(*(void **)(param_1 + 0x1c));
  *(undefined4 *)(param_1 + 0x1c) = 0;
  *(undefined4 *)(param_1 + 0x20) = 0;
  piVar1 = *(int **)(param_1 + 0xc);
  uStack_4 = 0xffffffff;
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*piVar1;
  }
  FUN_00445250((void *)(param_1 + 8),&uStack_10,piVar2,piVar1);
  _free(*(void **)(param_1 + 0xc));
  *(undefined4 *)(param_1 + 0xc) = 0;
  *(undefined4 *)(param_1 + 0x10) = 0;
  if (*(int **)(param_1 + 4) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 4) + 4))();
  }
  *(undefined4 *)(param_1 + 4) = 0;
  return;
}

// ===== 0x443850  FUN_00443850  (55 байт)
void __cdecl FUN_00443850(int *param_1,int *param_2,int *param_3)

{
  for (; param_1 != param_2; param_1 = param_1 + 1) {
    if ((undefined4 *)*param_3 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*param_3)();
    }
    if ((int *)*param_1 != (int *)0x0) {
      (**(code **)(*(int *)*param_1 + 4))();
    }
    *param_1 = *param_3;
  }
  return;
}

// ===== 0x443890  FUN_00443890  (106 байт)
undefined4 * __thiscall FUN_00443890(void *this,undefined4 *param_1)

{
  
  *(undefined ***)this = &PTR_LAB_004e1800;
  *(undefined4 *)((int)this + 4) = 0;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 4) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 4) + 4))();
  }
  *(undefined4 **)((int)this + 4) = param_1;
  return this;
}

// ===== 0x443920  TrickTable::findByName  (168 байт)  [high: Level_core_neighbor_ai.cpp:4494. L4494: Сравнивает имя entry+4 в векторе; 0x47ad20 проверяет Trick not found; 0x47bd00 читает награду]
int * __thiscall TrickTable::findByName(void *this,int *param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  bool bVar2;
  int *piVar3;
  
  piVar3 = *(int **)((int)this + 0xc);
  if (piVar3 != *(int **)((int)this + 0x10)) {
    do {
      bVar2 = wstring_equals(*(undefined4 **)(*piVar3 + 4),param_2);
      if (bVar2) {
        puVar1 = (undefined4 *)*piVar3;
        *param_1 = (int)puVar1;
        if (puVar1 != (undefined4 *)0x0) {
          (**(code **)*puVar1)();
        }
        return param_1;
      }
      piVar3 = piVar3 + 1;
    } while (piVar3 != *(int **)((int)this + 0x10));
  }
  *param_1 = 0;
  return param_1;
}

// ===== 0x4439d0  TrickTable::recordExecution  (62 байт)  [high: Level_core_neighbor_ai.cpp:4521. L4521: Первое выполнение повышает счётчик +4; индекс entry+0x18 растёт до 3 после выбора награды в 0x47bd00]
void __thiscall TrickTable::recordExecution(void *this,int param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 + 0x18) == 0) {
    *(int *)((int)this + 4) = *(int *)((int)this + 4) + 1;
  }
  iVar1 = *(int *)(param_1 + 0x18) + 1;
  if (iVar1 < 3) {
    *(int *)(param_1 + 0x18) = iVar1;
    return;
  }
  *(undefined4 *)(param_1 + 0x18) = 3;
  return;
}

// ===== 0x443a10  FUN_00443a10  (134 байт)
undefined4 * __thiscall FUN_00443a10(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0xc);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00443890(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004e1830;
    this_00[2] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x443aa0  FUN_00443aa0  (109 байт)
int * __cdecl FUN_00443aa0(int *param_1,int *param_2,int *param_3)

{
  undefined4 *puVar1;
  undefined4 *unaff_FS_OFFSET;
  undefined4 local_10;
  undefined1 *puStack_c;
  undefined1 local_8;
  undefined3 uStack_7;
  
  puStack_c = &LAB_0048d0f1;
  local_10 = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = &local_10;
  uStack_7 = 0;
  for (; param_1 != param_2; param_1 = param_1 + 1) {
    local_8 = 1;
    if (param_3 != (int *)0x0) {
      puVar1 = (undefined4 *)*param_1;
      *param_3 = (int)puVar1;
      if (puVar1 != (undefined4 *)0x0) {
        (**(code **)*puVar1)();
      }
    }
    param_3 = param_3 + 1;
  }
  *unaff_FS_OFFSET = local_10;
  return param_3;
}

// ===== 0x443afa  FUN_00443afa  (37 байт)
void Catch_00443afa(void)

{
  int *piVar1;
  int unaff_EBP;
  int *piVar2;
  
  piVar1 = *(int **)(unaff_EBP + 0x10);
  for (piVar2 = *(int **)(unaff_EBP + -0x14); piVar2 != piVar1; piVar2 = piVar2 + 1) {
    FUN_00437530(piVar2);
  }
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x443b40  FUN_00443b40  (210 байт)
void FUN_00443b40(int *param_1)

{
  int *piVar1;
  int *local_24;
  int *local_20;
  int *local_1c;
  int *local_18;
  undefined1 *local_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0048d130;
  pvStack_10 = ExceptionList;
  local_14 = &stack0xffffffc8;
  local_8 = 0;
  FUN_00418230(&local_1c);
  local_8._0_1_ = 1;
  piVar1 = FUN_00443a10(&local_20,&local_24);
  piVar1 = (int *)*piVar1;
  local_8._0_1_ = 2;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_8._0_1_ = 4;
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
  }
  local_24 = (int *)&stack0xffffffc4;
  local_20 = (int *)0x0;
  (**(code **)(*local_1c + 0xc))();
  (**(code **)(*param_1 + 0x14))();
  local_24 = (int *)&stack0xffffffb4;
  local_8._0_1_ = 6;
  FUN_00417e60((int *)&local_24,local_18,(void *)0x0);
  local_8._0_1_ = 7;
  (**(code **)(*local_1c + 0x10))();
  local_8 = CONCAT31(local_8._1_3_,6);
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
    FUN_00443c29();
    return;
  }
  local_8 = 4;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  local_18 = (int *)0x0;
  local_8._0_1_ = 1;
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  local_8 = (uint)local_8._1_3_ << 8;
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  return;
}

// ===== 0x443c12  FUN_00443c12  (18 байт)
undefined * Catch_00443c12(void)

{
  int unaff_EBP;
  
  FUN_00435390(*(undefined4 *)(unaff_EBP + 0xc));
  return &DAT_443c24;
}

// ===== 0x443c29  FUN_00443c29  (71 байт)
void FUN_00443c29(void)

{
  int *unaff_EBX;
  int unaff_EBP;
  int *unaff_ESI;
  
  *(undefined4 *)(unaff_EBP + -4) = 4;
  if (*(int **)(unaff_EBP + -0x14) != unaff_EBX) {
    (**(code **)(**(int **)(unaff_EBP + -0x14) + 4))();
  }
  *(int **)(unaff_EBP + -0x14) = unaff_EBX;
  *(undefined1 *)(unaff_EBP + -4) = 1;
  if (unaff_ESI != unaff_EBX) {
    (**(code **)(*unaff_ESI + 4))();
  }
  *(char *)(unaff_EBP + -4) = (char)unaff_EBX;
  if (*(int **)(unaff_EBP + -0x18) != unaff_EBX) {
    (**(code **)(**(int **)(unaff_EBP + -0x18) + 4))();
  }
  return;
}

// ===== 0x443c70  FUN_00443c70  (107 байт)
void __cdecl FUN_00443c70(int *param_1,int param_2,int *param_3)

{
  undefined4 *puVar1;
  undefined4 *unaff_FS_OFFSET;
  undefined4 local_10;
  undefined1 *puStack_c;
  undefined1 local_8;
  undefined3 uStack_7;
  
  puStack_c = &LAB_0048d151;
  local_10 = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = &local_10;
  uStack_7 = 0;
  for (; param_2 != 0; param_2 = param_2 + -1) {
    local_8 = 1;
    if (param_1 != (int *)0x0) {
      puVar1 = (undefined4 *)*param_3;
      *param_1 = (int)puVar1;
      if (puVar1 != (undefined4 *)0x0) {
        (**(code **)*puVar1)();
      }
    }
    param_1 = param_1 + 1;
  }
  *unaff_FS_OFFSET = local_10;
  return;
}

// ===== 0x443cca  FUN_00443cca  (37 байт)
void Catch_00443cca(void)

{
  int *piVar1;
  int unaff_EBP;
  int *piVar2;
  
  piVar1 = *(int **)(unaff_EBP + 8);
  for (piVar2 = *(int **)(unaff_EBP + -0x14); piVar2 != piVar1; piVar2 = piVar2 + 1) {
    FUN_00437530(piVar2);
  }
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x443d00  FUN_00443d00  (40 байт)
void FUN_00443d00(int *param_1,int *param_2,int *param_3)

{
  FUN_00443aa0(param_1,param_2,param_3);
  return;
}

// ===== 0x443d30  FUN_00443d30  (39 байт)
int * FUN_00443d30(int *param_1,int param_2,int *param_3)

{
  FUN_00443c70(param_1,param_2,param_3);
  return param_1 + param_2;
}

// ===== 0x443d60  FUN_00443d60  (45 байт)
void FUN_00443d60(int *param_1,int *param_2)

{
  for (; param_1 != param_2; param_1 = param_1 + 1) {
    if ((int *)*param_1 != (int *)0x0) {
      (**(code **)(*(int *)*param_1 + 4))();
    }
    *param_1 = 0;
  }
  return;
}

// ===== 0x443d90  FUN_00443d90  (122 байт)
void FUN_00443d90(void)

{
  char *pcVar1;
  char *pcVar2;
  undefined1 local_50 [4];
  undefined1 local_4c;
  undefined4 local_3c;
  undefined4 local_38;
  undefined **local_34 [10];
  
  local_38 = 0xf;
  local_3c = 0;
  local_4c = 0;
  pcVar1 = "vector<T> too long";
  do {
    pcVar2 = pcVar1;
    pcVar1 = pcVar2 + 1;
  } while (*pcVar2 != '\0');
  FUN_00404530(local_50,(undefined4 *)"vector<T> too long",(uint)(pcVar2 + -0x4e7df0));
  FUN_00403fa0(local_34,local_50);
  local_34[0] = &PTR_FUN_004e5c64;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_34,&DAT_4f7ff4);
}

// ===== 0x443e10  FUN_00443e10  (700 байт)
void __thiscall FUN_00443e10(void *this,int *param_1,int *param_2,int *param_3)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  undefined4 uVar6;
  int iVar7;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048d188;
  local_10 = ExceptionList;
  piVar5 = (int *)*param_3;
  param_3 = piVar5;
  if (piVar5 != (int *)0x0) {
    (**(code **)*piVar5)();
  }
  piVar4 = param_2;
  iVar3 = *(int *)((int)this + 4);
  local_8 = 0;
  if (iVar3 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = *(int *)((int)this + 0xc) - iVar3 >> 2;
  }
  if (param_2 != (int *)0x0) {
    if (iVar3 == 0) {
      iVar7 = 0;
    }
    else {
      iVar7 = *(int *)((int)this + 8) - iVar3 >> 2;
    }
    if ((int *)(0x3fffffffU - iVar7) < param_2) {
      FUN_00443d90();
      piVar5 = param_3;
    }
    else {
      if (iVar3 == 0) {
        iVar7 = 0;
      }
      else {
        iVar7 = *(int *)((int)this + 8) - iVar3 >> 2;
      }
      if (uVar2 < (uint)(iVar7 + (int)param_2)) {
        if (0x3fffffff - (uVar2 >> 1) < uVar2) {
          uVar2 = 0;
        }
        else {
          uVar2 = uVar2 + (uVar2 >> 1);
        }
        if (iVar3 == 0) {
          iVar7 = 0;
        }
        else {
          iVar7 = *(int *)((int)this + 8) - iVar3 >> 2;
        }
        if (uVar2 < (uint)(iVar7 + (int)param_2)) {
          if (iVar3 == 0) {
            iVar3 = 0;
          }
          else {
            iVar3 = *(int *)((int)this + 8) - iVar3 >> 2;
          }
          uVar2 = iVar3 + (int)param_2;
        }
        piVar4 = operator_new(uVar2 * 4);
        local_8 = CONCAT31(local_8._1_3_,1);
        piVar5 = FUN_00443aa0(*(int **)((int)this + 4),param_1,piVar4);
        FUN_00443c70(piVar5,(int)param_2,(int *)&param_3);
        FUN_00443aa0(param_1,*(int **)((int)this + 8),piVar5 + (int)param_2);
        piVar5 = *(int **)((int)this + 4);
        local_8 = 0;
        if (piVar5 == (int *)0x0) {
          iVar3 = 0;
        }
        else {
          iVar3 = *(int *)((int)this + 8) - (int)piVar5 >> 2;
        }
        iVar3 = (int)param_2 + iVar3;
        if (piVar5 != (int *)0x0) {
          FUN_00443d60(piVar5,*(int **)((int)this + 8));
          _free(*(void **)((int)this + 4));
        }
        *(int **)((int)this + 0xc) = piVar4 + uVar2;
        *(int **)((int)this + 8) = piVar4 + iVar3;
        *(int **)((int)this + 4) = piVar4;
        piVar5 = param_3;
      }
      else {
        piVar5 = *(int **)((int)this + 8);
        if ((int *)((int)piVar5 - (int)param_1 >> 2) < param_2) {
          iVar3 = (int)param_2 * 4;
          FUN_00443d00(param_1,piVar5,param_1 + (int)param_2);
          local_8 = CONCAT31(local_8._1_3_,3);
          FUN_00443d30(*(int **)((int)this + 8),
                       (int)param_2 - ((int)*(int **)((int)this + 8) - (int)param_1 >> 2),
                       (int *)&param_3);
          iVar3 = *(int *)((int)this + 8) + iVar3;
          *(int *)((int)this + 8) = iVar3;
          piVar4 = (int *)(iVar3 + (int)piVar4 * -4);
          local_8 = 0;
        }
        else {
          param_2 = piVar5 + -(int)param_2;
          uVar6 = FUN_00443d00(param_2,piVar5,piVar5);
          piVar1 = param_2;
          *(undefined4 *)((int)this + 8) = uVar6;
          param_2 = (int *)&stack0xffffffc4;
          FUN_00448760(&param_2,param_1,piVar1,piVar5);
          piVar4 = param_1 + (int)piVar4;
        }
        param_2 = (int *)&stack0xffffffc4;
        FUN_00443850(param_1,piVar4,(int *)&param_3);
        piVar5 = param_3;
      }
    }
  }
  local_8 = 0xffffffff;
  if (piVar5 != (int *)0x0) {
    (**(code **)(*piVar5 + 4))();
  }
  return;
}

// ===== 0x443fb7  FUN_00443fb7  (34 байт)
void Catch_00443fb7(void)

{
  int *_Memory;
  int unaff_EBP;
  
  _Memory = *(int **)(unaff_EBP + -0x20);
  FUN_00443d60(_Memory,*(int **)(unaff_EBP + -0x14));
  _free(_Memory);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x444056  FUN_00444056  (35 байт)
void Catch_00444056(void)

{
  int iVar1;
  int unaff_EBP;
  
  iVar1 = *(int *)(unaff_EBP + 0xc) * 4;
  FUN_00443d60((int *)(iVar1 + *(int *)(unaff_EBP + 8)),
               (int *)(*(int *)(*(int *)(unaff_EBP + -0x18) + 8) + iVar1));
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x444120  FUN_00444120  (23 байт)
void __fastcall FUN_00444120(undefined4 *param_1)

{
  *param_1 = &PTR_LAB_004e6e78;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[1] = 0;
  return;
}

// ===== 0x444140  TrickEntries::pushBack  (102 байт)  [high: Level_core_neighbor_ai.cpp:4975. L4975: 0x444220 добавляет ссылку в конец вектора по +8 с расширением через 0x443e10]
void __thiscall TrickEntries::pushBack(void *this,int *param_1)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = *(int *)((int)this + 4);
  if ((iVar1 != 0) &&
     ((uint)(*(int *)((int)this + 8) - iVar1 >> 2) < (uint)(*(int *)((int)this + 0xc) - iVar1 >> 2))
     ) {
    piVar2 = *(int **)((int)this + 8);
    FUN_00443c70(piVar2,1,param_1);
    *(int **)((int)this + 8) = piVar2 + 1;
    return;
  }
  FUN_00443e10(this,*(int **)((int)this + 8),(int *)0x1,param_1);
  return;
}

// ===== 0x4441b0  FUN_004441b0  (37 байт)
void __fastcall FUN_004441b0(void *param_1)

{
  *(int *)((int)param_1 + 0x18) = *(int *)((int)param_1 + 0x18) + -1;
  if ((*(int *)((int)param_1 + 0x18) == 0) && (param_1 != (void *)0x0)) {
    FUN_004441e0((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x4441e0  FUN_004441e0  (58 байт)
void __fastcall FUN_004441e0(int param_1)

{
  if (*(int **)(param_1 + 0xc) != (int *)0x0) {
    FUN_00443d60(*(int **)(param_1 + 0xc),*(int **)(param_1 + 0x10));
    _free(*(void **)(param_1 + 0xc));
  }
  *(undefined4 *)(param_1 + 0xc) = 0;
  *(undefined4 *)(param_1 + 0x10) = 0;
  *(undefined4 *)(param_1 + 0x14) = 0;
  return;
}

// ===== 0x444220  TrickTable::addEntry  (235 байт)  [high: Level_core_neighbor_ai.cpp:5021. L5021: Создаёт запись 0x24 байта с именем и четырьмя наградами +8..+0x14; обнуляет +0x18; вызов из 0x444390]
void __thiscall
TrickTable::addEntry(void *this,undefined4 *param_1,int param_2,int param_3,int param_4,int param_5,
            int param_6)

{
  int *piVar1;
  int *local_14;
  int *local_10;
  
  piVar1 = operator_new(0x24);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    piVar1[1] = 0;
    *piVar1 = (int)&PTR_FUN_004e1828;
    piVar1[8] = 0;
  }
  local_10 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  local_14 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if ((int *)piVar1[1] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[1] + 4))();
  }
  piVar1[1] = (int)param_1;
  piVar1[7] = param_2;
  piVar1[2] = param_3;
  piVar1[3] = param_4;
  piVar1[4] = param_5;
  piVar1[5] = param_6;
  piVar1[6] = 0;
  TrickEntries::pushBack((void *)((int)this + 8),(int *)&local_14);
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  return;
}

// ===== 0x444310  FUN_00444310  (115 байт)
undefined4 * __fastcall FUN_00444310(undefined4 *param_1)

{
  undefined4 *puVar1;
  undefined4 *extraout_EDX;
  
  puVar1 = operator_new(0x1c);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    FUN_00444120(puVar1);
    *extraout_EDX = &PTR_FUN_004e1858;
    extraout_EDX[6] = 0;
    puVar1 = extraout_EDX;
  }
  *param_1 = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x444390  TrickXml::readTrick  (615 байт)  [high: Level_core_neighbor_ai.cpp:5096. L5096: Сравнивает имя с STR_trick; читает quota3 и другие значения для 0x444220]
/* WARNING: Heritage AFTER dead removal. Example location: s0xffffffb0 : 0x004445b1 */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void __thiscall TrickXml::readTrick(void *this,undefined4 *param_1,int *param_2)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iStack_58;
  int in_stack_ffffffb0;
  int in_stack_ffffffb8;
  int *piStack_2c;
  int *piStack_24;
  int *piStack_1c;
  int local_14;
  
  bVar1 = wstring_equals(param_1,STR_trick);
  if (bVar1) {
    (**(code **)(*param_2 + 0x14))();
    (**(code **)(*param_2 + 0x14))();
    local_14 = CONCAT31((int3)((uint)this >> 8),3);
    iStack_58 = 0x444443;
    (**(code **)(*param_2 + 0x14))();
    iStack_58 = STR_quota3;
    piStack_1c = (int *)CONCAT31(piStack_1c._1_3_,4);
    (**(code **)(*param_2 + 0x14))();
    piStack_24 = (int *)CONCAT31(piStack_24._1_3_,5);
    (**(code **)(*param_2 + 0x14))();
    piStack_2c = (int *)CONCAT31(piStack_2c._1_3_,6);
    (**(code **)(*param_2 + 0x14))(&stack0xffffffac);
    if (piStack_1c == (int *)0x0) {
      iVar2 = 0;
    }
    else {
      iVar2 = FUN_004139f0(piStack_1c);
    }
    if (&stack0x00000000 == (undefined1 *)0x50) {
      iVar3 = 0;
    }
    else {
      iVar3 = FUN_004139f0((undefined4 *)&stack0xffffffb0);
    }
    if (piStack_24 == (int *)0x0) {
      iVar4 = 0;
    }
    else {
      iVar4 = FUN_004139f0(piStack_24);
    }
    if (&stack0x00000000 == (undefined1 *)0x58) {
      iVar5 = 0;
    }
    else {
      iVar5 = FUN_004139f0(&iStack_58);
    }
    if (piStack_2c == (int *)0x0) {
      iVar6 = -1;
    }
    else {
      iVar6 = FUN_004139f0(piStack_2c);
    }
    iStack_58 = 0x444560;
    TrickTable::addEntry(*(void **)(local_14 + 4),(undefined4 *)&stack0xffffffb8,iVar6,iVar2,iVar3,iVar4,
                 iVar5);
    local_4._0_1_ = 6;
    if (piStack_2c != (int *)0x0) {
      (**(code **)(*piStack_2c + 4))();
    }
    local_4._0_1_ = 5;
    if (&stack0x00000000 != (undefined1 *)0x58) {
      (**(code **)(iStack_58 + 4))();
    }
    local_4._0_1_ = 4;
    if (piStack_24 != (int *)0x0) {
      (**(code **)(*piStack_24 + 4))();
    }
    local_4._0_1_ = 3;
    if (&stack0x00000000 != (undefined1 *)0x50) {
      (**(code **)(in_stack_ffffffb0 + 4))();
    }
    local_4._0_1_ = 2;
    if (piStack_1c != (int *)0x0) {
      (**(code **)(*piStack_1c + 4))();
    }
    if (&stack0x00000000 != (undefined1 *)0x48) {
      (**(code **)(in_stack_ffffffb8 + 4))();
    }
  }
  return;
}

// ===== 0x444600  FUN_00444600  (110 байт)
int * __cdecl FUN_00444600(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_10;
  
  piVar2 = FUN_00444310(&local_10);
  puVar1 = (undefined4 *)*piVar2;
  *param_1 = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  return param_1;
}

// ===== 0x444670  GLObject::setPosition  (18 байт)  [high: Level_core_neighbor_ai.cpp:5211. L5211: Копирует x и y в +0x28 и +0x2c; 0x43ebf0 и 0x437550]
void __thiscall GLObject::setPosition(void *this,undefined4 *param_1)

{
  *(undefined4 *)((int)this + 0x28) = *param_1;
  *(undefined4 *)((int)this + 0x2c) = param_1[1];
  return;
}

// ===== 0x444690  GLObject::getPosition  (18 байт)  [high: Level_core_neighbor_ai.cpp:5220. L5220: Копирует пару +0x28 и +0x2c в выходной буфер; 0x44a7b0 сверяет с точкой подхода]
void __thiscall GLObject::getPosition(void *this,undefined4 *param_1)

{
  *param_1 = *(undefined4 *)((int)this + 0x28);
  param_1[1] = *(undefined4 *)((int)this + 0x2c);
  return;
}

// ===== 0x4446b0  FUN_004446b0  (7 байт)
void __fastcall FUN_004446b0(undefined4 *param_1)

{
  *param_1 = 0;
  return;
}

// ===== 0x4446c0  ActionRecord::copyConstruct  (221 байт)  [high: Level_core_neighbor_ai.cpp:5237. L5237: 0x446de0 копирует в новую запись восемь ссылок и always/time/noise без освобождения старых значений]
int * __thiscall ActionRecord::copyConstruct(void *this,int *param_1)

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
  local_4._0_1_ = 2;
  *(undefined4 **)((int)this + 0xc) = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  puVar1 = (undefined4 *)param_1[4];
  local_4._0_1_ = 3;
  *(undefined4 **)((int)this + 0x10) = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  puVar1 = (undefined4 *)param_1[5];
  local_4._0_1_ = 4;
  *(undefined4 **)((int)this + 0x14) = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  puVar1 = (undefined4 *)param_1[6];
  local_4._0_1_ = 5;
  *(undefined4 **)((int)this + 0x18) = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  puVar1 = (undefined4 *)param_1[7];
  *(undefined4 **)((int)this + 0x1c) = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  *(char *)((int)this + 0x20) = (char)param_1[8];
  *(int *)((int)this + 0x24) = param_1[9];
  *(int *)((int)this + 0x28) = param_1[10];
  return this;
}

// ===== 0x4447a0  FUN_004447a0  (93 байт)
void __fastcall FUN_004447a0(int *param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  
  piVar4 = (int *)*param_1;
  if (*(char *)((int)piVar4 + 0x19) != '\0') {
    *param_1 = piVar4[2];
    return;
  }
  iVar2 = *piVar4;
  if (*(char *)(iVar2 + 0x19) == '\0') {
    cVar1 = *(char *)(*(int *)(iVar2 + 8) + 0x19);
    iVar3 = *(int *)(iVar2 + 8);
    while (cVar1 == '\0') {
      cVar1 = *(char *)(*(int *)(iVar3 + 8) + 0x19);
      iVar2 = iVar3;
      iVar3 = *(int *)(iVar3 + 8);
    }
    *param_1 = iVar2;
    return;
  }
  piVar4 = (int *)piVar4[1];
  if (*(char *)((int)piVar4 + 0x19) == '\0') {
    do {
      if (*param_1 != *piVar4) break;
      *param_1 = (int)piVar4;
      piVar4 = (int *)piVar4[1];
    } while (*(char *)((int)piVar4 + 0x19) == '\0');
    if (*(char *)((int)piVar4 + 0x19) == '\0') {
      *param_1 = (int)piVar4;
    }
  }
  return;
}

// ===== 0x444800  FUN_00444800  (93 байт)
void __fastcall FUN_00444800(int *param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  
  piVar4 = (int *)*param_1;
  if (*(char *)((int)piVar4 + 0x3d) != '\0') {
    *param_1 = piVar4[2];
    return;
  }
  iVar2 = *piVar4;
  if (*(char *)(iVar2 + 0x3d) == '\0') {
    cVar1 = *(char *)(*(int *)(iVar2 + 8) + 0x3d);
    iVar3 = *(int *)(iVar2 + 8);
    while (cVar1 == '\0') {
      cVar1 = *(char *)(*(int *)(iVar3 + 8) + 0x3d);
      iVar2 = iVar3;
      iVar3 = *(int *)(iVar3 + 8);
    }
    *param_1 = iVar2;
    return;
  }
  piVar4 = (int *)piVar4[1];
  if (*(char *)((int)piVar4 + 0x3d) == '\0') {
    do {
      if (*param_1 != *piVar4) break;
      *param_1 = (int)piVar4;
      piVar4 = (int *)piVar4[1];
    } while (*(char *)((int)piVar4 + 0x3d) == '\0');
    if (*(char *)((int)piVar4 + 0x3d) == '\0') {
      *param_1 = (int)piVar4;
    }
  }
  return;
}

// ===== 0x444860  FUN_00444860  (93 байт)
void __fastcall FUN_00444860(int *param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  
  piVar4 = (int *)*param_1;
  if (*(char *)((int)piVar4 + 0x15) != '\0') {
    *param_1 = piVar4[2];
    return;
  }
  iVar2 = *piVar4;
  if (*(char *)(iVar2 + 0x15) == '\0') {
    cVar1 = *(char *)(*(int *)(iVar2 + 8) + 0x15);
    iVar3 = *(int *)(iVar2 + 8);
    while (cVar1 == '\0') {
      cVar1 = *(char *)(*(int *)(iVar3 + 8) + 0x15);
      iVar2 = iVar3;
      iVar3 = *(int *)(iVar3 + 8);
    }
    *param_1 = iVar2;
    return;
  }
  piVar4 = (int *)piVar4[1];
  if (*(char *)((int)piVar4 + 0x15) == '\0') {
    do {
      if (*param_1 != *piVar4) break;
      *param_1 = (int)piVar4;
      piVar4 = (int *)piVar4[1];
    } while (*(char *)((int)piVar4 + 0x15) == '\0');
    if (*(char *)((int)piVar4 + 0x15) == '\0') {
      *param_1 = (int)piVar4;
    }
  }
  return;
}

// ===== 0x4448c0  FUN_004448c0  (93 байт)
void __fastcall FUN_004448c0(int *param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  
  piVar4 = (int *)*param_1;
  if (*(char *)((int)piVar4 + 0x1d) != '\0') {
    *param_1 = piVar4[2];
    return;
  }
  iVar2 = *piVar4;
  if (*(char *)(iVar2 + 0x1d) == '\0') {
    cVar1 = *(char *)(*(int *)(iVar2 + 8) + 0x1d);
    iVar3 = *(int *)(iVar2 + 8);
    while (cVar1 == '\0') {
      cVar1 = *(char *)(*(int *)(iVar3 + 8) + 0x1d);
      iVar2 = iVar3;
      iVar3 = *(int *)(iVar3 + 8);
    }
    *param_1 = iVar2;
    return;
  }
  piVar4 = (int *)piVar4[1];
  if (*(char *)((int)piVar4 + 0x1d) == '\0') {
    do {
      if (*param_1 != *piVar4) break;
      *param_1 = (int)piVar4;
      piVar4 = (int *)piVar4[1];
    } while (*(char *)((int)piVar4 + 0x1d) == '\0');
    if (*(char *)((int)piVar4 + 0x1d) == '\0') {
      *param_1 = (int)piVar4;
    }
  }
  return;
}

// ===== 0x444920  FUN_00444920  (173 байт)
bool __cdecl FUN_00444920(undefined4 *param_1)

{
  bool bVar1;
  
  bVar1 = FUN_00413840(param_1,(ushort *)L"tutorial_1");
  if (!bVar1) {
    bVar1 = FUN_00413840(param_1,(ushort *)L"tutorial_2");
    if (!bVar1) {
      bVar1 = FUN_00413840(param_1,(ushort *)L"tutorial_3");
      if (!bVar1) {
        bVar1 = FUN_00413840(param_1,(ushort *)L"tutorial_4");
        if (!bVar1) {
          return false;
        }
      }
    }
  }
  return true;
}

// ===== 0x4449d0  ActionRecord::makeActorKey  (157 байт)  [high: Level_core_neighbor_ai.cpp:5476. L5476: Соединяет два ключа с разделителем DAT_4e1878; общий путь для 0x445ba0 0x445d30 0x447630]
undefined4 * __cdecl ActionRecord::makeActorKey(undefined4 *param_1,int *param_2,int *param_3)

{
  undefined4 *puVar1;
  int *local_14;
  undefined1 *local_10;
  
  local_14 = (int *)&stack0xffffffe0;
  puVar1 = FUN_00414130(&local_14,(short *)&DAT_4e1878,param_3);
  local_10 = &stack0xffffffdc;
  local_4._0_1_ = 3;
  FUN_00413fb0(param_1,param_2,(int *)*puVar1);
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  return param_1;
}

// ===== 0x444a70  Actor::setUsedObjectName  (81 байт)  [high: Level_core_neighbor_ai.cpp:5495. L5495: Обновляет ссылку +0x30; 0x473830 устанавливает при enter и 0x473ae0 очищает при leave]
void __thiscall Actor::setUsedObjectName(void *this,undefined4 *param_1)

{
  
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 0x30) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x30) + 4))();
  }
  *(undefined4 **)((int)this + 0x30) = param_1;
  return;
}

// ===== 0x444ad0  Actor::getUsedObjectName  (34 байт)  [high: Level_core_neighbor_ai.cpp:5510. L5510: Удерживает ссылку +0x30; 0x44a7b0 использует её для выхода из текущего объекта; ScriptActors.h:801]
int * __thiscall Actor::getUsedObjectName(void *this,int *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = *(undefined4 **)((int)this + 0x30);
  *param_1 = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x444b00  GLObject::getRoom  (34 байт)  [high: Level_core_neighbor_ai.cpp:5524. L5524: Возвращает с удержанием ссылку +0x1c; сравнение комнат в 0x436bb0 и 0x44b750]
int * __thiscall GLObject::getRoom(void *this,int *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = *(undefined4 **)((int)this + 0x1c);
  *param_1 = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x444b30  GLObject::setRoom  (81 байт)  [high: Level_core_neighbor_ai.cpp:5538. L5538: Заменяет ссылку +0x1c с удержанием и освобождением; парная 0x444b00; вызов 0x437970]
void __thiscall GLObject::setRoom(void *this,undefined4 *param_1)

{
  
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 0x1c) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x1c) + 4))();
  }
  *(undefined4 **)((int)this + 0x1c) = param_1;
  return;
}

// ===== 0x444b90  ActionRecord::assign  (261 байт)  [high: Level_core_neighbor_ai.cpp:5553. L5553: Замена восьми ссылок и полей +0x20/+0x24/+0x28; используется при чтении 0x445ba0 и записи 0x447630]
int * __thiscall ActionRecord::assign(void *this,int *param_1)

{
  if ((undefined4 *)*param_1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*param_1)();
  }
  if (*(int **)this != (int *)0x0) {
    (**(code **)(**(int **)this + 4))();
  }
  *(int *)this = *param_1;
  if ((undefined4 *)param_1[1] != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)param_1[1])();
  }
  if (*(int **)((int)this + 4) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 4) + 4))();
  }
  *(int *)((int)this + 4) = param_1[1];
  if ((undefined4 *)param_1[2] != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)param_1[2])();
  }
  if (*(int **)((int)this + 8) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 8) + 4))();
  }
  *(int *)((int)this + 8) = param_1[2];
  if ((undefined4 *)param_1[3] != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)param_1[3])();
  }
  if (*(int **)((int)this + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0xc) + 4))();
  }
  *(int *)((int)this + 0xc) = param_1[3];
  if ((undefined4 *)param_1[4] != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)param_1[4])();
  }
  if (*(int **)((int)this + 0x10) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x10) + 4))();
  }
  *(int *)((int)this + 0x10) = param_1[4];
  if ((undefined4 *)param_1[5] != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)param_1[5])();
  }
  if (*(int **)((int)this + 0x14) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x14) + 4))();
  }
  *(int *)((int)this + 0x14) = param_1[5];
  if ((undefined4 *)param_1[6] != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)param_1[6])();
  }
  if (*(int **)((int)this + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x18) + 4))();
  }
  *(int *)((int)this + 0x18) = param_1[6];
  if ((undefined4 *)param_1[7] != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)param_1[7])();
  }
  if (*(int **)((int)this + 0x1c) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x1c) + 4))();
  }
  *(int *)((int)this + 0x1c) = param_1[7];
  *(char *)((int)this + 0x20) = (char)param_1[8];
  *(int *)((int)this + 0x24) = param_1[9];
  *(int *)((int)this + 0x28) = param_1[10];
  return this;
}

// ===== 0x444ca0  GLObject::setStandardAction  (81 байт)  [medium: Level_core_neighbor_ai.cpp:5619. L5619: 0x440930 передаёт имя в ссылку +0x34; парная 0x444d00]
void __thiscall GLObject::setStandardAction(void *this,undefined4 *param_1)

{
  
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 0x34) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x34) + 4))();
  }
  *(undefined4 **)((int)this + 0x34) = param_1;
  return;
}

// ===== 0x444d00  GLObject::getStandardAction  (34 байт)  [medium: Level_core_neighbor_ai.cpp:5634. L5634: Возвращает ссылку +0x34 с удержанием; вызов 0x436300 и парная 0x444ca0]
int * __thiscall GLObject::getStandardAction(void *this,int *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = *(undefined4 **)((int)this + 0x34);
  *param_1 = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x444d30  Actor::queueJob  (123 байт)  [high: Level_core_neighbor_ai.cpp:5648. L5648: 0x478f90 ставит задание; при immediate вызывает слот +8 и снимает завершённое через 0x478f50; SecondNeighbor.cpp:91]
void __thiscall Actor::queueJob(void *this,int *param_1,undefined4 param_2,char param_3)

{
  char cVar1;
  
  FUN_00478f90(*(void **)((int)this + 0x18),param_1);
  if (param_3 != '\0') {
    cVar1 = (**(code **)(*param_1 + 8))();
    if (cVar1 != '\0') {
      FUN_00478f50(*(int *)((int)this + 0x18));
    }
  }
  return;
}

// ===== 0x444db0  Actor::updateJobs  (462 байт)  [high: Level_core_neighbor_ai.cpp:5664. L5664: Пропускает паузу +0x78; выполняет задания до первого незаконченного; для Woody возможен резервный 0x479170]
void __thiscall Actor::updateJobs(void *this,int *param_1)

{
  char cVar1;
  bool bVar2;
  int *piVar3;
  undefined4 *puVar4;
  int *local_18;
  int *piStack_14;
  undefined1 *local_10;
  
  if (*(char *)((int)this + 0x78) == '\0') {
    FUN_00478eb0(*(void **)((int)this + 0x18),(int *)&local_18);
    local_4._0_1_ = 1;
    while (local_18 != (int *)0x0) {
      local_10 = &stack0xffffffd0;
      cVar1 = (**(code **)(*local_18 + 8))();
      if (cVar1 == '\0') {
        if (local_18 != (int *)0x0) {
          (**(code **)(*local_18 + 4))();
        }
        local_18 = (int *)0x0;
        break;
      }
      FUN_00478f50(*(int *)((int)this + 0x18));
      piVar3 = FUN_00478eb0(*(void **)((int)this + 0x18),(int *)&piStack_14);
      if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar3)();
      }
      if (local_18 != (int *)0x0) {
        (**(code **)(*local_18 + 4))();
      }
      local_18 = (int *)*piVar3;
      local_4._0_1_ = 1;
      if (piStack_14 != (int *)0x0) {
        (**(code **)(*piStack_14 + 4))();
      }
      piStack_14 = (int *)0x0;
    }
    if (*(int *)(*(int *)((int)this + 0x18) + 0xc) == 0) {
      local_10 = &stack0xffffffd0;
      bVar2 = wstring_equals(*(undefined4 **)((int)this + 4),STR_woody);
      if ((bVar2) && (*(int *)((int)this + 0x30) == 0)) {
        puVar4 = (undefined4 *)(**(code **)(*param_1 + 0x1c))();
        local_10 = &stack0xffffffd4;
        local_4._0_1_ = 3;
        bVar2 = FUN_00444920((undefined4 *)*puVar4);
        local_4._0_1_ = 1;
        if (piStack_14 != (int *)0x0) {
          (**(code **)(*piStack_14 + 4))();
        }
        if (!bVar2) {
          cVar1 = '\0';
          local_10 = &stack0xffffffd0;
          local_4._0_1_ = 4;
          puVar4 = makeIdleJob(&piStack_14);
          local_4._0_1_ = 6;
          local_10 = &stack0xffffffcc;
          Actor::queueJob(this,(int *)*puVar4,param_1,cVar1);
          local_4._0_1_ = 1;
          FUN_0044bb80((int *)&piStack_14);
        }
      }
    }
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
  }
  return;
}

// ===== 0x444f80  Actor::setTransitionRoom20  (81 байт)  [high: Level_core_neighbor_ai.cpp:5736. L5736: Заменяет ссылку +0x20; 0x4741e0 устанавливает найденную комнату и 0x474590 очищает после перехода]
void __thiscall Actor::setTransitionRoom20(void *this,undefined4 *param_1)

{
  
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 0x20) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x20) + 4))();
  }
  *(undefined4 **)((int)this + 0x20) = param_1;
  return;
}

// ===== 0x444fe0  Actor::setTransitionRoom24  (81 байт)  [high: Level_core_neighbor_ai.cpp:5751. L5751: Заменяет ссылку +0x24; 0x4741e0 передаёт текущую комнату и 0x474590 очищает после перехода]
void __thiscall Actor::setTransitionRoom24(void *this,undefined4 *param_1)

{
  
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 0x24) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x24) + 4))();
  }
  *(undefined4 **)((int)this + 0x24) = param_1;
  return;
}

// ===== 0x445040  Actor::hasCurrentJob  (39 байт)  [high: Level_core_neighbor_ai.cpp:5766. L5766: Берёт голову очереди +0x18 через 0x478eb0 и проверяет на null с освобождением ссылки; вызов 0x478870]
bool __fastcall Actor::hasCurrentJob(int *param_1)

{
  int iVar1;
  int *piVar2;
  int *local_4;
  
  local_4 = param_1;
  piVar2 = FUN_00478eb0((void *)param_1[6],(int *)&local_4);
  iVar1 = *piVar2;
  if (local_4 != (int *)0x0) {
    (**(code **)(*local_4 + 4))();
  }
  return iVar1 != 0;
}

// ===== 0x445070  GLObject::getAnimationName  (34 байт)  [high: Level_core_neighbor_ai.cpp:5783. L5783: Возвращает удерживаемую строку +0x3c; 0x4377f0 проверяет её перед проигрыванием; ScriptActors.h:803]
int * __thiscall GLObject::getAnimationName(void *this,int *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = *(undefined4 **)((int)this + 0x3c);
  *param_1 = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x4450a0  GLObject::setAnimationName  (81 байт)  [high: Level_core_neighbor_ai.cpp:5797. L5797: Заменяет ссылку +0x3c с поддержкой null; вызывают 0x4377f0 и 0x440fd0; ScriptActors.h:158]
void __thiscall GLObject::setAnimationName(void *this,undefined4 *param_1)

{
  
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 0x3c) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x3c) + 4))();
  }
  *(undefined4 **)((int)this + 0x3c) = param_1;
  return;
}

// ===== 0x445100  FUN_00445100  (114 байт)
undefined4 * FUN_00445100(undefined4 param_1,undefined4 param_2,int *param_3)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048d3a1;
  local_10 = ExceptionList;
  puVar2 = operator_new(0xc);
  local_8 = 1;
  if (puVar2 != (undefined4 *)0x0) {
    *puVar2 = param_1;
    puVar2[1] = param_2;
    puVar1 = (undefined4 *)*param_3;
    puVar2[2] = puVar1;
    if (puVar1 != (undefined4 *)0x0) {
      (**(code **)*puVar1)();
    }
  }
  return puVar2;
}

// ===== 0x445172  FUN_00445172  (21 байт)
void Catch_00445172(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x445190  HotspotMap::lowerBound  (59 байт)  [high: Level_core_neighbor_ai.cpp:5850. L5850: Спуск по ключу узла +0x0c до sentinel +0x19; 0x445aa0 отдельно проверяет обратное сравнение]
undefined4 * __thiscall HotspotMap::lowerBound(void *this,undefined4 *param_1)

{
  undefined4 *puVar1;
  char cVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  puVar4 = (undefined4 *)(*(undefined4 **)((int)this + 4))[1];
  cVar2 = *(char *)((int)puVar4 + 0x19);
  puVar1 = *(undefined4 **)((int)this + 4);
  while (cVar2 == '\0') {
    cVar2 = FUN_00410d00(puVar4 + 3,param_1);
    if (cVar2 == '\0') {
      puVar3 = (undefined4 *)*puVar4;
    }
    else {
      puVar3 = (undefined4 *)puVar4[2];
      puVar4 = puVar1;
    }
    puVar1 = puVar4;
    puVar4 = puVar3;
    cVar2 = *(char *)((int)puVar3 + 0x19);
  }
  return puVar1;
}

// ===== 0x4451d0  ActionMap::lowerBound  (59 байт)  [high: Level_core_neighbor_ai.cpp:5878. L5878: Спуск по ключу узла +0x0c до sentinel +0x3d; 0x445ba0 и 0x445d30 проверяют обратное сравнение]
undefined4 * __thiscall ActionMap::lowerBound(void *this,undefined4 *param_1)

{
  undefined4 *puVar1;
  char cVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  puVar4 = (undefined4 *)(*(undefined4 **)((int)this + 4))[1];
  cVar2 = *(char *)((int)puVar4 + 0x3d);
  puVar1 = *(undefined4 **)((int)this + 4);
  while (cVar2 == '\0') {
    cVar2 = FUN_00410d00(puVar4 + 3,param_1);
    if (cVar2 == '\0') {
      puVar3 = (undefined4 *)*puVar4;
    }
    else {
      puVar3 = (undefined4 *)puVar4[2];
      puVar4 = puVar1;
    }
    puVar1 = puVar4;
    puVar4 = puVar3;
    cVar2 = *(char *)((int)puVar3 + 0x3d);
  }
  return puVar1;
}

// ===== 0x445210  SpeedMap::lowerBound  (59 байт)  [high: Level_core_neighbor_ai.cpp:5906. L5906: Спуск по ключу узла +0x0c до sentinel +0x1d; 0x4459c0 отдельно проверяет обратное сравнение]
undefined4 * __thiscall SpeedMap::lowerBound(void *this,undefined4 *param_1)

{
  undefined4 *puVar1;
  char cVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  puVar4 = (undefined4 *)(*(undefined4 **)((int)this + 4))[1];
  cVar2 = *(char *)((int)puVar4 + 0x1d);
  puVar1 = *(undefined4 **)((int)this + 4);
  while (cVar2 == '\0') {
    cVar2 = FUN_00410d00(puVar4 + 3,param_1);
    if (cVar2 == '\0') {
      puVar3 = (undefined4 *)*puVar4;
    }
    else {
      puVar3 = (undefined4 *)puVar4[2];
      puVar4 = puVar1;
    }
    puVar1 = puVar4;
    puVar4 = puVar3;
    cVar2 = *(char *)((int)puVar3 + 0x1d);
  }
  return puVar1;
}

// ===== 0x445250  FUN_00445250  (75 байт)
void __thiscall FUN_00445250(void *this,undefined4 *param_1,int *param_2,int *param_3)

{
  int *_Memory;
  
  while (_Memory = param_2, _Memory != param_3) {
    param_2 = (int *)*_Memory;
    if (_Memory != *(int **)((int)this + 4)) {
      *(int *)_Memory[1] = *_Memory;
      *(int *)(*_Memory + 4) = _Memory[1];
      _free(_Memory);
      *(int *)((int)this + 8) = *(int *)((int)this + 8) + -1;
    }
  }
  *param_1 = _Memory;
  return;
}

// ===== 0x4452a0  FUN_004452a0  (39 байт)
void FUN_004452a0(undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(0xc);
  if (puVar1 != (undefined4 *)0x0) {
    *puVar1 = param_1;
    puVar1[1] = param_2;
    puVar1[2] = *param_3;
  }
  return;
}

// ===== 0x4452d0  HotspotMap::allocateNode  (55 байт)  [high: Level_core_neighbor_ai.cpp:5968. L5968: Выделяет узел 0x1c с флагом +0x19; 0x448320 использует для заголовка +0x44]
void HotspotMap::allocateNode(void)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(0x1c);
  if (puVar1 != (undefined4 *)0x0) {
    *puVar1 = 0;
  }
  if (puVar1 + 1 != (undefined4 *)0x0) {
    puVar1[1] = 0;
  }
  if (puVar1 + 2 != (undefined4 *)0x0) {
    puVar1[2] = 0;
  }
  *(undefined1 *)(puVar1 + 6) = 1;
  *(undefined1 *)((int)puVar1 + 0x19) = 0;
  return;
}

// ===== 0x445310  ActionMap::allocateNode  (55 байт)  [high: Level_core_neighbor_ai.cpp:5989. L5989: Выделяет узел 0x40 с флагом +0x3d; 0x448320 использует для заголовка +0x50]
void ActionMap::allocateNode(void)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(0x40);
  if (puVar1 != (undefined4 *)0x0) {
    *puVar1 = 0;
  }
  if (puVar1 + 1 != (undefined4 *)0x0) {
    puVar1[1] = 0;
  }
  if (puVar1 + 2 != (undefined4 *)0x0) {
    puVar1[2] = 0;
  }
  *(undefined1 *)(puVar1 + 0xf) = 1;
  *(undefined1 *)((int)puVar1 + 0x3d) = 0;
  return;
}

// ===== 0x445350  SpeedMap::allocateNode  (55 байт)  [high: Level_core_neighbor_ai.cpp:6010. L6010: Выделяет узел 0x20 с флагом +0x1d; 0x448320 использует для заголовка +0x68]
void SpeedMap::allocateNode(void)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(0x20);
  if (puVar1 != (undefined4 *)0x0) {
    *puVar1 = 0;
  }
  if (puVar1 + 1 != (undefined4 *)0x0) {
    puVar1[1] = 0;
  }
  if (puVar1 + 2 != (undefined4 *)0x0) {
    puVar1[2] = 0;
  }
  *(undefined1 *)(puVar1 + 7) = 1;
  *(undefined1 *)((int)puVar1 + 0x1d) = 0;
  return;
}

// ===== 0x445390  FUN_00445390  (81 байт)
void * __thiscall FUN_00445390(void *this,int *param_1)

{
  
  FUN_00410c60(this,param_1);
  ActionRecord::copyConstruct((void *)((int)this + 4),param_1 + 1);
  return this;
}

// ===== 0x4453f0  RoomPath::makeNode  (166 байт)  [high: Level_core_neighbor_ai.cpp:6041. L6041: Создаёт 0x18 байт: предок и его стоимость с добавкой; координаты и ссылка комнаты; вызовы из 0x448060 и 0x4471a0]
int * __thiscall RoomPath::makeNode(void *this,int param_1,int *param_2,undefined4 *param_3,int param_4)

{
  int *piVar1;
  
  piVar1 = operator_new(0x18);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    piVar1[4] = 0;
    piVar1[5] = 0;
  }
  piVar1[5] = *(int *)((int)this + 4);
  *piVar1 = param_1;
  piVar1[2] = *param_2;
  piVar1[3] = param_2[1];
  if (param_3 != (undefined4 *)0x0) {
    (**(code **)*param_3)();
  }
  if ((int *)piVar1[4] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[4] + 4))();
  }
  piVar1[4] = (int)param_3;
  if (param_1 != 0) {
    param_4 = *(int *)(param_1 + 4) + param_4;
  }
  piVar1[1] = param_4;
  return piVar1;
}

// ===== 0x4454a0  Actor::canInterruptJobs  (82 байт)  [high: Level_core_neighbor_ai.cpp:6073. L6073: Та же проверка приоритета и байта прерывания что в 0x447730; без изменения очереди; ScriptActors.h:335]
uint __thiscall Actor::canInterruptJobs(void *this,undefined4 param_1,int param_2)

{
  undefined4 *puVar1;
  int *piVar2;
  int *piVar3;
  
  puVar1 = *(undefined4 **)(*(int *)((int)this + 0x18) + 8);
  piVar3 = (int *)0x0;
  if (puVar1 != (undefined4 *)0x0) {
    piVar3 = (int *)*puVar1;
  }
  piVar2 = *(int **)(*(int *)((int)this + 0x18) + 8);
  if (piVar3 != piVar2) {
    do {
      if ((*(int *)(piVar3[2] + 8) < param_2) || (*(char *)(piVar3[2] + 4) == '\0')) break;
      piVar3 = (int *)*piVar3;
    } while (piVar3 != piVar2);
    if (((piVar3 != piVar2) && (param_2 != 0)) && (piVar3 = (int *)piVar3[2], param_2 <= piVar3[2]))
    {
      return (uint)piVar3 & 0xffffff00;
    }
  }
  return CONCAT31((int3)((uint)piVar3 >> 8),1);
}

// ===== 0x445500  GLObject::firstNonzeroContentName  (88 байт)  [high: Level_core_neighbor_ai.cpp:6100. L6100: Обходит дерево с заголовком +0x5c до ненулевого количества в node+0x10 и возвращает ключ; вызов 0x43f5b0]
int * __thiscall GLObject::firstNonzeroContentName(void *this,int *param_1)

{
  undefined4 *puVar1;
  undefined4 *local_4;
  
  puVar1 = *(undefined4 **)((int)this + 0x5c);
  local_4 = (undefined4 *)*puVar1;
  while( true ) {
    if (local_4 == puVar1) {
      *param_1 = 0;
      return param_1;
    }
    if (local_4[4] != 0) break;
    FUN_00435860((int *)&local_4);
  }
  puVar1 = (undefined4 *)local_4[3];
  *param_1 = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x445560  FUN_00445560  (81 байт)
undefined4 * __thiscall
FUN_00445560(void *this,undefined4 param_1,undefined4 param_2,undefined4 param_3,int *param_4,
            undefined1 param_5)

{
  *(undefined4 *)((int)this + 4) = param_2;
  *(undefined4 *)this = param_1;
  *(undefined4 *)((int)this + 8) = param_3;
  FUN_00410c60((void *)((int)this + 0xc),param_4);
  *(int *)((int)this + 0x10) = param_4[1];
  *(int *)((int)this + 0x14) = param_4[2];
  *(int *)((int)this + 0x18) = param_4[3];
  *(undefined1 *)((int)this + 0x1c) = param_5;
  *(undefined1 *)((int)this + 0x1d) = 0;
  return this;
}

// ===== 0x4455c0  RoomPath::clearSearch  (170 байт)  [high: Level_core_neighbor_ai.cpp:6143. L6143: По завершении 0x448060 очищает открытый список и хранилище узлов с освобождением ссылок на комнаты]
void __fastcall RoomPath::clearSearch(int param_1)

{
  int *piVar1;
  void *_Memory;
  int *piVar2;
  int iVar3;
  
  iVar3 = *(int *)(param_1 + 8);
  while (iVar3 != 0) {
    piVar1 = *(int **)(param_1 + 4);
    if (piVar1 == (int *)0x0) {
      piVar2 = (int *)0x0;
    }
    else {
      piVar2 = (int *)*piVar1;
    }
    if (piVar2 != piVar1) {
      *(int *)piVar2[1] = *piVar2;
      *(int *)(*piVar2 + 4) = piVar2[1];
      _free(piVar2);
      *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + -1;
    }
    iVar3 = *(int *)(param_1 + 8);
  }
  iVar3 = *(int *)(param_1 + 0x14);
  while (iVar3 != 0) {
    iVar3 = 0;
    if (*(int **)(param_1 + 0x10) != (int *)0x0) {
      iVar3 = **(int **)(param_1 + 0x10);
    }
    _Memory = *(void **)(iVar3 + 8);
    if (_Memory != (void *)0x0) {
      FUN_0044b620((int)_Memory);
      _free(_Memory);
    }
    piVar1 = *(int **)(param_1 + 0x10);
    if (piVar1 == (int *)0x0) {
      piVar2 = (int *)0x0;
    }
    else {
      piVar2 = (int *)*piVar1;
    }
    if (piVar2 != piVar1) {
      *(int *)piVar2[1] = *piVar2;
      *(int *)(*piVar2 + 4) = piVar2[1];
      _free(piVar2);
      *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + -1;
    }
    iVar3 = *(int *)(param_1 + 0x14);
  }
  return;
}

// ===== 0x445670  FUN_00445670  (60 байт)
void __fastcall FUN_00445670(void *param_1)

{
  int *piVar1;
  int *piVar2;
  void *local_4;
  
  piVar1 = *(int **)((int)param_1 + 4);
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*piVar1;
  }
  local_4 = param_1;
  FUN_00445250(param_1,&local_4,piVar2,piVar1);
  _free(*(void **)((int)param_1 + 4));
  *(undefined4 *)((int)param_1 + 4) = 0;
  *(undefined4 *)((int)param_1 + 8) = 0;
  return;
}

// ===== 0x4456b0  FUN_004456b0  (140 байт)
undefined4 *
FUN_004456b0(undefined4 param_1,undefined4 param_2,undefined4 param_3,int *param_4,
            undefined1 param_5)

{
  undefined4 *puVar1;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048d3e1;
  local_10 = ExceptionList;
  puVar1 = operator_new(0x1c);
  local_8 = 1;
  if (puVar1 != (undefined4 *)0x0) {
    puVar1[1] = param_2;
    *puVar1 = param_1;
    puVar1[2] = param_3;
    FUN_00410c60(puVar1 + 3,param_4);
    puVar1[4] = param_4[1];
    puVar1[5] = param_4[2];
    *(undefined1 *)(puVar1 + 6) = param_5;
    *(undefined1 *)((int)puVar1 + 0x19) = 0;
  }
  return puVar1;
}

// ===== 0x44573c  FUN_0044573c  (21 байт)
void Catch_0044573c(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x445760  FUN_00445760  (126 байт)
undefined4 *
FUN_00445760(undefined4 param_1,undefined4 param_2,undefined4 param_3,int *param_4,
            undefined1 param_5)

{
  undefined4 *puVar1;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048d401;
  local_10 = ExceptionList;
  puVar1 = operator_new(0x40);
  local_8 = 1;
  if (puVar1 != (undefined4 *)0x0) {
    *puVar1 = param_1;
    puVar1[1] = param_2;
    puVar1[2] = param_3;
    FUN_00445390(puVar1 + 3,param_4);
    *(undefined1 *)(puVar1 + 0xf) = param_5;
    *(undefined1 *)((int)puVar1 + 0x3d) = 0;
  }
  return puVar1;
}

// ===== 0x4457de  FUN_004457de  (21 байт)
void Catch_004457de(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x445800  FUN_00445800  (134 байт)
undefined4 *
FUN_00445800(undefined4 param_1,undefined4 param_2,undefined4 param_3,int *param_4,
            undefined1 param_5)

{
  undefined4 *puVar1;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048d421;
  local_10 = ExceptionList;
  puVar1 = operator_new(0x18);
  local_8 = 1;
  if (puVar1 != (undefined4 *)0x0) {
    puVar1[1] = param_2;
    *puVar1 = param_1;
    puVar1[2] = param_3;
    FUN_00410c60(puVar1 + 3,param_4);
    puVar1[4] = param_4[1];
    *(undefined1 *)(puVar1 + 5) = param_5;
    *(undefined1 *)((int)puVar1 + 0x15) = 0;
  }
  return puVar1;
}

// ===== 0x445886  FUN_00445886  (21 байт)
void Catch_00445886(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x4458a0  FUN_004458a0  (114 байт)
void * FUN_004458a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,int *param_4,
                   undefined1 param_5)

{
  void *this;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048d441;
  local_10 = ExceptionList;
  this = operator_new(0x20);
  local_8 = 1;
  if (this != (void *)0x0) {
    FUN_00445560(this,param_1,param_2,param_3,param_4,param_5);
  }
  return this;
}

// ===== 0x445912  FUN_00445912  (21 байт)
void Catch_00445912(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x445930  RoomPath::init  (134 байт)  [high: Level_core_neighbor_ai.cpp:6370. L6370: Инициализирует два списка поиска и ссылку на уровень +0x18; в 0x4484d0 используется для двух маршрутов]
int __thiscall RoomPath::init(void *this,undefined4 *param_1)

{
  undefined4 uVar1;
  
  uVar1 = FUN_00441090();
  *(undefined4 *)((int)this + 4) = uVar1;
  *(undefined4 *)((int)this + 8) = 0;
  local_4._0_1_ = 1;
  uVar1 = FUN_00441090();
  *(undefined4 *)((int)this + 0x10) = uVar1;
  *(undefined4 *)((int)this + 0x14) = 0;
  *(undefined4 *)((int)this + 0x18) = 0;
  *(undefined4 *)((int)this + 0x28) = 0;
  *(undefined4 *)((int)this + 0x2c) = 0;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x18) + 4))();
  }
  *(undefined4 **)((int)this + 0x18) = param_1;
  return (int)this;
}

// ===== 0x4459c0  Actor::readAnimationSpeed  (214 байт)  [high: Level_core_neighbor_ai.cpp:6396. L6396: Ищет в +0x64 и пишет speed/start/noise только при совпадении; ScriptActors.h:874 и 0x47cb50]
void __thiscall Actor::readAnimationSpeed(void *this,undefined4 *param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  bool bVar2;
  int *piVar3;
  undefined4 **ppuVar4;
  int *local_18;
  undefined4 *local_14;
  undefined4 *local_10;
  
  local_10 = (undefined4 *)&stack0xffffffd8;
  piVar3 = FUN_00410b70(&local_18,param_2);
  local_14 = SpeedMap::lowerBound((void *)((int)this + 100),piVar3);
  if (local_14 != *(undefined4 **)((int)this + 0x68)) {
    local_10 = (undefined4 *)&stack0xffffffd4;
    bVar2 = FUN_004137e0((undefined4 *)*piVar3,(undefined4 *)local_14[3]);
    if (!bVar2) {
      ppuVar4 = &local_14;
      goto LAB_00445a4a;
    }
  }
  local_10 = *(undefined4 **)((int)this + 0x68);
  ppuVar4 = &local_10;
LAB_00445a4a:
  puVar1 = *ppuVar4;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  if (puVar1 != *(undefined4 **)((int)this + 0x68)) {
    *param_1 = puVar1[4];
    param_1[1] = puVar1[5];
    param_1[2] = puVar1[6];
  }
  return;
}

// ===== 0x445aa0  GLObject::getHotspotPosition  (251 байт)  [high: Level_core_neighbor_ai.cpp:6434. L6434: К позиции +0x28/+0x2c добавляет смещение из +0x40; при отсутствии ключа возвращает базовую позицию; NeighborPath.h:336]
void __thiscall GLObject::getHotspotPosition(void *this,int *param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  bool bVar4;
  int *piVar5;
  undefined4 **ppuVar6;
  int *local_18;
  undefined4 *local_14;
  undefined4 *local_10;
  
  local_10 = (undefined4 *)&stack0xffffffd8;
  piVar5 = FUN_00410b70(&local_18,param_2);
  local_14 = HotspotMap::lowerBound((void *)((int)this + 0x40),piVar5);
  if (local_14 != *(undefined4 **)((int)this + 0x44)) {
    local_10 = (undefined4 *)&stack0xffffffd4;
    bVar4 = FUN_004137e0((undefined4 *)*piVar5,(undefined4 *)local_14[3]);
    if (!bVar4) {
      ppuVar6 = &local_14;
      goto LAB_00445b2a;
    }
  }
  local_10 = *(undefined4 **)((int)this + 0x44);
  ppuVar6 = &local_10;
LAB_00445b2a:
  puVar1 = *ppuVar6;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  if (puVar1 != *(undefined4 **)((int)this + 0x44)) {
    iVar2 = puVar1[5];
    iVar3 = *(int *)((int)this + 0x2c);
    *param_1 = *(int *)((int)this + 0x28) + puVar1[4];
    param_1[1] = iVar3 + iVar2;
    return;
  }
  *param_1 = *(int *)((int)this + 0x28);
  param_1[1] = *(int *)((int)this + 0x2c);
  return;
}

// ===== 0x445ba0  GLObject::tryGetAction  (400 байт)  [high: Level_core_neighbor_ai.cpp:6478. L6478: Ищет по имени и необязательному актёру в +0x4c и копирует через 0x444b90; при промахе 0x4354b0]
uint __thiscall GLObject::tryGetAction(void *this,void *param_1,int *param_2,int *param_3)

{
  undefined4 *puVar1;
  undefined3 uVar2;
  bool bVar3;
  int *piVar4;
  int *piVar5;
  undefined4 **ppuVar6;
  uint uVar7;
  void *unaff_retaddr;
  int *local_18;
  undefined4 *puStack_14;
  undefined4 *local_10;
  
  uStack_3 = 0;
  uVar2 = uStack_3;
  uStack_3 = 0;
  if (param_3 == (int *)0x0) {
    piVar4 = param_2;
    uStack_3 = uVar2;
    if (param_2 != (int *)0x0) {
      (**(code **)*param_2)();
    }
  }
  else {
    local_10 = (undefined4 *)&stack0xffffffcc;
    piVar4 = ActionRecord::makeActorKey(&local_18,param_2,param_3);
    if ((undefined4 *)*piVar4 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar4)();
    }
    piVar4 = (int *)*piVar4;
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
  }
  local_10 = (undefined4 *)&stack0xffffffd0;
  piVar5 = FUN_00410b70(&local_18,piVar4);
  _local_4 = CONCAT31(uStack_3,4);
  puStack_14 = ActionMap::lowerBound((void *)((int)this + 0x4c),piVar5);
  if (puStack_14 != *(undefined4 **)((int)this + 0x50)) {
    local_10 = (undefined4 *)&stack0xffffffcc;
    bVar3 = FUN_004137e0((undefined4 *)*piVar5,(undefined4 *)puStack_14[3]);
    if (!bVar3) {
      ppuVar6 = &puStack_14;
      goto LAB_00445c97;
    }
  }
  local_10 = *(undefined4 **)((int)this + 0x50);
  ppuVar6 = &local_10;
LAB_00445c97:
  puVar1 = *ppuVar6;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  local_18 = (int *)0x0;
  if (puVar1 == *(undefined4 **)((int)this + 0x50)) {
    uVar7 = FUN_004354b0(*(undefined4 **)((int)this + 4),param_3,param_2);
    if (piVar4 != (int *)0x0) {
      uVar7 = (**(code **)(*piVar4 + 4))();
    }
    uVar7 = uVar7 & 0xffffff00;
  }
  else {
    piVar5 = ActionRecord::assign(param_1,puVar1 + 4);
    _local_4 = CONCAT31(uStack_3,1);
    if (piVar4 != (int *)0x0) {
      piVar5 = (int *)(**(code **)(*piVar4 + 4))();
    }
    uVar7 = CONCAT31((int3)((uint)piVar5 >> 8),1);
  }
  return uVar7;
}

// ===== 0x445d30  GLObject::hasAction  (313 байт)  [high: Level_core_neighbor_ai.cpp:6553. L6553: Как 0x445ba0 проверяет запись +0x4c но без копирования; NeighborPath.h:340]
bool __thiscall GLObject::hasAction(void *this,int *param_1,int *param_2)

{
  int *piVar1;
  undefined3 uVar2;
  bool bVar3;
  int *piVar4;
  int **ppiVar5;
  int *local_18;
  int *piStack_14;
  int *local_10;
  
  uStack_3 = 0;
  uVar2 = uStack_3;
  uStack_3 = 0;
  if (param_1 == (int *)0x0) {
    uStack_3 = uVar2;
    if (param_2 != (int *)0x0) {
      (**(code **)*param_2)();
    }
  }
  else {
    local_10 = (int *)&stack0xffffffcc;
    piVar4 = ActionRecord::makeActorKey(&local_18,param_2,param_1);
    if ((undefined4 *)*piVar4 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar4)();
    }
    param_2 = (int *)*piVar4;
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
  }
  local_10 = (int *)&stack0xffffffd0;
  piVar4 = FUN_00410b70(&local_10,param_2);
  _local_4 = CONCAT31(uStack_3,4);
  local_18 = ActionMap::lowerBound((void *)((int)this + 0x4c),piVar4);
  if (local_18 != *(int **)((int)this + 0x50)) {
    piStack_14 = (int *)&stack0xffffffcc;
    bVar3 = FUN_004137e0((undefined4 *)*piVar4,(undefined4 *)local_18[3]);
    if (!bVar3) {
      ppiVar5 = &local_18;
      goto LAB_00445e27;
    }
  }
  piStack_14 = *(int **)((int)this + 0x50);
  ppiVar5 = &piStack_14;
LAB_00445e27:
  piVar4 = *ppiVar5;
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  piVar1 = *(int **)((int)this + 0x50);
  _local_4 = CONCAT31(uStack_3,1);
  if (param_2 != (int *)0x0) {
    (**(code **)(*param_2 + 4))();
  }
  return piVar4 != piVar1;
}

// ===== 0x445e70  RoomPath::releaseMembers  (207 байт)  [high: Level_core_neighbor_ai.cpp:6613. L6613: Освобождает ссылки +0x2c/+0x28/+0x18 и оба списка после сравнений маршрутов в 0x4484d0]
void __fastcall RoomPath::releaseMembers(void *param_1)

{
  int *piVar1;
  int *piVar2;
  void *local_10;
  
  local_10 = param_1;
  if (*(int **)((int)param_1 + 0x2c) != (int *)0x0) {
    (**(code **)(**(int **)((int)param_1 + 0x2c) + 4))();
  }
  *(undefined4 *)((int)param_1 + 0x2c) = 0;
  local_4._0_1_ = 2;
  if (*(int **)((int)param_1 + 0x28) != (int *)0x0) {
    (**(code **)(**(int **)((int)param_1 + 0x28) + 4))();
  }
  *(undefined4 *)((int)param_1 + 0x28) = 0;
  if (*(int **)((int)param_1 + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)((int)param_1 + 0x18) + 4))();
  }
  *(undefined4 *)((int)param_1 + 0x18) = 0;
  piVar1 = *(int **)((int)param_1 + 0x10);
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*piVar1;
  }
  FUN_00445250((void *)((int)param_1 + 0xc),&local_10,piVar2,piVar1);
  _free(*(void **)((int)param_1 + 0x10));
  *(undefined4 *)((int)param_1 + 0x10) = 0;
  *(undefined4 *)((int)param_1 + 0x14) = 0;
  piVar1 = *(int **)((int)param_1 + 4);
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*piVar1;
  }
  FUN_00445250(param_1,&local_10,piVar2,piVar1);
  _free(*(void **)((int)param_1 + 4));
  *(undefined4 *)((int)param_1 + 4) = 0;
  *(undefined4 *)((int)param_1 + 8) = 0;
  return;
}

// ===== 0x445f40  GLObject::removeContent  (218 байт)  [high: Level_core_neighbor_ai.cpp:6660. L6660: При отрицательной дельте в 0x437ac0 вычитает из найденного количества в +0x58 до минимума 0]
void __thiscall GLObject::removeContent(void *this,undefined4 *param_1,int param_2)

{
  undefined4 *puVar1;
  bool bVar2;
  int *piVar3;
  undefined4 **ppuVar4;
  int *local_18;
  undefined4 *local_14;
  undefined4 *local_10;
  
  local_10 = (undefined4 *)&stack0xffffffd4;
  piVar3 = FUN_00410b70(&local_18,param_1);
  local_14 = StringWordMap::lowerBound((void *)((int)this + 0x58),piVar3);
  if (local_14 != *(undefined4 **)((int)this + 0x5c)) {
    local_10 = (undefined4 *)&stack0xffffffd0;
    bVar2 = FUN_004137e0((undefined4 *)*piVar3,(undefined4 *)local_14[3]);
    if (!bVar2) {
      ppuVar4 = &local_14;
      goto LAB_00445fc9;
    }
  }
  local_10 = *(undefined4 **)((int)this + 0x5c);
  ppuVar4 = &local_10;
LAB_00445fc9:
  puVar1 = *ppuVar4;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  if (puVar1 != *(undefined4 **)((int)this + 0x5c)) {
    param_2 = puVar1[4] - param_2;
    param_1 = (undefined4 *)0x0;
    ppuVar4 = &param_1;
    if (-1 < param_2) {
      ppuVar4 = (undefined4 **)&param_2;
    }
    puVar1[4] = *ppuVar4;
  }
  return;
}

// ===== 0x446020  GLObject::getContentCount  (216 байт)  [high: Level_core_neighbor_ai.cpp:6702. L6702: Берёт количество из узла карты +0x58 либо 0; ScriptActors.h:786 и 0x47e720]
undefined4 __thiscall GLObject::getContentCount(void *this,undefined4 *param_1)

{
  undefined4 *puVar1;
  bool bVar2;
  int *piVar3;
  undefined4 **ppuVar4;
  int *local_18;
  undefined4 *local_14;
  undefined4 *local_10;
  
  local_10 = (undefined4 *)&stack0xffffffd8;
  piVar3 = FUN_00410b70(&local_18,param_1);
  local_14 = StringWordMap::lowerBound((void *)((int)this + 0x58),piVar3);
  if (local_14 != *(undefined4 **)((int)this + 0x5c)) {
    local_10 = (undefined4 *)&stack0xffffffd4;
    bVar2 = FUN_004137e0((undefined4 *)*piVar3,(undefined4 *)local_14[3]);
    if (!bVar2) {
      ppuVar4 = &local_14;
      goto LAB_004460aa;
    }
  }
  local_10 = *(undefined4 **)((int)this + 0x5c);
  ppuVar4 = &local_10;
LAB_004460aa:
  puVar1 = *ppuVar4;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  if (puVar1 != *(undefined4 **)((int)this + 0x5c)) {
    return puVar1[4];
  }
  return 0;
}

// ===== 0x446100  GLObject::acceptsContentKey  (230 байт)  [high: Level_core_neighbor_ai.cpp:6738. L6738: Для Woody и соседа всегда true; для других проверяет наличие ключа без проверки количества; 0x47eb20]
bool __thiscall GLObject::acceptsContentKey(void *this,undefined4 *param_1)

{
  int iVar1;
  int iVar2;
  bool bVar3;
  int *piVar4;
  int *local_14;
  undefined4 local_10;
  
  local_14 = (int *)&stack0xffffffd8;
  bVar3 = wstring_equals(*(undefined4 **)((int)this + 4),STR_woody);
  if (!bVar3) {
    local_14 = (int *)&stack0xffffffd8;
    bVar3 = wstring_equals(*(undefined4 **)((int)this + 4),STR_neighbor);
    if (!bVar3) {
      iVar1 = *(int *)((int)this + 0x5c);
      local_14 = (int *)&stack0xffffffdc;
      piVar4 = FUN_00410b70(&local_14,param_1);
      local_4._0_1_ = 1;
      piVar4 = (int *)StringWordMap::find((void *)((int)this + 0x58),&local_10,piVar4);
      iVar2 = *piVar4;
      if (local_14 != (int *)0x0) {
        (**(code **)(*local_14 + 4))();
      }
      return iVar2 != iVar1;
    }
  }
  return true;
}

// ===== 0x4461f0  FUN_004461f0  (60 байт)
void __fastcall FUN_004461f0(void *param_1)

{
  int *piVar1;
  int *piVar2;
  void *local_4;
  
  piVar1 = *(int **)((int)param_1 + 4);
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*piVar1;
  }
  local_4 = param_1;
  FUN_00441890(param_1,&local_4,piVar2,piVar1);
  _free(*(void **)((int)param_1 + 4));
  *(undefined4 *)((int)param_1 + 4) = 0;
  *(undefined4 *)((int)param_1 + 8) = 0;
  return;
}

// ===== 0x446230  FUN_00446230  (171 байт)
void __thiscall FUN_00446230(void *this,uint param_1)

{
  char *pcVar1;
  char *pcVar2;
  undefined1 local_50 [4];
  undefined1 local_4c;
  undefined4 local_3c;
  undefined4 local_38;
  undefined **local_34 [10];
  
  if (0x3fffffffU - *(int *)((int)this + 8) < param_1) {
    local_38 = 0xf;
    local_3c = 0;
    local_4c = 0;
    pcVar1 = "list<T> too long";
    do {
      pcVar2 = pcVar1;
      pcVar1 = pcVar2 + 1;
    } while (*pcVar2 != '\0');
    FUN_00404530(local_50,(undefined4 *)"list<T> too long",(uint)(pcVar2 + -0x4e0a64));
    FUN_00403fa0(local_34,local_50);
    local_34[0] = &PTR_FUN_004e5c64;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_34,&DAT_4f7ff4);
  }
  *(uint *)((int)this + 8) = *(int *)((int)this + 8) + param_1;
  return;
}

// ===== 0x4462e0  FUN_004462e0  (465 байт)
void __thiscall
FUN_004462e0(void *this,undefined4 *param_1,char param_2,undefined4 *param_3,int *param_4)

{
  char cVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  char *pcVar5;
  char *pcVar6;
  int *piVar7;
  int *piVar8;
  int *piVar9;
  undefined1 local_50 [4];
  undefined1 local_4c;
  undefined4 local_3c;
  undefined4 local_38;
  undefined **local_34 [10];
  
  if (0x15555553 < *(uint *)((int)this + 8)) {
    local_38 = 0xf;
    local_3c = 0;
    local_4c = 0;
    pcVar5 = "map/set<T> too long";
    do {
      pcVar6 = pcVar5;
      pcVar5 = pcVar6 + 1;
    } while (*pcVar6 != '\0');
    FUN_00404530(local_50,(undefined4 *)"map/set<T> too long",(uint)(pcVar6 + -0x4e6e5c));
    FUN_00403fa0(local_34,local_50);
    local_34[0] = &PTR_FUN_004e5c64;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_34,&DAT_4f7ff4);
  }
  piVar7 = FUN_004456b0(*(undefined4 *)((int)this + 4),param_3,*(undefined4 *)((int)this + 4),
                        param_4,0);
  *(int *)((int)this + 8) = *(int *)((int)this + 8) + 1;
  if (param_3 == *(undefined4 **)((int)this + 4)) {
    (*(undefined4 **)((int)this + 4))[1] = piVar7;
    **(undefined4 **)((int)this + 4) = piVar7;
    *(int **)(*(int *)((int)this + 4) + 8) = piVar7;
  }
  else if (param_2 == '\0') {
    param_3[2] = piVar7;
    if (param_3 == *(undefined4 **)(*(int *)((int)this + 4) + 8)) {
      *(int **)(*(int *)((int)this + 4) + 8) = piVar7;
    }
  }
  else {
    *param_3 = piVar7;
    if (param_3 == (undefined4 *)**(int **)((int)this + 4)) {
      **(int **)((int)this + 4) = (int)piVar7;
    }
  }
  cVar1 = *(char *)(piVar7[1] + 0x18);
  piVar9 = piVar7;
  while (cVar1 == '\0') {
    piVar8 = piVar9 + 1;
    piVar2 = (int *)*piVar8;
    piVar3 = *(int **)piVar2[1];
    if (piVar2 == piVar3) {
      iVar4 = ((undefined4 *)piVar2[1])[2];
      if (*(char *)(iVar4 + 0x18) == '\0') {
        *(undefined1 *)(piVar2 + 6) = 1;
        *(undefined1 *)(iVar4 + 0x18) = 1;
        *(undefined1 *)(*(int *)(*piVar8 + 4) + 0x18) = 0;
        piVar9 = *(int **)(*piVar8 + 4);
      }
      else {
        if (piVar9 == (int *)piVar2[2]) {
          FUN_0043e810(this,(int)piVar2);
          piVar9 = piVar2;
        }
        *(undefined1 *)(piVar9[1] + 0x18) = 1;
        *(undefined1 *)(*(int *)(piVar9[1] + 4) + 0x18) = 0;
        FUN_0043e4c0(this,*(int **)(piVar9[1] + 4));
      }
    }
    else if ((char)piVar3[6] == '\0') {
      *(undefined1 *)(piVar2 + 6) = 1;
      *(undefined1 *)(piVar3 + 6) = 1;
      *(undefined1 *)(*(int *)(*piVar8 + 4) + 0x18) = 0;
      piVar9 = *(int **)(*piVar8 + 4);
    }
    else {
      if (piVar9 == (int *)*piVar2) {
        FUN_0043e4c0(this,piVar2);
        piVar9 = piVar2;
      }
      *(undefined1 *)(piVar9[1] + 0x18) = 1;
      *(undefined1 *)(*(int *)(piVar9[1] + 4) + 0x18) = 0;
      FUN_0043e810(this,*(int *)(piVar9[1] + 4));
    }
    cVar1 = *(char *)(piVar9[1] + 0x18);
  }
  *(undefined1 *)(*(int *)(*(int *)((int)this + 4) + 4) + 0x18) = 1;
  *param_1 = piVar7;
  return;
}

// ===== 0x4464c0  FUN_004464c0  (465 байт)
void __thiscall
FUN_004464c0(void *this,undefined4 *param_1,char param_2,undefined4 *param_3,int *param_4)

{
  char cVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  char *pcVar5;
  char *pcVar6;
  int *piVar7;
  int *piVar8;
  int *piVar9;
  undefined1 local_50 [4];
  undefined1 local_4c;
  undefined4 local_3c;
  undefined4 local_38;
  undefined **local_34 [10];
  
  if (0x5555553 < *(uint *)((int)this + 8)) {
    local_38 = 0xf;
    local_3c = 0;
    local_4c = 0;
    pcVar5 = "map/set<T> too long";
    do {
      pcVar6 = pcVar5;
      pcVar5 = pcVar6 + 1;
    } while (*pcVar6 != '\0');
    FUN_00404530(local_50,(undefined4 *)"map/set<T> too long",(uint)(pcVar6 + -0x4e6e5c));
    FUN_00403fa0(local_34,local_50);
    local_34[0] = &PTR_FUN_004e5c64;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_34,&DAT_4f7ff4);
  }
  piVar7 = FUN_00445760(*(undefined4 *)((int)this + 4),param_3,*(undefined4 *)((int)this + 4),
                        param_4,0);
  *(int *)((int)this + 8) = *(int *)((int)this + 8) + 1;
  if (param_3 == *(undefined4 **)((int)this + 4)) {
    (*(undefined4 **)((int)this + 4))[1] = piVar7;
    **(undefined4 **)((int)this + 4) = piVar7;
    *(int **)(*(int *)((int)this + 4) + 8) = piVar7;
  }
  else if (param_2 == '\0') {
    param_3[2] = piVar7;
    if (param_3 == *(undefined4 **)(*(int *)((int)this + 4) + 8)) {
      *(int **)(*(int *)((int)this + 4) + 8) = piVar7;
    }
  }
  else {
    *param_3 = piVar7;
    if (param_3 == (undefined4 *)**(int **)((int)this + 4)) {
      **(int **)((int)this + 4) = (int)piVar7;
    }
  }
  cVar1 = *(char *)(piVar7[1] + 0x3c);
  piVar9 = piVar7;
  while (cVar1 == '\0') {
    piVar8 = piVar9 + 1;
    piVar2 = (int *)*piVar8;
    piVar3 = *(int **)piVar2[1];
    if (piVar2 == piVar3) {
      iVar4 = ((undefined4 *)piVar2[1])[2];
      if (*(char *)(iVar4 + 0x3c) == '\0') {
        *(undefined1 *)(piVar2 + 0xf) = 1;
        *(undefined1 *)(iVar4 + 0x3c) = 1;
        *(undefined1 *)(*(int *)(*piVar8 + 4) + 0x3c) = 0;
        piVar9 = *(int **)(*piVar8 + 4);
      }
      else {
        if (piVar9 == (int *)piVar2[2]) {
          FUN_0043e870(this,(int)piVar2);
          piVar9 = piVar2;
        }
        *(undefined1 *)(piVar9[1] + 0x3c) = 1;
        *(undefined1 *)(*(int *)(piVar9[1] + 4) + 0x3c) = 0;
        FUN_0043e560(this,*(int **)(piVar9[1] + 4));
      }
    }
    else if ((char)piVar3[0xf] == '\0') {
      *(undefined1 *)(piVar2 + 0xf) = 1;
      *(undefined1 *)(piVar3 + 0xf) = 1;
      *(undefined1 *)(*(int *)(*piVar8 + 4) + 0x3c) = 0;
      piVar9 = *(int **)(*piVar8 + 4);
    }
    else {
      if (piVar9 == (int *)*piVar2) {
        FUN_0043e560(this,piVar2);
        piVar9 = piVar2;
      }
      *(undefined1 *)(piVar9[1] + 0x3c) = 1;
      *(undefined1 *)(*(int *)(piVar9[1] + 4) + 0x3c) = 0;
      FUN_0043e870(this,*(int *)(piVar9[1] + 4));
    }
    cVar1 = *(char *)(piVar9[1] + 0x3c);
  }
  *(undefined1 *)(*(int *)(*(int *)((int)this + 4) + 4) + 0x3c) = 1;
  *param_1 = piVar7;
  return;
}

// ===== 0x4466a0  FUN_004466a0  (465 байт)
void __thiscall
FUN_004466a0(void *this,undefined4 *param_1,char param_2,undefined4 *param_3,int *param_4)

{
  char cVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  char *pcVar5;
  char *pcVar6;
  int *piVar7;
  int *piVar8;
  int *piVar9;
  undefined1 local_50 [4];
  undefined1 local_4c;
  undefined4 local_3c;
  undefined4 local_38;
  undefined **local_34 [10];
  
  if (0x1ffffffd < *(uint *)((int)this + 8)) {
    local_38 = 0xf;
    local_3c = 0;
    local_4c = 0;
    pcVar5 = "map/set<T> too long";
    do {
      pcVar6 = pcVar5;
      pcVar5 = pcVar6 + 1;
    } while (*pcVar6 != '\0');
    FUN_00404530(local_50,(undefined4 *)"map/set<T> too long",(uint)(pcVar6 + -0x4e6e5c));
    FUN_00403fa0(local_34,local_50);
    local_34[0] = &PTR_FUN_004e5c64;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_34,&DAT_4f7ff4);
  }
  piVar7 = FUN_00445800(*(undefined4 *)((int)this + 4),param_3,*(undefined4 *)((int)this + 4),
                        param_4,0);
  *(int *)((int)this + 8) = *(int *)((int)this + 8) + 1;
  if (param_3 == *(undefined4 **)((int)this + 4)) {
    (*(undefined4 **)((int)this + 4))[1] = piVar7;
    **(undefined4 **)((int)this + 4) = piVar7;
    *(int **)(*(int *)((int)this + 4) + 8) = piVar7;
  }
  else if (param_2 == '\0') {
    param_3[2] = piVar7;
    if (param_3 == *(undefined4 **)(*(int *)((int)this + 4) + 8)) {
      *(int **)(*(int *)((int)this + 4) + 8) = piVar7;
    }
  }
  else {
    *param_3 = piVar7;
    if (param_3 == (undefined4 *)**(int **)((int)this + 4)) {
      **(int **)((int)this + 4) = (int)piVar7;
    }
  }
  cVar1 = *(char *)(piVar7[1] + 0x14);
  piVar9 = piVar7;
  while (cVar1 == '\0') {
    piVar8 = piVar9 + 1;
    piVar2 = (int *)*piVar8;
    piVar3 = *(int **)piVar2[1];
    if (piVar2 == piVar3) {
      iVar4 = ((undefined4 *)piVar2[1])[2];
      if (*(char *)(iVar4 + 0x14) == '\0') {
        *(undefined1 *)(piVar2 + 5) = 1;
        *(undefined1 *)(iVar4 + 0x14) = 1;
        *(undefined1 *)(*(int *)(*piVar8 + 4) + 0x14) = 0;
        piVar9 = *(int **)(*piVar8 + 4);
      }
      else {
        if (piVar9 == (int *)piVar2[2]) {
          FUN_0043e8d0(this,(int)piVar2);
          piVar9 = piVar2;
        }
        *(undefined1 *)(piVar9[1] + 0x14) = 1;
        *(undefined1 *)(*(int *)(piVar9[1] + 4) + 0x14) = 0;
        FUN_0043e5c0(this,*(int **)(piVar9[1] + 4));
      }
    }
    else if ((char)piVar3[5] == '\0') {
      *(undefined1 *)(piVar2 + 5) = 1;
      *(undefined1 *)(piVar3 + 5) = 1;
      *(undefined1 *)(*(int *)(*piVar8 + 4) + 0x14) = 0;
      piVar9 = *(int **)(*piVar8 + 4);
    }
    else {
      if (piVar9 == (int *)*piVar2) {
        FUN_0043e5c0(this,piVar2);
        piVar9 = piVar2;
      }
      *(undefined1 *)(piVar9[1] + 0x14) = 1;
      *(undefined1 *)(*(int *)(piVar9[1] + 4) + 0x14) = 0;
      FUN_0043e8d0(this,*(int *)(piVar9[1] + 4));
    }
    cVar1 = *(char *)(piVar9[1] + 0x14);
  }
  *(undefined1 *)(*(int *)(*(int *)((int)this + 4) + 4) + 0x14) = 1;
  *param_1 = piVar7;
  return;
}

// ===== 0x446880  FUN_00446880  (465 байт)
void __thiscall
FUN_00446880(void *this,undefined4 *param_1,char param_2,undefined4 *param_3,int *param_4)

{
  char cVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  char *pcVar5;
  char *pcVar6;
  int *piVar7;
  int *piVar8;
  int *piVar9;
  undefined1 local_50 [4];
  undefined1 local_4c;
  undefined4 local_3c;
  undefined4 local_38;
  undefined **local_34 [10];
  
  if (0xffffffd < *(uint *)((int)this + 8)) {
    local_38 = 0xf;
    local_3c = 0;
    local_4c = 0;
    pcVar5 = "map/set<T> too long";
    do {
      pcVar6 = pcVar5;
      pcVar5 = pcVar6 + 1;
    } while (*pcVar6 != '\0');
    FUN_00404530(local_50,(undefined4 *)"map/set<T> too long",(uint)(pcVar6 + -0x4e6e5c));
    FUN_00403fa0(local_34,local_50);
    local_34[0] = &PTR_FUN_004e5c64;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_34,&DAT_4f7ff4);
  }
  piVar7 = FUN_004458a0(*(undefined4 *)((int)this + 4),param_3,*(undefined4 *)((int)this + 4),
                        param_4,0);
  *(int *)((int)this + 8) = *(int *)((int)this + 8) + 1;
  if (param_3 == *(undefined4 **)((int)this + 4)) {
    (*(undefined4 **)((int)this + 4))[1] = piVar7;
    **(undefined4 **)((int)this + 4) = piVar7;
    *(int **)(*(int *)((int)this + 4) + 8) = piVar7;
  }
  else if (param_2 == '\0') {
    param_3[2] = piVar7;
    if (param_3 == *(undefined4 **)(*(int *)((int)this + 4) + 8)) {
      *(int **)(*(int *)((int)this + 4) + 8) = piVar7;
    }
  }
  else {
    *param_3 = piVar7;
    if (param_3 == (undefined4 *)**(int **)((int)this + 4)) {
      **(int **)((int)this + 4) = (int)piVar7;
    }
  }
  cVar1 = *(char *)(piVar7[1] + 0x1c);
  piVar9 = piVar7;
  while (cVar1 == '\0') {
    piVar8 = piVar9 + 1;
    piVar2 = (int *)*piVar8;
    piVar3 = *(int **)piVar2[1];
    if (piVar2 == piVar3) {
      iVar4 = ((undefined4 *)piVar2[1])[2];
      if (*(char *)(iVar4 + 0x1c) == '\0') {
        *(undefined1 *)(piVar2 + 7) = 1;
        *(undefined1 *)(iVar4 + 0x1c) = 1;
        *(undefined1 *)(*(int *)(*piVar8 + 4) + 0x1c) = 0;
        piVar9 = *(int **)(*piVar8 + 4);
      }
      else {
        if (piVar9 == (int *)piVar2[2]) {
          FUN_0043e930(this,(int)piVar2);
          piVar9 = piVar2;
        }
        *(undefined1 *)(piVar9[1] + 0x1c) = 1;
        *(undefined1 *)(*(int *)(piVar9[1] + 4) + 0x1c) = 0;
        FUN_0043e660(this,*(int **)(piVar9[1] + 4));
      }
    }
    else if ((char)piVar3[7] == '\0') {
      *(undefined1 *)(piVar2 + 7) = 1;
      *(undefined1 *)(piVar3 + 7) = 1;
      *(undefined1 *)(*(int *)(*piVar8 + 4) + 0x1c) = 0;
      piVar9 = *(int **)(*piVar8 + 4);
    }
    else {
      if (piVar9 == (int *)*piVar2) {
        FUN_0043e660(this,piVar2);
        piVar9 = piVar2;
      }
      *(undefined1 *)(piVar9[1] + 0x1c) = 1;
      *(undefined1 *)(*(int *)(piVar9[1] + 4) + 0x1c) = 0;
      FUN_0043e930(this,*(int *)(piVar9[1] + 4));
    }
    cVar1 = *(char *)(piVar9[1] + 0x1c);
  }
  *(undefined1 *)(*(int *)(*(int *)((int)this + 4) + 4) + 0x1c) = 1;
  *param_1 = piVar7;
  return;
}

// ===== 0x446a60  FUN_00446a60  (178 байт)
void __thiscall FUN_00446a60(void *this,undefined4 *param_1,int *param_2)

{
  int *piVar1;
  int *piVar2;
  int *this_00;
  char cVar3;
  undefined4 *puVar4;
  int *piVar5;
  char local_4;
  
  this_00 = param_2;
  piVar1 = (int *)(*(int **)((int)this + 4))[1];
  cVar3 = *(char *)((int)piVar1 + 0x19);
  local_4 = '\x01';
  piVar2 = *(int **)((int)this + 4);
  while (cVar3 == '\0') {
    local_4 = FUN_00410d00(this_00,piVar1 + 3);
    if (local_4 == '\0') {
      piVar5 = (int *)piVar1[2];
    }
    else {
      piVar5 = (int *)*piVar1;
    }
    piVar2 = piVar1;
    piVar1 = piVar5;
    cVar3 = *(char *)((int)piVar5 + 0x19);
  }
  param_2 = piVar2;
  if (local_4 != '\0') {
    if (piVar2 == (int *)**(int **)((int)this + 4)) {
      local_4 = '\x01';
      goto LAB_00446abd;
    }
    FUN_004447a0((int *)&param_2);
  }
  piVar1 = param_2;
  cVar3 = FUN_00410d00(param_2 + 3,this_00);
  if (cVar3 == '\0') {
    *param_1 = piVar1;
    *(undefined1 *)(param_1 + 1) = 0;
    return;
  }
LAB_00446abd:
  puVar4 = (undefined4 *)FUN_004462e0(this,&param_2,local_4,piVar2,this_00);
  *param_1 = *puVar4;
  *(undefined1 *)(param_1 + 1) = 1;
  return;
}

// ===== 0x446b20  FUN_00446b20  (178 байт)
void __thiscall FUN_00446b20(void *this,undefined4 *param_1,int *param_2)

{
  int *piVar1;
  int *piVar2;
  int *this_00;
  char cVar3;
  undefined4 *puVar4;
  int *piVar5;
  char local_4;
  
  this_00 = param_2;
  piVar1 = (int *)(*(int **)((int)this + 4))[1];
  cVar3 = *(char *)((int)piVar1 + 0x3d);
  local_4 = '\x01';
  piVar2 = *(int **)((int)this + 4);
  while (cVar3 == '\0') {
    local_4 = FUN_00410d00(this_00,piVar1 + 3);
    if (local_4 == '\0') {
      piVar5 = (int *)piVar1[2];
    }
    else {
      piVar5 = (int *)*piVar1;
    }
    piVar2 = piVar1;
    piVar1 = piVar5;
    cVar3 = *(char *)((int)piVar5 + 0x3d);
  }
  param_2 = piVar2;
  if (local_4 != '\0') {
    if (piVar2 == (int *)**(int **)((int)this + 4)) {
      local_4 = '\x01';
      goto LAB_00446b7d;
    }
    FUN_00444800((int *)&param_2);
  }
  piVar1 = param_2;
  cVar3 = FUN_00410d00(param_2 + 3,this_00);
  if (cVar3 == '\0') {
    *param_1 = piVar1;
    *(undefined1 *)(param_1 + 1) = 0;
    return;
  }
LAB_00446b7d:
  puVar4 = (undefined4 *)FUN_004464c0(this,&param_2,local_4,piVar2,this_00);
  *param_1 = *puVar4;
  *(undefined1 *)(param_1 + 1) = 1;
  return;
}

// ===== 0x446be0  FUN_00446be0  (178 байт)
void __thiscall FUN_00446be0(void *this,undefined4 *param_1,int *param_2)

{
  int *piVar1;
  int *piVar2;
  int *this_00;
  char cVar3;
  undefined4 *puVar4;
  int *piVar5;
  char local_4;
  
  this_00 = param_2;
  piVar1 = (int *)(*(int **)((int)this + 4))[1];
  cVar3 = *(char *)((int)piVar1 + 0x15);
  local_4 = '\x01';
  piVar2 = *(int **)((int)this + 4);
  while (cVar3 == '\0') {
    local_4 = FUN_00410d00(this_00,piVar1 + 3);
    if (local_4 == '\0') {
      piVar5 = (int *)piVar1[2];
    }
    else {
      piVar5 = (int *)*piVar1;
    }
    piVar2 = piVar1;
    piVar1 = piVar5;
    cVar3 = *(char *)((int)piVar5 + 0x15);
  }
  param_2 = piVar2;
  if (local_4 != '\0') {
    if (piVar2 == (int *)**(int **)((int)this + 4)) {
      local_4 = '\x01';
      goto LAB_00446c3d;
    }
    FUN_00444860((int *)&param_2);
  }
  piVar1 = param_2;
  cVar3 = FUN_00410d00(param_2 + 3,this_00);
  if (cVar3 == '\0') {
    *param_1 = piVar1;
    *(undefined1 *)(param_1 + 1) = 0;
    return;
  }
LAB_00446c3d:
  puVar4 = (undefined4 *)FUN_004466a0(this,&param_2,local_4,piVar2,this_00);
  *param_1 = *puVar4;
  *(undefined1 *)(param_1 + 1) = 1;
  return;
}

// ===== 0x446ca0  FUN_00446ca0  (178 байт)
void __thiscall FUN_00446ca0(void *this,undefined4 *param_1,int *param_2)

{
  int *piVar1;
  int *piVar2;
  int *this_00;
  char cVar3;
  undefined4 *puVar4;
  int *piVar5;
  char local_4;
  
  this_00 = param_2;
  piVar1 = (int *)(*(int **)((int)this + 4))[1];
  cVar3 = *(char *)((int)piVar1 + 0x1d);
  local_4 = '\x01';
  piVar2 = *(int **)((int)this + 4);
  while (cVar3 == '\0') {
    local_4 = FUN_00410d00(this_00,piVar1 + 3);
    if (local_4 == '\0') {
      piVar5 = (int *)piVar1[2];
    }
    else {
      piVar5 = (int *)*piVar1;
    }
    piVar2 = piVar1;
    piVar1 = piVar5;
    cVar3 = *(char *)((int)piVar5 + 0x1d);
  }
  param_2 = piVar2;
  if (local_4 != '\0') {
    if (piVar2 == (int *)**(int **)((int)this + 4)) {
      local_4 = '\x01';
      goto LAB_00446cfd;
    }
    FUN_004448c0((int *)&param_2);
  }
  piVar1 = param_2;
  cVar3 = FUN_00410d00(param_2 + 3,this_00);
  if (cVar3 == '\0') {
    *param_1 = piVar1;
    *(undefined1 *)(param_1 + 1) = 0;
    return;
  }
LAB_00446cfd:
  puVar4 = (undefined4 *)FUN_00446880(this,&param_2,local_4,piVar2,this_00);
  *param_1 = *puVar4;
  *(undefined1 *)(param_1 + 1) = 1;
  return;
}

// ===== 0x446d60  HotspotMap::getOrInsert  (126 байт)  [high: Level_core_neighbor_ai.cpp:7432. L7432: Вставка через 0x446a60 и адрес смещения node+0x10 для 0x4475b0]
int __thiscall HotspotMap::getOrInsert(void *this,int *param_1)

{
  int iVar1;
  int *piVar2;
  undefined4 local_20;
  undefined4 local_1c;
  int *local_18;
  undefined4 local_14;
  undefined4 local_10;
  
  FUN_00410c60(&local_18,param_1);
  local_14 = local_20;
  local_10 = local_1c;
  piVar2 = (int *)FUN_00446a60(this,&local_20,(int *)&local_18);
  iVar1 = *piVar2;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  return iVar1 + 0x10;
}

// ===== 0x446de0  ActionMap::getOrInsert  (175 байт)  [high: Level_core_neighbor_ai.cpp:7455. L7455: Создаёт временную запись через 0x4446c0; 0x446b20 возвращает узел; 0x447630 пишет по node+0x10]
int __thiscall ActionMap::getOrInsert(void *this,int *param_1)

{
  int iVar1;
  int *piVar2;
  undefined4 local_70 [2];
  int local_68 [11];
  int local_3c;
  undefined1 local_38 [44];
  
  local_68[0] = 0;
  local_68[1] = 0;
  local_68[2] = 0;
  local_68[3] = 0;
  local_68[4] = 0;
  local_68[5] = 0;
  local_68[6] = 0;
  local_68[7] = 0;
  FUN_00410c60(&local_3c,param_1);
  local_4._0_1_ = 1;
  ActionRecord::copyConstruct(local_38,local_68);
  local_4._0_1_ = 2;
  piVar2 = (int *)FUN_00446b20(this,local_70,&local_3c);
  iVar1 = *piVar2;
  FUN_004410b0(&local_3c);
  ActionRecord::releaseFields(local_68);
  return iVar1 + 0x10;
}

// ===== 0x446e90  ContentMap::getOrInsert  (118 байт)  [high: Level_core_neighbor_ai.cpp:7485. L7485: Пара ключ и начальное количество 0; 0x446be0 возвращает узел для обновления в 0x447a00]
int __thiscall ContentMap::getOrInsert(void *this,int *param_1)

{
  int iVar1;
  int *piVar2;
  int *local_1c;
  undefined4 local_18;
  undefined4 local_14 [2];
  
  FUN_00410c60(&local_1c,param_1);
  local_18 = 0;
  piVar2 = (int *)FUN_00446be0(this,local_14,(int *)&local_1c);
  iVar1 = *piVar2;
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  return iVar1 + 0x10;
}

// ===== 0x446f10  SpeedMap::getOrInsert  (134 байт)  [high: Level_core_neighbor_ai.cpp:7505. L7505: Вставка через 0x446ca0 и адрес тройки node+0x10 для 0x447520]
int __thiscall SpeedMap::getOrInsert(void *this,int *param_1)

{
  int iVar1;
  int *piVar2;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  int *local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  
  FUN_00410c60(&local_1c,param_1);
  local_18 = local_28;
  local_14 = local_24;
  local_10 = local_20;
  piVar2 = (int *)FUN_00446ca0(this,&local_28,(int *)&local_1c);
  iVar1 = *piVar2;
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  return iVar1 + 0x10;
}

// ===== 0x446fa0  create_JobQueue  (138 байт)  [high: Level_core_neighbor_ai.cpp:7531. L7531: Создаёт объект 0x14 байт с заголовком списка +8 и размером +0x0c для поля +0x18 в 0x448320]
undefined4 * __fastcall create_JobQueue(undefined4 *param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  puVar1 = operator_new(0x14);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    *puVar1 = &PTR_LAB_004e6e78;
    uVar2 = FUN_00441090();
    puVar1[2] = uVar2;
    puVar1[3] = 0;
    *puVar1 = &PTR_FUN_004e187c;
    puVar1[4] = 0;
  }
  *param_1 = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x447030  FUN_00447030  (37 байт)
void __fastcall FUN_00447030(void *param_1)

{
  *(int *)((int)param_1 + 0x10) = *(int *)((int)param_1 + 0x10) + -1;
  if ((*(int *)((int)param_1 + 0x10) == 0) && (param_1 != (void *)0x0)) {
    FUN_00447060((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x447060  FUN_00447060  (61 байт)
void __fastcall FUN_00447060(int param_1)

{
  int *piVar1;
  int *piVar2;
  int local_4;
  
  piVar1 = *(int **)(param_1 + 8);
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*piVar1;
  }
  local_4 = param_1;
  FUN_00441890((void *)(param_1 + 4),&local_4,piVar2,piVar1);
  _free(*(void **)(param_1 + 8));
  *(undefined4 *)(param_1 + 8) = 0;
  *(undefined4 *)(param_1 + 0xc) = 0;
  return;
}

// ===== 0x4470a0  RoomPath::insertByCost  (95 байт)  [high: Level_core_neighbor_ai.cpp:7592. L7592: Сравнивает стоимость +4 по возрастанию; при равенстве помещает новый узел раньше и запоминает итератор в +0x14]
void __thiscall RoomPath::insertByCost(void *this,int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  
  iVar2 = param_1;
  puVar1 = *(undefined4 **)((int)this + 4);
  if (puVar1 == (undefined4 *)0x0) {
    puVar4 = (undefined4 *)0x0;
  }
  else {
    puVar4 = (undefined4 *)*puVar1;
  }
  if (puVar4 != puVar1) {
    do {
      if (*(uint *)(param_1 + 4) <= *(uint *)(puVar4[2] + 4)) break;
      puVar4 = (undefined4 *)*puVar4;
    } while (puVar4 != puVar1);
  }
  iVar3 = FUN_004452a0(puVar4,puVar4[1],&param_1);
  FUN_00446230(this,1);
  puVar4[1] = iVar3;
  **(int **)(iVar3 + 4) = iVar3;
  *(undefined4 *)(iVar2 + 0x14) = puVar4[1];
  return;
}

// ===== 0x447100  RoomPath::reconstruct  (154 байт)  [high: Level_core_neighbor_ai.cpp:7623. L7623: По цепочке предков до null добавляет имена комнат в начало пути; ветка успеха 0x448060]
void RoomPath::reconstruct(void *param_1,int *param_2)

{
  int *piVar1;
  void **ppvVar2;
  int *piVar3;
  undefined4 *puVar4;
  int iVar5;
  
  ppvVar2 = &local_c;
  piVar1 = param_2;
  while (ExceptionList = ppvVar2, piVar1 != (int *)0x0) {
    piVar3 = FUN_00418130((void *)piVar1[4],(int *)&param_2);
    iVar5 = 0;
    if (*(int **)((int)param_1 + 4) != (int *)0x0) {
      iVar5 = **(int **)((int)param_1 + 4);
    }
    puVar4 = FUN_00445100(iVar5,*(undefined4 *)(iVar5 + 4),piVar3);
    FUN_00446230(param_1,1);
    *(undefined4 **)(iVar5 + 4) = puVar4;
    *(undefined4 **)puVar4[1] = puVar4;
    if (param_2 != (int *)0x0) {
      (**(code **)(*param_2 + 4))();
    }
    piVar1 = (int *)*piVar1;
    param_2 = (int *)0x0;
    ppvVar2 = ExceptionList;
  }
  return;
}

// ===== 0x4471a0  RoomPath::expandNeighbors  (876 байт)  [high: Level_core_neighbor_ai.cpp:7655. L7655: Обходит связи 0x44c060; обе двери требуют 0x20; манхэттенское расстояние до двери плюс стоимость перехода]
void __thiscall RoomPath::expandNeighbors(void *this,int param_1)

{
  int *piVar1;
  uint uVar2;
  uint uVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  int *piStack_3c;
  int *piStack_38;
  int *piStack_34;
  int *local_30;
  int *piStack_2c;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  int iStack_1c;
  undefined1 local_18 [4];
  int *local_14;
  int local_10;
  
  local_14 = (int *)FUN_00441090();
  local_10 = 0;
  Room::appendNeighborLinks(*(void **)(param_1 + 0x10),local_18);
  do {
    if (local_10 == 0) {
      if (local_14 == (int *)0x0) {
        piVar4 = (int *)0x0;
      }
      else {
        piVar4 = (int *)*local_14;
      }
      FUN_00441890(local_18,&param_1,piVar4,local_14);
      _free(local_14);
      return;
    }
    if (local_14 == (int *)0x0) {
      iVar6 = 0;
    }
    else {
      iVar6 = *local_14;
    }
    piVar4 = *(int **)(iVar6 + 8);
    local_30 = piVar4;
    if (piVar4 != (int *)0x0) {
      (**(code **)*piVar4)();
    }
    local_4._0_1_ = 1;
    if ((local_14 != (int *)0x0) && (piVar1 = (int *)*local_14, piVar1 != local_14)) {
      *(int *)piVar1[1] = *piVar1;
      *(int *)(*piVar1 + 4) = piVar1[1];
      if ((int *)piVar1[2] != (int *)0x0) {
        (**(code **)(*(int *)piVar1[2] + 4))();
      }
      piVar1[2] = 0;
      _free(piVar1);
      local_10 = local_10 + -1;
    }
    piStack_2c = (int *)&stack0xffffffb0;
    Level::findRoom(*(void **)((int)this + 0x18),(int *)&piStack_3c,(undefined4 *)piVar4[1]);
    piStack_2c = (int *)&stack0xffffffb0;
    local_4._0_1_ = 2;
    Level::findGLObject(*(void **)((int)this + 0x18),&piStack_34,(undefined4 *)piVar4[2]);
    piStack_2c = (int *)&stack0xffffffb0;
    local_4._0_1_ = 3;
    Level::findGLObject(*(void **)((int)this + 0x18),&piStack_38,(undefined4 *)piVar4[3]);
    uVar2 = FUN_0043c2b0(piStack_34,0x20);
    if ((uVar2 != 0) && (uVar2 = FUN_0043c2b0(piStack_38,0x20), uVar2 != 0)) {
      piStack_2c = (int *)&stack0xffffffb0;
      GLObject::getHotspotPosition(piStack_34,&iStack_20,*(undefined4 **)((int)this + 0x2c));
      piStack_2c = (int *)&stack0xffffffb0;
      GLObject::getHotspotPosition(piStack_38,&iStack_28,*(undefined4 **)((int)this + 0x2c));
      uVar2 = *(int *)(param_1 + 0xc) - iStack_1c;
      uVar7 = (int)uVar2 >> 0x1f;
      uVar3 = *(int *)(param_1 + 8) - iStack_20;
      uVar8 = (int)uVar3 >> 0x1f;
      iVar6 = ((uVar2 ^ uVar7) - uVar7) + ((uVar3 ^ uVar8) - uVar8) + piVar4[4];
      if ((*(char *)((int)this + 0x24) == '\0') && (piStack_3c == *(int **)((int)this + 0x28))) {
        uVar2 = iStack_24 - *(int *)((int)this + 0x20);
        uVar7 = (int)uVar2 >> 0x1f;
        uVar3 = iStack_28 - *(int *)((int)this + 0x1c);
        uVar8 = (int)uVar3 >> 0x1f;
        iVar6 = ((uVar3 ^ uVar8) - uVar8) + iVar6 + ((uVar2 ^ uVar7) - uVar7);
      }
      if (*(undefined4 **)((int)this + 0x10) == (undefined4 *)0x0) {
        piVar4 = (int *)0x0;
      }
      else {
        piVar4 = (int *)**(undefined4 **)((int)this + 0x10);
      }
      if (piVar4 != *(int **)((int)this + 0x10)) {
        do {
          if (*(int **)(piVar4[2] + 0x10) == piStack_3c) {
            piVar1 = (int *)piVar4[2];
            if (piVar1 != (int *)0x0) {
              piVar4 = local_30;
              if ((uint)(*(int *)(param_1 + 4) + iVar6) < (uint)piVar1[1]) {
                piVar1[1] = iVar6;
                *piVar1 = param_1;
                piVar1[2] = iStack_28;
                piVar1[3] = iStack_24;
                piVar4 = (int *)piVar1[5];
                if (piVar4 != *(int **)((int)this + 4)) {
                  *(int *)piVar4[1] = *piVar4;
                  *(int *)(*piVar4 + 4) = piVar4[1];
                  _free(piVar4);
                  *(int *)((int)this + 8) = *(int *)((int)this + 8) + -1;
                  piVar1[5] = *(int *)((int)this + 4);
                }
                RoomPath::insertByCost(this,(int)piVar1);
                piVar4 = local_30;
              }
              goto LAB_004473eb;
            }
            break;
          }
          piVar4 = (int *)*piVar4;
        } while (piVar4 != (int *)*(int *)((int)this + 0x10));
      }
      piStack_2c = (int *)&stack0xffffffac;
      piStack_2c = RoomPath::makeNode(this,param_1,&iStack_28,piStack_3c,iVar6);
      RoomPath::insertByCost(this,(int)piStack_2c);
      iVar6 = *(int *)((int)this + 0x10);
      iVar5 = FUN_004452a0(iVar6,*(undefined4 *)(iVar6 + 4),&piStack_2c);
      FUN_00446230((void *)((int)this + 0xc),1);
      *(int *)(iVar6 + 4) = iVar5;
      **(int **)(iVar5 + 4) = iVar5;
      piVar4 = local_30;
    }
LAB_004473eb:
    local_4._0_1_ = 3;
    if (piStack_38 != (int *)0x0) {
      (**(code **)(*piStack_38 + 4))();
    }
    piStack_38 = (int *)0x0;
    local_4._0_1_ = 2;
    if (piStack_34 != (int *)0x0) {
      (**(code **)(*piStack_34 + 4))();
    }
    piStack_34 = (int *)0x0;
    local_4._0_1_ = 1;
    if (piStack_3c != (int *)0x0) {
      (**(code **)(*piStack_3c + 4))();
    }
    piStack_3c = (int *)0x0;
    (**(code **)(*piVar4 + 4))();
  } while( true );
}

// ===== 0x447520  Actor::setAnimationSpeed  (130 байт)  [high: Level_core_neighbor_ai.cpp:7808. L7808: Записывает тройку speed/start/noise в +0x64 по анимации; 0x43ee80 и ScriptActors.h:902]
void __thiscall
Actor::setAnimationSpeed(void *this,undefined4 *param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined4 *puVar5;
  
  uVar3 = param_4;
  uVar2 = param_3;
  piVar1 = param_2;
  param_2 = (int *)&stack0xffffffe0;
  piVar4 = FUN_00410b70(&param_2,param_1);
  local_4._0_1_ = 1;
  puVar5 = (undefined4 *)SpeedMap::getOrInsert((void *)((int)this + 100),piVar4);
  *puVar5 = piVar1;
  puVar5[1] = uVar2;
  puVar5[2] = uVar3;
  if (param_2 != (int *)0x0) {
    (**(code **)(*param_2 + 4))();
  }
  return;
}

// ===== 0x4475b0  GLObject::setHotspotOffset  (119 байт)  [high: Level_core_neighbor_ai.cpp:7835. L7835: Пишет относительную пару координат по ключу в +0x40; 0x43ed70 и ScriptActors.h:634]
void __thiscall GLObject::setHotspotOffset(void *this,undefined4 *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  int *piVar2;
  undefined4 *puVar3;
  int *local_10;
  
  local_10 = (int *)&stack0xffffffe8;
  piVar2 = FUN_00410b70(&local_10,param_1);
  local_4._0_1_ = 1;
  puVar3 = (undefined4 *)HotspotMap::getOrInsert((void *)((int)this + 0x40),piVar2);
  uVar1 = param_2[1];
  *puVar3 = *param_2;
  puVar3[1] = uVar1;
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  return;
}

// ===== 0x447630  GLObject::setAction  (243 байт)  [high: Level_core_neighbor_ai.cpp:7857. L7857: Создаёт ключ имени и актёра при наличии; в +0x4c получает запись 0x446de0 и присваивает её 0x444b90]
void __thiscall GLObject::setAction(void *this,int *param_1)

{
  int *piVar1;
  int *piVar2;
  void *this_00;
  int *piVar3;
  
  piVar3 = param_1;
  piVar1 = param_1 + 1;
  local_4._0_1_ = 0;
  local_4._1_3_ = 0;
  if ((int *)*piVar1 == (int *)0x0) {
    if ((undefined4 *)*param_1 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*param_1)();
    }
    piVar1 = (int *)*piVar3;
  }
  else {
    piVar2 = (int *)*param_1;
    param_1 = (int *)&stack0xffffffd8;
    piVar1 = ActionRecord::makeActorKey(&param_1,piVar2,(int *)*piVar1);
    local_4._0_1_ = 1;
    if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar1)();
    }
    piVar1 = (int *)*piVar1;
    local_4._0_1_ = 0;
    if (param_1 != (int *)0x0) {
      (**(code **)(*param_1 + 4))();
    }
  }
  param_1 = (int *)&stack0xffffffd4;
  piVar2 = FUN_00410b70(&param_1,piVar1);
  local_4._0_1_ = 2;
  this_00 = (void *)ActionMap::getOrInsert((void *)((int)this + 0x4c),piVar2);
  ActionRecord::assign(this_00,piVar3);
  if (param_1 != (int *)0x0) {
    (**(code **)(*param_1 + 4))();
  }
  param_1 = (int *)0x0;
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x447730  Actor::interruptJobs  (705 байт)  [high: Level_core_neighbor_ai.cpp:7905. L7905: Проверяет барьер приоритета; собирает результаты слота +0x0c и необязательную замену; возвращает через 0x444d30]
void __thiscall Actor::interruptJobs(void *this,undefined4 param_1,int *param_2,int *param_3)

{
  undefined4 *puVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int *local_28;
  int *local_24;
  int *piStack_20;
  undefined1 *local_1c;
  undefined1 local_18 [4];
  int *local_14;
  int local_10;
  
  iVar5 = *(int *)((int)this + 0x18);
  if (*(undefined4 **)(iVar5 + 8) == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1 = (undefined4 *)**(undefined4 **)(iVar5 + 8);
  }
  while (((puVar1 != *(undefined4 **)(iVar5 + 8) && ((int)param_3 <= *(int *)(puVar1[2] + 8))) &&
         (*(char *)(puVar1[2] + 4) != '\0'))) {
    puVar1 = (undefined4 *)*puVar1;
  }
  if (((puVar1 == *(undefined4 **)(iVar5 + 8)) || (param_3 == (int *)0x0)) ||
     (*(int *)(puVar1[2] + 8) < (int)param_3)) {
    piVar2 = (int *)FUN_00441090();
    local_10 = 0;
    local_4._0_1_ = 2;
    local_14 = piVar2;
    FUN_00478eb0(*(void **)((int)this + 0x18),(int *)&local_28);
    local_4._0_1_ = 3;
    while ((local_28 != (int *)0x0 && ((param_3 == (int *)0x0 || ((int)param_3 <= local_28[2]))))) {
      local_1c = &stack0xffffffc0;
      (**(code **)(*local_28 + 0xc))();
      local_4._0_1_ = 4;
      if (local_24 != (int *)0x0) {
        if (piVar2 == (int *)0x0) {
          iVar5 = 0;
        }
        else {
          iVar5 = *piVar2;
        }
        puVar1 = FUN_00445100(iVar5,*(undefined4 *)(iVar5 + 4),(int *)&local_24);
        FUN_00446230(local_18,1);
        *(undefined4 **)(iVar5 + 4) = puVar1;
        *(undefined4 **)puVar1[1] = puVar1;
        piVar2 = local_14;
      }
      FUN_00478f50(*(int *)((int)this + 0x18));
      piVar3 = FUN_00478eb0(*(void **)((int)this + 0x18),(int *)&piStack_20);
      if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar3)();
      }
      if (local_28 != (int *)0x0) {
        (**(code **)(*local_28 + 4))();
      }
      local_28 = (int *)*piVar3;
      local_4._0_1_ = 4;
      if (piStack_20 != (int *)0x0) {
        (**(code **)(*piStack_20 + 4))();
      }
      piStack_20 = (int *)0x0;
      local_4._0_1_ = 3;
      if (local_24 != (int *)0x0) {
        (**(code **)(*local_24 + 4))();
      }
      local_24 = (int *)0x0;
    }
    iVar5 = local_10;
    if (param_2 != (int *)0x0) {
      param_3 = param_2;
      (**(code **)*param_2)();
      local_4._0_1_ = 6;
      iVar5 = 0;
      if (piVar2 != (int *)0x0) {
        iVar5 = *piVar2;
      }
      puVar1 = FUN_00445100(iVar5,*(undefined4 *)(iVar5 + 4),(int *)&param_3);
      FUN_00446230(local_18,1);
      *(undefined4 **)(iVar5 + 4) = puVar1;
      *(undefined4 **)puVar1[1] = puVar1;
      local_4._0_1_ = 3;
      (**(code **)(*param_2 + 4))();
      iVar5 = local_10;
      piVar2 = local_14;
    }
    while (iVar5 != 0) {
      if (piVar2 == (int *)0x0) {
        iVar4 = 0;
      }
      else {
        iVar4 = *piVar2;
      }
      param_3 = (int *)&stack0xffffffbc;
      Actor::queueJob(this,*(int **)(iVar4 + 8),param_1,'\0');
      if ((piVar2 != (int *)0x0) && (piVar3 = (int *)*piVar2, piVar3 != piVar2)) {
        *(int *)piVar3[1] = *piVar3;
        *(int *)(*piVar3 + 4) = piVar3[1];
        if ((int *)piVar3[2] != (int *)0x0) {
          (**(code **)(*(int *)piVar3[2] + 4))();
        }
        piVar3[2] = 0;
        _free(piVar3);
        iVar5 = iVar5 + -1;
        local_10 = iVar5;
      }
    }
    local_4._0_1_ = 2;
    if (local_28 != (int *)0x0) {
      (**(code **)(*local_28 + 4))();
    }
    piVar3 = (int *)0x0;
    local_28 = (int *)0x0;
    if (piVar2 != (int *)0x0) {
      piVar3 = (int *)*piVar2;
    }
    FUN_00441890(local_18,&param_3,piVar3,piVar2);
    _free(local_14);
  }
  return;
}

// ===== 0x447a00  GLObject::addContent  (258 байт)  [high: Level_core_neighbor_ai.cpp:8032. L8032: Для неотрицательной дельты 0x437ac0 создаёт ключ в +0x58 или прибавляет к имеющемуся количеству]
void __thiscall GLObject::addContent(void *this,undefined4 *param_1,int param_2)

{
  bool bVar1;
  int *piVar2;
  int **ppiVar3;
  int *local_18;
  int *local_14;
  int *local_10;
  
  local_10 = (int *)&stack0xffffffd4;
  piVar2 = FUN_00410b70(&local_18,param_1);
  local_14 = StringWordMap::lowerBound((void *)((int)this + 0x58),piVar2);
  if (local_14 != *(int **)((int)this + 0x5c)) {
    local_10 = (int *)&stack0xffffffd0;
    bVar1 = FUN_004137e0((undefined4 *)*piVar2,(undefined4 *)local_14[3]);
    if (!bVar1) {
      ppiVar3 = &local_14;
      goto LAB_00447a89;
    }
  }
  local_10 = *(int **)((int)this + 0x5c);
  ppiVar3 = &local_10;
LAB_00447a89:
  piVar2 = *ppiVar3;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  local_18 = (int *)0x0;
  if (piVar2 == *(int **)((int)this + 0x5c)) {
    local_10 = (int *)&stack0xffffffd4;
    piVar2 = FUN_00410b70(&local_10,param_1);
    local_4._0_1_ = 2;
    piVar2 = (int *)ContentMap::getOrInsert((void *)((int)this + 0x58),piVar2);
    *piVar2 = param_2;
    if (local_10 != (int *)0x0) {
      (**(code **)(*local_10 + 4))();
    }
  }
  else {
    piVar2[4] = piVar2[4] + param_2;
  }
  return;
}

// ===== 0x447b10  GLObject::appendPositiveContentNames  (95 байт)  [high: Level_core_neighbor_ai.cpp:8078. L8078: Обходит карту +0x58 и добавляет имена из node+0x0c только если количество положительно; используется 0x442a60]
void __thiscall GLObject::appendPositiveContentNames(void *this,void *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  int local_4;
  
  local_4 = **(int **)((int)this + 0x5c);
  if ((int *)local_4 != *(int **)((int)this + 0x5c)) {
    do {
      if (0 < *(int *)(local_4 + 0x10)) {
        iVar1 = *(int *)((int)param_1 + 4);
        puVar2 = FUN_00445100(iVar1,*(undefined4 *)(iVar1 + 4),(int *)(local_4 + 0xc));
        FUN_00446230(param_1,1);
        *(undefined4 **)(iVar1 + 4) = puVar2;
        *(undefined4 **)puVar2[1] = puVar2;
      }
      FUN_00435860(&local_4);
    } while (local_4 != *(int *)((int)this + 0x5c));
  }
  return;
}

// ===== 0x447b70  Actor::onBehavior  (529 байт)  [medium: сравнивает "startle_woody"]
undefined4 __thiscall Actor::onBehavior(void *this,void *param_1,undefined4 *param_2,undefined4 *param_3)

{
  int iVar1;
  int iVar2;
  bool bVar3;
  undefined3 extraout_var;
  int *piVar4;
  undefined4 *puVar5;
  undefined3 extraout_var_00;
  uint uVar6;
  int *piVar7;
  int *local_28;
  undefined4 *puStack_24;
  int *local_20;
  int *local_1c [2];
  undefined1 *apuStack_14 [2];
  
  puVar5 = *(undefined4 **)((int)this + 0x30);
  if (puVar5 == (undefined4 *)0x0) {
    local_1c[0] = (int *)&stack0xffffffc0;
    bVar3 = wstring_equals(*(undefined4 **)((int)this + 0x3c),STR_inv);
    puVar5 = (undefined4 *)CONCAT31(extraout_var,bVar3);
    if ((!bVar3) && (*(int *)((int)this + 0x1c) != 0)) {
      local_1c[0] = (int *)&stack0xffffffc4;
      local_4._0_1_ = 3;
      piVar4 = FUN_00418130(param_1,(int *)&local_20);
      local_4._0_1_ = 5;
      puVar5 = Level::findGLObject((void *)*piVar4,&local_28,param_3);
      local_4._0_1_ = 7;
      if (local_20 != (int *)0x0) {
        puVar5 = (undefined4 *)(**(code **)(*local_20 + 4))();
      }
      local_20 = (int *)0x0;
      if (local_28 != (int *)0x0) {
        local_1c[0] = (int *)&stack0xffffffc0;
        bVar3 = wstring_equals(STR_startle_woody,param_2);
        puVar5 = (undefined4 *)CONCAT31(extraout_var_00,bVar3);
        if (bVar3) {
          piVar4 = GLObject::getRoom(local_28,(int *)local_1c);
          iVar2 = *piVar4;
          iVar1 = *(int *)((int)this + 0x1c);
          puVar5 = (undefined4 *)FUN_0044bb80((int *)local_1c);
          if (iVar2 == iVar1) {
            local_1c[0] = (int *)&stack0xffffffc0;
            uVar6 = Actor::canInterruptJobs(this,param_1,1);
            if ((char)uVar6 == '\0') {
              uVar6 = FUN_0044bb80((int *)&local_28);
              return uVar6 & 0xffffff00;
            }
            puStack_24 = (undefined4 *)0x0;
            local_4._0_1_ = 8;
            piVar4 = (int *)GLObject::getPosition(local_28,apuStack_14);
            piVar7 = (int *)GLObject::getPosition(this,local_1c);
            if (*piVar4 < *piVar7) {
              piVar4 = &STR_fear3;
            }
            else {
              piVar4 = &STR_fear1;
            }
            RefSlot::assignRetaining(&puStack_24,piVar4);
            apuStack_14[0] = &stack0xffffffb8;
            makeUseJob(local_1c,*(int **)((int)this + 4),puStack_24);
            apuStack_14[0] = &stack0xffffffbc;
            local_4._0_1_ = 9;
            Actor::interruptJobs(this,param_1,local_1c[0],(int *)0x1);
            local_4._0_1_ = 8;
            FUN_0044bb80((int *)local_1c);
            local_4._0_1_ = 7;
            puVar5 = (undefined4 *)FUN_0044bb80((int *)&puStack_24);
          }
        }
      }
      if (local_28 != (int *)0x0) {
        puVar5 = (undefined4 *)(**(code **)(*local_28 + 4))();
      }
    }
  }
  return CONCAT31((int3)((uint)puVar5 >> 8),1);
}

// ===== 0x447d90  Actor::dispatchJobTrigger  (708 байт)  [high: Level_core_neighbor_ai.cpp:8184. L8184: Проверяет accepts +0x14 до первого совпадения; при разрешённом прерывании вызывает trigger +0x10; ScriptActors.h:35]
bool __thiscall
Actor::dispatchJobTrigger(void *this,int param_1,undefined4 param_2,undefined4 param_3,int *param_4)

{
  int iVar1;
  bool bVar2;
  bool bVar3;
  char cVar4;
  int *piVar5;
  int *piVar6;
  undefined4 *puVar7;
  int *piVar8;
  int iVar9;
  int local_54;
  void *local_50;
  int *piStack_2c;
  int *piStack_28;
  int *local_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined1 auStack_18 [4];
  int *piStack_14;
  int iStack_10;
  
  puVar7 = *(undefined4 **)(*(int *)((int)this + 0x18) + 8);
  bVar2 = false;
  bVar3 = true;
  piVar8 = (int *)0x0;
  if (puVar7 != (undefined4 *)0x0) {
    piVar8 = (int *)*puVar7;
  }
  if (piVar8 != *(int **)(*(int *)((int)this + 0x18) + 8)) {
    do {
      local_24 = &local_54;
      local_54 = param_1;
      local_50 = this;
      cVar4 = (**(code **)(*(int *)piVar8[2] + 0x14))();
      if (cVar4 != '\0') {
        bVar2 = true;
        if (bVar3) {
          piVar5 = (int *)FUN_00441090();
          iStack_10 = 0;
          piStack_14 = piVar5;
          while( true ) {
            piVar6 = FUN_00478eb0(*(void **)((int)this + 0x18),(int *)&piStack_28);
            iVar9 = piVar8[2];
            iVar1 = *piVar6;
            if (piStack_28 != (int *)0x0) {
              (**(code **)(*piStack_28 + 4))();
            }
            piStack_28 = (int *)0x0;
            if (iVar1 == iVar9) break;
            puStack_20 = &stack0xffffffbc;
            puStack_1c = &stack0xffffffb8;
            local_4._0_1_ = 5;
            local_50 = (void *)0x447ed2;
            piVar6 = FUN_00478eb0(*(void **)((int)this + 0x18),(int *)&local_24);
            local_4._0_1_ = 7;
            local_50 = (void *)0x447ee3;
            (**(code **)(*(int *)*piVar6 + 0xc))();
            if (local_24 != (int *)0x0) {
              (**(code **)(*local_24 + 4))();
            }
            local_24 = (int *)0x0;
            FUN_00478f50(*(int *)((int)this + 0x18));
            if (piStack_2c != (int *)0x0) {
              iVar9 = 0;
              if (piVar5 != (int *)0x0) {
                iVar9 = *piVar5;
              }
              local_50 = (void *)0x447f27;
              puVar7 = FUN_00445100(iVar9,*(undefined4 *)(iVar9 + 4),(int *)&piStack_2c);
              FUN_00446230(auStack_18,1);
              *(undefined4 **)(iVar9 + 4) = puVar7;
              *(undefined4 **)puVar7[1] = puVar7;
              piVar5 = piStack_14;
            }
            if (piStack_2c != (int *)0x0) {
              (**(code **)(*piStack_2c + 4))();
            }
            piStack_2c = (int *)0x0;
          }
          param_4 = &local_54;
          local_54 = param_1;
          local_50 = this;
          (**(code **)(*(int *)piVar8[2] + 0x10))();
          while (iStack_10 != 0) {
            if (piVar5 == (int *)0x0) {
              iVar9 = 0;
            }
            else {
              iVar9 = *piVar5;
            }
            param_4 = (int *)&stack0xffffffb4;
            local_50 = (void *)0x447fd9;
            Actor::queueJob(this,*(int **)(iVar9 + 8),param_1,'\0');
            if ((piVar5 != (int *)0x0) && (piVar8 = (int *)*piVar5, piVar8 != piVar5)) {
              *(int *)piVar8[1] = *piVar8;
              *(int *)(*piVar8 + 4) = piVar8[1];
              if ((int *)piVar8[2] != (int *)0x0) {
                (**(code **)(*(int *)piVar8[2] + 4))();
              }
              piVar8[2] = 0;
              _free(piVar8);
              iStack_10 = iStack_10 + -1;
            }
          }
          local_4._1_3_ = (undefined3)((uint)local_4 >> 8);
          if (piVar5 == (int *)0x0) {
            piVar8 = (int *)0x0;
          }
          else {
            piVar8 = (int *)*piVar5;
          }
          local_50 = (void *)0x448040;
          FUN_00441890(auStack_18,&param_4,piVar8,piVar5);
          _free(piStack_14);
          return true;
        }
        break;
      }
      if (*(char *)(piVar8[2] + 4) == '\0') {
        bVar3 = false;
      }
      piVar8 = (int *)*piVar8;
    } while (piVar8 != (int *)*(int *)(*(int *)((int)this + 0x18) + 8));
  }
  return !bVar2;
}

// ===== 0x448060  RoomPath::search  (274 байт)  [high: Level_core_neighbor_ai.cpp:8315. L8315: Извлекает первый узел 0x4470a0; совпадение комнаты ведёт в 0x447100; иначе 0x4471a0; в конце 0x4455c0]
undefined1 __thiscall RoomPath::search(void *this,void *param_1,int *param_2,undefined4 *param_3)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int *_Memory;
  int iVar4;
  undefined1 local_11;
  
  local_11 = 0;
  param_2 = RoomPath::makeNode(this,0,param_2,param_3,0);
  RoomPath::insertByCost(this,(int)param_2);
  iVar4 = *(int *)((int)this + 0x10);
  iVar3 = FUN_004452a0(iVar4,*(undefined4 *)(iVar4 + 4),&param_2);
  FUN_00446230((void *)((int)this + 0xc),1);
  *(int *)(iVar4 + 4) = iVar3;
  **(int **)(iVar3 + 4) = iVar3;
  iVar4 = *(int *)((int)this + 8);
  do {
    if (iVar4 == 0) {
LAB_00448152:
      RoomPath::clearSearch((int)this);
      return local_11;
    }
    piVar1 = *(int **)((int)this + 4);
    if (piVar1 == (int *)0x0) {
      iVar4 = 0;
    }
    else {
      iVar4 = *piVar1;
    }
    piVar2 = *(int **)(iVar4 + 8);
    piVar2[5] = (int)piVar1;
    piVar1 = *(int **)((int)this + 4);
    if (piVar1 == (int *)0x0) {
      _Memory = (int *)0x0;
    }
    else {
      _Memory = (int *)*piVar1;
    }
    if (_Memory != piVar1) {
      *(int *)_Memory[1] = *_Memory;
      *(int *)(*_Memory + 4) = _Memory[1];
      _free(_Memory);
      *(int *)((int)this + 8) = *(int *)((int)this + 8) + -1;
    }
    if (piVar2[4] == *(int *)((int)this + 0x28)) {
      RoomPath::reconstruct(param_1,piVar2);
      local_11 = 1;
      goto LAB_00448152;
    }
    RoomPath::expandNeighbors(this,(int)piVar2);
    iVar4 = *(int *)((int)this + 8);
  } while( true );
}

// ===== 0x448180  Actor::routeBehavior  (237 байт)  [high: Level_core_neighbor_ai.cpp:8373. L8373: При паузе +0x78 возвращает успех; для Woody 0x447b70 иначе 0x447d90; SecondNeighbor.cpp:93]
uint __thiscall
Actor::routeBehavior(void *this,void *param_1,undefined4 *param_2,undefined4 *param_3,int *param_4)

{
  bool bVar1;
  uint uVar2;
  undefined3 extraout_var;
  
  if (*(char *)((int)this + 0x78) != '\0') {
    return CONCAT31((int3)((uint)ExceptionList >> 8),1);
  }
  bVar1 = wstring_equals(*(undefined4 **)((int)this + 4),STR_woody);
  if (bVar1) {
    uVar2 = Actor::onBehavior(this,param_1,param_2,param_3);
    return uVar2;
  }
  bVar1 = Actor::dispatchJobTrigger(this,(int)param_1,param_2,param_3,param_4);
  return CONCAT31(extraout_var,bVar1);
}

// ===== 0x448270  RoomPath::searchFromRoom  (163 байт)  [high: Level_core_neighbor_ai.cpp:8394. L8394: Задаёт цель +0x28 и имя актёра +0x2c; устанавливает +0x24 и запускает 0x448060 с нулевой стартовой точкой]
void __thiscall
RoomPath::searchFromRoom(void *this,void *param_1,undefined4 *param_2,undefined4 *param_3,undefined4 *param_4)

{
  int aiStack_14 [2];
  
  if (param_4 != (undefined4 *)0x0) {
    (**(code **)*param_4)();
  }
  if (*(int **)((int)this + 0x28) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x28) + 4))();
  }
  *(undefined4 **)((int)this + 0x28) = param_4;
  *(undefined1 *)((int)this + 0x24) = 1;
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
  }
  if (*(int **)((int)this + 0x2c) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x2c) + 4))();
  }
  *(undefined4 **)((int)this + 0x2c) = param_2;
  aiStack_14[0] = 0;
  aiStack_14[1] = 0;
  RoomPath::search(this,param_1,aiStack_14,param_3);
  return;
}

// ===== 0x448320  GLObject::init  (430 байт)  [high: Level_core_neighbor_ai.cpp:8422. L8422: Конструирует карты горячих точек действий содержимого и скоростей; очередь +0x18; обнуляет паузу +0x78; вызов 0x4434a0]
undefined4 * __thiscall GLObject::init(void *this,undefined4 *param_1,undefined4 param_2)

{
  int iVar1;
  int *piVar2;
  int *local_14;
  void *local_10;
  
  local_14 = (int *)&stack0xffffffdc;
  local_10 = this;
  FUN_0043c3b0(this,param_1);
  *(undefined ***)this = &PTR_LAB_004e1884;
  *(undefined4 *)((int)this + 0x18) = 0;
  *(undefined4 *)((int)this + 0x1c) = 0;
  *(undefined4 *)((int)this + 0x20) = 0;
  *(undefined4 *)((int)this + 0x24) = 0;
  *(undefined4 *)((int)this + 0x30) = 0;
  *(undefined4 *)((int)this + 0x34) = 0;
  *(undefined4 *)((int)this + 0x3c) = 0;
  local_4._0_1_ = 8;
  *(undefined1 *)((int)this + 0x40) = param_1._0_1_;
  iVar1 = HotspotMap::allocateNode();
  *(int *)((int)this + 0x44) = iVar1;
  *(undefined1 *)(iVar1 + 0x19) = 1;
  *(int *)(*(int *)((int)this + 0x44) + 4) = *(int *)((int)this + 0x44);
  *(undefined4 *)*(undefined4 *)((int)this + 0x44) = *(undefined4 *)((int)this + 0x44);
  *(int *)(*(int *)((int)this + 0x44) + 8) = *(int *)((int)this + 0x44);
  *(undefined4 *)((int)this + 0x48) = 0;
  local_4._0_1_ = 9;
  *(undefined1 *)((int)this + 0x4c) = param_1._0_1_;
  iVar1 = ActionMap::allocateNode();
  *(int *)((int)this + 0x50) = iVar1;
  *(undefined1 *)(iVar1 + 0x3d) = 1;
  *(int *)(*(int *)((int)this + 0x50) + 4) = *(int *)((int)this + 0x50);
  *(undefined4 *)*(undefined4 *)((int)this + 0x50) = *(undefined4 *)((int)this + 0x50);
  *(int *)(*(int *)((int)this + 0x50) + 8) = *(int *)((int)this + 0x50);
  *(undefined4 *)((int)this + 0x54) = 0;
  *(undefined1 *)((int)this + 0x58) = param_1._0_1_;
  local_4._0_1_ = 10;
  iVar1 = TreeNode::allocate24();
  *(int *)((int)this + 0x5c) = iVar1;
  *(undefined1 *)(iVar1 + 0x15) = 1;
  *(int *)(*(int *)((int)this + 0x5c) + 4) = *(int *)((int)this + 0x5c);
  *(undefined4 *)*(undefined4 *)((int)this + 0x5c) = *(undefined4 *)((int)this + 0x5c);
  *(int *)(*(int *)((int)this + 0x5c) + 8) = *(int *)((int)this + 0x5c);
  *(undefined4 *)((int)this + 0x60) = 0;
  local_4._0_1_ = 0xb;
  *(undefined1 *)((int)this + 100) = param_1._0_1_;
  iVar1 = SpeedMap::allocateNode();
  *(int *)((int)this + 0x68) = iVar1;
  *(undefined1 *)(iVar1 + 0x1d) = 1;
  *(int *)(*(int *)((int)this + 0x68) + 4) = *(int *)((int)this + 0x68);
  *(undefined4 *)*(undefined4 *)((int)this + 0x68) = *(undefined4 *)((int)this + 0x68);
  *(int *)(*(int *)((int)this + 0x68) + 8) = *(int *)((int)this + 0x68);
  *(undefined4 *)((int)this + 0x6c) = 0;
  local_4._0_1_ = 0xc;
  if (*(int **)((int)this + 0x3c) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x3c) + 4))();
  }
  *(undefined4 *)((int)this + 0x3c) = 0;
  piVar2 = create_JobQueue(&local_14);
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if (*(int **)((int)this + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x18) + 4))();
  }
  *(int *)((int)this + 0x18) = *piVar2;
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  *(undefined4 *)((int)this + 0x2c) = 0;
  *(undefined4 *)((int)this + 0x28) = 0;
  *(undefined1 *)((int)this + 0x78) = 0;
  if (*(int **)((int)this + 0x20) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x20) + 4))();
  }
  *(undefined4 *)((int)this + 0x20) = 0;
  if (*(int **)((int)this + 0x24) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x24) + 4))();
  }
  *(undefined4 *)((int)this + 0x24) = 0;
  *(undefined4 *)((int)this + 0x14) = param_2;
  *(undefined4 *)((int)this + 0x38) = 0;
  return this;
}

// ===== 0x4484d0  Actor::compareTransitionRoutes  (394 байт)  [high: Level_core_neighbor_ai.cpp:8510. L8510: При отсутствии текущей комнаты сравнивает длины двух путей 0x448270 из комнат +0x24 и +0x20]
bool __thiscall Actor::compareTransitionRoutes(void *this,void *param_1,undefined4 *param_2)

{
  int *piVar1;
  bool bVar2;
  int *local_5c;
  undefined1 *local_58;
  undefined1 local_54 [4];
  undefined4 local_50;
  uint local_4c;
  undefined1 local_48 [4];
  undefined4 local_44;
  uint local_40;
  undefined1 local_3c [48];
  
  if (*(int *)((int)this + 0x1c) != 0) {
    return true;
  }
  if (((*(int *)((int)this + 0x24) != 0) && (*(int *)((int)this + 0x20) != 0)) &&
     (param_2 != (undefined4 *)0x0)) {
    local_44 = FUN_00441090();
    local_40 = 0;
    local_4._0_1_ = 2;
    local_50 = FUN_00441090();
    local_4c = 0;
    local_4._0_1_ = 3;
    piVar1 = FUN_00418130(param_1,(int *)&local_5c);
    local_58 = &stack0xffffff94;
    local_4._0_1_ = 4;
    RoomPath::init(local_3c,(undefined4 *)*piVar1);
    local_4._0_1_ = 6;
    if (local_5c != (int *)0x0) {
      (**(code **)(*local_5c + 4))();
    }
    local_58 = &stack0xffffff8c;
    local_5c = (int *)0x0;
    RoomPath::searchFromRoom(local_3c,local_48,*(undefined4 **)((int)this + 4),
                 *(undefined4 **)((int)this + 0x24),param_2);
    local_58 = &stack0xffffff8c;
    RoomPath::searchFromRoom(local_3c,local_54,*(undefined4 **)((int)this + 4),
                 *(undefined4 **)((int)this + 0x20),param_2);
    bVar2 = local_40 < local_4c;
    local_4._0_1_ = 3;
    RoomPath::releaseMembers(local_3c);
    local_4._0_1_ = 2;
    FUN_004461f0(local_54);
    FUN_004461f0(local_48);
    return bVar2;
  }
  return false;
}

// ===== 0x448660  FUN_00448660  (84 байт)
void * __thiscall FUN_00448660(void *this,int *param_1,int *param_2)

{
  undefined4 *puVar1;
  
  FUN_00410c60(this,param_1);
  puVar1 = (undefined4 *)*param_2;
  *(undefined4 **)((int)this + 4) = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return this;
}

// ===== 0x4486c0  StringWordMap::lowerBound  (59 байт)  [high: Level_core_neighbor_ai.cpp:8578. L8578: Дерево с 4-байтовым значением и sentinel +0x15; используется для содержимого в 0x446020 и изображений в 0x44c0c0]
undefined4 * __thiscall StringWordMap::lowerBound(void *this,undefined4 *param_1)

{
  undefined4 *puVar1;
  char cVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  puVar4 = (undefined4 *)(*(undefined4 **)((int)this + 4))[1];
  cVar2 = *(char *)((int)puVar4 + 0x15);
  puVar1 = *(undefined4 **)((int)this + 4);
  while (cVar2 == '\0') {
    cVar2 = FUN_00410d00(puVar4 + 3,param_1);
    if (cVar2 == '\0') {
      puVar3 = (undefined4 *)*puVar4;
    }
    else {
      puVar3 = (undefined4 *)puVar4[2];
      puVar4 = puVar1;
    }
    puVar1 = puVar4;
    puVar4 = puVar3;
    cVar2 = *(char *)((int)puVar3 + 0x15);
  }
  return puVar1;
}

// ===== 0x448700  FUN_00448700  (83 байт)
void * __thiscall FUN_00448700(void *this,int *param_1)

{
  undefined4 *puVar1;
  
  FUN_00410c60(this,param_1);
  puVar1 = (undefined4 *)param_1[1];
  *(undefined4 **)((int)this + 4) = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return this;
}

// ===== 0x448760  FUN_00448760  (50 байт)
undefined4 * __cdecl FUN_00448760(undefined4 *param_1,int *param_2,int *param_3,int *param_4)

{
  FUN_0044c520(param_1,param_2,param_3,param_4);
  return param_1;
}

// ===== 0x4487a0  CombinationMap::findById  (110 байт)  [high: Level_core_neighbor_ai.cpp:8629. L8629: Целочисленный поиск в дереве +0x1c через 0x448950 с проверкой равенства индекса]
void __thiscall CombinationMap::findById(void *this,int *param_1,int *param_2)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  puVar1 = *(undefined4 **)((int)this + 4);
  puVar4 = puVar1;
  if (*(char *)((int)puVar1[1] + 0x15) == '\0') {
    puVar2 = (undefined4 *)puVar1[1];
    do {
      if ((int)puVar2[3] < *param_2) {
        puVar3 = (undefined4 *)puVar2[2];
      }
      else {
        puVar3 = (undefined4 *)*puVar2;
        puVar4 = puVar2;
      }
      puVar2 = puVar3;
    } while (*(char *)((int)puVar3 + 0x15) == '\0');
  }
  if ((puVar4 != puVar1) && ((int)puVar4[3] <= *param_2)) {
    *param_1 = (int)puVar4;
    return;
  }
  *param_1 = (int)puVar1;
  return;
}

// ===== 0x448810  FUN_00448810  (136 байт)
undefined4 *
FUN_00448810(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4,
            undefined1 param_5)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048d9f1;
  local_10 = ExceptionList;
  puVar2 = operator_new(0x18);
  local_8 = 1;
  if (puVar2 != (undefined4 *)0x0) {
    *puVar2 = param_1;
    puVar2[1] = param_2;
    puVar2[2] = param_3;
    puVar2[3] = *param_4;
    puVar1 = (undefined4 *)param_4[1];
    puVar2[4] = puVar1;
    if (puVar1 != (undefined4 *)0x0) {
      (**(code **)*puVar1)();
    }
    *(undefined1 *)(puVar2 + 5) = param_5;
    *(undefined1 *)((int)puVar2 + 0x15) = 0;
  }
  return puVar2;
}

// ===== 0x448898  FUN_00448898  (21 байт)
void Catch_00448898(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x4488b0  FUN_004488b0  (109 байт)
int * __cdecl FUN_004488b0(int *param_1,int *param_2,int *param_3)

{
  undefined4 *puVar1;
  undefined4 *unaff_FS_OFFSET;
  undefined4 local_10;
  undefined1 *puStack_c;
  undefined1 local_8;
  undefined3 uStack_7;
  
  puStack_c = &LAB_0048da11;
  local_10 = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = &local_10;
  uStack_7 = 0;
  for (; param_1 != param_2; param_1 = param_1 + 1) {
    local_8 = 1;
    if (param_3 != (int *)0x0) {
      puVar1 = (undefined4 *)*param_1;
      *param_3 = (int)puVar1;
      if (puVar1 != (undefined4 *)0x0) {
        (**(code **)*puVar1)();
      }
    }
    param_3 = param_3 + 1;
  }
  *unaff_FS_OFFSET = local_10;
  return param_3;
}

// ===== 0x44890a  FUN_0044890a  (37 байт)
void Catch_0044890a(void)

{
  int *piVar1;
  int unaff_EBP;
  int *piVar2;
  
  piVar1 = *(int **)(unaff_EBP + 0x10);
  for (piVar2 = *(int **)(unaff_EBP + -0x14); piVar2 != piVar1; piVar2 = piVar2 + 1) {
    FUN_00437530(piVar2);
  }
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x448950  Level::findCombination  (78 байт)  [medium: Level_core_neighbor_ai.cpp:8751. L8751: Ищет ключ в дереве +0x1c; возвращённый объект используется 0x43f3d0 для добавления и 0x44ae60 для применения]
int * __thiscall Level::findCombination(void *this,int *param_1)

{
  undefined4 *puVar1;
  int local_4;
  
  local_4 = 0;
  CombinationMap::findById((void *)((int)this + 0x1c),&local_4,(int *)&stack0x00000008);
  if (local_4 != *(int *)((int)this + 0x20)) {
    puVar1 = *(undefined4 **)(local_4 + 0x10);
    *param_1 = (int)puVar1;
    if (puVar1 != (undefined4 *)0x0) {
      (**(code **)*puVar1)();
    }
    return param_1;
  }
  *param_1 = 0;
  return param_1;
}

// ===== 0x4489a0  StringWordMap::find  (82 байт)  [high: Level_core_neighbor_ai.cpp:8772. L8772: 0x4486c0 и обратное сравнение ключа; при отсутствии возвращает заголовок; используется в 0x448b30 и 0x448d70]
void __thiscall StringWordMap::find(void *this,undefined4 *param_1,undefined4 *param_2)

{
  char cVar1;
  undefined4 *puVar2;
  
  puVar2 = StringWordMap::lowerBound(this,param_2);
  if (puVar2 != *(undefined4 **)((int)this + 4)) {
    cVar1 = FUN_00410d00(param_2,puVar2 + 3);
    if (cVar1 == '\0') {
      *param_1 = puVar2;
      return;
    }
  }
  *param_1 = *(undefined4 *)((int)this + 4);
  return;
}

// ===== 0x448a00  FUN_00448a00  (126 байт)
undefined4 *
FUN_00448a00(undefined4 param_1,undefined4 param_2,undefined4 param_3,int *param_4,
            undefined1 param_5)

{
  undefined4 *puVar1;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048da31;
  local_10 = ExceptionList;
  puVar1 = operator_new(0x18);
  local_8 = 1;
  if (puVar1 != (undefined4 *)0x0) {
    *puVar1 = param_1;
    puVar1[1] = param_2;
    puVar1[2] = param_3;
    FUN_00448700(puVar1 + 3,param_4);
    *(undefined1 *)(puVar1 + 5) = param_5;
    *(undefined1 *)((int)puVar1 + 0x15) = 0;
  }
  return puVar1;
}

// ===== 0x448a7e  FUN_00448a7e  (21 байт)
void Catch_00448a7e(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x448aa0  FUN_00448aa0  (107 байт)
void __cdecl FUN_00448aa0(int *param_1,int param_2,int *param_3)

{
  undefined4 *puVar1;
  undefined4 *unaff_FS_OFFSET;
  undefined4 local_10;
  undefined1 *puStack_c;
  undefined1 local_8;
  undefined3 uStack_7;
  
  puStack_c = &LAB_0048da51;
  local_10 = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = &local_10;
  uStack_7 = 0;
  for (; param_2 != 0; param_2 = param_2 + -1) {
    local_8 = 1;
    if (param_1 != (int *)0x0) {
      puVar1 = (undefined4 *)*param_3;
      *param_1 = (int)puVar1;
      if (puVar1 != (undefined4 *)0x0) {
        (**(code **)*puVar1)();
      }
    }
    param_1 = param_1 + 1;
  }
  *unaff_FS_OFFSET = local_10;
  return;
}

// ===== 0x448afa  FUN_00448afa  (37 байт)
void Catch_00448afa(void)

{
  int *piVar1;
  int unaff_EBP;
  int *piVar2;
  
  piVar1 = *(int **)(unaff_EBP + 8);
  for (piVar2 = *(int **)(unaff_EBP + -0x14); piVar2 != piVar1; piVar2 = piVar2 + 1) {
    FUN_00437530(piVar2);
  }
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x448b30  Level::findObject  (180 байт)  [high: Level_core_neighbor_ai.cpp:8875. L8875: Общая таблица +4; поиск по имени с возвратом удерживаемой ссылки или null; 0x448bf0 и 0x448e30]
int * __thiscall Level::findObject(void *this,int *param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_14;
  undefined1 *local_10;
  
  if (param_2 != (undefined4 *)0x0) {
    local_10 = &stack0xffffffe4;
    piVar2 = FUN_00410b70(&local_14,param_2);
    local_4._0_1_ = 1;
    StringWordMap::find((void *)((int)this + 4),&local_10,piVar2);
    if (local_14 != (int *)0x0) {
      (**(code **)(*local_14 + 4))();
    }
    if (local_10 != *(undefined1 **)((int)this + 8)) {
      puVar1 = *(undefined4 **)(local_10 + 0x10);
      *param_1 = (int)puVar1;
      if (puVar1 != (undefined4 *)0x0) {
        (**(code **)*puVar1)();
      }
      return param_1;
    }
  }
  *param_1 = 0;
  return param_1;
}

// ===== 0x448bf0  Level::findGLObject  (369 байт)  [high: Level_core_neighbor_ai.cpp:8905. L8905: Фильтр 0x448b30 по виртуальному типу 1; актёры и игровые объекты; NeighborPath.h:316]
undefined4 * __thiscall Level::findGLObject(void *this,undefined4 *param_1,undefined4 *param_2)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int *piVar5;
  int *piVar6;
  int *local_1c;
  uint local_18;
  int *local_14;
  int *local_10;
  
  local_18 = 0;
  local_10 = (int *)&stack0xffffffd0;
  Level::findObject(this,(int *)&local_1c,param_2);
  if (local_1c != (int *)0x0) {
    iVar2 = (**(code **)(*local_1c + 8))();
    piVar5 = local_1c;
    if (iVar2 == 1) {
      local_10 = local_1c;
      if (local_1c != (int *)0x0) {
        (**(code **)*local_1c)();
      }
      local_18 = 1;
      local_14 = piVar5;
      if (piVar5 != (int *)0x0) {
        (**(code **)*piVar5)();
      }
      uVar3 = 3;
      piVar6 = piVar5;
      goto LAB_00448cab;
    }
  }
  local_14 = (int *)0x0;
  piVar5 = (int *)0x0;
  uVar3 = 4;
  piVar6 = local_10;
LAB_00448cab:
  piVar1 = local_14;
  *param_1 = local_14;
  if (local_14 != (int *)0x0) {
    local_18 = uVar3;
    (**(code **)*local_14)();
  }
  uVar4 = uVar3 | 8;
  local_18 = uVar4;
  if ((uVar3 & 4) != 0) {
    uVar4 = uVar3 & 0xfffffffb | 8;
    local_18 = uVar4;
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 4))();
    }
  }
  if ((uVar4 & 2) != 0) {
    uVar4 = uVar4 & 0xfffffffd;
    local_18 = uVar4;
    if (piVar5 != (int *)0x0) {
      (**(code **)(*piVar5 + 4))();
    }
  }
  if (((uVar4 & 1) != 0) && (local_18 = uVar4 & 0xfffffffe, piVar6 != (int *)0x0)) {
    (**(code **)(*piVar6 + 4))();
  }
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  return param_1;
}

// ===== 0x448d70  Level::findRoom  (180 байт)  [high: Level_core_neighbor_ai.cpp:8977. L8977: Ищет имя в отдельной таблице +0x10; вызовы из 0x43eca0 и NeighborPath.h:316]
int * __thiscall Level::findRoom(void *this,int *param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_14;
  undefined1 *local_10;
  
  if (param_2 != (undefined4 *)0x0) {
    local_10 = &stack0xffffffe4;
    piVar2 = FUN_00410b70(&local_14,param_2);
    local_4._0_1_ = 1;
    StringWordMap::find((void *)((int)this + 0x10),&local_10,piVar2);
    if (local_14 != (int *)0x0) {
      (**(code **)(*local_14 + 4))();
    }
    if (local_10 != *(undefined1 **)((int)this + 0x14)) {
      puVar1 = *(undefined4 **)(local_10 + 0x10);
      *param_1 = (int)puVar1;
      if (puVar1 != (undefined4 *)0x0) {
        (**(code **)*puVar1)();
      }
      return param_1;
    }
  }
  *param_1 = 0;
  return param_1;
}

// ===== 0x448e30  Level::findInventoryObject  (369 байт)  [high: Level_core_neighbor_ai.cpp:9007. L9007: Фильтр 0x448b30 по типу 0; 0x437ac0 запрашивает у него изображения down и hover]
undefined4 * __thiscall Level::findInventoryObject(void *this,undefined4 *param_1,undefined4 *param_2)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int *piVar5;
  int *piVar6;
  int *local_1c;
  uint local_18;
  int *local_14;
  int *local_10;
  
  local_18 = 0;
  local_10 = (int *)&stack0xffffffd0;
  Level::findObject(this,(int *)&local_1c,param_2);
  if (local_1c != (int *)0x0) {
    iVar2 = (**(code **)(*local_1c + 8))();
    piVar5 = local_1c;
    if (iVar2 == 0) {
      local_10 = local_1c;
      if (local_1c != (int *)0x0) {
        (**(code **)*local_1c)();
      }
      local_18 = 1;
      local_14 = piVar5;
      if (piVar5 != (int *)0x0) {
        (**(code **)*piVar5)();
      }
      uVar3 = 3;
      piVar6 = piVar5;
      goto LAB_00448eeb;
    }
  }
  local_14 = (int *)0x0;
  piVar5 = (int *)0x0;
  uVar3 = 4;
  piVar6 = local_10;
LAB_00448eeb:
  piVar1 = local_14;
  *param_1 = local_14;
  if (local_14 != (int *)0x0) {
    local_18 = uVar3;
    (**(code **)*local_14)();
  }
  uVar4 = uVar3 | 8;
  local_18 = uVar4;
  if ((uVar3 & 4) != 0) {
    uVar4 = uVar3 & 0xfffffffb | 8;
    local_18 = uVar4;
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 4))();
    }
  }
  if ((uVar4 & 2) != 0) {
    uVar4 = uVar4 & 0xfffffffd;
    local_18 = uVar4;
    if (piVar5 != (int *)0x0) {
      (**(code **)(*piVar5 + 4))();
    }
  }
  if (((uVar4 & 1) != 0) && (local_18 = uVar4 & 0xfffffffe, piVar6 != (int *)0x0)) {
    (**(code **)(*piVar6 + 4))();
  }
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  return param_1;
}

// ===== 0x448fb0  Level::findIcon  (180 байт)  [medium: Level_core_neighbor_ai.cpp:9079. L9079: Ищет по имени в +0x28; парная 0x449be0; вызывается при обновлении интерфейса 0x437f70]
int * __thiscall Level::findIcon(void *this,int *param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_14;
  undefined1 *local_10;
  
  if (param_2 != (undefined4 *)0x0) {
    local_10 = &stack0xffffffe4;
    piVar2 = FUN_00410b70(&local_14,param_2);
    local_4._0_1_ = 1;
    StringWordMap::find((void *)((int)this + 0x28),&local_10,piVar2);
    if (local_14 != (int *)0x0) {
      (**(code **)(*local_14 + 4))();
    }
    if (local_10 != *(undefined1 **)((int)this + 0x2c)) {
      puVar1 = *(undefined4 **)(local_10 + 0x10);
      *param_1 = (int)puVar1;
      if (puVar1 != (undefined4 *)0x0) {
        (**(code **)*puVar1)();
      }
      return param_1;
    }
  }
  *param_1 = 0;
  return param_1;
}

// ===== 0x449070  FUN_00449070  (40 байт)
void FUN_00449070(int *param_1,int *param_2,int *param_3)

{
  FUN_004488b0(param_1,param_2,param_3);
  return;
}

// ===== 0x4490a0  FUN_004490a0  (39 байт)
int * FUN_004490a0(int *param_1,int param_2,int *param_3)

{
  FUN_00448aa0(param_1,param_2,param_3);
  return param_1 + param_2;
}

// ===== 0x4490d0  FUN_004490d0  (465 байт)
void __thiscall
FUN_004490d0(void *this,undefined4 *param_1,char param_2,undefined4 *param_3,int *param_4)

{
  char cVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  char *pcVar5;
  char *pcVar6;
  int *piVar7;
  int *piVar8;
  int *piVar9;
  undefined1 local_50 [4];
  undefined1 local_4c;
  undefined4 local_3c;
  undefined4 local_38;
  undefined **local_34 [10];
  
  if (0x1ffffffd < *(uint *)((int)this + 8)) {
    local_38 = 0xf;
    local_3c = 0;
    local_4c = 0;
    pcVar5 = "map/set<T> too long";
    do {
      pcVar6 = pcVar5;
      pcVar5 = pcVar6 + 1;
    } while (*pcVar6 != '\0');
    FUN_00404530(local_50,(undefined4 *)"map/set<T> too long",(uint)(pcVar6 + -0x4e6e5c));
    FUN_00403fa0(local_34,local_50);
    local_34[0] = &PTR_FUN_004e5c64;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_34,&DAT_4f7ff4);
  }
  piVar7 = FUN_00448a00(*(undefined4 *)((int)this + 4),param_3,*(undefined4 *)((int)this + 4),
                        param_4,0);
  *(int *)((int)this + 8) = *(int *)((int)this + 8) + 1;
  if (param_3 == *(undefined4 **)((int)this + 4)) {
    (*(undefined4 **)((int)this + 4))[1] = piVar7;
    **(undefined4 **)((int)this + 4) = piVar7;
    *(int **)(*(int *)((int)this + 4) + 8) = piVar7;
  }
  else if (param_2 == '\0') {
    param_3[2] = piVar7;
    if (param_3 == *(undefined4 **)(*(int *)((int)this + 4) + 8)) {
      *(int **)(*(int *)((int)this + 4) + 8) = piVar7;
    }
  }
  else {
    *param_3 = piVar7;
    if (param_3 == (undefined4 *)**(int **)((int)this + 4)) {
      **(int **)((int)this + 4) = (int)piVar7;
    }
  }
  cVar1 = *(char *)(piVar7[1] + 0x14);
  piVar9 = piVar7;
  while (cVar1 == '\0') {
    piVar8 = piVar9 + 1;
    piVar2 = (int *)*piVar8;
    piVar3 = *(int **)piVar2[1];
    if (piVar2 == piVar3) {
      iVar4 = ((undefined4 *)piVar2[1])[2];
      if (*(char *)(iVar4 + 0x14) == '\0') {
        *(undefined1 *)(piVar2 + 5) = 1;
        *(undefined1 *)(iVar4 + 0x14) = 1;
        *(undefined1 *)(*(int *)(*piVar8 + 4) + 0x14) = 0;
        piVar9 = *(int **)(*piVar8 + 4);
      }
      else {
        if (piVar9 == (int *)piVar2[2]) {
          FUN_0043e8d0(this,(int)piVar2);
          piVar9 = piVar2;
        }
        *(undefined1 *)(piVar9[1] + 0x14) = 1;
        *(undefined1 *)(*(int *)(piVar9[1] + 4) + 0x14) = 0;
        FUN_0043e5c0(this,*(int **)(piVar9[1] + 4));
      }
    }
    else if ((char)piVar3[5] == '\0') {
      *(undefined1 *)(piVar2 + 5) = 1;
      *(undefined1 *)(piVar3 + 5) = 1;
      *(undefined1 *)(*(int *)(*piVar8 + 4) + 0x14) = 0;
      piVar9 = *(int **)(*piVar8 + 4);
    }
    else {
      if (piVar9 == (int *)*piVar2) {
        FUN_0043e5c0(this,piVar2);
        piVar9 = piVar2;
      }
      *(undefined1 *)(piVar9[1] + 0x14) = 1;
      *(undefined1 *)(*(int *)(piVar9[1] + 4) + 0x14) = 0;
      FUN_0043e8d0(this,*(int *)(piVar9[1] + 4));
    }
    cVar1 = *(char *)(piVar9[1] + 0x14);
  }
  *(undefined1 *)(*(int *)(*(int *)((int)this + 4) + 4) + 0x14) = 1;
  *param_1 = piVar7;
  return;
}

// ===== 0x4492b0  FUN_004492b0  (465 байт)
void __thiscall
FUN_004492b0(void *this,undefined4 *param_1,char param_2,undefined4 *param_3,undefined4 *param_4)

{
  char cVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  char *pcVar5;
  char *pcVar6;
  int *piVar7;
  int *piVar8;
  int *piVar9;
  undefined1 local_50 [4];
  undefined1 local_4c;
  undefined4 local_3c;
  undefined4 local_38;
  undefined **local_34 [10];
  
  if (0x1ffffffd < *(uint *)((int)this + 8)) {
    local_38 = 0xf;
    local_3c = 0;
    local_4c = 0;
    pcVar5 = "map/set<T> too long";
    do {
      pcVar6 = pcVar5;
      pcVar5 = pcVar6 + 1;
    } while (*pcVar6 != '\0');
    FUN_00404530(local_50,(undefined4 *)"map/set<T> too long",(uint)(pcVar6 + -0x4e6e5c));
    FUN_00403fa0(local_34,local_50);
    local_34[0] = &PTR_FUN_004e5c64;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_34,&DAT_4f7ff4);
  }
  piVar7 = FUN_00448810(*(undefined4 *)((int)this + 4),param_3,*(undefined4 *)((int)this + 4),
                        param_4,0);
  *(int *)((int)this + 8) = *(int *)((int)this + 8) + 1;
  if (param_3 == *(undefined4 **)((int)this + 4)) {
    (*(undefined4 **)((int)this + 4))[1] = piVar7;
    **(undefined4 **)((int)this + 4) = piVar7;
    *(int **)(*(int *)((int)this + 4) + 8) = piVar7;
  }
  else if (param_2 == '\0') {
    param_3[2] = piVar7;
    if (param_3 == *(undefined4 **)(*(int *)((int)this + 4) + 8)) {
      *(int **)(*(int *)((int)this + 4) + 8) = piVar7;
    }
  }
  else {
    *param_3 = piVar7;
    if (param_3 == (undefined4 *)**(int **)((int)this + 4)) {
      **(int **)((int)this + 4) = (int)piVar7;
    }
  }
  cVar1 = *(char *)(piVar7[1] + 0x14);
  piVar9 = piVar7;
  while (cVar1 == '\0') {
    piVar8 = piVar9 + 1;
    piVar2 = (int *)*piVar8;
    piVar3 = *(int **)piVar2[1];
    if (piVar2 == piVar3) {
      iVar4 = ((undefined4 *)piVar2[1])[2];
      if (*(char *)(iVar4 + 0x14) == '\0') {
        *(undefined1 *)(piVar2 + 5) = 1;
        *(undefined1 *)(iVar4 + 0x14) = 1;
        *(undefined1 *)(*(int *)(*piVar8 + 4) + 0x14) = 0;
        piVar9 = *(int **)(*piVar8 + 4);
      }
      else {
        if (piVar9 == (int *)piVar2[2]) {
          FUN_0043e8d0(this,(int)piVar2);
          piVar9 = piVar2;
        }
        *(undefined1 *)(piVar9[1] + 0x14) = 1;
        *(undefined1 *)(*(int *)(piVar9[1] + 4) + 0x14) = 0;
        FUN_0043e5c0(this,*(int **)(piVar9[1] + 4));
      }
    }
    else if ((char)piVar3[5] == '\0') {
      *(undefined1 *)(piVar2 + 5) = 1;
      *(undefined1 *)(piVar3 + 5) = 1;
      *(undefined1 *)(*(int *)(*piVar8 + 4) + 0x14) = 0;
      piVar9 = *(int **)(*piVar8 + 4);
    }
    else {
      if (piVar9 == (int *)*piVar2) {
        FUN_0043e5c0(this,piVar2);
        piVar9 = piVar2;
      }
      *(undefined1 *)(piVar9[1] + 0x14) = 1;
      *(undefined1 *)(*(int *)(piVar9[1] + 4) + 0x14) = 0;
      FUN_0043e8d0(this,*(int *)(piVar9[1] + 4));
    }
    cVar1 = *(char *)(piVar9[1] + 0x14);
  }
  *(undefined1 *)(*(int *)(*(int *)((int)this + 4) + 4) + 0x14) = 1;
  *param_1 = piVar7;
  return;
}

// ===== 0x449490  FUN_00449490  (178 байт)
void __thiscall FUN_00449490(void *this,undefined4 *param_1,int *param_2)

{
  int *piVar1;
  int *piVar2;
  int *this_00;
  char cVar3;
  undefined4 *puVar4;
  int *piVar5;
  char local_4;
  
  this_00 = param_2;
  piVar1 = (int *)(*(int **)((int)this + 4))[1];
  cVar3 = *(char *)((int)piVar1 + 0x15);
  local_4 = '\x01';
  piVar2 = *(int **)((int)this + 4);
  while (cVar3 == '\0') {
    local_4 = FUN_00410d00(this_00,piVar1 + 3);
    if (local_4 == '\0') {
      piVar5 = (int *)piVar1[2];
    }
    else {
      piVar5 = (int *)*piVar1;
    }
    piVar2 = piVar1;
    piVar1 = piVar5;
    cVar3 = *(char *)((int)piVar5 + 0x15);
  }
  param_2 = piVar2;
  if (local_4 != '\0') {
    if (piVar2 == (int *)**(int **)((int)this + 4)) {
      local_4 = '\x01';
      goto LAB_004494ed;
    }
    FUN_00444860((int *)&param_2);
  }
  piVar1 = param_2;
  cVar3 = FUN_00410d00(param_2 + 3,this_00);
  if (cVar3 == '\0') {
    *param_1 = piVar1;
    *(undefined1 *)(param_1 + 1) = 0;
    return;
  }
LAB_004494ed:
  puVar4 = (undefined4 *)FUN_004490d0(this,&param_2,local_4,piVar2,this_00);
  *param_1 = *puVar4;
  *(undefined1 *)(param_1 + 1) = 1;
  return;
}

// ===== 0x449550  FUN_00449550  (190 байт)
void __thiscall FUN_00449550(void *this,undefined4 *param_1,int *param_2)

{
  int *piVar1;
  int *piVar2;
  int *piVar3;
  undefined4 *puVar4;
  int *piVar5;
  bool local_4;
  
  piVar2 = param_2;
  piVar1 = *(int **)((int)this + 4);
  local_4 = true;
  piVar5 = piVar1;
  if (*(char *)(piVar1[1] + 0x15) == '\0') {
    piVar3 = (int *)piVar1[1];
    do {
      piVar5 = piVar3;
      local_4 = *param_2 < piVar5[3];
      if (local_4) {
        piVar3 = (int *)*piVar5;
      }
      else {
        piVar3 = (int *)piVar5[2];
      }
    } while (*(char *)((int)piVar3 + 0x15) == '\0');
  }
  param_2 = piVar5;
  if (local_4) {
    if (piVar5 == (int *)*piVar1) {
      puVar4 = (undefined4 *)FUN_004492b0(this,&param_2,'\x01',piVar5,piVar2);
      *param_1 = *puVar4;
      *(undefined1 *)(param_1 + 1) = 1;
      return;
    }
    FUN_00444860((int *)&param_2);
  }
  if (param_2[3] < *piVar2) {
    puVar4 = (undefined4 *)FUN_004492b0(this,&param_2,local_4,piVar5,piVar2);
    *param_1 = *puVar4;
    *(undefined1 *)(param_1 + 1) = 1;
    return;
  }
  *param_1 = param_2;
  *(undefined1 *)(param_1 + 1) = 0;
  return;
}

// ===== 0x449610  FUN_00449610  (700 байт)
void __thiscall FUN_00449610(void *this,int *param_1,int *param_2,int *param_3)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  undefined4 uVar6;
  int iVar7;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048db28;
  local_10 = ExceptionList;
  piVar5 = (int *)*param_3;
  param_3 = piVar5;
  if (piVar5 != (int *)0x0) {
    (**(code **)*piVar5)();
  }
  piVar4 = param_2;
  iVar3 = *(int *)((int)this + 4);
  local_8 = 0;
  if (iVar3 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = *(int *)((int)this + 0xc) - iVar3 >> 2;
  }
  if (param_2 != (int *)0x0) {
    if (iVar3 == 0) {
      iVar7 = 0;
    }
    else {
      iVar7 = *(int *)((int)this + 8) - iVar3 >> 2;
    }
    if ((int *)(0x3fffffffU - iVar7) < param_2) {
      FUN_00441940();
      piVar5 = param_3;
    }
    else {
      if (iVar3 == 0) {
        iVar7 = 0;
      }
      else {
        iVar7 = *(int *)((int)this + 8) - iVar3 >> 2;
      }
      if (uVar2 < (uint)(iVar7 + (int)param_2)) {
        if (0x3fffffff - (uVar2 >> 1) < uVar2) {
          uVar2 = 0;
        }
        else {
          uVar2 = uVar2 + (uVar2 >> 1);
        }
        if (iVar3 == 0) {
          iVar7 = 0;
        }
        else {
          iVar7 = *(int *)((int)this + 8) - iVar3 >> 2;
        }
        if (uVar2 < (uint)(iVar7 + (int)param_2)) {
          if (iVar3 == 0) {
            iVar3 = 0;
          }
          else {
            iVar3 = *(int *)((int)this + 8) - iVar3 >> 2;
          }
          uVar2 = iVar3 + (int)param_2;
        }
        piVar4 = operator_new(uVar2 * 4);
        local_8 = CONCAT31(local_8._1_3_,1);
        piVar5 = FUN_004488b0(*(int **)((int)this + 4),param_1,piVar4);
        FUN_00448aa0(piVar5,(int)param_2,(int *)&param_3);
        FUN_004488b0(param_1,*(int **)((int)this + 8),piVar5 + (int)param_2);
        piVar5 = *(int **)((int)this + 4);
        local_8 = 0;
        if (piVar5 == (int *)0x0) {
          iVar3 = 0;
        }
        else {
          iVar3 = *(int *)((int)this + 8) - (int)piVar5 >> 2;
        }
        iVar3 = (int)param_2 + iVar3;
        if (piVar5 != (int *)0x0) {
          FUN_00443d60(piVar5,*(int **)((int)this + 8));
          _free(*(void **)((int)this + 4));
        }
        *(int **)((int)this + 0xc) = piVar4 + uVar2;
        *(int **)((int)this + 8) = piVar4 + iVar3;
        *(int **)((int)this + 4) = piVar4;
        piVar5 = param_3;
      }
      else {
        piVar5 = *(int **)((int)this + 8);
        if ((int *)((int)piVar5 - (int)param_1 >> 2) < param_2) {
          iVar3 = (int)param_2 * 4;
          FUN_00449070(param_1,piVar5,param_1 + (int)param_2);
          local_8 = CONCAT31(local_8._1_3_,3);
          FUN_004490a0(*(int **)((int)this + 8),
                       (int)param_2 - ((int)*(int **)((int)this + 8) - (int)param_1 >> 2),
                       (int *)&param_3);
          iVar3 = *(int *)((int)this + 8) + iVar3;
          *(int *)((int)this + 8) = iVar3;
          piVar4 = (int *)(iVar3 + (int)piVar4 * -4);
          local_8 = 0;
        }
        else {
          param_2 = piVar5 + -(int)param_2;
          uVar6 = FUN_00449070(param_2,piVar5,piVar5);
          piVar1 = param_2;
          *(undefined4 *)((int)this + 8) = uVar6;
          param_2 = (int *)&stack0xffffffc4;
          FUN_00448760(&param_2,param_1,piVar1,piVar5);
          piVar4 = param_1 + (int)piVar4;
        }
        param_2 = (int *)&stack0xffffffc4;
        FUN_00443850(param_1,piVar4,(int *)&param_3);
        piVar5 = param_3;
      }
    }
  }
  local_8 = 0xffffffff;
  if (piVar5 != (int *)0x0) {
    (**(code **)(*piVar5 + 4))();
  }
  return;
}

// ===== 0x4497b7  FUN_004497b7  (34 байт)
void Catch_004497b7(void)

{
  int *_Memory;
  int unaff_EBP;
  
  _Memory = *(int **)(unaff_EBP + -0x20);
  FUN_00443d60(_Memory,*(int **)(unaff_EBP + -0x14));
  _free(_Memory);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x449856  FUN_00449856  (35 байт)
void Catch_00449856(void)

{
  int iVar1;
  int unaff_EBP;
  
  iVar1 = *(int *)(unaff_EBP + 0xc) * 4;
  FUN_00443d60((int *)(iVar1 + *(int *)(unaff_EBP + 8)),
               (int *)(*(int *)(*(int *)(unaff_EBP + -0x18) + 8) + iVar1));
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x449920  StringRefMap::getOrInsert  (117 байт)  [high: Level_core_neighbor_ai.cpp:9586. L9586: Вставляет пару ключ и пустая ссылка через 0x449490; возвращает node+0x10 для 0x449a00 и 0x449ac0]
int __thiscall StringRefMap::getOrInsert(void *this,int *param_1)

{
  int iVar1;
  int *piVar2;
  int local_20;
  int local_1c [2];
  undefined4 local_14 [2];
  
  local_20 = 0;
  piVar2 = FUN_00448660(local_1c,param_1,&local_20);
  local_4._0_1_ = 1;
  piVar2 = (int *)FUN_00449490(this,local_14,piVar2);
  iVar1 = *piVar2;
  FUN_00437200(local_1c);
  return iVar1 + 0x10;
}

// ===== 0x4499a0  FUN_004499a0  (90 байт)
int __thiscall FUN_004499a0(void *this,int *param_1)

{
  int *piVar1;
  int local_1c [4];
  
  local_1c[0] = *param_1;
  local_1c[1] = 0;
  piVar1 = (int *)FUN_00449550(this,local_1c + 2,local_1c);
  return *piVar1 + 0x10;
}

// ===== 0x449a00  Level::registerObject  (179 байт)  [high: Level_core_neighbor_ai.cpp:9618. L9618: Имя из 0x418130 используется как ключ +4; 0x4435c0 и 0x4436e0 регистрируют игровые объекты и предметы]
void __thiscall Level::registerObject(void *this,undefined4 *param_1)

{
  int *piVar1;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  piVar1 = FUN_00418130(param_1,(int *)&local_14);
  local_10 = &stack0xffffffdc;
  local_4._0_1_ = 1;
  piVar1 = FUN_00410b70(&local_18,(undefined4 *)*piVar1);
  piVar1 = (int *)StringRefMap::getOrInsert((void *)((int)this + 4),piVar1);
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if ((int *)*piVar1 != (int *)0x0) {
    (**(code **)(*(int *)*piVar1 + 4))();
  }
  *piVar1 = (int)param_1;
  local_4._0_1_ = 1;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  local_18 = (int *)0x0;
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  return;
}

// ===== 0x449ac0  Level::registerRoom  (179 байт)  [high: Level_core_neighbor_ai.cpp:9650. L9650: Удерживает ссылку по имени в +0x10; парная 0x448d70; вызов из 0x442e60]
void __thiscall Level::registerRoom(void *this,undefined4 *param_1)

{
  int *piVar1;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  piVar1 = FUN_00418130(param_1,(int *)&local_14);
  local_10 = &stack0xffffffdc;
  local_4._0_1_ = 1;
  piVar1 = FUN_00410b70(&local_18,(undefined4 *)*piVar1);
  piVar1 = (int *)StringRefMap::getOrInsert((void *)((int)this + 0x10),piVar1);
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if ((int *)*piVar1 != (int *)0x0) {
    (**(code **)(*(int *)*piVar1 + 4))();
  }
  *piVar1 = (int)param_1;
  local_4._0_1_ = 1;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  local_18 = (int *)0x0;
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  return;
}

// ===== 0x449b80  Level::registerCombination  (96 байт)  [high: Level_core_neighbor_ai.cpp:9682. L9682: 0x442fe0 передаёт комбинацию; запись по ID из +4 в таблицу +0x1c]
void __thiscall Level::registerCombination(void *this,undefined4 *param_1)

{
  int *piVar1;
  int local_10;
  
  local_10 = param_1[1];
  piVar1 = (int *)FUN_004499a0((void *)((int)this + 0x1c),&local_10);
  (**(code **)*param_1)();
  if ((int *)*piVar1 != (int *)0x0) {
    (**(code **)(*(int *)*piVar1 + 4))();
  }
  *piVar1 = (int)param_1;
  return;
}

// ===== 0x449be0  Level::setIcon  (136 байт)  [medium: Level_core_neighbor_ai.cpp:9699. L9699: Присваивает ссылку по имени в карте +0x28 по двум полям из 0x440cb0; схема 0x43dd50]
void __thiscall Level::setIcon(void *this,undefined4 *param_1,undefined4 *param_2)

{
  int *piVar1;
  int *local_10;
  
  local_10 = (int *)&stack0xffffffe4;
  piVar1 = FUN_00410b70(&local_10,param_1);
  piVar1 = (int *)StringRefMap::getOrInsert((void *)((int)this + 0x28),piVar1);
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
  }
  if ((int *)*piVar1 != (int *)0x0) {
    (**(code **)(*(int *)*piVar1 + 4))();
  }
  *piVar1 = (int)param_2;
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  return;
}

// ===== 0x449c70  Level::appendObjects  (144 байт)  [high: Level_core_neighbor_ai.cpp:9722. L9722: Обходит дерево объектов с заголовком +8 и добавляет ссылки в выходной вектор для 0x442a60]
void __thiscall Level::appendObjects(void *this,void *param_1)

{
  int iVar1;
  int *piVar2;
  int *local_8;
  int *local_4;
  
  piVar2 = *(int **)((int)this + 8);
  local_8 = (int *)*piVar2;
  local_4 = piVar2;
  if (local_8 != piVar2) {
    do {
      iVar1 = *(int *)((int)param_1 + 4);
      if ((iVar1 == 0) ||
         ((uint)(*(int *)((int)param_1 + 0xc) - iVar1 >> 2) <=
          (uint)(*(int *)((int)param_1 + 8) - iVar1 >> 2))) {
        FUN_00449610(param_1,*(int **)((int)param_1 + 8),(int *)0x1,local_8 + 4);
      }
      else {
        piVar2 = *(int **)((int)param_1 + 8);
        FUN_00448aa0(piVar2,1,local_8 + 4);
        *(int **)((int)param_1 + 8) = piVar2 + 1;
        piVar2 = local_4;
      }
      FUN_00435860((int *)&local_8);
    } while (local_8 != piVar2);
  }
  return;
}

// ===== 0x449d00  Combination::isWrong  (4 байт)  [high: Level_core_neighbor_ai.cpp:9754. L9754: Читает байт +0x1c; цепочка 0x442fe0 → 0x442f50 → 0x442e00 → 0x44a4d0 от поля wrong +0x14 из 0x43d470]
undefined1 __fastcall Combination::isWrong(int param_1)

{
  return *(undefined1 *)(param_1 + 0x1c);
}

// ===== 0x449d10  Combination::isTrick  (4 байт)  [high: Level_core_neighbor_ai.cpp:9761. L9761: Читает байт +0x1d из trick +0x15 по цепочке 0x442fe0 → 0x44a4d0; используется в 0x449f80]
undefined1 __fastcall Combination::isTrick(int param_1)

{
  return *(undefined1 *)(param_1 + 0x1d);
}

// ===== 0x449d20  FUN_00449d20  (26 байт)
void FUN_00449d20(void)

{
  void *pvVar1;
  
  pvVar1 = operator_new(0x10);
  if (pvVar1 != (void *)0x0) {
    *(void **)pvVar1 = pvVar1;
  }
  if ((undefined4 *)((int)pvVar1 + 4) != (undefined4 *)0x0) {
    *(undefined4 *)((int)pvVar1 + 4) = pvVar1;
  }
  return;
}

// ===== 0x449d40  Combination::firstRoomName  (180 байт)  [high: Level_core_neighbor_ai.cpp:9784. L9784: Первый ингредиент из списка +0x14 разрешимый через 0x448d70; вызов 0x44ae60]
int * __thiscall Combination::firstRoomName(void *this,int *param_1,void *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  int *piVar3;
  int *piVar4;
  int *local_14;
  undefined1 *local_10;
  
  piVar4 = (int *)0x0;
  if (*(undefined4 **)((int)this + 0x14) != (undefined4 *)0x0) {
    piVar4 = (int *)**(undefined4 **)((int)this + 0x14);
  }
  if (piVar4 != *(int **)((int)this + 0x14)) {
    do {
      local_14 = (int *)0x0;
      local_10 = &stack0xffffffd8;
      piVar3 = Level::findRoom(param_2,(int *)&local_14,(undefined4 *)piVar4[2]);
      iVar1 = *piVar3;
      if (local_14 != (int *)0x0) {
        (**(code **)(*local_14 + 4))();
      }
      local_14 = (int *)0x0;
      if (iVar1 != 0) {
        puVar2 = (undefined4 *)piVar4[2];
        *param_1 = (int)puVar2;
        if (puVar2 == (undefined4 *)0x0) {
          return param_1;
        }
        (**(code **)*puVar2)();
        return param_1;
      }
      piVar4 = (int *)*piVar4;
    } while (piVar4 != (int *)*(int *)((int)this + 0x14));
  }
  *param_1 = 0;
  return param_1;
}

// ===== 0x449e00  Combination::firstGLObjectName  (180 байт)  [high: Level_core_neighbor_ai.cpp:9825. L9825: Первый ингредиент из списка +0x14 разрешимый через 0x448bf0; вызов 0x44ae60]
int * __thiscall Combination::firstGLObjectName(void *this,int *param_1,void *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  int *piVar3;
  int *piVar4;
  int *local_14;
  undefined1 *local_10;
  
  piVar4 = (int *)0x0;
  if (*(undefined4 **)((int)this + 0x14) != (undefined4 *)0x0) {
    piVar4 = (int *)**(undefined4 **)((int)this + 0x14);
  }
  if (piVar4 != *(int **)((int)this + 0x14)) {
    do {
      local_14 = (int *)0x0;
      local_10 = &stack0xffffffd8;
      piVar3 = Level::findGLObject(param_2,&local_14,(undefined4 *)piVar4[2]);
      iVar1 = *piVar3;
      if (local_14 != (int *)0x0) {
        (**(code **)(*local_14 + 4))();
      }
      local_14 = (int *)0x0;
      if (iVar1 != 0) {
        puVar2 = (undefined4 *)piVar4[2];
        *param_1 = (int)puVar2;
        if (puVar2 == (undefined4 *)0x0) {
          return param_1;
        }
        (**(code **)*puVar2)();
        return param_1;
      }
      piVar4 = (int *)*piVar4;
    } while (piVar4 != (int *)*(int *)((int)this + 0x14));
  }
  *param_1 = 0;
  return param_1;
}

// ===== 0x449ec0  Combination::firstInventoryName  (180 байт)  [high: Level_core_neighbor_ai.cpp:9866. L9866: Первый ингредиент из списка +0x14 разрешимый через 0x448e30; вызов 0x44ae60]
int * __thiscall Combination::firstInventoryName(void *this,int *param_1,void *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  int *piVar3;
  int *piVar4;
  int *local_14;
  undefined1 *local_10;
  
  piVar4 = (int *)0x0;
  if (*(undefined4 **)((int)this + 0x14) != (undefined4 *)0x0) {
    piVar4 = (int *)**(undefined4 **)((int)this + 0x14);
  }
  if (piVar4 != *(int **)((int)this + 0x14)) {
    do {
      local_14 = (int *)0x0;
      local_10 = &stack0xffffffd8;
      piVar3 = Level::findInventoryObject(param_2,&local_14,(undefined4 *)piVar4[2]);
      iVar1 = *piVar3;
      if (local_14 != (int *)0x0) {
        (**(code **)(*local_14 + 4))();
      }
      local_14 = (int *)0x0;
      if (iVar1 != 0) {
        puVar2 = (undefined4 *)piVar4[2];
        *param_1 = (int)puVar2;
        if (puVar2 == (undefined4 *)0x0) {
          return param_1;
        }
        (**(code **)*puVar2)();
        return param_1;
      }
      piVar4 = (int *)*piVar4;
    } while (piVar4 != (int *)*(int *)((int)this + 0x14));
  }
  *param_1 = 0;
  return param_1;
}

// ===== 0x449f80  Combination::apply  (884 байт)  [high: Level_core_neighbor_ai.cpp:9907. L9907: Обходит расходуемые ингредиенты и выдаёт предмет через 0x437ac0 либо размещает объект через 0x43ab40]
void __thiscall Combination::apply(void *this,void *param_1,void *param_2,undefined4 *param_3)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  uint uVar4;
  int *piVar5;
  undefined4 *puVar6;
  int *local_2c;
  int *local_28;
  int *local_24;
  int *piStack_20;
  int *local_1c;
  int *piStack_18;
  int *local_14;
  int *local_10;
  
  local_14 = this;
  FUN_00418130(param_1,(int *)&local_1c);
  if (*(undefined4 **)((int)this + 0x14) == (undefined4 *)0x0) {
    piVar5 = (int *)0x0;
  }
  else {
    piVar5 = (int *)**(undefined4 **)((int)this + 0x14);
  }
  local_28 = (int *)0x0;
  local_4._0_1_ = 3;
  if (piVar5 != *(int **)((int)this + 0x14)) {
    do {
      if ((char)piVar5[3] != '\0') {
        local_10 = (int *)&stack0xffffffc0;
        Level::findObject(local_1c,(int *)&local_24,(undefined4 *)piVar5[2]);
        local_4._0_1_ = 4;
        if (local_24 != (int *)0x0) {
          iVar2 = (**(code **)(*local_24 + 8))();
          piVar3 = local_24;
          if (iVar2 == 0) {
            local_10 = (int *)&stack0xffffffb8;
            World::applyInventoryDelta(param_1,param_2,(undefined4 *)piVar5[2],-1);
          }
          else {
            local_10 = local_24;
            if (local_24 != (int *)0x0) {
              (**(code **)*local_24)();
            }
            local_4._0_1_ = 5;
            GLObject::getRoom(piVar3,(int *)&piStack_20);
            local_4._0_1_ = 7;
            if (piVar3 != (int *)0x0) {
              (**(code **)(*piVar3 + 4))();
            }
            if (piStack_20 != (int *)0x0) {
              piVar3 = FUN_00418130(piStack_20,(int *)&piStack_18);
              if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
                (*(code *)**(undefined4 **)*piVar3)();
              }
              if (local_28 != (int *)0x0) {
                (**(code **)(*local_28 + 4))();
              }
              local_28 = (int *)*piVar3;
              local_4._0_1_ = 7;
              if (piStack_18 != (int *)0x0) {
                (**(code **)(*piStack_18 + 4))();
              }
              piStack_18 = (int *)0x0;
            }
            local_10 = (int *)&stack0xffffffc0;
            World::removeObject(param_1,(undefined4 *)piVar5[2]);
            local_4._0_1_ = 4;
            if (piStack_20 != (int *)0x0) {
              (**(code **)(*piStack_20 + 4))();
            }
            piStack_20 = (int *)0x0;
            this = local_14;
          }
        }
        local_4._0_1_ = 3;
        if (local_24 != (int *)0x0) {
          (**(code **)(*local_24 + 4))();
        }
        local_24 = (int *)0x0;
      }
      piVar5 = (int *)*piVar5;
    } while (piVar5 != (int *)*(int *)((int)this + 0x14));
  }
  local_10 = (int *)&stack0xffffffc0;
  Level::findObject(local_1c,(int *)&local_2c,*(undefined4 **)((int)this + 8));
  local_4._0_1_ = 9;
  if ((local_2c != (int *)0x0) && (uVar4 = FUN_0043c2b0(local_2c,0x20), uVar4 == 0)) {
    iVar2 = (**(code **)(*local_2c + 8))();
    if (iVar2 == 0) {
      World::applyInventoryDelta(param_1,param_2,*(undefined4 **)((int)this + 8),1);
    }
    else {
      if (local_28 == (int *)0x0) {
        piVar5 = GLObject::getRoom(param_2,(int *)&local_14);
        local_4._0_1_ = 10;
        piVar5 = FUN_00418130((void *)*piVar5,(int *)&piStack_18);
        local_4._0_1_ = 0xb;
        if ((undefined4 *)*piVar5 != (undefined4 *)0x0) {
          (*(code *)**(undefined4 **)*piVar5)();
        }
        local_28 = (int *)*piVar5;
        local_4._0_1_ = 10;
        if (piStack_18 != (int *)0x0) {
          (**(code **)(*piStack_18 + 4))();
        }
        piStack_18 = (int *)0x0;
        local_4._0_1_ = 9;
        if (local_14 != (int *)0x0) {
          (**(code **)(*local_14 + 4))();
        }
      }
      piVar5 = local_2c;
      local_10 = local_2c;
      if (local_2c != (int *)0x0) {
        (**(code **)*local_2c)();
      }
      local_4._0_1_ = 0xc;
      GLObject::setPosition(piVar5,param_3);
      local_4._0_1_ = 9;
      if (piVar5 != (int *)0x0) {
        (**(code **)(*piVar5 + 4))();
      }
      World::placeObjectInRoom(param_1,*(undefined4 **)((int)this + 8),local_28);
      piVar5 = local_2c;
      puVar6 = *(undefined4 **)((int)this + 0xc);
      if (puVar6 != (undefined4 *)0x0) {
        iVar2 = 0;
        local_4._0_1_ = 0xd;
        local_10 = local_2c;
        if (local_2c != (int *)0x0) {
          (**(code **)*local_2c)();
        }
        local_4._0_1_ = 0xf;
        World::playAnimationIfChanged(piVar5,puVar6,iVar2);
        local_4._0_1_ = 9;
        if (piVar5 != (int *)0x0) {
          (**(code **)(*piVar5 + 4))();
        }
      }
    }
    cVar1 = Combination::isTrick((int)this);
    if (cVar1 != '\0') {
      World::playEventSfx(param_1,0);
    }
  }
  local_4._0_1_ = 3;
  if (local_2c != (int *)0x0) {
    (**(code **)(*local_2c + 4))();
  }
  local_2c = (int *)0x0;
  local_4._0_1_ = 2;
  if (local_28 != (int *)0x0) {
    (**(code **)(*local_28 + 4))();
  }
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  return;
}

// ===== 0x44a300  FUN_0044a300  (135 байт)
uint __thiscall FUN_0044a300(void *this,undefined4 *param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  int *piVar3;
  undefined4 *puVar2;
  
  puVar2 = *(undefined4 **)((int)this + 0x14);
  piVar3 = (int *)0x0;
  if (puVar2 != (undefined4 *)0x0) {
    piVar3 = (int *)*puVar2;
  }
  if (piVar3 != *(int **)((int)this + 0x14)) {
    do {
      bVar1 = wstring_equals((undefined4 *)piVar3[2],param_1);
      puVar2 = (undefined4 *)CONCAT31(extraout_var,bVar1);
      if (bVar1) {
        return CONCAT31(extraout_var,1);
      }
      piVar3 = (int *)*piVar3;
    } while (piVar3 != (int *)*(int *)((int)this + 0x14));
  }
  return (uint)puVar2 & 0xffffff00;
}

// ===== 0x44a390  FUN_0044a390  (120 байт)
undefined4 * FUN_0044a390(undefined4 param_1,undefined4 param_2,int *param_3)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048dcd1;
  local_10 = ExceptionList;
  puVar2 = operator_new(0x10);
  local_8 = 1;
  if (puVar2 != (undefined4 *)0x0) {
    *puVar2 = param_1;
    puVar2[1] = param_2;
    puVar1 = (undefined4 *)*param_3;
    puVar2[2] = puVar1;
    if (puVar1 != (undefined4 *)0x0) {
      (**(code **)*puVar1)();
    }
    *(char *)(puVar2 + 3) = (char)param_3[1];
  }
  return puVar2;
}

// ===== 0x44a408  FUN_0044a408  (21 байт)
void Catch_0044a408(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x44a420  FUN_0044a420  (171 байт)
void __thiscall FUN_0044a420(void *this,uint param_1)

{
  char *pcVar1;
  char *pcVar2;
  undefined1 local_50 [4];
  undefined1 local_4c;
  undefined4 local_3c;
  undefined4 local_38;
  undefined **local_34 [10];
  
  if (0x1fffffffU - *(int *)((int)this + 8) < param_1) {
    local_38 = 0xf;
    local_3c = 0;
    local_4c = 0;
    pcVar1 = "list<T> too long";
    do {
      pcVar2 = pcVar1;
      pcVar1 = pcVar2 + 1;
    } while (*pcVar2 != '\0');
    FUN_00404530(local_50,(undefined4 *)"list<T> too long",(uint)(pcVar2 + -0x4e0a64));
    FUN_00403fa0(local_34,local_50);
    local_34[0] = &PTR_FUN_004e5c64;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_34,&DAT_4f7ff4);
  }
  *(uint *)((int)this + 8) = *(int *)((int)this + 8) + param_1;
  return;
}

// ===== 0x44a4d0  Combination::init  (183 байт)  [high: Level_core_neighbor_ai.cpp:10168. L10168: ID +4 имя +8 анимация +0x0c список +0x10 wrong/trick +0x1c/+0x1d слой +0x20; схема 0x43d470 и 0x442fe0]
undefined4 * __thiscall
Combination::init(void *this,undefined4 param_1,undefined4 *param_2,undefined4 *param_3,
            undefined4 param_4,undefined1 param_5,undefined1 param_6)

{
  undefined4 uVar1;
  
  *(undefined ***)this = &PTR_LAB_004e6e78;
  *(undefined4 *)((int)this + 8) = 0;
  *(undefined4 *)((int)this + 0xc) = 0;
  uStack_3 = 0;
  uVar1 = FUN_00449d20();
  *(undefined4 *)((int)this + 0x14) = uVar1;
  *(undefined4 *)((int)this + 0x18) = 0;
  _local_4 = CONCAT31(uStack_3,4);
  *(undefined4 *)((int)this + 4) = param_1;
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
  }
  if (*(int **)((int)this + 8) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 8) + 4))();
  }
  *(undefined4 **)((int)this + 8) = param_2;
  if (param_3 != (undefined4 *)0x0) {
    (**(code **)*param_3)();
  }
  if (*(int **)((int)this + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0xc) + 4))();
  }
  *(undefined4 **)((int)this + 0xc) = param_3;
  *(undefined1 *)((int)this + 0x1d) = param_6;
  *(undefined1 *)((int)this + 0x1c) = param_5;
  *(undefined4 *)((int)this + 0x20) = param_4;
  return this;
}

// ===== 0x44a590  Combination::addIngredient  (150 байт)  [high: Level_core_neighbor_ai.cpp:10205. L10205: Добавляет имя и байт remove в список +0x10; вызов из 0x43f3d0; потребитель 0x449f80]
void __thiscall Combination::addIngredient(void *this,int *param_1,undefined1 param_2)

{
  int iVar1;
  undefined4 *puVar2;
  int *local_14;
  undefined1 local_10;
  
  local_14 = (int *)0x0;
  local_4._0_1_ = 1;
  local_4._1_3_ = 0;
  if (param_1 != (int *)0x0) {
    (**(code **)*param_1)();
  }
  iVar1 = *(int *)((int)this + 0x14);
  local_10 = param_2;
  local_14 = param_1;
  puVar2 = FUN_0044a390(iVar1,*(undefined4 *)(iVar1 + 4),(int *)&local_14);
  FUN_0044a420((void *)((int)this + 0x10),1);
  *(undefined4 **)(iVar1 + 4) = puVar2;
  *(undefined4 **)puVar2[1] = puVar2;
  if (param_1 != (int *)0x0) {
    (**(code **)(*param_1 + 4))();
  }
  return;
}

// ===== 0x44a630  FUN_0044a630  (31 байт)
undefined4 __thiscall FUN_0044a630(void *this,int *param_1)

{
  if ((*(int *)this == *param_1) && (*(int *)((int)this + 4) == param_1[1])) {
    return 1;
  }
  return 0;
}

// ===== 0x44a650  FUN_0044a650  (91 байт)
void __fastcall FUN_0044a650(int param_1)

{
  
  if (*(int **)(param_1 + 0x10) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x10) + 4))();
  }
  *(undefined4 *)(param_1 + 0x10) = 0;
  if (*(int **)(param_1 + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0xc) + 4))();
  }
  *(undefined4 *)(param_1 + 0xc) = 0;
  return;
}

// ===== 0x44a6b0  FUN_0044a6b0  (57 байт)
void FUN_0044a6b0(undefined4 *param_1)

{
  *param_1 = 0;
  return;
}

// ===== 0x44a710  ApproachJob::init  (154 байт)  [high: Level_core_neighbor_ai.cpp:10267. L10267: Флаг +4 и приоритет 2; цель +0x0c и продолжение +0x10; нули фаз +0x14/+0x15 для 0x44a7b0]
undefined4 * __thiscall
ApproachJob::init(void *this,undefined4 *param_1,undefined4 *param_2,undefined1 param_3)

{
  
  *(undefined1 *)((int)this + 4) = param_3;
  *(undefined4 *)((int)this + 8) = 2;
  *(undefined ***)this = &PTR_LAB_004e19d0;
  *(undefined4 *)((int)this + 0xc) = 0;
  *(undefined4 *)((int)this + 0x10) = 0;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0xc) + 4))();
  }
  *(undefined4 **)((int)this + 0xc) = param_1;
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
  }
  if (*(int **)((int)this + 0x10) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x10) + 4))();
  }
  *(undefined4 **)((int)this + 0x10) = param_2;
  *(undefined1 *)((int)this + 0x14) = 0;
  *(undefined1 *)((int)this + 0x15) = 0;
  return this;
}

// ===== 0x44a7b0  ApproachJob::run  (831 байт)  [high: Level_core_neighbor_ai.cpp:10297. L10297: 0x445aa0 определяет точку; 0x4757a0 даёт задание движения; при совпадении следует выход или продолжение]
uint __thiscall ApproachJob::run(void *this,void *param_1,void *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  int *piVar3;
  undefined4 uVar4;
  uint uVar5;
  int *piVar6;
  bool bVar7;
  char cVar8;
  int *local_34;
  int *local_30;
  int *local_2c;
  int *local_28;
  int *local_24;
  undefined1 *puStack_20;
  undefined1 *apuStack_1c [2];
  int local_14;
  int iStack_10;
  
  FUN_00418130(param_1,(int *)&local_2c);
  local_24 = (int *)&stack0xffffffb8;
  local_4._0_1_ = 2;
  puVar2 = Level::findGLObject(local_2c,&local_30,*(undefined4 **)((int)this + 0xc));
  local_4._0_1_ = 3;
  if ((local_30 == (int *)0x0) ||
     (puVar2 = (undefined4 *)CONCAT31((int3)((uint)puVar2 >> 8),*(char *)((int)this + 0x14)),
     *(char *)((int)this + 0x14) != '\0')) {
    local_4._0_1_ = 2;
    if (local_30 != (int *)0x0) {
      puVar2 = (undefined4 *)(**(code **)(*local_30 + 4))();
    }
LAB_0044aacc:
    local_30 = (int *)0x0;
    if (local_2c != (int *)0x0) {
      puVar2 = (undefined4 *)(**(code **)(*local_2c + 4))();
    }
    uVar5 = CONCAT31((int3)((uint)puVar2 >> 8),1);
  }
  else {
    GLObject::getRoom(local_30,(int *)&local_34);
    local_4._0_1_ = 4;
    piVar3 = FUN_00418130(param_2,(int *)&local_28);
    local_24 = (int *)&stack0xffffffb8;
    local_4._0_1_ = 5;
    uVar4 = GLObject::getHotspotPosition(local_30,&local_14,(undefined4 *)*piVar3);
    local_4._0_1_ = 4;
    if (local_28 != (int *)0x0) {
      uVar4 = (**(code **)(*local_28 + 4))();
    }
    piVar3 = (int *)CONCAT31((int3)((uint)uVar4 >> 8),*(char *)((int)this + 0x15));
    if (*(char *)((int)this + 0x15) == '\0') {
LAB_0044a9aa:
      puVar2 = (undefined4 *)CONCAT31((int3)((uint)piVar3 >> 8),*(char *)((int)this + 0x15));
      if (*(char *)((int)this + 0x15) != '\0') {
        local_4._0_1_ = 3;
        if (local_34 != (int *)0x0) {
          puVar2 = (undefined4 *)(**(code **)(*local_34 + 4))();
        }
        local_34 = (int *)0x0;
        local_4._0_1_ = 2;
        if (local_30 != (int *)0x0) {
          puVar2 = (undefined4 *)(**(code **)(*local_30 + 4))();
        }
        goto LAB_0044aacc;
      }
      cVar8 = '\x01';
      apuStack_1c[0] = &stack0xffffffb4;
      *(undefined1 *)((int)this + 0x15) = 1;
      piVar3 = &local_14;
      local_4._0_1_ = 6;
      piVar6 = FUN_00418130(local_34,(int *)&local_24);
      puStack_20 = &stack0xffffffac;
      local_4._0_1_ = 7;
      piVar3 = makeMoveToPointJob((int *)&local_28,*piVar6,piVar3);
      apuStack_1c[0] = &stack0xffffffb0;
      local_4._0_1_ = 10;
      uVar5 = Actor::queueJob(param_2,(int *)*piVar3,param_1,cVar8);
      local_4._0_1_ = 9;
      if (local_28 != (int *)0x0) {
        uVar5 = (**(code **)(*local_28 + 4))();
      }
      local_28 = (int *)0x0;
      local_4._0_1_ = 4;
      if (local_24 != (int *)0x0) {
        uVar5 = (**(code **)(*local_24 + 4))();
      }
    }
    else {
      piVar3 = GLObject::getRoom(param_2,(int *)&local_28);
      bVar7 = local_34 != (int *)*piVar3;
      piVar3 = (int *)0x0;
      if (local_28 != (int *)0x0) {
        piVar3 = (int *)(**(code **)(*local_28 + 4))();
      }
      if (((bVar7) || (piVar3 = (int *)GLObject::getPosition(param_2,apuStack_1c), local_14 != *piVar3)) ||
         (iStack_10 != piVar3[1])) goto LAB_0044a9aa;
      piVar3 = Actor::getUsedObjectName(param_2,(int *)&local_28);
      iVar1 = *piVar3;
      FUN_0044bb80((int *)&local_28);
      if (iVar1 == 0) {
        *(undefined1 *)((int)this + 0x14) = 1;
        uVar5 = 0;
        if (*(int *)((int)this + 0x10) != 0) {
          apuStack_1c[0] = &stack0xffffffb0;
          uVar5 = Actor::queueJob(param_2,*(int **)((int)this + 0x10),param_1,'\x01');
          if (*(int **)((int)this + 0x10) != (int *)0x0) {
            uVar5 = (**(code **)(**(int **)((int)this + 0x10) + 4))();
          }
          *(undefined4 *)((int)this + 0x10) = 0;
        }
      }
      else {
        cVar8 = '\0';
        puStack_20 = &stack0xffffffb4;
        local_4._0_1_ = 0xb;
        Actor::getUsedObjectName(param_2,(int *)&local_24);
        apuStack_1c[0] = &stack0xffffffb0;
        local_4._0_1_ = 0xc;
        piVar3 = makeLeaveJob((int *)&local_28);
        apuStack_1c[0] = &stack0xffffffb0;
        local_4._0_1_ = 0xf;
        Actor::queueJob(param_2,(int *)*piVar3,param_1,cVar8);
        local_4._0_1_ = 0xe;
        FUN_0044bb80((int *)&local_28);
        local_4._0_1_ = 4;
        uVar5 = FUN_0044bb80((int *)&local_24);
      }
    }
    local_4._0_1_ = 3;
    if (local_34 != (int *)0x0) {
      uVar5 = (**(code **)(*local_34 + 4))();
    }
    local_34 = (int *)0x0;
    local_4._0_1_ = 2;
    if (local_30 != (int *)0x0) {
      uVar5 = (**(code **)(*local_30 + 4))();
    }
    local_30 = (int *)0x0;
    if (local_2c != (int *)0x0) {
      uVar5 = (**(code **)(*local_2c + 4))();
    }
    uVar5 = uVar5 & 0xffffff00;
  }
  return uVar5;
}

// ===== 0x44aaf0  FUN_0044aaf0  (99 байт)
undefined4 * __thiscall
FUN_0044aaf0(void *this,undefined4 *param_1,int *param_2,undefined1 *param_3)

{
  undefined1 uVar1;
  
  uVar1 = *param_3;
  if (*param_2 != 0) {
    param_3 = (undefined1 *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&param_3,&DAT_4f8030);
  }
  param_3 = &stack0xfffffff0;
  ApproachJob::init(this,(undefined4 *)*param_1,(undefined4 *)0x0,uVar1);
  *(undefined ***)this = &PTR_FUN_004e19e8;
  *(undefined4 *)((int)this + 0x18) = 0;
  return this;
}

// ===== 0x44ab60  FUN_0044ab60  (117 байт)
undefined4 * __thiscall
FUN_0044ab60(void *this,undefined4 *param_1,int *param_2,undefined1 *param_3)

{
  void *this_00;
  undefined4 *puVar1;
  
  this_00 = operator_new(0x1c);
  if (this_00 == (void *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1 = FUN_0044aaf0(this_00,param_1,param_2,param_3);
  }
  *(undefined4 **)this = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return this;
}

// ===== 0x44abe0  FUN_0044abe0  (154 байт)
undefined4 * __thiscall
FUN_0044abe0(void *this,undefined4 *param_1,undefined4 *param_2,undefined1 *param_3)

{
  undefined4 *this_00;
  undefined4 *puVar1;
  
  this_00 = operator_new(0x1c);
  puVar1 = (undefined4 *)0x0;
  if (this_00 != (undefined4 *)0x0) {
    ApproachJob::init(this_00,(undefined4 *)*param_1,(undefined4 *)*param_2,*param_3);
    *this_00 = &PTR_FUN_004e19e8;
    this_00[6] = 0;
    puVar1 = this_00;
  }
  *(undefined4 **)this = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return this;
}

// ===== 0x44ac80  create_ApproachJob  (130 байт)  [high: Level_core_neighbor_ai.cpp:10511. L10511: Через 0x44ab60 и 0x44aaf0 создаёт задание без продолжения; GameBuild.h:0x434cc0 и NeighborPath.h:416]
int * __cdecl create_ApproachJob(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_10;
  
  piVar2 = FUN_0044ab60(&local_10,(undefined4 *)&stack0x00000008,(int *)&DAT_4e19cc,
                        &stack0x0000000c);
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

// ===== 0x44ad10  create_ApproachJobWithContinuation  (130 байт)  [high: Level_core_neighbor_ai.cpp:10533. L10533: Через 0x44abe0 и 0x44a710 запоминает задание +0x10 для исполнения в 0x44a7b0]
int * __cdecl create_ApproachJobWithContinuation(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_10;
  
  piVar2 = FUN_0044abe0(&local_10,(undefined4 *)&stack0x00000008,(undefined4 *)&stack0x0000000c,
                        &stack0x00000010);
  puVar1 = (undefined4 *)*piVar2;
  local_4._0_1_ = 3;
  *param_1 = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  return param_1;
}

// ===== 0x44ada0  FUN_0044ada0  (37 байт)
void __fastcall FUN_0044ada0(void *param_1)

{
  *(int *)((int)param_1 + 0x18) = *(int *)((int)param_1 + 0x18) + -1;
  if ((*(int *)((int)param_1 + 0x18) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_0044a650((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x44add0  FUN_0044add0  (5 байт)
void __fastcall thunk_FUN_0044a650(int param_1)

{
  undefined4 uStack_4;
  
  uStack_4 = 0;
  if (*(int **)(param_1 + 0x10) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x10) + 4))();
  }
  *(undefined4 *)(param_1 + 0x10) = 0;
  uStack_4 = 0xffffffff;
  if (*(int **)(param_1 + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0xc) + 4))();
  }
  *(undefined4 *)(param_1 + 0xc) = 0;
  return;
}

// ===== 0x44ade0  CombineJob::init  (57 байт)  [high: Level_core_neighbor_ai.cpp:10586. L10586: Приоритет 2; сохраняет ID +0x0c и точку +0x14; инициализирует фазы +0x1c и +0x1d для 0x44ae60]
void __thiscall CombineJob::init(void *this,undefined4 param_1,undefined4 *param_2)

{
  *(undefined1 *)((int)this + 4) = 1;
  *(undefined4 *)((int)this + 8) = 2;
  *(undefined ***)this = &PTR_LAB_004e1a00;
  *(undefined4 *)((int)this + 0x10) = 0;
  *(undefined4 *)((int)this + 0xc) = param_1;
  *(undefined4 *)((int)this + 0x14) = *param_2;
  *(undefined4 *)((int)this + 0x18) = param_2[1];
  *(undefined1 *)((int)this + 0x1c) = 0;
  *(undefined1 *)((int)this + 0x1d) = 0;
  return;
}

// ===== 0x44ae20  FUN_0044ae20  (57 байт)
void FUN_0044ae20(undefined4 *param_1)

{
  *param_1 = 0;
  return;
}

// ===== 0x44ae60  CombineJob::run  (1753 байт)  [medium: Level_core_neighbor_ai.cpp:10610. L10610: Ищет комбинацию и её компоненты; вызывает 0x449f80 и ставит задания laydown/use]
uint __thiscall CombineJob::run(void *this,void *param_1,void *param_2)

{
  int iVar1;
  undefined1 uVar2;
  int *piVar3;
  uint uVar4;
  int *piVar5;
  undefined4 *puVar6;
  int *local_38;
  int *local_34;
  int *local_30;
  int *local_2c;
  int *local_28;
  int *local_24;
  int *local_20;
  int *local_1c;
  int local_18;
  undefined1 *local_14;
  undefined1 *local_10;
  
  if (*(char *)((int)this + 0x1d) != '\0') {
    return CONCAT31((int3)((uint)ExceptionList >> 8),1);
  }
  FUN_00418130(param_1,(int *)&local_38);
  local_4._0_1_ = 2;
  Level::findCombination(local_38,(int *)&local_34);
  local_4._0_1_ = 3;
  uVar2 = (undefined1)local_4;
  local_4._0_1_ = 3;
  if (local_34 == (int *)0x0) {
    *(undefined1 *)((int)this + 0x1d) = 1;
    piVar3 = (int *)0x0;
    goto LAB_0044b4fa;
  }
  if (*(char *)((int)this + 0x1c) != '\0') {
    local_10 = &stack0xffffffa8;
    local_4._0_1_ = uVar2;
    Combination::apply(local_34,param_1,param_2,(undefined4 *)((int)this + 0x14));
    piVar3 = FUN_0042d7b0(local_34,(int *)&local_1c);
    local_10 = &stack0xffffffb0;
    local_4._0_1_ = 0x22;
    piVar3 = Level::findGLObject(local_38,&local_28,(undefined4 *)*piVar3);
    local_4._0_1_ = 0x24;
    if (local_1c != (int *)0x0) {
      piVar3 = (int *)(**(code **)(*local_1c + 4))();
    }
    local_1c = (int *)0x0;
    if (local_28 != (int *)0x0) {
      uVar4 = FUN_0043c2b0(local_28,0x10);
      piVar3 = (int *)0x0;
      if (uVar4 != 0) {
        FUN_00418130(local_28,(int *)&local_14);
        local_10 = &stack0xffffffb0;
        local_4._0_1_ = 0x25;
        FUN_004753e0((int *)&local_20);
        local_4._0_1_ = 0x27;
        FUN_0044bb80((int *)&local_14);
        local_10 = &stack0xffffffa8;
        Actor::queueJob(param_2,local_20,param_1,'\0');
        local_4._0_1_ = 0x24;
        piVar3 = (int *)FUN_0044bb80((int *)&local_20);
      }
    }
    *(undefined1 *)((int)this + 0x1d) = 1;
    local_4._0_1_ = 3;
    if (local_28 != (int *)0x0) {
      piVar3 = (int *)(**(code **)(*local_28 + 4))();
    }
    goto LAB_0044b4fa;
  }
  local_14 = &stack0xffffffb0;
  *(undefined1 *)((int)this + 0x1c) = 1;
  Combination::firstGLObjectName(local_34,(int *)&local_2c,local_38);
  local_14 = &stack0xffffffb0;
  local_4._0_1_ = 4;
  Combination::firstInventoryName(local_34,(int *)&local_30,local_38);
  local_14 = &stack0xffffffb0;
  local_4._0_1_ = 5;
  piVar3 = Combination::firstRoomName(local_34,(int *)&local_24,local_38);
  local_4._0_1_ = 6;
  uVar2 = (undefined1)local_4;
  local_4._0_1_ = 6;
  if (local_2c == (int *)0x0) {
    if (local_30 != (int *)0x0) {
      if (local_24 != (int *)0x0) {
        local_10 = &stack0xffffffa8;
        local_4._0_1_ = 0xf;
        puVar6 = STR_laydown;
        piVar3 = FUN_00418130(param_2,(int *)&local_14);
        local_10 = &stack0xffffffa4;
        local_4._0_1_ = 0x11;
        makeUseJob(&local_1c,(int *)*piVar3,puVar6);
        local_4._0_1_ = 0x13;
        FUN_0044bb80((int *)&local_14);
        goto LAB_0044b16d;
      }
      local_4._0_1_ = uVar2;
      piVar3 = FUN_0042d7b0(local_34,&local_18);
      local_10 = &stack0xffffffb0;
      local_4._0_1_ = 0x16;
      piVar3 = Level::findGLObject(local_38,&local_14,(undefined4 *)*piVar3);
      puVar6 = (undefined4 *)((int)this + 0x10);
      local_4._0_1_ = 0x17;
      RefSlot::assignRetaining(puVar6,piVar3);
      local_4._0_1_ = 0x16;
      FUN_0044bb80((int *)&local_14);
      local_4._0_1_ = 6;
      piVar3 = (int *)FUN_0044bb80(&local_18);
      if ((void *)*puVar6 != (void *)0x0) {
        uVar4 = FUN_0043c2b0((void *)*puVar6,0x20);
        piVar3 = (int *)0x0;
        if (uVar4 != 0) {
          local_28 = (int *)0x0;
          local_4._0_1_ = 0x18;
          piVar3 = Actor::getUsedObjectName(param_2,(int *)&local_14);
          iVar1 = *piVar3;
          FUN_0044bb80((int *)&local_14);
          if (iVar1 == 0) {
            RefSlot::assignRetaining(&local_28,(int *)&local_30);
          }
          else {
            local_10 = &stack0xffffffb0;
            local_4._0_1_ = 0x19;
            piVar3 = local_30;
            piVar5 = FUN_00413f70(&local_18,(short *)&DAT_4e18fc);
            local_10 = &stack0xffffffac;
            local_4._0_1_ = 0x1b;
            piVar3 = ActionRecord::makeActorKey(&local_14,(int *)*piVar5,piVar3);
            local_4._0_1_ = 0x1c;
            RefSlot::assignRetaining(&local_28,piVar3);
            local_4._0_1_ = 0x1b;
            FUN_0044bb80((int *)&local_14);
            local_4._0_1_ = 0x18;
            FUN_0044bb80(&local_18);
          }
          local_10 = &stack0xffffffa8;
          local_4._0_1_ = 0x1d;
          piVar3 = local_28;
          piVar5 = FUN_00418130((void *)*puVar6,(int *)&local_14);
          local_10 = &stack0xffffffa4;
          local_4._0_1_ = 0x1f;
          makeUseJob(&local_1c,(int *)*piVar5,piVar3);
          local_4._0_1_ = 0x21;
          FUN_0044bb80((int *)&local_14);
          local_10 = &stack0xffffffa8;
          Actor::queueJob(param_2,local_1c,param_1,'\x01');
          local_4._0_1_ = 0x18;
          FUN_0044bb80((int *)&local_1c);
          local_4._0_1_ = 6;
          piVar3 = (int *)FUN_0044bb80((int *)&local_28);
        }
      }
    }
  }
  else {
    local_10 = &stack0xffffffb0;
    if (local_30 == (int *)0x0) {
      local_4._0_1_ = uVar2;
      piVar3 = Level::findGLObject(local_38,&local_14,local_2c);
      local_4._0_1_ = 0x14;
      RefSlot::assignRetaining((void *)((int)this + 0x10),piVar3);
      local_4._0_1_ = 6;
      FUN_0044bb80((int *)&local_14);
      local_10 = &stack0xffffffa4;
      makeUseJob(&local_1c,local_2c,STR_use);
      local_4._0_1_ = 0x15;
LAB_0044b16d:
      local_10 = &stack0xffffffa8;
      Actor::queueJob(param_2,local_1c,param_1,'\x01');
      local_4._0_1_ = 6;
      piVar3 = (int *)FUN_0044bb80((int *)&local_1c);
    }
    else {
      local_14 = &stack0xffffffb0;
      Level::findInventoryObject(local_38,&local_1c,local_30);
      local_14 = &stack0xffffffb0;
      local_4._0_1_ = 7;
      piVar3 = Level::findGLObject(local_38,&local_28,local_2c);
      local_4._0_1_ = 8;
      RefSlot::assignRetaining((void *)((int)this + 0x10),piVar3);
      local_4._0_1_ = 7;
      FUN_0044bb80((int *)&local_28);
      local_28 = (int *)0x0;
      local_4._0_1_ = 9;
      uVar4 = FUN_0043c2b0(local_1c,0x80);
      if (uVar4 == 0) {
LAB_0044b05e:
        RefSlot::assignRetaining(&local_28,(int *)&local_30);
      }
      else {
        piVar3 = Actor::getUsedObjectName(param_2,&local_18);
        iVar1 = *piVar3;
        FUN_0044bb80(&local_18);
        if (iVar1 == 0) goto LAB_0044b05e;
        local_10 = &stack0xffffffb0;
        local_4._0_1_ = 10;
        piVar3 = local_30;
        piVar5 = FUN_00413f70((int *)&local_14,(short *)&DAT_4e18fc);
        local_10 = &stack0xffffffac;
        local_4._0_1_ = 0xc;
        piVar3 = ActionRecord::makeActorKey(&local_18,(int *)*piVar5,piVar3);
        local_4._0_1_ = 0xd;
        RefSlot::assignRetaining(&local_28,piVar3);
        local_4._0_1_ = 0xc;
        FUN_0044bb80(&local_18);
        local_4._0_1_ = 9;
        FUN_0044bb80((int *)&local_14);
      }
      local_10 = &stack0xffffffa4;
      makeUseJob(&local_20,local_2c,local_28);
      local_10 = &stack0xffffffa8;
      local_4._0_1_ = 0xe;
      Actor::queueJob(param_2,local_20,param_1,'\x01');
      local_4._0_1_ = 9;
      FUN_0044bb80((int *)&local_20);
      local_4._0_1_ = 7;
      FUN_0044bb80((int *)&local_28);
      local_4._0_1_ = 6;
      piVar3 = (int *)FUN_0044bb80((int *)&local_1c);
    }
  }
  local_4._0_1_ = 5;
  if (local_24 != (int *)0x0) {
    piVar3 = (int *)(**(code **)(*local_24 + 4))();
  }
  local_24 = (int *)0x0;
  local_4._0_1_ = 4;
  if (local_30 != (int *)0x0) {
    piVar3 = (int *)(**(code **)(*local_30 + 4))();
  }
  local_30 = (int *)0x0;
  local_4._0_1_ = 3;
  if (local_2c != (int *)0x0) {
    piVar3 = (int *)(**(code **)(*local_2c + 4))();
  }
LAB_0044b4fa:
  local_4._0_1_ = 2;
  if (local_34 != (int *)0x0) {
    piVar3 = (int *)(**(code **)(*local_34 + 4))();
  }
  local_34 = (int *)0x0;
  if (local_38 != (int *)0x0) {
    piVar3 = (int *)(**(code **)(*local_38 + 4))();
  }
  return (uint)piVar3 & 0xffffff00;
}

// ===== 0x44b540  create_CombineJob  (165 байт)  [high: Level_core_neighbor_ai.cpp:10859. L10859: Выделяет 0x24 байта и инициализирует 0x44ade0; вызовы из 0x4364f0 и 0x4366e0]
undefined4 * __cdecl create_CombineJob(undefined4 *param_1,undefined4 param_2,undefined4 *param_3)

{
  int *this;
  
  this = operator_new(0x24);
  if (this == (int *)0x0) {
    this = (int *)0x0;
  }
  else {
    CombineJob::init(this,param_2,param_3);
    *this = (int)&PTR_FUN_004e1a18;
    this[8] = 0;
  }
  if (this != (int *)0x0) {
    (**(code **)*this)();
  }
  *param_1 = this;
  if (this != (int *)0x0) {
    (**(code **)*this)();
  }
  if (this != (int *)0x0) {
    (**(code **)(*this + 4))();
  }
  return param_1;
}

// ===== 0x44b5f0  FUN_0044b5f0  (37 байт)
void __fastcall FUN_0044b5f0(void *param_1)

{
  *(int *)((int)param_1 + 0x20) = *(int *)((int)param_1 + 0x20) + -1;
  if ((*(int *)((int)param_1 + 0x20) == 0) && (param_1 != (void *)0x0)) {
    FUN_0044b620((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x44b620  FUN_0044b620  (24 байт)
void __fastcall FUN_0044b620(int param_1)

{
  if (*(int **)(param_1 + 0x10) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x10) + 4))();
  }
  *(undefined4 *)(param_1 + 0x10) = 0;
  return;
}

// ===== 0x44b640  FUN_0044b640  (91 байт)
void __fastcall FUN_0044b640(int param_1)

{
  
  if (*(int **)(param_1 + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x18) + 4))();
  }
  *(undefined4 *)(param_1 + 0x18) = 0;
  if (*(int **)(param_1 + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0xc) + 4))();
  }
  *(undefined4 *)(param_1 + 0xc) = 0;
  return;
}

// ===== 0x44b6a0  GoToThenJob::init  (166 байт)  [high: Level_core_neighbor_ai.cpp:10926. L10926: Приоритет 2; имя комнаты +0x0c позиция +0x10 и продолжение +0x18; фазы 0x44b750]
undefined4 * __thiscall
GoToThenJob::init(void *this,undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  
  *(undefined1 *)((int)this + 4) = 1;
  *(undefined4 *)((int)this + 8) = 2;
  *(undefined ***)this = &PTR_LAB_004e1a30;
  *(undefined4 *)((int)this + 0xc) = 0;
  *(undefined4 *)((int)this + 0x18) = 0;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0xc) + 4))();
  }
  *(undefined4 **)((int)this + 0xc) = param_1;
  *(undefined4 *)((int)this + 0x10) = *param_2;
  *(undefined4 *)((int)this + 0x14) = param_2[1];
  if (param_3 != (undefined4 *)0x0) {
    (**(code **)*param_3)();
  }
  if (*(int **)((int)this + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x18) + 4))();
  }
  *(undefined4 **)((int)this + 0x18) = param_3;
  *(undefined1 *)((int)this + 0x1c) = 0;
  *(undefined1 *)((int)this + 0x1d) = 0;
  return this;
}

// ===== 0x44b750  GoToThenJob::run  (504 байт)  [high: Level_core_neighbor_ai.cpp:10958. L10958: Сверяет комнату и точную позицию; один раз ставит 0x4757a0; на месте исполняет продолжение из +0x18]
uint __thiscall GoToThenJob::run(void *this,void *param_1,void *param_2)

{
  bool bVar1;
  int *piVar2;
  undefined3 uVar5;
  undefined3 extraout_var;
  undefined4 uVar3;
  uint uVar4;
  char cVar6;
  int *local_24;
  int *local_20;
  int *local_1c;
  undefined1 *puStack_18;
  undefined1 *local_14 [2];
  
  piVar2 = FUN_00418130(param_1,(int *)&local_20);
  uVar5 = (undefined3)((uint)piVar2 >> 8);
  local_4._0_1_ = 2;
  if (*(char *)((int)this + 0x1c) != '\0') {
    if (local_20 != (int *)0x0) {
      (**(code **)(*local_20 + 4))();
      uVar5 = extraout_var;
    }
    return CONCAT31(uVar5,1);
  }
  local_1c = (int *)&stack0xffffffc8;
  Level::findRoom(local_20,(int *)&local_24,*(undefined4 **)((int)this + 0xc));
  local_4._0_1_ = 3;
  piVar2 = GLObject::getRoom(param_2,(int *)&local_1c);
  if (local_24 == (int *)*piVar2) {
    piVar2 = (int *)GLObject::getPosition(param_2,local_14);
    if ((*(int *)((int)this + 0x10) == *piVar2) && (*(int *)((int)this + 0x14) == piVar2[1])) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    piVar2 = (int *)0x0;
    if (bVar1) {
      bVar1 = false;
      goto LAB_0044b81a;
    }
  }
  bVar1 = true;
LAB_0044b81a:
  local_4._0_1_ = 3;
  if (local_1c != (int *)0x0) {
    piVar2 = (int *)(**(code **)(*local_1c + 4))();
  }
  if (bVar1) {
    uVar3 = CONCAT31((int3)((uint)piVar2 >> 8),*(char *)((int)this + 0x1d));
    if (*(char *)((int)this + 0x1d) != '\0') {
      local_4._0_1_ = 2;
      if (local_24 != (int *)0x0) {
        uVar3 = (**(code **)(*local_24 + 4))();
      }
      local_24 = (int *)0x0;
      if (local_20 != (int *)0x0) {
        uVar3 = (**(code **)(*local_20 + 4))();
      }
      return CONCAT31((int3)((uint)uVar3 >> 8),1);
    }
    cVar6 = '\x01';
    puStack_18 = &stack0xffffffc4;
    *(undefined1 *)((int)this + 0x1d) = 1;
    local_14[0] = &stack0xffffffbc;
    local_4._0_1_ = 5;
    piVar2 = makeMoveToPointJob((int *)&local_1c,*(undefined4 *)((int)this + 0xc),
                          (undefined4 *)((int)this + 0x10));
    local_14[0] = &stack0xffffffc0;
    local_4._0_1_ = 7;
    uVar4 = Actor::queueJob(param_2,(int *)*piVar2,param_1,cVar6);
    local_4._0_1_ = 3;
    if (local_1c != (int *)0x0) {
      uVar4 = (**(code **)(*local_1c + 4))();
    }
  }
  else {
    *(undefined1 *)((int)this + 0x1c) = 1;
    uVar4 = 0;
    if (*(int *)((int)this + 0x18) != 0) {
      local_14[0] = &stack0xffffffc0;
      uVar4 = Actor::queueJob(param_2,*(int **)((int)this + 0x18),param_1,'\x01');
      if (*(int **)((int)this + 0x18) != (int *)0x0) {
        uVar4 = (**(code **)(**(int **)((int)this + 0x18) + 4))();
      }
      *(undefined4 *)((int)this + 0x18) = 0;
    }
  }
  local_4._0_1_ = 2;
  if (local_24 != (int *)0x0) {
    uVar4 = (**(code **)(*local_24 + 4))();
  }
  local_24 = (int *)0x0;
  if (local_20 != (int *)0x0) {
    uVar4 = (**(code **)(*local_20 + 4))();
  }
  return uVar4 & 0xffffff00;
}

// ===== 0x44b950  GoToThenJob::allocateRef  (156 байт)  [high: Level_core_neighbor_ai.cpp:11060. L11060: Выделяет 0x24 байта с vtable 0x4e1a48 и вызывает 0x44b6a0 по запросу 0x44b9f0]
undefined4 * __thiscall
GoToThenJob::allocateRef(void *this,undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x24);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    GoToThenJob::init(this_00,(undefined4 *)*param_1,param_2,(undefined4 *)*param_3);
    *this_00 = &PTR_FUN_004e1a48;
    this_00[8] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x44b9f0  create_GoToThenJob  (130 байт)  [high: Level_core_neighbor_ai.cpp:11083. L11083: Оборачивает ссылку из 0x44b950; используется для подхода к Woody в 0x4782c0]
int * __cdecl create_GoToThenJob(int *param_1,undefined4 param_2,undefined4 *param_3)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_10;
  
  piVar2 = GoToThenJob::allocateRef(&local_10,&param_2,param_3,(undefined4 *)&stack0x00000010);
  puVar1 = (undefined4 *)*piVar2;
  local_4._0_1_ = 3;
  *param_1 = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  return param_1;
}

// ===== 0x44ba80  FUN_0044ba80  (37 байт)
void __fastcall FUN_0044ba80(void *param_1)

{
  *(int *)((int)param_1 + 0x20) = *(int *)((int)param_1 + 0x20) + -1;
  if ((*(int *)((int)param_1 + 0x20) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_0044b640((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x44bab0  FUN_0044bab0  (5 байт)
void __fastcall thunk_FUN_0044b640(int param_1)

{
  undefined4 uStack_4;
  
  uStack_4 = 0;
  if (*(int **)(param_1 + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x18) + 4))();
  }
  *(undefined4 *)(param_1 + 0x18) = 0;
  uStack_4 = 0xffffffff;
  if (*(int **)(param_1 + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0xc) + 4))();
  }
  *(undefined4 *)(param_1 + 0xc) = 0;
  return;
}

// ===== 0x44bac0  FUN_0044bac0  (18 байт)
void __thiscall FUN_0044bac0(void *this,undefined4 *param_1)

{
  *param_1 = *(undefined4 *)((int)this + 0x14);
  param_1[1] = *(undefined4 *)((int)this + 0x18);
  return;
}

// ===== 0x44bae0  FUN_0044bae0  (18 байт)
void __thiscall FUN_0044bae0(void *this,undefined4 *param_1)

{
  *param_1 = *(undefined4 *)((int)this + 0x1c);
  param_1[1] = *(undefined4 *)((int)this + 0x20);
  return;
}

// ===== 0x44bb00  FUN_0044bb00  (114 байт)
void __fastcall FUN_0044bb00(int param_1)

{
  
  if (*(int **)(param_1 + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0xc) + 4))();
  }
  *(undefined4 *)(param_1 + 0xc) = 0;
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

// ===== 0x44bb80  FUN_0044bb80  (22 байт)
void __fastcall FUN_0044bb80(int *param_1)

{
  if ((int *)*param_1 != (int *)0x0) {
    (**(code **)(*(int *)*param_1 + 4))();
  }
  *param_1 = 0;
  return;
}

// ===== 0x44bba0  FUN_0044bba0  (114 байт)
undefined4 * FUN_0044bba0(undefined4 param_1,undefined4 param_2,int *param_3)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048e171;
  local_10 = ExceptionList;
  puVar2 = operator_new(0xc);
  local_8 = 1;
  if (puVar2 != (undefined4 *)0x0) {
    *puVar2 = param_1;
    puVar2[1] = param_2;
    puVar1 = (undefined4 *)*param_3;
    puVar2[2] = puVar1;
    if (puVar1 != (undefined4 *)0x0) {
      (**(code **)*puVar1)();
    }
  }
  return puVar2;
}

// ===== 0x44bc12  FUN_0044bc12  (21 байт)
void Catch_0044bc12(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x44bc30  FUN_0044bc30  (176 байт)
int * __thiscall FUN_0044bc30(void *this,int *param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  void **ppvVar2;
  bool bVar3;
  undefined4 *puVar4;
  
  if (*(undefined4 **)((int)this + 0xc) == (undefined4 *)0x0) {
    puVar4 = (undefined4 *)0x0;
  }
  else {
    puVar4 = (undefined4 *)**(undefined4 **)((int)this + 0xc);
  }
  puVar1 = *(undefined4 **)((int)this + 0xc);
  ppvVar2 = &local_c;
  while( true ) {
    if (puVar4 == puVar1) {
      *param_1 = 0;
      return param_1;
    }
    bVar3 = wstring_equals(*(undefined4 **)(puVar4[2] + 4),param_2);
    if (bVar3) break;
    puVar4 = (undefined4 *)*puVar4;
    ppvVar2 = ExceptionList;
  }
  puVar4 = (undefined4 *)puVar4[2];
  *param_1 = (int)puVar4;
  if (puVar4 != (undefined4 *)0x0) {
    (**(code **)*puVar4)();
  }
  return param_1;
}

// ===== 0x44bce0  FUN_0044bce0  (176 байт)
int * __thiscall FUN_0044bce0(void *this,int *param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  void **ppvVar2;
  bool bVar3;
  undefined4 *puVar4;
  
  if (*(undefined4 **)((int)this + 0xc) == (undefined4 *)0x0) {
    puVar4 = (undefined4 *)0x0;
  }
  else {
    puVar4 = (undefined4 *)**(undefined4 **)((int)this + 0xc);
  }
  puVar1 = *(undefined4 **)((int)this + 0xc);
  ppvVar2 = &local_c;
  while( true ) {
    if (puVar4 == puVar1) {
      *param_1 = 0;
      return param_1;
    }
    bVar3 = wstring_equals(*(undefined4 **)(puVar4[2] + 8),param_2);
    if (bVar3) break;
    puVar4 = (undefined4 *)*puVar4;
    ppvVar2 = ExceptionList;
  }
  puVar4 = (undefined4 *)puVar4[2];
  *param_1 = (int)puVar4;
  if (puVar4 != (undefined4 *)0x0) {
    (**(code **)*puVar4)();
  }
  return param_1;
}

// ===== 0x44bd90  FUN_0044bd90  (37 байт)
void __fastcall FUN_0044bd90(void *param_1)

{
  *(int *)((int)param_1 + 0x14) = *(int *)((int)param_1 + 0x14) + -1;
  if ((*(int *)((int)param_1 + 0x14) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_0044bb00((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x44bdc0  FUN_0044bdc0  (5 байт)
void __fastcall thunk_FUN_0044bb00(int param_1)

{
  uint uStack_4;
  
  uStack_4 = 1;
  if (*(int **)(param_1 + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0xc) + 4))();
  }
  *(undefined4 *)(param_1 + 0xc) = 0;
  uStack_4 = uStack_4 & 0xffffff00;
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

// ===== 0x44bdd0  FUN_0044bdd0  (171 байт)
void __thiscall FUN_0044bdd0(void *this,uint param_1)

{
  char *pcVar1;
  char *pcVar2;
  undefined1 local_50 [4];
  undefined1 local_4c;
  undefined4 local_3c;
  undefined4 local_38;
  undefined **local_34 [10];
  
  if (0x3fffffffU - *(int *)((int)this + 8) < param_1) {
    local_38 = 0xf;
    local_3c = 0;
    local_4c = 0;
    pcVar1 = "list<T> too long";
    do {
      pcVar2 = pcVar1;
      pcVar1 = pcVar2 + 1;
    } while (*pcVar2 != '\0');
    FUN_00404530(local_50,(undefined4 *)"list<T> too long",(uint)(pcVar2 + -0x4e0a64));
    FUN_00403fa0(local_34,local_50);
    local_34[0] = &PTR_FUN_004e5c64;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_34,&DAT_4f7ff4);
  }
  *(uint *)((int)this + 8) = *(int *)((int)this + 8) + param_1;
  return;
}

// ===== 0x44be80  Room::init  (161 байт)  [high: Level_core_neighbor_ai.cpp:11359. L11359: Имя +4 и список соседей +8; границы пути +0x14 и +0x1c по цепочке 0x442e60 → 0x442cd0]
undefined4 * __thiscall
Room::init(void *this,undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  undefined4 uVar1;
  
  *(undefined ***)this = &PTR_LAB_004e6e78;
  *(undefined4 *)((int)this + 4) = 0;
  uStack_3 = 0;
  uVar1 = FUN_00441090();
  *(undefined4 *)((int)this + 0xc) = uVar1;
  *(undefined4 *)((int)this + 0x10) = 0;
  _local_4 = CONCAT31(uStack_3,2);
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 4) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 4) + 4))();
  }
  *(undefined4 **)((int)this + 4) = param_1;
  *(undefined4 *)((int)this + 0x14) = *param_2;
  *(undefined4 *)((int)this + 0x18) = param_2[1];
  *(undefined4 *)((int)this + 0x1c) = *param_3;
  *(undefined4 *)((int)this + 0x20) = param_3[1];
  return this;
}

// ===== 0x44bf30  Room::addNeighborLink  (296 байт)  [high: Level_core_neighbor_ai.cpp:11387. L11387: 0x43eca0 передаёт имя соседней комнаты дверь входа дверь выхода и стоимость; создаётся запись 0x18 байт]
void __thiscall
Room::addNeighborLink(void *this,undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,int param_4)

{
  int iVar1;
  int *piVar2;
  undefined4 *puVar3;
  int *local_14;
  int *local_10;
  
  piVar2 = operator_new(0x18);
  if (piVar2 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2[1] = 0;
    piVar2[2] = 0;
    piVar2[3] = 0;
    *piVar2 = (int)&PTR_FUN_004e1a60;
    piVar2[5] = 0;
  }
  local_10 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  local_4._0_1_ = 3;
  local_14 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if ((int *)piVar2[1] != (int *)0x0) {
    (**(code **)(*(int *)piVar2[1] + 4))();
  }
  piVar2[1] = (int)param_1;
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
  }
  if ((int *)piVar2[2] != (int *)0x0) {
    (**(code **)(*(int *)piVar2[2] + 4))();
  }
  piVar2[2] = (int)param_2;
  if (param_3 != (undefined4 *)0x0) {
    (**(code **)*param_3)();
  }
  if ((int *)piVar2[3] != (int *)0x0) {
    (**(code **)(*(int *)piVar2[3] + 4))();
  }
  piVar2[3] = (int)param_3;
  piVar2[4] = param_4;
  iVar1 = *(int *)((int)this + 0xc);
  puVar3 = FUN_0044bba0(iVar1,*(undefined4 *)(iVar1 + 4),(int *)&local_14);
  FUN_0044bdd0((void *)((int)this + 8),1);
  *(undefined4 **)(iVar1 + 4) = puVar3;
  *(undefined4 **)puVar3[1] = puVar3;
  (**(code **)(*piVar2 + 4))();
  return;
}

// ===== 0x44c060  Room::appendNeighborLinks  (89 байт)  [high: Level_core_neighbor_ai.cpp:11452. L11452: Копирует ссылки связей из списка с головой +0x0c в выходной список поиска 0x4471a0]
void __thiscall Room::appendNeighborLinks(void *this,void *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  if (*(undefined4 **)((int)this + 0xc) == (undefined4 *)0x0) {
    puVar4 = (undefined4 *)0x0;
  }
  else {
    puVar4 = (undefined4 *)**(undefined4 **)((int)this + 0xc);
  }
  puVar1 = *(undefined4 **)((int)this + 0xc);
  for (; puVar4 != puVar1; puVar4 = (undefined4 *)*puVar4) {
    iVar2 = *(int *)((int)param_1 + 4);
    puVar3 = FUN_0044bba0(iVar2,*(undefined4 *)(iVar2 + 4),puVar4 + 2);
    FUN_0044bdd0(param_1,1);
    *(undefined4 **)(iVar2 + 4) = puVar3;
    *(undefined4 **)puVar3[1] = puVar3;
  }
  return;
}

// ===== 0x44c0c0  InventoryObject::getImage  (284 байт)  [high: Level_core_neighbor_ai.cpp:11478. L11478: Читает карту +0x18 с нулевым результатом при промахе; 0x437ac0 запрашивает down и hover]
int * __thiscall InventoryObject::getImage(void *this,int *param_1,undefined4 *param_2)

{
  int *piVar1;
  bool bVar2;
  int *piVar3;
  int **ppiVar4;
  int *local_1c;
  int *local_18;
  undefined4 local_14;
  int *local_10;
  
  local_14 = 0;
  local_10 = (int *)&stack0xffffffd0;
  piVar3 = FUN_00410b70(&local_1c,param_2);
  local_18 = StringWordMap::lowerBound((void *)((int)this + 0x18),piVar3);
  if (local_18 != *(int **)((int)this + 0x1c)) {
    local_10 = (int *)&stack0xffffffcc;
    bVar2 = FUN_004137e0((undefined4 *)*piVar3,(undefined4 *)local_18[3]);
    if (!bVar2) {
      ppiVar4 = &local_18;
      goto LAB_0044c151;
    }
  }
  local_10 = *(int **)((int)this + 0x1c);
  ppiVar4 = &local_10;
LAB_0044c151:
  piVar3 = *ppiVar4;
  local_4._0_1_ = 1;
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  bVar2 = piVar3 == *(int **)((int)this + 0x1c);
  local_1c = (int *)0x0;
  if (bVar2) {
    local_18 = (int *)0x0;
    ppiVar4 = &local_18;
    local_4._0_1_ = 3;
    local_14 = 1;
  }
  else {
    ppiVar4 = (int **)(piVar3 + 4);
  }
  piVar1 = local_18;
  piVar3 = *ppiVar4;
  *param_1 = (int)piVar3;
  if (piVar3 != (int *)0x0) {
    (**(code **)*piVar3)();
  }
  if ((bVar2) && (local_14 = 2, piVar1 != (int *)0x0)) {
    (**(code **)(*piVar1 + 4))();
  }
  return param_1;
}

// ===== 0x44c1e0  InventoryObject::setImage  (136 байт)  [high: Level_core_neighbor_ai.cpp:11534. L11534: Записывает ссылку по ключу в +0x18; парная 0x44c0c0 и вызов из 0x43f310]
void __thiscall InventoryObject::setImage(void *this,undefined4 *param_1,undefined4 *param_2)

{
  int *piVar1;
  int *local_10;
  
  local_10 = (int *)&stack0xffffffe4;
  piVar1 = FUN_00410b70(&local_10,param_1);
  piVar1 = (int *)StringRefMap::getOrInsert((void *)((int)this + 0x18),piVar1);
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
  }
  if ((int *)*piVar1 != (int *)0x0) {
    (**(code **)(*(int *)*piVar1 + 4))();
  }
  *piVar1 = (int)param_2;
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  return;
}

// ===== 0x44c270  InventoryObject::init  (139 байт)  [high: Level_core_neighbor_ai.cpp:11557. L11557: Базовая часть 0x43c3b0 и пустая карта изображений +0x18 для 0x44c0c0 и 0x44c1e0; вызов 0x443530]
undefined4 * __thiscall InventoryObject::init(void *this,undefined4 *param_1)

{
  int iVar1;
  
  FUN_0043c3b0(this,param_1);
  *(undefined ***)this = &PTR_LAB_004e1a68;
  *(undefined1 *)((int)this + 0x18) = param_1._0_1_;
  iVar1 = TreeNode::allocate24();
  *(int *)((int)this + 0x1c) = iVar1;
  *(undefined1 *)(iVar1 + 0x15) = 1;
  *(int *)(*(int *)((int)this + 0x1c) + 4) = *(int *)((int)this + 0x1c);
  *(undefined4 *)*(undefined4 *)((int)this + 0x1c) = *(undefined4 *)((int)this + 0x1c);
  *(int *)(*(int *)((int)this + 0x1c) + 8) = *(int *)((int)this + 0x1c);
  *(undefined4 *)((int)this + 0x20) = 0;
  return this;
}

// ===== 0x44c300  FUN_0044c300  (114 байт)
void __fastcall FUN_0044c300(int param_1)

{
  
  if (*(int **)(param_1 + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0xc) + 4))();
  }
  *(undefined4 *)(param_1 + 0xc) = 0;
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

// ===== 0x44c380  FUN_0044c380  (214 байт)
void __fastcall FUN_0044c380(int param_1)

{
  
  if (*(int **)(param_1 + 0x20) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x20) + 4))();
  }
  *(undefined4 *)(param_1 + 0x20) = 0;
  local_4._0_1_ = 5;
  if (*(int **)(param_1 + 0x1c) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x1c) + 4))();
  }
  *(undefined4 *)(param_1 + 0x1c) = 0;
  local_4._0_1_ = 4;
  if (*(int **)(param_1 + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x18) + 4))();
  }
  *(undefined4 *)(param_1 + 0x18) = 0;
  local_4._0_1_ = 3;
  if (*(int **)(param_1 + 0x14) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x14) + 4))();
  }
  *(undefined4 *)(param_1 + 0x14) = 0;
  local_4._0_1_ = 2;
  if (*(int **)(param_1 + 0x10) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x10) + 4))();
  }
  *(undefined4 *)(param_1 + 0x10) = 0;
  local_4._0_1_ = 1;
  if (*(int **)(param_1 + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0xc) + 4))();
  }
  *(undefined4 *)(param_1 + 0xc) = 0;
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

// ===== 0x44c460  FUN_0044c460  (91 байт)
void __fastcall FUN_0044c460(int param_1)

{
  
  if (*(int **)(param_1 + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0xc) + 4))();
  }
  *(undefined4 *)(param_1 + 0xc) = 0;
  if (*(int **)(param_1 + 8) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 8) + 4))();
  }
  *(undefined4 *)(param_1 + 8) = 0;
  return;
}

// ===== 0x44c4c0  FUN_0044c4c0  (91 байт)
void __fastcall FUN_0044c4c0(int param_1)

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

// ===== 0x44c520  FUN_0044c520  (78 байт)
void __cdecl FUN_0044c520(undefined4 *param_1,int *param_2,int *param_3,int *param_4)

{
  int *piVar1;
  
  if (param_2 == param_3) {
    *param_1 = param_4;
    return;
  }
  do {
    piVar1 = param_3 + -1;
    param_3 = param_3 + -1;
    param_4 = param_4 + -1;
    if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar1)();
    }
    if ((int *)*param_4 != (int *)0x0) {
      (**(code **)(*(int *)*param_4 + 4))();
    }
    *param_4 = *param_3;
  } while (param_3 != param_2);
  *param_1 = param_4;
  return;
}

// ===== 0x44c570  FUN_0044c570  (68 байт)
void FUN_0044c570(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x174))();
  return;
}

// ===== 0x44c5c0  FUN_0044c5c0  (68 байт)
void FUN_0044c5c0(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x15c))();
  return;
}

// ===== 0x44c610  FUN_0044c610  (68 байт)
void FUN_0044c610(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x150))();
  return;
}

// ===== 0x44c660  FUN_0044c660  (68 байт)
void FUN_0044c660(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x14c))();
  return;
}

// ===== 0x44c6b0  FUN_0044c6b0  (68 байт)
void FUN_0044c6b0(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x148))();
  return;
}

// ===== 0x44c700  FUN_0044c700  (68 байт)
void FUN_0044c700(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x144))();
  return;
}

// ===== 0x44c750  FUN_0044c750  (68 байт)
void FUN_0044c750(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x140))();
  return;
}

// ===== 0x44c7a0  FUN_0044c7a0  (68 байт)
void FUN_0044c7a0(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x13c))();
  return;
}

// ===== 0x44c7f0  FUN_0044c7f0  (65 байт)
void FUN_0044c7f0(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x74))();
  return;
}

// ===== 0x44c840  FUN_0044c840  (68 байт)
void FUN_0044c840(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x130))();
  return;
}

// ===== 0x44c890  FUN_0044c890  (68 байт)
void FUN_0044c890(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 300))();
  return;
}

// ===== 0x44c8e0  FUN_0044c8e0  (68 байт)
void FUN_0044c8e0(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x128))();
  return;
}

// ===== 0x44c930  FUN_0044c930  (68 байт)
void FUN_0044c930(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x124))();
  return;
}

// ===== 0x44c980  FUN_0044c980  (68 байт)
void FUN_0044c980(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x120))();
  return;
}

// ===== 0x44c9d0  FUN_0044c9d0  (68 байт)
void FUN_0044c9d0(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x11c))();
  return;
}

// ===== 0x44ca20  FUN_0044ca20  (68 байт)
void FUN_0044ca20(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x114))();
  return;
}

// ===== 0x44ca70  FUN_0044ca70  (68 байт)
void FUN_0044ca70(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x110))();
  return;
}

// ===== 0x44cac0  FUN_0044cac0  (68 байт)
void FUN_0044cac0(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x10c))();
  return;
}

// ===== 0x44cb10  FUN_0044cb10  (68 байт)
void FUN_0044cb10(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x100))();
  return;
}

// ===== 0x44cb60  FUN_0044cb60  (68 байт)
void FUN_0044cb60(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0xec))();
  return;
}

// ===== 0x44cbb0  FUN_0044cbb0  (68 байт)
void FUN_0044cbb0(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0xd8))();
  return;
}

// ===== 0x44cc00  FUN_0044cc00  (68 байт)
void FUN_0044cc00(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0xbc))();
  return;
}

// ===== 0x44cc50  FUN_0044cc50  (68 байт)
void FUN_0044cc50(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x94))();
  return;
}

// ===== 0x44cca0  FUN_0044cca0  (22 байт)
void __fastcall FUN_0044cca0(void *param_1)

{
  *(int *)((int)param_1 + 0xc) = *(int *)((int)param_1 + 0xc) + -1;
  if (*(int *)((int)param_1 + 0xc) == 0) {
    _free(param_1);
  }
  return;
}

// ===== 0x44ccc0  FUN_0044ccc0  (22 байт)
void __fastcall FUN_0044ccc0(void *param_1)

{
  *(int *)((int)param_1 + 4) = *(int *)((int)param_1 + 4) + -1;
  if (*(int *)((int)param_1 + 4) == 0) {
    _free(param_1);
  }
  return;
}

// ===== 0x44cce0  FUN_0044cce0  (68 байт)
void FUN_0044cce0(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0xf0))();
  return;
}

// ===== 0x44cd30  FUN_0044cd30  (87 байт)
void __fastcall FUN_0044cd30(int param_1)

{
  
  if (*(int **)(param_1 + 0x14) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x14) + 4))();
  }
  *(undefined4 *)(param_1 + 0x14) = 0;
  FUN_0044c300(param_1);
  return;
}

// ===== 0x44cd90  FUN_0044cd90  (68 байт)
void FUN_0044cd90(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0xf4))();
  return;
}

// ===== 0x44cde0  FUN_0044cde0  (161 байт)
int * __thiscall FUN_0044cde0(void *this,int *param_1,int *param_2)

{
  int *piVar1;
  bool bVar2;
  int *piVar3;
  int **ppiVar4;
  
  bVar2 = false;
  if ((*(int *)((int)this + 8) == 0) ||
     ((int *)(*(int *)((int)this + 0xc) - *(int *)((int)this + 8) >> 2) <= param_2)) {
    param_2 = (int *)0x0;
    bVar2 = true;
    ppiVar4 = &param_2;
  }
  else {
    ppiVar4 = (int **)(*(int *)((int)this + 8) + (int)param_2 * 4);
  }
  piVar3 = param_2;
  piVar1 = *ppiVar4;
  *param_1 = (int)piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if ((bVar2) && (piVar3 != (int *)0x0)) {
    (**(code **)(*piVar3 + 4))();
  }
  return param_1;
}

// ===== 0x44ce90  FUN_0044ce90  (37 байт)
void __fastcall FUN_0044ce90(void *param_1)

{
  *(int *)((int)param_1 + 0x20) = *(int *)((int)param_1 + 0x20) + -1;
  if ((*(int *)((int)param_1 + 0x20) == 0) && (param_1 != (void *)0x0)) {
    FUN_004359e0((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x44cec0  FUN_0044cec0  (37 байт)
void __fastcall FUN_0044cec0(void *param_1)

{
  *(int *)((int)param_1 + 0x14) = *(int *)((int)param_1 + 0x14) + -1;
  if ((*(int *)((int)param_1 + 0x14) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_0044c300((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x44cef0  FUN_0044cef0  (37 байт)
void __fastcall FUN_0044cef0(void *param_1)

{
  *(int *)((int)param_1 + 0x10) = *(int *)((int)param_1 + 0x10) + -1;
  if ((*(int *)((int)param_1 + 0x10) == 0) && (param_1 != (void *)0x0)) {
    FUN_00475460((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x44cf20  FUN_0044cf20  (37 байт)
void __fastcall FUN_0044cf20(void *param_1)

{
  *(int *)((int)param_1 + 0x14) = *(int *)((int)param_1 + 0x14) + -1;
  if ((*(int *)((int)param_1 + 0x14) == 0) && (param_1 != (void *)0x0)) {
    FUN_004359e0((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x44cf50  FUN_0044cf50  (37 байт)
void __fastcall FUN_0044cf50(void *param_1)

{
  *(int *)((int)param_1 + 0x30) = *(int *)((int)param_1 + 0x30) + -1;
  if ((*(int *)((int)param_1 + 0x30) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_0044c380((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x44cf80  FUN_0044cf80  (5 байт)
void __fastcall thunk_FUN_0044c380(int param_1)

{
  int iStack_4;
  
  iStack_4 = 6;
  if (*(int **)(param_1 + 0x20) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x20) + 4))();
  }
  *(undefined4 *)(param_1 + 0x20) = 0;
  iStack_4._0_1_ = 5;
  if (*(int **)(param_1 + 0x1c) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x1c) + 4))();
  }
  *(undefined4 *)(param_1 + 0x1c) = 0;
  iStack_4._0_1_ = 4;
  if (*(int **)(param_1 + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x18) + 4))();
  }
  *(undefined4 *)(param_1 + 0x18) = 0;
  iStack_4._0_1_ = 3;
  if (*(int **)(param_1 + 0x14) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x14) + 4))();
  }
  *(undefined4 *)(param_1 + 0x14) = 0;
  iStack_4._0_1_ = 2;
  if (*(int **)(param_1 + 0x10) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x10) + 4))();
  }
  *(undefined4 *)(param_1 + 0x10) = 0;
  iStack_4._0_1_ = 1;
  if (*(int **)(param_1 + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0xc) + 4))();
  }
  *(undefined4 *)(param_1 + 0xc) = 0;
  iStack_4 = (uint)iStack_4._1_3_ << 8;
  if (*(int **)(param_1 + 8) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 8) + 4))();
  }
  *(undefined4 *)(param_1 + 8) = 0;
  iStack_4 = 0xffffffff;
  if (*(int **)(param_1 + 4) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 4) + 4))();
  }
  *(undefined4 *)(param_1 + 4) = 0;
  return;
}

// ===== 0x44cf90  FUN_0044cf90  (37 байт)
void __fastcall FUN_0044cf90(void *param_1)

{
  *(int *)((int)param_1 + 0x18) = *(int *)((int)param_1 + 0x18) + -1;
  if ((*(int *)((int)param_1 + 0x18) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_0044c460((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x44cfc0  FUN_0044cfc0  (5 байт)
void __fastcall thunk_FUN_0044c460(int param_1)

{
  undefined4 uStack_4;
  
  uStack_4 = 0;
  if (*(int **)(param_1 + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0xc) + 4))();
  }
  *(undefined4 *)(param_1 + 0xc) = 0;
  uStack_4 = 0xffffffff;
  if (*(int **)(param_1 + 8) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 8) + 4))();
  }
  *(undefined4 *)(param_1 + 8) = 0;
  return;
}

// ===== 0x44cfd0  FUN_0044cfd0  (37 байт)
void __fastcall FUN_0044cfd0(void *param_1)

{
  *(int *)((int)param_1 + 0xc) = *(int *)((int)param_1 + 0xc) + -1;
  if ((*(int *)((int)param_1 + 0xc) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_0044c4c0((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x44d000  FUN_0044d000  (37 байт)
void __fastcall FUN_0044d000(void *param_1)

{
  *(int *)((int)param_1 + 0x10) = *(int *)((int)param_1 + 0x10) + -1;
  if ((*(int *)((int)param_1 + 0x10) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_0044c4c0((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x44d030  FUN_0044d030  (5 байт)
void __fastcall thunk_FUN_0044c4c0(int param_1)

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

// ===== 0x44d040  FUN_0044d040  (109 байт)
int * __cdecl FUN_0044d040(int *param_1,int *param_2,int *param_3)

{
  undefined4 *puVar1;
  undefined4 *unaff_FS_OFFSET;
  undefined4 local_10;
  undefined1 *puStack_c;
  undefined1 local_8;
  undefined3 uStack_7;
  
  puStack_c = &LAB_0048e421;
  local_10 = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = &local_10;
  uStack_7 = 0;
  for (; param_1 != param_2; param_1 = param_1 + 1) {
    local_8 = 1;
    if (param_3 != (int *)0x0) {
      puVar1 = (undefined4 *)*param_1;
      *param_3 = (int)puVar1;
      if (puVar1 != (undefined4 *)0x0) {
        (**(code **)*puVar1)();
      }
    }
    param_3 = param_3 + 1;
  }
  *unaff_FS_OFFSET = local_10;
  return param_3;
}

// ===== 0x44d09a  FUN_0044d09a  (37 байт)
void Catch_0044d09a(void)

{
  int *piVar1;
  int unaff_EBP;
  int *piVar2;
  
  piVar1 = *(int **)(unaff_EBP + 0x10);
  for (piVar2 = *(int **)(unaff_EBP + -0x14); piVar2 != piVar1; piVar2 = piVar2 + 1) {
    FUN_00437530(piVar2);
  }
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x44d0e0  FUN_0044d0e0  (329 байт)
void FUN_0044d0e0(int *param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 *puVar3;
  int iVar4;
  int *unaff_EBP;
  int unaff_ESI;
  int *unaff_EDI;
  
  piVar1 = operator_new(0x10);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    piVar1[1] = 0;
    *piVar1 = (int)&PTR_FUN_004e1a74;
    piVar1[3] = 0;
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[1] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[1] + 4))();
  }
  piVar1[1] = *piVar2;
  if (unaff_EBP != (int *)0x0) {
    (**(code **)(*unaff_EBP + 4))();
  }
  puVar3 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  iVar4 = FUN_004139f0((undefined4 *)*puVar3);
  piVar1[2] = iVar4;
  if (unaff_EDI != (int *)0x0) {
    (**(code **)(*unaff_EDI + 4))();
  }
  (**(code **)(**(int **)(unaff_ESI + 0x14) + 8))();
  (**(code **)(*piVar1 + 4))();
  return;
}

// ===== 0x44d230  GameLogicXml::read_AddObjectMsg  (496 байт)  [high: Level_core_neighbor_ai.cpp:12347. L12347: STR_visible STR_object STR_offset и vtable 0x4e0968 в 0x43ab40; зеркальная запись 0x43c780]
void GameLogicXml::read_AddObjectMsg(int *param_1)

{
  bool bVar1;
  int *piVar2;
  undefined4 *puVar3;
  int *piVar4;
  int iVar5;
  int *unaff_EBP;
  int *unaff_EDI;
  int iStack_44;
  int *piVar6;
  int **ppiVar7;
  int iVar8;
  int *local_38;
  int *local_20;
  undefined4 local_1c;
  int *local_18;
  undefined1 *local_14;
  undefined1 *local_10;
  
  local_38 = (int *)0x44d25d;
  piVar2 = operator_new(0x1c);
  if (piVar2 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2[1] = 0;
    *piVar2 = (int)&PTR_FUN_004e0968;
    piVar2[6] = 0;
  }
  local_20 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  local_4._0_1_ = 1;
  local_18 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  local_4._0_1_ = 3;
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  local_14 = &stack0xffffffcc;
  local_10 = (undefined1 *)&local_38;
  ppiVar7 = &local_20;
  local_38 = STR_visible;
  puVar3 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  local_18 = (int *)&stack0xffffffc0;
  pvStack_c._0_1_ = 6;
  iStack_44 = 0x44d2f0;
  bVar1 = wstring_equals((undefined4 *)*puVar3,ppiVar7);
  *(bool *)(piVar2 + 5) = bVar1;
  if (unaff_EBP != (int *)0x0) {
    (**(code **)(*unaff_EBP + 4))();
  }
  local_18 = (int *)&stack0xffffffc4;
  piVar6 = (int *)&stack0xffffffd8;
  iStack_44 = 0x44d322;
  iVar8 = STR_object;
  piVar4 = (int *)(**(code **)(*param_1 + 0x14))();
  local_14 = (undefined1 *)CONCAT31(local_14._1_3_,7);
  if ((undefined4 *)*piVar4 != (undefined4 *)0x0) {
    iStack_44 = 0x44d334;
    (*(code *)**(undefined4 **)*piVar4)();
  }
  if ((int *)piVar2[1] != (int *)0x0) {
    iStack_44 = 0x44d340;
    (**(code **)(*(int *)piVar2[1] + 4))();
  }
  piVar2[1] = *piVar4;
  local_14 = (undefined1 *)CONCAT31(local_14._1_3_,3);
  if (unaff_EDI != (int *)0x0) {
    iStack_44 = 0x44d357;
    (**(code **)(*unaff_EDI + 4))();
  }
  local_20 = &iStack_44;
  iStack_44 = STR_offset;
  puVar3 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  local_1c._0_1_ = 8;
  FUN_00413e40(piVar2 + 2,piVar2 + 3,(undefined4 *)*puVar3);
  local_1c = CONCAT31(local_1c._1_3_,3);
  if (local_38 != (int *)0x0) {
    (**(code **)(*local_38 + 4))();
  }
  puVar3 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  iVar5 = FUN_004139f0((undefined4 *)*puVar3);
  piVar2[4] = iVar5;
  if (piVar6 != (int *)0x0) {
    (**(code **)(*piVar6 + 4))();
  }
  (**(code **)(**(int **)(iVar8 + 0x14) + 8))();
  (**(code **)(*piVar2 + 4))();
  return;
}

// ===== 0x44d420  GameLogicXml::read_CreateRoomMsg  (490 байт)  [high: Level_core_neighbor_ai.cpp:12445. L12445: Имя и три пары координат offset/path1/path2 по +8/+0x10/+0x18; схема 0x43c890]
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void GameLogicXml::read_CreateRoomMsg(int *param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 *puVar3;
  int *unaff_EBP;
  int *unaff_EDI;
  int iStack_38;
  int **ppiStack_34;
  undefined1 *puVar4;
  int *local_1c [2];
  int *local_14;
  
  ppiStack_34 = (int **)0x44d44d;
  piVar1 = operator_new(0x24);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    piVar1[1] = 0;
    *piVar1 = (int)&PTR_FUN_004e1a80;
    piVar1[8] = 0;
  }
  local_1c[0] = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  local_14 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  local_1c[0] = (int *)&stack0xffffffd0;
  ppiStack_34 = local_1c;
  iStack_38 = 0x44d4b7;
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    iStack_38 = 0x44d4c9;
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[1] != (int *)0x0) {
    iStack_38 = 0x44d4d5;
    (**(code **)(*(int *)piVar1[1] + 4))();
  }
  piVar1[1] = *piVar2;
  if (unaff_EBP != (int *)0x0) {
    iStack_38 = 0x44d4ec;
    (**(code **)(*unaff_EBP + 4))();
  }
  iStack_38 = STR_offset;
  puVar3 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  local_14._0_1_ = 5;
  FUN_00413e40(piVar1 + 2,piVar1 + 3,(undefined4 *)*puVar3);
  local_14 = (int *)CONCAT31(local_14._1_3_,3);
  if (unaff_EDI != (int *)0x0) {
    (**(code **)(*unaff_EDI + 4))();
  }
  puVar3 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  local_1c[0]._0_1_ = 6;
  FUN_00413e40(piVar1 + 4,piVar1 + 5,(undefined4 *)*puVar3);
  local_1c[0] = (int *)CONCAT31(local_1c[0]._1_3_,3);
  if (ppiStack_34 != (int **)0x0) {
    (*(code *)(*ppiStack_34)[1])();
  }
  puVar3 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  FUN_00413e40(piVar1 + 6,piVar1 + 7,(undefined4 *)*puVar3);
  if (&stack0x00000000 != &DAT_000024) {
    (**(code **)(CONCAT31((int3)((uint)&iStack_38 >> 8),3) + 4))();
  }
  puVar4 = &stack0xffffffb0;
  (**(code **)(**(int **)(iStack_38 + 0x14) + 8))();
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x44d610  GameLogicXml::read_BeginRoomMsg  (251 байт)  [high: Level_core_neighbor_ai.cpp:12529. L12529: vtable 0x4e728c и одиночное имя; 0x43ab40 открывает блок перед добавлением объектов; схема 0x43c9a0]
void __thiscall GameLogicXml::read_BeginRoomMsg(void *this,int *param_1)

{
  int *piVar1;
  int *piVar2;
  void *unaff_EBX;
  int *unaff_EBP;
  
  piVar1 = operator_new(0xc);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    piVar1[1] = 0;
    *piVar1 = (int)&PTR_FUN_004e728c;
    piVar1[2] = 0;
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[1] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[1] + 4))();
  }
  piVar1[1] = *piVar2;
  if (unaff_EBP != (int *)0x0) {
    (**(code **)(*unaff_EBP + 4))();
  }
  (**(code **)(**(int **)((int)this + 0x14) + 8))();
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x44d710  GameLogicXml::read_EndRoomMsg  (170 байт)  [high: Level_core_neighbor_ai.cpp:12575. L12575: vtable 0x4e0980 без полей завершает группу 0x43ab40; схема 0x43ca40]
void __fastcall GameLogicXml::read_EndRoomMsg(int param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(8);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    *piVar1 = (int)&PTR_FUN_004e0980;
    piVar1[1] = 0;
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  (**(code **)(**(int **)(param_1 + 0x14) + 8))();
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x44d7c0  GameLogicXml::read_SetPosMsg  (330 байт)  [high: Level_core_neighbor_ai.cpp:12606. L12606: vtable 0x4e0974 как в 0x437550; имя +4 и координаты +8; схема 0x43cab0]
void __thiscall GameLogicXml::read_SetPosMsg(void *this,int *param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  int *piVar3;
  int *unaff_EBP;
  int *unaff_EDI;
  
  piVar1 = operator_new(0x14);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    piVar1[1] = 0;
    *piVar1 = (int)&PTR_FUN_004e0974;
    piVar1[4] = 0;
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  puVar2 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  pvStack_c._0_1_ = 4;
  FUN_00413e40(piVar1 + 2,piVar1 + 3,(undefined4 *)*puVar2);
  if (unaff_EBP != (int *)0x0) {
    (**(code **)(*unaff_EBP + 4))();
  }
  piVar3 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar3)();
  }
  if ((int *)piVar1[1] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[1] + 4))();
  }
  piVar1[1] = *piVar3;
  if (unaff_EDI != (int *)0x0) {
    (**(code **)(*unaff_EDI + 4))();
  }
  (**(code **)(**(int **)((int)this + 0x14) + 8))();
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x44d910  GameLogicXml::read_AddNeighborMsg  (497 байт)  [high: Level_core_neighbor_ai.cpp:12659. L12659: Строки doorin и doorout; целое costs в +0x10; схема 0x43cb70]
void GameLogicXml::read_AddNeighborMsg(int *param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 *puVar3;
  int iVar4;
  int *unaff_EBP;
  int *unaff_EDI;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined4 uStack_40;
  int *piStack_3c;
  int iStack_38;
  int **ppiStack_34;
  undefined1 *puVar5;
  int *local_1c [2];
  int *local_14;
  
  ppiStack_34 = (int **)0x44d93d;
  piVar1 = operator_new(0x18);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    piVar1[1] = 0;
    piVar1[2] = 0;
    piVar1[3] = 0;
    *piVar1 = (int)&PTR_FUN_004e1a8c;
    piVar1[5] = 0;
  }
  local_1c[0] = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  local_14 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  local_1c[0] = (int *)&stack0xffffffd0;
  ppiStack_34 = local_1c;
  iStack_38 = 0x44d9ac;
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    iStack_38 = 0x44d9be;
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[1] != (int *)0x0) {
    iStack_38 = 0x44d9ca;
    (**(code **)(*(int *)piVar1[1] + 4))();
  }
  piVar1[1] = *piVar2;
  if (unaff_EBP != (int *)0x0) {
    iStack_38 = 0x44d9e2;
    (**(code **)(*unaff_EBP + 4))();
  }
  iStack_38 = STR_doorin;
  piStack_3c = (int *)&stack0xffffffdc;
  uStack_40 = 0x44d9fd;
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  local_14 = (int *)CONCAT31(local_14._1_3_,5);
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    uStack_40 = 0x44da0f;
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[2] != (int *)0x0) {
    uStack_40 = 0x44da1b;
    (**(code **)(*(int *)piVar1[2] + 4))();
  }
  piVar1[2] = *piVar2;
  local_14 = (int *)CONCAT31(local_14._1_3_,3);
  if (unaff_EDI != (int *)0x0) {
    uStack_40 = 0x44da33;
    (**(code **)(*unaff_EDI + 4))();
  }
  uStack_40 = STR_doorout;
  puStack_44 = &stack0xffffffd4;
  uStack_48 = 0x44da4e;
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  local_1c[0] = (int *)CONCAT31(local_1c[0]._1_3_,6);
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    uStack_48 = 0x44da60;
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[3] != (int *)0x0) {
    uStack_48 = 0x44da6c;
    (**(code **)(*(int *)piVar1[3] + 4))();
  }
  piVar1[3] = *piVar2;
  local_1c[0] = (int *)CONCAT31(local_1c[0]._1_3_,3);
  if (ppiStack_34 != (int **)0x0) {
    uStack_48 = 0x44da84;
    (*(code *)(*ppiStack_34)[1])();
  }
  ppiStack_34 = (int **)&uStack_48;
  uStack_48 = STR_costs;
  puVar3 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  iVar4 = FUN_004139f0((undefined4 *)*puVar3);
  piVar1[4] = iVar4;
  if (piStack_3c != (int *)0x0) {
    (**(code **)(*piStack_3c + 4))();
  }
  puVar5 = &stack0xffffffb0;
  (**(code **)(**(int **)(iStack_38 + 0x14) + 8))();
  (**(code **)(*piVar1 + 4))();
  return;
}

// ===== 0x44db10  GameLogicXml::read_AddHotSpotMsg  (338 байт)  [high: Level_core_neighbor_ai.cpp:12772. L12772: Пара координат +4 и имя +0x0c совпадают с 0x43cc90 и 0x43ed70]
void GameLogicXml::read_AddHotSpotMsg(int *param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 *puVar3;
  int *unaff_EBP;
  int unaff_ESI;
  int *unaff_EDI;
  
  piVar1 = operator_new(0x14);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    piVar1[3] = 0;
    *piVar1 = (int)&PTR_FUN_004e1a98;
    piVar1[4] = 0;
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[3] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[3] + 4))();
  }
  piVar1[3] = *piVar2;
  if (unaff_EBP != (int *)0x0) {
    (**(code **)(*unaff_EBP + 4))();
  }
  puVar3 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  FUN_00413e40(piVar1 + 1,piVar1 + 2,(undefined4 *)*puVar3);
  if (unaff_EDI != (int *)0x0) {
    (**(code **)(*unaff_EDI + 4))();
  }
  (**(code **)(**(int **)(unaff_ESI + 0x14) + 8))();
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x44dc70  FUN_0044dc70  (170 байт)
void __fastcall FUN_0044dc70(int param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(8);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    *piVar1 = (int)&PTR_FUN_004e1aa4;
    piVar1[1] = 0;
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  (**(code **)(**(int **)(param_1 + 0x14) + 8))();
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x44dd20  GameLogicXml::read_SetSpeedMsg  (471 байт)  [high: Level_core_neighbor_ai.cpp:12856. L12856: Анимация +4 и три целых включая noise +0x10; схема 0x43cdc0]
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void GameLogicXml::read_SetSpeedMsg(int *param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 *puVar3;
  int iVar4;
  int *unaff_EBP;
  int *unaff_EDI;
  int iStack_38;
  int **ppiStack_34;
  undefined1 *puVar5;
  int *local_1c [2];
  int *local_14;
  
  ppiStack_34 = (int **)0x44dd4d;
  piVar1 = operator_new(0x18);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    piVar1[1] = 0;
    *piVar1 = (int)&PTR_FUN_004e1ab0;
    piVar1[5] = 0;
  }
  local_1c[0] = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  local_14 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  local_1c[0] = (int *)&stack0xffffffd0;
  ppiStack_34 = local_1c;
  iStack_38 = 0x44ddb7;
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    iStack_38 = 0x44ddc9;
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[1] != (int *)0x0) {
    iStack_38 = 0x44ddd5;
    (**(code **)(*(int *)piVar1[1] + 4))();
  }
  piVar1[1] = *piVar2;
  if (unaff_EBP != (int *)0x0) {
    iStack_38 = 0x44ddec;
    (**(code **)(*unaff_EBP + 4))();
  }
  iStack_38 = STR_noise;
  puVar3 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  local_14._0_1_ = 5;
  iVar4 = FUN_004139f0((undefined4 *)*puVar3);
  piVar1[4] = iVar4;
  local_14 = (int *)CONCAT31(local_14._1_3_,3);
  if (unaff_EDI != (int *)0x0) {
    (**(code **)(*unaff_EDI + 4))();
  }
  puVar3 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  local_1c[0]._0_1_ = 6;
  iVar4 = FUN_004139f0((undefined4 *)*puVar3);
  piVar1[2] = iVar4;
  local_1c[0] = (int *)CONCAT31(local_1c[0]._1_3_,3);
  if (ppiStack_34 != (int **)0x0) {
    (*(code *)(*ppiStack_34)[1])();
  }
  puVar3 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  iVar4 = FUN_004139f0((undefined4 *)*puVar3);
  piVar1[3] = iVar4;
  if (&stack0x00000000 != &DAT_000024) {
    (**(code **)(CONCAT31((int3)((uint)&iStack_38 >> 8),3) + 4))();
  }
  puVar5 = &stack0xffffffb0;
  (**(code **)(**(int **)(iStack_38 + 0x14) + 8))();
  (**(code **)(*piVar1 + 4))();
  return;
}

// ===== 0x44df00  GameLogicXml::read_AddActionMsg  (827 байт)  [high: Level_core_neighbor_ai.cpp:12942. L12942: actoranim actornextanim objanim objnextanim time noise; схема 0x43ced0]
/* WARNING: Heritage AFTER dead removal. Example location: s0xffffffc4 : 0x0044e1b9 */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void GameLogicXml::read_AddActionMsg(int *param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  int *unaff_EBP;
  int *unaff_EDI;
  int iStack_68;
  int ***pppiStack_64;
  undefined4 uStack_60;
  int **ppiStack_5c;
  undefined1 *puStack_50;
  int ***pppiStack_4c;
  int *piStack_48;
  int *piStack_44;
  undefined1 *puStack_40;
  int *piStack_3c;
  undefined1 *puStack_38;
  int **ppiStack_34;
  int *local_1c [2];
  int *local_14;
  
  ppiStack_34 = (int **)0x44df2d;
  piVar1 = operator_new(0x34);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    piVar1[1] = 0;
    piVar1[2] = 0;
    piVar1[3] = 0;
    piVar1[4] = 0;
    piVar1[5] = 0;
    piVar1[6] = 0;
    piVar1[7] = 0;
    piVar1[8] = 0;
    *piVar1 = (int)&PTR_FUN_004e1abc;
    piVar1[0xc] = 0;
  }
  local_1c[0] = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  local_14 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  local_1c[0] = (int *)&stack0xffffffd0;
  ppiStack_34 = local_1c;
  puStack_38 = (undefined1 *)0x44dfab;
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    puStack_38 = (undefined1 *)0x44dfbd;
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[2] != (int *)0x0) {
    puStack_38 = (undefined1 *)0x44dfc9;
    (**(code **)(*(int *)piVar1[2] + 4))();
  }
  piVar1[2] = *piVar2;
  if (unaff_EBP != (int *)0x0) {
    puStack_38 = (undefined1 *)0x44dfe1;
    (**(code **)(*unaff_EBP + 4))();
  }
  puStack_38 = (undefined1 *)STR_actoranim;
  piStack_3c = (int *)&stack0xffffffdc;
  puStack_40 = (undefined1 *)0x44dffc;
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  local_14 = (int *)CONCAT31(local_14._1_3_,5);
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    puStack_40 = (undefined1 *)0x44e00e;
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[3] != (int *)0x0) {
    puStack_40 = (undefined1 *)0x44e01a;
    (**(code **)(*(int *)piVar1[3] + 4))();
  }
  piVar1[3] = *piVar2;
  local_14 = (int *)CONCAT31(local_14._1_3_,3);
  if (unaff_EDI != (int *)0x0) {
    puStack_40 = (undefined1 *)0x44e032;
    (**(code **)(*unaff_EDI + 4))();
  }
  puStack_40 = (undefined1 *)STR_actornextanim;
  piStack_44 = (int *)&stack0xffffffd4;
  piStack_48 = (int *)0x44e04d;
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  local_1c[0] = (int *)CONCAT31(local_1c[0]._1_3_,6);
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    piStack_48 = (int *)0x44e05f;
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[4] != (int *)0x0) {
    piStack_48 = (int *)0x44e06b;
    (**(code **)(*(int *)piVar1[4] + 4))();
  }
  piVar1[4] = *piVar2;
  local_1c[0] = (int *)CONCAT31(local_1c[0]._1_3_,3);
  if (ppiStack_34 != (int **)0x0) {
    piStack_48 = (int *)0x44e083;
    (*(code *)(*ppiStack_34)[1])();
  }
  ppiStack_34 = &piStack_48;
  piStack_48 = STR_name;
  pppiStack_4c = &ppiStack_34;
  puStack_50 = (undefined1 *)0x44e09e;
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    puStack_50 = (undefined1 *)0x44e0b0;
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[1] != (int *)0x0) {
    puStack_50 = (undefined1 *)0x44e0bc;
    (**(code **)(*(int *)piVar1[1] + 4))();
  }
  piVar1[1] = *piVar2;
  if (piStack_3c != (int *)0x0) {
    puStack_50 = (undefined1 *)0x44e0d4;
    (**(code **)(*piStack_3c + 4))();
  }
  piStack_3c = (int *)&puStack_50;
  puStack_50 = STR_noise;
  puVar3 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  puStack_38 = &stack0xffffffa8;
  ppiStack_5c = (int **)0x44e104;
  iVar4 = FUN_004139f0((undefined4 *)*puVar3);
  piVar1[0xb] = iVar4;
  if (piStack_44 != (int *)0x0) {
    (**(code **)(*piStack_44 + 4))();
  }
  puStack_38 = &stack0xffffffa8;
  ppiStack_5c = &piStack_44;
  uStack_60 = 0x44e137;
  iVar4 = STR_objanim;
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  ppiStack_34 = (int **)CONCAT31(ppiStack_34._1_3_,9);
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    uStack_60 = 0x44e149;
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[5] != (int *)0x0) {
    uStack_60 = 0x44e155;
    (**(code **)(*(int *)piVar1[5] + 4))();
  }
  piVar1[5] = *piVar2;
  ppiStack_34 = (int **)CONCAT31(ppiStack_34._1_3_,3);
  if (pppiStack_4c != (int ***)0x0) {
    uStack_60 = 0x44e16d;
    (*(code *)(*pppiStack_4c)[1])();
  }
  puStack_40 = (undefined1 *)&uStack_60;
  uStack_60 = STR_objnextanim;
  pppiStack_64 = (int ***)&pppiStack_4c;
  iStack_68 = 0x44e188;
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  piStack_3c = (int *)CONCAT31(piStack_3c._1_3_,10);
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    iStack_68 = 0x44e19a;
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[6] != (int *)0x0) {
    iStack_68 = 0x44e1a6;
    (**(code **)(*(int *)piVar1[6] + 4))();
  }
  piVar1[6] = *piVar2;
  piStack_3c = (int *)CONCAT31(piStack_3c._1_3_,3);
  if (&stack0x00000000 != (undefined1 *)0x3c) {
    iStack_68 = 0x44e1be;
    (**(code **)((int)piStack_3c + 4))();
  }
  piStack_48 = &iStack_68;
  iStack_68 = STR_time;
  puVar3 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  puStack_50 = &stack0xffffff90;
  piStack_44._0_1_ = 0xb;
  iVar5 = FUN_004139f0((undefined4 *)*puVar3);
  piVar1[10] = iVar5;
  piStack_44 = (int *)CONCAT31(piStack_44._1_3_,3);
  if (ppiStack_5c != (int **)0x0) {
    (*(code *)(*ppiStack_5c)[1])();
  }
  puStack_50 = &stack0xffffff90;
  (**(code **)(**(int **)(iVar4 + 0x14) + 8))();
  piStack_48 = (int *)((uint)piStack_48 & 0xffffff00);
  (**(code **)(*piVar1 + 4))();
  return;
}

// ===== 0x44e240  FUN_0044e240  (170 байт)
void __fastcall FUN_0044e240(int param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(8);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    *piVar1 = (int)&PTR_FUN_004e1ac8;
    piVar1[1] = 0;
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  (**(code **)(**(int **)(param_1 + 0x14) + 8))();
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x44e2f0  FUN_0044e2f0  (329 байт)
void FUN_0044e2f0(int *param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 *puVar3;
  int iVar4;
  int *unaff_EBP;
  int unaff_ESI;
  int *unaff_EDI;
  
  piVar1 = operator_new(0x10);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    piVar1[1] = 0;
    *piVar1 = (int)&PTR_FUN_004e1ad4;
    piVar1[3] = 0;
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[1] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[1] + 4))();
  }
  piVar1[1] = *piVar2;
  if (unaff_EBP != (int *)0x0) {
    (**(code **)(*unaff_EBP + 4))();
  }
  puVar3 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  iVar4 = FUN_004139f0((undefined4 *)*puVar3);
  piVar1[2] = iVar4;
  if (unaff_EDI != (int *)0x0) {
    (**(code **)(*unaff_EDI + 4))();
  }
  (**(code **)(**(int **)(unaff_ESI + 0x14) + 8))();
  (**(code **)(*piVar1 + 4))();
  return;
}

// ===== 0x44e440  GameLogicXml::read_SetFlagMsg  (340 байт)  [high: Level_core_neighbor_ai.cpp:13225. L13225: Числовая mask +4 и логическое значение +8; схема 0x43d1d0]
/* WARNING: Heritage AFTER dead removal. Example location: s0xffffffc4 : 0x0044e55d */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void GameLogicXml::read_SetFlagMsg(int *param_1)

{
  bool bVar1;
  int *piVar2;
  undefined4 *puVar3;
  int iVar4;
  int *unaff_EDI;
  code *pcVar5;
  int iVar6;
  
  piVar2 = operator_new(0x10);
  if (piVar2 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    *piVar2 = (int)&PTR_FUN_004e1ae0;
    piVar2[3] = 0;
  }
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  local_4._0_1_ = 1;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  iVar6 = STR_mask;
  puVar3 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  pvStack_c._0_1_ = 4;
  iVar4 = FUN_004139f0((undefined4 *)*puVar3);
  piVar2[1] = iVar4;
  pvStack_c._0_1_ = 3;
  if (unaff_EDI != (int *)0x0) {
    (**(code **)(*unaff_EDI + 4))();
  }
  pcVar5 = (code *)&stack0xffffffd8;
  puVar3 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  bVar1 = wstring_equals((undefined4 *)*puVar3,(undefined4 *)pcVar5);
  *(bool *)(piVar2 + 2) = bVar1;
  if (&stack0x00000000 != (undefined1 *)0x20) {
    (*pcVar5)();
  }
  (**(code **)(**(int **)(iVar6 + 0x14) + 8))();
  (**(code **)(*piVar2 + 4))();
  return;
}

// ===== 0x44e5a0  FUN_0044e5a0  (251 байт)
void __thiscall FUN_0044e5a0(void *this,int *param_1)

{
  int *piVar1;
  int *piVar2;
  void *unaff_EBX;
  int *unaff_EBP;
  
  piVar1 = operator_new(0xc);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    piVar1[1] = 0;
    *piVar1 = (int)&PTR_FUN_004e1aec;
    piVar1[2] = 0;
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[1] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[1] + 4))();
  }
  piVar1[1] = *piVar2;
  if (unaff_EBP != (int *)0x0) {
    (**(code **)(*unaff_EBP + 4))();
  }
  (**(code **)(**(int **)((int)this + 0x14) + 8))();
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x44e6a0  FUN_0044e6a0  (170 байт)
void __fastcall FUN_0044e6a0(int param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(8);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    *piVar1 = (int)&PTR_FUN_004e1af8;
    piVar1[1] = 0;
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  (**(code **)(**(int **)(param_1 + 0x14) + 8))();
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x44e750  FUN_0044e750  (343 байт)
void FUN_0044e750(int *param_1)

{
  int *piVar1;
  int *piVar2;
  int *unaff_EBP;
  int unaff_ESI;
  int *unaff_EDI;
  undefined4 uStackY_34;
  int **ppiStackY_30;
  int *local_18;
  undefined4 local_14;
  int *local_10;
  
  ppiStackY_30 = (int **)0x44e77d;
  piVar1 = operator_new(0x10);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    piVar1[1] = 0;
    piVar1[2] = 0;
    *piVar1 = (int)&PTR_FUN_004e1b04;
    piVar1[3] = 0;
  }
  local_18 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  local_10 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  local_18 = (int *)&stack0xffffffd4;
  ppiStackY_30 = &local_18;
  uStackY_34 = 0x44e7e9;
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    uStackY_34 = 0x44e7fb;
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[1] != (int *)0x0) {
    uStackY_34 = 0x44e807;
    (**(code **)(*(int *)piVar1[1] + 4))();
  }
  piVar1[1] = *piVar2;
  if (unaff_EBP != (int *)0x0) {
    uStackY_34 = 0x44e81f;
    (**(code **)(*unaff_EBP + 4))();
  }
  uStackY_34 = STR_gfx;
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  local_14 = CONCAT31(local_14._1_3_,5);
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[2] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[2] + 4))();
  }
  piVar1[2] = *piVar2;
  local_14 = CONCAT31(local_14._1_3_,3);
  if (unaff_EDI != (int *)0x0) {
    (**(code **)(*unaff_EDI + 4))();
  }
  (**(code **)(**(int **)(unaff_ESI + 0x14) + 8))();
  local_18 = (int *)((uint)local_18 & 0xffffff00);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x44e8b0  GameLogicXml::read_CreateCombinationMsg  (665 байт)  [high: Level_core_neighbor_ai.cpp:13433. L13433: STR_animation и STR_trick; байты +0x14 и +0x15; схема 0x43d470]
/* WARNING: Heritage AFTER dead removal. Example location: s0xffffffd0 : 0x0044eac7 */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void GameLogicXml::read_CreateCombinationMsg(int *param_1)

{
  bool bVar1;
  int *piVar2;
  int *piVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  int *unaff_EBP;
  int *unaff_EDI;
  int **ppiVar7;
  int ***pppiVar8;
  int *piStack_40;
  undefined4 uStack_3c;
  int **ppiStack_38;
  int in_stack_ffffffd0;
  int *local_20;
  undefined4 local_1c;
  int *local_18;
  undefined1 uStack_14;
  
  ppiStack_38 = (int **)0x44e8dd;
  piVar2 = operator_new(0x1c);
  if (piVar2 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2[2] = 0;
    piVar2[3] = 0;
    *piVar2 = (int)&PTR_FUN_004e1b10;
    piVar2[6] = 0;
  }
  local_20 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  local_4._0_1_ = 1;
  local_18 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  local_20 = (int *)&stack0xffffffcc;
  ppiStack_38 = &local_20;
  uStack_3c = 0x44e94a;
  piVar3 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
    uStack_3c = 0x44e95c;
    (*(code *)**(undefined4 **)*piVar3)();
  }
  if ((int *)piVar2[2] != (int *)0x0) {
    uStack_3c = 0x44e968;
    (**(code **)(*(int *)piVar2[2] + 4))();
  }
  piVar2[2] = *piVar3;
  if (unaff_EBP != (int *)0x0) {
    uStack_3c = 0x44e97f;
    (**(code **)(*unaff_EBP + 4))();
  }
  uStack_3c = STR_animation;
  piStack_40 = (int *)&stack0xffffffd8;
  piVar3 = (int *)(**(code **)(*param_1 + 0x14))();
  uStack_14 = 5;
  if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar3)();
  }
  if ((int *)piVar2[3] != (int *)0x0) {
    (**(code **)(*(int *)piVar2[3] + 4))();
  }
  piVar2[3] = *piVar3;
  uStack_14 = 3;
  if (unaff_EDI != (int *)0x0) {
    (**(code **)(*unaff_EDI + 4))();
  }
  puVar4 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  local_1c._0_1_ = 6;
  iVar5 = FUN_004139f0((undefined4 *)*puVar4);
  piVar2[4] = iVar5;
  local_1c._0_1_ = 3;
  if (ppiStack_38 != (int **)0x0) {
    (*(code *)(*ppiStack_38)[1])();
  }
  piVar3 = STR_trick;
  pppiVar8 = &ppiStack_38;
  local_1c = CONCAT31(local_1c._1_3_,7);
  iVar5 = STR_true;
  puVar4 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  bVar1 = wstring_equals((undefined4 *)*puVar4,pppiVar8);
  *(bool *)((int)piVar2 + 0x15) = bVar1;
  if (piStack_40 != (int *)0x0) {
    (**(code **)(*piStack_40 + 4))();
  }
  ppiVar7 = &piStack_40;
  puVar4 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  ppiStack_38 = (int **)&stack0xffffffa0;
  bVar1 = wstring_equals((undefined4 *)*puVar4,ppiVar7);
  *(bool *)(piVar2 + 5) = bVar1;
  if (&stack0x00000000 != (undefined1 *)0x30) {
    (**(code **)(in_stack_ffffffd0 + 4))();
  }
  ppiStack_38 = (int **)&stack0xffffffa4;
  puVar4 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  piStack_40 = (int *)&stack0xffffff9c;
  iVar6 = FUN_004139f0((undefined4 *)*puVar4);
  piVar2[1] = iVar6;
  if (piVar3 != (int *)0x0) {
    (**(code **)(*piVar3 + 4))();
  }
  piStack_40 = (int *)&stack0xffffff9c;
  (**(code **)(**(int **)(iVar5 + 0x14) + 8))();
  ppiStack_38 = (int **)((uint)ppiStack_38 & 0xffffff00);
  (**(code **)(*piVar2 + 4))();
  return;
}

// ===== 0x44eb50  GameLogicXml::read_AddIngredientMsg  (349 байт)  [high: Level_core_neighbor_ai.cpp:13555. L13555: Имя +4 и STR_remove с логическим результатом +8; схема 0x43d5e0]
void GameLogicXml::read_AddIngredientMsg(int *param_1)

{
  bool bVar1;
  int *piVar2;
  int *piVar3;
  undefined4 *puVar4;
  int *unaff_EBP;
  int unaff_ESI;
  int *unaff_EDI;
  undefined4 *puVar5;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  int **ppiStack_38;
  int *local_20;
  undefined1 *local_1c;
  int *local_18;
  undefined1 uStack_14;
  
  ppiStack_38 = (int **)0x44eb7d;
  piVar2 = operator_new(0x10);
  if (piVar2 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2[1] = 0;
    *piVar2 = (int)&PTR_FUN_004e1b1c;
    piVar2[3] = 0;
  }
  local_20 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  local_4._0_1_ = 1;
  local_18 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  local_20 = (int *)&stack0xffffffcc;
  ppiStack_38 = &local_20;
  uStack_3c = 0x44ebe6;
  piVar3 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
    uStack_3c = 0x44ebf8;
    (*(code *)**(undefined4 **)*piVar3)();
  }
  if ((int *)piVar2[1] != (int *)0x0) {
    uStack_3c = 0x44ec04;
    (**(code **)(*(int *)piVar2[1] + 4))();
  }
  piVar2[1] = *piVar3;
  pvStack_c._0_1_ = 3;
  if (unaff_EBP != (int *)0x0) {
    uStack_3c = 0x44ec1c;
    (**(code **)(*unaff_EBP + 4))();
  }
  local_1c = (undefined1 *)&uStack_3c;
  uStack_3c = STR_true;
  local_18 = &uStack_40;
  puVar5 = (undefined4 *)&stack0xffffffd8;
  uStack_40 = STR_remove;
  puVar4 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  local_20 = (int *)&stack0xffffffb8;
  uStack_14 = 7;
  bVar1 = wstring_equals((undefined4 *)*puVar4,puVar5);
  *(bool *)(piVar2 + 2) = bVar1;
  uStack_14 = 3;
  if (unaff_EDI != (int *)0x0) {
    (**(code **)(*unaff_EDI + 4))();
  }
  local_20 = (int *)&stack0xffffffbc;
  (**(code **)(**(int **)(unaff_ESI + 0x14) + 8))();
  local_18 = (int *)((uint)local_18 & 0xffffff00);
  (**(code **)(*piVar2 + 4))();
  return;
}

// ===== 0x44ecb0  FUN_0044ecb0  (170 байт)
void __fastcall FUN_0044ecb0(int param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(8);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    *piVar1 = (int)&PTR_FUN_004e1b28;
    piVar1[1] = 0;
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  (**(code **)(**(int **)(param_1 + 0x14) + 8))();
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x44ed60  GameLogicXml::read_CombineMsg  (594 байт)  [high: Level_core_neighbor_ai.cpp:13667. L13667: STR_object2 и STR_sneaking; координаты +0x10 и vtable 0x4e7a14; схема 0x43df20]
void GameLogicXml::read_CombineMsg(int *param_1)

{
  bool bVar1;
  int *piVar2;
  int *piVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  int *unaff_EBP;
  int *unaff_EDI;
  int *piStack_48;
  int iStack_44;
  int *piStack_40;
  undefined4 uStack_3c;
  int **ppiStack_38;
  int *local_20;
  undefined4 local_1c;
  int *local_18;
  undefined1 uStack_14;
  
  ppiStack_38 = (int **)0x44ed8d;
  piVar2 = operator_new(0x20);
  if (piVar2 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2[1] = 0;
    piVar2[2] = 0;
    piVar2[3] = 0;
    *piVar2 = (int)&PTR_FUN_004e7a14;
    piVar2[7] = 0;
  }
  local_20 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  local_4._0_1_ = 1;
  local_18 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  local_20 = (int *)&stack0xffffffcc;
  ppiStack_38 = &local_20;
  uStack_3c = 0x44edfc;
  piVar3 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
    uStack_3c = 0x44ee0e;
    (*(code *)**(undefined4 **)*piVar3)();
  }
  if ((int *)piVar2[1] != (int *)0x0) {
    uStack_3c = 0x44ee1a;
    (**(code **)(*(int *)piVar2[1] + 4))();
  }
  piVar2[1] = *piVar3;
  if (unaff_EBP != (int *)0x0) {
    uStack_3c = 0x44ee32;
    (**(code **)(*unaff_EBP + 4))();
  }
  uStack_3c = STR_object2;
  piStack_40 = (int *)&stack0xffffffd8;
  iStack_44 = 0x44ee4d;
  piVar3 = (int *)(**(code **)(*param_1 + 0x14))();
  uStack_14 = 5;
  if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
    iStack_44 = 0x44ee5f;
    (*(code *)**(undefined4 **)*piVar3)();
  }
  if ((int *)piVar2[2] != (int *)0x0) {
    iStack_44 = 0x44ee6b;
    (**(code **)(*(int *)piVar2[2] + 4))();
  }
  piVar2[2] = *piVar3;
  uStack_14 = 3;
  if (unaff_EDI != (int *)0x0) {
    iStack_44 = 0x44ee83;
    (**(code **)(*unaff_EDI + 4))();
  }
  iStack_44 = STR_true;
  local_20 = (int *)&piStack_48;
  puVar5 = (undefined4 *)&stack0xffffffd0;
  piStack_48 = STR_sneaking;
  uStack_14 = 6;
  puVar4 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  local_1c._0_1_ = 8;
  bVar1 = wstring_equals((undefined4 *)*puVar4,puVar5);
  *(bool *)(piVar2 + 6) = bVar1;
  local_1c = CONCAT31(local_1c._1_3_,3);
  if (ppiStack_38 != (int **)0x0) {
    (*(code *)(*ppiStack_38)[1])();
  }
  piVar3 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar3)();
  }
  if ((int *)piVar2[3] != (int *)0x0) {
    (**(code **)(*(int *)piVar2[3] + 4))();
  }
  piVar2[3] = *piVar3;
  if (piStack_40 != (int *)0x0) {
    (**(code **)(*piStack_40 + 4))();
  }
  puVar5 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  ppiStack_38 = (int **)&stack0xffffffa4;
  FUN_00413e40(piVar2 + 4,piVar2 + 5,(undefined4 *)*puVar5);
  if (piStack_48 != (int *)0x0) {
    (**(code **)(*piStack_48 + 4))();
  }
  ppiStack_38 = (int **)&stack0xffffffa4;
  (**(code **)(**(int **)(iStack_44 + 0x14) + 8))();
  (**(code **)(*piVar2 + 4))();
  return;
}

// ===== 0x44efc0  GameLogicXml::read_ChangeMoveTypeMsg  (260 байт)  [high: Level_core_neighbor_ai.cpp:13784. L13784: Единственный признак sneaking +4; схема 0x43d710 и обработчик 0x43f500]
void __thiscall GameLogicXml::read_ChangeMoveTypeMsg(void *this,int *param_1)

{
  bool bVar1;
  int *piVar2;
  undefined4 *puVar3;
  int *unaff_ESI;
  int **ppiVar4;
  undefined4 local_2c;
  int *local_1c;
  int *local_18;
  undefined1 *local_14;
  undefined1 *local_10;
  
  local_2c = 0x44efeb;
  piVar2 = operator_new(0xc);
  if (piVar2 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    *piVar2 = (int)&PTR_FUN_004e1b34;
    piVar2[2] = 0;
  }
  local_1c = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  local_4._0_1_ = 1;
  local_18 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  local_4._0_1_ = 3;
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  local_14 = &stack0xffffffd8;
  local_10 = (undefined1 *)&local_2c;
  local_2c = STR_sneaking;
  ppiVar4 = &local_1c;
  puVar3 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  local_18 = (int *)&stack0xffffffcc;
  pvStack_c._0_1_ = 6;
  bVar1 = wstring_equals((undefined4 *)*puVar3,ppiVar4);
  *(bool *)(piVar2 + 1) = bVar1;
  if (unaff_ESI != (int *)0x0) {
    (**(code **)(*unaff_ESI + 4))();
  }
  local_18 = (int *)&stack0xffffffd0;
  (**(code **)(**(int **)((int)this + 0x14) + 8))();
  local_10 = (undefined1 *)((uint)local_10 & 0xffffff00);
  (**(code **)(*piVar2 + 4))();
  return;
}

// ===== 0x44f0d0  FUN_0044f0d0  (251 байт)
void __thiscall FUN_0044f0d0(void *this,int *param_1)

{
  int *piVar1;
  int *piVar2;
  void *unaff_EBX;
  int *unaff_EBP;
  
  piVar1 = operator_new(0xc);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    piVar1[1] = 0;
    *piVar1 = (int)&PTR_FUN_004e1b40;
    piVar1[2] = 0;
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[1] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[1] + 4))();
  }
  piVar1[1] = *piVar2;
  if (unaff_EBP != (int *)0x0) {
    (**(code **)(*unaff_EBP + 4))();
  }
  (**(code **)(**(int **)((int)this + 0x14) + 8))();
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x44f1d0  GameLogicXml::read_SetLevelSizeMsg  (325 байт)  [high: Level_core_neighbor_ai.cpp:13886. L13886: STR_size → пара +4 и целое +0x0c; схема 0x43dab0]
/* WARNING: Heritage AFTER dead removal. Example location: s0xffffffdc : 0x0044f2de */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void GameLogicXml::read_SetLevelSizeMsg(int *param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  int iVar3;
  int *unaff_EDI;
  int iVar4;
  code *in_stack_ffffffdc;
  
  piVar1 = operator_new(0x14);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    *piVar1 = (int)&PTR_FUN_004e1b4c;
    piVar1[4] = 0;
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  iVar4 = STR_size;
  puVar2 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  pvStack_c._0_1_ = 4;
  FUN_00413e40(piVar1 + 1,piVar1 + 2,(undefined4 *)*puVar2);
  if (unaff_EDI != (int *)0x0) {
    (**(code **)(*unaff_EDI + 4))();
  }
  puVar2 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  iVar3 = FUN_004139f0((undefined4 *)*puVar2);
  piVar1[3] = iVar3;
  if (&stack0x00000000 != (undefined1 *)0x1c) {
    (*in_stack_ffffffdc)();
  }
  (**(code **)(**(int **)(iVar4 + 0x14) + 8))();
  (**(code **)(*piVar1 + 4))();
  return;
}

// ===== 0x44f320  GameLogicXml::read_SetAnimMsg  (343 байт)  [high: Level_core_neighbor_ai.cpp:13936. L13936: STR_object +4 и второе имя +8 без номера кадра; схема 0x43db70]
void GameLogicXml::read_SetAnimMsg(int *param_1)

{
  int *piVar1;
  int *piVar2;
  int *unaff_EBP;
  int unaff_ESI;
  int *unaff_EDI;
  undefined4 uStackY_34;
  int **ppiStackY_30;
  int *local_18;
  undefined4 local_14;
  int *local_10;
  
  ppiStackY_30 = (int **)0x44f34d;
  piVar1 = operator_new(0x10);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    piVar1[1] = 0;
    piVar1[2] = 0;
    *piVar1 = (int)&PTR_FUN_004e1b58;
    piVar1[3] = 0;
  }
  local_18 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  local_10 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  local_18 = (int *)&stack0xffffffd4;
  ppiStackY_30 = &local_18;
  uStackY_34 = 0x44f3b9;
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    uStackY_34 = 0x44f3cb;
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[2] != (int *)0x0) {
    uStackY_34 = 0x44f3d7;
    (**(code **)(*(int *)piVar1[2] + 4))();
  }
  piVar1[2] = *piVar2;
  if (unaff_EBP != (int *)0x0) {
    uStackY_34 = 0x44f3ef;
    (**(code **)(*unaff_EBP + 4))();
  }
  uStackY_34 = STR_object;
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  local_14 = CONCAT31(local_14._1_3_,5);
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[1] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[1] + 4))();
  }
  piVar1[1] = *piVar2;
  local_14 = CONCAT31(local_14._1_3_,3);
  if (unaff_EDI != (int *)0x0) {
    (**(code **)(*unaff_EDI + 4))();
  }
  (**(code **)(**(int **)(unaff_ESI + 0x14) + 8))();
  local_18 = (int *)((uint)local_18 & 0xffffff00);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x44f480  FUN_0044f480  (170 байт)
void __fastcall FUN_0044f480(int param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(8);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    *piVar1 = (int)&PTR_FUN_004e75c4;
    piVar1[1] = 0;
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  (**(code **)(**(int **)(param_1 + 0x14) + 8))();
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x44f530  GameLogicXml::read_PauseActorMsg  (251 байт)  [high: Level_core_neighbor_ai.cpp:14044. L14044: vtable 0x4e7984 как у 0x409880 из команды pause_neighbor в 0x408340; схема 0x43dcb0]
void __thiscall GameLogicXml::read_PauseActorMsg(void *this,int *param_1)

{
  int *piVar1;
  int *piVar2;
  void *unaff_EBX;
  int *unaff_EBP;
  
  piVar1 = operator_new(0xc);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    piVar1[1] = 0;
    *piVar1 = (int)&PTR_FUN_004e7984;
    piVar1[2] = 0;
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[1] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[1] + 4))();
  }
  piVar1[1] = *piVar2;
  if (unaff_EBP != (int *)0x0) {
    (**(code **)(*unaff_EBP + 4))();
  }
  (**(code **)(**(int **)((int)this + 0x14) + 8))();
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x44f630  FUN_0044f630  (343 байт)
void FUN_0044f630(int *param_1)

{
  int *piVar1;
  int *piVar2;
  int *unaff_EBP;
  int unaff_ESI;
  int *unaff_EDI;
  undefined4 uStackY_34;
  int **ppiStackY_30;
  int *local_18;
  undefined4 local_14;
  int *local_10;
  
  ppiStackY_30 = (int **)0x44f65d;
  piVar1 = operator_new(0x10);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    piVar1[1] = 0;
    piVar1[2] = 0;
    *piVar1 = (int)&PTR_FUN_004e1b64;
    piVar1[3] = 0;
  }
  local_18 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  local_10 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  local_18 = (int *)&stack0xffffffd4;
  ppiStackY_30 = &local_18;
  uStackY_34 = 0x44f6c9;
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    uStackY_34 = 0x44f6db;
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[1] != (int *)0x0) {
    uStackY_34 = 0x44f6e7;
    (**(code **)(*(int *)piVar1[1] + 4))();
  }
  piVar1[1] = *piVar2;
  if (unaff_EBP != (int *)0x0) {
    uStackY_34 = 0x44f6ff;
    (**(code **)(*unaff_EBP + 4))();
  }
  uStackY_34 = STR_gfx;
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  local_14 = CONCAT31(local_14._1_3_,5);
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[2] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[2] + 4))();
  }
  piVar1[2] = *piVar2;
  local_14 = CONCAT31(local_14._1_3_,3);
  if (unaff_EDI != (int *)0x0) {
    (**(code **)(*unaff_EDI + 4))();
  }
  (**(code **)(**(int **)(unaff_ESI + 0x14) + 8))();
  local_18 = (int *)((uint)local_18 & 0xffffff00);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x44f790  GameLogicXml::read_GameOverAnimMsg  (260 байт)  [high: Level_core_neighbor_ai.cpp:14167. L14167: STR_won +4 и vtable 0x4e09d4 из 0x437de0; схема 0x43de20]
void __thiscall GameLogicXml::read_GameOverAnimMsg(void *this,int *param_1)

{
  bool bVar1;
  int *piVar2;
  undefined4 *puVar3;
  int *unaff_ESI;
  int **ppiVar4;
  undefined4 local_2c;
  int *local_1c;
  int *local_18;
  undefined1 *local_14;
  undefined1 *local_10;
  
  local_2c = 0x44f7bb;
  piVar2 = operator_new(0xc);
  if (piVar2 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    *piVar2 = (int)&PTR_FUN_004e09d4;
    piVar2[2] = 0;
  }
  local_1c = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  local_4._0_1_ = 1;
  local_18 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  local_4._0_1_ = 3;
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  local_14 = &stack0xffffffd8;
  local_10 = (undefined1 *)&local_2c;
  local_2c = STR_won;
  ppiVar4 = &local_1c;
  puVar3 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  local_18 = (int *)&stack0xffffffcc;
  pvStack_c._0_1_ = 6;
  bVar1 = wstring_equals((undefined4 *)*puVar3,ppiVar4);
  *(bool *)(piVar2 + 1) = bVar1;
  if (unaff_ESI != (int *)0x0) {
    (**(code **)(*unaff_ESI + 4))();
  }
  local_18 = (int *)&stack0xffffffd0;
  (**(code **)(**(int **)((int)this + 0x14) + 8))();
  local_10 = (undefined1 *)((uint)local_10 & 0xffffff00);
  (**(code **)(*piVar2 + 4))();
  return;
}

// ===== 0x44f8a0  FUN_0044f8a0  (170 байт)
void __fastcall FUN_0044f8a0(int param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(8);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    *piVar1 = (int)&PTR_FUN_004e1b70;
    piVar1[1] = 0;
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  (**(code **)(**(int **)(param_1 + 0x14) + 8))();
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x44f950  FUN_0044f950  (431 байт)
void FUN_0044f950(int *param_1)

{
  bool bVar1;
  int *piVar2;
  int *piVar3;
  undefined4 *puVar4;
  int *unaff_EBP;
  int *unaff_EDI;
  int *piStackY_4c;
  undefined4 *puVar5;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  int **ppiStack_38;
  int iVar6;
  int *local_20;
  undefined1 *local_1c;
  int *local_18;
  undefined1 uStack_14;
  
  ppiStack_38 = (int **)0x44f97d;
  piVar2 = operator_new(0x14);
  if (piVar2 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2[1] = 0;
    piVar2[2] = 0;
    *piVar2 = (int)&PTR_FUN_004e77e4;
    piVar2[4] = 0;
  }
  local_20 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  local_4._0_1_ = 1;
  local_18 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  local_20 = (int *)&stack0xffffffcc;
  ppiStack_38 = &local_20;
  uStack_3c = 0x44f9e9;
  iVar6 = STR_name;
  piVar3 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
    uStack_3c = 0x44f9fb;
    (*(code *)**(undefined4 **)*piVar3)();
  }
  if ((int *)piVar2[1] != (int *)0x0) {
    uStack_3c = 0x44fa07;
    (**(code **)(*(int *)piVar2[1] + 4))();
  }
  piVar2[1] = *piVar3;
  pvStack_c._0_1_ = 3;
  if (unaff_EBP != (int *)0x0) {
    uStack_3c = 0x44fa1f;
    (**(code **)(*unaff_EBP + 4))();
  }
  local_1c = (undefined1 *)&uStack_3c;
  uStack_3c = STR_true;
  local_18 = &uStack_40;
  puVar5 = (undefined4 *)&stack0xffffffd8;
  uStack_40 = STR_sneaking;
  puVar4 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  local_20 = (int *)&stack0xffffffb8;
  uStack_14 = 7;
  piStackY_4c = (int *)0x44fa63;
  bVar1 = wstring_equals((undefined4 *)*puVar4,puVar5);
  *(bool *)(piVar2 + 3) = bVar1;
  uStack_14 = 3;
  if (unaff_EDI != (int *)0x0) {
    (**(code **)(*unaff_EDI + 4))();
  }
  local_20 = (int *)&stack0xffffffbc;
  piStackY_4c = (int *)0x44fa96;
  piVar3 = (int *)(**(code **)(*param_1 + 0x14))();
  local_1c = (undefined1 *)CONCAT31(local_1c._1_3_,8);
  if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
    piStackY_4c = (int *)0x44faa7;
    (*(code *)**(undefined4 **)*piVar3)();
  }
  if ((int *)piVar2[2] != (int *)0x0) {
    piStackY_4c = (int *)0x44fab3;
    (**(code **)(*(int *)piVar2[2] + 4))();
  }
  piVar2[2] = *piVar3;
  local_1c = (undefined1 *)CONCAT31(local_1c._1_3_,3);
  if (ppiStack_38 != (int **)0x0) {
    piStackY_4c = (int *)0x44faca;
    (*(code *)(*ppiStack_38)[1])();
  }
  piStackY_4c = piVar2;
  (**(code **)(**(int **)(iVar6 + 0x14) + 8))();
  local_20 = (int *)((uint)local_20 & 0xffffff00);
  (**(code **)(*piVar2 + 4))();
  return;
}

// ===== 0x44fb00  FUN_0044fb00  (431 байт)
void FUN_0044fb00(int *param_1)

{
  bool bVar1;
  int *piVar2;
  int *piVar3;
  undefined4 *puVar4;
  int *unaff_EBP;
  int *unaff_EDI;
  int *piStackY_4c;
  undefined4 *puVar5;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  int **ppiStack_38;
  int iVar6;
  int *local_20;
  undefined1 *local_1c;
  int *local_18;
  undefined1 uStack_14;
  
  ppiStack_38 = (int **)0x44fb2d;
  piVar2 = operator_new(0x14);
  if (piVar2 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2[1] = 0;
    piVar2[2] = 0;
    *piVar2 = (int)&PTR_FUN_004e1b7c;
    piVar2[4] = 0;
  }
  local_20 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  local_4._0_1_ = 1;
  local_18 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  local_20 = (int *)&stack0xffffffcc;
  ppiStack_38 = &local_20;
  uStack_3c = 0x44fb99;
  iVar6 = STR_name;
  piVar3 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
    uStack_3c = 0x44fbab;
    (*(code *)**(undefined4 **)*piVar3)();
  }
  if ((int *)piVar2[1] != (int *)0x0) {
    uStack_3c = 0x44fbb7;
    (**(code **)(*(int *)piVar2[1] + 4))();
  }
  piVar2[1] = *piVar3;
  pvStack_c._0_1_ = 3;
  if (unaff_EBP != (int *)0x0) {
    uStack_3c = 0x44fbcf;
    (**(code **)(*unaff_EBP + 4))();
  }
  local_1c = (undefined1 *)&uStack_3c;
  uStack_3c = STR_true;
  local_18 = &uStack_40;
  puVar5 = (undefined4 *)&stack0xffffffd8;
  uStack_40 = STR_sneaking;
  puVar4 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  local_20 = (int *)&stack0xffffffb8;
  uStack_14 = 7;
  piStackY_4c = (int *)0x44fc13;
  bVar1 = wstring_equals((undefined4 *)*puVar4,puVar5);
  *(bool *)(piVar2 + 3) = bVar1;
  uStack_14 = 3;
  if (unaff_EDI != (int *)0x0) {
    (**(code **)(*unaff_EDI + 4))();
  }
  local_20 = (int *)&stack0xffffffbc;
  piStackY_4c = (int *)0x44fc46;
  piVar3 = (int *)(**(code **)(*param_1 + 0x14))();
  local_1c = (undefined1 *)CONCAT31(local_1c._1_3_,8);
  if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
    piStackY_4c = (int *)0x44fc57;
    (*(code *)**(undefined4 **)*piVar3)();
  }
  if ((int *)piVar2[2] != (int *)0x0) {
    piStackY_4c = (int *)0x44fc63;
    (**(code **)(*(int *)piVar2[2] + 4))();
  }
  piVar2[2] = *piVar3;
  local_1c = (undefined1 *)CONCAT31(local_1c._1_3_,3);
  if (ppiStack_38 != (int **)0x0) {
    piStackY_4c = (int *)0x44fc7a;
    (*(code *)(*ppiStack_38)[1])();
  }
  piStackY_4c = piVar2;
  (**(code **)(**(int **)(iVar6 + 0x14) + 8))();
  local_20 = (int *)((uint)local_20 & 0xffffff00);
  (**(code **)(*piVar2 + 4))();
  return;
}

// ===== 0x44fcb0  GameLogicXml::read_GoToPosMsg  (597 байт)  [high: Level_core_neighbor_ai.cpp:14460. L14460: Координаты +0x0c и байты +0x14/+0x15; vtable 0x4e79fc как у 0x4097e0; схема 0x43e250]
void GameLogicXml::read_GoToPosMsg(int *param_1)

{
  bool bVar1;
  int *piVar2;
  undefined4 *puVar3;
  int *piVar4;
  undefined4 *puVar5;
  int *piVar6;
  int *unaff_EBP;
  int *unaff_EDI;
  int *piStackY_5c;
  int ***pppiVar7;
  int *piStack_48;
  int iVar8;
  int **ppiStack_38;
  int *local_20;
  undefined1 *local_1c;
  int *local_18;
  undefined1 uStack_14;
  
  ppiStack_38 = (int **)0x44fcdd;
  piVar2 = operator_new(0x1c);
  if (piVar2 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2[1] = 0;
    piVar2[2] = 0;
    *piVar2 = (int)&PTR_FUN_004e79fc;
    piVar2[6] = 0;
  }
  local_20 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  local_4._0_1_ = 1;
  local_18 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  local_20 = (int *)&stack0xffffffcc;
  ppiStack_38 = &local_20;
  puVar3 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  local_1c = &stack0xffffffc4;
  pvStack_c._0_1_ = 4;
  piStack_48 = (int *)0x44fd67;
  FUN_00413e40(piVar2 + 3,piVar2 + 4,(undefined4 *)*puVar3);
  if (unaff_EBP != (int *)0x0) {
    (**(code **)(*unaff_EBP + 4))();
  }
  local_1c = &stack0xffffffc4;
  piVar6 = (int *)&stack0xffffffd8;
  piVar4 = (int *)(**(code **)(*param_1 + 0x14))();
  uStack_14 = 5;
  if ((undefined4 *)*piVar4 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar4)();
  }
  if ((int *)piVar2[1] != (int *)0x0) {
    (**(code **)(*(int *)piVar2[1] + 4))();
  }
  piVar2[1] = *piVar4;
  uStack_14 = 3;
  if (unaff_EDI != (int *)0x0) {
    (**(code **)(*unaff_EDI + 4))();
  }
  local_20 = (int *)&piStack_48;
  puVar3 = (undefined4 *)&stack0xffffffd0;
  piStack_48 = STR_sneaking;
  uStack_14 = 6;
  iVar8 = STR_true;
  puVar5 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  local_1c._0_1_ = 8;
  bVar1 = wstring_equals((undefined4 *)*puVar5,puVar3);
  *(bool *)(piVar2 + 5) = bVar1;
  local_1c._0_1_ = 3;
  if (ppiStack_38 != (int **)0x0) {
    (*(code *)(*ppiStack_38)[1])();
  }
  pppiVar7 = &ppiStack_38;
  local_1c = (undefined1 *)CONCAT31(local_1c._1_3_,9);
  puVar3 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  piStackY_5c = (int *)0x44fe6a;
  bVar1 = wstring_equals((undefined4 *)*puVar3,pppiVar7);
  *(bool *)((int)piVar2 + 0x15) = bVar1;
  if (piVar6 != (int *)0x0) {
    (**(code **)(*piVar6 + 4))();
  }
  piStackY_5c = (int *)0x44fe9c;
  piVar6 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar6 != (undefined4 *)0x0) {
    piStackY_5c = (int *)0x44fead;
    (*(code *)**(undefined4 **)*piVar6)();
  }
  if ((int *)piVar2[2] != (int *)0x0) {
    piStackY_5c = (int *)0x44feb9;
    (**(code **)(*(int *)piVar2[2] + 4))();
  }
  piVar2[2] = *piVar6;
  if (piStack_48 != (int *)0x0) {
    piStackY_5c = (int *)0x44fecf;
    (**(code **)(*piStack_48 + 4))();
  }
  ppiStack_38 = &piStackY_5c;
  piStackY_5c = piVar2;
  (**(code **)(**(int **)(iVar8 + 0x14) + 8))();
  (**(code **)(*piVar2 + 4))();
  return;
}

// ===== 0x44ff10  GameLogicXml::read_ActivateAnimMsg  (413 байт)  [high: Level_core_neighbor_ai.cpp:14574. L14574: Объект и анимация плюс целый кадр +0x0c; vtable 0x4e098c как в 0x4377f0; схема 0x43e390]
/* WARNING: Heritage AFTER dead removal. Example location: s0xffffffe4 : 0x00450073 */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void GameLogicXml::read_ActivateAnimMsg(int *param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 *puVar3;
  int iVar4;
  int *unaff_EBP;
  int *unaff_EDI;
  int iVar5;
  int local_1c;
  
  piVar1 = operator_new(0x14);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    piVar1[1] = 0;
    piVar1[2] = 0;
    *piVar1 = (int)&PTR_FUN_004e098c;
    piVar1[4] = 0;
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  iVar5 = STR_object;
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[1] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[1] + 4))();
  }
  piVar1[1] = *piVar2;
  if (unaff_EBP != (int *)0x0) {
    (**(code **)(*unaff_EBP + 4))();
  }
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[2] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[2] + 4))();
  }
  piVar1[2] = *piVar2;
  if (unaff_EDI != (int *)0x0) {
    (**(code **)(*unaff_EDI + 4))();
  }
  puVar3 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  iVar4 = FUN_004139f0((undefined4 *)*puVar3);
  piVar1[3] = iVar4;
  local_1c = CONCAT31((int3)((uint)&stack0xffffffd0 >> 8),3);
  if (&stack0x00000000 != (undefined1 *)0x1c) {
    (**(code **)(local_1c + 4))();
  }
  (**(code **)(**(int **)(iVar5 + 0x14) + 8))();
  (**(code **)(*piVar1 + 4))();
  return;
}

// ===== 0x4500b0  FUN_004500b0  (37 байт)
void __fastcall FUN_004500b0(void *param_1)

{
  *(int *)((int)param_1 + 0x18) = *(int *)((int)param_1 + 0x18) + -1;
  if ((*(int *)((int)param_1 + 0x18) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_0044cd30((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x4500e0  FUN_004500e0  (5 байт)
void __fastcall thunk_FUN_0044cd30(int param_1)

{
  undefined4 uStack_4;
  
  uStack_4 = 0;
  if (*(int **)(param_1 + 0x14) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x14) + 4))();
  }
  *(undefined4 *)(param_1 + 0x14) = 0;
  uStack_4 = 0xffffffff;
  FUN_0044c300(param_1);
  return;
}

// ===== 0x4500f0  FUN_004500f0  (37 байт)
void __fastcall FUN_004500f0(void *param_1)

{
  *(int *)((int)param_1 + 0x18) = *(int *)((int)param_1 + 0x18) + -1;
  if ((*(int *)((int)param_1 + 0x18) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_0044c300((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x450120  FUN_00450120  (5 байт)
void __fastcall thunk_FUN_0044c300(int param_1)

{
  uint uStack_4;
  
  uStack_4 = 1;
  if (*(int **)(param_1 + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0xc) + 4))();
  }
  *(undefined4 *)(param_1 + 0xc) = 0;
  uStack_4 = uStack_4 & 0xffffff00;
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

// ===== 0x450130  FUN_00450130  (107 байт)
void __cdecl FUN_00450130(int *param_1,int param_2,int *param_3)

{
  undefined4 *puVar1;
  undefined4 *unaff_FS_OFFSET;
  undefined4 local_10;
  undefined1 *puStack_c;
  undefined1 local_8;
  undefined3 uStack_7;
  
  puStack_c = &LAB_0048e8b1;
  local_10 = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = &local_10;
  uStack_7 = 0;
  for (; param_2 != 0; param_2 = param_2 + -1) {
    local_8 = 1;
    if (param_1 != (int *)0x0) {
      puVar1 = (undefined4 *)*param_3;
      *param_1 = (int)puVar1;
      if (puVar1 != (undefined4 *)0x0) {
        (**(code **)*puVar1)();
      }
    }
    param_1 = param_1 + 1;
  }
  *unaff_FS_OFFSET = local_10;
  return;
}

// ===== 0x45018a  FUN_0045018a  (37 байт)
void Catch_0045018a(void)

{
  int *piVar1;
  int unaff_EBP;
  int *piVar2;
  
  piVar1 = *(int **)(unaff_EBP + 8);
  for (piVar2 = *(int **)(unaff_EBP + -0x14); piVar2 != piVar1; piVar2 = piVar2 + 1) {
    FUN_00437530(piVar2);
  }
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x4501c0  GameLogicXml::read_AddObjectTriggerMsg  (579 байт)  [high: Level_core_neighbor_ai.cpp:14755. L14755: STR_behavior STR_flag STR_actionactor; ссылка на объект +0x14; схема 0x43d7a0]
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void GameLogicXml::read_AddObjectTriggerMsg(int *param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 *puVar3;
  int iVar4;
  int *unaff_EBP;
  int *unaff_EDI;
  int *piStackY_58;
  int **ppiStackY_54;
  undefined4 uStackY_50;
  int ***pppiStackY_4c;
  int iStack_40;
  int *piStack_3c;
  undefined1 *puStack_38;
  int **ppiStack_34;
  int *local_1c [2];
  int *local_14;
  
  ppiStack_34 = (int **)0x4501ed;
  piVar1 = operator_new(0x1c);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    piVar1[1] = 0;
    piVar1[2] = 0;
    piVar1[3] = 0;
    piVar1[5] = 0;
    *piVar1 = (int)&PTR_FUN_004e1b88;
    piVar1[6] = 0;
  }
  local_1c[0] = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  local_14 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  local_1c[0] = (int *)&stack0xffffffd0;
  ppiStack_34 = local_1c;
  puStack_38 = (undefined1 *)0x45025f;
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    puStack_38 = (undefined1 *)0x450271;
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[1] != (int *)0x0) {
    puStack_38 = (undefined1 *)0x45027d;
    (**(code **)(*(int *)piVar1[1] + 4))();
  }
  piVar1[1] = *piVar2;
  if (unaff_EBP != (int *)0x0) {
    puStack_38 = (undefined1 *)0x450295;
    (**(code **)(*unaff_EBP + 4))();
  }
  puStack_38 = (undefined1 *)STR_behavior;
  piStack_3c = (int *)&stack0xffffffdc;
  iStack_40 = 0x4502b0;
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  local_14 = (int *)CONCAT31(local_14._1_3_,5);
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    iStack_40 = 0x4502c2;
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[3] != (int *)0x0) {
    iStack_40 = 0x4502ce;
    (**(code **)(*(int *)piVar1[3] + 4))();
  }
  piVar1[3] = *piVar2;
  local_14 = (int *)CONCAT31(local_14._1_3_,3);
  if (unaff_EDI != (int *)0x0) {
    iStack_40 = 0x4502e6;
    (**(code **)(*unaff_EDI + 4))();
  }
  iStack_40 = STR_flag;
  puVar3 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  local_1c[0]._0_1_ = 6;
  pppiStackY_4c = (int ***)0x450316;
  iVar4 = FUN_004139f0((undefined4 *)*puVar3);
  piVar1[4] = iVar4;
  local_1c[0] = (int *)CONCAT31(local_1c[0]._1_3_,3);
  if (ppiStack_34 != (int **)0x0) {
    (*(code *)(*ppiStack_34)[1])();
  }
  pppiStackY_4c = &ppiStack_34;
  uStackY_50 = 0x450349;
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    uStackY_50 = 0x45035b;
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[5] != (int *)0x0) {
    uStackY_50 = 0x450367;
    (**(code **)(*(int *)piVar1[5] + 4))();
  }
  piVar1[5] = *piVar2;
  if (piStack_3c != (int *)0x0) {
    uStackY_50 = 0x45037f;
    (**(code **)(*piStack_3c + 4))();
  }
  uStackY_50 = STR_actionactor;
  ppiStackY_54 = &piStack_3c;
  piStackY_58 = (int *)0x45039a;
  piVar2 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    piStackY_58 = (int *)0x4503ab;
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[2] != (int *)0x0) {
    piStackY_58 = (int *)0x4503b7;
    (**(code **)(*(int *)piVar1[2] + 4))();
  }
  piVar1[2] = *piVar2;
  if (&stack0x00000000 != (undefined1 *)0x2c) {
    piStackY_58 = (int *)0x4503ce;
    (**(code **)(CONCAT31((int3)((uint)&iStack_40 >> 8),3) + 4))();
  }
  puStack_38 = (undefined1 *)&piStackY_58;
  piStackY_58 = piVar1;
  (**(code **)(**(int **)(iStack_40 + 0x14) + 8))();
  (**(code **)(*piVar1 + 4))();
  return;
}

// ===== 0x450410  GameLogicXml::read_AddNoiseTriggerMsg  (488 байт)  [high: Level_core_neighbor_ai.cpp:14889. L14889: STR_behavior +0x0c и два целых flag и noise по +0x10/+0x14; схема 0x43d8f0]
/* WARNING: Heritage AFTER dead removal. Example location: s0xffffffdc : 0x004505be */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void GameLogicXml::read_AddNoiseTriggerMsg(int *param_1)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  undefined4 *puVar4;
  int iVar5;
  int *unaff_EBP;
  int *unaff_EDI;
  undefined1 *puVar6;
  int in_stack_ffffffdc;
  int local_1c;
  
  piVar2 = operator_new(0x1c);
  if (piVar2 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2[1] = 0;
    piVar2[2] = 0;
    piVar2[3] = 0;
    *piVar2 = (int)&PTR_FUN_004e1b94;
    piVar2[6] = 0;
  }
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  local_4._0_1_ = 1;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  piVar3 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar3)();
  }
  if ((int *)piVar2[1] != (int *)0x0) {
    (**(code **)(*(int *)piVar2[1] + 4))();
  }
  piVar2[1] = *piVar3;
  if (unaff_EBP != (int *)0x0) {
    (**(code **)(*unaff_EBP + 4))();
  }
  iVar1 = STR_behavior;
  piVar3 = (int *)(**(code **)(*param_1 + 0x14))();
  if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar3)();
  }
  if ((int *)piVar2[3] != (int *)0x0) {
    (**(code **)(*(int *)piVar2[3] + 4))();
  }
  piVar2[3] = *piVar3;
  if (unaff_EDI != (int *)0x0) {
    (**(code **)(*unaff_EDI + 4))();
  }
  puVar4 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  iVar5 = FUN_004139f0((undefined4 *)*puVar4);
  piVar2[4] = iVar5;
  local_1c = CONCAT31((int3)((uint)&stack0xffffffd0 >> 8),3);
  if (&stack0x00000000 != (undefined1 *)0x1c) {
    (**(code **)(local_1c + 4))();
  }
  puVar4 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  iVar5 = FUN_004139f0((undefined4 *)*puVar4);
  piVar2[5] = iVar5;
  if (&stack0x00000000 != &DAT_000024) {
    (**(code **)(in_stack_ffffffdc + 4))();
  }
  puVar6 = &stack0xffffffb0;
  (**(code **)(**(int **)(iVar1 + 0x14) + 8))();
  (**(code **)(*piVar2 + 4))();
  return;
}

// ===== 0x450600  FUN_00450600  (40 байт)
void FUN_00450600(int *param_1,int *param_2,int *param_3)

{
  FUN_0044d040(param_1,param_2,param_3);
  return;
}

// ===== 0x450630  FUN_00450630  (39 байт)
int * FUN_00450630(int *param_1,int param_2,int *param_3)

{
  FUN_00450130(param_1,param_2,param_3);
  return param_1 + param_2;
}

// ===== 0x450660  FUN_00450660  (700 байт)
void __thiscall FUN_00450660(void *this,int *param_1,int *param_2,int *param_3)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  undefined4 uVar6;
  int iVar7;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048e918;
  local_10 = ExceptionList;
  piVar5 = (int *)*param_3;
  param_3 = piVar5;
  if (piVar5 != (int *)0x0) {
    (**(code **)*piVar5)();
  }
  piVar4 = param_2;
  iVar3 = *(int *)((int)this + 4);
  local_8 = 0;
  if (iVar3 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = *(int *)((int)this + 0xc) - iVar3 >> 2;
  }
  if (param_2 != (int *)0x0) {
    if (iVar3 == 0) {
      iVar7 = 0;
    }
    else {
      iVar7 = *(int *)((int)this + 8) - iVar3 >> 2;
    }
    if ((int *)(0x3fffffffU - iVar7) < param_2) {
      FUN_00438de0();
      piVar5 = param_3;
    }
    else {
      if (iVar3 == 0) {
        iVar7 = 0;
      }
      else {
        iVar7 = *(int *)((int)this + 8) - iVar3 >> 2;
      }
      if (uVar2 < (uint)(iVar7 + (int)param_2)) {
        if (0x3fffffff - (uVar2 >> 1) < uVar2) {
          uVar2 = 0;
        }
        else {
          uVar2 = uVar2 + (uVar2 >> 1);
        }
        if (iVar3 == 0) {
          iVar7 = 0;
        }
        else {
          iVar7 = *(int *)((int)this + 8) - iVar3 >> 2;
        }
        if (uVar2 < (uint)(iVar7 + (int)param_2)) {
          if (iVar3 == 0) {
            iVar3 = 0;
          }
          else {
            iVar3 = *(int *)((int)this + 8) - iVar3 >> 2;
          }
          uVar2 = iVar3 + (int)param_2;
        }
        piVar4 = operator_new(uVar2 * 4);
        local_8 = CONCAT31(local_8._1_3_,1);
        piVar5 = FUN_0044d040(*(int **)((int)this + 4),param_1,piVar4);
        FUN_00450130(piVar5,(int)param_2,(int *)&param_3);
        FUN_0044d040(param_1,*(int **)((int)this + 8),piVar5 + (int)param_2);
        piVar5 = *(int **)((int)this + 4);
        local_8 = 0;
        if (piVar5 == (int *)0x0) {
          iVar3 = 0;
        }
        else {
          iVar3 = *(int *)((int)this + 8) - (int)piVar5 >> 2;
        }
        iVar3 = (int)param_2 + iVar3;
        if (piVar5 != (int *)0x0) {
          FUN_00443d60(piVar5,*(int **)((int)this + 8));
          _free(*(void **)((int)this + 4));
        }
        *(int **)((int)this + 0xc) = piVar4 + uVar2;
        *(int **)((int)this + 8) = piVar4 + iVar3;
        *(int **)((int)this + 4) = piVar4;
        piVar5 = param_3;
      }
      else {
        piVar5 = *(int **)((int)this + 8);
        if ((int *)((int)piVar5 - (int)param_1 >> 2) < param_2) {
          iVar3 = (int)param_2 * 4;
          FUN_00450600(param_1,piVar5,param_1 + (int)param_2);
          local_8 = CONCAT31(local_8._1_3_,3);
          FUN_00450630(*(int **)((int)this + 8),
                       (int)param_2 - ((int)*(int **)((int)this + 8) - (int)param_1 >> 2),
                       (int *)&param_3);
          iVar3 = *(int *)((int)this + 8) + iVar3;
          *(int *)((int)this + 8) = iVar3;
          piVar4 = (int *)(iVar3 + (int)piVar4 * -4);
          local_8 = 0;
        }
        else {
          param_2 = piVar5 + -(int)param_2;
          uVar6 = FUN_00450600(param_2,piVar5,piVar5);
          piVar1 = param_2;
          *(undefined4 *)((int)this + 8) = uVar6;
          param_2 = (int *)&stack0xffffffc4;
          FUN_00448760(&param_2,param_1,piVar1,piVar5);
          piVar4 = param_1 + (int)piVar4;
        }
        param_2 = (int *)&stack0xffffffc4;
        FUN_00443850(param_1,piVar4,(int *)&param_3);
        piVar5 = param_3;
      }
    }
  }
  local_8 = 0xffffffff;
  if (piVar5 != (int *)0x0) {
    (**(code **)(*piVar5 + 4))();
  }
  return;
}

// ===== 0x450807  FUN_00450807  (34 байт)
void Catch_00450807(void)

{
  int *_Memory;
  int unaff_EBP;
  
  _Memory = *(int **)(unaff_EBP + -0x20);
  FUN_00443d60(_Memory,*(int **)(unaff_EBP + -0x14));
  _free(_Memory);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x4508a6  FUN_004508a6  (35 байт)
void Catch_004508a6(void)

{
  int iVar1;
  int unaff_EBP;
  
  iVar1 = *(int *)(unaff_EBP + 0xc) * 4;
  FUN_00443d60((int *)(iVar1 + *(int *)(unaff_EBP + 8)),
               (int *)(*(int *)(*(int *)(unaff_EBP + -0x18) + 8) + iVar1));
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x450970  FUN_00450970  (102 байт)
void __thiscall FUN_00450970(void *this,int *param_1)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = *(int *)((int)this + 4);
  if ((iVar1 != 0) &&
     ((uint)(*(int *)((int)this + 8) - iVar1 >> 2) < (uint)(*(int *)((int)this + 0xc) - iVar1 >> 2))
     ) {
    piVar2 = *(int **)((int)this + 8);
    FUN_00450130(piVar2,1,param_1);
    *(int **)((int)this + 8) = piVar2 + 1;
    return;
  }
  FUN_00450660(this,*(int **)((int)this + 8),(int *)0x1,param_1);
  return;
}

// ===== 0x4509e0  FUN_004509e0  (351 байт)
void __thiscall FUN_004509e0(void *this,int *param_1)

{
  int iVar1;
  undefined1 uVar2;
  undefined4 *puVar3;
  uint uVar4;
  uint uVar5;
  int *piVar6;
  int unaff_EBX;
  int *unaff_EBP;
  int *piVar7;
  
  puVar3 = (undefined4 *)(**(code **)(*param_1 + 0x14))();
  pvStack_c._0_1_ = 1;
  uVar4 = FUN_004139f0((undefined4 *)*puVar3);
  pvStack_c._0_1_ = 0;
  if (unaff_EBP != (int *)0x0) {
    (**(code **)(*unaff_EBP + 4))();
  }
  while( true ) {
    if (*(int *)((int)this + 8) == 0) {
      uVar5 = 0;
    }
    else {
      uVar5 = *(int *)((int)this + 0xc) - *(int *)((int)this + 8) >> 2;
    }
    if (uVar4 <= uVar5) break;
    unaff_EBP = (int *)0x0;
    iVar1 = *(int *)((int)this + 8);
    pvStack_c._0_1_ = 2;
    uVar2 = pvStack_c._0_1_;
    pvStack_c._0_1_ = 2;
    if ((iVar1 == 0) ||
       ((uint)(*(int *)((int)this + 0x10) - iVar1 >> 2) <=
        (uint)(*(int *)((int)this + 0xc) - iVar1 >> 2))) {
      pvStack_c._0_1_ = uVar2;
      FUN_00450660((void *)((int)this + 4),*(int **)((int)this + 0xc),(int *)0x1,
                   (int *)&stack0xffffffe0);
      pvStack_c._0_1_ = 0;
    }
    else {
      piVar6 = *(int **)((int)this + 0xc);
      FUN_00450130(piVar6,1,(int *)&stack0xffffffe0);
      *(int **)((int)this + 0xc) = piVar6 + 1;
      pvStack_c._0_1_ = 0;
    }
  }
  piVar6 = (int *)createMsgList();
  piVar7 = (int *)(unaff_EBX + 0x14);
  if ((undefined4 *)*piVar6 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar6)();
  }
  if ((int *)*piVar7 != (int *)0x0) {
    (**(code **)(*(int *)*piVar7 + 4))();
  }
  *piVar7 = *piVar6;
  if (unaff_EBP != (int *)0x0) {
    (**(code **)(*unaff_EBP + 4))();
  }
  FUN_00450970((void *)((int)this + 4),piVar7);
  return;
}

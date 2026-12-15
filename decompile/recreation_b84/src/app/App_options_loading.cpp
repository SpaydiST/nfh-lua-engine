// Загрузка strings.xml/briefing, GameOptions, экран загрузки
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x409110–0x40bf60, функций: 68.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// B84 static: см. ../../EPISODE_INTRO_B84.md и ../../tools/verify_episode_intro_b84.py.
// 409110, 4091cc, 4092a3, 40935e — части одного пути с EDI=view, общим EBP
// и EH-блоками; не вызывать их как четыре самостоятельные C++ функции.
// Успешный путь без ref/EH (v — виртуальный вызов, смещения в hex):
//   q = createMsgList(); strings = v(view[08],44)(); v(strings,18)()
//   load(path) = v(strings,14)(v(404d40(...),14)(path))
//   load("generic\\strings.xml")
//   key = 413940(view[4c], buffer=ebp-234h, limit=100h)
//   load(format("%s\\strings.xml", key))
//   load(format("dialogs\\briefing\\%s.xml", key))   // 4092a3, та же строка key
//   v(view[04][18],18)(v(strings,0c)("loading","analyse"))
//   v(view[2c],08)(q, view[4c])                     // 409437: GameLoader
//   for dst in {view[10],view[14],view[1c]}: v(q,18)(dst)
//   sink = 409c20(&view[20]); while !v(q,10)(): v(v(q,0c)(),08)(sink)
// Не смешивать с очередью view[18]: она позднее принимает из World 4e09a4
// для отдельной анимации GFX:10011ff0, где 10012249 ищет briefing/title.
//
// ===== 0x409110  Loading::loadGenericStrings  (166 байт)  [high: src/app/App_options_loading.cpp:7 — 0x409560 и 0x409660 → generic\strings.xml → 0x4091cc]
void Loading::loadGenericStrings(int param_1)

{
  undefined4 *puVar1;
  uint unaff_retaddr;
  undefined4 uStack_254;
  undefined4 *puStack_250;
  char *pcStack_24c;
  int **ppiStack_248;
  int *local_38;
  undefined1 *local_34;
  int *local_30 [2];
  undefined1 local_28 [8];
  undefined4 local_20 [2];
  uint local_18;
  undefined1 *local_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00496240;
  pvStack_10 = ExceptionList;
  local_18 = DAT_512dfc ^ unaff_retaddr;
  local_14 = &stack0xfffffdbc;
  ppiStack_248 = (int **)local_28;
  pcStack_24c = (char *)0x40914c;
  createMsgList();
  ppiStack_248 = local_30;
  local_8 = 0;
  pcStack_24c = (char *)0x409160;
  (**(code **)(**(int **)(param_1 + 8) + 0x44))();
  local_8._0_1_ = 1;
  pcStack_24c = (char *)0x40916c;
  (**(code **)(*local_30[0] + 0x18))();
  pcStack_24c = (char *)0x409176;
  puVar1 = (undefined4 *)FUN_00404d40(&local_38);
  pcStack_24c = "generic\\strings.xml";
  puStack_250 = local_20;
  local_8._0_1_ = 2;
  uStack_254 = 0x40918a;
  (**(code **)(*(int *)*puVar1 + 0x14))();
  local_8._0_1_ = 4;
  if (local_38 != (int *)0x0) {
    uStack_254 = 0x40919a;
    (**(code **)(*local_38 + 4))();
  }
  local_34 = (undefined1 *)&uStack_254;
  uStack_254 = local_20[0];
  local_38 = (int *)0x0;
  local_8 = CONCAT31(local_8._1_3_,5);
  (**(code **)(*local_30[0] + 0x14))();
  Loading::loadLevelStringsPart();
  return;
}

// ===== 0x4091b6  FUN_004091b6  (19 байт)
undefined * Catch_004091b6(void)

{
  FUN_004352d0("generic\\strings.xml");
  return &DAT_4091c9;
}

// ===== 0x4091cc  Loading::loadLevelStringsPart  (191 байт)  [high: src/app/App_options_loading.cpp:72 — Продолжение 0x409110: путь %s\strings.xml из поля +0x4c и вызов 0x4092a3]
void Loading::loadLevelStringsPart(void)

{
  int iVar1;
  undefined4 *puVar2;
  int *piVar3;
  int unaff_EBP;
  int unaff_EDI;
  
  puVar2 = *(undefined4 **)(unaff_EDI + 0x4c);
  *(undefined1 **)(unaff_EBP + -0x30) = &stack0xfffffff8;
  *(undefined4 *)(unaff_EBP + -4) = 4;
  FUN_00413940((undefined1 *)(unaff_EBP + -0x234),puVar2,0x100);
  FUN_0047fde4((char *)(unaff_EBP + -0x134),(byte *)"%s\\strings.xml");
  puVar2 = (undefined4 *)FUN_00404d40(unaff_EBP + -0x18);
  iVar1 = *(int *)*puVar2;
  *(undefined1 *)(unaff_EBP + -4) = 7;
  piVar3 = (int *)(**(code **)(iVar1 + 0x14))();
  puVar2 = (undefined4 *)*piVar3;
  *(undefined1 *)(unaff_EBP + -4) = 8;
  if (puVar2 != (undefined4 *)0x0) {
    (**(code **)*puVar2)();
  }
  if (*(int **)(unaff_EBP + -0x1c) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_EBP + -0x1c) + 4))();
  }
  *(int *)(unaff_EBP + -0x1c) = *piVar3;
  *(undefined1 *)(unaff_EBP + -4) = 7;
  if (*(int **)(unaff_EBP + -0x20) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_EBP + -0x20) + 4))();
  }
  *(undefined4 *)(unaff_EBP + -0x20) = 0;
  *(undefined1 *)(unaff_EBP + -4) = 4;
  if (*(int **)(unaff_EBP + -0x18) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_EBP + -0x18) + 4))();
  }
  iVar1 = **(int **)(unaff_EBP + -0x2c);
  *(undefined1 *)(unaff_EBP + -4) = 9;
  *(undefined1 **)(unaff_EBP + -0x30) = &stack0xfffffff4;
  (**(code **)(iVar1 + 0x14))();
  Loading::loadBriefingPart();
  return;
}

// ===== 0x40928b  FUN_0040928b  (21 байт)
undefined * Catch_0040928b(void)

{
  int unaff_EBP;
  
  FUN_004352d0(unaff_EBP + -0x134);
  return &DAT_4092a0;
}

// ===== 0x4092a3  Loading::loadBriefingPart  (163 байт)  [high: src/app/App_options_loading.cpp:127 — Продолжение 0x4091cc: формат dialogs\briefing\%s.xml и передача результата через слот +0x14]
void Loading::loadBriefingPart(void)

{
  int iVar1;
  undefined4 *puVar2;
  int *piVar3;
  int unaff_EBP;
  
  *(undefined4 *)(unaff_EBP + -4) = 4;
  FUN_0047fde4((char *)(unaff_EBP + -0x134),(byte *)"dialogs\\briefing\\%s.xml");
  puVar2 = (undefined4 *)FUN_00404d40(unaff_EBP + -0x18);
  iVar1 = *(int *)*puVar2;
  *(undefined1 *)(unaff_EBP + -4) = 0xb;
  piVar3 = (int *)(**(code **)(iVar1 + 0x14))();
  puVar2 = (undefined4 *)*piVar3;
  *(undefined1 *)(unaff_EBP + -4) = 0xc;
  if (puVar2 != (undefined4 *)0x0) {
    (**(code **)*puVar2)();
  }
  if (*(int **)(unaff_EBP + -0x1c) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_EBP + -0x1c) + 4))();
  }
  *(int *)(unaff_EBP + -0x1c) = *piVar3;
  *(undefined1 *)(unaff_EBP + -4) = 0xb;
  if (*(int **)(unaff_EBP + -0x20) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_EBP + -0x20) + 4))();
  }
  *(undefined4 *)(unaff_EBP + -0x20) = 0;
  *(undefined1 *)(unaff_EBP + -4) = 4;
  if (*(int **)(unaff_EBP + -0x18) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_EBP + -0x18) + 4))();
  }
  iVar1 = **(int **)(unaff_EBP + -0x2c);
  *(undefined1 *)(unaff_EBP + -4) = 0xd;
  *(undefined1 **)(unaff_EBP + -0x30) = &stack0xfffffff4;
  (**(code **)(iVar1 + 0x14))();
  App::handleShortcut();
  return;
}

// ===== 0x409346  FUN_00409346  (21 байт)
undefined * Catch_00409346(void)

{
  int unaff_EBP;
  
  FUN_004352d0(unaff_EBP + -0x134);
  return &DAT_40935b;
}

// ===== 0x40935e  Loading::dispatchInitialEpisodeMessagesPart  (510 байт)  [high: 409344 → 40935e; общий кадр 409110, подпись loading/analyse и GameLoader+08 → три очереди]
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void Loading::dispatchInitialEpisodeMessagesPart(void)

{
  int iVar1;
  char cVar2;
  undefined4 *puVar3;
  int *piVar4;
  int unaff_EBP;
  int unaff_EDI;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  *(undefined4 *)(unaff_EBP + -4) = 4;
  FUN_00413f70((int *)(unaff_EBP + -0x30),L"analyse");
  *(undefined1 **)(unaff_EBP + -0x28) = &stack0xfffffffc;
  *(undefined1 *)(unaff_EBP + -4) = 0x10;
  uStack_10 = 0x409391;
  FUN_00413f70((int *)(unaff_EBP + -0x18),L"loading");
  *(undefined1 **)(unaff_EBP + -0x28) = &stack0xfffffff8;
  iVar1 = **(int **)(unaff_EBP + -0x2c);
  *(undefined1 *)(unaff_EBP + -4) = 0x12;
  uStack_10 = 0x4093ae;
  puVar3 = (undefined4 *)(**(code **)(iVar1 + 0xc))();
  uStack_10 = *puVar3;
  *(undefined4 **)(unaff_EBP + -0x28) = &uStack_10;
  *(undefined1 *)(unaff_EBP + -4) = 0x14;
  uStack_14 = 0x4093c7;
  puVar3 = (undefined4 *)FUN_004060c0();
  iVar1 = *(int *)*puVar3;
  *(undefined1 *)(unaff_EBP + -4) = 0x16;
  uStack_14 = 0x4093d2;
  (**(code **)(iVar1 + 0x18))();
  *(undefined1 *)(unaff_EBP + -4) = 0x13;
  if (*(int **)(unaff_EBP + 8) != (int *)0x0) {
    uStack_14 = 0x4093e4;
    (**(code **)(**(int **)(unaff_EBP + 8) + 4))();
  }
  *(undefined4 *)(unaff_EBP + 8) = 0;
  *(undefined1 *)(unaff_EBP + -4) = 0x12;
  if (*(int **)(unaff_EBP + -0x20) != (int *)0x0) {
    uStack_14 = 0x4093f6;
    (**(code **)(**(int **)(unaff_EBP + -0x20) + 4))();
  }
  *(undefined4 *)(unaff_EBP + -0x20) = 0;
  *(undefined1 *)(unaff_EBP + -4) = 0xf;
  if (*(int **)(unaff_EBP + -0x18) != (int *)0x0) {
    uStack_14 = 0x409409;
    (**(code **)(**(int **)(unaff_EBP + -0x18) + 4))();
  }
  *(undefined4 *)(unaff_EBP + -0x18) = 0;
  *(undefined1 *)(unaff_EBP + -4) = 4;
  if (*(int **)(unaff_EBP + -0x30) != (int *)0x0) {
    uStack_14 = 0x40941c;
    (**(code **)(**(int **)(unaff_EBP + -0x30) + 4))();
  }
  uStack_14 = *(undefined4 *)(unaff_EDI + 0x4c);
  uStack_18 = *(undefined4 *)(unaff_EBP + -0x24);
  *(undefined4 **)(unaff_EBP + -0x28) = &uStack_14;
  iVar1 = **(int **)(unaff_EDI + 0x2c);
  *(undefined4 **)(unaff_EBP + -0x28) = &uStack_18;
  uStack_1c = 0x40943a;
  (**(code **)(iVar1 + 8))();
  uStack_1c = *(undefined4 *)(unaff_EDI + 0x10);
  iVar1 = **(int **)(unaff_EBP + -0x24);
  *(undefined4 **)(unaff_EBP + -0x28) = &uStack_1c;
  uStack_20 = 0x40944d;
  (**(code **)(iVar1 + 0x18))();
  uStack_20 = *(undefined4 *)(unaff_EDI + 0x14);
  iVar1 = **(int **)(unaff_EBP + -0x24);
  *(undefined4 **)(unaff_EBP + -0x28) = &uStack_20;
  uStack_24 = 0x409460;
  (**(code **)(iVar1 + 0x18))();
  uStack_24 = *(undefined4 *)(unaff_EDI + 0x1c);
  iVar1 = **(int **)(unaff_EBP + -0x24);
  *(undefined4 **)(unaff_EBP + -0x28) = &uStack_24;
  (**(code **)(iVar1 + 0x18))();
  piVar4 = (int *)FUN_00409c20((undefined4 *)(unaff_EDI + 0x20));
  piVar4 = (int *)*piVar4;
  *(undefined1 *)(unaff_EBP + -4) = 0x17;
  *(int **)(unaff_EBP + -0x28) = piVar4;
  if (piVar4 != (int *)0x0) {
    (**(code **)*piVar4)();
  }
  *(undefined1 *)(unaff_EBP + -4) = 0x19;
  if (*(int **)(unaff_EBP + 8) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_EBP + 8) + 4))();
  }
  iVar1 = **(int **)(unaff_EBP + -0x24);
  *(undefined4 *)(unaff_EBP + 8) = 0;
  cVar2 = (**(code **)(iVar1 + 0x10))();
  while (cVar2 == '\0') {
    *(undefined1 **)(unaff_EBP + -0x30) = &stack0xffffffd8;
    iVar1 = **(int **)(unaff_EBP + -0x24);
    *(undefined1 *)(unaff_EBP + -4) = 0x1a;
    puVar3 = (undefined4 *)(**(code **)(iVar1 + 0xc))(unaff_EBP + -0x18);
    iVar1 = *(int *)*puVar3;
    *(undefined1 *)(unaff_EBP + -4) = 0x1c;
    (**(code **)(iVar1 + 8))();
    *(undefined1 *)(unaff_EBP + -4) = 0x19;
    if (*(int **)(unaff_EBP + -0x18) != (int *)0x0) {
      (**(code **)(**(int **)(unaff_EBP + -0x18) + 4))();
    }
    iVar1 = **(int **)(unaff_EBP + -0x24);
    *(undefined4 *)(unaff_EBP + -0x18) = 0;
    cVar2 = (**(code **)(iVar1 + 0x10))();
  }
  *(undefined1 *)(unaff_EBP + -4) = 4;
  if (piVar4 != (int *)0x0) {
    (**(code **)(*piVar4 + 4))();
  }
  *(undefined1 *)(unaff_EBP + -4) = 1;
  if (*(int **)(unaff_EBP + -0x1c) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_EBP + -0x1c) + 4))();
  }
  *(undefined4 *)(unaff_EBP + -0x1c) = 0;
  *(undefined1 *)(unaff_EBP + -4) = 0;
  if (*(int **)(unaff_EBP + -0x2c) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_EBP + -0x2c) + 4))();
  }
  *(undefined4 *)(unaff_EBP + -0x2c) = 0;
  *(undefined4 *)(unaff_EBP + -4) = 0xffffffff;
  if (*(int **)(unaff_EBP + -0x24) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_EBP + -0x24) + 4))();
  }
  return;
}

// ===== 0x409560  FUN_00409560  (197 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

int * __cdecl FUN_00409560(int *param_1)

{
  int *piVar1;
  int *local_1c;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004970d7;
  local_10 = ExceptionList;
  local_8 = 2;
  piVar1 = (int *)FUN_00409cb0((undefined4 *)&stack0x00000008,(undefined4 *)&stack0x0000000c);
  piVar1 = (int *)*piVar1;
  local_8._0_1_ = 3;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_8._0_1_ = 5;
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  local_8 = CONCAT31(local_8._1_3_,6);
  Loading::loadGenericStrings((int)piVar1);
  local_8 = 5;
  *param_1 = (int)piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_8 = CONCAT31(local_8._1_3_,2);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return param_1;
}

// ===== 0x409625  FUN_00409625  (44 байт)
void Catch_00409625(void)

{
  int iVar1;
  int unaff_EBP;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  (**(code **)(**(int **)(unaff_EBP + -0x1c) + 0xc))();
  puVar2 = (undefined4 *)(unaff_EBP + -0x428);
  puVar3 = (undefined4 *)(unaff_EBP + -0x224);
  for (iVar1 = 0x81; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(unaff_EBP + -0x224,&DAT_4f7f84);
}

// ===== 0x409660  FUN_00409660  (197 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

int * __cdecl FUN_00409660(int *param_1)

{
  int *piVar1;
  int *local_1c;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_0049708f;
  local_10 = ExceptionList;
  local_8 = 1;
  piVar1 = (int *)FUN_00409d50((undefined4 *)&stack0x00000008,(int *)&stack0x0000000c);
  piVar1 = (int *)*piVar1;
  local_8._0_1_ = 2;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_8._0_1_ = 4;
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  local_8 = CONCAT31(local_8._1_3_,5);
  Loading::loadGenericStrings((int)piVar1);
  local_8 = 4;
  *param_1 = (int)piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_8 = CONCAT31(local_8._1_3_,1);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return param_1;
}

// ===== 0x409725  FUN_00409725  (44 байт)
void Catch_00409725(void)

{
  int iVar1;
  int unaff_EBP;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  (**(code **)(**(int **)(unaff_EBP + -0x1c) + 0xc))();
  puVar2 = (undefined4 *)(unaff_EBP + -0x428);
  puVar3 = (undefined4 *)(unaff_EBP + -0x224);
  for (iVar1 = 0x81; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(unaff_EBP + -0x224,&DAT_4f7f84);
}

// ===== 0x409760  FUN_00409760  (57 байт)
undefined4 * __fastcall FUN_00409760(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(0x20);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1[1] = 0;
    puVar1[2] = 0;
    puVar1[3] = 0;
    *puVar1 = &PTR_FUN_004e7a14;
    puVar1[7] = 0;
  }
  *param_1 = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x4097a0  FUN_004097a0  (54 байт)
undefined4 * __fastcall FUN_004097a0(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(0x14);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1[1] = 0;
    puVar1[2] = 0;
    *puVar1 = &PTR_FUN_004e77e4;
    puVar1[4] = 0;
  }
  *param_1 = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x4097e0  FUN_004097e0  (54 байт)
undefined4 * __fastcall FUN_004097e0(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(0x1c);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1[1] = 0;
    puVar1[2] = 0;
    *puVar1 = &PTR_FUN_004e79fc;
    puVar1[6] = 0;
  }
  *param_1 = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x409820  FUN_00409820  (51 байт)
undefined4 * __fastcall FUN_00409820(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(0x14);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1[1] = 0;
    *puVar1 = &PTR_FUN_004e7a08;
    puVar1[4] = 0;
  }
  *param_1 = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x409860  FUN_00409860  (25 байт)
int * __thiscall FUN_00409860(void *this,int *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)*param_1;
  *(undefined4 **)this = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return this;
}

// ===== 0x409880  FUN_00409880  (51 байт)
undefined4 * __fastcall FUN_00409880(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(0xc);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1[1] = 0;
    *puVar1 = &PTR_FUN_004e7984;
    puVar1[2] = 0;
  }
  *param_1 = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x4098c0  FUN_004098c0  (46 байт)
void FUN_004098c0(void)

{
  undefined4 *puVar1;
  undefined4 *unaff_ESI;
  
  puVar1 = operator_new(8);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    *puVar1 = &PTR_FUN_004e7640;
    puVar1[1] = 0;
  }
  *unaff_ESI = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return;
}

// ===== 0x4098f0  FUN_004098f0  (46 байт)
void FUN_004098f0(void)

{
  undefined4 *puVar1;
  undefined4 *unaff_ESI;
  
  puVar1 = operator_new(8);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    *puVar1 = &PTR_FUN_004e79f0;
    puVar1[1] = 0;
  }
  *unaff_ESI = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return;
}

// ===== 0x409920  FUN_00409920  (51 байт)
undefined4 * __fastcall FUN_00409920(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(0x10);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1[1] = 0;
    *puVar1 = &PTR_FUN_004e7990;
    puVar1[3] = 0;
  }
  *param_1 = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x409960  FUN_00409960  (37 байт)
void __fastcall FUN_00409960(void *param_1)

{
  *(int *)((int)param_1 + 0x1c) = *(int *)((int)param_1 + 0x1c) + -1;
  if ((*(int *)((int)param_1 + 0x1c) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_00409a90((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x409990  FUN_00409990  (37 байт)
void __fastcall FUN_00409990(void *param_1)

{
  *(int *)((int)param_1 + 0x10) = *(int *)((int)param_1 + 0x10) + -1;
  if ((*(int *)((int)param_1 + 0x10) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_00409b10((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x4099c0  FUN_004099c0  (37 байт)
void __fastcall FUN_004099c0(void *param_1)

{
  *(int *)((int)param_1 + 0x18) = *(int *)((int)param_1 + 0x18) + -1;
  if ((*(int *)((int)param_1 + 0x18) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_00409b10((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x4099f0  FUN_004099f0  (37 байт)
void __fastcall FUN_004099f0(void *param_1)

{
  *(int *)((int)param_1 + 0x10) = *(int *)((int)param_1 + 0x10) + -1;
  if ((*(int *)((int)param_1 + 0x10) == 0) && (param_1 != (void *)0x0)) {
    FUN_004359e0((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x409a20  FUN_00409a20  (37 байт)
void __fastcall FUN_00409a20(void *param_1)

{
  *(int *)((int)param_1 + 8) = *(int *)((int)param_1 + 8) + -1;
  if ((*(int *)((int)param_1 + 8) == 0) && (param_1 != (void *)0x0)) {
    FUN_004359e0((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x409a50  FUN_00409a50  (11 байт)
void __fastcall FUN_00409a50(int param_1)

{
  *(int *)(param_1 + 4) = *(int *)(param_1 + 4) + 1;
  return;
}

// ===== 0x409a60  FUN_00409a60  (37 байт)
void __fastcall FUN_00409a60(void *param_1)

{
  *(int *)((int)param_1 + 0xc) = *(int *)((int)param_1 + 0xc) + -1;
  if ((*(int *)((int)param_1 + 0xc) == 0) && (param_1 != (void *)0x0)) {
    FUN_004359e0((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x409a90  FUN_00409a90  (114 байт)
void __fastcall FUN_00409a90(int param_1)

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

// ===== 0x409b10  FUN_00409b10  (91 байт)
void __fastcall FUN_00409b10(int param_1)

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

// ===== 0x409b70  FUN_00409b70  (5 байт)
void __fastcall thunk_FUN_00409a90(int param_1)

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

// ===== 0x409b80  FUN_00409b80  (5 байт)
void __fastcall thunk_FUN_00409b10(int param_1)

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

// ===== 0x409b90  FUN_00409b90  (129 байт)
void FUN_00409b90(undefined4 *param_1)

{
  undefined4 *puVar1;
  undefined4 *unaff_EBX;
  
  puVar1 = operator_new(0xc);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    FUN_0040af20(puVar1,(undefined4 *)*param_1);
    *puVar1 = &PTR_FUN_004e77f0;
    puVar1[2] = 0;
  }
  *unaff_EBX = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return;
}

// ===== 0x409c20  FUN_00409c20  (131 байт)
void FUN_00409c20(undefined4 *param_1)

{
  undefined4 *puVar1;
  undefined4 *unaff_EBX;
  
  puVar1 = operator_new(0xc);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    FUN_0040b430(puVar1,(undefined4 *)*param_1);
    *puVar1 = &PTR_FUN_004e7650;
    puVar1[2] = 0;
  }
  *unaff_EBX = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return;
}

// ===== 0x409cb0  FUN_00409cb0  (146 байт)
void FUN_00409cb0(undefined4 *param_1,undefined4 *param_2)

{
  int *piVar1;
  undefined4 *unaff_EBX;
  
  piVar1 = operator_new(0x60);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    FUN_004060e0(piVar1,(undefined4 *)*param_1,(undefined4 *)*param_2);
    *piVar1 = (int)&PTR_FUN_004e79c0;
    piVar1[0x17] = 0;
  }
  *unaff_EBX = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  return;
}

// ===== 0x409d50  FUN_00409d50  (136 байт)
void FUN_00409d50(undefined4 *param_1,int *param_2)

{
  int *piVar1;
  undefined4 *unaff_EBX;
  
  piVar1 = operator_new(0x60);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    FUN_004063d0(piVar1,(int *)*param_1,*param_2);
    *piVar1 = (int)&PTR_FUN_004e79c0;
    piVar1[0x17] = 0;
  }
  *unaff_EBX = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  return;
}

// ===== 0x409de0  FUN_00409de0  (37 байт)
void __fastcall FUN_00409de0(void *param_1)

{
  *(int *)((int)param_1 + 8) = *(int *)((int)param_1 + 8) + -1;
  if ((*(int *)((int)param_1 + 8) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_0040af90();
    _free(param_1);
  }
  return;
}

// ===== 0x409e10  FUN_00409e10  (11 байт)
void __fastcall FUN_00409e10(int param_1)

{
  *(int *)(param_1 + 0x5c) = *(int *)(param_1 + 0x5c) + 1;
  return;
}

// ===== 0x409e40  FUN_00409e40  (5 байт)
void thunk_FUN_0040af90(void)

{
  undefined4 *unaff_ESI;
  
  *unaff_ESI = &PTR_LAB_004e7430;
  if ((int *)unaff_ESI[1] != (int *)0x0) {
    (**(code **)(*(int *)unaff_ESI[1] + 4))();
  }
  unaff_ESI[1] = 0;
  return;
}

// ===== 0x409e50  FUN_00409e50  (30 байт)
undefined4 * __thiscall FUN_00409e50(void *this,byte param_1)

{
  thunk_FUN_004066c0(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x409e70  FUN_00409e70  (5 байт)
void __fastcall thunk_FUN_004066c0(undefined4 *param_1)

{
  int iStack_4;
  
  *param_1 = &PTR_LAB_004e799c;
  iStack_4 = 0xb;
  if ((int *)param_1[0x13] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0x13] + 4))();
  }
  param_1[0x13] = 0;
  iStack_4._0_1_ = 10;
  if ((int *)param_1[0xd] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0xd] + 4))();
  }
  param_1[0xd] = 0;
  iStack_4._0_1_ = 9;
  if ((int *)param_1[0xc] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0xc] + 4))();
  }
  param_1[0xc] = 0;
  iStack_4._0_1_ = 8;
  if ((int *)param_1[0xb] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0xb] + 4))();
  }
  param_1[0xb] = 0;
  iStack_4._0_1_ = 7;
  if ((int *)param_1[10] != (int *)0x0) {
    (**(code **)(*(int *)param_1[10] + 4))();
  }
  param_1[10] = 0;
  iStack_4._0_1_ = 6;
  if ((int *)param_1[9] != (int *)0x0) {
    (**(code **)(*(int *)param_1[9] + 4))();
  }
  param_1[9] = 0;
  iStack_4._0_1_ = 5;
  if ((int *)param_1[8] != (int *)0x0) {
    (**(code **)(*(int *)param_1[8] + 4))();
  }
  param_1[8] = 0;
  iStack_4._0_1_ = 4;
  if ((int *)param_1[7] != (int *)0x0) {
    (**(code **)(*(int *)param_1[7] + 4))();
  }
  param_1[7] = 0;
  iStack_4._0_1_ = 3;
  if ((int *)param_1[6] != (int *)0x0) {
    (**(code **)(*(int *)param_1[6] + 4))();
  }
  param_1[6] = 0;
  iStack_4._0_1_ = 2;
  if ((int *)param_1[5] != (int *)0x0) {
    (**(code **)(*(int *)param_1[5] + 4))();
  }
  param_1[5] = 0;
  iStack_4._0_1_ = 1;
  if ((int *)param_1[4] != (int *)0x0) {
    (**(code **)(*(int *)param_1[4] + 4))();
  }
  param_1[4] = 0;
  iStack_4 = (uint)iStack_4._1_3_ << 8;
  if ((int *)param_1[3] != (int *)0x0) {
    (**(code **)(*(int *)param_1[3] + 4))();
  }
  param_1[3] = 0;
  iStack_4 = 0xffffffff;
  FUN_00401060(param_1);
  return;
}

// ===== 0x409e80  FUN_00409e80  (103 байт)
undefined4 * FUN_00409e80(undefined4 *param_1,undefined4 *param_2)

{
  
  *param_1 = &PTR_LAB_004e75d0;
  param_1[1] = 0;
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
  }
  if ((int *)param_1[1] != (int *)0x0) {
    (**(code **)(*(int *)param_1[1] + 4))();
  }
  param_1[1] = param_2;
  return param_1;
}

// ===== 0x409ef0  GameOptionsXml::onElement  (2512 байт)  [high: src/app/App_options_loading.cpp:1011 — Читает ingame/screen/sfx/system/capture через атрибуты +0x14; пара к сериализатору 0x40a920]
void __thiscall GameOptionsXml::onElement(void *this,undefined4 *param_1,int *param_2)

{
  bool bVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  int *piVar5;
  int *unaff_EBX;
  int *unaff_EBP;
  undefined4 *puVar6;
  int *unaff_ESI;
  int *unaff_EDI;
  int **ppiVar7;
  undefined4 *puVar8;
  int **ppiVar9;
  int *local_24;
  int *local_20;
  int *piStack_1c;
  int *piStack_18;
  int *piStack_14;
  undefined1 *local_10;
  
  local_10 = &stack0xffffffc4;
  bVar1 = wstring_equals(param_1,STR_ingame);
  local_10 = &stack0xffffffc8;
  if (bVar1) {
    (**(code **)(*param_2 + 0x14))();
    piStack_18 = (int *)&stack0xffffffbc;
    bVar1 = wstring_equals(unaff_EBP,STR_true);
    *(bool *)(*(int *)((int)this + 4) + 4) = bVar1;
    piStack_18 = (int *)&stack0xffffffc0;
    piVar2 = (int *)(**(code **)(*param_2 + 0x14))();
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    if (local_24 != (int *)0x0) {
      (**(code **)(*local_24 + 4))();
    }
    local_24 = (int *)*piVar2;
    if (piStack_14 != (int *)0x0) {
      (**(code **)(*piStack_14 + 4))();
    }
    local_10 = &stack0xffffffc4;
    bVar1 = wstring_equals(local_24,STR_true);
    *(bool *)(*(int *)((int)this + 4) + 5) = bVar1;
    piVar2 = local_24;
  }
  else {
    local_10 = &stack0xffffffc4;
    bVar1 = wstring_equals(param_1,STR_screen);
    local_10 = &stack0xffffffc8;
    if (bVar1) {
      ppiVar9 = &local_24;
      (**(code **)(*param_2 + 0x14))();
      piStack_18 = (int *)&stack0xffffffbc;
      bVar1 = wstring_equals(unaff_EBP,STR_true);
      *(bool *)(*(int *)((int)this + 4) + 0x19) = bVar1;
      piStack_18 = (int *)&stack0xffffffc0;
      ppiVar7 = &piStack_1c;
      piVar2 = (int *)(**(code **)(*param_2 + 0x14))();
      piStack_14 = (int *)CONCAT31(piStack_14._1_3_,5);
      if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar2)();
      }
      if (unaff_EDI != (int *)0x0) {
        (**(code **)(*unaff_EDI + 4))();
      }
      piVar2 = (int *)*piVar2;
      piStack_14 = (int *)CONCAT31(piStack_14._1_3_,4);
      if (local_24 != (int *)0x0) {
        (**(code **)(*local_24 + 4))();
      }
      local_20 = (int *)&stack0xffffffb4;
      bVar1 = wstring_equals(piVar2,STR_true);
      *(bool *)(*(int *)((int)this + 4) + 0x2c) = bVar1;
      local_20 = (int *)&stack0xffffffb8;
      piVar3 = (int *)(**(code **)(*param_2 + 0x14))();
      piStack_1c = (int *)CONCAT31(piStack_1c._1_3_,6);
      if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar3)();
      }
      if (ppiVar9 != (int **)0x0) {
        (*(code *)(*ppiVar9)[1])();
      }
      puVar6 = (undefined4 *)*piVar3;
      piStack_1c = (int *)CONCAT31(piStack_1c._1_3_,4);
      if (unaff_EBP != (int *)0x0) {
        (**(code **)(*unaff_EBP + 4))();
      }
      if (puVar6 == (undefined4 *)0x0) {
        iVar4 = 0;
      }
      else {
        iVar4 = FUN_004139f0(puVar6);
      }
      *(int *)(*(int *)((int)this + 4) + 0x20) = iVar4;
      piVar3 = (int *)(**(code **)(*param_2 + 0x14))();
      local_24 = (int *)CONCAT31(local_24._1_3_,7);
      if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar3)();
      }
      if (ppiVar7 != (int **)0x0) {
        (*(code *)(*ppiVar7)[1])();
      }
      puVar6 = (undefined4 *)*piVar3;
      local_24 = (int *)CONCAT31(local_24._1_3_,4);
      if (piVar2 != (int *)0x0) {
        (**(code **)(*piVar2 + 4))();
      }
      if (puVar6 == (undefined4 *)0x0) {
        iVar4 = 0x10;
      }
      else {
        iVar4 = FUN_004139f0(puVar6);
      }
      *(int *)(*(int *)((int)this + 4) + 0x1c) = iVar4;
      FUN_00413f70((int *)&stack0xffffffc8,L"coloredcursors");
      local_24 = (int *)CONCAT31(local_24._1_3_,8);
      piVar2 = (int *)(**(code **)(*param_2 + 0x14))();
      if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar2)();
      }
      if (local_24 != (int *)0x0) {
        (**(code **)(*local_24 + 4))();
      }
      local_24 = (int *)*piVar2;
      local_4._0_1_ = 8;
      if (piStack_14 != (int *)0x0) {
        (**(code **)(*piStack_14 + 4))();
      }
      piStack_14 = (int *)0x0;
      if (piStack_18 != (int *)0x0) {
        (**(code **)(*piStack_18 + 4))();
      }
      local_10 = &stack0xffffffc4;
      bVar1 = wstring_equals(local_24,STR_true);
      *(bool *)(*(int *)((int)this + 4) + 0x2d) = bVar1;
      piVar2 = local_24;
    }
    else {
      local_10 = &stack0xffffffc4;
      bVar1 = wstring_equals(param_1,STR_sfx);
      local_10 = &stack0xffffffc8;
      if (!bVar1) {
        local_10 = &stack0xffffffc4;
        bVar1 = wstring_equals(param_1,STR_system);
        local_10 = &stack0xffffffc8;
        if (!bVar1) {
          local_10 = &stack0xffffffc4;
          bVar1 = wstring_equals(param_1,STR_capture);
          if (!bVar1) {
            return;
          }
          local_10 = &stack0xffffffc8;
          piVar2 = (int *)(**(code **)(*param_2 + 0x14))();
          local_c._0_1_ = 0x16;
          RefSlot::assignRetaining((void *)(*(int *)((int)this + 4) + 0x38),piVar2);
          FUN_0044bb80((int *)&piStack_18);
          piStack_18 = (int *)&stack0xffffffc0;
          piVar2 = (int *)(**(code **)(*param_2 + 0x14))();
          piStack_14._0_1_ = 0x17;
          RefSlot::assignRetaining((void *)(*(int *)((int)this + 4) + 0x3c),piVar2);
          piStack_14 = (int *)CONCAT31(piStack_14._1_3_,1);
          FUN_0044bb80((int *)&local_20);
          local_20 = (int *)&stack0xffffffb8;
          piVar2 = (int *)(**(code **)(*param_2 + 0x14))();
          piStack_1c._0_1_ = 0x18;
          RefSlot::assignRetaining((void *)(*(int *)((int)this + 4) + 0x40),piVar2);
          piStack_1c = (int *)CONCAT31(piStack_1c._1_3_,1);
          FUN_0044bb80((int *)&stack0xffffffd8);
          (**(code **)(*param_2 + 0x14))();
          local_4._0_1_ = 0x19;
          if (piStack_14 == (int *)0x0) {
            iVar4 = 0;
          }
          else {
            local_10 = &stack0xffffffc8;
            iVar4 = FUN_004139f0(piStack_14);
          }
          *(int *)(*(int *)((int)this + 4) + 0x34) = iVar4;
          FUN_0044bb80((int *)&piStack_14);
          return;
        }
        puVar6 = STR_loggamelogic;
        (**(code **)(*param_2 + 0x14))();
        piStack_18 = (int *)&stack0xffffffbc;
        bVar1 = wstring_equals(unaff_EBP,STR_true);
        *(bool *)(*(int *)((int)this + 4) + 0x2f) = bVar1;
        piStack_18 = (int *)&stack0xffffffc0;
        (**(code **)(*param_2 + 0x14))();
        local_20 = (int *)&stack0xffffffb4;
        piStack_14 = (int *)CONCAT31(piStack_14._1_3_,0x12);
        bVar1 = wstring_equals(unaff_ESI,STR_true);
        *(bool *)(*(int *)((int)this + 4) + 0x2e) = bVar1;
        local_20 = (int *)&stack0xffffffb8;
        (**(code **)(*param_2 + 0x14))();
        piStack_1c = (int *)CONCAT31(piStack_1c._1_3_,0x13);
        if (unaff_EDI == (int *)0x0) {
          iVar4 = 0;
        }
        else {
          iVar4 = FUN_004139f0(unaff_EDI);
        }
        *(int *)(*(int *)((int)this + 4) + 0x24) = iVar4;
        (**(code **)(*param_2 + 0x14))();
        local_24 = (int *)CONCAT31(local_24._1_3_,0x14);
        if (puVar6 == (undefined4 *)0x0) {
          iVar4 = 0;
        }
        else {
          iVar4 = FUN_004139f0(puVar6);
        }
        *(int *)(*(int *)((int)this + 4) + 0x28) = iVar4;
        (**(code **)(*param_2 + 0x14))();
        local_10 = &stack0xffffffc4;
        local_4._0_1_ = 0x15;
        bVar1 = wstring_equals(piStack_14,STR_false);
        *(bool *)(*(int *)((int)this + 4) + 0x30) = bVar1;
        local_4._0_1_ = 0x14;
        if (piStack_14 != (int *)0x0) {
          (**(code **)(*piStack_14 + 4))();
        }
        piStack_14 = (int *)0x0;
        local_4._0_1_ = 0x13;
        if (piStack_18 != (int *)0x0) {
          (**(code **)(*piStack_18 + 4))();
        }
        piStack_18 = (int *)0x0;
        local_4._0_1_ = 0x12;
        if (piStack_1c != (int *)0x0) {
          (**(code **)(*piStack_1c + 4))();
        }
        piStack_1c = (int *)0x0;
        local_4._0_1_ = 0x11;
        if (local_20 != (int *)0x0) {
          (**(code **)(*local_20 + 4))();
        }
        local_20 = (int *)0x0;
        if (local_24 == (int *)0x0) {
          return;
        }
        (**(code **)(*local_24 + 4))();
        return;
      }
      ppiVar9 = &local_20;
      piVar3 = STR_mastervolume;
      (**(code **)(*param_2 + 0x14))();
      piStack_18 = (int *)&stack0xffffffc0;
      piVar2 = (int *)&stack0xffffffd4;
      (**(code **)(*param_2 + 0x14))();
      piStack_14 = (int *)CONCAT31(piStack_14._1_3_,0xb);
      if (unaff_ESI == (int *)0x0) {
        iVar4 = 0x40;
      }
      else {
        local_20 = (int *)&stack0xffffffb8;
        iVar4 = FUN_004139f0(unaff_ESI);
      }
      *(int *)(*(int *)((int)this + 4) + 8) = iVar4;
      if (unaff_EDI == (int *)0x0) {
        iVar4 = 0x20;
      }
      else {
        local_20 = (int *)&stack0xffffffb8;
        iVar4 = FUN_004139f0(unaff_EDI);
      }
      *(int *)(*(int *)((int)this + 4) + 0xc) = iVar4;
      local_20 = (int *)&stack0xffffffb8;
      puVar6 = STR_mastermute;
      piVar5 = (int *)(**(code **)(*param_2 + 0x14))();
      piStack_1c = (int *)CONCAT31(piStack_1c._1_3_,0xc);
      if ((undefined4 *)*piVar5 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar5)();
      }
      if (piVar3 != (int *)0x0) {
        (**(code **)(*piVar3 + 4))();
      }
      puVar8 = (undefined4 *)*piVar5;
      piStack_1c = (int *)CONCAT31(piStack_1c._1_3_,0xb);
      if (unaff_EBX != (int *)0x0) {
        (**(code **)(*unaff_EBX + 4))();
      }
      bVar1 = wstring_equals(puVar8,STR_true);
      *(bool *)(*(int *)((int)this + 4) + 0x10) = bVar1;
      piVar3 = (int *)(**(code **)(*param_2 + 0x14))();
      local_24 = (int *)CONCAT31(local_24._1_3_,0xd);
      if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar3)();
      }
      if (piVar2 != (int *)0x0) {
        (**(code **)(*piVar2 + 4))();
      }
      puVar8 = (undefined4 *)*piVar3;
      local_24 = (int *)CONCAT31(local_24._1_3_,0xb);
      if (unaff_ESI != (int *)0x0) {
        (**(code **)(*unaff_ESI + 4))();
      }
      bVar1 = wstring_equals(puVar8,STR_true);
      *(bool *)(*(int *)((int)this + 4) + 0x11) = bVar1;
      (**(code **)(*param_2 + 0x14))();
      bVar1 = wstring_equals(ppiVar9,STR_true);
      *(bool *)(*(int *)((int)this + 4) + 0x12) = bVar1;
      (**(code **)(*param_2 + 0x14))();
      if (puVar6 == (undefined4 *)0x0) {
        iVar4 = 0;
      }
      else {
        iVar4 = FUN_004139f0(puVar6);
      }
      *(int *)(*(int *)((int)this + 4) + 0x14) = iVar4;
      (**(code **)(*param_2 + 0x14))(&stack0xffffffb4);
      local_10 = &stack0xffffffc4;
      local_4._0_1_ = 0x10;
      bVar1 = wstring_equals(piStack_1c,STR_true);
      *(bool *)(*(int *)((int)this + 4) + 0x18) = bVar1;
      local_4._0_1_ = 0xf;
      if (piStack_1c != (int *)0x0) {
        (**(code **)(*piStack_1c + 4))();
      }
      piStack_1c = (int *)0x0;
      local_4._0_1_ = 0xe;
      if (piStack_18 != (int *)0x0) {
        (**(code **)(*piStack_18 + 4))();
      }
      piStack_18 = (int *)0x0;
      local_4._0_1_ = 0xb;
      if (piStack_14 != (int *)0x0) {
        (**(code **)(*piStack_14 + 4))();
      }
      piStack_14 = (int *)0x0;
      if (local_24 != (int *)0x0) {
        (**(code **)(*local_24 + 4))();
      }
      local_24 = (int *)0x0;
      piVar2 = local_20;
    }
  }
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  return;
}

// ===== 0x40a8c0  FUN_0040a8c0  (95 байт)
void FUN_0040a8c0(void)

{
  undefined4 *in_EAX;
  
  *in_EAX = &PTR_LAB_004e6e78;
  in_EAX[0xe] = 0;
  in_EAX[0xf] = 0;
  in_EAX[0x10] = 0;
  in_EAX[2] = 0x60;
  in_EAX[3] = 0x40;
  *(undefined1 *)(in_EAX + 4) = 0;
  *(undefined1 *)((int)in_EAX + 0x11) = 0;
  *(undefined1 *)((int)in_EAX + 0x19) = 1;
  in_EAX[10] = 0;
  *(undefined1 *)((int)in_EAX + 0x12) = 0;
  *(undefined1 *)((int)in_EAX + 0x2e) = 0;
  *(undefined1 *)((int)in_EAX + 0x2f) = 0;
  *(undefined1 *)(in_EAX + 6) = 0;
  in_EAX[9] = 0;
  in_EAX[5] = 1;
  *(undefined1 *)(in_EAX + 0xb) = 0;
  in_EAX[8] = 0;
  *(undefined1 *)(in_EAX + 0xc) = 0;
  *(undefined1 *)((int)in_EAX + 0x2d) = 1;
  *(undefined1 *)(in_EAX + 1) = 0;
  *(undefined1 *)((int)in_EAX + 5) = 1;
  in_EAX[0xd] = 0;
  in_EAX[7] = 0x10;
  return;
}

// ===== 0x40a920  GameOptions::writeXml  (1405 байт)  [high: src/app/App_options_loading.cpp:1389 — 0x40f0a0 → gameoptions.xml с корнем gameoptions и пятью секциями; bitdepth и backbuffer пишутся константами]
void __thiscall GameOptions::writeXml(void *this,int *param_1)

{
  int *piVar1;
  char cVar2;
  int **ppiVar3;
  char *pcVar4;
  int *local_1c;
  int *local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004959e8;
  local_10 = ExceptionList;
  local_14 = &stack0xffffffd4;
  pcVar4 = "gameoptions.xml";
  ppiVar3 = &local_18;
  local_8 = 0;
  (**(code **)(*param_1 + 0x2c))();
  local_1c = (int *)&stack0xffffffc4;
  local_8._0_1_ = 2;
  FUN_00417270(local_18);
  local_1c = (int *)&stack0xffffffbc;
  FUN_004172c0(local_18,1,0);
  local_1c = (int *)&stack0xffffffc0;
  FUN_004173e0(local_18,L"gameoptions");
  local_1c = (int *)&stack0xffffffc4;
  FUN_004174b0(local_18);
  local_1c = (int *)&stack0xffffffc4;
  FUN_004171a0(local_18);
  local_1c = (int *)&stack0xffffffc0;
  FUN_00417370(local_18,STR_ingame);
  local_1c = (int *)&stack0xffffffbc;
  FUN_00417b30(local_18,STR_autoscroll,*(char *)((int)this + 4));
  local_1c = (int *)&stack0xffffffbc;
  FUN_00417b30(local_18,STR_timelimit,*(char *)((int)this + 5));
  local_1c = (int *)&stack0xffffffc4;
  FUN_00417460(local_18);
  local_1c = (int *)&stack0xffffffc4;
  FUN_004171a0(local_18);
  local_1c = (int *)&stack0xffffffc0;
  FUN_00417370(local_18,STR_screen);
  local_1c = (int *)&stack0xffffffbc;
  FUN_00417b30(local_18,STR_fullscreen,*(char *)((int)this + 0x19));
  local_1c = (int *)&stack0xffffffbc;
  FUN_00417b30(local_18,STR_showfps,*(char *)((int)this + 0x2c));
  local_1c = (int *)&stack0xffffffbc;
  FUN_00417810(local_18,STR_bitdepth,0x10,(int *)ppiVar3,(undefined4 *)pcVar4);
  local_1c = (int *)&stack0xffffffbc;
  FUN_00417810(local_18,STR_backbuffer,0,(int *)ppiVar3,(undefined4 *)pcVar4);
  cVar2 = *(char *)((int)this + 0x2d);
  piVar1 = FUN_00413f70((int *)&local_1c,L"coloredcursors");
  local_8._0_1_ = 3;
  FUN_00417b30(local_18,(undefined4 *)*piVar1,cVar2);
  local_8 = CONCAT31(local_8._1_3_,2);
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  FUN_00417460(local_18);
  FUN_004171a0(local_18);
  FUN_00417370(local_18,STR_sfx);
  FUN_00417810(local_18,STR_soundquality,*(int *)((int)this + 0x14),(int *)ppiVar3,(undefined4 *)pcVar4)
  ;
  FUN_00417b30(local_18,STR_mastermute,*(char *)((int)this + 0x10));
  FUN_00417810(local_18,STR_mastervolume,*(int *)((int)this + 8),(int *)ppiVar3,(undefined4 *)pcVar4);
  FUN_00417b30(local_18,STR_musicmute,*(char *)((int)this + 0x11));
  FUN_00417810(local_18,STR_musicvolume,*(int *)((int)this + 0xc),(int *)ppiVar3,(undefined4 *)pcVar4);
  FUN_00417b30(local_18,STR_dynamicmusic,*(char *)((int)this + 0x12));
  FUN_00417b30(local_18,STR_logsound,*(char *)((int)this + 0x18));
  FUN_00417460(local_18);
  FUN_004171a0(local_18);
  FUN_00417370(local_18,STR_system);
  FUN_00417b30(local_18,STR_loggamelogic,*(char *)((int)this + 0x2f));
  FUN_00417b30(local_18,STR_logpaintserver,*(char *)((int)this + 0x2e));
  FUN_00417810(local_18,STR_forcepaintserver,*(int *)((int)this + 0x24),(int *)ppiVar3,(undefined4 *)pcVar4)
  ;
  FUN_00417810(local_18,STR_advancedpainter,*(int *)((int)this + 0x28),(int *)ppiVar3,(undefined4 *)pcVar4)
  ;
  FUN_00417460(local_18);
  FUN_004171a0(local_18);
  FUN_00417370(local_18,STR_capture);
  FUN_00417600(local_18,STR_video,*(undefined4 **)((int)this + 0x38));
  FUN_00417600(local_18,STR_framegrabber,*(undefined4 **)((int)this + 0x40));
  FUN_00417600(local_18,STR_audio,*(undefined4 **)((int)this + 0x3c));
  FUN_00417810(local_18,STR_fps,*(int *)((int)this + 0x34),(int *)ppiVar3,(undefined4 *)pcVar4)
  ;
  FUN_00417460(local_18);
  FUN_00417580(local_18,L"gameoptions");
  local_8 = 0;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  return;
}

// ===== 0x40ae9d  FUN_0040ae9d  (19 байт)
undefined4 Catch_0040ae9d(void)

{
  FUN_00435330("gameoptions.xml");
  return 0x40ae77;
}

// ===== 0x40aeb0  FUN_0040aeb0  (68 байт)
void FUN_0040aeb0(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0xcc))();
  return;
}

// ===== 0x40af00  FUN_0040af00  (26 байт)
void FUN_0040af00(void)

{
  undefined4 *puVar1;
  int in_EAX;
  int *unaff_ESI;
  
  puVar1 = *(undefined4 **)(in_EAX + 0x14);
  *unaff_ESI = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)(0);
  }
  return;
}

// ===== 0x40af20  FUN_0040af20  (103 байт)
undefined4 * FUN_0040af20(undefined4 *param_1,undefined4 *param_2)

{
  
  *param_1 = &PTR_LAB_004e7430;
  param_1[1] = 0;
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
  }
  if ((int *)param_1[1] != (int *)0x0) {
    (**(code **)(*(int *)param_1[1] + 4))();
  }
  param_1[1] = param_2;
  return param_1;
}

// ===== 0x40af90  FUN_0040af90  (26 байт)
void FUN_0040af90(void)

{
  undefined4 *unaff_ESI;
  
  *unaff_ESI = &PTR_LAB_004e7430;
  if ((int *)unaff_ESI[1] != (int *)0x0) {
    (**(code **)(*(int *)unaff_ESI[1] + 4))();
  }
  unaff_ESI[1] = 0;
  return;
}

// ===== 0x40afb0  FUN_0040afb0  (635 байт)
/* WARNING: Removing unreachable block (ram,0x0040b117) */

undefined4 FUN_0040afb0(void)

{
  undefined4 *puVar1;
  int *piVar2;
  undefined4 uVar3;
  int iVar4;
  int *unaff_EBX;
  int unaff_retaddr;
  int *piStackY_58;
  int *local_3c;
  int *local_38 [2];
  int *piStack_30;
  int *piStack_2c;
  int *piStack_28;
  int *piStack_24;
  int *piStack_20;
  int *piStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  void *pvStack_10;
  
  puVar1 = (undefined4 *)App::retainUserData();
  (**(code **)(*(int *)*puVar1 + 0x48))();
  puStack_8._0_1_ = 3;
  if (local_3c != (int *)0x0) {
    (**(code **)(*local_3c + 4))();
  }
  uVar3 = *(undefined4 *)(unaff_retaddr + 4);
  switch(uVar3) {
  case 0:
    if (*(int *)(unaff_retaddr + 8) != 2) {
      if (*(int *)(unaff_retaddr + 8) == 3) {
        uVar3 = FUN_00406800();
      }
      goto switchD_0040b01b_caseD_2;
    }
    puStack_18 = &stack0xffffffac;
    puStack_8._0_1_ = 4;
    piStackY_58 = (int *)0x40b048;
    piVar2 = unaff_EBX;
    FUN_004010d0();
    piStackY_58 = (int *)0x40b054;
    uVar3 = FUN_0040fdf0(piVar2);
    piStack_20 = piStack_2c;
    break;
  case 1:
    if (*(int *)(unaff_retaddr + 8) == 1) {
      puStack_18 = &stack0xffffffac;
      puVar1 = (undefined4 *)0x0;
      puStack_8._0_1_ = 7;
      piStackY_58 = (int *)0x40b096;
      FUN_004010d0();
      puStack_8._0_1_ = 9;
      piStackY_58 = (int *)0x40b0a2;
      uVar3 = FUN_0040fdf0(puVar1);
      puStack_8._0_1_ = 3;
      if (piStack_28 != (int *)0x0) {
        uVar3 = (**(code **)(*piStack_28 + 4))();
      }
    }
  default:
    goto switchD_0040b01b_caseD_2;
  case 3:
    if (*(int *)(unaff_retaddr + 8) == 2) {
      puVar1 = (undefined4 *)App::retainUserData();
      puStack_8._0_1_ = 10;
      piStackY_58 = (int *)0x40b0db;
      uVar3 = (**(code **)(*(int *)*puVar1 + 0x38))();
      puStack_8._0_1_ = 3;
      if (piStack_24 != (int *)0x0) {
        uVar3 = (**(code **)(*piStack_24 + 4))();
      }
      goto switchD_0040b01b_caseD_2;
    }
    puVar1 = (undefined4 *)App::retainUserData();
    piStackY_58 = (int *)0x40b10b;
    (**(code **)(*(int *)*puVar1 + 0x38))();
    pvStack_c._0_1_ = 3;
    piStackY_58 = (int *)0x40b129;
    piVar2 = FUN_0040b3a0(local_38);
    piVar2 = (int *)*piVar2;
    pvStack_c._0_1_ = 0xc;
    piStack_1c = piVar2;
    if (piVar2 != (int *)0x0) {
      piStackY_58 = (int *)0x40b13f;
      (**(code **)*piVar2)();
    }
    pvStack_c._0_1_ = 0xe;
    if (local_38[0] != (int *)0x0) {
      piStackY_58 = (int *)0x40b151;
      (**(code **)(*local_38[0] + 4))();
    }
    puStack_18 = (undefined1 *)&piStackY_58;
    local_38[0] = (int *)0x0;
    pvStack_c._0_1_ = 0xf;
    piStackY_58 = piVar2;
    puVar1 = (undefined4 *)FUN_0040af00();
    uVar3 = (**(code **)(*(int *)*puVar1 + 8))();
    puStack_8._0_1_ = 0xe;
    if (piStack_30 != (int *)0x0) {
      uVar3 = (**(code **)(*piStack_30 + 4))();
    }
    piStack_30 = (int *)0x0;
    if (piVar2 == (int *)0x0) goto switchD_0040b01b_caseD_2;
    iVar4 = *piVar2;
    goto LAB_0040b1ff;
  case 4:
    puVar1 = (undefined4 *)App::retainUserData();
    piStackY_58 = (int *)0x40b1c1;
    uVar3 = (**(code **)(*(int *)*puVar1 + 0x38))();
    break;
  case 7:
    puStack_14 = &stack0xffffffac;
    puStack_8._0_1_ = 0x13;
    piStackY_58 = (int *)0x40b1e5;
    piVar2 = unaff_EBX;
    FUN_004010d0();
    piStackY_58 = (int *)0x40b1f1;
    uVar3 = FUN_0040fdf0(piVar2);
    piStack_20 = piStack_1c;
  }
  if (piStack_20 != (int *)0x0) {
    iVar4 = *piStack_20;
LAB_0040b1ff:
    puStack_8._0_1_ = 3;
    uVar3 = (**(code **)(iVar4 + 4))();
  }
switchD_0040b01b_caseD_2:
  if (unaff_EBX != (int *)0x0) {
    uVar3 = (**(code **)(*unaff_EBX + 4))();
  }
  return CONCAT31((int3)((uint)uVar3 >> 8),1);
}

// ===== 0x40b250  FUN_0040b250  (102 байт)
undefined4 __thiscall FUN_0040b250(void *this,int param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int *unaff_ESI;
  
  puVar1 = (undefined4 *)App::retainUserData();
  uVar2 = (**(code **)(*(int *)*puVar1 + 0x38))(*(undefined1 *)(param_1 + 4));
  if (unaff_ESI != (int *)0x0) {
    uVar2 = (**(code **)(*unaff_ESI + 4))();
  }
  return CONCAT31((int3)((uint)uVar2 >> 8),1);
}

// ===== 0x40b2c0  FUN_0040b2c0  (113 байт)
undefined4 FUN_0040b2c0(undefined4 param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int *unaff_ESI;
  undefined4 local_1c;
  
  local_1c = param_1;
  uStack_3 = 0;
  puVar1 = (undefined4 *)FUN_0040af00();
  _local_4 = CONCAT31(uStack_3,3);
  uVar2 = (**(code **)(*(int *)*puVar1 + 8))();
  if (unaff_ESI != (int *)0x0) {
    uVar2 = (**(code **)(*unaff_ESI + 4))();
  }
  return CONCAT31((int3)((uint)uVar2 >> 8),1);
}

// ===== 0x40b340  FUN_0040b340  (83 байт)
undefined4 __fastcall FUN_0040b340(int *param_1)

{
  undefined4 uVar1;
  
  FUN_004010d0();
  uVar1 = FUN_0040fe60();
  if (param_1 != (int *)0x0) {
    uVar1 = (**(code **)(*param_1 + 4))();
  }
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x40b3a0  FUN_0040b3a0  (50 байт)
undefined4 * __fastcall FUN_0040b3a0(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(8);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    *puVar1 = &PTR_FUN_004e75c4;
    puVar1[1] = 0;
  }
  *param_1 = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x40b3e0  FUN_0040b3e0  (68 байт)
void FUN_0040b3e0(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x170))();
  return;
}

// ===== 0x40b430  FUN_0040b430  (103 байт)
undefined4 * FUN_0040b430(undefined4 *param_1,undefined4 *param_2)

{
  
  *param_1 = &PTR_LAB_004e7298;
  param_1[1] = 0;
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
  }
  if ((int *)param_1[1] != (int *)0x0) {
    (**(code **)(*(int *)param_1[1] + 4))();
  }
  param_1[1] = param_2;
  return param_1;
}

// ===== 0x40b4a0  FUN_0040b4a0  (205 байт)
undefined4 __thiscall FUN_0040b4a0(void *this,int param_1)

{
  int *piVar1;
  undefined4 uVar2;
  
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
  if (*(undefined4 **)(param_1 + 4) != (undefined4 *)0x0) {
    (**(code **)**(undefined4 **)(param_1 + 4))();
  }
  if ((int *)piVar1[1] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[1] + 4))();
  }
  piVar1[1] = *(int *)(param_1 + 4);
  uVar2 = (**(code **)(**(int **)((int)this + 4) + 8))();
  if (piVar1 != (int *)0x0) {
    uVar2 = (**(code **)(*piVar1 + 4))();
  }
  return CONCAT31((int3)((uint)uVar2 >> 8),1);
}

// ===== 0x40b570  FUN_0040b570  (70 байт)
undefined4 __thiscall FUN_0040b570(void *this,undefined4 param_1)

{
  undefined4 uVar1;
  undefined4 local_14;
  undefined1 *local_10;
  
  local_10 = (undefined1 *)&local_14;
  local_14 = param_1;
  uVar1 = (**(code **)(**(int **)((int)this + 4) + 8))();
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x40b5c0  FUN_0040b5c0  (70 байт)
undefined4 __thiscall FUN_0040b5c0(void *this,undefined4 param_1)

{
  undefined4 uVar1;
  undefined4 local_14;
  undefined1 *local_10;
  
  local_10 = (undefined1 *)&local_14;
  local_14 = param_1;
  uVar1 = (**(code **)(**(int **)((int)this + 4) + 8))();
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x40b610  UserData::initStorage  (124 байт)  [medium: src/app/App_options_loading.cpp:1860 — 0x40e580 → обнуление векторов +8/+0x18 и сохранение интерфейса +0x24 для 0x40c350]
undefined4 * UserData::initStorage(undefined4 *param_1,undefined4 *param_2)

{
  
  *param_1 = &PTR_LAB_004e706c;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[8] = 0;
  param_1[9] = 0;
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
  }
  if ((int *)param_1[9] != (int *)0x0) {
    (**(code **)(*(int *)param_1[9] + 4))();
  }
  param_1[9] = param_2;
  *(undefined1 *)(param_1 + 0x8a) = 1;
  return param_1;
}

// ===== 0x40b690  FUN_0040b690  (763 байт)
undefined4 * __thiscall FUN_0040b690(void *this,undefined4 *param_1)

{
  int iVar1;
  bool bVar2;
  void **ppvVar3;
  int *piVar4;
  int *piVar5;
  int local_3c;
  int *local_24;
  int *local_20;
  int *local_1c;
  int *local_18;
  int *local_14;
  undefined4 local_10;
  
  local_10 = 0;
  local_24 = (int *)0x0;
  local_20 = (int *)0x0;
  local_18 = (int *)0x0;
  piVar4 = (int *)(*(int *)((int)this + 0x18) + 4);
  bVar2 = true;
  ppvVar3 = &pvStack_c;
  if (piVar4 != *(int **)((int)this + 0x1c)) {
    do {
      iVar1 = *piVar4;
      if (((*(int *)(iVar1 + 0x1c) != 1) && (*(int *)(iVar1 + 0x1c) != 0)) &&
         (piVar5 = *(int **)(iVar1 + 0x10), piVar5 != *(int **)(iVar1 + 0x14))) {
        do {
          local_14 = &local_3c;
          local_3c = *piVar5;
          (**(code **)(*(int *)this + 0x10))(&local_1c);
          iVar1 = local_1c[3];
          if (iVar1 == 0) {
LAB_0040b7d9:
            local_3c = 0x40b7de;
            (**(code **)(*local_1c + 4))();
          }
          else {
            if (((bVar2) || (local_24 == (int *)0x0)) || (local_20 == (int *)0x0)) {
              if ((iVar1 == 3) || (iVar1 == 4)) {
                bVar2 = false;
              }
              if ((local_20 == (int *)0x0) && (iVar1 == 3)) {
                if ((undefined4 *)*piVar5 != (undefined4 *)0x0) {
                  local_3c = 0x40b76e;
                  (*(code *)**(undefined4 **)*piVar5)();
                }
                local_20 = (int *)*piVar5;
              }
              if ((local_24 == (int *)0x0) && (local_1c[3] == 2)) {
                if ((undefined4 *)*piVar5 != (undefined4 *)0x0) {
                  local_3c = 0x40b78e;
                  (*(code *)**(undefined4 **)*piVar5)();
                }
                local_24 = (int *)*piVar5;
                if (local_24 != (int *)0x0) {
                  local_3c = 0x40b79c;
                  (**(code **)*local_24)();
                }
                if (local_20 != (int *)0x0) {
                  local_3c = 0x40b7a9;
                  (**(code **)(*local_20 + 4))();
                }
                local_20 = (int *)*piVar5;
              }
            }
            if ((undefined4 *)*piVar5 != (undefined4 *)0x0) {
              local_3c = 0x40b7b9;
              (*(code *)**(undefined4 **)*piVar5)();
            }
            if (local_18 != (int *)0x0) {
              local_3c = 0x40b7c6;
              (**(code **)(*local_18 + 4))();
            }
            local_18 = (int *)*piVar5;
            if (local_1c != (int *)0x0) goto LAB_0040b7d9;
          }
          piVar5 = piVar5 + 1;
          local_1c = (int *)0x0;
        } while (piVar5 != *(int **)(*piVar4 + 0x14));
      }
      piVar4 = piVar4 + 1;
      ppvVar3 = ExceptionList;
    } while (piVar4 != *(int **)((int)this + 0x1c));
    if (!bVar2) goto LAB_0040b892;
    if (local_24 != (int *)0x0) {
      local_3c = 0x40b819;
      (**(code **)(*local_24 + 4))();
    }
  }
  piVar4 = *(int **)(**(int **)((int)this + 0x18) + 0x10);
  local_24 = (int *)0x0;
  if (piVar4 != *(int **)(**(int **)((int)this + 0x18) + 0x14)) {
    do {
      if (local_24 != (int *)0x0) break;
      local_14 = &local_3c;
      local_3c = *piVar4;
      (**(code **)(*(int *)this + 0x10))(&local_1c);
      local_4._0_1_ = 5;
      if (local_1c[3] == 2) {
        if ((undefined4 *)*piVar4 != (undefined4 *)0x0) {
          local_3c = 0x40b867;
          (*(code *)**(undefined4 **)*piVar4)();
        }
        local_24 = (int *)*piVar4;
      }
      if (local_1c != (int *)0x0) {
        local_3c = 0x40b87f;
        (**(code **)(*local_1c + 4))();
      }
      piVar4 = piVar4 + 1;
      local_1c = (int *)0x0;
    } while (piVar4 != *(int **)(**(int **)((int)this + 0x18) + 0x14));
  }
LAB_0040b892:
  local_1c = local_24;
  if (local_24 != (int *)0x0) {
    local_3c = 0x40b8a4;
    (**(code **)*local_24)();
  }
  piVar4 = local_24;
  if (local_24 == (int *)0x0) {
    if (local_20 != (int *)0x0) {
      local_3c = 0x40b8bc;
      (**(code **)*local_20)();
    }
    local_1c = local_20;
    piVar4 = local_20;
    if (local_20 == (int *)0x0) {
      if (local_18 != (int *)0x0) {
        local_3c = 0x40b8d4;
        (**(code **)*local_18)();
      }
      local_1c = local_18;
      piVar4 = local_18;
      if (local_18 == (int *)0x0) {
        local_3c = 0;
        piVar4 = (int *)(**(code **)(*(int *)this + 0xc))(&local_14,0);
        local_4._0_1_ = 7;
        if ((undefined4 *)*piVar4 != (undefined4 *)0x0) {
          local_3c = 0x40b8ff;
          (*(code *)**(undefined4 **)*piVar4)();
        }
        piVar4 = (int *)*piVar4;
        local_1c = piVar4;
        if (local_14 != (int *)0x0) {
          local_3c = 0x40b916;
          (**(code **)(*local_14 + 4))();
        }
      }
    }
  }
  *param_1 = piVar4;
  if (piVar4 != (int *)0x0) {
    local_3c = 0x40b926;
    (**(code **)*piVar4)();
  }
  local_10 = 1;
  local_4._0_1_ = 3;
  if (piVar4 != (int *)0x0) {
    local_3c = 0x40b93e;
    (**(code **)(*piVar4 + 4))();
  }
  local_4._0_1_ = 2;
  if (local_18 != (int *)0x0) {
    local_3c = 0x40b950;
    (**(code **)(*local_18 + 4))();
  }
  local_4._0_1_ = 1;
  if (local_20 != (int *)0x0) {
    local_3c = 0x40b962;
    (**(code **)(*local_20 + 4))();
  }
  if (local_24 != (int *)0x0) {
    local_3c = 0x40b974;
    (**(code **)(*local_24 + 4))();
  }
  return param_1;
}

// ===== 0x40b990  FUN_0040b990  (195 байт)
undefined4 * __thiscall FUN_0040b990(void *this,undefined4 *param_1,int param_2,int param_3)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  
  piVar4 = (int *)0x0;
  piVar1 = *(int **)((int)this + 0x18);
  iVar3 = 0;
  if (0 < param_2) {
    do {
      if (piVar1 == *(int **)((int)this + 0x1c)) break;
      piVar1 = piVar1 + 1;
      iVar3 = iVar3 + 1;
    } while (iVar3 < param_2);
  }
  if (piVar1 != *(int **)((int)this + 0x1c)) {
    iVar3 = *piVar1;
    piVar1 = *(int **)(iVar3 + 0x10);
    iVar2 = 0;
    if (0 < param_3) {
      do {
        if (piVar1 == *(int **)(iVar3 + 0x14)) break;
        piVar1 = piVar1 + 1;
        iVar2 = iVar2 + 1;
      } while (iVar2 < param_3);
    }
    if (piVar1 != *(int **)(iVar3 + 0x14)) {
      if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar1)();
      }
      piVar4 = (int *)*piVar1;
    }
  }
  *param_1 = piVar4;
  if (piVar4 != (int *)0x0) {
    (**(code **)*piVar4)();
  }
  if (piVar4 != (int *)0x0) {
    (**(code **)(*piVar4 + 4))();
  }
  return param_1;
}

// ===== 0x40ba60  FUN_0040ba60  (168 байт)
int * __thiscall FUN_0040ba60(void *this,int *param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  bool bVar2;
  int *piVar3;
  
  piVar3 = *(int **)((int)this + 8);
  if (piVar3 != *(int **)((int)this + 0xc)) {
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
    } while (piVar3 != *(int **)((int)this + 0xc));
  }
  *param_1 = 0;
  return param_1;
}

// ===== 0x40bb10  FUN_0040bb10  (172 байт)
void __thiscall FUN_0040bb10(void *this,undefined4 *param_1,int *param_2)

{
  void *unaff_EBX;
  
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if ((int *)param_2[2] != (int *)0x0) {
    (**(code **)(*(int *)param_2[2] + 4))();
  }
  param_2[2] = (int)param_1;
  if (param_2 != (int *)0x0) {
    (**(code **)*param_2)();
  }
  local_4._0_1_ = 2;
  FUN_0040d940();
  if (param_2 != (int *)0x0) {
    (**(code **)(*param_2 + 4))();
  }
  (**(code **)(*(int *)this + 0x1c))();
  return;
}

// ===== 0x40bbc0  FUN_0040bbc0  (429 байт)
void __thiscall FUN_0040bbc0(void *this,undefined4 *param_1,undefined4 *param_2,int param_3)

{
  int iVar1;
  void **ppvVar2;
  bool bVar3;
  int *piVar4;
  int *local_14;
  int *local_10;
  
  piVar4 = *(int **)((int)this + 0x18);
  local_14 = (int *)0x0;
  uStack_3 = 0;
  ppvVar2 = &pvStack_c;
  if (piVar4 != *(int **)((int)this + 0x1c)) {
    do {
      local_10 = (int *)&stack0xffffffd4;
      bVar3 = wstring_equals(*(undefined4 **)(*piVar4 + 4),param_1);
      if (bVar3) break;
      piVar4 = piVar4 + 1;
      ppvVar2 = ExceptionList;
    } while (piVar4 != *(int **)((int)this + 0x1c));
  }
  if (piVar4 == *(int **)((int)this + 0x1c)) {
    piVar4 = operator_new(0x24);
    if (piVar4 == (int *)0x0) {
      piVar4 = (int *)0x0;
    }
    else {
      piVar4[1] = 0;
      piVar4[2] = 0;
      piVar4[4] = 0;
      piVar4[5] = 0;
      piVar4[6] = 0;
      *piVar4 = (int)&PTR_FUN_004e70a4;
      piVar4[8] = 0;
    }
    local_10 = piVar4;
    if (piVar4 != (int *)0x0) {
      (**(code **)*piVar4)();
    }
    if (piVar4 != (int *)0x0) {
      (**(code **)*piVar4)();
    }
    local_14 = piVar4;
    if (piVar4 != (int *)0x0) {
      (**(code **)(*piVar4 + 4))();
    }
    if (param_1 != (undefined4 *)0x0) {
      (**(code **)*param_1)();
    }
    if ((int *)piVar4[1] != (int *)0x0) {
      (**(code **)(*(int *)piVar4[1] + 4))();
    }
    piVar4[1] = (int)param_1;
    if (param_2 != (undefined4 *)0x0) {
      (**(code **)*param_2)();
    }
    if ((int *)piVar4[2] != (int *)0x0) {
      (**(code **)(*(int *)piVar4[2] + 4))();
    }
    piVar4[2] = (int)param_2;
    iVar1 = *(int *)((int)this + 0x18);
    if ((iVar1 == 0) ||
       ((uint)(*(int *)((int)this + 0x20) - iVar1 >> 2) <=
        (uint)(*(int *)((int)this + 0x1c) - iVar1 >> 2))) {
      FUN_0040e160((int)this + 0x14,*(int **)((int)this + 0x1c),(void *)0x1,(int *)&local_14);
      piVar4 = local_14;
    }
    else {
      piVar4 = *(int **)((int)this + 0x1c);
      FUN_00404960((void *)0x1,piVar4,(int *)&local_14);
      *(int **)((int)this + 0x1c) = piVar4 + 1;
      piVar4 = local_14;
    }
  }
  else {
    if ((undefined4 *)*piVar4 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar4)();
    }
    piVar4 = (int *)*piVar4;
  }
  piVar4[7] = param_3;
  _local_4 = CONCAT31(uStack_3,1);
  (**(code **)(*piVar4 + 4))();
  return;
}

// ===== 0x40bdb0  FUN_0040bdb0  (215 байт)
void __thiscall FUN_0040bdb0(void *this,undefined4 *param_1,int param_2)

{
  void **ppvVar1;
  bool bVar2;
  int *piVar3;
  int iVar4;
  int *unaff_retaddr;
  
  piVar3 = *(int **)((int)this + 0x18);
  ppvVar1 = &local_c;
  if (piVar3 != *(int **)((int)this + 0x1c)) {
    do {
      bVar2 = wstring_equals(*(undefined4 **)(*piVar3 + 4),param_1);
      if (bVar2) break;
      piVar3 = piVar3 + 1;
      ppvVar1 = ExceptionList;
    } while (piVar3 != *(int **)((int)this + 0x1c));
  }
  if (((piVar3 != *(int **)((int)this + 0x1c)) && (*(int *)(*piVar3 + 0x1c) = param_2, param_2 == 2)
      ) && (iVar4 = *(int *)(*piVar3 + 0x10), iVar4 != *(int *)(*piVar3 + 0x14))) {
    do {
      (**(code **)(*(int *)this + 0x10))();
      if (unaff_retaddr[3] == 1) {
        unaff_retaddr[3] = 2;
      }
      (**(code **)(*unaff_retaddr + 4))();
      iVar4 = iVar4 + 4;
    } while (iVar4 != *(int *)(*piVar3 + 0x14));
  }
  return;
}

// ===== 0x40be90  FUN_0040be90  (145 байт)
undefined4 __thiscall FUN_0040be90(void *this,undefined4 *param_1)

{
  bool bVar1;
  int *piVar2;
  
  piVar2 = *(int **)((int)this + 0x18);
  if (piVar2 != *(int **)((int)this + 0x1c)) {
    do {
      bVar1 = wstring_equals(*(undefined4 **)(*piVar2 + 4),param_1);
      if (bVar1) break;
      piVar2 = piVar2 + 1;
    } while (piVar2 != *(int **)((int)this + 0x1c));
    if (piVar2 != *(int **)((int)this + 0x1c)) {
      return *(undefined4 *)(*piVar2 + 0x1c);
    }
  }
  return 0;
}

// ===== 0x40bf60  FUN_0040bf60  (274 байт)
void __thiscall FUN_0040bf60(void *this,undefined4 *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  bool bVar3;
  int *piVar4;
  int *local_10;
  
  piVar4 = *(int **)((int)this + 0x18);
  if (piVar4 != *(int **)((int)this + 0x1c)) {
    while( true ) {
      local_10 = (int *)&stack0xffffffdc;
      bVar3 = wstring_equals(*(undefined4 **)(*piVar4 + 4),param_1);
      if (bVar3) break;
      piVar4 = piVar4 + 1;
      if (piVar4 == *(int **)((int)this + 0x1c)) {
        return;
      }
    }
    local_10 = param_2;
    if (param_2 != (int *)0x0) {
      (**(code **)*param_2)();
    }
    iVar1 = *piVar4;
    iVar2 = *(int *)(iVar1 + 0x10);
    if ((iVar2 == 0) ||
       ((uint)(*(int *)(iVar1 + 0x18) - iVar2 >> 2) <= (uint)(*(int *)(iVar1 + 0x14) - iVar2 >> 2)))
    {
      FUN_0040db40(iVar1 + 0xc,*(int **)(iVar1 + 0x14),(void *)0x1,(int *)&local_10);
    }
    else {
      piVar4 = *(int **)(iVar1 + 0x14);
      FUN_0040e7c0((void *)0x1,piVar4,(int *)&local_10);
      *(int **)(iVar1 + 0x14) = piVar4 + 1;
    }
    if (param_2 != (int *)0x0) {
      (**(code **)(*param_2 + 4))();
    }
  }
  return;
}

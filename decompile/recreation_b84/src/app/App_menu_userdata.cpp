// Приложение: главное меню, файл userdata.ngh, строки интерфейса
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x401010–0x403fa0, функций: 87.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x401010  FUN_00401010  (65 байт)
void FUN_00401010(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x34))();
  return;
}

// ===== 0x401060  FUN_00401060  (97 байт)
void __fastcall FUN_00401060(undefined4 *param_1)

{
  
  *param_1 = &PTR_LAB_004e8e58;
  if ((int *)param_1[2] != (int *)0x0) {
    (**(code **)(*(int *)param_1[2] + 4))();
  }
  param_1[2] = 0;
  if ((int *)param_1[1] != (int *)0x0) {
    (**(code **)(*(int *)param_1[1] + 4))();
  }
  param_1[1] = 0;
  return;
}

// ===== 0x4010d0  FUN_004010d0  (26 байт)
void FUN_004010d0(void)

{
  undefined4 *puVar1;
  int in_EAX;
  int *unaff_ESI;
  
  puVar1 = *(undefined4 **)(in_EAX + 4);
  *unaff_ESI = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)(0);
  }
  return;
}

// ===== 0x4010f0  FUN_004010f0  (30 байт)
undefined4 * __thiscall FUN_004010f0(void *this,byte param_1)

{
  FUN_00401060(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x401110  App::retainOptions  (26 байт)  [high: src/app/App_menu_userdata.cpp:63 — Возвращает поле +0x2c со счётчиком ссылок; 0x402890 меняет через него coloredcursors (+0x2d) из 0x40a920]
void App::retainOptions(void)

{
  undefined4 *puVar1;
  int in_EAX;
  int *unaff_ESI;
  
  puVar1 = *(undefined4 **)(in_EAX + 0x2c);
  *unaff_ESI = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)(0);
  }
  return;
}

// ===== 0x401130  FUN_00401130  (26 байт)
void FUN_00401130(void)

{
  undefined4 *puVar1;
  int in_EAX;
  int *unaff_ESI;
  
  puVar1 = *(undefined4 **)(in_EAX + 0x20);
  *unaff_ESI = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)(0);
  }
  return;
}

// ===== 0x401150  App::retainUserData  (26 байт)  [high: src/app/App_menu_userdata.cpp:95 — Поле +0x30 заполняется из 0x40c920 в 0x40eb00; 0x401f70 передаёт объекту userdata.ngh]
void App::retainUserData(void)

{
  undefined4 *puVar1;
  int in_EAX;
  int *unaff_ESI;
  
  puVar1 = *(undefined4 **)(in_EAX + 0x30);
  *unaff_ESI = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)(0);
  }
  return;
}

// ===== 0x401170  FUN_00401170  (429 байт)
/* [B84/PE: menu] Ручная декомпиляция по EXE + GFXEngine.dll + Loader.dll.
   Ниже исходный вывод Ghidra сохранён для сверки. В блоках B84/PE:
   field(p,n) = *(u32*)((u8*)p+n); v(p,n,...) = вызов по байтовому
   смещению n в vtable с ECX=p. ref — удерживаемая ссылка. Опущены SEH и
   временные AddRef/Release. VA с префиксом G: и L: относятся к РАЗНЫМ DLL.
   Воспроизведение: python tools/verify_menu_b84.py <папка с тремя PE>.

   401170(this, app, mode, key) — четыре слова [EBP+08/0c/10/14], RET 10h
   в 4014b9. 401335, 4013cf — продолжения того же кадра, не новые аргументы.
   Объект Menu 24h байта: +00 vft 004e8e34 после конструктора, +04 App
   (404c17), +08 GUIEngine (404c85→404caf), +0c App[20h] (4011cd→4011f0),
   +10 и +14 два разных MsgList (401243→40126a, 401281→4012a8),
   +18 MainMenuGUI (40144d), +1c SFXEngine (401209→401231), +20 счётчик
   (401d06, 45bca0/401d70). Не смешивать с полями объекта MainMenuGUI.
*/
void FUN_00401170(int *param_1,undefined4 *param_2)

{
  int *piVar1;
  undefined4 *puVar2;
  int *local_24;
  int *local_20;
  int *local_1c;
  undefined1 *local_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_00496937;
  pvStack_10 = ExceptionList;
  local_14 = &stack0xffffffc0;
  local_8 = 1;
  FUN_00404bc0(param_1,param_2);
  *param_1 = (int)&PTR_LAB_004e8e7c;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  local_8._0_1_ = 7;
  piVar1 = (int *)FUN_00401130();
  local_8 = CONCAT31(local_8._1_3_,8);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if ((int *)param_1[3] != (int *)0x0) {
    (**(code **)(*(int *)param_1[3] + 4))();
  }
  param_1[3] = *piVar1;
  local_8._0_1_ = 7;
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  piVar1 = (int *)App::retainSfxEngine();
  local_8 = CONCAT31(local_8._1_3_,9);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if ((int *)param_1[7] != (int *)0x0) {
    (**(code **)(*(int *)param_1[7] + 4))();
  }
  param_1[7] = *piVar1;
  local_8._0_1_ = 7;
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  piVar1 = (int *)createMsgList();
  local_8 = CONCAT31(local_8._1_3_,10);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if ((int *)param_1[4] != (int *)0x0) {
    (**(code **)(*(int *)param_1[4] + 4))();
  }
  param_1[4] = *piVar1;
  local_8._0_1_ = 7;
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  piVar1 = (int *)createMsgList();
  local_8 = CONCAT31(local_8._1_3_,0xb);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if ((int *)param_1[5] != (int *)0x0) {
    (**(code **)(*(int *)param_1[5] + 4))();
  }
  param_1[5] = *piVar1;
  local_8._0_1_ = 7;
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  (**(code **)(*(int *)param_1[2] + 0x44))();
  local_8._0_1_ = 0xc;
  (**(code **)(*local_1c + 0x18))();
  puVar2 = (undefined4 *)FUN_00404d40(&local_20);
  local_8._0_1_ = 0xd;
  (**(code **)(*(int *)*puVar2 + 0x14))();
  local_8._0_1_ = 0xf;
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
  }
  local_20 = (int *)0x0;
  local_8 = CONCAT31(local_8._1_3_,0x10);
  (**(code **)(*local_1c + 0x14))();
  Menu::loadMainMenuStringsPart();
  return;
}

// ===== 0x40131d  FUN_0040131d  (19 байт)
undefined * Catch_0040131d(void)

{
  FUN_004352d0("generic\\strings.xml");
  return &DAT_401330;
}

// ===== 0x401335  Menu::loadMainMenuStringsPart  (130 байт)  [high: src/app/App_menu_userdata.cpp:214 — Продолжение 0x401170: mainmenu\strings.xml через слот +0x14; использует EBP родителя]
void Menu::loadMainMenuStringsPart(void)

{
  int iVar1;
  int *piVar2;
  undefined4 *puVar3;
  int *piVar4;
  int *unaff_EBX;
  int unaff_EBP;
  undefined4 uStack_c;
  int iStack_8;
  char *pcStack_4;
  
  *(undefined4 *)(unaff_EBP + -4) = 0xf;
  pcStack_4 = (char *)0x401346;
  puVar3 = (undefined4 *)FUN_00404d40(unaff_EBP + -0x24);
  iVar1 = *(int *)*puVar3;
  pcStack_4 = "mainmenu\\strings.xml";
  iStack_8 = unaff_EBP + -0x20;
  *(undefined1 *)(unaff_EBP + -4) = 0x12;
  uStack_c = 0x40135a;
  piVar4 = (int *)(**(code **)(iVar1 + 0x14))();
  piVar2 = (int *)*piVar4;
  *(undefined1 *)(unaff_EBP + -4) = 0x13;
  if (piVar2 != unaff_EBX) {
    uStack_c = 0x40136a;
    (**(code **)*piVar2)();
  }
  if (*(int **)(unaff_EBP + -0x14) != unaff_EBX) {
    uStack_c = 0x401376;
    (**(code **)(**(int **)(unaff_EBP + -0x14) + 4))();
  }
  *(int *)(unaff_EBP + -0x14) = *piVar4;
  *(undefined1 *)(unaff_EBP + -4) = 0x12;
  if (*(int **)(unaff_EBP + -0x20) != unaff_EBX) {
    uStack_c = 0x40138b;
    (**(code **)(**(int **)(unaff_EBP + -0x20) + 4))();
  }
  *(int **)(unaff_EBP + -0x20) = unaff_EBX;
  *(undefined1 *)(unaff_EBP + -4) = 0xf;
  if (*(int **)(unaff_EBP + -0x24) != unaff_EBX) {
    uStack_c = 0x40139e;
    (**(code **)(**(int **)(unaff_EBP + -0x24) + 4))();
  }
  uStack_c = *(undefined4 *)(unaff_EBP + -0x14);
  iVar1 = **(int **)(unaff_EBP + -0x18);
  *(undefined1 *)(unaff_EBP + -4) = 0x14;
  *(undefined4 **)(unaff_EBP + -0x24) = &uStack_c;
  (**(code **)(iVar1 + 0x14))();
  FUN_004013cf();
  return;
}

// ===== 0x4013b7  FUN_004013b7  (19 байт)
undefined * Catch_004013b7(void)

{
  FUN_004352d0("mainmenu\\strings.xml");
  return &DAT_4013ca;
}

// ===== 0x4013cf  FUN_004013cf  (237 байт)
/* [B84/PE] EDI=this. 4013df..401427: все СЕМЬ слов на стеке, не один out.
   Имена внешних типов из декорированного импорта [004dc03c] и совпадающего
   экспорта G:1001b170. ApplicationVersionInfo передаётся по значению (8 байт).
      createMainMenuGUI(&tmp, this[08h], mode, key, this[04h][30h],
                        version.word32_0, version.word32_1);
      this[18h] = ref(tmp);
      FUN_0040ef00(app, STR_title);                 // 40146f..40147f, без if(mode)
   G:1001b1ad → 1001b870 → 1001a550; [obj]=100a2df8, [obj+0c]=GUIEngine.
   G:1001b1f7: v(obj,10h,mode,key) ДО возврата объекта; цель G:1001a750.
   См. таблицу ниже у 401b00. Сам факт вызова 40ef00 не гарантирует звук.
*/
void FUN_004013cf(void)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int *piVar4;
  int *unaff_EBX;
  int unaff_EBP;
  int unaff_EDI;
  undefined4 local_18;
  undefined4 uStack_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 uStack_8;
  
  *(undefined4 *)(unaff_EBP + -4) = 0xf;
  uStack_8 = 0x4013df;
  Window::copyVersionWords((undefined4 *)(unaff_EBP + -0x30));
  uStack_8 = *(undefined4 *)(unaff_EBP + -0x30);
  puVar3 = (undefined4 *)App::retainUserData();
  uStack_14 = *(undefined4 *)(unaff_EBP + 0x10);
  *(undefined4 **)(unaff_EBP + -0x28) = &local_c;
  local_10 = *(undefined4 *)(unaff_EBP + 0x14);
  *(undefined4 **)(unaff_EBP + -0x28) = &local_10;
  local_18 = *(undefined4 *)(unaff_EDI + 8);
  *(undefined4 **)(unaff_EBP + 0x10) = &local_18;
  *(undefined1 *)(unaff_EBP + -4) = 0x16;
  piVar4 = (int *)createMainMenuGUI(unaff_EBP + -0x20);
  piVar1 = (int *)*piVar4;
  *(undefined1 *)(unaff_EBP + -4) = 0x17;
  if (piVar1 != unaff_EBX) {
    (**(code **)*piVar1)();
  }
  if (*(int **)(unaff_EDI + 0x18) != unaff_EBX) {
    (**(code **)(**(int **)(unaff_EDI + 0x18) + 4))();
  }
  piVar1 = *(int **)(unaff_EBP + -0x20);
  *(int *)(unaff_EDI + 0x18) = *piVar4;
  *(undefined1 *)(unaff_EBP + -4) = 0x16;
  if (piVar1 != unaff_EBX) {
    (**(code **)(*piVar1 + 4))();
  }
  *(int **)(unaff_EBP + -0x20) = unaff_EBX;
  *(undefined1 *)(unaff_EBP + -4) = 0xf;
  if (*(int **)(unaff_EBP + -0x24) != unaff_EBX) {
    (**(code **)(**(int **)(unaff_EBP + -0x24) + 4))();
  }
  uVar2 = STR_title;
  *(undefined1 **)(unaff_EBP + 0x10) = &stack0xfffffffc;
  uStack_8 = 0x401484;
  FUN_0040ef00(*(void **)(unaff_EBP + 0xc),uVar2);
  *(undefined1 *)(unaff_EBP + -4) = 0xc;
  if (*(int **)(unaff_EBP + -0x14) != unaff_EBX) {
    (**(code **)(**(int **)(unaff_EBP + -0x14) + 4))();
  }
  *(int **)(unaff_EBP + -0x14) = unaff_EBX;
  *(undefined1 *)(unaff_EBP + -4) = 7;
  if (*(int **)(unaff_EBP + -0x18) != unaff_EBX) {
    (**(code **)(**(int **)(unaff_EBP + -0x18) + 4))();
  }
  return;
}

// ===== 0x4014c0  FUN_004014c0  (31 байт)
undefined4 * __thiscall FUN_004014c0(void *this,byte param_1)

{
  FUN_004014e0(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x4014e0  FUN_004014e0  (171 байт)
void FUN_004014e0(undefined4 *param_1)

{
  
  *param_1 = &PTR_LAB_004e8e7c;
  if ((int *)param_1[7] != (int *)0x0) {
    (**(code **)(*(int *)param_1[7] + 4))();
  }
  param_1[7] = 0;
  local_4._0_1_ = 3;
  if ((int *)param_1[6] != (int *)0x0) {
    (**(code **)(*(int *)param_1[6] + 4))();
  }
  param_1[6] = 0;
  local_4._0_1_ = 2;
  if ((int *)param_1[5] != (int *)0x0) {
    (**(code **)(*(int *)param_1[5] + 4))();
  }
  param_1[5] = 0;
  local_4._0_1_ = 1;
  if ((int *)param_1[4] != (int *)0x0) {
    (**(code **)(*(int *)param_1[4] + 4))();
  }
  param_1[4] = 0;
  if ((int *)param_1[3] != (int *)0x0) {
    (**(code **)(*(int *)param_1[3] + 4))();
  }
  param_1[3] = 0;
  FUN_00401060(param_1);
  return;
}

// ===== 0x4015c0  FUN_004015c0  (75 байт)
undefined4 __thiscall FUN_004015c0(void *this,undefined4 param_1,void *param_2)

{
  undefined4 uVar1;
  void *local_14;
  undefined1 *local_10;
  
  local_10 = (undefined1 *)&local_14;
  local_14 = param_2;
  uVar1 = (**(code **)(**(int **)((int)this + 8) + 0x10))(param_1);
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x401610  FUN_00401610  (353 байт)
/* [B84/PE] App::tickFrame 4100a2→4100be: сначала переход, затем вызов
   active[vt+1c] (004e8e34+1c → 401610). Две очереди и два получателя.
   Псевдокод потока, out-ссылки записаны как возвращаемые значения:
      sink = FUN_00401c10(&this);                  // 40163b, vft 004e8ca0, +4=this
      tmp = createMsgList();                       // 401671, затем ссылка заменяется
      tmp = v(this[18h], 08h, this[10h]);          // 401692 → G:1001afb0
      v(tmp, 18h, this[14h]);                      // 4016de, копии, НЕ перенос
      while (!v(this[14h], 10h)) {                 // 4016e6, AL=(размер==0)
          msg = v(this[14h], 0ch);                 // 401705, удалить первый
          v(msg, 08h, sink);                       // 4016ed..401711, sink=EDI
      }
      return true;                                 // 401763, только AL
   G:1001b022..1001b078 сначала опустошает this[10h] с ДРУГИМ получателем
   (1001afe9). G:1001b08f..1001b0e8: создаёт выходной список, копирует
   в него очередь GUIEngine[34h] через +48h/+18h, затем очищает источник
   через +48h/+1ch. L:100275c4: +08 append, +0c pop_front, +10 empty,
   +18 copyTo (10009293..100092ab), +1c clear. Для связки нужно различать
   три разных +08: вставка в список, обработка сообщения, обновление GUI.
*/
/* WARNING: Removing unreachable block (ram,0x004016c7) */

undefined4 __fastcall FUN_00401610(undefined1 *param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  int *unaff_EBX;
  int *unaff_EBP;
  int *unaff_ESI;
  int *local_1c;
  void *pvStack_18;
  undefined1 *local_14;
  int *local_10;
  
  local_14 = param_1;
  piVar1 = (int *)FUN_00401c10(&local_14);
  piVar1 = (int *)*piVar1;
  local_10 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 2;
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  createMsgList();
  local_14 = &stack0xffffffcc;
  piVar2 = (int *)(**(code **)(**(int **)(param_1 + 0x18) + 8))();
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if (unaff_EBP != (int *)0x0) {
    (**(code **)(*unaff_EBP + 4))();
  }
  (**(code **)(*(int *)*piVar2 + 0x18))();
  while( true ) {
    uVar3 = (**(code **)(**(int **)(param_1 + 0x14) + 0x10))();
    if ((char)uVar3 != '\0') break;
    local_10._0_1_ = 5;
    puVar4 = (undefined4 *)(**(code **)(**(int **)(param_1 + 0x14) + 0xc))(&stack0xffffffdc);
    local_14 = (undefined1 *)CONCAT31(local_14._1_3_,7);
    (**(code **)(*(int *)*puVar4 + 8))();
    local_10 = (int *)CONCAT31(local_10._1_3_,3);
    if (unaff_EBX != (int *)0x0) {
      (**(code **)(*unaff_EBX + 4))();
    }
    unaff_EBX = (int *)0x0;
  }
  local_10 = (int *)CONCAT31(local_10._1_3_,2);
  if (unaff_ESI != (int *)0x0) {
    uVar3 = (**(code **)(*unaff_ESI + 4))();
  }
  local_10 = (int *)0xffffffff;
  if (piVar1 != (int *)0x0) {
    uVar3 = (**(code **)(*piVar1 + 4))();
  }
  return CONCAT31((int3)((uint)uVar3 >> 8),1);
}

// ===== 0x401780  FUN_00401780  (28 байт)
void FUN_00401780(undefined4 param_1)

{
  int iVar1;
  int in_EAX;
  undefined4 uVar2;
  
  iVar1 = **(int **)(in_EAX + 0x18);
  uVar2 = Window::getHandle();
  (**(code **)(iVar1 + 0x38))(param_1,uVar2);
  return;
}

// ===== 0x4017a0  FUN_004017a0  (62 байт)
void FUN_004017a0(int param_1)

{
  int in_EAX;
  
  (**(code **)(**(int **)(in_EAX + 0x18) + 0x3c))();
  if (param_1 == 0) {
    Menu::requestQuitIfAttached();
  }
  else {
    if (param_1 == 1) {
      FUN_00401ac0();
      return;
    }
    if (param_1 == 2) {
      Menu::showEpisodePicker();
      return;
    }
  }
  return;
}

// ===== 0x4017e0  Menu::requestQuitIfAttached  (13 байт)  [high: src/app/App_menu_userdata.cpp:499 — Проверка +4 и вызов 0x40ff80; вызывается из 0x401e50 и подтверждения 0x401f70]
void Menu::requestQuitIfAttached(void)

{
  int in_EAX;
  
  if (*(int *)(in_EAX + 4) != 0) {
    App::requestQuit();
    return;
  }
  return;
}

// ===== 0x4017f0  FUN_004017f0  (77 байт)
void __thiscall FUN_004017f0(void *this,undefined4 *param_1)

{
  
  if (*(int *)((int)this + 4) != 0) {
    FUN_0040ff00(param_1);
  }
  return;
}

// ===== 0x401840  FUN_00401840  (286 байт)
void FUN_00401840(int param_1,undefined1 param_2)

{
  int *piVar1;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  (**(code **)(**(int **)(param_1 + 0x18) + 0x14))();
  piVar1 = operator_new(0x30);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    *piVar1 = (int)&PTR_FUN_004e8c94;
    piVar1[0xb] = 0;
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  uStack_4 = 0;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  uStack_4._0_1_ = 2;
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  App::retainOptions();
  *(undefined1 *)(piVar1 + 1) = param_2;
  piVar1[9] = piVar1[10];
  *(undefined1 *)((int)piVar1 + 0x1d) = *(undefined1 *)((int)piVar1 + 0x2d);
  *(undefined1 *)((int)piVar1 + 0x15) = *(undefined1 *)((int)piVar1 + 0x12);
  piVar1[8] = piVar1[9];
  *(undefined1 *)(piVar1 + 7) = *(undefined1 *)((int)piVar1 + 0x19);
  *(undefined1 *)(piVar1 + 10) = *(undefined1 *)((int)piVar1 + 0x2e);
  piVar1[2] = piVar1[2];
  *(char *)(piVar1 + 3) = (char)piVar1[4];
  piVar1[4] = piVar1[3];
  *(undefined1 *)(piVar1 + 5) = *(undefined1 *)((int)piVar1 + 0x11);
  piVar1[6] = piVar1[5];
  *(char *)((int)piVar1 + 0x29) = (char)piVar1[1];
  *(undefined1 *)((int)piVar1 + 0x2a) = *(undefined1 *)((int)piVar1 + 5);
  uStack_4 = CONCAT31(uStack_4._1_3_,3);
  (**(code **)(**(int **)(param_1 + 0x10) + 8))();
  (**(code **)(*piVar1 + 4))();
  (**(code **)(*piVar1 + 4))();
  return;
}

// ===== 0x401960  FUN_00401960  (8 байт)
void FUN_00401960(void)

{
  int in_EAX;
  
                    /* WARNING: Could not recover jumptable at 0x00401965. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(int **)(in_EAX + 0x18) + 0x18))();
  return;
}

// ===== 0x401970  FUN_00401970  (8 байт)
void FUN_00401970(void)

{
  int in_EAX;
  
                    /* WARNING: Could not recover jumptable at 0x00401975. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(int **)(in_EAX + 0x18) + 0x1c))();
  return;
}

// ===== 0x401980  FUN_00401980  (8 байт)
void FUN_00401980(void)

{
  int in_EAX;
  
                    /* WARNING: Could not recover jumptable at 0x00401985. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(int **)(in_EAX + 0x18) + 0x20))();
  return;
}

// ===== 0x401990  Menu::showEpisodePicker  (8 байт)  [high: GUI+0x24 → GFX:0x1001ac00; строит обе половины меню эпизодов]
/* [B84/PE] Прямой эффект: не выход из приложения
   или смена App[0c]. 401995 → G:100a2df8[+24] → 1001ac00:
      gui[18h] = controller; 1001c510(controller,gui[0ch],v(gui,44h));
      // 1001c58a/1001c62e: dialogs\newgameright.xml, dialogs\newgameleft.xml
      // обе половины добавлены через GUIEngine+34h (1001c5dc/1001c67f).
      v(gui[0ch],38h,gui[10h]);                     // 1001ace6, убрать mainmenu
   Тот же вызов в режиме 2 и после закрытия результата (402c53→402c5b).
*/
void Menu::showEpisodePicker(void)

{
  int in_EAX;
  
                    /* WARNING: Could not recover jumptable at 0x00401995. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(int **)(in_EAX + 0x18) + 0x24))();
  return;
}

// ===== 0x4019a0  FUN_004019a0  (23 байт)
void FUN_004019a0(void)

{
  int in_EAX;
  
  (**(code **)(**(int **)(in_EAX + 0x18) + 0x28))();
  FUN_00401ac0();
  return;
}

// ===== 0x4019c0  FUN_004019c0  (188 байт)
/* [B84/PE] Восстановлены пропущенные аргументы и зависимость от UserData:
      key = param_2; data = this[04h][30h];         // 4019df, 4019ff→401a0f
      status = v(data, 28h, key);                  // 401a1d, key на стеке с 4019f2
      v(this[18h], 2ch, ref(key), status);         // 401a22 PUSH EAX → 401a39
   Vft 004e70ac+28 → 40be90: перебор [data+18h,data+1ch) с шагом 4,
   wstring_equals(entry[04h],key) → entry[1ch]; если нет совпадения → 0.
   G:1001ad40: объект результата в GUI[24h]. Switch 1001ae48[status-3]:
      3 → dialogs/victorydlg.xml         4 → dialogs/victory_bronze_dlg.xml
      5 → dialogs/victory_silver_dlg.xml 6 → dialogs/victory_gold_dlg.xml
   Иначе 1001adb4 → 1001ade0: пропуск загрузки XML, НЕ выбор обычной победы.
   Во всех случаях 10023170(gui[24h],key,status), затем GUIEngine+34h для
   результата и +38h для mainmenu. Допустимость иных status не установлена.
*/
void FUN_004019c0(int param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  void *unaff_EBP;
  int *unaff_EDI;
  int *piStack_8;
  
  piStack_8 = (int *)&LAB_00495580;
  uStack_3 = 0;
  FUN_004010d0();
  puVar1 = (undefined4 *)App::retainUserData();
  _local_4 = CONCAT31(uStack_3,5);
  (**(code **)(*(int *)*puVar1 + 0x28))();
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
  }
  (**(code **)(**(int **)(param_1 + 0x18) + 0x2c))();
  if (piStack_8 != (int *)0x0) {
    (**(code **)(*piStack_8 + 4))();
  }
  piStack_8 = (int *)0x0;
  if (unaff_EDI != (int *)0x0) {
    (**(code **)(*unaff_EDI + 4))();
  }
  return;
}

// ===== 0x401a80  FUN_00401a80  (8 байт)
void FUN_00401a80(void)

{
  int in_EAX;
  
                    /* WARNING: Could not recover jumptable at 0x00401a85. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(int **)(in_EAX + 0x18) + 0x30))();
  return;
}

// ===== 0x401a90  FUN_00401a90  (34 байт)
void FUN_00401a90(void)

{
  int unaff_ESI;
  undefined4 uStack_8;
  undefined1 *puStack_4;
  
  uStack_8 = 0x401a99;
  (**(code **)(**(int **)(unaff_ESI + 0x18) + 0x34))();
  puStack_4 = (undefined1 *)&uStack_8;
  uStack_8 = 0;
  (**(code **)(**(int **)(unaff_ESI + 0x18) + 0x10))(1);
  return;
}

// ===== 0x401ac0  Menu::setGuiModeAndRequestTitle  (55 байт)  [high: ESI=Menu, EDX=mode; 0x402c80 passes 1]
/* [B84/PE] Переход splash → mainmenu без замены App[10h].
   G:100a2be8 (vft splash): +18 → 10022370 при u32(event)==1;
   +1c → 10022460 при (u8(event+6)&7)!=0. Обе ветки кладут сообщение с
   vft 100a2084 в GUIEngine+48h → MsgList+08h (10022417/10022503).
   Доставка через 401610: v(msg,08h,sink) → G:10021f10 вызывает
   v(sink,10h,msg). Недостающая в исходном экспорте функция EXE:
      402c80(sink=ECX, msg) {                       // RET 4, AL=1
          ESI = sink[04h]; EDX = 1;                 // 402c96, 402c99
          FUN_00401ac0(ESI, EDX); return true;      // 402ca6
      }
      401ac0(menu=ESI, mode=EDX) {
          v(menu[18h],10h,mode,null);              // 401ac4..401ad4
          if (menu[04h]) FUN_0040ef00(menu[04h], STR_title);
      }
   Это два проверенных условия доставки, не утверждение о всех возможных
   способах закрытия заставки, раскладке устройства или длительности показа.
*/
// Lifted signature: ESI=menu, EDX=mode. These are native register
// inputs, not a C/C++ ABI inferred from the old void(void) output.
void Menu::setGuiModeAndRequestTitle(void *menu, unsigned mode)
{
    auto *bytes = reinterpret_cast<char *>(menu);
    auto *gfx = *reinterpret_cast<void **>(bytes + 0x18);
    using SetMode = void (__thiscall *)(void *, unsigned, void *);
    (*reinterpret_cast<SetMode **>(gfx))[4](gfx, mode, nullptr);
    auto *app = *reinterpret_cast<void **>(bytes + 4);
    if (app != nullptr) FUN_0040ef00(app, STR_title);
}

// ===== 0x401b00  Menu::createForMode  (216 байт)  [medium: src/app/App_menu_userdata.cpp:706 — Из 0x40f490 и 0x40f600; обёртка над 0x401ca0 с проверками режима 2 и 4]
/* [B84/PE] Поправка типов: param_3 — число, не адрес; param_4 — in<String>.
   401b1b EDI=mode; 401b27..401b42: три LEA [ESP+34h] при изменении ESP.
      Menu::createForMode(out, app, mode, key) {
          tmp = FUN_00401ca0(EBX=&local, &app, &mode, &key);
          view = ref(*tmp);                         // 401b47..401b6b
          if (mode==2) FUN_00401990(view);          // 401b7d: выбор эпизода
          else if (mode==4) FUN_004019c0(view,key); // 401b97: результат
          *out = ref(view); return out;
      }
   ДВЕ разные таблицы: pending=App[0c] → 410048[pending-1] в 40ff90;
   mode → G:1001aa34[mode] в 1001a750. Не приравнивать их номера.
   • Если [EDI+108h]==0, 4122ed→40fde0 запрашивает pending=1; иначе 4122e3
     идёт отдельно через 40ff60. Pending 1/2 вызывают 40f490 с 0/1
     (40ffa9/40ffbb). Нет active → mode 0 при ОБОИХ (40f4df→40f5a5);
     иначе 40f4ea читает аргумент, а не адрес возврата: 0 → mode 1
     (40f555), 1 → mode 2 (40f50f). Во всех трёх вызовах key=null.
   • Pending 6 → 40f600, [App+14h]=active; mode 3, key=[active+4ch]
     через 40ea30 (40f68f→40f6b4). Pending 3 → 40f3c0, mode 4,
     key=App[3ch] (40f417→40f432). В 40fdf0 входной ненулевой key
     сохраняется и ставит pending=3, нулевой ставит pending=2.
   GFX: пути от dialogs\, добавление/снятие через GUIEngine+34h/+38h.
      0 → 1001a788: [20h]=splasher.xml; 100220d0(version); добавить; return.
      1 → 1001a802: снять/освободить [20h], если он есть; [10h]=mainmenu.xml;
          10019720(version) (форматы Version и Build); добавить.
    2,4 → 1001a8a8: [10h]=mainmenu.xml; добавить БЕЗ 10019720; далее
          срабатывают разные post-call EXE (выше), не пустой общий режим.
      3 → 1001a983: key передан через 1001b4f0; 1001a310 загружает
          mainmenuwhilegame.xml; объект записан в [10h] и добавлен.
   Ненулевые режимы сходятся к 1001a918: если нет [14h], загрузить
   options.xml в [14h]. Это создание, а не немедленный показ окна опций.
*/
int * __cdecl Menu::createForMode(int *param_1,undefined4 param_2,int *param_3,undefined4 *param_4)

{
  int *piVar1;
  int *piVar2;
  int *local_18;
  
  piVar1 = param_3;
  piVar2 = (int *)FUN_00401ca0(&param_2);
  piVar2 = (int *)*piVar2;
  local_4._0_1_ = 3;
  param_3 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  if (piVar1 == (int *)0x2) {
    Menu::showEpisodePicker();
  }
  else if (piVar1 == (int *)0x4) {
    FUN_004019c0((int)piVar2,param_4);
  }
  *param_1 = (int)piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  return param_1;
}

// ===== 0x401be0  FUN_00401be0  (11 байт)
void __fastcall FUN_00401be0(int param_1)

{
  *(int *)(param_1 + 0x2c) = *(int *)(param_1 + 0x2c) + 1;
  return;
}

// ===== 0x401bf0  FUN_00401bf0  (22 байт)
void __fastcall FUN_00401bf0(void *param_1)

{
  *(int *)((int)param_1 + 0x2c) = *(int *)((int)param_1 + 0x2c) + -1;
  if (*(int *)((int)param_1 + 0x2c) == 0) {
    _free(param_1);
  }
  return;
}

// ===== 0x401c10  FUN_00401c10  (129 байт)
void FUN_00401c10(undefined4 *param_1)

{
  undefined4 *puVar1;
  undefined4 *unaff_EBX;
  
  puVar1 = operator_new(0xc);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    FUN_00401de0(puVar1,(undefined4 *)*param_1);
    *puVar1 = &PTR_FUN_004e8ca0;
    puVar1[2] = 0;
  }
  *unaff_EBX = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return;
}

// ===== 0x401ca0  FUN_00401ca0  (153 байт)
/* [B84/PE] Не void: EBX=out, три указателя в стеке. 401cd6..401cfb:
      view = new(0x24);
      if (view) {
          FUN_00401170(view, *pApp, *pMode, *pKey);
          view[0] = 0x4e8e34; view[20h] = 0;
      }
      *out = ref(view); return out;                 // 401d1d, 401d29, RET 0ch
*/
void FUN_00401ca0(undefined4 *param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 *unaff_EBX;
  
  piVar1 = operator_new(0x24);
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    FUN_00401170(piVar1,(undefined4 *)*param_1);
    *piVar1 = (int)&PTR_FUN_004e8e34;
    piVar1[8] = 0;
    piVar2 = piVar1;
  }
  *unaff_EBX = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  return;
}

// ===== 0x401d40  FUN_00401d40  (37 байт)
void __fastcall FUN_00401d40(void *param_1)

{
  *(int *)((int)param_1 + 8) = *(int *)((int)param_1 + 8) + -1;
  if ((*(int *)((int)param_1 + 8) == 0) && (param_1 != (void *)0x0)) {
    FUN_004128c0();
    _free(param_1);
  }
  return;
}

// ===== 0x401d90  FUN_00401d90  (32 байт)
void * __thiscall FUN_00401d90(void *this,byte param_1)

{
  FUN_00401db0();
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x401db0  FUN_00401db0  (7 байт)
void FUN_00401db0(void)

{
  undefined4 *in_EAX;
  
  FUN_004014e0(in_EAX);
  return;
}

// ===== 0x401dc0  FUN_00401dc0  (26 байт)
void FUN_00401dc0(void)

{
  undefined4 *puVar1;
  int in_EAX;
  int *unaff_ESI;
  
  puVar1 = *(undefined4 **)(in_EAX + 8);
  *unaff_ESI = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)(0);
  }
  return;
}

// ===== 0x401de0  FUN_00401de0  (103 байт)
undefined4 * FUN_00401de0(undefined4 *param_1,undefined4 *param_2)

{
  
  *param_1 = &PTR_LAB_004e7ed0;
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

// ===== 0x401e50  Menu::onQuitRequest  (277 байт)  [high: src/app/App_menu_userdata.cpp:874 — Флаг запроса +4 выбирает 0x4017e0 либо диалог STR_reallyquit через +0x58]
/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined4 Menu::onQuitRequest(int param_1)

{
  int **ppiVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int iStack_38;
  undefined4 uStack_34;
  int **ppiStack_30;
  int *piStack_20;
  int *local_1c;
  int *local_18;
  int *piStack_14;
  
  if (*(char *)(param_1 + 4) == '\0') {
    ppiStack_30 = (int **)0x401f4f;
    uVar3 = Menu::requestQuitIfAttached();
  }
  else {
    ppiStack_30 = (int **)0x401e8e;
    puVar2 = (undefined4 *)FUN_00401dc0();
    ppiStack_30 = &local_18;
    uStack_34 = 0x401e9f;
    (**(code **)(*(int *)*puVar2 + 0x44))();
    if (piStack_20 != (int *)0x0) {
      uStack_34 = 0x401eb1;
      (**(code **)(*piStack_20 + 4))();
    }
    uStack_34 = STR_reallyquit;
    local_18 = &iStack_38;
    iStack_38 = STR_string;
    (**(code **)(*local_1c + 0xc))();
    ppiVar1 = ppiStack_30;
    piStack_14._0_1_ = 5;
    puVar2 = (undefined4 *)FUN_00401dc0();
    piStack_14 = (int *)CONCAT31(piStack_14._1_3_,7);
    uVar3 = (**(code **)(*(int *)*puVar2 + 0x58))();
    local_4._0_1_ = 4;
    if (piStack_14 != (int *)0x0) {
      ppiStack_30 = (int **)0x401f21;
      uVar3 = (**(code **)(*piStack_14 + 4))();
    }
    local_4._0_1_ = 3;
    if (&stack0x00000000 != (undefined1 *)0x48) {
      ppiStack_30 = (int **)0x401f33;
      uVar3 = (*(code *)ppiVar1[1])();
    }
    if (local_18 != (int *)0x0) {
      ppiStack_30 = (int **)0x401f48;
      uVar3 = (**(code **)(*local_18 + 4))();
    }
  }
  return CONCAT31((int3)((uint)uVar3 >> 8),1);
}

// ===== 0x401f70  Menu::onConfirmationResult  (364 байт)  [high: src/app/App_menu_userdata.cpp:932 — Разбирает поля +4 и +8; при ответе 2 направляет ID 2 к 0x4017e0 и ID 8 к userdata.ngh с флагом 1]
/* [B84/PE] Отправитель G:1000cf39/1000cf5a: UTF-16 yes → EBP=2,
   no → EBP=3. 1000d03c..1000d069: msg[4]=dialog[6ch], msg[8]=EBP,
   добавление в очередь. Vft 100a3e74+8 → 1000cb60 → v(sink,e4h,msg)
   → EXE 004e8ca0+e4h = 401f70. Ветви switch 4020dc индексируются
   id-2, а не id. Только ответ 2 выполняет действие:
   2 → quit; 5 → 401990 (выбор); 6 → 40fe80 (при suspended вызвать 406800,
   затем 40fe70 ставит pending=5); 8 → UserData+30h; 9 → 401a90
   (GUI+34h, затем GUI+10h(mode 1,null), не 401ac0 с выбором музыки).
   Это отправитель yes/no; другие диалоги могут использовать тот же тип.
*/
undefined4 Menu::onConfirmationResult(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int *local_18;
  int *local_14;
  int *local_10;
  
  iVar1 = *(int *)(param_1 + 4) + -2;
  switch(iVar1) {
  case 0:
    if (*(int *)(param_1 + 8) == 2) {
      uVar3 = Menu::requestQuitIfAttached();
      return CONCAT31((int3)((uint)uVar3 >> 8),1);
    }
    break;
  case 1:
  case 2:
  case 5:
    break;
  case 3:
    if (*(int *)(param_1 + 8) == 2) {
      uVar3 = Menu::showEpisodePicker();
      return CONCAT31((int3)((uint)uVar3 >> 8),1);
    }
    break;
  case 4:
    if (*(int *)(param_1 + 8) == 2) {
      FUN_004010d0();
      local_4._0_1_ = 1;
      iVar1 = FUN_0040fe80();
      if (local_14 != (int *)0x0) {
        uVar3 = (**(code **)(*local_14 + 4))();
        return CONCAT31((int3)((uint)uVar3 >> 8),1);
      }
    }
    break;
  case 6:
    if (*(int *)(param_1 + 8) == 2) {
      FUN_004010d0();
      local_4._0_1_ = 2;
      puVar2 = (undefined4 *)App::retainUserData();
      local_4._0_1_ = 3;
      iVar1 = (**(code **)(*(int *)*puVar2 + 0x30))("userdata.ngh",1);
      local_4._0_1_ = 2;
      if (local_18 != (int *)0x0) {
        iVar1 = (**(code **)(*local_18 + 4))();
      }
      if (local_10 != (int *)0x0) {
        uVar3 = (**(code **)(*local_10 + 4))();
        return CONCAT31((int3)((uint)uVar3 >> 8),1);
      }
    }
    break;
  case 7:
    if (*(int *)(param_1 + 8) == 2) {
      iVar1 = FUN_00401a90();
    }
    break;
  default:
    goto switchD_00401fa4_default;
  }
switchD_00401fa4_default:
  return CONCAT31((int3)((uint)iVar1 >> 8),1);
}

// ===== 0x402100  Menu::onExitLevelRequest  (277 байт)  [high: src/app/App_menu_userdata.cpp:1001 — Выбирает 0x401990 либо диалог STR_mm_exitlevel через +0x58 по флагу +4]
/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined4 Menu::onExitLevelRequest(int param_1)

{
  int **ppiVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int iStack_38;
  undefined4 uStack_34;
  int **ppiStack_30;
  int *piStack_20;
  int *local_1c;
  int *local_18;
  int *piStack_14;
  
  if (*(char *)(param_1 + 4) == '\0') {
    ppiStack_30 = (int **)0x4021ff;
    uVar3 = Menu::showEpisodePicker();
  }
  else {
    ppiStack_30 = (int **)0x40213e;
    puVar2 = (undefined4 *)FUN_00401dc0();
    ppiStack_30 = &local_18;
    uStack_34 = 0x40214f;
    (**(code **)(*(int *)*puVar2 + 0x44))();
    if (piStack_20 != (int *)0x0) {
      uStack_34 = 0x402161;
      (**(code **)(*piStack_20 + 4))();
    }
    uStack_34 = STR_mm_exitlevel;
    local_18 = &iStack_38;
    iStack_38 = STR_string;
    (**(code **)(*local_1c + 0xc))();
    ppiVar1 = ppiStack_30;
    piStack_14._0_1_ = 5;
    puVar2 = (undefined4 *)FUN_00401dc0();
    piStack_14 = (int *)CONCAT31(piStack_14._1_3_,7);
    uVar3 = (**(code **)(*(int *)*puVar2 + 0x58))();
    local_4._0_1_ = 4;
    if (piStack_14 != (int *)0x0) {
      ppiStack_30 = (int **)0x4021d1;
      uVar3 = (**(code **)(*piStack_14 + 4))();
    }
    local_4._0_1_ = 3;
    if (&stack0x00000000 != (undefined1 *)0x48) {
      ppiStack_30 = (int **)0x4021e3;
      uVar3 = (*(code *)ppiVar1[1])();
    }
    if (local_18 != (int *)0x0) {
      ppiStack_30 = (int **)0x4021f8;
      uVar3 = (**(code **)(*local_18 + 4))();
    }
  }
  return CONCAT31((int3)((uint)uVar3 >> 8),1);
}

// ===== 0x402220  Menu::promptExitLevel  (255 байт)  [high: src/app/App_menu_userdata.cpp:1059 — Диалог +0x58 с STR_mm_exitlevel без прямой ветки 0x402100]
/* WARNING: Heritage AFTER dead removal. Example location: s0xffffffdc : 0x004022ef */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined4 Menu::promptExitLevel(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  void *unaff_ESI;
  undefined4 uStack_38;
  int *piStack_34;
  undefined1 **ppuStack_30;
  int in_stack_ffffffdc;
  int *piStack_20;
  int *local_1c;
  undefined1 *local_18;
  undefined1 uStack_14;
  
  ppuStack_30 = (undefined1 **)0x40224f;
  puVar1 = (undefined4 *)FUN_00401dc0();
  ppuStack_30 = &local_18;
  piStack_34 = (int *)0x402260;
  (**(code **)(*(int *)*puVar1 + 0x44))();
  if (piStack_20 != (int *)0x0) {
    piStack_34 = (int *)0x402272;
    (**(code **)(*piStack_20 + 4))();
  }
  piStack_34 = STR_mm_exitlevel;
  local_18 = (undefined1 *)&uStack_38;
  uStack_38 = STR_string;
  (**(code **)(*local_1c + 0xc))();
  uStack_14 = 5;
  puVar1 = (undefined4 *)FUN_00401dc0();
  uStack_14 = 7;
  uVar2 = (**(code **)(*(int *)*puVar1 + 0x58))();
  if (ppuStack_30 != (undefined1 **)0x0) {
    uVar2 = (**(code **)(*ppuStack_30 + 4))();
  }
  if (&stack0x00000000 != &DAT_000024) {
    uVar2 = (**(code **)(in_stack_ffffffdc + 4))();
  }
  if (piStack_34 != (int *)0x0) {
    uVar2 = (**(code **)(*piStack_34 + 4))();
  }
  return CONCAT31((int3)((uint)uVar2 >> 8),1);
}

// ===== 0x402320  FUN_00402320  (83 байт)
undefined4 __fastcall FUN_00402320(int *param_1)

{
  undefined4 uVar1;
  
  FUN_004010d0();
  uVar1 = FUN_0040fe70();
  if (param_1 != (int *)0x0) {
    uVar1 = (**(code **)(*param_1 + 4))();
  }
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x402380  Menu::promptRestartLevel  (255 байт)  [high: src/app/App_menu_userdata.cpp:1121 — Извлекает STR_mm_restartlevel через STR_string и вызывает слот диалога +0x58]
/* WARNING: Heritage AFTER dead removal. Example location: s0xffffffdc : 0x0040244f */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined4 Menu::promptRestartLevel(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  void *unaff_ESI;
  undefined4 uStack_38;
  int *piStack_34;
  undefined1 **ppuStack_30;
  int in_stack_ffffffdc;
  int *piStack_20;
  int *local_1c;
  undefined1 *local_18;
  undefined1 uStack_14;
  
  ppuStack_30 = (undefined1 **)0x4023af;
  puVar1 = (undefined4 *)FUN_00401dc0();
  ppuStack_30 = &local_18;
  piStack_34 = (int *)0x4023c0;
  (**(code **)(*(int *)*puVar1 + 0x44))();
  if (piStack_20 != (int *)0x0) {
    piStack_34 = (int *)0x4023d2;
    (**(code **)(*piStack_20 + 4))();
  }
  piStack_34 = STR_mm_restartlevel;
  local_18 = (undefined1 *)&uStack_38;
  uStack_38 = STR_string;
  (**(code **)(*local_1c + 0xc))();
  uStack_14 = 5;
  puVar1 = (undefined4 *)FUN_00401dc0();
  uStack_14 = 7;
  uVar2 = (**(code **)(*(int *)*puVar1 + 0x58))();
  if (ppuStack_30 != (undefined1 **)0x0) {
    uVar2 = (**(code **)(*ppuStack_30 + 4))();
  }
  if (&stack0x00000000 != &DAT_000024) {
    uVar2 = (**(code **)(in_stack_ffffffdc + 4))();
  }
  if (piStack_34 != (int *)0x0) {
    uVar2 = (**(code **)(*piStack_34 + 4))();
  }
  return CONCAT31((int3)((uint)uVar2 >> 8),1);
}

// ===== 0x402590  Menu::applyOptions  (217 байт)  [high: src/app/App_menu_userdata.cpp:1169 — Перенос полей UI в структуру 0x401110; +8/+0xc/+0x19/+0x2d совпадают с атрибутами 0x40a920]
undefined4 Menu::applyOptions(int param_1)

{
  undefined4 uVar1;
  int *local_14;
  int *local_10;
  
  FUN_004010d0();
  local_4._0_1_ = 1;
  App::retainOptions();
  local_4._0_1_ = 3;
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  local_10[10] = *(int *)(param_1 + 0x34);
  *(undefined1 *)(local_10 + 1) = *(undefined1 *)(param_1 + 0x3b);
  *(undefined1 *)((int)local_10 + 0x2d) = *(undefined1 *)(param_1 + 0x27);
  *(undefined1 *)((int)local_10 + 0x12) = *(undefined1 *)(param_1 + 0x1b);
  local_10[9] = *(int *)(param_1 + 0x2c);
  *(undefined1 *)((int)local_10 + 0x19) = *(undefined1 *)(param_1 + 0x25);
  *(undefined1 *)((int)local_10 + 0x2e) = *(undefined1 *)(param_1 + 0x39);
  local_10[2] = *(int *)(param_1 + 8);
  *(undefined1 *)(local_10 + 4) = *(undefined1 *)(param_1 + 0xd);
  local_10[3] = *(int *)(param_1 + 0x14);
  *(undefined1 *)((int)local_10 + 0x11) = *(undefined1 *)(param_1 + 0x19);
  local_10[5] = *(int *)(param_1 + 0x20);
  *(undefined1 *)((int)local_10 + 5) = *(undefined1 *)(param_1 + 0x3d);
  FUN_00401960();
  uVar1 = (**(code **)(*local_10 + 4))();
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x402670  Menu::previewAudioOptions  (281 байт)  [medium: src/app/App_menu_userdata.cpp:1202 — Вызывает 0x40f030 и 0x40f070; флаг +7 обнуляет музыку и +8 разрешает воспроизведение]
undefined4 Menu::previewAudioOptions(int param_1)

{
  undefined4 uVar1;
  undefined3 uVar3;
  undefined4 *puVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  byte bVar4;
  int *local_14;
  int *piStack_10;
  
  FUN_004010d0();
  local_4._0_1_ = 1;
  App::applyMasterVolume();
  local_4._0_1_ = 0;
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  if (*(char *)(param_1 + 7) == '\0') {
    bVar4 = *(byte *)(param_1 + 6);
  }
  else {
    bVar4 = 0;
  }
  FUN_004010d0();
  local_4._0_1_ = 2;
  uVar1 = App::applyMusicVolume(bVar4);
  local_4._0_1_ = 0;
  if (local_14 != (int *)0x0) {
    uVar1 = (**(code **)(*local_14 + 4))();
  }
  uVar3 = (undefined3)((uint)uVar1 >> 8);
  if (*(char *)(param_1 + 8) != '\0') {
    FUN_004010d0();
    local_4._0_1_ = 3;
    puVar2 = (undefined4 *)App::retainSfxEngine();
    local_4._0_1_ = 4;
    (**(code **)(*(int *)*puVar2 + 0x2c))(*(undefined4 *)(param_1 + 0xc),0x3f800000,0x3f000000);
    local_4._0_1_ = 3;
    uVar3 = extraout_var;
    if (local_14 != (int *)0x0) {
      (**(code **)(*local_14 + 4))();
      uVar3 = extraout_var_00;
    }
    if (piStack_10 != (int *)0x0) {
      (**(code **)(*piStack_10 + 4))();
      uVar3 = extraout_var_01;
    }
  }
  return CONCAT31(uVar3,1);
}

// ===== 0x402790  FUN_00402790  (250 байт)
undefined4 FUN_00402790(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  int *local_1c;
  int *local_18;
  int *local_14;
  int *piStack_10;
  
  FUN_004010d0();
  local_4._0_1_ = 1;
  iVar1 = App::retainSfxEngine();
  local_4._0_1_ = 3;
  if (local_1c != (int *)0x0) {
    iVar1 = (**(code **)(*local_1c + 4))();
  }
  if (local_18 == (int *)0x0) goto LAB_00402863;
  iVar3 = 0;
  if (*(int *)(param_1 + 4) == 0) {
    iVar3 = 0;
    puVar2 = (undefined4 *)FUN_00404d40(&piStack_10);
    (**(code **)(*(int *)*puVar2 + 0x34))(0);
    local_14 = piStack_10;
LAB_00402840:
    local_4._0_1_ = 3;
    if (local_14 != (int *)0x0) {
      (**(code **)(*local_14 + 4))();
    }
  }
  else if (*(int *)(param_1 + 4) == 1) {
    iVar3 = 1;
    puVar2 = (undefined4 *)FUN_00404d40(&local_14);
    (**(code **)(*(int *)*puVar2 + 0x34))(1);
    goto LAB_00402840;
  }
  iVar1 = (**(code **)(*local_18 + 8))();
  if (iVar3 != iVar1) {
    iVar1 = (**(code **)(*local_18 + 0xc))(iVar3);
  }
LAB_00402863:
  if (local_18 != (int *)0x0) {
    iVar1 = (**(code **)(*local_18 + 4))();
  }
  return CONCAT31((int3)((uint)iVar1 >> 8),1);
}

// ===== 0x402890  Menu::applyColoredCursors  (195 байт)  [high: src/app/App_menu_userdata.cpp:1306 — Обновляет GameOptions +0x2d; вызовы 0x405cc0 и 0x404da0 перед выбором arrow]
/* WARNING: Removing unreachable block (ram,0x0040293b) */

undefined4 __thiscall Menu::applyColoredCursors(void *this,int param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int *local_14;
  int *local_10;
  
  FUN_004010d0();
  piVar1 = (int *)App::retainOptions();
  *(undefined1 *)(*piVar1 + 0x2d) = *(undefined1 *)(param_1 + 4);
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  Input::unloadCursorSet(*(int *)((int)this + 4));
  Input::loadCursorSet(*(int **)((int)this + 4));
  puVar2 = (undefined4 *)FUN_00401dc0();
  uVar3 = (**(code **)(*(int *)*puVar2 + 0x1c))(L"arrow");
  return CONCAT31((int3)((uint)uVar3 >> 8),1);
}

// ===== 0x402960  Menu::applyAutoscroll  (132 байт)  [high: src/app/App_menu_userdata.cpp:1334 — Копирует байт +4 в GameOptions +4 через 0x401110; 0x40a920 сохраняет его как autoscroll]
undefined4 Menu::applyAutoscroll(int param_1)

{
  int *piVar1;
  int iVar2;
  int *in_stack_ffffffec;
  int *local_10;
  
  FUN_004010d0();
  piVar1 = (int *)App::retainOptions();
  iVar2 = *piVar1;
  *(undefined1 *)(iVar2 + 4) = *(undefined1 *)(param_1 + 4);
  if (in_stack_ffffffec != (int *)0x0) {
    iVar2 = (**(code **)(*in_stack_ffffffec + 4))();
  }
  if (local_10 != (int *)0x0) {
    iVar2 = (**(code **)(*local_10 + 4))(0);
  }
  return CONCAT31((int3)((uint)iVar2 >> 8),1);
}

// ===== 0x4029f0  Menu::onSaveOptions  (93 байт)  [high: src/app/App_menu_userdata.cpp:1356 — Цепочка 0x40f0a0 → 0x40a920 завершает запись gameoptions.xml]
undefined4 __fastcall Menu::onSaveOptions(int *param_1)

{
  undefined4 uVar1;
  
  FUN_004010d0();
  local_4._0_1_ = 1;
  uVar1 = App::saveOptions();
  if (param_1 != (int *)0x0) {
    uVar1 = (**(code **)(*param_1 + 4))();
  }
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x402a50  Menu::promptResetUserData  (255 байт)  [high: src/app/App_menu_userdata.cpp:1371 — Извлекает STR_mm_resetuserdata и вызывает слот диалога +0x58; запись не выполняет]
/* WARNING: Heritage AFTER dead removal. Example location: s0xffffffdc : 0x00402b1f */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined4 Menu::promptResetUserData(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  void *unaff_ESI;
  undefined4 uStack_38;
  int *piStack_34;
  undefined1 **ppuStack_30;
  int in_stack_ffffffdc;
  int *piStack_20;
  int *local_1c;
  undefined1 *local_18;
  undefined1 uStack_14;
  
  ppuStack_30 = (undefined1 **)0x402a7f;
  puVar1 = (undefined4 *)FUN_00401dc0();
  ppuStack_30 = &local_18;
  piStack_34 = (int *)0x402a90;
  (**(code **)(*(int *)*puVar1 + 0x44))();
  if (piStack_20 != (int *)0x0) {
    piStack_34 = (int *)0x402aa2;
    (**(code **)(*piStack_20 + 4))();
  }
  piStack_34 = STR_mm_resetuserdata;
  local_18 = (undefined1 *)&uStack_38;
  uStack_38 = STR_string;
  (**(code **)(*local_1c + 0xc))();
  uStack_14 = 5;
  puVar1 = (undefined4 *)FUN_00401dc0();
  uStack_14 = 7;
  uVar2 = (**(code **)(*(int *)*puVar1 + 0x58))();
  if (ppuStack_30 != (undefined1 **)0x0) {
    uVar2 = (**(code **)(*ppuStack_30 + 4))();
  }
  if (&stack0x00000000 != &DAT_000024) {
    uVar2 = (**(code **)(in_stack_ffffffdc + 4))();
  }
  if (piStack_34 != (int *)0x0) {
    uVar2 = (**(code **)(*piStack_34 + 4))();
  }
  return CONCAT31((int3)((uint)uVar2 >> 8),1);
}

// ===== 0x402bd0  FUN_00402bd0  (85 байт)
undefined4 __thiscall FUN_00402bd0(void *this,int param_1)

{
  undefined4 uVar1;
  
  FUN_004019a0();
  uVar1 = FUN_004017f0(*(void **)((int)this + 4),*(undefined4 **)(param_1 + 4));
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x402c80  MenuMessageSink::onSplashAdvance  (63 байта)  [high: vtable 0x4e8ca0 +0x10; пропуск Ghidra]
// Оригинал: ECX=receiver, одно неиспользуемое слово на стеке (ret 4).
// ASM 0x402c96: ESI=receiver+4; EDX=1; 0x402ca6 → FUN_00401ac0.
// AL=true; исключения и служебные операции SEH опущены.
bool __thiscall MenuMessageSink::onSplashAdvance(void *receiver, unsigned /*nativeWord*/)
{
    void *menu = *reinterpret_cast<void **>(reinterpret_cast<char *>(receiver) + 4);
    Menu::setGuiModeAndRequestTitle(/* ESI */ menu, /* EDX */ 1);
    return true;
}

// ===== 0x402cc0  FrameTimer::initialize  (99 байт)  [high: src/app/App_menu_userdata.cpp:1430 — Вызывается с 60 из 0x40eb00; QueryPerformanceFrequency с запасным 1000 и окно 0.5 с; начало из 0x402da0]
void FrameTimer::initialize(int param_1)

{
  undefined4 *in_EAX;
  BOOL BVar1;
  float10 fVar2;
  LARGE_INTEGER local_8;
  
  in_EAX[1] = (float)param_1;
  QueryPerformanceFrequency(&local_8);
  *(double *)(in_EAX + 6) = (double)(longlong)local_8;
  in_EAX[8] = 0;
  in_EAX[9] = 0;
  *in_EAX = 0;
  in_EAX[0xe] = 0;
  in_EAX[0xf] = 0x3f000000;
  in_EAX[0x10] = 0;
  BVar1 = QueryPerformanceFrequency((LARGE_INTEGER *)(in_EAX + 0xc));
  if (BVar1 == 0) {
    (((LARGE_INTEGER *)(in_EAX + 0xc))->s).LowPart = 1000;
    in_EAX[0xd] = 0;
  }
  in_EAX[0xb] = 0;
  fVar2 = FrameTimer::elapsedSeconds();
  in_EAX[0xb] = (float)fVar2;
  return;
}

// ===== 0x402d30  FrameTimer::sampleFps  (101 байт)  [high: src/app/App_menu_userdata.cpp:1459 — 0x410070 вызывает для +0x50; счётчик +0x40 делится на интервал 0x402da0 при превышении порога +0x3c]
void __fastcall FrameTimer::sampleFps(int param_1)

{
  float fVar1;
  float fVar2;
  int in_EAX;
  float10 fVar3;
  
  if (in_EAX != 0) {
    *(int *)(param_1 + 0x40) = *(int *)(param_1 + 0x40) + 1;
    fVar3 = FrameTimer::elapsedSeconds();
    fVar1 = (float)fVar3 - *(float *)(param_1 + 0x38);
    if (*(float *)(param_1 + 0x3c) < fVar1) {
      fVar2 = (float)*(int *)(param_1 + 0x40);
      if (*(int *)(param_1 + 0x40) < 0) {
        fVar2 = fVar2 + 4.2949673e+09;
      }
      *(float *)(param_1 + 0x38) = (float)fVar3;
      *(undefined4 *)(param_1 + 0x40) = 0;
      *(undefined1 *)(param_1 + 0x28) = 1;
      *(float *)(param_1 + 4) = fVar2 / fVar1;
    }
  }
  return;
}

// ===== 0x402da0  FrameTimer::elapsedSeconds  (82 байт)  [high: src/app/App_menu_userdata.cpp:1486 — QueryPerformanceCounter или timeGetTime делится на частоту +0x30; вычитается начало +0x2c]
float10 FrameTimer::elapsedSeconds(void)

{
  BOOL BVar1;
  int unaff_ESI;
  LARGE_INTEGER local_8;
  
  BVar1 = QueryPerformanceCounter(&local_8);
  if (BVar1 == 0) {
    local_8.s.LowPart = timeGetTime();
    local_8.s.HighPart = 0;
  }
  return (float10)((float)CONCAT44(local_8.s.HighPart,local_8.s.LowPart) /
                   (float)*(longlong *)(unaff_ESI + 0x30) - *(float *)(unaff_ESI + 0x2c));
}

// ===== 0x402e00  FUN_00402e00  (74 байт)
void __fastcall FUN_00402e00(char *param_1)

{
  char cVar1;
  int iVar2;
  undefined4 *in_EAX;
  
  *in_EAX = &PTR_LAB_004e7e04;
  in_EAX[1] = 0;
  in_EAX[2] = 0;
  in_EAX[3] = 0;
  in_EAX[4] = 0;
  if (param_1 != (char *)0x0) {
    iVar2 = 0x14 - (int)param_1;
    do {
      cVar1 = *param_1;
      param_1[(int)in_EAX + iVar2] = cVar1;
      param_1 = param_1 + 1;
    } while (cVar1 != '\0');
    *(undefined1 *)(in_EAX + 0x105) = 0;
    *(undefined1 *)(in_EAX + 0x85) = 0;
    return;
  }
  *(undefined1 *)(in_EAX + 5) = 0;
  *(undefined1 *)(in_EAX + 0x105) = 0;
  *(undefined1 *)(in_EAX + 0x85) = 0;
  return;
}

// ===== 0x402e59  FUN_00402e59  (96 байт)
void __fastcall FUN_00402e59(int param_1)

{
  char cVar1;
  char *in_EAX;
  int iVar2;
  int *unaff_EBX;
  bool in_ZF;
  
  if (in_ZF) {
    *(char *)(param_1 + 0x14) = (char)unaff_EBX;
  }
  else {
    iVar2 = (param_1 + 0x14) - (int)in_EAX;
    do {
      cVar1 = *in_EAX;
      in_EAX[iVar2] = cVar1;
      in_EAX = in_EAX + 1;
    } while (cVar1 != (char)unaff_EBX);
  }
  if (*(int **)(param_1 + 4) != unaff_EBX) {
    (**(code **)(**(int **)(param_1 + 4) + 4))();
  }
  *(int **)(param_1 + 4) = unaff_EBX;
  if (*(int **)(param_1 + 8) != unaff_EBX) {
    (**(code **)(**(int **)(param_1 + 8) + 4))();
  }
  *(int **)(param_1 + 8) = unaff_EBX;
  if (*(int **)(param_1 + 0xc) != unaff_EBX) {
    (**(code **)(**(int **)(param_1 + 0xc) + 4))();
  }
  *(int **)(param_1 + 0xc) = unaff_EBX;
  if (*(int **)(param_1 + 0x10) != unaff_EBX) {
    (**(code **)(**(int **)(param_1 + 0x10) + 4))();
  }
  *(int **)(param_1 + 0x10) = unaff_EBX;
  FUN_00402ed0(param_1);
  return;
}

// ===== 0x402ed0  FUN_00402ed0  (1235 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Removing unreachable block (ram,0x00403009) */

void FUN_00402ed0(int param_1)

{
  char cVar1;
  int *piVar2;
  char *pcVar3;
  uint uVar4;
  int *piVar5;
  int *piVar6;
  uint uVar7;
  char *pcVar8;
  char *pcVar9;
  undefined4 *puVar10;
  undefined4 *puVar11;
  uint unaff_retaddr;
  char local_228 [512];
  int *local_28;
  int *local_24;
  int *local_20;
  int *local_1c;
  uint local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_00497178;
  local_10 = ExceptionList;
  local_18 = DAT_512dfc ^ unaff_retaddr;
  local_14 = &stack0xfffffdcc;
  local_24 = (int *)0x0;
  local_28 = (int *)0x0;
  local_8._0_1_ = 2;
  local_8._1_3_ = 0;
  FUN_004042a0((int *)&local_20);
  local_8 = CONCAT31(local_8._1_3_,3);
  if (DAT_51c0e4 != (char *)0x0) {
    pcVar8 = (char *)(param_1 + 0x14);
    pcVar9 = local_228;
    do {
      cVar1 = *pcVar8;
      pcVar8 = pcVar8 + 1;
      *pcVar9 = cVar1;
      pcVar9 = pcVar9 + 1;
      pcVar3 = DAT_51c0e4;
    } while (cVar1 != '\0');
    do {
      cVar1 = *pcVar3;
      pcVar3 = pcVar3 + 1;
    } while (cVar1 != '\0');
    uVar4 = (int)pcVar3 - (int)DAT_51c0e4;
    pcVar9 = &stack0xfffffdd7;
    do {
      pcVar8 = pcVar9 + 1;
      pcVar9 = pcVar9 + 1;
    } while (*pcVar8 != '\0');
    pcVar8 = DAT_51c0e4;
    for (uVar7 = uVar4 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
      *(undefined4 *)pcVar9 = *(undefined4 *)pcVar8;
      pcVar8 = pcVar8 + 4;
      pcVar9 = pcVar9 + 4;
    }
    for (uVar4 = uVar4 & 3; pcVar3 = PTR_s_gfxdata_bnd_00513cc8, uVar4 != 0; uVar4 = uVar4 - 1) {
      *pcVar9 = *pcVar8;
      pcVar8 = pcVar8 + 1;
      pcVar9 = pcVar9 + 1;
    }
    do {
      cVar1 = *pcVar3;
      pcVar3 = pcVar3 + 1;
    } while (cVar1 != '\0');
    uVar4 = (int)pcVar3 - (int)PTR_s_gfxdata_bnd_00513cc8;
    puVar11 = (undefined4 *)&stack0xfffffdd7;
    do {
      pcVar9 = (char *)((int)puVar11 + 1);
      puVar11 = (undefined4 *)((int)puVar11 + 1);
    } while (*pcVar9 != '\0');
    puVar10 = (undefined4 *)PTR_s_gfxdata_bnd_00513cc8;
    for (uVar7 = uVar4 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
      *puVar11 = *puVar10;
      puVar10 = puVar10 + 1;
      puVar11 = puVar11 + 1;
    }
    for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
      *(undefined1 *)puVar11 = *(undefined1 *)puVar10;
      puVar10 = (undefined4 *)((int)puVar10 + 1);
      puVar11 = (undefined4 *)((int)puVar11 + 1);
    }
    piVar5 = (int *)FUN_00416550(&local_1c,local_228);
    local_8 = CONCAT31(local_8._1_3_,4);
    if ((undefined4 *)*piVar5 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar5)();
    }
    if (local_24 != (int *)0x0) {
      (**(code **)(*local_24 + 4))();
    }
    piVar5 = (int *)*piVar5;
    local_8._0_1_ = 3;
    local_24 = piVar5;
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
    local_1c = (int *)&stack0xfffffdc0;
    piVar5 = FUN_00416070(&local_1c,piVar5,1,0);
    local_8._0_1_ = 5;
    if ((undefined4 *)*piVar5 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar5)();
    }
    piVar5 = (int *)*piVar5;
    local_8 = CONCAT31(local_8._1_3_,3);
    local_28 = piVar5;
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
    local_1c = (int *)&stack0xfffffdc8;
    piVar6 = (int *)&stack0xfffffdc8;
    if (piVar5 != (int *)0x0) {
      (**(code **)*piVar5)();
      piVar6 = local_1c;
    }
    local_1c = piVar6;
    FUN_00404240(piVar5);
  }
  pcVar8 = (char *)(param_1 + 0x14);
  pcVar9 = local_228;
  do {
    cVar1 = *pcVar8;
    pcVar8 = pcVar8 + 1;
    *pcVar9 = cVar1;
    pcVar9 = pcVar9 + 1;
    pcVar3 = PTR_s_gfxdata_bnd_00513cc8;
  } while (cVar1 != '\0');
  do {
    cVar1 = *pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (cVar1 != '\0');
  uVar4 = (int)pcVar3 - (int)PTR_s_gfxdata_bnd_00513cc8;
  puVar11 = (undefined4 *)&stack0xfffffdd7;
  do {
    pcVar9 = (char *)((int)puVar11 + 1);
    puVar11 = (undefined4 *)((int)puVar11 + 1);
  } while (*pcVar9 != '\0');
  puVar10 = (undefined4 *)PTR_s_gfxdata_bnd_00513cc8;
  for (uVar7 = uVar4 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
    *puVar11 = *puVar10;
    puVar10 = puVar10 + 1;
    puVar11 = puVar11 + 1;
  }
  for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
    *(undefined1 *)puVar11 = *(undefined1 *)puVar10;
    puVar10 = (undefined4 *)((int)puVar10 + 1);
    puVar11 = (undefined4 *)((int)puVar11 + 1);
  }
  piVar5 = (int *)FUN_00416550(&local_1c,local_228);
  local_8 = CONCAT31(local_8._1_3_,6);
  if ((undefined4 *)*piVar5 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar5)();
  }
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  piVar5 = (int *)*piVar5;
  local_8._0_1_ = 3;
  local_24 = piVar5;
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  local_1c = (int *)&stack0xfffffdc0;
  piVar6 = FUN_00416070(&local_1c,piVar5,1,0);
  local_8 = CONCAT31(local_8._1_3_,7);
  if ((undefined4 *)*piVar6 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar6)();
  }
  if (local_28 != (int *)0x0) {
    (**(code **)(*local_28 + 4))();
  }
  piVar6 = (int *)*piVar6;
  local_8 = CONCAT31(local_8._1_3_,3);
  local_28 = piVar6;
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  local_1c = (int *)&stack0xfffffdc8;
  piVar2 = (int *)&stack0xfffffdc8;
  if (piVar6 != (int *)0x0) {
    (**(code **)*piVar6)();
    piVar2 = local_1c;
  }
  local_1c = piVar2;
  FUN_00404240(piVar6);
  if (local_20 != (int *)0x0) {
    (**(code **)*local_20)();
  }
  if (*(int **)(param_1 + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0xc) + 4))();
  }
  *(int **)(param_1 + 0xc) = local_20;
  pcVar9 = (char *)(param_1 + 0x14);
  pcVar8 = local_228;
  do {
    cVar1 = *pcVar9;
    pcVar9 = pcVar9 + 1;
    *pcVar8 = cVar1;
    pcVar8 = pcVar8 + 1;
    pcVar3 = PTR_s_sfxdata_bnd_00513ccc;
  } while (cVar1 != '\0');
  do {
    cVar1 = *pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (cVar1 != '\0');
  uVar4 = (int)pcVar3 - (int)PTR_s_sfxdata_bnd_00513ccc;
  puVar11 = (undefined4 *)&stack0xfffffdd7;
  do {
    pcVar9 = (char *)((int)puVar11 + 1);
    puVar11 = (undefined4 *)((int)puVar11 + 1);
  } while (*pcVar9 != '\0');
  puVar10 = (undefined4 *)PTR_s_sfxdata_bnd_00513ccc;
  for (uVar7 = uVar4 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
    *puVar11 = *puVar10;
    puVar10 = puVar10 + 1;
    puVar11 = puVar11 + 1;
  }
  for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
    *(undefined1 *)puVar11 = *(undefined1 *)puVar10;
    puVar10 = (undefined4 *)((int)puVar10 + 1);
    puVar11 = (undefined4 *)((int)puVar11 + 1);
  }
  piVar6 = (int *)FUN_00416550(&local_1c,local_228);
  local_8 = CONCAT31(local_8._1_3_,8);
  if ((undefined4 *)*piVar6 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar6)();
  }
  if (piVar5 != (int *)0x0) {
    (**(code **)(*piVar5 + 4))();
  }
  piVar6 = (int *)*piVar6;
  local_8._0_1_ = 3;
  local_24 = piVar6;
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  local_1c = (int *)&stack0xfffffdc0;
  piVar5 = FUN_00416070(&local_1c,piVar6,1,0);
  local_8 = CONCAT31(local_8._1_3_,9);
  if ((undefined4 *)*piVar5 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar5)();
  }
  if (*(int **)(param_1 + 4) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 4) + 4))();
  }
  *(int *)(param_1 + 4) = *piVar5;
  local_8 = CONCAT31(local_8._1_3_,3);
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  if (*(undefined4 **)(param_1 + 4) != (undefined4 *)0x0) {
    (**(code **)**(undefined4 **)(param_1 + 4))();
  }
  if (*(int **)(param_1 + 8) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 8) + 4))();
  }
  *(undefined4 *)(param_1 + 8) = *(undefined4 *)(param_1 + 4);
  pcVar9 = (char *)(param_1 + 0x14);
  pcVar8 = local_228;
  do {
    cVar1 = *pcVar9;
    pcVar9 = pcVar9 + 1;
    *pcVar8 = cVar1;
    pcVar8 = pcVar8 + 1;
  } while (cVar1 != '\0');
  pcVar9 = PTR_s_gamedata_bnd_00513cd4;
  pcVar8 = DAT_51c0e4;
  if (DAT_51c0e4 != (char *)0x0) {
    do {
      cVar1 = *pcVar8;
      pcVar8 = pcVar8 + 1;
    } while (cVar1 != '\0');
    uVar4 = (int)pcVar8 - (int)DAT_51c0e4;
    pcVar8 = &stack0xfffffdd7;
    do {
      pcVar3 = pcVar8 + 1;
      pcVar8 = pcVar8 + 1;
    } while (*pcVar3 != '\0');
    pcVar3 = DAT_51c0e4;
    for (uVar7 = uVar4 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
      *(undefined4 *)pcVar8 = *(undefined4 *)pcVar3;
      pcVar3 = pcVar3 + 4;
      pcVar8 = pcVar8 + 4;
    }
    for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
      *pcVar8 = *pcVar3;
      pcVar3 = pcVar3 + 1;
      pcVar8 = pcVar8 + 1;
    }
  }
  do {
    cVar1 = *pcVar9;
    pcVar9 = pcVar9 + 1;
  } while (cVar1 != '\0');
  uVar4 = (int)pcVar9 - (int)PTR_s_gamedata_bnd_00513cd4;
  puVar11 = (undefined4 *)&stack0xfffffdd7;
  do {
    pcVar9 = (char *)((int)puVar11 + 1);
    puVar11 = (undefined4 *)((int)puVar11 + 1);
  } while (*pcVar9 != '\0');
  puVar10 = (undefined4 *)PTR_s_gamedata_bnd_00513cd4;
  for (uVar7 = uVar4 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
    *puVar11 = *puVar10;
    puVar10 = puVar10 + 1;
    puVar11 = puVar11 + 1;
  }
  for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
    *(undefined1 *)puVar11 = *(undefined1 *)puVar10;
    puVar10 = (undefined4 *)((int)puVar10 + 1);
    puVar11 = (undefined4 *)((int)puVar11 + 1);
  }
  piVar5 = (int *)FUN_00416550(&local_1c,local_228);
  local_8 = CONCAT31(local_8._1_3_,10);
  if ((undefined4 *)*piVar5 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar5)();
  }
  if (piVar6 != (int *)0x0) {
    (**(code **)(*piVar6 + 4))();
  }
  piVar5 = (int *)*piVar5;
  local_8._0_1_ = 3;
  local_24 = piVar5;
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  local_1c = (int *)&stack0xfffffdc0;
  piVar6 = FUN_00416070(&local_1c,piVar5,1,0);
  local_8 = CONCAT31(local_8._1_3_,0xb);
  if ((undefined4 *)*piVar6 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar6)();
  }
  if (*(int **)(param_1 + 0x10) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x10) + 4))();
  }
  *(int *)(param_1 + 0x10) = *piVar6;
  local_8._0_1_ = 3;
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  local_1c = (int *)0x0;
  local_8._0_1_ = 2;
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
  }
  local_20 = (int *)0x0;
  local_8._0_1_ = 1;
  if (local_28 != (int *)0x0) {
    (**(code **)(*local_28 + 4))();
  }
  local_8 = (uint)local_8._1_3_ << 8;
  if (piVar5 != (int *)0x0) {
    (**(code **)(*piVar5 + 4))();
  }
  return;
}

// ===== 0x4033a6  FUN_004033a6  (21 байт)
undefined4 Catch_004033a6(void)

{
  int unaff_EBP;
  
  FUN_00435270(unaff_EBP + -0x224);
  return 0x403388;
}

// ===== 0x4033bb  FUN_004033bb  (21 байт)
undefined4 Catch_004033bb(void)

{
  int unaff_EBP;
  
  FUN_004352d0(unaff_EBP + -0x224);
  return 0x403388;
}

// ===== 0x4033d0  UserPaths::initDocumentsDirectory  (332 байт)  [high: src/app/App_menu_userdata.cpp:1959 — 0x403dd0 → SHGetFolderPathA(0x8005) и два CreateDirectoryA для подпапок; буфер +0x214]
void UserPaths::initDocumentsDirectory(int param_1,char *param_2,char *param_3)

{
  char *pcVar1;
  char cVar2;
  int iVar3;
  LPCSTR pCVar4;
  char *pcVar5;
  uint uVar6;
  LPCSTR lpPathName;
  uint uVar7;
  undefined2 *puVar8;
  
  FUN_00402ed0(param_1);
  lpPathName = (LPCSTR)(param_1 + 0x214);
  iVar3 = SHGetFolderPathA(0,0x8005,0,0,lpPathName);
  if (iVar3 == 0) {
    pCVar4 = lpPathName;
    do {
      cVar2 = *pCVar4;
      pCVar4 = pCVar4 + 1;
    } while (cVar2 != '\0');
    iVar3 = (int)pCVar4 - (param_1 + 0x215);
    pcVar5 = param_2;
    if ((iVar3 != 0) && (*(char *)(iVar3 + 0x213 + param_1) != '\\')) {
      puVar8 = (undefined2 *)(param_1 + 0x213);
      do {
        pcVar1 = (char *)((int)puVar8 + 1);
        puVar8 = (undefined2 *)((int)puVar8 + 1);
      } while (*pcVar1 != '\0');
      *puVar8 = 0x5c;
    }
    do {
      cVar2 = *pcVar5;
      pcVar5 = pcVar5 + 1;
    } while (cVar2 != '\0');
    uVar6 = (int)pcVar5 - (int)param_2;
    pcVar5 = (char *)(param_1 + 0x213);
    do {
      pcVar1 = pcVar5 + 1;
      pcVar5 = pcVar5 + 1;
    } while (*pcVar1 != '\0');
    for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
      *(undefined4 *)pcVar5 = *(undefined4 *)param_2;
      param_2 = param_2 + 4;
      pcVar5 = pcVar5 + 4;
    }
    for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
      *pcVar5 = *param_2;
      param_2 = param_2 + 1;
      pcVar5 = pcVar5 + 1;
    }
    CreateDirectoryA(lpPathName,(LPSECURITY_ATTRIBUTES)0x0);
    pCVar4 = lpPathName;
    do {
      cVar2 = *pCVar4;
      pCVar4 = pCVar4 + 1;
    } while (cVar2 != '\0');
    iVar3 = (int)pCVar4 - (param_1 + 0x215);
    pcVar5 = param_3;
    if ((iVar3 != 0) && (*(char *)(iVar3 + 0x213 + param_1) != '\\')) {
      puVar8 = (undefined2 *)(param_1 + 0x213);
      do {
        pcVar1 = (char *)((int)puVar8 + 1);
        puVar8 = (undefined2 *)((int)puVar8 + 1);
      } while (*pcVar1 != '\0');
      *puVar8 = 0x5c;
    }
    do {
      cVar2 = *pcVar5;
      pcVar5 = pcVar5 + 1;
    } while (cVar2 != '\0');
    uVar6 = (int)pcVar5 - (int)param_3;
    pcVar5 = (char *)(param_1 + 0x213);
    do {
      pcVar1 = pcVar5 + 1;
      pcVar5 = pcVar5 + 1;
    } while (*pcVar1 != '\0');
    for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
      *(undefined4 *)pcVar5 = *(undefined4 *)param_3;
      param_3 = param_3 + 4;
      pcVar5 = pcVar5 + 4;
    }
    for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
      *pcVar5 = *param_3;
      param_3 = param_3 + 1;
      pcVar5 = pcVar5 + 1;
    }
    CreateDirectoryA(lpPathName,(LPSECURITY_ATTRIBUTES)0x0);
    do {
      cVar2 = *lpPathName;
      lpPathName = lpPathName + 1;
    } while (cVar2 != '\0');
    iVar3 = (int)lpPathName - (param_1 + 0x215);
    if ((iVar3 != 0) && (*(char *)(iVar3 + 0x213 + param_1) != '\\')) {
      puVar8 = (undefined2 *)(param_1 + 0x213);
      do {
        pcVar5 = (char *)((int)puVar8 + 1);
        puVar8 = (undefined2 *)((int)puVar8 + 1);
      } while (*pcVar5 != '\0');
      *puVar8 = 0x5c;
      return;
    }
  }
  else {
    FUN_00435450("Application Data");
  }
  return;
}

// ===== 0x403520  FUN_00403520  (308 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

int * __fastcall
FUN_00403520(undefined4 param_1,char *param_2,undefined4 param_3,undefined4 param_4,int *param_5)

{
  int iVar1;
  char *pcVar2;
  int *piVar3;
  char cVar4;
  int *unaff_ESI;
  int *unaff_retaddr;
  int *local_21c;
  undefined4 local_218;
  undefined4 local_214;
  char local_210 [508];
  void *pvStack_14;
  uint local_10;
  
  local_10 = DAT_512dfc ^ (uint)unaff_retaddr;
  local_218 = 0;
  pcVar2 = param_2;
  do {
    cVar4 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar4 != '\0');
  pcVar2 = pcVar2 + (1 - (int)(param_2 + 1));
  if (pcVar2 != (char *)0x0) {
    iVar1 = -(int)param_2;
    do {
      cVar4 = *param_2;
      if (cVar4 == '\\') {
        cVar4 = '/';
      }
      param_2[(int)(local_210 + iVar1)] = cVar4;
      param_2 = param_2 + 1;
      pcVar2 = pcVar2 + -1;
    } while (pcVar2 != (char *)0x0);
  }
  local_214 = 0;
  piVar3 = (int *)(**(code **)(*param_5 + 8))(&local_21c,local_210);
  pvStack_c._0_1_ = 3;
  if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar3)();
  }
  piVar3 = (int *)*piVar3;
  local_21c = piVar3;
  if (unaff_ESI != (int *)0x0) {
    (**(code **)(*unaff_ESI + 4))();
  }
  if (piVar3 == (int *)0x0) {
    FUN_00435270(&local_218);
  }
  *unaff_retaddr = (int)piVar3;
  if (piVar3 != (int *)0x0) {
    (**(code **)*piVar3)();
  }
  if (piVar3 != (int *)0x0) {
    (**(code **)(*piVar3 + 4))();
  }
  return unaff_retaddr;
}

// ===== 0x403660  FUN_00403660  (312 байт)
void FUN_00403660(int *param_1,int *param_2,int *param_3,int *param_4)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  uint uVar6;
  uint uVar7;
  uint unaff_retaddr;
  char local_21c [512];
  uint local_1c;
  uint local_18;
  undefined1 *local_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  uint local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00495d66;
  pvStack_10 = ExceptionList;
  local_18 = DAT_512dfc ^ unaff_retaddr;
  local_1c = 0;
  piVar4 = param_1 + 5;
  local_14 = &stack0xfffffdd8;
  iVar3 = -(int)piVar4;
  do {
    iVar2 = *piVar4;
    (local_21c + iVar3)[(int)piVar4] = (char)iVar2;
    piVar4 = (int *)((int)piVar4 + 1);
    piVar5 = param_3;
  } while ((char)iVar2 != '\0');
  do {
    iVar3 = *piVar5;
    piVar5 = (int *)((int)piVar5 + 1);
  } while ((char)iVar3 != '\0');
  uVar6 = (int)piVar5 - (int)param_3;
  piVar4 = (int *)&stack0xfffffde3;
  do {
    pcVar1 = (char *)((int)piVar4 + 1);
    piVar4 = (int *)((int)piVar4 + 1);
  } while (*pcVar1 != '\0');
  piVar5 = param_3;
  for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
    *piVar4 = *piVar5;
    piVar5 = piVar5 + 1;
    piVar4 = piVar4 + 1;
  }
  for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
    *(char *)piVar4 = (char)*piVar5;
    piVar5 = (int *)((int)piVar5 + 1);
    piVar4 = (int *)((int)piVar4 + 1);
  }
  local_8 = 0;
  if ((char)param_4 == '\0') {
    piVar4 = (int *)FUN_00416550(&param_4,local_21c);
    uVar6 = 2;
    local_8 = 2;
  }
  else {
    piVar4 = FUN_00414660((int *)&param_1);
    local_8 = CONCAT31(local_8._1_3_,1);
    uVar6 = 1;
  }
  piVar4 = (int *)*piVar4;
  param_3 = piVar4;
  local_1c = uVar6;
  if (piVar4 != (int *)0x0) {
    (**(code **)*piVar4)();
  }
  local_8 = 5;
  if ((uVar6 & 2) != 0) {
    uVar6 = uVar6 & 0xfffffffd;
    local_1c = uVar6;
    if (param_4 != (int *)0x0) {
      (**(code **)(*param_4 + 4))();
    }
    param_4 = (int *)0x0;
  }
  local_8 = 4;
  if ((uVar6 & 1) != 0) {
    if (param_1 != (int *)0x0) {
      (**(code **)(*param_1 + 4))();
    }
    param_1 = (int *)0x0;
  }
  *param_2 = (int)piVar4;
  if (piVar4 != (int *)0x0) {
    (**(code **)*piVar4)();
  }
  local_8 = local_8 & 0xffffff00;
  if (piVar4 != (int *)0x0) {
    (**(code **)(*piVar4 + 4))();
  }
  FUN_004037b9();
  return;
}

// ===== 0x403798  FUN_00403798  (30 байт)
undefined * Catch_00403798(void)

{
  int unaff_EBP;
  
  FUN_00435270(unaff_EBP + -0x218);
  **(undefined4 **)(unaff_EBP + 0xc) = 0;
  return &DAT_4037b6;
}

// ===== 0x4037b9  FUN_004037b9  (30 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_004037b9(void)

{
  int unaff_EBP;
  
  return;
}

// ===== 0x4037e0  FUN_004037e0  (312 байт)
void FUN_004037e0(int *param_1,int *param_2,int *param_3,int *param_4)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  uint uVar6;
  uint uVar7;
  uint unaff_retaddr;
  char local_21c [512];
  uint local_1c;
  uint local_18;
  undefined1 *local_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  uint local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00495d26;
  pvStack_10 = ExceptionList;
  local_18 = DAT_512dfc ^ unaff_retaddr;
  local_1c = 0;
  piVar4 = param_1 + 5;
  local_14 = &stack0xfffffdd8;
  iVar3 = -(int)piVar4;
  do {
    iVar2 = *piVar4;
    (local_21c + iVar3)[(int)piVar4] = (char)iVar2;
    piVar4 = (int *)((int)piVar4 + 1);
    piVar5 = param_3;
  } while ((char)iVar2 != '\0');
  do {
    iVar3 = *piVar5;
    piVar5 = (int *)((int)piVar5 + 1);
  } while ((char)iVar3 != '\0');
  uVar6 = (int)piVar5 - (int)param_3;
  piVar4 = (int *)&stack0xfffffde3;
  do {
    pcVar1 = (char *)((int)piVar4 + 1);
    piVar4 = (int *)((int)piVar4 + 1);
  } while (*pcVar1 != '\0');
  piVar5 = param_3;
  for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
    *piVar4 = *piVar5;
    piVar5 = piVar5 + 1;
    piVar4 = piVar4 + 1;
  }
  for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
    *(char *)piVar4 = (char)*piVar5;
    piVar5 = (int *)((int)piVar5 + 1);
    piVar4 = (int *)((int)piVar4 + 1);
  }
  local_8 = 0;
  if ((char)param_4 == '\0') {
    piVar4 = FUN_00414270((int *)&param_4);
    uVar6 = 2;
    local_8 = 2;
  }
  else {
    piVar4 = FUN_004164d0((int *)&param_1);
    local_8 = CONCAT31(local_8._1_3_,1);
    uVar6 = 1;
  }
  piVar4 = (int *)*piVar4;
  param_3 = piVar4;
  local_1c = uVar6;
  if (piVar4 != (int *)0x0) {
    (**(code **)*piVar4)();
  }
  local_8 = 5;
  if ((uVar6 & 2) != 0) {
    uVar6 = uVar6 & 0xfffffffd;
    local_1c = uVar6;
    if (param_4 != (int *)0x0) {
      (**(code **)(*param_4 + 4))();
    }
    param_4 = (int *)0x0;
  }
  local_8 = 4;
  if ((uVar6 & 1) != 0) {
    if (param_1 != (int *)0x0) {
      (**(code **)(*param_1 + 4))();
    }
    param_1 = (int *)0x0;
  }
  *param_2 = (int)piVar4;
  if (piVar4 != (int *)0x0) {
    (**(code **)*piVar4)();
  }
  local_8 = local_8 & 0xffffff00;
  if (piVar4 != (int *)0x0) {
    (**(code **)(*piVar4 + 4))();
  }
  FUN_00403939();
  return;
}

// ===== 0x403918  FUN_00403918  (30 байт)
undefined * Catch_00403918(void)

{
  int unaff_EBP;
  
  FUN_004353f0(unaff_EBP + -0x218);
  **(undefined4 **)(unaff_EBP + 0xc) = 0;
  return &DAT_403936;
}

// ===== 0x403939  FUN_00403939  (30 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_00403939(void)

{
  int unaff_EBP;
  
  return;
}

// ===== 0x403a00  FUN_00403a00  (35 байт)
int * __thiscall FUN_00403a00(void *this,int *param_1,int *param_2)

{
  FUN_00403660(this,param_1,param_2,(int *)0x0);
  return param_1;
}

// ===== 0x403a30  FUN_00403a30  (35 байт)
int * __thiscall FUN_00403a30(void *this,int *param_1,int *param_2)

{
  FUN_004037e0(this,param_1,param_2,(int *)0x0);
  return param_1;
}

// ===== 0x403a60  FUN_00403a60  (35 байт)
int * __thiscall FUN_00403a60(void *this,int *param_1,int *param_2)

{
  FUN_004037e0(this,param_1,param_2,(int *)0x1);
  return param_1;
}

// ===== 0x403a90  FUN_00403a90  (35 байт)
int * __thiscall FUN_00403a90(void *this,int *param_1,int *param_2)

{
  FUN_00403660(this,param_1,param_2,(int *)0x1);
  return param_1;
}

// ===== 0x403ac0  FUN_00403ac0  (312 байт)
void __thiscall FUN_00403ac0(void *this,int *param_1,int *param_2,int *param_3)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  int *piVar4;
  uint uVar5;
  uint uVar6;
  int *piVar7;
  uint unaff_retaddr;
  char local_220 [512];
  int *local_20;
  uint local_1c;
  uint local_18;
  undefined1 *local_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  uint local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00495ce6;
  pvStack_10 = ExceptionList;
  local_18 = DAT_512dfc ^ unaff_retaddr;
  pcVar3 = (char *)((int)this + 0x214);
  local_14 = &stack0xfffffdd4;
  local_1c = 0;
  iVar2 = -(int)pcVar3;
  do {
    cVar1 = *pcVar3;
    pcVar3[(int)(local_220 + iVar2)] = cVar1;
    pcVar3 = pcVar3 + 1;
    piVar4 = param_2;
  } while (cVar1 != '\0');
  do {
    iVar2 = *piVar4;
    piVar4 = (int *)((int)piVar4 + 1);
  } while ((char)iVar2 != '\0');
  uVar5 = (int)piVar4 - (int)param_2;
  piVar4 = (int *)&stack0xfffffddf;
  do {
    pcVar3 = (char *)((int)piVar4 + 1);
    piVar4 = (int *)((int)piVar4 + 1);
  } while (*pcVar3 != '\0');
  piVar7 = param_2;
  for (uVar6 = uVar5 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
    *piVar4 = *piVar7;
    piVar7 = piVar7 + 1;
    piVar4 = piVar4 + 1;
  }
  for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
    *(char *)piVar4 = (char)*piVar7;
    piVar7 = (int *)((int)piVar7 + 1);
    piVar4 = (int *)((int)piVar4 + 1);
  }
  local_8 = 0;
  if ((char)param_3 == '\0') {
    piVar4 = (int *)FUN_00416550(&param_3,local_220);
    uVar5 = 2;
    local_8 = 2;
  }
  else {
    piVar4 = FUN_00414660((int *)&param_2);
    local_8 = CONCAT31(local_8._1_3_,1);
    uVar5 = 1;
  }
  piVar4 = (int *)*piVar4;
  local_20 = piVar4;
  local_1c = uVar5;
  if (piVar4 != (int *)0x0) {
    (**(code **)*piVar4)();
  }
  local_8 = 5;
  if ((uVar5 & 2) != 0) {
    uVar5 = uVar5 & 0xfffffffd;
    local_1c = uVar5;
    if (param_3 != (int *)0x0) {
      (**(code **)(*param_3 + 4))();
    }
    param_3 = (int *)0x0;
  }
  local_8 = 4;
  if ((uVar5 & 1) != 0) {
    if (param_2 != (int *)0x0) {
      (**(code **)(*param_2 + 4))();
    }
    param_2 = (int *)0x0;
  }
  *param_1 = (int)piVar4;
  if (piVar4 != (int *)0x0) {
    (**(code **)*piVar4)();
  }
  local_8 = local_8 & 0xffffff00;
  if (piVar4 != (int *)0x0) {
    (**(code **)(*piVar4 + 4))();
  }
  FUN_00403c19();
  return;
}

// ===== 0x403bf8  FUN_00403bf8  (30 байт)
undefined * Catch_00403bf8(void)

{
  int unaff_EBP;
  
  FUN_00435270(unaff_EBP + -0x21c);
  **(undefined4 **)(unaff_EBP + 8) = 0;
  return &DAT_403c16;
}

// ===== 0x403c19  FUN_00403c19  (30 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_00403c19(void)

{
  int unaff_EBP;
  
  return;
}

// ===== 0x403c40  FUN_00403c40  (312 байт)
void __thiscall FUN_00403c40(void *this,int *param_1,int *param_2,int *param_3)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  int *piVar4;
  uint uVar5;
  uint uVar6;
  int *piVar7;
  uint unaff_retaddr;
  char local_220 [512];
  int *local_20;
  uint local_1c;
  uint local_18;
  undefined1 *local_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  uint local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00495ca6;
  pvStack_10 = ExceptionList;
  local_18 = DAT_512dfc ^ unaff_retaddr;
  pcVar3 = (char *)((int)this + 0x214);
  local_14 = &stack0xfffffdd4;
  local_1c = 0;
  iVar2 = -(int)pcVar3;
  do {
    cVar1 = *pcVar3;
    pcVar3[(int)(local_220 + iVar2)] = cVar1;
    pcVar3 = pcVar3 + 1;
    piVar4 = param_2;
  } while (cVar1 != '\0');
  do {
    iVar2 = *piVar4;
    piVar4 = (int *)((int)piVar4 + 1);
  } while ((char)iVar2 != '\0');
  uVar5 = (int)piVar4 - (int)param_2;
  piVar4 = (int *)&stack0xfffffddf;
  do {
    pcVar3 = (char *)((int)piVar4 + 1);
    piVar4 = (int *)((int)piVar4 + 1);
  } while (*pcVar3 != '\0');
  piVar7 = param_2;
  for (uVar6 = uVar5 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
    *piVar4 = *piVar7;
    piVar7 = piVar7 + 1;
    piVar4 = piVar4 + 1;
  }
  for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
    *(char *)piVar4 = (char)*piVar7;
    piVar7 = (int *)((int)piVar7 + 1);
    piVar4 = (int *)((int)piVar4 + 1);
  }
  local_8 = 0;
  if ((char)param_3 == '\0') {
    piVar4 = FUN_00414270((int *)&param_3);
    uVar5 = 2;
    local_8 = 2;
  }
  else {
    piVar4 = FUN_004164d0((int *)&param_2);
    local_8 = CONCAT31(local_8._1_3_,1);
    uVar5 = 1;
  }
  piVar4 = (int *)*piVar4;
  local_20 = piVar4;
  local_1c = uVar5;
  if (piVar4 != (int *)0x0) {
    (**(code **)*piVar4)();
  }
  local_8 = 5;
  if ((uVar5 & 2) != 0) {
    uVar5 = uVar5 & 0xfffffffd;
    local_1c = uVar5;
    if (param_3 != (int *)0x0) {
      (**(code **)(*param_3 + 4))();
    }
    param_3 = (int *)0x0;
  }
  local_8 = 4;
  if ((uVar5 & 1) != 0) {
    if (param_2 != (int *)0x0) {
      (**(code **)(*param_2 + 4))();
    }
    param_2 = (int *)0x0;
  }
  *param_1 = (int)piVar4;
  if (piVar4 != (int *)0x0) {
    (**(code **)*piVar4)();
  }
  local_8 = local_8 & 0xffffff00;
  if (piVar4 != (int *)0x0) {
    (**(code **)(*piVar4 + 4))();
  }
  FUN_00403d99();
  return;
}

// ===== 0x403d78  FUN_00403d78  (30 байт)
undefined * Catch_00403d78(void)

{
  int unaff_EBP;
  
  FUN_004353f0(unaff_EBP + -0x21c);
  **(undefined4 **)(unaff_EBP + 8) = 0;
  return &DAT_403d96;
}

// ===== 0x403d99  FUN_00403d99  (30 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_00403d99(void)

{
  int unaff_EBP;
  
  return;
}

// ===== 0x403dd0  FUN_00403dd0  (209 байт)
undefined4 * __cdecl FUN_00403dd0(undefined4 *param_1,char *param_2,char *param_3,char *param_4)

{
  void *pvVar1;
  int *piVar2;
  
  pvVar1 = operator_new(0x41c);
  if (pvVar1 == (void *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)FUN_00402e00(param_2);
    *piVar2 = (int)&PTR_FUN_004e7e40;
    piVar2[0x106] = 0;
  }
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  UserPaths::initDocumentsDirectory((int)piVar2,param_3,param_4);
  *param_1 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  return param_1;
}

// ===== 0x403eb0  FUN_00403eb0  (20 байт)
void __fastcall FUN_00403eb0(int param_1)

{
  *(int *)(param_1 + 0x418) = *(int *)(param_1 + 0x418) + 1;
  return;
}

// ===== 0x403ed0  FUN_00403ed0  (48 байт)
void __fastcall FUN_00403ed0(void *param_1)

{
  *(int *)((int)param_1 + 0x418) = *(int *)((int)param_1 + 0x418) + -1;
  if ((*(int *)((int)param_1 + 0x418) == 0) && (param_1 != (void *)0x0)) {
    FUN_00403f00();
    _free(param_1);
  }
  return;
}

// ===== 0x403f00  FUN_00403f00  (7 байт)
void FUN_00403f00(void)

{
  int in_EAX;
  
  FUN_00403f10(in_EAX);
  return;
}

// ===== 0x403f10  FUN_00403f10  (133 байт)
void FUN_00403f10(int param_1)

{
  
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

// ===== 0x403fa0  FUN_00403fa0  (95 байт)
undefined4 * __thiscall FUN_00403fa0(void *this,void *param_1)

{
  
  FUN_0047fd0d(this);
  *(undefined ***)this = &PTR_FUN_004e5c58;
  *(undefined4 *)((int)this + 0x20) = 0;
  *(undefined4 *)((int)this + 0x24) = 0xf;
  *(undefined1 *)((int)this + 0x10) = 0;
  FUN_004043f0((void *)((int)this + 0xc),param_1,0,0xffffffff);
  return this;
}

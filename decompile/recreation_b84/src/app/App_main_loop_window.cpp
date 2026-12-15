// Главный цикл, скорости, титры, окно, shortcuts (unlockall, screenshot)
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x40e0a3–0x412f00, функций: 149.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x40e0a3  FUN_0040e0a3  (34 байт)
void Catch_0040e0a3(void)

{
  FUN_00404760();
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x40e160  FUN_0040e160  (711 байт)
void FUN_0040e160(int param_1,int *param_2,void *param_3,int *param_4)

{
  uint uVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  undefined4 uVar5;
  int iVar6;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004969a8;
  local_10 = ExceptionList;
  piVar3 = (int *)*param_4;
  param_4 = piVar3;
  if (piVar3 != (int *)0x0) {
    (**(code **)*piVar3)();
  }
  iVar2 = *(int *)(param_1 + 4);
  local_8 = 0;
  if (iVar2 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = *(int *)(param_1 + 0xc) - iVar2 >> 2;
  }
  if (param_3 != (void *)0x0) {
    if (iVar2 == 0) {
      iVar6 = 0;
    }
    else {
      iVar6 = *(int *)(param_1 + 8) - iVar2 >> 2;
    }
    if ((void *)(0x3fffffffU - iVar6) < param_3) {
      FUN_00404790();
      piVar3 = param_4;
    }
    else {
      if (iVar2 == 0) {
        iVar6 = 0;
      }
      else {
        iVar6 = *(int *)(param_1 + 8) - iVar2 >> 2;
      }
      if (uVar1 < (uint)(iVar6 + (int)param_3)) {
        if (0x3fffffff - (uVar1 >> 1) < uVar1) {
          uVar1 = 0;
        }
        else {
          uVar1 = uVar1 + (uVar1 >> 1);
        }
        if (iVar2 == 0) {
          iVar6 = 0;
        }
        else {
          iVar6 = *(int *)(param_1 + 8) - iVar2 >> 2;
        }
        if (uVar1 < (uint)(iVar6 + (int)param_3)) {
          if (iVar2 == 0) {
            iVar2 = 0;
          }
          else {
            iVar2 = *(int *)(param_1 + 8) - iVar2 >> 2;
          }
          uVar1 = iVar2 + (int)param_3;
        }
        piVar3 = operator_new(uVar1 * 4);
        local_8 = CONCAT31(local_8._1_3_,1);
        piVar4 = FUN_0040e910(*(int **)(param_1 + 4),param_2,piVar3);
        FUN_00404960(param_3,piVar4,(int *)&param_4);
        FUN_0040e910(param_2,*(int **)(param_1 + 8),piVar4 + (int)param_3);
        iVar2 = *(int *)(param_1 + 4);
        local_8 = 0;
        if (iVar2 == 0) {
          iVar6 = 0;
        }
        else {
          iVar6 = *(int *)(param_1 + 8) - iVar2 >> 2;
        }
        if (iVar2 != 0) {
          FUN_00404760();
          _free(*(void **)(param_1 + 4));
        }
        *(int **)(param_1 + 0xc) = piVar3 + uVar1;
        *(int **)(param_1 + 8) = piVar3 + (int)param_3 + iVar6;
        *(int **)(param_1 + 4) = piVar3;
        piVar3 = param_4;
      }
      else {
        piVar3 = *(int **)(param_1 + 8);
        if ((void *)((int)piVar3 - (int)param_2 >> 2) < param_3) {
          FUN_0040e680(param_1,param_2 + (int)param_3,param_2,piVar3);
          local_8 = CONCAT31(local_8._1_3_,3);
          FUN_00404960((void *)((int)param_3 - ((int)*(int **)(param_1 + 8) - (int)param_2 >> 2)),
                       *(int **)(param_1 + 8),(int *)&param_4);
          iVar2 = *(int *)(param_1 + 8) + (int)param_3 * 4;
          *(int *)(param_1 + 8) = iVar2;
          piVar3 = (int *)(iVar2 + (int)param_3 * -4);
          local_8 = 0;
        }
        else {
          uVar5 = FUN_0040e680(param_1,piVar3,piVar3 + -(int)param_3,piVar3);
          *(undefined4 *)(param_1 + 8) = uVar5;
          FUN_00404930(param_2,piVar3 + -(int)param_3,piVar3);
          piVar3 = param_2 + (int)param_3;
        }
        FUN_0040e640(param_2,piVar3);
        piVar3 = param_4;
      }
    }
  }
  local_8 = 0xffffffff;
  if (piVar3 != (int *)0x0) {
    (**(code **)(*piVar3 + 4))();
  }
  return;
}

// ===== 0x40e303  FUN_0040e303  (35 байт)
void Catch_0040e303(void)

{
  void *_Memory;
  int unaff_EBP;
  
  _Memory = *(void **)(unaff_EBP + -0x1c);
  FUN_00404760();
  _free(_Memory);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x40e3b3  FUN_0040e3b3  (34 байт)
void Catch_0040e3b3(void)

{
  FUN_00404760();
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x40e470  FUN_0040e470  (128 байт)
void FUN_0040e470(undefined4 *param_1)

{
  undefined4 *puVar1;
  undefined4 *unaff_EBX;
  
  puVar1 = operator_new(0x10);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    FUN_0040d120((undefined4 *)*param_1);
    *puVar1 = &PTR_FUN_004e715c;
    puVar1[3] = 0;
  }
  *unaff_EBX = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return;
}

// ===== 0x40e4f0  FUN_0040e4f0  (129 байт)
void FUN_0040e4f0(undefined4 *param_1)

{
  undefined4 *puVar1;
  undefined4 *unaff_EBX;
  
  puVar1 = operator_new(0x10);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    FUN_0040c9d0(puVar1,(undefined4 *)*param_1);
    *puVar1 = &PTR_FUN_004e7134;
    puVar1[3] = 0;
  }
  *unaff_EBX = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return;
}

// ===== 0x40e580  UserData::allocate  (137 байт)  [high: src/app/App_main_loop_window.cpp:207 — Вызов из 0x40c920; 0x230 байт с 0x40b610 и vtable 0x4e70ac]
void UserData::allocate(undefined4 *param_1)

{
  undefined4 *puVar1;
  undefined4 *unaff_EBX;
  
  puVar1 = operator_new(0x230);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    UserData::initStorage(puVar1,(undefined4 *)*param_1);
    *puVar1 = &PTR_FUN_004e70ac;
    puVar1[0x8b] = 0;
  }
  *unaff_EBX = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return;
}

// ===== 0x40e610  FUN_0040e610  (36 байт)
void __fastcall FUN_0040e610(undefined4 param_1,int *param_2,int *param_3,int *param_4)

{
  FUN_0040e870(param_3,param_4,param_2);
  return;
}

// ===== 0x40e640  FUN_0040e640  (51 байт)
void __cdecl FUN_0040e640(int *param_1,int *param_2)

{
  int *unaff_EDI;
  
  for (; param_1 != param_2; param_1 = param_1 + 1) {
    if ((undefined4 *)*unaff_EDI != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*unaff_EDI)();
    }
    if ((int *)*param_1 != (int *)0x0) {
      (**(code **)(*(int *)*param_1 + 4))();
    }
    *param_1 = *unaff_EDI;
  }
  return;
}

// ===== 0x40e680  FUN_0040e680  (36 байт)
void __fastcall FUN_0040e680(undefined4 param_1,int *param_2,int *param_3,int *param_4)

{
  FUN_0040e910(param_3,param_4,param_2);
  return;
}

// ===== 0x40e6b0  FUN_0040e6b0  (39 байт)
void __fastcall FUN_0040e6b0(void *param_1)

{
  *(int *)((int)param_1 + 0xc) = *(int *)((int)param_1 + 0xc) + -1;
  if ((*(int *)((int)param_1 + 0xc) == 0) && (param_1 != (void *)0x0)) {
    FUN_0040e730();
    _free(param_1);
  }
  return;
}

// ===== 0x40e6e0  FUN_0040e6e0  (20 байт)
void __fastcall FUN_0040e6e0(int param_1)

{
  *(int *)(param_1 + 0x22c) = *(int *)(param_1 + 0x22c) + 1;
  return;
}

// ===== 0x40e700  FUN_0040e700  (48 байт)
void __fastcall FUN_0040e700(void *param_1)

{
  *(int *)((int)param_1 + 0x22c) = *(int *)((int)param_1 + 0x22c) + -1;
  if ((*(int *)((int)param_1 + 0x22c) == 0) && (param_1 != (void *)0x0)) {
    FUN_0040e740();
    _free(param_1);
  }
  return;
}

// ===== 0x40e730  FUN_0040e730  (7 байт)
void FUN_0040e730(void)

{
  int in_EAX;
  
  FUN_0040dac0(in_EAX);
  return;
}

// ===== 0x40e740  FUN_0040e740  (7 байт)
void FUN_0040e740(void)

{
  int in_EAX;
  
  FUN_0040e750(in_EAX);
  return;
}

// ===== 0x40e750  FUN_0040e750  (99 байт)
void FUN_0040e750(int param_1)

{
  
  if (*(int **)(param_1 + 0x24) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x24) + 4))();
  }
  *(undefined4 *)(param_1 + 0x24) = 0;
  FUN_004044a0();
  FUN_004044a0();
  return;
}

// ===== 0x40e7c0  FUN_0040e7c0  (107 байт)
void __thiscall FUN_0040e7c0(void *this,int *param_1,int *param_2)

{
  undefined4 *puVar1;
  undefined4 *unaff_FS_OFFSET;
  undefined4 local_10;
  undefined1 *puStack_c;
  undefined1 local_8;
  undefined3 uStack_7;
  
  puStack_c = &LAB_00495751;
  local_10 = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = &local_10;
  uStack_7 = 0;
  for (; this != (void *)0x0; this = (void *)((int)this + -1)) {
    local_8 = 1;
    if (param_1 != (int *)0x0) {
      puVar1 = (undefined4 *)*param_2;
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

// ===== 0x40e81a  FUN_0040e81a  (37 байт)
void Catch_0040e81a(void)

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

// ===== 0x40e850  FUN_0040e850  (20 байт)
void FUN_0040e850(void)

{
  int *unaff_ESI;
  
  if ((int *)*unaff_ESI != (int *)0x0) {
    (**(code **)(*(int *)*unaff_ESI + 4))();
  }
  *unaff_ESI = 0;
  return;
}

// ===== 0x40e870  FUN_0040e870  (109 байт)
int * __cdecl FUN_0040e870(int *param_1,int *param_2,int *param_3)

{
  undefined4 *puVar1;
  undefined4 *unaff_FS_OFFSET;
  undefined4 local_10;
  undefined1 *puStack_c;
  undefined1 local_8;
  undefined3 uStack_7;
  
  puStack_c = &LAB_00495f91;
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

// ===== 0x40e8ca  FUN_0040e8ca  (37 байт)
void Catch_0040e8ca(void)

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

// ===== 0x40e910  FUN_0040e910  (109 байт)
int * __cdecl FUN_0040e910(int *param_1,int *param_2,int *param_3)

{
  undefined4 *puVar1;
  undefined4 *unaff_FS_OFFSET;
  undefined4 local_10;
  undefined1 *puStack_c;
  undefined1 local_8;
  undefined3 uStack_7;
  
  puStack_c = &LAB_00495c31;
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

// ===== 0x40e96a  FUN_0040e96a  (35 байт)
void Catch_0040e96a(void)

{
  int iVar1;
  int unaff_EBP;
  int iVar2;
  
  iVar1 = *(int *)(unaff_EBP + 0x10);
  for (iVar2 = *(int *)(unaff_EBP + -0x14); iVar2 != iVar1; iVar2 = iVar2 + 4) {
    FUN_0040e850();
  }
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x40e9a0  FUN_0040e9a0  (73 байт)
void __cdecl FUN_0040e9a0(int *param_1,int *param_2)

{
  undefined4 *puVar1;
  
  if (param_1 != (int *)0x0) {
    puVar1 = (undefined4 *)*param_2;
    *param_1 = (int)puVar1;
    if (puVar1 != (undefined4 *)0x0) {
      (**(code **)*puVar1)(param_1);
    }
  }
  return;
}

// ===== 0x40e9f0  FUN_0040e9f0  (30 байт)
exception * __thiscall FUN_0040e9f0(void *this,byte param_1)

{
  FUN_00404000(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x40ea30  FUN_0040ea30  (26 байт)
void FUN_0040ea30(void)

{
  undefined4 *puVar1;
  int in_EAX;
  int *unaff_ESI;
  
  puVar1 = *(undefined4 **)(in_EAX + 0x4c);
  *unaff_ESI = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)(0);
  }
  return;
}

// ===== 0x40ea50  App::formatPerformanceOverlay  (174 байт)  [high: src/app/App_main_loop_window.cpp:524 — 0x410070 → версия из 0x412e40 и подписи GFX-FPS/SFX-CPU/LOGIC-FPS; преобразование в UTF-16]
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void App::formatPerformanceOverlay(void)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  LPWSTR unaff_ESI;
  uint unaff_retaddr;
  undefined4 local_8c [2];
  char local_84 [128];
  uint local_4;
  
  local_4 = DAT_512dfc ^ unaff_retaddr;
  Window::copyVersionWords(local_8c);
  FUN_0047fde4(local_84,(byte *)
                        "V%01d.%02d (Build #%04d) -- GFX-FPS: %06.2f -- SFX-CPU: %03d%% -- LOGIC-FPS: %03d"
              );
  pcVar2 = local_84;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  iVar3 = MultiByteToWideChar(0,1,local_84,(int)pcVar2 - (int)(local_84 + 1),unaff_ESI,0x80);
  unaff_ESI[iVar3] = L'\0';
  return;
}

// ===== 0x40eb00  App::initSubsystems  (1006 байт)  [high: src/app/App_main_loop_window.cpp:554 — 0x410a40 → createFontMgr/createSFXEngine/createLoadingScreen/createGameLoader; профиль 0x40c920 и таймер 0x402cc0]
/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined4 *
App::initSubsystems(undefined4 *param_1,undefined4 *param_2,undefined4 param_3,undefined4 *param_4)

{
  undefined4 *puVar1;
  byte bVar2;
  int *piVar3;
  undefined4 uVar4;
  int *unaff_ESI;
  int iVar5;
  
  *param_1 = &PTR_LAB_004e6e78;
  param_1[1] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[8] = 0;
  param_1[9] = 0;
  param_1[10] = 0;
  param_1[0xb] = 0;
  param_1[0xc] = 0;
  param_1[0xd] = 0;
  param_1[0xe] = 0;
  param_1[0xf] = 0;
  uStack_3 = 0;
  FUN_004198d0(param_1 + 0x10);
  _local_4 = CONCAT31(uStack_3,0x10);
  param_1[0x14] = 0;
  param_1[0x15] = 0;
  param_1[0x16] = 0;
  param_1[0x17] = 0;
  param_1[0x18] = 0;
  param_1[0x19] = 0;
  param_1[0x1a] = 0;
  param_1[0x1b] = 0;
  param_1[0x1c] = 0;
  param_1[0x1d] = 0;
  *(undefined1 *)(param_1 + 0x1e) = 0;
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
  }
  if ((int *)param_1[9] != (int *)0x0) {
    (**(code **)(*(int *)param_1[9] + 4))();
  }
  param_1[9] = param_2;
  if (param_4 != (undefined4 *)0x0) {
    (**(code **)*param_4)();
  }
  if ((int *)param_1[0xb] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0xb] + 4))();
  }
  param_1[0xb] = param_4;
  puVar1 = (undefined4 *)param_1[0x10];
  param_1[2] = 0;
  GetTickCount();
  (*(code *)*puVar1)();
  *(undefined1 *)(param_1 + 0x26) = 0;
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
  }
  if ((int *)param_1[8] != (int *)0x0) {
    (**(code **)(*(int *)param_1[8] + 4))();
  }
  param_1[8] = param_2;
  iVar5 = *(int *)(param_1[0xb] + 0x28);
  uVar4 = 0;
  if (iVar5 == 1) {
    uVar4 = 1;
  }
  else if (iVar5 == 2) {
    uVar4 = 2;
  }
  else if (iVar5 == 3) {
    uVar4 = 3;
  }
  FUN_00418330(uVar4);
  iVar5 = param_1[9];
  piVar3 = (int *)createFontMgr();
  if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
    iVar5 = 0x40ec4b;
    (*(code *)**(undefined4 **)*piVar3)();
  }
  if ((int *)param_1[0xd] != (int *)0x0) {
    iVar5 = 0x40ec57;
    (**(code **)(*(int *)param_1[0xd] + 4))();
  }
  param_1[0xd] = *piVar3;
  if (&stack0x00000000 != (undefined1 *)0x2c) {
    (**(code **)(iVar5 + 4))();
  }
  (**(code **)(*(int *)param_1[0xd] + 0x14))();
  iVar5 = param_1[9];
  Window::getHandle();
  piVar3 = (int *)createSFXEngine();
  if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
    iVar5 = 0x40ecac;
    (*(code *)**(undefined4 **)*piVar3)();
  }
  if ((int *)param_1[7] != (int *)0x0) {
    iVar5 = 0x40ecb8;
    (**(code **)(*(int *)param_1[7] + 4))();
  }
  param_1[7] = *piVar3;
  if (&stack0x00000000 != (undefined1 *)0x30) {
    (**(code **)(iVar5 + 4))();
  }
  if ((int *)param_1[7] != (int *)0x0) {
    (**(code **)(*(int *)param_1[7] + 100))();
  }
  App::bindMusicTracks(1);
  if (*(int *)(param_1[0xb] + 0x14) == 0) {
    (**(code **)(*(int *)param_1[9] + 0x34))();
  }
  else if (*(int *)(param_1[0xb] + 0x14) == 1) {
    (**(code **)(*(int *)param_1[9] + 0x34))();
  }
  if ((int *)param_1[7] != (int *)0x0) {
    (**(code **)(*(int *)param_1[7] + 0xc))();
  }
  if (*(char *)(param_1[0xb] + 0x11) == '\0') {
    bVar2 = (byte)*(undefined4 *)(param_1[0xb] + 0xc);
  }
  else {
    bVar2 = 0;
  }
  App::applyMusicVolume(bVar2);
  App::applyMasterVolume();
  iVar5 = param_1[0xd];
  piVar3 = (int *)createLoadingScreen(&stack0xffffffe4);
  if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
    iVar5 = 0x40ed8e;
    (*(code *)**(undefined4 **)*piVar3)();
  }
  if ((int *)param_1[6] != (int *)0x0) {
    iVar5 = 0x40ed9a;
    (**(code **)(*(int *)param_1[6] + 4))();
  }
  param_1[6] = *piVar3;
  if (&stack0x00000000 != (undefined1 *)0x30) {
    (**(code **)(iVar5 + 4))();
  }
  (**(code **)(*(int *)param_1[6] + 8))();
  piVar3 = (int *)createGameLoader(&stack0xffffffe0);
  if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar3)();
  }
  if ((int *)param_1[10] != (int *)0x0) {
    (**(code **)(*(int *)param_1[10] + 4))();
  }
  param_1[10] = *piVar3;
  if (unaff_ESI != (int *)0x0) {
    (**(code **)(*unaff_ESI + 4))();
  }
  piVar3 = UserData::createAndLoad((int *)&stack0xffffffe0,param_1[9],"userdata.ngh");
  if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar3)();
  }
  if ((int *)param_1[0xc] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0xc] + 4))();
  }
  param_1[0xc] = *piVar3;
  if (unaff_ESI != (int *)0x0) {
    (**(code **)(*unaff_ESI + 4))();
  }
  piVar3 = (int *)KeyBindings::allocate();
  if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar3)();
  }
  if ((int *)param_1[0xe] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0xe] + 4))();
  }
  param_1[0xe] = *piVar3;
  if (unaff_ESI != (int *)0x0) {
    (**(code **)(*unaff_ESI + 4))();
  }
  KeyBindings::loadXml((int *)param_1[0xe],(int *)param_1[9]);
  if ((int *)param_1[4] != (int *)0x0) {
    (**(code **)(*(int *)param_1[4] + 4))();
  }
  param_1[4] = 0;
  param_1[3] = 0;
  FrameTimer::initialize(0x3c);
  return param_1;
}

// ===== 0x40eef0  FUN_0040eef0  (11 байт)
void __fastcall FUN_0040eef0(int param_1,undefined4 param_2)

{
  (**(code **)(*(int *)(param_1 + 0x40) + 8))(param_2);
  return;
}

// ===== 0x40ef00  FUN_0040ef00  (80 байт)
void __thiscall FUN_0040ef00(void *this,undefined4 param_1)

{
  undefined4 local_18;
  undefined4 uStack_14;
  undefined1 *local_10;
  
  if (*(int *)((int)this + 0x1c) != 0) {
    uStack_14 = 500;
    local_10 = (undefined1 *)&local_18;
    local_18 = param_1;
    (**(code **)(**(int **)((int)this + 0x1c) + 0x34))();
  }
  return;
}

// ===== 0x40ef50  App::bindMusicTracks  (224 байт)  [high: src/app/App_main_loop_window.cpp:768 — Вызов из 0x40eb00; младший бит выбирает ingame1/2 для normal/fast/slow; menu и title фиксированы]
void App::bindMusicTracks(uint param_1)

{
  int unaff_ESI;
  undefined4 uStack_28;
  char *pcStack_24;
  undefined4 uStack_20;
  char *pcStack_1c;
  undefined4 uStack_18;
  char *pcStack_14;
  undefined4 uStack_10;
  char *pcStack_c;
  undefined4 local_8;
  char *pcStack_4;
  
  if (*(int *)(unaff_ESI + 0x1c) != 0) {
    if ((param_1 & 1) == 0) {
      pcStack_4 = "music/ingame1_normal.mp3";
      local_8 = STR_normal;
      pcStack_c = "hxoN";
      (**(code **)(**(int **)(unaff_ESI + 0x1c) + 0x3c))();
      pcStack_c = "music/ingame1_fast.mp3";
      pcStack_4 = (char *)&uStack_10;
      uStack_10 = STR_fast;
      pcStack_14 = "h`oN";
      (**(code **)(**(int **)(unaff_ESI + 0x1c) + 0x3c))();
      pcStack_14 = "music/ingame1_slow.mp3";
    }
    else {
      pcStack_4 = "music/ingame2_normal.mp3";
      local_8 = STR_normal;
      pcStack_c = (char *)0x40ef7e;
      (**(code **)(**(int **)(unaff_ESI + 0x1c) + 0x3c))();
      pcStack_c = "music/ingame2_fast.mp3";
      pcStack_4 = (char *)&uStack_10;
      uStack_10 = STR_fast;
      pcStack_14 = (char *)0x40ef9a;
      (**(code **)(**(int **)(unaff_ESI + 0x1c) + 0x3c))();
      pcStack_14 = "music/ingame2_slow.mp3";
    }
    pcStack_c = (char *)&uStack_18;
    uStack_18 = STR_slow;
    pcStack_1c = (char *)0x40eff5;
    (**(code **)(**(int **)(unaff_ESI + 0x1c) + 0x3c))();
    pcStack_1c = "music/ingame2_slow.mp3";
    pcStack_14 = (char *)&uStack_20;
    uStack_20 = STR_menu;
    pcStack_24 = "hPoN";
    (**(code **)(**(int **)(unaff_ESI + 0x1c) + 0x3c))();
    pcStack_24 = "music/titel.mp3";
    pcStack_1c = (char *)&uStack_28;
    uStack_28 = STR_title;
    (**(code **)(**(int **)(unaff_ESI + 0x1c) + 0x3c))();
  }
  return;
}

// ===== 0x40f030  App::applyMasterVolume  (53 байт)  [high: src/app/App_main_loop_window.cpp:826 — 0x402670 → SFX +0x14 с долей от 100; сохраняет процент в GameOptions +8 как в 0x40a920]
void App::applyMasterVolume(void)

{
  byte unaff_BL;
  int unaff_ESI;
  
  if (*(int **)(unaff_ESI + 0x1c) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_ESI + 0x1c) + 0x14))((float)unaff_BL / 100.0);
  }
  *(uint *)(*(int *)(unaff_ESI + 0x2c) + 8) = (uint)unaff_BL;
  return;
}

// ===== 0x40f070  App::applyMusicVolume  (46 байт)  [high: src/app/App_main_loop_window.cpp:840 — 0x40eb00 подаёт GameOptions +0xc либо 0 по +0x11; SFX +0x10 получает долю от 100]
void App::applyMusicVolume(byte param_1)

{
  int in_EAX;
  
  if (*(int **)(in_EAX + 0x1c) != (int *)0x0) {
    (**(code **)(**(int **)(in_EAX + 0x1c) + 0x10))((float)param_1 / 100.0);
  }
  return;
}

// ===== 0x40f0a0  App::saveOptions  (23 байт)  [high: src/app/App_main_loop_window.cpp:852 — 0x4029f0 → 0x40a920 с опциями +0x2c и файловым интерфейсом +0x24]
void App::saveOptions(void)

{
  int in_EAX;
  
  GameOptions::writeXml(*(void **)(in_EAX + 0x2c),*(int **)(in_EAX + 0x24));
  return;
}

// ===== 0x40f0c0  FUN_0040f0c0  (178 байт)
void FUN_0040f0c0(int *param_1,char *param_2)

{
  undefined4 *puVar1;
  int **ppiVar2;
  undefined4 local_2c;
  undefined4 local_28;
  undefined1 local_24;
  char *local_20;
  undefined1 *local_1c;
  int *local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_004956f0;
  local_10 = ExceptionList;
  local_14 = &stack0xffffffc8;
  ppiVar2 = &param_1;
  local_8 = 0;
  puVar1 = (undefined4 *)(**(code **)(*(int *)param_1[8] + 0x40))();
  local_1c = &stack0xffffffbc;
  local_8._0_1_ = 1;
  FUN_00418f60((int *)&local_18,(int *)*puVar1,(int)ppiVar2);
  local_8._0_1_ = 3;
  if (param_1 != (int *)0x0) {
    (**(code **)(*param_1 + 4))();
  }
  local_1c = &stack0xffffffbc;
  local_28 = 0;
  local_24 = 1;
  local_20 = "(C) JOWOOD SOFTWARE PRODUCTIONS AG";
  local_2c = 0;
  param_1 = (int *)0x0;
  FUN_00416c00(param_2,local_18,(int)&local_2c);
  local_8 = (uint)local_8._1_3_ << 8;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  return;
}

// ===== 0x40f172  FUN_0040f172  (6 байт)
undefined4 Catch_0040f172(void)

{
  return 0x40f15f;
}

// ===== 0x40f180  App::retainSfxEngine  (26 байт)  [high: src/app/App_main_loop_window.cpp:913 — Возвращает поле +0x1c со счётчиком ссылок; инициализация createSFXEngine в 0x40eb00]
void App::retainSfxEngine(void)

{
  undefined4 *puVar1;
  int in_EAX;
  int *unaff_ESI;
  
  puVar1 = *(undefined4 **)(in_EAX + 0x1c);
  *unaff_ESI = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)(0);
  }
  return;
}

// ===== 0x40f1a0  FUN_0040f1a0  (17 байт)
void __fastcall FUN_0040f1a0(undefined4 param_1,undefined4 param_2)

{
  int unaff_ESI;
  
  (**(code **)(**(int **)(unaff_ESI + 0x18) + 0xc))(param_2);
                    /* WARNING: Could not recover jumptable at 0x0040f1ae. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(int **)(unaff_ESI + 0x18) + 0x14))();
  return;
}

// ===== 0x40f1c0  FUN_0040f1c0  (245 байт)
void FUN_0040f1c0(wchar_t *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  undefined4 extraout_ECX;
  undefined4 uVar3;
  int *unaff_EBX;
  int unaff_EDI;
  wchar_t *pwStack_20;
  int *local_14;
  undefined1 *puStack_10;
  
  if (*(int **)(unaff_EDI + 0x1c) != (int *)0x0) {
    pwStack_20 = (wchar_t *)0xffffffff;
    (**(code **)(**(int **)(unaff_EDI + 0x1c) + 0x28))();
  }
  if (*(int *)(unaff_EDI + 0x10) != 0) {
    pwStack_20 = 
    L"ࢋᆋ둨乽였⑄Ĝ勿謜⑌㬈裋⑜琘謅！ѐ例謐１౒例㬔瓋謔！౐例㬔瓋謅１ђ徉㌔诒\xe8f7ｔ\xffff譑⑌褤⑤謌凄ࢉ쒋咍ဤ撉ᐤ襒\xe838ꋴ\xffff쒃謌诰㬎웋⑄ȘѴƋჿ例㬐瓋謅１ђ䲋ࠤ쬻ڋ䞉蠐⑜琘謅１ђ䲋ဤ摞ඉ"
    ;
    puVar1 = (undefined4 *)FUN_00401dc0();
    pwStack_20 = L"wait";
    (**(code **)(*(int *)*puVar1 + 0x1c))();
    if (unaff_EBX != (int *)0x0) {
      (**(code **)(*unaff_EBX + 4))();
    }
    (**(code **)(**(int **)(unaff_EDI + 0x10) + 0xc))();
  }
  uVar3 = 0;
  if (*(int **)(unaff_EDI + 0x14) != (int *)0x0) {
    pwStack_20 = 
    L"例㬔瓋謅１ђ徉㌔诒\xe8f7ｔ\xffff譑⑌褤⑤謌凄ࢉ쒋咍ဤ撉ᐤ襒\xe838ꋴ\xffff쒃謌诰㬎웋⑄ȘѴƋჿ例㬐瓋謅１ђ䲋ࠤ쬻ڋ䞉蠐⑜琘謅１ђ䲋ဤ摞ඉ"
    ;
    (**(code **)(**(int **)(unaff_EDI + 0x14) + 0xc))();
    uVar3 = 0;
    if (*(int **)(unaff_EDI + 0x14) != (int *)0x0) {
      pwStack_20 = 
      L"徉㌔诒\xe8f7ｔ\xffff譑⑌褤⑤謌凄ࢉ쒋咍ဤ撉ᐤ襒\xe838ꋴ\xffff쒃謌诰㬎웋⑄ȘѴƋჿ例㬐瓋謅１ђ䲋ࠤ쬻ڋ䞉蠐⑜琘謅１ђ䲋ဤ摞ඉ"
      ;
      (**(code **)(**(int **)(unaff_EDI + 0x14) + 4))();
      uVar3 = extraout_ECX;
    }
    *(undefined4 *)(unaff_EDI + 0x14) = 0;
  }
  pwStack_20 = 
  L"譑⑌褤⑤謌凄ࢉ쒋咍ဤ撉ᐤ襒\xe838ꋴ\xffff쒃謌诰㬎웋⑄ȘѴƋჿ例㬐瓋謅１ђ䲋ࠤ쬻ڋ䞉蠐⑜琘謅１ђ䲋ဤ摞ඉ"
  ;
  FUN_0040f1a0(uVar3,0);
  local_14 = (int *)&pwStack_20;
  puStack_10 = &stack0xffffffdc;
  pwStack_20 = param_1;
  piVar2 = FUN_00409560((int *)&local_14);
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    pwStack_20 = L"例㬐瓋謅１ђ䲋ࠤ쬻ڋ䞉蠐⑜琘謅１ђ䲋ဤ摞ඉ";
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if (*(int **)(unaff_EDI + 0x10) != (int *)0x0) {
    pwStack_20 = L"䲋ࠤ쬻ڋ䞉蠐⑜琘謅１ђ䲋ဤ摞ඉ";
    (**(code **)(**(int **)(unaff_EDI + 0x10) + 4))();
  }
  *(int *)(unaff_EDI + 0x10) = *piVar2;
  if (local_14 != (int *)0x0) {
    pwStack_20 = L"䲋ဤ摞ඉ";
    (**(code **)(*local_14 + 4))();
  }
  return;
}

// ===== 0x40f3c0  FUN_0040f3c0  (196 байт)
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_0040f3c0(void)

{
  int *piVar1;
  int unaff_ESI;
  undefined4 *puVar2;
  void *pvStack_10;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  (**(code **)(**(int **)(unaff_ESI + 0x1c) + 0x44))();
  (**(code **)(**(int **)(unaff_ESI + 0x1c) + 0x30))();
  if (*(int **)(unaff_ESI + 0x14) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_ESI + 0x14) + 0xc))();
    if (*(int **)(unaff_ESI + 0x14) != (int *)0x0) {
      (**(code **)(**(int **)(unaff_ESI + 0x14) + 4))();
    }
    *(undefined4 *)(unaff_ESI + 0x14) = 0;
  }
  if (*(int **)(unaff_ESI + 0x10) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_ESI + 0x10) + 0xc))();
  }
  puVar2 = *(undefined4 **)(unaff_ESI + 0x3c);
  piVar1 = Menu::createForMode((int *)&stack0xffffffe8,unaff_ESI,(int *)0x4,puVar2);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    puVar2 = (undefined4 *)0x40f44e;
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if (*(int **)(unaff_ESI + 0x10) != (int *)0x0) {
    puVar2 = (undefined4 *)0x40f45a;
    (**(code **)(**(int **)(unaff_ESI + 0x10) + 4))();
  }
  *(int *)(unaff_ESI + 0x10) = *piVar1;
  if (&stack0x00000000 != (undefined1 *)0x20) {
    (*(code *)puVar2[1])();
  }
  return;
}

// ===== 0x40f490  App::switchToMenu  (361 байт)  [medium: src/app/App_main_loop_window.cpp:1054 — Переходы 1 и 2 из 0x40ff90 освобождают +0x14 и вызывают 0x401b00 с режимами 0/1/2]
void App::switchToMenu(void)

{
  int *piVar1;
  int unaff_ESI;
  int *unaff_EDI;
  char unaff_retaddr;
  void *pvStack_10;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  (**(code **)(**(int **)(unaff_ESI + 0x1c) + 0x44))();
  (**(code **)(**(int **)(unaff_ESI + 0x1c) + 0x30))();
  if (*(int **)(unaff_ESI + 0x14) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_ESI + 0x14) + 0xc))();
    if (*(int **)(unaff_ESI + 0x14) != (int *)0x0) {
      (**(code **)(**(int **)(unaff_ESI + 0x14) + 4))();
    }
    *(undefined4 *)(unaff_ESI + 0x14) = 0;
  }
  if (*(int **)(unaff_ESI + 0x10) == (int *)0x0) {
    piVar1 = Menu::createForMode((int *)&stack0xffffffe8,unaff_ESI,(int *)0x0,(undefined4 *)0x0);
    if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar1)();
    }
    if (*(int **)(unaff_ESI + 0x10) != (int *)0x0) {
      (**(code **)(**(int **)(unaff_ESI + 0x10) + 4))();
    }
    *(int *)(unaff_ESI + 0x10) = *piVar1;
  }
  else {
    (**(code **)(**(int **)(unaff_ESI + 0x10) + 0xc))();
    unaff_EDI = (int *)&stack0xffffffe0;
    if (unaff_retaddr == '\0') {
      piVar1 = Menu::createForMode((int *)&stack0x00000000,unaff_ESI,(int *)0x1,(undefined4 *)0x0);
      if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar1)();
      }
      if (*(int **)(unaff_ESI + 0x10) != (int *)0x0) {
        (**(code **)(**(int **)(unaff_ESI + 0x10) + 4))();
      }
    }
    else {
      piVar1 = Menu::createForMode((int *)&stack0x00000000,unaff_ESI,(int *)0x2,(undefined4 *)0x0);
      if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar1)();
      }
      if (*(int **)(unaff_ESI + 0x10) != (int *)0x0) {
        (**(code **)(**(int **)(unaff_ESI + 0x10) + 4))();
        *(int *)(unaff_ESI + 0x10) = *piVar1;
        unaff_EDI = (int *)&stack0xffffffe0;
        goto LAB_0040f5d6;
      }
    }
    *(int *)(unaff_ESI + 0x10) = *piVar1;
  }
LAB_0040f5d6:
  if (unaff_EDI != (int *)0x0) {
    (**(code **)(*unaff_EDI + 4))();
  }
  return;
}

// ===== 0x40f600  App::suspendForMenu  (311 байт)  [medium: src/app/App_main_loop_window.cpp:1118 — Переход 6 из 0x40ff90 сохраняет +0x10 в +0x14 и вызывает 0x401b00 с режимом 3]
void App::suspendForMenu(void)

{
  int *piVar1;
  undefined4 *puVar2;
  int *piVar3;
  int *unaff_EBP;
  int unaff_EDI;
  void *pvStack_10;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  (**(code **)(**(int **)(unaff_EDI + 0x1c) + 0x44))();
  (**(code **)(**(int **)(unaff_EDI + 0x1c) + 0x30))();
  if (*(undefined4 **)(unaff_EDI + 0x10) != (undefined4 *)0x0) {
    (**(code **)**(undefined4 **)(unaff_EDI + 0x10))();
  }
  if (*(int **)(unaff_EDI + 0x14) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_EDI + 0x14) + 4))();
  }
  *(int *)(unaff_EDI + 0x14) = *(int *)(unaff_EDI + 0x10);
  Input::unloadCursorSet(*(int *)(unaff_EDI + 0x10));
  piVar1 = *(int **)(unaff_EDI + 0x14);
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  puStack_8._0_1_ = 2;
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  puVar2 = (undefined4 *)FUN_0040ea30();
  puStack_8._0_1_ = 3;
  piVar3 = Menu::createForMode((int *)&stack0xffffffe0,unaff_EDI,(int *)0x3,(undefined4 *)*puVar2);
  if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar3)();
  }
  if (*(int **)(unaff_EDI + 0x10) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_EDI + 0x10) + 4))();
  }
  *(int *)(unaff_EDI + 0x10) = *piVar3;
  puStack_8._0_1_ = 3;
  if (unaff_EBP != (int *)0x0) {
    (**(code **)(*unaff_EBP + 4))();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x40f740  App::resumeSuspendedView  (75 байт)  [high: src/app/App_main_loop_window.cpp:1175 — Переход 5 из 0x40ff90 восстанавливает +0x10 из +0x14 после 0x404da0 и обнуляет +0x14]
void App::resumeSuspendedView(void)

{
  int unaff_ESI;
  
  if (*(int **)(unaff_ESI + 0x10) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_ESI + 0x10) + 0xc))();
  }
  Input::loadCursorSet(*(int **)(unaff_ESI + 0x14));
  if (*(undefined4 **)(unaff_ESI + 0x14) != (undefined4 *)0x0) {
    (**(code **)**(undefined4 **)(unaff_ESI + 0x14))();
  }
  if (*(int **)(unaff_ESI + 0x10) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_ESI + 0x10) + 4))();
  }
  *(int **)(unaff_ESI + 0x10) = *(int **)(unaff_ESI + 0x14);
  (**(code **)(**(int **)(unaff_ESI + 0x14) + 0x20))();
  if (*(int **)(unaff_ESI + 0x14) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_ESI + 0x14) + 4))();
  }
  *(undefined4 *)(unaff_ESI + 0x14) = 0;
  return;
}

// ===== 0x40f790  App::releaseBothViews  (63 байт)  [high: src/app/App_main_loop_window.cpp:1200 — 0x40f7d0 → виртуальные +0xc и +4 для активного +0x10 и отложенного +0x14; обе ссылки обнуляются]
void App::releaseBothViews(void)

{
  int unaff_ESI;
  
  if (*(int **)(unaff_ESI + 0x10) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_ESI + 0x10) + 0xc))();
    if (*(int **)(unaff_ESI + 0x10) != (int *)0x0) {
      (**(code **)(**(int **)(unaff_ESI + 0x10) + 4))();
    }
    *(undefined4 *)(unaff_ESI + 0x10) = 0;
  }
  if (*(int **)(unaff_ESI + 0x14) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_ESI + 0x14) + 0xc))();
    if (*(int **)(unaff_ESI + 0x14) != (int *)0x0) {
      (**(code **)(**(int **)(unaff_ESI + 0x14) + 4))();
    }
    *(undefined4 *)(unaff_ESI + 0x14) = 0;
  }
  return;
}

// ===== 0x40f7d0  App::shutdownAndQuit  (14 байт)  [high: src/app/App_main_loop_window.cpp:1223 — Переход 7 из 0x40ff90; освобождение 0x40f790 и вызов 0x411ad0 с нулём]
void App::shutdownAndQuit(void)

{
  App::releaseBothViews();
  App::postQuit(0);
  return;
}

// ===== 0x40f7e0  FUN_0040f7e0  (332 байт)
void FUN_0040f7e0(undefined4 *param_1)

{
  
  *param_1 = &PTR_LAB_004e6e78;
  FUN_004196e0(param_1 + 0x10);
  local_4._0_1_ = 0xb;
  if ((int *)param_1[0xf] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0xf] + 4))();
  }
  param_1[0xf] = 0;
  local_4._0_1_ = 10;
  if ((int *)param_1[0xe] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0xe] + 4))();
  }
  param_1[0xe] = 0;
  local_4._0_1_ = 9;
  if ((int *)param_1[0xd] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0xd] + 4))();
  }
  param_1[0xd] = 0;
  local_4._0_1_ = 8;
  if ((int *)param_1[0xc] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0xc] + 4))();
  }
  param_1[0xc] = 0;
  local_4._0_1_ = 7;
  if ((int *)param_1[0xb] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0xb] + 4))();
  }
  param_1[0xb] = 0;
  local_4._0_1_ = 6;
  if ((int *)param_1[10] != (int *)0x0) {
    (**(code **)(*(int *)param_1[10] + 4))();
  }
  param_1[10] = 0;
  local_4._0_1_ = 5;
  if ((int *)param_1[9] != (int *)0x0) {
    (**(code **)(*(int *)param_1[9] + 4))();
  }
  param_1[9] = 0;
  local_4._0_1_ = 4;
  if ((int *)param_1[8] != (int *)0x0) {
    (**(code **)(*(int *)param_1[8] + 4))();
  }
  param_1[8] = 0;
  local_4._0_1_ = 3;
  if ((int *)param_1[7] != (int *)0x0) {
    (**(code **)(*(int *)param_1[7] + 4))();
  }
  param_1[7] = 0;
  local_4._0_1_ = 2;
  if ((int *)param_1[6] != (int *)0x0) {
    (**(code **)(*(int *)param_1[6] + 4))();
  }
  param_1[6] = 0;
  local_4._0_1_ = 1;
  if ((int *)param_1[5] != (int *)0x0) {
    (**(code **)(*(int *)param_1[5] + 4))();
  }
  param_1[5] = 0;
  if ((int *)param_1[4] != (int *)0x0) {
    (**(code **)(*(int *)param_1[4] + 4))();
  }
  param_1[4] = 0;
  if ((int *)param_1[1] != (int *)0x0) {
    (**(code **)(*(int *)param_1[1] + 4))();
  }
  param_1[1] = 0;
  return;
}

// ===== 0x40f930  FUN_0040f930  (17 байт)
uint FUN_0040f930(void)

{
  uint in_EAX;
  uint uVar1;
  
  if (*(int **)(in_EAX + 0x10) != (int *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x0040f939. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar1 = (**(code **)(**(int **)(in_EAX + 0x10) + 0x10))();
    return uVar1;
  }
  return in_EAX & 0xffffff00;
}

// ===== 0x40f950  App::handleDebugKeys  (1061 байт)  [medium: unlockall, screenshot]
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined1 __thiscall App::handleDebugKeys(void *this,int *param_1)

{
  char cVar1;
  bool bVar2;
  undefined1 uVar3;
  undefined4 *puVar4;
  char *pcVar5;
  undefined4 uVar6;
  short *psVar7;
  int iVar8;
  char *pcVar9;
  int *piVar10;
  uint unaff_retaddr;
  int *local_c1c;
  int *local_c18;
  undefined1 *local_c14;
  char acStack_c10 [511];
  char cStack_a11;
  char acStack_a10 [8];
  char acStack_a08 [503];
  char cStack_811;
  char acStack_810 [512];
  CHAR aCStack_610 [512];
  short asStack_410 [512];
  uint local_10;
  
  local_10 = DAT_512dfc ^ unaff_retaddr;
  if (param_1[4] == 0) {
LAB_0040f9f4:
    uVar3 = 0;
  }
  else {
    FUN_004113b0(param_1[0xe]);
    piVar10 = local_c18;
    if (*(int *)this == 1) {
      local_c1c = (int *)&stack0xfffff3cc;
      bVar2 = FUN_00413840(local_c18,(ushort *)L"unlockall");
      if (bVar2) {
        (**(code **)(*(int *)param_1[0xc] + 0x20))();
LAB_0040f9de:
        if (piVar10 != (int *)0x0) {
          iVar8 = *piVar10;
LAB_0040f9f1:
          (**(code **)(iVar8 + 4))();
        }
        goto LAB_0040f9f4;
      }
      if (*(int *)this == 1) {
        local_c1c = (int *)&stack0xfffff3cc;
        bVar2 = FUN_00413840(piVar10,(ushort *)L"screenshot");
        if (bVar2) {
          puVar4 = (undefined4 *)FUN_00404ac0();
          pcVar5 = (char *)(**(code **)(*(int *)*puVar4 + 0x30))();
          pcVar9 = acStack_810;
          do {
            cVar1 = *pcVar5;
            pcVar5 = pcVar5 + 1;
            *pcVar9 = cVar1;
            pcVar9 = pcVar9 + 1;
          } while (cVar1 != '\0');
          if (local_c1c != (int *)0x0) {
            (**(code **)(*local_c1c + 4))();
          }
          pcVar9 = &cStack_811;
          do {
            pcVar5 = pcVar9;
            pcVar9 = pcVar5 + 1;
          } while (pcVar5[1] != '\0');
          builtin_strncpy(pcVar5 + 1,"screenshot_",0xc);
          uVar6 = Capture::findNumberedPath(2,aCStack_610,acStack_810,&DAT_4e7a90);
          if ((char)uVar6 != '\0') {
            FUN_0040f0c0(param_1,aCStack_610);
          }
          if (local_c18 == (int *)0x0) goto LAB_0040f9f4;
          iVar8 = *local_c18;
          goto LAB_0040f9f1;
        }
        if (*(int *)this == 1) {
          local_c1c = (int *)&stack0xfffff3cc;
          bVar2 = FUN_00413840(piVar10,(ushort *)L"stopcapture");
          if (bVar2) {
            (**(code **)(*(int *)param_1[8] + 0x68))();
            (**(code **)(*(int *)param_1[7] + 0xc))();
            goto LAB_0040f9de;
          }
          if (*(int *)this == 1) {
            local_c1c = (int *)&stack0xfffff3cc;
            bVar2 = FUN_00413840(piVar10,(ushort *)L"startcapture");
            if (bVar2) {
              if (*(int *)(param_1[0xb] + 0x34) != 0) {
                puVar4 = (undefined4 *)FUN_00404ac0();
                pcVar5 = (char *)(**(code **)(*(int *)*puVar4 + 0x30))();
                pcVar9 = acStack_a10;
                do {
                  cVar1 = *pcVar5;
                  pcVar5 = pcVar5 + 1;
                  *pcVar9 = cVar1;
                  pcVar9 = pcVar9 + 1;
                } while (cVar1 != '\0');
                FUN_0044bb80((int *)&local_c1c);
                pcVar9 = &cStack_a11;
                do {
                  pcVar5 = pcVar9;
                  pcVar9 = pcVar5 + 1;
                } while (pcVar5[1] != '\0');
                builtin_strncpy(pcVar5 + 1,"capture_",9);
                uVar6 = Capture::findNumberedPath(2,acStack_c10,acStack_a10,&DAT_4e6eac);
                if ((char)uVar6 != '\0') {
                  pcVar9 = acStack_c10;
                  psVar7 = asStack_410;
                  cVar1 = acStack_c10[0];
                  while (cVar1 != '\0') {
                    *psVar7 = (short)cVar1;
                    pcVar5 = pcVar9 + 1;
                    psVar7 = psVar7 + 1;
                    pcVar9 = pcVar9 + 1;
                    cVar1 = *pcVar5;
                  }
                  *psVar7 = 0;
                  GetTickCount();
                  FUN_00413f70((int *)&local_c1c,asStack_410);
                  local_c14 = &stack0xfffff3c8;
                  local_4._0_1_ = 3;
                  (**(code **)(*(int *)param_1[8] + 100))();
                  FUN_0044bb80((int *)&local_c1c);
                }
                pcVar9 = acStack_c10;
                do {
                  pcVar5 = pcVar9;
                  pcVar9 = pcVar5 + 1;
                } while (*pcVar5 != '\0');
                builtin_strncpy(pcVar5 + -0xffffffff00000004,".wav",5);
                pcVar9 = acStack_c10;
                psVar7 = asStack_410;
                while (acStack_c10[0] != '\0') {
                  *psVar7 = (short)acStack_c10[0];
                  pcVar5 = pcVar9 + 1;
                  psVar7 = psVar7 + 1;
                  pcVar9 = pcVar9 + 1;
                  acStack_c10[0] = *pcVar5;
                }
                iVar8 = param_1[7];
                *psVar7 = 0;
                piVar10 = local_c18;
                if (iVar8 != 0) {
                  FUN_00413f70((int *)&local_c1c,asStack_410);
                  local_c14 = &stack0xfffff3d0;
                  local_4._0_1_ = 4;
                  (**(code **)(*(int *)param_1[7] + 0x50))();
                  FUN_0044bb80((int *)&local_c1c);
                  piVar10 = local_c18;
                }
              }
              if (piVar10 != (int *)0x0) {
                (**(code **)(*piVar10 + 4))();
              }
              goto LAB_0040f9f4;
            }
          }
        }
      }
    }
    local_c14 = &stack0xfffff3d0;
    uVar3 = (**(code **)(*(int *)param_1[4] + 0x14))();
    if (piVar10 != (int *)0x0) {
      (**(code **)(*piVar10 + 4))();
    }
  }
  return uVar3;
}

// ===== 0x40fd80  FUN_0040fd80  (84 байт)
uint FUN_0040fd80(void)

{
  int iVar1;
  uint uVar2;
  int unaff_ESI;
  int *unaff_EDI;
  
  iVar1 = *unaff_EDI;
  if (iVar1 == 0) {
    uVar2 = (**(code **)(**(int **)(unaff_ESI + 0x20) + 0x5c))();
  }
  else if (iVar1 == 1) {
    uVar2 = 0;
    if (*(int **)(unaff_ESI + 0x1c) != (int *)0x0) {
      uVar2 = (**(code **)(**(int **)(unaff_ESI + 0x1c) + 0x58))(0);
    }
    *(undefined1 *)(unaff_ESI + 0x98) = 0;
  }
  else {
    uVar2 = iVar1 - 2;
    if (uVar2 == 0) {
      if (*(int **)(unaff_ESI + 0x1c) != (int *)0x0) {
        uVar2 = (**(code **)(**(int **)(unaff_ESI + 0x1c) + 0x58))(1);
      }
      *(undefined1 *)(unaff_ESI + 0x98) = 1;
    }
  }
  if (*(int **)(unaff_ESI + 0x10) != (int *)0x0) {
    uVar2 = (**(code **)(**(int **)(unaff_ESI + 0x10) + 0x18))();
    return uVar2;
  }
  return uVar2 & 0xffffff00;
}

// ===== 0x40fde0  FUN_0040fde0  (8 байт)
void FUN_0040fde0(void)

{
  int in_EAX;
  
  *(undefined4 *)(in_EAX + 0xc) = 1;
  return;
}

// ===== 0x40fdf0  FUN_0040fdf0  (109 байт)
void FUN_0040fdf0(undefined4 *param_1)

{
  int unaff_EDI;
  
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
    if (*(int **)(unaff_EDI + 0x3c) != (int *)0x0) {
      (**(code **)(**(int **)(unaff_EDI + 0x3c) + 4))();
    }
    *(undefined4 **)(unaff_EDI + 0x3c) = param_1;
    *(undefined4 *)(unaff_EDI + 0xc) = 3;
    return;
  }
  *(undefined4 *)(unaff_EDI + 0xc) = 2;
  return;
}

// ===== 0x40fe60  FUN_0040fe60  (8 байт)
void FUN_0040fe60(void)

{
  int in_EAX;
  
  *(undefined4 *)(in_EAX + 0xc) = 6;
  return;
}

// ===== 0x40fe70  FUN_0040fe70  (8 байт)
void FUN_0040fe70(void)

{
  int in_EAX;
  
  *(undefined4 *)(in_EAX + 0xc) = 5;
  return;
}

// ===== 0x40fe80  FUN_0040fe80  (117 байт)
void FUN_0040fe80(void)

{
  int *piVar1;
  int unaff_EDI;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  piVar1 = *(int **)(unaff_EDI + 0x14);
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
    uStack_4 = 0;
    (**(code **)*piVar1)();
    uStack_4 = CONCAT31(uStack_4._1_3_,2);
    (**(code **)(*piVar1 + 4))();
    FUN_00406800();
    uStack_4 = 0xffffffff;
    (**(code **)(*piVar1 + 4))();
  }
  FUN_0040fe70();
  return;
}

// ===== 0x40ff00  FUN_0040ff00  (91 байт)
void FUN_0040ff00(undefined4 *param_1)

{
  int unaff_ESI;
  
  *(undefined4 *)(unaff_ESI + 0xc) = 4;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)(unaff_ESI + 4) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_ESI + 4) + 4))();
  }
  *(undefined4 **)(unaff_ESI + 4) = param_1;
  *(undefined4 *)(unaff_ESI + 8) = 0;
  return;
}

// ===== 0x40ff60  FUN_0040ff60  (30 байт)
void FUN_0040ff60(void)

{
  int unaff_ESI;
  undefined4 unaff_EDI;
  
  *(undefined4 *)(unaff_ESI + 0xc) = 4;
  if (*(int **)(unaff_ESI + 4) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_ESI + 4) + 4))();
  }
  *(undefined4 *)(unaff_ESI + 4) = 0;
  *(undefined4 *)(unaff_ESI + 8) = unaff_EDI;
  return;
}

// ===== 0x40ff80  App::requestQuit  (8 байт)  [high: src/app/App_main_loop_window.cpp:1639 — Из 0x4017e0 присваивает +0xc значение 7; в 0x40ff90 это ветка 0x40f7d0]
void App::requestQuit(void)

{
  int in_EAX;
  
  *(undefined4 *)(in_EAX + 0xc) = 7;
  return;
}

// ===== 0x40ff90  App::dispatchPendingTransition  (181 байт)  [high: src/app/App_main_loop_window.cpp:1649 — В 0x410070 обрабатывает поле +0xc через switch 1…7 и сбрасывает его]
void App::dispatchPendingTransition(void)

{
  int in_EAX;
  
  switch(*(undefined4 *)(in_EAX + 0xc)) {
  case 1:
    App::switchToMenu();
    *(undefined4 *)(in_EAX + 0xc) = 0;
    return;
  case 2:
    App::switchToMenu();
    *(undefined4 *)(in_EAX + 0xc) = 0;
    return;
  case 3:
    FUN_0040f3c0();
    *(undefined4 *)(in_EAX + 0xc) = 0;
    return;
  case 4:
    break;
  case 5:
    App::resumeSuspendedView();
    *(undefined4 *)(in_EAX + 0xc) = 0;
    return;
  case 6:
    App::suspendForMenu();
    *(undefined4 *)(in_EAX + 0xc) = 0;
    return;
  case 7:
    App::shutdownAndQuit();
  default:
    *(undefined4 *)(in_EAX + 0xc) = 0;
    return;
  }
  if (*(wchar_t **)(in_EAX + 4) == (wchar_t *)0x0) {
    FUN_0040f2c0();
    *(undefined4 *)(in_EAX + 0xc) = 0;
    return;
  }
  FUN_0040f1c0(*(wchar_t **)(in_EAX + 4));
  *(undefined4 *)(in_EAX + 0xc) = 0;
  return;
}

// ===== 0x410070  App::tickFrame  (415 байт)  [high: src/app/App_main_loop_window.cpp:1694 — 0x4124f0 → 0x40ff90 и два вызова 0x402d30; обновление статистики 0x40ea50 при showfps]
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined1 App::tickFrame(void)

{
  int iVar1;
  int *piVar2;
  undefined4 *puVar3;
  int unaff_EDI;
  uint unaff_retaddr;
  undefined1 local_21e;
  int *piStack_21c;
  int *piStack_218;
  int *piStack_214;
  short asStack_210 [256];
  uint local_10;
  int iStack_4;
  
  iStack_4 = 0xffffffff;
  local_10 = DAT_512dfc ^ unaff_retaddr;
  App::dispatchPendingTransition();
  FrameTimer::sampleFps(unaff_EDI + 0x50);
  if (*(int **)(unaff_EDI + 0x10) == (int *)0x0) {
    local_21e = 0;
  }
  else {
    local_21e = (**(code **)(**(int **)(unaff_EDI + 0x10) + 0x1c))();
  }
  if (*(char *)(unaff_EDI + 0x98) != '\0') {
    local_21e = 0;
  }
  (**(code **)(**(int **)(unaff_EDI + 0x20) + 0x3c))();
  FrameTimer::sampleFps(unaff_EDI + 0x50);
  if (*(char *)(unaff_EDI + 0x78) != '\0') {
    DAT_51c0e8 = *(undefined4 *)(unaff_EDI + 0x54);
    DAT_51c0ec = 0;
    if (*(int **)(unaff_EDI + 0x1c) != (int *)0x0) {
      DAT_51c0ec = (**(code **)(**(int **)(unaff_EDI + 0x1c) + 0x60))();
    }
    if (*(char *)(*(int *)(unaff_EDI + 0x2c) + 0x2c) != '\0') {
      App::formatPerformanceOverlay();
      if (*(int *)(unaff_EDI + 0x10) != 0) {
        piVar2 = (int *)FUN_00401dc0();
        iVar1 = *piVar2;
        if (piStack_218 != (int *)0x0) {
          (**(code **)(*piStack_218 + 4))();
        }
        if (iVar1 != 0) {
          FUN_00413f70((int *)&piStack_214,asStack_210);
          iStack_4._0_1_ = 1;
          iStack_4._1_3_ = 0;
          puVar3 = (undefined4 *)FUN_00401dc0();
          iStack_4._0_1_ = 3;
          (**(code **)(*(int *)*puVar3 + 0x5c))();
          iStack_4 = (uint)iStack_4._1_3_ << 8;
          if (piStack_21c != (int *)0x0) {
            (**(code **)(*piStack_21c + 4))();
          }
          iStack_4 = 0xffffffff;
          if (piStack_214 != (int *)0x0) {
            (**(code **)(*piStack_214 + 4))();
          }
        }
      }
    }
    *(undefined1 *)(unaff_EDI + 0x78) = 0;
  }
  return local_21e;
}

// ===== 0x410210  App::create  (175 байт)  [medium: src/app/App_main_loop_window.cpp:1765 — 0x411e60 → 0x410a40 с переносом счётной ссылки на созданный объект]
int * __cdecl App::create(int *param_1)

{
  int *piVar1;
  int *local_18;
  
  piVar1 = (int *)App::allocate((undefined4 *)&stack0x00000008,(undefined4 *)&stack0x0000000c,
                               (undefined4 *)&stack0x00000010);
  piVar1 = (int *)*piVar1;
  local_4._0_1_ = 4;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  *param_1 = (int)piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return param_1;
}

// ===== 0x4102c0  KeyBindings::allocate  (112 байт)  [medium: src/app/App_main_loop_window.cpp:1792 — В 0x40eb00 создаёт объект +0x38 размером 0x34 через 0x410370 перед 0x410f80]
void KeyBindings::allocate(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 *unaff_EDI;
  undefined4 *puVar3;
  
  puVar1 = operator_new(0x34);
  if (puVar1 == (undefined4 *)0x0) {
    puVar2 = (undefined4 *)0x0;
  }
  else {
    puVar3 = puVar1;
    KeyBindings::initStorage(puVar1);
    *puVar1 = &PTR_FUN_004e6e70;
    puVar1[0xc] = 0;
    puVar2 = puVar1;
    puVar1 = puVar3;
  }
  *unaff_EDI = puVar2;
  if (puVar2 != (undefined4 *)0x0) {
    (**(code **)*puVar2)(puVar1);
  }
  return;
}

// ===== 0x410330  FUN_00410330  (11 байт)
void __fastcall FUN_00410330(int param_1)

{
  *(int *)(param_1 + 0x30) = *(int *)(param_1 + 0x30) + 1;
  return;
}

// ===== 0x410340  FUN_00410340  (39 байт)
void __fastcall FUN_00410340(void *param_1)

{
  *(int *)((int)param_1 + 0x30) = *(int *)((int)param_1 + 0x30) + -1;
  if ((*(int *)((int)param_1 + 0x30) == 0) && (param_1 != (void *)0x0)) {
    FUN_00410470();
    _free(param_1);
  }
  return;
}

// ===== 0x410370  KeyBindings::initStorage  (122 байт)  [medium: src/app/App_main_loop_window.cpp:1840 — 0x4102c0 → массивы +8/+0x24 и дерево +0x18; эти же поля у 0x4110c0 и 0x4112c0]
undefined4 * KeyBindings::initStorage(undefined4 *param_1)

{
  int iVar1;
  
  *param_1 = &PTR_LAB_004e6e78;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  *(undefined1 *)(param_1 + 5) = param_1._0_1_;
  iVar1 = FUN_00410860();
  param_1[6] = iVar1;
  *(undefined1 *)(iVar1 + 0x15) = 1;
  *(undefined4 *)(param_1[6] + 4) = param_1[6];
  *(undefined4 *)param_1[6] = param_1[6];
  *(undefined4 *)(param_1[6] + 8) = param_1[6];
  param_1[7] = 0;
  param_1[9] = 0;
  param_1[10] = 0;
  param_1[0xb] = 0;
  return param_1;
}

// ===== 0x4103f0  FUN_004103f0  (125 байт)
void FUN_004103f0(int param_1)

{
  undefined4 local_10;
  
  FUN_004044a0();
  FUN_004104b0(&local_10,(int *)**(int **)(param_1 + 0x18),*(int **)(param_1 + 0x18));
  _free(*(void **)(param_1 + 0x18));
  *(undefined4 *)(param_1 + 0x18) = 0;
  *(undefined4 *)(param_1 + 0x1c) = 0;
  FUN_004044a0();
  return;
}

// ===== 0x410470  FUN_00410470  (7 байт)
void FUN_00410470(void)

{
  int in_EAX;
  
  FUN_004103f0(in_EAX);
  return;
}

// ===== 0x410480  FUN_00410480  (44 байт)
void FUN_00410480(void)

{
  int in_EAX;
  undefined4 local_4;
  
  FUN_004104b0(&local_4,(int *)**(int **)(in_EAX + 4),*(int **)(in_EAX + 4));
  _free(*(void **)(in_EAX + 4));
  *(undefined4 *)(in_EAX + 4) = 0;
  *(undefined4 *)(in_EAX + 8) = 0;
  return;
}

// ===== 0x4104b0  FUN_004104b0  (182 байт)
undefined4 * FUN_004104b0(undefined4 *param_1,int *param_2,int *param_3)

{
  char cVar1;
  int *this;
  int *piVar2;
  undefined4 *puVar3;
  int *piVar4;
  int *piVar5;
  int *piVar6;
  int unaff_EDI;
  
  piVar4 = param_3;
  puVar3 = param_1;
  piVar6 = *(int **)(unaff_EDI + 4);
  this = param_2;
  if ((param_2 == (int *)*piVar6) && (param_3 == piVar6)) {
    FUN_004108a0((int *)piVar6[1]);
    *(int *)(*(int *)(unaff_EDI + 4) + 4) = *(int *)(unaff_EDI + 4);
    *(undefined4 *)(unaff_EDI + 8) = 0;
    *(undefined4 *)*(undefined4 *)(unaff_EDI + 4) = *(undefined4 *)(unaff_EDI + 4);
    *(int *)(*(int *)(unaff_EDI + 4) + 8) = *(int *)(unaff_EDI + 4);
    *puVar3 = **(undefined4 **)(unaff_EDI + 4);
    return puVar3;
  }
  while (this != piVar4) {
    piVar6 = this;
    if (*(char *)((int)this + 0x15) == '\0') {
      piVar6 = (int *)this[2];
      if (*(char *)((int)piVar6 + 0x15) == '\0') {
        cVar1 = *(char *)(*piVar6 + 0x15);
        piVar2 = (int *)*piVar6;
        while (cVar1 == '\0') {
          cVar1 = *(char *)(*piVar2 + 0x15);
          piVar6 = piVar2;
          piVar2 = (int *)*piVar2;
        }
      }
      else {
        cVar1 = *(char *)(this[1] + 0x15);
        piVar5 = (int *)this[1];
        piVar2 = this;
        while ((piVar6 = piVar5, cVar1 == '\0' && (piVar2 == (int *)piVar6[2]))) {
          cVar1 = *(char *)(piVar6[1] + 0x15);
          piVar5 = (int *)piVar6[1];
          piVar2 = piVar6;
        }
      }
    }
    FUN_00410570(this,unaff_EDI,&param_1,this);
    this = piVar6;
  }
  *puVar3 = this;
  return puVar3;
}

// ===== 0x410570  FUN_00410570  (738 байт)
void __thiscall FUN_00410570(void *this,int param_1,undefined4 *param_2,int *param_3)

{
  int iVar1;
  int *_Memory;
  char *pcVar2;
  char *pcVar3;
  int *piVar4;
  undefined4 uVar5;
  int *piVar6;
  int *this_00;
  int *piVar7;
  bool bVar8;
  undefined1 local_50 [4];
  undefined1 local_4c;
  undefined4 local_3c;
  undefined4 local_38;
  undefined **local_34 [10];
  
  _Memory = param_3;
  if (*(char *)((int)param_3 + 0x15) != '\0') {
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
  FUN_004109e0(this,(int *)&param_3);
  piVar6 = (int *)*_Memory;
  piVar4 = _Memory + 2;
  piVar7 = _Memory;
  if (*(char *)((int)piVar6 + 0x15) == '\0') {
    if (*(char *)(*piVar4 + 0x15) != '\0') goto LAB_00410622;
    piVar4 = param_3 + 2;
    piVar7 = param_3;
  }
  piVar6 = (int *)*piVar4;
LAB_00410622:
  if (piVar7 == _Memory) {
    this_00 = (int *)_Memory[1];
    if (*(char *)((int)piVar6 + 0x15) == '\0') {
      piVar6[1] = (int)this_00;
    }
    if (*(int **)(*(int *)(param_1 + 4) + 4) == _Memory) {
      *(int **)(*(int *)(param_1 + 4) + 4) = piVar6;
    }
    else if ((int *)*this_00 == _Memory) {
      *this_00 = (int)piVar6;
    }
    else {
      this_00[2] = (int)piVar6;
    }
    if ((int *)**(int **)(param_1 + 4) == _Memory) {
      piVar4 = this_00;
      if (*(char *)((int)piVar6 + 0x15) == '\0') {
        piVar4 = (int *)FUN_00410960();
      }
      **(int **)(param_1 + 4) = (int)piVar4;
    }
    if (*(int **)(*(int *)(param_1 + 4) + 8) == _Memory) {
      if (*(char *)((int)piVar6 + 0x15) == '\0') {
        uVar5 = FUN_00410940();
        *(undefined4 *)(*(int *)(param_1 + 4) + 8) = uVar5;
      }
      else {
        *(int **)(*(int *)(param_1 + 4) + 8) = this_00;
      }
    }
  }
  else {
    *(int **)(*_Memory + 4) = piVar7;
    *piVar7 = *_Memory;
    this_00 = piVar7;
    if (piVar7 != (int *)_Memory[2]) {
      this_00 = (int *)piVar7[1];
      if (*(char *)((int)piVar6 + 0x15) == '\0') {
        piVar6[1] = (int)this_00;
      }
      *this_00 = (int)piVar6;
      *piVar4 = _Memory[2];
      *(int **)(_Memory[2] + 4) = piVar7;
    }
    if (*(int **)(*(int *)(param_1 + 4) + 4) == _Memory) {
      *(int **)(*(int *)(param_1 + 4) + 4) = piVar7;
    }
    else {
      piVar4 = (int *)_Memory[1];
      if ((int *)*piVar4 == _Memory) {
        *piVar4 = (int)piVar7;
      }
      else {
        piVar4[2] = (int)piVar7;
      }
    }
    piVar7[1] = _Memory[1];
    iVar1 = piVar7[5];
    *(char *)(piVar7 + 5) = (char)_Memory[5];
    *(char *)(_Memory + 5) = (char)iVar1;
  }
  if ((char)_Memory[5] == '\x01') {
    if (piVar6 != *(int **)(*(int *)(param_1 + 4) + 4)) {
      do {
        if ((char)piVar6[5] != '\x01') break;
        piVar4 = (int *)*this_00;
        if (piVar6 == piVar4) {
          piVar4 = (int *)this_00[2];
          if ((char)piVar4[5] == '\0') {
            *(undefined1 *)(piVar4 + 5) = 1;
            *(undefined1 *)(this_00 + 5) = 0;
            FUN_004108e0(this_00,param_1);
            piVar4 = (int *)this_00[2];
          }
          if (*(char *)((int)piVar4 + 0x15) == '\0') {
            if ((*(char *)(*piVar4 + 0x14) != '\x01') || (*(char *)(piVar4[2] + 0x14) != '\x01')) {
              if (*(char *)(piVar4[2] + 0x14) == '\x01') {
                *(undefined1 *)(*piVar4 + 0x14) = 1;
                *(undefined1 *)(piVar4 + 5) = 0;
                FUN_00410980(piVar4,param_1);
                piVar4 = (int *)this_00[2];
              }
              *(char *)(piVar4 + 5) = (char)this_00[5];
              *(undefined1 *)(this_00 + 5) = 1;
              *(undefined1 *)(piVar4[2] + 0x14) = 1;
              FUN_004108e0(this_00,param_1);
              break;
            }
LAB_004107b9:
            *(undefined1 *)(piVar4 + 5) = 0;
          }
        }
        else {
          if ((char)piVar4[5] == '\0') {
            *(undefined1 *)(piVar4 + 5) = 1;
            *(undefined1 *)(this_00 + 5) = 0;
            FUN_00410980(this_00,param_1);
            piVar4 = (int *)*this_00;
          }
          if (*(char *)((int)piVar4 + 0x15) == '\0') {
            if ((*(char *)(piVar4[2] + 0x14) == '\x01') && (*(char *)(*piVar4 + 0x14) == '\x01'))
            goto LAB_004107b9;
            if (*(char *)(*piVar4 + 0x14) == '\x01') {
              *(undefined1 *)(piVar4[2] + 0x14) = 1;
              *(undefined1 *)(piVar4 + 5) = 0;
              FUN_004108e0(piVar4,param_1);
              piVar4 = (int *)*this_00;
            }
            *(char *)(piVar4 + 5) = (char)this_00[5];
            *(undefined1 *)(this_00 + 5) = 1;
            *(undefined1 *)(*piVar4 + 0x14) = 1;
            FUN_00410980(this_00,param_1);
            break;
          }
        }
        bVar8 = this_00 != *(int **)(*(int *)(param_1 + 4) + 4);
        piVar6 = this_00;
        this_00 = (int *)this_00[1];
      } while (bVar8);
    }
    *(undefined1 *)(piVar6 + 5) = 1;
  }
  if ((int *)_Memory[3] != (int *)0x0) {
    (**(code **)(*(int *)_Memory[3] + 4))();
  }
  _Memory[3] = 0;
  _free(_Memory);
  if (*(int *)(param_1 + 8) != 0) {
    *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + -1;
  }
  *param_2 = param_3;
  return;
}

// ===== 0x410860  FUN_00410860  (57 байт)
void FUN_00410860(void)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(0x18);
  if (puVar1 != (undefined4 *)0x0) {
    *puVar1 = 0;
  }
  if (puVar1 + 1 != (undefined4 *)0x0) {
    puVar1[1] = 0;
  }
  if (puVar1 + 2 != (undefined4 *)0x0) {
    puVar1[2] = 0;
  }
  *(undefined1 *)(puVar1 + 5) = 1;
  *(undefined1 *)((int)puVar1 + 0x15) = 0;
  return;
}

// ===== 0x4108a0  FUN_004108a0  (60 байт)
void FUN_004108a0(int *param_1)

{
  char cVar1;
  int *piVar2;
  
  cVar1 = *(char *)((int)param_1 + 0x15);
  while (cVar1 == '\0') {
    FUN_004108a0((int *)param_1[2]);
    piVar2 = (int *)*param_1;
    FUN_00410af0();
    _free(param_1);
    param_1 = piVar2;
    cVar1 = *(char *)((int)piVar2 + 0x15);
  }
  return;
}

// ===== 0x4108e0  FUN_004108e0  (81 байт)
void __thiscall FUN_004108e0(void *this,int param_1)

{
  int *piVar1;
  int *piVar2;
  
  piVar1 = *(int **)((int)this + 8);
  *(int *)((int)this + 8) = *piVar1;
  if (*(char *)(*piVar1 + 0x15) == '\0') {
    *(void **)(*piVar1 + 4) = this;
  }
  piVar1[1] = *(int *)((int)this + 4);
  if (this == *(void **)(*(int *)(param_1 + 4) + 4)) {
    *(int **)(*(int *)(param_1 + 4) + 4) = piVar1;
    *piVar1 = (int)this;
    *(int **)((int)this + 4) = piVar1;
    return;
  }
  piVar2 = *(int **)((int)this + 4);
  if (this == (void *)*piVar2) {
    *piVar2 = (int)piVar1;
    *piVar1 = (int)this;
    *(int **)((int)this + 4) = piVar1;
    return;
  }
  piVar2[2] = (int)piVar1;
  *piVar1 = (int)this;
  *(int **)((int)this + 4) = piVar1;
  return;
}

// ===== 0x410940  FUN_00410940  (29 байт)
void FUN_00410940(void)

{
  char cVar1;
  int iVar2;
  int in_EAX;
  
  iVar2 = *(int *)(in_EAX + 8);
  cVar1 = *(char *)(iVar2 + 0x15);
  while (cVar1 == '\0') {
    iVar2 = *(int *)(iVar2 + 8);
    cVar1 = *(char *)(iVar2 + 0x15);
  }
  return;
}

// ===== 0x410960  FUN_00410960  (28 байт)
void FUN_00410960(void)

{
  char cVar1;
  int *piVar2;
  int *in_EAX;
  
  piVar2 = (int *)*in_EAX;
  cVar1 = *(char *)((int)piVar2 + 0x15);
  while (cVar1 == '\0') {
    piVar2 = (int *)*piVar2;
    cVar1 = *(char *)((int)piVar2 + 0x15);
  }
  return;
}

// ===== 0x410980  FUN_00410980  (85 байт)
void __thiscall FUN_00410980(void *this,int param_1)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = *(int *)this;
  *(undefined4 *)this = *(undefined4 *)(iVar1 + 8);
  if (*(char *)(*(int *)(iVar1 + 8) + 0x15) == '\0') {
    *(void **)(*(int *)(iVar1 + 8) + 4) = this;
  }
  *(undefined4 *)(iVar1 + 4) = *(undefined4 *)((int)this + 4);
  if (this == *(void **)(*(int *)(param_1 + 4) + 4)) {
    *(int *)(*(int *)(param_1 + 4) + 4) = iVar1;
    *(void **)(iVar1 + 8) = this;
    *(int *)((int)this + 4) = iVar1;
    return;
  }
  piVar2 = *(int **)((int)this + 4);
  if (this == (void *)piVar2[2]) {
    piVar2[2] = iVar1;
    *(void **)(iVar1 + 8) = this;
    *(int *)((int)this + 4) = iVar1;
    return;
  }
  *piVar2 = iVar1;
  *(void **)(iVar1 + 8) = this;
  *(int *)((int)this + 4) = iVar1;
  return;
}

// ===== 0x4109e0  FUN_004109e0  (87 байт)
void __fastcall FUN_004109e0(undefined4 param_1,int *param_2)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  
  iVar2 = *param_2;
  if (*(char *)(iVar2 + 0x15) == '\0') {
    piVar3 = *(int **)(iVar2 + 8);
    if (*(char *)((int)piVar3 + 0x15) == '\0') {
      cVar1 = *(char *)(*piVar3 + 0x15);
      piVar4 = (int *)*piVar3;
      while (cVar1 == '\0') {
        cVar1 = *(char *)(*piVar4 + 0x15);
        piVar3 = piVar4;
        piVar4 = (int *)*piVar4;
      }
      *param_2 = (int)piVar3;
      return;
    }
    iVar2 = *(int *)(iVar2 + 4);
    cVar1 = *(char *)(iVar2 + 0x15);
    while ((cVar1 == '\0' && (*param_2 == *(int *)(iVar2 + 8)))) {
      *param_2 = iVar2;
      iVar2 = *(int *)(iVar2 + 4);
      cVar1 = *(char *)(iVar2 + 0x15);
    }
    *param_2 = iVar2;
  }
  return;
}

// ===== 0x410a40  App::allocate  (167 байт)  [high: src/app/App_main_loop_window.cpp:2314 — 0x410210 → создание 0xa8 байт с вызовом 0x40eb00 и vtable 0x4e6e80]
void App::allocate(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  undefined4 *puVar1;
  undefined4 *unaff_EBX;
  
  puVar1 = operator_new(0xa8);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    App::initSubsystems(puVar1,(undefined4 *)*param_1,*param_2,(undefined4 *)*param_3);
    *puVar1 = &PTR_FUN_004e6e80;
    puVar1[0x28] = 0;
  }
  *unaff_EBX = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return;
}

// ===== 0x410af0  FUN_00410af0  (20 байт)
void FUN_00410af0(void)

{
  int unaff_ESI;
  
  if (*(int **)(unaff_ESI + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_ESI + 0xc) + 4))();
  }
  *(undefined4 *)(unaff_ESI + 0xc) = 0;
  return;
}

// ===== 0x410b10  FUN_00410b10  (20 байт)
void __fastcall FUN_00410b10(int param_1)

{
  *(int *)(param_1 + 0xa0) = *(int *)(param_1 + 0xa0) + 1;
  return;
}

// ===== 0x410b30  FUN_00410b30  (48 байт)
void __fastcall FUN_00410b30(void *param_1)

{
  *(int *)((int)param_1 + 0xa0) = *(int *)((int)param_1 + 0xa0) + -1;
  if ((*(int *)((int)param_1 + 0xa0) == 0) && (param_1 != (void *)0x0)) {
    FUN_00410b60();
    _free(param_1);
  }
  return;
}

// ===== 0x410b60  FUN_00410b60  (7 байт)
void FUN_00410b60(void)

{
  undefined4 *in_EAX;
  
  FUN_0040f7e0(in_EAX);
  return;
}

// ===== 0x410b70  FUN_00410b70  (233 байт)
int * __thiscall FUN_00410b70(void *this,undefined4 *param_1)

{
  int iVar1;
  int *piVar2;
  int **ppiVar3;
  int *piVar4;
  int *local_18;
  int *local_14;
  void *local_10;
  
  local_10 = this;
  local_18 = (int *)0x0;
  *(undefined4 *)this = 0;
  local_4._0_1_ = 1;
  local_4._1_3_ = 0;
  if (param_1 == (undefined4 *)0x0) {
    local_18 = (int *)0x0;
    ppiVar3 = &local_18;
    piVar4 = (int *)0x2;
  }
  else {
    local_14 = (int *)&stack0xffffffd8;
    ppiVar3 = (int **)FUN_00413db0((int *)&local_14,param_1);
    piVar4 = (int *)0x1;
    local_18 = (int *)0x1;
    if (*ppiVar3 != (int *)0x0) {
      (**(code **)**ppiVar3)();
    }
    if (*(int **)this != (int *)0x0) {
      (**(code **)(**(int **)this + 4))();
    }
  }
  *(int **)this = *ppiVar3;
  piVar2 = local_18;
  if ((((uint)piVar4 & 2) != 0) &&
     (piVar4 = (int *)((uint)piVar4 & 0xfffffffd), piVar2 = piVar4, local_18 != (int *)0x0)) {
    iVar1 = *local_18;
    local_18 = piVar4;
    (**(code **)(iVar1 + 4))();
    piVar2 = local_18;
  }
  local_18 = piVar2;
  if ((((uint)piVar4 & 1) != 0) && (local_14 != (int *)0x0)) {
    (**(code **)(*local_14 + 4))();
  }
  return this;
}

// ===== 0x410c60  FUN_00410c60  (145 байт)
int * __thiscall FUN_00410c60(void *this,int *param_1)

{
  int *piVar1;
  
  *(undefined4 *)this = 0;
  piVar1 = FUN_00413db0((int *)&param_1,(undefined4 *)*param_1);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if (*(int **)this != (int *)0x0) {
    (**(code **)(**(int **)this + 4))();
  }
  *(int *)this = *piVar1;
  if (param_1 != (int *)0x0) {
    (**(code **)(*param_1 + 4))();
  }
  return this;
}

// ===== 0x410d00  FUN_00410d00  (38 байт)
void __thiscall FUN_00410d00(void *this,undefined4 *param_1)

{
  FUN_004137e0(*(undefined4 **)this,(undefined4 *)*param_1);
  return;
}

// ===== 0x410d30  FUN_00410d30  (103 байт)
undefined4 * FUN_00410d30(undefined4 *param_1,undefined4 *param_2)

{
  
  *param_1 = &PTR_LAB_004e6e34;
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

// ===== 0x410da0  KeyBindingsXml::onElement  (478 байт)  [high: src/app/App_main_loop_window.cpp:2476 — Обработка key или shortcut/function; 0x4110c0 либо 0x4111f0 → 0x4112c0]
/* WARNING: Heritage AFTER dead removal. Example location: s0xffffffc8 : 0x00410f4b */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void __thiscall KeyBindingsXml::onElement(void *this,undefined4 *param_1,int *param_2)

{
  bool bVar1;
  undefined4 *puVar2;
  int *piVar3;
  undefined4 *puVar4;
  uint uVar5;
  int in_stack_ffffffcc;
  int *local_1c;
  
  bVar1 = wstring_equals(param_1,STR_key);
  if (bVar1) {
    (**(code **)(*param_2 + 0x14))();
    local_4._0_1_ = 2;
    if (local_1c != (int *)0x0) {
      puVar2 = (undefined4 *)(**(code **)(*param_2 + 0x14))();
      puVar2 = (undefined4 *)*puVar2;
      local_4._0_1_ = 4;
      piVar3 = (int *)FUN_004139f0(local_1c);
      local_4._0_1_ = 3;
      KeyBindings::registerKey(*(int *)((int)this + 4),piVar3,puVar2);
      local_4._0_1_ = 2;
      if (&stack0x00000000 != (undefined1 *)0x2c) {
        (*(code *)puVar2[1])();
      }
    }
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
      return;
    }
  }
  else {
    bVar1 = wstring_equals(param_1,STR_shortcut);
    if (bVar1) {
      puVar2 = STR_function;
      (**(code **)(*param_2 + 0x14))();
      puVar4 = (undefined4 *)(**(code **)(*param_2 + 0x14))(&stack0xffffffdc);
      local_4._0_1_ = 7;
      uVar5 = KeyBindings::requireKeyCode((undefined4 *)*puVar4);
      local_4._0_1_ = 8;
      KeyBindings::bindFunction(*(int *)((int)this + 4),uVar5,puVar2);
      local_4._0_1_ = 5;
      if (&stack0x00000000 != (undefined1 *)0x38) {
        (*(code *)0x44c6c985)();
      }
      if (&stack0x00000000 != (undefined1 *)0x34) {
        (**(code **)(in_stack_ffffffcc + 4))();
      }
    }
  }
  return;
}

// ===== 0x410f80  KeyBindings::loadXml  (218 байт)  [medium: src/app/App_main_loop_window.cpp:2534 — 0x40eb00 передаёт результат 0x4102c0; XML parser 0x418230 и новый обработчик 0x4118c0]
void KeyBindings::loadXml(int *param_1,int *param_2)

{
  int *piVar1;
  int *local_20;
  int *local_1c;
  int *local_18;
  undefined1 *local_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_00495ed0;
  pvStack_10 = ExceptionList;
  local_14 = &stack0xffffffcc;
  local_8 = 0;
  FUN_00418230(&local_1c);
  local_8._0_1_ = 1;
  local_20 = param_1;
  piVar1 = (int *)FUN_004118c0(&local_20);
  piVar1 = (int *)*piVar1;
  local_8._0_1_ = 2;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_8._0_1_ = 4;
  if (param_1 != (int *)0x0) {
    (**(code **)(*param_1 + 4))();
  }
  local_20 = (int *)&stack0xffffffc8;
  (**(code **)(*local_1c + 0xc))();
  (**(code **)(*param_2 + 0x14))();
  local_20 = (int *)&stack0xffffffb8;
  local_8._0_1_ = 6;
  FUN_00417e60((int *)&local_20,local_18,(void *)0x0);
  local_8._0_1_ = 7;
  (**(code **)(*local_1c + 0x10))();
  local_8 = CONCAT31(local_8._1_3_,6);
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
    FUN_0041106f();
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

// ===== 0x41105a  FUN_0041105a  (18 байт)
undefined * Catch_0041105a(void)

{
  int unaff_EBP;
  
  FUN_004352d0(*(undefined4 *)(unaff_EBP + 0x10));
  return &DAT_41106c;
}

// ===== 0x41106f  FUN_0041106f  (76 байт)
void FUN_0041106f(void)

{
  int unaff_EBP;
  int *unaff_ESI;
  
  *(undefined4 *)(unaff_EBP + -4) = 4;
  if (*(int **)(unaff_EBP + -0x14) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_EBP + -0x14) + 4))();
  }
  *(undefined4 *)(unaff_EBP + -0x14) = 0;
  *(undefined1 *)(unaff_EBP + -4) = 1;
  if (unaff_ESI != (int *)0x0) {
    (**(code **)(*unaff_ESI + 4))();
  }
  *(undefined1 *)(unaff_EBP + -4) = 0;
  if (*(int **)(unaff_EBP + -0x18) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_EBP + -0x18) + 4))();
  }
  return;
}

// ===== 0x4110c0  KeyBindings::registerKey  (294 байт)  [high: src/app/App_main_loop_window.cpp:2627 — Ветка key из 0x410da0: индекс в массиве +8 и обратный поиск в дереве +0x14]
void KeyBindings::registerKey(int param_1,int *param_2,undefined4 *param_3)

{
  int iVar1;
  int *piVar2;
  undefined1 uVar3;
  int *piVar4;
  undefined4 *puVar5;
  
  piVar2 = param_2;
  local_4._1_3_ = 0;
  while( true ) {
    puVar5 = param_3;
    local_4._0_1_ = 0;
    if ((*(int *)(param_1 + 8) != 0) &&
       (piVar2 < (int *)(*(int *)(param_1 + 0xc) - *(int *)(param_1 + 8) >> 2))) break;
    param_2 = (int *)0x0;
    iVar1 = *(int *)(param_1 + 8);
    local_4._0_1_ = 1;
    uVar3 = (undefined1)local_4;
    local_4._0_1_ = 1;
    if ((iVar1 == 0) ||
       ((uint)(*(int *)(param_1 + 0x10) - iVar1 >> 2) <=
        (uint)(*(int *)(param_1 + 0xc) - iVar1 >> 2))) {
      local_4._0_1_ = uVar3;
      FUN_0040db40(param_1 + 4,*(int **)(param_1 + 0xc),(void *)0x1,(int *)&param_2);
    }
    else {
      piVar4 = *(int **)(param_1 + 0xc);
      FUN_0040e7c0((void *)0x1,piVar4,(int *)&param_2);
      *(int **)(param_1 + 0xc) = piVar4 + 1;
    }
  }
  iVar1 = *(int *)(param_1 + 8);
  if (param_3 != (undefined4 *)0x0) {
    (**(code **)*param_3)();
  }
  piVar4 = *(int **)(iVar1 + (int)piVar2 * 4);
  if (piVar4 != (int *)0x0) {
    (**(code **)(*piVar4 + 4))();
  }
  param_2 = (int *)&stack0xffffffe0;
  *(undefined4 **)(iVar1 + (int)piVar2 * 4) = puVar5;
  piVar4 = FUN_00410b70(&param_2,puVar5);
  local_4._0_1_ = 2;
  puVar5 = (undefined4 *)FUN_004113f0(param_1 + 0x14,piVar4);
  *puVar5 = piVar2;
  if (param_2 != (int *)0x0) {
    (**(code **)(*param_2 + 4))();
  }
  return;
}

// ===== 0x4111f0  KeyBindings::requireKeyCode  (207 байт)  [high: src/app/App_main_loop_window.cpp:2681 — Ветка shortcut из 0x410da0; поиск 0x411780 и исключение при совпадении с концом +0x18; возвращает слово [4]]
undefined4 KeyBindings::requireKeyCode(undefined4 *param_1)

{
  undefined4 *puVar1;
  bool bVar2;
  int *piVar3;
  undefined4 **ppuVar4;
  int unaff_EDI;
  int *local_18;
  undefined4 *local_14;
  undefined4 *local_10;
  
  local_10 = (undefined4 *)&stack0xffffffdc;
  piVar3 = FUN_00410b70(&local_18,param_1);
  local_14 = FUN_00411780();
  if (local_14 != *(undefined4 **)(unaff_EDI + 0x18)) {
    local_10 = (undefined4 *)&stack0xffffffd8;
    bVar2 = FUN_004137e0((undefined4 *)*piVar3,(undefined4 *)local_14[3]);
    if (!bVar2) {
      ppuVar4 = &local_14;
      goto LAB_0041127a;
    }
  }
  local_10 = *(undefined4 **)(unaff_EDI + 0x18);
  ppuVar4 = &local_10;
LAB_0041127a:
  puVar1 = *ppuVar4;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  local_18 = (int *)0x0;
  if (puVar1 == *(undefined4 **)(unaff_EDI + 0x18)) {
    local_10 = (undefined4 *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_10,&DAT_4f7ebc);
  }
  return puVar1[4];
}

// ===== 0x4112c0  KeyBindings::bindFunction  (239 байт)  [high: src/app/App_main_loop_window.cpp:2721 — Получает индекс из 0x4111f0 в 0x410da0; расширяет массив +0x24 и заменяет ссылку по индексу]
void KeyBindings::bindFunction(int param_1,uint param_2,undefined4 *param_3)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  uint uVar4;
  undefined4 *puVar5;
  undefined1 uVar6;
  
  uVar4 = param_2;
  uStack_3 = 0;
  while( true ) {
    puVar5 = param_3;
    if ((*(int *)(param_1 + 0x24) != 0) &&
       (uVar4 < (uint)(*(int *)(param_1 + 0x28) - *(int *)(param_1 + 0x24) >> 2))) break;
    param_2 = 0;
    iVar1 = *(int *)(param_1 + 0x24);
    uVar6 = local_4;
    if ((iVar1 == 0) ||
       ((uint)(*(int *)(param_1 + 0x2c) - iVar1 >> 2) <=
        (uint)(*(int *)(param_1 + 0x28) - iVar1 >> 2))) {
      FUN_0040db40(param_1 + 0x20,*(int **)(param_1 + 0x28),(void *)0x1,(int *)&param_2);
    }
    else {
      piVar2 = *(int **)(param_1 + 0x28);
      FUN_0040e7c0((void *)0x1,piVar2,(int *)&param_2);
      *(int **)(param_1 + 0x28) = piVar2 + 1;
    }
  }
  piVar2 = (int *)(*(int *)(param_1 + 0x24) + uVar4 * 4);
  if (param_3 != (undefined4 *)0x0) {
    (**(code **)*param_3)();
  }
  piVar3 = (int *)*piVar2;
  if (piVar3 != (int *)0x0) {
    (**(code **)(*piVar3 + 4))();
  }
  *piVar2 = (int)puVar5;
  return;
}

// ===== 0x4113b0  FUN_004113b0  (58 байт)
void __fastcall FUN_004113b0(int param_1)

{
  undefined4 *puVar1;
  uint unaff_ESI;
  int *unaff_EDI;
  
  if ((*(int *)(param_1 + 0x24) != 0) &&
     (unaff_ESI < (uint)(*(int *)(param_1 + 0x28) - *(int *)(param_1 + 0x24) >> 2))) {
    puVar1 = *(undefined4 **)(*(int *)(param_1 + 0x24) + unaff_ESI * 4);
    *unaff_EDI = (int)puVar1;
    if (puVar1 != (undefined4 *)0x0) {
      (**(code **)*puVar1)(0);
    }
    return;
  }
  *unaff_EDI = 0;
  return;
}

// ===== 0x4113f0  FUN_004113f0  (120 байт)
int FUN_004113f0(int param_1,int *param_2)

{
  int iVar1;
  int *piVar2;
  int *local_1c;
  undefined4 local_18;
  undefined4 local_14 [2];
  
  FUN_00410c60(&local_1c,param_2);
  local_18 = 0;
  piVar2 = FUN_00411470(param_1,local_14);
  iVar1 = *piVar2;
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  return iVar1 + 0x10;
}

// ===== 0x411470  FUN_00411470  (205 байт)
undefined4 * FUN_00411470(int param_1,undefined4 *param_2)

{
  undefined4 *this;
  undefined4 *puVar1;
  char cVar2;
  undefined4 *puVar3;
  undefined4 *unaff_EBX;
  undefined4 *puVar4;
  char local_4;
  
  puVar1 = param_2;
  puVar3 = (undefined4 *)(*(undefined4 **)(param_1 + 4))[1];
  cVar2 = *(char *)((int)puVar3 + 0x15);
  local_4 = '\x01';
  this = *(undefined4 **)(param_1 + 4);
  while (cVar2 == '\0') {
    local_4 = FUN_00410d00(unaff_EBX,puVar3 + 3);
    if (local_4 == '\0') {
      puVar4 = (undefined4 *)puVar3[2];
    }
    else {
      puVar4 = (undefined4 *)*puVar3;
    }
    this = puVar3;
    puVar3 = puVar4;
    cVar2 = *(char *)((int)puVar4 + 0x15);
  }
  param_2 = this;
  if (local_4 != '\0') {
    if (this == (undefined4 *)**(int **)(param_1 + 4)) {
      puVar3 = (undefined4 *)FUN_00411540(this,param_1,&param_1,'\x01',unaff_EBX);
      *puVar1 = *puVar3;
      *(undefined1 *)(puVar1 + 1) = 1;
      return puVar1;
    }
    FUN_00411860(param_1,(int *)&param_2);
  }
  puVar3 = param_2;
  cVar2 = FUN_00410d00(param_2 + 3,unaff_EBX);
  if (cVar2 != '\0') {
    puVar3 = (undefined4 *)FUN_00411540(this,param_1,&param_1,local_4,unaff_EBX);
    *puVar1 = *puVar3;
    *(undefined1 *)(puVar1 + 1) = 1;
    return puVar1;
  }
  *puVar1 = puVar3;
  *(undefined1 *)(puVar1 + 1) = 0;
  return puVar1;
}

// ===== 0x411540  FUN_00411540  (568 байт)
void __thiscall FUN_00411540(void *this,int param_1,undefined4 *param_2,char param_3,void *param_4)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  int *piVar4;
  int iVar5;
  int *piVar6;
  int *piVar7;
  int *piVar8;
  int *piVar9;
  undefined1 local_50 [4];
  undefined1 local_4c;
  undefined4 local_3c;
  undefined4 local_38;
  undefined **local_34 [10];
  
  if (0x1ffffffd < *(uint *)(param_1 + 8)) {
    local_38 = 0xf;
    local_3c = 0;
    local_4c = 0;
    pcVar2 = "map/set<T> too long";
    do {
      pcVar3 = pcVar2;
      pcVar2 = pcVar3 + 1;
    } while (*pcVar3 != '\0');
    FUN_00404530(local_50,(undefined4 *)"map/set<T> too long",(uint)(pcVar3 + -0x4e6e5c));
    FUN_00403fa0(local_34,local_50);
    local_34[0] = &PTR_FUN_004e5c64;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_34,&DAT_4f7ff4);
  }
  piVar4 = FUN_004117c0(param_4,param_1,*(undefined4 *)(param_1 + 4),this,
                        *(undefined4 *)(param_1 + 4),0);
  *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + 1;
  if (this == *(void **)(param_1 + 4)) {
    *(int **)((int)*(void **)(param_1 + 4) + 4) = piVar4;
    **(undefined4 **)(param_1 + 4) = piVar4;
    iVar5 = *(int *)(param_1 + 4);
  }
  else {
    if (param_3 != '\0') {
      *(int **)this = piVar4;
      if (this == (void *)**(int **)(param_1 + 4)) {
        **(int **)(param_1 + 4) = (int)piVar4;
      }
      goto LAB_0041161d;
    }
    *(int **)((int)this + 8) = piVar4;
    iVar5 = *(int *)(param_1 + 4);
    if (this != *(void **)(iVar5 + 8)) goto LAB_0041161d;
  }
  *(int **)(iVar5 + 8) = piVar4;
LAB_0041161d:
  cVar1 = *(char *)(piVar4[1] + 0x14);
  piVar9 = piVar4;
  do {
    if (cVar1 != '\0') {
      *(undefined1 *)(*(int *)(*(int *)(param_1 + 4) + 4) + 0x14) = 1;
      *param_2 = piVar4;
      return;
    }
    piVar6 = piVar9 + 1;
    piVar7 = (int *)*piVar6;
    piVar8 = *(int **)piVar7[1];
    if (piVar7 == piVar8) {
      iVar5 = ((undefined4 *)piVar7[1])[2];
      if (*(char *)(iVar5 + 0x14) == '\0') {
        *(undefined1 *)(piVar7 + 5) = 1;
        *(undefined1 *)(iVar5 + 0x14) = 1;
        *(undefined1 *)(*(int *)(*piVar6 + 4) + 0x14) = 0;
        piVar9 = *(int **)(*piVar6 + 4);
      }
      else {
        if (piVar9 == (int *)piVar7[2]) {
          FUN_004108e0(piVar7,param_1);
          piVar9 = piVar7;
        }
        *(undefined1 *)(piVar9[1] + 0x14) = 1;
        *(undefined1 *)(*(int *)(piVar9[1] + 4) + 0x14) = 0;
        piVar7 = *(int **)(piVar9[1] + 4);
        piVar8 = (int *)*piVar7;
        *piVar7 = piVar8[2];
        if (*(char *)(piVar8[2] + 0x15) == '\0') {
          *(int **)(piVar8[2] + 4) = piVar7;
        }
        piVar8[1] = piVar7[1];
        if (piVar7 == *(int **)(*(int *)(param_1 + 4) + 4)) {
          *(int **)(*(int *)(param_1 + 4) + 4) = piVar8;
          piVar8[2] = (int)piVar7;
        }
        else {
          piVar6 = (int *)piVar7[1];
          if (piVar7 == (int *)piVar6[2]) {
            piVar6[2] = (int)piVar8;
            piVar8[2] = (int)piVar7;
          }
          else {
            *piVar6 = (int)piVar8;
            piVar8[2] = (int)piVar7;
          }
        }
LAB_0041173c:
        piVar7[1] = (int)piVar8;
      }
    }
    else {
      if ((char)piVar8[5] != '\0') {
        if (piVar9 == (int *)*piVar7) {
          FUN_00410980(piVar7,param_1);
          piVar9 = piVar7;
        }
        *(undefined1 *)(piVar9[1] + 0x14) = 1;
        *(undefined1 *)(*(int *)(piVar9[1] + 4) + 0x14) = 0;
        piVar7 = *(int **)(piVar9[1] + 4);
        piVar8 = (int *)piVar7[2];
        piVar7[2] = *piVar8;
        if (*(char *)(*piVar8 + 0x15) == '\0') {
          *(int **)(*piVar8 + 4) = piVar7;
        }
        piVar8[1] = piVar7[1];
        if (piVar7 == *(int **)(*(int *)(param_1 + 4) + 4)) {
          *(int **)(*(int *)(param_1 + 4) + 4) = piVar8;
        }
        else {
          piVar6 = (int *)piVar7[1];
          if (piVar7 == (int *)*piVar6) {
            *piVar6 = (int)piVar8;
          }
          else {
            piVar6[2] = (int)piVar8;
          }
        }
        *piVar8 = (int)piVar7;
        goto LAB_0041173c;
      }
      *(undefined1 *)(piVar7 + 5) = 1;
      *(undefined1 *)(piVar8 + 5) = 1;
      *(undefined1 *)(*(int *)(*piVar6 + 4) + 0x14) = 0;
      piVar9 = *(int **)(*piVar6 + 4);
    }
    cVar1 = *(char *)(piVar9[1] + 0x14);
  } while( true );
}

// ===== 0x411780  FUN_00411780  (51 байт)
undefined4 * FUN_00411780(void)

{
  undefined4 *puVar1;
  char cVar2;
  int in_EAX;
  undefined4 *unaff_EBX;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  puVar4 = (undefined4 *)(*(undefined4 **)(in_EAX + 4))[1];
  cVar2 = *(char *)((int)puVar4 + 0x15);
  puVar1 = *(undefined4 **)(in_EAX + 4);
  while (cVar2 == '\0') {
    cVar2 = FUN_00410d00(puVar4 + 3,unaff_EBX);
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

// ===== 0x4117c0  FUN_004117c0  (133 байт)
undefined4 * __thiscall
FUN_004117c0(void *this,undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
            undefined1 param_5)

{
  undefined4 *puVar1;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00495e91;
  local_10 = ExceptionList;
  puVar1 = operator_new(0x18);
  local_8 = 1;
  if (puVar1 != (undefined4 *)0x0) {
    puVar1[1] = param_3;
    *puVar1 = param_2;
    puVar1[2] = param_4;
    FUN_00410c60(puVar1 + 3,this);
    puVar1[4] = *(undefined4 *)((int)this + 4);
    *(undefined1 *)(puVar1 + 5) = param_5;
    *(undefined1 *)((int)puVar1 + 0x15) = 0;
  }
  return puVar1;
}

// ===== 0x411845  FUN_00411845  (21 байт)
void Catch_00411845(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x411860  FUN_00411860  (93 байт)
void __fastcall FUN_00411860(undefined4 param_1,int *param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  
  piVar4 = (int *)*param_2;
  if (*(char *)((int)piVar4 + 0x15) != '\0') {
    *param_2 = piVar4[2];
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
    *param_2 = iVar2;
    return;
  }
  piVar4 = (int *)piVar4[1];
  if (*(char *)((int)piVar4 + 0x15) == '\0') {
    do {
      if (*param_2 != *piVar4) break;
      *param_2 = (int)piVar4;
      piVar4 = (int *)piVar4[1];
    } while (*(char *)((int)piVar4 + 0x15) == '\0');
    if (*(char *)((int)piVar4 + 0x15) == '\0') {
      *param_2 = (int)piVar4;
    }
  }
  return;
}

// ===== 0x4118c0  FUN_004118c0  (129 байт)
void FUN_004118c0(undefined4 *param_1)

{
  undefined4 *puVar1;
  undefined4 *unaff_EBX;
  
  puVar1 = operator_new(0xc);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    FUN_00410d30(puVar1,(undefined4 *)*param_1);
    *puVar1 = &PTR_FUN_004e6e0c;
    puVar1[2] = 0;
  }
  *unaff_EBX = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return;
}

// ===== 0x411950  FUN_00411950  (26 байт)
void FUN_00411950(void)

{
  undefined4 *puVar1;
  int in_EAX;
  int *unaff_ESI;
  
  puVar1 = *(undefined4 **)(in_EAX + 0xc);
  *unaff_ESI = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)(0);
  }
  return;
}

// ===== 0x411970  AppMetadataXml::onElement  (348 байт)  [medium: src/app/App_main_loop_window.cpp:3152 — Ветви title и appdata; читает атрибуты через виртуальный +0x14]
/* WARNING: Heritage AFTER dead removal. Example location: s0xffffffdc : 0x00411ab2 */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void __thiscall AppMetadataXml::onElement(void *this,undefined4 *param_1,int *param_2)

{
  bool bVar1;
  int *piVar2;
  int *unaff_EBP;
  int in_stack_ffffffdc;
  
  bVar1 = FUN_00413840(param_1,(ushort *)L"title");
  if (bVar1) {
    piVar2 = (int *)(**(code **)(*param_2 + 0x14))();
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    if (*(int **)((int)this + 4) != (int *)0x0) {
      (**(code **)(**(int **)((int)this + 4) + 4))();
    }
    *(int *)((int)this + 4) = *piVar2;
  }
  else {
    bVar1 = FUN_00413840(param_1,(ushort *)L"appdata");
    if (!bVar1) {
      return;
    }
    piVar2 = (int *)(**(code **)(*param_2 + 0x14))();
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    if (*(int **)((int)this + 8) != (int *)0x0) {
      (**(code **)(**(int **)((int)this + 8) + 4))();
    }
    *(int *)((int)this + 8) = *piVar2;
    if (unaff_EBP != (int *)0x0) {
      (**(code **)(*unaff_EBP + 4))();
    }
    piVar2 = (int *)(**(code **)(*param_2 + 0x14))(&stack0xffffffe8);
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    if (*(int **)((int)this + 0xc) != (int *)0x0) {
      (**(code **)(**(int **)((int)this + 0xc) + 4))();
    }
    *(int *)((int)this + 0xc) = *piVar2;
  }
  if (&stack0x00000000 != &DAT_000024) {
    (**(code **)(in_stack_ffffffdc + 4))();
  }
  return;
}

// ===== 0x411ad0  App::postQuit  (17 байт)  [high: src/app/App_main_loop_window.cpp:3206 — 0x40f7d0 → 0x41b450 и PostQuitMessage(param_1)]
void __cdecl App::postQuit(int param_1)

{
  FUN_0041b450();
  PostQuitMessage(param_1);
  return;
}

// ===== 0x411af0  FUN_00411af0  (291 байт)
void FUN_00411af0(int *param_1)

{
  int *piVar1;
  int *piVar2;
  int *local_24;
  int *local_20;
  int *local_1c;
  int *local_18;
  undefined1 *local_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_00495e70;
  pvStack_10 = ExceptionList;
  local_14 = &stack0xffffffc8;
  local_18 = (int *)0x0;
  local_8._0_1_ = 3;
  local_8._1_3_ = 0;
  piVar2 = (int *)(**(code **)(*param_1 + 0x28))();
  local_8._0_1_ = 4;
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  local_18 = (int *)*piVar2;
  local_8 = CONCAT31(local_8._1_3_,3);
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  local_8._0_1_ = 6;
  local_8._1_3_ = 0;
  FUN_00418230(&local_20);
  local_8._0_1_ = 7;
  piVar2 = (int *)FUN_00412830((undefined4 *)&stack0x0000000c);
  piVar2 = (int *)*piVar2;
  local_8._0_1_ = 8;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  local_8._0_1_ = 10;
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  (**(code **)(*local_20 + 0xc))();
  piVar1 = local_18;
  FUN_00417e60((int *)&local_1c,local_18,(void *)0x0);
  local_8._0_1_ = 0xb;
  (**(code **)(*local_20 + 0x10))();
  local_8._0_1_ = 10;
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  local_1c = (int *)0x0;
  local_8._0_1_ = 7;
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  local_8 = CONCAT31(local_8._1_3_,6);
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
    FUN_00411c2a();
    return;
  }
  local_8 = 1;
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
    return;
  }
  return;
}

// ===== 0x411c13  FUN_00411c13  (18 байт)
undefined * Catch_00411c13(void)

{
  int unaff_EBP;
  
  FUN_004352d0(*(undefined4 *)(unaff_EBP + 0xc));
  return &DAT_411c25;
}

// ===== 0x411c2a  FUN_00411c2a  (52 байт)
void FUN_00411c2a(void)

{
  int *unaff_EBX;
  int unaff_EBP;
  int *unaff_EDI;
  
  *(undefined4 *)(unaff_EBP + -4) = 1;
  if (unaff_EBX != unaff_EDI) {
    (**(code **)(*unaff_EBX + 4))();
    return;
  }
  return;
}

// ===== 0x411c4d  FUN_00411c4d  (25 байт)
undefined * Catch_00411c4d(void)

{
  int unaff_EBP;
  
  *(undefined1 **)(unaff_EBP + -0x28) = &stack0xfffffffc;
  GameOptions::writeXml(*(void **)(unaff_EBP + 0x10),*(int **)(unaff_EBP + 8));
  return &DAT_411c66;
}

// ===== 0x411c90  FUN_00411c90  (30 байт)
void FUN_00411c90(void)

{
  undefined4 *unaff_ESI;
  
  FUN_004198f0(unaff_ESI);
  *unaff_ESI = &PTR_FUN_004e6d44;
  unaff_ESI[1] = 0;
  unaff_ESI[0x42] = 0;
  *(undefined1 *)(unaff_ESI + 2) = 0;
  return;
}

// ===== 0x411cb0  FUN_00411cb0  (31 байт)
undefined4 * __thiscall FUN_00411cb0(void *this,byte param_1)

{
  FUN_00411cd0(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x411cd0  FUN_00411cd0  (86 байт)
void FUN_00411cd0(undefined4 *param_1)

{
  
  if ((int *)param_1[1] != (int *)0x0) {
    (**(code **)(*(int *)param_1[1] + 4))();
  }
  param_1[1] = 0;
  FUN_00419930(param_1);
  return;
}

// ===== 0x411d40  FUN_00411d40  (214 байт)
void FUN_00411d40(undefined4 param_1)

{
  int *piVar1;
  int *local_24;
  int *local_20;
  int *local_1c;
  int *local_18;
  undefined1 *local_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_00495648;
  pvStack_10 = ExceptionList;
  local_14 = &stack0xffffffd0;
  local_20 = (int *)0x0;
  local_8._0_1_ = 2;
  local_8._1_3_ = 0;
  piVar1 = (int *)FUN_00416550(&local_24,param_1);
  local_8._0_1_ = 3;
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  piVar1 = (int *)*piVar1;
  local_8._0_1_ = 2;
  local_20 = piVar1;
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  FUN_00418230(&local_1c);
  local_24 = (int *)&stack0xffffffcc;
  local_8._0_1_ = 4;
  (**(code **)(*local_1c + 0xc))();
  local_24 = (int *)&stack0xffffffc4;
  FUN_00417e60((int *)&local_18,piVar1,(void *)0x0);
  local_24 = (int *)&stack0xffffffc8;
  local_8._0_1_ = 5;
  (**(code **)(*local_1c + 0x10))();
  local_8._0_1_ = 4;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  local_18 = (int *)0x0;
  local_8 = CONCAT31(local_8._1_3_,2);
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
    FUN_00411e3f();
    return;
  }
  local_8 = 0;
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x411e16  FUN_00411e16  (18 байт)
undefined * Catch_00411e16(void)

{
  int unaff_EBP;
  
  FUN_00435270(*(undefined4 *)(unaff_EBP + 8));
  return &DAT_411e3a;
}

// ===== 0x411e28  FUN_00411e28  (18 байт)
undefined * Catch_00411e28(void)

{
  int unaff_EBP;
  
  FUN_004352d0(*(undefined4 *)(unaff_EBP + 8));
  return &DAT_411e3a;
}

// ===== 0x411e3f  FUN_00411e3f  (31 байт)
void FUN_00411e3f(void)

{
  int unaff_EBP;
  int *unaff_ESI;
  int *unaff_EDI;
  
  *(int **)(unaff_EBP + -4) = unaff_EDI;
  if (unaff_ESI != unaff_EDI) {
    (**(code **)(*unaff_ESI + 4))();
  }
  return;
}

// ===== 0x411e60  App::startWithLocalizedConfig  (1279 байт)  [high: src/app/App_main_loop_window.cpp:3456 — Выбирает ger-/esp-/fra- перед game.xml; создаёт приложение через 0x410210]
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void App::startWithLocalizedConfig(undefined4 *param_1)

{
  char cVar1;
  int iVar2;
  long lVar3;
  char *pcVar4;
  uint uVar5;
  int *piVar6;
  undefined4 *puVar7;
  void *pvVar8;
  int iVar9;
  int *piVar10;
  uint uVar11;
  char *pcVar12;
  undefined4 uVar13;
  undefined4 uVar14;
  uint unaff_retaddr;
  int iVar15;
  char local_858 [512];
  char local_658 [512];
  WCHAR local_458 [128];
  char local_358 [255];
  char cStack_259;
  char local_258 [520];
  int *local_50;
  int *local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  int local_38;
  undefined1 *local_34;
  int *local_30;
  int local_2c;
  int *local_28;
  int *local_24;
  int *local_20;
  int *local_1c;
  uint local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004973c8;
  local_10 = ExceptionList;
  local_18 = DAT_512dfc ^ unaff_retaddr;
  local_14 = &stack0xfffff598;
  local_8 = 1;
  WindowCompat::setClassIconFromResource(0x85);
  local_1c = (int *)&stack0xfffff590;
  FUN_00413940(local_358,param_1,0x100);
  lVar3 = _strtol(local_358,(char **)0x0,10);
  if (lVar3 == 0x407) {
    DAT_51c0e4 = "ger-";
  }
  else if (lVar3 == 0x40a) {
    DAT_51c0e4 = "esp-";
  }
  else if (lVar3 == 0x40c) {
    DAT_51c0e4 = "fra-";
  }
  else {
    DAT_51c0e4 = (char *)0x0;
  }
  builtin_strncpy(local_258,"..\\data\\",9);
  pcVar4 = DAT_51c0e4;
  if (DAT_51c0e4 != (char *)0x0) {
    do {
      cVar1 = *pcVar4;
      pcVar4 = pcVar4 + 1;
    } while (cVar1 != '\0');
    uVar5 = (int)pcVar4 - (int)DAT_51c0e4;
    pcVar4 = &cStack_259;
    do {
      pcVar12 = pcVar4 + 1;
      pcVar4 = pcVar4 + 1;
    } while (*pcVar12 != '\0');
    pcVar12 = DAT_51c0e4;
    for (uVar11 = uVar5 >> 2; uVar11 != 0; uVar11 = uVar11 - 1) {
      *(undefined4 *)pcVar4 = *(undefined4 *)pcVar12;
      pcVar12 = pcVar12 + 4;
      pcVar4 = pcVar4 + 4;
    }
    for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
      *pcVar4 = *pcVar12;
      pcVar12 = pcVar12 + 1;
      pcVar4 = pcVar4 + 1;
    }
  }
  pcVar4 = &cStack_259;
  do {
    pcVar12 = pcVar4;
    pcVar4 = pcVar12 + 1;
  } while (pcVar12[1] != '\0');
  builtin_strncpy(pcVar12 + 1,"game",5);
  pcVar4 = &cStack_259;
  do {
    pcVar12 = pcVar4;
    pcVar4 = pcVar12 + 1;
  } while (pcVar12[1] != '\0');
  builtin_strncpy(pcVar12 + 1,".xml",5);
  piVar6 = operator_new(0x14);
  if (piVar6 == (int *)0x0) {
    piVar6 = (int *)0x0;
  }
  else {
    piVar6[1] = 0;
    piVar6[2] = 0;
    piVar6[3] = 0;
    *piVar6 = (int)&PTR_FUN_004e6d1c;
    piVar6[4] = 0;
  }
  local_30 = piVar6;
  local_1c = piVar6;
  if (piVar6 != (int *)0x0) {
    (**(code **)*piVar6)();
  }
  local_8._0_1_ = 2;
  local_4c = piVar6;
  if (piVar6 != (int *)0x0) {
    (**(code **)*piVar6)();
  }
  local_8._0_1_ = 4;
  if (piVar6 != (int *)0x0) {
    (**(code **)(*piVar6 + 4))();
  }
  local_1c = (int *)&stack0xfffff594;
  FUN_00411d40(local_258);
  iVar15 = 0x200;
  puVar7 = (undefined4 *)FUN_00401dc0();
  local_1c = (int *)&stack0xfffff594;
  local_8._0_1_ = 5;
  FUN_00413940(local_858,(undefined4 *)*puVar7,iVar15);
  local_8._0_1_ = 4;
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
  }
  iVar15 = 0x200;
  puVar7 = (undefined4 *)FUN_00411950();
  local_1c = (int *)&stack0xfffff594;
  local_8._0_1_ = 6;
  FUN_00413940(local_658,(undefined4 *)*puVar7,iVar15);
  local_8._0_1_ = 4;
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
  }
  iVar15 = 0x80;
  puVar7 = (undefined4 *)FUN_004010d0();
  local_1c = (int *)&stack0xfffff594;
  local_8._0_1_ = 7;
  FUN_00413890(local_458,(undefined4 *)*puVar7,iVar15);
  local_8._0_1_ = 4;
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
  }
  FUN_00403dd0(&local_24,"..\\data\\",local_858,local_658);
  local_8 = CONCAT31(local_8._1_3_,8);
  *(undefined4 *)(local_2c + 0x108) = 0;
  pvVar8 = operator_new(0x48);
  if (pvVar8 == (void *)0x0) {
    piVar6 = (int *)0x0;
  }
  else {
    piVar6 = (int *)FUN_0040a8c0();
    *piVar6 = (int)&PTR_FUN_004e6d8c;
    piVar6[0x11] = 0;
  }
  local_1c = piVar6;
  if (piVar6 != (int *)0x0) {
    (**(code **)*piVar6)();
  }
  local_8._0_1_ = 9;
  local_50 = piVar6;
  if (piVar6 != (int *)0x0) {
    (**(code **)*piVar6)();
  }
  local_8 = CONCAT31(local_8._1_3_,0xb);
  if (piVar6 != (int *)0x0) {
    (**(code **)(*piVar6 + 4))();
  }
  local_1c = (int *)&stack0xfffff590;
  FUN_00411af0(local_24);
  if ((char)piVar6[0xc] != '\0') {
    FUN_0041b470();
  }
  uVar14 = 0;
  if (piVar6[9] == 1) {
    uVar14 = 1;
  }
  else if (piVar6[9] == 3) {
    uVar14 = 2;
  }
  iVar15 = piVar6[10];
  uVar13 = 0;
  if (iVar15 == 1) {
    uVar13 = 1;
  }
  else if (iVar15 == 2) {
    uVar13 = 2;
  }
  else if (iVar15 == 3) {
    uVar13 = 3;
  }
  video::setTraceEnabled(*(undefined1 *)((int)piVar6 + 0x2e));
  FUN_004182f0(uVar14);
  FUN_00418330(uVar13);
  iVar2 = piVar6[8];
  local_20 = (int *)0x0;
  local_8._0_1_ = 0xc;
  iVar9 = Window::getHandle();
  iVar15 = 0;
  if (*(char *)((int)piVar6 + 0x19) != '\0') {
    iVar15 = (uint)(piVar6[7] == 8) * 8 + 6;
  }
  local_38 = 800;
  local_34 = (undefined1 *)0x258;
  piVar10 = video::software::createDirectDraw1ContextSingleWindow(&local_1c,iVar9,&local_38,iVar15,local_458,iVar2);
  local_8._0_1_ = 0xd;
  if ((undefined4 *)*piVar10 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar10)();
  }
  piVar10 = (int *)*piVar10;
  local_8._0_1_ = 0xc;
  local_20 = piVar10;
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  puVar7 = (undefined4 *)(**(code **)(*piVar10 + 8))();
  local_48 = 0;
  local_44 = 0;
  local_40 = *puVar7;
  local_3c = puVar7[1];
  FUN_00419af0(&local_28,&local_48);
  local_1c = (int *)&stack0xfffff598;
  local_8._0_1_ = 0xe;
  (**(code **)(*piVar10 + 0x2c))();
  local_1c = (int *)&stack0xfffff594;
  local_34 = &stack0xfffff58c;
  piVar10 = App::create((int *)&local_1c);
  local_8 = CONCAT31(local_8._1_3_,0xf);
  if ((undefined4 *)*piVar10 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar10)();
  }
  if (*(int **)(local_2c + 4) != (int *)0x0) {
    (**(code **)(**(int **)(local_2c + 4) + 4))();
  }
  *(int *)(local_2c + 4) = *piVar10;
  local_8 = CONCAT31(local_8._1_3_,0xe);
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  if (*(int *)(local_2c + 0x108) == 0) {
    FUN_0040fde0();
  }
  else {
    FUN_0040ff60();
  }
  local_8._0_1_ = 0xc;
  if (local_28 != (int *)0x0) {
    (**(code **)(*local_28 + 4))();
  }
  local_28 = (int *)0x0;
  local_8._0_1_ = 0xb;
  (**(code **)(*local_20 + 4))();
  local_8._0_1_ = 8;
  (**(code **)(*piVar6 + 4))();
  local_8._0_1_ = 4;
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  local_24 = (int *)0x0;
  local_8 = CONCAT31(local_8._1_3_,1);
  if (local_30 != (int *)0x0) {
    (**(code **)(*local_30 + 4))();
  }
  return;
}

// ===== 0x41235f  FUN_0041235f  (41 байт)
undefined4 Catch_0041235f(void)

{
  int iVar1;
  int unaff_EBP;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  puVar2 = (undefined4 *)(unaff_EBP + -0xa54);
  puVar3 = (undefined4 *)&DAT_51bee0;
  for (iVar1 = 0x80; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  DAT_51c0e0 = 1;
  App::postQuit(2);
  return 0x412341;
}

// ===== 0x412390  FUN_00412390  (104 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

uint __fastcall FUN_00412390(int param_1)

{
  uint uVar1;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_00495240;
  local_10 = ExceptionList;
  local_8 = 0;
  if (*(int *)(param_1 + 4) == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = FUN_0040f930();
  }
  return uVar1;
}

// ===== 0x4123d8  FUN_004123d8  (41 байт)
undefined4 Catch_004123d8(void)

{
  int iVar1;
  int unaff_EBP;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  puVar2 = (undefined4 *)(unaff_EBP + -0x214);
  puVar3 = (undefined4 *)&DAT_51bee0;
  for (iVar1 = 0x80; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  DAT_51c0e0 = 1;
  App::postQuit(2);
  return 0x412401;
}

// ===== 0x412430  FUN_00412430  (104 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined1 __thiscall FUN_00412430(void *this,void *param_1)

{
  undefined1 uVar1;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_00496950;
  local_10 = ExceptionList;
  local_8 = 0;
  if (*(int **)((int)this + 4) == (int *)0x0) {
    uVar1 = 0;
  }
  else {
    uVar1 = App::handleDebugKeys(param_1,*(int **)((int)this + 4));
  }
  return uVar1;
}

// ===== 0x412478  FUN_00412478  (41 байт)
undefined4 Catch_00412478(void)

{
  int iVar1;
  int unaff_EBP;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  puVar2 = (undefined4 *)(unaff_EBP + -0x214);
  puVar3 = (undefined4 *)&DAT_51bee0;
  for (iVar1 = 0x80; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  DAT_51c0e0 = 1;
  App::postQuit(2);
  return 0x4124a1;
}

// ===== 0x4124f0  App::guardedFrameTick  (64 байт)  [high: src/app/App_main_loop_window.cpp:3848 — Вызывает 0x410070 внутри блока с ExceptionList и продолжает через 0x41255b]
void App::guardedFrameTick(void)

{
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_00497410;
  pvStack_10 = ExceptionList;
  local_8 = 0;
  App::tickFrame();
  FUN_0041255b();
  return;
}

// ===== 0x412530  FUN_00412530  (41 байт)
undefined * Catch_00412530(void)

{
  int iVar1;
  int unaff_EBP;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  puVar2 = (undefined4 *)(unaff_EBP + -0x214);
  puVar3 = (undefined4 *)&DAT_51bee0;
  for (iVar1 = 0x80; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  DAT_51c0e0 = 1;
  App::postQuit(2);
  return &DAT_412559;
}

// ===== 0x41255b  FUN_0041255b  (28 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_0041255b(void)

{
  int unaff_EBP;
  
  return;
}

// ===== 0x412580  Window::copyAnsiTextToClipboard  (112 байт)  [high: src/app/App_main_loop_window.cpp:3896 — Владелец 0x412e20; OpenClipboard и SetClipboardData(1) с копией до нулевого байта]
void Window::copyAnsiTextToClipboard(void)

{
  char cVar1;
  char *in_EAX;
  char *pcVar2;
  HWND hWndNewOwner;
  BOOL BVar3;
  HGLOBAL hMem;
  char *pcVar4;
  uint uVar5;
  
  pcVar2 = in_EAX;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  pcVar2 = pcVar2 + (1 - (int)(in_EAX + 1));
  hWndNewOwner = (HWND)Window::getHandle();
  BVar3 = OpenClipboard(hWndNewOwner);
  if (BVar3 != 0) {
    EmptyClipboard();
    hMem = GlobalAlloc(2,(SIZE_T)pcVar2);
    if (hMem != (HGLOBAL)0x0) {
      pcVar4 = GlobalLock(hMem);
      for (uVar5 = (uint)pcVar2 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
        *(undefined4 *)pcVar4 = *(undefined4 *)in_EAX;
        in_EAX = in_EAX + 4;
        pcVar4 = pcVar4 + 4;
      }
      for (uVar5 = (uint)pcVar2 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
        *pcVar4 = *in_EAX;
        in_EAX = in_EAX + 1;
        pcVar4 = pcVar4 + 1;
      }
      GlobalUnlock(hMem);
      SetClipboardData(1,hMem);
    }
                    /* WARNING: Could not recover jumptable at 0x004125e7. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    CloseClipboard();
    return;
  }
  return;
}

// ===== 0x412690  FUN_00412690  (7 байт)
void FUN_00412690(void)

{
  undefined4 *in_EAX;
  
  *in_EAX = 0;
  return;
}

// ===== 0x4126a0  FUN_004126a0  (39 байт)
void __fastcall FUN_004126a0(void *param_1)

{
  *(int *)((int)param_1 + 0x10) = *(int *)((int)param_1 + 0x10) + -1;
  if ((*(int *)((int)param_1 + 0x10) == 0) && (param_1 != (void *)0x0)) {
    FUN_00412810();
    _free(param_1);
  }
  return;
}

// ===== 0x4126d0  FUN_004126d0  (11 байт)
void __fastcall FUN_004126d0(int param_1)

{
  *(int *)(param_1 + 0x44) = *(int *)(param_1 + 0x44) + 1;
  return;
}

// ===== 0x4126e0  FUN_004126e0  (39 байт)
void __fastcall FUN_004126e0(void *param_1)

{
  *(int *)((int)param_1 + 0x44) = *(int *)((int)param_1 + 0x44) + -1;
  if ((*(int *)((int)param_1 + 0x44) == 0) && (param_1 != (void *)0x0)) {
    FUN_00412820();
    _free(param_1);
  }
  return;
}

// ===== 0x412710  FUN_00412710  (113 байт)
void FUN_00412710(int param_1)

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

// ===== 0x412790  FUN_00412790  (113 байт)
void FUN_00412790(int param_1)

{
  
  if (*(int **)(param_1 + 0x40) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x40) + 4))();
  }
  *(undefined4 *)(param_1 + 0x40) = 0;
  if (*(int **)(param_1 + 0x3c) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x3c) + 4))();
  }
  *(undefined4 *)(param_1 + 0x3c) = 0;
  if (*(int **)(param_1 + 0x38) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x38) + 4))();
  }
  *(undefined4 *)(param_1 + 0x38) = 0;
  return;
}

// ===== 0x412810  FUN_00412810  (7 байт)
void FUN_00412810(void)

{
  int in_EAX;
  
  FUN_00412710(in_EAX);
  return;
}

// ===== 0x412820  FUN_00412820  (7 байт)
void FUN_00412820(void)

{
  int in_EAX;
  
  FUN_00412790(in_EAX);
  return;
}

// ===== 0x412830  FUN_00412830  (131 байт)
void FUN_00412830(undefined4 *param_1)

{
  undefined4 *puVar1;
  undefined4 *unaff_EBX;
  
  puVar1 = operator_new(0xc);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    FUN_00409e80(puVar1,(undefined4 *)*param_1);
    *puVar1 = &PTR_FUN_004e6d64;
    puVar1[2] = 0;
  }
  *unaff_EBX = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return;
}

// ===== 0x4128c0  FUN_004128c0  (20 байт)
void FUN_004128c0(void)

{
  int unaff_ESI;
  
  if (*(int **)(unaff_ESI + 4) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_ESI + 4) + 4))();
  }
  *(undefined4 *)(unaff_ESI + 4) = 0;
  return;
}

// ===== 0x4128e0  Window::widenBytes  (38 байт)  [high: src/app/App_main_loop_window.cpp:4081 — Из 0x412f00: расширяет указанное количество байтов до short с нулевым терминатором]
void __cdecl Window::widenBytes(char *param_1,short *param_2,int param_3)

{
  for (; param_3 != 0; param_3 = param_3 + -1) {
    *param_2 = (short)*param_1;
    param_2 = param_2 + 1;
    param_1 = param_1 + 1;
  }
  *param_2 = 0;
  return;
}

// ===== 0x412910  Window::pumpMessages  (202 байт)  [high: src/app/App_main_loop_window.cpp:4094 — Цикл PeekMessageA/W и DispatchMessageA/W; WM_QUIT обнуляет младший байт результата для 0x4129e0]
undefined4 Window::pumpMessages(void)

{
  char cVar1;
  uint uVar2;
  tagMSG local_1c;
  
  cVar1 = FUN_0041b280();
  if (cVar1 == '\0') {
    uVar2 = PeekMessageA(&local_1c,(HWND)0x0,0,0,1);
    if (uVar2 != 0) {
      while (local_1c.message != 0x12) {
        TranslateMessage(&local_1c);
        DispatchMessageA(&local_1c);
        uVar2 = PeekMessageA(&local_1c,(HWND)0x0,0,0,1);
        if (uVar2 == 0) {
          return 1;
        }
      }
LAB_004129c3:
      if (local_1c.wParam == 1) {
        DAT_513e28 = 1;
      }
      return uVar2 & 0xffffff00;
    }
  }
  else {
    uVar2 = PeekMessageW(&local_1c,(HWND)0x0,0,0,1);
    while (uVar2 != 0) {
      if (local_1c.message == 0x12) goto LAB_004129c3;
      TranslateMessage(&local_1c);
      DispatchMessageW(&local_1c);
      uVar2 = PeekMessageW(&local_1c,(HWND)0x0,0,0,1);
    }
  }
  return 1;
}

// ===== 0x4129e0  Window::runMessageLoop  (51 байт)  [high: src/app/App_main_loop_window.cpp:4133 — Вызывает 0x412910 до нулевого AL; WaitMessage при нуле вызова +0xc]
void Window::runMessageLoop(void)

{
  char cVar1;
  undefined4 uVar2;
  int *piVar3;
  
  uVar2 = Window::pumpMessages();
  cVar1 = (char)uVar2;
  while (cVar1 != '\0') {
    piVar3 = (int *)FUN_00419960();
    cVar1 = (**(code **)(*piVar3 + 0xc))();
    if (cVar1 == '\0') {
      WaitMessage();
    }
    uVar2 = Window::pumpMessages();
    cVar1 = (char)uVar2;
  }
  return;
}

// ===== 0x412a20  FUN_00412a20  (12 байт)
void FUN_00412a20(void)

{
  int *piVar1;
  
  piVar1 = (int *)FUN_00419960();
                    /* WARNING: Could not recover jumptable at 0x00412a29. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*piVar1 + 8))();
  return;
}

// ===== 0x412a30  Window::createHiddenWindow  (145 байт)  [high: src/app/App_main_loop_window.cpp:4168 — CreateWindowExA/W для GW и ShowWindow(0); сохраняет HWND в DAT_513e2c]
void Window::createHiddenWindow(void)

{
  char cVar1;
  HWND pHVar2;
  
  cVar1 = FUN_0041b280();
  if (cVar1 != '\0') {
    pHVar2 = CreateWindowExW(0,L"GW",L"Generic Window",0x80000000,-0x80000000,0,-0x80000000,0,
                             (HWND)0x0,(HMENU)0x0,DAT_513e30,(LPVOID)0x0);
    ShowWindow(pHVar2,0);
    DAT_513e2c = pHVar2;
    return;
  }
  pHVar2 = CreateWindowExA(0,"GW","Generic Window",0x80000000,-0x80000000,0,-0x80000000,0,(HWND)0x0,
                           (HMENU)0x0,DAT_513e30,(LPVOID)0x0);
  ShowWindow(pHVar2,0);
  DAT_513e2c = pHVar2;
  return;
}

// ===== 0x412ad0  Window::dispatchMouseEvent  (198 байт)  [high: src/app/App_main_loop_window.cpp:4190 — 0x412cb0 → 20 байт события мыши; изменённая кнопка +6 и знаковое старшее слово wParam через слот +0x10]
void __cdecl Window::dispatchMouseEvent(int param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  int *piVar1;
  undefined4 local_14;
  ushort local_10;
  undefined2 local_e;
  undefined4 local_c;
  undefined4 local_8;
  int local_4;
  
  local_c = param_3;
  local_8 = param_4;
  local_4 = (int)(short)(param_2 >> 0x10);
  local_e = 0;
  local_10 = (ushort)((param_2 & 1) != 0);
  if ((param_2 & 2) != 0) {
    local_10 = local_10 | 2;
  }
  if ((param_2 & 0x10) != 0) {
    local_10 = local_10 | 4;
  }
  switch(param_1 + -0x201) {
  case 0:
  case 1:
    local_e = 1;
    break;
  case 3:
  case 4:
    local_e = 2;
    break;
  case 6:
  case 7:
    local_e = 4;
  }
  switch(param_1) {
  case 0x201:
  case 0x204:
  case 0x207:
    local_14 = 2;
    break;
  case 0x202:
  case 0x205:
  case 0x208:
    local_14 = 3;
    break;
  default:
    local_14 = 0;
    break;
  case 0x20a:
    local_14 = 1;
  }
  piVar1 = (int *)FUN_00419960();
  (**(code **)(*piVar1 + 0x10))(&local_14);
  return;
}

// ===== 0x412be0  Window::dispatchKeyEvent  (99 байт)  [high: src/app/App_main_loop_window.cpp:4248 — 0x412cb0 → сообщения 0x100…0x103 дают виды 0…3 и структуру из трёх слов через слот +0x14]
void __cdecl Window::dispatchKeyEvent(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  local_4 = param_3;
  local_8 = param_2;
  switch(param_1) {
  case 0x100:
    local_c = 0;
    break;
  case 0x101:
    local_c = 1;
    break;
  case 0x102:
    local_c = 2;
    break;
  case 0x103:
    local_c = 3;
  }
  piVar1 = (int *)FUN_00419960();
  (**(code **)(*piVar1 + 0x14))(&local_c);
  return;
}

// ===== 0x412c60  Window::dispatchWindowEvent  (80 байт)  [high: src/app/App_main_loop_window.cpp:4277 — Из 0x412cb0: тип задаётся для 6 и 0x30f; в ветке 0x112 тип в декомпиле не определён; слот +0x18]
void __cdecl Window::dispatchWindowEvent(int param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  int local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  local_4 = param_3;
  local_8 = param_2;
  if (param_1 == 6) {
    local_c = ((short)param_2 == 0) + 1;
  }
  else if (param_1 == 0x30f) {
    local_c = 0;
  }
  piVar1 = (int *)FUN_00419960();
  (**(code **)(*piVar1 + 0x18))(&local_c);
  return;
}

// ===== 0x412cb0  Window::windowProc  (336 байт)  [high: src/app/App_main_loop_window.cpp:4299 — Адрес записан в WNDCLASS по 0x412e60; направляет мышь/клавиши и вызывает DefWindowProcA/W]
LRESULT Window::windowProc(HWND param_1,uint param_2,uint param_3,uint param_4)

{
  char cVar1;
  uint uVar2;
  LRESULT LVar3;
  
  if (param_2 < 0x113) {
    if (param_2 != 0x112) {
      if (param_2 < 0x15) {
        if (param_2 == 0x14) {
          return 1;
        }
        if (param_2 == 2) {
          PostQuitMessage(0);
        }
        else if (param_2 == 6) {
          Window::dispatchWindowEvent(6,param_3,param_4);
        }
        else if (param_2 == 0xf) {
          ValidateRect(param_1,(RECT *)0x0);
          return 0;
        }
      }
      else {
        switch(param_2) {
        case 0x100:
        case 0x101:
        case 0x102:
        case 0x103:
          Window::dispatchKeyEvent(param_2,param_3,param_4 & 0xffff);
          break;
        case 0x104:
        case 0x105:
        case 0x106:
          return 0;
        }
      }
      goto switchD_00412d41_default;
    }
    uVar2 = param_3 & 0xfff0;
    if (((uVar2 == 0xf130) || (uVar2 == 0xf140)) || (uVar2 == 0xf170)) {
      return 0;
    }
LAB_00412db1:
    Window::dispatchWindowEvent(param_2,param_3,param_4);
  }
  else {
    if (param_2 < 0x209) {
      if (param_2 < 0x207) {
        switch(param_2) {
        case 0x200:
        case 0x201:
        case 0x202:
        case 0x204:
        case 0x205:
          break;
        default:
          goto switchD_00412d41_default;
        }
      }
    }
    else if (param_2 != 0x20a) {
      if (param_2 != 0x30f) goto switchD_00412d41_default;
      goto LAB_00412db1;
    }
    Window::dispatchMouseEvent(param_2,param_3,param_4 & 0xffff,param_4 >> 0x10);
  }
switchD_00412d41_default:
  cVar1 = FUN_0041b280();
  if (cVar1 == '\0') {
    LVar3 = DefWindowProcA(param_1,param_2,param_3,param_4);
    return LVar3;
  }
  LVar3 = DefWindowProcW(param_1,param_2,param_3,param_4);
  return LVar3;
}

// ===== 0x412e20  Window::getHandle  (6 байт)  [high: src/app/App_main_loop_window.cpp:4378 — Возвращает DAT_513e2c из 0x412a30; используется как HWND в 0x412580]
undefined4 Window::getHandle(void)

{
  return DAT_513e2c;
}

// ===== 0x412e30  FUN_00412e30  (6 байт)
undefined4 FUN_00412e30(void)

{
  return DAT_513e30;
}

// ===== 0x412e40  Window::copyVersionWords  (22 байт)  [high: src/app/App_main_loop_window.cpp:4392 — Два DWORD из DAT_513e20 и DAT_513e24 установлены в 0x412f00; потребитель 0x40ea50]
void __cdecl Window::copyVersionWords(undefined4 *param_1)

{
  *param_1 = DAT_513e20;
  param_1[1] = DAT_513e24;
  return;
}

// ===== 0x412e60  Window::registerClass  (156 байт)  [high: src/app/App_main_loop_window.cpp:4401 — RegisterClassA/W класса GW с обработчиком 0x412cb0 и стилем 0x1020]
void Window::registerClass(void)

{
  char cVar1;
  int iVar2;
  WNDCLASSW *pWVar3;
  WNDCLASSW local_28;
  
  cVar1 = FUN_0041b280();
  pWVar3 = &local_28;
  iVar2 = 10;
  if (cVar1 == '\0') {
    for (; iVar2 != 0; iVar2 = iVar2 + -1) {
      pWVar3->style = 0;
      pWVar3 = (WNDCLASSW *)&pWVar3->lpfnWndProc;
    }
    local_28.hInstance = DAT_513e30;
    local_28.lpfnWndProc = Window::windowProc;
    local_28.lpszClassName = L"均";
    local_28.style = 0x1020;
    local_28.hCursor = LoadCursorA((HINSTANCE)0x0,(LPCSTR)0x7f00);
    RegisterClassA((WNDCLASSA *)&local_28);
    return;
  }
  for (; iVar2 != 0; iVar2 = iVar2 + -1) {
    pWVar3->style = 0;
    pWVar3 = (WNDCLASSW *)&pWVar3->lpfnWndProc;
  }
  local_28.hInstance = DAT_513e30;
  local_28.lpfnWndProc = Window::windowProc;
  local_28.lpszClassName = L"GW";
  local_28.style = 0x1020;
  local_28.hCursor = LoadCursorW((HINSTANCE)0x0,(LPCWSTR)0x7f00);
  RegisterClassW(&local_28);
  return;
}

// ===== 0x412f00  Window::initModuleAndVersion  (360 байт)  [high: src/app/App_main_loop_window.cpp:4439 — Сохраняет HMODULE в DAT_513e30; FindResourceA(1,16) и выделение компонентов версии для 0x412e40]
int * __thiscall Window::initModuleAndVersion(void *this,HMODULE param_1,int *param_2)

{
  short sVar1;
  int *piVar2;
  int iVar3;
  short *psVar4;
  HRSRC hResInfo;
  HGLOBAL hResData;
  LPVOID pvVar5;
  short *psVar6;
  undefined4 *puVar7;
  undefined4 local_40 [13];
  
  *(undefined4 *)this = 0;
  DAT_513e30 = param_1;
  piVar2 = param_2;
  do {
    iVar3 = *piVar2;
    piVar2 = (int *)((int)piVar2 + 1);
  } while ((char)iVar3 != '\0');
  iVar3 = (int)piVar2 - ((int)param_2 + 1);
  if (iVar3 != 0) {
    psVar4 = operator_new(iVar3 * 2 + 2);
    Window::widenBytes((char *)param_2,psVar4,iVar3);
    piVar2 = FUN_00413f70((int *)&param_2,psVar4);
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    if (*(int **)this != (int *)0x0) {
      (**(code **)(**(int **)this + 4))();
    }
    *(int *)this = *piVar2;
    if (param_2 != (int *)0x0) {
      (**(code **)(*param_2 + 4))();
    }
    _free(psVar4);
  }
  DAT_513e20._0_2_ = 0;
  DAT_513e20._2_2_ = 0;
  DAT_513e24._0_2_ = 0;
  DAT_513e24._2_2_ = 0;
  hResInfo = FindResourceA(param_1,(LPCSTR)0x1,(LPCSTR)0x10);
  if (hResInfo != (HRSRC)0x0) {
    hResData = LoadResource(param_1,hResInfo);
    pvVar5 = LockResource(hResData);
    psVar4 = (short *)((int)pvVar5 + 6);
    sVar1 = *(short *)((int)pvVar5 + 6);
    while (sVar1 != 0) {
      psVar4 = psVar4 + 1;
      sVar1 = *psVar4;
    }
    psVar6 = psVar4 + 1;
    if (((int)psVar6 - (int)pvVar5 & 2U) != 0) {
      psVar6 = psVar4 + 2;
    }
    puVar7 = local_40;
    for (iVar3 = 0xd; iVar3 != 0; iVar3 = iVar3 + -1) {
      *puVar7 = *(undefined4 *)psVar6;
      psVar6 = psVar6 + 2;
      puVar7 = puVar7 + 1;
    }
    DAT_513e20._2_2_ = (undefined2)local_40[2];
    DAT_513e24._0_2_ = (undefined2)local_40[3];
    DAT_513e20._0_2_ = (undefined2)((uint)local_40[2] >> 0x10);
    DAT_513e24._2_2_ = (undefined2)((uint)local_40[3] >> 0x10);
    FreeResource(hResInfo);
  }
  return this;
}

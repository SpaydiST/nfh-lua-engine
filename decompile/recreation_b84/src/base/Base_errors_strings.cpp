// Сообщения об ошибках, wstring, контейнеры
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x413070–0x416f40, функций: 124.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x413070  FUN_00413070  (16 байт)
void FUN_00413070(void)

{
  FUN_00412e60();
  FUN_00412a30();
  return;
}

// ===== 0x413080  FUN_00413080  (76 байт)
void __fastcall FUN_00413080(undefined4 *param_1)

{
  int *piVar1;
  undefined4 local_14;
  undefined1 *local_10;
  
  local_10 = (undefined1 *)&local_14;
  local_14 = *param_1;
  piVar1 = (int *)FUN_00419960();
  (**(code **)(*piVar1 + 4))();
  return;
}

// ===== 0x4130d0  FUN_004130d0  (87 байт)
undefined4 __fastcall FUN_004130d0(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004889f0;
  local_10 = ExceptionList;
  local_8 = 0;
  FUN_00413070();
  FUN_00413080(param_1);
  FUN_004129e0();
  FUN_00412a20();
  return 0;
}

// ===== 0x413127  FUN_00413127  (55 байт)
undefined1 * Catch_00413127(void)

{
  int unaff_EBP;
  
  if ((LPCSTR)**(undefined4 **)(unaff_EBP + -0x14) != (LPCSTR)0x0) {
    MessageBoxA((HWND)0x0,(LPCSTR)**(undefined4 **)(unaff_EBP + -0x14),"We have sorrow.",0);
    return &LAB_0041315e;
  }
  MessageBoxA((HWND)0x0,"Because of inconvenient programming, no further information is available.",
              "We have severe sorrow.",0);
  return &LAB_0041315e;
}

// ===== 0x413174  FUN_00413174  (50 байт)
undefined1 * Catch_00413174(void)

{
  int unaff_EBP;
  
  if ((LPCSTR)**(undefined4 **)(unaff_EBP + -0x18) != (LPCSTR)0x0) {
    MessageBoxA((HWND)0x0,(LPCSTR)**(undefined4 **)(unaff_EBP + -0x18),"Could not find file.",0);
    return &LAB_0041315e;
  }
  MessageBoxA((HWND)0x0,"Because of inconvenient programming, no further information is available.",
              "Could not find file.",0);
  return &LAB_0041315e;
}

// ===== 0x4131a8  FUN_004131a8  (41 байт)
void Catch_004131a8(void)

{
  int unaff_EBP;
  char *lpText;
  
  lpText = (char *)**(int **)(unaff_EBP + -0x1c);
  if (lpText == (LPCSTR)0x0) {
    lpText = "Unknown problem.";
  }
  MessageBoxA((HWND)0x0,lpText,"Problem",0);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x4131e0  FUN_004131e0  (171 байт)
undefined4 __cdecl FUN_004131e0(HMODULE param_1,int *param_2)

{
  int *piVar1;
  LPCSTR pCVar2;
  undefined4 uVar3;
  HANDLE hObject;
  int *local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  uint local_8;
  
  puStack_c = &LAB_00488a08;
  local_10 = ExceptionList;
  local_14 = &stack0xffffffdc;
  local_8 = 0;
  hObject = (HANDLE)0x0;
  piVar1 = (int *)FUN_00419960();
  pCVar2 = (LPCSTR)(**(code **)(*piVar1 + 0x1c))();
  if (pCVar2 != (LPCSTR)0x0) {
    hObject = FUN_0041b310((LPSECURITY_ATTRIBUTES)0x0,1,1,pCVar2);
    if (hObject == (HANDLE)0x0) {
      return 0xffffffff;
    }
  }
  FUN_00412f00(&local_18,param_1,param_2);
  local_8 = CONCAT31(local_8._1_3_,1);
  uVar3 = FUN_004130d0(&local_18);
  if (hObject != (HANDLE)0x0) {
    CloseHandle(hObject);
  }
  local_8 = local_8 & 0xffffff00;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  return uVar3;
}

// ===== 0x41328b  FUN_0041328b  (6 байт)
undefined1 * Catch_0041328b(void)

{
  return &LAB_00413291;
}

// ===== 0x4132b0  FUN_004132b0  (123 байт)
undefined4 FUN_004132b0(HMODULE param_1,undefined4 param_2,int *param_3)

{
  undefined4 uVar1;
  void *local_14;
  undefined1 *puStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  puStack_c = &DAT_4dc3b8;
  puStack_10 = &LAB_00480784;
  local_14 = ExceptionList;
  local_8 = 0;
  uVar1 = FUN_004131e0(param_1,param_3);
  if (DAT_513e28 != '\0') {
    MessageBoxA((HWND)0x0,"Wrong CD","Error",0);
  }
  return uVar1;
}

// ===== 0x413390  FUN_00413390  (102 байт)
undefined4 * __thiscall FUN_00413390(void *this,int *param_1)

{
  undefined4 *puVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  undefined4 *puVar5;
  
  *(undefined4 *)((int)this + 4) = 0;
  *(undefined4 *)((int)this + 8) = 0;
  *(undefined4 *)((int)this + 0xc) = 0;
  *(undefined ***)this = &PTR_LAB_004dc3c4;
  puVar1 = operator_new((param_1[1] - *param_1 >> 1) * 2);
  *(undefined4 **)((int)this + 4) = puVar1;
  *(undefined1 **)((int)this + 8) = (undefined1 *)((int)puVar1 + (param_1[1] - *param_1 >> 1) * 2);
  uVar2 = param_1[1] - *param_1 >> 1;
  puVar5 = (undefined4 *)*param_1;
  for (uVar3 = (uVar2 & 0x7fffffff) >> 1; uVar3 != 0; uVar3 = uVar3 - 1) {
    *puVar1 = *puVar5;
    puVar5 = puVar5 + 1;
    puVar1 = puVar1 + 1;
  }
  for (iVar4 = (uVar2 & 1) << 1; iVar4 != 0; iVar4 = iVar4 + -1) {
    *(undefined1 *)puVar1 = *(undefined1 *)puVar5;
    puVar5 = (undefined4 *)((int)puVar5 + 1);
    puVar1 = (undefined4 *)((int)puVar1 + 1);
  }
  return this;
}

// ===== 0x413400  FUN_00413400  (55 байт)
void __fastcall FUN_00413400(undefined4 *param_1)

{
  undefined4 *local_4;
  
  *param_1 = &PTR_LAB_004dc3c4;
  local_4 = param_1;
  _free((void *)param_1[1]);
  if (param_1[3] != 0) {
    local_4 = (undefined4 *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_4,&DAT_4e9258);
  }
  return;
}

// ===== 0x413460  FUN_00413460  (96 байт)
int __cdecl FUN_00413460(int param_1,int param_2)

{
  ushort *puVar1;
  ushort *puVar2;
  ushort *puVar3;
  
  puVar2 = *(ushort **)(param_1 + 4);
  puVar1 = *(ushort **)(param_1 + 8);
  puVar3 = *(ushort **)(param_2 + 4);
  do {
    if (puVar2 == puVar1) {
LAB_004134a7:
      if (puVar3 == *(ushort **)(param_2 + 8)) {
        return 0;
      }
LAB_004134b0:
      return (uint)(puVar2 != puVar1) * 2 + -1;
    }
    if (puVar3 == *(ushort **)(param_2 + 8)) {
      if (puVar2 != puVar1) goto LAB_004134b0;
      goto LAB_004134a7;
    }
    if (*puVar2 != *puVar3) {
      return (uint)*puVar2 - (uint)*puVar3;
    }
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  } while( true );
}

// ===== 0x4134c0  FUN_004134c0  (83 байт)
int __cdecl FUN_004134c0(int param_1,ushort *param_2)

{
  ushort *puVar1;
  ushort *puVar2;
  
  puVar2 = *(ushort **)(param_1 + 4);
  puVar1 = *(ushort **)(param_1 + 8);
  do {
    if (puVar2 == puVar1) {
LAB_004134fa:
      if (*param_2 == 0) {
        return 0;
      }
LAB_00413504:
      return (uint)(puVar2 != puVar1) * 2 + -1;
    }
    if (*param_2 == 0) {
      if (puVar2 != puVar1) goto LAB_00413504;
      goto LAB_004134fa;
    }
    if (*puVar2 != *param_2) {
      return (uint)*puVar2 - (uint)*param_2;
    }
    puVar2 = puVar2 + 1;
    param_2 = param_2 + 1;
  } while( true );
}

// ===== 0x413520  FUN_00413520  (11 байт)
void __fastcall FUN_00413520(int param_1)

{
  *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
  return;
}

// ===== 0x413530  FUN_00413530  (87 байт)
undefined4 * __thiscall FUN_00413530(void *this,undefined4 *param_1)

{
  
  *(undefined4 **)this = param_1;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  (**(code **)(**(int **)this + 0xc))((int)this + 4);
  return this;
}

// ===== 0x413590  FUN_00413590  (85 байт)
void __fastcall FUN_00413590(int *param_1)

{
  
  (**(code **)(*(int *)*param_1 + 0x10))();
  if ((int *)*param_1 != (int *)0x0) {
    (**(code **)(*(int *)*param_1 + 4))();
  }
  *param_1 = 0;
  return;
}

// ===== 0x4135f0  FUN_004135f0  (20 байт)
void __fastcall FUN_004135f0(undefined4 *param_1)

{
  *param_1 = &PTR_LAB_004dc3c4;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  return;
}

// ===== 0x413610  FUN_00413610  (205 байт)
int __cdecl FUN_00413610(undefined4 *param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  int local_24 [3];
  int local_18 [3];
  
  if (param_1 == param_2) {
    return 0;
  }
  if (param_1 == (undefined4 *)0x0) {
    return -1;
  }
  if (param_2 == (undefined4 *)0x0) {
    return 1;
  }
  puVar1 = FUN_00413530(local_18,param_2);
  local_4._0_1_ = 2;
  puVar2 = FUN_00413530(local_24,param_1);
  iVar3 = FUN_00413460((int)puVar2,(int)puVar1);
  FUN_00413590(local_24);
  FUN_00413590(local_18);
  return iVar3;
}

// ===== 0x4136e0  FUN_004136e0  (153 байт)
int __cdecl FUN_004136e0(undefined4 *param_1,ushort *param_2)

{
  undefined4 *puVar1;
  int iVar2;
  int local_18 [3];
  
  if (param_1 == (undefined4 *)0x0) {
    return -(uint)(*param_2 != 0);
  }
  if (*param_2 == 0) {
    return 1;
  }
  puVar1 = FUN_00413530(local_18,param_1);
  iVar2 = FUN_004134c0((int)puVar1,param_2);
  FUN_00413590(local_18);
  return iVar2;
}

// ===== 0x413780  wstring_equals  (81 байт)  [high: используется как сравнение имён поведений и объектов]
bool __cdecl wstring_equals(undefined4 *param_1,undefined4 *param_2)

{
  int iVar1;
  
  iVar1 = FUN_00413610(param_1,param_2);
  return iVar1 == 0;
}

// ===== 0x4137e0  FUN_004137e0  (81 байт)
bool __cdecl FUN_004137e0(undefined4 *param_1,undefined4 *param_2)

{
  int iVar1;
  
  iVar1 = FUN_00413610(param_1,param_2);
  return iVar1 < 0;
}

// ===== 0x413840  FUN_00413840  (72 байт)
bool __cdecl FUN_00413840(undefined4 *param_1,ushort *param_2)

{
  int iVar1;
  
  iVar1 = FUN_004136e0(param_1,param_2);
  return iVar1 == 0;
}

// ===== 0x413890  FUN_00413890  (172 байт)
void __cdecl FUN_00413890(undefined2 *param_1,undefined4 *param_2,int param_3)

{
  int iVar1;
  int local_18;
  undefined2 *local_14;
  undefined2 *local_10;
  
  if (param_3 != 0) {
    if (param_2 == (undefined4 *)0x0) {
      *param_1 = 0;
      return;
    }
    FUN_00413530(&local_18,param_2);
    if (local_14 != local_10) {
      iVar1 = 0;
      do {
        if (param_3 + -1 <= iVar1 >> 1) break;
        *param_1 = *local_14;
        local_14 = local_14 + 1;
        param_1 = param_1 + 1;
        iVar1 = iVar1 + 2;
      } while (local_14 != local_10);
    }
    *param_1 = 0;
    FUN_00413590(&local_18);
  }
  return;
}

// ===== 0x413940  FUN_00413940  (161 байт)
void __cdecl FUN_00413940(undefined1 *param_1,undefined4 *param_2,int param_3)

{
  int iVar1;
  int local_18;
  undefined1 *local_14;
  undefined1 *local_10;
  
  if (param_3 != 0) {
    if (param_2 == (undefined4 *)0x0) {
      *param_1 = 0;
      return;
    }
    FUN_00413530(&local_18,param_2);
    if (local_14 != local_10) {
      iVar1 = 0;
      do {
        if (param_3 + -1 <= iVar1) break;
        *param_1 = *local_14;
        param_1 = param_1 + 1;
        local_14 = local_14 + 2;
        iVar1 = iVar1 + 1;
      } while (local_14 != local_10);
    }
    *param_1 = 0;
    FUN_00413590(&local_18);
  }
  return;
}

// ===== 0x4139f0  FUN_004139f0  (337 байт)
int __cdecl FUN_004139f0(undefined4 *param_1)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int local_18;
  ushort *local_14;
  ushort *local_10;
  
  iVar4 = 0;
  if (param_1 == (undefined4 *)0x0) {
    return 0;
  }
  iVar3 = 0;
  iVar2 = 10;
  FUN_00413530(&local_18,param_1);
  for (; (local_14 != local_10 && (*local_14 < 0x21)); local_14 = local_14 + 1) {
  }
  if (((local_14 + 1 < local_10) && (*local_14 == 0x30)) && (local_14[1] == 0x78)) {
    local_14 = local_14 + 2;
    iVar2 = 0x10;
  }
  for (; local_14 != local_10; local_14 = local_14 + 1) {
    uVar1 = *local_14;
    if (uVar1 == 0x2d) {
      if (iVar3 != 0) break;
      iVar3 = -1;
    }
    else if (uVar1 == 0x2b) {
      if (iVar3 != 0) break;
      iVar3 = 1;
    }
    else if ((uVar1 < 0x30) || (0x39 < uVar1)) {
      if (iVar2 != 0x10) break;
      if ((uVar1 < 0x61) || (0x66 < uVar1)) {
        if ((uVar1 < 0x41) || (0x46 < uVar1)) break;
        if (iVar3 == 0) {
          iVar3 = 1;
        }
        iVar4 = iVar4 * 0x10 + -0x37 + (uint)uVar1;
      }
      else {
        if (iVar3 == 0) {
          iVar3 = 1;
        }
        iVar4 = iVar4 * 0x10 + -0x57 + (uint)uVar1;
      }
    }
    else {
      if (iVar3 == 0) {
        iVar3 = 1;
      }
      iVar4 = (uVar1 - 0x30) + iVar2 * iVar4;
    }
  }
  FUN_00413590(&local_18);
  return iVar4 * iVar3;
}

// ===== 0x413b50  FUN_00413b50  (124 байт)
undefined4 * __thiscall FUN_00413b50(void *this,int *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x14);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00413390(this_00,param_1);
    *this_00 = &PTR_FUN_004dc3d8;
    this_00[4] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x413bd0  FUN_00413bd0  (115 байт)
int * __cdecl FUN_00413bd0(int *param_1,int *param_2)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_10;
  
  piVar2 = FUN_00413b50(&local_10,param_2);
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

// ===== 0x413c50  FUN_00413c50  (56 байт)
int * __cdecl FUN_00413c50(int *param_1,int param_2,int param_3)

{
  int local_8;
  int local_4;
  
  local_4 = param_2 + param_3 * 2;
  local_8 = param_2;
  FUN_00413bd0(param_1,&local_8);
  return param_1;
}

// ===== 0x413c90  FUN_00413c90  (37 байт)
void __fastcall FUN_00413c90(undefined4 *param_1)

{
  param_1[4] = param_1[4] + -1;
  if ((param_1[4] == 0) && (param_1 != (undefined4 *)0x0)) {
    thunk_FUN_00413400(param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x413cc0  FUN_00413cc0  (5 байт)
void __fastcall thunk_FUN_00413400(undefined4 *param_1)

{
  undefined4 *puStack_4;
  
  *param_1 = &PTR_LAB_004dc3c4;
  puStack_4 = param_1;
  _free((void *)param_1[1]);
  if (param_1[3] != 0) {
    puStack_4 = (undefined4 *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&puStack_4,&DAT_4e9258);
  }
  return;
}

// ===== 0x413cd0  FUN_00413cd0  (155 байт)
undefined4 * __cdecl FUN_00413cd0(undefined4 *param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(0x14);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    FUN_004135f0(piVar1);
    *piVar1 = (int)&PTR_FUN_004dc3d8;
    piVar1[4] = 0;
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

// ===== 0x413d70  FUN_00413d70  (53 байт)
int * __cdecl FUN_00413d70(int *param_1,int param_2,undefined4 param_3)

{
  int local_8;
  undefined4 local_4;
  
  local_8 = param_2;
  local_4 = param_3;
  FUN_00413bd0(param_1,&local_8);
  return param_1;
}

// ===== 0x413db0  FUN_00413db0  (131 байт)
int * __cdecl FUN_00413db0(int *param_1,undefined4 *param_2)

{
  int local_18;
  int local_14;
  undefined4 local_10;
  
  FUN_00413530(&local_18,param_2);
  local_4._0_1_ = 2;
  FUN_00413d70(param_1,local_14,local_10);
  FUN_00413590(&local_18);
  return param_1;
}

// ===== 0x413e40  FUN_00413e40  (290 байт)
void __cdecl FUN_00413e40(int *param_1,int *param_2,undefined4 *param_3)

{
  int *piVar1;
  int iVar2;
  short *psVar3;
  int *local_20;
  undefined1 *local_1c;
  int local_18;
  short *local_14;
  short *local_10;
  
  if (param_3 != (undefined4 *)0x0) {
    local_20 = (int *)&stack0xffffffd8;
    FUN_00413530(&local_18,param_3);
    local_4._0_1_ = 1;
    for (psVar3 = local_14; (psVar3 != local_10 && (*psVar3 != 0x2f)); psVar3 = psVar3 + 1) {
    }
    piVar1 = FUN_00413d70((int *)&local_20,(int)local_14,psVar3);
    local_1c = &stack0xffffffd8;
    local_4._0_1_ = 2;
    iVar2 = FUN_004139f0((undefined4 *)*piVar1);
    *param_1 = iVar2;
    local_4._0_1_ = 1;
    if (local_20 != (int *)0x0) {
      (**(code **)(*local_20 + 4))();
    }
    if (psVar3 != local_10) {
      piVar1 = FUN_00413d70((int *)&local_20,(int)(psVar3 + 1),local_10);
      local_1c = &stack0xffffffd8;
      local_4._0_1_ = 3;
      iVar2 = FUN_004139f0((undefined4 *)*piVar1);
      *param_2 = iVar2;
      local_4._0_1_ = 1;
      if (local_20 != (int *)0x0) {
        (**(code **)(*local_20 + 4))();
      }
    }
    FUN_00413590(&local_18);
    return;
  }
  *param_1 = 0;
  *param_2 = 0;
  return;
}

// ===== 0x413f70  FUN_00413f70  (51 байт)
int * __cdecl FUN_00413f70(int *param_1,short *param_2)

{
  short sVar1;
  short *psVar2;
  
  sVar1 = *param_2;
  psVar2 = param_2;
  while (sVar1 != 0) {
    psVar2 = psVar2 + 1;
    sVar1 = *psVar2;
  }
  FUN_00413d70(param_1,(int)param_2,psVar2);
  return param_1;
}

// ===== 0x413fb0  FUN_00413fb0  (230 байт)
undefined4 * __cdecl FUN_00413fb0(undefined4 *param_1,int *param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  short *_Memory;
  int *piStack_18;
  undefined4 local_14;
  undefined1 *puStack_10;
  
  local_14 = 0;
  iVar1 = (**(code **)(*param_2 + 8))();
  iVar2 = (**(code **)(*param_3 + 8))();
  _Memory = operator_new((iVar2 + 1 + iVar1) * 2);
  puStack_10 = &stack0xffffffcc;
  FUN_00413890(_Memory,param_2,iVar2 + 1 + iVar1);
  puStack_10 = &stack0xffffffcc;
  FUN_00413890(_Memory + iVar1,param_3,iVar2 + 1);
  FUN_00413f70((int *)&piStack_18,_Memory);
  _free(_Memory);
  *param_1 = piStack_18;
  if (piStack_18 != (int *)0x0) {
    (**(code **)*piStack_18)();
  }
  local_14 = 1;
  if (piStack_18 != (int *)0x0) {
    (**(code **)(*piStack_18 + 4))();
  }
  return param_1;
}

// ===== 0x4140a0  FUN_004140a0  (144 байт)
undefined4 * __cdecl FUN_004140a0(undefined4 *param_1,int *param_2,short *param_3)

{
  int *piVar1;
  int *local_14;
  undefined1 *local_10;
  
  piVar1 = FUN_00413f70((int *)&local_14,param_3);
  local_10 = &stack0xffffffdc;
  local_4._0_1_ = 2;
  FUN_00413fb0(param_1,param_2,(int *)*piVar1);
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  return param_1;
}

// ===== 0x414130  FUN_00414130  (149 байт)
undefined4 * __cdecl FUN_00414130(undefined4 *param_1,short *param_2,int *param_3)

{
  int *piVar1;
  int *local_14;
  undefined1 *local_10;
  
  local_10 = &stack0xffffffe0;
  uStack_3 = 0;
  piVar1 = FUN_00413f70((int *)&local_14,param_2);
  local_10 = &stack0xffffffdc;
  FUN_00413fb0(param_1,(int *)*piVar1,param_3);
  _local_4 = CONCAT31(uStack_3,1);
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  return param_1;
}

// ===== 0x4141d0  FUN_004141d0  (159 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

int * FUN_004141d0(int *param_1,int param_2,uint param_3)

{
  uint uVar1;
  uint *puVar2;
  int iVar3;
  short *psVar4;
  uint uVar5;
  uint unaff_retaddr;
  uint local_48 [16];
  short local_8 [2];
  uint local_4;
  
  uVar5 = 0;
  local_4 = DAT_512dfc ^ unaff_retaddr;
  local_48[0] = 0x1e;
  puVar2 = &param_3;
  if (0x1d < param_3) {
    puVar2 = local_48;
  }
  uVar1 = *puVar2;
  local_8[1] = 0;
  iVar3 = param_2;
  psVar4 = local_8;
  if (-1 >= param_2) {
    iVar3 = -param_2;
  }
  for (; (iVar3 != 0 || (uVar5 < uVar1)); uVar5 = uVar5 + 1) {
    *psVar4 = (short)(iVar3 % 10) + 0x30;
    iVar3 = iVar3 / 10;
    psVar4 = psVar4 + -1;
  }
  if (-1 < param_2) {
    psVar4 = psVar4 + 1;
  }
  else {
    *psVar4 = 0x2d;
  }
  FUN_00413f70(param_1,psVar4);
  return param_1;
}

// ===== 0x414270  FUN_00414270  (33 байт)
int * __cdecl FUN_00414270(int *param_1)

{
  FUN_0041cbd0(param_1);
  return param_1;
}

// ===== 0x4142a0  FUN_004142a0  (37 байт)
void __fastcall FUN_004142a0(int param_1)

{
  uint *puVar1;
  int iVar2;
  
  puVar1 = (uint *)(param_1 + 0x18);
  iVar2 = 0x10;
  do {
    FUN_0041cc50(puVar1,(int)puVar1,(uint *)(param_1 + 8));
    puVar1 = puVar1 + 4;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  return;
}

// ===== 0x4143a0  FUN_004143a0  (97 байт)
uint __fastcall FUN_004143a0(int param_1)

{
  uint in_EAX;
  uint uVar1;
  undefined4 unaff_ESI;
  uint uVar2;
  undefined4 unaff_retaddr;
  
  if (*(int **)(param_1 + 4) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 4) + 8))(*(int *)(param_1 + 0x118) + -0x100,1);
    (**(code **)(**(int **)(param_1 + 4) + 8))(unaff_ESI,unaff_retaddr);
    uVar1 = (**(code **)(**(int **)(param_1 + 4) + 0xc))();
    uVar2 = uVar1 & 0xff;
    in_EAX = (**(code **)(**(int **)(param_1 + 4) + 8))(uVar1 - uVar2,0);
    *(uint *)(param_1 + 0x11c) = uVar2;
    *(uint *)(param_1 + 0x118) = uVar2;
  }
  return in_EAX & 0xffffff00;
}

// ===== 0x414410  FUN_00414410  (27 байт)
int __fastcall FUN_00414410(int param_1)

{
  int iVar1;
  
  if (*(int **)(param_1 + 4) != (int *)0x0) {
    iVar1 = (**(code **)(**(int **)(param_1 + 4) + 0xc))();
    return iVar1 + *(int *)(param_1 + 0x118);
  }
  return 0;
}

// ===== 0x414460  FUN_00414460  (30 байт)
void __fastcall FUN_00414460(undefined4 *param_1)

{
  *param_1 = &PTR_LAB_004dc3ec;
  if ((int *)param_1[1] != (int *)0x0) {
    (**(code **)(*(int *)param_1[1] + 4))();
  }
  param_1[1] = 0;
  return;
}

// ===== 0x414480  FUN_00414480  (168 байт)
undefined4 * __thiscall FUN_00414480(void *this,int *param_1,uint param_2,uint param_3)

{
  int *piVar1;
  
  *(undefined ***)this = &PTR_LAB_004dc3ec;
  *(undefined4 *)((int)this + 4) = 0;
  FUN_0041cfe0((uint *)((int)this + 8),param_2,param_3);
  piVar1 = FUN_0041d3d0(&param_1,param_1);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if (*(int **)((int)this + 4) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 4) + 4))();
  }
  *(int *)((int)this + 4) = *piVar1;
  if (param_1 != (int *)0x0) {
    (**(code **)(*param_1 + 4))();
  }
  *(undefined4 *)((int)this + 0x118) = 0;
  *(undefined4 *)((int)this + 0x11c) = 0;
  return this;
}

// ===== 0x414530  FUN_00414530  (30 байт)
undefined4 * __thiscall FUN_00414530(void *this,byte param_1)

{
  FUN_00414460(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x414550  FUN_00414550  (20 байт)
void __fastcall FUN_00414550(int param_1)

{
  *(int *)(param_1 + 0x120) = *(int *)(param_1 + 0x120) + 1;
  return;
}

// ===== 0x4145a0  FUN_004145a0  (30 байт)
undefined4 * __thiscall FUN_004145a0(void *this,byte param_1)

{
  thunk_FUN_00414460(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x4145c0  FUN_004145c0  (5 байт)
void __fastcall thunk_FUN_00414460(undefined4 *param_1)

{
  *param_1 = &PTR_LAB_004dc3ec;
  if ((int *)param_1[1] != (int *)0x0) {
    (**(code **)(*(int *)param_1[1] + 4))();
  }
  param_1[1] = 0;
  return;
}

// ===== 0x4145d0  FUN_004145d0  (143 байт)
undefined4 * __thiscall FUN_004145d0(void *this,undefined4 *param_1,uint *param_2)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x124);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00414480(this_00,(int *)*param_1,*param_2,param_2[1]);
    *this_00 = &PTR_FUN_004dc410;
    this_00[0x48] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x414660  FUN_00414660  (120 байт)
int * __cdecl FUN_00414660(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_10;
  
  piVar2 = FUN_004145d0(&local_10,(undefined4 *)&stack0x00000008,(uint *)&stack0x0000000c);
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

// ===== 0x4146e0  FUN_004146e0  (261 байт)
void __thiscall FUN_004146e0(void *this,int param_1)

{
  char cVar1;
  char *pcVar2;
  void *pvVar3;
  char *pcVar4;
  int iVar5;
  char *pcVar6;
  size_t _Count;
  bool bVar7;
  
  iVar5 = (int)*(short *)(param_1 + 0x2e);
  if (iVar5 != 0) {
    if (*(char *)((int)this + 0x18) != '\0') {
      __strlwr(*(char **)(param_1 + 4));
    }
    pcVar4 = *(char **)(param_1 + 4);
    cVar1 = pcVar4[iVar5];
    for (pcVar6 = pcVar4 + iVar5; ((cVar1 != '/' && (cVar1 != '\\')) && (pcVar6 != pcVar4));
        pcVar6 = pcVar6 + -1) {
      cVar1 = pcVar6[-1];
      iVar5 = iVar5 + -1;
    }
    bVar7 = pcVar6 == pcVar4;
    if (!bVar7) {
      pcVar6 = pcVar6 + 1;
      iVar5 = iVar5 + 1;
    }
    pcVar2 = operator_new((*(short *)(param_1 + 0x2e) - iVar5) + 1);
    *(char **)(param_1 + 8) = pcVar2;
    pcVar4 = pcVar6;
    do {
      cVar1 = *pcVar4;
      pcVar4 = pcVar4 + 1;
      *pcVar2 = cVar1;
      pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
    if (bVar7) {
      *(undefined4 *)(param_1 + 0xc) = 0;
    }
    else {
      _Count = (int)pcVar6 - *(int *)(param_1 + 4);
      pcVar6 = operator_new(_Count + 1);
      *(char **)(param_1 + 0xc) = pcVar6;
      _strncpy(pcVar6,*(char **)(param_1 + 4),_Count);
      *(undefined1 *)(_Count + *(int *)(param_1 + 0xc)) = 0;
    }
    if (*(char *)((int)this + 0x19) == '\0') {
      _free(*(void **)(param_1 + 8));
      pcVar4 = *(char **)(param_1 + 4);
      pcVar6 = pcVar4 + 1;
      do {
        cVar1 = *pcVar4;
        pcVar4 = pcVar4 + 1;
      } while (cVar1 != '\0');
      pvVar3 = operator_new(((int)pcVar4 - (int)pcVar6) + 1);
      *(void **)(param_1 + 8) = pvVar3;
      *(undefined1 *)((int)pvVar3 + ((int)pcVar4 - (int)pcVar6)) = 0;
      pcVar6 = *(char **)(param_1 + 4);
      pcVar4 = *(char **)(param_1 + 8);
      do {
        cVar1 = *pcVar6;
        pcVar6 = pcVar6 + 1;
        *pcVar4 = cVar1;
        pcVar4 = pcVar4 + 1;
      } while (cVar1 != '\0');
    }
  }
  return;
}

// ===== 0x4147f0  FUN_004147f0  (33 байт)
int __fastcall FUN_004147f0(int param_1)

{
  if (*(int *)(param_1 + 4) == 0) {
    return 0;
  }
  return (*(int *)(param_1 + 8) - *(int *)(param_1 + 4)) / 0x34;
}

// ===== 0x414820  FUN_00414820  (113 байт)
void __cdecl
FUN_00414820(int param_1,int param_2,int param_3,undefined4 param_4,undefined4 param_5,char *param_6
            )

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  
  while (param_3 < param_2) {
    iVar3 = (param_2 + -1) / 2;
    iVar1 = iVar3 * 0x34;
    iVar2 = _strcoll(*(char **)(iVar1 + 8 + param_1),param_6);
    if (-1 < iVar2) break;
    puVar4 = (undefined4 *)(iVar1 + param_1);
    puVar5 = (undefined4 *)(param_2 * 0x34 + param_1);
    for (iVar2 = 0xd; param_2 = iVar3, iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar5 = *puVar4;
      puVar4 = puVar4 + 1;
      puVar5 = puVar5 + 1;
    }
  }
  puVar4 = &param_4;
  puVar5 = (undefined4 *)(param_2 * 0x34 + param_1);
  for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar5 = *puVar4;
    puVar4 = puVar4 + 1;
    puVar5 = puVar5 + 1;
  }
  return;
}

// ===== 0x4148a0  FUN_004148a0  (41 байт)
void __cdecl FUN_004148a0(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  while (param_1 != param_2) {
    puVar1 = param_1 + 0xd;
    puVar3 = param_3;
    puVar4 = param_1;
    for (iVar2 = 0xd; param_1 = puVar1, iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar4 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar4 = puVar4 + 1;
    }
  }
  return;
}

// ===== 0x4148d0  FUN_004148d0  (62 байт)
void __cdecl
FUN_004148d0(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,undefined4 *param_4)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  if (param_2 == param_3) {
    *param_1 = param_4;
    return;
  }
  do {
    param_3 = param_3 + -0xd;
    param_4 = param_4 + -0xd;
    puVar2 = param_3;
    puVar3 = param_4;
    for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar3 = *puVar2;
      puVar2 = puVar2 + 1;
      puVar3 = puVar3 + 1;
    }
  } while (param_3 != param_2);
  *param_1 = param_4;
  return;
}

// ===== 0x414910  FUN_00414910  (48 байт)
void __cdecl FUN_00414910(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  for (; param_1 != param_2; param_1 = param_1 + 0xd) {
    if (param_3 != (undefined4 *)0x0) {
      puVar2 = param_1;
      puVar3 = param_3;
      for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
        *puVar3 = *puVar2;
        puVar2 = puVar2 + 1;
        puVar3 = puVar3 + 1;
      }
    }
    param_3 = param_3 + 0xd;
  }
  return;
}

// ===== 0x414940  FUN_00414940  (198 байт)
void __cdecl FUN_00414940(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 local_34 [13];
  
  iVar1 = _strcoll((char *)param_2[2],(char *)param_1[2]);
  if (iVar1 < 0) {
    puVar2 = param_2;
    puVar3 = local_34;
    for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar3 = *puVar2;
      puVar2 = puVar2 + 1;
      puVar3 = puVar3 + 1;
    }
    puVar2 = param_1;
    puVar3 = param_2;
    for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar3 = *puVar2;
      puVar2 = puVar2 + 1;
      puVar3 = puVar3 + 1;
    }
    puVar2 = local_34;
    puVar3 = param_1;
    for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar3 = *puVar2;
      puVar2 = puVar2 + 1;
      puVar3 = puVar3 + 1;
    }
  }
  iVar1 = _strcoll((char *)param_3[2],(char *)param_2[2]);
  if (iVar1 < 0) {
    puVar2 = param_3;
    puVar3 = local_34;
    for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar3 = *puVar2;
      puVar2 = puVar2 + 1;
      puVar3 = puVar3 + 1;
    }
    puVar2 = param_2;
    for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
      *param_3 = *puVar2;
      puVar2 = puVar2 + 1;
      param_3 = param_3 + 1;
    }
    puVar2 = local_34;
    puVar3 = param_2;
    for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar3 = *puVar2;
      puVar2 = puVar2 + 1;
      puVar3 = puVar3 + 1;
    }
  }
  iVar1 = _strcoll((char *)param_2[2],(char *)param_1[2]);
  if (iVar1 < 0) {
    puVar2 = param_2;
    puVar3 = local_34;
    for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar3 = *puVar2;
      puVar2 = puVar2 + 1;
      puVar3 = puVar3 + 1;
    }
    puVar2 = param_1;
    for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
      *param_2 = *puVar2;
      puVar2 = puVar2 + 1;
      param_2 = param_2 + 1;
    }
    puVar2 = local_34;
    for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
      *param_1 = *puVar2;
      puVar2 = puVar2 + 1;
      param_1 = param_1 + 1;
    }
  }
  return;
}

// ===== 0x414a10  FUN_00414a10  (183 байт)
void __cdecl FUN_00414a10(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 in_stack_ffffffbc;
  undefined4 in_stack_ffffffc0;
  char *in_stack_ffffffc4;
  
  iVar3 = param_2;
  while( true ) {
    iVar2 = iVar3 * 2 + 2;
    if (param_3 <= iVar2) break;
    iVar1 = _strcoll(*(char **)(iVar2 * 0x34 + 8 + param_1),
                     *(char **)(iVar2 * 0x34 + -0x2c + param_1));
    if (iVar1 < 0) {
      iVar2 = iVar3 * 2 + 1;
    }
    puVar4 = (undefined4 *)(iVar2 * 0x34 + param_1);
    puVar5 = (undefined4 *)(iVar3 * 0x34 + param_1);
    for (iVar1 = 0xd; iVar3 = iVar2, iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar5 = *puVar4;
      puVar4 = puVar4 + 1;
      puVar5 = puVar5 + 1;
    }
  }
  if (iVar2 == param_3) {
    puVar4 = (undefined4 *)(param_3 * 0x34 + -0x34 + param_1);
    puVar5 = (undefined4 *)(iVar3 * 0x34 + param_1);
    for (iVar2 = 0xd; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar5 = *puVar4;
      puVar4 = puVar4 + 1;
      puVar5 = puVar5 + 1;
    }
    iVar3 = param_3 + -1;
  }
  puVar4 = (undefined4 *)&stack0x00000010;
  puVar5 = (undefined4 *)&stack0xffffffbc;
  for (iVar2 = 0xd; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar5 = *puVar4;
    puVar4 = puVar4 + 1;
    puVar5 = puVar5 + 1;
  }
  FUN_00414820(param_1,iVar3,param_2,in_stack_ffffffbc,in_stack_ffffffc0,in_stack_ffffffc4);
  return;
}

// ===== 0x414ad0  FUN_00414ad0  (317 байт)
int __cdecl FUN_00414ad0(undefined4 *param_1,int param_2,undefined4 *param_3)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  undefined4 **ppuVar5;
  int iVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  int local_48;
  undefined4 *local_44;
  int local_40;
  undefined4 *local_3c;
  undefined4 *local_38;
  undefined4 local_34 [13];
  
  local_40 = (param_2 - (int)param_1) / 0x34;
  iVar4 = ((int)param_3 - (int)param_1) * 0x4ec4ec4f;
  iVar6 = ((int)param_3 - (int)param_1) / 0x34;
  iVar3 = local_40;
  local_48 = iVar6;
  while (iVar1 = iVar3, iVar1 != 0) {
    iVar4 = local_48 / iVar1;
    iVar3 = local_48 % iVar1;
    local_48 = iVar1;
  }
  if ((local_48 < iVar6) && (0 < local_48)) {
    iVar4 = local_40 * 0x34;
    puVar7 = param_1 + local_48 * 0xd;
    do {
      puVar8 = puVar7;
      puVar9 = local_34;
      for (iVar6 = 0xd; iVar6 != 0; iVar6 = iVar6 + -1) {
        *puVar9 = *puVar8;
        puVar8 = puVar8 + 1;
        puVar9 = puVar9 + 1;
      }
      if (puVar7 + local_40 * 0xd == param_3) {
        ppuVar5 = &param_1;
      }
      else {
        local_44 = puVar7 + local_40 * 0xd;
        ppuVar5 = &local_44;
      }
      puVar9 = *ppuVar5;
      puVar8 = puVar7;
      while (puVar2 = puVar9, puVar2 != puVar7) {
        puVar9 = puVar2;
        for (iVar6 = 0xd; iVar6 != 0; iVar6 = iVar6 + -1) {
          *puVar8 = *puVar9;
          puVar9 = puVar9 + 1;
          puVar8 = puVar8 + 1;
        }
        iVar6 = ((int)param_3 - (int)puVar2) / 0x34;
        if (local_40 < iVar6) {
          local_3c = puVar2 + local_40 * 0xd;
          ppuVar5 = &local_3c;
        }
        else {
          local_38 = param_1 + (local_40 - iVar6) * 0xd;
          ppuVar5 = &local_38;
        }
        puVar8 = puVar2;
        puVar9 = *ppuVar5;
      }
      puVar9 = local_34;
      for (iVar6 = 0xd; iVar6 != 0; iVar6 = iVar6 + -1) {
        *puVar8 = *puVar9;
        puVar9 = puVar9 + 1;
        puVar8 = puVar8 + 1;
      }
      puVar7 = puVar7 + -0xd;
      local_48 = local_48 + -1;
    } while (local_48 != 0);
  }
  return iVar4;
}

// ===== 0x414c10  FUN_00414c10  (371 байт)
undefined4 * __thiscall FUN_00414c10(void *this,undefined4 *param_1,int param_2)

{
  short sVar1;
  uint uVar2;
  uint uVar3;
  void *pvVar4;
  undefined4 *puVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  void *unaff_retaddr;
  int iStack_38;
  uint uStack_34;
  void *pvStack_2c;
  uint uStack_28;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 *puStack_4;
  
  iVar8 = param_2 * 0x34;
  iVar6 = *(int *)((int)this + 0xc);
  sVar1 = *(short *)(iVar8 + 0x1c + iVar6);
  if (sVar1 == 0) {
    (**(code **)(**(int **)((int)this + 4) + 8))();
    FUN_0041d9d0(puStack_4,*(undefined4 **)((int)this + 4),
                 *(undefined4 *)(iVar8 + 0x2a + *(int *)((int)this + 0xc)),
                 *(char **)(iVar8 + 8 + *(int *)((int)this + 0xc)));
    return puStack_4;
  }
  if (sVar1 == 8) {
    uVar2 = *(uint *)(iVar8 + 0x2a + iVar6);
    uVar3 = *(uint *)(iVar8 + 0x26 + iVar6);
    pvVar4 = operator_new(uVar2);
    if (pvVar4 != (void *)0x0) {
      puVar5 = operator_new(uVar3);
      if (puVar5 != (undefined4 *)0x0) {
        for (uVar7 = uVar3 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
          *puVar5 = 0;
          puVar5 = puVar5 + 1;
        }
        for (uVar7 = uVar3 & 3; uVar7 != 0; uVar7 = uVar7 - 1) {
          *(undefined1 *)puVar5 = 0;
          puVar5 = (undefined4 *)((int)puVar5 + 1);
        }
        (**(code **)(**(int **)((int)this + 4) + 8))();
        (**(code **)(**(int **)((int)this + 4) + 0x18))();
        uStack_18 = 0;
        uStack_14 = 0;
        uStack_34 = uVar3;
        pvStack_2c = pvVar4;
        uStack_28 = uVar2;
        iVar6 = FUN_0041dd20((int)&iStack_38,-0xf,"1.1.4",0x38);
        if (iVar6 == 0) {
          FUN_0041de20(&iStack_38,4);
          FUN_0041dcd0((int)&iStack_38);
          FUN_0041dcd0((int)&iStack_38);
        }
        _free(unaff_retaddr);
        if (iVar6 == 0) {
          FUN_0041dbd0(param_1,pvVar4,uVar2);
          return param_1;
        }
      }
    }
  }
  *param_1 = 0;
  return param_1;
}

// ===== 0x414d90  FUN_00414d90  (23 байт)
void FUN_00414d90(undefined4 *param_1)

{
  *param_1 = 0;
  return;
}

// ===== 0x414db0  FUN_00414db0  (50 байт)
undefined4 * __cdecl
FUN_00414db0(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,undefined4 *param_4)

{
  FUN_004148d0(param_1,param_2,param_3,param_4);
  return param_1;
}

// ===== 0x414df0  FUN_00414df0  (46 байт)
void __cdecl FUN_00414df0(undefined4 *param_1,int param_2,undefined4 *param_3)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  for (; param_2 != 0; param_2 = param_2 + -1) {
    if (param_1 != (undefined4 *)0x0) {
      puVar2 = param_3;
      puVar3 = param_1;
      for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
        *puVar3 = *puVar2;
        puVar2 = puVar2 + 1;
        puVar3 = puVar3 + 1;
      }
    }
    param_1 = param_1 + 0xd;
  }
  return;
}

// ===== 0x414e20  FUN_00414e20  (228 байт)
void __cdecl FUN_00414e20(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  int iVar1;
  
  iVar1 = ((int)param_3 - (int)param_1) / 0x34;
  if (0x28 < iVar1) {
    iVar1 = iVar1 + 1;
    iVar1 = (int)(iVar1 + (iVar1 >> 0x1f & 7U)) >> 3;
    FUN_00414940(param_1,param_1 + iVar1 * 0xd,param_1 + iVar1 * 0x1a);
    FUN_00414940(param_2 + iVar1 * -0xd,param_2,param_2 + iVar1 * 0xd);
    FUN_00414940(param_3 + iVar1 * -0x1a,param_3 + iVar1 * -0xd,param_3);
    FUN_00414940(param_1 + iVar1 * 0xd,param_2,param_3 + iVar1 * -0xd);
    return;
  }
  FUN_00414940(param_1,param_2,param_3);
  return;
}

// ===== 0x414f10  FUN_00414f10  (105 байт)
void __cdecl FUN_00414f10(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 auStack_44 [13];
  
  iVar1 = (param_2 - param_1) / 0x34;
  iVar3 = iVar1 / 2;
  if (0 < iVar3) {
    puVar4 = (undefined4 *)(iVar3 * 0x34 + param_1);
    do {
      puVar4 = puVar4 + -0xd;
      puVar5 = puVar4;
      puVar6 = auStack_44;
      for (iVar2 = 0xd; iVar2 != 0; iVar2 = iVar2 + -1) {
        *puVar6 = *puVar5;
        puVar5 = puVar5 + 1;
        puVar6 = puVar6 + 1;
      }
      iVar3 = iVar3 + -1;
      FUN_00414a10(param_1,iVar3,iVar1);
    } while (0 < iVar3);
  }
  return;
}

// ===== 0x414f80  FUN_00414f80  (101 байт)
void __cdecl FUN_00414f80(undefined4 *param_1,int param_2)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 auStack_74 [13];
  undefined4 local_34 [13];
  
  puVar1 = (undefined4 *)(param_2 + -0x34);
  puVar3 = puVar1;
  puVar4 = local_34;
  for (iVar2 = 0xd; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = *puVar3;
    puVar3 = puVar3 + 1;
    puVar4 = puVar4 + 1;
  }
  puVar3 = param_1;
  puVar4 = puVar1;
  for (iVar2 = 0xd; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = *puVar3;
    puVar3 = puVar3 + 1;
    puVar4 = puVar4 + 1;
  }
  puVar3 = local_34;
  puVar4 = auStack_74;
  for (iVar2 = 0xd; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = *puVar3;
    puVar3 = puVar3 + 1;
    puVar4 = puVar4 + 1;
  }
  FUN_00414a10((int)param_1,0,((int)puVar1 - (int)param_1) / 0x34);
  return;
}

// ===== 0x414ff0  FUN_00414ff0  (40 байт)
void FUN_00414ff0(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  FUN_00414910(param_1,param_2,param_3);
  return;
}

// ===== 0x415020  FUN_00415020  (811 байт)
void __cdecl FUN_00415020(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 *local_178;
  undefined4 *local_174;
  undefined4 local_16c [13];
  undefined4 local_138 [13];
  undefined4 local_104 [13];
  undefined4 local_d0 [13];
  undefined4 local_9c [13];
  undefined4 local_68 [13];
  undefined4 local_34 [13];
  
  puVar4 = param_2 + (((int)param_3 - (int)param_2) / 0x68) * 0xd;
  FUN_00414e20(param_2,puVar4,param_3 + -0xd);
  local_174 = puVar4;
  while (((param_2 < local_174 &&
          (iVar1 = _strcoll((char *)local_174[-0xb],(char *)local_174[2]), -1 < iVar1)) &&
         (iVar1 = _strcoll((char *)local_174[2],(char *)local_174[-0xb]), -1 < iVar1))) {
    local_174 = local_174 + -0xd;
  }
  do {
    puVar4 = puVar4 + 0xd;
    puVar3 = puVar4;
    puVar2 = local_174;
    if ((param_3 <= puVar4) || (iVar1 = _strcoll((char *)puVar4[2],(char *)local_174[2]), iVar1 < 0)
       ) break;
    iVar1 = _strcoll((char *)local_174[2],(char *)puVar4[2]);
  } while (-1 < iVar1);
joined_r0x004150f7:
  do {
    puVar5 = local_174;
    if (param_3 <= puVar3) {
joined_r0x00415179:
      for (; param_2 < local_174; local_174 = local_174 + -0xd) {
        puVar7 = puVar5 + -0xd;
        iVar1 = _strcoll((char *)puVar5[-0xb],(char *)puVar2[2]);
        if (-1 < iVar1) {
          iVar1 = _strcoll((char *)puVar2[2],(char *)puVar5[-0xb]);
          if (iVar1 < 0) break;
          puVar2 = puVar2 + -0xd;
          puVar5 = puVar2;
          puVar6 = local_16c;
          for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
            *puVar6 = *puVar5;
            puVar5 = puVar5 + 1;
            puVar6 = puVar6 + 1;
          }
          puVar5 = puVar7;
          puVar6 = puVar2;
          for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
            *puVar6 = *puVar5;
            puVar5 = puVar5 + 1;
            puVar6 = puVar6 + 1;
          }
          puVar5 = local_16c;
          puVar6 = puVar7;
          for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
            *puVar6 = *puVar5;
            puVar5 = puVar5 + 1;
            puVar6 = puVar6 + 1;
          }
        }
        puVar5 = puVar7;
      }
      if (local_174 == param_2) {
        if (puVar3 == param_3) {
          *param_1 = puVar2;
          param_1[1] = puVar4;
          return;
        }
        if (puVar4 != puVar3) {
          puVar5 = puVar2;
          puVar7 = local_d0;
          for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
            *puVar7 = *puVar5;
            puVar5 = puVar5 + 1;
            puVar7 = puVar7 + 1;
          }
          puVar5 = puVar4;
          puVar7 = puVar2;
          for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
            *puVar7 = *puVar5;
            puVar5 = puVar5 + 1;
            puVar7 = puVar7 + 1;
          }
          puVar5 = local_d0;
          puVar7 = puVar4;
          for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
            *puVar7 = *puVar5;
            puVar5 = puVar5 + 1;
            puVar7 = puVar7 + 1;
          }
        }
        puVar4 = puVar4 + 0xd;
        puVar5 = puVar2;
        puVar7 = local_138;
        for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
          *puVar7 = *puVar5;
          puVar5 = puVar5 + 1;
          puVar7 = puVar7 + 1;
        }
        puVar5 = puVar3;
        puVar7 = puVar2;
        for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
          *puVar7 = *puVar5;
          puVar5 = puVar5 + 1;
          puVar7 = puVar7 + 1;
        }
        puVar6 = puVar3 + 0xd;
        puVar2 = puVar2 + 0xd;
        puVar5 = local_138;
        puVar7 = puVar3;
        for (iVar1 = 0xd; puVar3 = puVar6, iVar1 != 0; iVar1 = iVar1 + -1) {
          *puVar7 = *puVar5;
          puVar5 = puVar5 + 1;
          puVar7 = puVar7 + 1;
        }
      }
      else {
        local_174 = local_174 + -0xd;
        if (puVar3 == param_3) {
          puVar2 = puVar2 + -0xd;
          if (local_174 != puVar2) {
            puVar5 = local_174;
            puVar7 = local_104;
            for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
              *puVar7 = *puVar5;
              puVar5 = puVar5 + 1;
              puVar7 = puVar7 + 1;
            }
            puVar5 = puVar2;
            puVar7 = local_174;
            for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
              *puVar7 = *puVar5;
              puVar5 = puVar5 + 1;
              puVar7 = puVar7 + 1;
            }
            puVar5 = local_104;
            puVar7 = puVar2;
            for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
              *puVar7 = *puVar5;
              puVar5 = puVar5 + 1;
              puVar7 = puVar7 + 1;
            }
          }
          puVar4 = puVar4 + -0xd;
          puVar5 = puVar2;
          puVar7 = local_9c;
          for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
            *puVar7 = *puVar5;
            puVar5 = puVar5 + 1;
            puVar7 = puVar7 + 1;
          }
          puVar5 = puVar4;
          puVar7 = puVar2;
          for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
            *puVar7 = *puVar5;
            puVar5 = puVar5 + 1;
            puVar7 = puVar7 + 1;
          }
          puVar5 = local_9c;
          puVar7 = puVar4;
          for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
            *puVar7 = *puVar5;
            puVar5 = puVar5 + 1;
            puVar7 = puVar7 + 1;
          }
        }
        else {
          puVar5 = puVar3;
          puVar7 = local_34;
          for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
            *puVar7 = *puVar5;
            puVar5 = puVar5 + 1;
            puVar7 = puVar7 + 1;
          }
          puVar5 = local_174;
          puVar7 = puVar3;
          for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
            *puVar7 = *puVar5;
            puVar5 = puVar5 + 1;
            puVar7 = puVar7 + 1;
          }
          puVar3 = puVar3 + 0xd;
          puVar5 = local_34;
          puVar7 = local_174;
          for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
            *puVar7 = *puVar5;
            puVar5 = puVar5 + 1;
            puVar7 = puVar7 + 1;
          }
        }
      }
      goto joined_r0x004150f7;
    }
    iVar1 = _strcoll((char *)puVar2[2],(char *)puVar3[2]);
    local_178 = puVar4;
    if (-1 < iVar1) {
      iVar1 = _strcoll((char *)puVar3[2],(char *)puVar2[2]);
      if (iVar1 < 0) goto joined_r0x00415179;
      local_178 = puVar4 + 0xd;
      puVar5 = puVar4;
      puVar7 = local_68;
      for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
        *puVar7 = *puVar5;
        puVar5 = puVar5 + 1;
        puVar7 = puVar7 + 1;
      }
      puVar5 = puVar3;
      for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
        *puVar4 = *puVar5;
        puVar5 = puVar5 + 1;
        puVar4 = puVar4 + 1;
      }
      puVar4 = local_68;
      puVar5 = puVar3;
      for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
        *puVar5 = *puVar4;
        puVar4 = puVar4 + 1;
        puVar5 = puVar5 + 1;
      }
    }
    puVar3 = puVar3 + 0xd;
    puVar4 = local_178;
  } while( true );
}

// ===== 0x415350  FUN_00415350  (107 байт)
void __cdecl FUN_00415350(int *param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = (param_3 - param_2) / 0x34;
  while (iVar1 = iVar3, 0 < iVar1) {
    iVar3 = iVar1 / 2;
    iVar2 = _strcoll(*(char **)(iVar3 * 0x34 + 8 + param_2),*(char **)(param_4 + 8));
    if (iVar2 < 0) {
      param_2 = iVar3 * 0x34 + param_2 + 0x34;
      iVar3 = iVar1 + (-1 - iVar3);
    }
  }
  *param_1 = param_2;
  return;
}

// ===== 0x4153c0  FUN_004153c0  (43 байт)
undefined4 * FUN_004153c0(undefined4 *param_1,int param_2,undefined4 *param_3)

{
  FUN_00414df0(param_1,param_2,param_3);
  return param_1 + param_2 * 0xd;
}

// ===== 0x4153f0  FUN_004153f0  (91 байт)
int __cdecl FUN_004153f0(undefined4 *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = param_2 - (int)param_1;
  iVar1 = -(iVar2 >> 0x1f);
  while (1 < iVar2 / 0x34) {
    FUN_00414f80(param_1,param_2);
    iVar2 = iVar2 + -0x34;
    iVar1 = iVar2 * 0x4ec4ec4f;
    param_2 = param_2 + -0x34;
  }
  return iVar1;
}

// ===== 0x415450  FUN_00415450  (192 байт)
void __cdecl FUN_00415450(undefined4 *param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 *puVar5;
  
  puVar3 = param_1;
  if (param_1 != param_2) {
joined_r0x00415469:
    puVar2 = puVar3;
    puVar3 = puVar2 + 0xd;
    if (puVar3 != param_2) {
      iVar4 = _strcoll((char *)puVar2[0xf],(char *)param_1[2]);
      puVar5 = param_1;
      if (-1 < iVar4) goto LAB_004154a4;
      goto joined_r0x004154db;
    }
  }
  return;
LAB_004154a4:
  iVar4 = _strcoll((char *)puVar2[0xf],(char *)puVar2[2]);
  puVar1 = puVar3;
  if (iVar4 < 0) {
    do {
      puVar5 = puVar1 + -0xd;
      iVar4 = _strcoll((char *)puVar2[0xf],(char *)puVar1[-0x18]);
      puVar1 = puVar5;
    } while (iVar4 < 0);
joined_r0x004154db:
    if ((puVar5 != puVar3) && (puVar3 != puVar2 + 0x1a)) {
      FUN_00414ad0(puVar5,(int)puVar3,puVar2 + 0x1a);
    }
  }
  goto joined_r0x00415469;
}

// ===== 0x415520  FUN_00415520  (89 байт)
void __cdecl FUN_00415520(int *param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  
  iVar2 = param_4;
  FUN_00415350(&param_4,param_2,param_3,param_4);
  iVar1 = param_4;
  if (param_4 != param_3) {
    iVar2 = _strcoll(*(char **)(iVar2 + 8),*(char **)(param_4 + 8));
    if (-1 < iVar2) {
      *param_1 = iVar1;
      return;
    }
  }
  *param_1 = param_3;
  return;
}

// ===== 0x415580  FUN_00415580  (333 байт)
void __cdecl FUN_00415580(undefined4 *param_1,undefined4 *param_2,int param_3)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *local_8;
  undefined4 *local_4;
  
  iVar2 = (int)param_2 - (int)param_1;
  do {
    iVar2 = iVar2 / 0x34;
    if (iVar2 < 0x21) {
LAB_0041565f:
      if (1 < iVar2) {
        FUN_00415450(param_1,param_2);
      }
      return;
    }
    if (param_3 < 1) {
      if (0x20 < iVar2) {
        if (1 < ((int)param_2 - (int)param_1) / 0x34) {
          FUN_00414f10((int)param_1,(int)param_2);
        }
        FUN_004153f0(param_1,(int)param_2);
        return;
      }
      goto LAB_0041565f;
    }
    FUN_00415020(&local_8,param_1,param_2);
    puVar1 = local_4;
    param_3 = param_3 / 2 + (param_3 / 2) / 2;
    if (((int)local_8 - (int)param_1) / 0x34 < ((int)param_2 - (int)local_4) / 0x34) {
      FUN_00415580(param_1,local_8,param_3);
      param_1 = puVar1;
    }
    else {
      FUN_00415580(local_4,param_2,param_3);
      param_2 = local_8;
    }
    iVar2 = (int)param_2 - (int)param_1;
  } while( true );
}

// ===== 0x4156d0  FUN_004156d0  (239 байт)
undefined4 __thiscall FUN_004156d0(void *this,char *param_1)

{
  char *pcVar1;
  char cVar2;
  char *pcVar3;
  int iVar4;
  char *pcVar5;
  int iVar6;
  undefined1 local_34 [8];
  char *local_2c;
  
  pcVar5 = param_1;
  pcVar3 = param_1;
  do {
    cVar2 = *pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (cVar2 != '\0');
  iVar4 = (int)pcVar3 - (int)(param_1 + 1);
  pcVar3 = operator_new(iVar4 + 1);
  iVar6 = (int)pcVar3 - (int)pcVar5;
  do {
    cVar2 = *pcVar5;
    pcVar5[iVar6] = cVar2;
    pcVar5 = pcVar5 + 1;
  } while (cVar2 != '\0');
  local_2c = pcVar3;
  if (*(char *)((int)this + 0x18) != '\0') {
    __strlwr(pcVar3);
  }
  if (*(char *)((int)this + 0x19) != '\0') {
    pcVar5 = pcVar3 + iVar4;
    cVar2 = pcVar3[iVar4];
    while ((cVar2 != '/' && (cVar2 != '\\'))) {
      if (pcVar5 == pcVar3) goto LAB_0041575f;
      pcVar1 = pcVar5 + -1;
      pcVar5 = pcVar5 + -1;
      cVar2 = *pcVar1;
    }
    if (pcVar5 != pcVar3) {
      cVar2 = pcVar5[1];
      while (cVar2 != '\0') {
        *pcVar3 = cVar2;
        pcVar3 = pcVar3 + 1;
        cVar2 = pcVar5[2];
        pcVar5 = pcVar5 + 1;
      }
      *pcVar3 = '\0';
    }
  }
LAB_0041575f:
  FUN_00415520((int *)&param_1,*(int *)((int)this + 0xc),*(int *)((int)this + 0x10),(int)local_34);
  pcVar5 = param_1;
  if (param_1 == *(char **)((int)this + 0x10)) {
    _free(local_2c);
    return 0xffffffff;
  }
  _free(local_2c);
  return *(undefined4 *)pcVar5;
}

// ===== 0x4157c0  FUN_004157c0  (148 байт)
void __fastcall FUN_004157c0(undefined4 *param_1)

{
  int iVar1;
  int iVar2;
  
  *param_1 = &PTR_LAB_004dc43c;
  if (param_1[3] == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = (int)(param_1[4] - param_1[3]) / 0x34;
  }
  if (0 < iVar1) {
    iVar2 = 0;
    do {
      _free(*(void **)(iVar2 + 4 + param_1[3]));
      _free(*(void **)(iVar2 + 8 + param_1[3]));
      _free(*(void **)(iVar2 + 0xc + param_1[3]));
      iVar2 = iVar2 + 0x34;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  if ((void *)param_1[3] != (void *)0x0) {
    _free((void *)param_1[3]);
  }
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  if ((int *)param_1[1] != (int *)0x0) {
    (**(code **)(*(int *)param_1[1] + 4))();
  }
  param_1[1] = 0;
  return;
}

// ===== 0x415860  FUN_00415860  (180 байт)
undefined4 * __thiscall FUN_00415860(void *this,undefined4 *param_1,int *param_2)

{
  int iVar1;
  int *piVar2;
  
  piVar2 = (int *)0x0;
  iVar1 = FUN_004156d0(this,(char *)param_2);
  if (iVar1 != -1) {
    piVar2 = FUN_00414c10(this,&param_2,iVar1);
    local_4._0_1_ = 2;
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    piVar2 = (int *)*piVar2;
    if (param_2 != (int *)0x0) {
      (**(code **)(*param_2 + 4))();
    }
  }
  *param_1 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  return param_1;
}

// ===== 0x415920  FUN_00415920  (122 байт)
void FUN_00415920(void)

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

// ===== 0x4159a0  FUN_004159a0  (30 байт)
undefined4 * __thiscall FUN_004159a0(void *this,byte param_1)

{
  FUN_004157c0(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x4159c0  FUN_004159c0  (735 байт)
void __thiscall FUN_004159c0(void *this,undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  void *_Memory;
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  uint uVar8;
  undefined4 local_48 [13];
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puVar6 = param_2;
  puVar1 = param_1;
  local_8 = 0xffffffff;
  puStack_c = &LAB_00488d40;
  local_10 = ExceptionList;
  local_14 = &stack0xffffffac;
  puVar7 = param_3;
  puVar2 = local_48;
  for (iVar4 = 0xd; iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar2 = *puVar7;
    puVar7 = puVar7 + 1;
    puVar2 = puVar2 + 1;
  }
  iVar4 = *(int *)((int)this + 4);
  if (iVar4 == 0) {
    uVar8 = 0;
  }
  else {
    uVar8 = (*(int *)((int)this + 0xc) - iVar4) / 0x34;
  }
  if (param_2 != (undefined4 *)0x0) {
    if (iVar4 == 0) {
      iVar5 = 0;
    }
    else {
      iVar5 = (*(int *)((int)this + 8) - iVar4) / 0x34;
    }
    if ((undefined4 *)(0x4ec4ec4U - iVar5) < param_2) {
      FUN_00415920();
      return;
    }
    if (iVar4 == 0) {
      iVar5 = 0;
    }
    else {
      iVar5 = (*(int *)((int)this + 8) - iVar4) / 0x34;
    }
    if (uVar8 < (uint)(iVar5 + (int)param_2)) {
      if (0x4ec4ec4 - (uVar8 >> 1) < uVar8) {
        uVar8 = 0;
      }
      else {
        uVar8 = uVar8 + (uVar8 >> 1);
      }
      if (iVar4 == 0) {
        iVar4 = 0;
      }
      else {
        iVar4 = (*(int *)((int)this + 8) - iVar4) / 0x34;
      }
      local_14 = &stack0xffffffac;
      if (uVar8 < (uint)(iVar4 + (int)param_2)) {
        local_14 = &stack0xffffffac;
        iVar4 = FUN_004147f0((int)this);
        uVar8 = iVar4 + (int)puVar6;
      }
      param_3 = operator_new(uVar8 * 0x34);
      local_8 = 0;
      param_2 = (undefined4 *)FUN_00414910(*(undefined4 **)((int)this + 4),param_1,param_3);
      FUN_00414df0(param_2,(int)puVar6,local_48);
      FUN_00414910(param_1,*(undefined4 **)((int)this + 8),param_2 + (int)puVar6 * 0xd);
      _Memory = *(void **)((int)this + 4);
      if (_Memory == (void *)0x0) {
        iVar4 = 0;
      }
      else {
        iVar4 = (*(int *)((int)this + 8) - (int)_Memory) / 0x34;
      }
      if (_Memory != (void *)0x0) {
        _free(_Memory);
      }
      *(undefined4 **)((int)this + 0xc) = param_3 + uVar8 * 0xd;
      *(undefined4 **)((int)this + 8) = param_3 + ((int)puVar6 + iVar4) * 0xd;
      *(undefined4 **)((int)this + 4) = param_3;
      return;
    }
    param_3 = *(undefined4 **)((int)this + 8);
    if ((undefined4 *)(((int)param_3 - (int)param_1) / 0x34) < param_2) {
      puVar2 = (undefined4 *)((int)param_2 * 0x34 + (int)param_1);
      param_1 = (undefined4 *)((int)param_2 * 0x34);
      puVar7 = param_3;
      param_3 = (undefined4 *)&stack0xffffffa0;
      local_14 = &stack0xffffffac;
      FUN_00414ff0(puVar1,puVar7,puVar2);
      local_8 = 2;
      FUN_004153c0(*(undefined4 **)((int)this + 8),
                   (int)puVar6 - ((int)*(undefined4 **)((int)this + 8) - (int)puVar1) / 0x34,
                   local_48);
      iVar4 = *(int *)((int)this + 8) + (int)param_1;
      *(int *)((int)this + 8) = iVar4;
      puVar6 = (undefined4 *)(iVar4 - (int)param_1);
    }
    else {
      param_1 = param_3 + (int)param_2 * -0xd;
      local_14 = &stack0xffffffac;
      uVar3 = FUN_00414ff0(param_1,param_3,param_3);
      puVar2 = param_3;
      puVar7 = param_1;
      *(undefined4 *)((int)this + 8) = uVar3;
      param_2 = (undefined4 *)&stack0xffffffa8;
      param_3 = (undefined4 *)&stack0xffffffa4;
      param_1 = (undefined4 *)&stack0xffffffa0;
      FUN_00414db0(&param_1,puVar1,puVar7,puVar2);
      puVar6 = puVar1 + (int)puVar6 * 0xd;
    }
    param_1 = (undefined4 *)&stack0xffffffa0;
    FUN_004148a0(puVar1,puVar6,local_48);
  }
  return;
}

// ===== 0x415b95  FUN_00415b95  (12 байт)
void Catch_00415b95(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + 0x10));
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x415ba1  FUN_00415ba1  (9 байт)
void Catch_00415ba1(void)

{
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x415cc0  FUN_00415cc0  (108 байт)
void __thiscall FUN_00415cc0(void *this,int *param_1,undefined4 *param_2,undefined4 *param_3)

{
  int iVar1;
  
  iVar1 = *(int *)((int)this + 4);
  if (iVar1 != 0) {
    if ((*(int *)((int)this + 8) - iVar1) / 0x34 != 0) {
      iVar1 = ((int)param_2 - iVar1) / 0x34;
      goto LAB_00415d07;
    }
  }
  iVar1 = 0;
LAB_00415d07:
  FUN_004159c0(this,param_2,(undefined4 *)0x1,param_3);
  *param_1 = iVar1 * 0x34 + *(int *)((int)this + 4);
  return;
}

// ===== 0x415d30  FUN_00415d30  (66 байт)
void __fastcall FUN_00415d30(undefined4 *param_1)

{
  *param_1 = &PTR_LAB_004dc43c;
  param_1[1] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  *(undefined1 *)(param_1 + 6) = 1;
  *(undefined1 *)((int)param_1 + 0x19) = 1;
  return;
}

// ===== 0x415d80  FUN_00415d80  (138 байт)
void __thiscall FUN_00415d80(void *this,undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  iVar1 = *(int *)((int)this + 4);
  if ((iVar1 != 0) &&
     ((uint)((*(int *)((int)this + 8) - iVar1) / 0x34) <
      (uint)((*(int *)((int)this + 0xc) - iVar1) / 0x34))) {
    puVar2 = *(undefined4 **)((int)this + 8);
    FUN_00414df0(puVar2,1,param_1);
    *(undefined4 **)((int)this + 8) = puVar2 + 0xd;
    return;
  }
  FUN_00415cc0(this,(int *)&param_1,*(undefined4 **)((int)this + 8),param_1);
  return;
}

// ===== 0x415e30  FUN_00415e30  (30 байт)
undefined4 * __thiscall FUN_00415e30(void *this,byte param_1)

{
  thunk_FUN_004157c0(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x415e50  FUN_00415e50  (5 байт)
void __fastcall thunk_FUN_004157c0(undefined4 *param_1)

{
  int iVar1;
  int iVar2;
  
  *param_1 = &PTR_LAB_004dc43c;
  if (param_1[3] == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = (int)(param_1[4] - param_1[3]) / 0x34;
  }
  if (0 < iVar1) {
    iVar2 = 0;
    do {
      _free(*(void **)(iVar2 + 4 + param_1[3]));
      _free(*(void **)(iVar2 + 8 + param_1[3]));
      _free(*(void **)(iVar2 + 0xc + param_1[3]));
      iVar2 = iVar2 + 0x34;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  if ((void *)param_1[3] != (void *)0x0) {
    _free((void *)param_1[3]);
  }
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  if ((int *)param_1[1] != (int *)0x0) {
    (**(code **)(*(int *)param_1[1] + 4))();
  }
  param_1[1] = 0;
  return;
}

// ===== 0x415e60  FUN_00415e60  (207 байт)
uint __fastcall FUN_00415e60(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  void *pvStack_4c;
  undefined1 *puStack_44;
  int iStack_40;
  undefined4 local_34 [2];
  byte bStack_2a;
  int iStack_28;
  undefined1 auStack_22 [2];
  undefined1 local_20 [2];
  undefined4 uStack_1e;
  short sStack_16;
  short sStack_14;
  short sStack_e;
  
  puVar4 = local_34;
  for (iVar3 = 0xd; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar4 = 0;
    puVar4 = puVar4 + 1;
  }
  iStack_40 = 0x1e;
  puStack_44 = local_20;
  uVar1 = (**(code **)(**(int **)((int)param_1 + 4) + 0x18))();
  if (iStack_28 != 0x4034b50) {
    return uVar1 & 0xffffff00;
  }
  pvStack_4c = (void *)0x415ea3;
  pvStack_4c = operator_new((int)sStack_e + 2);
  (**(code **)(**(int **)((int)param_1 + 4) + 0x18))();
  *(undefined1 *)(sStack_16 + iStack_40) = 0;
  FUN_004146e0(param_1,(int)&puStack_44);
  if (sStack_14 != 0) {
    (**(code **)(**(int **)((int)param_1 + 4) + 8))((int)sStack_14,1);
  }
  if ((bStack_2a & 8) != 0) {
    (**(code **)(**(int **)((int)param_1 + 4) + 0x18))(auStack_22,0xc);
  }
  local_34[0] = (**(code **)(**(int **)((int)param_1 + 4) + 0xc))();
  (**(code **)(**(int **)((int)param_1 + 4) + 8))(uStack_1e,1);
  uVar2 = FUN_00415d80((void *)((int)param_1 + 8),&pvStack_4c);
  return CONCAT31((int3)((uint)uVar2 >> 8),1);
}

// ===== 0x415f30  FUN_00415f30  (115 байт)
undefined4 * __fastcall FUN_00415f30(undefined4 *param_1)

{
  undefined4 *puVar1;
  undefined4 *extraout_EDX;
  
  puVar1 = operator_new(0x20);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    FUN_00415d30(puVar1);
    *extraout_EDX = &PTR_FUN_004dc450;
    extraout_EDX[7] = 0;
    puVar1 = extraout_EDX;
  }
  *param_1 = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x415fb0  FUN_00415fb0  (182 байт)
void __thiscall FUN_00415fb0(void *this,undefined4 *param_1,undefined1 param_2,undefined1 param_3)

{
  undefined4 uVar1;
  int *piVar2;
  int iVar3;
  
  *(undefined1 *)((int)this + 0x18) = param_2;
  *(undefined1 *)((int)this + 0x19) = param_3;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
    if (*(int **)((int)this + 4) != (int *)0x0) {
      (**(code **)(**(int **)((int)this + 4) + 4))();
    }
    *(undefined4 **)((int)this + 4) = param_1;
    do {
      uVar1 = FUN_00415e60(this);
    } while ((char)uVar1 != '\0');
    FUN_00415580(*(undefined4 **)((int)this + 0xc),*(undefined4 **)((int)this + 0x10),
                 ((int)*(undefined4 **)((int)this + 0x10) - (int)*(undefined4 **)((int)this + 0xc))
                 / 0x34);
    piVar2 = *(int **)((int)this + 0xc);
    iVar3 = 0;
    if (piVar2 != *(int **)((int)this + 0x10)) {
      do {
        *piVar2 = iVar3;
        piVar2 = piVar2 + 0xd;
        iVar3 = iVar3 + 1;
      } while (piVar2 != *(int **)((int)this + 0x10));
    }
  }
  return;
}

// ===== 0x416070  FUN_00416070  (187 байт)
undefined4 * __cdecl
FUN_00416070(undefined4 *param_1,undefined4 *param_2,undefined1 param_3,undefined1 param_4)

{
  int *this;
  undefined4 *puVar1;
  int *local_18;
  undefined4 local_14;
  int *local_10;
  
  local_14 = 0;
  puVar1 = FUN_00415f30(&local_18);
  this = (int *)*puVar1;
  local_4._0_1_ = 2;
  local_10 = this;
  if (this != (int *)0x0) {
    (**(code **)*this)();
  }
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  local_18 = (int *)0x0;
  FUN_00415fb0(this,param_2,param_3,param_4);
  *param_1 = this;
  if (this != (int *)0x0) {
    (**(code **)*this)();
  }
  local_14 = 1;
  if (this != (int *)0x0) {
    (**(code **)(*this + 4))();
  }
  return param_1;
}

// ===== 0x416150  FUN_00416150  (38 байт)
void __fastcall FUN_00416150(int param_1)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)(param_1 + 4);
  iVar2 = 0x10;
  do {
    FUN_0041ce20(piVar1,(int)piVar1,(uint *)(param_1 + 0x108));
    piVar1 = piVar1 + 4;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  return;
}

// ===== 0x416250  FUN_00416250  (30 байт)
int __fastcall FUN_00416250(int param_1)

{
  int iVar1;
  
  if (*(int **)(param_1 + 0x104) != (int *)0x0) {
    iVar1 = (**(code **)(**(int **)(param_1 + 0x104) + 0xc))();
    return iVar1 + *(int *)(param_1 + 0x118);
  }
  return 0;
}

// ===== 0x416290  FUN_00416290  (158 байт)
void __fastcall FUN_00416290(undefined4 *param_1)

{
  int iVar1;
  uint uVar2;
  undefined4 *puVar3;
  
  *param_1 = &PTR_LAB_004dc464;
  iVar1 = param_1[0x46];
  if (iVar1 != 0) {
    puVar3 = (undefined4 *)(iVar1 + 4 + (int)param_1);
    for (uVar2 = 0x100U - iVar1 >> 2; uVar2 != 0; uVar2 = uVar2 - 1) {
      *puVar3 = 0;
      puVar3 = puVar3 + 1;
    }
    for (uVar2 = 0x100U - iVar1 & 3; uVar2 != 0; uVar2 = uVar2 - 1) {
      *(undefined1 *)puVar3 = 0;
      puVar3 = (undefined4 *)((int)puVar3 + 1);
    }
    FUN_00416150((int)param_1);
    (**(code **)(*(int *)param_1[0x41] + 0x18))(param_1 + 1,0x100);
  }
  if ((int *)param_1[0x41] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0x41] + 4))();
  }
  param_1[0x41] = 0;
  return;
}

// ===== 0x416330  FUN_00416330  (174 байт)
undefined4 * __thiscall FUN_00416330(void *this,int *param_1,uint param_2,uint param_3)

{
  int *piVar1;
  
  *(undefined ***)this = &PTR_LAB_004dc464;
  *(undefined4 *)((int)this + 0x104) = 0;
  FUN_0041cfe0((uint *)((int)this + 0x108),param_2,param_3);
  piVar1 = FUN_0041cbd0((int *)&param_1);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if (*(int **)((int)this + 0x104) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x104) + 4))();
  }
  *(int *)((int)this + 0x104) = *piVar1;
  if (param_1 != (int *)0x0) {
    (**(code **)(*param_1 + 4))();
  }
  *(undefined4 *)((int)this + 0x118) = 0;
  return this;
}

// ===== 0x4163e0  FUN_004163e0  (20 байт)
void __fastcall FUN_004163e0(int param_1)

{
  *(int *)(param_1 + 0x11c) = *(int *)(param_1 + 0x11c) + 1;
  return;
}

// ===== 0x416400  FUN_00416400  (143 байт)
undefined4 * __thiscall FUN_00416400(void *this,undefined4 *param_1,uint *param_2)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x120);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00416330(this_00,(int *)*param_1,*param_2,param_2[1]);
    *this_00 = &PTR_FUN_004dc480;
    this_00[0x47] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x416490  FUN_00416490  (46 байт)
void __fastcall FUN_00416490(undefined4 *param_1)

{
  param_1[0x47] = param_1[0x47] + -1;
  if ((param_1[0x47] == 0) && (param_1 != (undefined4 *)0x0)) {
    thunk_FUN_00416290(param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x4164c0  FUN_004164c0  (5 байт)
void __fastcall thunk_FUN_00416290(undefined4 *param_1)

{
  int iVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 uStack_4;
  
  *param_1 = &PTR_LAB_004dc464;
  iVar1 = param_1[0x46];
  uStack_4 = 0;
  if (iVar1 != 0) {
    puVar3 = (undefined4 *)(iVar1 + 4 + (int)param_1);
    for (uVar2 = 0x100U - iVar1 >> 2; uVar2 != 0; uVar2 = uVar2 - 1) {
      *puVar3 = 0;
      puVar3 = puVar3 + 1;
    }
    for (uVar2 = 0x100U - iVar1 & 3; uVar2 != 0; uVar2 = uVar2 - 1) {
      *(undefined1 *)puVar3 = 0;
      puVar3 = (undefined4 *)((int)puVar3 + 1);
    }
    FUN_00416150((int)param_1);
    (**(code **)(*(int *)param_1[0x41] + 0x18))(param_1 + 1,0x100);
  }
  uStack_4 = 0xffffffff;
  if ((int *)param_1[0x41] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0x41] + 4))();
  }
  param_1[0x41] = 0;
  return;
}

// ===== 0x4164d0  FUN_004164d0  (120 байт)
int * __cdecl FUN_004164d0(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_10;
  
  piVar2 = FUN_00416400(&local_10,(undefined4 *)&stack0x00000008,(uint *)&stack0x0000000c);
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

// ===== 0x416550  FUN_00416550  (33 байт)
undefined4 __cdecl FUN_00416550(undefined4 param_1,undefined4 param_2)

{
  FUN_0041d3d0(param_1,param_2);
  return param_1;
}

// ===== 0x4165f0  FUN_004165f0  (30 байт)
void __thiscall FUN_004165f0(void *this,undefined4 *param_1)

{
  undefined4 uVar1;
  
  uVar1 = (**(code **)(*(int *)this + 0x3c))();
  *param_1 = uVar1;
  uVar1 = (**(code **)(*(int *)this + 0x38))();
  param_1[1] = uVar1;
  return;
}

// ===== 0x416610  FUN_00416610  (1 байт)
void FUN_00416610(void)

{
  return;
}

// ===== 0x416690  FUN_00416690  (4 байт)
undefined4 __fastcall FUN_00416690(int param_1)

{
  return *(undefined4 *)(param_1 + 4);
}

// ===== 0x4166a0  FUN_004166a0  (47 байт)
undefined4 * __thiscall FUN_004166a0(void *this,byte param_1)

{
  *(undefined ***)this = &PTR_LAB_004dc4a0;
  if (*(void **)((int)this + 0x18) != (void *)0x0) {
    _free(*(void **)((int)this + 0x18));
  }
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x4166d0  FUN_004166d0  (65 байт)
undefined4 __cdecl FUN_004166d0(undefined4 param_1)

{
  switch(param_1) {
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
    return 0x20;
  case 6:
  case 7:
  case 8:
  case 9:
  case 10:
  case 0xb:
  case 0xc:
    return 0x10;
  case 0xd:
  case 0xe:
  case 0xf:
  case 0x10:
  case 0x11:
    return 8;
  default:
    param_1 = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&param_1,&DAT_4f8030);
  }
}

// ===== 0x416740  FUN_00416740  (17 байт)
uint __cdecl FUN_00416740(undefined4 param_1)

{
  uint uVar1;
  
  uVar1 = FUN_004166d0(param_1);
  return uVar1 >> 3;
}

// ===== 0x416760  FUN_00416760  (69 байт)
undefined4 __cdecl FUN_00416760(undefined4 param_1)

{
  switch(param_1) {
  case 1:
  case 2:
    return 0xff000000;
  default:
    return 0;
  case 5:
    return 0xff0000;
  case 7:
    return 0x8000;
  case 9:
    return 0xf000;
  case 0xb:
  case 0xc:
    return 0xff00;
  case 0x10:
    return 0xc0;
  case 0x11:
    return 0xff;
  }
}

// ===== 0x4167e0  FUN_004167e0  (69 байт)
undefined4 __cdecl FUN_004167e0(undefined4 param_1)

{
  switch(param_1) {
  case 1:
  case 3:
    return 0xff0000;
  case 2:
  case 4:
    return 0xff;
  case 5:
  case 6:
    return 0xf800;
  case 7:
  case 8:
    return 0x7c00;
  case 9:
  case 10:
    return 0xf00;
  default:
    return 0;
  case 0xf:
    return 0xe0;
  case 0x10:
    return 0x30;
  }
}

// ===== 0x416860  FUN_00416860  (63 байт)
undefined4 __cdecl FUN_00416860(undefined4 param_1)

{
  switch(param_1) {
  case 1:
  case 2:
  case 3:
  case 4:
    return 0xff00;
  case 5:
  case 6:
    return 0x7e0;
  case 7:
  case 8:
    return 0x3e0;
  case 9:
  case 10:
    return 0xf0;
  default:
    return 0;
  case 0xf:
    return 0x1c;
  case 0x10:
    return 0xc;
  }
}

// ===== 0x4168d0  FUN_004168d0  (57 байт)
undefined4 __cdecl FUN_004168d0(undefined4 param_1)

{
  switch(param_1) {
  case 1:
  case 3:
    return 0xff;
  case 2:
  case 4:
    return 0xff0000;
  case 5:
  case 6:
  case 7:
  case 8:
    return 0x1f;
  case 9:
  case 10:
    return 0xf;
  default:
    return 0;
  case 0xf:
  case 0x10:
    return 3;
  }
}

// ===== 0x416940  FUN_00416940  (196 байт)
uint * __cdecl FUN_00416940(char *param_1,char *param_2)

{
  char cVar1;
  char *pcVar2;
  uint uVar3;
  uint uVar4;
  uint *_String;
  char *pcVar5;
  uint *puVar6;
  int iVar7;
  
  pcVar2 = param_1;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  uVar3 = (int)pcVar2 - (int)(param_1 + 1);
  pcVar2 = param_2;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  uVar4 = (int)pcVar2 - (int)(param_2 + 1);
  if (((uVar3 != 0) && (uVar4 != 0)) && (uVar4 <= uVar3)) {
    _String = operator_new(uVar3 + 1);
    if (_String != (uint *)0x0) {
      pcVar2 = operator_new(uVar4 + 1);
      if (pcVar2 != (char *)0x0) {
        pcVar5 = param_1;
        do {
          cVar1 = *pcVar5;
          pcVar5[(int)_String - (int)param_1] = cVar1;
          pcVar5 = pcVar5 + 1;
        } while (cVar1 != '\0');
        iVar7 = (int)pcVar2 - (int)param_2;
        do {
          cVar1 = *param_2;
          param_2[iVar7] = cVar1;
          param_2 = param_2 + 1;
        } while (cVar1 != '\0');
        __strupr((char *)_String);
        __strupr(pcVar2);
        puVar6 = FUN_00480a30(_String,pcVar2);
        if (puVar6 != (uint *)0x0) {
          puVar6 = (uint *)((int)puVar6 + ((int)param_1 - (int)_String));
        }
        _free(_String);
        _free(pcVar2);
        return puVar6;
      }
      _free(_String);
    }
  }
  return (uint *)0x0;
}

// ===== 0x416a10  FUN_00416a10  (159 байт)
uint __thiscall FUN_00416a10(void *this,int *param_1,undefined4 param_2)

{
  int *piVar1;
  undefined4 uVar2;
  uint in_EAX;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  
  uVar2 = param_2;
  piVar1 = param_1;
  if ((-1 < *param_1) && (in_EAX = param_1[1], -1 < (int)in_EAX)) {
    uVar3 = FUN_00416740(param_2);
    *(int *)((int)this + 8) = *piVar1;
    *(int *)((int)this + 0xc) = piVar1[1];
    uVar5 = (*piVar1 + 3) * uVar3 + 7 & 0xfffffff8;
    *(uint *)((int)this + 0x10) = uVar5;
    uVar5 = piVar1[1] * uVar5 + uVar3 * 3;
    *(undefined4 *)((int)this + 0x14) = uVar2;
    param_1 = operator_new(uVar5);
    *(int **)((int)this + 0x18) = param_1;
    if (param_1 == (int *)0x0) {
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(&param_1,&DAT_4e97d8);
    }
    for (uVar6 = uVar5 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
      *param_1 = 0;
      param_1 = param_1 + 1;
    }
    for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
      *(undefined1 *)param_1 = 0;
      param_1 = (int *)((int)param_1 + 1);
    }
    iVar4 = *(int *)((int)this + 0x18) + uVar3 * 3;
    *(int *)((int)this + 0x1c) = iVar4;
    return CONCAT31((int3)((uint)iVar4 >> 8),1);
  }
  return in_EAX & 0xffffff00;
}

// ===== 0x416ab0  FUN_00416ab0  (112 байт)
int * __thiscall FUN_00416ab0(void *this,undefined4 *param_1)

{
  int *local_14;
  void *local_10;
  
  *(undefined4 **)this = param_1;
  local_10 = this;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  local_14 = *(int **)this;
  if (local_14 == (int *)0x0) {
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_14,&DAT_4e9810);
  }
  (**(code **)(*local_14 + 0x18))((int)this + 4);
  return this;
}

// ===== 0x416b20  FUN_00416b20  (85 байт)
void __fastcall FUN_00416b20(int *param_1)

{
  
  (**(code **)(*(int *)*param_1 + 0x1c))();
  if ((int *)*param_1 != (int *)0x0) {
    (**(code **)(*(int *)*param_1 + 4))();
  }
  *param_1 = 0;
  return;
}

// ===== 0x416b80  FUN_00416b80  (127 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Removing unreachable block (ram,0x00416bd3) */

undefined4 FUN_00416b80(int *param_1)

{
  uint unaff_retaddr;
  undefined1 local_20 [4];
  void *pvStack_1c;
  uint local_10;
  
  local_10 = DAT_512dfc ^ unaff_retaddr;
  (**(code **)(*param_1 + 0x18))(local_20,0x10);
  (**(code **)(*param_1 + 8))(0xfffffff0);
  return 3;
}

// ===== 0x416c00  FUN_00416c00  (211 байт)
uint __cdecl FUN_00416c00(char *param_1,int *param_2,int param_3)

{
  uint *puVar1;
  undefined4 uVar2;
  undefined1 uVar3;
  
  uVar3 = 0;
  if (param_2 == (int *)0x0) {
    return (uint)ExceptionList & 0xffffff00;
  }
  if (*(int *)(param_3 + 4) == 1) {
LAB_00416cb2:
    uVar2 = FUN_0041e4d0(param_1,param_2);
  }
  else if (*(int *)(param_3 + 4) == 2) {
    uVar2 = FUN_0041f100((int)param_1,param_2,param_3);
  }
  else {
    puVar1 = FUN_00416940(param_1,".tga");
    if (puVar1 == (uint *)0x0) {
      puVar1 = FUN_00416940(param_1,".bmp");
      uVar2 = 0;
      if (puVar1 == (uint *)0x0) goto LAB_00416cbe;
      goto LAB_00416cb2;
    }
    uVar2 = FUN_0041f100((int)param_1,param_2,param_3);
  }
  uVar3 = (undefined1)uVar2;
LAB_00416cbe:
  return CONCAT31((int3)((uint)uVar2 >> 8),uVar3);
}

// ===== 0x416ce0  FUN_00416ce0  (26 байт)
void __fastcall FUN_00416ce0(int *param_1)

{
  param_1[8] = param_1[8] + -1;
  if ((param_1[8] == 0) && (param_1 != (int *)0x0)) {
    (**(code **)(*param_1 + 0x34))(1);
  }
  return;
}

// ===== 0x416d00  FUN_00416d00  (30 байт)
undefined4 * __thiscall FUN_00416d00(void *this,byte param_1)

{
  FUN_00416d20(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x416d20  FUN_00416d20  (21 байт)
void __fastcall FUN_00416d20(undefined4 *param_1)

{
  *param_1 = &PTR_LAB_004dc4a0;
  if ((void *)param_1[6] != (void *)0x0) {
    _free((void *)param_1[6]);
  }
  return;
}

// ===== 0x416d40  FUN_00416d40  (279 байт)
undefined4 * __cdecl FUN_00416d40(undefined4 *param_1,int *param_2)

{
  int iVar1;
  int **ppiVar2;
  int *local_18;
  undefined4 local_14;
  undefined1 *local_10;
  
  local_14 = 0;
  local_18 = (int *)0x0;
  if (param_2 != (int *)0x0) {
    local_10 = &stack0xffffffdc;
    iVar1 = FUN_00416b80(param_2);
    (**(code **)(*param_2 + 8))();
    if (iVar1 == 2) {
      local_10 = &stack0xffffffd8;
      ppiVar2 = &local_18;
      if (local_18 != (int *)0x0) {
        (**(code **)(*local_18 + 4))();
      }
      local_10 = &stack0xffffffd4;
      local_18 = (int *)0x0;
      FUN_0041e720(param_2,(int *)ppiVar2);
    }
    else if (iVar1 == 3) {
      local_10 = &stack0xffffffd8;
      if (local_18 != (int *)0x0) {
        (**(code **)(*local_18 + 4))();
      }
      local_10 = &stack0xffffffd4;
      local_18 = (int *)0x0;
      FUN_0041f5d0(param_2);
    }
  }
  *param_1 = local_18;
  if (local_18 != (int *)0x0) {
    (**(code **)*local_18)();
  }
  local_14 = 1;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  return param_1;
}

// ===== 0x416e60  FUN_00416e60  (218 байт)
undefined4 * __cdecl FUN_00416e60(undefined4 *param_1,int *param_2,undefined4 param_3)

{
  int *this;
  uint uVar1;
  int *local_14;
  int *local_10;
  
  this = operator_new(0x24);
  if (this == (int *)0x0) {
    this = (int *)0x0;
  }
  else {
    this[1] = 0;
    this[6] = 0;
    this[7] = 0;
    *this = (int)&PTR_FUN_004dc4e8;
    this[8] = 0;
  }
  local_14 = this;
  if (this != (int *)0x0) {
    (**(code **)*this)();
  }
  local_10 = this;
  if (this != (int *)0x0) {
    (**(code **)*this)();
  }
  if (this != (int *)0x0) {
    (**(code **)(*this + 4))();
    uVar1 = FUN_00416a10(this,param_2,param_3);
    if ((char)uVar1 == '\0') {
      *param_1 = 0;
    }
    else {
      *param_1 = this;
      (**(code **)*this)();
    }
    (**(code **)(*this + 4))();
    return param_1;
  }
  local_14 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_14,&DAT_4e97d8);
}

// ===== 0x416f40  FUN_00416f40  (366 байт)
undefined4 * __fastcall FUN_00416f40(int *param_1)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  int *unaff_EBX;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *unaff_retaddr;
  int iStack_38;
  int local_30;
  int local_2c;
  int *piStack_28;
  undefined4 *puStack_24;
  int iStack_20;
  int *piStack_1c;
  undefined4 *puStack_18;
  int iStack_14;
  void *pvStack_10;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  local_30 = 0;
  (**(code **)(*param_1 + 0x10))();
  uVar1 = (**(code **)(*param_1 + 0x14))();
  FUN_00416e60((undefined4 *)&stack0xffffffc4,&local_30,uVar1);
  FUN_00416ab0(&piStack_1c,unaff_EBX);
  puStack_8._0_1_ = 2;
  FUN_00416ab0(&piStack_28,param_1);
  uVar1 = (**(code **)(*param_1 + 0x14))();
  uVar2 = FUN_00416740(uVar1);
  iStack_38 = 0;
  if (local_2c != 0) {
    do {
      puVar4 = puStack_24;
      puVar5 = puStack_18;
      for (uVar3 = uVar2 * local_30 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
        *puVar5 = *puVar4;
        puVar4 = puVar4 + 1;
        puVar5 = puVar5 + 1;
      }
      for (uVar3 = uVar2 * local_30 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
        *(undefined1 *)puVar5 = *(undefined1 *)puVar4;
        puVar4 = (undefined4 *)((int)puVar4 + 1);
        puVar5 = (undefined4 *)((int)puVar5 + 1);
      }
      puStack_18 = (undefined4 *)((int)puStack_18 + iStack_14);
      puStack_24 = (undefined4 *)((int)puStack_24 + iStack_20);
      iStack_38 = iStack_38 + 1;
    } while (iStack_38 != local_2c);
  }
  *unaff_retaddr = unaff_EBX;
  if (unaff_EBX != (int *)0x0) {
    (**(code **)*unaff_EBX)();
  }
  puStack_8._0_1_ = 4;
  (**(code **)(*piStack_28 + 0x1c))();
  puStack_8._0_1_ = 2;
  if (piStack_28 != (int *)0x0) {
    (**(code **)(*piStack_28 + 4))();
  }
  piStack_28 = (int *)0x0;
  puStack_8._0_1_ = 5;
  (**(code **)(*piStack_1c + 0x1c))();
  puStack_8._0_1_ = 1;
  if (piStack_1c != (int *)0x0) {
    (**(code **)(*piStack_1c + 4))();
  }
  piStack_1c = (int *)0x0;
  if (unaff_EBX != (int *)0x0) {
    (**(code **)(*unaff_EBX + 4))();
  }
  return unaff_retaddr;
}

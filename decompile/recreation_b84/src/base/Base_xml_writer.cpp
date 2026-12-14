// XML Writer (лог игры)
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x4170b0–0x418f60, функций: 49.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x4170b0  FUN_004170b0  (6 байт)
DWORD GetTickCount(void)

{
  DWORD DVar1;
  
                    /* WARNING: Could not recover jumptable at 0x004170b0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DVar1 = GetTickCount();
  return DVar1;
}

// ===== 0x4170c0  FUN_004170c0  (6 байт)
UINT GetDoubleClickTime(void)

{
  UINT UVar1;
  
                    /* WARNING: Could not recover jumptable at 0x004170c0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  UVar1 = GetDoubleClickTime();
  return UVar1;
}

// ===== 0x4170d0  FUN_004170d0  (78 байт)
void __cdecl FUN_004170d0(int *param_1,short *param_2)

{
  int iVar1;
  int iVar2;
  void *unaff_ESI;
  
  iVar1 = *param_1;
  iVar2 = FUN_00480bca(param_2);
  (**(code **)(iVar1 + 0x18))(param_2,iVar2 << 1);
  return;
}

// ===== 0x417120  FUN_00417120  (119 байт)
void __cdecl FUN_00417120(int *param_1,undefined4 *param_2)

{
  int local_18;
  undefined4 local_14;
  
  if (param_2 != (undefined4 *)0x0) {
    FUN_00413530(&local_18,param_2);
    local_4._0_1_ = 2;
    (**(code **)(*param_1 + 0x18))(local_14);
    FUN_00413590(&local_18);
  }
  return;
}

// ===== 0x4171a0  FUN_004171a0  (68 байт)
void __cdecl FUN_004171a0(int *param_1)

{
  
  FUN_004170d0(param_1,(short *)&DAT_4dc528);
  return;
}

// ===== 0x4171f0  FUN_004171f0  (121 байт)
void __cdecl FUN_004171f0(undefined4 param_1,int param_2,undefined4 param_3,int *param_4)

{
  int *piVar1;
  void *unaff_retaddr;
  int local_14;
  
  piVar1 = FUN_004141d0(&local_14,param_2,1);
  local_14 = 0x417245;
  FUN_00417120(param_4,(undefined4 *)*piVar1);
  (*pcRam4e99dcbc)();
  return;
}

// ===== 0x417270  FUN_00417270  (69 байт)
void __cdecl FUN_00417270(int *param_1)

{
  undefined4 local_10;
  
  local_10 = 0xfeff;
  (**(code **)(*param_1 + 0x18))(&local_10);
  return;
}

// ===== 0x4172c0  FUN_004172c0  (161 байт)
void __cdecl FUN_004172c0(int *param_1,int param_2,int param_3)

{
  undefined4 unaff_ESI;
  int *piVar1;
  
  piVar1 = (int *)&stack0xffffffe4;
  FUN_004170d0(param_1,L"<?xml version=\"");
  FUN_004171f0(param_1,param_2,unaff_ESI,piVar1);
  FUN_004170d0(param_1,(short *)&DAT_4dc540);
  FUN_004171f0(param_1,param_3,unaff_ESI,piVar1);
  FUN_004170d0(param_1,L"\"?>\r\n\r\n");
  return;
}

// ===== 0x417370  FUN_00417370  (102 байт)
void __cdecl FUN_00417370(int *param_1,undefined4 *param_2)

{
  
  FUN_004170d0(param_1,(short *)&DAT_4dc564);
  FUN_00417120(param_1,param_2);
  return;
}

// ===== 0x4173e0  FUN_004173e0  (119 байт)
void __cdecl FUN_004173e0(int *param_1,short *param_2)

{
  int *piVar1;
  int *local_14;
  undefined1 *local_10;
  
  piVar1 = FUN_00413f70((int *)&local_14,param_2);
  local_10 = &stack0xffffffe4;
  local_4._0_1_ = 1;
  FUN_00417370(param_1,(undefined4 *)*piVar1);
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  return;
}

// ===== 0x417460  FUN_00417460  (68 байт)
void __cdecl FUN_00417460(int *param_1)

{
  
  FUN_004170d0(param_1,L"/>\r\n");
  return;
}

// ===== 0x4174b0  FUN_004174b0  (68 байт)
void __cdecl FUN_004174b0(int *param_1)

{
  
  FUN_004170d0(param_1,(short *)&DAT_4dc574);
  return;
}

// ===== 0x417500  FUN_00417500  (124 байт)
void __cdecl FUN_00417500(int *param_1,undefined4 *param_2)

{
  
  FUN_004170d0(param_1,(short *)&DAT_4dc57c);
  FUN_00417120(param_1,param_2);
  FUN_004170d0(param_1,(short *)&DAT_4dc574);
  return;
}

// ===== 0x417580  FUN_00417580  (119 байт)
void __cdecl FUN_00417580(int *param_1,short *param_2)

{
  int *piVar1;
  int *local_14;
  undefined1 *local_10;
  
  piVar1 = FUN_00413f70((int *)&local_14,param_2);
  local_10 = &stack0xffffffe4;
  local_4._0_1_ = 1;
  FUN_00417500(param_1,(undefined4 *)*piVar1);
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  return;
}

// ===== 0x417600  FUN_00417600  (181 байт)
void __cdecl FUN_00417600(int *param_1,undefined4 *param_2,undefined4 *param_3)

{
  
  if (param_3 != (undefined4 *)0x0) {
    FUN_004170d0(param_1,(short *)&DAT_4dc590);
    FUN_00417120(param_1,param_2);
    FUN_004170d0(param_1,(short *)&DAT_4dc588);
    FUN_00417120(param_1,param_3);
    FUN_004170d0(param_1,(short *)&DAT_4dc584);
  }
  return;
}

// ===== 0x4176c0  FUN_004176c0  (137 байт)
void __cdecl FUN_004176c0(int *param_1,short *param_2,undefined4 *param_3)

{
  int *piVar1;
  int *local_14;
  undefined1 *local_10;
  
  local_10 = &stack0xffffffe8;
  uStack_3 = 0;
  piVar1 = FUN_00413f70((int *)&local_14,param_2);
  local_10 = &stack0xffffffe0;
  FUN_00417600(param_1,(undefined4 *)*piVar1,param_3);
  _local_4 = CONCAT31(uStack_3,1);
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  return;
}

// ===== 0x417750  FUN_00417750  (178 байт)
void __cdecl FUN_00417750(int *param_1,short *param_2,short *param_3)

{
  int *piVar1;
  undefined4 *puVar2;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  piVar1 = FUN_00413f70((int *)&local_14,param_3);
  puVar2 = (undefined4 *)*piVar1;
  local_10 = &stack0xffffffe4;
  local_4._0_1_ = 2;
  piVar1 = FUN_00413f70((int *)&local_18,param_2);
  local_10 = &stack0xffffffdc;
  local_4._0_1_ = 4;
  FUN_00417600(param_1,(undefined4 *)*piVar1,puVar2);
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

// ===== 0x417810  FUN_00417810  (134 байт)
void __cdecl
FUN_00417810(undefined4 param_1,undefined4 param_2,int param_3,int *param_4,undefined4 *param_5)

{
  int *piVar1;
  void *unaff_retaddr;
  
  piVar1 = FUN_004141d0((int *)&stack0xffffffec,param_3,1);
  FUN_00417600(param_4,param_5,(undefined4 *)*piVar1);
  (*pcRam4e9accbc)();
  return;
}

// ===== 0x4178a0  FUN_004178a0  (180 байт)
void __cdecl
FUN_004178a0(undefined4 param_1,undefined4 param_2,int param_3,int *param_4,short *param_5)

{
  int *piVar1;
  void *unaff_retaddr;
  undefined4 *puVar2;
  int *piStack_c;
  int *piStack_8;
  undefined1 *local_4;
  
  piStack_8 = (int *)&LAB_00489110;
  piStack_c = ExceptionList;
  piVar1 = FUN_004141d0((int *)&stack0xffffffec,param_3,1);
  puVar2 = (undefined4 *)*piVar1;
  piVar1 = FUN_00413f70((int *)&piStack_c,param_5);
  FUN_00417600(param_4,(undefined4 *)*piVar1,puVar2);
  if (piStack_c != (int *)0x0) {
    (**(code **)(*piStack_c + 4))();
  }
  piStack_c = (int *)0x0;
  if (piStack_8 != (int *)0x0) {
    (**(code **)(*piStack_8 + 4))();
  }
  return;
}

// ===== 0x417960  FUN_00417960  (365 байт)
void __cdecl FUN_00417960(int *param_1,undefined4 param_2,void *param_3)

{
  int *piVar1;
  int *piVar2;
  int *unaff_retaddr;
  undefined1 uStack00000014;
  int *in_stack_0000001c;
  undefined4 *in_stack_00000020;
  int *in_stack_fffffff0;
  int *local_4;
  
  piVar2 = ExceptionList;
  FUN_004141d0((int *)&stack0xffffffe4,(int)param_3,1);
  piVar1 = FUN_004140a0((undefined4 *)&stack0xfffffff4,in_stack_fffffff0,(short *)&DAT_4dc52c);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if (in_stack_fffffff0 != (int *)0x0) {
    (**(code **)(*in_stack_fffffff0 + 4))();
  }
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  piVar2 = FUN_004141d0((int *)&puStack_8,(int)in_stack_0000001c,1);
  uStack00000014 = 4;
  piVar2 = FUN_00413fb0((undefined4 *)&stack0x00000000,local_4,(int *)*piVar2);
  uStack00000014 = 5;
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if (local_4 != (int *)0x0) {
    (**(code **)(*local_4 + 4))();
  }
  uStack00000014 = 4;
  if (unaff_retaddr != (int *)0x0) {
    (**(code **)(*unaff_retaddr + 4))();
  }
  uStack00000014 = 2;
  if (param_1 != (int *)0x0) {
    (**(code **)(*param_1 + 4))();
  }
  FUN_00417600(in_stack_0000001c,in_stack_00000020,local_4);
  uStack00000014 = 1;
  if (local_4 != (int *)0x0) {
    (**(code **)(*local_4 + 4))();
  }
  return;
}

// ===== 0x417ad0  FUN_00417ad0  (86 байт)
void __cdecl FUN_00417ad0(int *param_1,undefined4 param_2,undefined4 *param_3)

{
  
  FUN_00417960(param_1,param_2,(void *)*param_3);
  return;
}

// ===== 0x417b30  FUN_00417b30  (104 байт)
void __cdecl FUN_00417b30(int *param_1,undefined4 *param_2,char param_3)

{
  undefined4 *puVar1;
  
  puVar1 = &STR_true;
  if (param_3 == '\0') {
    puVar1 = &STR_false;
  }
  FUN_00417600(param_1,param_2,(undefined4 *)*puVar1);
  return;
}

// ===== 0x417ba0  FUN_00417ba0  (34 байт)
void __fastcall FUN_00417ba0(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)(param_1 + 4);
  iVar2 = (**(code **)(**(int **)(param_1 + 0x10) + 0x18))(iVar1,0x1000);
  *(int *)(param_1 + 0xc) = iVar1;
  *(int *)(param_1 + 8) = iVar2 + iVar1;
  return;
}

// ===== 0x417bd0  FUN_00417bd0  (126 байт)
undefined4 * __thiscall FUN_00417bd0(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x14);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_0041fe40(this_00,*param_1);
    *this_00 = &PTR_FUN_004dc594;
    this_00[4] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x417c50  FUN_00417c50  (126 байт)
undefined4 * __thiscall FUN_00417c50(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_0041ff50(this_00,*param_1);
    *this_00 = &PTR_FUN_004dc5a0;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x417cd0  FUN_00417cd0  (119 байт)
undefined4 * __thiscall FUN_00417cd0(void *this,undefined4 *param_1)

{
  void *pvVar1;
  
  FUN_0041ff70(this);
  *(undefined ***)this = &PTR_FUN_004dc5ac;
  local_4._0_1_ = 1;
  *(undefined4 **)((int)this + 0x10) = param_1;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  pvVar1 = operator_new(0x1000);
  *(void **)((int)this + 4) = pvVar1;
  *(void **)((int)this + 8) = pvVar1;
  FUN_00417ba0((int)this);
  return this;
}

// ===== 0x417d50  FUN_00417d50  (105 байт)
void __fastcall FUN_00417d50(undefined4 *param_1)

{
  
  *param_1 = &PTR_FUN_004dc5ac;
  _free((void *)param_1[1]);
  if ((int *)param_1[4] != (int *)0x0) {
    (**(code **)(*(int *)param_1[4] + 4))();
  }
  param_1[4] = 0;
  FUN_0041ff90(param_1);
  return;
}

// ===== 0x417dc0  FUN_00417dc0  (37 байт)
void __fastcall FUN_00417dc0(undefined4 *param_1)

{
  param_1[4] = param_1[4] + -1;
  if ((param_1[4] == 0) && (param_1 != (undefined4 *)0x0)) {
    thunk_FUN_0041fd40(param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x417df0  FUN_00417df0  (5 байт)
void __fastcall thunk_FUN_0041fd40(undefined4 *param_1)

{
  *param_1 = &PTR_LAB_004ddc48;
  if ((undefined4 *)param_1[3] != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)param_1[3])(1);
  }
  return;
}

// ===== 0x417e00  FUN_00417e00  (37 байт)
void __fastcall FUN_00417e00(undefined4 *param_1)

{
  param_1[3] = param_1[3] + -1;
  if ((param_1[3] == 0) && (param_1 != (undefined4 *)0x0)) {
    thunk_FUN_0041fe90(param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x417e30  FUN_00417e30  (5 байт)
void __fastcall thunk_FUN_0041fe90(undefined4 *param_1)

{
  *param_1 = &PTR_LAB_004ddc54;
  if ((undefined4 *)param_1[1] != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)param_1[1])(1);
  }
  return;
}

// ===== 0x417e40  FUN_00417e40  (30 байт)
undefined4 * __thiscall FUN_00417e40(void *this,byte param_1)

{
  FUN_00417d50(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x417e60  FUN_00417e60  (535 байт)
int * __cdecl FUN_00417e60(int *param_1,int *param_2,void *param_3)

{
  undefined4 *puVar1;
  int *piVar2;
  undefined4 *local_24;
  int *local_20;
  int *local_1c;
  int *piStack_18;
  int *local_14;
  undefined1 *puStack_10;
  
  local_14 = (int *)0x0;
  if (param_3 == (void *)0x0) {
    (**(code **)(*param_2 + 0x18))(&param_3);
    (**(code **)(*param_2 + 8))(0xfffffffe,1);
    if (((short)param_3 == -0x101) || ((short)param_3 == -2)) {
      puStack_10 = operator_new(0x14);
      local_4._0_1_ = 5;
      if (puStack_10 == (undefined1 *)0x0) {
        local_24 = (undefined4 *)0x0;
      }
      else {
        local_24 = (undefined4 *)&stack0xffffffd0;
        local_24 = FUN_00417cd0(puStack_10,param_2);
      }
      local_4._0_1_ = 0;
      piVar2 = FUN_00417c50(&local_14,&local_24);
      puVar1 = (undefined4 *)*piVar2;
      *param_1 = (int)puVar1;
      piStack_18 = local_14;
      if (puVar1 != (undefined4 *)0x0) {
        (**(code **)*puVar1)();
        piStack_18 = local_14;
      }
    }
    else {
      local_24 = operator_new(0x14);
      local_4._0_1_ = 7;
      if (local_24 == (undefined4 *)0x0) {
        local_24 = (undefined4 *)0x0;
      }
      else {
        puStack_10 = &stack0xffffffd0;
        local_24 = FUN_00417cd0(local_24,param_2);
      }
      local_4._0_1_ = 0;
      piVar2 = FUN_00417bd0(&piStack_18,&local_24);
      puVar1 = (undefined4 *)*piVar2;
      *param_1 = (int)puVar1;
      if (puVar1 != (undefined4 *)0x0) {
        (**(code **)*puVar1)();
      }
    }
  }
  else if (param_3 == (void *)0x1) {
    param_3 = operator_new(0x14);
    local_4._0_1_ = 1;
    if (param_3 == (void *)0x0) {
      local_24 = (undefined4 *)0x0;
    }
    else {
      local_24 = (undefined4 *)&stack0xffffffd0;
      local_24 = FUN_00417cd0(param_3,param_2);
    }
    local_4._0_1_ = 0;
    piVar2 = FUN_00417bd0(&local_1c,&local_24);
    puVar1 = (undefined4 *)*piVar2;
    *param_1 = (int)puVar1;
    piStack_18 = local_1c;
    if (puVar1 != (undefined4 *)0x0) {
      (**(code **)*puVar1)();
      piStack_18 = local_1c;
    }
  }
  else {
    if (param_3 != (void *)0x2) {
      *param_1 = 0;
      return param_1;
    }
    param_3 = operator_new(0x14);
    local_4._0_1_ = 3;
    if (param_3 == (void *)0x0) {
      local_24 = (undefined4 *)0x0;
    }
    else {
      local_24 = (undefined4 *)&stack0xffffffd0;
      local_24 = FUN_00417cd0(param_3,param_2);
    }
    local_4._0_1_ = 0;
    piVar2 = FUN_00417c50(&local_20,&local_24);
    puVar1 = (undefined4 *)*piVar2;
    *param_1 = (int)puVar1;
    piStack_18 = local_20;
    if (puVar1 != (undefined4 *)0x0) {
      (**(code **)*puVar1)();
      piStack_18 = local_20;
    }
  }
  if (piStack_18 != (int *)0x0) {
    (**(code **)(*piStack_18 + 4))();
  }
  return param_1;
}

// ===== 0x418080  FUN_00418080  (25 байт)
void __fastcall FUN_00418080(undefined4 *param_1)

{
  void *_Memory;
  
  _Memory = (void *)*param_1;
  if (_Memory != (void *)0x0) {
    FUN_00420130((int)_Memory);
    _free(_Memory);
  }
  return;
}

// ===== 0x4180a0  FUN_004180a0  (119 байт)
undefined4 * __thiscall FUN_004180a0(void *this,undefined4 *param_1)

{
  void *pvVar1;
  
  pvVar1 = operator_new(0x21c);
  if (pvVar1 == (void *)0x0) {
    pvVar1 = (void *)0x0;
  }
  else {
    pvVar1 = FUN_00422190(pvVar1,(undefined4 *)*param_1);
  }
  *(void **)this = pvVar1;
  return this;
}

// ===== 0x418120  FUN_00418120  (16 байт)
void __fastcall FUN_00418120(undefined4 *param_1)

{
  *param_1 = &PTR_LAB_004dc5b4;
  param_1[1] = 0;
  return;
}

// ===== 0x418130  FUN_00418130  (34 байт)
int * __thiscall FUN_00418130(void *this,int *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = *(undefined4 **)((int)this + 4);
  *param_1 = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x4181c0  FUN_004181c0  (108 байт)
void FUN_004181c0(void)

{
  void *local_10;
  
  FUN_004180a0(&local_10,(undefined4 *)&stack0x00000004);
  local_4._0_1_ = 1;
  FUN_004226a0(local_10);
  if (local_10 != (void *)0x0) {
    FUN_00420130((int)local_10);
    _free(local_10);
  }
  return;
}

// ===== 0x418230  FUN_00418230  (185 байт)
undefined4 * __cdecl FUN_00418230(undefined4 *param_1)

{
  undefined4 *puVar1;
  int *extraout_ECX;
  int *piVar2;
  
  puVar1 = operator_new(0xc);
  if (puVar1 == (undefined4 *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    FUN_00418120(puVar1);
    *extraout_ECX = (int)&PTR_FUN_004dc5c8;
    extraout_ECX[2] = 0;
    piVar2 = extraout_ECX;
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
  *param_1 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  return param_1;
}

// ===== 0x4182f0  FUN_004182f0  (10 байт)
void __cdecl FUN_004182f0(undefined4 param_1)

{
  DAT_513e40 = param_1;
  return;
}

// ===== 0x418300  FUN_00418300  (47 байт)
undefined4 FUN_00418300(void)

{
  bool bVar1;
  undefined3 extraout_var;
  
  if (DAT_513e40 == 0) {
    bVar1 = FUN_00422790();
    if (CONCAT31(extraout_var,bVar1) != 0) {
      return 1;
    }
  }
  else {
    if (DAT_513e40 == 1) {
      return 0;
    }
    if (DAT_513e40 == 2) {
      return 1;
    }
  }
  return 0;
}

// ===== 0x418330  FUN_00418330  (10 байт)
void __cdecl FUN_00418330(undefined4 param_1)

{
  DAT_513e44 = param_1;
  return;
}

// ===== 0x418340  FUN_00418340  (6 байт)
undefined4 FUN_00418340(void)

{
  return DAT_513e44;
}

// ===== 0x418350  FUN_00418350  (50 байт)
void __cdecl FUN_00418350(undefined2 *param_1,uint *param_2,int param_3)

{
  byte bVar2;
  uint uVar1;
  
  do {
    uVar1 = *param_2 & 0xf8fcf8;
    bVar2 = (byte)(uVar1 >> 8);
    *param_1 = CONCAT11(bVar2 >> 5 | (byte)(uVar1 >> 0x10),
                        (char)(CONCAT11(bVar2 >> 2,(char)uVar1) >> 3));
    param_2 = param_2 + 1;
    param_3 = param_3 + -1;
    param_1 = param_1 + 1;
  } while (param_3 != 0);
  return;
}

// ===== 0x418690  FUN_00418690  (164 байт)
void __cdecl FUN_00418690(int *param_1,uint *param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  
  for (uVar2 = param_3 >> 1; uVar2 != 0; uVar2 = uVar2 - 1) {
    uVar1 = *param_2;
    param_1[1] = ((uVar1 >> 2 & 0x7c000 | uVar1 & 0x7e00000) >> 3 | uVar1 & 0xf80000ff) >> 8;
    *param_1 = (((uVar1 & 0xf800) << 3 | uVar1 & 0x7e0) << 2 | uVar1 & 0x1f) << 3;
    param_1 = param_1 + 2;
    param_2 = param_2 + 1;
  }
  if ((param_3 & 1) != 0) {
    uVar2 = (uint)(ushort)*param_2;
    *param_1 = (((uVar2 & 0xf800) << 3 | uVar2 & 0x7e0) << 2 | uVar2 & 0x1f) << 3;
  }
  return;
}

// ===== 0x418850  FUN_00418850  (38 байт)
void __cdecl FUN_00418850(byte *param_1,int param_2,int param_3)

{
  byte *pbVar1;
  byte *pbVar2;
  
  pbVar2 = param_1 + param_3;
  for (; param_1 != pbVar2; param_1 = param_1 + 1) {
    pbVar1 = (byte *)(param_2 + 1);
    param_2 = param_2 + 2;
    *param_1 = *pbVar1 & 0xf0;
  }
  return;
}

// ===== 0x418920  FUN_00418920  (189 байт)
void __cdecl FUN_00418920(uint *param_1,uint *param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  
  for (uVar2 = param_3 >> 3; uVar2 != 0; uVar2 = uVar2 - 1) {
    *param_1 = *param_2 & 0xffffff | param_2[1] << 0x18;
    param_1[1] = param_2[1] >> 8 & 0xffff | param_2[2] << 0x10;
    param_1[2] = param_2[3] << 8 | (uint)*(byte *)((int)param_2 + 10);
    param_1[3] = param_2[4] & 0xffffff | param_2[5] << 0x18;
    param_1[4] = param_2[5] >> 8 & 0xffff | param_2[6] << 0x10;
    param_1[5] = param_2[7] << 8 | (uint)*(byte *)((int)param_2 + 0x1a);
    param_2 = param_2 + 8;
    param_1 = param_1 + 6;
  }
  for (uVar2 = param_3 & 7; uVar2 != 0; uVar2 = uVar2 - 1) {
    uVar1 = *param_2;
    *(char *)param_1 = (char)uVar1;
    *(char *)((int)param_1 + 1) = (char)(uVar1 >> 8);
    *(char *)((int)param_1 + 2) = (char)(uVar1 >> 0x10);
    param_1 = (uint *)((int)param_1 + 3);
    param_2 = param_2 + 1;
  }
  return;
}

// ===== 0x4189e0  FUN_004189e0  (76 байт)
void __cdecl FUN_004189e0(uint *param_1,uint *param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = -param_3;
  if ((param_3 & 1) != 0) {
    *param_1 = *param_2 | 0xff000000;
    param_2 = (uint *)((int)param_2 + 3);
    param_1 = param_1 + 1;
    iVar2 = iVar2 + 1;
  }
  do {
    uVar1 = *(uint *)((int)param_2 + 3);
    *param_1 = *param_2 | 0xff000000;
    param_1[1] = uVar1 | 0xff000000;
    param_2 = (uint *)((int)param_2 + 6);
    param_1 = param_1 + 2;
    iVar2 = iVar2 + 2;
  } while (iVar2 != 0);
  return;
}

// ===== 0x418f60  FUN_00418f60  (1054 байт)
int * __cdecl FUN_00418f60(int *param_1,int *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  char *pcVar3;
  int *piVar4;
  int iVar5;
  int *unaff_EBX;
  int iVar6;
  code *pcVar7;
  int *unaff_retaddr;
  uint local_30 [2];
  int iStack_28;
  int iStack_24;
  int iStack_20;
  int iStack_1c;
  int iStack_18;
  int iStack_14;
  void *pvStack_10;
  
  pcVar7 = (code *)0x0;
  local_30[0] = 0;
  iVar2 = (**(code **)(*param_2 + 0x14))();
  if (iVar2 == param_3) {
    *param_1 = (int)param_2;
    (**(code **)*param_2)();
    return param_1;
  }
  (**(code **)(*param_2 + 0x10))();
  switch(iVar2) {
  case 1:
    switch(param_3) {
    case 3:
      pcVar7 = (code *)&LAB_00418460;
      break;
    case 5:
      pcVar7 = (code *)&LAB_004188d0;
      break;
    case 6:
      pcVar7 = (code *)&LAB_00418520;
      break;
    case 7:
      pcVar7 = (code *)&LAB_00418b90;
      break;
    case 8:
      pcVar7 = (code *)&LAB_00418f10;
      break;
    case 9:
      pcVar7 = (code *)&LAB_00418630;
      break;
    case 0x10:
      pcVar7 = (code *)&LAB_004184d0;
      break;
    case 0x11:
      local_30[0] = local_30[0] + 3 & 0xfffffffc;
      pcVar7 = (code *)&LAB_004184a0;
    }
    break;
  case 3:
    switch(param_3) {
    case 1:
      pcVar7 = (code *)&LAB_004183e0;
      break;
    case 6:
      pcVar7 = FUN_00418350;
      break;
    case 8:
      pcVar7 = (code *)&LAB_00418390;
      break;
    case 0xf:
      pcVar7 = (code *)&LAB_00418420;
    }
    break;
  case 5:
    switch(param_3) {
    case 1:
      pcVar7 = (code *)&LAB_00418b40;
      break;
    case 6:
      pcVar7 = (code *)&LAB_00418a60;
      break;
    case 7:
      pcVar7 = (code *)&LAB_00418d10;
      break;
    case 8:
      pcVar7 = (code *)&LAB_00418a90;
      break;
    case 9:
      pcVar7 = (code *)&LAB_00418ad0;
      break;
    case 0x10:
      pcVar7 = (code *)&LAB_00418d60;
      break;
    case 0x11:
      pcVar7 = (code *)&LAB_00418a30;
    }
    break;
  case 6:
    if (param_3 == 3) {
      pcVar7 = FUN_00418690;
    }
    else if (param_3 == 8) {
      pcVar7 = (code *)&LAB_00418570;
    }
    else if (param_3 == 0xf) {
      pcVar7 = (code *)&LAB_004185b0;
    }
    break;
  case 7:
    switch(param_3) {
    case 1:
      pcVar7 = (code *)&LAB_00418bf0;
      break;
    case 5:
      pcVar7 = (code *)&LAB_00418e10;
      break;
    case 6:
      pcVar7 = (code *)&LAB_00418ea0;
      break;
    case 8:
      pcVar7 = (code *)&LAB_00418ee0;
      break;
    case 9:
      pcVar7 = (code *)&LAB_00418db0;
      break;
    case 0x11:
      pcVar7 = (code *)&LAB_00418e60;
    }
    break;
  case 8:
    if (param_3 == 3) {
      pcVar7 = (code *)&LAB_00418740;
    }
    else if (param_3 == 6) {
      pcVar7 = (code *)&LAB_00418ea0;
    }
    else if (param_3 == 0xf) {
      pcVar7 = (code *)&LAB_004185f0;
    }
    break;
  case 9:
    switch(param_3) {
    case 1:
      pcVar7 = (code *)&LAB_004187a0;
      break;
    case 5:
      pcVar7 = (code *)&LAB_00418cb0;
      break;
    case 6:
      pcVar7 = (code *)&LAB_00418880;
      break;
    case 7:
      pcVar7 = (code *)&LAB_00418c50;
      break;
    case 0x10:
      pcVar7 = (code *)&LAB_00418800;
      break;
    case 0x11:
      pcVar7 = FUN_00418850;
    }
  }
  if (DAT_513e50 != '\0') {
    FUN_004228a0("convert");
    FUN_00422990("source.isNotNull ():",1);
    FUN_00422990("SourceFormat:",iVar2);
    pcVar3 = FUN_00422b40(iVar2);
    FUN_00422920("SourceFormat:",pcVar3);
    FUN_00422990("DestFormat:",param_3);
    pcVar3 = FUN_00422b40(param_3);
    FUN_00422920("DestFormat:",pcVar3);
    FUN_00422990("ConvertFct:",(uint)(pcVar7 != (code *)0x0));
    iStack_18 = 0x419247;
    FUN_00422900();
  }
  if (pcVar7 != (code *)0x0) {
    puStack_8._0_1_ = 2;
    piVar4 = FUN_00416e60((undefined4 *)&stack0xffffffc8,(int *)local_30,param_3);
    puStack_8._0_1_ = 3;
    if ((undefined4 *)*piVar4 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar4)();
    }
    piVar4 = (int *)*piVar4;
    puStack_8._0_1_ = 2;
    if (unaff_EBX != (int *)0x0) {
      (**(code **)(*unaff_EBX + 4))();
    }
    FUN_00416ab0(&iStack_1c,piVar4);
    puStack_8._0_1_ = 4;
    FUN_00416ab0(&iStack_28,param_2);
    iVar6 = iStack_18;
    iVar1 = iStack_20;
    iVar5 = (**(code **)(*param_2 + 0xc))();
    for (iVar2 = iStack_24; iVar2 != iVar5 * iVar1 + iStack_24; iVar2 = iVar2 + iStack_20) {
      (**(code **)(*param_1 + 8))();
      (*pcVar7)(iVar6,iVar2);
      iVar6 = iVar6 + iStack_14;
    }
    *unaff_retaddr = (int)piVar4;
    if (piVar4 != (int *)0x0) {
      (**(code **)*piVar4)();
    }
    puStack_8._0_1_ = 4;
    FUN_00416b20(&iStack_28);
    puStack_8._0_1_ = 2;
    FUN_00416b20(&iStack_1c);
    if (piVar4 != (int *)0x0) {
      (**(code **)(*piVar4 + 4))();
    }
    return unaff_retaddr;
  }
  *unaff_retaddr = 0;
  return unaff_retaddr;
}

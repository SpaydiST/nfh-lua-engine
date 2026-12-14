// zlib: распаковка
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x41d0e0–0x41ffa0, функций: 68.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x41d0e0  FUN_0041d0e0  (12 байт)
bool __fastcall FUN_0041d0e0(int param_1)

{
  return *(int *)(param_1 + 4) != -1;
}

// ===== 0x41d1d0  FUN_0041d1d0  (59 байт)
undefined4 __fastcall FUN_0041d1d0(int param_1)

{
  BOOL BVar1;
  int local_4;
  
  if (*(HANDLE *)(param_1 + 4) == (HANDLE)0xffffffff) {
    local_4 = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_4,&DAT_4ea018);
  }
  local_4 = param_1;
  BVar1 = CloseHandle(*(HANDLE *)(param_1 + 4));
  *(undefined4 *)(param_1 + 4) = 0xffffffff;
  return CONCAT31((int3)((uint)-(BVar1 + -1) >> 8),'\x01' - (BVar1 + -1 != 0));
}

// ===== 0x41d250  FUN_0041d250  (62 байт)
void __fastcall FUN_0041d250(undefined4 *param_1)

{
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_0048957b;
  pvStack_10 = ExceptionList;
  *param_1 = &PTR_LAB_004dda94;
  local_8 = 1;
  FUN_0041d1d0((int)param_1);
  FUN_0041d297();
  return;
}

// ===== 0x41d28e  FUN_0041d28e  (6 байт)
undefined * Catch_0041d28e(void)

{
  return &DAT_41d294;
}

// ===== 0x41d297  FUN_0041d297  (32 байт)
void FUN_0041d297(void)

{
  int unaff_EBP;
  int unaff_ESI;
  
  *(undefined4 *)(unaff_EBP + -4) = 0xffffffff;
  FUN_00429ab0((undefined4 *)(unaff_ESI + 8));
  return;
}

// ===== 0x41d2c0  FUN_0041d2c0  (28 байт)
undefined4 * __fastcall FUN_0041d2c0(undefined4 *param_1)

{
  *param_1 = &PTR_LAB_004dda94;
  param_1[1] = 0xffffffff;
  FUN_00429a90(param_1 + 2);
  return param_1;
}

// ===== 0x41d2e0  FUN_0041d2e0  (30 байт)
undefined4 * __thiscall FUN_0041d2e0(void *this,byte param_1)

{
  FUN_0041d250(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x41d320  FUN_0041d320  (30 байт)
undefined4 * __thiscall FUN_0041d320(void *this,byte param_1)

{
  thunk_FUN_0041d250(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x41d340  FUN_0041d340  (5 байт)
void __fastcall thunk_FUN_0041d250(undefined4 *param_1)

{
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
  puStack_c = &LAB_0048957b;
  pvStack_10 = ExceptionList;
  *param_1 = &PTR_LAB_004dda94;
  uStack_8 = 1;
  FUN_0041d1d0((int)param_1);
  FUN_0041d297();
  return;
}

// ===== 0x41d350  FUN_0041d350  (117 байт)
undefined4 * __fastcall FUN_0041d350(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(0x10);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    FUN_0041d2c0(puVar1);
    *puVar1 = &PTR_FUN_004ddabc;
    puVar1[3] = 0;
  }
  *param_1 = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x41d3d0  FUN_0041d3d0  (186 байт)
undefined4 * __cdecl FUN_0041d3d0(undefined4 param_1,undefined4 param_2)

{
  bool bVar1;
  int *piVar2;
  undefined4 *unaff_retaddr;
  int *local_18;
  int *local_14;
  void *local_10;
  
  local_10 = (void *)0x0;
  piVar2 = FUN_0041d350(&local_18);
  piVar2 = (int *)*piVar2;
  local_14 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  local_18 = (int *)0x0;
  (**(code **)(*piVar2 + 0x24))(param_2);
  bVar1 = FUN_0041d0e0((int)piVar2);
  if (!bVar1) {
    (**(code **)(*piVar2 + 4))();
    piVar2 = (int *)0x0;
    local_18 = (int *)0x0;
  }
  *unaff_retaddr = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  local_14 = (int *)0x1;
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  return unaff_retaddr;
}

// ===== 0x41d4b0  FUN_0041d4b0  (16 байт)
int __fastcall FUN_0041d4b0(int param_1)

{
  int iVar1;
  
  iVar1 = (**(code **)(**(int **)(param_1 + 0x10) + 0xc))();
  return iVar1 - *(int *)(param_1 + 8);
}

// ===== 0x41d4c0  FUN_0041d4c0  (83 байт)
undefined4 * __thiscall FUN_0041d4c0(void *this,undefined4 *param_1)

{
  
  *(undefined4 **)this = param_1;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  (**(code **)(**(int **)this + 0x10))();
  return this;
}

// ===== 0x41d520  FUN_0041d520  (85 байт)
void __fastcall FUN_0041d520(int *param_1)

{
  
  (**(code **)(*(int *)*param_1 + 0x14))();
  if ((int *)*param_1 != (int *)0x0) {
    (**(code **)(*(int *)*param_1 + 4))();
  }
  *param_1 = 0;
  return;
}

// ===== 0x41d580  FUN_0041d580  (210 байт)
undefined4 __thiscall FUN_0041d580(void *this,undefined4 param_1)

{
  uint uVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  void *unaff_ESI;
  undefined1 *local_10;
  
  local_10 = &stack0xffffffe4;
  FUN_0041d4c0(&local_10,*(undefined4 **)((int)this + 0x10));
  uVar2 = (**(code **)(**(int **)((int)this + 0x10) + 0xc))();
  uVar1 = *(uint *)((int)this + 0x14);
  if (uVar2 == uVar1) {
    if (*(uint *)((int)this + 0xc) <= uVar1) {
      FUN_0041d520((int *)&local_10);
      return 0;
    }
  }
  else {
    (**(code **)(**(int **)((int)this + 0x10) + 8))(uVar1);
  }
  uVar3 = (**(code **)(**(int **)((int)this + 0x10) + 0x18))(param_1);
  uVar4 = (**(code **)(**(int **)((int)this + 0x10) + 0xc))();
  *(undefined4 *)((int)this + 0x14) = uVar4;
  FUN_0041d520((int *)&stack0xffffffe8);
  return uVar3;
}

// ===== 0x41d660  FUN_0041d660  (224 байт)
undefined1 __thiscall FUN_0041d660(void *this,uint param_1,char param_2)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  void *unaff_EBX;
  undefined1 *local_10;
  
  local_10 = &stack0xffffffe0;
  FUN_0041d4c0(&local_10,*(undefined4 **)((int)this + 0x10));
  iVar2 = (**(code **)(**(int **)((int)this + 0x10) + 0xc))();
  if (iVar2 != *(int *)((int)this + 0x14)) {
    (**(code **)(**(int **)((int)this + 0x10) + 8))(*(int *)((int)this + 0x14));
    iVar2 = *(int *)((int)this + 0x14);
  }
  if (param_2 == '\0') {
    param_1 = param_1 + *(int *)((int)this + 8);
    if (*(uint *)((int)this + 0xc) < param_1) {
      FUN_0041d520((int *)&local_10);
      return 0;
    }
  }
  else if (*(uint *)((int)this + 0xc) <= iVar2 + param_1) {
    param_1 = *(uint *)((int)this + 0xc) - iVar2;
  }
  uVar1 = (**(code **)(**(int **)((int)this + 0x10) + 8))(param_1);
  uVar3 = (**(code **)(**(int **)((int)this + 0x10) + 0xc))();
  *(undefined4 *)((int)this + 0x14) = uVar3;
  FUN_0041d520((int *)&stack0xffffffe8);
  return uVar1;
}

// ===== 0x41d750  FUN_0041d750  (85 байт)
undefined4 * __fastcall FUN_0041d750(undefined4 *param_1)

{
  
  *param_1 = &PTR_LAB_004ddae4;
  param_1[4] = 0;
  FUN_00429a90(param_1 + 6);
  param_1[0xc] = 0;
  param_1[0xd] = 0xf;
  *(undefined1 *)(param_1 + 8) = 0;
  return param_1;
}

// ===== 0x41d7b0  FUN_0041d7b0  (123 байт)
void __fastcall FUN_0041d7b0(undefined4 *param_1)

{
  
  *param_1 = &PTR_LAB_004ddae4;
  if (0xf < (uint)param_1[0xd]) {
    _free((void *)param_1[8]);
  }
  param_1[0xd] = 0xf;
  param_1[0xc] = 0;
  *(undefined1 *)(param_1 + 8) = 0;
  FUN_00429ab0(param_1 + 6);
  if ((int *)param_1[4] != (int *)0x0) {
    (**(code **)(*(int *)param_1[4] + 4))();
  }
  param_1[4] = 0;
  return;
}

// ===== 0x41d830  FUN_0041d830  (11 байт)
void __fastcall FUN_0041d830(int param_1)

{
  *(int *)(param_1 + 0x38) = *(int *)(param_1 + 0x38) + 1;
  return;
}

// ===== 0x41d860  FUN_0041d860  (30 байт)
undefined4 * __thiscall FUN_0041d860(void *this,byte param_1)

{
  FUN_0041d7b0(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x41d880  FUN_0041d880  (117 байт)
undefined4 * __fastcall FUN_0041d880(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(0x3c);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    FUN_0041d750(puVar1);
    *puVar1 = &PTR_FUN_004ddb0c;
    puVar1[0xe] = 0;
  }
  *param_1 = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x41d900  FUN_0041d900  (30 байт)
undefined4 * __thiscall FUN_0041d900(void *this,byte param_1)

{
  thunk_FUN_0041d7b0(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x41d920  FUN_0041d920  (5 байт)
void __fastcall thunk_FUN_0041d7b0(undefined4 *param_1)

{
  undefined4 uStack_4;
  
  *param_1 = &PTR_LAB_004ddae4;
  uStack_4 = 0;
  if (0xf < (uint)param_1[0xd]) {
    _free((void *)param_1[8]);
  }
  param_1[0xd] = 0xf;
  param_1[0xc] = 0;
  *(undefined1 *)(param_1 + 8) = 0;
  FUN_00429ab0(param_1 + 6);
  uStack_4 = 0xffffffff;
  if ((int *)param_1[4] != (int *)0x0) {
    (**(code **)(*(int *)param_1[4] + 4))();
  }
  param_1[4] = 0;
  return;
}

// ===== 0x41d930  FUN_0041d930  (148 байт)
void __thiscall FUN_0041d930(void *this,undefined4 *param_1,undefined4 param_2,char *param_3)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  
  pcVar2 = param_3;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  FUN_00404530((void *)((int)this + 0x1c),(undefined4 *)param_3,(int)pcVar2 - (int)(param_3 + 1));
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 0x10) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x10) + 4))();
  }
  *(undefined4 **)((int)this + 0x10) = param_1;
  if (param_1 != (undefined4 *)0x0) {
    *(undefined4 *)((int)this + 4) = param_2;
    iVar3 = (**(code **)(**(int **)((int)this + 0x10) + 0xc))();
    *(int *)((int)this + 8) = iVar3;
    *(int *)((int)this + 0xc) = *(int *)((int)this + 4) + iVar3;
    *(int *)((int)this + 0x14) = iVar3;
  }
  return;
}

// ===== 0x41d9d0  FUN_0041d9d0  (187 байт)
undefined4 * __cdecl
FUN_0041d9d0(undefined4 *param_1,undefined4 *param_2,undefined4 param_3,char *param_4)

{
  int *this;
  undefined4 *puVar1;
  int *local_18;
  undefined4 local_14;
  int *local_10;
  
  local_14 = 0;
  puVar1 = FUN_0041d880(&local_18);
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
  FUN_0041d930(this,param_2,param_3,param_4);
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

// ===== 0x41da90  FUN_0041da90  (24 байт)
void __fastcall FUN_0041da90(undefined4 *param_1)

{
  *param_1 = &PTR_LAB_004ddb34;
  if (*(char *)(param_1 + 4) != '\0') {
    _free((void *)param_1[1]);
  }
  return;
}

// ===== 0x41db30  FUN_0041db30  (30 байт)
undefined4 * __thiscall FUN_0041db30(void *this,byte param_1)

{
  FUN_0041da90(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x41db50  FUN_0041db50  (26 байт)
void __fastcall FUN_0041db50(int *param_1)

{
  param_1[5] = param_1[5] + -1;
  if ((param_1[5] == 0) && (param_1 != (int *)0x0)) {
    (**(code **)(*param_1 + 0x20))(1);
  }
  return;
}

// ===== 0x41db70  FUN_0041db70  (30 байт)
undefined4 * __thiscall FUN_0041db70(void *this,byte param_1)

{
  thunk_FUN_0041da90(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x41db90  FUN_0041db90  (5 байт)
void __fastcall thunk_FUN_0041da90(undefined4 *param_1)

{
  *param_1 = &PTR_LAB_004ddb34;
  if (*(char *)(param_1 + 4) != '\0') {
    _free((void *)param_1[1]);
  }
  return;
}

// ===== 0x41dba0  FUN_0041dba0  (36 байт)
void __thiscall FUN_0041dba0(void *this,undefined4 param_1,undefined4 param_2)

{
  *(undefined ***)this = &PTR_LAB_004ddb34;
  *(undefined4 *)((int)this + 4) = param_1;
  *(undefined4 *)((int)this + 8) = param_2;
  *(undefined4 *)((int)this + 0xc) = 0;
  *(undefined1 *)((int)this + 0x10) = 1;
  return;
}

// ===== 0x41dbd0  FUN_0041dbd0  (165 байт)
undefined4 * __cdecl FUN_0041dbd0(undefined4 *param_1,undefined4 param_2,undefined4 param_3)

{
  int *this;
  
  this = operator_new(0x18);
  if (this == (int *)0x0) {
    this = (int *)0x0;
  }
  else {
    FUN_0041dba0(this,param_2,param_3);
    *this = (int)&PTR_FUN_004ddb58;
    this[5] = 0;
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

// ===== 0x41dc80  FUN_0041dc80  (66 байт)
undefined4 __cdecl FUN_0041dc80(int param_1)

{
  uint *puVar1;
  
  if ((param_1 != 0) && (puVar1 = *(uint **)(param_1 + 0x1c), puVar1 != (uint *)0x0)) {
    *(undefined4 *)(param_1 + 0x14) = 0;
    *(undefined4 *)(param_1 + 8) = 0;
    *(undefined4 *)(param_1 + 0x18) = 0;
    *puVar1 = -(uint)(puVar1[3] != 0) & 7;
    FUN_00429af0(*(int **)(*(int *)(param_1 + 0x1c) + 0x14),param_1,(int *)0x0);
    return 0;
  }
  return 0xfffffffe;
}

// ===== 0x41dcd0  FUN_0041dcd0  (72 байт)
undefined4 __cdecl FUN_0041dcd0(int param_1)

{
  int *piVar1;
  
  if (((param_1 != 0) && (*(int *)(param_1 + 0x1c) != 0)) && (*(int *)(param_1 + 0x24) != 0)) {
    piVar1 = *(int **)(*(int *)(param_1 + 0x1c) + 0x14);
    if (piVar1 != (int *)0x0) {
      FUN_0042a770(piVar1,param_1);
    }
    (**(code **)(param_1 + 0x24))(*(undefined4 *)(param_1 + 0x28),*(undefined4 *)(param_1 + 0x1c));
    *(undefined4 *)(param_1 + 0x1c) = 0;
    return 0;
  }
  return 0xfffffffe;
}

// ===== 0x41dd20  FUN_0041dd20  (251 байт)
undefined4 __cdecl FUN_0041dd20(int param_1,int param_2,char *param_3,int param_4)

{
  int iVar1;
  int *piVar2;
  
  if (((param_3 == (char *)0x0) || (*param_3 != '1')) || (param_4 != 0x38)) {
    return 0xfffffffa;
  }
  if (param_1 == 0) {
    return 0xfffffffe;
  }
  *(undefined4 *)(param_1 + 0x18) = 0;
  if (*(int *)(param_1 + 0x20) == 0) {
    *(code **)(param_1 + 0x20) = FUN_0042a8e0;
    *(undefined4 *)(param_1 + 0x28) = 0;
  }
  if (*(int *)(param_1 + 0x24) == 0) {
    *(undefined1 **)(param_1 + 0x24) = &LAB_0042a900;
  }
  iVar1 = (**(code **)(param_1 + 0x20))(*(undefined4 *)(param_1 + 0x28),1,0x18);
  *(int *)(param_1 + 0x1c) = iVar1;
  if (iVar1 != 0) {
    *(undefined4 *)(iVar1 + 0x14) = 0;
    *(undefined4 *)(*(int *)(param_1 + 0x1c) + 0xc) = 0;
    if (param_2 < 0) {
      param_2 = -param_2;
      *(undefined4 *)(*(int *)(param_1 + 0x1c) + 0xc) = 1;
    }
    if ((param_2 < 8) || (0xf < param_2)) {
      FUN_0041dcd0(param_1);
      return 0xfffffffe;
    }
    *(int *)(*(int *)(param_1 + 0x1c) + 0x10) = param_2;
    piVar2 = FUN_00429b70(param_1,(*(int *)(*(int *)(param_1 + 0x1c) + 0xc) != 0) - 1 & 0x42a7b0,
                          1 << ((byte)param_2 & 0x1f));
    *(int **)(*(int *)(param_1 + 0x1c) + 0x14) = piVar2;
    if (*(int *)(*(int *)(param_1 + 0x1c) + 0x14) != 0) {
      FUN_0041dc80(param_1);
      return 0;
    }
    FUN_0041dcd0(param_1);
  }
  return 0xfffffffc;
}

// ===== 0x41de20  FUN_0041de20  (952 байт)
uint __cdecl FUN_0041de20(int *param_1,int param_2)

{
  byte bVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  if (((param_1 != (int *)0x0) && ((uint *)param_1[7] != (uint *)0x0)) && (*param_1 != 0)) {
    uVar6 = 0xfffffffb;
    uVar5 = (param_2 != 4) - 1 & 0xfffffffb;
    uVar4 = *(uint *)param_1[7];
    while (uVar4 < 0xe) {
      switch(uVar4) {
      case 0:
        if (param_1[1] == 0) {
          return uVar6;
        }
        param_1[2] = param_1[2] + 1;
        param_1[1] = param_1[1] + -1;
        *(uint *)(param_1[7] + 4) = (uint)*(byte *)*param_1;
        puVar3 = (undefined4 *)param_1[7];
        uVar2 = puVar3[1];
        *param_1 = *param_1 + 1;
        if (((byte)uVar2 & 0xf) != 8) {
          *puVar3 = 0xd;
          param_1[6] = (int)"unknown compression method";
          *(undefined4 *)(param_1[7] + 4) = 5;
          uVar6 = uVar5;
          break;
        }
        if (((uint)puVar3[1] >> 4) + 8 <= (uint)puVar3[4]) {
          *puVar3 = 1;
          uVar6 = uVar5;
          goto switchD_0041de70_caseD_1;
        }
        *puVar3 = 0xd;
        param_1[6] = (int)"invalid window size";
        goto LAB_0041e0a4;
      case 1:
switchD_0041de70_caseD_1:
        if (param_1[1] == 0) {
          return uVar6;
        }
        puVar3 = (undefined4 *)param_1[7];
        param_1[1] = param_1[1] + -1;
        param_1[2] = param_1[2] + 1;
        bVar1 = *(byte *)*param_1;
        *param_1 = (int)((byte *)*param_1 + 1);
        if ((puVar3[1] * 0x100 + (uint)bVar1) % 0x1f == 0) {
          if ((bVar1 & 0x20) != 0) {
            *(undefined4 *)param_1[7] = 2;
            uVar6 = uVar5;
            goto switchD_0041de70_caseD_2;
          }
          *puVar3 = 7;
          uVar6 = uVar5;
        }
        else {
          *puVar3 = 0xd;
          param_1[6] = (int)"incorrect header check";
          *(undefined4 *)(param_1[7] + 4) = 5;
          uVar6 = uVar5;
        }
        break;
      case 2:
switchD_0041de70_caseD_2:
        if (param_1[1] == 0) {
          return uVar6;
        }
        param_1[2] = param_1[2] + 1;
        param_1[1] = param_1[1] + -1;
        *(uint *)(param_1[7] + 8) = (uint)*(byte *)*param_1 << 0x18;
        *param_1 = *param_1 + 1;
        *(undefined4 *)param_1[7] = 3;
        uVar6 = uVar5;
      case 3:
        if (param_1[1] != 0) {
          param_1[1] = param_1[1] + -1;
          param_1[2] = param_1[2] + 1;
          *(uint *)(param_1[7] + 8) = *(int *)(param_1[7] + 8) + (uint)*(byte *)*param_1 * 0x10000;
          *param_1 = *param_1 + 1;
          *(undefined4 *)param_1[7] = 4;
          uVar6 = uVar5;
switchD_0041de70_caseD_4:
          if (param_1[1] != 0) {
            param_1[1] = param_1[1] + -1;
            param_1[2] = param_1[2] + 1;
            *(uint *)(param_1[7] + 8) = *(int *)(param_1[7] + 8) + (uint)*(byte *)*param_1 * 0x100;
            *param_1 = *param_1 + 1;
            *(undefined4 *)param_1[7] = 5;
            uVar6 = uVar5;
switchD_0041de70_caseD_5:
            if (param_1[1] != 0) {
              param_1[1] = param_1[1] + -1;
              param_1[2] = param_1[2] + 1;
              *(int *)(param_1[7] + 8) = *(int *)(param_1[7] + 8) + (uint)*(byte *)*param_1;
              *param_1 = *param_1 + 1;
              param_1[0xc] = ((undefined4 *)param_1[7])[2];
              *(undefined4 *)param_1[7] = 6;
              return 2;
            }
          }
        }
        return uVar6;
      case 4:
        goto switchD_0041de70_caseD_4;
      case 5:
        goto switchD_0041de70_caseD_5;
      case 6:
        *(undefined4 *)param_1[7] = 0xd;
        param_1[6] = (int)"need dictionary";
        *(undefined4 *)(param_1[7] + 4) = 0;
        return 0xfffffffe;
      case 7:
        uVar4 = FUN_00429c10(*(uint **)(param_1[7] + 0x14),param_1,uVar6);
        if (uVar4 == 0xfffffffd) {
          *(undefined4 *)param_1[7] = 0xd;
          *(undefined4 *)(param_1[7] + 4) = 0;
          uVar6 = 0xfffffffd;
        }
        else {
          if (uVar4 == 0) {
            uVar4 = uVar5;
          }
          if (uVar4 != 1) {
            return uVar4;
          }
          FUN_00429af0(*(int **)(param_1[7] + 0x14),(int)param_1,(int *)(param_1[7] + 4));
          puVar3 = (undefined4 *)param_1[7];
          if (puVar3[3] == 0) {
            *puVar3 = 8;
            uVar6 = uVar5;
            goto switchD_0041de70_caseD_8;
          }
          *puVar3 = 0xc;
          uVar6 = uVar5;
        }
        break;
      case 8:
switchD_0041de70_caseD_8:
        if (param_1[1] == 0) {
          return uVar6;
        }
        param_1[1] = param_1[1] + -1;
        param_1[2] = param_1[2] + 1;
        *(uint *)(param_1[7] + 8) = (uint)*(byte *)*param_1 << 0x18;
        *param_1 = *param_1 + 1;
        *(undefined4 *)param_1[7] = 9;
        uVar6 = uVar5;
      case 9:
        if (param_1[1] == 0) {
          return uVar6;
        }
        param_1[1] = param_1[1] + -1;
        param_1[2] = param_1[2] + 1;
        *(uint *)(param_1[7] + 8) = *(int *)(param_1[7] + 8) + (uint)*(byte *)*param_1 * 0x10000;
        *param_1 = *param_1 + 1;
        *(undefined4 *)param_1[7] = 10;
        uVar6 = uVar5;
switchD_0041de70_caseD_a:
        if (param_1[1] == 0) {
          return uVar6;
        }
        param_1[1] = param_1[1] + -1;
        param_1[2] = param_1[2] + 1;
        *(uint *)(param_1[7] + 8) = *(int *)(param_1[7] + 8) + (uint)*(byte *)*param_1 * 0x100;
        *param_1 = *param_1 + 1;
        *(undefined4 *)param_1[7] = 0xb;
        uVar6 = uVar5;
switchD_0041de70_caseD_b:
        if (param_1[1] == 0) {
          return uVar6;
        }
        param_1[1] = param_1[1] + -1;
        param_1[2] = param_1[2] + 1;
        *(int *)(param_1[7] + 8) = *(int *)(param_1[7] + 8) + (uint)*(byte *)*param_1;
        *param_1 = *param_1 + 1;
        puVar3 = (undefined4 *)param_1[7];
        if (puVar3[1] == puVar3[2]) {
          *(undefined4 *)param_1[7] = 0xc;
switchD_0041de70_caseD_c:
          return 1;
        }
        *puVar3 = 0xd;
        param_1[6] = (int)"incorrect data check";
LAB_0041e0a4:
        *(undefined4 *)(param_1[7] + 4) = 5;
        uVar6 = uVar5;
        break;
      case 10:
        goto switchD_0041de70_caseD_a;
      case 0xb:
        goto switchD_0041de70_caseD_b;
      case 0xc:
        goto switchD_0041de70_caseD_c;
      case 0xd:
        return 0xfffffffd;
      }
      uVar4 = *(uint *)param_1[7];
    }
  }
  return 0xfffffffe;
}

// ===== 0x41e220  FUN_0041e220  (36 байт)
void __thiscall FUN_0041e220(void *this,int param_1)

{
  uint *puVar1;
  uint *puVar2;
  
  puVar2 = *(uint **)((int)this + 4);
  if (puVar2 != (uint *)0x0) {
    puVar1 = puVar2 + *(int *)((int)this + 8);
    for (; puVar2 != puVar1; puVar2 = puVar2 + 1) {
      *puVar2 = *puVar2 | param_1 << 0x18;
    }
  }
  return;
}

// ===== 0x41e250  FUN_0041e250  (168 байт)
void __thiscall FUN_0041e250(void *this,undefined4 *param_1,uint *param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  
  if (*(int *)((int)this + 4) != 0) {
    for (uVar1 = param_3 & 3; uVar1 != 0; uVar1 = uVar1 - 1) {
      *param_1 = *(undefined4 *)
                  (*(int *)((int)this + 4) + ((uint)(byte)*param_2 + *(int *)((int)this + 0xc)) * 4)
      ;
      param_1 = param_1 + 1;
      param_2 = (uint *)((int)param_2 + 1);
    }
    for (iVar2 = (int)param_3 >> 2; iVar2 != 0; iVar2 = iVar2 + -1) {
      uVar1 = *param_2;
      *param_1 = *(undefined4 *)
                  (*(int *)((int)this + 4) + ((uVar1 & 0xff) + *(int *)((int)this + 0xc)) * 4);
      param_1[1] = *(undefined4 *)
                    (*(int *)((int)this + 4) + ((uVar1 >> 8 & 0xff) + *(int *)((int)this + 0xc)) * 4
                    );
      param_1[2] = *(undefined4 *)
                    (*(int *)((int)this + 4) +
                    ((uVar1 >> 0x10 & 0xff) + *(int *)((int)this + 0xc)) * 4);
      param_1[3] = *(undefined4 *)
                    (*(int *)((int)this + 4) + ((uVar1 >> 0x18) + *(int *)((int)this + 0xc)) * 4);
      param_1 = param_1 + 4;
      param_2 = param_2 + 1;
    }
  }
  return;
}

// ===== 0x41e300  FUN_0041e300  (109 байт)
void __thiscall FUN_0041e300(void *this,undefined4 *param_1,byte *param_2,int param_3)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  
  if ((*(int *)((int)this + 4) != 0) && (iVar2 = 0, 0 < param_3)) {
    do {
      bVar1 = *param_2;
      param_2 = param_2 + 1;
      iVar3 = 7;
      if (param_3 <= iVar2) {
        return;
      }
      while (-1 < iVar3) {
        if (((uint)bVar1 & 1 << ((byte)iVar3 & 0x1f)) == 0) {
          uVar4 = **(undefined4 **)((int)this + 4);
        }
        else {
          uVar4 = (*(undefined4 **)((int)this + 4))[1];
        }
        *param_1 = uVar4;
        iVar3 = iVar3 + -1;
        iVar2 = iVar2 + 1;
        param_1 = param_1 + 1;
        if (param_3 <= iVar2) {
          return;
        }
      }
    } while (iVar2 < param_3);
  }
  return;
}

// ===== 0x41e370  FUN_0041e370  (47 байт)
undefined4 * __thiscall FUN_0041e370(void *this,byte param_1)

{
  *(undefined ***)this = &PTR_LAB_004ddbf0;
  if (*(void **)((int)this + 4) != (void *)0x0) {
    _free(*(void **)((int)this + 4));
  }
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x41e3c0  FUN_0041e3c0  (153 байт)
undefined4 * __thiscall FUN_0041e3c0(void *this,int *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  void *pvVar3;
  
  puVar2 = operator_new(0x14);
  if (puVar2 == (undefined4 *)0x0) {
    puVar2 = (undefined4 *)0x0;
  }
  else {
    iVar1 = *param_1;
    *puVar2 = &PTR_LAB_004ddbf0;
    puVar2[3] = 0;
    puVar2[2] = iVar1;
    pvVar3 = operator_new(iVar1 * 4);
    puVar2[1] = pvVar3;
    *puVar2 = &PTR_FUN_004ddbfc;
    puVar2[4] = 0;
  }
  *(undefined4 **)this = puVar2;
  if (puVar2 != (undefined4 *)0x0) {
    (**(code **)*puVar2)();
  }
  return this;
}

// ===== 0x41e460  FUN_0041e460  (47 байт)
void __thiscall FUN_0041e460(void *this,int *param_1)

{
  int *piVar1;
  
  piVar1 = *(int **)this;
  if ((undefined4 *)*param_1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*param_1)();
  }
  if ((int *)*piVar1 != (int *)0x0) {
    (**(code **)(*(int *)*piVar1 + 4))();
    *piVar1 = *param_1;
    return;
  }
  *piVar1 = *param_1;
  return;
}

// ===== 0x41e490  FUN_0041e490  (30 байт)
undefined4 * __thiscall FUN_0041e490(void *this,byte param_1)

{
  FUN_0041e4b0(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x41e4b0  FUN_0041e4b0  (21 байт)
void __fastcall FUN_0041e4b0(undefined4 *param_1)

{
  *param_1 = &PTR_LAB_004ddbf0;
  if ((void *)param_1[1] != (void *)0x0) {
    _free((void *)param_1[1]);
  }
  return;
}

// ===== 0x41e4d0  FUN_0041e4d0  (536 байт)
/* WARNING: Removing unreachable block (ram,0x0041e62e) */
/* WARNING: Removing unreachable block (ram,0x0041e636) */
/* WARNING: Removing unreachable block (ram,0x0041e638) */
/* WARNING: Removing unreachable block (ram,0x0041e63d) */
/* WARNING: Removing unreachable block (ram,0x0041e63f) */

undefined4 __cdecl FUN_0041e4d0(undefined4 param_1,int *param_2)

{
  uint uVar1;
  int iVar2;
  uint *puVar3;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  undefined4 *puVar7;
  uint local_84 [3];
  undefined2 local_78;
  undefined2 local_76;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined2 local_5c;
  int local_5a;
  undefined2 local_56;
  undefined2 local_54;
  undefined4 local_52;
  int *local_4c;
  int local_48;
  int local_44;
  undefined1 *local_40;
  uint local_3c;
  uint local_38;
  int local_34;
  undefined4 local_30;
  undefined4 local_2c;
  uint local_28;
  uint *local_24;
  uint *local_20;
  int *local_1c;
  int local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined1 local_8;
  undefined3 uStack_7;
  
  puStack_c = &LAB_00489760;
  local_10 = ExceptionList;
  local_14 = &stack0xffffff70;
  local_20 = (uint *)0x0;
  local_8 = 1;
  uStack_7 = 0;
  FUN_0041cbd0((int *)&local_1c);
  _local_8 = CONCAT31(uStack_7,2);
  uVar1 = (**(code **)(*param_2 + 8))();
  local_38 = uVar1;
  local_18 = (**(code **)(*param_2 + 0xc))();
  iVar2 = (**(code **)(*param_2 + 0x14))();
  if (iVar2 != 3) {
    local_2c = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_2c,&DAT_4f8030);
  }
  puVar3 = local_84;
  for (iVar2 = 10; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  uVar5 = uVar1 * 0x18 + 0x1f >> 3 & 0x1ffffffc;
  uVar6 = uVar5 * local_18;
  local_84[2] = local_18;
  local_28 = uVar1 * 3 & 0x1fffffff;
  local_3c = uVar5 - local_28;
  local_84[0] = 0x28;
  local_74 = 0;
  local_76 = 0x18;
  local_60 = 0;
  local_64 = 0;
  local_78 = 1;
  local_70 = 0;
  local_6c = 0;
  local_68 = 0;
  local_84[1] = uVar1;
  puVar3 = operator_new(uVar6);
  local_20 = puVar3;
  if (puVar3 == (uint *)0x0) {
    local_30 = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_30,&DAT_4e97d8);
  }
  local_5a = uVar6 + 0x36;
  local_40 = &stack0xffffff6c;
  local_5c = 0x4d42;
  local_56 = 0;
  local_54 = 0;
  local_52 = 0x36;
  local_24 = puVar3;
  FUN_00416ab0(&local_4c,param_2);
  local_8 = 3;
  local_34 = local_44;
  local_40 = (undefined1 *)local_18;
  while (local_40 = (undefined1 *)((int)local_40 + -1), -1 < (int)local_40) {
    FUN_00418920(puVar3,(uint *)((int)local_40 * local_34 + local_48),local_38);
    if (local_3c != 0) {
      puVar7 = (undefined4 *)((int)puVar3 + local_28);
      for (uVar1 = local_3c >> 2; uVar1 != 0; uVar1 = uVar1 - 1) {
        *puVar7 = 0;
        puVar7 = puVar7 + 1;
      }
      for (uVar1 = local_3c & 3; puVar3 = local_24, uVar1 != 0; uVar1 = uVar1 - 1) {
        *(undefined1 *)puVar7 = 0;
        puVar7 = (undefined4 *)((int)puVar7 + 1);
      }
    }
    puVar3 = (uint *)((int)puVar3 + uVar5);
    local_24 = puVar3;
  }
  (**(code **)(*local_1c + 0x18))(&local_5c);
  (**(code **)(*local_1c + 0x18))(local_84,0x28);
  puVar3 = local_20;
  (**(code **)(*local_1c + 0x18))(local_20,uVar5 * local_18);
  _free(puVar3);
  local_20 = (uint *)0x0;
  local_8 = 4;
  uVar4 = (**(code **)(*local_4c + 0x1c))();
  local_8 = 2;
  if (local_4c != (int *)0x0) {
    uVar4 = (**(code **)(*local_4c + 4))();
  }
  local_4c = (int *)0x0;
  _local_8 = CONCAT31(uStack_7,1);
  if (local_1c != (int *)0x0) {
    uVar4 = (**(code **)(*local_1c + 4))();
  }
  return CONCAT31((int3)((uint)uVar4 >> 8),1);
}

// ===== 0x41e6e8  FUN_0041e6e8  (22 байт)
undefined1 * Catch_0041e6e8(void)

{
  int unaff_EBP;
  
  if (*(void **)(unaff_EBP + -0x1c) != (void *)0x0) {
    _free(*(void **)(unaff_EBP + -0x1c));
  }
  return &LAB_0041e6fe;
}

// ===== 0x41e720  FUN_0041e720  (701 байт)
undefined4 __cdecl FUN_0041e720(int *param_1,int *param_2)

{
  undefined1 uVar1;
  uint uVar2;
  int *piVar3;
  undefined4 uVar4;
  int iVar5;
  uint *puVar6;
  uint *puVar7;
  short local_84;
  uint local_72;
  int *local_6e;
  short local_6a;
  ushort local_68;
  int local_66;
  int local_56 [2];
  int local_4c;
  uint *local_48;
  int local_44;
  int local_40;
  int *local_3c;
  undefined4 local_38;
  uint local_34;
  undefined4 local_30;
  undefined4 local_2c;
  int *local_28;
  int *local_24;
  void *local_20;
  int *local_1c;
  char local_15;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_004897a0;
  local_10 = ExceptionList;
  local_14 = &stack0xffffff70;
  local_20 = (void *)0x0;
  local_24 = (int *)0x0;
  local_8._0_1_ = 2;
  local_8._1_3_ = 0;
  uVar2 = (**(code **)(*param_1 + 0x18))();
  if (((local_84 != 0x4d42) || (local_66 != 0)) || (local_6a != 1)) {
    return uVar2 & 0xffffff00;
  }
  if (local_56[0] == 0) {
    if (local_68 == 8) {
      local_56[0] = 0x100;
    }
    else if (local_68 == 1) {
      local_56[0] = 2;
    }
  }
  local_1c = (int *)0x0;
  local_8._0_1_ = 3;
  uVar1 = (undefined1)local_8;
  local_8._0_1_ = 3;
  if (local_56[0] != 0) {
    piVar3 = FUN_0041e3c0(&local_28,local_56);
    local_8._0_1_ = 4;
    FUN_0045f670(&local_1c,piVar3);
    local_8._0_1_ = 3;
    if (local_28 != (int *)0x0) {
      (**(code **)(*local_28 + 4))();
    }
    piVar3 = local_1c;
    uVar1 = (undefined1)local_8;
    if (local_1c != (int *)0x0) {
      (**(code **)(*param_1 + 0x18))(local_1c[1]);
      FUN_0041e220(piVar3,0xff);
      uVar1 = (undefined1)local_8;
    }
  }
  local_8._0_1_ = uVar1;
  local_3c = local_6e;
  piVar3 = FUN_00416e60(&local_28,&local_40,3);
  local_8._0_1_ = 5;
  FUN_0045f670(&local_24,piVar3);
  local_8._0_1_ = 3;
  if (local_28 != (int *)0x0) {
    (**(code **)(*local_28 + 4))();
  }
  piVar3 = local_24;
  if (local_24 == (int *)0x0) {
    local_2c = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_2c,&DAT_4e9810);
  }
  local_34 = local_68 * local_72 + 0x1f >> 3 & 0x1ffffffc;
  local_20 = operator_new(local_34 + 7);
  if (local_20 == (void *)0x0) {
    local_30 = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_30,&DAT_4e97d8);
  }
  puVar7 = (uint *)((int)local_20 + 7U & 0xfffffff8);
  local_15 = local_1c != (int *)0x0;
  local_28 = (int *)&stack0xffffff64;
  FUN_00416ab0(&local_4c,piVar3);
  local_8 = CONCAT31(local_8._1_3_,6);
  iVar5 = local_44;
  puVar6 = local_48;
  if (-1 < (int)local_6e) {
    iVar5 = -local_44;
    puVar6 = (uint *)(((int)local_3c + -1) * local_44 + (int)local_48);
  }
  local_28 = local_3c;
  do {
    while( true ) {
      local_28 = (int *)((int)local_28 + -1);
      if ((int)local_28 < 0) {
        _free(local_20);
        piVar3 = local_24;
        local_20 = (void *)0x0;
        if (local_24 != (int *)0x0) {
          (**(code **)*local_24)();
        }
        if ((int *)*param_2 != (int *)0x0) {
          (**(code **)(*(int *)*param_2 + 4))();
        }
        *param_2 = (int)piVar3;
        local_8._0_1_ = 3;
        uVar4 = FUN_00416b20(&local_4c);
        local_8._0_1_ = 2;
        if (local_1c != (int *)0x0) {
          uVar4 = (**(code **)(*local_1c + 4))();
        }
        local_8 = (uint)local_8._1_3_ << 8;
        if (piVar3 != (int *)0x0) {
          uVar4 = (**(code **)(*piVar3 + 4))();
        }
        return CONCAT31((int3)((uint)uVar4 >> 8),1);
      }
      (**(code **)(*param_1 + 0x18))(puVar7);
      if (local_68 == 1) break;
      if (local_68 == 8) {
        if (local_15 == '\0') goto LAB_0041e958;
        FUN_0041e250(local_1c,puVar6,puVar7,local_72);
        puVar6 = (uint *)((int)puVar6 + iVar5);
      }
      else {
        if (local_68 != 0x18) {
          local_38 = 0;
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(&local_38,&DAT_4f8030);
        }
        FUN_004189e0(puVar6,puVar7,local_72);
        puVar6 = (uint *)((int)puVar6 + iVar5);
      }
    }
    if (local_15 != '\0') {
      FUN_0041e300(local_1c,puVar6,(byte *)puVar7,local_72);
    }
LAB_0041e958:
    puVar6 = (uint *)((int)puVar6 + iVar5);
  } while( true );
}

// ===== 0x41e9ca  FUN_0041e9ca  (22 байт)
undefined * Catch_0041e9ca(void)

{
  int unaff_EBP;
  
  if (*(void **)(unaff_EBP + -0x1c) != (void *)0x0) {
    _free(*(void **)(unaff_EBP + -0x1c));
  }
  return &DAT_41e9e0;
}

// ===== 0x41eaf0  FUN_0041eaf0  (51 байт)
void __cdecl FUN_0041eaf0(undefined4 *param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  uVar1 = FUN_00416760(param_2);
  *param_1 = uVar1;
  uVar1 = FUN_004167e0(param_2);
  param_1[1] = uVar1;
  uVar1 = FUN_00416860(param_2);
  param_1[2] = uVar1;
  uVar1 = FUN_004168d0(param_2);
  param_1[3] = uVar1;
  return;
}

// ===== 0x41eb30  FUN_0041eb30  (250 байт)
undefined4 __cdecl FUN_0041eb30(int *param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  undefined4 local_48 [18];
  
  iVar3 = 0;
  local_48[0] = 0;
  local_48[1] = 1;
  local_48[2] = 2;
  local_48[3] = 3;
  local_48[4] = 4;
  local_48[5] = 5;
  local_48[6] = 6;
  local_48[7] = 7;
  local_48[8] = 8;
  local_48[9] = 9;
  local_48[10] = 10;
  local_48[0xb] = 0xb;
  local_48[0xc] = 0xc;
  local_48[0xd] = 0xd;
  local_48[0xe] = 0xe;
  local_48[0xf] = 0xf;
  local_48[0x10] = 0x10;
  local_48[0x11] = 0x11;
  do {
    uVar1 = local_48[iVar3];
    iVar2 = FUN_00416760(uVar1);
    if (*param_1 == iVar2) {
      iVar2 = FUN_004167e0(uVar1);
      if (param_1[1] == iVar2) {
        iVar2 = FUN_00416860(uVar1);
        if (param_1[2] == iVar2) {
          iVar2 = FUN_004168d0(uVar1);
          if (param_1[3] == iVar2) {
            return uVar1;
          }
        }
      }
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 != 0x12);
  return 0;
}

// ===== 0x41ec30  FUN_0041ec30  (22 байт)
void __fastcall FUN_0041ec30(void *param_1)

{
  *(int *)((int)param_1 + 8) = *(int *)((int)param_1 + 8) + -1;
  if (*(int *)((int)param_1 + 8) == 0) {
    _free(param_1);
  }
  return;
}

// ===== 0x41ec50  FUN_0041ec50  (154 байт)
undefined4 * __thiscall FUN_0041ec50(void *this,ushort *param_1)

{
  ushort uVar1;
  undefined4 *puVar2;
  void *pvVar3;
  
  puVar2 = operator_new(0x14);
  if (puVar2 == (undefined4 *)0x0) {
    puVar2 = (undefined4 *)0x0;
  }
  else {
    uVar1 = *param_1;
    *puVar2 = &PTR_LAB_004ddbf0;
    puVar2[3] = 0;
    puVar2[2] = (uint)uVar1;
    pvVar3 = operator_new((uint)uVar1 * 4);
    puVar2[1] = pvVar3;
    *puVar2 = &PTR_FUN_004ddbfc;
    puVar2[4] = 0;
  }
  *(undefined4 **)this = puVar2;
  if (puVar2 != (undefined4 *)0x0) {
    (**(code **)*puVar2)();
  }
  return this;
}

// ===== 0x41ecf0  FUN_0041ecf0  (394 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined4 FUN_0041ecf0(int *param_1,undefined4 *param_2)

{
  char *pcVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  char *pcVar5;
  undefined4 unaff_EBX;
  undefined4 unaff_EBP;
  short unaff_DI;
  undefined4 *puVar6;
  uint unaff_retaddr;
  short sStack_58;
  undefined4 uStack_56;
  undefined4 uStack_52;
  undefined1 auStack_4e [4];
  undefined2 uStack_4a;
  undefined2 uStack_48;
  undefined2 uStack_46;
  undefined4 auStack_44 [2];
  byte abStack_3c [16];
  void *pvStack_2c;
  uint local_10;
  
  local_10 = DAT_512dfc ^ unaff_retaddr;
  uStack_56._2_2_ = (undefined2)unaff_EBX;
  uStack_52._0_2_ = (undefined2)((uint)unaff_EBX >> 0x10);
  sStack_58 = (short)unaff_EBP;
  uStack_56._0_2_ = (undefined2)((uint)unaff_EBP >> 0x10);
  uVar3 = (**(code **)(*param_1 + 0xc))();
  auStack_4e._2_2_ = (undefined2)uVar3;
  uStack_4a = (undefined2)((uint)uVar3 >> 0x10);
  uStack_52._2_2_ = 1;
  if (param_2[3] != 0) {
    uStack_52._2_2_ = 2;
  }
  auStack_4e._0_2_ = 0;
  uVar3 = 2;
  (**(code **)(*param_1 + 0x18))((int)&uStack_52 + 2,2);
  iVar4 = (**(code **)(*param_1 + 0xc))();
  auStack_4e = (undefined1  [4])(iVar4 + sStack_58 * 10);
  uStack_52._2_2_ = 0x1000;
  uStack_4a = 0x10;
  uStack_48 = 0;
  (**(code **)(*param_1 + 0x18))((int)&uStack_52 + 2,10);
  if (1 < unaff_DI) {
    pcVar5 = (char *)param_2[3];
    sStack_58 = 0x1001;
    pcVar1 = pcVar5 + 1;
    do {
      cVar2 = *pcVar5;
      pcVar5 = pcVar5 + 1;
    } while (cVar2 != '\0');
    uStack_52 = (int)pcVar5 - (int)pcVar1;
    uStack_56 = iVar4 + 0x10 + unaff_DI * 10;
    (**(code **)(*param_1 + 0x18))(&sStack_58,10);
  }
  auStack_4e._2_2_ = 0;
  uStack_4a = 0;
  uStack_48 = 0;
  uStack_46 = 0;
  auStack_44[0] = 0;
  auStack_44[1] = 0;
  FUN_0041eaf0((undefined4 *)(auStack_4e + 2),*param_2);
  (**(code **)(*param_1 + 0x18))(auStack_4e + 2,0x10);
  pcVar1 = (char *)param_2[3];
  if (pcVar1 != (char *)0x0) {
    pcVar5 = pcVar1;
    do {
      cVar2 = *pcVar5;
      pcVar5 = pcVar5 + 1;
    } while (cVar2 != '\0');
    (**(code **)(*param_1 + 0x18))(pcVar1,(int)pcVar5 - (int)(pcVar1 + 1));
  }
  puVar6 = auStack_44;
  for (iVar4 = 6; iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
  }
  *(undefined2 *)puVar6 = 0;
  iVar4 = 0;
  do {
    abStack_3c[iVar4] = (&DAT_5015b0)[iVar4] ^ 0x40;
    iVar4 = iVar4 + 1;
  } while (iVar4 != 0x12);
  auStack_44[1] = uVar3;
  uVar3 = (**(code **)(*param_1 + 0x18))(auStack_44,0x1a);
  return CONCAT31((int3)((uint)uVar3 >> 8),1);
}

// ===== 0x41ee80  FUN_0041ee80  (380 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined4 FUN_0041ee80(int *param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 unaff_EBX;
  undefined4 unaff_EBP;
  byte *pbVar4;
  short unaff_DI;
  byte *pbVar5;
  bool bVar6;
  bool bVar7;
  uint unaff_retaddr;
  byte *pbVar8;
  undefined4 uVar9;
  int iStack_6c;
  undefined4 uStack_68;
  short sStack_58;
  undefined2 uStack_56;
  undefined2 uStack_54;
  undefined2 uStack_52;
  undefined2 local_50;
  undefined2 uStack_4e;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  int iStack_38;
  byte abStack_34 [16];
  void *pvStack_24;
  uint local_10;
  
  local_10 = DAT_512dfc ^ unaff_retaddr;
  sStack_58 = (short)unaff_EBX;
  uStack_56 = (undefined2)((uint)unaff_EBX >> 0x10);
  local_50 = 0;
  uStack_4e = 0;
  uStack_68 = 0x41eebe;
  uStack_4c = (**(code **)(*param_1 + 0xc))();
  iVar1 = *param_1;
  uStack_68 = 0;
  iStack_6c = 0x41eeca;
  iStack_6c = (**(code **)(iVar1 + 0x1c))();
  iStack_6c = iStack_6c + -0x1a;
  (**(code **)(iVar1 + 8))();
  uVar9 = 0x1a;
  pbVar8 = abStack_34;
  (**(code **)(*param_1 + 0x18))(pbVar8,0x1a);
  iVar1 = 0;
  do {
    abStack_34[iVar1] = abStack_34[iVar1] ^ 0x40;
    iVar1 = iVar1 + 1;
  } while (iVar1 != 0x12);
  bVar6 = false;
  iVar2 = 0;
  bVar7 = true;
  iVar1 = 0x12;
  pbVar4 = abStack_34;
  pbVar5 = &DAT_5015b0;
  do {
    if (iVar1 == 0) break;
    iVar1 = iVar1 + -1;
    bVar6 = *pbVar4 < *pbVar5;
    bVar7 = *pbVar4 == *pbVar5;
    pbVar4 = pbVar4 + 1;
    pbVar5 = pbVar5 + 1;
  } while (bVar7);
  if (!bVar7) {
    iVar2 = (1 - (uint)bVar6) - (uint)(bVar6 != 0);
  }
  if ((iVar2 == 0) && (iStack_38 != 0)) {
    (**(code **)(*param_1 + 8))(iStack_38,0);
    iStack_6c = 0;
    (**(code **)(*param_1 + 0x18))(&iStack_6c,2);
    for (; 0 < unaff_DI; unaff_DI = unaff_DI + -1) {
      sStack_58 = 0;
      uStack_56 = 0;
      uStack_54 = 0;
      uStack_52 = 0;
      local_50 = 0;
      (**(code **)(*param_1 + 0x18))(&sStack_58,10);
      if ((sStack_58 == 0x1000) && (CONCAT22(local_50,uStack_52) == 0x10)) {
        uVar3 = (**(code **)(*param_1 + 0xc))();
        (**(code **)(*param_1 + 8))(CONCAT22(uStack_54,uStack_56),0);
        uStack_54 = 0;
        uStack_52 = 0;
        local_50 = 0;
        uStack_4e = 0;
        uStack_4c = 0;
        uStack_48 = 0;
        (**(code **)(*param_1 + 0x18))(&uStack_54,0x10);
        uVar9 = FUN_0041eb30((int *)&stack0xffffffa4);
        (**(code **)(*param_1 + 8))(uVar3,0);
      }
    }
  }
  (**(code **)(*param_1 + 8))(unaff_EBP,0,pbVar8,uVar9);
  return uStack_68;
}

// ===== 0x41f000  FUN_0041f000  (57 байт)
undefined4 * __fastcall FUN_0041f000(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(0xc);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1[1] = 4;
    *puVar1 = &PTR_FUN_004ddc08;
    puVar1[2] = 0;
  }
  *param_1 = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x41f040  FUN_0041f040  (57 байт)
undefined4 * __fastcall FUN_0041f040(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(0xc);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1[1] = 3;
    *puVar1 = &PTR_FUN_004ddc18;
    puVar1[2] = 0;
  }
  *param_1 = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x41f080  FUN_0041f080  (57 байт)
undefined4 * __fastcall FUN_0041f080(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(0xc);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1[1] = 2;
    *puVar1 = &PTR_FUN_004ddc28;
    puVar1[2] = 0;
  }
  *param_1 = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x41f0c0  FUN_0041f0c0  (57 байт)
undefined4 * __fastcall FUN_0041f0c0(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(0xc);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1[1] = 1;
    *puVar1 = &PTR_FUN_004ddc38;
    puVar1[2] = 0;
  }
  *param_1 = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x41f100  FUN_0041f100  (1152 байт)
undefined4 __cdecl FUN_0041f100(int param_1,int *param_2,int param_3)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  int iVar3;
  code *_Memory;
  int *piVar4;
  undefined4 uVar5;
  uint uVar6;
  undefined1 uVar7;
  void *unaff_EBX;
  uint uVar8;
  int iVar9;
  code *pcVar10;
  code *pcVar11;
  int *piStack_78;
  code *pcStack_74;
  code *pcStack_70;
  void *pvStack_6c;
  code *local_68;
  int iStack_64;
  code *pcStack_60;
  code *pcStack_5c;
  int iStack_58;
  int iStack_54;
  int iStack_50;
  int iStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  int iStack_40;
  int iStack_3c;
  int iStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  uint uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  ushort uStack_10;
  
  local_68 = (code *)0x0;
  iStack_40 = (**(code **)(*param_2 + 0x14))();
  switch(iStack_40) {
  case 1:
    iVar9 = 4;
    piStack_78 = (int *)0x20;
    uVar7 = 8;
    break;
  default:
    pcStack_5c = (code *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&pcStack_5c,&DAT_4f8030);
  case 3:
    iVar9 = 3;
    piStack_78 = (int *)0x18;
    uVar7 = 0;
    local_68 = FUN_00418920;
    break;
  case 5:
    iVar9 = 3;
    piStack_78 = (int *)0x18;
    uVar7 = 8;
    local_68 = (code *)&LAB_00418b30;
    break;
  case 6:
  case 8:
    iVar9 = 2;
    piStack_78 = (int *)0x10;
    uVar7 = 0;
    break;
  case 7:
    iVar9 = 2;
    piStack_78 = (int *)0x10;
    uVar7 = 1;
    break;
  case 9:
    iVar9 = 2;
    piStack_78 = (int *)0x10;
    uVar7 = 4;
    break;
  case 0x11:
    uVar7 = 8;
    iVar9 = 1;
    piStack_78 = (int *)&DAT_000008;
  }
  FUN_0041cbd0((int *)&pcStack_70);
  local_4._0_1_ = 1;
  if (pcStack_70 == (code *)0x0) {
    pcStack_5c = (code *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&pcStack_5c,&DAT_4e9810);
  }
  iVar3 = (**(code **)(*param_2 + 8))();
  iStack_64 = iVar3;
  puStack_48 = (undefined1 *)(**(code **)(*param_2 + 0xc))();
  uVar8 = iVar3 * iVar9;
  puStack_44 = &stack0xffffff74;
  FUN_00416ab0(&iStack_3c,param_2);
  local_4._0_1_ = 2;
  puStack_44 = (undefined1 *)uStack_34;
  _Memory = operator_new(uVar8);
  pcStack_60 = _Memory;
  if (_Memory == (code *)0x0) {
    pcStack_5c = _Memory;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&pcStack_5c,&DAT_4e97d8);
  }
  pvStack_6c = operator_new(uVar8 * 2);
  if (pvStack_6c == (void *)0x0) {
    pcStack_5c = (code *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&pcStack_5c,&DAT_4e97d8);
  }
  pcStack_74 = (code *)0x0;
  local_4._0_1_ = 3;
  uVar2 = (undefined1)local_4;
  local_4._0_1_ = 3;
  if (*(char *)(param_3 + 8) != '\0') {
    switch(iVar9) {
    case 1:
      local_4._0_1_ = uVar2;
      piVar4 = FUN_0041f0c0(&iStack_50);
      local_4._0_1_ = 7;
      FUN_0045f670(&pcStack_74,piVar4);
      local_4._0_1_ = 3;
      FUN_0044bb80(&iStack_50);
      uVar2 = (undefined1)local_4;
      break;
    case 2:
      local_4._0_1_ = uVar2;
      piVar4 = FUN_0041f080(&iStack_54);
      local_4._0_1_ = 6;
      FUN_0045f670(&pcStack_74,piVar4);
      local_4._0_1_ = 3;
      FUN_0044bb80(&iStack_54);
      uVar2 = (undefined1)local_4;
      break;
    case 3:
      local_4._0_1_ = uVar2;
      piVar4 = FUN_0041f040(&iStack_58);
      local_4._0_1_ = 5;
      FUN_0045f670(&pcStack_74,piVar4);
      local_4._0_1_ = 3;
      FUN_0044bb80(&iStack_58);
      uVar2 = (undefined1)local_4;
      break;
    case 4:
      piVar4 = FUN_0041f000(&pcStack_5c);
      local_4._0_1_ = 4;
      FUN_0045f670(&pcStack_74,piVar4);
      local_4._0_1_ = 3;
      FUN_0044bb80((int *)&pcStack_5c);
      uVar2 = (undefined1)local_4;
      break;
    default:
      iStack_4c = 0;
      local_4._0_1_ = uVar2;
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(&iStack_4c,&DAT_4f8030);
    }
  }
  local_4._0_1_ = uVar2;
  puVar1 = puStack_48;
  uStack_1c = 0;
  uStack_18 = 0;
  uStack_20._0_3_ = 0x20000;
  if (*(char *)(param_3 + 8) != '\0') {
    uStack_20._0_3_ = 0xa0000;
  }
  uStack_20 = (uint)(uint3)uStack_20;
  uStack_10 = CONCAT11(uVar7,piStack_78._0_1_) | 0x2000;
  uStack_14 = CONCAT22((short)puStack_48,(short)iStack_64);
  (**(code **)(*(int *)pcStack_70 + 0x18))();
  if (puVar1 != (undefined1 *)0x0) {
    iVar9 = 0;
    iStack_64 = (int)puVar1;
    do {
      if (pcStack_70 == (code *)0x0) {
        pcVar10 = (code *)(iVar9 + iStack_40);
        for (uVar6 = uVar8 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
          *(undefined4 *)_Memory = *(undefined4 *)pcVar10;
          pcVar10 = pcVar10 + 4;
          _Memory = _Memory + 4;
        }
        for (uVar6 = uVar8 & 3; pcVar11 = local_68, uVar6 != 0; uVar6 = uVar6 - 1) {
          *_Memory = *pcVar10;
          pcVar10 = pcVar10 + 1;
          _Memory = _Memory + 1;
        }
      }
      else {
        (*pcStack_70)(_Memory);
        pcVar11 = _Memory;
      }
      if (*(char *)(param_1 + 8) == '\0') {
        pcVar10 = pcStack_74;
        for (uVar6 = uVar8 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
          *(undefined4 *)pcVar10 = *(undefined4 *)pcVar11;
          pcVar11 = pcVar11 + 4;
          pcVar10 = pcVar10 + 4;
        }
        for (uVar6 = uVar8 & 3; _Memory = local_68, uVar6 != 0; uVar6 = uVar6 - 1) {
          *pcVar10 = *pcVar11;
          pcVar11 = pcVar11 + 1;
          pcVar10 = pcVar10 + 1;
        }
      }
      else {
        FUN_0042a9e0(unaff_EBX,(byte *)pcStack_74,(byte *)pcVar11,(int)pvStack_6c);
        _Memory = pcVar11;
      }
      (**(code **)(*piStack_78 + 0x18))();
      iVar9 = iVar9 + iStack_4c;
      iStack_64 = iStack_64 + -1;
    } while (iStack_64 != 0);
  }
  _free(_Memory);
  _free(pcStack_74);
  uStack_34 = *(undefined4 *)(param_1 + 4);
  uStack_30 = *(undefined4 *)(param_1 + 8);
  uStack_2c = *(undefined4 *)(param_1 + 0xc);
  iStack_38 = (int)puStack_48;
  puStack_48 = &stack0xffffff68;
  FUN_0041ecf0(piStack_78,&iStack_38);
  local_4._0_1_ = 2;
  if (pcStack_74 != (code *)0x0) {
    (**(code **)(*(int *)pcStack_74 + 4))();
  }
  local_4._0_1_ = 1;
  uVar5 = FUN_00416b20(&iStack_3c);
  if (pcStack_70 != (code *)0x0) {
    uVar5 = (**(code **)(*(int *)pcStack_70 + 4))();
  }
  return CONCAT31((int3)((uint)uVar5 >> 8),1);
}

// ===== 0x41f5d0  FUN_0041f5d0  (1735 байт)
uint __cdecl FUN_0041f5d0(int *param_1)

{
  int *piVar1;
  byte bVar2;
  ushort uVar3;
  uint uVar4;
  int *piVar5;
  undefined4 uVar6;
  uint *_Memory;
  uint uVar7;
  int unaff_EBX;
  uint *puVar8;
  uint *puVar9;
  int iVar10;
  uint *puVar11;
  void *pvVar12;
  uint *puVar13;
  uint *puVar14;
  int iStack_6c;
  int iStack_68;
  uint *puStack_64;
  void *pvStack_60;
  int *piStack_5c;
  uint *local_58;
  uint *puStack_54;
  int iStack_50;
  uint uStack_4c;
  uint uStack_48;
  uint *puStack_44;
  uint *puStack_40;
  uint *puStack_3c;
  uint uStack_38;
  uint uStack_34;
  int iStack_30;
  uint *puStack_2c;
  undefined4 uStack_28;
  char cStack_24;
  char cStack_23;
  ushort uStack_21;
  ushort uStack_1f;
  byte bStack_1d;
  ushort uStack_18;
  ushort uStack_16;
  void *pvStack_14;
  void *pvStack_10;
  
  piVar1 = param_1;
  local_58 = (uint *)0x0;
  uVar4 = (**(code **)(*param_1 + 0x18))();
  if (uVar4 != 0x12) goto LAB_0041f6cc;
  uVar4 = (uint)uStack_18;
  bVar2 = (byte)uStack_18;
  if (((8 < uStack_28._2_1_) && (bVar2 == 8)) || ((uStack_28._1_1_ != '\0' && (8 < bVar2))))
  goto LAB_0041f6cc;
  switch(bVar2) {
  case 8:
    iVar10 = 0xe;
    unaff_EBX = iVar10;
    break;
  default:
switchD_0041f66a_caseD_9:
    puStack_44 = (uint *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&puStack_44,&DAT_4f8030);
  case 0xf:
switchD_0041f66a_caseD_f:
    iVar10 = 8;
    unaff_EBX = iVar10;
    break;
  case 0x10:
    uVar3 = uStack_18 >> 8 & 0xf;
    if (uVar3 < 2) {
      puStack_40 = (uint *)&stack0xffffff78;
      iVar10 = FUN_0041ee80(piVar1);
      iStack_6c = iVar10;
      if (iVar10 == 0) goto switchD_0041f66a_caseD_f;
    }
    else {
      if (uVar3 != 4) goto switchD_0041f66a_caseD_9;
      iVar10 = 9;
      unaff_EBX = iVar10;
    }
    break;
  case 0x18:
    iVar10 = (-(uint)(((byte)(uStack_18 >> 8) & 0xf) != 8) & 0xfffffffe) + 5;
    unaff_EBX = iVar10;
    break;
  case 0x20:
    iVar10 = 1;
    unaff_EBX = iVar10;
  }
  if (cStack_24 != '\0') {
    (**(code **)(*piVar1 + 8))();
  }
  pvStack_60 = (void *)0x0;
  puStack_8._0_1_ = 2;
  if (cStack_23 == '\0') {
    pvVar12 = (void *)0x0;
  }
  else {
    if (bStack_1d < 0x18) {
      puStack_8._0_1_ = 1;
      FUN_0044bb80((int *)&pvStack_60);
      uVar4 = FUN_0044bb80((int *)&piStack_5c);
LAB_0041f6cc:
      return uVar4 & 0xffffff00;
    }
    piVar5 = FUN_0041ec50(&puStack_40,&uStack_1f);
    puStack_8._0_1_ = 3;
    FUN_0045f670(&pvStack_60,piVar5);
    puStack_8._0_1_ = 2;
    FUN_0044bb80((int *)&puStack_40);
    pvVar12 = pvStack_60;
    if (pvStack_60 == (void *)0x0) {
      puStack_40 = (uint *)0x0;
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(&puStack_40,&DAT_4e9810);
    }
    *(uint *)((int)pvStack_60 + 0xc) = (uint)uStack_21;
    if (bStack_1d >> 3 == 3) {
      puVar8 = operator_new((uint)uStack_1f * 3);
      if (puVar8 == (uint *)0x0) {
        puStack_44 = puVar8;
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&puStack_44,&DAT_4e9810);
      }
      (**(code **)(*piVar1 + 0x18))();
      FUN_004189e0(*(uint **)((int)pvVar12 + 4),puVar8,(uint)uStack_1f);
      _free(puVar8);
      iVar10 = iStack_6c;
    }
    else {
      if (bStack_1d >> 3 != 4) {
        puStack_40 = (uint *)0x0;
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&puStack_40,&DAT_4f8030);
      }
      (**(code **)(*piVar1 + 0x18))();
    }
  }
  uStack_38 = (uint)uStack_18;
  uStack_34 = (uint)uStack_16;
  piVar5 = FUN_00416e60(&puStack_40,(int *)&uStack_38,iVar10);
  puStack_8._0_1_ = 4;
  FUN_0045f670(&piStack_5c,piVar5);
  puStack_8._0_1_ = 2;
  if (puStack_40 != (uint *)0x0) {
    (**(code **)(*puStack_40 + 4))();
  }
  if (piStack_5c == (int *)0x0) {
    puStack_40 = (uint *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&puStack_40,&DAT_4e9810);
  }
  uVar6 = (**(code **)(*piStack_5c + 0x14))();
  uStack_4c = FUN_00416740(uVar6);
  puStack_3c = (uint *)&stack0xffffff7c;
  FUN_00416ab0(&iStack_30,piStack_5c);
  puVar8 = puStack_2c;
  if ((char)((uint)unaff_EBX >> 0x10) == '\0') {
    iVar10 = (uStack_34 - 1) * uStack_28;
    uStack_28 = -uStack_28;
    puVar8 = (uint *)(iVar10 + (int)puStack_2c);
  }
  puVar11 = (uint *)(uStack_18 * uStack_4c);
  local_58 = puVar8;
  puStack_54 = puVar11;
  iStack_50 = uStack_28;
  _Memory = operator_new((uint)puVar11);
  if (_Memory == (uint *)0x0) {
    puStack_40 = _Memory;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&puStack_40,&DAT_4e97d8);
  }
  if ((char)((uint)unaff_EBX >> 0x18) == '\0') {
    puVar13 = (uint *)(((int)(((uint)pvStack_14 & 0xff) + 1) >> 3) * (uint)uStack_18);
    puVar9 = (uint *)(uint)uStack_16;
    puStack_3c = puVar13;
    if (-1 < (int)((int)(uint)uStack_16 + -1)) {
      do {
        puStack_40 = puVar9;
        (**(code **)(*piVar1 + 0x18))();
        if (puVar13 == puVar11) {
          puVar9 = _Memory;
          puVar14 = puVar8;
          for (uVar4 = (uint)puStack_54 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
            *puVar14 = *puVar9;
            puVar9 = puVar9 + 1;
            puVar14 = puVar14 + 1;
          }
          for (uVar4 = (uint)puStack_54 & 3; puVar11 = puStack_54, puVar13 = puStack_3c, uVar4 != 0;
              uVar4 = uVar4 - 1) {
            *(char *)puVar14 = (char)*puVar9;
            puVar9 = (uint *)((int)puVar9 + 1);
            puVar14 = (uint *)((int)puVar14 + 1);
          }
        }
        else if ((char)pvStack_14 == '\b') {
          if (pvVar12 != (void *)0x0) {
            FUN_0041e250(pvStack_60,puVar8,_Memory,(uint)uStack_18);
          }
        }
        else if ((char)pvStack_14 == '\x18') {
          FUN_004189e0(puVar8,_Memory,(uint)uStack_18);
        }
        puVar8 = (uint *)((int)puVar8 + iStack_50);
        puStack_40 = (uint *)((int)puStack_40 + -1);
        puVar9 = puStack_40;
      } while (puStack_40 != (uint *)0x0);
    }
  }
  else {
    uVar4 = (**(code **)(*piVar1 + 0x1c))();
    puStack_40 = operator_new(uVar4);
    if (puStack_40 == (uint *)0x0) {
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(&puStack_40,&DAT_4e97d8);
    }
    iVar10 = (**(code **)(*piVar1 + 0x18))();
    puStack_3c = (uint *)(iVar10 + (int)puStack_40);
    puStack_44 = (uint *)(uint)uStack_18;
    puStack_64 = (uint *)0x0;
    iStack_68 = 0;
    puVar11 = _Memory;
    puVar13 = puStack_40;
    while ((puVar13 < puStack_3c && (iStack_68 < (int)(uint)uStack_16))) {
      bVar2 = (byte)*puVar13;
      puVar9 = (uint *)((int)puVar13 + 1);
      if ((char)bVar2 < '\0') {
        uVar4 = 0;
        switch((uint)pvStack_14 & 0xff) {
        case 8:
          uVar4 = (uint)*(byte *)puVar9;
          puVar9 = (uint *)((int)puVar13 + 2);
          break;
        case 0xf:
        case 0x10:
          uVar4 = (uint)*(ushort *)puVar9;
          puVar9 = (uint *)((int)puVar13 + 3);
          break;
        case 0x18:
          uVar4 = (uint)*(uint3 *)puVar9;
          puVar9 = puVar13 + 1;
          break;
        case 0x20:
          uVar4 = *puVar9;
          puVar9 = (uint *)((int)puVar13 + 5);
        }
        uVar7 = (uint)(byte)((bVar2 & 0x7f) + 1);
        puVar13 = puVar9;
        if (-1 < (int)(uVar7 - 1)) {
          do {
            uStack_48 = uVar7;
            if (uStack_4c == 1) {
              *(char *)puVar11 = (char)uVar4;
              puVar11 = (uint *)((int)puVar11 + 1);
            }
            else if (uStack_4c == 2) {
              *(short *)puVar11 = (short)uVar4;
              puVar11 = (uint *)((int)puVar11 + 2);
            }
            else if (uStack_4c == 4) {
              *puVar11 = uVar4;
              puVar11 = puVar11 + 1;
            }
            puStack_64 = (uint *)((int)puStack_64 + 1);
            if ((puStack_64 == puStack_44) &&
               (puStack_64 = (uint *)0x0, puVar11 = _Memory, iStack_68 < (int)(uint)uStack_16)) {
              for (uVar7 = (uint)puStack_54 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
                *puVar8 = *puVar11;
                puVar11 = puVar11 + 1;
                puVar8 = puVar8 + 1;
              }
              for (uVar7 = (uint)puStack_54 & 3; uVar7 != 0; uVar7 = uVar7 - 1) {
                *(char *)puVar8 = (char)*puVar11;
                puVar11 = (uint *)((int)puVar11 + 1);
                puVar8 = (uint *)((int)puVar8 + 1);
              }
              puVar8 = (uint *)((int)local_58 + iStack_50);
              iStack_68 = iStack_68 + 1;
              puVar11 = _Memory;
              local_58 = puVar8;
            }
            uVar7 = uStack_48 - 1;
          } while (uStack_48 - 1 != 0);
          uStack_48 = 0;
        }
      }
      else {
        uVar4 = (uint)(byte)(bVar2 + 1);
        puVar13 = puVar9;
        if (-1 < (int)((byte)(bVar2 + 1) - 1)) {
          do {
            uStack_48 = uVar4;
            uVar4 = 0;
            switch((uint)pvStack_14 & 0xff) {
            case 8:
              uVar4 = (uint)(byte)*puVar9;
              puVar9 = (uint *)((int)puVar9 + 1);
              break;
            case 0xf:
            case 0x10:
              uVar4 = (uint)(ushort)*puVar9;
              puVar9 = (uint *)((int)puVar9 + 2);
              break;
            case 0x18:
              uVar4 = (uint)(uint3)*puVar9;
              puVar9 = (uint *)((int)puVar9 + 3);
              break;
            case 0x20:
              uVar4 = *puVar9;
              puVar9 = puVar9 + 1;
            }
            if (uStack_4c == 1) {
              *(char *)puVar11 = (char)uVar4;
              puVar11 = (uint *)((int)puVar11 + 1);
            }
            else if (uStack_4c == 2) {
              *(short *)puVar11 = (short)uVar4;
              puVar11 = (uint *)((int)puVar11 + 2);
            }
            else if (uStack_4c == 4) {
              *puVar11 = uVar4;
              puVar11 = puVar11 + 1;
            }
            puStack_64 = (uint *)((int)puStack_64 + 1);
            if ((puStack_64 == puStack_44) &&
               (puStack_64 = (uint *)0x0, puVar11 = _Memory, iStack_68 < (int)(uint)uStack_16)) {
              puVar13 = puVar8;
              for (uVar4 = (uint)puStack_54 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
                *puVar13 = *puVar11;
                puVar11 = puVar11 + 1;
                puVar13 = puVar13 + 1;
              }
              for (uVar4 = (uint)puStack_54 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
                *(char *)puVar13 = (char)*puVar11;
                puVar11 = (uint *)((int)puVar11 + 1);
                puVar13 = (uint *)((int)puVar13 + 1);
              }
              puVar8 = (uint *)((int)puVar8 + iStack_50);
              iStack_68 = iStack_68 + 1;
              puVar11 = _Memory;
            }
            uVar4 = uStack_48 - 1;
          } while (uStack_48 - 1 != 0);
          uStack_48 = 0;
          local_58 = puVar8;
          puVar13 = puVar9;
        }
      }
    }
    _free(puStack_40);
  }
  _free(_Memory);
  FUN_0041e460(&param_1,(int *)&piStack_5c);
  puStack_8._0_1_ = 2;
  FUN_00416b20(&iStack_30);
  puStack_8._0_1_ = 1;
  FUN_0044bb80((int *)&pvStack_60);
  uVar6 = FUN_0044bb80((int *)&piStack_5c);
  return CONCAT31((int3)((uint)uVar6 >> 8),1);
}

// ===== 0x41fd40  FUN_0041fd40  (20 байт)
void __fastcall FUN_0041fd40(undefined4 *param_1)

{
  *param_1 = &PTR_LAB_004ddc48;
  if ((undefined4 *)param_1[3] != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)param_1[3])(1);
  }
  return;
}

// ===== 0x41fe40  FUN_0041fe40  (26 байт)
void __thiscall FUN_0041fe40(void *this,undefined4 param_1)

{
  *(undefined ***)this = &PTR_LAB_004ddc48;
  *(undefined4 *)((int)this + 4) = 0;
  *(undefined4 *)((int)this + 8) = 0;
  *(undefined4 *)((int)this + 0xc) = param_1;
  return;
}

// ===== 0x41fe60  FUN_0041fe60  (38 байт)
void __cdecl FUN_0041fe60(undefined2 *param_1,undefined2 *param_2)

{
  for (; param_1 != param_2; param_1 = param_1 + 1) {
    *param_1 = CONCAT11((char)*param_1,(char)((ushort)*param_1 >> 8));
  }
  return;
}

// ===== 0x41fe90  FUN_0041fe90  (20 байт)
void __fastcall FUN_0041fe90(undefined4 *param_1)

{
  *param_1 = &PTR_LAB_004ddc54;
  if ((undefined4 *)param_1[1] != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)param_1[1])(1);
  }
  return;
}

// ===== 0x41ff50  FUN_0041ff50  (26 байт)
void __thiscall FUN_0041ff50(void *this,undefined4 param_1)

{
  *(undefined ***)this = &PTR_LAB_004ddc54;
  *(undefined4 *)((int)this + 4) = param_1;
  *(undefined1 *)((int)this + 8) = 1;
  *(undefined1 *)((int)this + 9) = 0;
  return;
}

// ===== 0x41ff70  FUN_0041ff70  (20 байт)
void __fastcall FUN_0041ff70(undefined4 *param_1)

{
  *param_1 = &PTR_FUN_004ddc60;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  return;
}

// ===== 0x41ff90  FUN_0041ff90  (7 байт)
void __fastcall FUN_0041ff90(undefined4 *param_1)

{
  *param_1 = &PTR_FUN_004ddc60;
  return;
}

// ===== 0x41ffa0  FUN_0041ffa0  (133 байт)
uint __thiscall FUN_0041ffa0(void *this,undefined4 *param_1,uint param_2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  int iVar7;
  
  if (param_2 == 0) {
    return 0;
  }
  iVar2 = *(int *)((int)this + 8);
  uVar4 = param_2;
  do {
    uVar1 = iVar2 - *(int *)((int)this + 0xc);
    if (uVar4 < uVar1) {
      uVar1 = uVar4;
    }
    puVar5 = *(undefined4 **)((int)this + 0xc);
    puVar6 = param_1;
    for (uVar3 = uVar1 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
      *puVar6 = *puVar5;
      puVar5 = puVar5 + 1;
      puVar6 = puVar6 + 1;
    }
    for (uVar3 = uVar1 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
      *(undefined1 *)puVar6 = *(undefined1 *)puVar5;
      puVar5 = (undefined4 *)((int)puVar5 + 1);
      puVar6 = (undefined4 *)((int)puVar6 + 1);
    }
    iVar7 = *(int *)((int)this + 0xc) + uVar1;
    param_1 = (undefined4 *)((int)param_1 + uVar1);
    uVar4 = uVar4 - uVar1;
    iVar2 = *(int *)((int)this + 8);
    *(int *)((int)this + 0xc) = iVar7;
    if (iVar7 == iVar2) {
      (**(code **)(*(int *)this + 4))();
      iVar2 = *(int *)((int)this + 8);
      if (*(int *)((int)this + 0xc) == iVar2) {
        return param_2 - uVar4;
      }
    }
  } while (uVar4 != 0);
  return param_2;
}

// zlib, кодировки XML, контейнеры, изображения
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x42a770–0x435fd0, функций: 236.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x42a770  FUN_0042a770  (57 байт)
undefined4 __cdecl FUN_0042a770(int *param_1,int param_2)

{
  FUN_00429af0(param_1,param_2,(int *)0x0);
  (**(code **)(param_2 + 0x24))(*(undefined4 *)(param_2 + 0x28),param_1[10]);
  (**(code **)(param_2 + 0x24))(*(undefined4 *)(param_2 + 0x28),param_1[9]);
  (**(code **)(param_2 + 0x24))(*(undefined4 *)(param_2 + 0x28),param_1);
  return 0;
}

// ===== 0x42a7b0  FUN_0042a7b0  (291 байт)
uint __cdecl FUN_0042a7b0(uint param_1,byte *param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  uint uVar18;
  uint uVar19;
  
  uVar2 = param_1 & 0xffff;
  uVar19 = param_1 >> 0x10;
  if (param_2 != (byte *)0x0) {
    while (param_3 != 0) {
      uVar1 = param_3;
      if (0x15af < param_3) {
        uVar1 = 0x15b0;
      }
      param_3 = param_3 - uVar1;
      if (0xf < (int)uVar1) {
        uVar18 = uVar1 >> 4;
        uVar1 = uVar1 + uVar18 * -0x10;
        do {
          iVar3 = uVar2 + *param_2;
          iVar4 = iVar3 + (uint)param_2[1];
          iVar5 = iVar4 + (uint)param_2[2];
          iVar6 = iVar5 + (uint)param_2[3];
          iVar7 = iVar6 + (uint)param_2[4];
          iVar8 = iVar7 + (uint)param_2[5];
          iVar9 = iVar8 + (uint)param_2[6];
          iVar10 = iVar9 + (uint)param_2[7];
          iVar11 = iVar10 + (uint)param_2[8];
          iVar12 = iVar11 + (uint)param_2[9];
          iVar13 = iVar12 + (uint)param_2[10];
          iVar14 = iVar13 + (uint)param_2[0xb];
          iVar15 = iVar14 + (uint)param_2[0xc];
          iVar16 = iVar15 + (uint)param_2[0xd];
          iVar17 = iVar16 + (uint)param_2[0xe];
          uVar2 = iVar17 + (uint)param_2[0xf];
          uVar19 = uVar19 + iVar3 + iVar4 + iVar5 + iVar6 + iVar7 + iVar8 + iVar9 + iVar10 + iVar11
                   + iVar12 + iVar13 + iVar14 + iVar15 + iVar16 + iVar17 + uVar2;
          param_2 = param_2 + 0x10;
          uVar18 = uVar18 - 1;
        } while (uVar18 != 0);
      }
      for (; uVar1 != 0; uVar1 = uVar1 - 1) {
        uVar2 = uVar2 + *param_2;
        param_2 = param_2 + 1;
        uVar19 = uVar19 + uVar2;
      }
      uVar2 = uVar2 % 0xfff1;
      uVar19 = uVar19 % 0xfff1;
    }
    return uVar19 << 0x10 | uVar2;
  }
  return 1;
}

// ===== 0x42a8e0  FUN_0042a8e0  (19 байт)
void __cdecl FUN_0042a8e0(undefined4 param_1,size_t param_2,size_t param_3)

{
  _calloc(param_2,param_3);
  return;
}

// ===== 0x42a910  FUN_0042a910  (119 байт)
int __thiscall FUN_0042a910(void *this,int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  if (param_2 == 1) {
    return 1;
  }
  iVar1 = (**(code **)(*(int *)this + 8))(param_1);
  iVar3 = param_1;
  if (param_2 < 2) {
    if (iVar1 != 0) {
      return 1;
    }
  }
  else {
    while( true ) {
      iVar3 = iVar3 + *(int *)((int)this + 4);
      iVar2 = (**(code **)(*(int *)this + 8))(iVar3);
      if (iVar2 == iVar1) break;
      param_1 = param_1 + 1;
      param_2 = param_2 + -1;
      iVar1 = iVar2;
      if (param_2 < 2) {
        return param_1;
      }
    }
  }
  return param_1;
}

// ===== 0x42a990  FUN_0042a990  (68 байт)
int __thiscall FUN_0042a990(void *this,int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = 1;
  iVar2 = (**(code **)(*(int *)this + 8))(param_1);
  iVar1 = param_1;
  while( true ) {
    iVar1 = iVar1 + -1;
    if (iVar1 < 1) {
      return iVar4;
    }
    param_1 = param_1 + *(int *)((int)this + 4);
    iVar3 = (**(code **)(*(int *)this + 8))(param_1);
    if (iVar3 != iVar2) break;
    iVar4 = iVar4 + 1;
  }
  return iVar4;
}

// ===== 0x42a9e0  FUN_0042a9e0  (306 байт)
int __thiscall FUN_0042a9e0(void *this,byte *param_1,byte *param_2,int param_3)

{
  int iVar1;
  int *piVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  byte *pbVar6;
  int iVar7;
  byte *pbVar8;
  int local_8 [2];
  
  if (param_3 < 1) {
    return 0;
  }
  local_8[1] = 0x80;
  iVar5 = param_3;
  iVar7 = 0;
  do {
    param_3 = FUN_0042a990(this,(int)param_2);
    piVar2 = local_8 + 1;
    if (param_3 < 0x81) {
      piVar2 = &param_3;
    }
    iVar1 = *piVar2;
    if (iVar1 < 2) {
      local_8[0] = FUN_0042a910(this,(int)param_2,iVar5);
      piVar2 = &param_3;
      if (local_8[0] < 0x81) {
        piVar2 = local_8;
      }
      iVar1 = *piVar2;
      *param_1 = (char)iVar1 - 1;
      uVar3 = *(int *)((int)this + 4) * iVar1;
      iVar5 = iVar5 - iVar1;
      local_8[0] = iVar7 + 1 + uVar3;
      pbVar6 = param_2;
      pbVar8 = param_1 + 1;
      for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
        *(undefined4 *)pbVar8 = *(undefined4 *)pbVar6;
        pbVar6 = pbVar6 + 4;
        pbVar8 = pbVar8 + 4;
      }
      for (uVar4 = uVar3 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
        *pbVar8 = *pbVar6;
        pbVar6 = pbVar6 + 1;
        pbVar8 = pbVar8 + 1;
      }
      param_1 = param_1 + 1 + uVar3;
      param_2 = param_2 + uVar3;
      param_3 = iVar5;
    }
    else {
      *param_1 = (char)iVar1 - 1U | 0x80;
      param_1 = param_1 + 1;
      local_8[0] = iVar7 + 1 + *(int *)((int)this + 4);
      iVar5 = iVar5 - iVar1;
      (**(code **)(*(int *)this + 0xc))(&param_2,&param_1);
      param_2 = param_2 + (iVar1 + -1) * *(int *)((int)this + 4);
    }
    iVar7 = local_8[0];
  } while (0 < iVar5);
  return local_8[0];
}

// ===== 0x42ab20  FUN_0042ab20  (86 байт)
void __thiscall FUN_0042ab20(void *this,byte param_1)

{
  byte bVar1;
  int iVar2;
  byte bVar3;
  int iVar4;
  
  iVar4 = 1;
  iVar2 = 5;
  do {
    bVar1 = ('\x01' << ((byte)iVar2 & 0x1f)) - 1;
    bVar3 = ~bVar1;
    if ((param_1 & bVar3) == (bVar3 - 1 & bVar3)) {
      *(int *)((int)this + 4) = iVar4;
      *(uint *)this = *(uint *)this & (uint)bVar1;
      return;
    }
    iVar4 = iVar4 + 1;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  return;
}

// ===== 0x42ab80  FUN_0042ab80  (56 байт)
void __thiscall FUN_0042ab80(void *this,uint param_1)

{
  if (*(int *)((int)this + 4) == 0) {
    *(uint *)this = param_1 & 0xff;
    if ((char)(byte)param_1 < '\0') {
      FUN_0042ab20(this,(byte)param_1);
      return;
    }
  }
  else {
    *(uint *)this = param_1 & 0x3f | *(int *)this << 6;
    *(int *)((int)this + 4) = *(int *)((int)this + 4) + -1;
  }
  return;
}

// ===== 0x42abc0  FUN_0042abc0  (49 байт)
void __fastcall FUN_0042abc0(int param_1)

{
  undefined2 *puVar1;
  int iVar2;
  
  iVar2 = (**(code **)(**(int **)(param_1 + 0x208) + 8))(param_1,0x100);
  puVar1 = (undefined2 *)(param_1 + iVar2 * 2);
  *(int *)(param_1 + 0x200) = param_1;
  *(undefined2 **)(param_1 + 0x204) = puVar1;
  if (iVar2 != 0x100) {
    *puVar1 = 0xffff;
  }
  return;
}

// ===== 0x42ac00  FUN_0042ac00  (112 байт)
int __thiscall FUN_0042ac00(void *this,undefined4 *param_1)

{
  
  *(undefined4 **)((int)this + 0x208) = param_1;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  FUN_00422c40(*(int *)((int)this + 0x208) != 0,"A source is required.");
  FUN_0042abc0((int)this);
  return (int)this;
}

// ===== 0x42ac70  FUN_0042ac70  (13 байт)
void __fastcall FUN_0042ac70(undefined4 *param_1)

{
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  return;
}

// ===== 0x42ac80  FUN_0042ac80  (10 байт)
void __fastcall FUN_0042ac80(undefined4 *param_1)

{
  _free((void *)*param_1);
  return;
}

// ===== 0x42ac90  FUN_0042ac90  (108 байт)
void __fastcall FUN_0042ac90(int *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  
  iVar1 = (param_1[2] - *param_1 >> 1) << 1;
  if (iVar1 == 0) {
    iVar1 = 0x1000;
  }
  puVar2 = operator_new(iVar1 * 2);
  uVar3 = param_1[1] - *param_1 >> 1;
  puVar6 = (undefined4 *)*param_1;
  puVar7 = puVar2;
  for (uVar4 = (uVar3 & 0x7fffffff) >> 1; uVar4 != 0; uVar4 = uVar4 - 1) {
    *puVar7 = *puVar6;
    puVar6 = puVar6 + 1;
    puVar7 = puVar7 + 1;
  }
  for (iVar5 = (uVar3 & 1) << 1; iVar5 != 0; iVar5 = iVar5 + -1) {
    *(undefined1 *)puVar7 = *(undefined1 *)puVar6;
    puVar6 = (undefined4 *)((int)puVar6 + 1);
    puVar7 = (undefined4 *)((int)puVar7 + 1);
  }
  param_1[1] = (int)((int)puVar2 + (param_1[1] - *param_1 >> 1) * 2);
  param_1[2] = (int)(iVar1 * 2 + (int)puVar2);
  _free((void *)*param_1);
  *param_1 = (int)puVar2;
  return;
}

// ===== 0x42ad20  FUN_0042ad20  (89 байт)
int * __thiscall FUN_0042ad20(void *this,int *param_1)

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
  return this;
}

// ===== 0x42ad80  FUN_0042ad80  (107 байт)
void __cdecl FUN_0042ad80(undefined4 *param_1,int *param_2,int *param_3,int *param_4)

{
  int *piVar1;
  int *piVar2;
  
  if (param_2 == param_3) {
    *param_1 = param_4;
    return;
  }
  do {
    piVar1 = param_3 + -2;
    piVar2 = param_4 + -2;
    if ((undefined4 *)param_3[-2] != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)param_3[-2])();
    }
    if ((int *)*piVar2 != (int *)0x0) {
      (**(code **)(*(int *)*piVar2 + 4))();
    }
    *piVar2 = *piVar1;
    if ((undefined4 *)param_3[-1] != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)param_3[-1])();
    }
    if ((int *)param_4[-1] != (int *)0x0) {
      (**(code **)(*(int *)param_4[-1] + 4))();
    }
    param_4[-1] = param_3[-1];
    param_3 = piVar1;
    param_4 = piVar2;
  } while (piVar1 != param_2);
  *param_1 = piVar2;
  return;
}

// ===== 0x42adf0  FUN_0042adf0  (143 байт)
int __thiscall FUN_0042adf0(void *this,undefined4 *param_1)

{
  bool bVar1;
  undefined4 *puVar2;
  
  puVar2 = *(undefined4 **)((int)this + 8);
  while( true ) {
    if (puVar2 == *(undefined4 **)((int)this + 0xc)) {
      return -1;
    }
    bVar1 = wstring_equals(param_1,(undefined4 *)*puVar2);
    if (bVar1) break;
    puVar2 = puVar2 + 2;
  }
  return (int)puVar2 - *(int *)((int)this + 8) >> 3;
}

// ===== 0x42ae80  FUN_0042ae80  (90 байт)
undefined4 __fastcall FUN_0042ae80(int *param_1)

{
  undefined4 uVar1;
  void *unaff_EDI;
  undefined4 unaff_retaddr;
  
  uVar1 = (**(code **)(*param_1 + 8))();
  (**(code **)(*param_1 + 0x10))(unaff_retaddr,uVar1);
  return unaff_retaddr;
}

// ===== 0x42aee0  FUN_0042aee0  (61 байт)
int * __thiscall FUN_0042aee0(void *this,int *param_1,int param_2)

{
  undefined4 *puVar1;
  
  if (param_2 != -1) {
    puVar1 = *(undefined4 **)(*(int *)((int)this + 8) + 4 + param_2 * 8);
    *param_1 = (int)puVar1;
    if (puVar1 != (undefined4 *)0x0) {
      (**(code **)*puVar1)();
    }
    return param_1;
  }
  *param_1 = 0;
  return param_1;
}

// ===== 0x42af50  FUN_0042af50  (14 байт)
void __fastcall FUN_0042af50(undefined4 *param_1)

{
  param_1[1] = 0;
  *param_1 = 0;
  return;
}

// ===== 0x42af60  FUN_0042af60  (28 байт)
void __cdecl FUN_0042af60(undefined4 *param_1,undefined4 param_2,undefined4 param_3)

{
  *param_1 = param_2;
  param_1[1] = param_3;
  return;
}

// ===== 0x42af80  FUN_0042af80  (84 байт)
void __cdecl FUN_0042af80(int *param_1,int *param_2,int *param_3)

{
  for (; param_1 != param_2; param_1 = param_1 + 2) {
    if ((undefined4 *)*param_3 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*param_3)();
    }
    if ((int *)*param_1 != (int *)0x0) {
      (**(code **)(*(int *)*param_1 + 4))();
    }
    *param_1 = *param_3;
    if ((undefined4 *)param_3[1] != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)param_3[1])();
    }
    if ((int *)param_1[1] != (int *)0x0) {
      (**(code **)(*(int *)param_1[1] + 4))();
    }
    param_1[1] = param_3[1];
  }
  return;
}

// ===== 0x42afe0  FUN_0042afe0  (50 байт)
undefined4 * __cdecl FUN_0042afe0(undefined4 *param_1,int *param_2,int *param_3,int *param_4)

{
  FUN_0042ad80(param_1,param_2,param_3,param_4);
  return param_1;
}

// ===== 0x42b020  FUN_0042b020  (127 байт)
int * __cdecl FUN_0042b020(int *param_1,int *param_2,int *param_3)

{
  undefined4 *puVar1;
  undefined4 *unaff_FS_OFFSET;
  undefined4 local_10;
  undefined1 *puStack_c;
  undefined1 local_8;
  undefined3 uStack_7;
  
  puStack_c = &LAB_0048a2a9;
  local_10 = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = &local_10;
  uStack_7 = 0;
  for (; param_1 != param_2; param_1 = param_1 + 2) {
    local_8 = 1;
    if (param_3 != (int *)0x0) {
      puVar1 = (undefined4 *)*param_1;
      *param_3 = (int)puVar1;
      if (puVar1 != (undefined4 *)0x0) {
        (**(code **)*puVar1)();
      }
      puVar1 = (undefined4 *)param_1[1];
      local_8 = 2;
      param_3[1] = (int)puVar1;
      if (puVar1 != (undefined4 *)0x0) {
        (**(code **)*puVar1)();
      }
    }
    param_3 = param_3 + 2;
  }
  *unaff_FS_OFFSET = local_10;
  return param_3;
}

// ===== 0x42b08c  FUN_0042b08c  (33 байт)
void Catch_0042b08c(void)

{
  int *piVar1;
  int unaff_EBP;
  int *piVar2;
  
  piVar1 = *(int **)(unaff_EBP + 0x10);
  for (piVar2 = *(int **)(unaff_EBP + -0x14); piVar2 != piVar1; piVar2 = piVar2 + 2) {
    FUN_004200a0(piVar2);
  }
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x42b0c0  FUN_0042b0c0  (129 байт)
void __cdecl FUN_0042b0c0(int *param_1,int param_2,int *param_3)

{
  undefined4 *puVar1;
  undefined4 *unaff_FS_OFFSET;
  undefined4 local_10;
  undefined1 *puStack_c;
  undefined1 local_8;
  undefined3 uStack_7;
  
  puStack_c = &LAB_0048a2d9;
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
      puVar1 = (undefined4 *)param_3[1];
      local_8 = 2;
      param_1[1] = (int)puVar1;
      if (puVar1 != (undefined4 *)0x0) {
        (**(code **)*puVar1)();
      }
    }
    param_1 = param_1 + 2;
  }
  *unaff_FS_OFFSET = local_10;
  return;
}

// ===== 0x42b130  FUN_0042b130  (39 байт)
void Catch_0042b130(void)

{
  int *piVar1;
  int unaff_EBP;
  int *piVar2;
  
  piVar1 = *(int **)(unaff_EBP + 8);
  for (piVar2 = *(int **)(unaff_EBP + -0x14); piVar2 != piVar1; piVar2 = piVar2 + 2) {
    FUN_004200a0(piVar2);
  }
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x42b170  FUN_0042b170  (40 байт)
void FUN_0042b170(int *param_1,int *param_2,int *param_3)

{
  FUN_0042b020(param_1,param_2,param_3);
  return;
}

// ===== 0x42b1a0  FUN_0042b1a0  (39 байт)
int * FUN_0042b1a0(int *param_1,int param_2,int *param_3)

{
  FUN_0042b0c0(param_1,param_2,param_3);
  return param_1 + param_2 * 2;
}

// ===== 0x42b1d0  FUN_0042b1d0  (682 байт)
void __thiscall FUN_0042b1d0(void *this,int *param_1,int *param_2,int *param_3)

{
  uint uVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  undefined4 uVar5;
  int iVar6;
  int local_28 [2];
  int *local_20;
  uint local_1c;
  void *local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048a2f8;
  local_10 = ExceptionList;
  local_14 = &stack0xffffffcc;
  local_18 = this;
  FUN_0042ad20(local_28,param_3);
  iVar2 = *(int *)((int)this + 4);
  iVar6 = 0;
  local_8 = 0;
  if (iVar2 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = *(int *)((int)this + 0xc) - iVar2 >> 3;
  }
  if (param_2 != (int *)0x0) {
    if (iVar2 != 0) {
      iVar6 = *(int *)((int)this + 8) - iVar2 >> 3;
    }
    if ((int *)(0x1fffffffU - iVar6) < param_2) {
      FUN_00421fd0();
    }
    else {
      if (iVar2 == 0) {
        iVar6 = 0;
      }
      else {
        iVar6 = *(int *)((int)this + 8) - iVar2 >> 3;
      }
      if (uVar1 < (uint)(iVar6 + (int)param_2)) {
        if (0x1fffffff - (uVar1 >> 1) < uVar1) {
          local_1c = 0;
        }
        else {
          local_1c = uVar1 + (uVar1 >> 1);
        }
        if (iVar2 == 0) {
          iVar6 = 0;
        }
        else {
          iVar6 = *(int *)((int)this + 8) - iVar2 >> 3;
        }
        if (local_1c < (uint)(iVar6 + (int)param_2)) {
          if (iVar2 == 0) {
            iVar2 = 0;
          }
          else {
            iVar2 = *(int *)((int)this + 8) - iVar2 >> 3;
          }
          local_1c = iVar2 + (int)param_2;
        }
        local_1c = local_1c << 3;
        piVar3 = operator_new(local_1c);
        local_8 = CONCAT31(local_8._1_3_,1);
        param_3 = piVar3;
        local_20 = piVar3;
        piVar4 = FUN_0042b020(*(int **)((int)this + 4),param_1,piVar3);
        param_3 = piVar4;
        FUN_0042b0c0(piVar4,(int)param_2,local_28);
        param_3 = piVar4 + (int)param_2 * 2;
        FUN_0042b020(param_1,*(int **)((int)this + 8),param_3);
        piVar4 = *(int **)((int)this + 4);
        local_8 = 0;
        if (piVar4 == (int *)0x0) {
          iVar2 = 0;
        }
        else {
          iVar2 = *(int *)((int)this + 8) - (int)piVar4 >> 3;
        }
        iVar2 = (int)param_2 + iVar2;
        if (piVar4 != (int *)0x0) {
          FUN_00421fa0(piVar4,*(int **)((int)this + 8));
          _free(*(void **)((int)this + 4));
        }
        *(uint *)((int)this + 0xc) = local_1c + (int)piVar3;
        *(int **)((int)this + 8) = piVar3 + iVar2 * 2;
        *(int **)((int)this + 4) = piVar3;
      }
      else {
        piVar4 = *(int **)((int)this + 8);
        if ((int *)((int)piVar4 - (int)param_1 >> 3) < param_2) {
          param_3 = (int *)((int)param_2 * 8);
          local_20 = (int *)&stack0xffffffc0;
          FUN_0042b170(param_1,piVar4,(int *)((int)param_3 + (int)param_1));
          local_8 = CONCAT31(local_8._1_3_,3);
          FUN_0042b1a0(*(int **)((int)this + 8),
                       (int)param_2 - ((int)*(int **)((int)this + 8) - (int)param_1 >> 3),local_28);
          iVar2 = *(int *)((int)this + 8) + (int)param_3;
          *(int *)((int)this + 8) = iVar2;
          piVar4 = (int *)(iVar2 - (int)param_3);
          local_8 = 0;
        }
        else {
          param_3 = (int *)((int)param_2 * 8);
          param_2 = piVar4 + (int)param_2 * -2;
          uVar5 = FUN_0042b170(param_2,piVar4,piVar4);
          piVar3 = param_2;
          *(undefined4 *)((int)this + 8) = uVar5;
          param_2 = (int *)&stack0xffffffc0;
          FUN_0042afe0(&param_2,param_1,piVar3,piVar4);
          piVar4 = (int *)((int)param_3 + (int)param_1);
        }
        param_2 = (int *)&stack0xffffffc0;
        FUN_0042af80(param_1,piVar4,local_28);
      }
    }
  }
  local_8 = 0xffffffff;
  FUN_004200a0(local_28);
  return;
}

// ===== 0x42b36b  FUN_0042b36b  (34 байт)
void Catch_0042b36b(void)

{
  int *_Memory;
  int unaff_EBP;
  
  _Memory = *(int **)(unaff_EBP + -0x1c);
  FUN_00421fa0(_Memory,*(int **)(unaff_EBP + 0x10));
  _free(_Memory);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x42b40a  FUN_0042b40a  (35 байт)
void Catch_0042b40a(void)

{
  int iVar1;
  int unaff_EBP;
  
  iVar1 = *(int *)(unaff_EBP + 0xc) * 8;
  FUN_00421fa0((int *)(iVar1 + *(int *)(unaff_EBP + 8)),
               (int *)(*(int *)(*(int *)(unaff_EBP + -0x14) + 8) + iVar1));
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x42b4c0  FUN_0042b4c0  (102 байт)
void __thiscall FUN_0042b4c0(void *this,int *param_1)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = *(int *)((int)this + 4);
  if ((iVar1 != 0) &&
     ((uint)(*(int *)((int)this + 8) - iVar1 >> 3) < (uint)(*(int *)((int)this + 0xc) - iVar1 >> 3))
     ) {
    piVar2 = *(int **)((int)this + 8);
    FUN_0042b0c0(piVar2,1,param_1);
    *(int **)((int)this + 8) = piVar2 + 2;
    return;
  }
  FUN_0042b1d0(this,*(int **)((int)this + 8),(int *)0x1,param_1);
  return;
}

// ===== 0x42b530  FUN_0042b530  (139 байт)
void __thiscall FUN_0042b530(void *this,undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  int local_1c [2];
  undefined4 local_14 [2];
  
  piVar1 = (int *)FUN_0042af60(local_14,param_1,param_2);
  local_4._0_1_ = 2;
  FUN_0042ad20(local_1c,piVar1);
  local_4._0_1_ = 3;
  FUN_0042b4c0((void *)((int)this + 4),local_1c);
  FUN_004200a0(local_1c);
  return;
}

// ===== 0x42b5c0  FUN_0042b5c0  (74 байт)
undefined4 __cdecl FUN_0042b5c0(ushort param_1)

{
  if (((((param_1 < 0x61) || (0x7a < param_1)) && ((param_1 < 0x41 || (0x5a < param_1)))) &&
      ((((param_1 < 0x30 || (0x39 < param_1)) && (param_1 != 0x5f)) &&
       ((param_1 != 0x2e && (param_1 != 0x3a)))))) && (param_1 != 0x2d)) {
    return 0;
  }
  return 1;
}

// ===== 0x42b610  FUN_0042b610  (67 байт)
uint __cdecl FUN_0042b610(undefined4 *param_1,ushort *param_2)

{
  ushort *puVar1;
  
  puVar1 = (ushort *)*param_1;
  if ((puVar1 != param_2) && (((&DAT_501b58)[*puVar1] & 0x20) != 0)) {
    puVar1 = puVar1 + 1;
    *param_1 = puVar1;
    while ((puVar1 != param_2 && (((&DAT_501b58)[*puVar1] & 0x20) != 0))) {
      puVar1 = puVar1 + 1;
      *param_1 = puVar1;
    }
    return CONCAT31((int3)((uint)puVar1 >> 8),1);
  }
  return (uint)puVar1 & 0xffffff00;
}

// ===== 0x42b660  FUN_0042b660  (57 байт)
undefined4 __cdecl FUN_0042b660(undefined4 *param_1,ushort *param_2)

{
  ushort *puVar1;
  uint uVar2;
  
  FUN_0042b610(param_1,param_2);
  puVar1 = (ushort *)*param_1;
  if ((puVar1 != param_2) && (*puVar1 == 0x3d)) {
    *param_1 = puVar1 + 1;
    uVar2 = FUN_0042b610(param_1,param_2);
    return CONCAT31((int3)(uVar2 >> 8),1);
  }
  return (uint)puVar1 & 0xffffff00;
}

// ===== 0x42b6a0  FUN_0042b6a0  (163 байт)
bool __cdecl FUN_0042b6a0(undefined4 *param_1,short *param_2)

{
  short sVar1;
  int local_18;
  short *local_14;
  short *local_10;
  
  FUN_00413530(&local_18,param_1);
  while( true ) {
    if (local_14 == local_10) {
      sVar1 = *param_2;
      FUN_00413590(&local_18);
      return sVar1 == 0;
    }
    if (*local_14 != *param_2) break;
    local_14 = local_14 + 1;
    param_2 = param_2 + 1;
  }
  FUN_00413590(&local_18);
  return false;
}

// ===== 0x42b750  FUN_0042b750  (236 байт)
bool __cdecl FUN_0042b750(undefined4 *param_1,undefined4 *param_2)

{
  int local_24;
  short *local_20;
  short *local_1c;
  int local_18;
  int local_14;
  int local_10;
  
  FUN_00413530(&local_18,param_1);
  local_4._0_1_ = 2;
  FUN_00413530(&local_24,param_2);
  if (local_14 != local_10) {
    local_14 = local_14 - (int)local_20;
    do {
      if ((local_20 == local_1c) || (*(short *)(local_14 + (int)local_20) != *local_20)) {
        local_4._0_1_ = 2;
        FUN_00413590(&local_24);
        FUN_00413590(&local_18);
        return false;
      }
      local_20 = local_20 + 1;
    } while (local_14 + (int)local_20 != local_10);
  }
  local_4._0_1_ = 2;
  FUN_00413590(&local_24);
  FUN_00413590(&local_18);
  return local_20 == local_1c;
}

// ===== 0x42b840  FUN_0042b840  (121 байт)
bool __cdecl FUN_0042b840(undefined4 *param_1)

{
  bool bVar1;
  
  bVar1 = FUN_0042b6a0(param_1,L"UTF-8");
  if (!bVar1) {
    bVar1 = FUN_0042b6a0(param_1,L"UTF-16");
    if (!bVar1) {
      return false;
    }
  }
  return true;
}

// ===== 0x42b8c0  FUN_0042b8c0  (196 байт)
undefined4 * __cdecl FUN_0042b8c0(undefined4 *param_1,int *param_2,ushort *param_3)

{
  ushort *puVar1;
  void **ppvVar2;
  ushort *puVar3;
  
  puVar1 = (ushort *)*param_2;
  if ((puVar1 == param_3) || (ppvVar2 = &local_c, ((&DAT_501b58)[*puVar1] & 0x82) == 0)) {
    *param_1 = 0;
    return param_1;
  }
  do {
    if (((&DAT_501b58)[*(ushort *)*param_2] & 0xde) == 0) break;
    puVar3 = (ushort *)*param_2 + 1;
    *param_2 = (int)puVar3;
    ppvVar2 = ExceptionList;
  } while (puVar3 != param_3);
  FUN_00413d70((int *)&param_2,(int)puVar1,*param_2);
  *param_1 = param_2;
  if (param_2 != (int *)0x0) {
    (**(code **)*param_2)();
  }
  if (param_2 != (int *)0x0) {
    (**(code **)(*param_2 + 4))();
  }
  return param_1;
}

// ===== 0x42b990  FUN_0042b990  (92 байт)
void __fastcall FUN_0042b990(int param_1)

{
  undefined1 *local_10;
  
  if (*(char *)(param_1 + 8) == '\0') {
    local_10 = (undefined1 *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_10,&DAT_4eb5a8);
  }
  local_10 = &stack0xffffffec;
  (**(code **)(**(int **)(param_1 + 4) + 8))();
  return;
}

// ===== 0x42b9f0  FUN_0042b9f0  (92 байт)
void __fastcall FUN_0042b9f0(int param_1)

{
  undefined1 *local_10;
  
  if (*(char *)(param_1 + 8) == '\0') {
    local_10 = (undefined1 *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_10,&DAT_4eb5a8);
  }
  local_10 = &stack0xffffffec;
  (**(code **)(**(int **)(param_1 + 4) + 0xc))();
  return;
}

// ===== 0x42ba50  FUN_0042ba50  (92 байт)
void __fastcall FUN_0042ba50(int param_1)

{
  undefined1 *local_10;
  
  if (*(char *)(param_1 + 8) == '\0') {
    local_10 = (undefined1 *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_10,&DAT_4eb5a8);
  }
  local_10 = &stack0xffffffec;
  (**(code **)(**(int **)(param_1 + 4) + 0x24))();
  return;
}

// ===== 0x42bab0  FUN_0042bab0  (323 байт)
undefined4 * __cdecl FUN_0042bab0(undefined4 *param_1,int *param_2,ushort *param_3)

{
  ushort uVar1;
  ushort uVar2;
  int *piVar3;
  undefined4 uVar4;
  ushort *extraout_ECX;
  ushort *puVar5;
  ushort *extraout_ECX_00;
  ushort *extraout_EDX;
  
  piVar3 = param_2;
  puVar5 = (ushort *)*param_2;
  if (puVar5 == param_3) {
    *param_1 = 0;
    return param_1;
  }
  uVar1 = *puVar5;
  if ((uVar1 != 0x22) && (uVar1 != 0x27)) {
    *param_1 = 0;
    return param_1;
  }
  puVar5 = puVar5 + 1;
  *param_2 = (int)puVar5;
  if (puVar5 == param_3) {
LAB_0042bbe0:
    param_3 = (ushort *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&param_3,&DAT_4ea67c);
  }
  uVar2 = *puVar5;
  uVar4 = FUN_0042b5c0(uVar2);
  puVar5 = extraout_ECX;
  if ((char)uVar4 == '\0') {
    if (uVar2 != uVar1) goto LAB_0042bbe0;
    FUN_00413cd0(param_1);
  }
  else {
    do {
      uVar4 = FUN_0042b5c0(*puVar5);
      puVar5 = extraout_ECX_00;
      if ((char)uVar4 == '\0') break;
      puVar5 = extraout_ECX_00 + 1;
      *piVar3 = (int)puVar5;
    } while (puVar5 != extraout_EDX);
    if ((puVar5 == extraout_EDX) || (*puVar5 != uVar1)) {
      param_3 = (ushort *)0x0;
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(&param_3,&DAT_4ea67c);
    }
    FUN_00413d70((int *)&param_2,(int)extraout_ECX,puVar5);
    *piVar3 = *piVar3 + 2;
    FUN_00409860(param_1,(int *)&param_2);
    FUN_0044bb80((int *)&param_2);
  }
  return param_1;
}

// ===== 0x42bc40  FUN_0042bc40  (899 байт)
void FUN_0042bc40(undefined4 *param_1)

{
  ushort *puVar1;
  undefined1 uVar2;
  bool bVar3;
  undefined4 uVar4;
  int *piVar5;
  undefined4 *puVar6;
  ushort *local_30;
  undefined4 *local_2c;
  undefined4 *local_28;
  undefined4 *local_24;
  undefined4 *local_20;
  undefined1 *local_1c;
  int local_18;
  ushort *local_14;
  ushort *local_10;
  
  local_1c = &stack0xffffffc4;
  FUN_00413530(&local_18,param_1);
  puVar1 = local_10;
  local_4._0_1_ = 1;
  local_30 = local_14;
  FUN_0042b610(&local_30,local_10);
  FUN_0042b8c0(&local_20,(int *)&local_30,puVar1);
  local_4._0_1_ = 2;
  uVar2 = (undefined1)local_4;
  local_4._0_1_ = 2;
  if (local_20 != (undefined4 *)0x0) {
    local_1c = &stack0xffffffc0;
    bVar3 = FUN_0042b6a0(local_20,L"version");
    puVar1 = local_10;
    uVar2 = (undefined1)local_4;
    if (bVar3) {
      uVar4 = FUN_0042b660(&local_30,local_10);
      if ((char)uVar4 == '\0') {
        local_28 = (undefined4 *)0x0;
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&local_28,&DAT_4ea67c);
      }
      FUN_0042bab0(&local_24,(int *)&local_30,puVar1);
      local_4._0_1_ = 3;
      if (local_24 == (undefined4 *)0x0) {
        local_28 = (undefined4 *)0x0;
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&local_28,&DAT_4ea67c);
      }
      local_1c = &stack0xffffffc0;
      bVar3 = FUN_0042b6a0(local_24,(short *)&DAT_4dfb88);
      puVar1 = local_10;
      if (!bVar3) {
        local_28 = (undefined4 *)0x0;
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&local_28,&DAT_4eb6b4);
      }
      FUN_0042b610(&local_30,local_10);
      FUN_0042b8c0(&local_2c,(int *)&local_30,puVar1);
      puVar6 = local_2c;
      local_4._0_1_ = 4;
      uVar2 = (undefined1)local_4;
      local_4._0_1_ = 4;
      if (local_2c != (undefined4 *)0x0) {
        local_1c = &stack0xffffffc0;
        bVar3 = FUN_0042b6a0(local_2c,L"encoding");
        puVar1 = local_10;
        if (bVar3) {
          FUN_0042b660(&local_30,local_10);
          FUN_0042bab0(&local_28,(int *)&local_30,puVar1);
          local_4._0_1_ = 5;
          if (local_28 == (undefined4 *)0x0) {
            local_30 = (ushort *)0x0;
                    /* WARNING: Subroutine does not return */
            __CxxThrowException_8(&local_30,&DAT_4ea67c);
          }
          local_1c = &stack0xffffffc4;
          bVar3 = FUN_0042b840(local_28);
          puVar1 = local_10;
          if (!bVar3) {
            local_30 = (ushort *)0x0;
                    /* WARNING: Subroutine does not return */
            __CxxThrowException_8(&local_30,&DAT_4eb6a4);
          }
          FUN_0042b610(&local_30,local_10);
          piVar5 = FUN_0042b8c0(&local_1c,(int *)&local_30,puVar1);
          local_4._0_1_ = 6;
          FUN_0045f670(&local_2c,piVar5);
          local_4._0_1_ = 5;
          FUN_0044bb80((int *)&local_1c);
          local_4._0_1_ = 4;
          FUN_0044bb80((int *)&local_28);
          puVar6 = local_2c;
        }
        uVar2 = (undefined1)local_4;
        if (puVar6 != (undefined4 *)0x0) {
          local_1c = &stack0xffffffc0;
          bVar3 = FUN_0042b6a0(puVar6,L"standalone");
          puVar1 = local_10;
          if (!bVar3) {
            local_1c = (undefined1 *)0x0;
                    /* WARNING: Subroutine does not return */
            __CxxThrowException_8(&local_1c,&DAT_4ea67c);
          }
          FUN_0042b660(&local_30,local_10);
          FUN_0042bab0(&local_28,(int *)&local_30,puVar1);
          local_4._0_1_ = 7;
          local_1c = &stack0xffffffc0;
          bVar3 = FUN_0042b6a0(local_28,(short *)&DAT_4dfb54);
          if (bVar3) {
            local_1c = (undefined1 *)0x0;
                    /* WARNING: Subroutine does not return */
            __CxxThrowException_8(&local_1c,&DAT_4eb694);
          }
          local_1c = &stack0xffffffc0;
          bVar3 = FUN_0042b6a0(local_28,(short *)&DAT_4dfb4c);
          if (!bVar3) {
            local_1c = (undefined1 *)0x0;
                    /* WARNING: Subroutine does not return */
            __CxxThrowException_8(&local_1c,&DAT_4ea67c);
          }
          local_4._0_1_ = 4;
          FUN_0044bb80((int *)&local_28);
          uVar2 = (undefined1)local_4;
        }
      }
      local_4._0_1_ = uVar2;
      FUN_0042b610(&local_30,local_10);
      if (local_30 != local_10) {
        local_1c = (undefined1 *)0x0;
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&local_1c,&DAT_4ea67c);
      }
      local_4._0_1_ = 3;
      FUN_0044bb80((int *)&local_2c);
      local_4._0_1_ = 2;
      FUN_0044bb80((int *)&local_24);
      local_4._0_1_ = 1;
      FUN_0044bb80((int *)&local_20);
      FUN_00413590(&local_18);
      return;
    }
  }
  local_4._0_1_ = uVar2;
  local_1c = (undefined1 *)0x0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_1c,&DAT_4ea67c);
}

// ===== 0x42bfd0  FUN_0042bfd0  (186 байт)
void __thiscall FUN_0042bfd0(void *this,undefined4 *param_1,undefined4 *param_2)

{
  bool bVar1;
  void *unaff_ESI;
  undefined1 *local_10;
  
  local_10 = &stack0xffffffe0;
  bVar1 = FUN_0042b6a0(param_1,(short *)&DAT_4dfba0);
  if (bVar1) {
    local_10 = &stack0xffffffe4;
    FUN_0042bc40(param_2);
    *(undefined1 *)((int)this + 8) = 1;
    return;
  }
  if (*(char *)((int)this + 8) == '\0') {
    local_10 = (undefined1 *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_10,&DAT_4eb5a8);
  }
  local_10 = &stack0xffffffe0;
  (**(code **)(**(int **)((int)this + 4) + 0x20))();
  return;
}

// ===== 0x42c090  FUN_0042c090  (220 байт)
void __thiscall FUN_0042c090(void *this,undefined4 *param_1)

{
  int iVar1;
  int iVar2;
  bool bVar3;
  uint uVar4;
  undefined1 *local_14;
  void *pvStack_10;
  
  if (*(char *)((int)this + 8) == '\0') {
    local_14 = (undefined1 *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_14,&DAT_4eb5a8);
  }
  iVar1 = *(int *)((int)this + 0x1c) + *(int *)((int)this + 0x18) + -1;
  uVar4 = (int)(iVar1 + (iVar1 >> 0x1f & 3U)) >> 2;
  iVar2 = uVar4 * -4;
  if (*(uint *)((int)this + 0x14) <= uVar4) {
    uVar4 = uVar4 - *(uint *)((int)this + 0x14);
  }
  local_14 = &stack0xffffffd4;
  bVar3 = FUN_0042b750(*(undefined4 **)
                        (*(int *)(*(int *)((int)this + 0x10) + uVar4 * 4) + (iVar1 + iVar2) * 4),
                       param_1);
  if (!bVar3) {
    local_14 = (undefined1 *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_14,&DAT_4eb614);
  }
  FUN_00424b00((int)this + 0xc);
  local_14 = &stack0xffffffd8;
  (**(code **)(**(int **)((int)this + 4) + 0x1c))();
  return;
}

// ===== 0x42c170  FUN_0042c170  (88 байт)
undefined4 * __thiscall FUN_0042c170(void *this,undefined4 *param_1)

{
  
  *(undefined ***)this = &PTR_LAB_004dfba8;
  *(undefined4 **)((int)this + 4) = param_1;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  *(undefined1 *)((int)this + 8) = 0;
  *(undefined4 *)((int)this + 0x10) = 0;
  *(undefined4 *)((int)this + 0x14) = 0;
  *(undefined4 *)((int)this + 0x18) = 0;
  *(undefined4 *)((int)this + 0x1c) = 0;
  return this;
}

// ===== 0x42c1d0  FUN_0042c1d0  (122 байт)
void FUN_0042c1d0(void)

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
  pcVar1 = "deque<T> too long";
  do {
    pcVar2 = pcVar1;
    pcVar1 = pcVar2 + 1;
  } while (*pcVar2 != '\0');
  FUN_00404530(local_50,(undefined4 *)"deque<T> too long",(uint)(pcVar2 + -0x4df33c));
  FUN_00403fa0(local_34,local_50);
  local_34[0] = &PTR_FUN_004e5c64;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_34,&DAT_4f7ff4);
}

// ===== 0x42c250  FUN_0042c250  (292 байт)
void __thiscall FUN_0042c250(void *this,uint param_1)

{
  uint uVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  uint uVar6;
  
  uVar6 = param_1;
  if (0xfffffffU - *(int *)((int)this + 8) < param_1) {
    FUN_0042c1d0();
  }
  uVar1 = *(uint *)((int)this + 8);
  uVar2 = uVar1 >> 1;
  if (uVar2 < 8) {
    uVar2 = 8;
  }
  if ((uVar6 < uVar2) && (uVar1 <= 0xfffffff - uVar2)) {
    uVar6 = uVar2;
  }
  uVar2 = *(uint *)((int)this + 0xc) >> 2;
  puVar3 = operator_new((uVar1 + uVar6) * 4);
  puVar4 = (undefined4 *)
           FUN_00424480((undefined4 *)(*(int *)((int)this + 4) + uVar2 * 4),
                        (undefined4 *)(*(int *)((int)this + 4) + *(int *)((int)this + 8) * 4),
                        puVar3 + uVar2);
  puVar5 = *(undefined4 **)((int)this + 4);
  if (uVar6 < uVar2) {
    FUN_00424480(puVar5,puVar5 + uVar6,puVar4);
    param_1 = 0;
    puVar5 = (undefined4 *)
             FUN_00424480((undefined4 *)(*(int *)((int)this + 4) + uVar6 * 4),
                          (undefined4 *)(*(int *)((int)this + 4) + uVar2 * 4),puVar3);
    uVar2 = uVar6;
  }
  else {
    param_1 = 0;
    puVar5 = (undefined4 *)FUN_00424480(puVar5,puVar5 + uVar2,puVar4);
    FUN_004244b0(puVar5,uVar6 - uVar2,&param_1);
    param_1 = 0;
    puVar5 = puVar3;
  }
  FUN_004244b0(puVar5,uVar2,&param_1);
  _free(*(void **)((int)this + 4));
  *(undefined4 **)((int)this + 4) = puVar3;
  *(uint *)((int)this + 8) = *(int *)((int)this + 8) + uVar6;
  return;
}

// ===== 0x42c380  FUN_0042c380  (126 байт)
void __thiscall FUN_0042c380(void *this,int *param_1)

{
  void *pvVar1;
  uint uVar2;
  uint uVar3;
  
  if (((*(int *)((int)this + 0xc) + *(int *)((int)this + 0x10) & 3U) == 0) &&
     (*(uint *)((int)this + 8) <= *(int *)((int)this + 0x10) + 4U >> 2)) {
    FUN_0042c250(this,1);
  }
  uVar2 = *(int *)((int)this + 0xc) + *(int *)((int)this + 0x10);
  uVar3 = uVar2 >> 2;
  if (*(uint *)((int)this + 8) <= uVar3) {
    uVar3 = uVar3 - *(uint *)((int)this + 8);
  }
  if (*(int *)(*(int *)((int)this + 4) + uVar3 * 4) == 0) {
    pvVar1 = operator_new(0x10);
    *(void **)(*(int *)((int)this + 4) + uVar3 * 4) = pvVar1;
  }
  FUN_0040e9a0((int *)(*(int *)(*(int *)((int)this + 4) + uVar3 * 4) + (uVar2 & 3) * 4),param_1);
  *(int *)((int)this + 0x10) = *(int *)((int)this + 0x10) + 1;
  return;
}

// ===== 0x42c400  FUN_0042c400  (165 байт)
void __thiscall FUN_0042c400(void *this,int *param_1)

{
  void *unaff_ESI;
  undefined1 *local_10;
  
  if (*(char *)((int)this + 8) == '\0') {
    local_10 = (undefined1 *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_10,&DAT_4eb5a8);
  }
  local_10 = &stack0xffffffe0;
  (**(code **)(**(int **)((int)this + 4) + 0x18))();
  if (param_1 != (int *)0x0) {
    (**(code **)*param_1)();
  }
  pvStack_c._0_1_ = 2;
  FUN_0042c380((void *)((int)this + 0xc),(int *)&stack0xffffffe8);
  if (param_1 != (int *)0x0) {
    (**(code **)(*param_1 + 4))();
  }
  return;
}

// ===== 0x42c4d0  FUN_0042c4d0  (96 байт)
undefined4 * __thiscall FUN_0042c4d0(void *this,int *param_1)

{
  
  *(undefined ***)this = &PTR_LAB_004dfbd0;
  *(int **)((int)this + 4) = param_1;
  if (param_1 != (int *)0x0) {
    (**(code **)*param_1)();
  }
  if (param_1 != (int *)0x0) {
    (**(code **)(*param_1 + 4))();
  }
  return this;
}

// ===== 0x42c530  FUN_0042c530  (30 байт)
void __fastcall FUN_0042c530(undefined4 *param_1)

{
  *param_1 = &PTR_LAB_004dfbd0;
  if ((int *)param_1[1] != (int *)0x0) {
    (**(code **)(*(int *)param_1[1] + 4))();
  }
  param_1[1] = 0;
  return;
}

// ===== 0x42c550  FUN_0042c550  (30 байт)
undefined4 * __thiscall FUN_0042c550(void *this,byte param_1)

{
  FUN_0042c530(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x42c570  FUN_0042c570  (110 байт)
undefined4 * __thiscall FUN_0042c570(void *this,int *param_1)

{
  int *piVar1;
  
  piVar1 = param_1;
  if (param_1 != (int *)0x0) {
    (**(code **)*param_1)();
  }
  FUN_0042c4d0(this,piVar1);
  *(undefined ***)this = &PTR_LAB_004dfbe4;
  if (param_1 != (int *)0x0) {
    (**(code **)(*param_1 + 4))();
  }
  return this;
}

// ===== 0x42c5e0  FUN_0042c5e0  (124 байт)
undefined4 * __thiscall FUN_0042c5e0(void *this,int *param_1)

{
  int *piVar1;
  
  piVar1 = param_1;
  if (param_1 != (int *)0x0) {
    (**(code **)*param_1)();
  }
  FUN_0042c4d0(this,piVar1);
  *(undefined ***)this = &PTR_LAB_004dfbf8;
  *(undefined4 *)((int)this + 8) = 3;
  *(undefined4 *)((int)this + 0xc) = 0;
  if (param_1 != (int *)0x0) {
    (**(code **)(*param_1 + 4))();
  }
  return this;
}

// ===== 0x42c660  FUN_0042c660  (71 байт)
int * __thiscall FUN_0042c660(void *this,int *param_1,uint param_2)

{
  int iVar1;
  undefined4 *puVar2;
  
  iVar1 = *(int *)((int)this + 4);
  if ((iVar1 != 0) && (param_2 < (uint)(*(int *)((int)this + 8) - iVar1 >> 2))) {
    puVar2 = *(undefined4 **)(iVar1 + param_2 * 4);
    *param_1 = (int)puVar2;
    if (puVar2 != (undefined4 *)0x0) {
      (**(code **)*puVar2)();
    }
    return param_1;
  }
  *param_1 = 0;
  return param_1;
}

// ===== 0x42c6b0  FUN_0042c6b0  (1068 байт)
void __thiscall FUN_0042c6b0(void *this,void *param_1)

{
  uint uVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int *piVar7;
  uint uVar8;
  uint uVar9;
  uint *puVar10;
  int *unaff_retaddr;
  uint *puStack_38;
  int iStack_2c;
  int iStack_28;
  int *piStack_24;
  int *local_20;
  int iStack_1c;
  int iStack_18;
  int iStack_14;
  void *pvStack_10;
  
  FUN_0042c660(param_1,(int *)&local_20,0);
  if (local_20 != (int *)0x0) {
    piVar2 = (int *)(**(code **)(*local_20 + 0xc))();
    puStack_8._0_1_ = 2;
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    piVar2 = (int *)*piVar2;
    puStack_8._0_1_ = 1;
    if (unaff_retaddr != (int *)0x0) {
      (**(code **)(*unaff_retaddr + 4))();
    }
    FUN_00416ab0(&iStack_1c,piVar2);
    puStack_8._0_1_ = 3;
    iVar3 = (**(code **)(*piVar2 + 8))();
    iVar4 = (**(code **)(*piVar2 + 0xc))();
    switch(*(undefined4 *)((int)this + 0xc)) {
    case 1:
      iStack_28 = 0;
      if (0 < iVar3) {
        do {
          iVar6 = iStack_18 + iStack_28 * 4;
          uVar1 = *(uint *)(iVar6 + iStack_14);
          puVar10 = (uint *)(iVar6 + iStack_14);
          uVar8 = uVar1;
          uVar9 = *(uint *)(iStack_18 + iStack_28 * 4);
          puStack_38 = (uint *)((int)puVar10 + iStack_14);
          iStack_2c = iVar4 + -3;
          do {
            uVar5 = uVar1;
            *puVar10 = ((uVar5 & 0xff00ff) * 0xe + (uVar8 & 0xff00ff) + (uVar9 & 0xff00ff) >> 4 &
                       0xff00ff) +
                       ((uVar5 & 0xff00) * 0xe + (uVar8 & 0xff00) + (uVar9 & 0xff00) >> 4 & 0xff00);
            iStack_2c = iStack_2c + -1;
            uVar1 = uVar8;
            puVar10 = puStack_38;
            uVar8 = *(uint *)((int)puStack_38 + iStack_14);
            uVar9 = uVar5;
            puStack_38 = (uint *)((int)puStack_38 + iStack_14);
          } while (iStack_2c != 0);
          iStack_28 = iStack_28 + 1;
        } while (iStack_28 < iVar3);
      }
      break;
    case 2:
      iStack_2c = 0;
      if (0 < iVar3) {
        do {
          iVar6 = iStack_18 + iStack_2c * 4;
          uVar1 = *(uint *)(iVar6 + iStack_14);
          puVar10 = (uint *)(iVar6 + iStack_14);
          uVar8 = uVar1;
          uVar9 = *(uint *)(iStack_18 + iStack_2c * 4);
          puStack_38 = (uint *)((int)puVar10 + iStack_14);
          iStack_28 = iVar4 + -3;
          do {
            uVar5 = uVar1;
            *puVar10 = ((uVar8 & 0xff00ff) + (uVar5 & 0xff00ff) * 6 + (uVar9 & 0xff00ff) >> 3 &
                       0xff00ff) +
                       ((uVar8 & 0xff00) + (uVar5 & 0xff00) * 6 + (uVar9 & 0xff00) >> 3 & 0xff00);
            iStack_28 = iStack_28 + -1;
            uVar1 = uVar8;
            uVar8 = *(uint *)((int)puStack_38 + iStack_14);
            uVar9 = uVar5;
            puVar10 = puStack_38;
            puStack_38 = (uint *)((int)puStack_38 + iStack_14);
          } while (iStack_28 != 0);
          iStack_2c = iStack_2c + 1;
        } while (iStack_2c < iVar3);
      }
      break;
    case 3:
      iStack_28 = 0;
      if (0 < iVar3) {
        do {
          iVar6 = iStack_18 + iStack_28 * 4;
          uVar1 = *(uint *)(iVar6 + iStack_14);
          piVar7 = (int *)(iVar6 + iStack_14);
          uVar8 = *(uint *)(iStack_18 + iStack_28 * 4);
          uVar9 = uVar1;
          iVar6 = iVar4 + -3;
          do {
            uVar5 = uVar1;
            *piVar7 = (((uVar9 & 0xff00ff) + (uVar8 & 0xff00ff)) * 3 + (uVar5 & 0xff00ff) * 10 >> 4
                      & 0xff00ff) +
                      (((uVar9 & 0xff00) + (uVar8 & 0xff00)) * 3 + (uVar5 & 0xff00) * 10 >> 4 &
                      0xff00);
            piVar7 = (int *)((int)piVar7 + iStack_14);
            iVar6 = iVar6 + -1;
            uVar1 = uVar9;
            uVar8 = uVar5;
            uVar9 = *(uint *)((int)piVar7 + iStack_14);
          } while (iVar6 != 0);
          iStack_28 = iStack_28 + 1;
        } while (iStack_28 < iVar3);
      }
      break;
    case 4:
      iStack_2c = 0;
      if (0 < iVar3) {
        do {
          iVar6 = iStack_18 + iStack_2c * 4;
          uVar1 = *(uint *)(iVar6 + iStack_14);
          piVar7 = (int *)(iVar6 + iStack_14);
          uVar8 = uVar1;
          uVar9 = *(uint *)(iStack_18 + iStack_2c * 4);
          iStack_28 = iVar4 + -3;
          do {
            uVar5 = uVar1;
            *piVar7 = ((uVar8 & 0xff00ff) + (uVar5 & 0xff00ff) * 2 + (uVar9 & 0xff00ff) >> 2 &
                      0xff00ff) +
                      ((uVar8 & 0xff00) + (uVar5 & 0xff00) * 2 + (uVar9 & 0xff00) >> 2 & 0xff00);
            piVar7 = (int *)((int)piVar7 + iStack_14);
            iStack_28 = iStack_28 + -1;
            uVar1 = uVar8;
            uVar8 = *(uint *)((int)piVar7 + iStack_14);
            uVar9 = uVar5;
          } while (iStack_28 != 0);
          iStack_2c = iStack_2c + 1;
        } while (iStack_2c < iVar3);
      }
      break;
    default:
      local_20 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(&local_20,&DAT_4f8030);
    }
    puStack_8._0_1_ = 1;
    FUN_00416b20(&iStack_1c);
    (**(code **)(*piVar2 + 4))();
    (**(code **)(*piStack_24 + 4))();
    return;
  }
  param_1 = (void *)0x0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&param_1,&DAT_4e9810);
}

// ===== 0x42cb00  FUN_0042cb00  (124 байт)
undefined4 * __thiscall FUN_0042cb00(void *this,int *param_1)

{
  int *piVar1;
  
  piVar1 = param_1;
  if (param_1 != (int *)0x0) {
    (**(code **)*param_1)();
  }
  FUN_0042c4d0(this,piVar1);
  *(undefined ***)this = &PTR_LAB_004dfc0c;
  *(undefined4 *)((int)this + 8) = 4;
  *(undefined4 *)((int)this + 0xc) = 0;
  if (param_1 != (int *)0x0) {
    (**(code **)(*param_1 + 4))();
  }
  return this;
}

// ===== 0x42cb80  FUN_0042cb80  (972 байт)
void __thiscall FUN_0042cb80(void *this,void *param_1)

{
  int *piVar1;
  int iVar2;
  uint *puVar3;
  int iVar4;
  int *piStack_2c;
  int local_28;
  int iStack_24;
  int *piStack_20;
  int *local_1c;
  int iStack_18;
  int iStack_14;
  void *pvStack_10;
  
  FUN_0042c660(param_1,(int *)&local_1c,0);
  if (local_1c != (int *)0x0) {
    piVar1 = (int *)(**(code **)(*local_1c + 0xc))();
    puStack_8._0_1_ = 2;
    if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar1)();
    }
    piVar1 = (int *)*piVar1;
    puStack_8._0_1_ = 1;
    if (piStack_2c != (int *)0x0) {
      (**(code **)(*piStack_2c + 4))();
    }
    FUN_00416ab0(&local_1c,piVar1);
    puStack_8._0_1_ = 3;
    iVar2 = (**(code **)(*piVar1 + 8))();
    iStack_24 = (**(code **)(*piVar1 + 0xc))();
    iStack_24 = iStack_24 + -3;
    local_28 = iStack_24;
    switch(*(undefined4 *)((int)this + 0xc)) {
    case 1:
      if (0 < iStack_24) {
        local_28 = 0;
        do {
          puVar3 = (uint *)(local_28 + iStack_18);
          iVar4 = iVar2 + -2;
          do {
            puVar3[1] = ((puVar3[1] & 0xff00ff) * 0xe + (*puVar3 & 0xff00ff) +
                         (puVar3[2] & 0xff00ff) >> 4 & 0xff00ff) +
                        ((puVar3[1] & 0xff00) * 0xe + (*puVar3 & 0xff00) + (puVar3[2] & 0xff00) >> 4
                        & 0xff00);
            puVar3 = puVar3 + 1;
            iVar4 = iVar4 + -1;
          } while (iVar4 != 0);
          local_28 = local_28 + iStack_14;
          iStack_24 = iStack_24 + -1;
        } while (iStack_24 != 0);
      }
      break;
    case 2:
      if (0 < iStack_24) {
        iStack_24 = 0;
        do {
          puVar3 = (uint *)(iStack_18 + iStack_24);
          iVar4 = iVar2 + -2;
          do {
            puVar3[1] = ((*puVar3 & 0xff00ff) + (puVar3[1] & 0xff00ff) * 6 + (puVar3[2] & 0xff00ff)
                         >> 3 & 0xff00ff) +
                        ((*puVar3 & 0xff00) + (puVar3[1] & 0xff00) * 6 + (puVar3[2] & 0xff00) >> 3 &
                        0xff00);
            puVar3 = puVar3 + 1;
            iVar4 = iVar4 + -1;
          } while (iVar4 != 0);
          iStack_24 = iStack_24 + iStack_14;
          local_28 = local_28 + -1;
        } while (local_28 != 0);
      }
      break;
    case 3:
      if (0 < iStack_24) {
        iStack_24 = 0;
        do {
          puVar3 = (uint *)(iStack_24 + iStack_18);
          iVar4 = iVar2 + -2;
          do {
            puVar3[1] = (((*puVar3 & 0xff00ff) + (puVar3[2] & 0xff00ff)) * 3 +
                         (puVar3[1] & 0xff00ff) * 10 >> 4 & 0xff00ff) +
                        (((*puVar3 & 0xff00) + (puVar3[2] & 0xff00)) * 3 + (puVar3[1] & 0xff00) * 10
                         >> 4 & 0xff00);
            puVar3 = puVar3 + 1;
            iVar4 = iVar4 + -1;
          } while (iVar4 != 0);
          iStack_24 = iStack_24 + iStack_14;
          local_28 = local_28 + -1;
        } while (local_28 != 0);
      }
      break;
    case 4:
      if (0 < iStack_24) {
        iStack_24 = 0;
        do {
          puVar3 = (uint *)(iStack_24 + iStack_18);
          iVar4 = iVar2 + -2;
          do {
            puVar3[1] = ((*puVar3 & 0xff00ff) + (puVar3[1] & 0xff00ff) * 2 + (puVar3[2] & 0xff00ff)
                         >> 2 & 0xff00ff) +
                        ((*puVar3 & 0xff00) + (puVar3[1] & 0xff00) * 2 + (puVar3[2] & 0xff00) >> 2 &
                        0xff00);
            puVar3 = puVar3 + 1;
            iVar4 = iVar4 + -1;
          } while (iVar4 != 0);
          iStack_24 = iStack_24 + iStack_14;
          local_28 = local_28 + -1;
        } while (local_28 != 0);
      }
    }
    puStack_8._0_1_ = 4;
    (**(code **)(*local_1c + 0x1c))();
    puStack_8._0_1_ = 1;
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
    local_1c = (int *)0x0;
    (**(code **)(*piVar1 + 4))();
    (**(code **)(*piStack_20 + 4))();
    return;
  }
  param_1 = (void *)0x0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&param_1,&DAT_4e9810);
}

// ===== 0x42cf70  FUN_0042cf70  (108 байт)
void __cdecl
FUN_0042cf70(undefined4 *param_1,int param_2,int param_3,undefined4 param_4,undefined8 *param_5)

{
  undefined4 uVar1;
  ushort uVar2;
  uint uVar3;
  uint5 uVar6;
  undefined8 uVar4;
  int iVar7;
  ulonglong uVar5;
  ushort uVar8;
  ushort uVar10;
  ushort uVar11;
  undefined8 uVar9;
  ushort uVar12;
  
  uVar9 = 0;
  uVar2 = (ushort)(((uint7)(byte)((uint)param_4 >> 0x18) << 0x30) >> 0x28);
  do {
    uVar1 = *param_1;
    uVar3 = (uint)(CONCAT34((int3)(CONCAT25((short)(((uint7)(byte)((uint)uVar1 >> 0x18) << 0x30) >>
                                                   0x28),CONCAT14((char)((uint)uVar1 >> 0x10),uVar1)
                                           ) >> 0x20),uVar1) >> 0x18);
    uVar6 = (uint5)uVar3 & 0xffffffff00;
    uVar8 = (ushort)uVar1;
    uVar5 = (ulonglong)CONCAT43(uVar3,CONCAT12((char)((uint)uVar1 >> 8),uVar8)) & 0xffffffff00ffffff
    ;
    uVar4 = CONCAT26((short)(uVar6 >> 0x18) - (uVar2 >> 8),
                     CONCAT24((short)(uVar6 >> 8) -
                              (short)(CONCAT25(uVar2,CONCAT14((char)((uint)param_4 >> 0x10),param_4)
                                              ) >> 0x20),
                              CONCAT22((short)(uVar5 >> 0x10) - (ushort)(byte)((uint)param_4 >> 8),
                                       (uVar8 & 0xff) - (ushort)(byte)param_4)));
    uVar4 = pmaddwd(uVar4,uVar4);
    iVar7 = -(uint)(param_3 < (int)((ulonglong)uVar4 >> 0x20) + (int)uVar4);
    uVar5 = ~CONCAT44(iVar7,iVar7) & CONCAT62((int6)(uVar5 >> 0x10),uVar8) & 0xffffffffffff00ff;
    uVar8 = (short)uVar9 + (short)uVar5;
    uVar10 = (short)((ulonglong)uVar9 >> 0x10) + (short)(uVar5 >> 0x10);
    uVar11 = (short)((ulonglong)uVar9 >> 0x20) + (short)(uVar5 >> 0x20);
    uVar12 = (short)((ulonglong)uVar9 >> 0x30) + (short)(uVar5 >> 0x30);
    uVar9 = CONCAT26(uVar12,CONCAT24(uVar11,CONCAT22(uVar10,uVar8)));
    param_1 = param_1 + 1;
    param_2 = param_2 + 1;
  } while (param_2 != 0);
  *param_5 = CONCAT44((uint)uVar10 + (int)((ulonglong)*param_5 >> 0x20),(uint)uVar8 + (int)*param_5)
  ;
  param_5[1] = CONCAT44((uint)uVar12 + (int)((ulonglong)param_5[1] >> 0x20),
                        (uint)uVar11 + (int)param_5[1]);
  return;
}

// ===== 0x42cfe0  FUN_0042cfe0  (128 байт)
undefined4 * __thiscall FUN_0042cfe0(void *this,int *param_1)

{
  int *piVar1;
  
  piVar1 = param_1;
  if (param_1 != (int *)0x0) {
    (**(code **)*param_1)();
  }
  FUN_0042c4d0(this,piVar1);
  *(undefined ***)this = &PTR_LAB_004dfc20;
  *(undefined4 *)((int)this + 8) = 2;
  *(undefined4 *)((int)this + 0xc) = 3;
  *(undefined4 *)((int)this + 0x10) = 3;
  if (param_1 != (int *)0x0) {
    (**(code **)(*param_1 + 4))();
  }
  return this;
}

// ===== 0x42d060  FUN_0042d060  (867 байт)
void FUN_0042d060(void *param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  int extraout_ECX;
  uint uVar8;
  int iVar9;
  int *piVar10;
  int unaff_EBP;
  undefined4 *puVar11;
  undefined4 *puVar12;
  undefined4 *puVar13;
  undefined1 **ppuVar14;
  undefined4 *puStack_74;
  int iStack_70;
  int *piStack_68;
  int *piStack_60;
  int iStack_50;
  int *piStack_4c;
  int *piStack_48;
  int *piStack_44;
  int local_40;
  int *local_3c;
  int *piStack_38;
  undefined1 *puStack_34;
  int *piStack_30;
  undefined4 *puStack_2c;
  int iStack_28;
  int *piStack_24;
  undefined4 *puStack_20;
  void *pvStack_14;
  
  FUN_0042c660(param_1,(int *)&local_3c,0);
  piVar2 = (int *)(**(code **)(*local_3c + 0xc))();
  puStack_8._0_1_ = 2;
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  piVar2 = (int *)*piVar2;
  puStack_8._0_1_ = 1;
  if (piStack_44 != (int *)0x0) {
    (**(code **)(*piStack_44 + 4))();
  }
  puStack_34 = &stack0xffffff74;
  FUN_00416ab0(&puStack_2c,piVar2);
  puStack_8._0_1_ = 3;
  iVar3 = (**(code **)(*piVar2 + 8))();
  (**(code **)(*piVar2 + 0xc))();
  iVar6 = (piStack_60[4] + 2) / 3;
  local_3c = (int *)(iVar6 * iVar6);
  piVar10 = (int *)(piStack_60[3] / 2);
  piStack_44 = (int *)0x0;
  piStack_38 = piVar10;
  (**(code **)(*piVar2 + 0x14))();
  ppuVar14 = &puStack_34;
  piVar4 = (int *)(**(code **)(*piVar2 + 0x10))();
  piVar4 = FUN_00416e60(&piStack_4c,piVar4,ppuVar14);
  pvStack_c._0_1_ = 5;
  if ((undefined4 *)*piVar4 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar4)();
  }
  piVar4 = (int *)*piVar4;
  piStack_48 = piVar4;
  if (piStack_4c != (int *)0x0) {
    (**(code **)(*piStack_4c + 4))();
  }
  piStack_38 = (int *)&stack0xffffff70;
  FUN_00416ab0(&piStack_24,piVar4);
  puStack_74 = puStack_2c;
  if (0 < (int)piStack_68) {
    iStack_70 = -(int)piVar10;
    piStack_4c = piStack_68;
    puVar11 = puStack_20;
    do {
      piVar4 = piVar10;
      if (0 < iVar3) {
        iVar6 = -(int)piVar10;
        piVar5 = (int *)((int)puStack_74 - (int)puVar11);
        puVar12 = puVar11;
        iStack_50 = iVar3;
        piStack_38 = piVar5;
        do {
          iVar1 = local_40;
          iVar3 = *(int *)((int)piVar5 + (int)puVar12);
          if (iVar3 != 0) {
            iVar7 = iVar6;
            if (iVar6 < 0) {
              iVar7 = 0;
            }
            piVar2 = piVar10;
            if (unaff_EBP <= (int)piVar10) {
              piVar2 = (int *)(unaff_EBP + -1);
            }
            iVar9 = iStack_70;
            if (iStack_70 < 0) {
              iVar9 = 0;
            }
            puVar13 = puStack_2c + iVar9 * unaff_EBP + iVar7;
            iVar7 = (iVar7 - (int)piVar2) + -1;
            do {
              iVar9 = FUN_0042cf70(puVar13,iVar7,iVar1,iVar3,(undefined8 *)&piStack_24);
              puVar13 = puVar13 + unaff_EBP;
              iVar7 = extraout_ECX;
            } while (iVar9 != 1);
            *puVar12 = 0;
            piVar5 = piStack_38;
            piVar4 = local_3c;
            piVar2 = piStack_60;
          }
          iVar6 = iVar6 + 1;
          piVar10 = (int *)((int)piVar10 + 1);
          puVar12 = puVar12 + 1;
          iStack_50 = iStack_50 + -1;
          iVar3 = unaff_EBP;
        } while (iStack_50 != 0);
      }
      puStack_74 = puStack_74 + iVar3;
      puVar11 = puVar11 + iVar3;
      iStack_70 = iStack_70 + 1;
      piStack_4c = (int *)((int)piStack_4c + -1);
      piVar10 = piVar4;
    } while (piStack_4c != (int *)0x0);
    piStack_4c = (int *)0x0;
  }
  for (uVar8 = (uint)(iStack_28 * (int)piStack_68) >> 2; uVar8 != 0; uVar8 = uVar8 - 1) {
    *puStack_2c = *puStack_20;
    puStack_20 = puStack_20 + 1;
    puStack_2c = puStack_2c + 1;
  }
  for (uVar8 = iStack_28 * (int)piStack_68 & 3; uVar8 != 0; uVar8 = uVar8 - 1) {
    *(undefined1 *)puStack_2c = *(undefined1 *)puStack_20;
    puStack_20 = (undefined4 *)((int)puStack_20 + 1);
    puStack_2c = (undefined4 *)((int)puStack_2c + 1);
  }
  pvStack_c._0_1_ = 6;
  (**(code **)(*piStack_24 + 0x1c))();
  pvStack_c._0_1_ = 4;
  if (piStack_24 != (int *)0x0) {
    (**(code **)(*piStack_24 + 4))();
  }
  piStack_24 = (int *)0x0;
  pvStack_c._0_1_ = 3;
  if (piStack_48 != (int *)0x0) {
    (**(code **)(*piStack_48 + 4))();
  }
  pvStack_c._0_1_ = 7;
  (**(code **)(*piStack_30 + 0x1c))();
  pvStack_c._0_1_ = 1;
  if (piStack_30 != (int *)0x0) {
    (**(code **)(*piStack_30 + 4))();
  }
  piStack_30 = (int *)0x0;
  (**(code **)(*piVar2 + 4))();
  (**(code **)(*piStack_44 + 4))();
  return;
}

// ===== 0x42d3d0  FUN_0042d3d0  (418 байт)
void FUN_0042d3d0(void *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int *piVar4;
  uint uVar5;
  int iVar6;
  int *piVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  int *piVar10;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  undefined1 local_50 [4];
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  undefined4 *local_30;
  undefined4 *local_2c;
  uint local_28;
  uint local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  piVar7 = (int *)&stack0xfffffffc;
  puStack_c = &LAB_0048a618;
  local_10 = ExceptionList;
  local_30 = (undefined4 *)&stack0xffffff80;
  local_8 = 0;
  FUN_00416ab0(local_50,param_2);
  local_30 = (undefined4 *)&stack0xffffff80;
  local_8._0_1_ = 1;
  FUN_00416ab0(&local_44,*(undefined4 **)(local_14 + 8));
  local_8._0_1_ = 2;
  piVar4 = (int *)FUN_00423d20(*(int *)(local_14 + 4));
  (**(code **)(**(int **)(local_14 + 8) + 0x10))();
  local_70 = *piVar4;
  local_6c = piVar4[1];
  local_68 = local_70 + local_38;
  local_64 = local_6c + local_34;
  piVar10 = &local_70;
  FUN_00419a00(param_1,&local_60,piVar10);
  uVar5 = local_58 - local_60;
  local_18 = local_54 - local_5c;
  if ((local_54 - local_5c == 0) || (uVar5 == 0)) {
    local_8._0_1_ = 1;
    FUN_00416b20(&local_44);
    local_8._0_1_ = 0;
  }
  else {
    local_1c = local_48 + uVar5 * -4;
    local_20 = local_3c + uVar5 * -4;
    puVar9 = (undefined4 *)(local_4c + local_48 * local_5c + local_60 * 4);
    local_2c = puVar9;
    puVar8 = (undefined4 *)(local_40 + local_3c * (local_5c - piVar4[1]) + (local_60 - *piVar4) * 4)
    ;
    local_30 = puVar8;
    local_24 = uVar5 & 3;
    local_28 = uVar5 >> 2;
    piVar4 = (int *)&stack0xfffffffc;
    do {
      piVar7 = piVar10;
      for (iVar6 = piVar4[-9]; iVar6 != 0; iVar6 = iVar6 + -1) {
        uVar1 = puVar8[1];
        uVar2 = puVar8[2];
        uVar3 = puVar8[3];
        *puVar9 = *puVar8;
        puVar9[1] = uVar1;
        puVar9[2] = uVar2;
        puVar9[3] = uVar3;
        puVar8 = puVar8 + 4;
        puVar9 = puVar9 + 4;
        piVar7 = piVar4;
      }
      for (iVar6 = piVar7[-8]; iVar6 != 0; iVar6 = iVar6 + -1) {
        *puVar9 = *puVar8;
        puVar8 = puVar8 + 1;
        puVar9 = puVar9 + 1;
      }
      puVar8 = (undefined4 *)((int)puVar8 + piVar7[-7]);
      puVar9 = (undefined4 *)((int)puVar9 + piVar7[-6]);
      iVar6 = piVar7[-5];
      piVar10 = piVar7;
      piVar7[-5] = iVar6 + -1;
      piVar4 = piVar7;
    } while (iVar6 + -1 != 0);
    *(undefined1 *)(piVar7 + -1) = 1;
    FUN_00416b20(piVar7 + -0x10);
    *(undefined1 *)(piVar7 + -1) = 0;
  }
  FUN_00416b20(piVar7 + -0x13);
  return;
}

// ===== 0x42d580  FUN_0042d580  (53 байт)
void FUN_0042d580(void)

{
  undefined4 local_10;
  
  local_10 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_4f8030);
}

// ===== 0x42d5c0  FUN_0042d5c0  (141 байт)
void __fastcall FUN_0042d5c0(int *param_1)

{
  int iVar1;
  int *piVar2;
  int *piStack_10;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  piStack_10 = param_1;
  iVar1 = (**(code **)(*(int *)param_1[2] + 0x14))();
  if (iVar1 != 3) {
    piStack_10 = (int *)&stack0xffffffe0;
    piVar2 = FUN_00418f60((int *)&piStack_10,(int *)param_1[2],3);
    uStack_4 = 0;
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    if ((int *)param_1[2] != (int *)0x0) {
      (**(code **)(*(int *)param_1[2] + 4))();
    }
    param_1[2] = *piVar2;
    uStack_4 = 0xffffffff;
    if (piStack_10 != (int *)0x0) {
      (**(code **)(*piStack_10 + 4))();
    }
  }
  return;
}

// ===== 0x42d650  FUN_0042d650  (79 байт)
undefined4 * __thiscall FUN_0042d650(void *this,undefined4 *param_1)

{
  
  FUN_0042d6c0(this,param_1);
  *(undefined ***)this = &PTR_LAB_004dfc34;
  return this;
}

// ===== 0x42d6a0  FUN_0042d6a0  (30 байт)
undefined4 * __thiscall FUN_0042d6a0(void *this,byte param_1)

{
  thunk_FUN_004244e0(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x42d6c0  FUN_0042d6c0  (96 байт)
undefined4 * __thiscall FUN_0042d6c0(void *this,undefined4 *param_1)

{
  
  *(undefined ***)this = &PTR_LAB_004ded84;
  *(undefined4 **)((int)this + 4) = param_1;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  *(undefined ***)this = &PTR_LAB_004dfc5c;
  *(undefined4 *)((int)this + 8) = 0;
  return this;
}

// ===== 0x42d7b0  FUN_0042d7b0  (34 байт)
int * __thiscall FUN_0042d7b0(void *this,int *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = *(undefined4 **)((int)this + 8);
  *param_1 = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x42d7e0  FUN_0042d7e0  (30 байт)
undefined4 * __thiscall FUN_0042d7e0(void *this,byte param_1)

{
  FUN_004244e0(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x42d800  FUN_0042d800  (512 байт)
void __fastcall FUN_0042d800(int *param_1)

{
  int *this;
  int iVar1;
  undefined4 uVar2;
  undefined4 local_44 [4];
  undefined4 local_34 [2];
  int *local_2c;
  int *local_28;
  int *local_24;
  int *local_20;
  int *local_1c;
  int *local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048a718;
  local_10 = ExceptionList;
  local_14 = &stack0xffffffb0;
  FUN_00422c40(param_1[1] != 0,"Object not initialized.");
  (**(code **)(*(int *)param_1[1] + 0x28))();
  local_8 = 0;
  if (local_18 != (int *)0x0) {
    iVar1 = (**(code **)(*local_18 + 8))();
    this = local_18;
    if (iVar1 == 0) {
      local_8 = 0xffffffff;
      if (local_18 != (int *)0x0) {
        (**(code **)(*local_18 + 4))();
      }
    }
    else {
      if (iVar1 == 1) {
        local_8._0_1_ = 10;
        local_2c = local_18;
        if (local_18 != (int *)0x0) {
          (**(code **)*local_18)();
        }
        local_8._0_1_ = 0xb;
        local_28 = this;
        if (this != (int *)0x0) {
          (**(code **)*this)();
        }
        local_8._0_1_ = 0xd;
        if (this != (int *)0x0) {
          (**(code **)(*this + 4))();
        }
        FUN_004241a0(param_1[1]);
        local_2c = (int *)&stack0xffffffa8;
        local_8._0_1_ = 0xe;
        FUN_004199e0(this,local_44);
        (**(code **)(*param_1 + 0x1c))();
        local_8._0_1_ = 0xd;
        if (local_24 != (int *)0x0) {
          (**(code **)(*local_24 + 4))();
        }
        local_24 = (int *)0x0;
        local_8 = CONCAT31(local_8._1_3_,10);
        if (this != (int *)0x0) {
          (**(code **)(*this + 4))();
        }
      }
      else if (iVar1 == 2) {
        local_8._0_1_ = 1;
        local_28 = local_18;
        if (local_18 != (int *)0x0) {
          (**(code **)*local_18)();
        }
        local_8._0_1_ = 2;
        local_2c = this;
        if (this != (int *)0x0) {
          (**(code **)*this)();
        }
        local_8._0_1_ = 4;
        if (this != (int *)0x0) {
          (**(code **)(*this + 4))();
        }
        FUN_004241a0(param_1[1]);
        local_28 = (int *)&stack0xffffffa8;
        local_8._0_1_ = 6;
        FUN_00419ac0(this,(int *)&local_1c);
        local_28 = (int *)&stack0xffffffa4;
        local_8._0_1_ = 8;
        uVar2 = FUN_0041ae20(this,local_34);
        (**(code **)(*param_1 + 0x20))(uVar2);
        local_8._0_1_ = 5;
        if (local_1c != (int *)0x0) {
          (**(code **)(*local_1c + 4))();
        }
        local_1c = (int *)0x0;
        local_8._0_1_ = 4;
        if (local_20 != (int *)0x0) {
          (**(code **)(*local_20 + 4))();
        }
        local_20 = (int *)0x0;
        local_8 = CONCAT31(local_8._1_3_,1);
        if (this != (int *)0x0) {
          (**(code **)(*this + 4))();
        }
      }
      local_8 = 0xffffffff;
      if (local_18 != (int *)0x0) {
        (**(code **)(*local_18 + 4))();
        return;
      }
    }
  }
  return;
}

// ===== 0x42d94c  FUN_0042d94c  (6 байт)
undefined4 Catch_0042d94c(void)

{
  return 0x42d924;
}

// ===== 0x42d9e4  FUN_0042d9e4  (6 байт)
undefined4 Catch_0042d9e4(void)

{
  return 0x42d924;
}

// ===== 0x42da10  FUN_0042da10  (445 байт)
void FUN_0042da10(void *param_1,undefined4 *param_2)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  int *piVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  undefined8 *puVar13;
  undefined8 *puVar14;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  undefined8 *local_30;
  undefined8 *local_2c;
  int local_28;
  uint local_24;
  uint local_20;
  int local_1c;
  int local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0048a748;
  local_10 = ExceptionList;
  local_30 = (undefined8 *)&stack0xffffff80;
  local_8 = 0;
  FUN_00416ab0(&local_50,param_2);
  local_30 = (undefined8 *)&stack0xffffff80;
  local_8._0_1_ = 1;
  FUN_00416ab0(&local_44,*(undefined4 **)(local_14 + 8));
  local_8._0_1_ = 2;
  piVar8 = (int *)FUN_00423d20(*(int *)(local_14 + 4));
  (**(code **)(**(int **)(local_14 + 8) + 0x10))();
  local_70 = *piVar8;
  local_6c = piVar8[1];
  local_68 = local_70 + local_38;
  local_64 = local_6c + local_34;
  FUN_00419a00(param_1,&local_60,&local_70);
  uVar9 = local_58 - local_60;
  local_18 = local_48 + uVar9 * -4;
  local_1c = local_3c + uVar9 * -4;
  local_2c = (undefined8 *)(local_4c + local_48 * local_5c + local_60 * 4);
  local_30 = (undefined8 *)(local_40 + local_3c * (local_5c - piVar8[1]) + (local_60 - *piVar8) * 4)
  ;
  local_20 = (uVar9 & 0xf) << 2;
  local_24 = uVar9 >> 4;
  local_28 = local_54 - local_5c;
  puVar14 = local_2c;
  puVar13 = local_30;
  for (iVar11 = local_28; uVar12 = local_24, iVar11 != 0; iVar11 = iVar11 + -1) {
    for (; uVar12 != 0; uVar12 = uVar12 - 1) {
      uVar1 = puVar13[1];
      uVar2 = puVar13[2];
      uVar3 = puVar13[3];
      uVar4 = puVar13[4];
      uVar5 = puVar13[5];
      uVar6 = puVar13[6];
      uVar7 = puVar13[7];
      *puVar14 = *puVar13;
      puVar14[1] = uVar1;
      puVar14[2] = uVar2;
      puVar14[3] = uVar3;
      puVar14[4] = uVar4;
      puVar14[5] = uVar5;
      puVar14[6] = uVar6;
      puVar14[7] = uVar7;
      puVar13 = puVar13 + 8;
      puVar14 = puVar14 + 8;
    }
    uVar10 = local_20 & 7;
    for (uVar12 = (uVar9 & 0xf) >> 1; uVar12 != 0; uVar12 = uVar12 - 1) {
      *puVar14 = *puVar13;
      puVar13 = puVar13 + 1;
      puVar14 = puVar14 + 1;
    }
    for (; uVar10 != 0; uVar10 = uVar10 - 1) {
      *(undefined1 *)puVar14 = *(undefined1 *)puVar13;
      puVar13 = (undefined8 *)((int)puVar13 + 1);
      puVar14 = (undefined8 *)((int)puVar14 + 1);
    }
    puVar13 = (undefined8 *)((int)puVar13 + local_1c);
    puVar14 = (undefined8 *)((int)puVar14 + local_18);
  }
  local_8._0_1_ = 1;
  FUN_00416b20(&local_44);
  local_8 = (uint)local_8._1_3_ << 8;
  FUN_00416b20(&local_50);
  return;
}

// ===== 0x42dbd0  FUN_0042dbd0  (53 байт)
void FUN_0042dbd0(void)

{
  undefined4 local_10;
  
  local_10 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_4f8030);
}

// ===== 0x42dc10  FUN_0042dc10  (141 байт)
void __fastcall FUN_0042dc10(int *param_1)

{
  int iVar1;
  int *piVar2;
  int *piStack_10;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  piStack_10 = param_1;
  iVar1 = (**(code **)(*(int *)param_1[2] + 0x14))();
  if (iVar1 != 3) {
    piStack_10 = (int *)&stack0xffffffe0;
    piVar2 = FUN_00418f60((int *)&piStack_10,(int *)param_1[2],3);
    uStack_4 = 0;
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    if ((int *)param_1[2] != (int *)0x0) {
      (**(code **)(*(int *)param_1[2] + 4))();
    }
    param_1[2] = *piVar2;
    uStack_4 = 0xffffffff;
    if (piStack_10 != (int *)0x0) {
      (**(code **)(*piStack_10 + 4))();
    }
  }
  return;
}

// ===== 0x42dca0  FUN_0042dca0  (79 байт)
undefined4 * __thiscall FUN_0042dca0(void *this,undefined4 *param_1)

{
  
  FUN_0042d6c0(this,param_1);
  *(undefined ***)this = &PTR_LAB_004dfc9c;
  return this;
}

// ===== 0x42dcf0  FUN_0042dcf0  (525 байт)
void __thiscall FUN_0042dcf0(void *this,undefined4 param_1,undefined4 *param_2)

{
  int *piVar1;
  undefined4 uVar2;
  uint uVar3;
  uint *puVar4;
  int iVar5;
  int iVar6;
  uint *puVar7;
  int iVar8;
  void *unaff_retaddr;
  int iStack_58;
  int local_4c;
  int *piStack_48;
  int local_44;
  int iStack_40;
  int *piStack_3c;
  int local_38;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  int iStack_1c;
  undefined1 *puStack_18;
  int iStack_14;
  void *pvStack_10;
  
  FUN_00416ab0(&local_38,param_2);
  local_4._0_1_ = 1;
  FUN_00416ab0(&local_44,*(undefined4 **)((int)this + 8));
  piVar1 = (int *)FUN_00423d20(*(int *)((int)this + 4));
  (**(code **)(**(int **)((int)this + 8) + 0x10))();
  iStack_20 = *piVar1;
  iStack_1c = piVar1[1];
  puStack_18 = &stack0xffffff94 + iStack_20;
  iStack_14 = iStack_1c + local_4c;
  FUN_00419a00(unaff_retaddr,&iStack_30,&iStack_20);
  iVar6 = iStack_34 * iStack_2c;
  iVar5 = iStack_30 - *piVar1;
  iVar8 = iStack_2c - piVar1[1];
  uVar2 = (**(code **)(*piStack_3c + 0x14))();
  uVar3 = FUN_00416740(uVar2);
  puVar4 = (uint *)(uVar3 * iStack_30 + iVar6 + local_38);
  iVar8 = iStack_40 * iVar8;
  uVar2 = (**(code **)(*piStack_48 + 0x14))();
  uVar3 = FUN_00416740(uVar2);
  iVar5 = uVar3 * iVar5 + iVar8 + local_44;
  if (iStack_2c != iStack_24) {
    iStack_58 = iStack_24 - iStack_2c;
    do {
      if (iStack_30 != iStack_28) {
        iVar6 = iStack_28 - iStack_30;
        puVar7 = puVar4;
        do {
          uVar3 = *(uint *)((iVar5 - (int)puVar4) + (int)puVar7);
          iVar8 = 0x100 - (uVar3 >> 0x18);
          *puVar7 = ((iVar8 * (*puVar7 & 0xff00) & 0xff0000) +
                     (iVar8 * (*puVar7 & 0xff00ff) & 0xff00ff00) >> 8) + uVar3;
          puVar7 = puVar7 + 1;
          iVar6 = iVar6 + -1;
        } while (iVar6 != 0);
      }
      iVar5 = iVar5 + iStack_40;
      puVar4 = (uint *)((int)puVar4 + iStack_34);
      iStack_58 = iStack_58 + -1;
    } while (iStack_58 != 0);
  }
  puStack_8._0_1_ = 3;
  (**(code **)(*piStack_48 + 0x1c))();
  puStack_8._0_1_ = 1;
  if (piStack_48 != (int *)0x0) {
    (**(code **)(*piStack_48 + 4))();
  }
  puStack_8._0_1_ = 4;
  (**(code **)(*piStack_3c + 0x1c))();
  if (piStack_3c != (int *)0x0) {
    (**(code **)(*piStack_3c + 4))();
  }
  return;
}

// ===== 0x42df00  FUN_0042df00  (53 байт)
void FUN_0042df00(void)

{
  undefined4 local_10;
  
  local_10 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_4f8030);
}

// ===== 0x42df40  FUN_0042df40  (128 байт)
void __fastcall FUN_0042df40(int param_1)

{
  int *piVar1;
  int *local_10;
  
  local_10 = (int *)&stack0xffffffe0;
  piVar1 = FUN_00418f60((int *)&local_10,*(int **)(param_1 + 8),1);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if (*(int **)(param_1 + 8) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 8) + 4))();
  }
  *(int *)(param_1 + 8) = *piVar1;
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  return;
}

// ===== 0x42dfc0  FUN_0042dfc0  (79 байт)
undefined4 * __thiscall FUN_0042dfc0(void *this,undefined4 *param_1)

{
  
  FUN_0042d6c0(this,param_1);
  *(undefined ***)this = &PTR_LAB_004dfcc4;
  return this;
}

// ===== 0x42e010  FUN_0042e010  (532 байт)
void FUN_0042e010(void *param_1,undefined4 *param_2)

{
  undefined8 uVar1;
  uint uVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  ushort uVar9;
  ushort uVar10;
  uint uVar11;
  int *piVar12;
  int iVar13;
  int iVar14;
  uint *puVar15;
  uint *puVar16;
  byte bVar17;
  undefined8 uVar18;
  undefined8 uVar19;
  short sVar20;
  short sVar21;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  uint *local_30;
  uint *local_2c;
  int local_28;
  uint local_24;
  uint local_20;
  int local_1c;
  int local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0048a878;
  local_10 = ExceptionList;
  local_30 = (uint *)&stack0xffffff80;
  local_8 = 0;
  FUN_00416ab0(&local_50,param_2);
  local_30 = (uint *)&stack0xffffff80;
  local_8._0_1_ = 1;
  FUN_00416ab0(&local_44,*(undefined4 **)(local_14 + 8));
  local_8._0_1_ = 2;
  piVar12 = (int *)FUN_00423d20(*(int *)(local_14 + 4));
  (**(code **)(**(int **)(local_14 + 8) + 0x10))();
  local_70 = *piVar12;
  local_6c = piVar12[1];
  local_68 = local_70 + local_38;
  local_64 = local_6c + local_34;
  FUN_00419a00(param_1,&local_60,&local_70);
  local_20 = local_58 - local_60;
  local_18 = local_48 + local_20 * -4;
  local_1c = local_3c + local_20 * -4;
  local_2c = (uint *)(local_4c + local_48 * local_5c + local_60 * 4);
  local_30 = (uint *)(local_40 + local_3c * (local_5c - piVar12[1]) + (local_60 - *piVar12) * 4);
  local_24 = local_20 & 1;
  local_20 = local_20 >> 1;
  local_28 = local_54 - local_5c;
  puVar16 = local_2c;
  puVar15 = local_30;
  for (iVar13 = local_28; iVar13 != 0; iVar13 = iVar13 + -1) {
    uVar11 = local_20;
    if (local_24 != 0) {
      uVar2 = *puVar15;
      if (uVar2 != 0) {
        iVar14 = (~uVar2 >> 0x18) + 1;
        *puVar16 = (((*puVar16 & 0xff00) * iVar14 & 0xff0000) +
                    ((*puVar16 & 0xff00ff) * iVar14 & 0xff00ff00) >> 8) + uVar2;
      }
      puVar15 = puVar15 + 1;
      puVar16 = puVar16 + 1;
    }
    for (; uVar11 != 0; uVar11 = uVar11 - 1) {
      uVar19 = *(undefined8 *)puVar15;
      uVar1 = *(undefined8 *)puVar16;
      bVar17 = (byte)((ulonglong)uVar19 >> 0x38);
      uVar9 = (ushort)(((uint7)(byte)((ulonglong)uVar19 >> 0x18) << 0x30) >> 0x28);
      uVar10 = (ushort)(((uint7)(byte)((ulonglong)uVar1 >> 0x18) << 0x30) >> 0x28);
      sVar20 = (~(ushort)bVar17 & 0xff) + 1;
      sVar21 = (~(uVar9 >> 8) & 0xff) + 1;
      uVar18 = paddusb(CONCAT26((ushort)((ushort)(byte)((ulonglong)uVar1 >> 0x38) * sVar20) >> 8,
                                CONCAT24((ushort)((ushort)(byte)((ulonglong)uVar1 >> 0x30) * sVar20)
                                         >> 8,CONCAT22((ushort)((ushort)(byte)((ulonglong)uVar1 >>
                                                                              0x28) * sVar20) >> 8,
                                                       (ushort)((ushort)(byte)((ulonglong)uVar1 >>
                                                                              0x20) * sVar20) >> 8))
                               ),
                       (ulonglong)
                       CONCAT16(bVar17,(uint6)CONCAT14((char)((ulonglong)uVar19 >> 0x30),
                                                       (uint)CONCAT12((char)((ulonglong)uVar19 >>
                                                                            0x28),
                                                                      (ushort)(byte)((ulonglong)
                                                                                     uVar19 >> 0x20)
                                                                     ))));
      uVar19 = paddusb(CONCAT26((ushort)((uVar10 >> 8) * sVar21) >> 8,
                                CONCAT24((ushort)((short)CONCAT21(uVar10,(char)((ulonglong)uVar1 >>
                                                                               0x10)) * sVar21) >> 8
                                         ,CONCAT22((ushort)((ushort)(byte)((ulonglong)uVar1 >> 8) *
                                                           sVar21) >> 8,
                                                   (ushort)((ushort)(byte)uVar1 * sVar21) >> 8))),
                       (ulonglong)
                       CONCAT52(CONCAT41((int)(((uint7)CONCAT21(uVar9,(char)((ulonglong)uVar19 >>
                                                                            0x10)) << 0x20) >> 0x18)
                                         ,(char)((ulonglong)uVar19 >> 8)),(ushort)(byte)uVar19));
      sVar20 = (short)uVar19;
      sVar21 = (short)((ulonglong)uVar19 >> 0x10);
      sVar3 = (short)((ulonglong)uVar19 >> 0x20);
      sVar4 = (short)((ulonglong)uVar19 >> 0x30);
      sVar5 = (short)uVar18;
      sVar6 = (short)((ulonglong)uVar18 >> 0x10);
      sVar7 = (short)((ulonglong)uVar18 >> 0x20);
      sVar8 = (short)((ulonglong)uVar18 >> 0x30);
      *(ulonglong *)puVar16 =
           CONCAT17((0 < sVar8) * (sVar8 < 0x100) * (char)((ulonglong)uVar18 >> 0x30) -
                    (0xff < sVar8),
                    CONCAT16((0 < sVar7) * (sVar7 < 0x100) * (char)((ulonglong)uVar18 >> 0x20) -
                             (0xff < sVar7),
                             CONCAT15((0 < sVar6) * (sVar6 < 0x100) *
                                      (char)((ulonglong)uVar18 >> 0x10) - (0xff < sVar6),
                                      CONCAT14((0 < sVar5) * (sVar5 < 0x100) * (char)uVar18 -
                                               (0xff < sVar5),
                                               CONCAT13((0 < sVar4) * (sVar4 < 0x100) *
                                                        (char)((ulonglong)uVar19 >> 0x30) -
                                                        (0xff < sVar4),
                                                        CONCAT12((0 < sVar3) * (sVar3 < 0x100) *
                                                                 (char)((ulonglong)uVar19 >> 0x20) -
                                                                 (0xff < sVar3),
                                                                 CONCAT11((0 < sVar21) *
                                                                          (sVar21 < 0x100) *
                                                                          (char)((ulonglong)uVar19
                                                                                >> 0x10) -
                                                                          (0xff < sVar21),
                                                                          (0 < sVar20) *
                                                                          (sVar20 < 0x100) *
                                                                          (char)uVar19 -
                                                                          (0xff < sVar20))))))));
      puVar15 = puVar15 + 2;
      puVar16 = puVar16 + 2;
    }
    puVar15 = (uint *)((int)puVar15 + local_1c);
    puVar16 = (uint *)((int)puVar16 + local_18);
  }
  local_8._0_1_ = 1;
  FUN_00416b20(&local_44);
  local_8 = (uint)local_8._1_3_ << 8;
  FUN_00416b20(&local_50);
  return;
}

// ===== 0x42e230  FUN_0042e230  (53 байт)
void FUN_0042e230(void)

{
  undefined4 local_10;
  
  local_10 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_4f8030);
}

// ===== 0x42e270  FUN_0042e270  (128 байт)
void __fastcall FUN_0042e270(int param_1)

{
  int *piVar1;
  int *local_10;
  
  local_10 = (int *)&stack0xffffffe0;
  piVar1 = FUN_00418f60((int *)&local_10,*(int **)(param_1 + 8),1);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if (*(int **)(param_1 + 8) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 8) + 4))();
  }
  *(int *)(param_1 + 8) = *piVar1;
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  return;
}

// ===== 0x42e2f0  FUN_0042e2f0  (79 байт)
undefined4 * __thiscall FUN_0042e2f0(void *this,undefined4 *param_1)

{
  
  FUN_0042d6c0(this,param_1);
  *(undefined ***)this = &PTR_LAB_004dfd00;
  return this;
}

// ===== 0x42e340  FUN_0042e340  (443 байт)
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_0042e340(void *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int *piVar7;
  uint uVar8;
  undefined4 *puVar9;
  undefined4 *puVar10;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  undefined4 *local_30;
  undefined4 *local_2c;
  uint local_28;
  uint local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_0048a908;
  local_10 = ExceptionList;
  local_30 = (undefined4 *)&stack0xffffff80;
  local_8 = 0;
  FUN_00416ab0(&local_50,param_2);
  local_30 = (undefined4 *)&stack0xffffff80;
  local_8._0_1_ = 1;
  FUN_00416ab0(&local_44,*(undefined4 **)(local_14 + 8));
  local_8._0_1_ = 2;
  piVar7 = (int *)FUN_00423d20(*(int *)(local_14 + 4));
  (**(code **)(**(int **)(local_14 + 8) + 0x10))();
  local_70 = *piVar7;
  local_6c = piVar7[1];
  local_68 = local_70 + local_38;
  local_64 = local_6c + local_34;
  FUN_00419a00(param_1,&local_60,&local_70);
  uVar8 = local_58 - local_60;
  local_18 = local_54 - local_5c;
  if ((local_18 == 0) || (uVar8 == 0)) {
    local_8._0_1_ = 1;
    FUN_00416b20(&local_44);
  }
  else {
    local_1c = local_48 + uVar8 * -2;
    local_20 = local_3c + uVar8 * -2;
    local_2c = (undefined4 *)(local_4c + local_48 * local_5c + local_60 * 2);
    local_30 = (undefined4 *)
               (local_40 + local_3c * (local_5c - piVar7[1]) + (local_60 - *piVar7) * 2);
    local_28 = uVar8 >> 4;
    local_24 = uVar8 & 0xf;
    uVar5 = local_28;
    puVar9 = local_30;
    puVar10 = local_2c;
    iVar6 = local_18;
    do {
      for (; local_18 = iVar6, uVar4 = uVar8 & 0xf, uVar5 != 0; uVar5 = uVar5 - 1) {
        uVar1 = puVar9[2];
        uVar2 = puVar9[1];
        uVar3 = *puVar9;
        puVar10[3] = puVar9[3];
        puVar10[2] = uVar1;
        puVar10[1] = uVar2;
        *puVar10 = uVar3;
        uVar1 = puVar9[6];
        uVar2 = puVar9[5];
        uVar3 = puVar9[4];
        puVar10[7] = puVar9[7];
        puVar10[6] = uVar1;
        puVar10[5] = uVar2;
        puVar10[4] = uVar3;
        puVar9 = puVar9 + 8;
        puVar10 = puVar10 + 8;
        iVar6 = local_18;
      }
      for (; uVar4 != 0; uVar4 = uVar4 - 1) {
        *(undefined2 *)puVar10 = *(undefined2 *)puVar9;
        puVar9 = (undefined4 *)((int)puVar9 + 2);
        puVar10 = (undefined4 *)((int)puVar10 + 2);
      }
      puVar9 = (undefined4 *)((int)puVar9 + local_20);
      puVar10 = (undefined4 *)((int)puVar10 + local_1c);
      uVar5 = local_28;
      iVar6 = local_18 + -1;
    } while (local_18 + -1 != 0);
    local_8._0_1_ = 1;
    FUN_00416b20(&local_44);
  }
  local_8._0_1_ = 0;
  FUN_00416b20(&local_50);
  return;
}

// ===== 0x42e500  FUN_0042e500  (53 байт)
void FUN_0042e500(void)

{
  undefined4 local_10;
  
  local_10 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_4f8030);
}

// ===== 0x42e540  FUN_0042e540  (128 байт)
void __fastcall FUN_0042e540(int param_1)

{
  int *piVar1;
  int *local_10;
  
  local_10 = (int *)&stack0xffffffe0;
  piVar1 = FUN_00418f60((int *)&local_10,*(int **)(param_1 + 8),6);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if (*(int **)(param_1 + 8) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 8) + 4))();
  }
  *(int *)(param_1 + 8) = *piVar1;
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  return;
}

// ===== 0x42e5c0  FUN_0042e5c0  (79 байт)
undefined4 * __thiscall FUN_0042e5c0(void *this,undefined4 *param_1)

{
  
  FUN_0042d6c0(this,param_1);
  *(undefined ***)this = &PTR_LAB_004dfd28;
  return this;
}

// ===== 0x42e610  FUN_0042e610  (548 байт)
void FUN_0042e610(void *param_1,undefined4 *param_2)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  int *piVar8;
  uint uVar9;
  int iVar10;
  uint uVar11;
  int iVar12;
  undefined1 *puVar13;
  int iVar14;
  int local_74;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  undefined1 *local_34;
  int local_30;
  int local_2c;
  uint local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0048a998;
  local_10 = ExceptionList;
  local_34 = &stack0xffffff7c;
  local_8 = 0;
  FUN_00416ab0(&local_54,param_2);
  local_34 = &stack0xffffff7c;
  local_8._0_1_ = 1;
  FUN_00416ab0(&local_48,*(undefined4 **)(local_14 + 8));
  local_8._0_1_ = 2;
  piVar8 = (int *)FUN_00423d20(*(int *)(local_14 + 4));
  (**(code **)(**(int **)(local_14 + 8) + 0x10))();
  local_74 = *piVar8;
  local_70 = piVar8[1];
  local_6c = local_74 + local_3c;
  local_68 = local_70 + local_38;
  FUN_00419a00(param_1,&local_64,&local_74);
  uVar9 = local_5c - local_64;
  local_2c = local_58 - local_60;
  if ((local_2c == 0) || (uVar9 == 0)) {
    local_8._0_1_ = 1;
    FUN_00416b20(&local_48);
  }
  else {
    local_30 = local_50 + local_4c * local_60 + local_64 * 2;
    local_34 = (undefined1 *)
               (local_44 + local_40 * (local_60 - piVar8[1]) + (local_64 - *piVar8) * 2);
    local_28 = uVar9 >> 2 & 0x3ffffff8;
    local_24 = (uVar9 & 0xfffffff8) - (uVar9 & 0xffffffe0);
    uVar11 = uVar9 & 7;
    local_20 = uVar11 * 2;
    local_1c = local_40 + uVar9 * -2;
    local_18 = local_4c + uVar9 * -2;
    iVar12 = local_2c;
    puVar13 = local_34;
    iVar14 = local_30;
    do {
      if (local_28 != 0) {
        puVar13 = puVar13 + local_28 * 8;
        iVar14 = iVar14 + local_28 * 8;
        iVar10 = -local_28;
        do {
          uVar1 = *(undefined8 *)(puVar13 + iVar10 * 8 + 8);
          uVar2 = *(undefined8 *)(puVar13 + iVar10 * 8 + 0x10);
          uVar3 = *(undefined8 *)(puVar13 + iVar10 * 8 + 0x18);
          uVar4 = *(undefined8 *)(puVar13 + iVar10 * 8 + 0x20);
          uVar5 = *(undefined8 *)(puVar13 + iVar10 * 8 + 0x28);
          uVar6 = *(undefined8 *)(puVar13 + iVar10 * 8 + 0x30);
          uVar7 = *(undefined8 *)(puVar13 + iVar10 * 8 + 0x38);
          *(undefined8 *)(iVar14 + iVar10 * 8) = *(undefined8 *)(puVar13 + iVar10 * 8);
          *(undefined8 *)(iVar14 + 8 + iVar10 * 8) = uVar1;
          *(undefined8 *)(iVar14 + 0x10 + iVar10 * 8) = uVar2;
          *(undefined8 *)(iVar14 + 0x18 + iVar10 * 8) = uVar3;
          *(undefined8 *)(iVar14 + 0x20 + iVar10 * 8) = uVar4;
          *(undefined8 *)(iVar14 + 0x28 + iVar10 * 8) = uVar5;
          *(undefined8 *)(iVar14 + 0x30 + iVar10 * 8) = uVar6;
          *(undefined8 *)(iVar14 + 0x38 + iVar10 * 8) = uVar7;
          iVar10 = iVar10 + 8;
        } while (iVar10 != 0);
      }
      if (local_24 != 0) {
        puVar13 = puVar13 + local_24 * 2;
        iVar14 = iVar14 + local_24 * 2;
        iVar10 = -local_24;
        do {
          uVar1 = *(undefined8 *)(puVar13 + iVar10 * 2 + 8);
          *(undefined8 *)(iVar14 + iVar10 * 2) = *(undefined8 *)(puVar13 + iVar10 * 2);
          *(undefined8 *)(iVar14 + 8 + iVar10 * 2) = uVar1;
          iVar10 = iVar10 + 8;
        } while (iVar10 != 0);
      }
      if (uVar11 != 0) {
        puVar13 = puVar13 + local_20;
        iVar14 = iVar14 + local_20;
        iVar10 = uVar11 * -2;
        do {
          *(short *)(iVar14 + iVar10) = (short)*(undefined4 *)(puVar13 + iVar10);
          iVar10 = iVar10 + 2;
        } while (iVar10 != 0);
      }
      puVar13 = puVar13 + local_1c;
      iVar14 = iVar14 + local_18;
      iVar12 = iVar12 + -1;
    } while (iVar12 != 0);
    local_8._0_1_ = 1;
    FUN_00416b20(&local_48);
  }
  local_8 = (uint)local_8._1_3_ << 8;
  FUN_00416b20(&local_54);
  return;
}

// ===== 0x42e840  FUN_0042e840  (53 байт)
void FUN_0042e840(void)

{
  undefined4 local_10;
  
  local_10 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_4f8030);
}

// ===== 0x42e880  FUN_0042e880  (128 байт)
void __fastcall FUN_0042e880(int param_1)

{
  int *piVar1;
  int *local_10;
  
  local_10 = (int *)&stack0xffffffe0;
  piVar1 = FUN_00418f60((int *)&local_10,*(int **)(param_1 + 8),6);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if (*(int **)(param_1 + 8) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 8) + 4))();
  }
  *(int *)(param_1 + 8) = *piVar1;
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  return;
}

// ===== 0x42e900  FUN_0042e900  (79 байт)
undefined4 * __thiscall FUN_0042e900(void *this,undefined4 *param_1)

{
  
  FUN_0042d6c0(this,param_1);
  *(undefined ***)this = &PTR_LAB_004dfd50;
  return this;
}

// ===== 0x42e950  FUN_0042e950  (476 байт)
void __thiscall FUN_0042e950(void *this,undefined4 param_1,undefined4 *param_2)

{
  ushort uVar1;
  uint uVar2;
  int *piVar3;
  uint uVar4;
  uint uVar5;
  uint *puVar6;
  uint *puVar7;
  void *unaff_retaddr;
  int local_4c;
  int iStack_48;
  int local_44;
  int iStack_40;
  int iStack_3c;
  int local_38;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  int iStack_1c;
  undefined1 *puStack_18;
  int iStack_14;
  void *pvStack_10;
  
  FUN_00416ab0(&local_38,param_2);
  local_4._0_1_ = 1;
  FUN_00416ab0(&local_44,*(undefined4 **)((int)this + 8));
  piVar3 = (int *)FUN_00423d20(*(int *)((int)this + 4));
  (**(code **)(**(int **)((int)this + 8) + 0x10))();
  iStack_20 = *piVar3;
  iStack_1c = piVar3[1];
  puStack_18 = &stack0xffffff94 + iStack_20;
  iStack_14 = iStack_1c + local_4c;
  FUN_00419a00(unaff_retaddr,&iStack_30,&iStack_20);
  uVar4 = iStack_28 - iStack_30;
  puVar6 = (uint *)(local_38 + iStack_34 * iStack_2c + iStack_30 * 2);
  puVar7 = (uint *)(local_44 + iStack_40 * (iStack_2c - piVar3[1]) + (iStack_30 - *piVar3) * 2);
  for (iStack_24 = iStack_24 - iStack_2c; uVar2 = uVar4 >> 1, iStack_24 != 0;
      iStack_24 = iStack_24 + -1) {
    for (; uVar2 != 0; uVar2 = uVar2 - 1) {
      uVar5 = (*puVar7 >> 0xf & 0x10001) + 0x7fff7fff &
              (*puVar6 >> 1 & 0x7fe07fe0 | *puVar6 & 0x1f001f) | *puVar7;
      *puVar6 = (uVar5 & 0xffe07fe0) << 1 | uVar5 & 0x1f001f;
      puVar6 = puVar6 + 1;
      puVar7 = puVar7 + 1;
    }
    if ((uVar4 & 1) != 0) {
      uVar1 = (ushort)*puVar7;
      if ((short)uVar1 < 0) {
        *(ushort *)puVar6 = (uVar1 & 0x7fe0) << 1 | uVar1 & 0x1f;
      }
      puVar6 = (uint *)((int)puVar6 + 2);
      puVar7 = (uint *)((int)puVar7 + 2);
    }
    puVar6 = (uint *)((int)puVar6 + iStack_34 + uVar4 * -2);
    puVar7 = (uint *)((int)puVar7 + iStack_40 + uVar4 * -2);
  }
  puStack_8._0_1_ = 1;
  FUN_00416b20(&iStack_48);
  FUN_00416b20(&iStack_3c);
  return;
}

// ===== 0x42eb30  FUN_0042eb30  (53 байт)
void FUN_0042eb30(void)

{
  undefined4 local_10;
  
  local_10 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_4f8030);
}

// ===== 0x42eb70  FUN_0042eb70  (128 байт)
void __fastcall FUN_0042eb70(int param_1)

{
  int *piVar1;
  int *local_10;
  
  local_10 = (int *)&stack0xffffffe0;
  piVar1 = FUN_00418f60((int *)&local_10,*(int **)(param_1 + 8),7);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if (*(int **)(param_1 + 8) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 8) + 4))();
  }
  *(int *)(param_1 + 8) = *piVar1;
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  return;
}

// ===== 0x42ebf0  FUN_0042ebf0  (79 байт)
undefined4 * __thiscall FUN_0042ebf0(void *this,undefined4 *param_1)

{
  
  FUN_0042d6c0(this,param_1);
  *(undefined ***)this = &PTR_LAB_004dfd78;
  return this;
}

// ===== 0x42ec40  FUN_0042ec40  (484 байт)
void FUN_0042ec40(void *param_1,undefined4 *param_2)

{
  undefined8 uVar1;
  uint uVar2;
  uint uVar3;
  int *piVar4;
  int iVar5;
  ulonglong *puVar6;
  undefined8 *puVar7;
  ulonglong uVar8;
  short sVar9;
  short sVar10;
  short sVar11;
  ulonglong uVar12;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  ulonglong *local_30;
  undefined8 *local_2c;
  int local_28;
  uint local_24;
  uint local_20;
  int local_1c;
  int local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0048aab8;
  local_10 = ExceptionList;
  local_30 = (ulonglong *)&stack0xffffff80;
  local_8 = 0;
  FUN_00416ab0(&local_50,param_2);
  local_30 = (ulonglong *)&stack0xffffff80;
  local_8._0_1_ = 1;
  FUN_00416ab0(&local_44,*(undefined4 **)(local_14 + 8));
  local_8._0_1_ = 2;
  piVar4 = (int *)FUN_00423d20(*(int *)(local_14 + 4));
  (**(code **)(**(int **)(local_14 + 8) + 0x10))();
  local_70 = *piVar4;
  local_6c = piVar4[1];
  local_68 = local_70 + local_38;
  local_64 = local_6c + local_34;
  FUN_00419a00(param_1,&local_60,&local_70);
  local_24 = local_58 - local_60;
  local_18 = local_48 + local_24 * -2;
  local_1c = local_3c + local_24 * -2;
  local_2c = (undefined8 *)(local_4c + local_48 * local_5c + local_60 * 2);
  local_30 = (ulonglong *)(local_40 + local_3c * (local_5c - piVar4[1]) + (local_60 - *piVar4) * 2);
  local_20 = local_24 & 7;
  local_24 = local_24 >> 3;
  local_28 = local_54 - local_5c;
  puVar7 = local_2c;
  puVar6 = local_30;
  for (iVar5 = local_28; uVar2 = local_24, iVar5 != 0; iVar5 = iVar5 + -1) {
    for (; uVar3 = local_20, uVar2 != 0; uVar2 = uVar2 - 1) {
      uVar12 = *puVar6;
      uVar1 = *puVar7;
      uVar8 = psllw(uVar12 & 0x7fe07fe07fe07fe0,1);
      uVar8 = uVar12 & 0x1f001f001f001f | uVar8;
      sVar9 = (short)(uVar8 >> 0x10);
      sVar10 = (short)(uVar8 >> 0x20);
      sVar11 = (short)(uVar8 >> 0x30);
      uVar12 = CONCAT26((short)((ulonglong)uVar1 >> 0x30) - sVar11,
                        CONCAT24((short)((ulonglong)uVar1 >> 0x20) - sVar10,
                                 CONCAT22((short)((ulonglong)uVar1 >> 0x10) - sVar9,
                                          (short)uVar1 - (short)uVar8))) &
               CONCAT26(-(ushort)((short)(uVar12 >> 0x30) == 0),
                        CONCAT24(-(ushort)((short)(uVar12 >> 0x20) == 0),
                                 CONCAT22(-(ushort)((short)(uVar12 >> 0x10) == 0),
                                          -(ushort)((short)uVar12 == 0))));
      *puVar7 = CONCAT26((short)(uVar12 >> 0x30) + sVar11,
                         CONCAT24((short)(uVar12 >> 0x20) + sVar10,
                                  CONCAT22((short)(uVar12 >> 0x10) + sVar9,
                                           (short)uVar12 + (short)uVar8)));
      uVar12 = puVar6[1];
      uVar1 = puVar7[1];
      uVar8 = psllw(uVar12 & 0x7fe07fe07fe07fe0,1);
      puVar6 = puVar6 + 2;
      uVar8 = uVar12 & 0x1f001f001f001f | uVar8;
      sVar9 = (short)(uVar8 >> 0x10);
      sVar10 = (short)(uVar8 >> 0x20);
      sVar11 = (short)(uVar8 >> 0x30);
      uVar12 = CONCAT26((short)((ulonglong)uVar1 >> 0x30) - sVar11,
                        CONCAT24((short)((ulonglong)uVar1 >> 0x20) - sVar10,
                                 CONCAT22((short)((ulonglong)uVar1 >> 0x10) - sVar9,
                                          (short)uVar1 - (short)uVar8))) &
               CONCAT26(-(ushort)((short)(uVar12 >> 0x30) == 0),
                        CONCAT24(-(ushort)((short)(uVar12 >> 0x20) == 0),
                                 CONCAT22(-(ushort)((short)(uVar12 >> 0x10) == 0),
                                          -(ushort)((short)uVar12 == 0))));
      puVar7[1] = CONCAT26((short)(uVar12 >> 0x30) + sVar11,
                           CONCAT24((short)(uVar12 >> 0x20) + sVar10,
                                    CONCAT22((short)(uVar12 >> 0x10) + sVar9,
                                             (short)uVar12 + (short)uVar8)));
      puVar7 = puVar7 + 2;
    }
    for (; uVar3 != 0; uVar3 = uVar3 - 1) {
      puVar6 = (ulonglong *)((int)puVar6 + 2);
      puVar7 = (undefined8 *)((int)puVar7 + 2);
    }
    puVar6 = (ulonglong *)((int)puVar6 + local_1c);
    puVar7 = (undefined8 *)((int)puVar7 + local_18);
  }
  local_8._0_1_ = 1;
  FUN_00416b20(&local_44);
  local_8 = (uint)local_8._1_3_ << 8;
  FUN_00416b20(&local_50);
  return;
}

// ===== 0x42ee30  FUN_0042ee30  (53 байт)
void FUN_0042ee30(void)

{
  undefined4 local_10;
  
  local_10 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_4f8030);
}

// ===== 0x42ee70  FUN_0042ee70  (128 байт)
void __fastcall FUN_0042ee70(int param_1)

{
  int *piVar1;
  int *local_10;
  
  local_10 = (int *)&stack0xffffffe0;
  piVar1 = FUN_00418f60((int *)&local_10,*(int **)(param_1 + 8),7);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if (*(int **)(param_1 + 8) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 8) + 4))();
  }
  *(int *)(param_1 + 8) = *piVar1;
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  return;
}

// ===== 0x42eef0  FUN_0042eef0  (79 байт)
undefined4 * __thiscall FUN_0042eef0(void *this,undefined4 *param_1)

{
  
  FUN_0042d6c0(this,param_1);
  *(undefined ***)this = &PTR_LAB_004dfda8;
  return this;
}

// ===== 0x42ef40  FUN_0042ef40  (497 байт)
void __thiscall FUN_0042ef40(void *this,undefined4 param_1,undefined4 *param_2)

{
  int iVar1;
  int *piVar2;
  uint uVar3;
  ushort *puVar4;
  uint uVar5;
  uint uVar6;
  ushort *puVar7;
  void *unaff_retaddr;
  int local_4c;
  int iStack_48;
  int local_44;
  int iStack_40;
  int iStack_3c;
  int local_38;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  int iStack_1c;
  undefined1 *puStack_18;
  int iStack_14;
  void *pvStack_10;
  
  FUN_00416ab0(&local_38,param_2);
  local_4._0_1_ = 1;
  FUN_00416ab0(&local_44,*(undefined4 **)((int)this + 8));
  piVar2 = (int *)FUN_00423d20(*(int *)((int)this + 4));
  (**(code **)(**(int **)((int)this + 8) + 0x10))();
  iStack_20 = *piVar2;
  iStack_1c = piVar2[1];
  puStack_18 = &stack0xffffff90 + iStack_20;
  iStack_14 = iStack_1c + local_4c;
  FUN_00419a00(unaff_retaddr,&iStack_30,&iStack_20);
  iStack_28 = iStack_28 - iStack_30;
  puVar7 = (ushort *)(local_38 + iStack_34 * iStack_2c + iStack_30 * 2);
  puVar4 = (ushort *)(local_44 + iStack_40 * (iStack_2c - piVar2[1]) + (iStack_30 - *piVar2) * 2);
  for (iStack_24 = iStack_24 - iStack_2c; iVar1 = iStack_28, iStack_24 != 0;
      iStack_24 = iStack_24 + -1) {
    for (; iVar1 != 0; iVar1 = iVar1 + -1) {
      uVar5 = (uint)*puVar4;
      uVar6 = (uint)(*puVar4 >> 0xc);
      if (uVar6 != 0) {
        uVar3 = (uVar5 & 0xf00) << 3 | uVar5 & 0xf;
        if (uVar6 == 0xf) {
          *puVar7 = (ushort)(uVar3 << 1) | (ushort)((uVar5 & 0xf0) << 3);
        }
        else {
          *puVar7 = (ushort)(((*puVar7 & 0x7e0) * (uVar6 ^ 0xf) + (uVar5 & 0xf0) * 0x80 & 0x7e00 |
                             (*puVar7 & 0xf81f) * (uVar6 ^ 0xf) + uVar3 * 0x20 & 0xf81f0) >> 4);
        }
      }
      puVar7 = puVar7 + 1;
      puVar4 = puVar4 + 1;
    }
    puVar7 = (ushort *)((int)puVar7 + iStack_34 + iStack_28 * -2);
    puVar4 = (ushort *)((int)puVar4 + iStack_40 + iStack_28 * -2);
  }
  puStack_8._0_1_ = 1;
  FUN_00416b20(&iStack_48);
  FUN_00416b20(&iStack_3c);
  return;
}

// ===== 0x42f140  FUN_0042f140  (53 байт)
void FUN_0042f140(void)

{
  undefined4 local_10;
  
  local_10 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_4f8030);
}

// ===== 0x42f180  FUN_0042f180  (128 байт)
void __fastcall FUN_0042f180(int param_1)

{
  int *piVar1;
  int *local_10;
  
  local_10 = (int *)&stack0xffffffe0;
  piVar1 = FUN_00418f60((int *)&local_10,*(int **)(param_1 + 8),9);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if (*(int **)(param_1 + 8) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 8) + 4))();
  }
  *(int *)(param_1 + 8) = *piVar1;
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  return;
}

// ===== 0x42f200  FUN_0042f200  (79 байт)
undefined4 * __thiscall FUN_0042f200(void *this,undefined4 *param_1)

{
  
  FUN_0042d6c0(this,param_1);
  *(undefined ***)this = &PTR_LAB_004dfdd0;
  return this;
}

// ===== 0x42f250  FUN_0042f250  (697 байт)
void FUN_0042f250(void *param_1,undefined4 *param_2)

{
  ulonglong uVar1;
  ushort uVar2;
  int *piVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  ulonglong *puVar9;
  ulonglong *puVar10;
  ulonglong uVar11;
  undefined8 uVar12;
  ulonglong uVar13;
  ulonglong uVar14;
  ulonglong uVar15;
  short sVar16;
  short sVar17;
  short sVar18;
  short sVar19;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  ulonglong *local_30;
  ulonglong *local_2c;
  int local_28;
  uint local_24;
  uint local_20;
  int local_1c;
  int local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0048abd8;
  local_10 = ExceptionList;
  local_30 = (ulonglong *)&stack0xffffff80;
  local_8 = 0;
  FUN_00416ab0(&local_50,param_2);
  local_30 = (ulonglong *)&stack0xffffff80;
  local_8._0_1_ = 1;
  FUN_00416ab0(&local_44,*(undefined4 **)(local_14 + 8));
  local_8._0_1_ = 2;
  piVar3 = (int *)FUN_00423d20(*(int *)(local_14 + 4));
  (**(code **)(**(int **)(local_14 + 8) + 0x10))();
  local_70 = *piVar3;
  local_6c = piVar3[1];
  local_68 = local_70 + local_38;
  local_64 = local_6c + local_34;
  FUN_00419a00(param_1,&local_60,&local_70);
  local_28 = local_54 - local_5c;
  uVar4 = local_58 - local_60;
  if ((local_28 == 0) || (uVar4 == 0)) {
    local_8._0_1_ = 1;
    FUN_00416b20(&local_44);
  }
  else {
    local_18 = local_48 + uVar4 * -2;
    local_1c = local_3c + uVar4 * -2;
    local_2c = (ulonglong *)(local_4c + local_48 * local_5c + local_60 * 2);
    local_30 = (ulonglong *)
               (local_40 + local_3c * (local_5c - piVar3[1]) + (local_60 - *piVar3) * 2);
    local_24 = uVar4 & 3;
    local_20 = uVar4 >> 2;
    uVar4 = local_24;
    puVar9 = local_30;
    puVar10 = local_2c;
    iVar8 = local_28;
    do {
      for (; uVar5 = local_20, uVar4 != 0; uVar4 = uVar4 - 1) {
        uVar5 = (uint)(ushort)*puVar9;
        uVar6 = (uint)(ushort)((ushort)*puVar9 >> 0xc);
        if (uVar6 != 0) {
          iVar7 = (~uVar6 & 0xf) + 1;
          *(short *)puVar10 =
               (short)((((ushort)*puVar10 & 0x7e0) * iVar7 + (uVar5 & 0xf0) * 0x80 & 0x7e00 |
                       ((ushort)*puVar10 & 0xf81f) * iVar7 +
                       ((uVar5 & 0xf00) << 8 | (uVar5 & 0xf) << 5) & 0xf81f0) >> 4);
        }
        puVar9 = (ulonglong *)((int)puVar9 + 2);
        puVar10 = (ulonglong *)((int)puVar10 + 2);
      }
      for (; uVar5 != 0; uVar5 = uVar5 - 1) {
        uVar1 = *puVar9;
        uVar13 = *puVar10;
        uVar14 = ~uVar1 & 0xf000f000f000f000;
        uVar15 = uVar14 >> 0xc;
        uVar11 = uVar13 & 0xf800f800f800f800;
        uVar2 = (ushort)(uVar14 >> 0x30);
        sVar16 = ((ushort)uVar15 >> 3) + (ushort)uVar15;
        sVar17 = ((ushort)(uint6)(uVar14 >> 0x1c) >> 3) + (short)(uVar15 >> 0x10);
        sVar18 = ((ushort)(uint)(uVar14 >> 0x2c) >> 3) + (short)(uVar15 >> 0x20);
        sVar19 = (uVar2 >> 0xc) - ((short)uVar2 >> 0xf);
        uVar14 = uVar1 & 0xf000f000f000f00;
        uVar15 = uVar13 & 0x7e007e007e007e0;
        uVar11 = psllw(CONCAT26(((ushort)((ushort)(uVar11 >> 0x3b) * sVar19) >> 4) +
                                (ushort)(uVar14 >> 0x37),
                                CONCAT24(((ushort)(((ushort)(uVar11 >> 0x20) >> 0xb) * sVar18) >> 4)
                                         + ((ushort)(uVar14 >> 0x20) >> 7),
                                         CONCAT22(((ushort)(((ushort)(uVar11 >> 0x10) >> 0xb) *
                                                           sVar17) >> 4) +
                                                  ((ushort)(uVar14 >> 0x10) >> 7),
                                                  ((ushort)(((ushort)uVar11 >> 0xb) * sVar16) >> 4)
                                                  + ((ushort)uVar14 >> 7)))),0xb);
        uVar14 = uVar1 & 0xf000f000f000f0;
        uVar13 = uVar13 & 0x1f001f001f001f;
        uVar14 = psllw(CONCAT26(((ushort)((ushort)(uVar15 >> 0x35) * sVar19) >> 4) +
                                (ushort)(uVar14 >> 0x32),
                                CONCAT24(((ushort)(((ushort)(uVar15 >> 0x20) >> 5) * sVar18) >> 4) +
                                         ((ushort)(uVar14 >> 0x20) >> 2),
                                         CONCAT22(((ushort)(((ushort)(uVar15 >> 0x10) >> 5) * sVar17
                                                           ) >> 4) + ((ushort)(uVar14 >> 0x10) >> 2)
                                                  ,((ushort)(((ushort)uVar15 >> 5) * sVar16) >> 4) +
                                                   ((ushort)uVar14 >> 2)))),5);
        uVar12 = psllw(uVar1 & 0xf000f000f000f,1);
        puVar9 = puVar9 + 1;
        *puVar10 = uVar11 | uVar14 |
                   CONCAT26((short)((ulonglong)uVar12 >> 0x30) +
                            ((ushort)((short)(uVar13 >> 0x30) * sVar19) >> 4),
                            CONCAT24((short)((ulonglong)uVar12 >> 0x20) +
                                     ((ushort)((short)(uVar13 >> 0x20) * sVar18) >> 4),
                                     CONCAT22((short)((ulonglong)uVar12 >> 0x10) +
                                              ((ushort)((short)(uVar13 >> 0x10) * sVar17) >> 4),
                                              (short)uVar12 +
                                              ((ushort)((short)uVar13 * sVar16) >> 4))));
        puVar10 = puVar10 + 1;
      }
      puVar9 = (ulonglong *)((int)puVar9 + local_1c);
      puVar10 = (ulonglong *)((int)puVar10 + local_18);
      iVar8 = iVar8 + -1;
      uVar4 = local_24;
    } while (iVar8 != 0);
    local_8._0_1_ = 1;
    FUN_00416b20(&local_44);
  }
  local_8 = (uint)local_8._1_3_ << 8;
  FUN_00416b20(&local_50);
  return;
}

// ===== 0x42f520  FUN_0042f520  (53 байт)
void FUN_0042f520(void)

{
  undefined4 local_10;
  
  local_10 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_4f8030);
}

// ===== 0x42f560  FUN_0042f560  (128 байт)
void __fastcall FUN_0042f560(int param_1)

{
  int *piVar1;
  int *local_10;
  
  local_10 = (int *)&stack0xffffffe0;
  piVar1 = FUN_00418f60((int *)&local_10,*(int **)(param_1 + 8),9);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if (*(int **)(param_1 + 8) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 8) + 4))();
  }
  *(int *)(param_1 + 8) = *piVar1;
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  return;
}

// ===== 0x42f5e0  FUN_0042f5e0  (79 байт)
undefined4 * __thiscall FUN_0042f5e0(void *this,undefined4 *param_1)

{
  
  FUN_0042d6c0(this,param_1);
  *(undefined ***)this = &PTR_LAB_004dfdf8;
  return this;
}

// ===== 0x42f630  FUN_0042f630  (750 байт)
void __thiscall FUN_0042f630(void *this,undefined4 param_1,undefined4 *param_2)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  byte *pbVar6;
  ushort *puVar7;
  ushort *puVar8;
  void *unaff_retaddr;
  int iStack_6c;
  int iStack_68;
  undefined1 *puStack_64;
  int iStack_60;
  int iStack_5c;
  int iStack_58;
  int iStack_54;
  int iStack_50;
  undefined1 *local_4c;
  int local_48;
  int *piStack_44;
  int local_40;
  int iStack_3c;
  int *piStack_38;
  int local_34;
  int iStack_30;
  int *piStack_2c;
  int local_28;
  int iStack_24;
  int iStack_20;
  int iStack_1c;
  int iStack_18;
  int iStack_14;
  void *pvStack_10;
  
  local_4c = &stack0xffffff80;
  FUN_00416ab0(&local_28,param_2);
  local_4c = &stack0xffffff80;
  local_4._0_1_ = 1;
  FUN_00416ab0(&local_34,*(undefined4 **)((int)this + 8));
  local_4c = &stack0xffffff80;
  local_4._0_1_ = 2;
  FUN_00416ab0(&local_40,*(undefined4 **)((int)this + 0xc));
  piVar2 = (int *)FUN_00423d20(*(int *)((int)this + 4));
  (**(code **)(**(int **)((int)this + 8) + 0x10))();
  iStack_6c = *piVar2;
  iStack_68 = piVar2[1];
  puStack_64 = local_4c + iStack_6c;
  iStack_60 = iStack_68 + local_48;
  FUN_00419a00(unaff_retaddr,&iStack_20,&iStack_6c);
  iVar3 = iStack_14 - iStack_1c;
  iStack_5c = iStack_18 - iStack_20;
  iStack_58 = iStack_24 + iStack_5c * -2;
  iStack_54 = iStack_30 + iStack_5c * -2;
  iStack_50 = iStack_3c - iStack_5c;
  iVar1 = piVar2[1];
  iStack_6c = iStack_20 - *piVar2;
  uVar4 = (**(code **)(*piStack_2c + 0x14))();
  uVar5 = FUN_00416740(uVar4);
  puVar8 = (ushort *)(uVar5 * iStack_20 + iStack_24 * iStack_1c + local_28);
  uVar4 = (**(code **)(*piStack_38 + 0x14))();
  uVar5 = FUN_00416740(uVar4);
  puVar7 = (ushort *)(uVar5 * iStack_6c + iStack_30 * (iStack_1c - iVar1) + local_34);
  uVar4 = (**(code **)(*piStack_44 + 0x14))();
  uVar5 = FUN_00416740(uVar4);
  pbVar6 = (byte *)(uVar5 * iStack_6c + iStack_3c * (iStack_1c - iVar1) + local_40);
  while (iVar1 = iStack_5c, iVar3 != 0) {
    for (; iVar1 != 0; iVar1 = iVar1 + -1) {
      uVar5 = (uint)(*pbVar6 >> 2);
      if (uVar5 != 0) {
        if (uVar5 == 0x3f) {
          *puVar8 = *puVar7;
        }
        else {
          *puVar8 = (ushort)(((*puVar8 & 0x7e0) * (0x40 - uVar5) + (*puVar7 & 0x7e0) * 0x40 &
                              0x1f800 |
                             (*puVar8 & 0xf81f) * (0x40 - uVar5) + (*puVar7 & 0xf81f) * 0x40 &
                             0x3e07c0) >> 6);
        }
      }
      pbVar6 = pbVar6 + 1;
      puVar8 = puVar8 + 1;
      puVar7 = puVar7 + 1;
    }
    pbVar6 = pbVar6 + iStack_50;
    puVar8 = (ushort *)((int)puVar8 + iStack_58);
    puVar7 = (ushort *)((int)puVar7 + iStack_54);
    iVar3 = iVar3 + -1;
    iStack_6c = iVar3;
  }
  puStack_8._0_1_ = 2;
  FUN_00416b20((int *)&piStack_44);
  puStack_8._0_1_ = 1;
  FUN_00416b20((int *)&piStack_38);
  FUN_00416b20((int *)&piStack_2c);
  return;
}

// ===== 0x42f930  FUN_0042f930  (53 байт)
void FUN_0042f930(void)

{
  undefined4 local_10;
  
  local_10 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_4f8030);
}

// ===== 0x42faa0  FUN_0042faa0  (86 байт)
undefined4 * __thiscall FUN_0042faa0(void *this,undefined4 *param_1)

{
  
  FUN_0042d6c0(this,param_1);
  *(undefined ***)this = &PTR_LAB_004dfe20;
  *(undefined4 *)((int)this + 0xc) = 0;
  return this;
}

// ===== 0x42fb00  FUN_0042fb00  (649 байт)
void FUN_0042fb00(void *param_1,undefined4 *param_2)

{
  undefined8 uVar1;
  ushort uVar2;
  ushort uVar3;
  int *piVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  uint *puVar9;
  short *psVar10;
  ulonglong *puVar11;
  ulonglong *puVar12;
  byte bVar14;
  short sVar13;
  short sVar15;
  short sVar16;
  short sVar17;
  ulonglong uVar18;
  ulonglong uVar19;
  ulonglong uVar20;
  int local_84;
  int local_80;
  int local_7c;
  int local_78;
  int local_74;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  short *local_38;
  ulonglong *local_34;
  uint *local_30;
  int local_2c;
  uint local_28;
  uint local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0048ad00;
  local_10 = ExceptionList;
  local_38 = (short *)&stack0xffffff6c;
  local_8 = 0;
  FUN_00416ab0(&local_64,param_2);
  local_38 = (short *)&stack0xffffff6c;
  local_8._0_1_ = 1;
  FUN_00416ab0(&local_4c,*(undefined4 **)(local_14 + 8));
  local_38 = (short *)&stack0xffffff6c;
  local_8._0_1_ = 2;
  FUN_00416ab0(&local_58,*(undefined4 **)(local_14 + 0xc));
  local_8._0_1_ = 3;
  piVar4 = (int *)FUN_00423d20(*(int *)(local_14 + 4));
  (**(code **)(**(int **)(local_14 + 8) + 0x10))();
  local_84 = *piVar4;
  local_80 = piVar4[1];
  local_7c = local_84 + local_40;
  local_78 = local_80 + local_3c;
  FUN_00419a00(param_1,&local_74,&local_84);
  local_24 = local_6c - local_74;
  local_1c = local_5c + local_24 * -2;
  local_20 = local_44 + local_24 * -2;
  local_18 = local_50 - local_24;
  local_34 = (ulonglong *)(local_60 + local_5c * local_70 + local_74 * 2);
  local_38 = (short *)(local_48 + local_44 * (local_70 - piVar4[1]) + (local_74 - *piVar4) * 2);
  local_30 = (uint *)(local_50 * (local_70 - piVar4[1]) + local_54 + (local_74 - *piVar4));
  local_28 = local_24 & 3;
  local_24 = local_24 >> 2;
  local_2c = local_68 - local_70;
  puVar11 = local_34;
  psVar10 = local_38;
  puVar9 = local_30;
  for (iVar7 = local_2c; uVar6 = local_28, iVar7 != 0; iVar7 = iVar7 + -1) {
    while( true ) {
      for (; uVar6 != 0; uVar6 = uVar6 - 1) {
        bVar14 = (byte)*puVar9;
        if (bVar14 != 0) {
          if (bVar14 == 0xff) {
            *(short *)puVar11 = *psVar10;
          }
          else {
            iVar8 = 0x3f - (uint)(bVar14 >> 2);
            *(short *)puVar11 =
                 (short)((((ushort)*puVar11 & 0xf81f) * iVar8 & 0x3e07c0 |
                         ((ushort)*puVar11 & 0x7e0) * iVar8 & 0x1f800) >> 6) + *psVar10;
          }
        }
        psVar10 = psVar10 + 1;
        puVar11 = (ulonglong *)((int)puVar11 + 2);
        puVar9 = (uint *)((int)puVar9 + 1);
      }
      uVar6 = local_24;
      if (local_24 != 0) break;
      psVar10 = (short *)((int)psVar10 + local_20);
      puVar11 = (ulonglong *)((int)puVar11 + local_1c);
      puVar9 = (uint *)((int)puVar9 + local_18);
      iVar7 = iVar7 + -1;
      uVar6 = local_28;
      if (iVar7 == 0) goto LAB_0042fd61;
    }
    do {
      uVar5 = ~*puVar9;
      uVar2 = (ushort)(((uint7)(byte)(uVar5 >> 0x18) << 0x30) >> 0x28);
      uVar3 = (ushort)(CONCAT25(uVar2,CONCAT14((char)(uVar5 >> 0x10),uVar5)) >> 0x20);
      bVar14 = (byte)(uVar5 >> 8);
      uVar19 = *puVar11;
      uVar1 = *(undefined8 *)psVar10;
      uVar20 = uVar19 & 0x1f001f001f001f;
      uVar18 = uVar19 & 0xf800f800f800f800;
      uVar19 = uVar19 & 0x7e007e007e007e0;
      sVar13 = (ushort)(byte)uVar5 + (ushort)(byte)((byte)uVar5 >> 7);
      sVar15 = (ushort)bVar14 + (ushort)(bVar14 >> 7);
      sVar16 = uVar3 + (uVar3 >> 7);
      sVar17 = (uVar2 >> 8) - ((short)uVar2 >> 0xf);
      puVar9 = puVar9 + 1;
      psVar10 = psVar10 + 4;
      puVar12 = puVar11 + 1;
      uVar19 = CONCAT26((ushort)(uVar18 >> 0x38) * sVar17,
                        CONCAT24(((ushort)(uVar18 >> 0x20) >> 8) * sVar16,
                                 CONCAT22(((ushort)(uVar18 >> 0x10) >> 8) * sVar15,
                                          ((ushort)uVar18 >> 8) * sVar13))) & 0xf800f800f800f800 |
               CONCAT26((ushort)((ushort)(uVar19 >> 0x35) * sVar17) >> 3,
                        CONCAT24((ushort)(((ushort)(uVar19 >> 0x20) >> 5) * sVar16) >> 3,
                                 CONCAT22((ushort)(((ushort)(uVar19 >> 0x10) >> 5) * sVar15) >> 3,
                                          (ushort)(((ushort)uVar19 >> 5) * sVar13) >> 3))) &
               0x7e007e007e007e0 |
               CONCAT26((ushort)((short)(uVar20 >> 0x30) * sVar17) >> 8,
                        CONCAT24((ushort)((short)(uVar20 >> 0x20) * sVar16) >> 8,
                                 CONCAT22((ushort)((short)(uVar20 >> 0x10) * sVar15) >> 8,
                                          (ushort)((short)uVar20 * sVar13) >> 8))) &
               0x1f001f001f001f;
      *puVar11 = CONCAT26((short)(uVar19 >> 0x30) + (short)((ulonglong)uVar1 >> 0x30),
                          CONCAT24((short)(uVar19 >> 0x20) + (short)((ulonglong)uVar1 >> 0x20),
                                   CONCAT22((short)(uVar19 >> 0x10) +
                                            (short)((ulonglong)uVar1 >> 0x10),
                                            (short)uVar19 + (short)uVar1)));
      uVar6 = uVar6 - 1;
      puVar11 = puVar12;
    } while (uVar6 != 0);
    psVar10 = (short *)((int)psVar10 + local_20);
    puVar11 = (ulonglong *)((int)puVar12 + local_1c);
    puVar9 = (uint *)((int)puVar9 + local_18);
  }
LAB_0042fd61:
  local_8._0_1_ = 2;
  FUN_00416b20(&local_58);
  local_8._0_1_ = 1;
  FUN_00416b20(&local_4c);
  local_8 = (uint)local_8._1_3_ << 8;
  FUN_00416b20(&local_64);
  return;
}

// ===== 0x42fda0  FUN_0042fda0  (53 байт)
void FUN_0042fda0(void)

{
  undefined4 local_10;
  
  local_10 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_4f8030);
}

// ===== 0x42ff10  FUN_0042ff10  (86 байт)
undefined4 * __thiscall FUN_0042ff10(void *this,undefined4 *param_1)

{
  
  FUN_0042d6c0(this,param_1);
  *(undefined ***)this = &PTR_LAB_004dfe58;
  *(undefined4 *)((int)this + 0xc) = 0;
  return this;
}

// ===== 0x42ff70  FUN_0042ff70  (30 байт)
undefined4 * __thiscall FUN_0042ff70(void *this,byte param_1)

{
  FUN_004247c0(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x42ff90  FUN_0042ff90  (443 байт)
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_0042ff90(void *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int *piVar7;
  uint uVar8;
  undefined4 *puVar9;
  undefined4 *puVar10;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  undefined4 *local_30;
  undefined4 *local_2c;
  uint local_28;
  uint local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_0048ad88;
  local_10 = ExceptionList;
  local_30 = (undefined4 *)&stack0xffffff80;
  local_8 = 0;
  FUN_00416ab0(&local_50,param_2);
  local_30 = (undefined4 *)&stack0xffffff80;
  local_8._0_1_ = 1;
  FUN_00416ab0(&local_44,*(undefined4 **)(local_14 + 8));
  local_8._0_1_ = 2;
  piVar7 = (int *)FUN_00423d20(*(int *)(local_14 + 4));
  (**(code **)(**(int **)(local_14 + 8) + 0x10))();
  local_70 = *piVar7;
  local_6c = piVar7[1];
  local_68 = local_70 + local_38;
  local_64 = local_6c + local_34;
  FUN_00419a00(param_1,&local_60,&local_70);
  uVar8 = local_58 - local_60;
  local_18 = local_54 - local_5c;
  if ((local_18 == 0) || (uVar8 == 0)) {
    local_8._0_1_ = 1;
    FUN_00416b20(&local_44);
  }
  else {
    local_1c = local_48 + uVar8 * -2;
    local_20 = local_3c + uVar8 * -2;
    local_2c = (undefined4 *)(local_4c + local_48 * local_5c + local_60 * 2);
    local_30 = (undefined4 *)
               (local_40 + local_3c * (local_5c - piVar7[1]) + (local_60 - *piVar7) * 2);
    local_28 = uVar8 >> 4;
    local_24 = uVar8 & 0xf;
    uVar5 = local_28;
    puVar9 = local_30;
    puVar10 = local_2c;
    iVar6 = local_18;
    do {
      for (; local_18 = iVar6, uVar4 = uVar8 & 0xf, uVar5 != 0; uVar5 = uVar5 - 1) {
        uVar1 = puVar9[2];
        uVar2 = puVar9[1];
        uVar3 = *puVar9;
        puVar10[3] = puVar9[3];
        puVar10[2] = uVar1;
        puVar10[1] = uVar2;
        *puVar10 = uVar3;
        uVar1 = puVar9[6];
        uVar2 = puVar9[5];
        uVar3 = puVar9[4];
        puVar10[7] = puVar9[7];
        puVar10[6] = uVar1;
        puVar10[5] = uVar2;
        puVar10[4] = uVar3;
        puVar9 = puVar9 + 8;
        puVar10 = puVar10 + 8;
        iVar6 = local_18;
      }
      for (; uVar4 != 0; uVar4 = uVar4 - 1) {
        *(undefined2 *)puVar10 = *(undefined2 *)puVar9;
        puVar9 = (undefined4 *)((int)puVar9 + 2);
        puVar10 = (undefined4 *)((int)puVar10 + 2);
      }
      puVar9 = (undefined4 *)((int)puVar9 + local_20);
      puVar10 = (undefined4 *)((int)puVar10 + local_1c);
      uVar5 = local_28;
      iVar6 = local_18 + -1;
    } while (local_18 + -1 != 0);
    local_8._0_1_ = 1;
    FUN_00416b20(&local_44);
  }
  local_8._0_1_ = 0;
  FUN_00416b20(&local_50);
  return;
}

// ===== 0x430150  FUN_00430150  (53 байт)
void FUN_00430150(void)

{
  undefined4 local_10;
  
  local_10 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_4f8030);
}

// ===== 0x430190  FUN_00430190  (141 байт)
void __fastcall FUN_00430190(int *param_1)

{
  int iVar1;
  int *piVar2;
  int *piStack_10;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  piStack_10 = param_1;
  iVar1 = (**(code **)(*(int *)param_1[2] + 0x14))();
  if (iVar1 != 8) {
    piStack_10 = (int *)&stack0xffffffe0;
    piVar2 = FUN_00418f60((int *)&piStack_10,(int *)param_1[2],8);
    uStack_4 = 0;
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    if ((int *)param_1[2] != (int *)0x0) {
      (**(code **)(*(int *)param_1[2] + 4))();
    }
    param_1[2] = *piVar2;
    uStack_4 = 0xffffffff;
    if (piStack_10 != (int *)0x0) {
      (**(code **)(*piStack_10 + 4))();
    }
  }
  return;
}

// ===== 0x430220  FUN_00430220  (79 байт)
undefined4 * __thiscall FUN_00430220(void *this,undefined4 *param_1)

{
  
  FUN_0042d6c0(this,param_1);
  *(undefined ***)this = &PTR_LAB_004dfe80;
  return this;
}

// ===== 0x430270  FUN_00430270  (442 байт)
void FUN_00430270(void *param_1,undefined4 *param_2)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  int *piVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  undefined8 *puVar13;
  undefined8 *puVar14;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  undefined8 *local_30;
  undefined8 *local_2c;
  int local_28;
  uint local_24;
  uint local_20;
  int local_1c;
  int local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0048ae18;
  local_10 = ExceptionList;
  local_30 = (undefined8 *)&stack0xffffff80;
  local_8 = 0;
  FUN_00416ab0(&local_50,param_2);
  local_30 = (undefined8 *)&stack0xffffff80;
  local_8._0_1_ = 1;
  FUN_00416ab0(&local_44,*(undefined4 **)(local_14 + 8));
  local_8._0_1_ = 2;
  piVar8 = (int *)FUN_00423d20(*(int *)(local_14 + 4));
  (**(code **)(**(int **)(local_14 + 8) + 0x10))();
  local_70 = *piVar8;
  local_6c = piVar8[1];
  local_68 = local_70 + local_38;
  local_64 = local_6c + local_34;
  FUN_00419a00(param_1,&local_60,&local_70);
  uVar9 = local_58 - local_60;
  local_18 = local_48 + uVar9 * -2;
  local_1c = local_3c + uVar9 * -2;
  local_2c = (undefined8 *)(local_4c + local_48 * local_5c + local_60 * 2);
  local_30 = (undefined8 *)(local_40 + local_3c * (local_5c - piVar8[1]) + (local_60 - *piVar8) * 2)
  ;
  local_20 = (uVar9 & 0x1f) << 1;
  local_24 = uVar9 >> 5;
  local_28 = local_54 - local_5c;
  puVar14 = local_2c;
  puVar13 = local_30;
  for (iVar11 = local_28; uVar12 = local_24, iVar11 != 0; iVar11 = iVar11 + -1) {
    for (; uVar12 != 0; uVar12 = uVar12 - 1) {
      uVar1 = puVar13[1];
      uVar2 = puVar13[2];
      uVar3 = puVar13[3];
      uVar4 = puVar13[4];
      uVar5 = puVar13[5];
      uVar6 = puVar13[6];
      uVar7 = puVar13[7];
      *puVar14 = *puVar13;
      puVar14[1] = uVar1;
      puVar14[2] = uVar2;
      puVar14[3] = uVar3;
      puVar14[4] = uVar4;
      puVar14[5] = uVar5;
      puVar14[6] = uVar6;
      puVar14[7] = uVar7;
      puVar13 = puVar13 + 8;
      puVar14 = puVar14 + 8;
    }
    uVar10 = local_20 & 7;
    for (uVar12 = (uVar9 & 0x1f) >> 2; uVar12 != 0; uVar12 = uVar12 - 1) {
      *puVar14 = *puVar13;
      puVar13 = puVar13 + 1;
      puVar14 = puVar14 + 1;
    }
    for (; uVar10 != 0; uVar10 = uVar10 - 1) {
      *(undefined1 *)puVar14 = *(undefined1 *)puVar13;
      puVar13 = (undefined8 *)((int)puVar13 + 1);
      puVar14 = (undefined8 *)((int)puVar14 + 1);
    }
    puVar13 = (undefined8 *)((int)puVar13 + local_1c);
    puVar14 = (undefined8 *)((int)puVar14 + local_18);
  }
  local_8._0_1_ = 1;
  FUN_00416b20(&local_44);
  local_8 = (uint)local_8._1_3_ << 8;
  FUN_00416b20(&local_50);
  return;
}

// ===== 0x430430  FUN_00430430  (53 байт)
void FUN_00430430(void)

{
  undefined4 local_10;
  
  local_10 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_4f8030);
}

// ===== 0x430470  FUN_00430470  (141 байт)
void __fastcall FUN_00430470(int *param_1)

{
  int iVar1;
  int *piVar2;
  int *piStack_10;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  piStack_10 = param_1;
  iVar1 = (**(code **)(*(int *)param_1[2] + 0x14))();
  if (iVar1 != 8) {
    piStack_10 = (int *)&stack0xffffffe0;
    piVar2 = FUN_00418f60((int *)&piStack_10,(int *)param_1[2],8);
    uStack_4 = 0;
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    if ((int *)param_1[2] != (int *)0x0) {
      (**(code **)(*(int *)param_1[2] + 4))();
    }
    param_1[2] = *piVar2;
    uStack_4 = 0xffffffff;
    if (piStack_10 != (int *)0x0) {
      (**(code **)(*piStack_10 + 4))();
    }
  }
  return;
}

// ===== 0x430500  FUN_00430500  (79 байт)
undefined4 * __thiscall FUN_00430500(void *this,undefined4 *param_1)

{
  
  FUN_0042d6c0(this,param_1);
  *(undefined ***)this = &PTR_LAB_004dfea8;
  return this;
}

// ===== 0x430550  FUN_00430550  (415 байт)
void __thiscall FUN_00430550(void *this,undefined4 param_1,undefined4 *param_2)

{
  uint uVar1;
  int *piVar2;
  uint uVar3;
  uint *puVar4;
  uint *puVar5;
  void *unaff_retaddr;
  int local_4c;
  int iStack_48;
  int local_44;
  int iStack_40;
  int iStack_3c;
  int local_38;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  int iStack_1c;
  undefined1 *puStack_18;
  int iStack_14;
  void *pvStack_10;
  
  FUN_00416ab0(&local_38,param_2);
  local_4._0_1_ = 1;
  FUN_00416ab0(&local_44,*(undefined4 **)((int)this + 8));
  piVar2 = (int *)FUN_00423d20(*(int *)((int)this + 4));
  (**(code **)(**(int **)((int)this + 8) + 0x10))();
  iStack_20 = *piVar2;
  iStack_1c = piVar2[1];
  puStack_18 = &stack0xffffff94 + iStack_20;
  iStack_14 = iStack_1c + local_4c;
  FUN_00419a00(unaff_retaddr,&iStack_30,&iStack_20);
  uVar3 = iStack_28 - iStack_30;
  puVar4 = (uint *)(local_38 + iStack_34 * iStack_2c + iStack_30 * 2);
  puVar5 = (uint *)(local_44 + iStack_40 * (iStack_2c - piVar2[1]) + (iStack_30 - *piVar2) * 2);
  for (iStack_24 = iStack_24 - iStack_2c; uVar1 = uVar3 >> 1, iStack_24 != 0;
      iStack_24 = iStack_24 + -1) {
    for (; uVar1 != 0; uVar1 = uVar1 - 1) {
      *puVar4 = (*puVar5 >> 0xf & 0x10001) + 0x7fff7fff & *puVar4 | *puVar5;
      puVar4 = puVar4 + 1;
      puVar5 = puVar5 + 1;
    }
    if ((uVar3 & 1) != 0) {
      if ((short)*puVar5 < 0) {
        *(short *)puVar4 = (short)*puVar5;
      }
      puVar4 = (uint *)((int)puVar4 + 2);
      puVar5 = (uint *)((int)puVar5 + 2);
    }
    puVar4 = (uint *)((int)puVar4 + iStack_34 + uVar3 * -2);
    puVar5 = (uint *)((int)puVar5 + iStack_40 + uVar3 * -2);
  }
  puStack_8._0_1_ = 1;
  FUN_00416b20(&iStack_48);
  FUN_00416b20(&iStack_3c);
  return;
}

// ===== 0x430700  FUN_00430700  (53 байт)
void FUN_00430700(void)

{
  undefined4 local_10;
  
  local_10 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_4f8030);
}

// ===== 0x430740  FUN_00430740  (128 байт)
void __fastcall FUN_00430740(int param_1)

{
  int *piVar1;
  int *local_10;
  
  local_10 = (int *)&stack0xffffffe0;
  piVar1 = FUN_00418f60((int *)&local_10,*(int **)(param_1 + 8),7);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if (*(int **)(param_1 + 8) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 8) + 4))();
  }
  *(int *)(param_1 + 8) = *piVar1;
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  return;
}

// ===== 0x4307c0  FUN_004307c0  (79 байт)
undefined4 * __thiscall FUN_004307c0(void *this,undefined4 *param_1)

{
  
  FUN_0042d6c0(this,param_1);
  *(undefined ***)this = &PTR_LAB_004dfed0;
  return this;
}

// ===== 0x430810  FUN_00430810  (422 байт)
void FUN_00430810(void *param_1,undefined4 *param_2)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  uint uVar4;
  uint uVar5;
  int *piVar6;
  int iVar7;
  undefined8 *puVar8;
  undefined8 *puVar9;
  ulonglong uVar10;
  short sVar11;
  short sVar12;
  short sVar13;
  short sVar14;
  ulonglong uVar15;
  short sVar16;
  short sVar17;
  short sVar18;
  short sVar19;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  undefined8 *local_30;
  undefined8 *local_2c;
  int local_28;
  uint local_24;
  uint local_20;
  int local_1c;
  int local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0048af38;
  local_10 = ExceptionList;
  local_30 = (undefined8 *)&stack0xffffff80;
  local_8 = 0;
  FUN_00416ab0(&local_50,param_2);
  local_30 = (undefined8 *)&stack0xffffff80;
  local_8._0_1_ = 1;
  FUN_00416ab0(&local_44,*(undefined4 **)(local_14 + 8));
  local_8._0_1_ = 2;
  piVar6 = (int *)FUN_00423d20(*(int *)(local_14 + 4));
  (**(code **)(**(int **)(local_14 + 8) + 0x10))();
  local_70 = *piVar6;
  local_6c = piVar6[1];
  local_68 = local_70 + local_38;
  local_64 = local_6c + local_34;
  FUN_00419a00(param_1,&local_60,&local_70);
  local_24 = local_58 - local_60;
  local_18 = local_48 + local_24 * -2;
  local_1c = local_3c + local_24 * -2;
  local_2c = (undefined8 *)(local_4c + local_48 * local_5c + local_60 * 2);
  local_30 = (undefined8 *)(local_40 + local_3c * (local_5c - piVar6[1]) + (local_60 - *piVar6) * 2)
  ;
  local_20 = local_24 & 7;
  local_24 = local_24 >> 3;
  local_28 = local_54 - local_5c;
  puVar9 = local_2c;
  puVar8 = local_30;
  for (iVar7 = local_28; uVar4 = local_24, iVar7 != 0; iVar7 = iVar7 + -1) {
    for (; uVar5 = local_20, uVar4 != 0; uVar4 = uVar4 - 1) {
      uVar1 = *puVar8;
      uVar2 = puVar8[1];
      uVar3 = *puVar9;
      sVar11 = (short)uVar1;
      sVar12 = (short)((ulonglong)uVar1 >> 0x10);
      sVar13 = (short)((ulonglong)uVar1 >> 0x20);
      sVar14 = (short)((ulonglong)uVar1 >> 0x30);
      uVar1 = puVar9[1];
      sVar16 = (short)uVar2;
      sVar17 = (short)((ulonglong)uVar2 >> 0x10);
      sVar18 = (short)((ulonglong)uVar2 >> 0x20);
      sVar19 = (short)((ulonglong)uVar2 >> 0x30);
      uVar10 = CONCAT26((short)((ulonglong)uVar3 >> 0x30) - sVar14,
                        CONCAT24((short)((ulonglong)uVar3 >> 0x20) - sVar13,
                                 CONCAT22((short)((ulonglong)uVar3 >> 0x10) - sVar12,
                                          (short)uVar3 - sVar11))) &
               CONCAT26(-(ushort)(sVar14 == 0),
                        CONCAT24(-(ushort)(sVar13 == 0),
                                 CONCAT22(-(ushort)(sVar12 == 0),-(ushort)(sVar11 == 0))));
      uVar15 = CONCAT26((short)((ulonglong)uVar1 >> 0x30) - sVar19,
                        CONCAT24((short)((ulonglong)uVar1 >> 0x20) - sVar18,
                                 CONCAT22((short)((ulonglong)uVar1 >> 0x10) - sVar17,
                                          (short)uVar1 - sVar16))) &
               CONCAT26(-(ushort)(sVar19 == 0),
                        CONCAT24(-(ushort)(sVar18 == 0),
                                 CONCAT22(-(ushort)(sVar17 == 0),-(ushort)(sVar16 == 0))));
      puVar8 = puVar8 + 2;
      *puVar9 = CONCAT26((short)(uVar10 >> 0x30) + sVar14,
                         CONCAT24((short)(uVar10 >> 0x20) + sVar13,
                                  CONCAT22((short)(uVar10 >> 0x10) + sVar12,(short)uVar10 + sVar11))
                        );
      puVar9[1] = CONCAT26((short)(uVar15 >> 0x30) + sVar19,
                           CONCAT24((short)(uVar15 >> 0x20) + sVar18,
                                    CONCAT22((short)(uVar15 >> 0x10) + sVar17,(short)uVar15 + sVar16
                                            )));
      puVar9 = puVar9 + 2;
    }
    for (; uVar5 != 0; uVar5 = uVar5 - 1) {
      puVar8 = (undefined8 *)((int)puVar8 + 2);
      puVar9 = (undefined8 *)((int)puVar9 + 2);
    }
    puVar8 = (undefined8 *)((int)puVar8 + local_1c);
    puVar9 = (undefined8 *)((int)puVar9 + local_18);
  }
  local_8._0_1_ = 1;
  FUN_00416b20(&local_44);
  local_8 = (uint)local_8._1_3_ << 8;
  FUN_00416b20(&local_50);
  return;
}

// ===== 0x4309c0  FUN_004309c0  (53 байт)
void FUN_004309c0(void)

{
  undefined4 local_10;
  
  local_10 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_4f8030);
}

// ===== 0x430a00  FUN_00430a00  (128 байт)
void __fastcall FUN_00430a00(int param_1)

{
  int *piVar1;
  int *local_10;
  
  local_10 = (int *)&stack0xffffffe0;
  piVar1 = FUN_00418f60((int *)&local_10,*(int **)(param_1 + 8),7);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if (*(int **)(param_1 + 8) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 8) + 4))();
  }
  *(int *)(param_1 + 8) = *piVar1;
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  return;
}

// ===== 0x430a80  FUN_00430a80  (79 байт)
undefined4 * __thiscall FUN_00430a80(void *this,undefined4 *param_1)

{
  
  FUN_0042d6c0(this,param_1);
  *(undefined ***)this = &PTR_LAB_004dfef8;
  return this;
}

// ===== 0x430ad0  FUN_00430ad0  (562 байт)
void __thiscall FUN_00430ad0(void *this,undefined4 param_1,undefined4 *param_2)

{
  int *piVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  ushort *puVar6;
  int iVar7;
  uint uVar8;
  ushort *puVar9;
  void *unaff_retaddr;
  int iStack_58;
  int iStack_50;
  undefined1 *local_4c;
  int iStack_48;
  int iStack_44;
  int iStack_40;
  int local_3c;
  int *piStack_38;
  int local_34;
  int iStack_30;
  int *piStack_2c;
  int local_28;
  int iStack_24;
  int iStack_20;
  int iStack_1c;
  int iStack_18;
  int iStack_14;
  void *pvStack_10;
  
  local_4c = &stack0xffffff94;
  FUN_00416ab0(&local_28,param_2);
  local_4c = &stack0xffffff94;
  local_4._0_1_ = 1;
  FUN_00416ab0(&local_34,*(undefined4 **)((int)this + 8));
  piVar1 = (int *)FUN_00423d20(*(int *)((int)this + 4));
  (**(code **)(**(int **)((int)this + 8) + 0x10))();
  iStack_50 = *piVar1;
  local_4c = (undefined1 *)piVar1[1];
  iStack_48 = iStack_50 + iStack_40;
  iStack_44 = (int)local_4c + local_3c;
  FUN_00419a00(unaff_retaddr,&iStack_20,&iStack_50);
  iStack_18 = iStack_18 - iStack_20;
  iStack_58 = iStack_14 - iStack_1c;
  if ((iStack_18 != 0) && (iStack_58 != 0)) {
    iVar7 = piVar1[1];
    iStack_50 = iStack_20 - *piVar1;
    iVar5 = iStack_24 * iStack_1c;
    uVar2 = (**(code **)(*piStack_2c + 0x14))();
    uVar3 = FUN_00416740(uVar2);
    iVar7 = iStack_30 * (iStack_1c - iVar7);
    puVar9 = (ushort *)(uVar3 * iStack_20 + iVar5 + local_28);
    uVar2 = (**(code **)(*piStack_38 + 0x14))();
    uVar3 = FUN_00416740(uVar2);
    puVar6 = (ushort *)(uVar3 * iStack_50 + iVar7 + local_34);
    iStack_50 = iStack_30 + iStack_18 * -2;
    iVar7 = iStack_18;
    do {
      do {
        uVar3 = (uint)*puVar6;
        uVar8 = (uint)(*puVar6 >> 0xc);
        if (uVar8 != 0) {
          uVar4 = (uVar3 & 0xf00) << 2 | uVar3 & 0xf;
          if (uVar8 == 0xf) {
            *puVar9 = (ushort)(uVar4 << 1) | (ushort)((uVar3 & 0xf0) << 2);
          }
          else {
            *puVar9 = (ushort)(((*puVar9 & 0x3e0) * (uVar8 ^ 0xf) + (uVar3 & 0xf0) * 0x40 & 0x3e00 |
                               (*puVar9 & 0x7c1f) * (uVar8 ^ 0xf) + uVar4 * 0x20 & 0x7c1f0) >> 4);
          }
        }
        puVar9 = puVar9 + 1;
        puVar6 = puVar6 + 1;
        iVar7 = iVar7 + -1;
      } while (iVar7 != 0);
      puVar9 = (ushort *)((int)puVar9 + iStack_24 + iStack_18 * -2);
      puVar6 = (ushort *)((int)puVar6 + iStack_50);
      iStack_58 = iStack_58 + -1;
      iVar7 = iStack_18;
    } while (iStack_58 != 0);
  }
  puStack_8._0_1_ = 1;
  FUN_00416b20((int *)&piStack_38);
  FUN_00416b20((int *)&piStack_2c);
  return;
}

// ===== 0x430d10  FUN_00430d10  (53 байт)
void FUN_00430d10(void)

{
  undefined4 local_10;
  
  local_10 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_4f8030);
}

// ===== 0x430d50  FUN_00430d50  (141 байт)
void __fastcall FUN_00430d50(int *param_1)

{
  int iVar1;
  int *piVar2;
  int *piStack_10;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  piStack_10 = param_1;
  iVar1 = (**(code **)(*(int *)param_1[2] + 0x14))();
  if (iVar1 != 9) {
    piStack_10 = (int *)&stack0xffffffe0;
    piVar2 = FUN_00418f60((int *)&piStack_10,(int *)param_1[2],9);
    uStack_4 = 0;
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    if ((int *)param_1[2] != (int *)0x0) {
      (**(code **)(*(int *)param_1[2] + 4))();
    }
    param_1[2] = *piVar2;
    uStack_4 = 0xffffffff;
    if (piStack_10 != (int *)0x0) {
      (**(code **)(*piStack_10 + 4))();
    }
  }
  return;
}

// ===== 0x430de0  FUN_00430de0  (79 байт)
undefined4 * __thiscall FUN_00430de0(void *this,undefined4 *param_1)

{
  
  FUN_0042d6c0(this,param_1);
  *(undefined ***)this = &PTR_LAB_004dff20;
  return this;
}

// ===== 0x430e30  FUN_00430e30  (679 байт)
void FUN_00430e30(void *param_1,undefined4 *param_2)

{
  ulonglong uVar1;
  int *piVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  ulonglong *puVar8;
  ulonglong *puVar9;
  ulonglong uVar10;
  undefined8 uVar11;
  ulonglong uVar12;
  ulonglong uVar13;
  short sVar14;
  short sVar16;
  short sVar17;
  ulonglong uVar15;
  short sVar18;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  ulonglong *local_30;
  ulonglong *local_2c;
  int local_28;
  uint local_24;
  uint local_20;
  int local_1c;
  int local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0048b058;
  local_10 = ExceptionList;
  local_30 = (ulonglong *)&stack0xffffff80;
  local_8 = 0;
  FUN_00416ab0(&local_50,param_2);
  local_30 = (ulonglong *)&stack0xffffff80;
  local_8._0_1_ = 1;
  FUN_00416ab0(&local_44,*(undefined4 **)(local_14 + 8));
  local_8._0_1_ = 2;
  piVar2 = (int *)FUN_00423d20(*(int *)(local_14 + 4));
  (**(code **)(**(int **)(local_14 + 8) + 0x10))();
  local_70 = *piVar2;
  local_6c = piVar2[1];
  local_68 = local_70 + local_38;
  local_64 = local_6c + local_34;
  FUN_00419a00(param_1,&local_60,&local_70);
  local_20 = local_58 - local_60;
  local_18 = local_48 + local_20 * -2;
  local_1c = local_3c + local_20 * -2;
  local_2c = (ulonglong *)(local_4c + local_48 * local_5c + local_60 * 2);
  local_30 = (ulonglong *)(local_40 + local_3c * (local_5c - piVar2[1]) + (local_60 - *piVar2) * 2);
  local_24 = local_20 & 3;
  local_20 = local_20 >> 2;
  local_28 = local_54 - local_5c;
  puVar9 = local_2c;
  puVar8 = local_30;
  for (iVar7 = local_28; uVar6 = local_24, iVar7 != 0; iVar7 = iVar7 + -1) {
    while( true ) {
      for (; uVar6 != 0; uVar6 = uVar6 - 1) {
        uVar3 = (uint)(ushort)*puVar8;
        uVar4 = (uint)(ushort)((ushort)*puVar8 >> 0xc);
        if (uVar4 != 0) {
          iVar5 = (~uVar4 & 0xf) + 1;
          *(short *)puVar9 =
               (short)((((ushort)*puVar9 & 0x3e0) * iVar5 + (uVar3 & 0xf0) * 0x40 & 0x3e00 |
                       ((ushort)*puVar9 & 0x7c1f) * iVar5 +
                       ((uVar3 & 0xf00) << 7 | (uVar3 & 0xf) << 5) & 0x7c1f0) >> 4);
        }
        puVar8 = (ulonglong *)((int)puVar8 + 2);
        puVar9 = (ulonglong *)((int)puVar9 + 2);
      }
      uVar6 = local_20;
      if (local_20 != 0) break;
      puVar8 = (ulonglong *)((int)puVar8 + local_1c);
      puVar9 = (ulonglong *)((int)puVar9 + local_18);
      iVar7 = iVar7 + -1;
      uVar6 = local_24;
      if (iVar7 == 0) goto LAB_004310b6;
    }
    do {
      uVar1 = *puVar8;
      uVar12 = *puVar9;
      uVar15 = ~uVar1 & 0xf000f000f000f000;
      sVar14 = ((ushort)uVar15 >> 0xc) + 1;
      sVar16 = ((ushort)(uVar15 >> 0x10) >> 0xc) + 1;
      sVar17 = ((ushort)(uVar15 >> 0x20) >> 0xc) + 1;
      sVar18 = (ushort)(uVar15 >> 0x3c) + 1;
      uVar15 = uVar12 & 0x7c007c007c007c00;
      uVar10 = uVar1 & 0xf000f000f000f00;
      uVar15 = psllw(CONCAT26(((ushort)((ushort)(uVar15 >> 0x3a) * sVar18) >> 4) +
                              (ushort)(uVar10 >> 0x37),
                              CONCAT24(((ushort)(((ushort)(uVar15 >> 0x20) >> 10) * sVar17) >> 4) +
                                       ((ushort)(uVar10 >> 0x20) >> 7),
                                       CONCAT22(((ushort)(((ushort)(uVar15 >> 0x10) >> 10) * sVar16)
                                                >> 4) + ((ushort)(uVar10 >> 0x10) >> 7),
                                                ((ushort)(((ushort)uVar15 >> 10) * sVar14) >> 4) +
                                                ((ushort)uVar10 >> 7)))),10);
      uVar10 = uVar12 & 0x3e003e003e003e0;
      uVar13 = uVar1 & 0xf000f000f000f0;
      uVar10 = psllw(CONCAT26(((ushort)((ushort)(uVar10 >> 0x35) * sVar18) >> 4) +
                              (ushort)(uVar13 >> 0x33),
                              CONCAT24(((ushort)(((ushort)(uVar10 >> 0x20) >> 5) * sVar17) >> 4) +
                                       ((ushort)(uVar13 >> 0x20) >> 3),
                                       CONCAT22(((ushort)(((ushort)(uVar10 >> 0x10) >> 5) * sVar16)
                                                >> 4) + ((ushort)(uVar13 >> 0x10) >> 3),
                                                ((ushort)(((ushort)uVar10 >> 5) * sVar14) >> 4) +
                                                ((ushort)uVar13 >> 3)))),5);
      uVar12 = uVar12 & 0x1f001f001f001f;
      uVar11 = psllw(uVar1 & 0xf000f000f000f,1);
      *puVar9 = uVar15 | uVar10 |
                CONCAT26((short)((ulonglong)uVar11 >> 0x30) +
                         ((ushort)((short)(uVar12 >> 0x30) * sVar18) >> 4),
                         CONCAT24((short)((ulonglong)uVar11 >> 0x20) +
                                  ((ushort)((short)(uVar12 >> 0x20) * sVar17) >> 4),
                                  CONCAT22((short)((ulonglong)uVar11 >> 0x10) +
                                           ((ushort)((short)(uVar12 >> 0x10) * sVar16) >> 4),
                                           (short)uVar11 + ((ushort)((short)uVar12 * sVar14) >> 4)))
                        );
      puVar8 = puVar8 + 1;
      puVar9 = puVar9 + 1;
      uVar6 = uVar6 - 1;
    } while (uVar6 != 0);
    puVar8 = (ulonglong *)((int)puVar8 + local_1c);
    puVar9 = (ulonglong *)((int)puVar9 + local_18);
  }
LAB_004310b6:
  local_8._0_1_ = 1;
  FUN_00416b20(&local_44);
  local_8 = (uint)local_8._1_3_ << 8;
  FUN_00416b20(&local_50);
  return;
}

// ===== 0x4310f0  FUN_004310f0  (53 байт)
void FUN_004310f0(void)

{
  undefined4 local_10;
  
  local_10 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_4f8030);
}

// ===== 0x431130  FUN_00431130  (141 байт)
void __fastcall FUN_00431130(int *param_1)

{
  int iVar1;
  int *piVar2;
  int *piStack_10;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  piStack_10 = param_1;
  iVar1 = (**(code **)(*(int *)param_1[2] + 0x14))();
  if (iVar1 != 9) {
    piStack_10 = (int *)&stack0xffffffe0;
    piVar2 = FUN_00418f60((int *)&piStack_10,(int *)param_1[2],9);
    uStack_4 = 0;
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    if ((int *)param_1[2] != (int *)0x0) {
      (**(code **)(*(int *)param_1[2] + 4))();
    }
    param_1[2] = *piVar2;
    uStack_4 = 0xffffffff;
    if (piStack_10 != (int *)0x0) {
      (**(code **)(*piStack_10 + 4))();
    }
  }
  return;
}

// ===== 0x4311c0  FUN_004311c0  (79 байт)
undefined4 * __thiscall FUN_004311c0(void *this,undefined4 *param_1)

{
  
  FUN_0042d6c0(this,param_1);
  *(undefined ***)this = &PTR_LAB_004dff80;
  return this;
}

// ===== 0x431210  FUN_00431210  (753 байт)
void __thiscall FUN_00431210(void *this,undefined4 param_1,undefined4 *param_2)

{
  byte bVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  undefined4 uVar5;
  uint uVar6;
  byte *pbVar7;
  ushort *puVar8;
  int iVar9;
  ushort *puVar10;
  void *unaff_retaddr;
  int iStack_6c;
  int iStack_68;
  undefined1 *puStack_64;
  int iStack_60;
  int iStack_5c;
  int iStack_58;
  int iStack_54;
  int iStack_50;
  undefined1 *local_4c;
  int local_48;
  int *piStack_44;
  int local_40;
  int iStack_3c;
  int *piStack_38;
  int local_34;
  int iStack_30;
  int *piStack_2c;
  int local_28;
  int iStack_24;
  int iStack_20;
  int iStack_1c;
  int iStack_18;
  int iStack_14;
  void *pvStack_10;
  
  local_4c = &stack0xffffff80;
  FUN_00416ab0(&local_28,param_2);
  local_4c = &stack0xffffff80;
  local_4._0_1_ = 1;
  FUN_00416ab0(&local_34,*(undefined4 **)((int)this + 8));
  local_4c = &stack0xffffff80;
  local_4._0_1_ = 2;
  FUN_00416ab0(&local_40,*(undefined4 **)((int)this + 0xc));
  piVar3 = (int *)FUN_00423d20(*(int *)((int)this + 4));
  (**(code **)(**(int **)((int)this + 8) + 0x10))();
  iStack_6c = *piVar3;
  iStack_68 = piVar3[1];
  puStack_64 = local_4c + iStack_6c;
  iStack_60 = iStack_68 + local_48;
  FUN_00419a00(unaff_retaddr,&iStack_20,&iStack_6c);
  iVar4 = iStack_14 - iStack_1c;
  iStack_5c = iStack_18 - iStack_20;
  iStack_58 = iStack_24 + iStack_5c * -2;
  iStack_54 = iStack_30 + iStack_5c * -2;
  iStack_50 = iStack_3c - iStack_5c;
  iVar2 = piVar3[1];
  iStack_6c = iStack_20 - *piVar3;
  uVar5 = (**(code **)(*piStack_2c + 0x14))();
  uVar6 = FUN_00416740(uVar5);
  puVar10 = (ushort *)(uVar6 * iStack_20 + iStack_24 * iStack_1c + local_28);
  uVar5 = (**(code **)(*piStack_38 + 0x14))();
  uVar6 = FUN_00416740(uVar5);
  puVar8 = (ushort *)(uVar6 * iStack_6c + iStack_30 * (iStack_1c - iVar2) + local_34);
  uVar5 = (**(code **)(*piStack_44 + 0x14))();
  uVar6 = FUN_00416740(uVar5);
  pbVar7 = (byte *)(uVar6 * iStack_6c + iStack_3c * (iStack_1c - iVar2) + local_40);
  while (iVar2 = iStack_5c, iVar4 != 0) {
    for (; iVar2 != 0; iVar2 = iVar2 + -1) {
      bVar1 = *pbVar7;
      if (bVar1 != 0) {
        if (bVar1 == 0xff) {
          *puVar10 = *puVar8;
        }
        else {
          iVar9 = 0x1f - (uint)(bVar1 >> 3);
          *puVar10 = (ushort)(((*puVar10 & 0x3e0) * iVar9 + (*puVar8 & 0x3e0) * 0x20 & 0x7c00 |
                              (*puVar10 & 0x7c1f) * iVar9 + (*puVar8 & 0x7c1f) * 0x20 & 0xf83e0) >>
                             5);
        }
      }
      pbVar7 = pbVar7 + 1;
      puVar10 = puVar10 + 1;
      puVar8 = puVar8 + 1;
    }
    pbVar7 = pbVar7 + iStack_50;
    puVar10 = (ushort *)((int)puVar10 + iStack_58);
    puVar8 = (ushort *)((int)puVar8 + iStack_54);
    iVar4 = iVar4 + -1;
    iStack_6c = iVar4;
  }
  puStack_8._0_1_ = 2;
  FUN_00416b20((int *)&piStack_44);
  puStack_8._0_1_ = 1;
  FUN_00416b20((int *)&piStack_38);
  FUN_00416b20((int *)&piStack_2c);
  return;
}

// ===== 0x431510  FUN_00431510  (53 байт)
void FUN_00431510(void)

{
  undefined4 local_10;
  
  local_10 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_4f8030);
}

// ===== 0x431550  FUN_00431550  (215 байт)
void __fastcall FUN_00431550(int param_1)

{
  int *piVar1;
  int *local_14;
  int *piStack_10;
  
  local_14 = (int *)&stack0xffffffdc;
  piVar1 = FUN_00418f60((int *)&local_14,*(int **)(param_1 + 8),0x11);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if (*(int **)(param_1 + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0xc) + 4))();
  }
  *(int *)(param_1 + 0xc) = *piVar1;
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  piStack_10 = (int *)&stack0xffffffdc;
  piVar1 = FUN_00418f60((int *)&piStack_10,*(int **)(param_1 + 8),8);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if (*(int **)(param_1 + 8) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 8) + 4))();
  }
  *(int *)(param_1 + 8) = *piVar1;
  if (piStack_10 != (int *)0x0) {
    (**(code **)(*piStack_10 + 4))();
  }
  return;
}

// ===== 0x431630  FUN_00431630  (86 байт)
undefined4 * __thiscall FUN_00431630(void *this,undefined4 *param_1)

{
  
  FUN_0042d6c0(this,param_1);
  *(undefined ***)this = &PTR_LAB_004dffa8;
  *(undefined4 *)((int)this + 0xc) = 0;
  return this;
}

// ===== 0x431690  FUN_00431690  (649 байт)
void FUN_00431690(void *param_1,undefined4 *param_2)

{
  undefined8 uVar1;
  ushort uVar2;
  ushort uVar3;
  int *piVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  uint *puVar9;
  short *psVar10;
  ulonglong *puVar11;
  ulonglong *puVar12;
  byte bVar14;
  short sVar13;
  short sVar15;
  short sVar16;
  short sVar17;
  ulonglong uVar18;
  ulonglong uVar19;
  ulonglong uVar20;
  int local_84;
  int local_80;
  int local_7c;
  int local_78;
  int local_74;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  short *local_38;
  ulonglong *local_34;
  uint *local_30;
  int local_2c;
  uint local_28;
  uint local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0048b180;
  local_10 = ExceptionList;
  local_38 = (short *)&stack0xffffff6c;
  local_8 = 0;
  FUN_00416ab0(&local_64,param_2);
  local_38 = (short *)&stack0xffffff6c;
  local_8._0_1_ = 1;
  FUN_00416ab0(&local_4c,*(undefined4 **)(local_14 + 8));
  local_38 = (short *)&stack0xffffff6c;
  local_8._0_1_ = 2;
  FUN_00416ab0(&local_58,*(undefined4 **)(local_14 + 0xc));
  local_8._0_1_ = 3;
  piVar4 = (int *)FUN_00423d20(*(int *)(local_14 + 4));
  (**(code **)(**(int **)(local_14 + 8) + 0x10))();
  local_84 = *piVar4;
  local_80 = piVar4[1];
  local_7c = local_84 + local_40;
  local_78 = local_80 + local_3c;
  FUN_00419a00(param_1,&local_74,&local_84);
  local_24 = local_6c - local_74;
  local_1c = local_5c + local_24 * -2;
  local_20 = local_44 + local_24 * -2;
  local_18 = local_50 - local_24;
  local_34 = (ulonglong *)(local_60 + local_5c * local_70 + local_74 * 2);
  local_38 = (short *)(local_48 + local_44 * (local_70 - piVar4[1]) + (local_74 - *piVar4) * 2);
  local_30 = (uint *)(local_50 * (local_70 - piVar4[1]) + local_54 + (local_74 - *piVar4));
  local_28 = local_24 & 3;
  local_24 = local_24 >> 2;
  local_2c = local_68 - local_70;
  puVar11 = local_34;
  psVar10 = local_38;
  puVar9 = local_30;
  for (iVar7 = local_2c; uVar6 = local_28, iVar7 != 0; iVar7 = iVar7 + -1) {
    while( true ) {
      for (; uVar6 != 0; uVar6 = uVar6 - 1) {
        bVar14 = (byte)*puVar9;
        if (bVar14 != 0) {
          if (bVar14 == 0xff) {
            *(short *)puVar11 = *psVar10;
          }
          else {
            iVar8 = 0x1f - (uint)(bVar14 >> 3);
            *(short *)puVar11 =
                 (short)((((ushort)*puVar11 & 0x7c1f) * iVar8 & 0xf83e0 |
                         ((ushort)*puVar11 & 0x3e0) * iVar8 & 0x7c00) >> 5) + *psVar10;
          }
        }
        psVar10 = psVar10 + 1;
        puVar11 = (ulonglong *)((int)puVar11 + 2);
        puVar9 = (uint *)((int)puVar9 + 1);
      }
      uVar6 = local_24;
      if (local_24 != 0) break;
      psVar10 = (short *)((int)psVar10 + local_20);
      puVar11 = (ulonglong *)((int)puVar11 + local_1c);
      puVar9 = (uint *)((int)puVar9 + local_18);
      iVar7 = iVar7 + -1;
      uVar6 = local_28;
      if (iVar7 == 0) goto LAB_004318f1;
    }
    do {
      uVar5 = ~*puVar9;
      uVar2 = (ushort)(((uint7)(byte)(uVar5 >> 0x18) << 0x30) >> 0x28);
      uVar3 = (ushort)(CONCAT25(uVar2,CONCAT14((char)(uVar5 >> 0x10),uVar5)) >> 0x20);
      bVar14 = (byte)(uVar5 >> 8);
      uVar19 = *puVar11;
      uVar1 = *(undefined8 *)psVar10;
      uVar20 = uVar19 & 0x1f001f001f001f;
      uVar18 = uVar19 & 0x7c007c007c007c00;
      uVar19 = uVar19 & 0x3e003e003e003e0;
      sVar13 = (ushort)(byte)uVar5 + (ushort)(byte)((byte)uVar5 >> 7);
      sVar15 = (ushort)bVar14 + (ushort)(bVar14 >> 7);
      sVar16 = uVar3 + (uVar3 >> 7);
      sVar17 = (uVar2 >> 8) - ((short)uVar2 >> 0xf);
      puVar9 = puVar9 + 1;
      psVar10 = psVar10 + 4;
      puVar12 = puVar11 + 1;
      uVar19 = CONCAT26((ushort)(uVar18 >> 0x38) * sVar17,
                        CONCAT24(((ushort)(uVar18 >> 0x20) >> 8) * sVar16,
                                 CONCAT22(((ushort)(uVar18 >> 0x10) >> 8) * sVar15,
                                          ((ushort)uVar18 >> 8) * sVar13))) & 0x7c007c007c007c00 |
               CONCAT26((ushort)((ushort)(uVar19 >> 0x35) * sVar17) >> 3,
                        CONCAT24((ushort)(((ushort)(uVar19 >> 0x20) >> 5) * sVar16) >> 3,
                                 CONCAT22((ushort)(((ushort)(uVar19 >> 0x10) >> 5) * sVar15) >> 3,
                                          (ushort)(((ushort)uVar19 >> 5) * sVar13) >> 3))) &
               0x3e003e003e003e0 |
               CONCAT26((ushort)((short)(uVar20 >> 0x30) * sVar17) >> 8,
                        CONCAT24((ushort)((short)(uVar20 >> 0x20) * sVar16) >> 8,
                                 CONCAT22((ushort)((short)(uVar20 >> 0x10) * sVar15) >> 8,
                                          (ushort)((short)uVar20 * sVar13) >> 8))) &
               0x1f001f001f001f;
      *puVar11 = CONCAT26((short)(uVar19 >> 0x30) + (short)((ulonglong)uVar1 >> 0x30),
                          CONCAT24((short)(uVar19 >> 0x20) + (short)((ulonglong)uVar1 >> 0x20),
                                   CONCAT22((short)(uVar19 >> 0x10) +
                                            (short)((ulonglong)uVar1 >> 0x10),
                                            (short)uVar19 + (short)uVar1)));
      uVar6 = uVar6 - 1;
      puVar11 = puVar12;
    } while (uVar6 != 0);
    psVar10 = (short *)((int)psVar10 + local_20);
    puVar11 = (ulonglong *)((int)puVar12 + local_1c);
    puVar9 = (uint *)((int)puVar9 + local_18);
  }
LAB_004318f1:
  local_8._0_1_ = 2;
  FUN_00416b20(&local_58);
  local_8._0_1_ = 1;
  FUN_00416b20(&local_4c);
  local_8 = (uint)local_8._1_3_ << 8;
  FUN_00416b20(&local_64);
  return;
}

// ===== 0x431930  FUN_00431930  (53 байт)
void FUN_00431930(void)

{
  undefined4 local_10;
  
  local_10 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_4f8030);
}

// ===== 0x431970  FUN_00431970  (215 байт)
void __fastcall FUN_00431970(int param_1)

{
  int *piVar1;
  int *local_14;
  int *piStack_10;
  
  local_14 = (int *)&stack0xffffffdc;
  piVar1 = FUN_00418f60((int *)&local_14,*(int **)(param_1 + 8),0x11);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if (*(int **)(param_1 + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0xc) + 4))();
  }
  *(int *)(param_1 + 0xc) = *piVar1;
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  piStack_10 = (int *)&stack0xffffffdc;
  piVar1 = FUN_00418f60((int *)&piStack_10,*(int **)(param_1 + 8),8);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if (*(int **)(param_1 + 8) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 8) + 4))();
  }
  *(int *)(param_1 + 8) = *piVar1;
  if (piStack_10 != (int *)0x0) {
    (**(code **)(*piStack_10 + 4))();
  }
  return;
}

// ===== 0x431a50  FUN_00431a50  (86 байт)
undefined4 * __thiscall FUN_00431a50(void *this,undefined4 *param_1)

{
  
  FUN_0042d6c0(this,param_1);
  *(undefined ***)this = &PTR_LAB_004dffd0;
  *(undefined4 *)((int)this + 0xc) = 0;
  return this;
}

// ===== 0x431ab0  FUN_00431ab0  (412 байт)
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_00431ab0(void *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int *piVar7;
  uint uVar8;
  undefined4 *puVar9;
  undefined4 *puVar10;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  undefined4 *local_30;
  undefined4 *local_2c;
  uint local_28;
  uint local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_0048b208;
  local_10 = ExceptionList;
  local_30 = (undefined4 *)&stack0xffffff80;
  local_8 = 0;
  FUN_00416ab0(&local_50,param_2);
  local_30 = (undefined4 *)&stack0xffffff80;
  local_8._0_1_ = 1;
  FUN_00416ab0(&local_44,*(undefined4 **)(local_14 + 8));
  local_8 = CONCAT31(local_8._1_3_,2);
  piVar7 = (int *)FUN_00423d20(*(int *)(local_14 + 4));
  (**(code **)(**(int **)(local_14 + 8) + 0x10))();
  local_70 = *piVar7;
  local_6c = piVar7[1];
  local_68 = local_70 + local_38;
  local_64 = local_6c + local_34;
  FUN_00419a00(param_1,&local_60,&local_70);
  uVar8 = local_58 - local_60;
  local_18 = local_54 - local_5c;
  if ((local_18 != 0) && (uVar8 != 0)) {
    local_1c = local_48 - uVar8;
    local_20 = local_3c - uVar8;
    local_2c = (undefined4 *)(local_48 * local_5c + local_4c + local_60);
    local_30 = (undefined4 *)(local_3c * (local_5c - piVar7[1]) + local_40 + (local_60 - *piVar7));
    local_28 = uVar8 >> 5;
    local_24 = uVar8 & 0x1f;
    uVar5 = local_28;
    puVar9 = local_30;
    puVar10 = local_2c;
    iVar6 = local_18;
    do {
      for (; local_18 = iVar6, uVar4 = uVar8 & 0x1f, uVar5 != 0; uVar5 = uVar5 - 1) {
        uVar1 = puVar9[2];
        uVar2 = puVar9[1];
        uVar3 = *puVar9;
        puVar10[3] = puVar9[3];
        puVar10[2] = uVar1;
        puVar10[1] = uVar2;
        *puVar10 = uVar3;
        uVar1 = puVar9[6];
        uVar2 = puVar9[5];
        uVar3 = puVar9[4];
        puVar10[7] = puVar9[7];
        puVar10[6] = uVar1;
        puVar10[5] = uVar2;
        puVar10[4] = uVar3;
        puVar9 = puVar9 + 8;
        puVar10 = puVar10 + 8;
        iVar6 = local_18;
      }
      for (; uVar4 != 0; uVar4 = uVar4 - 1) {
        *(undefined1 *)puVar10 = *(undefined1 *)puVar9;
        puVar9 = (undefined4 *)((int)puVar9 + 1);
        puVar10 = (undefined4 *)((int)puVar10 + 1);
      }
      puVar9 = (undefined4 *)((int)puVar9 + (local_3c - uVar8));
      puVar10 = (undefined4 *)((int)puVar10 + (local_48 - uVar8));
      uVar5 = local_28;
      iVar6 = local_18 + -1;
    } while (local_18 + -1 != 0);
  }
                    /* WARNING: Ignoring partial resolution of indirect */
  local_8._0_1_ = 1;
  FUN_00416b20(&local_44);
                    /* WARNING: Ignoring partial resolution of indirect */
  local_8._0_1_ = 0;
  FUN_00416b20(&local_50);
  return;
}

// ===== 0x431c50  FUN_00431c50  (53 байт)
void FUN_00431c50(void)

{
  undefined4 local_10;
  
  local_10 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_4f8030);
}

// ===== 0x431c90  FUN_00431c90  (141 байт)
void __fastcall FUN_00431c90(int *param_1)

{
  int iVar1;
  int *piVar2;
  int *piStack_10;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  piStack_10 = param_1;
  iVar1 = (**(code **)(*(int *)param_1[2] + 0x14))();
  if (iVar1 != 0xf) {
    piStack_10 = (int *)&stack0xffffffe0;
    piVar2 = FUN_00418f60((int *)&piStack_10,(int *)param_1[2],0xf);
    uStack_4 = 0;
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    if ((int *)param_1[2] != (int *)0x0) {
      (**(code **)(*(int *)param_1[2] + 4))();
    }
    param_1[2] = *piVar2;
    uStack_4 = 0xffffffff;
    if (piStack_10 != (int *)0x0) {
      (**(code **)(*piStack_10 + 4))();
    }
  }
  return;
}

// ===== 0x431d20  FUN_00431d20  (79 байт)
undefined4 * __thiscall FUN_00431d20(void *this,undefined4 *param_1)

{
  
  FUN_0042d6c0(this,param_1);
  *(undefined ***)this = &PTR_LAB_004dfff8;
  return this;
}

// ===== 0x431d70  FUN_00431d70  (430 байт)
void FUN_00431d70(void *param_1,undefined4 *param_2)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  uint uVar8;
  int *piVar9;
  uint uVar10;
  int iVar11;
  undefined8 *puVar12;
  undefined8 *puVar13;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  undefined8 *local_30;
  undefined8 *local_2c;
  int local_28;
  uint local_24;
  uint local_20;
  int local_1c;
  int local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_0048b298;
  local_10 = ExceptionList;
  local_30 = (undefined8 *)&stack0xffffff80;
  local_8 = 0;
  FUN_00416ab0(&local_50,param_2);
  local_30 = (undefined8 *)&stack0xffffff80;
  local_8._0_1_ = 1;
  FUN_00416ab0(&local_44,*(undefined4 **)(local_14 + 8));
  local_8._0_1_ = 2;
  piVar9 = (int *)FUN_00423d20(*(int *)(local_14 + 4));
  (**(code **)(**(int **)(local_14 + 8) + 0x10))();
  local_70 = *piVar9;
  local_6c = piVar9[1];
  local_68 = local_70 + local_38;
  local_64 = local_6c + local_34;
  FUN_00419a00(param_1,&local_60,&local_70);
  uVar10 = local_58 - local_60;
  local_28 = local_54 - local_5c;
  if ((local_28 != 0) && (uVar10 != 0)) {
    local_18 = local_48 - uVar10;
    local_1c = local_3c - uVar10;
    local_2c = (undefined8 *)(local_48 * local_5c + local_4c + local_60);
    local_30 = (undefined8 *)(local_3c * (local_5c - piVar9[1]) + local_40 + (local_60 - *piVar9));
    local_20 = uVar10 & 0x3f;
    local_24 = uVar10 >> 6;
    uVar10 = local_24;
    puVar12 = local_30;
    puVar13 = local_2c;
    iVar11 = local_28;
    do {
      for (; uVar8 = local_20, uVar10 != 0; uVar10 = uVar10 - 1) {
        uVar1 = *puVar12;
        uVar2 = puVar12[1];
        uVar3 = puVar12[2];
        uVar4 = puVar12[3];
        uVar5 = puVar12[4];
        uVar6 = puVar12[5];
        uVar7 = puVar12[6];
        puVar13[7] = puVar12[7];
        *puVar13 = uVar1;
        puVar13[1] = uVar2;
        puVar13[2] = uVar3;
        puVar13[3] = uVar4;
        puVar13[4] = uVar5;
        puVar13[5] = uVar6;
        puVar13[6] = uVar7;
        puVar12 = puVar12 + 8;
        puVar13 = puVar13 + 8;
      }
      for (; uVar8 != 0; uVar8 = uVar8 - 1) {
        *(undefined1 *)puVar13 = *(undefined1 *)puVar12;
        puVar12 = (undefined8 *)((int)puVar12 + 1);
        puVar13 = (undefined8 *)((int)puVar13 + 1);
      }
      puVar12 = (undefined8 *)((int)puVar12 + local_1c);
      puVar13 = (undefined8 *)((int)puVar13 + local_18);
      iVar11 = iVar11 + -1;
      uVar10 = local_24;
    } while (iVar11 != 0);
  }
  local_8._0_1_ = 1;
  FUN_00416b20(&local_44);
  local_8 = (uint)local_8._1_3_ << 8;
  FUN_00416b20(&local_50);
  return;
}

// ===== 0x431f20  FUN_00431f20  (53 байт)
void FUN_00431f20(void)

{
  undefined4 local_10;
  
  local_10 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_4f8030);
}

// ===== 0x431f60  FUN_00431f60  (141 байт)
void __fastcall FUN_00431f60(int *param_1)

{
  int iVar1;
  int *piVar2;
  int *piStack_10;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  piStack_10 = param_1;
  iVar1 = (**(code **)(*(int *)param_1[2] + 0x14))();
  if (iVar1 != 0xf) {
    piStack_10 = (int *)&stack0xffffffe0;
    piVar2 = FUN_00418f60((int *)&piStack_10,(int *)param_1[2],0xf);
    uStack_4 = 0;
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    if ((int *)param_1[2] != (int *)0x0) {
      (**(code **)(*(int *)param_1[2] + 4))();
    }
    param_1[2] = *piVar2;
    uStack_4 = 0xffffffff;
    if (piStack_10 != (int *)0x0) {
      (**(code **)(*piStack_10 + 4))();
    }
  }
  return;
}

// ===== 0x431ff0  FUN_00431ff0  (79 байт)
undefined4 * __thiscall FUN_00431ff0(void *this,undefined4 *param_1)

{
  
  FUN_0042d6c0(this,param_1);
  *(undefined ***)this = &PTR_LAB_004e0020;
  return this;
}

// ===== 0x432040  FUN_00432040  (476 байт)
void __thiscall FUN_00432040(void *this,undefined4 param_1,undefined4 *param_2)

{
  int iVar1;
  int *piVar2;
  byte *pbVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  byte *pbVar7;
  void *unaff_retaddr;
  int local_4c;
  int iStack_48;
  int local_44;
  int iStack_40;
  int iStack_3c;
  int local_38;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  int iStack_1c;
  undefined1 *puStack_18;
  int iStack_14;
  void *pvStack_10;
  
  FUN_00416ab0(&local_38,param_2);
  local_4._0_1_ = 1;
  FUN_00416ab0(&local_44,*(undefined4 **)((int)this + 8));
  piVar2 = (int *)FUN_00423d20(*(int *)((int)this + 4));
  (**(code **)(**(int **)((int)this + 8) + 0x10))();
  iStack_20 = *piVar2;
  iStack_1c = piVar2[1];
  puStack_18 = &stack0xffffff8c + iStack_20;
  iStack_14 = iStack_1c + local_4c;
  FUN_00419a00(unaff_retaddr,&iStack_30,&iStack_20);
  iStack_28 = iStack_28 - iStack_30;
  pbVar3 = (byte *)(iStack_40 * (iStack_2c - piVar2[1]) + local_44 + (iStack_30 - *piVar2));
  pbVar7 = (byte *)(iStack_34 * iStack_2c + local_38 + iStack_30);
  for (iStack_24 = iStack_24 - iStack_2c; iVar1 = iStack_28, iStack_24 != 0;
      iStack_24 = iStack_24 + -1) {
    for (; iVar1 != 0; iVar1 = iVar1 + -1) {
      uVar4 = (uint)*pbVar3;
      uVar5 = (uint)(*pbVar3 >> 6);
      if (uVar5 != 0) {
        uVar6 = (uVar4 & 0x30) << 2 | uVar4 & 3;
        if (uVar5 == 3) {
          *pbVar7 = (byte)uVar6 | (char)(uVar4 & 0xc) * '\x02';
        }
        else {
          *pbVar7 = (byte)(((*pbVar7 & 0x1c) * (3 - uVar5) + (uVar4 & 0xc) * 8 & 0x70) >> 2) |
                    (byte)(((*pbVar7 & 0xe3) * (3 - uVar5) + uVar6 * 4 & 0x38c) >> 2);
        }
      }
      pbVar7 = pbVar7 + 1;
      pbVar3 = pbVar3 + 1;
    }
    pbVar7 = pbVar7 + (iStack_34 - iStack_28);
    pbVar3 = pbVar3 + (iStack_40 - iStack_28);
  }
  puStack_8._0_1_ = 1;
  FUN_00416b20(&iStack_48);
  FUN_00416b20(&iStack_3c);
  return;
}

// ===== 0x432230  FUN_00432230  (53 байт)
void FUN_00432230(void)

{
  undefined4 local_10;
  
  local_10 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_4f8030);
}

// ===== 0x432270  FUN_00432270  (141 байт)
void __fastcall FUN_00432270(int *param_1)

{
  int iVar1;
  int *piVar2;
  int *piStack_10;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  piStack_10 = param_1;
  iVar1 = (**(code **)(*(int *)param_1[2] + 0x14))();
  if (iVar1 != 0x10) {
    piStack_10 = (int *)&stack0xffffffe0;
    piVar2 = FUN_00418f60((int *)&piStack_10,(int *)param_1[2],0x10);
    uStack_4 = 0;
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    if ((int *)param_1[2] != (int *)0x0) {
      (**(code **)(*(int *)param_1[2] + 4))();
    }
    param_1[2] = *piVar2;
    uStack_4 = 0xffffffff;
    if (piStack_10 != (int *)0x0) {
      (**(code **)(*piStack_10 + 4))();
    }
  }
  return;
}

// ===== 0x432300  FUN_00432300  (79 байт)
undefined4 * __thiscall FUN_00432300(void *this,undefined4 *param_1)

{
  
  FUN_0042d6c0(this,param_1);
  *(undefined ***)this = &PTR_LAB_004e0048;
  return this;
}

// ===== 0x432350  FUN_00432350  (214 байт)
void __thiscall FUN_00432350(void *this,int *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int *local_18;
  int local_14;
  int local_10;
  
  FUN_00416ab0(&local_18,param_2);
  iVar6 = local_10 * param_1[1];
  iVar7 = *param_1;
  local_4._0_1_ = 1;
  uVar1 = (**(code **)(*local_18 + 0x14))();
  uVar2 = FUN_00416740(uVar1);
  iVar5 = param_1[1];
  puVar3 = (undefined4 *)(uVar2 * iVar7 + iVar6 + local_14);
  if (iVar5 != param_1[3]) {
    iVar7 = param_1[2];
    do {
      iVar6 = *param_1;
      puVar4 = puVar3;
      if (iVar6 != iVar7) {
        do {
          *puVar4 = *(undefined4 *)((int)this + 8);
          iVar7 = param_1[2];
          puVar4 = puVar4 + 1;
          iVar6 = iVar6 + 1;
        } while (iVar6 != iVar7);
      }
      puVar3 = (undefined4 *)((int)puVar3 + local_10);
      iVar5 = iVar5 + 1;
    } while (iVar5 != param_1[3]);
  }
  local_4._0_1_ = 2;
  (**(code **)(*local_18 + 0x1c))();
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  return;
}

// ===== 0x432430  FUN_00432430  (446 байт)
void __thiscall FUN_00432430(void *this,undefined4 param_1,int *param_2,undefined4 *param_3)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  byte *pbVar4;
  undefined1 *puVar5;
  uint *puVar6;
  uint *puVar7;
  int iVar8;
  int *unaff_retaddr;
  int iStack_40;
  int local_2c;
  int *piStack_28;
  int local_24;
  int iStack_20;
  int *piStack_1c;
  byte *local_18;
  int iStack_14;
  void *pvStack_10;
  
  FUN_00416ab0(&local_24,param_3);
  local_4._0_1_ = 2;
  FUN_00416ab0(&local_18,param_2);
  (**(code **)(*param_2 + 0x10))();
  iVar8 = unaff_retaddr[1] * iStack_20;
  uVar2 = (**(code **)(*piStack_28 + 0x14))();
  uVar3 = FUN_00416740(uVar2);
  uVar1 = *(uint *)((int)this + 8);
  puVar6 = (uint *)(uVar3 * *unaff_retaddr + iVar8 + local_24);
  iStack_40 = 0;
  if (local_2c != 0) {
    do {
      puVar5 = (undefined1 *)0x0;
      pbVar4 = local_18;
      puVar7 = puVar6;
      if (&stack0x00000000 != (undefined1 *)0x54) {
        do {
          uVar3 = (uint)*pbVar4;
          *puVar7 = ((0x100 - uVar3) * (*puVar7 & 0xff00) + uVar3 * (uVar1 & 0xff00) & 0xff0000) +
                    ((0x100 - uVar3) * (*puVar7 & 0xff00ff) + uVar3 * (uVar1 & 0xff00ff) &
                    0xff00ff00) >> 8;
          puVar7 = puVar7 + 1;
          pbVar4 = pbVar4 + 1;
          puVar5 = puVar5 + 1;
        } while (puVar5 != &stack0xffffffac);
      }
      puVar6 = (uint *)((int)puVar6 + iStack_20);
      local_18 = local_18 + iStack_14;
      iStack_40 = iStack_40 + 1;
    } while (iStack_40 != local_2c);
  }
  puStack_8._0_1_ = 4;
  (**(code **)(*piStack_1c + 0x1c))();
  puStack_8._0_1_ = 2;
  if (piStack_1c != (int *)0x0) {
    (**(code **)(*piStack_1c + 4))();
  }
  piStack_1c = (int *)0x0;
  puStack_8._0_1_ = 5;
  (**(code **)(*piStack_28 + 0x1c))();
  if (piStack_28 != (int *)0x0) {
    (**(code **)(*piStack_28 + 4))();
  }
  return;
}

// ===== 0x4325f0  FUN_004325f0  (79 байт)
undefined4 * __thiscall FUN_004325f0(void *this,undefined4 *param_1)

{
  
  FUN_00432660(this,param_1);
  *(undefined ***)this = &PTR_LAB_004e0070;
  return this;
}

// ===== 0x432640  FUN_00432640  (30 байт)
undefined4 * __thiscall FUN_00432640(void *this,byte param_1)

{
  FUN_00423fd0(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x432660  FUN_00432660  (89 байт)
undefined4 * __thiscall FUN_00432660(void *this,undefined4 *param_1)

{
  
  *(undefined ***)this = &PTR_LAB_004ded84;
  *(undefined4 **)((int)this + 4) = param_1;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  *(undefined ***)this = &PTR_LAB_004e0094;
  return this;
}

// ===== 0x4326c0  FUN_004326c0  (512 байт)
void __fastcall FUN_004326c0(int *param_1)

{
  int *this;
  int iVar1;
  undefined4 uVar2;
  undefined4 local_44 [4];
  undefined4 local_34 [2];
  int *local_2c;
  int *local_28;
  int *local_24;
  int *local_20;
  int *local_1c;
  int *local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048b498;
  local_10 = ExceptionList;
  local_14 = &stack0xffffffb0;
  FUN_00422c40(param_1[1] != 0,"Object not initialized.");
  (**(code **)(*(int *)param_1[1] + 0x28))();
  local_8 = 0;
  if (local_18 != (int *)0x0) {
    iVar1 = (**(code **)(*local_18 + 8))();
    this = local_18;
    if (iVar1 == 0) {
      local_8 = 0xffffffff;
      if (local_18 != (int *)0x0) {
        (**(code **)(*local_18 + 4))();
      }
    }
    else {
      if (iVar1 == 1) {
        local_8._0_1_ = 10;
        local_2c = local_18;
        if (local_18 != (int *)0x0) {
          (**(code **)*local_18)();
        }
        local_8._0_1_ = 0xb;
        local_28 = this;
        if (this != (int *)0x0) {
          (**(code **)*this)();
        }
        local_8._0_1_ = 0xd;
        if (this != (int *)0x0) {
          (**(code **)(*this + 4))();
        }
        FUN_004241a0(param_1[1]);
        local_2c = (int *)&stack0xffffffa8;
        local_8._0_1_ = 0xe;
        FUN_004199e0(this,local_44);
        (**(code **)(*param_1 + 0x1c))();
        local_8._0_1_ = 0xd;
        if (local_24 != (int *)0x0) {
          (**(code **)(*local_24 + 4))();
        }
        local_24 = (int *)0x0;
        local_8 = CONCAT31(local_8._1_3_,10);
        if (this != (int *)0x0) {
          (**(code **)(*this + 4))();
        }
      }
      else if (iVar1 == 2) {
        local_8._0_1_ = 1;
        local_28 = local_18;
        if (local_18 != (int *)0x0) {
          (**(code **)*local_18)();
        }
        local_8._0_1_ = 2;
        local_2c = this;
        if (this != (int *)0x0) {
          (**(code **)*this)();
        }
        local_8._0_1_ = 4;
        if (this != (int *)0x0) {
          (**(code **)(*this + 4))();
        }
        FUN_004241a0(param_1[1]);
        local_28 = (int *)&stack0xffffffa8;
        local_8._0_1_ = 6;
        FUN_00419ac0(this,(int *)&local_1c);
        local_28 = (int *)&stack0xffffffa4;
        local_8._0_1_ = 8;
        uVar2 = FUN_0041ae20(this,local_34);
        (**(code **)(*param_1 + 0x20))(uVar2);
        local_8._0_1_ = 5;
        if (local_1c != (int *)0x0) {
          (**(code **)(*local_1c + 4))();
        }
        local_1c = (int *)0x0;
        local_8._0_1_ = 4;
        if (local_20 != (int *)0x0) {
          (**(code **)(*local_20 + 4))();
        }
        local_20 = (int *)0x0;
        local_8 = CONCAT31(local_8._1_3_,1);
        if (this != (int *)0x0) {
          (**(code **)(*this + 4))();
        }
      }
      local_8 = 0xffffffff;
      if (local_18 != (int *)0x0) {
        (**(code **)(*local_18 + 4))();
        return;
      }
    }
  }
  return;
}

// ===== 0x43280c  FUN_0043280c  (6 байт)
undefined4 Catch_0043280c(void)

{
  return 0x4327e4;
}

// ===== 0x4328a4  FUN_004328a4  (6 байт)
undefined4 Catch_004328a4(void)

{
  return 0x4327e4;
}

// ===== 0x432910  FUN_00432910  (214 байт)
void __thiscall FUN_00432910(void *this,int *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int *local_18;
  int local_14;
  int local_10;
  
  FUN_00416ab0(&local_18,param_2);
  iVar6 = local_10 * param_1[1];
  iVar7 = *param_1;
  local_4._0_1_ = 1;
  uVar1 = (**(code **)(*local_18 + 0x14))();
  uVar2 = FUN_00416740(uVar1);
  iVar5 = param_1[1];
  puVar3 = (undefined4 *)(uVar2 * iVar7 + iVar6 + local_14);
  if (iVar5 != param_1[3]) {
    iVar7 = param_1[2];
    do {
      iVar6 = *param_1;
      puVar4 = puVar3;
      if (iVar6 != iVar7) {
        do {
          *puVar4 = *(undefined4 *)((int)this + 8);
          iVar7 = param_1[2];
          puVar4 = puVar4 + 1;
          iVar6 = iVar6 + 1;
        } while (iVar6 != iVar7);
      }
      puVar3 = (undefined4 *)((int)puVar3 + local_10);
      iVar5 = iVar5 + 1;
    } while (iVar5 != param_1[3]);
  }
  local_4._0_1_ = 2;
  (**(code **)(*local_18 + 0x1c))();
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  return;
}

// ===== 0x4329f0  FUN_004329f0  (446 байт)
void __thiscall FUN_004329f0(void *this,undefined4 param_1,int *param_2,undefined4 *param_3)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  byte *pbVar4;
  undefined1 *puVar5;
  uint *puVar6;
  uint *puVar7;
  int iVar8;
  int *unaff_retaddr;
  int iStack_40;
  int local_2c;
  int *piStack_28;
  int local_24;
  int iStack_20;
  int *piStack_1c;
  byte *local_18;
  int iStack_14;
  void *pvStack_10;
  
  FUN_00416ab0(&local_24,param_3);
  local_4._0_1_ = 2;
  FUN_00416ab0(&local_18,param_2);
  (**(code **)(*param_2 + 0x10))();
  iVar8 = unaff_retaddr[1] * iStack_20;
  uVar2 = (**(code **)(*piStack_28 + 0x14))();
  uVar3 = FUN_00416740(uVar2);
  uVar1 = *(uint *)((int)this + 8);
  puVar6 = (uint *)(uVar3 * *unaff_retaddr + iVar8 + local_24);
  iStack_40 = 0;
  if (local_2c != 0) {
    do {
      puVar5 = (undefined1 *)0x0;
      pbVar4 = local_18;
      puVar7 = puVar6;
      if (&stack0x00000000 != (undefined1 *)0x54) {
        do {
          uVar3 = (uint)*pbVar4;
          *puVar7 = ((0x100 - uVar3) * (*puVar7 & 0xff00) + uVar3 * (uVar1 & 0xff00) & 0xff0000) +
                    ((0x100 - uVar3) * (*puVar7 & 0xff00ff) + uVar3 * (uVar1 & 0xff00ff) &
                    0xff00ff00) >> 8;
          puVar7 = puVar7 + 1;
          pbVar4 = pbVar4 + 1;
          puVar5 = puVar5 + 1;
        } while (puVar5 != &stack0xffffffac);
      }
      puVar6 = (uint *)((int)puVar6 + iStack_20);
      local_18 = local_18 + iStack_14;
      iStack_40 = iStack_40 + 1;
    } while (iStack_40 != local_2c);
  }
  puStack_8._0_1_ = 4;
  (**(code **)(*piStack_1c + 0x1c))();
  puStack_8._0_1_ = 2;
  if (piStack_1c != (int *)0x0) {
    (**(code **)(*piStack_1c + 4))();
  }
  piStack_1c = (int *)0x0;
  puStack_8._0_1_ = 5;
  (**(code **)(*piStack_28 + 0x1c))();
  if (piStack_28 != (int *)0x0) {
    (**(code **)(*piStack_28 + 4))();
  }
  return;
}

// ===== 0x432bb0  FUN_00432bb0  (79 байт)
undefined4 * __thiscall FUN_00432bb0(void *this,undefined4 *param_1)

{
  
  FUN_00432660(this,param_1);
  *(undefined ***)this = &PTR_LAB_004e00b8;
  return this;
}

// ===== 0x432c50  FUN_00432c50  (218 байт)
void __thiscall FUN_00432c50(void *this,int *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  uint uVar2;
  undefined2 *puVar3;
  undefined2 *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int *local_18;
  int local_14;
  int local_10;
  
  FUN_00416ab0(&local_18,param_2);
  iVar6 = local_10 * param_1[1];
  iVar7 = *param_1;
  local_4._0_1_ = 1;
  uVar1 = (**(code **)(*local_18 + 0x14))();
  uVar2 = FUN_00416740(uVar1);
  iVar5 = param_1[1];
  puVar3 = (undefined2 *)(uVar2 * iVar7 + iVar6 + local_14);
  if (iVar5 != param_1[3]) {
    iVar7 = param_1[2];
    do {
      iVar6 = *param_1;
      puVar4 = puVar3;
      if (iVar6 != iVar7) {
        do {
          *puVar4 = *(undefined2 *)((int)this + 8);
          iVar7 = param_1[2];
          iVar6 = iVar6 + 1;
          puVar4 = puVar4 + 1;
        } while (iVar6 != iVar7);
      }
      puVar3 = (undefined2 *)((int)puVar3 + local_10);
      iVar5 = iVar5 + 1;
    } while (iVar5 != param_1[3]);
  }
  local_4._0_1_ = 2;
  (**(code **)(*local_18 + 0x1c))();
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  return;
}

// ===== 0x432d40  FUN_00432d40  (520 байт)
void __thiscall FUN_00432d40(void *this,undefined4 param_1,int *param_2,undefined4 *param_3)

{
  undefined4 uVar1;
  uint uVar2;
  ushort *puVar3;
  ushort uVar4;
  uint uVar5;
  ushort *puVar6;
  int iVar7;
  uint uVar8;
  int *unaff_retaddr;
  byte *pbVar9;
  undefined1 *puStack_44;
  int iStack_38;
  int local_2c;
  int *piStack_28;
  int local_24;
  int iStack_20;
  int *piStack_1c;
  byte *local_18;
  int iStack_14;
  void *pvStack_10;
  
  FUN_00416ab0(&local_24,param_3);
  local_4._0_1_ = 2;
  FUN_00416ab0(&local_18,param_2);
  (**(code **)(*param_2 + 0x10))();
  iVar7 = unaff_retaddr[1] * iStack_20;
  uVar1 = (**(code **)(*piStack_28 + 0x14))();
  uVar2 = FUN_00416740(uVar1);
  puVar3 = (ushort *)(uVar2 * *unaff_retaddr + iVar7 + local_24);
  iStack_38 = 0;
  uVar2 = *(ushort *)((int)this + 8) & 0x7e0;
  uVar5 = *(ushort *)((int)this + 8) & 0xf81f;
  if (local_2c != 0) {
    do {
      puStack_44 = (undefined1 *)0x0;
      puVar6 = puVar3;
      pbVar9 = local_18;
      if (&stack0x00000000 != (undefined1 *)0x58) {
        do {
          uVar8 = (uint)(*pbVar9 >> 2);
          if (uVar8 != 0) {
            if (uVar8 == 0x3f) {
              uVar4 = (short)uVar2 + (short)uVar5;
            }
            else {
              uVar4 = (ushort)((uVar2 * uVar8 + (0x3f - uVar8) * (*puVar6 & 0x7e0) & 0x1f800) +
                               (uVar5 * uVar8 + (0x3f - uVar8) * (*puVar6 & 0xf81f) & 0x3e07c0) >> 6
                              );
            }
            *puVar6 = uVar4;
          }
          puStack_44 = puStack_44 + 1;
          puVar6 = puVar6 + 1;
          pbVar9 = pbVar9 + 1;
        } while (puStack_44 != &stack0xffffffa8);
      }
      puVar3 = (ushort *)((int)puVar3 + iStack_20);
      local_18 = local_18 + iStack_14;
      iStack_38 = iStack_38 + 1;
    } while (iStack_38 != local_2c);
  }
  puStack_8._0_1_ = 4;
  (**(code **)(*piStack_1c + 0x1c))();
  puStack_8._0_1_ = 2;
  if (piStack_1c != (int *)0x0) {
    (**(code **)(*piStack_1c + 4))();
  }
  piStack_1c = (int *)0x0;
  puStack_8._0_1_ = 5;
  (**(code **)(*piStack_28 + 0x1c))();
  if (piStack_28 != (int *)0x0) {
    (**(code **)(*piStack_28 + 4))();
  }
  return;
}

// ===== 0x432f50  FUN_00432f50  (85 байт)
undefined4 * __thiscall FUN_00432f50(void *this,undefined4 *param_1)

{
  
  FUN_00432660(this,param_1);
  *(undefined ***)this = &PTR_LAB_004e00dc;
  *(undefined2 *)((int)this + 8) = 0;
  return this;
}

// ===== 0x432fb0  FUN_00432fb0  (218 байт)
void __thiscall FUN_00432fb0(void *this,int *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  uint uVar2;
  undefined2 *puVar3;
  undefined2 *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int *local_18;
  int local_14;
  int local_10;
  
  FUN_00416ab0(&local_18,param_2);
  iVar6 = local_10 * param_1[1];
  iVar7 = *param_1;
  local_4._0_1_ = 1;
  uVar1 = (**(code **)(*local_18 + 0x14))();
  uVar2 = FUN_00416740(uVar1);
  iVar5 = param_1[1];
  puVar3 = (undefined2 *)(uVar2 * iVar7 + iVar6 + local_14);
  if (iVar5 != param_1[3]) {
    iVar7 = param_1[2];
    do {
      iVar6 = *param_1;
      puVar4 = puVar3;
      if (iVar6 != iVar7) {
        do {
          *puVar4 = *(undefined2 *)((int)this + 8);
          iVar7 = param_1[2];
          iVar6 = iVar6 + 1;
          puVar4 = puVar4 + 1;
        } while (iVar6 != iVar7);
      }
      puVar3 = (undefined2 *)((int)puVar3 + local_10);
      iVar5 = iVar5 + 1;
    } while (iVar5 != param_1[3]);
  }
  local_4._0_1_ = 2;
  (**(code **)(*local_18 + 0x1c))();
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  return;
}

// ===== 0x4330a0  FUN_004330a0  (608 байт)
void FUN_004330a0(int *param_1,int *param_2,undefined4 *param_3)

{
  int iVar1;
  ushort uVar2;
  ushort uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  ulonglong *puVar7;
  ushort uVar8;
  ushort uVar11;
  ushort uVar12;
  ulonglong uVar9;
  ushort uVar13;
  ulonglong uVar10;
  ulonglong uVar14;
  undefined8 uVar15;
  ushort uVar16;
  ushort uVar17;
  ushort uVar19;
  ushort uVar21;
  ushort uVar22;
  undefined8 uVar23;
  ulonglong uVar24;
  ushort uVar25;
  ushort uVar26;
  ushort uVar27;
  ushort uVar28;
  ulonglong uVar29;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  byte *local_48;
  int local_44;
  undefined8 local_40;
  uint local_38;
  int local_34;
  byte *local_30;
  ulonglong *local_2c;
  uint local_28;
  uint local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  byte bVar18;
  ushort uVar20;
  
  puStack_c = &LAB_0048b620;
  local_10 = ExceptionList;
  local_30 = &stack0xffffff98;
  local_8 = 1;
  FUN_00416ab0(&local_58,param_3);
  local_30 = &stack0xffffff98;
  local_8._0_1_ = 2;
  FUN_00416ab0(&local_4c,param_2);
  local_8._0_1_ = 3;
  (**(code **)(*param_2 + 0x10))();
  local_30 = local_48;
  local_18 = local_50 + local_38 * -2;
  local_1c = local_44 - local_38;
  local_2c = (ulonglong *)(local_54 + param_1[1] * local_50 + *param_1 * 2);
  uVar22 = *(ushort *)(local_14 + 8);
  local_28 = (uint)uVar22;
  local_24 = local_38 & 3;
  local_20 = (int)local_38 >> 2;
  if (local_34 != 0) {
    uVar29 = CONCAT44(CONCAT22(uVar22,uVar22),CONCAT22(uVar22,uVar22));
    uVar4 = local_24;
    puVar7 = local_2c;
    do {
      for (; iVar6 = local_20, uVar4 != 0; uVar4 = uVar4 - 1) {
        uVar5 = (uint)(*local_48 >> 2);
        *(short *)puVar7 =
             (short)(((local_28 & 0xf81f) * uVar5 + ((ushort)*puVar7 & 0xf81f) * (0x40 - uVar5) &
                     0x3e07c0) +
                     (((ushort)*puVar7 & 0x7e0) * (0x40 - uVar5) + (local_28 & 0x7e0) * uVar5 &
                     0x1f800) >> 6);
        local_48 = local_48 + 1;
        puVar7 = (ulonglong *)((int)puVar7 + 2);
      }
      for (; iVar6 != 0; iVar6 = iVar6 + -1) {
        while (iVar1 = *(int *)local_48, iVar1 == 0) {
          local_48 = local_48 + 4;
          puVar7 = puVar7 + 1;
          iVar6 = iVar6 + -1;
          if (iVar6 == 0) goto LAB_004332cc;
        }
        uVar22 = (ushort)(((uint7)(byte)((uint)iVar1 >> 0x18) << 0x30) >> 0x28);
        uVar3 = (ushort)(CONCAT25(uVar22,CONCAT14((char)((uint)iVar1 >> 0x10),iVar1)) >> 0x20);
        bVar18 = (byte)((uint)iVar1 >> 8);
        uVar16 = (ushort)(byte)iVar1;
        uVar17 = (ushort)(byte)((byte)iVar1 >> 2);
        uVar20 = (ushort)bVar18;
        bVar18 = bVar18 >> 2;
        uVar19 = (ushort)bVar18;
        uVar2 = uVar22 >> 8;
        uVar21 = uVar3 >> 2;
        uVar22 = uVar22 >> 10;
        local_40 = CONCAT26(uVar22,CONCAT24(uVar21,(uint)CONCAT12(bVar18,uVar17)));
        uVar10 = *puVar7;
        uVar9 = uVar10 & 0xf800f800f800f800;
        uVar14 = uVar29 & 0xf800f800f800f800;
        uVar8 = (ushort)uVar9 >> 0xb;
        uVar11 = (ushort)(uVar9 >> 0x10) >> 0xb;
        uVar12 = (ushort)(uVar9 >> 0x20) >> 0xb;
        uVar13 = (ushort)(uVar9 >> 0x3b);
        uVar15 = psubsw(CONCAT26((ushort)(uVar14 >> 0x3b) + 0x40,
                                 CONCAT24(((ushort)(uVar14 >> 0x20) >> 0xb) + 0x40,
                                          CONCAT22(((ushort)(uVar14 >> 0x10) >> 0xb) + 0x40,
                                                   ((ushort)uVar14 >> 0xb) + 0x40))),
                        CONCAT26(uVar13,CONCAT24(uVar12,CONCAT22(uVar11,uVar8))));
        uVar14 = uVar10 & 0x7e007e007e007e0;
        uVar9 = uVar29 & 0x7e007e007e007e0;
        uVar25 = (ushort)uVar14 >> 5;
        uVar26 = (ushort)(uVar14 >> 0x10) >> 5;
        uVar27 = (ushort)(uVar14 >> 0x20) >> 5;
        uVar28 = (ushort)(uVar14 >> 0x35);
        uVar23 = psubsw(CONCAT26((ushort)(uVar9 >> 0x35) + 0x40,
                                 CONCAT24(((ushort)(uVar9 >> 0x20) >> 5) + 0x40,
                                          CONCAT22(((ushort)(uVar9 >> 0x10) >> 5) + 0x40,
                                                   ((ushort)uVar9 >> 5) + 0x40))),
                        CONCAT26(uVar28,CONCAT24(uVar27,CONCAT22(uVar26,uVar25))));
        uVar9 = psllw(CONCAT26((((ushort)((short)((ulonglong)uVar15 >> 0x30) * uVar2) >> 8) + uVar13
                               ) - uVar22,
                               CONCAT24((((ushort)((short)((ulonglong)uVar15 >> 0x20) * uVar3) >> 8)
                                        + uVar12) - uVar21,
                                        CONCAT22((((ushort)((short)((ulonglong)uVar15 >> 0x10) *
                                                           uVar20) >> 8) + uVar11) - uVar19,
                                                 (((ushort)((short)uVar15 * uVar16) >> 8) + uVar8) -
                                                 uVar17))),0xb);
        uVar10 = uVar10 & 0x1f001f001f001f;
        uVar24 = uVar29 & 0x1f001f001f001f;
        uVar14 = psllw(CONCAT26((((ushort)((short)((ulonglong)uVar23 >> 0x30) * uVar2) >> 8) +
                                uVar28) - uVar22,
                                CONCAT24((((ushort)((short)((ulonglong)uVar23 >> 0x20) * uVar3) >> 8
                                          ) + uVar27) - uVar21,
                                         CONCAT22((((ushort)((short)((ulonglong)uVar23 >> 0x10) *
                                                            uVar20) >> 8) + uVar26) - uVar19,
                                                  (((ushort)((short)uVar23 * uVar16) >> 8) + uVar25)
                                                  - uVar17))),5);
        uVar15 = psubsw(CONCAT26((short)(uVar24 >> 0x30) + 0x40,
                                 CONCAT24((short)(uVar24 >> 0x20) + 0x40,
                                          CONCAT22((short)(uVar24 >> 0x10) + 0x40,
                                                   (short)uVar24 + 0x40))),uVar10);
        *puVar7 = uVar9 | uVar14 |
                  CONCAT26((((ushort)((short)((ulonglong)uVar15 >> 0x30) * uVar2) >> 8) +
                           (short)(uVar10 >> 0x30)) - uVar22,
                           CONCAT24((((ushort)((short)((ulonglong)uVar15 >> 0x20) * uVar3) >> 8) +
                                    (short)(uVar10 >> 0x20)) - uVar21,
                                    CONCAT22((((ushort)((short)((ulonglong)uVar15 >> 0x10) * uVar20)
                                              >> 8) + (short)(uVar10 >> 0x10)) - uVar19,
                                             (((ushort)((short)uVar15 * uVar16) >> 8) +
                                             (short)uVar10) - uVar17)));
        puVar7 = puVar7 + 1;
        local_48 = local_48 + 4;
      }
LAB_004332cc:
      local_48 = local_48 + local_1c;
      puVar7 = (ulonglong *)((int)puVar7 + local_18);
      local_34 = local_34 + -1;
      uVar4 = local_24;
    } while (local_34 != 0);
  }
  local_8._0_1_ = 2;
  FUN_00416b20(&local_4c);
  local_8 = CONCAT31(local_8._1_3_,1);
  FUN_00416b20(&local_58);
  return;
}

// ===== 0x433310  FUN_00433310  (85 байт)
undefined4 * __thiscall FUN_00433310(void *this,undefined4 *param_1)

{
  
  FUN_00432660(this,param_1);
  *(undefined ***)this = &PTR_LAB_004e0110;
  *(undefined2 *)((int)this + 8) = 0;
  return this;
}

// ===== 0x4333c0  FUN_004333c0  (218 байт)
void __thiscall FUN_004333c0(void *this,int *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  uint uVar2;
  undefined2 *puVar3;
  undefined2 *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int *local_18;
  int local_14;
  int local_10;
  
  FUN_00416ab0(&local_18,param_2);
  iVar6 = local_10 * param_1[1];
  iVar7 = *param_1;
  local_4._0_1_ = 1;
  uVar1 = (**(code **)(*local_18 + 0x14))();
  uVar2 = FUN_00416740(uVar1);
  iVar5 = param_1[1];
  puVar3 = (undefined2 *)(uVar2 * iVar7 + iVar6 + local_14);
  if (iVar5 != param_1[3]) {
    iVar7 = param_1[2];
    do {
      iVar6 = *param_1;
      puVar4 = puVar3;
      if (iVar6 != iVar7) {
        do {
          *puVar4 = *(undefined2 *)((int)this + 8);
          iVar7 = param_1[2];
          iVar6 = iVar6 + 1;
          puVar4 = puVar4 + 1;
        } while (iVar6 != iVar7);
      }
      puVar3 = (undefined2 *)((int)puVar3 + local_10);
      iVar5 = iVar5 + 1;
    } while (iVar5 != param_1[3]);
  }
  local_4._0_1_ = 2;
  (**(code **)(*local_18 + 0x1c))();
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  return;
}

// ===== 0x4334b0  FUN_004334b0  (514 байт)
void __thiscall FUN_004334b0(void *this,undefined4 param_1,int *param_2,undefined4 *param_3)

{
  ushort uVar1;
  undefined4 uVar2;
  uint uVar3;
  ushort uVar4;
  ushort *puVar5;
  ushort *puVar6;
  int iVar7;
  undefined1 *puVar8;
  int *unaff_retaddr;
  byte *pbVar9;
  void *pvVar10;
  int iStack_3c;
  int local_2c;
  int *piStack_28;
  int local_24;
  int iStack_20;
  int *piStack_1c;
  byte *local_18;
  int iStack_14;
  void *pvStack_10;
  
  FUN_00416ab0(&local_24,param_3);
  local_4._0_1_ = 2;
  FUN_00416ab0(&local_18,param_2);
  (**(code **)(*param_2 + 0x10))();
  iVar7 = unaff_retaddr[1] * iStack_20;
  uVar2 = (**(code **)(*piStack_28 + 0x14))();
  uVar3 = FUN_00416740(uVar2);
  uVar1 = *(ushort *)((int)this + 8);
  puVar5 = (ushort *)(uVar3 * *unaff_retaddr + iVar7 + local_24);
  iStack_3c = 0;
  puVar8 = this;
  if (local_2c != 0) {
    do {
      pvVar10 = (void *)0x0;
      puVar6 = puVar5;
      pbVar9 = local_18;
      if (this != (void *)0x0) {
        do {
          uVar3 = (uint)(*pbVar9 >> 3);
          if (uVar3 != 0) {
            if (uVar3 == 0x1f) {
              uVar4 = *(ushort *)(puVar8 + 8);
            }
            else {
              uVar4 = (ushort)(((0x1f - uVar3) * (*puVar6 & 0x3e0) + uVar3 * (uVar1 & 0x3e0) &
                               0x7c00) + ((0x1f - uVar3) * (*puVar6 & 0x7c1f) +
                                          uVar3 * (uVar1 & 0x7c1f) & 0xf83e0) >> 5);
              puVar8 = &stack0xffffffa8;
            }
            *puVar6 = uVar4;
          }
          pvVar10 = (void *)((int)pvVar10 + 1);
          puVar6 = puVar6 + 1;
          pbVar9 = pbVar9 + 1;
        } while (pvVar10 != this);
      }
      local_18 = local_18 + iStack_14;
      puVar5 = (ushort *)((int)puVar5 + iStack_20);
      iStack_3c = iStack_3c + 1;
    } while (iStack_3c != local_2c);
  }
  puStack_8._0_1_ = 4;
  (**(code **)(*piStack_1c + 0x1c))();
  puStack_8._0_1_ = 2;
  if (piStack_1c != (int *)0x0) {
    (**(code **)(*piStack_1c + 4))();
  }
  piStack_1c = (int *)0x0;
  puStack_8._0_1_ = 5;
  (**(code **)(*piStack_28 + 0x1c))();
  if (piStack_28 != (int *)0x0) {
    (**(code **)(*piStack_28 + 4))();
  }
  return;
}

// ===== 0x4336c0  FUN_004336c0  (85 байт)
undefined4 * __thiscall FUN_004336c0(void *this,undefined4 *param_1)

{
  
  FUN_00432660(this,param_1);
  *(undefined ***)this = &PTR_LAB_004e0134;
  *(undefined2 *)((int)this + 8) = 0;
  return this;
}

// ===== 0x433720  FUN_00433720  (218 байт)
void __thiscall FUN_00433720(void *this,int *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  uint uVar2;
  undefined2 *puVar3;
  undefined2 *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int *local_18;
  int local_14;
  int local_10;
  
  FUN_00416ab0(&local_18,param_2);
  iVar6 = local_10 * param_1[1];
  iVar7 = *param_1;
  local_4._0_1_ = 1;
  uVar1 = (**(code **)(*local_18 + 0x14))();
  uVar2 = FUN_00416740(uVar1);
  iVar5 = param_1[1];
  puVar3 = (undefined2 *)(uVar2 * iVar7 + iVar6 + local_14);
  if (iVar5 != param_1[3]) {
    iVar7 = param_1[2];
    do {
      iVar6 = *param_1;
      puVar4 = puVar3;
      if (iVar6 != iVar7) {
        do {
          *puVar4 = *(undefined2 *)((int)this + 8);
          iVar7 = param_1[2];
          iVar6 = iVar6 + 1;
          puVar4 = puVar4 + 1;
        } while (iVar6 != iVar7);
      }
      puVar3 = (undefined2 *)((int)puVar3 + local_10);
      iVar5 = iVar5 + 1;
    } while (iVar5 != param_1[3]);
  }
  local_4._0_1_ = 2;
  (**(code **)(*local_18 + 0x1c))();
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  return;
}

// ===== 0x433810  FUN_00433810  (626 байт)
void FUN_00433810(int *param_1,int *param_2,undefined4 *param_3)

{
  ushort uVar1;
  int iVar2;
  ushort uVar3;
  ushort uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  ulonglong *puVar8;
  ushort uVar9;
  ushort uVar12;
  ushort uVar13;
  ulonglong uVar10;
  ushort uVar14;
  ulonglong uVar11;
  ulonglong uVar15;
  undefined8 uVar16;
  ushort uVar17;
  ushort uVar18;
  ushort uVar20;
  ushort uVar22;
  ushort uVar23;
  undefined8 uVar24;
  ulonglong uVar25;
  ushort uVar26;
  ushort uVar27;
  ushort uVar28;
  ushort uVar29;
  ulonglong uVar30;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  byte *local_48;
  int local_44;
  undefined8 local_40;
  uint local_38;
  int local_34;
  byte *local_30;
  ulonglong *local_2c;
  uint local_28;
  uint local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  byte bVar19;
  ushort uVar21;
  
  puStack_c = &LAB_0048b730;
  local_10 = ExceptionList;
  local_30 = &stack0xffffff98;
  local_8 = 1;
  FUN_00416ab0(&local_58,param_3);
  local_30 = &stack0xffffff98;
  local_8._0_1_ = 2;
  FUN_00416ab0(&local_4c,param_2);
  local_8._0_1_ = 3;
  (**(code **)(*param_2 + 0x10))();
  local_30 = local_48;
  local_18 = local_50 + local_38 * -2;
  local_1c = local_44 - local_38;
  local_2c = (ulonglong *)(local_54 + param_1[1] * local_50 + *param_1 * 2);
  uVar1 = *(ushort *)(local_14 + 8);
  local_28 = (uint)uVar1;
  local_24 = local_38 & 3;
  local_20 = (int)local_38 >> 2;
  if (local_34 != 0) {
    uVar30 = CONCAT44(CONCAT22(uVar1,uVar1),CONCAT22(uVar1,uVar1));
    uVar5 = local_24;
    puVar8 = local_2c;
    do {
      for (; iVar7 = local_20, uVar5 != 0; uVar5 = uVar5 - 1) {
        uVar6 = (uint)(*local_48 >> 3);
        if (uVar6 != 0) {
          if (uVar6 == 0x1f) {
            *(ushort *)puVar8 = uVar1;
          }
          else {
            *(short *)puVar8 =
                 (short)(((local_28 & 0x7c1f) * uVar6 + ((ushort)*puVar8 & 0x7c1f) * (0x1f - uVar6)
                         & 0xf83e0) +
                         (((ushort)*puVar8 & 0x3e0) * (0x1f - uVar6) + (local_28 & 0x3e0) * uVar6 &
                         0x7c00) >> 5);
          }
        }
        local_48 = local_48 + 1;
        puVar8 = (ulonglong *)((int)puVar8 + 2);
      }
      for (; iVar7 != 0; iVar7 = iVar7 + -1) {
        while (iVar2 = *(int *)local_48, iVar2 == 0) {
          local_48 = local_48 + 4;
          puVar8 = puVar8 + 1;
          iVar7 = iVar7 + -1;
          if (iVar7 == 0) goto LAB_00433a4c;
        }
        uVar23 = (ushort)(((uint7)(byte)((uint)iVar2 >> 0x18) << 0x30) >> 0x28);
        uVar4 = (ushort)(CONCAT25(uVar23,CONCAT14((char)((uint)iVar2 >> 0x10),iVar2)) >> 0x20);
        bVar19 = (byte)((uint)iVar2 >> 8);
        uVar17 = (ushort)(byte)iVar2;
        uVar18 = (ushort)(byte)((byte)iVar2 >> 2);
        uVar21 = (ushort)bVar19;
        bVar19 = bVar19 >> 2;
        uVar20 = (ushort)bVar19;
        uVar3 = uVar23 >> 8;
        uVar22 = uVar4 >> 2;
        uVar23 = uVar23 >> 10;
        local_40 = CONCAT26(uVar23,CONCAT24(uVar22,(uint)CONCAT12(bVar19,uVar18)));
        uVar11 = *puVar8;
        uVar10 = uVar11 & 0x7c007c007c007c00;
        uVar15 = uVar30 & 0x7c007c007c007c00;
        uVar9 = (ushort)uVar10 >> 10;
        uVar12 = (ushort)(uVar10 >> 0x10) >> 10;
        uVar13 = (ushort)(uVar10 >> 0x20) >> 10;
        uVar14 = (ushort)(uVar10 >> 0x3a);
        uVar16 = psubsw(CONCAT26((ushort)(uVar15 >> 0x3a) + 0x40,
                                 CONCAT24(((ushort)(uVar15 >> 0x20) >> 10) + 0x40,
                                          CONCAT22(((ushort)(uVar15 >> 0x10) >> 10) + 0x40,
                                                   ((ushort)uVar15 >> 10) + 0x40))),
                        CONCAT26(uVar14,CONCAT24(uVar13,CONCAT22(uVar12,uVar9))));
        uVar15 = uVar11 & 0x3e003e003e003e0;
        uVar10 = uVar30 & 0x3e003e003e003e0;
        uVar26 = (ushort)uVar15 >> 5;
        uVar27 = (ushort)(uVar15 >> 0x10) >> 5;
        uVar28 = (ushort)(uVar15 >> 0x20) >> 5;
        uVar29 = (ushort)(uVar15 >> 0x35);
        uVar24 = psubsw(CONCAT26((ushort)(uVar10 >> 0x35) + 0x40,
                                 CONCAT24(((ushort)(uVar10 >> 0x20) >> 5) + 0x40,
                                          CONCAT22(((ushort)(uVar10 >> 0x10) >> 5) + 0x40,
                                                   ((ushort)uVar10 >> 5) + 0x40))),
                        CONCAT26(uVar29,CONCAT24(uVar28,CONCAT22(uVar27,uVar26))));
        uVar10 = psllw(CONCAT26((((ushort)((short)((ulonglong)uVar16 >> 0x30) * uVar3) >> 8) +
                                uVar14) - uVar23,
                                CONCAT24((((ushort)((short)((ulonglong)uVar16 >> 0x20) * uVar4) >> 8
                                          ) + uVar13) - uVar22,
                                         CONCAT22((((ushort)((short)((ulonglong)uVar16 >> 0x10) *
                                                            uVar21) >> 8) + uVar12) - uVar20,
                                                  (((ushort)((short)uVar16 * uVar17) >> 8) + uVar9)
                                                  - uVar18))),10);
        uVar11 = uVar11 & 0x1f001f001f001f;
        uVar25 = uVar30 & 0x1f001f001f001f;
        uVar15 = psllw(CONCAT26((((ushort)((short)((ulonglong)uVar24 >> 0x30) * uVar3) >> 8) +
                                uVar29) - uVar23,
                                CONCAT24((((ushort)((short)((ulonglong)uVar24 >> 0x20) * uVar4) >> 8
                                          ) + uVar28) - uVar22,
                                         CONCAT22((((ushort)((short)((ulonglong)uVar24 >> 0x10) *
                                                            uVar21) >> 8) + uVar27) - uVar20,
                                                  (((ushort)((short)uVar24 * uVar17) >> 8) + uVar26)
                                                  - uVar18))),5);
        uVar16 = psubsw(CONCAT26((short)(uVar25 >> 0x30) + 0x40,
                                 CONCAT24((short)(uVar25 >> 0x20) + 0x40,
                                          CONCAT22((short)(uVar25 >> 0x10) + 0x40,
                                                   (short)uVar25 + 0x40))),uVar11);
        *puVar8 = uVar10 | uVar15 |
                  CONCAT26((((ushort)((short)((ulonglong)uVar16 >> 0x30) * uVar3) >> 8) +
                           (short)(uVar11 >> 0x30)) - uVar23,
                           CONCAT24((((ushort)((short)((ulonglong)uVar16 >> 0x20) * uVar4) >> 8) +
                                    (short)(uVar11 >> 0x20)) - uVar22,
                                    CONCAT22((((ushort)((short)((ulonglong)uVar16 >> 0x10) * uVar21)
                                              >> 8) + (short)(uVar11 >> 0x10)) - uVar20,
                                             (((ushort)((short)uVar16 * uVar17) >> 8) +
                                             (short)uVar11) - uVar18)));
        puVar8 = puVar8 + 1;
        local_48 = local_48 + 4;
      }
LAB_00433a4c:
      local_48 = local_48 + local_1c;
      puVar8 = (ulonglong *)((int)puVar8 + local_18);
      local_34 = local_34 + -1;
      uVar5 = local_24;
    } while (local_34 != 0);
  }
  local_8._0_1_ = 2;
  FUN_00416b20(&local_4c);
  local_8 = CONCAT31(local_8._1_3_,1);
  FUN_00416b20(&local_58);
  return;
}

// ===== 0x433a90  FUN_00433a90  (85 байт)
undefined4 * __thiscall FUN_00433a90(void *this,undefined4 *param_1)

{
  
  FUN_00432660(this,param_1);
  *(undefined ***)this = &PTR_LAB_004e0158;
  *(undefined2 *)((int)this + 8) = 0;
  return this;
}

// ===== 0x433b20  FUN_00433b20  (212 байт)
void __thiscall FUN_00433b20(void *this,int *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  uint uVar2;
  undefined1 *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined1 *puVar7;
  int *local_18;
  int local_14;
  int local_10;
  
  FUN_00416ab0(&local_18,param_2);
  iVar6 = local_10 * param_1[1];
  iVar4 = *param_1;
  local_4._0_1_ = 1;
  uVar1 = (**(code **)(*local_18 + 0x14))();
  uVar2 = FUN_00416740(uVar1);
  iVar5 = param_1[1];
  puVar3 = (undefined1 *)(uVar2 * iVar4 + iVar6 + local_14);
  if (iVar5 != param_1[3]) {
    iVar4 = param_1[2];
    do {
      iVar6 = *param_1;
      puVar7 = puVar3;
      if (iVar6 != iVar4) {
        do {
          *puVar7 = *(undefined1 *)((int)this + 8);
          iVar4 = param_1[2];
          puVar7 = puVar7 + 1;
          iVar6 = iVar6 + 1;
        } while (iVar6 != iVar4);
      }
      puVar3 = puVar3 + local_10;
      iVar5 = iVar5 + 1;
    } while (iVar5 != param_1[3]);
  }
  local_4._0_1_ = 2;
  (**(code **)(*local_18 + 0x1c))();
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  return;
}

// ===== 0x433c00  FUN_00433c00  (486 байт)
void __thiscall FUN_00433c00(void *this,undefined4 param_1,int *param_2,undefined4 *param_3)

{
  byte bVar1;
  undefined4 uVar2;
  uint uVar3;
  byte *pbVar4;
  byte bVar5;
  byte bVar6;
  byte *pbVar7;
  int iVar8;
  int *unaff_retaddr;
  undefined1 *puStack_40;
  int iStack_34;
  int local_2c;
  int *piStack_28;
  int local_24;
  int iStack_20;
  int *piStack_1c;
  int local_18;
  int iStack_14;
  void *pvStack_10;
  
  FUN_00416ab0(&local_24,param_3);
  local_4._0_1_ = 2;
  FUN_00416ab0(&local_18,param_2);
  (**(code **)(*param_2 + 0x10))();
  iVar8 = unaff_retaddr[1] * iStack_20;
  uVar2 = (**(code **)(*piStack_28 + 0x14))();
  uVar3 = FUN_00416740(uVar2);
  bVar1 = *(byte *)((int)this + 8);
  bVar5 = bVar1 & 0x1c;
  pbVar4 = (byte *)(uVar3 * *unaff_retaddr + iVar8 + local_24);
  iStack_34 = 0;
  if (local_2c != 0) {
    do {
      puStack_40 = (undefined1 *)0x0;
      pbVar7 = pbVar4;
      if (&stack0x00000000 != (undefined1 *)0x54) {
        do {
          bVar6 = bVar1 & 0xe3;
          uVar3 = (uint)((byte)puStack_40[local_18] >> 5);
          if (uVar3 != 0) {
            if (uVar3 == 7) {
              *pbVar7 = bVar5 + bVar6;
            }
            else {
              *pbVar7 = (byte)((bVar5 * uVar3 + (7 - uVar3) * (*pbVar7 & 0x1c) & 0xe0) +
                               (bVar6 * uVar3 + (7 - uVar3) * (*pbVar7 & 0xe3) & 0x718) >> 3);
            }
          }
          puStack_40 = puStack_40 + 1;
          pbVar7 = pbVar7 + 1;
        } while (puStack_40 != &stack0xffffffac);
      }
      pbVar4 = pbVar4 + iStack_20;
      local_18 = local_18 + iStack_14;
      iStack_34 = iStack_34 + 1;
    } while (iStack_34 != local_2c);
  }
  puStack_8._0_1_ = 4;
  (**(code **)(*piStack_1c + 0x1c))();
  puStack_8._0_1_ = 2;
  if (piStack_1c != (int *)0x0) {
    (**(code **)(*piStack_1c + 4))();
  }
  piStack_1c = (int *)0x0;
  puStack_8._0_1_ = 5;
  (**(code **)(*piStack_28 + 0x1c))();
  if (piStack_28 != (int *)0x0) {
    (**(code **)(*piStack_28 + 4))();
  }
  return;
}

// ===== 0x433df0  FUN_00433df0  (83 байт)
undefined4 * __thiscall FUN_00433df0(void *this,undefined4 *param_1)

{
  
  FUN_00432660(this,param_1);
  *(undefined ***)this = &PTR_LAB_004e017c;
  *(undefined1 *)((int)this + 8) = 0;
  return this;
}

// ===== 0x433e50  FUN_00433e50  (57 байт)
void __cdecl
FUN_00433e50(undefined1 param_1,undefined1 param_2,undefined4 param_3,undefined4 param_4,int param_5
            )

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)(**(code **)(param_5 + 0x20))(*(undefined4 *)(param_5 + 0x28),1,0x1c);
  if (puVar1 != (undefined4 *)0x0) {
    *(undefined1 *)(puVar1 + 4) = param_1;
    *(undefined1 *)((int)puVar1 + 0x11) = param_2;
    *puVar1 = 0;
    puVar1[5] = param_3;
    puVar1[6] = param_4;
  }
  return;
}

// ===== 0x433e90  FUN_00433e90  (1761 байт)
void __cdecl FUN_00433e90(uint param_1,int *param_2,int param_3)

{
  byte bVar1;
  uint *puVar2;
  undefined1 *puVar3;
  uint uVar4;
  int *piVar5;
  uint uVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  uint uVar9;
  byte *pbVar10;
  undefined1 *local_10;
  byte *local_c;
  undefined1 *local_8;
  
  piVar5 = param_2;
  uVar4 = param_1;
  puVar2 = *(uint **)(param_1 + 4);
  uVar9 = *(uint *)(param_1 + 0x1c);
  pbVar10 = (byte *)*param_2;
  puVar8 = *(undefined1 **)(param_1 + 0x34);
  if (puVar8 < *(undefined1 **)(param_1 + 0x30)) {
    local_10 = *(undefined1 **)(param_1 + 0x30) + (-1 - (int)puVar8);
  }
  else {
    local_10 = (undefined1 *)(*(int *)(param_1 + 0x2c) - (int)puVar8);
  }
  uVar6 = *puVar2;
  param_1 = *(uint *)(param_1 + 0x20);
  param_2 = (int *)param_2[1];
  while (uVar6 < 10) {
    puVar7 = puVar8;
    switch(uVar6) {
    case 0:
      if ((local_10 < (undefined1 *)0x102) || (param_2 < (int *)0xa)) {
LAB_00433f8f:
        puVar2[3] = (uint)(byte)puVar2[4];
        puVar2[2] = puVar2[5];
        *puVar2 = 1;
        goto switchD_00433ee0_caseD_1;
      }
      *(uint *)(uVar4 + 0x20) = param_1;
      *(uint *)(uVar4 + 0x1c) = uVar9;
      piVar5[1] = (int)param_2;
      piVar5[2] = (int)(pbVar10 + (piVar5[2] - *piVar5));
      *piVar5 = (int)pbVar10;
      *(undefined1 **)(uVar4 + 0x34) = puVar8;
      param_3 = FUN_00434e60((uint)(byte)puVar2[4],(uint)*(byte *)((int)puVar2 + 0x11),puVar2[5],
                             puVar2[6],uVar4,piVar5);
      param_2 = (int *)piVar5[1];
      param_1 = *(uint *)(uVar4 + 0x20);
      pbVar10 = (byte *)*piVar5;
      uVar9 = *(uint *)(uVar4 + 0x1c);
      puVar8 = *(undefined1 **)(uVar4 + 0x34);
      if (puVar8 < *(undefined1 **)(uVar4 + 0x30)) {
        local_10 = *(undefined1 **)(uVar4 + 0x30) + (-1 - (int)puVar8);
      }
      else {
        local_10 = (undefined1 *)(*(int *)(uVar4 + 0x2c) - (int)puVar8);
      }
      if (param_3 == 0) goto LAB_00433f8f;
      *puVar2 = (uint)(param_3 != 1) * 2 + 7;
      goto LAB_00434424;
    case 1:
switchD_00433ee0_caseD_1:
      for (; uVar9 < puVar2[3]; uVar9 = uVar9 + 8) {
        if (param_2 == (int *)0x0) {
LAB_00434491:
          *(uint *)(uVar4 + 0x20) = param_1;
          *(uint *)(uVar4 + 0x1c) = uVar9;
          piVar5[1] = 0;
          piVar5[2] = (int)(pbVar10 + (piVar5[2] - *piVar5));
          *piVar5 = (int)pbVar10;
          *(undefined1 **)(uVar4 + 0x34) = puVar8;
          FUN_00434d30(uVar4,(int)piVar5,param_3);
          return;
        }
        param_2 = (int *)((int)param_2 + -1);
        param_3 = 0;
        param_1 = param_1 | (uint)*pbVar10 << ((byte)uVar9 & 0x1f);
        pbVar10 = pbVar10 + 1;
      }
      local_c = (byte *)(puVar2[2] + (*(uint *)(&DAT_512d50 + puVar2[3] * 4) & param_1) * 8);
      param_1 = param_1 >> (local_c[1] & 0x1f);
      uVar9 = uVar9 - local_c[1];
      bVar1 = *local_c;
      uVar6 = (uint)bVar1;
      if (uVar6 == 0) {
        puVar2[2] = *(uint *)(local_c + 4);
        *puVar2 = 6;
        goto LAB_00434424;
      }
      if ((bVar1 & 0x10) != 0) {
        puVar2[2] = uVar6 & 0xf;
        puVar2[1] = *(uint *)(local_c + 4);
        *puVar2 = 2;
        goto LAB_00434424;
      }
      if ((bVar1 & 0x40) == 0) goto LAB_004341b4;
      if ((bVar1 & 0x20) != 0) {
        *puVar2 = 7;
        goto LAB_00434424;
      }
      *puVar2 = 9;
      piVar5[6] = (int)"invalid literal/length code";
      param_3 = -3;
      goto LAB_00434435;
    case 2:
      uVar6 = puVar2[2];
      for (; uVar9 < uVar6; uVar9 = uVar9 + 8) {
        if (param_2 == (int *)0x0) goto LAB_00434491;
        param_2 = (int *)((int)param_2 - 1);
        param_3 = 0;
        param_1 = param_1 | (uint)*pbVar10 << ((byte)uVar9 & 0x1f);
        pbVar10 = pbVar10 + 1;
      }
      puVar2[1] = puVar2[1] + (*(uint *)(&DAT_512d50 + uVar6 * 4) & param_1);
      param_1 = param_1 >> ((byte)uVar6 & 0x1f);
      uVar9 = uVar9 - uVar6;
      puVar2[3] = (uint)*(byte *)((int)puVar2 + 0x11);
      puVar2[2] = puVar2[6];
      *puVar2 = 3;
      break;
    case 3:
      break;
    case 4:
      uVar6 = puVar2[2];
      for (; uVar9 < uVar6; uVar9 = uVar9 + 8) {
        if (param_2 == (int *)0x0) goto LAB_00434491;
        param_2 = (int *)((int)param_2 - 1);
        param_3 = 0;
        param_1 = param_1 | (uint)*pbVar10 << ((byte)uVar9 & 0x1f);
        pbVar10 = pbVar10 + 1;
      }
      puVar2[3] = puVar2[3] + (*(uint *)(&DAT_512d50 + uVar6 * 4) & param_1);
      param_1 = param_1 >> ((byte)uVar6 & 0x1f);
      uVar9 = uVar9 - uVar6;
      *puVar2 = 5;
    case 5:
      local_8 = puVar8 + -puVar2[3];
      if (local_8 < *(undefined1 **)(uVar4 + 0x28)) {
        do {
          local_8 = local_8 + (*(int *)(uVar4 + 0x2c) - (int)*(undefined1 **)(uVar4 + 0x28));
        } while (local_8 < *(undefined1 **)(uVar4 + 0x28));
      }
      uVar6 = puVar2[1];
      while (uVar6 != 0) {
        puVar7 = puVar8;
        if (local_10 == (undefined1 *)0x0) {
          if (puVar8 == *(undefined1 **)(uVar4 + 0x2c)) {
            local_10 = *(undefined1 **)(uVar4 + 0x30);
            puVar7 = *(undefined1 **)(uVar4 + 0x28);
            if (local_10 != puVar7) {
              if (puVar7 < local_10) {
                local_10 = local_10 + (-1 - (int)puVar7);
              }
              else {
                local_10 = *(undefined1 **)(uVar4 + 0x2c) + -(int)puVar7;
              }
              puVar8 = puVar7;
              if (local_10 != (undefined1 *)0x0) goto LAB_00434329;
            }
          }
          *(undefined1 **)(uVar4 + 0x34) = puVar8;
          param_3 = FUN_00434d30(uVar4,(int)piVar5,param_3);
          puVar7 = *(undefined1 **)(uVar4 + 0x34);
          puVar8 = *(undefined1 **)(uVar4 + 0x30);
          if (puVar7 < puVar8) {
            local_10 = puVar8 + (-1 - (int)puVar7);
          }
          else {
            local_10 = (undefined1 *)(*(int *)(uVar4 + 0x2c) - (int)puVar7);
          }
          if ((puVar7 == *(undefined1 **)(uVar4 + 0x2c)) &&
             (puVar3 = *(undefined1 **)(uVar4 + 0x28), puVar8 != puVar3)) {
            puVar7 = puVar3;
            if (puVar3 < puVar8) {
              local_10 = puVar8 + (-1 - (int)puVar3);
            }
            else {
              local_10 = *(undefined1 **)(uVar4 + 0x2c) + -(int)puVar3;
            }
          }
          if (local_10 == (undefined1 *)0x0) goto LAB_004344cc;
        }
LAB_00434329:
        *puVar7 = *local_8;
        puVar8 = puVar7 + 1;
        local_8 = local_8 + 1;
        local_10 = local_10 + -1;
        param_3 = 0;
        if (local_8 == *(undefined1 **)(uVar4 + 0x2c)) {
          local_8 = *(undefined1 **)(uVar4 + 0x28);
        }
        puVar2[1] = puVar2[1] - 1;
        uVar6 = puVar2[1];
      }
LAB_0043441e:
      *puVar2 = 0;
      goto LAB_00434424;
    case 6:
      if (local_10 == (undefined1 *)0x0) {
        if (puVar8 == *(undefined1 **)(uVar4 + 0x2c)) {
          local_10 = *(undefined1 **)(uVar4 + 0x30);
          puVar7 = *(undefined1 **)(uVar4 + 0x28);
          if (local_10 != puVar7) {
            if (puVar7 < local_10) {
              local_10 = local_10 + (-1 - (int)puVar7);
            }
            else {
              local_10 = *(undefined1 **)(uVar4 + 0x2c) + -(int)puVar7;
            }
            puVar8 = puVar7;
            if (local_10 != (undefined1 *)0x0) goto LAB_00434403;
          }
        }
        *(undefined1 **)(uVar4 + 0x34) = puVar8;
        param_3 = FUN_00434d30(uVar4,(int)piVar5,param_3);
        puVar7 = *(undefined1 **)(uVar4 + 0x34);
        puVar8 = *(undefined1 **)(uVar4 + 0x30);
        if (puVar7 < puVar8) {
          local_10 = puVar8 + (-1 - (int)puVar7);
        }
        else {
          local_10 = (undefined1 *)(*(int *)(uVar4 + 0x2c) - (int)puVar7);
        }
        if ((puVar7 == *(undefined1 **)(uVar4 + 0x2c)) &&
           (puVar3 = *(undefined1 **)(uVar4 + 0x28), puVar8 != puVar3)) {
          puVar7 = puVar3;
          if (puVar3 < puVar8) {
            local_10 = puVar8 + (-1 - (int)puVar3);
          }
          else {
            local_10 = *(undefined1 **)(uVar4 + 0x2c) + -(int)puVar3;
          }
        }
        if (local_10 == (undefined1 *)0x0) {
LAB_004344cc:
          *(uint *)(uVar4 + 0x20) = param_1;
          *(uint *)(uVar4 + 0x1c) = uVar9;
          piVar5[1] = (int)param_2;
          piVar5[2] = (int)(pbVar10 + (piVar5[2] - *piVar5));
          goto LAB_00434454;
        }
      }
LAB_00434403:
      *puVar7 = (char)puVar2[2];
      puVar8 = puVar7 + 1;
      local_10 = local_10 + -1;
      param_3 = 0;
      goto LAB_0043441e;
    case 7:
      if (7 < uVar9) {
        uVar9 = uVar9 - 8;
        param_2 = (int *)((int)param_2 + 1);
        pbVar10 = pbVar10 + -1;
      }
      *(undefined1 **)(uVar4 + 0x34) = puVar8;
      param_3 = FUN_00434d30(uVar4,(int)piVar5,param_3);
      puVar8 = *(undefined1 **)(uVar4 + 0x34);
      if (*(undefined1 **)(uVar4 + 0x30) == puVar8) {
        *puVar2 = 8;
        goto switchD_00433ee0_caseD_8;
      }
      *(uint *)(uVar4 + 0x20) = param_1;
      *(uint *)(uVar4 + 0x1c) = uVar9;
      piVar5[1] = (int)param_2;
      piVar5[2] = (int)(pbVar10 + (piVar5[2] - *piVar5));
      puVar7 = puVar8;
      goto LAB_00434454;
    case 8:
switchD_00433ee0_caseD_8:
      param_3 = 1;
      goto LAB_00434435;
    case 9:
      *(uint *)(uVar4 + 0x20) = param_1;
      *(uint *)(uVar4 + 0x1c) = uVar9;
      piVar5[1] = (int)param_2;
      piVar5[2] = (int)(pbVar10 + (piVar5[2] - *piVar5));
      param_3 = -3;
      goto LAB_00434454;
    }
    for (; uVar9 < puVar2[3]; uVar9 = uVar9 + 8) {
      if (param_2 == (int *)0x0) goto LAB_00434491;
      param_2 = (int *)((int)param_2 + -1);
      param_3 = 0;
      param_1 = param_1 | (uint)*pbVar10 << ((byte)uVar9 & 0x1f);
      pbVar10 = pbVar10 + 1;
    }
    local_c = (byte *)(puVar2[2] + (*(uint *)(&DAT_512d50 + puVar2[3] * 4) & param_1) * 8);
    param_1 = param_1 >> (local_c[1] & 0x1f);
    bVar1 = *local_c;
    uVar6 = (uint)bVar1;
    uVar9 = uVar9 - local_c[1];
    if ((bVar1 & 0x10) == 0) {
      if ((bVar1 & 0x40) != 0) {
        *puVar2 = 9;
        piVar5[6] = (int)"invalid distance code";
        param_3 = -3;
        goto LAB_00434435;
      }
LAB_004341b4:
      puVar2[3] = uVar6;
      puVar2[2] = (uint)(local_c + *(int *)(local_c + 4) * 8);
    }
    else {
      puVar2[2] = uVar6 & 0xf;
      puVar2[3] = *(uint *)(local_c + 4);
      *puVar2 = 4;
    }
LAB_00434424:
    uVar6 = *puVar2;
  }
  param_3 = -2;
LAB_00434435:
  *(uint *)(uVar4 + 0x20) = param_1;
  *(uint *)(uVar4 + 0x1c) = uVar9;
  piVar5[1] = (int)param_2;
  piVar5[2] = (int)(pbVar10 + (piVar5[2] - *piVar5));
  puVar7 = puVar8;
LAB_00434454:
  *piVar5 = (int)pbVar10;
  *(undefined1 **)(uVar4 + 0x34) = puVar7;
  FUN_00434d30(uVar4,(int)piVar5,param_3);
  return;
}

// ===== 0x4345b0  FUN_004345b0  (20 байт)
void __cdecl FUN_004345b0(undefined4 param_1,int param_2)

{
  (**(code **)(param_2 + 0x24))(*(undefined4 *)(param_2 + 0x28),param_1);
  return;
}

// ===== 0x4345d0  FUN_004345d0  (1243 байт)
undefined4 __thiscall
FUN_004345d0(void *this,uint param_1,uint param_2,int param_3,int param_4,uint *param_5,int param_6,
            uint *param_7,uint *param_8)

{
  uint *puVar1;
  undefined4 uVar2;
  uint *in_EAX;
  int *piVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  undefined4 *puVar11;
  uint uVar12;
  int iVar13;
  byte bVar14;
  uint uVar15;
  int iVar16;
  int iVar17;
  uint uVar18;
  uint local_fc;
  uint local_f8;
  int local_f4;
  uint *local_ec;
  uint *local_e8;
  uint local_e0;
  uint local_dc;
  undefined4 local_d8;
  uint local_d4;
  int local_d0;
  int local_cc;
  uint local_bc [47];
  
  uVar15 = 0;
  local_bc[0] = 0;
  local_bc[1] = 0;
  local_bc[2] = 0;
  local_bc[3] = 0;
  local_bc[4] = 0;
  local_bc[5] = 0;
  local_bc[6] = 0;
  local_bc[7] = 0;
  local_bc[8] = 0;
  local_bc[9] = 0;
  local_bc[10] = 0;
  local_bc[0xb] = 0;
  local_bc[0xc] = 0;
  local_bc[0xd] = 0;
  local_bc[0xe] = 0;
  local_bc[0xf] = 0;
  piVar3 = this;
  uVar12 = param_1;
  do {
    local_bc[*piVar3] = local_bc[*piVar3] + 1;
    piVar3 = piVar3 + 1;
    uVar12 = uVar12 - 1;
  } while (uVar12 != 0);
  if (local_bc[0] == param_1) {
    *param_5 = 0;
    *in_EAX = 0;
  }
  else {
    local_f8 = 1;
    do {
      if (local_bc[local_f8] != 0) break;
      if (local_bc[local_f8 + 1] != 0) {
        local_f8 = local_f8 + 1;
        break;
      }
      if (local_bc[local_f8 + 2] != 0) {
        local_f8 = local_f8 + 2;
        break;
      }
      if (local_bc[local_f8 + 3] != 0) {
        local_f8 = local_f8 + 3;
        break;
      }
      if (local_bc[local_f8 + 4] != 0) {
        local_f8 = local_f8 + 4;
        break;
      }
      local_f8 = local_f8 + 5;
    } while (local_f8 < 0x10);
    local_fc = *in_EAX;
    if (*in_EAX < local_f8) {
      local_fc = local_f8;
    }
    uVar12 = 0xf;
    do {
      if (local_bc[uVar12] != 0) break;
      uVar12 = uVar12 - 1;
    } while (uVar12 != 0);
    if (uVar12 < local_fc) {
      local_fc = uVar12;
    }
    iVar13 = 1 << ((byte)local_f8 & 0x1f);
    *in_EAX = local_fc;
    for (uVar7 = local_f8; uVar7 < uVar12; uVar7 = uVar7 + 1) {
      if ((int)(iVar13 - local_bc[uVar7]) < 0) {
        return 0xfffffffd;
      }
      iVar13 = (iVar13 - local_bc[uVar7]) * 2;
    }
    uVar7 = local_bc[uVar12];
    iVar13 = iVar13 - uVar7;
    if (iVar13 < 0) {
      return 0xfffffffd;
    }
    local_bc[uVar12] = uVar7 + iVar13;
    iVar8 = 0;
    iVar17 = uVar12 - 1;
    local_bc[0x11] = 0;
    if (iVar17 != 0) {
      iVar16 = 0;
      do {
        iVar8 = iVar8 + *(int *)((int)local_bc + iVar16 + 4);
        iVar17 = iVar17 + -1;
        *(int *)((int)local_bc + iVar16 + 0x48) = iVar8;
        iVar16 = iVar16 + 4;
      } while (iVar17 != 0);
    }
    uVar7 = 0;
    do {
      iVar8 = *(int *)this;
      this = (void *)((int)this + 4);
      if (iVar8 != 0) {
        uVar18 = local_bc[iVar8 + 0x10];
        param_8[uVar18] = uVar7;
        local_bc[iVar8 + 0x10] = uVar18 + 1;
      }
      uVar7 = uVar7 + 1;
    } while (uVar7 < param_1);
    uVar7 = local_bc[uVar12 + 0x10];
    local_ec = param_8;
    uVar18 = 0;
    iVar8 = -local_fc;
    local_e0 = 0;
    local_bc[0x10] = 0;
    local_f4 = -1;
    local_bc[0x20] = 0;
    local_dc = 0;
    if ((int)local_f8 <= (int)uVar12) {
      local_cc = local_f8 - 1;
      local_e8 = local_bc + local_f8;
      do {
        uVar6 = *local_e8;
        uVar2 = local_d8;
        while (local_d8 = uVar2, uVar6 != 0) {
          local_d8._2_2_ = (undefined2)((uint)uVar2 >> 0x10);
          uVar9 = uVar6 - 1;
          local_d0 = iVar8 + local_fc;
          if (local_d0 < (int)local_f8) {
            iVar17 = iVar8 - local_fc;
            do {
              iVar16 = local_f4 + 1;
              iVar8 = iVar8 + local_fc;
              iVar17 = iVar17 + local_fc;
              local_d0 = local_d0 + local_fc;
              uVar15 = uVar12 - iVar8;
              if (local_fc < uVar12 - iVar8) {
                uVar15 = local_fc;
              }
              uVar10 = local_f8 - iVar8;
              uVar18 = 1 << ((byte)uVar10 & 0x1f);
              if ((uVar6 < uVar18) &&
                 (iVar4 = uVar18 + (-1 - uVar9), puVar1 = local_e8, uVar10 < uVar15)) {
                while (uVar10 = uVar10 + 1, uVar10 < uVar15) {
                  uVar18 = puVar1[1];
                  uVar5 = iVar4 * 2;
                  if (uVar5 < uVar18 || uVar5 - uVar18 == 0) break;
                  iVar4 = uVar5 - uVar18;
                  puVar1 = puVar1 + 1;
                }
              }
              uVar18 = 1 << ((byte)uVar10 & 0x1f);
              uVar15 = *param_7 + uVar18;
              if (0x5a0 < uVar15) {
                return 0xfffffffd;
              }
              local_dc = param_6 + *param_7 * 8;
              local_bc[local_f4 + 0x21] = local_dc;
              *param_7 = uVar15;
              if (iVar16 == 0) {
                *param_5 = local_dc;
              }
              else {
                local_bc[local_f4 + 0x11] = local_e0;
                uVar5 = local_e0 >> ((byte)iVar17 & 0x1f);
                uVar15 = local_bc[local_f4 + 0x20];
                local_d8._0_2_ = CONCAT11((undefined1)local_fc,(byte)uVar10);
                local_d4 = ((int)(local_dc - uVar15) >> 3) - uVar5;
                *(undefined4 *)(uVar15 + uVar5 * 8) = local_d8;
                *(uint *)(uVar15 + 4 + uVar5 * 8) = local_d4;
              }
              uVar15 = local_e0;
              local_f4 = iVar16;
            } while (local_d0 < (int)local_f8);
          }
          bVar14 = (byte)iVar8;
          if (local_ec < param_8 + uVar7) {
            local_d4 = *local_ec;
            if (local_d4 < param_2) {
              local_d8._0_1_ = (local_d4 < 0x100) - 1U & 0x60;
            }
            else {
              iVar17 = (local_d4 - param_2) * 4;
              local_d8._0_1_ = *(char *)(iVar17 + param_4) + 0x50;
              local_d4 = *(uint *)(iVar17 + param_3);
            }
            local_ec = local_ec + 1;
          }
          else {
            local_d8._0_1_ = 0xc0;
          }
          local_d8 = CONCAT31(CONCAT21(local_d8._2_2_,(char)local_f8 - bVar14),(byte)local_d8);
          iVar17 = 1 << ((char)local_f8 - bVar14 & 0x1f);
          uVar6 = uVar15 >> (bVar14 & 0x1f);
          if (uVar6 < uVar18) {
            puVar11 = (undefined4 *)(local_dc + uVar6 * 8);
            do {
              *puVar11 = local_d8;
              puVar11[1] = local_d4;
              uVar6 = uVar6 + iVar17;
              puVar11 = puVar11 + iVar17 * 2;
              uVar15 = local_e0;
            } while (uVar6 < uVar18);
          }
          uVar10 = 1 << ((byte)local_cc & 0x1f);
          uVar6 = uVar15 & uVar10;
          while (uVar6 != 0) {
            uVar15 = uVar15 ^ uVar10;
            uVar10 = uVar10 >> 1;
            uVar6 = uVar15 & uVar10;
          }
          uVar15 = uVar15 ^ uVar10;
          uVar6 = uVar9;
          local_e0 = uVar15;
          uVar2 = local_d8;
          if (((1 << (bVar14 & 0x1f)) - 1U & uVar15) != local_bc[local_f4 + 0x10]) {
            do {
              iVar8 = iVar8 - local_fc;
              iVar17 = local_f4 + 0xf;
              local_f4 = local_f4 + -1;
            } while (((1 << ((byte)iVar8 & 0x1f)) - 1U & uVar15) != local_bc[iVar17]);
          }
        }
        local_e8 = local_e8 + 1;
        local_f8 = local_f8 + 1;
        local_cc = local_cc + 1;
      } while ((int)local_f8 <= (int)uVar12);
    }
    if ((iVar13 != 0) && (uVar12 != 1)) {
      return 0xfffffffb;
    }
  }
  return 0;
}

// ===== 0x434ac0  FUN_00434ac0  (163 байт)
int __cdecl FUN_00434ac0(void *param_1,int *param_2,uint *param_3,int param_4,int param_5)

{
  uint *puVar1;
  int iVar2;
  uint local_4;
  
  local_4 = 0;
  puVar1 = (uint *)(**(code **)(param_5 + 0x20))(*(undefined4 *)(param_5 + 0x28),0x13,4);
  if (puVar1 == (uint *)0x0) {
    return -4;
  }
  iVar2 = FUN_004345d0(param_1,0x13,0x13,0,0,param_3,param_4,&local_4,puVar1);
  if (iVar2 == -3) {
    *(char **)(param_5 + 0x18) = "oversubscribed dynamic bit lengths tree";
    (**(code **)(param_5 + 0x24))(*(undefined4 *)(param_5 + 0x28),puVar1);
    return -3;
  }
  if ((iVar2 == -5) || (*param_2 == 0)) {
    *(char **)(param_5 + 0x18) = "incomplete dynamic bit lengths tree";
    iVar2 = -3;
  }
  (**(code **)(param_5 + 0x24))(*(undefined4 *)(param_5 + 0x28),puVar1);
  return iVar2;
}

// ===== 0x434b70  FUN_00434b70  (387 байт)
int __cdecl
FUN_00434b70(uint param_1,uint param_2,void *param_3,int *param_4,int *param_5,uint *param_6,
            uint *param_7,int param_8,int param_9)

{
  uint *puVar1;
  int iVar2;
  uint local_4;
  
  local_4 = 0;
  puVar1 = (uint *)(**(code **)(param_9 + 0x20))(*(undefined4 *)(param_9 + 0x28),0x120,4);
  if (puVar1 == (uint *)0x0) {
    return -4;
  }
  iVar2 = FUN_004345d0(param_3,param_1,0x101,0x4e01d8,0x4e0258,param_6,param_8,&local_4,puVar1);
  if (iVar2 == 0) {
    if (*param_4 != 0) {
      iVar2 = FUN_004345d0((void *)((int)param_3 + param_1 * 4),param_2,0,0x4e02d8,0x4e0350,param_7,
                           param_8,&local_4,puVar1);
      if (iVar2 == 0) {
        if ((*param_5 != 0) || (param_1 < 0x102)) {
          (**(code **)(param_9 + 0x24))(*(undefined4 *)(param_9 + 0x28),puVar1);
          return 0;
        }
      }
      else {
        if (iVar2 == -3) {
          *(char **)(param_9 + 0x18) = "oversubscribed distance tree";
          (**(code **)(param_9 + 0x24))(*(undefined4 *)(param_9 + 0x28),puVar1);
          return -3;
        }
        if (iVar2 == -5) {
          *(char **)(param_9 + 0x18) = "incomplete distance tree";
          (**(code **)(param_9 + 0x24))(*(undefined4 *)(param_9 + 0x28),puVar1);
          return -3;
        }
        if (iVar2 == -4) goto LAB_00434c9d;
      }
      *(char **)(param_9 + 0x18) = "empty distance tree with lengths";
      iVar2 = -3;
LAB_00434c9d:
      (**(code **)(param_9 + 0x24))(*(undefined4 *)(param_9 + 0x28),puVar1);
      return iVar2;
    }
  }
  else {
    if (iVar2 == -3) {
      *(char **)(param_9 + 0x18) = "oversubscribed literal/length tree";
      (**(code **)(param_9 + 0x24))(*(undefined4 *)(param_9 + 0x28),puVar1);
      return -3;
    }
    if (iVar2 == -4) goto LAB_00434ce0;
  }
  *(char **)(param_9 + 0x18) = "incomplete literal/length tree";
  iVar2 = -3;
LAB_00434ce0:
  (**(code **)(param_9 + 0x24))(*(undefined4 *)(param_9 + 0x28),puVar1);
  return iVar2;
}

// ===== 0x434d00  FUN_00434d00  (46 байт)
undefined4 __cdecl
FUN_00434d00(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,undefined4 *param_4)

{
  *param_1 = DAT_511c48;
  *param_2 = DAT_511c4c;
  *param_3 = &DAT_511c50;
  *param_4 = &DAT_512c50;
  return 0;
}

// ===== 0x434d30  FUN_00434d30  (300 байт)
int __cdecl FUN_00434d30(int param_1,int param_2,int param_3)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  uint uVar3;
  undefined4 *puVar4;
  uint uVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 *local_4;
  
  puVar4 = *(undefined4 **)(param_1 + 0x34);
  local_4 = *(undefined4 **)(param_2 + 0xc);
  puVar6 = *(undefined4 **)(param_1 + 0x30);
  if (puVar4 < puVar6) {
    puVar4 = *(undefined4 **)(param_1 + 0x2c);
  }
  uVar3 = *(uint *)(param_2 + 0x10);
  uVar5 = (int)puVar4 - (int)puVar6;
  if (uVar3 < (uint)((int)puVar4 - (int)puVar6)) {
    uVar5 = uVar3;
  }
  if ((uVar5 != 0) && (param_3 == -5)) {
    param_3 = 0;
  }
  *(uint *)(param_2 + 0x10) = uVar3 - uVar5;
  *(uint *)(param_2 + 0x14) = *(int *)(param_2 + 0x14) + uVar5;
  if (*(code **)(param_1 + 0x38) != (code *)0x0) {
    uVar1 = (**(code **)(param_1 + 0x38))(*(undefined4 *)(param_1 + 0x3c),puVar6,uVar5);
    *(undefined4 *)(param_1 + 0x3c) = uVar1;
    *(undefined4 *)(param_2 + 0x30) = uVar1;
  }
  puVar4 = puVar6;
  puVar7 = local_4;
  for (uVar3 = uVar5 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
    *puVar7 = *puVar4;
    puVar4 = puVar4 + 1;
    puVar7 = puVar7 + 1;
  }
  for (uVar3 = uVar5 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
    *(undefined1 *)puVar7 = *(undefined1 *)puVar4;
    puVar4 = (undefined4 *)((int)puVar4 + 1);
    puVar7 = (undefined4 *)((int)puVar7 + 1);
  }
  local_4 = (undefined4 *)((int)local_4 + uVar5);
  puVar2 = (undefined1 *)((int)puVar6 + uVar5);
  if (puVar2 == *(undefined1 **)(param_1 + 0x2c)) {
    puVar4 = *(undefined4 **)(param_1 + 0x28);
    if (*(undefined1 **)(param_1 + 0x34) == *(undefined1 **)(param_1 + 0x2c)) {
      *(undefined4 **)(param_1 + 0x34) = puVar4;
    }
    uVar3 = *(uint *)(param_2 + 0x10);
    uVar5 = *(int *)(param_1 + 0x34) - (int)puVar4;
    if (uVar3 < uVar5) {
      uVar5 = uVar3;
    }
    if ((uVar5 != 0) && (param_3 == -5)) {
      param_3 = 0;
    }
    *(uint *)(param_2 + 0x10) = uVar3 - uVar5;
    *(uint *)(param_2 + 0x14) = *(int *)(param_2 + 0x14) + uVar5;
    if (*(code **)(param_1 + 0x38) != (code *)0x0) {
      uVar1 = (**(code **)(param_1 + 0x38))(*(undefined4 *)(param_1 + 0x3c),puVar4,uVar5);
      *(undefined4 *)(param_1 + 0x3c) = uVar1;
      *(undefined4 *)(param_2 + 0x30) = uVar1;
    }
    puVar6 = puVar4;
    puVar7 = local_4;
    for (uVar3 = uVar5 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
      *puVar7 = *puVar6;
      puVar6 = puVar6 + 1;
      puVar7 = puVar7 + 1;
    }
    local_4 = (undefined4 *)((int)local_4 + uVar5);
    puVar2 = (undefined1 *)((int)puVar4 + uVar5);
    for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
      *(undefined1 *)puVar7 = *(undefined1 *)puVar6;
      puVar6 = (undefined4 *)((int)puVar6 + 1);
      puVar7 = (undefined4 *)((int)puVar7 + 1);
    }
  }
  *(undefined4 **)(param_2 + 0xc) = local_4;
  *(undefined1 **)(param_1 + 0x30) = puVar2;
  return param_3;
}

// ===== 0x434e60  FUN_00434e60  (917 байт)
undefined4 __cdecl
FUN_00434e60(int param_1,int param_2,int param_3,int param_4,int param_5,int *param_6)

{
  byte bVar1;
  byte bVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  byte *pbVar12;
  byte *pbVar13;
  undefined1 *puVar14;
  undefined1 *puVar15;
  undefined1 *puVar16;
  uint local_14;
  undefined1 *local_10;
  byte *local_c;
  
  uVar9 = *(uint *)(param_5 + 0x20);
  pbVar12 = (byte *)*param_6;
  local_14 = param_6[1];
  puVar16 = *(undefined1 **)(param_5 + 0x34);
  uVar4 = *(uint *)(param_5 + 0x1c);
  if (puVar16 < *(undefined1 **)(param_5 + 0x30)) {
    local_10 = *(undefined1 **)(param_5 + 0x30) + (-1 - (int)puVar16);
  }
  else {
    local_10 = (undefined1 *)(*(int *)(param_5 + 0x2c) - (int)puVar16);
  }
  uVar8 = *(uint *)(&DAT_512d50 + param_1 * 4);
  uVar3 = *(uint *)(&DAT_512d50 + param_2 * 4);
  local_c = pbVar12;
  do {
    for (; uVar4 < 0x14; uVar4 = uVar4 + 8) {
      local_14 = local_14 - 1;
      uVar9 = uVar9 | (uint)*pbVar12 << ((byte)uVar4 & 0x1f);
      pbVar12 = pbVar12 + 1;
      local_c = pbVar12;
    }
    bVar1 = *(byte *)(param_3 + (uVar8 & uVar9) * 8);
    uVar11 = (uint)bVar1;
    iVar7 = param_3 + (uVar8 & uVar9) * 8;
    bVar2 = *(byte *)(iVar7 + 1);
    uVar9 = uVar9 >> (bVar2 & 0x1f);
    if (uVar11 == 0) {
LAB_004350af:
      uVar4 = uVar4 - bVar2;
      *puVar16 = *(undefined1 *)(iVar7 + 4);
      puVar16 = puVar16 + 1;
      local_10 = local_10 + -1;
    }
    else {
      uVar4 = uVar4 - *(byte *)(iVar7 + 1);
      while ((bVar1 & 0x10) == 0) {
        if ((uVar11 & 0x40) != 0) {
          if ((uVar11 & 0x20) != 0) {
            uVar8 = param_6[1] - local_14;
            if (uVar4 >> 3 < param_6[1] - local_14) {
              uVar8 = uVar4 >> 3;
            }
            *(uint *)(param_5 + 0x20) = uVar9;
            *(uint *)(param_5 + 0x1c) = uVar4 + uVar8 * -8;
            param_6[1] = uVar8 + local_14;
            param_6[2] = param_6[2] + (((int)pbVar12 - uVar8) - *param_6);
            *param_6 = (int)pbVar12 - uVar8;
            *(undefined1 **)(param_5 + 0x34) = puVar16;
            return 1;
          }
          param_6[6] = (int)"invalid literal/length code";
          goto LAB_0043519f;
        }
        iVar5 = (*(uint *)(&DAT_512d50 + uVar11 * 4) & uVar9) + *(int *)(iVar7 + 4);
        bVar1 = *(byte *)(iVar7 + iVar5 * 8);
        uVar11 = (uint)bVar1;
        iVar7 = iVar7 + iVar5 * 8;
        bVar2 = *(byte *)(iVar7 + 1);
        uVar9 = uVar9 >> (bVar2 & 0x1f);
        if (uVar11 == 0) goto LAB_004350af;
        uVar4 = uVar4 - *(byte *)(iVar7 + 1);
      }
      uVar11 = uVar11 & 0xf;
      uVar6 = (*(uint *)(&DAT_512d50 + uVar11 * 4) & uVar9) + *(int *)(iVar7 + 4);
      uVar10 = uVar9 >> (sbyte)uVar11;
      for (uVar4 = uVar4 - uVar11; uVar4 < 0xf; uVar4 = uVar4 + 8) {
        local_14 = local_14 - 1;
        uVar10 = uVar10 | (uint)*pbVar12 << ((byte)uVar4 & 0x1f);
        pbVar12 = pbVar12 + 1;
        local_c = pbVar12;
      }
      iVar7 = param_4 + (uVar3 & uVar10) * 8;
      uVar9 = uVar10 >> (*(byte *)(iVar7 + 1) & 0x1f);
      uVar4 = uVar4 - *(byte *)(iVar7 + 1);
      bVar1 = *(byte *)(param_4 + (uVar3 & uVar10) * 8);
      while ((bVar1 & 0x10) == 0) {
        if ((bVar1 & 0x40) != 0) {
          param_6[6] = (int)"invalid distance code";
LAB_0043519f:
          uVar8 = uVar4 >> 3;
          if (param_6[1] - local_14 <= uVar4 >> 3) {
            uVar8 = param_6[1] - local_14;
          }
          *(uint *)(param_5 + 0x20) = uVar9;
          *(uint *)(param_5 + 0x1c) = uVar4 + uVar8 * -8;
          param_6[1] = uVar8 + local_14;
          iVar7 = *param_6;
          *param_6 = (int)pbVar12 - uVar8;
          param_6[2] = param_6[2] + (((int)pbVar12 - uVar8) - iVar7);
          *(undefined1 **)(param_5 + 0x34) = puVar16;
          return 0xfffffffd;
        }
        iVar5 = (*(uint *)(&DAT_512d50 + (uint)bVar1 * 4) & uVar9) + *(int *)(iVar7 + 4);
        pbVar13 = (byte *)(iVar7 + iVar5 * 8);
        iVar7 = iVar7 + iVar5 * 8;
        uVar9 = uVar9 >> (*(byte *)(iVar7 + 1) & 0x1f);
        uVar4 = uVar4 - *(byte *)(iVar7 + 1);
        bVar1 = *pbVar13;
      }
      uVar11 = bVar1 & 0xf;
      pbVar13 = pbVar12;
      pbVar12 = local_c;
      for (; uVar4 < uVar11; uVar4 = uVar4 + 8) {
        local_14 = local_14 - 1;
        uVar9 = uVar9 | (uint)*pbVar13 << ((byte)uVar4 & 0x1f);
        pbVar13 = pbVar12 + 1;
        pbVar12 = pbVar13;
      }
      uVar10 = *(uint *)(&DAT_512d50 + uVar11 * 4) & uVar9;
      uVar9 = uVar9 >> (sbyte)uVar11;
      local_10 = local_10 + -uVar6;
      puVar14 = puVar16 + -(uVar10 + *(int *)(iVar7 + 4));
      uVar4 = uVar4 - uVar11;
      puVar15 = *(undefined1 **)(param_5 + 0x28);
      local_c = pbVar12;
      if (puVar14 < puVar15) {
        do {
          puVar14 = puVar14 + (*(int *)(param_5 + 0x2c) - (int)puVar15);
        } while (puVar14 < puVar15);
        uVar11 = *(int *)(param_5 + 0x2c) - (int)puVar14;
        if (uVar11 < uVar6) {
          iVar7 = uVar6 - uVar11;
          do {
            *puVar16 = *puVar14;
            puVar16 = puVar16 + 1;
            puVar14 = puVar14 + 1;
            uVar11 = uVar11 - 1;
          } while (uVar11 != 0);
          puVar15 = *(undefined1 **)(param_5 + 0x28);
          do {
            *puVar16 = *puVar15;
            puVar16 = puVar16 + 1;
            puVar15 = puVar15 + 1;
            iVar7 = iVar7 + -1;
          } while (iVar7 != 0);
        }
        else {
          *puVar16 = *puVar14;
          puVar16[1] = puVar14[1];
          puVar16 = puVar16 + 2;
          puVar14 = puVar14 + 2;
          iVar7 = uVar6 - 2;
          do {
            *puVar16 = *puVar14;
            puVar16 = puVar16 + 1;
            puVar14 = puVar14 + 1;
            iVar7 = iVar7 + -1;
          } while (iVar7 != 0);
        }
      }
      else {
        *puVar16 = *puVar14;
        puVar16[1] = puVar14[1];
        puVar16 = puVar16 + 2;
        puVar14 = puVar14 + 2;
        iVar7 = uVar6 - 2;
        do {
          *puVar16 = *puVar14;
          puVar16 = puVar16 + 1;
          puVar14 = puVar14 + 1;
          iVar7 = iVar7 + -1;
        } while (iVar7 != 0);
      }
    }
    if ((local_10 < (undefined1 *)0x102) || (local_14 < 10)) {
      uVar8 = param_6[1] - local_14;
      if (uVar4 >> 3 < param_6[1] - local_14) {
        uVar8 = uVar4 >> 3;
      }
      *(uint *)(param_5 + 0x20) = uVar9;
      *(uint *)(param_5 + 0x1c) = uVar4 + uVar8 * -8;
      param_6[1] = uVar8 + local_14;
      param_6[2] = param_6[2] + (((int)pbVar12 - uVar8) - *param_6);
      *param_6 = (int)pbVar12 - uVar8;
      *(undefined1 **)(param_5 + 0x34) = puVar16;
      return 0;
    }
  } while( true );
}

// ===== 0x435200  FUN_00435200  (98 байт)
void FUN_00435200(undefined4 param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  uint unaff_retaddr;
  undefined4 local_40c;
  CHAR local_408 [512];
  undefined4 local_208 [129];
  uint local_4;
  
  local_4 = DAT_512dfc ^ unaff_retaddr;
  local_40c = 0;
  wsprintfA(local_408,
            "%s\n\nThe programm will be terminated.\n\nPress OK to copy this Message to the clipboard."
            ,param_1);
  puVar2 = &local_40c;
  puVar3 = local_208;
  for (iVar1 = 0x81; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_208,&DAT_4f7f84);
}

// ===== 0x435270  FUN_00435270  (84 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_00435270(undefined4 param_1)

{
  uint unaff_retaddr;
  CHAR local_104 [256];
  uint local_4;
  
  local_4 = DAT_512dfc ^ unaff_retaddr;
  wsprintfA(local_104,"File \"%s\" not found!",param_1);
  FUN_00435200(local_104);
  return;
}

// ===== 0x4352d0  FUN_004352d0  (84 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_004352d0(undefined4 param_1)

{
  uint unaff_retaddr;
  CHAR local_104 [256];
  uint local_4;
  
  local_4 = DAT_512dfc ^ unaff_retaddr;
  wsprintfA(local_104,"Error reading file \"%s\"!",param_1);
  FUN_00435200(local_104);
  return;
}

// ===== 0x435330  FUN_00435330  (84 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_00435330(undefined4 param_1)

{
  uint unaff_retaddr;
  CHAR local_104 [256];
  uint local_4;
  
  local_4 = DAT_512dfc ^ unaff_retaddr;
  wsprintfA(local_104,"Error writing file \"%s\"!",param_1);
  FUN_00435200(local_104);
  return;
}

// ===== 0x435390  FUN_00435390  (84 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_00435390(undefined4 param_1)

{
  uint unaff_retaddr;
  CHAR local_104 [256];
  uint local_4;
  
  local_4 = DAT_512dfc ^ unaff_retaddr;
  wsprintfA(local_104,"XML syntax error in file \"%s\".",param_1);
  FUN_00435200(local_104);
  return;
}

// ===== 0x4353f0  FUN_004353f0  (84 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_004353f0(undefined4 param_1)

{
  uint unaff_retaddr;
  CHAR local_104 [256];
  uint local_4;
  
  local_4 = DAT_512dfc ^ unaff_retaddr;
  wsprintfA(local_104,"Error opening file \"%s\"!",param_1);
  FUN_00435200(local_104);
  return;
}

// ===== 0x435450  FUN_00435450  (84 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_00435450(undefined4 param_1)

{
  uint unaff_retaddr;
  CHAR local_104 [256];
  uint local_4;
  
  local_4 = DAT_512dfc ^ unaff_retaddr;
  wsprintfA(local_104,"Path \"%s\" not found!",param_1);
  FUN_00435200(local_104);
  return;
}

// ===== 0x4354b0  FUN_004354b0  (349 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_004354b0(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  int iVar1;
  undefined4 *puVar2;
  uint unaff_retaddr;
  undefined1 local_410;
  undefined4 local_40f;
  undefined1 local_310;
  undefined4 local_30f;
  undefined1 local_210;
  undefined4 local_20f;
  CHAR local_110 [256];
  uint local_10;
  
  local_10 = DAT_512dfc ^ unaff_retaddr;
  local_410 = 0;
  puVar2 = &local_40f;
  for (iVar1 = 0x3f; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined2 *)puVar2 = 0;
  *(undefined1 *)((int)puVar2 + 2) = 0;
  local_210 = 0;
  puVar2 = &local_20f;
  for (iVar1 = 0x3f; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined2 *)puVar2 = 0;
  *(undefined1 *)((int)puVar2 + 2) = 0;
  local_310 = 0;
  puVar2 = &local_30f;
  for (iVar1 = 0x3f; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined2 *)puVar2 = 0;
  *(undefined1 *)((int)puVar2 + 2) = 0;
  if (param_1 != (undefined4 *)0x0) {
    FUN_00413940(&local_410,param_1,0x100);
  }
  if (param_2 != (undefined4 *)0x0) {
    FUN_00413940(&local_210,param_2,0x100);
  }
  if (param_3 != (undefined4 *)0x0) {
    FUN_00413940(&local_310,param_3,0x100);
  }
  wsprintfA(local_110,"Action \"%s\" of object \"%s\" with actor \"%s\" not found",&local_310);
  FUN_00435200(local_110);
  return;
}

// ===== 0x435610  FUN_00435610  (194 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_00435610(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  uint unaff_retaddr;
  undefined1 local_210;
  undefined4 local_20f;
  CHAR local_110 [256];
  uint local_10;
  
  local_10 = DAT_512dfc ^ unaff_retaddr;
  local_210 = 0;
  puVar2 = &local_20f;
  for (iVar1 = 0x3f; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined2 *)puVar2 = 0;
  *(undefined1 *)((int)puVar2 + 2) = 0;
  if (param_1 != (undefined4 *)0x0) {
    FUN_00413940(&local_210,param_1,0x100);
  }
  wsprintfA(local_110,"Trick \"%s\" not found!");
  FUN_00435200(local_110);
  return;
}

// ===== 0x4356e0  FUN_004356e0  (194 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_004356e0(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  uint unaff_retaddr;
  undefined1 local_210;
  undefined4 local_20f;
  CHAR local_110 [256];
  uint local_10;
  
  local_10 = DAT_512dfc ^ unaff_retaddr;
  local_210 = 0;
  puVar2 = &local_20f;
  for (iVar1 = 0x3f; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined2 *)puVar2 = 0;
  *(undefined1 *)((int)puVar2 + 2) = 0;
  if (param_1 != (undefined4 *)0x0) {
    FUN_00413940(&local_210,param_1,0x100);
  }
  wsprintfA(local_110,"Object \"%s\" not defined!");
  FUN_00435200(local_110);
  return;
}

// ===== 0x4357b0  FUN_004357b0  (17 байт)
void __thiscall FUN_004357b0(void *this,undefined4 param_1)

{
  *(undefined4 *)((int)this + 0x5c) = param_1;
  *(undefined4 *)((int)this + 0x58) = 0;
  return;
}

// ===== 0x4357d0  FUN_004357d0  (4 байт)
undefined4 __fastcall FUN_004357d0(int param_1)

{
  return *(undefined4 *)(param_1 + 0x60);
}

// ===== 0x4357e0  FUN_004357e0  (4 байт)
undefined4 __fastcall FUN_004357e0(int param_1)

{
  return *(undefined4 *)(param_1 + 0x70);
}

// ===== 0x435810  World::random  (11 байт)  [high: Один вход к генератору World+0x8c: add ecx,0x8c и переход в слот +8 (range). Вызывают 0x4385dc (звук события), 0x478637 (поимка), 0x479090 (жест простоя)]
void __fastcall World::random(int param_1)

{
                    /* WARNING: Could not recover jumptable at 0x00435818. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(int *)(param_1 + 0x8c) + 8))();
  return;
}

// ===== 0x435820  FUN_00435820  (29 байт)
void __cdecl FUN_00435820(int param_1)

{
  char cVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 8);
  cVar1 = *(char *)(iVar2 + 0x15);
  while (cVar1 == '\0') {
    iVar2 = *(int *)(iVar2 + 8);
    cVar1 = *(char *)(iVar2 + 0x15);
  }
  return;
}

// ===== 0x435840  FUN_00435840  (28 байт)
void __cdecl FUN_00435840(int *param_1)

{
  char cVar1;
  int *piVar2;
  
  piVar2 = (int *)*param_1;
  cVar1 = *(char *)((int)piVar2 + 0x15);
  while (cVar1 == '\0') {
    piVar2 = (int *)*piVar2;
    cVar1 = *(char *)((int)piVar2 + 0x15);
  }
  return;
}

// ===== 0x435860  FUN_00435860  (87 байт)
void __fastcall FUN_00435860(int *param_1)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  
  iVar2 = *param_1;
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
      *param_1 = (int)piVar3;
      return;
    }
    iVar2 = *(int *)(iVar2 + 4);
    cVar1 = *(char *)(iVar2 + 0x15);
    while ((cVar1 == '\0' && (*param_1 == *(int *)(iVar2 + 8)))) {
      *param_1 = iVar2;
      iVar2 = *(int *)(iVar2 + 4);
      cVar1 = *(char *)(iVar2 + 0x15);
    }
    *param_1 = iVar2;
  }
  return;
}

// ===== 0x4358c0  FUN_004358c0  (154 байт)
void __fastcall FUN_004358c0(int param_1)

{
  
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

// ===== 0x435960  FUN_00435960  (91 байт)
void __fastcall FUN_00435960(int param_1)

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

// ===== 0x4359c0  FUN_004359c0  (24 байт)
void __fastcall FUN_004359c0(int param_1)

{
  if (*(int **)(param_1 + 8) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 8) + 4))();
  }
  *(undefined4 *)(param_1 + 8) = 0;
  return;
}

// ===== 0x4359e0  FUN_004359e0  (24 байт)
void __fastcall FUN_004359e0(int param_1)

{
  if (*(int **)(param_1 + 4) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 4) + 4))();
  }
  *(undefined4 *)(param_1 + 4) = 0;
  return;
}

// ===== 0x435a00  FUN_00435a00  (132 байт)
void __fastcall FUN_00435a00(int *param_1)

{
  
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

// ===== 0x435a90  FUN_00435a90  (134 байт)
void __fastcall FUN_00435a90(int param_1)

{
  
  if (*(int **)(param_1 + 0x14) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x14) + 4))();
  }
  *(undefined4 *)(param_1 + 0x14) = 0;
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

// ===== 0x435b20  FUN_00435b20  (68 байт)
void FUN_00435b20(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x180))();
  return;
}

// ===== 0x435b70  FUN_00435b70  (68 байт)
void FUN_00435b70(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x16c))();
  return;
}

// ===== 0x435bc0  FUN_00435bc0  (68 байт)
void FUN_00435bc0(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x168))();
  return;
}

// ===== 0x435c10  FUN_00435c10  (68 байт)
void FUN_00435c10(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x158))();
  return;
}

// ===== 0x435c60  FUN_00435c60  (68 байт)
void FUN_00435c60(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x154))();
  return;
}

// ===== 0x435cb0  FUN_00435cb0  (68 байт)
void FUN_00435cb0(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x118))();
  return;
}

// ===== 0x435d00  FUN_00435d00  (68 байт)
void FUN_00435d00(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x104))();
  return;
}

// ===== 0x435d50  FUN_00435d50  (68 байт)
void FUN_00435d50(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0xe0))();
  return;
}

// ===== 0x435da0  FUN_00435da0  (68 байт)
void FUN_00435da0(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0xd4))();
  return;
}

// ===== 0x435df0  FUN_00435df0  (68 байт)
void FUN_00435df0(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 200))();
  return;
}

// ===== 0x435e40  FUN_00435e40  (68 байт)
void FUN_00435e40(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0xc0))();
  return;
}

// ===== 0x435e90  FUN_00435e90  (68 байт)
void FUN_00435e90(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0xb8))();
  return;
}

// ===== 0x435ee0  FUN_00435ee0  (68 байт)
void FUN_00435ee0(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0xb4))();
  return;
}

// ===== 0x435f30  FUN_00435f30  (68 байт)
void FUN_00435f30(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0xac))();
  return;
}

// ===== 0x435f80  FUN_00435f80  (68 байт)
void FUN_00435f80(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0xa4))();
  return;
}

// ===== 0x435fd0  FUN_00435fd0  (68 байт)
void FUN_00435fd0(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x9c))();
  return;
}

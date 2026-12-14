// XML-разбор, Call.log
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x420030–0x422fb0, функций: 59.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x420030  FUN_00420030  (30 байт)
undefined4 * __thiscall FUN_00420030(void *this,byte param_1)

{
  FUN_0041ff90(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x420050  FUN_00420050  (31 байт)
void __fastcall FUN_00420050(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x200) + 2;
  *(int *)(param_1 + 0x200) = iVar1;
  if (iVar1 == *(int *)(param_1 + 0x204)) {
    FUN_0042abc0(param_1);
    return;
  }
  return;
}

// ===== 0x420070  FUN_00420070  (37 байт)
void __thiscall FUN_00420070(void *this,undefined2 param_1)

{
  if (*(int *)((int)this + 4) == *(int *)((int)this + 8)) {
    FUN_0042ac90(this);
  }
  **(undefined2 **)((int)this + 4) = param_1;
  *(int *)((int)this + 4) = *(int *)((int)this + 4) + 2;
  return;
}

// ===== 0x4200a0  FUN_004200a0  (97 байт)
void __fastcall FUN_004200a0(int *param_1)

{
  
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

// ===== 0x420110  FUN_00420110  (30 байт)
void __fastcall FUN_00420110(int param_1)

{
  if (*(int **)(param_1 + 0x208) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x208) + 4))();
  }
  *(undefined4 *)(param_1 + 0x208) = 0;
  return;
}

// ===== 0x420130  FUN_00420130  (122 байт)
void __fastcall FUN_00420130(int param_1)

{
  
  if (*(int **)(param_1 + 0x218) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x218) + 4))();
  }
  *(undefined4 *)(param_1 + 0x218) = 0;
  FUN_0042ac80((undefined4 *)(param_1 + 0x20c));
  if (*(int **)(param_1 + 0x208) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x208) + 4))();
  }
  *(undefined4 *)(param_1 + 0x208) = 0;
  return;
}

// ===== 0x4201b0  FUN_004201b0  (43 байт)
undefined4 __fastcall FUN_004201b0(int param_1)

{
  undefined2 *puVar1;
  undefined4 local_4;
  
  puVar1 = *(undefined2 **)(param_1 + 0x200);
  if (puVar1 == *(undefined2 **)(param_1 + 0x204)) {
    local_4 = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_4,&DAT_4ea5b8);
  }
  return CONCAT22((short)((uint)puVar1 >> 0x10),*puVar1);
}

// ===== 0x4201e0  FUN_004201e0  (68 байт)
undefined2 __fastcall FUN_004201e0(int param_1)

{
  undefined2 uVar1;
  undefined2 *puVar2;
  int local_4;
  
  puVar2 = *(undefined2 **)(param_1 + 0x200);
  if (puVar2 == *(undefined2 **)(param_1 + 0x204)) {
    local_4 = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_4,&DAT_4ea5b8);
  }
  uVar1 = *puVar2;
  *(undefined2 **)(param_1 + 0x200) = puVar2 + 1;
  if (puVar2 + 1 == *(undefined2 **)(param_1 + 0x204)) {
    local_4 = param_1;
    FUN_0042abc0(param_1);
  }
  return uVar1;
}

// ===== 0x420230  FUN_00420230  (439 байт)
undefined4 __fastcall FUN_00420230(int param_1)

{
  ushort uVar1;
  ushort *puVar2;
  undefined2 uVar3;
  undefined2 extraout_var;
  int *piVar4;
  undefined4 uVar5;
  int *piVar6;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  int *local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004898d0;
  local_10 = ExceptionList;
  local_14 = &stack0xffffffcc;
  puVar2 = *(ushort **)(param_1 + 0x200);
  piVar6 = (int *)(*(int *)(param_1 + 0x210) - *(int *)(param_1 + 0x20c) >> 1);
  local_18 = piVar6;
  if (puVar2 == *(ushort **)(param_1 + 0x204)) {
    local_1c = 0;
    local_14 = &stack0xffffffcc;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_1c,&DAT_4ea5b8);
  }
  if (((&DAT_501b58)[*puVar2] & 0x20) != 0) {
    local_8 = 0;
    uVar3 = FUN_004201e0(param_1);
    local_20 = (undefined1 *)CONCAT22(extraout_var,uVar3);
    if (*(int *)(param_1 + 0x210) == *(int *)(param_1 + 0x214)) {
      FUN_0042ac90((int *)(param_1 + 0x20c));
    }
    **(undefined2 **)(param_1 + 0x210) = local_20._0_2_;
    while( true ) {
      *(int *)(param_1 + 0x210) = *(int *)(param_1 + 0x210) + 2;
      puVar2 = *(ushort **)(param_1 + 0x200);
      if (puVar2 == *(ushort **)(param_1 + 0x204)) {
        local_24 = 0;
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&local_24,&DAT_4ea5b8);
      }
      if (((&DAT_501b58)[*puVar2] & 0x20) == 0) break;
      uVar1 = *puVar2;
      *(ushort **)(param_1 + 0x200) = puVar2 + 1;
      if (puVar2 + 1 == *(ushort **)(param_1 + 0x204)) {
        FUN_0042abc0(param_1);
      }
      if (*(int *)(param_1 + 0x210) == *(int *)(param_1 + 0x214)) {
        FUN_0042ac90((int *)(param_1 + 0x20c));
      }
      **(ushort **)(param_1 + 0x210) = uVar1;
      piVar6 = local_18;
    }
    local_8 = 2;
    piVar4 = FUN_00413d70((int *)&local_18,*(int *)(param_1 + 0x20c) + (int)piVar6 * 2,
                          *(undefined4 *)(param_1 + 0x210));
    local_8._0_1_ = 3;
    if ((undefined4 *)*piVar4 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar4)();
    }
    piVar4 = (int *)*piVar4;
    local_8 = CONCAT31(local_8._1_3_,2);
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
    local_20 = &stack0xffffffc8;
    *(int *)(param_1 + 0x210) = *(int *)(param_1 + 0x20c) + (int)piVar6 * 2;
    local_18 = (int *)0x0;
    uVar5 = (**(code **)(**(int **)(param_1 + 0x218) + 0xc))();
    local_8 = 0xffffffff;
    if (piVar4 != (int *)0x0) {
      uVar5 = (**(code **)(*piVar4 + 4))();
    }
    return CONCAT31((int3)((uint)uVar5 >> 8),1);
  }
  return (uint)puVar2 & 0xffffff00;
}

// ===== 0x420334  FUN_00420334  (6 байт)
undefined * Catch_00420334(void)

{
  return &DAT_42033a;
}

// ===== 0x420400  FUN_00420400  (187 байт)
uint __fastcall FUN_00420400(int param_1)

{
  ushort *puVar1;
  int local_4;
  
  puVar1 = *(ushort **)(param_1 + 0x200);
  if (puVar1 == *(ushort **)(param_1 + 0x204)) {
    local_4 = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_4,&DAT_4ea5b8);
  }
  if (((&DAT_501b58)[*puVar1] & 0x20) == 0) {
    return (uint)puVar1 & 0xffffff00;
  }
  *(ushort **)(param_1 + 0x200) = puVar1 + 1;
  local_4 = param_1;
  if (puVar1 + 1 == *(ushort **)(param_1 + 0x204)) {
    FUN_0042abc0(param_1);
  }
  if (*(int *)(param_1 + 0x200) != *(int *)(param_1 + 0x204)) {
    do {
      puVar1 = *(ushort **)(param_1 + 0x200);
      if (((&DAT_501b58)[*puVar1] & 0x20) == 0) {
        return CONCAT31((int3)((uint)puVar1 >> 8),1);
      }
      *(ushort **)(param_1 + 0x200) = puVar1 + 1;
      if (puVar1 + 1 == *(ushort **)(param_1 + 0x204)) {
        FUN_0042abc0(param_1);
      }
    } while (*(int *)(param_1 + 0x200) != *(int *)(param_1 + 0x204));
  }
  local_4 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_4,&DAT_4ea5b8);
}

// ===== 0x4204c0  FUN_004204c0  (227 байт)
void __fastcall FUN_004204c0(int param_1)

{
  short sVar1;
  short *psVar2;
  int local_4;
  
  psVar2 = *(short **)(param_1 + 0x200);
  if (psVar2 == *(short **)(param_1 + 0x204)) {
    local_4 = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_4,&DAT_4ea5b8);
  }
  sVar1 = *psVar2;
  *(short **)(param_1 + 0x200) = psVar2 + 1;
  local_4 = param_1;
  if (psVar2 + 1 == *(short **)(param_1 + 0x204)) {
    FUN_0042abc0(param_1);
  }
  while( true ) {
    if (sVar1 == 0x3e) {
      return;
    }
    if (sVar1 == 0x5b) {
      do {
        psVar2 = *(short **)(param_1 + 0x200);
        if (psVar2 == *(short **)(param_1 + 0x204)) {
          local_4 = 0;
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(&local_4,&DAT_4ea5b8);
        }
        sVar1 = *psVar2;
        *(short **)(param_1 + 0x200) = psVar2 + 1;
        if (psVar2 + 1 == *(short **)(param_1 + 0x204)) {
          FUN_0042abc0(param_1);
        }
      } while (sVar1 != 0x5d);
    }
    psVar2 = *(short **)(param_1 + 0x200);
    if (psVar2 == *(short **)(param_1 + 0x204)) break;
    sVar1 = *psVar2;
    *(short **)(param_1 + 0x200) = psVar2 + 1;
    if (psVar2 + 1 == *(short **)(param_1 + 0x204)) {
      FUN_0042abc0(param_1);
    }
  }
  local_4 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_4,&DAT_4ea5b8);
}

// ===== 0x4205b0  FUN_004205b0  (370 байт)
undefined4 __fastcall FUN_004205b0(int param_1)

{
  int *piVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  ushort *puVar5;
  void **ppvVar6;
  undefined4 uVar7;
  int iVar8;
  int *unaff_EBX;
  int local_14;
  undefined1 *local_10;
  
  iVar3 = *(int *)(param_1 + 0x210);
  iVar4 = *(int *)(param_1 + 0x20c);
  piVar1 = (int *)(param_1 + 0x20c);
  ppvVar6 = &pvStack_c;
  if (*(int *)(param_1 + 0x200) != *(int *)(param_1 + 0x204)) {
    do {
      puVar5 = *(ushort **)(param_1 + 0x200);
      if (((&DAT_501b58)[*puVar5] & 1) == 0) {
LAB_004206bc:
        iVar3 = (iVar3 - iVar4 >> 1) * 2;
        FUN_00413d70(&local_14,*piVar1 + iVar3,*(undefined4 *)(param_1 + 0x210));
        *(int *)(param_1 + 0x210) = *piVar1 + iVar3;
        local_10 = &stack0xffffffd8;
        uVar7 = (**(code **)(**(int **)(param_1 + 0x218) + 8))();
        if (unaff_EBX != (int *)0x0) {
          uVar7 = (**(code **)(*unaff_EBX + 4))();
        }
        return CONCAT31((int3)((uint)uVar7 >> 8),1);
      }
      if (puVar5 == *(ushort **)(param_1 + 0x204)) {
        local_10 = (undefined1 *)0x0;
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&local_10,&DAT_4ea5b8);
      }
      if ((*puVar5 == 0x3c) || (*puVar5 == 0x26)) goto LAB_004206bc;
      uVar2 = *puVar5;
      if (*(int *)(param_1 + 0x210) == *(int *)(param_1 + 0x214)) {
        FUN_0042ac90(piVar1);
      }
      **(ushort **)(param_1 + 0x210) = uVar2;
      *(int *)(param_1 + 0x210) = *(int *)(param_1 + 0x210) + 2;
      iVar8 = *(int *)(param_1 + 0x200) + 2;
      *(int *)(param_1 + 0x200) = iVar8;
      if (iVar8 == *(int *)(param_1 + 0x204)) {
        FUN_0042abc0(param_1);
      }
      ppvVar6 = ExceptionList;
    } while (*(int *)(param_1 + 0x200) != *(int *)(param_1 + 0x204));
  }
  local_10 = (undefined1 *)0x0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_10,&DAT_4ea5b8);
}

// ===== 0x420730  FUN_00420730  (410 байт)
undefined4 * __thiscall FUN_00420730(void *this,undefined4 *param_1)

{
  int *piVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  ushort *puVar5;
  undefined4 *puVar6;
  undefined2 uVar7;
  int *local_14;
  undefined4 local_10;
  
  local_10 = 0;
  if (*(ushort **)((int)this + 0x200) == *(ushort **)((int)this + 0x204)) {
    param_1 = (undefined4 *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&param_1,&DAT_4ea5b8);
  }
  if (((&DAT_501b58)[**(ushort **)((int)this + 0x200)] & 0x82) != 0) {
    iVar3 = *(int *)((int)this + 0x210);
    iVar4 = *(int *)((int)this + 0x20c);
    piVar1 = (int *)((int)this + 0x20c);
    uVar7 = FUN_004201e0((int)this);
    if (*(int *)((int)this + 0x210) == *(int *)((int)this + 0x214)) {
      FUN_0042ac90(piVar1);
    }
    **(undefined2 **)((int)this + 0x210) = uVar7;
    *(int *)((int)this + 0x210) = *(int *)((int)this + 0x210) + 2;
    if (*(int *)((int)this + 0x200) != *(int *)((int)this + 0x204)) {
      do {
        puVar5 = *(ushort **)((int)this + 0x200);
        if (((&DAT_501b58)[*puVar5] & 0xde) == 0) {
          iVar3 = (iVar3 - iVar4 >> 1) * 2;
          FUN_00413d70((int *)&local_14,*piVar1 + iVar3,*(undefined4 *)((int)this + 0x210));
          puVar6 = param_1;
          *(int *)((int)this + 0x210) = *piVar1 + iVar3;
          *param_1 = local_14;
          if (local_14 != (int *)0x0) {
            (**(code **)*local_14)();
          }
          if (local_14 == (int *)0x0) {
            return puVar6;
          }
          (**(code **)(*local_14 + 4))();
          return puVar6;
        }
        if (puVar5 == *(ushort **)((int)this + 0x204)) {
          local_10 = 0;
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(&local_10,&DAT_4ea5b8);
        }
        uVar2 = *puVar5;
        *(ushort **)((int)this + 0x200) = puVar5 + 1;
        if (puVar5 + 1 == *(ushort **)((int)this + 0x204)) {
          FUN_0042abc0((int)this);
        }
        if (*(int *)((int)this + 0x210) == *(int *)((int)this + 0x214)) {
          FUN_0042ac90(piVar1);
        }
        **(ushort **)((int)this + 0x210) = uVar2;
        *(int *)((int)this + 0x210) = *(int *)((int)this + 0x210) + 2;
      } while (*(int *)((int)this + 0x200) != *(int *)((int)this + 0x204));
    }
    param_1 = (undefined4 *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&param_1,&DAT_4ea5b8);
  }
  *param_1 = 0;
  return param_1;
}

// ===== 0x4208d0  FUN_004208d0  (235 байт)
undefined4 __thiscall FUN_004208d0(void *this,int *param_1)

{
  ushort *puVar1;
  int *piVar2;
  ushort *puVar3;
  
  piVar2 = param_1;
  puVar3 = *(ushort **)((int)this + 0x200);
  if (puVar3 == *(ushort **)((int)this + 0x204)) {
    param_1 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&param_1,&DAT_4ea5b8);
  }
  if ((*puVar3 < 0x30) || (0x39 < *puVar3)) {
    return (uint)puVar3 & 0xffffff00;
  }
  *param_1 = 0;
  if (*(int *)((int)this + 0x200) != *(int *)((int)this + 0x204)) {
    do {
      puVar1 = *(ushort **)((int)this + 0x200);
      if (*puVar1 < 0x30) {
LAB_004209b6:
        return CONCAT31((int3)((uint)puVar3 >> 8),1);
      }
      if (puVar1 == *(ushort **)((int)this + 0x204)) {
        param_1 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&param_1,&DAT_4ea5b8);
      }
      if (0x39 < *puVar1) goto LAB_004209b6;
      *piVar2 = (*puVar1 - 0x30) + *piVar2 * 10;
      puVar3 = (ushort *)(*(int *)((int)this + 0x200) + 2);
      *(ushort **)((int)this + 0x200) = puVar3;
      if (puVar3 == *(ushort **)((int)this + 0x204)) {
        puVar3 = (ushort *)FUN_0042abc0((int)this);
      }
    } while (*(int *)((int)this + 0x200) != *(int *)((int)this + 0x204));
  }
  param_1 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&param_1,&DAT_4ea5b8);
}

// ===== 0x4209d0  FUN_004209d0  (394 байт)
uint __thiscall FUN_004209d0(void *this,int *param_1)

{
  ushort *puVar1;
  int *piVar2;
  int iVar3;
  
  piVar2 = param_1;
  puVar1 = *(ushort **)((int)this + 0x200);
  if (puVar1 == *(ushort **)((int)this + 0x204)) {
    param_1 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&param_1,&DAT_4ea5b8);
  }
  if ((((*puVar1 < 0x30) || (0x39 < *puVar1)) && ((*puVar1 < 0x61 || (0x66 < *puVar1)))) &&
     ((*puVar1 < 0x41 || (0x46 < *puVar1)))) {
    return (uint)puVar1 & 0xffffff00;
  }
  *param_1 = 0;
  if (*(int *)((int)this + 0x200) != *(int *)((int)this + 0x204)) {
    do {
      puVar1 = *(ushort **)((int)this + 0x200);
      if (*puVar1 < 0x30) {
LAB_00420a5f:
        if (puVar1 == *(ushort **)((int)this + 0x204)) {
          param_1 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(&param_1,&DAT_4ea5b8);
        }
        if (((*puVar1 < 0x61) || (0x66 < *puVar1)) && ((*puVar1 < 0x41 || (0x46 < *puVar1)))) {
          return CONCAT31((int3)((uint)puVar1 >> 8),1);
        }
      }
      else {
        if (puVar1 == *(ushort **)((int)this + 0x204)) {
          param_1 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(&param_1,&DAT_4ea5b8);
        }
        if (0x39 < *puVar1) goto LAB_00420a5f;
      }
      if ((*puVar1 < 0x30) || (0x39 < *puVar1)) {
        if ((*puVar1 < 0x61) || (0x66 < *puVar1)) {
          iVar3 = *piVar2 * 0x10 + -0x37 + (uint)*puVar1;
        }
        else {
          iVar3 = *piVar2 * 0x10 + -0x57 + (uint)*puVar1;
        }
        *piVar2 = iVar3;
      }
      else {
        *piVar2 = (*piVar2 + 0xffffffd) * 0x10 + (uint)*puVar1;
      }
      iVar3 = *(int *)((int)this + 0x200) + 2;
      *(int *)((int)this + 0x200) = iVar3;
      if (iVar3 == *(int *)((int)this + 0x204)) {
        FUN_0042abc0((int)this);
      }
    } while (*(int *)((int)this + 0x200) != *(int *)((int)this + 0x204));
  }
  param_1 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&param_1,&DAT_4ea5b8);
}

// ===== 0x420b60  FUN_00420b60  (73 байт)
void __thiscall FUN_00420b60(void *this,short param_1)

{
  if (*(short **)((int)this + 0x200) == *(short **)((int)this + 0x204)) {
    _param_1 = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&param_1,&DAT_4ea5b8);
  }
  if (**(short **)((int)this + 0x200) != param_1) {
    _param_1 = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&param_1,&DAT_4ea67c);
  }
  return;
}

// ===== 0x420bb0  FUN_00420bb0  (1375 байт)
undefined4 __fastcall FUN_00420bb0(void *param_1)

{
  int *piVar1;
  ushort uVar2;
  int iVar3;
  ushort *puVar4;
  short sVar5;
  undefined2 uVar6;
  undefined4 uVar7;
  short *psVar8;
  int iVar9;
  int iVar10;
  short *psVar11;
  int *local_1c;
  int local_18;
  undefined1 *local_14;
  undefined1 *local_10;
  
  if (*(short **)((int)param_1 + 0x200) == *(short **)((int)param_1 + 0x204)) {
    local_1c = (int *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_1c,&DAT_4ea5b8);
  }
  FUN_00422c40(**(short **)((int)param_1 + 0x200) == 0x21,"Expected a \'!\'.");
  iVar9 = *(int *)((int)param_1 + 0x200) + 2;
  *(int *)((int)param_1 + 0x200) = iVar9;
  if (iVar9 == *(int *)((int)param_1 + 0x204)) {
    FUN_0042abc0((int)param_1);
  }
  psVar11 = *(short **)((int)param_1 + 0x200);
  if (psVar11 == *(short **)((int)param_1 + 0x204)) {
    local_1c = (int *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_1c,&DAT_4ea5b8);
  }
  if (*psVar11 == 0x2d) {
    *(short **)((int)param_1 + 0x200) = psVar11 + 1;
    if (psVar11 + 1 == *(short **)((int)param_1 + 0x204)) {
      FUN_0042abc0((int)param_1);
    }
    FUN_00420b60(param_1,0x2d);
    iVar9 = *(int *)((int)param_1 + 0x200) + 2;
    *(int *)((int)param_1 + 0x200) = iVar9;
    if (iVar9 == *(int *)((int)param_1 + 0x204)) {
      FUN_0042abc0((int)param_1);
    }
    iVar9 = *(int *)((int)param_1 + 0x210);
    iVar3 = *(int *)((int)param_1 + 0x20c);
    piVar1 = (int *)((int)param_1 + 0x20c);
    do {
      while( true ) {
        puVar4 = *(ushort **)((int)param_1 + 0x200);
        if (puVar4 == *(ushort **)((int)param_1 + 0x204)) {
          local_14 = (undefined1 *)0x0;
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(&local_14,&DAT_4ea5b8);
        }
        if ((((&DAT_501b58)[*puVar4] & 1) == 0) || (*puVar4 == 0x2d)) break;
        uVar2 = *puVar4;
        *(ushort **)((int)param_1 + 0x200) = puVar4 + 1;
        if (puVar4 + 1 == *(ushort **)((int)param_1 + 0x204)) {
          FUN_0042abc0((int)param_1);
        }
        if (*(int *)((int)param_1 + 0x210) == *(int *)((int)param_1 + 0x214)) {
          FUN_0042ac90(piVar1);
        }
        **(ushort **)((int)param_1 + 0x210) = uVar2;
        *(int *)((int)param_1 + 0x210) = *(int *)((int)param_1 + 0x210) + 2;
      }
      iVar10 = *(int *)((int)param_1 + 0x200) + 2;
      *(int *)((int)param_1 + 0x200) = iVar10;
      if (iVar10 == *(int *)((int)param_1 + 0x204)) {
        FUN_0042abc0((int)param_1);
      }
      psVar11 = *(short **)((int)param_1 + 0x200);
      psVar8 = *(short **)((int)param_1 + 0x204);
      if (psVar11 == psVar8) {
        local_14 = (undefined1 *)0x0;
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&local_14,&DAT_4ea5b8);
      }
      if (*psVar11 == 0x2d) {
        psVar11 = psVar11 + 1;
        *(short **)((int)param_1 + 0x200) = psVar11;
        while( true ) {
          if (psVar11 == psVar8) {
            FUN_0042abc0((int)param_1);
          }
          if (*(short **)((int)param_1 + 0x200) == *(short **)((int)param_1 + 0x204)) {
            local_14 = (undefined1 *)0x0;
                    /* WARNING: Subroutine does not return */
            __CxxThrowException_8(&local_14,&DAT_4ea5b8);
          }
          if (**(short **)((int)param_1 + 0x200) != 0x2d) break;
          if (*(int *)((int)param_1 + 0x210) == *(int *)((int)param_1 + 0x214)) {
            FUN_0042ac90(piVar1);
          }
          **(undefined2 **)((int)param_1 + 0x210) = 0x2d;
          *(int *)((int)param_1 + 0x210) = *(int *)((int)param_1 + 0x210) + 2;
          psVar8 = *(short **)((int)param_1 + 0x204);
          psVar11 = (short *)(*(int *)((int)param_1 + 0x200) + 2);
          *(short **)((int)param_1 + 0x200) = psVar11;
        }
        if (*(short **)((int)param_1 + 0x200) == *(short **)((int)param_1 + 0x204)) {
          local_14 = (undefined1 *)0x0;
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(&local_14,&DAT_4ea5b8);
        }
        if (**(short **)((int)param_1 + 0x200) == 0x3e) {
          iVar10 = *(int *)((int)param_1 + 0x200) + 2;
          *(int *)((int)param_1 + 0x200) = iVar10;
          if (iVar10 == *(int *)((int)param_1 + 0x204)) {
            FUN_0042abc0((int)param_1);
          }
          iVar9 = (iVar9 - iVar3 >> 1) * 2;
          FUN_00413d70((int *)&local_1c,*piVar1 + iVar9,*(undefined4 *)((int)param_1 + 0x210));
          local_10 = &stack0xffffffd0;
          *(int *)((int)param_1 + 0x210) = *piVar1 + iVar9;
          uVar7 = (**(code **)(**(int **)((int)param_1 + 0x218) + 0x24))();
          if (local_1c != (int *)0x0) {
            uVar7 = (**(code **)(*local_1c + 4))();
          }
          goto LAB_004210fa;
        }
        if (*(int *)((int)param_1 + 0x210) == *(int *)((int)param_1 + 0x214)) {
          FUN_0042ac90(piVar1);
        }
        **(undefined2 **)((int)param_1 + 0x210) = 0x2d;
        *(int *)((int)param_1 + 0x210) = *(int *)((int)param_1 + 0x210) + 2;
      }
      if (*(int *)((int)param_1 + 0x210) == *(int *)((int)param_1 + 0x214)) {
        FUN_0042ac90(piVar1);
      }
      **(undefined2 **)((int)param_1 + 0x210) = 0x2d;
      *(int *)((int)param_1 + 0x210) = *(int *)((int)param_1 + 0x210) + 2;
    } while( true );
  }
  sVar5 = FUN_004201e0((int)param_1);
  if (sVar5 == 0x5b) {
    sVar5 = FUN_004201e0((int)param_1);
    if (sVar5 == 0x43) {
      sVar5 = FUN_004201e0((int)param_1);
      if (sVar5 == 0x44) {
        sVar5 = FUN_004201e0((int)param_1);
        if (sVar5 == 0x41) {
          sVar5 = FUN_004201e0((int)param_1);
          if (sVar5 == 0x54) {
            sVar5 = FUN_004201e0((int)param_1);
            if (sVar5 == 0x41) {
              sVar5 = FUN_004201e0((int)param_1);
              if (sVar5 == 0x5b) {
                iVar9 = *(int *)((int)param_1 + 0x210);
                iVar3 = *(int *)((int)param_1 + 0x20c);
                piVar1 = (int *)((int)param_1 + 0x20c);
                do {
                  while( true ) {
                    puVar4 = *(ushort **)((int)param_1 + 0x200);
                    if (puVar4 == *(ushort **)((int)param_1 + 0x204)) {
                      local_14 = (undefined1 *)0x0;
                    /* WARNING: Subroutine does not return */
                      __CxxThrowException_8(&local_14,&DAT_4ea5b8);
                    }
                    if ((((&DAT_501b58)[*puVar4] & 1) == 0) || (*puVar4 == 0x5d)) break;
                    uVar6 = FUN_004201e0((int)param_1);
                    if (*(int *)((int)param_1 + 0x210) == *(int *)((int)param_1 + 0x214)) {
                      FUN_0042ac90(piVar1);
                    }
                    **(undefined2 **)((int)param_1 + 0x210) = uVar6;
                    *(int *)((int)param_1 + 0x210) = *(int *)((int)param_1 + 0x210) + 2;
                  }
                  FUN_00420050((int)param_1);
                  uVar7 = FUN_004201b0((int)param_1);
                  if ((short)uVar7 == 0x5d) {
                    FUN_00420050((int)param_1);
                    while( true ) {
                      if (*(short **)((int)param_1 + 0x200) == *(short **)((int)param_1 + 0x204)) {
                        local_10 = (undefined1 *)0x0;
                    /* WARNING: Subroutine does not return */
                        __CxxThrowException_8(&local_10,&DAT_4ea5b8);
                      }
                      if (**(short **)((int)param_1 + 0x200) != 0x5d) break;
                      if (*(int *)((int)param_1 + 0x210) == *(int *)((int)param_1 + 0x214)) {
                        FUN_0042ac90(piVar1);
                      }
                      **(undefined2 **)((int)param_1 + 0x210) = 0x5d;
                      *(int *)((int)param_1 + 0x210) = *(int *)((int)param_1 + 0x210) + 2;
                      iVar10 = *(int *)((int)param_1 + 0x200) + 2;
                      *(int *)((int)param_1 + 0x200) = iVar10;
                      if (iVar10 == *(int *)((int)param_1 + 0x204)) {
                        FUN_0042abc0((int)param_1);
                      }
                    }
                    uVar7 = FUN_004201b0((int)param_1);
                    if ((short)uVar7 == 0x3e) {
                      FUN_00420050((int)param_1);
                      iVar9 = (iVar9 - iVar3 >> 1) * 2;
                      FUN_00413d70(&local_18,*piVar1 + iVar9,*(undefined4 *)((int)param_1 + 0x210));
                      local_14 = &stack0xffffffd0;
                      *(int *)((int)param_1 + 0x210) = *piVar1 + iVar9;
                      (**(code **)(**(int **)((int)param_1 + 0x218) + 8))();
                      uVar7 = FUN_0044bb80(&local_18);
                      goto LAB_004210fa;
                    }
                    FUN_00420070(piVar1,0x5d);
                  }
                  FUN_00420070(piVar1,0x5d);
                } while( true );
              }
            }
          }
        }
      }
    }
  }
  uVar7 = FUN_004204c0((int)param_1);
LAB_004210fa:
  return CONCAT31((int3)((uint)uVar7 >> 8),1);
}

// ===== 0x421110  FUN_00421110  (62 байт)
undefined4 __fastcall FUN_00421110(void *param_1)

{
  uint uVar1;
  int iVar2;
  
  FUN_00420400((int)param_1);
  FUN_00420b60(param_1,0x3d);
  iVar2 = *(int *)((int)param_1 + 0x200) + 2;
  *(int *)((int)param_1 + 0x200) = iVar2;
  if (iVar2 == *(int *)((int)param_1 + 0x204)) {
    FUN_0042abc0((int)param_1);
  }
  uVar1 = FUN_00420400((int)param_1);
  return CONCAT31((int3)(uVar1 >> 8),1);
}

// ===== 0x421150  FUN_00421150  (825 байт)
undefined4 __fastcall FUN_00421150(void *param_1)

{
  short sVar1;
  int iVar2;
  short *psVar3;
  uint uVar4;
  int *piVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  int *local_18;
  int *local_14;
  undefined1 *puStack_10;
  
  if (*(short **)((int)param_1 + 0x200) == *(short **)((int)param_1 + 0x204)) {
    local_14 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_14,&DAT_4ea5b8);
  }
  FUN_00422c40(**(short **)((int)param_1 + 0x200) == 0x3f,"Expected \'?\'.");
  iVar7 = *(int *)((int)param_1 + 0x200) + 2;
  *(int *)((int)param_1 + 0x200) = iVar7;
  if (iVar7 == *(int *)((int)param_1 + 0x204)) {
    FUN_0042abc0((int)param_1);
  }
  FUN_00420730(param_1,&local_14);
  piVar9 = local_14;
  if (local_14 == (int *)0x0) {
    local_18 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_18,&DAT_4ea67c);
  }
  uVar4 = FUN_00420400((int)param_1);
  if ((char)uVar4 == '\0') {
    FUN_00420b60(param_1,0x3f);
    iVar7 = *(int *)((int)param_1 + 0x200) + 2;
    *(int *)((int)param_1 + 0x200) = iVar7;
    if (iVar7 == *(int *)((int)param_1 + 0x204)) {
      FUN_0042abc0((int)param_1);
    }
    FUN_00420b60(param_1,0x3e);
    iVar7 = *(int *)((int)param_1 + 0x200) + 2;
    *(int *)((int)param_1 + 0x200) = iVar7;
    if (iVar7 == *(int *)((int)param_1 + 0x204)) {
      FUN_0042abc0((int)param_1);
    }
    piVar5 = FUN_00413cd0(&local_18);
    local_4._0_1_ = 2;
    if ((undefined4 *)*piVar5 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar5)();
    }
    piVar5 = (int *)*piVar5;
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
  }
  else {
    iVar7 = *(int *)((int)param_1 + 0x210);
    iVar2 = *(int *)((int)param_1 + 0x20c);
    piVar9 = (int *)((int)param_1 + 0x20c);
    do {
      while( true ) {
        psVar3 = *(short **)((int)param_1 + 0x200);
        if (psVar3 == *(short **)((int)param_1 + 0x204)) {
          local_18 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(&local_18,&DAT_4ea5b8);
        }
        if (*psVar3 == 0x3f) break;
        sVar1 = *psVar3;
        *(short **)((int)param_1 + 0x200) = psVar3 + 1;
        if (psVar3 + 1 == *(short **)((int)param_1 + 0x204)) {
          FUN_0042abc0((int)param_1);
        }
        if (*(int *)((int)param_1 + 0x210) == *(int *)((int)param_1 + 0x214)) {
          FUN_0042ac90(piVar9);
        }
        **(short **)((int)param_1 + 0x210) = sVar1;
        *(int *)((int)param_1 + 0x210) = *(int *)((int)param_1 + 0x210) + 2;
      }
      iVar8 = *(int *)((int)param_1 + 0x200) + 2;
      *(int *)((int)param_1 + 0x200) = iVar8;
      if (iVar8 == *(int *)((int)param_1 + 0x204)) {
        FUN_0042abc0((int)param_1);
      }
      if (*(short **)((int)param_1 + 0x200) == *(short **)((int)param_1 + 0x204)) {
        local_18 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&local_18,&DAT_4ea5b8);
      }
      if (**(short **)((int)param_1 + 0x200) != 0x3e) {
        if (*(int *)((int)param_1 + 0x210) == *(int *)((int)param_1 + 0x214)) {
          FUN_0042ac90(piVar9);
        }
        **(undefined2 **)((int)param_1 + 0x210) = 0x3f;
        *(int *)((int)param_1 + 0x210) = *(int *)((int)param_1 + 0x210) + 2;
      }
      psVar3 = *(short **)((int)param_1 + 0x200);
      if (psVar3 == *(short **)((int)param_1 + 0x204)) {
        local_18 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&local_18,&DAT_4ea5b8);
      }
    } while (*psVar3 != 0x3e);
    *(short **)((int)param_1 + 0x200) = psVar3 + 1;
    if (psVar3 + 1 == *(short **)((int)param_1 + 0x204)) {
      FUN_0042abc0((int)param_1);
    }
    iVar7 = (iVar7 - iVar2 >> 1) * 2;
    piVar5 = FUN_00413d70((int *)&local_18,*piVar9 + iVar7,*(undefined4 *)((int)param_1 + 0x210));
    local_4._0_1_ = 3;
    if ((undefined4 *)*piVar5 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar5)();
    }
    piVar5 = (int *)*piVar5;
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
    local_18 = (int *)0x0;
    *(int *)((int)param_1 + 0x210) = *piVar9 + iVar7;
    piVar9 = local_14;
  }
  puStack_10 = &stack0xffffffcc;
  (**(code **)(**(int **)((int)param_1 + 0x218) + 0x20))();
  if (piVar5 != (int *)0x0) {
    (**(code **)(*piVar5 + 4))();
  }
  uVar6 = (**(code **)(*piVar9 + 4))();
  return CONCAT31((int3)((uint)uVar6 >> 8),1);
}

// ===== 0x421490  FUN_00421490  (258 байт)
undefined4 __fastcall FUN_00421490(void *param_1)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 local_18;
  int *local_14;
  undefined1 *local_10;
  
  if (*(short **)((int)param_1 + 0x200) == *(short **)((int)param_1 + 0x204)) {
    local_18 = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_18,&DAT_4ea5b8);
  }
  FUN_00422c40(**(short **)((int)param_1 + 0x200) == 0x2f,"Expected \'/\'.");
  iVar2 = *(int *)((int)param_1 + 0x200) + 2;
  *(int *)((int)param_1 + 0x200) = iVar2;
  if (iVar2 == *(int *)((int)param_1 + 0x204)) {
    FUN_0042abc0((int)param_1);
  }
  FUN_00420730(param_1,&local_14);
  FUN_00420400((int)param_1);
  FUN_00420b60(param_1,0x3e);
  iVar2 = *(int *)((int)param_1 + 0x200) + 2;
  *(int *)((int)param_1 + 0x200) = iVar2;
  if (iVar2 == *(int *)((int)param_1 + 0x204)) {
    FUN_0042abc0((int)param_1);
  }
  local_10 = &stack0xffffffdc;
  uVar1 = (**(code **)(**(int **)((int)param_1 + 0x218) + 0x1c))();
  if (local_14 != (int *)0x0) {
    uVar1 = (**(code **)(*local_14 + 4))();
  }
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x4215a0  FUN_004215a0  (1101 байт)
undefined4 __fastcall FUN_004215a0(void *param_1)

{
  short *psVar1;
  int *piVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar5;
  int *unaff_EBX;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  if (*(short **)((int)param_1 + 0x200) == *(short **)((int)param_1 + 0x204)) {
    local_18 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_18,&DAT_4ea5b8);
  }
  FUN_00422c40(**(short **)((int)param_1 + 0x200) == 0x26,"Expected \'&\'.");
  iVar5 = *(int *)((int)param_1 + 0x200) + 2;
  *(int *)((int)param_1 + 0x200) = iVar5;
  if (iVar5 == *(int *)((int)param_1 + 0x204)) {
    FUN_0042abc0((int)param_1);
  }
  psVar1 = *(short **)((int)param_1 + 0x200);
  if (psVar1 == *(short **)((int)param_1 + 0x204)) {
    local_18 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_18,&DAT_4ea5b8);
  }
  if (*psVar1 == 0x23) {
    *(short **)((int)param_1 + 0x200) = psVar1 + 1;
    if (psVar1 + 1 == *(short **)((int)param_1 + 0x204)) {
      FUN_0042abc0((int)param_1);
    }
    psVar1 = *(short **)((int)param_1 + 0x200);
    if (psVar1 == *(short **)((int)param_1 + 0x204)) {
      local_18 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(&local_18,&DAT_4ea5b8);
    }
    if (*psVar1 == 0x78) {
      *(short **)((int)param_1 + 0x200) = psVar1 + 1;
      if (psVar1 + 1 == *(short **)((int)param_1 + 0x204)) {
        FUN_0042abc0((int)param_1);
      }
      uVar3 = FUN_004209d0(param_1,(int *)&local_18);
      if ((char)uVar3 == '\0') {
        local_18 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&local_18,&DAT_4ea67c);
      }
      FUN_00420b60(param_1,0x3b);
      iVar5 = *(int *)((int)param_1 + 0x200) + 2;
      *(int *)((int)param_1 + 0x200) = iVar5;
      if (iVar5 == *(int *)((int)param_1 + 0x204)) {
        FUN_0042abc0((int)param_1);
      }
      local_14 = local_18;
      FUN_00413c50((int *)&local_18,(int)&local_14,1);
      local_10 = &stack0xffffffd8;
      uVar4 = (**(code **)(**(int **)((int)param_1 + 0x218) + 8))();
      if (unaff_EBX == (int *)0x0) goto LAB_004219d9;
      iVar5 = *unaff_EBX;
    }
    else {
      uVar4 = FUN_004208d0(param_1,(int *)&local_14);
      if ((char)uVar4 == '\0') {
        local_14 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&local_14,&DAT_4ea67c);
      }
      FUN_00420b60(param_1,0x3b);
      iVar5 = *(int *)((int)param_1 + 0x200) + 2;
      *(int *)((int)param_1 + 0x200) = iVar5;
      if (iVar5 == *(int *)((int)param_1 + 0x204)) {
        FUN_0042abc0((int)param_1);
      }
      local_18 = local_14;
      FUN_00413c50((int *)&local_14,(int)&local_18,1);
      local_10 = &stack0xffffffd8;
      uVar4 = (**(code **)(**(int **)((int)param_1 + 0x218) + 8))();
      if (local_18 == (int *)0x0) goto LAB_004219d9;
      iVar5 = *local_18;
    }
  }
  else {
    FUN_00420730(param_1,&local_14);
    piVar2 = local_14;
    if (local_14 == (int *)0x0) {
      local_18 = local_14;
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(&local_18,&DAT_4ea67c);
    }
    FUN_00420b60(param_1,0x3b);
    iVar5 = *(int *)((int)param_1 + 0x200) + 2;
    *(int *)((int)param_1 + 0x200) = iVar5;
    if (iVar5 == *(int *)((int)param_1 + 0x204)) {
      FUN_0042abc0((int)param_1);
    }
    local_10 = &stack0xffffffd4;
    iVar5 = FUN_004136e0(piVar2,(ushort *)&DAT_4ddccc);
    if (iVar5 == 0) {
      local_10 = &stack0xffffffd4;
      iVar5 = FUN_004136e0(piVar2,(ushort *)&DAT_4ddcc4);
      if (iVar5 != 0) {
        FUN_00413f70((int *)&local_18,(short *)&DAT_4ddcc0);
        goto LAB_00421877;
      }
      local_10 = &stack0xffffffd4;
      iVar5 = FUN_004136e0(piVar2,(ushort *)L"quot");
      if (iVar5 == 0) {
        local_10 = &stack0xffffffd4;
        iVar5 = FUN_004136e0(piVar2,(ushort *)L"apos");
        if (iVar5 != 0) {
          FUN_00413f70((int *)&local_18,(short *)&DAT_4ddca4);
          goto LAB_00421907;
        }
        local_10 = &stack0xffffffd4;
        iVar5 = FUN_004136e0(piVar2,(ushort *)&DAT_4ddc9c);
        if (iVar5 == 0) {
          local_10 = &stack0xffffffd8;
          (**(code **)(**(int **)((int)param_1 + 0x218) + 8))();
        }
        else {
          FUN_00413f70((int *)&local_10,(short *)&DAT_4ddc98);
          local_18 = (int *)&stack0xffffffd8;
          (**(code **)(**(int **)((int)param_1 + 0x218) + 8))();
          FUN_0044bb80((int *)&local_14);
        }
      }
      else {
        FUN_00413f70((int *)&local_18,(short *)&DAT_4dc584);
LAB_00421907:
        local_10 = &stack0xffffffd8;
        (**(code **)(**(int **)((int)param_1 + 0x218) + 8))();
        FUN_0044bb80((int *)&stack0xffffffe4);
      }
    }
    else {
      FUN_00413f70((int *)&local_18,(short *)&DAT_4dc564);
LAB_00421877:
      local_10 = &stack0xffffffd8;
      (**(code **)(**(int **)((int)param_1 + 0x218) + 8))();
      if (unaff_EBX != (int *)0x0) {
        (**(code **)(*unaff_EBX + 4))();
      }
    }
    iVar5 = *piVar2;
  }
  uVar4 = (**(code **)(iVar5 + 4))();
LAB_004219d9:
  return CONCAT31((int3)((uint)uVar4 >> 8),1);
}

// ===== 0x4219f0  FUN_004219f0  (1297 байт)
uint __thiscall FUN_004219f0(void *this,void *param_1)

{
  short sVar1;
  ushort uVar2;
  ushort *puVar3;
  short *psVar4;
  undefined2 uVar5;
  int *piVar6;
  int *piVar7;
  undefined2 extraout_var;
  undefined4 uVar8;
  int iVar9;
  int iVar10;
  int *local_28;
  int *local_24;
  int iStack_20;
  undefined4 uStack_1c;
  int *piStack_18;
  int *piStack_14;
  undefined1 *puStack_10;
  
  local_24 = (int *)0x0;
  local_4._0_1_ = 1;
  local_4._1_3_ = 0;
  piVar6 = FUN_00420730(this,&local_28);
  local_4._0_1_ = 2;
  piVar7 = piVar6;
  if ((undefined4 *)*piVar6 != (undefined4 *)0x0) {
    piVar7 = (int *)(*(code *)**(undefined4 **)*piVar6)();
  }
  piVar6 = (int *)*piVar6;
  local_24 = piVar6;
  if (local_28 != (int *)0x0) {
    piVar7 = (int *)(**(code **)(*local_28 + 4))();
  }
  if (piVar6 == (int *)0x0) {
    return (uint)piVar7 & 0xffffff00;
  }
  FUN_00421110(this);
  piVar6 = (int *)((int)this + 0x20c);
  iVar10 = *(int *)((int)this + 0x210) - *(int *)((int)this + 0x20c) >> 1;
  iStack_20 = iVar10;
  if (*(short **)((int)this + 0x200) == *(short **)((int)this + 0x204)) {
    local_28 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_28,&DAT_4ea5b8);
  }
  sVar1 = **(short **)((int)this + 0x200);
  if ((sVar1 != 0x22) && (sVar1 != 0x27)) {
    local_28 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_28,&DAT_4ea67c);
  }
  uVar5 = FUN_004201e0((int)this);
  uStack_1c = CONCAT22(extraout_var,uVar5);
  if (*(int *)((int)this + 0x200) != *(int *)((int)this + 0x204)) {
    do {
      puVar3 = *(ushort **)((int)this + 0x200);
      if (((&DAT_501b58)[*puVar3] & 1) == 0) {
LAB_00421e49:
        iVar9 = *(int *)((int)this + 0x200) + 2;
        *(int *)((int)this + 0x200) = iVar9;
        if (iVar9 == *(int *)((int)this + 0x204)) {
          FUN_0042abc0((int)this);
        }
        piStack_14 = (int *)0x0;
        local_4._0_1_ = 4;
        piVar6 = FUN_00413d70((int *)&piStack_18,*piVar6 + iVar10 * 2,
                              *(undefined4 *)((int)this + 0x210));
        local_4._0_1_ = 5;
        if ((undefined4 *)*piVar6 != (undefined4 *)0x0) {
          (*(code *)**(undefined4 **)*piVar6)();
        }
        piVar6 = (int *)*piVar6;
        local_4._0_1_ = 4;
        piStack_14 = piVar6;
        if (piStack_18 != (int *)0x0) {
          (**(code **)(*piStack_18 + 4))();
        }
        piVar7 = local_24;
        puStack_10 = &stack0xffffffc0;
        FUN_0042b530(param_1,local_24,piVar6);
        local_4._0_1_ = 1;
        if (piVar6 != (int *)0x0) {
          (**(code **)(*piVar6 + 4))();
        }
        uVar8 = (**(code **)(*piVar7 + 4))();
        return CONCAT31((int3)((uint)uVar8 >> 8),1);
      }
      if (puVar3 == *(ushort **)((int)this + 0x204)) {
        piStack_14 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&piStack_14,&DAT_4ea5b8);
      }
      if (*puVar3 == (ushort)uStack_1c) goto LAB_00421e49;
      uVar2 = *puVar3;
      *(ushort **)((int)this + 0x200) = puVar3 + 1;
      if (puVar3 + 1 == *(ushort **)((int)this + 0x204)) {
        FUN_0042abc0((int)this);
      }
      if (uVar2 == 0x26) {
        psVar4 = *(short **)((int)this + 0x200);
        if (psVar4 == *(short **)((int)this + 0x204)) {
          piStack_14 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(&piStack_14,&DAT_4ea5b8);
        }
        if (*psVar4 == 0x23) {
          *(short **)((int)this + 0x200) = psVar4 + 1;
          if (psVar4 + 1 == *(short **)((int)this + 0x204)) {
            FUN_0042abc0((int)this);
          }
          psVar4 = *(short **)((int)this + 0x200);
          if (psVar4 == *(short **)((int)this + 0x204)) {
            piStack_14 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
            __CxxThrowException_8(&piStack_14,&DAT_4ea5b8);
          }
          if (*psVar4 == 0x78) {
            *(short **)((int)this + 0x200) = psVar4 + 1;
            if (psVar4 + 1 == *(short **)((int)this + 0x204)) {
              FUN_0042abc0((int)this);
            }
            FUN_004209d0(this,(int *)&piStack_18);
            FUN_00420b60(this,0x3b);
            iVar10 = *(int *)((int)this + 0x200) + 2;
            *(int *)((int)this + 0x200) = iVar10;
            if (iVar10 == *(int *)((int)this + 0x204)) {
              FUN_0042abc0((int)this);
            }
            if (*(int *)((int)this + 0x210) == *(int *)((int)this + 0x214)) {
              FUN_0042ac90(piVar6);
            }
            **(undefined2 **)((int)this + 0x210) = piStack_18._0_2_;
            iVar10 = *(int *)((int)this + 0x210) + 2;
          }
          else {
            FUN_004208d0(this,(int *)&piStack_14);
            FUN_00420b60(this,0x3b);
            iVar10 = *(int *)((int)this + 0x200) + 2;
            *(int *)((int)this + 0x200) = iVar10;
            if (iVar10 == *(int *)((int)this + 0x204)) {
              FUN_0042abc0((int)this);
            }
            if (*(int *)((int)this + 0x210) == *(int *)((int)this + 0x214)) {
              FUN_0042ac90(piVar6);
            }
            **(undefined2 **)((int)this + 0x210) = piStack_14._0_2_;
            iVar10 = *(int *)((int)this + 0x210) + 2;
          }
          goto LAB_00421dc5;
        }
        FUN_00420730(this,&local_28);
        piVar7 = local_28;
        if (local_28 == (int *)0x0) {
          piStack_14 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
          __CxxThrowException_8(&piStack_14,&DAT_4ea67c);
        }
        FUN_00420b60(this,0x3b);
        iVar10 = *(int *)((int)this + 0x200) + 2;
        *(int *)((int)this + 0x200) = iVar10;
        if (iVar10 == *(int *)((int)this + 0x204)) {
          FUN_0042abc0((int)this);
        }
        puStack_10 = &stack0xffffffc0;
        iVar10 = FUN_004136e0(piVar7,(ushort *)&DAT_4ddccc);
        if (iVar10 == 0) {
          if (*(int *)((int)this + 0x210) == *(int *)((int)this + 0x214)) {
            FUN_0042ac90(piVar6);
          }
          **(undefined2 **)((int)this + 0x210) = 0x3c;
          *(int *)((int)this + 0x210) = *(int *)((int)this + 0x210) + 2;
        }
        else {
          puStack_10 = &stack0xffffffc0;
          iVar10 = FUN_004136e0(piVar7,(ushort *)&DAT_4ddcc4);
          if (iVar10 == 0) {
            if (*(int *)((int)this + 0x210) == *(int *)((int)this + 0x214)) {
              FUN_0042ac90(piVar6);
            }
            **(undefined2 **)((int)this + 0x210) = 0x3e;
            *(int *)((int)this + 0x210) = *(int *)((int)this + 0x210) + 2;
          }
          else {
            puStack_10 = &stack0xffffffc0;
            iVar10 = FUN_004136e0(piVar7,(ushort *)L"quot");
            if (iVar10 == 0) {
              if (*(int *)((int)this + 0x210) == *(int *)((int)this + 0x214)) {
                FUN_0042ac90(piVar6);
              }
              **(undefined2 **)((int)this + 0x210) = 0x22;
              *(int *)((int)this + 0x210) = *(int *)((int)this + 0x210) + 2;
            }
            else {
              puStack_10 = &stack0xffffffc0;
              iVar10 = FUN_004136e0(piVar7,(ushort *)L"apos");
              if (iVar10 == 0) {
                uVar5 = 0x27;
              }
              else {
                puStack_10 = &stack0xffffffc0;
                iVar10 = FUN_004136e0(piVar7,(ushort *)&DAT_4ddc9c);
                if (iVar10 != 0) goto LAB_00421d93;
                uVar5 = 0x26;
              }
              FUN_00420070(piVar6,uVar5);
            }
          }
        }
LAB_00421d93:
        (**(code **)(*piVar7 + 4))();
        local_28 = (int *)0x0;
      }
      else {
        if (*(int *)((int)this + 0x210) == *(int *)((int)this + 0x214)) {
          FUN_0042ac90(piVar6);
        }
        **(ushort **)((int)this + 0x210) = uVar2;
        iVar10 = *(int *)((int)this + 0x210) + 2;
LAB_00421dc5:
        *(int *)((int)this + 0x210) = iVar10;
      }
      iVar10 = iStack_20;
    } while (*(int *)((int)this + 0x200) != *(int *)((int)this + 0x204));
  }
  piStack_14 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&piStack_14,&DAT_4ea5b8);
}

// ===== 0x421f10  FUN_00421f10  (139 байт)
void __fastcall FUN_00421f10(int param_1)

{
  int *piVar1;
  uint uVar2;
  int *piVar3;
  uint uVar4;
  int iVar5;
  
  iVar5 = *(int *)(param_1 + 0x10);
  while (iVar5 != 0) {
    if (*(int *)(param_1 + 0x10) != 0) {
      uVar2 = *(int *)(param_1 + 0x10) + -1 + *(int *)(param_1 + 0xc);
      uVar4 = uVar2 >> 2;
      if (*(uint *)(param_1 + 8) <= uVar4) {
        uVar4 = uVar4 - *(uint *)(param_1 + 8);
      }
      piVar1 = (int *)(*(int *)(*(int *)(param_1 + 4) + uVar4 * 4) + (uVar2 & 3) * 4);
      piVar3 = (int *)*piVar1;
      if (piVar3 != (int *)0x0) {
        (**(code **)(*piVar3 + 4))();
      }
      *piVar1 = 0;
      piVar1 = (int *)(param_1 + 0x10);
      *piVar1 = *piVar1 + -1;
      if (*piVar1 == 0) {
        *(undefined4 *)(param_1 + 0xc) = 0;
      }
    }
    iVar5 = *(int *)(param_1 + 0x10);
  }
  for (iVar5 = *(int *)(param_1 + 8); iVar5 != 0; iVar5 = iVar5 + -1) {
    _free(*(void **)(*(int *)(param_1 + 4) + -4 + iVar5 * 4));
  }
  _free(*(void **)(param_1 + 4));
  *(undefined4 *)(param_1 + 8) = 0;
  *(undefined4 *)(param_1 + 4) = 0;
  return;
}

// ===== 0x421fa0  FUN_00421fa0  (35 байт)
void FUN_00421fa0(int *param_1,int *param_2)

{
  for (; param_1 != param_2; param_1 = param_1 + 2) {
    FUN_004200a0(param_1);
  }
  return;
}

// ===== 0x421fd0  FUN_00421fd0  (122 байт)
void FUN_00421fd0(void)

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

// ===== 0x422050  FUN_00422050  (70 байт)
void __fastcall FUN_00422050(int param_1)

{
  int *piVar1;
  int *piVar2;
  
  piVar2 = *(int **)(param_1 + 4);
  if (piVar2 != (int *)0x0) {
    piVar1 = *(int **)(param_1 + 8);
    for (; piVar2 != piVar1; piVar2 = piVar2 + 2) {
      FUN_004200a0(piVar2);
    }
    _free(*(void **)(param_1 + 4));
  }
  *(undefined4 *)(param_1 + 4) = 0;
  *(undefined4 *)(param_1 + 8) = 0;
  *(undefined4 *)(param_1 + 0xc) = 0;
  return;
}

// ===== 0x4220a0  FUN_004220a0  (88 байт)
void __fastcall FUN_004220a0(int param_1)

{
  
  FUN_00421f10(param_1 + 0xc);
  if (*(int **)(param_1 + 4) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 4) + 4))();
  }
  *(undefined4 *)(param_1 + 4) = 0;
  return;
}

// ===== 0x422100  FUN_00422100  (136 байт)
undefined4 * __thiscall FUN_00422100(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x24);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_0042c170(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004ddce4;
    this_00[8] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x422190  FUN_00422190  (153 байт)
void * __thiscall FUN_00422190(void *this,undefined4 *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_18;
  void *local_14;
  undefined1 *local_10;
  
  local_10 = &stack0xffffffe0;
  local_14 = this;
  FUN_0042ac00(this,param_1);
  local_4._0_1_ = 2;
  FUN_0042ac70((undefined4 *)((int)this + 0x20c));
  local_4._0_1_ = 3;
  piVar2 = FUN_00422100(&local_18,(undefined4 *)&stack0x00000008);
  puVar1 = (undefined4 *)*piVar2;
  local_4._0_1_ = 4;
  *(undefined4 **)((int)this + 0x218) = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  return this;
}

// ===== 0x422230  FUN_00422230  (100 байт)
undefined4 * __fastcall FUN_00422230(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(0x18);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1[2] = 0;
    puVar1[3] = 0;
    puVar1[4] = 0;
    *puVar1 = &PTR_FUN_004ddd0c;
    puVar1[5] = 0;
  }
  *param_1 = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x4222a0  FUN_004222a0  (37 байт)
void __fastcall FUN_004222a0(void *param_1)

{
  *(int *)((int)param_1 + 0x14) = *(int *)((int)param_1 + 0x14) + -1;
  if ((*(int *)((int)param_1 + 0x14) == 0) && (param_1 != (void *)0x0)) {
    FUN_004222d0((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x4222d0  FUN_004222d0  (8 байт)
void __fastcall FUN_004222d0(int param_1)

{
  FUN_00422050(param_1 + 4);
  return;
}

// ===== 0x4222e0  FUN_004222e0  (37 байт)
void __fastcall FUN_004222e0(void *param_1)

{
  *(int *)((int)param_1 + 0x20) = *(int *)((int)param_1 + 0x20) + -1;
  if ((*(int *)((int)param_1 + 0x20) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_004220a0((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x422310  FUN_00422310  (5 байт)
void __fastcall thunk_FUN_004220a0(int param_1)

{
  undefined4 uStack_4;
  
  uStack_4 = 0;
  FUN_00421f10(param_1 + 0xc);
  uStack_4 = 0xffffffff;
  if (*(int **)(param_1 + 4) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 4) + 4))();
  }
  *(undefined4 *)(param_1 + 4) = 0;
  return;
}

// ===== 0x422320  FUN_00422320  (431 байт)
undefined4 __fastcall FUN_00422320(void *param_1)

{
  int *piVar1;
  short *psVar2;
  bool bVar3;
  int *piVar4;
  char cVar5;
  undefined4 *puVar6;
  uint uVar7;
  undefined4 uVar8;
  int iVar9;
  int *local_1c;
  undefined1 *puStack_18;
  int *local_14;
  int *local_10;
  
  FUN_00420730(param_1,&local_14);
  puVar6 = FUN_00422230(&local_1c);
  piVar1 = (int *)*puVar6;
  local_4._0_1_ = 1;
  local_10 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  local_1c = (int *)0x0;
  uVar7 = FUN_00420400((int)param_1);
  cVar5 = (char)uVar7;
  while (cVar5 != '\0') {
    psVar2 = *(short **)((int)param_1 + 0x200);
    if (psVar2 == *(short **)((int)param_1 + 0x204)) {
      puStack_18 = (undefined1 *)0x0;
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(&puStack_18,&DAT_4ea5b8);
    }
    if ((*psVar2 == 0x2f) || (*psVar2 == 0x3e)) break;
    puStack_18 = &stack0xffffffd0;
    uVar8 = FUN_004219f0(param_1,piVar1);
    if ((char)uVar8 == '\0') {
      puStack_18 = (undefined1 *)0x0;
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(&puStack_18,&DAT_4ea67c);
    }
    uVar7 = FUN_00420400((int)param_1);
    cVar5 = (char)uVar7;
  }
  psVar2 = *(short **)((int)param_1 + 0x200);
  bVar3 = false;
  if (psVar2 == *(short **)((int)param_1 + 0x204)) {
    puStack_18 = (undefined1 *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&puStack_18,&DAT_4ea5b8);
  }
  if (*psVar2 == 0x2f) {
    bVar3 = true;
    *(short **)((int)param_1 + 0x200) = psVar2 + 1;
    if (psVar2 + 1 == *(short **)((int)param_1 + 0x204)) {
      FUN_0042abc0((int)param_1);
    }
  }
  FUN_00420b60(param_1,0x3e);
  iVar9 = *(int *)((int)param_1 + 0x200) + 2;
  *(int *)((int)param_1 + 0x200) = iVar9;
  if (iVar9 == *(int *)((int)param_1 + 0x204)) {
    FUN_0042abc0((int)param_1);
  }
  piVar4 = local_14;
  puStack_18 = &stack0xffffffcc;
  uVar8 = (**(code **)(**(int **)((int)param_1 + 0x218) + 0x18))();
  if (bVar3) {
    uVar8 = (**(code **)(**(int **)((int)param_1 + 0x218) + 0x1c))();
  }
  if (piVar1 != (int *)0x0) {
    uVar8 = (**(code **)(*piVar1 + 4))();
  }
  if (piVar4 != (int *)0x0) {
    uVar8 = (**(code **)(*piVar4 + 4))();
  }
  return CONCAT31((int3)((uint)uVar8 >> 8),1);
}

// ===== 0x4224d0  FUN_004224d0  (193 байт)
uint __fastcall FUN_004224d0(void *param_1)

{
  short *psVar1;
  uint uVar2;
  int iVar3;
  void *local_4;
  
  if (*(short **)((int)param_1 + 0x200) == *(short **)((int)param_1 + 0x204)) {
    local_4 = (void *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_4,&DAT_4ea5b8);
  }
  local_4 = param_1;
  FUN_00422c40(**(short **)((int)param_1 + 0x200) == 0x3c,"Expected a \'<\'.");
  iVar3 = *(int *)((int)param_1 + 0x200) + 2;
  *(int *)((int)param_1 + 0x200) = iVar3;
  if (iVar3 == *(int *)((int)param_1 + 0x204)) {
    FUN_0042abc0((int)param_1);
  }
  psVar1 = *(short **)((int)param_1 + 0x200);
  if (psVar1 == *(short **)((int)param_1 + 0x204)) {
    local_4 = (void *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_4,&DAT_4ea5b8);
  }
  if (*psVar1 == 0x21) {
    uVar2 = FUN_00420bb0(param_1);
    return uVar2 & 0xffffff00;
  }
  if (*psVar1 == 0x2f) {
    uVar2 = FUN_00421490(param_1);
    return uVar2 & 0xffffff00;
  }
  if (*psVar1 == 0x3f) {
    uVar2 = FUN_00421150(param_1);
    return uVar2 & 0xffffff00;
  }
  uVar2 = FUN_00422320(param_1);
  return uVar2 & 0xffffff00;
}

// ===== 0x4225a0  FUN_004225a0  (223 байт)
undefined4 __fastcall FUN_004225a0(void *param_1)

{
  ushort uVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 local_1c;
  undefined4 local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_00489ae0;
  local_10 = ExceptionList;
  local_14 = &stack0xffffffd8;
  local_8 = 0;
  if (*(ushort **)((int)param_1 + 0x200) == *(ushort **)((int)param_1 + 0x204)) {
    local_18 = 0;
    local_14 = &stack0xffffffd8;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_18,&DAT_4ea5b8);
  }
  uVar1 = **(ushort **)((int)param_1 + 0x200);
  local_8 = 0xffffffff;
  if (uVar1 == 0x3c) {
    local_14 = &stack0xffffffd8;
    uVar2 = FUN_004224d0(param_1);
    return CONCAT31((int3)(uVar2 >> 8),1);
  }
  if (uVar1 == 0x26) {
    local_14 = &stack0xffffffd8;
    uVar3 = FUN_004215a0(param_1);
    return CONCAT31((int3)((uint)uVar3 >> 8),1);
  }
  if (((&DAT_501b58)[uVar1] & 0x20) != 0) {
    local_14 = &stack0xffffffd8;
    uVar3 = FUN_00420230((int)param_1);
    return CONCAT31((int3)((uint)uVar3 >> 8),1);
  }
  if (((&DAT_501b58)[uVar1] & 1) != 0) {
    local_14 = &stack0xffffffd8;
    uVar3 = FUN_004205b0((int)param_1);
    return CONCAT31((int3)((uint)uVar3 >> 8),1);
  }
  local_1c = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_1c,&DAT_4ea8ec);
}

// ===== 0x4225e7  FUN_004225e7  (6 байт)
undefined1 * Catch_004225e7(void)

{
  return &LAB_004225ed;
}

// ===== 0x4226a0  FUN_004226a0  (39 байт)
void __fastcall FUN_004226a0(void *param_1)

{
  undefined4 uVar1;
  
  (**(code **)(**(int **)((int)param_1 + 0x218) + 0x10))();
  do {
    uVar1 = FUN_004225a0(param_1);
  } while ((char)uVar1 != '\0');
                    /* WARNING: Could not recover jumptable at 0x004226c4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(int **)((int)param_1 + 0x218) + 0x14))();
  return;
}

// ===== 0x4226d0  FUN_004226d0  (184 байт)
/* WARNING: Removing unreachable block (ram,0x00422759) */
/* WARNING: Removing unreachable block (ram,0x00422748) */
/* WARNING: Removing unreachable block (ram,0x00422714) */
/* WARNING: Removing unreachable block (ram,0x0042270a) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004226d0(void)

{
  int iVar1;
  uint *puVar2;
  uint uVar3;
  byte in_AF;
  byte in_TF;
  byte in_IF;
  byte in_NT;
  byte in_AC;
  byte in_VIF;
  byte in_VIP;
  byte in_ID;
  uint uVar4;
  undefined4 local_10;
  undefined4 local_c;
  
  if (DAT_517f64 == 0) {
    local_c = 0;
    local_10 = 0;
    uVar4 = (uint)(in_NT & 1) * 0x4000 | (uint)(in_IF & 1) * 0x200 | (uint)(in_TF & 1) * 0x100 |
            0x40 | (uint)(in_AF & 1) * 0x10 | 4 | (uint)(in_ID & 1) * 0x200000 |
            (uint)(in_VIP & 1) * 0x100000 | (uint)(in_VIF & 1) * 0x80000 |
            (uint)(in_AC & 1) * 0x40000;
    uVar3 = uVar4 ^ 0x200000;
    if (((uint)((uVar3 & 0x4000) != 0) * 0x4000 | (uint)((uVar3 & 0x200) != 0) * 0x200 |
         (uint)((uVar3 & 0x100) != 0) * 0x100 | (uint)((uVar3 & 0x40) != 0) * 0x40 |
         (uint)((uVar3 & 0x10) != 0) * 0x10 | (uint)((uVar3 & 4) != 0) * 4 |
         (uint)((uVar3 & 0x200000) != 0) * 0x200000 | (uint)((uVar3 & 0x40000) != 0) * 0x40000) ==
        uVar4) {
      DAT_517f64 = 0xffffffff;
    }
    else {
      cpuid_basic_info(0);
      iVar1 = cpuid_Version_info(1);
      local_c = *(undefined4 *)(iVar1 + 8);
      puVar2 = (uint *)cpuid(0x80000000);
      DAT_517f64 = *puVar2;
      if (0x80000000 < DAT_517f64) {
        iVar1 = cpuid(0x80000001);
        local_10 = *(undefined4 *)(iVar1 + 8);
        DAT_517f64 = 1;
      }
    }
    DAT_517f5c = local_c;
    _DAT_517f60 = local_10;
  }
  return;
}

// ===== 0x422790  FUN_00422790  (35 байт)
bool FUN_00422790(void)

{
  if (DAT_517f64 == 0) {
    FUN_004226d0();
  }
  return (bool)('\x01' - ((DAT_517f5c & 0x800000) != 0x800000));
}

// ===== 0x4227c0  FUN_004227c0  (194 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_004227c0(LPCSTR param_1)

{
  DWORD DVar1;
  uint unaff_retaddr;
  DWORD *pDVar2;
  LPOVERLAPPED p_Var3;
  DWORD local_208;
  CHAR local_204 [512];
  uint local_4;
  
  local_4 = DAT_512dfc ^ unaff_retaddr;
  if (DAT_501734 == (HANDLE)0xffffffff) {
    DAT_501734 = CreateFileA("Call.log",0x40000000,0,(LPSECURITY_ATTRIBUTES)0x0,4,0x80000080,
                               (HANDLE)0x0);
    wsprintfA(local_204,"%s%s<<New Session>>%s",PTR_DAT_501738,PTR_DAT_501738,PTR_DAT_501738);
    p_Var3 = (LPOVERLAPPED)0x0;
    pDVar2 = &local_208;
    DVar1 = lstrlenA(local_204);
    WriteFile(DAT_501734,local_204,DVar1,pDVar2,p_Var3);
  }
  p_Var3 = (LPOVERLAPPED)0x0;
  pDVar2 = &local_208;
  DVar1 = lstrlenA(param_1);
  WriteFile(DAT_501734,param_1,DVar1,pDVar2,p_Var3);
  return;
}

// ===== 0x422890  FUN_00422890  (13 байт)
void FUN_00422890(void)

{
  FUN_004227c0(PTR_DAT_501738);
  return;
}

// ===== 0x4228a0  FUN_004228a0  (89 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_004228a0(undefined4 param_1)

{
  uint unaff_retaddr;
  CHAR local_104 [256];
  uint local_4;
  
  local_4 = DAT_512dfc ^ unaff_retaddr;
  wsprintfA(local_104,"Call to %s (",param_1);
  FUN_004227c0(local_104);
  FUN_00422890();
  return;
}

// ===== 0x422900  FUN_00422900  (18 байт)
void FUN_00422900(void)

{
  FUN_004227c0("  )");
  FUN_00422890();
  return;
}

// ===== 0x422920  FUN_00422920  (97 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_00422920(undefined4 param_1,undefined4 param_2)

{
  uint unaff_retaddr;
  CHAR local_104 [256];
  uint local_4;
  
  local_4 = DAT_512dfc ^ unaff_retaddr;
  wsprintfA(local_104,"  %s = %s",param_1,param_2);
  FUN_004227c0(local_104);
  FUN_00422890();
  return;
}

// ===== 0x422990  FUN_00422990  (97 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_00422990(undefined4 param_1,undefined4 param_2)

{
  uint unaff_retaddr;
  CHAR local_104 [256];
  uint local_4;
  
  local_4 = DAT_512dfc ^ unaff_retaddr;
  wsprintfA(local_104,"  %s = %u",param_1,param_2);
  FUN_004227c0(local_104);
  FUN_00422890();
  return;
}

// ===== 0x422a00  FUN_00422a00  (97 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_00422a00(undefined4 param_1,undefined4 param_2)

{
  uint unaff_retaddr;
  CHAR local_104 [256];
  uint local_4;
  
  local_4 = DAT_512dfc ^ unaff_retaddr;
  wsprintfA(local_104,"  %s = %08x",param_1,param_2);
  FUN_004227c0(local_104);
  FUN_00422890();
  return;
}

// ===== 0x422a70  FUN_00422a70  (162 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_00422a70(undefined4 param_1,int param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  uint unaff_retaddr;
  char *pcVar3;
  CHAR local_104 [256];
  uint local_4;
  
  local_4 = DAT_512dfc ^ unaff_retaddr;
  iVar1 = param_3[1];
  iVar2 = 0;
  if (iVar1 != 0) {
    do {
      if (*param_3 == param_2) {
        iVar2 = iVar1;
      }
      iVar1 = param_3[3];
      param_3 = param_3 + 2;
    } while (iVar1 != 0);
    if (iVar2 != 0) {
      pcVar3 = "  %s = %s";
      param_2 = iVar2;
      goto LAB_00422add;
    }
  }
  pcVar3 = "  %s = #Unknown(0x%08x)";
LAB_00422add:
  wsprintfA(local_104,pcVar3,param_1,param_2);
  FUN_004227c0(local_104);
  FUN_00422890();
  return;
}

// ===== 0x422b20  FUN_00422b20  (29 байт)
char * __cdecl FUN_00422b20(int param_1)

{
  char *pcVar1;
  
  pcVar1 = "Unknown ePerformance";
  if (param_1 == 0) {
    pcVar1 = "80386";
  }
  else if (param_1 == 1) {
    return "MMX";
  }
  return pcVar1;
}

// ===== 0x422b40  FUN_00422b40  (124 байт)
char * __cdecl FUN_00422b40(undefined4 param_1)

{
  char *pcVar1;
  
  pcVar1 = "Unknown SurfaceFormat";
  switch(param_1) {
  case 1:
    return "SurfaceFormat_A8R8G8B8";
  case 2:
    return "SurfaceFormat_A8B8G8R8";
  case 3:
    return "SurfaceFormat_X8R8G8B8";
  case 4:
    return "SurfaceFormat_X8B8G8R8";
  case 5:
    pcVar1 = "SurfaceFormat_A8R5G6B5";
    break;
  case 6:
    return "SurfaceFormat_R5G6B5";
  case 7:
    return "SurfaceFormat_A1R5G5B5";
  case 8:
    return "SurfaceFormat_X1R5G5B5";
  case 9:
    return "SurfaceFormat_A4R4G4B4";
  case 10:
    return "SurfaceFormat_X4R4G4B4";
  case 0xb:
    return "SurfaceFormat_A8Y8";
  case 0xc:
    return "SurfaceFormat_A8I8";
  case 0xd:
    return "SurfaceFormat_Y8";
  case 0xe:
    return "SurfaceFormat_I8";
  case 0xf:
    return "SurfaceFormat_R3G3B2";
  case 0x10:
    return "SurfaceFormat_A2R2G2B2";
  case 0x11:
    return "SurfaceFormat_A8";
  }
  return pcVar1;
}

// ===== 0x422c00  FUN_00422c00  (45 байт)
char * __cdecl FUN_00422c00(undefined4 param_1)

{
  char *pcVar1;
  
  pcVar1 = "Unknown Beautiness";
  switch(param_1) {
  case 0:
    return "Texure based";
  case 1:
    return "Force LowRes";
  case 2:
    return "Force NormRes";
  case 3:
    pcVar1 = "Force HiRes";
  }
  return pcVar1;
}

// ===== 0x422c40  FUN_00422c40  (32 байт)
void __cdecl FUN_00422c40(char param_1,undefined4 param_2)

{
  if (param_1 == '\0') {
    _param_1 = param_2;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&param_1,&DAT_4ea974);
  }
  return;
}

// ===== 0x422c60  FUN_00422c60  (57 байт)
undefined4 * __fastcall FUN_00422c60(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0x3e9e00d2;
  param_1[5] = 0x3f1c01a3;
  param_1[6] = 0x3da7ef9e;
  param_1[0x107] = 0;
  puVar2 = param_1 + 7;
  for (iVar1 = 0x100; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  return param_1;
}

// ===== 0x422ca0  FUN_00422ca0  (321 байт)
undefined8 __thiscall FUN_00422ca0(void *this,int param_1)

{
  undefined1 uVar1;
  char *pcVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined1 *puVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  
  uVar4 = -(uint)(param_1 != 0) & 0x12;
  iVar5 = uVar4 + 0xec;
  *(int *)this = iVar5;
  uVar7 = FUN_00480c30();
  *(int *)((int)this + 4) = (int)uVar7;
  uVar8 = FUN_00480c30();
  iVar3 = 0;
  *(int *)((int)this + 8) = (int)uVar8;
  *(int *)((int)this + 0xc) = (iVar5 - (int)uVar8) - (int)uVar7;
  if (param_1 == 0) {
    iVar3 = 0;
    pcVar2 = (char *)((int)this + 0x1c);
    do {
      pcVar2[3] = '\x02';
      pcVar2[0x3db] = '\x02';
      *pcVar2 = (char)iVar3;
      pcVar2[1] = '\0';
      pcVar2[2] = '\0';
      pcVar2[0x3d8] = (char)iVar3 + -10;
      pcVar2[0x3d9] = '\0';
      pcVar2[0x3da] = '\0';
      iVar3 = iVar3 + 1;
      pcVar2 = pcVar2 + 4;
    } while (iVar3 < 10);
    iVar5 = 10;
    iVar3 = *(int *)this + 10;
    if (10 < iVar3) {
      puVar6 = (undefined1 *)((int)this + 0x45);
      do {
        uVar7 = FUN_00480c30();
        uVar1 = (undefined1)uVar7;
        puVar6[-1] = uVar1;
        *puVar6 = uVar1;
        puVar6[1] = uVar1;
        puVar6[2] = 4;
        iVar5 = iVar5 + 1;
        puVar6 = puVar6 + 4;
      } while (iVar5 < *(int *)this + 10);
      return CONCAT44((int)(uVar7 >> 0x20),1);
    }
  }
  else {
    iVar5 = 1;
    if (1 < uVar4 + 0xed) {
      puVar6 = (undefined1 *)((int)this + 0x21);
      do {
        uVar7 = FUN_00480c30();
        uVar1 = (undefined1)uVar7;
        puVar6[-1] = uVar1;
        *puVar6 = uVar1;
        puVar6[1] = uVar1;
        puVar6[2] = 4;
        iVar5 = iVar5 + 1;
        puVar6 = puVar6 + 4;
        iVar3 = *(int *)this + 1;
      } while (iVar5 < iVar3);
    }
  }
  return CONCAT44(iVar3,1);
}

// ===== 0x422df0  FUN_00422df0  (383 байт)
undefined4 __thiscall FUN_00422df0(void *this,int param_1)

{
  uint uVar1;
  char *pcVar2;
  int iVar3;
  undefined1 *puVar4;
  uint uVar5;
  
  uVar1 = -(uint)(param_1 != 0) & 0x13;
  *(uint *)this = uVar1 + 0xec;
  if (param_1 != 0) {
    uVar5 = 1;
    if (1 < uVar1 + 0xed) {
      puVar4 = (undefined1 *)((int)this + 0x21);
      do {
        puVar4[-1] = (char)((((int)uVar5 >> 5 & 7U) * 0xff) / 7);
        *puVar4 = (char)((((int)uVar5 >> 2 & 7U) * 0xff) / 7);
        puVar4[1] = (char)((ulonglong)((longlong)(int)((uVar5 & 3) * 0xff) * 0x55555556) >> 0x20);
        puVar4[2] = 4;
        uVar5 = uVar5 + 1;
        puVar4 = puVar4 + 4;
      } while ((int)uVar5 < *(int *)this + 1);
    }
    return 1;
  }
  uVar1 = 10;
  puVar4 = (undefined1 *)((int)this + 0x45);
  do {
    puVar4[-1] = (char)((((int)uVar1 >> 5 & 7U) * 0xff) / 7);
    *puVar4 = (char)((((int)uVar1 >> 2 & 7U) * 0xff) / 7);
    puVar4[1] = (char)((ulonglong)((longlong)(int)((uVar1 & 3) * 0xff) * 0x55555556) >> 0x20);
    puVar4[2] = 4;
    uVar1 = uVar1 + 1;
    puVar4 = puVar4 + 4;
  } while ((int)uVar1 < *(int *)this + 10);
  iVar3 = 0;
  pcVar2 = (char *)((int)this + 0x1c);
  do {
    pcVar2[3] = '\x02';
    pcVar2[0x3db] = '\x02';
    *pcVar2 = (char)iVar3;
    pcVar2[1] = '\0';
    pcVar2[2] = '\0';
    pcVar2[0x3d8] = (char)iVar3 + -10;
    pcVar2[0x3d9] = '\0';
    pcVar2[0x3da] = '\0';
    iVar3 = iVar3 + 1;
    pcVar2 = pcVar2 + 4;
  } while (iVar3 < 10);
  return 1;
}

// ===== 0x422f70  FUN_00422f70  (57 байт)
bool __cdecl FUN_00422f70(int param_1,undefined4 param_2)

{
  if (DAT_513e50 != '\0') {
    FUN_004228a0(param_2);
    FUN_00422a70("#Return",param_1,(int *)&DAT_501768);
    FUN_00422900();
  }
  return param_1 == 0;
}

// ===== 0x422fb0  FUN_00422fb0  (201 байт)
char * FUN_00422fb0(undefined *param_1)

{
  char *pcVar1;
  
  if (param_1 == (undefined *)0x0) {
    return "Null";
  }
  if ((code *)param_1 == FUN_00427230) {
    return "presentWindow_8_16_32_80386";
  }
  if (param_1 == &DAT_427400) {
    return "presentWindow_8_16_32_FPU";
  }
  if (param_1 == &LAB_00427630) {
    return "presentWindow_8_16_32_MMX";
  }
  if (param_1 == &DAT_427890) {
    return "presentWindow_8_16_32_SSE";
  }
  if ((code *)param_1 == FUN_004282e0) {
    return "presentFullScreen_8_16_32_80386";
  }
  if (param_1 == &DAT_428480) {
    return "presentFullScreen_8_16_32_FPU";
  }
  if (param_1 == &LAB_00428690) {
    return "presentFullScreen_8_16_32_MMX";
  }
  if (param_1 == &DAT_4288b0) {
    return "presentFullScreen_8_16_32_SSE";
  }
  if (param_1 == &LAB_00427af0) {
    return "presentWindow_24";
  }
  if (param_1 == &LAB_004280d0) {
    return "presentFullScreen_24";
  }
  if (param_1 == &LAB_00426e30) {
    return "presentWindow_8_Grey";
  }
  pcVar1 = "presentFullScreen_8_Grey";
  if (param_1 != &LAB_00427d20) {
    pcVar1 = "Unknown";
  }
  return pcVar1;
}

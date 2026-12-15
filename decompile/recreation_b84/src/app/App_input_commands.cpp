// Ввод, курсоры, камера, обработка команд игры (shortcuts)
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x404000–0x408c50, функций: 71.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x404000  FUN_00404000  (50 байт)
void __fastcall FUN_00404000(exception *param_1)

{
  *(undefined ***)param_1 = &PTR_FUN_004e5c58;
  if (0xf < *(uint *)(param_1 + 0x24)) {
    _free(*(void **)(param_1 + 0x10));
  }
  *(undefined4 *)(param_1 + 0x24) = 0xf;
  *(undefined4 *)(param_1 + 0x20) = 0;
  param_1[0x10] = (exception)0x0;
  exception::~exception(param_1);
  return;
}

// ===== 0x404070  FUN_00404070  (101 байт)
exception * __thiscall FUN_00404070(void *this,exception *param_1)

{
  
  exception::exception(this,param_1);
  *(undefined ***)this = &PTR_FUN_004e5c58;
  *(undefined4 *)((int)this + 0x24) = 0xf;
  *(undefined4 *)((int)this + 0x20) = 0;
  *(undefined1 *)((int)this + 0x10) = 0;
  FUN_004043f0((void *)((int)this + 0xc),param_1 + 0xc,0,0xffffffff);
  return this;
}

// ===== 0x4040e0  FUN_004040e0  (18 байт)
void FUN_004040e0(void)

{
  undefined4 *in_EAX;
  
  *in_EAX = &PTR_LAB_004e7de0;
  in_EAX[2] = 0;
  in_EAX[3] = 0;
  in_EAX[4] = 0;
  return;
}

// ===== 0x404100  FUN_00404100  (263 байт)
/* WARNING: Removing unreachable block (ram,0x00404180) */
/* WARNING: Removing unreachable block (ram,0x004041f7) */

int * __thiscall FUN_00404100(void *this,int *param_1,undefined4 param_2)

{
  int iVar1;
  int *piVar2;
  int *local_20;
  int local_1c;
  uint local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_004967f7;
  local_10 = ExceptionList;
  local_14 = &stack0xffffffcc;
  local_18 = 0;
  local_1c = 0;
  while( true ) {
    if (*(int *)((int)this + 8) == 0) {
      iVar1 = 0;
    }
    else {
      iVar1 = *(int *)((int)this + 0xc) - *(int *)((int)this + 8) >> 2;
    }
    local_8._1_3_ = 0;
    if (local_1c == iVar1) {
      *param_1 = 0;
      return param_1;
    }
    local_8._0_1_ = 2;
    piVar2 = (int *)(**(code **)(**(int **)(*(int *)((int)this + 8) + local_1c * 4) + 8))
                              (&local_20,param_2);
    local_8._0_1_ = 3;
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    piVar2 = (int *)*piVar2;
    local_8._0_1_ = 2;
    if (local_20 != (int *)0x0) {
      (**(code **)(*local_20 + 4))();
    }
    local_20 = (int *)0x0;
    if (piVar2 != (int *)0x0) break;
    local_1c = local_1c + 1;
  }
  *param_1 = (int)piVar2;
  (**(code **)*piVar2)();
  local_18 = local_18 | 1;
  local_8 = (uint)local_8._1_3_ << 8;
  (**(code **)(*piVar2 + 4))();
  return param_1;
}

// ===== 0x4041c3  FUN_004041c3  (6 байт)
undefined * Catch_004041c3(void)

{
  return &DAT_4041c9;
}

// ===== 0x404240  FUN_00404240  (85 байт)
void FUN_00404240(int *param_1)

{
  
  FUN_0040d940();
  if (param_1 != (int *)0x0) {
    (**(code **)(*param_1 + 4))();
  }
  return;
}

// ===== 0x4042a0  FUN_004042a0  (109 байт)
int * __cdecl FUN_004042a0(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_10;
  
  piVar2 = (int *)FUN_00404380();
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

// ===== 0x404310  FUN_00404310  (57 байт)
int __thiscall FUN_00404310(void *this,char *param_1)

{
  char cVar1;
  char *pcVar2;
  
  *(undefined4 *)((int)this + 0x18) = 0xf;
  *(undefined4 *)((int)this + 0x14) = 0;
  *(undefined1 *)((int)this + 4) = 0;
  pcVar2 = param_1;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  FUN_00404530(this,(undefined4 *)param_1,(int)pcVar2 - (int)(param_1 + 1));
  return (int)this;
}

// ===== 0x404350  FUN_00404350  (38 байт)
void __fastcall FUN_00404350(int param_1)

{
  if (0xf < *(uint *)(param_1 + 0x18)) {
    _free(*(void **)(param_1 + 4));
  }
  *(undefined4 *)(param_1 + 0x18) = 0xf;
  *(undefined4 *)(param_1 + 0x14) = 0;
  *(undefined1 *)(param_1 + 4) = 0;
  return;
}

// ===== 0x404380  FUN_00404380  (101 байт)
void FUN_00404380(void)

{
  void *pvVar1;
  undefined4 *puVar2;
  undefined4 *unaff_ESI;
  undefined8 uVar3;
  
  pvVar1 = operator_new(0x18);
  if (pvVar1 == (void *)0x0) {
    uVar3 = 0;
  }
  else {
    uVar3 = FUN_004040e0();
    *(undefined4 *)uVar3 = &PTR_FUN_004e7dd0;
    ((undefined4 *)uVar3)[5] = (int)((ulonglong)uVar3 >> 0x20);
  }
  puVar2 = (undefined4 *)uVar3;
  *unaff_ESI = puVar2;
  if (puVar2 != (undefined4 *)((ulonglong)uVar3 >> 0x20)) {
    (**(code **)*puVar2)(pvVar1);
  }
  return;
}

// ===== 0x4043f0  FUN_004043f0  (166 байт)
void * __thiscall FUN_004043f0(void *this,void *param_1,uint param_2,uint param_3)

{
  bool bVar1;
  int *piVar2;
  uint uVar3;
  int *piVar4;
  uint uVar5;
  int iVar6;
  undefined4 *puVar7;
  
  if (*(uint *)((int)param_1 + 0x14) < param_2) {
    throwInvalidStringPosition();
  }
  uVar5 = *(int *)((int)param_1 + 0x14) - param_2;
  if (param_3 < uVar5) {
    uVar5 = param_3;
  }
  if (this != param_1) {
    bVar1 = FUN_00404690(this,uVar5,'\x01');
    if (bVar1) {
      if (*(uint *)((int)param_1 + 0x18) < 0x10) {
        iVar6 = (int)param_1 + 4;
      }
      else {
        iVar6 = *(int *)((int)param_1 + 4);
      }
      piVar2 = (int *)((int)this + 4);
      piVar4 = piVar2;
      if (0xf < *(uint *)((int)this + 0x18)) {
        piVar4 = (undefined4 *)*piVar2;
      }
      puVar7 = (undefined4 *)(iVar6 + param_2);
      for (uVar3 = uVar5 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
        *piVar4 = *puVar7;
        puVar7 = puVar7 + 1;
        piVar4 = piVar4 + 1;
      }
      for (uVar3 = uVar5 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
        *(undefined1 *)piVar4 = *(undefined1 *)puVar7;
        puVar7 = (undefined4 *)((int)puVar7 + 1);
        piVar4 = (undefined4 *)((int)piVar4 + 1);
      }
      *(uint *)((int)this + 0x14) = uVar5;
      if (0xf < *(uint *)((int)this + 0x18)) {
        piVar2 = (int *)*piVar2;
      }
      *(undefined1 *)((int)piVar2 + uVar5) = 0;
    }
    return this;
  }
  FUN_004045d0(this,uVar5 + param_2,0xffffffff);
  FUN_004045d0(this,0,param_2);
  return this;
}

// ===== 0x4044a0  FUN_004044a0  (76 байт)
void FUN_004044a0(void)

{
  int *piVar1;
  int unaff_EBX;
  int *piVar2;
  
  piVar2 = *(int **)(unaff_EBX + 4);
  if (piVar2 != (int *)0x0) {
    piVar1 = *(int **)(unaff_EBX + 8);
    for (; piVar2 != piVar1; piVar2 = piVar2 + 1) {
      if ((int *)*piVar2 != (int *)0x0) {
        (**(code **)(*(int *)*piVar2 + 4))();
      }
      *piVar2 = 0;
    }
    _free(*(void **)(unaff_EBX + 4));
  }
  *(undefined4 *)(unaff_EBX + 4) = 0;
  *(undefined4 *)(unaff_EBX + 8) = 0;
  *(undefined4 *)(unaff_EBX + 0xc) = 0;
  return;
}

// ===== 0x4044f0  FUN_004044f0  (39 байт)
void __fastcall FUN_004044f0(void *param_1)

{
  *(int *)((int)param_1 + 0x14) = *(int *)((int)param_1 + 0x14) + -1;
  if ((*(int *)((int)param_1 + 0x14) == 0) && (param_1 != (void *)0x0)) {
    FUN_00404520();
    _free(param_1);
  }
  return;
}

// ===== 0x404520  FUN_00404520  (13 байт)
void FUN_00404520(void)

{
  FUN_004044a0();
  return;
}

// ===== 0x404530  FUN_00404530  (159 байт)
void * __thiscall FUN_00404530(void *this,undefined4 *param_1,uint param_2)

{
  bool bVar1;
  uint *puVar2;
  void *pvVar3;
  uint uVar4;
  uint *puVar5;
  
  uVar4 = *(uint *)((int)this + 0x18);
  puVar5 = (uint *)((int)this + 4);
  puVar2 = puVar5;
  if (0xf < uVar4) {
    puVar2 = (uint *)*puVar5;
  }
  if (puVar2 <= param_1) {
    puVar2 = puVar5;
    if (0xf < uVar4) {
      puVar2 = (uint *)*puVar5;
    }
    if (param_1 < (undefined4 *)(*(int *)((int)this + 0x14) + (int)puVar2)) {
      if (0xf < uVar4) {
        puVar5 = (uint *)*puVar5;
      }
      pvVar3 = FUN_004043f0(this,this,(int)param_1 - (int)puVar5,param_2);
      return pvVar3;
    }
  }
  bVar1 = FUN_00404690(this,param_2,'\x01');
  if (bVar1) {
    puVar2 = puVar5;
    if (0xf < *(uint *)((int)this + 0x18)) {
      puVar2 = (uint *)*puVar5;
    }
    for (uVar4 = param_2 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
      *puVar2 = *param_1;
      param_1 = param_1 + 1;
      puVar2 = puVar2 + 1;
    }
    for (uVar4 = param_2 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
      *(char *)puVar2 = (char)*param_1;
      param_1 = (uint *)((int)param_1 + 1);
      puVar2 = (uint *)((int)puVar2 + 1);
    }
    *(uint *)((int)this + 0x14) = param_2;
    if (0xf < *(uint *)((int)this + 0x18)) {
      puVar5 = (uint *)*puVar5;
    }
    *(undefined1 *)(param_2 + (int)puVar5) = 0;
  }
  return this;
}

// ===== 0x4045d0  FUN_004045d0  (181 байт)
int __thiscall FUN_004045d0(void *this,uint param_1,uint param_2)

{
  undefined4 *puVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  if (*(uint *)((int)this + 0x14) < param_1) {
    throwInvalidStringPosition();
  }
  uVar2 = *(int *)((int)this + 0x14) - param_1;
  if (uVar2 < param_2) {
    param_2 = uVar2;
  }
  if (param_2 != 0) {
    puVar4 = (undefined4 *)((int)this + 4);
    puVar3 = puVar4;
    puVar1 = puVar4;
    if (0xf < *(uint *)((int)this + 0x18)) {
      puVar3 = (undefined4 *)*puVar4;
      puVar1 = (undefined4 *)*puVar4;
    }
    _memmove((void *)((int)puVar3 + param_1),(void *)((int)puVar1 + param_2 + param_1),
             uVar2 - param_2);
    uVar2 = *(int *)((int)this + 0x14) - param_2;
    if (uVar2 == 0xffffffff) {
      throwStringTooLong();
    }
    if (*(uint *)((int)this + 0x18) < uVar2) {
      FUN_00404810(uVar2);
    }
    else if (uVar2 == 0) {
      *(undefined4 *)((int)this + 0x14) = 0;
      if (0xf < *(uint *)((int)this + 0x18)) {
        puVar4 = (undefined4 *)*puVar4;
      }
      *(undefined1 *)puVar4 = 0;
      return (int)this;
    }
    if (uVar2 != 0) {
      *(uint *)((int)this + 0x14) = uVar2;
      if (0xf < *(uint *)((int)this + 0x18)) {
        puVar4 = (undefined4 *)*puVar4;
      }
      *(undefined1 *)(uVar2 + (int)puVar4) = 0;
    }
  }
  return (int)this;
}

// ===== 0x404690  FUN_00404690  (193 байт)
bool __thiscall FUN_00404690(void *this,uint param_1,char param_2)

{
  uint uVar1;
  
  if (param_1 == 0xffffffff) {
    throwStringTooLong();
  }
  uVar1 = *(uint *)((int)this + 0x18);
  if (uVar1 < param_1) {
    if (param_2 != '\0') {
      FUN_00404810(param_1);
      return param_1 != 0;
    }
    FUN_00404810(param_1);
    return param_1 != 0;
  }
  if ((param_2 != '\0') && (param_1 < 0x10)) {
    if (0xf < uVar1) {
      _free(*(void **)((int)this + 4));
    }
    *(undefined4 *)((int)this + 0x18) = 0xf;
    *(undefined4 *)((int)this + 0x14) = 0;
    *(undefined1 *)((int)this + 4) = 0;
    return param_1 != 0;
  }
  if (param_1 == 0) {
    *(undefined4 *)((int)this + 0x14) = 0;
    if (0xf < uVar1) {
      **(undefined1 **)((int)this + 4) = 0;
      return false;
    }
    *(undefined1 *)((int)this + 4) = 0;
  }
  return param_1 != 0;
}

// ===== 0x404760  FUN_00404760  (35 байт)
void FUN_00404760(void)

{
  int *in_EAX;
  int *unaff_EDI;
  
  for (; in_EAX != unaff_EDI; in_EAX = in_EAX + 1) {
    if ((int *)*in_EAX != (int *)0x0) {
      (**(code **)(*(int *)*in_EAX + 4))();
    }
    *in_EAX = 0;
  }
  return;
}

// ===== 0x404790  FUN_00404790  (122 байт)
void FUN_00404790(void)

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

// ===== 0x404810  FUN_00404810  (85 байт)
void FUN_00404810(uint param_1)

{
  undefined4 *puVar1;
  undefined4 extraout_ECX;
  uint uVar2;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_00495c40;
  pvStack_10 = ExceptionList;
  uVar2 = param_1 | 0xf;
  if ((param_1 | 0xf) == 0xffffffff) {
    uVar2 = param_1;
  }
  local_8 = 0;
  puVar1 = operator_new(uVar2 + 1);
  FUN_0040488e(extraout_ECX,puVar1);
  return;
}

// ===== 0x404865  FUN_00404865  (32 байт)
undefined * Catch_00404865(void)

{
  void *pvVar1;
  int unaff_EBP;
  
  *(int *)(unaff_EBP + -0x14) = *(int *)(unaff_EBP + 8);
  *(BADSPACEBASE **)(unaff_EBP + -0x10) = register0x00000010;
  *(undefined1 *)(unaff_EBP + -4) = 2;
  pvVar1 = operator_new(*(int *)(unaff_EBP + 8) + 1);
  *(void **)(unaff_EBP + 8) = pvVar1;
  return &DAT_404885;
}

// ===== 0x40488e  FUN_0040488e  (111 байт)
void __fastcall FUN_0040488e(undefined4 param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int unaff_EBX;
  int unaff_EBP;
  uint unaff_ESI;
  undefined4 *puVar5;
  
  uVar3 = *(uint *)(unaff_EBP + 0xc);
  iVar4 = 0;
  if (uVar3 != 0) {
    if (*(uint *)(unaff_EBX + 0x18) < 0x10) {
      puVar1 = (undefined4 *)(unaff_EBX + 4);
    }
    else {
      puVar1 = *(undefined4 **)(unaff_EBX + 4);
    }
    puVar5 = param_2;
    for (uVar2 = uVar3 >> 2; uVar2 != 0; uVar2 = uVar2 - 1) {
      *puVar5 = *puVar1;
      puVar1 = puVar1 + 1;
      puVar5 = puVar5 + 1;
    }
    for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
      *(undefined1 *)puVar5 = *(undefined1 *)puVar1;
      puVar1 = (undefined4 *)((int)puVar1 + 1);
      puVar5 = (undefined4 *)((int)puVar5 + 1);
    }
    unaff_ESI = *(uint *)(unaff_EBP + -0x14);
    iVar4 = *(int *)(unaff_EBP + 0xc);
  }
  if (0xf < *(uint *)(unaff_EBX + 0x18)) {
    _free(*(void **)(unaff_EBX + 4));
    param_2 = *(undefined4 **)(unaff_EBP + 8);
    iVar4 = *(int *)(unaff_EBP + 0xc);
  }
  puVar1 = (undefined4 *)(unaff_EBX + 4);
  *(undefined1 *)puVar1 = 0;
  *puVar1 = param_2;
  *(uint *)(unaff_EBX + 0x18) = unaff_ESI;
  *(int *)(unaff_EBX + 0x14) = iVar4;
  if (0xf < unaff_ESI) {
    puVar1 = param_2;
  }
  *(undefined1 *)((int)puVar1 + iVar4) = 0;
  return;
}

// ===== 0x4048fd  FUN_004048fd  (48 байт)
void Catch_004048fd(void)

{
  int iVar1;
  int unaff_EBP;
  
  iVar1 = *(int *)(unaff_EBP + -0x18);
  if (0xf < *(uint *)(iVar1 + 0x18)) {
    _free(*(void **)(iVar1 + 4));
  }
  *(undefined4 *)(iVar1 + 0x18) = 0xf;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(undefined1 *)(iVar1 + 4) = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x404930  FUN_00404930  (44 байт)
void __cdecl FUN_00404930(int *param_1,int *param_2,int *param_3)

{
  undefined4 *unaff_ESI;
  
  FUN_004049f0(unaff_ESI,param_1,param_2,param_3);
  return;
}

// ===== 0x404960  FUN_00404960  (107 байт)
void __thiscall FUN_00404960(void *this,int *param_1,int *param_2)

{
  undefined4 *puVar1;
  undefined4 *unaff_FS_OFFSET;
  undefined4 local_10;
  undefined1 *puStack_c;
  undefined1 local_8;
  undefined3 uStack_7;
  
  puStack_c = &LAB_00495731;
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

// ===== 0x4049ba  FUN_004049ba  (35 байт)
void Catch_004049ba(void)

{
  int iVar1;
  int unaff_EBP;
  int iVar2;
  
  iVar1 = *(int *)(unaff_EBP + 8);
  for (iVar2 = *(int *)(unaff_EBP + -0x14); iVar2 != iVar1; iVar2 = iVar2 + 4) {
    FUN_0040e850();
  }
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x4049f0  FUN_004049f0  (85 байт)
undefined4 * __cdecl FUN_004049f0(undefined4 *param_1,int *param_2,int *param_3,int *param_4)

{
  int *piVar1;
  
  if (param_2 == param_3) {
    *param_1 = param_4;
    return param_1;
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
  return param_1;
}

// ===== 0x404a50  FUN_00404a50  (77 байт)
void FUN_00404a50(undefined4 *param_1)

{
  undefined4 *unaff_ESI;
  undefined4 *unaff_EDI;
  
  *unaff_ESI = param_1;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  unaff_ESI[1] = *unaff_EDI;
  unaff_ESI[2] = unaff_EDI[1];
  *(undefined1 *)(unaff_ESI + 3) = 0;
  return;
}

// ===== 0x404aa0  FUN_00404aa0  (26 байт)
void FUN_00404aa0(void)

{
  undefined4 *puVar1;
  int in_EAX;
  int *unaff_ESI;
  
  puVar1 = *(undefined4 **)(in_EAX + 0x34);
  *unaff_ESI = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)(0);
  }
  return;
}

// ===== 0x404ac0  FUN_00404ac0  (26 байт)
void FUN_00404ac0(void)

{
  undefined4 *puVar1;
  int in_EAX;
  int *unaff_ESI;
  
  puVar1 = *(undefined4 **)(in_EAX + 0x24);
  *unaff_ESI = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)(0);
  }
  return;
}

// ===== 0x404ae0  Capture::findNumberedPath  (209 байт)  [medium: src/app/App_input_commands.cpp:733 — Форматирует номер с ведущими нулями и проверяет 0x416550; вызовы levelshot_ и screenshot_ в 0x408340 и 0x40f950]
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

uint __fastcall Capture::findNumberedPath(int param_1,LPSTR param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  uint unaff_retaddr;
  CHAR local_50 [52];
  int *local_1c;
  uint local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  uint local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00495438;
  local_10 = ExceptionList;
  local_18 = DAT_512dfc ^ unaff_retaddr;
  local_14 = &stack0xffffffa4;
  iVar3 = 1;
  uVar1 = wsprintfA(local_50,"%%s%%0%dd%%s",param_1);
  if (0 < param_1) {
    do {
      iVar3 = iVar3 * 10;
      param_1 = param_1 + -1;
    } while (param_1 != 0);
  }
  iVar4 = 0;
  while( true ) {
    if (iVar3 <= iVar4) {
      return uVar1 & 0xffffff00;
    }
    wsprintfA(param_2,local_50,param_3,iVar4,param_4);
    local_8 = 0;
    uVar2 = FUN_00416550(&local_1c,param_2);
    if (local_1c == (int *)0x0) break;
    local_8 = local_8 & 0xffffff00;
    uVar1 = (**(code **)(*local_1c + 4))();
    local_1c = (int *)0x0;
    local_8 = 0xffffffff;
    iVar4 = iVar4 + 2;
  }
  return CONCAT31((int3)((uint)uVar2 >> 8),1);
}

// ===== 0x404b8f  FUN_00404b8f  (6 байт)
undefined4 Catch_00404b8f(void)

{
  return 0x404b95;
}

// ===== 0x404bc0  FUN_00404bc0  (376 байт)
int * FUN_00404bc0(int *param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  int *piVar2;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  int *piStack_2c;
  int *piStack_28;
  int *piStack_24;
  int *piStack_20;
  int *piStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  *param_1 = (int)&PTR_LAB_004e8e58;
  param_1[1] = 0;
  param_1[2] = 0;
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
  }
  if ((int *)param_1[1] != (int *)0x0) {
    (**(code **)(*(int *)param_1[1] + 4))();
  }
  param_1[1] = (int)param_2;
  App::retainSfxEngine();
  puStack_18 = &stack0xffffffc4;
  local_4._0_1_ = 4;
  uStack_40 = 0x404c3a;
  puVar1 = (undefined4 *)FUN_00404aa0();
  uStack_40 = *puVar1;
  puStack_14 = (undefined1 *)&uStack_40;
  local_4._0_1_ = 6;
  uStack_44 = 0x404c55;
  puVar1 = (undefined4 *)FUN_00404ac0();
  uStack_44 = *puVar1;
  puStack_10 = (undefined1 *)&uStack_44;
  local_4._0_1_ = 8;
  uStack_48 = 0x404c70;
  puVar1 = (undefined4 *)FUN_00401130();
  uStack_48 = *puVar1;
  puStack_10 = (undefined1 *)&uStack_48;
  local_4._0_1_ = 0xc;
  piVar2 = (int *)createGUIEngine(&piStack_2c);
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)param_1[2] != (int *)0x0) {
    (**(code **)(*(int *)param_1[2] + 4))();
  }
  param_1[2] = *piVar2;
  local_4._0_1_ = 0xc;
  if (piStack_2c != (int *)0x0) {
    (**(code **)(*piStack_2c + 4))();
  }
  piStack_2c = (int *)0x0;
  local_4._0_1_ = 0xb;
  if (piStack_28 != (int *)0x0) {
    (**(code **)(*piStack_28 + 4))();
  }
  piStack_28 = (int *)0x0;
  local_4._0_1_ = 10;
  if (piStack_24 != (int *)0x0) {
    (**(code **)(*piStack_24 + 4))();
  }
  piStack_24 = (int *)0x0;
  local_4._0_1_ = 3;
  if (piStack_20 != (int *)0x0) {
    (**(code **)(*piStack_20 + 4))();
  }
  piStack_20 = (int *)0x0;
  if (piStack_1c != (int *)0x0) {
    (**(code **)(*piStack_1c + 4))();
  }
  uStack_40 = 0x404d22;
  Input::loadCursorSet(param_1);
  return param_1;
}

// ===== 0x404d40  FUN_00404d40  (25 байт)
undefined4 __fastcall FUN_00404d40(undefined4 param_1)

{
  FUN_00404ac0();
  return param_1;
}

// ===== 0x404d60  FUN_00404d60  (61 байт)
void __fastcall FUN_00404d60(int param_1)

{
  Input::unloadCursorSet(param_1);
  if (*(int **)(param_1 + 4) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 4) + 4))();
  }
  *(undefined4 *)(param_1 + 4) = 0;
  if (*(int **)(param_1 + 8) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 8) + 0xc))();
    if (*(int **)(param_1 + 8) != (int *)0x0) {
      (**(code **)(**(int **)(param_1 + 8) + 4))();
    }
    *(undefined4 *)(param_1 + 8) = 0;
  }
  return;
}

// ===== 0x404da0  Input::loadCursorSet  (3864 байт)  [high: src/app/App_input_commands.cpp:899 — 0x402890 → регистрация wait/doorup/arrow/usewith/nocombine через объект +8]
/* WARNING: Heritage AFTER dead removal. Example location: r0x73727567 : 0x00404fb7 */
/* WARNING: Restarted to delay deadcode elimination for space: ram */

void Input::loadCursorSet(int *param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  int *piVar3;
  int ****ppppiVar4;
  int **ppiVar5;
  wchar_t *****pppppwVar6;
  int *****pppppiVar7;
  int *****pppppiVar8;
  int *unaff_EBX;
  int *unaff_EBP;
  int *unaff_ESI;
  int *unaff_EDI;
  int ******ppppppiStack_124;
  wchar_t ******ppppppwStack_110;
  int ******ppppppiStack_fc;
  int ******ppppppiStack_e8;
  wchar_t ******ppppppwStack_d4;
  int ******ppppppiStack_c0;
  int ******ppppppiStack_ac;
  int *****pppppiStack_98;
  int ****ppppiStack_84;
  wchar_t *pwVar9;
  int ***pppiStack_70;
  wchar_t *pwVar10;
  int **ppiStack_5c;
  wchar_t *pwStack_58;
  int *piStack_54;
  int *piStack_50;
  int *piStack_3c;
  int *piStack_38;
  undefined1 *puStack_34;
  int local_30;
  undefined4 local_2c;
  undefined4 local_28;
  int *local_24;
  int *piStack_1c;
  undefined1 uStack_18;
  undefined4 *puStack_10;
  
  if ((int *)param_1[2] != (int *)0x0) {
    local_30 = 0;
    local_2c = 0;
    local_28 = 0;
    local_24 = (int *)CONCAT31(local_24._1_3_,1);
    piStack_50 = &local_30;
    piStack_54 = (int *)0x7d;
    pwStack_58 = L"wait";
    ppiStack_5c = (int **)0x404df3;
    (**(code **)(*(int *)param_1[2] + 0x24))();
    puStack_10 = (undefined4 *)0xffffffff;
    if (piStack_3c != (int *)0x0) {
      ppiStack_5c = (int **)0x404e07;
      (**(code **)(*piStack_3c + 4))();
    }
    ppiStack_5c = (int **)0x404e13;
    piVar1 = (int *)App::retainOptions();
    if (unaff_EBX != (int *)0x0) {
      ppiStack_5c = (int **)0x404e29;
      (**(code **)(*unaff_EBX + 4))();
    }
    if ((char)puStack_8 == '\0') {
      piStack_3c = (int *)0x0;
      piStack_38 = (undefined4 *)0x0;
      puStack_34 = (undefined1 *)0x0;
      local_30 = CONCAT31(local_30._1_3_,1);
      ppiStack_5c = &piStack_3c;
      puStack_10 = (undefined4 *)0x32;
      (**(code **)(*(int *)param_1[2] + 0x24))();
      piStack_1c = (int *)0xffffffff;
      if (unaff_ESI != (int *)0x0) {
        (**(code **)(*unaff_ESI + 4))();
      }
      piStack_3c = (int *)CONCAT31(piStack_3c._1_3_,1);
      piVar1 = (int *)0x8c;
      pppiStack_70 = (int ***)0x4e7d74;
      piStack_1c = (int *)0x33;
      (**(code **)(*(int *)param_1[2] + 0x24))();
      local_28 = 0xffffffff;
      if (piStack_54 != (int *)0x0) {
        (**(code **)(*piStack_54 + 4))();
      }
      piStack_54 = (int *)0x0;
      piStack_50 = (int *)0x0;
      ppppiVar4 = (int ****)0x8b;
      local_28 = 0x34;
      (**(code **)(*(int *)param_1[2] + 0x24))();
      puStack_34 = (undefined1 *)0xffffffff;
      (**(code **)(iRam00000093 + 4))();
      ppiStack_5c = (int **)0x0;
      pwStack_58 = (wchar_t *)0x0;
      piStack_54 = (int *)CONCAT31(piStack_54._1_3_,1);
      ppppiStack_84 = (int ****)((int)&iRam0000008d + 1);
      puStack_34 = (undefined1 *)0x35;
      (**(code **)(*(int *)param_1[2] + 0x24))();
      if (piVar1 != (int *)0x0) {
        (**(code **)(*piVar1 + 4))();
      }
      piVar1 = (int *)0x8a;
      pppppiStack_98 = (int *****)0x405ada;
      (**(code **)(*(int *)param_1[2] + 0x24))();
      if (ppppiVar4 != (int ****)0x0) {
        pppppiStack_98 = (int *****)0x405aeb;
        (*(code *)(*ppppiVar4)[1])();
      }
      pppiStack_70 = (int ***)0x0;
      pppppiStack_98 = (int *****)&stack0xffffff88;
      (**(code **)(*(int *)param_1[2] + 0x24))();
      pwStack_58 = (wchar_t *)0xffffffff;
      if (ppppiStack_84 != (int ****)0x0) {
        (*(code *)(*ppppiStack_84)[1])();
      }
      ppppiStack_84 = (int ****)0x0;
      piVar3 = (int *)0x73;
      ppppppiStack_ac = (int ******)0x4e8064;
      pwStack_58 = (wchar_t *)0x38;
      (**(code **)(*(int *)param_1[2] + 0x24))();
      if (piVar1 != (int *)0x0) {
        (**(code **)(*piVar1 + 4))();
      }
      ppppiStack_84 = (int ****)CONCAT31(ppppiStack_84._1_3_,1);
      pppppwVar6 = (wchar_t *****)0x78;
      (**(code **)(*(int *)param_1[2] + 0x24))();
      pppiStack_70 = (int ***)0xffffffff;
      (**(code **)(iRam0000008d + 4))();
      pppppiStack_98 = (int *****)0x0;
      ppppppiStack_c0 = (int ******)0x7c;
      pppiStack_70 = (int ***)0x3a;
      (**(code **)(*(int *)param_1[2] + 0x24))();
      if (piVar3 != (int *)0x0) {
        (**(code **)(*piVar3 + 4))();
      }
      ppppppwStack_d4 = (wchar_t ******)0x405c13;
      (**(code **)(*(int *)param_1[2] + 0x24))();
      if (pppppwVar6 != (wchar_t *****)0x0) {
        ppppppwStack_d4 = (wchar_t ******)0x405c24;
        (*(code *)(*pppppwVar6)[1])();
      }
      ppppppiStack_ac = (int ******)0x0;
      ppppppwStack_d4 = (wchar_t ******)&stack0xffffff4c;
      (**(code **)(*(int *)param_1[2] + 0x24))();
      if (ppppppiStack_c0 != (int ******)0x0) {
        (*(code *)(*ppppppiStack_c0)[1])();
      }
      ppppppiStack_ac = (int ******)0x0;
      ppppppiStack_e8 = (int ******)0x4e7c74;
      (**(code **)(*(int *)param_1[2] + 0x24))();
      param_1 = piStack_1c;
    }
    else {
      ppiStack_5c = (int **)&stack0xffffffb8;
      puStack_10 = (undefined4 *)0x1;
      puVar2 = (undefined4 *)FUN_00404d40(&piStack_3c);
      puStack_10 = (undefined4 *)CONCAT31(puStack_10._1_3_,2);
      puVar2 = (undefined4 *)(**(code **)(*(int *)*puVar2 + 0xc))();
      puStack_34 = &stack0xffffff98;
      uStack_18 = 3;
      pppiStack_70 = (int ***)0x404e7f;
      piVar1 = FUN_00416d40((undefined4 *)&stack0xffffffb4,(int *)*puVar2);
      uStack_18 = 4;
      if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar1)();
      }
      puStack_10 = (undefined4 *)*piVar1;
      uStack_18 = 3;
      if (unaff_EDI != (int *)0x0) {
        (**(code **)(*unaff_EDI + 4))();
      }
      uStack_18 = 2;
      if (unaff_ESI != (int *)0x0) {
        (**(code **)(*unaff_ESI + 4))();
      }
      uStack_18 = 1;
      if (unaff_EBP != (int *)0x0) {
        (**(code **)(*unaff_EBP + 4))();
      }
      puStack_34 = &stack0xffffff9c;
      piVar1 = (int *)FUN_00404a50(puStack_10);
      pwVar10 = L"hide";
      uStack_18 = 5;
      pppiStack_70 = (int ***)0x404f19;
      (**(code **)(*(int *)param_1[2] + 0x24))();
      local_24._0_1_ = 1;
      if (piStack_3c != (int *)0x0) {
        pppiStack_70 = (int ***)0x404f2b;
        (**(code **)(*piStack_3c + 4))();
      }
      pppiStack_70 = &ppiStack_5c;
      puVar2 = (undefined4 *)FUN_00404d40(&piStack_50);
      local_24 = (int *)CONCAT31(local_24._1_3_,6);
      puVar2 = (undefined4 *)(**(code **)(*(int *)*puVar2 + 0xc))();
      local_2c._0_1_ = 7;
      ppppiStack_84 = (int ****)0x404f6b;
      piVar3 = FUN_00416d40(&ppiStack_5c,(int *)*puVar2);
      local_2c = CONCAT31(local_2c._1_3_,8);
      if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar3)();
      }
      if (local_24 != (int *)0x0) {
        (**(code **)(*local_24 + 4))();
      }
      local_24 = (int *)*piVar3;
      local_2c._0_1_ = 7;
      if (ppiStack_5c != (int **)0x0) {
        (*(code *)(*ppiStack_5c)[1])();
      }
      ppiStack_5c = (int **)0x0;
      local_2c._0_1_ = 6;
      (*pcRam73727567)();
      local_2c._0_1_ = 1;
      if (pwStack_58 != (wchar_t *)0x0) {
        (**(code **)(*(int *)pwStack_58 + 4))();
      }
      pwStack_58 = (wchar_t *)0x3;
      piStack_54 = (int *)0x4;
      ppppiVar4 = (int ****)FUN_00404a50(local_24);
      pwVar9 = L"camera";
      local_2c = CONCAT31(local_2c._1_3_,9);
      ppppiStack_84 = (int ****)0x405012;
      (**(code **)(*(int *)param_1[2] + 0x24))();
      piStack_38._0_1_ = 1;
      if (piStack_50 != (int *)0x0) {
        ppppiStack_84 = (int ****)0x405024;
        (**(code **)(*piStack_50 + 4))();
      }
      ppppiStack_84 = &pppiStack_70;
      puVar2 = (undefined4 *)FUN_00404d40(&stack0xffffff9c);
      piStack_38 = (int *)CONCAT31(piStack_38._1_3_,10);
      puVar2 = (undefined4 *)(**(code **)(*(int *)*puVar2 + 0xc))();
      ppiStack_5c = (int **)&stack0xffffff70;
      pppppiStack_98 = (int *****)0x405064;
      piVar3 = FUN_00416d40(&pppiStack_70,(int *)*puVar2);
      if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar3)();
      }
      if (piStack_38 != (int *)0x0) {
        (**(code **)(*piStack_38 + 4))();
      }
      piStack_38 = (int *)*piVar3;
      if (pppiStack_70 != (int ***)0x0) {
        (*(code *)(*pppiStack_70)[1])();
      }
      pppiStack_70 = (int ***)0x0;
      (*pcRam73727567)();
      if (pwVar10 != (wchar_t *)0x0) {
        (**(code **)(*(int *)pwVar10 + 4))();
      }
      ppiStack_5c = (int **)&stack0xffffff74;
      piVar3 = (int *)FUN_00404a50(piStack_38);
      pwVar10 = L"doorup";
      pppppiStack_98 = (int *****)0x405103;
      (**(code **)(*(int *)param_1[2] + 0x24))();
      if (piVar1 != (int *)0x0) {
        pppppiStack_98 = (int *****)0x405115;
        (**(code **)(*piVar1 + 4))();
      }
      pppppiStack_98 = &ppppiStack_84;
      puVar2 = (undefined4 *)FUN_00404d40(&stack0xffffff88);
      puVar2 = (undefined4 *)(**(code **)(*(int *)*puVar2 + 0xc))();
      pppiStack_70 = (int ***)&stack0xffffff5c;
      piStack_54._0_1_ = 0xf;
      ppppppiStack_ac = (int ******)0x405155;
      piVar1 = FUN_00416d40(&ppppiStack_84,(int *)*puVar2);
      piStack_54._0_1_ = 0x10;
      if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar1)();
      }
      (**(code **)(iRam0000000e + 4))();
      puVar2 = (undefined4 *)*piVar1;
      piStack_54._0_1_ = 0xf;
      if (ppppiStack_84 != (int ****)0x0) {
        (*(code *)(*ppppiStack_84)[1])();
      }
      ppppiStack_84 = (int ****)0x0;
      piStack_54._0_1_ = 0xe;
      (*pcRam73727567)();
      piStack_54._0_1_ = 1;
      if (pwVar9 != (wchar_t *)0x0) {
        (**(code **)(*(int *)pwVar9 + 4))();
      }
      pppiStack_70 = (int ***)&stack0xffffff60;
      ppiVar5 = (int **)FUN_00404a50(puVar2);
      pwVar9 = L"doorright";
      piStack_54 = (int *)CONCAT31(piStack_54._1_3_,0x11);
      ppppppiStack_ac = (int ******)0x4051f4;
      (**(code **)(*(int *)param_1[2] + 0x24))();
      if (ppppiVar4 != (int ****)0x0) {
        ppppppiStack_ac = (int ******)0x405206;
        (*(code *)(*ppppiVar4)[1])();
      }
      ppppppiStack_ac = &pppppiStack_98;
      puVar2 = (undefined4 *)FUN_00404d40(&stack0xffffff74);
      puVar2 = (undefined4 *)(**(code **)(*(int *)*puVar2 + 0xc))();
      ppppiStack_84 = (int ****)&stack0xffffff48;
      ppppppiStack_c0 = (int ******)0x405246;
      piVar1 = FUN_00416d40(&pppppiStack_98,(int *)*puVar2);
      if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar1)();
      }
      (**(code **)(iRam00000012 + 4))();
      puVar2 = (undefined4 *)*piVar1;
      if (pppppiStack_98 != (int *****)0x0) {
        (*(code *)(*pppppiStack_98)[1])();
      }
      pppppiStack_98 = (int *****)0x0;
      (*pcRam73727567)();
      if (pwVar10 != (wchar_t *)0x0) {
        (**(code **)(*(int *)pwVar10 + 4))();
      }
      ppppiStack_84 = (int ****)&stack0xffffff4c;
      pppppwVar6 = (wchar_t *****)FUN_00404a50(puVar2);
      pwVar10 = L"doordown";
      ppppppiStack_c0 = (int ******)0x4052e5;
      (**(code **)(*(int *)param_1[2] + 0x24))();
      if (piVar3 != (int *)0x0) {
        ppppppiStack_c0 = (int ******)0x4052f7;
        (**(code **)(*piVar3 + 4))();
      }
      ppppppiStack_c0 = (int ******)&ppppppiStack_ac;
      puVar2 = (undefined4 *)FUN_00404d40(&stack0xffffff60);
      puVar2 = (undefined4 *)(**(code **)(*(int *)*puVar2 + 0xc))();
      pppppiStack_98 = (int *****)&stack0xffffff34;
      ppppppwStack_d4 = (wchar_t ******)0x405337;
      piVar1 = FUN_00416d40(&ppppppiStack_ac,(int *)*puVar2);
      if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar1)();
      }
      (**(code **)(iRam00000016 + 4))();
      puVar2 = (undefined4 *)*piVar1;
      if (ppppppiStack_ac != (int ******)0x0) {
        (*(code *)(*ppppppiStack_ac)[1])();
      }
      ppppppiStack_ac = (int ******)0x0;
      (*pcRam73727567)();
      if (pwVar9 != (wchar_t *)0x0) {
        (**(code **)(*(int *)pwVar9 + 4))();
      }
      pppppiStack_98 = (int *****)&stack0xffffff38;
      ppppiVar4 = (int ****)FUN_00404a50(puVar2);
      pwVar9 = L"doorleft";
      ppppppwStack_d4 = (wchar_t ******)0x4053d6;
      (**(code **)(*(int *)param_1[2] + 0x24))();
      if (ppiVar5 != (int **)0x0) {
        ppppppwStack_d4 = (wchar_t ******)0x4053e8;
        (*(code *)(*ppiVar5)[1])();
      }
      ppppppwStack_d4 = (wchar_t ******)&ppppppiStack_c0;
      puVar2 = (undefined4 *)FUN_00404d40(&stack0xffffff4c);
      puVar2 = (undefined4 *)(**(code **)(*(int *)*puVar2 + 0xc))();
      ppppppiStack_ac = (int ******)&stack0xffffff20;
      ppppppiStack_e8 = (int ******)0x405428;
      piVar1 = FUN_00416d40(&ppppppiStack_c0,(int *)*puVar2);
      if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar1)();
      }
      (**(code **)(iRam0000001a + 4))();
      puVar2 = (undefined4 *)*piVar1;
      if ((int *******)ppppppiStack_c0 != (int *******)0x0) {
        (*(code *)(*ppppppiStack_c0)[1])();
      }
      ppppppiStack_c0 = (int ******)0x0;
      (*pcRam73727567)();
      if (pwVar10 != (wchar_t *)0x0) {
        (**(code **)(*(int *)pwVar10 + 4))();
      }
      ppppppiStack_ac = (int ******)&stack0xffffff24;
      pppppiVar7 = (int *****)FUN_00404a50(puVar2);
      pwVar10 = L"arrow";
      ppppppiStack_e8 = (int ******)0x4054c9;
      (**(code **)(*(int *)param_1[2] + 0x24))();
      if (pppppwVar6 != (wchar_t *****)0x0) {
        ppppppiStack_e8 = (int ******)0x4054db;
        (*(code *)(*pppppwVar6)[1])();
      }
      ppppppiStack_e8 = (int ******)&ppppppwStack_d4;
      puVar2 = (undefined4 *)FUN_00404d40(&stack0xffffff38);
      puVar2 = (undefined4 *)(**(code **)(*(int *)*puVar2 + 0xc))();
      ppppppiStack_c0 = (int ******)&stack0xffffff0c;
      ppppppiStack_fc = (int ******)0x40551b;
      piVar1 = FUN_00416d40(&ppppppwStack_d4,(int *)*puVar2);
      if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar1)();
      }
      (**(code **)(iRam0000001e + 4))();
      puVar2 = (undefined4 *)*piVar1;
      if ((int *******)ppppppwStack_d4 != (int *******)0x0) {
        (*(code *)(*ppppppwStack_d4)[1])();
      }
      ppppppwStack_d4 = (wchar_t ******)0x0;
      (*pcRam73727567)();
      if (pwVar9 != (wchar_t *)0x0) {
        (**(code **)(*(int *)pwVar9 + 4))();
      }
      ppppppiStack_c0 = (int ******)&stack0xffffff10;
      pppppiVar8 = (int *****)FUN_00404a50(puVar2);
      piVar1 = (int *)&DAT_4e8108;
      ppppppiStack_fc = (int ******)0x4055bc;
      (**(code **)(*(int *)param_1[2] + 0x24))();
      if (ppppiVar4 != (int ****)0x0) {
        ppppppiStack_fc = (int ******)0x4055ce;
        (*(code *)(*ppppiVar4)[1])();
      }
      ppppppiStack_fc = (int ******)&ppppppiStack_e8;
      puVar2 = (undefined4 *)FUN_00404d40(&stack0xffffff24);
      puVar2 = (undefined4 *)(**(code **)(*(int *)*puVar2 + 0xc))();
      ppppppwStack_d4 = (wchar_t ******)&stack0xfffffef8;
      ppppppwStack_110 = (wchar_t ******)0x40560e;
      piVar3 = FUN_00416d40(&ppppppiStack_e8,(int *)*puVar2);
      if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar3)();
      }
      (**(code **)(iRam00000022 + 4))();
      puVar2 = (undefined4 *)*piVar3;
      if ((wchar_t *******)ppppppiStack_e8 != (wchar_t *******)0x0) {
        (*(code *)(*ppppppiStack_e8)[1])();
      }
      ppppppiStack_e8 = (int ******)0x0;
      (*pcRam73727567)();
      if (pwVar10 != (wchar_t *)0x0) {
        (**(code **)(*(int *)pwVar10 + 4))();
      }
      ppppppwStack_d4 = (wchar_t ******)&stack0xfffffefc;
      pppppwVar6 = (wchar_t *****)FUN_00404a50(puVar2);
      pwVar10 = L"usewith";
      ppppppwStack_110 = (wchar_t ******)0x4056af;
      (**(code **)(*(int *)param_1[2] + 0x24))();
      if (pppppiVar7 != (int *****)0x0) {
        ppppppwStack_110 = (wchar_t ******)0x4056c1;
        (*(code *)(*pppppiVar7)[1])();
      }
      ppppppwStack_110 = (wchar_t ******)&ppppppiStack_fc;
      puVar2 = (undefined4 *)FUN_00404d40(&stack0xffffff10);
      puVar2 = (undefined4 *)(**(code **)(*(int *)*puVar2 + 0xc))();
      ppppppiStack_e8 = (int ******)&stack0xfffffee4;
      ppppppiStack_124 = (int ******)0x405701;
      piVar3 = FUN_00416d40(&ppppppiStack_fc,(int *)*puVar2);
      if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar3)();
      }
      (**(code **)(iRam00000026 + 4))();
      puVar2 = (undefined4 *)*piVar3;
      if ((int *******)ppppppiStack_fc != (int *******)0x0) {
        (*(code *)(*ppppppiStack_fc)[1])();
      }
      ppppppiStack_fc = (int ******)0x0;
      (*pcRam73727567)();
      if (piVar1 != (int *)0x0) {
        (**(code **)(*piVar1 + 4))();
      }
      ppppppiStack_e8 = (int ******)&stack0xfffffee8;
      FUN_00404a50(puVar2);
      pwVar9 = L"move";
      ppppppiStack_124 = (int ******)0x4057a2;
      (**(code **)(*(int *)param_1[2] + 0x24))();
      if (pppppiVar8 != (int *****)0x0) {
        ppppppiStack_124 = (int ******)0x4057b4;
        (*(code *)(*pppppiVar8)[1])();
      }
      ppppppiStack_124 = (int ******)&ppppppwStack_110;
      puVar2 = (undefined4 *)FUN_00404d40(&stack0xfffffefc);
      puVar2 = (undefined4 *)(**(code **)(*(int *)*puVar2 + 0xc))();
      ppppppiStack_fc = (int ******)&stack0xfffffed0;
      piVar1 = FUN_00416d40(&ppppppwStack_110,(int *)*puVar2);
      if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar1)();
      }
      (**(code **)(iRam0000002a + 4))();
      puVar2 = (undefined4 *)*piVar1;
      if ((int *******)ppppppwStack_110 != (int *******)0x0) {
        (*(code *)(*ppppppwStack_110)[1])();
      }
      ppppppwStack_110 = (wchar_t ******)0x0;
      (*pcRam73727567)();
      if (pwVar10 != (wchar_t *)0x0) {
        (**(code **)(*(int *)pwVar10 + 4))();
      }
      ppppppiStack_fc = (int ******)&stack0xfffffed4;
      FUN_00404a50(puVar2);
      (**(code **)(*(int *)param_1[2] + 0x24))();
      if (pppppwVar6 != (wchar_t *****)0x0) {
        (*(code *)(*pppppwVar6)[1])();
      }
      puVar2 = (undefined4 *)FUN_00404d40(&stack0xfffffee8);
      puVar2 = (undefined4 *)(**(code **)(*(int *)*puVar2 + 0xc))();
      ppppppwStack_110 = (wchar_t ******)&stack0xfffffebc;
      piVar1 = FUN_00416d40(&ppppppiStack_124,(int *)*puVar2);
      if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar1)();
      }
      (**(code **)(iRam0000002e + 4))();
      puVar2 = (undefined4 *)*piVar1;
      if ((wchar_t *******)ppppppiStack_124 != (wchar_t *******)0x0) {
        (*(code *)(*ppppppiStack_124)[1])();
      }
      ppppppiStack_124 = (int ******)0x0;
      (*pcRam73727567)();
      if (pwVar9 != (wchar_t *)0x0) {
        (**(code **)(*(int *)pwVar9 + 4))();
      }
      ppppppwStack_110 = (wchar_t ******)&stack0xfffffec0;
      FUN_00404a50(puVar2);
      (**(code **)(*(int *)param_1[2] + 0x24))(L"nocombine");
      if (piStack_1c != (int *)0x0) {
        piStack_50 = (int *)0x405995;
        (**(code **)(*piStack_1c + 4))();
      }
    }
    if (param_1 != (int *)0x0) {
      piStack_50 = (int *)0x405ca3;
      (**(code **)(*param_1 + 4))();
    }
  }
  return;
}

// ===== 0x405cc0  Input::unloadCursorSet  (64 байт)  [medium: src/app/App_input_commands.cpp:1420 — Перед перезагрузкой в 0x402890 выбирает wait и передаёт управление 0x405d09]
void Input::unloadCursorSet(int param_1)

{
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_00495420;
  pvStack_10 = ExceptionList;
  if (*(int **)(param_1 + 8) != (int *)0x0) {
    local_8 = 0;
    (**(code **)(**(int **)(param_1 + 8) + 0x1c))(L"wait");
    Input::releaseNamedCursorsPart();
    return;
  }
  return;
}

// ===== 0x405d00  FUN_00405d00  (6 байт)
undefined * Catch_00405d00(void)

{
  return &DAT_405d06;
}

// ===== 0x405d09  Input::releaseNamedCursorsPart  (195 байт)  [medium: src/app/App_input_commands.cpp:1446 — Продолжение 0x405cc0: слот +0x2c для списка имён из 0x404da0; сохранён внешний EBP]
void Input::releaseNamedCursorsPart(void)

{
  int iVar1;
  int unaff_EBP;
  int unaff_ESI;
  
  iVar1 = **(int **)(unaff_ESI + 8);
  *(undefined4 *)(unaff_EBP + -4) = 0xffffffff;
  (**(code **)(iVar1 + 0x2c))(L"wait");
  (**(code **)(**(int **)(unaff_ESI + 8) + 0x2c))(L"arrow");
  (**(code **)(**(int **)(unaff_ESI + 8) + 0x2c))(&DAT_4e8108);
  (**(code **)(**(int **)(unaff_ESI + 8) + 0x2c))(L"usewith");
  (**(code **)(**(int **)(unaff_ESI + 8) + 0x2c))(L"move");
  (**(code **)(**(int **)(unaff_ESI + 8) + 0x2c))(L"look");
  (**(code **)(**(int **)(unaff_ESI + 8) + 0x2c))(L"nocombine");
  (**(code **)(**(int **)(unaff_ESI + 8) + 0x2c))(L"doorup");
  (**(code **)(**(int **)(unaff_ESI + 8) + 0x2c))(L"doorright");
  (**(code **)(**(int **)(unaff_ESI + 8) + 0x2c))(L"doordown");
  (**(code **)(**(int **)(unaff_ESI + 8) + 0x2c))(L"doorleft");
  (**(code **)(**(int **)(unaff_ESI + 8) + 0x2c))(L"camera");
  (**(code **)(**(int **)(unaff_ESI + 8) + 0x2c))(L"hide");
  return;
}

// Ручное чтение x86: INPUT_ROUTING_B84.md. Ниже псевдокод, не ABI заголовок.
// V(obj, byteOffset, ...) = __thiscall через слот vtable; временный out для
// Point/Ref вынесен в возвращаемое значение. Ref<T> занимает 4 байта, копия
// удерживает (+0), замена/конец области освобождает (+4). Name = Ref<Wide>.
// Неизвестные участки структур намеренно не типизированы.
struct Point84 { int32_t x, y; };
struct Mouse84 {                           // 0x412ad0, 0x14 байт
  uint32_t kind;                           // +00, здесь не участвует в кликах
  uint16_t down, changed;                  // +04/+06, биты L=1 R=2 M=4
  int32_t x, y;                            // +08/+0c, из 0x412dbe (zero extend)
  int32_t signedHighWord;                  // +10, sign extend HIWORD(wParam)
};
struct Region84 {
  void *vptr;
  int32_t x, y, width, height;             // +04..+10 GFX 0x100258b0
  Name room;                               // +14
  Point84 hotspot;                         // +18, координаты внутри комнаты
  uint8_t wall;                            // +20; конец структуры не установлен
};
struct PointerContext84 {                  // 0x1c байт, два экземпляра в 0x407dc0
  Name target, room;                       // +00/+04, обе ссылки освобождает 0x4081b0
  Point84 worldPoint;                      // +08, после GFX[20]
  Point84 hotspot;                         // +10, только при floor
  uint8_t object, floor, roomGoto, illegal; // +18..+1b; четыре байта, не enum
};
struct Input84 {                           // вариант с vtable 0x4e79c0, размер 0x60
  void *vptr, *app, *gui, *unknown0c;       // +00/+04/+08/+0c
  void *queue10, *logicQueue;              // +10/+14, обе создаются createMsgList
  uint8_t unknown18[0x0c];
  void *gfx;                               // +24
  uint8_t unknown28[8];
  void *world, *hud;                       // +30/+34
  int32_t mouseX, mouseY;                  // +38/+3c
  uint8_t guiRoute;                        // +40
  uint8_t unknown41[0x10];
  uint8_t waitGate, unknown52, inactive;   // +51/+52/+53
  uint8_t unknown54[4];
  uint32_t lastLeftUp;                     // +58; zeroed at 0x4062d2, not proven for 0x4063d0
  uint32_t unknown5c;
};

// Контроль размеров по конструкторам 0x409760/0x4097a0/0x4097e0/0x409820.
// Смещения полей подтверждаются отдельно посетителями GameLogicLog и самими записями.
// Последние 4 байта оставлены непрозрачными, как и выравнивание.
struct CombineMsg {                       // 0x20, vptr 0x4e7a14
  void *vptr;
  Name object, object2, text;
  Point84 offset;
  uint8_t sneaking, unknown19[7];
};
struct UseObjectMsg {                     // 0x14, vptr 0x4e77e4
  void *vptr;
  Name name, text;
  uint8_t sneaking, unknown0d[7];
};
struct GoToPosMsg {                       // 0x1c, vptr 0x4e79fc
  void *vptr;
  Name room, text;
  Point84 position;
  uint8_t sneaking, door, unknown16[6];
};
struct Msg4e7a08 {                        // 0x14; наблюдаемая ветка sfx/illegal.wav
  void *vptr;
  Name name;
  uint32_t field08, field0c, unknown10;
};

// ===== 0x405dd0  FUN_00405dd0  (65 байт)
void __thiscall FUN_00405dd0(UseObjectMsg *m /* ECX */, void *sink)
{
  V(sink, 0x7c, m);  // vtable 0x4e77e4 + 8, ret 4; результат в этом месте не используется
}

// ===== 0x405e20  FUN_00405e20  (65 байт)
void __thiscall FUN_00405e20(GoToPosMsg *m /* ECX */, void *sink)
{
  V(sink, 0x78, m);  // vtable 0x4e79fc + 8, ret 4; результат в этом месте не используется
}

// ===== 0x405e70  FUN_00405e70  (68 байт)
void __thiscall FUN_00405e70(CombineMsg *m /* ECX */, void *sink)
{
  V(sink, 0x108, m);  // vtable 0x4e7a14 + 8, ret 4; результат в этом месте не используется
}

// ===== 0x405ec0  FUN_00405ec0  (68 байт)
void FUN_00405ec0(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x80))();
  return;
}

// ===== 0x405f10  FUN_00405f10  (68 байт)
void FUN_00405f10(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0xc4))();
  return;
}

// ===== 0x405f60  FUN_00405f60  (68 байт)
void FUN_00405f60(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0xb0))();
  return;
}

// ===== 0x405fb0  FUN_00405fb0  (68 байт)
void __thiscall FUN_00405fb0(Msg4e7a08 *m /* ECX */, void *sink)
{
  V(sink, 0xa8, m);  // vtable 0x4e7a08 + 8, ret 4; результат в этом месте не используется
}

// ===== 0x406000  FUN_00406000  (68 байт)
void FUN_00406000(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x90))();
  return;
}

// ===== 0x406050  FUN_00406050  (65 байт)
void FUN_00406050(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 100))();
  return;
}

// ===== 0x4060a0  FUN_004060a0  (26 байт)
void FUN_004060a0(void)

{
  undefined4 *puVar1;
  int in_EAX;
  int *unaff_ESI;
  
  puVar1 = *(undefined4 **)(in_EAX + 0x28);
  *unaff_ESI = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)(0);
  }
  return;
}

// ===== 0x4060c0  FUN_004060c0  (26 байт)
void FUN_004060c0(void)

{
  undefined4 *puVar1;
  int in_EAX;
  int *unaff_ESI;
  
  puVar1 = *(undefined4 **)(in_EAX + 0x18);
  *unaff_ESI = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)(0);
  }
  return;
}

// ===== 0x4060e0  FUN_004060e0  (717 байт)
/* WARNING: Heritage AFTER dead removal. Example location: s0xffffffdc : 0x00406189 */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

int * FUN_004060e0(int *param_1,undefined4 *param_2,undefined4 *param_3)

{
  int *piVar1;
  uint uVar2;
  int in_stack_ffffffdc;
  
  FUN_00404bc0(param_1,param_2);
  *param_1 = (int)&PTR_LAB_004e799c;
  param_1[3] = 0;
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
  param_1[0x13] = 0;
  local_4._0_1_ = 0xe;
  piVar1 = (int *)createMsgList();
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if ((int *)param_1[4] != (int *)0x0) {
    (**(code **)(*(int *)param_1[4] + 4))();
  }
  param_1[4] = *piVar1;
  local_4._0_1_ = 0xe;
  if (&stack0x00000000 != &DAT_000024) {
    (**(code **)(in_stack_ffffffdc + 4))();
  }
  piVar1 = (int *)createMsgList();
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if ((int *)param_1[5] != (int *)0x0) {
    (**(code **)(*(int *)param_1[5] + 4))();
  }
  param_1[5] = *piVar1;
  local_4._0_1_ = 0xe;
  if (&stack0x00000000 != &DAT_000024) {
    (**(code **)(in_stack_ffffffdc + 4))();
  }
  piVar1 = (int *)createMsgList();
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if ((int *)param_1[6] != (int *)0x0) {
    (**(code **)(*(int *)param_1[6] + 4))();
  }
  param_1[6] = *piVar1;
  local_4._0_1_ = 0xe;
  if (&stack0x00000000 != &DAT_000024) {
    (**(code **)(in_stack_ffffffdc + 4))();
  }
  piVar1 = (int *)createMsgList();
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if ((int *)param_1[7] != (int *)0x0) {
    (**(code **)(*(int *)param_1[7] + 4))();
  }
  param_1[7] = *piVar1;
  local_4._0_1_ = 0xe;
  if (&stack0x00000000 != &DAT_000024) {
    (**(code **)(in_stack_ffffffdc + 4))();
  }
  piVar1 = (int *)createMsgList();
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if ((int *)param_1[8] != (int *)0x0) {
    (**(code **)(*(int *)param_1[8] + 4))();
  }
  param_1[8] = *piVar1;
  local_4._0_1_ = 0xe;
  if (&stack0x00000000 != &DAT_000024) {
    (**(code **)(in_stack_ffffffdc + 4))();
  }
  *(undefined1 *)(param_1 + 0x15) = 0;
  piVar1 = (int *)FUN_00401130();
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if ((int *)param_1[3] != (int *)0x0) {
    (**(code **)(*(int *)param_1[3] + 4))();
  }
  param_1[3] = *piVar1;
  local_4._0_1_ = 0xe;
  if (&stack0x00000000 != &DAT_000024) {
    (**(code **)(in_stack_ffffffdc + 4))();
  }
  param_1[0x16] = 0;
  param_1[0xf] = 0;
  param_1[0xe] = 0;
  *(undefined1 *)(param_1 + 0x10) = 0;
  piVar1 = (int *)FUN_004060a0();
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if ((int *)param_1[0xb] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0xb] + 4))();
  }
  param_1[0xb] = *piVar1;
  local_4._0_1_ = 0xe;
  if (&stack0x00000000 != &DAT_000024) {
    (**(code **)(in_stack_ffffffdc + 4))();
  }
  piVar1 = (int *)App::retainSfxEngine();
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if ((int *)param_1[10] != (int *)0x0) {
    (**(code **)(*(int *)param_1[10] + 4))();
  }
  param_1[10] = *piVar1;
  if (&stack0x00000000 != &DAT_000024) {
    (**(code **)(in_stack_ffffffdc + 4))();
  }
  *(undefined1 *)((int)param_1 + 0x51) = 0;
  *(undefined1 *)((int)param_1 + 0x52) = 0;
  param_1[0x11] = 0;
  if (param_3 != (undefined4 *)0x0) {
    (**(code **)*param_3)();
  }
  if ((int *)param_1[0x13] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0x13] + 4))();
  }
  param_1[0x13] = (int)param_3;
  FUN_00406970((int)param_1);
  uVar2 = FUN_0040eef0((int)param_2,2);
  App::bindMusicTracks(uVar2);
  return param_1;
}

// ===== 0x4063b0  FUN_004063b0  (30 байт)
undefined4 * __thiscall FUN_004063b0(void *this,byte param_1)

{
  FUN_004066c0(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x4063d0  FUN_004063d0  (750 байт)
/* WARNING: Heritage AFTER dead removal. Example location: s0xffffffdc : 0x00406475 */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

int * FUN_004063d0(int *param_1,int *param_2,int param_3)

{
  int *piVar1;
  uint uVar2;
  int in_stack_ffffffdc;
  
  FUN_00404bc0(param_1,param_2);
  *param_1 = (int)&PTR_LAB_004e799c;
  param_1[3] = 0;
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
  param_1[0x13] = 0;
  local_4._0_1_ = 0xd;
  piVar1 = (int *)createMsgList();
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if ((int *)param_1[4] != (int *)0x0) {
    (**(code **)(*(int *)param_1[4] + 4))();
  }
  param_1[4] = *piVar1;
  local_4._0_1_ = 0xd;
  if (&stack0x00000000 != &DAT_000024) {
    (**(code **)(in_stack_ffffffdc + 4))();
  }
  piVar1 = (int *)createMsgList();
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if ((int *)param_1[5] != (int *)0x0) {
    (**(code **)(*(int *)param_1[5] + 4))();
  }
  param_1[5] = *piVar1;
  local_4._0_1_ = 0xd;
  if (&stack0x00000000 != &DAT_000024) {
    (**(code **)(in_stack_ffffffdc + 4))();
  }
  piVar1 = (int *)createMsgList();
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if ((int *)param_1[6] != (int *)0x0) {
    (**(code **)(*(int *)param_1[6] + 4))();
  }
  param_1[6] = *piVar1;
  local_4._0_1_ = 0xd;
  if (&stack0x00000000 != &DAT_000024) {
    (**(code **)(in_stack_ffffffdc + 4))();
  }
  piVar1 = (int *)createMsgList();
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if ((int *)param_1[7] != (int *)0x0) {
    (**(code **)(*(int *)param_1[7] + 4))();
  }
  param_1[7] = *piVar1;
  local_4._0_1_ = 0xd;
  if (&stack0x00000000 != &DAT_000024) {
    (**(code **)(in_stack_ffffffdc + 4))();
  }
  piVar1 = (int *)createMsgList();
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if ((int *)param_1[8] != (int *)0x0) {
    (**(code **)(*(int *)param_1[8] + 4))();
  }
  param_1[8] = *piVar1;
  local_4._0_1_ = 0xd;
  if (&stack0x00000000 != &DAT_000024) {
    (**(code **)(in_stack_ffffffdc + 4))();
  }
  *(undefined1 *)(param_1 + 0x15) = 0;
  piVar1 = (int *)FUN_00401130();
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if ((int *)param_1[3] != (int *)0x0) {
    (**(code **)(*(int *)param_1[3] + 4))();
  }
  param_1[3] = *piVar1;
  local_4._0_1_ = 0xd;
  if (&stack0x00000000 != &DAT_000024) {
    (**(code **)(in_stack_ffffffdc + 4))();
  }
  param_1[0xf] = 0;
  param_1[0xe] = 0;
  *(undefined1 *)(param_1 + 0x10) = 0;
  piVar1 = (int *)FUN_004060a0();
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if ((int *)param_1[0xb] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0xb] + 4))();
  }
  param_1[0xb] = *piVar1;
  local_4._0_1_ = 0xd;
  if (&stack0x00000000 != &DAT_000024) {
    (**(code **)(in_stack_ffffffdc + 4))();
  }
  piVar1 = (int *)App::retainSfxEngine();
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if ((int *)param_1[10] != (int *)0x0) {
    (**(code **)(*(int *)param_1[10] + 4))();
  }
  param_1[10] = *piVar1;
  if (&stack0x00000000 != &DAT_000024) {
    (**(code **)(in_stack_ffffffdc + 4))();
  }
  *(undefined1 *)((int)param_1 + 0x51) = 0;
  *(undefined1 *)((int)param_1 + 0x52) = 0;
  param_1[0x11] = param_3;
  FUN_00406970((int)param_1);
  piVar1 = (int *)(**(code **)(*(int *)param_1[0xc] + 0x1c))();
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if ((int *)param_1[0x13] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0x13] + 4))();
  }
  param_1[0x13] = *piVar1;
  if (param_2 != (int *)0x0) {
    (**(code **)(*param_2 + 4))();
  }
  uVar2 = FUN_0040eef0((int)param_2,2);
  App::bindMusicTracks(uVar2);
  return param_1;
}

// ===== 0x4066c0  FUN_004066c0  (312 байт)
void __fastcall FUN_004066c0(undefined4 *param_1)

{
  
  *param_1 = &PTR_LAB_004e799c;
  if ((int *)param_1[0x13] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0x13] + 4))();
  }
  param_1[0x13] = 0;
  local_4._0_1_ = 10;
  if ((int *)param_1[0xd] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0xd] + 4))();
  }
  param_1[0xd] = 0;
  local_4._0_1_ = 9;
  if ((int *)param_1[0xc] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0xc] + 4))();
  }
  param_1[0xc] = 0;
  local_4._0_1_ = 8;
  if ((int *)param_1[0xb] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0xb] + 4))();
  }
  param_1[0xb] = 0;
  local_4._0_1_ = 7;
  if ((int *)param_1[10] != (int *)0x0) {
    (**(code **)(*(int *)param_1[10] + 4))();
  }
  param_1[10] = 0;
  local_4._0_1_ = 6;
  if ((int *)param_1[9] != (int *)0x0) {
    (**(code **)(*(int *)param_1[9] + 4))();
  }
  param_1[9] = 0;
  local_4._0_1_ = 5;
  if ((int *)param_1[8] != (int *)0x0) {
    (**(code **)(*(int *)param_1[8] + 4))();
  }
  param_1[8] = 0;
  local_4._0_1_ = 4;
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

// ===== 0x406800  FUN_00406800  (5 байт)
void FUN_00406800(void)

{
  int in_EAX;
  
  *(undefined1 *)(in_EAX + 0x54) = 1;
  return;
}

// ===== 0x406810  FUN_00406810  (235 байт)
void FUN_00406810(void)

{
  int *piVar1;
  undefined4 extraout_ECX;
  int unaff_EDI;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  (**(code **)(**(int **)(unaff_EDI + 8) + 0x1c))();
  FUN_0040f1a0(extraout_ECX,0);
  FUN_00406970(unaff_EDI);
  (**(code **)(**(int **)(unaff_EDI + 0x1c) + 0x18))();
  piVar1 = operator_new(0xc);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    *piVar1 = (int)&PTR_FUN_004e79e4;
    piVar1[2] = 0;
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  *(undefined1 *)(piVar1 + 1) = 0;
  (**(code **)(**(int **)(unaff_EDI + 0x10) + 8))();
  (**(code **)(**(int **)(unaff_EDI + 0x20) + 0x18))();
  *(undefined1 *)(unaff_EDI + 0x51) = 1;
  (**(code **)(*piVar1 + 4))();
  return;
}

// ===== 0x406900  FUN_00406900  (48 байт)
void __fastcall FUN_00406900(int param_1)

{
  FUN_00404d60(param_1);
  if (*(int **)(param_1 + 0x34) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x34) + 4))();
  }
  *(undefined4 *)(param_1 + 0x34) = 0;
  if (*(int **)(param_1 + 0x28) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x28) + 4))();
  }
  *(undefined4 *)(param_1 + 0x28) = 0;
  return;
}

// ===== 0x406940  FUN_00406940  (4 байт)
void FUN_00406940(Input84 *s /* EAX */, uint8_t inactive /* CL */)
{
  s->inactive = inactive;
}

// ===== 0x406950  FUN_00406950  (32 байт)
uint32_t FUN_00406950(Input84 *s /* EAX */)
{
  // 0x407095, 0x408dea. Не является общей проверкой null для всего маршрута:
  // 0x407028 уже вызвал world[10] до входа сюда.
  if (s->inactive || !s->world) return 1;
  return (uint8_t)V(s->world, 0x3c) != 0;  // 0x4397f0: world+0x89
}

// ===== 0x406970  FUN_00406970  (1544 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Removing unreachable block (ram,0x00406d48) */
/* WARNING: Removing unreachable block (ram,0x00406f0a) */

void FUN_00406970(int param_1)

{
  char cVar1;
  undefined4 *puVar2;
  int *piVar3;
  char *pcVar4;
  undefined4 uVar5;
  int *piVar6;
  char *pcVar7;
  int *unaff_EBX;
  int *unaff_EBP;
  uint unaff_retaddr;
  undefined4 uStack_478;
  int *piStack_474;
  undefined1 *puStack_470;
  undefined4 uStack_464;
  undefined1 *puStack_460;
  int *piStack_44c;
  int *piStack_448;
  undefined1 auStack_444 [3];
  char cStack_441;
  int *piStack_440;
  int *piStack_43c;
  undefined1 *puStack_438;
  undefined1 *puStack_434;
  undefined1 *puStack_430;
  undefined1 *puStack_42c;
  int aiStack_428 [3];
  undefined4 uStack_41c;
  char cStack_419;
  char acStack_418 [12];
  char acStack_40c [500];
  CHAR aCStack_218 [516];
  void *pvStack_14;
  uint local_10;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  local_10 = DAT_512dfc ^ unaff_retaddr;
  *(undefined1 *)(param_1 + 0x53) = 0;
  if (*(int **)(param_1 + 0x30) != (int *)0x0) {
    puStack_460 = (undefined1 *)0x4069ba;
    (**(code **)(**(int **)(param_1 + 0x30) + 4))();
  }
  *(undefined4 *)(param_1 + 0x30) = 0;
  puStack_460 = (undefined1 *)0x4069c5;
  (**(code **)(**(int **)(param_1 + 8) + 0xc))();
  if (*(int **)(param_1 + 0x24) == (int *)0x0) {
    puStack_460 = auStack_444;
    uStack_464 = 0x4069dd;
    puVar2 = (undefined4 *)(**(code **)(**(int **)(param_1 + 8) + 0x44))();
    uStack_464 = *puVar2;
    puStack_438 = (undefined1 *)&uStack_464;
    (**(code **)(**(int **)(param_1 + 8) + 0x4c))();
    puStack_434 = (undefined1 *)&puStack_470;
    puStack_470 = *(undefined1 **)(param_1 + 0x28);
    piStack_474 = aiStack_428;
    pvStack_c._0_1_ = 4;
    aiStack_428[0] = 0;
    aiStack_428[1] = 0;
    aiStack_428[2] = 800;
    uStack_41c = 0x200;
    uStack_478 = 0x406a4b;
    puVar2 = (undefined4 *)FUN_00404d40(&piStack_448);
    uStack_478 = *puVar2;
    puStack_434 = &stack0xfffffb84;
    pvStack_c._0_1_ = 7;
    piVar3 = (int *)createGFXEngine(&piStack_440);
    if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar3)();
    }
    if (*(int **)(param_1 + 0x24) != (int *)0x0) {
      (**(code **)(**(int **)(param_1 + 0x24) + 4))();
    }
    *(int *)(param_1 + 0x24) = *piVar3;
    pvStack_c._0_1_ = 7;
    if (piStack_440 != (int *)0x0) {
      (**(code **)(*piStack_440 + 4))();
    }
    piStack_440 = (int *)0x0;
    pvStack_c._0_1_ = 6;
    if (piStack_448 != (int *)0x0) {
      (**(code **)(*piStack_448 + 4))();
    }
    piStack_448 = (int *)0x0;
    if (unaff_EBP != (int *)0x0) {
      (**(code **)(*unaff_EBP + 4))();
    }
    unaff_EBP = (int *)0x0;
    unaff_EBX = (int *)&stack0xfffffb94;
    if (piStack_44c != (int *)0x0) {
      (**(code **)(*piStack_44c + 4))();
      unaff_EBX = (int *)&stack0xfffffb94;
    }
  }
  else {
    puStack_460 = (undefined1 *)0x406b06;
    (**(code **)(**(int **)(param_1 + 0x24) + 0x38))();
  }
  piStack_440 = (int *)0x0;
  pvStack_c._0_1_ = 9;
  pvStack_c._1_3_ = 0;
  piVar3 = (int *)App::retainOptions();
  cStack_441 = *(char *)(*piVar3 + 0x2f);
  if (piStack_44c != (int *)0x0) {
    (**(code **)(*piStack_44c + 4))();
  }
  if (cStack_441 != '\0') {
    puVar2 = (undefined4 *)FUN_00404d40(&piStack_44c);
    pcVar4 = (char *)(**(code **)(*(int *)*puVar2 + 0x30))();
    pcVar7 = acStack_418;
    do {
      cVar1 = *pcVar4;
      pcVar4 = pcVar4 + 1;
      *pcVar7 = cVar1;
      pcVar7 = pcVar7 + 1;
    } while (cVar1 != '\0');
    pvStack_c._0_1_ = 9;
    if (piStack_44c != (int *)0x0) {
      (**(code **)(*piStack_44c + 4))();
    }
    pcVar7 = &cStack_419;
    do {
      pcVar4 = pcVar7;
      pcVar7 = pcVar4 + 1;
    } while (pcVar4[1] != '\0');
    builtin_strncpy(pcVar4 + 1,"GameLogicLog",0xd);
    puStack_470 = (undefined1 *)0x406bc8;
    uVar5 = Capture::findNumberedPath(2,aCStack_218,acStack_418,&DAT_4e7c3c);
    if ((char)uVar5 != '\0') {
      puStack_470 = (undefined1 *)0x406be1;
      piVar3 = FUN_00414270((int *)&piStack_44c);
      pvStack_c._0_1_ = 0xb;
      if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar3)();
      }
      piStack_440 = (int *)*piVar3;
      pvStack_c._0_1_ = 9;
      if (piStack_44c != (int *)0x0) {
        (**(code **)(*piStack_44c + 4))();
      }
    }
  }
  if (*(int *)(param_1 + 0x44) == 0) {
    App::retainOptions();
    puStack_438 = &stack0xfffffb98;
    puStack_430 = &stack0xfffffb94;
    pvStack_c._0_1_ = 0x1b;
    puStack_470 = (undefined1 *)0x406dec;
    puVar2 = (undefined4 *)App::retainUserData();
    puStack_470 = (undefined1 *)*puVar2;
    puStack_42c = (undefined1 *)&puStack_470;
    puStack_434 = (undefined1 *)&piStack_474;
    piStack_474 = *(int **)(param_1 + 0x4c);
    pvStack_c._0_1_ = 0x1e;
    uStack_478 = 0x406e16;
    puVar2 = (undefined4 *)FUN_00404d40(&stack0xfffffbac);
    uStack_478 = *puVar2;
    puStack_438 = (undefined1 *)&uStack_478;
    pvStack_c._0_1_ = 0x21;
    piVar3 = FUN_0043c160((int *)&stack0xfffffbb0);
    if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar3)();
    }
    if (*(int **)(param_1 + 0x30) != (int *)0x0) {
      (**(code **)(**(int **)(param_1 + 0x30) + 4))();
    }
    *(int *)(param_1 + 0x30) = *piVar3;
    pvStack_c._0_1_ = 0x21;
    if (unaff_EBX != (int *)0x0) {
      (**(code **)(*unaff_EBX + 4))();
    }
    pvStack_c._0_1_ = 0x20;
    if (unaff_EBP != (int *)0x0) {
      (**(code **)(*unaff_EBP + 4))();
    }
    pvStack_c._0_1_ = 0x19;
    if (piStack_448 != (int *)0x0) {
      (**(code **)(*piStack_448 + 4))();
    }
    piStack_448 = (int *)0x0;
    pvStack_c._0_1_ = 9;
    if (piStack_43c != (int *)0x0) {
      (**(code **)(*piStack_43c + 4))();
    }
  }
  else {
    piStack_44c = (int *)0x0;
    pvStack_c._0_1_ = 0xc;
    puVar2 = (undefined4 *)FUN_00404d40(&stack0xfffffbb0);
    puStack_470 = &stack0xfffffbac;
    pvStack_c._0_1_ = 0xd;
    piStack_474 = (int *)0x406c4c;
    piVar3 = (int *)(**(code **)(*(int *)*puVar2 + 0x28))();
    pvStack_c._0_1_ = 0xe;
    if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar3)();
    }
    piVar3 = (int *)*piVar3;
    pvStack_c._0_1_ = 0xd;
    piStack_44c = piVar3;
    if (unaff_EBP != (int *)0x0) {
      (**(code **)(*unaff_EBP + 4))();
    }
    pvStack_c._0_1_ = 0xc;
    if (unaff_EBX != (int *)0x0) {
      (**(code **)(*unaff_EBX + 4))();
    }
    App::retainOptions();
    puStack_434 = &stack0xfffffb98;
    puStack_42c = &stack0xfffffb94;
    pvStack_c._0_1_ = 0x11;
    puStack_470 = (undefined1 *)0x406ccc;
    puVar2 = (undefined4 *)App::retainUserData();
    puStack_470 = (undefined1 *)*puVar2;
    puStack_430 = (undefined1 *)&puStack_470;
    puStack_438 = (undefined1 *)&piStack_474;
    pvStack_c._0_1_ = 0x14;
    uStack_478 = 0x406cf3;
    piStack_474 = piVar3;
    puVar2 = (undefined4 *)FUN_00404d40(&piStack_448);
    uStack_478 = *puVar2;
    puStack_438 = (undefined1 *)&uStack_478;
    pvStack_c._0_1_ = 0x17;
    piVar6 = FUN_0043c1f0((int *)&stack0xfffffbac);
    if ((undefined4 *)*piVar6 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar6)();
    }
    if (*(int **)(param_1 + 0x30) != (int *)0x0) {
      (**(code **)(**(int **)(param_1 + 0x30) + 4))();
    }
    *(int *)(param_1 + 0x30) = *piVar6;
    pvStack_c._0_1_ = 0x16;
    if (piStack_448 != (int *)0x0) {
      (**(code **)(*piStack_448 + 4))();
    }
    piStack_448 = (int *)0x0;
    pvStack_c._0_1_ = 0xf;
    if (unaff_EBX != (int *)0x0) {
      (**(code **)(*unaff_EBX + 4))();
    }
    pvStack_c._0_1_ = 0xc;
    if (piStack_43c != (int *)0x0) {
      (**(code **)(*piStack_43c + 4))();
    }
    pvStack_c._0_1_ = 9;
    if (piVar3 != (int *)0x0) {
      (**(code **)(*piVar3 + 4))();
    }
  }
  puStack_438 = &stack0xfffffb98;
  puStack_470 = (undefined1 *)0x406ed2;
  piVar3 = (int *)createInGameGUI();
  if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar3)();
  }
  if (*(int **)(param_1 + 0x34) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x34) + 4))();
  }
  *(int *)(param_1 + 0x34) = *piVar3;
  *(undefined4 *)(param_1 + 0x48) = 0;
  (**(code **)(**(int **)(param_1 + 0x10) + 0x1c))();
  (**(code **)(**(int **)(param_1 + 0x14) + 0x1c))();
  (**(code **)(**(int **)(param_1 + 0x18) + 0x1c))();
  *(undefined1 *)(param_1 + 0x51) = 1;
  if (piStack_440 != (int *)0x0) {
    (**(code **)(*piStack_440 + 4))();
  }
  return;
}

// ===== 0x406f80  Input::onWindowActivation  (38 байт)  [high: Восстановлено по x86, пропуск экспорта. 0x4e79b4 / 0x4e79d8; 0x40fdcd → слот +0x18. Код 1/2 меняет +0x53 через 0x406940.]
bool __thiscall Input::onWindowActivation(Input84 *s, const uint32_t *windowEvent)
{
  // 0x412c60 → 0x4124d0 → 0x40fd80 → activeView[18]. Только первое слово.
  // 0x406f95 возвращает CL после 0x406940 (CL не затронут).
  if (windowEvent[0] == 2) FUN_00406940(s, 1);
  else if (windowEvent[0] == 1) FUN_00406940(s, 0);
  return true;                             // AL; ret 4
}

// ===== 0x406fb0  Input::buildPointerContext  (644 байт)  [high: src/app/App_input_commands.cpp:2346 — 0x407dc0 передаёт координаты; заполняет +8/+0xc и флаги +0x18…+0x1b для 0x407240]
void __fastcall Input::buildPointerContext(Input84 *s /* ECX */, int32_t y /* EDX */,
                                           PointerContext84 *c, int32_t x) // ret 8
{
  // Оба вызывающих участка передают уже обнулённый контекст.
  Point84 screen = {x, y};
  c->worldPoint = V(s->gfx, 0x20, &screen);
  if (s->guiRoute) return;

  // Смещения от ESP после сохранения EDI, без временных push.
  Name object = V(s->gfx, 0x28, &c->worldPoint);                  // +14
  Name player = V(s->world, 0x10);                               // +1c
  Name room = V(s->gfx, 0x30, object);                          // +44
  Name playerRoom = V(s->gfx, 0x30, player);                    // +18
  Ref<Region84> region = V(s->gfx, 0x24, &c->worldPoint);        // +10
  Name held = V(s->hud, 0x18);                                  // +48
  if (FUN_00406950(s)) return;

  if (!room && region) room = region->room;                     // 0x4070a2
  bool same = wstring_equals(room, playerRoom);                  // null == null here
  if (object && (same || !V(s->world, 0x14, object, 2) || held)) {
    c->object = 1;                                              // 0x407116
    c->room = room;
    c->target = object;
  } else if (room && region) {
    if (!region->wall) {
      c->floor = 1;                                             // 0x40714c
      c->room = room;
      c->target = STR_floor;
      c->hotspot = region->hotspot;
    } else if (!same && !held) {
      c->roomGoto = 1;                                          // 0x407187
      c->room = room;
    } else if (held) {
      c->illegal = 1;                                           // 0x407196
    }
  }
  // 0x40719a: held, region, playerRoom, room, player, object (в этом порядке).
}

// ===== 0x407240  Input::resolveCursorAction  (1363 байт)  [high: src/app/App_input_commands.cpp:2459 — В 0x407dc0 после 0x406fb0; выбор goto/use/look и курсоров doorup/usewith/wait]
void Input::resolveCursorAction(PointerContext84 *c /* ECX */, Input84 *s /* EDI */)
{
  // Пользовательское соглашение по регистрам; EDI не является аргументом стека.
  // L"..." ниже сокращает 0x413f70(out, literal), присвоение и снятие временной ссылки.
  Name cursor = nullptr, verb = nullptr, target = c->target;
  if (s->waitGate) {
    cursor = L"wait";
  } else if (s->guiRoute) {
    cursor = V(s->hud, 0x3c);
  } else if (s->world && V(s->world, 0x44)) {
    cursor = L"camera";
    target = nullptr;
  } else if (c->illegal) {                                      // 0x407370
    cursor = L"nocombine";
  } else if (c->object) {
    verb = V(s->world, 0x18, c->target);
    target = c->target;
    uint32_t bits = V(s->world, 0x14, c->target, 0xffffffffu);
    if      (V(s->hud, 0x18)) cursor = L"usewith";
    else if (bits & 0x0200)   cursor = L"doorup";                // 0x40745a
    else if (bits & 0x0400)   cursor = L"doordown";
    else if (bits & 0x0800)   cursor = L"doorleft";
    else if (bits & 0x1000)   cursor = L"doorright";
    else if (bits & 0x0002)   cursor = L"move";
    else if (bits & 0x0040)   cursor = L"hide";
    else cursor = wstring_equals(verb, STR_look) ? STR_look : STR_use;
  } else if (c->floor) {
    if (V(s->hud, 0x18)) {
      cursor = L"usewith"; verb = STR_use; target = STR_floor;
    } else {
      cursor = L"move"; verb = STR_goto;
      target = FUN_00413cd0(/* out */);                        // создаёт объект строки (0x4dc3d8)
    }
  } else if (c->roomGoto) {
    cursor = L"move";
    if (FUN_00413840(c->room, L"fro")) verb = L"end";           // 0x4e7c34 / 0x4e7c2c
    else verb = STR_goto;
    target = c->room;
  } else {
    cursor = L"arrow";
  }
  V(s->gui, 0x20, cursor);                                     // 0x407727
  V(s->hud, 0x1c, target, verb);                               // 0x407749; именно такой порядок
}

// ===== 0x4077a0  Input::dispatchClickAction  (1555 байт)  [medium: src/app/App_input_commands.cpp:2680 — 0x407dc0 вызывает при отпускании кнопки; ветки STR_use и STR_sfx_illegal_wav]
void __thiscall Input::dispatchClickAction(PointerContext84 *c /* ECX */,
                                            Input84 *s, uint8_t sneaking) // ret 8
{
  // 0x4077ba: старый ESP+4 → EBP. Выход getter занимает освободившийся слот
  // первого аргумента (+38 в текущем кадре); второй аргумент (+3c) не адрес возврата!
  Name held = V(s->hud, 0x18);                                 // 0x4077cc
  V(s->hud, 0x14, nullptr);                                    // 0x4077e3, до любого выбора

  // Макросы псевдокода: методы 0x4097xx получают слот результата в ECX, возвращают его
  // адрес в EAX. Ref<Msg> удерживается на время queue[8], затем снимается перед held.
  if (c->object) {
    if (held || V(s->world, 0x14, c->target, 0x80)) {
      // held: inline 0x4077f9..0x40784d; иначе 0x407922. Одинаковая vtable.
      Ref<CombineMsg> m = held ? new CombineMsg /* 0x20, vptr 0x4e7a14 */
                               : FUN_00409760(/* out */);
      m->object = c->target;                                    // +04
      m->object2 = held;                                        // +08, null при singleuse
      m->offset = {0, 0};                                       // +10
      m->sneaking = sneaking;                                   // +18
      m->text = V(s->hud, 0x40, held, c->target, STR_use, 0);   // +0c
      V(s->logicQueue, 8, m);
    } else {
      Ref<UseObjectMsg> m = FUN_004097a0(/* out */);            // 0x4079ed
      m->name = c->target;                                      // +04
      if (V(s->world, 0x14, c->target, 2)) {
        m->text = nullptr;
      } else {
        Name action = V(s->world, 0x18, c->target);             // 0x407a70
        m->text = V(s->hud, 0x40, nullptr, c->target, action, 0);
      }
      m->sneaking = sneaking;                                   // +0c
      V(s->logicQueue, 8, m);
    }
  } else if (c->floor && held) {
    Ref<CombineMsg> m = FUN_00409760(/* out */);                // 0x407afd
    m->object2 = c->room;
    m->object = held;                                           // не STR_floor
    m->offset = c->hotspot;                                     // не точка клика
    m->sneaking = sneaking;
    m->text = V(s->hud, 0x40, held, c->target, STR_use, 0);
    V(s->logicQueue, 8, m);
  } else if (c->floor || c->roomGoto) {
    // 0x407bfd/0x407c9f: [ESP+1c,+20] после возврата. Y явно перезаписывается!
    Point84 pos = V(s->gfx, 0x2c, c->room, &c->worldPoint);
    pos.y = 0;                                                 // 0x407c04 / 0x407ca6
    Ref<GoToPosMsg> m = FUN_004097e0(/* out */);
    m->room = c->room;                                         // +04
    m->text = nullptr;                                         // +08
    m->position = pos;                                         // +0c
    m->sneaking = sneaking;                                    // +14
    m->door = c->floor ? 0 : 1;                                // +15, см. 0x407c41 / 0x407cf8
    V(s->logicQueue, 8, m);
  } else if (c->illegal) {
    Ref<Msg4e7a08> m = FUN_00409820(/* out */);                // 0x407d22
    m->field0c = 0x3f000000;                                   // 0.5f, назначение не уточнено
    m->field08 = 0x3f800000;                                   // 1.0f
    m->name = STR_sfx_illegal_wav;
    V(s->queue10, 8, m);                                       // не logicQueue
  }
  // Если флагов нет, сообщения нет, но выбранный слот всё равно был сброшен.
}

// ===== 0x407dc0  Input::onMouseEvent  (977 байт)  [high: src/app/App_input_commands.cpp:2952 — Поля +4/+6/+8/+0xc совпадают с 0x412ad0; GetDoubleClickTime и цепочка 0x406fb0 → 0x407240 → 0x4077a0]
bool __thiscall Input::onMouseEvent(Input84 *s /* ECX */, const Mouse84 *e)
{
  // [EBP+8] = событие; EDI = s. 0x407ed3 устанавливает только AL, ret 4.
  // released(mask) ниже — повторное чтение changed/down при каждой проверке.
  auto released = [e](uint16_t mask) {
    return (e->changed & mask) != 0 && (e->down & mask) == 0;
  };
  s->mouseX = e->x;
  s->mouseY = e->y;
  if (s->waitGate) return true;                                // 0x407e00

  if ((uint8_t)V(s->gui, 0x14, e)) {
    V(s->hud, 0x1c, nullptr, nullptr);                          // 0x407e2b
    s->guiRoute = 1;
    PointerContext84 c = {};                                   // EBP-80
    Input::buildPointerContext(s, e->y, &c, e->x);
    Input::resolveCursorAction(&c, s);
    Input::releasePointerContextRefs(&c);
    // Даже при отпускании кнопки нет dispatch; переход к проверке краёв.
  } else {
    // Результат [+44] освобождается ещё до проверки кнопок.
    bool hasFocus = V(s->world, 0x44) != nullptr;
    if (hasFocus) {
      s->guiRoute = 0;
      if (released(1) || released(2)) V(s->world, 0x40, nullptr, 0);
      return true;                                             // без обработки краёв
    }

    if (released(1)) {
      uint32_t now = GetTickCount();                            // 0x407eef
      uint32_t limit = s->lastLeftUp + GetDoubleClickTime();
      if (limit > now) return true;                            // unsigned JA, не разность
      s->lastLeftUp = now;
    }

    // 0x407f0b..0x408058: первый проход без подстановки комнаты из region.
    // Держать эти ссылки до окончания dispatch. activeAction не читается
    // после вызова, но сам вызов присутствует и не должен исчезнуть.
    Point84 screen = {e->x, e->y};
    Point84 point = V(s->gfx, 0x20, &screen);                  // EBP-48
    Name object = V(s->gfx, 0x28, &point);                     // EBP-18
    Name player = V(s->world, 0x10);                            // EBP-28
    Name room = V(s->gfx, 0x30, object);                       // EBP-1c
    Name playerRoom = V(s->gfx, 0x30, player);                 // EBP-24
    Ref<Region84> region = V(s->gfx, 0x24, &point);             // EBP-20
    Name regionRoom = region ? region->room : nullptr;         // EBP-38; только удержание
    s->guiRoute = 0;
    PointerContext84 c = {};                                   // EBP-64
    if (object && (!room || !playerRoom || !wstring_equals(room, playerRoom)))
      object = nullptr;
    Name activeAction = V(s->world, 0x18, object);              // EBP-34; даже для null

    // Второй независимый проход; он читает исходные координаты, а не object выше.
    Input::buildPointerContext(s, e->y, &c, e->x);
    Input::resolveCursorAction(&c, s);
    bool leftUp = released(1);                                 // 0x40807c..0x40808e
    if (released(2)) Input::dispatchClickAction(&c, s, 1);      // 0x40809a
    else if (leftUp) Input::dispatchClickAction(&c, s, 0);      // 0x4080a2

    activeAction = nullptr;                                    // 0x4080ac
    Input::releasePointerContextRefs(&c);
    // Остальные ссылки: regionRoom, region, playerRoom, room, player, object.
  }

  // 0x40813d..0x40818c: нижняя граница 592, не 504. Также посылается (0,0).
  int32_t dx = e->x < 8 ? 2 : (uint32_t(e->x) > 792 ? -2 : 0);
  int32_t dy = e->y < 8 ? 2 : (uint32_t(e->y) > 592 ? -2 : 0);
  V(s->gfx, 0x0c, dx, dy);
  return true;
}

// ===== 0x408191  FUN_00408191  (21 байт)
uint32_t Catch_00408191(void)
{
  // EBP исходного кадра 0x407dc0. Тип исключения не подменён догадкой.
  Input84 *s = *(Input84 **)(unaff_EBP - 0x40);
  if (s->app) FUN_0040fde0(s->app /* EAX */);                  // [EAX+0xc] = 1
  return 0x407ece;                                             // продолжение -> AL=1
}

// ===== 0x4081b0  Input::releasePointerContextRefs  (96 байт)  [high: src/app/App_input_commands.cpp:3194 — Уменьшает счётчики и обнуляет первые два поля контекста после 0x407240 в 0x407dc0 и 0x408c50]
void __stdcall Input::releasePointerContextRefs(PointerContext84 *c)
{
  if (c->room)   V(c->room, 4);
  rawSlot(c->room) = nullptr;                                  // 0x4081de
  if (c->target) V(c->target, 4);
  rawSlot(c->target) = nullptr;                                // 0x4081fc
}

// ===== 0x408210  FUN_00408210  (297 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_00408210(int *param_1)

{
  char cVar1;
  int **ppiVar2;
  int *piVar3;
  int unaff_EDI;
  uint unaff_retaddr;
  int *piStack_224;
  int *local_218;
  int *local_214;
  short local_210 [256];
  uint local_10;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  local_10 = DAT_512dfc ^ unaff_retaddr;
  local_218 = (int *)&DAT_000060;
  local_214 = (int *)0x1;
  if ((int)param_1 < 1) {
    ppiVar2 = &local_214;
  }
  else {
    ppiVar2 = &param_1;
    if (0x5f < (int)param_1) {
      ppiVar2 = &local_218;
    }
  }
  DAT_513cc0 = *ppiVar2;
  DAT_513cc4 = (undefined4)(1000 / (longlong)(int)DAT_513cc0);
  piStack_224 = (int *)0x408293;
  piVar3 = (int *)App::retainOptions();
  cVar1 = *(char *)(*piVar3 + 0x2c);
  if (local_218 != (int *)0x0) {
    piStack_224 = (int *)0x4082a5;
    (**(code **)(*local_218 + 4))();
  }
  if (cVar1 != '\0') {
    piStack_224 = DAT_513cc0;
    App::formatPerformanceOverlay();
    piStack_224 = FUN_00413f70((int *)&local_214,local_210);
    piStack_224 = (int *)*piStack_224;
    local_218 = (int *)&piStack_224;
    uStack_4 = 0;
    (**(code **)(**(int **)(unaff_EDI + 8) + 0x5c))();
    uStack_4 = 0xffffffff;
    if (local_214 != (int *)0x0) {
      piStack_224 = (int *)0x40830d;
      (**(code **)(*local_214 + 4))();
    }
  }
  return;
}

// ===== 0x408340  App::handleShortcut  (2284 байт)  [medium: содержит строки fill_inventory/toggle_ui/toggle_applause/analyse]
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

char __thiscall App::handleShortcut(void *this,int *param_1,undefined4 *param_2)

{
  char cVar1;
  bool bVar2;
  int *piVar3;
  int *piVar4;
  undefined4 *puVar5;
  char *pcVar6;
  undefined4 uVar7;
  int iVar8;
  char *pcVar9;
  uint unaff_retaddr;
  undefined4 *local_438;
  int *local_424;
  int *piStack_420;
  char cStack_419;
  char acStack_418 [10];
  char acStack_40e [502];
  CHAR aCStack_218 [516];
  void *pvStack_14;
  uint local_10;
  int *local_4;
  
  local_10 = DAT_512dfc ^ unaff_retaddr;
  local_424 = (int *)&local_438;
  local_438 = param_2;
  cStack_419 = (**(code **)(**(int **)((int)this + 8) + 0x10))();
  if (cStack_419 != '\0') {
    (**(code **)(**(int **)((int)this + 0x24) + 0x1c))();
    (**(code **)(**(int **)((int)this + 0x24) + 0x18))();
    (**(code **)(**(int **)((int)this + 0x24) + 0x10))();
    goto LAB_00408bf2;
  }
  cStack_419 = '\x01';
  cVar1 = (**(code **)(**(int **)((int)this + 0x30) + 0x3c))();
  if ((cVar1 == '\0') &&
     (cVar1 = (**(code **)(**(int **)((int)this + 0x30) + 0x30))(), cVar1 != '\0')) {
    iVar8 = *param_1;
    if (iVar8 == 1) {
      if (param_2 != (undefined4 *)0x0) {
        bVar2 = FUN_00413840(param_2,(ushort *)L"pause_neighbor");
        if (bVar2) {
          piVar3 = FUN_00409880(&local_424);
          pvStack_c._0_1_ = 1;
          FUN_00409860(&piStack_420,piVar3);
          pvStack_c._0_1_ = 3;
          FUN_0044bb80((int *)&local_424);
          RefSlot::assignRetaining(piStack_420 + 1,&STR_neighbor);
          (**(code **)(**(int **)((int)this + 0x14) + 8))();
          FUN_0044bb80((int *)&piStack_420);
        }
        else {
          bVar2 = FUN_00413840(param_2,(ushort *)L"pause_game");
          if (bVar2) {
            (**(code **)(**(int **)((int)this + 0x30) + 0x38))();
            piVar3 = (int *)FUN_004098c0();
            piVar3 = (int *)*piVar3;
            pvStack_c._0_1_ = 4;
            if (piVar3 != (int *)0x0) {
              (**(code **)*piVar3)();
            }
            if (piStack_420 != (int *)0x0) {
              (**(code **)(*piStack_420 + 4))();
            }
            piVar4 = *(int **)((int)this + 0x18);
LAB_004084c0:
            local_424 = (int *)&stack0xfffffbc0;
            piStack_420 = (int *)0x0;
            (**(code **)(*piVar4 + 8))();
            if (piVar3 != (int *)0x0) {
              (**(code **)(*piVar3 + 4))();
            }
          }
          else {
            bVar2 = FUN_00413840(param_2,(ushort *)L"toggle_applause");
            if (bVar2) {
              local_424 = *(int **)((int)this + 0x30);
              iVar8 = *local_424;
              (**(code **)(iVar8 + 0x50))();
              (**(code **)(iVar8 + 0x54))();
            }
            else {
              bVar2 = FUN_00413840(param_2,(ushort *)L"toggle_ui");
              if (bVar2) {
                local_424 = *(int **)((int)this + 0x24);
                iVar8 = *local_424;
                (**(code **)(iVar8 + 0x44))();
                (**(code **)(iVar8 + 0x40))();
              }
              else {
                bVar2 = FUN_00413840(param_2,(ushort *)L"fill_inventory");
                if (bVar2) {
                  puVar5 = (undefined4 *)FUN_004098f0();
                  piVar3 = (int *)*puVar5;
                  pvStack_c._0_1_ = 7;
                  if (piVar3 != (int *)0x0) {
                    (**(code **)*piVar3)();
                  }
                  if (piStack_420 != (int *)0x0) {
                    (**(code **)(*piStack_420 + 4))();
                  }
                  piVar4 = *(int **)((int)this + 0x14);
                  goto LAB_004084c0;
                }
                bVar2 = FUN_00413840(param_2,(ushort *)L"quit");
                if (bVar2) {
                  if (*(int *)((int)this + 4) != 0) {
                    FUN_0040fe60();
                  }
                }
                else {
                  bVar2 = FUN_00413840(param_2,(ushort *)L"focus_neighbor");
                  if (bVar2) {
                    if (*(int **)((int)this + 0x30) != (int *)0x0) {
                      piVar3 = (int *)(**(code **)(**(int **)((int)this + 0x30) + 0x44))();
                      iVar8 = *piVar3;
                      FUN_0044bb80((int *)&stack0xfffffbd8);
                      if (iVar8 == 0) {
                        FUN_00413f70((int *)&stack0xfffffbd8,L"neighbor");
                        local_10 = CONCAT31(local_10._1_3_,10);
                        (**(code **)(**(int **)((int)this + 0x30) + 0x40))();
                        FUN_0044bb80((int *)&local_424);
                      }
                      else {
                        (**(code **)(**(int **)((int)this + 0x30) + 0x40))();
                      }
                    }
                  }
                  else {
                    bVar2 = FUN_00413840(param_2,(ushort *)L"center_woody");
                    if (bVar2) {
                      piVar3 = (int *)(**(code **)(**(int **)((int)this + 0x30) + 0x44))();
                      iVar8 = *piVar3;
                      FUN_0044bb80((int *)&stack0xfffffbd8);
                      if (iVar8 != 0) {
                        (**(code **)(**(int **)((int)this + 0x30) + 0x40))();
                      }
                      piVar3 = (int *)(**(code **)(**(int **)((int)this + 0x30) + 0x44))();
                      iVar8 = *piVar3;
                      FUN_0044bb80((int *)&local_424);
                      if (iVar8 == 0) {
                        piVar3 = FUN_00409920(&local_424);
                        pvStack_c._0_1_ = 0xb;
                        FUN_00409860(&piStack_420,piVar3);
                        pvStack_c._0_1_ = 0xd;
                        FUN_0044bb80((int *)&local_424);
                        piVar4 = FUN_00413f70((int *)&stack0xfffffbd4,L"woody");
                        piVar3 = piStack_420;
                        pvStack_c._0_1_ = 0xe;
                        RefSlot::assignRetaining(piStack_420 + 1,piVar4);
                        pvStack_c._0_1_ = 0xd;
                        FUN_0044bb80((int *)&stack0xfffffbd4);
                        *(undefined1 *)(piVar3 + 2) = 0;
                        (**(code **)(**(int **)((int)this + 0x10) + 8))();
                        FUN_0044bb80((int *)&piStack_420);
                      }
                    }
                    else {
                      bVar2 = FUN_00413840(param_2,(ushort *)L"center_neighbor");
                      if (bVar2) {
                        piVar3 = (int *)(**(code **)(**(int **)((int)this + 0x30) + 0x44))();
                        iVar8 = *piVar3;
                        FUN_0044bb80((int *)&stack0xfffffbd0);
                        if (iVar8 != 0) {
                          (**(code **)(**(int **)((int)this + 0x30) + 0x40))();
                        }
                        piVar3 = (int *)(**(code **)(**(int **)((int)this + 0x30) + 0x44))();
                        iVar8 = *piVar3;
                        FUN_0044bb80((int *)&stack0xfffffbd4);
                        if (iVar8 == 0) {
                          piVar3 = FUN_00409920((undefined4 *)&stack0xfffffbd4);
                          pvStack_c._0_1_ = 0xf;
                          FUN_00409860(&piStack_420,piVar3);
                          pvStack_c._0_1_ = 0x11;
                          FUN_0044bb80((int *)&stack0xfffffbd4);
                          piVar4 = FUN_00413f70((int *)&local_424,L"neighbor");
                          piVar3 = piStack_420;
                          pvStack_c._0_1_ = 0x12;
                          RefSlot::assignRetaining(piStack_420 + 1,piVar4);
                          pvStack_c._0_1_ = 0x11;
                          FUN_0044bb80((int *)&local_424);
                          local_424 = (int *)&stack0xfffffbc0;
                          *(undefined1 *)(piVar3 + 2) = 0;
                          (**(code **)(**(int **)((int)this + 0x10) + 8))();
                          FUN_0044bb80((int *)&piStack_420);
                        }
                      }
                      else {
                        bVar2 = FUN_00413840(param_2,(ushort *)&DAT_4e7b24);
                        if (bVar2) {
                          (**(code **)(**(int **)((int)this + 0x30) + 0x34))();
                        }
                        else {
                          bVar2 = FUN_00413840(param_2,(ushort *)L"lose");
                          if (bVar2) {
                            (**(code **)(**(int **)((int)this + 0x30) + 0x34))();
                          }
                          else {
                            bVar2 = FUN_00413840(param_2,(ushort *)L"time");
                            if (bVar2) {
                              piStack_420 = (int *)&stack0xfffffbc0;
                              pvStack_c._0_1_ = 0x13;
                              puVar5 = (undefined4 *)App::retainUserData();
                              (**(code **)(*(int *)*puVar5 + 0x10))();
                              FUN_0044bb80((int *)&stack0xfffffbcc);
                              pvStack_14 = (void *)((uint)pvStack_14 & 0xffffff00);
                              FUN_0044bb80((int *)&stack0xfffffbd4);
                              (**(code **)(**(int **)((int)this + 0x30) + 0x4c))();
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
      goto LAB_0040895c;
    }
  }
  else {
LAB_0040895c:
    iVar8 = *local_4;
    if (iVar8 == 1) {
      if (param_2 == (undefined4 *)0x0) {
        return cStack_419;
      }
      bVar2 = FUN_00413840(param_2,(ushort *)L"scroll_left");
      if (bVar2) {
        (**(code **)(**(int **)((int)this + 0x24) + 0x10))();
        return cStack_419;
      }
      bVar2 = FUN_00413840(param_2,(ushort *)L"scroll_right");
      if (bVar2) {
        (**(code **)(**(int **)((int)this + 0x24) + 0x14))();
        return cStack_419;
      }
      bVar2 = FUN_00413840(param_2,(ushort *)L"scroll_up");
      if (bVar2) {
        (**(code **)(**(int **)((int)this + 0x24) + 0x18))();
        return cStack_419;
      }
      bVar2 = FUN_00413840(param_2,(ushort *)L"scroll_down");
      if (bVar2) {
        (**(code **)(**(int **)((int)this + 0x24) + 0x1c))();
        return cStack_419;
      }
      bVar2 = FUN_00413840(param_2,(ushort *)L"levelshot");
      if (!bVar2) {
        return cStack_419;
      }
      puVar5 = (undefined4 *)FUN_00404d40(&stack0xfffffbd4);
      pcVar6 = (char *)(**(code **)(*(int *)*puVar5 + 0x30))();
      pcVar9 = acStack_418;
      do {
        cVar1 = *pcVar6;
        pcVar6 = pcVar6 + 1;
        *pcVar9 = cVar1;
        pcVar9 = pcVar9 + 1;
      } while (cVar1 != '\0');
      FUN_0044bb80((int *)&stack0xfffffbd4);
      pcVar9 = &cStack_419;
      do {
        pcVar6 = pcVar9;
        pcVar9 = pcVar6 + 1;
      } while (pcVar6[1] != '\0');
      builtin_strncpy(pcVar6 + 1,"levelshot_",0xb);
      uVar7 = Capture::findNumberedPath(2,aCStack_218,acStack_418,&DAT_4e7a90);
      if ((char)uVar7 == '\0') {
        return cStack_419;
      }
      (**(code **)(**(int **)((int)this + 0x24) + 0x3c))();
      return cStack_419;
    }
  }
  if (iVar8 != 0) {
    return cStack_419;
  }
  if (param_2 == (undefined4 *)0x0) {
    return cStack_419;
  }
  bVar2 = FUN_00413840(param_2,(ushort *)L"speed_inc");
  if (bVar2) {
    FUN_00408210((int *)(DAT_513cc0 + 1));
    return cStack_419;
  }
  bVar2 = FUN_00413840(param_2,(ushort *)L"speed_dec");
  if (bVar2) {
    FUN_00408210((int *)(DAT_513cc0 + -1));
    return cStack_419;
  }
  bVar2 = FUN_00413840(param_2,(ushort *)L"scroll_left");
  if (bVar2) {
    (**(code **)(**(int **)((int)this + 0x24) + 0x10))();
    return cStack_419;
  }
  bVar2 = FUN_00413840(param_2,(ushort *)L"scroll_right");
  if (!bVar2) {
    bVar2 = FUN_00413840(param_2,(ushort *)L"scroll_up");
    if (bVar2) {
      (**(code **)(**(int **)((int)this + 0x24) + 0x18))();
      return cStack_419;
    }
    bVar2 = FUN_00413840(param_2,(ushort *)L"scroll_down");
    if (!bVar2) {
      return cStack_419;
    }
    (**(code **)(**(int **)((int)this + 0x24) + 0x1c))();
    return cStack_419;
  }
LAB_00408bf2:
  (**(code **)(**(int **)((int)this + 0x24) + 0x14))();
  return cStack_419;
}

// ===== 0x408c30  FUN_00408c30  (18 байт)
void FUN_00408c30(void)

{
  int *unaff_ESI;
  
  if ((int *)*unaff_ESI != (int *)0x0) {
    (**(code **)(*(int *)*unaff_ESI + 4))();
  }
  *unaff_ESI = 0;
  return;
}

// ===== 0x408c50  FUN_00408c50  (1213 байт)
/* [B84/PE] ECX = активное игровое представление. Это один проход
   оконного цикла (vtable+0x1c), а не обработчик фиксированной частоты.
   EBP = GetTickCount. 0x408e68..0x408f22: максимум один World tick,
   строго now > last+interval. В обеих обычных ветках 0x408f43 вызывает
   GFX+8 с четырьмя словами на стеке: source из view+0x10, now, флаг
   world-advanced из view+0x50, ref из ESI. 0x4090ff возвращает AL=1,
   даже когда срок World не наступил. App отдельно представляет кадр.
   См. RENDER_CADENCE_B84.md; разделение камера/спрайт проверено в DLL.
*/
undefined4 __fastcall FUN_00408c50(int param_1)

{
  uint uVar1;
  undefined1 uVar2;
  char cVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  undefined4 *puVar7;
  undefined4 uVar8;
  int *piVar9;
  int *piVar10;
  int **unaff_ESI;
  int *piVar11;
  int *unaff_EDI;
  int **ppiStack_78;
  int **ppiStack_74;
  int *piStack_64;
  int *piStack_60;
  int *piStack_4c;
  int *piStack_48;
  int *local_44;
  int *piStack_40;
  int *local_3c;
  undefined1 *local_38;
  int *local_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  void *pvStack_28;
  undefined1 uStack_24;
  int iStack_20;
  undefined1 uStack_1c;
  undefined1 uStack_10;
  
  piStack_60 = (int *)0x408c73;
  piVar4 = (int *)GetTickCount();
  local_38 = (undefined1 *)0x0;
  piVar11 = (int *)0x0;
  local_34 = (int *)0x0;
  local_4._0_1_ = 1;
  local_4._1_3_ = 0;
  local_3c = piVar4;
  if (*(char *)(param_1 + 0x54) != '\0') {
    *(undefined1 *)(param_1 + 0x54) = 0;
    piStack_60 = (int *)0x408c9b;
    FUN_00406810();
  }
  if (*(char *)(param_1 + 0x51) != '\0') {
    piStack_60 = (int *)0x408cb0;
    piVar11 = (int *)FUN_004060c0();
    local_4._0_1_ = 2;
    if ((undefined4 *)*piVar11 != (undefined4 *)0x0) {
      piStack_60 = (int *)0x408cc1;
      (*(code *)**(undefined4 **)*piVar11)();
    }
    piVar11 = (int *)*piVar11;
    local_34 = piVar11;
    if (local_44 != (int *)0x0) {
      piStack_60 = (int *)0x408cd9;
      (**(code **)(*local_44 + 4))();
    }
    piVar4 = *(int **)(param_1 + 0x10);
    piVar9 = *(int **)(param_1 + 0x14);
    piStack_60 = (int *)0x408ce7;
    (**(code **)(**(int **)(param_1 + 0x18) + 0x20))();
    local_44 = (int *)*piVar11;
    piStack_60 = (int *)0x408cf4;
    iVar5 = (**(code **)(*piVar4 + 0x20))();
    piStack_60 = (int *)0x408cff;
    iVar6 = (**(code **)(*piVar9 + 0x20))();
    piStack_60 = (int *)(iVar5 * 3 + iVar6);
    piStack_64 = (int *)0x408d0b;
    (*(code *)local_44[2])();
    piStack_64 = (int *)0x0;
    (**(code **)(*piVar11 + 0xc))();
    FUN_00413f70((int *)&piStack_4c,L"loading");
    local_38 = &stack0xffffff98;
    pvStack_c._0_1_ = 4;
    ppiStack_74 = (int **)0x408d45;
    FUN_00413f70((int *)&stack0xffffffb0,L"loading");
    local_34 = (int *)&stack0xffffff94;
    ppiStack_74 = (int **)0x408d64;
    puVar7 = (undefined4 *)(**(code **)(**(int **)(param_1 + 8) + 0x44))();
    ppiStack_74 = &piStack_4c;
    uStack_10 = 9;
    ppiStack_78 = (int **)0x408d75;
    (**(code **)(*(int *)*puVar7 + 0xc))();
    uStack_1c = 0xd;
    if (piStack_64 != (int *)0x0) {
      ppiStack_78 = (int **)0x408d87;
      (**(code **)(*piStack_64 + 4))();
    }
    piStack_64 = (int *)0x0;
    uStack_1c = 0xc;
    if (piStack_60 != (int *)0x0) {
      ppiStack_78 = (int **)0x408d9d;
      (**(code **)(*piStack_60 + 4))();
    }
    piStack_60 = (int *)0x0;
    uStack_1c = 0xb;
    if (unaff_EDI != (int *)0x0) {
      ppiStack_78 = (int **)0x408db3;
      (**(code **)(*unaff_EDI + 4))();
    }
    local_44 = (int *)&ppiStack_78;
    unaff_EDI = (int *)0x0;
    ppiStack_78 = unaff_ESI;
    (**(code **)(*piVar11 + 0x18))();
    (**(code **)(*piVar11 + 0x14))();
    local_4._0_1_ = 1;
    piVar4 = local_3c;
    if (piStack_40 != (int *)0x0) {
      piStack_60 = (int *)0x408de4;
      (**(code **)(*piStack_40 + 4))();
      piVar4 = local_3c;
    }
  }
  piStack_60 = (int *)0x408def;
  uVar8 = FUN_00406950((Input84 *)param_1 /* EDI → EAX, 0x408de8 */);
  iVar5 = DAT_513cc4;
  if ((char)uVar8 == '\0') {
    uVar1 = *(int *)(param_1 + 0x48) + DAT_513cc4;
    if (uVar1 < piVar4) {
      *(uint *)(param_1 + 0x48) = uVar1;
      if (uVar1 + iVar5 < piVar4) {
        *(int **)(param_1 + 0x48) = piVar4;
      }
      puStack_2c = (undefined1 *)&piStack_60;
      piStack_60 = *(int **)(param_1 + 0x14);
      piStack_64 = (int *)0x408e9c;
      (**(code **)(**(int **)(param_1 + 0x30) + 0xc))();
      piStack_64 = (int *)0x408ea4;
      (**(code **)(**(int **)(param_1 + 0x14) + 0x1c))();
      puStack_30 = (undefined1 *)&piStack_64;
      piStack_64 = piVar11;
      (**(code **)(**(int **)(param_1 + 0x30) + 8))();
      local_38 = &stack0xffffff94;
      uStack_10 = 0xf;
      (*(code *)(*unaff_ESI)[6])();
      local_3c = (int *)&stack0xffffff90;
      ppiStack_74 = (int **)0x408ee9;
      (**(code **)(*unaff_EDI + 0x18))();
      ppiStack_74 = (int **)&stack0xffffffb0;
      *(undefined1 *)(param_1 + 0x50) = 1;
      ppiStack_78 = (int **)0x408efa;
      (**(code **)(**(int **)(param_1 + 0x30) + 0x10))();
      if (local_3c != (int *)0x0) {
        piStack_60 = (int *)0x408f07;
        (**(code **)(*local_3c + 4))();
      }
      local_3c = (int *)0x0;
      local_4._0_1_ = 1;
      if (piStack_4c != (int *)0x0) {
        piStack_60 = (int *)0x408f1d;
        (**(code **)(*piStack_4c + 4))();
      }
    }
    else {
      *(undefined1 *)(param_1 + 0x50) = 0;
    }
    piStack_64 = (int *)(uint)*(byte *)(param_1 + 0x50);
    puStack_2c = &stack0xffffff94;
    piStack_60 = piVar11;
    (**(code **)(**(int **)(param_1 + 0x24) + 8))();
    local_3c = (int *)&ppiStack_74;
    ppiStack_74 = *(int ***)(param_1 + 0x18);
    ppiStack_78 = &piStack_4c;
    piVar4 = (int *)(**(code **)(**(int **)(param_1 + 0x34) + 8))();
    iStack_20._0_1_ = 0x10;
    if ((undefined4 *)*piVar4 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar4)();
    }
    piVar4 = (int *)*piVar4;
    iStack_20._0_1_ = 1;
    if (unaff_ESI != (int **)0x0) {
      (*(code *)(*unaff_ESI)[1])();
    }
    piStack_48 = (int *)&stack0xffffff84;
    (**(code **)(*piVar4 + 0x18))();
    piStack_4c = (int *)&stack0xffffff80;
    piVar9 = (int *)(**(code **)(*piVar4 + 0x18))();
    if (*(char *)(param_1 + 0x51) != '\0') {
      *(undefined1 *)(param_1 + 0x51) = 0;
    }
    uVar2 = (undefined1)iStack_20;
    if (*(char *)(param_1 + 0x50) != '\0') {
      local_44 = (int *)0x0;
      piStack_40 = (int *)0x0;
      puStack_2c = (undefined1 *)0x0;
      local_38 = (undefined1 *)0x0;
      local_3c = (int *)0x0;
      puStack_30 = (undefined1 *)0x0;
      local_34 = (int *)0x0;
      iStack_20._0_1_ = 0x11;
      // 0x408ff0..0x40901b: ECX/EDI как в 0x407dc0. Только обновление, не клик.
      Input84 *input = (Input84 *)param_1;
      PointerContext84 *ctx = (PointerContext84 *)&local_44;
      Input::buildPointerContext(input, input->mouseY, ctx, input->mouseX);
      Input::resolveCursorAction(ctx, input);
      iStack_20._0_1_ = 1;
      Input::releasePointerContextRefs(ctx);
      uVar2 = (undefined1)iStack_20;
    }
  }
  else {
    piStack_64 = (int *)0x0;
    puStack_2c = &stack0xffffff94;
    piStack_60 = piVar11;
    (**(code **)(**(int **)(param_1 + 0x24) + 8))();
    local_3c = (int *)&ppiStack_74;
    ppiStack_74 = *(int ***)(param_1 + 0x18);
    ppiStack_78 = &piStack_4c;
    piVar4 = (int *)(**(code **)(**(int **)(param_1 + 0x34) + 8))();
    iStack_20._0_1_ = 0xe;
    piVar9 = piVar4;
    if ((undefined4 *)*piVar4 != (undefined4 *)0x0) {
      piVar9 = (int *)(*(code *)**(undefined4 **)*piVar4)();
    }
    piVar4 = (int *)*piVar4;
    iStack_20._0_1_ = 1;
    uVar2 = (undefined1)iStack_20;
    iStack_20._0_1_ = 1;
    if (unaff_ESI != (int **)0x0) {
      piVar9 = (int *)(*(code *)(*unaff_ESI)[1])();
      uVar2 = (undefined1)iStack_20;
    }
  }
  iStack_20._0_1_ = uVar2;
  if (piVar4 != (int *)0x0) {
    piVar10 = (int *)FUN_00409b90((undefined4 *)&stack0xffffffa4);
    piVar10 = (int *)*piVar10;
    iStack_20._0_1_ = 0x12;
    piStack_48 = piVar10;
    if (piVar10 != (int *)0x0) {
      (**(code **)*piVar10)();
    }
    iStack_20 = CONCAT31(iStack_20._1_3_,0x14);
    if (unaff_ESI != (int **)0x0) {
      (*(code *)(*unaff_ESI)[1])();
    }
    piVar9 = (int *)(**(code **)(*piVar4 + 0x10))();
    cVar3 = (char)piVar9;
    while (iStack_20._1_3_ = (uint3)((uint)iStack_20 >> 8), cVar3 == '\0') {
      piStack_4c = (int *)&stack0xffffff84;
      iStack_20 = CONCAT31(iStack_20._1_3_,0x15);
      puVar7 = (undefined4 *)(**(code **)(*piVar4 + 0xc))();
      uStack_24 = 0x17;
      (**(code **)(*(int *)*puVar7 + 8))();
      pvStack_28 = (void *)CONCAT31(pvStack_28._1_3_,0x14);
      if (piStack_64 != (int *)0x0) {
        (**(code **)(*piStack_64 + 4))();
      }
      piStack_64 = (int *)0x0;
      piVar9 = (int *)(**(code **)(*piVar4 + 0x10))();
      cVar3 = (char)piVar9;
    }
    iStack_20._0_1_ = 1;
    if (piVar10 != (int *)0x0) {
      piVar9 = (int *)(**(code **)(*piVar10 + 4))();
    }
  }
  iStack_20 = (uint)iStack_20._1_3_ << 8;
  if (piVar11 != (int *)0x0) {
    piVar9 = (int *)(**(code **)(*piVar11 + 4))();
  }
  iStack_20 = 0xffffffff;
  if (piVar4 != (int *)0x0) {
    piVar9 = (int *)(**(code **)(*piVar4 + 4))();
  }
  return CONCAT31((int3)((uint)piVar9 >> 8),1);
}

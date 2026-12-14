// API уровней: задания, перемещение, объекты, звук
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x472010–0x47ee40, функций: 222.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x472010  FUN_00472010  (126 байт)
undefined4 * FUN_00472010(undefined4 param_1,undefined4 param_2,int *param_3)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00492971;
  local_10 = ExceptionList;
  puVar2 = operator_new(0x14);
  local_8 = 1;
  if (puVar2 != (undefined4 *)0x0) {
    *puVar2 = param_1;
    puVar2[1] = param_2;
    puVar1 = (undefined4 *)*param_3;
    puVar2[2] = puVar1;
    if (puVar1 != (undefined4 *)0x0) {
      (**(code **)*puVar1)();
    }
    puVar2[3] = param_3[1];
    puVar2[4] = param_3[2];
  }
  return puVar2;
}

// ===== 0x47208e  FUN_0047208e  (21 байт)
void Catch_0047208e(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x4720b0  FUN_004720b0  (105 байт)
void __thiscall FUN_004720b0(void *this,undefined4 *param_1)

{
  int *piVar1;
  int *piVar2;
  int *_Memory;
  undefined4 uVar3;
  
  piVar1 = *(int **)((int)this + 4);
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*piVar1;
  }
  while (_Memory = piVar2, _Memory != piVar1) {
    uVar3 = FUN_00471b10(_Memory + 2,param_1);
    if ((char)uVar3 == '\0') {
      piVar2 = (int *)*_Memory;
    }
    else {
      piVar2 = (int *)*_Memory;
      if (_Memory != *(int **)((int)this + 4)) {
        *(int *)_Memory[1] = *_Memory;
        *(int *)(*_Memory + 4) = _Memory[1];
        FUN_004371f0((int)_Memory);
        _free(_Memory);
        *(int *)((int)this + 8) = *(int *)((int)this + 8) + -1;
      }
    }
  }
  return;
}

// ===== 0x472120  FUN_00472120  (200 байт)
void __thiscall FUN_00472120(void *this,undefined4 *param_1)

{
  bool bVar1;
  int *_Memory;
  
  if (*(undefined4 **)((int)this + 0x14) == (undefined4 *)0x0) {
    _Memory = (int *)0x0;
  }
  else {
    _Memory = (int *)**(undefined4 **)((int)this + 0x14);
  }
  if (_Memory != *(int **)((int)this + 0x14)) {
    while( true ) {
      bVar1 = wstring_equals((undefined4 *)_Memory[2],param_1);
      if (bVar1) break;
      _Memory = (int *)*_Memory;
      if (_Memory == *(int **)((int)this + 0x14)) {
        return;
      }
    }
    if (_Memory != *(int **)((int)this + 0x14)) {
      *(int *)_Memory[1] = *_Memory;
      *(int *)(*_Memory + 4) = _Memory[1];
      if ((int *)_Memory[2] != (int *)0x0) {
        (**(code **)(*(int *)_Memory[2] + 4))();
      }
      _Memory[2] = 0;
      _free(_Memory);
      *(int *)((int)this + 0x18) = *(int *)((int)this + 0x18) + -1;
    }
  }
  return;
}

// ===== 0x4721f0  FUN_004721f0  (171 байт)
void __thiscall FUN_004721f0(void *this,uint param_1)

{
  char *pcVar1;
  char *pcVar2;
  undefined1 local_50 [4];
  undefined1 local_4c;
  undefined4 local_3c;
  undefined4 local_38;
  undefined **local_34 [10];
  
  if (0xaaaaaaaU - *(int *)((int)this + 8) < param_1) {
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

// ===== 0x4722a0  FUN_004722a0  (171 байт)
void __thiscall FUN_004722a0(void *this,uint param_1)

{
  char *pcVar1;
  char *pcVar2;
  undefined1 local_50 [4];
  undefined1 local_4c;
  undefined4 local_3c;
  undefined4 local_38;
  undefined **local_34 [10];
  
  if (0x15555555U - *(int *)((int)this + 8) < param_1) {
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

// ===== 0x472350  FUN_00472350  (59 байт)
void __thiscall FUN_00472350(void *this,int *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  FUN_004720b0((void *)((int)this + 0x1c),param_1);
  iVar1 = *(int *)((int)this + 0x20);
  puVar2 = FUN_00471f80(iVar1,*(undefined4 *)(iVar1 + 4),param_1);
  FUN_004721f0((void *)((int)this + 0x1c),1);
  *(undefined4 **)(iVar1 + 4) = puVar2;
  *(undefined4 **)puVar2[1] = puVar2;
  return;
}

// ===== 0x472390  FUN_00472390  (813 байт)
void __thiscall FUN_00472390(void *this,void *param_1)

{
  undefined4 *puVar1;
  undefined1 uVar2;
  bool bVar3;
  undefined4 uVar4;
  uint uVar5;
  int *piVar6;
  int *piVar7;
  int *piVar8;
  int *local_38;
  int *local_34;
  int *local_30;
  uint local_2c;
  undefined1 *puStack_28;
  int aiStack_24 [3];
  int *piStack_18;
  uint uStack_10;
  
  piVar7 = (int *)0x0;
  local_38 = this;
  FUN_00418130(param_1,(int *)&local_34);
  local_4._0_1_ = 1;
  if (*(undefined4 **)((int)this + 8) != (undefined4 *)0x0) {
    piVar7 = (int *)**(undefined4 **)((int)this + 8);
  }
  if (piVar7 != *(int **)((int)this + 8)) {
    do {
      piVar6 = (int *)0x0;
      local_30 = (int *)0x0;
      puVar1 = (undefined4 *)piVar7[5];
      bVar3 = false;
      local_4._0_1_ = 2;
      local_2c = 0;
      if (puVar1 == (undefined4 *)0x0) {
        piVar8 = (int *)0x0;
        if (*(undefined4 **)((int)this + 0x14) != (undefined4 *)0x0) {
          piVar8 = (int *)**(undefined4 **)((int)this + 0x14);
        }
        this = local_38;
        if (piVar8 != (int *)local_38[5]) {
          while (this = local_38, piVar7[6] <= piVar8[3]) {
            if ((undefined4 *)piVar8[2] != (undefined4 *)0x0) {
              (*(code *)**(undefined4 **)piVar8[2])();
            }
            if (piVar6 != (int *)0x0) {
              (**(code **)(*piVar6 + 4))();
            }
            local_2c = piVar8[4];
            piVar6 = (int *)piVar8[2];
            puStack_28 = &stack0xffffffa8;
            local_30 = piVar6;
            bVar3 = FUN_00471bc0(local_34,(undefined4 *)piVar7[4],piVar6,
                                 (int *)(piVar7[7] | local_2c));
            this = local_38;
            if ((bVar3) || (piVar8 = (int *)*piVar8, piVar8 == (int *)local_38[5])) break;
          }
        }
      }
      else {
        if (puVar1 != (undefined4 *)0x0) {
          (**(code **)*puVar1)();
        }
        piVar6 = (int *)piVar7[5];
        puStack_28 = &stack0xffffffa8;
        local_30 = piVar6;
        bVar3 = FUN_00471bc0(local_34,(undefined4 *)piVar7[4],piVar6,(int *)piVar7[7]);
      }
      FUN_00471ea0(aiStack_24,piVar7 + 2);
      if (piVar6 != (int *)0x0) {
        (**(code **)*piVar6)();
      }
      if (piStack_18 != (int *)0x0) {
        (**(code **)(*piStack_18 + 4))();
      }
      uStack_10 = uStack_10 | local_2c;
      piStack_18 = piVar6;
      if (bVar3 == false) {
        if (((*(byte *)(piVar7 + 7) & 2) != 0) &&
           (uVar4 = FUN_00471f30(this,aiStack_24), (char)uVar4 == '\0')) {
          piVar7[7] = piVar7[7] & 0xfffffdff;
        }
      }
      else if (((piVar7[7] & 2U) == 0) || ((piVar7[7] & 0x200U) == 0)) {
        piVar7[7] = piVar7[7] | 0x200;
        FUN_00472350(this,aiStack_24);
      }
      if (((piVar7[7] & 0x1000U) == 0) || (bVar3 == false)) {
        piVar8 = (int *)*piVar7;
      }
      else {
        piVar8 = (int *)*piVar7;
        if (piVar7 != *(int **)((int)this + 8)) {
          *(int *)piVar7[1] = *piVar7;
          *(int *)(*piVar7 + 4) = piVar7[1];
          FUN_00435a00(piVar7 + 2);
          _free(piVar7);
          *(int *)((int)this + 0xc) = *(int *)((int)this + 0xc) + -1;
        }
      }
      local_4._0_1_ = 2;
      FUN_00435a00(aiStack_24);
      local_4._0_1_ = 1;
      if (piVar6 != (int *)0x0) {
        (**(code **)(*piVar6 + 4))();
      }
      piVar7 = piVar8;
    } while (piVar8 != *(int **)((int)this + 8));
  }
  if (*(undefined4 **)((int)this + 0x20) == (undefined4 *)0x0) {
    piVar7 = (int *)0x0;
  }
  else {
    piVar7 = (int *)**(undefined4 **)((int)this + 0x20);
  }
  if (piVar7 != *(int **)((int)this + 0x20)) {
    do {
      puStack_28 = &stack0xffffffb4;
      FUN_00448bf0(local_34,&local_38,(undefined4 *)piVar7[3]);
      local_4._0_1_ = 4;
      uVar2 = (undefined1)local_4;
      local_4._0_1_ = 4;
      if (local_38 == (int *)0x0) {
LAB_0047263f:
        local_4._0_1_ = uVar2;
        piVar6 = (int *)*piVar7;
        if (piVar7 != *(int **)((int)this + 0x20)) {
          *(int *)piVar7[1] = *piVar7;
          *(int *)(*piVar7 + 4) = piVar7[1];
          FUN_00435a00(piVar7 + 2);
          _free(piVar7);
          *(int *)((int)this + 0x24) = *(int *)((int)this + 0x24) + -1;
        }
        local_4._0_1_ = 1;
        if (local_38 != (int *)0x0) {
          (**(code **)(*local_38 + 4))();
        }
      }
      else {
        puStack_28 = &stack0xffffffa8;
        uVar5 = FUN_00448180(local_38,param_1,(undefined4 *)piVar7[2],(undefined4 *)piVar7[5],
                             (int *)piVar7[7]);
        uVar2 = (undefined1)local_4;
        if ((char)uVar5 != '\0') goto LAB_0047263f;
        piVar6 = (int *)*piVar7;
        local_4._0_1_ = 1;
        if (local_38 != (int *)0x0) {
          (**(code **)(*local_38 + 4))();
        }
      }
      local_38 = (int *)0x0;
      piVar7 = piVar6;
    } while (piVar6 != *(int **)((int)this + 0x20));
  }
  if (local_34 != (int *)0x0) {
    (**(code **)(*local_34 + 4))();
  }
  return;
}

// ===== 0x4726c0  FUN_004726c0  (272 байт)
void __thiscall
FUN_004726c0(void *this,int *param_1,undefined4 *param_2,undefined4 *param_3,undefined4 *param_4,
            undefined4 param_5)

{
  int iVar1;
  undefined4 *puVar2;
  int *local_24;
  int *local_20;
  int *local_1c;
  int *local_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  local_24 = (int *)0x0;
  local_20 = (int *)0x0;
  local_1c = (int *)0x0;
  local_18 = (int *)0x0;
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
    if (local_20 != (int *)0x0) {
      (**(code **)(*local_20 + 4))();
    }
  }
  local_20 = param_2;
  if (param_4 != (undefined4 *)0x0) {
    (**(code **)*param_4)();
  }
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  local_1c = param_4;
  if (param_1 != (int *)0x0) {
    (**(code **)*param_1)();
  }
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  local_24 = param_1;
  if (param_3 != (undefined4 *)0x0) {
    (**(code **)*param_3)();
  }
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  iVar1 = *(int *)((int)this + 8);
  local_18 = param_3;
  uStack_14 = 0xffffffff;
  uStack_10 = param_5;
  puVar2 = FUN_00471f80(iVar1,*(undefined4 *)(iVar1 + 4),(int *)&local_24);
  FUN_004721f0((void *)((int)this + 4),1);
  *(undefined4 **)(iVar1 + 4) = puVar2;
  *(undefined4 **)puVar2[1] = puVar2;
  FUN_00435a00((int *)&local_24);
  return;
}

// ===== 0x4727d0  FUN_004727d0  (241 байт)
void __thiscall
FUN_004727d0(void *this,int *param_1,undefined4 *param_2,undefined4 param_3,undefined4 *param_4,
            undefined4 param_5)

{
  int iVar1;
  undefined4 *puVar2;
  int *local_24;
  int *local_20;
  int *local_1c;
  undefined4 local_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  local_24 = (int *)0x0;
  local_20 = (int *)0x0;
  local_1c = (int *)0x0;
  local_18 = 0;
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
    if (local_20 != (int *)0x0) {
      (**(code **)(*local_20 + 4))();
    }
  }
  local_20 = param_2;
  if (param_4 != (undefined4 *)0x0) {
    (**(code **)*param_4)();
  }
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  local_1c = param_4;
  if (param_1 != (int *)0x0) {
    (**(code **)*param_1)();
  }
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  iVar1 = *(int *)((int)this + 8);
  local_24 = param_1;
  uStack_10 = param_5;
  uStack_14 = param_3;
  puVar2 = FUN_00471f80(iVar1,*(undefined4 *)(iVar1 + 4),(int *)&local_24);
  FUN_004721f0((void *)((int)this + 4),1);
  *(undefined4 **)(iVar1 + 4) = puVar2;
  *(undefined4 **)puVar2[1] = puVar2;
  FUN_00435a00((int *)&local_24);
  return;
}

// ===== 0x4728d0  ScriptQueue::sendBehavior  (230 байт)  [medium: ставит в очередь (цель, поведение, от кого, кому)]
void __thiscall ScriptQueue::sendBehavior(void *this,int *param_1,undefined4 *param_2,undefined4 *param_3)

{
  int *local_24;
  int *local_20;
  int *local_1c;
  int *local_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  local_24 = (int *)0x0;
  local_20 = (int *)0x0;
  local_1c = (int *)0x0;
  local_18 = (int *)0x0;
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
    if (local_20 != (int *)0x0) {
      (**(code **)(*local_20 + 4))();
    }
  }
  local_20 = param_2;
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
  }
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  local_1c = param_2;
  if (param_1 != (int *)0x0) {
    (**(code **)*param_1)();
  }
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  local_24 = param_1;
  if (param_3 != (undefined4 *)0x0) {
    (**(code **)*param_3)();
  }
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  local_18 = param_3;
  uStack_14 = 0;
  uStack_10 = 0;
  FUN_00472350(this,(int *)&local_24);
  FUN_00435a00((int *)&local_24);
  return;
}

// ===== 0x4729c0  FUN_004729c0  (186 байт)
void __thiscall FUN_004729c0(void *this,int *param_1,int param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  int *local_18;
  int local_14;
  undefined4 local_10;
  
  puVar2 = (undefined4 *)0x0;
  local_18 = (int *)0x0;
  local_4._0_1_ = 1;
  local_4._1_3_ = 0;
  local_14 = param_2;
  if (param_1 != (int *)0x0) {
    (**(code **)*param_1)();
  }
  local_10 = param_3;
  local_18 = param_1;
  if (*(undefined4 **)((int)this + 0x14) != (undefined4 *)0x0) {
    puVar2 = (undefined4 *)**(undefined4 **)((int)this + 0x14);
  }
  for (; (puVar2 != *(undefined4 **)((int)this + 0x14) && ((int)puVar2[3] < param_2));
      puVar2 = (undefined4 *)*puVar2) {
  }
  puVar1 = FUN_00472010(puVar2,puVar2[1],(int *)&local_18);
  FUN_004722a0((void *)((int)this + 0x10),1);
  puVar2[1] = puVar1;
  *(undefined4 **)puVar1[1] = puVar1;
  if (param_1 != (int *)0x0) {
    (**(code **)(*param_1 + 4))();
  }
  return;
}

// ===== 0x472a80  FUN_00472a80  (91 байт)
void __fastcall FUN_00472a80(int param_1)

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

// ===== 0x472ae0  FUN_00472ae0  (68 байт)
void FUN_00472ae0(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0xd0))();
  return;
}

// ===== 0x472b30  FUN_00472b30  (162 байт)
undefined4 * __thiscall
FUN_00472b30(void *this,undefined4 *param_1,undefined4 *param_2,undefined1 param_3,
            undefined1 param_4)

{
  
  *(undefined1 *)((int)this + 4) = 1;
  *(undefined4 *)((int)this + 8) = 3;
  *(undefined ***)this = &PTR_LAB_004e5278;
  *(undefined4 *)((int)this + 0xc) = 0;
  *(undefined4 *)((int)this + 0x10) = 0;
  *(undefined1 *)((int)this + 0x15) = param_4;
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
  *(undefined1 *)((int)this + 0x16) = param_3;
  *(undefined1 *)((int)this + 0x14) = 0;
  return this;
}

// ===== 0x472be0  FUN_00472be0  (77 байт)
undefined4 * __thiscall
FUN_00472be0(void *this,undefined4 *param_1,undefined4 *param_2,undefined1 *param_3,
            undefined1 *param_4)

{
  FUN_00472b30(this,(undefined4 *)*param_1,(undefined4 *)*param_2,*param_3,*param_4);
  *(undefined ***)this = &PTR_FUN_004e529c;
  *(undefined4 *)((int)this + 0x18) = 0;
  return this;
}

// ===== 0x472c30  FUN_00472c30  (122 байт)
undefined4 * __thiscall
FUN_00472c30(void *this,undefined4 *param_1,undefined4 *param_2,undefined1 *param_3,
            undefined1 *param_4)

{
  void *this_00;
  undefined4 *puVar1;
  
  this_00 = operator_new(0x1c);
  if (this_00 == (void *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1 = FUN_00472be0(this_00,param_1,param_2,param_3,param_4);
  }
  *(undefined4 **)this = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return this;
}

// ===== 0x472cb0  FUN_00472cb0  (259 байт)
void FUN_00472cb0(int *param_1)

{
  int *piVar1;
  int *piVar2;
  int *unaff_EBP;
  undefined4 uStackY_30;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  piVar1 = operator_new(0xc);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    piVar1[1] = 0;
    *piVar1 = (int)&PTR_FUN_004e5290;
    piVar1[2] = 0;
  }
  local_18 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 2;
  local_14 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  if ((int *)piVar1[1] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[1] + 4))();
  }
  local_10 = &stack0xffffffd8;
  piVar1[1] = 0;
  local_4._0_1_ = 5;
  uStackY_30 = 0x472d53;
  piVar2 = FUN_0042d7b0(param_1,(int *)&local_18);
  (**(code **)(*(int *)*piVar2 + 8))();
  if (unaff_EBP != (int *)0x0) {
    (**(code **)(*unaff_EBP + 4))();
  }
  param_1[0xe] = 0;
  local_14 = &uStackY_30;
  uStackY_30 = STR_normal;
  (**(code **)(*param_1 + 0x20))();
  local_10 = (undefined1 *)CONCAT31(local_10._1_3_,1);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x472dc0  FUN_00472dc0  (135 байт)
int * __cdecl FUN_00472dc0(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_10;
  
  piVar2 = FUN_00472c30(&local_10,(undefined4 *)&stack0x00000008,(undefined4 *)&stack0x0000000c,
                        &stack0x00000010,&stack0x00000014);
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

// ===== 0x472e50  FUN_00472e50  (37 байт)
void __fastcall FUN_00472e50(void *param_1)

{
  *(int *)((int)param_1 + 0x18) = *(int *)((int)param_1 + 0x18) + -1;
  if ((*(int *)((int)param_1 + 0x18) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_00472a80((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x472e80  FUN_00472e80  (5 байт)
void __fastcall thunk_FUN_00472a80(int param_1)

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

// ===== 0x472e90  FUN_00472e90  (402 байт)
uint __thiscall FUN_00472e90(void *this,int *param_1,void *param_2)

{
  int *piVar1;
  int *piVar2;
  uint uVar3;
  undefined4 uVar4;
  int *unaff_EBP;
  int *local_18;
  int *piStack_14;
  undefined1 *local_10;
  
  if (*(char *)((int)this + 0x14) == '\0') {
    *(uint *)((int)param_2 + 0x38) = (uint)(*(char *)((int)this + 0x16) != '\0');
    if (*(char *)((int)this + 0x16) != '\0') {
      local_18 = (int *)&stack0xffffffd4;
      (**(code **)(*param_1 + 0x20))();
    }
    local_18 = (int *)&stack0xffffffd0;
    FUN_00444d30(param_2,*(int **)((int)this + 0xc),param_1,'\x01');
    piVar1 = operator_new(0xc);
    if (piVar1 == (int *)0x0) {
      piVar1 = (int *)0x0;
    }
    else {
      piVar1[1] = 0;
      *piVar1 = (int)&PTR_FUN_004e5290;
      piVar1[2] = 0;
    }
    local_18 = piVar1;
    if (piVar1 != (int *)0x0) {
      (**(code **)*piVar1)();
    }
    local_4._0_1_ = 2;
    piStack_14 = piVar1;
    if (piVar1 != (int *)0x0) {
      (**(code **)*piVar1)();
    }
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 4))();
    }
    if (*(undefined4 **)((int)this + 0x10) != (undefined4 *)0x0) {
      (**(code **)**(undefined4 **)((int)this + 0x10))();
    }
    if ((int *)piVar1[1] != (int *)0x0) {
      (**(code **)(*(int *)piVar1[1] + 4))();
    }
    local_10 = &stack0xffffffd8;
    piVar1[1] = *(int *)((int)this + 0x10);
    local_4._0_1_ = 5;
    piVar2 = FUN_0042d7b0(param_1,(int *)&local_18);
    uVar3 = (**(code **)(*(int *)*piVar2 + 8))();
    puStack_8._0_1_ = 4;
    if (unaff_EBP != (int *)0x0) {
      uVar3 = (**(code **)(*unaff_EBP + 4))();
    }
    *(undefined1 *)((int)this + 0x14) = 1;
    if (piVar1 != (int *)0x0) {
      uVar3 = (**(code **)(*piVar1 + 4))();
    }
    return uVar3 & 0xffffff00;
  }
  local_10 = &stack0xffffffd4;
  uVar4 = FUN_00472cb0(param_1);
  return CONCAT31((int3)((uint)uVar4 >> 8),1);
}

// ===== 0x473030  FUN_00473030  (328 байт)
void __thiscall FUN_00473030(void *this,undefined4 *param_1,int *param_2)

{
  int *piVar1;
  int *piVar2;
  int *unaff_ESI;
  int *local_18;
  int *local_14;
  undefined1 *puStack_10;
  
  local_18 = (int *)&stack0xffffffd8;
  FUN_00472cb0(param_2);
  if (*(char *)((int)this + 0x15) != '\0') {
    piVar1 = operator_new(0x14);
    if (piVar1 == (int *)0x0) {
      piVar1 = (int *)0x0;
    }
    else {
      piVar1[1] = 0;
      *piVar1 = (int)&PTR_FUN_004e7a08;
      piVar1[4] = 0;
    }
    local_18 = piVar1;
    if (piVar1 != (int *)0x0) {
      (**(code **)*piVar1)();
    }
    local_4._0_1_ = 2;
    local_14 = piVar1;
    if (piVar1 != (int *)0x0) {
      (**(code **)*piVar1)();
    }
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 4))();
    }
    if (STR_sfx_illegal_wav != (undefined4 *)0x0) {
      (**(code **)*STR_sfx_illegal_wav)();
    }
    if ((int *)piVar1[1] != (int *)0x0) {
      (**(code **)(*(int *)piVar1[1] + 4))();
    }
    piVar1[1] = (int)STR_sfx_illegal_wav;
    puStack_10 = &stack0xffffffdc;
    piVar1[3] = 0x3f000000;
    piVar1[2] = 0x3f800000;
    local_4._0_1_ = 5;
    piVar2 = FUN_0042d7b0(param_2,(int *)&local_18);
    (**(code **)(*(int *)*piVar2 + 8))();
    puStack_8._0_1_ = 4;
    if (unaff_ESI != (int *)0x0) {
      (**(code **)(*unaff_ESI + 4))();
    }
    (**(code **)(*piVar1 + 4))();
  }
  *param_1 = 0;
  return;
}

// ===== 0x473180  FUN_00473180  (121 байт)
undefined4 * __thiscall FUN_00473180(void *this,undefined4 *param_1)

{
  
  *(undefined1 *)((int)this + 4) = 1;
  *(undefined4 *)((int)this + 8) = 3;
  *(undefined ***)this = &PTR_LAB_004e52b4;
  *(undefined4 *)((int)this + 0xc) = 0;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0xc) + 4))();
  }
  *(undefined4 **)((int)this + 0xc) = param_1;
  *(undefined1 *)((int)this + 0x10) = 0;
  return this;
}

// ===== 0x473200  FUN_00473200  (57 байт)
void FUN_00473200(undefined4 *param_1)

{
  *param_1 = 0;
  return;
}

// ===== 0x473240  FUN_00473240  (136 байт)
undefined4 * __thiscall FUN_00473240(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x18);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00473180(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004e52cc;
    this_00[5] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x4732d0  Level::lookAt  (955 байт)  [medium: играет sfx/illegal.wav, если Вуди нельзя осмотреть; слова lookat, lookat_inv]
uint __thiscall Level::lookAt(void *this,void *param_1,void *param_2)

{
  int iVar1;
  bool bVar2;
  int *piVar3;
  uint uVar4;
  undefined3 extraout_var;
  undefined4 uVar5;
  int *piVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  int *piStack_2c;
  int *piStack_28;
  int *local_24;
  int *local_20;
  int *piStack_1c;
  int *local_18;
  int *piStack_14;
  int *local_10;
  
  if (*(char *)((int)this + 0x10) == '\0') {
    puVar7 = *(undefined4 **)((int)this + 0xc);
    local_4._0_1_ = 2;
    local_4._1_3_ = 0;
    local_18 = (int *)&stack0xffffffc0;
    piVar3 = FUN_00418130(param_1,(int *)&local_20);
    local_4._0_1_ = 4;
    FUN_00448bf0((void *)*piVar3,&local_24,puVar7);
    local_4._0_1_ = 6;
    if (local_20 != (int *)0x0) {
      (**(code **)(*local_20 + 4))();
    }
    local_20 = (int *)0x0;
    if (local_24 != (int *)0x0) {
      uVar4 = FUN_0043c2b0(local_24,0x20);
      if (uVar4 == 0) {
        local_18 = (int *)&stack0xffffffc0;
        local_4._0_1_ = 7;
        puVar7 = STR_woody;
        piVar3 = FUN_00418130(param_2,(int *)&piStack_1c);
        local_18 = (int *)&stack0xffffffbc;
        local_4._0_1_ = 9;
        bVar2 = wstring_equals((undefined4 *)*piVar3,puVar7);
        uVar5 = CONCAT31(extraout_var,bVar2);
        local_4._0_1_ = 6;
        if (piStack_1c != (int *)0x0) {
          uVar5 = (**(code **)(*piStack_1c + 4))();
        }
        if (bVar2) {
          piVar3 = FUN_00409820(&piStack_2c);
          piVar3 = (int *)*piVar3;
          local_4._0_1_ = 10;
          local_18 = piVar3;
          if (piVar3 != (int *)0x0) {
            (**(code **)*piVar3)();
          }
          local_4._0_1_ = 0xc;
          if (piStack_2c != (int *)0x0) {
            (**(code **)(*piStack_2c + 4))();
          }
          piStack_2c = (int *)0x0;
          FUN_0045f670(piVar3 + 1,&STR_sfx_illegal_wav);
          piStack_14 = (int *)&stack0xffffffc0;
          piVar3[3] = 0x3f000000;
          piVar3[2] = 0x3f800000;
          local_4._0_1_ = 0xd;
          piVar6 = FUN_0042d7b0(param_1,(int *)&piStack_1c);
          local_4._0_1_ = 0xf;
          (**(code **)(*(int *)*piVar6 + 8))();
          puStack_8._0_1_ = 0xc;
          if (local_20 != (int *)0x0) {
            (**(code **)(*local_20 + 4))();
          }
          uVar5 = (**(code **)(*piVar3 + 4))();
        }
        if (local_24 != (int *)0x0) {
          uVar5 = (**(code **)(*local_24 + 4))();
        }
        goto LAB_00473674;
      }
    }
    piStack_2c = (int *)0x0;
    piVar3 = FUN_00444ad0(param_2,(int *)&piStack_1c);
    iVar1 = *piVar3;
    if (piStack_1c != (int *)0x0) {
      (**(code **)(*piStack_1c + 4))();
    }
    if (iVar1 == 0) {
      piVar3 = STR_lookat;
      if (STR_lookat != (int *)0x0) {
        (**(code **)*STR_lookat)();
        piVar3 = STR_lookat;
      }
    }
    else {
      piVar3 = STR_lookat_inv;
      if (STR_lookat_inv != (int *)0x0) {
        (**(code **)*STR_lookat_inv)();
        piVar3 = STR_lookat_inv;
      }
    }
    piStack_14 = (int *)&stack0xffffffb8;
    puVar7 = *(undefined4 **)((int)this + 0xc);
    local_18 = (int *)&stack0xffffffb4;
    local_10 = (int *)&stack0xffffffb0;
    local_4._0_1_ = 0x13;
    puVar8 = STR_description;
    piStack_2c = piVar3;
    piVar6 = FUN_00418130(param_2,(int *)&piStack_1c);
    local_10 = (int *)&stack0xffffffac;
    local_4._0_1_ = 0x15;
    FUN_00478120(&piStack_28,(int *)*piVar6,piVar3,puVar7,puVar8);
    if (piStack_1c != (int *)0x0) {
      (**(code **)(*piStack_1c + 4))();
    }
    local_10 = (int *)&stack0xffffffb8;
    piStack_1c = (int *)0x0;
    FUN_00444d30(param_2,piStack_28,param_1,'\0');
    *(undefined1 *)((int)this + 0x10) = 1;
    piVar3 = operator_new(0xc);
    if (piVar3 == (int *)0x0) {
      piVar3 = (int *)0x0;
    }
    else {
      piVar3[1] = 0;
      *piVar3 = (int)&PTR_FUN_004e5290;
      piVar3[2] = 0;
    }
    local_10 = piVar3;
    if (piVar3 != (int *)0x0) {
      (**(code **)*piVar3)();
    }
    local_4._0_1_ = 0x18;
    piStack_14 = piVar3;
    if (piVar3 != (int *)0x0) {
      (**(code **)*piVar3)();
    }
    if (piVar3 != (int *)0x0) {
      (**(code **)(*piVar3 + 4))();
    }
    if ((int *)piVar3[1] != (int *)0x0) {
      (**(code **)(*(int *)piVar3[1] + 4))();
    }
    local_10 = (int *)&stack0xffffffc0;
    piVar3[1] = 0;
    local_4._0_1_ = 0x1b;
    piVar6 = FUN_0042d7b0(param_1,(int *)&local_18);
    local_4._0_1_ = 0x1d;
    uVar4 = (**(code **)(*(int *)*piVar6 + 8))();
    local_4._0_1_ = 0x1a;
    if (local_18 != (int *)0x0) {
      uVar4 = (**(code **)(*local_18 + 4))();
    }
    local_4._0_1_ = 0x17;
    if (piVar3 != (int *)0x0) {
      uVar4 = (**(code **)(*piVar3 + 4))();
    }
    local_4._0_1_ = 0x10;
    if (piStack_28 != (int *)0x0) {
      uVar4 = (**(code **)(*piStack_28 + 4))();
    }
    piStack_28 = (int *)0x0;
    local_4._0_1_ = 6;
    if (piStack_2c != (int *)0x0) {
      uVar4 = (**(code **)(*piStack_2c + 4))();
    }
    if (local_24 != (int *)0x0) {
      uVar4 = (**(code **)(*local_24 + 4))();
    }
    uVar4 = uVar4 & 0xffffff00;
  }
  else {
    local_10 = (int *)&stack0xffffffbc;
    uVar5 = (**(code **)(*(int *)this + 0xc))();
    if (local_18 != (int *)0x0) {
      uVar5 = (**(code **)(*local_18 + 4))();
    }
LAB_00473674:
    uVar4 = CONCAT31((int3)((uint)uVar5 >> 8),1);
  }
  return uVar4;
}

// ===== 0x473690  FUN_00473690  (120 байт)
int * __cdecl FUN_00473690(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_10;
  
  piVar2 = FUN_00473240(&local_10,(undefined4 *)&stack0x00000008);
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

// ===== 0x473710  FUN_00473710  (37 байт)
void __fastcall FUN_00473710(void *param_1)

{
  *(int *)((int)param_1 + 0x14) = *(int *)((int)param_1 + 0x14) + -1;
  if ((*(int *)((int)param_1 + 0x14) == 0) && (param_1 != (void *)0x0)) {
    FUN_00475460((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x473740  FUN_00473740  (91 байт)
void __fastcall FUN_00473740(int param_1)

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

// ===== 0x4737a0  FUN_004737a0  (144 байт)
undefined4 * __thiscall FUN_004737a0(void *this,undefined4 *param_1,undefined4 *param_2)

{
  
  *(undefined1 *)((int)this + 4) = 0;
  *(undefined4 *)((int)this + 8) = 2;
  *(undefined ***)this = &PTR_LAB_004e52e4;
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
  return this;
}

// ===== 0x473830  FUN_00473830  (555 байт)
uint __thiscall FUN_00473830(void *this,void *param_1,void *param_2)

{
  int iVar1;
  int *piVar2;
  uint uVar3;
  int *piVar4;
  int *piStack_20;
  int *local_1c;
  int *local_18;
  int *local_14;
  int *piStack_10;
  
  FUN_00418130(param_1,(int *)&local_1c);
  piVar4 = *(int **)((int)this + 0xc);
  local_4._0_1_ = 2;
  local_14 = piVar4;
  if (piVar4 != (int *)0x0) {
    (**(code **)*piVar4)();
  }
  piVar2 = FUN_00444ad0(param_2,(int *)&local_18);
  iVar1 = *piVar2;
  if (local_18 != (int *)0x0) {
    piVar2 = (int *)(**(code **)(*local_18 + 4))();
  }
  if (iVar1 == 0) {
    piStack_10 = (int *)&stack0xffffffcc;
    FUN_00448bf0(local_1c,&piStack_20,*(undefined4 **)((int)this + 0xc));
    if ((*(int *)((int)this + 0x10) != 0) &&
       ((piStack_20 == (int *)0x0 || (uVar3 = FUN_0043c2b0(piStack_20,0x20), uVar3 == 0)))) {
      if (*(undefined4 **)((int)this + 0x10) != (undefined4 *)0x0) {
        (**(code **)**(undefined4 **)((int)this + 0x10))();
      }
      if (piVar4 != (int *)0x0) {
        (**(code **)(*piVar4 + 4))();
      }
      piVar4 = *(int **)((int)this + 0x10);
      piStack_10 = (int *)&stack0xffffffcc;
      local_14 = piVar4;
      piVar2 = FUN_00448bf0(local_1c,&piStack_10,piVar4);
      if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar2)();
      }
      if (piStack_20 != (int *)0x0) {
        (**(code **)(*piStack_20 + 4))();
      }
      piStack_20 = (int *)*piVar2;
      if (piStack_10 != (int *)0x0) {
        (**(code **)(*piStack_10 + 4))();
      }
    }
    uVar3 = FUN_0043c2b0(piStack_20,0x140);
    if (uVar3 != 0) {
      FUN_0043c280(param_2,4,'\x01');
    }
    piStack_10 = (int *)&stack0xffffffcc;
    FUN_00444a70(param_2,piVar4);
    piStack_10 = (int *)&stack0xffffffc0;
    FUN_00477f60(&local_18,piVar4,STR_enter);
    piStack_10 = (int *)&stack0xffffffc4;
    local_4._0_1_ = 6;
    uVar3 = FUN_00444d30(param_2,local_18,param_1,'\x01');
    local_4._0_1_ = 4;
    if (local_18 != (int *)0x0) {
      uVar3 = (**(code **)(*local_18 + 4))();
    }
    local_18 = (int *)0x0;
    local_4._0_1_ = 3;
    if (piStack_20 != (int *)0x0) {
      uVar3 = (**(code **)(*piStack_20 + 4))();
    }
    piStack_20 = (int *)0x0;
    local_4._0_1_ = 2;
    if (piVar4 != (int *)0x0) {
      uVar3 = (**(code **)(*piVar4 + 4))();
    }
    if (local_1c != (int *)0x0) {
      uVar3 = (**(code **)(*local_1c + 4))();
    }
    return uVar3 & 0xffffff00;
  }
  local_4._0_1_ = 2;
  if (piVar4 != (int *)0x0) {
    piVar2 = (int *)(**(code **)(*piVar4 + 4))();
  }
  if (local_1c != (int *)0x0) {
    piVar2 = (int *)(**(code **)(*local_1c + 4))();
  }
  return CONCAT31((int3)((uint)piVar2 >> 8),1);
}

// ===== 0x473a60  FUN_00473a60  (117 байт)
undefined4 * __thiscall FUN_00473a60(void *this,undefined4 *param_1)

{
  
  *(undefined1 *)((int)this + 4) = 0;
  *(undefined4 *)((int)this + 8) = 2;
  *(undefined ***)this = &PTR_LAB_004e52fc;
  *(undefined4 *)((int)this + 0xc) = 0;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0xc) + 4))();
  }
  *(undefined4 **)((int)this + 0xc) = param_1;
  return this;
}

// ===== 0x473ae0  FUN_00473ae0  (526 байт)
uint __thiscall FUN_00473ae0(void *this,void *param_1,void *param_2)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  undefined4 *puVar4;
  uint uVar5;
  undefined4 uVar6;
  char cVar7;
  int *local_2c;
  int *piStack_28;
  int *piStack_24;
  int *local_20;
  int *local_1c;
  undefined1 *puStack_18;
  int aiStack_14 [2];
  
  piVar2 = FUN_00444ad0(param_2,(int *)&local_20);
  iVar1 = *piVar2;
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
  }
  if (iVar1 == 0) {
    uVar6 = FUN_0043c280(param_2,4,'\0');
    uVar5 = CONCAT31((int3)((uint)uVar6 >> 8),1);
  }
  else {
    local_1c = (int *)&stack0xffffffc0;
    puVar4 = *(undefined4 **)((int)this + 0xc);
    local_4._0_1_ = 2;
    piVar2 = FUN_00418130(param_1,(int *)&local_2c);
    local_4._0_1_ = 4;
    FUN_00448bf0((void *)*piVar2,&local_20,puVar4);
    local_4._0_1_ = 6;
    if (local_2c != (int *)0x0) {
      (**(code **)(*local_2c + 4))();
    }
    local_1c = (int *)&stack0xffffffc0;
    local_2c = (int *)0x0;
    FUN_00444a70(param_2,(undefined4 *)0x0);
    piVar2 = FUN_00413f70((int *)&local_1c,(short *)&DAT_4e5314);
    piVar2 = (int *)*piVar2;
    puStack_18 = &stack0xffffffc0;
    local_4._0_1_ = 8;
    piVar3 = FUN_00418130(param_2,(int *)&piStack_24);
    puStack_18 = &stack0xffffffbc;
    local_4._0_1_ = 10;
    puVar4 = FUN_004449d0(&piStack_28,(int *)*piVar3,piVar2);
    puStack_18 = &stack0xffffffc0;
    local_4._0_1_ = 0xb;
    FUN_00445aa0(local_20,aiStack_14,(undefined4 *)*puVar4);
    local_4._0_1_ = 10;
    if (piStack_28 != (int *)0x0) {
      (**(code **)(*piStack_28 + 4))();
    }
    piStack_28 = (int *)0x0;
    local_4._0_1_ = 7;
    if (piStack_24 != (int *)0x0) {
      (**(code **)(*piStack_24 + 4))();
    }
    piStack_24 = (int *)0x0;
    local_4._0_1_ = 6;
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
    puStack_18 = &stack0xffffffbc;
    FUN_00437550(param_2,aiStack_14);
    cVar7 = '\x01';
    puStack_18 = &stack0xffffffbc;
    local_4._0_1_ = 0xc;
    piStack_24 = (int *)&stack0xffffffac;
    puVar4 = FUN_00477f60(&local_1c,*(int **)((int)this + 0xc),STR_leave);
    puStack_18 = &stack0xffffffb8;
    local_4._0_1_ = 0xe;
    uVar5 = FUN_00444d30(param_2,(int *)*puVar4,param_1,cVar7);
    local_4._0_1_ = 6;
    if (local_1c != (int *)0x0) {
      uVar5 = (**(code **)(*local_1c + 4))();
    }
    if (local_20 != (int *)0x0) {
      uVar5 = (**(code **)(*local_20 + 4))();
    }
    uVar5 = uVar5 & 0xffffff00;
  }
  return uVar5;
}

// ===== 0x473cf0  FUN_00473cf0  (151 байт)
undefined4 * __thiscall FUN_00473cf0(void *this,undefined4 *param_1,undefined4 *param_2)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x18);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_004737a0(this_00,(undefined4 *)*param_1,(undefined4 *)*param_2);
    *this_00 = &PTR_FUN_004e531c;
    this_00[5] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x473d90  FUN_00473d90  (136 байт)
undefined4 * __thiscall FUN_00473d90(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x14);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00473a60(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004e5334;
    this_00[4] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x473e20  FUN_00473e20  (125 байт)
int * __cdecl FUN_00473e20(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_10;
  
  piVar2 = FUN_00473cf0(&local_10,(undefined4 *)&stack0x00000008,(undefined4 *)&stack0x0000000c);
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

// ===== 0x473ea0  FUN_00473ea0  (120 байт)
int * __cdecl FUN_00473ea0(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_10;
  
  piVar2 = FUN_00473d90(&local_10,(undefined4 *)&stack0x00000008);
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

// ===== 0x473f20  FUN_00473f20  (37 байт)
void __fastcall FUN_00473f20(void *param_1)

{
  *(int *)((int)param_1 + 0x14) = *(int *)((int)param_1 + 0x14) + -1;
  if ((*(int *)((int)param_1 + 0x14) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_00473740((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x473f50  FUN_00473f50  (5 байт)
void __fastcall thunk_FUN_00473740(int param_1)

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

// ===== 0x473f60  FUN_00473f60  (10 байт)
void __thiscall FUN_00473f60(void *this,undefined4 param_1)

{
  *(undefined4 *)((int)this + 0x20) = param_1;
  return;
}

// ===== 0x473f70  FUN_00473f70  (134 байт)
void __fastcall FUN_00473f70(int param_1)

{
  
  if (*(int **)(param_1 + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x18) + 4))();
  }
  *(undefined4 *)(param_1 + 0x18) = 0;
  local_4._0_1_ = 1;
  if (*(int **)(param_1 + 0x14) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x14) + 4))();
  }
  *(undefined4 *)(param_1 + 0x14) = 0;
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

// ===== 0x474000  FUN_00474000  (68 байт)
void FUN_00474000(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x8c))();
  return;
}

// ===== 0x474050  FUN_00474050  (209 байт)
undefined4 * __thiscall
FUN_00474050(void *this,undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  
  *(undefined1 *)((int)this + 4) = 0;
  *(undefined4 *)((int)this + 8) = 2;
  *(undefined ***)this = &PTR_LAB_004e534c;
  *(undefined4 *)((int)this + 0xc) = 0;
  *(undefined4 *)((int)this + 0x10) = 0;
  *(undefined4 *)((int)this + 0x14) = 0;
  *(undefined4 *)((int)this + 0x18) = 0;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 0x14) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x14) + 4))();
  }
  *(undefined4 **)((int)this + 0x14) = param_1;
  if (*(int **)((int)this + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x18) + 4))();
  }
  *(undefined4 *)((int)this + 0x18) = 0;
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
  }
  if (*(int **)((int)this + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0xc) + 4))();
  }
  *(undefined4 **)((int)this + 0xc) = param_2;
  if (param_3 != (undefined4 *)0x0) {
    (**(code **)*param_3)();
  }
  if (*(int **)((int)this + 0x10) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x10) + 4))();
  }
  *(undefined4 **)((int)this + 0x10) = param_3;
  *(undefined1 *)((int)this + 0x25) = 0;
  *(undefined1 *)((int)this + 0x26) = 0;
  *(undefined4 *)((int)this + 0x1c) = 0;
  *(undefined4 *)((int)this + 0x20) = 0;
  *(undefined1 *)((int)this + 0x24) = 0;
  return this;
}

// ===== 0x474130  FUN_00474130  (85 байт)
void __thiscall FUN_00474130(void *this,undefined4 *param_1)

{
  
  *(undefined1 *)((int)this + 0x24) = 1;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x18) + 4))();
  }
  *(undefined4 **)((int)this + 0x18) = param_1;
  return;
}

// ===== 0x474190  FUN_00474190  (76 байт)
undefined4 * __thiscall
FUN_00474190(void *this,undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  FUN_00474050(this,(undefined4 *)*param_1,(undefined4 *)*param_2,(undefined4 *)*param_3);
  *(undefined ***)this = &PTR_FUN_004e5370;
  *(undefined4 *)((int)this + 0x28) = 0;
  return this;
}

// ===== 0x4741e0  FUN_004741e0  (746 байт)
void __thiscall FUN_004741e0(void *this,void *param_1,void *param_2,void *param_3,void *param_4)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  undefined4 *puVar4;
  int *local_24;
  int *local_20;
  int *local_1c;
  int *piStack_18;
  int aiStack_14 [2];
  
  *(undefined1 *)((int)this + 0x25) = 1;
  FUN_0043c280(param_3,8,'\x01');
  FUN_0043c280(param_4,8,'\x01');
  local_1c = (int *)&stack0xffffffc4;
  puVar4 = *(undefined4 **)((int)this + 0x14);
  local_4._0_1_ = 4;
  piVar2 = FUN_00418130(param_1,(int *)&local_20);
  local_4._0_1_ = 6;
  piVar2 = FUN_00448d70((void *)*piVar2,(int *)&local_24,puVar4);
  local_1c = (int *)&stack0xffffffc4;
  local_4._0_1_ = 7;
  FUN_00444f80(param_2,(undefined4 *)*piVar2);
  local_4._0_1_ = 6;
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  local_24 = (int *)0x0;
  local_4._0_1_ = 3;
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
  }
  piVar2 = FUN_00444b00(param_2,(int *)&local_20);
  iVar1 = *piVar2;
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
  }
  if (iVar1 != 0) {
    piVar2 = FUN_00444b00(param_2,(int *)&local_20);
    local_1c = (int *)&stack0xffffffc4;
    local_4._0_1_ = 8;
    FUN_00444fe0(param_2,(undefined4 *)*piVar2);
    local_4._0_1_ = 3;
    if (local_20 != (int *)0x0) {
      (**(code **)(*local_20 + 4))();
    }
  }
  local_1c = (int *)&stack0xffffffc0;
  FUN_00437970(param_1,param_2,(undefined4 *)0x0);
  piVar2 = FUN_00413f70((int *)&local_1c,(short *)&DAT_4e5314);
  piVar2 = (int *)*piVar2;
  piStack_18 = (int *)&stack0xffffffc4;
  local_4._0_1_ = 10;
  piVar3 = FUN_00418130(param_2,(int *)&local_20);
  piStack_18 = (int *)&stack0xffffffc0;
  local_4._0_1_ = 0xc;
  puVar4 = FUN_004449d0(&local_24,(int *)*piVar3,piVar2);
  piStack_18 = (int *)&stack0xffffffc4;
  local_4._0_1_ = 0xd;
  FUN_00445aa0(param_4,aiStack_14,(undefined4 *)*puVar4);
  local_4._0_1_ = 0xc;
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  local_24 = (int *)0x0;
  local_4._0_1_ = 9;
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
  }
  local_20 = (int *)0x0;
  local_4._0_1_ = 3;
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  piStack_18 = (int *)&stack0xffffffc0;
  FUN_00437550(param_2,aiStack_14);
  piStack_18 = (int *)&stack0xffffffb0;
  puVar4 = FUN_00478030(&local_20,*(int **)((int)this + 0xc),STR_enter,
                        *(int **)((int)this + 0x10),STR_leave);
  piVar2 = (int *)*puVar4;
  local_4._0_1_ = 0xe;
  piStack_18 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  local_4._0_1_ = 0xf;
  local_1c = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  local_4._0_1_ = 0x12;
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  local_4._0_1_ = 0x11;
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
  }
  local_20 = (int *)0x0;
  FUN_00473f60(piVar2,*(undefined4 *)((int)this + 0x20));
  piStack_18 = (int *)&stack0xffffffbc;
  FUN_00444d30(param_2,piVar2,param_1,'\x01');
  *(int *)((int)this + 0x1c) = *(int *)((int)param_1 + 0x54) - *(int *)((int)this + 0x20);
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  return;
}

// ===== 0x4744d0  FUN_004744d0  (50 байт)
undefined4 * __fastcall FUN_004744d0(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(8);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    *puVar1 = &PTR_FUN_004e5364;
    puVar1[1] = 0;
  }
  *param_1 = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x474510  FUN_00474510  (117 байт)
undefined4 * __thiscall
FUN_00474510(void *this,undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  void *this_00;
  undefined4 *puVar1;
  
  this_00 = operator_new(0x2c);
  if (this_00 == (void *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1 = FUN_00474190(this_00,param_1,param_2,param_3);
  }
  *(undefined4 **)this = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return this;
}

// ===== 0x474590  FUN_00474590  (1168 байт)
uint __thiscall FUN_00474590(void *this,int *param_1,void *param_2)

{
  bool bVar1;
  int *piVar2;
  undefined4 *puVar3;
  uint uVar4;
  undefined4 uVar5;
  wchar_t *pwVar6;
  int *piStack_2c;
  int *piStack_28;
  int *local_24;
  int *piStack_20;
  int *local_1c;
  int iStack_18;
  int *local_14;
  undefined1 *puStack_10;
  
  uStack_3 = 0;
  if (*(char *)((int)this + 0x24) == '\0') {
    FUN_00444b00(param_2,(int *)&local_24);
    if (local_24 != (int *)0x0) {
      piVar2 = FUN_00418130(local_24,(int *)&local_1c);
      local_14 = (int *)&stack0xffffffc0;
      FUN_00474130(this,(undefined4 *)*piVar2);
      if (local_1c != (int *)0x0) {
        (**(code **)(*local_1c + 4))();
      }
    }
    if (local_24 != (int *)0x0) {
      (**(code **)(*local_24 + 4))();
    }
  }
  local_14 = (int *)&stack0xffffffc0;
  puVar3 = *(undefined4 **)((int)this + 0x10);
  piVar2 = FUN_00418130(param_1,(int *)&local_24);
  FUN_00448bf0((void *)*piVar2,&piStack_28,puVar3);
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  local_14 = (int *)&stack0xffffffc0;
  puVar3 = *(undefined4 **)((int)this + 0xc);
  local_24 = (int *)0x0;
  piVar2 = FUN_00418130(param_1,(int *)&piStack_20);
  puVar3 = FUN_00448bf0((void *)*piVar2,&piStack_2c,puVar3);
  if (piStack_20 != (int *)0x0) {
    puVar3 = (undefined4 *)(**(code **)(*piStack_20 + 4))();
  }
  piStack_20 = (int *)0x0;
  if ((piStack_28 != (int *)0x0) && (piStack_2c != (int *)0x0)) {
    if (*(char *)((int)this + 0x25) != '\0') {
      puStack_10 = &stack0xffffffbc;
      bVar1 = wstring_equals(*(undefined4 **)((int)this + 0x14),STR_fro);
      if (bVar1) {
        puVar3 = (undefined4 *)(**(code **)(*param_1 + 0x1c))();
        puStack_10 = &stack0xffffffc0;
        bVar1 = FUN_00444920((undefined4 *)*puVar3);
        if (local_14 != (int *)0x0) {
          (**(code **)(*local_14 + 4))();
        }
        if (!bVar1) {
          param_1[0x20] = 1;
        }
      }
      puStack_10 = &stack0xffffffbc;
      FUN_00437970(param_1,param_2,*(undefined4 **)((int)this + 0x14));
      puStack_10 = &stack0xffffffc0;
      FUN_00444f80(param_2,(undefined4 *)0x0);
      puStack_10 = &stack0xffffffc0;
      FUN_00444fe0(param_2,(undefined4 *)0x0);
      FUN_0043c280(piStack_2c,8,'\0');
      uVar5 = FUN_0043c280(piStack_28,8,'\0');
      *(undefined1 *)((int)this + 4) = 1;
      if (piStack_2c != (int *)0x0) {
        uVar5 = (**(code **)(*piStack_2c + 4))();
      }
      piStack_2c = (int *)0x0;
      _local_4 = CONCAT31(uStack_3,1);
      if (piStack_28 != (int *)0x0) {
        uVar5 = (**(code **)(*piStack_28 + 4))();
      }
      return CONCAT31((int3)((uint)uVar5 >> 8),1);
    }
    puVar3 = STR_woody;
    local_14 = (int *)&stack0xffffffc0;
    piVar2 = FUN_00418130(param_2,(int *)&local_1c);
    local_14 = (int *)&stack0xffffffbc;
    bVar1 = wstring_equals((undefined4 *)*piVar2,puVar3);
    *(bool *)((int)this + 4) = bVar1;
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
    uVar4 = FUN_0043c2b0(piStack_2c,8);
    if (uVar4 == 0) {
      if (*(char *)((int)this + 0x26) == '\0') {
        pwVar6 = L"tutorial_1";
        puVar3 = (undefined4 *)(**(code **)(*param_1 + 0x1c))();
        local_14 = (int *)&stack0xffffffbc;
        bVar1 = FUN_00413840((undefined4 *)*puVar3,(ushort *)pwVar6);
        FUN_0044bb80((int *)&local_1c);
        if (!bVar1) {
          local_14 = (int *)&stack0xffffffbc;
          bVar1 = wstring_equals(*(undefined4 **)((int)this + 0x14),STR_fro);
          if (bVar1) {
            puVar3 = STR_woody;
            local_14 = (int *)&stack0xffffffc0;
            piVar2 = FUN_00418130(param_2,(int *)&local_1c);
            local_14 = (int *)&stack0xffffffbc;
            bVar1 = wstring_equals((undefined4 *)*piVar2,puVar3);
            FUN_0044bb80((int *)&local_1c);
            if (bVar1) {
              piVar2 = FUN_004744d0(&iStack_18);
              FUN_00409860(&local_1c,piVar2);
              FUN_0044bb80(&iStack_18);
              puStack_10 = &stack0xffffffc0;
              piVar2 = FUN_0042d7b0(param_1,(int *)&local_14);
              (**(code **)(*(int *)*piVar2 + 8))();
              FUN_0044bb80((int *)&local_14);
              *(undefined1 *)((int)this + 0x26) = 1;
              FUN_0044bb80((int *)&local_1c);
              FUN_0044bb80((int *)&piStack_2c);
              _local_4 = CONCAT31(uStack_3,1);
              puVar3 = (undefined4 *)FUN_0044bb80((int *)&piStack_28);
              goto LAB_004748e5;
            }
          }
        }
      }
      puStack_10 = &stack0xffffffb4;
      puVar3 = (undefined4 *)FUN_004741e0(this,param_1,param_2,piStack_2c,piStack_28);
    }
    else {
      puStack_10 = &stack0xffffffb8;
      puVar3 = (undefined4 *)FUN_004377f0(param_2,STR_ms3,0);
    }
  }
  if (piStack_2c != (int *)0x0) {
    puVar3 = (undefined4 *)(**(code **)(*piStack_2c + 4))();
  }
  piStack_2c = (int *)0x0;
  _local_4 = CONCAT31(uStack_3,1);
  if (piStack_28 != (int *)0x0) {
    puVar3 = (undefined4 *)(**(code **)(*piStack_28 + 4))();
  }
LAB_004748e5:
  return (uint)puVar3 & 0xffffff00;
}

// ===== 0x474a20  FUN_00474a20  (130 байт)
int * __cdecl FUN_00474a20(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_10;
  
  piVar2 = FUN_00474510(&local_10,(undefined4 *)&stack0x00000008,(undefined4 *)&stack0x0000000c,
                        (undefined4 *)&stack0x00000010);
  puVar1 = (undefined4 *)*piVar2;
  local_4._0_1_ = 4;
  *param_1 = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  return param_1;
}

// ===== 0x474ab0  FUN_00474ab0  (37 байт)
void __fastcall FUN_00474ab0(void *param_1)

{
  *(int *)((int)param_1 + 0x28) = *(int *)((int)param_1 + 0x28) + -1;
  if ((*(int *)((int)param_1 + 0x28) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_00473f70((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x474ae0  FUN_00474ae0  (5 байт)
void __fastcall thunk_FUN_00473f70(int param_1)

{
  int iStack_4;
  
  iStack_4 = 2;
  if (*(int **)(param_1 + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x18) + 4))();
  }
  *(undefined4 *)(param_1 + 0x18) = 0;
  iStack_4._0_1_ = 1;
  if (*(int **)(param_1 + 0x14) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x14) + 4))();
  }
  *(undefined4 *)(param_1 + 0x14) = 0;
  iStack_4 = (uint)iStack_4._1_3_ << 8;
  if (*(int **)(param_1 + 0x10) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x10) + 4))();
  }
  *(undefined4 *)(param_1 + 0x10) = 0;
  iStack_4 = 0xffffffff;
  if (*(int **)(param_1 + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0xc) + 4))();
  }
  *(undefined4 *)(param_1 + 0xc) = 0;
  return;
}

// ===== 0x474af0  FUN_00474af0  (1220 байт)
undefined4 * __thiscall FUN_00474af0(void *this,undefined4 *param_1,void *param_2,void *param_3)

{
  int *piVar1;
  int *piVar2;
  undefined4 uVar3;
  int *piVar4;
  int **ppiVar5;
  undefined4 *puVar6;
  int *piStack_64;
  int *piStack_60;
  int *piStack_5c;
  int *piStack_58;
  int *piStack_54;
  int *piStack_50;
  int *local_4c;
  int *piStack_48;
  int *local_44;
  int *piStack_40;
  undefined1 *puStack_3c;
  int aiStack_38 [9];
  int *apiStack_14 [2];
  
  local_44 = (int *)0x0;
  if (*(char *)((int)this + 0x25) != '\0') {
    piVar2 = *(int **)((int)this + 0x10);
    local_4c = piVar2;
    if (piVar2 != (int *)0x0) {
      (**(code **)*piVar2)();
    }
    if (*(undefined4 **)((int)this + 0xc) != (undefined4 *)0x0) {
      (**(code **)**(undefined4 **)((int)this + 0xc))();
    }
    if (*(int **)((int)this + 0x10) != (int *)0x0) {
      (**(code **)(**(int **)((int)this + 0x10) + 4))();
    }
    *(undefined4 *)((int)this + 0x10) = *(undefined4 *)((int)this + 0xc);
    if (piVar2 != (int *)0x0) {
      (**(code **)*piVar2)();
    }
    if (*(int **)((int)this + 0xc) != (int *)0x0) {
      (**(code **)(**(int **)((int)this + 0xc) + 4))();
    }
    *(int **)((int)this + 0xc) = piVar2;
    if (*(undefined4 **)((int)this + 0x14) != (undefined4 *)0x0) {
      (**(code **)**(undefined4 **)((int)this + 0x14))();
    }
    if (piVar2 != (int *)0x0) {
      (**(code **)(*piVar2 + 4))();
    }
    piVar2 = *(int **)((int)this + 0x14);
    local_4c = piVar2;
    if (*(undefined4 **)((int)this + 0x18) != (undefined4 *)0x0) {
      (**(code **)**(undefined4 **)((int)this + 0x18))();
    }
    if (*(int **)((int)this + 0x14) != (int *)0x0) {
      (**(code **)(**(int **)((int)this + 0x14) + 4))();
    }
    *(undefined4 *)((int)this + 0x14) = *(undefined4 *)((int)this + 0x18);
    if (piVar2 != (int *)0x0) {
      (**(code **)*piVar2)();
    }
    if (*(int **)((int)this + 0x18) != (int *)0x0) {
      (**(code **)(**(int **)((int)this + 0x18) + 4))();
    }
    local_44 = (int *)&stack0xffffff84;
    *(int **)((int)this + 0x18) = piVar2;
    puVar6 = *(undefined4 **)((int)this + 0x10);
    local_4._0_1_ = 3;
    piVar1 = FUN_00418130(param_2,(int *)&piStack_58);
    local_4._0_1_ = 5;
    FUN_00448bf0((void *)*piVar1,&piStack_64,puVar6);
    local_4._0_1_ = 7;
    if (piStack_58 != (int *)0x0) {
      (**(code **)(*piStack_58 + 4))();
    }
    local_44 = (int *)&stack0xffffff84;
    puVar6 = *(undefined4 **)((int)this + 0xc);
    piStack_58 = (int *)0x0;
    local_4._0_1_ = 8;
    piVar1 = FUN_00418130(param_2,(int *)&piStack_54);
    local_4._0_1_ = 10;
    FUN_00448bf0((void *)*piVar1,&piStack_60,puVar6);
    local_4._0_1_ = 0xc;
    if (piStack_54 != (int *)0x0) {
      (**(code **)(*piStack_54 + 4))();
    }
    piStack_54 = (int *)0x0;
    if ((piStack_60 != (int *)0x0) && (piStack_64 != (int *)0x0)) {
      FUN_0043c280(piStack_60,8,'\0');
      FUN_0043c280(piStack_64,8,'\0');
      *(undefined1 *)((int)this + 0x25) = 0;
      local_44 = (int *)&stack0xffffff7c;
      piVar2 = FUN_00474a20((int *)&piStack_50);
      piVar2 = (int *)*piVar2;
      local_4._0_1_ = 0xd;
      local_44 = piVar2;
      if (piVar2 != (int *)0x0) {
        (**(code **)*piVar2)();
      }
      local_4._0_1_ = 0xe;
      piStack_40 = piVar2;
      if (piVar2 != (int *)0x0) {
        (**(code **)*piVar2)();
      }
      local_4._0_1_ = 0x11;
      if (piVar2 != (int *)0x0) {
        (**(code **)(*piVar2 + 4))();
      }
      local_4._0_1_ = 0x10;
      if (piStack_50 != (int *)0x0) {
        (**(code **)(*piStack_50 + 4))();
      }
      local_44 = (int *)&stack0xffffff84;
      piStack_50 = (int *)0x0;
      FUN_00474130(piVar2,*(undefined4 **)((int)this + 0x18));
      puVar6 = *(undefined4 **)((int)this + 0x18);
      local_44 = (int *)&stack0xffffff84;
      local_4._0_1_ = 0x12;
      piVar1 = FUN_00418130(param_2,(int *)&piStack_48);
      local_4._0_1_ = 0x14;
      piVar1 = FUN_00448d70((void *)*piVar1,(int *)&piStack_5c,puVar6);
      local_44 = (int *)&stack0xffffff84;
      local_4._0_1_ = 0x15;
      FUN_00444fe0(param_3,(undefined4 *)*piVar1);
      local_4._0_1_ = 0x14;
      if (piStack_5c != (int *)0x0) {
        (**(code **)(*piStack_5c + 4))();
      }
      piStack_5c = (int *)0x0;
      local_4._0_1_ = 0x10;
      if (piStack_48 != (int *)0x0) {
        (**(code **)(*piStack_48 + 4))();
      }
      local_44 = *(int **)((int)param_2 + 0x54);
      aiStack_38[0] = 0;
      aiStack_38[1] = 0;
      aiStack_38[2] = 0;
      aiStack_38[3] = 0;
      aiStack_38[4] = 0;
      aiStack_38[5] = 0;
      aiStack_38[6] = 0;
      aiStack_38[7] = 0;
      local_4._0_1_ = 0x16;
      piStack_5c = (int *)0x0;
      piVar1 = FUN_00418130(param_3,(int *)&piStack_48);
      puStack_3c = &stack0xffffff80;
      local_4._0_1_ = 0x17;
      uVar3 = FUN_00445ba0(piStack_60,aiStack_38,STR_enter,(int *)*piVar1);
      local_4._0_1_ = 0x16;
      if (piStack_48 != (int *)0x0) {
        (**(code **)(*piStack_48 + 4))();
      }
      if ((char)uVar3 != '\0') {
        ppiVar5 = apiStack_14;
        if ((int)apiStack_14[0] < 1) {
          ppiVar5 = &piStack_5c;
        }
        piStack_5c = *ppiVar5;
      }
      piVar1 = FUN_00418130(param_3,(int *)&piStack_48);
      puStack_3c = &stack0xffffff80;
      local_4._0_1_ = 0x18;
      uVar3 = FUN_00445ba0(piStack_64,aiStack_38,STR_leave,(int *)*piVar1);
      if (piStack_48 != (int *)0x0) {
        (**(code **)(*piStack_48 + 4))();
      }
      piVar1 = piStack_5c;
      if ((char)uVar3 != '\0') {
        ppiVar5 = apiStack_14;
        if ((int)apiStack_14[0] <= (int)piStack_5c) {
          ppiVar5 = &piStack_5c;
        }
        piVar1 = *ppiVar5;
      }
      piVar4 = (int *)0x0;
      if (*(int *)((int)this + 0x1c) != 0) {
        local_44 = (int *)((*(int *)((int)this + 0x1c) - (int)local_44) + -1 + (int)piVar1);
        piStack_48 = (int *)0x0;
        ppiVar5 = &piStack_48;
        if (-1 < (int)local_44) {
          ppiVar5 = &local_44;
        }
        piVar4 = *ppiVar5;
      }
      FUN_00473f60(piVar2,piVar4);
      *param_1 = piVar2;
      if (piVar2 != (int *)0x0) {
        (**(code **)*piVar2)();
      }
      local_4._0_1_ = 0x10;
      FUN_0043ef40(aiStack_38);
      local_4._0_1_ = 0xc;
      if (piVar2 != (int *)0x0) {
        (**(code **)(*piVar2 + 4))();
      }
      local_4._0_1_ = 7;
      if (piStack_60 != (int *)0x0) {
        (**(code **)(*piStack_60 + 4))();
      }
      piStack_60 = (int *)0x0;
      local_4._0_1_ = 2;
      if (piStack_64 != (int *)0x0) {
        (**(code **)(*piStack_64 + 4))();
      }
      piStack_64 = (int *)0x0;
      if (local_4c == (int *)0x0) {
        return param_1;
      }
      (**(code **)(*local_4c + 4))();
      return param_1;
    }
    puStack_3c = &stack0xffffff84;
    FUN_00444f80(param_3,(undefined4 *)0x0);
    puStack_3c = &stack0xffffff84;
    FUN_00444fe0(param_3,(undefined4 *)0x0);
    local_4._0_1_ = 7;
    if (piStack_60 != (int *)0x0) {
      (**(code **)(*piStack_60 + 4))();
    }
    piStack_60 = (int *)0x0;
    local_4._0_1_ = 2;
    if (piStack_64 != (int *)0x0) {
      (**(code **)(*piStack_64 + 4))();
    }
    piStack_64 = (int *)0x0;
    if (piVar2 != (int *)0x0) {
      (**(code **)(*piVar2 + 4))();
    }
  }
  *param_1 = 0;
  return param_1;
}

// ===== 0x474fc0  FUN_00474fc0  (142 байт)
undefined4 * __thiscall FUN_00474fc0(void *this,int *param_1)

{
  
  *(undefined1 *)((int)this + 4) = 1;
  *(undefined4 *)((int)this + 8) = 2;
  *(undefined ***)this = &PTR_LAB_004e5388;
  *(undefined4 *)((int)this + 0xc) = 0;
  if (param_1 != (int *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0xc) + 4))();
  }
  *(int **)((int)this + 0xc) = param_1;
  *(undefined1 *)((int)this + 0x10) = 0;
  *(undefined1 *)((int)this + 0x11) = 0;
  *(undefined1 *)((int)this + 0x12) = 1;
  if (param_1 != (int *)0x0) {
    (**(code **)(*param_1 + 4))();
  }
  return this;
}

// ===== 0x475050  FUN_00475050  (258 байт)
void __thiscall FUN_00475050(void *this,undefined4 *param_1,void *param_2)

{
  int iVar1;
  int *piVar2;
  undefined4 *puVar3;
  int *local_18;
  int *local_14;
  int *local_10;
  
  if (*(char *)((int)this + 0x11) != '\0') {
    local_10 = (int *)&stack0xffffffdc;
    puVar3 = *(undefined4 **)((int)this + 0xc);
    uStack_3 = 0;
    piVar2 = FUN_00418130(param_2,(int *)&local_14);
    FUN_00448bf0((void *)*piVar2,&local_18,puVar3);
    _local_4 = CONCAT31(uStack_3,6);
    if (local_14 != (int *)0x0) {
      (**(code **)(*local_14 + 4))();
    }
    local_14 = (int *)0x0;
    piVar2 = FUN_00445500(local_18,(int *)&local_10);
    iVar1 = *piVar2;
    if (local_10 != (int *)0x0) {
      (**(code **)(*local_10 + 4))();
    }
    puVar3 = &STR_empty;
    if (iVar1 != 0) {
      puVar3 = &STR_ms;
    }
    local_10 = (int *)&stack0xffffffd4;
    FUN_004377f0(local_18,(undefined4 *)*puVar3,0);
    _local_4 = CONCAT31(uStack_3,1);
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
  }
  *param_1 = 0;
  return;
}

// ===== 0x475160  FUN_00475160  (494 байт)
uint __thiscall FUN_00475160(void *this,void *param_1,void *param_2)

{
  int iVar1;
  int *piVar2;
  uint uVar3;
  undefined4 uVar4;
  int *unaff_EBX;
  int *unaff_EDI;
  undefined4 uStack_48;
  undefined4 uStack_44;
  char cVar5;
  undefined4 *puVar6;
  int *local_20;
  int *local_1c;
  int *local_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  local_18 = (int *)&stack0xffffffd0;
  puVar6 = *(undefined4 **)((int)this + 0xc);
  uStack_3 = 0;
  piVar2 = FUN_00418130(param_1,(int *)&local_1c);
  FUN_00448bf0((void *)*piVar2,&local_20,puVar6);
  _local_4 = CONCAT31(uStack_3,6);
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  local_1c = (int *)0x0;
  piVar2 = FUN_00445500(local_20,(int *)&local_18);
  iVar1 = *piVar2;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  if (*(char *)((int)this + 0x11) == '\0') {
    local_18 = (int *)&stack0xffffffc8;
    *(undefined1 *)((int)this + 0x11) = 1;
    puStack_14 = &stack0xffffffc4;
    uStack_44 = 0x475228;
    FUN_00477f60(&local_18,*(int **)((int)this + 0xc),STR_open);
    puStack_14 = &stack0xffffffc8;
    _local_4 = CONCAT31(uStack_3,7);
    uVar3 = FUN_00444d30(param_2,local_18,param_1,'\x01');
    if (iVar1 != 0) {
      *(undefined1 *)((int)this + 0x12) = 0;
    }
  }
  else {
    if (*(char *)((int)this + 0x10) != '\0') {
      puStack_10 = &stack0xffffffcc;
      uVar4 = (**(code **)(*(int *)this + 0xc))();
      if (unaff_EBX != (int *)0x0) {
        uVar4 = (**(code **)(*unaff_EBX + 4))();
      }
      puStack_10 = (undefined1 *)CONCAT31(puStack_10._1_3_,1);
      if (unaff_EDI != (int *)0x0) {
        uVar4 = (**(code **)(*unaff_EDI + 4))();
      }
      return CONCAT31((int3)((uint)uVar4 >> 8),1);
    }
    cVar5 = '\0';
    puStack_14 = &stack0xffffffcc;
    *(undefined1 *)((int)this + 0x10) = 1;
    puStack_10 = (undefined1 *)&uStack_48;
    uStack_44 = 0;
    uStack_48 = *(undefined4 *)((int)this + 0xc);
    piVar2 = FUN_0047ea40((int *)&local_18);
    puStack_10 = &stack0xffffffc8;
    _local_4 = CONCAT31(uStack_3,10);
    uVar3 = FUN_00444d30(param_2,(int *)*piVar2,param_1,cVar5);
  }
  if (local_18 != (int *)0x0) {
    uVar3 = (**(code **)(*local_18 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,1);
  if (local_20 != (int *)0x0) {
    uVar3 = (**(code **)(*local_20 + 4))();
  }
  return uVar3 & 0xffffff00;
}

// ===== 0x475350  FUN_00475350  (144 байт)
undefined4 * __thiscall FUN_00475350(void *this,int *param_1)

{
  undefined4 *this_00;
  int *piVar1;
  
  this_00 = operator_new(0x18);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    piVar1 = (int *)*param_1;
    if (piVar1 != (int *)0x0) {
      (**(code **)*piVar1)();
    }
    FUN_00474fc0(this_00,piVar1);
    *this_00 = &PTR_FUN_004e53a0;
    this_00[5] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x4753e0  FUN_004753e0  (120 байт)
int * __cdecl FUN_004753e0(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_10;
  
  piVar2 = FUN_00475350(&local_10,(int *)&stack0x00000008);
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

// ===== 0x475460  FUN_00475460  (24 байт)
void __fastcall FUN_00475460(int param_1)

{
  if (*(int **)(param_1 + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0xc) + 4))();
  }
  *(undefined4 *)(param_1 + 0xc) = 0;
  return;
}

// ===== 0x475480  FUN_00475480  (62 байт)
void __fastcall FUN_00475480(int param_1)

{
  int *piVar1;
  int *_Memory;
  
  piVar1 = *(int **)(param_1 + 4);
  if (piVar1 == (int *)0x0) {
    _Memory = (int *)0x0;
  }
  else {
    _Memory = (int *)*piVar1;
  }
  if (_Memory != piVar1) {
    *(int *)_Memory[1] = *_Memory;
    *(int *)(*_Memory + 4) = _Memory[1];
    FUN_004359c0((int)_Memory);
    _free(_Memory);
    *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + -1;
  }
  return;
}

// ===== 0x4754c0  FUN_004754c0  (128 байт)
void __fastcall FUN_004754c0(int param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 local_10;
  
  piVar1 = *(int **)(param_1 + 0x20);
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*piVar1;
  }
  FUN_00441890((void *)(param_1 + 0x1c),&local_10,piVar2,piVar1);
  _free(*(void **)(param_1 + 0x20));
  *(undefined4 *)(param_1 + 0x20) = 0;
  *(undefined4 *)(param_1 + 0x24) = 0;
  if (*(int **)(param_1 + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x18) + 4))();
  }
  *(undefined4 *)(param_1 + 0x18) = 0;
  return;
}

// ===== 0x475540  FUN_00475540  (158 байт)
undefined4 * __thiscall FUN_00475540(void *this,undefined4 *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  
  *(undefined1 *)((int)this + 4) = 1;
  *(undefined4 *)((int)this + 8) = 2;
  *(undefined ***)this = &PTR_LAB_004e53b8;
  *(undefined1 *)((int)this + 0x14) = 0;
  *(undefined4 *)((int)this + 0x18) = 0;
  uStack_3 = 0;
  uVar1 = FUN_00441090();
  *(undefined4 *)((int)this + 0x20) = uVar1;
  *(undefined4 *)((int)this + 0x24) = 0;
  *(undefined4 *)((int)this + 0xc) = *param_2;
  _local_4 = CONCAT31(uStack_3,2);
  *(undefined4 *)((int)this + 0x10) = param_2[1];
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x18) + 4))();
  }
  *(undefined4 **)((int)this + 0x18) = param_1;
  *(undefined1 *)((int)this + 0x15) = 0;
  *(undefined1 *)((int)this + 0x16) = 0;
  return this;
}

// ===== 0x4755e0  FUN_004755e0  (149 байт)
undefined4 * __thiscall FUN_004755e0(void *this,undefined4 *param_1)

{
  undefined4 uVar1;
  
  *(undefined1 *)((int)this + 4) = 1;
  *(undefined4 *)((int)this + 8) = 2;
  *(undefined ***)this = &PTR_LAB_004e53b8;
  *(undefined1 *)((int)this + 0x14) = 1;
  *(undefined4 *)((int)this + 0x18) = 0;
  uStack_3 = 0;
  uVar1 = FUN_00441090();
  *(undefined4 *)((int)this + 0x20) = uVar1;
  *(undefined4 *)((int)this + 0x24) = 0;
  _local_4 = CONCAT31(uStack_3,2);
  *(undefined4 *)((int)this + 0x10) = 0;
  *(undefined4 *)((int)this + 0xc) = 0;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x18) + 4))();
  }
  *(undefined4 **)((int)this + 0x18) = param_1;
  *(undefined1 *)((int)this + 0x15) = 0;
  *(undefined1 *)((int)this + 0x16) = 0;
  return this;
}

// ===== 0x475680  FUN_00475680  (139 байт)
undefined4 * __thiscall FUN_00475680(void *this,undefined4 *param_1,undefined4 *param_2)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x2c);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00475540(this_00,(undefined4 *)*param_1,param_2);
    *this_00 = &PTR_FUN_004e53d0;
    this_00[10] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x475710  FUN_00475710  (136 байт)
undefined4 * __thiscall FUN_00475710(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x2c);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_004755e0(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004e53d0;
    this_00[10] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x4757a0  FUN_004757a0  (167 байт)
int * __cdecl FUN_004757a0(int *param_1,undefined4 param_2,undefined4 *param_3)

{
  int *piVar1;
  int *local_18;
  undefined4 local_14;
  int *local_10;
  
  local_14 = 0;
  piVar1 = FUN_00475680(&local_18,&param_2,param_3);
  piVar1 = (int *)*piVar1;
  local_4._0_1_ = 2;
  local_10 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  local_18 = (int *)0x0;
  *param_1 = (int)piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_14 = 1;
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return param_1;
}

// ===== 0x475850  FUN_00475850  (162 байт)
int * __cdecl FUN_00475850(int *param_1)

{
  int *piVar1;
  int *local_18;
  undefined4 local_14;
  int *local_10;
  
  local_14 = 0;
  piVar1 = FUN_00475710(&local_18,(undefined4 *)&stack0x00000008);
  piVar1 = (int *)*piVar1;
  local_4._0_1_ = 2;
  local_10 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  local_18 = (int *)0x0;
  *param_1 = (int)piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_14 = 1;
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return param_1;
}

// ===== 0x475900  FUN_00475900  (37 байт)
void __fastcall FUN_00475900(void *param_1)

{
  *(int *)((int)param_1 + 0x28) = *(int *)((int)param_1 + 0x28) + -1;
  if ((*(int *)((int)param_1 + 0x28) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_004754c0((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x475930  FUN_00475930  (5 байт)
void __fastcall thunk_FUN_004754c0(int param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 uStack_10;
  undefined4 uStack_4;
  
  piVar1 = *(int **)(param_1 + 0x20);
  uStack_4 = 0;
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*piVar1;
  }
  FUN_00441890((void *)(param_1 + 0x1c),&uStack_10,piVar2,piVar1);
  _free(*(void **)(param_1 + 0x20));
  *(undefined4 *)(param_1 + 0x20) = 0;
  *(undefined4 *)(param_1 + 0x24) = 0;
  uStack_4 = 0xffffffff;
  if (*(int **)(param_1 + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x18) + 4))();
  }
  *(undefined4 *)(param_1 + 0x18) = 0;
  return;
}

// ===== 0x475940  FUN_00475940  (252 байт)
undefined4 __thiscall
FUN_00475940(void *this,void *param_1,void *param_2,undefined4 *param_3,int *param_4)

{
  undefined1 uVar1;
  int *piVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 uVar3;
  undefined4 *puVar4;
  undefined4 auStack_14 [2];
  
  if (param_3 != (undefined4 *)0x0) {
    (**(code **)*param_3)();
  }
  if (*(int **)((int)this + 0x28) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x28) + 4))();
  }
  *(undefined4 **)((int)this + 0x28) = param_3;
  *(int *)((int)this + 0x1c) = *param_4;
  *(int *)((int)this + 0x20) = param_4[1];
  *(undefined1 *)((int)this + 0x24) = 0;
  piVar2 = FUN_00418130(param_2,(int *)&param_4);
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if (*(int **)((int)this + 0x2c) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x2c) + 4))();
  }
  *(int *)((int)this + 0x2c) = *piVar2;
  local_4._0_1_ = 1;
  if (param_4 != (int *)0x0) {
    (**(code **)(*param_4 + 4))();
  }
  piVar2 = FUN_00444b00(param_2,(int *)&param_4);
  puVar4 = (undefined4 *)*piVar2;
  local_4._0_1_ = 3;
  piVar2 = (int *)FUN_00444690(param_2,auStack_14);
  uVar1 = FUN_00448060(this,param_1,piVar2,puVar4);
  uVar3 = extraout_var;
  if (param_4 != (int *)0x0) {
    (**(code **)(*param_4 + 4))();
    uVar3 = extraout_var_00;
  }
  return CONCAT31(uVar3,uVar1);
}

// ===== 0x475a40  FUN_00475a40  (237 байт)
undefined4 __thiscall FUN_00475a40(void *this,void *param_1,void *param_2,undefined4 *param_3)

{
  undefined1 uVar1;
  int *piVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 uVar3;
  undefined4 *puVar4;
  int *piStack_1c;
  undefined1 *puStack_18;
  undefined4 auStack_14 [2];
  
  if (param_3 != (undefined4 *)0x0) {
    (**(code **)*param_3)();
  }
  if (*(int **)((int)this + 0x28) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x28) + 4))();
  }
  *(undefined4 **)((int)this + 0x28) = param_3;
  *(undefined1 *)((int)this + 0x24) = 1;
  piVar2 = FUN_00418130(param_2,(int *)&piStack_1c);
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if (*(int **)((int)this + 0x2c) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x2c) + 4))();
  }
  *(int *)((int)this + 0x2c) = *piVar2;
  local_4._0_1_ = 1;
  if (piStack_1c != (int *)0x0) {
    (**(code **)(*piStack_1c + 4))();
  }
  piVar2 = FUN_00444b00(param_2,(int *)&piStack_1c);
  puVar4 = (undefined4 *)*piVar2;
  puStack_18 = &stack0xffffffd0;
  local_4._0_1_ = 3;
  piVar2 = (int *)FUN_00444690(param_2,auStack_14);
  uVar1 = FUN_00448060(this,param_1,piVar2,puVar4);
  uVar3 = extraout_var;
  if (piStack_1c != (int *)0x0) {
    (**(code **)(*piStack_1c + 4))();
    uVar3 = extraout_var_00;
  }
  return CONCAT31(uVar3,uVar1);
}

// ===== 0x475b30  FUN_00475b30  (336 байт)
char __thiscall FUN_00475b30(void *this,undefined4 *param_1,void *param_2)

{
  char cVar1;
  int *piVar2;
  int *piVar4;
  int *local_44;
  undefined1 *local_40;
  undefined1 local_3c [48];
  undefined4 uVar3;
  
  local_44 = (int *)&stack0xffffffac;
  *(undefined1 *)((int)this + 0x15) = 1;
  FUN_00445930(local_3c,param_1);
  local_4._0_1_ = 2;
  if (*(char *)((int)this + 0x14) == '\0') {
    piVar2 = (int *)((int)this + 0xc);
    local_40 = &stack0xffffffa8;
    piVar4 = FUN_00448d70(param_1,(int *)&local_44,*(undefined4 **)((int)this + 0x18));
    local_40 = &stack0xffffffa4;
    uVar3 = FUN_00475940(local_3c,(void *)((int)this + 0x1c),param_2,(undefined4 *)*piVar4,piVar2);
    cVar1 = (char)uVar3;
  }
  else {
    local_44 = (int *)&stack0xffffffac;
    piVar2 = FUN_00448d70(param_1,(int *)&local_44,*(undefined4 **)((int)this + 0x18));
    local_40 = &stack0xffffffa8;
    uVar3 = FUN_00475a40(local_3c,(void *)((int)this + 0x1c),param_2,(undefined4 *)*piVar2);
    cVar1 = (char)uVar3;
  }
  if (local_44 != (int *)0x0) {
    (**(code **)(*local_44 + 4))();
  }
  if (cVar1 != '\0') {
    piVar2 = *(int **)((int)this + 0x20);
    if (piVar2 == (int *)0x0) {
      piVar4 = (int *)0x0;
    }
    else {
      piVar4 = (int *)*piVar2;
    }
    if (piVar4 != piVar2) {
      *(int *)piVar4[1] = *piVar4;
      *(int *)(*piVar4 + 4) = piVar4[1];
      if ((int *)piVar4[2] != (int *)0x0) {
        (**(code **)(*(int *)piVar4[2] + 4))();
      }
      piVar4[2] = 0;
      _free(piVar4);
      *(int *)((int)this + 0x24) = *(int *)((int)this + 0x24) + -1;
    }
  }
  FUN_00445e70(local_3c);
  return cVar1;
}

// ===== 0x475c80  FUN_00475c80  (1440 байт)
uint __thiscall FUN_00475c80(void *this,void *param_1,void *param_2)

{
  undefined1 uVar1;
  char cVar2;
  bool bVar3;
  int *piVar4;
  undefined3 uVar7;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  uint uVar5;
  undefined4 uVar6;
  int iVar8;
  undefined4 *puVar9;
  int *local_48;
  int *local_44;
  int *local_40;
  int *local_3c;
  int *piStack_38;
  int *piStack_34;
  int *piStack_30;
  int *local_2c;
  undefined1 *local_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined1 *apuStack_1c [2];
  int aiStack_14 [2];
  
  FUN_00418130(param_1,(int *)&local_44);
  local_4._0_1_ = 2;
  piVar4 = FUN_00444ad0(param_2,(int *)&local_48);
  local_4._0_1_ = 3;
  uVar1 = (undefined1)local_4;
  local_4._0_1_ = 3;
  if (local_48 != (int *)0x0) {
    local_28 = &stack0xffffffa4;
    FUN_00473ea0((int *)&local_3c);
    local_28 = &stack0xffffff9c;
    local_4._0_1_ = 4;
    piVar4 = (int *)FUN_00444d30(param_2,local_3c,param_1,'\x01');
    local_4._0_1_ = 3;
    if (local_3c != (int *)0x0) {
      piVar4 = (int *)(**(code **)(*local_3c + 4))();
    }
    goto LAB_0047617a;
  }
  uVar7 = (undefined3)((uint)piVar4 >> 8);
  local_4._0_1_ = uVar1;
  if (*(char *)((int)this + 0x15) == '\0') {
    local_28 = &stack0xffffffa0;
    cVar2 = FUN_00475b30(this,local_44,param_2);
    uVar7 = extraout_var;
    if (cVar2 != '\0') goto LAB_00475e78;
    local_28 = &stack0xffffffa4;
    *(undefined1 *)((int)this + 0x16) = 1;
    local_4._0_1_ = 5;
    puVar9 = STR_woody;
    piVar4 = FUN_00418130(param_2,(int *)&local_2c);
    local_28 = &stack0xffffffa0;
    local_4._0_1_ = 7;
    bVar3 = wstring_equals((undefined4 *)*piVar4,puVar9);
    local_4._0_1_ = 3;
    uVar7 = extraout_var_00;
    if (local_2c != (int *)0x0) {
      (**(code **)(*local_2c + 4))();
      uVar7 = extraout_var_01;
    }
    if (!bVar3) goto LAB_00475e78;
    local_28 = &stack0xffffff9c;
    local_4._0_1_ = 8;
    puVar9 = STR_decline;
    piVar4 = FUN_00418130(param_2,(int *)&local_40);
    local_28 = &stack0xffffff98;
    local_4._0_1_ = 10;
    FUN_00477f60(&local_3c,(int *)*piVar4,puVar9);
    local_4._0_1_ = 0xc;
    if (local_40 != (int *)0x0) {
      (**(code **)(*local_40 + 4))();
    }
    local_28 = &stack0xffffff9c;
    local_40 = (int *)0x0;
    piVar4 = (int *)FUN_00444d30(param_2,local_3c,param_1,'\0');
    local_4._0_1_ = 3;
    if (local_3c != (int *)0x0) {
      piVar4 = (int *)(**(code **)(*local_3c + 4))();
    }
    local_3c = (int *)0x0;
    local_4._0_1_ = 2;
    if (local_48 != (int *)0x0) {
      piVar4 = (int *)(**(code **)(*local_48 + 4))();
    }
    local_48 = (int *)0x0;
    if (local_44 != (int *)0x0) {
      uVar5 = (**(code **)(*local_44 + 4))();
      return uVar5 & 0xffffff00;
    }
LAB_004761a6:
    uVar5 = (uint)piVar4 & 0xffffff00;
  }
  else {
LAB_00475e78:
    uVar6 = CONCAT31(uVar7,*(char *)((int)this + 0x16));
    if (*(char *)((int)this + 0x16) == '\0') {
      if (*(int *)((int)this + 0x24) != 0) {
        if (*(int **)((int)this + 0x20) == (int *)0x0) {
          iVar8 = 0;
        }
        else {
          iVar8 = **(int **)((int)this + 0x20);
        }
        local_28 = &stack0xffffffa4;
        FUN_00448d70(local_44,(int *)&local_40,*(undefined4 **)(iVar8 + 8));
        local_4._0_1_ = 0xd;
        piVar4 = FUN_00444b00(param_2,(int *)&local_2c);
        bVar3 = (int *)*piVar4 != local_40;
        piVar4 = (int *)0x0;
        if (local_2c != (int *)0x0) {
          piVar4 = (int *)(**(code **)(*local_2c + 4))();
        }
        if (bVar3) {
          piVar4 = FUN_00418130(local_40,(int *)&piStack_34);
          puVar9 = (undefined4 *)*piVar4;
          local_28 = &stack0xffffffa4;
          local_4._0_1_ = 0xf;
          piVar4 = FUN_00444b00(param_2,(int *)&piStack_38);
          local_4._0_1_ = 0x11;
          piVar4 = FUN_0044bc30((void *)*piVar4,(int *)&local_3c,puVar9);
          local_4._0_1_ = 0x14;
          if (piStack_38 != (int *)0x0) {
            piVar4 = (int *)(**(code **)(*piStack_38 + 4))();
          }
          piStack_38 = (int *)0x0;
          local_4._0_1_ = 0x13;
          if (piStack_34 != (int *)0x0) {
            piVar4 = (int *)(**(code **)(*piStack_34 + 4))();
          }
          piStack_34 = (int *)0x0;
          if (local_3c != (int *)0x0) {
            local_28 = &stack0xffffffa4;
            FUN_00448bf0(local_44,&local_2c,(undefined4 *)local_3c[2]);
            local_4._0_1_ = 0x15;
            piVar4 = FUN_00418130(param_2,(int *)&piStack_30);
            local_28 = &stack0xffffffa4;
            local_4._0_1_ = 0x16;
            FUN_00445aa0(local_2c,aiStack_14,(undefined4 *)*piVar4);
            local_4._0_1_ = 0x15;
            FUN_0044bb80((int *)&piStack_30);
            piVar4 = (int *)FUN_00444690(param_2,apuStack_1c);
            uVar6 = FUN_0044a630(aiStack_14,piVar4);
            if ((char)uVar6 == '\0') {
              FUN_0047d030(&piStack_30,aiStack_14,0);
              apuStack_1c[0] = &stack0xffffff9c;
              local_4._0_1_ = 0x1f;
              FUN_00444d30(param_2,piStack_30,param_1,'\x01');
              FUN_0044bb80((int *)&piStack_30);
            }
            else {
              cVar2 = '\x01';
              puStack_24 = &stack0xffffffa0;
              puStack_20 = &stack0xffffff9c;
              apuStack_1c[0] = &stack0xffffff98;
              local_4._0_1_ = 0x19;
              FUN_00418130(local_40,(int *)&local_28);
              apuStack_1c[0] = &stack0xffffff94;
              local_4._0_1_ = 0x1b;
              piVar4 = FUN_00474a20((int *)&piStack_30);
              apuStack_1c[0] = &stack0xffffff9c;
              local_4._0_1_ = 0x1e;
              FUN_00444d30(param_2,(int *)*piVar4,param_1,cVar2);
              local_4._0_1_ = 0x1d;
              FUN_0044bb80((int *)&piStack_30);
              FUN_0044bb80((int *)&local_28);
              FUN_00475480((int)this + 0x1c);
            }
            local_4._0_1_ = 0x13;
            piVar4 = (int *)FUN_0044bb80((int *)&local_2c);
          }
          local_4._0_1_ = 0xd;
          if (local_3c != (int *)0x0) {
            piVar4 = (int *)(**(code **)(*local_3c + 4))();
          }
        }
        local_4._0_1_ = 3;
        if (local_40 != (int *)0x0) {
          piVar4 = (int *)(**(code **)(*local_40 + 4))();
        }
LAB_0047617a:
        local_4._0_1_ = 2;
        if (local_48 != (int *)0x0) {
          piVar4 = (int *)(**(code **)(*local_48 + 4))();
        }
        local_48 = (int *)0x0;
        if (local_44 != (int *)0x0) {
          piVar4 = (int *)(**(code **)(*local_44 + 4))();
        }
        goto LAB_004761a6;
      }
      if (*(char *)((int)this + 0x14) == '\0') {
        piVar4 = (int *)FUN_00444690(param_2,aiStack_14);
        uVar6 = FUN_0044a630((undefined4 *)((int)this + 0xc),piVar4);
        if ((char)uVar6 == '\0') {
          FUN_0047d030(&local_2c,(undefined4 *)((int)this + 0xc),1);
          apuStack_1c[0] = &stack0xffffff9c;
          local_4._0_1_ = 0x20;
          FUN_00444d30(param_2,local_2c,param_1,'\x01');
          local_4._0_1_ = 3;
          piVar4 = (int *)FUN_0044bb80((int *)&local_2c);
          goto LAB_0047617a;
        }
      }
      apuStack_1c[0] = &stack0xffffffa4;
      iVar8 = FUN_0047c7f0(param_2);
      apuStack_1c[0] = &stack0xffffff9c;
      uVar6 = FUN_004377f0(param_2,(undefined4 *)(&STR_ms0)[iVar8],0);
      local_4._0_1_ = 2;
      if (local_48 != (int *)0x0) {
        uVar6 = (**(code **)(*local_48 + 4))();
      }
      local_48 = (int *)0x0;
      if (local_44 != (int *)0x0) {
        uVar6 = (**(code **)(*local_44 + 4))();
      }
    }
    else {
      local_4._0_1_ = 2;
      if (local_48 != (int *)0x0) {
        uVar6 = (**(code **)(*local_48 + 4))();
      }
      local_48 = (int *)0x0;
      if (local_44 != (int *)0x0) {
        uVar6 = (**(code **)(*local_44 + 4))();
      }
    }
    uVar5 = CONCAT31((int3)((uint)uVar6 >> 8),1);
  }
  return uVar5;
}

// ===== 0x476220  FUN_00476220  (124 байт)
undefined4 * __thiscall FUN_00476220(void *this,undefined4 *param_1,undefined1 param_2)

{
  
  *(undefined1 *)((int)this + 4) = param_2;
  *(undefined4 *)((int)this + 8) = 2;
  *(undefined ***)this = &PTR_LAB_004e53e8;
  *(undefined4 *)((int)this + 0xc) = 0;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0xc) + 4))();
  }
  *(undefined4 **)((int)this + 0xc) = param_1;
  *(undefined1 *)((int)this + 0x10) = 0;
  return this;
}

// ===== 0x4762a0  FUN_004762a0  (57 байт)
void FUN_004762a0(undefined4 *param_1)

{
  *param_1 = 0;
  return;
}

// ===== 0x4762e0  FUN_004762e0  (311 байт)
uint __thiscall FUN_004762e0(void *this,void *param_1,void *param_2)

{
  int *piVar1;
  uint uVar2;
  undefined4 uVar3;
  char cVar4;
  int *local_20;
  int *local_1c;
  int *local_18;
  undefined1 *local_14;
  undefined1 *local_10;
  
  FUN_00418130(param_1,(int *)&local_1c);
  local_18 = (int *)&stack0xffffffd0;
  local_4._0_1_ = 2;
  piVar1 = FUN_00448d70(local_1c,(int *)&local_20,*(undefined4 **)((int)this + 0xc));
  uVar3 = CONCAT31((int3)((uint)piVar1 >> 8),*(char *)((int)this + 0x10));
  if (*(char *)((int)this + 0x10) == '\0') {
    cVar4 = '\x01';
    local_14 = &stack0xffffffcc;
    *(undefined1 *)((int)this + 0x10) = 1;
    local_10 = &stack0xffffffc8;
    local_4._0_1_ = 4;
    piVar1 = FUN_00475850((int *)&local_18);
    local_10 = &stack0xffffffc8;
    local_4._0_1_ = 6;
    uVar2 = FUN_00444d30(param_2,(int *)*piVar1,param_1,cVar4);
    local_4._0_1_ = 3;
    if (local_18 != (int *)0x0) {
      uVar2 = (**(code **)(*local_18 + 4))();
    }
    local_4._0_1_ = 2;
    if (local_20 != (int *)0x0) {
      uVar2 = (**(code **)(*local_20 + 4))();
    }
    local_20 = (int *)0x0;
    if (local_1c != (int *)0x0) {
      uVar2 = (**(code **)(*local_1c + 4))();
    }
    return uVar2 & 0xffffff00;
  }
  local_4._0_1_ = 2;
  if (local_20 != (int *)0x0) {
    uVar3 = (**(code **)(*local_20 + 4))();
  }
  local_20 = (int *)0x0;
  if (local_1c != (int *)0x0) {
    uVar3 = (**(code **)(*local_1c + 4))();
  }
  return CONCAT31((int3)((uint)uVar3 >> 8),1);
}

// ===== 0x476420  FUN_00476420  (139 байт)
undefined4 * __thiscall FUN_00476420(void *this,undefined4 *param_1,undefined1 *param_2)

{
  undefined4 *this_00;
  undefined4 *puVar1;
  
  this_00 = operator_new(0x18);
  puVar1 = (undefined4 *)0x0;
  if (this_00 != (undefined4 *)0x0) {
    FUN_00476220(this_00,(undefined4 *)*param_1,*param_2);
    *this_00 = &PTR_FUN_004e5400;
    this_00[5] = 0;
    puVar1 = this_00;
  }
  *(undefined4 **)this = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return this;
}

// ===== 0x4764b0  FUN_004764b0  (127 байт)
int * __cdecl FUN_004764b0(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  undefined1 local_15;
  undefined4 local_14;
  int *local_10;
  
  local_14 = 0;
  local_15 = 1;
  piVar2 = FUN_00476420(&local_10,(undefined4 *)&stack0x00000008,&local_15);
  puVar1 = (undefined4 *)*piVar2;
  local_4._0_1_ = 2;
  *param_1 = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  local_14 = 1;
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  return param_1;
}

// ===== 0x476530  FUN_00476530  (235 байт)
uint __thiscall FUN_00476530(void *this,undefined4 param_1,void *param_2)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  uint uVar4;
  int *_Memory;
  
  if (*(int *)((int)this + 0x14) == 0) {
    return 1;
  }
  iVar3 = 0;
  if (*(int **)((int)this + 0x10) != (int *)0x0) {
    iVar3 = **(int **)((int)this + 0x10);
  }
  piVar1 = *(int **)(iVar3 + 8);
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  piVar2 = *(int **)((int)this + 0x10);
  local_4._0_1_ = 2;
  if (piVar2 == (int *)0x0) {
    _Memory = (int *)0x0;
  }
  else {
    _Memory = (int *)*piVar2;
  }
  if (_Memory != piVar2) {
    *(int *)_Memory[1] = *_Memory;
    *(int *)(*_Memory + 4) = _Memory[1];
    if ((int *)_Memory[2] != (int *)0x0) {
      (**(code **)(*(int *)_Memory[2] + 4))();
    }
    _Memory[2] = 0;
    _free(_Memory);
    *(int *)((int)this + 0x14) = *(int *)((int)this + 0x14) + -1;
  }
  uVar4 = FUN_00444d30(param_2,piVar1,param_1,'\0');
  if (piVar1 != (int *)0x0) {
    uVar4 = (**(code **)(*piVar1 + 4))();
  }
  return uVar4 & 0xffffff00;
}

// ===== 0x476620  FUN_00476620  (51 байт)
undefined4 * __thiscall FUN_00476620(void *this,undefined1 param_1)

{
  undefined4 uVar1;
  
  *(undefined1 *)((int)this + 4) = param_1;
  *(undefined4 *)((int)this + 8) = 2;
  *(undefined ***)this = &PTR_LAB_004e5418;
  uVar1 = FUN_00441090();
  *(undefined4 *)((int)this + 0x10) = uVar1;
  *(undefined4 *)((int)this + 0x14) = 0;
  return this;
}

// ===== 0x476660  FUN_00476660  (124 байт)
undefined4 * __thiscall FUN_00476660(void *this,undefined1 *param_1)

{
  undefined4 *this_00;
  undefined4 *puVar1;
  
  this_00 = operator_new(0x1c);
  puVar1 = (undefined4 *)0x0;
  if (this_00 != (undefined4 *)0x0) {
    FUN_00476620(this_00,*param_1);
    *this_00 = &PTR_FUN_004e5430;
    this_00[6] = 0;
    puVar1 = this_00;
  }
  *(undefined4 **)this = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return this;
}

// ===== 0x4766e0  FUN_004766e0  (138 байт)
void __thiscall FUN_004766e0(void *this,int *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  int *local_10;
  
  local_10 = param_1;
  if (param_1 != (int *)0x0) {
    (**(code **)*param_1)();
  }
  iVar1 = *(int *)((int)this + 0x10);
  local_4._0_1_ = 1;
  puVar2 = FUN_00445100(iVar1,*(undefined4 *)(iVar1 + 4),(int *)&local_10);
  FUN_00446230((void *)((int)this + 0xc),1);
  *(undefined4 **)(iVar1 + 4) = puVar2;
  *(undefined4 **)puVar2[1] = puVar2;
  if (param_1 != (int *)0x0) {
    (**(code **)(*param_1 + 4))();
  }
  return;
}

// ===== 0x476770  FUN_00476770  (115 байт)
int * __cdecl FUN_00476770(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_10;
  
  piVar2 = FUN_00476660(&local_10,&stack0x00000008);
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

// ===== 0x4767f0  FUN_004767f0  (37 байт)
void __fastcall FUN_004767f0(void *param_1)

{
  *(int *)((int)param_1 + 0x18) = *(int *)((int)param_1 + 0x18) + -1;
  if ((*(int *)((int)param_1 + 0x18) == 0) && (param_1 != (void *)0x0)) {
    FUN_00476820((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x476820  FUN_00476820  (61 байт)
void __fastcall FUN_00476820(int param_1)

{
  int *piVar1;
  int *piVar2;
  int local_4;
  
  piVar1 = *(int **)(param_1 + 0x10);
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*piVar1;
  }
  local_4 = param_1;
  FUN_00441890((void *)(param_1 + 0xc),&local_4,piVar2,piVar1);
  _free(*(void **)(param_1 + 0x10));
  *(undefined4 *)(param_1 + 0x10) = 0;
  *(undefined4 *)(param_1 + 0x14) = 0;
  return;
}

// ===== 0x476860  FUN_00476860  (114 байт)
void __fastcall FUN_00476860(int param_1)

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

// ===== 0x4768e0  FUN_004768e0  (127 байт)
int * __thiscall FUN_004768e0(void *this,int *param_1)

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
  *(undefined4 **)((int)this + 0xc) = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return this;
}

// ===== 0x476960  FUN_00476960  (68 байт)
void FUN_00476960(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0xdc))();
  return;
}

// ===== 0x4769b0  FUN_004769b0  (110 байт)
void __thiscall FUN_004769b0(void *this,undefined4 *param_1,undefined4 *param_2)

{
  
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x18) + 4))();
  }
  *(undefined4 **)((int)this + 0x18) = param_1;
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
  }
  if (*(int **)((int)this + 0x1c) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x1c) + 4))();
  }
  *(undefined4 **)((int)this + 0x1c) = param_2;
  return;
}

// ===== 0x476a20  FUN_00476a20  (132 байт)
void __fastcall FUN_00476a20(int *param_1)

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

// ===== 0x476ab0  FUN_00476ab0  (26 байт)
void FUN_00476ab0(void)

{
  void *pvVar1;
  
  pvVar1 = operator_new(0x18);
  if (pvVar1 != (void *)0x0) {
    *(void **)pvVar1 = pvVar1;
  }
  if ((undefined4 *)((int)pvVar1 + 4) != (undefined4 *)0x0) {
    *(undefined4 *)((int)pvVar1 + 4) = pvVar1;
  }
  return;
}

// ===== 0x476ad0  FUN_00476ad0  (8 байт)
void __fastcall FUN_00476ad0(int param_1)

{
  FUN_00476a20((int *)(param_1 + 8));
  return;
}

// ===== 0x476ae0  FUN_00476ae0  (37 байт)
void __fastcall FUN_00476ae0(void *param_1)

{
  *(int *)((int)param_1 + 0x10) = *(int *)((int)param_1 + 0x10) + -1;
  if ((*(int *)((int)param_1 + 0x10) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_00476860((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x476b10  FUN_00476b10  (5 байт)
void __fastcall thunk_FUN_00476860(int param_1)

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

// ===== 0x476b20  FUN_00476b20  (110 байт)
undefined4 * FUN_00476b20(undefined4 param_1,undefined4 param_2,int *param_3)

{
  undefined4 *puVar1;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004937a1;
  local_10 = ExceptionList;
  puVar1 = operator_new(0x18);
  local_8 = 1;
  if (puVar1 != (undefined4 *)0x0) {
    puVar1[1] = param_2;
    *puVar1 = param_1;
    FUN_004768e0(puVar1 + 2,param_3);
  }
  return puVar1;
}

// ===== 0x476b8e  FUN_00476b8e  (21 байт)
void Catch_00476b8e(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x476bb0  FUN_00476bb0  (487 байт)
void __thiscall FUN_00476bb0(void *this,void *param_1,void *param_2)

{
  undefined1 uVar1;
  int *piVar2;
  int *piVar3;
  bool bVar4;
  int *local_20;
  int *local_1c;
  int *local_18;
  int *local_14;
  int *local_10;
  
  if (*(int *)((int)this + 0x18) != 0) {
    local_14 = this;
    piVar2 = operator_new(0x14);
    if (piVar2 == (int *)0x0) {
      piVar2 = (int *)0x0;
    }
    else {
      piVar2[1] = 0;
      piVar2[2] = 0;
      piVar2[3] = 0;
      *piVar2 = (int)&PTR_FUN_004e5448;
      piVar2[4] = 0;
    }
    local_18 = piVar2;
    if (piVar2 != (int *)0x0) {
      (**(code **)*piVar2)();
    }
    local_4._0_1_ = 2;
    local_10 = piVar2;
    if (piVar2 != (int *)0x0) {
      (**(code **)*piVar2)();
    }
    local_4._0_1_ = 4;
    if (piVar2 != (int *)0x0) {
      (**(code **)(*piVar2 + 4))();
    }
    piVar3 = FUN_00444ad0(param_2,(int *)&local_18);
    bVar4 = *piVar3 == 0;
    local_4._0_1_ = 5;
    uVar1 = (undefined1)local_4;
    local_4._0_1_ = 5;
    if (bVar4) {
      local_4._0_1_ = uVar1;
      piVar3 = FUN_00418130(param_2,(int *)&local_20);
    }
    else {
      piVar3 = FUN_00444ad0(param_2,(int *)&local_1c);
    }
    if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar3)();
    }
    if ((int *)piVar2[3] != (int *)0x0) {
      (**(code **)(*(int *)piVar2[3] + 4))();
    }
    piVar2[3] = *piVar3;
    if (bVar4) {
      if (local_20 != (int *)0x0) {
        (**(code **)(*local_20 + 4))();
      }
      local_20 = (int *)0x0;
    }
    if (!bVar4) {
      if (local_1c != (int *)0x0) {
        (**(code **)(*local_1c + 4))();
      }
      local_1c = (int *)0x0;
    }
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
    piVar3 = local_14;
    if ((undefined4 *)local_14[6] != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)local_14[6])();
    }
    if ((int *)piVar2[1] != (int *)0x0) {
      (**(code **)(*(int *)piVar2[1] + 4))();
    }
    piVar2[1] = piVar3[6];
    if ((undefined4 *)piVar3[7] != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)piVar3[7])();
    }
    if ((int *)piVar2[2] != (int *)0x0) {
      (**(code **)(*(int *)piVar2[2] + 4))();
    }
    local_18 = (int *)&stack0xffffffc8;
    piVar2[2] = piVar3[7];
    local_4._0_1_ = 8;
    piVar3 = FUN_0042d7b0(param_1,(int *)&local_14);
    local_4._0_1_ = 10;
    (**(code **)(*(int *)*piVar3 + 8))();
    local_4._0_1_ = 4;
    if (local_14 != (int *)0x0) {
      (**(code **)(*local_14 + 4))();
    }
    if (piVar2 != (int *)0x0) {
      (**(code **)(*piVar2 + 4))();
    }
  }
  return;
}

// ===== 0x476da0  FUN_00476da0  (421 байт)
void __thiscall FUN_00476da0(void *this,void *param_1,void *param_2)

{
  undefined1 uVar1;
  int *piVar2;
  int *piVar3;
  bool bVar4;
  int *local_1c;
  int *local_18;
  int *local_14;
  int *local_10;
  
  if (*(int *)((int)this + 0x18) != 0) {
    piVar2 = operator_new(0x14);
    if (piVar2 == (int *)0x0) {
      piVar2 = (int *)0x0;
    }
    else {
      piVar2[1] = 0;
      piVar2[2] = 0;
      piVar2[3] = 0;
      *piVar2 = (int)&PTR_FUN_004e5448;
      piVar2[4] = 0;
    }
    local_14 = piVar2;
    if (piVar2 != (int *)0x0) {
      (**(code **)*piVar2)();
    }
    local_4._0_1_ = 2;
    local_10 = piVar2;
    if (piVar2 != (int *)0x0) {
      (**(code **)*piVar2)();
    }
    local_4._0_1_ = 4;
    if (piVar2 != (int *)0x0) {
      (**(code **)(*piVar2 + 4))();
    }
    piVar3 = FUN_00444ad0(param_2,(int *)&local_14);
    bVar4 = *piVar3 == 0;
    local_4._0_1_ = 5;
    uVar1 = (undefined1)local_4;
    local_4._0_1_ = 5;
    if (bVar4) {
      local_4._0_1_ = uVar1;
      piVar3 = FUN_00418130(param_2,(int *)&local_1c);
    }
    else {
      piVar3 = FUN_00444ad0(param_2,(int *)&local_18);
    }
    if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar3)();
    }
    if ((int *)piVar2[3] != (int *)0x0) {
      (**(code **)(*(int *)piVar2[3] + 4))();
    }
    piVar2[3] = *piVar3;
    if (bVar4) {
      if (local_1c != (int *)0x0) {
        (**(code **)(*local_1c + 4))();
      }
      local_1c = (int *)0x0;
    }
    if (!bVar4) {
      if (local_18 != (int *)0x0) {
        (**(code **)(*local_18 + 4))();
      }
      local_18 = (int *)0x0;
    }
    local_4._0_1_ = 4;
    if (local_14 != (int *)0x0) {
      (**(code **)(*local_14 + 4))();
    }
    local_18 = (int *)&stack0xffffffcc;
    local_4._0_1_ = 8;
    piVar3 = FUN_0042d7b0(param_1,(int *)&local_14);
    local_4._0_1_ = 10;
    (**(code **)(*(int *)*piVar3 + 8))();
    local_4._0_1_ = 4;
    if (local_14 != (int *)0x0) {
      (**(code **)(*local_14 + 4))();
    }
    if (piVar2 != (int *)0x0) {
      (**(code **)(*piVar2 + 4))();
    }
  }
  return;
}

// ===== 0x476f50  TriggerManager::checkNoiseTriggers  (925 байт)  [low: обход таблицы триггеров, вызов 0x472120]
void __thiscall TriggerManager::checkNoiseTriggers(void *this,undefined4 *param_1,void *param_2,void *param_3)

{
  bool bVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  int *local_60;
  int *local_5c;
  int *local_58;
  int *local_54;
  int *piStack_50;
  int *piStack_4c;
  int *local_48;
  void *local_44;
  int *local_40;
  undefined1 *local_3c;
  int local_38 [6];
  int *local_20;
  undefined4 *local_1c;
  char cStack_18;
  
  if (*(char *)((int)this + 0x24) != '\0') {
    local_40 = (int *)&stack0xffffff8c;
    local_48 = (int *)&stack0xffffff88;
    local_44 = this;
    FUN_00476da0(this,param_2,param_3);
    FUN_00418130(param_2,(int *)&local_40);
    local_4._0_1_ = 2;
    FUN_00424150(param_2,(int *)&local_5c);
    local_4._0_1_ = 3;
    if (*(undefined4 **)((int)this + 0x10) == (undefined4 *)0x0) {
      piVar2 = (int *)0x0;
    }
    else {
      piVar2 = (int *)**(undefined4 **)((int)this + 0x10);
    }
    if (piVar2 != *(int **)((int)local_44 + 0x10)) {
      do {
        local_3c = &stack0xffffff8c;
        FUN_00448bf0(local_40,&local_60,(undefined4 *)piVar2[2]);
        if (piVar2[4] != 0) {
          local_3c = &stack0xffffff84;
          FUN_004377f0(param_3,(undefined4 *)piVar2[4],0);
        }
        if (local_60 == (int *)0x0) {
LAB_0047709a:
          piVar3 = FUN_00418130(param_3,(int *)&local_54);
          local_3c = &stack0xffffff8c;
          local_4._0_1_ = 6;
          FUN_00472120(local_5c,(undefined4 *)*piVar3);
          if (local_54 != (int *)0x0) {
            (**(code **)(*local_54 + 4))();
          }
          local_54 = (int *)0x0;
        }
        else {
          if (piVar2[5] != 0) {
            local_3c = &stack0xffffff84;
            FUN_004377f0(local_60,(undefined4 *)piVar2[5],0);
          }
          if (local_60 == (int *)0x0) goto LAB_0047709a;
          piVar3 = FUN_00418130(local_60,(int *)&local_58);
          local_3c = &stack0xffffff8c;
          local_4._0_1_ = 5;
          FUN_00472120(local_5c,(undefined4 *)*piVar3);
          if (local_58 != (int *)0x0) {
            (**(code **)(*local_58 + 4))();
          }
          local_58 = (int *)0x0;
        }
        local_38[0] = 0;
        local_38[1] = 0;
        local_38[2] = 0;
        local_38[3] = 0;
        local_38[4] = 0;
        local_38[5] = 0;
        local_20 = (int *)0x0;
        local_1c = (undefined4 *)0x0;
        local_3c = &stack0xffffff8c;
        piVar3 = (int *)piVar2[3];
        if (local_60 == (int *)0x0) {
          local_3c = &stack0xffffff88;
          bVar1 = FUN_00445d30(param_3,(int *)0x0,piVar3);
          if (bVar1) {
            local_3c = &stack0xffffff88;
            FUN_00445ba0(param_3,local_38,(int *)piVar2[3],(int *)0x0);
LAB_0047720e:
            if (((cStack_18 != '\0') && (local_20 != (int *)0x0)) && (local_1c != (undefined4 *)0x0)
               ) {
              piVar3 = FUN_00418130(param_3,(int *)&local_48);
              local_3c = &stack0xffffff84;
              local_4._0_1_ = 0xd;
              ScriptQueue::sendBehavior(local_5c,local_20,local_1c,(undefined4 *)*piVar3);
              if (local_48 != (int *)0x0) {
                (**(code **)(*local_48 + 4))();
              }
              local_48 = (int *)0x0;
            }
          }
          local_4._0_1_ = 4;
          FUN_0043ef40(local_38);
          local_4._0_1_ = 3;
          if (local_60 != (int *)0x0) {
            (**(code **)(*local_60 + 4))();
          }
        }
        else {
          local_4._0_1_ = 9;
          piVar4 = FUN_00418130(param_3,(int *)&piStack_50);
          local_3c = &stack0xffffff88;
          local_4._0_1_ = 0xb;
          bVar1 = FUN_00445d30(local_60,(int *)*piVar4,piVar3);
          local_4._0_1_ = 7;
          if (piStack_50 != (int *)0x0) {
            (**(code **)(*piStack_50 + 4))();
          }
          piStack_50 = (int *)0x0;
          if (bVar1) {
            piVar3 = FUN_00418130(param_3,(int *)&piStack_4c);
            local_3c = &stack0xffffff88;
            local_4._0_1_ = 0xc;
            FUN_00445ba0(local_60,local_38,(int *)piVar2[3],(int *)*piVar3);
            if (piStack_4c != (int *)0x0) {
              (**(code **)(*piStack_4c + 4))();
            }
            piStack_4c = (int *)0x0;
            goto LAB_0047720e;
          }
          local_4._0_1_ = 4;
          FUN_0043ef40(local_38);
          local_4._0_1_ = 3;
          if (local_60 != (int *)0x0) {
            (**(code **)(*local_60 + 4))();
          }
        }
        piVar2 = (int *)*piVar2;
        local_60 = (int *)0x0;
      } while (piVar2 != (int *)*(int *)((int)local_44 + 0x10));
    }
    local_4._0_1_ = 2;
    if (local_5c != (int *)0x0) {
      (**(code **)(*local_5c + 4))();
    }
    local_5c = (int *)0x0;
    if (local_40 != (int *)0x0) {
      (**(code **)(*local_40 + 4))();
    }
  }
  *param_1 = 0;
  return;
}

// ===== 0x4772f0  TriggerManager::checkObjectTriggers  (2152 байт)  [low: обход таблицы триггеров]
uint __thiscall TriggerManager::checkObjectTriggers(void *this,void *param_1,void *param_2)

{
  bool bVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  int **ppiVar5;
  uint uVar6;
  undefined4 uVar7;
  int iVar8;
  int *local_88;
  int *local_84;
  int *local_80;
  int *local_7c;
  void *local_78;
  int *local_74;
  int *local_70;
  uint local_6c;
  int *local_68;
  int *local_64;
  int *piStack_60;
  int *piStack_5c;
  int *local_58;
  int *local_54;
  int *piStack_50;
  int *piStack_4c;
  int *local_48;
  int *local_44;
  int *local_40;
  int *local_3c;
  int local_38;
  int *local_34;
  undefined4 *local_30;
  undefined4 *local_2c;
  undefined4 *local_28;
  undefined4 *local_24;
  int *local_20;
  undefined4 *local_1c;
  int iStack_14;
  int iStack_10;
  
  local_6c = 0;
  local_78 = this;
  FUN_00418130(param_1,(int *)&local_68);
  local_4._0_1_ = 2;
  FUN_00424150(param_1,(int *)&local_84);
  local_4._0_1_ = 3;
  FUN_00444ad0(param_2,(int *)&local_70);
  if (*(undefined4 **)((int)this + 0x10) == (undefined4 *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)**(undefined4 **)((int)this + 0x10);
  }
  local_80 = (int *)0x0;
  local_4._0_1_ = 5;
  local_74 = (int *)0x0;
  local_7c = piVar2;
  if (piVar2 != *(int **)((int)this + 0x10)) {
    do {
      local_3c = (int *)&stack0xffffff64;
      local_7c = piVar2;
      FUN_00448bf0(local_68,&local_88,(undefined4 *)piVar2[2]);
      local_38 = 0;
      local_34 = (int *)0x0;
      local_30 = (undefined4 *)0x0;
      local_2c = (undefined4 *)0x0;
      local_28 = (undefined4 *)0x0;
      local_24 = (undefined4 *)0x0;
      local_20 = (int *)0x0;
      local_1c = (undefined4 *)0x0;
      local_3c = (int *)&stack0xffffff64;
      piVar4 = (int *)piVar2[3];
      if (local_88 == (int *)0x0) {
        local_3c = (int *)&stack0xffffff60;
        local_4._0_1_ = 7;
        bVar1 = FUN_00445d30(param_2,(int *)0x0,piVar4);
        if (bVar1) {
          local_3c = (int *)&stack0xffffff60;
          FUN_00445ba0(param_2,&local_38,(int *)piVar2[3],(int *)0x0);
          piVar4 = local_80;
LAB_004775cc:
          local_80 = piVar4;
          if (*(char *)((int)local_78 + 0x24) == '\0') {
            if (local_30 != (undefined4 *)0x0) {
              piVar2 = FUN_00445070(param_2,(int *)&local_58);
              if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
                (*(code *)**(undefined4 **)*piVar2)();
              }
              piVar4 = local_7c;
              if ((int *)local_7c[4] != (int *)0x0) {
                (**(code **)(*(int *)local_7c[4] + 4))();
              }
              piVar4[4] = *piVar2;
              local_4._0_1_ = 7;
              if (local_58 != (int *)0x0) {
                (**(code **)(*local_58 + 4))();
              }
              local_3c = (int *)&stack0xffffff5c;
              local_58 = (int *)0x0;
              FUN_004377f0(param_2,local_30,0);
              piVar2 = local_7c;
            }
            if ((local_88 != (int *)0x0) && (local_28 != (undefined4 *)0x0)) {
              piVar2 = FUN_00445070(local_88,(int *)&local_54);
              if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
                (*(code *)**(undefined4 **)*piVar2)();
              }
              piVar4 = local_7c;
              if ((int *)local_7c[5] != (int *)0x0) {
                (**(code **)(*(int *)local_7c[5] + 4))();
              }
              piVar4[5] = *piVar2;
              local_4._0_1_ = 7;
              if (local_54 != (int *)0x0) {
                (**(code **)(*local_54 + 4))();
              }
              local_3c = (int *)&stack0xffffff5c;
              local_54 = (int *)0x0;
              FUN_004377f0(local_88,local_28,*(int *)((int)local_78 + 0x20));
              piVar2 = local_7c;
            }
            if (0 < iStack_10) {
              uVar7 = 0;
              if (local_88 == (int *)0x0) {
                iVar8 = iStack_10;
                piVar4 = FUN_00418130(param_2,(int *)&piStack_4c);
                local_3c = (int *)&stack0xffffff5c;
                local_4._0_1_ = 0x11;
                FUN_004729c0(local_84,(int *)*piVar4,iVar8,uVar7);
                local_4._0_1_ = 7;
                if (piStack_4c != (int *)0x0) {
                  (**(code **)(*piStack_4c + 4))();
                }
                piStack_4c = (int *)0x0;
              }
              else {
                iVar8 = iStack_10;
                piVar4 = FUN_00418130(local_88,(int *)&piStack_50);
                local_3c = (int *)&stack0xffffff5c;
                local_4._0_1_ = 0x10;
                FUN_004729c0(local_84,(int *)*piVar4,iVar8,uVar7);
                local_4._0_1_ = 7;
                if (piStack_50 != (int *)0x0) {
                  (**(code **)(*piStack_50 + 4))();
                }
                piStack_50 = (int *)0x0;
              }
            }
            local_7c = (int *)(iStack_14 - *(int *)((int)local_78 + 0x20));
            ppiVar5 = &local_7c;
            if ((int)local_7c <= (int)local_74) {
              ppiVar5 = &local_74;
            }
            local_74 = *ppiVar5;
          }
          else {
            if (local_2c != (undefined4 *)0x0) {
              local_3c = (int *)&stack0xffffff5c;
              FUN_004377f0(param_2,local_2c,0);
            }
            if (local_88 == (int *)0x0) {
LAB_00477857:
              piVar4 = FUN_00418130(param_2,(int *)&local_44);
              local_3c = (int *)&stack0xffffff64;
              local_4._0_1_ = 0x13;
              FUN_00472120(local_84,(undefined4 *)*piVar4);
              local_4._0_1_ = 7;
              if (local_44 != (int *)0x0) {
                (**(code **)(*local_44 + 4))();
              }
              local_44 = (int *)0x0;
            }
            else {
              if (local_24 != (undefined4 *)0x0) {
                local_3c = (int *)&stack0xffffff5c;
                FUN_004377f0(local_88,local_24,0);
              }
              if (local_88 == (int *)0x0) goto LAB_00477857;
              piVar4 = FUN_00418130(local_88,(int *)&local_48);
              local_3c = (int *)&stack0xffffff64;
              local_4._0_1_ = 0x12;
              FUN_00472120(local_84,(undefined4 *)*piVar4);
              local_4._0_1_ = 7;
              if (local_48 != (int *)0x0) {
                (**(code **)(*local_48 + 4))();
              }
              local_48 = (int *)0x0;
            }
            if ((local_20 != (int *)0x0) && (local_1c != (undefined4 *)0x0)) {
              piVar4 = FUN_00418130(param_2,(int *)&local_40);
              local_3c = (int *)&stack0xffffff5c;
              local_4._0_1_ = 0x14;
              ScriptQueue::sendBehavior(local_84,local_20,local_1c,(undefined4 *)*piVar4);
              local_4._0_1_ = 7;
              if (local_40 != (int *)0x0) {
                (**(code **)(*local_40 + 4))();
              }
              local_40 = (int *)0x0;
            }
          }
          local_4._0_1_ = 6;
          FUN_0043ef40(&local_38);
          local_4._0_1_ = 5;
          this = local_78;
          if (local_88 != (int *)0x0) {
            (**(code **)(*local_88 + 4))();
            this = local_78;
          }
        }
        else {
          local_4._0_1_ = 6;
          FUN_0043ef40(&local_38);
          local_4._0_1_ = 5;
          if (local_88 != (int *)0x0) {
            (**(code **)(*local_88 + 4))();
          }
        }
      }
      else {
        local_4._0_1_ = 9;
        piVar3 = FUN_00418130(param_2,(int *)&local_64);
        local_3c = (int *)&stack0xffffff60;
        local_4._0_1_ = 0xb;
        bVar1 = FUN_00445d30(local_88,(int *)*piVar3,piVar4);
        local_4._0_1_ = 7;
        if (local_64 != (int *)0x0) {
          (**(code **)(*local_64 + 4))();
        }
        local_64 = (int *)0x0;
        if (bVar1) {
          piVar4 = FUN_00418130(param_2,(int *)&piStack_60);
          local_3c = (int *)&stack0xffffff60;
          local_4._0_1_ = 0xc;
          FUN_00445ba0(local_88,&local_38,(int *)piVar2[3],(int *)*piVar4);
          local_4._0_1_ = 7;
          if (piStack_60 != (int *)0x0) {
            (**(code **)(*piStack_60 + 4))();
          }
          piStack_60 = (int *)0x0;
          if (local_30 != (undefined4 *)0x0) {
            local_3c = (int *)&stack0xffffff60;
            bVar1 = wstring_equals(local_30,STR_inv);
            if (!bVar1) {
              if (local_34 != (int *)0x0) {
                (**(code **)*local_34)();
              }
              piVar4 = local_34;
              if (local_80 != (int *)0x0) {
                (**(code **)(*local_80 + 4))();
                piVar4 = local_34;
              }
              goto LAB_004775cc;
            }
          }
          piVar2 = FUN_00418130(local_88,(int *)&piStack_5c);
          if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
            (*(code *)**(undefined4 **)*piVar2)();
          }
          if (local_80 != (int *)0x0) {
            (**(code **)(*local_80 + 4))();
          }
          local_80 = (int *)*piVar2;
          local_4._0_1_ = 7;
          if (piStack_5c != (int *)0x0) {
            (**(code **)(*piStack_5c + 4))();
          }
          piStack_5c = (int *)0x0;
          piVar2 = local_7c;
          piVar4 = local_80;
          goto LAB_004775cc;
        }
        local_4._0_1_ = 6;
        FUN_0043ef40(&local_38);
        local_4._0_1_ = 5;
        this = local_78;
        if (local_88 != (int *)0x0) {
          (**(code **)(*local_88 + 4))();
          this = local_78;
        }
      }
      piVar2 = (int *)*piVar2;
      local_88 = (int *)0x0;
      local_7c = piVar2;
    } while (piVar2 != (int *)*(int *)((int)this + 0x10));
  }
  local_3c = (int *)&stack0xffffff60;
  if (*(char *)((int)this + 0x24) == '\0') {
    local_3c = (int *)&stack0xffffff60;
    uVar6 = FUN_00476bb0(this,param_1,param_2);
    *(undefined1 *)((int)this + 0x24) = 1;
    if (local_74 != (int *)0x0) {
      if ((*(char *)((int)local_78 + 0x25) == '\0') || (local_80 == (int *)0x0)) {
        piVar2 = FUN_0047e520(&local_40,local_74,*(undefined1 *)((int)local_78 + 4),
                              *(undefined4 *)((int)local_78 + 8));
        uVar6 = 2;
      }
      else {
        local_3c = (int *)&stack0xffffff5c;
        piVar2 = FUN_0047f660((int *)&local_44);
        uVar6 = 1;
      }
      piVar2 = (int *)*piVar2;
      local_6c = uVar6;
      local_3c = piVar2;
      if (piVar2 != (int *)0x0) {
        (**(code **)*piVar2)();
      }
      if ((uVar6 & 2) != 0) {
        uVar6 = uVar6 & 0xfffffffd;
        local_6c = uVar6;
        if (local_40 != (int *)0x0) {
          (**(code **)(*local_40 + 4))();
        }
        local_40 = (int *)0x0;
      }
      if ((uVar6 & 1) != 0) {
        if (local_44 != (int *)0x0) {
          (**(code **)(*local_44 + 4))();
        }
        local_44 = (int *)0x0;
      }
      local_48 = (int *)&stack0xffffff5c;
      uVar6 = FUN_00444d30(param_2,piVar2,param_1,'\0');
      local_4._0_1_ = 5;
      if (piVar2 != (int *)0x0) {
        uVar6 = (**(code **)(*piVar2 + 4))();
      }
    }
    local_4._0_1_ = 4;
    if (local_80 != (int *)0x0) {
      uVar6 = (**(code **)(*local_80 + 4))();
    }
    local_4._0_1_ = 3;
    if (local_70 != (int *)0x0) {
      uVar6 = (**(code **)(*local_70 + 4))();
    }
    local_70 = (int *)0x0;
    local_4._0_1_ = 2;
    if (local_84 != (int *)0x0) {
      uVar6 = (**(code **)(*local_84 + 4))();
    }
    local_84 = (int *)0x0;
    if (local_68 != (int *)0x0) {
      uVar6 = (**(code **)(*local_68 + 4))();
    }
    uVar6 = uVar6 & 0xffffff00;
  }
  else {
    uVar7 = FUN_00476da0(this,param_1,param_2);
    local_4._0_1_ = 4;
    if (local_80 != (int *)0x0) {
      uVar7 = (**(code **)(*local_80 + 4))();
    }
    local_4._0_1_ = 3;
    if (local_70 != (int *)0x0) {
      uVar7 = (**(code **)(*local_70 + 4))();
    }
    local_70 = (int *)0x0;
    local_4._0_1_ = 2;
    if (local_84 != (int *)0x0) {
      uVar7 = (**(code **)(*local_84 + 4))();
    }
    local_84 = (int *)0x0;
    if (local_68 != (int *)0x0) {
      uVar7 = (**(code **)(*local_68 + 4))();
    }
    uVar6 = CONCAT31((int3)((uint)uVar7 >> 8),1);
  }
  return uVar6;
}

// ===== 0x477b60  FUN_00477b60  (84 байт)
void __thiscall FUN_00477b60(void *this,undefined4 *param_1,int *param_2,int *param_3)

{
  int *_Memory;
  
  while (_Memory = param_2, _Memory != param_3) {
    param_2 = (int *)*_Memory;
    if (_Memory != *(int **)((int)this + 4)) {
      *(int *)_Memory[1] = *_Memory;
      *(int *)(*_Memory + 4) = _Memory[1];
      FUN_00476ad0((int)_Memory);
      _free(_Memory);
      *(int *)((int)this + 8) = *(int *)((int)this + 8) + -1;
    }
  }
  *param_1 = _Memory;
  return;
}

// ===== 0x477bc0  FUN_00477bc0  (171 байт)
void __thiscall FUN_00477bc0(void *this,uint param_1)

{
  char *pcVar1;
  char *pcVar2;
  undefined1 local_50 [4];
  undefined1 local_4c;
  undefined4 local_3c;
  undefined4 local_38;
  undefined **local_34 [10];
  
  if (0xfffffffU - *(int *)((int)this + 8) < param_1) {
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

// ===== 0x477c70  FUN_00477c70  (60 байт)
void __fastcall FUN_00477c70(void *param_1)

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
  FUN_00477b60(param_1,&local_4,piVar2,piVar1);
  _free(*(void **)((int)param_1 + 4));
  *(undefined4 *)((int)param_1 + 4) = 0;
  *(undefined4 *)((int)param_1 + 8) = 0;
  return;
}

// ===== 0x477cb0  FUN_00477cb0  (147 байт)
void __fastcall FUN_00477cb0(int param_1)

{
  int *piVar1;
  int *piVar2;
  int local_10;
  
  local_10 = param_1;
  if (*(int **)(param_1 + 0x1c) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x1c) + 4))();
  }
  *(undefined4 *)(param_1 + 0x1c) = 0;
  if (*(int **)(param_1 + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x18) + 4))();
  }
  *(undefined4 *)(param_1 + 0x18) = 0;
  piVar1 = *(int **)(param_1 + 0x10);
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*piVar1;
  }
  FUN_00477b60((void *)(param_1 + 0xc),&local_10,piVar2,piVar1);
  _free(*(void **)(param_1 + 0x10));
  *(undefined4 *)(param_1 + 0x10) = 0;
  *(undefined4 *)(param_1 + 0x14) = 0;
  return;
}

// ===== 0x477d50  FUN_00477d50  (166 байт)
undefined4 * __thiscall FUN_00477d50(void *this,undefined1 param_1,undefined1 param_2)

{
  undefined4 uVar1;
  
  *(undefined1 *)((int)this + 4) = param_2;
  *(undefined4 *)((int)this + 8) = 2;
  *(undefined ***)this = &PTR_LAB_004e5454;
  uVar1 = FUN_00476ab0();
  *(undefined4 *)((int)this + 0x10) = uVar1;
  *(undefined4 *)((int)this + 0x14) = 0;
  *(undefined4 *)((int)this + 0x18) = 0;
  *(undefined4 *)((int)this + 0x1c) = 0;
  *(undefined1 *)((int)this + 0x24) = 0;
  *(undefined1 *)((int)this + 0x25) = param_1;
  *(undefined4 *)((int)this + 0x20) = 0;
  if (STR_string != (undefined4 *)0x0) {
    (**(code **)*STR_string)();
  }
  if (*(int **)((int)this + 0x1c) == (int *)0x0) {
    *(undefined4 **)((int)this + 0x1c) = STR_string;
  }
  else {
    (**(code **)(**(int **)((int)this + 0x1c) + 4))();
    *(undefined4 **)((int)this + 0x1c) = STR_string;
  }
  return this;
}

// ===== 0x477e00  FUN_00477e00  (194 байт)
void __thiscall FUN_00477e00(void *this,int *param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  int *local_1c;
  int *local_18;
  undefined4 local_14;
  undefined4 local_10;
  
  local_1c = (int *)0x0;
  local_18 = (int *)0x0;
  local_14 = 0;
  local_10 = 0;
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
  }
  local_18 = param_2;
  if (param_1 != (int *)0x0) {
    (**(code **)*param_1)();
  }
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  iVar1 = *(int *)((int)this + 0x10);
  local_1c = param_1;
  puVar2 = FUN_00476b20(iVar1,*(undefined4 *)(iVar1 + 4),(int *)&local_1c);
  FUN_00477bc0((void *)((int)this + 0xc),1);
  *(undefined4 **)(iVar1 + 4) = puVar2;
  *(undefined4 **)puVar2[1] = puVar2;
  FUN_00476a20((int *)&local_1c);
  return;
}

// ===== 0x477ed0  FUN_00477ed0  (133 байт)
undefined4 * __thiscall FUN_00477ed0(void *this,undefined1 *param_1,undefined1 *param_2)

{
  undefined4 *this_00;
  undefined4 *puVar1;
  
  this_00 = operator_new(0x2c);
  puVar1 = (undefined4 *)0x0;
  if (this_00 != (undefined4 *)0x0) {
    FUN_00477d50(this_00,*param_1,*param_2);
    *this_00 = &PTR_FUN_004e546c;
    this_00[10] = 0;
    puVar1 = this_00;
  }
  *(undefined4 **)this = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return this;
}

// ===== 0x477f60  FUN_00477f60  (200 байт)
undefined4 * __cdecl FUN_00477f60(undefined4 *param_1,int *param_2,undefined4 *param_3)

{
  int *this;
  undefined4 *puVar1;
  int *local_1c;
  undefined4 local_18;
  int *local_14;
  undefined1 *puStack_10;
  
  local_18 = 0;
  puVar1 = FUN_00477ed0(&local_1c,&stack0x00000010,&stack0x00000014);
  this = (int *)*puVar1;
  local_4._0_1_ = 3;
  local_14 = this;
  if (this != (int *)0x0) {
    (**(code **)*this)();
  }
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  puStack_10 = &stack0xffffffd4;
  local_1c = (int *)0x0;
  FUN_00477e00(this,param_2,param_3);
  *param_1 = this;
  if (this != (int *)0x0) {
    (**(code **)*this)();
  }
  local_18 = 1;
  if (this != (int *)0x0) {
    (**(code **)(*this + 4))();
  }
  return param_1;
}

// ===== 0x478030  FUN_00478030  (233 байт)
undefined4 * __cdecl
FUN_00478030(undefined4 *param_1,int *param_2,undefined4 *param_3,int *param_4,undefined4 *param_5)

{
  int *this;
  undefined4 *puVar1;
  int *local_1c;
  undefined4 local_18;
  int *local_14;
  undefined1 *puStack_10;
  
  local_18 = 0;
  puVar1 = FUN_00477ed0(&local_1c,&stack0x00000018,&stack0x0000001c);
  this = (int *)*puVar1;
  local_4._0_1_ = 5;
  local_14 = this;
  if (this != (int *)0x0) {
    (**(code **)*this)();
  }
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  puStack_10 = &stack0xffffffd4;
  local_1c = (int *)0x0;
  FUN_00477e00(this,param_2,param_3);
  puStack_10 = &stack0xffffffd4;
  FUN_00477e00(this,param_4,param_5);
  *param_1 = this;
  if (this != (int *)0x0) {
    (**(code **)*this)();
  }
  local_18 = 1;
  if (this != (int *)0x0) {
    (**(code **)(*this + 4))();
  }
  return param_1;
}

// ===== 0x478120  FUN_00478120  (233 байт)
undefined4 * __cdecl
FUN_00478120(undefined4 *param_1,int *param_2,undefined4 *param_3,undefined4 *param_4,
            undefined4 *param_5)

{
  int *this;
  undefined4 *puVar1;
  int *local_1c;
  undefined4 local_18;
  int *local_14;
  undefined1 *puStack_10;
  
  local_18 = 0;
  puVar1 = FUN_00477ed0(&local_1c,&stack0x00000018,&stack0x0000001c);
  this = (int *)*puVar1;
  local_4._0_1_ = 5;
  local_14 = this;
  if (this != (int *)0x0) {
    (**(code **)*this)();
  }
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  puStack_10 = &stack0xffffffd4;
  local_1c = (int *)0x0;
  FUN_00477e00(this,param_2,param_3);
  puStack_10 = &stack0xffffffd4;
  FUN_004769b0(this,param_4,param_5);
  *param_1 = this;
  if (this != (int *)0x0) {
    (**(code **)*this)();
  }
  local_18 = 1;
  if (this != (int *)0x0) {
    (**(code **)(*this + 4))();
  }
  return param_1;
}

// ===== 0x478210  FUN_00478210  (37 байт)
void __fastcall FUN_00478210(void *param_1)

{
  *(int *)((int)param_1 + 0x28) = *(int *)((int)param_1 + 0x28) + -1;
  if ((*(int *)((int)param_1 + 0x28) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_00477cb0((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x478240  FUN_00478240  (5 байт)
void __fastcall thunk_FUN_00477cb0(int param_1)

{
  int *piVar1;
  int *piVar2;
  int iStack_10;
  uint uStack_4;
  
  uStack_4 = 1;
  iStack_10 = param_1;
  if (*(int **)(param_1 + 0x1c) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x1c) + 4))();
  }
  *(undefined4 *)(param_1 + 0x1c) = 0;
  uStack_4 = uStack_4 & 0xffffff00;
  if (*(int **)(param_1 + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x18) + 4))();
  }
  *(undefined4 *)(param_1 + 0x18) = 0;
  piVar1 = *(int **)(param_1 + 0x10);
  uStack_4 = 0xffffffff;
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*piVar1;
  }
  FUN_00477b60((void *)(param_1 + 0xc),&iStack_10,piVar2,piVar1);
  _free(*(void **)(param_1 + 0x10));
  *(undefined4 *)(param_1 + 0x10) = 0;
  *(undefined4 *)(param_1 + 0x14) = 0;
  return;
}

// ===== 0x478250  FUN_00478250  (27 байт)
void __fastcall FUN_00478250(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[2] = 1;
  *param_1 = &PTR_LAB_004e5484;
  *(undefined1 *)(param_1 + 3) = 0;
  *(undefined1 *)((int)param_1 + 0xd) = 0;
  return;
}

// ===== 0x478270  FUN_00478270  (68 байт)
void FUN_00478270(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0xfc))();
  return;
}

// ===== 0x4782c0  FUN_004782c0  (561 байт)
uint __thiscall FUN_004782c0(void *this,int param_1,void *param_2,void *param_3)

{
  bool bVar1;
  int *piVar2;
  int iVar3;
  int **ppiVar4;
  undefined4 *puVar5;
  int *local_48;
  int *local_44;
  int *piStack_40;
  int *local_3c;
  undefined1 *local_38;
  int *local_34;
  undefined4 local_30;
  int *local_2c;
  undefined4 local_28;
  int *local_24 [2];
  int *local_1c [2];
  int *local_14 [2];
  
  *(undefined1 *)((int)this + 0xd) = 1;
  FUN_00444690(param_2,local_24);
  FUN_00444690(param_3,local_14);
  piVar2 = FUN_00444b00(param_2,(int *)&local_48);
  local_4._0_1_ = 3;
  if (local_48 == (int *)0x0) goto LAB_004784cc;
  FUN_0044bac0(local_48,&local_2c);
  FUN_0044bae0(local_48,local_1c);
  if (*(int *)(param_1 + 0x80) == 3) {
    iVar3 = ((int)local_24[0] + (int)local_14[0]) / 2;
    if (iVar3 - DAT_512da0 < (int)local_2c) {
      iVar3 = DAT_512da0 + (int)local_2c;
    }
    else if ((int)local_1c[0] < DAT_512da0 + iVar3) {
      iVar3 = (int)local_1c[0] - DAT_512da0;
    }
    local_44 = (int *)(DAT_512da0 + iVar3);
    ppiVar4 = &local_44;
    if ((int)local_1c[0] <= DAT_512da0 + iVar3) {
      ppiVar4 = local_1c;
    }
    local_44 = (int *)(iVar3 - DAT_512da0);
    local_3c = *ppiVar4;
    ppiVar4 = &local_2c;
    if ((int)local_2c <= iVar3 - DAT_512da0) {
      ppiVar4 = &local_44;
    }
    local_34 = *ppiVar4;
    local_30 = local_28;
    if ((int)local_14[0] <= (int)local_24[0]) {
      if (local_24[0] == local_14[0]) {
        local_38 = &stack0xffffffa4;
        local_4._0_1_ = 4;
        puVar5 = STR_woody;
        piVar2 = FUN_00418130(param_2,(int *)&local_44);
        local_38 = &stack0xffffffa0;
        local_4._0_1_ = 6;
        bVar1 = wstring_equals((undefined4 *)*piVar2,puVar5);
        local_4._0_1_ = 3;
        if (local_44 != (int *)0x0) {
          (**(code **)(*local_44 + 4))();
        }
        if (bVar1) goto LAB_00478430;
      }
      local_34 = local_3c;
    }
  }
  else {
    local_34 = local_24[0];
    local_30 = local_28;
  }
LAB_00478430:
  local_38 = &stack0xffffffa4;
  *(undefined4 *)((int)param_2 + 0x38) = 0;
  ppiVar4 = &local_34;
  local_4._0_1_ = 7;
  piVar2 = FUN_00418130(local_48,(int *)&local_44);
  local_38 = &stack0xffffff9c;
  local_4._0_1_ = 9;
  FUN_0044b9f0((int *)&piStack_40,*piVar2,ppiVar4);
  local_4._0_1_ = 0xb;
  if (local_44 != (int *)0x0) {
    (**(code **)(*local_44 + 4))();
  }
  local_38 = &stack0xffffff9c;
  local_44 = (int *)0x0;
  piVar2 = (int *)FUN_00444d30(param_2,piStack_40,param_1,'\x01');
  local_4._0_1_ = 3;
  if (piStack_40 != (int *)0x0) {
    piVar2 = (int *)(**(code **)(*piStack_40 + 4))();
  }
LAB_004784cc:
  if (local_48 != (int *)0x0) {
    piVar2 = (int *)(**(code **)(*local_48 + 4))();
  }
  return (uint)piVar2 & 0xffffff00;
}

// ===== 0x478500  FUN_00478500  (715 байт)
uint __thiscall FUN_00478500(void *this,int param_1,void *param_2,void *param_3)

{
  bool bVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  int *piVar5;
  undefined4 *puVar6;
  undefined3 extraout_var;
  char cVar7;
  int *local_38;
  int *local_34;
  int *local_30;
  int *piStack_2c;
  int *piStack_28;
  int *local_24;
  undefined1 *local_20 [2];
  undefined1 *apuStack_18 [2];
  undefined1 *puStack_10;
  
  if (*(char *)((int)this + 0xc) != '\0') {
    return CONCAT31((int3)((uint)ExceptionList >> 8),1);
  }
  if (*(int *)(param_1 + 0x80) != 3) {
    local_24 = (int *)&stack0xffffffb0;
    *(undefined1 *)((int)this + 0xc) = 1;
    local_38 = (int *)&stack0xffffffac;
    piVar2 = (int *)FUN_004377f0(param_3,STR_ms2,0);
    goto LAB_004787b4;
  }
  local_20[0] = &stack0xffffffb4;
  local_4._0_1_ = 3;
  local_4._1_3_ = 0;
  puVar6 = STR_fear1_loop;
  local_38 = this;
  piVar3 = FUN_00445070(param_2,(int *)&local_30);
  local_20[0] = &stack0xffffffb0;
  local_4._0_1_ = 5;
  bVar1 = wstring_equals((undefined4 *)*piVar3,puVar6);
  if (bVar1) {
LAB_0047860e:
    bVar1 = true;
  }
  else {
    local_20[0] = &stack0xffffffb4;
    local_4._0_1_ = 6;
    puVar6 = STR_fear3_loop;
    piVar3 = FUN_00445070(param_2,(int *)&local_34);
    local_20[0] = &stack0xffffffb0;
    local_4._0_1_ = 8;
    bVar1 = wstring_equals((undefined4 *)*piVar3,puVar6);
    local_4._0_1_ = 5;
    if (local_34 != (int *)0x0) {
      (**(code **)(*local_34 + 4))();
    }
    local_34 = (int *)0x0;
    if (bVar1) goto LAB_0047860e;
    bVar1 = false;
  }
  local_4._0_1_ = 2;
  if (local_30 != (int *)0x0) {
    (**(code **)(*local_30 + 4))();
  }
  local_30 = (int *)0x0;
  if (bVar1) {
    iVar4 = FUN_00435810(param_1);
    piVar3 = *(int **)(&STR_kill1 + iVar4 * 4);
    local_24 = piVar3;
    if (piVar3 != (int *)0x0) {
      (**(code **)*piVar3)();
    }
    cVar7 = '\x01';
    apuStack_18[0] = &stack0xffffffb0;
    puStack_10 = &stack0xffffffa4;
    local_4._0_1_ = 0xb;
    piVar2 = piVar3;
    piVar5 = FUN_00418130(param_2,(int *)&piStack_28);
    puStack_10 = &stack0xffffffa0;
    local_4._0_1_ = 0xd;
    puVar6 = FUN_00477f60(&piStack_2c,(int *)*piVar5,piVar2);
    puStack_10 = &stack0xffffffac;
    local_4._0_1_ = 0x10;
    FUN_00444d30(param_3,(int *)*puVar6,param_1,cVar7);
    local_4._0_1_ = 0xf;
    if (piStack_2c != (int *)0x0) {
      (**(code **)(*piStack_2c + 4))();
    }
    piStack_2c = (int *)0x0;
    if (piStack_28 != (int *)0x0) {
      (**(code **)(*piStack_28 + 4))();
    }
    piStack_28 = (int *)0x0;
    *(undefined1 *)(local_38 + 3) = 1;
    piVar2 = local_38;
  }
  else {
    FUN_00444690(param_2,apuStack_18);
    FUN_00444690(param_3,local_20);
    local_38 = (int *)0x0;
    local_4._0_1_ = 0x11;
    if ((int)apuStack_18[0] < (int)local_20[0]) {
      piVar3 = &STR_ms3;
    }
    else {
      piVar3 = &STR_ms1;
    }
    FUN_0045f670(&local_38,piVar3);
    piVar2 = FUN_00445070(param_3,(int *)&local_24);
    piVar3 = local_38;
    puStack_10 = &stack0xffffffb0;
    local_4._0_1_ = 0x12;
    bVar1 = wstring_equals(local_38,(undefined4 *)*piVar2);
    piVar2 = (int *)CONCAT31(extraout_var,bVar1);
    if (local_24 != (int *)0x0) {
      piVar2 = (int *)(**(code **)(*local_24 + 4))();
    }
    local_24 = (int *)0x0;
    if (!bVar1) {
      puStack_10 = &stack0xffffffac;
      piVar2 = (int *)FUN_004377f0(param_3,piVar3,0);
    }
  }
  if (piVar3 != (int *)0x0) {
    piVar2 = (int *)(**(code **)(*piVar3 + 4))();
  }
LAB_004787b4:
  return (uint)piVar2 & 0xffffff00;
}

// ===== 0x4787d0  FUN_004787d0  (155 байт)
undefined4 * __cdecl FUN_004787d0(undefined4 *param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(0x14);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    FUN_00478250(piVar1);
    *piVar1 = (int)&PTR_FUN_004e549c;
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

// ===== 0x478870  FUN_00478870  (1070 байт)
uint __thiscall FUN_00478870(void *this,int *param_1,void *param_2,int *param_3)

{
  bool bVar1;
  undefined3 extraout_var;
  int *piVar2;
  int *piVar3;
  int iVar4;
  undefined4 uVar5;
  uint uVar6;
  undefined4 *puVar7;
  int *unaff_EBX;
  int *unaff_EBP;
  int *unaff_ESI;
  char cVar8;
  int *local_44;
  int *local_40;
  int *local_3c;
  int *local_38;
  int *local_34;
  int *local_30;
  int *local_2c;
  int *local_28;
  undefined1 *local_24;
  undefined1 *local_20;
  undefined4 local_1c [2];
  undefined1 local_14 [4];
  undefined1 uStack_10;
  
  if (*(char *)((int)this + 0xc) == '\0') {
    *(undefined1 *)((int)this + 0xc) = 1;
    iVar4 = param_1[0x20];
    if (iVar4 == 3) {
      piVar2 = (int *)FUN_00444690(param_2,local_1c);
      iVar4 = *piVar2;
      piVar2 = (int *)FUN_00444690(param_3,(undefined4 *)local_14);
      cVar8 = '\x01';
      local_20 = &stack0xffffffa4;
      if (*piVar2 < iVar4) {
        local_24 = &stack0xffffff98;
        local_4._0_1_ = 0x16;
        puVar7 = STR_fear3;
        local_20 = &stack0xffffffa4;
        piVar2 = FUN_00418130(param_2,(int *)&local_2c);
        local_24 = &stack0xffffff94;
        local_4._0_1_ = 0x18;
        puVar7 = FUN_00477f60(&local_3c,(int *)*piVar2,puVar7);
        local_20 = &stack0xffffffa0;
        local_4._0_1_ = 0x1b;
        uVar6 = FUN_00444d30(param_2,(int *)*puVar7,param_1,cVar8);
        if (local_3c != (int *)0x0) {
          uVar6 = (**(code **)(*local_3c + 4))();
        }
        local_3c = (int *)0x0;
        local_34 = local_2c;
      }
      else {
        local_24 = &stack0xffffff98;
        local_4._0_1_ = 0x1d;
        puVar7 = STR_fear1;
        piVar2 = FUN_00418130(param_2,(int *)&local_28);
        local_24 = &stack0xffffff94;
        local_4._0_1_ = 0x1f;
        puVar7 = FUN_00477f60(&local_38,(int *)*piVar2,puVar7);
        local_20 = &stack0xffffffa0;
        local_4._0_1_ = 0x22;
        uVar6 = FUN_00444d30(param_2,(int *)*puVar7,param_1,cVar8);
        if (local_38 != (int *)0x0) {
          uVar6 = (**(code **)(*local_38 + 4))();
        }
        local_38 = (int *)0x0;
        local_34 = local_28;
      }
    }
    else {
      local_4._1_3_ = 0;
      if (iVar4 == 4) {
        cVar8 = '\x01';
        local_20 = &stack0xffffffa4;
        local_24 = &stack0xffffff98;
        local_4._0_1_ = 0x24;
        puVar7 = STR_lose;
        piVar2 = FUN_00418130(param_2,(int *)&local_30);
        local_24 = &stack0xffffff94;
        local_4._0_1_ = 0x26;
        puVar7 = FUN_00477f60(&local_44,(int *)*piVar2,puVar7);
        local_20 = &stack0xffffffa0;
        local_4._0_1_ = 0x29;
        uVar6 = FUN_00444d30(param_2,(int *)*puVar7,param_1,cVar8);
        if (local_44 != (int *)0x0) {
          uVar6 = (**(code **)(*local_44 + 4))();
        }
        local_44 = (int *)0x0;
        local_34 = local_30;
      }
      else {
        uVar6 = iVar4 - 5;
        if (uVar6 != 0) goto LAB_00478c87;
        cVar8 = '\x01';
        local_24 = &stack0xffffffa4;
        local_20 = &stack0xffffff98;
        local_4._0_1_ = 0xf;
        puVar7 = STR_triumph;
        piVar2 = FUN_00418130(param_2,(int *)&local_34);
        local_20 = &stack0xffffff94;
        local_4._0_1_ = 0x11;
        puVar7 = FUN_00477f60(&local_40,(int *)*piVar2,puVar7);
        local_20 = &stack0xffffffa0;
        local_4._0_1_ = 0x14;
        uVar6 = FUN_00444d30(param_2,(int *)*puVar7,param_1,cVar8);
        if (local_40 != (int *)0x0) {
          uVar6 = (**(code **)(*local_40 + 4))();
        }
        local_40 = (int *)0x0;
      }
    }
    if (local_34 != (int *)0x0) {
      uVar6 = (**(code **)(*local_34 + 4))();
    }
LAB_00478c87:
    uVar6 = uVar6 & 0xffffff00;
  }
  else {
    if (param_3 != (int *)0x0) {
      bVar1 = FUN_00445040(param_3);
      uVar6 = CONCAT31(extraout_var,bVar1);
      if (bVar1) goto LAB_00478c87;
    }
    piVar2 = operator_new(0x18);
    if (piVar2 == (int *)0x0) {
      piVar2 = (int *)0x0;
    }
    else {
      *piVar2 = (int)&PTR_FUN_004e54b4;
      piVar2[5] = 0;
    }
    local_28 = piVar2;
    if (piVar2 != (int *)0x0) {
      (**(code **)*piVar2)();
    }
    local_4._0_1_ = 3;
    local_2c = piVar2;
    if (piVar2 != (int *)0x0) {
      (**(code **)*piVar2)();
    }
    if (piVar2 != (int *)0x0) {
      (**(code **)(*piVar2 + 4))();
    }
    *(bool *)(piVar2 + 1) = param_1[0x20] == 5;
    *(bool *)((int)piVar2 + 5) = param_1[0x20] == 4;
    (**(code **)(*param_1 + 0x1c))();
    local_2c = (int *)&stack0xffffffa4;
    puStack_8._0_1_ = 7;
    piVar3 = FUN_004360c0(param_1,(int *)&local_44);
    piVar3 = (int *)(**(code **)(*(int *)*piVar3 + 0x10))();
    piVar2[4] = *(int *)(*piVar3 + 0x10);
    if (unaff_ESI != (int *)0x0) {
      (**(code **)(*unaff_ESI + 4))();
    }
    uStack_10 = 6;
    if (unaff_EBP != (int *)0x0) {
      (**(code **)(*unaff_EBP + 4))();
    }
    uStack_10 = 5;
    if (local_44 != (int *)0x0) {
      (**(code **)(*local_44 + 4))();
    }
    piVar3 = FUN_0041ae40(param_1,(int *)&local_44);
    uStack_10 = 10;
    iVar4 = FUN_00416690(*piVar3);
    piVar2[3] = iVar4;
    uStack_10 = 5;
    if (local_44 != (int *)0x0) {
      (**(code **)(*local_44 + 4))();
    }
    iVar4 = FUN_004357d0((int)param_1);
    local_34 = (int *)&stack0xffffff9c;
    piVar2[2] = iVar4;
    uStack_10 = 0xb;
    piVar3 = FUN_0042d7b0(param_1,(int *)&local_44);
    uStack_10 = 0xd;
    (**(code **)(*(int *)*piVar3 + 8))();
    local_14[0] = 5;
    if (unaff_EBX != (int *)0x0) {
      (**(code **)(*unaff_EBX + 4))();
    }
    FUN_00438550(param_1,6);
    local_14[0] = 2;
    uVar5 = (**(code **)(*piVar2 + 4))();
    uVar6 = CONCAT31((int3)((uint)uVar5 >> 8),1);
  }
  return uVar6;
}

// ===== 0x478ca0  FUN_00478ca0  (523 байт)
undefined1 __thiscall FUN_00478ca0(void *this,int *param_1,int *param_2)

{
  undefined1 uVar1;
  int *piVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  int *piVar6;
  int *piStack_20;
  int *local_1c;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  local_14 = (int *)&stack0xffffffcc;
  uStack_3 = 0;
  puVar5 = STR_woody;
  piVar2 = FUN_00418130(param_1,(int *)&local_18);
  FUN_00448bf0((void *)*piVar2,&local_1c,puVar5);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  local_10 = &stack0xffffffcc;
  local_18 = (int *)0x0;
  puVar5 = STR_neighbor;
  piVar2 = FUN_00418130(param_1,(int *)&local_14);
  FUN_00448bf0((void *)*piVar2,&piStack_20,puVar5);
  _local_4 = CONCAT31(uStack_3,0xb);
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  local_14 = (int *)0x0;
  if ((piStack_20 != (int *)0x0) && (uVar3 = FUN_0043c2b0(piStack_20,0x20), uVar3 == 0)) {
    if (piStack_20 != (int *)0x0) {
      (**(code **)(*piStack_20 + 4))();
    }
    piStack_20 = (int *)0x0;
  }
  if (param_2 == local_1c) {
    if ((*(char *)((int)this + 0xd) != '\0') || (piStack_20 == (int *)0x0)) {
      local_10 = &stack0xffffffc4;
      uVar4 = FUN_00478870(this,param_1,local_1c,piStack_20);
      if (piStack_20 != (int *)0x0) {
        (**(code **)(*piStack_20 + 4))();
      }
      piStack_20 = (int *)0x0;
      _local_4 = CONCAT31(uStack_3,1);
      if (local_1c == (int *)0x0) {
        return (char)uVar4;
      }
      (**(code **)(*local_1c + 4))();
      return (char)uVar4;
    }
    local_10 = &stack0xffffffc8;
    (**(code **)(*param_1 + 0x40))();
    piVar2 = local_1c;
    piVar6 = piStack_20;
  }
  else {
    piVar2 = piStack_20;
    piVar6 = local_1c;
    if (*(char *)((int)this + 0xd) != '\0') {
      local_10 = &stack0xffffffc4;
      uVar3 = FUN_00478500(this,(int)param_1,local_1c,piStack_20);
      uVar1 = (undefined1)uVar3;
      goto LAB_00478e6a;
    }
  }
  local_10 = &stack0xffffffc4;
  uVar3 = FUN_004782c0(this,(int)param_1,piVar2,piVar6);
  uVar1 = (undefined1)uVar3;
LAB_00478e6a:
  if (piStack_20 != (int *)0x0) {
    (**(code **)(*piStack_20 + 4))();
  }
  piStack_20 = (int *)0x0;
  _local_4 = CONCAT31(uStack_3,1);
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  return uVar1;
}

// ===== 0x478eb0  FUN_00478eb0  (153 байт)
int * __thiscall FUN_00478eb0(void *this,int *param_1)

{
  int *piVar1;
  bool bVar2;
  int *piVar3;
  int **ppiVar4;
  int iVar5;
  int *local_14;
  undefined4 local_10;
  
  bVar2 = false;
  local_10 = 0;
  if (*(int *)((int)this + 0xc) == 0) {
    local_14 = (int *)0x0;
    bVar2 = true;
    ppiVar4 = &local_14;
    local_10 = 1;
  }
  else {
    iVar5 = 0;
    if (*(int **)((int)this + 8) != (int *)0x0) {
      iVar5 = **(int **)((int)this + 8);
    }
    ppiVar4 = (int **)(iVar5 + 8);
  }
  piVar3 = local_14;
  piVar1 = *ppiVar4;
  *param_1 = (int)piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if ((bVar2) && (local_10 = 2, piVar3 != (int *)0x0)) {
    (**(code **)(*piVar3 + 4))();
  }
  return param_1;
}

// ===== 0x478f50  FUN_00478f50  (62 байт)
void __fastcall FUN_00478f50(int param_1)

{
  int *piVar1;
  int *_Memory;
  
  piVar1 = *(int **)(param_1 + 8);
  if (piVar1 == (int *)0x0) {
    _Memory = (int *)0x0;
  }
  else {
    _Memory = (int *)*piVar1;
  }
  if (_Memory != piVar1) {
    *(int *)_Memory[1] = *_Memory;
    *(int *)(*_Memory + 4) = _Memory[1];
    FUN_004359c0((int)_Memory);
    _free(_Memory);
    *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + -1;
  }
  return;
}

// ===== 0x478f90  FUN_00478f90  (142 байт)
void __thiscall FUN_00478f90(void *this,int *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  int *local_10;
  
  iVar2 = 0;
  local_10 = param_1;
  if (param_1 != (int *)0x0) {
    (**(code **)*param_1)();
  }
  local_4._0_1_ = 1;
  if (*(int **)((int)this + 8) != (int *)0x0) {
    iVar2 = **(int **)((int)this + 8);
  }
  puVar1 = FUN_00445100(iVar2,*(undefined4 *)(iVar2 + 4),(int *)&local_10);
  FUN_00446230((void *)((int)this + 4),1);
  *(undefined4 **)(iVar2 + 4) = puVar1;
  *(undefined4 **)puVar1[1] = puVar1;
  if (param_1 != (int *)0x0) {
    (**(code **)(*param_1 + 4))();
  }
  return;
}

// ===== 0x479020  FUN_00479020  (28 байт)
void __fastcall FUN_00479020(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 1) = 1;
  param_1[2] = 1;
  *param_1 = &PTR_LAB_004e5544;
  *(undefined1 *)(param_1 + 4) = 0;
  param_1[3] = 0;
  return;
}

// ===== 0x479040  FUN_00479040  (297 байт)
uint __thiscall FUN_00479040(void *this,void *param_1)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  uint uVar4;
  int *unaff_EBP;
  int *piVar5;
  int *piStack_1c;
  int *piStack_18;
  undefined1 *puStack_14;
  void *pvStack_10;
  
  uVar4 = *(uint *)((int)param_1 + 0x54);
  if (*(char *)((int)this + 0x10) == '\0') {
    *(undefined1 *)((int)this + 0x10) = 1;
    *(uint *)((int)this + 0xc) = uVar4;
  }
  if (*(int *)((int)this + 0xc) + 0x168U < uVar4) {
    *(uint *)((int)this + 0xc) = uVar4;
    iVar2 = FUN_00435810((int)param_1);
    piVar1 = *(int **)(&STR_idle1 + iVar2 * 4);
    piStack_18 = piVar1;
    if (piVar1 != (int *)0x0) {
      (**(code **)*piVar1)();
    }
    puStack_14 = &stack0xffffffc8;
    puStack_8._0_1_ = 3;
    piVar5 = piVar1;
    piVar3 = FUN_00418130(param_1,(int *)&piStack_1c);
    puStack_14 = &stack0xffffffc4;
    puStack_8._0_1_ = 5;
    FUN_00477f60((undefined4 *)&stack0xffffffe0,(int *)*piVar3,piVar5);
    puStack_8._0_1_ = 7;
    if (piStack_1c != (int *)0x0) {
      (**(code **)(*piStack_1c + 4))();
    }
    puStack_14 = &stack0xffffffc8;
    piStack_1c = (int *)0x0;
    uVar4 = FUN_00444d30(param_1,unaff_EBP,param_1,'\0');
    puStack_8._0_1_ = 2;
    if (unaff_EBP != (int *)0x0) {
      uVar4 = (**(code **)(*unaff_EBP + 4))();
    }
    if (piVar1 != (int *)0x0) {
      uVar4 = (**(code **)(*piVar1 + 4))();
    }
  }
  return uVar4 & 0xffffff00;
}

// ===== 0x479170  FUN_00479170  (155 байт)
undefined4 * __cdecl FUN_00479170(undefined4 *param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(0x18);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    FUN_00479020(piVar1);
    *piVar1 = (int)&PTR_FUN_004e555c;
    piVar1[5] = 0;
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

// ===== 0x479210  FUN_00479210  (18 байт)
void __thiscall FUN_00479210(void *this,undefined4 param_1)

{
  *(undefined ***)this = &PTR_LAB_004e558c;
  *(undefined4 *)((int)this + 4) = param_1;
  return;
}

// ===== 0x479230  FUN_00479230  (132 байт)
undefined4 * __thiscall
FUN_00479230(void *this,undefined4 *param_1,undefined4 *param_2,undefined4 param_3)

{
  
  *(undefined ***)this = &PTR_LAB_004e5598;
  *(undefined4 **)((int)this + 4) = param_1;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  *(undefined4 **)((int)this + 8) = param_2;
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
    *(undefined4 *)((int)this + 0xc) = param_3;
    return this;
  }
  *(undefined4 *)((int)this + 0xc) = param_3;
  return this;
}

// ===== 0x4792c0  FUN_004792c0  (338 байт)
void __thiscall FUN_004792c0(void *this,void *param_1)

{
  int *piVar1;
  uint uVar2;
  undefined4 *puVar3;
  char *pcVar4;
  int *piStack_20;
  int *local_1c;
  int *local_18;
  int *local_14;
  undefined1 *puStack_10;
  
  local_14 = (int *)&stack0xffffffd4;
  puVar3 = *(undefined4 **)((int)this + 4);
  uStack_3 = 0;
  piVar1 = FUN_00418130(param_1,(int *)&local_18);
  FUN_00448bf0((void *)*piVar1,&local_1c,puVar3);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  pcVar4 = "SwitchObjectsJobCallback::Do : Old object not in world";
  local_18 = (int *)0x0;
  uVar2 = FUN_0043c2b0(local_1c,0x20);
  FUN_00422c40(uVar2 != 0,pcVar4);
  FUN_00444b00(local_1c,(int *)&piStack_20);
  FUN_00422c40(piStack_20 != (int *)0x0,"SwitchObjectsJobCallback::Do : Old object not in a room");
  local_14 = (int *)&stack0xffffffd4;
  FUN_00438c80(param_1,*(undefined4 **)((int)this + 4));
  piVar1 = FUN_00418130(piStack_20,(int *)&local_14);
  puStack_10 = &stack0xffffffcc;
  FUN_0043ab40(param_1,*(undefined4 **)((int)this + 8),(undefined4 *)*piVar1);
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  if (piStack_20 != (int *)0x0) {
    (**(code **)(*piStack_20 + 4))();
  }
  piStack_20 = (int *)0x0;
  _local_4 = CONCAT31(uStack_3,1);
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  return;
}

// ===== 0x479420  FUN_00479420  (132 байт)
undefined4 * __thiscall
FUN_00479420(void *this,undefined4 *param_1,undefined4 *param_2,undefined4 param_3)

{
  
  *(undefined ***)this = &PTR_LAB_004e5614;
  *(undefined4 **)((int)this + 4) = param_1;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  *(undefined4 **)((int)this + 8) = param_2;
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
    *(undefined4 *)((int)this + 0xc) = param_3;
    return this;
  }
  *(undefined4 *)((int)this + 0xc) = param_3;
  return this;
}

// ===== 0x4794b0  FUN_004794b0  (84 байт)
void __thiscall FUN_004794b0(void *this,void *param_1)

{
  
  FUN_0043ab40(param_1,*(undefined4 **)((int)this + 4),*(undefined4 **)((int)this + 8));
  return;
}

// ===== 0x479510  FUN_00479510  (73 байт)
undefined4 * __thiscall FUN_00479510(void *this,undefined4 *param_1)

{
  
  *(undefined ***)this = &PTR_LAB_004e5620;
  *(undefined4 **)((int)this + 4) = param_1;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  return this;
}

// ===== 0x479560  FUN_00479560  (68 байт)
void __thiscall FUN_00479560(void *this,void *param_1)

{
  
  FUN_00438c80(param_1,*(undefined4 **)((int)this + 4));
  return;
}

// ===== 0x4795b0  FUN_004795b0  (87 байт)
undefined4 * __thiscall
FUN_004795b0(void *this,undefined4 *param_1,undefined1 param_2,undefined4 param_3)

{
  
  *(undefined ***)this = &PTR_LAB_004e562c;
  *(undefined4 **)((int)this + 4) = param_1;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  *(undefined1 *)((int)this + 8) = param_2;
  *(undefined4 *)((int)this + 0xc) = param_3;
  return this;
}

// ===== 0x479610  FUN_00479610  (78 байт)
void __thiscall FUN_00479610(void *this,void *param_1)

{
  
  FUN_00437f70(param_1,*(undefined4 **)((int)this + 4),(int *)(uint)*(byte *)((int)this + 8),
               *(int **)((int)this + 0xc));
  return;
}

// ===== 0x479670  FUN_00479670  (98 байт)
undefined4 * __thiscall FUN_00479670(void *this,undefined4 *param_1,undefined4 *param_2)

{
  
  *(undefined ***)this = &PTR_LAB_004e5638;
  *(undefined4 **)((int)this + 4) = param_1;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  *(undefined4 **)((int)this + 8) = param_2;
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
  }
  return this;
}

// ===== 0x4796e0  FUN_004796e0  (219 байт)
void __thiscall FUN_004796e0(void *this,void *param_1,void *param_2)

{
  int *piVar1;
  undefined4 *puVar2;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  local_10 = &stack0xffffffdc;
  puVar2 = *(undefined4 **)((int)this + 4);
  uStack_3 = 0;
  piVar1 = FUN_00418130(param_1,(int *)&local_18);
  FUN_00448bf0((void *)*piVar1,&local_14,puVar2);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  local_10 = &stack0xffffffd4;
  local_18 = (int *)0x0;
  FUN_00437ac0(param_1,param_2,*(undefined4 **)((int)this + 8),-1);
  local_10 = &stack0xffffffd4;
  FUN_00437ac0(param_1,local_14,*(undefined4 **)((int)this + 8),1);
  _local_4 = CONCAT31(uStack_3,1);
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  return;
}

// ===== 0x4797c0  FUN_004797c0  (98 байт)
undefined4 * __thiscall FUN_004797c0(void *this,undefined4 *param_1,undefined4 *param_2)

{
  
  *(undefined ***)this = &PTR_LAB_004e5644;
  *(undefined4 **)((int)this + 4) = param_1;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  *(undefined4 **)((int)this + 8) = param_2;
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
  }
  return this;
}

// ===== 0x479830  FUN_00479830  (244 байт)
void __thiscall FUN_00479830(void *this,void *param_1,void *param_2)

{
  int *piVar1;
  int iVar2;
  undefined4 *puVar3;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  local_10 = &stack0xffffffdc;
  puVar3 = *(undefined4 **)((int)this + 4);
  uStack_3 = 0;
  piVar1 = FUN_00418130(param_1,(int *)&local_14);
  FUN_00448bf0((void *)*piVar1,&local_18,puVar3);
  _local_4 = CONCAT31(uStack_3,6);
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  local_10 = &stack0xffffffdc;
  local_14 = (int *)0x0;
  iVar2 = FUN_00446020(local_18,*(undefined4 **)((int)this + 8));
  if (0 < iVar2) {
    local_10 = &stack0xffffffd4;
    FUN_00437ac0(param_1,param_2,*(undefined4 **)((int)this + 8),1);
    local_10 = &stack0xffffffd4;
    FUN_00437ac0(param_1,local_18,*(undefined4 **)((int)this + 8),-1);
  }
  _local_4 = CONCAT31(uStack_3,1);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  return;
}

// ===== 0x479930  FUN_00479930  (98 байт)
undefined4 * __thiscall FUN_00479930(void *this,undefined4 *param_1,undefined4 *param_2)

{
  
  *(undefined ***)this = &PTR_LAB_004e5650;
  *(undefined4 **)((int)this + 4) = param_1;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  *(undefined4 **)((int)this + 8) = param_2;
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
  }
  return this;
}

// ===== 0x4799a0  FUN_004799a0  (184 байт)
void __thiscall FUN_004799a0(void *this,void *param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  int *local_1c;
  int *local_18;
  undefined1 *local_14;
  undefined1 *local_10;
  
  puVar3 = *(undefined4 **)((int)this + 8);
  iVar4 = 0;
  local_14 = &stack0xffffffd8;
  local_10 = &stack0xffffffd4;
  puVar2 = *(undefined4 **)((int)this + 4);
  uStack_3 = 0;
  piVar1 = FUN_00418130(param_1,(int *)&local_18);
  puVar2 = FUN_00448bf0((void *)*piVar1,&local_1c,puVar2);
  local_10 = &stack0xffffffd4;
  FUN_004377f0((void *)*puVar2,puVar3,iVar4);
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  local_1c = (int *)0x0;
  _local_4 = CONCAT31(uStack_3,1);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  return;
}

// ===== 0x479a60  FUN_00479a60  (73 байт)
undefined4 * __thiscall FUN_00479a60(void *this,undefined4 *param_1)

{
  
  *(undefined ***)this = &PTR_LAB_004e565c;
  *(undefined4 **)((int)this + 4) = param_1;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  return this;
}

// ===== 0x479ab0  FUN_00479ab0  (77 байт)
void __thiscall FUN_00479ab0(void *this,void *param_1)

{
  
  FUN_0047b150(param_1,*(undefined4 **)((int)this + 4));
  return;
}

// ===== 0x479b00  FUN_00479b00  (65 байт)
void FUN_00479b00(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x68))();
  return;
}

// ===== 0x479b50  FUN_00479b50  (65 байт)
void FUN_00479b50(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x60))();
  return;
}

// ===== 0x479ba0  FUN_00479ba0  (202 байт)
void FUN_00479ba0(undefined4 param_1,void *param_2,undefined4 *param_3)

{
  int *piVar1;
  undefined4 *puVar2;
  undefined1 *puStack00000010;
  char cVar3;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  cVar3 = '\0';
  local_10 = &stack0xffffffdc;
  puStack00000010 = &stack0xffffffd0;
  uStack_3 = 0;
  piVar1 = FUN_00418130(param_2,(int *)&local_14);
  puStack00000010 = &stack0xffffffcc;
  puVar2 = FUN_00477f60(&local_18,(int *)*piVar1,param_3);
  puStack00000010 = &stack0xffffffd8;
  FUN_00444d30(param_2,(int *)*puVar2,param_1,cVar3);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  local_18 = (int *)0x0;
  _local_4 = CONCAT31(uStack_3,2);
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  return;
}

// ===== 0x479c70  FUN_00479c70  (157 байт)
void FUN_00479c70(undefined4 param_1,void *param_2,int *param_3,undefined4 *param_4)

{
  undefined4 *puVar1;
  undefined1 *puStack00000014;
  char cVar2;
  int *local_14;
  undefined1 *local_10;
  
  cVar2 = '\0';
  local_10 = &stack0xffffffe4;
  puStack00000014 = &stack0xffffffd4;
  uStack_3 = 0;
  puVar1 = FUN_00477f60(&local_14,param_3,param_4);
  puStack00000014 = &stack0xffffffe0;
  FUN_00444d30(param_2,(int *)*puVar1,param_1,cVar2);
  _local_4 = CONCAT31(uStack_3,3);
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  return;
}

// ===== 0x479d10  FUN_00479d10  (137 байт)
void FUN_00479d10(undefined4 param_1,void *param_2)

{
  int *piVar1;
  char cVar2;
  int *local_18;
  undefined1 *local_14;
  undefined1 *local_10;
  
  cVar2 = '\0';
  local_14 = &stack0xffffffe0;
  local_10 = &stack0xffffffdc;
  uStack_3 = 0;
  piVar1 = FUN_004764b0((int *)&local_18);
  local_10 = &stack0xffffffdc;
  FUN_00444d30(param_2,(int *)*piVar1,param_1,cVar2);
  _local_4 = CONCAT31(uStack_3,2);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  return;
}

// ===== 0x479da0  FUN_00479da0  (142 байт)
void FUN_00479da0(undefined4 param_1,void *param_2)

{
  int *piVar1;
  undefined4 *puStack00000010;
  undefined4 local_24;
  char cVar2;
  int *local_14;
  undefined1 *local_10;
  
  cVar2 = '\0';
  local_10 = &stack0xffffffe4;
  puStack00000010 = &local_24;
  uStack_3 = 0;
  piVar1 = FUN_0044ac80((int *)&local_14);
  puStack00000010 = (undefined4 *)&stack0xffffffe0;
  local_24 = 0x479e0b;
  FUN_00444d30(param_2,(int *)*piVar1,param_1,cVar2);
  _local_4 = CONCAT31(uStack_3,2);
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  return;
}

// ===== 0x479e30  FUN_00479e30  (221 байт)
void FUN_00479e30(undefined4 param_1,void *param_2)

{
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  local_14 = (int *)&stack0xffffffe0;
  local_10 = &stack0xffffffdc;
  FUN_00473e20((int *)&local_14);
  local_4._0_1_ = 3;
  FUN_0044ad10((int *)&local_18);
  local_4._0_1_ = 4;
  FUN_00444d30(param_2,local_18,param_1,'\0');
  local_4._0_1_ = 3;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  local_18 = (int *)0x0;
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  return;
}

// ===== 0x479f10  FUN_00479f10  (221 байт)
void FUN_00479f10(undefined4 param_1,void *param_2)

{
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  local_14 = (int *)&stack0xffffffe0;
  local_10 = &stack0xffffffdc;
  FUN_00473e20((int *)&local_14);
  local_4._0_1_ = 4;
  FUN_0044ad10((int *)&local_18);
  local_4._0_1_ = 5;
  FUN_00444d30(param_2,local_18,param_1,'\0');
  local_4._0_1_ = 4;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  local_18 = (int *)0x0;
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  return;
}

// ===== 0x479ff0  FUN_00479ff0  (185 байт)
bool __cdecl FUN_00479ff0(void *param_1,undefined4 *param_2)

{
  int *piVar1;
  uint uVar2;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  local_10 = &stack0xffffffe0;
  uStack_3 = 0;
  piVar1 = FUN_00418130(param_1,(int *)&local_14);
  FUN_00448bf0((void *)*piVar1,&local_18,param_2);
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  local_14 = (int *)0x0;
  FUN_00422c40(local_18 != (int *)0x0,"isObjectPresent : Object not found");
  uVar2 = FUN_0043c2b0(local_18,0x20);
  _local_4 = CONCAT31(uStack_3,1);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  return uVar2 != 0;
}

// ===== 0x47a0b0  FUN_0047a0b0  (119 байт)
int * __cdecl FUN_0047a0b0(int *param_1,void *param_2,undefined4 *param_3)

{
  undefined4 *puVar1;
  bool bVar2;
  undefined4 **ppuVar3;
  
  bVar2 = FUN_00479ff0(param_2,param_3);
  ppuVar3 = &param_3;
  if (!bVar2) {
    ppuVar3 = (undefined4 **)&stack0x00000010;
  }
  puVar1 = *ppuVar3;
  *param_1 = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x47a130  FUN_0047a130  (160 байт)
undefined4 __cdecl FUN_0047a130(void *param_1,undefined4 *param_2,undefined4 *param_3)

{
  bool bVar1;
  int *piVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 uVar3;
  int *local_18;
  undefined1 *local_14;
  undefined1 *local_10;
  
  local_14 = &stack0xffffffe0;
  local_10 = &stack0xffffffd4;
  uStack_3 = 0;
  piVar2 = FUN_0047a0b0((int *)&local_18,param_1,param_2);
  local_10 = &stack0xffffffdc;
  bVar1 = wstring_equals((undefined4 *)*piVar2,param_3);
  _local_4 = CONCAT31(uStack_3,2);
  uVar3 = extraout_var;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
    uVar3 = extraout_var_00;
  }
  return CONCAT31(uVar3,bVar1);
}

// ===== 0x47a1d0  FUN_0047a1d0  (717 байт)
undefined4 * __cdecl FUN_0047a1d0(undefined4 *param_1,void *param_2,undefined4 *param_3)

{
  bool bVar1;
  int *piVar2;
  uint uVar3;
  int *piVar4;
  undefined4 *puVar5;
  int *local_1c;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  local_18 = (int *)0x0;
  local_10 = &stack0xffffffcc;
  uStack_3 = 0;
  puVar5 = STR_dog;
  piVar2 = FUN_00418130(param_2,(int *)&local_14);
  piVar2 = FUN_00448bf0((void *)*piVar2,&local_1c,puVar5);
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  piVar2 = (int *)*piVar2;
  local_18 = piVar2;
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  local_1c = (int *)0x0;
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  if ((piVar2 != (int *)0x0) && (uVar3 = FUN_0043c2b0(piVar2,0x20), uVar3 != 0)) {
    local_10 = &stack0xffffffcc;
    puVar5 = param_3;
    piVar4 = FUN_00444b00(piVar2,(int *)&local_14);
    piVar4 = FUN_00418130((void *)*piVar4,(int *)&local_1c);
    local_10 = &stack0xffffffc8;
    bVar1 = wstring_equals((undefined4 *)*piVar4,puVar5);
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
    local_1c = (int *)0x0;
    if (local_14 != (int *)0x0) {
      (**(code **)(*local_14 + 4))();
    }
    puVar5 = STR_dog;
    if (bVar1) {
      bVar1 = STR_dog != (undefined4 *)0x0;
      *param_1 = STR_dog;
      if (bVar1) {
        (**(code **)*puVar5)();
      }
      _local_4 = CONCAT31(uStack_3,2);
      (**(code **)(*piVar2 + 4))();
      return param_1;
    }
  }
  local_10 = &stack0xffffffcc;
  puVar5 = STR_chili;
  piVar4 = FUN_00418130(param_2,(int *)&local_14);
  piVar4 = FUN_00448bf0((void *)*piVar4,&local_1c,puVar5);
  _local_4 = CONCAT31(uStack_3,0x10);
  if ((undefined4 *)*piVar4 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar4)();
  }
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  piVar4 = (int *)*piVar4;
  local_18 = piVar4;
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  local_1c = (int *)0x0;
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  if ((piVar4 != (int *)0x0) && (uVar3 = FUN_0043c2b0(piVar4,0x20), uVar3 != 0)) {
    local_10 = &stack0xffffffcc;
    piVar2 = FUN_00444b00(piVar4,(int *)&local_14);
    piVar2 = FUN_00418130((void *)*piVar2,(int *)&local_1c);
    local_10 = &stack0xffffffc8;
    bVar1 = wstring_equals((undefined4 *)*piVar2,param_3);
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
    local_1c = (int *)0x0;
    if (local_14 != (int *)0x0) {
      (**(code **)(*local_14 + 4))();
    }
    puVar5 = STR_chili;
    if (bVar1) {
      bVar1 = STR_chili != (undefined4 *)0x0;
      *param_1 = STR_chili;
      if (bVar1) {
        (**(code **)*puVar5)();
      }
      _local_4 = CONCAT31(uStack_3,2);
      (**(code **)(*piVar4 + 4))();
      return param_1;
    }
  }
  *param_1 = 0;
  _local_4 = CONCAT31(uStack_3,2);
  if (piVar4 != (int *)0x0) {
    (**(code **)(*piVar4 + 4))();
  }
  return param_1;
}

// ===== 0x47a4a0  FUN_0047a4a0  (494 байт)
int * __cdecl FUN_0047a4a0(int *param_1,void *param_2,void *param_3,undefined4 *param_4)

{
  undefined4 uVar1;
  int *piVar2;
  int *piVar3;
  undefined4 *puVar4;
  int iVar5;
  int *local_30;
  int *local_2c;
  int *piStack_28;
  int *local_24;
  undefined4 local_20;
  undefined1 *apuStack_1c [2];
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  local_20 = 0;
  local_24 = (int *)&stack0xffffffc0;
  uStack_3 = 0;
  piVar2 = FUN_00418130(param_2,(int *)&local_2c);
  FUN_00448bf0((void *)*piVar2,&local_30,param_4);
  if (local_2c != (int *)0x0) {
    (**(code **)(*local_2c + 4))();
  }
  local_2c = (int *)0x0;
  FUN_00422c40(local_30 != (int *)0x0,"CreateGoToObjXJob: Target object not found");
  piVar2 = FUN_00444b00(param_3,(int *)&local_24);
  piVar3 = FUN_00444b00(local_30,(int *)&piStack_28);
  FUN_00422c40(*piVar3 == *piVar2,"CreateGoToObjXJob: Target object not in same room as actor");
  if (piStack_28 != (int *)0x0) {
    (**(code **)(*piStack_28 + 4))();
  }
  piStack_28 = (int *)0x0;
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  piVar2 = FUN_00418130(param_3,(int *)&local_24);
  piStack_28 = (int *)&stack0xffffffc0;
  puVar4 = (undefined4 *)FUN_00445aa0(local_30,(int *)apuStack_1c,(undefined4 *)*piVar2);
  uVar1 = *puVar4;
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  iVar5 = FUN_00444690(param_3,apuStack_1c);
  uStack_10 = *(undefined4 *)(iVar5 + 4);
  apuStack_1c[0] = &stack0xffffffc0;
  puVar4 = &uStack_14;
  uStack_14 = uVar1;
  piVar2 = FUN_00444b00(param_3,(int *)&local_24);
  piVar2 = FUN_00418130((void *)*piVar2,(int *)&piStack_28);
  apuStack_1c[0] = &stack0xffffffb8;
  FUN_0044b9f0(param_1,*piVar2,puVar4);
  local_20 = 1;
  if (piStack_28 != (int *)0x0) {
    (**(code **)(*piStack_28 + 4))();
  }
  piStack_28 = (int *)0x0;
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  local_24 = (int *)0x0;
  _local_4 = CONCAT31(uStack_3,3);
  if (local_30 != (int *)0x0) {
    (**(code **)(*local_30 + 4))();
  }
  return param_1;
}

// ===== 0x47a690  FUN_0047a690  (720 байт)
void __cdecl FUN_0047a690(int *param_1,void *param_2)

{
  bool bVar1;
  undefined4 *puVar2;
  int *piVar3;
  int *piVar4;
  int *unaff_EBX;
  int *unaff_EBP;
  int *piVar5;
  int *piVar6;
  undefined4 local_38;
  undefined4 uStack_34;
  int *piStack_24;
  undefined1 *puStack_20;
  undefined1 *local_1c;
  undefined1 *puStack_18;
  void *pvStack_14;
  
  uStack_34 = 1;
  local_1c = (undefined1 *)&local_38;
  *(undefined4 *)((int)param_2 + 0x38) = 0;
  local_38 = 0;
  (**(code **)(*param_1 + 0x20))();
  FUN_00476770((int *)&stack0xffffffd8);
  piStack_24 = (int *)&stack0xffffffbc;
  puStack_20 = &stack0xffffffb8;
  pvStack_c._0_1_ = 3;
  puVar2 = FUN_00477f60(&piStack_24,STR_neighbor,STR_search);
  puStack_20 = &stack0xffffffc4;
  pvStack_c._0_1_ = 4;
  FUN_004766e0(unaff_EBX,(int *)*puVar2);
  pvStack_c._0_1_ = 3;
  if (piStack_24 != (int *)0x0) {
    (**(code **)(*piStack_24 + 4))();
  }
  puStack_20 = &stack0xffffffc0;
  FUN_0047a1d0((undefined4 *)&stack0xffffffd4,param_1,param_1);
  pvStack_c._0_1_ = 5;
  if (unaff_EBP == (int *)0x0) {
    puStack_18 = &stack0xffffffbc;
    FUN_00437f70(param_1,(undefined4 *)0x0,(int *)0x0,(int *)0x0);
    puStack_18 = &stack0xffffffb8;
    puVar2 = FUN_00477f60(&piStack_24,STR_neighbor,STR_shout2);
    pvStack_c._0_1_ = 0xd;
  }
  else {
    puStack_20 = &stack0xffffffc4;
    local_1c = &stack0xffffffc0;
    puStack_18 = &stack0xffffffbc;
    pvStack_c._0_1_ = 8;
    piVar4 = STR_wakeup;
    piVar5 = unaff_EBP;
    piVar6 = STR_neighbor;
    piVar3 = FUN_00424150(param_1,(int *)&piStack_24);
    pvStack_c._0_1_ = 10;
    ScriptQueue::sendBehavior((void *)*piVar3,piVar4,piVar5,piVar6);
    pvStack_c._0_1_ = 5;
    if (piStack_24 != (int *)0x0) {
      (**(code **)(*piStack_24 + 4))();
    }
    puStack_18 = &stack0xffffffc0;
    bVar1 = wstring_equals(unaff_EBP,STR_dog);
    puVar2 = &STR_dog_shout;
    if (!bVar1) {
      puVar2 = &STR_chili_shout;
    }
    puStack_18 = &stack0xffffffbc;
    FUN_00437f70(param_1,(undefined4 *)*puVar2,(int *)0x0,(int *)0x0);
    puStack_18 = &stack0xffffffc0;
    piVar4 = FUN_0044ac80((int *)&piStack_24);
    puStack_18 = &stack0xffffffc4;
    pvStack_c._0_1_ = 0xb;
    FUN_004766e0(unaff_EBX,(int *)*piVar4);
    pvStack_c._0_1_ = 5;
    if (piStack_24 != (int *)0x0) {
      (**(code **)(*piStack_24 + 4))();
    }
    puStack_18 = &stack0xffffffb8;
    puVar2 = FUN_00477f60(&piStack_24,STR_neighbor,STR_shout0_light);
    pvStack_c._0_1_ = 0xc;
  }
  puStack_18 = &stack0xffffffc4;
  FUN_004766e0(unaff_EBX,(int *)*puVar2);
  pvStack_c._0_1_ = 5;
  if (piStack_24 != (int *)0x0) {
    (**(code **)(*piStack_24 + 4))();
  }
  puStack_18 = &stack0xffffffbc;
  FUN_00444d30(param_2,unaff_EBX,param_1,'\0');
  pvStack_c._0_1_ = 3;
  if (unaff_EBP != (int *)0x0) {
    (**(code **)(*unaff_EBP + 4))();
  }
  if (unaff_EBX != (int *)0x0) {
    (**(code **)(*unaff_EBX + 4))();
  }
  return;
}

// ===== 0x47a960  FUN_0047a960  (291 байт)
int * __cdecl
FUN_0047a960(int *param_1,void *param_2,void *param_3,undefined4 *param_4,undefined4 param_5)

{
  int *piVar1;
  int *local_28;
  int *local_24;
  int *local_20;
  undefined4 local_1c;
  undefined1 *puStack_18;
  int aiStack_14 [2];
  
  local_1c = 0;
  local_20 = (int *)&stack0xffffffd0;
  uStack_3 = 0;
  piVar1 = FUN_00418130(param_2,(int *)&local_24);
  FUN_00448bf0((void *)*piVar1,&local_28,param_4);
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  local_24 = (int *)0x0;
  FUN_00422c40(local_28 != (int *)0x0,"CreateGoToObjectJob: Target object not found");
  piVar1 = FUN_00418130(param_3,(int *)&local_20);
  puStack_18 = &stack0xffffffd0;
  FUN_00445aa0(local_28,aiStack_14,(undefined4 *)*piVar1);
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
  }
  puStack_18 = &stack0xffffffc8;
  FUN_0044b9f0(param_1,param_5,aiStack_14);
  local_1c = 1;
  _local_4 = CONCAT31(uStack_3,4);
  if (local_28 != (int *)0x0) {
    (**(code **)(*local_28 + 4))();
  }
  return param_1;
}

// ===== 0x47aa90  FUN_0047aa90  (389 байт)
undefined1 __cdecl FUN_0047aa90(void *param_1,void *param_2,undefined4 *param_3)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  undefined1 uVar5;
  int *local_2c;
  int *local_28;
  int *piStack_24;
  int *local_20;
  int aiStack_1c [2];
  undefined4 auStack_14 [2];
  
  local_20 = (int *)&stack0xffffffc0;
  uStack_3 = 0;
  piVar3 = FUN_00418130(param_1,(int *)&local_28);
  FUN_00448bf0((void *)*piVar3,&local_2c,param_3);
  if (local_28 != (int *)0x0) {
    (**(code **)(*local_28 + 4))();
  }
  local_28 = (int *)0x0;
  FUN_00422c40(local_2c != (int *)0x0,"isActorAtObject: Target object not found");
  piVar3 = FUN_00444b00(param_2,(int *)&local_20);
  _local_4 = CONCAT31(uStack_3,8);
  piVar4 = FUN_00444b00(local_2c,(int *)&piStack_24);
  iVar1 = *piVar3;
  iVar2 = *piVar4;
  if (piStack_24 != (int *)0x0) {
    (**(code **)(*piStack_24 + 4))();
  }
  piStack_24 = (int *)0x0;
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
  }
  if (iVar2 != iVar1) {
    _local_4 = CONCAT31(uStack_3,2);
    if (local_2c != (int *)0x0) {
      (**(code **)(*local_2c + 4))();
    }
    return 0;
  }
  piVar3 = FUN_00418130(param_2,(int *)&piStack_24);
  local_20 = (int *)&stack0xffffffc0;
  piVar3 = (int *)FUN_00445aa0(local_2c,aiStack_1c,(undefined4 *)*piVar3);
  piVar4 = (int *)FUN_00444690(param_2,auStack_14);
  if ((*piVar4 == *piVar3) && (piVar4[1] == piVar3[1])) {
    uVar5 = 1;
  }
  else {
    uVar5 = 0;
  }
  if (piStack_24 != (int *)0x0) {
    (**(code **)(*piStack_24 + 4))();
  }
  piStack_24 = (int *)0x0;
  _local_4 = CONCAT31(uStack_3,2);
  if (local_2c != (int *)0x0) {
    (**(code **)(*local_2c + 4))();
  }
  return uVar5;
}

// ===== 0x47ac20  FUN_0047ac20  (252 байт)
bool __cdecl FUN_0047ac20(void *param_1,undefined4 *param_2,undefined4 *param_3)

{
  bool bVar1;
  int *piVar2;
  int *local_1c;
  int *local_18;
  int *local_14;
  undefined1 *puStack_10;
  
  local_14 = (int *)&stack0xffffffdc;
  uStack_3 = 0;
  piVar2 = FUN_00418130(param_1,(int *)&local_18);
  FUN_00448bf0((void *)*piVar2,&local_1c,param_2);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  local_18 = (int *)0x0;
  FUN_00422c40(local_1c != (int *)0x0,"objHasAnim: Object not found");
  puStack_10 = &stack0xffffffdc;
  piVar2 = FUN_00445070(local_1c,(int *)&local_14);
  puStack_10 = &stack0xffffffd8;
  bVar1 = wstring_equals((undefined4 *)*piVar2,param_3);
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  local_14 = (int *)0x0;
  _local_4 = CONCAT31(uStack_3,2);
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  return bVar1;
}

// ===== 0x47ad20  FUN_0047ad20  (173 байт)
bool __cdecl FUN_0047ad20(void *param_1,undefined4 *param_2)

{
  int iVar1;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  FUN_0041ae40(param_1,(int *)&local_14);
  local_10 = &stack0xffffffe0;
  local_4._0_1_ = 2;
  FUN_00443920(local_14,(int *)&local_18,param_2);
  local_4._0_1_ = 3;
  FUN_00422c40(local_18 != (int *)0x0,"trickHasBeenExecuted : Trick not found");
  iVar1 = local_18[6];
  local_4._0_1_ = 2;
  (**(code **)(*local_18 + 4))();
  local_18 = (int *)0x0;
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  return 0 < iVar1;
}

// ===== 0x47add0  FUN_0047add0  (156 байт)
undefined4 * __thiscall
FUN_0047add0(void *this,undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x14);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00479230(this_00,(undefined4 *)*param_1,(undefined4 *)*param_2,*param_3);
    *this_00 = &PTR_FUN_004e1bd0;
    this_00[4] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x47ae70  FUN_0047ae70  (725 байт)
void __cdecl FUN_0047ae70(void *param_1,void *param_2,void *param_3,int *param_4)

{
  char cVar1;
  bool bVar2;
  int *piVar3;
  int *piVar4;
  undefined4 *puVar5;
  int *piVar6;
  int *piStack_24;
  int *local_20;
  int *local_1c;
  int *local_18;
  int *piStack_14;
  undefined1 *puStack_10;
  
  piVar6 = param_4;
  local_18 = (int *)&stack0xffffffbc;
  uStack_3 = 0;
  cVar1 = FUN_0047aa90(param_1,param_2,param_4);
  if (cVar1 == '\0') {
    local_18 = (int *)&stack0xffffffc0;
    piVar3 = FUN_0044ac80((int *)&local_1c);
    local_18 = (int *)&stack0xffffffc4;
    FUN_004766e0(param_3,(int *)*piVar3);
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
  }
  local_18 = (int *)&stack0xffffffc4;
  piVar3 = piVar6;
  piVar4 = FUN_00418130(param_1,(int *)&local_20);
  FUN_00448bf0((void *)*piVar4,&piStack_24,piVar3);
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
  }
  local_20 = (int *)0x0;
  FUN_00422c40(piStack_24 != (int *)0x0,"AddRepairJobs: Broken object not found");
  local_18 = (int *)&stack0xffffffc4;
  piVar3 = STR_repair;
  piVar4 = FUN_00418130(param_2,(int *)&local_1c);
  local_18 = (int *)&stack0xffffffc0;
  bVar2 = FUN_00445d30(piStack_24,(int *)*piVar4,piVar3);
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  if (bVar2) {
    local_18 = (int *)&stack0xffffffb8;
    puVar5 = FUN_00477f60(&local_1c,piVar6,STR_repair);
  }
  else {
    local_18 = (int *)&stack0xffffffc4;
    piVar3 = STR_clean;
    piVar4 = FUN_00418130(param_2,(int *)&local_1c);
    local_18 = (int *)&stack0xffffffc0;
    bVar2 = FUN_00445d30(piStack_24,(int *)*piVar4,piVar3);
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
    if (!bVar2) goto LAB_0047b08f;
    local_18 = (int *)&stack0xffffffb8;
    puVar5 = FUN_00477f60(&local_1c,piVar6,STR_clean);
  }
  local_18 = (int *)&stack0xffffffc4;
  FUN_004766e0(param_3,(int *)*puVar5);
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
LAB_0047b08f:
  piVar6 = FUN_0047add0(&local_1c,&param_4,(undefined4 *)&stack0x00000014,
                        (undefined4 *)&stack0x00000018);
  piVar6 = (int *)*piVar6;
  piStack_14 = piVar6;
  if (piVar6 != (int *)0x0) {
    (**(code **)*piVar6)();
  }
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  local_18 = (int *)&stack0xffffffc4;
  local_1c = (int *)0x0;
  piVar3 = FUN_0047c640((int *)&local_18);
  puStack_10 = &stack0xffffffc4;
  FUN_004766e0(param_3,(int *)*piVar3);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  if (piVar6 != (int *)0x0) {
    (**(code **)(*piVar6 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,4);
  if (piStack_24 != (int *)0x0) {
    (**(code **)(*piStack_24 + 4))();
  }
  return;
}

// ===== 0x47b150  FUN_0047b150  (243 байт)
void __cdecl FUN_0047b150(void *param_1,undefined4 *param_2)

{
  int *piVar1;
  int *piVar2;
  int *unaff_ESI;
  int *local_18;
  int *local_14;
  undefined1 *puStack_10;
  
  piVar1 = operator_new(0xc);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    piVar1[1] = 0;
    *piVar1 = (int)&PTR_FUN_004e57a4;
    piVar1[2] = 0;
  }
  local_18 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 2;
  local_14 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
  }
  if ((int *)piVar1[1] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[1] + 4))();
  }
  puStack_10 = &stack0xffffffdc;
  piVar1[1] = (int)param_2;
  local_4._0_1_ = 5;
  piVar2 = FUN_0042d7b0(param_1,(int *)&local_18);
  (**(code **)(*(int *)*piVar2 + 8))();
  puStack_8._0_1_ = 4;
  if (unaff_ESI != (int *)0x0) {
    (**(code **)(*unaff_ESI + 4))();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x47b250  FUN_0047b250  (243 байт)
void __cdecl FUN_0047b250(void *param_1,undefined4 *param_2)

{
  int *piVar1;
  int *piVar2;
  int *unaff_ESI;
  int *local_18;
  int *local_14;
  undefined1 *puStack_10;
  
  piVar1 = operator_new(0x10);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    piVar1[1] = 0;
    *piVar1 = (int)&PTR_FUN_004e7990;
    piVar1[3] = 0;
  }
  local_18 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 2;
  local_14 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
  }
  if ((int *)piVar1[1] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[1] + 4))();
  }
  puStack_10 = &stack0xffffffdc;
  piVar1[1] = (int)param_2;
  *(undefined1 *)(piVar1 + 2) = 0;
  local_4._0_1_ = 5;
  piVar2 = FUN_0042d7b0(param_1,(int *)&local_18);
  (**(code **)(*(int *)*piVar2 + 8))();
  puStack_8._0_1_ = 4;
  if (unaff_ESI != (int *)0x0) {
    (**(code **)(*unaff_ESI + 4))();
  }
  (**(code **)(*piVar1 + 4))();
  return;
}

// ===== 0x47b350  FUN_0047b350  (277 байт)
void __cdecl FUN_0047b350(void *param_1)

{
  char cVar1;
  int *piVar2;
  int *piVar3;
  int *unaff_EBX;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  piVar2 = operator_new(8);
  if (piVar2 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    *piVar2 = (int)&PTR_FUN_004e5798;
    piVar2[1] = 0;
  }
  local_18 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  local_4._0_1_ = 2;
  local_14 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  local_4._0_1_ = 4;
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  local_10 = &stack0xffffffd8;
  local_4._0_1_ = 5;
  piVar3 = FUN_0042d7b0(param_1,(int *)&local_18);
  (**(code **)(*(int *)*piVar3 + 8))();
  if (unaff_EBX != (int *)0x0) {
    (**(code **)(*unaff_EBX + 4))();
  }
  piVar3 = FUN_00444b00(param_1,(int *)&stack0xffffffe4);
  cVar1 = *(char *)(*piVar3 + 4);
  if (unaff_EBX != (int *)0x0) {
    (**(code **)(*unaff_EBX + 4))();
  }
  if (cVar1 != '\0') {
    local_14 = (int *)&stack0xffffffd0;
    FUN_0047b250(param_1,STR_neighbor);
  }
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  return;
}

// ===== 0x47b470  FUN_0047b470  (404 байт)
void __cdecl FUN_0047b470(void *param_1,void *param_2)

{
  int *piVar1;
  int *piVar2;
  int *local_18;
  undefined4 local_14;
  undefined1 *puStack_10;
  
  local_14 = 0;
  uStack_3 = 0;
  piVar1 = FUN_00476770((int *)&local_18);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  piVar1 = (int *)*piVar1;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  piVar2 = FUN_0047c6c0((int *)&local_18,FUN_0047b350);
  puStack_10 = &stack0xffffffd4;
  FUN_004766e0(piVar1,(int *)*piVar2);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  puStack_10 = &stack0xffffffc4;
  piVar2 = FUN_0047c320((int *)&local_18);
  puStack_10 = &stack0xffffffd4;
  FUN_004766e0(piVar1,(int *)*piVar2);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  puStack_10 = &stack0xffffffc0;
  FUN_0047ae70(param_1,param_2,piVar1,STR_bas_electrotrap);
  puStack_10 = &stack0xffffffcc;
  FUN_00444d30(param_2,piVar1,param_1,'\0');
  _local_4 = CONCAT31(uStack_3,1);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x47b610  FUN_0047b610  (136 байт)
undefined4 * __thiscall FUN_0047b610(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0xc);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00479510(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004e1bdc;
    this_00[2] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x47b6a0  FUN_0047b6a0  (653 байт)
void __cdecl FUN_0047b6a0(undefined4 param_1,void *param_2,int *param_3)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  undefined4 *puVar4;
  int *piVar5;
  int *local_18;
  int *local_14;
  undefined1 *puStack_10;
  
  local_14 = (int *)0x0;
  uStack_3 = 0;
  piVar1 = FUN_00476770((int *)&local_18);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  piVar1 = (int *)*piVar1;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  piVar2 = FUN_0047c6c0((int *)&local_18,FUN_0047b350);
  puStack_10 = &stack0xffffffd4;
  FUN_004766e0(piVar1,(int *)*piVar2);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  puStack_10 = &stack0xffffffd4;
  iVar3 = FUN_0047c7f0(param_2);
  if (iVar3 == 1) {
    puStack_10 = &stack0xffffffc4;
    piVar2 = FUN_0047c320((int *)&local_18);
    puStack_10 = &stack0xffffffd4;
    FUN_004766e0(piVar1,(int *)*piVar2);
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
  }
  else {
    puStack_10 = &stack0xffffffc4;
    piVar2 = FUN_0047c320((int *)&local_18);
    puStack_10 = &stack0xffffffd4;
    FUN_004766e0(piVar1,(int *)*piVar2);
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
  }
  puStack_10 = &stack0xffffffc8;
  puVar4 = FUN_00477f60(&local_18,param_3,STR_clean);
  puStack_10 = &stack0xffffffd4;
  FUN_004766e0(piVar1,(int *)*puVar4);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  piVar2 = FUN_0047b610(&local_18,&param_3);
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  piVar2 = (int *)*piVar2;
  local_14 = piVar2;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  puStack_10 = &stack0xffffffd4;
  piVar5 = FUN_0047c640((int *)&local_18);
  puStack_10 = &stack0xffffffd4;
  FUN_004766e0(piVar1,(int *)*piVar5);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  puStack_10 = &stack0xffffffcc;
  FUN_00444d30(param_2,piVar1,param_1,'\0');
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,2);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x47b930  onBehavior_47b930  (230 байт)  [medium: сравнивает: electrotrap, marbles]
undefined4 __cdecl onBehavior_47b930(void *param_1,void *param_2,undefined4 *param_3,int *param_4)

{
  bool bVar1;
  undefined4 uVar2;
  uint3 extraout_var;
  
  bVar1 = wstring_equals(param_3,STR_electrotrap);
  if (bVar1) {
    uVar2 = FUN_0047b470(param_1,param_2);
    return CONCAT31((int3)((uint)uVar2 >> 8),1);
  }
  bVar1 = wstring_equals(param_3,STR_marbles);
  if (bVar1) {
    uVar2 = FUN_0047b6a0(param_1,param_2,param_4);
    return CONCAT31((int3)((uint)uVar2 >> 8),1);
  }
  return (uint)extraout_var << 8;
}

// ===== 0x47ba20  FUN_0047ba20  (91 байт)
void __fastcall FUN_0047ba20(int param_1)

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

// ===== 0x47ba80  FUN_0047ba80  (110 байт)
undefined4 * __thiscall FUN_0047ba80(void *this,undefined4 *param_1,int param_2,undefined4 param_3)

{
  
  *(undefined1 *)((int)this + 4) = 0;
  *(undefined4 *)((int)this + 8) = 2;
  *(undefined ***)this = &PTR_LAB_004e592c;
  *(undefined4 **)((int)this + 0xc) = param_1;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  *(undefined4 *)((int)this + 0x14) = param_3;
  *(undefined4 *)((int)this + 0x18) = 0;
  *(undefined1 *)((int)this + 0x1c) = 0;
  *(uint *)((int)this + 0x10) = (uint)(param_2 != 0);
  return this;
}

// ===== 0x47baf0  FUN_0047baf0  (267 байт)
undefined4 * __thiscall
FUN_0047baf0(void *this,undefined4 *param_1,int param_2,int *param_3,undefined4 *param_4,
            int *param_5)

{
  int *piVar1;
  
  *(undefined1 *)((int)this + 4) = 0;
  *(undefined4 *)((int)this + 8) = 2;
  *(undefined ***)this = &PTR_LAB_004e592c;
  *(undefined4 **)((int)this + 0xc) = param_1;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  *(int **)((int)this + 0x14) = param_3;
  *(undefined4 *)((int)this + 0x18) = 0;
  param_3 = (int *)&stack0xffffffdc;
  local_4._0_1_ = 4;
  *(undefined1 *)((int)this + 0x1c) = 0;
  *(uint *)((int)this + 0x10) = (uint)(param_2 != 0);
  if (param_5 == (int *)0x0) {
    param_3 = (int *)&stack0xffffffdc;
    piVar1 = FUN_00477f60(&param_3,STR_neighbor,param_4);
  }
  else {
    piVar1 = FUN_00477f60(&param_3,param_5,param_4);
  }
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if (*(int **)((int)this + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x18) + 4))();
  }
  *(int *)((int)this + 0x18) = *piVar1;
  if (param_3 != (int *)0x0) {
    (**(code **)(*param_3 + 4))();
  }
  return this;
}

// ===== 0x47bc00  FUN_0047bc00  (134 байт)
undefined4 * __thiscall
FUN_0047bc00(void *this,undefined4 *param_1,int param_2,undefined4 param_3,undefined4 *param_4)

{
  
  *(undefined1 *)((int)this + 4) = 0;
  *(undefined4 *)((int)this + 8) = 2;
  *(undefined ***)this = &PTR_LAB_004e592c;
  *(undefined4 **)((int)this + 0xc) = param_1;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  *(undefined4 *)((int)this + 0x14) = param_3;
  *(undefined4 **)((int)this + 0x18) = param_4;
  if (param_4 != (undefined4 *)0x0) {
    (**(code **)*param_4)();
  }
  *(undefined1 *)((int)this + 0x1c) = 0;
  *(uint *)((int)this + 0x10) = (uint)(param_2 != 0);
  return this;
}

// ===== 0x47bc90  FUN_0047bc90  (12 байт)
void __cdecl FUN_0047bc90(int param_1)

{
  *(undefined1 *)(param_1 + 0x8a) = 1;
  return;
}

// ===== 0x47bca0  FUN_0047bca0  (90 байт)
undefined4 * __thiscall
FUN_0047bca0(void *this,undefined4 *param_1,int *param_2,undefined4 *param_3,undefined4 *param_4,
            undefined4 *param_5)

{
  FUN_0047baf0(this,(undefined4 *)*param_1,*param_2,(int *)*param_3,(undefined4 *)*param_4,
               (int *)*param_5);
  *(undefined ***)this = &PTR_FUN_004e5944;
  *(undefined4 *)((int)this + 0x20) = 0;
  return this;
}

// ===== 0x47bd00  FUN_0047bd00  (952 байт)
uint __thiscall FUN_0047bd00(void *this,void *param_1,void *param_2)

{
  int iVar1;
  undefined3 uVar6;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  int iVar2;
  int *piVar3;
  undefined4 *puVar4;
  uint uVar5;
  bool bVar7;
  int *piVar8;
  int *local_30;
  int *local_2c;
  int *local_28;
  int *local_24;
  int *local_20;
  void *local_1c;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  uVar6 = (undefined3)((uint)ExceptionList >> 8);
  if (*(char *)((int)this + 0x1c) == '\0') {
    local_1c = this;
    FUN_0041ae40(param_1,(int *)&local_24);
    local_18 = (int *)&stack0xffffffbc;
    local_4._0_1_ = 2;
    FUN_00443920(local_24,(int *)&local_2c,*(undefined4 **)((int)this + 0xc));
    local_4._0_1_ = 3;
    if (local_2c != (int *)0x0) {
      iVar1 = local_2c[local_2c[6] + 2];
      local_18 = (int *)&stack0xffffffbc;
      FUN_004439d0(local_24,(int)local_2c);
      if (iVar1 == 0) {
        uVar5 = 0;
        if (*(int *)((int)this + 0x18) != 0) {
          local_10 = &stack0xffffffb4;
          uVar5 = FUN_00444d30(param_2,*(int **)((int)this + 0x18),param_1,'\0');
        }
      }
      else {
        iVar2 = FUN_004357e0((int)param_1);
        bVar7 = iVar2 != 0;
        local_20 = (int *)CONCAT31(local_20._1_3_,bVar7);
        FUN_00416690((int)local_24);
        FUN_00438070(param_1,iVar1,(undefined4 *)(-(uint)bVar7 & 3));
        uVar5 = local_2c[7];
        if (uVar5 == 0xffffffff) {
          uVar5 = *(uint *)((int)param_1 + 0x84);
        }
        FUN_00438b90(param_1,uVar5,(char)local_20);
        if (bVar7) {
          iVar2 = 4;
        }
        else {
          iVar2 = (10 < iVar1) + 2;
        }
        FUN_00438550(param_1,iVar2);
        local_18 = (int *)&stack0xffffffbc;
        FUN_00438690(param_1,STR_music_jingle_joke_mp3);
        FUN_00476770((int *)&local_30);
        local_4._0_1_ = 4;
        if (*(int **)((int)this + 0x18) != (int *)0x0) {
          local_18 = (int *)&stack0xffffffbc;
          FUN_004766e0(local_30,*(int **)((int)this + 0x18));
        }
        if ((*(byte *)((int)this + 0x14) & 2) == 0) {
          local_28 = (int *)0x0;
          local_4._0_1_ = 5;
          if (bVar7) {
            piVar8 = &STR_shout2_extra;
          }
          else if (iVar1 < 6) {
            piVar8 = (int *)(&STR_shout0_light + *(int *)((int)this + 0x10) * 4);
          }
          else if (iVar1 < 0xb) {
            piVar8 = (int *)(&STR_shout0_medium + *(int *)((int)this + 0x10) * 4);
          }
          else {
            piVar8 = (int *)(&STR_shout0 + *(int *)((int)this + 0x10) * 4);
          }
          FUN_0045f670(&local_28,piVar8);
          piVar8 = FUN_004618b0(&local_20,&STR_shout);
          piVar8 = (int *)*piVar8;
          local_4._0_1_ = 6;
          local_14 = piVar8;
          if (piVar8 != (int *)0x0) {
            (**(code **)*piVar8)();
          }
          local_4._0_1_ = 8;
          if (local_20 != (int *)0x0) {
            (**(code **)(*local_20 + 4))();
          }
          local_18 = (int *)&stack0xffffffbc;
          local_20 = (int *)0x0;
          piVar3 = FUN_0047c640((int *)&local_18);
          local_10 = &stack0xffffffbc;
          local_4._0_1_ = 9;
          FUN_004766e0(local_30,(int *)*piVar3);
          local_4._0_1_ = 8;
          if (local_18 != (int *)0x0) {
            (**(code **)(*local_18 + 4))();
          }
          piVar3 = local_28;
          local_10 = &stack0xffffffb0;
          puVar4 = FUN_00477f60(&local_18,STR_neighbor,local_28);
          local_10 = &stack0xffffffbc;
          local_4._0_1_ = 10;
          FUN_004766e0(local_30,(int *)*puVar4);
          local_4._0_1_ = 8;
          if (local_18 != (int *)0x0) {
            (**(code **)(*local_18 + 4))();
          }
          local_4._0_1_ = 5;
          if (piVar8 != (int *)0x0) {
            (**(code **)(*piVar8 + 4))();
          }
          local_4._0_1_ = 4;
          this = local_1c;
          if (piVar3 != (int *)0x0) {
            (**(code **)(*piVar3 + 4))();
            this = local_1c;
          }
        }
        if ((*(byte *)((int)this + 0x14) & 1) == 0) {
          piVar8 = FUN_0047c6c0((int *)&local_18,FUN_0047bc90);
          local_10 = &stack0xffffffbc;
          local_4._0_1_ = 0xb;
          FUN_004766e0(local_30,(int *)*piVar8);
          local_4._0_1_ = 4;
          if (local_18 != (int *)0x0) {
            (**(code **)(*local_18 + 4))();
          }
        }
        local_10 = &stack0xffffffb4;
        uVar5 = FUN_00444d30(param_2,local_30,param_1,'\0');
        local_4._0_1_ = 3;
        if (local_30 != (int *)0x0) {
          uVar5 = (**(code **)(*local_30 + 4))();
        }
      }
      *(undefined1 *)((int)this + 0x1c) = 1;
      local_4._0_1_ = 2;
      if (local_2c != (int *)0x0) {
        uVar5 = (**(code **)(*local_2c + 4))();
      }
      local_2c = (int *)0x0;
      if (local_24 != (int *)0x0) {
        uVar5 = (**(code **)(*local_24 + 4))();
      }
      return uVar5 & 0xffffff00;
    }
    local_18 = (int *)&stack0xffffffbc;
    FUN_00435610(*(undefined4 **)((int)this + 0xc));
    uVar6 = extraout_var;
    if (local_28 != (int *)0x0) {
      (**(code **)(*local_28 + 4))();
      uVar6 = extraout_var_00;
    }
    local_2c = (int *)0x0;
    if (local_24 != (int *)0x0) {
      (**(code **)(*local_24 + 4))();
      uVar6 = extraout_var_01;
    }
  }
  return CONCAT31(uVar6,1);
}

// ===== 0x47c0c0  FUN_0047c0c0  (148 байт)
undefined4 * __thiscall
FUN_0047c0c0(void *this,undefined4 *param_1,int *param_2,undefined4 *param_3)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x24);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_0047ba80(this_00,(undefined4 *)*param_1,*param_2,*param_3);
    *this_00 = &PTR_FUN_004e5944;
    this_00[8] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x47c160  FUN_0047c160  (127 байт)
undefined4 * __thiscall
FUN_0047c160(void *this,undefined4 *param_1,int *param_2,undefined4 *param_3,undefined4 *param_4,
            undefined4 *param_5)

{
  void *this_00;
  undefined4 *puVar1;
  
  this_00 = operator_new(0x24);
  if (this_00 == (void *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1 = FUN_0047bca0(this_00,param_1,param_2,param_3,param_4,param_5);
  }
  *(undefined4 **)this = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return this;
}

// ===== 0x47c1e0  FUN_0047c1e0  (165 байт)
undefined4 * __thiscall
FUN_0047c1e0(void *this,undefined4 *param_1,int *param_2,undefined4 *param_3,undefined4 *param_4)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x24);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_0047bc00(this_00,(undefined4 *)*param_1,*param_2,*param_3,(undefined4 *)*param_4);
    *this_00 = &PTR_FUN_004e5944;
    this_00[8] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x47c290  FUN_0047c290  (130 байт)
int * __cdecl FUN_0047c290(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_10;
  
  piVar2 = FUN_0047c0c0(&local_10,(undefined4 *)&stack0x00000008,(int *)&stack0x0000000c,
                        (undefined4 *)&stack0x00000010);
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

// ===== 0x47c320  FUN_0047c320  (140 байт)
int * __cdecl FUN_0047c320(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_10;
  
  piVar2 = FUN_0047c160(&local_10,(undefined4 *)&stack0x00000008,(int *)&stack0x0000000c,
                        (undefined4 *)&stack0x00000010,(undefined4 *)&stack0x00000014,
                        (undefined4 *)&stack0x00000018);
  puVar1 = (undefined4 *)*piVar2;
  local_4._0_1_ = 4;
  *param_1 = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  if (local_10 != (int *)0x0) {
    (**(code **)(*local_10 + 4))();
  }
  return param_1;
}

// ===== 0x47c3b0  FUN_0047c3b0  (135 байт)
int * __cdecl FUN_0047c3b0(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_10;
  
  piVar2 = FUN_0047c1e0(&local_10,(undefined4 *)&stack0x00000008,(int *)&stack0x0000000c,
                        (undefined4 *)&stack0x00000010,(undefined4 *)&stack0x00000014);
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

// ===== 0x47c440  FUN_0047c440  (37 байт)
void __fastcall FUN_0047c440(void *param_1)

{
  *(int *)((int)param_1 + 0x20) = *(int *)((int)param_1 + 0x20) + -1;
  if ((*(int *)((int)param_1 + 0x20) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_0047ba20((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x47c470  FUN_0047c470  (5 байт)
void __fastcall thunk_FUN_0047ba20(int param_1)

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

// ===== 0x47c480  FUN_0047c480  (18 байт)
void __thiscall FUN_0047c480(void *this,undefined4 param_1)

{
  *(undefined ***)this = &PTR_LAB_004e5988;
  *(undefined4 *)((int)this + 4) = param_1;
  return;
}

// ===== 0x47c4a0  FUN_0047c4a0  (76 байт)
void __thiscall FUN_0047c4a0(void *this,undefined4 param_1,undefined4 param_2)

{
  undefined4 local_18;
  undefined4 local_14;
  undefined1 *local_10;
  
  local_14 = param_2;
  local_10 = (undefined1 *)&local_18;
  local_18 = param_1;
  (**(code **)((int)this + 4))();
  return;
}

// ===== 0x47c4f0  FUN_0047c4f0  (81 байт)
undefined4 * __thiscall FUN_0047c4f0(void *this,undefined4 *param_1)

{
  
  *(undefined1 *)((int)this + 4) = 0;
  *(undefined4 *)((int)this + 8) = 2;
  *(undefined ***)this = &PTR_LAB_004e59a0;
  *(undefined4 **)((int)this + 0xc) = param_1;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  return this;
}

// ===== 0x47c550  FUN_0047c550  (83 байт)
undefined4 __thiscall FUN_0047c550(void *this,undefined4 param_1,void *param_2)

{
  undefined4 uVar1;
  undefined4 local_18;
  void *local_14;
  undefined1 *local_10;
  
  local_14 = param_2;
  local_10 = (undefined1 *)&local_18;
  local_18 = param_1;
  uVar1 = (**(code **)(**(int **)((int)this + 0xc) + 8))();
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

// ===== 0x47c5b0  FUN_0047c5b0  (136 байт)
undefined4 * __thiscall FUN_0047c5b0(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x14);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_0047c4f0(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004e59b8;
    this_00[4] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x47c640  FUN_0047c640  (120 байт)
int * __cdecl FUN_0047c640(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_10;
  
  piVar2 = FUN_0047c5b0(&local_10,(undefined4 *)&stack0x00000008);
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

// ===== 0x47c6c0  FUN_0047c6c0  (226 байт)
int * __cdecl FUN_0047c6c0(int *param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  int *this;
  int *piVar2;
  int *local_18;
  int *local_14;
  undefined4 local_10;
  
  local_10 = 0;
  this = operator_new(0xc);
  if (this == (int *)0x0) {
    this = (int *)0x0;
  }
  else {
    FUN_0047c480(this,param_2);
    *this = (int)&PTR_FUN_004e5994;
    this[2] = 0;
  }
  local_18 = this;
  if (this != (int *)0x0) {
    (**(code **)*this)();
  }
  local_14 = this;
  if (this != (int *)0x0) {
    (**(code **)*this)();
  }
  local_4._0_1_ = 3;
  if (this != (int *)0x0) {
    (**(code **)(*this + 4))();
  }
  piVar2 = FUN_0047c5b0(&local_18,&local_14);
  puVar1 = (undefined4 *)*piVar2;
  local_4._0_1_ = 4;
  *param_1 = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  local_10 = 1;
  local_4._0_1_ = 3;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  local_18 = (int *)0x0;
  if (this != (int *)0x0) {
    (**(code **)(*this + 4))();
  }
  return param_1;
}

// ===== 0x47c7b0  FUN_0047c7b0  (54 байт)
void __thiscall FUN_0047c7b0(void *this,undefined4 *param_1,undefined1 param_2)

{
  undefined4 uVar1;
  
  *(undefined1 *)((int)this + 4) = 1;
  *(undefined4 *)((int)this + 8) = 2;
  *(undefined ***)this = &PTR_LAB_004e59d0;
  *(undefined4 *)((int)this + 0xc) = *param_1;
  uVar1 = param_1[1];
  *(undefined1 *)((int)this + 0x14) = 1;
  *(undefined4 *)((int)this + 0x10) = uVar1;
  *(undefined1 *)((int)this + 0x15) = param_2;
  *(undefined1 *)((int)this + 0x16) = 0;
  return;
}

// ===== 0x47c7f0  FUN_0047c7f0  (588 байт)
undefined4 __cdecl FUN_0047c7f0(void *param_1)

{
  int iVar1;
  bool bVar2;
  int *local_14;
  undefined1 *local_10;
  
  FUN_00445070(param_1,(int *)&local_14);
  iVar1 = *(int *)((int)param_1 + 0x38);
  local_10 = &stack0xffffffdc;
  local_4._0_1_ = 1;
  bVar2 = wstring_equals(*(undefined4 **)(&STR_mg0 + iVar1 * 4),local_14);
  if (!bVar2) {
    local_10 = &stack0xffffffdc;
    bVar2 = wstring_equals(STR_ms0,local_14);
    if (!bVar2) {
      local_10 = &stack0xffffffdc;
      bVar2 = wstring_equals(*(undefined4 **)(&STR_mg1 + iVar1 * 4),local_14);
      if (!bVar2) {
        local_10 = &stack0xffffffdc;
        bVar2 = wstring_equals(STR_ms1,local_14);
        if (!bVar2) {
          local_10 = &stack0xffffffdc;
          bVar2 = wstring_equals(*(undefined4 **)(&STR_mg2 + iVar1 * 4),local_14);
          if (!bVar2) {
            local_10 = &stack0xffffffdc;
            bVar2 = wstring_equals(STR_ms2,local_14);
            if (!bVar2) {
              local_10 = &stack0xffffffdc;
              bVar2 = wstring_equals(*(undefined4 **)(&STR_mg3 + iVar1 * 4),local_14);
              if (!bVar2) {
                local_10 = &stack0xffffffdc;
                bVar2 = wstring_equals(STR_ms3,local_14);
                if (!bVar2) {
                  FUN_0044bb80((int *)&local_14);
                  return 1;
                }
              }
              FUN_0044bb80((int *)&local_14);
              return 3;
            }
          }
          if (local_14 != (int *)0x0) {
            (**(code **)(*local_14 + 4))();
          }
          return 2;
        }
      }
      if (local_14 != (int *)0x0) {
        (**(code **)(*local_14 + 4))();
      }
      return 1;
    }
  }
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  return 0;
}

// ===== 0x47ca40  FUN_0047ca40  (268 байт)
void __thiscall FUN_0047ca40(void *this,undefined4 *param_1,void *param_2,void *param_3)

{
  int iVar1;
  int *piVar2;
  undefined4 *puVar3;
  int *piStack_1c;
  int *local_18;
  int *local_14;
  undefined1 *puStack_10;
  
  local_14 = (int *)0x0;
  if (*(char *)((int)this + 0x16) != '\0') {
    piVar2 = FUN_00444b00(param_3,(int *)&local_18);
    iVar1 = *piVar2;
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
    if (iVar1 != 0) {
      piVar2 = FUN_00444b00(param_3,(int *)&local_14);
      local_4._0_1_ = 2;
      piVar2 = FUN_00418130((void *)*piVar2,(int *)&local_18);
      puVar3 = (undefined4 *)*piVar2;
      puStack_10 = &stack0xffffffd8;
      local_4._0_1_ = 4;
      piVar2 = FUN_00424150(param_2,(int *)&piStack_1c);
      local_4._0_1_ = 6;
      FUN_00472120((void *)*piVar2,puVar3);
      local_4._0_1_ = 3;
      if (piStack_1c != (int *)0x0) {
        (**(code **)(*piStack_1c + 4))();
      }
      piStack_1c = (int *)0x0;
      local_4._0_1_ = 2;
      if (local_18 != (int *)0x0) {
        (**(code **)(*local_18 + 4))();
      }
      local_18 = (int *)0x0;
      if (local_14 != (int *)0x0) {
        (**(code **)(*local_14 + 4))();
      }
    }
  }
  *param_1 = 0;
  return;
}

// ===== 0x47cb50  FUN_0047cb50  (1240 байт)
uint __thiscall FUN_0047cb50(void *this,void *param_1,void *param_2)

{
  bool bVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  uint uVar5;
  int iVar6;
  int **ppiVar7;
  undefined4 *puVar8;
  undefined4 uVar9;
  int *local_38;
  int *local_34;
  int *local_30;
  undefined1 *puStack_2c;
  int *local_28;
  int *local_24;
  undefined4 local_20;
  int *local_1c;
  int local_18;
  int iStack_14;
  int local_10;
  
  iVar6 = *(int *)((int)param_2 + 0x38);
  local_38 = this;
  FUN_00444690(param_2,&local_28);
  piVar2 = FUN_00444b00(param_2,(int *)&local_34);
  local_4._0_1_ = 2;
  FUN_0044bac0((void *)*piVar2,&local_20);
  local_4._0_1_ = 1;
  if (local_34 != (int *)0x0) {
    (**(code **)(*local_34 + 4))();
  }
  local_10 = 0;
  if (((int)local_24 < (int)local_1c) && (local_28 != *(int **)((int)this + 0xc))) {
    local_30 = (int *)&stack0xffffffb0;
    FUN_004459c0(param_2,&local_18,*(undefined4 **)(&STR_mg2 + iVar6 * 4));
    local_34 = (int *)((int)local_24 + local_18);
    ppiVar7 = &local_34;
    if ((int)local_1c <= (int)local_24 + local_18) {
      ppiVar7 = &local_1c;
    }
    local_24 = *ppiVar7;
    puVar8 = *(undefined4 **)(&STR_mg2 + iVar6 * 4);
LAB_0047cc2d:
    local_30 = (int *)&stack0xffffffa8;
    FUN_004377f0(param_2,puVar8,-1);
  }
  else {
    if (((int)local_1c < (int)local_24) && (local_28 != *(int **)((int)this + 0xc))) {
      local_30 = (int *)&stack0xffffffb0;
      FUN_004459c0(param_2,&local_18,*(undefined4 **)(&STR_mg0 + iVar6 * 4));
      local_34 = (int *)((int)local_24 - local_18);
      ppiVar7 = &local_1c;
      if ((int)local_1c <= (int)local_24 - local_18) {
        ppiVar7 = &local_34;
      }
      local_24 = *ppiVar7;
      puVar8 = *(undefined4 **)(&STR_mg0 + iVar6 * 4);
      goto LAB_0047cc2d;
    }
    if ((int)local_28 < *(int *)((int)this + 0xc)) {
      local_30 = (int *)&stack0xffffffb0;
      FUN_004459c0(param_2,&local_18,*(undefined4 **)(&STR_mg1 + iVar6 * 4));
      if (*(char *)((int)this + 0x14) != '\0') {
        local_30 = (int *)&stack0xffffffb0;
        local_4._0_1_ = 3;
        puVar8 = STR_ms1;
        piVar2 = FUN_00445070(param_2,(int *)&local_34);
        local_30 = (int *)&stack0xffffffac;
        local_4._0_1_ = 5;
        bVar1 = wstring_equals((undefined4 *)*piVar2,puVar8);
        local_4._0_1_ = 1;
        if (local_34 != (int *)0x0) {
          (**(code **)(*local_34 + 4))();
        }
        if (bVar1) {
          local_28 = (int *)((int)local_28 + iStack_14);
        }
      }
      ppiVar7 = (int **)((int)this + 0xc);
      local_34 = (int *)(local_18 + (int)local_28);
      if (local_18 + (int)local_28 < *(int *)((int)this + 0xc)) {
        ppiVar7 = &local_34;
      }
      local_28 = *ppiVar7;
      puVar8 = *(undefined4 **)(&STR_mg1 + iVar6 * 4);
      goto LAB_0047cc2d;
    }
    if (*(int *)((int)this + 0xc) < (int)local_28) {
      local_30 = (int *)&stack0xffffffb0;
      FUN_004459c0(param_2,&local_18,*(undefined4 **)(&STR_mg3 + iVar6 * 4));
      if (*(char *)((int)this + 0x14) != '\0') {
        local_30 = (int *)&stack0xffffffb0;
        local_4._0_1_ = 6;
        puVar8 = STR_ms3;
        piVar2 = FUN_00445070(param_2,(int *)&local_34);
        local_30 = (int *)&stack0xffffffac;
        local_4._0_1_ = 8;
        bVar1 = wstring_equals((undefined4 *)*piVar2,puVar8);
        local_4._0_1_ = 1;
        if (local_34 != (int *)0x0) {
          (**(code **)(*local_34 + 4))();
        }
        if (bVar1) {
          local_28 = (int *)((int)local_28 - iStack_14);
        }
      }
      ppiVar7 = (int **)((int)this + 0xc);
      local_34 = (int *)((int)local_28 - local_18);
      if (*(int *)((int)this + 0xc) <= (int)local_28 - local_18) {
        ppiVar7 = &local_34;
      }
      local_28 = *ppiVar7;
      puVar8 = *(undefined4 **)(&STR_mg3 + iVar6 * 4);
      goto LAB_0047cc2d;
    }
    ppiVar7 = (int **)((int)this + 0x10);
    if ((int)local_24 < *(int *)((int)this + 0x10)) {
      local_30 = (int *)&stack0xffffffb0;
      FUN_004459c0(param_2,&local_18,*(undefined4 **)(&STR_mg2 + iVar6 * 4));
      local_34 = (int *)(local_18 + (int)local_24);
      if (local_18 + (int)local_24 < (int)*ppiVar7) {
        ppiVar7 = &local_34;
      }
      local_24 = *ppiVar7;
      puVar8 = *(undefined4 **)(&STR_mg2 + iVar6 * 4);
    }
    else {
      piVar2 = local_38;
      if ((int)local_24 <= *(int *)((int)this + 0x10)) goto LAB_0047cf83;
      local_30 = (int *)&stack0xffffffb0;
      FUN_004459c0(param_2,&local_18,*(undefined4 **)(&STR_mg0 + iVar6 * 4));
      local_34 = (int *)((int)local_24 - local_18);
      if ((int)*ppiVar7 <= (int)local_24 - local_18) {
        ppiVar7 = &local_34;
      }
      local_24 = *ppiVar7;
      puVar8 = *(undefined4 **)(&STR_mg0 + iVar6 * 4);
    }
    local_30 = (int *)&stack0xffffffa8;
    FUN_004377f0(param_2,puVar8,-1);
    this = local_38;
  }
  piVar2 = this;
  if ((0 < local_10) && (*(char *)((int)this + 0x16) == '\0')) {
    uVar9 = 0x100;
    iVar6 = local_10;
    piVar3 = FUN_00444b00(param_2,(int *)&local_30);
    local_4._0_1_ = 9;
    piVar3 = FUN_00418130((void *)*piVar3,(int *)&local_34);
    piVar3 = (int *)*piVar3;
    puStack_2c = &stack0xffffffa8;
    local_4._0_1_ = 0xb;
    piVar4 = FUN_00424150(param_1,(int *)&local_38);
    local_4._0_1_ = 0xd;
    FUN_004729c0((void *)*piVar4,piVar3,iVar6,uVar9);
    local_4._0_1_ = 10;
    if (local_38 != (int *)0x0) {
      (**(code **)(*local_38 + 4))();
    }
    local_38 = (int *)0x0;
    local_4._0_1_ = 9;
    if (local_34 != (int *)0x0) {
      (**(code **)(*local_34 + 4))();
    }
    local_34 = (int *)0x0;
    local_4._0_1_ = 1;
    if (local_30 != (int *)0x0) {
      (**(code **)(*local_30 + 4))();
    }
    *(undefined1 *)((int)this + 0x16) = 1;
  }
LAB_0047cf83:
  puStack_2c = &stack0xffffffac;
  uVar5 = FUN_00437550(param_2,(int *)&local_28);
  *(undefined1 *)(piVar2 + 5) = 0;
  if ((local_28 == (int *)piVar2[3]) && (local_24 == (int *)piVar2[4])) {
    puStack_2c = &stack0xffffffb0;
    iVar6 = FUN_0047c7f0(param_2);
    puStack_2c = &stack0xffffffa8;
    FUN_004377f0(param_2,(undefined4 *)(&STR_ms0)[iVar6],0);
    puStack_2c = &stack0xffffffac;
    uVar9 = (**(code **)(*piVar2 + 0xc))();
    if (local_30 != (int *)0x0) {
      uVar9 = (**(code **)(*local_30 + 4))();
    }
    uVar5 = CONCAT31((int3)((uint)uVar9 >> 8),1);
  }
  else {
    uVar5 = uVar5 & 0xffffff00;
  }
  return uVar5;
}

// ===== 0x47d030  FUN_0047d030  (165 байт)
undefined4 * __cdecl FUN_0047d030(undefined4 *param_1,undefined4 *param_2,undefined1 param_3)

{
  int *this;
  
  this = operator_new(0x1c);
  if (this == (int *)0x0) {
    this = (int *)0x0;
  }
  else {
    FUN_0047c7b0(this,param_2,param_3);
    *this = (int)&PTR_FUN_004e59e8;
    this[6] = 0;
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

// ===== 0x47d0e0  FUN_0047d0e0  (641 байт)
void __cdecl FUN_0047d0e0(undefined4 param_1,void *param_2,int *param_3)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  undefined4 *puVar5;
  int *local_18;
  int *local_14;
  undefined1 *puStack_10;
  
  local_14 = (int *)0x0;
  uStack_3 = 0;
  piVar1 = FUN_00476770((int *)&local_18);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  piVar1 = (int *)*piVar1;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  piVar2 = FUN_0047c6c0((int *)&local_18,FUN_0047b350);
  puStack_10 = &stack0xffffffd4;
  FUN_004766e0(piVar1,(int *)*piVar2);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  puStack_10 = &stack0xffffffd4;
  iVar3 = FUN_0047c7f0(param_2);
  piVar2 = param_3;
  if (iVar3 == 1) {
    puStack_10 = &stack0xffffffc4;
    piVar4 = FUN_0047c320((int *)&local_18);
    puStack_10 = &stack0xffffffd4;
    FUN_004766e0(piVar1,(int *)*piVar4);
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
  }
  else {
    puStack_10 = &stack0xffffffc4;
    piVar4 = FUN_0047c320((int *)&local_18);
    puStack_10 = &stack0xffffffd4;
    FUN_004766e0(piVar1,(int *)*piVar4);
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
  }
  puStack_10 = &stack0xffffffc8;
  puVar5 = FUN_00477f60(&local_18,piVar2,STR_clean);
  puStack_10 = &stack0xffffffd4;
  FUN_004766e0(piVar1,(int *)*puVar5);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  piVar2 = FUN_0047b610(&local_18,&param_3);
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  piVar2 = (int *)*piVar2;
  local_14 = piVar2;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  puStack_10 = &stack0xffffffd4;
  piVar4 = FUN_0047c640((int *)&local_18);
  puStack_10 = &stack0xffffffd4;
  FUN_004766e0(piVar1,(int *)*piVar4);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  puStack_10 = &stack0xffffffcc;
  FUN_00444d30(param_2,piVar1,param_1,'\0');
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,2);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x47d370  FUN_0047d370  (151 байт)
undefined4 __cdecl FUN_0047d370(undefined4 param_1,void *param_2,undefined4 *param_3,int *param_4)

{
  bool bVar1;
  uint3 extraout_var;
  undefined4 uVar2;
  
  bVar1 = wstring_equals(param_3,STR_banana_on_floor);
  if (bVar1) {
    uVar2 = FUN_0047d0e0(param_1,param_2,param_4);
    return CONCAT31((int3)((uint)uVar2 >> 8),1);
  }
  return (uint)extraout_var << 8;
}

// ===== 0x47d410  onBehavior_47d410  (262 байт)  [medium: сравнивает: soap_on_floor, toi/groundsoap, stuffed_toilet]
int __cdecl onBehavior_47d410(void *param_1,undefined4 param_2,undefined4 *param_3,undefined4 *param_4)

{
  bool bVar1;
  uint3 extraout_var;
  uint3 extraout_var_00;
  uint3 extraout_var_01;
  uint3 uVar2;
  
  bVar1 = wstring_equals(param_3,STR_soap_on_floor);
  if (bVar1) {
    bVar1 = wstring_equals(param_4,STR_toi_groundsoap);
    if (bVar1) {
      bVar1 = FUN_00479ff0(param_1,STR_toi_groundsoap);
      uVar2 = extraout_var;
      if (!bVar1) goto LAB_0047d4f0;
    }
  }
  bVar1 = wstring_equals(param_3,STR_stuffed_toilet);
  uVar2 = extraout_var_00;
  if (bVar1) {
    bVar1 = FUN_00479ff0(param_1,STR_toi_toiletstuffed);
    uVar2 = extraout_var_01;
    if (!bVar1) {
LAB_0047d4f0:
      return (uint)uVar2 << 8;
    }
  }
  return CONCAT31(uVar2,1);
}

// ===== 0x47d520  FUN_0047d520  (600 байт)
void __cdecl FUN_0047d520(void *param_1,void *param_2)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  undefined4 *puVar4;
  int *local_18;
  undefined4 local_14;
  undefined1 *puStack_10;
  
  local_14 = 0;
  uStack_3 = 0;
  piVar1 = FUN_00476770((int *)&local_18);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  piVar1 = (int *)*piVar1;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  piVar2 = FUN_0047c6c0((int *)&local_18,FUN_0047b350);
  puStack_10 = &stack0xffffffd0;
  FUN_004766e0(piVar1,(int *)*piVar2);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  puStack_10 = &stack0xffffffc8;
  piVar2 = FUN_0047a4a0((int *)&local_18,param_1,param_2,STR_anc_mum_smeared);
  puStack_10 = &stack0xffffffd0;
  FUN_004766e0(piVar1,(int *)*piVar2);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  puStack_10 = &stack0xffffffd0;
  iVar3 = FUN_0047c7f0(param_2);
  if (iVar3 == 1) {
    puStack_10 = &stack0xffffffc4;
    puVar4 = FUN_00477f60(&local_18,STR_neighbor,STR_doubletake1);
  }
  else {
    puStack_10 = &stack0xffffffc4;
    puVar4 = FUN_00477f60(&local_18,STR_neighbor,STR_doubletake3);
  }
  puStack_10 = &stack0xffffffd0;
  FUN_004766e0(piVar1,(int *)*puVar4);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  puStack_10 = &stack0xffffffc8;
  piVar2 = FUN_0047c290((int *)&local_18);
  puStack_10 = &stack0xffffffd0;
  FUN_004766e0(piVar1,(int *)*piVar2);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  puStack_10 = &stack0xffffffbc;
  FUN_0047ae70(param_1,param_2,piVar1,STR_anc_mum_smeared);
  puStack_10 = &stack0xffffffc8;
  FUN_00444d30(param_2,piVar1,param_1,'\0');
  _local_4 = CONCAT31(uStack_3,1);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x47d780  FUN_0047d780  (600 байт)
void __cdecl FUN_0047d780(void *param_1,void *param_2)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  undefined4 *puVar4;
  int *local_18;
  undefined4 local_14;
  undefined1 *puStack_10;
  
  local_14 = 0;
  uStack_3 = 0;
  piVar1 = FUN_00476770((int *)&local_18);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  piVar1 = (int *)*piVar1;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  piVar2 = FUN_0047c6c0((int *)&local_18,FUN_0047b350);
  puStack_10 = &stack0xffffffd0;
  FUN_004766e0(piVar1,(int *)*piVar2);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  puStack_10 = &stack0xffffffc8;
  piVar2 = FUN_0047a4a0((int *)&local_18,param_1,param_2,STR_kit_microwavedirty);
  puStack_10 = &stack0xffffffd0;
  FUN_004766e0(piVar1,(int *)*piVar2);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  puStack_10 = &stack0xffffffd0;
  iVar3 = FUN_0047c7f0(param_2);
  if (iVar3 == 1) {
    puStack_10 = &stack0xffffffc4;
    puVar4 = FUN_00477f60(&local_18,STR_neighbor,STR_doubletake1);
  }
  else {
    puStack_10 = &stack0xffffffc4;
    puVar4 = FUN_00477f60(&local_18,STR_neighbor,STR_doubletake3);
  }
  puStack_10 = &stack0xffffffd0;
  FUN_004766e0(piVar1,(int *)*puVar4);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  puStack_10 = &stack0xffffffc8;
  piVar2 = FUN_0047c290((int *)&local_18);
  puStack_10 = &stack0xffffffd0;
  FUN_004766e0(piVar1,(int *)*piVar2);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  puStack_10 = &stack0xffffffbc;
  FUN_0047ae70(param_1,param_2,piVar1,STR_kit_microwavedirty);
  puStack_10 = &stack0xffffffc8;
  FUN_00444d30(param_2,piVar1,param_1,'\0');
  _local_4 = CONCAT31(uStack_3,1);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x47d9e0  FUN_0047d9e0  (652 байт)
undefined4 * __cdecl FUN_0047d9e0(undefined4 *param_1,void *param_2,void *param_3)

{
  char cVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  undefined4 *puVar5;
  int *local_18;
  undefined4 local_14;
  undefined1 *puStack_10;
  
  local_14 = 0;
  uStack_3 = 0;
  piVar2 = FUN_00476770((int *)&local_18);
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  piVar2 = (int *)*piVar2;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  piVar3 = FUN_0047c6c0((int *)&local_18,FUN_0047b350);
  puStack_10 = &stack0xffffffd0;
  FUN_004766e0(piVar2,(int *)*piVar3);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  puStack_10 = &stack0xffffffc8;
  cVar1 = FUN_0047aa90(param_2,param_3,STR_toi_toilet);
  if (cVar1 == '\0') {
    puStack_10 = &stack0xffffffc8;
    piVar3 = FUN_0047a4a0((int *)&local_18,param_2,param_3,STR_toi_toiletstuffed);
    puStack_10 = &stack0xffffffd0;
    FUN_004766e0(piVar2,(int *)*piVar3);
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
    puStack_10 = &stack0xffffffd0;
    iVar4 = FUN_0047c7f0(param_3);
    if (iVar4 == 1) {
      puStack_10 = &stack0xffffffc4;
      puVar5 = FUN_00477f60(&local_18,STR_neighbor,STR_doubletake1);
    }
    else {
      puStack_10 = &stack0xffffffc4;
      puVar5 = FUN_00477f60(&local_18,STR_neighbor,STR_doubletake3);
    }
    puStack_10 = &stack0xffffffd0;
    FUN_004766e0(piVar2,(int *)*puVar5);
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
  }
  puStack_10 = &stack0xffffffc8;
  piVar3 = FUN_0047c290((int *)&local_18);
  puStack_10 = &stack0xffffffd0;
  FUN_004766e0(piVar2,(int *)*piVar3);
  _local_4 = CONCAT31(uStack_3,3);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  puStack_10 = &stack0xffffffbc;
  FUN_0047ae70(param_2,param_3,piVar2,STR_toi_toiletstuffed);
  *param_1 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  local_14 = 1;
  _local_4 = CONCAT31(uStack_3,2);
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  return param_1;
}

// ===== 0x47dc70  FUN_0047dc70  (330 байт)
void __cdecl FUN_0047dc70(void *param_1,void *param_2)

{
  int *piVar1;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  FUN_00476770((int *)&local_18);
  local_4._0_1_ = 2;
  piVar1 = FUN_0047c6c0((int *)&local_14,FUN_0047b350);
  local_10 = &stack0xffffffdc;
  local_4._0_1_ = 3;
  FUN_004766e0(local_18,(int *)*piVar1);
  local_4._0_1_ = 2;
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  local_10 = &stack0xffffffd4;
  piVar1 = FUN_0047c290((int *)&local_14);
  local_10 = &stack0xffffffdc;
  local_4._0_1_ = 4;
  FUN_004766e0(local_18,(int *)*piVar1);
  local_4._0_1_ = 2;
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  local_10 = &stack0xffffffc8;
  FUN_0047ae70(param_1,param_2,local_18,STR_lir_twistedantenna);
  local_10 = &stack0xffffffd4;
  FUN_00444d30(param_2,local_18,param_1,'\0');
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  return;
}

// ===== 0x47ddc0  FUN_0047ddc0  (566 байт)
undefined4 * __cdecl
FUN_0047ddc0(undefined4 *param_1,undefined4 param_2,void *param_3,undefined4 param_4)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  int *local_1c;
  int *local_18;
  undefined4 local_14;
  undefined1 *puStack_10;
  
  local_14 = 0;
  local_18 = (int *)0x0;
  uStack_3 = 0;
  uStack_38 = 0x47de0d;
  piVar1 = FUN_00476770((int *)&local_1c);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  piVar1 = (int *)*piVar1;
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  uStack_38 = 0x47de47;
  piVar2 = FUN_0047c6c0((int *)&local_1c,FUN_0047b350);
  puStack_10 = &stack0xffffffd0;
  FUN_004766e0(piVar1,(int *)*piVar2);
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  puStack_10 = &stack0xffffffd0;
  iVar3 = FUN_0047c7f0(param_3);
  uStack_38 = 0;
  uStack_3c = 2;
  if (iVar3 == 1) {
    puStack_10 = (undefined1 *)&uStack_40;
    uStack_40 = param_4;
    piVar2 = FUN_0047c320((int *)&local_1c);
    puStack_10 = &stack0xffffffd0;
    FUN_004766e0(piVar1,(int *)*piVar2);
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
  }
  else {
    puStack_10 = (undefined1 *)&uStack_40;
    uStack_40 = param_4;
    piVar2 = FUN_0047c320((int *)&local_1c);
    puStack_10 = &stack0xffffffd0;
    FUN_004766e0(piVar1,(int *)*piVar2);
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
  }
  piVar2 = FUN_0047b610(&local_1c,&param_4);
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  piVar2 = (int *)*piVar2;
  local_18 = piVar2;
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  puStack_10 = &stack0xffffffd0;
  uStack_38 = 0x47df80;
  piVar4 = FUN_0047c640((int *)&local_1c);
  puStack_10 = &stack0xffffffd0;
  FUN_004766e0(piVar1,(int *)*piVar4);
  _local_4 = CONCAT31(uStack_3,5);
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  *param_1 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_14 = 1;
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,3);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return param_1;
}

// ===== 0x47e000  FUN_0047e000  (288 байт)
void __cdecl FUN_0047e000(void *param_1,void *param_2)

{
  undefined4 *puVar1;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  FUN_00476770((int *)&local_18);
  local_14 = (int *)&stack0xffffffdc;
  local_10 = &stack0xffffffd4;
  local_4._0_1_ = 2;
  puVar1 = FUN_0047ddc0(&local_14,param_1,param_2,STR_toi_groundsoap);
  local_10 = &stack0xffffffdc;
  local_4._0_1_ = 3;
  FUN_004766e0(local_18,(int *)*puVar1);
  local_4._0_1_ = 2;
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  local_10 = &stack0xffffffd8;
  puVar1 = FUN_0047d9e0(&local_14,param_1,param_2);
  local_10 = &stack0xffffffdc;
  local_4._0_1_ = 4;
  FUN_004766e0(local_18,(int *)*puVar1);
  local_4._0_1_ = 2;
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  local_10 = &stack0xffffffd4;
  FUN_00444d30(param_2,local_18,param_1,'\0');
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  return;
}

// ===== 0x47e120  onBehavior_47e120  (928 байт)  [medium: сравнивает: mum_smeared, dirty_microwave, soap_on_floor, toi/groundsoap, stuffed_toilet]
undefined4 __cdecl onBehavior_47e120(void *param_1,void *param_2,undefined4 *param_3,undefined4 *param_4)

{
  bool bVar1;
  undefined4 uVar2;
  undefined3 extraout_var;
  undefined4 *puVar3;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 uVar4;
  uint3 extraout_var_02;
  undefined3 extraout_var_03;
  undefined3 extraout_var_04;
  char cVar5;
  int *local_18;
  undefined1 *local_14;
  undefined1 *local_10;
  
  local_18 = (int *)&stack0xffffffd4;
  bVar1 = wstring_equals(param_3,STR_mum_smeared);
  local_18 = (int *)&stack0xffffffd4;
  if (bVar1) {
    local_18 = (int *)&stack0xffffffd4;
    uVar2 = FUN_0047d520(param_1,param_2);
    return CONCAT31((int3)((uint)uVar2 >> 8),1);
  }
  bVar1 = wstring_equals(param_3,STR_dirty_microwave);
  if (bVar1) {
    local_18 = (int *)&stack0xffffffd4;
    uVar2 = FUN_0047d780(param_1,param_2);
    return CONCAT31((int3)((uint)uVar2 >> 8),1);
  }
  local_18 = (int *)&stack0xffffffd4;
  bVar1 = wstring_equals(param_3,STR_soap_on_floor);
  if (bVar1) {
    local_18 = (int *)&stack0xffffffd4;
    bVar1 = wstring_equals(param_4,STR_toi_groundsoap);
    if (bVar1) {
      local_18 = (int *)&stack0xffffffd4;
      bVar1 = FUN_00479ff0(param_1,STR_toi_toiletstuffed);
      if (bVar1) {
        local_18 = (int *)&stack0xffffffd4;
        uVar2 = FUN_0047e000(param_1,param_2);
        return CONCAT31((int3)((uint)uVar2 >> 8),1);
      }
      local_18 = (int *)&stack0xffffffd4;
      bVar1 = FUN_00479ff0(param_1,STR_toi_groundsoap);
      uVar4 = extraout_var;
      if (bVar1) {
        cVar5 = '\0';
        local_14 = &stack0xffffffd4;
        local_10 = &stack0xffffffc8;
        local_4._0_1_ = 4;
        puVar3 = FUN_0047ddc0(&local_18,param_1,param_2,param_4);
        local_10 = &stack0xffffffd0;
        local_4._0_1_ = 6;
        FUN_00444d30(param_2,(int *)*puVar3,param_1,cVar5);
        uVar2 = FUN_0044bb80((int *)&local_18);
        return CONCAT31((int3)((uint)uVar2 >> 8),1);
      }
    }
    else {
      cVar5 = '\0';
      local_10 = &stack0xffffffd4;
      local_14 = &stack0xffffffc8;
      local_4._0_1_ = 7;
      puVar3 = FUN_0047ddc0(&local_18,param_1,param_2,param_4);
      local_10 = &stack0xffffffd0;
      local_4._0_1_ = 9;
      FUN_00444d30(param_2,(int *)*puVar3,param_1,cVar5);
      uVar4 = extraout_var_00;
      if (local_18 != (int *)0x0) {
        (**(code **)(*local_18 + 4))();
        uVar4 = extraout_var_01;
      }
    }
    return CONCAT31(uVar4,1);
  }
  local_10 = &stack0xffffffd4;
  bVar1 = wstring_equals(param_3,STR_stuffed_toilet);
  if (!bVar1) {
    return (uint)extraout_var_02 << 8;
  }
  local_10 = &stack0xffffffd4;
  bVar1 = FUN_00479ff0(param_1,STR_toi_groundsoap);
  if (bVar1) {
    local_10 = &stack0xffffffd4;
    uVar2 = FUN_0047e000(param_1,param_2);
    return CONCAT31((int3)((uint)uVar2 >> 8),1);
  }
  local_10 = &stack0xffffffd4;
  bVar1 = FUN_00479ff0(param_1,STR_toi_toiletstuffed);
  uVar4 = extraout_var_03;
  if (bVar1) {
    cVar5 = '\0';
    local_10 = &stack0xffffffd4;
    local_14 = &stack0xffffffcc;
    local_4._0_1_ = 10;
    puVar3 = FUN_0047d9e0(&local_18,param_1,param_2);
    local_10 = &stack0xffffffd0;
    local_4._0_1_ = 0xc;
    FUN_00444d30(param_2,(int *)*puVar3,param_1,cVar5);
    FUN_0044bb80((int *)&local_18);
    uVar4 = extraout_var_04;
  }
  return CONCAT31(uVar4,1);
}

// ===== 0x47e4c0  FUN_0047e4c0  (32 байт)
void __thiscall FUN_0047e4c0(void *this,undefined4 param_1,undefined1 param_2,undefined4 param_3)

{
  *(undefined1 *)((int)this + 4) = param_2;
  *(undefined4 *)((int)this + 8) = param_3;
  *(undefined ***)this = &PTR_LAB_004e5bb4;
  *(undefined4 *)((int)this + 0xc) = param_1;
  return;
}

// ===== 0x47e4e0  FUN_0047e4e0  (22 байт)
void __fastcall FUN_0047e4e0(void *param_1)

{
  *(int *)((int)param_1 + 0x10) = *(int *)((int)param_1 + 0x10) + -1;
  if (*(int *)((int)param_1 + 0x10) == 0) {
    _free(param_1);
  }
  return;
}

// ===== 0x47e520  FUN_0047e520  (170 байт)
undefined4 * __cdecl
FUN_0047e520(undefined4 *param_1,undefined4 param_2,undefined1 param_3,undefined4 param_4)

{
  int *this;
  
  this = operator_new(0x14);
  if (this == (int *)0x0) {
    this = (int *)0x0;
  }
  else {
    FUN_0047e4c0(this,param_2,param_3,param_4);
    *this = (int)&PTR_FUN_004e5bcc;
    this[4] = 0;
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

// ===== 0x47e5d0  FUN_0047e5d0  (114 байт)
void __fastcall FUN_0047e5d0(int param_1)

{
  
  if (*(int **)(param_1 + 0x14) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x14) + 4))();
  }
  *(undefined4 *)(param_1 + 0x14) = 0;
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

// ===== 0x47e650  FUN_0047e650  (204 байт)
undefined4 * __thiscall
FUN_0047e650(void *this,undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,
            undefined4 param_4,char param_5,undefined1 param_6)

{
  
  *(undefined1 *)((int)this + 4) = param_6;
  *(undefined4 *)((int)this + 8) = 3;
  *(undefined ***)this = &PTR_LAB_004e5be8;
  *(undefined4 *)((int)this + 0xc) = 0;
  *(undefined4 *)((int)this + 0x10) = 0;
  *(undefined4 *)((int)this + 0x14) = 0;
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
  if (param_3 != (undefined4 *)0x0) {
    (**(code **)*param_3)();
  }
  if (*(int **)((int)this + 0x14) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x14) + 4))();
  }
  *(undefined4 **)((int)this + 0x14) = param_3;
  *(char *)((int)this + 0x1c) = param_5;
  *(undefined4 *)((int)this + 0x18) = param_4;
  *(uint *)((int)this + 0x20) = (uint)(param_5 == '\0');
  return this;
}

// ===== 0x47e720  FUN_0047e720  (494 байт)
void __thiscall FUN_0047e720(void *this,void *param_1,void *param_2)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  undefined4 *puVar4;
  int *local_1c;
  int *local_18;
  int *local_14;
  undefined1 *local_10;
  
  piVar3 = (int *)0x0;
  local_18 = (int *)&stack0xffffffd0;
  puVar4 = *(undefined4 **)((int)this + 0xc);
  uStack_3 = 0;
  piVar1 = FUN_00418130(param_1,(int *)&local_14);
  FUN_00448bf0((void *)*piVar1,&local_1c,puVar4);
  if (local_14 != (int *)0x0) {
    (**(code **)(*local_14 + 4))();
  }
  local_14 = (int *)0x0;
  local_18 = (int *)0x0;
  if (*(int *)((int)this + 0x18) < 0) {
    local_10 = &stack0xffffffd0;
    _local_4 = CONCAT31(uStack_3,8);
    iVar2 = FUN_00446020(param_2,*(undefined4 **)((int)this + 0x10));
    if (iVar2 < 1) {
      if (*(undefined4 **)((int)this + 0x14) == (undefined4 *)0x0) goto LAB_0047e8d7;
      local_10 = &stack0xffffffd0;
      iVar2 = FUN_00446020(param_2,*(undefined4 **)((int)this + 0x14));
      if (iVar2 < 1) goto LAB_0047e8d7;
      FUN_0045f670(&local_18,(int *)((int)this + 0x14));
    }
    else {
      if (*(undefined4 **)((int)this + 0x10) != (undefined4 *)0x0) {
        (**(code **)**(undefined4 **)((int)this + 0x10))();
      }
      local_18 = *(int **)((int)this + 0x10);
    }
    piVar3 = local_18;
    if (local_18 == (int *)0x0) goto LAB_0047e8d7;
    local_10 = &stack0xffffffc8;
    FUN_00437ac0(param_1,param_2,local_18,-1);
    iVar2 = 1;
  }
  else {
    local_10 = &stack0xffffffd0;
    _local_4 = CONCAT31(uStack_3,7);
    iVar2 = FUN_00446020(local_1c,*(undefined4 **)((int)this + 0x10));
    if (iVar2 < 1) {
      if (*(undefined4 **)((int)this + 0x14) == (undefined4 *)0x0) goto LAB_0047e8d7;
      local_10 = &stack0xffffffd0;
      iVar2 = FUN_00446020(local_1c,*(undefined4 **)((int)this + 0x14));
      if (iVar2 < 1) goto LAB_0047e8d7;
      FUN_0045f670(&local_18,(int *)((int)this + 0x14));
    }
    else {
      if (*(undefined4 **)((int)this + 0x10) != (undefined4 *)0x0) {
        (**(code **)**(undefined4 **)((int)this + 0x10))();
      }
      local_18 = *(int **)((int)this + 0x10);
    }
    piVar3 = local_18;
    if (local_18 == (int *)0x0) goto LAB_0047e8d7;
    local_10 = &stack0xffffffc8;
    FUN_00437ac0(param_1,param_2,local_18,1);
    iVar2 = -*(int *)((int)this + 0x18);
  }
  local_10 = &stack0xffffffc8;
  FUN_00437ac0(param_1,local_1c,piVar3,iVar2);
LAB_0047e8d7:
  if (piVar3 != (int *)0x0) {
    (**(code **)(*piVar3 + 4))();
  }
  _local_4 = CONCAT31(uStack_3,1);
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  return;
}

// ===== 0x47e910  FUN_0047e910  (130 байт)
undefined4 * __thiscall
FUN_0047e910(void *this,undefined4 *param_1,undefined4 *param_2,int *param_3,undefined4 *param_4,
            char *param_5,undefined1 *param_6)

{
  undefined1 uVar1;
  
  uVar1 = *param_6;
  if (*param_3 != 0) {
    param_6 = (undefined1 *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&param_6,&DAT_4f8030);
  }
  param_6 = &stack0xffffffe4;
  FUN_0047e650(this,(undefined4 *)*param_1,(undefined4 *)*param_2,(undefined4 *)0x0,*param_4,
               *param_5,uVar1);
  *(undefined ***)this = &PTR_FUN_004e5c00;
  *(undefined4 *)((int)this + 0x24) = 0;
  return this;
}

// ===== 0x47e9a0  FUN_0047e9a0  (11 байт)
void __fastcall FUN_0047e9a0(int param_1)

{
  *(int *)(param_1 + 0x24) = *(int *)(param_1 + 0x24) + 1;
  return;
}

// ===== 0x47e9b0  FUN_0047e9b0  (132 байт)
undefined4 * __thiscall
FUN_0047e9b0(void *this,undefined4 *param_1,undefined4 *param_2,int *param_3,undefined4 *param_4,
            char *param_5,undefined1 *param_6)

{
  void *this_00;
  undefined4 *puVar1;
  
  this_00 = operator_new(0x28);
  if (this_00 == (void *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1 = FUN_0047e910(this_00,param_1,param_2,param_3,param_4,param_5,param_6);
  }
  *(undefined4 **)this = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return this;
}

// ===== 0x47ea40  FUN_0047ea40  (145 байт)
int * __cdecl FUN_0047ea40(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_10;
  
  piVar2 = FUN_0047e9b0(&local_10,(undefined4 *)&stack0x00000008,(undefined4 *)&stack0x0000000c,
                        (int *)&DAT_4e5be4,(undefined4 *)&stack0x00000010,&stack0x00000014,
                        &stack0x00000018);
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

// ===== 0x47eae0  FUN_0047eae0  (37 байт)
void __fastcall FUN_0047eae0(void *param_1)

{
  *(int *)((int)param_1 + 0x24) = *(int *)((int)param_1 + 0x24) + -1;
  if ((*(int *)((int)param_1 + 0x24) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_0047e5d0((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x47eb10  FUN_0047eb10  (5 байт)
void __fastcall thunk_FUN_0047e5d0(int param_1)

{
  uint uStack_4;
  
  uStack_4 = 1;
  if (*(int **)(param_1 + 0x14) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x14) + 4))();
  }
  *(undefined4 *)(param_1 + 0x14) = 0;
  uStack_4 = uStack_4 & 0xffffff00;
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

// ===== 0x47eb20  FUN_0047eb20  (309 байт)
bool __thiscall FUN_0047eb20(void *this,void *param_1)

{
  int *piVar1;
  int iVar2;
  bool bVar3;
  undefined4 *puVar4;
  int *local_24;
  int *local_20;
  undefined1 *local_1c;
  undefined1 auStack_18 [4];
  undefined4 uStack_14;
  int iStack_10;
  
  local_1c = &stack0xffffffd0;
  puVar4 = *(undefined4 **)((int)this + 0xc);
  uStack_3 = 0;
  piVar1 = FUN_00418130(param_1,(int *)&local_20);
  FUN_00448bf0((void *)*piVar1,&local_24,puVar4);
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
  }
  local_20 = (int *)0x0;
  if (local_24 != (int *)0x0) {
    puVar4 = *(undefined4 **)((int)this + 0x10);
    if (puVar4 == (undefined4 *)0x0) {
      uStack_14 = FUN_00441090();
      iStack_10 = 0;
      FUN_00447b10(local_24,auStack_18);
      bVar3 = iStack_10 != 0;
      FUN_004461f0(auStack_18);
    }
    else {
      local_1c = &stack0xffffffd0;
      if (*(int *)((int)this + 0x18) < 0) {
        local_1c = &stack0xffffffd0;
        bVar3 = FUN_00446100(local_24,puVar4);
        _local_4 = CONCAT31(uStack_3,1);
        if (local_24 == (int *)0x0) {
          return bVar3;
        }
        (**(code **)(*local_24 + 4))();
        return bVar3;
      }
      iVar2 = FUN_00446020(local_24,puVar4);
      bVar3 = 0 < iVar2;
    }
    _local_4 = CONCAT31(uStack_3,1);
    if (local_24 != (int *)0x0) {
      (**(code **)(*local_24 + 4))();
    }
    return bVar3;
  }
  return false;
}

// ===== 0x47ec60  FUN_0047ec60  (466 байт)
void __thiscall FUN_0047ec60(void *this,void *param_1,void *param_2)

{
  int *_Memory;
  int *piVar1;
  int iVar2;
  undefined4 *puVar3;
  int *local_28;
  int *local_24;
  int *local_20;
  undefined1 *puStack_1c;
  undefined1 local_18 [4];
  int *piStack_14;
  int iStack_10;
  
  local_20 = (int *)&stack0xffffffc4;
  puVar3 = *(undefined4 **)((int)this + 0xc);
  uStack_3 = 0;
  piVar1 = FUN_00418130(param_1,(int *)&local_24);
  FUN_00448bf0((void *)*piVar1,&local_28,puVar3);
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  local_24 = (int *)0x0;
  if (local_28 != (int *)0x0) {
    piStack_14 = (int *)FUN_00441090();
    iStack_10 = 0;
    FUN_00447b10(local_28,local_18);
    while (iStack_10 != 0) {
      if (piStack_14 == (int *)0x0) {
        iVar2 = 0;
      }
      else {
        iVar2 = *piStack_14;
      }
      piVar1 = *(int **)(iVar2 + 8);
      local_20 = piVar1;
      if (piVar1 != (int *)0x0) {
        (**(code **)*piVar1)();
      }
      _local_4 = CONCAT31(uStack_3,8);
      if ((piStack_14 != (int *)0x0) && (_Memory = (int *)*piStack_14, _Memory != piStack_14)) {
        *(int *)_Memory[1] = *_Memory;
        *(int *)(*_Memory + 4) = _Memory[1];
        if ((int *)_Memory[2] != (int *)0x0) {
          (**(code **)(*(int *)_Memory[2] + 4))();
        }
        _Memory[2] = 0;
        _free(_Memory);
        iStack_10 = iStack_10 + -1;
      }
      puStack_1c = &stack0xffffffbc;
      FUN_00437ac0(param_1,param_2,piVar1,1);
      if (*(int *)((int)this + 0x18) != 0) {
        puStack_1c = &stack0xffffffbc;
        FUN_00437ac0(param_1,local_28,piVar1,-1);
      }
      if (piVar1 != (int *)0x0) {
        (**(code **)(*piVar1 + 4))();
      }
    }
    if (piStack_14 == (int *)0x0) {
      piVar1 = (int *)0x0;
    }
    else {
      piVar1 = (int *)*piStack_14;
    }
    FUN_00441890(local_18,&puStack_1c,piVar1,piStack_14);
    _free(piStack_14);
  }
  _local_4 = CONCAT31(uStack_3,1);
  if (local_28 != (int *)0x0) {
    (**(code **)(*local_28 + 4))();
  }
  return;
}

// ===== 0x47ee40  FUN_0047ee40  (939 байт)
uint __thiscall FUN_0047ee40(void *this,void *param_1,void *param_2)

{
  bool bVar1;
  int *piVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  int iVar6;
  int *piStack_34;
  int *local_30;
  int *local_2c;
  int *local_28;
  int *local_24;
  undefined1 *puStack_20;
  undefined4 local_1c [2];
  int aiStack_14 [2];
  
  FUN_00444690(param_2,local_1c);
  local_24 = (int *)&stack0xffffffbc;
  puVar5 = *(undefined4 **)((int)this + 0xc);
  local_4._0_1_ = 2;
  piVar2 = FUN_00418130(param_1,(int *)&local_2c);
  local_4._0_1_ = 4;
  FUN_00448bf0((void *)*piVar2,&local_30,puVar5);
  local_4._0_1_ = 6;
  if (local_2c != (int *)0x0) {
    (**(code **)(*local_2c + 4))();
  }
  local_2c = (int *)0x0;
  piVar2 = FUN_00418130(param_2,(int *)&local_28);
  local_24 = (int *)&stack0xffffffbc;
  local_4._0_1_ = 7;
  FUN_00445aa0(local_30,aiStack_14,(undefined4 *)*piVar2);
  local_4._0_1_ = 6;
  if (local_28 != (int *)0x0) {
    (**(code **)(*local_28 + 4))();
  }
  uVar3 = *(uint *)((int)this + 0x20);
  if (uVar3 == 0) {
    local_24 = (int *)&stack0xffffffb0;
    FUN_00477f60(&piStack_34,*(int **)((int)this + 0xc),STR_open);
    local_24 = (int *)&stack0xffffffb4;
    local_4._0_1_ = 8;
    uVar3 = FUN_00444d30(param_2,piStack_34,param_1,'\x01');
    *(undefined4 *)((int)this + 0x20) = 1;
    piVar2 = piStack_34;
LAB_0047ef6e:
    if (piVar2 == (int *)0x0) goto LAB_0047ef77;
    iVar6 = *piVar2;
  }
  else {
    if (uVar3 != 1) {
      if (uVar3 == 2) {
        puStack_20 = &stack0xffffffb8;
        if (*(int *)((int)this + 0x10) == 0) {
          FUN_0047ec60(this,param_1,param_2);
          uVar3 = 4 - (*(char *)((int)this + 0x1c) != '\0');
          *(uint *)((int)this + 0x20) = uVar3;
        }
        else {
          puStack_20 = &stack0xffffffb8;
          FUN_0047e720(this,param_1,param_2);
          uVar3 = 4 - (*(char *)((int)this + 0x1c) != '\0');
          *(uint *)((int)this + 0x20) = uVar3;
        }
        goto LAB_0047ef77;
      }
      if (uVar3 != 3) {
        if (uVar3 == 4) {
          uVar4 = FUN_0044bb80((int *)&local_30);
          return CONCAT31((int3)((uint)uVar4 >> 8),1);
        }
        goto LAB_0047ef77;
      }
      puStack_20 = &stack0xffffffb0;
      FUN_00477f60(&local_28,*(int **)((int)this + 0xc),STR_close);
      puStack_20 = &stack0xffffffb4;
      local_4._0_1_ = 0xf;
      uVar3 = FUN_00444d30(param_2,local_28,param_1,'\x01');
      *(undefined4 *)((int)this + 0x20) = 4;
      piVar2 = local_28;
      goto LAB_0047ef6e;
    }
    piStack_34 = (int *)0x0;
    local_24 = (int *)&stack0xffffffb8;
    local_4._0_1_ = 9;
    bVar1 = FUN_0047eb20(this,param_1);
    if (bVar1) {
      puVar5 = &STR_give;
      if (-1 < *(int *)((int)this + 0x18)) {
        puVar5 = &STR_take;
      }
      local_24 = (int *)&stack0xffffffb0;
      piVar2 = FUN_00477f60(&local_28,*(int **)((int)this + 0xc),(undefined4 *)*puVar5);
      local_4._0_1_ = 10;
      uVar3 = FUN_0045f670(&piStack_34,piVar2);
      if (local_28 != (int *)0x0) {
        uVar3 = (**(code **)(*local_28 + 4))();
      }
      *(undefined4 *)((int)this + 0x20) = 2;
    }
    else {
      puStack_20 = &stack0xffffffb4;
      local_4._0_1_ = 0xb;
      puVar5 = STR_surprise;
      piVar2 = FUN_00418130(param_2,(int *)&local_24);
      puStack_20 = &stack0xffffffb0;
      local_4._0_1_ = 0xd;
      piVar2 = FUN_00477f60(&local_28,(int *)*piVar2,puVar5);
      local_4._0_1_ = 0xe;
      uVar3 = FUN_0045f670(&piStack_34,piVar2);
      local_4._0_1_ = 0xd;
      if (local_28 != (int *)0x0) {
        uVar3 = (**(code **)(*local_28 + 4))();
      }
      local_28 = (int *)0x0;
      if (local_24 != (int *)0x0) {
        uVar3 = (**(code **)(*local_24 + 4))();
      }
      *(uint *)((int)this + 0x20) = 4 - (uint)(*(char *)((int)this + 0x1c) != '\0');
    }
    piVar2 = piStack_34;
    if (piStack_34 != (int *)0x0) {
      puStack_20 = &stack0xffffffb4;
      uVar3 = FUN_00444d30(param_2,piStack_34,param_1,'\x01');
    }
    if (piVar2 == (int *)0x0) goto LAB_0047ef77;
    iVar6 = *piVar2;
  }
  local_4._0_1_ = 6;
  uVar3 = (**(code **)(iVar6 + 4))();
LAB_0047ef77:
  if (local_30 != (int *)0x0) {
    uVar3 = (**(code **)(*local_30 + 4))();
  }
  return uVar3 & 0xffffff00;
}

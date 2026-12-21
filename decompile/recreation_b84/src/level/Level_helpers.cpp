// Вспомогательные: умные указатели, строки
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x47f1f0–0x480f40, функций: 80.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x47f1f0  FUN_0047f1f0  (68 байт)
void FUN_0047f1f0(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0xe8))();
  return;
}

// ===== 0x47f240  ProgressBarJob::init  (134 байт)  [high: Level_helpers.cpp:19. Цепочка 0x47f660 → 0x47f2f0; длительность +0xc, счётчик +0x10, ссылка на цель +0x14.]
undefined4 * __thiscall
ProgressBarJob::init(void *this,undefined4 *param_1,undefined4 param_2,undefined1 param_3)

{
  
  *(undefined1 *)((int)this + 4) = param_3;
  *(undefined4 *)((int)this + 8) = 2;
  *(undefined ***)this = &PTR_LAB_004e5c18;
  *(undefined4 *)((int)this + 0x14) = 0;
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 0x14) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x14) + 4))();
  }
  *(undefined4 **)((int)this + 0x14) = param_1;
  *(undefined4 *)((int)this + 0xc) = param_2;
  *(undefined4 *)((int)this + 0x10) = 0;
  return this;
}

// ===== 0x47f2d0  FUN_0047f2d0  (11 байт)
void __fastcall FUN_0047f2d0(int param_1)

{
  *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
  return;
}

// ===== 0x47f2e0  FUN_0047f2e0  (11 байт)
void __fastcall FUN_0047f2e0(int param_1)

{
  *(int *)(param_1 + 0x18) = *(int *)(param_1 + 0x18) + 1;
  return;
}

// ===== 0x47f2f0  ProgressBarJob::allocRef  (146 байт)  [high: Level_helpers.cpp:57. Фабрика 0x47f660 вызывает этот аллокатор: 0x1c байт, 0x47f240, таблица 0x4e5c3c.]
undefined4 * __thiscall
ProgressBarJob::allocRef(void *this,undefined4 *param_1,undefined4 *param_2,undefined1 *param_3)

{
  undefined4 *this_00;
  undefined4 *puVar1;
  
  this_00 = operator_new(0x1c);
  puVar1 = (undefined4 *)0x0;
  if (this_00 != (undefined4 *)0x0) {
    ProgressBarJob::init(this_00,(undefined4 *)*param_1,*param_2,*param_3);
    *this_00 = &PTR_FUN_004e5c3c;
    this_00[6] = 0;
    puVar1 = this_00;
  }
  *(undefined4 **)this = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return this;
}

// ===== 0x47f390  ProgressBarJob::postCompletion  (278 байт)  [high: Level_helpers.cpp:80. Шлёт сообщение 0x4e5c30 с целью из +0x14 и фиксированным значением 100; тот же формат в 0x47f4b0.]
undefined4 * __thiscall ProgressBarJob::postCompletion(void *this,undefined4 param_1,void *param_2)

{
  int *piVar1;
  int *piVar2;
  int *unaff_ESI;
  undefined4 *unaff_retaddr;
  int *local_1c;
  undefined4 local_18;
  int *local_14;
  undefined1 *puStack_10;
  
  local_18 = 0;
  piVar1 = operator_new(0x18);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    piVar1[1] = 0;
    *piVar1 = (int)&PTR_FUN_004e5c30;
    piVar1[5] = 0;
  }
  local_1c = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 3;
  local_14 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  if (*(undefined4 **)((int)this + 0x14) != (undefined4 *)0x0) {
    (**(code **)**(undefined4 **)((int)this + 0x14))();
  }
  if ((int *)piVar1[1] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[1] + 4))();
  }
  puStack_10 = &stack0xffffffd8;
  piVar1[1] = *(int *)((int)this + 0x14);
  piVar1[4] = 100;
  local_4._0_1_ = 6;
  piVar2 = FUN_0042d7b0(param_2,(int *)&local_1c);
  (**(code **)(*(int *)*piVar2 + 8))();
  puStack_8._0_1_ = 5;
  if (unaff_ESI != (int *)0x0) {
    (**(code **)(*unaff_ESI + 4))();
  }
  *unaff_retaddr = 0;
  local_1c = (int *)0x1;
  (**(code **)(*piVar1 + 4))();
  return unaff_retaddr;
}

// ===== 0x47f4b0  ProgressBarJob::run  (428 байт)  [high: Level_helpers.cpp:137. Для STR_progressbar вычисляет точку через 0x445aa0 и процент из счётчика +0x10 и длительности +0xc.]
uint __thiscall ProgressBarJob::run(void *this,void *param_1)

{
  int iVar1;
  uint3 uVar2;
  int *piVar3;
  int *piVar4;
  undefined4 uVar5;
  undefined4 unaff_EBX;
  undefined4 *puVar6;
  undefined4 uStack_28;
  void *local_24;
  int *local_20;
  int *local_1c;
  int *piStack_18;
  undefined1 *puStack_14;
  void *pvStack_10;
  
  uVar2 = (uint3)uStack_28;
  local_1c = (int *)&stack0xffffffc4;
  puVar6 = *(undefined4 **)((int)this + 0x14);
  uStack_28 = (int *)(uint)(uint3)uStack_28;
  uStack_3 = 0;
  piVar3 = FUN_00418130(param_1,(int *)&local_20);
  Level::findGLObject((void *)*piVar3,&local_24,puVar6);
  _local_4 = CONCAT31(uStack_3,6);
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
  }
  local_20 = (int *)0x0;
  piVar3 = operator_new(0x18);
  if (piVar3 == (int *)0x0) {
    piVar3 = (int *)0x0;
  }
  else {
    piVar3[1] = 0;
    *piVar3 = (int)&PTR_FUN_004e5c30;
    piVar3[5] = 0;
  }
  local_1c = piVar3;
  if (piVar3 != (int *)0x0) {
    (**(code **)*piVar3)();
  }
  piStack_18 = piVar3;
  if (piVar3 != (int *)0x0) {
    (**(code **)*piVar3)();
  }
  _local_4 = CONCAT31(uStack_3,9);
  if (piVar3 != (int *)0x0) {
    (**(code **)(*piVar3 + 4))();
  }
  if (*(undefined4 **)((int)this + 0x14) != (undefined4 *)0x0) {
    (**(code **)**(undefined4 **)((int)this + 0x14))();
  }
  if ((int *)piVar3[1] != (int *)0x0) {
    (**(code **)(*(int *)piVar3[1] + 4))();
  }
  piVar3[1] = *(int *)((int)this + 0x14);
  if ((local_24 == (void *)0x0) ||
     (iVar1 = *(int *)((int)this + 0x10), *(int *)((int)this + 0x10) = iVar1 + 1,
     *(int *)((int)this + 0xc) <= iVar1)) {
    uStack_28 = (int *)CONCAT13(1,uVar2);
  }
  else {
    local_1c = (int *)&stack0xffffffc4;
    piVar4 = (int *)GLObject::getHotspotPosition(local_24,(int *)&puStack_14,STR_progressbar);
    piVar3[2] = *piVar4;
    piVar3[3] = piVar4[1];
    if (*(int *)((int)this + 0xc) != 0) {
      piVar3[4] = (*(int *)((int)this + 0x10) * 100) / *(int *)((int)this + 0xc);
      goto LAB_0047f5ed;
    }
  }
  piVar3[4] = 100;
LAB_0047f5ed:
  puStack_14 = &stack0xffffffc4;
  piVar4 = FUN_0042d7b0(param_1,(int *)&local_1c);
  _local_4 = CONCAT31(uStack_3,0xc);
  (**(code **)(*(int *)*piVar4 + 8))();
  puStack_8._0_1_ = 9;
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
  }
  puStack_8._0_1_ = 6;
  uVar5 = (**(code **)(*piVar3 + 4))();
  if (uStack_28 != (int *)0x0) {
    uVar5 = (**(code **)(*uStack_28 + 4))();
  }
  return CONCAT31((int3)((uint)uVar5 >> 8),(char)((uint)unaff_EBX >> 0x18));
}

// ===== 0x47f660  makeProgressBarJob  (130 байт)  [high: Level_helpers.cpp:229. 0x4772f0 создаёт задачу при установленном +0x25 и наличии цели, передаёт три параметра в 0x47f2f0.]
int * __cdecl makeProgressBarJob(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_10;
  
  piVar2 = ProgressBarJob::allocRef(&local_10,(undefined4 *)&stack0x00000008,(undefined4 *)&stack0x0000000c,
                        &stack0x00000010);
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

// ===== 0x47f6f0  FUN_0047f6f0  (37 байт)
void __fastcall FUN_0047f6f0(void *param_1)

{
  *(int *)((int)param_1 + 0x18) = *(int *)((int)param_1 + 0x18) + -1;
  if ((*(int *)((int)param_1 + 0x18) == 0) && (param_1 != (void *)0x0)) {
    FUN_0047f720((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x47f720  FUN_0047f720  (24 байт)
void __fastcall FUN_0047f720(int param_1)

{
  if (*(int **)(param_1 + 0x14) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x14) + 4))();
  }
  *(undefined4 *)(param_1 + 0x14) = 0;
  return;
}

// ===== 0x47f740  FUN_0047f740  (36 байт)
/* Library Function - Single Match
    void * __cdecl operator new(unsigned int)
   
   Library: Visual Studio 2003 Release */

void * __cdecl operator_new(uint param_1)

{
  int iVar1;
  void *pvVar2;
  
  while( true ) {
    pvVar2 = _malloc(param_1);
    if (pvVar2 != (void *)0x0) break;
    iVar1 = __callnewh(param_1);
    if (iVar1 == 0) {
      throwBadAllocation();
    }
  }
  return pvVar2;
}

// ===== 0x47f764  throwInvalidStringPosition  (63 байт)  [high: Level_helpers.cpp:297. Диагностика invalid string position и безвозвратный вызов __CxxThrowException_8.]
void throwInvalidStringPosition(void)

{
  int unaff_EBP;
  
  FUN_00481280();
  FUN_00404310((void *)(unaff_EBP + -0x28),"invalid string position");
  *(undefined4 *)(unaff_EBP + -4) = 0;
  FUN_00403fa0((void *)(unaff_EBP + -0x50),unaff_EBP + -0x28);
  *(undefined ***)(unaff_EBP + -0x50) = &PTR_FUN_004e5c70;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(unaff_EBP + -0x50,&DAT_4f7f10);
}

// ===== 0x47f7a4  throwStringTooLong  (63 байт)  [high: Level_helpers.cpp:312. Диагностика string too long и безвозвратный вызов __CxxThrowException_8.]
void throwStringTooLong(void)

{
  int unaff_EBP;
  
  FUN_00481280();
  FUN_00404310((void *)(unaff_EBP + -0x28),"string too long");
  *(undefined4 *)(unaff_EBP + -4) = 0;
  FUN_00403fa0((void *)(unaff_EBP + -0x50),unaff_EBP + -0x28);
  *(undefined ***)(unaff_EBP + -0x50) = &PTR_FUN_004e5c64;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(unaff_EBP + -0x50,&DAT_4f7ff4);
}

// ===== 0x47f7e4  FUN_0047f7e4  (5 байт)
void * __cdecl operator_new(uint param_1)

{
  int iVar1;
  void *pvVar2;
  
  while( true ) {
    pvVar2 = _malloc(param_1);
    if (pvVar2 != (void *)0x0) break;
    iVar1 = __callnewh(param_1);
    if (iVar1 == 0) {
      throwBadAllocation();
    }
  }
  return pvVar2;
}

// ===== 0x47f7e9  FUN_0047f7e9  (11 байт)
void __fastcall FUN_0047f7e9(exception *param_1)

{
  *(undefined ***)param_1 = &PTR_FUN_004e5ca4;
  exception::~exception(param_1);
  return;
}

// ===== 0x47f7f4  FUN_0047f7f4  (28 байт)
exception * __thiscall FUN_0047f7f4(void *this,byte param_1)

{
  FUN_0047f7e9(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x47f828  throwBadAllocation  (96 байт)  [high: Level_helpers.cpp:365. Ветка отказа operator_new 0x47f740; bad allocation и безвозвратный __CxxThrowException_8.]
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void throwBadAllocation(void)

{
  undefined **local_14 [3];
  char *local_8;
  
  if ((_DAT_51ba80 & 1) == 0) {
    _DAT_51ba80 = _DAT_51ba80 | 1;
    local_8 = "bad allocation";
    exception::exception((exception *)&DAT_51ba74,&local_8);
    _DAT_51ba74 = &PTR_FUN_004e5ca4;
    _atexit((_func_4879 *)&LAB_004db470);
  }
  exception::exception((exception *)local_14,(exception *)&DAT_51ba74);
  local_14[0] = &PTR_FUN_004e5ca4;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_14,&DAT_4f7eac);
}

// ===== 0x47f889  FUN_0047f889  (128 байт)
/* Library Function - Single Match
    __onexit_lk
   
   Library: Visual Studio 2003 Release */

void __onexit_lk(void)

{
  size_t sVar1;
  void *pvVar2;
  size_t sVar3;
  undefined4 unaff_EDI;
  
  sVar1 = __msize(DAT_51e9a8);
  if (sVar1 < (uint)((int)DAT_51e9a4 + (4 - (int)DAT_51e9a8))) {
    sVar3 = 0x800;
    if (sVar1 < 0x800) {
      sVar3 = sVar1;
    }
    pvVar2 = _realloc(DAT_51e9a8,sVar3 + sVar1);
    if (pvVar2 == (void *)0x0) {
      pvVar2 = _realloc(DAT_51e9a8,sVar1 + 0x10);
      if (pvVar2 == (void *)0x0) {
        return;
      }
    }
    DAT_51e9a4 = (undefined4 *)((int)pvVar2 + ((int)DAT_51e9a4 - (int)DAT_51e9a8 >> 2) * 4);
    DAT_51e9a8 = pvVar2;
  }
  *DAT_51e9a4 = unaff_EDI;
  DAT_51e9a4 = DAT_51e9a4 + 1;
  return;
}

// ===== 0x47f909  FUN_0047f909  (40 байт)
/* Library Function - Single Match
    ___onexitinit
   
   Library: Visual Studio 2003 Release */

undefined4 ___onexitinit(void)

{
  DAT_51e9a8 = _malloc(0x80);
  if (DAT_51e9a8 == (undefined4 *)0x0) {
    return 0x18;
  }
  *DAT_51e9a8 = 0;
  DAT_51e9a4 = DAT_51e9a8;
  return 0;
}

// ===== 0x47f931  FUN_0047f931  (50 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    __onexit
   
   Library: Visual Studio 2003 Release */

_onexit_t __cdecl __onexit(_onexit_t _Func)

{
  _onexit_t p_Var1;
  
  FUN_0048147c();
  p_Var1 = (_onexit_t)__onexit_lk();
  FUN_0047f963();
  return p_Var1;
}

// ===== 0x47f963  FUN_0047f963  (6 байт)
void FUN_0047f963(void)

{
  FUN_00481485();
  return;
}

// ===== 0x47f969  FUN_0047f969  (18 байт)
/* Library Function - Single Match
    _atexit
   
   Library: Visual Studio 2003 Release */

int __cdecl _atexit(_func_4879 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = __onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ===== 0x47f984  FUN_0047f984  (5 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */

void __cdecl _free(void *_Memory)

{
  uint *puVar1;
  
  if (_Memory != (void *)0x0) {
    if (DAT_51e884 == 3) {
      __lock(4);
      puVar1 = (uint *)___sbh_find_block((int)_Memory);
      if (puVar1 != (uint *)0x0) {
        ___sbh_free_block(puVar1,(int)_Memory);
      }
      FUN_00480db3();
      if (puVar1 != (uint *)0x0) {
        return;
      }
    }
    HeapFree(DAT_51e880,0,_Memory);
  }
  return;
}

// ===== 0x47f989  FUN_0047f989  (41 байт)
void __fastcall FUN_0047f989(undefined4 *param_1)

{
  *param_1 = &type_info::vftable;
  __lock(0xe);
  if ((void *)param_1[1] != (void *)0x0) {
    _free((void *)param_1[1]);
  }
  FUN_00481766(0xe);
  return;
}

// ===== 0x47f9b2  FUN_0047f9b2  (28 байт)
undefined4 * __thiscall FUN_0047f9b2(void *this,byte param_1)

{
  FUN_0047f989(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x47f9d0  FUN_0047f9d0  (672 байт)
/* Library Function - Single Match
    _memmove
   
   Libraries: Visual Studio 2003 Debug, Visual Studio 2003 Release */

void * __cdecl _memmove(void *_Dst,void *_Src,size_t _Size)

{
  uint uVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  if ((_Src < _Dst) && (_Dst < (void *)(_Size + (int)_Src))) {
    puVar3 = (undefined4 *)((_Size - 4) + (int)_Src);
    puVar4 = (undefined4 *)((_Size - 4) + (int)_Dst);
    if (((uint)puVar4 & 3) == 0) {
      uVar1 = _Size >> 2;
      uVar2 = _Size & 3;
      if (7 < uVar1) {
        for (; uVar1 != 0; uVar1 = uVar1 - 1) {
          *puVar4 = *puVar3;
          puVar3 = puVar3 + -1;
          puVar4 = puVar4 + -1;
        }
        switch(uVar2) {
        case 0:
          return _Dst;
        case 2:
          goto switchD_0047fb8b_caseD_2;
        case 3:
          goto switchD_0047fb8b_caseD_3;
        }
        goto switchD_0047fb8b_caseD_1;
      }
    }
    else {
      switch(_Size) {
      case 0:
        goto switchD_0047fb8b_caseD_0;
      case 1:
        goto switchD_0047fb8b_caseD_1;
      case 2:
        goto switchD_0047fb8b_caseD_2;
      case 3:
        goto switchD_0047fb8b_caseD_3;
      default:
        uVar1 = _Size - ((uint)puVar4 & 3);
        switch((uint)puVar4 & 3) {
        case 1:
          uVar2 = uVar1 & 3;
          *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
          puVar3 = (undefined4 *)((int)puVar3 + -1);
          uVar1 = uVar1 >> 2;
          puVar4 = (undefined4 *)((int)puVar4 - 1);
          if (7 < uVar1) {
            for (; uVar1 != 0; uVar1 = uVar1 - 1) {
              *puVar4 = *puVar3;
              puVar3 = puVar3 + -1;
              puVar4 = puVar4 + -1;
            }
            switch(uVar2) {
            case 0:
              return _Dst;
            case 2:
              goto switchD_0047fb8b_caseD_2;
            case 3:
              goto switchD_0047fb8b_caseD_3;
            }
            goto switchD_0047fb8b_caseD_1;
          }
          break;
        case 2:
          uVar2 = uVar1 & 3;
          *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
          uVar1 = uVar1 >> 2;
          *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
          puVar3 = (undefined4 *)((int)puVar3 + -2);
          puVar4 = (undefined4 *)((int)puVar4 - 2);
          if (7 < uVar1) {
            for (; uVar1 != 0; uVar1 = uVar1 - 1) {
              *puVar4 = *puVar3;
              puVar3 = puVar3 + -1;
              puVar4 = puVar4 + -1;
            }
            switch(uVar2) {
            case 0:
              return _Dst;
            case 2:
              goto switchD_0047fb8b_caseD_2;
            case 3:
              goto switchD_0047fb8b_caseD_3;
            }
            goto switchD_0047fb8b_caseD_1;
          }
          break;
        case 3:
          uVar2 = uVar1 & 3;
          *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
          *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
          uVar1 = uVar1 >> 2;
          *(undefined1 *)((int)puVar4 + 1) = *(undefined1 *)((int)puVar3 + 1);
          puVar3 = (undefined4 *)((int)puVar3 + -3);
          puVar4 = (undefined4 *)((int)puVar4 - 3);
          if (7 < uVar1) {
            for (; uVar1 != 0; uVar1 = uVar1 - 1) {
              *puVar4 = *puVar3;
              puVar3 = puVar3 + -1;
              puVar4 = puVar4 + -1;
            }
            switch(uVar2) {
            case 0:
              return _Dst;
            case 2:
              goto switchD_0047fb8b_caseD_2;
            case 3:
              goto switchD_0047fb8b_caseD_3;
            }
            goto switchD_0047fb8b_caseD_1;
          }
        }
      }
    }
    switch(uVar1) {
    case 7:
      puVar4[7 - uVar1] = puVar3[7 - uVar1];
    case 6:
      puVar4[6 - uVar1] = puVar3[6 - uVar1];
    case 5:
      puVar4[5 - uVar1] = puVar3[5 - uVar1];
    case 4:
      puVar4[4 - uVar1] = puVar3[4 - uVar1];
    case 3:
      puVar4[3 - uVar1] = puVar3[3 - uVar1];
    case 2:
      puVar4[2 - uVar1] = puVar3[2 - uVar1];
    case 1:
      puVar4[1 - uVar1] = puVar3[1 - uVar1];
      puVar3 = puVar3 + -uVar1;
      puVar4 = puVar4 + -uVar1;
    }
    switch(uVar2) {
    case 1:
switchD_0047fb8b_caseD_1:
      *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
      return _Dst;
    case 2:
switchD_0047fb8b_caseD_2:
      *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
      *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
      return _Dst;
    case 3:
switchD_0047fb8b_caseD_3:
      *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
      *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
      *(undefined1 *)((int)puVar4 + 1) = *(undefined1 *)((int)puVar3 + 1);
      return _Dst;
    }
switchD_0047fb8b_caseD_0:
    return _Dst;
  }
  puVar3 = _Dst;
  if (((uint)_Dst & 3) == 0) {
    uVar1 = _Size >> 2;
    uVar2 = _Size & 3;
    if (7 < uVar1) {
      for (; uVar1 != 0; uVar1 = uVar1 - 1) {
        *puVar3 = *(undefined4 *)_Src;
        _Src = (undefined4 *)((int)_Src + 4);
        puVar3 = puVar3 + 1;
      }
      switch(uVar2) {
      case 0:
        return _Dst;
      case 2:
        goto switchD_0047fa05_caseD_2;
      case 3:
        goto switchD_0047fa05_caseD_3;
      }
      goto switchD_0047fa05_caseD_1;
    }
  }
  else {
    switch(_Size) {
    case 0:
      goto switchD_0047fa05_caseD_0;
    case 1:
      goto switchD_0047fa05_caseD_1;
    case 2:
      goto switchD_0047fa05_caseD_2;
    case 3:
      goto switchD_0047fa05_caseD_3;
    default:
      uVar1 = (_Size - 4) + ((uint)_Dst & 3);
      switch((uint)_Dst & 3) {
      case 1:
        uVar2 = uVar1 & 3;
        *(undefined1 *)_Dst = *(undefined1 *)_Src;
        *(undefined1 *)((int)_Dst + 1) = *(undefined1 *)((int)_Src + 1);
        uVar1 = uVar1 >> 2;
        *(undefined1 *)((int)_Dst + 2) = *(undefined1 *)((int)_Src + 2);
        _Src = (void *)((int)_Src + 3);
        puVar3 = (undefined4 *)((int)_Dst + 3);
        if (7 < uVar1) {
          for (; uVar1 != 0; uVar1 = uVar1 - 1) {
            *puVar3 = *(undefined4 *)_Src;
            _Src = (undefined4 *)((int)_Src + 4);
            puVar3 = puVar3 + 1;
          }
          switch(uVar2) {
          case 0:
            return _Dst;
          case 2:
            goto switchD_0047fa05_caseD_2;
          case 3:
            goto switchD_0047fa05_caseD_3;
          }
          goto switchD_0047fa05_caseD_1;
        }
        break;
      case 2:
        uVar2 = uVar1 & 3;
        *(undefined1 *)_Dst = *(undefined1 *)_Src;
        uVar1 = uVar1 >> 2;
        *(undefined1 *)((int)_Dst + 1) = *(undefined1 *)((int)_Src + 1);
        _Src = (void *)((int)_Src + 2);
        puVar3 = (undefined4 *)((int)_Dst + 2);
        if (7 < uVar1) {
          for (; uVar1 != 0; uVar1 = uVar1 - 1) {
            *puVar3 = *(undefined4 *)_Src;
            _Src = (undefined4 *)((int)_Src + 4);
            puVar3 = puVar3 + 1;
          }
          switch(uVar2) {
          case 0:
            return _Dst;
          case 2:
            goto switchD_0047fa05_caseD_2;
          case 3:
            goto switchD_0047fa05_caseD_3;
          }
          goto switchD_0047fa05_caseD_1;
        }
        break;
      case 3:
        uVar2 = uVar1 & 3;
        *(undefined1 *)_Dst = *(undefined1 *)_Src;
        _Src = (void *)((int)_Src + 1);
        uVar1 = uVar1 >> 2;
        puVar3 = (undefined4 *)((int)_Dst + 1);
        if (7 < uVar1) {
          for (; uVar1 != 0; uVar1 = uVar1 - 1) {
            *puVar3 = *(undefined4 *)_Src;
            _Src = (undefined4 *)((int)_Src + 4);
            puVar3 = puVar3 + 1;
          }
          switch(uVar2) {
          case 0:
            return _Dst;
          case 2:
            goto switchD_0047fa05_caseD_2;
          case 3:
            goto switchD_0047fa05_caseD_3;
          }
          goto switchD_0047fa05_caseD_1;
        }
      }
    }
  }
  switch(uVar1) {
  case 7:
    puVar3[uVar1 - 7] = *(undefined4 *)((int)_Src + (uVar1 - 7) * 4);
  case 6:
    puVar3[uVar1 - 6] = *(undefined4 *)((int)_Src + (uVar1 - 6) * 4);
  case 5:
    puVar3[uVar1 - 5] = *(undefined4 *)((int)_Src + (uVar1 - 5) * 4);
  case 4:
    puVar3[uVar1 - 4] = *(undefined4 *)((int)_Src + (uVar1 - 4) * 4);
  case 3:
    puVar3[uVar1 - 3] = *(undefined4 *)((int)_Src + (uVar1 - 3) * 4);
  case 2:
    puVar3[uVar1 - 2] = *(undefined4 *)((int)_Src + (uVar1 - 2) * 4);
  case 1:
    puVar3[uVar1 - 1] = *(undefined4 *)((int)_Src + (uVar1 - 1) * 4);
    _Src = (void *)((int)_Src + uVar1 * 4);
    puVar3 = puVar3 + uVar1;
  }
  switch(uVar2) {
  case 1:
switchD_0047fa05_caseD_1:
    *(undefined1 *)puVar3 = *(undefined1 *)_Src;
    return _Dst;
  case 2:
switchD_0047fa05_caseD_2:
    *(undefined1 *)puVar3 = *(undefined1 *)_Src;
    *(undefined1 *)((int)puVar3 + 1) = *(undefined1 *)((int)_Src + 1);
    return _Dst;
  case 3:
switchD_0047fa05_caseD_3:
    *(undefined1 *)puVar3 = *(undefined1 *)_Src;
    *(undefined1 *)((int)puVar3 + 1) = *(undefined1 *)((int)_Src + 1);
    *(undefined1 *)((int)puVar3 + 2) = *(undefined1 *)((int)_Src + 2);
    return _Dst;
  }
switchD_0047fa05_caseD_0:
  return _Dst;
}

// ===== 0x47fd0d  FUN_0047fd0d  (17 байт)
void __fastcall FUN_0047fd0d(undefined4 *param_1)

{
  param_1[1] = 0;
  param_1[2] = 0;
  *param_1 = &PTR_FUN_004e5cd8;
  return;
}

// ===== 0x47fd1e  FUN_0047fd1e  (61 байт)
/* Library Function - Single Match
    public: __thiscall exception::exception(char const * const &)
   
   Library: Visual Studio 2003 Release */

exception * __thiscall exception::exception(exception *this,char **param_1)

{
  size_t sVar1;
  uint *puVar2;
  
  *(undefined ***)this = &PTR_FUN_004e5cd8;
  sVar1 = _strlen(*param_1);
  puVar2 = _malloc(sVar1 + 1);
  *(uint **)(this + 4) = puVar2;
  if (puVar2 != (uint *)0x0) {
    FUN_004818c0(puVar2,(uint *)*param_1);
  }
  *(undefined4 *)(this + 8) = 1;
  return this;
}

// ===== 0x47fd5b  FUN_0047fd5b  (74 байт)
/* Library Function - Single Match
    public: __thiscall exception::exception(class exception const &)
   
   Library: Visual Studio 2003 Release */

exception * __thiscall exception::exception(exception *this,exception *param_1)

{
  int iVar1;
  size_t sVar2;
  uint *puVar3;
  
  *(undefined ***)this = &PTR_FUN_004e5cd8;
  iVar1 = *(int *)(param_1 + 8);
  *(int *)(this + 8) = iVar1;
  if (iVar1 == 0) {
    *(undefined4 *)(this + 4) = *(undefined4 *)(param_1 + 4);
  }
  else {
    sVar2 = _strlen(*(char **)(param_1 + 4));
    puVar3 = _malloc(sVar2 + 1);
    *(uint **)(this + 4) = puVar3;
    if (puVar3 != (uint *)0x0) {
      FUN_004818c0(puVar3,*(uint **)(param_1 + 4));
    }
  }
  return this;
}

// ===== 0x47fda5  FUN_0047fda5  (22 байт)
/* Library Function - Single Match
    public: virtual __thiscall exception::~exception(void)
   
   Libraries: Visual Studio 2003 Release, Visual Studio 2005 Release */

void __thiscall exception::~exception(exception *this)

{
  *(undefined ***)this = &PTR_FUN_004e5cd8;
  if (*(int *)(this + 8) != 0) {
    _free(*(void **)(this + 4));
  }
  return;
}

// ===== 0x47fdc8  FUN_0047fdc8  (28 байт)
exception * __thiscall FUN_0047fdc8(void *this,byte param_1)

{
  exception::~exception(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x47fde4  FUN_0047fde4  (88 байт)
int __cdecl FUN_0047fde4(char *param_1,byte *param_2)

{
  int iVar1;
  FILE local_24;
  
  local_24._cnt = 0x7fffffff;
  local_24._flag = 0x42;
  local_24._base = param_1;
  local_24._ptr = param_1;
  iVar1 = FUN_00481b5f(&local_24,param_2,(wchar_t *)&stack0x0000000c);
  if (param_1 != (char *)0x0) {
    local_24._cnt = local_24._cnt + -1;
    if (local_24._cnt < 0) {
      __flsbuf(0,&local_24);
    }
    else {
      *local_24._ptr = '\0';
    }
  }
  return iVar1;
}

// ===== 0x47fe3c  FUN_0047fe3c  (47 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    void __stdcall __ArrayUnwind(void *,unsigned int,int,void (__thiscall*)(void *))
   
   Library: Visual Studio 2003 Release */

void __ArrayUnwind(void *param_1,uint param_2,int param_3,_func_void_void_ptr *param_4)

{
  void *unaff_EDI;
  
  while( true ) {
    param_3 = param_3 + -1;
    if (param_3 < 0) break;
    (*param_4)(unaff_EDI);
  }
  return;
}

// ===== 0x47fe9a  FUN_0047fe9a  (72 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    void __stdcall `eh vector destructor iterator'(void *,unsigned int,int,void (__thiscall*)(void
   *))
   
   Library: Visual Studio 2003 Release */

void _eh_vector_destructor_iterator_
               (void *param_1,uint param_2,int param_3,_func_void_void_ptr *param_4)

{
  void *unaff_EDI;
  
  while( true ) {
    param_3 = param_3 + -1;
    if (param_3 < 0) break;
    (*param_4)(unaff_EDI);
  }
  FUN_0047fee2();
  return;
}

// ===== 0x47fee2  FUN_0047fee2  (24 байт)
void FUN_0047fee2(void)

{
  int unaff_EBP;
  
  if (*(int *)(unaff_EBP + -0x1c) == 0) {
    __ArrayUnwind(*(void **)(unaff_EBP + 8),*(uint *)(unaff_EBP + 0xc),*(int *)(unaff_EBP + 0x10),
                  *(_func_void_void_ptr **)(unaff_EBP + 0x14));
  }
  return;
}

// ===== 0x47fefa  FUN_0047fefa  (447 байт)
/* Library Function - Single Match
    _strtoxl
   
   Library: Visual Studio 2003 Release */

uint __cdecl strtoxl(byte *param_1,undefined4 *param_2,uint param_3,uint param_4)

{
  byte *pbVar1;
  _ptiddata p_Var2;
  pthreadlocinfo ptVar3;
  uint uVar4;
  int *piVar5;
  uint uVar6;
  int iVar7;
  byte bVar8;
  byte *pbVar9;
  uint local_8;
  
  p_Var2 = __getptd();
  ptVar3 = (pthreadlocinfo)p_Var2->_tfpecode;
  if (ptVar3 != (pthreadlocinfo)PTR_DAT_51311c) {
    ptVar3 = ___updatetlocinfo();
  }
  local_8 = 0;
  bVar8 = *param_1;
  pbVar1 = param_1;
  while( true ) {
    pbVar9 = pbVar1 + 1;
    if ((int)ptVar3->lc_category[1].refcount < 2) {
      uVar4 = *(byte *)((int)ptVar3->lc_category[3].refcount + (uint)bVar8 * 2) & 8;
    }
    else {
      uVar4 = FUN_004823db(param_1,(int)ptVar3,(uint)bVar8,8);
    }
    if (uVar4 == 0) break;
    bVar8 = *pbVar9;
    pbVar1 = pbVar9;
  }
  if (bVar8 == 0x2d) {
    param_4 = param_4 | 2;
LAB_0047ff61:
    bVar8 = *pbVar9;
    pbVar9 = pbVar1 + 2;
  }
  else if (bVar8 == 0x2b) goto LAB_0047ff61;
  if ((((int)param_3 < 0) || (param_3 == 1)) || (0x24 < (int)param_3)) {
    if (param_2 != (undefined4 *)0x0) {
      *param_2 = param_1;
    }
    return 0;
  }
  if (param_3 == 0) {
    if (bVar8 != 0x30) {
      param_3 = 10;
      goto LAB_0047ffc4;
    }
    if ((*pbVar9 != 0x78) && (*pbVar9 != 0x58)) {
      param_3 = 8;
      goto LAB_0047ffc4;
    }
    param_3 = 0x10;
  }
  if (((param_3 == 0x10) && (bVar8 == 0x30)) && ((*pbVar9 == 0x78 || (*pbVar9 == 0x58)))) {
    bVar8 = pbVar9[1];
    pbVar9 = pbVar9 + 2;
  }
LAB_0047ffc4:
  uVar4 = (uint)(0xffffffff / (ulonglong)param_3);
  do {
    if ((*(ushort *)(PTR_DAT_5130b8 + (uint)bVar8 * 2) & 4) == 0) {
      if ((*(ushort *)(PTR_DAT_5130b8 + (uint)bVar8 * 2) & 0x103) == 0) {
LAB_00480030:
        pbVar9 = pbVar9 + -1;
        if ((param_4 & 8) == 0) {
          if (param_2 != (undefined4 *)0x0) {
            pbVar9 = param_1;
          }
          local_8 = 0;
        }
        else if (((param_4 & 4) != 0) ||
                (((param_4 & 1) == 0 &&
                 ((((param_4 & 2) != 0 && (0x80000000 < local_8)) ||
                  (((param_4 & 2) == 0 && (0x7fffffff < local_8)))))))) {
          piVar5 = FUN_00482356();
          *piVar5 = 0x22;
          if ((param_4 & 1) == 0) {
            local_8 = ((param_4 & 2) != 0) + 0x7fffffff;
          }
          else {
            local_8 = 0xffffffff;
          }
        }
        if (param_2 != (undefined4 *)0x0) {
          *param_2 = pbVar9;
        }
        if ((param_4 & 2) == 0) {
          return local_8;
        }
        return -local_8;
      }
      if (((char)bVar8 < 'a') || ('z' < (char)bVar8)) {
        iVar7 = (int)(char)bVar8;
      }
      else {
        iVar7 = (char)bVar8 + -0x20;
      }
      uVar6 = iVar7 - 0x37;
    }
    else {
      uVar6 = (int)(char)bVar8 - 0x30;
    }
    if (param_3 <= uVar6) goto LAB_00480030;
    if ((local_8 < uVar4) ||
       ((local_8 == uVar4 && (uVar6 <= (uint)(0xffffffff % (ulonglong)param_3))))) {
      local_8 = local_8 * param_3 + uVar6;
      param_4 = param_4 | 8;
    }
    else {
      param_4 = param_4 | 0xc;
    }
    bVar8 = *pbVar9;
    pbVar9 = pbVar9 + 1;
  } while( true );
}

// ===== 0x4800b9  FUN_004800b9  (23 байт)
/* Library Function - Single Match
    _strtol
   
   Library: Visual Studio 2003 Release */

long __cdecl _strtol(char *_Str,char **_EndPtr,int _Radix)

{
  uint uVar1;
  
  uVar1 = strtoxl((byte *)_Str,_EndPtr,_Radix,0);
  return uVar1;
}

// ===== 0x4800d0  FUN_004800d0  (34 байт)
/* Library Function - Single Match
    __amsg_exit
   
   Library: Visual Studio 2003 Release */

void __cdecl __amsg_exit(int param_1)

{
  if (DAT_51ba8c == 1) {
    __FF_MSGBANNER();
  }
  FUN_00482717(param_1);
  (*(code *)PTR___exit_00512de0)(0xff);
  return;
}

// ===== 0x4800f5  FUN_004800f5  (36 байт)
/* Library Function - Single Match
    _fast_error_exit
   
   Library: Visual Studio 2003 Release */

void __cdecl fast_error_exit(DWORD param_1)

{
  if (DAT_51ba8c == 1) {
    __FF_MSGBANNER();
  }
  FUN_00482717(param_1);
  ___crtExitProcess(0xff);
  return;
}

// ===== 0x480119  FUN_00480119  (423 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

UINT entry(void)

{
  HMODULE pHVar1;
  int iVar2;
  byte *pbVar3;
  UINT UVar4;
  int *piVar5;
  int extraout_ECX;
  undefined4 uVar6;
  _OSVERSIONINFOA local_114;
  _STARTUPINFOA local_68;
  int local_24;
  uint local_20;
  undefined1 *local_1c;
  undefined4 uStack_c;
  undefined *local_8;
  
  local_8 = &DAT_4e5d18;
  uStack_c = 0x480125;
  builtin_memcpy(local_114.szCSDVersion + 0x7c,"1\x01H",4);
  local_1c = (undefined1 *)&local_114;
  local_114.dwOSVersionInfoSize = 0x94;
  GetVersionExA(&local_114);
  DAT_51baa0 = local_114.dwPlatformId;
  DAT_51baac = local_114.dwMajorVersion;
  _DAT_51bab0 = local_114.dwMinorVersion;
  _DAT_51baa4 = local_114.dwBuildNumber & 0x7fff;
  if (local_114.dwPlatformId != 2) {
    _DAT_51baa4 = _DAT_51baa4 | 0x8000;
  }
  _DAT_51baa8 = local_114.dwMajorVersion * 0x100 + local_114.dwMinorVersion;
  pHVar1 = GetModuleHandleA((LPCSTR)0x0);
  if (((short)pHVar1->unused == 0x5a4d) &&
     (piVar5 = (int *)((int)&pHVar1->unused + pHVar1[0xf].unused), *piVar5 == 0x4550)) {
    if ((short)piVar5[6] == 0x10b) {
      if (0xe < (uint)piVar5[0x1d]) {
        iVar2 = piVar5[0x3a];
        goto LAB_004801da;
      }
    }
    else if (((short)piVar5[6] == 0x20b) && (0xe < (uint)piVar5[0x21])) {
      iVar2 = piVar5[0x3e];
LAB_004801da:
      local_20 = (uint)(iVar2 != 0);
      goto LAB_004801e0;
    }
  }
  local_20 = 0;
LAB_004801e0:
  iVar2 = __heap_init();
  if (iVar2 == 0) {
    fast_error_exit(0x1c);
  }
  iVar2 = FUN_004826a8();
  if (iVar2 == 0) {
    fast_error_exit(0x10);
  }
  FUN_00483089();
  local_8 = (undefined *)0x0;
  iVar2 = FUN_00482e8b();
  if (iVar2 < 0) {
    __amsg_exit(0x1b);
  }
  DAT_51e9b0 = GetCommandLineA();
  DAT_51ba84 = ___crtGetEnvironmentStringsA();
  iVar2 = FUN_00482cc7(extraout_ECX);
  if (iVar2 < 0) {
    __amsg_exit(8);
  }
  iVar2 = __setenvp();
  if (iVar2 < 0) {
    __amsg_exit(9);
  }
  local_24 = FUN_0048148e();
  if (local_24 != 0) {
    __amsg_exit(local_24);
  }
  local_68.dwFlags = 0;
  GetStartupInfoA(&local_68);
  pbVar3 = FUN_00482a2b();
  uVar6 = 0;
  pHVar1 = GetModuleHandleA((LPCSTR)0x0);
  UVar4 = FUN_004132b0(pHVar1,uVar6,(int *)pbVar3);
  if (local_20 == 0) {
    FUN_004815c6(UVar4);
  }
  FUN_004815e8();
  return UVar4;
}

// ===== 0x4802eb  FUN_004802eb  (5 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */

void __cdecl _free(void *_Memory)

{
  uint *puVar1;
  
  if (_Memory != (void *)0x0) {
    if (DAT_51e884 == 3) {
      __lock(4);
      puVar1 = (uint *)___sbh_find_block((int)_Memory);
      if (puVar1 != (uint *)0x0) {
        ___sbh_free_block(puVar1,(int)_Memory);
      }
      FUN_00480db3();
      if (puVar1 != (uint *)0x0) {
        return;
      }
    }
    HeapFree(DAT_51e880,0,_Memory);
  }
  return;
}

// ===== 0x4802f0  FUN_004802f0  (43 байт)
/* Library Function - Single Match
    void __stdcall _JumpToContinuation(void *,struct EHRegistrationNode *)
   
   Library: Visual Studio 2003 Release */

void _JumpToContinuation(void *param_1,EHRegistrationNode *param_2)

{
                    /* WARNING: Could not recover jumptable at 0x00480319. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*param_1)();
  return;
}

// ===== 0x480320  FUN_00480320  (7 байт)
/* Library Function - Multiple Matches With Different Base Names
    void __stdcall _CallMemberFunction1(void *,void *,void *)
    void __stdcall _CallMemberFunction2(void *,void *,void *,int)
   
   Library: Visual Studio 2003 Release */

void FID_conflict__CallMemberFunction1(undefined4 param_1,undefined *UNRECOVERED_JUMPTABLE)

{
  LOCK();
  UNLOCK();
                    /* WARNING: Could not recover jumptable at 0x00480325. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)UNRECOVERED_JUMPTABLE)();
  return;
}

// ===== 0x480327  FUN_00480327  (82 байт)
/* Library Function - Single Match
    void __stdcall _UnwindNestedFrames(struct EHRegistrationNode *,struct EHExceptionRecord *)
   
   Library: Visual Studio 2003 Release */

void _UnwindNestedFrames(EHRegistrationNode *param_1,EHExceptionRecord *param_2)

{
  void *pvVar1;
  
  pvVar1 = ExceptionList;
  RtlUnwind(param_1,(PVOID)0x480350,(PEXCEPTION_RECORD)param_2,(PVOID)0x0);
  *(uint *)(param_2 + 4) = *(uint *)(param_2 + 4) & 0xfffffffd;
  *(void **)pvVar1 = ExceptionList;
  return;
}

// ===== 0x480379  FUN_00480379  (54 байт)
/* Library Function - Single Match
    ___CxxFrameHandler
   
   Library: Visual Studio 2003 Release */

undefined4 __cdecl
___CxxFrameHandler(EHExceptionRecord *param_1,int param_2,EHRegistrationNode *param_3,
                  _CONTEXT *param_4)

{
  _s_FuncInfo *in_EAX;
  undefined4 uVar1;
  
  uVar1 = ___InternalCxxFrameHandler
                    (param_1,param_2,param_3,param_4,in_EAX,(_s_FuncInfo *)0x0,(_s_HandlerType *)0x0
                     ,'\0');
  return uVar1;
}

// ===== 0x4803d3  FUN_004803d3  (110 байт)
undefined4 __cdecl
FUN_004803d3(EHExceptionRecord *param_1,EHRegistrationNode *param_2,EHRegistrationNode *param_3)

{
  undefined4 uVar1;
  
  if ((*(uint *)(param_1 + 4) & 0x66) != 0) {
    *(undefined4 *)(param_2 + 0x24) = 1;
    return 1;
  }
  ___InternalCxxFrameHandler
            (param_1,*(int *)(param_2 + 0xc),param_3,(_CONTEXT *)0x0,*(_s_FuncInfo **)(param_2 + 8),
             *(_s_FuncInfo **)(param_2 + 0x10),*(_s_HandlerType **)(param_2 + 0x14),'\x01');
  if (*(int *)(param_2 + 0x24) == 0) {
    _UnwindNestedFrames(param_2,param_1);
  }
                    /* WARNING: Could not recover jumptable at 0x0048043b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  uVar1 = (**(code **)(param_2 + 0x18))();
  return uVar1;
}

// ===== 0x480444  FUN_00480444  (122 байт)
/* Library Function - Single Match
    struct _s_TryBlockMapEntry const * __cdecl _GetRangeOfTrysToCheck(struct _s_FuncInfo const
   *,int,int,unsigned int *,unsigned int *)
   
   Library: Visual Studio 2003 Release */

_s_TryBlockMapEntry * __cdecl
_GetRangeOfTrysToCheck(_s_FuncInfo *param_1,int param_2,int param_3,uint *param_4,uint *param_5)

{
  uint uVar1;
  TryBlockMapEntry *pTVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  uVar1 = param_1->nTryBlocks;
  pTVar2 = param_1->pTryBlockMap;
  uVar5 = uVar1;
  uVar4 = uVar1;
  while (uVar3 = uVar5, -1 < param_2) {
    if (uVar1 == 0xffffffff) {
      _inconsistency();
    }
    uVar1 = uVar1 - 1;
    if (((pTVar2[uVar1].tryHigh < param_3) && (param_3 <= pTVar2[uVar1].catchHigh)) ||
       (uVar5 = uVar3, uVar1 == -1)) {
      param_2 = param_2 + -1;
      uVar5 = uVar1;
      uVar4 = uVar3;
    }
  }
  uVar1 = uVar1 + 1;
  *param_4 = uVar1;
  *param_5 = uVar4;
  if ((param_1->nTryBlocks < uVar4) || (uVar4 < uVar1)) {
    _inconsistency();
  }
  return pTVar2 + uVar1;
}

// ===== 0x4804be  FUN_004804be  (40 байт)
undefined4 * __cdecl FUN_004804be(undefined4 *param_1,undefined4 param_2)

{
  _ptiddata p_Var1;
  
  *param_1 = param_2;
  p_Var1 = __getptd();
  param_1[1] = p_Var1->_purecall;
  p_Var1 = __getptd();
  p_Var1->_purecall = param_1;
  return param_1;
}

// ===== 0x4804e6  FUN_004804e6  (33 байт)
undefined4 __cdecl FUN_004804e6(int param_1)

{
  _ptiddata p_Var1;
  int *piVar2;
  
  p_Var1 = __getptd();
  piVar2 = p_Var1->_purecall;
  while( true ) {
    if (piVar2 == (int *)0x0) {
      return 1;
    }
    if (*piVar2 == param_1) break;
    piVar2 = (int *)piVar2[1];
  }
  return 0;
}

// ===== 0x480507  FUN_00480507  (76 байт)
/* Library Function - Single Match
    void __cdecl _FindAndUnlinkFrame(struct FrameInfo *)
   
   Library: Visual Studio 2003 Release */

void __cdecl _FindAndUnlinkFrame(FrameInfo *param_1)

{
  FrameInfo *pFVar1;
  _ptiddata p_Var2;
  FrameInfo *pFVar3;
  
  p_Var2 = __getptd();
  if (param_1 == p_Var2->_purecall) {
    p_Var2 = __getptd();
    p_Var2->_purecall = *(void **)(param_1 + 4);
    return;
  }
  p_Var2 = __getptd();
  pFVar1 = p_Var2->_purecall;
  do {
    pFVar3 = pFVar1;
    if (*(int *)(pFVar3 + 4) == 0) {
      _inconsistency();
      return;
    }
    pFVar1 = *(FrameInfo **)(pFVar3 + 4);
  } while (param_1 != *(FrameInfo **)(pFVar3 + 4));
  *(undefined4 *)(pFVar3 + 4) = *(undefined4 *)(param_1 + 4);
  return;
}

// ===== 0x480553  FUN_00480553  (81 байт)
undefined4 __cdecl
FUN_00480553(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5)

{
  undefined4 uVar1;
  void *local_18;
  undefined1 *local_14;
  undefined4 local_10;
  undefined4 local_c;
  int local_8;
  
  local_10 = param_2;
  local_8 = param_4 + 1;
  local_14 = &LAB_004803af;
  local_18 = ExceptionList;
  uVar1 = __CallSettingFrame_12(param_3,param_1,param_5);
  return uVar1;
}

// ===== 0x4805a4  FUN_004805a4  (175 байт)
undefined4 __cdecl
FUN_004805a4(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
            undefined4 param_5,undefined4 param_6,undefined4 param_7)

{
  _ptiddata p_Var1;
  undefined4 uVar2;
  undefined4 **ppuVar3;
  undefined4 *local_34;
  undefined4 local_30;
  undefined4 *local_2c;
  code *local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined1 *local_10;
  undefined1 *local_c;
  int local_8;
  
  local_10 = &stack0xffffffc4;
  local_28 = FUN_004803d3;
  local_24 = param_5;
  local_20 = param_2;
  local_1c = param_6;
  local_18 = param_7;
  local_8 = 0;
  local_14 = 0x480627;
  local_2c = ExceptionList;
  local_34 = param_1;
  local_30 = param_3;
  ppuVar3 = &local_34;
  uVar2 = *param_1;
  p_Var1 = __getptd();
  (*(code *)p_Var1->_NLG_dwCode)(uVar2,ppuVar3);
  if (local_8 != 0) {
    *local_2c = *(undefined4 *)ExceptionList;
  }
  return 0;
}

// ===== 0x480654  FUN_00480654  (32 байт)
/* Library Function - Single Match
    __global_unwind2
   
   Library: Visual Studio */

void __cdecl __global_unwind2(PVOID param_1)

{
  RtlUnwind(param_1,(PVOID)0x48066c,(PEXCEPTION_RECORD)0x0,(PVOID)0x0);
  return;
}

// ===== 0x480696  FUN_00480696  (104 байт)
/* Library Function - Single Match
    __local_unwind2
   
   Libraries: Visual Studio 1998 Debug, Visual Studio 1998 Release, Visual Studio 2003 Debug, Visual
   Studio 2003 Release */

void __cdecl __local_unwind2(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  void *pvStack_1c;
  undefined1 *puStack_18;
  undefined4 local_14;
  int iStack_10;
  
  iStack_10 = param_1;
  puStack_18 = &LAB_00480674;
  pvStack_1c = ExceptionList;
  while( true ) {
    iVar1 = *(int *)(param_1 + 8);
    iVar2 = *(int *)(param_1 + 0xc);
    if ((iVar2 == -1) || (iVar2 == param_2)) break;
    local_14 = *(undefined4 *)(iVar1 + iVar2 * 0xc);
    *(undefined4 *)(param_1 + 0xc) = local_14;
    if (*(int *)(iVar1 + 4 + iVar2 * 0xc) == 0) {
      FUN_0048072a();
      (**(code **)(iVar1 + 8 + iVar2 * 0xc))();
    }
  }
  return;
}

// ===== 0x4806fe  FUN_004806fe  (35 байт)
/* Library Function - Single Match
    __abnormal_termination
   
   Library: Visual Studio */

int __cdecl __abnormal_termination(void)

{
  int iVar1;
  
  iVar1 = 0;
  if ((*(undefined1 **)((int)ExceptionList + 4) == &LAB_00480674) &&
     (*(int *)((int)ExceptionList + 8) == *(int *)(*(int *)((int)ExceptionList + 0xc) + 0xc))) {
    iVar1 = 1;
  }
  return iVar1;
}

// ===== 0x480721  FUN_00480721  (9 байт)
/* Library Function - Single Match
    __NLG_Notify1
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2017 Release, Visual Studio 2019 Debug, Visual
   Studio 2019 Release */

void __fastcall __NLG_Notify1(undefined4 param_1)

{
  undefined4 in_EAX;
  undefined4 unaff_EBP;
  
  DAT_512df0 = param_1;
  DAT_512dec = in_EAX;
  DAT_512df4 = unaff_EBP;
  return;
}

// ===== 0x48072a  FUN_0048072a  (24 байт)
void FUN_0048072a(void)

{
  undefined4 in_EAX;
  int unaff_EBP;
  
  DAT_512df0 = *(undefined4 *)(unaff_EBP + 8);
  DAT_512dec = in_EAX;
  DAT_512df4 = unaff_EBP;
  return;
}

// ===== 0x480742  FUN_00480742  (58 байт)
/* Library Function - Single Match
    __CxxThrowException@8
   
   Library: Visual Studio 2003 Release */

void __CxxThrowException_8(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  DWORD *pDVar2;
  DWORD *pDVar3;
  DWORD local_24 [4];
  DWORD local_14;
  ULONG_PTR local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  pDVar2 = &DAT_4e5d24;
  pDVar3 = local_24;
  for (iVar1 = 8; iVar1 != 0; iVar1 = iVar1 + -1) {
    *pDVar3 = *pDVar2;
    pDVar2 = pDVar2 + 1;
    pDVar3 = pDVar3 + 1;
  }
  local_c = param_1;
  local_8 = param_2;
  RaiseException(local_24[0],local_24[1],local_14,&local_10);
  return;
}

// ===== 0x480841  FUN_00480841  (27 байт)
void FUN_00480841(int param_1)

{
  __local_unwind2(*(int *)(param_1 + 0x18),*(int *)(param_1 + 0x1c));
  return;
}

// ===== 0x48085c  FUN_0048085c  (41 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* Library Function - Single Match
    _report_failure
   
   Library: Visual Studio 2003 Release */

void __cdecl report_failure(void)

{
  FUN_00483b38(1);
                    /* WARNING: Subroutine does not return */
  ExitProcess(3);
}

// ===== 0x48088d  FUN_0048088d  (14 байт)
/* WARNING: This is an inlined function */

void __fastcall __security_check_cookie(uintptr_t _StackCookie)

{
  if (_StackCookie == DAT_512dfc) {
    return;
  }
  report_failure();
  return;
}

// ===== 0x48089b  FUN_0048089b  (95 байт)
/* Library Function - Single Match
    _strcoll
   
   Library: Visual Studio 2003 Release */

int __cdecl _strcoll(char *_Str1,char *_Str2)

{
  char *pcVar1;
  _ptiddata p_Var2;
  pthreadlocinfo ptVar3;
  int iVar4;
  int *piVar5;
  
  p_Var2 = __getptd();
  ptVar3 = (pthreadlocinfo)p_Var2->_tfpecode;
  if (ptVar3 != (pthreadlocinfo)PTR_DAT_51311c) {
    ptVar3 = ___updatetlocinfo();
  }
  pcVar1 = ptVar3->lc_category[0].locale;
  if ((pcVar1 == (char *)0x0) && (DAT_51bd64 == 0)) {
    iVar4 = _strcmp(_Str1,_Str2);
    return iVar4;
  }
  iVar4 = FUN_00483c9e((LCID)pcVar1,0x1000,(byte *)_Str1,(char *)0xffffffff,(byte *)_Str2,
                       (char *)0xffffffff,ptVar3->lc_collate_cp);
  if (iVar4 == 0) {
    piVar5 = FUN_00482356();
    *piVar5 = 0x16;
    return 0x7fffffff;
  }
  return iVar4 + -2;
}

// ===== 0x480900  FUN_00480900  (292 байт)
/* Library Function - Single Match
    _strncpy
   
   Library: Visual Studio */

char * __cdecl _strncpy(char *_Dest,char *_Source,size_t _Count)

{
  uint uVar1;
  uint uVar2;
  char cVar3;
  uint uVar4;
  uint *puVar5;
  
  if (_Count == 0) {
    return _Dest;
  }
  puVar5 = (uint *)_Dest;
  if (((uint)_Source & 3) != 0) {
    while( true ) {
      uVar4 = *(uint *)_Source;
      _Source = (char *)((int)_Source + 1);
      *(char *)puVar5 = (char)uVar4;
      puVar5 = (uint *)((int)puVar5 + 1);
      _Count = _Count - 1;
      if (_Count == 0) {
        return _Dest;
      }
      if ((char)uVar4 == '\0') break;
      if (((uint)_Source & 3) == 0) {
        uVar4 = _Count >> 2;
        goto joined_r0x0048094c;
      }
    }
    do {
      if (((uint)puVar5 & 3) == 0) {
        uVar4 = _Count >> 2;
        cVar3 = '\0';
        if (uVar4 == 0) goto LAB_00480993;
        goto LAB_00480a09;
      }
      *(char *)puVar5 = '\0';
      puVar5 = (uint *)((int)puVar5 + 1);
      _Count = _Count - 1;
    } while (_Count != 0);
    return _Dest;
  }
  uVar4 = _Count >> 2;
  if (uVar4 != 0) {
    do {
      uVar1 = *(uint *)_Source;
      uVar2 = *(uint *)_Source;
      _Source = (char *)((int)_Source + 4);
      if (((uVar1 ^ 0xffffffff ^ uVar1 + 0x7efefeff) & 0x81010100) != 0) {
        if ((char)uVar2 == '\0') {
          *puVar5 = 0;
joined_r0x00480a05:
          while( true ) {
            uVar4 = uVar4 - 1;
            puVar5 = puVar5 + 1;
            if (uVar4 == 0) break;
LAB_00480a09:
            *puVar5 = 0;
          }
          cVar3 = '\0';
          _Count = _Count & 3;
          if (_Count != 0) goto LAB_00480993;
          return _Dest;
        }
        if ((char)(uVar2 >> 8) == '\0') {
          *puVar5 = uVar2 & 0xff;
          goto joined_r0x00480a05;
        }
        if ((uVar2 & 0xff0000) == 0) {
          *puVar5 = uVar2 & 0xffff;
          goto joined_r0x00480a05;
        }
        if ((uVar2 & 0xff000000) == 0) {
          *puVar5 = uVar2;
          goto joined_r0x00480a05;
        }
      }
      *puVar5 = uVar2;
      puVar5 = puVar5 + 1;
      uVar4 = uVar4 - 1;
joined_r0x0048094c:
    } while (uVar4 != 0);
    _Count = _Count & 3;
    if (_Count == 0) {
      return _Dest;
    }
  }
  do {
    cVar3 = (char)*(uint *)_Source;
    _Source = (char *)((int)_Source + 1);
    *(char *)puVar5 = cVar3;
    puVar5 = (uint *)((int)puVar5 + 1);
    if (cVar3 == '\0') {
      while (_Count = _Count - 1, _Count != 0) {
LAB_00480993:
        *(char *)puVar5 = cVar3;
        puVar5 = (uint *)((int)puVar5 + 1);
      }
      return _Dest;
    }
    _Count = _Count - 1;
  } while (_Count != 0);
  return _Dest;
}

// ===== 0x480a30  FUN_00480a30  (139 байт)
uint * __cdecl FUN_00480a30(uint *param_1,char *param_2)

{
  char *pcVar1;
  char *pcVar2;
  char cVar3;
  uint *puVar4;
  uint *puVar5;
  char *pcVar6;
  
  if (*param_2 == '\0') {
    return param_1;
  }
  if (param_2[1] == '\0') {
    puVar5 = FUN_00484046(param_1);
    return puVar5;
  }
  do {
    cVar3 = (char)*param_1;
    do {
      while (puVar5 = param_1, param_1 = (uint *)((int)puVar5 + 1), cVar3 != *param_2) {
        if (cVar3 == '\0') {
          return (uint *)0x0;
        }
        cVar3 = *(char *)param_1;
      }
      cVar3 = *(char *)param_1;
      pcVar6 = param_2;
      puVar4 = puVar5;
    } while (cVar3 != param_2[1]);
    do {
      if (pcVar6[2] == '\0') {
        return puVar5;
      }
      if (*(char *)((int)puVar4 + 2) != pcVar6[2]) break;
      pcVar1 = pcVar6 + 3;
      if (*pcVar1 == '\0') {
        return puVar5;
      }
      pcVar2 = (char *)((int)puVar4 + 3);
      pcVar6 = pcVar6 + 2;
      puVar4 = (uint *)((int)puVar4 + 2);
    } while (*pcVar1 == *pcVar2);
  } while( true );
}

// ===== 0x480ab6  FUN_00480ab6  (253 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Unable to track spacebase fully for stack */
/* Library Function - Single Match
    __strupr
   
   Library: Visual Studio 2003 Release */

char * __cdecl __strupr(char *_String)

{
  char cVar1;
  _locale_t _Plocinfo;
  int iVar2;
  bool bVar3;
  _ptiddata p_Var4;
  pthreadlocinfo ptVar5;
  int iVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  char *pcVar9;
  BOOL unaff_EDI;
  undefined4 uStackY_5c;
  
  bVar3 = false;
  p_Var4 = __getptd();
  ptVar5 = (pthreadlocinfo)p_Var4->_tfpecode;
  if (ptVar5 != (pthreadlocinfo)PTR_DAT_51311c) {
    ptVar5 = ___updatetlocinfo();
  }
  _Plocinfo = (_locale_t)ptVar5->lc_category[0].wlocale;
  if (_Plocinfo == (_locale_t)0x0) {
    cVar1 = *_String;
    pcVar9 = _String;
    while (cVar1 != '\0') {
      cVar1 = *pcVar9;
      if (('`' < cVar1) && (cVar1 < '{')) {
        *pcVar9 = cVar1 + -0x20;
      }
      pcVar9 = pcVar9 + 1;
      cVar1 = *pcVar9;
    }
    return _String;
  }
  uStackY_5c = 0x480b2a;
  iVar6 = ___crtLCMapStringA(_Plocinfo,(LPCWSTR)0x200,(DWORD)_String,(LPCSTR)0xffffffff,0,(LPSTR)0x0
                             ,ptVar5->lc_codepage,1,unaff_EDI);
  if (iVar6 == 0) {
    return _String;
  }
  puVar7 = (undefined1 *)(iVar6 + 3U & 0xfffffffc);
  iVar2 = -(int)puVar7;
  puVar8 = &stack0xffffffc8 + iVar2;
  if (&stack0xffffffc8 == puVar7) {
    *(int *)(&stack0xffffffc4 + iVar2) = iVar6;
    *(undefined4 *)(&stack0xffffffc0 + iVar2) = 0x480b77;
    puVar8 = _malloc(*(size_t *)(&stack0xffffffc4 + iVar2));
    bVar3 = true;
    if (puVar8 == (void *)0x0) goto LAB_00480bb2;
  }
  *(undefined4 *)(&stack0xffffffc4 + iVar2) = 1;
  *(uint *)(&stack0xffffffc0 + iVar2) = ptVar5->lc_codepage;
  *(int *)(&stack0xffffffbc + iVar2) = iVar6;
  *(undefined1 **)(&stack0xffffffb8 + iVar2) = puVar8;
  *(undefined4 *)(&stack0xffffffb4 + iVar2) = 0xffffffff;
  *(char **)(&stack0xffffffb0 + iVar2) = _String;
  *(undefined4 *)(&stack0xffffffac + iVar2) = 0x200;
  *(wchar_t **)(&stack0xffffffa8 + iVar2) = ptVar5->lc_category[0].wlocale;
  *(undefined4 *)((int)&uStackY_5c + iVar2) = 0x480ba0;
  iVar6 = ___crtLCMapStringA(*(_locale_t *)(&stack0xffffffa8 + iVar2),
                             *(LPCWSTR *)(&stack0xffffffac + iVar2),
                             *(DWORD *)(&stack0xffffffb0 + iVar2),
                             *(LPCSTR *)(&stack0xffffffb4 + iVar2),
                             *(int *)(&stack0xffffffb8 + iVar2),*(LPSTR *)(&stack0xffffffbc + iVar2)
                             ,*(int *)(&stack0xffffffc0 + iVar2),*(int *)(&stack0xffffffc4 + iVar2),
                             *(BOOL *)(&stack0xffffffc8 + iVar2));
  if (iVar6 != 0) {
    *(undefined1 **)(&stack0xffffffc4 + iVar2) = puVar8;
    *(char **)(&stack0xffffffc0 + iVar2) = _String;
    *(undefined4 *)(&stack0xffffffbc + iVar2) = 0x480bb0;
    FUN_004818c0(*(uint **)(&stack0xffffffc0 + iVar2),*(uint **)(&stack0xffffffc4 + iVar2));
  }
LAB_00480bb2:
  if (bVar3) {
    *(undefined1 **)(&stack0xffffffc4 + iVar2) = puVar8;
    *(undefined4 *)(&stack0xffffffc0 + iVar2) = 0x480bbd;
    _free(*(void **)(&stack0xffffffc4 + iVar2));
  }
  return _String;
}

// ===== 0x480bca  FUN_00480bca  (22 байт)
int __cdecl FUN_00480bca(short *param_1)

{
  short sVar1;
  short *psVar2;
  
  psVar2 = param_1;
  do {
    sVar1 = *psVar2;
    psVar2 = psVar2 + 1;
  } while (sVar1 != 0);
  return ((int)psVar2 - (int)param_1 >> 1) + -1;
}

// ===== 0x480be1  FUN_00480be1  (56 байт)
void FUN_00480be1(void)

{
  PTR_FUN_005133c0 = __cfltcvt;
  PTR_FUN_005133c4 = &LAB_004845c7;
  PTR_FUN_005133c8 = __fassign;
  PTR_FUN_005133cc = __forcdecpt;
  PTR_FUN_005133d0 = &LAB_00484612;
  PTR_FUN_005133d4 = __cfltcvt;
  return;
}

// ===== 0x480c19  FUN_00480c19  (23 байт)
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00480c19(void)

{
  FUN_00480be1();
  _DAT_51ba94 = __ms_p5_mp_test_fdiv();
  FUN_0048499e();
  return;
}

// ===== 0x480c30  FUN_00480c30  (117 байт)
ulonglong FUN_00480c30(void)

{
  ulonglong uVar1;
  uint uVar2;
  float fVar3;
  float10 in_ST0;
  undefined4 local_20;
  undefined4 uStack_1c;
  
  uVar1 = (ulonglong)ROUND(in_ST0);
  local_20 = (uint)uVar1;
  uStack_1c = (float)(uVar1 >> 0x20);
  fVar3 = (float)in_ST0;
  if ((local_20 != 0) || (fVar3 = uStack_1c, (uVar1 & 0x7fffffff00000000) != 0)) {
    if ((int)fVar3 < 0) {
      uVar1 = uVar1 + (0x80000000 < (uint)-(float)(in_ST0 - (float10)(longlong)uVar1));
    }
    else {
      uVar2 = (uint)(0x80000000 < (uint)(float)(in_ST0 - (float10)(longlong)uVar1));
      uVar1 = CONCAT44((int)uStack_1c - (uint)(local_20 < uVar2),local_20 - uVar2);
    }
  }
  return uVar1;
}

// ===== 0x480ca5  FUN_00480ca5  (175 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    _calloc
   
   Library: Visual Studio 2003 Release */

void * __cdecl _calloc(size_t _Count,size_t _Size)

{
  int iVar1;
  uint *_Size_00;
  uint *dwBytes;
  int *_Dst;
  
  _Size_00 = (uint *)(_Count * _Size);
  dwBytes = _Size_00;
  if (_Size_00 == (uint *)0x0) {
    dwBytes = (uint *)0x1;
  }
  do {
    _Dst = (int *)0x0;
    if (dwBytes < (uint *)0xffffffe1) {
      if ((DAT_51e884 == 3) &&
         (dwBytes = (uint *)((int)dwBytes + 0xfU & 0xfffffff0), _Size_00 <= DAT_51e870)) {
        __lock(4);
        _Dst = ___sbh_alloc_block(_Size_00);
        FUN_00480d4f();
        if (_Dst != (int *)0x0) {
          _memset(_Dst,0,(size_t)_Size_00);
          goto LAB_00480d1a;
        }
      }
      else {
LAB_00480d1a:
        if (_Dst != (int *)0x0) {
          return _Dst;
        }
      }
      _Dst = HeapAlloc(DAT_51e880,8,(SIZE_T)dwBytes);
    }
    if (_Dst != (int *)0x0) {
      return _Dst;
    }
    if (DAT_51bd84 == 0) {
      return (void *)0x0;
    }
    iVar1 = __callnewh((size_t)dwBytes);
    if (iVar1 == 0) {
      return (void *)0x0;
    }
  } while( true );
}

// ===== 0x480d4f  FUN_00480d4f  (9 байт)
void FUN_00480d4f(void)

{
  FUN_00481766(4);
  return;
}

// ===== 0x480d60  FUN_00480d60  (104 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    _free
   
   Library: Visual Studio 2003 Release */

void __cdecl _free(void *_Memory)

{
  uint *puVar1;
  
  if (_Memory != (void *)0x0) {
    if (DAT_51e884 == 3) {
      __lock(4);
      puVar1 = (uint *)___sbh_find_block((int)_Memory);
      if (puVar1 != (uint *)0x0) {
        ___sbh_free_block(puVar1,(int)_Memory);
      }
      FUN_00480db3();
      if (puVar1 != (uint *)0x0) {
        return;
      }
    }
    HeapFree(DAT_51e880,0,_Memory);
  }
  return;
}

// ===== 0x480db3  FUN_00480db3  (9 байт)
void FUN_00480db3(void)

{
  FUN_00481766(4);
  return;
}

// ===== 0x480dd1  FUN_00480dd1  (111 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    __heap_alloc
   
   Library: Visual Studio 2003 Release */

void * __cdecl __heap_alloc(size_t _Size)

{
  int *piVar1;
  LPVOID pvVar2;
  
  if ((DAT_51e884 == 3) && (_Size <= DAT_51e870)) {
    __lock(4);
    piVar1 = ___sbh_alloc_block((uint *)_Size);
    FUN_00480e43();
    if (piVar1 != (int *)0x0) {
      return piVar1;
    }
  }
  if (_Size == 0) {
    _Size = 1;
  }
  if (DAT_51e884 != 1) {
    _Size = _Size + 0xf & 0xfffffff0;
  }
  pvVar2 = HeapAlloc(DAT_51e880,0,_Size);
  return pvVar2;
}

// ===== 0x480e43  FUN_00480e43  (9 байт)
void FUN_00480e43(void)

{
  FUN_00481766(4);
  return;
}

// ===== 0x480e4c  FUN_00480e4c  (44 байт)
/* Library Function - Single Match
    __nh_malloc
   
   Library: Visual Studio 2003 Release */

void * __cdecl __nh_malloc(size_t _Size,int _NhFlag)

{
  void *pvVar1;
  int iVar2;
  
  if (_Size < 0xffffffe1) {
    do {
      pvVar1 = __heap_alloc(_Size);
      if (pvVar1 != (void *)0x0) {
        return pvVar1;
      }
      if (_NhFlag == 0) {
        return (void *)0x0;
      }
      iVar2 = __callnewh(_Size);
    } while (iVar2 != 0);
  }
  return (void *)0x0;
}

// ===== 0x480e78  FUN_00480e78  (18 байт)
/* Library Function - Single Match
    _malloc
   
   Library: Visual Studio 2003 Release */

void * __cdecl _malloc(size_t _Size)

{
  void *pvVar1;
  
  pvVar1 = __nh_malloc(_Size,DAT_51bd84);
  return pvVar1;
}

// ===== 0x480e8a  FUN_00480e8a  (27 байт)
/* Library Function - Single Match
    __callnewh
   
   Library: Visual Studio 2003 Release */

int __cdecl __callnewh(size_t _Size)

{
  int iVar1;
  
  if (DAT_51ba98 != (code *)0x0) {
    iVar1 = (*DAT_51ba98)(_Size);
    if (iVar1 != 0) {
      return 1;
    }
  }
  return 0;
}

// ===== 0x480eb0  FUN_00480eb0  (139 байт)
/* Library Function - Single Match
    _strlen
   
   Library: Visual Studio */

size_t __cdecl _strlen(char *_Str)

{
  uint uVar1;
  uint *puVar2;
  uint *puVar3;
  
  puVar2 = (uint *)_Str;
  do {
    if (((uint)puVar2 & 3) == 0) goto LAB_00480ee0;
    uVar1 = *puVar2;
    puVar2 = (uint *)((int)puVar2 + 1);
  } while ((char)uVar1 != '\0');
LAB_00480f13:
  return (size_t)((int)puVar2 + (-1 - (int)_Str));
LAB_00480ee0:
  do {
    do {
      puVar3 = puVar2;
      puVar2 = puVar3 + 1;
    } while (((*puVar3 ^ 0xffffffff ^ *puVar3 + 0x7efefeff) & 0x81010100) == 0);
    uVar1 = *puVar3;
    if ((char)uVar1 == '\0') {
      return (int)puVar3 - (int)_Str;
    }
    if ((char)(uVar1 >> 8) == '\0') {
      return (size_t)((int)puVar3 + (1 - (int)_Str));
    }
    if ((uVar1 & 0xff0000) == 0) {
      return (size_t)((int)puVar3 + (2 - (int)_Str));
    }
  } while ((uVar1 & 0xff000000) != 0);
  goto LAB_00480f13;
}

// ===== 0x480f40  FUN_00480f40  (672 байт)
/* Library Function - Single Match
    _memcpy
   
   Libraries: Visual Studio 2003 Debug, Visual Studio 2003 Release */

void * __cdecl _memcpy(void *_Dst,void *_Src,size_t _Size)

{
  uint uVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  if ((_Src < _Dst) && (_Dst < (void *)(_Size + (int)_Src))) {
    puVar3 = (undefined4 *)((_Size - 4) + (int)_Src);
    puVar4 = (undefined4 *)((_Size - 4) + (int)_Dst);
    if (((uint)puVar4 & 3) == 0) {
      uVar1 = _Size >> 2;
      uVar2 = _Size & 3;
      if (7 < uVar1) {
        for (; uVar1 != 0; uVar1 = uVar1 - 1) {
          *puVar4 = *puVar3;
          puVar3 = puVar3 + -1;
          puVar4 = puVar4 + -1;
        }
        switch(uVar2) {
        case 0:
          return _Dst;
        case 2:
          goto switchD_004810fb_caseD_2;
        case 3:
          goto switchD_004810fb_caseD_3;
        }
        goto switchD_004810fb_caseD_1;
      }
    }
    else {
      switch(_Size) {
      case 0:
        goto switchD_004810fb_caseD_0;
      case 1:
        goto switchD_004810fb_caseD_1;
      case 2:
        goto switchD_004810fb_caseD_2;
      case 3:
        goto switchD_004810fb_caseD_3;
      default:
        uVar1 = _Size - ((uint)puVar4 & 3);
        switch((uint)puVar4 & 3) {
        case 1:
          uVar2 = uVar1 & 3;
          *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
          puVar3 = (undefined4 *)((int)puVar3 + -1);
          uVar1 = uVar1 >> 2;
          puVar4 = (undefined4 *)((int)puVar4 - 1);
          if (7 < uVar1) {
            for (; uVar1 != 0; uVar1 = uVar1 - 1) {
              *puVar4 = *puVar3;
              puVar3 = puVar3 + -1;
              puVar4 = puVar4 + -1;
            }
            switch(uVar2) {
            case 0:
              return _Dst;
            case 2:
              goto switchD_004810fb_caseD_2;
            case 3:
              goto switchD_004810fb_caseD_3;
            }
            goto switchD_004810fb_caseD_1;
          }
          break;
        case 2:
          uVar2 = uVar1 & 3;
          *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
          uVar1 = uVar1 >> 2;
          *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
          puVar3 = (undefined4 *)((int)puVar3 + -2);
          puVar4 = (undefined4 *)((int)puVar4 - 2);
          if (7 < uVar1) {
            for (; uVar1 != 0; uVar1 = uVar1 - 1) {
              *puVar4 = *puVar3;
              puVar3 = puVar3 + -1;
              puVar4 = puVar4 + -1;
            }
            switch(uVar2) {
            case 0:
              return _Dst;
            case 2:
              goto switchD_004810fb_caseD_2;
            case 3:
              goto switchD_004810fb_caseD_3;
            }
            goto switchD_004810fb_caseD_1;
          }
          break;
        case 3:
          uVar2 = uVar1 & 3;
          *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
          *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
          uVar1 = uVar1 >> 2;
          *(undefined1 *)((int)puVar4 + 1) = *(undefined1 *)((int)puVar3 + 1);
          puVar3 = (undefined4 *)((int)puVar3 + -3);
          puVar4 = (undefined4 *)((int)puVar4 - 3);
          if (7 < uVar1) {
            for (; uVar1 != 0; uVar1 = uVar1 - 1) {
              *puVar4 = *puVar3;
              puVar3 = puVar3 + -1;
              puVar4 = puVar4 + -1;
            }
            switch(uVar2) {
            case 0:
              return _Dst;
            case 2:
              goto switchD_004810fb_caseD_2;
            case 3:
              goto switchD_004810fb_caseD_3;
            }
            goto switchD_004810fb_caseD_1;
          }
        }
      }
    }
    switch(uVar1) {
    case 7:
      puVar4[7 - uVar1] = puVar3[7 - uVar1];
    case 6:
      puVar4[6 - uVar1] = puVar3[6 - uVar1];
    case 5:
      puVar4[5 - uVar1] = puVar3[5 - uVar1];
    case 4:
      puVar4[4 - uVar1] = puVar3[4 - uVar1];
    case 3:
      puVar4[3 - uVar1] = puVar3[3 - uVar1];
    case 2:
      puVar4[2 - uVar1] = puVar3[2 - uVar1];
    case 1:
      puVar4[1 - uVar1] = puVar3[1 - uVar1];
      puVar3 = puVar3 + -uVar1;
      puVar4 = puVar4 + -uVar1;
    }
    switch(uVar2) {
    case 1:
switchD_004810fb_caseD_1:
      *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
      return _Dst;
    case 2:
switchD_004810fb_caseD_2:
      *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
      *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
      return _Dst;
    case 3:
switchD_004810fb_caseD_3:
      *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
      *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
      *(undefined1 *)((int)puVar4 + 1) = *(undefined1 *)((int)puVar3 + 1);
      return _Dst;
    }
switchD_004810fb_caseD_0:
    return _Dst;
  }
  puVar3 = _Dst;
  if (((uint)_Dst & 3) == 0) {
    uVar1 = _Size >> 2;
    uVar2 = _Size & 3;
    if (7 < uVar1) {
      for (; uVar1 != 0; uVar1 = uVar1 - 1) {
        *puVar3 = *(undefined4 *)_Src;
        _Src = (undefined4 *)((int)_Src + 4);
        puVar3 = puVar3 + 1;
      }
      switch(uVar2) {
      case 0:
        return _Dst;
      case 2:
        goto switchD_00480f75_caseD_2;
      case 3:
        goto switchD_00480f75_caseD_3;
      }
      goto switchD_00480f75_caseD_1;
    }
  }
  else {
    switch(_Size) {
    case 0:
      goto switchD_00480f75_caseD_0;
    case 1:
      goto switchD_00480f75_caseD_1;
    case 2:
      goto switchD_00480f75_caseD_2;
    case 3:
      goto switchD_00480f75_caseD_3;
    default:
      uVar1 = (_Size - 4) + ((uint)_Dst & 3);
      switch((uint)_Dst & 3) {
      case 1:
        uVar2 = uVar1 & 3;
        *(undefined1 *)_Dst = *(undefined1 *)_Src;
        *(undefined1 *)((int)_Dst + 1) = *(undefined1 *)((int)_Src + 1);
        uVar1 = uVar1 >> 2;
        *(undefined1 *)((int)_Dst + 2) = *(undefined1 *)((int)_Src + 2);
        _Src = (void *)((int)_Src + 3);
        puVar3 = (undefined4 *)((int)_Dst + 3);
        if (7 < uVar1) {
          for (; uVar1 != 0; uVar1 = uVar1 - 1) {
            *puVar3 = *(undefined4 *)_Src;
            _Src = (undefined4 *)((int)_Src + 4);
            puVar3 = puVar3 + 1;
          }
          switch(uVar2) {
          case 0:
            return _Dst;
          case 2:
            goto switchD_00480f75_caseD_2;
          case 3:
            goto switchD_00480f75_caseD_3;
          }
          goto switchD_00480f75_caseD_1;
        }
        break;
      case 2:
        uVar2 = uVar1 & 3;
        *(undefined1 *)_Dst = *(undefined1 *)_Src;
        uVar1 = uVar1 >> 2;
        *(undefined1 *)((int)_Dst + 1) = *(undefined1 *)((int)_Src + 1);
        _Src = (void *)((int)_Src + 2);
        puVar3 = (undefined4 *)((int)_Dst + 2);
        if (7 < uVar1) {
          for (; uVar1 != 0; uVar1 = uVar1 - 1) {
            *puVar3 = *(undefined4 *)_Src;
            _Src = (undefined4 *)((int)_Src + 4);
            puVar3 = puVar3 + 1;
          }
          switch(uVar2) {
          case 0:
            return _Dst;
          case 2:
            goto switchD_00480f75_caseD_2;
          case 3:
            goto switchD_00480f75_caseD_3;
          }
          goto switchD_00480f75_caseD_1;
        }
        break;
      case 3:
        uVar2 = uVar1 & 3;
        *(undefined1 *)_Dst = *(undefined1 *)_Src;
        _Src = (void *)((int)_Src + 1);
        uVar1 = uVar1 >> 2;
        puVar3 = (undefined4 *)((int)_Dst + 1);
        if (7 < uVar1) {
          for (; uVar1 != 0; uVar1 = uVar1 - 1) {
            *puVar3 = *(undefined4 *)_Src;
            _Src = (undefined4 *)((int)_Src + 4);
            puVar3 = puVar3 + 1;
          }
          switch(uVar2) {
          case 0:
            return _Dst;
          case 2:
            goto switchD_00480f75_caseD_2;
          case 3:
            goto switchD_00480f75_caseD_3;
          }
          goto switchD_00480f75_caseD_1;
        }
      }
    }
  }
  switch(uVar1) {
  case 7:
    puVar3[uVar1 - 7] = *(undefined4 *)((int)_Src + (uVar1 - 7) * 4);
  case 6:
    puVar3[uVar1 - 6] = *(undefined4 *)((int)_Src + (uVar1 - 6) * 4);
  case 5:
    puVar3[uVar1 - 5] = *(undefined4 *)((int)_Src + (uVar1 - 5) * 4);
  case 4:
    puVar3[uVar1 - 4] = *(undefined4 *)((int)_Src + (uVar1 - 4) * 4);
  case 3:
    puVar3[uVar1 - 3] = *(undefined4 *)((int)_Src + (uVar1 - 3) * 4);
  case 2:
    puVar3[uVar1 - 2] = *(undefined4 *)((int)_Src + (uVar1 - 2) * 4);
  case 1:
    puVar3[uVar1 - 1] = *(undefined4 *)((int)_Src + (uVar1 - 1) * 4);
    _Src = (void *)((int)_Src + uVar1 * 4);
    puVar3 = puVar3 + uVar1;
  }
  switch(uVar2) {
  case 1:
switchD_00480f75_caseD_1:
    *(undefined1 *)puVar3 = *(undefined1 *)_Src;
    return _Dst;
  case 2:
switchD_00480f75_caseD_2:
    *(undefined1 *)puVar3 = *(undefined1 *)_Src;
    *(undefined1 *)((int)puVar3 + 1) = *(undefined1 *)((int)_Src + 1);
    return _Dst;
  case 3:
switchD_00480f75_caseD_3:
    *(undefined1 *)puVar3 = *(undefined1 *)_Src;
    *(undefined1 *)((int)puVar3 + 1) = *(undefined1 *)((int)_Src + 1);
    *(undefined1 *)((int)puVar3 + 2) = *(undefined1 *)((int)_Src + 2);
    return _Dst;
  }
switchD_00480f75_caseD_0:
  return _Dst;
}

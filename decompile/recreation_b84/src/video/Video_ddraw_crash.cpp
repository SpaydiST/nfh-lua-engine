// DirectDraw, форматы поверхностей, отчёт о падении, информация о системе
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x419490–0x41cfe0, функций: 101.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x419490  Surface::splitRGB565AndA8  (550 байт)  [high: Video_ddraw_crash.cpp:7. 0x416e60 создаёт форматы 6 и 0x11; на пиксель копируются младшие 16 бит и байт со сдвигом 16]
void __cdecl Surface::splitRGB565AndA8(int *param_1,int *param_2)

{
  undefined4 uVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined2 *puVar7;
  undefined4 *puVar8;
  int *unaff_retaddr;
  int *piStack_4c;
  int *piStack_48;
  int *piStack_44;
  undefined1 *puStack_40;
  int aiStack_3c [2];
  int iStack_34;
  undefined4 *puStack_30;
  int iStack_2c;
  int iStack_28;
  int *piStack_24;
  int iStack_20;
  int iStack_1c;
  undefined2 *puStack_18;
  int iStack_14;
  void *pvStack_10;
  
  (**(code **)(*param_1 + 0x10))();
  piStack_44 = (int *)0x0;
  piStack_48 = (int *)0x0;
  puStack_8._0_1_ = 2;
  piVar2 = FUN_00416e60(&piStack_4c,aiStack_3c,6);
  puStack_8._0_1_ = 3;
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  piVar2 = (int *)*piVar2;
  puStack_8._0_1_ = 2;
  piStack_44 = piVar2;
  if (piStack_4c != (int *)0x0) {
    (**(code **)(*piStack_4c + 4))();
  }
  piVar3 = FUN_00416e60(&piStack_4c,aiStack_3c,0x11);
  puStack_8._0_1_ = 4;
  if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar3)();
  }
  piVar3 = (int *)*piVar3;
  puStack_8._0_1_ = 2;
  piStack_48 = piVar3;
  if (piStack_4c != (int *)0x0) {
    (**(code **)(*piStack_4c + 4))();
  }
  puStack_40 = &stack0xffffff9c;
  FUN_00416ab0(&iStack_1c,piVar2);
  puStack_40 = &stack0xffffff9c;
  puStack_8._0_1_ = 5;
  FUN_00416ab0(&iStack_28,piVar3);
  puStack_40 = &stack0xffffff9c;
  puStack_8._0_1_ = 6;
  FUN_00416ab0(&iStack_34,param_1);
  puStack_40 = (undefined1 *)iStack_2c;
  piStack_4c = piStack_24;
  iVar4 = (**(code **)(*param_1 + 0xc))();
  iVar4 = iVar4 * (int)puStack_40;
  piVar2 = param_1;
  piVar3 = piStack_48;
  for (puVar8 = puStack_30; piStack_48 = piVar3, puVar8 != (undefined4 *)(iVar4 + (int)puStack_30);
      puVar8 = (undefined4 *)((int)puVar8 + iStack_2c)) {
    iVar5 = (**(code **)(*piVar2 + 8))();
    puVar6 = puVar8;
    piVar2 = piStack_4c;
    for (puVar7 = puStack_18; puVar7 != puStack_18 + iVar5; puVar7 = puVar7 + 1) {
      uVar1 = *puVar6;
      *puVar7 = (short)uVar1;
      puVar6 = puVar6 + 1;
      *(char *)piVar2 = (char)((uint)uVar1 >> 0x10);
      piVar2 = (int *)((int)piVar2 + 1);
    }
    piStack_4c = (int *)((int)piStack_4c + iStack_20);
    puStack_18 = (undefined2 *)((int)puStack_18 + iStack_14);
    piVar2 = unaff_retaddr;
    piVar3 = piStack_48;
  }
  if (piVar3 != (int *)0x0) {
    (**(code **)*piVar3)();
  }
  if ((int *)*param_2 != (int *)0x0) {
    (**(code **)(*(int *)*param_2 + 4))();
  }
  piVar2 = piStack_44;
  *param_2 = (int)piVar3;
  if (piStack_44 != (int *)0x0) {
    (**(code **)*piStack_44)();
  }
  if ((int *)*param_1 != (int *)0x0) {
    (**(code **)(*(int *)*param_1 + 4))();
  }
  *param_1 = (int)piVar2;
  puStack_8._0_1_ = 6;
  FUN_00416b20(&iStack_34);
  puStack_8._0_1_ = 5;
  FUN_00416b20(&iStack_28);
  puStack_8._0_1_ = 2;
  FUN_00416b20(&iStack_1c);
  puStack_8._0_1_ = 1;
  if (piVar3 != (int *)0x0) {
    (**(code **)(*piVar3 + 4))();
  }
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))();
  }
  return;
}

// ===== 0x4196c0  FUN_004196c0  (28 байт)
void __fastcall FUN_004196c0(int param_1)

{
  void *pvVar1;
  
  pvVar1 = operator_new(0x9c0);
  *(void **)(param_1 + 8) = pvVar1;
  *(undefined4 *)(param_1 + 4) = 0x271;
  return;
}

// ===== 0x4196e0  FUN_004196e0  (17 байт)
void __fastcall FUN_004196e0(undefined4 *param_1)

{
  *param_1 = &PTR_LAB_004dc624;
  _free((void *)param_1[2]);
  return;
}

// ===== 0x419740  FUN_00419740  (283 байт)
uint __fastcall FUN_00419740(undefined4 *param_1)

{
  int iVar1;
  uint *puVar2;
  uint uVar3;
  int iVar4;
  
  if (0x26f < (int)param_1[1]) {
    if (param_1[1] == 0x271) {
      (**(code **)*param_1)(0x1105);
    }
    iVar4 = 0;
    do {
      iVar1 = param_1[2];
      uVar3 = *(uint *)(iVar1 + iVar4 * 4);
      uVar3 = (*(uint *)(iVar1 + 4 + iVar4 * 4) ^ uVar3) & 0x7fffffff ^ uVar3;
      *(uint *)(iVar1 + iVar4 * 4) =
           *(uint *)(&DAT_5014cc + (uVar3 & 1) * 4) ^ *(uint *)(iVar1 + 0x634 + iVar4 * 4) ^
           uVar3 >> 1;
      iVar4 = iVar4 + 1;
    } while (iVar4 < 0xe3);
    if (iVar4 < 0x26f) {
      iVar4 = iVar4 * 4;
      do {
        iVar1 = param_1[2];
        uVar3 = (*(uint *)(iVar4 + 4 + iVar1) ^ *(uint *)(iVar4 + iVar1)) & 0x7fffffff ^
                *(uint *)(iVar4 + iVar1);
        *(uint *)(iVar4 + iVar1) =
             *(uint *)(&DAT_5014cc + (uVar3 & 1) * 4) ^ *(uint *)(iVar4 + -0x38c + iVar1) ^
             uVar3 >> 1;
        iVar4 = iVar4 + 4;
      } while (iVar4 < 0x9bc);
    }
    puVar2 = (uint *)param_1[2];
    uVar3 = (puVar2[0x26f] ^ *puVar2) & 0x7fffffff ^ puVar2[0x26f];
    puVar2[0x26f] = *(uint *)(&DAT_5014cc + (uVar3 & 1) * 4) ^ puVar2[0x18c] ^ uVar3 >> 1;
    param_1[1] = 0;
  }
  uVar3 = *(uint *)(param_1[2] + param_1[1] * 4);
  param_1[1] = param_1[1] + 1;
  uVar3 = uVar3 ^ uVar3 >> 0xb;
  uVar3 = uVar3 ^ (uVar3 & 0xff3a58ad) << 7;
  uVar3 = uVar3 ^ (uVar3 & 0xffffdf8c) << 0xf;
  return uVar3 >> 0x12 ^ uVar3;
}

// ===== 0x4198d0  FUN_004198d0  (18 байт)
undefined4 * __fastcall FUN_004198d0(undefined4 *param_1)

{
  *param_1 = &PTR_LAB_004dc624;
  FUN_004196c0((int)param_1);
  return param_1;
}

// ===== 0x4198f0  FUN_004198f0  (49 байт)
void __fastcall FUN_004198f0(undefined4 *param_1)

{
  undefined4 uStack_4;
  
  *param_1 = &PTR_FUN_004dc640;
  if (DAT_513e48 != (undefined4 *)0x0) {
    uStack_4 = param_1;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8((int)&uStack_4 + 3,&DAT_4e9dbc);
  }
  DAT_513e48 = param_1;
  return;
}

// ===== 0x419930  FUN_00419930  (7 байт)
void __fastcall FUN_00419930(undefined4 *param_1)

{
  *param_1 = &PTR_FUN_004dc640;
  return;
}

// ===== 0x419960  FUN_00419960  (35 байт)
void FUN_00419960(void)

{
  undefined1 local_1;
  
  if (DAT_513e48 == 0) {
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_1,&DAT_4e9df0);
  }
  return;
}

// ===== 0x419990  FUN_00419990  (30 байт)
undefined4 * __thiscall FUN_00419990(void *this,byte param_1)

{
  FUN_00419930(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x4199e0  FUN_004199e0  (30 байт)
void __thiscall FUN_004199e0(void *this,undefined4 *param_1)

{
  *param_1 = *(undefined4 *)((int)this + 4);
  param_1[1] = *(undefined4 *)((int)this + 8);
  param_1[2] = *(undefined4 *)((int)this + 0xc);
  param_1[3] = *(undefined4 *)((int)this + 0x10);
  return;
}

// ===== 0x419a00  FUN_00419a00  (132 байт)
void __thiscall FUN_00419a00(void *this,int *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  
  piVar5 = param_2;
  if (*param_2 <= *(int *)this) {
    piVar5 = this;
  }
  iVar1 = *piVar5;
  piVar5 = param_2;
  if (param_2[1] <= *(int *)((int)this + 4)) {
    piVar5 = this;
  }
  piVar4 = param_2;
  if (*(int *)((int)this + 8) < param_2[2]) {
    piVar4 = this;
  }
  iVar2 = piVar4[2];
  if (*(int *)((int)this + 0xc) < param_2[3]) {
    param_2 = this;
  }
  iVar3 = param_2[3];
  if ((iVar1 < iVar2) && (piVar5[1] < iVar3)) {
    param_1[1] = piVar5[1];
    *param_1 = iVar1;
    param_1[2] = iVar2;
    param_1[3] = iVar3;
    return;
  }
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  return;
}

// ===== 0x419a90  FUN_00419a90  (42 байт)
void __thiscall FUN_00419a90(void *this,undefined4 *param_1)

{
  *(undefined ***)this = &PTR_LAB_004dc660;
  *(undefined4 *)((int)this + 4) = *param_1;
  *(undefined4 *)((int)this + 8) = param_1[1];
  *(undefined4 *)((int)this + 0xc) = param_1[2];
  *(undefined4 *)((int)this + 0x10) = param_1[3];
  *(undefined1 *)((int)this + 0x14) = 0xff;
  return;
}

// ===== 0x419ac0  FUN_00419ac0  (34 байт)
int * __thiscall FUN_00419ac0(void *this,int *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = *(undefined4 **)((int)this + 0xc);
  *param_1 = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x419af0  FUN_00419af0  (160 байт)
undefined4 * __cdecl FUN_00419af0(undefined4 *param_1,undefined4 *param_2)

{
  int *this;
  
  this = operator_new(0x1c);
  if (this == (int *)0x0) {
    this = (int *)0x0;
  }
  else {
    FUN_00419a90(this,param_2);
    *this = (int)&PTR_FUN_004dc670;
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

// ===== 0x419b90  DirectDraw1Context::releaseDisplayResources  (131 байт)  [high: Video_ddraw_crash.cpp:358. Back/Clipper/Primary/DDrawPalette: вызовы Release и обнуление +6c/+70/+68/+7c]
undefined4 __fastcall DirectDraw1Context::releaseDisplayResources(int param_1)

{
  int iVar1;
  int *piVar2;
  char *pcVar3;
  
  piVar2 = *(int **)(param_1 + 0x6c);
  if (piVar2 != (int *)0x0) {
    pcVar3 = "Back->Release ()";
    iVar1 = (**(code **)(*piVar2 + 8))(piVar2);
    FUN_00422f70(iVar1,pcVar3);
  }
  piVar2 = *(int **)(param_1 + 0x70);
  if (piVar2 != (int *)0x0) {
    pcVar3 = "Clipper->Release ()";
    iVar1 = (**(code **)(*piVar2 + 8))(piVar2);
    FUN_00422f70(iVar1,pcVar3);
  }
  piVar2 = *(int **)(param_1 + 0x68);
  if (piVar2 != (int *)0x0) {
    pcVar3 = "Primary->Release ()";
    iVar1 = (**(code **)(*piVar2 + 8))(piVar2);
    FUN_00422f70(iVar1,pcVar3);
  }
  piVar2 = *(int **)(param_1 + 0x7c);
  if (piVar2 != (int *)0x0) {
    iVar1 = (**(code **)(*piVar2 + 8))(piVar2,"DDrawPalette->Release ()");
    FUN_00422f70(iVar1,piVar2);
  }
  *(undefined4 *)(param_1 + 0x6c) = 0;
  *(undefined4 *)(param_1 + 0x68) = 0;
  *(undefined4 *)(param_1 + 0x7c) = 0;
  *(undefined4 *)(param_1 + 0x70) = 0;
  return 0;
}

// ===== 0x419c20  DirectDraw1Context::createPaletteIfIndexed  (134 байт)  [high: Video_ddraw_crash.cpp:396. Только для формата 14: 0x423080 затем DDraw->CreatePalette и Primary->SetPalette]
bool __fastcall DirectDraw1Context::createPaletteIfIndexed(int param_1)

{
  bool bVar1;
  int iVar2;
  int *piVar3;
  
  if (*(int *)(param_1 + 0x4b8) != 0xe) {
    return true;
  }
  iVar2 = DisplayPalette::buildEntries((void *)(param_1 + 0x80),(uint)*(byte *)(param_1 + 0x4b0));
  if ((iVar2 != 0) && (piVar3 = *(int **)(param_1 + 100), piVar3 != (int *)0x0)) {
    iVar2 = (**(code **)(*piVar3 + 0x14))
                      (piVar3,0x44,param_1 + 0x9c,(undefined4 *)(param_1 + 0x7c),0,
                       "DDraw->CreatePalette ( DDPCAPS_8BIT | DDPCAPS_INITIALIZE | DDPCAPS_ALLOW256)"
                      );
    bVar1 = FUN_00422f70(iVar2,piVar3);
    if ((bVar1) && (piVar3 = *(int **)(param_1 + 0x68), piVar3 != (int *)0x0)) {
      iVar2 = (**(code **)(*piVar3 + 0x7c))
                        (piVar3,*(undefined4 *)(param_1 + 0x7c),"Primary->SetPalette ( Palette )");
      bVar1 = FUN_00422f70(iVar2,piVar3);
      return bVar1;
    }
  }
  return false;
}

// ===== 0x419cb0  DirectDraw1Context::displayBitsPerPixel  (58 байт)  [high: Video_ddraw_crash.cpp:424. Коды 1/3/6/8/14 дают 32/24/16/16/8; вызов перед SetDisplayMode в 0x41a280]
undefined4 DirectDraw1Context::displayBitsPerPixel(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  switch(param_1) {
  case 1:
    return 0x20;
  case 3:
    return 0x18;
  case 6:
  case 8:
    return 0x10;
  case 0xe:
    uVar1 = 8;
  }
  return uVar1;
}

// ===== 0x419d10  DirectDraw1Context::querySurfaceFormat  (221 байт)  [high: Video_ddraw_crash.cpp:445. Строка DirectDraw1Context::querySurfaceFormat; RGBBitCount и красная маска 0x7c00/0xf800]
undefined4 DirectDraw1Context::querySurfaceFormat(int param_1)

{
  uint uVar1;
  char *pcVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 uStack00000010;
  
  uVar4 = 0;
  uVar3 = 0;
  if ((*(byte *)(param_1 + 0x4c) & 0x40) == 0) {
switchD_00419d6b_caseD_8:
    uVar4 = 0xe;
  }
  else {
    uVar1 = *(uint *)(param_1 + 0x54);
    if (uVar1 < 9) {
      uVar3 = 8;
    }
    else {
      uVar3 = uVar1;
      if (0x1f < uVar1) {
        uVar3 = 0x20;
      }
    }
    if ((uVar1 & 0x400) != 0) {
      uVar3 = 0x10;
    }
    if ((uVar1 & 0x200) != 0) {
      uVar3 = 0x18;
    }
    if ((uVar1 & 0x100) != 0) {
      uVar3 = 0x20;
    }
    switch(uVar3) {
    case 8:
      goto switchD_00419d6b_caseD_8;
    case 0x10:
      if (*(int *)(param_1 + 0x58) == 0x7c00) {
        uVar4 = 8;
      }
      else if (*(int *)(param_1 + 0x58) == 0xf800) {
        uVar4 = 6;
      }
      break;
    case 0x18:
      uVar4 = 3;
      break;
    case 0x20:
      uVar4 = 1;
    }
  }
  if (DAT_513e50 != '\0') {
    FUN_004228a0("DirectDraw1Context::querySurfaceFormat");
    FUN_00422990("RGBBitCount",uVar3);
    FUN_00422990("SurfaceFormat",uVar4);
    pcVar2 = FUN_00422b40(uVar4);
    FUN_00422920("SurfaceFormat:",pcVar2);
    uStack00000010 = 0x419de6;
    FUN_00422900();
  }
  return uVar4;
}

// ===== 0x419e20  DirectDraw1Context::attachWindowClipper  (154 байт)  [high: Video_ddraw_crash.cpp:511. Оконная ветка DDraw->CreateClipper / Clipper->SetHWnd / Primary->SetClipper]
undefined4 __fastcall DirectDraw1Context::attachWindowClipper(int param_1)

{
  undefined4 *puVar1;
  bool bVar2;
  int iVar3;
  int *piVar4;
  
  piVar4 = *(int **)(param_1 + 100);
  if ((piVar4 != (int *)0x0) && (*(int *)(param_1 + 0x68) != 0)) {
    puVar1 = (undefined4 *)(param_1 + 0x70);
    if (*(int *)(param_1 + 0x70) == 0) {
      if (*(char *)(param_1 + 0x4b0) != '\0') {
        return 1;
      }
      iVar3 = (**(code **)(*piVar4 + 0x10))
                        (piVar4,0,puVar1,0,"DDraw->CreateClipper ( 0, &Clipper, NULL )");
      bVar2 = FUN_00422f70(iVar3,piVar4);
      if (bVar2) {
        piVar4 = (int *)*puVar1;
        iVar3 = (**(code **)(*piVar4 + 0x20))
                          (piVar4,0,*(undefined4 *)(param_1 + 0x74),"Clipper->SetHWnd ( 0, Window )"
                          );
        bVar2 = FUN_00422f70(iVar3,piVar4);
        if (bVar2) {
          piVar4 = *(int **)(param_1 + 0x68);
          iVar3 = (**(code **)(*piVar4 + 0x70))(piVar4,*puVar1,"Primary->SetClipper ( Clipper )");
          bVar2 = FUN_00422f70(iVar3,piVar4);
          if (bVar2) {
            (**(code **)(*(int *)*puVar1 + 8))((int *)*puVar1);
            return 1;
          }
        }
      }
    }
    return 0;
  }
  return 0;
}

// ===== 0x419ef0  FUN_00419ef0  (20 байт)
void __fastcall FUN_00419ef0(int param_1)

{
  *(int *)(param_1 + 0x218) = *(int *)(param_1 + 0x218) + 1;
  return;
}

// ===== 0x419f40  DirectDraw1Context::shutdownDirectDraw  (189 байт)  [high: Video_ddraw_crash.cpp:560. 0x419b90; выход из fullscreen через RestoreDisplayMode и DDSCL_NORMAL; Release и FreeLibrary]
undefined4 __fastcall DirectDraw1Context::shutdownDirectDraw(int param_1)

{
  int iVar1;
  int *piVar2;
  char *pcVar3;
  
  DirectDraw1Context::releaseDisplayResources(param_1);
  piVar2 = *(int **)(param_1 + 100);
  *(undefined4 *)(param_1 + 0x4b4) = 0;
  *(undefined4 *)(param_1 + 0x4ac) = 0;
  if (piVar2 != (int *)0x0) {
    if (*(char *)(param_1 + 0x4b0) != '\0') {
      pcVar3 = "DDraw->RestoreDisplayMode";
      iVar1 = (**(code **)(*piVar2 + 0x4c))();
      FUN_00422f70(iVar1,piVar2);
      iVar1 = (**(code **)(**(int **)(param_1 + 100) + 0x50))
                        (*(int **)(param_1 + 100),*(undefined4 *)(param_1 + 0x74),8,
                         "DDraw->SetCooperativeLevel ( Window, DDSCL_NORMAL )");
      FUN_00422f70(iVar1,pcVar3);
      *(undefined1 *)(param_1 + 0x4b0) = 0;
      ShowCursor(1);
    }
    piVar2 = *(int **)(param_1 + 100);
    iVar1 = (**(code **)(*piVar2 + 8))(piVar2,"DDraw->Release ()");
    FUN_00422f70(iVar1,piVar2);
    *(undefined4 *)(param_1 + 100) = 0;
    if (DAT_513e4c != (HMODULE)0x0) {
      if (DAT_513e50 != '\0') {
        FUN_004228a0("FreeLibrary.ddraw.dll");
        FUN_00422900();
      }
      FreeLibrary(DAT_513e4c);
      DAT_513e4c = (HMODULE)0x0;
    }
  }
  return 0;
}

// ===== 0x41a000  DirectDraw1Context::createDisplaySurfaces  (565 байт)  [high: Video_ddraw_crash.cpp:600. Создаёт Primary и Back либо цепочку flip; вызывает 0x419d10/0x419e20/0x419c20; откат 0x419b90]
undefined4 __thiscall DirectDraw1Context::createDisplaySurfaces(void *this,undefined4 param_1,undefined4 param_2,int param_3)

{
  bool bVar1;
  undefined4 uVar2;
  undefined3 extraout_var;
  int iVar3;
  undefined4 *puVar4;
  char *pcVar5;
  int *piVar6;
  undefined4 local_6c [5];
  int local_58;
  undefined4 uStack_54;
  undefined4 uStack_14;
  undefined4 local_4;
  
  puVar4 = local_6c;
  for (iVar3 = 0x1b; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar4 = 0;
    puVar4 = puVar4 + 1;
  }
  local_6c[0] = 0x6c;
  if (*(char *)((int)this + 0x4b0) == '\0') {
    piVar6 = *(int **)((int)this + 100);
    local_6c[1] = 1;
    local_4 = 0x200;
    iVar3 = (**(code **)(*piVar6 + 0x18))(piVar6,local_6c,(undefined4 *)((int)this + 0x68));
    bVar1 = FUN_00422f70(iVar3,piVar6);
    if (!bVar1) goto LAB_0041a18f;
    piVar6 = *(int **)((int)this + 0x68);
    pcVar5 = "Window: Primary->GetSurfaceDesc ( &ddsd )";
    iVar3 = (**(code **)(*piVar6 + 0x58))(piVar6,&stack0xffffff84);
    bVar1 = FUN_00422f70(iVar3,pcVar5);
    if (!bVar1) goto LAB_0041a18f;
    pcVar5 = "Window: DDraw->CreateSurface ( &ddsd, &Back, NULL )";
    uStack_14 = 0x40;
    iVar3 = (**(code **)(**(int **)((int)this + 100) + 0x18))
                      (*(int **)((int)this + 100),&stack0xffffff84,(int)this + 0x6c,0);
    bVar1 = FUN_00422f70(iVar3,pcVar5);
    if (!bVar1) {
      uVar2 = DirectDraw1Context::releaseDisplayResources((int)this);
      return uVar2;
    }
  }
  else {
    if (param_3 < 1) {
LAB_0041a19c:
      piVar6 = *(int **)((int)this + 100);
      local_6c[1] = 1;
      local_4 = 0x200;
      iVar3 = (**(code **)(*piVar6 + 0x18))(piVar6,local_6c,(int)this + 0x68);
      bVar1 = FUN_00422f70(iVar3,piVar6);
    }
    else {
      local_58 = param_3;
      local_6c[1] = 0x21;
      local_4 = 0x4218;
      iVar3 = (**(code **)(**(int **)((int)this + 100) + 0x18))
                        (*(int **)((int)this + 100),local_6c,(undefined4 *)((int)this + 0x68));
      if (DAT_513e50 != '\0') {
        FUN_004228a0("DDraw->CreateSurface ( DDSCAPS_FLIP | DDSCAPS_COMPLEX | DDSCAPS_VIDEOMEMORY)")
        ;
        FUN_00422990("backbufferCount",uStack_54);
        FUN_00422a70("#Return",iVar3,(int *)&DAT_501768);
        local_6c[2] = 0x41a15d;
        FUN_00422900();
      }
      if (iVar3 != 0) goto LAB_0041a19c;
      piVar6 = *(int **)((int)this + 0x68);
      local_4 = 4;
      uVar2 = 0x41a180;
      iVar3 = (**(code **)(*piVar6 + 0x30))(piVar6,&local_4);
      bVar1 = FUN_00422f70(iVar3,uVar2);
    }
    if (!bVar1) goto LAB_0041a18f;
    pcVar5 = "FullScreen: Primary->GetSurfaceDesc ( &ddsd )";
    iVar3 = (**(code **)(**(int **)((int)this + 0x68) + 0x58))
                      (*(int **)((int)this + 0x68),&stack0xffffff84);
    bVar1 = FUN_00422f70(iVar3,pcVar5);
    if (!bVar1) goto LAB_0041a18f;
  }
  iVar3 = DirectDraw1Context::querySurfaceFormat((int)&stack0xffffff84);
  *(int *)((int)this + 0x4b8) = iVar3;
  if (((iVar3 != 0) && (iVar3 = DirectDraw1Context::attachWindowClipper((int)this), iVar3 != 0)) &&
     (bVar1 = DirectDraw1Context::createPaletteIfIndexed((int)this), CONCAT31(extraout_var,bVar1) != 0)) {
    return 1;
  }
LAB_0041a18f:
  uVar2 = DirectDraw1Context::releaseDisplayResources((int)this);
  return uVar2;
}

// ===== 0x41a250  FUN_0041a250  (30 байт)
undefined4 * __thiscall FUN_0041a250(void *this,byte param_1)

{
  thunk_FUN_004238e0(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x41a270  FUN_0041a270  (5 байт)
void __fastcall thunk_FUN_004238e0(undefined4 *param_1)

{
  uint uVar1;
  
  *param_1 = &PTR_LAB_004ded14;
  if (param_1[0x2e] != 0) {
    AVIStreamRelease(param_1[0x2e]);
    param_1[0x2e] = 0;
  }
  if (param_1[0x2f] != 0) {
    AVIStreamRelease(param_1[0x2f]);
    param_1[0x2f] = 0;
  }
  if (param_1[0x2d] != 0) {
    AVIFileRelease(param_1[0x2d]);
    param_1[0x2d] = 0;
  }
  uVar1 = VideoForWindowsVersion();
  if (0x109 < uVar1 >> 0x10) {
    AVIFileExit();
  }
  if ((LPVOID)param_1[0x84] != (LPVOID)0x0) {
    VirtualFree((LPVOID)param_1[0x84],0,0x8000);
    param_1[0x84] = 0;
  }
  if (param_1[0x85] != 0) {
    VirtualFree((LPVOID)param_1[0x84],0,0x8000);
    param_1[0x85] = 0;
  }
  if (0xf < (uint)param_1[7]) {
    _free((void *)param_1[2]);
  }
  param_1[6] = 0;
  param_1[7] = 0xf;
  *(undefined1 *)(param_1 + 2) = 0;
  return;
}

// ===== 0x41a280  DirectDraw1Context::initialize  (1353 байт)  [high: Video_ddraw_crash.cpp:744. Вызывается 0x41b040; DirectDrawCreate и режим окна; 0x41a000; выбор PresentFunction в +4b4]
undefined4 __thiscall
DirectDraw1Context::initialize(void *this,int param_1,int param_2,int *param_3,int param_4,LPCWSTR param_5,
            undefined4 param_6,int param_7)

{
  HWND pHVar1;
  bool bVar2;
  FARPROC pFVar3;
  int iVar4;
  undefined4 uVar5;
  int *piVar6;
  undefined1 *puVar7;
  undefined4 *puVar8;
  uint uVar9;
  int *extraout_ECX;
  int *extraout_ECX_00;
  int *extraout_ECX_01;
  int *extraout_ECX_02;
  int *extraout_ECX_03;
  int *extraout_ECX_04;
  int *extraout_ECX_05;
  int *extraout_ECX_06;
  int *piVar10;
  int iVar11;
  char *pcVar12;
  HMODULE pHStack_10;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  DirectDraw1Context::shutdownDirectDraw((int)this);
  *(int *)((int)this + 0x74) = param_1;
  *(int *)((int)this + 0x78) = param_2;
  if (DAT_513e4c == (HMODULE)0x0) {
    DAT_513e4c = LoadLibraryA("ddraw.dll");
  }
  if (DAT_513e50 != '\0') {
    FUN_004228a0("LoadLibrary.ddraw.dll");
    FUN_00422a00("DDrawLibrary",DAT_513e4c);
    FUN_00422900();
  }
  if (DAT_513e4c == (HMODULE)0x0) {
    pHStack_10 = DAT_513e4c;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&pHStack_10,&DAT_4e9e74);
  }
  pFVar3 = GetProcAddress(DAT_513e4c,"DirectDrawCreate");
  if (DAT_513e50 != '\0') {
    FUN_004228a0("GetProcAddress.DirectDrawCreate");
    FUN_00422a00("DirectDrawCreate",pFVar3);
    FUN_00422900();
  }
  if (pFVar3 == (FARPROC)0x0) {
    pHStack_10 = (HMODULE)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&pHStack_10,&DAT_4e9e74);
  }
  puVar8 = (undefined4 *)((int)this + 100);
  iVar11 = 0;
  iVar4 = (*pFVar3)();
  bVar2 = FUN_00422f70(iVar4,iVar11);
  iVar4 = param_4;
  piVar6 = param_3;
  if (!bVar2) {
    uVar5 = DirectDraw1Context::shutdownDirectDraw((int)this);
    return uVar5;
  }
  *(bool *)((int)this + 0x4b0) = param_4 != 0;
  pHVar1 = *(HWND *)((int)this + 0x74);
  if (param_4 != 0) {
    WindowContext::configureFullscreen(this,pHVar1,param_3,param_5);
    pcVar12 = "DDraw->SetCooperativeLevel ( Window, DDSCL_EXCLUSIVE | DDSCL_FULLSCREEN )";
    iVar11 = (**(code **)(*(int *)*puVar8 + 0x50))
                       ((int *)*puVar8,*(undefined4 *)((int)this + 0x74),0x11);
    bVar2 = FUN_00422f70(iVar11,pcVar12);
    if (!bVar2) {
      return 0;
    }
    uVar5 = DirectDraw1Context::displayBitsPerPixel(iVar4);
    iVar4 = (**(code **)(*(int *)*puVar8 + 0x54))((int *)*puVar8,*piVar6,piVar6[1]);
    if (DAT_513e50 != '\0') {
      FUN_004228a0("DDraw->SetDisplayMode");
      FUN_00422990("width",*piVar6);
      FUN_00422990("height",piVar6[1]);
      FUN_00422990(&DAT_4dcaac,uVar5);
      FUN_00422a70("#Return",iVar4,(int *)&DAT_501768);
      FUN_00422900();
    }
    if (iVar4 < 0) {
      return 0;
    }
  }
  else {
    if (*(HWND *)((int)this + 0x78) == pHVar1) {
      WindowContext::configureWindowed(this,pHVar1,param_3,param_5);
    }
    pcVar12 = "DDraw->SetCooperativeLevel ( Window, DDSCL_NORMAL )";
    iVar4 = (**(code **)(*(int *)*puVar8 + 0x50))
                      ((int *)*puVar8,*(undefined4 *)((int)this + 0x74),8);
    bVar2 = FUN_00422f70(iVar4,pcVar12);
    if (!bVar2) {
      return 0;
    }
  }
  iVar4 = DirectDraw1Context::createDisplaySurfaces(this,*piVar6,piVar6[1],param_7);
  if (iVar4 == 0) goto LAB_0041a7ab;
  *(undefined4 *)((int)this + 0x4b4) = 0;
  piVar10 = extraout_ECX;
  switch(*(undefined4 *)((int)this + 0x4b8)) {
  case 1:
    piVar6 = FUN_00416e60(&param_3,piVar6,3);
    uStack_4 = 0;
    RefSlot::assignRetaining((void *)((int)this + 0x4a0),piVar6);
    uStack_4 = 0xffffffff;
    FUN_0044bb80((int *)&param_3);
    piVar10 = extraout_ECX_00;
    break;
  case 3:
    piVar6 = FUN_00416e60(&param_5,piVar6,3);
    uStack_4 = 1;
    RefSlot::assignRetaining((void *)((int)this + 0x4a0),piVar6);
    uStack_4 = 0xffffffff;
    FUN_0044bb80((int *)&param_5);
    puVar7 = &LAB_004280d0;
    piVar10 = extraout_ECX_01;
    if (*(char *)((int)this + 0x4b0) == '\0') {
      puVar7 = &LAB_00427af0;
    }
LAB_0041a656:
    *(undefined1 **)((int)this + 0x4b4) = puVar7;
    break;
  case 6:
    piVar6 = FUN_00416e60(&param_2,piVar6,6);
    uStack_4 = 3;
    RefSlot::assignRetaining((void *)((int)this + 0x4a0),piVar6);
    uStack_4 = 0xffffffff;
    FUN_0044bb80(&param_2);
    piVar10 = extraout_ECX_03;
    break;
  case 8:
    piVar6 = FUN_00416e60(&param_1,piVar6,8);
    uStack_4 = 2;
    RefSlot::assignRetaining((void *)((int)this + 0x4a0),piVar6);
    uStack_4 = 0xffffffff;
    FUN_0044bb80(&param_1);
    piVar10 = extraout_ECX_02;
    break;
  case 0xe:
    if (*(int *)((int)this + 0x49c) == 0) {
      piVar6 = FUN_00416e60(&param_7,piVar6,6);
      uStack_4 = 5;
      RefSlot::assignRetaining((void *)((int)this + 0x4a0),piVar6);
      uStack_4 = 0xffffffff;
      FUN_0044bb80(&param_7);
      puVar7 = &LAB_00427d20;
      piVar10 = extraout_ECX_05;
      if (*(char *)((int)this + 0x4b0) == '\0') {
        puVar7 = &LAB_00426e30;
      }
      goto LAB_0041a656;
    }
    piVar6 = FUN_00416e60(&param_4,piVar6,0xf);
    uStack_4 = 4;
    RefSlot::assignRetaining((void *)((int)this + 0x4a0),piVar6);
    uStack_4 = 0xffffffff;
    FUN_0044bb80(&param_4);
    piVar10 = extraout_ECX_04;
  }
  if ((*(int *)((int)this + 0x4b4) == 0) && (*(int *)((int)this + 0x4a0) != 0)) {
    if (*(char *)((int)this + 0x4b0) == '\0') {
      if (*(int *)((int)this + 0x4bc) == 1) {
        *(undefined1 **)((int)this + 0x4b4) = &LAB_00427630;
      }
      else {
        *(code **)((int)this + 0x4b4) = DirectDraw1Context::presentWindow_8_16_32_80386;
      }
    }
    else if (*(int *)((int)this + 0x4bc) == 1) {
      *(undefined1 **)((int)this + 0x4b4) = &LAB_00428690;
    }
    else {
      *(code **)((int)this + 0x4b4) = DirectDraw1Context::presentFullScreen_8_16_32_80386;
    }
  }
  if (DAT_513e50 != '\0') {
    FUN_004228a0("BackBuffer and PresentFunction");
    FUN_00422990("Backbuffer.isNotNull",(uint)(*(int *)((int)this + 0x4a0) != 0));
    if (*(int **)((int)this + 0x4a0) != (int *)0x0) {
      uVar5 = (**(code **)(**(int **)((int)this + 0x4a0) + 0x14))();
      FUN_00422990("SurfaceFormat",uVar5);
      uVar5 = (**(code **)(**(int **)((int)this + 0x4a0) + 0x14))();
      pcVar12 = FUN_00422b40(uVar5);
      FUN_00422920("SurfaceFormat:",pcVar12);
    }
    pcVar12 = FUN_00422fb0(*(undefined **)((int)this + 0x4b4));
    FUN_00422920("PresentFunction:",pcVar12);
    FUN_00422900();
    piVar10 = extraout_ECX_06;
  }
  piVar6 = (int *)((int)this + 0x4a0);
  if ((*(int *)((int)this + 0x4a0) != 0) && (*(int *)((int)this + 0x4b4) != 0)) {
    param_3 = (int *)&stack0xffffffd0;
    FUN_00409860(&stack0xffffffd0,piVar6);
    Context::initFromSurface(this,piVar10);
    puVar8 = (undefined4 *)(**(code **)(*(int *)*piVar6 + 0x10))();
    *(undefined4 *)((int)this + 0x4a4) = *puVar8;
    *(undefined4 *)((int)this + 0x4a8) = puVar8[1];
    uVar5 = (**(code **)(*(int *)*piVar6 + 0x14))();
    uVar9 = FUN_00416740(uVar5);
    *(uint *)((int)this + 0x4ac) = uVar9 * *(int *)((int)this + 0x4a4);
    return 1;
  }
LAB_0041a7ab:
  DirectDraw1Context::releaseDisplayResources((int)this);
  return 0;
}

// ===== 0x41a800  DirectDraw1Context::pumpPresent  (163 байта)  [high: context+0x3c, 0x4dcc74; пропуск Ghidra]
// Lifted from x86 0x41a800..0x41a8a2. Ref32 and the helpers describe
// interface inputs, not an assertion of original C++ class types.
void __thiscall DirectDraw1Context::pumpPresent(void *self)
{
    POINT cursor;
    GetCursorPos(&cursor);
    MapWindowPoints(nullptr, readWindow(self, 0x3c), &cursor, 1);
    updateCursor_00428d70(self, &cursor);
    const auto surface = refAt(self, 0x4a0);
    if (const auto bmp = refAt(self, 0x4c0))
        BmpCapture::queueScreenshot(bmp, surface);
    if (const auto avi = refAt(self, 0x4c4))
        CAVIFile::captureIfDue(avi, retainIfNonNull(surface));
    if (const auto present = nativeFunctionAt(self, 0x4b4))
        callWithECX(present, self);
}

// ===== 0x41a8b0  DirectDraw1Context::releaseAviRecorder  (36 байт)  [high: Video_ddraw_crash.cpp:961. Release и очистка +4c4; 0x41a990 создаёт и запускает в этом поле запись AVI]
void __fastcall DirectDraw1Context::releaseAviRecorder(int param_1)

{
  int *piVar1;
  
  piVar1 = *(int **)(param_1 + 0x4c4);
  if (piVar1 != (int *)0x0) {
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 4))();
    }
    *(undefined4 *)(param_1 + 0x4c4) = 0;
  }
  return;
}

// ===== 0x41a910  createRefCountedAviRecorder  (123 байт)  [high: Video_ddraw_crash.cpp:977. 0x21c байт; 0x423860 вызывает AVIFileInit; vtable 0x4dc82c; возврат с AddRef]
undefined4 * __fastcall createRefCountedAviRecorder(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(0x21c);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    CAVIFile::construct(puVar1);
    *puVar1 = &PTR_FUN_004dc82c;
    puVar1[0x86] = 0;
  }
  *param_1 = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x41a990  DirectDraw1Context::startAviCapture  (292 байт)  [high: Video_ddraw_crash.cpp:999. В +4c4 сохраняет результат 0x41a910 и передаёт имя и буфер +4a0 в 0x423b60]
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __thiscall DirectDraw1Context::startAviCapture(void *this,undefined4 *param_1,int param_2)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  undefined4 *puVar4;
  uint unaff_retaddr;
  int *local_124;
  char cStack_120;
  undefined4 uStack_11f;
  uint local_1c;
  void *local_14;
  undefined1 *puStack_10;
  uint local_c;
  
  puStack_10 = &LAB_00489413;
  local_14 = ExceptionList;
  local_1c = DAT_512dfc ^ unaff_retaddr;
  if (param_1 != (undefined4 *)0x0) {
    piVar2 = createRefCountedAviRecorder(&local_124);
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    if (*(int **)((int)this + 0x4c4) != (int *)0x0) {
      (**(code **)(**(int **)((int)this + 0x4c4) + 4))();
    }
    *(int *)((int)this + 0x4c4) = *piVar2;
    if (local_124 != (int *)0x0) {
      (**(code **)(*local_124 + 4))();
    }
    if (*(int *)((int)this + 0x4c4) != 0) {
      cStack_120 = '\0';
      puVar4 = &uStack_11f;
      for (iVar3 = 0x3f; iVar3 != 0; iVar3 = iVar3 + -1) {
        *puVar4 = 0;
        puVar4 = puVar4 + 1;
      }
      *(undefined2 *)puVar4 = 0;
      local_124 = (int *)&stack0xfffffec8;
      *(undefined1 *)((int)puVar4 + 2) = 0;
      FUN_00413940(&cStack_120,param_1,0x100);
      local_124 = (int *)&stack0xfffffec4;
      piVar2 = *(int **)((int)this + 0x4a0);
      piVar1 = (int *)&stack0xfffffec4;
      if (piVar2 != (int *)0x0) {
        (**(code **)*piVar2)();
        piVar1 = local_124;
      }
      local_124 = piVar1;
      CAVIFile::startFromSurface(*(void **)((int)this + 0x4c4),&cStack_120,piVar2,param_2);
    }
  }
  return;
}

// ===== 0x41aac0  FUN_0041aac0  (11 байт)
void __fastcall FUN_0041aac0(int param_1)

{
  *(int *)(param_1 + 0x28) = *(int *)(param_1 + 0x28) + 1;
  return;
}

// ===== 0x41aad0  FUN_0041aad0  (37 байт)
void __fastcall FUN_0041aad0(void *param_1)

{
  *(int *)((int)param_1 + 0x28) = *(int *)((int)param_1 + 0x28) + -1;
  if ((*(int *)((int)param_1 + 0x28) == 0) && (param_1 != (void *)0x0)) {
    FUN_0041ab00((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x41ab00  FUN_0041ab00  (38 байт)
void __fastcall FUN_0041ab00(int param_1)

{
  if (0xf < *(uint *)(param_1 + 0x24)) {
    _free(*(void **)(param_1 + 0x10));
  }
  *(undefined4 *)(param_1 + 0x24) = 0xf;
  *(undefined4 *)(param_1 + 0x20) = 0;
  *(undefined1 *)(param_1 + 0x10) = 0;
  return;
}

// ===== 0x41ab30  FUN_0041ab30  (35 байт)
void FUN_0041ab30(int param_1,int param_2)

{
  for (; param_1 != param_2; param_1 = param_1 + 0x14) {
    FUN_004359c0(param_1);
  }
  return;
}

// ===== 0x41ab60  DirectDraw1Context::configureBmpCapture  (336 байт)  [medium: Video_ddraw_crash.cpp:1101. Устанавливает +4c0; строка с +0c и счётчик +08 совпадают со схемой имён BMP в 0x423680]
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __thiscall DirectDraw1Context::configureBmpCapture(void *this,undefined4 *param_1)

{
  char cVar1;
  int *piVar2;
  char *pcVar3;
  int iVar4;
  undefined4 *puVar5;
  uint unaff_retaddr;
  char cStack_120;
  undefined4 uStack_11f;
  uint local_1c;
  void *local_14;
  undefined1 *puStack_10;
  uint local_c;
  
  puStack_10 = &LAB_00489433;
  local_14 = ExceptionList;
  local_1c = DAT_512dfc ^ unaff_retaddr;
  if (param_1 != (undefined4 *)0x0) {
    piVar2 = operator_new(0x2c);
    if (piVar2 == (int *)0x0) {
      piVar2 = (int *)0x0;
    }
    else {
      *(undefined1 *)(piVar2 + 1) = 0;
      piVar2[2] = 0;
      piVar2[9] = 0xf;
      piVar2[8] = 0;
      *(undefined1 *)(piVar2 + 4) = 0;
      *piVar2 = (int)&PTR_FUN_004dcbb4;
      piVar2[10] = 0;
    }
    if (piVar2 != (int *)0x0) {
      (**(code **)*piVar2)();
    }
    if (piVar2 != (int *)0x0) {
      (**(code **)*piVar2)();
    }
    if (*(int **)((int)this + 0x4c0) != (int *)0x0) {
      (**(code **)(**(int **)((int)this + 0x4c0) + 4))();
    }
    *(int **)((int)this + 0x4c0) = piVar2;
    if (piVar2 != (int *)0x0) {
      (**(code **)(*piVar2 + 4))();
    }
    if (*(int *)((int)this + 0x4c0) != 0) {
      cStack_120 = '\0';
      puVar5 = &uStack_11f;
      for (iVar4 = 0x3f; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar5 = 0;
        puVar5 = puVar5 + 1;
      }
      *(undefined2 *)puVar5 = 0;
      *(undefined1 *)((int)puVar5 + 2) = 0;
      FUN_00413940(&cStack_120,param_1,0x100);
      iVar4 = *(int *)((int)this + 0x4c0);
      pcVar3 = &cStack_120;
      do {
        cVar1 = *pcVar3;
        pcVar3 = pcVar3 + 1;
      } while (cVar1 != '\0');
      FUN_00404530((void *)(iVar4 + 0xc),(undefined4 *)&cStack_120,(int)pcVar3 - (int)&uStack_11f);
      *(undefined4 *)(iVar4 + 8) = 0;
    }
  }
  return;
}

// ===== 0x41acb0  FUN_0041acb0  (70 байт)
void __fastcall FUN_0041acb0(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 4);
  if (iVar2 != 0) {
    iVar1 = *(int *)(param_1 + 8);
    for (; iVar2 != iVar1; iVar2 = iVar2 + 0x14) {
      FUN_004359c0(iVar2);
    }
    _free(*(void **)(param_1 + 4));
  }
  *(undefined4 *)(param_1 + 4) = 0;
  *(undefined4 *)(param_1 + 8) = 0;
  *(undefined4 *)(param_1 + 0xc) = 0;
  return;
}

// ===== 0x41ad00  FUN_0041ad00  (5 байт)
void __fastcall FUN_0041ad00(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 4);
  if (iVar2 != 0) {
    iVar1 = *(int *)(param_1 + 8);
    for (; iVar2 != iVar1; iVar2 = iVar2 + 0x14) {
      FUN_004359c0(iVar2);
    }
    _free(*(void **)(param_1 + 4));
  }
  *(undefined4 *)(param_1 + 4) = 0;
  *(undefined4 *)(param_1 + 8) = 0;
  *(undefined4 *)(param_1 + 0xc) = 0;
  return;
}

// ===== 0x41ad10  WindowContext::destroy  (100 байт)  [medium: Video_ddraw_crash.cpp:1215. Базовая очистка из 0x41ad80: вектор +54 и ссылка +48; затем деструктор Context 0x426b00]
void __fastcall WindowContext::destroy(undefined4 *param_1)

{
  
  FUN_0041acb0((int)(param_1 + 0x15));
  if ((int *)param_1[0x12] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0x12] + 4))();
  }
  param_1[0x12] = 0;
  Context::destroy(param_1);
  return;
}

// ===== 0x41ad80  DirectDraw1Context::destroy  (160 байт)  [high: Video_ddraw_crash.cpp:1229. Vtable 0x4dcbc0; 0x419f40 и Release +4c4/+4c0/+4a0; вызов из 0x41af20]
void __fastcall DirectDraw1Context::destroy(undefined4 *param_1)

{
  
  *param_1 = &PTR_LAB_004dcbc0;
  DirectDraw1Context::shutdownDirectDraw((int)param_1);
  local_4._0_1_ = 2;
  if ((int *)param_1[0x131] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0x131] + 4))();
  }
  param_1[0x131] = 0;
  local_4._0_1_ = 1;
  if ((int *)param_1[0x130] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0x130] + 4))();
  }
  param_1[0x130] = 0;
  if ((int *)param_1[0x128] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0x128] + 4))();
  }
  param_1[0x128] = 0;
  WindowContext::destroy(param_1);
  return;
}

// ===== 0x41ae20  FUN_0041ae20  (18 байт)
void __thiscall FUN_0041ae20(void *this,undefined4 *param_1)

{
  *param_1 = *(undefined4 *)((int)this + 4);
  param_1[1] = *(undefined4 *)((int)this + 8);
  return;
}

// ===== 0x41ae40  FUN_0041ae40  (34 байт)
int * __thiscall FUN_0041ae40(void *this,int *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = *(undefined4 **)((int)this + 0x14);
  *param_1 = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x41ae70  DirectDraw1Context::construct  (163 байт)  [high: Video_ddraw_crash.cpp:1277. После 0x4297e0 ставит vtable 0x4dcbc0 и инициализирует +4bc из 0x418300; вызов в 0x41afc0]
undefined4 * __fastcall DirectDraw1Context::construct(undefined4 *param_1)

{
  undefined4 uVar1;
  
  WindowContext::construct(param_1);
  *param_1 = &PTR_LAB_004dcbc0;
  param_1[0x19] = 0;
  param_1[0x1a] = 0;
  param_1[0x1b] = 0;
  param_1[0x1c] = 0;
  param_1[0x1d] = 0;
  param_1[0x1f] = 0;
  FUN_00422c60(param_1 + 0x20);
  param_1[0x128] = 0;
  param_1[299] = 0;
  param_1[0x12d] = 0;
  param_1[0x12e] = 0;
  param_1[0x12f] = 0;
  param_1[0x130] = 0;
  param_1[0x131] = 0;
  uVar1 = FUN_00418300();
  param_1[0x12f] = uVar1;
  param_1[0x127] = 1;
  return param_1;
}

// ===== 0x41af20  DirectDraw1Context::scalarDeletingDestructor  (30 байт)  [high: Video_ddraw_crash.cpp:1305. 0x41ad80; _free(this) только при бите 0 аргумента]
undefined4 * __thiscall DirectDraw1Context::scalarDeletingDestructor(void *this,byte param_1)

{
  DirectDraw1Context::destroy(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x41af40  RefCountedDirectDraw1Context::addRef  (20 байт)  [high: Video_ddraw_crash.cpp:1316. Инкремент +4c8; 0x41afc0 зануляет именно этот счётчик перед вызовом слота 0]
void __fastcall RefCountedDirectDraw1Context::addRef(int param_1)

{
  *(int *)(param_1 + 0x4c8) = *(int *)(param_1 + 0x4c8) + 1;
  return;
}

// ===== 0x41af90  RefCountedDirectDraw1Context::scalarDeletingDestructor  (30 байт)  [medium: Video_ddraw_crash.cpp:1324. Thunk 0x41ad80 и условный _free; вторая оболочка деструктора рядом с 0x41af40]
undefined4 * __thiscall RefCountedDirectDraw1Context::scalarDeletingDestructor(void *this,byte param_1)

{
  thunk_FUN_0041ad80(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x41afb0  FUN_0041afb0  (5 байт)
void __fastcall thunk_FUN_0041ad80(undefined4 *param_1)

{
  int iStack_4;
  
  *param_1 = &PTR_LAB_004dcbc0;
  iStack_4 = 3;
  DirectDraw1Context::shutdownDirectDraw((int)param_1);
  iStack_4._0_1_ = 2;
  if ((int *)param_1[0x131] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0x131] + 4))();
  }
  param_1[0x131] = 0;
  iStack_4._0_1_ = 1;
  if ((int *)param_1[0x130] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0x130] + 4))();
  }
  param_1[0x130] = 0;
  iStack_4 = (uint)iStack_4._1_3_ << 8;
  if ((int *)param_1[0x128] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0x128] + 4))();
  }
  param_1[0x128] = 0;
  iStack_4 = 0xffffffff;
  WindowContext::destroy(param_1);
  return;
}

// ===== 0x41afc0  allocateRefCountedDirectDraw1Context  (123 байт)  [high: Video_ddraw_crash.cpp:1364. 0x4cc байт; 0x41ae70; vtable 0x4dcc38; счётчик +4c8; вызов из 0x41b040]
undefined4 * __fastcall allocateRefCountedDirectDraw1Context(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(0x4cc);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    DirectDraw1Context::construct(puVar1);
    *puVar1 = &PTR_FUN_004dcc38;
    puVar1[0x132] = 0;
  }
  *param_1 = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x41b040  video::software::createDirectDraw1Context  (353 байт)  [high: Video_ddraw_crash.cpp:1386. Точное имя в трассировке; вызывает 0x41afc0 и 0x41a280 и возвращает ссылку]
undefined4 * __cdecl
video::software::createDirectDraw1Context(undefined4 *param_1,int param_2,int param_3,int *param_4,int param_5,LPCWSTR param_6,
            int param_7)

{
  int *this;
  undefined4 *puVar1;
  char *pcVar2;
  int *local_24;
  undefined4 local_20;
  int *local_1c;
  int aiStack_18 [3];
  
  local_20 = 0;
  puVar1 = allocateRefCountedDirectDraw1Context(&local_24);
  this = (int *)*puVar1;
  local_1c = this;
  if (this != (int *)0x0) {
    (**(code **)*this)();
  }
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  local_24 = (int *)0x0;
  if (DAT_513e50 != '\0') {
    FUN_004228a0("video::software::createDirectDraw1Context");
    FUN_00422a00(&DAT_4dccd0,param_3);
    FUN_00422990("dimension.width",*param_4);
    FUN_00422990("dimension.height",param_4[1]);
    FUN_00422990("SurfaceFormat:",param_5);
    pcVar2 = FUN_00422b40(param_5);
    FUN_00422920("SurfaceFormat:",pcVar2);
    FUN_00422990("BackbufferCount",param_7);
    FUN_00422900();
  }
  if (this == (int *)0x0) {
    aiStack_18[0] = 0;
    aiStack_18[1] = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(aiStack_18,&DAT_4e9e74);
  }
  aiStack_18[0] = DirectDraw1Context::initialize(this,param_2,param_3,param_4,param_5,param_6,aiStack_18,param_7);
  if (aiStack_18[0] == 0) {
    aiStack_18[1] = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(aiStack_18,&DAT_4e9e74);
  }
  *param_1 = this;
  (**(code **)*this)();
  local_20 = 1;
  (**(code **)(*this + 4))();
  return param_1;
}

// ===== 0x41b1b0  video::software::createDirectDraw1ContextSingleWindow  (54 байт)  [high: Video_ddraw_crash.cpp:1441. Обёртка 0x41b040; передаёт один и тот же HWND в двух позициях]
undefined4 * __cdecl
video::software::createDirectDraw1ContextSingleWindow(undefined4 *param_1,int param_2,int *param_3,int param_4,LPCWSTR param_5,int param_6)

{
  video::software::createDirectDraw1Context(param_1,param_2,param_2,param_3,param_4,param_5,param_6);
  return param_1;
}

// ===== 0x41b1f0  video::setTraceEnabled  (10 байт)  [high: Video_ddraw_crash.cpp:1450. Запись DAT_513e50; этим флагом ограждены группы логирования 0x41b040/0x41a280/0x425c40]
void __cdecl video::setTraceEnabled(undefined1 param_1)

{
  DAT_513e50 = param_1;
  return;
}

// ===== 0x41b200  FUN_0041b200  (127 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_0041b200(void)

{
  uint unaff_retaddr;
  _OSVERSIONINFOA local_98;
  uint local_4;
  
  local_4 = DAT_512dfc ^ unaff_retaddr;
  local_98.dwOSVersionInfoSize = 0x94;
  GetVersionExA(&local_98);
  if (local_98.dwPlatformId < 2) {
    DAT_513e51 = 0;
  }
  else if (local_98.dwPlatformId == 2) {
    DAT_513e51 = 1;
  }
  else {
    FUN_00422c40('\0',"Unknown operating system.");
  }
  DAT_513e52 = 1;
  return;
}

// ===== 0x41b280  FUN_0041b280  (20 байт)
undefined1 FUN_0041b280(void)

{
  if (DAT_513e52 == '\0') {
    FUN_0041b200();
  }
  return DAT_513e51;
}

// ===== 0x41b2a0  WindowCompat::wideToAnsiAlloc  (85 байт)  [high: Video_ddraw_crash.cpp:1494. Два вызова WideCharToMultiByte с CP_ACP и выделение буфера длина+1; 0x41b360]
LPSTR __cdecl WindowCompat::wideToAnsiAlloc(LPCWSTR param_1)

{
  int iVar1;
  LPSTR pCVar2;
  int cchWideChar;
  LPSTR pCVar3;
  int iVar4;
  LPCSTR pCVar5;
  LPBOOL pBVar6;
  
  pBVar6 = (LPBOOL)0x0;
  pCVar5 = (LPCSTR)0x0;
  iVar4 = 0;
  pCVar3 = (LPSTR)0x0;
  iVar1 = lstrlenW(param_1);
  iVar4 = WideCharToMultiByte(0,0,param_1,iVar1,pCVar3,iVar4,pCVar5,pBVar6);
  pCVar2 = operator_new(iVar4 + 1);
  pBVar6 = (LPBOOL)0x0;
  pCVar5 = (LPCSTR)0x0;
  pCVar3 = pCVar2;
  iVar1 = iVar4;
  cchWideChar = lstrlenW(param_1);
  WideCharToMultiByte(0,0,param_1,cchWideChar,pCVar3,iVar1,pCVar5,pBVar6);
  pCVar2[iVar4] = '\0';
  return pCVar2;
}

// ===== 0x41b300  FUN_0041b300  (5 байт)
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

// ===== 0x41b310  FUN_0041b310  (61 байт)
HANDLE __cdecl FUN_0041b310(LPSECURITY_ATTRIBUTES param_1,LONG param_2,LONG param_3,LPCSTR param_4)

{
  HANDLE hObject;
  DWORD DVar1;
  
  hObject = CreateSemaphoreA(param_1,param_2,param_3,param_4);
  if (hObject != (HANDLE)0x0) {
    DVar1 = GetLastError();
    if (DVar1 == 0xb7) {
      CloseHandle(hObject);
      return (HANDLE)0x0;
    }
  }
  return hObject;
}

// ===== 0x41b350  FUN_0041b350  (12 байт)
void __cdecl FUN_0041b350(LPCSTR param_1)

{
  OutputDebugStringA(param_1);
  return;
}

// ===== 0x41b360  WindowCompat::setWindowTitle  (65 байт)  [high: Video_ddraw_crash.cpp:1575. SetWindowTextW либо 0x41b2a0 и SetWindowTextA; вызовы из обеих веток 0x428af0/0x428be0]
void __cdecl WindowCompat::setWindowTitle(HWND param_1,LPCWSTR param_2)

{
  char cVar1;
  LPSTR lpString;
  
  cVar1 = FUN_0041b280();
  if (cVar1 != '\0') {
    SetWindowTextW(param_1,param_2);
    return;
  }
  lpString = WindowCompat::wideToAnsiAlloc(param_2);
  SetWindowTextA(param_1,lpString);
  _free(lpString);
  return;
}

// ===== 0x41b3b0  WindowCompat::setClassIconFromResource  (44 байт)  [high: Video_ddraw_crash.cpp:1593. LoadImageA с типом 1 и SetClassLongA с индексом -14 для окна 0x412e20]
undefined4 __cdecl WindowCompat::setClassIconFromResource(ushort param_1)

{
  LPCSTR name;
  HINSTANCE hInst;
  HANDLE dwNewLong;
  HWND hWnd;
  DWORD DVar1;
  UINT type;
  int iVar2;
  int cy;
  UINT fuLoad;
  
  name = (LPCSTR)(uint)param_1;
  fuLoad = 0;
  cy = 0;
  iVar2 = 0;
  type = 1;
  hInst = (HINSTANCE)FUN_00412e30();
  dwNewLong = LoadImageA(hInst,name,type,iVar2,cy,fuLoad);
  iVar2 = -0xe;
  hWnd = (HWND)Window::getHandle();
  DVar1 = SetClassLongA(hWnd,iVar2,(LONG)dwNewLong);
  return CONCAT31((int3)(DVar1 >> 8),1);
}

// ===== 0x41b3e0  FUN_0041b3e0  (106 байт)
LRESULT FUN_0041b3e0(int param_1,WPARAM param_2,int *param_3)

{
  int iVar1;
  SHORT SVar2;
  LRESULT LVar3;
  
  if (param_1 == 0) {
    SVar2 = GetAsyncKeyState(0x11);
    iVar1 = *param_3;
    if (((((iVar1 == 0x1b) && (SVar2 < 0)) ||
         ((iVar1 == 9 && ((*(byte *)(param_3 + 2) & 0x20) != 0)))) ||
        (((iVar1 == 0x1b && ((*(byte *)(param_3 + 2) & 0x20) != 0)) || (iVar1 == 0x5b)))) ||
       (iVar1 == 0x5c)) {
      return 1;
    }
  }
  LVar3 = CallNextHookEx(DAT_513e54,param_1,param_2,(LPARAM)param_3);
  return LVar3;
}

// ===== 0x41b450  FUN_0041b450  (27 байт)
void FUN_0041b450(void)

{
  if (DAT_513e54 != (HHOOK)0x0) {
    UnhookWindowsHookEx(DAT_513e54);
    DAT_513e54 = (HHOOK)0x0;
  }
  return;
}

// ===== 0x41b470  FUN_0041b470  (32 байт)
void FUN_0041b470(void)

{
  HINSTANCE hmod;
  DWORD dwThreadId;
  
  FUN_0041b450();
  dwThreadId = 0;
  hmod = (HINSTANCE)FUN_00412e30();
  DAT_513e54 = SetWindowsHookExA(0xd,FUN_0041b3e0,hmod,dwThreadId);
  return;
}

// ===== 0x41b490  FUN_0041b490  (36 байт)
void __thiscall FUN_0041b490(void *this,char *param_1)

{
  char cVar1;
  
  cVar1 = *param_1;
  while (cVar1 != '\0') {
    **(char **)((int)this + 4) = cVar1;
    param_1 = param_1 + 1;
    *(int *)((int)this + 4) = *(int *)((int)this + 4) + 1;
    cVar1 = *param_1;
  }
  return;
}

// ===== 0x41b4c0  FUN_0041b4c0  (49 байт)
void __thiscall FUN_0041b4c0(void *this,uint param_1)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  do {
    uVar1 = param_1 & 0xf;
    iVar3 = *(int *)((int)this + 4) - iVar2;
    param_1 = param_1 >> 4;
    iVar2 = iVar2 + 1;
    *(char *)(iVar3 + 7) = "0123456789ABCDEF"[uVar1];
  } while (iVar2 != 8);
  *(int *)((int)this + 4) = *(int *)((int)this + 4) + 8;
  return;
}

// ===== 0x41b500  FUN_0041b500  (57 байт)
void __thiscall FUN_0041b500(void *this,byte param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  iVar1 = 0;
  do {
    uVar2 = (uint)param_1;
    param_1 = param_1 >> 4;
    iVar3 = *(int *)((int)this + 4) - iVar1;
    iVar1 = iVar1 + 1;
    *(char *)(iVar3 + 1) = "0123456789ABCDEF"[uVar2 & 0xf];
  } while (iVar1 != 2);
  *(int *)((int)this + 4) = *(int *)((int)this + 4) + 2;
  return;
}

// ===== 0x41b540  FUN_0041b540  (33 байт)
void __thiscall FUN_0041b540(void *this,char *param_1)

{
  void *this_00;
  void *this_01;
  
  FUN_0041b490(this," ");
  FUN_0041b490(this_00,param_1);
  FUN_0041b490(this_01,"=\"");
  return;
}

// ===== 0x41b570  FUN_0041b570  (117 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __thiscall FUN_0041b570(void *this,uint param_1)

{
  ulonglong uVar1;
  int iVar2;
  int iVar3;
  char acStack_14 [20];
  
  if (param_1 == 0) {
    FUN_0041b490(this,"0");
    return;
  }
  iVar2 = 0xf;
  do {
    iVar3 = iVar2;
    uVar1 = (ulonglong)param_1;
    param_1 = param_1 / 10;
    (&stack0xffffffeb)[iVar3] = (char)(uVar1 % 10) + '0';
    iVar2 = iVar3 + -1;
  } while (param_1 != 0);
  FUN_0041b490(this,&stack0xffffffeb + iVar3);
  return;
}

// ===== 0x41b5f0  FUN_0041b5f0  (11 байт)
void __fastcall FUN_0041b5f0(void *param_1)

{
  FUN_0041b490(param_1,"\"");
  return;
}

// ===== 0x41b600  FUN_0041b600  (37 байт)
void __fastcall FUN_0041b600(int *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  if (*param_1 != 0) {
    do {
      *(undefined1 *)param_1[1] = 0x20;
      iVar1 = param_1[1];
      param_1[1] = iVar1 + 1;
      *(undefined1 *)(iVar1 + 1) = 0x20;
      param_1[1] = param_1[1] + 1;
      iVar2 = iVar2 + 1;
    } while (iVar2 != *param_1);
  }
  return;
}

// ===== 0x41b630  FUN_0041b630  (20 байт)
void __fastcall FUN_0041b630(int param_1)

{
  undefined1 *puVar1;
  
  **(undefined1 **)(param_1 + 4) = 0xd;
  puVar1 = (undefined1 *)(*(int *)(param_1 + 4) + 1);
  *(undefined1 **)(param_1 + 4) = puVar1;
  *puVar1 = 10;
  *(int *)(param_1 + 4) = *(int *)(param_1 + 4) + 1;
  return;
}

// ===== 0x41b650  FUN_0041b650  (17 байт)
void * FUN_0041b650(void)

{
  return StackBase;
}

// ===== 0x41b670  FUN_0041b670  (83 байт)
void FUN_0041b670(void)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  char *pcVar3;
  char cVar4;
  char *pcVar5;
  
  GetModuleFileNameA((HMODULE)0x0,&DAT_517e58,0x104);
  puVar2 = (undefined1 *)0x0;
  puVar1 = &DAT_517e58;
  cVar4 = DAT_517e58;
  if (DAT_517e58 != '\0') {
    do {
      if (cVar4 == '\\') {
        puVar2 = puVar1;
      }
      cVar4 = puVar1[1];
      puVar1 = puVar1 + 1;
    } while (cVar4 != '\0');
    if (puVar2 != (undefined1 *)0x0) {
      pcVar3 = puVar2 + 1;
      goto LAB_0041b6ae;
    }
  }
  pcVar3 = &DAT_517e58;
LAB_0041b6ae:
  pcVar5 = "Crash.log";
  cVar4 = 'C';
  do {
    *pcVar3 = cVar4;
    cVar4 = pcVar5[1];
    pcVar3 = pcVar3 + 1;
    pcVar5 = pcVar5 + 1;
  } while (cVar4 != '\0');
  *pcVar3 = '\0';
  return;
}

// ===== 0x41b6d0  FUN_0041b6d0  (28 байт)
undefined4 __thiscall FUN_0041b6d0(void *this,undefined4 param_1)

{
  undefined4 extraout_ECX;
  
  *(undefined4 *)this = 0;
  *(undefined4 *)((int)this + 4) = param_1;
  FUN_0041b490(this,"<?xml version=\"1.0\"?>\r\n");
  return extraout_ECX;
}

// ===== 0x41b6f0  FUN_0041b6f0  (24 байт)
void __fastcall FUN_0041b6f0(int *param_1)

{
  int *extraout_ECX;
  
  *param_1 = *param_1 + -4;
  FUN_0041b490(param_1,">");
  *extraout_ECX = *extraout_ECX + 1;
  FUN_0041b630((int)extraout_ECX);
  return;
}

// ===== 0x41b710  FUN_0041b710  (31 байт)
void __thiscall FUN_0041b710(void *this,char *param_1)

{
  void *this_00;
  void *this_01;
  int *extraout_ECX;
  
  FUN_0041b600(this);
  FUN_0041b490(this_00,"<");
  FUN_0041b490(this_01,param_1);
  *extraout_ECX = *extraout_ECX + 4;
  return;
}

// ===== 0x41b730  FUN_0041b730  (22 байт)
void __fastcall FUN_0041b730(int *param_1)

{
  int extraout_ECX;
  
  *param_1 = *param_1 + -4;
  FUN_0041b490(param_1,"/>");
  FUN_0041b630(extraout_ECX);
  return;
}

// ===== 0x41b750  FUN_0041b750  (45 байт)
void __thiscall FUN_0041b750(void *this,char *param_1)

{
  void *this_00;
  void *this_01;
  void *this_02;
  int extraout_ECX;
  
  *(int *)this = *(int *)this + -1;
  FUN_0041b600(this);
  FUN_0041b490(this_00,"</");
  FUN_0041b490(this_01,param_1);
  FUN_0041b490(this_02,">");
  FUN_0041b630(extraout_ECX);
  return;
}

// ===== 0x41b780  FUN_0041b780  (43 байт)
void __thiscall FUN_0041b780(void *this,char *param_1)

{
  void *this_00;
  void *this_01;
  void *this_02;
  int extraout_ECX;
  
  FUN_0041b600(this);
  FUN_0041b490(this_00,"<!-- ");
  FUN_0041b490(this_01,param_1);
  FUN_0041b490(this_02," -->");
  FUN_0041b630(extraout_ECX);
  return;
}

// ===== 0x41b7b0  FUN_0041b7b0  (200 байт)
void __cdecl FUN_0041b7b0(void *param_1,uint *param_2)

{
  void *this;
  void *this_00;
  void *extraout_ECX;
  void *this_01;
  void *extraout_ECX_00;
  void *this_02;
  void *this_03;
  void *extraout_ECX_01;
  int *extraout_ECX_02;
  void *this_04;
  void *this_05;
  void *extraout_ECX_03;
  int *extraout_ECX_04;
  uint uVar1;
  uint *puVar2;
  
  FUN_0041b710(param_1,"ExceptionRecord");
  FUN_0041b540(this,"ExceptionCode");
  FUN_0041b4c0(this_00,*param_2);
  FUN_0041b5f0(extraout_ECX);
  FUN_0041b540(this_01,"ExceptionFlags");
  FUN_0041b4c0(param_1,param_2[1]);
  FUN_0041b5f0(extraout_ECX_00);
  FUN_0041b540(this_02,"ExceptionAddress");
  FUN_0041b4c0(this_03,param_2[3]);
  FUN_0041b5f0(extraout_ECX_01);
  FUN_0041b6f0(extraout_ECX_02);
  uVar1 = 0;
  if (param_2[4] != 0) {
    puVar2 = param_2 + 5;
    do {
      FUN_0041b710(param_1,"Parameter");
      FUN_0041b540(this_04,"Value");
      FUN_0041b4c0(this_05,*puVar2);
      FUN_0041b5f0(extraout_ECX_03);
      FUN_0041b730(extraout_ECX_04);
      uVar1 = uVar1 + 1;
      puVar2 = puVar2 + 1;
    } while (uVar1 != param_2[4]);
  }
  if ((uint *)param_2[2] != (uint *)0x0) {
    FUN_0041b7b0(param_1,(uint *)param_2[2]);
  }
  FUN_0041b750(param_1,"ExceptionRecord");
  return;
}

// ===== 0x41b880  FUN_0041b880  (507 байт)
void __cdecl FUN_0041b880(void *param_1,int param_2)

{
  int extraout_ECX;
  int *extraout_ECX_00;
  void *this;
  void *this_00;
  void *extraout_ECX_01;
  void *this_01;
  void *this_02;
  void *extraout_ECX_02;
  void *this_03;
  void *this_04;
  void *extraout_ECX_03;
  void *this_05;
  void *this_06;
  void *extraout_ECX_04;
  int extraout_ECX_05;
  int *extraout_ECX_06;
  void *this_07;
  void *this_08;
  void *extraout_ECX_07;
  void *this_09;
  void *this_10;
  void *extraout_ECX_08;
  void *this_11;
  void *this_12;
  void *extraout_ECX_09;
  void *this_13;
  void *this_14;
  void *extraout_ECX_10;
  int extraout_ECX_11;
  int *extraout_ECX_12;
  void *this_15;
  void *this_16;
  void *extraout_ECX_13;
  void *this_17;
  void *this_18;
  void *extraout_ECX_14;
  void *this_19;
  void *this_20;
  void *extraout_ECX_15;
  void *this_21;
  void *this_22;
  void *extraout_ECX_16;
  void *this_23;
  void *this_24;
  void *extraout_ECX_17;
  int extraout_ECX_18;
  int *extraout_ECX_19;
  void *this_25;
  void *this_26;
  void *extraout_ECX_20;
  void *this_27;
  void *this_28;
  void *extraout_ECX_21;
  int extraout_ECX_22;
  int *extraout_ECX_23;
  void *this_29;
  void *this_30;
  void *extraout_ECX_24;
  int *extraout_ECX_25;
  
  FUN_0041b710(param_1,"Context");
  FUN_0041b630(extraout_ECX);
  FUN_0041b600(extraout_ECX_00);
  FUN_0041b540(this,"Eax");
  FUN_0041b4c0(this_00,*(uint *)(param_2 + 0xb0));
  FUN_0041b5f0(extraout_ECX_01);
  FUN_0041b540(this_01,"Ebx");
  FUN_0041b4c0(this_02,*(uint *)(param_2 + 0xa4));
  FUN_0041b5f0(extraout_ECX_02);
  FUN_0041b540(this_03,"Ecx");
  FUN_0041b4c0(this_04,*(uint *)(param_2 + 0xac));
  FUN_0041b5f0(extraout_ECX_03);
  FUN_0041b540(this_05,"Edx");
  FUN_0041b4c0(this_06,*(uint *)(param_2 + 0xa8));
  FUN_0041b5f0(extraout_ECX_04);
  FUN_0041b630(extraout_ECX_05);
  FUN_0041b600(extraout_ECX_06);
  FUN_0041b540(this_07,"Esi");
  FUN_0041b4c0(this_08,*(uint *)(param_2 + 0xa0));
  FUN_0041b5f0(extraout_ECX_07);
  FUN_0041b540(this_09,"Edi");
  FUN_0041b4c0(this_10,*(uint *)(param_2 + 0x9c));
  FUN_0041b5f0(extraout_ECX_08);
  FUN_0041b540(this_11,"Ebp");
  FUN_0041b4c0(this_12,*(uint *)(param_2 + 0xb4));
  FUN_0041b5f0(extraout_ECX_09);
  FUN_0041b540(this_13,"Esp");
  FUN_0041b4c0(this_14,*(uint *)(param_2 + 0xc4));
  FUN_0041b5f0(extraout_ECX_10);
  FUN_0041b630(extraout_ECX_11);
  FUN_0041b600(extraout_ECX_12);
  FUN_0041b540(this_15,"SegDs");
  FUN_0041b4c0(this_16,*(uint *)(param_2 + 0x98));
  FUN_0041b5f0(extraout_ECX_13);
  FUN_0041b540(this_17,"SegEs");
  FUN_0041b4c0(this_18,*(uint *)(param_2 + 0x94));
  FUN_0041b5f0(extraout_ECX_14);
  FUN_0041b540(this_19,"SegFs");
  FUN_0041b4c0(this_20,*(uint *)(param_2 + 0x90));
  FUN_0041b5f0(extraout_ECX_15);
  FUN_0041b540(this_21,"SegGs");
  FUN_0041b4c0(this_22,*(uint *)(param_2 + 0x8c));
  FUN_0041b5f0(extraout_ECX_16);
  FUN_0041b540(this_23,"SegSs");
  FUN_0041b4c0(this_24,*(uint *)(param_2 + 200));
  FUN_0041b5f0(extraout_ECX_17);
  FUN_0041b630(extraout_ECX_18);
  FUN_0041b600(extraout_ECX_19);
  FUN_0041b540(this_25,"SegCs");
  FUN_0041b4c0(this_26,*(uint *)(param_2 + 0xbc));
  FUN_0041b5f0(extraout_ECX_20);
  FUN_0041b540(this_27,"Eip");
  FUN_0041b4c0(this_28,*(uint *)(param_2 + 0xb8));
  FUN_0041b5f0(extraout_ECX_21);
  FUN_0041b630(extraout_ECX_22);
  FUN_0041b600(extraout_ECX_23);
  FUN_0041b540(this_29,"EFlags");
  FUN_0041b4c0(this_30,*(uint *)(param_2 + 0xc0));
  FUN_0041b5f0(extraout_ECX_24);
  FUN_0041b730(extraout_ECX_25);
  return;
}

// ===== 0x41ba80  FUN_0041ba80  (75 байт)
void __cdecl FUN_0041ba80(void *param_1,char *param_2,char *param_3)

{
  void *this;
  void *this_00;
  void *extraout_ECX;
  int *extraout_ECX_00;
  int *extraout_ECX_01;
  void *this_01;
  int extraout_ECX_02;
  void *this_02;
  
  FUN_0041b710(param_1,"ExceptionDetail");
  FUN_0041b540(this,"Type");
  FUN_0041b490(this_00,param_2);
  FUN_0041b5f0(extraout_ECX);
  FUN_0041b6f0(extraout_ECX_00);
  FUN_0041b600(extraout_ECX_01);
  FUN_0041b490(this_01,param_3);
  FUN_0041b630(extraout_ECX_02);
  FUN_0041b750(this_02,"ExceptionDetail");
  return;
}

// ===== 0x41bad0  FUN_0041bad0  (226 байт)
void __cdecl FUN_0041bad0(int *param_1,uint param_2,uint param_3)

{
  void *this;
  void *this_00;
  void *extraout_ECX;
  void *this_01;
  void *this_02;
  int *extraout_ECX_00;
  void *this_03;
  uint uVar1;
  void *local_14;
  undefined1 *puStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_4dce98;
  puStack_10 = &LAB_00480784;
  local_14 = ExceptionList;
  FUN_0041b710(param_1,"MemoryDump");
  FUN_0041b540(this,"Location");
  FUN_0041b4c0(this_00,param_2);
  FUN_0041b5f0(extraout_ECX);
  FUN_0041b540(this_01,"WordSize");
  FUN_0041b500(this_02,1);
  FUN_0041b5f0(param_1);
  FUN_0041b6f0(extraout_ECX_00);
  for (uVar1 = 0; uVar1 != param_3; uVar1 = uVar1 + 1) {
    if ((uVar1 & 0xf) == 0) {
      if (uVar1 != 0) {
        FUN_0041b630((int)param_1);
      }
      FUN_0041b600(param_1);
    }
    else {
      FUN_0041b490(param_1," ");
    }
    local_8 = 0;
    FUN_0041b500(param_1,*(byte *)(uVar1 + param_2));
    local_8 = 0xffffffff;
  }
  FUN_0041b630((int)param_1);
  FUN_0041b750(this_03,"MemoryDump");
  return;
}

// ===== 0x41bbe0  FUN_0041bbe0  (223 байт)
void __cdecl FUN_0041bbe0(int *param_1,uint param_2,uint param_3)

{
  void *this;
  void *this_00;
  void *extraout_ECX;
  void *this_01;
  void *this_02;
  int *extraout_ECX_00;
  void *this_03;
  uint uVar1;
  void *local_14;
  undefined1 *puStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_4dceb0;
  puStack_10 = &LAB_00480784;
  local_14 = ExceptionList;
  FUN_0041b710(param_1,"MemoryDump");
  FUN_0041b540(this,"Location");
  FUN_0041b4c0(this_00,param_2);
  FUN_0041b5f0(extraout_ECX);
  FUN_0041b540(this_01,"WordSize");
  FUN_0041b500(this_02,4);
  FUN_0041b5f0(param_1);
  FUN_0041b6f0(extraout_ECX_00);
  for (uVar1 = 0; uVar1 != param_3; uVar1 = uVar1 + 1) {
    if ((uVar1 & 3) == 0) {
      if (uVar1 != 0) {
        FUN_0041b630((int)param_1);
      }
      FUN_0041b600(param_1);
    }
    else {
      FUN_0041b490(param_1," ");
    }
    local_8 = 0;
    FUN_0041b4c0(param_1,*(uint *)(param_2 + uVar1 * 4));
    local_8 = 0xffffffff;
  }
  FUN_0041b630((int)param_1);
  FUN_0041b750(this_03,"MemoryDump");
  return;
}

// ===== 0x41bcf0  FUN_0041bcf0  (568 байт)
/* WARNING: Removing unreachable block (ram,0x0041bd28) */
/* WARNING: Removing unreachable block (ram,0x0041bd1e) */

void __cdecl FUN_0041bcf0(void *param_1)

{
  uint *puVar1;
  uint uVar2;
  void *this;
  void *this_00;
  void *extraout_ECX;
  int *extraout_ECX_00;
  void *this_01;
  void *this_02;
  void *extraout_ECX_01;
  void *this_03;
  void *extraout_ECX_02;
  void *this_04;
  void *this_05;
  void *extraout_ECX_03;
  void *this_06;
  void *this_07;
  void *extraout_ECX_04;
  void *this_08;
  void *extraout_ECX_05;
  int *extraout_ECX_06;
  void *this_09;
  void *this_10;
  void *extraout_ECX_07;
  void *this_11;
  void *this_12;
  void *extraout_ECX_08;
  void *this_13;
  void *this_14;
  void *extraout_ECX_09;
  void *this_15;
  void *extraout_ECX_10;
  void *this_16;
  void *this_17;
  void *extraout_ECX_11;
  int *extraout_ECX_12;
  uint uVar3;
  uint uVar4;
  byte in_AF;
  bool bVar5;
  byte in_TF;
  byte in_IF;
  byte in_NT;
  byte in_AC;
  byte in_VIF;
  byte in_VIP;
  byte in_ID;
  uint uVar6;
  uint local_10;
  uint local_c;
  uint local_8;
  
  local_10 = 0;
  local_c = 0;
  uVar6 = (uint)(in_NT & 1) * 0x4000 | (uint)(in_IF & 1) * 0x200 | (uint)(in_TF & 1) * 0x100 | 0x40
          | (uint)(in_AF & 1) * 0x10 | 4 | (uint)(in_ID & 1) * 0x200000 |
          (uint)(in_VIP & 1) * 0x100000 | (uint)(in_VIF & 1) * 0x80000 | (uint)(in_AC & 1) * 0x40000
  ;
  uVar2 = uVar6 ^ 0x200000;
  bVar5 = ((uint)((uVar2 & 0x4000) != 0) * 0x4000 | (uint)((uVar2 & 0x200) != 0) * 0x200 |
           (uint)((uVar2 & 0x100) != 0) * 0x100 | (uint)((uVar2 & 0x40) != 0) * 0x40 |
           (uint)((uVar2 & 0x10) != 0) * 0x10 | (uint)((uVar2 & 4) != 0) * 4 |
           (uint)((uVar2 & 0x200000) != 0) * 0x200000 | (uint)((uVar2 & 0x40000) != 0) * 0x40000) !=
          uVar6;
  if (bVar5) {
    puVar1 = (uint *)cpuid_basic_info(0);
    local_10 = *puVar1;
    puVar1 = (uint *)cpuid(0x80000000);
    local_c = *puVar1;
  }
  FUN_0041b710(param_1,"CPU");
  FUN_0041b540(this,"CPUID");
  FUN_0041b4c0(this_00,(uint)bVar5);
  FUN_0041b5f0(extraout_ECX);
  FUN_0041b6f0(extraout_ECX_00);
  local_8 = 0;
  do {
    if (local_8 == 0) {
      puVar1 = (uint *)cpuid_basic_info(0);
    }
    else if (local_8 == 1) {
      puVar1 = (uint *)cpuid_Version_info(1);
    }
    else if (local_8 == 2) {
      puVar1 = (uint *)cpuid_cache_tlb_info(2);
    }
    else if (local_8 == 3) {
      puVar1 = (uint *)cpuid_serial_info(3);
    }
    else if (local_8 == 4) {
      puVar1 = (uint *)cpuid_Deterministic_Cache_Parameters_info(4);
    }
    else if (local_8 == 5) {
      puVar1 = (uint *)cpuid_MONITOR_MWAIT_Features_info(5);
    }
    else if (local_8 == 6) {
      puVar1 = (uint *)cpuid_Thermal_Power_Management_info(6);
    }
    else if (local_8 == 7) {
      puVar1 = (uint *)cpuid_Extended_Feature_Enumeration_info(7);
    }
    else if (local_8 == 9) {
      puVar1 = (uint *)cpuid_Direct_Cache_Access_info(9);
    }
    else if (local_8 == 10) {
      puVar1 = (uint *)cpuid_Architectural_Performance_Monitoring_info(10);
    }
    else if (local_8 == 0xb) {
      puVar1 = (uint *)cpuid_Extended_Topology_info(0xb);
    }
    else if (local_8 == 0xd) {
      puVar1 = (uint *)cpuid_Processor_Extended_States_info(0xd);
    }
    else if (local_8 == 0xf) {
      puVar1 = (uint *)cpuid_Quality_of_Service_info(0xf);
    }
    else if (local_8 == 0x80000002) {
      puVar1 = (uint *)cpuid_brand_part1_info(0x80000002);
    }
    else if (local_8 == 0x80000003) {
      puVar1 = (uint *)cpuid_brand_part2_info(0x80000003);
    }
    else if (local_8 == 0x80000004) {
      puVar1 = (uint *)cpuid_brand_part3_info(0x80000004);
    }
    else {
      puVar1 = (uint *)cpuid(local_8);
    }
    uVar2 = *puVar1;
    uVar4 = puVar1[1];
    uVar3 = puVar1[2];
    uVar6 = puVar1[3];
    FUN_0041b710(param_1,"CPUID");
    FUN_0041b540(this_01,"Value");
    FUN_0041b4c0(this_02,local_8);
    FUN_0041b5f0(extraout_ECX_01);
    FUN_0041b540(this_03,"EAX");
    FUN_0041b4c0(param_1,uVar2);
    FUN_0041b5f0(extraout_ECX_02);
    FUN_0041b540(this_04,"EBX");
    FUN_0041b4c0(this_05,uVar4);
    FUN_0041b5f0(extraout_ECX_03);
    FUN_0041b540(this_06,"ECX");
    FUN_0041b4c0(this_07,uVar6);
    FUN_0041b5f0(extraout_ECX_04);
    FUN_0041b540(this_08,"EDX");
    FUN_0041b4c0(param_1,uVar3);
    FUN_0041b5f0(extraout_ECX_05);
    FUN_0041b730(extraout_ECX_06);
    local_8 = local_8 + 1;
  } while (local_8 <= local_10);
  local_8 = 0x80000000;
  if (0x7fffffff < local_c) {
    do {
      if (local_8 == 0) {
        puVar1 = (uint *)cpuid_basic_info(0);
      }
      else if (local_8 == 1) {
        puVar1 = (uint *)cpuid_Version_info(1);
      }
      else if (local_8 == 2) {
        puVar1 = (uint *)cpuid_cache_tlb_info(2);
      }
      else if (local_8 == 3) {
        puVar1 = (uint *)cpuid_serial_info(3);
      }
      else if (local_8 == 4) {
        puVar1 = (uint *)cpuid_Deterministic_Cache_Parameters_info(4);
      }
      else if (local_8 == 5) {
        puVar1 = (uint *)cpuid_MONITOR_MWAIT_Features_info(5);
      }
      else if (local_8 == 6) {
        puVar1 = (uint *)cpuid_Thermal_Power_Management_info(6);
      }
      else if (local_8 == 7) {
        puVar1 = (uint *)cpuid_Extended_Feature_Enumeration_info(7);
      }
      else if (local_8 == 9) {
        puVar1 = (uint *)cpuid_Direct_Cache_Access_info(9);
      }
      else if (local_8 == 10) {
        puVar1 = (uint *)cpuid_Architectural_Performance_Monitoring_info(10);
      }
      else if (local_8 == 0xb) {
        puVar1 = (uint *)cpuid_Extended_Topology_info(0xb);
      }
      else if (local_8 == 0xd) {
        puVar1 = (uint *)cpuid_Processor_Extended_States_info(0xd);
      }
      else if (local_8 == 0xf) {
        puVar1 = (uint *)cpuid_Quality_of_Service_info(0xf);
      }
      else if (local_8 == 0x80000002) {
        puVar1 = (uint *)cpuid_brand_part1_info(0x80000002);
      }
      else if (local_8 == 0x80000003) {
        puVar1 = (uint *)cpuid_brand_part2_info(0x80000003);
      }
      else if (local_8 == 0x80000004) {
        puVar1 = (uint *)cpuid_brand_part3_info(0x80000004);
      }
      else {
        puVar1 = (uint *)cpuid(local_8);
      }
      uVar2 = *puVar1;
      uVar4 = puVar1[1];
      uVar3 = puVar1[2];
      uVar6 = puVar1[3];
      FUN_0041b710(param_1,"CPUID");
      FUN_0041b540(this_09,"Value");
      FUN_0041b4c0(this_10,local_8);
      FUN_0041b5f0(extraout_ECX_07);
      FUN_0041b540(this_11,"EAX");
      FUN_0041b4c0(this_12,uVar2);
      FUN_0041b5f0(extraout_ECX_08);
      FUN_0041b540(this_13,"EBX");
      FUN_0041b4c0(this_14,uVar4);
      FUN_0041b5f0(extraout_ECX_09);
      FUN_0041b540(this_15,"ECX");
      FUN_0041b4c0(param_1,uVar6);
      FUN_0041b5f0(extraout_ECX_10);
      FUN_0041b540(this_16,"EDX");
      FUN_0041b4c0(this_17,uVar3);
      FUN_0041b5f0(extraout_ECX_11);
      FUN_0041b730(extraout_ECX_12);
      local_8 = local_8 + 1;
    } while (local_8 <= local_c);
  }
  FUN_0041b750(param_1,"CPU");
  return;
}

// ===== 0x41bf30  FUN_0041bf30  (356 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __cdecl FUN_0041bf30(int *param_1)

{
  uint uVar1;
  BOOL BVar2;
  int extraout_ECX;
  int *extraout_ECX_00;
  int iVar3;
  void *this;
  void *extraout_ECX_01;
  void *this_00;
  void *this_01;
  void *extraout_ECX_02;
  int extraout_ECX_03;
  int *extraout_ECX_04;
  void *this_02;
  void *extraout_ECX_05;
  void *this_03;
  void *this_04;
  void *extraout_ECX_06;
  int extraout_ECX_07;
  int *extraout_ECX_08;
  void *this_05;
  void *this_06;
  void *extraout_ECX_09;
  void *this_07;
  void *this_08;
  void *extraout_ECX_10;
  void *this_09;
  void *extraout_ECX_11;
  _OSVERSIONINFOA *p_Var4;
  uint unaff_retaddr;
  _OSVERSIONINFOA local_b0;
  ushort local_18;
  byte local_16;
  uint local_c;
  
  local_c = DAT_512dfc ^ unaff_retaddr;
  FUN_0041b710(param_1,"OSVersion");
  FUN_0041b630(extraout_ECX);
  FUN_0041b600(extraout_ECX_00);
  p_Var4 = &local_b0;
  for (iVar3 = 0x27; iVar3 != 0; iVar3 = iVar3 + -1) {
    p_Var4->dwOSVersionInfoSize = 0;
    p_Var4 = (_OSVERSIONINFOA *)&p_Var4->dwMajorVersion;
  }
  local_b0.dwOSVersionInfoSize = 0x9c;
  uVar1 = GetVersionExA(&local_b0);
  if (uVar1 == 0) {
    local_b0.dwOSVersionInfoSize = 0x94;
    BVar2 = GetVersionExA(&local_b0);
    if (BVar2 == 0) goto LAB_0041c077;
  }
  FUN_0041b540(param_1,"Major");
  FUN_0041b4c0(this,local_b0.dwMajorVersion);
  FUN_0041b5f0(extraout_ECX_01);
  FUN_0041b540(this_00,"Minor");
  FUN_0041b4c0(this_01,local_b0.dwMinorVersion);
  FUN_0041b5f0(extraout_ECX_02);
  FUN_0041b630(extraout_ECX_03);
  FUN_0041b600(extraout_ECX_04);
  FUN_0041b540(this_02,"Buildnumber");
  FUN_0041b4c0(param_1,local_b0.dwBuildNumber);
  FUN_0041b5f0(extraout_ECX_05);
  FUN_0041b540(this_03,"CSDVersion");
  FUN_0041b490(this_04,local_b0.szCSDVersion);
  FUN_0041b5f0(extraout_ECX_06);
  FUN_0041b630(extraout_ECX_07);
  FUN_0041b600(extraout_ECX_08);
  FUN_0041b540(this_05,"VersionExSupported");
  FUN_0041b4c0(this_06,uVar1);
  FUN_0041b5f0(extraout_ECX_09);
  if (uVar1 != 0) {
    FUN_0041b540(this_07,"ProductType");
    FUN_0041b4c0(this_08,(uint)local_16);
    FUN_0041b5f0(extraout_ECX_10);
    FUN_0041b540(this_09,"SuiteMask");
    FUN_0041b4c0(param_1,(uint)local_18);
    FUN_0041b5f0(extraout_ECX_11);
  }
LAB_0041c077:
  FUN_0041b730(param_1);
  return;
}

// ===== 0x41c0a0  FUN_0041c0a0  (287 байт)
void __cdecl FUN_0041c0a0(void *param_1)

{
  int extraout_ECX;
  int *extraout_ECX_00;
  int iVar1;
  void *extraout_ECX_01;
  int extraout_ECX_02;
  int *extraout_ECX_03;
  void *this;
  void *this_00;
  void *extraout_ECX_04;
  void *this_01;
  void *this_02;
  void *extraout_ECX_05;
  int extraout_ECX_06;
  int *extraout_ECX_07;
  void *this_03;
  void *extraout_ECX_08;
  void *this_04;
  void *this_05;
  void *extraout_ECX_09;
  int extraout_ECX_10;
  int *extraout_ECX_11;
  void *this_06;
  void *this_07;
  void *extraout_ECX_12;
  void *this_08;
  void *extraout_ECX_13;
  int *extraout_ECX_14;
  _MEMORYSTATUS *p_Var2;
  _MEMORYSTATUS local_20;
  
  FUN_0041b710(param_1,"Memory");
  FUN_0041b630(extraout_ECX);
  FUN_0041b600(extraout_ECX_00);
  p_Var2 = &local_20;
  for (iVar1 = 8; iVar1 != 0; iVar1 = iVar1 + -1) {
    p_Var2->dwLength = 0;
    p_Var2 = (_MEMORYSTATUS *)&p_Var2->dwMemoryLoad;
  }
  local_20.dwLength = 0x20;
  GlobalMemoryStatus(&local_20);
  FUN_0041b540(param_1,"Load");
  FUN_0041b4c0(param_1,local_20.dwMemoryLoad);
  FUN_0041b5f0(extraout_ECX_01);
  FUN_0041b630(extraout_ECX_02);
  FUN_0041b600(extraout_ECX_03);
  FUN_0041b540(this,"Physical");
  FUN_0041b4c0(this_00,local_20.dwTotalPhys);
  FUN_0041b5f0(extraout_ECX_04);
  FUN_0041b540(this_01,"PhysicalAvail");
  FUN_0041b4c0(this_02,local_20.dwAvailPhys);
  FUN_0041b5f0(extraout_ECX_05);
  FUN_0041b630(extraout_ECX_06);
  FUN_0041b600(extraout_ECX_07);
  FUN_0041b540(this_03,"PageFile");
  FUN_0041b4c0(param_1,local_20.dwTotalPageFile);
  FUN_0041b5f0(extraout_ECX_08);
  FUN_0041b540(this_04,"PageFileAvail");
  FUN_0041b4c0(this_05,local_20.dwAvailPageFile);
  FUN_0041b5f0(extraout_ECX_09);
  FUN_0041b630(extraout_ECX_10);
  FUN_0041b600(extraout_ECX_11);
  FUN_0041b540(this_06,"Virtual");
  FUN_0041b4c0(this_07,local_20.dwTotalVirtual);
  FUN_0041b5f0(extraout_ECX_12);
  FUN_0041b540(this_08,"VirtualAvail");
  FUN_0041b4c0(param_1,local_20.dwAvailVirtual);
  FUN_0041b5f0(extraout_ECX_13);
  FUN_0041b730(extraout_ECX_14);
  return;
}

// ===== 0x41c1c0  FUN_0041c1c0  (134 байт)
void __cdecl FUN_0041c1c0(int *param_1)

{
  void *this;
  int *extraout_ECX;
  void *local_14;
  undefined1 *puStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  puStack_c = &DAT_4dcfb0;
  puStack_10 = &LAB_00480784;
  local_14 = ExceptionList;
  local_8 = 0;
  FUN_0041b780(param_1,"MachineInfo");
  FUN_0041b710(this,"Machineinfo");
  FUN_0041b6f0(extraout_ECX);
  FUN_0041bcf0(param_1);
  FUN_0041bf30(param_1);
  FUN_0041c0a0(param_1);
  FUN_0041b750(param_1,"Machineinfo");
  return;
}

// ===== 0x41c250  FUN_0041c250  (394 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __cdecl FUN_0041c250(int *param_1)

{
  SIZE_T SVar1;
  DWORD DVar2;
  int extraout_ECX;
  int *extraout_ECX_00;
  void *this;
  void *this_00;
  void *extraout_ECX_01;
  int extraout_ECX_02;
  int *extraout_ECX_03;
  void *this_01;
  void *this_02;
  void *extraout_ECX_04;
  int extraout_ECX_05;
  int *extraout_ECX_06;
  void *this_03;
  void *extraout_ECX_07;
  LPVOID lpAddress;
  int *piVar3;
  uint unaff_retaddr;
  CHAR local_16c [260];
  _MEMORY_BASIC_INFORMATION local_68;
  LPCVOID local_4c;
  LPCVOID local_48;
  _SYSTEM_INFO local_44;
  uint local_20;
  undefined1 *local_1c;
  void *local_14;
  undefined1 *puStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  puStack_c = &DAT_4dcfe8;
  puStack_10 = &LAB_00480784;
  local_14 = ExceptionList;
  local_20 = DAT_512dfc ^ unaff_retaddr;
  local_1c = &stack0xfffffe80;
  local_8 = 0;
  GetSystemInfo(&local_44);
  local_4c = local_44.lpMaximumApplicationAddress;
  lpAddress = local_44.lpMinimumApplicationAddress;
  while( true ) {
    if (local_4c <= lpAddress) {
      return;
    }
    local_48 = lpAddress;
    SVar1 = VirtualQuery(lpAddress,&local_68,0x1c);
    if (SVar1 == 0) break;
    if ((((local_68.State == 0x1000) || (local_68.State == 0x2000)) && (local_68.Type == 0x1000000))
       && (DVar2 = GetModuleFileNameA(local_68.BaseAddress,local_16c,0x104), DVar2 != 0)) {
      FUN_0041b710(param_1,"Module");
      FUN_0041b630(extraout_ECX);
      FUN_0041b600(extraout_ECX_00);
      FUN_0041b540(this,"BaseAddress");
      FUN_0041b4c0(this_00,(uint)local_68.BaseAddress);
      FUN_0041b5f0(extraout_ECX_01);
      FUN_0041b630(extraout_ECX_02);
      FUN_0041b600(extraout_ECX_03);
      FUN_0041b540(this_01,"File");
      FUN_0041b490(this_02,local_16c);
      FUN_0041b5f0(extraout_ECX_04);
      if (((short)*(int *)local_68.BaseAddress == 0x5a4d) &&
         (piVar3 = (int *)((int)local_68.BaseAddress +
                          ((HMODULE)((int)local_68.BaseAddress + 0x3c))->unused), *piVar3 == 0x4550)
         ) {
        FUN_0041b630(extraout_ECX_05);
        FUN_0041b600(extraout_ECX_06);
        FUN_0041b540(this_03,"TimeStamp");
        FUN_0041b4c0(param_1,piVar3[2]);
        FUN_0041b5f0(extraout_ECX_07);
      }
      FUN_0041b730(param_1);
    }
    DVar2 = local_68.RegionSize;
    if (local_68.RegionSize == 0) {
      DVar2 = local_44.dwAllocationGranularity;
    }
    lpAddress = (LPVOID)((int)lpAddress + DVar2);
  }
  return;
}

// ===== 0x41c3f0  FUN_0041c3f0  (740 байт)
void __cdecl FUN_0041c3f0(int *param_1,uint param_2,undefined4 *param_3)

{
  void *pvVar1;
  uint uVar2;
  void *this;
  void *this_00;
  void *extraout_ECX;
  void *this_01;
  void *this_02;
  void *this_03;
  int *extraout_ECX_00;
  char *pcVar3;
  char *pcVar4;
  ushort local_8;
  ushort local_6;
  ushort local_4;
  ushort local_2;
  
  FUN_0041b710(param_1,"UnhandledException");
  FUN_0041b540(this,"ExceptionCode");
  FUN_0041b4c0(this_00,param_2);
  FUN_0041b5f0(extraout_ECX);
  FUN_0041b540(this_01,"Version");
  Window::copyVersionWords((undefined4 *)&local_8);
  FUN_0041b570(param_1,(uint)local_8);
  FUN_0041b490(param_1,".");
  FUN_0041b570(this_02,(uint)local_6);
  FUN_0041b490(param_1,".");
  FUN_0041b570(this_03,(uint)local_4);
  FUN_0041b490(param_1,".");
  FUN_0041b570(param_1,(uint)local_2);
  FUN_0041b5f0(param_1);
  FUN_0041b6f0(extraout_ECX_00);
  if (param_2 < 0xc000008f) {
    if (param_2 == 0xc000008e) {
      pcVar4 = 
      "The thread tried to divide a floating-point value by a floating-point divisor of zero.";
      pcVar3 = "FltDivideByZero";
    }
    else if (param_2 < 0xc000001e) {
      if (param_2 == 0xc000001d) {
        pcVar4 = "The thread tried to execute an invalid instruction.";
        pcVar3 = "IllegalInstruction";
      }
      else if (param_2 < 0x80000005) {
        if (param_2 == 0x80000004) {
          pcVar4 = 
          "A trace trap or other single-instruction mechanism signaled that one instruction has been executed."
          ;
          pcVar3 = "SingleStep";
        }
        else if (param_2 == 0x80000002) {
          pcVar4 = 
          "The thread tried to read or write data that is misaligned on hardware that does not provide alignment. For example, 16-bit values must be aligned on 2-byte boundaries; 32-bit values on 4-byte boundaries, and so on."
          ;
          pcVar3 = "DatatypeMisalignment";
        }
        else {
          if (param_2 != 0x80000003) goto switchD_0041c557_caseD_c0000027;
          pcVar4 = "A breakpoint was encountered.";
          pcVar3 = "Breakpoint";
        }
      }
      else if (param_2 == 0xc0000005) {
        pcVar4 = 
        "The thread tried to read from or write to a virtual address for which it does not have the appropriate access."
        ;
        pcVar3 = "AccessViolation";
      }
      else {
        if (param_2 != 0xc0000006) goto switchD_0041c557_caseD_c0000027;
        pcVar4 = 
        "The thread tried to access a page that was not present, and the system was unable to load the page. For example, this exception might occur if a network connection is lost while running a program over the network."
        ;
        pcVar3 = "InPageError";
      }
    }
    else {
      switch(param_2) {
      case 0xc0000025:
        pcVar4 = "The thread tried to continue execution after a noncontinuable exception occurred."
        ;
        pcVar3 = "NoncontinuableException";
        break;
      case 0xc0000026:
        pcVar4 = 
        "An exception handler returned an invalid disposition to the exception dispatcher. Programmers using a high-level language such as C should never encounter this exception."
        ;
        pcVar3 = "InvalidDisposition";
        break;
      default:
        goto switchD_0041c557_caseD_c0000027;
      case 0xc000008c:
        pcVar4 = 
        "The thread tried to access an array element that is out of bounds and the underlying hardware supports bounds checking."
        ;
        pcVar3 = "ArrayBoundsExceeded";
        break;
      case 0xc000008d:
        pcVar4 = 
        "One of the operands in a floating-point operation is denormal. A denormal value is one that is too small to represent as a standard floating-point value."
        ;
        pcVar3 = "FltDenormalOperand";
      }
    }
  }
  else {
    switch(param_2) {
    case 0xc000008f:
      pcVar4 = 
      "The result of a floating-point operation cannot be represented exactly as a decimal fraction."
      ;
      pcVar3 = "FltInexactResult";
      break;
    case 0xc0000090:
      pcVar4 = "This exception represents any floating-point exception not included in this list.";
      pcVar3 = "FltInvalidOperation";
      break;
    case 0xc0000091:
      pcVar4 = 
      "The exponent of a floating-point operation is greater than the magnitude allowed by the corresponding type."
      ;
      pcVar3 = "FltOverflow";
      break;
    case 0xc0000092:
      pcVar4 = "The stack overflowed or underflowed as the result of a floating-point operation.";
      pcVar3 = "FltStackCheck";
      break;
    case 0xc0000093:
      pcVar4 = 
      "The exponent of a floating-point operation is less than the magnitude allowed by the corresponding type."
      ;
      pcVar3 = "FltUnderflow";
      break;
    case 0xc0000094:
      pcVar4 = "The thread tried to divide an integer value by an integer divisor of zero.";
      pcVar3 = "IntDivideByZero";
      break;
    case 0xc0000095:
      pcVar4 = 
      "The result of an integer operation caused a carry out of the most significant bit of the result."
      ;
      pcVar3 = "IntOverflow";
      break;
    case 0xc0000096:
      pcVar4 = 
      "The thread tried to execute an instruction whose operation is not allowed in the current machine mode."
      ;
      pcVar3 = "PrivInstruction";
      break;
    default:
      goto switchD_0041c557_caseD_c0000027;
    case 0xc00000fd:
      pcVar4 = "The thread used up its stack.";
      pcVar3 = "StackOverflow";
    }
  }
  FUN_0041ba80(param_1,pcVar3,pcVar4);
switchD_0041c557_caseD_c0000027:
  FUN_0041b7b0(param_1,(uint *)*param_3);
  FUN_0041b880(param_1,param_3[1]);
  FUN_0041c250(param_1);
  FUN_0041b780(param_1,"Bytes at EIP (if standard CS)");
  FUN_0041bad0(param_1,*(int *)(param_3[1] + 0xb8) - 0x40,0x80);
  FUN_0041b780(param_1,"Words at ESP (if standard SS)");
  pvVar1 = FUN_0041b650();
  uVar2 = ((int)pvVar1 - *(int *)(param_3[1] + 0xc4) >> 2) + 0x10;
  if (0x80 < uVar2) {
    uVar2 = 0x80;
  }
  FUN_0041bbe0(param_1,*(int *)(param_3[1] + 0xc4) - 0x40,uVar2);
  FUN_0041c1c0(param_1);
  FUN_0041b750(param_1,"UnhandledException");
  return;
}

// ===== 0x41c7f0  FUN_0041c7f0  (185 байт)
undefined4 __cdecl FUN_0041c7f0(uint param_1,undefined4 *param_2)

{
  HANDLE hFile;
  DWORD local_34;
  int local_30;
  HANDLE local_2c;
  int local_28;
  int local_24;
  undefined4 *local_20;
  undefined1 *local_1c;
  void *local_14;
  undefined1 *puStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  puStack_c = &DAT_4dda28;
  puStack_10 = &LAB_00480784;
  local_14 = ExceptionList;
  local_1c = &stack0xffffffc0;
  local_8 = 0;
  local_20 = param_2;
  FUN_0041b6d0(&local_28,&DAT_513e58);
  FUN_0041c3f0(&local_28,param_1,param_2);
  FUN_0041b670();
  hFile = CreateFileA(&DAT_517e58,0x40000000,0,(LPSECURITY_ATTRIBUTES)0x0,2,0x80,(HANDLE)0x0);
  local_30 = local_24;
  local_2c = hFile;
  WriteFile(hFile,&DAT_513e58,local_24 - 0x513e58,&local_34,(LPOVERLAPPED)0x0);
  CloseHandle(hFile);
  return 0;
}

// ===== 0x41c9a0  FUN_0041c9a0  (59 байт)
undefined4 __fastcall FUN_0041c9a0(int param_1)

{
  BOOL BVar1;
  int local_4;
  
  if (*(HANDLE *)(param_1 + 8) == (HANDLE)0xffffffff) {
    local_4 = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_4,&DAT_4ea018);
  }
  local_4 = param_1;
  BVar1 = CloseHandle(*(HANDLE *)(param_1 + 8));
  *(undefined4 *)(param_1 + 8) = 0xffffffff;
  return CONCAT31((int3)((uint)-(BVar1 + -1) >> 8),'\x01' - (BVar1 + -1 != 0));
}

// ===== 0x41c9e0  FUN_0041c9e0  (62 байт)
void __fastcall FUN_0041c9e0(undefined4 *param_1)

{
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004894eb;
  pvStack_10 = ExceptionList;
  *param_1 = &PTR_LAB_004dda34;
  local_8 = 1;
  FUN_0041c9a0((int)param_1);
  FUN_0041ca27();
  return;
}

// ===== 0x41ca1e  FUN_0041ca1e  (6 байт)
undefined * Catch_0041ca1e(void)

{
  return &DAT_41ca24;
}

// ===== 0x41ca27  FUN_0041ca27  (32 байт)
void FUN_0041ca27(void)

{
  int unaff_EBP;
  int unaff_ESI;
  
  *(undefined4 *)(unaff_EBP + -4) = 0xffffffff;
  FUN_00429ab0((undefined4 *)(unaff_ESI + 4));
  return;
}

// ===== 0x41ca50  FUN_0041ca50  (135 байт)
undefined4 * __thiscall FUN_0041ca50(void *this,LPCSTR param_1)

{
  HANDLE pvVar1;
  
  *(undefined ***)this = &PTR_LAB_004dda34;
  FUN_00429a90((undefined4 *)((int)this + 4));
  *(undefined4 *)((int)this + 8) = 0xffffffff;
  pvVar1 = CreateFileA(param_1,0x40000000,0,(LPSECURITY_ATTRIBUTES)0x0,2,0,(HANDLE)0x0);
  *(HANDLE *)((int)this + 8) = pvVar1;
  if (pvVar1 == (HANDLE)0xffffffff) {
    param_1 = (LPCSTR)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&param_1,&DAT_4f7fbc);
  }
  return this;
}

// ===== 0x41cae0  FUN_0041cae0  (30 байт)
undefined4 * __thiscall FUN_0041cae0(void *this,byte param_1)

{
  FUN_0041c9e0(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x41cb20  FUN_0041cb20  (30 байт)
undefined4 * __thiscall FUN_0041cb20(void *this,byte param_1)

{
  thunk_FUN_0041c9e0(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x41cb40  FUN_0041cb40  (5 байт)
void __fastcall thunk_FUN_0041c9e0(undefined4 *param_1)

{
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
  puStack_c = &LAB_004894eb;
  pvStack_10 = ExceptionList;
  *param_1 = &PTR_LAB_004dda34;
  uStack_8 = 1;
  FUN_0041c9a0((int)param_1);
  FUN_0041ca27();
  return;
}

// ===== 0x41cb50  FUN_0041cb50  (126 байт)
undefined4 * __thiscall FUN_0041cb50(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_0041ca50(this_00,(LPCSTR)*param_1);
    *this_00 = &PTR_FUN_004dda54;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x41cbd0  FUN_0041cbd0  (115 байт)
int * __cdecl FUN_0041cbd0(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int *local_10;
  
  piVar2 = FUN_0041cb50(&local_10,(undefined4 *)&stack0x00000008);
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

// ===== 0x41cc50  FUN_0041cc50  (459 байт)
void __cdecl FUN_0041cc50(uint *param_1,int param_2,uint *param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint *puVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint local_110 [64];
  uint local_10;
  uint local_c;
  uint local_8;
  uint local_4;
  
  uVar2 = *param_3;
  local_110[3] = *(int *)(param_2 + 0xc) + -0x67a8ecbf;
  uVar3 = param_3[1];
  uVar4 = param_3[2];
  uVar5 = param_3[3];
  puVar6 = local_110 + 3;
  uVar9 = 2;
  do {
    uVar8 = puVar6[-1];
    uVar7 = (uVar8 ^ puVar6[-3]) + (&DAT_4dda84)[uVar9 - 2 & 3];
    uVar7 = (uVar7 >> 4 ^ uVar7 * 0x10) & 0xf0f0f0f ^ uVar7 * 0x10 ^ uVar2;
    puVar6[1] = uVar7 >> 0x14 | uVar7 << 0xc;
    uVar7 = (&DAT_4dda84)[uVar9 - 1 & 3] + (*puVar6 ^ puVar6[-2]);
    uVar7 = (uVar7 >> 4 ^ uVar7 * 0x10) & 0xf0f0f0f ^ uVar7 * 0x10 ^ uVar3;
    puVar6[2] = uVar7 << 0x1b | uVar7 >> 5;
    uVar7 = (uVar8 ^ puVar6[-2] ^ puVar6[-3]) + (&DAT_4dda84)[uVar9 & 3];
    uVar7 = (uVar7 >> 4 ^ uVar7 * 0x10) & 0xf0f0f0f ^ uVar7 * 0x10 ^ uVar4;
    uVar8 = (*puVar6 ^ puVar6[-2] ^ uVar8) + (&DAT_4dda84)[uVar9 + 1 & 3];
    puVar6[3] = uVar7 >> 0xf | uVar7 << 0x11;
    uVar8 = (uVar8 >> 4 ^ uVar8 * 0x10) & 0xf0f0f0f ^ uVar8 * 0x10 ^ uVar5;
    puVar6[4] = uVar8 >> 0x1d | uVar8 << 3;
    iVar1 = uVar9 + 6;
    puVar6 = puVar6 + 4;
    uVar9 = uVar9 + 4;
  } while (iVar1 < 0x41);
  *param_1 = uVar2 ^ local_10;
  param_1[1] = param_3[1] ^ local_c;
  param_1[2] = param_3[2] ^ local_8;
  param_1[3] = param_3[3] ^ local_4;
  return;
}

// ===== 0x41ce20  FUN_0041ce20  (443 байт)
void __cdecl FUN_0041ce20(int *param_1,int param_2,uint *param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint *puVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint local_124;
  uint local_110 [64];
  int local_10;
  int local_c;
  int local_8;
  int local_4;
  
  uVar2 = param_3[1];
  uVar3 = param_3[2];
  uVar4 = *param_3;
  uVar5 = param_3[3];
  local_110[1] = *(uint *)(param_2 + 4) ^ uVar2;
  local_110[2] = *(uint *)(param_2 + 8) ^ uVar3;
  local_110[3] = *(uint *)(param_2 + 0xc) ^ uVar5;
  local_124 = 2;
  puVar7 = local_110 + 1;
  do {
    uVar6 = (puVar7[-1] << 0x14 | puVar7[-1] >> 0xc) ^ uVar4;
    uVar10 = ((uVar6 >> 4 ^ uVar6 << 4) & 0xf0f0f0f ^ uVar6 << 4) -
             (&DAT_4dda84)[local_124 - 2 & 3];
    uVar6 = (*puVar7 >> 0x1b | *puVar7 << 5) ^ uVar2;
    uVar8 = ((uVar6 >> 4 ^ uVar6 << 4) & 0xf0f0f0f ^ uVar6 << 4) -
            (&DAT_4dda84)[local_124 - 1 & 3];
    uVar6 = (puVar7[1] >> 0x11 | puVar7[1] << 0xf) ^ uVar3;
    uVar9 = (puVar7[2] << 0x1d | puVar7[2] >> 3) ^ uVar5;
    uVar6 = ((uVar6 >> 4 ^ uVar6 << 4) & 0xf0f0f0f ^ uVar6 << 4) - (&DAT_4dda84)[local_124 & 3] ^
            uVar10;
    uVar9 = ((uVar9 >> 4 ^ uVar9 << 4) & 0xf0f0f0f ^ uVar9 << 4) -
            (&DAT_4dda84)[local_124 + 1 & 3] ^ uVar8;
    puVar7[5] = uVar9;
    puVar7[4] = uVar6;
    puVar7[3] = uVar9 ^ uVar10;
    puVar7[6] = uVar6 ^ uVar8;
    iVar1 = local_124 + 6;
    puVar7 = puVar7 + 4;
    local_124 = local_124 + 4;
  } while (iVar1 < 0x41);
  *param_1 = local_10 + -0x1e51fadb;
  param_1[1] = local_c + -0x35ecabe2;
  param_1[2] = local_8 + -0x481757a2;
  param_1[3] = local_4 + 0x67a8ecbf;
  return;
}

// ===== 0x41cfe0  FUN_0041cfe0  (252 байт)
void __cdecl FUN_0041cfe0(uint *param_1,uint param_2,uint param_3)

{
  *param_1 = (param_3 >> 0xf | param_3 << 0x11) ^ (param_2 >> 0x13 | param_2 << 0xd) ^
             (param_2 << 0x1b | param_2 >> 5) ^ (param_2 >> 0x1b | param_2 << 5);
  param_1[1] = (param_3 << 0x1d | param_3 >> 3) ^ (param_2 << 0x12 | param_2 >> 0xe) ^
               (param_2 << 0x18 | param_2 >> 8) ^ (param_2 >> 0x1f | param_2 * 2);
  param_1[2] = (param_3 << 0x17 | param_3 >> 9) ^ (param_2 >> 0x11 | param_2 << 0xf) ^
               (param_2 >> 0x12 | param_2 << 0xe) ^ (param_2 >> 0x1d | param_2 * 8);
  param_1[3] = (param_3 >> 0x14 | param_3 << 0xc) ^ (param_2 >> 0x15 | param_2 << 0xb) ^
               (param_2 >> 0x19 | param_2 << 7) ^ (param_2 >> 0x1c | param_2 << 4);
  return;
}

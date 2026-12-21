// Прогресс игрока: состояния уровней (locked/playable/finished), награды
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x40c080–0x40dff3, функций: 27.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x40c080  UserData::loadProfile  (305 байт)  [medium: src/app/App_progress.cpp:7 — Путь в +0x28; флаг сброса очищает два контейнера; разбор через 0x40e470 и 0x40e4f0 с продолжением 0x40c1c7]
void __thiscall UserData::loadProfile(void *this,int *param_1,int *param_2)

{
  int iVar1;
  undefined1 *puVar2;
  int *piVar3;
  int *local_30;
  void *local_2c;
  int *local_28;
  int *local_24;
  int *local_20;
  int *local_1c;
  char local_15;
  undefined1 *local_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00496a50;
  pvStack_10 = ExceptionList;
  local_14 = &stack0xffffffc0;
  piVar3 = param_1;
  do {
    iVar1 = *piVar3;
    *(char *)((int)this + (0x28 - (int)param_1) + (int)piVar3) = (char)iVar1;
    piVar3 = (int *)((int)piVar3 + 1);
  } while ((char)iVar1 != '\0');
  local_15 = (char)param_2;
  local_2c = this;
  puVar2 = &stack0xffffffc0;
  if ((char)param_2 != '\0') {
    FUN_004044a0();
    FUN_004044a0();
    puVar2 = local_14;
  }
  local_14 = puVar2;
  (**(code **)(**(int **)((int)this + 0x24) + 0x14))();
  local_8._0_1_ = 1;
  local_8._1_3_ = 0;
  FUN_00418230(&local_24);
  local_8._0_1_ = 2;
  local_30 = this;
  piVar3 = (int *)FUN_0040e470(&local_30);
  piVar3 = (int *)*piVar3;
  local_8._0_1_ = 3;
  local_30 = piVar3;
  if (piVar3 != (int *)0x0) {
    (**(code **)*piVar3)();
  }
  local_8._0_1_ = 5;
  if (local_28 != (int *)0x0) {
    (**(code **)(*local_28 + 4))();
  }
  local_28 = (int *)0x0;
  (**(code **)(*local_24 + 0xc))();
  FUN_00417e60((int *)&local_20,local_1c,(void *)0x0);
  local_8._0_1_ = 6;
  (**(code **)(*local_24 + 0x10))();
  local_8._0_1_ = 5;
  if (local_20 != (int *)0x0) {
    (**(code **)(*local_20 + 4))();
  }
  local_20 = (int *)0x0;
  local_8._0_1_ = 2;
  if (piVar3 != (int *)0x0) {
    (**(code **)(*piVar3 + 4))();
  }
  local_8 = CONCAT31(local_8._1_3_,1);
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
    FUN_0040c1c7();
    return;
  }
  if ((char)param_2 == '\0') {
    local_8._0_1_ = 8;
    local_8._1_3_ = 0;
    piVar3 = (int *)(**(code **)(**(int **)((int)this + 0x24) + 0x28))();
    local_8 = CONCAT31(local_8._1_3_,9);
    if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar3)();
    }
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
    local_1c = (int *)*piVar3;
    local_8._0_1_ = 8;
    if (local_30 != (int *)0x0) {
      (**(code **)(*local_30 + 4))();
    }
    FUN_00418230(&param_1);
    local_8._0_1_ = 10;
    local_30 = this;
    piVar3 = (int *)FUN_0040e4f0(&local_30);
    piVar3 = (int *)*piVar3;
    local_8._0_1_ = 0xb;
    if (piVar3 != (int *)0x0) {
      (**(code **)*piVar3)();
    }
    local_8._0_1_ = 0xd;
    if (local_28 != (int *)0x0) {
      (**(code **)(*local_28 + 4))();
    }
    local_30 = (int *)&stack0xffffffa0;
    local_28 = (int *)0x0;
    (**(code **)(*param_1 + 0xc))();
    local_30 = (int *)&stack0xffffff98;
    FUN_00417e60((int *)&param_2,local_1c,(void *)0x0);
    local_30 = (int *)&stack0xffffff9c;
    local_8._0_1_ = 0xe;
    (**(code **)(*param_1 + 0x10))();
    local_8._0_1_ = 0xd;
    if (param_2 != (int *)0x0) {
      (**(code **)(*param_2 + 4))();
    }
    param_2 = (int *)0x0;
    local_8._0_1_ = 10;
    if (piVar3 != (int *)0x0) {
      (**(code **)(*piVar3 + 4))();
    }
    local_8 = CONCAT31(local_8._1_3_,8);
    if (param_1 != (int *)0x0) {
      (**(code **)(*param_1 + 4))();
      FUN_0040c301();
      return;
    }
  }
  local_8 = 0;
  if (local_15 != '\0') {
    (**(code **)(*(int *)this + 0x34))();
    if (param_2 != (int *)0x0) {
      (**(code **)(*param_2 + 4))();
    }
    param_2 = (int *)0x0;
  }
  local_8 = 0xffffffff;
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  return;
}

// ===== 0x40c1b1  FUN_0040c1b1  (19 байт)
undefined * Catch_0040c1b1(void)

{
  FUN_00435390("leveldata.xml");
  return &DAT_40c1c4;
}

// ===== 0x40c1c7  FUN_0040c1c7  (282 байт)
void FUN_0040c1c7(void)

{
  int iVar1;
  undefined4 *puVar2;
  int *piVar3;
  int unaff_EBP;
  int *unaff_EDI;
  
  *(undefined4 *)(unaff_EBP + -4) = 0;
  if (*(char *)(unaff_EBP + 0xc) == '\0') {
    iVar1 = *(int *)unaff_EDI[9];
    *(undefined1 *)(unaff_EBP + -4) = 8;
    piVar3 = (int *)(**(code **)(iVar1 + 0x28))();
    puVar2 = (undefined4 *)*piVar3;
    *(undefined1 *)(unaff_EBP + -4) = 9;
    if (puVar2 != (undefined4 *)0x0) {
      (**(code **)*puVar2)();
    }
    if (*(int **)(unaff_EBP + -0x18) != (int *)0x0) {
      (**(code **)(**(int **)(unaff_EBP + -0x18) + 4))();
    }
    *(int *)(unaff_EBP + -0x18) = *piVar3;
    *(undefined1 *)(unaff_EBP + -4) = 8;
    if (*(int **)(unaff_EBP + -0x2c) != (int *)0x0) {
      (**(code **)(**(int **)(unaff_EBP + -0x2c) + 4))();
    }
    FUN_00418230((undefined4 *)(unaff_EBP + 8));
    *(undefined1 *)(unaff_EBP + -4) = 10;
    *(int **)(unaff_EBP + -0x2c) = unaff_EDI;
    piVar3 = (int *)FUN_0040e4f0((undefined4 *)(unaff_EBP + -0x2c));
    piVar3 = (int *)*piVar3;
    *(undefined1 *)(unaff_EBP + -4) = 0xb;
    *(int **)(unaff_EBP + -0x30) = piVar3;
    if (piVar3 != (int *)0x0) {
      (**(code **)*piVar3)();
    }
    *(undefined1 *)(unaff_EBP + -4) = 0xd;
    if (*(int **)(unaff_EBP + -0x24) != (int *)0x0) {
      (**(code **)(**(int **)(unaff_EBP + -0x24) + 4))();
    }
    iVar1 = **(int **)(unaff_EBP + 8);
    *(undefined4 *)(unaff_EBP + -0x24) = 0;
    *(undefined1 **)(unaff_EBP + -0x2c) = &stack0xfffffff0;
    (**(code **)(iVar1 + 0xc))();
    *(undefined1 **)(unaff_EBP + -0x2c) = &stack0xffffffe8;
    FUN_00417e60((int *)(unaff_EBP + 0xc),*(int **)(unaff_EBP + -0x18),(void *)0x0);
    iVar1 = **(int **)(unaff_EBP + 8);
    *(undefined1 *)(unaff_EBP + -4) = 0xe;
    *(undefined1 **)(unaff_EBP + -0x2c) = &stack0xffffffec;
    (**(code **)(iVar1 + 0x10))();
    *(undefined1 *)(unaff_EBP + -4) = 0xd;
    if (*(int **)(unaff_EBP + 0xc) != (int *)0x0) {
      (**(code **)(**(int **)(unaff_EBP + 0xc) + 4))();
    }
    *(undefined4 *)(unaff_EBP + 0xc) = 0;
    *(undefined1 *)(unaff_EBP + -4) = 10;
    if (piVar3 != (int *)0x0) {
      (**(code **)(*piVar3 + 4))();
    }
    *(undefined1 *)(unaff_EBP + -4) = 8;
    if (*(int **)(unaff_EBP + 8) != (int *)0x0) {
      (**(code **)(**(int **)(unaff_EBP + 8) + 4))();
      FUN_0040c301();
      return;
    }
  }
  *(undefined4 *)(unaff_EBP + -4) = 0;
  if (*(char *)(unaff_EBP + -0x11) != '\0') {
    (**(code **)(*unaff_EDI + 0x34))();
    if (*(int **)(unaff_EBP + 0xc) != (int *)0x0) {
      (**(code **)(**(int **)(unaff_EBP + 0xc) + 4))();
    }
    *(undefined4 *)(unaff_EBP + 0xc) = 0;
  }
  *(undefined4 *)(unaff_EBP + -4) = 0xffffffff;
  if (*(int **)(unaff_EBP + -0x18) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_EBP + -0x18) + 4))();
  }
  return;
}

// ===== 0x40c2e1  FUN_0040c2e1  (29 байт)
undefined * Catch_0040c2e1(void)

{
  int unaff_EBP;
  
  *(undefined1 *)(unaff_EBP + -0x11) = 1;
  if (*(int **)(unaff_EBP + -0x18) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_EBP + -0x18) + 4))();
  }
  *(undefined4 *)(unaff_EBP + -0x18) = 0;
  return &DAT_40c2fe;
}

// ===== 0x40c301  FUN_0040c301  (76 байт)
void FUN_0040c301(void)

{
  int unaff_EBP;
  int *unaff_EDI;
  
  *(undefined4 *)(unaff_EBP + -4) = 0;
  if (*(char *)(unaff_EBP + -0x11) != '\0') {
    (**(code **)(*unaff_EDI + 0x34))(unaff_EBP + 0xc);
    if (*(int **)(unaff_EBP + 0xc) != (int *)0x0) {
      (**(code **)(**(int **)(unaff_EBP + 0xc) + 4))();
    }
    *(undefined4 *)(unaff_EBP + 0xc) = 0;
  }
  *(undefined4 *)(unaff_EBP + -4) = 0xffffffff;
  if (*(int **)(unaff_EBP + -0x18) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_EBP + -0x18) + 4))();
  }
  return;
}

// ===== 0x40c350  UserData::writeXml  (724 байт)  [high: src/app/App_progress.cpp:277 — После 0x40c6d0 пишет userdata и level через XML writer; name/state/score/quota]
void __fastcall UserData::writeXml(void *param_1)

{
  int *piVar1;
  wchar_t *pwVar2;
  int **ppiVar3;
  short *psVar4;
  undefined4 local_1c;
  int *local_18;
  undefined1 *local_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004960d7;
  pvStack_10 = ExceptionList;
  local_14 = &stack0xffffffcc;
  UserData::updateSetAwards(param_1,&local_1c);
  local_8 = 1;
  psVar4 = (short *)((int)param_1 + 0x28);
  ppiVar3 = &local_18;
  (**(code **)(**(int **)((int)param_1 + 0x24) + 0x2c))();
  local_8 = CONCAT31(local_8._1_3_,3);
  FUN_00417270(local_18);
  FUN_004172c0(local_18,1,0);
  FUN_004173e0(local_18,L"userdata");
  FUN_004174b0(local_18);
  for (piVar1 = *(int **)((int)param_1 + 0x18); piVar1 != *(int **)((int)param_1 + 0x1c);
      piVar1 = piVar1 + 1) {
    FUN_004171a0(local_18);
    FUN_004173e0(local_18,(short *)&DAT_4e71dc);
    FUN_004176c0(local_18,L"name",*(undefined4 **)(*piVar1 + 4));
    switch(*(undefined4 *)(*piVar1 + 0x1c)) {
    case 0:
      pwVar2 = L"illegal";
      break;
    case 1:
      pwVar2 = L"locked";
      break;
    case 2:
      pwVar2 = L"playable";
      break;
    case 3:
      pwVar2 = L"finished";
      break;
    case 4:
      pwVar2 = L"bronze";
      break;
    case 5:
      pwVar2 = L"silver";
      break;
    case 6:
      pwVar2 = L"gold";
      break;
    default:
      goto switchD_0040c464_default;
    }
    FUN_00417750(local_18,L"state",pwVar2);
switchD_0040c464_default:
    FUN_00417460(local_18);
  }
  piVar1 = *(int **)((int)param_1 + 8);
  do {
    if (piVar1 == *(int **)((int)param_1 + 0xc)) {
      FUN_00417580(local_18,L"userdata");
      FUN_0040c63e();
      return;
    }
    FUN_004171a0(local_18);
    FUN_004173e0(local_18,L"level");
    FUN_004176c0(local_18,L"name",*(undefined4 **)(*piVar1 + 4));
    switch(*(undefined4 *)(*piVar1 + 0xc)) {
    case 0:
      pwVar2 = L"illegal";
      break;
    case 1:
      pwVar2 = L"locked";
      break;
    case 2:
      pwVar2 = L"playable";
      break;
    case 3:
      pwVar2 = L"finished";
      break;
    case 4:
      pwVar2 = L"perfect";
      break;
    default:
      goto switchD_0040c55a_default;
    }
    FUN_00417750(local_18,L"state",pwVar2);
switchD_0040c55a_default:
    FUN_004178a0(local_18,L"score",*(int *)(*piVar1 + 0x14),(int *)ppiVar3,psVar4);
    FUN_004178a0(local_18,L"quota",*(int *)(*piVar1 + 0x18),(int *)ppiVar3,psVar4);
    FUN_00417460(local_18);
    piVar1 = piVar1 + 1;
  } while( true );
}

// ===== 0x40c624  FUN_0040c624  (21 байт)
undefined * Catch_0040c624(void)

{
  int unaff_EBP;
  
  FUN_00435330(*(int *)(unaff_EBP + -0x20) + 0x28);
  return &DAT_40c639;
}

// ===== 0x40c63e  FUN_0040c63e  (95 байт)
int * FUN_0040c63e(void)

{
  undefined4 *puVar1;
  int *piVar2;
  int *piVar3;
  uint unaff_EBX;
  int unaff_EBP;
  
  puVar1 = *(undefined4 **)(unaff_EBP + -0x18);
  piVar2 = *(int **)(unaff_EBP + 8);
  *(undefined4 *)(unaff_EBP + -4) = 2;
  *piVar2 = (int)puVar1;
  piVar3 = (int *)0x0;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
    piVar3 = *(int **)(unaff_EBP + -0x18);
  }
  *(uint *)(unaff_EBP + -0x1c) = *(uint *)(unaff_EBP + -0x1c) | unaff_EBX;
  *(char *)(unaff_EBP + -4) = (char)unaff_EBX;
  if (*(int **)(unaff_EBP + -0x14) != (int *)0x0) {
    (**(code **)(**(int **)(unaff_EBP + -0x14) + 4))();
    piVar3 = *(int **)(unaff_EBP + -0x18);
  }
  *(undefined4 *)(unaff_EBP + -0x14) = 0;
  *(undefined1 *)(unaff_EBP + -4) = 0;
  if (piVar3 != (int *)0x0) {
    (**(code **)(*piVar3 + 4))();
  }
  return piVar2;
}

// ===== 0x40c6d0  UserData::updateSetAwards  (583 байт)  [medium: src/app/App_progress.cpp:421 — По вызову 0x40c350 обходит наборы с индекса 1 и сравнивает состояния 4/5/6; счётчики в выводе Ghidra искажены]
undefined4 * __thiscall UserData::updateSetAwards(void *this,undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  bool bVar3;
  void **ppvVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  int iVar8;
  int *piVar9;
  undefined4 *puStackY_3c;
  int local_24;
  int *local_20;
  int local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined1 *local_10;
  
  piVar7 = (int *)0x0;
  local_14 = 0;
  bVar3 = false;
  local_20 = (int *)0x0;
  piVar9 = (int *)(*(int *)((int)this + 0x18) + 4);
  ppvVar4 = &pvStack_c;
  if (piVar9 != *(int **)((int)this + 0x1c)) {
    do {
      iVar1 = *piVar9;
      iVar6 = 0;
      if (*(int *)(iVar1 + 0x1c) != 0) {
        local_24 = 0;
        local_1c = 0;
        if (*(int *)(iVar1 + 0x1c) == 1) {
          if (bVar3) {
            puStackY_3c = *(undefined4 **)(iVar1 + 4);
            local_10 = (undefined1 *)&puStackY_3c;
            (**(code **)(*(int *)this + 0x24))();
          }
        }
        else {
          iVar8 = *(int *)(iVar1 + 0x10);
          if (iVar8 == *(int *)(iVar1 + 0x14)) {
LAB_0040c7af:
            if (*(int *)(*piVar9 + 0x1c) != 6) {
              local_10 = (undefined1 *)&puStackY_3c;
              puStackY_3c = *(undefined4 **)(*piVar9 + 4);
              (**(code **)(*(int *)this + 0x24))();
              iVar1 = *piVar9;
              puVar2 = *(undefined4 **)(iVar1 + 4);
              if (puVar2 != (undefined4 *)0x0) {
                (**(code **)*puVar2)();
              }
              if (local_20 != (int *)0x0) {
                (**(code **)(*local_20 + 4))();
              }
              local_20 = *(int **)(iVar1 + 4);
            }
          }
          else {
            do {
              local_10 = &stack0xffffffc8;
              puStackY_3c = &local_18;
              (**(code **)(*(int *)this + 0x10))();
              iVar1 = local_20[3];
              iVar5 = local_24 + 1;
              if (iVar1 != 0) {
                if (iVar1 != 3) {
                  if (iVar1 != 4) goto LAB_0040c780;
                  iVar6 = iVar6 + 1;
                }
                iVar5 = local_24 + 2;
              }
LAB_0040c780:
              local_24 = iVar5;
              (**(code **)(*local_20 + 4))();
              iVar8 = iVar8 + 4;
              local_18 = 0;
            } while (iVar8 != *(int *)(*piVar9 + 0x14));
            if (local_1c == local_24) {
              if (iVar6 == local_24) goto LAB_0040c7af;
              iVar1 = *piVar9;
              if (iVar6 < local_24 + -1) {
                if (iVar6 < local_24 + -2) {
                  if (*(int *)(iVar1 + 0x1c) == 2) {
                    local_10 = (undefined1 *)&puStackY_3c;
                    puStackY_3c = *(undefined4 **)(iVar1 + 4);
                    (**(code **)(*(int *)this + 0x24))();
                    goto LAB_0040c8ef;
                  }
                }
                else if (*(int *)(iVar1 + 0x1c) != 4) {
                  puStackY_3c = *(undefined4 **)(iVar1 + 4);
                  local_10 = (undefined1 *)&puStackY_3c;
                  (**(code **)(*(int *)this + 0x24))();
LAB_0040c8ef:
                  puStackY_3c = (undefined4 *)0x40c8fe;
                  RefSlot::assignRetaining(&local_20,(int *)(*piVar9 + 4));
                }
              }
              else if (*(int *)(iVar1 + 0x1c) != 5) {
                puStackY_3c = *(undefined4 **)(iVar1 + 4);
                local_10 = (undefined1 *)&puStackY_3c;
                (**(code **)(*(int *)this + 0x24))();
                iVar1 = *piVar9;
                puVar2 = *(undefined4 **)(iVar1 + 4);
                if (puVar2 != (undefined4 *)0x0) {
                  (**(code **)*puVar2)();
                }
                if (local_20 != (int *)0x0) {
                  (**(code **)(*local_20 + 4))();
                }
                local_20 = *(int **)(iVar1 + 4);
              }
            }
          }
          piVar7 = local_20;
          if (local_24 <= local_1c * 2) {
            bVar3 = true;
            goto LAB_0040c811;
          }
        }
        bVar3 = false;
      }
LAB_0040c811:
      piVar9 = piVar9 + 1;
      ppvVar4 = ExceptionList;
    } while (piVar9 != *(int **)((int)this + 0x1c));
  }
  *param_1 = piVar7;
  if (piVar7 != (int *)0x0) {
    (**(code **)*piVar7)();
  }
  local_14 = 1;
  if (piVar7 != (int *)0x0) {
    (**(code **)(*piVar7 + 4))();
  }
  return param_1;
}

// ===== 0x40c920  UserData::createAndLoad  (170 байт)  [high: src/app/App_progress.cpp:562 — 0x40eb00 передаёт userdata.ngh; 0x40e580 и виртуальный +0x30 с флагом 0]
int * __cdecl UserData::createAndLoad(int *param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  int *local_18;
  
  piVar1 = (int *)UserData::allocate(&param_2);
  piVar1 = (int *)*piVar1;
  local_4._0_1_ = 2;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  (**(code **)(*piVar1 + 0x30))(param_3,0);
  *param_1 = (int)piVar1;
  (**(code **)*piVar1)();
  (**(code **)(*piVar1 + 4))();
  return param_1;
}

// ===== 0x40c9d0  FUN_0040c9d0  (110 байт)
undefined4 * FUN_0040c9d0(undefined4 *param_1,undefined4 *param_2)

{
  
  *param_1 = &PTR_LAB_004e710c;
  param_1[1] = 0;
  param_1[2] = 0;
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
  }
  if ((int *)param_1[1] != (int *)0x0) {
    (**(code **)(*(int *)param_1[1] + 4))();
  }
  param_1[1] = param_2;
  return param_1;
}

// ===== 0x40ca40  UserDataXml::applyElement  (1752 байт)  [medium: src/app/App_progress.cpp:603 — Читает только существующий level через +0x10; state/score/reachable/quota/minquota/time; нет создания через 0x40d9a0]
/* WARNING: Removing unreachable block (ram,0x0040cf56) */
/* WARNING: Removing unreachable block (ram,0x0040cfef) */

void __thiscall UserDataXml::applyElement(void *this,undefined4 *param_1,int *param_2)

{
  bool bVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  int *unaff_EBX;
  int *unaff_EBP;
  int *unaff_ESI;
  undefined4 *unaff_EDI;
  int **ppiVar8;
  undefined4 *puVar9;
  int **ppiVar10;
  int *piStack_30;
  int *piStack_2c;
  int *piStack_28;
  undefined1 *puStack_24;
  int *piStack_20;
  int *piStack_1c;
  int *local_18;
  int *local_14;
  undefined1 *puStack_10;
  
  local_14 = (int *)&stack0xffffffb8;
  bVar1 = FUN_00413840(param_1,(ushort *)&DAT_4e71dc);
  if (bVar1) {
    local_14 = (int *)&stack0xffffffbc;
    ppiVar10 = &local_18;
    puVar9 = STR_name;
    piVar2 = (int *)(**(code **)(*param_2 + 0x14))();
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    if (*(int **)((int)this + 8) != (int *)0x0) {
      (**(code **)(**(int **)((int)this + 8) + 4))();
    }
    *(int *)((int)this + 8) = *piVar2;
    local_c._0_1_ = 1;
    if (piStack_20 != (int *)0x0) {
      (**(code **)(*piStack_20 + 4))();
    }
    FUN_00413f70((int *)&piStack_30,L"nextset");
    piStack_1c = (int *)&stack0xffffffb4;
    (**(code **)(*param_2 + 0x14))();
    local_14._0_1_ = 5;
    if (unaff_EBP != (int *)0x0) {
      (**(code **)(*unaff_EBP + 4))();
    }
    FUN_00413f70((int *)&stack0xffffffc0,L"state");
    puStack_24 = &stack0xffffffac;
    local_14 = (int *)CONCAT31(local_14._1_3_,6);
    (**(code **)(*param_2 + 0x14))();
    piStack_1c = (int *)CONCAT31(piStack_1c._1_3_,8);
    if (ppiVar10 != (int **)0x0) {
      (*(code *)(*ppiVar10)[1])();
    }
    if (puVar9 != (undefined4 *)0x0) {
      piStack_2c = (int *)&stack0xffffffa0;
      bVar1 = FUN_00413840(puVar9,(ushort *)L"locked");
      if (!bVar1) {
        piStack_2c = (int *)&stack0xffffffa0;
        bVar1 = FUN_00413840(puVar9,(ushort *)L"playable");
        if (!bVar1) {
          piStack_2c = (int *)&stack0xffffffa0;
          bVar1 = FUN_00413840(puVar9,(ushort *)L"finished");
          if (!bVar1) {
            piStack_2c = (int *)&stack0xffffffa0;
            bVar1 = FUN_00413840(puVar9,(ushort *)L"bronze");
            if (!bVar1) {
              piStack_2c = (int *)&stack0xffffffa0;
              bVar1 = FUN_00413840(puVar9,(ushort *)L"silver");
              if (!bVar1) {
                piStack_2c = (int *)&stack0xffffffa0;
                FUN_00413840(puVar9,(ushort *)L"gold");
              }
            }
          }
        }
      }
    }
    piStack_2c = (int *)&stack0xffffffa0;
    (**(code **)(**(int **)((int)this + 4) + 0x24))();
    local_4._0_1_ = 5;
    local_18 = piStack_1c;
    if (piStack_2c != (int *)0x0) {
      (**(code **)(*piStack_2c + 4))();
      local_18 = piStack_1c;
    }
  }
  else {
    local_14 = (int *)&stack0xffffffb8;
    bVar1 = FUN_00413840(param_1,(ushort *)L"level");
    if (!bVar1) {
      return;
    }
    local_14 = (int *)&stack0xffffffbc;
    (**(code **)(*param_2 + 0x14))();
    piStack_1c = (int *)&stack0xffffffb4;
    (**(code **)(**(int **)((int)this + 4) + 0x10))();
    local_4._0_1_ = 10;
    if (piStack_2c != (int *)0x0) {
      piVar2 = FUN_00413f70((int *)&puStack_24,L"state");
      piVar2 = (int *)*piVar2;
      local_14 = (int *)&stack0xffffffbc;
      ppiVar10 = &piStack_28;
      (**(code **)(*param_2 + 0x14))();
      if (piStack_2c != (int *)0x0) {
        (**(code **)(*piStack_2c + 4))();
      }
      piStack_2c = (int *)0x0;
      if (piStack_30 != (int *)0x0) {
        piStack_1c = (int *)&stack0xffffffb0;
        bVar1 = FUN_00413840(piStack_30,(ushort *)L"locked");
        if (bVar1) {
          unaff_EBX[3] = 1;
        }
        else {
          piStack_1c = (int *)&stack0xffffffb0;
          bVar1 = FUN_00413840(piStack_30,(ushort *)L"playable");
          if (bVar1) {
            unaff_EBX[3] = 2;
          }
          else {
            piStack_1c = (int *)&stack0xffffffb0;
            bVar1 = FUN_00413840(piStack_30,(ushort *)L"finished");
            if (bVar1) {
              unaff_EBX[3] = 3;
            }
            else {
              piStack_1c = (int *)&stack0xffffffb0;
              bVar1 = FUN_00413840(piStack_30,(ushort *)L"perfect");
              if (bVar1) {
                unaff_EBX[3] = 4;
              }
            }
          }
        }
      }
      piVar3 = FUN_00413f70((int *)&piStack_28,L"score");
      iVar7 = *piVar3;
      piStack_1c = (int *)&stack0xffffffb4;
      piVar3 = (int *)&stack0xffffffc8;
      (**(code **)(*param_2 + 0x14))();
      local_14 = (int *)CONCAT31(local_14._1_3_,0x10);
      if (piStack_30 != (int *)0x0) {
        (**(code **)(*piStack_30 + 4))();
      }
      piStack_30 = (int *)0x0;
      if (unaff_EDI != (undefined4 *)0x0) {
        puStack_24 = &stack0xffffffac;
        iVar4 = FUN_004139f0(unaff_EDI);
        unaff_ESI[5] = iVar4;
      }
      piVar5 = FUN_00413f70((int *)&puStack_24,L"reachable");
      iVar4 = *piVar5;
      piStack_20 = (int *)&stack0xffffffac;
      ppiVar8 = &piStack_2c;
      local_14 = (int *)CONCAT31(local_14._1_3_,0x11);
      piVar5 = (int *)(**(code **)(*param_2 + 0x14))();
      piStack_1c = (int *)CONCAT31(piStack_1c._1_3_,0x12);
      if ((undefined4 *)*piVar5 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar5)();
      }
      if (ppiVar10 != (int **)0x0) {
        (*(code *)(*ppiVar10)[1])();
      }
      puVar9 = (undefined4 *)*piVar5;
      piStack_1c._0_1_ = 0x11;
      if (unaff_EBX != (int *)0x0) {
        (**(code **)(*unaff_EBX + 4))();
      }
      piStack_1c = (int *)CONCAT31(piStack_1c._1_3_,0x10);
      if (piStack_2c != (int *)0x0) {
        (**(code **)(*piStack_2c + 4))();
      }
      if (puVar9 != (undefined4 *)0x0) {
        piStack_28 = (int *)&stack0xffffffa4;
        iVar6 = FUN_004139f0(puVar9);
        piVar2[4] = iVar6;
      }
      FUN_00413f70((int *)&piStack_2c,L"quota");
      piStack_28 = (int *)&stack0xffffffa4;
      piStack_1c = (int *)CONCAT31(piStack_1c._1_3_,0x13);
      piVar5 = (int *)(**(code **)(*param_2 + 0x14))();
      puStack_24 = (undefined1 *)CONCAT31(puStack_24._1_3_,0x14);
      if ((undefined4 *)*piVar5 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar5)();
      }
      if (piVar3 != (int *)0x0) {
        (**(code **)(*piVar3 + 4))();
      }
      puVar9 = (undefined4 *)*piVar5;
      puStack_24._0_1_ = 0x13;
      if (unaff_ESI != (int *)0x0) {
        (**(code **)(*unaff_ESI + 4))();
      }
      puStack_24._0_1_ = 0x10;
      if (puVar9 != (undefined4 *)0x0) {
        piStack_30 = (int *)&stack0xffffff9c;
        iVar6 = FUN_004139f0(puVar9);
        *(int *)(iVar7 + 0x18) = iVar6;
      }
      FUN_00413f70((int *)&stack0xffffffcc,L"minquota");
      piStack_30 = (int *)&stack0xffffff9c;
      puStack_24 = (undefined1 *)CONCAT31(puStack_24._1_3_,0x15);
      piVar3 = (int *)(**(code **)(*param_2 + 0x14))();
      piStack_2c = (int *)CONCAT31(piStack_2c._1_3_,0x16);
      if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar3)();
      }
      if (ppiVar8 != (int **)0x0) {
        (*(code *)(*ppiVar8)[1])();
      }
      puVar9 = (undefined4 *)*piVar3;
      piStack_2c._0_1_ = 0x15;
      if (piVar2 != (int *)0x0) {
        (**(code **)(*piVar2 + 4))();
      }
      piStack_2c._0_1_ = 0x10;
      if (puVar9 != (undefined4 *)0x0) {
        iVar7 = FUN_004139f0(puVar9);
        *(int *)(iVar4 + 0x1c) = iVar7;
      }
      FUN_00413f70((int *)&stack0xffffffc4,L"time");
      piStack_2c = (int *)CONCAT31(piStack_2c._1_3_,0x17);
      piVar2 = (int *)(**(code **)(*param_2 + 0x14))(&stack0xffffffbc);
      if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar2)();
      }
      if (piStack_30 != (int *)0x0) {
        (**(code **)(*piStack_30 + 4))();
      }
      piStack_30 = (int *)*piVar2;
      local_4._0_1_ = 0x17;
      if (piStack_1c != (int *)0x0) {
        (**(code **)(*piStack_1c + 4))();
      }
      piStack_1c = (int *)0x0;
      if (local_14 != (int *)0x0) {
        (**(code **)(*local_14 + 4))();
      }
      if (piStack_30 != (int *)0x0) {
        puStack_10 = &stack0xffffffbc;
        iVar7 = FUN_004139f0(piStack_30);
        piStack_2c[8] = iVar7;
      }
      local_4._0_1_ = 0xd;
      if (piStack_30 != (int *)0x0) {
        (**(code **)(*piStack_30 + 4))();
      }
      piStack_30 = (int *)0x0;
      local_4._0_1_ = 10;
      if (piStack_28 != (int *)0x0) {
        (**(code **)(*piStack_28 + 4))();
      }
    }
    local_4._0_1_ = 9;
    if (piStack_2c != (int *)0x0) {
      (**(code **)(*piStack_2c + 4))();
    }
  }
  piStack_2c = (int *)0x0;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  return;
}

// ===== 0x40d120  FUN_0040d120  (74 байт)
void FUN_0040d120(undefined4 *param_1)

{
  undefined4 *unaff_ESI;
  
  FUN_0040c9d0(unaff_ESI,param_1);
  *unaff_ESI = &PTR_LAB_004e70e4;
  return;
}

// ===== 0x40d170  LevelDataXml::defineElement  (1988 байт)  [medium: src/app/App_progress.cpp:890 — Парсит nextset и level; если запись не найдена вызывает 0x40d9a0; state меняется только из нуля]
/* WARNING: Removing unreachable block (ram,0x0040d463) */

void __thiscall LevelDataXml::defineElement(void *this,undefined4 *param_1,int *param_2)

{
  bool bVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  int *piVar5;
  int iVar6;
  int *piVar7;
  int *piVar8;
  int *piVar9;
  int *unaff_EBX;
  int *unaff_EDI;
  undefined1 *puVar10;
  undefined4 *puVar11;
  undefined1 *puVar12;
  undefined1 *puVar13;
  int *piVar14;
  int **ppiVar15;
  int *piStack_30;
  int *piStack_2c;
  int *piStack_28;
  int *local_24;
  int *piStack_20;
  undefined1 *puStack_1c;
  int *local_18;
  int *local_14;
  undefined1 *puStack_10;
  
  local_14 = (int *)&stack0xffffffb8;
  bVar1 = FUN_00413840(param_1,(ushort *)&DAT_4e71dc);
  if (bVar1) {
    local_14 = (int *)&stack0xffffffbc;
    piVar9 = STR_name;
    piVar2 = (int *)(**(code **)(*param_2 + 0x14))();
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    if (*(int **)((int)this + 8) != (int *)0x0) {
      (**(code **)(**(int **)((int)this + 8) + 4))();
    }
    *(int *)((int)this + 8) = *piVar2;
    local_c._0_1_ = 1;
    if (piStack_20 != (int *)0x0) {
      (**(code **)(*piStack_20 + 4))();
    }
    FUN_00413f70((int *)&piStack_2c,L"nextset");
    puStack_1c = &stack0xffffffb4;
    (**(code **)(*param_2 + 0x14))();
    local_14._0_1_ = 5;
    if (unaff_EBX != (int *)0x0) {
      (**(code **)(*unaff_EBX + 4))();
    }
    FUN_00413f70((int *)&stack0xffffffc8,L"state");
    local_24 = (int *)&stack0xffffffac;
    local_14 = (int *)CONCAT31(local_14._1_3_,6);
    (**(code **)(*param_2 + 0x14))();
    puStack_1c = (undefined1 *)CONCAT31(puStack_1c._1_3_,8);
    if (unaff_EDI != (int *)0x0) {
      (**(code **)(*unaff_EDI + 4))();
    }
    if (piVar9 != (int *)0x0) {
      piStack_2c = (int *)&stack0xffffffa0;
      bVar1 = FUN_00413840(piVar9,(ushort *)L"locked");
      if (!bVar1) {
        piStack_2c = (int *)&stack0xffffffa0;
        bVar1 = FUN_00413840(piVar9,(ushort *)L"playable");
        if (!bVar1) {
          piStack_2c = (int *)&stack0xffffffa0;
          bVar1 = FUN_00413840(piVar9,(ushort *)L"finished");
          if (!bVar1) {
            piStack_2c = (int *)&stack0xffffffa0;
            bVar1 = FUN_00413840(piVar9,(ushort *)L"bronze");
            if (!bVar1) {
              piStack_2c = (int *)&stack0xffffffa0;
              bVar1 = FUN_00413840(piVar9,(ushort *)L"silver");
              if (!bVar1) {
                piStack_2c = (int *)&stack0xffffffa0;
                FUN_00413840(piVar9,(ushort *)L"gold");
              }
            }
          }
        }
      }
    }
    piStack_2c = (int *)&stack0xffffff9c;
    (**(code **)(**(int **)((int)this + 4) + 0x18))();
    local_4._0_1_ = 5;
    if (piStack_2c != (int *)0x0) {
      (**(code **)(*piStack_2c + 4))();
    }
    piStack_2c = (int *)0x0;
    if (piStack_30 != (int *)0x0) {
      (**(code **)(*piStack_30 + 4))();
    }
  }
  else {
    local_14 = (int *)&stack0xffffffb8;
    bVar1 = FUN_00413840(param_1,(ushort *)L"level");
    if (bVar1) {
      local_14 = (int *)&stack0xffffffbc;
      ppiVar15 = &local_24;
      piVar2 = STR_name;
      (**(code **)(*param_2 + 0x14))();
      puStack_1c = &stack0xffffffb4;
      piVar9 = (int *)&stack0xffffffc8;
      (**(code **)(**(int **)((int)this + 4) + 0x10))();
      local_14 = (int *)CONCAT31(local_14._1_3_,10);
      if (unaff_EDI == (int *)0x0) {
        piVar3 = (int *)LevelProgress::allocateZeroed();
        local_14._0_1_ = 0xb;
        piVar14 = piStack_2c;
        if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
          (*(code *)**(undefined4 **)*piVar3)();
          piVar14 = piStack_2c;
        }
        unaff_EDI = (int *)*piVar3;
        local_14 = (int *)CONCAT31(local_14._1_3_,10);
        if (piStack_28 != (int *)0x0) {
          (**(code **)(*piStack_28 + 4))();
        }
        if (unaff_EBX != (int *)0x0) {
          (**(code **)*unaff_EBX)();
        }
        piVar3 = (int *)unaff_EDI[1];
        if (piVar3 != (int *)0x0) {
          (**(code **)(*piVar3 + 4))();
        }
        unaff_EDI[1] = (int)unaff_EBX;
        piVar3 = *(int **)((int)this + 8);
        local_24 = (int *)&stack0xffffffa8;
        unaff_EBX = unaff_EDI;
        (**(code **)(**(int **)((int)this + 4) + 0x14))();
      }
      else {
        piVar3 = *(int **)((int)this + 8);
        local_24 = (int *)&stack0xffffffa8;
        (**(code **)(**(int **)((int)this + 4) + 0x1c))();
        piVar14 = piStack_2c;
      }
      piVar4 = FUN_00413f70((int *)&stack0xffffffc8,L"state");
      piVar4 = (int *)*piVar4;
      piStack_2c = (int *)&stack0xffffffa4;
      puVar13 = &stack0xffffffc0;
      puStack_1c = (undefined1 *)CONCAT31(puStack_1c._1_3_,0xc);
      (**(code **)(*param_2 + 0x14))();
      local_24 = (int *)CONCAT31(local_24._1_3_,0xe);
      if (unaff_EDI != (int *)0x0) {
        (**(code **)(*unaff_EDI + 4))();
      }
      if ((ppiVar15 != (int **)0x0) && (piVar9[3] == 0)) {
        bVar1 = FUN_00413840(ppiVar15,(ushort *)L"locked");
        if (bVar1) {
          piVar9[3] = 1;
        }
        else {
          bVar1 = FUN_00413840(ppiVar15,(ushort *)L"playable");
          if (bVar1) {
            piVar9[3] = 2;
          }
          else {
            bVar1 = FUN_00413840(ppiVar15,(ushort *)L"finished");
            if (bVar1) {
              piVar9[3] = 3;
            }
            else {
              bVar1 = FUN_00413840(ppiVar15,(ushort *)L"perfect");
              if (bVar1) {
                piVar9[3] = 4;
              }
            }
          }
        }
      }
      piVar5 = FUN_00413f70((int *)&stack0xffffffc4,L"score");
      piVar5 = (int *)*piVar5;
      puVar12 = &stack0xffffffb4;
      local_24 = (int *)CONCAT31(local_24._1_3_,0xf);
      (**(code **)(*param_2 + 0x14))();
      piStack_2c = (int *)CONCAT31(piStack_2c._1_3_,0x11);
      if (piVar2 != (int *)0x0) {
        (**(code **)(*piVar2 + 4))();
      }
      piVar2 = (int *)0x0;
      if (unaff_EBX != (int *)0x0) {
        iVar6 = FUN_004139f0(unaff_EBX);
        piVar3[5] = iVar6;
      }
      piVar7 = FUN_00413f70((int *)&stack0xffffffc4,L"reachable");
      piVar7 = (int *)*piVar7;
      puVar10 = &stack0xffffffc0;
      piStack_2c = (int *)CONCAT31(piStack_2c._1_3_,0x12);
      piVar8 = (int *)(**(code **)(*param_2 + 0x14))();
      if ((undefined4 *)*piVar8 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar8)();
      }
      if (piVar4 != (int *)0x0) {
        (**(code **)(*piVar4 + 4))();
      }
      puVar11 = (undefined4 *)*piVar8;
      if (ppiVar15 != (int **)0x0) {
        (*(code *)(*ppiVar15)[1])();
      }
      if (piVar2 != (int *)0x0) {
        (**(code **)(*piVar2 + 4))();
      }
      if (puVar11 != (undefined4 *)0x0) {
        iVar6 = FUN_004139f0(puVar11);
        *(int *)(puVar13 + 0x10) = iVar6;
      }
      FUN_00413f70((int *)&stack0xffffffbc,L"quota");
      piVar2 = (int *)(**(code **)(*param_2 + 0x14))();
      if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar2)();
      }
      if (piVar5 != (int *)0x0) {
        (**(code **)(*piVar5 + 4))();
      }
      puVar11 = (undefined4 *)*piVar2;
      if (piVar9 != (int *)0x0) {
        (**(code **)(*piVar9 + 4))();
      }
      if (piVar14 != (int *)0x0) {
        (**(code **)(*piVar14 + 4))();
      }
      if (puVar11 != (undefined4 *)0x0) {
        iVar6 = FUN_004139f0(puVar11);
        *(int *)(puVar12 + 0x18) = iVar6;
      }
      FUN_00413f70((int *)&stack0xffffffb4,L"minquota");
      piVar9 = (int *)(**(code **)(*param_2 + 0x14))();
      if ((undefined4 *)*piVar9 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar9)();
      }
      if (piVar7 != (int *)0x0) {
        (**(code **)(*piVar7 + 4))();
      }
      puVar11 = (undefined4 *)*piVar9;
      if (piVar3 != (int *)0x0) {
        (**(code **)(*piVar3 + 4))();
      }
      if (unaff_EBX != (int *)0x0) {
        (**(code **)(*unaff_EBX + 4))();
      }
      if (puVar11 != (undefined4 *)0x0) {
        iVar6 = FUN_004139f0(puVar11);
        *(int *)(puVar10 + 0x1c) = iVar6;
      }
      FUN_00413f70((int *)&stack0xffffffac,L"time");
      piVar9 = (int *)(**(code **)(*param_2 + 0x14))(&stack0xffffffa8);
      if ((undefined4 *)*piVar9 != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)*piVar9)();
      }
      if (piStack_2c != (int *)0x0) {
        (**(code **)(*piStack_2c + 4))();
      }
      piStack_2c = (int *)*piVar9;
      local_4._0_1_ = 0x18;
      if (local_18 != (int *)0x0) {
        (**(code **)(*local_18 + 4))();
      }
      local_18 = (int *)0x0;
      if (local_14 != (int *)0x0) {
        (**(code **)(*local_14 + 4))();
      }
      if (piStack_2c != (int *)0x0) {
        puStack_10 = &stack0xffffffbc;
        iVar6 = FUN_004139f0(piStack_2c);
        piStack_30[8] = iVar6;
      }
      local_4._0_1_ = 0xe;
      if (piStack_2c != (int *)0x0) {
        (**(code **)(*piStack_2c + 4))();
      }
      piStack_2c = (int *)0x0;
      local_4._0_1_ = 10;
      if (piStack_28 != (int *)0x0) {
        (**(code **)(*piStack_28 + 4))();
      }
      piStack_28 = (int *)0x0;
      local_4._0_1_ = 9;
      if (piStack_30 != (int *)0x0) {
        (**(code **)(*piStack_30 + 4))();
      }
      if (local_24 != (int *)0x0) {
        (**(code **)(*local_24 + 4))();
      }
    }
  }
  return;
}

// ===== 0x40d940  FUN_0040d940  (90 байт)
void FUN_0040d940(void)

{
  int iVar1;
  int *piVar2;
  int *unaff_EBX;
  int unaff_ESI;
  
  iVar1 = *(int *)(unaff_ESI + 4);
  if ((iVar1 != 0) &&
     ((uint)(*(int *)(unaff_ESI + 8) - iVar1 >> 2) < (uint)(*(int *)(unaff_ESI + 0xc) - iVar1 >> 2))
     ) {
    piVar2 = *(int **)(unaff_ESI + 8);
    FUN_00404960((void *)0x1,piVar2,unaff_EBX);
    *(int **)(unaff_ESI + 8) = piVar2 + 1;
    return;
  }
  FUN_0040de50(unaff_ESI,*(int **)(unaff_ESI + 8),(void *)0x1,unaff_EBX);
  return;
}

// ===== 0x40d9a0  LevelProgress::allocateZeroed  (68 байт)  [high: src/app/App_progress.cpp:1208 — Ветка отсутствующего уровня 0x40d170: 0x28 байт и vtable 0x4e7184; девять остальных слов обнулены]
void LevelProgress::allocateZeroed(void)

{
  undefined4 *puVar1;
  undefined4 *unaff_ESI;
  
  puVar1 = operator_new(0x28);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1[1] = 0;
    puVar1[2] = 0;
    puVar1[3] = 0;
    puVar1[4] = 0;
    puVar1[5] = 0;
    puVar1[6] = 0;
    puVar1[7] = 0;
    puVar1[8] = 0;
    *puVar1 = &PTR_FUN_004e7184;
    puVar1[9] = 0;
  }
  *unaff_ESI = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return;
}

// ===== 0x40d9f0  FUN_0040d9f0  (39 байт)
void __fastcall FUN_0040d9f0(void *param_1)

{
  *(int *)((int)param_1 + 0x20) = *(int *)((int)param_1 + 0x20) + -1;
  if ((*(int *)((int)param_1 + 0x20) == 0) && (param_1 != (void *)0x0)) {
    FUN_0040db20();
    _free(param_1);
  }
  return;
}

// ===== 0x40da20  FUN_0040da20  (39 байт)
void __fastcall FUN_0040da20(void *param_1)

{
  *(int *)((int)param_1 + 0x24) = *(int *)((int)param_1 + 0x24) + -1;
  if ((*(int *)((int)param_1 + 0x24) == 0) && (param_1 != (void *)0x0)) {
    FUN_0040e730();
    _free(param_1);
  }
  return;
}

// ===== 0x40da50  FUN_0040da50  (106 байт)
void FUN_0040da50(int param_1)

{
  
  FUN_004044a0();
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

// ===== 0x40dac0  FUN_0040dac0  (90 байт)
void FUN_0040dac0(int param_1)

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

// ===== 0x40db20  FUN_0040db20  (7 байт)
void FUN_0040db20(void)

{
  int in_EAX;
  
  FUN_0040da50(in_EAX);
  return;
}

// ===== 0x40db30  FUN_0040db30  (5 байт)
void thunk_FUN_004044a0(void)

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

// ===== 0x40db40  FUN_0040db40  (711 байт)
void FUN_0040db40(int param_1,int *param_2,void *param_3,int *param_4)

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
  puStack_c = &LAB_004969e8;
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
        piVar4 = FUN_0040e870(*(int **)(param_1 + 4),param_2,piVar3);
        FUN_0040e7c0(param_3,piVar4,(int *)&param_4);
        FUN_0040e870(param_2,*(int **)(param_1 + 8),piVar4 + (int)param_3);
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
          FUN_0040e610(param_1,param_2 + (int)param_3,param_2,piVar3);
          local_8 = CONCAT31(local_8._1_3_,3);
          FUN_0040e7c0((void *)((int)param_3 - ((int)*(int **)(param_1 + 8) - (int)param_2 >> 2)),
                       *(int **)(param_1 + 8),(int *)&param_4);
          iVar2 = *(int *)(param_1 + 8) + (int)param_3 * 4;
          *(int *)(param_1 + 8) = iVar2;
          piVar3 = (int *)(iVar2 + (int)param_3 * -4);
          local_8 = 0;
        }
        else {
          uVar5 = FUN_0040e610(param_1,piVar3,piVar3 + -(int)param_3,piVar3);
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

// ===== 0x40dce3  FUN_0040dce3  (35 байт)
void Catch_0040dce3(void)

{
  void *_Memory;
  int unaff_EBP;
  
  _Memory = *(void **)(unaff_EBP + -0x1c);
  FUN_00404760();
  _free(_Memory);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x40dd93  FUN_0040dd93  (34 байт)
void Catch_0040dd93(void)

{
  FUN_00404760();
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x40de50  FUN_0040de50  (711 байт)
void FUN_0040de50(int param_1,int *param_2,void *param_3,int *param_4)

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
  puStack_c = &LAB_004969c8;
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

// ===== 0x40dff3  FUN_0040dff3  (35 байт)
void Catch_0040dff3(void)

{
  void *_Memory;
  int unaff_EBP;
  
  _Memory = *(void **)(unaff_EBP + -0x1c);
  FUN_00404760();
  _free(_Memory);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// Загрузка tricks.xml, level.xml, объектов
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x436020–0x439fe0, функций: 78.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x436020  FUN_00436020  (68 байт)
void FUN_00436020(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x84))();
  return;
}

// ===== 0x436070  FUN_00436070  (65 байт)
void FUN_00436070(int *param_1)

{
  undefined1 local_14 [4];
  undefined1 *local_10;
  
  local_10 = local_14;
  (**(code **)(*param_1 + 0x70))();
  return;
}

// ===== 0x4360c0  RefField::copyAt18  (34 байт)  [high: Level_data_loading.cpp:31. Возвращает с AddRef ссылку +0x18. В 0x43bd30 это ключ уровня из лога; в 0x478870 — база из World, а не один конкретный тип.]
int * __thiscall RefField::copyAt18(void *this,int *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = *(undefined4 **)((int)this + 0x18);
  *param_1 = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x4360f0  World::loadTricksXml  (254 байт)  [high: Level_data_loading.cpp:45. Собирает путь к tricks.xml из +0x68, размещает результат 0x444600 в +0x14 и вызывает 0x443b40; общий этап обоих конструкторов.]
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __fastcall World::loadTricksXml(int param_1)

{
  int *piVar1;
  uint unaff_retaddr;
  int *local_218;
  undefined1 *local_214;
  undefined1 local_210 [256];
  char local_110 [256];
  void *local_10;
  
  local_10 = (void *)(DAT_512dfc ^ unaff_retaddr);
  local_214 = &stack0xfffffdd8;
  FUN_00413940(local_210,*(undefined4 **)(param_1 + 0x68),0x100);
  FUN_0047fde4(local_110,(byte *)"%s\\tricks.xml");
  piVar1 = FUN_00444600((int *)&local_218);
  if ((undefined4 *)*piVar1 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar1)();
  }
  if (*(int **)(param_1 + 0x14) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x14) + 4))();
  }
  *(int *)(param_1 + 0x14) = *piVar1;
  if (local_218 != (int *)0x0) {
    (**(code **)(*local_218 + 4))();
  }
  local_214 = &stack0xfffffdd8;
  local_218 = (int *)0x0;
  FUN_00443b40(*(int **)(param_1 + 0x24));
  return;
}

// ===== 0x4361f0  FUN_004361f0  (68 байт)
void __thiscall FUN_004361f0(void *this,int *param_1)

{
  undefined4 local_14;
  undefined1 *local_10;
  
  local_10 = (undefined1 *)&local_14;
  local_14 = *(undefined4 *)((int)this + 0xc);
  (**(code **)(*param_1 + 0x18))();
  return;
}

// ===== 0x436270  World::getMaskedObjectFlags  (140 байт)  [high: Level_data_loading.cpp:93. Поиск объекта по имени через 0x448bf0; возвращает флаги +0x14 AND маска через 0x43c2b0 или 0 при отсутствии.]
uint __thiscall World::getMaskedObjectFlags(void *this,undefined4 *param_1,uint param_2)

{
  uint uVar1;
  int *local_10;
  
  local_10 = (int *)&stack0xffffffe8;
  Level::findGLObject(*(void **)((int)this + 4),&local_10,param_1);
  local_4._0_1_ = 1;
  if (local_10 != (int *)0x0) {
    uVar1 = FUN_0043c2b0(local_10,param_2);
    if (local_10 != (int *)0x0) {
      (**(code **)(*local_10 + 4))();
    }
    return uVar1;
  }
  return 0;
}

// ===== 0x436300  FUN_00436300  (158 байт)
int * __thiscall FUN_00436300(void *this,int *param_1,undefined4 *param_2)

{
  int *local_10;
  
  if (param_2 != (undefined4 *)0x0) {
    local_10 = (int *)&stack0xffffffe8;
    Level::findGLObject(*(void **)((int)this + 4),&local_10,param_2);
    local_4._0_1_ = 1;
    if (local_10 != (int *)0x0) {
      GLObject::getStandardAction(local_10,param_1);
      if (local_10 != (int *)0x0) {
        (**(code **)(*local_10 + 4))();
      }
      return param_1;
    }
  }
  *param_1 = 0;
  return param_1;
}

// ===== 0x4363a0  FUN_004363a0  (335 байт)
uint __thiscall
FUN_004363a0(void *this,undefined1 *param_1,void *param_2,void *param_3,void *param_4)

{
  void *this_00;
  char cVar1;
  int *piVar2;
  undefined4 uVar3;
  int *local_1c;
  int *local_18;
  undefined1 *local_14;
  undefined4 uStack_10;
  
  this_00 = param_3;
  piVar2 = ExceptionList;
  if ((param_3 != (void *)0x0) && (param_4 != (void *)0x0)) {
    piVar2 = FUN_00418130(param_4,(int *)&local_18);
    local_14 = &stack0xffffffd4;
    local_4._0_1_ = 3;
    FUN_0043c2c0(this_00,this,(undefined4 *)*piVar2);
    local_4._0_1_ = 2;
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
    piVar2 = Level::findCombination(*(void **)((int)this + 4),(int *)&local_1c);
    local_4._0_1_ = 4;
    if (local_1c != (int *)0x0) {
      cVar1 = Combination::isWrong((int)local_1c);
      if (cVar1 == '\0') {
        param_1 = &stack0xffffffd0;
        local_14 = (undefined1 *)0x0;
        uStack_10 = 0;
        uVar3 = Combination::apply(local_1c,this,param_2,&local_14);
        if (local_1c != (int *)0x0) {
          uVar3 = (**(code **)(*local_1c + 4))();
        }
        return CONCAT31((int3)((uint)uVar3 >> 8),1);
      }
      piVar2 = FUN_0042d7b0(local_1c,(int *)&local_18);
      local_4._0_1_ = 5;
      piVar2 = (int *)FUN_0041e460(&param_1,piVar2);
      local_4._0_1_ = 4;
      if (local_18 != (int *)0x0) {
        piVar2 = (int *)(**(code **)(*local_18 + 4))();
      }
      if (local_1c != (int *)0x0) {
        piVar2 = (int *)(**(code **)(*local_1c + 4))();
      }
    }
  }
  return (uint)piVar2 & 0xffffff00;
}

// ===== 0x4364f0  FUN_004364f0  (485 байт)
undefined4 * __thiscall
FUN_004364f0(void *this,undefined4 *param_1,int *param_2,void *param_3,void *param_4,int *param_5)

{
  void *this_00;
  char cVar1;
  int *piVar2;
  int iVar3;
  int *local_1c;
  int *local_18;
  undefined4 local_14;
  undefined1 *local_10;
  
  this_00 = param_4;
  local_14 = 0;
  if ((param_3 == (void *)0x0) || (param_4 == (void *)0x0)) {
    *param_1 = 0;
  }
  else {
    piVar2 = FUN_00418130(param_3,(int *)&local_18);
    local_10 = &stack0xffffffcc;
    local_4._0_1_ = 3;
    iVar3 = FUN_0043c2c0(this_00,this,(undefined4 *)*piVar2);
    local_4._0_1_ = 2;
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
    Level::findCombination(*(void **)((int)this + 4),(int *)&local_1c);
    local_4._0_1_ = 4;
    if (local_1c == (int *)0x0) {
      *param_1 = 0;
    }
    else {
      cVar1 = Combination::isWrong((int)local_1c);
      if (cVar1 == '\0') {
        create_CombineJob(&param_5,iVar3,param_5);
        local_10 = &stack0xffffffcc;
        local_4._0_1_ = 7;
        FUN_00418130(this_00,(int *)&local_18);
        local_10 = &stack0xffffffc8;
        local_4._0_1_ = 9;
        create_ApproachJobWithContinuation((int *)&param_2);
        if (local_18 != (int *)0x0) {
          (**(code **)(*local_18 + 4))();
        }
        local_18 = (int *)0x0;
        *param_1 = param_2;
        if (param_2 != (int *)0x0) {
          (**(code **)*param_2)();
        }
        local_14 = 1;
        local_4._0_1_ = 6;
        if (param_2 != (int *)0x0) {
          (**(code **)(*param_2 + 4))();
        }
        param_2 = (int *)0x0;
        local_4._0_1_ = 4;
        if (param_5 != (int *)0x0) {
          (**(code **)(*param_5 + 4))();
        }
        param_5 = (int *)0x0;
        if (local_1c != (int *)0x0) {
          (**(code **)(*local_1c + 4))();
        }
      }
      else {
        piVar2 = FUN_0042d7b0(local_1c,(int *)&param_5);
        local_4._0_1_ = 5;
        FUN_0041e460(&param_2,piVar2);
        local_4._0_1_ = 4;
        if (param_5 != (int *)0x0) {
          (**(code **)(*param_5 + 4))();
        }
        *param_1 = 0;
        local_14 = 1;
        if (local_1c != (int *)0x0) {
          (**(code **)(*local_1c + 4))();
        }
      }
    }
  }
  return param_1;
}

// ===== 0x4366e0  FUN_004366e0  (485 байт)
undefined4 * __thiscall
FUN_004366e0(void *this,undefined4 *param_1,int *param_2,void *param_3,void *param_4,int *param_5)

{
  void *this_00;
  void *this_01;
  char cVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  int *local_1c;
  int *local_18;
  undefined4 local_14;
  undefined1 *local_10;
  
  this_01 = param_4;
  this_00 = param_3;
  local_14 = 0;
  if ((param_3 == (void *)0x0) || (param_4 == (void *)0x0)) {
    *param_1 = 0;
  }
  else {
    piVar2 = FUN_00418130(param_4,(int *)&local_18);
    local_10 = &stack0xffffffcc;
    local_4._0_1_ = 3;
    iVar3 = FUN_0043c2c0(this_00,this,(undefined4 *)*piVar2);
    local_4._0_1_ = 2;
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
    Level::findCombination(*(void **)((int)this + 4),(int *)&local_1c);
    local_4._0_1_ = 4;
    if (local_1c == (int *)0x0) {
      *param_1 = 0;
    }
    else {
      cVar1 = Combination::isWrong((int)local_1c);
      piVar2 = param_5;
      if (cVar1 == '\0') {
        create_CombineJob(&param_5,iVar3,param_5);
        local_10 = &stack0xffffffd0;
        local_4._0_1_ = 7;
        piVar4 = FUN_00418130(this_01,(int *)&local_18);
        local_10 = &stack0xffffffc8;
        local_4._0_1_ = 9;
        create_GoToThenJob((int *)&param_2,*piVar4,piVar2);
        if (local_18 != (int *)0x0) {
          (**(code **)(*local_18 + 4))();
        }
        local_18 = (int *)0x0;
        *param_1 = param_2;
        if (param_2 != (int *)0x0) {
          (**(code **)*param_2)();
        }
        local_14 = 1;
        local_4._0_1_ = 6;
        if (param_2 != (int *)0x0) {
          (**(code **)(*param_2 + 4))();
        }
        param_2 = (int *)0x0;
        local_4._0_1_ = 4;
        if (param_5 != (int *)0x0) {
          (**(code **)(*param_5 + 4))();
        }
        param_5 = (int *)0x0;
        if (local_1c != (int *)0x0) {
          (**(code **)(*local_1c + 4))();
        }
      }
      else {
        piVar2 = FUN_0042d7b0(local_1c,(int *)&param_5);
        local_4._0_1_ = 5;
        FUN_0041e460(&param_2,piVar2);
        local_4._0_1_ = 4;
        if (param_5 != (int *)0x0) {
          (**(code **)(*param_5 + 4))();
        }
        *param_1 = 0;
        local_14 = 1;
        if (local_1c != (int *)0x0) {
          (**(code **)(*local_1c + 4))();
        }
      }
    }
  }
  return param_1;
}

// ===== 0x4368d0  FUN_004368d0  (340 байт)
undefined4 * __thiscall FUN_004368d0(void *this,undefined4 *param_1,void *param_2,int *param_3)

{
  int iVar1;
  int *local_20;
  int *local_1c;
  int *local_18;
  undefined4 local_14;
  undefined1 *local_10;
  
  local_14 = 0;
  if (param_2 == (void *)0x0) {
    *param_1 = 0;
  }
  else {
    local_18 = (int *)&stack0xffffffcc;
    local_1c = (int *)&stack0xffffffc8;
    iVar1 = FUN_0043c2c0(param_2,this,(undefined4 *)0x0);
    Level::findCombination(*(void **)((int)this + 4),(int *)&local_18);
    local_4._0_1_ = 2;
    if (local_18 == (int *)0x0) {
      *param_1 = 0;
    }
    else {
      create_CombineJob(&local_20,iVar1,param_3);
      local_10 = &stack0xffffffc8;
      local_4._0_1_ = 4;
      FUN_00418130(param_2,(int *)&local_1c);
      local_10 = &stack0xffffffc4;
      local_4._0_1_ = 6;
      create_ApproachJobWithContinuation((int *)&param_3);
      if (local_1c != (int *)0x0) {
        (**(code **)(*local_1c + 4))();
      }
      local_1c = (int *)0x0;
      *param_1 = param_3;
      if (param_3 != (int *)0x0) {
        (**(code **)*param_3)();
      }
      local_14 = 1;
      local_4._0_1_ = 3;
      if (param_3 != (int *)0x0) {
        (**(code **)(*param_3 + 4))();
      }
      param_3 = (int *)0x0;
      local_4._0_1_ = 2;
      if (local_20 != (int *)0x0) {
        (**(code **)(*local_20 + 4))();
      }
      local_20 = (int *)0x0;
      if (local_18 != (int *)0x0) {
        (**(code **)(*local_18 + 4))();
      }
    }
  }
  return param_1;
}

// ===== 0x436a30  FUN_00436a30  (228 байт)
undefined4 * __thiscall
FUN_00436a30(void *this,undefined4 *param_1,void *param_2,undefined4 *param_3)

{
  int iVar1;
  int *local_18;
  undefined4 local_14;
  undefined1 *local_10;
  
  local_14 = 0;
  if (param_2 == (void *)0x0) {
    *param_1 = 0;
    return param_1;
  }
  local_18 = (int *)&stack0xffffffdc;
  local_10 = &stack0xffffffd8;
  iVar1 = FUN_0043c2c0(param_2,this,(undefined4 *)0x0);
  Level::findCombination(*(void **)((int)this + 4),(int *)&local_18);
  local_4._0_1_ = 2;
  if (local_18 != (int *)0x0) {
    create_CombineJob(param_1,iVar1,param_3);
    local_14 = 1;
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
    return param_1;
  }
  *param_1 = 0;
  return param_1;
}

// ===== 0x436b20  World::setMusicRequest  (133 байт)  [high: vtable+0x20, retain/release обеих веток; WORLD_MUSIC_B84.md]
// В экспортированной базе Ghidra функция пропущена; восстановлена по
// дизассемблеру от 0x436b20 до ret 0x8 по адресу 0x436ba2.
// ECX = World. Stack: borrowed ref word, then 32-bit flag (test low byte).
void __thiscall World::setMusicRequest(void *self, int *track, unsigned flag)
{
    auto& slot = *reinterpret_cast<int **>(
        reinterpret_cast<char *>(self) + ((flag & 0xff) ? 0x40 : 0x3c));
    using RefOp = void (__thiscall *)(int *);
    if (track != nullptr)
        (*reinterpret_cast<RefOp **>(track))[0](track);
    if (slot != nullptr)
        (*reinterpret_cast<RefOp **>(slot))[1](slot);
    slot = track;
}

// ===== 0x436bb0  World::computeMode  (978 байт)  [high: Level_data_loading.cpp:454. Сверяет комнаты woody/neighbor, флаг 4, заморозку, прогресс и часы; возвращает 3 при поимке, 5 при победе, 4 при провале по времени. См. score-endconditions.md §3.]
undefined4 __fastcall World::computeMode(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  uint uVar3;
  int extraout_EDX;
  int *unaff_EBX;
  uint unaff_ESI;
  int local_30;
  int *local_24;
  int *piStack_20;
  int *piStack_1c;
  int *local_18;
  void *pvStack_14;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  local_18 = &local_30;
  local_30 = *(int *)(param_1 + 0x68);
  local_24 = (int *)0x0;
  (**(code **)(**(int **)(param_1 + 0x18) + 0x10))();
  if ((*(uint *)(param_1 + 0x5c) == 0) || (*(uint *)(param_1 + 0x58) <= *(uint *)(param_1 + 0x5c)))
  {
    if (*(int *)(param_1 + 0x80) == 1) {
      unaff_ESI = CONCAT13(1,(int3)unaff_ESI);
    }
  }
  else {
    unaff_ESI = CONCAT13((char)(unaff_ESI >> 0x18),CONCAT12(1,(short)unaff_ESI));
  }
  if ((*(char *)(param_1 + 0x8a) != '\0') || (*(int *)(param_1 + 0x80) == 1)) {
    *(undefined1 *)(param_1 + 0x8a) = 0;
    iVar2 = FUN_004357d0(param_1);
    if (iVar2 < extraout_EDX) {
      iVar2 = FUN_00416690(*(int *)(param_1 + 0x14));
      unaff_ESI = unaff_ESI & 0xffffff00;
      if (piStack_20[4] != iVar2) goto LAB_00436c75;
    }
    unaff_ESI = CONCAT31((int3)(unaff_ESI >> 8),1);
  }
LAB_00436c75:
  local_18 = (int *)&stack0xffffffc8;
  Level::findGLObject(*(void **)(param_1 + 4),(undefined4 *)&stack0xffffffd8,STR_woody);
  local_18 = (int *)&stack0xffffffc8;
  pvStack_c._0_1_ = 1;
  Level::findGLObject(*(void **)(param_1 + 4),&local_24,STR_neighbor);
  pvStack_c._0_1_ = 2;
  if (((unaff_EBX != (int *)0x0) && (local_24 != (int *)0x0)) && ((char)local_24[0x1e] == '\0')) {
    GLObject::getRoom(unaff_EBX,(int *)&local_18);
    pvStack_c._0_1_ = 3;
    GLObject::getRoom(local_24,(int *)&piStack_1c);
    pvStack_c._0_1_ = 4;
    if (((local_18 != (int *)0x0) && (piStack_1c != (int *)0x0)) &&
       ((local_18 == piStack_1c &&
        ((uVar3 = FUN_0043c2b0(unaff_EBX,4), uVar3 == 0 &&
         (uVar3 = FUN_0043c2b0(local_24,4), uVar3 == 0)))))) {
      unaff_ESI = CONCAT22((short)(unaff_ESI >> 0x10),CONCAT11(1,(char)unaff_ESI));
    }
    pvStack_c._0_1_ = 3;
    if (piStack_1c != (int *)0x0) {
      (**(code **)(*piStack_1c + 4))();
    }
    piStack_1c = (int *)0x0;
    pvStack_c._0_1_ = 2;
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
    local_18 = (int *)0x0;
    if ((char)(unaff_ESI >> 8) != '\0') {
      pvStack_c._0_1_ = 1;
      if (local_24 != (int *)0x0) {
        (**(code **)(*local_24 + 4))();
      }
      local_24 = (int *)0x0;
      if (unaff_EBX != (int *)0x0) {
        (**(code **)(*unaff_EBX + 4))();
      }
      if (piStack_20 != (int *)0x0) {
        (**(code **)(*piStack_20 + 4))();
      }
      return 3;
    }
  }
  pvStack_c._0_1_ = 1;
  uVar1 = pvStack_c._0_1_;
  pvStack_c._0_1_ = 1;
  if ((char)unaff_ESI != '\0') {
    if (local_24 != (int *)0x0) {
      (**(code **)(*local_24 + 4))();
    }
    local_24 = (int *)0x0;
    if (unaff_EBX != (int *)0x0) {
      (**(code **)(*unaff_EBX + 4))();
    }
    if (piStack_20 != (int *)0x0) {
      (**(code **)(*piStack_20 + 4))();
    }
    return 5;
  }
  pvStack_c._0_1_ = uVar1;
  if ((char)(unaff_ESI >> 0x10) != '\0') {
    if (*(int *)(param_1 + 0x60) < piStack_20[7]) {
      if (local_24 != (int *)0x0) {
        (**(code **)(*local_24 + 4))();
      }
      local_24 = (int *)0x0;
      if (unaff_EBX != (int *)0x0) {
        (**(code **)(*unaff_EBX + 4))();
      }
      if (piStack_20 != (int *)0x0) {
        (**(code **)(*piStack_20 + 4))();
      }
      return 4;
    }
    if (local_24 != (int *)0x0) {
      (**(code **)(*local_24 + 4))();
    }
    local_24 = (int *)0x0;
    if (unaff_EBX != (int *)0x0) {
      (**(code **)(*unaff_EBX + 4))();
    }
    if (piStack_20 != (int *)0x0) {
      (**(code **)(*piStack_20 + 4))();
    }
    return 5;
  }
  if ((char)(unaff_ESI >> 0x18) != '\0') {
    if (local_24 != (int *)0x0) {
      (**(code **)(*local_24 + 4))();
    }
    local_24 = (int *)0x0;
    if (unaff_EBX != (int *)0x0) {
      (**(code **)(*unaff_EBX + 4))();
    }
    if (piStack_20 != (int *)0x0) {
      (**(code **)(*piStack_20 + 4))();
    }
    return 2;
  }
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  local_24 = (int *)0x0;
  if (unaff_EBX != (int *)0x0) {
    (**(code **)(*unaff_EBX + 4))();
  }
  if (piStack_20 != (int *)0x0) {
    (**(code **)(*piStack_20 + 4))();
  }
  return 0;
}

// ===== 0x436fc0  RefList::makeNode  (114 байт)  [high: Level_data_loading.cpp:608. Узел 12 байт: две связи и ссылка с AddRef. Вызывается для списка актёров в 0x439c40 и его копии в 0x439cd0.]
undefined4 * RefList::makeNode(undefined4 param_1,undefined4 param_2,int *param_3)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048bb21;
  local_10 = ExceptionList;
  puVar2 = operator_new(0xc);
  local_8 = 1;
  if (puVar2 != (undefined4 *)0x0) {
    *puVar2 = param_1;
    puVar2[1] = param_2;
    puVar1 = (undefined4 *)*param_3;
    puVar2[2] = puVar1;
    if (puVar1 != (undefined4 *)0x0) {
      (**(code **)*puVar1)();
    }
  }
  return puVar2;
}

// ===== 0x437032  FUN_00437032  (21 байт)
void Catch_00437032(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x437050  FUN_00437050  (26 байт)
void FUN_00437050(void)

{
  void *pvVar1;
  
  pvVar1 = operator_new(0x20);
  if (pvVar1 != (void *)0x0) {
    *(void **)pvVar1 = pvVar1;
  }
  if ((undefined4 *)((int)pvVar1 + 4) != (undefined4 *)0x0) {
    *(undefined4 *)((int)pvVar1 + 4) = pvVar1;
  }
  return;
}

// ===== 0x437070  FUN_00437070  (26 байт)
void FUN_00437070(void)

{
  void *pvVar1;
  
  pvVar1 = operator_new(0x14);
  if (pvVar1 != (void *)0x0) {
    *(void **)pvVar1 = pvVar1;
  }
  if ((undefined4 *)((int)pvVar1 + 4) != (undefined4 *)0x0) {
    *(undefined4 *)((int)pvVar1 + 4) = pvVar1;
  }
  return;
}

// ===== 0x437090  TreeNode::allocate24  (55 байт)  [high: Level_data_loading.cpp:678. Выделяет 0x18 байт, нулевые связи и байты +0x14/+0x15; 0x43b6f0 превращает эти узлы в головы четырёх деревьев.]
void TreeNode::allocate24(void)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(0x18);
  if (puVar1 != (undefined4 *)0x0) {
    *puVar1 = 0;
  }
  if (puVar1 + 1 != (undefined4 *)0x0) {
    puVar1[1] = 0;
  }
  if (puVar1 + 2 != (undefined4 *)0x0) {
    puVar1[2] = 0;
  }
  *(undefined1 *)(puVar1 + 5) = 1;
  *(undefined1 *)((int)puVar1 + 0x15) = 0;
  return;
}

// ===== 0x4370d0  FUN_004370d0  (134 байт)
undefined4 * __thiscall FUN_004370d0(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x1c);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_0043e9e0(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004e07b8;
    this_00[6] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x437160  makeGameLogicLogWriter  (136 байт)  [high: Level_data_loading.cpp:721. Оборачивает 0x43c520, vtable 0x4e0620; 0x437270 пишет level, 0x43af30 пишет time через тот же конструктор.]
undefined4 * __thiscall makeGameLogicLogWriter(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_0043c520(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004e0620;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x4371f0  FUN_004371f0  (8 байт)
void __fastcall FUN_004371f0(int param_1)

{
  FUN_00435a00((int *)(param_1 + 8));
  return;
}

// ===== 0x437200  FUN_00437200  (97 байт)
void __fastcall FUN_00437200(int *param_1)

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

// ===== 0x437270  World::beginLogicLog  (228 байт)  [high: Level_data_loading.cpp:767. Сохраняет writer в +0x28, запускает XML и вызывает 0x43c590 с ключом +0x68 и seed; сравнить с 0x43c650 в tick.]
void __thiscall World::beginLogicLog(void *this,int *param_1,undefined1 *param_2)

{
  int *piVar1;
  undefined1 *puVar2;
  undefined4 *puVar3;
  int *piStack_14;
  int *piStack_10;
  
  piVar1 = param_1;
  if (param_1 != (int *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 0x28) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x28) + 4))();
  }
  piStack_10 = (int *)&stack0xffffffe0;
  *(int **)((int)this + 0x28) = piVar1;
  FUN_00417270(piVar1);
  piStack_10 = (int *)&stack0xffffffd8;
  FUN_004172c0(*(int **)((int)this + 0x28),1,0);
  puVar3 = makeGameLogicLogWriter(&piStack_14,&param_1);
  piVar1 = (int *)*puVar3;
  local_4._0_1_ = 1;
  piStack_10 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 3;
  if (piStack_14 != (int *)0x0) {
    (**(code **)(*piStack_14 + 4))();
  }
  puVar2 = param_2;
  param_2 = &stack0xffffffdc;
  piStack_14 = (int *)0x0;
  FUN_0043c590(piVar1,*(undefined4 **)((int)this + 0x68),(int)puVar2);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x437360  FUN_00437360  (51 байт)
undefined4 * __fastcall FUN_00437360(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(0x10);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1[1] = 0;
    *puVar1 = &PTR_FUN_004e09b0;
    puVar1[3] = 0;
  }
  *param_1 = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x4373a0  makeLevelTimerMessage  (50 байт)  [high: Level_data_loading.cpp:832. Создаёт сообщение 0x10 с vtable 0x4e09ec. В 0x438a80 поля +4/+8 получают elapsed/limit.]
undefined4 * __fastcall makeLevelTimerMessage(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = operator_new(0x10);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    *puVar1 = &PTR_FUN_004e09ec;
    puVar1[3] = 0;
  }
  *param_1 = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x4373e0  FUN_004373e0  (37 байт)
void __fastcall FUN_004373e0(void *param_1)

{
  *(int *)((int)param_1 + 0x18) = *(int *)((int)param_1 + 0x18) + -1;
  if ((*(int *)((int)param_1 + 0x18) == 0) && (param_1 != (void *)0x0)) {
    FUN_004359e0((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x437410  FUN_00437410  (37 байт)
void __fastcall FUN_00437410(void *param_1)

{
  *(int *)((int)param_1 + 0x10) = *(int *)((int)param_1 + 0x10) + -1;
  if ((*(int *)((int)param_1 + 0x10) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_00435960((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x437440  FUN_00437440  (5 байт)
void __fastcall thunk_FUN_00435960(int param_1)

{
  undefined4 uStack_4;
  
  uStack_4 = 0;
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

// ===== 0x437450  FUN_00437450  (37 байт)
void __fastcall FUN_00437450(void *param_1)

{
  *(int *)((int)param_1 + 0xc) = *(int *)((int)param_1 + 0xc) + -1;
  if ((*(int *)((int)param_1 + 0xc) == 0) && (param_1 != (void *)0x0)) {
    FUN_004359c0((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x437480  FUN_00437480  (37 байт)
void __fastcall FUN_00437480(void *param_1)

{
  *(int *)((int)param_1 + 0xc) = *(int *)((int)param_1 + 0xc) + -1;
  if ((*(int *)((int)param_1 + 0xc) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_00435960((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x4374b0  FUN_004374b0  (37 байт)
void __fastcall FUN_004374b0(void *param_1)

{
  *(int *)((int)param_1 + 0x20) = *(int *)((int)param_1 + 0x20) + -1;
  if ((*(int *)((int)param_1 + 0x20) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_004358c0((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x4374e0  FUN_004374e0  (5 байт)
void __fastcall thunk_FUN_004358c0(int param_1)

{
  int iStack_4;
  
  iStack_4 = 3;
  if (*(int **)(param_1 + 0x14) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x14) + 4))();
  }
  *(undefined4 *)(param_1 + 0x14) = 0;
  iStack_4._0_1_ = 2;
  if (*(int **)(param_1 + 0x10) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x10) + 4))();
  }
  *(undefined4 *)(param_1 + 0x10) = 0;
  iStack_4._0_1_ = 1;
  if (*(int **)(param_1 + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0xc) + 4))();
  }
  *(undefined4 *)(param_1 + 0xc) = 0;
  iStack_4 = (uint)iStack_4._1_3_ << 8;
  if (*(int **)(param_1 + 8) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 8) + 4))();
  }
  *(undefined4 *)(param_1 + 8) = 0;
  iStack_4 = 0xffffffff;
  if (*(int **)(param_1 + 4) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 4) + 4))();
  }
  *(undefined4 *)(param_1 + 4) = 0;
  return;
}

// ===== 0x4374f0  FUN_004374f0  (37 байт)
void __fastcall FUN_004374f0(void *param_1)

{
  *(int *)((int)param_1 + 0x14) = *(int *)((int)param_1 + 0x14) + -1;
  if ((*(int *)((int)param_1 + 0x14) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_00435960((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x437520  FUN_00437520  (8 байт)
void __fastcall FUN_00437520(int param_1)

{
  FUN_00437200((int *)(param_1 + 0xc));
  return;
}

// ===== 0x437530  FUN_00437530  (26 байт)
void FUN_00437530(int *param_1)

{
  if ((int *)*param_1 != (int *)0x0) {
    (**(code **)(*(int *)*param_1 + 4))();
  }
  *param_1 = 0;
  return;
}

// ===== 0x437550  World::setObjectPositionAndNotify  (660 байт)  [high: Level_data_loading.cpp:997. 0x444670 записывает X/Y; сообщение 0x4e0974 несёт имя, X, Y. Сверено со ScriptActors.h:129–151.]
void World::setObjectPositionAndNotify(void *param_1,int *param_2)

{
  uint uVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  undefined4 *puVar5;
  int *local_2c;
  int local_28;
  int *local_24;
  int *piStack_20;
  int *local_1c [2];
  undefined4 local_14;
  void *local_10;
  
  uVar1 = FUN_0043c2b0(param_1,1);
  if (uVar1 != 1) goto LAB_00437702;
  GLObject::getRoom(param_1,(int *)&local_2c);
  local_4._0_1_ = 1;
  if (local_2c != (int *)0x0) {
    FUN_0044bac0(local_2c,&local_14);
    if (param_2[1] < (int)local_10) {
      iVar2 = GLObject::getPosition(param_1,local_1c);
      if (*(int *)(iVar2 + 4) < (int)local_10) {
        if (param_2[1] < (int)local_10) goto LAB_004376f4;
        goto LAB_0043764e;
      }
      piVar3 = FUN_00437360(&local_24);
      piVar3 = (int *)*piVar3;
      local_4._0_1_ = 2;
      local_1c[0] = piVar3;
      if (piVar3 != (int *)0x0) {
        (**(code **)*piVar3)();
      }
      local_4._0_1_ = 4;
      if (local_24 != (int *)0x0) {
        (**(code **)(*local_24 + 4))();
      }
      local_24 = (int *)0x0;
      piVar4 = FUN_00418130(param_1,(int *)&piStack_20);
      local_4._0_1_ = 5;
      RefSlot::assignRetaining(piVar3 + 1,piVar4);
      local_4._0_1_ = 4;
      iVar2 = DAT_512d98;
      if (piStack_20 != (int *)0x0) {
        (**(code **)(*piStack_20 + 4))();
        iVar2 = DAT_512d98;
      }
    }
    else {
LAB_0043764e:
      iVar2 = GLObject::getPosition(param_1,local_1c);
      if ((int)local_10 <= *(int *)(iVar2 + 4)) goto LAB_004376f4;
      puVar5 = FUN_00437360(&local_24);
      piVar3 = (int *)*puVar5;
      local_4._0_1_ = 6;
      local_1c[0] = piVar3;
      if (piVar3 != (int *)0x0) {
        (**(code **)*piVar3)();
      }
      local_4._0_1_ = 8;
      if (local_24 != (int *)0x0) {
        (**(code **)(*local_24 + 4))();
      }
      local_24 = (int *)0x0;
      piVar4 = FUN_00418130(param_1,(int *)&piStack_20);
      local_4._0_1_ = 9;
      RefSlot::assignRetaining(piVar3 + 1,piVar4);
      local_4._0_1_ = 8;
      iVar2 = DAT_512d94;
      if (piStack_20 != (int *)0x0) {
        (**(code **)(*piStack_20 + 4))();
        iVar2 = DAT_512d94;
      }
    }
    piStack_20 = (int *)&stack0xffffffc0;
    piVar3[2] = iVar2;
    (**(code **)(**(int **)(local_28 + 8) + 8))();
    (**(code **)(*piVar3 + 4))();
  }
LAB_004376f4:
  if (local_2c != (int *)0x0) {
    (**(code **)(*local_2c + 4))();
  }
LAB_00437702:
  GLObject::setPosition(param_1,param_2);
  piVar3 = operator_new(0x14);
  if (piVar3 == (int *)0x0) {
    piVar3 = (int *)0x0;
  }
  else {
    piVar3[1] = 0;
    *piVar3 = (int)&PTR_FUN_004e0974;
    piVar3[4] = 0;
  }
  local_1c[0] = piVar3;
  if (piVar3 != (int *)0x0) {
    (**(code **)*piVar3)();
  }
  local_4._0_1_ = 10;
  local_24 = piVar3;
  if (piVar3 != (int *)0x0) {
    (**(code **)*piVar3)();
  }
  local_4._0_1_ = 0xc;
  if (piVar3 != (int *)0x0) {
    (**(code **)(*piVar3 + 4))();
  }
  piVar4 = FUN_00418130(param_1,(int *)&piStack_20);
  if ((undefined4 *)*piVar4 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar4)();
  }
  if ((int *)piVar3[1] != (int *)0x0) {
    (**(code **)(*(int *)piVar3[1] + 4))();
  }
  piVar3[1] = *piVar4;
  if (piStack_20 != (int *)0x0) {
    (**(code **)(*piStack_20 + 4))();
  }
  piVar3[2] = *param_2;
  piVar3[3] = param_2[1];
  (**(code **)(**(int **)(local_28 + 8) + 8))();
  (**(code **)(*piVar3 + 4))();
  return;
}

// ===== 0x4377f0  World::playAnimationIfChanged  (374 байт)  [high: Level_data_loading.cpp:1125. Сравнение имени с 0x445070, обновление через 0x4450a0 и отправка 0x4e098c со стартовым кадром. ScriptActors.h:153–165.]
void World::playAnimationIfChanged(void *param_1,undefined4 *param_2,int param_3)

{
  bool bVar1;
  int *piVar2;
  int *piVar3;
  undefined4 *puVar4;
  int *local_1c;
  int local_18;
  int *local_14;
  int *piStack_10;
  
  local_14 = (int *)&stack0xffffffd0;
  uStack_3 = 0;
  puVar4 = param_2;
  piVar2 = GLObject::getAnimationName(param_1,(int *)&local_1c);
  local_14 = (int *)&stack0xffffffcc;
  bVar1 = wstring_equals((undefined4 *)*piVar2,puVar4);
  _local_4 = CONCAT31(uStack_3,1);
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  if (!bVar1) {
    local_14 = (int *)&stack0xffffffd0;
    GLObject::setAnimationName(param_1,param_2);
    piVar3 = operator_new(0x14);
    piVar2 = (int *)0x0;
    if (piVar3 != (int *)0x0) {
      piVar3[1] = 0;
      piVar3[2] = 0;
      *piVar3 = (int)&PTR_FUN_004e098c;
      piVar3[4] = 0;
      piVar2 = piVar3;
    }
    local_14 = piVar2;
    if (piVar2 != (int *)0x0) {
      (**(code **)*piVar2)();
    }
    piStack_10 = piVar2;
    if (piVar2 != (int *)0x0) {
      (**(code **)*piVar2)();
    }
    if (piVar2 != (int *)0x0) {
      (**(code **)(*piVar2 + 4))();
    }
    piVar3 = FUN_00418130(param_1,(int *)&local_1c);
    _local_4 = CONCAT31(uStack_3,8);
    if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar3)();
    }
    if ((int *)piVar2[1] != (int *)0x0) {
      (**(code **)(*(int *)piVar2[1] + 4))();
    }
    piVar2[1] = *piVar3;
    _local_4 = CONCAT31(uStack_3,7);
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
    if (param_2 != (undefined4 *)0x0) {
      (**(code **)*param_2)();
    }
    if ((int *)piVar2[2] != (int *)0x0) {
      (**(code **)(*(int *)piVar2[2] + 4))();
    }
    piVar2[2] = (int)param_2;
    piVar2[3] = param_3;
    (**(code **)(**(int **)(local_18 + 8) + 8))();
    (**(code **)(*piVar2 + 4))();
  }
  return;
}

// ===== 0x437970  World::setObjectRoomAndNotify  (334 байт)  [high: Level_data_loading.cpp:1198. 0x448d70 ищет комнату, 0x444b30 записывает объекту +0x1c, сообщение 0x4e09bc передаёт имена объекта и комнаты.]
void __thiscall World::setObjectRoomAndNotify(void *this,void *param_1,undefined4 *param_2)

{
  int *piVar1;
  int *piVar2;
  int *local_18;
  int *local_14;
  int *piStack_10;
  
  local_18 = (int *)&stack0xffffffd4;
  piVar1 = Level::findRoom(*(void **)((int)this + 4),(int *)&local_18,param_2);
  local_14 = (int *)&stack0xffffffd4;
  local_4._0_1_ = 2;
  GLObject::setRoom(param_1,(undefined4 *)*piVar1);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  piVar2 = operator_new(0x10);
  piVar1 = (int *)0x0;
  if (piVar2 != (int *)0x0) {
    piVar2[1] = 0;
    piVar2[2] = 0;
    *piVar2 = (int)&PTR_FUN_004e09bc;
    piVar2[3] = 0;
    piVar1 = piVar2;
  }
  local_14 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 3;
  piStack_10 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 5;
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  piVar2 = FUN_00418130(param_1,(int *)&local_18);
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[1] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[1] + 4))();
  }
  piVar1[1] = *piVar2;
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  if (param_2 != (undefined4 *)0x0) {
    (**(code **)*param_2)();
  }
  if ((int *)piVar1[2] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[2] + 4))();
  }
  local_14 = (int *)&stack0xffffffd4;
  piVar1[2] = (int)param_2;
  (**(code **)(**(int **)((int)this + 8) + 8))();
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x437ac0  World::applyInventoryDelta  (791 байт)  [high: Level_data_loading.cpp:1264. Знак количества выбирает 0x445f40 или 0x447a00; 0x4e09c8 несёт картинки down/hover и дельту. Парные вызовы −1/+1 в 0x4796e0 и соседних обработчиках.]
void __thiscall World::applyInventoryDelta(void *this,void *param_1,undefined4 *param_2,int param_3)

{
  int *piVar1;
  int *piVar2;
  uint uVar3;
  int *local_24;
  int *local_20;
  int *local_1c;
  void *local_18;
  int *local_14;
  undefined1 *puStack_10;
  
  local_18 = this;
  if (param_3 < 0) {
    local_1c = (int *)&stack0xffffffc4;
    GLObject::removeContent(param_1,param_2,-param_3);
  }
  else {
    local_1c = (int *)&stack0xffffffc4;
    GLObject::addContent(param_1,param_2,param_3);
  }
  local_1c = (int *)&stack0xffffffc8;
  Level::findInventoryObject(*(void **)((int)this + 4),&local_24,param_2);
  local_4._0_1_ = 2;
  if (local_24 != (int *)0x0) {
    piVar1 = operator_new(0x24);
    if (piVar1 == (int *)0x0) {
      piVar1 = (int *)0x0;
    }
    else {
      piVar1[1] = 0;
      piVar1[2] = 0;
      piVar1[3] = 0;
      piVar1[4] = 0;
      piVar1[5] = 0;
      *piVar1 = (int)&PTR_FUN_004e09c8;
      piVar1[8] = 0;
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
    local_4._0_1_ = 5;
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 4))();
    }
    piVar2 = FUN_00418130(param_1,(int *)&local_20);
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    if ((int *)piVar1[1] != (int *)0x0) {
      (**(code **)(*(int *)piVar1[1] + 4))();
    }
    piVar1[1] = *piVar2;
    if (local_20 != (int *)0x0) {
      (**(code **)(*local_20 + 4))();
    }
    if (param_2 != (undefined4 *)0x0) {
      (**(code **)*param_2)();
    }
    if ((int *)piVar1[2] != (int *)0x0) {
      (**(code **)(*(int *)piVar1[2] + 4))();
    }
    piVar1[2] = (int)param_2;
    piVar2 = FUN_00413f70((int *)&local_1c,L"down");
    puStack_10 = &stack0xffffffc8;
    local_4._0_1_ = 7;
    piVar2 = InventoryObject::getImage(local_24,(int *)&local_20,(undefined4 *)*piVar2);
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    if ((int *)piVar1[5] != (int *)0x0) {
      (**(code **)(*(int *)piVar1[5] + 4))();
    }
    piVar1[5] = *piVar2;
    local_4._0_1_ = 7;
    if (local_20 != (int *)0x0) {
      (**(code **)(*local_20 + 4))();
    }
    local_20 = (int *)0x0;
    local_4._0_1_ = 5;
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
    piVar2 = FUN_00413f70((int *)&local_1c,(short *)&DAT_4e0a40);
    puStack_10 = &stack0xffffffc8;
    local_4._0_1_ = 9;
    piVar2 = InventoryObject::getImage(local_24,(int *)&local_20,(undefined4 *)*piVar2);
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    if ((int *)piVar1[3] != (int *)0x0) {
      (**(code **)(*(int *)piVar1[3] + 4))();
    }
    piVar1[3] = *piVar2;
    local_4._0_1_ = 9;
    if (local_20 != (int *)0x0) {
      (**(code **)(*local_20 + 4))();
    }
    local_20 = (int *)0x0;
    local_4._0_1_ = 5;
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
    piVar2 = FUN_00413f70((int *)&local_1c,L"hover");
    puStack_10 = &stack0xffffffc8;
    local_4._0_1_ = 0xb;
    piVar2 = InventoryObject::getImage(local_24,(int *)&local_20,(undefined4 *)*piVar2);
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    if ((int *)piVar1[4] != (int *)0x0) {
      (**(code **)(*(int *)piVar1[4] + 4))();
    }
    piVar1[4] = *piVar2;
    local_4._0_1_ = 0xb;
    if (local_20 != (int *)0x0) {
      (**(code **)(*local_20 + 4))();
    }
    local_20 = (int *)0x0;
    local_4._0_1_ = 5;
    if (local_1c != (int *)0x0) {
      (**(code **)(*local_1c + 4))();
    }
    uVar3 = FUN_0043c2b0(local_24,0x80);
    *(bool *)(piVar1 + 6) = uVar3 == 0x80;
    piVar1[7] = param_3;
    (**(code **)(**(int **)((int)local_18 + 8) + 8))();
    (**(code **)(*piVar1 + 4))();
  }
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  return;
}

// ===== 0x437de0  World::notifyMode  (386 байт)  [high: Level_data_loading.cpp:1407. Событие 0x4e09d4 с won = (режим == 5); победа не хуже рекорда обновляет лучший результат и ранг. См. score-endconditions.md §4.]
void __fastcall World::notifyMode(int param_1)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  int *unaff_EBP;
  int **ppiStack_2c;
  int *piStack_18;
  int *local_14;
  int *local_10;
  
  ppiStack_2c = (int **)0x437e04;
  piVar1 = operator_new(0xc);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    *piVar1 = (int)&PTR_FUN_004e09d4;
    piVar1[2] = 0;
  }
  local_14 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_10 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  *(bool *)(piVar1 + 1) = *(int *)(param_1 + 0x80) == 5;
  local_14 = (int *)&stack0xffffffd8;
  ppiStack_2c = (int **)0x437e70;
  (**(code **)(**(int **)(param_1 + 0xc) + 8))();
  if ((char)piVar1[1] != '\0') {
    piStack_18 = (int *)&ppiStack_2c;
    ppiStack_2c = *(int ***)(param_1 + 0x68);
    (**(code **)(**(int **)(param_1 + 0x18) + 0x10))(&stack0xffffffe4);
    puStack_8._0_1_ = 3;
    if ((uint)unaff_EBP[6] <= *(uint *)(param_1 + 0x60)) {
      unaff_EBP[6] = *(uint *)(param_1 + 0x60);
      ppiStack_2c = (int **)0x437eb8;
      iVar2 = FUN_00416690(*(int *)(param_1 + 0x14));
      unaff_EBP[5] = iVar2;
      if (*(uint *)(param_1 + 0x60) < 0x5a) {
        if (unaff_EBP[7] <= (int)*(uint *)(param_1 + 0x60)) {
          unaff_EBP[3] = 3;
        }
      }
      else {
        unaff_EBP[3] = 4;
      }
      ppiStack_2c = &piStack_18;
      piVar3 = (int *)(**(code **)(**(int **)(param_1 + 0x18) + 0x34))();
      if ((undefined4 *)*piVar3 != (undefined4 *)0x0) {
        ppiStack_2c = (int **)0x437efb;
        (*(code *)**(undefined4 **)*piVar3)();
      }
      if (*(int **)(param_1 + 0x20) != (int *)0x0) {
        ppiStack_2c = (int **)0x437f07;
        (**(code **)(**(int **)(param_1 + 0x20) + 4))();
      }
      *(int *)(param_1 + 0x20) = *piVar3;
      puStack_8._0_1_ = 3;
      if (piStack_18 != (int *)0x0) {
        ppiStack_2c = (int **)0x437f1f;
        (**(code **)(*piStack_18 + 4))();
      }
      piStack_18 = (int *)0x0;
    }
    if (unaff_EBP != (int *)0x0) {
      ppiStack_2c = (int **)0x437f39;
      (**(code **)(*unaff_EBP + 4))();
    }
  }
  ppiStack_2c = (int **)0x437f50;
  (**(code **)(*piVar1 + 4))();
  return;
}

// ===== 0x437f70  World::postNeighborIcon  (256 байт)  [high: третий аргумент — срок значка в тактах, +0x6c; сообщение 0x4e09e0]
void __thiscall World::postNeighborIcon(void *this,undefined4 *param_1,int *param_2,int *param_3)

{
  int *piVar1;
  int *piVar2;
  
  *(int **)((int)this + 0x6c) = param_3;
  piVar1 = operator_new(0x10);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    piVar1[1] = 0;
    *piVar1 = (int)&PTR_FUN_004e09e0;
    piVar1[3] = 0;
  }
  param_3 = piVar1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 3;
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  *(undefined1 *)(piVar1 + 2) = param_2._0_1_;
  param_2 = (int *)&stack0xffffffdc;
  piVar2 = Level::findIcon(*(void **)((int)this + 4),(int *)&param_2,param_1);
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  if ((int *)piVar1[1] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[1] + 4))();
  }
  piVar1[1] = *piVar2;
  if (param_2 != (int *)0x0) {
    (**(code **)(*param_2 + 4))();
  }
  param_2 = (int *)&stack0xffffffdc;
  (**(code **)(**(int **)((int)this + 8) + 8))();
  (**(code **)(*piVar1 + 4))();
  return;
}

// ===== 0x438070  World::addScore  (328 байт)  [high: Level_data_loading.cpp:1538. Ограничивает сумму 0..100, при бонусе увеличивает счётчик +0x64, отправляет 0x4e09f8. Три аргумента по score-endconditions.md §2, не два как в псевдокоде.]
void __thiscall World::addScore(void *this,int param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 **ppuVar3;
  int *piVar4;
  int unaff_retaddr;
  undefined4 local_28;
  undefined4 *local_14;
  undefined4 *local_10;
  int *piStack_4;
  
  puVar1 = param_2;
  piStack_4 = (int *)0xffffffff;
  iVar2 = (int)param_2 + *(int *)((int)this + 0x60) + param_1;
  local_10 = (undefined4 *)0x64;
  local_14 = (undefined4 *)0x0;
  if (iVar2 < 0) {
    ppuVar3 = &local_14;
  }
  else {
    ppuVar3 = &param_2;
    if (99 < iVar2) {
      ppuVar3 = &local_10;
    }
  }
  *(undefined4 **)((int)this + 0x60) = *ppuVar3;
  if (param_2 != (undefined4 *)0x0) {
    *(int *)((int)this + 100) = *(int *)((int)this + 100) + 1;
  }
  local_28 = *(undefined4 *)((int)this + 0x68);
  param_2 = &local_28;
  (**(code **)(**(int **)((int)this + 0x18) + 0x10))();
  piVar4 = operator_new(0x24);
  if (piVar4 == (int *)0x0) {
    piVar4 = (int *)0x0;
  }
  else {
    *piVar4 = (int)&PTR_FUN_004e09f8;
    piVar4[8] = 0;
  }
  if (piVar4 != (int *)0x0) {
    (**(code **)*piVar4)();
  }
  pvStack_c._0_1_ = 1;
  if (piVar4 != (int *)0x0) {
    (**(code **)*piVar4)();
  }
  if (piVar4 != (int *)0x0) {
    (**(code **)(*piVar4 + 4))();
  }
  piVar4[1] = *(int *)((int)this + 0x60);
  piVar4[3] = (int)puVar1;
  piVar4[2] = (int)piStack_4;
  piVar4[4] = param_1;
  piVar4[5] = *(int *)(unaff_retaddr + 0x10);
  piVar4[6] = *(int *)((int)this + 100);
  piStack_4 = (int *)&stack0xffffffd0;
  piVar4[7] = *(int *)(unaff_retaddr + 0x1c);
  (**(code **)(**(int **)((int)this + 8) + 8))();
  local_10 = (undefined4 *)((uint)local_10 & 0xffffff00);
  (**(code **)(*piVar4 + 4))();
  local_10 = (undefined4 *)0xffffffff;
  if (piStack_4 != (int *)0x0) {
    (**(code **)(*piStack_4 + 4))();
  }
  return;
}

// ===== 0x4381c0  World::postComboState  (191 байт)  [high: Level_data_loading.cpp:1609. Сообщение 0x4e0a04 копирует +0x74/+0x70 и признаки +0x78 != 0, +0x7c; общий выход 0x438a80 и 0x438b90.]
void __fastcall World::postComboState(int param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(0x14);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    *piVar1 = (int)&PTR_FUN_004e0a04;
    piVar1[4] = 0;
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
  piVar1[2] = *(int *)(param_1 + 0x70);
  *(bool *)(piVar1 + 3) = *(int *)(param_1 + 0x78) != 0;
  piVar1[1] = *(int *)(param_1 + 0x74);
  *(undefined1 *)((int)piVar1 + 0xd) = *(undefined1 *)(param_1 + 0x7c);
  (**(code **)(**(int **)(param_1 + 8) + 8))();
  (**(code **)(*piVar1 + 4))();
  return;
}

// ===== 0x438280  World::postMusicStateIfDue  (239 байт)  [high: unsigned +0x44 < +0x54; queued 500 ms crossfade; WORLD_MUSIC_B84.md]
// +0x40 overrides +0x3c. The explicit queue is World+0x08, not +0x0c.
// Initializes the native 16-byte message (vtable 0x4e0a10, refcount at +0xc).
void __fastcall World::postMusicStateIfDue(int param_1)

{
  int *piVar1;
  int *piVar2;
  
  if (*(uint *)(param_1 + 0x44) < *(uint *)(param_1 + 0x54)) {
    piVar1 = operator_new(0x10);
    if (piVar1 == (int *)0x0) {
      piVar1 = (int *)0x0;
    }
    else {
      piVar1[1] = 0;
      *piVar1 = (int)&PTR_FUN_004e0a10;
      piVar1[3] = 0;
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
    piVar2 = (int *)(param_1 + 0x40);
    if (*(int *)(param_1 + 0x40) == 0) {
      piVar2 = (int *)(param_1 + 0x3c);
    }
    if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)*piVar2)();
    }
    if ((int *)piVar1[1] != (int *)0x0) {
      (**(code **)(*(int *)piVar1[1] + 4))();
    }
    piVar1[1] = *piVar2;
    piVar1[2] = 500;
    (**(code **)(**(int **)(param_1 + 8) + 8))();
    *(int *)(param_1 + 0x44) = *(int *)(param_1 + 0x54) + 0xc;
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x438550  World::playEventSfx  (285 байт)  [high: Level_data_loading.cpp:1686. Коды 0..6: install, small, medium, big, verybig, levelstart, applause. Проверяет +0x8b; 0x478870 передаёт 6.]
void __thiscall World::playEventSfx(void *this,undefined4 param_1)

{
  int iVar1;
  int *piVar2;
  undefined *puVar3;
  int *unaff_retaddr;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  switch(param_1) {
  case 0:
    puVar3 = &STR_sfx_install1_wav;
    break;
  case 1:
    puVar3 = &STR_sfx_small1_wav;
    break;
  case 2:
    puVar3 = &STR_sfx_medium1_wav;
    break;
  case 3:
    puVar3 = &STR_sfx_big1_wav;
    break;
  case 4:
    puVar3 = &STR_sfx_verybig1_wav;
    break;
  case 5:
    puVar3 = &STR_sfx_levelstart_wav;
    break;
  case 6:
    puVar3 = &STR_sfx_applause_wav;
    break;
  default:
    goto switchD_0043857b_default;
  }
  if (*(char *)((int)this + 0x8b) != '\0') {
    iVar1 = World::random((int)this);
    piVar2 = FUN_00409820((undefined4 *)&stack0x00000000);
    piVar2 = (int *)*piVar2;
    if (piVar2 != (int *)0x0) {
      (**(code **)*piVar2)();
    }
    if (unaff_retaddr != (int *)0x0) {
      (**(code **)(*unaff_retaddr + 4))();
    }
    RefSlot::assignRetaining(piVar2 + 1,(int *)(puVar3 + iVar1 * 4));
    piVar2[3] = 0x3f000000;
    piVar2[2] = 0x3f800000;
    (**(code **)(**(int **)((int)this + 8) + 8))();
    (**(code **)(*piVar2 + 4))();
  }
switchD_0043857b_default:
  return;
}

// ===== 0x438690  World::postMusicCue  (199 байт)  [high: Level_data_loading.cpp:1742. Сообщение 0x4e0a1c содержит ссылку на музыку: levelstart в 0x43af30 и joke в 0x47bd00.]
void __thiscall World::postMusicCue(void *this,undefined4 *param_1)

{
  int *piVar1;
  
  piVar1 = operator_new(0xc);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    piVar1[1] = 0;
    *piVar1 = (int)&PTR_FUN_004e0a1c;
    piVar1[2] = 0;
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  local_4._0_1_ = 1;
  if (piVar1 != (int *)0x0) {
    (**(code **)*piVar1)();
  }
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if ((int *)piVar1[1] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[1] + 4))();
  }
  piVar1[1] = (int)param_1;
  (**(code **)(**(int **)((int)this + 8) + 8))();
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return;
}

// ===== 0x438760  World::postObjectMarker  (373 байт)  [high: Level_data_loading.cpp:1781. Ищет объект, передаёт marker в 0x445aa0 и копирует вычисленные X/Y в +0xc/+0x10 сообщения 0x4e0a28.]
void __thiscall World::postObjectMarker(void *this,undefined4 *param_1,undefined4 *param_2)

{
  int *piVar1;
  int *piVar2;
  int *local_24;
  int *local_20;
  int *local_1c;
  undefined1 *puStack_18;
  int aiStack_14 [2];
  
  local_20 = (int *)&stack0xffffffcc;
  Level::findGLObject(*(void **)((int)this + 4),&local_24,param_1);
  local_4._0_1_ = 2;
  if (local_24 != (int *)0x0) {
    piVar1 = operator_new(0x18);
    if (piVar1 == (int *)0x0) {
      piVar1 = (int *)0x0;
    }
    else {
      piVar1[1] = 0;
      piVar1[2] = 0;
      *piVar1 = (int)&PTR_FUN_004e0a28;
      piVar1[5] = 0;
    }
    local_20 = piVar1;
    if (piVar1 != (int *)0x0) {
      (**(code **)*piVar1)();
    }
    local_4._0_1_ = 3;
    local_1c = piVar1;
    if (piVar1 != (int *)0x0) {
      (**(code **)*piVar1)();
    }
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 4))();
    }
    if (param_1 != (undefined4 *)0x0) {
      (**(code **)*param_1)();
    }
    if ((int *)piVar1[1] != (int *)0x0) {
      (**(code **)(*(int *)piVar1[1] + 4))();
    }
    piVar1[1] = (int)param_1;
    if (param_2 != (undefined4 *)0x0) {
      (**(code **)*param_2)();
    }
    if ((int *)piVar1[2] != (int *)0x0) {
      (**(code **)(*(int *)piVar1[2] + 4))();
    }
    piVar1[2] = (int)param_2;
    piVar2 = FUN_00413f70((int *)&local_20,L"marker");
    puStack_18 = &stack0xffffffcc;
    local_4._0_1_ = 6;
    piVar2 = (int *)GLObject::getHotspotPosition(local_24,aiStack_14,(undefined4 *)*piVar2);
    piVar1[3] = *piVar2;
    piVar1[4] = piVar2[1];
    local_4._0_1_ = 5;
    if (local_20 != (int *)0x0) {
      (**(code **)(*local_20 + 4))();
    }
    puStack_18 = &stack0xffffffcc;
    (**(code **)(**(int **)((int)this + 8) + 8))();
    (**(code **)(*piVar1 + 4))();
  }
  if (local_24 != (int *)0x0) {
    (**(code **)(*local_24 + 4))();
  }
  return;
}

// ===== 0x4388e0  World::setActiveObjectAndSignalNeighbor  (339 байт)  [medium: Level_data_loading.cpp:1853. Сохраняет в +0x48 только существующий объект с битом 0x20, отправляет сравнение с neighbor. Назначение выбора и +0x4c не доказано.]
void __thiscall World::setActiveObjectAndSignalNeighbor(void *this,undefined4 *param_1,char param_2)

{
  bool bVar1;
  uint uVar2;
  int *piVar3;
  int *piStack_14;
  int *piStack_10;
  
  if ((*(char *)((int)this + 0x4c) != '\0') && (param_2 == '\0')) {
    return;
  }
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 0x48) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 0x48) + 4))();
  }
  *(undefined4 **)((int)this + 0x48) = param_1;
  if (param_1 != (undefined4 *)0x0) {
    piStack_14 = (int *)&stack0xffffffdc;
    Level::findGLObject(*(void **)((int)this + 4),&piStack_14,param_1);
    if ((piStack_14 == (int *)0x0) || (uVar2 = FUN_0043c2b0(piStack_14,0x20), uVar2 == 0)) {
      if (*(int **)((int)this + 0x48) != (int *)0x0) {
        (**(code **)(**(int **)((int)this + 0x48) + 4))();
      }
      *(undefined4 *)((int)this + 0x48) = 0;
    }
    if (piStack_14 != (int *)0x0) {
      (**(code **)(*piStack_14 + 4))();
    }
  }
  piVar3 = operator_new(0xc);
  if (piVar3 == (int *)0x0) {
    piVar3 = (int *)0x0;
  }
  else {
    *piVar3 = (int)&PTR_FUN_004e79e4;
    piVar3[2] = 0;
  }
  piStack_14 = piVar3;
  if (piVar3 != (int *)0x0) {
    (**(code **)*piVar3)();
  }
  local_4._0_1_ = 2;
  piStack_10 = piVar3;
  if (piVar3 != (int *)0x0) {
    (**(code **)*piVar3)();
  }
  if (piVar3 != (int *)0x0) {
    (**(code **)(*piVar3 + 4))();
  }
  piStack_14 = (int *)&stack0xffffffd8;
  bVar1 = wstring_equals(*(undefined4 **)((int)this + 0x48),STR_neighbor);
  *(bool *)(piVar3 + 1) = bVar1;
  piStack_14 = (int *)&stack0xffffffdc;
  (**(code **)(**(int **)((int)this + 8) + 8))();
  *(undefined1 *)((int)this + 0x4c) = param_1._0_1_;
  (**(code **)(*piVar3 + 4))();
  return;
}

// ===== 0x438a40  FUN_00438a40  (37 байт)
void __fastcall FUN_00438a40(void *param_1)

{
  *(int *)((int)param_1 + 0x18) = *(int *)((int)param_1 + 0x18) + -1;
  if ((*(int *)((int)param_1 + 0x18) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_00435a90((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x438a70  FUN_00438a70  (5 байт)
void __fastcall thunk_FUN_00435a90(int param_1)

{
  int iStack_4;
  
  iStack_4 = 2;
  if (*(int **)(param_1 + 0x14) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x14) + 4))();
  }
  *(undefined4 *)(param_1 + 0x14) = 0;
  iStack_4._0_1_ = 1;
  if (*(int **)(param_1 + 0xc) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0xc) + 4))();
  }
  *(undefined4 *)(param_1 + 0xc) = 0;
  iStack_4 = (uint)iStack_4._1_3_ << 8;
  if (*(int **)(param_1 + 8) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 8) + 4))();
  }
  *(undefined4 *)(param_1 + 8) = 0;
  iStack_4 = 0xffffffff;
  if (*(int **)(param_1 + 4) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 4) + 4))();
  }
  *(undefined4 *)(param_1 + 4) = 0;
  return;
}

// ===== 0x438a80  World::tickTimers  (269 байт)  [high: Level_data_loading.cpp:1957. Уменьшает +0x6c, +0x78 или +0x70; при ненулевом лимите отправляет elapsed/limit каждые 12 тактов и увеличивает +0x58.]
uint __fastcall World::tickTimers(void *param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int *piVar5;
  int *local_18;
  int *local_14;
  undefined1 *puStack_10;
  
  if (*(int *)((int)param_1 + 0x6c) != 0) {
    iVar3 = *(int *)((int)param_1 + 0x6c) + -1;
    *(int *)((int)param_1 + 0x6c) = iVar3;
    if (iVar3 == 0) {
      local_14 = (int *)&stack0xffffffd4;
      World::postNeighborIcon(param_1,(undefined4 *)0x0,(int *)0x0,(int *)0x0);
    }
  }
  if ((*(int *)((int)param_1 + 0x70) != 0) || (uVar4 = 0, *(int *)((int)param_1 + 0x78) != 0)) {
    if (*(int *)((int)param_1 + 0x78) == 0) {
      iVar3 = *(int *)((int)param_1 + 0x70) + -1;
      *(int *)((int)param_1 + 0x70) = iVar3;
      if (iVar3 == 0) {
        *(undefined1 *)((int)param_1 + 0x7c) = 0;
      }
    }
    else {
      *(int *)((int)param_1 + 0x78) = *(int *)((int)param_1 + 0x78) + -1;
    }
    uVar4 = World::postComboState((int)param_1);
  }
  uVar1 = *(uint *)((int)param_1 + 0x5c);
  if (uVar1 != 0) {
    uVar2 = *(uint *)((int)param_1 + 0x58);
    if (uVar1 < uVar2) {
      *(uint *)((int)param_1 + 0x58) = uVar1;
      uVar4 = uVar2;
    }
    else {
      uVar4 = uVar2 / 0xc;
      if (uVar2 % 0xc == 0) {
        piVar5 = makeLevelTimerMessage(&local_18);
        piVar5 = (int *)*piVar5;
        local_14 = piVar5;
        if (piVar5 != (int *)0x0) {
          (**(code **)*piVar5)();
        }
        if (local_18 != (int *)0x0) {
          (**(code **)(*local_18 + 4))();
        }
        piVar5[1] = *(int *)((int)param_1 + 0x58);
        puStack_10 = &stack0xffffffdc;
        piVar5[2] = *(int *)((int)param_1 + 0x5c);
        local_18 = (int *)0x0;
        (**(code **)(**(int **)((int)param_1 + 8) + 8))();
        uVar4 = (**(code **)(*piVar5 + 4))();
      }
    }
    *(int *)((int)param_1 + 0x58) = *(int *)((int)param_1 + 0x58) + 1;
  }
  return uVar4;
}

// ===== 0x438b90  World::extendCombo  (52 байт)  [high: Level_data_loading.cpp:2023. +0x70 = max(старое, аргумент), +0x74 = +0x84, +0x78 = 60; записывает флаг в +0x7c и вызывает 0x4381c0.]
void __thiscall World::extendCombo(void *this,uint param_1,undefined1 param_2)

{
  uint *puVar1;
  uint *puVar2;
  
  *(undefined4 *)((int)this + 0x74) = *(undefined4 *)((int)this + 0x84);
  puVar1 = (uint *)((int)this + 0x70);
  puVar2 = puVar1;
  if (*puVar1 <= param_1) {
    puVar2 = &param_1;
  }
  *puVar1 = *puVar2;
  *(undefined4 *)((int)this + 0x78) = 0x3c;
  *(undefined1 *)((int)this + 0x7c) = param_2;
  World::postComboState((int)this);
  return;
}

// ===== 0x438bd0  RefList::removeMatches  (101 байт)  [high: Level_data_loading.cpp:2043. Удаляет все узлы с совпадающей ссылкой, обновляет связи и счётчик; 0x438c80 передаёт список World+0x2c.]
void __thiscall RefList::removeMatches(void *this,int *param_1)

{
  int *piVar1;
  int *piVar2;
  int *_Memory;
  
  piVar1 = *(int **)((int)this + 4);
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*piVar1;
  }
  while (_Memory = piVar2, _Memory != piVar1) {
    if (_Memory[2] == *param_1) {
      piVar2 = (int *)*_Memory;
      if (_Memory != *(int **)((int)this + 4)) {
        *(int *)_Memory[1] = *_Memory;
        *(int *)(*_Memory + 4) = _Memory[1];
        FUN_004359c0((int)_Memory);
        _free(_Memory);
        *(int *)((int)this + 8) = *(int *)((int)this + 8) + -1;
      }
    }
    else {
      piVar2 = (int *)*_Memory;
    }
  }
  return;
}

// ===== 0x438c40  FUN_00438c40  (62 байт)
void FUN_00438c40(int *param_1)

{
  char cVar1;
  int *piVar2;
  
  cVar1 = *(char *)((int)param_1 + 0x15);
  while (cVar1 == '\0') {
    FUN_00438c40((int *)param_1[2]);
    piVar2 = (int *)*param_1;
    FUN_0044b620((int)param_1);
    _free(param_1);
    param_1 = piVar2;
    cVar1 = *(char *)((int)piVar2 + 0x15);
  }
  return;
}

// ===== 0x438c80  World::removeObject  (344 байт)  [high: Level_data_loading.cpp:2095. Сбрасывает бит 0x20, анимацию и убирает актёра из списка; в SwitchObjectsJobCallback перед 0x43ab40.]
void __thiscall World::removeObject(void *this,undefined4 *param_1)

{
  int *piVar1;
  uint uVar2;
  int *local_18;
  int *local_14;
  int *local_10;
  
  local_18 = (int *)&stack0xffffffd4;
  Level::findGLObject(*(void **)((int)this + 4),&local_18,param_1);
  local_4._0_1_ = 1;
  if (local_18 != (int *)0x0) {
    piVar1 = operator_new(0xc);
    if (piVar1 == (int *)0x0) {
      piVar1 = (int *)0x0;
    }
    else {
      piVar1[1] = 0;
      *piVar1 = (int)&PTR_FUN_004e095c;
      piVar1[2] = 0;
    }
    local_14 = piVar1;
    if (piVar1 != (int *)0x0) {
      (**(code **)*piVar1)();
    }
    local_4._0_1_ = 2;
    local_10 = piVar1;
    if (piVar1 != (int *)0x0) {
      (**(code **)*piVar1)();
    }
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 4))();
    }
    if (param_1 != (undefined4 *)0x0) {
      (**(code **)*param_1)();
    }
    if ((int *)piVar1[1] != (int *)0x0) {
      (**(code **)(*(int *)piVar1[1] + 4))();
    }
    local_14 = (int *)&stack0xffffffd4;
    piVar1[1] = (int)param_1;
    (**(code **)(**(int **)((int)this + 8) + 8))();
    FUN_0043c280(local_18,0x20,'\0');
    local_14 = (int *)&stack0xffffffd4;
    GLObject::setAnimationName(local_18,(undefined4 *)0x0);
    uVar2 = FUN_0043c2b0(local_18,1);
    if (uVar2 == 1) {
      local_14 = (int *)&stack0xffffffcc;
      Actor::interruptJobs(local_18,this,(int *)0x0,(int *)0x0);
      RefList::removeMatches((void *)((int)this + 0x2c),(int *)&local_18);
    }
    local_4._0_1_ = 1;
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 4))();
    }
  }
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  return;
}

// ===== 0x438de0  FUN_00438de0  (122 байт)
void FUN_00438de0(void)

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

// ===== 0x438e60  RefList::growSizeChecked  (171 байт)  [high: Level_data_loading.cpp:2186. Проверка 0x3fffffff и list<T> too long перед увеличением счётчика +8; используется в 0x439c40 и 0x439cd0.]
void __thiscall RefList::growSizeChecked(void *this,uint param_1)

{
  char *pcVar1;
  char *pcVar2;
  undefined1 local_50 [4];
  undefined1 local_4c;
  undefined4 local_3c;
  undefined4 local_38;
  undefined **local_34 [10];
  
  if (0x3fffffffU - *(int *)((int)this + 8) < param_1) {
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

// ===== 0x438f10  FUN_00438f10  (84 байт)
void __thiscall FUN_00438f10(void *this,undefined4 *param_1,int *param_2,int *param_3)

{
  int *_Memory;
  
  while (_Memory = param_2, _Memory != param_3) {
    param_2 = (int *)*_Memory;
    if (_Memory != *(int **)((int)this + 4)) {
      *(int *)_Memory[1] = *_Memory;
      *(int *)(*_Memory + 4) = _Memory[1];
      FUN_004371f0((int)_Memory);
      _free(_Memory);
      *(int *)((int)this + 8) = *(int *)((int)this + 8) + -1;
    }
  }
  *param_1 = _Memory;
  return;
}

// ===== 0x438f70  FUN_00438f70  (730 байт)
void __thiscall FUN_00438f70(void *this,undefined4 *param_1,int *param_2)

{
  int iVar1;
  int *_Memory;
  char *pcVar2;
  char *pcVar3;
  int *piVar4;
  undefined4 uVar5;
  int *piVar6;
  int *piVar7;
  int *piVar8;
  bool bVar9;
  undefined1 local_50 [4];
  undefined1 local_4c;
  undefined4 local_3c;
  undefined4 local_38;
  undefined **local_34 [10];
  
  _Memory = param_2;
  if (*(char *)((int)param_2 + 0x15) != '\0') {
    local_38 = 0xf;
    local_3c = 0;
    local_4c = 0;
    pcVar2 = "invalid map/set<T> iterator";
    do {
      pcVar3 = pcVar2;
      pcVar2 = pcVar3 + 1;
    } while (*pcVar3 != '\0');
    FUN_00404530(local_50,(undefined4 *)"invalid map/set<T> iterator",(uint)(pcVar3 + -0x4e6e88));
    FUN_00403fa0(local_34,local_50);
    local_34[0] = &PTR_FUN_004e5c70;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_34,&DAT_4f7f10);
  }
  FUN_00435860((int *)&param_2);
  piVar7 = (int *)*_Memory;
  piVar6 = _Memory + 2;
  piVar4 = _Memory;
  if (*(char *)((int)piVar7 + 0x15) == '\0') {
    if (*(char *)(*piVar6 + 0x15) != '\0') goto LAB_00439026;
    piVar6 = param_2 + 2;
    piVar4 = param_2;
  }
  piVar7 = (int *)*piVar6;
LAB_00439026:
  if (piVar4 == _Memory) {
    piVar8 = (int *)_Memory[1];
    if (*(char *)((int)piVar7 + 0x15) == '\0') {
      piVar7[1] = (int)piVar8;
    }
    if (*(int **)(*(int *)((int)this + 4) + 4) == _Memory) {
      *(int **)(*(int *)((int)this + 4) + 4) = piVar7;
    }
    else if ((int *)*piVar8 == _Memory) {
      *piVar8 = (int)piVar7;
    }
    else {
      piVar8[2] = (int)piVar7;
    }
    piVar6 = *(int **)((int)this + 4);
    if ((int *)*piVar6 == _Memory) {
      piVar4 = piVar8;
      if (*(char *)((int)piVar7 + 0x15) == '\0') {
        piVar4 = (int *)FUN_00435840(piVar7);
      }
      *piVar6 = (int)piVar4;
    }
    iVar1 = *(int *)((int)this + 4);
    if (*(int **)(iVar1 + 8) == _Memory) {
      if (*(char *)((int)piVar7 + 0x15) == '\0') {
        uVar5 = FUN_00435820((int)piVar7);
        *(undefined4 *)(iVar1 + 8) = uVar5;
      }
      else {
        *(int **)(iVar1 + 8) = piVar8;
      }
    }
  }
  else {
    *(int **)(*_Memory + 4) = piVar4;
    *piVar4 = *_Memory;
    piVar8 = piVar4;
    if (piVar4 != (int *)_Memory[2]) {
      piVar8 = (int *)piVar4[1];
      if (*(char *)((int)piVar7 + 0x15) == '\0') {
        piVar7[1] = (int)piVar8;
      }
      *piVar8 = (int)piVar7;
      *piVar6 = _Memory[2];
      *(int **)(_Memory[2] + 4) = piVar4;
    }
    if (*(int **)(*(int *)((int)this + 4) + 4) == _Memory) {
      *(int **)(*(int *)((int)this + 4) + 4) = piVar4;
    }
    else {
      piVar6 = (int *)_Memory[1];
      if ((int *)*piVar6 == _Memory) {
        *piVar6 = (int)piVar4;
      }
      else {
        piVar6[2] = (int)piVar4;
      }
    }
    piVar4[1] = _Memory[1];
    iVar1 = piVar4[5];
    *(char *)(piVar4 + 5) = (char)_Memory[5];
    *(char *)(_Memory + 5) = (char)iVar1;
  }
  if ((char)_Memory[5] == '\x01') {
    if (piVar7 != *(int **)(*(int *)((int)this + 4) + 4)) {
      do {
        if ((char)piVar7[5] != '\x01') break;
        piVar6 = (int *)*piVar8;
        if (piVar7 == piVar6) {
          piVar6 = (int *)piVar8[2];
          if ((char)piVar6[5] == '\0') {
            *(undefined1 *)(piVar6 + 5) = 1;
            *(undefined1 *)(piVar8 + 5) = 0;
            FUN_0043e8d0(this,(int)piVar8);
            piVar6 = (int *)piVar8[2];
          }
          if (*(char *)((int)piVar6 + 0x15) == '\0') {
            if ((*(char *)(*piVar6 + 0x14) != '\x01') || (*(char *)(piVar6[2] + 0x14) != '\x01')) {
              if (*(char *)(piVar6[2] + 0x14) == '\x01') {
                *(undefined1 *)(*piVar6 + 0x14) = 1;
                *(undefined1 *)(piVar6 + 5) = 0;
                FUN_0043e5c0(this,piVar6);
                piVar6 = (int *)piVar8[2];
              }
              *(char *)(piVar6 + 5) = (char)piVar8[5];
              *(undefined1 *)(piVar8 + 5) = 1;
              *(undefined1 *)(piVar6[2] + 0x14) = 1;
              FUN_0043e8d0(this,(int)piVar8);
              break;
            }
LAB_004391ba:
            *(undefined1 *)(piVar6 + 5) = 0;
          }
        }
        else {
          if ((char)piVar6[5] == '\0') {
            *(undefined1 *)(piVar6 + 5) = 1;
            *(undefined1 *)(piVar8 + 5) = 0;
            FUN_0043e5c0(this,piVar8);
            piVar6 = (int *)*piVar8;
          }
          if (*(char *)((int)piVar6 + 0x15) == '\0') {
            if ((*(char *)(piVar6[2] + 0x14) == '\x01') && (*(char *)(*piVar6 + 0x14) == '\x01'))
            goto LAB_004391ba;
            if (*(char *)(*piVar6 + 0x14) == '\x01') {
              *(undefined1 *)(piVar6[2] + 0x14) = 1;
              *(undefined1 *)(piVar6 + 5) = 0;
              FUN_0043e8d0(this,(int)piVar6);
              piVar6 = (int *)*piVar8;
            }
            *(char *)(piVar6 + 5) = (char)piVar8[5];
            *(undefined1 *)(piVar8 + 5) = 1;
            *(undefined1 *)(*piVar6 + 0x14) = 1;
            FUN_0043e5c0(this,piVar8);
            break;
          }
        }
        bVar9 = piVar8 != *(int **)(*(int *)((int)this + 4) + 4);
        piVar7 = piVar8;
        piVar8 = (int *)piVar8[1];
      } while (bVar9);
    }
    *(undefined1 *)(piVar7 + 5) = 1;
  }
  FUN_00437200(_Memory + 3);
  _free(_Memory);
  if (*(int *)((int)this + 8) != 0) {
    *(int *)((int)this + 8) = *(int *)((int)this + 8) + -1;
  }
  *param_1 = param_2;
  return;
}

// ===== 0x439250  FUN_00439250  (741 байт)
void __thiscall FUN_00439250(void *this,undefined4 *param_1,int *param_2)

{
  int iVar1;
  int *_Memory;
  char *pcVar2;
  char *pcVar3;
  int *piVar4;
  undefined4 uVar5;
  int *piVar6;
  int *piVar7;
  int *piVar8;
  bool bVar9;
  undefined1 local_50 [4];
  undefined1 local_4c;
  undefined4 local_3c;
  undefined4 local_38;
  undefined **local_34 [10];
  
  _Memory = param_2;
  if (*(char *)((int)param_2 + 0x15) != '\0') {
    local_38 = 0xf;
    local_3c = 0;
    local_4c = 0;
    pcVar2 = "invalid map/set<T> iterator";
    do {
      pcVar3 = pcVar2;
      pcVar2 = pcVar3 + 1;
    } while (*pcVar3 != '\0');
    FUN_00404530(local_50,(undefined4 *)"invalid map/set<T> iterator",(uint)(pcVar3 + -0x4e6e88));
    FUN_00403fa0(local_34,local_50);
    local_34[0] = &PTR_FUN_004e5c70;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_34,&DAT_4f7f10);
  }
  FUN_00435860((int *)&param_2);
  piVar7 = (int *)*_Memory;
  piVar6 = _Memory + 2;
  piVar4 = _Memory;
  if (*(char *)((int)piVar7 + 0x15) == '\0') {
    if (*(char *)(*piVar6 + 0x15) != '\0') goto LAB_00439306;
    piVar6 = param_2 + 2;
    piVar4 = param_2;
  }
  piVar7 = (int *)*piVar6;
LAB_00439306:
  if (piVar4 == _Memory) {
    piVar8 = (int *)_Memory[1];
    if (*(char *)((int)piVar7 + 0x15) == '\0') {
      piVar7[1] = (int)piVar8;
    }
    if (*(int **)(*(int *)((int)this + 4) + 4) == _Memory) {
      *(int **)(*(int *)((int)this + 4) + 4) = piVar7;
    }
    else if ((int *)*piVar8 == _Memory) {
      *piVar8 = (int)piVar7;
    }
    else {
      piVar8[2] = (int)piVar7;
    }
    piVar6 = *(int **)((int)this + 4);
    if ((int *)*piVar6 == _Memory) {
      piVar4 = piVar8;
      if (*(char *)((int)piVar7 + 0x15) == '\0') {
        piVar4 = (int *)FUN_00435840(piVar7);
      }
      *piVar6 = (int)piVar4;
    }
    iVar1 = *(int *)((int)this + 4);
    if (*(int **)(iVar1 + 8) == _Memory) {
      if (*(char *)((int)piVar7 + 0x15) == '\0') {
        uVar5 = FUN_00435820((int)piVar7);
        *(undefined4 *)(iVar1 + 8) = uVar5;
      }
      else {
        *(int **)(iVar1 + 8) = piVar8;
      }
    }
  }
  else {
    *(int **)(*_Memory + 4) = piVar4;
    *piVar4 = *_Memory;
    piVar8 = piVar4;
    if (piVar4 != (int *)_Memory[2]) {
      piVar8 = (int *)piVar4[1];
      if (*(char *)((int)piVar7 + 0x15) == '\0') {
        piVar7[1] = (int)piVar8;
      }
      *piVar8 = (int)piVar7;
      *piVar6 = _Memory[2];
      *(int **)(_Memory[2] + 4) = piVar4;
    }
    if (*(int **)(*(int *)((int)this + 4) + 4) == _Memory) {
      *(int **)(*(int *)((int)this + 4) + 4) = piVar4;
    }
    else {
      piVar6 = (int *)_Memory[1];
      if ((int *)*piVar6 == _Memory) {
        *piVar6 = (int)piVar4;
      }
      else {
        piVar6[2] = (int)piVar4;
      }
    }
    piVar4[1] = _Memory[1];
    iVar1 = piVar4[5];
    *(char *)(piVar4 + 5) = (char)_Memory[5];
    *(char *)(_Memory + 5) = (char)iVar1;
  }
  if ((char)_Memory[5] == '\x01') {
    if (piVar7 != *(int **)(*(int *)((int)this + 4) + 4)) {
      do {
        if ((char)piVar7[5] != '\x01') break;
        piVar6 = (int *)*piVar8;
        if (piVar7 == piVar6) {
          piVar6 = (int *)piVar8[2];
          if ((char)piVar6[5] == '\0') {
            *(undefined1 *)(piVar6 + 5) = 1;
            *(undefined1 *)(piVar8 + 5) = 0;
            FUN_0043e8d0(this,(int)piVar8);
            piVar6 = (int *)piVar8[2];
          }
          if (*(char *)((int)piVar6 + 0x15) == '\0') {
            if ((*(char *)(*piVar6 + 0x14) != '\x01') || (*(char *)(piVar6[2] + 0x14) != '\x01')) {
              if (*(char *)(piVar6[2] + 0x14) == '\x01') {
                *(undefined1 *)(*piVar6 + 0x14) = 1;
                *(undefined1 *)(piVar6 + 5) = 0;
                FUN_0043e5c0(this,piVar6);
                piVar6 = (int *)piVar8[2];
              }
              *(char *)(piVar6 + 5) = (char)piVar8[5];
              *(undefined1 *)(piVar8 + 5) = 1;
              *(undefined1 *)(piVar6[2] + 0x14) = 1;
              FUN_0043e8d0(this,(int)piVar8);
              break;
            }
LAB_0043949a:
            *(undefined1 *)(piVar6 + 5) = 0;
          }
        }
        else {
          if ((char)piVar6[5] == '\0') {
            *(undefined1 *)(piVar6 + 5) = 1;
            *(undefined1 *)(piVar8 + 5) = 0;
            FUN_0043e5c0(this,piVar8);
            piVar6 = (int *)*piVar8;
          }
          if (*(char *)((int)piVar6 + 0x15) == '\0') {
            if ((*(char *)(piVar6[2] + 0x14) == '\x01') && (*(char *)(*piVar6 + 0x14) == '\x01'))
            goto LAB_0043949a;
            if (*(char *)(*piVar6 + 0x14) == '\x01') {
              *(undefined1 *)(piVar6[2] + 0x14) = 1;
              *(undefined1 *)(piVar6 + 5) = 0;
              FUN_0043e8d0(this,(int)piVar6);
              piVar6 = (int *)*piVar8;
            }
            *(char *)(piVar6 + 5) = (char)piVar8[5];
            *(undefined1 *)(piVar8 + 5) = 1;
            *(undefined1 *)(*piVar6 + 0x14) = 1;
            FUN_0043e5c0(this,piVar8);
            break;
          }
        }
        bVar9 = piVar8 != *(int **)(*(int *)((int)this + 4) + 4);
        piVar7 = piVar8;
        piVar8 = (int *)piVar8[1];
      } while (bVar9);
    }
    *(undefined1 *)(piVar7 + 5) = 1;
  }
  if ((int *)_Memory[4] != (int *)0x0) {
    (**(code **)(*(int *)_Memory[4] + 4))();
  }
  _Memory[4] = 0;
  _free(_Memory);
  if (*(int *)((int)this + 8) != 0) {
    *(int *)((int)this + 8) = *(int *)((int)this + 8) + -1;
  }
  *param_1 = param_2;
  return;
}

// ===== 0x439540  FUN_00439540  (62 байт)
void FUN_00439540(int *param_1)

{
  char cVar1;
  int *piVar2;
  
  cVar1 = *(char *)((int)param_1 + 0x15);
  while (cVar1 == '\0') {
    FUN_00439540((int *)param_1[2]);
    piVar2 = (int *)*param_1;
    FUN_00437520((int)param_1);
    _free(param_1);
    param_1 = piVar2;
    cVar1 = *(char *)((int)piVar2 + 0x15);
  }
  return;
}

// ===== 0x439580  FUN_00439580  (62 байт)
void FUN_00439580(int *param_1)

{
  char cVar1;
  int *piVar2;
  
  cVar1 = *(char *)((int)param_1 + 0x15);
  while (cVar1 == '\0') {
    FUN_00439580((int *)param_1[2]);
    piVar2 = (int *)*param_1;
    FUN_00437520((int)param_1);
    _free(param_1);
    param_1 = piVar2;
    cVar1 = *(char *)((int)piVar2 + 0x15);
  }
  return;
}

// ===== 0x4395c0  FUN_004395c0  (62 байт)
void FUN_004395c0(int *param_1)

{
  char cVar1;
  int *piVar2;
  
  cVar1 = *(char *)((int)param_1 + 0x15);
  while (cVar1 == '\0') {
    FUN_004395c0((int *)param_1[2]);
    piVar2 = (int *)*param_1;
    FUN_00437520((int)param_1);
    _free(param_1);
    param_1 = piVar2;
    cVar1 = *(char *)((int)piVar2 + 0x15);
  }
  return;
}

// ===== 0x439600  World::destroy  (453 байт)  [high: Level_data_loading.cpp:2657. Восстанавливает vtable 0x4e0a78, освобождает список +0x30, ссылки и подобъект +0x8c; обратная сторона 0x43bb90 и 0x43bd30.]
void __fastcall World::destroy(undefined4 *param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 uStack_10;
  
  *param_1 = &PTR_LAB_004e0a78;
  FUN_004196e0(param_1 + 0x23);
  local_4._0_1_ = 0xf;
  if ((int *)param_1[0x1a] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0x1a] + 4))();
  }
  param_1[0x1a] = 0;
  local_4._0_1_ = 0xe;
  if ((int *)param_1[0x14] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0x14] + 4))();
  }
  param_1[0x14] = 0;
  local_4._0_1_ = 0xd;
  if ((int *)param_1[0x12] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0x12] + 4))();
  }
  param_1[0x12] = 0;
  local_4._0_1_ = 0xc;
  if ((int *)param_1[0x10] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0x10] + 4))();
  }
  param_1[0x10] = 0;
  local_4._0_1_ = 0xb;
  if ((int *)param_1[0xf] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0xf] + 4))();
  }
  param_1[0xf] = 0;
  local_4._0_1_ = 10;
  if ((int *)param_1[0xe] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0xe] + 4))();
  }
  param_1[0xe] = 0;
  piVar1 = (int *)param_1[0xc];
  local_4._0_1_ = 9;
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*piVar1;
  }
  FUN_00441890(param_1 + 0xb,&uStack_10,piVar2,piVar1);
  _free((void *)param_1[0xc]);
  param_1[0xc] = 0;
  param_1[0xd] = 0;
  local_4._0_1_ = 8;
  if ((int *)param_1[10] != (int *)0x0) {
    (**(code **)(*(int *)param_1[10] + 4))();
  }
  param_1[10] = 0;
  local_4._0_1_ = 7;
  if ((int *)param_1[9] != (int *)0x0) {
    (**(code **)(*(int *)param_1[9] + 4))();
  }
  param_1[9] = 0;
  local_4._0_1_ = 6;
  if ((int *)param_1[8] != (int *)0x0) {
    (**(code **)(*(int *)param_1[8] + 4))();
  }
  param_1[8] = 0;
  local_4._0_1_ = 5;
  if ((int *)param_1[7] != (int *)0x0) {
    (**(code **)(*(int *)param_1[7] + 4))();
  }
  param_1[7] = 0;
  local_4._0_1_ = 4;
  if ((int *)param_1[6] != (int *)0x0) {
    (**(code **)(*(int *)param_1[6] + 4))();
  }
  param_1[6] = 0;
  local_4._0_1_ = 3;
  if ((int *)param_1[5] != (int *)0x0) {
    (**(code **)(*(int *)param_1[5] + 4))();
  }
  param_1[5] = 0;
  local_4._0_1_ = 2;
  if ((int *)param_1[4] != (int *)0x0) {
    (**(code **)(*(int *)param_1[4] + 4))();
  }
  param_1[4] = 0;
  local_4._0_1_ = 1;
  if ((int *)param_1[3] != (int *)0x0) {
    (**(code **)(*(int *)param_1[3] + 4))();
  }
  param_1[3] = 0;
  if ((int *)param_1[2] != (int *)0x0) {
    (**(code **)(*(int *)param_1[2] + 4))();
  }
  param_1[2] = 0;
  if ((int *)param_1[1] != (int *)0x0) {
    (**(code **)(*(int *)param_1[1] + 4))();
  }
  param_1[1] = 0;
  return;
}

// ===== 0x439870  FUN_00439870  (142 байт)
void __fastcall FUN_00439870(int param_1)

{
  
  if (*(int **)(param_1 + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x18) + 4))();
  }
  *(undefined4 *)(param_1 + 0x18) = 0;
  if (*(int **)(param_1 + 0x14) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x14) + 4))();
  }
  *(undefined4 *)(param_1 + 0x14) = 0;
  if (*(int **)(param_1 + 8) != (int *)0x0) {
    FUN_00443d60(*(int **)(param_1 + 8),*(int **)(param_1 + 0xc));
    _free(*(void **)(param_1 + 8));
  }
  *(undefined4 *)(param_1 + 8) = 0;
  *(undefined4 *)(param_1 + 0xc) = 0;
  *(undefined4 *)(param_1 + 0x10) = 0;
  return;
}

// ===== 0x439900  FUN_00439900  (183 байт)
void __thiscall FUN_00439900(void *this,undefined4 *param_1,int *param_2,int *param_3)

{
  char cVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  int *piVar5;
  int *piVar6;
  
  piVar4 = param_3;
  piVar6 = *(int **)((int)this + 4);
  piVar2 = param_2;
  if ((param_2 == (int *)*piVar6) && (param_3 == piVar6)) {
    FUN_00438c40((int *)piVar6[1]);
    *(int *)(*(int *)((int)this + 4) + 4) = *(int *)((int)this + 4);
    *(undefined4 *)((int)this + 8) = 0;
    *(undefined4 *)*(undefined4 *)((int)this + 4) = *(undefined4 *)((int)this + 4);
    *(int *)(*(int *)((int)this + 4) + 8) = *(int *)((int)this + 4);
    *param_1 = **(undefined4 **)((int)this + 4);
    return;
  }
  while (piVar2 != piVar4) {
    piVar6 = piVar2;
    if (*(char *)((int)piVar2 + 0x15) == '\0') {
      piVar6 = (int *)piVar2[2];
      if (*(char *)((int)piVar6 + 0x15) == '\0') {
        cVar1 = *(char *)(*piVar6 + 0x15);
        piVar3 = (int *)*piVar6;
        while (cVar1 == '\0') {
          cVar1 = *(char *)(*piVar3 + 0x15);
          piVar6 = piVar3;
          piVar3 = (int *)*piVar3;
        }
      }
      else {
        cVar1 = *(char *)(piVar2[1] + 0x15);
        piVar5 = (int *)piVar2[1];
        piVar3 = piVar2;
        while ((piVar6 = piVar5, cVar1 == '\0' && (piVar3 == (int *)piVar6[2]))) {
          cVar1 = *(char *)(piVar6[1] + 0x15);
          piVar5 = (int *)piVar6[1];
          piVar3 = piVar6;
        }
      }
    }
    FUN_00439250(this,&param_2,piVar2);
    piVar2 = piVar6;
  }
  *param_1 = piVar2;
  return;
}

// ===== 0x4399c0  FUN_004399c0  (60 байт)
void __fastcall FUN_004399c0(void *param_1)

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
  FUN_00438f10(param_1,&local_4,piVar2,piVar1);
  _free(*(void **)((int)param_1 + 4));
  *(undefined4 *)((int)param_1 + 4) = 0;
  *(undefined4 *)((int)param_1 + 8) = 0;
  return;
}

// ===== 0x439a00  FUN_00439a00  (183 байт)
void __thiscall FUN_00439a00(void *this,undefined4 *param_1,int *param_2,int *param_3)

{
  char cVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  int *piVar5;
  int *piVar6;
  
  piVar4 = param_3;
  piVar6 = *(int **)((int)this + 4);
  piVar2 = param_2;
  if ((param_2 == (int *)*piVar6) && (param_3 == piVar6)) {
    FUN_00439540((int *)piVar6[1]);
    *(int *)(*(int *)((int)this + 4) + 4) = *(int *)((int)this + 4);
    *(undefined4 *)((int)this + 8) = 0;
    *(undefined4 *)*(undefined4 *)((int)this + 4) = *(undefined4 *)((int)this + 4);
    *(int *)(*(int *)((int)this + 4) + 8) = *(int *)((int)this + 4);
    *param_1 = **(undefined4 **)((int)this + 4);
    return;
  }
  while (piVar2 != piVar4) {
    piVar6 = piVar2;
    if (*(char *)((int)piVar2 + 0x15) == '\0') {
      piVar6 = (int *)piVar2[2];
      if (*(char *)((int)piVar6 + 0x15) == '\0') {
        cVar1 = *(char *)(*piVar6 + 0x15);
        piVar3 = (int *)*piVar6;
        while (cVar1 == '\0') {
          cVar1 = *(char *)(*piVar3 + 0x15);
          piVar6 = piVar3;
          piVar3 = (int *)*piVar3;
        }
      }
      else {
        cVar1 = *(char *)(piVar2[1] + 0x15);
        piVar5 = (int *)piVar2[1];
        piVar3 = piVar2;
        while ((piVar6 = piVar5, cVar1 == '\0' && (piVar3 == (int *)piVar6[2]))) {
          cVar1 = *(char *)(piVar6[1] + 0x15);
          piVar5 = (int *)piVar6[1];
          piVar3 = piVar6;
        }
      }
    }
    FUN_00438f70(this,&param_2,piVar2);
    piVar2 = piVar6;
  }
  *param_1 = piVar2;
  return;
}

// ===== 0x439ac0  FUN_00439ac0  (183 байт)
void __thiscall FUN_00439ac0(void *this,undefined4 *param_1,int *param_2,int *param_3)

{
  char cVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  int *piVar5;
  int *piVar6;
  
  piVar4 = param_3;
  piVar6 = *(int **)((int)this + 4);
  piVar2 = param_2;
  if ((param_2 == (int *)*piVar6) && (param_3 == piVar6)) {
    FUN_00439580((int *)piVar6[1]);
    *(int *)(*(int *)((int)this + 4) + 4) = *(int *)((int)this + 4);
    *(undefined4 *)((int)this + 8) = 0;
    *(undefined4 *)*(undefined4 *)((int)this + 4) = *(undefined4 *)((int)this + 4);
    *(int *)(*(int *)((int)this + 4) + 8) = *(int *)((int)this + 4);
    *param_1 = **(undefined4 **)((int)this + 4);
    return;
  }
  while (piVar2 != piVar4) {
    piVar6 = piVar2;
    if (*(char *)((int)piVar2 + 0x15) == '\0') {
      piVar6 = (int *)piVar2[2];
      if (*(char *)((int)piVar6 + 0x15) == '\0') {
        cVar1 = *(char *)(*piVar6 + 0x15);
        piVar3 = (int *)*piVar6;
        while (cVar1 == '\0') {
          cVar1 = *(char *)(*piVar3 + 0x15);
          piVar6 = piVar3;
          piVar3 = (int *)*piVar3;
        }
      }
      else {
        cVar1 = *(char *)(piVar2[1] + 0x15);
        piVar5 = (int *)piVar2[1];
        piVar3 = piVar2;
        while ((piVar6 = piVar5, cVar1 == '\0' && (piVar3 == (int *)piVar6[2]))) {
          cVar1 = *(char *)(piVar6[1] + 0x15);
          piVar5 = (int *)piVar6[1];
          piVar3 = piVar6;
        }
      }
    }
    FUN_00438f70(this,&param_2,piVar2);
    piVar2 = piVar6;
  }
  *param_1 = piVar2;
  return;
}

// ===== 0x439b80  FUN_00439b80  (183 байт)
void __thiscall FUN_00439b80(void *this,undefined4 *param_1,int *param_2,int *param_3)

{
  char cVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  int *piVar5;
  int *piVar6;
  
  piVar4 = param_3;
  piVar6 = *(int **)((int)this + 4);
  piVar2 = param_2;
  if ((param_2 == (int *)*piVar6) && (param_3 == piVar6)) {
    FUN_004395c0((int *)piVar6[1]);
    *(int *)(*(int *)((int)this + 4) + 4) = *(int *)((int)this + 4);
    *(undefined4 *)((int)this + 8) = 0;
    *(undefined4 *)*(undefined4 *)((int)this + 4) = *(undefined4 *)((int)this + 4);
    *(int *)(*(int *)((int)this + 4) + 8) = *(int *)((int)this + 4);
    *param_1 = **(undefined4 **)((int)this + 4);
    return;
  }
  while (piVar2 != piVar4) {
    piVar6 = piVar2;
    if (*(char *)((int)piVar2 + 0x15) == '\0') {
      piVar6 = (int *)piVar2[2];
      if (*(char *)((int)piVar6 + 0x15) == '\0') {
        cVar1 = *(char *)(*piVar6 + 0x15);
        piVar3 = (int *)*piVar6;
        while (cVar1 == '\0') {
          cVar1 = *(char *)(*piVar3 + 0x15);
          piVar6 = piVar3;
          piVar3 = (int *)*piVar3;
        }
      }
      else {
        cVar1 = *(char *)(piVar2[1] + 0x15);
        piVar5 = (int *)piVar2[1];
        piVar3 = piVar2;
        while ((piVar6 = piVar5, cVar1 == '\0' && (piVar3 == (int *)piVar6[2]))) {
          cVar1 = *(char *)(piVar6[1] + 0x15);
          piVar5 = (int *)piVar6[1];
          piVar3 = piVar6;
        }
      }
    }
    FUN_00438f70(this,&param_2,piVar2);
    piVar2 = piVar6;
  }
  *param_1 = piVar2;
  return;
}

// ===== 0x439c40  World::appendActor  (138 байт)  [high: Level_data_loading.cpp:3022. Вставляет узел перед головой списка +0x30 через 0x436fc0. Вызывается 0x439fe0 для флага 1 после установки 0x20.]
void __thiscall World::appendActor(void *this,int *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  int *local_10;
  
  local_10 = param_1;
  if (param_1 != (int *)0x0) {
    (**(code **)*param_1)();
  }
  iVar1 = *(int *)((int)this + 0x30);
  local_4._0_1_ = 1;
  puVar2 = RefList::makeNode(iVar1,*(undefined4 *)(iVar1 + 4),(int *)&local_10);
  RefList::growSizeChecked((void *)((int)this + 0x2c),1);
  *(undefined4 **)(iVar1 + 4) = puVar2;
  *(undefined4 **)puVar2[1] = puVar2;
  if (param_1 != (int *)0x0) {
    (**(code **)(*param_1 + 4))();
  }
  return;
}

// ===== 0x439cd0  World::update  (362 байт)  [high: Level_data_loading.cpp:3046. Снимок списка актёров, 0x436bb0 и 0x444db0 в цикле; изменённый конечный режим пишет в +0x80 и вызывает 0x437de0.]
void __fastcall World::update(int *param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 *puVar3;
  int iVar4;
  int *piVar5;
  int local_20;
  undefined1 *local_1c;
  undefined1 local_18 [4];
  int *local_14;
  int local_10;
  
  local_20 = param_1[0x20];
  piVar2 = (int *)FUN_00441090();
  piVar5 = (int *)0x0;
  local_10 = 0;
  if ((undefined4 *)param_1[0xc] != (undefined4 *)0x0) {
    piVar5 = *(int **)param_1[0xc];
  }
  local_14 = piVar2;
  if (piVar5 != (int *)param_1[0xc]) {
    do {
      piVar1 = local_14 + 1;
      puVar3 = RefList::makeNode(local_14,local_14[1],piVar5 + 2);
      RefList::growSizeChecked(local_18,1);
      piVar2 = local_14;
      *piVar1 = (int)puVar3;
      *(undefined4 **)puVar3[1] = puVar3;
      piVar5 = (int *)*piVar5;
    } while (piVar5 != (int *)param_1[0xc]);
    while (local_10 != 0) {
      if ((local_20 == 0) || (local_20 == 1)) {
        local_20 = World::computeMode((int)param_1);
      }
      local_1c = &stack0xffffffcc;
      if (piVar2 == (int *)0x0) {
        iVar4 = 0;
      }
      else {
        iVar4 = *piVar2;
      }
      Actor::updateJobs(*(void **)(iVar4 + 8),param_1);
      if ((piVar2 != (int *)0x0) && (piVar5 = (int *)*piVar2, piVar5 != piVar2)) {
        *(int *)piVar5[1] = *piVar5;
        *(int *)(*piVar5 + 4) = piVar5[1];
        if ((int *)piVar5[2] != (int *)0x0) {
          (**(code **)(*(int *)piVar5[2] + 4))();
        }
        piVar5[2] = 0;
        _free(piVar5);
        local_10 = local_10 + -1;
      }
    }
  }
  local_10 = 0;
  if (((local_20 != 0) && (local_20 != 1)) && (local_20 != param_1[0x20])) {
    param_1[0x20] = local_20;
    World::notifyMode((int)param_1);
  }
  if (piVar2 == (int *)0x0) {
    piVar5 = (int *)0x0;
  }
  else {
    piVar5 = (int *)*piVar2;
  }
  FUN_00441890(local_18,&local_1c,piVar5,piVar2);
  _free(local_14);
  return;
}

// ===== 0x439e40  FUN_00439e40  (37 байт)
void __fastcall FUN_00439e40(void *param_1)

{
  *(int *)((int)param_1 + 0x20) = *(int *)((int)param_1 + 0x20) + -1;
  if ((*(int *)((int)param_1 + 0x20) == 0) && (param_1 != (void *)0x0)) {
    thunk_FUN_00439870((int)param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x439e70  FUN_00439e70  (5 байт)
void __fastcall thunk_FUN_00439870(int param_1)

{
  uint uStack_4;
  
  uStack_4 = 1;
  if (*(int **)(param_1 + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x18) + 4))();
  }
  *(undefined4 *)(param_1 + 0x18) = 0;
  uStack_4 = uStack_4 & 0xffffff00;
  if (*(int **)(param_1 + 0x14) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x14) + 4))();
  }
  *(undefined4 *)(param_1 + 0x14) = 0;
  uStack_4 = 0xffffffff;
  if (*(int **)(param_1 + 8) != (int *)0x0) {
    FUN_00443d60(*(int **)(param_1 + 8),*(int **)(param_1 + 0xc));
    _free(*(void **)(param_1 + 8));
  }
  *(undefined4 *)(param_1 + 8) = 0;
  *(undefined4 *)(param_1 + 0xc) = 0;
  *(undefined4 *)(param_1 + 0x10) = 0;
  return;
}

// ===== 0x439e80  ScriptQueue::initLists  (116 байт)  [high: Level_data_loading.cpp:3158. Создаёт головы трёх списков +8/+0x14/+0x20. Объект 0x43b5d0 записан в World+0x10 и передан в 0x472390.]
undefined4 * __fastcall ScriptQueue::initLists(undefined4 *param_1)

{
  undefined4 uVar1;
  
  *param_1 = &PTR_LAB_004e6e78;
  uVar1 = FUN_00437050();
  param_1[2] = uVar1;
  param_1[3] = 0;
  uVar1 = FUN_00437070();
  param_1[5] = uVar1;
  param_1[6] = 0;
  uVar1 = FUN_00437050();
  param_1[8] = uVar1;
  param_1[9] = 0;
  return param_1;
}

// ===== 0x439f00  ScriptQueue::destroyLists  (217 байт)  [high: Level_data_loading.cpp:3177. В обратном порядке очищает три списка 0x439e80, освобождает головы и обнуляет размеры. Вызов через thunk из 0x43b650.]
void __fastcall ScriptQueue::destroyLists(int param_1)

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
  FUN_00438f10((void *)(param_1 + 0x1c),&local_10,piVar2,piVar1);
  _free(*(void **)(param_1 + 0x20));
  *(undefined4 *)(param_1 + 0x20) = 0;
  *(undefined4 *)(param_1 + 0x24) = 0;
  piVar1 = *(int **)(param_1 + 0x14);
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*piVar1;
  }
  FUN_00441890((void *)(param_1 + 0x10),&local_10,piVar2,piVar1);
  _free(*(void **)(param_1 + 0x14));
  *(undefined4 *)(param_1 + 0x14) = 0;
  *(undefined4 *)(param_1 + 0x18) = 0;
  piVar1 = *(int **)(param_1 + 8);
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)*piVar1;
  }
  FUN_00438f10((void *)(param_1 + 4),&local_10,piVar2,piVar1);
  _free(*(void **)(param_1 + 8));
  *(undefined4 *)(param_1 + 8) = 0;
  *(undefined4 *)(param_1 + 0xc) = 0;
  return;
}

// ===== 0x439fe0  LevelFactory::createLevel  (2906 байт)  [high: сравнивает имя уровня и роль (woody/neighbor/dog/chili/HAL/aux)]
void __thiscall
LevelFactory::createLevel(void *this,undefined4 *param_1,undefined4 param_2,undefined4 *param_3,int *param_4)

{
  bool bVar1;
  int *piVar2;
  uint uVar3;
  int *piVar4;
  undefined4 *puVar5;
  void *pvVar6;
  char cVar7;
  int local_20;
  int *local_1c;
  int *local_18;
  int *piStack_14;
  undefined1 *puStack_10;
  undefined1 *puStack_c;
  
  puStack_c = ExceptionList;
  local_18 = (int *)&stack0xffffffd0;
  Level::findGLObject(*(void **)((int)this + 4),&local_20,param_1);
  if (local_20 == 0) {
    local_18 = (int *)&stack0xffffffd0;
    FUN_004356e0(param_1);
  }
  piStack_14 = (int *)&stack0xffffffd4;
  piVar2 = Level::findRoom(*(void **)((int)this + 4),(int *)&local_18,param_3);
  piStack_14 = (int *)&stack0xffffffd4;
  GLObject::setRoom(local_1c,(undefined4 *)*piVar2);
  if (local_18 != (int *)0x0) {
    (**(code **)(*local_18 + 4))();
  }
  if ((char)param_4 == '\0') goto LAB_0043ab14;
  FUN_0043c280(local_1c,0x20,'\x01');
  uVar3 = FUN_0043c2b0(local_1c,1);
  if (uVar3 != 1) goto LAB_0043ab14;
  param_4 = (int *)&stack0xffffffd4;
  World::appendActor(this,local_1c);
  param_4 = (int *)&stack0xffffffd0;
  bVar1 = wstring_equals(param_1,STR_woody);
  if (bVar1) {
    param_4 = (int *)0x0;
    piStack_14 = (int *)&stack0xffffffd0;
    bVar1 = FUN_00413840(*(undefined4 **)((int)this + 0x68),(ushort *)L"tutorial_1");
    if (bVar1) {
      piVar2 = FUN_00413f70((int *)&local_18,(short *)&DAT_4e0c88);
      RefSlot::assignRetaining(&param_4,piVar2);
      if (local_18 != (int *)0x0) {
        (**(code **)(*local_18 + 4))();
      }
      piVar2 = FUN_00409920(&local_18);
      piVar2 = (int *)*piVar2;
      piStack_14 = piVar2;
      if (piVar2 != (int *)0x0) {
        (**(code **)*piVar2)();
      }
      if (local_18 != (int *)0x0) {
        (**(code **)(*local_18 + 4))();
      }
      local_18 = (int *)0x0;
      RefSlot::assignRetaining(piVar2 + 1,(int *)&STR_woody);
      puStack_10 = &stack0xffffffd4;
      *(undefined1 *)(piVar2 + 2) = 1;
      (**(code **)(**(int **)((int)this + 8) + 8))();
      (**(code **)(*piVar2 + 4))();
    }
    else {
      piVar2 = FUN_00413f70((int *)&local_18,(short *)&DAT_4e0c80);
      RefSlot::assignRetaining(&param_4,piVar2);
      if (local_18 != (int *)0x0) {
        (**(code **)(*local_18 + 4))();
      }
    }
    piVar2 = param_4;
    cVar7 = '\0';
    puStack_10 = &stack0xffffffd0;
    piStack_14 = (int *)&stack0xffffffcc;
    piVar4 = FUN_004718b0((int *)&local_18);
    puStack_10 = &stack0xffffffcc;
    Actor::queueJob(local_1c,(int *)*piVar4,this,cVar7);
    if (local_18 != (int *)0x0) {
      (**(code **)(*local_18 + 4))();
    }
    if (piVar2 != (int *)0x0) {
      (**(code **)(*piVar2 + 4))();
    }
    goto LAB_0043ab14;
  }
  param_4 = (int *)&stack0xffffffd0;
  bVar1 = wstring_equals(param_1,STR_neighbor);
  if (!bVar1) {
    param_4 = (int *)&stack0xffffffd0;
    bVar1 = wstring_equals(param_1,STR_dog);
    if (bVar1) {
      cVar7 = '\0';
      puStack_c = &stack0xffffffd0;
      puVar5 = create_Level_DogChili(&param_4);
      piVar2 = (int *)*puVar5;
    }
    else {
      param_4 = (int *)&stack0xffffffd0;
      bVar1 = wstring_equals(param_1,STR_chili);
      if (bVar1) {
        cVar7 = '\0';
        puStack_c = &stack0xffffffd0;
        puVar5 = create_Level_DogChili(&param_4);
        piVar2 = (int *)*puVar5;
      }
      else {
        param_4 = (int *)&stack0xffffffd0;
        bVar1 = wstring_equals(param_1,STR_HAL);
        if (bVar1) {
          param_4 = (int *)&stack0xffffffd0;
          bVar1 = FUN_00413840(*(undefined4 **)((int)this + 0x68),(ushort *)L"tutorial_1");
          if (bVar1) {
            cVar7 = '\0';
            puStack_c = &stack0xffffffd0;
            puVar5 = create_Level_Tutorial1_HAL(&param_4);
            piVar2 = (int *)*puVar5;
          }
          else {
            param_4 = (int *)&stack0xffffffd0;
            bVar1 = FUN_00413840(*(undefined4 **)((int)this + 0x68),(ushort *)L"tutorial_2");
            if (bVar1) {
              cVar7 = '\0';
              puStack_c = &stack0xffffffd0;
              puVar5 = create_Level_Tutorial2_HAL(&param_4);
              piVar2 = (int *)*puVar5;
            }
            else {
              param_4 = (int *)&stack0xffffffd0;
              bVar1 = FUN_00413840(*(undefined4 **)((int)this + 0x68),(ushort *)L"tutorial_3");
              if (!bVar1) goto LAB_0043ab14;
              cVar7 = '\0';
              puStack_c = &stack0xffffffd0;
              puVar5 = create_Level_Tutorial3_HAL(&param_4);
              piVar2 = (int *)*puVar5;
            }
          }
        }
        else {
          param_4 = (int *)&stack0xffffffd0;
          bVar1 = wstring_equals(param_1,STR_aux);
          if (!bVar1) goto LAB_0043ab14;
          param_4 = (int *)&stack0xffffffd0;
          bVar1 = FUN_00413840(*(undefined4 **)((int)this + 0x68),(ushort *)L"level_art");
          if (bVar1) {
            cVar7 = '\0';
            puStack_c = &stack0xffffffd0;
            pvVar6 = this;
            puVar5 = create_Level_Art_Aux(&param_4);
            puStack_c = &stack0xffffffcc;
            Actor::queueJob(local_1c,(int *)*puVar5,pvVar6,cVar7);
            FUN_0044bb80((int *)&param_4);
          }
          param_4 = (int *)&stack0xffffffd0;
          bVar1 = FUN_00413840(*(undefined4 **)((int)this + 0x68),(ushort *)L"level_laundry");
          if (bVar1) {
            cVar7 = '\0';
            puStack_c = &stack0xffffffd0;
            pvVar6 = this;
            puVar5 = create_Level_Laundry_Aux(&param_4);
            puStack_c = &stack0xffffffcc;
            Actor::queueJob(local_1c,(int *)*puVar5,pvVar6,cVar7);
            FUN_0044bb80((int *)&param_4);
          }
          param_4 = (int *)&stack0xffffffd0;
          bVar1 = FUN_00413840(*(undefined4 **)((int)this + 0x68),(ushort *)L"level_DIY");
          if (!bVar1) goto LAB_0043ab14;
          cVar7 = '\0';
          puStack_c = &stack0xffffffd0;
          puVar5 = create_Level_DIY_Aux(&param_4);
          piVar2 = (int *)*puVar5;
        }
      }
    }
    puStack_c = &stack0xffffffcc;
    Actor::queueJob(local_1c,piVar2,this,cVar7);
    FUN_0044bb80((int *)&param_4);
    goto LAB_0043ab14;
  }
  puVar5 = FUN_00409920(&param_4);
  piVar2 = (int *)*puVar5;
  local_18 = piVar2;
  if (piVar2 != (int *)0x0) {
    (**(code **)*piVar2)();
  }
  if (param_4 != (int *)0x0) {
    (**(code **)(*param_4 + 4))();
  }
  param_4 = (int *)0x0;
  RefSlot::assignRetaining(piVar2 + 1,(int *)&STR_neighbor);
  puStack_10 = &stack0xffffffd0;
  *(undefined1 *)(local_18 + 2) = 1;
  bVar1 = FUN_00413840(*(undefined4 **)((int)this + 0x68),(ushort *)L"level_peep");
  pvVar6 = this;
  if (bVar1) {
    cVar7 = '\0';
    puStack_10 = &stack0xffffffd0;
    puVar5 = create_Level_Peep(&piStack_14);
    piVar2 = (int *)*puVar5;
LAB_0043a30f:
    puStack_10 = &stack0xffffffcc;
    Actor::queueJob(local_1c,piVar2,pvVar6,cVar7);
    FUN_0044bb80((int *)&piStack_14);
  }
  else {
    puStack_10 = &stack0xffffffd0;
    bVar1 = FUN_00413840(*(undefined4 **)((int)this + 0x68),(ushort *)L"level_sofa");
    if (bVar1) {
      cVar7 = '\0';
      puStack_10 = &stack0xffffffd0;
      puVar5 = create_Level_Sofa(&piStack_14);
      piVar2 = (int *)*puVar5;
      goto LAB_0043a30f;
    }
    puStack_10 = &stack0xffffffd0;
    bVar1 = FUN_00413840(*(undefined4 **)((int)this + 0x68),(ushort *)L"level_piano");
    if (bVar1) {
      cVar7 = '\0';
      puStack_10 = &stack0xffffffd0;
      puVar5 = create_Level_Piano(&piStack_14);
      piVar2 = (int *)*puVar5;
      goto LAB_0043a30f;
    }
    puStack_10 = &stack0xffffffd0;
    bVar1 = FUN_00413840(*(undefined4 **)((int)this + 0x68),(ushort *)L"level_bath");
    if (bVar1) {
      cVar7 = '\0';
      puStack_10 = &stack0xffffffd0;
      puVar5 = create_Level_Bath(&piStack_14);
      piVar2 = (int *)*puVar5;
      goto LAB_0043a30f;
    }
    puStack_10 = &stack0xffffffd0;
    bVar1 = FUN_00413840(*(undefined4 **)((int)this + 0x68),(ushort *)L"level_pig");
    if (bVar1) {
      cVar7 = '\0';
      puStack_10 = &stack0xffffffd0;
      puVar5 = create_Level_Pig(&piStack_14);
      piVar2 = (int *)*puVar5;
      goto LAB_0043a30f;
    }
    puStack_10 = &stack0xffffffd0;
    bVar1 = FUN_00413840(*(undefined4 **)((int)this + 0x68),(ushort *)L"level_laundry");
    if (bVar1) {
      cVar7 = '\0';
      puStack_10 = &stack0xffffffd0;
      puVar5 = create_Level_Laundry(&piStack_14);
      piVar2 = (int *)*puVar5;
      goto LAB_0043a30f;
    }
    puStack_10 = &stack0xffffffd0;
    bVar1 = FUN_00413840(*(undefined4 **)((int)this + 0x68),(ushort *)L"level_hunter");
    if (bVar1) {
      cVar7 = '\0';
      puStack_10 = &stack0xffffffd0;
      puVar5 = create_Level_Hunter(&piStack_14);
      piVar2 = (int *)*puVar5;
      goto LAB_0043a30f;
    }
    puStack_10 = &stack0xffffffd0;
    bVar1 = FUN_00413840(*(undefined4 **)((int)this + 0x68),(ushort *)L"level_fitness");
    if (bVar1) {
      cVar7 = '\0';
      puStack_10 = &stack0xffffffd0;
      puVar5 = create_Level_Fitness(&piStack_14);
      piVar2 = (int *)*puVar5;
      goto LAB_0043a30f;
    }
    puStack_10 = &stack0xffffffd0;
    bVar1 = FUN_00413840(*(undefined4 **)((int)this + 0x68),(ushort *)L"level_pie");
    if (bVar1) {
      cVar7 = '\0';
      puStack_10 = &stack0xffffffd0;
      puVar5 = create_Level_Pie(&piStack_14);
      piVar2 = (int *)*puVar5;
      goto LAB_0043a30f;
    }
    puStack_10 = &stack0xffffffd0;
    bVar1 = FUN_00413840(*(undefined4 **)((int)this + 0x68),(ushort *)L"level_barbecue");
    if (bVar1) {
      cVar7 = '\0';
      puStack_10 = &stack0xffffffd0;
      puVar5 = create_Level_Barbecue(&piStack_14);
      piVar2 = (int *)*puVar5;
      goto LAB_0043a30f;
    }
    puStack_10 = &stack0xffffffd0;
    bVar1 = FUN_00413840(*(undefined4 **)((int)this + 0x68),(ushort *)L"level_DIY");
    if (bVar1) {
      cVar7 = '\0';
      puStack_10 = &stack0xffffffd0;
      puVar5 = create_Level_DIY(&piStack_14);
      piVar2 = (int *)*puVar5;
      goto LAB_0043a30f;
    }
    puStack_10 = &stack0xffffffd0;
    bVar1 = FUN_00413840(*(undefined4 **)((int)this + 0x68),(ushort *)L"level_art");
    if (bVar1) {
      cVar7 = '\0';
      puStack_10 = &stack0xffffffd0;
      puVar5 = create_Level_Art(&piStack_14);
      piVar2 = (int *)*puVar5;
      goto LAB_0043a30f;
    }
    puStack_10 = &stack0xffffffd0;
    bVar1 = FUN_00413840(*(undefined4 **)((int)this + 0x68),(ushort *)L"level_mail");
    if (bVar1) {
      cVar7 = '\0';
      puStack_10 = &stack0xffffffd0;
      puVar5 = create_Level_Mail(&piStack_14);
      piVar2 = (int *)*puVar5;
      goto LAB_0043a30f;
    }
    puStack_10 = &stack0xffffffd0;
    bVar1 = FUN_00413840(*(undefined4 **)((int)this + 0x68),(ushort *)L"level_suntan");
    if (bVar1) {
      cVar7 = '\0';
      puStack_10 = &stack0xffffffd0;
      puVar5 = create_Level_Suntan(&piStack_14);
      piVar2 = (int *)*puVar5;
      goto LAB_0043a30f;
    }
    puStack_10 = &stack0xffffffd0;
    bVar1 = FUN_00413840(*(undefined4 **)((int)this + 0x68),(ushort *)L"tutorial_2");
    if (bVar1) {
      cVar7 = '\0';
      puStack_10 = &stack0xffffffd0;
      puVar5 = create_Level_Tutorial2_Neighbor(&piStack_14);
      piVar2 = (int *)*puVar5;
      goto LAB_0043a30f;
    }
    puStack_10 = &stack0xffffffd0;
    bVar1 = FUN_00413840(*(undefined4 **)((int)this + 0x68),(ushort *)L"tutorial_3");
    if (bVar1) {
      cVar7 = '\0';
      puStack_10 = &stack0xffffffd0;
      puVar5 = create_Level_Tutorial3_Neighbor(&piStack_14);
      puStack_10 = &stack0xffffffcc;
      Actor::queueJob(local_1c,(int *)*puVar5,pvVar6,cVar7);
      FUN_0044bb80((int *)&piStack_14);
      RefSlot::assignRetaining(piVar2 + 1,(int *)&STR_dog);
    }
  }
  cVar7 = '\0';
  puStack_10 = &stack0xffffffd0;
  puStack_c = &stack0xffffffcc;
  pvVar6 = this;
  piVar2 = FUN_004718b0((int *)&piStack_14);
  puStack_c = &stack0xffffffcc;
  Actor::queueJob(local_1c,(int *)*piVar2,pvVar6,cVar7);
  if (piStack_14 != (int *)0x0) {
    (**(code **)(*piStack_14 + 4))();
  }
  piVar2 = local_18;
  puStack_c = &stack0xffffffd4;
  (**(code **)(**(int **)((int)this + 8) + 8))();
  (**(code **)(*piVar2 + 4))();
LAB_0043ab14:
  if (local_1c != (int *)0x0) {
    (**(code **)(*local_1c + 4))();
  }
  return;
}

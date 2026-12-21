// DirectDraw1Context: present*, paint server
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x423080–0x429c10, функций: 116.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x423080  DisplayPalette::buildEntries  (20 байт)  [high: Video_DirectDraw1Context.cpp:7. Из 0x419c20 перед CreatePalette; +41c выбирает 0x422df0 или 0x422ca0]
undefined4 __thiscall DisplayPalette::buildEntries(void *this,int param_1)

{
  undefined4 uVar1;
  undefined8 uVar2;
  
  if (*(int *)((int)this + 0x41c) != 0) {
    uVar1 = FUN_00422df0(this,param_1);
    return uVar1;
  }
  uVar2 = FUN_00422ca0(this,param_1);
  return (int)uVar2;
}

// ===== 0x4230a0  CAVIFile::addFrame  (277 байт)  [high: Video_DirectDraw1Context.cpp:22. Имя CAVIFile::addFrame в диагностике; AVIStreamWrite и счётчик +1f8]
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

uint __thiscall CAVIFile::addFrame(void *this,HGLOBAL param_1,uint param_2)

{
  int *hMem;
  int iVar1;
  uint uVar2;
  BOOL BVar3;
  uint unaff_retaddr;
  CHAR local_104 [256];
  uint local_4;
  
  local_4 = DAT_512dfc ^ unaff_retaddr;
  uVar2 = local_4;
  if (*(char *)((int)this + 0x200) != '\0') {
    hMem = GlobalLock(param_1);
    uVar2 = 0;
    if (hMem != (int *)0x0) {
      if (1 < param_2) {
        wsprintfA(local_104,"CAVIFile::addFrame Frames=%d Frameskip=%d\n",
                  *(undefined4 *)((int)this + 0x1f8),param_2);
        FUN_0041b350(local_104);
      }
      iVar1 = AVIStreamWrite(*(undefined4 *)((int)this + 0xbc),*(int *)((int)this + 0x1f8) + param_2
                             ,1,*hMem + (int)hMem,hMem[5],(-(uint)(param_2 != 1) & 0xf0) + 0x10,0,0)
      ;
      if (iVar1 == 0) {
        BVar3 = GlobalUnlock(hMem);
        *(int *)((int)this + 0x1f8) = *(int *)((int)this + 0x1f8) + param_2;
        return CONCAT31((int3)((uint)BVar3 >> 8),1);
      }
      GlobalUnlock(hMem);
      wsprintfA(local_104,"CAVIFile::addFrame %d, Frameskip=%d failed\n",
                *(undefined4 *)((int)this + 0x1f8),param_2);
      uVar2 = FUN_0041b350(local_104);
      *(undefined1 *)((int)this + 0x200) = 0;
    }
  }
  return uVar2 & 0xffffff00;
}

// ===== 0x423290  BmpCapture::encodeSurface  (404 байт)  [high: Video_DirectDraw1Context.cpp:65. BM 0x4d42; три маски каналов; отрицательная высота и данные с +0x42; из 0x423680 два прохода]
int __cdecl BmpCapture::encodeSurface(undefined4 *param_1,int *param_2)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  undefined4 *unaff_retaddr;
  int iStack_24;
  int iStack_20;
  int *piStack_1c;
  undefined4 *puStack_18;
  int iStack_14;
  void *pvStack_10;
  
  uVar1 = (**(code **)(*param_2 + 0x14))();
  (**(code **)(*param_2 + 0x10))();
  uVar2 = FUN_00416740(uVar1);
  uVar2 = uVar2 * iStack_24;
  if (unaff_retaddr != (undefined4 *)0x0) {
    puVar6 = unaff_retaddr;
    for (iVar5 = 0xd; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar6 = 0;
      puVar6 = puVar6 + 1;
    }
    *(undefined2 *)puVar6 = 0;
    *(undefined2 *)unaff_retaddr = 0x4d42;
    *(undefined4 *)((int)unaff_retaddr + 0xe) = 0x28;
    *(undefined2 *)((int)unaff_retaddr + 0x1a) = 1;
    *(int *)((int)unaff_retaddr + 0x12) = iStack_24;
    *(int *)((int)unaff_retaddr + 0x16) = -iStack_20;
    uVar3 = FUN_004166d0(uVar1);
    *(short *)(unaff_retaddr + 7) = (short)uVar3;
    *(undefined4 *)((int)unaff_retaddr + 0x1e) = 3;
    *(undefined4 *)((int)unaff_retaddr + 10) = 0x42;
    *(uint *)((int)unaff_retaddr + 0x22) = (uVar3 & 0xffff) * iStack_20 * iStack_24;
    uVar4 = FUN_004167e0(uVar1);
    *(undefined4 *)((int)unaff_retaddr + 0x36) = uVar4;
    uVar4 = FUN_00416860(uVar1);
    *(undefined4 *)((int)unaff_retaddr + 0x3a) = uVar4;
    uVar1 = FUN_004168d0(uVar1);
    *(undefined4 *)((int)unaff_retaddr + 0x3e) = uVar1;
    FUN_00416ab0(&piStack_1c,param_1);
    puVar6 = (undefined4 *)((int)unaff_retaddr + 0x42);
    iVar5 = 0;
    if (iStack_20 != 0) {
      do {
        puVar7 = puStack_18;
        puVar8 = puVar6;
        for (uVar3 = uVar2 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
          *puVar8 = *puVar7;
          puVar7 = puVar7 + 1;
          puVar8 = puVar8 + 1;
        }
        for (uVar3 = uVar2 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
          *(undefined1 *)puVar8 = *(undefined1 *)puVar7;
          puVar7 = (undefined4 *)((int)puVar7 + 1);
          puVar8 = (undefined4 *)((int)puVar8 + 1);
        }
        puVar6 = (undefined4 *)((int)puVar6 + uVar2);
        puStack_18 = (undefined4 *)((int)puStack_18 + iStack_14);
        iVar5 = iVar5 + 1;
      } while (iVar5 != iStack_20);
    }
    *(uint *)((int)unaff_retaddr + 2) = iStack_20 * uVar2 + 0x42;
    puStack_8._0_1_ = 1;
    (**(code **)(*piStack_1c + 0x1c))();
    if (piStack_1c != (int *)0x0) {
      (**(code **)(*piStack_1c + 4))();
    }
    return 1;
  }
  return iStack_20 * uVar2 + 0x42;
}

// ===== 0x423430  CAVIFile::encodeDib24  (390 байт)  [high: Video_DirectDraw1Context.cpp:145. Заголовок 0x28 и 24 бита; строки снизу вверх через 0x418690 и 0x418920; вызов 0x423b60]
int __thiscall CAVIFile::encodeDib24(void *this,undefined4 param_1,int *param_2)

{
  LPVOID pvVar1;
  int iVar2;
  uint *puVar3;
  undefined4 *puVar4;
  uint *puVar5;
  undefined4 *unaff_retaddr;
  uint uStack_24;
  int local_20;
  int *piStack_1c;
  int iStack_18;
  int iStack_14;
  void *pvStack_10;
  
  (**(code **)(*param_2 + 0x10))();
  if (unaff_retaddr == (undefined4 *)0x0) {
    iVar2 = (uStack_24 * 0x18 + 0x1f >> 5) * local_20 * 4 + 0x28;
  }
  else {
    puVar4 = unaff_retaddr;
    for (iVar2 = 10; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar4 = 0;
      puVar4 = puVar4 + 1;
    }
    unaff_retaddr[1] = uStack_24;
    unaff_retaddr[2] = local_20;
    unaff_retaddr[5] = (uStack_24 * 0x18 + 0x1f >> 5) * local_20 * 4;
    *unaff_retaddr = 0x28;
    *(undefined2 *)(unaff_retaddr + 3) = 1;
    *(undefined2 *)((int)unaff_retaddr + 0xe) = 0x18;
    FUN_00416ab0(&piStack_1c,param_2);
    puVar5 = unaff_retaddr + 10;
    puVar3 = (uint *)(iStack_14 * (local_20 + -1) + iStack_18);
    if (*(int *)((int)this + 0x214) == 0) {
      pvVar1 = VirtualAlloc((LPVOID)0x0,uStack_24 * 4 + 0xfff & 0xfffff000,0x1000,4);
      *(LPVOID *)((int)this + 0x214) = pvVar1;
    }
    if (local_20 != 0) {
      iVar2 = 0;
      do {
        FUN_00418690(*(int **)((int)this + 0x214),puVar3,uStack_24);
        FUN_00418920(puVar5,*(uint **)((int)this + 0x214),uStack_24);
        puVar5 = (uint *)((int)puVar5 + uStack_24 * 3);
        puVar3 = (uint *)((int)puVar3 - iStack_14);
        iVar2 = iVar2 + 1;
      } while (iVar2 != local_20);
    }
    puStack_8._0_1_ = 2;
    (**(code **)(*piStack_1c + 0x1c))();
    if (piStack_1c != (int *)0x0) {
      (**(code **)(*piStack_1c + 4))();
    }
    iVar2 = 1;
  }
  return iVar2;
}

// ===== 0x4235c0  CAVIFile::appendSurface  (181 байт)  [high: Video_DirectDraw1Context.cpp:205. Если +200 активен: 0x423430 кодирует в +210 и 0x4230a0 добавляет кадр]
undefined1 __thiscall CAVIFile::appendSurface(void *this,int *param_1,uint param_2)

{
  undefined1 uVar1;
  
  if (*(char *)((int)this + 0x200) == '\0') {
    if (param_1 != (int *)0x0) {
      (**(code **)(*param_1 + 4))();
    }
    return 0;
  }
  CAVIFile::encodeDib24(this,*(undefined4 *)((int)this + 0x210),param_1);
  CAVIFile::addFrame(this,*(HGLOBAL *)((int)this + 0x210),param_2);
  uVar1 = *(undefined1 *)((int)this + 0x200);
  if (param_1 != (int *)0x0) {
    (**(code **)(*param_1 + 4))();
  }
  return uVar1;
}

// ===== 0x423680  BmpCapture::queueScreenshot  (299 байт)  [high: Video_DirectDraw1Context.cpp:226. Формат %s_%04d.bmp и 0x423290 для размера и заполнения; затем CreateThread]
void __thiscall BmpCapture::queueScreenshot(void *this,int *param_1)

{
  void *pvVar1;
  int *piVar2;
  int iVar3;
  LPVOID pvVar4;
  HANDLE hObject;
  LPVOID lpParameter;
  undefined1 *local_10;
  
  pvVar1 = ExceptionList;
  if (*(char *)((int)this + 4) != '\0') {
    *(undefined1 *)((int)this + 4) = 0;
    piVar2 = &DAT_517f68;
    lpParameter = (LPVOID)0x0;
    do {
      if (*piVar2 != 0) {
        if ((int)lpParameter < 0) {
          return;
        }
        if (*(uint *)((int)this + 0x24) < 0x10) {
          iVar3 = (int)this + 0x10;
        }
        else {
          iVar3 = *(int *)((int)this + 0x10);
        }
        local_10 = this;
        wsprintfA(&DAT_517f6c + (int)lpParameter * 0x10c,"%s_%04d.bmp",iVar3);
        local_10 = &stack0xffffffdc;
        iVar3 = BmpCapture::encodeSurface((undefined4 *)0x0,param_1);
        (&DAT_51806c)[(int)lpParameter * 0x43] = iVar3;
        pvVar4 = VirtualAlloc((LPVOID)0x0,iVar3 + 0xfffU & 0xfffff000,0x1000,4);
        (&DAT_518070)[(int)lpParameter * 0x43] = pvVar4;
        if (pvVar4 == (LPVOID)0x0) {
          return;
        }
        local_10 = &stack0xffffffdc;
        BmpCapture::encodeSurface((undefined4 *)(&DAT_518070)[(int)lpParameter * 0x43],param_1);
        hObject = CreateThread((LPSECURITY_ATTRIBUTES)0x0,0x1000,
                               (LPTHREAD_START_ROUTINE)&LAB_004231c0,lpParameter,0,
                               (LPDWORD)&local_10);
        CloseHandle(hObject);
        (&DAT_517f68)[(int)lpParameter * 0x43] = 0;
        *(int *)((int)this + 8) = *(int *)((int)this + 8) + 1;
        return;
      }
      piVar2 = piVar2 + 0x43;
      lpParameter = (LPVOID)((int)lpParameter + 1);
    } while (piVar2 != &STR_menu);
  }
  return;
}

// ===== 0x4237b0  CAVIFile::captureIfDue  (170 байт)  [high: Video_DirectDraw1Context.cpp:281. GetTickCount и интервал +20c; число прошедших интервалов передаётся в 0x4235c0]
undefined1 __thiscall CAVIFile::captureIfDue(void *this,int *param_1)

{
  undefined1 uVar1;
  char cVar2;
  DWORD DVar3;
  uint uVar4;
  int *piVar5;
  uint uVar6;
  
  DVar3 = GetTickCount();
  uVar4 = DVar3 - *(int *)((int)this + 0x208);
  if (*(uint *)((int)this + 0x20c) <= uVar4) {
    uVar4 = uVar4 / *(uint *)((int)this + 0x20c);
    piVar5 = param_1;
    uVar6 = uVar4;
    if (param_1 != (int *)0x0) {
      (**(code **)*param_1)();
    }
    cVar2 = CAVIFile::appendSurface(this,piVar5,uVar6);
    if (cVar2 != '\0') {
      *(uint *)((int)this + 0x208) =
           *(int *)((int)this + 0x20c) * uVar4 + *(int *)((int)this + 0x208);
    }
  }
  uVar1 = *(undefined1 *)((int)this + 0x200);
  if (param_1 != (int *)0x0) {
    (**(code **)(*param_1 + 4))();
  }
  return uVar1;
}

// ===== 0x423860  CAVIFile::construct  (116 байт)  [high: Video_DirectDraw1Context.cpp:314. Vtable 0x4ded14 и VideoForWindowsVersion перед AVIFileInit; вызов из 0x41a910]
undefined4 * __fastcall CAVIFile::construct(undefined4 *param_1)

{
  uint uVar1;
  
  *param_1 = &PTR_LAB_004ded14;
  param_1[7] = 0xf;
  param_1[6] = 0;
  *(undefined1 *)(param_1 + 2) = 0;
  param_1[0x2d] = 0;
  param_1[0x2e] = 0;
  param_1[0x2f] = 0;
  param_1[0x7e] = 0;
  param_1[0x7f] = 0;
  *(undefined1 *)(param_1 + 0x80) = 0;
  param_1[0x84] = 0;
  param_1[0x85] = 0;
  uVar1 = VideoForWindowsVersion();
  if (uVar1 >> 0x10 < 0x10a) {
    *(undefined1 *)(param_1 + 0x80) = 0;
    return param_1;
  }
  AVIFileInit();
  *(undefined1 *)(param_1 + 0x80) = 1;
  return param_1;
}

// ===== 0x4238e0  CAVIFile::destroy  (194 байт)  [high: Video_DirectDraw1Context.cpp:342. AVIStreamRelease и AVIFileRelease и AVIFileExit; вызов из 0x4239b0]
void __fastcall CAVIFile::destroy(undefined4 *param_1)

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

// ===== 0x4239b0  CAVIFile::scalarDeletingDestructor  (30 байт)  [high: Video_DirectDraw1Context.cpp:382. 0x4238e0; _free(this) только при бите 0 аргумента]
undefined4 * __thiscall CAVIFile::scalarDeletingDestructor(void *this,byte param_1)

{
  CAVIFile::destroy(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x4239d0  CAVIFile::openCompressedStream  (396 байт)  [high: Video_DirectDraw1Context.cpp:393. AVIFileOpenA и AVIFileCreateStreamA; AVIMakeCompressedStream и AVIStreamSetFormat]
undefined1 __thiscall CAVIFile::openCompressedStream(void *this,char *param_1,HGLOBAL param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  char cVar2;
  char *pcVar3;
  undefined4 *hMem;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  
  if (*(char *)((int)this + 0x200) == '\0') {
    return 0;
  }
  pcVar3 = param_1;
  do {
    cVar2 = *pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (cVar2 != '\0');
  FUN_00404530((void *)((int)this + 4),(undefined4 *)param_1,(int)pcVar3 - (int)(param_1 + 1));
  puVar1 = (undefined4 *)((int)this + 0xc0);
  *(undefined4 *)((int)this + 0x1f8) = 0;
  *(undefined4 **)((int)this + 0xec) = puVar1;
  hMem = GlobalLock(param_2);
  if (hMem != (undefined4 *)0x0) {
    if (*(uint *)((int)this + 0x1c) < 0x10) {
      iVar4 = (int)this + 8;
    }
    else {
      iVar4 = *(int *)((int)this + 8);
    }
    iVar4 = AVIFileOpenA((int)this + 0xb4,iVar4,0x1001,0);
    if (iVar4 == 0) {
      puVar8 = (undefined4 *)((int)this + 0x28);
      puVar7 = puVar8;
      for (iVar4 = 0x23; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar7 = 0;
        puVar7 = puVar7 + 1;
      }
      *(undefined4 *)((int)this + 0x40) = *(undefined4 *)((int)this + 0x1fc);
      *(undefined4 *)((int)this + 0x2c) = 0;
      *(undefined4 *)((int)this + 0x5c) = 0;
      *(undefined4 *)((int)this + 0x60) = 0;
      *(undefined4 *)((int)this + 100) = *(undefined4 *)((int)this + 0x20);
      puVar7 = (undefined4 *)((int)this + 0xb8);
      *(undefined4 *)((int)this + 0x50) = param_3;
      *puVar8 = 0x73646976;
      *(undefined4 *)((int)this + 0x3c) = 1;
      *(undefined4 *)((int)this + 0x30) = 0x30000;
      *(undefined4 *)((int)this + 0x68) = *(undefined4 *)((int)this + 0x24);
      iVar4 = AVIFileCreateStreamA(*(undefined4 *)((int)this + 0xb4),puVar7,puVar8);
      if (iVar4 == 0) {
        puVar8 = puVar1;
        for (iVar4 = 0xb; iVar4 != 0; iVar4 = iVar4 + -1) {
          *puVar8 = 0;
          puVar8 = puVar8 + 1;
        }
        iVar4 = (int)this + 0xec;
        uVar10 = 1;
        uVar9 = 3;
        puVar8 = puVar7;
        iVar6 = iVar4;
        uVar5 = Window::getHandle();
        iVar6 = AVISaveOptions(uVar5,uVar9,uVar10,puVar8,iVar6);
        if (iVar6 == 0) {
          AVISaveOptionsFree(1,iVar4);
        }
        else {
          iVar6 = AVIMakeCompressedStream((int)this + 0xbc,*puVar7,puVar1,0);
          if (iVar6 != 0) {
            GlobalUnlock(hMem);
            *(undefined1 *)((int)this + 0x200) = 0;
            return 0;
          }
          iVar4 = AVISaveOptionsFree(1,iVar4);
          if (iVar4 == 0) {
            iVar4 = AVIStreamSetFormat(*(undefined4 *)((int)this + 0xbc),0,hMem,*hMem);
            if (iVar4 == 0) {
              *(undefined4 *)((int)this + 0x1f8) = 0;
              return *(undefined1 *)((int)this + 0x200);
            }
          }
        }
      }
    }
  }
  *(undefined1 *)((int)this + 0x200) = 0;
  return 0;
}

// ===== 0x423b60  CAVIFile::startFromSurface  (414 байт)  [high: Video_DirectDraw1Context.cpp:488. Формат 6 и непустое имя; 0x423430 создаёт DIB для 0x4239d0; +20c получает интервал кадров]
undefined1 __thiscall CAVIFile::startFromSurface(void *this,char *param_1,int *param_2,int param_3)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 *puVar3;
  LPVOID pvVar4;
  DWORD DVar5;
  
  if (param_1 == (char *)0x0) {
    *(undefined1 *)((int)this + 0x200) = 0;
    if (param_2 != (int *)0x0) {
      (**(code **)(*param_2 + 4))();
    }
  }
  else if (*param_1 == '\0') {
    *(undefined1 *)((int)this + 0x200) = 0;
    if (param_2 != (int *)0x0) {
      (**(code **)(*param_2 + 4))();
    }
  }
  else {
    iVar2 = (**(code **)(*param_2 + 0x14))();
    if (iVar2 == 6) {
      *(int *)((int)this + 0x1fc) = param_3;
      puVar3 = (undefined4 *)(**(code **)(*param_2 + 0x10))();
      *(undefined4 *)((int)this + 0x20) = *puVar3;
      *(undefined4 *)((int)this + 0x24) = puVar3[1];
      if (*(LPVOID *)((int)this + 0x210) != (LPVOID)0x0) {
        VirtualFree(*(LPVOID *)((int)this + 0x210),0,0x8000);
        *(undefined4 *)((int)this + 0x210) = 0;
      }
      iVar2 = CAVIFile::encodeDib24(this,0,param_2);
      pvVar4 = VirtualAlloc((LPVOID)0x0,iVar2 + 0xfffU & 0xfffff000,0x1000,4);
      *(LPVOID *)((int)this + 0x210) = pvVar4;
      if (pvVar4 != (LPVOID)0x0) {
        CAVIFile::encodeDib24(this,*(undefined4 *)((int)this + 0x210),param_2);
        CAVIFile::openCompressedStream(this,param_1,*(HGLOBAL *)((int)this + 0x210),iVar2);
        if (param_3 == 0) {
          *(undefined4 *)((int)this + 0x20c) = 0;
        }
        else {
          *(int *)((int)this + 0x20c) = (int)(1000 / (longlong)param_3);
        }
        DVar5 = GetTickCount();
        uVar1 = *(undefined1 *)((int)this + 0x200);
        *(DWORD *)((int)this + 0x204) = DVar5;
        *(DWORD *)((int)this + 0x208) = DVar5;
        (**(code **)(*param_2 + 4))();
        return uVar1;
      }
    }
    *(undefined1 *)((int)this + 0x200) = 0;
    (**(code **)(*param_2 + 4))();
  }
  return 0;
}

// ===== 0x423d20  FUN_00423d20  (4 байт)
int __fastcall FUN_00423d20(int param_1)

{
  return param_1 + 0x18;
}

// ===== 0x423d30  WindowCompat::setClassCursorFromResource  (140 байт)  [high: Video_DirectDraw1Context.cpp:554. LoadImageA с типом 2; SetCursor и SetClassLongA с индексом -12]
void WindowCompat::setClassCursorFromResource(uint param_1)

{
  HWND hWnd;
  HINSTANCE hInst;
  HCURSOR hCursor;
  LPCSTR name;
  UINT type;
  int cx;
  int cy;
  UINT fuLoad;
  DWORD local_8 [2];
  
  hWnd = (HWND)Window::getHandle();
  local_8[0] = SetClassLongA(hWnd,-0xc,0);
  if (local_8[0] == 0) {
    local_8[1] = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_8,&DAT_4eaa7c);
  }
  name = (LPCSTR)(param_1 & 0xffff);
  fuLoad = 0x8000;
  cy = 0;
  cx = 0;
  type = 2;
  hInst = (HINSTANCE)FUN_00412e30();
  hCursor = LoadImageA(hInst,name,type,cx,cy,fuLoad);
  if ((hCursor != (HCURSOR)0xffffffff) && (hCursor != (HCURSOR)0x0)) {
    SetCursor(hCursor);
    SetClassLongA(hWnd,-0xc,(LONG)hCursor);
    return;
  }
  param_1 = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&param_1,&DAT_4f8030);
}

// ===== 0x423e00  Context::setCursorVisible  (44 байт)  [high: Video_DirectDraw1Context.cpp:592. Пишет флаг +38; при положительном +34 вызывает ShowCursor]
void __thiscall Context::setCursorVisible(void *this,byte param_1)

{
  if (0 < *(int *)((int)this + 0x34)) {
    ShowCursor((uint)param_1);
    *(byte *)((int)this + 0x38) = param_1;
    return;
  }
  *(byte *)((int)this + 0x38) = param_1;
  return;
}

// ===== 0x423e80  ContextDeque::copyConstructRef  (73 байт)  [high: Video_DirectDraw1Context.cpp:605. Копирует ссылку в свободную ячейку с AddRef; вызывается 0x426d50]
void __cdecl ContextDeque::copyConstructRef(int *param_1,int *param_2)

{
  undefined4 *puVar1;
  
  if (param_1 != (int *)0x0) {
    puVar1 = (undefined4 *)*param_2;
    *param_1 = (int)puVar1;
    if (puVar1 != (undefined4 *)0x0) {
      (**(code **)*puVar1)(param_1);
    }
  }
  return;
}

// ===== 0x423f30  FUN_00423f30  (30 байт)
undefined4 * __thiscall FUN_00423f30(void *this,byte param_1)

{
  thunk_FUN_0042c530(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x423f50  FUN_00423f50  (5 байт)
void __fastcall thunk_FUN_0042c530(undefined4 *param_1)

{
  *param_1 = &PTR_LAB_004dfbd0;
  if ((int *)param_1[1] != (int *)0x0) {
    (**(code **)(*(int *)param_1[1] + 4))();
  }
  param_1[1] = 0;
  return;
}

// ===== 0x423f70  FUN_00423f70  (81 байт)
void __thiscall FUN_00423f70(void *this,undefined4 *param_1)

{
  
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 4) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 4) + 4))();
  }
  *(undefined4 **)((int)this + 4) = param_1;
  return;
}

// ===== 0x423fd0  FUN_00423fd0  (30 байт)
void __fastcall FUN_00423fd0(undefined4 *param_1)

{
  *param_1 = &PTR_LAB_004ded84;
  if ((int *)param_1[1] != (int *)0x0) {
    (**(code **)(*(int *)param_1[1] + 4))();
  }
  param_1[1] = 0;
  return;
}

// ===== 0x423ff0  FUN_00423ff0  (146 байт)
undefined1 __thiscall FUN_00423ff0(void *this,undefined4 param_1)

{
  undefined1 uVar1;
  int *piVar2;
  int *unaff_ESI;
  void **ppvVar3;
  int *piVar4;
  void *local_14;
  undefined4 local_10;
  
  local_10 = 0;
  ppvVar3 = &local_14;
  piVar2 = (int *)(**(code **)(*(int *)this + 0xc))(ppvVar3,param_1);
  pvStack_c._0_1_ = 1;
  if ((undefined4 *)*piVar2 != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)*piVar2)();
  }
  piVar2 = (int *)*piVar2;
  piVar4 = piVar2;
  if (unaff_ESI != (int *)0x0) {
    (**(code **)(*unaff_ESI + 4))();
  }
  uVar1 = piVar2 != (int *)0x0;
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 4))(ppvVar3,param_1,0,piVar4);
    uVar1 = (undefined1)local_4;
  }
  return uVar1;
}

// ===== 0x424150  FUN_00424150  (34 байт)
int * __thiscall FUN_00424150(void *this,int *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = *(undefined4 **)((int)this + 0x10);
  *param_1 = (int)puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)();
  }
  return param_1;
}

// ===== 0x424180  FUN_00424180  (23 байт)
void FUN_00424180(undefined4 *param_1)

{
  *param_1 = 0;
  return;
}

// ===== 0x4241a0  FUN_004241a0  (141 байт)
undefined4 * __fastcall FUN_004241a0(int param_1)

{
  int *unaff_ESI;
  undefined4 *unaff_retaddr;
  undefined1 local_18 [4];
  int *local_14;
  void *local_10;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  local_10 = (void *)0x0;
  local_14 = *(int **)(param_1 + 0x10);
  if (local_14 == (int *)0x0) {
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_14,&DAT_4e9810);
  }
  (**(code **)(*local_14 + 0xc))(local_18);
  *unaff_retaddr = unaff_ESI;
  if (unaff_ESI != (int *)0x0) {
    (**(code **)*unaff_ESI)();
  }
  local_14 = (int *)0x1;
  if (unaff_ESI != (int *)0x0) {
    (**(code **)(*unaff_ESI + 4))();
  }
  return unaff_retaddr;
}

// ===== 0x424240  FUN_00424240  (144 байт)
undefined4 * __thiscall FUN_00424240(void *this,int *param_1)

{
  undefined4 *this_00;
  int *piVar1;
  
  this_00 = operator_new(0xc);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    piVar1 = (int *)*param_1;
    if (piVar1 != (int *)0x0) {
      (**(code **)*piVar1)();
    }
    FUN_0042c570(this_00,piVar1);
    *this_00 = &PTR_FUN_004ded20;
    this_00[2] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x4242d0  FUN_004242d0  (144 байт)
undefined4 * __thiscall FUN_004242d0(void *this,int *param_1)

{
  undefined4 *this_00;
  int *piVar1;
  
  this_00 = operator_new(0x14);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    piVar1 = (int *)*param_1;
    if (piVar1 != (int *)0x0) {
      (**(code **)*piVar1)();
    }
    FUN_0042c5e0(this_00,piVar1);
    *this_00 = &PTR_FUN_004ded34;
    this_00[4] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x424360  FUN_00424360  (144 байт)
undefined4 * __thiscall FUN_00424360(void *this,int *param_1)

{
  undefined4 *this_00;
  int *piVar1;
  
  this_00 = operator_new(0x14);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    piVar1 = (int *)*param_1;
    if (piVar1 != (int *)0x0) {
      (**(code **)*piVar1)();
    }
    FUN_0042cb00(this_00,piVar1);
    *this_00 = &PTR_FUN_004ded48;
    this_00[4] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x4243f0  FUN_004243f0  (144 байт)
undefined4 * __thiscall FUN_004243f0(void *this,int *param_1)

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
    FUN_0042cfe0(this_00,piVar1);
    *this_00 = &PTR_FUN_004ded5c;
    this_00[5] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x424480  FUN_00424480  (37 байт)
void __cdecl FUN_00424480(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  for (; param_1 != param_2; param_1 = param_1 + 1) {
    if (param_3 != (undefined4 *)0x0) {
      *param_3 = *param_1;
    }
    param_3 = param_3 + 1;
  }
  return;
}

// ===== 0x4244b0  FUN_004244b0  (35 байт)
void __cdecl FUN_004244b0(undefined4 *param_1,int param_2,undefined4 *param_3)

{
  for (; param_2 != 0; param_2 = param_2 + -1) {
    if (param_1 != (undefined4 *)0x0) {
      *param_1 = *param_3;
    }
    param_1 = param_1 + 1;
  }
  return;
}

// ===== 0x4244e0  FUN_004244e0  (97 байт)
void __fastcall FUN_004244e0(undefined4 *param_1)

{
  
  if ((int *)param_1[2] != (int *)0x0) {
    (**(code **)(*(int *)param_1[2] + 4))();
  }
  param_1[2] = 0;
  *param_1 = &PTR_LAB_004ded84;
  if ((int *)param_1[1] != (int *)0x0) {
    (**(code **)(*(int *)param_1[1] + 4))();
  }
  param_1[1] = 0;
  return;
}

// ===== 0x424550  FUN_00424550  (597 байт)
undefined4 * FUN_00424550(undefined4 *param_1,int *param_2)

{
  int *piVar1;
  undefined4 *puVar2;
  int *piVar3;
  int *local_34;
  int *local_30;
  int *local_2c;
  int *local_28;
  int *local_24;
  int *local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  
  piVar1 = param_2;
  local_1c = 0;
  local_34 = (int *)0x0;
  local_4._1_3_ = 0;
  switch(*param_2) {
  case 0:
    local_4._0_1_ = 2;
    piVar1 = FUN_00424240(&param_2,(int *)&local_24);
    piVar1 = (int *)*piVar1;
    local_4._0_1_ = 3;
    local_20 = piVar1;
    if (piVar1 != (int *)0x0) {
      (**(code **)*piVar1)();
    }
    local_4._0_1_ = 6;
    if (param_2 != (int *)0x0) {
      (**(code **)(*param_2 + 4))();
    }
    param_2 = (int *)0x0;
    local_4._0_1_ = 1;
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 4))();
    }
    goto LAB_00424731;
  case 1:
    local_18 = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_18,&DAT_4f8030);
  case 2:
    local_4._0_1_ = 0x11;
    puVar2 = FUN_004243f0(&local_28,(int *)&local_20);
    piVar3 = (int *)*puVar2;
    local_4._0_1_ = 0x12;
    local_24 = piVar3;
    if (piVar3 != (int *)0x0) {
      (**(code **)*piVar3)();
    }
    local_4._0_1_ = 0x15;
    if (local_28 != (int *)0x0) {
      (**(code **)(*local_28 + 4))();
    }
    local_28 = (int *)0x0;
    piVar3[2] = *piVar1;
    piVar3[3] = piVar1[1];
    piVar3[4] = piVar1[2];
    RefSlot::assignRetaining(&local_34,(int *)&local_24);
    break;
  case 3:
    local_4._0_1_ = 7;
    puVar2 = FUN_004242d0(&local_30,(int *)&local_24);
    piVar3 = (int *)*puVar2;
    local_4._0_1_ = 8;
    local_20 = piVar3;
    if (piVar3 != (int *)0x0) {
      (**(code **)*piVar3)();
    }
    local_4._0_1_ = 0xb;
    if (local_30 != (int *)0x0) {
      (**(code **)(*local_30 + 4))();
    }
    local_30 = (int *)0x0;
    piVar3[2] = *piVar1;
    piVar3[3] = piVar1[1];
    RefSlot::assignRetaining(&local_34,(int *)&local_20);
    break;
  case 4:
    local_4._0_1_ = 0xc;
    puVar2 = FUN_00424360(&local_2c,(int *)&local_20);
    piVar3 = (int *)*puVar2;
    local_4._0_1_ = 0xd;
    local_24 = piVar3;
    if (piVar3 != (int *)0x0) {
      (**(code **)*piVar3)();
    }
    local_4._0_1_ = 0x10;
    if (local_2c != (int *)0x0) {
      (**(code **)(*local_2c + 4))();
    }
    local_2c = (int *)0x0;
    piVar3[2] = *piVar1;
    piVar3[3] = piVar1[1];
    RefSlot::assignRetaining(&local_34,(int *)&local_24);
    break;
  default:
    local_14 = 0;
    local_10 = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_14,&DAT_4eaa7c);
  }
  local_4._0_1_ = 1;
  (**(code **)(*piVar3 + 4))();
  piVar1 = local_34;
  if (local_34 != (int *)0x0) {
    *param_1 = local_34;
    (**(code **)*local_34)();
    local_1c = 1;
    (**(code **)(*piVar1 + 4))();
    return param_1;
  }
LAB_00424731:
  param_2 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&param_2,&DAT_4e9810);
}

// ===== 0x4247c0  FUN_004247c0  (87 байт)
void __fastcall FUN_004247c0(undefined4 *param_1)

{
  
  if ((int *)param_1[3] != (int *)0x0) {
    (**(code **)(*(int *)param_1[3] + 4))();
  }
  param_1[3] = 0;
  FUN_004244e0(param_1);
  return;
}

// ===== 0x424820  FUN_00424820  (278 байт)
undefined4 * __fastcall FUN_00424820(int param_1)

{
  int *piVar1;
  int *unaff_EBX;
  undefined4 *unaff_retaddr;
  int local_1c;
  int *local_18;
  undefined4 local_14;
  int *local_10;
  
  local_14 = 0;
  FUN_00416e60(&local_1c,(int *)(param_1 + 4),*(undefined4 *)(param_1 + 0xc));
  if (local_1c == 0) {
    local_18 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_18,&DAT_4e9810);
  }
  piVar1 = operator_new(0xc);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    piVar1[1] = 0;
    *piVar1 = (int)&PTR_FUN_004ded9c;
    piVar1[2] = 0;
  }
  local_18 = piVar1;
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
    local_18 = (int *)&stack0xffffffd4;
    (**(code **)(*piVar1 + 8))();
    *unaff_retaddr = piVar1;
    (**(code **)*piVar1)();
    local_18 = (int *)0x1;
    puStack_8._0_1_ = 1;
    (**(code **)(*piVar1 + 4))();
    if (unaff_EBX != (int *)0x0) {
      (**(code **)(*unaff_EBX + 4))();
    }
    return unaff_retaddr;
  }
  local_18 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(&local_18,&DAT_4e9810);
}

// ===== 0x424940  Context::initFromSurface  (234 байт)  [high: Video_DirectDraw1Context.cpp:1098. Вызов из 0x41a280; слот 5 поверхности определяет +0c и слот 4 определяет размеры +04/+08]
void __thiscall Context::initFromSurface(void *this,int *param_1)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  
  piVar1 = operator_new(0xc);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    piVar1[1] = 0;
    *piVar1 = (int)&PTR_FUN_004ded9c;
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
  (**(code **)(*piVar1 + 8))();
  (**(code **)(*(int *)this + 0x18))();
  uVar2 = (**(code **)(*param_1 + 0x14))();
  *(undefined4 *)((int)this + 0xc) = uVar2;
  puVar3 = (undefined4 *)(**(code **)(*param_1 + 0x10))(&stack0xffffffe0);
  *(undefined4 *)((int)this + 4) = *puVar3;
  *(undefined4 *)((int)this + 8) = puVar3[1];
  (**(code **)(*piVar1 + 4))();
  (**(code **)(*param_1 + 4))();
  return;
}

// ===== 0x424a30  FUN_00424a30  (37 байт)
void __fastcall FUN_00424a30(undefined4 *param_1)

{
  param_1[2] = param_1[2] + -1;
  if ((param_1[2] == 0) && (param_1 != (undefined4 *)0x0)) {
    FUN_00424a60(param_1);
    _free(param_1);
  }
  return;
}

// ===== 0x424a60  FUN_00424a60  (30 байт)
void __fastcall FUN_00424a60(undefined4 *param_1)

{
  *param_1 = &PTR_LAB_004ded70;
  if ((int *)param_1[1] != (int *)0x0) {
    (**(code **)(*(int *)param_1[1] + 4))();
  }
  param_1[1] = 0;
  return;
}

// ===== 0x424ac0  FUN_00424ac0  (30 байт)
undefined4 * __thiscall FUN_00424ac0(void *this,byte param_1)

{
  thunk_FUN_004247c0(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x424ae0  FUN_00424ae0  (5 байт)
void __fastcall thunk_FUN_004247c0(undefined4 *param_1)

{
  undefined4 uStack_4;
  
  uStack_4 = 0;
  if ((int *)param_1[3] != (int *)0x0) {
    (**(code **)(*(int *)param_1[3] + 4))();
  }
  param_1[3] = 0;
  uStack_4 = 0xffffffff;
  FUN_004244e0(param_1);
  return;
}

// ===== 0x424af0  FUN_00424af0  (5 байт)
void __fastcall thunk_FUN_004244e0(undefined4 *param_1)

{
  undefined4 uStack_4;
  
  uStack_4 = 0;
  if ((int *)param_1[2] != (int *)0x0) {
    (**(code **)(*(int *)param_1[2] + 4))();
  }
  param_1[2] = 0;
  *param_1 = &PTR_LAB_004ded84;
  uStack_4 = 0xffffffff;
  if ((int *)param_1[1] != (int *)0x0) {
    (**(code **)(*(int *)param_1[1] + 4))();
  }
  param_1[1] = 0;
  return;
}

// ===== 0x424b00  ContextDeque::popBack  (76 байт)  [high: Video_DirectDraw1Context.cpp:1208. Release последнего элемента из блока на 4 ссылки; уменьшает размер и сбрасывает смещение при опустошении]
void __fastcall ContextDeque::popBack(int param_1)

{
  int *piVar1;
  uint uVar2;
  int *piVar3;
  uint uVar4;
  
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
  return;
}

// ===== 0x424b50  PaintFactory::makeImage_XRGB8888_Opaque_80386  (134 байт)  [high: Video_DirectDraw1Context.cpp:1238. 0x425c40 (стр. 2025); сервер 0; выделяет 0x10; vtable 0x4dedb0]
undefined4 * __thiscall PaintFactory::makeImage_XRGB8888_Opaque_80386(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_0042d650(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004dedb0;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x424be0  PaintFactory::makeImage_XRGB8888_Opaque_MMX  (134 байт)  [high: Video_DirectDraw1Context.cpp:1260. 0x425c40 (стр. 2033); сервер 1; выделяет 0x10; vtable 0x4dedd8]
undefined4 * __thiscall PaintFactory::makeImage_XRGB8888_Opaque_MMX(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_0042dca0(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004dedd8;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x424c70  PaintFactory::makeImage_XRGB8888_Alpha_80386  (134 байт)  [high: Video_DirectDraw1Context.cpp:1282. 0x425c40 (стр. 2005); сервер 0; выделяет 0x10; vtable 0x4dee00]
undefined4 * __thiscall PaintFactory::makeImage_XRGB8888_Alpha_80386(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_0042dfc0(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004dee00;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x424d00  PaintFactory::makeImage_XRGB8888_Alpha_MMX  (134 байт)  [high: Video_DirectDraw1Context.cpp:1304. 0x425c40 (стр. 2013); сервер 1; выделяет 0x10; vtable 0x4dee28]
undefined4 * __thiscall PaintFactory::makeImage_XRGB8888_Alpha_MMX(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_0042e2f0(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004dee28;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x424d90  PaintFactory::makeImage_RGB565_Opaque_80386  (134 байт)  [high: Video_DirectDraw1Context.cpp:1326. 0x425c40 (стр. 2115); сервер 0; выделяет 0x10; vtable 0x4dee50]
undefined4 * __thiscall PaintFactory::makeImage_RGB565_Opaque_80386(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_0042e5c0(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004dee50;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x424e20  PaintFactory::makeImage_RGB565_Opaque_MMX  (134 байт)  [high: Video_DirectDraw1Context.cpp:1348. 0x425c40 (стр. 2123); сервер 1; выделяет 0x10; vtable 0x4dee78]
undefined4 * __thiscall PaintFactory::makeImage_RGB565_Opaque_MMX(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_0042e900(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004dee78;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x424eb0  PaintFactory::makeImage_RGB565_AlphaLow_80386  (134 байт)  [high: Video_DirectDraw1Context.cpp:1370. 0x425c40 (стр. 2051); сервер 0; выделяет 0x10; vtable 0x4deea0]
undefined4 * __thiscall PaintFactory::makeImage_RGB565_AlphaLow_80386(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_0042ebf0(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004deea0;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x424f40  PaintFactory::makeImage_RGB565_AlphaLow_MMX  (134 байт)  [high: Video_DirectDraw1Context.cpp:1392. 0x425c40 (стр. 2059); сервер 1; выделяет 0x10; vtable 0x4deec8]
undefined4 * __thiscall PaintFactory::makeImage_RGB565_AlphaLow_MMX(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_0042eef0(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004deec8;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x424fd0  PaintFactory::makeImage_RGB565_AlphaNorm_80386  (134 байт)  [high: Video_DirectDraw1Context.cpp:1414. 0x425c40 (стр. 2077); сервер 0; выделяет 0x10; vtable 0x4deef0]
undefined4 * __thiscall PaintFactory::makeImage_RGB565_AlphaNorm_80386(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_0042f200(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004deef0;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x425060  PaintFactory::makeImage_RGB565_AlphaNorm_MMX  (134 байт)  [high: Video_DirectDraw1Context.cpp:1436. 0x425c40 (стр. 2085); сервер 1; выделяет 0x10; vtable 0x4def18]
undefined4 * __thiscall PaintFactory::makeImage_RGB565_AlphaNorm_MMX(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_0042f5e0(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004def18;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x4250f0  PaintFactory::makeImage_RGB565_AlphaOther_80386  (134 байт)  [high: Video_DirectDraw1Context.cpp:1458. 0x425c40 (стр. 2094); сервер 0; выделяет 0x14; vtable 0x4def40]
undefined4 * __thiscall PaintFactory::makeImage_RGB565_AlphaOther_80386(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x14);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_0042faa0(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004def40;
    this_00[4] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x425180  PaintFactory::makeImage_RGB565_AlphaOther_MMX  (134 байт)  [high: Video_DirectDraw1Context.cpp:1480. 0x425c40 (стр. 2102); сервер 1; выделяет 0x14; vtable 0x4def68]
undefined4 * __thiscall PaintFactory::makeImage_RGB565_AlphaOther_MMX(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x14);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_0042ff10(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004def68;
    this_00[4] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x425210  PaintFactory::makeImage_XRGB1555_Opaque_80386  (134 байт)  [high: Video_DirectDraw1Context.cpp:1502. 0x425c40 (стр. 2205); сервер 0; выделяет 0x10; vtable 0x4def90]
undefined4 * __thiscall PaintFactory::makeImage_XRGB1555_Opaque_80386(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00430220(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004def90;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x4252a0  PaintFactory::makeImage_XRGB1555_Opaque_MMX  (134 байт)  [high: Video_DirectDraw1Context.cpp:1524. 0x425c40 (стр. 2213); сервер 1; выделяет 0x10; vtable 0x4defb8]
undefined4 * __thiscall PaintFactory::makeImage_XRGB1555_Opaque_MMX(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00430500(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004defb8;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x425330  PaintFactory::makeImage_XRGB1555_AlphaLow_80386  (134 байт)  [high: Video_DirectDraw1Context.cpp:1546. 0x425c40 (стр. 2141); сервер 0; выделяет 0x10; vtable 0x4defe0]
undefined4 * __thiscall PaintFactory::makeImage_XRGB1555_AlphaLow_80386(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_004307c0(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004defe0;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x4253c0  PaintFactory::makeImage_XRGB1555_AlphaLow_MMX  (134 байт)  [high: Video_DirectDraw1Context.cpp:1568. 0x425c40 (стр. 2149); сервер 1; выделяет 0x10; vtable 0x4df008]
undefined4 * __thiscall PaintFactory::makeImage_XRGB1555_AlphaLow_MMX(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00430a80(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004df008;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x425450  PaintFactory::makeImage_XRGB1555_AlphaNorm_80386  (134 байт)  [high: Video_DirectDraw1Context.cpp:1590. 0x425c40 (стр. 2167); сервер 0; выделяет 0x10; vtable 0x4df030]
undefined4 * __thiscall PaintFactory::makeImage_XRGB1555_AlphaNorm_80386(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00430de0(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004df030;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x4254e0  PaintFactory::makeImage_XRGB1555_AlphaNorm_MMX  (134 байт)  [high: Video_DirectDraw1Context.cpp:1612. 0x425c40 (стр. 2175); сервер 1; выделяет 0x10; vtable 0x4df058]
undefined4 * __thiscall PaintFactory::makeImage_XRGB1555_AlphaNorm_MMX(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_004311c0(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004df058;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x425570  PaintFactory::makeImage_XRGB1555_AlphaOther_80386  (134 байт)  [high: Video_DirectDraw1Context.cpp:1634. 0x425c40 (стр. 2184); сервер 0; выделяет 0x14; vtable 0x4df080]
undefined4 * __thiscall PaintFactory::makeImage_XRGB1555_AlphaOther_80386(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x14);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00431630(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004df080;
    this_00[4] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x425600  PaintFactory::makeImage_XRGB1555_AlphaOther_MMX  (134 байт)  [high: Video_DirectDraw1Context.cpp:1656. 0x425c40 (стр. 2192); сервер 1; выделяет 0x14; vtable 0x4df0a8]
undefined4 * __thiscall PaintFactory::makeImage_XRGB1555_AlphaOther_MMX(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x14);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00431a50(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004df0a8;
    this_00[4] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x425690  PaintFactory::makeImage_RGB332_Opaque_80386  (134 байт)  [high: Video_DirectDraw1Context.cpp:1678. 0x425c40 (стр. 2248); сервер 0; выделяет 0x10; vtable 0x4df0d0]
undefined4 * __thiscall PaintFactory::makeImage_RGB332_Opaque_80386(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00431d20(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004df0d0;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x425720  PaintFactory::makeImage_RGB332_Opaque_MMX  (134 байт)  [high: Video_DirectDraw1Context.cpp:1700. 0x425c40 (стр. 2256); сервер 1; выделяет 0x10; vtable 0x4df0f8]
undefined4 * __thiscall PaintFactory::makeImage_RGB332_Opaque_MMX(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00431ff0(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004df0f8;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x4257b0  PaintFactory::makeImage_RGB332_Alpha_shared  (134 байт)  [high: Video_DirectDraw1Context.cpp:1722. 0x425c40 (стр. 2229/2236); сервер 0/1; выделяет 0x10; vtable 0x4df120]
undefined4 * __thiscall PaintFactory::makeImage_RGB332_Alpha_shared(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00432300(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004df120;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x425840  PaintFactory::makeColor_32bit_80386  (134 байт)  [high: Video_DirectDraw1Context.cpp:1744. 0x426560 (стр. 2326); сервер 0; выделяет 0x10; vtable 0x4df148]
undefined4 * __thiscall PaintFactory::makeColor_32bit_80386(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_004325f0(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004df148;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x4258d0  PaintFactory::makeColor_32bit_MMX  (134 байт)  [high: Video_DirectDraw1Context.cpp:1766. 0x426560 (стр. 2335); сервер 1; выделяет 0x10; vtable 0x4df16c]
undefined4 * __thiscall PaintFactory::makeColor_32bit_MMX(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00432bb0(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004df16c;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x425960  PaintFactory::makeColor_RGB565_80386  (134 байт)  [high: Video_DirectDraw1Context.cpp:1788. 0x426560 (стр. 2346); сервер 0; выделяет 0x10; vtable 0x4df190]
undefined4 * __thiscall PaintFactory::makeColor_RGB565_80386(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00432f50(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004df190;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x4259f0  PaintFactory::makeColor_RGB565_MMX  (134 байт)  [high: Video_DirectDraw1Context.cpp:1810. 0x426560 (стр. 2353); сервер 1; выделяет 0x10; vtable 0x4df1b4]
undefined4 * __thiscall PaintFactory::makeColor_RGB565_MMX(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00433310(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004df1b4;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x425a80  PaintFactory::makeColor_XRGB1555_80386  (134 байт)  [high: Video_DirectDraw1Context.cpp:1832. 0x426560 (стр. 2362); сервер 0; выделяет 0x10; vtable 0x4df1d8]
undefined4 * __thiscall PaintFactory::makeColor_XRGB1555_80386(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_004336c0(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004df1d8;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x425b10  PaintFactory::makeColor_XRGB1555_MMX  (134 байт)  [high: Video_DirectDraw1Context.cpp:1854. 0x426560 (стр. 2369); сервер 1; выделяет 0x10; vtable 0x4df1fc]
undefined4 * __thiscall PaintFactory::makeColor_XRGB1555_MMX(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00433a90(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004df1fc;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x425ba0  PaintFactory::makeColor_RGB332_shared  (134 байт)  [high: Video_DirectDraw1Context.cpp:1876. 0x426560 (стр. 2378/2385); сервер 0/1; выделяет 0x10; vtable 0x4df220]
undefined4 * __thiscall PaintFactory::makeColor_RGB332_shared(void *this,undefined4 *param_1)

{
  undefined4 *this_00;
  
  this_00 = operator_new(0x10);
  if (this_00 == (undefined4 *)0x0) {
    this_00 = (undefined4 *)0x0;
  }
  else {
    FUN_00433df0(this_00,(undefined4 *)*param_1);
    *this_00 = &PTR_FUN_004df220;
    this_00[3] = 0;
  }
  *(undefined4 **)this = this_00;
  if (this_00 != (undefined4 *)0x0) {
    (**(code **)*this_00)();
  }
  return this;
}

// ===== 0x425c30  FUN_00425c30  (5 байт)
void __fastcall thunk_FUN_00421f10(int param_1)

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

// ===== 0x425c40  Context::createImagePaintServer  (2192 байт)  [high: Video_DirectDraw1Context.cpp:1939. Точное имя в журнале; выбор по формату контекста и поверхности и Beautiness; обращение к слоту 6 результата]
/* WARNING: Type propagation algorithm not settling */

undefined4 * __thiscall Context::createImagePaintServer(void *this,undefined4 param_1,void *param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  bool bVar5;
  undefined4 *unaff_retaddr;
  undefined4 in_stack_0000001c;
  int *local_80;
  int *local_7c;
  int iStack_78;
  int aiStack_74 [2];
  int iStack_60;
  int iStack_5c;
  int aiStack_58 [3];
  int iStack_4c;
  int iStack_48;
  int iStack_44;
  int iStack_40;
  int iStack_3c;
  int iStack_38;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  int iStack_1c;
  int aiStack_18 [2];
  void *local_10;
  
  local_10 = (void *)0x0;
  local_80 = (int *)0x0;
  piVar1 = FUN_00418130(param_2,(int *)&local_7c);
  iVar2 = *piVar1;
  if (local_7c != (int *)0x0) {
    (**(code **)(*local_7c + 4))();
  }
  if (iVar2 == 0) {
    local_7c = (int *)0x0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_7c,&DAT_4f8030);
  }
  iVar2 = FUN_00418300();
  piVar1 = FUN_00418130(param_2,(int *)&local_7c);
  local_4._0_1_ = 2;
  iVar3 = (**(code **)(*(int *)*piVar1 + 0x14))();
  local_4._0_1_ = 1;
  if (local_7c != (int *)0x0) {
    (**(code **)(*local_7c + 4))();
  }
  aiStack_18[0] = FUN_00418340();
  switch(*(undefined4 *)((int)this + 0xc)) {
  case 3:
    switch(iVar3) {
    case 1:
    case 5:
    case 7:
    case 9:
      if (iVar2 == 0) {
        local_7c = this;
        piVar1 = PaintFactory::makeImage_XRGB8888_Alpha_80386(&stack0xffffff94,&local_7c);
        local_4._0_1_ = 5;
        RefSlot::assignRetaining(&local_80,piVar1);
        local_4._0_1_ = 1;
        FUN_0044bb80((int *)&stack0xffffff94);
      }
      else if (iVar2 == 1) {
        local_7c = this;
        piVar1 = PaintFactory::makeImage_XRGB8888_Alpha_MMX(aiStack_74 + 1,&local_7c);
        local_4._0_1_ = 6;
        RefSlot::assignRetaining(&local_80,piVar1);
        local_4._0_1_ = 1;
        FUN_0044bb80(aiStack_74 + 1);
      }
      break;
    case 3:
    case 6:
    case 8:
      if (iVar2 == 0) {
        local_7c = this;
        piVar1 = PaintFactory::makeImage_XRGB8888_Opaque_80386(aiStack_74,&local_7c);
        local_4._0_1_ = 3;
        RefSlot::assignRetaining(&local_80,piVar1);
        local_4._0_1_ = 1;
        FUN_0044bb80(aiStack_74);
      }
      else if (iVar2 == 1) {
        local_7c = this;
        piVar1 = PaintFactory::makeImage_XRGB8888_Opaque_MMX(&iStack_78,&local_7c);
        local_4._0_1_ = 4;
        RefSlot::assignRetaining(&local_80,piVar1);
        local_4._0_1_ = 1;
        FUN_0044bb80(&iStack_78);
      }
    }
    break;
  case 6:
    switch(iVar3) {
    case 1:
    case 5:
    case 7:
    case 9:
      if (aiStack_18[0] == 1) {
LAB_00425fee:
        if (iVar2 == 0) {
          local_7c = this;
          piVar1 = PaintFactory::makeImage_RGB565_AlphaLow_80386(&iStack_4c,&local_7c);
          local_4._0_1_ = 9;
          RefSlot::assignRetaining(&local_80,piVar1);
          local_4._0_1_ = 1;
          FUN_0044bb80(&iStack_4c);
        }
        else if (iVar2 == 1) {
          local_7c = this;
          piVar1 = PaintFactory::makeImage_RGB565_AlphaLow_MMX(aiStack_58 + 2,&local_7c);
          local_4._0_1_ = 10;
          RefSlot::assignRetaining(&local_80,piVar1);
          local_4._0_1_ = 1;
          FUN_0044bb80(aiStack_58 + 2);
        }
      }
      else {
        if (aiStack_18[0] == 0) {
          if (iVar3 == 7) goto LAB_00425fee;
          bVar5 = iVar3 == 9;
        }
        else {
          bVar5 = aiStack_18[0] == 2;
        }
        if (bVar5) {
          if (iVar2 == 0) {
            local_7c = this;
            piVar1 = PaintFactory::makeImage_RGB565_AlphaNorm_80386(aiStack_58 + 1,&local_7c);
            local_4._0_1_ = 0xb;
            RefSlot::assignRetaining(&local_80,piVar1);
            local_4._0_1_ = 1;
            FUN_0044bb80(aiStack_58 + 1);
          }
          else if (iVar2 == 1) {
            local_7c = this;
            piVar1 = PaintFactory::makeImage_RGB565_AlphaNorm_MMX(aiStack_58,&local_7c);
            local_4._0_1_ = 0xc;
            RefSlot::assignRetaining(&local_80,piVar1);
            local_4._0_1_ = 1;
            FUN_0044bb80(aiStack_58);
          }
        }
        else if (iVar2 == 0) {
          local_7c = this;
          piVar1 = PaintFactory::makeImage_RGB565_AlphaOther_80386(&iStack_5c,&local_7c);
          local_4._0_1_ = 0xd;
          RefSlot::assignRetaining(&local_80,piVar1);
          local_4._0_1_ = 1;
          FUN_0044bb80(&iStack_5c);
        }
        else if (iVar2 == 1) {
          local_7c = this;
          piVar1 = PaintFactory::makeImage_RGB565_AlphaOther_MMX(&iStack_60,&local_7c);
          local_4._0_1_ = 0xe;
          RefSlot::assignRetaining(&local_80,piVar1);
          local_4._0_1_ = 1;
          FUN_0044bb80(&iStack_60);
        }
      }
      break;
    case 3:
    case 6:
    case 8:
      if (iVar2 == 0) {
        local_7c = this;
        piVar1 = PaintFactory::makeImage_RGB565_Opaque_80386(&stack0xffffff9c,&local_7c);
        local_4._0_1_ = 7;
        RefSlot::assignRetaining(&local_80,piVar1);
        local_4._0_1_ = 1;
        FUN_0044bb80((int *)&stack0xffffff9c);
      }
      else if (iVar2 == 1) {
        local_7c = this;
        piVar1 = PaintFactory::makeImage_RGB565_Opaque_MMX(&stack0xffffff98,&local_7c);
        local_4._0_1_ = 8;
        RefSlot::assignRetaining(&local_80,piVar1);
        local_4._0_1_ = 1;
        FUN_0044bb80((int *)&stack0xffffff98);
      }
    }
    break;
  case 8:
    switch(iVar3) {
    case 1:
    case 5:
    case 7:
    case 9:
      if (aiStack_18[0] == 1) {
LAB_00426229:
        if (iVar2 == 0) {
          local_7c = this;
          piVar1 = PaintFactory::makeImage_XRGB1555_AlphaLow_80386(&iStack_2c,&local_7c);
          local_4._0_1_ = 0x11;
          RefSlot::assignRetaining(&local_80,piVar1);
          local_4._0_1_ = 1;
          FUN_0044bb80(&iStack_2c);
        }
        else if (iVar2 == 1) {
          local_7c = this;
          piVar1 = PaintFactory::makeImage_XRGB1555_AlphaLow_MMX(&iStack_30,&local_7c);
          local_4._0_1_ = 0x12;
          RefSlot::assignRetaining(&local_80,piVar1);
          local_4._0_1_ = 1;
          FUN_0044bb80(&iStack_30);
        }
      }
      else {
        if (aiStack_18[0] == 0) {
          if (iVar3 == 7) goto LAB_00426229;
          bVar5 = iVar3 == 9;
        }
        else {
          bVar5 = aiStack_18[0] == 2;
        }
        if (bVar5) {
          if (iVar2 == 0) {
            local_7c = this;
            piVar1 = PaintFactory::makeImage_XRGB1555_AlphaNorm_80386(&iStack_34,&local_7c);
            local_4._0_1_ = 0x13;
            RefSlot::assignRetaining(&local_80,piVar1);
            local_4._0_1_ = 1;
            FUN_0044bb80(&iStack_34);
          }
          else if (iVar2 == 1) {
            local_7c = this;
            piVar1 = PaintFactory::makeImage_XRGB1555_AlphaNorm_MMX(&iStack_38,&local_7c);
            local_4._0_1_ = 0x14;
            RefSlot::assignRetaining(&local_80,piVar1);
            local_4._0_1_ = 1;
            FUN_0044bb80(&iStack_38);
          }
        }
        else if (iVar2 == 0) {
          local_7c = this;
          piVar1 = PaintFactory::makeImage_XRGB1555_AlphaOther_80386(&iStack_3c,&local_7c);
          local_4._0_1_ = 0x15;
          RefSlot::assignRetaining(&local_80,piVar1);
          local_4._0_1_ = 1;
          FUN_0044bb80(&iStack_3c);
        }
        else if (iVar2 == 1) {
          local_7c = this;
          piVar1 = PaintFactory::makeImage_XRGB1555_AlphaOther_MMX(&iStack_40,&local_7c);
          local_4._0_1_ = 0x16;
          RefSlot::assignRetaining(&local_80,piVar1);
          local_4._0_1_ = 1;
          FUN_0044bb80(&iStack_40);
        }
      }
      break;
    case 3:
    case 6:
    case 8:
      if (iVar2 == 0) {
        local_7c = this;
        piVar1 = PaintFactory::makeImage_XRGB1555_Opaque_80386(&iStack_44,&local_7c);
        local_4._0_1_ = 0xf;
        RefSlot::assignRetaining(&local_80,piVar1);
        local_4._0_1_ = 1;
        FUN_0044bb80(&iStack_44);
      }
      else if (iVar2 == 1) {
        local_7c = this;
        piVar1 = PaintFactory::makeImage_XRGB1555_Opaque_MMX(&iStack_48,&local_7c);
        local_4._0_1_ = 0x10;
        RefSlot::assignRetaining(&local_80,piVar1);
        local_4._0_1_ = 1;
        FUN_0044bb80(&iStack_48);
      }
    }
    break;
  case 0xf:
    switch(iVar3) {
    case 1:
    case 5:
    case 7:
    case 9:
      if (iVar2 == 0) {
        local_7c = this;
        piVar1 = PaintFactory::makeImage_RGB332_Alpha_shared(&iStack_1c,&local_7c);
        RefSlot::assignRetaining(&local_80,piVar1);
        piVar1 = &iStack_1c;
      }
      else {
        if (iVar2 != 1) break;
        local_7c = this;
        piVar1 = PaintFactory::makeImage_RGB332_Alpha_shared(&iStack_20,&local_7c);
        RefSlot::assignRetaining(&local_80,piVar1);
        piVar1 = &iStack_20;
      }
      local_4._0_1_ = 1;
      FUN_0044bb80(piVar1);
      break;
    case 3:
    case 6:
    case 8:
      if (iVar2 == 0) {
        local_7c = this;
        piVar1 = PaintFactory::makeImage_RGB332_Opaque_80386(&iStack_24,&local_7c);
        local_4._0_1_ = 0x17;
        RefSlot::assignRetaining(&local_80,piVar1);
        local_4._0_1_ = 1;
        FUN_0044bb80(&iStack_24);
      }
      else if (iVar2 == 1) {
        local_7c = this;
        piVar1 = PaintFactory::makeImage_RGB332_Opaque_MMX(&iStack_28,&local_7c);
        local_4._0_1_ = 0x18;
        RefSlot::assignRetaining(&local_80,piVar1);
        local_4._0_1_ = 1;
        FUN_0044bb80(&iStack_28);
      }
    }
  }
  if (DAT_513e50 != '\0') {
    FUN_004228a0("Context::createImagePaintServer");
    FUN_00422990("painter.isNotNull ():",(uint)(local_7c != (int *)0x0));
    pcVar4 = FUN_00422b20(iVar2);
    FUN_00422920("ServerType:",pcVar4);
    FUN_00422990("ContextFormat:",*(undefined4 *)((int)this + 0xc));
    pcVar4 = FUN_00422b40(*(undefined4 *)((int)this + 0xc));
    FUN_00422920("ContextFormat:",pcVar4);
    FUN_00422990("SurfaceFormat:",iVar3);
    pcVar4 = FUN_00422b40(iVar3);
    FUN_00422920("SurfaceFormat:",pcVar4);
    FUN_00422990("Beautiness:",in_stack_0000001c);
    pcVar4 = FUN_00422c00(in_stack_0000001c);
    aiStack_74[1] = 0x42644b;
    FUN_00422920("Beautiness:",pcVar4);
    aiStack_58[1] = 0x426453;
    FUN_00422900();
  }
  piVar1 = local_80;
  if (local_80 == (int *)0x0) {
    aiStack_18[0] = 0;
    aiStack_18[1] = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(aiStack_18,&DAT_4eaa7c);
  }
  (**(code **)(*local_80 + 0x18))(param_2);
  *unaff_retaddr = piVar1;
  (**(code **)*piVar1)();
  aiStack_18[1] = 1;
  (**(code **)(*piVar1 + 4))();
  return unaff_retaddr;
}

// ===== 0x426560  Context::createColorPaintServer  (739 байт)  [high: Video_DirectDraw1Context.cpp:2297. Точное имя в журнале; выбор по формату контекста и ServerType; обращение к слоту 6 результата]
/* WARNING: Type propagation algorithm not settling */

undefined4 * __thiscall Context::createColorPaintServer(void *this,undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int *piVar2;
  char *pcVar3;
  undefined4 *unaff_retaddr;
  int *local_3c;
  int *local_38;
  int *local_34;
  int *local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c [3];
  void *local_10;
  
  local_10 = (void *)0x0;
  local_3c = (int *)0x0;
  iVar1 = FUN_00418300();
  switch(*(undefined4 *)((int)this + 0xc)) {
  case 1:
  case 3:
    if (iVar1 == 0) {
      local_38 = this;
      piVar2 = PaintFactory::makeColor_32bit_80386(&local_30,&local_38);
      local_4._0_1_ = 2;
      RefSlot::assignRetaining(&local_3c,piVar2);
      if (local_30 != (int *)0x0) {
        (**(code **)(*local_30 + 4))();
      }
    }
    else if (iVar1 == 1) {
      local_38 = this;
      piVar2 = PaintFactory::makeColor_32bit_MMX(&local_34,&local_38);
      local_4._0_1_ = 3;
      RefSlot::assignRetaining(&local_3c,piVar2);
      if (local_34 != (int *)0x0) {
        (**(code **)(*local_34 + 4))();
      }
    }
    break;
  case 6:
    if (iVar1 == 0) {
      local_38 = this;
      piVar2 = PaintFactory::makeColor_RGB565_80386(&local_28,&local_38);
      local_4._0_1_ = 4;
      RefSlot::assignRetaining(&local_3c,piVar2);
      FUN_0044bb80(&local_28);
    }
    else if (iVar1 == 1) {
      local_38 = this;
      piVar2 = PaintFactory::makeColor_RGB565_MMX(&local_2c,&local_38);
      local_4._0_1_ = 5;
      RefSlot::assignRetaining(&local_3c,piVar2);
      FUN_0044bb80(&local_2c);
    }
    break;
  case 8:
    if (iVar1 == 0) {
      local_38 = this;
      piVar2 = PaintFactory::makeColor_XRGB1555_80386(&local_20,&local_38);
      local_4._0_1_ = 6;
      RefSlot::assignRetaining(&local_3c,piVar2);
      FUN_0044bb80(&local_20);
    }
    else if (iVar1 == 1) {
      local_38 = this;
      piVar2 = PaintFactory::makeColor_XRGB1555_MMX(&local_24,&local_38);
      local_4._0_1_ = 7;
      RefSlot::assignRetaining(&local_3c,piVar2);
      FUN_0044bb80(&local_24);
    }
    break;
  case 0xf:
    if (iVar1 == 0) {
      local_38 = this;
      piVar2 = PaintFactory::makeColor_RGB332_shared(local_1c + 1,&local_38);
      RefSlot::assignRetaining(&local_3c,piVar2);
      piVar2 = local_1c + 1;
    }
    else {
      if (iVar1 != 1) break;
      local_38 = this;
      piVar2 = PaintFactory::makeColor_RGB332_shared(local_1c,&local_38);
      RefSlot::assignRetaining(&local_3c,piVar2);
      piVar2 = local_1c;
    }
    FUN_0044bb80(piVar2);
  }
  piVar2 = local_3c;
  if (DAT_513e50 != '\0') {
    FUN_004228a0("Context::createColorPaintServer");
    piVar2 = local_38;
    FUN_00422990("painter.isNotNull ():",(uint)(local_38 != (int *)0x0));
    pcVar3 = FUN_00422b20(iVar1);
    FUN_00422920("ServerType:",pcVar3);
    FUN_00422990("ContextFormat:",*(undefined4 *)((int)this + 0xc));
    pcVar3 = FUN_00422b40(*(undefined4 *)((int)this + 0xc));
    FUN_00422920("ContextFormat:",pcVar3);
    local_2c = 0x4267dc;
    FUN_00422900();
  }
  if (piVar2 == (int *)0x0) {
    local_1c[2] = 0;
    local_1c[1] = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_1c + 1,&DAT_4eaa7c);
  }
  (**(code **)(*piVar2 + 0x18))(param_2);
  *unaff_retaddr = piVar2;
  (**(code **)*piVar2)();
  local_1c[2] = 1;
  (**(code **)(*piVar2 + 4))();
  return unaff_retaddr;
}

// ===== 0x426870  Context::createPaintServer  (292 байт)  [high: Video_DirectDraw1Context.cpp:2418. Первый DWORD описателя: 0 вызывает 0x426560; 1 вызывает 0x425c40; прочие ветви бросают исключения]
undefined4 * __thiscall Context::createPaintServer(void *this,undefined4 *param_1,int *param_2)

{
  int *piVar1;
  int *local_2c;
  int *local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  
  local_24 = 0;
  local_2c = (int *)0x0;
  switch(*param_2) {
  case 0:
    piVar1 = Context::createColorPaintServer(this,&param_2,param_2);
    RefSlot::assignRetaining(&local_2c,piVar1);
    local_28 = param_2;
    break;
  case 1:
    piVar1 = Context::createImagePaintServer(this,&local_28,param_2);
    RefSlot::assignRetaining(&local_2c,piVar1);
    break;
  case 2:
    local_20 = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_20,&DAT_4f8030);
  case 3:
    local_1c = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_1c,&DAT_4f8030);
  case 4:
    local_18 = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_18,&DAT_4f8030);
  default:
    local_14 = 0;
    local_10 = 0;
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(&local_14,&DAT_4eaa7c);
  }
  if (local_28 != (int *)0x0) {
    (**(code **)(*local_28 + 4))();
  }
  piVar1 = local_2c;
  *param_1 = local_2c;
  if (local_2c != (int *)0x0) {
    (**(code **)*local_2c)();
  }
  local_24 = 1;
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 4))();
  }
  return param_1;
}

// ===== 0x4269b0  Context::endFrame  (178 байт)  [high: Video_DirectDraw1Context.cpp:2477. render-re.md и LayerRenderer.h: слот 12; сохраняет ссылку до 0x424b00 и вызова слота 9]
void __fastcall Context::endFrame(int *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  uint uVar4;
  int *piVar5;
  
  piVar5 = (int *)0x0;
  if (param_1[0xc] != 0) {
    iVar1 = param_1[0xc] + param_1[0xb] + -1;
    uVar4 = (int)(iVar1 + (iVar1 >> 0x1f & 3U)) >> 2;
    iVar3 = uVar4 * -4;
    if ((uint)param_1[10] <= uVar4) {
      uVar4 = uVar4 - param_1[10];
    }
    piVar5 = (int *)(*(int *)(param_1[9] + uVar4 * 4) + (iVar1 + iVar3) * 4);
    puVar2 = (undefined4 *)*piVar5;
    if (puVar2 != (undefined4 *)0x0) {
      (**(code **)*puVar2)();
    }
    piVar5 = (int *)*piVar5;
    ContextDeque::popBack((int)(param_1 + 8));
    (**(code **)(*param_1 + 0x24))();
  }
  if (piVar5 != (int *)0x0) {
    (**(code **)(*piVar5 + 4))();
  }
  return;
}

// ===== 0x426a70  Context::clearFrameStack  (92 байт)  [high: Video_DirectDraw1Context.cpp:2510. Цикл Release по деку +20 до нулевого размера +30; вызов из 0x426b00]
void __fastcall Context::clearFrameStack(int param_1)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  uint uVar5;
  
  iVar3 = *(int *)(param_1 + 0x30);
  while (iVar3 != 0) {
    if (*(int *)(param_1 + 0x30) != 0) {
      uVar2 = *(int *)(param_1 + 0x2c) + -1 + *(int *)(param_1 + 0x30);
      uVar5 = uVar2 >> 2;
      if (*(uint *)(param_1 + 0x28) <= uVar5) {
        uVar5 = uVar5 - *(uint *)(param_1 + 0x28);
      }
      piVar1 = (int *)(*(int *)(*(int *)(param_1 + 0x24) + uVar5 * 4) + (uVar2 & 3) * 4);
      piVar4 = (int *)*piVar1;
      if (piVar4 != (int *)0x0) {
        (**(code **)(*piVar4 + 4))();
      }
      *piVar1 = 0;
      piVar1 = (int *)(param_1 + 0x30);
      *piVar1 = *piVar1 + -1;
      if (*piVar1 == 0) {
        *(undefined4 *)(param_1 + 0x2c) = 0;
      }
    }
    iVar3 = *(int *)(param_1 + 0x30);
  }
  return;
}

// ===== 0x426ad0  Context::construct  (46 байт)  [high: Video_DirectDraw1Context.cpp:2545. Vtable 0x4df2c8; инициализация дека +20 и признаков курсора +34/+38; вызов 0x4297e0]
void __fastcall Context::construct(undefined4 *param_1)

{
  *param_1 = &PTR_LAB_004df2c8;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[9] = 0;
  param_1[10] = 0;
  param_1[0xb] = 0;
  param_1[0xc] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[0xd] = 1;
  *(undefined1 *)(param_1 + 0xe) = 1;
  return;
}

// ===== 0x426b00  Context::destroy  (123 байт)  [high: Video_DirectDraw1Context.cpp:2563. Vtable 0x4df2c8; 0x426a70 и 0x421f10 для дека; Release полей +14 и +10]
void __fastcall Context::destroy(undefined4 *param_1)

{
  
  *param_1 = &PTR_LAB_004df2c8;
  Context::clearFrameStack((int)param_1);
  local_4._0_1_ = 1;
  FUN_00421f10((int)(param_1 + 8));
  if ((int *)param_1[5] != (int *)0x0) {
    (**(code **)(*(int *)param_1[5] + 4))();
  }
  param_1[5] = 0;
  if ((int *)param_1[4] != (int *)0x0) {
    (**(code **)(*(int *)param_1[4] + 4))();
  }
  param_1[4] = 0;
  return;
}

// ===== 0x426b80  ContextDeque::throwTooLong  (122 байт)  [high: Video_DirectDraw1Context.cpp:2583. Строка deque<T> too long и __CxxThrowException_8; проверка ёмкости в 0x426c20]
void ContextDeque::throwTooLong(void)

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

// ===== 0x426c00  Context::scalarDeletingDestructor  (30 байт)  [high: Video_DirectDraw1Context.cpp:2610. 0x426b00 и условный _free по биту 0 аргумента]
undefined4 * __thiscall Context::scalarDeletingDestructor(void *this,byte param_1)

{
  Context::destroy(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x426c20  ContextDeque::growMap  (292 байт)  [high: Video_DirectDraw1Context.cpp:2621. Увеличивает таблицу указателей блоков дека минимум на 8 при обычном росте; копирует с учётом заворота]
void __thiscall ContextDeque::growMap(void *this,uint param_1)

{
  uint uVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  uint uVar6;
  
  uVar6 = param_1;
  if (0xfffffffU - *(int *)((int)this + 8) < param_1) {
    ContextDeque::throwTooLong();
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

// ===== 0x426d50  ContextDeque::pushBack  (126 байт)  [high: Video_DirectDraw1Context.cpp:2673. При необходимости 0x426c20 и блок 0x10; копирование ссылки 0x423e80 и увеличение размера +10]
void __thiscall ContextDeque::pushBack(void *this,int *param_1)

{
  void *pvVar1;
  uint uVar2;
  uint uVar3;
  
  if (((*(int *)((int)this + 0xc) + *(int *)((int)this + 0x10) & 3U) == 0) &&
     (*(uint *)((int)this + 8) <= *(int *)((int)this + 0x10) + 4U >> 2)) {
    ContextDeque::growMap(this,1);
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
  ContextDeque::copyConstructRef((int *)(*(int *)(*(int *)((int)this + 4) + uVar3 * 4) + (uVar2 & 3) * 4),param_1);
  *(int *)((int)this + 0x10) = *(int *)((int)this + 0x10) + 1;
  return;
}

// ===== 0x426dd0  Context::beginFrame  (83 байт)  [high: Video_DirectDraw1Context.cpp:2699. render-re.md и LayerRenderer.h: слот 11; 0x426d50 сохраняет ссылку +14 в деке +20 перед слотом 9]
void __fastcall Context::beginFrame(int *param_1)

{
  
  ContextDeque::pushBack(param_1 + 8,param_1 + 5);
  (**(code **)(*param_1 + 0x24))();
  return;
}

// ===== 0x427230  DirectDraw1Context::presentWindow_8_16_32_80386  (462 байт)  [high: Video_DirectDraw1Context.cpp:2709. Строка в 0x422fb0 и самой функции; Lock и Unlock буфера Back; Primary->Blt по клиентской области]
void __fastcall DirectDraw1Context::presentWindow_8_16_32_80386(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  int unaff_ESI;
  undefined4 *puVar5;
  int unaff_EDI;
  undefined4 *puVar6;
  char *pcVar7;
  undefined4 *puStack_c8;
  int iStack_b4;
  undefined4 uStack_b0;
  undefined4 local_ac;
  undefined1 auStack_a8 [8];
  tagRECT atStack_a0 [2];
  int iStack_80;
  undefined4 auStack_7c [4];
  undefined4 *puStack_6c;
  void *pvStack_24;
  undefined4 uStack_1c;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  (**(code **)(**(int **)(param_1 + 0x4a0) + 0x10))();
  puStack_c8 = (undefined4 *)&stack0xffffff34;
  FUN_00416ab0(auStack_a8,*(undefined4 **)(param_1 + 0x4a0));
  auStack_7c[0] = 0x6c;
  iVar1 = (**(code **)(**(int **)(param_1 + 0x6c) + 100))(*(int **)(param_1 + 0x6c),0,auStack_7c,1);
  if (iVar1 == -0x7789fe3e) {
    (**(code **)(**(int **)(param_1 + 0x6c) + 0x6c))(*(int **)(param_1 + 0x6c));
    pcVar7 = 
    "DirectDraw1Context::presentWindow_8_16_32_80386: Back->Lock ( NULL, &ddsd, DDLOCK_WAIT,  NULL )"
    ;
    iVar1 = -0x7789fe3e;
  }
  else if (iVar1 == 0) {
    uVar2 = (**(code **)(**(int **)(param_1 + 0x4a0) + 0x14))();
    uVar3 = FUN_00416740(uVar2);
    iVar1 = 0;
    if (unaff_ESI != 0) {
      do {
        puVar5 = puStack_c8;
        puVar6 = puStack_6c;
        for (uVar4 = uVar3 * unaff_EDI >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
          *puVar6 = *puVar5;
          puVar5 = puVar5 + 1;
          puVar6 = puVar6 + 1;
        }
        for (uVar4 = uVar3 * unaff_EDI & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
          *(undefined1 *)puVar6 = *(undefined1 *)puVar5;
          puVar5 = (undefined4 *)((int)puVar5 + 1);
          puVar6 = (undefined4 *)((int)puVar6 + 1);
        }
        puStack_6c = (undefined4 *)((int)puStack_6c + iStack_80);
        puStack_c8 = (undefined4 *)((int)puStack_c8 + iStack_b4);
        iVar1 = iVar1 + 1;
      } while (iVar1 != unaff_ESI);
    }
    iVar1 = (**(code **)(**(int **)(param_1 + 0x6c) + 0x80))(*(int **)(param_1 + 0x6c),0);
    if (iVar1 != 0) goto LAB_004273d1;
    uStack_b0 = 0;
    local_ac = 0;
    GetClientRect(*(HWND *)(param_1 + 0x78),atStack_a0);
    MapWindowPoints(*(HWND *)(param_1 + 0x78),(HWND)0x0,(LPPOINT)atStack_a0,2);
    iVar1 = (**(code **)(**(int **)(param_1 + 0x68) + 0x14))
                      (*(int **)(param_1 + 0x68),atStack_a0,*(undefined4 *)(param_1 + 0x6c),
                       &uStack_b0,0x1000000,0);
    if (iVar1 == -0x7789fe3e) {
      (**(code **)(**(int **)(param_1 + 0x68) + 0x6c))(*(int **)(param_1 + 0x68));
      (**(code **)(**(int **)(param_1 + 0x6c) + 0x6c))(*(int **)(param_1 + 0x6c));
      goto LAB_004273d1;
    }
    if (iVar1 == 0) goto LAB_004273d1;
    pcVar7 = 
    "DirectDraw1Context::presentWindow_8_16_32_80386:Primary->Blt ( &dr, Back, &sr, DDBLT_WAIT, NULL )"
    ;
  }
  else {
    pcVar7 = 
    "DirectDraw1Context::presentWindow_8_16_32_80386: Back->Lock ( NULL, &ddsd, DDLOCK_WAIT,  NULL )"
    ;
  }
  FUN_00422f70(iVar1,pcVar7);
LAB_004273d1:
  uStack_1c = 0xffffffff;
  FUN_00416b20((int *)&stack0xffffff44);
  return;
}

// ===== 0x4282e0  DirectDraw1Context::presentFullScreen_8_16_32_80386  (403 байт)  [high: Video_DirectDraw1Context.cpp:2802. Имя в 0x422fb0; копирование строк в Primary либо Back и Flip при наличии Back]
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void __fastcall DirectDraw1Context::presentFullScreen_8_16_32_80386(int param_1)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int unaff_EBP;
  undefined4 *unaff_ESI;
  undefined4 *puVar5;
  int *unaff_EDI;
  undefined4 *puVar6;
  int iStack_9c;
  int iStack_7c;
  undefined4 *puStack_68;
  void *pvStack_20;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  if (*(int **)(param_1 + 0x6c) == (int *)0x0) {
    iVar2 = (**(code **)(**(int **)(param_1 + 0x68) + 100))();
    if (iVar2 != 0) {
      if (iVar2 == -0x7789fe3e) {
        (**(code **)(**(int **)(param_1 + 0x68) + 0x6c))();
      }
      FUN_00422f70(iVar2,"presentFullScreen_8_16_32_80386 Primary");
      return;
    }
  }
  else {
    iVar2 = (**(code **)(**(int **)(param_1 + 0x6c) + 100))();
    if (iVar2 != 0) {
      if (iVar2 == -0x7789fe3e) {
        (**(code **)(**(int **)(param_1 + 0x68) + 0x6c))();
      }
      FUN_00422f70(iVar2,"presentFullScreen_8_16_32_80386 Back");
      return;
    }
  }
  FUN_00416ab0(&stack0xffffff68,*(undefined4 **)(param_1 + 0x4a0));
  iStack_9c = 0;
  if (*(int *)(param_1 + 0x4a8) != 0) {
    do {
      uVar4 = *(uint *)(param_1 + 0x4ac);
      puVar5 = unaff_ESI;
      puVar6 = puStack_68;
      for (uVar3 = uVar4 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
        *puVar6 = *puVar5;
        puVar5 = puVar5 + 1;
        puVar6 = puVar6 + 1;
      }
      for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
        *(undefined1 *)puVar6 = *(undefined1 *)puVar5;
        puVar5 = (undefined4 *)((int)puVar5 + 1);
        puVar6 = (undefined4 *)((int)puVar6 + 1);
      }
      puStack_68 = (undefined4 *)((int)puStack_68 + iStack_7c);
      unaff_ESI = (undefined4 *)((int)unaff_ESI + unaff_EBP);
      iStack_9c = iStack_9c + 1;
    } while (iStack_9c != *(int *)(param_1 + 0x4a8));
  }
  piVar1 = *(int **)(param_1 + 0x6c);
  if (piVar1 == (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x68) + 0x80))(*(int **)(param_1 + 0x68));
  }
  else {
    iVar2 = (**(code **)(*piVar1 + 0x80))(piVar1);
    if (iVar2 != 0) {
      FUN_00416b20((int *)&stack0xffffff68);
      return;
    }
    (**(code **)(**(int **)(param_1 + 0x68) + 0x2c))(*(int **)(param_1 + 0x68),0);
  }
  (*pcRam00000088)();
  if (unaff_EDI != (int *)0x0) {
    (**(code **)(*unaff_EDI + 4))();
  }
  return;
}

// ===== 0x428af0  WindowContext::configureWindowed  (228 байт)  [high: Video_DirectDraw1Context.cpp:2885. Из оконной ветки 0x41a280; центрирование и AdjustWindowRect и SetWindowPos]
void __thiscall WindowContext::configureWindowed(void *this,HWND param_1,int *param_2,LPCWSTR param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  tagRECT local_10;
  
  *(HWND *)((int)this + 0x3c) = param_1;
  FUN_00422c40(param_1 != (HWND)0x0,"Invalid window handle");
  ShowWindow(param_1,0);
  cVar1 = FUN_0041b280();
  if (cVar1 == '\0') {
    SetWindowLongA(param_1,-0x10,-0x7f380000);
  }
  else {
    SetWindowLongW(param_1,-0x10,-0x7f380000);
  }
  iVar2 = GetSystemMetrics(1);
  iVar3 = GetSystemMetrics(0);
  iVar2 = (iVar2 - param_2[1]) / 2;
  iVar3 = (iVar3 - *param_2) / 2;
  SetRect(&local_10,iVar3,iVar2,*param_2 + iVar3,param_2[1] + iVar2);
  AdjustWindowRect(&local_10,0x80c80000,0);
  SetWindowPos(param_1,(HWND)0x0,local_10.left,local_10.top,local_10.right - local_10.left,
               local_10.bottom - local_10.top,4);
  WindowCompat::setWindowTitle(param_1,param_3);
  ShowWindow(param_1,5);
  SetForegroundWindow(param_1);
  return;
}

// ===== 0x428be0  WindowContext::configureFullscreen  (155 байт)  [high: Video_DirectDraw1Context.cpp:2918. Из полноэкранной ветки 0x41a280; стиль 0x80000000 и SetWindowPos на (0;0) HWND_TOPMOST]
void __thiscall WindowContext::configureFullscreen(void *this,HWND param_1,int *param_2,LPCWSTR param_3)

{
  char cVar1;
  
  *(HWND *)((int)this + 0x3c) = param_1;
  FUN_00422c40(param_1 != (HWND)0x0,"Invalid window handle");
  ShowWindow(param_1,0);
  cVar1 = FUN_0041b280();
  if (cVar1 == '\0') {
    SetWindowLongA(param_1,-0x10,-0x80000000);
  }
  else {
    SetWindowLongW(param_1,-0x10,-0x80000000);
  }
  cVar1 = FUN_0041b280();
  if (cVar1 == '\0') {
    SetWindowLongA(param_1,-0x14,8);
  }
  else {
    SetWindowLongW(param_1,-0x14,8);
  }
  SetWindowPos(param_1,(HWND)0xffffffff,0,0,*param_2,param_2[1],0);
  WindowCompat::setWindowTitle(param_1,param_3);
  ShowWindow(param_1,5);
  SetForegroundWindow(param_1);
  return;
}

// ===== 0x428c80  FUN_00428c80  (33 байт)
int __fastcall FUN_00428c80(int param_1)

{
  if (*(int *)(param_1 + 4) == 0) {
    return 0;
  }
  return (*(int *)(param_1 + 8) - *(int *)(param_1 + 4)) / 0x14;
}

// ===== 0x428cb0  FUN_00428cb0  (81 байт)
void __thiscall FUN_00428cb0(void *this,undefined4 *param_1)

{
  
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)();
  }
  if (*(int **)((int)this + 4) != (int *)0x0) {
    (**(code **)(**(int **)((int)this + 4) + 4))();
  }
  *(undefined4 **)((int)this + 4) = param_1;
  return;
}

// ===== 0x428d70  FUN_00428d70  (280 байт)
void __fastcall FUN_00428d70(int *param_1)

{
  undefined4 *puVar1;
  int *unaff_EBX;
  undefined4 uStackY_50;
  undefined1 **ppuStackY_4c;
  undefined4 uVar2;
  int *local_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  int iStack_18;
  int iStack_14;
  undefined1 *local_c;
  int *piStack_4;
  
  piStack_4 = (int *)0xffffffff;
  if ((param_1[0x12] != 0) && (0 < param_1[0xd])) {
    (**(code **)(*param_1 + 0x28))();
    iStack_14 = param_1[2];
    iStack_18 = param_1[1];
    uStack_20 = 0;
    uStack_1c = 0;
    ppuStackY_4c = (undefined1 **)0x428dd7;
    puVar1 = FUN_00419af0(&local_34,&uStack_20);
    uVar2 = *puVar1;
    puStack_30 = &stack0xffffffbc;
    (**(code **)(*param_1 + 0x24))();
    if (unaff_EBX != (int *)0x0) {
      (**(code **)(*unaff_EBX + 4))();
    }
    puVar1 = (undefined4 *)FUN_00423d20((int)param_1);
    uStack_2c = *puVar1;
    uStack_28 = puVar1[1];
    puStack_30 = (undefined1 *)(piStack_4[1] - param_1[0x14]);
    local_34 = (int *)(*piStack_4 - param_1[0x13]);
    ppuStackY_4c = (undefined1 **)0x428e38;
    (**(code **)(*param_1 + 0x38))();
    ppuStackY_4c = (undefined1 **)0x428e40;
    (**(code **)(*(int *)param_1[0x12] + 0xc))();
    ppuStackY_4c = &puStack_30;
    uStackY_50 = 0x428e4c;
    (**(code **)(*param_1 + 0x38))();
    uStackY_50 = uVar2;
    (**(code **)(*param_1 + 0x24))();
    piStack_4 = (int *)0xffffffff;
    if (local_34 != (int *)0x0) {
      (**(code **)(*local_34 + 4))();
    }
  }
  return;
}

// ===== 0x428e90  FUN_00428e90  (81 байт)
void __cdecl FUN_00428e90(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  for (; param_1 != param_2; param_1 = param_1 + 5) {
    *param_1 = *param_3;
    *(undefined1 *)(param_1 + 1) = *(undefined1 *)(param_3 + 1);
    if ((undefined4 *)param_3[2] != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)param_3[2])();
    }
    if ((int *)param_1[2] != (int *)0x0) {
      (**(code **)(*(int *)param_1[2] + 4))();
    }
    param_1[2] = param_3[2];
    param_1[3] = param_3[3];
    param_1[4] = param_3[4];
  }
  return;
}

// ===== 0x428ef0  FUN_00428ef0  (103 байт)
void __cdecl
FUN_00428ef0(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,undefined4 *param_4)

{
  if (param_2 == param_3) {
    *param_1 = param_4;
    return;
  }
  do {
    *param_4 = *param_2;
    *(undefined1 *)(param_4 + 1) = *(undefined1 *)(param_2 + 1);
    if ((undefined4 *)param_2[2] != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)param_2[2])();
    }
    if ((int *)param_4[2] != (int *)0x0) {
      (**(code **)(*(int *)param_4[2] + 4))();
    }
    param_4[2] = param_2[2];
    param_4[3] = param_2[3];
    param_4[4] = param_2[4];
    param_2 = param_2 + 5;
    param_4 = param_4 + 5;
  } while (param_2 != param_3);
  *param_1 = param_4;
  return;
}

// ===== 0x428f60  FUN_00428f60  (104 байт)
void __cdecl FUN_00428f60(undefined4 *param_1,int param_2,int param_3,undefined4 *param_4)

{
  int iVar1;
  undefined4 *puVar2;
  
  if (param_2 == param_3) {
    *param_1 = param_4;
    return;
  }
  do {
    iVar1 = param_3 + -0x14;
    puVar2 = param_4 + -5;
    *puVar2 = *(undefined4 *)(param_3 + -0x14);
    *(undefined1 *)(param_4 + -4) = *(undefined1 *)(param_3 + -0x10);
    if (*(undefined4 **)(param_3 + -0xc) != (undefined4 *)0x0) {
      (**(code **)**(undefined4 **)(param_3 + -0xc))();
    }
    if ((int *)param_4[-3] != (int *)0x0) {
      (**(code **)(*(int *)param_4[-3] + 4))();
    }
    param_4[-3] = *(undefined4 *)(param_3 + -0xc);
    param_4[-2] = *(undefined4 *)(param_3 + -8);
    param_4[-1] = *(undefined4 *)(param_3 + -4);
    param_3 = iVar1;
    param_4 = puVar2;
  } while (iVar1 != param_2);
  *param_1 = puVar2;
  return;
}

// ===== 0x4290e0  FUN_004290e0  (50 байт)
undefined4 * __cdecl FUN_004290e0(undefined4 *param_1,int param_2,int param_3,undefined4 *param_4)

{
  FUN_00428f60(param_1,param_2,param_3,param_4);
  return param_1;
}

// ===== 0x429120  FUN_00429120  (133 байт)
undefined4 * __cdecl FUN_00429120(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  undefined4 *puVar1;
  undefined4 *unaff_FS_OFFSET;
  undefined4 local_10;
  undefined1 *puStack_c;
  undefined1 local_8;
  undefined3 uStack_7;
  
  puStack_c = &LAB_0048a141;
  local_10 = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = &local_10;
  uStack_7 = 0;
  for (; param_1 != param_2; param_1 = param_1 + 5) {
    local_8 = 1;
    if (param_3 != (undefined4 *)0x0) {
      *param_3 = *param_1;
      *(undefined1 *)(param_3 + 1) = *(undefined1 *)(param_1 + 1);
      puVar1 = (undefined4 *)param_1[2];
      param_3[2] = puVar1;
      if (puVar1 != (undefined4 *)0x0) {
        (**(code **)*puVar1)();
      }
      param_3[3] = param_1[3];
      param_3[4] = param_1[4];
    }
    param_3 = param_3 + 5;
  }
  *unaff_FS_OFFSET = local_10;
  return param_3;
}

// ===== 0x429192  FUN_00429192  (43 байт)
void Catch_00429192(void)

{
  int iVar1;
  int unaff_EBP;
  int iVar2;
  
  iVar1 = *(int *)(unaff_EBP + 0x10);
  for (iVar2 = *(int *)(unaff_EBP + -0x14); iVar2 != iVar1; iVar2 = iVar2 + 0x14) {
    if (*(int **)(iVar2 + 8) != (int *)0x0) {
      (**(code **)(**(int **)(iVar2 + 8) + 4))();
    }
    *(undefined4 *)(iVar2 + 8) = 0;
  }
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x4291d0  FUN_004291d0  (135 байт)
void __cdecl FUN_004291d0(undefined4 *param_1,int param_2,undefined4 *param_3)

{
  undefined4 *puVar1;
  undefined4 *unaff_FS_OFFSET;
  undefined4 local_10;
  undefined1 *puStack_c;
  undefined1 local_8;
  undefined3 uStack_7;
  
  puStack_c = &LAB_0048a161;
  local_10 = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = &local_10;
  uStack_7 = 0;
  for (; param_2 != 0; param_2 = param_2 + -1) {
    local_8 = 1;
    if (param_1 != (undefined4 *)0x0) {
      *param_1 = *param_3;
      *(undefined1 *)(param_1 + 1) = *(undefined1 *)(param_3 + 1);
      puVar1 = (undefined4 *)param_3[2];
      param_1[2] = puVar1;
      if (puVar1 != (undefined4 *)0x0) {
        (**(code **)*puVar1)();
      }
      param_1[3] = param_3[3];
      param_1[4] = param_3[4];
    }
    param_1 = param_1 + 5;
  }
  *unaff_FS_OFFSET = local_10;
  return;
}

// ===== 0x429246  FUN_00429246  (41 байт)
void Catch_00429246(void)

{
  int iVar1;
  int unaff_EBP;
  int iVar2;
  
  iVar1 = *(int *)(unaff_EBP + 8);
  for (iVar2 = *(int *)(unaff_EBP + -0x14); iVar2 != iVar1; iVar2 = iVar2 + 0x14) {
    if (*(int **)(iVar2 + 8) != (int *)0x0) {
      (**(code **)(**(int **)(iVar2 + 8) + 4))();
    }
    *(undefined4 *)(iVar2 + 8) = 0;
  }
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x429280  FUN_00429280  (40 байт)
void FUN_00429280(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  FUN_00429120(param_1,param_2,param_3);
  return;
}

// ===== 0x4292b0  FUN_004292b0  (42 байт)
undefined4 * FUN_004292b0(undefined4 *param_1,int param_2,undefined4 *param_3)

{
  FUN_004291d0(param_1,param_2,param_3);
  return param_1 + param_2 * 5;
}

// ===== 0x4292e0  FUN_004292e0  (122 байт)
void FUN_004292e0(void)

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

// ===== 0x429360  FUN_00429360  (92 байт)
void __thiscall FUN_00429360(void *this,undefined4 *param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  
  puVar2 = param_2;
  FUN_00428ef0(&param_2,param_2 + 5,*(undefined4 **)((int)this + 8),param_2);
  iVar1 = *(int *)((int)this + 8);
  for (iVar3 = iVar1 + -0x14; iVar3 != iVar1; iVar3 = iVar3 + 0x14) {
    FUN_004359c0(iVar3);
  }
  *(int *)((int)this + 8) = *(int *)((int)this + 8) + -0x14;
  *param_1 = puVar2;
  return;
}

// ===== 0x4293c0  FUN_004293c0  (800 байт)
void __thiscall FUN_004293c0(void *this,undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  undefined4 *puVar8;
  undefined4 local_30;
  undefined1 local_2c;
  int *local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined1 *local_1c;
  void *local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puVar8 = param_3;
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048a198;
  local_10 = ExceptionList;
  local_14 = &stack0xffffffc4;
  local_30 = *param_3;
  local_2c = *(undefined1 *)(param_3 + 1);
  local_28 = (int *)param_3[2];
  local_18 = this;
  puVar3 = &stack0xffffffc4;
  if (local_28 != (int *)0x0) {
    (**(code **)*local_28)();
    puVar3 = local_14;
  }
  local_14 = puVar3;
  puVar2 = param_2;
  puVar1 = param_1;
  local_24 = puVar8[3];
  local_20 = puVar8[4];
  iVar7 = *(int *)((int)this + 4);
  local_8 = 0;
  if (iVar7 == 0) {
    uVar5 = 0;
  }
  else {
    uVar5 = (*(int *)((int)this + 0xc) - iVar7) / 0x14;
  }
  if (param_2 != (undefined4 *)0x0) {
    if (iVar7 == 0) {
      iVar6 = 0;
    }
    else {
      iVar6 = (*(int *)((int)this + 8) - iVar7) / 0x14;
    }
    if ((undefined4 *)(0xcccccccU - iVar6) < param_2) {
      FUN_004292e0();
    }
    else {
      if (iVar7 == 0) {
        iVar6 = 0;
      }
      else {
        iVar6 = (*(int *)((int)this + 8) - iVar7) / 0x14;
      }
      if (uVar5 < (uint)(iVar6 + (int)param_2)) {
        if (0xccccccc - (uVar5 >> 1) < uVar5) {
          uVar5 = 0;
        }
        else {
          uVar5 = uVar5 + (uVar5 >> 1);
        }
        if (iVar7 == 0) {
          iVar7 = 0;
        }
        else {
          iVar7 = (*(int *)((int)this + 8) - iVar7) / 0x14;
        }
        if (uVar5 < (uint)(iVar7 + (int)param_2)) {
          iVar7 = FUN_00428c80((int)this);
          uVar5 = iVar7 + (int)puVar2;
        }
        param_2 = operator_new(uVar5 * 0x14);
        local_8 = CONCAT31(local_8._1_3_,1);
        param_3 = param_2;
        param_2 = FUN_00429120(*(undefined4 **)((int)this + 4),param_1,param_2);
        FUN_004291d0(param_2,(int)puVar2,&local_30);
        param_2 = param_2 + (int)puVar2 * 5;
        FUN_00429120(param_1,*(undefined4 **)((int)this + 8),param_2);
        iVar7 = *(int *)((int)this + 4);
        iVar6 = 0;
        local_8 = 0;
        if (iVar7 != 0) {
          iVar6 = (*(int *)((int)this + 8) - iVar7) / 0x14;
        }
        if (iVar7 != 0) {
          FUN_0041ab30(iVar7,*(int *)((int)this + 8));
          _free(*(void **)((int)this + 4));
        }
        *(undefined4 **)((int)this + 0xc) = param_3 + uVar5 * 5;
        *(undefined4 **)((int)this + 8) = param_3 + ((int)puVar2 + iVar6) * 5;
        *(undefined4 **)((int)this + 4) = param_3;
      }
      else {
        param_3 = *(undefined4 **)((int)this + 8);
        if ((undefined4 *)(((int)param_3 - (int)param_1) / 0x14) < param_2) {
          local_1c = &stack0xffffffb8;
          puVar8 = param_3;
          param_3 = (undefined4 *)((int)param_2 * 0x14);
          FUN_00429280(param_1,puVar8,(undefined4 *)((int)param_2 * 0x14 + (int)param_1));
          local_8 = CONCAT31(local_8._1_3_,3);
          FUN_004292b0(*(undefined4 **)((int)this + 8),
                       (int)puVar2 - ((int)*(undefined4 **)((int)this + 8) - (int)puVar1) / 0x14,
                       &local_30);
          iVar7 = *(int *)((int)this + 8) + (int)param_3;
          *(int *)((int)this + 8) = iVar7;
          puVar8 = (undefined4 *)(iVar7 - (int)param_3);
          local_8 = 0;
        }
        else {
          param_1 = param_3 + (int)param_2 * -5;
          uVar4 = FUN_00429280(param_1,param_3,param_3);
          puVar8 = param_1;
          *(undefined4 *)((int)this + 8) = uVar4;
          param_2 = (undefined4 *)&stack0xffffffbc;
          param_1 = (undefined4 *)&stack0xffffffb8;
          FUN_004290e0(&param_1,(int)puVar1,(int)puVar8,param_3);
          puVar8 = puVar1 + (int)puVar2 * 5;
        }
        param_1 = (undefined4 *)&stack0xffffffb8;
        FUN_00428e90(puVar1,puVar8,&local_30);
      }
    }
  }
  local_8 = 0xffffffff;
  if (local_28 != (int *)0x0) {
    (**(code **)(*local_28 + 4))();
  }
  return;
}

// ===== 0x4295b4  FUN_004295b4  (34 байт)
void Catch_004295b4(void)

{
  void *_Memory;
  int unaff_EBP;
  
  _Memory = *(void **)(unaff_EBP + 0x10);
  FUN_0041ab30((int)_Memory,*(int *)(unaff_EBP + 0xc));
  _free(_Memory);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x42966e  FUN_0042966e  (38 байт)
void Catch_0042966e(void)

{
  int iVar1;
  int unaff_EBP;
  
  iVar1 = *(int *)(unaff_EBP + 0xc) * 0x14;
  FUN_0041ab30(iVar1 + *(int *)(unaff_EBP + 8),*(int *)(*(int *)(unaff_EBP + -0x14) + 8) + iVar1);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

// ===== 0x429770  FUN_00429770  (111 байт)
void __thiscall FUN_00429770(void *this,int *param_1,undefined4 *param_2,undefined4 *param_3)

{
  int iVar1;
  
  iVar1 = *(int *)((int)this + 4);
  if (iVar1 != 0) {
    if ((*(int *)((int)this + 8) - iVar1) / 0x14 != 0) {
      iVar1 = ((int)param_2 - iVar1) / 0x14;
      goto LAB_004297b7;
    }
  }
  iVar1 = 0;
LAB_004297b7:
  FUN_004293c0(this,param_2,(undefined4 *)0x1,param_3);
  *param_1 = *(int *)((int)this + 4) + iVar1 * 0x14;
  return;
}

// ===== 0x4297e0  WindowContext::construct  (122 байт)  [medium: Video_DirectDraw1Context.cpp:3477. Из 0x41ae70 до полей DirectDraw; 0x426ad0 и vtable 0x4df970; обнуляет +3c для HWND и вектор +54]
undefined4 * __fastcall WindowContext::construct(undefined4 *param_1)

{
  
  Context::construct(param_1);
  *param_1 = &PTR_LAB_004df970;
  param_1[0xf] = 0;
  param_1[0x12] = 0;
  param_1[0x16] = 0;
  param_1[0x17] = 0;
  param_1[0x18] = 0;
  param_1[0x13] = 0;
  param_1[0x14] = 0;
  param_1[0x10] = 0xffffffff;
  if ((int *)param_1[0x12] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0x12] + 4))();
  }
  param_1[0x12] = 0;
  *(undefined1 *)(param_1 + 0x11) = 1;
  return param_1;
}

// ===== 0x429860  FUN_00429860  (30 байт)
undefined4 * __thiscall FUN_00429860(void *this,byte param_1)

{
  WindowContext::destroy(this);
  if ((param_1 & 1) != 0) {
    _free(this);
  }
  return this;
}

// ===== 0x429880  FUN_00429880  (138 байт)
void __thiscall FUN_00429880(void *this,undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  iVar1 = *(int *)((int)this + 4);
  if ((iVar1 != 0) &&
     ((uint)((*(int *)((int)this + 8) - iVar1) / 0x14) <
      (uint)((*(int *)((int)this + 0xc) - iVar1) / 0x14))) {
    puVar2 = *(undefined4 **)((int)this + 8);
    FUN_004291d0(puVar2,1,param_1);
    *(undefined4 **)((int)this + 8) = puVar2 + 5;
    return;
  }
  FUN_00429770(this,(int *)&param_1,*(undefined4 **)((int)this + 8),param_1);
  return;
}

// ===== 0x429910  FUN_00429910  (66 байт)
void __thiscall FUN_00429910(void *this,int *param_1)

{
  int *piVar1;
  
  piVar1 = *(int **)((int)this + 0x58);
  if (piVar1 != *(int **)((int)this + 0x5c)) {
    do {
      if (*piVar1 == *param_1) {
        param_1 = (int *)0x0;
                    /* WARNING: Subroutine does not return */
        __CxxThrowException_8(&param_1,&DAT_4f8030);
      }
      piVar1 = piVar1 + 5;
    } while (piVar1 != *(int **)((int)this + 0x5c));
  }
  FUN_00429880((void *)((int)this + 0x54),param_1);
  return;
}

// ===== 0x429a90  FUN_00429a90  (26 байт)
undefined4 * __fastcall FUN_00429a90(undefined4 *param_1)

{
  LPCRITICAL_SECTION lpCriticalSection;
  
  lpCriticalSection = operator_new(0x18);
  *param_1 = lpCriticalSection;
  InitializeCriticalSection(lpCriticalSection);
  return param_1;
}

// ===== 0x429ab0  FUN_00429ab0  (25 байт)
void __fastcall FUN_00429ab0(undefined4 *param_1)

{
  DeleteCriticalSection((LPCRITICAL_SECTION)*param_1);
  _free((void *)*param_1);
  return;
}

// ===== 0x429af0  FUN_00429af0  (123 байт)
void __cdecl FUN_00429af0(int *param_1,int param_2,int *param_3)

{
  int iVar1;
  
  if (param_3 != (int *)0x0) {
    *param_3 = param_1[0xf];
  }
  if ((*param_1 == 4) || (*param_1 == 5)) {
    (**(code **)(param_2 + 0x24))(*(undefined4 *)(param_2 + 0x28),param_1[3]);
  }
  if (*param_1 == 6) {
    FUN_004345b0(param_1[1],param_2);
  }
  param_1[0xd] = param_1[10];
  param_1[0xc] = param_1[10];
  *param_1 = 0;
  param_1[7] = 0;
  param_1[8] = 0;
  if ((code *)param_1[0xe] != (code *)0x0) {
    iVar1 = (*(code *)param_1[0xe])(0,0,0);
    param_1[0xf] = iVar1;
    *(int *)(param_2 + 0x30) = iVar1;
  }
  return;
}

// ===== 0x429b70  FUN_00429b70  (155 байт)
int * __cdecl FUN_00429b70(int param_1,int param_2,int param_3)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)(**(code **)(param_1 + 0x20))(*(undefined4 *)(param_1 + 0x28),1,0x40);
  if (piVar1 != (int *)0x0) {
    iVar2 = (**(code **)(param_1 + 0x20))(*(undefined4 *)(param_1 + 0x28),8,0x5a0);
    piVar1[9] = iVar2;
    if (iVar2 != 0) {
      iVar2 = (**(code **)(param_1 + 0x20))(*(undefined4 *)(param_1 + 0x28),1,param_3);
      piVar1[10] = iVar2;
      if (iVar2 == 0) {
        (**(code **)(param_1 + 0x24))(*(undefined4 *)(param_1 + 0x28),piVar1[9]);
        (**(code **)(param_1 + 0x24))(*(undefined4 *)(param_1 + 0x28),piVar1);
        return (int *)0x0;
      }
      piVar1[0xb] = iVar2 + param_3;
      piVar1[0xe] = param_2;
      *piVar1 = 0;
      FUN_00429af0(piVar1,param_1,(int *)0x0);
      return piVar1;
    }
    (**(code **)(param_1 + 0x24))(*(undefined4 *)(param_1 + 0x28),piVar1);
  }
  return (int *)0x0;
}

// ===== 0x429c10  FUN_00429c10  (2834 байт)
void __cdecl FUN_00429c10(uint *param_1,int *param_2,int param_3)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  byte bVar5;
  byte *pbVar6;
  byte *pbVar7;
  uint uVar8;
  byte *pbVar9;
  byte *pbVar10;
  byte *local_34;
  byte *local_30;
  byte *local_2c;
  byte *local_28;
  byte *local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  byte *local_10;
  uint local_c;
  uint local_8;
  uint local_4;
  
  puVar1 = param_1;
  pbVar6 = (byte *)param_1[7];
  local_34 = (byte *)param_2[1];
  local_30 = (byte *)param_1[0xd];
  if (local_30 < (byte *)param_1[0xc]) {
    local_2c = (byte *)param_1[0xc] + (-1 - (int)local_30);
  }
  else {
    local_2c = (byte *)(param_1[0xb] - (int)local_30);
  }
  uVar8 = *param_1;
  param_1 = (uint *)param_1[8];
  pbVar10 = (byte *)*param_2;
  do {
    local_28 = pbVar10;
    if (9 < uVar8) {
      param_3 = -2;
LAB_00429c5b:
      puVar1[8] = (uint)param_1;
      puVar1[7] = (uint)pbVar6;
      param_2[1] = (int)local_34;
      iVar2 = (int)pbVar10 - *param_2;
LAB_00429c72:
      pbVar6 = (byte *)(param_2[2] + iVar2);
LAB_00429c77:
      param_2[2] = (int)pbVar6;
      *param_2 = (int)pbVar10;
      puVar1[0xd] = (uint)local_30;
      FUN_00434d30((int)puVar1,(int)param_2,param_3);
      return;
    }
    switch((&switchD_00429c9d::switchdataD_0042a734)[uVar8]) {
    case (undefined *)0x429ca4:
      for (; local_28 = pbVar10, pbVar6 < (byte *)0x3; pbVar6 = pbVar6 + 8) {
        if (local_34 == (byte *)0x0) {
          puVar1[8] = (uint)param_1;
          puVar1[7] = (uint)pbVar6;
          param_2[2] = (int)(pbVar10 + (param_2[2] - *param_2));
          param_2[1] = 0;
          *param_2 = (int)pbVar10;
          puVar1[0xd] = (uint)local_30;
          FUN_00434d30((int)puVar1,(int)param_2,param_3);
          return;
        }
        local_34 = local_34 + -1;
        param_3 = 0;
        param_1 = (uint *)((uint)param_1 | (uint)*pbVar10 << ((byte)pbVar6 & 0x1f));
        pbVar10 = pbVar10 + 1;
      }
      puVar1[6] = (uint)param_1 & 1;
      switch(((uint)param_1 & 7) >> 1) {
      case 0:
        uVar8 = (uint)(pbVar6 + -3) & 7;
        param_1 = (uint *)(((uint)param_1 >> 3) >> (sbyte)uVar8);
        pbVar6 = pbVar6 + -3 + -uVar8;
        *puVar1 = 1;
        break;
      case 1:
        FUN_00434d00(&local_14,&local_18,&local_1c,&local_20);
        uVar8 = FUN_00433e50((char)local_14,(char)local_18,local_1c,local_20,(int)param_2);
        puVar1[1] = uVar8;
        if (uVar8 == 0) goto LAB_0042a62c;
        param_1 = (uint *)((uint)param_1 >> 3);
        pbVar6 = pbVar6 + -3;
        *puVar1 = 6;
        break;
      case 2:
        param_1 = (uint *)((uint)param_1 >> 3);
        pbVar6 = pbVar6 + -3;
        *puVar1 = 3;
        break;
      case 3:
        *puVar1 = 9;
        param_2[6] = (int)"invalid block type";
        puVar1[8] = (uint)param_1 >> 3;
        pbVar6 = pbVar6 + -3;
LAB_0042a48b:
        puVar1[7] = (uint)pbVar6;
        param_2[1] = (int)local_34;
        param_2[2] = (int)(pbVar10 + (param_2[2] - *param_2));
        *param_2 = (int)pbVar10;
        puVar1[0xd] = (uint)local_30;
        FUN_00434d30((int)puVar1,(int)param_2,-3);
        return;
      }
      break;
    case (undefined *)0x429d8c:
      for (; local_28 = pbVar10, pbVar6 < (byte *)0x20; pbVar6 = pbVar6 + 8) {
        if (local_34 == (byte *)0x0) goto LAB_0042a53f;
        local_34 = local_34 + -1;
        param_3 = 0;
        param_1 = (uint *)((uint)param_1 | (uint)*pbVar10 << ((byte)pbVar6 & 0x1f));
        pbVar10 = pbVar10 + 1;
      }
      uVar8 = (uint)param_1 & 0xffff;
      if (~(uint)param_1 >> 0x10 != uVar8) {
        *puVar1 = 9;
        param_2[6] = (int)"invalid stored block lengths";
        param_3 = -3;
        goto LAB_00429c5b;
      }
      pbVar6 = (byte *)0x0;
      puVar1[1] = uVar8;
      param_1 = (uint *)0x0;
      if (uVar8 == 0) goto LAB_00429f1c;
      *puVar1 = 2;
      break;
    case (undefined *)0x429dfa:
      if (local_34 == (byte *)0x0) {
LAB_0042a51e:
        puVar1[8] = (uint)param_1;
        puVar1[7] = (uint)pbVar6;
        iVar2 = (int)pbVar10 - *param_2;
        param_2[1] = 0;
        goto LAB_00429c72;
      }
      if (local_2c == (byte *)0x0) {
        if (local_30 == (byte *)puVar1[0xb]) {
          local_2c = (byte *)puVar1[0xc];
          pbVar7 = (byte *)puVar1[10];
          if (pbVar7 != local_2c) {
            if (pbVar7 < local_2c) {
              local_2c = local_2c + (-1 - (int)pbVar7);
            }
            else {
              local_2c = (byte *)puVar1[0xb] + -(int)pbVar7;
            }
            local_30 = pbVar7;
            if (local_2c != (byte *)0x0) goto LAB_00429eb3;
          }
        }
        puVar1[0xd] = (uint)local_30;
        iVar2 = FUN_00434d30((int)puVar1,(int)param_2,param_3);
        local_24 = (byte *)puVar1[0xc];
        local_30 = (byte *)puVar1[0xd];
        if (local_30 < local_24) {
          local_2c = local_24 + (-1 - (int)local_30);
        }
        else {
          local_2c = (byte *)(puVar1[0xb] - (int)local_30);
        }
        local_10 = (byte *)puVar1[0xb];
        if (local_30 == local_10) {
          pbVar7 = (byte *)puVar1[10];
          if (pbVar7 != local_24) {
            local_30 = pbVar7;
            if (pbVar7 < local_24) {
              local_2c = local_24 + (-1 - (int)pbVar7);
            }
            else {
              local_2c = local_10 + -(int)pbVar7;
            }
          }
        }
        if (local_2c == (byte *)0x0) {
          puVar1[8] = (uint)param_1;
          puVar1[7] = (uint)pbVar6;
          param_2[1] = (int)local_34;
          param_2[2] = (int)(pbVar10 + (param_2[2] - *param_2));
          *param_2 = (int)pbVar10;
          puVar1[0xd] = (uint)local_30;
          FUN_00434d30((int)puVar1,(int)param_2,iVar2);
          return;
        }
      }
LAB_00429eb3:
      param_3 = 0;
      pbVar10 = (byte *)puVar1[1];
      if (local_34 < (byte *)puVar1[1]) {
        pbVar10 = local_34;
      }
      if (local_2c < pbVar10) {
        pbVar10 = local_2c;
      }
      pbVar7 = local_28;
      pbVar9 = local_30;
      for (uVar8 = (uint)pbVar10 >> 2; uVar8 != 0; uVar8 = uVar8 - 1) {
        *(undefined4 *)pbVar9 = *(undefined4 *)pbVar7;
        pbVar7 = pbVar7 + 4;
        pbVar9 = pbVar9 + 4;
      }
      for (uVar8 = (uint)pbVar10 & 3; uVar8 != 0; uVar8 = uVar8 - 1) {
        *pbVar9 = *pbVar7;
        pbVar7 = pbVar7 + 1;
        pbVar9 = pbVar9 + 1;
      }
      local_28 = local_28 + (int)pbVar10;
      uVar8 = puVar1[1];
      local_34 = local_34 + -(int)pbVar10;
      local_30 = local_30 + (int)pbVar10;
      local_2c = local_2c + -(int)pbVar10;
      puVar1[1] = uVar8 - (int)pbVar10;
      if (uVar8 - (int)pbVar10 == 0) {
LAB_00429f1c:
        *puVar1 = -(uint)(puVar1[6] != 0) & 7;
      }
      break;
    case (undefined *)0x429f2d:
      for (; pbVar6 < (byte *)0xe; pbVar6 = pbVar6 + 8) {
        if (local_34 == (byte *)0x0) goto LAB_0042a53f;
        local_34 = local_34 + -1;
        param_3 = 0;
        param_1 = (uint *)((uint)param_1 | (uint)*pbVar10 << ((byte)pbVar6 & 0x1f));
        pbVar10 = pbVar10 + 1;
      }
      puVar1[1] = (uint)param_1 & 0x3fff;
      if ((0x1d < ((uint)param_1 & 0x1f)) ||
         (uVar8 = ((uint)param_1 & 0x3fff) >> 5 & 0x1f, 0x1d < uVar8)) {
        *puVar1 = 9;
        param_2[6] = (int)"too many length or distance symbols";
        puVar1[8] = (uint)param_1;
        goto LAB_0042a48b;
      }
      uVar8 = (*(code *)param_2[8])(param_2[10],uVar8 + 0x102 + ((uint)param_1 & 0x1f),4);
      puVar1[3] = uVar8;
      if (uVar8 != 0) {
        param_1 = (uint *)((uint)param_1 >> 0xe);
        pbVar6 = pbVar6 + -0xe;
        puVar1[2] = 0;
        *puVar1 = 4;
        goto switchD_00429c9d_caseD_429fc4;
      }
      param_3 = -4;
      goto LAB_00429c5b;
    case (undefined *)0x429fc4:
switchD_00429c9d_caseD_429fc4:
      if (puVar1[2] < (puVar1[1] >> 10) + 4) {
        do {
          for (; pbVar6 < (byte *)0x3; pbVar6 = pbVar6 + 8) {
            if (local_34 == (byte *)0x0) goto LAB_0042a53f;
            local_34 = local_34 + -1;
            param_3 = 0;
            param_1 = (uint *)((uint)param_1 | (uint)*pbVar10 << ((byte)pbVar6 & 0x1f));
            pbVar10 = pbVar10 + 1;
          }
          *(uint *)(puVar1[3] + *(int *)(&DAT_4df9e8 + puVar1[2] * 4) * 4) = (uint)param_1 & 7;
          puVar1[2] = puVar1[2] + 1;
          param_1 = (uint *)((uint)param_1 >> 3);
          pbVar6 = pbVar6 + -3;
        } while (puVar1[2] < (puVar1[1] >> 10) + 4);
      }
      uVar8 = puVar1[2];
      while (uVar8 < 0x13) {
        *(undefined4 *)(puVar1[3] + *(int *)(&DAT_4df9e8 + puVar1[2] * 4) * 4) = 0;
        uVar8 = puVar1[2] + 1;
        puVar1[2] = uVar8;
      }
      puVar1[4] = 7;
      local_2c = (byte *)FUN_00434ac0((void *)puVar1[3],(int *)(puVar1 + 4),puVar1 + 5,puVar1[9],
                                      (int)param_2);
      if (local_2c != (byte *)0x0) {
        if (local_2c == (byte *)0xfffffffd) {
          (*(code *)param_2[9])(param_2[10],puVar1[3]);
          puVar1[8] = (uint)param_1;
          *puVar1 = 9;
          puVar1[7] = (uint)pbVar6;
          param_2[1] = (int)local_34;
          param_2[2] = (int)(pbVar10 + (param_2[2] - *param_2));
          *param_2 = (int)pbVar10;
          puVar1[0xd] = (uint)local_30;
          FUN_00434d30((int)puVar1,(int)param_2,-3);
          return;
        }
LAB_0042a5ed:
        puVar1[8] = (uint)param_1;
        puVar1[7] = (uint)pbVar6;
        param_2[1] = (int)local_34;
        param_2[2] = (int)(pbVar10 + (param_2[2] - *param_2));
        *param_2 = (int)pbVar10;
        puVar1[0xd] = (uint)local_30;
        FUN_00434d30((int)puVar1,(int)param_2,(int)local_2c);
        return;
      }
      puVar1[2] = 0;
      *puVar1 = 5;
switchD_00429c9d_caseD_42a0b9:
      if (puVar1[2] < (puVar1[1] >> 5 & 0x1f) + 0x102 + (puVar1[1] & 0x1f)) {
        do {
          pbVar7 = (byte *)puVar1[4];
          if (pbVar6 < pbVar7) {
            do {
              if (local_34 == (byte *)0x0) goto LAB_0042a51e;
              local_34 = local_34 + -1;
              bVar5 = (byte)pbVar6;
              pbVar7 = (byte *)puVar1[4];
              pbVar6 = pbVar6 + 8;
              param_3 = 0;
              param_1 = (uint *)((uint)param_1 | (uint)*pbVar10 << (bVar5 & 0x1f));
              pbVar10 = pbVar10 + 1;
            } while (pbVar6 < pbVar7);
          }
          iVar2 = puVar1[5] + (*(uint *)(&DAT_512d50 + (int)pbVar7 * 4) & (uint)param_1) * 8;
          bVar5 = *(byte *)(iVar2 + 1);
          uVar8 = (uint)bVar5;
          local_c = *(uint *)(iVar2 + 4);
          if (local_c < 0x10) {
            param_1 = (uint *)((uint)param_1 >> (bVar5 & 0x1f));
            pbVar6 = pbVar6 + -uVar8;
            *(uint *)(puVar1[3] + puVar1[2] * 4) = local_c;
            puVar1[2] = puVar1[2] + 1;
          }
          else {
            if (local_c == 0x12) {
              local_24 = (byte *)0x7;
            }
            else {
              local_24 = (byte *)(local_c - 0xe);
            }
            local_28 = (byte *)((uint)(local_c == 0x12) * 8 + 3);
            local_10 = local_24 + uVar8;
            for (; pbVar6 < local_10; pbVar6 = pbVar6 + 8) {
              if (local_34 == (byte *)0x0) goto LAB_0042a53f;
              local_34 = local_34 + -1;
              param_3 = 0;
              param_1 = (uint *)((uint)param_1 | (uint)*pbVar10 << ((byte)pbVar6 & 0x1f));
              pbVar10 = pbVar10 + 1;
            }
            uVar3 = (uint)param_1 >> (bVar5 & 0x1f);
            local_28 = local_28 + (*(uint *)(&DAT_512d50 + (int)local_24 * 4) & uVar3);
            param_1 = (uint *)(uVar3 >> ((byte)local_24 & 0x1f));
            pbVar6 = pbVar6 + -(int)(local_24 + uVar8);
            uVar8 = puVar1[2];
            if ((byte *)((puVar1[1] >> 5 & 0x1f) + 0x102 + (puVar1[1] & 0x1f)) < local_28 + uVar8) {
LAB_0042a57e:
              (*(code *)param_2[9])(param_2[10],puVar1[3]);
              *puVar1 = 9;
              param_2[6] = (int)"invalid bit length repeat";
              puVar1[8] = (uint)param_1;
              puVar1[7] = (uint)pbVar6;
              param_2[1] = (int)local_34;
              param_2[2] = (int)(pbVar10 + (param_2[2] - *param_2));
              *param_2 = (int)pbVar10;
              puVar1[0xd] = (uint)local_30;
              FUN_00434d30((int)puVar1,(int)param_2,-3);
              return;
            }
            if (local_c == 0x10) {
              if (uVar8 == 0) goto LAB_0042a57e;
              uVar4 = *(undefined4 *)((puVar1[3] - 4) + uVar8 * 4);
            }
            else {
              uVar4 = 0;
            }
            do {
              *(undefined4 *)(puVar1[3] + uVar8 * 4) = uVar4;
              uVar8 = uVar8 + 1;
              local_28 = local_28 + -1;
            } while (local_28 != (byte *)0x0);
            puVar1[2] = uVar8;
            local_28 = (byte *)0x0;
          }
        } while (puVar1[2] < (puVar1[1] >> 5 & 0x1f) + 0x102 + (puVar1[1] & 0x1f));
      }
      puVar1[5] = 0;
      local_28 = (byte *)0x9;
      local_24 = (byte *)0x6;
      local_2c = (byte *)FUN_00434b70((puVar1[1] & 0x1f) + 0x101,(puVar1[1] >> 5 & 0x1f) + 1,
                                      (void *)puVar1[3],(int *)&local_28,(int *)&local_24,&local_4,
                                      &local_8,puVar1[9],(int)param_2);
      if (local_2c != (byte *)0x0) {
        if (local_2c == (byte *)0xfffffffd) {
          (*(code *)param_2[9])(param_2[10],puVar1[3]);
          *puVar1 = 9;
        }
        goto LAB_0042a5ed;
      }
      uVar8 = FUN_00433e50((char)local_28,(char)local_24,local_4,local_8,(int)param_2);
      if (uVar8 == 0) {
LAB_0042a62c:
        puVar1[8] = (uint)param_1;
        puVar1[7] = (uint)pbVar6;
        param_2[1] = (int)local_34;
        param_2[2] = (int)(pbVar10 + (param_2[2] - *param_2));
        *param_2 = (int)pbVar10;
        puVar1[0xd] = (uint)local_30;
        FUN_00434d30((int)puVar1,(int)param_2,-4);
        return;
      }
      puVar1[1] = uVar8;
      (*(code *)param_2[9])(param_2[10],puVar1[3]);
      *puVar1 = 6;
switchD_00429c9d_caseD_42a311:
      puVar1[8] = (uint)param_1;
      puVar1[7] = (uint)pbVar6;
      param_2[1] = (int)local_34;
      param_2[2] = (int)(pbVar10 + (param_2[2] - *param_2));
      *param_2 = (int)pbVar10;
      puVar1[0xd] = (uint)local_30;
      param_3 = FUN_00433e90((uint)puVar1,param_2,param_3);
      if (param_3 != 1) goto LAB_0042a56b;
      param_3 = 0;
      FUN_004345b0(puVar1[1],(int)param_2);
      param_1 = (uint *)puVar1[8];
      local_30 = (byte *)puVar1[0xd];
      local_28 = (byte *)*param_2;
      local_34 = (byte *)param_2[1];
      pbVar6 = (byte *)puVar1[7];
      if (local_30 < (byte *)puVar1[0xc]) {
        local_2c = (byte *)puVar1[0xc] + (-1 - (int)local_30);
      }
      else {
        local_2c = (byte *)(puVar1[0xb] - (int)local_30);
      }
      if (puVar1[6] != 0) {
        *puVar1 = 7;
switchD_00429c9d_caseD_42a66e:
        pbVar10 = local_28;
        puVar1[0xd] = (uint)local_30;
        param_3 = FUN_00434d30((int)puVar1,(int)param_2,param_3);
        local_30 = (byte *)puVar1[0xd];
        if ((byte *)puVar1[0xc] == local_30) {
          *puVar1 = 8;
switchD_00429c9d_caseD_42a6ba:
          puVar1[8] = (uint)param_1;
          puVar1[7] = (uint)pbVar6;
          param_2[1] = (int)local_34;
          param_2[2] = (int)(pbVar10 + (param_2[2] - *param_2));
          *param_2 = (int)pbVar10;
          puVar1[0xd] = (uint)local_30;
          FUN_00434d30((int)puVar1,(int)param_2,1);
          return;
        }
        puVar1[8] = (uint)param_1;
        puVar1[7] = (uint)pbVar6;
        param_2[1] = (int)local_34;
        pbVar6 = pbVar10 + (param_2[2] - *param_2);
        goto LAB_00429c77;
      }
      *puVar1 = 0;
      break;
    case (undefined *)0x42a0b9:
      goto switchD_00429c9d_caseD_42a0b9;
    case (undefined *)0x42a311:
      goto switchD_00429c9d_caseD_42a311;
    case (undefined *)0x42a66e:
      goto switchD_00429c9d_caseD_42a66e;
    case (undefined *)0x42a6ba:
      goto switchD_00429c9d_caseD_42a6ba;
    case (undefined *)0x42a6f6:
      puVar1[8] = (uint)param_1;
      puVar1[7] = (uint)pbVar6;
      param_2[1] = (int)local_34;
      param_2[2] = (int)(pbVar10 + (param_2[2] - *param_2));
      *param_2 = (int)pbVar10;
      puVar1[0xd] = (uint)local_30;
      FUN_00434d30((int)puVar1,(int)param_2,-3);
      return;
    }
    uVar8 = *puVar1;
    pbVar10 = local_28;
  } while( true );
LAB_0042a53f:
  puVar1[8] = (uint)param_1;
  puVar1[7] = (uint)pbVar6;
  param_2[2] = (int)(pbVar10 + (param_2[2] - *param_2));
  param_2[1] = 0;
  *param_2 = (int)pbVar10;
  puVar1[0xd] = (uint)local_30;
LAB_0042a56b:
  FUN_00434d30((int)puVar1,(int)param_2,param_3);
  return;
}

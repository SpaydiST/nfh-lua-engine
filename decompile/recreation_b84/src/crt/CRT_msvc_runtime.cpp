// Runtime MSVC (start-up, malloc, printf, float)
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x481280–0x48888e, функций: 209.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x481280  FUN_00481280  (31 байт)
void FUN_00481280(void)

{
  undefined1 auStack_c [12];
  
  return;
}

// ===== 0x48129f  FUN_0048129f  (412 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    _realloc
   
   Library: Visual Studio 2003 Release */

void * __cdecl _realloc(void *_Memory,size_t _NewSize)

{
  void *pvVar1;
  int iVar2;
  uint *puVar3;
  LPVOID pvVar4;
  uint *local_24;
  int *local_20;
  
  if (_Memory == (void *)0x0) {
    pvVar1 = _malloc(_NewSize);
  }
  else {
    if (_NewSize == 0) {
      _free(_Memory);
    }
    else if (DAT_51e884 == 3) {
      do {
        local_20 = (int *)0x0;
        if (_NewSize < (uint *)0xffffffe1) {
          __lock(4);
          local_24 = (uint *)___sbh_find_block((int)_Memory);
          if (local_24 != (uint *)0x0) {
            if (_NewSize <= DAT_51e870) {
              iVar2 = ___sbh_resize_block(local_24,(int)_Memory,_NewSize);
              if (iVar2 == 0) {
                local_20 = ___sbh_alloc_block((uint *)_NewSize);
                if (local_20 != (int *)0x0) {
                  puVar3 = (uint *)(*(int *)((int)_Memory + -4) - 1);
                  if (_NewSize <= puVar3) {
                    puVar3 = (uint *)_NewSize;
                  }
                  _memcpy(local_20,_Memory,(size_t)puVar3);
                  local_24 = (uint *)___sbh_find_block((int)_Memory);
                  ___sbh_free_block(local_24,(int)_Memory);
                }
              }
              else {
                local_20 = _Memory;
              }
            }
            if (local_20 == (int *)0x0) {
              if ((uint *)_NewSize == (uint *)0x0) {
                _NewSize = 1;
              }
              _NewSize = _NewSize + 0xf & 0xfffffff0;
              local_20 = HeapAlloc(DAT_51e880,0,_NewSize);
              if (local_20 != (int *)0x0) {
                puVar3 = (uint *)(*(int *)((int)_Memory + -4) - 1);
                if (_NewSize <= puVar3) {
                  puVar3 = (uint *)_NewSize;
                }
                _memcpy(local_20,_Memory,(size_t)puVar3);
                ___sbh_free_block(local_24,(int)_Memory);
              }
            }
          }
          FUN_00481407();
          if (local_24 == (uint *)0x0) {
            if ((uint *)_NewSize == (uint *)0x0) {
              _NewSize = 1;
            }
            _NewSize = _NewSize + 0xf & 0xfffffff0;
            local_20 = HeapReAlloc(DAT_51e880,0,_Memory,_NewSize);
          }
        }
        if (local_20 != (int *)0x0) {
          return local_20;
        }
        if (DAT_51bd84 == 0) {
          return (void *)0x0;
        }
        iVar2 = __callnewh(_NewSize);
      } while (iVar2 != 0);
    }
    else {
      do {
        pvVar4 = (LPVOID)0x0;
        if (_NewSize < 0xffffffe1) {
          if (_NewSize == 0) {
            _NewSize = 1;
          }
          pvVar4 = HeapReAlloc(DAT_51e880,0,_Memory,_NewSize);
        }
        if (pvVar4 != (LPVOID)0x0) {
          return pvVar4;
        }
        if (DAT_51bd84 == 0) {
          return (void *)0x0;
        }
        iVar2 = __callnewh(_NewSize);
      } while (iVar2 != 0);
    }
    pvVar1 = (void *)0x0;
  }
  return pvVar1;
}

// ===== 0x481407  FUN_00481407  (9 байт)
void FUN_00481407(void)

{
  FUN_00481766(4);
  return;
}

// ===== 0x48144c  FUN_0048144c  (47 байт)
/* Library Function - Single Match
    ___crtExitProcess
   
   Library: Visual Studio 2003 Release */

void __cdecl ___crtExitProcess(int param_1)

{
  HMODULE hModule;
  FARPROC pFVar1;
  
  hModule = GetModuleHandleA("mscoree.dll");
  if (hModule != (HMODULE)0x0) {
    pFVar1 = GetProcAddress(hModule,"CorExitProcess");
    if (pFVar1 != (FARPROC)0x0) {
      (*pFVar1)(param_1);
    }
  }
                    /* WARNING: Subroutine does not return */
  ExitProcess(param_1);
}

// ===== 0x48147c  FUN_0048147c  (9 байт)
void FUN_0048147c(void)

{
  __lock(8);
  return;
}

// ===== 0x481485  FUN_00481485  (9 байт)
void FUN_00481485(void)

{
  FUN_00481766(8);
  return;
}

// ===== 0x48148e  FUN_0048148e  (101 байт)
int FUN_0048148e(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  if (PTR_FUN_00512e08 != (undefined *)0x0) {
    (*(code *)PTR_FUN_00512e08)();
  }
  iVar1 = 0;
  puVar2 = &DAT_5013dc;
  do {
    if (iVar1 != 0) {
      return iVar1;
    }
    if ((code *)*puVar2 != (code *)0x0) {
      iVar1 = (*(code *)*puVar2)();
    }
    puVar2 = puVar2 + 1;
  } while (puVar2 < &DAT_5013f0);
  if (iVar1 == 0) {
    _atexit((_func_4879 *)&LAB_004830cd);
    puVar2 = &DAT_4fd000;
    do {
      if ((code *)*puVar2 != (code *)0x0) {
        (*(code *)*puVar2)();
      }
      puVar2 = puVar2 + 1;
    } while (puVar2 < &DAT_5013d8);
    iVar1 = 0;
  }
  return iVar1;
}

// ===== 0x4814f3  FUN_004814f3  (211 байт)
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl FUN_004814f3(UINT param_1,int param_2,int param_3)

{
  HANDLE hProcess;
  undefined4 *puVar1;
  bool bVar2;
  UINT uExitCode;
  
  __lock(8);
  if (DAT_51bae0 == 1) {
    uExitCode = param_1;
    hProcess = GetCurrentProcess();
    TerminateProcess(hProcess,uExitCode);
  }
  _DAT_51badc = 1;
  DAT_51bad8 = (undefined1)param_3;
  if (param_2 == 0) {
    if (DAT_51e9a8 != (undefined4 *)0x0) {
      DAT_51e9a4 = DAT_51e9a4 + -1;
      bVar2 = DAT_51e9a4 < DAT_51e9a8;
      while (!bVar2) {
        if ((code *)*DAT_51e9a4 != (code *)0x0) {
          (*(code *)*DAT_51e9a4)();
        }
        DAT_51e9a4 = DAT_51e9a4 + -1;
        bVar2 = DAT_51e9a4 < DAT_51e9a8;
      }
    }
    puVar1 = &DAT_5013f4;
    do {
      if ((code *)*puVar1 != (code *)0x0) {
        (*(code *)*puVar1)();
      }
      puVar1 = puVar1 + 1;
    } while (puVar1 < &DAT_5013fc);
  }
  puVar1 = &DAT_501400;
  do {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
    puVar1 = puVar1 + 1;
  } while (puVar1 < &DAT_501408);
  if (param_3 == 0) {
    DAT_51bae0 = 1;
    ___crtExitProcess(param_1);
  }
  else {
    FUN_00481766(8);
  }
  return;
}

// ===== 0x4815c6  FUN_004815c6  (17 байт)
void __cdecl FUN_004815c6(UINT param_1)

{
  FUN_004814f3(param_1,0,0);
  return;
}

// ===== 0x4815d7  FUN_004815d7  (17 байт)
/* Library Function - Single Match
    __exit
   
   Library: Visual Studio 2003 Release */

void __cdecl __exit(int _Code)

{
  FUN_004814f3(_Code,1,0);
  return;
}

// ===== 0x4815e8  FUN_004815e8  (15 байт)
void FUN_004815e8(void)

{
  FUN_004814f3(0,0,1);
  return;
}

// ===== 0x481606  FUN_00481606  (106 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    __msize
   
   Library: Visual Studio 2003 Release */

size_t __cdecl __msize(void *_Memory)

{
  uint uVar1;
  SIZE_T SVar2;
  size_t local_24;
  
  if (DAT_51e884 == 3) {
    __lock(4);
    uVar1 = ___sbh_find_block((int)_Memory);
    if (uVar1 != 0) {
      local_24 = *(int *)((int)_Memory + -4) - 9;
    }
    FUN_00481673();
    if (uVar1 != 0) {
      return local_24;
    }
  }
  SVar2 = HeapSize(DAT_51e880,0,_Memory);
  return SVar2;
}

// ===== 0x481673  FUN_00481673  (9 байт)
void FUN_00481673(void)

{
  FUN_00481766(4);
  return;
}

// ===== 0x48167c  FUN_0048167c  (59 байт)
/* WARNING: This is an inlined function */
/* WARNING: Unable to track spacebase fully for stack */
/* WARNING: Variable defined which should be unmapped: param_2 */
/* Library Function - Single Match
    __SEH_prolog
   
   Library: Visual Studio */

void __cdecl __SEH_prolog(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 unaff_retaddr;
  undefined4 auStack_18 [4];
  undefined1 local_8 [8];
  
  iVar1 = -param_2;
  *(undefined4 *)((int)auStack_18 + iVar1 + 0xc) = unaff_EBX;
  *(undefined4 *)((int)auStack_18 + iVar1 + 8) = unaff_ESI;
  *(undefined4 *)((int)auStack_18 + iVar1 + 4) = unaff_EDI;
  *(undefined4 *)((int)auStack_18 + iVar1) = unaff_retaddr;
  return;
}

// ===== 0x4816b7  FUN_004816b7  (17 байт)
/* WARNING: This is an inlined function */
/* Library Function - Single Match
    __SEH_epilog
   
   Library: Visual Studio */

void __SEH_epilog(void)

{
  undefined4 *unaff_EBP;
  undefined4 unaff_retaddr;
  
  *unaff_EBP = unaff_retaddr;
  return;
}

// ===== 0x4816c8  FUN_004816c8  (73 байт)
/* Library Function - Single Match
    __mtinitlocks
   
   Library: Visual Studio 2003 Release */

int __cdecl __mtinitlocks(void)

{
  int iVar1;
  int iVar2;
  undefined *puVar3;
  
  iVar2 = 0;
  puVar3 = &DAT_51bae8;
  do {
    if ((&DAT_512e24)[iVar2 * 2] == 1) {
      (&DAT_512e20)[iVar2 * 2] = puVar3;
      puVar3 = puVar3 + 0x18;
      iVar1 = ___crtInitCritSecAndSpinCount((&DAT_512e20)[iVar2 * 2],4000);
      if (iVar1 == 0) {
        (&DAT_512e20)[iVar2 * 2] = 0;
        return 0;
      }
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x24);
  return 1;
}

// ===== 0x481711  FUN_00481711  (85 байт)
/* Library Function - Single Match
    __mtdeletelocks
   
   Libraries: Visual Studio 2003 Release, Visual Studio 2005 Release, Visual Studio 2008 Release,
   Visual Studio 2010 Release */

void __cdecl __mtdeletelocks(void)

{
  LPCRITICAL_SECTION lpCriticalSection;
  undefined4 *puVar1;
  
  puVar1 = &DAT_512e20;
  do {
    lpCriticalSection = (LPCRITICAL_SECTION)*puVar1;
    if ((lpCriticalSection != (LPCRITICAL_SECTION)0x0) && (puVar1[1] != 1)) {
      DeleteCriticalSection(lpCriticalSection);
      _free(lpCriticalSection);
      *puVar1 = 0;
    }
    puVar1 = puVar1 + 2;
  } while ((int)puVar1 < 0x512f40);
  puVar1 = &DAT_512e20;
  do {
    if (((LPCRITICAL_SECTION)*puVar1 != (LPCRITICAL_SECTION)0x0) && (puVar1[1] == 1)) {
      DeleteCriticalSection((LPCRITICAL_SECTION)*puVar1);
    }
    puVar1 = puVar1 + 2;
  } while ((int)puVar1 < 0x512f40);
  return;
}

// ===== 0x481766  FUN_00481766  (21 байт)
void __cdecl FUN_00481766(int param_1)

{
  LeaveCriticalSection((LPCRITICAL_SECTION)(&DAT_512e20)[param_1 * 2]);
  return;
}

// ===== 0x48177b  FUN_0048177b  (127 байт)
undefined4 __cdecl FUN_0048177b(int param_1)

{
  void *_Memory;
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  
  piVar1 = &DAT_512e20 + param_1 * 2;
  if (*piVar1 != 0) {
    return 1;
  }
  _Memory = _malloc(0x18);
  if (_Memory == (void *)0x0) {
LAB_004817a2:
    piVar1 = FUN_00482356();
    *piVar1 = 0xc;
    uVar2 = 0;
  }
  else {
    __lock(10);
    if (*piVar1 == 0) {
      iVar3 = ___crtInitCritSecAndSpinCount(_Memory,4000);
      if (iVar3 == 0) {
        _free(_Memory);
        FUN_00481766(10);
        goto LAB_004817a2;
      }
      *piVar1 = (int)_Memory;
    }
    else {
      _free(_Memory);
    }
    FUN_00481766(10);
    uVar2 = 1;
  }
  return uVar2;
}

// ===== 0x4817fa  FUN_004817fa  (49 байт)
/* Library Function - Single Match
    __lock
   
   Library: Visual Studio 2003 Release */

void __cdecl __lock(int _File)

{
  int iVar1;
  
  if ((&DAT_512e20)[_File * 2] == 0) {
    iVar1 = FUN_0048177b(_File);
    if (iVar1 == 0) {
      __amsg_exit(0x11);
    }
  }
  EnterCriticalSection((LPCRITICAL_SECTION)(&DAT_512e20)[_File * 2]);
  return;
}

// ===== 0x481830  FUN_00481830  (135 байт)
/* Library Function - Single Match
    _strcmp
   
   Library: Visual Studio 2003 Release */

int __cdecl _strcmp(char *_Str1,char *_Str2)

{
  undefined2 uVar1;
  undefined4 uVar2;
  byte bVar3;
  byte bVar4;
  bool bVar5;
  
  if (((uint)_Str1 & 3) != 0) {
    if (((uint)_Str1 & 1) != 0) {
      bVar4 = *_Str1;
      _Str1 = _Str1 + 1;
      bVar5 = bVar4 < (byte)*_Str2;
      if (bVar4 != *_Str2) goto LAB_00481874;
      _Str2 = _Str2 + 1;
      if (bVar4 == 0) {
        return 0;
      }
      if (((uint)_Str1 & 2) == 0) goto LAB_00481840;
    }
    uVar1 = *(undefined2 *)_Str1;
    _Str1 = _Str1 + 2;
    bVar4 = (byte)uVar1;
    bVar5 = bVar4 < (byte)*_Str2;
    if (bVar4 != *_Str2) goto LAB_00481874;
    if (bVar4 == 0) {
      return 0;
    }
    bVar4 = (byte)((ushort)uVar1 >> 8);
    bVar5 = bVar4 < (byte)_Str2[1];
    if (bVar4 != _Str2[1]) goto LAB_00481874;
    if (bVar4 == 0) {
      return 0;
    }
    _Str2 = _Str2 + 2;
  }
LAB_00481840:
  while( true ) {
    uVar2 = *(undefined4 *)_Str1;
    bVar4 = (byte)uVar2;
    bVar5 = bVar4 < (byte)*_Str2;
    if (bVar4 != *_Str2) break;
    if (bVar4 == 0) {
      return 0;
    }
    bVar4 = (byte)((uint)uVar2 >> 8);
    bVar5 = bVar4 < (byte)_Str2[1];
    if (bVar4 != _Str2[1]) break;
    if (bVar4 == 0) {
      return 0;
    }
    bVar4 = (byte)((uint)uVar2 >> 0x10);
    bVar5 = bVar4 < (byte)_Str2[2];
    if (bVar4 != _Str2[2]) break;
    bVar3 = (byte)((uint)uVar2 >> 0x18);
    if (bVar4 == 0) {
      return 0;
    }
    bVar5 = bVar3 < (byte)_Str2[3];
    if (bVar3 != _Str2[3]) break;
    _Str2 = _Str2 + 4;
    _Str1 = _Str1 + 4;
    if (bVar3 == 0) {
      return 0;
    }
  }
LAB_00481874:
  return (uint)bVar5 * -2 + 1;
}

// ===== 0x4818c0  FUN_004818c0  (7 байт)
uint * __cdecl FUN_004818c0(uint *param_1,uint *param_2)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  uint *puVar4;
  
  puVar4 = param_1;
  while (((uint)param_2 & 3) != 0) {
    bVar1 = (byte)*param_2;
    uVar3 = (uint)bVar1;
    param_2 = (uint *)((int)param_2 + 1);
    if (bVar1 == 0) goto LAB_004819b0;
    *(byte *)puVar4 = bVar1;
    puVar4 = (uint *)((int)puVar4 + 1);
  }
  do {
    uVar2 = *param_2;
    uVar3 = *param_2;
    param_2 = param_2 + 1;
    if (((uVar2 ^ 0xffffffff ^ uVar2 + 0x7efefeff) & 0x81010100) != 0) {
      if ((char)uVar3 == '\0') {
LAB_004819b0:
        *(byte *)puVar4 = (byte)uVar3;
        return param_1;
      }
      if ((char)(uVar3 >> 8) == '\0') {
        *(short *)puVar4 = (short)uVar3;
        return param_1;
      }
      if ((uVar3 & 0xff0000) == 0) {
        *(short *)puVar4 = (short)uVar3;
        *(byte *)((int)puVar4 + 2) = 0;
        return param_1;
      }
      if ((uVar3 & 0xff000000) == 0) {
        *puVar4 = uVar3;
        return param_1;
      }
    }
    *puVar4 = uVar3;
    puVar4 = puVar4 + 1;
  } while( true );
}

// ===== 0x4818d0  FUN_004818d0  (232 байт)
uint * __cdecl FUN_004818d0(uint *param_1,uint *param_2)

{
  byte bVar1;
  uint uVar2;
  uint *puVar3;
  uint uVar4;
  uint *puVar5;
  
  puVar3 = param_1;
  do {
    if (((uint)puVar3 & 3) == 0) goto LAB_004818f0;
    uVar4 = *puVar3;
    puVar3 = (uint *)((int)puVar3 + 1);
  } while ((byte)uVar4 != 0);
  goto LAB_00481923;
  while( true ) {
    if ((uVar4 & 0xff0000) == 0) {
      puVar5 = (uint *)((int)puVar5 + 2);
      goto joined_r0x0048193f;
    }
    if ((uVar4 & 0xff000000) == 0) break;
LAB_004818f0:
    do {
      puVar5 = puVar3;
      puVar3 = puVar5 + 1;
    } while (((*puVar5 ^ 0xffffffff ^ *puVar5 + 0x7efefeff) & 0x81010100) == 0);
    uVar4 = *puVar5;
    if ((char)uVar4 == '\0') goto joined_r0x0048193f;
    if ((char)(uVar4 >> 8) == '\0') {
      puVar5 = (uint *)((int)puVar5 + 1);
      goto joined_r0x0048193f;
    }
  }
LAB_00481923:
  puVar5 = (uint *)((int)puVar3 + -1);
joined_r0x0048193f:
  do {
    if (((uint)param_2 & 3) == 0) {
      do {
        uVar2 = *param_2;
        uVar4 = *param_2;
        param_2 = param_2 + 1;
        if (((uVar2 ^ 0xffffffff ^ uVar2 + 0x7efefeff) & 0x81010100) != 0) {
          if ((char)uVar4 == '\0') {
LAB_004819b0:
            *(byte *)puVar5 = (byte)uVar4;
            return param_1;
          }
          if ((char)(uVar4 >> 8) == '\0') {
            *(short *)puVar5 = (short)uVar4;
            return param_1;
          }
          if ((uVar4 & 0xff0000) == 0) {
            *(short *)puVar5 = (short)uVar4;
            *(byte *)((int)puVar5 + 2) = 0;
            return param_1;
          }
          if ((uVar4 & 0xff000000) == 0) {
            *puVar5 = uVar4;
            return param_1;
          }
        }
        *puVar5 = uVar4;
        puVar5 = puVar5 + 1;
      } while( true );
    }
    bVar1 = (byte)*param_2;
    uVar4 = (uint)bVar1;
    param_2 = (uint *)((int)param_2 + 1);
    if (bVar1 == 0) goto LAB_004819b0;
    *(byte *)puVar5 = bVar1;
    puVar5 = (uint *)((int)puVar5 + 1);
  } while( true );
}

// ===== 0x4819b8  FUN_004819b8  (281 байт)
/* Library Function - Single Match
    __flsbuf
   
   Library: Visual Studio 2003 Release */

int __cdecl __flsbuf(int _Ch,FILE *_File)

{
  uint uVar1;
  uint _FileHandle;
  char *_Buf;
  char *pcVar2;
  FILE *_File_00;
  int iVar3;
  undefined *puVar4;
  FILE *_MaxCharCount;
  
  _File_00 = _File;
  uVar1 = _File->_flag;
  _FileHandle = _File->_file;
  if (((uVar1 & 0x82) == 0) || ((uVar1 & 0x40) != 0)) {
LAB_00481ac4:
    _File->_flag = uVar1 | 0x20;
  }
  else {
    if ((uVar1 & 1) != 0) {
      _File->_cnt = 0;
      if ((uVar1 & 0x10) == 0) goto LAB_00481ac4;
      _File->_ptr = _File->_base;
      _File->_flag = uVar1 & 0xfffffffe;
    }
    uVar1 = _File->_flag;
    _File->_cnt = 0;
    _File = (FILE *)0x0;
    _File_00->_flag = uVar1 & 0xffffffef | 2;
    if (((uVar1 & 0x10c) == 0) &&
       (((_File_00 != (FILE *)&DAT_513400 && (_File_00 != (FILE *)&DAT_513420)) ||
        (iVar3 = __isatty(_FileHandle), iVar3 == 0)))) {
      __getbuf(_File_00);
    }
    if ((_File_00->_flag & 0x108) == 0) {
      _MaxCharCount = (FILE *)0x1;
      _File = (FILE *)__write(_FileHandle,&_Ch,1);
    }
    else {
      _Buf = _File_00->_base;
      pcVar2 = _File_00->_ptr;
      _File_00->_ptr = _Buf + 1;
      _MaxCharCount = (FILE *)(pcVar2 + -(int)_Buf);
      _File_00->_cnt = _File_00->_bufsiz + -1;
      if ((int)_MaxCharCount < 1) {
        if (_FileHandle == 0xffffffff) {
          puVar4 = &DAT_513370;
        }
        else {
          puVar4 = (undefined *)
                   ((&DAT_51e8a0)[(int)_FileHandle >> 5] + (_FileHandle & 0x1f) * 0x24);
        }
        if ((puVar4[4] & 0x20) != 0) {
          __lseek(_FileHandle,0,2);
        }
      }
      else {
        _File = (FILE *)__write(_FileHandle,_Buf,(uint)_MaxCharCount);
      }
      *_File_00->_base = (char)_Ch;
    }
    if (_File == _MaxCharCount) {
      return _Ch & 0xff;
    }
    _File_00->_flag = _File_00->_flag | 0x20;
  }
  return -1;
}

// ===== 0x481ad1  FUN_00481ad1  (51 байт)
/* Library Function - Single Match
    _write_char
   
   Library: Visual Studio 2003 Release */

void __cdecl write_char(void)

{
  int *piVar1;
  byte in_AL;
  uint uVar2;
  FILE *in_ECX;
  int *unaff_ESI;
  
  if (((in_ECX->_flag & 0x40) == 0) || (in_ECX->_base != (char *)0x0)) {
    piVar1 = &in_ECX->_cnt;
    *piVar1 = *piVar1 + -1;
    if (*piVar1 < 0) {
      uVar2 = __flsbuf((int)(char)in_AL,in_ECX);
    }
    else {
      *in_ECX->_ptr = in_AL;
      in_ECX->_ptr = in_ECX->_ptr + 1;
      uVar2 = (uint)in_AL;
    }
    if (uVar2 == 0xffffffff) {
      *unaff_ESI = -1;
      return;
    }
  }
  *unaff_ESI = *unaff_ESI + 1;
  return;
}

// ===== 0x481b04  FUN_00481b04  (36 байт)
/* Library Function - Single Match
    _write_multi_char
   
   Libraries: Visual Studio 2003 Release, Visual Studio 2005 Release, Visual Studio 2008 Release,
   Visual Studio 2010 Release */

void __cdecl write_multi_char(undefined4 param_1,int param_2)

{
  int *in_EAX;
  
  do {
    if (param_2 < 1) {
      return;
    }
    param_2 = param_2 + -1;
    write_char();
  } while (*in_EAX != -1);
  return;
}

// ===== 0x481b28  FUN_00481b28  (55 байт)
/* Library Function - Single Match
    _write_string
   
   Library: Visual Studio 2003 Release */

void __cdecl write_string(int param_1)

{
  int *in_EAX;
  int unaff_EDI;
  
  if (((*(byte *)(unaff_EDI + 0xc) & 0x40) == 0) || (*(int *)(unaff_EDI + 8) != 0)) {
    do {
      if (param_1 < 1) {
        return;
      }
      param_1 = param_1 + -1;
      write_char();
    } while (*in_EAX != -1);
  }
  else {
    *in_EAX = *in_EAX + param_1;
  }
  return;
}

// ===== 0x481b5f  FUN_00481b5f  (1909 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Type propagation algorithm not settling */

int __cdecl FUN_00481b5f(undefined4 param_1,byte *param_2,wchar_t *param_3)

{
  byte bVar1;
  short *psVar2;
  byte *pbVar3;
  wchar_t *pwVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int extraout_ECX;
  uint uVar8;
  byte bVar9;
  wchar_t *pwVar10;
  wchar_t *pwVar11;
  bool bVar12;
  undefined8 uVar13;
  uint unaff_retaddr;
  wchar_t local_258 [255];
  undefined2 local_59;
  undefined4 local_50;
  undefined4 local_4c;
  size_t local_44;
  undefined4 local_40;
  int local_3c;
  int local_38;
  int local_34;
  wchar_t *local_30;
  int local_2c;
  int local_28;
  int local_24;
  undefined1 local_20;
  char local_1f;
  int local_1c;
  size_t local_18;
  wchar_t *local_14;
  int local_10;
  uint local_c;
  uint local_8;
  
  local_8 = DAT_512dfc ^ unaff_retaddr;
  local_18 = 0;
  local_1c = 0;
  local_30 = (wchar_t *)0x0;
  bVar9 = *param_2;
  local_3c = 0;
  pbVar3 = param_2;
  pwVar11 = param_3;
  do {
    if ((bVar9 == 0) || (param_2 = pbVar3 + 1, local_1c < 0)) {
      return local_1c;
    }
    if (((char)bVar9 < ' ') || ('x' < (char)bVar9)) {
      uVar5 = 0;
    }
    else {
      uVar5 = (int)"CorExitProcess"[(char)bVar9 + 0xc] & 0xf;
    }
    iVar7 = uVar5 * 8 + local_3c;
    local_3c = (int)(char)(&DAT_4e5dd0)[iVar7] >> 4;
    param_3 = pwVar11;
    switch((int)(char)(&DAT_4e5dd0)[iVar7] >> 4) {
    case 0:
switchD_00481bd9_caseD_0:
      local_2c = 0;
      if ((PTR_DAT_5130b8[(uint)bVar9 * 2 + 1] & 0x80) != 0) {
        write_char();
        param_2 = pbVar3 + 2;
      }
      write_char();
      break;
    case 1:
      local_10 = -1;
      local_40 = 0;
      local_38 = 0;
      local_28 = 0;
      local_24 = 0;
      local_c = 0;
      local_2c = 0;
      break;
    case 2:
      if (bVar9 == 0x20) {
        local_c = local_c | 2;
      }
      else if (bVar9 == 0x23) {
        local_c = local_c | 0x80;
      }
      else if (bVar9 == 0x2b) {
        local_c = local_c | 1;
      }
      else if (bVar9 == 0x2d) {
        local_c = local_c | 4;
      }
      else if (bVar9 == 0x30) {
        local_c = local_c | 8;
      }
      break;
    case 3:
      if (bVar9 == 0x2a) {
        local_28 = *(int *)pwVar11;
        param_3 = pwVar11 + 2;
        if (local_28 < 0) {
          local_c = local_c | 4;
          local_28 = -local_28;
        }
      }
      else {
        local_28 = (char)bVar9 + -0x30 + local_28 * 10;
      }
      break;
    case 4:
      local_10 = 0;
      break;
    case 5:
      if (bVar9 == 0x2a) {
        local_10 = *(int *)pwVar11;
        param_3 = pwVar11 + 2;
        if (local_10 < 0) {
          local_10 = -1;
        }
      }
      else {
        local_10 = (char)bVar9 + -0x30 + local_10 * 10;
      }
      break;
    case 6:
      if (bVar9 == 0x49) {
        bVar1 = *param_2;
        if ((bVar1 == 0x36) && (pbVar3[2] == 0x34)) {
          param_2 = pbVar3 + 3;
          local_c = local_c | 0x8000;
        }
        else if ((bVar1 == 0x33) && (pbVar3[2] == 0x32)) {
          param_2 = pbVar3 + 3;
          local_c = local_c & 0xffff7fff;
        }
        else if (((((bVar1 != 100) && (bVar1 != 0x69)) && (bVar1 != 0x6f)) &&
                 ((bVar1 != 0x75 && (bVar1 != 0x78)))) && (bVar1 != 0x58)) {
          local_3c = 0;
          goto switchD_00481bd9_caseD_0;
        }
      }
      else if (bVar9 == 0x68) {
        local_c = local_c | 0x20;
      }
      else if (bVar9 == 0x6c) {
        local_c = local_c | 0x10;
      }
      else if (bVar9 == 0x77) {
        local_c = local_c | 0x800;
      }
      break;
    case 7:
      if ((char)bVar9 < 'h') {
        if ((char)bVar9 < 'e') {
          if ((char)bVar9 < 'Y') {
            if (bVar9 != 0x58) {
              if (bVar9 == 0x43) {
                if ((local_c & 0x830) == 0) {
                  local_c = local_c | 0x800;
                }
                goto LAB_00481e5b;
              }
              if ((bVar9 != 0x45) && (bVar9 != 0x47)) {
                if (bVar9 == 0x53) {
                  if ((local_c & 0x830) == 0) {
                    local_c = local_c | 0x800;
                  }
                  goto LAB_00481de1;
                }
                goto LAB_004821b2;
              }
              local_40 = 1;
              bVar9 = bVar9 + 0x20;
              goto LAB_00481e2c;
            }
LAB_0048206a:
            local_34 = 7;
LAB_0048206d:
            local_18 = 0x10;
            if ((local_c & 0x80) != 0) {
              local_20 = 0x30;
              local_1f = (char)local_34 + 'Q';
              local_24 = 2;
            }
            goto LAB_00481ea9;
          }
          if (bVar9 == 0x5a) {
            param_3 = pwVar11 + 2;
            psVar2 = *(short **)pwVar11;
            pwVar11 = (wchar_t *)PTR_s__null__00512f40;
            pwVar4 = (wchar_t *)PTR_s__null__00512f40;
            if ((psVar2 == (short *)0x0) ||
               (local_14 = *(wchar_t **)(psVar2 + 2), pwVar4 = (wchar_t *)PTR_s__null__00512f40,
               local_14 == (wchar_t *)0x0)) goto LAB_00481fde;
            local_18 = (size_t)*psVar2;
            if ((local_c & 0x800) == 0) {
              local_2c = 0;
            }
            else {
              local_18 = (int)local_18 / 2;
              local_2c = 1;
            }
          }
          else if (bVar9 == 99) {
LAB_00481e5b:
            if ((local_c & 0x810) == 0) {
              local_258[0]._0_1_ = (char)*pwVar11;
              local_18 = 1;
            }
            else {
              local_18 = _wctomb((char *)local_258,*pwVar11);
              if ((int)local_18 < 0) {
                local_38 = 1;
              }
            }
            param_3 = pwVar11 + 2;
            local_14 = local_258;
          }
          else if (bVar9 == 100) goto LAB_00481e9e;
        }
        else {
LAB_00481e2c:
          local_c = local_c | 0x40;
          pwVar10 = local_258;
          pwVar4 = local_258;
          if (local_10 < 0) {
            local_10 = 6;
          }
          else if (local_10 == 0) {
            if (bVar9 == 0x67) {
              local_10 = 1;
            }
          }
          else {
            if (0x200 < local_10) {
              local_10 = 0x200;
            }
            if ((0xa3 < local_10) &&
               (local_14 = local_258, local_30 = _malloc(local_10 + 0x15d), pwVar10 = local_30,
               pwVar4 = local_30, local_30 == (wchar_t *)0x0)) {
              local_10 = 0xa3;
              pwVar10 = local_258;
              pwVar4 = local_14;
            }
          }
          local_14 = pwVar4;
          local_50 = *(undefined4 *)pwVar11;
          param_3 = pwVar11 + 4;
          local_4c = *(undefined4 *)(pwVar11 + 2);
          (*(code *)PTR_FUN_005133c0)(&local_50,pwVar10,(int)(char)bVar9,local_10,local_40);
          uVar5 = local_c & 0x80;
          if ((uVar5 != 0) && (local_10 == 0)) {
            (*(code *)PTR_FUN_005133cc)(pwVar10);
          }
          if ((bVar9 == 0x67) && (uVar5 == 0)) {
            (*(code *)PTR_FUN_005133c4)(pwVar10);
          }
          pwVar11 = pwVar10;
          pwVar4 = local_14;
          if ((char)*pwVar10 == '-') {
            local_c = local_c | 0x100;
            pwVar11 = (wchar_t *)((int)pwVar10 + 1);
            pwVar4 = (wchar_t *)((int)pwVar10 + 1);
          }
LAB_00481fde:
          local_14 = pwVar4;
          local_18 = _strlen((char *)pwVar11);
        }
LAB_004821b2:
        uVar5 = local_c;
        if (local_38 == 0) {
          if ((local_c & 0x40) != 0) {
            if ((local_c & 0x100) == 0) {
              if ((local_c & 1) == 0) {
                if ((local_c & 2) == 0) goto LAB_004821ea;
                local_20 = 0x20;
              }
              else {
                local_20 = 0x2b;
              }
            }
            else {
              local_20 = 0x2d;
            }
            local_24 = 1;
          }
LAB_004821ea:
          iVar7 = (local_28 - local_24) - local_18;
          if ((local_c & 0xc) == 0) {
            write_multi_char(0x20,iVar7);
          }
          write_string(local_24);
          if (((uVar5 & 8) != 0) && ((uVar5 & 4) == 0)) {
            write_multi_char(0x30,iVar7);
          }
          if ((local_2c == 0) || ((int)local_18 < 1)) {
            write_string(local_18);
          }
          else {
            local_44 = local_18;
            pwVar11 = local_14;
            do {
              local_44 = local_44 - 1;
              iVar6 = _wctomb((char *)((int)&local_59 + 1),*pwVar11);
              pwVar11 = pwVar11 + 1;
              if (iVar6 < 1) break;
              write_string(iVar6);
            } while (local_44 != 0);
          }
          if ((local_c & 4) != 0) {
            write_multi_char(0x20,iVar7);
          }
        }
      }
      else {
        if (bVar9 == 0x69) {
LAB_00481e9e:
          local_c = local_c | 0x40;
LAB_00481ea2:
          local_18 = 10;
LAB_00481ea9:
          if ((local_c & 0x8000) == 0) {
            param_3 = pwVar11 + 2;
            if ((local_c & 0x20) == 0) {
              uVar5 = *(uint *)pwVar11;
              if ((local_c & 0x40) == 0) {
                uVar8 = 0;
                goto LAB_00482102;
              }
            }
            else if ((local_c & 0x40) == 0) {
              uVar5 = (uint)(ushort)*pwVar11;
            }
            else {
              uVar5 = (uint)*pwVar11;
            }
            uVar8 = (int)uVar5 >> 0x1f;
          }
          else {
            uVar5 = *(uint *)pwVar11;
            uVar8 = *(uint *)(pwVar11 + 2);
            param_3 = pwVar11 + 4;
          }
LAB_00482102:
          if ((((local_c & 0x40) != 0) && ((int)uVar8 < 1)) && ((int)uVar8 < 0)) {
            bVar12 = uVar5 != 0;
            uVar5 = -uVar5;
            uVar8 = -(uVar8 + bVar12);
            local_c = local_c | 0x100;
          }
          uVar13 = CONCAT44(uVar8,uVar5);
          if ((local_c & 0x8000) == 0) {
            uVar8 = 0;
          }
          if (local_10 < 0) {
            local_10 = 1;
          }
          else {
            local_c = local_c & 0xfffffff7;
            if (0x200 < local_10) {
              local_10 = 0x200;
            }
          }
          if (uVar5 == 0 && uVar8 == 0) {
            local_24 = 0;
          }
          pwVar11 = &local_59;
          while( true ) {
            iVar7 = local_10;
            uVar5 = (uint)uVar13;
            local_10 = local_10 + -1;
            if ((iVar7 < 1) && (uVar5 == 0 && uVar8 == 0)) break;
            uVar13 = __aulldvrm(uVar5,uVar8,local_18,(int)local_18 >> 0x1f);
            uVar8 = (uint)((ulonglong)uVar13 >> 0x20);
            iVar7 = extraout_ECX + 0x30;
            local_44 = uVar5;
            if (0x39 < iVar7) {
              iVar7 = iVar7 + local_34;
            }
            *(char *)pwVar11 = (char)iVar7;
            pwVar11 = (wchar_t *)((int)pwVar11 + -1);
          }
          local_18 = (int)&local_59 + -(int)pwVar11;
          local_14 = (wchar_t *)((int)pwVar11 + 1);
          if (((local_c & 0x200) != 0) && ((*(char *)((int)pwVar11 + 1) != '0' || (local_18 == 0))))
          {
            *(char *)pwVar11 = '0';
            local_18 = (int)&local_59 + -(int)pwVar11 + 1;
            local_14 = pwVar11;
          }
          goto LAB_004821b2;
        }
        if (bVar9 != 0x6e) {
          if (bVar9 == 0x6f) {
            local_18 = 8;
            if ((local_c & 0x80) != 0) {
              local_c = local_c | 0x200;
            }
            goto LAB_00481ea9;
          }
          if (bVar9 == 0x70) {
            local_10 = 8;
            goto LAB_0048206a;
          }
          if (bVar9 == 0x73) {
LAB_00481de1:
            iVar7 = local_10;
            if (local_10 == -1) {
              iVar7 = 0x7fffffff;
            }
            param_3 = pwVar11 + 2;
            local_14 = *(wchar_t **)pwVar11;
            if ((local_c & 0x810) == 0) {
              pwVar11 = local_14;
              if (local_14 == (wchar_t *)0x0) {
                pwVar11 = (wchar_t *)PTR_s__null__00512f40;
                local_14 = (wchar_t *)PTR_s__null__00512f40;
              }
              for (; (iVar7 != 0 && (iVar7 = iVar7 + -1, (char)*pwVar11 != '\0'));
                  pwVar11 = (wchar_t *)((int)pwVar11 + 1)) {
              }
              local_18 = (int)pwVar11 - (int)local_14;
            }
            else {
              if (local_14 == (wchar_t *)0x0) {
                local_14 = (wchar_t *)PTR_DAT_512f44;
              }
              local_2c = 1;
              for (pwVar11 = local_14; (iVar7 != 0 && (iVar7 = iVar7 + -1, *pwVar11 != L'\0'));
                  pwVar11 = pwVar11 + 1) {
              }
              local_18 = (int)pwVar11 - (int)local_14 >> 1;
            }
            goto LAB_004821b2;
          }
          if (bVar9 != 0x75) {
            if (bVar9 != 0x78) goto LAB_004821b2;
            local_34 = 0x27;
            goto LAB_0048206d;
          }
          goto LAB_00481ea2;
        }
        param_3 = pwVar11 + 2;
        if ((local_c & 0x20) == 0) {
          **(int **)pwVar11 = local_1c;
        }
        else {
          *(undefined2 *)*(int **)pwVar11 = (undefined2)local_1c;
        }
        local_38 = 1;
      }
      if (local_30 != (wchar_t *)0x0) {
        _free(local_30);
        local_30 = (wchar_t *)0x0;
      }
    }
    bVar9 = *param_2;
    pbVar3 = param_2;
    pwVar11 = param_3;
  } while( true );
}

// ===== 0x4822f4  FUN_004822f4  (46 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* Library Function - Single Match
    void __cdecl terminate(void)
   
   Library: Visual Studio 2003 Release */

void __cdecl terminate(void)

{
  _ptiddata p_Var1;
  
  p_Var1 = __getptd();
  if (p_Var1->ptlocinfo != (pthreadlocinfo)0x0) {
    p_Var1 = __getptd();
    (*(code *)p_Var1->ptlocinfo)();
  }
                    /* WARNING: Subroutine does not return */
  _abort();
}

// ===== 0x482329  FUN_00482329  (38 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* Library Function - Single Match
    void __cdecl _inconsistency(void)
   
   Library: Visual Studio 2003 Release */

void __cdecl _inconsistency(void)

{
  if (PTR_terminate_00512f48 != (undefined *)0x0) {
    (*(code *)PTR_terminate_00512f48)();
  }
  terminate();
  return;
}

// ===== 0x482356  FUN_00482356  (9 байт)
int * FUN_00482356(void)

{
  _ptiddata p_Var1;
  
  p_Var1 = __getptd();
  return &p_Var1->_terrno;
}

// ===== 0x48235f  FUN_0048235f  (9 байт)
ulong * FUN_0048235f(void)

{
  _ptiddata p_Var1;
  
  p_Var1 = __getptd();
  return &p_Var1->_tdoserrno;
}

// ===== 0x482368  FUN_00482368  (115 байт)
/* Library Function - Single Match
    __dosmaperr
   
   Library: Visual Studio 2003 Release */

void __cdecl __dosmaperr(ulong param_1)

{
  _ptiddata p_Var1;
  uint uVar2;
  
  p_Var1 = __getptd();
  p_Var1->_tdoserrno = param_1;
  uVar2 = 0;
  do {
    if (param_1 == (&DAT_512f50)[uVar2 * 2]) {
      p_Var1 = __getptd();
      p_Var1->_terrno = *(int *)(uVar2 * 8 + 0x512f54);
      return;
    }
    uVar2 = uVar2 + 1;
  } while (uVar2 < 0x2d);
  if ((0x12 < param_1) && (param_1 < 0x25)) {
    p_Var1 = __getptd();
    p_Var1->_terrno = 0xd;
    return;
  }
  if ((0xbb < param_1) && (param_1 < 0xcb)) {
    p_Var1 = __getptd();
    p_Var1->_terrno = 8;
    return;
  }
  p_Var1 = __getptd();
  p_Var1->_terrno = 0x16;
  return;
}

// ===== 0x4823db  FUN_004823db  (119 байт)
uint __thiscall FUN_004823db(void *this,int param_1,int param_2,uint param_3)

{
  LPCSTR _LpSrcStr;
  BOOL BVar1;
  uint local_8;
  
  if (param_2 + 1U < 0x101) {
    param_2._2_2_ = *(ushort *)(*(int *)(param_1 + 0x48) + param_2 * 2);
  }
  else {
    if ((*(byte *)(*(int *)(param_1 + 0x48) + 1 + (param_2 >> 8 & 0xffU) * 2) & 0x80) == 0) {
      local_8 = CONCAT31((int3)((uint)this >> 8),(char)param_2) & 0xffff00ff;
      _LpSrcStr = (LPCSTR)0x1;
    }
    else {
      local_8 = CONCAT31(CONCAT21((short)((uint)this >> 0x10),(char)param_2),
                         (char)((uint)param_2 >> 8)) & 0xff00ffff;
      _LpSrcStr = (LPCSTR)0x2;
    }
    BVar1 = ___crtGetStringTypeA
                      ((_locale_t)0x1,(DWORD)&local_8,_LpSrcStr,(int)&param_2 + 2,
                       *(LPWORD *)(param_1 + 4),*(int *)(param_1 + 0x14),1);
    if (BVar1 == 0) {
      return 0;
    }
  }
  return param_2._2_2_ & param_3;
}

// ===== 0x482452  FUN_00482452  (202 байт)
void __cdecl FUN_00482452(void *param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  
  if (((*(int *)((int)param_1 + 0x3c) != DAT_51bd9c) && (*(int *)((int)param_1 + 0x3c) != 0)) &&
     (**(int **)((int)param_1 + 0x2c) == 0)) {
    piVar1 = *(int **)((int)param_1 + 0x34);
    if (((piVar1 != (int *)0x0) && (*piVar1 == 0)) && (piVar1 != DAT_51d844)) {
      _free(piVar1);
      ___free_lconv_mon(*(int *)((int)param_1 + 0x3c));
    }
    piVar1 = *(int **)((int)param_1 + 0x30);
    if (((piVar1 != (int *)0x0) && (*piVar1 == 0)) && (piVar1 != DAT_51d848)) {
      _free(piVar1);
      ___free_lconv_num(*(undefined4 **)((int)param_1 + 0x3c));
    }
    _free(*(void **)((int)param_1 + 0x2c));
    _free(*(void **)((int)param_1 + 0x3c));
  }
  piVar1 = *(int **)((int)param_1 + 0x40);
  if (((piVar1 != DAT_51d840) && (piVar1 != (int *)0x0)) && (*piVar1 == 0)) {
    _free(piVar1);
    _free(*(void **)((int)param_1 + 0x44));
  }
  puVar2 = *(undefined4 **)((int)param_1 + 0x50);
  if (((puVar2 != DAT_51bd98) && (puVar2 != (undefined4 *)0x0)) && (puVar2[0x2d] == 0)) {
    ___free_lc_time(puVar2);
    _free(*(void **)((int)param_1 + 0x50));
  }
  _free(param_1);
  return;
}

// ===== 0x48251c  FUN_0048251c  (194 байт)
int FUN_0048251c(void)

{
  int *piVar1;
  int *piVar2;
  _ptiddata p_Var3;
  
  p_Var3 = __getptd();
  piVar1 = (int *)p_Var3->_tfpecode;
  if (piVar1 != (int *)PTR_DAT_51311c) {
    if (piVar1 != (int *)0x0) {
      piVar2 = (int *)piVar1[0xb];
      *piVar1 = *piVar1 + -1;
      if (piVar2 != (int *)0x0) {
        *piVar2 = *piVar2 + -1;
      }
      piVar2 = (int *)piVar1[0xd];
      if (piVar2 != (int *)0x0) {
        *piVar2 = *piVar2 + -1;
      }
      piVar2 = (int *)piVar1[0xc];
      if (piVar2 != (int *)0x0) {
        *piVar2 = *piVar2 + -1;
      }
      piVar2 = (int *)piVar1[0x10];
      if (piVar2 != (int *)0x0) {
        *piVar2 = *piVar2 + -1;
      }
      *(int *)(piVar1[0x13] + 0xb4) = *(int *)(piVar1[0x13] + 0xb4) + -1;
    }
    p_Var3->_tfpecode = (int)PTR_DAT_51311c;
    *(int *)PTR_DAT_51311c = *(int *)PTR_DAT_51311c + 1;
    piVar2 = *(int **)(PTR_DAT_51311c + 0x2c);
    if (piVar2 != (int *)0x0) {
      *piVar2 = *piVar2 + 1;
    }
    piVar2 = *(int **)(PTR_DAT_51311c + 0x34);
    if (piVar2 != (int *)0x0) {
      *piVar2 = *piVar2 + 1;
    }
    piVar2 = *(int **)(PTR_DAT_51311c + 0x30);
    if (piVar2 != (int *)0x0) {
      *piVar2 = *piVar2 + 1;
    }
    piVar2 = *(int **)(PTR_DAT_51311c + 0x40);
    if (piVar2 != (int *)0x0) {
      *piVar2 = *piVar2 + 1;
    }
    *(int *)(*(int *)(PTR_DAT_51311c + 0x4c) + 0xb4) =
         *(int *)(*(int *)(PTR_DAT_51311c + 0x4c) + 0xb4) + 1;
    if (((piVar1 != (int *)0x0) && (*piVar1 == 0)) && (piVar1 != &DAT_5130c8)) {
      FUN_00482452(piVar1);
    }
  }
  return p_Var3->_tfpecode;
}

// ===== 0x4825de  FUN_004825de  (50 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    ___updatetlocinfo
   
   Library: Visual Studio 2003 Release */

pthreadlocinfo __cdecl ___updatetlocinfo(void)

{
  pthreadlocinfo ptVar1;
  
  __lock(0xc);
  ptVar1 = (pthreadlocinfo)FUN_0048251c();
  FUN_00482610();
  return ptVar1;
}

// ===== 0x482610  FUN_00482610  (9 байт)
void FUN_00482610(void)

{
  FUN_00481766(0xc);
  return;
}

// ===== 0x482619  FUN_00482619  (30 байт)
void FUN_00482619(void)

{
  __mtdeletelocks();
  if (DAT_513254 != 0xffffffff) {
    TlsFree(DAT_513254);
    DAT_513254 = 0xffffffff;
  }
  return;
}

// ===== 0x482637  FUN_00482637  (113 байт)
/* Library Function - Single Match
    __getptd
   
   Library: Visual Studio 2003 Release */

_ptiddata __cdecl __getptd(void)

{
  DWORD dwErrCode;
  _ptiddata lpTlsValue;
  BOOL BVar1;
  DWORD DVar2;
  
  dwErrCode = GetLastError();
  lpTlsValue = TlsGetValue(DAT_513254);
  if (lpTlsValue == (_ptiddata)0x0) {
    lpTlsValue = _calloc(1,0x88);
    if (lpTlsValue != (_ptiddata)0x0) {
      BVar1 = TlsSetValue(DAT_513254,lpTlsValue);
      if (BVar1 != 0) {
        lpTlsValue->_initaddr = &DAT_5132e8;
        lpTlsValue->_holdrand = 1;
        DVar2 = GetCurrentThreadId();
        lpTlsValue->_thandle = 0xffffffff;
        lpTlsValue->_tid = DVar2;
        goto LAB_0048269c;
      }
    }
    __amsg_exit(0x10);
  }
LAB_0048269c:
  SetLastError(dwErrCode);
  return lpTlsValue;
}

// ===== 0x4826a8  FUN_004826a8  (111 байт)
undefined4 FUN_004826a8(void)

{
  int iVar1;
  DWORD *lpTlsValue;
  BOOL BVar2;
  DWORD DVar3;
  
  iVar1 = __mtinitlocks();
  if (iVar1 != 0) {
    DAT_513254 = TlsAlloc();
    if (DAT_513254 != 0xffffffff) {
      lpTlsValue = _calloc(1,0x88);
      if (lpTlsValue != (DWORD *)0x0) {
        BVar2 = TlsSetValue(DAT_513254,lpTlsValue);
        if (BVar2 != 0) {
          lpTlsValue[0x15] = (DWORD)&DAT_5132e8;
          lpTlsValue[5] = 1;
          DVar3 = GetCurrentThreadId();
          lpTlsValue[1] = 0xffffffff;
          *lpTlsValue = DVar3;
          return 1;
        }
      }
      FUN_00482619();
      return 0;
    }
  }
  FUN_00482619();
  return 0;
}

// ===== 0x482717  FUN_00482717  (375 байт)
/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Unable to track spacebase fully for stack */

void __cdecl FUN_00482717(DWORD param_1)

{
  int iVar1;
  uint uVar2;
  DWORD DVar3;
  size_t sVar4;
  size_t sVar5;
  HANDLE hFile;
  int iVar6;
  uint *_Dest;
  uint unaff_retaddr;
  undefined1 auStackY_14c [4];
  UINT aUStackY_148 [3];
  undefined4 auStackY_13c [2];
  undefined4 uStackY_134;
  LPCVOID lpBuffer;
  DWORD *lpNumberOfBytesWritten;
  LPOVERLAPPED lpOverlapped;
  uint local_110 [65];
  undefined1 local_c;
  uint local_8;
  
  local_8 = DAT_512dfc ^ unaff_retaddr;
  uVar2 = 0;
  do {
    if (param_1 == (&DAT_513258)[uVar2 * 2]) break;
    uVar2 = uVar2 + 1;
  } while (uVar2 < 0x12);
  iVar6 = uVar2 * 8;
  if (param_1 == (&DAT_513258)[uVar2 * 2]) {
    if ((DAT_51ba8c == 1) || ((DAT_51ba8c == 0 && (DAT_512de4 == 1)))) {
      lpOverlapped = (LPOVERLAPPED)0x0;
      lpNumberOfBytesWritten = &param_1;
      sVar4 = _strlen(*(char **)(iVar6 + 0x51325c));
      lpBuffer = *(LPCVOID *)(iVar6 + 0x51325c);
      uStackY_134 = 0x482871;
      hFile = GetStdHandle(0xfffffff4);
      uStackY_134 = 0x482878;
      WriteFile(hFile,lpBuffer,sVar4,lpNumberOfBytesWritten,lpOverlapped);
    }
    else if (param_1 != 0xfc) {
      local_c = 0;
      DVar3 = GetModuleFileNameA((HMODULE)0x0,(LPSTR)local_110,0x104);
      if (DVar3 == 0) {
        FUN_004818c0(local_110,(uint *)"<program name unknown>");
      }
      _Dest = local_110;
      sVar4 = _strlen((char *)local_110);
      if (0x3c < sVar4 + 1) {
        sVar4 = _strlen((char *)local_110);
        _Dest = (uint *)(auStackY_14c + sVar4 + 1);
        _strncpy((char *)_Dest,"...",3);
      }
      sVar4 = _strlen((char *)_Dest);
      sVar5 = _strlen(*(char **)(iVar6 + 0x51325c));
      iVar1 = -(sVar4 + sVar5 + 0x1f & 0xfffffffc);
      *(char **)((int)local_110 + iVar1 + -0x10) = "Runtime Error!\n\nProgram: ";
      *(int *)((int)local_110 + iVar1 + -0x14) = (int)local_110 + iVar1 + -0xc;
      *(undefined4 *)((int)local_110 + iVar1 + -0x18) = 0x482820;
      FUN_004818c0(*(uint **)((int)local_110 + iVar1 + -0x14),
                   *(uint **)((int)local_110 + iVar1 + -0x10));
      *(uint **)((int)local_110 + iVar1 + -0x18) = _Dest;
      *(int *)((int)local_110 + iVar1 + -0x1c) = (int)local_110 + iVar1 + -0xc;
      *(undefined4 *)((int)local_110 + iVar1 + -0x20) = 0x482827;
      FUN_004818d0(*(uint **)((int)local_110 + iVar1 + -0x1c),
                   *(uint **)((int)local_110 + iVar1 + -0x18));
      *(undefined **)((int)local_110 + iVar1 + -0x20) = &DAT_4e6728;
      *(int *)((int)&uStackY_134 + iVar1) = (int)local_110 + iVar1 + -0xc;
      *(undefined4 *)((int)auStackY_13c + iVar1 + 4) = 0x482832;
      FUN_004818d0(*(uint **)((int)&uStackY_134 + iVar1),*(uint **)((int)local_110 + iVar1 + -0x20))
      ;
      *(undefined4 *)((int)auStackY_13c + iVar1 + 4) = *(undefined4 *)(iVar6 + 0x51325c);
      *(int *)((int)auStackY_13c + iVar1) = (int)local_110 + iVar1 + -0xc;
      *(undefined4 *)((int)aUStackY_148 + iVar1 + 8) = 0x48283e;
      FUN_004818d0(*(uint **)((int)auStackY_13c + iVar1),*(uint **)((int)auStackY_13c + iVar1 + 4));
      *(undefined4 *)((int)aUStackY_148 + iVar1 + 8) = 0x12010;
      *(char **)((int)aUStackY_148 + iVar1 + 4) = "Microsoft Visual C++ Runtime Library";
      *(int *)((int)aUStackY_148 + iVar1) = (int)local_110 + iVar1 + -0xc;
      *(undefined4 *)(auStackY_14c + iVar1) = 0x48284e;
      ___crtMessageBoxA(*(LPCSTR *)((int)aUStackY_148 + iVar1),
                        *(LPCSTR *)((int)aUStackY_148 + iVar1 + 4),
                        *(UINT *)((int)aUStackY_148 + iVar1 + 8));
    }
  }
  return;
}

// ===== 0x48288e  FUN_0048288e  (57 байт)
/* Library Function - Single Match
    __FF_MSGBANNER
   
   Library: Visual Studio 2003 Release */

void __cdecl __FF_MSGBANNER(void)

{
  if ((DAT_51ba8c == 1) || ((DAT_51ba8c == 0 && (DAT_512de4 == 1)))) {
    FUN_00482717(0xfc);
    if (DAT_51bc44 != (code *)0x0) {
      (*DAT_51bc44)();
    }
    FUN_00482717(0xff);
  }
  return;
}

// ===== 0x4828c7  FUN_004828c7  (356 байт)
/* Library Function - Single Match
    __XcptFilter
   
   Library: Visual Studio 2003 Release */

int __cdecl __XcptFilter(ulong _ExceptionNum,_EXCEPTION_POINTERS *_ExceptionPtr)

{
  ulong *puVar1;
  code *pcVar2;
  void *pvVar3;
  ulong uVar4;
  void *pvVar5;
  _ptiddata p_Var6;
  int iVar7;
  int iVar8;
  ulong *puVar9;
  
  p_Var6 = __getptd();
  puVar1 = p_Var6->_initaddr;
  puVar9 = puVar1;
  do {
    if (*puVar9 == _ExceptionNum) break;
    puVar9 = puVar9 + 3;
  } while (puVar9 < puVar1 + DAT_51336c * 3);
  if ((puVar1 + DAT_51336c * 3 <= puVar9) || (*puVar9 != _ExceptionNum)) {
    puVar9 = (ulong *)0x0;
  }
  if ((puVar9 == (ulong *)0x0) || (pcVar2 = (code *)puVar9[2], pcVar2 == (code *)0x0)) {
    iVar7 = UnhandledExceptionFilter(_ExceptionPtr);
  }
  else if (pcVar2 == (code *)&DAT_000005) {
    puVar9[2] = 0;
    iVar7 = 1;
  }
  else {
    if (pcVar2 != (code *)0x1) {
      pvVar3 = p_Var6->_initarg;
      p_Var6->_initarg = _ExceptionPtr;
      if (puVar9[1] == 8) {
        if (DAT_513360 < DAT_513364 + DAT_513360) {
          iVar8 = DAT_513360 * 0xc;
          iVar7 = DAT_513360;
          do {
            *(undefined4 *)(iVar8 + 8 + (int)p_Var6->_initaddr) = 0;
            iVar7 = iVar7 + 1;
            iVar8 = iVar8 + 0xc;
          } while (iVar7 < DAT_513364 + DAT_513360);
        }
        uVar4 = *puVar9;
        pvVar5 = p_Var6->_pxcptacttab;
        if (uVar4 == 0xc000008e) {
          p_Var6->_pxcptacttab = (void *)0x83;
        }
        else if (uVar4 == 0xc0000090) {
          p_Var6->_pxcptacttab = (void *)0x81;
        }
        else if (uVar4 == 0xc0000091) {
          p_Var6->_pxcptacttab = (void *)0x84;
        }
        else if (uVar4 == 0xc0000093) {
          p_Var6->_pxcptacttab = (void *)0x85;
        }
        else if (uVar4 == 0xc000008d) {
          p_Var6->_pxcptacttab = (void *)0x82;
        }
        else if (uVar4 == 0xc000008f) {
          p_Var6->_pxcptacttab = (void *)0x86;
        }
        else if (uVar4 == 0xc0000092) {
          p_Var6->_pxcptacttab = (void *)0x8a;
        }
        (*pcVar2)(8,p_Var6->_pxcptacttab);
        p_Var6->_pxcptacttab = pvVar5;
      }
      else {
        puVar9[2] = 0;
        (*pcVar2)(puVar9[1]);
      }
      p_Var6->_initarg = pvVar3;
    }
    iVar7 = -1;
  }
  return iVar7;
}

// ===== 0x482a2b  FUN_00482a2b  (105 байт)
byte * FUN_00482a2b(void)

{
  byte bVar1;
  int iVar2;
  byte *pbVar3;
  
  if (DAT_51e9ac == 0) {
    ___initmbctable();
  }
  if (DAT_51e9b0 == (byte *)0x0) {
    pbVar3 = &DAT_4dfb0b;
  }
  else {
    bVar1 = *DAT_51e9b0;
    pbVar3 = DAT_51e9b0;
    if (bVar1 != 0x22) {
      do {
        if (bVar1 < 0x21) goto LAB_00482a8a;
        bVar1 = pbVar3[1];
        pbVar3 = pbVar3 + 1;
      } while( true );
    }
    pbVar3 = DAT_51e9b0 + 1;
    bVar1 = *pbVar3;
    if (bVar1 != 0x22) {
      do {
        if (bVar1 == 0) break;
        iVar2 = FUN_004868e8(bVar1);
        if (iVar2 != 0) {
          pbVar3 = pbVar3 + 1;
        }
        pbVar3 = pbVar3 + 1;
        bVar1 = *pbVar3;
      } while (bVar1 != 0x22);
      if (*pbVar3 != 0x22) goto LAB_00482a8a;
    }
    do {
      pbVar3 = pbVar3 + 1;
LAB_00482a8a:
    } while ((*pbVar3 != 0) && (*pbVar3 < 0x21));
  }
  return pbVar3;
}

// ===== 0x482a94  FUN_00482a94  (199 байт)
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __setenvp
   
   Library: Visual Studio 2003 Release */

int __cdecl __setenvp(void)

{
  undefined4 *puVar1;
  size_t sVar2;
  uint *puVar3;
  uint *puVar4;
  int iVar5;
  
  if (DAT_51e9ac == 0) {
    ___initmbctable();
  }
  iVar5 = 0;
  puVar4 = DAT_51ba84;
  if (DAT_51ba84 != (uint *)0x0) {
    for (; (char)*puVar4 != '\0'; puVar4 = (uint *)((int)puVar4 + sVar2 + 1)) {
      if ((char)*puVar4 != '=') {
        iVar5 = iVar5 + 1;
      }
      sVar2 = _strlen((char *)puVar4);
    }
    puVar1 = _malloc(iVar5 * 4 + 4);
    puVar4 = DAT_51ba84;
    DAT_51bac0 = puVar1;
    if (puVar1 != (undefined4 *)0x0) {
      do {
        if ((char)*puVar4 == '\0') {
          _free(DAT_51ba84);
          DAT_51ba84 = (uint *)0x0;
          *puVar1 = 0;
          _DAT_51e9a0 = 1;
          return 0;
        }
        sVar2 = _strlen((char *)puVar4);
        if ((char)*puVar4 != '=') {
          puVar3 = _malloc(sVar2 + 1);
          *puVar1 = puVar3;
          if (puVar3 == (uint *)0x0) {
            _free(DAT_51bac0);
            DAT_51bac0 = (undefined4 *)0x0;
            return -1;
          }
          FUN_004818c0(puVar3,puVar4);
          puVar1 = puVar1 + 1;
        }
        puVar4 = (uint *)((int)puVar4 + sVar2 + 1);
      } while( true );
    }
  }
  return -1;
}

// ===== 0x482b5b  FUN_00482b5b  (364 байт)
void __thiscall FUN_00482b5b(void *this,undefined4 *param_1,int *param_2)

{
  bool bVar1;
  bool bVar2;
  byte *in_EAX;
  byte *pbVar3;
  byte *pbVar4;
  byte bVar5;
  uint uVar6;
  int *unaff_ESI;
  
  bVar1 = false;
  *unaff_ESI = 0;
  *param_2 = 1;
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = this;
    param_1 = param_1 + 1;
  }
  do {
    if (*in_EAX == 0x22) {
      bVar1 = !bVar1;
      pbVar3 = in_EAX + 1;
      bVar5 = 0x22;
    }
    else {
      *unaff_ESI = *unaff_ESI + 1;
      if (this != (byte *)0x0) {
        *(byte *)this = *in_EAX;
        this = (void *)((int)this + 1);
      }
      bVar5 = *in_EAX;
      pbVar3 = in_EAX + 1;
      if (((&DAT_51d621)[bVar5] & 4) != 0) {
        *unaff_ESI = *unaff_ESI + 1;
        if (this != (byte *)0x0) {
          *(byte *)this = *pbVar3;
          this = (void *)((int)this + 1);
        }
        pbVar3 = in_EAX + 2;
      }
      if (bVar5 == 0) {
        pbVar3 = pbVar3 + -1;
        goto LAB_00482bd4;
      }
    }
    in_EAX = pbVar3;
  } while ((bVar1) || ((bVar5 != 0x20 && (bVar5 != 9))));
  if (this != (byte *)0x0) {
    *(byte *)((int)this + -1) = 0;
  }
LAB_00482bd4:
  bVar1 = false;
  while (*pbVar3 != 0) {
    for (; (*pbVar3 == 0x20 || (*pbVar3 == 9)); pbVar3 = pbVar3 + 1) {
    }
    if (*pbVar3 == 0) break;
    if (param_1 != (undefined4 *)0x0) {
      *param_1 = this;
      param_1 = param_1 + 1;
    }
    *param_2 = *param_2 + 1;
    while( true ) {
      bVar2 = true;
      uVar6 = 0;
      for (; *pbVar3 == 0x5c; pbVar3 = pbVar3 + 1) {
        uVar6 = uVar6 + 1;
      }
      if (*pbVar3 == 0x22) {
        pbVar4 = pbVar3;
        if ((uVar6 & 1) == 0) {
          if ((!bVar1) || (pbVar4 = pbVar3 + 1, *pbVar4 != 0x22)) {
            bVar2 = false;
            pbVar4 = pbVar3;
          }
          bVar1 = !bVar1;
        }
        uVar6 = uVar6 >> 1;
        pbVar3 = pbVar4;
      }
      for (; uVar6 != 0; uVar6 = uVar6 - 1) {
        if (this != (byte *)0x0) {
          *(byte *)this = 0x5c;
          this = (void *)((int)this + 1);
        }
        *unaff_ESI = *unaff_ESI + 1;
      }
      bVar5 = *pbVar3;
      if ((bVar5 == 0) || ((!bVar1 && ((bVar5 == 0x20 || (bVar5 == 9)))))) break;
      if (bVar2) {
        if (this == (byte *)0x0) {
          if (((&DAT_51d621)[bVar5] & 4) != 0) {
            pbVar3 = pbVar3 + 1;
            *unaff_ESI = *unaff_ESI + 1;
          }
        }
        else {
          if (((&DAT_51d621)[bVar5] & 4) != 0) {
            *(byte *)this = bVar5;
            this = (void *)((int)this + 1);
            pbVar3 = pbVar3 + 1;
            *unaff_ESI = *unaff_ESI + 1;
          }
          *(byte *)this = *pbVar3;
          this = (void *)((int)this + 1);
        }
        *unaff_ESI = *unaff_ESI + 1;
      }
      pbVar3 = pbVar3 + 1;
    }
    if (this != (byte *)0x0) {
      *(byte *)this = 0;
      this = (void *)((int)this + 1);
    }
    *unaff_ESI = *unaff_ESI + 1;
  }
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = 0;
  }
  *param_2 = *param_2 + 1;
  return;
}

// ===== 0x482cc7  FUN_00482cc7  (162 байт)
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 __fastcall FUN_00482cc7(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int local_8;
  
  local_8 = param_1;
  if (DAT_51e9ac == 0) {
    ___initmbctable();
  }
  DAT_51bd4c = 0;
  GetModuleFileNameA((HMODULE)0x0,&DAT_51bc48,0x104);
  _DAT_51bad0 = &DAT_51bc48;
  FUN_00482b5b((void *)0x0,(undefined4 *)0x0,&local_8);
  iVar1 = local_8;
  puVar2 = _malloc(param_1 + local_8 * 4);
  if (puVar2 == (undefined4 *)0x0) {
    uVar3 = 0xffffffff;
  }
  else {
    FUN_00482b5b(puVar2 + iVar1,puVar2,&local_8);
    _DAT_51bab4 = local_8 + -1;
    uVar3 = 0;
    _DAT_51bab8 = puVar2;
  }
  return uVar3;
}

// ===== 0x482d69  FUN_00482d69  (290 байт)
/* Library Function - Single Match
    ___crtGetEnvironmentStringsA
   
   Library: Visual Studio 2003 Release */

LPVOID __cdecl ___crtGetEnvironmentStringsA(void)

{
  char cVar1;
  WCHAR WVar2;
  DWORD DVar3;
  WCHAR *pWVar4;
  int iVar6;
  size_t _Size;
  LPSTR lpMultiByteStr;
  LPCH _Src;
  char *pcVar7;
  void *_Dst;
  LPWCH lpWideCharStr;
  LPSTR local_8;
  WCHAR *pWVar5;
  char *pcVar8;
  
  lpWideCharStr = (LPWCH)0x0;
  if (DAT_51bd50 == 0) {
    lpWideCharStr = GetEnvironmentStringsW();
    if (lpWideCharStr != (LPWCH)0x0) {
      DAT_51bd50 = 1;
      goto LAB_00482db7;
    }
    DVar3 = GetLastError();
    if (DVar3 == 0x78) {
      DAT_51bd50 = 2;
    }
  }
  if (DAT_51bd50 != 1) {
    if ((DAT_51bd50 != 2) && (DAT_51bd50 != 0)) {
      return (LPVOID)0x0;
    }
    _Src = GetEnvironmentStrings();
    if (_Src == (LPCH)0x0) {
      return (LPVOID)0x0;
    }
    cVar1 = *_Src;
    pcVar7 = _Src;
    while (cVar1 != '\0') {
      do {
        pcVar8 = pcVar7;
        pcVar7 = pcVar8 + 1;
      } while (*pcVar7 != '\0');
      pcVar7 = pcVar8 + 2;
      cVar1 = *pcVar7;
    }
    _Dst = _malloc((size_t)(pcVar7 + (1 - (int)_Src)));
    if (_Dst == (void *)0x0) {
      _Dst = (void *)0x0;
    }
    else {
      _memcpy(_Dst,_Src,(size_t)(pcVar7 + (1 - (int)_Src)));
    }
    FreeEnvironmentStringsA(_Src);
    return _Dst;
  }
LAB_00482db7:
  if ((lpWideCharStr == (LPWCH)0x0) &&
     (lpWideCharStr = GetEnvironmentStringsW(), lpWideCharStr == (LPWCH)0x0)) {
    return (LPVOID)0x0;
  }
  WVar2 = *lpWideCharStr;
  pWVar4 = lpWideCharStr;
  while (WVar2 != L'\0') {
    do {
      pWVar5 = pWVar4;
      pWVar4 = pWVar5 + 1;
    } while (*pWVar4 != L'\0');
    pWVar4 = pWVar5 + 2;
    WVar2 = *pWVar4;
  }
  iVar6 = ((int)pWVar4 - (int)lpWideCharStr >> 1) + 1;
  _Size = WideCharToMultiByte(0,0,lpWideCharStr,iVar6,(LPSTR)0x0,0,(LPCSTR)0x0,(LPBOOL)0x0);
  local_8 = (LPSTR)0x0;
  if (((_Size != 0) && (lpMultiByteStr = _malloc(_Size), lpMultiByteStr != (LPSTR)0x0)) &&
     (iVar6 = WideCharToMultiByte(0,0,lpWideCharStr,iVar6,lpMultiByteStr,_Size,(LPCSTR)0x0,
                                  (LPBOOL)0x0), local_8 = lpMultiByteStr, iVar6 == 0)) {
    _free(lpMultiByteStr);
    local_8 = (LPSTR)0x0;
  }
  FreeEnvironmentStringsW(lpWideCharStr);
  return local_8;
}

// ===== 0x482e8b  FUN_00482e8b  (510 байт)
undefined4 FUN_00482e8b(void)

{
  int *piVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  DWORD DVar6;
  int iVar7;
  HANDLE hFile;
  int iVar8;
  uint uVar9;
  UINT *pUVar10;
  UINT UVar11;
  UINT UVar12;
  byte *local_48;
  _STARTUPINFOA local_44;
  
  puVar3 = _malloc(0x480);
  if (puVar3 == (undefined4 *)0x0) {
    uVar4 = 0xffffffff;
  }
  else {
    DAT_51e888 = 0x20;
    DAT_51e8a0 = puVar3;
    for (; puVar3 < DAT_51e8a0 + 0x120; puVar3 = puVar3 + 9) {
      *(undefined1 *)(puVar3 + 1) = 0;
      *puVar3 = 0xffffffff;
      puVar3[2] = 0;
      *(undefined1 *)((int)puVar3 + 5) = 10;
    }
    GetStartupInfoA(&local_44);
    if ((local_44.cbReserved2 != 0) && ((UINT *)local_44.lpReserved2 != (UINT *)0x0)) {
      UVar11 = *(UINT *)local_44.lpReserved2;
      pUVar10 = (UINT *)((int)local_44.lpReserved2 + 4);
      local_48 = (byte *)(UVar11 + (int)pUVar10);
      if (0x7ff < (int)UVar11) {
        UVar11 = 0x800;
      }
      UVar12 = UVar11;
      if ((int)DAT_51e888 < (int)UVar11) {
        puVar3 = &DAT_51e8a4;
        do {
          puVar5 = _malloc(0x480);
          UVar12 = DAT_51e888;
          if (puVar5 == (undefined4 *)0x0) break;
          DAT_51e888 = DAT_51e888 + 0x20;
          *puVar3 = puVar5;
          puVar2 = puVar5;
          for (; puVar5 < puVar2 + 0x120; puVar5 = puVar5 + 9) {
            *(undefined1 *)(puVar5 + 1) = 0;
            *puVar5 = 0xffffffff;
            puVar5[2] = 0;
            *(undefined1 *)((int)puVar5 + 5) = 10;
            puVar2 = (undefined4 *)*puVar3;
          }
          puVar3 = puVar3 + 1;
          UVar12 = UVar11;
        } while ((int)DAT_51e888 < (int)UVar11);
      }
      uVar9 = 0;
      if (0 < (int)UVar12) {
        do {
          if (((*(HANDLE *)local_48 != (HANDLE)0xffffffff) && ((*pUVar10 & 1) != 0)) &&
             (((*pUVar10 & 8) != 0 || (DVar6 = GetFileType(*(HANDLE *)local_48), DVar6 != 0)))) {
            puVar3 = (undefined4 *)((int)(&DAT_51e8a0)[(int)uVar9 >> 5] + (uVar9 & 0x1f) * 0x24);
            *puVar3 = *(undefined4 *)local_48;
            *(byte *)(puVar3 + 1) = (byte)*pUVar10;
            iVar7 = ___crtInitCritSecAndSpinCount(puVar3 + 3,4000);
            if (iVar7 == 0) {
              return 0xffffffff;
            }
            puVar3[2] = puVar3[2] + 1;
          }
          local_48 = local_48 + 4;
          uVar9 = uVar9 + 1;
          pUVar10 = (UINT *)((int)pUVar10 + 1);
        } while ((int)uVar9 < (int)UVar12);
      }
    }
    iVar7 = 0;
    do {
      piVar1 = DAT_51e8a0 + iVar7 * 9;
      if (*piVar1 == -1) {
        *(undefined1 *)(piVar1 + 1) = 0x81;
        if (iVar7 == 0) {
          DVar6 = 0xfffffff6;
        }
        else {
          DVar6 = 0xfffffff5 - (iVar7 != 1);
        }
        hFile = GetStdHandle(DVar6);
        if ((hFile == (HANDLE)0xffffffff) || (DVar6 = GetFileType(hFile), DVar6 == 0)) {
          *(byte *)(piVar1 + 1) = *(byte *)(piVar1 + 1) | 0x40;
        }
        else {
          *piVar1 = (int)hFile;
          if ((DVar6 & 0xff) == 2) {
            *(byte *)(piVar1 + 1) = *(byte *)(piVar1 + 1) | 0x40;
          }
          else if ((DVar6 & 0xff) == 3) {
            *(byte *)(piVar1 + 1) = *(byte *)(piVar1 + 1) | 8;
          }
          iVar8 = ___crtInitCritSecAndSpinCount(piVar1 + 3,4000);
          if (iVar8 == 0) {
            return 0xffffffff;
          }
          piVar1[2] = piVar1[2] + 1;
        }
      }
      else {
        *(byte *)(piVar1 + 1) = *(byte *)(piVar1 + 1) | 0x80;
      }
      iVar7 = iVar7 + 1;
    } while (iVar7 < 3);
    SetHandleCount(DAT_51e888);
    uVar4 = 0;
  }
  return uVar4;
}

// ===== 0x483089  FUN_00483089  (61 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */

void FUN_00483089(void)

{
  undefined4 *local_20;
  
  for (local_20 = &DAT_4e9108; local_20 < &DAT_4e9108; local_20 = local_20 + 1) {
    if ((code *)*local_20 != (code *)0x0) {
      (*(code *)*local_20)();
    }
  }
  return;
}

// ===== 0x483111  FUN_00483111  (26 байт)
/* Library Function - Single Match
    ___heap_select
   
   Library: Visual Studio 2003 Release */

undefined4 ___heap_select(void)

{
  if ((DAT_51baa0 == 2) && (4 < DAT_51baac)) {
    return 1;
  }
  return 3;
}

// ===== 0x48312b  FUN_0048312b  (81 байт)
/* Library Function - Single Match
    __heap_init
   
   Library: Visual Studio 2003 Release */

int __cdecl __heap_init(void)

{
  int iVar1;
  int in_stack_00000004;
  
  DAT_51e880 = HeapCreate((uint)(in_stack_00000004 == 0),0x1000,0);
  if (DAT_51e880 == (HANDLE)0x0) {
    return 0;
  }
  DAT_51e884 = ___heap_select();
  if ((DAT_51e884 == 3) && (iVar1 = ___sbh_heap_init(0x3f8), iVar1 == 0)) {
    HeapDestroy(DAT_51e880);
    return 0;
  }
  return 1;
}

// ===== 0x483180  FUN_00483180  (61 байт)
/* WARNING: This is an inlined function */
/* WARNING: Unable to track spacebase fully for stack */
/* Library Function - Single Match
    __chkstk
   
   Libraries: Visual Studio 2003 Debug, Visual Studio 2003 Release */

void __chkstk(void)

{
  uint in_EAX;
  undefined1 *puVar1;
  undefined4 unaff_retaddr;
  
  if (in_EAX < 0x1000) {
    *(undefined4 *)(&stack0x00000000 + -in_EAX) = unaff_retaddr;
    return;
  }
  puVar1 = &stack0x00000004;
  do {
    puVar1 = puVar1 + -0x1000;
    in_EAX = in_EAX - 0x1000;
  } while (0xfff < in_EAX);
  *(undefined4 *)(puVar1 + (-4 - in_EAX)) = unaff_retaddr;
  return;
}

// ===== 0x4831bd  FUN_004831bd  (79 байт)
/* Library Function - Single Match
    int __cdecl TypeMatch(struct _s_HandlerType const *,struct _s_CatchableType const *,struct
   _s_ThrowInfo const *)
   
   Library: Visual Studio 2003 Release */

int __cdecl TypeMatch(_s_HandlerType *param_1,_s_CatchableType *param_2,_s_ThrowInfo *param_3)

{
  int iVar1;
  byte *unaff_ESI;
  byte *unaff_EDI;
  
  iVar1 = *(int *)(unaff_ESI + 4);
  if ((iVar1 != 0) && (*(char *)(iVar1 + 8) != '\0')) {
    if ((iVar1 != *(int *)(unaff_EDI + 4)) &&
       (iVar1 = _strcmp((char *)(iVar1 + 8),(char *)(*(int *)(unaff_EDI + 4) + 8)), iVar1 != 0)) {
      return 0;
    }
    if (((((*unaff_EDI & 2) != 0) && ((*unaff_ESI & 8) == 0)) ||
        (((param_1->adjectives & 1) != 0 && ((*unaff_ESI & 1) == 0)))) ||
       (((param_1->adjectives & 2) != 0 && ((*unaff_ESI & 2) == 0)))) {
      return 0;
    }
  }
  return 1;
}

// ===== 0x48322a  FUN_0048322a  (148 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    ___FrameUnwindToState
   
   Library: Visual Studio 2003 Release */

void __cdecl ___FrameUnwindToState(int param_1,undefined4 param_2,int param_3,int param_4)

{
  _ptiddata p_Var1;
  int iVar2;
  int *piVar3;
  int iVar4;
  
  iVar4 = *(int *)(param_1 + 8);
  p_Var1 = __getptd();
  p_Var1->_translator = (void *)((int)p_Var1->_translator + 1);
  while (iVar4 != param_4) {
    if ((iVar4 < 0) || (*(int *)(param_3 + 4) <= iVar4)) {
      _inconsistency();
    }
    iVar2 = iVar4 * 8;
    piVar3 = (int *)(*(int *)(param_3 + 8) + iVar2);
    iVar4 = *piVar3;
    if (piVar3[1] != 0) {
      *(int *)(param_1 + 8) = iVar4;
      __CallSettingFrame_12(*(undefined4 *)(*(int *)(param_3 + 8) + 4 + iVar2),param_1,0x103);
    }
  }
  FUN_004832dd();
  if (iVar4 != param_4) {
    _inconsistency();
  }
  *(int *)(param_1 + 8) = iVar4;
  return;
}

// ===== 0x4832dd  FUN_004832dd  (27 байт)
void FUN_004832dd(void)

{
  _ptiddata p_Var1;
  
  p_Var1 = __getptd();
  if (0 < (int)p_Var1->_translator) {
    p_Var1 = __getptd();
    p_Var1->_translator = (void *)((int)p_Var1->_translator + -1);
  }
  return;
}

// ===== 0x4832f8  FUN_004832f8  (52 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    ___DestructExceptionObject
   
   Library: Visual Studio 2003 Release */

void __cdecl ___DestructExceptionObject(int param_1)

{
  undefined *UNRECOVERED_JUMPTABLE;
  
  if ((param_1 != 0) &&
     (UNRECOVERED_JUMPTABLE = *(undefined **)(*(int *)(param_1 + 0x1c) + 4),
     UNRECOVERED_JUMPTABLE != (undefined *)0x0)) {
    FID_conflict__CallMemberFunction1(*(undefined4 *)(param_1 + 0x18),UNRECOVERED_JUMPTABLE);
  }
  return;
}

// ===== 0x48333d  FUN_0048333d  (29 байт)
int __fastcall FUN_0048333d(int *param_1)

{
  int iVar1;
  int in_EAX;
  int iVar2;
  
  iVar1 = param_1[1];
  iVar2 = *param_1 + in_EAX;
  if (-1 < iVar1) {
    iVar2 = iVar2 + *(int *)(*(int *)(iVar1 + in_EAX) + param_1[2]) + iVar1;
  }
  return iVar2;
}

// ===== 0x48335a  FUN_0048335a  (151 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */

undefined4 __thiscall
FUN_0048335a(void *this,void *param_1,int param_2,void *param_3,undefined4 param_4,int param_5,
            int param_6)

{
  _ptiddata p_Var1;
  undefined4 local_30 [2];
  undefined4 local_28;
  undefined4 local_24;
  void *local_20;
  undefined4 uStack_c;
  undefined *local_8;
  
  local_8 = &DAT_4e67b0;
  uStack_c = 0x483366;
  local_24 = 0;
  local_28 = *(undefined4 *)(param_2 + -4);
  local_20 = this;
  FUN_004804be(local_30,*(undefined4 *)((int)param_1 + 0x18));
  __getptd();
  __getptd();
  p_Var1 = __getptd();
  p_Var1->_terminate = param_1;
  p_Var1 = __getptd();
  p_Var1->_unexpected = param_3;
  local_8 = (undefined *)0x1;
  local_20 = (void *)FUN_00480553(param_2,param_4,this,param_5,param_6);
  local_8 = (undefined *)0xffffffff;
  FUN_0048349d();
  return local_20;
}

// ===== 0x48349d  FUN_0048349d  (100 байт)
void FUN_0048349d(void)

{
  _ptiddata p_Var1;
  int iVar2;
  int unaff_EBP;
  int *unaff_ESI;
  int unaff_EDI;
  
  *(undefined4 *)(unaff_EDI + -4) = *(undefined4 *)(unaff_EBP + -0x24);
  _FindAndUnlinkFrame(*(FrameInfo **)(unaff_EBP + -0x30));
  p_Var1 = __getptd();
  p_Var1->_terminate = *(void **)(unaff_EBP + -0x34);
  p_Var1 = __getptd();
  p_Var1->_unexpected = *(void **)(unaff_EBP + -0x38);
  if ((((*unaff_ESI == -0x1f928c9d) && (unaff_ESI[4] == 3)) && (unaff_ESI[5] == 0x19930520)) &&
     ((*(int *)(unaff_EBP + -0x20) == 0 && (*(int *)(unaff_EBP + -0x1c) != 0)))) {
    iVar2 = FUN_004804e6(unaff_ESI[6]);
    if (iVar2 != 0) {
      __abnormal_termination();
      ___DestructExceptionObject((int)unaff_ESI);
    }
  }
  return;
}

// ===== 0x483501  FUN_00483501  (368 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    void __cdecl BuildCatchObject(struct EHExceptionRecord *,void *,struct _s_HandlerType const
   *,struct _s_CatchableType const *)
   
   Library: Visual Studio 2003 Release */

void __cdecl
BuildCatchObject(EHExceptionRecord *param_1,void *param_2,_s_HandlerType *param_3,
                _s_CatchableType *param_4)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  int iVar2;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined3 extraout_var_03;
  undefined3 extraout_var_04;
  void *pvVar3;
  undefined3 extraout_var_05;
  undefined3 extraout_var_06;
  byte *in_ECX;
  int *in_EDX;
  size_t _Size;
  
  if (*(int *)((int)param_2 + 4) == 0) {
    return;
  }
  if (*(char *)(*(int *)((int)param_2 + 4) + 8) == '\0') {
    return;
  }
  if ((*(int *)((int)param_2 + 8) == 0) && ((*(byte *)((int)param_2 + 3) & 0x80) == 0)) {
    return;
  }
  if (-1 < (int)*(uint *)param_2) {
    in_EDX = (int *)(*(int *)((int)param_2 + 8) + 0xc + (int)in_EDX);
  }
  pvVar3 = *(void **)(param_1 + 0x18);
  if ((*(uint *)param_2 & 8) == 0) {
    if ((*in_ECX & 1) == 0) {
      if (*(int *)(in_ECX + 0x18) == 0) {
        bVar1 = FID_conflict__ValidateRead(pvVar3,1);
        if ((CONCAT31(extraout_var_03,bVar1) != 0) &&
           (bVar1 = FID_conflict__ValidateRead(in_EDX,1), CONCAT31(extraout_var_04,bVar1) != 0)) {
          _Size = *(size_t *)(in_ECX + 0x14);
          pvVar3 = (void *)FUN_0048333d((int *)(in_ECX + 8));
          _memmove(in_EDX,pvVar3,_Size);
          return;
        }
      }
      else {
        bVar1 = FID_conflict__ValidateRead(pvVar3,1);
        if (((CONCAT31(extraout_var_05,bVar1) != 0) &&
            (bVar1 = FID_conflict__ValidateRead(in_EDX,1), CONCAT31(extraout_var_06,bVar1) != 0)) &&
           (iVar2 = _ValidateExecute(*(_func_int **)(in_ECX + 0x18)), iVar2 != 0)) {
          if ((*in_ECX & 4) != 0) {
            FUN_0048333d((int *)(in_ECX + 8));
            FID_conflict__CallMemberFunction1(in_EDX,*(undefined **)(in_ECX + 0x18));
            return;
          }
          FUN_0048333d((int *)(in_ECX + 8));
          FID_conflict__CallMemberFunction1(in_EDX,*(undefined **)(in_ECX + 0x18));
          return;
        }
      }
    }
    else {
      bVar1 = FID_conflict__ValidateRead(pvVar3,1);
      if ((CONCAT31(extraout_var_01,bVar1) != 0) &&
         (bVar1 = FID_conflict__ValidateRead(in_EDX,1), CONCAT31(extraout_var_02,bVar1) != 0)) {
        _memmove(in_EDX,*(void **)(param_1 + 0x18),*(size_t *)(in_ECX + 0x14));
        if (*(int *)(in_ECX + 0x14) != 4) {
          return;
        }
        if (*in_EDX == 0) {
          return;
        }
        goto LAB_0048357a;
      }
    }
  }
  else {
    bVar1 = FID_conflict__ValidateRead(pvVar3,1);
    if ((CONCAT31(extraout_var,bVar1) != 0) &&
       (bVar1 = FID_conflict__ValidateRead(in_EDX,1), CONCAT31(extraout_var_00,bVar1) != 0)) {
      *in_EDX = *(int *)(param_1 + 0x18);
LAB_0048357a:
      iVar2 = FUN_0048333d((int *)(in_ECX + 8));
      *in_EDX = iVar2;
      return;
    }
  }
  _inconsistency();
  return;
}

// ===== 0x48367d  FUN_0048367d  (103 байт)
/* Library Function - Single Match
    void __cdecl CatchIt(struct EHExceptionRecord *,struct EHRegistrationNode *,struct _CONTEXT
   *,void *,struct _s_FuncInfo const *,struct _s_HandlerType const *,struct _s_CatchableType const
   *,struct _s_TryBlockMapEntry const *,int,struct EHRegistrationNode *,unsigned char)
   
   Library: Visual Studio 2003 Release */

void __cdecl
CatchIt(EHExceptionRecord *param_1,EHRegistrationNode *param_2,_CONTEXT *param_3,void *param_4,
       _s_FuncInfo *param_5,_s_HandlerType *param_6,_s_CatchableType *param_7,
       _s_TryBlockMapEntry *param_8,int param_9,EHRegistrationNode *param_10,uchar param_11)

{
  void *pvVar1;
  int in_ECX;
  void *unaff_EBX;
  _s_HandlerType *unaff_EBP;
  _s_HandlerType *unaff_ESI;
  int *unaff_EDI;
  _s_CatchableType *unaff_retaddr;
  
  if (in_ECX != 0) {
    BuildCatchObject(param_1,unaff_EBX,unaff_EBP,unaff_retaddr);
  }
  if (param_6 == (_s_HandlerType *)0x0) {
    param_6 = unaff_ESI;
  }
  _UnwindNestedFrames((EHRegistrationNode *)param_6,param_1);
  ___FrameUnwindToState((int)unaff_ESI,param_3,(int)param_4,*unaff_EDI);
  unaff_ESI->dispCatchObj = unaff_EDI[1] + 1;
  pvVar1 = (void *)FUN_0048335a(*(void **)((int)unaff_EBX + 0xc),param_1,(int)unaff_ESI,param_2,
                                param_4,(int)param_5,0x100);
  if (pvVar1 != (void *)0x0) {
    _JumpToContinuation(pvVar1,(EHRegistrationNode *)unaff_ESI);
  }
  return;
}

// ===== 0x4836e4  FUN_004836e4  (192 байт)
void __cdecl
FUN_004836e4(EHExceptionRecord *param_1,undefined4 param_2,EHRegistrationNode *param_3,
            _CONTEXT *param_4,_s_FuncInfo *param_5,int param_6,_s_FuncInfo *param_7,
            _s_HandlerType *param_8)

{
  TypeDescriptor *pTVar1;
  _ptiddata p_Var2;
  int iVar3;
  _s_TryBlockMapEntry *p_Var4;
  _s_TryBlockMapEntry *unaff_EBX;
  EHRegistrationNode *unaff_ESI;
  int unaff_EDI;
  uint extraout_var;
  uint uVar5;
  uint local_8;
  
  if ((*(int *)param_1 != -0x7ffffffd) &&
     (((p_Var2 = __getptd(), uVar5 = extraout_var, p_Var2->_NLG_dwCode == 0 ||
       (iVar3 = FUN_004805a4((undefined4 *)param_1,param_2,param_3,param_4,param_5,param_7,param_8),
       iVar3 == 0)) &&
      (p_Var4 = _GetRangeOfTrysToCheck
                          (param_5,(int)param_7,param_6,&local_8,(uint *)&stack0xfffffff4),
      local_8 < uVar5)))) {
    do {
      if (((p_Var4->tryLow <= param_6) && (param_6 <= p_Var4->tryHigh)) &&
         ((pTVar1 = p_Var4->pHandlerArray[p_Var4->nCatches + -1].pType,
          pTVar1 == (TypeDescriptor *)0x0 || (*(char *)&pTVar1[1].pVFTable == '\0')))) {
        CatchIt(param_1,param_3,param_4,param_5,param_7,param_8,(_s_CatchableType *)0x1,unaff_EBX,
                unaff_EDI,unaff_ESI,(uchar)uVar5);
      }
      local_8 = local_8 + 1;
      p_Var4 = p_Var4 + 1;
    } while (local_8 < uVar5);
  }
  return;
}

// ===== 0x4837a4  FUN_004837a4  (482 байт)
void __cdecl
FUN_004837a4(EHExceptionRecord *param_1,int param_2,EHRegistrationNode *param_3,_CONTEXT *param_4,
            _s_FuncInfo *param_5,char param_6,_s_FuncInfo *param_7,_s_HandlerType *param_8)

{
  bool bVar1;
  _ptiddata p_Var2;
  undefined3 extraout_var;
  _s_TryBlockMapEntry *p_Var3;
  int iVar4;
  EHRegistrationNode *unaff_EBX;
  _s_ThrowInfo *unaff_ESI;
  _s_TryBlockMapEntry *unaff_EDI;
  uchar uVar5;
  uint local_24;
  _s_CatchableType *local_20;
  int local_1c;
  int local_18;
  int local_14;
  int *local_10;
  uint local_c;
  _s_TryBlockMapEntry *local_8;
  
  local_1c = *(int *)(param_2 + 8);
  local_20 = (_s_CatchableType *)((uint)local_20 & 0xffffff00);
  if ((local_1c < -1) || (param_5->maxState <= local_1c)) {
    _inconsistency();
  }
  if (*(int *)param_1 == -0x1f928c9d) {
    if (((*(int *)(param_1 + 0x10) == 3) && (*(int *)(param_1 + 0x14) == 0x19930520)) &&
       (*(int *)(param_1 + 0x1c) == 0)) {
      p_Var2 = __getptd();
      if (p_Var2->_terminate == (void *)0x0) {
        return;
      }
      p_Var2 = __getptd();
      param_1 = p_Var2->_terminate;
      p_Var2 = __getptd();
      param_3 = p_Var2->_unexpected;
      local_20 = (_s_CatchableType *)CONCAT31(local_20._1_3_,1);
      bVar1 = FID_conflict__ValidateRead(param_1,1);
      if (CONCAT31(extraout_var,bVar1) == 0) {
        _inconsistency();
      }
      if (*(int *)param_1 != -0x1f928c9d) goto LAB_0048395b;
      if (((*(int *)(param_1 + 0x10) == 3) && (*(int *)(param_1 + 0x14) == 0x19930520)) &&
         (*(int *)(param_1 + 0x1c) == 0)) {
        _inconsistency();
      }
    }
    iVar4 = local_1c;
    if (((*(int *)param_1 == -0x1f928c9d) && (*(int *)(param_1 + 0x10) == 3)) &&
       (*(int *)(param_1 + 0x14) == 0x19930520)) {
      p_Var3 = _GetRangeOfTrysToCheck(param_5,(int)param_7,local_1c,&local_c,&local_24);
      local_8 = p_Var3;
      if (local_c < local_24) {
        do {
          if ((p_Var3->tryLow <= iVar4) && (iVar4 <= p_Var3->tryHigh)) {
            local_8 = p_Var3;
            for (local_18 = p_Var3->nCatches; 0 < local_18; local_18 = local_18 + -1) {
              local_10 = *(int **)(*(int *)(param_1 + 0x1c) + 0xc);
              for (local_14 = *local_10; local_10 = local_10 + 1, 0 < local_14;
                  local_14 = local_14 + -1) {
                uVar5 = (uchar)*local_10;
                iVar4 = TypeMatch(*(_s_HandlerType **)(param_1 + 0x1c),(_s_CatchableType *)unaff_EDI
                                  ,unaff_ESI);
                p_Var3 = local_8;
                if (iVar4 != 0) {
                  CatchIt(param_1,param_3,param_4,param_5,param_7,param_8,local_20,unaff_EDI,
                          (int)unaff_ESI,unaff_EBX,uVar5);
                  goto LAB_0048392e;
                }
              }
            }
          }
LAB_0048392e:
          local_c = local_c + 1;
          p_Var3 = p_Var3 + 1;
          iVar4 = local_1c;
          local_8 = p_Var3;
        } while (local_c < local_24);
      }
      if (param_6 == '\0') {
        return;
      }
      ___DestructExceptionObject((int)param_1);
      return;
    }
  }
LAB_0048395b:
  if (param_6 == '\0') {
    FUN_004836e4(param_1,param_2,param_3,param_4,param_5,local_1c,param_7,param_8);
    return;
  }
  terminate();
  return;
}

// ===== 0x483986  FUN_00483986  (162 байт)
/* Library Function - Single Match
    ___InternalCxxFrameHandler
   
   Library: Visual Studio 2003 Release */

undefined4 __cdecl
___InternalCxxFrameHandler
          (EHExceptionRecord *param_1,int param_2,EHRegistrationNode *param_3,_CONTEXT *param_4,
          _s_FuncInfo *param_5,_s_FuncInfo *param_6,_s_HandlerType *param_7,char param_8)

{
  undefined4 uVar1;
  
  if ((param_5->magicNumber_and_bbtFlags & 0x1fffffff) != 0x19930520) {
    _inconsistency();
  }
  if (((byte)param_1[4] & 0x66) == 0) {
    if (param_5->nTryBlocks != 0) {
      if (((*(int *)param_1 == -0x1f928c9d) && (0x19930520 < *(uint *)(param_1 + 0x14))) &&
         (*(code **)(*(int *)(param_1 + 0x1c) + 8) != (code *)0x0)) {
        uVar1 = (**(code **)(*(int *)(param_1 + 0x1c) + 8))
                          (param_1,param_2,param_3,param_4,param_5,param_6,param_7,param_8);
        return uVar1;
      }
      FUN_004837a4(param_1,param_2,param_3,param_4,param_5,param_8,param_6,param_7);
    }
  }
  else if ((param_5->maxState != 0) && (param_6 == (_s_FuncInfo *)0x0)) {
    ___FrameUnwindToState(param_2,param_4,(int)param_5,-1);
  }
  return 1;
}

// ===== 0x483a30  FUN_00483a30  (76 байт)
/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* Library Function - Single Match
    __CallSettingFrame@12
   
   Library: Visual Studio 2003 Release */

void __CallSettingFrame_12(undefined4 param_1,undefined4 param_2,int param_3)

{
  code *pcVar1;
  
  pcVar1 = (code *)__NLG_Notify1(param_3);
  (*pcVar1)();
  if (param_3 == 0x100) {
    param_3 = 2;
  }
  __NLG_Notify1(param_3);
  return;
}

// ===== 0x483a7c  FUN_00483a7c  (70 байт)
int FUN_00483a7c(int *param_1)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)*param_1;
  if (((*piVar1 == -0x1f928c9d) && (piVar1[4] == 3)) && (piVar1[5] == 0x19930520)) {
    terminate();
  }
  if ((DAT_51bd54 != (_func_int *)0x0) && (iVar2 = _ValidateExecute(DAT_51bd54), iVar2 != 0)) {
    iVar2 = (*DAT_51bd54)(param_1);
    return iVar2;
  }
  return 0;
}

// ===== 0x483ad5  FUN_00483ad5  (13 байт)
void FUN_00483ad5(void)

{
  SetUnhandledExceptionFilter(DAT_51bd54);
  return;
}

// ===== 0x483ae2  FUN_00483ae2  (86 байт)
void FUN_00483ae2(void)

{
  DWORD DVar1;
  DWORD DVar2;
  DWORD DVar3;
  LARGE_INTEGER local_14;
  _FILETIME local_c;
  
  GetSystemTimeAsFileTime(&local_c);
  DVar1 = GetCurrentProcessId();
  DVar2 = GetCurrentThreadId();
  DVar3 = GetTickCount();
  QueryPerformanceCounter(&local_14);
  DAT_512dfc = local_c.dwHighDateTime ^ local_c.dwLowDateTime ^ DVar1 ^ DVar2 ^ DVar3 ^
                 local_14.s.HighPart ^ local_14.s.LowPart;
  if (DAT_512dfc == 0) {
    DAT_512dfc = 0xbb40e64e;
  }
  return;
}

// ===== 0x483b38  FUN_00483b38  (320 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

void FUN_00483b38(int param_1)

{
  DWORD DVar1;
  size_t sVar2;
  uint *_Dest;
  char *pcVar3;
  uint unaff_retaddr;
  uint local_12c [65];
  undefined1 local_28;
  uint *local_24;
  uint local_20;
  undefined1 *local_1c;
  undefined4 uStack_c;
  undefined *local_8;
  
  local_8 = &DAT_4e6978;
  uStack_c = 0x483b47;
  local_20 = DAT_512dfc ^ unaff_retaddr;
  if (DAT_51bd58 == (code *)0x0) {
    if (param_1 == 1) {
      pcVar3 = "Buffer overrun detected!";
      local_24 = (uint *)0x4e67e0;
    }
    else {
      pcVar3 = "Unknown security failure detected!";
      local_24 = (uint *)0x4e68a0;
    }
    local_28 = 0;
    DVar1 = GetModuleFileNameA((HMODULE)0x0,(LPSTR)local_12c,0x104);
    if (DVar1 == 0) {
      FUN_004818c0(local_12c,(uint *)"<program name unknown>");
    }
    _Dest = local_12c;
    sVar2 = _strlen((char *)local_12c);
    if (0x3c < sVar2 + 0xb) {
      sVar2 = _strlen((char *)local_12c);
      _Dest = (uint *)(&stack0xfffffea3 + sVar2);
      _strncpy((char *)_Dest,"...",3);
    }
    _strlen((char *)_Dest);
    local_1c = &stack0xfffffec8;
    FUN_004818c0((uint *)&stack0xfffffec8,(uint *)pcVar3);
    FUN_004818d0((uint *)&stack0xfffffec8,(uint *)&DAT_4e6728);
    FUN_004818d0((uint *)&stack0xfffffec8,(uint *)"Program: ");
    FUN_004818d0((uint *)&stack0xfffffec8,_Dest);
    FUN_004818d0((uint *)&stack0xfffffec8,(uint *)&DAT_4e6728);
    FUN_004818d0((uint *)&stack0xfffffec8,local_24);
    ___crtMessageBoxA(&stack0xfffffec8,"Microsoft Visual C++ Runtime Library",0x12010);
  }
  else {
    local_8 = (undefined *)0x0;
    (*DAT_51bd58)();
    local_8 = (undefined *)0xffffffff;
  }
                    /* WARNING: Subroutine does not return */
  __exit(3);
}

// ===== 0x483c82  FUN_00483c82  (28 байт)
/* Library Function - Single Match
    _strncnt
   
   Library: Visual Studio 2003 Release */

size_t __cdecl _strncnt(char *_String,size_t _Cnt)

{
  char *pcVar1;
  char *in_EAX;
  
  pcVar1 = _String;
  for (; (pcVar1 != (char *)0x0 && (*in_EAX != '\0')); in_EAX = in_EAX + 1) {
    pcVar1 = pcVar1 + -1;
  }
  return (size_t)(_String + (-1 - (int)(pcVar1 + -1)));
}

// ===== 0x483c9e  FUN_00483c9e  (854 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Unable to track spacebase fully for stack */
/* WARNING: This function may have set the stack pointer */

int __cdecl
FUN_00483c9e(LCID param_1,DWORD param_2,byte *param_3,char *param_4,byte *param_5,char *param_6,
            UINT param_7)

{
  byte *pbVar1;
  int iVar2;
  DWORD DVar3;
  BOOL BVar4;
  BYTE *pBVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  int iVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  int iVar11;
  UINT UVar12;
  UINT UVar13;
  undefined1 *puVar14;
  undefined1 *puVar15;
  undefined1 *puVar16;
  size_t unaff_EDI;
  byte *_Memory;
  uint unaff_retaddr;
  undefined4 uStackY_7c;
  byte *local_54;
  _cpinfo local_40;
  int local_2c;
  int local_28;
  int local_24;
  uint local_20;
  undefined1 *local_1c;
  undefined4 uStack_c;
  undefined *local_8;
  
  local_8 = &DAT_4e6988;
  uStack_c = 0x483caa;
  local_20 = DAT_512dfc ^ unaff_retaddr;
  _Memory = (byte *)0x0;
  if (DAT_51bd5c == 0) {
    uStackY_7c = 0x483cd3;
    iVar2 = CompareStringW(0,0,L"",1,L"",1);
    if (iVar2 == 0) {
      DVar3 = GetLastError();
      if (DVar3 == 0x78) {
        DAT_51bd5c = 2;
      }
    }
    else {
      DAT_51bd5c = 1;
    }
  }
  if (0 < (int)param_4) {
    param_4 = (char *)_strncnt(param_4,unaff_EDI);
  }
  if (0 < (int)param_6) {
    param_6 = (char *)_strncnt(param_6,unaff_EDI);
  }
  if ((DAT_51bd5c == 2) || (DAT_51bd5c == 0)) {
    local_54 = (byte *)0x0;
    if (param_1 == 0) {
      param_1 = DAT_51bd68;
    }
    UVar13 = param_7;
    if (param_7 == 0) {
      UVar13 = DAT_51bd78;
    }
    UVar12 = FUN_00486949(param_1);
    if (UVar12 != 0xffffffff) {
      pbVar1 = param_5;
      if (UVar12 == UVar13) {
LAB_00483fe4:
        param_5 = pbVar1;
        uStackY_7c = 0x483ffc;
        iVar2 = CompareStringA(param_1,param_2,(PCNZCH)param_3,(int)param_4,(PCNZCH)param_5,
                               (int)param_6);
        if (_Memory != (byte *)0x0) {
          _free(_Memory);
          _free(local_54);
          return iVar2;
        }
        return iVar2;
      }
      uStackY_7c = 0x483fad;
      _Memory = (byte *)FUN_00486992(UVar13,UVar12,(char *)param_3,(size_t *)&param_4,(LPSTR)0x0,0);
      if (_Memory != (byte *)0x0) {
        uStackY_7c = 0x483fc8;
        local_54 = (byte *)FUN_00486992(UVar13,UVar12,(char *)param_5,(size_t *)&param_6,(LPSTR)0x0,
                                        0);
        param_3 = _Memory;
        pbVar1 = local_54;
        if (local_54 != (byte *)0x0) goto LAB_00483fe4;
        _free(_Memory);
      }
    }
  }
  else if (DAT_51bd5c == 1) {
    local_24 = 0;
    local_28 = 0;
    local_2c = 0;
    if (param_7 == 0) {
      param_7 = DAT_51bd78;
    }
    if ((param_4 == (char *)0x0) || (param_6 == (char *)0x0)) {
      if (param_4 == param_6) {
        return 2;
      }
      if (1 < (int)param_6) {
        return 1;
      }
      if (1 < (int)param_4) {
        return 3;
      }
      BVar4 = GetCPInfo(param_7,&local_40);
      if (BVar4 == 0) {
        return 0;
      }
      if (0 < (int)param_4) {
        if (local_40.MaxCharSize < 2) {
          return 3;
        }
        pBVar5 = local_40.LeadByte;
        while( true ) {
          if (local_40.LeadByte[0] == 0) {
            return 3;
          }
          if (pBVar5[1] == 0) break;
          if ((*pBVar5 <= *param_3) && (*param_3 <= pBVar5[1])) {
            return 2;
          }
          pBVar5 = pBVar5 + 2;
          local_40.LeadByte[0] = *pBVar5;
        }
        return 3;
      }
      if (0 < (int)param_6) {
        if (local_40.MaxCharSize < 2) {
          return 1;
        }
        pBVar5 = local_40.LeadByte;
        if (local_40.LeadByte[0] != 0) {
          while( true ) {
            if (pBVar5[1] == 0) {
              return 1;
            }
            if ((*pBVar5 <= *param_5) && (*param_5 <= pBVar5[1])) break;
            pBVar5 = pBVar5 + 2;
            if (*pBVar5 == 0) {
              return 1;
            }
          }
          return 2;
        }
        return 1;
      }
    }
    uStackY_7c = 0x483e1d;
    iVar2 = MultiByteToWideChar(param_7,9,(LPCSTR)param_3,(int)param_4,(LPWSTR)0x0,0);
    if (iVar2 != 0) {
      puVar6 = (undefined1 *)(iVar2 * 2 + 3U & 0xfffffffc);
      iVar8 = -(int)puVar6;
      puVar7 = &stack0xffffffa0 + iVar8;
      local_1c = &stack0xffffffa0 + iVar8;
      local_8 = (undefined *)0xffffffff;
      if (&stack0xffffffa0 == puVar6) {
        *(int *)(&stack0xffffff9c + iVar8) = iVar2 * 2;
        *(undefined4 *)(&stack0xffffff98 + iVar8) = 0x483e75;
        puVar7 = _malloc(*(size_t *)(&stack0xffffff9c + iVar8));
        if (puVar7 == (undefined1 *)0x0) {
          return 0;
        }
        local_24 = 1;
      }
      *(int *)(&stack0xffffff9c + iVar8) = iVar2;
      *(undefined1 **)(&stack0xffffff98 + iVar8) = puVar7;
      *(char **)(&stack0xffffff94 + iVar8) = param_4;
      *(byte **)(&stack0xffffff90 + iVar8) = param_3;
      *(undefined4 *)(&stack0xffffff8c + iVar8) = 1;
      *(UINT *)(&stack0xffffff88 + iVar8) = param_7;
      puVar14 = (undefined1 *)((int)&uStackY_7c + iVar8);
      *(undefined4 *)((int)&uStackY_7c + iVar8) = 0x483e96;
      iVar8 = MultiByteToWideChar(*(UINT *)(&stack0xffffff88 + iVar8),
                                  *(DWORD *)(&stack0xffffff8c + iVar8),
                                  *(LPCSTR *)(&stack0xffffff90 + iVar8),
                                  *(int *)(&stack0xffffff94 + iVar8),
                                  *(LPWSTR *)(&stack0xffffff98 + iVar8),
                                  *(int *)(&stack0xffffff9c + iVar8));
      puVar6 = puVar14;
      if (iVar8 != 0) {
        *(undefined4 *)(puVar14 + -4) = 0;
        *(undefined4 *)(puVar14 + -8) = 0;
        *(char **)(puVar14 + -0xc) = param_6;
        *(byte **)(puVar14 + -0x10) = param_5;
        *(undefined4 *)(puVar14 + -0x14) = 9;
        *(UINT *)(puVar14 + -0x18) = param_7;
        puVar15 = puVar14 + -0x1c;
        *(undefined4 *)(puVar14 + -0x1c) = 0x483eb3;
        iVar8 = MultiByteToWideChar(*(UINT *)(puVar14 + -0x18),*(DWORD *)(puVar14 + -0x14),
                                    *(LPCSTR *)(puVar14 + -0x10),*(int *)(puVar14 + -0xc),
                                    *(LPWSTR *)(puVar14 + -8),*(int *)(puVar14 + -4));
        puVar6 = puVar15;
        if (iVar8 != 0) {
          puVar9 = (undefined1 *)(iVar8 * 2 + 3U & 0xfffffffc);
          *(undefined4 *)(puVar15 + -4) = 0x483ed5;
          iVar11 = -(int)puVar9;
          puVar10 = puVar15 + iVar11;
          puVar6 = puVar15 + iVar11;
          local_1c = puVar15 + iVar11;
          local_8 = (undefined *)0xffffffff;
          if (puVar15 == puVar9) {
            sRamfffffffc = iVar8 * 2;
            uRamfffffff8 = 0x483f08;
            puVar10 = _malloc(sRamfffffffc);
            if (puVar10 == (undefined1 *)0x0) goto LAB_00483f4f;
            local_28 = 1;
          }
          *(int *)(puVar15 + iVar11 + -4) = iVar8;
          *(undefined1 **)(puVar15 + iVar11 + -8) = puVar10;
          *(char **)(puVar15 + iVar11 + -0xc) = param_6;
          *(byte **)(puVar15 + iVar11 + -0x10) = param_5;
          *(undefined4 *)(puVar15 + iVar11 + -0x14) = 1;
          *(UINT *)(puVar15 + iVar11 + -0x18) = param_7;
          puVar16 = puVar15 + iVar11 + -0x1c;
          *(undefined4 *)(puVar15 + iVar11 + -0x1c) = 0x483f29;
          iVar11 = MultiByteToWideChar(*(UINT *)(puVar15 + iVar11 + -0x18),
                                       *(DWORD *)(puVar15 + iVar11 + -0x14),
                                       *(LPCSTR *)(puVar15 + iVar11 + -0x10),
                                       *(int *)(puVar15 + iVar11 + -0xc),
                                       *(LPWSTR *)(puVar15 + iVar11 + -8),
                                       *(int *)(puVar15 + iVar11 + -4));
          puVar6 = puVar16;
          if (iVar11 != 0) {
            *(int *)(puVar16 + -4) = iVar8;
            *(undefined1 **)(puVar16 + -8) = puVar10;
            *(int *)(puVar16 + -0xc) = iVar2;
            *(undefined1 **)(puVar16 + -0x10) = puVar7;
            *(DWORD *)(puVar16 + -0x14) = param_2;
            *(LCID *)(puVar16 + -0x18) = param_1;
            puVar6 = puVar16 + -0x1c;
            *(undefined4 *)(puVar16 + -0x1c) = 0x483f3f;
            local_2c = CompareStringW(*(LCID *)(puVar16 + -0x18),*(DWORD *)(puVar16 + -0x14),
                                      *(PCNZWCH *)(puVar16 + -0x10),*(int *)(puVar16 + -0xc),
                                      *(PCNZWCH *)(puVar16 + -8),*(int *)(puVar16 + -4));
          }
          if (local_28 != 0) {
            *(undefined1 **)(puVar6 + -4) = puVar10;
            *(undefined4 *)(puVar6 + -8) = 0x483f4e;
            _free(*(void **)(puVar6 + -4));
          }
        }
      }
LAB_00483f4f:
      if (local_24 != 0) {
        *(undefined1 **)(puVar6 + -4) = puVar7;
        *(undefined4 *)(puVar6 + -8) = 0x483f5d;
        _free(*(void **)(puVar6 + -4));
        return local_2c;
      }
      return local_2c;
    }
  }
  return 0;
}

// ===== 0x484046  FUN_00484046  (184 байт)
uint * __cdecl FUN_00484046(uint *param_1)

{
  uint uVar1;
  char cVar2;
  uint in_EAX;
  uint uVar3;
  uint uVar4;
  uint *puVar5;
  char cVar6;
  uint uVar7;
  
  cVar6 = (char)in_EAX;
  while (((uint)param_1 & 3) != 0) {
    uVar7 = *param_1;
    if ((char)uVar7 == cVar6) {
      return param_1;
    }
    param_1 = (uint *)((int)param_1 + 1);
    if ((char)uVar7 == '\0') {
      return (uint *)0x0;
    }
  }
  uVar7 = in_EAX | in_EAX << 8;
  while( true ) {
    while( true ) {
      uVar1 = *param_1;
      uVar4 = uVar1 ^ (uVar7 << 0x10 | uVar7);
      uVar3 = uVar1 ^ 0xffffffff ^ uVar1 + 0x7efefeff;
      puVar5 = param_1 + 1;
      if (((uVar4 ^ 0xffffffff ^ uVar4 + 0x7efefeff) & 0x81010100) != 0) break;
      param_1 = puVar5;
      if ((uVar3 & 0x81010100) != 0) {
        if ((uVar3 & 0x1010100) != 0) {
          return (uint *)0x0;
        }
        if ((uVar1 + 0x7efefeff & 0x80000000) == 0) {
          return (uint *)0x0;
        }
      }
    }
    uVar1 = *param_1;
    if ((char)uVar1 == cVar6) {
      return param_1;
    }
    if ((char)uVar1 == '\0') {
      return (uint *)0x0;
    }
    cVar2 = (char)(uVar1 >> 8);
    if (cVar2 == cVar6) {
      return (uint *)((int)param_1 + 1);
    }
    if (cVar2 == '\0') {
      return (uint *)0x0;
    }
    cVar2 = (char)(uVar1 >> 0x10);
    if (cVar2 == cVar6) {
      return (uint *)((int)param_1 + 2);
    }
    if (cVar2 == '\0') break;
    cVar2 = (char)(uVar1 >> 0x18);
    if (cVar2 == cVar6) {
      return (uint *)((int)param_1 + 3);
    }
    param_1 = puVar5;
    if (cVar2 == '\0') {
      return (uint *)0x0;
    }
  }
  return (uint *)0x0;
}

// ===== 0x4840fe  FUN_004840fe  (209 байт)
/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

BOOL FUN_004840fe(void)

{
  SIZE_T SVar1;
  BOOL BVar2;
  LPCVOID lpAddress;
  PVOID lpAddress_00;
  undefined4 uStack_5c;
  _SYSTEM_INFO local_4c;
  _MEMORY_BASIC_INFORMATION local_28;
  DWORD local_c;
  SIZE_T local_8;
  
  uStack_5c = 0x48410f;
  SVar1 = VirtualQuery(&uStack_5c,&local_28,0x1c);
  if (SVar1 != 0) {
    GetSystemInfo(&local_4c);
    lpAddress_00 = (PVOID)((~(local_4c.dwPageSize - 1) & (uint)&uStack_5c) - local_4c.dwPageSize);
    local_8 = local_4c.dwPageSize;
    if ((LPVOID)((-(uint)(DAT_51baa0 != 1) & 0xffff1000) + 0x11000 + (int)local_28.AllocationBase)
        <= lpAddress_00) {
      lpAddress = local_28.AllocationBase;
      if (DAT_51baa0 != 1) {
        do {
          SVar1 = VirtualQuery(lpAddress,&local_28,0x1c);
          if (SVar1 == 0) {
            return 0;
          }
          lpAddress = (LPCVOID)((int)lpAddress + local_28.RegionSize);
        } while ((local_28.State & 0x1000) == 0);
        if ((local_28.Protect._1_1_ & 1) != 0) {
          return 1;
        }
        if (lpAddress_00 < local_28.BaseAddress) {
          return 0;
        }
        VirtualAlloc(local_28.BaseAddress,local_8,0x1000,4);
        lpAddress_00 = local_28.BaseAddress;
      }
      BVar2 = VirtualProtect(lpAddress_00,local_8,(-(uint)(DAT_51baa0 != 1) & 0x103) + 1,&local_c)
      ;
      return BVar2;
    }
  }
  return 0;
}

// ===== 0x4841cf  FUN_004841cf  (886 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* WARNING: Unable to track spacebase fully for stack */
/* Library Function - Single Match
    ___crtLCMapStringA
   
   Library: Visual Studio 2003 Release */

int __cdecl
___crtLCMapStringA(_locale_t _Plocinfo,LPCWSTR _LocaleName,DWORD _DwMapFlag,LPCSTR _LpSrcStr,
                  int _CchSrc,LPSTR _LpDestStr,int _CchDest,int _Code_page,BOOL _BError)

{
  int iVar1;
  DWORD DVar2;
  int iVar3;
  undefined1 *puVar4;
  int iVar5;
  LPSTR pCVar6;
  LPCSTR pCVar7;
  undefined1 *puVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  undefined1 *puVar11;
  char *pcVar12;
  undefined4 uStackY_74;
  uint local_4c;
  size_t local_44;
  UINT local_40;
  int local_3c;
  LPSTR local_38;
  undefined1 *local_34;
  undefined1 *local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  undefined1 *local_1c;
  undefined4 uStack_c;
  undefined *local_8;
  
  local_8 = &DAT_4e69a0;
  uStack_c = 0x4841db;
  if (DAT_51bd80 == 0) {
    uStackY_74 = 0x4841fc;
    iVar1 = LCMapStringW(0,0x100,L"",1,(LPWSTR)0x0,0);
    if (iVar1 == 0) {
      DVar2 = GetLastError();
      if (DVar2 == 0x78) {
        DAT_51bd80 = 2;
      }
    }
    else {
      DAT_51bd80 = 1;
    }
  }
  pcVar12 = (char *)_DwMapFlag;
  pCVar7 = _LpSrcStr;
  if (0 < (int)_LpSrcStr) {
    do {
      pCVar7 = pCVar7 + -1;
      if (*pcVar12 == '\0') goto LAB_00484235;
      pcVar12 = pcVar12 + 1;
    } while (pCVar7 != (LPCSTR)0x0);
    pCVar7 = (LPCSTR)0xffffffff;
LAB_00484235:
    _LpSrcStr = _LpSrcStr + (-1 - (int)pCVar7);
  }
  if ((DAT_51bd80 != 2) && (DAT_51bd80 != 0)) {
    if (DAT_51bd80 == 1) {
      iVar1 = 0;
      local_20 = 0;
      local_24 = 0;
      local_28 = 0;
      if (_CchDest == 0) {
        _CchDest = DAT_51bd78;
      }
      uStackY_74 = 0x484295;
      iVar3 = MultiByteToWideChar(_CchDest,(uint)(_Code_page != 0) * 8 + 1,(LPCSTR)_DwMapFlag,
                                  (int)_LpSrcStr,(LPWSTR)0x0,0);
      local_2c = iVar3;
      if (iVar3 != 0) {
        puVar4 = (undefined1 *)(iVar3 * 2 + 3U & 0xfffffffc);
        iVar5 = -(int)puVar4;
        local_1c = &stack0xffffffa8 + iVar5;
        local_30 = &stack0xffffffa8 + iVar5;
        local_8 = (undefined *)0xffffffff;
        if (&stack0xffffffa8 == puVar4) {
          *(int *)(&stack0xffffffa4 + iVar5) = iVar3 * 2;
          *(undefined4 *)(&stack0xffffffa0 + iVar5) = 0x4842ee;
          local_30 = _malloc(*(size_t *)(&stack0xffffffa4 + iVar5));
          if (local_30 == (undefined1 *)0x0) {
            return 0;
          }
          local_24 = 1;
        }
        *(int *)(&stack0xffffffa4 + iVar5) = iVar3;
        *(undefined1 **)(&stack0xffffffa0 + iVar5) = local_30;
        *(LPCSTR *)(&stack0xffffff9c + iVar5) = _LpSrcStr;
        *(DWORD *)(&stack0xffffff98 + iVar5) = _DwMapFlag;
        *(undefined4 *)(&stack0xffffff94 + iVar5) = 1;
        *(int *)(&stack0xffffff90 + iVar5) = _CchDest;
        puVar8 = (undefined1 *)((int)&uStackY_74 + iVar5);
        *(undefined4 *)((int)&uStackY_74 + iVar5) = 0x484316;
        iVar5 = MultiByteToWideChar(*(UINT *)(&stack0xffffff90 + iVar5),
                                    *(DWORD *)(&stack0xffffff94 + iVar5),
                                    *(LPCSTR *)(&stack0xffffff98 + iVar5),
                                    *(int *)(&stack0xffffff9c + iVar5),
                                    *(LPWSTR *)(&stack0xffffffa0 + iVar5),
                                    *(int *)(&stack0xffffffa4 + iVar5));
        puVar4 = puVar8;
        if (iVar5 != 0) {
          *(undefined4 *)(puVar8 + -4) = 0;
          *(undefined4 *)(puVar8 + -8) = 0;
          *(int *)(puVar8 + -0xc) = iVar3;
          *(undefined1 **)(puVar8 + -0x10) = local_30;
          *(LPCWSTR *)(puVar8 + -0x14) = _LocaleName;
          *(_locale_t *)(puVar8 + -0x18) = _Plocinfo;
          puVar9 = puVar8 + -0x1c;
          *(undefined4 *)(puVar8 + -0x1c) = 0x484330;
          iVar1 = LCMapStringW(*(LCID *)(puVar8 + -0x18),*(DWORD *)(puVar8 + -0x14),
                               *(LPCWSTR *)(puVar8 + -0x10),*(int *)(puVar8 + -0xc),
                               *(LPWSTR *)(puVar8 + -8),*(int *)(puVar8 + -4));
          local_20 = iVar1;
          puVar4 = puVar9;
          if (iVar1 != 0) {
            if (((uint)_LocaleName & 0x400) == 0) {
              puVar4 = (undefined1 *)(iVar1 * 2 + 3U & 0xfffffffc);
              *(undefined4 *)(puVar9 + -4) = 0x484385;
              iVar5 = -(int)puVar4;
              local_1c = puVar9 + iVar5;
              local_34 = puVar9 + iVar5;
              local_8 = (undefined *)0xffffffff;
              if (puVar9 == puVar4) {
                *(int *)(puVar9 + iVar5 + -4) = iVar1 * 2;
                *(undefined4 *)(puVar9 + iVar5 + -8) = 0x4843bc;
                local_34 = _malloc(*(size_t *)(puVar9 + iVar5 + -4));
                puVar4 = puVar9 + iVar5;
                if (local_34 == (undefined1 *)0x0) goto LAB_00484404;
                local_28 = 1;
              }
              *(int *)(puVar9 + iVar5 + -4) = iVar1;
              *(undefined1 **)(puVar9 + iVar5 + -8) = local_34;
              *(int *)(puVar9 + iVar5 + -0xc) = iVar3;
              *(undefined1 **)(puVar9 + iVar5 + -0x10) = local_30;
              *(LPCWSTR *)(puVar9 + iVar5 + -0x14) = _LocaleName;
              *(_locale_t *)(puVar9 + iVar5 + -0x18) = _Plocinfo;
              puVar11 = puVar9 + iVar5 + -0x1c;
              *(undefined4 *)(puVar9 + iVar5 + -0x1c) = 0x4843df;
              iVar3 = LCMapStringW(*(LCID *)(puVar9 + iVar5 + -0x18),
                                   *(DWORD *)(puVar9 + iVar5 + -0x14),
                                   *(LPCWSTR *)(puVar9 + iVar5 + -0x10),
                                   *(int *)(puVar9 + iVar5 + -0xc),*(LPWSTR *)(puVar9 + iVar5 + -8),
                                   *(int *)(puVar9 + iVar5 + -4));
              puVar4 = puVar11;
              if (iVar3 != 0) {
                *(undefined4 *)(puVar11 + -4) = 0;
                *(undefined4 *)(puVar11 + -8) = 0;
                if (_LpDestStr == (LPSTR)0x0) {
                  *(undefined4 *)(puVar11 + -0xc) = 0;
                  *(undefined4 *)(puVar11 + -0x10) = 0;
                }
                else {
                  *(LPSTR *)(puVar11 + -0xc) = _LpDestStr;
                  *(int *)(puVar11 + -0x10) = _CchSrc;
                }
                *(int *)(puVar11 + -0x14) = iVar1;
                *(undefined1 **)(puVar11 + -0x18) = local_34;
                *(undefined4 *)(puVar11 + -0x1c) = 0;
                *(int *)(puVar11 + -0x20) = _CchDest;
                puVar4 = puVar11 + -0x24;
                *(undefined4 *)(puVar11 + -0x24) = 0x484402;
                iVar1 = WideCharToMultiByte(*(UINT *)(puVar11 + -0x20),*(DWORD *)(puVar11 + -0x1c),
                                            *(LPCWSTR *)(puVar11 + -0x18),*(int *)(puVar11 + -0x14),
                                            *(LPSTR *)(puVar11 + -0x10),*(int *)(puVar11 + -0xc),
                                            *(LPCSTR *)(puVar11 + -8),*(LPBOOL *)(puVar11 + -4));
              }
            }
            else if ((_LpDestStr != (LPSTR)0x0) && (iVar1 <= (int)_LpDestStr)) {
              *(LPSTR *)(puVar9 + -4) = _LpDestStr;
              *(int *)(puVar9 + -8) = _CchSrc;
              *(int *)(puVar9 + -0xc) = iVar3;
              *(undefined1 **)(puVar9 + -0x10) = local_30;
              *(LPCWSTR *)(puVar9 + -0x14) = _LocaleName;
              *(_locale_t *)(puVar9 + -0x18) = _Plocinfo;
              puVar10 = puVar9 + -0x1c;
              *(undefined4 *)(puVar9 + -0x1c) = 0x48436b;
              LCMapStringW(*(LCID *)(puVar9 + -0x18),*(DWORD *)(puVar9 + -0x14),
                           *(LPCWSTR *)(puVar9 + -0x10),*(int *)(puVar9 + -0xc),
                           *(LPWSTR *)(puVar9 + -8),*(int *)(puVar9 + -4));
              puVar4 = puVar10;
            }
          }
        }
LAB_00484404:
        if (local_28 != 0) {
          *(undefined1 **)(puVar4 + -4) = local_34;
          *(undefined4 *)(puVar4 + -8) = 0x484411;
          _free(*(void **)(puVar4 + -4));
        }
        if (local_24 != 0) {
          *(undefined1 **)(puVar4 + -4) = local_30;
          *(undefined4 *)(puVar4 + -8) = 0x48441f;
          _free(*(void **)(puVar4 + -4));
          return iVar1;
        }
        return iVar1;
      }
    }
    return 0;
  }
  local_38 = (LPSTR)0x0;
  pcVar12 = (char *)0x0;
  local_3c = 0;
  if (_Plocinfo == (_locale_t)0x0) {
    _Plocinfo = DAT_51bd68;
  }
  if (_CchDest == 0) {
    _CchDest = DAT_51bd78;
  }
  local_40 = FUN_00486949((LCID)_Plocinfo);
  if (local_40 == 0xffffffff) {
    return 0;
  }
  if (local_40 == _CchDest) {
    uStackY_74 = 0x484570;
    local_4c = LCMapStringA((LCID)_Plocinfo,(DWORD)_LocaleName,(LPCSTR)_DwMapFlag,(int)_LpSrcStr,
                            (LPSTR)_CchSrc,(int)_LpDestStr);
    goto LAB_00484572;
  }
  uStackY_74 = 0x48447c;
  local_38 = FUN_00486992(_CchDest,local_40,(char *)_DwMapFlag,(size_t *)&_LpSrcStr,(LPSTR)0x0,0);
  if (local_38 == (LPSTR)0x0) {
    return 0;
  }
  uStackY_74 = 0x484498;
  local_44 = LCMapStringA((LCID)_Plocinfo,(DWORD)_LocaleName,local_38,(int)_LpSrcStr,(LPSTR)0x0,0);
  if (local_44 != 0) {
    local_8 = (undefined *)0x0;
    local_1c = &stack0xffffffa8;
    pcVar12 = &stack0xffffffa8;
    _memset(&stack0xffffffa8,0,local_44);
    local_8 = (undefined *)0xffffffff;
    if (&stack0x00000000 == (undefined1 *)0x58) {
      pcVar12 = _malloc(local_44);
      if (pcVar12 != (char *)0x0) {
        _memset(pcVar12,0,local_44);
        local_3c = 1;
        goto LAB_00484503;
      }
    }
    else {
LAB_00484503:
      uStackY_74 = 0x484519;
      local_44 = LCMapStringA((LCID)_Plocinfo,(DWORD)_LocaleName,local_38,(int)_LpSrcStr,pcVar12,
                              local_44);
      if (local_44 != 0) {
        uStackY_74 = 0x48453a;
        pCVar6 = FUN_00486992(local_40,_CchDest,pcVar12,&local_44,(LPSTR)_CchSrc,(int)_LpDestStr);
        local_4c = (uint)(pCVar6 != (LPSTR)0x0);
        goto LAB_0048454a;
      }
    }
    local_4c = 0;
  }
LAB_0048454a:
  if (local_3c != 0) {
    _free(pcVar12);
  }
LAB_00484572:
  if (local_38 != (LPSTR)0x0) {
    _free(local_38);
    return local_4c;
  }
  return local_4c;
}

// ===== 0x48458b  FUN_0048458b  (60 байт)
/* Library Function - Single Match
    __forcdecpt
   
   Library: Visual Studio 2003 Release */

void __cdecl __forcdecpt(char *_Buf)

{
  char cVar1;
  char cVar2;
  int iVar3;
  bool bVar4;
  
  iVar3 = _tolower((int)*_Buf);
  bVar4 = iVar3 == 0x65;
  while (!bVar4) {
    _Buf = _Buf + 1;
    iVar3 = _isdigit((int)*_Buf);
    bVar4 = iVar3 == 0;
  }
  cVar2 = *_Buf;
  *_Buf = DAT_513764;
  do {
    _Buf = _Buf + 1;
    cVar1 = *_Buf;
    *_Buf = cVar2;
    cVar2 = cVar1;
  } while (*_Buf != '\0');
  return;
}

// ===== 0x48462c  FUN_0048462c  (62 байт)
/* Library Function - Single Match
    __fassign
   
   Library: Visual Studio 2003 Release */

void __cdecl __fassign(int flag,char *argument,char *number)

{
  _CRT_DOUBLE local_c;
  
  if (flag != 0) {
    FUN_00486fa9(&local_c,(byte *)number);
    *(undefined4 *)argument = local_c.x._0_4_;
    *(undefined4 *)(argument + 4) = local_c.x._4_4_;
    return;
  }
  FUN_00486fec((_CRT_DOUBLE *)&flag,(byte *)number);
  *(int *)argument = flag;
  return;
}

// ===== 0x48466a  FUN_0048466a  (29 байт)
/* Library Function - Single Match
    __shift
   
   Library: Visual Studio 2003 Release */

void __shift(void)

{
  char *in_EAX;
  size_t sVar1;
  int unaff_EDI;
  
  if (unaff_EDI != 0) {
    sVar1 = _strlen(in_EAX);
    _memmove(in_EAX + unaff_EDI,in_EAX,sVar1 + 1);
  }
  return;
}

// ===== 0x484687  FUN_00484687  (174 байт)
/* Library Function - Single Match
    __cftoe2
   
   Library: Visual Studio 2003 Release */

void __cdecl __cftoe2(int param_1,int param_2,char param_3)

{
  int *in_EAX;
  undefined1 *puVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  undefined1 *unaff_EBX;
  
  if (param_3 != '\0') {
    __shift();
  }
  if (*in_EAX == 0x2d) {
    *unaff_EBX = 0x2d;
    unaff_EBX = unaff_EBX + 1;
  }
  puVar1 = unaff_EBX;
  if (0 < param_1) {
    puVar1 = unaff_EBX + 1;
    *unaff_EBX = *puVar1;
    *puVar1 = DAT_513764;
  }
  puVar2 = FUN_004818c0((uint *)(puVar1 + param_1 + (uint)(param_3 == '\0')),(uint *)"e+000");
  if (param_2 != 0) {
    *(undefined1 *)puVar2 = 0x45;
  }
  if (*(char *)in_EAX[3] != '0') {
    iVar3 = in_EAX[1] + -1;
    if (iVar3 < 0) {
      iVar3 = -iVar3;
      *(undefined1 *)((int)puVar2 + 1) = 0x2d;
    }
    if (99 < iVar3) {
      iVar4 = iVar3 / 100;
      iVar3 = iVar3 % 100;
      *(char *)((int)puVar2 + 2) = *(char *)((int)puVar2 + 2) + (char)iVar4;
    }
    if (9 < iVar3) {
      iVar4 = iVar3 / 10;
      iVar3 = iVar3 % 10;
      *(char *)((int)puVar2 + 3) = *(char *)((int)puVar2 + 3) + (char)iVar4;
    }
    *(char *)(puVar2 + 1) = (char)puVar2[1] + (char)iVar3;
  }
  return;
}

// ===== 0x484735  FUN_00484735  (116 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

int __cdecl FUN_00484735(undefined4 *param_1,int param_2,int param_3,int param_4)

{
  uint unaff_retaddr;
  uint local_30 [6];
  int local_18 [4];
  uint local_8;
  
  local_8 = DAT_512dfc ^ unaff_retaddr;
  FUN_00487160(*param_1,param_1[1],local_18,local_30);
  FUN_0048702f((char *)((uint)(0 < param_3) + param_2 + (uint)(local_18[0] == 0x2d)),param_3 + 1,
               (int)local_18);
  __cftoe2(param_3,param_4,'\0');
  return param_2;
}

// ===== 0x4847a9  FUN_004847a9  (156 байт)
undefined1 * __cdecl FUN_004847a9(undefined1 *param_1,size_t param_2,char param_3)

{
  int iVar1;
  int iVar2;
  int *in_EAX;
  undefined1 *puVar3;
  size_t sVar4;
  
  iVar1 = in_EAX[1];
  if ((param_3 != '\0') && (iVar1 - 1U == param_2)) {
    iVar2 = *in_EAX;
    param_1[(uint)(iVar2 == 0x2d) + (iVar1 - 1U)] = 0x30;
    (param_1 + (uint)(iVar2 == 0x2d) + (iVar1 - 1U))[1] = 0;
  }
  puVar3 = param_1;
  if (*in_EAX == 0x2d) {
    *param_1 = 0x2d;
    puVar3 = param_1 + 1;
  }
  if (in_EAX[1] < 1) {
    __shift();
    *puVar3 = 0x30;
    puVar3 = puVar3 + 1;
  }
  else {
    puVar3 = puVar3 + in_EAX[1];
  }
  if (0 < (int)param_2) {
    __shift();
    *puVar3 = DAT_513764;
    if (in_EAX[1] < 0) {
      sVar4 = -in_EAX[1];
      if ((param_3 != '\0') || ((int)sVar4 <= (int)param_2)) {
        param_2 = sVar4;
      }
      __shift();
      _memset(puVar3 + 1,0x30,param_2);
    }
  }
  return param_1;
}

// ===== 0x484845  FUN_00484845  (104 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined1 * __cdecl FUN_00484845(undefined4 *param_1,undefined1 *param_2,size_t param_3)

{
  uint unaff_retaddr;
  uint local_30 [6];
  int local_18;
  int local_14;
  uint local_8;
  
  local_8 = DAT_512dfc ^ unaff_retaddr;
  FUN_00487160(*param_1,param_1[1],&local_18,local_30);
  FUN_0048702f(param_2 + (local_18 == 0x2d),local_14 + param_3,(int)&local_18);
  FUN_004847a9(param_2,param_3,'\0');
  return param_2;
}

// ===== 0x4848ad  FUN_004848ad  (160 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __cdecl FUN_004848ad(undefined4 *param_1,undefined1 *param_2,size_t param_3,int param_4)

{
  char *pcVar1;
  int iVar2;
  char *pcVar3;
  uint unaff_retaddr;
  uint local_30 [6];
  int local_18;
  int local_14;
  uint local_8;
  
  local_8 = DAT_512dfc ^ unaff_retaddr;
  FUN_00487160(*param_1,param_1[1],&local_18,local_30);
  iVar2 = local_14 + -1;
  FUN_0048702f(param_2 + (local_18 == 0x2d),param_3,(int)&local_18);
  local_14 = local_14 + -1;
  if ((local_14 < -4) || ((int)param_3 <= local_14)) {
    __cftoe2(param_3,param_4,'\x01');
  }
  else {
    pcVar1 = param_2 + (local_18 == 0x2d);
    if (iVar2 < local_14) {
      do {
        pcVar3 = pcVar1;
        pcVar1 = pcVar3 + 1;
      } while (*pcVar3 != '\0');
      pcVar3[-1] = '\0';
    }
    FUN_004847a9(param_2,param_3,'\x01');
  }
  return;
}

// ===== 0x48494d  FUN_0048494d  (81 байт)
/* Library Function - Single Match
    __cfltcvt
   
   Library: Visual Studio 2003 Release */

errno_t __cdecl
__cfltcvt(double *arg,char *buffer,size_t sizeInBytes,int format,int precision,int caps)

{
  undefined1 *puVar1;
  errno_t eVar2;
  
  if ((sizeInBytes == 0x65) || (sizeInBytes == 0x45)) {
    eVar2 = FUN_00484735((undefined4 *)arg,(int)buffer,format,precision);
  }
  else {
    if (sizeInBytes == 0x66) {
      puVar1 = FUN_00484845((undefined4 *)arg,buffer,format);
      return (errno_t)puVar1;
    }
    eVar2 = FUN_004848ad((undefined4 *)arg,buffer,format,precision);
  }
  return eVar2;
}

// ===== 0x48499e  FUN_0048499e  (18 байт)
void FUN_0048499e(void)

{
  __controlfp(0x10000,0x30000);
  return;
}

// ===== 0x4849b0  FUN_004849b0  (64 байт)
/* WARNING: Removing unreachable block (ram,0x004849e7) */
/* Library Function - Single Match
    __ms_p5_test_fdiv
   
   Library: Visual Studio 2003 Release */

undefined4 __ms_p5_test_fdiv(void)

{
  return 0;
}

// ===== 0x4849f0  FUN_004849f0  (41 байт)
/* Library Function - Single Match
    __ms_p5_mp_test_fdiv
   
   Library: Visual Studio 2003 Release */

void __ms_p5_mp_test_fdiv(void)

{
  HMODULE hModule;
  FARPROC pFVar1;
  
  hModule = GetModuleHandleA("KERNEL32");
  if (hModule != (HMODULE)0x0) {
    pFVar1 = GetProcAddress(hModule,"IsProcessorFeaturePresent");
    if (pFVar1 != (FARPROC)0x0) {
      (*pFVar1)(0);
      return;
    }
  }
  __ms_p5_test_fdiv();
  return;
}

// ===== 0x484a20  FUN_00484a20  (96 байт)
/* Library Function - Single Match
    _memset
   
   Libraries: Visual Studio 2003 Debug, Visual Studio 2003 Release, Visual Studio 2019 Release */

void * __cdecl _memset(void *_Dst,int _Val,size_t _Size)

{
  uint uVar1;
  uint uVar2;
  size_t sVar3;
  uint *puVar4;
  
  if (_Size == 0) {
    return _Dst;
  }
  uVar1 = _Val & 0xff;
  puVar4 = _Dst;
  if (3 < _Size) {
    uVar2 = -(int)_Dst & 3;
    sVar3 = _Size;
    if (uVar2 != 0) {
      sVar3 = _Size - uVar2;
      do {
        *(undefined1 *)puVar4 = (undefined1)_Val;
        puVar4 = (uint *)((int)puVar4 + 1);
        uVar2 = uVar2 - 1;
      } while (uVar2 != 0);
    }
    uVar1 = uVar1 * 0x1010101;
    _Size = sVar3 & 3;
    uVar2 = sVar3 >> 2;
    if (uVar2 != 0) {
      for (; uVar2 != 0; uVar2 = uVar2 - 1) {
        *puVar4 = uVar1;
        puVar4 = puVar4 + 1;
      }
      if (_Size == 0) {
        return _Dst;
      }
    }
  }
  do {
    *(char *)puVar4 = (char)uVar1;
    puVar4 = (uint *)((int)puVar4 + 1);
    _Size = _Size - 1;
  } while (_Size != 0);
  return _Dst;
}

// ===== 0x484a80  FUN_00484a80  (72 байт)
/* Library Function - Single Match
    ___sbh_heap_init
   
   Library: Visual Studio 2003 Release */

undefined4 __cdecl ___sbh_heap_init(undefined4 param_1)

{
  DAT_51e86c = HeapAlloc(DAT_51e880,0,0x140);
  if (DAT_51e86c == (LPVOID)0x0) {
    return 0;
  }
  DAT_51e864 = 0;
  DAT_51e868 = 0;
  DAT_51e874 = DAT_51e86c;
  DAT_51e870 = param_1;
  DAT_51e878 = 0x10;
  return 1;
}

// ===== 0x484ac8  FUN_00484ac8  (43 байт)
/* Library Function - Single Match
    ___sbh_find_block
   
   Library: Visual Studio 2003 Release */

uint __cdecl ___sbh_find_block(int param_1)

{
  uint uVar1;
  
  uVar1 = DAT_51e86c;
  while( true ) {
    if (DAT_51e86c + DAT_51e868 * 0x14 <= uVar1) {
      return 0;
    }
    if ((uint)(param_1 - *(int *)(uVar1 + 0xc)) < 0x100000) break;
    uVar1 = uVar1 + 0x14;
  }
  return uVar1;
}

// ===== 0x484af3  FUN_00484af3  (792 байт)
/* Library Function - Single Match
    ___sbh_free_block
   
   Library: Visual Studio 2003 Release */

void __cdecl ___sbh_free_block(uint *param_1,int param_2)

{
  int *piVar1;
  char *pcVar2;
  uint *puVar3;
  int *piVar4;
  char cVar5;
  uint uVar6;
  uint uVar7;
  byte bVar8;
  uint uVar9;
  uint *puVar10;
  uint *puVar11;
  uint *puVar12;
  uint uVar13;
  uint uVar14;
  uint local_8;
  
  uVar6 = param_1[4];
  puVar12 = (uint *)(param_2 + -4);
  uVar14 = param_2 - param_1[3] >> 0xf;
  piVar4 = (int *)(uVar14 * 0x204 + 0x144 + uVar6);
  local_8 = *puVar12 - 1;
  if ((local_8 & 1) == 0) {
    puVar10 = (uint *)(local_8 + (int)puVar12);
    uVar13 = *puVar10;
    uVar7 = *(uint *)(param_2 + -8);
    if ((uVar13 & 1) == 0) {
      uVar9 = ((int)uVar13 >> 4) - 1;
      if (0x3f < uVar9) {
        uVar9 = 0x3f;
      }
      if (puVar10[1] == puVar10[2]) {
        if (uVar9 < 0x20) {
          pcVar2 = (char *)(uVar9 + 4 + uVar6);
          uVar9 = ~(0x80000000U >> ((byte)uVar9 & 0x1f));
          puVar11 = (uint *)(uVar6 + 0x44 + uVar14 * 4);
          *puVar11 = *puVar11 & uVar9;
          *pcVar2 = *pcVar2 + -1;
          if (*pcVar2 == '\0') {
            *param_1 = *param_1 & uVar9;
          }
        }
        else {
          pcVar2 = (char *)(uVar9 + 4 + uVar6);
          uVar9 = ~(0x80000000U >> ((byte)uVar9 - 0x20 & 0x1f));
          puVar11 = (uint *)(uVar6 + 0xc4 + uVar14 * 4);
          *puVar11 = *puVar11 & uVar9;
          *pcVar2 = *pcVar2 + -1;
          if (*pcVar2 == '\0') {
            param_1[1] = param_1[1] & uVar9;
          }
        }
      }
      local_8 = local_8 + uVar13;
      *(uint *)(puVar10[2] + 4) = puVar10[1];
      *(uint *)(puVar10[1] + 8) = puVar10[2];
    }
    puVar10 = (uint *)(((int)local_8 >> 4) - 1);
    if ((uint *)0x3f < puVar10) {
      puVar10 = (uint *)0x3f;
    }
    puVar11 = param_1;
    if ((uVar7 & 1) == 0) {
      puVar12 = (uint *)((int)puVar12 - uVar7);
      puVar11 = (uint *)(((int)uVar7 >> 4) - 1);
      if ((uint *)0x3f < puVar11) {
        puVar11 = (uint *)0x3f;
      }
      local_8 = local_8 + uVar7;
      puVar10 = (uint *)(((int)local_8 >> 4) - 1);
      if ((uint *)0x3f < puVar10) {
        puVar10 = (uint *)0x3f;
      }
      if (puVar11 != puVar10) {
        if (puVar12[1] == puVar12[2]) {
          if (puVar11 < (uint *)0x20) {
            uVar13 = ~(0x80000000U >> ((byte)puVar11 & 0x1f));
            puVar3 = (uint *)(uVar6 + 0x44 + uVar14 * 4);
            *puVar3 = *puVar3 & uVar13;
            pcVar2 = (char *)((int)puVar11 + uVar6 + 4);
            *pcVar2 = *pcVar2 + -1;
            if (*pcVar2 == '\0') {
              *param_1 = *param_1 & uVar13;
            }
          }
          else {
            uVar13 = ~(0x80000000U >> ((byte)puVar11 - 0x20 & 0x1f));
            puVar3 = (uint *)(uVar6 + 0xc4 + uVar14 * 4);
            *puVar3 = *puVar3 & uVar13;
            pcVar2 = (char *)((int)puVar11 + uVar6 + 4);
            *pcVar2 = *pcVar2 + -1;
            if (*pcVar2 == '\0') {
              param_1[1] = param_1[1] & uVar13;
            }
          }
        }
        *(uint *)(puVar12[2] + 4) = puVar12[1];
        *(uint *)(puVar12[1] + 8) = puVar12[2];
      }
    }
    if (((uVar7 & 1) != 0) || (puVar11 != puVar10)) {
      piVar1 = piVar4 + (int)puVar10 * 2;
      uVar13 = piVar1[1];
      puVar12[2] = (uint)piVar1;
      puVar12[1] = uVar13;
      piVar1[1] = (int)puVar12;
      *(uint **)(puVar12[1] + 8) = puVar12;
      if (puVar12[1] == puVar12[2]) {
        cVar5 = *(char *)((int)puVar10 + uVar6 + 4);
        *(char *)((int)puVar10 + uVar6 + 4) = cVar5 + '\x01';
        bVar8 = (byte)puVar10;
        if (puVar10 < (uint *)0x20) {
          if (cVar5 == '\0') {
            *param_1 = *param_1 | 0x80000000U >> (bVar8 & 0x1f);
          }
          puVar10 = (uint *)(uVar6 + 0x44 + uVar14 * 4);
          *puVar10 = *puVar10 | 0x80000000U >> (bVar8 & 0x1f);
        }
        else {
          if (cVar5 == '\0') {
            param_1[1] = param_1[1] | 0x80000000U >> (bVar8 - 0x20 & 0x1f);
          }
          puVar10 = (uint *)(uVar6 + 0xc4 + uVar14 * 4);
          *puVar10 = *puVar10 | 0x80000000U >> (bVar8 - 0x20 & 0x1f);
        }
      }
    }
    *puVar12 = local_8;
    *(uint *)((local_8 - 4) + (int)puVar12) = local_8;
    *piVar4 = *piVar4 + -1;
    if (*piVar4 == 0) {
      if (DAT_51e864 != (uint *)0x0) {
        VirtualFree((LPVOID)(DAT_51e87c * 0x8000 + DAT_51e864[3]),0x8000,0x4000);
        DAT_51e864[2] = DAT_51e864[2] | 0x80000000U >> ((byte)DAT_51e87c & 0x1f);
        *(undefined4 *)(DAT_51e864[4] + 0xc4 + DAT_51e87c * 4) = 0;
        *(char *)(DAT_51e864[4] + 0x43) = *(char *)(DAT_51e864[4] + 0x43) + -1;
        if (*(char *)(DAT_51e864[4] + 0x43) == '\0') {
          DAT_51e864[1] = DAT_51e864[1] & 0xfffffffe;
        }
        if (DAT_51e864[2] == 0xffffffff) {
          VirtualFree((LPVOID)DAT_51e864[3],0,0x8000);
          HeapFree(DAT_51e880,0,(LPVOID)DAT_51e864[4]);
          _memmove(DAT_51e864,DAT_51e864 + 5,
                   (DAT_51e868 * 0x14 - (int)DAT_51e864) + -0x14 + DAT_51e86c);
          DAT_51e868 = DAT_51e868 + -1;
          if (DAT_51e864 < param_1) {
            param_1 = param_1 + -5;
          }
          DAT_51e874 = DAT_51e86c;
        }
      }
      DAT_51e864 = param_1;
      DAT_51e87c = uVar14;
    }
  }
  return;
}

// ===== 0x484e0b  FUN_00484e0b  (183 байт)
/* Library Function - Single Match
    ___sbh_alloc_new_region
   
   Library: Visual Studio 2003 Release */

undefined4 * ___sbh_alloc_new_region(void)

{
  undefined4 *puVar1;
  LPVOID pvVar2;
  
  if (DAT_51e868 == DAT_51e878) {
    pvVar2 = HeapReAlloc(DAT_51e880,0,DAT_51e86c,(DAT_51e878 * 5 + 0x50) * 4);
    if (pvVar2 == (LPVOID)0x0) {
      return (undefined4 *)0x0;
    }
    DAT_51e878 = DAT_51e878 + 0x10;
    DAT_51e86c = pvVar2;
  }
  puVar1 = (undefined4 *)((int)DAT_51e86c + DAT_51e868 * 0x14);
  pvVar2 = HeapAlloc(DAT_51e880,8,0x41c4);
  puVar1[4] = pvVar2;
  if (pvVar2 != (LPVOID)0x0) {
    pvVar2 = VirtualAlloc((LPVOID)0x0,0x100000,0x2000,4);
    puVar1[3] = pvVar2;
    if (pvVar2 != (LPVOID)0x0) {
      puVar1[2] = 0xffffffff;
      *puVar1 = 0;
      puVar1[1] = 0;
      DAT_51e868 = DAT_51e868 + 1;
      *(undefined4 *)puVar1[4] = 0xffffffff;
      return puVar1;
    }
    HeapFree(DAT_51e880,0,(LPVOID)puVar1[4]);
  }
  return (undefined4 *)0x0;
}

// ===== 0x484ec2  FUN_00484ec2  (262 байт)
/* Library Function - Single Match
    ___sbh_alloc_new_group
   
   Library: Visual Studio 2003 Release */

int __cdecl ___sbh_alloc_new_group(int param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  LPVOID pvVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  LPVOID lpAddress;
  
  iVar2 = *(int *)(param_1 + 0x10);
  iVar8 = 0;
  for (iVar3 = *(int *)(param_1 + 8); -1 < iVar3; iVar3 = iVar3 << 1) {
    iVar8 = iVar8 + 1;
  }
  iVar3 = iVar8 * 0x204 + 0x144 + iVar2;
  iVar7 = 0x3f;
  iVar4 = iVar3;
  do {
    *(int *)(iVar4 + 8) = iVar4;
    *(int *)(iVar4 + 4) = iVar4;
    iVar4 = iVar4 + 8;
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  lpAddress = (LPVOID)(iVar8 * 0x8000 + *(int *)(param_1 + 0xc));
  pvVar5 = VirtualAlloc(lpAddress,0x8000,0x1000,4);
  if (pvVar5 == (LPVOID)0x0) {
    iVar8 = -1;
  }
  else {
    if (lpAddress <= (LPVOID)((int)lpAddress + 0x7000U)) {
      piVar6 = (int *)((int)lpAddress + 0x10);
      iVar7 = ((uint)((int)((int)lpAddress + 0x7000U) - (int)lpAddress) >> 0xc) + 1;
      do {
        piVar6[-2] = -1;
        piVar6[0x3fb] = -1;
        *piVar6 = (int)(piVar6 + 0x3ff);
        piVar6[-1] = 0xff0;
        piVar6[1] = (int)(piVar6 + -0x401);
        piVar6[0x3fa] = 0xff0;
        piVar6 = piVar6 + 0x400;
        iVar7 = iVar7 + -1;
      } while (iVar7 != 0);
    }
    *(int *)(iVar3 + 0x1fc) = (int)lpAddress + 0xc;
    *(int *)((int)lpAddress + 0x14) = iVar3 + 0x1f8;
    *(int *)(iVar3 + 0x200) = (int)lpAddress + 0x700c;
    *(int *)((int)lpAddress + 0x7010) = iVar3 + 0x1f8;
    *(undefined4 *)(iVar2 + 0x44 + iVar8 * 4) = 0;
    *(undefined4 *)(iVar2 + 0xc4 + iVar8 * 4) = 1;
    cVar1 = *(char *)(iVar2 + 0x43);
    *(char *)(iVar2 + 0x43) = cVar1 + '\x01';
    if (cVar1 == '\0') {
      *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) | 1;
    }
    *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) & ~(0x80000000U >> ((byte)iVar8 & 0x1f));
  }
  return iVar8;
}

// ===== 0x484fc8  FUN_00484fc8  (735 байт)
/* Library Function - Single Match
    ___sbh_resize_block
   
   Library: Visual Studio 2003 Release */

undefined4 __cdecl ___sbh_resize_block(uint *param_1,int param_2,int param_3)

{
  char *pcVar1;
  uint *puVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  char cVar6;
  uint uVar7;
  uint *puVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint local_c;
  
  uVar7 = param_1[4];
  uVar10 = param_2 - param_1[3] >> 0xf;
  iVar5 = uVar10 * 0x204 + 0x144 + uVar7;
  uVar12 = param_3 + 0x17U & 0xfffffff0;
  iVar9 = *(int *)(param_2 + -4) + -1;
  puVar8 = (uint *)(*(int *)(param_2 + -4) + -5 + param_2);
  uVar13 = *puVar8;
  if (iVar9 < (int)uVar12) {
    if (((uVar13 & 1) != 0) || ((int)(uVar13 + iVar9) < (int)uVar12)) {
      return 0;
    }
    local_c = ((int)uVar13 >> 4) - 1;
    if (0x3f < local_c) {
      local_c = 0x3f;
    }
    if (puVar8[1] == puVar8[2]) {
      if (local_c < 0x20) {
        pcVar1 = (char *)(local_c + 4 + uVar7);
        uVar11 = ~(0x80000000U >> ((byte)local_c & 0x1f));
        puVar2 = (uint *)(uVar7 + 0x44 + uVar10 * 4);
        *puVar2 = *puVar2 & uVar11;
        *pcVar1 = *pcVar1 + -1;
        if (*pcVar1 == '\0') {
          *param_1 = *param_1 & uVar11;
        }
      }
      else {
        pcVar1 = (char *)(local_c + 4 + uVar7);
        uVar11 = ~(0x80000000U >> ((byte)local_c - 0x20 & 0x1f));
        puVar2 = (uint *)(uVar7 + 0xc4 + uVar10 * 4);
        *puVar2 = *puVar2 & uVar11;
        *pcVar1 = *pcVar1 + -1;
        if (*pcVar1 == '\0') {
          param_1[1] = param_1[1] & uVar11;
        }
      }
    }
    *(uint *)(puVar8[2] + 4) = puVar8[1];
    *(uint *)(puVar8[1] + 8) = puVar8[2];
    iVar9 = uVar13 + (iVar9 - uVar12);
    if (0 < iVar9) {
      uVar13 = (iVar9 >> 4) - 1;
      iVar3 = param_2 + -4 + uVar12;
      if (0x3f < uVar13) {
        uVar13 = 0x3f;
      }
      iVar5 = iVar5 + uVar13 * 8;
      *(undefined4 *)(iVar3 + 4) = *(undefined4 *)(iVar5 + 4);
      *(int *)(iVar3 + 8) = iVar5;
      *(int *)(iVar5 + 4) = iVar3;
      *(int *)(*(int *)(iVar3 + 4) + 8) = iVar3;
      if (*(int *)(iVar3 + 4) == *(int *)(iVar3 + 8)) {
        cVar6 = *(char *)(uVar13 + 4 + uVar7);
        *(char *)(uVar13 + 4 + uVar7) = cVar6 + '\x01';
        if (uVar13 < 0x20) {
          if (cVar6 == '\0') {
            *param_1 = *param_1 | 0x80000000U >> ((byte)uVar13 & 0x1f);
          }
          puVar8 = (uint *)(uVar7 + 0x44 + uVar10 * 4);
        }
        else {
          if (cVar6 == '\0') {
            param_1[1] = param_1[1] | 0x80000000U >> ((byte)uVar13 - 0x20 & 0x1f);
          }
          puVar8 = (uint *)(uVar7 + 0xc4 + uVar10 * 4);
          uVar13 = uVar13 - 0x20;
        }
        *puVar8 = *puVar8 | 0x80000000U >> ((byte)uVar13 & 0x1f);
      }
      piVar4 = (int *)(param_2 + -4 + uVar12);
      *piVar4 = iVar9;
      *(int *)(iVar9 + -4 + (int)piVar4) = iVar9;
    }
    *(uint *)(param_2 + -4) = uVar12 + 1;
    *(uint *)(param_2 + -8 + uVar12) = uVar12 + 1;
  }
  else if ((int)uVar12 < iVar9) {
    param_3 = iVar9 - uVar12;
    *(uint *)(param_2 + -4) = uVar12 + 1;
    piVar4 = (int *)(param_2 + -4 + uVar12);
    uVar11 = (param_3 >> 4) - 1;
    piVar4[-1] = uVar12 + 1;
    if (0x3f < uVar11) {
      uVar11 = 0x3f;
    }
    if ((uVar13 & 1) == 0) {
      uVar12 = ((int)uVar13 >> 4) - 1;
      if (0x3f < uVar12) {
        uVar12 = 0x3f;
      }
      if (puVar8[1] == puVar8[2]) {
        if (uVar12 < 0x20) {
          pcVar1 = (char *)(uVar12 + 4 + uVar7);
          uVar12 = ~(0x80000000U >> ((byte)uVar12 & 0x1f));
          puVar2 = (uint *)(uVar7 + 0x44 + uVar10 * 4);
          *puVar2 = *puVar2 & uVar12;
          *pcVar1 = *pcVar1 + -1;
          if (*pcVar1 == '\0') {
            *param_1 = *param_1 & uVar12;
          }
        }
        else {
          pcVar1 = (char *)(uVar12 + 4 + uVar7);
          uVar12 = ~(0x80000000U >> ((byte)uVar12 - 0x20 & 0x1f));
          puVar2 = (uint *)(uVar7 + 0xc4 + uVar10 * 4);
          *puVar2 = *puVar2 & uVar12;
          *pcVar1 = *pcVar1 + -1;
          if (*pcVar1 == '\0') {
            param_1[1] = param_1[1] & uVar12;
          }
        }
      }
      *(uint *)(puVar8[2] + 4) = puVar8[1];
      *(uint *)(puVar8[1] + 8) = puVar8[2];
      param_3 = param_3 + uVar13;
      uVar11 = (param_3 >> 4) - 1;
      if (0x3f < uVar11) {
        uVar11 = 0x3f;
      }
    }
    iVar5 = iVar5 + uVar11 * 8;
    iVar9 = *(int *)(iVar5 + 4);
    piVar4[2] = iVar5;
    piVar4[1] = iVar9;
    *(int **)(iVar5 + 4) = piVar4;
    *(int **)(piVar4[1] + 8) = piVar4;
    if (piVar4[1] == piVar4[2]) {
      cVar6 = *(char *)(uVar11 + 4 + uVar7);
      *(char *)(uVar11 + 4 + uVar7) = cVar6 + '\x01';
      if (uVar11 < 0x20) {
        if (cVar6 == '\0') {
          *param_1 = *param_1 | 0x80000000U >> ((byte)uVar11 & 0x1f);
        }
        puVar8 = (uint *)(uVar7 + 0x44 + uVar10 * 4);
      }
      else {
        if (cVar6 == '\0') {
          param_1[1] = param_1[1] | 0x80000000U >> ((byte)uVar11 - 0x20 & 0x1f);
        }
        puVar8 = (uint *)(uVar7 + 0xc4 + uVar10 * 4);
        uVar11 = uVar11 - 0x20;
      }
      *puVar8 = *puVar8 | 0x80000000U >> ((byte)uVar11 & 0x1f);
    }
    *piVar4 = param_3;
    *(int *)(param_3 + -4 + (int)piVar4) = param_3;
  }
  return 1;
}

// ===== 0x4852a7  FUN_004852a7  (764 байт)
/* Library Function - Single Match
    ___sbh_alloc_block
   
   Library: Visual Studio 2003 Release */

int * __cdecl ___sbh_alloc_block(uint *param_1)

{
  int *piVar1;
  char *pcVar2;
  int *piVar3;
  char cVar4;
  int *piVar5;
  byte bVar6;
  uint uVar7;
  int iVar8;
  uint *puVar9;
  int iVar10;
  int *piVar11;
  uint *puVar12;
  uint *puVar13;
  uint uVar14;
  int iVar15;
  uint local_c;
  int local_8;
  
  uVar7 = (int)param_1 + 0x17U & 0xfffffff0;
  iVar8 = ((int)((int)param_1 + 0x17U) >> 4) + -1;
  puVar9 = DAT_51e86c + DAT_51e868 * 5;
  bVar6 = (byte)iVar8;
  param_1 = DAT_51e874;
  if (iVar8 < 0x20) {
    uVar14 = 0xffffffff >> (bVar6 & 0x1f);
    local_c = 0xffffffff;
  }
  else {
    uVar14 = 0;
    local_c = 0xffffffff >> (bVar6 - 0x20 & 0x1f);
  }
  for (; (param_1 < puVar9 && ((param_1[1] & local_c) == 0 && (*param_1 & uVar14) == 0));
      param_1 = param_1 + 5) {
  }
  puVar12 = DAT_51e86c;
  if (param_1 == puVar9) {
    for (; (puVar12 < DAT_51e874 && ((puVar12[1] & local_c) == 0 && (*puVar12 & uVar14) == 0));
        puVar12 = puVar12 + 5) {
    }
    param_1 = puVar12;
    if (puVar12 == DAT_51e874) {
      for (; (puVar12 < puVar9 && (puVar12[2] == 0)); puVar12 = puVar12 + 5) {
      }
      puVar13 = DAT_51e86c;
      param_1 = puVar12;
      if (puVar12 == puVar9) {
        for (; (puVar13 < DAT_51e874 && (puVar13[2] == 0)); puVar13 = puVar13 + 5) {
        }
        param_1 = puVar13;
        if ((puVar13 == DAT_51e874) &&
           (param_1 = ___sbh_alloc_new_region(), param_1 == (uint *)0x0)) {
          return (int *)0x0;
        }
      }
      iVar8 = ___sbh_alloc_new_group((int)param_1);
      *(int *)param_1[4] = iVar8;
      if (*(int *)param_1[4] == -1) {
        return (int *)0x0;
      }
    }
  }
  piVar5 = (int *)param_1[4];
  local_8 = *piVar5;
  if ((local_8 == -1) ||
     ((piVar5[local_8 + 0x31] & local_c) == 0 && (piVar5[local_8 + 0x11] & uVar14) == 0)) {
    local_8 = 0;
    puVar9 = (uint *)(piVar5 + 0x11);
    if ((piVar5[0x31] & local_c) == 0 && (*puVar9 & uVar14) == 0) {
      do {
        puVar12 = puVar9 + 0x21;
        local_8 = local_8 + 1;
        puVar9 = puVar9 + 1;
      } while ((*puVar12 & local_c) == 0 && (*puVar9 & uVar14) == 0);
    }
  }
  piVar3 = piVar5 + local_8 * 0x81 + 0x51;
  iVar8 = 0;
  uVar14 = piVar5[local_8 + 0x11] & uVar14;
  if (uVar14 == 0) {
    uVar14 = piVar5[local_8 + 0x31] & local_c;
    iVar8 = 0x20;
  }
  for (; -1 < (int)uVar14; uVar14 = uVar14 << 1) {
    iVar8 = iVar8 + 1;
  }
  piVar11 = (int *)piVar3[iVar8 * 2 + 1];
  iVar10 = *piVar11 - uVar7;
  iVar15 = (iVar10 >> 4) + -1;
  if (0x3f < iVar15) {
    iVar15 = 0x3f;
  }
  DAT_51e874 = param_1;
  if (iVar15 != iVar8) {
    if (piVar11[1] == piVar11[2]) {
      if (iVar8 < 0x20) {
        pcVar2 = (char *)((int)piVar5 + iVar8 + 4);
        uVar14 = ~(0x80000000U >> ((byte)iVar8 & 0x1f));
        piVar5[local_8 + 0x11] = uVar14 & piVar5[local_8 + 0x11];
        *pcVar2 = *pcVar2 + -1;
        if (*pcVar2 == '\0') {
          *param_1 = *param_1 & uVar14;
        }
      }
      else {
        pcVar2 = (char *)((int)piVar5 + iVar8 + 4);
        uVar14 = ~(0x80000000U >> ((byte)iVar8 - 0x20 & 0x1f));
        piVar5[local_8 + 0x31] = piVar5[local_8 + 0x31] & uVar14;
        *pcVar2 = *pcVar2 + -1;
        if (*pcVar2 == '\0') {
          param_1[1] = param_1[1] & uVar14;
        }
      }
    }
    *(int *)(piVar11[2] + 4) = piVar11[1];
    *(int *)(piVar11[1] + 8) = piVar11[2];
    if (iVar10 == 0) goto LAB_00485560;
    piVar1 = piVar3 + iVar15 * 2;
    iVar8 = piVar1[1];
    piVar11[2] = (int)piVar1;
    piVar11[1] = iVar8;
    piVar1[1] = (int)piVar11;
    *(int **)(piVar11[1] + 8) = piVar11;
    if (piVar11[1] == piVar11[2]) {
      cVar4 = *(char *)(iVar15 + 4 + (int)piVar5);
      *(char *)(iVar15 + 4 + (int)piVar5) = cVar4 + '\x01';
      bVar6 = (byte)iVar15;
      if (iVar15 < 0x20) {
        if (cVar4 == '\0') {
          *param_1 = *param_1 | 0x80000000U >> (bVar6 & 0x1f);
        }
        piVar5[local_8 + 0x11] = piVar5[local_8 + 0x11] | 0x80000000U >> (bVar6 & 0x1f);
      }
      else {
        if (cVar4 == '\0') {
          param_1[1] = param_1[1] | 0x80000000U >> (bVar6 - 0x20 & 0x1f);
        }
        piVar5[local_8 + 0x31] = piVar5[local_8 + 0x31] | 0x80000000U >> (bVar6 - 0x20 & 0x1f);
      }
    }
  }
  if (iVar10 != 0) {
    *piVar11 = iVar10;
    *(int *)(iVar10 + -4 + (int)piVar11) = iVar10;
  }
LAB_00485560:
  piVar11 = (int *)((int)piVar11 + iVar10);
  *piVar11 = uVar7 + 1;
  *(uint *)((int)piVar11 + (uVar7 - 4)) = uVar7 + 1;
  iVar8 = *piVar3;
  *piVar3 = iVar8 + 1;
  if (((iVar8 == 0) && (param_1 == DAT_51e864)) && (local_8 == DAT_51e87c)) {
    DAT_51e864 = (uint *)0x0;
  }
  *piVar5 = local_8;
  return piVar11 + 1;
}

// ===== 0x4855a3  FUN_004855a3  (16 байт)
/* Library Function - Single Match
    ___crtInitCritSecNoSpinCount@8
   
   Library: Visual Studio 2003 Release */

undefined4 ___crtInitCritSecNoSpinCount_8(LPCRITICAL_SECTION param_1)

{
  InitializeCriticalSection(param_1);
  return 1;
}

// ===== 0x4855b3  FUN_004855b3  (103 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    ___crtInitCritSecAndSpinCount
   
   Library: Visual Studio 2003 Release */

void __cdecl ___crtInitCritSecAndSpinCount(undefined4 param_1,undefined4 param_2)

{
  HMODULE hModule;
  
  if (DAT_51bd88 == (code *)0x0) {
    if (DAT_51baa0 != 1) {
      hModule = GetModuleHandleA("kernel32.dll");
      if (hModule != (HMODULE)0x0) {
        DAT_51bd88 = GetProcAddress(hModule,"InitializeCriticalSectionAndSpinCount");
        if (DAT_51bd88 != (FARPROC)0x0) goto LAB_004855ff;
      }
    }
    DAT_51bd88 = ___crtInitCritSecNoSpinCount_8;
  }
LAB_004855ff:
  (*DAT_51bd88)(param_1,param_2);
  return;
}

// ===== 0x48563e  FUN_0048563e  (116 байт)
/* Library Function - Single Match
    __lseek_lk
   
   Library: Visual Studio 2003 Release */

DWORD __cdecl __lseek_lk(uint param_1,LONG param_2,DWORD param_3)

{
  byte *pbVar1;
  HANDLE hFile;
  int *piVar2;
  DWORD DVar3;
  ulong uVar4;
  
  hFile = (HANDLE)__get_osfhandle(param_1);
  if (hFile == (HANDLE)0xffffffff) {
    piVar2 = FUN_00482356();
    *piVar2 = 9;
    return 0xffffffff;
  }
  DVar3 = SetFilePointer(hFile,param_2,(PLONG)0x0,param_3);
  if (DVar3 == 0xffffffff) {
    uVar4 = GetLastError();
  }
  else {
    uVar4 = 0;
  }
  if (uVar4 == 0) {
    pbVar1 = (byte *)((&DAT_51e8a0)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24);
    *pbVar1 = *pbVar1 & 0xfd;
  }
  else {
    __dosmaperr(uVar4);
    DVar3 = 0xffffffff;
  }
  return DVar3;
}

// ===== 0x4856b2  FUN_004856b2  (160 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    __lseek
   
   Library: Visual Studio 2003 Release */

long __cdecl __lseek(int _FileHandle,long _Offset,int _Origin)

{
  int *piVar1;
  ulong *puVar2;
  int iVar3;
  DWORD local_20;
  
  if ((uint)_FileHandle < DAT_51e888) {
    iVar3 = (_FileHandle & 0x1fU) * 0x24;
    if ((*(byte *)((&DAT_51e8a0)[_FileHandle >> 5] + 4 + iVar3) & 1) != 0) {
      FUN_00487403(_FileHandle);
      if ((*(byte *)((&DAT_51e8a0)[_FileHandle >> 5] + 4 + iVar3) & 1) == 0) {
        piVar1 = FUN_00482356();
        *piVar1 = 9;
        puVar2 = FUN_0048235f();
        *puVar2 = 0;
        local_20 = 0xffffffff;
      }
      else {
        local_20 = __lseek_lk(_FileHandle,_Offset,_Origin);
      }
      FUN_00485739();
      return local_20;
    }
  }
  piVar1 = FUN_00482356();
  *piVar1 = 9;
  puVar2 = FUN_0048235f();
  *puVar2 = 0;
  return -1;
}

// ===== 0x485739  FUN_00485739  (8 байт)
void FUN_00485739(void)

{
  int unaff_EBX;
  
  __unlock_fhandle(unaff_EBX);
  return;
}

// ===== 0x48575d  FUN_0048575d  (421 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

int __cdecl FUN_0048575d(uint param_1,char *param_2,uint param_3)

{
  char *pcVar1;
  char cVar2;
  char *pcVar3;
  BOOL BVar4;
  int *piVar5;
  ulong *puVar6;
  uint uVar7;
  int iVar8;
  uint unaff_retaddr;
  char local_424 [1028];
  DWORD local_20;
  int local_1c;
  DWORD local_18;
  char *local_14;
  int local_10;
  ulong local_c;
  uint local_8;
  
  local_8 = DAT_512dfc ^ unaff_retaddr;
  local_18 = 0;
  local_1c = 0;
  if (param_3 == 0) {
    return 0;
  }
  piVar5 = &DAT_51e8a0 + ((int)param_1 >> 5);
  iVar8 = (param_1 & 0x1f) * 0x24;
  if ((*(byte *)(*piVar5 + 4 + iVar8) & 0x20) != 0) {
    __lseeki64_lk(param_1,0,0,2);
  }
  if ((*(byte *)((undefined4 *)(*piVar5 + iVar8) + 1) & 0x80) == 0) {
    BVar4 = WriteFile(*(HANDLE *)(*piVar5 + iVar8),param_2,param_3,&local_20,(LPOVERLAPPED)0x0);
    if (BVar4 == 0) {
      local_c = GetLastError();
    }
    else {
      local_c = 0;
      local_18 = local_20;
    }
LAB_0048585f:
    if (local_18 != 0) {
      return local_18 - local_1c;
    }
    if (local_c != 0) {
      if (local_c == 5) {
        piVar5 = FUN_00482356();
        *piVar5 = 9;
        puVar6 = FUN_0048235f();
        *puVar6 = 5;
        return -1;
      }
      __dosmaperr(local_c);
      return -1;
    }
  }
  else {
    local_14 = param_2;
    local_c = 0;
    if (param_3 != 0) {
      do {
        uVar7 = (int)local_14 - (int)param_2;
        pcVar3 = local_424;
        local_10 = 0;
        do {
          if (param_3 <= uVar7) break;
          pcVar1 = local_14 + 1;
          cVar2 = *local_14;
          uVar7 = uVar7 + 1;
          local_14 = pcVar1;
          if (cVar2 == '\n') {
            local_1c = local_1c + 1;
            *pcVar3 = '\r';
            pcVar3 = pcVar3 + 1;
            local_10 = local_10 + 1;
          }
          *pcVar3 = cVar2;
          pcVar3 = pcVar3 + 1;
          local_10 = local_10 + 1;
        } while (local_10 < 0x400);
        BVar4 = WriteFile(*(HANDLE *)(*piVar5 + iVar8),local_424,(int)pcVar3 - (int)local_424,
                          &local_20,(LPOVERLAPPED)0x0);
        if (BVar4 == 0) {
          local_c = GetLastError();
          goto LAB_0048585f;
        }
        local_18 = local_18 + local_20;
        if (((int)local_20 < (int)pcVar3 - (int)local_424) ||
           (param_3 <= (uint)((int)local_14 - (int)param_2))) goto LAB_0048585f;
      } while( true );
    }
  }
  if (((*(byte *)(*piVar5 + 4 + iVar8) & 0x40) != 0) && (*param_2 == '\x1a')) {
    return 0;
  }
  piVar5 = FUN_00482356();
  *piVar5 = 0x1c;
  puVar6 = FUN_0048235f();
  *puVar6 = 0;
  return -1;
}

// ===== 0x485902  FUN_00485902  (160 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    __write
   
   Library: Visual Studio 2003 Release */

int __cdecl __write(int _FileHandle,void *_Buf,uint _MaxCharCount)

{
  int *piVar1;
  ulong *puVar2;
  int iVar3;
  int local_20;
  
  if ((uint)_FileHandle < DAT_51e888) {
    iVar3 = (_FileHandle & 0x1fU) * 0x24;
    if ((*(byte *)((&DAT_51e8a0)[_FileHandle >> 5] + 4 + iVar3) & 1) != 0) {
      FUN_00487403(_FileHandle);
      if ((*(byte *)((&DAT_51e8a0)[_FileHandle >> 5] + 4 + iVar3) & 1) == 0) {
        piVar1 = FUN_00482356();
        *piVar1 = 9;
        puVar2 = FUN_0048235f();
        *puVar2 = 0;
        local_20 = -1;
      }
      else {
        local_20 = FUN_0048575d(_FileHandle,_Buf,_MaxCharCount);
      }
      FUN_00485989();
      return local_20;
    }
  }
  piVar1 = FUN_00482356();
  *piVar1 = 9;
  puVar2 = FUN_0048235f();
  *puVar2 = 0;
  return -1;
}

// ===== 0x485989  FUN_00485989  (8 байт)
void FUN_00485989(void)

{
  int unaff_EBX;
  
  __unlock_fhandle(unaff_EBX);
  return;
}

// ===== 0x4859ad  FUN_004859ad  (68 байт)
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __getbuf
   
   Library: Visual Studio 2003 Release */

void __cdecl __getbuf(FILE *_File)

{
  char *pcVar1;
  
  _DAT_51bd8c = _DAT_51bd8c + 1;
  pcVar1 = _malloc(0x1000);
  _File->_base = pcVar1;
  if (pcVar1 == (char *)0x0) {
    _File->_flag = _File->_flag | 4;
    _File->_base = (char *)&_File->_charbuf;
    _File->_bufsiz = 2;
  }
  else {
    _File->_flag = _File->_flag | 8;
    _File->_bufsiz = 0x1000;
  }
  _File->_cnt = 0;
  _File->_ptr = _File->_base;
  return;
}

// ===== 0x4859f1  FUN_004859f1  (42 байт)
/* Library Function - Single Match
    __isatty
   
   Library: Visual Studio 2003 Release */

int __cdecl __isatty(int _FileHandle)

{
  if (DAT_51e888 <= (uint)_FileHandle) {
    return 0;
  }
  return (int)*(char *)((&DAT_51e8a0)[_FileHandle >> 5] + 4 + (_FileHandle & 0x1fU) * 0x24) & 0x40
  ;
}

// ===== 0x485ac4  FUN_00485ac4  (20 байт)
/* Library Function - Single Match
    ___endstdio
   
   Library: Visual Studio 2003 Release */

void ___endstdio(void)

{
  __flushall();
  if (DAT_51bad8 != '\0') {
    __fcloseall();
    return;
  }
  return;
}

// ===== 0x485ad8  FUN_00485ad8  (47 байт)
/* Library Function - Single Match
    __lock_file
   
   Library: Visual Studio 2003 Release */

void __cdecl __lock_file(FILE *_File)

{
  if (((FILE *)0x5133df < _File) && (_File < (FILE *)0x513641)) {
    __lock(((int)(_File + -0x2899f) >> 5) + 0x10);
    return;
  }
  EnterCriticalSection((LPCRITICAL_SECTION)(_File + 1));
  return;
}

// ===== 0x485b07  FUN_00485b07  (35 байт)
/* Library Function - Single Match
    __lock_file2
   
   Library: Visual Studio 2003 Release */

void __cdecl __lock_file2(int _Index,void *_File)

{
  if (_Index < 0x14) {
    __lock(_Index + 0x10);
    return;
  }
  EnterCriticalSection((LPCRITICAL_SECTION)((int)_File + 0x20));
  return;
}

// ===== 0x485b2a  FUN_00485b2a  (47 байт)
/* Library Function - Single Match
    __unlock_file
   
   Libraries: Visual Studio 2003 Release, Visual Studio 2005 Release */

void __cdecl __unlock_file(FILE *_File)

{
  if (((FILE *)0x5133df < _File) && (_File < (FILE *)0x513641)) {
    FUN_00481766(((int)(_File + -0x2899f) >> 5) + 0x10);
    return;
  }
  LeaveCriticalSection((LPCRITICAL_SECTION)(_File + 1));
  return;
}

// ===== 0x485b59  FUN_00485b59  (35 байт)
/* Library Function - Single Match
    __unlock_file2
   
   Libraries: Visual Studio 2003 Release, Visual Studio 2005 Release */

void __cdecl __unlock_file2(int _Index,void *_File)

{
  if (_Index < 0x14) {
    FUN_00481766(_Index + 0x10);
    return;
  }
  LeaveCriticalSection((LPCRITICAL_SECTION)((int)_File + 0x20));
  return;
}

// ===== 0x485b7c  FUN_00485b7c  (96 байт)
/* Library Function - Single Match
    ___wctomb_mt
   
   Library: Visual Studio 2003 Release */

int __cdecl ___wctomb_mt(int param_1,LPSTR param_2,WCHAR param_3)

{
  LPSTR lpMultiByteStr;
  int iVar1;
  int *piVar2;
  
  lpMultiByteStr = param_2;
  if (param_2 == (LPSTR)0x0) {
    iVar1 = 0;
  }
  else {
    if (*(int *)(param_1 + 0x14) == 0) {
      if ((ushort)param_3 < 0x100) {
        *param_2 = (CHAR)param_3;
        return 1;
      }
    }
    else {
      param_2 = (LPSTR)0x0;
      iVar1 = WideCharToMultiByte(*(UINT *)(param_1 + 4),0,&param_3,1,lpMultiByteStr,
                                  *(int *)(param_1 + 0x28),(LPCSTR)0x0,(LPBOOL)&param_2);
      if ((iVar1 != 0) && (param_2 == (LPSTR)0x0)) {
        return iVar1;
      }
    }
    piVar2 = FUN_00482356();
    *piVar2 = 0x2a;
    iVar1 = -1;
  }
  return iVar1;
}

// ===== 0x485bdc  FUN_00485bdc  (39 байт)
/* Library Function - Single Match
    _wctomb
   
   Library: Visual Studio 2003 Release */

int __cdecl _wctomb(char *_MbCh,wchar_t _WCh)

{
  _ptiddata p_Var1;
  pthreadlocinfo ptVar2;
  int iVar3;
  
  p_Var1 = __getptd();
  ptVar2 = (pthreadlocinfo)p_Var1->_tfpecode;
  if (ptVar2 != (pthreadlocinfo)PTR_DAT_51311c) {
    ptVar2 = ___updatetlocinfo();
  }
  iVar3 = ___wctomb_mt((int)ptVar2,_MbCh,_WCh);
  return iVar3;
}

// ===== 0x485c10  FUN_00485c10  (149 байт)
/* Library Function - Single Match
    __aulldvrm
   
   Library: Visual Studio */

undefined8 __aulldvrm(uint param_1,uint param_2,uint param_3,uint param_4)

{
  ulonglong uVar1;
  longlong lVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar6;
  
  uVar9 = param_1;
  uVar6 = param_4;
  uVar7 = param_2;
  uVar3 = param_3;
  if (param_4 == 0) {
    uVar3 = param_2 / param_3;
    iVar4 = (int)(((ulonglong)param_2 % (ulonglong)param_3 << 0x20 | (ulonglong)param_1) /
                 (ulonglong)param_3);
  }
  else {
    do {
      uVar5 = uVar6 >> 1;
      uVar3 = (uint)(CONCAT14((uVar6 & 1) != 0,uVar3) >> 1);
      uVar8 = uVar7 >> 1;
      uVar9 = (uint)(CONCAT14((uVar7 & 1) != 0,uVar9) >> 1);
      uVar6 = uVar5;
      uVar7 = uVar8;
    } while (uVar5 != 0);
    uVar1 = CONCAT44(uVar8,uVar9) / (ulonglong)uVar3;
    iVar4 = (int)uVar1;
    lVar2 = (ulonglong)param_3 * (uVar1 & 0xffffffff);
    uVar3 = (uint)((ulonglong)lVar2 >> 0x20);
    uVar9 = uVar3 + iVar4 * param_4;
    if (((CARRY4(uVar3,iVar4 * param_4)) || (param_2 < uVar9)) ||
       ((param_2 <= uVar9 && (param_1 < (uint)lVar2)))) {
      iVar4 = iVar4 + -1;
    }
    uVar3 = 0;
  }
  return CONCAT44(uVar3,iVar4);
}

// ===== 0x485ca5  FUN_00485ca5  (23 байт)
/* Library Function - Single Match
    _abort
   
   Library: Visual Studio 2003 Release */

void __cdecl _abort(void)

{
  FUN_00482717(10);
  _raise(0x16);
                    /* WARNING: Subroutine does not return */
  __exit(3);
}

// ===== 0x485cbd  FUN_00485cbd  (421 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* WARNING: Unable to track spacebase fully for stack */
/* Library Function - Single Match
    ___crtGetStringTypeA
   
   Library: Visual Studio 2003 Release */

BOOL __cdecl
___crtGetStringTypeA
          (_locale_t _Plocinfo,DWORD _DWInfoType,LPCSTR _LpSrcStr,int _CchSrc,LPWORD _LpCharType,
          int _Code_page,BOOL _BError)

{
  int iVar1;
  bool bVar2;
  BOOL BVar3;
  DWORD DVar4;
  int iVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  LPWORD pWVar8;
  LCID Locale;
  undefined1 *puVar9;
  LPSTR _Memory;
  LPWORD pWVar10;
  undefined4 uStackY_58;
  BOOL local_24;
  WORD local_20 [2];
  undefined1 *local_1c;
  undefined4 uStack_c;
  undefined *local_8;
  
  local_8 = &DAT_4e6a80;
  uStack_c = 0x485cc9;
  _Memory = (LPSTR)0x0;
  if (DAT_51bd90 == 0) {
    BVar3 = GetStringTypeW(1,L"",1,local_20);
    if (BVar3 == 0) {
      DVar4 = GetLastError();
      if (DVar4 == 0x78) {
        DAT_51bd90 = 2;
      }
    }
    else {
      DAT_51bd90 = 1;
    }
  }
  if ((DAT_51bd90 == 2) || (DAT_51bd90 == 0)) {
    Locale = _Code_page;
    if (_Code_page == 0) {
      Locale = DAT_51bd68;
    }
    pWVar10 = _LpCharType;
    if (_LpCharType == (LPWORD)0x0) {
      pWVar10 = DAT_51bd78;
    }
    pWVar8 = (LPWORD)FUN_00486949(Locale);
    if (pWVar8 != (LPWORD)0xffffffff) {
      if (pWVar8 != pWVar10) {
        uStackY_58 = 0x485e40;
        _Memory = FUN_00486992((UINT)pWVar10,(UINT)pWVar8,(char *)_DWInfoType,(size_t *)&_LpSrcStr,
                               (LPSTR)0x0,0);
        _DWInfoType = (DWORD)_Memory;
        if (_Memory == (LPSTR)0x0) {
          return 0;
        }
      }
      BVar3 = GetStringTypeA(Locale,(DWORD)_Plocinfo,(LPCSTR)_DWInfoType,(int)_LpSrcStr,
                             (LPWORD)_CchSrc);
      if (_Memory != (LPSTR)0x0) {
        _free(_Memory);
        return BVar3;
      }
      return BVar3;
    }
  }
  else if (DAT_51bd90 == 1) {
    local_24 = 0;
    bVar2 = false;
    if (_LpCharType == (LPWORD)0x0) {
      _LpCharType = DAT_51bd78;
    }
    uStackY_58 = 0x485d5b;
    iVar5 = MultiByteToWideChar((UINT)_LpCharType,(uint)(_BError != 0) * 8 + 1,(LPCSTR)_DWInfoType,
                                (int)_LpSrcStr,(LPWSTR)0x0,0);
    if (iVar5 != 0) {
      local_8 = (undefined *)0x0;
      puVar6 = (undefined1 *)(iVar5 * 2 + 3U & 0xfffffffc);
      iVar1 = -(int)puVar6;
      puVar7 = &stack0xffffffc4 + iVar1;
      local_1c = &stack0xffffffc4 + iVar1;
      *(int *)((int)local_20 + iVar1 + -0x20) = iVar5 * 2;
      *(undefined4 *)(&stack0xffffffbc + iVar1) = 0;
      *(undefined1 **)(&stack0xffffffb8 + iVar1) = &stack0xffffffc4 + iVar1;
      *(undefined4 *)(&stack0xffffffb4 + iVar1) = 0x485d8d;
      _memset(*(void **)(&stack0xffffffb8 + iVar1),*(int *)(&stack0xffffffbc + iVar1),
              *(size_t *)((int)local_20 + iVar1 + -0x20));
      local_8 = (undefined *)0xffffffff;
      if (&stack0xffffffc4 == puVar6) {
        *(int *)((int)local_20 + iVar1 + -0x20) = iVar5;
        *(undefined4 *)(&stack0xffffffbc + iVar1) = 2;
        *(undefined4 *)(&stack0xffffffb8 + iVar1) = 0x485db7;
        puVar7 = _calloc(*(size_t *)(&stack0xffffffbc + iVar1),
                         *(size_t *)((int)local_20 + iVar1 + -0x20));
        if (puVar7 == (void *)0x0) {
          return 0;
        }
        bVar2 = true;
      }
      *(int *)((int)local_20 + iVar1 + -0x20) = iVar5;
      *(undefined1 **)(&stack0xffffffbc + iVar1) = puVar7;
      *(LPCSTR *)(&stack0xffffffb8 + iVar1) = _LpSrcStr;
      *(DWORD *)(&stack0xffffffb4 + iVar1) = _DWInfoType;
      *(undefined4 *)(&stack0xffffffb0 + iVar1) = 1;
      *(LPWORD *)(&stack0xffffffac + iVar1) = _LpCharType;
      puVar9 = (undefined1 *)((int)&uStackY_58 + iVar1);
      *(undefined4 *)((int)&uStackY_58 + iVar1) = 0x485dd9;
      iVar5 = MultiByteToWideChar(*(UINT *)(&stack0xffffffac + iVar1),
                                  *(DWORD *)(&stack0xffffffb0 + iVar1),
                                  *(LPCSTR *)(&stack0xffffffb4 + iVar1),
                                  *(int *)(&stack0xffffffb8 + iVar1),
                                  *(LPWSTR *)(&stack0xffffffbc + iVar1),
                                  *(int *)((int)local_20 + iVar1 + -0x20));
      puVar6 = puVar9;
      if (iVar5 != 0) {
        *(int *)(puVar9 + -4) = _CchSrc;
        *(int *)(puVar9 + -8) = iVar5;
        *(undefined1 **)(puVar9 + -0xc) = puVar7;
        *(_locale_t *)(puVar9 + -0x10) = _Plocinfo;
        puVar6 = puVar9 + -0x14;
        *(undefined4 *)(puVar9 + -0x14) = 0x485deb;
        local_24 = GetStringTypeW(*(DWORD *)(puVar9 + -0x10),*(LPCWSTR *)(puVar9 + -0xc),
                                  *(int *)(puVar9 + -8),*(LPWORD *)(puVar9 + -4));
      }
      if (bVar2) {
        *(undefined1 **)(puVar6 + -4) = puVar7;
        *(undefined4 *)(puVar6 + -8) = 0x485dfa;
        _free(*(void **)(puVar6 + -4));
        return local_24;
      }
      return local_24;
    }
  }
  return 0;
}

// ===== 0x485e77  FUN_00485e77  (400 байт)
/* Library Function - Single Match
    ___free_lc_time
   
   Libraries: Visual Studio 2003 Release, Visual Studio 2005 Release */

void __cdecl ___free_lc_time(undefined4 *param_1)

{
  if (param_1 != (undefined4 *)0x0) {
    _free((void *)param_1[1]);
    _free((void *)param_1[2]);
    _free((void *)param_1[3]);
    _free((void *)param_1[4]);
    _free((void *)param_1[5]);
    _free((void *)param_1[6]);
    _free((void *)*param_1);
    _free((void *)param_1[8]);
    _free((void *)param_1[9]);
    _free((void *)param_1[10]);
    _free((void *)param_1[0xb]);
    _free((void *)param_1[0xc]);
    _free((void *)param_1[0xd]);
    _free((void *)param_1[7]);
    _free((void *)param_1[0xe]);
    _free((void *)param_1[0xf]);
    _free((void *)param_1[0x10]);
    _free((void *)param_1[0x11]);
    _free((void *)param_1[0x12]);
    _free((void *)param_1[0x13]);
    _free((void *)param_1[0x14]);
    _free((void *)param_1[0x15]);
    _free((void *)param_1[0x16]);
    _free((void *)param_1[0x17]);
    _free((void *)param_1[0x18]);
    _free((void *)param_1[0x19]);
    _free((void *)param_1[0x1a]);
    _free((void *)param_1[0x1b]);
    _free((void *)param_1[0x1c]);
    _free((void *)param_1[0x1d]);
    _free((void *)param_1[0x1e]);
    _free((void *)param_1[0x1f]);
    _free((void *)param_1[0x20]);
    _free((void *)param_1[0x21]);
    _free((void *)param_1[0x22]);
    _free((void *)param_1[0x23]);
    _free((void *)param_1[0x24]);
    _free((void *)param_1[0x25]);
    _free((void *)param_1[0x26]);
    _free((void *)param_1[0x27]);
    _free((void *)param_1[0x28]);
    _free((void *)param_1[0x29]);
    _free((void *)param_1[0x2a]);
  }
  return;
}

// ===== 0x486007  FUN_00486007  (95 байт)
/* Library Function - Single Match
    ___free_lconv_num
   
   Library: Visual Studio 2003 Release */

void __cdecl ___free_lconv_num(undefined4 *param_1)

{
  undefined *puVar1;
  
  if (param_1 != (undefined4 *)0x0) {
    puVar1 = (undefined *)*param_1;
    if ((puVar1 != *(undefined **)PTR_PTR_00513754) && (puVar1 != PTR_DAT_513724)) {
      _free(puVar1);
    }
    puVar1 = (undefined *)param_1[1];
    if ((puVar1 != *(undefined **)(PTR_PTR_00513754 + 4)) && (puVar1 != PTR_DAT_513728)) {
      _free(puVar1);
    }
    puVar1 = (undefined *)param_1[2];
    if ((puVar1 != *(undefined **)(PTR_PTR_00513754 + 8)) && (puVar1 != PTR_DAT_51372c)) {
      _free(puVar1);
    }
  }
  return;
}

// ===== 0x486066  FUN_00486066  (217 байт)
/* Library Function - Single Match
    ___free_lconv_mon
   
   Library: Visual Studio 2003 Release */

void __cdecl ___free_lconv_mon(int param_1)

{
  undefined *puVar1;
  
  if (param_1 != 0) {
    puVar1 = *(undefined **)(param_1 + 0xc);
    if ((puVar1 != *(undefined **)(PTR_PTR_00513754 + 0xc)) && (puVar1 != PTR_DAT_513730)) {
      _free(puVar1);
    }
    puVar1 = *(undefined **)(param_1 + 0x10);
    if ((puVar1 != *(undefined **)(PTR_PTR_00513754 + 0x10)) && (puVar1 != PTR_DAT_513734)) {
      _free(puVar1);
    }
    puVar1 = *(undefined **)(param_1 + 0x14);
    if ((puVar1 != *(undefined **)(PTR_PTR_00513754 + 0x14)) && (puVar1 != PTR_DAT_513738)) {
      _free(puVar1);
    }
    puVar1 = *(undefined **)(param_1 + 0x18);
    if ((puVar1 != *(undefined **)(PTR_PTR_00513754 + 0x18)) && (puVar1 != PTR_DAT_51373c)) {
      _free(puVar1);
    }
    puVar1 = *(undefined **)(param_1 + 0x1c);
    if ((puVar1 != *(undefined **)(PTR_PTR_00513754 + 0x1c)) && (puVar1 != PTR_DAT_513740)) {
      _free(puVar1);
    }
    puVar1 = *(undefined **)(param_1 + 0x20);
    if ((puVar1 != *(undefined **)(PTR_PTR_00513754 + 0x20)) && (puVar1 != PTR_DAT_513744)) {
      _free(puVar1);
    }
    puVar1 = *(undefined **)(param_1 + 0x24);
    if ((puVar1 != *(undefined **)(PTR_PTR_00513754 + 0x24)) && (puVar1 != PTR_DAT_513748)) {
      _free(puVar1);
    }
  }
  return;
}

// ===== 0x486140  FUN_00486140  (70 байт)
/* Library Function - Single Match
    _strcspn
   
   Library: Visual Studio */

size_t __cdecl _strcspn(char *_Str,char *_Control)

{
  byte bVar1;
  size_t sVar2;
  byte abStack_28 [32];
  
  abStack_28[0x1c] = 0;
  abStack_28[0x1d] = 0;
  abStack_28[0x1e] = 0;
  abStack_28[0x1f] = 0;
  abStack_28[0x18] = 0;
  abStack_28[0x19] = 0;
  abStack_28[0x1a] = 0;
  abStack_28[0x1b] = 0;
  abStack_28[0x14] = 0;
  abStack_28[0x15] = 0;
  abStack_28[0x16] = 0;
  abStack_28[0x17] = 0;
  abStack_28[0x10] = 0;
  abStack_28[0x11] = 0;
  abStack_28[0x12] = 0;
  abStack_28[0x13] = 0;
  abStack_28[0xc] = 0;
  abStack_28[0xd] = 0;
  abStack_28[0xe] = 0;
  abStack_28[0xf] = 0;
  abStack_28[8] = 0;
  abStack_28[9] = 0;
  abStack_28[10] = 0;
  abStack_28[0xb] = 0;
  abStack_28[4] = 0;
  abStack_28[5] = 0;
  abStack_28[6] = 0;
  abStack_28[7] = 0;
  abStack_28[0] = 0;
  abStack_28[1] = 0;
  abStack_28[2] = 0;
  abStack_28[3] = 0;
  while( true ) {
    bVar1 = *_Control;
    if (bVar1 == 0) break;
    _Control = _Control + 1;
    abStack_28[(int)(uint)bVar1 >> 3] = abStack_28[(int)(uint)bVar1 >> 3] | '\x01' << (bVar1 & 7);
  }
  sVar2 = 0xffffffff;
  do {
    sVar2 = sVar2 + 1;
    bVar1 = *_Str;
    if (bVar1 == 0) {
      return sVar2;
    }
    _Str = _Str + 1;
  } while ((abStack_28[(int)(uint)bVar1 >> 3] >> (bVar1 & 7) & 1) == 0);
  return sVar2;
}

// ===== 0x486250  FUN_00486250  (57 байт)
/* Library Function - Single Match
    _strncmp
   
   Libraries: Visual Studio 2003 Debug, Visual Studio 2003 Release */

int __cdecl _strncmp(char *_Str1,char *_Str2,size_t _MaxCount)

{
  char cVar1;
  char cVar2;
  size_t sVar3;
  int iVar4;
  uint uVar5;
  char *pcVar6;
  char *pcVar7;
  
  uVar5 = 0;
  sVar3 = _MaxCount;
  pcVar6 = _Str1;
  if (_MaxCount != 0) {
    do {
      if (sVar3 == 0) break;
      sVar3 = sVar3 - 1;
      cVar1 = *pcVar6;
      pcVar6 = pcVar6 + 1;
    } while (cVar1 != '\0');
    iVar4 = _MaxCount - sVar3;
    do {
      pcVar6 = _Str2;
      pcVar7 = _Str1;
      if (iVar4 == 0) break;
      iVar4 = iVar4 + -1;
      pcVar7 = _Str1 + 1;
      pcVar6 = _Str2 + 1;
      cVar2 = *_Str1;
      cVar1 = *_Str2;
      _Str2 = pcVar6;
      _Str1 = pcVar7;
    } while (cVar1 == cVar2);
    uVar5 = 0;
    if ((byte)pcVar6[-1] <= (byte)pcVar7[-1]) {
      if (pcVar6[-1] == pcVar7[-1]) {
        return 0;
      }
      uVar5 = 0xfffffffe;
    }
    uVar5 = ~uVar5;
  }
  return uVar5;
}

// ===== 0x486290  FUN_00486290  (64 байт)
/* Library Function - Single Match
    _strpbrk
   
   Library: Visual Studio */

char * __cdecl _strpbrk(char *_Str,char *_Control)

{
  byte bVar1;
  byte *pbVar2;
  byte abStack_28 [32];
  
  abStack_28[0x1c] = 0;
  abStack_28[0x1d] = 0;
  abStack_28[0x1e] = 0;
  abStack_28[0x1f] = 0;
  abStack_28[0x18] = 0;
  abStack_28[0x19] = 0;
  abStack_28[0x1a] = 0;
  abStack_28[0x1b] = 0;
  abStack_28[0x14] = 0;
  abStack_28[0x15] = 0;
  abStack_28[0x16] = 0;
  abStack_28[0x17] = 0;
  abStack_28[0x10] = 0;
  abStack_28[0x11] = 0;
  abStack_28[0x12] = 0;
  abStack_28[0x13] = 0;
  abStack_28[0xc] = 0;
  abStack_28[0xd] = 0;
  abStack_28[0xe] = 0;
  abStack_28[0xf] = 0;
  abStack_28[8] = 0;
  abStack_28[9] = 0;
  abStack_28[10] = 0;
  abStack_28[0xb] = 0;
  abStack_28[4] = 0;
  abStack_28[5] = 0;
  abStack_28[6] = 0;
  abStack_28[7] = 0;
  abStack_28[0] = 0;
  abStack_28[1] = 0;
  abStack_28[2] = 0;
  abStack_28[3] = 0;
  while( true ) {
    bVar1 = *_Control;
    if (bVar1 == 0) break;
    _Control = _Control + 1;
    abStack_28[(int)(uint)bVar1 >> 3] = abStack_28[(int)(uint)bVar1 >> 3] | '\x01' << (bVar1 & 7);
  }
  do {
    pbVar2 = (byte *)_Str;
    bVar1 = *pbVar2;
    if (bVar1 == 0) {
      return (char *)0x0;
    }
    _Str = (char *)(pbVar2 + 1);
  } while ((abStack_28[(int)(uint)bVar1 >> 3] >> (bVar1 & 7) & 1) == 0);
  return (char *)pbVar2;
}

// ===== 0x4862d0  FUN_004862d0  (47 байт)
undefined4 FUN_004862d0(void)

{
  int in_EAX;
  
  if (in_EAX == 0x3a4) {
    return 0x411;
  }
  if (in_EAX == 0x3a8) {
    return 0x804;
  }
  if (in_EAX == 0x3b5) {
    return 0x412;
  }
  if (in_EAX != 0x3b6) {
    return 0;
  }
  return 0x404;
}

// ===== 0x4862ff  FUN_004862ff  (41 байт)
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    _setSBCS
   
   Library: Visual Studio 2003 Release */

void __cdecl setSBCS(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = (undefined4 *)&DAT_51d620;
  for (iVar1 = 0x40; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined1 *)puVar2 = 0;
  DAT_51d724 = 0;
  DAT_51d610 = 0;
  DAT_51d608 = 0;
  _DAT_51d730 = 0;
  DAT_51d734 = 0;
  DAT_51d738 = 0;
  return;
}

// ===== 0x486328  FUN_00486328  (402 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_00486328(void)

{
  BOOL BVar1;
  uint uVar2;
  undefined1 uVar3;
  char cVar4;
  uint uVar5;
  uint uVar6;
  BYTE *pBVar7;
  undefined4 *puVar8;
  uint unaff_retaddr;
  _locale_t _BError;
  ushort local_51c [256];
  undefined1 local_31c [256];
  undefined1 local_21c [256];
  undefined4 local_11c [64];
  _cpinfo local_1c;
  uint local_8;
  
  local_8 = DAT_512dfc ^ unaff_retaddr;
  BVar1 = GetCPInfo((UINT)DAT_51d724,&local_1c);
  if (BVar1 == 1) {
    uVar2 = 0;
    do {
      *(char *)((int)local_11c + uVar2) = (char)uVar2;
      uVar2 = uVar2 + 1;
    } while (uVar2 < 0x100);
    local_11c[0]._0_1_ = 0x20;
    if (local_1c.LeadByte[0] != 0) {
      pBVar7 = local_1c.LeadByte + 1;
      do {
        uVar2 = (uint)local_1c.LeadByte[0];
        if (uVar2 <= *pBVar7) {
          uVar5 = (*pBVar7 - uVar2) + 1;
          puVar8 = (undefined4 *)((int)local_11c + uVar2);
          for (uVar6 = uVar5 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
            *puVar8 = 0x20202020;
            puVar8 = puVar8 + 1;
          }
          for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
            *(undefined1 *)puVar8 = 0x20;
            puVar8 = (undefined4 *)((int)puVar8 + 1);
          }
        }
        local_1c.LeadByte[0] = pBVar7[1];
        pBVar7 = pBVar7 + 2;
      } while (local_1c.LeadByte[0] != 0);
    }
    BVar1 = 1;
    ___crtGetStringTypeA
              ((_locale_t)0x1,(DWORD)local_11c,(LPCSTR)0x100,(int)local_51c,DAT_51d724,
               (int)DAT_51d608,0);
    _BError = DAT_51d608;
    ___crtLCMapStringA(DAT_51d608,(LPCWSTR)0x100,(DWORD)local_11c,(LPCSTR)0x100,(int)local_21c,
                       (LPSTR)0x100,(int)DAT_51d724,0,BVar1);
    ___crtLCMapStringA(DAT_51d608,(LPCWSTR)0x200,(DWORD)local_11c,(LPCSTR)0x100,(int)local_31c,
                       (LPSTR)0x100,(int)DAT_51d724,0,(BOOL)_BError);
    uVar2 = 0;
    do {
      if ((local_51c[uVar2] & 1) == 0) {
        if ((local_51c[uVar2] & 2) != 0) {
          (&DAT_51d621)[uVar2] = (&DAT_51d621)[uVar2] | 0x20;
          uVar3 = local_31c[uVar2];
          goto LAB_0048643d;
        }
        (&DAT_51d740)[uVar2] = 0;
      }
      else {
        (&DAT_51d621)[uVar2] = (&DAT_51d621)[uVar2] | 0x10;
        uVar3 = local_21c[uVar2];
LAB_0048643d:
        (&DAT_51d740)[uVar2] = uVar3;
      }
      uVar2 = uVar2 + 1;
    } while (uVar2 < 0x100);
  }
  else {
    uVar2 = 0;
    do {
      if ((uVar2 < 0x41) || (0x5a < uVar2)) {
        if ((0x60 < uVar2) && (uVar2 < 0x7b)) {
          (&DAT_51d621)[uVar2] = (&DAT_51d621)[uVar2] | 0x20;
          cVar4 = (char)uVar2 + -0x20;
          goto LAB_00486480;
        }
        (&DAT_51d740)[uVar2] = 0;
      }
      else {
        (&DAT_51d621)[uVar2] = (&DAT_51d621)[uVar2] | 0x10;
        cVar4 = (char)uVar2 + ' ';
LAB_00486480:
        (&DAT_51d740)[uVar2] = cVar4;
      }
      uVar2 = uVar2 + 1;
    } while (uVar2 < 0x100);
  }
  return;
}

// ===== 0x4864ba  FUN_004864ba  (406 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 __cdecl FUN_004864ba(UINT param_1)

{
  BYTE *pBVar1;
  byte bVar2;
  byte bVar3;
  uint uVar4;
  BOOL BVar5;
  BYTE *pBVar6;
  int iVar7;
  int extraout_ECX;
  undefined4 extraout_ECX_00;
  int iVar8;
  byte *pbVar9;
  byte *pbVar10;
  undefined4 *puVar11;
  uint unaff_retaddr;
  _cpinfo local_20;
  uint local_c;
  uint local_8;
  
  local_8 = DAT_512dfc ^ unaff_retaddr;
  if (param_1 != 0) {
    iVar8 = 0;
    uVar4 = 0;
    do {
      if (*(UINT *)((int)&DAT_513778 + uVar4) == param_1) {
        puVar11 = (undefined4 *)&DAT_51d620;
        for (iVar7 = 0x40; iVar7 != 0; iVar7 = iVar7 + -1) {
          *puVar11 = 0;
          puVar11 = puVar11 + 1;
        }
        local_c = 0;
        *(undefined1 *)puVar11 = 0;
        pbVar9 = (byte *)(iVar8 * 0x30 + 0x513788);
        do {
          bVar3 = *pbVar9;
          pbVar10 = pbVar9;
          while ((bVar3 != 0 && (bVar2 = pbVar10[1], bVar2 != 0))) {
            uVar4 = (uint)bVar3;
            if (uVar4 <= bVar2) {
              bVar3 = (&DAT_513770)[local_c];
              do {
                (&DAT_51d621)[uVar4] = (&DAT_51d621)[uVar4] | bVar3;
                uVar4 = uVar4 + 1;
              } while (uVar4 <= bVar2);
            }
            pbVar10 = pbVar10 + 2;
            bVar3 = *pbVar10;
          }
          local_c = local_c + 1;
          pbVar9 = pbVar9 + 8;
        } while (local_c < 4);
        DAT_51d724 = param_1;
        DAT_51d610 = 1;
        DAT_51d608 = FUN_004862d0();
        _DAT_51d730 = *(undefined4 *)(&DAT_51377c + extraout_ECX);
        DAT_51d734 = *(undefined4 *)(&DAT_513780 + extraout_ECX);
        DAT_51d738 = *(undefined4 *)(&DAT_513784 + extraout_ECX);
        goto LAB_00486634;
      }
      uVar4 = uVar4 + 0x30;
      iVar8 = iVar8 + 1;
    } while (uVar4 < 0xf0);
    BVar5 = GetCPInfo(param_1,&local_20);
    if (BVar5 == 1) {
      puVar11 = (undefined4 *)&DAT_51d620;
      for (iVar8 = 0x40; iVar8 != 0; iVar8 = iVar8 + -1) {
        *puVar11 = 0;
        puVar11 = puVar11 + 1;
      }
      *(undefined1 *)puVar11 = 0;
      DAT_51d724 = param_1;
      DAT_51d608 = 0;
      if (local_20.MaxCharSize < 2) {
        DAT_51d610 = 0;
      }
      else {
        if (local_20.LeadByte[0] != '\0') {
          pBVar6 = local_20.LeadByte + 1;
          do {
            bVar3 = *pBVar6;
            if (bVar3 == 0) break;
            for (uVar4 = (uint)pBVar6[-1]; uVar4 <= bVar3; uVar4 = uVar4 + 1) {
              (&DAT_51d621)[uVar4] = (&DAT_51d621)[uVar4] | 4;
            }
            pBVar1 = pBVar6 + 1;
            pBVar6 = pBVar6 + 2;
          } while (*pBVar1 != 0);
        }
        uVar4 = 1;
        do {
          (&DAT_51d621)[uVar4] = (&DAT_51d621)[uVar4] | 8;
          uVar4 = uVar4 + 1;
        } while (uVar4 < 0xff);
        DAT_51d608 = FUN_004862d0();
        DAT_51d610 = extraout_ECX_00;
      }
      _DAT_51d730 = 0;
      DAT_51d734 = 0;
      DAT_51d738 = 0;
      goto LAB_00486634;
    }
    if (DAT_51bde8 == 0) {
      return 0xffffffff;
    }
  }
  setSBCS();
LAB_00486634:
  FUN_00486328();
  return 0;
}

// ===== 0x486650  FUN_00486650  (327 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    __setmbcp
   
   Library: Visual Studio 2003 Release */

int __cdecl __setmbcp(int _CodePage)

{
  int *_Memory;
  int iVar1;
  int local_20;
  
  local_20 = -1;
  __lock(0xd);
  DAT_51bde8 = 0;
  if (_CodePage == -2) {
    DAT_51bde8 = 1;
    _CodePage = GetOEMCP();
  }
  else if (_CodePage == -3) {
    DAT_51bde8 = 1;
    _CodePage = GetACP();
  }
  else if (_CodePage == -4) {
    DAT_51bde8 = 1;
    _CodePage = DAT_51bd78;
  }
  if (_CodePage == DAT_51d724) {
    local_20 = 0;
  }
  else {
    if ((DAT_51d60c == (int *)0x0) || (_Memory = DAT_51d60c, *DAT_51d60c != 0)) {
      _Memory = _malloc(0x220);
    }
    if ((_Memory != (int *)0x0) && (local_20 = FUN_004864ba(_CodePage), local_20 == 0)) {
      *_Memory = 0;
      _Memory[1] = DAT_51d724;
      _Memory[2] = DAT_51d610;
      _Memory[3] = DAT_51d608;
      for (iVar1 = 0; iVar1 < 5; iVar1 = iVar1 + 1) {
        *(undefined2 *)((int)_Memory + iVar1 * 2 + 0x10) = (&DAT_51d730)[iVar1];
      }
      for (iVar1 = 0; iVar1 < 0x101; iVar1 = iVar1 + 1) {
        *(undefined1 *)(iVar1 + 0x1c + (int)_Memory) = (&DAT_51d620)[iVar1];
      }
      for (iVar1 = 0; DAT_51d60c = _Memory, iVar1 < 0x100; iVar1 = iVar1 + 1) {
        *(undefined1 *)(iVar1 + 0x11d + (int)_Memory) = (&DAT_51d740)[iVar1];
      }
    }
    if ((local_20 == -1) && (_Memory != DAT_51d60c)) {
      _free(_Memory);
    }
  }
  FUN_00486797();
  return local_20;
}

// ===== 0x486797  FUN_00486797  (9 байт)
void FUN_00486797(void)

{
  FUN_00481766(0xd);
  return;
}

// ===== 0x4867a0  FUN_004867a0  (30 байт)
/* Library Function - Single Match
    ___initmbctable
   
   Library: Visual Studio 2003 Release */

undefined4 ___initmbctable(void)

{
  if (DAT_51e9ac == 0) {
    __setmbcp(-3);
    DAT_51e9ac = 1;
  }
  return 0;
}

// ===== 0x4867be  FUN_004867be  (249 байт)
/* Library Function - Single Match
    ___crtMessageBoxA
   
   Library: Visual Studio 2003 Release */

int __cdecl ___crtMessageBoxA(LPCSTR _LpText,LPCSTR _LpCaption,UINT _UType)

{
  HMODULE hModule;
  int iVar1;
  int iVar2;
  undefined1 local_14 [8];
  byte local_c;
  undefined1 local_8 [4];
  
  iVar2 = 0;
  if (DAT_51bdec == (FARPROC)0x0) {
    hModule = LoadLibraryA("user32.dll");
    if ((hModule == (HMODULE)0x0) ||
       (DAT_51bdec = GetProcAddress(hModule,"MessageBoxA"), DAT_51bdec == (FARPROC)0x0)) {
      return 0;
    }
    DAT_51bdf0 = GetProcAddress(hModule,"GetActiveWindow");
    DAT_51bdf4 = GetProcAddress(hModule,"GetLastActivePopup");
    if ((DAT_51baa0 == 2) &&
       (DAT_51bdfc = GetProcAddress(hModule,"GetUserObjectInformationA"),
       DAT_51bdfc != (FARPROC)0x0)) {
      DAT_51bdf8 = GetProcAddress(hModule,"GetProcessWindowStation");
    }
  }
  if ((DAT_51bdf8 == (FARPROC)0x0) ||
     (((iVar1 = (*DAT_51bdf8)(), iVar1 != 0 &&
       (iVar1 = (*DAT_51bdfc)(iVar1,1,local_14,0xc,local_8), iVar1 != 0)) && ((local_c & 1) != 0))
     )) {
    if (((DAT_51bdf0 != (FARPROC)0x0) && (iVar2 = (*DAT_51bdf0)(), iVar2 != 0)) &&
       (DAT_51bdf4 != (FARPROC)0x0)) {
      iVar2 = (*DAT_51bdf4)(iVar2);
    }
  }
  else if (DAT_51baac < 4) {
    _UType = _UType | 0x40000;
  }
  else {
    _UType = _UType | 0x200000;
  }
  iVar2 = (*DAT_51bdec)(iVar2,_LpText,_LpCaption,_UType);
  return iVar2;
}

// ===== 0x4868b7  FUN_004868b7  (49 байт)
undefined4 __cdecl FUN_004868b7(byte param_1,uint param_2,byte param_3)

{
  uint uVar1;
  
  if (((&DAT_51d621)[param_1] & param_3) == 0) {
    if (param_2 == 0) {
      uVar1 = 0;
    }
    else {
      uVar1 = *(ushort *)(&DAT_4e5e6a + (uint)param_1 * 2) & param_2;
    }
    if (uVar1 == 0) {
      return 0;
    }
  }
  return 1;
}

// ===== 0x4868e8  FUN_004868e8  (17 байт)
void __cdecl FUN_004868e8(byte param_1)

{
  FUN_004868b7(param_1,0,4);
  return;
}

// ===== 0x4868f9  FUN_004868f9  (28 байт)
/* Library Function - Multiple Matches With Different Base Names
    int __cdecl _ValidateRead(void const *,unsigned int)
    int __cdecl _ValidateWrite(void *,unsigned int)
   
   Library: Visual Studio 2003 Release */

bool __cdecl FID_conflict__ValidateRead(void *param_1,UINT_PTR param_2)

{
  BOOL BVar1;
  
  BVar1 = IsBadReadPtr(param_1,param_2);
  return BVar1 == 0;
}

// ===== 0x486915  FUN_00486915  (28 байт)
/* Library Function - Multiple Matches With Different Base Names
    int __cdecl _ValidateRead(void const *,unsigned int)
    int __cdecl _ValidateWrite(void *,unsigned int)
   
   Library: Visual Studio 2003 Release */

bool __cdecl FID_conflict__ValidateRead(LPVOID param_1,UINT_PTR param_2)

{
  BOOL BVar1;
  
  BVar1 = IsBadWritePtr(param_1,param_2);
  return BVar1 == 0;
}

// ===== 0x486931  FUN_00486931  (24 байт)
/* Library Function - Single Match
    int __cdecl _ValidateExecute(int (__stdcall*)(void))
   
   Library: Visual Studio 2003 Release */

int __cdecl _ValidateExecute(_func_int *param_1)

{
  BOOL BVar1;
  
  BVar1 = IsBadCodePtr((FARPROC)param_1);
  return (uint)(BVar1 == 0);
}

// ===== 0x486949  FUN_00486949  (73 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

long __cdecl FUN_00486949(LCID param_1)

{
  int iVar1;
  long lVar2;
  uint unaff_retaddr;
  CHAR local_10 [6];
  undefined1 local_a;
  uint local_8;
  
  local_8 = DAT_512dfc ^ unaff_retaddr;
  local_a = 0;
  iVar1 = GetLocaleInfoA(param_1,0x1004,local_10,6);
  if (iVar1 == 0) {
    lVar2 = -1;
  }
  else {
    lVar2 = _atol(local_10);
  }
  return lVar2;
}

// ===== 0x486992  FUN_00486992  (440 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */

LPSTR __cdecl
FUN_00486992(UINT param_1,UINT param_2,char *param_3,size_t *param_4,LPSTR param_5,int param_6)

{
  BOOL BVar1;
  size_t sVar2;
  int iVar3;
  size_t sVar4;
  uint unaff_retaddr;
  LPCWSTR local_4c;
  size_t local_48;
  _cpinfo local_44;
  int local_30;
  size_t local_2c;
  int local_28;
  LPSTR local_24;
  uint local_20;
  undefined1 *local_1c;
  undefined4 uStack_c;
  undefined *local_8;
  
  local_8 = &DAT_4e6c38;
  uStack_c = 0x48699e;
  local_20 = DAT_512dfc ^ unaff_retaddr;
  local_24 = (LPSTR)0x0;
  local_28 = 0;
  sVar4 = *param_4;
  local_30 = 0;
  local_2c = sVar4;
  if (param_1 != param_2) {
    BVar1 = GetCPInfo(param_1,&local_44);
    if ((((BVar1 != 0) && (local_44.MaxCharSize == 1)) &&
        (BVar1 = GetCPInfo(param_2,&local_44), BVar1 != 0)) && (local_44.MaxCharSize == 1)) {
      local_30 = 1;
    }
    if ((local_30 != 0) && (local_48 = sVar4, sVar4 == 0xffffffff)) {
      sVar2 = _strlen(param_3);
      local_48 = sVar2 + 1;
    }
    if ((local_30 == 0) &&
       (local_48 = MultiByteToWideChar(param_1,1,param_3,sVar4,(LPWSTR)0x0,0), local_48 == 0)) {
      return (LPSTR)0x0;
    }
    local_8 = (undefined *)0x0;
    local_1c = &stack0xffffffa8;
    local_4c = (LPCWSTR)&stack0xffffffa8;
    _memset(&stack0xffffffa8,0,local_48 * 2);
    local_8 = (undefined *)0xffffffff;
    if (&stack0x00000000 == (undefined1 *)0x58) {
      local_4c = _calloc(2,local_48);
      if (local_4c == (LPCWSTR)0x0) {
        return (LPSTR)0x0;
      }
      local_28 = 1;
    }
    iVar3 = MultiByteToWideChar(param_1,1,param_3,local_2c,local_4c,local_48);
    if (iVar3 != 0) {
      if (param_5 == (LPSTR)0x0) {
        if (((local_30 != 0) ||
            (local_48 = WideCharToMultiByte(param_2,0,local_4c,local_48,(LPSTR)0x0,0,(LPCSTR)0x0,
                                            (LPBOOL)0x0), local_48 != 0)) &&
           (local_24 = _calloc(1,local_48), local_24 != (LPSTR)0x0)) {
          sVar4 = WideCharToMultiByte(param_2,0,local_4c,local_48,local_24,local_48,(LPCSTR)0x0,
                                      (LPBOOL)0x0);
          if (sVar4 == 0) {
            _free(local_24);
            local_24 = (LPSTR)0x0;
          }
          else if (local_2c != 0xffffffff) {
            *param_4 = sVar4;
          }
        }
      }
      else {
        iVar3 = WideCharToMultiByte(param_2,0,local_4c,local_48,param_5,param_6,(LPCSTR)0x0,
                                    (LPBOOL)0x0);
        if (iVar3 != 0) {
          local_24 = param_5;
        }
      }
    }
  }
  if (local_28 != 0) {
    _free(local_4c);
  }
  return local_24;
}

// ===== 0x486b61  FUN_00486b61  (58 байт)
/* Library Function - Single Match
    _isdigit
   
   Library: Visual Studio 2003 Release */

int __cdecl _isdigit(int _C)

{
  _ptiddata p_Var1;
  pthreadlocinfo ptVar2;
  uint uVar3;
  void *extraout_ECX;
  void *extraout_ECX_00;
  void *this;
  
  p_Var1 = __getptd();
  ptVar2 = (pthreadlocinfo)p_Var1->_tfpecode;
  this = extraout_ECX;
  if (ptVar2 != (pthreadlocinfo)PTR_DAT_51311c) {
    ptVar2 = ___updatetlocinfo();
    this = extraout_ECX_00;
  }
  if (1 < (int)ptVar2->lc_category[1].refcount) {
    uVar3 = FUN_004823db(this,(int)ptVar2,_C,4);
    return uVar3;
  }
  return *(byte *)((int)ptVar2->lc_category[3].refcount + _C * 2) & 4;
}

// ===== 0x486b9b  FUN_00486b9b  (200 байт)
uint __thiscall FUN_00486b9b(void *this,uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  LPCSTR _LpSrcStr;
  int iVar4;
  BOOL unaff_EDI;
  undefined4 local_8;
  
  uVar2 = param_2;
  uVar1 = param_1;
  if ((*(int *)(param_1 + 0x14) == 0) || ((*(int *)(param_1 + 0x24) != 0 && (param_2 < 0x80)))) {
    if ((0x40 < (int)param_2) && ((int)param_2 < 0x5b)) {
      return param_2 + 0x20;
    }
  }
  else {
    local_8 = this;
    if (param_2 < 0x100) {
      if (*(int *)(param_1 + 0x28) < 2) {
        uVar3 = *(byte *)(*(int *)(param_1 + 0x48) + param_2 * 2) & 1;
      }
      else {
        uVar3 = FUN_004823db(this,param_1,param_2,1);
      }
      if (uVar3 == 0) {
        return uVar2;
      }
    }
    if ((*(byte *)(*(int *)(uVar1 + 0x48) + 1 + ((int)uVar2 >> 8 & 0xffU) * 2) & 0x80) == 0) {
      param_1 = CONCAT31((int3)(param_1 >> 8),(char)uVar2) & 0xffff00ff;
      _LpSrcStr = (LPCSTR)0x1;
    }
    else {
      uVar3 = param_1 >> 0x10;
      param_1._0_2_ = CONCAT11((char)uVar2,(char)(uVar2 >> 8));
      param_1 = CONCAT22((short)uVar3,(undefined2)param_1) & 0xff00ffff;
      _LpSrcStr = (LPCSTR)0x2;
    }
    iVar4 = ___crtLCMapStringA(*(_locale_t *)(uVar1 + 0x14),(LPCWSTR)0x100,(DWORD)&param_1,_LpSrcStr
                               ,(int)&local_8,(LPSTR)0x3,*(int *)(uVar1 + 4),1,unaff_EDI);
    if (iVar4 != 0) {
      if (iVar4 != 1) {
        return (uint)CONCAT11((undefined1)local_8,local_8._1_1_);
      }
      return (uint)local_8 & 0xff;
    }
  }
  return uVar2;
}

// ===== 0x486c63  FUN_00486c63  (34 байт)
/* Library Function - Single Match
    _tolower
   
   Library: Visual Studio 2003 Release */

int __cdecl _tolower(int _C)

{
  _ptiddata p_Var1;
  pthreadlocinfo ptVar2;
  uint uVar3;
  void *extraout_ECX;
  void *extraout_ECX_00;
  void *this;
  
  p_Var1 = __getptd();
  ptVar2 = (pthreadlocinfo)p_Var1->_tfpecode;
  this = extraout_ECX;
  if (ptVar2 != (pthreadlocinfo)PTR_DAT_51311c) {
    ptVar2 = ___updatetlocinfo();
    this = extraout_ECX_00;
  }
  uVar3 = FUN_00486b9b(this,(uint)ptVar2,_C);
  return uVar3;
}

// ===== 0x486c85  FUN_00486c85  (50 байт)
/* Library Function - Single Match
    __ZeroTail
   
   Library: Visual Studio 2003 Release */

undefined4 __cdecl __ZeroTail(int param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = param_2 / 0x20;
  uVar1 = *(uint *)(param_1 + iVar2 * 4) & ~(-1 << (0x1fU - (char)(param_2 % 0x20) & 0x1f));
  while( true ) {
    if (uVar1 != 0) {
      return 0;
    }
    iVar2 = iVar2 + 1;
    if (2 < iVar2) break;
    uVar1 = *(uint *)(param_1 + iVar2 * 4);
  }
  return 1;
}

// ===== 0x486cb7  FUN_00486cb7  (77 байт)
/* Library Function - Single Match
    __IncMan
   
   Library: Visual Studio 2003 Release */

void __cdecl __IncMan(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  uint *puVar3;
  
  puVar3 = (uint *)(param_1 + (param_2 / 0x20) * 4);
  iVar1 = ___addl(*puVar3,1 << (0x1fU - (char)(param_2 % 0x20) & 0x1f),puVar3);
  iVar2 = param_2 / 0x20 + -1;
  if (-1 < iVar2) {
    puVar3 = (uint *)(param_1 + iVar2 * 4);
    do {
      if (iVar1 == 0) {
        return;
      }
      iVar1 = ___addl(*puVar3,1,puVar3);
      iVar2 = iVar2 + -1;
      puVar3 = puVar3 + -1;
    } while (-1 < iVar2);
  }
  return;
}

// ===== 0x486d04  FUN_00486d04  (114 байт)
/* Library Function - Single Match
    __RoundMan
   
   Library: Visual Studio 2003 Release */

undefined4 __cdecl __RoundMan(int param_1,int param_2)

{
  uint *puVar1;
  int iVar2;
  int iVar3;
  byte bVar4;
  undefined4 *puVar5;
  undefined4 local_8;
  
  local_8 = 0;
  iVar2 = param_2 / 0x20;
  bVar4 = 0x1f - (char)(param_2 % 0x20);
  if (((*(uint *)(param_1 + iVar2 * 4) & 1 << (bVar4 & 0x1f)) != 0) &&
     (iVar3 = __ZeroTail(param_1,param_2), iVar3 == 0)) {
    local_8 = __IncMan(param_1,param_2 + -1);
  }
  puVar1 = (uint *)(param_1 + iVar2 * 4);
  *puVar1 = *puVar1 & -1 << (bVar4 & 0x1f);
  iVar2 = iVar2 + 1;
  if (iVar2 < 3) {
    puVar5 = (undefined4 *)(param_1 + iVar2 * 4);
    for (iVar3 = 3 - iVar2; iVar3 != 0; iVar3 = iVar3 + -1) {
      *puVar5 = 0;
      puVar5 = puVar5 + 1;
    }
  }
  return local_8;
}

// ===== 0x486d76  FUN_00486d76  (27 байт)
/* Library Function - Single Match
    __CopyMan
   
   Library: Visual Studio 2003 Release */

void __cdecl __CopyMan(int param_1,undefined4 *param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 3;
  iVar1 = param_1 - (int)param_2;
  do {
    *(undefined4 *)(iVar1 + (int)param_2) = *param_2;
    param_2 = param_2 + 1;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  return;
}

// ===== 0x486d91  FUN_00486d91  (25 байт)
/* Library Function - Single Match
    __IsZeroMan
   
   Library: Visual Studio 2003 Release */

undefined4 __cdecl __IsZeroMan(int param_1)

{
  int iVar1;
  
  iVar1 = 0;
  do {
    if (*(int *)(param_1 + iVar1 * 4) != 0) {
      return 0;
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 < 3);
  return 1;
}

// ===== 0x486daa  FUN_00486daa  (123 байт)
/* Library Function - Single Match
    __ShrMan
   
   Library: Visual Studio 2003 Release */

void __cdecl __ShrMan(int param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  byte bVar3;
  undefined4 *puVar4;
  uint local_8;
  
  bVar3 = (byte)(param_2 % 0x20);
  iVar2 = 0;
  local_8 = 0;
  do {
    uVar1 = *(uint *)(param_1 + iVar2 * 4);
    *(uint *)(param_1 + iVar2 * 4) = uVar1 >> (bVar3 & 0x1f) | local_8;
    local_8 = (uVar1 & ~(-1 << (bVar3 & 0x1f))) << (0x20 - bVar3 & 0x1f);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 3);
  iVar2 = 2;
  puVar4 = (undefined4 *)(param_1 + (2 - param_2 / 0x20) * 4);
  do {
    if (iVar2 < param_2 / 0x20) {
      *(undefined4 *)(param_1 + iVar2 * 4) = 0;
    }
    else {
      *(undefined4 *)(param_1 + iVar2 * 4) = *puVar4;
    }
    iVar2 = iVar2 + -1;
    puVar4 = puVar4 + -1;
  } while (-1 < iVar2);
  return;
}

// ===== 0x486e25  FUN_00486e25  (344 байт)
/* Library Function - Single Match
    __ld12cvt
   
   Library: Visual Studio 2003 Release */

undefined4 __cdecl __ld12cvt(ushort *param_1,uint *param_2,int *param_3)

{
  ushort uVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  undefined4 local_1c [3];
  uint local_10;
  uint local_c;
  int local_8;
  
  uVar1 = param_1[5];
  local_10 = *(uint *)(param_1 + 3);
  local_c = *(uint *)(param_1 + 1);
  local_8 = (uint)*param_1 << 0x10;
  uVar4 = uVar1 & 0x7fff;
  iVar5 = uVar4 - 0x3fff;
  if (iVar5 == -0x3fff) {
    iVar5 = 0;
    iVar2 = __IsZeroMan((int)&local_10);
    if (iVar2 != 0) {
LAB_00486f3d:
      uVar3 = 0;
      goto LAB_00486f3f;
    }
    local_10 = 0;
    local_c = 0;
  }
  else {
    __CopyMan((int)local_1c,&local_10);
    iVar2 = __RoundMan((int)&local_10,param_3[2]);
    if (iVar2 != 0) {
      iVar5 = uVar4 - 0x3ffe;
    }
    iVar2 = param_3[1];
    if (iVar5 < iVar2 - param_3[2]) {
      local_10 = 0;
      local_c = 0;
    }
    else {
      if (iVar2 < iVar5) {
        if (*param_3 <= iVar5) {
          local_c = 0;
          local_8 = 0;
          local_10 = 0x80000000;
          __ShrMan((int)&local_10,param_3[3]);
          iVar5 = param_3[5] + *param_3;
          uVar3 = 1;
          goto LAB_00486f3f;
        }
        local_10 = local_10 & 0x7fffffff;
        iVar5 = param_3[5] + iVar5;
        __ShrMan((int)&local_10,param_3[3]);
        goto LAB_00486f3d;
      }
      __CopyMan((int)&local_10,local_1c);
      __ShrMan((int)&local_10,iVar2 - iVar5);
      __RoundMan((int)&local_10,param_3[2]);
      __ShrMan((int)&local_10,param_3[3] + 1);
    }
  }
  iVar5 = 0;
  uVar3 = 2;
LAB_00486f3f:
  local_10 = iVar5 << (0x1fU - (char)param_3[3] & 0x1f) |
             -(uint)((uVar1 & 0x8000) != 0) & 0x80000000 | local_10;
  if (param_3[4] == 0x40) {
    param_2[1] = local_10;
    *param_2 = local_c;
  }
  else if (param_3[4] == 0x20) {
    *param_2 = local_10;
  }
  return uVar3;
}

// ===== 0x486f7d  FUN_00486f7d  (22 байт)
/* Library Function - Multiple Matches With Different Base Names
    __ld12tod
    __ld12tof
   
   Library: Visual Studio 2003 Release */

INTRNCVT_STATUS __cdecl FID_conflict___ld12tod(_LDBL12 *_Ifp,_CRT_DOUBLE *_D)

{
  INTRNCVT_STATUS IVar1;
  
  IVar1 = __ld12cvt((ushort *)_Ifp,(uint *)_D,(int *)&DAT_513868);
  return IVar1;
}

// ===== 0x486f93  FUN_00486f93  (22 байт)
/* Library Function - Multiple Matches With Different Base Names
    __ld12tod
    __ld12tof
   
   Library: Visual Studio 2003 Release */

INTRNCVT_STATUS __cdecl FID_conflict___ld12tod(_LDBL12 *_Ifp,_CRT_DOUBLE *_D)

{
  INTRNCVT_STATUS IVar1;
  
  IVar1 = __ld12cvt((ushort *)_Ifp,(uint *)_D,(int *)&DAT_513880);
  return IVar1;
}

// ===== 0x486fa9  FUN_00486fa9  (67 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __cdecl FUN_00486fa9(_CRT_DOUBLE *param_1,byte *param_2)

{
  uint unaff_retaddr;
  _LDBL12 local_18;
  int local_c;
  uint local_8;
  
  local_8 = DAT_512dfc ^ unaff_retaddr;
  FUN_00487b64((undefined2 *)&local_18,&local_c,param_2,0,0,0,0);
  FID_conflict___ld12tod(&local_18,param_1);
  return;
}

// ===== 0x486fec  FUN_00486fec  (67 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __cdecl FUN_00486fec(_CRT_DOUBLE *param_1,byte *param_2)

{
  uint unaff_retaddr;
  _LDBL12 local_18;
  int local_c;
  uint local_8;
  
  local_8 = DAT_512dfc ^ unaff_retaddr;
  FUN_00487b64((undefined2 *)&local_18,&local_c,param_2,0,0,0,0);
  FID_conflict___ld12tod(&local_18,param_1);
  return;
}

// ===== 0x48702f  FUN_0048702f  (119 байт)
void __cdecl FUN_0048702f(char *param_1,int param_2,int param_3)

{
  char *_Str;
  char *_Dst;
  char *pcVar1;
  size_t sVar2;
  char *pcVar3;
  char cVar4;
  
  _Dst = param_1;
  pcVar3 = *(char **)(param_3 + 0xc);
  _Str = param_1 + 1;
  *param_1 = '0';
  pcVar1 = _Str;
  if (0 < param_2) {
    param_1 = (char *)param_2;
    param_2 = 0;
    do {
      cVar4 = *pcVar3;
      if (cVar4 == '\0') {
        cVar4 = '0';
      }
      else {
        pcVar3 = pcVar3 + 1;
      }
      *pcVar1 = cVar4;
      pcVar1 = pcVar1 + 1;
      param_1 = param_1 + -1;
    } while (param_1 != (char *)0x0);
  }
  *pcVar1 = '\0';
  if ((-1 < param_2) && ('4' < *pcVar3)) {
    while (pcVar1 = pcVar1 + -1, *pcVar1 == '9') {
      *pcVar1 = '0';
    }
    *pcVar1 = *pcVar1 + '\x01';
  }
  if (*_Dst == '1') {
    *(int *)(param_3 + 4) = *(int *)(param_3 + 4) + 1;
  }
  else {
    sVar2 = _strlen(_Str);
    _memmove(_Dst,_Str,sVar2 + 1);
  }
  return;
}

// ===== 0x4870a6  FUN_004870a6  (186 байт)
/* Library Function - Single Match
    ___dtold
   
   Library: Visual Studio 2003 Release */

void __cdecl ___dtold(uint *param_1,uint *param_2)

{
  ushort uVar1;
  uint uVar2;
  ushort uVar3;
  ushort uVar4;
  uint local_8;
  
  uVar1 = *(ushort *)((int)param_2 + 6);
  local_8 = 0x80000000;
  uVar3 = uVar1 >> 4;
  uVar4 = uVar3 & 0x7ff;
  uVar2 = *param_2;
  if ((uVar3 & 0x7ff) == 0) {
    if (((param_2[1] & 0xfffff) == 0) && (uVar2 == 0)) {
      param_1[1] = 0;
      *param_1 = 0;
      *(undefined2 *)(param_1 + 2) = 0;
      return;
    }
    uVar4 = uVar4 + 0x3c01;
    local_8 = 0;
  }
  else if (uVar4 == 0x7ff) {
    uVar4 = 0x7fff;
  }
  else {
    uVar4 = uVar4 + 0x3c00;
  }
  param_1[1] = uVar2 >> 0x15 | (param_2[1] & 0xfffff) << 0xb | local_8;
  *param_1 = uVar2 << 0xb;
  while (local_8 == 0) {
    uVar2 = param_1[1];
    uVar4 = uVar4 - 1;
    param_1[1] = uVar2 << 1 | *param_1 >> 0x1f;
    *param_1 = *param_1 * 2;
    local_8 = uVar2 << 1 & 0x80000000;
  }
  *(ushort *)(param_1 + 2) = uVar1 & 0x8000 | uVar4;
  return;
}

// ===== 0x487160  FUN_00487160  (114 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

int * __cdecl FUN_00487160(undefined4 param_1,undefined4 param_2,int *param_3,uint *param_4)

{
  int *piVar1;
  uint *puVar2;
  int iVar3;
  uint unaff_retaddr;
  undefined4 in_stack_ffffffb8;
  undefined2 uVar4;
  short local_30;
  char local_2e;
  uint local_2c [6];
  uint local_14;
  uint uStack_10;
  undefined2 uStack_c;
  uint local_8;
  
  uVar4 = (undefined2)((uint)in_stack_ffffffb8 >> 0x10);
  local_8 = DAT_512dfc ^ unaff_retaddr;
  ___dtold(&local_14,&param_1);
  iVar3 = FUN_00487f9e(local_14,uStack_10,(short *)CONCAT22(uVar4,uStack_c),0x11,0,&local_30);
  puVar2 = param_4;
  piVar1 = param_3;
  param_3[2] = iVar3;
  *param_3 = (int)local_2e;
  param_3[1] = (int)local_30;
  FUN_004818c0(param_4,local_2c);
  piVar1[3] = (int)puVar2;
  return piVar1;
}

// ===== 0x4871d2  FUN_004871d2  (9 байт)
void FUN_004871d2(void)

{
  __amsg_exit(2);
  return;
}

// ===== 0x4871db  FUN_004871db  (146 байт)
/* Library Function - Single Match
    __abstract_cw
   
   Library: Visual Studio 2003 Release */

uint __abstract_cw(void)

{
  uint uVar1;
  ushort uVar2;
  ushort unaff_BX;
  
  uVar1 = 0;
  if ((unaff_BX & 1) != 0) {
    uVar1 = 0x10;
  }
  if ((unaff_BX & 4) != 0) {
    uVar1 = uVar1 | 8;
  }
  if ((unaff_BX & 8) != 0) {
    uVar1 = uVar1 | 4;
  }
  if ((unaff_BX & 0x10) != 0) {
    uVar1 = uVar1 | 2;
  }
  if ((unaff_BX & 0x20) != 0) {
    uVar1 = uVar1 | 1;
  }
  if ((unaff_BX & 2) != 0) {
    uVar1 = uVar1 | 0x80000;
  }
  uVar2 = unaff_BX & 0xc00;
  if ((unaff_BX & 0xc00) != 0) {
    if (uVar2 == 0x400) {
      uVar1 = uVar1 | 0x100;
    }
    else if (uVar2 == 0x800) {
      uVar1 = uVar1 | 0x200;
    }
    else if (uVar2 == 0xc00) {
      uVar1 = uVar1 | 0x300;
    }
  }
  if ((unaff_BX & 0x300) == 0) {
    uVar1 = uVar1 | 0x20000;
  }
  else if ((unaff_BX & 0x300) == 0x200) {
    uVar1 = uVar1 | 0x10000;
  }
  if ((unaff_BX & 0x1000) != 0) {
    uVar1 = uVar1 | 0x40000;
  }
  return uVar1;
}

// ===== 0x48726d  FUN_0048726d  (142 байт)
/* Library Function - Single Match
    __hw_cw
   
   Library: Visual Studio 2003 Release */

uint __hw_cw(void)

{
  uint uVar1;
  uint uVar2;
  uint unaff_EBX;
  
  uVar1 = (uint)((unaff_EBX & 0x10) != 0);
  if ((unaff_EBX & 8) != 0) {
    uVar1 = uVar1 | 4;
  }
  if ((unaff_EBX & 4) != 0) {
    uVar1 = uVar1 | 8;
  }
  if ((unaff_EBX & 2) != 0) {
    uVar1 = uVar1 | 0x10;
  }
  if ((unaff_EBX & 1) != 0) {
    uVar1 = uVar1 | 0x20;
  }
  if ((unaff_EBX & 0x80000) != 0) {
    uVar1 = uVar1 | 2;
  }
  uVar2 = unaff_EBX & 0x300;
  if (uVar2 != 0) {
    if (uVar2 == 0x100) {
      uVar1 = uVar1 | 0x400;
    }
    else if (uVar2 == 0x200) {
      uVar1 = uVar1 | 0x800;
    }
    else if (uVar2 == 0x300) {
      uVar1 = uVar1 | 0xc00;
    }
  }
  if ((unaff_EBX & 0x30000) == 0) {
    uVar1 = uVar1 | 0x300;
  }
  else if ((unaff_EBX & 0x30000) == 0x10000) {
    uVar1 = uVar1 | 0x200;
  }
  if ((unaff_EBX & 0x40000) != 0) {
    uVar1 = uVar1 | 0x1000;
  }
  return uVar1;
}

// ===== 0x4872fb  FUN_004872fb  (50 байт)
/* Library Function - Single Match
    __control87
   
   Library: Visual Studio 2003 Release */

uint __cdecl __control87(uint _NewValue,uint _Mask)

{
  uint uVar1;
  
  uVar1 = __abstract_cw();
  __hw_cw();
  return uVar1 & ~_Mask | _NewValue & _Mask;
}

// ===== 0x48732d  FUN_0048732d  (22 байт)
/* Library Function - Single Match
    __controlfp
   
   Library: Visual Studio 2003 Release */

uint __cdecl __controlfp(uint _NewValue,uint _Mask)

{
  uint uVar1;
  
  uVar1 = __control87(_NewValue,_Mask & 0xfff7ffff);
  return uVar1;
}

// ===== 0x487343  FUN_00487343  (127 байт)
/* Library Function - Single Match
    __free_osfhnd
   
   Library: Visual Studio 2003 Release */

int __cdecl __free_osfhnd(int param_1)

{
  int *piVar1;
  ulong *puVar2;
  int iVar3;
  DWORD nStdHandle;
  
  if ((uint)param_1 < DAT_51e888) {
    iVar3 = (param_1 & 0x1fU) * 0x24;
    piVar1 = (int *)((&DAT_51e8a0)[param_1 >> 5] + iVar3);
    if (((*(byte *)(piVar1 + 1) & 1) != 0) && (*piVar1 != -1)) {
      if (DAT_512de4 == 1) {
        if (param_1 == 0) {
          nStdHandle = 0xfffffff6;
        }
        else if (param_1 == 1) {
          nStdHandle = 0xfffffff5;
        }
        else {
          if (param_1 != 2) goto LAB_0048739f;
          nStdHandle = 0xfffffff4;
        }
        SetStdHandle(nStdHandle,(HANDLE)0x0);
      }
LAB_0048739f:
      *(undefined4 *)(iVar3 + (&DAT_51e8a0)[param_1 >> 5]) = 0xffffffff;
      return 0;
    }
  }
  piVar1 = FUN_00482356();
  *piVar1 = 9;
  puVar2 = FUN_0048235f();
  *puVar2 = 0;
  return -1;
}

// ===== 0x4873c2  FUN_004873c2  (65 байт)
/* Library Function - Single Match
    __get_osfhandle
   
   Library: Visual Studio 2003 Release */

intptr_t __cdecl __get_osfhandle(int _FileHandle)

{
  intptr_t *piVar1;
  int *piVar2;
  ulong *puVar3;
  
  if (((uint)_FileHandle < DAT_51e888) &&
     (piVar1 = (intptr_t *)((&DAT_51e8a0)[_FileHandle >> 5] + (_FileHandle & 0x1fU) * 0x24),
     (*(byte *)(piVar1 + 1) & 1) != 0)) {
    return *piVar1;
  }
  piVar2 = FUN_00482356();
  *piVar2 = 9;
  puVar3 = FUN_0048235f();
  *puVar3 = 0;
  return -1;
}

// ===== 0x487403  FUN_00487403  (115 байт)
undefined4 __cdecl FUN_00487403(uint param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = (param_1 & 0x1f) * 0x24;
  iVar2 = (&DAT_51e8a0)[(int)param_1 >> 5] + iVar3;
  if (*(int *)(iVar2 + 8) == 0) {
    __lock(10);
    if (*(int *)(iVar2 + 8) == 0) {
      iVar1 = ___crtInitCritSecAndSpinCount(iVar2 + 0xc,4000);
      if (iVar1 == 0) {
        FUN_00481766(10);
        return 0;
      }
      *(int *)(iVar2 + 8) = *(int *)(iVar2 + 8) + 1;
    }
    FUN_00481766(10);
  }
  EnterCriticalSection((LPCRITICAL_SECTION)((&DAT_51e8a0)[(int)param_1 >> 5] + 0xc + iVar3));
  return 1;
}

// ===== 0x487476  FUN_00487476  (34 байт)
/* Library Function - Single Match
    __unlock_fhandle
   
   Library: Visual Studio 2003 Release */

void __cdecl __unlock_fhandle(int _Filehandle)

{
  LeaveCriticalSection
            ((LPCRITICAL_SECTION)
             ((&DAT_51e8a0)[_Filehandle >> 5] + 0xc + (_Filehandle & 0x1fU) * 0x24));
  return;
}

// ===== 0x487498  FUN_00487498  (131 байт)
/* Library Function - Single Match
    __lseeki64_lk
   
   Library: Visual Studio 2003 Release */

undefined8 __cdecl __lseeki64_lk(uint param_1,LONG param_2,LONG param_3,DWORD param_4)

{
  byte *pbVar1;
  HANDLE hFile;
  int *piVar2;
  DWORD DVar3;
  DWORD DVar4;
  LONG local_8;
  
  local_8 = param_3;
  hFile = (HANDLE)__get_osfhandle(param_1);
  if (hFile == (HANDLE)0xffffffff) {
    piVar2 = FUN_00482356();
    *piVar2 = 9;
LAB_004874f2:
    DVar4 = 0xffffffff;
    local_8 = -1;
  }
  else {
    DVar4 = SetFilePointer(hFile,param_2,&local_8,param_4);
    if (DVar4 == 0xffffffff) {
      DVar3 = GetLastError();
      if (DVar3 != 0) {
        __dosmaperr(DVar3);
        goto LAB_004874f2;
      }
    }
    pbVar1 = (byte *)((&DAT_51e8a0)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24);
    *pbVar1 = *pbVar1 & 0xfd;
  }
  return CONCAT44(local_8,DVar4);
}

// ===== 0x48751b  FUN_0048751b  (146 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    __fcloseall
   
   Library: Visual Studio 2003 Release */

int __cdecl __fcloseall(void)

{
  FILE *_File;
  int iVar1;
  int iVar2;
  int iVar3;
  int local_20;
  
  local_20 = 0;
  __lock(1);
  for (iVar3 = 3; iVar3 < DAT_51e860; iVar3 = iVar3 + 1) {
    iVar2 = iVar3 * 4;
    _File = *(FILE **)(iVar2 + DAT_51d84c);
    if (_File != (FILE *)0x0) {
      if ((_File->_flag & 0x83) != 0) {
        iVar1 = _fclose(_File);
        if (iVar1 != -1) {
          local_20 = local_20 + 1;
        }
      }
      if (0x13 < iVar3) {
        DeleteCriticalSection((LPCRITICAL_SECTION)(*(int *)(iVar2 + DAT_51d84c) + 0x20));
        _free(*(void **)(iVar2 + DAT_51d84c));
        *(undefined4 *)(iVar2 + DAT_51d84c) = 0;
      }
    }
  }
  FUN_004875ad();
  return local_20;
}

// ===== 0x4875ad  FUN_004875ad  (9 байт)
void FUN_004875ad(void)

{
  FUN_00481766(1);
  return;
}

// ===== 0x4875b6  FUN_004875b6  (93 байт)
/* Library Function - Single Match
    __flush
   
   Library: Visual Studio 2003 Release */

int __cdecl __flush(FILE *_File)

{
  uint uVar1;
  int iVar2;
  uint _MaxCharCount;
  
  iVar2 = 0;
  if ((((byte)_File->_flag & 3) == 2) && ((_File->_flag & 0x108U) != 0)) {
    _MaxCharCount = (int)_File->_ptr - (int)_File->_base;
    if (0 < (int)_MaxCharCount) {
      uVar1 = __write(_File->_file,_File->_base,_MaxCharCount);
      if (uVar1 == _MaxCharCount) {
        if ((char)_File->_flag < '\0') {
          _File->_flag = _File->_flag & 0xfffffffd;
        }
      }
      else {
        _File->_flag = _File->_flag | 0x20;
        iVar2 = -1;
      }
    }
  }
  _File->_cnt = 0;
  _File->_ptr = _File->_base;
  return iVar2;
}

// ===== 0x487613  FUN_00487613  (46 байт)
/* Library Function - Single Match
    __fflush_lk
   
   Library: Visual Studio 2003 Release */

int __cdecl __fflush_lk(FILE *param_1)

{
  int iVar1;
  
  iVar1 = __flush(param_1);
  if (iVar1 != 0) {
    return -1;
  }
  if ((param_1->_flag & 0x4000) != 0) {
    iVar1 = __commit(param_1->_file);
    return -(uint)(iVar1 != 0);
  }
  return 0;
}

// ===== 0x487641  FUN_00487641  (182 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    _flsall
   
   Library: Visual Studio 2003 Release */

int __cdecl flsall(int param_1)

{
  void *_File;
  FILE *pFVar1;
  int iVar2;
  int _Index;
  int local_24;
  int local_20;
  
  local_20 = 0;
  local_24 = 0;
  __lock(1);
  for (_Index = 0; _Index < DAT_51e860; _Index = _Index + 1) {
    _File = *(void **)(DAT_51d84c + _Index * 4);
    if ((_File != (void *)0x0) && ((*(byte *)((int)_File + 0xc) & 0x83) != 0)) {
      __lock_file2(_Index,_File);
      pFVar1 = *(FILE **)(DAT_51d84c + _Index * 4);
      if ((pFVar1->_flag & 0x83U) != 0) {
        if (param_1 == 1) {
          iVar2 = __fflush_lk(pFVar1);
          if (iVar2 != -1) {
            local_20 = local_20 + 1;
          }
        }
        else if ((param_1 == 0) && ((pFVar1->_flag & 2U) != 0)) {
          iVar2 = __fflush_lk(pFVar1);
          if (iVar2 == -1) {
            local_24 = -1;
          }
        }
      }
      FUN_004876e1();
    }
  }
  FUN_0048770d();
  if (param_1 != 1) {
    local_20 = local_24;
  }
  return local_20;
}

// ===== 0x4876e1  FUN_004876e1  (17 байт)
void FUN_004876e1(void)

{
  int unaff_ESI;
  
  __unlock_file2(unaff_ESI,*(void **)(DAT_51d84c + unaff_ESI * 4));
  return;
}

// ===== 0x48770d  FUN_0048770d  (9 байт)
void FUN_0048770d(void)

{
  FUN_00481766(1);
  return;
}

// ===== 0x487716  FUN_00487716  (9 байт)
/* Library Function - Single Match
    __flushall
   
   Library: Visual Studio 2003 Release */

int __cdecl __flushall(void)

{
  int iVar1;
  
  iVar1 = flsall(1);
  return iVar1;
}

// ===== 0x48771f  FUN_0048771f  (46 байт)
/* Library Function - Single Match
    _siglookup
   
   Library: Visual Studio 2003 Release */

void __cdecl siglookup(void)

{
  uint uVar1;
  uint in_EDX;
  int unaff_ESI;
  
  uVar1 = in_EDX;
  do {
    if (*(int *)(uVar1 + 4) == unaff_ESI) {
      return;
    }
    uVar1 = uVar1 + 0xc;
  } while (uVar1 < in_EDX + DAT_51336c * 0xc);
  return;
}

// ===== 0x48774d  FUN_0048774d  (356 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    _raise
   
   Library: Visual Studio 2003 Release */

int __cdecl _raise(int _SigNum)

{
  bool bVar1;
  int iVar2;
  undefined4 *puVar3;
  code *pcVar4;
  void *local_30;
  void *local_2c;
  _ptiddata local_28;
  
  bVar1 = false;
  if (_SigNum == 2) {
    puVar3 = &DAT_51be00;
    pcVar4 = DAT_51be00;
LAB_004877da:
    bVar1 = true;
  }
  else {
    if (((_SigNum != 4) && (_SigNum != 8)) && (_SigNum != 0xb)) {
      if (_SigNum == 0xf) {
        puVar3 = &DAT_51be0c;
        pcVar4 = DAT_51be0c;
      }
      else if (_SigNum == 0x15) {
        puVar3 = &DAT_51be04;
        pcVar4 = DAT_51be04;
      }
      else {
        if (_SigNum != 0x16) {
          return -1;
        }
        puVar3 = &DAT_51be08;
        pcVar4 = DAT_51be08;
      }
      goto LAB_004877da;
    }
    local_28 = __getptd();
    iVar2 = siglookup();
    puVar3 = (undefined4 *)(iVar2 + 8);
    pcVar4 = (code *)*puVar3;
  }
  if (pcVar4 == (code *)0x1) {
    return 0;
  }
  if (pcVar4 == (code *)0x0) {
                    /* WARNING: Subroutine does not return */
    __exit(3);
  }
  if (bVar1) {
    __lock(0);
  }
  if (((_SigNum == 8) || (_SigNum == 0xb)) || (_SigNum == 4)) {
    local_2c = local_28->_initarg;
    local_28->_initarg = (void *)0x0;
    if (_SigNum == 8) {
      local_30 = local_28->_pxcptacttab;
      local_28->_pxcptacttab = (void *)0x8c;
      goto LAB_00487839;
    }
  }
  else {
LAB_00487839:
    iVar2 = DAT_513360;
    if (_SigNum == 8) {
      for (; iVar2 < DAT_513364 + DAT_513360; iVar2 = iVar2 + 1) {
        *(undefined4 *)((int)local_28->_initaddr + iVar2 * 0xc + 8) = 0;
      }
      goto LAB_00487867;
    }
  }
  *puVar3 = 0;
LAB_00487867:
  FUN_00487888(0);
  if (_SigNum == 8) {
    (*pcVar4)(8,local_28->_pxcptacttab);
  }
  else {
    (*pcVar4)(_SigNum);
    if ((_SigNum != 0xb) && (_SigNum != 4)) {
      return 0;
    }
  }
  local_28->_initarg = local_2c;
  if (_SigNum == 8) {
    local_28->_pxcptacttab = local_30;
  }
  return 0;
}

// ===== 0x487888  FUN_00487888  (13 байт)
void __fastcall FUN_00487888(int param_1)

{
  int unaff_EBP;
  
  if (*(int *)(unaff_EBP + -0x1c) != param_1) {
    FUN_00481766(param_1);
  }
  return;
}

// ===== 0x4878d0  FUN_004878d0  (78 байт)
/* Library Function - Single Match
    ___ascii_stricmp
   
   Libraries: Visual Studio 2003 Debug, Visual Studio 2003 Release */

int __cdecl ___ascii_stricmp(char *_Str1,char *_Str2)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  char cVar4;
  
  bVar3 = 0xff;
  do {
    do {
      cVar4 = '\0';
      if (bVar3 == 0) goto LAB_00487916;
      bVar3 = *_Str2;
      _Str2 = _Str2 + 1;
      bVar2 = *_Str1;
      _Str1 = _Str1 + 1;
    } while (bVar2 == bVar3);
    bVar1 = bVar3 + 0xbf + (-((byte)(bVar3 + 0xbf) < 0x1a) & 0x20U) + 0x41;
    bVar2 = bVar2 + 0xbf;
    bVar3 = bVar2 + (-(bVar2 < 0x1a) & 0x20U) + 0x41;
  } while (bVar3 == bVar1);
  cVar4 = (bVar3 < bVar1) * -2 + '\x01';
LAB_00487916:
  return (int)cVar4;
}

// ===== 0x48791e  FUN_0048791e  (136 байт)
/* Library Function - Single Match
    _atol
   
   Library: Visual Studio 2003 Release */

long __cdecl _atol(char *_Str)

{
  _ptiddata p_Var1;
  pthreadlocinfo ptVar2;
  uint uVar3;
  int iVar4;
  int *extraout_ECX;
  int *extraout_ECX_00;
  int *extraout_ECX_01;
  int *this;
  uint uVar5;
  int iVar6;
  byte *pbVar7;
  
  p_Var1 = __getptd();
  ptVar2 = (pthreadlocinfo)p_Var1->_tfpecode;
  this = extraout_ECX;
  if (ptVar2 != (pthreadlocinfo)PTR_DAT_51311c) {
    ptVar2 = ___updatetlocinfo();
    this = extraout_ECX_00;
  }
  while( true ) {
    if ((int)ptVar2->lc_category[1].refcount < 2) {
      this = ptVar2->lc_category[3].refcount;
      uVar3 = *(byte *)((int)this + (uint)(byte)*_Str * 2) & 8;
    }
    else {
      uVar3 = FUN_004823db(this,(int)ptVar2,(uint)(byte)*_Str,8);
      this = extraout_ECX_01;
    }
    if (uVar3 == 0) break;
    _Str = _Str + 1;
  }
  uVar3 = (uint)(byte)*_Str;
  pbVar7 = (byte *)(_Str + 1);
  if ((uVar3 == 0x2d) || (uVar5 = uVar3, uVar3 == 0x2b)) {
    uVar5 = (uint)*pbVar7;
    pbVar7 = (byte *)(_Str + 2);
  }
  iVar4 = 0;
  while( true ) {
    if ((uVar5 < 0x30) || (0x39 < uVar5)) {
      iVar6 = -1;
    }
    else {
      iVar6 = uVar5 - 0x30;
    }
    if (iVar6 == -1) break;
    iVar4 = iVar6 + iVar4 * 10;
    uVar5 = (uint)*pbVar7;
    pbVar7 = pbVar7 + 1;
  }
  if (uVar3 == 0x2d) {
    iVar4 = -iVar4;
  }
  return iVar4;
}

// ===== 0x4879a6  FUN_004879a6  (33 байт)
/* Library Function - Single Match
    ___addl
   
   Library: Visual Studio 2003 Release */

undefined4 __cdecl ___addl(uint param_1,uint param_2,uint *param_3)

{
  uint uVar1;
  undefined4 uVar2;
  
  uVar1 = param_1 + param_2;
  uVar2 = 0;
  if ((uVar1 < param_1) || (uVar1 < param_2)) {
    uVar2 = 1;
  }
  *param_3 = uVar1;
  return uVar2;
}

// ===== 0x4879c7  FUN_004879c7  (94 байт)
/* Library Function - Single Match
    ___add_12
   
   Library: Visual Studio 2003 Release */

void __cdecl ___add_12(uint *param_1,uint *param_2)

{
  int iVar1;
  
  iVar1 = ___addl(*param_1,*param_2,param_1);
  if (iVar1 != 0) {
    iVar1 = ___addl(param_1[1],1,param_1 + 1);
    if (iVar1 != 0) {
      param_1[2] = param_1[2] + 1;
    }
  }
  iVar1 = ___addl(param_1[1],param_2[1],param_1 + 1);
  if (iVar1 != 0) {
    param_1[2] = param_1[2] + 1;
  }
  ___addl(param_1[2],param_2[2],param_1 + 2);
  return;
}

// ===== 0x487a25  FUN_00487a25  (46 байт)
/* Library Function - Single Match
    ___shl_12
   
   Library: Visual Studio 2003 Release */

void __cdecl ___shl_12(uint *param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = *param_1;
  uVar2 = param_1[1];
  *param_1 = uVar1 * 2;
  param_1[1] = uVar2 * 2 | uVar1 >> 0x1f;
  param_1[2] = param_1[2] << 1 | uVar2 >> 0x1f;
  return;
}

// ===== 0x487a53  FUN_00487a53  (45 байт)
/* Library Function - Single Match
    ___shr_12
   
   Libraries: Visual Studio 2003 Release, Visual Studio 2005 Release */

void __cdecl ___shr_12(uint *param_1)

{
  uint uVar1;
  
  uVar1 = param_1[1];
  param_1[1] = uVar1 >> 1 | param_1[2] << 0x1f;
  param_1[2] = param_1[2] >> 1;
  *param_1 = *param_1 >> 1 | uVar1 << 0x1f;
  return;
}

// ===== 0x487a80  FUN_00487a80  (228 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __cdecl FUN_00487a80(char *param_1,int param_2,uint *param_3)

{
  uint *puVar1;
  uint uVar2;
  uint unaff_retaddr;
  uint local_18;
  uint local_14;
  uint local_10;
  int local_c;
  uint local_8;
  
  puVar1 = param_3;
  local_8 = DAT_512dfc ^ unaff_retaddr;
  local_c = 0x404e;
  *param_3 = 0;
  param_3[1] = 0;
  param_3[2] = 0;
  if (param_2 != 0) {
    param_3 = (uint *)param_2;
    do {
      local_18 = *puVar1;
      local_14 = puVar1[1];
      local_10 = puVar1[2];
      ___shl_12(puVar1);
      ___shl_12(puVar1);
      ___add_12(puVar1,&local_18);
      ___shl_12(puVar1);
      local_18 = (uint)*param_1;
      local_14 = 0;
      local_10 = 0;
      ___add_12(puVar1,&local_18);
      param_1 = param_1 + 1;
      param_3 = (uint *)((int)param_3 + -1);
    } while (param_3 != (uint *)0x0);
  }
  if (puVar1[2] == 0) {
    do {
      local_c = local_c + 0xfff0;
      uVar2 = puVar1[1] >> 0x10;
      puVar1[1] = *puVar1 >> 0x10 | puVar1[1] << 0x10;
      *puVar1 = *puVar1 << 0x10;
    } while (uVar2 == 0);
    puVar1[2] = uVar2;
  }
  while ((puVar1[2] & 0x8000) == 0) {
    ___shl_12(puVar1);
    local_c = local_c + 0xffff;
  }
  *(undefined2 *)((int)puVar1 + 10) = (undefined2)local_c;
  return;
}

// ===== 0x487b64  FUN_00487b64  (1034 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined4 __cdecl
FUN_00487b64(undefined2 *param_1,int *param_2,byte *param_3,int param_4,int param_5,int param_6,
            int param_7)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  byte bVar4;
  undefined4 uVar5;
  char *pcVar6;
  byte *pbVar7;
  byte *pbVar8;
  uint unaff_retaddr;
  char local_5c [23];
  char local_45;
  undefined2 local_40;
  undefined2 uStack_3e;
  undefined2 uStack_3c;
  undefined4 local_3a;
  ushort local_36;
  undefined4 local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  undefined4 local_1c;
  int local_18;
  int local_14;
  uint local_10;
  char *local_c;
  uint local_8;
  
  local_8 = DAT_512dfc ^ unaff_retaddr;
  iVar1 = 0;
  pcVar6 = local_5c;
  local_30 = 0;
  local_20 = 1;
  local_10 = 0;
  local_18 = 0;
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  local_14 = 0;
  local_1c = 0;
  for (pbVar7 = param_3;
      (((bVar4 = *pbVar7, bVar4 == 0x20 || (bVar4 == 9)) || (bVar4 == 10)) ||
      (local_c = pcVar6, bVar4 == 0xd)); pbVar7 = pbVar7 + 1) {
  }
LAB_00487bbe:
  bVar4 = *pbVar7;
  pbVar8 = pbVar7 + 1;
  switch(iVar1) {
  case 0:
    if (('0' < (char)bVar4) && ((char)bVar4 < ':')) {
LAB_00487bdb:
      iVar1 = 3;
      goto LAB_00487dfc;
    }
    if (bVar4 == DAT_513764) {
LAB_00487bea:
      iVar1 = 5;
      pbVar7 = pbVar8;
      goto LAB_00487bbe;
    }
    if (bVar4 == 0x2b) {
      local_30 = 0;
      iVar1 = 2;
      pbVar7 = pbVar8;
      goto LAB_00487bbe;
    }
    if (bVar4 == 0x2d) {
      iVar1 = 2;
      local_30 = 0x8000;
      pbVar7 = pbVar8;
      goto LAB_00487bbe;
    }
    if (bVar4 != 0x30) {
      local_c = pcVar6;
      goto LAB_00487dba;
    }
    break;
  case 1:
    iVar1 = 1;
    local_18 = 1;
    if (('0' < (char)bVar4) && ((char)bVar4 < ':')) goto LAB_00487bdb;
    if (bVar4 == DAT_513764) goto LAB_00487c3c;
    if ((bVar4 == 0x2b) || (bVar4 == 0x2d)) goto LAB_00487c7d;
    pbVar7 = pbVar8;
    if (bVar4 != 0x30) goto LAB_00487c56;
    goto LAB_00487bbe;
  case 2:
    if (('0' < (char)bVar4) && ((char)bVar4 < ':')) goto LAB_00487bdb;
    if (bVar4 == DAT_513764) goto LAB_00487bea;
    pbVar7 = param_3;
    if (bVar4 != 0x30) goto LAB_00487db7;
    break;
  case 3:
    local_18 = 1;
    while (iVar1 = _isdigit((uint)bVar4), iVar1 != 0) {
      if (local_10 < 0x19) {
        local_10 = local_10 + 1;
        *pcVar6 = bVar4 - 0x30;
        pcVar6 = pcVar6 + 1;
      }
      else {
        local_14 = local_14 + 1;
      }
      bVar4 = *pbVar8;
      pbVar8 = pbVar8 + 1;
    }
    if (bVar4 != DAT_513764) goto LAB_00487d2c;
LAB_00487c3c:
    iVar1 = 4;
    pbVar7 = pbVar8;
    goto LAB_00487bbe;
  case 4:
    local_18 = 1;
    local_2c = 1;
    if (local_10 == 0) {
      while (bVar4 == 0x30) {
        local_14 = local_14 + -1;
        bVar4 = *pbVar8;
        pbVar8 = pbVar8 + 1;
      }
    }
    while (iVar1 = _isdigit((uint)bVar4), iVar1 != 0) {
      if (local_10 < 0x19) {
        local_10 = local_10 + 1;
        *pcVar6 = bVar4 - 0x30;
        pcVar6 = pcVar6 + 1;
        local_14 = local_14 + -1;
      }
      bVar4 = *pbVar8;
      pbVar8 = pbVar8 + 1;
    }
LAB_00487d2c:
    if ((bVar4 == 0x2b) || (bVar4 == 0x2d)) {
LAB_00487c7d:
      iVar1 = 0xb;
      pbVar7 = pbVar8 + -1;
    }
    else {
LAB_00487c56:
      if (((char)bVar4 < 'D') ||
         (('E' < (char)bVar4 && (((char)bVar4 < 'd' || ('e' < (char)bVar4)))))) {
LAB_00487db6:
        pbVar7 = pbVar8 + -1;
        goto LAB_00487db7;
      }
      iVar1 = 6;
      pbVar7 = pbVar8;
    }
    goto LAB_00487bbe;
  case 5:
    local_2c = 1;
    iVar1 = _isdigit((uint)bVar4);
    pbVar7 = param_3;
    if (iVar1 != 0) {
      iVar1 = 4;
      goto LAB_00487dfc;
    }
    goto LAB_00487db7;
  case 6:
    pbVar7 = pbVar7 + -1;
    param_3 = pbVar7;
    if (((char)bVar4 < '1') || ('9' < (char)bVar4)) {
      if (bVar4 == 0x2b) goto LAB_00487e31;
      if (bVar4 == 0x2d) goto LAB_00487e25;
      if (bVar4 != 0x30) goto LAB_00487e4b;
      goto LAB_00487d94;
    }
LAB_00487dfa:
    iVar1 = 9;
LAB_00487dfc:
    pbVar7 = pbVar8 + -1;
    goto LAB_00487bbe;
  case 7:
    if (('0' < (char)bVar4) && ((char)bVar4 < ':')) goto LAB_00487dfa;
    pbVar7 = param_3;
    if (bVar4 != 0x30) goto LAB_00487db7;
LAB_00487d94:
    iVar1 = 8;
    pbVar7 = pbVar8;
    goto LAB_00487bbe;
  case 8:
    local_28 = 1;
    while (bVar4 == 0x30) {
      bVar4 = *pbVar8;
      pbVar8 = pbVar8 + 1;
    }
    if (('0' < (char)bVar4) && ((char)bVar4 < ':')) goto LAB_00487dfa;
    goto LAB_00487db6;
  case 9:
    local_28 = 1;
    iVar1 = 0;
    local_c = pcVar6;
    goto LAB_00487e78;
  default:
    goto switchD_00487bca_caseD_a;
  case 0xb:
    if (param_7 != 0) {
      param_3 = pbVar7;
      if (bVar4 == 0x2b) {
LAB_00487e31:
        iVar1 = 7;
        pbVar7 = pbVar8;
      }
      else {
        if (bVar4 != 0x2d) {
LAB_00487e4b:
          local_c = pcVar6;
          goto LAB_00487dba;
        }
LAB_00487e25:
        local_20 = -1;
        iVar1 = 7;
        pbVar7 = pbVar8;
      }
      goto LAB_00487bbe;
    }
    iVar1 = 10;
    pbVar8 = pbVar7;
switchD_00487bca_caseD_a:
    pbVar7 = pbVar8;
    if (iVar1 != 10) goto LAB_00487bbe;
LAB_00487db7:
    local_c = pcVar6;
    goto LAB_00487dba;
  }
  iVar1 = 1;
  pbVar7 = pbVar8;
  goto LAB_00487bbe;
LAB_00487e78:
  iVar2 = _isdigit((uint)bVar4);
  if (iVar2 == 0) goto LAB_00487e9b;
  iVar1 = (char)bVar4 + -0x30 + iVar1 * 10;
  if (0x1450 < iVar1) {
    iVar1 = 0x1451;
    goto LAB_00487e9b;
  }
  bVar4 = *pbVar8;
  pbVar8 = pbVar8 + 1;
  goto LAB_00487e78;
LAB_00487e9b:
  while( true ) {
    local_24 = iVar1;
    iVar1 = _isdigit((uint)bVar4);
    if (iVar1 == 0) break;
    bVar4 = *pbVar8;
    pbVar8 = pbVar8 + 1;
    iVar1 = local_24;
  }
  pbVar7 = pbVar8 + -1;
LAB_00487dba:
  *param_2 = (int)pbVar7;
  if (local_18 == 0) {
    local_1c = 4;
  }
  else {
    pcVar6 = local_c;
    if (0x18 < local_10) {
      if ('\x04' < local_45) {
        local_45 = local_45 + '\x01';
      }
      pcVar6 = local_c + -1;
      local_14 = local_14 + 1;
      local_10 = 0x18;
    }
    if (local_10 != 0) {
      while (pcVar6 = pcVar6 + -1, *pcVar6 == '\0') {
        local_10 = local_10 - 1;
        local_14 = local_14 + 1;
      }
      FUN_00487a80(local_5c,local_10,(uint *)&local_40);
      iVar1 = local_24;
      if (local_20 < 0) {
        iVar1 = -local_24;
      }
      uVar3 = iVar1 + local_14;
      if (local_28 == 0) {
        uVar3 = uVar3 + param_5;
      }
      if (local_2c == 0) {
        uVar3 = uVar3 - param_6;
      }
      if (0x1450 < (int)uVar3) {
        uVar5 = 0;
        local_36 = 0x7fff;
        local_3a = 0x80000000;
        local_40 = 0;
        local_1c = 2;
        goto LAB_00487f48;
      }
      if (-0x1451 < (int)uVar3) {
        FUN_00488669((int *)&local_40,uVar3,param_4);
        uVar5 = CONCAT22(uStack_3c,uStack_3e);
        goto LAB_00487f48;
      }
      local_1c = 1;
    }
  }
  local_40 = 0;
  local_36 = 0;
  local_3a = 0;
  uVar5 = 0;
LAB_00487f48:
  *(undefined4 *)(param_1 + 1) = uVar5;
  *(undefined4 *)(param_1 + 3) = local_3a;
  param_1[5] = local_36 | (ushort)local_30;
  *param_1 = local_40;
  return local_1c;
}

// ===== 0x487f9e  FUN_00487f9e  (660 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined4 __cdecl
FUN_00487f9e(int param_1,uint param_2,short *param_3,int param_4,byte param_5,short *param_6)

{
  short *psVar1;
  char cVar2;
  uint uVar3;
  short *psVar4;
  short *psVar5;
  short sVar6;
  int iVar7;
  uint unaff_retaddr;
  char *pcVar8;
  uint local_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined1 local_28;
  undefined1 local_27;
  undefined1 local_26;
  undefined1 local_25;
  undefined1 local_24;
  undefined1 local_23;
  undefined1 local_22;
  undefined1 local_21;
  undefined1 local_20;
  undefined1 local_1f;
  undefined1 local_1e;
  undefined1 local_1d;
  undefined2 local_1c;
  undefined4 local_1a;
  undefined4 local_16;
  undefined1 local_12;
  char cStack_11;
  int local_10;
  undefined4 local_c;
  uint local_8;
  
  local_8 = DAT_512dfc ^ unaff_retaddr;
  uVar3 = (uint)param_3 & 0x7fff;
  local_28 = 0xcc;
  local_27 = 0xcc;
  local_26 = 0xcc;
  local_25 = 0xcc;
  local_24 = 0xcc;
  local_23 = 0xcc;
  local_22 = 0xcc;
  local_21 = 0xcc;
  local_20 = 0xcc;
  local_1f = 0xcc;
  local_1e = 0xfb;
  local_1d = 0x3f;
  local_c = 1;
  if (((uint)param_3 & 0x8000) == 0) {
    *(undefined1 *)(param_6 + 1) = 0x20;
  }
  else {
    *(undefined1 *)(param_6 + 1) = 0x2d;
  }
  if ((((short)uVar3 == 0) && (param_2 == 0)) && (param_1 == 0)) {
LAB_00488117:
    *(undefined1 *)(param_6 + 2) = 0x30;
LAB_0048821d:
    *param_6 = 0;
    *(undefined1 *)((int)param_6 + 5) = 0;
    *(undefined1 *)(param_6 + 1) = 0x20;
    *(undefined1 *)((int)param_6 + 3) = 1;
    local_c = 1;
  }
  else {
    if ((short)uVar3 == 0x7fff) {
      *param_6 = 1;
      if (((param_2 == 0x80000000) && (param_1 == 0)) || ((param_2 & 0x40000000) != 0)) {
        if ((((uint)param_3 & 0x8000) == 0) || (param_2 != 0xc0000000)) {
          if ((param_2 != 0x80000000) || (param_1 != 0)) goto LAB_0048808d;
          pcVar8 = "1#INF";
        }
        else {
          if (param_1 != 0) {
LAB_0048808d:
            pcVar8 = "1#QNAN";
            goto LAB_00488092;
          }
          pcVar8 = "1#IND";
        }
        FUN_004818c0((uint *)(param_6 + 2),(uint *)pcVar8);
        *(undefined1 *)((int)param_6 + 3) = 5;
      }
      else {
        pcVar8 = "1#SNAN";
LAB_00488092:
        FUN_004818c0((uint *)(param_6 + 2),(uint *)pcVar8);
        *(undefined1 *)((int)param_6 + 3) = 6;
      }
      return 0;
    }
    local_1c = 0;
    sVar6 = (short)(((uVar3 >> 8) + (param_2 >> 0x18) * 2) * 0x4d + -0x134312f4 + uVar3 * 0x4d10 >>
                   0x10);
    local_12 = (undefined1)uVar3;
    cStack_11 = (char)(uVar3 >> 8);
    local_1a = param_1;
    local_16 = param_2;
    FUN_00488669((int *)&local_1c,-(int)sVar6,1);
    if (0x3ffe < CONCAT11(cStack_11,local_12)) {
      sVar6 = sVar6 + 1;
      FUN_00488431((int *)&local_1c,(int *)&local_28);
    }
    *param_6 = sVar6;
    if (((param_5 & 1) != 0) && (param_4 = param_4 + sVar6, param_4 < 1)) goto LAB_00488117;
    if (0x15 < param_4) {
      param_4 = 0x15;
    }
    iVar7 = CONCAT11(cStack_11,local_12) - 0x3ffe;
    local_12 = 0;
    cStack_11 = '\0';
    param_3 = (short *)&DAT_000008;
    do {
      ___shl_12((uint *)&local_1c);
      param_3 = (short *)((int)param_3 + -1);
    } while (param_3 != (short *)0x0);
    if (iVar7 < 0) {
      for (uVar3 = -iVar7 & 0xff; uVar3 != 0; uVar3 = uVar3 - 1) {
        ___shr_12((uint *)&local_1c);
      }
    }
    local_10 = param_4 + 1;
    psVar4 = param_6 + 2;
    param_3 = psVar4;
    iVar7 = local_1a;
    uVar3 = local_16;
    if (0 < local_10) {
      do {
        local_16._2_2_ = (undefined2)(uVar3 >> 0x10);
        local_16._0_2_ = (undefined2)uVar3;
        local_1a._2_2_ = (undefined2)((uint)iVar7 >> 0x10);
        local_1a._0_2_ = (undefined2)iVar7;
        local_34 = CONCAT22((undefined2)local_1a,local_1c);
        uStack_30 = CONCAT22((undefined2)local_16,local_1a._2_2_);
        uStack_2c = CONCAT13(cStack_11,CONCAT12(local_12,local_16._2_2_));
        local_1a = iVar7;
        local_16 = uVar3;
        ___shl_12((uint *)&local_1c);
        ___shl_12((uint *)&local_1c);
        ___add_12((uint *)&local_1c,&local_34);
        ___shl_12((uint *)&local_1c);
        cVar2 = cStack_11;
        cStack_11 = '\0';
        psVar4 = (short *)((int)param_3 + 1);
        local_10 = local_10 + -1;
        *(char *)param_3 = cVar2 + '0';
        param_3 = psVar4;
        iVar7 = local_1a;
        uVar3 = local_16;
      } while (local_10 != 0);
    }
    psVar5 = psVar4 + -1;
    psVar1 = param_6 + 2;
    if (*(char *)((int)psVar4 + -1) < '5') {
      for (; (psVar1 <= psVar5 && ((char)*psVar5 == '0')); psVar5 = (short *)((int)psVar5 + -1)) {
      }
      if (psVar5 < psVar1) {
        *(char *)psVar1 = '0';
        goto LAB_0048821d;
      }
    }
    else {
      for (; (psVar1 <= psVar5 && ((char)*psVar5 == '9')); psVar5 = (short *)((int)psVar5 + -1)) {
        *(char *)psVar5 = '0';
      }
      if (psVar5 < psVar1) {
        psVar5 = (short *)((int)psVar5 + 1);
        *param_6 = *param_6 + 1;
      }
      *(char *)psVar5 = (char)*psVar5 + '\x01';
    }
    cVar2 = ((char)psVar5 - (char)param_6) + -3;
    *(char *)((int)param_6 + 3) = cVar2;
    *(undefined1 *)(cVar2 + 4 + (int)param_6) = 0;
  }
  return local_c;
}

// ===== 0x488232  FUN_00488232  (76 байт)
/* Library Function - Single Match
    __fclose_lk
   
   Library: Visual Studio 2003 Release */

int __cdecl __fclose_lk(FILE *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = -1;
  if ((param_1->_flag & 0x83) != 0) {
    iVar2 = __flush(param_1);
    __freebuf(param_1);
    iVar1 = __close(param_1->_file);
    if (iVar1 < 0) {
      iVar2 = -1;
    }
    else if (param_1->_tmpfname != (char *)0x0) {
      _free(param_1->_tmpfname);
      param_1->_tmpfname = (char *)0x0;
    }
  }
  param_1->_flag = 0;
  return iVar2;
}

// ===== 0x48827e  FUN_0048827e  (70 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    _fclose
   
   Library: Visual Studio 2003 Release */

int __cdecl _fclose(FILE *_File)

{
  int local_20;
  
  local_20 = -1;
  if ((_File->_flag & 0x40) == 0) {
    __lock_file(_File);
    local_20 = __fclose_lk(_File);
    FUN_004882c7();
  }
  else {
    _File->_flag = 0;
  }
  return local_20;
}

// ===== 0x4882c7  FUN_004882c7  (8 байт)
void FUN_004882c7(void)

{
  FILE *unaff_ESI;
  
  __unlock_file(unaff_ESI);
  return;
}

// ===== 0x4882cf  FUN_004882cf  (177 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    __commit
   
   Library: Visual Studio 2003 Release */

int __cdecl __commit(int _FileHandle)

{
  HANDLE hFile;
  BOOL BVar1;
  ulong *puVar2;
  int *piVar3;
  int iVar4;
  DWORD local_20;
  
  if (DAT_51e888 <= (uint)_FileHandle) {
LAB_00488377:
    piVar3 = FUN_00482356();
    *piVar3 = 9;
    return -1;
  }
  iVar4 = (_FileHandle & 0x1fU) * 0x24;
  if ((*(byte *)((&DAT_51e8a0)[_FileHandle >> 5] + 4 + iVar4) & 1) == 0) goto LAB_00488377;
  FUN_00487403(_FileHandle);
  if ((*(byte *)((&DAT_51e8a0)[_FileHandle >> 5] + 4 + iVar4) & 1) != 0) {
    hFile = (HANDLE)__get_osfhandle(_FileHandle);
    BVar1 = FlushFileBuffers(hFile);
    if (BVar1 == 0) {
      local_20 = GetLastError();
    }
    else {
      local_20 = 0;
    }
    if (local_20 == 0) goto LAB_0048835e;
    puVar2 = FUN_0048235f();
    *puVar2 = local_20;
  }
  piVar3 = FUN_00482356();
  *piVar3 = 9;
  local_20 = 0xffffffff;
LAB_0048835e:
  FUN_0048836f();
  return local_20;
}

// ===== 0x48836f  FUN_0048836f  (8 байт)
void FUN_0048836f(void)

{
  int unaff_EBX;
  
  __unlock_fhandle(unaff_EBX);
  return;
}

// ===== 0x4883d0  FUN_004883d0  (97 байт)
/* Library Function - Single Match
    ___ascii_strnicmp
   
   Libraries: Visual Studio 2003 Debug, Visual Studio 2003 Release */

int __cdecl ___ascii_strnicmp(char *_Str1,char *_Str2,size_t _MaxCount)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  uint uVar4;
  int iVar5;
  bool bVar6;
  
  iVar5 = 0;
  if (_MaxCount != 0) {
    do {
      bVar2 = *_Str1;
      cVar1 = *_Str2;
      uVar3 = CONCAT11(bVar2,cVar1);
      if (bVar2 == 0) break;
      uVar3 = CONCAT11(bVar2,cVar1);
      uVar4 = (uint)uVar3;
      if (cVar1 == '\0') break;
      _Str1 = _Str1 + 1;
      _Str2 = _Str2 + 1;
      if ((0x40 < bVar2) && (bVar2 < 0x5b)) {
        uVar4 = (uint)CONCAT11(bVar2 + 0x20,cVar1);
      }
      uVar3 = (ushort)uVar4;
      bVar2 = (byte)uVar4;
      if ((0x40 < bVar2) && (bVar2 < 0x5b)) {
        uVar3 = (ushort)CONCAT31((int3)(uVar4 >> 8),bVar2 + 0x20);
      }
      bVar2 = (byte)(uVar3 >> 8);
      bVar6 = bVar2 < (byte)uVar3;
      if (bVar2 != (byte)uVar3) goto LAB_00488421;
      _MaxCount = _MaxCount - 1;
    } while (_MaxCount != 0);
    iVar5 = 0;
    bVar2 = (byte)(uVar3 >> 8);
    bVar6 = bVar2 < (byte)uVar3;
    if (bVar2 != (byte)uVar3) {
LAB_00488421:
      iVar5 = -1;
      if (!bVar6) {
        iVar5 = 1;
      }
    }
  }
  return iVar5;
}

// ===== 0x488431  FUN_00488431  (568 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __cdecl FUN_00488431(int *param_1,int *param_2)

{
  int *piVar1;
  short sVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  ushort uVar6;
  uint uVar7;
  int iVar8;
  ushort uVar9;
  uint uVar10;
  ushort uVar11;
  uint unaff_retaddr;
  byte local_2c;
  undefined1 uStack_2b;
  undefined2 uStack_2a;
  short local_28;
  undefined2 uStack_26;
  undefined2 local_24;
  undefined1 uStack_22;
  byte bStack_21;
  int *local_20;
  int local_1c;
  int local_18;
  ushort *local_14;
  ushort *local_10;
  short *local_c;
  uint local_8;
  
  piVar5 = param_2;
  piVar4 = param_1;
  local_8 = DAT_512dfc ^ unaff_retaddr;
  local_1c = 0;
  local_2c = 0;
  uStack_2b = 0;
  uStack_2a = 0;
  local_28 = 0;
  uStack_26 = 0;
  local_24 = 0;
  uStack_22 = 0;
  bStack_21 = 0;
  uVar10 = *(ushort *)((int)param_2 + 10) & 0x7fff;
  uVar7 = *(ushort *)((int)param_1 + 10) & 0x7fff;
  uVar11 = (*(ushort *)((int)param_2 + 10) ^ *(ushort *)((int)param_1 + 10)) & 0x8000;
  uVar6 = (ushort)uVar7;
  piVar1 = (int *)(uVar10 + uVar7);
  if (((uVar6 < 0x7fff) && (uVar9 = (ushort)uVar10, uVar9 < 0x7fff)) && ((ushort)piVar1 < 0xbffe)) {
    if ((ushort)piVar1 < 0x3fc0) goto LAB_004884e1;
    if (uVar6 == 0) {
      piVar1 = (int *)((int)piVar1 + 1);
      uVar6 = 0;
      if ((((param_1[2] & 0x7fffffffU) != 0) || (param_1[1] != 0)) || (*param_1 != 0))
      goto LAB_004884cb;
    }
    else {
LAB_004884cb:
      param_1 = piVar1;
      if (((uVar9 == 0) && (param_1 = (int *)((int)param_1 + 1), (param_2[2] & 0x7fffffffU) == 0))
         && ((param_2[1] == 0 && (*param_2 == 0)))) {
LAB_004884e1:
        piVar4[2] = 0;
        piVar4[1] = 0;
        *piVar4 = 0;
        return;
      }
      local_18 = 0;
      local_c = &local_28;
      param_2 = (int *)&DAT_000005;
      do {
        if (0 < (int)param_2) {
          local_10 = (ushort *)(local_18 * 2 + (int)piVar4);
          local_14 = (ushort *)(piVar5 + 2);
          local_20 = param_2;
          do {
            iVar8 = ___addl(*(uint *)(local_c + -2),(uint)*local_14 * (uint)*local_10,
                            (uint *)(local_c + -2));
            if (iVar8 != 0) {
              *local_c = *local_c + 1;
            }
            local_10 = local_10 + 1;
            local_14 = local_14 + -1;
            local_20 = (int *)((int)local_20 + -1);
          } while (local_20 != (int *)0x0);
        }
        local_c = local_c + 1;
        local_18 = local_18 + 1;
        param_2 = (int *)((int)param_2 + -1);
      } while (0 < (int)param_2);
      param_1 = (int *)((int)param_1 + 0xc002);
      if ((short)(ushort)param_1 < 1) {
LAB_00488595:
        iVar8 = (int)param_1 + 0xffff;
        param_1._0_2_ = (ushort)iVar8;
        if ((short)(ushort)param_1 < 0) {
          uVar7 = -iVar8;
          uVar10 = uVar7 & 0xffff;
          param_1._0_2_ = (ushort)param_1 + (short)uVar7;
          do {
            if ((local_2c & 1) != 0) {
              local_1c = local_1c + 1;
            }
            ___shr_12((uint *)&local_2c);
            uVar10 = uVar10 - 1;
          } while (uVar10 != 0);
          if (local_1c != 0) {
            local_2c = local_2c | 1;
          }
        }
      }
      else {
        do {
          if ((bStack_21 & 0x80) != 0) break;
          ___shl_12((uint *)&local_2c);
          param_1 = (int *)((int)param_1 + 0xffff);
        } while (0 < (short)(ushort)param_1);
        if ((short)(ushort)param_1 < 1) goto LAB_00488595;
      }
      if ((0x8000 < CONCAT11(uStack_2b,local_2c)) ||
         (sVar2 = CONCAT11(bStack_21,uStack_22), iVar3 = CONCAT22(local_24,uStack_26),
         iVar8 = CONCAT22(local_28,uStack_2a),
         (CONCAT22(uStack_2a,CONCAT11(uStack_2b,local_2c)) & 0x1ffff) == 0x18000)) {
        if (CONCAT22(local_28,uStack_2a) == -1) {
          iVar8 = 0;
          if (CONCAT22(local_24,uStack_26) == -1) {
            if (CONCAT11(bStack_21,uStack_22) == -1) {
              param_1._0_2_ = (ushort)param_1 + 1;
              sVar2 = -0x8000;
              iVar3 = 0;
              iVar8 = 0;
            }
            else {
              sVar2 = CONCAT11(bStack_21,uStack_22) + 1;
              iVar3 = 0;
              iVar8 = 0;
            }
          }
          else {
            sVar2 = CONCAT11(bStack_21,uStack_22);
            iVar3 = CONCAT22(local_24,uStack_26) + 1;
          }
        }
        else {
          iVar8 = CONCAT22(local_28,uStack_2a) + 1;
          sVar2 = CONCAT11(bStack_21,uStack_22);
          iVar3 = CONCAT22(local_24,uStack_26);
        }
      }
      local_28 = (short)((uint)iVar8 >> 0x10);
      uStack_2a = (undefined2)iVar8;
      local_24 = (undefined2)((uint)iVar3 >> 0x10);
      uStack_26 = (undefined2)iVar3;
      bStack_21 = (byte)((ushort)sVar2 >> 8);
      uStack_22 = (undefined1)sVar2;
      if (0x7ffe < (ushort)param_1) goto LAB_0048863e;
      *(undefined2 *)piVar4 = uStack_2a;
      *(uint *)((int)piVar4 + 2) = CONCAT22(uStack_26,local_28);
      *(uint *)((int)piVar4 + 6) = CONCAT13(bStack_21,CONCAT12(uStack_22,local_24));
      uVar6 = (ushort)param_1 | uVar11;
    }
    *(ushort *)((int)piVar4 + 10) = uVar6;
  }
  else {
LAB_0048863e:
    piVar4[1] = 0;
    *piVar4 = 0;
    piVar4[2] = (-(uint)(uVar11 != 0) & 0x80000000) + 0x7fff8000;
  }
  return;
}

// ===== 0x488669  FUN_00488669  (140 байт)
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __cdecl FUN_00488669(int *param_1,uint param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  ushort *puVar4;
  uint unaff_retaddr;
  ushort local_14;
  undefined4 local_12;
  undefined2 uStack_e;
  undefined4 uStack_c;
  uint local_8;
  
  local_8 = DAT_512dfc ^ unaff_retaddr;
  iVar3 = 0x513960;
  if (param_2 != 0) {
    if ((int)param_2 < 0) {
      param_2 = -param_2;
      iVar3 = 0x513ac0;
    }
    if (param_3 == 0) {
      *(undefined2 *)param_1 = 0;
    }
    while (param_2 != 0) {
      uVar1 = (int)param_2 >> 3;
      uVar2 = param_2 & 7;
      iVar3 = iVar3 + 0x54;
      param_2 = uVar1;
      if (uVar2 != 0) {
        puVar4 = (ushort *)(iVar3 + uVar2 * 0xc);
        if (0x7fff < *puVar4) {
          local_14 = (ushort)*(undefined4 *)puVar4;
          local_12._0_2_ = (undefined2)((uint)*(undefined4 *)puVar4 >> 0x10);
          local_12._2_2_ = (undefined2)*(undefined4 *)(puVar4 + 2);
          uStack_e = (undefined2)((uint)*(undefined4 *)(puVar4 + 2) >> 0x10);
          uStack_c = *(undefined4 *)(puVar4 + 4);
          local_12 = CONCAT22(local_12._2_2_,(undefined2)local_12) + -1;
          puVar4 = &local_14;
        }
        FUN_00488431(param_1,(int *)puVar4);
      }
    }
  }
  return;
}

// ===== 0x4886f5  FUN_004886f5  (131 байт)
undefined4 __cdecl FUN_004886f5(uint param_1)

{
  intptr_t iVar1;
  intptr_t iVar2;
  HANDLE hObject;
  BOOL BVar3;
  DWORD DVar4;
  undefined4 uVar5;
  
  iVar1 = __get_osfhandle(param_1);
  if (iVar1 != -1) {
    if ((param_1 == 1) || (param_1 == 2)) {
      iVar1 = __get_osfhandle(2);
      iVar2 = __get_osfhandle(1);
      if (iVar2 == iVar1) goto LAB_00488743;
    }
    hObject = (HANDLE)__get_osfhandle(param_1);
    BVar3 = CloseHandle(hObject);
    if (BVar3 == 0) {
      DVar4 = GetLastError();
      goto LAB_00488745;
    }
  }
LAB_00488743:
  DVar4 = 0;
LAB_00488745:
  __free_osfhnd(param_1);
  *(undefined1 *)((&DAT_51e8a0)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) = 0;
  if (DVar4 == 0) {
    uVar5 = 0;
  }
  else {
    __dosmaperr(DVar4);
    uVar5 = 0xffffffff;
  }
  return uVar5;
}

// ===== 0x488778  FUN_00488778  (144 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    __close
   
   Library: Visual Studio 2003 Release */

int __cdecl __close(int _FileHandle)

{
  int *piVar1;
  ulong *puVar2;
  int iVar3;
  int local_20;
  
  if ((uint)_FileHandle < DAT_51e888) {
    iVar3 = (_FileHandle & 0x1fU) * 0x24;
    if ((*(byte *)((&DAT_51e8a0)[_FileHandle >> 5] + 4 + iVar3) & 1) != 0) {
      FUN_00487403(_FileHandle);
      if ((*(byte *)((&DAT_51e8a0)[_FileHandle >> 5] + 4 + iVar3) & 1) == 0) {
        piVar1 = FUN_00482356();
        *piVar1 = 9;
        local_20 = -1;
      }
      else {
        local_20 = FUN_004886f5(_FileHandle);
      }
      FUN_004887ef();
      return local_20;
    }
  }
  piVar1 = FUN_00482356();
  *piVar1 = 9;
  puVar2 = FUN_0048235f();
  *puVar2 = 0;
  return -1;
}

// ===== 0x4887ef  FUN_004887ef  (8 байт)
void FUN_004887ef(void)

{
  int unaff_EBX;
  
  __unlock_fhandle(unaff_EBX);
  return;
}

// ===== 0x488813  FUN_00488813  (43 байт)
/* Library Function - Single Match
    __freebuf
   
   Library: Visual Studio 2003 Release */

void __cdecl __freebuf(FILE *_File)

{
  if (((_File->_flag & 0x83U) != 0) && ((_File->_flag & 8U) != 0)) {
    _free(_File->_base);
    *(ushort *)&_File->_flag = (ushort)_File->_flag & 0xfbf7;
    _File->_ptr = (char *)0x0;
    _File->_base = (char *)0x0;
    _File->_cnt = 0;
  }
  return;
}

// ===== 0x488840  FUN_00488840  (6 байт)
void AVIStreamWrite(void)

{
                    /* WARNING: Could not recover jumptable at 0x00488840. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  AVIStreamWrite();
  return;
}

// ===== 0x488846  FUN_00488846  (6 байт)
void AVIFileInit(void)

{
                    /* WARNING: Could not recover jumptable at 0x00488846. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  AVIFileInit();
  return;
}

// ===== 0x48884c  FUN_0048884c  (6 байт)
void VideoForWindowsVersion(void)

{
                    /* WARNING: Could not recover jumptable at 0x0048884c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  VideoForWindowsVersion();
  return;
}

// ===== 0x488852  FUN_00488852  (6 байт)
void AVIFileExit(void)

{
                    /* WARNING: Could not recover jumptable at 0x00488852. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  AVIFileExit();
  return;
}

// ===== 0x488858  FUN_00488858  (6 байт)
void AVIFileRelease(void)

{
                    /* WARNING: Could not recover jumptable at 0x00488858. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  AVIFileRelease();
  return;
}

// ===== 0x48885e  FUN_0048885e  (6 байт)
void AVIStreamRelease(void)

{
                    /* WARNING: Could not recover jumptable at 0x0048885e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  AVIStreamRelease();
  return;
}

// ===== 0x488864  FUN_00488864  (6 байт)
void AVIStreamSetFormat(void)

{
                    /* WARNING: Could not recover jumptable at 0x00488864. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  AVIStreamSetFormat();
  return;
}

// ===== 0x48886a  FUN_0048886a  (6 байт)
void AVIMakeCompressedStream(void)

{
                    /* WARNING: Could not recover jumptable at 0x0048886a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  AVIMakeCompressedStream();
  return;
}

// ===== 0x488870  FUN_00488870  (6 байт)
void AVISaveOptionsFree(void)

{
                    /* WARNING: Could not recover jumptable at 0x00488870. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  AVISaveOptionsFree();
  return;
}

// ===== 0x488876  FUN_00488876  (6 байт)
void AVISaveOptions(void)

{
                    /* WARNING: Could not recover jumptable at 0x00488876. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  AVISaveOptions();
  return;
}

// ===== 0x48887c  FUN_0048887c  (6 байт)
void AVIFileCreateStreamA(void)

{
                    /* WARNING: Could not recover jumptable at 0x0048887c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  AVIFileCreateStreamA();
  return;
}

// ===== 0x488882  FUN_00488882  (6 байт)
void AVIFileOpenA(void)

{
                    /* WARNING: Could not recover jumptable at 0x00488882. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  AVIFileOpenA();
  return;
}

// ===== 0x48888e  FUN_0048888e  (253 байт)
/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Unable to track spacebase fully for stack */
/* Library Function - Single Match
    __strlwr
   
   Library: Visual Studio 2003 Release */

char * __cdecl __strlwr(char *_String)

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
      if (('@' < cVar1) && (cVar1 < '[')) {
        *pcVar9 = cVar1 + ' ';
      }
      pcVar9 = pcVar9 + 1;
      cVar1 = *pcVar9;
    }
    return _String;
  }
  uStackY_5c = 0x488902;
  iVar6 = ___crtLCMapStringA(_Plocinfo,(LPCWSTR)0x100,(DWORD)_String,(LPCSTR)0xffffffff,0,(LPSTR)0x0
                             ,ptVar5->lc_codepage,1,unaff_EDI);
  if (iVar6 == 0) {
    return _String;
  }
  puVar7 = (undefined1 *)(iVar6 + 3U & 0xfffffffc);
  iVar2 = -(int)puVar7;
  puVar8 = &stack0xffffffc8 + iVar2;
  if (&stack0xffffffc8 == puVar7) {
    *(int *)(&stack0xffffffc4 + iVar2) = iVar6;
    *(undefined4 *)(&stack0xffffffc0 + iVar2) = 0x48894f;
    puVar8 = _malloc(*(size_t *)(&stack0xffffffc4 + iVar2));
    bVar3 = true;
    if (puVar8 == (void *)0x0) goto LAB_0048898a;
  }
  *(undefined4 *)(&stack0xffffffc4 + iVar2) = 1;
  *(uint *)(&stack0xffffffc0 + iVar2) = ptVar5->lc_codepage;
  *(int *)(&stack0xffffffbc + iVar2) = iVar6;
  *(undefined1 **)(&stack0xffffffb8 + iVar2) = puVar8;
  *(undefined4 *)(&stack0xffffffb4 + iVar2) = 0xffffffff;
  *(char **)(&stack0xffffffb0 + iVar2) = _String;
  *(undefined4 *)(&stack0xffffffac + iVar2) = 0x100;
  *(wchar_t **)(&stack0xffffffa8 + iVar2) = ptVar5->lc_category[0].wlocale;
  *(undefined4 *)((int)&uStackY_5c + iVar2) = 0x488978;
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
    *(undefined4 *)(&stack0xffffffbc + iVar2) = 0x488988;
    FUN_004818c0(*(uint **)(&stack0xffffffc0 + iVar2),*(uint **)(&stack0xffffffc4 + iVar2));
  }
LAB_0048898a:
  if (bVar3) {
    *(undefined1 **)(&stack0xffffffc4 + iVar2) = puVar8;
    *(undefined4 *)(&stack0xffffffc0 + iVar2) = 0x488995;
    _free(*(void **)(&stack0xffffffc4 + iVar2));
  }
  return _String;
}

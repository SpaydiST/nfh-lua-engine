// Заглушки очистки при исключениях (сгенерированы компилятором MSVC; вызывают деструкторы локальных объектов)
// Neighbours from Hell, Build 84 (JoWooD, 2004-11-05). Адреса 0x488888–0x4973f6, функций: 4723.
// Это очищенный вывод декомпилятора Ghidra (через REA), а не исходный код: типы и имена переменных восстановлены машиной,
// служебный код обработки исключений MSVC (ExceptionList, local_4) убран, строки заменены на STR_*, см. include/strings.h.
#include "../../include/strings.h"

// ===== 0x488888  FUN_00488888  (6 байт)
void RtlUnwind(PVOID TargetFrame,PVOID TargetIp,PEXCEPTION_RECORD ExceptionRecord,PVOID ReturnValue)

{
                    /* WARNING: Could not recover jumptable at 0x00488888. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  RtlUnwind(TargetFrame,TargetIp,ExceptionRecord,ReturnValue);
  return;
}

// ===== 0x4889b0  FUN_004889b0  (8 байт)
void Unwind_004889b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80(*(int **)(unaff_EBP + -0x44));
  return;
}

// ===== 0x4889b8  FUN_004889b8  (8 байт)
void Unwind_004889b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 8));
  return;
}

// ===== 0x4889d0  FUN_004889d0  (8 байт)
void Unwind_004889d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x488a00  FUN_00488a00  (8 байт)
void Unwind_00488a00(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x488a20  FUN_00488a20  (8 байт)
void Unwind_00488a20(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x488a28  FUN_00488a28  (8 байт)
void Unwind_00488a28(void)

{
  int unaff_EBP;
  
  FUN_0044bb80(*(int **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x488a40  FUN_00488a40  (8 байт)
void Unwind_00488a40(void)

{
  int unaff_EBP;
  
  FUN_0044bb80(*(int **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x488a60  FUN_00488a60  (8 байт)
void Unwind_00488a60(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x488a68  FUN_00488a68  (8 байт)
void Unwind_00488a68(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x488a70  FUN_00488a70  (8 байт)
void Unwind_00488a70(void)

{
  int unaff_EBP;
  
  FUN_00413590((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x488a90  FUN_00488a90  (8 байт)
void Unwind_00488a90(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x488a98  FUN_00488a98  (8 байт)
void Unwind_00488a98(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x488ab0  FUN_00488ab0  (8 байт)
void Unwind_00488ab0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x488ad0  FUN_00488ad0  (8 байт)
void Unwind_00488ad0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x488af0  FUN_00488af0  (11 байт)
void Unwind_00488af0(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x488b10  FUN_00488b10  (8 байт)
void Unwind_00488b10(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x488b18  FUN_00488b18  (23 байт)
void Unwind_00488b18(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x488b40  FUN_00488b40  (8 байт)
void Unwind_00488b40(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x488b48  FUN_00488b48  (8 байт)
void Unwind_00488b48(void)

{
  int unaff_EBP;
  
  FUN_00413590((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x488b50  FUN_00488b50  (23 байт)
void Unwind_00488b50(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x20) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x488b80  FUN_00488b80  (8 байт)
void Unwind_00488b80(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x488b88  FUN_00488b88  (8 байт)
void Unwind_00488b88(void)

{
  int unaff_EBP;
  
  FUN_00413590((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x488b90  FUN_00488b90  (8 байт)
void Unwind_00488b90(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x488b98  FUN_00488b98  (8 байт)
void Unwind_00488b98(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x488bb0  FUN_00488bb0  (8 байт)
void Unwind_00488bb0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x488bb8  FUN_00488bb8  (8 байт)
void Unwind_00488bb8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x488bc0  FUN_00488bc0  (8 байт)
void Unwind_00488bc0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x488bc8  FUN_00488bc8  (23 байт)
void Unwind_00488bc8(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x488bf0  FUN_00488bf0  (8 байт)
void Unwind_00488bf0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x488bf8  FUN_00488bf8  (8 байт)
void Unwind_00488bf8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x488c00  FUN_00488c00  (23 байт)
void Unwind_00488c00(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x488c30  FUN_00488c30  (8 байт)
void Unwind_00488c30(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x488c38  FUN_00488c38  (8 байт)
void Unwind_00488c38(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x488c40  FUN_00488c40  (8 байт)
void Unwind_00488c40(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x488c48  FUN_00488c48  (23 байт)
void Unwind_00488c48(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x488c70  FUN_00488c70  (11 байт)
void Unwind_00488c70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x488c7b  FUN_00488c7b  (8 байт)
void Unwind_00488c7b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 4));
  return;
}

// ===== 0x488c90  FUN_00488c90  (11 байт)
void Unwind_00488c90(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x488cb0  FUN_00488cb0  (8 байт)
void Unwind_00488cb0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x488cb8  FUN_00488cb8  (23 байт)
void Unwind_00488cb8(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x488ce0  FUN_00488ce0  (8 байт)
void Unwind_00488ce0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x488ce8  FUN_00488ce8  (8 байт)
void Unwind_00488ce8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 8));
  return;
}

// ===== 0x488cf0  FUN_00488cf0  (23 байт)
void Unwind_00488cf0(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x10) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x488d20  FUN_00488d20  (8 байт)
void Unwind_00488d20(void)

{
  int unaff_EBP;
  
  FUN_00404350(unaff_EBP + -0x50);
  return;
}

// ===== 0x488d50  FUN_00488d50  (11 байт)
void Unwind_00488d50(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x2c) + 4));
  return;
}

// ===== 0x488d70  FUN_00488d70  (11 байт)
void Unwind_00488d70(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x488d90  FUN_00488d90  (8 байт)
void Unwind_00488d90(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x488db0  FUN_00488db0  (8 байт)
void Unwind_00488db0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x488db8  FUN_00488db8  (8 байт)
void Unwind_00488db8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x488dc0  FUN_00488dc0  (8 байт)
void Unwind_00488dc0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x488dc8  FUN_00488dc8  (23 байт)
void Unwind_00488dc8(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x488df0  FUN_00488df0  (14 байт)
void Unwind_00488df0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x104));
  return;
}

// ===== 0x488e10  FUN_00488e10  (14 байт)
void Unwind_00488e10(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x104));
  return;
}

// ===== 0x488e1e  FUN_00488e1e  (8 байт)
void Unwind_00488e1e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 4));
  return;
}

// ===== 0x488e30  FUN_00488e30  (11 байт)
void Unwind_00488e30(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x488e50  FUN_00488e50  (8 байт)
void Unwind_00488e50(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x488e58  FUN_00488e58  (23 байт)
void Unwind_00488e58(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x488e80  FUN_00488e80  (8 байт)
void Unwind_00488e80(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x488e88  FUN_00488e88  (8 байт)
void Unwind_00488e88(void)

{
  int unaff_EBP;
  
  FUN_0044bb80(*(int **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x488ea0  FUN_00488ea0  (8 байт)
void Unwind_00488ea0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80(*(int **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x488ec0  FUN_00488ec0  (8 байт)
void Unwind_00488ec0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x488ee0  FUN_00488ee0  (8 байт)
void Unwind_00488ee0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x488f00  FUN_00488f00  (8 байт)
void Unwind_00488f00(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x488f08  FUN_00488f08  (8 байт)
void Unwind_00488f08(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x488f10  FUN_00488f10  (23 байт)
void Unwind_00488f10(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x488f40  FUN_00488f40  (8 байт)
void Unwind_00488f40(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x488f48  FUN_00488f48  (8 байт)
void Unwind_00488f48(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x488f50  FUN_00488f50  (23 байт)
void Unwind_00488f50(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x488f80  FUN_00488f80  (8 байт)
void Unwind_00488f80(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x488f88  FUN_00488f88  (8 байт)
void Unwind_00488f88(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x488f90  FUN_00488f90  (8 байт)
void Unwind_00488f90(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x488f98  FUN_00488f98  (23 байт)
void Unwind_00488f98(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x30) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x488faf  FUN_00488faf  (8 байт)
void Unwind_00488faf(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x488fb7  FUN_00488fb7  (8 байт)
void Unwind_00488fb7(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x488fd0  FUN_00488fd0  (8 байт)
void Unwind_00488fd0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x488ff0  FUN_00488ff0  (8 байт)
void Unwind_00488ff0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x488ff8  FUN_00488ff8  (8 байт)
void Unwind_00488ff8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x489000  FUN_00489000  (8 байт)
void Unwind_00489000(void)

{
  int unaff_EBP;
  
  FUN_00413590((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x489020  FUN_00489020  (8 байт)
void Unwind_00489020(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x489028  FUN_00489028  (8 байт)
void Unwind_00489028(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x489040  FUN_00489040  (8 байт)
void Unwind_00489040(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x489048  FUN_00489048  (8 байт)
void Unwind_00489048(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x489060  FUN_00489060  (8 байт)
void Unwind_00489060(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x489068  FUN_00489068  (8 байт)
void Unwind_00489068(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x489070  FUN_00489070  (8 байт)
void Unwind_00489070(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x489090  FUN_00489090  (8 байт)
void Unwind_00489090(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x489098  FUN_00489098  (8 байт)
void Unwind_00489098(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4890a0  FUN_004890a0  (8 байт)
void Unwind_004890a0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4890a8  FUN_004890a8  (8 байт)
void Unwind_004890a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4890c0  FUN_004890c0  (8 байт)
void Unwind_004890c0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4890c8  FUN_004890c8  (8 байт)
void Unwind_004890c8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4890d0  FUN_004890d0  (8 байт)
void Unwind_004890d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4890f0  FUN_004890f0  (8 байт)
void Unwind_004890f0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4890f8  FUN_004890f8  (8 байт)
void Unwind_004890f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x489100  FUN_00489100  (8 байт)
void Unwind_00489100(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x489108  FUN_00489108  (8 байт)
void Unwind_00489108(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x489120  FUN_00489120  (8 байт)
void Unwind_00489120(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x489128  FUN_00489128  (8 байт)
void Unwind_00489128(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x489130  FUN_00489130  (8 байт)
void Unwind_00489130(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x489138  FUN_00489138  (8 байт)
void Unwind_00489138(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x489140  FUN_00489140  (8 байт)
void Unwind_00489140(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x489148  FUN_00489148  (8 байт)
void Unwind_00489148(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x489160  FUN_00489160  (11 байт)
void Unwind_00489160(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x489180  FUN_00489180  (8 байт)
void Unwind_00489180(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x489188  FUN_00489188  (8 байт)
void Unwind_00489188(void)

{
  int unaff_EBP;
  
  FUN_0041ff90(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x489190  FUN_00489190  (11 байт)
void Unwind_00489190(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x10));
  return;
}

// ===== 0x4891b0  FUN_004891b0  (8 байт)
void Unwind_004891b0(void)

{
  int unaff_EBP;
  
  FUN_0041ff90(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4891d0  FUN_004891d0  (8 байт)
void Unwind_004891d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4891d8  FUN_004891d8  (11 байт)
void Unwind_004891d8(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + 0xc));
  return;
}

// ===== 0x4891e3  FUN_004891e3  (8 байт)
void Unwind_004891e3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x4891eb  FUN_004891eb  (11 байт)
void Unwind_004891eb(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + 0xc));
  return;
}

// ===== 0x4891f6  FUN_004891f6  (8 байт)
void Unwind_004891f6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4891fe  FUN_004891fe  (11 байт)
void Unwind_004891fe(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x24));
  return;
}

// ===== 0x489209  FUN_00489209  (8 байт)
void Unwind_00489209(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x489211  FUN_00489211  (11 байт)
void Unwind_00489211(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48921c  FUN_0048921c  (8 байт)
void Unwind_0048921c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x489230  FUN_00489230  (11 байт)
void Unwind_00489230(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x489250  FUN_00489250  (8 байт)
void Unwind_00489250(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x489270  FUN_00489270  (8 байт)
void Unwind_00489270(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x489278  FUN_00489278  (8 байт)
void Unwind_00489278(void)

{
  int unaff_EBP;
  
  FUN_00418080((undefined4 *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x489290  FUN_00489290  (8 байт)
void Unwind_00489290(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x489298  FUN_00489298  (8 байт)
void Unwind_00489298(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4892a0  FUN_004892a0  (23 байт)
void Unwind_004892a0(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x4892d0  FUN_004892d0  (8 байт)
void Unwind_004892d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4892d8  FUN_004892d8  (23 байт)
void Unwind_004892d8(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x30) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x4892ef  FUN_004892ef  (8 байт)
void Unwind_004892ef(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x4892f7  FUN_004892f7  (8 байт)
void Unwind_004892f7(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x4892ff  FUN_004892ff  (8 байт)
void Unwind_004892ff(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x489307  FUN_00489307  (8 байт)
void Unwind_00489307(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x489320  FUN_00489320  (8 байт)
void Unwind_00489320(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x489328  FUN_00489328  (8 байт)
void Unwind_00489328(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x489330  FUN_00489330  (8 байт)
void Unwind_00489330(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x489338  FUN_00489338  (8 байт)
void Unwind_00489338(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x489340  FUN_00489340  (8 байт)
void Unwind_00489340(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x489348  FUN_00489348  (8 байт)
void Unwind_00489348(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x489350  FUN_00489350  (8 байт)
void Unwind_00489350(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x489358  FUN_00489358  (8 байт)
void Unwind_00489358(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x489370  FUN_00489370  (8 байт)
void Unwind_00489370(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x489378  FUN_00489378  (23 байт)
void Unwind_00489378(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x4893a0  FUN_004893a0  (8 байт)
void Unwind_004893a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x4893a8  FUN_004893a8  (8 байт)
void Unwind_004893a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x4893b0  FUN_004893b0  (8 байт)
void Unwind_004893b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 4));
  return;
}

// ===== 0x4893b8  FUN_004893b8  (8 байт)
void Unwind_004893b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 8));
  return;
}

// ===== 0x4893c0  FUN_004893c0  (8 байт)
void Unwind_004893c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x4893c8  FUN_004893c8  (8 байт)
void Unwind_004893c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x1c));
  return;
}

// ===== 0x4893e0  FUN_004893e0  (11 байт)
void Unwind_004893e0(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x489400  FUN_00489400  (8 байт)
void Unwind_00489400(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x489408  FUN_00489408  (11 байт)
void Unwind_00489408(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x11c));
  return;
}

// ===== 0x489420  FUN_00489420  (8 байт)
void Unwind_00489420(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x489428  FUN_00489428  (11 байт)
void Unwind_00489428(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x120));
  return;
}

// ===== 0x489440  FUN_00489440  (8 байт)
void Unwind_00489440(void)

{
  int unaff_EBP;
  
  FUN_00426b00(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x489448  FUN_00489448  (11 байт)
void Unwind_00489448(void)

{
  int unaff_EBP;
  
  FUN_004359c0(*(int *)(unaff_EBP + -0x10) + 0x40);
  return;
}

// ===== 0x489460  FUN_00489460  (8 байт)
void Unwind_00489460(void)

{
  int unaff_EBP;
  
  FUN_0041ad10(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x489468  FUN_00489468  (14 байт)
void Unwind_00489468(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x4a0));
  return;
}

// ===== 0x489476  FUN_00489476  (14 байт)
void Unwind_00489476(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x4c0));
  return;
}

// ===== 0x489484  FUN_00489484  (14 байт)
void Unwind_00489484(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x4c4));
  return;
}

// ===== 0x4894a0  FUN_004894a0  (8 байт)
void Unwind_004894a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x4894a8  FUN_004894a8  (8 байт)
void Unwind_004894a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4894b0  FUN_004894b0  (23 байт)
void Unwind_004894b0(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x20) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x4894e0  FUN_004894e0  (11 байт)
void Unwind_004894e0(void)

{
  int unaff_EBP;
  
  FUN_00429ab0((undefined4 *)(*(int *)(unaff_EBP + -0x14) + 4));
  return;
}

// ===== 0x489500  FUN_00489500  (11 байт)
void Unwind_00489500(void)

{
  int unaff_EBP;
  
  FUN_00429ab0((undefined4 *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x489520  FUN_00489520  (11 байт)
void Unwind_00489520(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x489540  FUN_00489540  (8 байт)
void Unwind_00489540(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x489548  FUN_00489548  (23 байт)
void Unwind_00489548(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x489570  FUN_00489570  (11 байт)
void Unwind_00489570(void)

{
  int unaff_EBP;
  
  FUN_00429ab0((undefined4 *)(*(int *)(unaff_EBP + -0x14) + 8));
  return;
}

// ===== 0x489590  FUN_00489590  (11 байт)
void Unwind_00489590(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4895b0  FUN_004895b0  (8 байт)
void Unwind_004895b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4895b8  FUN_004895b8  (8 байт)
void Unwind_004895b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4895c0  FUN_004895c0  (23 байт)
void Unwind_004895c0(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x10) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x4895f0  FUN_004895f0  (8 байт)
void Unwind_004895f0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4895f8  FUN_004895f8  (8 байт)
void Unwind_004895f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80(*(int **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x489610  FUN_00489610  (8 байт)
void Unwind_00489610(void)

{
  int unaff_EBP;
  
  FUN_0044bb80(*(int **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x489630  FUN_00489630  (8 байт)
void Unwind_00489630(void)

{
  int unaff_EBP;
  
  FUN_0041d520((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x489650  FUN_00489650  (11 байт)
void Unwind_00489650(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x10));
  return;
}

// ===== 0x489670  FUN_00489670  (11 байт)
void Unwind_00489670(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x489690  FUN_00489690  (8 байт)
void Unwind_00489690(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4896b0  FUN_004896b0  (8 байт)
void Unwind_004896b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4896b8  FUN_004896b8  (8 байт)
void Unwind_004896b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4896c0  FUN_004896c0  (8 байт)
void Unwind_004896c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4896c8  FUN_004896c8  (23 байт)
void Unwind_004896c8(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x4896f0  FUN_004896f0  (8 байт)
void Unwind_004896f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4896f8  FUN_004896f8  (23 байт)
void Unwind_004896f8(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x489720  FUN_00489720  (11 байт)
void Unwind_00489720(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x489740  FUN_00489740  (8 байт)
void Unwind_00489740(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x489748  FUN_00489748  (8 байт)
void Unwind_00489748(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x489750  FUN_00489750  (8 байт)
void Unwind_00489750(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x489758  FUN_00489758  (8 байт)
void Unwind_00489758(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x489770  FUN_00489770  (8 байт)
void Unwind_00489770(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x489778  FUN_00489778  (8 байт)
void Unwind_00489778(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x489780  FUN_00489780  (8 байт)
void Unwind_00489780(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x489788  FUN_00489788  (8 байт)
void Unwind_00489788(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x489790  FUN_00489790  (8 байт)
void Unwind_00489790(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x489798  FUN_00489798  (8 байт)
void Unwind_00489798(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x4897b0  FUN_004897b0  (11 байт)
void Unwind_004897b0(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4897d0  FUN_004897d0  (8 байт)
void Unwind_004897d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4897f0  FUN_004897f0  (8 байт)
void Unwind_004897f0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4897f8  FUN_004897f8  (8 байт)
void Unwind_004897f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x70));
  return;
}

// ===== 0x489800  FUN_00489800  (8 байт)
void Unwind_00489800(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x489808  FUN_00489808  (8 байт)
void Unwind_00489808(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x74));
  return;
}

// ===== 0x489810  FUN_00489810  (8 байт)
void Unwind_00489810(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x5c));
  return;
}

// ===== 0x489818  FUN_00489818  (8 байт)
void Unwind_00489818(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x58));
  return;
}

// ===== 0x489820  FUN_00489820  (8 байт)
void Unwind_00489820(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x54));
  return;
}

// ===== 0x489828  FUN_00489828  (8 байт)
void Unwind_00489828(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x50));
  return;
}

// ===== 0x489840  FUN_00489840  (8 байт)
void Unwind_00489840(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x489848  FUN_00489848  (8 байт)
void Unwind_00489848(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x58));
  return;
}

// ===== 0x489850  FUN_00489850  (8 байт)
void Unwind_00489850(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x5c));
  return;
}

// ===== 0x489858  FUN_00489858  (8 байт)
void Unwind_00489858(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x489860  FUN_00489860  (8 байт)
void Unwind_00489860(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x489868  FUN_00489868  (8 байт)
void Unwind_00489868(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x489880  FUN_00489880  (8 байт)
void Unwind_00489880(void)

{
  int unaff_EBP;
  
  FUN_0044bb80(*(int **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4898a0  FUN_004898a0  (8 байт)
void Unwind_004898a0(void)

{
  int unaff_EBP;
  
  FUN_00420110(*(int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4898a8  FUN_004898a8  (14 байт)
void Unwind_004898a8(void)

{
  int unaff_EBP;
  
  FUN_0042ac80((undefined4 *)(*(int *)(unaff_EBP + -0x10) + 0x20c));
  return;
}

// ===== 0x4898c0  FUN_004898c0  (8 байт)
void Unwind_004898c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x4898c8  FUN_004898c8  (8 байт)
void Unwind_004898c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4898e0  FUN_004898e0  (8 байт)
void Unwind_004898e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x489900  FUN_00489900  (8 байт)
void Unwind_00489900(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x489908  FUN_00489908  (8 байт)
void Unwind_00489908(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x489920  FUN_00489920  (8 байт)
void Unwind_00489920(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x489928  FUN_00489928  (8 байт)
void Unwind_00489928(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x489930  FUN_00489930  (8 байт)
void Unwind_00489930(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x489938  FUN_00489938  (8 байт)
void Unwind_00489938(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x489950  FUN_00489950  (8 байт)
void Unwind_00489950(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x489958  FUN_00489958  (8 байт)
void Unwind_00489958(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x489960  FUN_00489960  (8 байт)
void Unwind_00489960(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x489968  FUN_00489968  (8 байт)
void Unwind_00489968(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x489970  FUN_00489970  (8 байт)
void Unwind_00489970(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x489978  FUN_00489978  (8 байт)
void Unwind_00489978(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x489980  FUN_00489980  (8 байт)
void Unwind_00489980(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x489988  FUN_00489988  (8 байт)
void Unwind_00489988(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4899a0  FUN_004899a0  (8 байт)
void Unwind_004899a0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4899a8  FUN_004899a8  (8 байт)
void Unwind_004899a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x4899b0  FUN_004899b0  (8 байт)
void Unwind_004899b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x4899b8  FUN_004899b8  (8 байт)
void Unwind_004899b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x4899c0  FUN_004899c0  (8 байт)
void Unwind_004899c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4899c8  FUN_004899c8  (8 байт)
void Unwind_004899c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4899e0  FUN_004899e0  (8 байт)
void Unwind_004899e0(void)

{
  int unaff_EBP;
  
  FUN_00404350(unaff_EBP + -0x50);
  return;
}

// ===== 0x489a00  FUN_00489a00  (11 байт)
void Unwind_00489a00(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x489a20  FUN_00489a20  (11 байт)
void Unwind_00489a20(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x489a40  FUN_00489a40  (8 байт)
void Unwind_00489a40(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x489a48  FUN_00489a48  (8 байт)
void Unwind_00489a48(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x489a50  FUN_00489a50  (8 байт)
void Unwind_00489a50(void)

{
  int unaff_EBP;
  
  FUN_00420110(*(int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x489a58  FUN_00489a58  (14 байт)
void Unwind_00489a58(void)

{
  int unaff_EBP;
  
  FUN_0042ac80((undefined4 *)(*(int *)(unaff_EBP + -0x14) + 0x20c));
  return;
}

// ===== 0x489a66  FUN_00489a66  (8 байт)
void Unwind_00489a66(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x489a6e  FUN_00489a6e  (14 байт)
void Unwind_00489a6e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x218));
  return;
}

// ===== 0x489a90  FUN_00489a90  (11 байт)
void Unwind_00489a90(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -8));
  return;
}

// ===== 0x489ab0  FUN_00489ab0  (8 байт)
void Unwind_00489ab0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x489ab8  FUN_00489ab8  (8 байт)
void Unwind_00489ab8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x489ac0  FUN_00489ac0  (8 байт)
void Unwind_00489ac0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x489af0  FUN_00489af0  (8 байт)
void Unwind_00489af0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x489af8  FUN_00489af8  (8 байт)
void Unwind_00489af8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x489b10  FUN_00489b10  (8 байт)
void Unwind_00489b10(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x489b18  FUN_00489b18  (8 байт)
void Unwind_00489b18(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x489b20  FUN_00489b20  (8 байт)
void Unwind_00489b20(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x489b40  FUN_00489b40  (8 байт)
void Unwind_00489b40(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 4));
  return;
}

// ===== 0x489b60  FUN_00489b60  (8 байт)
void Unwind_00489b60(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x489b80  FUN_00489b80  (8 байт)
void Unwind_00489b80(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 8));
  return;
}

// ===== 0x489ba0  FUN_00489ba0  (17 байт)
void Unwind_00489ba0(void)

{
  FUN_00416610();
  return;
}

// ===== 0x489bc0  FUN_00489bc0  (8 байт)
void Unwind_00489bc0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x489be0  FUN_00489be0  (8 байт)
void Unwind_00489be0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x489be8  FUN_00489be8  (8 байт)
void Unwind_00489be8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x489c00  FUN_00489c00  (8 байт)
void Unwind_00489c00(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x489c08  FUN_00489c08  (23 байт)
void Unwind_00489c08(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x10) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x489c30  FUN_00489c30  (11 байт)
void Unwind_00489c30(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x489c50  FUN_00489c50  (8 байт)
void Unwind_00489c50(void)

{
  int unaff_EBP;
  
  FUN_00423fd0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x489c70  FUN_00489c70  (8 байт)
void Unwind_00489c70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x489c78  FUN_00489c78  (8 байт)
void Unwind_00489c78(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x489c80  FUN_00489c80  (8 байт)
void Unwind_00489c80(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 8));
  return;
}

// ===== 0x489c88  FUN_00489c88  (8 байт)
void Unwind_00489c88(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x489c90  FUN_00489c90  (8 байт)
void Unwind_00489c90(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x489c98  FUN_00489c98  (8 байт)
void Unwind_00489c98(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x489ca0  FUN_00489ca0  (8 байт)
void Unwind_00489ca0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x489ca8  FUN_00489ca8  (8 байт)
void Unwind_00489ca8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x489cb0  FUN_00489cb0  (8 байт)
void Unwind_00489cb0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x489cb8  FUN_00489cb8  (8 байт)
void Unwind_00489cb8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x489cc0  FUN_00489cc0  (8 байт)
void Unwind_00489cc0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x489cc8  FUN_00489cc8  (8 байт)
void Unwind_00489cc8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x489cd0  FUN_00489cd0  (8 байт)
void Unwind_00489cd0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x489cd8  FUN_00489cd8  (23 байт)
void Unwind_00489cd8(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x1c) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x489d00  FUN_00489d00  (8 байт)
void Unwind_00489d00(void)

{
  int unaff_EBP;
  
  FUN_004244e0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x489d20  FUN_00489d20  (8 байт)
void Unwind_00489d20(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x489d28  FUN_00489d28  (8 байт)
void Unwind_00489d28(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x489d30  FUN_00489d30  (8 байт)
void Unwind_00489d30(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x489d38  FUN_00489d38  (23 байт)
void Unwind_00489d38(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x489d60  FUN_00489d60  (8 байт)
void Unwind_00489d60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 4));
  return;
}

// ===== 0x489d68  FUN_00489d68  (8 байт)
void Unwind_00489d68(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x489d70  FUN_00489d70  (8 байт)
void Unwind_00489d70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x489d90  FUN_00489d90  (11 байт)
void Unwind_00489d90(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x489db0  FUN_00489db0  (8 байт)
void Unwind_00489db0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x80));
  return;
}

// ===== 0x489db8  FUN_00489db8  (8 байт)
void Unwind_00489db8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x7c));
  return;
}

// ===== 0x489dc0  FUN_00489dc0  (8 байт)
void Unwind_00489dc0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x78));
  return;
}

// ===== 0x489dc8  FUN_00489dc8  (8 байт)
void Unwind_00489dc8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x74));
  return;
}

// ===== 0x489dd0  FUN_00489dd0  (8 байт)
void Unwind_00489dd0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x70));
  return;
}

// ===== 0x489dd8  FUN_00489dd8  (8 байт)
void Unwind_00489dd8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x6c));
  return;
}

// ===== 0x489de0  FUN_00489de0  (8 байт)
void Unwind_00489de0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x68));
  return;
}

// ===== 0x489de8  FUN_00489de8  (8 байт)
void Unwind_00489de8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -100));
  return;
}

// ===== 0x489df0  FUN_00489df0  (8 байт)
void Unwind_00489df0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x60));
  return;
}

// ===== 0x489df8  FUN_00489df8  (8 байт)
void Unwind_00489df8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x5c));
  return;
}

// ===== 0x489e00  FUN_00489e00  (8 байт)
void Unwind_00489e00(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x58));
  return;
}

// ===== 0x489e08  FUN_00489e08  (8 байт)
void Unwind_00489e08(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x54));
  return;
}

// ===== 0x489e10  FUN_00489e10  (8 байт)
void Unwind_00489e10(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x50));
  return;
}

// ===== 0x489e18  FUN_00489e18  (8 байт)
void Unwind_00489e18(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x489e20  FUN_00489e20  (8 байт)
void Unwind_00489e20(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x489e28  FUN_00489e28  (8 байт)
void Unwind_00489e28(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x489e30  FUN_00489e30  (8 байт)
void Unwind_00489e30(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x489e38  FUN_00489e38  (8 байт)
void Unwind_00489e38(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x489e40  FUN_00489e40  (8 байт)
void Unwind_00489e40(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x489e48  FUN_00489e48  (8 байт)
void Unwind_00489e48(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x489e50  FUN_00489e50  (8 байт)
void Unwind_00489e50(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x489e58  FUN_00489e58  (8 байт)
void Unwind_00489e58(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x489e60  FUN_00489e60  (8 байт)
void Unwind_00489e60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x489e68  FUN_00489e68  (8 байт)
void Unwind_00489e68(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x489e70  FUN_00489e70  (8 байт)
void Unwind_00489e70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x489e78  FUN_00489e78  (8 байт)
void Unwind_00489e78(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x489e80  FUN_00489e80  (23 байт)
void Unwind_00489e80(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x10) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x489eb0  FUN_00489eb0  (8 байт)
void Unwind_00489eb0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x489eb8  FUN_00489eb8  (8 байт)
void Unwind_00489eb8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x489ec0  FUN_00489ec0  (8 байт)
void Unwind_00489ec0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x489ec8  FUN_00489ec8  (8 байт)
void Unwind_00489ec8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x489ed0  FUN_00489ed0  (8 байт)
void Unwind_00489ed0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x489ed8  FUN_00489ed8  (8 байт)
void Unwind_00489ed8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x489ee0  FUN_00489ee0  (8 байт)
void Unwind_00489ee0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x489ee8  FUN_00489ee8  (8 байт)
void Unwind_00489ee8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x489ef0  FUN_00489ef0  (8 байт)
void Unwind_00489ef0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x489ef8  FUN_00489ef8  (23 байт)
void Unwind_00489ef8(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x10) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x489f20  FUN_00489f20  (8 байт)
void Unwind_00489f20(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x489f28  FUN_00489f28  (8 байт)
void Unwind_00489f28(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 8));
  return;
}

// ===== 0x489f30  FUN_00489f30  (8 байт)
void Unwind_00489f30(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x489f38  FUN_00489f38  (23 байт)
void Unwind_00489f38(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x24) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x489f60  FUN_00489f60  (8 байт)
void Unwind_00489f60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x489f80  FUN_00489f80  (11 байт)
void Unwind_00489f80(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x10));
  return;
}

// ===== 0x489f8b  FUN_00489f8b  (11 байт)
void Unwind_00489f8b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x14));
  return;
}

// ===== 0x489f96  FUN_00489f96  (11 байт)
void Unwind_00489f96(void)

{
  int unaff_EBP;
  
  thunk_FUN_00421f10(*(int *)(unaff_EBP + -0x10) + 0x20);
  return;
}

// ===== 0x489fb0  FUN_00489fb0  (8 байт)
void Unwind_00489fb0(void)

{
  int unaff_EBP;
  
  FUN_00404350(unaff_EBP + -0x50);
  return;
}

// ===== 0x489fd0  FUN_00489fd0  (8 байт)
void Unwind_00489fd0(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x489ff0  FUN_00489ff0  (11 байт)
void Unwind_00489ff0(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0xa4));
  return;
}

// ===== 0x48a010  FUN_0048a010  (8 байт)
void Unwind_0048a010(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48a030  FUN_0048a030  (8 байт)
void Unwind_0048a030(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48a050  FUN_0048a050  (8 байт)
void Unwind_0048a050(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x48a070  FUN_0048a070  (8 байт)
void Unwind_0048a070(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48a090  FUN_0048a090  (11 байт)
void Unwind_0048a090(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x84));
  return;
}

// ===== 0x48a09b  FUN_0048a09b  (11 байт)
void Unwind_0048a09b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x84));
  return;
}

// ===== 0x48a0b0  FUN_0048a0b0  (8 байт)
void Unwind_0048a0b0(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48a0d0  FUN_0048a0d0  (8 байт)
void Unwind_0048a0d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48a0f0  FUN_0048a0f0  (8 байт)
void Unwind_0048a0f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x48a0f8  FUN_0048a0f8  (8 байт)
void Unwind_0048a0f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x48a110  FUN_0048a110  (8 байт)
void Unwind_0048a110(void)

{
  int unaff_EBP;
  
  FUN_004359c0(unaff_EBP + -0x20);
  return;
}

// ===== 0x48a130  FUN_0048a130  (17 байт)
void Unwind_0048a130(void)

{
  FUN_00416610();
  return;
}

// ===== 0x48a150  FUN_0048a150  (17 байт)
void Unwind_0048a150(void)

{
  FUN_00416610();
  return;
}

// ===== 0x48a170  FUN_0048a170  (8 байт)
void Unwind_0048a170(void)

{
  int unaff_EBP;
  
  FUN_00404350(unaff_EBP + -0x50);
  return;
}

// ===== 0x48a190  FUN_0048a190  (8 байт)
void Unwind_0048a190(void)

{
  int unaff_EBP;
  
  FUN_004359c0(unaff_EBP + -0x2c);
  return;
}

// ===== 0x48a1b0  FUN_0048a1b0  (8 байт)
void Unwind_0048a1b0(void)

{
  int unaff_EBP;
  
  FUN_00426b00(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48a1b8  FUN_0048a1b8  (11 байт)
void Unwind_0048a1b8(void)

{
  int unaff_EBP;
  
  FUN_004359c0(*(int *)(unaff_EBP + -0x10) + 0x40);
  return;
}

// ===== 0x48a1c3  FUN_0048a1c3  (11 байт)
void Unwind_0048a1c3(void)

{
  int unaff_EBP;
  
  FUN_0041ad00(*(int *)(unaff_EBP + -0x10) + 0x54);
  return;
}

// ===== 0x48a1e0  FUN_0048a1e0  (8 байт)
void Unwind_0048a1e0(void)

{
  int unaff_EBP;
  
  FUN_004359e0(unaff_EBP + -0x28);
  return;
}

// ===== 0x48a1e8  FUN_0048a1e8  (8 байт)
void Unwind_0048a1e8(void)

{
  int unaff_EBP;
  
  FUN_004359c0(unaff_EBP + -0x20);
  return;
}

// ===== 0x48a1f0  FUN_0048a1f0  (8 байт)
void Unwind_0048a1f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 4));
  return;
}

// ===== 0x48a1f8  FUN_0048a1f8  (8 байт)
void Unwind_0048a1f8(void)

{
  int unaff_EBP;
  
  FUN_004359c0(unaff_EBP + -0x20);
  return;
}

// ===== 0x48a210  FUN_0048a210  (8 байт)
void Unwind_0048a210(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48a218  FUN_0048a218  (14 байт)
void Unwind_0048a218(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x208));
  return;
}

// ===== 0x48a230  FUN_0048a230  (8 байт)
void Unwind_0048a230(void)

{
  int unaff_EBP;
  
  FUN_0044bb80(*(int **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48a250  FUN_0048a250  (8 байт)
void Unwind_0048a250(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48a270  FUN_0048a270  (8 байт)
void Unwind_0048a270(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48a290  FUN_0048a290  (17 байт)
void Unwind_0048a290(void)

{
  FUN_00416610();
  return;
}

// ===== 0x48a2a1  FUN_0048a2a1  (8 байт)
void Unwind_0048a2a1(void)

{
  int unaff_EBP;
  
  FUN_0044bb80(*(int **)(unaff_EBP + 8));
  return;
}

// ===== 0x48a2c0  FUN_0048a2c0  (17 байт)
void Unwind_0048a2c0(void)

{
  FUN_00416610();
  return;
}

// ===== 0x48a2d1  FUN_0048a2d1  (8 байт)
void Unwind_0048a2d1(void)

{
  int unaff_EBP;
  
  FUN_0044bb80(*(int **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48a2f0  FUN_0048a2f0  (8 байт)
void Unwind_0048a2f0(void)

{
  int unaff_EBP;
  
  FUN_004200a0((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48a310  FUN_0048a310  (8 байт)
void Unwind_0048a310(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48a318  FUN_0048a318  (8 байт)
void Unwind_0048a318(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48a320  FUN_0048a320  (8 байт)
void Unwind_0048a320(void)

{
  int unaff_EBP;
  
  FUN_0042af50((undefined4 *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48a328  FUN_0048a328  (8 байт)
void Unwind_0048a328(void)

{
  int unaff_EBP;
  
  FUN_004200a0((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48a340  FUN_0048a340  (8 байт)
void Unwind_0048a340(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48a348  FUN_0048a348  (8 байт)
void Unwind_0048a348(void)

{
  int unaff_EBP;
  
  FUN_00413590((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48a360  FUN_0048a360  (8 байт)
void Unwind_0048a360(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48a368  FUN_0048a368  (8 байт)
void Unwind_0048a368(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48a370  FUN_0048a370  (8 байт)
void Unwind_0048a370(void)

{
  int unaff_EBP;
  
  FUN_00413590((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48a378  FUN_0048a378  (8 байт)
void Unwind_0048a378(void)

{
  int unaff_EBP;
  
  FUN_00413590((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48a390  FUN_0048a390  (8 байт)
void Unwind_0048a390(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48a3b0  FUN_0048a3b0  (8 байт)
void Unwind_0048a3b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 8));
  return;
}

// ===== 0x48a3d0  FUN_0048a3d0  (23 байт)
void Unwind_0048a3d0(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x10) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x48a3e7  FUN_0048a3e7  (8 байт)
void Unwind_0048a3e7(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 8));
  return;
}

// ===== 0x48a400  FUN_0048a400  (8 байт)
void Unwind_0048a400(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48a408  FUN_0048a408  (8 байт)
void Unwind_0048a408(void)

{
  int unaff_EBP;
  
  FUN_00413590((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48a410  FUN_0048a410  (8 байт)
void Unwind_0048a410(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48a418  FUN_0048a418  (8 байт)
void Unwind_0048a418(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48a420  FUN_0048a420  (8 байт)
void Unwind_0048a420(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48a428  FUN_0048a428  (8 байт)
void Unwind_0048a428(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48a430  FUN_0048a430  (8 байт)
void Unwind_0048a430(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48a438  FUN_0048a438  (8 байт)
void Unwind_0048a438(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48a450  FUN_0048a450  (8 байт)
void Unwind_0048a450(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48a458  FUN_0048a458  (8 байт)
void Unwind_0048a458(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48a470  FUN_0048a470  (8 байт)
void Unwind_0048a470(void)

{
  int unaff_EBP;
  
  FUN_00404350(unaff_EBP + -0x50);
  return;
}

// ===== 0x48a490  FUN_0048a490  (8 байт)
void Unwind_0048a490(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48a498  FUN_0048a498  (8 байт)
void Unwind_0048a498(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48a4a0  FUN_0048a4a0  (8 байт)
void Unwind_0048a4a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48a4c0  FUN_0048a4c0  (8 байт)
void Unwind_0048a4c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 4));
  return;
}

// ===== 0x48a4e0  FUN_0048a4e0  (8 байт)
void Unwind_0048a4e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 4));
  return;
}

// ===== 0x48a500  FUN_0048a500  (8 байт)
void Unwind_0048a500(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48a508  FUN_0048a508  (8 байт)
void Unwind_0048a508(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x48a510  FUN_0048a510  (8 байт)
void Unwind_0048a510(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 4));
  return;
}

// ===== 0x48a518  FUN_0048a518  (8 байт)
void Unwind_0048a518(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48a530  FUN_0048a530  (8 байт)
void Unwind_0048a530(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 4));
  return;
}

// ===== 0x48a550  FUN_0048a550  (8 байт)
void Unwind_0048a550(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48a558  FUN_0048a558  (8 байт)
void Unwind_0048a558(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x48a560  FUN_0048a560  (8 байт)
void Unwind_0048a560(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48a568  FUN_0048a568  (8 байт)
void Unwind_0048a568(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48a570  FUN_0048a570  (8 байт)
void Unwind_0048a570(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48a590  FUN_0048a590  (8 байт)
void Unwind_0048a590(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 4));
  return;
}

// ===== 0x48a5b0  FUN_0048a5b0  (8 байт)
void Unwind_0048a5b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x48a5b8  FUN_0048a5b8  (8 байт)
void Unwind_0048a5b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x58));
  return;
}

// ===== 0x48a5c0  FUN_0048a5c0  (8 байт)
void Unwind_0048a5c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x48a5c8  FUN_0048a5c8  (8 байт)
void Unwind_0048a5c8(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48a5d0  FUN_0048a5d0  (8 байт)
void Unwind_0048a5d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x48a5d8  FUN_0048a5d8  (8 байт)
void Unwind_0048a5d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x48a5e0  FUN_0048a5e0  (8 байт)
void Unwind_0048a5e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48a5e8  FUN_0048a5e8  (8 байт)
void Unwind_0048a5e8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48a600  FUN_0048a600  (8 байт)
void Unwind_0048a600(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48a608  FUN_0048a608  (8 байт)
void Unwind_0048a608(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x48a610  FUN_0048a610  (8 байт)
void Unwind_0048a610(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x48a630  FUN_0048a630  (8 байт)
void Unwind_0048a630(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48a638  FUN_0048a638  (8 байт)
void Unwind_0048a638(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48a650  FUN_0048a650  (8 байт)
void Unwind_0048a650(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48a670  FUN_0048a670  (8 байт)
void Unwind_0048a670(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48a690  FUN_0048a690  (8 байт)
void Unwind_0048a690(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48a698  FUN_0048a698  (8 байт)
void Unwind_0048a698(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48a6b0  FUN_0048a6b0  (8 байт)
void Unwind_0048a6b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 4));
  return;
}

// ===== 0x48a6d0  FUN_0048a6d0  (8 байт)
void Unwind_0048a6d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48a6d8  FUN_0048a6d8  (8 байт)
void Unwind_0048a6d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48a6e0  FUN_0048a6e0  (8 байт)
void Unwind_0048a6e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48a6e8  FUN_0048a6e8  (8 байт)
void Unwind_0048a6e8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48a6f0  FUN_0048a6f0  (8 байт)
void Unwind_0048a6f0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48a6f8  FUN_0048a6f8  (8 байт)
void Unwind_0048a6f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48a700  FUN_0048a700  (8 байт)
void Unwind_0048a700(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48a708  FUN_0048a708  (8 байт)
void Unwind_0048a708(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48a710  FUN_0048a710  (8 байт)
void Unwind_0048a710(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48a730  FUN_0048a730  (8 байт)
void Unwind_0048a730(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48a738  FUN_0048a738  (8 байт)
void Unwind_0048a738(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x48a740  FUN_0048a740  (8 байт)
void Unwind_0048a740(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x48a760  FUN_0048a760  (8 байт)
void Unwind_0048a760(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48a768  FUN_0048a768  (8 байт)
void Unwind_0048a768(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48a780  FUN_0048a780  (8 байт)
void Unwind_0048a780(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48a7a0  FUN_0048a7a0  (8 байт)
void Unwind_0048a7a0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48a7c0  FUN_0048a7c0  (8 байт)
void Unwind_0048a7c0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48a7c8  FUN_0048a7c8  (8 байт)
void Unwind_0048a7c8(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x48a7d0  FUN_0048a7d0  (8 байт)
void Unwind_0048a7d0(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x48a7d8  FUN_0048a7d8  (8 байт)
void Unwind_0048a7d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x48a7e0  FUN_0048a7e0  (8 байт)
void Unwind_0048a7e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x48a800  FUN_0048a800  (8 байт)
void Unwind_0048a800(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48a808  FUN_0048a808  (8 байт)
void Unwind_0048a808(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48a820  FUN_0048a820  (8 байт)
void Unwind_0048a820(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48a840  FUN_0048a840  (8 байт)
void Unwind_0048a840(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48a860  FUN_0048a860  (8 байт)
void Unwind_0048a860(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48a868  FUN_0048a868  (8 байт)
void Unwind_0048a868(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x48a870  FUN_0048a870  (8 байт)
void Unwind_0048a870(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x48a890  FUN_0048a890  (8 байт)
void Unwind_0048a890(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48a898  FUN_0048a898  (8 байт)
void Unwind_0048a898(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48a8b0  FUN_0048a8b0  (8 байт)
void Unwind_0048a8b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48a8d0  FUN_0048a8d0  (8 байт)
void Unwind_0048a8d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48a8f0  FUN_0048a8f0  (8 байт)
void Unwind_0048a8f0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48a8f8  FUN_0048a8f8  (8 байт)
void Unwind_0048a8f8(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x48a900  FUN_0048a900  (8 байт)
void Unwind_0048a900(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x48a920  FUN_0048a920  (8 байт)
void Unwind_0048a920(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48a928  FUN_0048a928  (8 байт)
void Unwind_0048a928(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48a940  FUN_0048a940  (8 байт)
void Unwind_0048a940(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48a960  FUN_0048a960  (8 байт)
void Unwind_0048a960(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48a980  FUN_0048a980  (8 байт)
void Unwind_0048a980(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48a988  FUN_0048a988  (8 байт)
void Unwind_0048a988(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x50));
  return;
}

// ===== 0x48a990  FUN_0048a990  (8 байт)
void Unwind_0048a990(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x48a9b0  FUN_0048a9b0  (8 байт)
void Unwind_0048a9b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48a9b8  FUN_0048a9b8  (8 байт)
void Unwind_0048a9b8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48a9d0  FUN_0048a9d0  (8 байт)
void Unwind_0048a9d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48a9f0  FUN_0048a9f0  (8 байт)
void Unwind_0048a9f0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48aa10  FUN_0048aa10  (8 байт)
void Unwind_0048aa10(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48aa18  FUN_0048aa18  (8 байт)
void Unwind_0048aa18(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x48aa20  FUN_0048aa20  (8 байт)
void Unwind_0048aa20(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x48aa40  FUN_0048aa40  (8 байт)
void Unwind_0048aa40(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48aa48  FUN_0048aa48  (8 байт)
void Unwind_0048aa48(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48aa60  FUN_0048aa60  (8 байт)
void Unwind_0048aa60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48aa80  FUN_0048aa80  (8 байт)
void Unwind_0048aa80(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48aaa0  FUN_0048aaa0  (8 байт)
void Unwind_0048aaa0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48aaa8  FUN_0048aaa8  (8 байт)
void Unwind_0048aaa8(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x48aab0  FUN_0048aab0  (8 байт)
void Unwind_0048aab0(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x48aad0  FUN_0048aad0  (8 байт)
void Unwind_0048aad0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48aad8  FUN_0048aad8  (8 байт)
void Unwind_0048aad8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48aaf0  FUN_0048aaf0  (8 байт)
void Unwind_0048aaf0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48ab10  FUN_0048ab10  (8 байт)
void Unwind_0048ab10(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48ab30  FUN_0048ab30  (8 байт)
void Unwind_0048ab30(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48ab38  FUN_0048ab38  (8 байт)
void Unwind_0048ab38(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x48ab40  FUN_0048ab40  (8 байт)
void Unwind_0048ab40(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x48ab60  FUN_0048ab60  (8 байт)
void Unwind_0048ab60(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48ab68  FUN_0048ab68  (8 байт)
void Unwind_0048ab68(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48ab80  FUN_0048ab80  (8 байт)
void Unwind_0048ab80(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48aba0  FUN_0048aba0  (8 байт)
void Unwind_0048aba0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48abc0  FUN_0048abc0  (8 байт)
void Unwind_0048abc0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48abc8  FUN_0048abc8  (8 байт)
void Unwind_0048abc8(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x48abd0  FUN_0048abd0  (8 байт)
void Unwind_0048abd0(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x48abf0  FUN_0048abf0  (8 байт)
void Unwind_0048abf0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48abf8  FUN_0048abf8  (8 байт)
void Unwind_0048abf8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48ac10  FUN_0048ac10  (8 байт)
void Unwind_0048ac10(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48ac30  FUN_0048ac30  (8 байт)
void Unwind_0048ac30(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48ac50  FUN_0048ac50  (8 байт)
void Unwind_0048ac50(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48ac58  FUN_0048ac58  (8 байт)
void Unwind_0048ac58(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48ac60  FUN_0048ac60  (8 байт)
void Unwind_0048ac60(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x48ac68  FUN_0048ac68  (8 байт)
void Unwind_0048ac68(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x48ac80  FUN_0048ac80  (8 байт)
void Unwind_0048ac80(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48ac88  FUN_0048ac88  (8 байт)
void Unwind_0048ac88(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48aca0  FUN_0048aca0  (8 байт)
void Unwind_0048aca0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48aca8  FUN_0048aca8  (8 байт)
void Unwind_0048aca8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48acc0  FUN_0048acc0  (8 байт)
void Unwind_0048acc0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48ace0  FUN_0048ace0  (8 байт)
void Unwind_0048ace0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48ace8  FUN_0048ace8  (8 байт)
void Unwind_0048ace8(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x60));
  return;
}

// ===== 0x48acf0  FUN_0048acf0  (8 байт)
void Unwind_0048acf0(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x48acf8  FUN_0048acf8  (8 байт)
void Unwind_0048acf8(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x54));
  return;
}

// ===== 0x48ad10  FUN_0048ad10  (8 байт)
void Unwind_0048ad10(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48ad18  FUN_0048ad18  (8 байт)
void Unwind_0048ad18(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48ad30  FUN_0048ad30  (8 байт)
void Unwind_0048ad30(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48ad38  FUN_0048ad38  (8 байт)
void Unwind_0048ad38(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48ad50  FUN_0048ad50  (8 байт)
void Unwind_0048ad50(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48ad70  FUN_0048ad70  (8 байт)
void Unwind_0048ad70(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48ad78  FUN_0048ad78  (8 байт)
void Unwind_0048ad78(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x48ad80  FUN_0048ad80  (8 байт)
void Unwind_0048ad80(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x48ada0  FUN_0048ada0  (8 байт)
void Unwind_0048ada0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48ada8  FUN_0048ada8  (8 байт)
void Unwind_0048ada8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48adc0  FUN_0048adc0  (8 байт)
void Unwind_0048adc0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48ade0  FUN_0048ade0  (8 байт)
void Unwind_0048ade0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48ae00  FUN_0048ae00  (8 байт)
void Unwind_0048ae00(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48ae08  FUN_0048ae08  (8 байт)
void Unwind_0048ae08(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x48ae10  FUN_0048ae10  (8 байт)
void Unwind_0048ae10(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x48ae30  FUN_0048ae30  (8 байт)
void Unwind_0048ae30(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48ae38  FUN_0048ae38  (8 байт)
void Unwind_0048ae38(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48ae50  FUN_0048ae50  (8 байт)
void Unwind_0048ae50(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48ae70  FUN_0048ae70  (8 байт)
void Unwind_0048ae70(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48ae90  FUN_0048ae90  (8 байт)
void Unwind_0048ae90(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48ae98  FUN_0048ae98  (8 байт)
void Unwind_0048ae98(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x48aea0  FUN_0048aea0  (8 байт)
void Unwind_0048aea0(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x48aec0  FUN_0048aec0  (8 байт)
void Unwind_0048aec0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48aec8  FUN_0048aec8  (8 байт)
void Unwind_0048aec8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48aee0  FUN_0048aee0  (8 байт)
void Unwind_0048aee0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48af00  FUN_0048af00  (8 байт)
void Unwind_0048af00(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48af20  FUN_0048af20  (8 байт)
void Unwind_0048af20(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48af28  FUN_0048af28  (8 байт)
void Unwind_0048af28(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x48af30  FUN_0048af30  (8 байт)
void Unwind_0048af30(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x48af50  FUN_0048af50  (8 байт)
void Unwind_0048af50(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48af58  FUN_0048af58  (8 байт)
void Unwind_0048af58(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48af70  FUN_0048af70  (8 байт)
void Unwind_0048af70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48af90  FUN_0048af90  (8 байт)
void Unwind_0048af90(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48afb0  FUN_0048afb0  (8 байт)
void Unwind_0048afb0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48afb8  FUN_0048afb8  (8 байт)
void Unwind_0048afb8(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48afc0  FUN_0048afc0  (8 байт)
void Unwind_0048afc0(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x48afe0  FUN_0048afe0  (8 байт)
void Unwind_0048afe0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48afe8  FUN_0048afe8  (8 байт)
void Unwind_0048afe8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48b000  FUN_0048b000  (8 байт)
void Unwind_0048b000(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48b020  FUN_0048b020  (8 байт)
void Unwind_0048b020(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48b040  FUN_0048b040  (8 байт)
void Unwind_0048b040(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48b048  FUN_0048b048  (8 байт)
void Unwind_0048b048(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x48b050  FUN_0048b050  (8 байт)
void Unwind_0048b050(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x48b070  FUN_0048b070  (8 байт)
void Unwind_0048b070(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48b078  FUN_0048b078  (8 байт)
void Unwind_0048b078(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48b090  FUN_0048b090  (8 байт)
void Unwind_0048b090(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48b0b0  FUN_0048b0b0  (8 байт)
void Unwind_0048b0b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48b0d0  FUN_0048b0d0  (8 байт)
void Unwind_0048b0d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48b0d8  FUN_0048b0d8  (8 байт)
void Unwind_0048b0d8(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48b0e0  FUN_0048b0e0  (8 байт)
void Unwind_0048b0e0(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x48b0e8  FUN_0048b0e8  (8 байт)
void Unwind_0048b0e8(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x48b100  FUN_0048b100  (8 байт)
void Unwind_0048b100(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48b108  FUN_0048b108  (8 байт)
void Unwind_0048b108(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48b120  FUN_0048b120  (8 байт)
void Unwind_0048b120(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48b128  FUN_0048b128  (8 байт)
void Unwind_0048b128(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48b140  FUN_0048b140  (8 байт)
void Unwind_0048b140(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48b160  FUN_0048b160  (8 байт)
void Unwind_0048b160(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48b168  FUN_0048b168  (8 байт)
void Unwind_0048b168(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x60));
  return;
}

// ===== 0x48b170  FUN_0048b170  (8 байт)
void Unwind_0048b170(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x48b178  FUN_0048b178  (8 байт)
void Unwind_0048b178(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x54));
  return;
}

// ===== 0x48b190  FUN_0048b190  (8 байт)
void Unwind_0048b190(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48b198  FUN_0048b198  (8 байт)
void Unwind_0048b198(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48b1b0  FUN_0048b1b0  (8 байт)
void Unwind_0048b1b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48b1b8  FUN_0048b1b8  (8 байт)
void Unwind_0048b1b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48b1d0  FUN_0048b1d0  (8 байт)
void Unwind_0048b1d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48b1f0  FUN_0048b1f0  (8 байт)
void Unwind_0048b1f0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48b1f8  FUN_0048b1f8  (8 байт)
void Unwind_0048b1f8(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x48b200  FUN_0048b200  (8 байт)
void Unwind_0048b200(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x48b220  FUN_0048b220  (8 байт)
void Unwind_0048b220(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48b228  FUN_0048b228  (8 байт)
void Unwind_0048b228(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48b240  FUN_0048b240  (8 байт)
void Unwind_0048b240(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48b260  FUN_0048b260  (8 байт)
void Unwind_0048b260(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48b280  FUN_0048b280  (8 байт)
void Unwind_0048b280(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48b288  FUN_0048b288  (8 байт)
void Unwind_0048b288(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x48b290  FUN_0048b290  (8 байт)
void Unwind_0048b290(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x48b2b0  FUN_0048b2b0  (8 байт)
void Unwind_0048b2b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48b2b8  FUN_0048b2b8  (8 байт)
void Unwind_0048b2b8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48b2d0  FUN_0048b2d0  (8 байт)
void Unwind_0048b2d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48b2f0  FUN_0048b2f0  (8 байт)
void Unwind_0048b2f0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48b310  FUN_0048b310  (8 байт)
void Unwind_0048b310(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48b318  FUN_0048b318  (8 байт)
void Unwind_0048b318(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x48b320  FUN_0048b320  (8 байт)
void Unwind_0048b320(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x48b340  FUN_0048b340  (8 байт)
void Unwind_0048b340(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48b348  FUN_0048b348  (8 байт)
void Unwind_0048b348(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48b360  FUN_0048b360  (8 байт)
void Unwind_0048b360(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48b380  FUN_0048b380  (8 байт)
void Unwind_0048b380(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48b3a0  FUN_0048b3a0  (8 байт)
void Unwind_0048b3a0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48b3a8  FUN_0048b3a8  (8 байт)
void Unwind_0048b3a8(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b3b0  FUN_0048b3b0  (8 байт)
void Unwind_0048b3b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b3d0  FUN_0048b3d0  (8 байт)
void Unwind_0048b3d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48b3d8  FUN_0048b3d8  (8 байт)
void Unwind_0048b3d8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48b3e0  FUN_0048b3e0  (8 байт)
void Unwind_0048b3e0(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48b3e8  FUN_0048b3e8  (8 байт)
void Unwind_0048b3e8(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b3f0  FUN_0048b3f0  (8 байт)
void Unwind_0048b3f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b3f8  FUN_0048b3f8  (8 байт)
void Unwind_0048b3f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48b410  FUN_0048b410  (8 байт)
void Unwind_0048b410(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48b430  FUN_0048b430  (8 байт)
void Unwind_0048b430(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48b438  FUN_0048b438  (8 байт)
void Unwind_0048b438(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48b450  FUN_0048b450  (8 байт)
void Unwind_0048b450(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48b458  FUN_0048b458  (8 байт)
void Unwind_0048b458(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48b460  FUN_0048b460  (8 байт)
void Unwind_0048b460(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48b468  FUN_0048b468  (8 байт)
void Unwind_0048b468(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48b470  FUN_0048b470  (8 байт)
void Unwind_0048b470(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48b478  FUN_0048b478  (8 байт)
void Unwind_0048b478(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b480  FUN_0048b480  (8 байт)
void Unwind_0048b480(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48b488  FUN_0048b488  (8 байт)
void Unwind_0048b488(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48b490  FUN_0048b490  (8 байт)
void Unwind_0048b490(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48b4b0  FUN_0048b4b0  (8 байт)
void Unwind_0048b4b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48b4b8  FUN_0048b4b8  (8 байт)
void Unwind_0048b4b8(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b4c0  FUN_0048b4c0  (8 байт)
void Unwind_0048b4c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b4e0  FUN_0048b4e0  (8 байт)
void Unwind_0048b4e0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48b4e8  FUN_0048b4e8  (8 байт)
void Unwind_0048b4e8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48b4f0  FUN_0048b4f0  (8 байт)
void Unwind_0048b4f0(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48b4f8  FUN_0048b4f8  (8 байт)
void Unwind_0048b4f8(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b500  FUN_0048b500  (8 байт)
void Unwind_0048b500(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b508  FUN_0048b508  (8 байт)
void Unwind_0048b508(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48b520  FUN_0048b520  (8 байт)
void Unwind_0048b520(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48b540  FUN_0048b540  (8 байт)
void Unwind_0048b540(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48b548  FUN_0048b548  (8 байт)
void Unwind_0048b548(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b550  FUN_0048b550  (8 байт)
void Unwind_0048b550(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b570  FUN_0048b570  (8 байт)
void Unwind_0048b570(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48b578  FUN_0048b578  (8 байт)
void Unwind_0048b578(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48b580  FUN_0048b580  (8 байт)
void Unwind_0048b580(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48b588  FUN_0048b588  (8 байт)
void Unwind_0048b588(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b590  FUN_0048b590  (8 байт)
void Unwind_0048b590(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b598  FUN_0048b598  (8 байт)
void Unwind_0048b598(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48b5b0  FUN_0048b5b0  (8 байт)
void Unwind_0048b5b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48b5d0  FUN_0048b5d0  (8 байт)
void Unwind_0048b5d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48b5d8  FUN_0048b5d8  (8 байт)
void Unwind_0048b5d8(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b5e0  FUN_0048b5e0  (8 байт)
void Unwind_0048b5e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b600  FUN_0048b600  (8 байт)
void Unwind_0048b600(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x48b608  FUN_0048b608  (8 байт)
void Unwind_0048b608(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48b610  FUN_0048b610  (8 байт)
void Unwind_0048b610(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x54));
  return;
}

// ===== 0x48b618  FUN_0048b618  (8 байт)
void Unwind_0048b618(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x48b630  FUN_0048b630  (8 байт)
void Unwind_0048b630(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48b650  FUN_0048b650  (8 байт)
void Unwind_0048b650(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48b658  FUN_0048b658  (8 байт)
void Unwind_0048b658(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b660  FUN_0048b660  (8 байт)
void Unwind_0048b660(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b680  FUN_0048b680  (8 байт)
void Unwind_0048b680(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48b688  FUN_0048b688  (8 байт)
void Unwind_0048b688(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48b690  FUN_0048b690  (8 байт)
void Unwind_0048b690(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48b698  FUN_0048b698  (8 байт)
void Unwind_0048b698(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b6a0  FUN_0048b6a0  (8 байт)
void Unwind_0048b6a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b6a8  FUN_0048b6a8  (8 байт)
void Unwind_0048b6a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48b6c0  FUN_0048b6c0  (8 байт)
void Unwind_0048b6c0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48b6e0  FUN_0048b6e0  (8 байт)
void Unwind_0048b6e0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48b6e8  FUN_0048b6e8  (8 байт)
void Unwind_0048b6e8(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b6f0  FUN_0048b6f0  (8 байт)
void Unwind_0048b6f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b710  FUN_0048b710  (8 байт)
void Unwind_0048b710(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x48b718  FUN_0048b718  (8 байт)
void Unwind_0048b718(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48b720  FUN_0048b720  (8 байт)
void Unwind_0048b720(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x54));
  return;
}

// ===== 0x48b728  FUN_0048b728  (8 байт)
void Unwind_0048b728(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x48b740  FUN_0048b740  (8 байт)
void Unwind_0048b740(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48b760  FUN_0048b760  (8 байт)
void Unwind_0048b760(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48b768  FUN_0048b768  (8 байт)
void Unwind_0048b768(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b770  FUN_0048b770  (8 байт)
void Unwind_0048b770(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b790  FUN_0048b790  (8 байт)
void Unwind_0048b790(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48b798  FUN_0048b798  (8 байт)
void Unwind_0048b798(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48b7a0  FUN_0048b7a0  (8 байт)
void Unwind_0048b7a0(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48b7a8  FUN_0048b7a8  (8 байт)
void Unwind_0048b7a8(void)

{
  int unaff_EBP;
  
  FUN_00416b20((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b7b0  FUN_0048b7b0  (8 байт)
void Unwind_0048b7b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b7b8  FUN_0048b7b8  (8 байт)
void Unwind_0048b7b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48b7d0  FUN_0048b7d0  (8 байт)
void Unwind_0048b7d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48b7f0  FUN_0048b7f0  (8 байт)
void Unwind_0048b7f0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48b7f8  FUN_0048b7f8  (8 байт)
void Unwind_0048b7f8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48b800  FUN_0048b800  (8 байт)
void Unwind_0048b800(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48b820  FUN_0048b820  (8 байт)
void Unwind_0048b820(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48b840  FUN_0048b840  (11 байт)
void Unwind_0048b840(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x48b860  FUN_0048b860  (11 байт)
void Unwind_0048b860(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x48b86b  FUN_0048b86b  (11 байт)
void Unwind_0048b86b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 8));
  return;
}

// ===== 0x48b876  FUN_0048b876  (11 байт)
void Unwind_0048b876(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x48b881  FUN_0048b881  (11 байт)
void Unwind_0048b881(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x10));
  return;
}

// ===== 0x48b8a0  FUN_0048b8a0  (8 байт)
void Unwind_0048b8a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80(*(int **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48b8a8  FUN_0048b8a8  (11 байт)
void Unwind_0048b8a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x48b8b3  FUN_0048b8b3  (11 байт)
void Unwind_0048b8b3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 8));
  return;
}

// ===== 0x48b8d0  FUN_0048b8d0  (11 байт)
void Unwind_0048b8d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x48b8db  FUN_0048b8db  (11 байт)
void Unwind_0048b8db(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 8));
  return;
}

// ===== 0x48b8e6  FUN_0048b8e6  (11 байт)
void Unwind_0048b8e6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x48b900  FUN_0048b900  (11 байт)
void Unwind_0048b900(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x218));
  return;
}

// ===== 0x48b920  FUN_0048b920  (8 байт)
void Unwind_0048b920(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48b928  FUN_0048b928  (8 байт)
void Unwind_0048b928(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48b940  FUN_0048b940  (8 байт)
void Unwind_0048b940(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48b948  FUN_0048b948  (8 байт)
void Unwind_0048b948(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48b960  FUN_0048b960  (8 байт)
void Unwind_0048b960(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x48b968  FUN_0048b968  (8 байт)
void Unwind_0048b968(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48b970  FUN_0048b970  (8 байт)
void Unwind_0048b970(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48b978  FUN_0048b978  (8 байт)
void Unwind_0048b978(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b980  FUN_0048b980  (8 байт)
void Unwind_0048b980(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48b988  FUN_0048b988  (8 байт)
void Unwind_0048b988(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b9a0  FUN_0048b9a0  (8 байт)
void Unwind_0048b9a0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x48b9a8  FUN_0048b9a8  (8 байт)
void Unwind_0048b9a8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48b9b0  FUN_0048b9b0  (8 байт)
void Unwind_0048b9b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b9b8  FUN_0048b9b8  (8 байт)
void Unwind_0048b9b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48b9c0  FUN_0048b9c0  (8 байт)
void Unwind_0048b9c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x48b9c8  FUN_0048b9c8  (8 байт)
void Unwind_0048b9c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x48b9d0  FUN_0048b9d0  (8 байт)
void Unwind_0048b9d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48b9d8  FUN_0048b9d8  (8 байт)
void Unwind_0048b9d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48b9e0  FUN_0048b9e0  (8 байт)
void Unwind_0048b9e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 8));
  return;
}

// ===== 0x48b9e8  FUN_0048b9e8  (23 байт)
void Unwind_0048b9e8(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x48ba10  FUN_0048ba10  (8 байт)
void Unwind_0048ba10(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48ba18  FUN_0048ba18  (23 байт)
void Unwind_0048ba18(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x48ba2f  FUN_0048ba2f  (8 байт)
void Unwind_0048ba2f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48ba37  FUN_0048ba37  (8 байт)
void Unwind_0048ba37(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48ba3f  FUN_0048ba3f  (8 байт)
void Unwind_0048ba3f(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48ba47  FUN_0048ba47  (8 байт)
void Unwind_0048ba47(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48ba4f  FUN_0048ba4f  (8 байт)
void Unwind_0048ba4f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48ba70  FUN_0048ba70  (8 байт)
void Unwind_0048ba70(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48ba78  FUN_0048ba78  (23 байт)
void Unwind_0048ba78(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x48ba8f  FUN_0048ba8f  (8 байт)
void Unwind_0048ba8f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48bab0  FUN_0048bab0  (8 байт)
void Unwind_0048bab0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48bad0  FUN_0048bad0  (8 байт)
void Unwind_0048bad0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48bad8  FUN_0048bad8  (8 байт)
void Unwind_0048bad8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48bae0  FUN_0048bae0  (8 байт)
void Unwind_0048bae0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48bae8  FUN_0048bae8  (8 байт)
void Unwind_0048bae8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48baf0  FUN_0048baf0  (8 байт)
void Unwind_0048baf0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48bb10  FUN_0048bb10  (17 байт)
void Unwind_0048bb10(void)

{
  FUN_00416610();
  return;
}

// ===== 0x48bb30  FUN_0048bb30  (11 байт)
void Unwind_0048bb30(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48bb50  FUN_0048bb50  (11 байт)
void Unwind_0048bb50(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48bb70  FUN_0048bb70  (8 байт)
void Unwind_0048bb70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80(*(int **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48bb90  FUN_0048bb90  (8 байт)
void Unwind_0048bb90(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48bb98  FUN_0048bb98  (8 байт)
void Unwind_0048bb98(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48bba0  FUN_0048bba0  (8 байт)
void Unwind_0048bba0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48bba8  FUN_0048bba8  (8 байт)
void Unwind_0048bba8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48bbb0  FUN_0048bbb0  (8 байт)
void Unwind_0048bbb0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48bbb8  FUN_0048bbb8  (8 байт)
void Unwind_0048bbb8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48bbc0  FUN_0048bbc0  (8 байт)
void Unwind_0048bbc0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48bbc8  FUN_0048bbc8  (8 байт)
void Unwind_0048bbc8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48bbd0  FUN_0048bbd0  (8 байт)
void Unwind_0048bbd0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48bbd8  FUN_0048bbd8  (8 байт)
void Unwind_0048bbd8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48bbe0  FUN_0048bbe0  (8 байт)
void Unwind_0048bbe0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48bc00  FUN_0048bc00  (8 байт)
void Unwind_0048bc00(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48bc08  FUN_0048bc08  (8 байт)
void Unwind_0048bc08(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48bc10  FUN_0048bc10  (8 байт)
void Unwind_0048bc10(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48bc18  FUN_0048bc18  (8 байт)
void Unwind_0048bc18(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48bc20  FUN_0048bc20  (8 байт)
void Unwind_0048bc20(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48bc28  FUN_0048bc28  (8 байт)
void Unwind_0048bc28(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48bc30  FUN_0048bc30  (8 байт)
void Unwind_0048bc30(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48bc50  FUN_0048bc50  (8 байт)
void Unwind_0048bc50(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48bc58  FUN_0048bc58  (8 байт)
void Unwind_0048bc58(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48bc60  FUN_0048bc60  (8 байт)
void Unwind_0048bc60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48bc68  FUN_0048bc68  (8 байт)
void Unwind_0048bc68(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48bc70  FUN_0048bc70  (8 байт)
void Unwind_0048bc70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48bc78  FUN_0048bc78  (8 байт)
void Unwind_0048bc78(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48bc90  FUN_0048bc90  (8 байт)
void Unwind_0048bc90(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48bc98  FUN_0048bc98  (8 байт)
void Unwind_0048bc98(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48bca0  FUN_0048bca0  (8 байт)
void Unwind_0048bca0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48bca8  FUN_0048bca8  (8 байт)
void Unwind_0048bca8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48bcb0  FUN_0048bcb0  (8 байт)
void Unwind_0048bcb0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48bcb8  FUN_0048bcb8  (8 байт)
void Unwind_0048bcb8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48bcc0  FUN_0048bcc0  (8 байт)
void Unwind_0048bcc0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48bcc8  FUN_0048bcc8  (8 байт)
void Unwind_0048bcc8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48bcd0  FUN_0048bcd0  (8 байт)
void Unwind_0048bcd0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48bcd8  FUN_0048bcd8  (8 байт)
void Unwind_0048bcd8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48bce0  FUN_0048bce0  (8 байт)
void Unwind_0048bce0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48bce8  FUN_0048bce8  (8 байт)
void Unwind_0048bce8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48bd00  FUN_0048bd00  (8 байт)
void Unwind_0048bd00(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48bd08  FUN_0048bd08  (8 байт)
void Unwind_0048bd08(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48bd10  FUN_0048bd10  (8 байт)
void Unwind_0048bd10(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48bd18  FUN_0048bd18  (8 байт)
void Unwind_0048bd18(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48bd30  FUN_0048bd30  (8 байт)
void Unwind_0048bd30(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48bd38  FUN_0048bd38  (8 байт)
void Unwind_0048bd38(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48bd40  FUN_0048bd40  (8 байт)
void Unwind_0048bd40(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48bd48  FUN_0048bd48  (8 байт)
void Unwind_0048bd48(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 8));
  return;
}

// ===== 0x48bd60  FUN_0048bd60  (8 байт)
void Unwind_0048bd60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 8));
  return;
}

// ===== 0x48bd68  FUN_0048bd68  (8 байт)
void Unwind_0048bd68(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48bd70  FUN_0048bd70  (8 байт)
void Unwind_0048bd70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48bd90  FUN_0048bd90  (8 байт)
void Unwind_0048bd90(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48bd98  FUN_0048bd98  (8 байт)
void Unwind_0048bd98(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48bdb0  FUN_0048bdb0  (8 байт)
void Unwind_0048bdb0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 4));
  return;
}

// ===== 0x48bdb8  FUN_0048bdb8  (8 байт)
void Unwind_0048bdb8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48bdd0  FUN_0048bdd0  (8 байт)
void Unwind_0048bdd0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48bdd8  FUN_0048bdd8  (8 байт)
void Unwind_0048bdd8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48bde0  FUN_0048bde0  (8 байт)
void Unwind_0048bde0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48be00  FUN_0048be00  (8 байт)
void Unwind_0048be00(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48be08  FUN_0048be08  (8 байт)
void Unwind_0048be08(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48be10  FUN_0048be10  (8 байт)
void Unwind_0048be10(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48be18  FUN_0048be18  (8 байт)
void Unwind_0048be18(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48be20  FUN_0048be20  (8 байт)
void Unwind_0048be20(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48be28  FUN_0048be28  (8 байт)
void Unwind_0048be28(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48be40  FUN_0048be40  (8 байт)
void Unwind_0048be40(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48be48  FUN_0048be48  (8 байт)
void Unwind_0048be48(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48be50  FUN_0048be50  (8 байт)
void Unwind_0048be50(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48be58  FUN_0048be58  (8 байт)
void Unwind_0048be58(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48be70  FUN_0048be70  (8 байт)
void Unwind_0048be70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48be78  FUN_0048be78  (8 байт)
void Unwind_0048be78(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48be90  FUN_0048be90  (8 байт)
void Unwind_0048be90(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48be98  FUN_0048be98  (8 байт)
void Unwind_0048be98(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48bea0  FUN_0048bea0  (8 байт)
void Unwind_0048bea0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48bea8  FUN_0048bea8  (8 байт)
void Unwind_0048bea8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48bec0  FUN_0048bec0  (8 байт)
void Unwind_0048bec0(void)

{
  int unaff_EBP;
  
  FUN_00404350(unaff_EBP + -0x50);
  return;
}

// ===== 0x48bee0  FUN_0048bee0  (11 байт)
void Unwind_0048bee0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 4));
  return;
}

// ===== 0x48beeb  FUN_0048beeb  (11 байт)
void Unwind_0048beeb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 8));
  return;
}

// ===== 0x48bef6  FUN_0048bef6  (11 байт)
void Unwind_0048bef6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0xc));
  return;
}

// ===== 0x48bf01  FUN_0048bf01  (11 байт)
void Unwind_0048bf01(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x10));
  return;
}

// ===== 0x48bf0c  FUN_0048bf0c  (11 байт)
void Unwind_0048bf0c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x14));
  return;
}

// ===== 0x48bf17  FUN_0048bf17  (11 байт)
void Unwind_0048bf17(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x18));
  return;
}

// ===== 0x48bf22  FUN_0048bf22  (11 байт)
void Unwind_0048bf22(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x1c));
  return;
}

// ===== 0x48bf2d  FUN_0048bf2d  (11 байт)
void Unwind_0048bf2d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x20));
  return;
}

// ===== 0x48bf38  FUN_0048bf38  (11 байт)
void Unwind_0048bf38(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x24));
  return;
}

// ===== 0x48bf43  FUN_0048bf43  (11 байт)
void Unwind_0048bf43(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x28));
  return;
}

// ===== 0x48bf4e  FUN_0048bf4e  (11 байт)
void Unwind_0048bf4e(void)

{
  int unaff_EBP;
  
  FUN_004461f0((void *)(*(int *)(unaff_EBP + -0x14) + 0x2c));
  return;
}

// ===== 0x48bf59  FUN_0048bf59  (11 байт)
void Unwind_0048bf59(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x38));
  return;
}

// ===== 0x48bf64  FUN_0048bf64  (11 байт)
void Unwind_0048bf64(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x3c));
  return;
}

// ===== 0x48bf6f  FUN_0048bf6f  (11 байт)
void Unwind_0048bf6f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x40));
  return;
}

// ===== 0x48bf7a  FUN_0048bf7a  (11 байт)
void Unwind_0048bf7a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x48));
  return;
}

// ===== 0x48bf85  FUN_0048bf85  (11 байт)
void Unwind_0048bf85(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x50));
  return;
}

// ===== 0x48bf90  FUN_0048bf90  (11 байт)
void Unwind_0048bf90(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x68));
  return;
}

// ===== 0x48bfb0  FUN_0048bfb0  (11 байт)
void Unwind_0048bfb0(void)

{
  int unaff_EBP;
  
  FUN_004426a0(*(int *)(unaff_EBP + -0x10) + 4);
  return;
}

// ===== 0x48bfbb  FUN_0048bfbb  (11 байт)
void Unwind_0048bfbb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x14));
  return;
}

// ===== 0x48bfd0  FUN_0048bfd0  (8 байт)
void Unwind_0048bfd0(void)

{
  int unaff_EBP;
  
  FUN_004461f0((void *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48bff0  FUN_0048bff0  (11 байт)
void Unwind_0048bff0(void)

{
  int unaff_EBP;
  
  FUN_004399c0((void *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x48bffb  FUN_0048bffb  (11 байт)
void Unwind_0048bffb(void)

{
  int unaff_EBP;
  
  FUN_004461f0((void *)(*(int *)(unaff_EBP + -0x10) + 0x10));
  return;
}

// ===== 0x48c010  FUN_0048c010  (11 байт)
void Unwind_0048c010(void)

{
  int unaff_EBP;
  
  FUN_004399c0((void *)(*(int *)(unaff_EBP + -0x14) + 4));
  return;
}

// ===== 0x48c01b  FUN_0048c01b  (11 байт)
void Unwind_0048c01b(void)

{
  int unaff_EBP;
  
  FUN_004461f0((void *)(*(int *)(unaff_EBP + -0x14) + 0x10));
  return;
}

// ===== 0x48c030  FUN_0048c030  (8 байт)
void Unwind_0048c030(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48c038  FUN_0048c038  (8 байт)
void Unwind_0048c038(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48c040  FUN_0048c040  (8 байт)
void Unwind_0048c040(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48c048  FUN_0048c048  (8 байт)
void Unwind_0048c048(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48c050  FUN_0048c050  (8 байт)
void Unwind_0048c050(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48c058  FUN_0048c058  (8 байт)
void Unwind_0048c058(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48c060  FUN_0048c060  (8 байт)
void Unwind_0048c060(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48c068  FUN_0048c068  (8 байт)
void Unwind_0048c068(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c070  FUN_0048c070  (8 байт)
void Unwind_0048c070(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48c078  FUN_0048c078  (8 байт)
void Unwind_0048c078(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c080  FUN_0048c080  (8 байт)
void Unwind_0048c080(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48c088  FUN_0048c088  (8 байт)
void Unwind_0048c088(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48c090  FUN_0048c090  (8 байт)
void Unwind_0048c090(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48c098  FUN_0048c098  (8 байт)
void Unwind_0048c098(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c0a0  FUN_0048c0a0  (8 байт)
void Unwind_0048c0a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c0a8  FUN_0048c0a8  (8 байт)
void Unwind_0048c0a8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c0b0  FUN_0048c0b0  (8 байт)
void Unwind_0048c0b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c0b8  FUN_0048c0b8  (8 байт)
void Unwind_0048c0b8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c0c0  FUN_0048c0c0  (8 байт)
void Unwind_0048c0c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c0c8  FUN_0048c0c8  (8 байт)
void Unwind_0048c0c8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c0d0  FUN_0048c0d0  (8 байт)
void Unwind_0048c0d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c0d8  FUN_0048c0d8  (8 байт)
void Unwind_0048c0d8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c0e0  FUN_0048c0e0  (8 байт)
void Unwind_0048c0e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c0e8  FUN_0048c0e8  (8 байт)
void Unwind_0048c0e8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c0f0  FUN_0048c0f0  (8 байт)
void Unwind_0048c0f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c0f8  FUN_0048c0f8  (8 байт)
void Unwind_0048c0f8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c100  FUN_0048c100  (8 байт)
void Unwind_0048c100(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c108  FUN_0048c108  (8 байт)
void Unwind_0048c108(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c110  FUN_0048c110  (8 байт)
void Unwind_0048c110(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c118  FUN_0048c118  (8 байт)
void Unwind_0048c118(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c120  FUN_0048c120  (8 байт)
void Unwind_0048c120(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c128  FUN_0048c128  (8 байт)
void Unwind_0048c128(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c130  FUN_0048c130  (8 байт)
void Unwind_0048c130(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c138  FUN_0048c138  (8 байт)
void Unwind_0048c138(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c140  FUN_0048c140  (8 байт)
void Unwind_0048c140(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c148  FUN_0048c148  (8 байт)
void Unwind_0048c148(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c150  FUN_0048c150  (8 байт)
void Unwind_0048c150(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c158  FUN_0048c158  (8 байт)
void Unwind_0048c158(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c160  FUN_0048c160  (8 байт)
void Unwind_0048c160(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c168  FUN_0048c168  (8 байт)
void Unwind_0048c168(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c170  FUN_0048c170  (8 байт)
void Unwind_0048c170(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c178  FUN_0048c178  (8 байт)
void Unwind_0048c178(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c180  FUN_0048c180  (8 байт)
void Unwind_0048c180(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c188  FUN_0048c188  (8 байт)
void Unwind_0048c188(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c190  FUN_0048c190  (8 байт)
void Unwind_0048c190(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c198  FUN_0048c198  (8 байт)
void Unwind_0048c198(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c1a0  FUN_0048c1a0  (8 байт)
void Unwind_0048c1a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c1a8  FUN_0048c1a8  (8 байт)
void Unwind_0048c1a8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48c1b0  FUN_0048c1b0  (8 байт)
void Unwind_0048c1b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48c1b8  FUN_0048c1b8  (8 байт)
void Unwind_0048c1b8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48c1c0  FUN_0048c1c0  (8 байт)
void Unwind_0048c1c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48c1c8  FUN_0048c1c8  (8 байт)
void Unwind_0048c1c8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48c1d0  FUN_0048c1d0  (8 байт)
void Unwind_0048c1d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48c1d8  FUN_0048c1d8  (8 байт)
void Unwind_0048c1d8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48c1e0  FUN_0048c1e0  (8 байт)
void Unwind_0048c1e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48c1e8  FUN_0048c1e8  (8 байт)
void Unwind_0048c1e8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48c1f0  FUN_0048c1f0  (8 байт)
void Unwind_0048c1f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48c1f8  FUN_0048c1f8  (8 байт)
void Unwind_0048c1f8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48c200  FUN_0048c200  (8 байт)
void Unwind_0048c200(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48c208  FUN_0048c208  (8 байт)
void Unwind_0048c208(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48c210  FUN_0048c210  (8 байт)
void Unwind_0048c210(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48c218  FUN_0048c218  (8 байт)
void Unwind_0048c218(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48c220  FUN_0048c220  (8 байт)
void Unwind_0048c220(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48c240  FUN_0048c240  (8 байт)
void Unwind_0048c240(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48c248  FUN_0048c248  (8 байт)
void Unwind_0048c248(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48c250  FUN_0048c250  (8 байт)
void Unwind_0048c250(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x48c258  FUN_0048c258  (8 байт)
void Unwind_0048c258(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48c260  FUN_0048c260  (8 байт)
void Unwind_0048c260(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48c268  FUN_0048c268  (8 байт)
void Unwind_0048c268(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48c270  FUN_0048c270  (8 байт)
void Unwind_0048c270(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48c278  FUN_0048c278  (8 байт)
void Unwind_0048c278(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48c280  FUN_0048c280  (8 байт)
void Unwind_0048c280(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48c288  FUN_0048c288  (8 байт)
void Unwind_0048c288(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48c290  FUN_0048c290  (8 байт)
void Unwind_0048c290(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c298  FUN_0048c298  (8 байт)
void Unwind_0048c298(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48c2a0  FUN_0048c2a0  (8 байт)
void Unwind_0048c2a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c2c0  FUN_0048c2c0  (8 байт)
void Unwind_0048c2c0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48c2c8  FUN_0048c2c8  (8 байт)
void Unwind_0048c2c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c2d0  FUN_0048c2d0  (8 байт)
void Unwind_0048c2d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c2d8  FUN_0048c2d8  (8 байт)
void Unwind_0048c2d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48c2e0  FUN_0048c2e0  (23 байт)
void Unwind_0048c2e0(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x48c2f7  FUN_0048c2f7  (8 байт)
void Unwind_0048c2f7(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48c2ff  FUN_0048c2ff  (8 байт)
void Unwind_0048c2ff(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c307  FUN_0048c307  (8 байт)
void Unwind_0048c307(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48c30f  FUN_0048c30f  (8 байт)
void Unwind_0048c30f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48c317  FUN_0048c317  (8 байт)
void Unwind_0048c317(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48c31f  FUN_0048c31f  (8 байт)
void Unwind_0048c31f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48c327  FUN_0048c327  (8 байт)
void Unwind_0048c327(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48c32f  FUN_0048c32f  (8 байт)
void Unwind_0048c32f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48c337  FUN_0048c337  (8 байт)
void Unwind_0048c337(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48c33f  FUN_0048c33f  (8 байт)
void Unwind_0048c33f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48c347  FUN_0048c347  (8 байт)
void Unwind_0048c347(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48c34f  FUN_0048c34f  (8 байт)
void Unwind_0048c34f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48c370  FUN_0048c370  (11 байт)
void Unwind_0048c370(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -8));
  return;
}

// ===== 0x48c390  FUN_0048c390  (8 байт)
void Unwind_0048c390(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48c398  FUN_0048c398  (8 байт)
void Unwind_0048c398(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48c3a0  FUN_0048c3a0  (8 байт)
void Unwind_0048c3a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c3a8  FUN_0048c3a8  (8 байт)
void Unwind_0048c3a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c3c0  FUN_0048c3c0  (11 байт)
void Unwind_0048c3c0(void)

{
  int unaff_EBP;
  
  FUN_0043b690((void *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x48c3cb  FUN_0048c3cb  (11 байт)
void Unwind_0048c3cb(void)

{
  int unaff_EBP;
  
  FUN_0043b6c0((void *)(*(int *)(unaff_EBP + -0x10) + 0x10));
  return;
}

// ===== 0x48c3d6  FUN_0048c3d6  (11 байт)
void Unwind_0048c3d6(void)

{
  int unaff_EBP;
  
  FUN_0043b4a0((void *)(*(int *)(unaff_EBP + -0x10) + 0x1c));
  return;
}

// ===== 0x48c3f0  FUN_0048c3f0  (11 байт)
void Unwind_0048c3f0(void)

{
  int unaff_EBP;
  
  FUN_0043b690((void *)(*(int *)(unaff_EBP + -0x14) + 4));
  return;
}

// ===== 0x48c3fb  FUN_0048c3fb  (11 байт)
void Unwind_0048c3fb(void)

{
  int unaff_EBP;
  
  FUN_0043b6c0((void *)(*(int *)(unaff_EBP + -0x14) + 0x10));
  return;
}

// ===== 0x48c406  FUN_0048c406  (11 байт)
void Unwind_0048c406(void)

{
  int unaff_EBP;
  
  FUN_0043b4a0((void *)(*(int *)(unaff_EBP + -0x14) + 0x1c));
  return;
}

// ===== 0x48c420  FUN_0048c420  (8 байт)
void Unwind_0048c420(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48c428  FUN_0048c428  (8 байт)
void Unwind_0048c428(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48c430  FUN_0048c430  (8 байт)
void Unwind_0048c430(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48c438  FUN_0048c438  (8 байт)
void Unwind_0048c438(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48c440  FUN_0048c440  (8 байт)
void Unwind_0048c440(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48c460  FUN_0048c460  (8 байт)
void Unwind_0048c460(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x48c468  FUN_0048c468  (8 байт)
void Unwind_0048c468(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x48c470  FUN_0048c470  (8 байт)
void Unwind_0048c470(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48c478  FUN_0048c478  (8 байт)
void Unwind_0048c478(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48c480  FUN_0048c480  (8 байт)
void Unwind_0048c480(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48c488  FUN_0048c488  (11 байт)
void Unwind_0048c488(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 4));
  return;
}

// ===== 0x48c493  FUN_0048c493  (11 байт)
void Unwind_0048c493(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 8));
  return;
}

// ===== 0x48c49e  FUN_0048c49e  (11 байт)
void Unwind_0048c49e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0xc));
  return;
}

// ===== 0x48c4a9  FUN_0048c4a9  (11 байт)
void Unwind_0048c4a9(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x10));
  return;
}

// ===== 0x48c4b4  FUN_0048c4b4  (11 байт)
void Unwind_0048c4b4(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x14));
  return;
}

// ===== 0x48c4bf  FUN_0048c4bf  (11 байт)
void Unwind_0048c4bf(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x18));
  return;
}

// ===== 0x48c4ca  FUN_0048c4ca  (11 байт)
void Unwind_0048c4ca(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x1c));
  return;
}

// ===== 0x48c4d5  FUN_0048c4d5  (11 байт)
void Unwind_0048c4d5(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x20));
  return;
}

// ===== 0x48c4e0  FUN_0048c4e0  (11 байт)
void Unwind_0048c4e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x24));
  return;
}

// ===== 0x48c4eb  FUN_0048c4eb  (11 байт)
void Unwind_0048c4eb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x28));
  return;
}

// ===== 0x48c4f6  FUN_0048c4f6  (11 байт)
void Unwind_0048c4f6(void)

{
  int unaff_EBP;
  
  FUN_004461f0((void *)(*(int *)(unaff_EBP + -0x14) + 0x2c));
  return;
}

// ===== 0x48c501  FUN_0048c501  (11 байт)
void Unwind_0048c501(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x38));
  return;
}

// ===== 0x48c50c  FUN_0048c50c  (11 байт)
void Unwind_0048c50c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x3c));
  return;
}

// ===== 0x48c517  FUN_0048c517  (11 байт)
void Unwind_0048c517(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x40));
  return;
}

// ===== 0x48c522  FUN_0048c522  (11 байт)
void Unwind_0048c522(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x48));
  return;
}

// ===== 0x48c52d  FUN_0048c52d  (11 байт)
void Unwind_0048c52d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x50));
  return;
}

// ===== 0x48c538  FUN_0048c538  (11 байт)
void Unwind_0048c538(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x68));
  return;
}

// ===== 0x48c543  FUN_0048c543  (14 байт)
void Unwind_0048c543(void)

{
  int unaff_EBP;
  
  FUN_004196e0((undefined4 *)(*(int *)(unaff_EBP + -0x14) + 0x8c));
  return;
}

// ===== 0x48c560  FUN_0048c560  (8 байт)
void Unwind_0048c560(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x48c568  FUN_0048c568  (8 байт)
void Unwind_0048c568(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x48c570  FUN_0048c570  (8 байт)
void Unwind_0048c570(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48c578  FUN_0048c578  (8 байт)
void Unwind_0048c578(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48c580  FUN_0048c580  (8 байт)
void Unwind_0048c580(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48c588  FUN_0048c588  (11 байт)
void Unwind_0048c588(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 4));
  return;
}

// ===== 0x48c593  FUN_0048c593  (11 байт)
void Unwind_0048c593(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 8));
  return;
}

// ===== 0x48c59e  FUN_0048c59e  (11 байт)
void Unwind_0048c59e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0xc));
  return;
}

// ===== 0x48c5a9  FUN_0048c5a9  (11 байт)
void Unwind_0048c5a9(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x10));
  return;
}

// ===== 0x48c5b4  FUN_0048c5b4  (11 байт)
void Unwind_0048c5b4(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x14));
  return;
}

// ===== 0x48c5bf  FUN_0048c5bf  (11 байт)
void Unwind_0048c5bf(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x18));
  return;
}

// ===== 0x48c5ca  FUN_0048c5ca  (11 байт)
void Unwind_0048c5ca(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x1c));
  return;
}

// ===== 0x48c5d5  FUN_0048c5d5  (11 байт)
void Unwind_0048c5d5(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x20));
  return;
}

// ===== 0x48c5e0  FUN_0048c5e0  (11 байт)
void Unwind_0048c5e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x24));
  return;
}

// ===== 0x48c5eb  FUN_0048c5eb  (11 байт)
void Unwind_0048c5eb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x28));
  return;
}

// ===== 0x48c5f6  FUN_0048c5f6  (11 байт)
void Unwind_0048c5f6(void)

{
  int unaff_EBP;
  
  FUN_004461f0((void *)(*(int *)(unaff_EBP + -0x14) + 0x2c));
  return;
}

// ===== 0x48c601  FUN_0048c601  (11 байт)
void Unwind_0048c601(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x38));
  return;
}

// ===== 0x48c60c  FUN_0048c60c  (11 байт)
void Unwind_0048c60c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x3c));
  return;
}

// ===== 0x48c617  FUN_0048c617  (11 байт)
void Unwind_0048c617(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x40));
  return;
}

// ===== 0x48c622  FUN_0048c622  (11 байт)
void Unwind_0048c622(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x48));
  return;
}

// ===== 0x48c62d  FUN_0048c62d  (11 байт)
void Unwind_0048c62d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x50));
  return;
}

// ===== 0x48c638  FUN_0048c638  (11 байт)
void Unwind_0048c638(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x68));
  return;
}

// ===== 0x48c643  FUN_0048c643  (14 байт)
void Unwind_0048c643(void)

{
  int unaff_EBP;
  
  FUN_004196e0((undefined4 *)(*(int *)(unaff_EBP + -0x14) + 0x8c));
  return;
}

// ===== 0x48c651  FUN_0048c651  (8 байт)
void Unwind_0048c651(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48c670  FUN_0048c670  (8 байт)
void Unwind_0048c670(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x18));
  return;
}

// ===== 0x48c678  FUN_0048c678  (8 байт)
void Unwind_0048c678(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x48c680  FUN_0048c680  (8 байт)
void Unwind_0048c680(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x48c688  FUN_0048c688  (8 байт)
void Unwind_0048c688(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48c690  FUN_0048c690  (8 байт)
void Unwind_0048c690(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48c698  FUN_0048c698  (8 байт)
void Unwind_0048c698(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48c6a0  FUN_0048c6a0  (23 байт)
void Unwind_0048c6a0(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x48c6d0  FUN_0048c6d0  (8 байт)
void Unwind_0048c6d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48c6d8  FUN_0048c6d8  (8 байт)
void Unwind_0048c6d8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48c6e0  FUN_0048c6e0  (8 байт)
void Unwind_0048c6e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c6e8  FUN_0048c6e8  (8 байт)
void Unwind_0048c6e8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48c700  FUN_0048c700  (8 байт)
void Unwind_0048c700(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48c708  FUN_0048c708  (11 байт)
void Unwind_0048c708(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x48c713  FUN_0048c713  (11 байт)
void Unwind_0048c713(void)

{
  int unaff_EBP;
  
  FUN_00445670((void *)(*(int *)(unaff_EBP + -0x10) + 8));
  return;
}

// ===== 0x48c730  FUN_0048c730  (8 байт)
void Unwind_0048c730(void)

{
  int unaff_EBP;
  
  FUN_00404350(unaff_EBP + -0x50);
  return;
}

// ===== 0x48c750  FUN_0048c750  (8 байт)
void Unwind_0048c750(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48c758  FUN_0048c758  (11 байт)
void Unwind_0048c758(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x48c770  FUN_0048c770  (8 байт)
void Unwind_0048c770(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48c790  FUN_0048c790  (8 байт)
void Unwind_0048c790(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48c798  FUN_0048c798  (11 байт)
void Unwind_0048c798(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x48c7a3  FUN_0048c7a3  (11 байт)
void Unwind_0048c7a3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 8));
  return;
}

// ===== 0x48c7ae  FUN_0048c7ae  (11 байт)
void Unwind_0048c7ae(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x48c7b9  FUN_0048c7b9  (11 байт)
void Unwind_0048c7b9(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x14));
  return;
}

// ===== 0x48c7d0  FUN_0048c7d0  (8 байт)
void Unwind_0048c7d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48c7d8  FUN_0048c7d8  (8 байт)
void Unwind_0048c7d8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48c7e0  FUN_0048c7e0  (8 байт)
void Unwind_0048c7e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c7e8  FUN_0048c7e8  (8 байт)
void Unwind_0048c7e8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c800  FUN_0048c800  (8 байт)
void Unwind_0048c800(void)

{
  int unaff_EBP;
  
  FUN_0044bb80(*(int **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48c808  FUN_0048c808  (11 байт)
void Unwind_0048c808(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x48c813  FUN_0048c813  (11 байт)
void Unwind_0048c813(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 8));
  return;
}

// ===== 0x48c81e  FUN_0048c81e  (11 байт)
void Unwind_0048c81e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x48c829  FUN_0048c829  (11 байт)
void Unwind_0048c829(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x10));
  return;
}

// ===== 0x48c834  FUN_0048c834  (11 байт)
void Unwind_0048c834(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x14));
  return;
}

// ===== 0x48c83f  FUN_0048c83f  (11 байт)
void Unwind_0048c83f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x18));
  return;
}

// ===== 0x48c860  FUN_0048c860  (8 байт)
void Unwind_0048c860(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48c868  FUN_0048c868  (8 байт)
void Unwind_0048c868(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c870  FUN_0048c870  (8 байт)
void Unwind_0048c870(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48c878  FUN_0048c878  (8 байт)
void Unwind_0048c878(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c880  FUN_0048c880  (8 байт)
void Unwind_0048c880(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48c888  FUN_0048c888  (8 байт)
void Unwind_0048c888(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48c890  FUN_0048c890  (8 байт)
void Unwind_0048c890(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c898  FUN_0048c898  (8 байт)
void Unwind_0048c898(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48c8b0  FUN_0048c8b0  (8 байт)
void Unwind_0048c8b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48c8b8  FUN_0048c8b8  (8 байт)
void Unwind_0048c8b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48c8c0  FUN_0048c8c0  (8 байт)
void Unwind_0048c8c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48c8c8  FUN_0048c8c8  (8 байт)
void Unwind_0048c8c8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48c8d0  FUN_0048c8d0  (8 байт)
void Unwind_0048c8d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c8d8  FUN_0048c8d8  (8 байт)
void Unwind_0048c8d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c8f0  FUN_0048c8f0  (8 байт)
void Unwind_0048c8f0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48c8f8  FUN_0048c8f8  (8 байт)
void Unwind_0048c8f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x48c900  FUN_0048c900  (8 байт)
void Unwind_0048c900(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x48c908  FUN_0048c908  (8 байт)
void Unwind_0048c908(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x48c910  FUN_0048c910  (8 байт)
void Unwind_0048c910(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48c918  FUN_0048c918  (8 байт)
void Unwind_0048c918(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x48c920  FUN_0048c920  (8 байт)
void Unwind_0048c920(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48c928  FUN_0048c928  (8 байт)
void Unwind_0048c928(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48c930  FUN_0048c930  (8 байт)
void Unwind_0048c930(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48c938  FUN_0048c938  (8 байт)
void Unwind_0048c938(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x48c940  FUN_0048c940  (8 байт)
void Unwind_0048c940(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c948  FUN_0048c948  (8 байт)
void Unwind_0048c948(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48c950  FUN_0048c950  (8 байт)
void Unwind_0048c950(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x48c958  FUN_0048c958  (8 байт)
void Unwind_0048c958(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c960  FUN_0048c960  (8 байт)
void Unwind_0048c960(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48c968  FUN_0048c968  (8 байт)
void Unwind_0048c968(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c970  FUN_0048c970  (8 байт)
void Unwind_0048c970(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c978  FUN_0048c978  (8 байт)
void Unwind_0048c978(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c980  FUN_0048c980  (8 байт)
void Unwind_0048c980(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48c988  FUN_0048c988  (8 байт)
void Unwind_0048c988(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48c9a0  FUN_0048c9a0  (8 байт)
void Unwind_0048c9a0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48c9a8  FUN_0048c9a8  (8 байт)
void Unwind_0048c9a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48c9b0  FUN_0048c9b0  (8 байт)
void Unwind_0048c9b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x48c9b8  FUN_0048c9b8  (8 байт)
void Unwind_0048c9b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x48c9c0  FUN_0048c9c0  (8 байт)
void Unwind_0048c9c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x48c9c8  FUN_0048c9c8  (8 байт)
void Unwind_0048c9c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48c9d0  FUN_0048c9d0  (8 байт)
void Unwind_0048c9d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48c9d8  FUN_0048c9d8  (8 байт)
void Unwind_0048c9d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x48c9f0  FUN_0048c9f0  (8 байт)
void Unwind_0048c9f0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48c9f8  FUN_0048c9f8  (8 байт)
void Unwind_0048c9f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x48ca00  FUN_0048ca00  (8 байт)
void Unwind_0048ca00(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x48ca08  FUN_0048ca08  (8 байт)
void Unwind_0048ca08(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x48ca10  FUN_0048ca10  (8 байт)
void Unwind_0048ca10(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x48ca18  FUN_0048ca18  (8 байт)
void Unwind_0048ca18(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48ca20  FUN_0048ca20  (8 байт)
void Unwind_0048ca20(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48ca28  FUN_0048ca28  (8 байт)
void Unwind_0048ca28(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x50));
  return;
}

// ===== 0x48ca30  FUN_0048ca30  (8 байт)
void Unwind_0048ca30(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x48ca38  FUN_0048ca38  (8 байт)
void Unwind_0048ca38(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x48ca40  FUN_0048ca40  (8 байт)
void Unwind_0048ca40(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48ca48  FUN_0048ca48  (8 байт)
void Unwind_0048ca48(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x54));
  return;
}

// ===== 0x48ca50  FUN_0048ca50  (8 байт)
void Unwind_0048ca50(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48ca58  FUN_0048ca58  (8 байт)
void Unwind_0048ca58(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48ca60  FUN_0048ca60  (8 байт)
void Unwind_0048ca60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48ca68  FUN_0048ca68  (8 байт)
void Unwind_0048ca68(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48ca70  FUN_0048ca70  (8 байт)
void Unwind_0048ca70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48ca78  FUN_0048ca78  (8 байт)
void Unwind_0048ca78(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48ca80  FUN_0048ca80  (8 байт)
void Unwind_0048ca80(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48ca88  FUN_0048ca88  (8 байт)
void Unwind_0048ca88(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48ca90  FUN_0048ca90  (8 байт)
void Unwind_0048ca90(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x48ca98  FUN_0048ca98  (8 байт)
void Unwind_0048ca98(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48caa0  FUN_0048caa0  (8 байт)
void Unwind_0048caa0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48caa8  FUN_0048caa8  (8 байт)
void Unwind_0048caa8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48cab0  FUN_0048cab0  (8 байт)
void Unwind_0048cab0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48cab8  FUN_0048cab8  (8 байт)
void Unwind_0048cab8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x48cac0  FUN_0048cac0  (8 байт)
void Unwind_0048cac0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48cac8  FUN_0048cac8  (8 байт)
void Unwind_0048cac8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48cad0  FUN_0048cad0  (8 байт)
void Unwind_0048cad0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48cad8  FUN_0048cad8  (8 байт)
void Unwind_0048cad8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48cae0  FUN_0048cae0  (8 байт)
void Unwind_0048cae0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48cae8  FUN_0048cae8  (8 байт)
void Unwind_0048cae8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48caf0  FUN_0048caf0  (8 байт)
void Unwind_0048caf0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48caf8  FUN_0048caf8  (8 байт)
void Unwind_0048caf8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48cb00  FUN_0048cb00  (8 байт)
void Unwind_0048cb00(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48cb08  FUN_0048cb08  (8 байт)
void Unwind_0048cb08(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48cb10  FUN_0048cb10  (8 байт)
void Unwind_0048cb10(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x48cb18  FUN_0048cb18  (8 байт)
void Unwind_0048cb18(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x48cb20  FUN_0048cb20  (8 байт)
void Unwind_0048cb20(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x48cb28  FUN_0048cb28  (8 байт)
void Unwind_0048cb28(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x48cb30  FUN_0048cb30  (8 байт)
void Unwind_0048cb30(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48cb38  FUN_0048cb38  (8 байт)
void Unwind_0048cb38(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48cb40  FUN_0048cb40  (8 байт)
void Unwind_0048cb40(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48cb48  FUN_0048cb48  (8 байт)
void Unwind_0048cb48(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48cb50  FUN_0048cb50  (8 байт)
void Unwind_0048cb50(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x48cb58  FUN_0048cb58  (8 байт)
void Unwind_0048cb58(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48cb60  FUN_0048cb60  (8 байт)
void Unwind_0048cb60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x48cb68  FUN_0048cb68  (8 байт)
void Unwind_0048cb68(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48cb70  FUN_0048cb70  (8 байт)
void Unwind_0048cb70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48cb78  FUN_0048cb78  (8 байт)
void Unwind_0048cb78(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x48cb80  FUN_0048cb80  (8 байт)
void Unwind_0048cb80(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48cb88  FUN_0048cb88  (8 байт)
void Unwind_0048cb88(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x48cba0  FUN_0048cba0  (8 байт)
void Unwind_0048cba0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48cba8  FUN_0048cba8  (8 байт)
void Unwind_0048cba8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48cbb0  FUN_0048cbb0  (8 байт)
void Unwind_0048cbb0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48cbb8  FUN_0048cbb8  (8 байт)
void Unwind_0048cbb8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48cbc0  FUN_0048cbc0  (8 байт)
void Unwind_0048cbc0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48cbc8  FUN_0048cbc8  (8 байт)
void Unwind_0048cbc8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48cbe0  FUN_0048cbe0  (8 байт)
void Unwind_0048cbe0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48cbe8  FUN_0048cbe8  (8 байт)
void Unwind_0048cbe8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48cbf0  FUN_0048cbf0  (8 байт)
void Unwind_0048cbf0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48cbf8  FUN_0048cbf8  (8 байт)
void Unwind_0048cbf8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48cc00  FUN_0048cc00  (8 байт)
void Unwind_0048cc00(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48cc20  FUN_0048cc20  (8 байт)
void Unwind_0048cc20(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48cc40  FUN_0048cc40  (8 байт)
void Unwind_0048cc40(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48cc48  FUN_0048cc48  (8 байт)
void Unwind_0048cc48(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48cc50  FUN_0048cc50  (8 байт)
void Unwind_0048cc50(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48cc58  FUN_0048cc58  (8 байт)
void Unwind_0048cc58(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48cc70  FUN_0048cc70  (8 байт)
void Unwind_0048cc70(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48cc78  FUN_0048cc78  (8 байт)
void Unwind_0048cc78(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48cc80  FUN_0048cc80  (8 байт)
void Unwind_0048cc80(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48cc88  FUN_0048cc88  (8 байт)
void Unwind_0048cc88(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48cca0  FUN_0048cca0  (8 байт)
void Unwind_0048cca0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48cca8  FUN_0048cca8  (8 байт)
void Unwind_0048cca8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48ccb0  FUN_0048ccb0  (8 байт)
void Unwind_0048ccb0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48ccb8  FUN_0048ccb8  (8 байт)
void Unwind_0048ccb8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48ccc0  FUN_0048ccc0  (8 байт)
void Unwind_0048ccc0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48ccc8  FUN_0048ccc8  (8 байт)
void Unwind_0048ccc8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48ccd0  FUN_0048ccd0  (8 байт)
void Unwind_0048ccd0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48ccd8  FUN_0048ccd8  (8 байт)
void Unwind_0048ccd8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48cce0  FUN_0048cce0  (8 байт)
void Unwind_0048cce0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48cce8  FUN_0048cce8  (8 байт)
void Unwind_0048cce8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48ccf0  FUN_0048ccf0  (8 байт)
void Unwind_0048ccf0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48ccf8  FUN_0048ccf8  (8 байт)
void Unwind_0048ccf8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48cd10  FUN_0048cd10  (8 байт)
void Unwind_0048cd10(void)

{
  int unaff_EBP;
  
  FUN_0044bb80(*(int **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48cd30  FUN_0048cd30  (8 байт)
void Unwind_0048cd30(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48cd38  FUN_0048cd38  (8 байт)
void Unwind_0048cd38(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x48cd40  FUN_0048cd40  (8 байт)
void Unwind_0048cd40(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x48cd48  FUN_0048cd48  (8 байт)
void Unwind_0048cd48(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x48cd50  FUN_0048cd50  (8 байт)
void Unwind_0048cd50(void)

{
  int unaff_EBP;
  
  FUN_0043ef40((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x48cd70  FUN_0048cd70  (8 байт)
void Unwind_0048cd70(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48cd78  FUN_0048cd78  (8 байт)
void Unwind_0048cd78(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48cd80  FUN_0048cd80  (8 байт)
void Unwind_0048cd80(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x48cd88  FUN_0048cd88  (8 байт)
void Unwind_0048cd88(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x48cd90  FUN_0048cd90  (8 байт)
void Unwind_0048cd90(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48cd98  FUN_0048cd98  (8 байт)
void Unwind_0048cd98(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48cda0  FUN_0048cda0  (8 байт)
void Unwind_0048cda0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x48cda8  FUN_0048cda8  (8 байт)
void Unwind_0048cda8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x48cdb0  FUN_0048cdb0  (8 байт)
void Unwind_0048cdb0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48cdb8  FUN_0048cdb8  (8 байт)
void Unwind_0048cdb8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48cdc0  FUN_0048cdc0  (8 байт)
void Unwind_0048cdc0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48cdc8  FUN_0048cdc8  (8 байт)
void Unwind_0048cdc8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x48cdd0  FUN_0048cdd0  (8 байт)
void Unwind_0048cdd0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48cdd8  FUN_0048cdd8  (8 байт)
void Unwind_0048cdd8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48cde0  FUN_0048cde0  (8 байт)
void Unwind_0048cde0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48cde8  FUN_0048cde8  (8 байт)
void Unwind_0048cde8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48cdf0  FUN_0048cdf0  (8 байт)
void Unwind_0048cdf0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48cdf8  FUN_0048cdf8  (8 байт)
void Unwind_0048cdf8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x48ce10  FUN_0048ce10  (8 байт)
void Unwind_0048ce10(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48ce18  FUN_0048ce18  (8 байт)
void Unwind_0048ce18(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48ce20  FUN_0048ce20  (8 байт)
void Unwind_0048ce20(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48ce28  FUN_0048ce28  (8 байт)
void Unwind_0048ce28(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48ce30  FUN_0048ce30  (8 байт)
void Unwind_0048ce30(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48ce50  FUN_0048ce50  (8 байт)
void Unwind_0048ce50(void)

{
  int unaff_EBP;
  
  FUN_00404350(unaff_EBP + -0x50);
  return;
}

// ===== 0x48ce58  FUN_0048ce58  (8 байт)
void Unwind_0048ce58(void)

{
  int unaff_EBP;
  
  FUN_0044bb80(*(int **)(unaff_EBP + -0x58));
  return;
}

// ===== 0x48ce70  FUN_0048ce70  (8 байт)
void Unwind_0048ce70(void)

{
  int unaff_EBP;
  
  FUN_00404350(unaff_EBP + -0x50);
  return;
}

// ===== 0x48ce90  FUN_0048ce90  (11 байт)
void Unwind_0048ce90(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 4));
  return;
}

// ===== 0x48ceb0  FUN_0048ceb0  (8 байт)
void Unwind_0048ceb0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48ceb8  FUN_0048ceb8  (8 байт)
void Unwind_0048ceb8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x48cec0  FUN_0048cec0  (8 байт)
void Unwind_0048cec0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x48cec8  FUN_0048cec8  (8 байт)
void Unwind_0048cec8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x48ced0  FUN_0048ced0  (8 байт)
void Unwind_0048ced0(void)

{
  int unaff_EBP;
  
  FUN_004426a0(unaff_EBP + -0x1c);
  return;
}

// ===== 0x48ced8  FUN_0048ced8  (8 байт)
void Unwind_0048ced8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x48cee0  FUN_0048cee0  (8 байт)
void Unwind_0048cee0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48cee8  FUN_0048cee8  (8 байт)
void Unwind_0048cee8(void)

{
  int unaff_EBP;
  
  FUN_004461f0((void *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48cf00  FUN_0048cf00  (11 байт)
void Unwind_0048cf00(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 8));
  return;
}

// ===== 0x48cf0b  FUN_0048cf0b  (11 байт)
void Unwind_0048cf0b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0xc));
  return;
}

// ===== 0x48cf20  FUN_0048cf20  (8 байт)
void Unwind_0048cf20(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48cf28  FUN_0048cf28  (8 байт)
void Unwind_0048cf28(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48cf30  FUN_0048cf30  (8 байт)
void Unwind_0048cf30(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48cf38  FUN_0048cf38  (8 байт)
void Unwind_0048cf38(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48cf50  FUN_0048cf50  (8 байт)
void Unwind_0048cf50(void)

{
  int unaff_EBP;
  
  FUN_004418f0(*(int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48cf58  FUN_0048cf58  (11 байт)
void Unwind_0048cf58(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x18));
  return;
}

// ===== 0x48cf63  FUN_0048cf63  (11 байт)
void Unwind_0048cf63(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x1c));
  return;
}

// ===== 0x48cf6e  FUN_0048cf6e  (11 байт)
void Unwind_0048cf6e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x20));
  return;
}

// ===== 0x48cf79  FUN_0048cf79  (11 байт)
void Unwind_0048cf79(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x24));
  return;
}

// ===== 0x48cf84  FUN_0048cf84  (11 байт)
void Unwind_0048cf84(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x30));
  return;
}

// ===== 0x48cf8f  FUN_0048cf8f  (11 байт)
void Unwind_0048cf8f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x34));
  return;
}

// ===== 0x48cf9a  FUN_0048cf9a  (11 байт)
void Unwind_0048cf9a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x3c));
  return;
}

// ===== 0x48cfa5  FUN_0048cfa5  (11 байт)
void Unwind_0048cfa5(void)

{
  int unaff_EBP;
  
  FUN_00443100((void *)(*(int *)(unaff_EBP + -0x14) + 0x40));
  return;
}

// ===== 0x48cfb0  FUN_0048cfb0  (11 байт)
void Unwind_0048cfb0(void)

{
  int unaff_EBP;
  
  FUN_00443130((void *)(*(int *)(unaff_EBP + -0x14) + 0x4c));
  return;
}

// ===== 0x48cfbb  FUN_0048cfbb  (11 байт)
void Unwind_0048cfbb(void)

{
  int unaff_EBP;
  
  FUN_00443160((void *)(*(int *)(unaff_EBP + -0x14) + 0x58));
  return;
}

// ===== 0x48cfd0  FUN_0048cfd0  (8 байт)
void Unwind_0048cfd0(void)

{
  int unaff_EBP;
  
  FUN_004418f0(*(int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48cff0  FUN_0048cff0  (11 байт)
void Unwind_0048cff0(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48d010  FUN_0048d010  (11 байт)
void Unwind_0048d010(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48d030  FUN_0048d030  (8 байт)
void Unwind_0048d030(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48d038  FUN_0048d038  (8 байт)
void Unwind_0048d038(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48d040  FUN_0048d040  (8 байт)
void Unwind_0048d040(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48d048  FUN_0048d048  (8 байт)
void Unwind_0048d048(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48d060  FUN_0048d060  (8 байт)
void Unwind_0048d060(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48d068  FUN_0048d068  (8 байт)
void Unwind_0048d068(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48d070  FUN_0048d070  (8 байт)
void Unwind_0048d070(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48d078  FUN_0048d078  (8 байт)
void Unwind_0048d078(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48d080  FUN_0048d080  (8 байт)
void Unwind_0048d080(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48d0a0  FUN_0048d0a0  (8 байт)
void Unwind_0048d0a0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48d0a8  FUN_0048d0a8  (11 байт)
void Unwind_0048d0a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x48d0c0  FUN_0048d0c0  (8 байт)
void Unwind_0048d0c0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48d0e0  FUN_0048d0e0  (17 байт)
void Unwind_0048d0e0(void)

{
  FUN_00416610();
  return;
}

// ===== 0x48d100  FUN_0048d100  (8 байт)
void Unwind_0048d100(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48d108  FUN_0048d108  (8 байт)
void Unwind_0048d108(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48d110  FUN_0048d110  (8 байт)
void Unwind_0048d110(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48d118  FUN_0048d118  (8 байт)
void Unwind_0048d118(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48d120  FUN_0048d120  (8 байт)
void Unwind_0048d120(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48d128  FUN_0048d128  (8 байт)
void Unwind_0048d128(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48d140  FUN_0048d140  (17 байт)
void Unwind_0048d140(void)

{
  FUN_00416610();
  return;
}

// ===== 0x48d160  FUN_0048d160  (8 байт)
void Unwind_0048d160(void)

{
  int unaff_EBP;
  
  FUN_00404350(unaff_EBP + -0x50);
  return;
}

// ===== 0x48d180  FUN_0048d180  (8 байт)
void Unwind_0048d180(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x48d1a0  FUN_0048d1a0  (8 байт)
void Unwind_0048d1a0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48d1a8  FUN_0048d1a8  (8 байт)
void Unwind_0048d1a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48d1b0  FUN_0048d1b0  (8 байт)
void Unwind_0048d1b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48d1d0  FUN_0048d1d0  (11 байт)
void Unwind_0048d1d0(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48d1f0  FUN_0048d1f0  (8 байт)
void Unwind_0048d1f0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48d1f8  FUN_0048d1f8  (8 байт)
void Unwind_0048d1f8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48d200  FUN_0048d200  (8 байт)
void Unwind_0048d200(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48d208  FUN_0048d208  (8 байт)
void Unwind_0048d208(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48d210  FUN_0048d210  (8 байт)
void Unwind_0048d210(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48d218  FUN_0048d218  (8 байт)
void Unwind_0048d218(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48d220  FUN_0048d220  (8 байт)
void Unwind_0048d220(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48d228  FUN_0048d228  (8 байт)
void Unwind_0048d228(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48d240  FUN_0048d240  (8 байт)
void Unwind_0048d240(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48d248  FUN_0048d248  (23 байт)
void Unwind_0048d248(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x48d270  FUN_0048d270  (8 байт)
void Unwind_0048d270(void)

{
  int unaff_EBP;
  
  FUN_0044bb80(*(int **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48d278  FUN_0048d278  (11 байт)
void Unwind_0048d278(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x48d283  FUN_0048d283  (11 байт)
void Unwind_0048d283(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 8));
  return;
}

// ===== 0x48d28e  FUN_0048d28e  (11 байт)
void Unwind_0048d28e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x48d299  FUN_0048d299  (11 байт)
void Unwind_0048d299(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x10));
  return;
}

// ===== 0x48d2a4  FUN_0048d2a4  (11 байт)
void Unwind_0048d2a4(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x14));
  return;
}

// ===== 0x48d2af  FUN_0048d2af  (11 байт)
void Unwind_0048d2af(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x18));
  return;
}

// ===== 0x48d2d0  FUN_0048d2d0  (8 байт)
void Unwind_0048d2d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48d2d8  FUN_0048d2d8  (8 байт)
void Unwind_0048d2d8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48d2e0  FUN_0048d2e0  (8 байт)
void Unwind_0048d2e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48d2e8  FUN_0048d2e8  (23 байт)
void Unwind_0048d2e8(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x48d310  FUN_0048d310  (8 байт)
void Unwind_0048d310(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48d318  FUN_0048d318  (8 байт)
void Unwind_0048d318(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48d330  FUN_0048d330  (8 байт)
void Unwind_0048d330(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48d338  FUN_0048d338  (8 байт)
void Unwind_0048d338(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48d340  FUN_0048d340  (8 байт)
void Unwind_0048d340(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48d348  FUN_0048d348  (8 байт)
void Unwind_0048d348(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48d350  FUN_0048d350  (8 байт)
void Unwind_0048d350(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48d358  FUN_0048d358  (8 байт)
void Unwind_0048d358(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48d370  FUN_0048d370  (8 байт)
void Unwind_0048d370(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48d390  FUN_0048d390  (17 байт)
void Unwind_0048d390(void)

{
  FUN_00416610();
  return;
}

// ===== 0x48d3b0  FUN_0048d3b0  (8 байт)
void Unwind_0048d3b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80(*(int **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48d3d0  FUN_0048d3d0  (17 байт)
void Unwind_0048d3d0(void)

{
  FUN_00416610();
  return;
}

// ===== 0x48d3f0  FUN_0048d3f0  (17 байт)
void Unwind_0048d3f0(void)

{
  FUN_00416610();
  return;
}

// ===== 0x48d410  FUN_0048d410  (17 байт)
void Unwind_0048d410(void)

{
  FUN_00416610();
  return;
}

// ===== 0x48d430  FUN_0048d430  (17 байт)
void Unwind_0048d430(void)

{
  FUN_00416610();
  return;
}

// ===== 0x48d450  FUN_0048d450  (8 байт)
void Unwind_0048d450(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48d458  FUN_0048d458  (8 байт)
void Unwind_0048d458(void)

{
  int unaff_EBP;
  
  FUN_00445670(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48d460  FUN_0048d460  (11 байт)
void Unwind_0048d460(void)

{
  int unaff_EBP;
  
  FUN_00445670((void *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x48d46b  FUN_0048d46b  (11 байт)
void Unwind_0048d46b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x18));
  return;
}

// ===== 0x48d476  FUN_0048d476  (11 байт)
void Unwind_0048d476(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x28));
  return;
}

// ===== 0x48d481  FUN_0048d481  (11 байт)
void Unwind_0048d481(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x2c));
  return;
}

// ===== 0x48d4a0  FUN_0048d4a0  (8 байт)
void Unwind_0048d4a0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48d4a8  FUN_0048d4a8  (8 байт)
void Unwind_0048d4a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48d4c0  FUN_0048d4c0  (8 байт)
void Unwind_0048d4c0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48d4c8  FUN_0048d4c8  (8 байт)
void Unwind_0048d4c8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48d4d0  FUN_0048d4d0  (8 байт)
void Unwind_0048d4d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48d4d8  FUN_0048d4d8  (8 байт)
void Unwind_0048d4d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48d4e0  FUN_0048d4e0  (8 байт)
void Unwind_0048d4e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48d500  FUN_0048d500  (8 байт)
void Unwind_0048d500(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48d508  FUN_0048d508  (8 байт)
void Unwind_0048d508(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48d510  FUN_0048d510  (8 байт)
void Unwind_0048d510(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48d518  FUN_0048d518  (8 байт)
void Unwind_0048d518(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48d520  FUN_0048d520  (8 байт)
void Unwind_0048d520(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48d540  FUN_0048d540  (8 байт)
void Unwind_0048d540(void)

{
  int unaff_EBP;
  
  FUN_00445670(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48d548  FUN_0048d548  (11 байт)
void Unwind_0048d548(void)

{
  int unaff_EBP;
  
  FUN_00445670((void *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x48d553  FUN_0048d553  (11 байт)
void Unwind_0048d553(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x18));
  return;
}

// ===== 0x48d55e  FUN_0048d55e  (11 байт)
void Unwind_0048d55e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x28));
  return;
}

// ===== 0x48d580  FUN_0048d580  (8 байт)
void Unwind_0048d580(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48d588  FUN_0048d588  (8 байт)
void Unwind_0048d588(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48d5a0  FUN_0048d5a0  (8 байт)
void Unwind_0048d5a0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48d5a8  FUN_0048d5a8  (8 байт)
void Unwind_0048d5a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48d5c0  FUN_0048d5c0  (8 байт)
void Unwind_0048d5c0(void)

{
  int unaff_EBP;
  
  FUN_00404350(unaff_EBP + -0x50);
  return;
}

// ===== 0x48d5e0  FUN_0048d5e0  (8 байт)
void Unwind_0048d5e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48d600  FUN_0048d600  (8 байт)
void Unwind_0048d600(void)

{
  int unaff_EBP;
  
  FUN_0043ef40((int *)(unaff_EBP + -0x68));
  return;
}

// ===== 0x48d608  FUN_0048d608  (8 байт)
void Unwind_0048d608(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x48d610  FUN_0048d610  (8 байт)
void Unwind_0048d610(void)

{
  int unaff_EBP;
  
  FUN_004410b0((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x48d630  FUN_0048d630  (8 байт)
void Unwind_0048d630(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48d650  FUN_0048d650  (11 байт)
void Unwind_0048d650(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48d670  FUN_0048d670  (8 байт)
void Unwind_0048d670(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 8));
  return;
}

// ===== 0x48d690  FUN_0048d690  (8 байт)
void Unwind_0048d690(void)

{
  int unaff_EBP;
  
  FUN_004461f0((void *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48d698  FUN_0048d698  (8 байт)
void Unwind_0048d698(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x48d6a0  FUN_0048d6a0  (8 байт)
void Unwind_0048d6a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x48d6a8  FUN_0048d6a8  (8 байт)
void Unwind_0048d6a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x48d6b0  FUN_0048d6b0  (8 байт)
void Unwind_0048d6b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x48d6d0  FUN_0048d6d0  (8 байт)
void Unwind_0048d6d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48d6d8  FUN_0048d6d8  (8 байт)
void Unwind_0048d6d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 8));
  return;
}

// ===== 0x48d6f0  FUN_0048d6f0  (8 байт)
void Unwind_0048d6f0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48d6f8  FUN_0048d6f8  (8 байт)
void Unwind_0048d6f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48d710  FUN_0048d710  (8 байт)
void Unwind_0048d710(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48d718  FUN_0048d718  (8 байт)
void Unwind_0048d718(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 4));
  return;
}

// ===== 0x48d720  FUN_0048d720  (8 байт)
void Unwind_0048d720(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 4));
  return;
}

// ===== 0x48d740  FUN_0048d740  (8 байт)
void Unwind_0048d740(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48d748  FUN_0048d748  (8 байт)
void Unwind_0048d748(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48d750  FUN_0048d750  (8 байт)
void Unwind_0048d750(void)

{
  int unaff_EBP;
  
  FUN_004461f0((void *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48d758  FUN_0048d758  (8 байт)
void Unwind_0048d758(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48d760  FUN_0048d760  (8 байт)
void Unwind_0048d760(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48d768  FUN_0048d768  (8 байт)
void Unwind_0048d768(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48d770  FUN_0048d770  (8 байт)
void Unwind_0048d770(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48d790  FUN_0048d790  (8 байт)
void Unwind_0048d790(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48d798  FUN_0048d798  (8 байт)
void Unwind_0048d798(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48d7a0  FUN_0048d7a0  (8 байт)
void Unwind_0048d7a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48d7c0  FUN_0048d7c0  (8 байт)
void Unwind_0048d7c0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48d7c8  FUN_0048d7c8  (8 байт)
void Unwind_0048d7c8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48d7d0  FUN_0048d7d0  (8 байт)
void Unwind_0048d7d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48d7d8  FUN_0048d7d8  (8 байт)
void Unwind_0048d7d8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48d7e0  FUN_0048d7e0  (8 байт)
void Unwind_0048d7e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48d7e8  FUN_0048d7e8  (8 байт)
void Unwind_0048d7e8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48d7f0  FUN_0048d7f0  (8 байт)
void Unwind_0048d7f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48d7f8  FUN_0048d7f8  (8 байт)
void Unwind_0048d7f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48d810  FUN_0048d810  (8 байт)
void Unwind_0048d810(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48d818  FUN_0048d818  (8 байт)
void Unwind_0048d818(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48d820  FUN_0048d820  (8 байт)
void Unwind_0048d820(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48d828  FUN_0048d828  (8 байт)
void Unwind_0048d828(void)

{
  int unaff_EBP;
  
  FUN_004461f0((void *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48d830  FUN_0048d830  (8 байт)
void Unwind_0048d830(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48d838  FUN_0048d838  (8 байт)
void Unwind_0048d838(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48d840  FUN_0048d840  (8 байт)
void Unwind_0048d840(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48d848  FUN_0048d848  (8 байт)
void Unwind_0048d848(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48d860  FUN_0048d860  (8 байт)
void Unwind_0048d860(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48d880  FUN_0048d880  (8 байт)
void Unwind_0048d880(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48d888  FUN_0048d888  (8 байт)
void Unwind_0048d888(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48d890  FUN_0048d890  (8 байт)
void Unwind_0048d890(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48d8b0  FUN_0048d8b0  (8 байт)
void Unwind_0048d8b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x48d8b8  FUN_0048d8b8  (8 байт)
void Unwind_0048d8b8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48d8c0  FUN_0048d8c0  (8 байт)
void Unwind_0048d8c0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48d8e0  FUN_0048d8e0  (8 байт)
void Unwind_0048d8e0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48d8e8  FUN_0048d8e8  (8 байт)
void Unwind_0048d8e8(void)

{
  int unaff_EBP;
  
  FUN_004418f0(*(int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48d8f0  FUN_0048d8f0  (11 байт)
void Unwind_0048d8f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x18));
  return;
}

// ===== 0x48d8fb  FUN_0048d8fb  (11 байт)
void Unwind_0048d8fb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x1c));
  return;
}

// ===== 0x48d906  FUN_0048d906  (11 байт)
void Unwind_0048d906(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x20));
  return;
}

// ===== 0x48d911  FUN_0048d911  (11 байт)
void Unwind_0048d911(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x24));
  return;
}

// ===== 0x48d91c  FUN_0048d91c  (11 байт)
void Unwind_0048d91c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x30));
  return;
}

// ===== 0x48d927  FUN_0048d927  (11 байт)
void Unwind_0048d927(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x34));
  return;
}

// ===== 0x48d932  FUN_0048d932  (11 байт)
void Unwind_0048d932(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x3c));
  return;
}

// ===== 0x48d93d  FUN_0048d93d  (11 байт)
void Unwind_0048d93d(void)

{
  int unaff_EBP;
  
  FUN_00443100((void *)(*(int *)(unaff_EBP + -0x10) + 0x40));
  return;
}

// ===== 0x48d948  FUN_0048d948  (11 байт)
void Unwind_0048d948(void)

{
  int unaff_EBP;
  
  FUN_00443130((void *)(*(int *)(unaff_EBP + -0x10) + 0x4c));
  return;
}

// ===== 0x48d953  FUN_0048d953  (11 байт)
void Unwind_0048d953(void)

{
  int unaff_EBP;
  
  FUN_00443160((void *)(*(int *)(unaff_EBP + -0x10) + 0x58));
  return;
}

// ===== 0x48d95e  FUN_0048d95e  (11 байт)
void Unwind_0048d95e(void)

{
  int unaff_EBP;
  
  FUN_00443190((void *)(*(int *)(unaff_EBP + -0x10) + 100));
  return;
}

// ===== 0x48d969  FUN_0048d969  (8 байт)
void Unwind_0048d969(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48d980  FUN_0048d980  (8 байт)
void Unwind_0048d980(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48d988  FUN_0048d988  (8 байт)
void Unwind_0048d988(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48d990  FUN_0048d990  (8 байт)
void Unwind_0048d990(void)

{
  int unaff_EBP;
  
  FUN_004461f0((void *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x48d998  FUN_0048d998  (8 байт)
void Unwind_0048d998(void)

{
  int unaff_EBP;
  
  FUN_004461f0((void *)(unaff_EBP + -0x54));
  return;
}

// ===== 0x48d9a0  FUN_0048d9a0  (8 байт)
void Unwind_0048d9a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x5c));
  return;
}

// ===== 0x48d9a8  FUN_0048d9a8  (8 байт)
void Unwind_0048d9a8(void)

{
  int unaff_EBP;
  
  FUN_00445e70((void *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x48d9c0  FUN_0048d9c0  (8 байт)
void Unwind_0048d9c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80(*(int **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48d9e0  FUN_0048d9e0  (17 байт)
void Unwind_0048d9e0(void)

{
  FUN_00416610();
  return;
}

// ===== 0x48da00  FUN_0048da00  (17 байт)
void Unwind_0048da00(void)

{
  FUN_00416610();
  return;
}

// ===== 0x48da20  FUN_0048da20  (17 байт)
void Unwind_0048da20(void)

{
  FUN_00416610();
  return;
}

// ===== 0x48da40  FUN_0048da40  (17 байт)
void Unwind_0048da40(void)

{
  FUN_00416610();
  return;
}

// ===== 0x48da60  FUN_0048da60  (8 байт)
void Unwind_0048da60(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48da68  FUN_0048da68  (8 байт)
void Unwind_0048da68(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48da80  FUN_0048da80  (8 байт)
void Unwind_0048da80(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48da88  FUN_0048da88  (8 байт)
void Unwind_0048da88(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48da90  FUN_0048da90  (23 байт)
void Unwind_0048da90(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 1) != 0) {
    FUN_0044bb80((int *)(unaff_EBP + -0x10));
    return;
  }
  return;
}

// ===== 0x48daa7  FUN_0048daa7  (23 байт)
void Unwind_0048daa7(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 2) != 0) {
    FUN_0044bb80((int *)(unaff_EBP + -0x14));
    return;
  }
  return;
}

// ===== 0x48dabe  FUN_0048dabe  (23 байт)
void Unwind_0048dabe(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 4) != 0) {
    FUN_0044bb80((int *)(unaff_EBP + -0x14));
    return;
  }
  return;
}

// ===== 0x48dad5  FUN_0048dad5  (23 байт)
void Unwind_0048dad5(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 8) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x48db00  FUN_0048db00  (8 байт)
void Unwind_0048db00(void)

{
  int unaff_EBP;
  
  FUN_00404350(unaff_EBP + -0x50);
  return;
}

// ===== 0x48db20  FUN_0048db20  (8 байт)
void Unwind_0048db20(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x48db40  FUN_0048db40  (8 байт)
void Unwind_0048db40(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48db48  FUN_0048db48  (8 байт)
void Unwind_0048db48(void)

{
  int unaff_EBP;
  
  FUN_00437200((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48db60  FUN_0048db60  (8 байт)
void Unwind_0048db60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48db68  FUN_0048db68  (8 байт)
void Unwind_0048db68(void)

{
  int unaff_EBP;
  
  FUN_004359e0(unaff_EBP + -0x1c);
  return;
}

// ===== 0x48db80  FUN_0048db80  (8 байт)
void Unwind_0048db80(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48db88  FUN_0048db88  (8 байт)
void Unwind_0048db88(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48db90  FUN_0048db90  (8 байт)
void Unwind_0048db90(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48dbb0  FUN_0048dbb0  (8 байт)
void Unwind_0048dbb0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48dbd0  FUN_0048dbd0  (8 байт)
void Unwind_0048dbd0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48dbd8  FUN_0048dbd8  (8 байт)
void Unwind_0048dbd8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48dbe0  FUN_0048dbe0  (8 байт)
void Unwind_0048dbe0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48dc00  FUN_0048dc00  (8 байт)
void Unwind_0048dc00(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48dc20  FUN_0048dc20  (8 байт)
void Unwind_0048dc20(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48dc28  FUN_0048dc28  (8 байт)
void Unwind_0048dc28(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48dc30  FUN_0048dc30  (8 байт)
void Unwind_0048dc30(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48dc38  FUN_0048dc38  (8 байт)
void Unwind_0048dc38(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48dc40  FUN_0048dc40  (8 байт)
void Unwind_0048dc40(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48dc48  FUN_0048dc48  (8 байт)
void Unwind_0048dc48(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48dc50  FUN_0048dc50  (8 байт)
void Unwind_0048dc50(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48dc58  FUN_0048dc58  (8 байт)
void Unwind_0048dc58(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48dc60  FUN_0048dc60  (8 байт)
void Unwind_0048dc60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48dc68  FUN_0048dc68  (8 байт)
void Unwind_0048dc68(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48dc70  FUN_0048dc70  (8 байт)
void Unwind_0048dc70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48dc78  FUN_0048dc78  (8 байт)
void Unwind_0048dc78(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48dc80  FUN_0048dc80  (8 байт)
void Unwind_0048dc80(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48dc88  FUN_0048dc88  (8 байт)
void Unwind_0048dc88(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48dca0  FUN_0048dca0  (8 байт)
void Unwind_0048dca0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48dcc0  FUN_0048dcc0  (17 байт)
void Unwind_0048dcc0(void)

{
  FUN_00416610();
  return;
}

// ===== 0x48dce0  FUN_0048dce0  (8 байт)
void Unwind_0048dce0(void)

{
  int unaff_EBP;
  
  FUN_00404350(unaff_EBP + -0x50);
  return;
}

// ===== 0x48dd00  FUN_0048dd00  (8 байт)
void Unwind_0048dd00(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48dd08  FUN_0048dd08  (8 байт)
void Unwind_0048dd08(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48dd10  FUN_0048dd10  (11 байт)
void Unwind_0048dd10(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 8));
  return;
}

// ===== 0x48dd1b  FUN_0048dd1b  (11 байт)
void Unwind_0048dd1b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x48dd26  FUN_0048dd26  (11 байт)
void Unwind_0048dd26(void)

{
  int unaff_EBP;
  
  FUN_004461f0((void *)(*(int *)(unaff_EBP + -0x10) + 0x10));
  return;
}

// ===== 0x48dd40  FUN_0048dd40  (8 байт)
void Unwind_0048dd40(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48dd48  FUN_0048dd48  (8 байт)
void Unwind_0048dd48(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48dd60  FUN_0048dd60  (11 байт)
void Unwind_0048dd60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x48dd80  FUN_0048dd80  (8 байт)
void Unwind_0048dd80(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48dd88  FUN_0048dd88  (8 байт)
void Unwind_0048dd88(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48dda0  FUN_0048dda0  (8 байт)
void Unwind_0048dda0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48dda8  FUN_0048dda8  (8 байт)
void Unwind_0048dda8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48ddb0  FUN_0048ddb0  (11 байт)
void Unwind_0048ddb0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x48ddbb  FUN_0048ddbb  (11 байт)
void Unwind_0048ddbb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x10));
  return;
}

// ===== 0x48ddd0  FUN_0048ddd0  (8 байт)
void Unwind_0048ddd0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48ddd8  FUN_0048ddd8  (8 байт)
void Unwind_0048ddd8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48dde0  FUN_0048dde0  (8 байт)
void Unwind_0048dde0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48dde8  FUN_0048dde8  (8 байт)
void Unwind_0048dde8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x48ddf0  FUN_0048ddf0  (8 байт)
void Unwind_0048ddf0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x48ddf8  FUN_0048ddf8  (8 байт)
void Unwind_0048ddf8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48de00  FUN_0048de00  (8 байт)
void Unwind_0048de00(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48de08  FUN_0048de08  (8 байт)
void Unwind_0048de08(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48de10  FUN_0048de10  (8 байт)
void Unwind_0048de10(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48de18  FUN_0048de18  (8 байт)
void Unwind_0048de18(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48de20  FUN_0048de20  (8 байт)
void Unwind_0048de20(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48de28  FUN_0048de28  (8 байт)
void Unwind_0048de28(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48de40  FUN_0048de40  (11 байт)
void Unwind_0048de40(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48de60  FUN_0048de60  (8 байт)
void Unwind_0048de60(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48de68  FUN_0048de68  (8 байт)
void Unwind_0048de68(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48de70  FUN_0048de70  (23 байт)
void Unwind_0048de70(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x48dea0  FUN_0048dea0  (8 байт)
void Unwind_0048dea0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48dea8  FUN_0048dea8  (8 байт)
void Unwind_0048dea8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48deb0  FUN_0048deb0  (8 байт)
void Unwind_0048deb0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48deb8  FUN_0048deb8  (23 байт)
void Unwind_0048deb8(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x48dee0  FUN_0048dee0  (8 байт)
void Unwind_0048dee0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48dee8  FUN_0048dee8  (8 байт)
void Unwind_0048dee8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48df00  FUN_0048df00  (8 байт)
void Unwind_0048df00(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48df08  FUN_0048df08  (8 байт)
void Unwind_0048df08(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48df10  FUN_0048df10  (8 байт)
void Unwind_0048df10(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x48df18  FUN_0048df18  (8 байт)
void Unwind_0048df18(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x48df20  FUN_0048df20  (8 байт)
void Unwind_0048df20(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48df28  FUN_0048df28  (8 байт)
void Unwind_0048df28(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x48df30  FUN_0048df30  (8 байт)
void Unwind_0048df30(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48df38  FUN_0048df38  (8 байт)
void Unwind_0048df38(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48df40  FUN_0048df40  (8 байт)
void Unwind_0048df40(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48df48  FUN_0048df48  (8 байт)
void Unwind_0048df48(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48df50  FUN_0048df50  (8 байт)
void Unwind_0048df50(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48df58  FUN_0048df58  (8 байт)
void Unwind_0048df58(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48df60  FUN_0048df60  (8 байт)
void Unwind_0048df60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48df68  FUN_0048df68  (8 байт)
void Unwind_0048df68(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48df70  FUN_0048df70  (8 байт)
void Unwind_0048df70(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48df78  FUN_0048df78  (8 байт)
void Unwind_0048df78(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48df80  FUN_0048df80  (8 байт)
void Unwind_0048df80(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48df88  FUN_0048df88  (8 байт)
void Unwind_0048df88(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48df90  FUN_0048df90  (8 байт)
void Unwind_0048df90(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48df98  FUN_0048df98  (8 байт)
void Unwind_0048df98(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48dfa0  FUN_0048dfa0  (8 байт)
void Unwind_0048dfa0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48dfa8  FUN_0048dfa8  (8 байт)
void Unwind_0048dfa8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48dfb0  FUN_0048dfb0  (8 байт)
void Unwind_0048dfb0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48dfb8  FUN_0048dfb8  (8 байт)
void Unwind_0048dfb8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48dfc0  FUN_0048dfc0  (8 байт)
void Unwind_0048dfc0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48dfc8  FUN_0048dfc8  (8 байт)
void Unwind_0048dfc8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48dfd0  FUN_0048dfd0  (8 байт)
void Unwind_0048dfd0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48dfd8  FUN_0048dfd8  (8 байт)
void Unwind_0048dfd8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48dfe0  FUN_0048dfe0  (8 байт)
void Unwind_0048dfe0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48dfe8  FUN_0048dfe8  (8 байт)
void Unwind_0048dfe8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48dff0  FUN_0048dff0  (8 байт)
void Unwind_0048dff0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48dff8  FUN_0048dff8  (8 байт)
void Unwind_0048dff8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e010  FUN_0048e010  (8 байт)
void Unwind_0048e010(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48e018  FUN_0048e018  (23 байт)
void Unwind_0048e018(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x48e040  FUN_0048e040  (11 байт)
void Unwind_0048e040(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x48e060  FUN_0048e060  (8 байт)
void Unwind_0048e060(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48e068  FUN_0048e068  (8 байт)
void Unwind_0048e068(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48e070  FUN_0048e070  (11 байт)
void Unwind_0048e070(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x48e07b  FUN_0048e07b  (11 байт)
void Unwind_0048e07b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x18));
  return;
}

// ===== 0x48e090  FUN_0048e090  (8 байт)
void Unwind_0048e090(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48e098  FUN_0048e098  (8 байт)
void Unwind_0048e098(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48e0a0  FUN_0048e0a0  (8 байт)
void Unwind_0048e0a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e0a8  FUN_0048e0a8  (8 байт)
void Unwind_0048e0a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48e0b0  FUN_0048e0b0  (8 байт)
void Unwind_0048e0b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e0b8  FUN_0048e0b8  (8 байт)
void Unwind_0048e0b8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48e0c0  FUN_0048e0c0  (8 байт)
void Unwind_0048e0c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e0e0  FUN_0048e0e0  (11 байт)
void Unwind_0048e0e0(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48e100  FUN_0048e100  (8 байт)
void Unwind_0048e100(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x48e108  FUN_0048e108  (8 байт)
void Unwind_0048e108(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48e110  FUN_0048e110  (8 байт)
void Unwind_0048e110(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48e118  FUN_0048e118  (23 байт)
void Unwind_0048e118(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x48e140  FUN_0048e140  (11 байт)
void Unwind_0048e140(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x48e14b  FUN_0048e14b  (11 байт)
void Unwind_0048e14b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 8));
  return;
}

// ===== 0x48e160  FUN_0048e160  (17 байт)
void Unwind_0048e160(void)

{
  FUN_00416610();
  return;
}

// ===== 0x48e180  FUN_0048e180  (8 байт)
void Unwind_0048e180(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48e1a0  FUN_0048e1a0  (8 байт)
void Unwind_0048e1a0(void)

{
  int unaff_EBP;
  
  FUN_00404350(unaff_EBP + -0x50);
  return;
}

// ===== 0x48e1c0  FUN_0048e1c0  (8 байт)
void Unwind_0048e1c0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48e1c8  FUN_0048e1c8  (11 байт)
void Unwind_0048e1c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x48e1d3  FUN_0048e1d3  (11 байт)
void Unwind_0048e1d3(void)

{
  int unaff_EBP;
  
  FUN_004461f0((void *)(*(int *)(unaff_EBP + -0x10) + 8));
  return;
}

// ===== 0x48e1f0  FUN_0048e1f0  (8 байт)
void Unwind_0048e1f0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48e1f8  FUN_0048e1f8  (8 байт)
void Unwind_0048e1f8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48e200  FUN_0048e200  (8 байт)
void Unwind_0048e200(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48e208  FUN_0048e208  (8 байт)
void Unwind_0048e208(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48e210  FUN_0048e210  (8 байт)
void Unwind_0048e210(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48e230  FUN_0048e230  (8 байт)
void Unwind_0048e230(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48e238  FUN_0048e238  (8 байт)
void Unwind_0048e238(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e240  FUN_0048e240  (23 байт)
void Unwind_0048e240(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80((int *)(unaff_EBP + -0x18));
    return;
  }
  return;
}

// ===== 0x48e257  FUN_0048e257  (23 байт)
void Unwind_0048e257(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 2) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x48e280  FUN_0048e280  (8 байт)
void Unwind_0048e280(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48e288  FUN_0048e288  (8 байт)
void Unwind_0048e288(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48e290  FUN_0048e290  (8 байт)
void Unwind_0048e290(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48e2b0  FUN_0048e2b0  (8 байт)
void Unwind_0048e2b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48e2b8  FUN_0048e2b8  (8 байт)
void Unwind_0048e2b8(void)

{
  int unaff_EBP;
  
  FUN_004418f0(*(int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48e2d0  FUN_0048e2d0  (11 байт)
void Unwind_0048e2d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x48e2db  FUN_0048e2db  (11 байт)
void Unwind_0048e2db(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 8));
  return;
}

// ===== 0x48e2e6  FUN_0048e2e6  (11 байт)
void Unwind_0048e2e6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x48e2f1  FUN_0048e2f1  (11 байт)
void Unwind_0048e2f1(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x10));
  return;
}

// ===== 0x48e2fc  FUN_0048e2fc  (11 байт)
void Unwind_0048e2fc(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x14));
  return;
}

// ===== 0x48e307  FUN_0048e307  (11 байт)
void Unwind_0048e307(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x18));
  return;
}

// ===== 0x48e312  FUN_0048e312  (11 байт)
void Unwind_0048e312(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x1c));
  return;
}

// ===== 0x48e330  FUN_0048e330  (11 байт)
void Unwind_0048e330(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 8));
  return;
}

// ===== 0x48e350  FUN_0048e350  (11 байт)
void Unwind_0048e350(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x48e370  FUN_0048e370  (11 байт)
void Unwind_0048e370(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x48e37b  FUN_0048e37b  (11 байт)
void Unwind_0048e37b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 8));
  return;
}

// ===== 0x48e390  FUN_0048e390  (8 байт)
void Unwind_0048e390(void)

{
  int unaff_EBP;
  
  FUN_0044c300(*(int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48e3b0  FUN_0048e3b0  (8 байт)
void Unwind_0048e3b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48e3d0  FUN_0048e3d0  (23 байт)
void Unwind_0048e3d0(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x10) & 1) != 0) {
    FUN_0044bb80((int *)(unaff_EBP + 8));
    return;
  }
  return;
}

// ===== 0x48e3e7  FUN_0048e3e7  (23 байт)
void Unwind_0048e3e7(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x10) & 2) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x48e410  FUN_0048e410  (17 байт)
void Unwind_0048e410(void)

{
  FUN_00416610();
  return;
}

// ===== 0x48e430  FUN_0048e430  (8 байт)
void Unwind_0048e430(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48e438  FUN_0048e438  (8 байт)
void Unwind_0048e438(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e440  FUN_0048e440  (8 байт)
void Unwind_0048e440(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48e448  FUN_0048e448  (8 байт)
void Unwind_0048e448(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e450  FUN_0048e450  (8 байт)
void Unwind_0048e450(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e470  FUN_0048e470  (8 байт)
void Unwind_0048e470(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48e478  FUN_0048e478  (8 байт)
void Unwind_0048e478(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e480  FUN_0048e480  (8 байт)
void Unwind_0048e480(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48e488  FUN_0048e488  (8 байт)
void Unwind_0048e488(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48e490  FUN_0048e490  (8 байт)
void Unwind_0048e490(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e498  FUN_0048e498  (8 байт)
void Unwind_0048e498(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e4a0  FUN_0048e4a0  (8 байт)
void Unwind_0048e4a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e4a8  FUN_0048e4a8  (8 байт)
void Unwind_0048e4a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e4c0  FUN_0048e4c0  (8 байт)
void Unwind_0048e4c0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48e4c8  FUN_0048e4c8  (8 байт)
void Unwind_0048e4c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48e4d0  FUN_0048e4d0  (8 байт)
void Unwind_0048e4d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48e4d8  FUN_0048e4d8  (8 байт)
void Unwind_0048e4d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48e4e0  FUN_0048e4e0  (8 байт)
void Unwind_0048e4e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48e500  FUN_0048e500  (8 байт)
void Unwind_0048e500(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48e508  FUN_0048e508  (8 байт)
void Unwind_0048e508(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e510  FUN_0048e510  (8 байт)
void Unwind_0048e510(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48e518  FUN_0048e518  (8 байт)
void Unwind_0048e518(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e520  FUN_0048e520  (8 байт)
void Unwind_0048e520(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e528  FUN_0048e528  (8 байт)
void Unwind_0048e528(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e530  FUN_0048e530  (8 байт)
void Unwind_0048e530(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e550  FUN_0048e550  (8 байт)
void Unwind_0048e550(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48e558  FUN_0048e558  (8 байт)
void Unwind_0048e558(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e560  FUN_0048e560  (8 байт)
void Unwind_0048e560(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48e568  FUN_0048e568  (8 байт)
void Unwind_0048e568(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e570  FUN_0048e570  (8 байт)
void Unwind_0048e570(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e578  FUN_0048e578  (8 байт)
void Unwind_0048e578(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e580  FUN_0048e580  (8 байт)
void Unwind_0048e580(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e588  FUN_0048e588  (8 байт)
void Unwind_0048e588(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e590  FUN_0048e590  (8 байт)
void Unwind_0048e590(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e598  FUN_0048e598  (8 байт)
void Unwind_0048e598(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e5a0  FUN_0048e5a0  (8 байт)
void Unwind_0048e5a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e5c0  FUN_0048e5c0  (8 байт)
void Unwind_0048e5c0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48e5c8  FUN_0048e5c8  (8 байт)
void Unwind_0048e5c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48e5d0  FUN_0048e5d0  (8 байт)
void Unwind_0048e5d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48e5d8  FUN_0048e5d8  (8 байт)
void Unwind_0048e5d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48e5f0  FUN_0048e5f0  (8 байт)
void Unwind_0048e5f0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48e5f8  FUN_0048e5f8  (8 байт)
void Unwind_0048e5f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48e600  FUN_0048e600  (8 байт)
void Unwind_0048e600(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48e608  FUN_0048e608  (8 байт)
void Unwind_0048e608(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48e610  FUN_0048e610  (8 байт)
void Unwind_0048e610(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48e630  FUN_0048e630  (8 байт)
void Unwind_0048e630(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48e638  FUN_0048e638  (8 байт)
void Unwind_0048e638(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e640  FUN_0048e640  (8 байт)
void Unwind_0048e640(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48e648  FUN_0048e648  (8 байт)
void Unwind_0048e648(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e650  FUN_0048e650  (8 байт)
void Unwind_0048e650(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e658  FUN_0048e658  (8 байт)
void Unwind_0048e658(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e660  FUN_0048e660  (8 байт)
void Unwind_0048e660(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48e668  FUN_0048e668  (8 байт)
void Unwind_0048e668(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e670  FUN_0048e670  (8 байт)
void Unwind_0048e670(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48e678  FUN_0048e678  (8 байт)
void Unwind_0048e678(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e680  FUN_0048e680  (8 байт)
void Unwind_0048e680(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e6a0  FUN_0048e6a0  (8 байт)
void Unwind_0048e6a0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48e6a8  FUN_0048e6a8  (8 байт)
void Unwind_0048e6a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e6b0  FUN_0048e6b0  (8 байт)
void Unwind_0048e6b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48e6b8  FUN_0048e6b8  (8 байт)
void Unwind_0048e6b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e6c0  FUN_0048e6c0  (8 байт)
void Unwind_0048e6c0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48e6c8  FUN_0048e6c8  (8 байт)
void Unwind_0048e6c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e6e0  FUN_0048e6e0  (8 байт)
void Unwind_0048e6e0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48e6e8  FUN_0048e6e8  (8 байт)
void Unwind_0048e6e8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e6f0  FUN_0048e6f0  (8 байт)
void Unwind_0048e6f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48e6f8  FUN_0048e6f8  (8 байт)
void Unwind_0048e6f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e700  FUN_0048e700  (8 байт)
void Unwind_0048e700(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e708  FUN_0048e708  (8 байт)
void Unwind_0048e708(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48e710  FUN_0048e710  (8 байт)
void Unwind_0048e710(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e718  FUN_0048e718  (8 байт)
void Unwind_0048e718(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e720  FUN_0048e720  (8 байт)
void Unwind_0048e720(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e740  FUN_0048e740  (8 байт)
void Unwind_0048e740(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48e748  FUN_0048e748  (8 байт)
void Unwind_0048e748(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e750  FUN_0048e750  (8 байт)
void Unwind_0048e750(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48e758  FUN_0048e758  (8 байт)
void Unwind_0048e758(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48e760  FUN_0048e760  (8 байт)
void Unwind_0048e760(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e780  FUN_0048e780  (8 байт)
void Unwind_0048e780(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48e788  FUN_0048e788  (8 байт)
void Unwind_0048e788(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48e790  FUN_0048e790  (8 байт)
void Unwind_0048e790(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48e7b0  FUN_0048e7b0  (8 байт)
void Unwind_0048e7b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48e7b8  FUN_0048e7b8  (8 байт)
void Unwind_0048e7b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e7c0  FUN_0048e7c0  (8 байт)
void Unwind_0048e7c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48e7c8  FUN_0048e7c8  (8 байт)
void Unwind_0048e7c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e7d0  FUN_0048e7d0  (8 байт)
void Unwind_0048e7d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48e7d8  FUN_0048e7d8  (8 байт)
void Unwind_0048e7d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e7e0  FUN_0048e7e0  (8 байт)
void Unwind_0048e7e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e800  FUN_0048e800  (8 байт)
void Unwind_0048e800(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48e808  FUN_0048e808  (8 байт)
void Unwind_0048e808(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e810  FUN_0048e810  (8 байт)
void Unwind_0048e810(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48e818  FUN_0048e818  (8 байт)
void Unwind_0048e818(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e820  FUN_0048e820  (8 байт)
void Unwind_0048e820(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e828  FUN_0048e828  (8 байт)
void Unwind_0048e828(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48e830  FUN_0048e830  (8 байт)
void Unwind_0048e830(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e838  FUN_0048e838  (8 байт)
void Unwind_0048e838(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48e840  FUN_0048e840  (8 байт)
void Unwind_0048e840(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e848  FUN_0048e848  (8 байт)
void Unwind_0048e848(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e860  FUN_0048e860  (8 байт)
void Unwind_0048e860(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48e868  FUN_0048e868  (8 байт)
void Unwind_0048e868(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e870  FUN_0048e870  (8 байт)
void Unwind_0048e870(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48e878  FUN_0048e878  (8 байт)
void Unwind_0048e878(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e880  FUN_0048e880  (8 байт)
void Unwind_0048e880(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e888  FUN_0048e888  (8 байт)
void Unwind_0048e888(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e8a0  FUN_0048e8a0  (17 байт)
void Unwind_0048e8a0(void)

{
  FUN_00416610();
  return;
}

// ===== 0x48e8c0  FUN_0048e8c0  (8 байт)
void Unwind_0048e8c0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48e8c8  FUN_0048e8c8  (8 байт)
void Unwind_0048e8c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e8d0  FUN_0048e8d0  (8 байт)
void Unwind_0048e8d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48e8d8  FUN_0048e8d8  (8 байт)
void Unwind_0048e8d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e8e0  FUN_0048e8e0  (8 байт)
void Unwind_0048e8e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e8e8  FUN_0048e8e8  (8 байт)
void Unwind_0048e8e8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e8f0  FUN_0048e8f0  (8 байт)
void Unwind_0048e8f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e8f8  FUN_0048e8f8  (8 байт)
void Unwind_0048e8f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48e910  FUN_0048e910  (8 байт)
void Unwind_0048e910(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x48e930  FUN_0048e930  (8 байт)
void Unwind_0048e930(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48e938  FUN_0048e938  (8 байт)
void Unwind_0048e938(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48e940  FUN_0048e940  (8 байт)
void Unwind_0048e940(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48e948  FUN_0048e948  (8 байт)
void Unwind_0048e948(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48e960  FUN_0048e960  (8 байт)
void Unwind_0048e960(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48e968  FUN_0048e968  (8 байт)
void Unwind_0048e968(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48e970  FUN_0048e970  (8 байт)
void Unwind_0048e970(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48e978  FUN_0048e978  (8 байт)
void Unwind_0048e978(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48e990  FUN_0048e990  (11 байт)
void Unwind_0048e990(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x48e9b0  FUN_0048e9b0  (8 байт)
void Unwind_0048e9b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x48e9b8  FUN_0048e9b8  (8 байт)
void Unwind_0048e9b8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48e9c0  FUN_0048e9c0  (8 байт)
void Unwind_0048e9c0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48e9c8  FUN_0048e9c8  (8 байт)
void Unwind_0048e9c8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48e9d0  FUN_0048e9d0  (8 байт)
void Unwind_0048e9d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48e9d8  FUN_0048e9d8  (8 байт)
void Unwind_0048e9d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48e9e0  FUN_0048e9e0  (8 байт)
void Unwind_0048e9e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48e9e8  FUN_0048e9e8  (8 байт)
void Unwind_0048e9e8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48e9f0  FUN_0048e9f0  (8 байт)
void Unwind_0048e9f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48e9f8  FUN_0048e9f8  (8 байт)
void Unwind_0048e9f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x48ea00  FUN_0048ea00  (8 байт)
void Unwind_0048ea00(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48ea08  FUN_0048ea08  (8 байт)
void Unwind_0048ea08(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48ea20  FUN_0048ea20  (8 байт)
void Unwind_0048ea20(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x48ea28  FUN_0048ea28  (8 байт)
void Unwind_0048ea28(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48ea30  FUN_0048ea30  (8 байт)
void Unwind_0048ea30(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48ea38  FUN_0048ea38  (8 байт)
void Unwind_0048ea38(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48ea50  FUN_0048ea50  (8 байт)
void Unwind_0048ea50(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48ea58  FUN_0048ea58  (8 байт)
void Unwind_0048ea58(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48ea60  FUN_0048ea60  (8 байт)
void Unwind_0048ea60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48ea68  FUN_0048ea68  (8 байт)
void Unwind_0048ea68(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48ea70  FUN_0048ea70  (8 байт)
void Unwind_0048ea70(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48ea78  FUN_0048ea78  (8 байт)
void Unwind_0048ea78(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48ea80  FUN_0048ea80  (8 байт)
void Unwind_0048ea80(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48ea88  FUN_0048ea88  (8 байт)
void Unwind_0048ea88(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48ea90  FUN_0048ea90  (8 байт)
void Unwind_0048ea90(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48ea98  FUN_0048ea98  (8 байт)
void Unwind_0048ea98(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48eaa0  FUN_0048eaa0  (8 байт)
void Unwind_0048eaa0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48eaa8  FUN_0048eaa8  (8 байт)
void Unwind_0048eaa8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48eac0  FUN_0048eac0  (11 байт)
void Unwind_0048eac0(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48eae0  FUN_0048eae0  (8 байт)
void Unwind_0048eae0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48eae8  FUN_0048eae8  (8 байт)
void Unwind_0048eae8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48eaf0  FUN_0048eaf0  (11 байт)
void Unwind_0048eaf0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x164));
  return;
}

// ===== 0x48eafb  FUN_0048eafb  (11 байт)
void Unwind_0048eafb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x160));
  return;
}

// ===== 0x48eb06  FUN_0048eb06  (11 байт)
void Unwind_0048eb06(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xbc));
  return;
}

// ===== 0x48eb11  FUN_0048eb11  (8 байт)
void Unwind_0048eb11(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48eb19  FUN_0048eb19  (8 байт)
void Unwind_0048eb19(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48eb21  FUN_0048eb21  (11 байт)
void Unwind_0048eb21(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14c));
  return;
}

// ===== 0x48eb2c  FUN_0048eb2c  (11 байт)
void Unwind_0048eb2c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xac));
  return;
}

// ===== 0x48eb37  FUN_0048eb37  (11 байт)
void Unwind_0048eb37(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x144));
  return;
}

// ===== 0x48eb42  FUN_0048eb42  (8 байт)
void Unwind_0048eb42(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x5c));
  return;
}

// ===== 0x48eb4a  FUN_0048eb4a  (11 байт)
void Unwind_0048eb4a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x13c));
  return;
}

// ===== 0x48eb55  FUN_0048eb55  (11 байт)
void Unwind_0048eb55(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa4));
  return;
}

// ===== 0x48eb60  FUN_0048eb60  (11 байт)
void Unwind_0048eb60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x134));
  return;
}

// ===== 0x48eb6b  FUN_0048eb6b  (8 байт)
void Unwind_0048eb6b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x48eb73  FUN_0048eb73  (11 байт)
void Unwind_0048eb73(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -300));
  return;
}

// ===== 0x48eb7e  FUN_0048eb7e  (11 байт)
void Unwind_0048eb7e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x9c));
  return;
}

// ===== 0x48eb89  FUN_0048eb89  (11 байт)
void Unwind_0048eb89(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x124));
  return;
}

// ===== 0x48eb94  FUN_0048eb94  (8 байт)
void Unwind_0048eb94(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x54));
  return;
}

// ===== 0x48eb9c  FUN_0048eb9c  (11 байт)
void Unwind_0048eb9c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x11c));
  return;
}

// ===== 0x48eba7  FUN_0048eba7  (11 байт)
void Unwind_0048eba7(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x94));
  return;
}

// ===== 0x48ebb2  FUN_0048ebb2  (11 байт)
void Unwind_0048ebb2(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x114));
  return;
}

// ===== 0x48ebbd  FUN_0048ebbd  (8 байт)
void Unwind_0048ebbd(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48ebc5  FUN_0048ebc5  (11 байт)
void Unwind_0048ebc5(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10c));
  return;
}

// ===== 0x48ebd0  FUN_0048ebd0  (11 байт)
void Unwind_0048ebd0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x8c));
  return;
}

// ===== 0x48ebdb  FUN_0048ebdb  (11 байт)
void Unwind_0048ebdb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x104));
  return;
}

// ===== 0x48ebe6  FUN_0048ebe6  (8 байт)
void Unwind_0048ebe6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x48ebee  FUN_0048ebee  (11 байт)
void Unwind_0048ebee(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xfc));
  return;
}

// ===== 0x48ebf9  FUN_0048ebf9  (11 байт)
void Unwind_0048ebf9(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x84));
  return;
}

// ===== 0x48ec04  FUN_0048ec04  (11 байт)
void Unwind_0048ec04(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xf4));
  return;
}

// ===== 0x48ec0f  FUN_0048ec0f  (8 байт)
void Unwind_0048ec0f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48ec17  FUN_0048ec17  (11 байт)
void Unwind_0048ec17(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xec));
  return;
}

// ===== 0x48ec22  FUN_0048ec22  (8 байт)
void Unwind_0048ec22(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x7c));
  return;
}

// ===== 0x48ec2a  FUN_0048ec2a  (11 байт)
void Unwind_0048ec2a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xe4));
  return;
}

// ===== 0x48ec35  FUN_0048ec35  (8 байт)
void Unwind_0048ec35(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x48ec3d  FUN_0048ec3d  (11 байт)
void Unwind_0048ec3d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xdc));
  return;
}

// ===== 0x48ec48  FUN_0048ec48  (8 байт)
void Unwind_0048ec48(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x74));
  return;
}

// ===== 0x48ec50  FUN_0048ec50  (11 байт)
void Unwind_0048ec50(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xd4));
  return;
}

// ===== 0x48ec5b  FUN_0048ec5b  (8 байт)
void Unwind_0048ec5b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48ec63  FUN_0048ec63  (11 байт)
void Unwind_0048ec63(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xcc));
  return;
}

// ===== 0x48ec6e  FUN_0048ec6e  (8 байт)
void Unwind_0048ec6e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x6c));
  return;
}

// ===== 0x48ec76  FUN_0048ec76  (11 байт)
void Unwind_0048ec76(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xc4));
  return;
}

// ===== 0x48ec81  FUN_0048ec81  (8 байт)
void Unwind_0048ec81(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x48ec89  FUN_0048ec89  (11 байт)
void Unwind_0048ec89(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x154));
  return;
}

// ===== 0x48ec94  FUN_0048ec94  (8 байт)
void Unwind_0048ec94(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -100));
  return;
}

// ===== 0x48ec9c  FUN_0048ec9c  (11 байт)
void Unwind_0048ec9c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x150));
  return;
}

// ===== 0x48eca7  FUN_0048eca7  (8 байт)
void Unwind_0048eca7(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48ecaf  FUN_0048ecaf  (11 байт)
void Unwind_0048ecaf(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x148));
  return;
}

// ===== 0x48ecba  FUN_0048ecba  (11 байт)
void Unwind_0048ecba(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x140));
  return;
}

// ===== 0x48ecc5  FUN_0048ecc5  (11 байт)
void Unwind_0048ecc5(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x138));
  return;
}

// ===== 0x48ecd0  FUN_0048ecd0  (11 байт)
void Unwind_0048ecd0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x130));
  return;
}

// ===== 0x48ecdb  FUN_0048ecdb  (11 байт)
void Unwind_0048ecdb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x128));
  return;
}

// ===== 0x48ece6  FUN_0048ece6  (11 байт)
void Unwind_0048ece6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x120));
  return;
}

// ===== 0x48ecf1  FUN_0048ecf1  (11 байт)
void Unwind_0048ecf1(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x118));
  return;
}

// ===== 0x48ecfc  FUN_0048ecfc  (11 байт)
void Unwind_0048ecfc(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x110));
  return;
}

// ===== 0x48ed07  FUN_0048ed07  (11 байт)
void Unwind_0048ed07(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x108));
  return;
}

// ===== 0x48ed12  FUN_0048ed12  (11 байт)
void Unwind_0048ed12(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x100));
  return;
}

// ===== 0x48ed1d  FUN_0048ed1d  (11 байт)
void Unwind_0048ed1d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xf8));
  return;
}

// ===== 0x48ed28  FUN_0048ed28  (11 байт)
void Unwind_0048ed28(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xf0));
  return;
}

// ===== 0x48ed33  FUN_0048ed33  (11 байт)
void Unwind_0048ed33(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xe8));
  return;
}

// ===== 0x48ed3e  FUN_0048ed3e  (11 байт)
void Unwind_0048ed3e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xe0));
  return;
}

// ===== 0x48ed49  FUN_0048ed49  (11 байт)
void Unwind_0048ed49(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xd8));
  return;
}

// ===== 0x48ed54  FUN_0048ed54  (11 байт)
void Unwind_0048ed54(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xd0));
  return;
}

// ===== 0x48ed5f  FUN_0048ed5f  (11 байт)
void Unwind_0048ed5f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -200));
  return;
}

// ===== 0x48ed6a  FUN_0048ed6a  (11 байт)
void Unwind_0048ed6a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xc0));
  return;
}

// ===== 0x48ed75  FUN_0048ed75  (11 байт)
void Unwind_0048ed75(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb8));
  return;
}

// ===== 0x48ed80  FUN_0048ed80  (11 байт)
void Unwind_0048ed80(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb0));
  return;
}

// ===== 0x48ed8b  FUN_0048ed8b  (11 байт)
void Unwind_0048ed8b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa8));
  return;
}

// ===== 0x48ed96  FUN_0048ed96  (11 байт)
void Unwind_0048ed96(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa0));
  return;
}

// ===== 0x48eda1  FUN_0048eda1  (11 байт)
void Unwind_0048eda1(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x98));
  return;
}

// ===== 0x48edac  FUN_0048edac  (11 байт)
void Unwind_0048edac(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x90));
  return;
}

// ===== 0x48edb7  FUN_0048edb7  (11 байт)
void Unwind_0048edb7(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x88));
  return;
}

// ===== 0x48edc2  FUN_0048edc2  (11 байт)
void Unwind_0048edc2(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x16c));
  return;
}

// ===== 0x48edcd  FUN_0048edcd  (8 байт)
void Unwind_0048edcd(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x80));
  return;
}

// ===== 0x48edd5  FUN_0048edd5  (8 байт)
void Unwind_0048edd5(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x78));
  return;
}

// ===== 0x48eddd  FUN_0048eddd  (8 байт)
void Unwind_0048eddd(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x70));
  return;
}

// ===== 0x48ede5  FUN_0048ede5  (8 байт)
void Unwind_0048ede5(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x68));
  return;
}

// ===== 0x48eded  FUN_0048eded  (8 байт)
void Unwind_0048eded(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x60));
  return;
}

// ===== 0x48edf5  FUN_0048edf5  (8 байт)
void Unwind_0048edf5(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x58));
  return;
}

// ===== 0x48edfd  FUN_0048edfd  (8 байт)
void Unwind_0048edfd(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x50));
  return;
}

// ===== 0x48ee05  FUN_0048ee05  (8 байт)
void Unwind_0048ee05(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x48ee0d  FUN_0048ee0d  (8 байт)
void Unwind_0048ee0d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x48ee15  FUN_0048ee15  (8 байт)
void Unwind_0048ee15(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x48ee1d  FUN_0048ee1d  (8 байт)
void Unwind_0048ee1d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x48ee25  FUN_0048ee25  (8 байт)
void Unwind_0048ee25(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48ee2d  FUN_0048ee2d  (8 байт)
void Unwind_0048ee2d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48ee35  FUN_0048ee35  (11 байт)
void Unwind_0048ee35(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x168));
  return;
}

// ===== 0x48ee40  FUN_0048ee40  (11 байт)
void Unwind_0048ee40(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x15c));
  return;
}

// ===== 0x48ee60  FUN_0048ee60  (8 байт)
void Unwind_0048ee60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48ee68  FUN_0048ee68  (23 байт)
void Unwind_0048ee68(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x48ee90  FUN_0048ee90  (8 байт)
void Unwind_0048ee90(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48ee98  FUN_0048ee98  (8 байт)
void Unwind_0048ee98(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48eea0  FUN_0048eea0  (23 байт)
void Unwind_0048eea0(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x48eed0  FUN_0048eed0  (8 байт)
void Unwind_0048eed0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x48eed8  FUN_0048eed8  (8 байт)
void Unwind_0048eed8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48eee0  FUN_0048eee0  (8 байт)
void Unwind_0048eee0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48eee8  FUN_0048eee8  (8 байт)
void Unwind_0048eee8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48eef0  FUN_0048eef0  (8 байт)
void Unwind_0048eef0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48eef8  FUN_0048eef8  (8 байт)
void Unwind_0048eef8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48ef00  FUN_0048ef00  (8 байт)
void Unwind_0048ef00(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48ef08  FUN_0048ef08  (8 байт)
void Unwind_0048ef08(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48ef10  FUN_0048ef10  (8 байт)
void Unwind_0048ef10(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48ef18  FUN_0048ef18  (8 байт)
void Unwind_0048ef18(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x48ef20  FUN_0048ef20  (8 байт)
void Unwind_0048ef20(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48ef28  FUN_0048ef28  (8 байт)
void Unwind_0048ef28(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48ef30  FUN_0048ef30  (8 байт)
void Unwind_0048ef30(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x48ef38  FUN_0048ef38  (8 байт)
void Unwind_0048ef38(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x48ef40  FUN_0048ef40  (8 байт)
void Unwind_0048ef40(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x48ef48  FUN_0048ef48  (8 байт)
void Unwind_0048ef48(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x48ef50  FUN_0048ef50  (8 байт)
void Unwind_0048ef50(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x48ef58  FUN_0048ef58  (8 байт)
void Unwind_0048ef58(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x48ef70  FUN_0048ef70  (8 байт)
void Unwind_0048ef70(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x48ef78  FUN_0048ef78  (8 байт)
void Unwind_0048ef78(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48ef80  FUN_0048ef80  (8 байт)
void Unwind_0048ef80(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48ef88  FUN_0048ef88  (8 байт)
void Unwind_0048ef88(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48efa0  FUN_0048efa0  (8 байт)
void Unwind_0048efa0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48efa8  FUN_0048efa8  (8 байт)
void Unwind_0048efa8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48efb0  FUN_0048efb0  (8 байт)
void Unwind_0048efb0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48efb8  FUN_0048efb8  (8 байт)
void Unwind_0048efb8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48efc0  FUN_0048efc0  (8 байт)
void Unwind_0048efc0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48efc8  FUN_0048efc8  (8 байт)
void Unwind_0048efc8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48efd0  FUN_0048efd0  (8 байт)
void Unwind_0048efd0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48efd8  FUN_0048efd8  (8 байт)
void Unwind_0048efd8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48efe0  FUN_0048efe0  (8 байт)
void Unwind_0048efe0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x48efe8  FUN_0048efe8  (8 байт)
void Unwind_0048efe8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48eff0  FUN_0048eff0  (8 байт)
void Unwind_0048eff0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48eff8  FUN_0048eff8  (8 байт)
void Unwind_0048eff8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48f000  FUN_0048f000  (8 байт)
void Unwind_0048f000(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48f008  FUN_0048f008  (8 байт)
void Unwind_0048f008(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48f010  FUN_0048f010  (8 байт)
void Unwind_0048f010(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48f018  FUN_0048f018  (8 байт)
void Unwind_0048f018(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48f020  FUN_0048f020  (8 байт)
void Unwind_0048f020(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48f040  FUN_0048f040  (8 байт)
void Unwind_0048f040(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48f048  FUN_0048f048  (8 байт)
void Unwind_0048f048(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48f050  FUN_0048f050  (11 байт)
void Unwind_0048f050(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x13c));
  return;
}

// ===== 0x48f05b  FUN_0048f05b  (11 байт)
void Unwind_0048f05b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x144));
  return;
}

// ===== 0x48f066  FUN_0048f066  (8 байт)
void Unwind_0048f066(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x5c));
  return;
}

// ===== 0x48f06e  FUN_0048f06e  (11 байт)
void Unwind_0048f06e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x140));
  return;
}

// ===== 0x48f079  FUN_0048f079  (8 байт)
void Unwind_0048f079(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48f081  FUN_0048f081  (8 байт)
void Unwind_0048f081(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48f089  FUN_0048f089  (11 байт)
void Unwind_0048f089(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -300));
  return;
}

// ===== 0x48f094  FUN_0048f094  (11 байт)
void Unwind_0048f094(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x9c));
  return;
}

// ===== 0x48f09f  FUN_0048f09f  (11 байт)
void Unwind_0048f09f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x124));
  return;
}

// ===== 0x48f0aa  FUN_0048f0aa  (8 байт)
void Unwind_0048f0aa(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x54));
  return;
}

// ===== 0x48f0b2  FUN_0048f0b2  (11 байт)
void Unwind_0048f0b2(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x11c));
  return;
}

// ===== 0x48f0bd  FUN_0048f0bd  (11 байт)
void Unwind_0048f0bd(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x94));
  return;
}

// ===== 0x48f0c8  FUN_0048f0c8  (11 байт)
void Unwind_0048f0c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x114));
  return;
}

// ===== 0x48f0d3  FUN_0048f0d3  (11 байт)
void Unwind_0048f0d3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x140));
  return;
}

// ===== 0x48f0de  FUN_0048f0de  (8 байт)
void Unwind_0048f0de(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48f0e6  FUN_0048f0e6  (11 байт)
void Unwind_0048f0e6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10c));
  return;
}

// ===== 0x48f0f1  FUN_0048f0f1  (11 байт)
void Unwind_0048f0f1(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x8c));
  return;
}

// ===== 0x48f0fc  FUN_0048f0fc  (11 байт)
void Unwind_0048f0fc(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x104));
  return;
}

// ===== 0x48f107  FUN_0048f107  (8 байт)
void Unwind_0048f107(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x48f10f  FUN_0048f10f  (11 байт)
void Unwind_0048f10f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xfc));
  return;
}

// ===== 0x48f11a  FUN_0048f11a  (11 байт)
void Unwind_0048f11a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x84));
  return;
}

// ===== 0x48f125  FUN_0048f125  (11 байт)
void Unwind_0048f125(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xf4));
  return;
}

// ===== 0x48f130  FUN_0048f130  (8 байт)
void Unwind_0048f130(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48f138  FUN_0048f138  (11 байт)
void Unwind_0048f138(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xec));
  return;
}

// ===== 0x48f143  FUN_0048f143  (8 байт)
void Unwind_0048f143(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x7c));
  return;
}

// ===== 0x48f14b  FUN_0048f14b  (11 байт)
void Unwind_0048f14b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xe4));
  return;
}

// ===== 0x48f156  FUN_0048f156  (8 байт)
void Unwind_0048f156(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x48f15e  FUN_0048f15e  (11 байт)
void Unwind_0048f15e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xdc));
  return;
}

// ===== 0x48f169  FUN_0048f169  (8 байт)
void Unwind_0048f169(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x74));
  return;
}

// ===== 0x48f171  FUN_0048f171  (11 байт)
void Unwind_0048f171(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xd4));
  return;
}

// ===== 0x48f17c  FUN_0048f17c  (8 байт)
void Unwind_0048f17c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48f184  FUN_0048f184  (11 байт)
void Unwind_0048f184(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xcc));
  return;
}

// ===== 0x48f18f  FUN_0048f18f  (8 байт)
void Unwind_0048f18f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x6c));
  return;
}

// ===== 0x48f197  FUN_0048f197  (11 байт)
void Unwind_0048f197(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xc4));
  return;
}

// ===== 0x48f1a2  FUN_0048f1a2  (8 байт)
void Unwind_0048f1a2(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x48f1aa  FUN_0048f1aa  (11 байт)
void Unwind_0048f1aa(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xbc));
  return;
}

// ===== 0x48f1b5  FUN_0048f1b5  (8 байт)
void Unwind_0048f1b5(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -100));
  return;
}

// ===== 0x48f1bd  FUN_0048f1bd  (11 байт)
void Unwind_0048f1bd(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb4));
  return;
}

// ===== 0x48f1c8  FUN_0048f1c8  (8 байт)
void Unwind_0048f1c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48f1d0  FUN_0048f1d0  (11 байт)
void Unwind_0048f1d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xac));
  return;
}

// ===== 0x48f1db  FUN_0048f1db  (11 байт)
void Unwind_0048f1db(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x134));
  return;
}

// ===== 0x48f1e6  FUN_0048f1e6  (11 байт)
void Unwind_0048f1e6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa4));
  return;
}

// ===== 0x48f1f1  FUN_0048f1f1  (8 байт)
void Unwind_0048f1f1(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x48f1f9  FUN_0048f1f9  (11 байт)
void Unwind_0048f1f9(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x130));
  return;
}

// ===== 0x48f204  FUN_0048f204  (11 байт)
void Unwind_0048f204(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x128));
  return;
}

// ===== 0x48f20f  FUN_0048f20f  (11 байт)
void Unwind_0048f20f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x120));
  return;
}

// ===== 0x48f21a  FUN_0048f21a  (11 байт)
void Unwind_0048f21a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x118));
  return;
}

// ===== 0x48f225  FUN_0048f225  (11 байт)
void Unwind_0048f225(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x110));
  return;
}

// ===== 0x48f230  FUN_0048f230  (11 байт)
void Unwind_0048f230(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x108));
  return;
}

// ===== 0x48f23b  FUN_0048f23b  (11 байт)
void Unwind_0048f23b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x100));
  return;
}

// ===== 0x48f246  FUN_0048f246  (11 байт)
void Unwind_0048f246(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xf8));
  return;
}

// ===== 0x48f251  FUN_0048f251  (11 байт)
void Unwind_0048f251(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x148));
  return;
}

// ===== 0x48f25c  FUN_0048f25c  (11 байт)
void Unwind_0048f25c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xf0));
  return;
}

// ===== 0x48f267  FUN_0048f267  (11 байт)
void Unwind_0048f267(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xe8));
  return;
}

// ===== 0x48f272  FUN_0048f272  (11 байт)
void Unwind_0048f272(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xe0));
  return;
}

// ===== 0x48f27d  FUN_0048f27d  (11 байт)
void Unwind_0048f27d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xd8));
  return;
}

// ===== 0x48f288  FUN_0048f288  (11 байт)
void Unwind_0048f288(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xd0));
  return;
}

// ===== 0x48f293  FUN_0048f293  (11 байт)
void Unwind_0048f293(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -200));
  return;
}

// ===== 0x48f29e  FUN_0048f29e  (11 байт)
void Unwind_0048f29e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xc0));
  return;
}

// ===== 0x48f2a9  FUN_0048f2a9  (11 байт)
void Unwind_0048f2a9(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb8));
  return;
}

// ===== 0x48f2b4  FUN_0048f2b4  (11 байт)
void Unwind_0048f2b4(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb0));
  return;
}

// ===== 0x48f2bf  FUN_0048f2bf  (11 байт)
void Unwind_0048f2bf(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa8));
  return;
}

// ===== 0x48f2ca  FUN_0048f2ca  (11 байт)
void Unwind_0048f2ca(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa0));
  return;
}

// ===== 0x48f2d5  FUN_0048f2d5  (11 байт)
void Unwind_0048f2d5(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x98));
  return;
}

// ===== 0x48f2e0  FUN_0048f2e0  (11 байт)
void Unwind_0048f2e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x90));
  return;
}

// ===== 0x48f2eb  FUN_0048f2eb  (11 байт)
void Unwind_0048f2eb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x88));
  return;
}

// ===== 0x48f2f6  FUN_0048f2f6  (8 байт)
void Unwind_0048f2f6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x80));
  return;
}

// ===== 0x48f2fe  FUN_0048f2fe  (8 байт)
void Unwind_0048f2fe(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x78));
  return;
}

// ===== 0x48f306  FUN_0048f306  (8 байт)
void Unwind_0048f306(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x70));
  return;
}

// ===== 0x48f30e  FUN_0048f30e  (8 байт)
void Unwind_0048f30e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x68));
  return;
}

// ===== 0x48f316  FUN_0048f316  (8 байт)
void Unwind_0048f316(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x60));
  return;
}

// ===== 0x48f31e  FUN_0048f31e  (8 байт)
void Unwind_0048f31e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x58));
  return;
}

// ===== 0x48f326  FUN_0048f326  (8 байт)
void Unwind_0048f326(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x50));
  return;
}

// ===== 0x48f32e  FUN_0048f32e  (8 байт)
void Unwind_0048f32e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x48f336  FUN_0048f336  (8 байт)
void Unwind_0048f336(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x48f33e  FUN_0048f33e  (8 байт)
void Unwind_0048f33e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x48f346  FUN_0048f346  (8 байт)
void Unwind_0048f346(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x48f34e  FUN_0048f34e  (8 байт)
void Unwind_0048f34e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48f356  FUN_0048f356  (8 байт)
void Unwind_0048f356(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48f35e  FUN_0048f35e  (11 байт)
void Unwind_0048f35e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x138));
  return;
}

// ===== 0x48f380  FUN_0048f380  (8 байт)
void Unwind_0048f380(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48f388  FUN_0048f388  (23 байт)
void Unwind_0048f388(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x48f3b0  FUN_0048f3b0  (11 байт)
void Unwind_0048f3b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x48f3d0  FUN_0048f3d0  (8 байт)
void Unwind_0048f3d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x48f3d8  FUN_0048f3d8  (8 байт)
void Unwind_0048f3d8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48f3e0  FUN_0048f3e0  (8 байт)
void Unwind_0048f3e0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48f3e8  FUN_0048f3e8  (8 байт)
void Unwind_0048f3e8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48f3f0  FUN_0048f3f0  (8 байт)
void Unwind_0048f3f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48f3f8  FUN_0048f3f8  (8 байт)
void Unwind_0048f3f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48f400  FUN_0048f400  (8 байт)
void Unwind_0048f400(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48f408  FUN_0048f408  (8 байт)
void Unwind_0048f408(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48f410  FUN_0048f410  (8 байт)
void Unwind_0048f410(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48f418  FUN_0048f418  (8 байт)
void Unwind_0048f418(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x48f420  FUN_0048f420  (8 байт)
void Unwind_0048f420(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48f428  FUN_0048f428  (8 байт)
void Unwind_0048f428(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48f440  FUN_0048f440  (8 байт)
void Unwind_0048f440(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x48f448  FUN_0048f448  (8 байт)
void Unwind_0048f448(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48f450  FUN_0048f450  (8 байт)
void Unwind_0048f450(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48f458  FUN_0048f458  (8 байт)
void Unwind_0048f458(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48f470  FUN_0048f470  (8 байт)
void Unwind_0048f470(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48f478  FUN_0048f478  (8 байт)
void Unwind_0048f478(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48f480  FUN_0048f480  (8 байт)
void Unwind_0048f480(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48f488  FUN_0048f488  (8 байт)
void Unwind_0048f488(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48f490  FUN_0048f490  (8 байт)
void Unwind_0048f490(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48f498  FUN_0048f498  (8 байт)
void Unwind_0048f498(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48f4a0  FUN_0048f4a0  (8 байт)
void Unwind_0048f4a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48f4a8  FUN_0048f4a8  (8 байт)
void Unwind_0048f4a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48f4b0  FUN_0048f4b0  (8 байт)
void Unwind_0048f4b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x48f4b8  FUN_0048f4b8  (8 байт)
void Unwind_0048f4b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48f4c0  FUN_0048f4c0  (8 байт)
void Unwind_0048f4c0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48f4c8  FUN_0048f4c8  (8 байт)
void Unwind_0048f4c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48f4d0  FUN_0048f4d0  (8 байт)
void Unwind_0048f4d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48f4d8  FUN_0048f4d8  (8 байт)
void Unwind_0048f4d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48f4e0  FUN_0048f4e0  (8 байт)
void Unwind_0048f4e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48f4e8  FUN_0048f4e8  (8 байт)
void Unwind_0048f4e8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48f4f0  FUN_0048f4f0  (8 байт)
void Unwind_0048f4f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48f510  FUN_0048f510  (11 байт)
void Unwind_0048f510(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48f530  FUN_0048f530  (8 байт)
void Unwind_0048f530(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48f538  FUN_0048f538  (8 байт)
void Unwind_0048f538(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48f540  FUN_0048f540  (11 байт)
void Unwind_0048f540(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xe8));
  return;
}

// ===== 0x48f54b  FUN_0048f54b  (11 байт)
void Unwind_0048f54b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xe4));
  return;
}

// ===== 0x48f556  FUN_0048f556  (8 байт)
void Unwind_0048f556(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x7c));
  return;
}

// ===== 0x48f55e  FUN_0048f55e  (8 байт)
void Unwind_0048f55e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48f566  FUN_0048f566  (8 байт)
void Unwind_0048f566(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48f56e  FUN_0048f56e  (8 байт)
void Unwind_0048f56e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48f576  FUN_0048f576  (11 байт)
void Unwind_0048f576(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xcc));
  return;
}

// ===== 0x48f581  FUN_0048f581  (8 байт)
void Unwind_0048f581(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x6c));
  return;
}

// ===== 0x48f589  FUN_0048f589  (11 байт)
void Unwind_0048f589(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xc4));
  return;
}

// ===== 0x48f594  FUN_0048f594  (8 байт)
void Unwind_0048f594(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x48f59c  FUN_0048f59c  (11 байт)
void Unwind_0048f59c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xbc));
  return;
}

// ===== 0x48f5a7  FUN_0048f5a7  (8 байт)
void Unwind_0048f5a7(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -100));
  return;
}

// ===== 0x48f5af  FUN_0048f5af  (11 байт)
void Unwind_0048f5af(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xec));
  return;
}

// ===== 0x48f5ba  FUN_0048f5ba  (11 байт)
void Unwind_0048f5ba(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb4));
  return;
}

// ===== 0x48f5c5  FUN_0048f5c5  (8 байт)
void Unwind_0048f5c5(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48f5cd  FUN_0048f5cd  (11 байт)
void Unwind_0048f5cd(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xac));
  return;
}

// ===== 0x48f5d8  FUN_0048f5d8  (8 байт)
void Unwind_0048f5d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x5c));
  return;
}

// ===== 0x48f5e0  FUN_0048f5e0  (11 байт)
void Unwind_0048f5e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa4));
  return;
}

// ===== 0x48f5eb  FUN_0048f5eb  (8 байт)
void Unwind_0048f5eb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x48f5f3  FUN_0048f5f3  (11 байт)
void Unwind_0048f5f3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x9c));
  return;
}

// ===== 0x48f5fe  FUN_0048f5fe  (8 байт)
void Unwind_0048f5fe(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x54));
  return;
}

// ===== 0x48f606  FUN_0048f606  (11 байт)
void Unwind_0048f606(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x94));
  return;
}

// ===== 0x48f611  FUN_0048f611  (8 байт)
void Unwind_0048f611(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x48f619  FUN_0048f619  (11 байт)
void Unwind_0048f619(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x8c));
  return;
}

// ===== 0x48f624  FUN_0048f624  (11 байт)
void Unwind_0048f624(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x84));
  return;
}

// ===== 0x48f62f  FUN_0048f62f  (8 байт)
void Unwind_0048f62f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48f637  FUN_0048f637  (11 байт)
void Unwind_0048f637(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xd8));
  return;
}

// ===== 0x48f642  FUN_0048f642  (8 байт)
void Unwind_0048f642(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x48f64a  FUN_0048f64a  (8 байт)
void Unwind_0048f64a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x74));
  return;
}

// ===== 0x48f652  FUN_0048f652  (11 байт)
void Unwind_0048f652(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xd4));
  return;
}

// ===== 0x48f65d  FUN_0048f65d  (11 байт)
void Unwind_0048f65d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xd0));
  return;
}

// ===== 0x48f668  FUN_0048f668  (11 байт)
void Unwind_0048f668(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -200));
  return;
}

// ===== 0x48f673  FUN_0048f673  (11 байт)
void Unwind_0048f673(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xc0));
  return;
}

// ===== 0x48f67e  FUN_0048f67e  (11 байт)
void Unwind_0048f67e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb8));
  return;
}

// ===== 0x48f689  FUN_0048f689  (11 байт)
void Unwind_0048f689(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb0));
  return;
}

// ===== 0x48f694  FUN_0048f694  (11 байт)
void Unwind_0048f694(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa8));
  return;
}

// ===== 0x48f69f  FUN_0048f69f  (11 байт)
void Unwind_0048f69f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa0));
  return;
}

// ===== 0x48f6aa  FUN_0048f6aa  (11 байт)
void Unwind_0048f6aa(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x98));
  return;
}

// ===== 0x48f6b5  FUN_0048f6b5  (11 байт)
void Unwind_0048f6b5(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x90));
  return;
}

// ===== 0x48f6c0  FUN_0048f6c0  (11 байт)
void Unwind_0048f6c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x88));
  return;
}

// ===== 0x48f6cb  FUN_0048f6cb  (8 байт)
void Unwind_0048f6cb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x80));
  return;
}

// ===== 0x48f6d3  FUN_0048f6d3  (8 байт)
void Unwind_0048f6d3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x78));
  return;
}

// ===== 0x48f6db  FUN_0048f6db  (8 байт)
void Unwind_0048f6db(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x70));
  return;
}

// ===== 0x48f6e3  FUN_0048f6e3  (8 байт)
void Unwind_0048f6e3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x68));
  return;
}

// ===== 0x48f6eb  FUN_0048f6eb  (8 байт)
void Unwind_0048f6eb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x60));
  return;
}

// ===== 0x48f6f3  FUN_0048f6f3  (8 байт)
void Unwind_0048f6f3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x58));
  return;
}

// ===== 0x48f6fb  FUN_0048f6fb  (8 байт)
void Unwind_0048f6fb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x50));
  return;
}

// ===== 0x48f703  FUN_0048f703  (8 байт)
void Unwind_0048f703(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x48f70b  FUN_0048f70b  (8 байт)
void Unwind_0048f70b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x48f713  FUN_0048f713  (8 байт)
void Unwind_0048f713(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x48f71b  FUN_0048f71b  (8 байт)
void Unwind_0048f71b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x48f723  FUN_0048f723  (11 байт)
void Unwind_0048f723(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0xf0));
  return;
}

// ===== 0x48f72e  FUN_0048f72e  (8 байт)
void Unwind_0048f72e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48f736  FUN_0048f736  (8 байт)
void Unwind_0048f736(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48f73e  FUN_0048f73e  (11 байт)
void Unwind_0048f73e(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0xf0));
  return;
}

// ===== 0x48f749  FUN_0048f749  (11 байт)
void Unwind_0048f749(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xdc));
  return;
}

// ===== 0x48f760  FUN_0048f760  (8 байт)
void Unwind_0048f760(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48f768  FUN_0048f768  (23 байт)
void Unwind_0048f768(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x48f790  FUN_0048f790  (8 байт)
void Unwind_0048f790(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48f798  FUN_0048f798  (8 байт)
void Unwind_0048f798(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48f7a0  FUN_0048f7a0  (23 байт)
void Unwind_0048f7a0(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x48f7d0  FUN_0048f7d0  (8 байт)
void Unwind_0048f7d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48f7d8  FUN_0048f7d8  (8 байт)
void Unwind_0048f7d8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48f7e0  FUN_0048f7e0  (8 байт)
void Unwind_0048f7e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48f7e8  FUN_0048f7e8  (8 байт)
void Unwind_0048f7e8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48f7f0  FUN_0048f7f0  (8 байт)
void Unwind_0048f7f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48f7f8  FUN_0048f7f8  (8 байт)
void Unwind_0048f7f8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48f800  FUN_0048f800  (8 байт)
void Unwind_0048f800(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48f820  FUN_0048f820  (8 байт)
void Unwind_0048f820(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x48f828  FUN_0048f828  (8 байт)
void Unwind_0048f828(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48f830  FUN_0048f830  (8 байт)
void Unwind_0048f830(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48f838  FUN_0048f838  (8 байт)
void Unwind_0048f838(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48f850  FUN_0048f850  (8 байт)
void Unwind_0048f850(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48f858  FUN_0048f858  (8 байт)
void Unwind_0048f858(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48f860  FUN_0048f860  (8 байт)
void Unwind_0048f860(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x48f868  FUN_0048f868  (8 байт)
void Unwind_0048f868(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48f870  FUN_0048f870  (8 байт)
void Unwind_0048f870(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48f878  FUN_0048f878  (8 байт)
void Unwind_0048f878(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48f880  FUN_0048f880  (8 байт)
void Unwind_0048f880(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x48f888  FUN_0048f888  (8 байт)
void Unwind_0048f888(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48f890  FUN_0048f890  (8 байт)
void Unwind_0048f890(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48f898  FUN_0048f898  (8 байт)
void Unwind_0048f898(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48f8a0  FUN_0048f8a0  (8 байт)
void Unwind_0048f8a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48f8a8  FUN_0048f8a8  (8 байт)
void Unwind_0048f8a8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48f8b0  FUN_0048f8b0  (8 байт)
void Unwind_0048f8b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48f8b8  FUN_0048f8b8  (8 байт)
void Unwind_0048f8b8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48f8c0  FUN_0048f8c0  (8 байт)
void Unwind_0048f8c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x48f8c8  FUN_0048f8c8  (8 байт)
void Unwind_0048f8c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48f8e0  FUN_0048f8e0  (8 байт)
void Unwind_0048f8e0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48f8e8  FUN_0048f8e8  (8 байт)
void Unwind_0048f8e8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48f8f0  FUN_0048f8f0  (8 байт)
void Unwind_0048f8f0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48f8f8  FUN_0048f8f8  (8 байт)
void Unwind_0048f8f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48f900  FUN_0048f900  (8 байт)
void Unwind_0048f900(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48f908  FUN_0048f908  (8 байт)
void Unwind_0048f908(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48f910  FUN_0048f910  (8 байт)
void Unwind_0048f910(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48f918  FUN_0048f918  (8 байт)
void Unwind_0048f918(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48f930  FUN_0048f930  (11 байт)
void Unwind_0048f930(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48f950  FUN_0048f950  (11 байт)
void Unwind_0048f950(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48f970  FUN_0048f970  (8 байт)
void Unwind_0048f970(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x48f978  FUN_0048f978  (8 байт)
void Unwind_0048f978(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48f980  FUN_0048f980  (8 байт)
void Unwind_0048f980(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48f988  FUN_0048f988  (8 байт)
void Unwind_0048f988(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48f990  FUN_0048f990  (8 байт)
void Unwind_0048f990(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48f998  FUN_0048f998  (8 байт)
void Unwind_0048f998(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48f9a0  FUN_0048f9a0  (8 байт)
void Unwind_0048f9a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48f9a8  FUN_0048f9a8  (8 байт)
void Unwind_0048f9a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48f9b0  FUN_0048f9b0  (8 байт)
void Unwind_0048f9b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48f9b8  FUN_0048f9b8  (8 байт)
void Unwind_0048f9b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48f9c0  FUN_0048f9c0  (8 байт)
void Unwind_0048f9c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48f9c8  FUN_0048f9c8  (8 байт)
void Unwind_0048f9c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48f9d0  FUN_0048f9d0  (8 байт)
void Unwind_0048f9d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48f9d8  FUN_0048f9d8  (8 байт)
void Unwind_0048f9d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48f9e0  FUN_0048f9e0  (8 байт)
void Unwind_0048f9e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48f9e8  FUN_0048f9e8  (8 байт)
void Unwind_0048f9e8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48f9f0  FUN_0048f9f0  (8 байт)
void Unwind_0048f9f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48fa10  FUN_0048fa10  (8 байт)
void Unwind_0048fa10(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48fa18  FUN_0048fa18  (23 байт)
void Unwind_0048fa18(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x48fa40  FUN_0048fa40  (8 байт)
void Unwind_0048fa40(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x48fa48  FUN_0048fa48  (8 байт)
void Unwind_0048fa48(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48fa50  FUN_0048fa50  (8 байт)
void Unwind_0048fa50(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48fa58  FUN_0048fa58  (8 байт)
void Unwind_0048fa58(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48fa70  FUN_0048fa70  (8 байт)
void Unwind_0048fa70(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48fa78  FUN_0048fa78  (8 байт)
void Unwind_0048fa78(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48fa80  FUN_0048fa80  (8 байт)
void Unwind_0048fa80(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x48fa88  FUN_0048fa88  (8 байт)
void Unwind_0048fa88(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x48fa90  FUN_0048fa90  (8 байт)
void Unwind_0048fa90(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48fa98  FUN_0048fa98  (8 байт)
void Unwind_0048fa98(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48faa0  FUN_0048faa0  (8 байт)
void Unwind_0048faa0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x48faa8  FUN_0048faa8  (8 байт)
void Unwind_0048faa8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x48fab0  FUN_0048fab0  (8 байт)
void Unwind_0048fab0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x48fab8  FUN_0048fab8  (8 байт)
void Unwind_0048fab8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x48fac0  FUN_0048fac0  (8 байт)
void Unwind_0048fac0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x48fac8  FUN_0048fac8  (8 байт)
void Unwind_0048fac8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48fad0  FUN_0048fad0  (8 байт)
void Unwind_0048fad0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48fad8  FUN_0048fad8  (8 байт)
void Unwind_0048fad8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48fae0  FUN_0048fae0  (8 байт)
void Unwind_0048fae0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48fae8  FUN_0048fae8  (8 байт)
void Unwind_0048fae8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48faf0  FUN_0048faf0  (8 байт)
void Unwind_0048faf0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x48faf8  FUN_0048faf8  (8 байт)
void Unwind_0048faf8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48fb00  FUN_0048fb00  (8 байт)
void Unwind_0048fb00(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48fb08  FUN_0048fb08  (8 байт)
void Unwind_0048fb08(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48fb20  FUN_0048fb20  (8 байт)
void Unwind_0048fb20(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48fb28  FUN_0048fb28  (8 байт)
void Unwind_0048fb28(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48fb40  FUN_0048fb40  (8 байт)
void Unwind_0048fb40(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x48fb48  FUN_0048fb48  (8 байт)
void Unwind_0048fb48(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48fb50  FUN_0048fb50  (8 байт)
void Unwind_0048fb50(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48fb58  FUN_0048fb58  (8 байт)
void Unwind_0048fb58(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48fb60  FUN_0048fb60  (8 байт)
void Unwind_0048fb60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48fb68  FUN_0048fb68  (8 байт)
void Unwind_0048fb68(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48fb70  FUN_0048fb70  (8 байт)
void Unwind_0048fb70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48fb78  FUN_0048fb78  (8 байт)
void Unwind_0048fb78(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48fb80  FUN_0048fb80  (8 байт)
void Unwind_0048fb80(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48fb88  FUN_0048fb88  (8 байт)
void Unwind_0048fb88(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48fb90  FUN_0048fb90  (8 байт)
void Unwind_0048fb90(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48fb98  FUN_0048fb98  (8 байт)
void Unwind_0048fb98(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48fba0  FUN_0048fba0  (8 байт)
void Unwind_0048fba0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48fba8  FUN_0048fba8  (8 байт)
void Unwind_0048fba8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48fbb0  FUN_0048fbb0  (8 байт)
void Unwind_0048fbb0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48fbb8  FUN_0048fbb8  (8 байт)
void Unwind_0048fbb8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48fbc0  FUN_0048fbc0  (8 байт)
void Unwind_0048fbc0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48fbc8  FUN_0048fbc8  (8 байт)
void Unwind_0048fbc8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48fbd0  FUN_0048fbd0  (8 байт)
void Unwind_0048fbd0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48fbd8  FUN_0048fbd8  (8 байт)
void Unwind_0048fbd8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48fbe0  FUN_0048fbe0  (8 байт)
void Unwind_0048fbe0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48fc00  FUN_0048fc00  (8 байт)
void Unwind_0048fc00(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48fc08  FUN_0048fc08  (23 байт)
void Unwind_0048fc08(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x48fc30  FUN_0048fc30  (8 байт)
void Unwind_0048fc30(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x48fc38  FUN_0048fc38  (8 байт)
void Unwind_0048fc38(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48fc40  FUN_0048fc40  (8 байт)
void Unwind_0048fc40(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48fc48  FUN_0048fc48  (8 байт)
void Unwind_0048fc48(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48fc50  FUN_0048fc50  (8 байт)
void Unwind_0048fc50(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48fc58  FUN_0048fc58  (8 байт)
void Unwind_0048fc58(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48fc60  FUN_0048fc60  (8 байт)
void Unwind_0048fc60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48fc68  FUN_0048fc68  (8 байт)
void Unwind_0048fc68(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48fc80  FUN_0048fc80  (8 байт)
void Unwind_0048fc80(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48fc88  FUN_0048fc88  (8 байт)
void Unwind_0048fc88(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48fc90  FUN_0048fc90  (8 байт)
void Unwind_0048fc90(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48fc98  FUN_0048fc98  (8 байт)
void Unwind_0048fc98(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48fca0  FUN_0048fca0  (8 байт)
void Unwind_0048fca0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48fca8  FUN_0048fca8  (8 байт)
void Unwind_0048fca8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48fcb0  FUN_0048fcb0  (8 байт)
void Unwind_0048fcb0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48fcb8  FUN_0048fcb8  (8 байт)
void Unwind_0048fcb8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48fcc0  FUN_0048fcc0  (8 байт)
void Unwind_0048fcc0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48fcc8  FUN_0048fcc8  (8 байт)
void Unwind_0048fcc8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x48fce0  FUN_0048fce0  (8 байт)
void Unwind_0048fce0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48fce8  FUN_0048fce8  (23 байт)
void Unwind_0048fce8(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x48fd10  FUN_0048fd10  (8 байт)
void Unwind_0048fd10(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48fd18  FUN_0048fd18  (8 байт)
void Unwind_0048fd18(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48fd20  FUN_0048fd20  (8 байт)
void Unwind_0048fd20(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48fd28  FUN_0048fd28  (8 байт)
void Unwind_0048fd28(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48fd30  FUN_0048fd30  (8 байт)
void Unwind_0048fd30(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48fd38  FUN_0048fd38  (8 байт)
void Unwind_0048fd38(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48fd40  FUN_0048fd40  (8 байт)
void Unwind_0048fd40(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48fd60  FUN_0048fd60  (8 байт)
void Unwind_0048fd60(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x48fd68  FUN_0048fd68  (8 байт)
void Unwind_0048fd68(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48fd70  FUN_0048fd70  (8 байт)
void Unwind_0048fd70(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48fd78  FUN_0048fd78  (8 байт)
void Unwind_0048fd78(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48fd90  FUN_0048fd90  (8 байт)
void Unwind_0048fd90(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48fd98  FUN_0048fd98  (8 байт)
void Unwind_0048fd98(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48fda0  FUN_0048fda0  (8 байт)
void Unwind_0048fda0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x58));
  return;
}

// ===== 0x48fda8  FUN_0048fda8  (8 байт)
void Unwind_0048fda8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48fdb0  FUN_0048fdb0  (8 байт)
void Unwind_0048fdb0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x48fdb8  FUN_0048fdb8  (8 байт)
void Unwind_0048fdb8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x54));
  return;
}

// ===== 0x48fdc0  FUN_0048fdc0  (8 байт)
void Unwind_0048fdc0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48fdc8  FUN_0048fdc8  (8 байт)
void Unwind_0048fdc8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x48fdd0  FUN_0048fdd0  (8 байт)
void Unwind_0048fdd0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x48fdd8  FUN_0048fdd8  (8 байт)
void Unwind_0048fdd8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x48fde0  FUN_0048fde0  (8 байт)
void Unwind_0048fde0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x48fde8  FUN_0048fde8  (8 байт)
void Unwind_0048fde8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x50));
  return;
}

// ===== 0x48fdf0  FUN_0048fdf0  (8 байт)
void Unwind_0048fdf0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48fdf8  FUN_0048fdf8  (8 байт)
void Unwind_0048fdf8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x48fe00  FUN_0048fe00  (8 байт)
void Unwind_0048fe00(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x48fe08  FUN_0048fe08  (8 байт)
void Unwind_0048fe08(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48fe10  FUN_0048fe10  (8 байт)
void Unwind_0048fe10(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48fe18  FUN_0048fe18  (8 байт)
void Unwind_0048fe18(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48fe20  FUN_0048fe20  (8 байт)
void Unwind_0048fe20(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48fe28  FUN_0048fe28  (8 байт)
void Unwind_0048fe28(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x48fe30  FUN_0048fe30  (8 байт)
void Unwind_0048fe30(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48fe38  FUN_0048fe38  (8 байт)
void Unwind_0048fe38(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x48fe40  FUN_0048fe40  (8 байт)
void Unwind_0048fe40(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x48fe48  FUN_0048fe48  (8 байт)
void Unwind_0048fe48(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48fe50  FUN_0048fe50  (8 байт)
void Unwind_0048fe50(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48fe58  FUN_0048fe58  (8 байт)
void Unwind_0048fe58(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x48fe70  FUN_0048fe70  (8 байт)
void Unwind_0048fe70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48fe78  FUN_0048fe78  (23 байт)
void Unwind_0048fe78(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x48fea0  FUN_0048fea0  (8 байт)
void Unwind_0048fea0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48fec0  FUN_0048fec0  (8 байт)
void Unwind_0048fec0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x48fec8  FUN_0048fec8  (8 байт)
void Unwind_0048fec8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48fed0  FUN_0048fed0  (8 байт)
void Unwind_0048fed0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48fed8  FUN_0048fed8  (8 байт)
void Unwind_0048fed8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48fee0  FUN_0048fee0  (8 байт)
void Unwind_0048fee0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48fee8  FUN_0048fee8  (8 байт)
void Unwind_0048fee8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48fef0  FUN_0048fef0  (8 байт)
void Unwind_0048fef0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48fef8  FUN_0048fef8  (8 байт)
void Unwind_0048fef8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x48ff00  FUN_0048ff00  (8 байт)
void Unwind_0048ff00(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48ff08  FUN_0048ff08  (8 байт)
void Unwind_0048ff08(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48ff20  FUN_0048ff20  (8 байт)
void Unwind_0048ff20(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x48ff28  FUN_0048ff28  (8 байт)
void Unwind_0048ff28(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x48ff30  FUN_0048ff30  (8 байт)
void Unwind_0048ff30(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48ff38  FUN_0048ff38  (8 байт)
void Unwind_0048ff38(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48ff50  FUN_0048ff50  (8 байт)
void Unwind_0048ff50(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48ff58  FUN_0048ff58  (8 байт)
void Unwind_0048ff58(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48ff60  FUN_0048ff60  (8 байт)
void Unwind_0048ff60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x48ff68  FUN_0048ff68  (8 байт)
void Unwind_0048ff68(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x48ff70  FUN_0048ff70  (8 байт)
void Unwind_0048ff70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48ff78  FUN_0048ff78  (8 байт)
void Unwind_0048ff78(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48ff80  FUN_0048ff80  (8 байт)
void Unwind_0048ff80(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48ff88  FUN_0048ff88  (8 байт)
void Unwind_0048ff88(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48ffa0  FUN_0048ffa0  (8 байт)
void Unwind_0048ffa0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x48ffa8  FUN_0048ffa8  (8 байт)
void Unwind_0048ffa8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x48ffb0  FUN_0048ffb0  (11 байт)
void Unwind_0048ffb0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x104));
  return;
}

// ===== 0x48ffbb  FUN_0048ffbb  (11 байт)
void Unwind_0048ffbb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x100));
  return;
}

// ===== 0x48ffc6  FUN_0048ffc6  (11 байт)
void Unwind_0048ffc6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x8c));
  return;
}

// ===== 0x48ffd1  FUN_0048ffd1  (8 байт)
void Unwind_0048ffd1(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x48ffd9  FUN_0048ffd9  (8 байт)
void Unwind_0048ffd9(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x48ffe1  FUN_0048ffe1  (8 байт)
void Unwind_0048ffe1(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x48ffe9  FUN_0048ffe9  (11 байт)
void Unwind_0048ffe9(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xec));
  return;
}

// ===== 0x48fff4  FUN_0048fff4  (8 байт)
void Unwind_0048fff4(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x7c));
  return;
}

// ===== 0x48fffc  FUN_0048fffc  (11 байт)
void Unwind_0048fffc(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xe4));
  return;
}

// ===== 0x490007  FUN_00490007  (8 байт)
void Unwind_00490007(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x49000f  FUN_0049000f  (11 байт)
void Unwind_0049000f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xdc));
  return;
}

// ===== 0x49001a  FUN_0049001a  (8 байт)
void Unwind_0049001a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x74));
  return;
}

// ===== 0x490022  FUN_00490022  (11 байт)
void Unwind_00490022(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xd4));
  return;
}

// ===== 0x49002d  FUN_0049002d  (8 байт)
void Unwind_0049002d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x490035  FUN_00490035  (11 байт)
void Unwind_00490035(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xcc));
  return;
}

// ===== 0x490040  FUN_00490040  (8 байт)
void Unwind_00490040(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x6c));
  return;
}

// ===== 0x490048  FUN_00490048  (11 байт)
void Unwind_00490048(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xc4));
  return;
}

// ===== 0x490053  FUN_00490053  (8 байт)
void Unwind_00490053(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x49005b  FUN_0049005b  (11 байт)
void Unwind_0049005b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xbc));
  return;
}

// ===== 0x490066  FUN_00490066  (8 байт)
void Unwind_00490066(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -100));
  return;
}

// ===== 0x49006e  FUN_0049006e  (11 байт)
void Unwind_0049006e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb4));
  return;
}

// ===== 0x490079  FUN_00490079  (8 байт)
void Unwind_00490079(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x490081  FUN_00490081  (11 байт)
void Unwind_00490081(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xac));
  return;
}

// ===== 0x49008c  FUN_0049008c  (8 байт)
void Unwind_0049008c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x5c));
  return;
}

// ===== 0x490094  FUN_00490094  (11 байт)
void Unwind_00490094(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa4));
  return;
}

// ===== 0x49009f  FUN_0049009f  (8 байт)
void Unwind_0049009f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x4900a7  FUN_004900a7  (11 байт)
void Unwind_004900a7(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x9c));
  return;
}

// ===== 0x4900b2  FUN_004900b2  (8 байт)
void Unwind_004900b2(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x54));
  return;
}

// ===== 0x4900ba  FUN_004900ba  (11 байт)
void Unwind_004900ba(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x94));
  return;
}

// ===== 0x4900c5  FUN_004900c5  (8 байт)
void Unwind_004900c5(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4900cd  FUN_004900cd  (11 байт)
void Unwind_004900cd(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xf8));
  return;
}

// ===== 0x4900d8  FUN_004900d8  (8 байт)
void Unwind_004900d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x4900e0  FUN_004900e0  (11 байт)
void Unwind_004900e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x84));
  return;
}

// ===== 0x4900eb  FUN_004900eb  (11 байт)
void Unwind_004900eb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xf4));
  return;
}

// ===== 0x4900f6  FUN_004900f6  (11 байт)
void Unwind_004900f6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xf0));
  return;
}

// ===== 0x490101  FUN_00490101  (11 байт)
void Unwind_00490101(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xe8));
  return;
}

// ===== 0x49010c  FUN_0049010c  (11 байт)
void Unwind_0049010c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xe0));
  return;
}

// ===== 0x490117  FUN_00490117  (11 байт)
void Unwind_00490117(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xd8));
  return;
}

// ===== 0x490122  FUN_00490122  (11 байт)
void Unwind_00490122(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xd0));
  return;
}

// ===== 0x49012d  FUN_0049012d  (11 байт)
void Unwind_0049012d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -200));
  return;
}

// ===== 0x490138  FUN_00490138  (11 байт)
void Unwind_00490138(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xc0));
  return;
}

// ===== 0x490143  FUN_00490143  (11 байт)
void Unwind_00490143(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb8));
  return;
}

// ===== 0x49014e  FUN_0049014e  (11 байт)
void Unwind_0049014e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb0));
  return;
}

// ===== 0x490159  FUN_00490159  (11 байт)
void Unwind_00490159(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa8));
  return;
}

// ===== 0x490164  FUN_00490164  (11 байт)
void Unwind_00490164(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa0));
  return;
}

// ===== 0x49016f  FUN_0049016f  (11 байт)
void Unwind_0049016f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x98));
  return;
}

// ===== 0x49017a  FUN_0049017a  (11 байт)
void Unwind_0049017a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x90));
  return;
}

// ===== 0x490185  FUN_00490185  (11 байт)
void Unwind_00490185(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x88));
  return;
}

// ===== 0x490190  FUN_00490190  (8 байт)
void Unwind_00490190(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x80));
  return;
}

// ===== 0x490198  FUN_00490198  (8 байт)
void Unwind_00490198(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x78));
  return;
}

// ===== 0x4901a0  FUN_004901a0  (11 байт)
void Unwind_004901a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10c));
  return;
}

// ===== 0x4901ab  FUN_004901ab  (8 байт)
void Unwind_004901ab(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x70));
  return;
}

// ===== 0x4901b3  FUN_004901b3  (8 байт)
void Unwind_004901b3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x68));
  return;
}

// ===== 0x4901bb  FUN_004901bb  (8 байт)
void Unwind_004901bb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x60));
  return;
}

// ===== 0x4901c3  FUN_004901c3  (8 байт)
void Unwind_004901c3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x58));
  return;
}

// ===== 0x4901cb  FUN_004901cb  (8 байт)
void Unwind_004901cb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x50));
  return;
}

// ===== 0x4901d3  FUN_004901d3  (8 байт)
void Unwind_004901d3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x4901db  FUN_004901db  (8 байт)
void Unwind_004901db(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x4901e3  FUN_004901e3  (8 байт)
void Unwind_004901e3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x4901eb  FUN_004901eb  (8 байт)
void Unwind_004901eb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x4901f3  FUN_004901f3  (8 байт)
void Unwind_004901f3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x4901fb  FUN_004901fb  (8 байт)
void Unwind_004901fb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x490203  FUN_00490203  (11 байт)
void Unwind_00490203(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x108));
  return;
}

// ===== 0x49020e  FUN_0049020e  (11 байт)
void Unwind_0049020e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xfc));
  return;
}

// ===== 0x490230  FUN_00490230  (8 байт)
void Unwind_00490230(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x490238  FUN_00490238  (23 байт)
void Unwind_00490238(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x490260  FUN_00490260  (8 байт)
void Unwind_00490260(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x490268  FUN_00490268  (8 байт)
void Unwind_00490268(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x490270  FUN_00490270  (8 байт)
void Unwind_00490270(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x490278  FUN_00490278  (8 байт)
void Unwind_00490278(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x490290  FUN_00490290  (8 байт)
void Unwind_00490290(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x490298  FUN_00490298  (8 байт)
void Unwind_00490298(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4902a0  FUN_004902a0  (11 байт)
void Unwind_004902a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x98));
  return;
}

// ===== 0x4902ab  FUN_004902ab  (11 байт)
void Unwind_004902ab(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x90));
  return;
}

// ===== 0x4902b6  FUN_004902b6  (11 байт)
void Unwind_004902b6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x94));
  return;
}

// ===== 0x4902c1  FUN_004902c1  (8 байт)
void Unwind_004902c1(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x70));
  return;
}

// ===== 0x4902c9  FUN_004902c9  (8 байт)
void Unwind_004902c9(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x78));
  return;
}

// ===== 0x4902d1  FUN_004902d1  (8 байт)
void Unwind_004902d1(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x54));
  return;
}

// ===== 0x4902d9  FUN_004902d9  (8 байт)
void Unwind_004902d9(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4902e1  FUN_004902e1  (11 байт)
void Unwind_004902e1(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x88));
  return;
}

// ===== 0x4902ec  FUN_004902ec  (8 байт)
void Unwind_004902ec(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4902f4  FUN_004902f4  (8 байт)
void Unwind_004902f4(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -100));
  return;
}

// ===== 0x4902fc  FUN_004902fc  (8 байт)
void Unwind_004902fc(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x490304  FUN_00490304  (8 байт)
void Unwind_00490304(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x5c));
  return;
}

// ===== 0x49030c  FUN_0049030c  (8 байт)
void Unwind_0049030c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x490314  FUN_00490314  (8 байт)
void Unwind_00490314(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x6c));
  return;
}

// ===== 0x49031c  FUN_0049031c  (8 байт)
void Unwind_0049031c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x490324  FUN_00490324  (8 байт)
void Unwind_00490324(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x49032c  FUN_0049032c  (8 байт)
void Unwind_0049032c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x490334  FUN_00490334  (8 байт)
void Unwind_00490334(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x49033c  FUN_0049033c  (8 байт)
void Unwind_0049033c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x490344  FUN_00490344  (8 байт)
void Unwind_00490344(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x49034c  FUN_0049034c  (8 байт)
void Unwind_0049034c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x68));
  return;
}

// ===== 0x490354  FUN_00490354  (8 байт)
void Unwind_00490354(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x74));
  return;
}

// ===== 0x49035c  FUN_0049035c  (8 байт)
void Unwind_0049035c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x60));
  return;
}

// ===== 0x490364  FUN_00490364  (8 байт)
void Unwind_00490364(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x58));
  return;
}

// ===== 0x49036c  FUN_0049036c  (8 байт)
void Unwind_0049036c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x50));
  return;
}

// ===== 0x490374  FUN_00490374  (8 байт)
void Unwind_00490374(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x49037c  FUN_0049037c  (8 байт)
void Unwind_0049037c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x490384  FUN_00490384  (8 байт)
void Unwind_00490384(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x49038c  FUN_0049038c  (8 байт)
void Unwind_0049038c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x490394  FUN_00490394  (8 байт)
void Unwind_00490394(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x49039c  FUN_0049039c  (8 байт)
void Unwind_0049039c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x4903a4  FUN_004903a4  (11 байт)
void Unwind_004903a4(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x8c));
  return;
}

// ===== 0x4903af  FUN_004903af  (8 байт)
void Unwind_004903af(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x7c));
  return;
}

// ===== 0x4903b7  FUN_004903b7  (11 байт)
void Unwind_004903b7(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x84));
  return;
}

// ===== 0x4903c2  FUN_004903c2  (8 байт)
void Unwind_004903c2(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x80));
  return;
}

// ===== 0x4903e0  FUN_004903e0  (8 байт)
void Unwind_004903e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4903e8  FUN_004903e8  (23 байт)
void Unwind_004903e8(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x490410  FUN_00490410  (11 байт)
void Unwind_00490410(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x490430  FUN_00490430  (8 байт)
void Unwind_00490430(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x490438  FUN_00490438  (8 байт)
void Unwind_00490438(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x490440  FUN_00490440  (8 байт)
void Unwind_00490440(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x490448  FUN_00490448  (8 байт)
void Unwind_00490448(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x490450  FUN_00490450  (8 байт)
void Unwind_00490450(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x490458  FUN_00490458  (8 байт)
void Unwind_00490458(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x490460  FUN_00490460  (8 байт)
void Unwind_00490460(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x490468  FUN_00490468  (8 байт)
void Unwind_00490468(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x490470  FUN_00490470  (8 байт)
void Unwind_00490470(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x490478  FUN_00490478  (8 байт)
void Unwind_00490478(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x490480  FUN_00490480  (8 байт)
void Unwind_00490480(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x490488  FUN_00490488  (8 байт)
void Unwind_00490488(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4904a0  FUN_004904a0  (8 байт)
void Unwind_004904a0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x4904a8  FUN_004904a8  (8 байт)
void Unwind_004904a8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x4904b0  FUN_004904b0  (8 байт)
void Unwind_004904b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4904b8  FUN_004904b8  (8 байт)
void Unwind_004904b8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4904d0  FUN_004904d0  (8 байт)
void Unwind_004904d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4904d8  FUN_004904d8  (8 байт)
void Unwind_004904d8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4904e0  FUN_004904e0  (11 байт)
void Unwind_004904e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x120));
  return;
}

// ===== 0x4904eb  FUN_004904eb  (11 байт)
void Unwind_004904eb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x124));
  return;
}

// ===== 0x4904f6  FUN_004904f6  (8 байт)
void Unwind_004904f6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x6c));
  return;
}

// ===== 0x4904fe  FUN_004904fe  (8 байт)
void Unwind_004904fe(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x54));
  return;
}

// ===== 0x490506  FUN_00490506  (8 байт)
void Unwind_00490506(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x49050e  FUN_0049050e  (11 байт)
void Unwind_0049050e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10c));
  return;
}

// ===== 0x490519  FUN_00490519  (11 байт)
void Unwind_00490519(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x8c));
  return;
}

// ===== 0x490524  FUN_00490524  (11 байт)
void Unwind_00490524(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x104));
  return;
}

// ===== 0x49052f  FUN_0049052f  (8 байт)
void Unwind_0049052f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x490537  FUN_00490537  (11 байт)
void Unwind_00490537(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xfc));
  return;
}

// ===== 0x490542  FUN_00490542  (11 байт)
void Unwind_00490542(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x84));
  return;
}

// ===== 0x49054d  FUN_0049054d  (8 байт)
void Unwind_0049054d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x490555  FUN_00490555  (11 байт)
void Unwind_00490555(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xf4));
  return;
}

// ===== 0x490560  FUN_00490560  (11 байт)
void Unwind_00490560(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xec));
  return;
}

// ===== 0x49056b  FUN_0049056b  (8 байт)
void Unwind_0049056b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x7c));
  return;
}

// ===== 0x490573  FUN_00490573  (11 байт)
void Unwind_00490573(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xe4));
  return;
}

// ===== 0x49057e  FUN_0049057e  (8 байт)
void Unwind_0049057e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x490586  FUN_00490586  (11 байт)
void Unwind_00490586(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x118));
  return;
}

// ===== 0x490591  FUN_00490591  (11 байт)
void Unwind_00490591(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xdc));
  return;
}

// ===== 0x49059c  FUN_0049059c  (8 байт)
void Unwind_0049059c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x74));
  return;
}

// ===== 0x4905a4  FUN_004905a4  (11 байт)
void Unwind_004905a4(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xd4));
  return;
}

// ===== 0x4905af  FUN_004905af  (8 байт)
void Unwind_004905af(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4905b7  FUN_004905b7  (11 байт)
void Unwind_004905b7(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xcc));
  return;
}

// ===== 0x4905c2  FUN_004905c2  (11 байт)
void Unwind_004905c2(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xc4));
  return;
}

// ===== 0x4905cd  FUN_004905cd  (8 байт)
void Unwind_004905cd(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x4905d5  FUN_004905d5  (11 байт)
void Unwind_004905d5(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xbc));
  return;
}

// ===== 0x4905e0  FUN_004905e0  (8 байт)
void Unwind_004905e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -100));
  return;
}

// ===== 0x4905e8  FUN_004905e8  (11 байт)
void Unwind_004905e8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb4));
  return;
}

// ===== 0x4905f3  FUN_004905f3  (8 байт)
void Unwind_004905f3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x4905fb  FUN_004905fb  (11 байт)
void Unwind_004905fb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xac));
  return;
}

// ===== 0x490606  FUN_00490606  (8 байт)
void Unwind_00490606(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x5c));
  return;
}

// ===== 0x49060e  FUN_0049060e  (11 байт)
void Unwind_0049060e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa4));
  return;
}

// ===== 0x490619  FUN_00490619  (8 байт)
void Unwind_00490619(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x490621  FUN_00490621  (11 байт)
void Unwind_00490621(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x9c));
  return;
}

// ===== 0x49062c  FUN_0049062c  (11 байт)
void Unwind_0049062c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x114));
  return;
}

// ===== 0x490637  FUN_00490637  (8 байт)
void Unwind_00490637(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x49063f  FUN_0049063f  (11 байт)
void Unwind_0049063f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x94));
  return;
}

// ===== 0x49064a  FUN_0049064a  (11 байт)
void Unwind_0049064a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x110));
  return;
}

// ===== 0x490655  FUN_00490655  (11 байт)
void Unwind_00490655(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x108));
  return;
}

// ===== 0x490660  FUN_00490660  (11 байт)
void Unwind_00490660(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x100));
  return;
}

// ===== 0x49066b  FUN_0049066b  (11 байт)
void Unwind_0049066b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xf8));
  return;
}

// ===== 0x490676  FUN_00490676  (11 байт)
void Unwind_00490676(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xf0));
  return;
}

// ===== 0x490681  FUN_00490681  (11 байт)
void Unwind_00490681(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xe8));
  return;
}

// ===== 0x49068c  FUN_0049068c  (11 байт)
void Unwind_0049068c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xe0));
  return;
}

// ===== 0x490697  FUN_00490697  (11 байт)
void Unwind_00490697(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xd8));
  return;
}

// ===== 0x4906a2  FUN_004906a2  (11 байт)
void Unwind_004906a2(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xd0));
  return;
}

// ===== 0x4906ad  FUN_004906ad  (11 байт)
void Unwind_004906ad(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -200));
  return;
}

// ===== 0x4906b8  FUN_004906b8  (11 байт)
void Unwind_004906b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xc0));
  return;
}

// ===== 0x4906c3  FUN_004906c3  (11 байт)
void Unwind_004906c3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb8));
  return;
}

// ===== 0x4906ce  FUN_004906ce  (11 байт)
void Unwind_004906ce(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb0));
  return;
}

// ===== 0x4906d9  FUN_004906d9  (11 байт)
void Unwind_004906d9(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa8));
  return;
}

// ===== 0x4906e4  FUN_004906e4  (11 байт)
void Unwind_004906e4(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa0));
  return;
}

// ===== 0x4906ef  FUN_004906ef  (11 байт)
void Unwind_004906ef(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x98));
  return;
}

// ===== 0x4906fa  FUN_004906fa  (11 байт)
void Unwind_004906fa(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x90));
  return;
}

// ===== 0x490705  FUN_00490705  (11 байт)
void Unwind_00490705(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x88));
  return;
}

// ===== 0x490710  FUN_00490710  (8 байт)
void Unwind_00490710(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x80));
  return;
}

// ===== 0x490718  FUN_00490718  (8 байт)
void Unwind_00490718(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x78));
  return;
}

// ===== 0x490720  FUN_00490720  (8 байт)
void Unwind_00490720(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x70));
  return;
}

// ===== 0x490728  FUN_00490728  (8 байт)
void Unwind_00490728(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x68));
  return;
}

// ===== 0x490730  FUN_00490730  (8 байт)
void Unwind_00490730(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x60));
  return;
}

// ===== 0x490738  FUN_00490738  (8 байт)
void Unwind_00490738(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x58));
  return;
}

// ===== 0x490740  FUN_00490740  (8 байт)
void Unwind_00490740(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x50));
  return;
}

// ===== 0x490748  FUN_00490748  (8 байт)
void Unwind_00490748(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x490750  FUN_00490750  (8 байт)
void Unwind_00490750(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x490758  FUN_00490758  (8 байт)
void Unwind_00490758(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x490760  FUN_00490760  (8 байт)
void Unwind_00490760(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x490768  FUN_00490768  (8 байт)
void Unwind_00490768(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x490770  FUN_00490770  (8 байт)
void Unwind_00490770(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x490778  FUN_00490778  (8 байт)
void Unwind_00490778(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x490780  FUN_00490780  (11 байт)
void Unwind_00490780(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x128));
  return;
}

// ===== 0x49078b  FUN_0049078b  (11 байт)
void Unwind_0049078b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x11c));
  return;
}

// ===== 0x4907a0  FUN_004907a0  (8 байт)
void Unwind_004907a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4907a8  FUN_004907a8  (23 байт)
void Unwind_004907a8(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x4907d0  FUN_004907d0  (8 байт)
void Unwind_004907d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x4907d8  FUN_004907d8  (8 байт)
void Unwind_004907d8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x4907e0  FUN_004907e0  (8 байт)
void Unwind_004907e0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4907e8  FUN_004907e8  (8 байт)
void Unwind_004907e8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x490800  FUN_00490800  (11 байт)
void Unwind_00490800(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x490820  FUN_00490820  (8 байт)
void Unwind_00490820(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x490828  FUN_00490828  (8 байт)
void Unwind_00490828(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x490830  FUN_00490830  (11 байт)
void Unwind_00490830(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xc4));
  return;
}

// ===== 0x49083b  FUN_0049083b  (11 байт)
void Unwind_0049083b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xc0));
  return;
}

// ===== 0x490846  FUN_00490846  (8 байт)
void Unwind_00490846(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x6c));
  return;
}

// ===== 0x49084e  FUN_0049084e  (8 байт)
void Unwind_0049084e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x490856  FUN_00490856  (11 байт)
void Unwind_00490856(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -200));
  return;
}

// ===== 0x490861  FUN_00490861  (8 байт)
void Unwind_00490861(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x490869  FUN_00490869  (8 байт)
void Unwind_00490869(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x490871  FUN_00490871  (11 байт)
void Unwind_00490871(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xac));
  return;
}

// ===== 0x49087c  FUN_0049087c  (8 байт)
void Unwind_0049087c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x5c));
  return;
}

// ===== 0x490884  FUN_00490884  (11 байт)
void Unwind_00490884(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa4));
  return;
}

// ===== 0x49088f  FUN_0049088f  (8 байт)
void Unwind_0049088f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x490897  FUN_00490897  (11 байт)
void Unwind_00490897(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x9c));
  return;
}

// ===== 0x4908a2  FUN_004908a2  (8 байт)
void Unwind_004908a2(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x54));
  return;
}

// ===== 0x4908aa  FUN_004908aa  (11 байт)
void Unwind_004908aa(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x94));
  return;
}

// ===== 0x4908b5  FUN_004908b5  (11 байт)
void Unwind_004908b5(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0xcc));
  return;
}

// ===== 0x4908c0  FUN_004908c0  (8 байт)
void Unwind_004908c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4908c8  FUN_004908c8  (11 байт)
void Unwind_004908c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x8c));
  return;
}

// ===== 0x4908d3  FUN_004908d3  (11 байт)
void Unwind_004908d3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -200));
  return;
}

// ===== 0x4908de  FUN_004908de  (8 байт)
void Unwind_004908de(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x4908e6  FUN_004908e6  (11 байт)
void Unwind_004908e6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x84));
  return;
}

// ===== 0x4908f1  FUN_004908f1  (8 байт)
void Unwind_004908f1(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x4908f9  FUN_004908f9  (8 байт)
void Unwind_004908f9(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x7c));
  return;
}

// ===== 0x490901  FUN_00490901  (8 байт)
void Unwind_00490901(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x490909  FUN_00490909  (8 байт)
void Unwind_00490909(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x74));
  return;
}

// ===== 0x490911  FUN_00490911  (8 байт)
void Unwind_00490911(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x490919  FUN_00490919  (11 байт)
void Unwind_00490919(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb8));
  return;
}

// ===== 0x490924  FUN_00490924  (11 байт)
void Unwind_00490924(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -200));
  return;
}

// ===== 0x49092f  FUN_0049092f  (8 байт)
void Unwind_0049092f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x490937  FUN_00490937  (8 байт)
void Unwind_00490937(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -100));
  return;
}

// ===== 0x49093f  FUN_0049093f  (11 байт)
void Unwind_0049093f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb4));
  return;
}

// ===== 0x49094a  FUN_0049094a  (11 байт)
void Unwind_0049094a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb0));
  return;
}

// ===== 0x490955  FUN_00490955  (11 байт)
void Unwind_00490955(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa8));
  return;
}

// ===== 0x490960  FUN_00490960  (11 байт)
void Unwind_00490960(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa0));
  return;
}

// ===== 0x49096b  FUN_0049096b  (11 байт)
void Unwind_0049096b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x98));
  return;
}

// ===== 0x490976  FUN_00490976  (11 байт)
void Unwind_00490976(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x90));
  return;
}

// ===== 0x490981  FUN_00490981  (11 байт)
void Unwind_00490981(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x88));
  return;
}

// ===== 0x49098c  FUN_0049098c  (8 байт)
void Unwind_0049098c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x80));
  return;
}

// ===== 0x490994  FUN_00490994  (8 байт)
void Unwind_00490994(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x78));
  return;
}

// ===== 0x49099c  FUN_0049099c  (8 байт)
void Unwind_0049099c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x70));
  return;
}

// ===== 0x4909a4  FUN_004909a4  (8 байт)
void Unwind_004909a4(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x68));
  return;
}

// ===== 0x4909ac  FUN_004909ac  (8 байт)
void Unwind_004909ac(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x60));
  return;
}

// ===== 0x4909b4  FUN_004909b4  (8 байт)
void Unwind_004909b4(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x58));
  return;
}

// ===== 0x4909bc  FUN_004909bc  (8 байт)
void Unwind_004909bc(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x50));
  return;
}

// ===== 0x4909c4  FUN_004909c4  (8 байт)
void Unwind_004909c4(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x4909cc  FUN_004909cc  (8 байт)
void Unwind_004909cc(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x4909d4  FUN_004909d4  (8 байт)
void Unwind_004909d4(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x4909dc  FUN_004909dc  (8 байт)
void Unwind_004909dc(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x4909e4  FUN_004909e4  (8 байт)
void Unwind_004909e4(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x4909ec  FUN_004909ec  (8 байт)
void Unwind_004909ec(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x4909f4  FUN_004909f4  (11 байт)
void Unwind_004909f4(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xbc));
  return;
}

// ===== 0x490a10  FUN_00490a10  (8 байт)
void Unwind_00490a10(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x490a18  FUN_00490a18  (23 байт)
void Unwind_00490a18(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x490a40  FUN_00490a40  (8 байт)
void Unwind_00490a40(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x490a48  FUN_00490a48  (8 байт)
void Unwind_00490a48(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x490a50  FUN_00490a50  (8 байт)
void Unwind_00490a50(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x490a58  FUN_00490a58  (8 байт)
void Unwind_00490a58(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x490a60  FUN_00490a60  (8 байт)
void Unwind_00490a60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x490a80  FUN_00490a80  (8 байт)
void Unwind_00490a80(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x490a88  FUN_00490a88  (8 байт)
void Unwind_00490a88(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x490a90  FUN_00490a90  (8 байт)
void Unwind_00490a90(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x490a98  FUN_00490a98  (8 байт)
void Unwind_00490a98(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x490aa0  FUN_00490aa0  (8 байт)
void Unwind_00490aa0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x490aa8  FUN_00490aa8  (8 байт)
void Unwind_00490aa8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x490ac0  FUN_00490ac0  (8 байт)
void Unwind_00490ac0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x490ac8  FUN_00490ac8  (8 байт)
void Unwind_00490ac8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x490ad0  FUN_00490ad0  (8 байт)
void Unwind_00490ad0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x490ad8  FUN_00490ad8  (8 байт)
void Unwind_00490ad8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x490af0  FUN_00490af0  (8 байт)
void Unwind_00490af0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x490af8  FUN_00490af8  (8 байт)
void Unwind_00490af8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x490b00  FUN_00490b00  (8 байт)
void Unwind_00490b00(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x490b08  FUN_00490b08  (8 байт)
void Unwind_00490b08(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x490b10  FUN_00490b10  (8 байт)
void Unwind_00490b10(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x490b18  FUN_00490b18  (8 байт)
void Unwind_00490b18(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x490b20  FUN_00490b20  (8 байт)
void Unwind_00490b20(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x490b28  FUN_00490b28  (8 байт)
void Unwind_00490b28(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x490b30  FUN_00490b30  (8 байт)
void Unwind_00490b30(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x490b38  FUN_00490b38  (8 байт)
void Unwind_00490b38(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x490b40  FUN_00490b40  (8 байт)
void Unwind_00490b40(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x490b48  FUN_00490b48  (8 байт)
void Unwind_00490b48(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x490b50  FUN_00490b50  (8 байт)
void Unwind_00490b50(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x490b58  FUN_00490b58  (8 байт)
void Unwind_00490b58(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x490b60  FUN_00490b60  (8 байт)
void Unwind_00490b60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x490b68  FUN_00490b68  (8 байт)
void Unwind_00490b68(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x490b70  FUN_00490b70  (8 байт)
void Unwind_00490b70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x490b78  FUN_00490b78  (8 байт)
void Unwind_00490b78(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x490b80  FUN_00490b80  (8 байт)
void Unwind_00490b80(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x490b88  FUN_00490b88  (8 байт)
void Unwind_00490b88(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x490b90  FUN_00490b90  (8 байт)
void Unwind_00490b90(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x490b98  FUN_00490b98  (8 байт)
void Unwind_00490b98(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x490ba0  FUN_00490ba0  (8 байт)
void Unwind_00490ba0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x490ba8  FUN_00490ba8  (8 байт)
void Unwind_00490ba8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x490bb0  FUN_00490bb0  (8 байт)
void Unwind_00490bb0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x490bb8  FUN_00490bb8  (8 байт)
void Unwind_00490bb8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x490bc0  FUN_00490bc0  (8 байт)
void Unwind_00490bc0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x490bc8  FUN_00490bc8  (8 байт)
void Unwind_00490bc8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x490bd0  FUN_00490bd0  (8 байт)
void Unwind_00490bd0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x490bd8  FUN_00490bd8  (8 байт)
void Unwind_00490bd8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x490be0  FUN_00490be0  (8 байт)
void Unwind_00490be0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x490be8  FUN_00490be8  (8 байт)
void Unwind_00490be8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x490bf0  FUN_00490bf0  (8 байт)
void Unwind_00490bf0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x490c10  FUN_00490c10  (8 байт)
void Unwind_00490c10(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x490c18  FUN_00490c18  (8 байт)
void Unwind_00490c18(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x490c20  FUN_00490c20  (11 байт)
void Unwind_00490c20(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x104));
  return;
}

// ===== 0x490c2b  FUN_00490c2b  (11 байт)
void Unwind_00490c2b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x100));
  return;
}

// ===== 0x490c36  FUN_00490c36  (11 байт)
void Unwind_00490c36(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xfc));
  return;
}

// ===== 0x490c41  FUN_00490c41  (8 байт)
void Unwind_00490c41(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x490c49  FUN_00490c49  (8 байт)
void Unwind_00490c49(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x490c51  FUN_00490c51  (8 байт)
void Unwind_00490c51(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x490c59  FUN_00490c59  (11 байт)
void Unwind_00490c59(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xec));
  return;
}

// ===== 0x490c64  FUN_00490c64  (8 байт)
void Unwind_00490c64(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x7c));
  return;
}

// ===== 0x490c6c  FUN_00490c6c  (11 байт)
void Unwind_00490c6c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xe4));
  return;
}

// ===== 0x490c77  FUN_00490c77  (8 байт)
void Unwind_00490c77(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x490c7f  FUN_00490c7f  (11 байт)
void Unwind_00490c7f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xdc));
  return;
}

// ===== 0x490c8a  FUN_00490c8a  (8 байт)
void Unwind_00490c8a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x74));
  return;
}

// ===== 0x490c92  FUN_00490c92  (11 байт)
void Unwind_00490c92(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xd4));
  return;
}

// ===== 0x490c9d  FUN_00490c9d  (8 байт)
void Unwind_00490c9d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x490ca5  FUN_00490ca5  (11 байт)
void Unwind_00490ca5(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xcc));
  return;
}

// ===== 0x490cb0  FUN_00490cb0  (8 байт)
void Unwind_00490cb0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x6c));
  return;
}

// ===== 0x490cb8  FUN_00490cb8  (11 байт)
void Unwind_00490cb8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xc4));
  return;
}

// ===== 0x490cc3  FUN_00490cc3  (8 байт)
void Unwind_00490cc3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x490ccb  FUN_00490ccb  (11 байт)
void Unwind_00490ccb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xbc));
  return;
}

// ===== 0x490cd6  FUN_00490cd6  (8 байт)
void Unwind_00490cd6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -100));
  return;
}

// ===== 0x490cde  FUN_00490cde  (11 байт)
void Unwind_00490cde(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb4));
  return;
}

// ===== 0x490ce9  FUN_00490ce9  (8 байт)
void Unwind_00490ce9(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x490cf1  FUN_00490cf1  (11 байт)
void Unwind_00490cf1(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xac));
  return;
}

// ===== 0x490cfc  FUN_00490cfc  (8 байт)
void Unwind_00490cfc(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x5c));
  return;
}

// ===== 0x490d04  FUN_00490d04  (11 байт)
void Unwind_00490d04(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa4));
  return;
}

// ===== 0x490d0f  FUN_00490d0f  (8 байт)
void Unwind_00490d0f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x490d17  FUN_00490d17  (11 байт)
void Unwind_00490d17(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x9c));
  return;
}

// ===== 0x490d22  FUN_00490d22  (8 байт)
void Unwind_00490d22(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x54));
  return;
}

// ===== 0x490d2a  FUN_00490d2a  (11 байт)
void Unwind_00490d2a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x94));
  return;
}

// ===== 0x490d35  FUN_00490d35  (8 байт)
void Unwind_00490d35(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x490d3d  FUN_00490d3d  (11 байт)
void Unwind_00490d3d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x8c));
  return;
}

// ===== 0x490d48  FUN_00490d48  (11 байт)
void Unwind_00490d48(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xf4));
  return;
}

// ===== 0x490d53  FUN_00490d53  (11 байт)
void Unwind_00490d53(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x84));
  return;
}

// ===== 0x490d5e  FUN_00490d5e  (8 байт)
void Unwind_00490d5e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x490d66  FUN_00490d66  (11 байт)
void Unwind_00490d66(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xf0));
  return;
}

// ===== 0x490d71  FUN_00490d71  (11 байт)
void Unwind_00490d71(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xe8));
  return;
}

// ===== 0x490d7c  FUN_00490d7c  (11 байт)
void Unwind_00490d7c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xe0));
  return;
}

// ===== 0x490d87  FUN_00490d87  (11 байт)
void Unwind_00490d87(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xd8));
  return;
}

// ===== 0x490d92  FUN_00490d92  (11 байт)
void Unwind_00490d92(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xd0));
  return;
}

// ===== 0x490d9d  FUN_00490d9d  (11 байт)
void Unwind_00490d9d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -200));
  return;
}

// ===== 0x490da8  FUN_00490da8  (11 байт)
void Unwind_00490da8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xfc));
  return;
}

// ===== 0x490db3  FUN_00490db3  (11 байт)
void Unwind_00490db3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xc0));
  return;
}

// ===== 0x490dbe  FUN_00490dbe  (11 байт)
void Unwind_00490dbe(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb8));
  return;
}

// ===== 0x490dc9  FUN_00490dc9  (11 байт)
void Unwind_00490dc9(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb0));
  return;
}

// ===== 0x490dd4  FUN_00490dd4  (11 байт)
void Unwind_00490dd4(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa8));
  return;
}

// ===== 0x490ddf  FUN_00490ddf  (11 байт)
void Unwind_00490ddf(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa0));
  return;
}

// ===== 0x490dea  FUN_00490dea  (11 байт)
void Unwind_00490dea(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x98));
  return;
}

// ===== 0x490df5  FUN_00490df5  (11 байт)
void Unwind_00490df5(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x90));
  return;
}

// ===== 0x490e00  FUN_00490e00  (11 байт)
void Unwind_00490e00(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x88));
  return;
}

// ===== 0x490e0b  FUN_00490e0b  (8 байт)
void Unwind_00490e0b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x80));
  return;
}

// ===== 0x490e13  FUN_00490e13  (8 байт)
void Unwind_00490e13(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x78));
  return;
}

// ===== 0x490e1b  FUN_00490e1b  (8 байт)
void Unwind_00490e1b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x70));
  return;
}

// ===== 0x490e23  FUN_00490e23  (8 байт)
void Unwind_00490e23(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x68));
  return;
}

// ===== 0x490e2b  FUN_00490e2b  (8 байт)
void Unwind_00490e2b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x60));
  return;
}

// ===== 0x490e33  FUN_00490e33  (8 байт)
void Unwind_00490e33(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x58));
  return;
}

// ===== 0x490e3b  FUN_00490e3b  (8 байт)
void Unwind_00490e3b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x50));
  return;
}

// ===== 0x490e43  FUN_00490e43  (8 байт)
void Unwind_00490e43(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x490e4b  FUN_00490e4b  (8 байт)
void Unwind_00490e4b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x490e53  FUN_00490e53  (8 байт)
void Unwind_00490e53(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x490e5b  FUN_00490e5b  (8 байт)
void Unwind_00490e5b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x490e63  FUN_00490e63  (8 байт)
void Unwind_00490e63(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x490e6b  FUN_00490e6b  (8 байт)
void Unwind_00490e6b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x490e73  FUN_00490e73  (11 байт)
void Unwind_00490e73(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x108));
  return;
}

// ===== 0x490e7e  FUN_00490e7e  (11 байт)
void Unwind_00490e7e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xf8));
  return;
}

// ===== 0x490ea0  FUN_00490ea0  (8 байт)
void Unwind_00490ea0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x490ea8  FUN_00490ea8  (23 байт)
void Unwind_00490ea8(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x490ed0  FUN_00490ed0  (8 байт)
void Unwind_00490ed0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x490ef0  FUN_00490ef0  (8 байт)
void Unwind_00490ef0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x490ef8  FUN_00490ef8  (8 байт)
void Unwind_00490ef8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x490f00  FUN_00490f00  (8 байт)
void Unwind_00490f00(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x490f08  FUN_00490f08  (8 байт)
void Unwind_00490f08(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x490f10  FUN_00490f10  (8 байт)
void Unwind_00490f10(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x490f18  FUN_00490f18  (8 байт)
void Unwind_00490f18(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x490f20  FUN_00490f20  (8 байт)
void Unwind_00490f20(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x490f28  FUN_00490f28  (8 байт)
void Unwind_00490f28(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x490f30  FUN_00490f30  (8 байт)
void Unwind_00490f30(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x490f38  FUN_00490f38  (8 байт)
void Unwind_00490f38(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x490f50  FUN_00490f50  (8 байт)
void Unwind_00490f50(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x490f58  FUN_00490f58  (8 байт)
void Unwind_00490f58(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x490f60  FUN_00490f60  (8 байт)
void Unwind_00490f60(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x490f68  FUN_00490f68  (8 байт)
void Unwind_00490f68(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x490f80  FUN_00490f80  (8 байт)
void Unwind_00490f80(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x490f88  FUN_00490f88  (8 байт)
void Unwind_00490f88(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x490f90  FUN_00490f90  (8 байт)
void Unwind_00490f90(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x490f98  FUN_00490f98  (8 байт)
void Unwind_00490f98(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x490fa0  FUN_00490fa0  (8 байт)
void Unwind_00490fa0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x490fa8  FUN_00490fa8  (8 байт)
void Unwind_00490fa8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x490fb0  FUN_00490fb0  (8 байт)
void Unwind_00490fb0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x490fb8  FUN_00490fb8  (8 байт)
void Unwind_00490fb8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x490fc0  FUN_00490fc0  (8 байт)
void Unwind_00490fc0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x490fc8  FUN_00490fc8  (8 байт)
void Unwind_00490fc8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x490fd0  FUN_00490fd0  (8 байт)
void Unwind_00490fd0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x490fd8  FUN_00490fd8  (8 байт)
void Unwind_00490fd8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x490fe0  FUN_00490fe0  (8 байт)
void Unwind_00490fe0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x491000  FUN_00491000  (8 байт)
void Unwind_00491000(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x491008  FUN_00491008  (8 байт)
void Unwind_00491008(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x491010  FUN_00491010  (11 байт)
void Unwind_00491010(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1a8));
  return;
}

// ===== 0x49101b  FUN_0049101b  (11 байт)
void Unwind_0049101b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1b0));
  return;
}

// ===== 0x491026  FUN_00491026  (11 байт)
void Unwind_00491026(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1ac));
  return;
}

// ===== 0x491031  FUN_00491031  (8 байт)
void Unwind_00491031(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x491039  FUN_00491039  (8 байт)
void Unwind_00491039(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x491041  FUN_00491041  (8 байт)
void Unwind_00491041(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x491049  FUN_00491049  (11 байт)
void Unwind_00491049(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xd4));
  return;
}

// ===== 0x491054  FUN_00491054  (11 байт)
void Unwind_00491054(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x194));
  return;
}

// ===== 0x49105f  FUN_0049105f  (8 байт)
void Unwind_0049105f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x491067  FUN_00491067  (11 байт)
void Unwind_00491067(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18c));
  return;
}

// ===== 0x491072  FUN_00491072  (11 байт)
void Unwind_00491072(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xcc));
  return;
}

// ===== 0x49107d  FUN_0049107d  (11 байт)
void Unwind_0049107d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x184));
  return;
}

// ===== 0x491088  FUN_00491088  (8 байт)
void Unwind_00491088(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x6c));
  return;
}

// ===== 0x491090  FUN_00491090  (11 байт)
void Unwind_00491090(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x17c));
  return;
}

// ===== 0x49109b  FUN_0049109b  (11 байт)
void Unwind_0049109b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xc4));
  return;
}

// ===== 0x4910a6  FUN_004910a6  (11 байт)
void Unwind_004910a6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x174));
  return;
}

// ===== 0x4910b1  FUN_004910b1  (8 байт)
void Unwind_004910b1(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x4910b9  FUN_004910b9  (11 байт)
void Unwind_004910b9(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x16c));
  return;
}

// ===== 0x4910c4  FUN_004910c4  (11 байт)
void Unwind_004910c4(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1b8));
  return;
}

// ===== 0x4910cf  FUN_004910cf  (11 байт)
void Unwind_004910cf(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xbc));
  return;
}

// ===== 0x4910da  FUN_004910da  (11 байт)
void Unwind_004910da(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x164));
  return;
}

// ===== 0x4910e5  FUN_004910e5  (8 байт)
void Unwind_004910e5(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -100));
  return;
}

// ===== 0x4910ed  FUN_004910ed  (11 байт)
void Unwind_004910ed(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x15c));
  return;
}

// ===== 0x4910f8  FUN_004910f8  (11 байт)
void Unwind_004910f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb4));
  return;
}

// ===== 0x491103  FUN_00491103  (11 байт)
void Unwind_00491103(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x154));
  return;
}

// ===== 0x49110e  FUN_0049110e  (8 байт)
void Unwind_0049110e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x491116  FUN_00491116  (11 байт)
void Unwind_00491116(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14c));
  return;
}

// ===== 0x491121  FUN_00491121  (11 байт)
void Unwind_00491121(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xac));
  return;
}

// ===== 0x49112c  FUN_0049112c  (11 байт)
void Unwind_0049112c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x144));
  return;
}

// ===== 0x491137  FUN_00491137  (11 байт)
void Unwind_00491137(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1ac));
  return;
}

// ===== 0x491142  FUN_00491142  (8 байт)
void Unwind_00491142(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x5c));
  return;
}

// ===== 0x49114a  FUN_0049114a  (11 байт)
void Unwind_0049114a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x13c));
  return;
}

// ===== 0x491155  FUN_00491155  (11 байт)
void Unwind_00491155(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa4));
  return;
}

// ===== 0x491160  FUN_00491160  (11 байт)
void Unwind_00491160(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x134));
  return;
}

// ===== 0x49116b  FUN_0049116b  (8 байт)
void Unwind_0049116b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x491173  FUN_00491173  (11 байт)
void Unwind_00491173(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -300));
  return;
}

// ===== 0x49117e  FUN_0049117e  (11 байт)
void Unwind_0049117e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x9c));
  return;
}

// ===== 0x491189  FUN_00491189  (11 байт)
void Unwind_00491189(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x124));
  return;
}

// ===== 0x491194  FUN_00491194  (8 байт)
void Unwind_00491194(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x54));
  return;
}

// ===== 0x49119c  FUN_0049119c  (11 байт)
void Unwind_0049119c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x11c));
  return;
}

// ===== 0x4911a7  FUN_004911a7  (11 байт)
void Unwind_004911a7(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x94));
  return;
}

// ===== 0x4911b2  FUN_004911b2  (11 байт)
void Unwind_004911b2(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1ac));
  return;
}

// ===== 0x4911bd  FUN_004911bd  (11 байт)
void Unwind_004911bd(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x114));
  return;
}

// ===== 0x4911c8  FUN_004911c8  (8 байт)
void Unwind_004911c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4911d0  FUN_004911d0  (11 байт)
void Unwind_004911d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10c));
  return;
}

// ===== 0x4911db  FUN_004911db  (11 байт)
void Unwind_004911db(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x8c));
  return;
}

// ===== 0x4911e6  FUN_004911e6  (11 байт)
void Unwind_004911e6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x104));
  return;
}

// ===== 0x4911f1  FUN_004911f1  (8 байт)
void Unwind_004911f1(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x4911f9  FUN_004911f9  (11 байт)
void Unwind_004911f9(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xfc));
  return;
}

// ===== 0x491204  FUN_00491204  (11 байт)
void Unwind_00491204(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x84));
  return;
}

// ===== 0x49120f  FUN_0049120f  (11 байт)
void Unwind_0049120f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xf4));
  return;
}

// ===== 0x49121a  FUN_0049121a  (8 байт)
void Unwind_0049121a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x491222  FUN_00491222  (11 байт)
void Unwind_00491222(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xec));
  return;
}

// ===== 0x49122d  FUN_0049122d  (8 байт)
void Unwind_0049122d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x7c));
  return;
}

// ===== 0x491235  FUN_00491235  (11 байт)
void Unwind_00491235(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xe4));
  return;
}

// ===== 0x491240  FUN_00491240  (11 байт)
void Unwind_00491240(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1a0));
  return;
}

// ===== 0x49124b  FUN_0049124b  (11 байт)
void Unwind_0049124b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xdc));
  return;
}

// ===== 0x491256  FUN_00491256  (11 байт)
void Unwind_00491256(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1ac));
  return;
}

// ===== 0x491261  FUN_00491261  (11 байт)
void Unwind_00491261(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1b8));
  return;
}

// ===== 0x49126c  FUN_0049126c  (8 байт)
void Unwind_0049126c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x74));
  return;
}

// ===== 0x491274  FUN_00491274  (11 байт)
void Unwind_00491274(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x19c));
  return;
}

// ===== 0x49127f  FUN_0049127f  (11 байт)
void Unwind_0049127f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x198));
  return;
}

// ===== 0x49128a  FUN_0049128a  (11 байт)
void Unwind_0049128a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -400));
  return;
}

// ===== 0x491295  FUN_00491295  (11 байт)
void Unwind_00491295(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x188));
  return;
}

// ===== 0x4912a0  FUN_004912a0  (11 байт)
void Unwind_004912a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x180));
  return;
}

// ===== 0x4912ab  FUN_004912ab  (11 байт)
void Unwind_004912ab(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x178));
  return;
}

// ===== 0x4912b6  FUN_004912b6  (11 байт)
void Unwind_004912b6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x170));
  return;
}

// ===== 0x4912c1  FUN_004912c1  (11 байт)
void Unwind_004912c1(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x168));
  return;
}

// ===== 0x4912cc  FUN_004912cc  (11 байт)
void Unwind_004912cc(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x160));
  return;
}

// ===== 0x4912d7  FUN_004912d7  (11 байт)
void Unwind_004912d7(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x158));
  return;
}

// ===== 0x4912e2  FUN_004912e2  (11 байт)
void Unwind_004912e2(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x150));
  return;
}

// ===== 0x4912ed  FUN_004912ed  (11 байт)
void Unwind_004912ed(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x148));
  return;
}

// ===== 0x4912f8  FUN_004912f8  (11 байт)
void Unwind_004912f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x140));
  return;
}

// ===== 0x491303  FUN_00491303  (11 байт)
void Unwind_00491303(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x138));
  return;
}

// ===== 0x49130e  FUN_0049130e  (11 байт)
void Unwind_0049130e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x130));
  return;
}

// ===== 0x491319  FUN_00491319  (11 байт)
void Unwind_00491319(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x128));
  return;
}

// ===== 0x491324  FUN_00491324  (11 байт)
void Unwind_00491324(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x120));
  return;
}

// ===== 0x49132f  FUN_0049132f  (11 байт)
void Unwind_0049132f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x118));
  return;
}

// ===== 0x49133a  FUN_0049133a  (11 байт)
void Unwind_0049133a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x110));
  return;
}

// ===== 0x491345  FUN_00491345  (11 байт)
void Unwind_00491345(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1b8));
  return;
}

// ===== 0x491350  FUN_00491350  (11 байт)
void Unwind_00491350(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x108));
  return;
}

// ===== 0x49135b  FUN_0049135b  (11 байт)
void Unwind_0049135b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x100));
  return;
}

// ===== 0x491366  FUN_00491366  (11 байт)
void Unwind_00491366(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xf8));
  return;
}

// ===== 0x491371  FUN_00491371  (11 байт)
void Unwind_00491371(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xf0));
  return;
}

// ===== 0x49137c  FUN_0049137c  (11 байт)
void Unwind_0049137c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xe8));
  return;
}

// ===== 0x491387  FUN_00491387  (11 байт)
void Unwind_00491387(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xe0));
  return;
}

// ===== 0x491392  FUN_00491392  (11 байт)
void Unwind_00491392(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xd8));
  return;
}

// ===== 0x49139d  FUN_0049139d  (11 байт)
void Unwind_0049139d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xd0));
  return;
}

// ===== 0x4913a8  FUN_004913a8  (11 байт)
void Unwind_004913a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -200));
  return;
}

// ===== 0x4913b3  FUN_004913b3  (11 байт)
void Unwind_004913b3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xc0));
  return;
}

// ===== 0x4913be  FUN_004913be  (11 байт)
void Unwind_004913be(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb8));
  return;
}

// ===== 0x4913c9  FUN_004913c9  (11 байт)
void Unwind_004913c9(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb0));
  return;
}

// ===== 0x4913d4  FUN_004913d4  (11 байт)
void Unwind_004913d4(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa8));
  return;
}

// ===== 0x4913df  FUN_004913df  (11 байт)
void Unwind_004913df(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa0));
  return;
}

// ===== 0x4913ea  FUN_004913ea  (11 байт)
void Unwind_004913ea(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x98));
  return;
}

// ===== 0x4913f5  FUN_004913f5  (11 байт)
void Unwind_004913f5(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x90));
  return;
}

// ===== 0x491400  FUN_00491400  (11 байт)
void Unwind_00491400(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x88));
  return;
}

// ===== 0x49140b  FUN_0049140b  (11 байт)
void Unwind_0049140b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1ac));
  return;
}

// ===== 0x491416  FUN_00491416  (8 байт)
void Unwind_00491416(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x80));
  return;
}

// ===== 0x49141e  FUN_0049141e  (8 байт)
void Unwind_0049141e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x78));
  return;
}

// ===== 0x491426  FUN_00491426  (8 байт)
void Unwind_00491426(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x70));
  return;
}

// ===== 0x49142e  FUN_0049142e  (8 байт)
void Unwind_0049142e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x68));
  return;
}

// ===== 0x491436  FUN_00491436  (8 байт)
void Unwind_00491436(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x60));
  return;
}

// ===== 0x49143e  FUN_0049143e  (8 байт)
void Unwind_0049143e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x58));
  return;
}

// ===== 0x491446  FUN_00491446  (8 байт)
void Unwind_00491446(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x50));
  return;
}

// ===== 0x49144e  FUN_0049144e  (8 байт)
void Unwind_0049144e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x491456  FUN_00491456  (8 байт)
void Unwind_00491456(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x49145e  FUN_0049145e  (8 байт)
void Unwind_0049145e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x491466  FUN_00491466  (8 байт)
void Unwind_00491466(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x49146e  FUN_0049146e  (8 байт)
void Unwind_0049146e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x491476  FUN_00491476  (8 байт)
void Unwind_00491476(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x49147e  FUN_0049147e  (11 байт)
void Unwind_0049147e(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1b4));
  return;
}

// ===== 0x491489  FUN_00491489  (11 байт)
void Unwind_00491489(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1a4));
  return;
}

// ===== 0x4914a0  FUN_004914a0  (8 байт)
void Unwind_004914a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4914a8  FUN_004914a8  (8 байт)
void Unwind_004914a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4914b0  FUN_004914b0  (23 байт)
void Unwind_004914b0(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x4914e0  FUN_004914e0  (11 байт)
void Unwind_004914e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x491500  FUN_00491500  (8 байт)
void Unwind_00491500(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x491508  FUN_00491508  (8 байт)
void Unwind_00491508(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x491510  FUN_00491510  (8 байт)
void Unwind_00491510(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x491518  FUN_00491518  (8 байт)
void Unwind_00491518(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x491530  FUN_00491530  (11 байт)
void Unwind_00491530(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x491550  FUN_00491550  (11 байт)
void Unwind_00491550(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x491570  FUN_00491570  (8 байт)
void Unwind_00491570(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x491578  FUN_00491578  (8 байт)
void Unwind_00491578(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x491580  FUN_00491580  (8 байт)
void Unwind_00491580(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x491588  FUN_00491588  (8 байт)
void Unwind_00491588(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x491590  FUN_00491590  (8 байт)
void Unwind_00491590(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x491598  FUN_00491598  (8 байт)
void Unwind_00491598(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4915a0  FUN_004915a0  (8 байт)
void Unwind_004915a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4915a8  FUN_004915a8  (8 байт)
void Unwind_004915a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x4915b0  FUN_004915b0  (8 байт)
void Unwind_004915b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4915b8  FUN_004915b8  (8 байт)
void Unwind_004915b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4915c0  FUN_004915c0  (8 байт)
void Unwind_004915c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x4915c8  FUN_004915c8  (8 байт)
void Unwind_004915c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4915d0  FUN_004915d0  (8 байт)
void Unwind_004915d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4915d8  FUN_004915d8  (8 байт)
void Unwind_004915d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4915e0  FUN_004915e0  (8 байт)
void Unwind_004915e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x491600  FUN_00491600  (8 байт)
void Unwind_00491600(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x491608  FUN_00491608  (8 байт)
void Unwind_00491608(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x491610  FUN_00491610  (11 байт)
void Unwind_00491610(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1a0));
  return;
}

// ===== 0x49161b  FUN_0049161b  (11 байт)
void Unwind_0049161b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x19c));
  return;
}

// ===== 0x491626  FUN_00491626  (11 байт)
void Unwind_00491626(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x134));
  return;
}

// ===== 0x491631  FUN_00491631  (11 байт)
void Unwind_00491631(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xdc));
  return;
}

// ===== 0x49163c  FUN_0049163c  (8 байт)
void Unwind_0049163c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x491644  FUN_00491644  (8 байт)
void Unwind_00491644(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x49164c  FUN_0049164c  (11 байт)
void Unwind_0049164c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18c));
  return;
}

// ===== 0x491657  FUN_00491657  (11 байт)
void Unwind_00491657(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xcc));
  return;
}

// ===== 0x491662  FUN_00491662  (11 байт)
void Unwind_00491662(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x184));
  return;
}

// ===== 0x49166d  FUN_0049166d  (8 байт)
void Unwind_0049166d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x6c));
  return;
}

// ===== 0x491675  FUN_00491675  (11 байт)
void Unwind_00491675(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x17c));
  return;
}

// ===== 0x491680  FUN_00491680  (11 байт)
void Unwind_00491680(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xc4));
  return;
}

// ===== 0x49168b  FUN_0049168b  (11 байт)
void Unwind_0049168b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x174));
  return;
}

// ===== 0x491696  FUN_00491696  (8 байт)
void Unwind_00491696(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x49169e  FUN_0049169e  (11 байт)
void Unwind_0049169e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x16c));
  return;
}

// ===== 0x4916a9  FUN_004916a9  (11 байт)
void Unwind_004916a9(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xbc));
  return;
}

// ===== 0x4916b4  FUN_004916b4  (11 байт)
void Unwind_004916b4(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x164));
  return;
}

// ===== 0x4916bf  FUN_004916bf  (8 байт)
void Unwind_004916bf(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -100));
  return;
}

// ===== 0x4916c7  FUN_004916c7  (11 байт)
void Unwind_004916c7(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x15c));
  return;
}

// ===== 0x4916d2  FUN_004916d2  (11 байт)
void Unwind_004916d2(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb4));
  return;
}

// ===== 0x4916dd  FUN_004916dd  (11 байт)
void Unwind_004916dd(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x154));
  return;
}

// ===== 0x4916e8  FUN_004916e8  (8 байт)
void Unwind_004916e8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x4916f0  FUN_004916f0  (11 байт)
void Unwind_004916f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14c));
  return;
}

// ===== 0x4916fb  FUN_004916fb  (11 байт)
void Unwind_004916fb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xac));
  return;
}

// ===== 0x491706  FUN_00491706  (11 байт)
void Unwind_00491706(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x144));
  return;
}

// ===== 0x491711  FUN_00491711  (8 байт)
void Unwind_00491711(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x5c));
  return;
}

// ===== 0x491719  FUN_00491719  (11 байт)
void Unwind_00491719(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x13c));
  return;
}

// ===== 0x491724  FUN_00491724  (11 байт)
void Unwind_00491724(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1a8));
  return;
}

// ===== 0x49172f  FUN_0049172f  (11 байт)
void Unwind_0049172f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa4));
  return;
}

// ===== 0x49173a  FUN_0049173a  (8 байт)
void Unwind_0049173a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x491742  FUN_00491742  (11 байт)
void Unwind_00491742(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -300));
  return;
}

// ===== 0x49174d  FUN_0049174d  (11 байт)
void Unwind_0049174d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x9c));
  return;
}

// ===== 0x491758  FUN_00491758  (11 байт)
void Unwind_00491758(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x124));
  return;
}

// ===== 0x491763  FUN_00491763  (8 байт)
void Unwind_00491763(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x54));
  return;
}

// ===== 0x49176b  FUN_0049176b  (11 байт)
void Unwind_0049176b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x11c));
  return;
}

// ===== 0x491776  FUN_00491776  (11 байт)
void Unwind_00491776(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x94));
  return;
}

// ===== 0x491781  FUN_00491781  (11 байт)
void Unwind_00491781(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x114));
  return;
}

// ===== 0x49178c  FUN_0049178c  (8 байт)
void Unwind_0049178c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x491794  FUN_00491794  (11 байт)
void Unwind_00491794(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10c));
  return;
}

// ===== 0x49179f  FUN_0049179f  (11 байт)
void Unwind_0049179f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x8c));
  return;
}

// ===== 0x4917aa  FUN_004917aa  (11 байт)
void Unwind_004917aa(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1a8));
  return;
}

// ===== 0x4917b5  FUN_004917b5  (11 байт)
void Unwind_004917b5(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x104));
  return;
}

// ===== 0x4917c0  FUN_004917c0  (8 байт)
void Unwind_004917c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x4917c8  FUN_004917c8  (11 байт)
void Unwind_004917c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xfc));
  return;
}

// ===== 0x4917d3  FUN_004917d3  (11 байт)
void Unwind_004917d3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x84));
  return;
}

// ===== 0x4917de  FUN_004917de  (11 байт)
void Unwind_004917de(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xf4));
  return;
}

// ===== 0x4917e9  FUN_004917e9  (8 байт)
void Unwind_004917e9(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x4917f1  FUN_004917f1  (11 байт)
void Unwind_004917f1(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xec));
  return;
}

// ===== 0x4917fc  FUN_004917fc  (8 байт)
void Unwind_004917fc(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x7c));
  return;
}

// ===== 0x491804  FUN_00491804  (11 байт)
void Unwind_00491804(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xe4));
  return;
}

// ===== 0x49180f  FUN_0049180f  (8 байт)
void Unwind_0049180f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x491817  FUN_00491817  (11 байт)
void Unwind_00491817(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x194));
  return;
}

// ===== 0x491822  FUN_00491822  (11 байт)
void Unwind_00491822(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1ac));
  return;
}

// ===== 0x49182d  FUN_0049182d  (8 байт)
void Unwind_0049182d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x74));
  return;
}

// ===== 0x491835  FUN_00491835  (11 байт)
void Unwind_00491835(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1a8));
  return;
}

// ===== 0x491840  FUN_00491840  (11 байт)
void Unwind_00491840(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xd4));
  return;
}

// ===== 0x49184b  FUN_0049184b  (8 байт)
void Unwind_0049184b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x491853  FUN_00491853  (11 байт)
void Unwind_00491853(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -400));
  return;
}

// ===== 0x49185e  FUN_0049185e  (11 байт)
void Unwind_0049185e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x188));
  return;
}

// ===== 0x491869  FUN_00491869  (11 байт)
void Unwind_00491869(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x180));
  return;
}

// ===== 0x491874  FUN_00491874  (11 байт)
void Unwind_00491874(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x178));
  return;
}

// ===== 0x49187f  FUN_0049187f  (11 байт)
void Unwind_0049187f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x170));
  return;
}

// ===== 0x49188a  FUN_0049188a  (11 байт)
void Unwind_0049188a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1a8));
  return;
}

// ===== 0x491895  FUN_00491895  (11 байт)
void Unwind_00491895(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x168));
  return;
}

// ===== 0x4918a0  FUN_004918a0  (11 байт)
void Unwind_004918a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x160));
  return;
}

// ===== 0x4918ab  FUN_004918ab  (11 байт)
void Unwind_004918ab(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x158));
  return;
}

// ===== 0x4918b6  FUN_004918b6  (11 байт)
void Unwind_004918b6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x150));
  return;
}

// ===== 0x4918c1  FUN_004918c1  (11 байт)
void Unwind_004918c1(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1ac));
  return;
}

// ===== 0x4918cc  FUN_004918cc  (11 байт)
void Unwind_004918cc(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x148));
  return;
}

// ===== 0x4918d7  FUN_004918d7  (11 байт)
void Unwind_004918d7(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x140));
  return;
}

// ===== 0x4918e2  FUN_004918e2  (11 байт)
void Unwind_004918e2(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x138));
  return;
}

// ===== 0x4918ed  FUN_004918ed  (11 байт)
void Unwind_004918ed(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x130));
  return;
}

// ===== 0x4918f8  FUN_004918f8  (11 байт)
void Unwind_004918f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x128));
  return;
}

// ===== 0x491903  FUN_00491903  (11 байт)
void Unwind_00491903(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x120));
  return;
}

// ===== 0x49190e  FUN_0049190e  (11 байт)
void Unwind_0049190e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x118));
  return;
}

// ===== 0x491919  FUN_00491919  (11 байт)
void Unwind_00491919(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x110));
  return;
}

// ===== 0x491924  FUN_00491924  (11 байт)
void Unwind_00491924(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x108));
  return;
}

// ===== 0x49192f  FUN_0049192f  (11 байт)
void Unwind_0049192f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x100));
  return;
}

// ===== 0x49193a  FUN_0049193a  (11 байт)
void Unwind_0049193a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xf8));
  return;
}

// ===== 0x491945  FUN_00491945  (11 байт)
void Unwind_00491945(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xf0));
  return;
}

// ===== 0x491950  FUN_00491950  (11 байт)
void Unwind_00491950(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xe8));
  return;
}

// ===== 0x49195b  FUN_0049195b  (11 байт)
void Unwind_0049195b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xe0));
  return;
}

// ===== 0x491966  FUN_00491966  (11 байт)
void Unwind_00491966(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xd8));
  return;
}

// ===== 0x491971  FUN_00491971  (11 байт)
void Unwind_00491971(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xd0));
  return;
}

// ===== 0x49197c  FUN_0049197c  (11 байт)
void Unwind_0049197c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -200));
  return;
}

// ===== 0x491987  FUN_00491987  (11 байт)
void Unwind_00491987(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xc0));
  return;
}

// ===== 0x491992  FUN_00491992  (11 байт)
void Unwind_00491992(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb8));
  return;
}

// ===== 0x49199d  FUN_0049199d  (11 байт)
void Unwind_0049199d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1a8));
  return;
}

// ===== 0x4919a8  FUN_004919a8  (11 байт)
void Unwind_004919a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb0));
  return;
}

// ===== 0x4919b3  FUN_004919b3  (11 байт)
void Unwind_004919b3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa8));
  return;
}

// ===== 0x4919be  FUN_004919be  (11 байт)
void Unwind_004919be(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa0));
  return;
}

// ===== 0x4919c9  FUN_004919c9  (11 байт)
void Unwind_004919c9(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x98));
  return;
}

// ===== 0x4919d4  FUN_004919d4  (11 байт)
void Unwind_004919d4(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x90));
  return;
}

// ===== 0x4919df  FUN_004919df  (11 байт)
void Unwind_004919df(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x88));
  return;
}

// ===== 0x4919ea  FUN_004919ea  (11 байт)
void Unwind_004919ea(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1ac));
  return;
}

// ===== 0x4919f5  FUN_004919f5  (8 байт)
void Unwind_004919f5(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x80));
  return;
}

// ===== 0x4919fd  FUN_004919fd  (11 байт)
void Unwind_004919fd(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1ac));
  return;
}

// ===== 0x491a08  FUN_00491a08  (11 байт)
void Unwind_00491a08(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1a8));
  return;
}

// ===== 0x491a13  FUN_00491a13  (11 байт)
void Unwind_00491a13(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1a4));
  return;
}

// ===== 0x491a1e  FUN_00491a1e  (8 байт)
void Unwind_00491a1e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x78));
  return;
}

// ===== 0x491a26  FUN_00491a26  (11 байт)
void Unwind_00491a26(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1a4));
  return;
}

// ===== 0x491a31  FUN_00491a31  (11 байт)
void Unwind_00491a31(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1ac));
  return;
}

// ===== 0x491a3c  FUN_00491a3c  (11 байт)
void Unwind_00491a3c(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1a8));
  return;
}

// ===== 0x491a47  FUN_00491a47  (8 байт)
void Unwind_00491a47(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x70));
  return;
}

// ===== 0x491a4f  FUN_00491a4f  (8 байт)
void Unwind_00491a4f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x68));
  return;
}

// ===== 0x491a57  FUN_00491a57  (8 байт)
void Unwind_00491a57(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x60));
  return;
}

// ===== 0x491a5f  FUN_00491a5f  (8 байт)
void Unwind_00491a5f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x58));
  return;
}

// ===== 0x491a67  FUN_00491a67  (8 байт)
void Unwind_00491a67(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x50));
  return;
}

// ===== 0x491a6f  FUN_00491a6f  (8 байт)
void Unwind_00491a6f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x491a77  FUN_00491a77  (8 байт)
void Unwind_00491a77(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x491a7f  FUN_00491a7f  (8 байт)
void Unwind_00491a7f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x491a87  FUN_00491a87  (8 байт)
void Unwind_00491a87(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x491a8f  FUN_00491a8f  (8 байт)
void Unwind_00491a8f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x491a97  FUN_00491a97  (11 байт)
void Unwind_00491a97(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1a4));
  return;
}

// ===== 0x491aa2  FUN_00491aa2  (11 байт)
void Unwind_00491aa2(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1ac));
  return;
}

// ===== 0x491aad  FUN_00491aad  (11 байт)
void Unwind_00491aad(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1a8));
  return;
}

// ===== 0x491ab8  FUN_00491ab8  (8 байт)
void Unwind_00491ab8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x491ac0  FUN_00491ac0  (11 байт)
void Unwind_00491ac0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1a4));
  return;
}

// ===== 0x491acb  FUN_00491acb  (11 байт)
void Unwind_00491acb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x198));
  return;
}

// ===== 0x491ae0  FUN_00491ae0  (8 байт)
void Unwind_00491ae0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x491ae8  FUN_00491ae8  (8 байт)
void Unwind_00491ae8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x491af0  FUN_00491af0  (23 байт)
void Unwind_00491af0(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x491b20  FUN_00491b20  (8 байт)
void Unwind_00491b20(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x491b28  FUN_00491b28  (8 байт)
void Unwind_00491b28(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x491b30  FUN_00491b30  (8 байт)
void Unwind_00491b30(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x491b38  FUN_00491b38  (8 байт)
void Unwind_00491b38(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x491b40  FUN_00491b40  (8 байт)
void Unwind_00491b40(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x491b48  FUN_00491b48  (8 байт)
void Unwind_00491b48(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x491b50  FUN_00491b50  (8 байт)
void Unwind_00491b50(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x491b58  FUN_00491b58  (8 байт)
void Unwind_00491b58(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x491b60  FUN_00491b60  (8 байт)
void Unwind_00491b60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x491b68  FUN_00491b68  (8 байт)
void Unwind_00491b68(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x491b70  FUN_00491b70  (8 байт)
void Unwind_00491b70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x491b78  FUN_00491b78  (8 байт)
void Unwind_00491b78(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x491b90  FUN_00491b90  (8 байт)
void Unwind_00491b90(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x491b98  FUN_00491b98  (8 байт)
void Unwind_00491b98(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x491ba0  FUN_00491ba0  (8 байт)
void Unwind_00491ba0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x491ba8  FUN_00491ba8  (8 байт)
void Unwind_00491ba8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x491bc0  FUN_00491bc0  (8 байт)
void Unwind_00491bc0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x491bc8  FUN_00491bc8  (8 байт)
void Unwind_00491bc8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x491bd0  FUN_00491bd0  (8 байт)
void Unwind_00491bd0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x491bd8  FUN_00491bd8  (8 байт)
void Unwind_00491bd8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x491be0  FUN_00491be0  (8 байт)
void Unwind_00491be0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x491be8  FUN_00491be8  (8 байт)
void Unwind_00491be8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x491bf0  FUN_00491bf0  (8 байт)
void Unwind_00491bf0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x491bf8  FUN_00491bf8  (8 байт)
void Unwind_00491bf8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x491c00  FUN_00491c00  (8 байт)
void Unwind_00491c00(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x491c20  FUN_00491c20  (8 байт)
void Unwind_00491c20(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x491c28  FUN_00491c28  (8 байт)
void Unwind_00491c28(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x491c30  FUN_00491c30  (8 байт)
void Unwind_00491c30(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x491c38  FUN_00491c38  (8 байт)
void Unwind_00491c38(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x491c50  FUN_00491c50  (8 байт)
void Unwind_00491c50(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x491c58  FUN_00491c58  (8 байт)
void Unwind_00491c58(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x491c60  FUN_00491c60  (8 байт)
void Unwind_00491c60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x491c68  FUN_00491c68  (8 байт)
void Unwind_00491c68(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x491c70  FUN_00491c70  (8 байт)
void Unwind_00491c70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x491c78  FUN_00491c78  (8 байт)
void Unwind_00491c78(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x491c80  FUN_00491c80  (8 байт)
void Unwind_00491c80(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x491c88  FUN_00491c88  (8 байт)
void Unwind_00491c88(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x491c90  FUN_00491c90  (8 байт)
void Unwind_00491c90(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x491c98  FUN_00491c98  (8 байт)
void Unwind_00491c98(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x491ca0  FUN_00491ca0  (8 байт)
void Unwind_00491ca0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x491ca8  FUN_00491ca8  (8 байт)
void Unwind_00491ca8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x491cc0  FUN_00491cc0  (8 байт)
void Unwind_00491cc0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x491cc8  FUN_00491cc8  (8 байт)
void Unwind_00491cc8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x491cd0  FUN_00491cd0  (8 байт)
void Unwind_00491cd0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x491cd8  FUN_00491cd8  (8 байт)
void Unwind_00491cd8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x491ce0  FUN_00491ce0  (8 байт)
void Unwind_00491ce0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x491ce8  FUN_00491ce8  (8 байт)
void Unwind_00491ce8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x491cf0  FUN_00491cf0  (8 байт)
void Unwind_00491cf0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x491cf8  FUN_00491cf8  (8 байт)
void Unwind_00491cf8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x491d00  FUN_00491d00  (8 байт)
void Unwind_00491d00(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x491d08  FUN_00491d08  (8 байт)
void Unwind_00491d08(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x491d10  FUN_00491d10  (8 байт)
void Unwind_00491d10(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x491d18  FUN_00491d18  (8 байт)
void Unwind_00491d18(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x491d20  FUN_00491d20  (8 байт)
void Unwind_00491d20(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x491d28  FUN_00491d28  (8 байт)
void Unwind_00491d28(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x491d30  FUN_00491d30  (8 байт)
void Unwind_00491d30(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x491d38  FUN_00491d38  (8 байт)
void Unwind_00491d38(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x491d50  FUN_00491d50  (8 байт)
void Unwind_00491d50(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x491d58  FUN_00491d58  (23 байт)
void Unwind_00491d58(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x491d80  FUN_00491d80  (8 байт)
void Unwind_00491d80(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x491d88  FUN_00491d88  (8 байт)
void Unwind_00491d88(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x491d90  FUN_00491d90  (11 байт)
void Unwind_00491d90(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x94));
  return;
}

// ===== 0x491d9b  FUN_00491d9b  (11 байт)
void Unwind_00491d9b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x98));
  return;
}

// ===== 0x491da6  FUN_00491da6  (8 байт)
void Unwind_00491da6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x54));
  return;
}

// ===== 0x491dae  FUN_00491dae  (8 байт)
void Unwind_00491dae(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x491db6  FUN_00491db6  (8 байт)
void Unwind_00491db6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x491dbe  FUN_00491dbe  (8 байт)
void Unwind_00491dbe(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x491dc6  FUN_00491dc6  (8 байт)
void Unwind_00491dc6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x491dce  FUN_00491dce  (8 байт)
void Unwind_00491dce(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x7c));
  return;
}

// ===== 0x491dd6  FUN_00491dd6  (8 байт)
void Unwind_00491dd6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x491dde  FUN_00491dde  (8 байт)
void Unwind_00491dde(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x74));
  return;
}

// ===== 0x491de6  FUN_00491de6  (8 байт)
void Unwind_00491de6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x491dee  FUN_00491dee  (8 байт)
void Unwind_00491dee(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x6c));
  return;
}

// ===== 0x491df6  FUN_00491df6  (8 байт)
void Unwind_00491df6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x491dfe  FUN_00491dfe  (8 байт)
void Unwind_00491dfe(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -100));
  return;
}

// ===== 0x491e06  FUN_00491e06  (8 байт)
void Unwind_00491e06(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x491e0e  FUN_00491e0e  (8 байт)
void Unwind_00491e0e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x5c));
  return;
}

// ===== 0x491e16  FUN_00491e16  (8 байт)
void Unwind_00491e16(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x491e1e  FUN_00491e1e  (11 байт)
void Unwind_00491e1e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x88));
  return;
}

// ===== 0x491e29  FUN_00491e29  (8 байт)
void Unwind_00491e29(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x491e31  FUN_00491e31  (8 байт)
void Unwind_00491e31(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x491e39  FUN_00491e39  (11 байт)
void Unwind_00491e39(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x84));
  return;
}

// ===== 0x491e44  FUN_00491e44  (8 байт)
void Unwind_00491e44(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x80));
  return;
}

// ===== 0x491e4c  FUN_00491e4c  (8 байт)
void Unwind_00491e4c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x78));
  return;
}

// ===== 0x491e54  FUN_00491e54  (8 байт)
void Unwind_00491e54(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x70));
  return;
}

// ===== 0x491e5c  FUN_00491e5c  (8 байт)
void Unwind_00491e5c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x68));
  return;
}

// ===== 0x491e64  FUN_00491e64  (8 байт)
void Unwind_00491e64(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x60));
  return;
}

// ===== 0x491e6c  FUN_00491e6c  (8 байт)
void Unwind_00491e6c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x50));
  return;
}

// ===== 0x491e74  FUN_00491e74  (8 байт)
void Unwind_00491e74(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x58));
  return;
}

// ===== 0x491e7c  FUN_00491e7c  (8 байт)
void Unwind_00491e7c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x491e84  FUN_00491e84  (8 байт)
void Unwind_00491e84(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x491e8c  FUN_00491e8c  (8 байт)
void Unwind_00491e8c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x491e94  FUN_00491e94  (8 байт)
void Unwind_00491e94(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x491e9c  FUN_00491e9c  (8 байт)
void Unwind_00491e9c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x491ea4  FUN_00491ea4  (11 байт)
void Unwind_00491ea4(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x9c));
  return;
}

// ===== 0x491eaf  FUN_00491eaf  (11 байт)
void Unwind_00491eaf(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x90));
  return;
}

// ===== 0x491ed0  FUN_00491ed0  (8 байт)
void Unwind_00491ed0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x491ed8  FUN_00491ed8  (8 байт)
void Unwind_00491ed8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x491ee0  FUN_00491ee0  (8 байт)
void Unwind_00491ee0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x491ee8  FUN_00491ee8  (8 байт)
void Unwind_00491ee8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x491ef0  FUN_00491ef0  (8 байт)
void Unwind_00491ef0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x491ef8  FUN_00491ef8  (8 байт)
void Unwind_00491ef8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x491f00  FUN_00491f00  (8 байт)
void Unwind_00491f00(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x491f08  FUN_00491f08  (8 байт)
void Unwind_00491f08(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x491f10  FUN_00491f10  (8 байт)
void Unwind_00491f10(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x491f18  FUN_00491f18  (8 байт)
void Unwind_00491f18(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x491f30  FUN_00491f30  (8 байт)
void Unwind_00491f30(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x491f38  FUN_00491f38  (8 байт)
void Unwind_00491f38(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x491f40  FUN_00491f40  (8 байт)
void Unwind_00491f40(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x491f48  FUN_00491f48  (8 байт)
void Unwind_00491f48(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x491f60  FUN_00491f60  (8 байт)
void Unwind_00491f60(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x491f68  FUN_00491f68  (8 байт)
void Unwind_00491f68(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x491f70  FUN_00491f70  (11 байт)
void Unwind_00491f70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x114));
  return;
}

// ===== 0x491f7b  FUN_00491f7b  (11 байт)
void Unwind_00491f7b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x110));
  return;
}

// ===== 0x491f86  FUN_00491f86  (11 байт)
void Unwind_00491f86(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x94));
  return;
}

// ===== 0x491f91  FUN_00491f91  (8 байт)
void Unwind_00491f91(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x491f99  FUN_00491f99  (8 байт)
void Unwind_00491f99(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x491fa1  FUN_00491fa1  (11 байт)
void Unwind_00491fa1(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x84));
  return;
}

// ===== 0x491fac  FUN_00491fac  (8 байт)
void Unwind_00491fac(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x491fb4  FUN_00491fb4  (11 байт)
void Unwind_00491fb4(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xf4));
  return;
}

// ===== 0x491fbf  FUN_00491fbf  (8 байт)
void Unwind_00491fbf(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x491fc7  FUN_00491fc7  (8 байт)
void Unwind_00491fc7(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x7c));
  return;
}

// ===== 0x491fcf  FUN_00491fcf  (11 байт)
void Unwind_00491fcf(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xe4));
  return;
}

// ===== 0x491fda  FUN_00491fda  (11 байт)
void Unwind_00491fda(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xdc));
  return;
}

// ===== 0x491fe5  FUN_00491fe5  (8 байт)
void Unwind_00491fe5(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x74));
  return;
}

// ===== 0x491fed  FUN_00491fed  (11 байт)
void Unwind_00491fed(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x11c));
  return;
}

// ===== 0x491ff8  FUN_00491ff8  (11 байт)
void Unwind_00491ff8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10c));
  return;
}

// ===== 0x492003  FUN_00492003  (8 байт)
void Unwind_00492003(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x49200b  FUN_0049200b  (11 байт)
void Unwind_0049200b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xd4));
  return;
}

// ===== 0x492016  FUN_00492016  (11 байт)
void Unwind_00492016(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x11c));
  return;
}

// ===== 0x492021  FUN_00492021  (11 байт)
void Unwind_00492021(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xcc));
  return;
}

// ===== 0x49202c  FUN_0049202c  (8 байт)
void Unwind_0049202c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x6c));
  return;
}

// ===== 0x492034  FUN_00492034  (11 байт)
void Unwind_00492034(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10c));
  return;
}

// ===== 0x49203f  FUN_0049203f  (11 байт)
void Unwind_0049203f(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x108));
  return;
}

// ===== 0x49204a  FUN_0049204a  (11 байт)
void Unwind_0049204a(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x120));
  return;
}

// ===== 0x492055  FUN_00492055  (8 байт)
void Unwind_00492055(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x49205d  FUN_0049205d  (11 байт)
void Unwind_0049205d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xc4));
  return;
}

// ===== 0x492068  FUN_00492068  (11 байт)
void Unwind_00492068(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x120));
  return;
}

// ===== 0x492073  FUN_00492073  (8 байт)
void Unwind_00492073(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -100));
  return;
}

// ===== 0x49207b  FUN_0049207b  (11 байт)
void Unwind_0049207b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xbc));
  return;
}

// ===== 0x492086  FUN_00492086  (11 байт)
void Unwind_00492086(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x120));
  return;
}

// ===== 0x492091  FUN_00492091  (11 байт)
void Unwind_00492091(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb4));
  return;
}

// ===== 0x49209c  FUN_0049209c  (8 байт)
void Unwind_0049209c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x4920a4  FUN_004920a4  (11 байт)
void Unwind_004920a4(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xac));
  return;
}

// ===== 0x4920af  FUN_004920af  (8 байт)
void Unwind_004920af(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x5c));
  return;
}

// ===== 0x4920b7  FUN_004920b7  (11 байт)
void Unwind_004920b7(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa4));
  return;
}

// ===== 0x4920c2  FUN_004920c2  (8 байт)
void Unwind_004920c2(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x4920ca  FUN_004920ca  (11 байт)
void Unwind_004920ca(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x9c));
  return;
}

// ===== 0x4920d5  FUN_004920d5  (8 байт)
void Unwind_004920d5(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x54));
  return;
}

// ===== 0x4920dd  FUN_004920dd  (11 байт)
void Unwind_004920dd(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x100));
  return;
}

// ===== 0x4920e8  FUN_004920e8  (8 байт)
void Unwind_004920e8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4920f0  FUN_004920f0  (11 байт)
void Unwind_004920f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x8c));
  return;
}

// ===== 0x4920fb  FUN_004920fb  (8 байт)
void Unwind_004920fb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x492103  FUN_00492103  (11 байт)
void Unwind_00492103(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xfc));
  return;
}

// ===== 0x49210e  FUN_0049210e  (11 байт)
void Unwind_0049210e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xf8));
  return;
}

// ===== 0x492119  FUN_00492119  (11 байт)
void Unwind_00492119(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xf0));
  return;
}

// ===== 0x492124  FUN_00492124  (11 байт)
void Unwind_00492124(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xe8));
  return;
}

// ===== 0x49212f  FUN_0049212f  (11 байт)
void Unwind_0049212f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xe0));
  return;
}

// ===== 0x49213a  FUN_0049213a  (11 байт)
void Unwind_0049213a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xd8));
  return;
}

// ===== 0x492145  FUN_00492145  (11 байт)
void Unwind_00492145(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xd0));
  return;
}

// ===== 0x492150  FUN_00492150  (11 байт)
void Unwind_00492150(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -200));
  return;
}

// ===== 0x49215b  FUN_0049215b  (11 байт)
void Unwind_0049215b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xc0));
  return;
}

// ===== 0x492166  FUN_00492166  (11 байт)
void Unwind_00492166(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb8));
  return;
}

// ===== 0x492171  FUN_00492171  (11 байт)
void Unwind_00492171(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xb0));
  return;
}

// ===== 0x49217c  FUN_0049217c  (11 байт)
void Unwind_0049217c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa8));
  return;
}

// ===== 0x492187  FUN_00492187  (11 байт)
void Unwind_00492187(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa0));
  return;
}

// ===== 0x492192  FUN_00492192  (11 байт)
void Unwind_00492192(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x98));
  return;
}

// ===== 0x49219d  FUN_0049219d  (11 байт)
void Unwind_0049219d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x90));
  return;
}

// ===== 0x4921a8  FUN_004921a8  (11 байт)
void Unwind_004921a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x88));
  return;
}

// ===== 0x4921b3  FUN_004921b3  (8 байт)
void Unwind_004921b3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x80));
  return;
}

// ===== 0x4921bb  FUN_004921bb  (8 байт)
void Unwind_004921bb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x78));
  return;
}

// ===== 0x4921c3  FUN_004921c3  (11 байт)
void Unwind_004921c3(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x120));
  return;
}

// ===== 0x4921ce  FUN_004921ce  (8 байт)
void Unwind_004921ce(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x70));
  return;
}

// ===== 0x4921d6  FUN_004921d6  (8 байт)
void Unwind_004921d6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x68));
  return;
}

// ===== 0x4921de  FUN_004921de  (8 байт)
void Unwind_004921de(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x60));
  return;
}

// ===== 0x4921e6  FUN_004921e6  (8 байт)
void Unwind_004921e6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x58));
  return;
}

// ===== 0x4921ee  FUN_004921ee  (8 байт)
void Unwind_004921ee(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x50));
  return;
}

// ===== 0x4921f6  FUN_004921f6  (8 байт)
void Unwind_004921f6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x4921fe  FUN_004921fe  (8 байт)
void Unwind_004921fe(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x492206  FUN_00492206  (11 байт)
void Unwind_00492206(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x120));
  return;
}

// ===== 0x492211  FUN_00492211  (8 байт)
void Unwind_00492211(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x492219  FUN_00492219  (11 байт)
void Unwind_00492219(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x11c));
  return;
}

// ===== 0x492224  FUN_00492224  (11 байт)
void Unwind_00492224(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x120));
  return;
}

// ===== 0x49222f  FUN_0049222f  (11 байт)
void Unwind_0049222f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x104));
  return;
}

// ===== 0x49223a  FUN_0049223a  (8 байт)
void Unwind_0049223a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x492250  FUN_00492250  (8 байт)
void Unwind_00492250(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x492258  FUN_00492258  (23 байт)
void Unwind_00492258(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x492280  FUN_00492280  (8 байт)
void Unwind_00492280(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4922a0  FUN_004922a0  (8 байт)
void Unwind_004922a0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x4922a8  FUN_004922a8  (8 байт)
void Unwind_004922a8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x4922b0  FUN_004922b0  (8 байт)
void Unwind_004922b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4922b8  FUN_004922b8  (8 байт)
void Unwind_004922b8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4922c0  FUN_004922c0  (8 байт)
void Unwind_004922c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4922c8  FUN_004922c8  (8 байт)
void Unwind_004922c8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4922d0  FUN_004922d0  (8 байт)
void Unwind_004922d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4922d8  FUN_004922d8  (8 байт)
void Unwind_004922d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x4922e0  FUN_004922e0  (8 байт)
void Unwind_004922e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4922e8  FUN_004922e8  (8 байт)
void Unwind_004922e8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x492300  FUN_00492300  (8 байт)
void Unwind_00492300(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x492308  FUN_00492308  (8 байт)
void Unwind_00492308(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x492310  FUN_00492310  (8 байт)
void Unwind_00492310(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x492318  FUN_00492318  (8 байт)
void Unwind_00492318(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x492330  FUN_00492330  (8 байт)
void Unwind_00492330(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x492338  FUN_00492338  (8 байт)
void Unwind_00492338(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x492340  FUN_00492340  (8 байт)
void Unwind_00492340(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x492348  FUN_00492348  (8 байт)
void Unwind_00492348(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x492350  FUN_00492350  (8 байт)
void Unwind_00492350(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x492358  FUN_00492358  (8 байт)
void Unwind_00492358(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x492360  FUN_00492360  (8 байт)
void Unwind_00492360(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x492368  FUN_00492368  (8 байт)
void Unwind_00492368(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x492380  FUN_00492380  (8 байт)
void Unwind_00492380(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x492388  FUN_00492388  (8 байт)
void Unwind_00492388(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x492390  FUN_00492390  (11 байт)
void Unwind_00492390(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x9c));
  return;
}

// ===== 0x49239b  FUN_0049239b  (11 байт)
void Unwind_0049239b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x98));
  return;
}

// ===== 0x4923a6  FUN_004923a6  (11 байт)
void Unwind_004923a6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa0));
  return;
}

// ===== 0x4923b1  FUN_004923b1  (8 байт)
void Unwind_004923b1(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x4923b9  FUN_004923b9  (8 байт)
void Unwind_004923b9(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x4923c1  FUN_004923c1  (11 байт)
void Unwind_004923c1(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0xa8));
  return;
}

// ===== 0x4923cc  FUN_004923cc  (8 байт)
void Unwind_004923cc(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4923d4  FUN_004923d4  (8 байт)
void Unwind_004923d4(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4923dc  FUN_004923dc  (8 байт)
void Unwind_004923dc(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x4923e4  FUN_004923e4  (11 байт)
void Unwind_004923e4(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x84));
  return;
}

// ===== 0x4923ef  FUN_004923ef  (8 байт)
void Unwind_004923ef(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x4923f7  FUN_004923f7  (8 байт)
void Unwind_004923f7(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x7c));
  return;
}

// ===== 0x4923ff  FUN_004923ff  (11 байт)
void Unwind_004923ff(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0xa8));
  return;
}

// ===== 0x49240a  FUN_0049240a  (8 байт)
void Unwind_0049240a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x74));
  return;
}

// ===== 0x492412  FUN_00492412  (8 байт)
void Unwind_00492412(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x49241a  FUN_0049241a  (11 байт)
void Unwind_0049241a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa0));
  return;
}

// ===== 0x492425  FUN_00492425  (8 байт)
void Unwind_00492425(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x49242d  FUN_0049242d  (8 байт)
void Unwind_0049242d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x6c));
  return;
}

// ===== 0x492435  FUN_00492435  (8 байт)
void Unwind_00492435(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x49243d  FUN_0049243d  (8 байт)
void Unwind_0049243d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -100));
  return;
}

// ===== 0x492445  FUN_00492445  (8 байт)
void Unwind_00492445(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x49244d  FUN_0049244d  (8 байт)
void Unwind_0049244d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x5c));
  return;
}

// ===== 0x492455  FUN_00492455  (11 байт)
void Unwind_00492455(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x90));
  return;
}

// ===== 0x492460  FUN_00492460  (8 байт)
void Unwind_00492460(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x54));
  return;
}

// ===== 0x492468  FUN_00492468  (8 байт)
void Unwind_00492468(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x492470  FUN_00492470  (11 байт)
void Unwind_00492470(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x8c));
  return;
}

// ===== 0x49247b  FUN_0049247b  (11 байт)
void Unwind_0049247b(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0xa8));
  return;
}

// ===== 0x492486  FUN_00492486  (11 байт)
void Unwind_00492486(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x88));
  return;
}

// ===== 0x492491  FUN_00492491  (11 байт)
void Unwind_00492491(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xa0));
  return;
}

// ===== 0x49249c  FUN_0049249c  (11 байт)
void Unwind_0049249c(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0xa8));
  return;
}

// ===== 0x4924a7  FUN_004924a7  (8 байт)
void Unwind_004924a7(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x78));
  return;
}

// ===== 0x4924af  FUN_004924af  (8 байт)
void Unwind_004924af(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x80));
  return;
}

// ===== 0x4924b7  FUN_004924b7  (11 байт)
void Unwind_004924b7(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0xa4));
  return;
}

// ===== 0x4924c2  FUN_004924c2  (8 байт)
void Unwind_004924c2(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x68));
  return;
}

// ===== 0x4924ca  FUN_004924ca  (8 байт)
void Unwind_004924ca(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x70));
  return;
}

// ===== 0x4924d2  FUN_004924d2  (8 байт)
void Unwind_004924d2(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x60));
  return;
}

// ===== 0x4924da  FUN_004924da  (8 байт)
void Unwind_004924da(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x58));
  return;
}

// ===== 0x4924e2  FUN_004924e2  (11 байт)
void Unwind_004924e2(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0xa4));
  return;
}

// ===== 0x4924ed  FUN_004924ed  (8 байт)
void Unwind_004924ed(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x4924f5  FUN_004924f5  (8 байт)
void Unwind_004924f5(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x50));
  return;
}

// ===== 0x4924fd  FUN_004924fd  (8 байт)
void Unwind_004924fd(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x492505  FUN_00492505  (8 байт)
void Unwind_00492505(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x49250d  FUN_0049250d  (11 байт)
void Unwind_0049250d(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0xa4));
  return;
}

// ===== 0x492518  FUN_00492518  (8 байт)
void Unwind_00492518(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x492520  FUN_00492520  (8 байт)
void Unwind_00492520(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x492528  FUN_00492528  (11 байт)
void Unwind_00492528(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0xa4));
  return;
}

// ===== 0x492533  FUN_00492533  (11 байт)
void Unwind_00492533(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x94));
  return;
}

// ===== 0x492550  FUN_00492550  (8 байт)
void Unwind_00492550(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x492558  FUN_00492558  (23 байт)
void Unwind_00492558(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x492580  FUN_00492580  (8 байт)
void Unwind_00492580(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x492588  FUN_00492588  (8 байт)
void Unwind_00492588(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x492590  FUN_00492590  (8 байт)
void Unwind_00492590(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x492598  FUN_00492598  (8 байт)
void Unwind_00492598(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4925b0  FUN_004925b0  (8 байт)
void Unwind_004925b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4925b8  FUN_004925b8  (8 байт)
void Unwind_004925b8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4925d0  FUN_004925d0  (8 байт)
void Unwind_004925d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4925d8  FUN_004925d8  (8 байт)
void Unwind_004925d8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4925e0  FUN_004925e0  (8 байт)
void Unwind_004925e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x6c));
  return;
}

// ===== 0x4925e8  FUN_004925e8  (8 байт)
void Unwind_004925e8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x70));
  return;
}

// ===== 0x4925f0  FUN_004925f0  (8 байт)
void Unwind_004925f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x4925f8  FUN_004925f8  (8 байт)
void Unwind_004925f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x492600  FUN_00492600  (8 байт)
void Unwind_00492600(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x492608  FUN_00492608  (8 байт)
void Unwind_00492608(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x68));
  return;
}

// ===== 0x492610  FUN_00492610  (8 байт)
void Unwind_00492610(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x492618  FUN_00492618  (8 байт)
void Unwind_00492618(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x492620  FUN_00492620  (8 байт)
void Unwind_00492620(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x492628  FUN_00492628  (8 байт)
void Unwind_00492628(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x492630  FUN_00492630  (8 байт)
void Unwind_00492630(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x492638  FUN_00492638  (8 байт)
void Unwind_00492638(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x492640  FUN_00492640  (8 байт)
void Unwind_00492640(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x492648  FUN_00492648  (8 байт)
void Unwind_00492648(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x492650  FUN_00492650  (8 байт)
void Unwind_00492650(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x492658  FUN_00492658  (8 байт)
void Unwind_00492658(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x492660  FUN_00492660  (8 байт)
void Unwind_00492660(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x492668  FUN_00492668  (8 байт)
void Unwind_00492668(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x492670  FUN_00492670  (8 байт)
void Unwind_00492670(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x492678  FUN_00492678  (8 байт)
void Unwind_00492678(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x492680  FUN_00492680  (8 байт)
void Unwind_00492680(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x492688  FUN_00492688  (8 байт)
void Unwind_00492688(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -100));
  return;
}

// ===== 0x492690  FUN_00492690  (8 байт)
void Unwind_00492690(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x60));
  return;
}

// ===== 0x492698  FUN_00492698  (8 байт)
void Unwind_00492698(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x5c));
  return;
}

// ===== 0x4926a0  FUN_004926a0  (8 байт)
void Unwind_004926a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x58));
  return;
}

// ===== 0x4926a8  FUN_004926a8  (8 байт)
void Unwind_004926a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x54));
  return;
}

// ===== 0x4926b0  FUN_004926b0  (8 байт)
void Unwind_004926b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x50));
  return;
}

// ===== 0x4926d0  FUN_004926d0  (8 байт)
void Unwind_004926d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4926d8  FUN_004926d8  (8 байт)
void Unwind_004926d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4926e0  FUN_004926e0  (23 байт)
void Unwind_004926e0(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x492710  FUN_00492710  (8 байт)
void Unwind_00492710(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x492718  FUN_00492718  (11 байт)
void Unwind_00492718(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x10));
  return;
}

// ===== 0x492730  FUN_00492730  (8 байт)
void Unwind_00492730(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x492738  FUN_00492738  (8 байт)
void Unwind_00492738(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x492740  FUN_00492740  (8 байт)
void Unwind_00492740(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x492760  FUN_00492760  (8 байт)
void Unwind_00492760(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x492768  FUN_00492768  (8 байт)
void Unwind_00492768(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x492770  FUN_00492770  (8 байт)
void Unwind_00492770(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x492778  FUN_00492778  (8 байт)
void Unwind_00492778(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x492780  FUN_00492780  (8 байт)
void Unwind_00492780(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4927a0  FUN_004927a0  (11 байт)
void Unwind_004927a0(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4927c0  FUN_004927c0  (8 байт)
void Unwind_004927c0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4927c8  FUN_004927c8  (8 байт)
void Unwind_004927c8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4927d0  FUN_004927d0  (8 байт)
void Unwind_004927d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4927d8  FUN_004927d8  (8 байт)
void Unwind_004927d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4927e0  FUN_004927e0  (8 байт)
void Unwind_004927e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4927e8  FUN_004927e8  (8 байт)
void Unwind_004927e8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4927f0  FUN_004927f0  (8 байт)
void Unwind_004927f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4927f8  FUN_004927f8  (8 байт)
void Unwind_004927f8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x492800  FUN_00492800  (8 байт)
void Unwind_00492800(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x492820  FUN_00492820  (8 байт)
void Unwind_00492820(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x492828  FUN_00492828  (8 байт)
void Unwind_00492828(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x492830  FUN_00492830  (23 байт)
void Unwind_00492830(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x492860  FUN_00492860  (8 байт)
void Unwind_00492860(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x492868  FUN_00492868  (8 байт)
void Unwind_00492868(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x492880  FUN_00492880  (8 байт)
void Unwind_00492880(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x492888  FUN_00492888  (8 байт)
void Unwind_00492888(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x492890  FUN_00492890  (8 байт)
void Unwind_00492890(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x492898  FUN_00492898  (8 байт)
void Unwind_00492898(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4928b0  FUN_004928b0  (8 байт)
void Unwind_004928b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x4928b8  FUN_004928b8  (8 байт)
void Unwind_004928b8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4928c0  FUN_004928c0  (8 байт)
void Unwind_004928c0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4928c8  FUN_004928c8  (8 байт)
void Unwind_004928c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x4928d0  FUN_004928d0  (8 байт)
void Unwind_004928d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x4928d8  FUN_004928d8  (8 байт)
void Unwind_004928d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x4928e0  FUN_004928e0  (8 байт)
void Unwind_004928e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4928e8  FUN_004928e8  (8 байт)
void Unwind_004928e8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4928f0  FUN_004928f0  (8 байт)
void Unwind_004928f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x492910  FUN_00492910  (8 байт)
void Unwind_00492910(void)

{
  int unaff_EBP;
  
  FUN_0044bb80(*(int **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x492918  FUN_00492918  (11 байт)
void Unwind_00492918(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x492923  FUN_00492923  (11 байт)
void Unwind_00492923(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 8));
  return;
}

// ===== 0x492940  FUN_00492940  (17 байт)
void Unwind_00492940(void)

{
  FUN_00416610();
  return;
}

// ===== 0x492960  FUN_00492960  (17 байт)
void Unwind_00492960(void)

{
  FUN_00416610();
  return;
}

// ===== 0x492980  FUN_00492980  (8 байт)
void Unwind_00492980(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4929a0  FUN_004929a0  (8 байт)
void Unwind_004929a0(void)

{
  int unaff_EBP;
  
  FUN_00404350(unaff_EBP + -0x50);
  return;
}

// ===== 0x4929c0  FUN_004929c0  (8 байт)
void Unwind_004929c0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4929c8  FUN_004929c8  (8 байт)
void Unwind_004929c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x4929d0  FUN_004929d0  (8 байт)
void Unwind_004929d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x4929d8  FUN_004929d8  (8 байт)
void Unwind_004929d8(void)

{
  int unaff_EBP;
  
  FUN_00435a00((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x4929e0  FUN_004929e0  (8 байт)
void Unwind_004929e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x492a00  FUN_00492a00  (8 байт)
void Unwind_00492a00(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x492a08  FUN_00492a08  (8 байт)
void Unwind_00492a08(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x492a10  FUN_00492a10  (8 байт)
void Unwind_00492a10(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x492a18  FUN_00492a18  (8 байт)
void Unwind_00492a18(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x492a20  FUN_00492a20  (8 байт)
void Unwind_00492a20(void)

{
  int unaff_EBP;
  
  FUN_00435a00((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x492a40  FUN_00492a40  (8 байт)
void Unwind_00492a40(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x492a48  FUN_00492a48  (8 байт)
void Unwind_00492a48(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x492a50  FUN_00492a50  (8 байт)
void Unwind_00492a50(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x492a58  FUN_00492a58  (8 байт)
void Unwind_00492a58(void)

{
  int unaff_EBP;
  
  FUN_00435a00((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x492a70  FUN_00492a70  (8 байт)
void Unwind_00492a70(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x492a78  FUN_00492a78  (8 байт)
void Unwind_00492a78(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x492a80  FUN_00492a80  (8 байт)
void Unwind_00492a80(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x492a88  FUN_00492a88  (8 байт)
void Unwind_00492a88(void)

{
  int unaff_EBP;
  
  FUN_00435a00((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x492aa0  FUN_00492aa0  (8 байт)
void Unwind_00492aa0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x492aa8  FUN_00492aa8  (8 байт)
void Unwind_00492aa8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x492ac0  FUN_00492ac0  (11 байт)
void Unwind_00492ac0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x492ae0  FUN_00492ae0  (8 байт)
void Unwind_00492ae0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x492b00  FUN_00492b00  (8 байт)
void Unwind_00492b00(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x492b08  FUN_00492b08  (8 байт)
void Unwind_00492b08(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x492b10  FUN_00492b10  (11 байт)
void Unwind_00492b10(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x492b1b  FUN_00492b1b  (11 байт)
void Unwind_00492b1b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x10));
  return;
}

// ===== 0x492b30  FUN_00492b30  (11 байт)
void Unwind_00492b30(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x492b50  FUN_00492b50  (8 байт)
void Unwind_00492b50(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x492b58  FUN_00492b58  (8 байт)
void Unwind_00492b58(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x492b60  FUN_00492b60  (8 байт)
void Unwind_00492b60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x492b68  FUN_00492b68  (8 байт)
void Unwind_00492b68(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x492b70  FUN_00492b70  (8 байт)
void Unwind_00492b70(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x492b78  FUN_00492b78  (8 байт)
void Unwind_00492b78(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x492b90  FUN_00492b90  (8 байт)
void Unwind_00492b90(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x492b98  FUN_00492b98  (8 байт)
void Unwind_00492b98(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x492ba0  FUN_00492ba0  (8 байт)
void Unwind_00492ba0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x492ba8  FUN_00492ba8  (23 байт)
void Unwind_00492ba8(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x492bd0  FUN_00492bd0  (8 байт)
void Unwind_00492bd0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x492bd8  FUN_00492bd8  (8 байт)
void Unwind_00492bd8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x492be0  FUN_00492be0  (8 байт)
void Unwind_00492be0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x492be8  FUN_00492be8  (8 байт)
void Unwind_00492be8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x492bf0  FUN_00492bf0  (8 байт)
void Unwind_00492bf0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x492bf8  FUN_00492bf8  (8 байт)
void Unwind_00492bf8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x492c10  FUN_00492c10  (8 байт)
void Unwind_00492c10(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x492c18  FUN_00492c18  (11 байт)
void Unwind_00492c18(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x492c30  FUN_00492c30  (8 байт)
void Unwind_00492c30(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x492c38  FUN_00492c38  (8 байт)
void Unwind_00492c38(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x492c50  FUN_00492c50  (11 байт)
void Unwind_00492c50(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x492c70  FUN_00492c70  (8 байт)
void Unwind_00492c70(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x492c78  FUN_00492c78  (8 байт)
void Unwind_00492c78(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x492c80  FUN_00492c80  (8 байт)
void Unwind_00492c80(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x492c88  FUN_00492c88  (8 байт)
void Unwind_00492c88(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x492c90  FUN_00492c90  (8 байт)
void Unwind_00492c90(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x492c98  FUN_00492c98  (8 байт)
void Unwind_00492c98(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x492ca0  FUN_00492ca0  (8 байт)
void Unwind_00492ca0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x492ca8  FUN_00492ca8  (8 байт)
void Unwind_00492ca8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x492cb0  FUN_00492cb0  (8 байт)
void Unwind_00492cb0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x492cb8  FUN_00492cb8  (8 байт)
void Unwind_00492cb8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x492cc0  FUN_00492cc0  (8 байт)
void Unwind_00492cc0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x492cc8  FUN_00492cc8  (8 байт)
void Unwind_00492cc8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x492cd0  FUN_00492cd0  (8 байт)
void Unwind_00492cd0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x492cd8  FUN_00492cd8  (8 байт)
void Unwind_00492cd8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x492ce0  FUN_00492ce0  (8 байт)
void Unwind_00492ce0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x492ce8  FUN_00492ce8  (8 байт)
void Unwind_00492ce8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x492cf0  FUN_00492cf0  (8 байт)
void Unwind_00492cf0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x492cf8  FUN_00492cf8  (8 байт)
void Unwind_00492cf8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x492d00  FUN_00492d00  (8 байт)
void Unwind_00492d00(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x492d08  FUN_00492d08  (8 байт)
void Unwind_00492d08(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x492d10  FUN_00492d10  (8 байт)
void Unwind_00492d10(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x492d30  FUN_00492d30  (8 байт)
void Unwind_00492d30(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x492d38  FUN_00492d38  (8 байт)
void Unwind_00492d38(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x492d40  FUN_00492d40  (23 байт)
void Unwind_00492d40(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x492d70  FUN_00492d70  (11 байт)
void Unwind_00492d70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x492d90  FUN_00492d90  (8 байт)
void Unwind_00492d90(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x492d98  FUN_00492d98  (8 байт)
void Unwind_00492d98(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x492da0  FUN_00492da0  (11 байт)
void Unwind_00492da0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x492dab  FUN_00492dab  (11 байт)
void Unwind_00492dab(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x10));
  return;
}

// ===== 0x492dc0  FUN_00492dc0  (8 байт)
void Unwind_00492dc0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x492dc8  FUN_00492dc8  (8 байт)
void Unwind_00492dc8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x492dd0  FUN_00492dd0  (8 байт)
void Unwind_00492dd0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x492dd8  FUN_00492dd8  (8 байт)
void Unwind_00492dd8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x492de0  FUN_00492de0  (8 байт)
void Unwind_00492de0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x492de8  FUN_00492de8  (8 байт)
void Unwind_00492de8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x492df0  FUN_00492df0  (8 байт)
void Unwind_00492df0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x492e10  FUN_00492e10  (8 байт)
void Unwind_00492e10(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x492e18  FUN_00492e18  (11 байт)
void Unwind_00492e18(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x492e30  FUN_00492e30  (8 байт)
void Unwind_00492e30(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x492e38  FUN_00492e38  (8 байт)
void Unwind_00492e38(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x492e40  FUN_00492e40  (8 байт)
void Unwind_00492e40(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x492e48  FUN_00492e48  (8 байт)
void Unwind_00492e48(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x492e50  FUN_00492e50  (8 байт)
void Unwind_00492e50(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x492e58  FUN_00492e58  (8 байт)
void Unwind_00492e58(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x492e60  FUN_00492e60  (8 байт)
void Unwind_00492e60(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x492e68  FUN_00492e68  (8 байт)
void Unwind_00492e68(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x492e70  FUN_00492e70  (8 байт)
void Unwind_00492e70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x492e78  FUN_00492e78  (8 байт)
void Unwind_00492e78(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x492e80  FUN_00492e80  (8 байт)
void Unwind_00492e80(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x492ea0  FUN_00492ea0  (11 байт)
void Unwind_00492ea0(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x492ec0  FUN_00492ec0  (8 байт)
void Unwind_00492ec0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x492ec8  FUN_00492ec8  (8 байт)
void Unwind_00492ec8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x492ed0  FUN_00492ed0  (8 байт)
void Unwind_00492ed0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x492ed8  FUN_00492ed8  (23 байт)
void Unwind_00492ed8(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x492f00  FUN_00492f00  (8 байт)
void Unwind_00492f00(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x492f08  FUN_00492f08  (8 байт)
void Unwind_00492f08(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x492f10  FUN_00492f10  (23 байт)
void Unwind_00492f10(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x492f40  FUN_00492f40  (11 байт)
void Unwind_00492f40(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x492f4b  FUN_00492f4b  (11 байт)
void Unwind_00492f4b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x10));
  return;
}

// ===== 0x492f56  FUN_00492f56  (11 байт)
void Unwind_00492f56(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x14));
  return;
}

// ===== 0x492f70  FUN_00492f70  (8 байт)
void Unwind_00492f70(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x492f78  FUN_00492f78  (8 байт)
void Unwind_00492f78(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x492f80  FUN_00492f80  (8 байт)
void Unwind_00492f80(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x492f88  FUN_00492f88  (11 байт)
void Unwind_00492f88(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x492f93  FUN_00492f93  (11 байт)
void Unwind_00492f93(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x10));
  return;
}

// ===== 0x492f9e  FUN_00492f9e  (11 байт)
void Unwind_00492f9e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x14));
  return;
}

// ===== 0x492fa9  FUN_00492fa9  (11 байт)
void Unwind_00492fa9(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x18));
  return;
}

// ===== 0x492fc0  FUN_00492fc0  (8 байт)
void Unwind_00492fc0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x492fe0  FUN_00492fe0  (8 байт)
void Unwind_00492fe0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x492fe8  FUN_00492fe8  (8 байт)
void Unwind_00492fe8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x492ff0  FUN_00492ff0  (8 байт)
void Unwind_00492ff0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x492ff8  FUN_00492ff8  (8 байт)
void Unwind_00492ff8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x493000  FUN_00493000  (8 байт)
void Unwind_00493000(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x493008  FUN_00493008  (8 байт)
void Unwind_00493008(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x493010  FUN_00493010  (8 байт)
void Unwind_00493010(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x493018  FUN_00493018  (8 байт)
void Unwind_00493018(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x493020  FUN_00493020  (8 байт)
void Unwind_00493020(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x493028  FUN_00493028  (8 байт)
void Unwind_00493028(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x493030  FUN_00493030  (8 байт)
void Unwind_00493030(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x493038  FUN_00493038  (8 байт)
void Unwind_00493038(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x493040  FUN_00493040  (8 байт)
void Unwind_00493040(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x493048  FUN_00493048  (8 байт)
void Unwind_00493048(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x493050  FUN_00493050  (8 байт)
void Unwind_00493050(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x493070  FUN_00493070  (11 байт)
void Unwind_00493070(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x493090  FUN_00493090  (8 байт)
void Unwind_00493090(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x493098  FUN_00493098  (8 байт)
void Unwind_00493098(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4930a0  FUN_004930a0  (8 байт)
void Unwind_004930a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x4930a8  FUN_004930a8  (8 байт)
void Unwind_004930a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4930b0  FUN_004930b0  (8 байт)
void Unwind_004930b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4930b8  FUN_004930b8  (8 байт)
void Unwind_004930b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x4930c0  FUN_004930c0  (8 байт)
void Unwind_004930c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x4930c8  FUN_004930c8  (8 байт)
void Unwind_004930c8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4930d0  FUN_004930d0  (8 байт)
void Unwind_004930d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x4930d8  FUN_004930d8  (8 байт)
void Unwind_004930d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x4930e0  FUN_004930e0  (8 байт)
void Unwind_004930e0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4930e8  FUN_004930e8  (8 байт)
void Unwind_004930e8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4930f0  FUN_004930f0  (8 байт)
void Unwind_004930f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4930f8  FUN_004930f8  (8 байт)
void Unwind_004930f8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x493100  FUN_00493100  (8 байт)
void Unwind_00493100(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x493108  FUN_00493108  (8 байт)
void Unwind_00493108(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x493110  FUN_00493110  (8 байт)
void Unwind_00493110(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x493118  FUN_00493118  (8 байт)
void Unwind_00493118(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x493120  FUN_00493120  (8 байт)
void Unwind_00493120(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x493128  FUN_00493128  (8 байт)
void Unwind_00493128(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x493140  FUN_00493140  (8 байт)
void Unwind_00493140(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x493148  FUN_00493148  (8 байт)
void Unwind_00493148(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x493150  FUN_00493150  (8 байт)
void Unwind_00493150(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x493158  FUN_00493158  (8 байт)
void Unwind_00493158(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x493160  FUN_00493160  (23 байт)
void Unwind_00493160(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x493190  FUN_00493190  (8 байт)
void Unwind_00493190(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x493198  FUN_00493198  (8 байт)
void Unwind_00493198(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4931a0  FUN_004931a0  (8 байт)
void Unwind_004931a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x4931a8  FUN_004931a8  (8 байт)
void Unwind_004931a8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x44));
  return;
}

// ===== 0x4931b0  FUN_004931b0  (8 байт)
void Unwind_004931b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x58));
  return;
}

// ===== 0x4931b8  FUN_004931b8  (8 байт)
void Unwind_004931b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -100));
  return;
}

// ===== 0x4931c0  FUN_004931c0  (8 байт)
void Unwind_004931c0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x44));
  return;
}

// ===== 0x4931c8  FUN_004931c8  (8 байт)
void Unwind_004931c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x54));
  return;
}

// ===== 0x4931d0  FUN_004931d0  (8 байт)
void Unwind_004931d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x60));
  return;
}

// ===== 0x4931d8  FUN_004931d8  (8 байт)
void Unwind_004931d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x50));
  return;
}

// ===== 0x4931e0  FUN_004931e0  (8 байт)
void Unwind_004931e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x4931e8  FUN_004931e8  (8 байт)
void Unwind_004931e8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x4931f0  FUN_004931f0  (8 байт)
void Unwind_004931f0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x44));
  return;
}

// ===== 0x4931f8  FUN_004931f8  (8 байт)
void Unwind_004931f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x493200  FUN_00493200  (8 байт)
void Unwind_00493200(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x5c));
  return;
}

// ===== 0x493208  FUN_00493208  (8 байт)
void Unwind_00493208(void)

{
  int unaff_EBP;
  
  FUN_0043ef40((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x493210  FUN_00493210  (8 байт)
void Unwind_00493210(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x493218  FUN_00493218  (8 байт)
void Unwind_00493218(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x493230  FUN_00493230  (8 байт)
void Unwind_00493230(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 4));
  return;
}

// ===== 0x493238  FUN_00493238  (11 байт)
void Unwind_00493238(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x493250  FUN_00493250  (8 байт)
void Unwind_00493250(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x493258  FUN_00493258  (8 байт)
void Unwind_00493258(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x493260  FUN_00493260  (8 байт)
void Unwind_00493260(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x493268  FUN_00493268  (8 байт)
void Unwind_00493268(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x493270  FUN_00493270  (8 байт)
void Unwind_00493270(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x493290  FUN_00493290  (8 байт)
void Unwind_00493290(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x493298  FUN_00493298  (8 байт)
void Unwind_00493298(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4932a0  FUN_004932a0  (8 байт)
void Unwind_004932a0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4932a8  FUN_004932a8  (8 байт)
void Unwind_004932a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4932b0  FUN_004932b0  (8 байт)
void Unwind_004932b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x4932b8  FUN_004932b8  (8 байт)
void Unwind_004932b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4932c0  FUN_004932c0  (8 байт)
void Unwind_004932c0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4932c8  FUN_004932c8  (8 байт)
void Unwind_004932c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4932e0  FUN_004932e0  (11 байт)
void Unwind_004932e0(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x493300  FUN_00493300  (8 байт)
void Unwind_00493300(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x493308  FUN_00493308  (8 байт)
void Unwind_00493308(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x493310  FUN_00493310  (23 байт)
void Unwind_00493310(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x493340  FUN_00493340  (11 байт)
void Unwind_00493340(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x14) + 0x18));
  return;
}

// ===== 0x493360  FUN_00493360  (8 байт)
void Unwind_00493360(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x493368  FUN_00493368  (11 байт)
void Unwind_00493368(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x18));
  return;
}

// ===== 0x493373  FUN_00493373  (11 байт)
void Unwind_00493373(void)

{
  int unaff_EBP;
  
  FUN_004461f0((void *)(*(int *)(unaff_EBP + -0x10) + 0x1c));
  return;
}

// ===== 0x493390  FUN_00493390  (11 байт)
void Unwind_00493390(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4933b0  FUN_004933b0  (11 байт)
void Unwind_004933b0(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4933d0  FUN_004933d0  (8 байт)
void Unwind_004933d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4933d8  FUN_004933d8  (8 байт)
void Unwind_004933d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4933e0  FUN_004933e0  (8 байт)
void Unwind_004933e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4933e8  FUN_004933e8  (23 байт)
void Unwind_004933e8(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x493410  FUN_00493410  (8 байт)
void Unwind_00493410(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x493418  FUN_00493418  (8 байт)
void Unwind_00493418(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x493420  FUN_00493420  (8 байт)
void Unwind_00493420(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x493428  FUN_00493428  (8 байт)
void Unwind_00493428(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x493440  FUN_00493440  (8 байт)
void Unwind_00493440(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x493448  FUN_00493448  (8 байт)
void Unwind_00493448(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x493450  FUN_00493450  (8 байт)
void Unwind_00493450(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x493458  FUN_00493458  (8 байт)
void Unwind_00493458(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x493470  FUN_00493470  (8 байт)
void Unwind_00493470(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x493478  FUN_00493478  (8 байт)
void Unwind_00493478(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x493480  FUN_00493480  (8 байт)
void Unwind_00493480(void)

{
  int unaff_EBP;
  
  FUN_00445e70((void *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x493488  FUN_00493488  (8 байт)
void Unwind_00493488(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x493490  FUN_00493490  (8 байт)
void Unwind_00493490(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x4934b0  FUN_004934b0  (8 байт)
void Unwind_004934b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4934b8  FUN_004934b8  (8 байт)
void Unwind_004934b8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4934c0  FUN_004934c0  (8 байт)
void Unwind_004934c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x4934c8  FUN_004934c8  (8 байт)
void Unwind_004934c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x4934d0  FUN_004934d0  (8 байт)
void Unwind_004934d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x4934d8  FUN_004934d8  (8 байт)
void Unwind_004934d8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x28));
  return;
}

// ===== 0x4934e0  FUN_004934e0  (8 байт)
void Unwind_004934e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x4934e8  FUN_004934e8  (8 байт)
void Unwind_004934e8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x28));
  return;
}

// ===== 0x4934f0  FUN_004934f0  (8 байт)
void Unwind_004934f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x4934f8  FUN_004934f8  (8 байт)
void Unwind_004934f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x493500  FUN_00493500  (8 байт)
void Unwind_00493500(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x493508  FUN_00493508  (8 байт)
void Unwind_00493508(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x493510  FUN_00493510  (8 байт)
void Unwind_00493510(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x28));
  return;
}

// ===== 0x493518  FUN_00493518  (8 байт)
void Unwind_00493518(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x493520  FUN_00493520  (8 байт)
void Unwind_00493520(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x493528  FUN_00493528  (8 байт)
void Unwind_00493528(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x493530  FUN_00493530  (8 байт)
void Unwind_00493530(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x493538  FUN_00493538  (8 байт)
void Unwind_00493538(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x24));
  return;
}

// ===== 0x493540  FUN_00493540  (8 байт)
void Unwind_00493540(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x20));
  return;
}

// ===== 0x493548  FUN_00493548  (8 байт)
void Unwind_00493548(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x493550  FUN_00493550  (8 байт)
void Unwind_00493550(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x493558  FUN_00493558  (8 байт)
void Unwind_00493558(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x493560  FUN_00493560  (8 байт)
void Unwind_00493560(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x493568  FUN_00493568  (8 байт)
void Unwind_00493568(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x493580  FUN_00493580  (8 байт)
void Unwind_00493580(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x493588  FUN_00493588  (11 байт)
void Unwind_00493588(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x4935a0  FUN_004935a0  (8 байт)
void Unwind_004935a0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x4935a8  FUN_004935a8  (8 байт)
void Unwind_004935a8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4935c0  FUN_004935c0  (8 байт)
void Unwind_004935c0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4935c8  FUN_004935c8  (8 байт)
void Unwind_004935c8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4935d0  FUN_004935d0  (8 байт)
void Unwind_004935d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4935d8  FUN_004935d8  (8 байт)
void Unwind_004935d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x4935e0  FUN_004935e0  (8 байт)
void Unwind_004935e0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4935e8  FUN_004935e8  (8 байт)
void Unwind_004935e8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x493600  FUN_00493600  (11 байт)
void Unwind_00493600(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x493620  FUN_00493620  (8 байт)
void Unwind_00493620(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x493628  FUN_00493628  (8 байт)
void Unwind_00493628(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x493630  FUN_00493630  (23 байт)
void Unwind_00493630(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x493660  FUN_00493660  (8 байт)
void Unwind_00493660(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x493668  FUN_00493668  (8 байт)
void Unwind_00493668(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x493670  FUN_00493670  (8 байт)
void Unwind_00493670(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x493690  FUN_00493690  (11 байт)
void Unwind_00493690(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4936b0  FUN_004936b0  (8 байт)
void Unwind_004936b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4936b8  FUN_004936b8  (8 байт)
void Unwind_004936b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4936d0  FUN_004936d0  (8 байт)
void Unwind_004936d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4936d8  FUN_004936d8  (23 байт)
void Unwind_004936d8(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x493700  FUN_00493700  (11 байт)
void Unwind_00493700(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x49370b  FUN_0049370b  (11 байт)
void Unwind_0049370b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 8));
  return;
}

// ===== 0x493720  FUN_00493720  (8 байт)
void Unwind_00493720(void)

{
  int unaff_EBP;
  
  FUN_0044bb80(*(int **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x493728  FUN_00493728  (11 байт)
void Unwind_00493728(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x493733  FUN_00493733  (11 байт)
void Unwind_00493733(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 8));
  return;
}

// ===== 0x493750  FUN_00493750  (8 байт)
void Unwind_00493750(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x493770  FUN_00493770  (8 байт)
void Unwind_00493770(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x493778  FUN_00493778  (8 байт)
void Unwind_00493778(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x493790  FUN_00493790  (17 байт)
void Unwind_00493790(void)

{
  FUN_00416610();
  return;
}

// ===== 0x4937b0  FUN_004937b0  (8 байт)
void Unwind_004937b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4937b8  FUN_004937b8  (8 байт)
void Unwind_004937b8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4937c0  FUN_004937c0  (8 байт)
void Unwind_004937c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4937c8  FUN_004937c8  (8 байт)
void Unwind_004937c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4937d0  FUN_004937d0  (8 байт)
void Unwind_004937d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4937d8  FUN_004937d8  (23 байт)
void Unwind_004937d8(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x24) & 1) != 0) {
    FUN_0044bb80((int *)(unaff_EBP + -0x1c));
    return;
  }
  return;
}

// ===== 0x4937ef  FUN_004937ef  (23 байт)
void Unwind_004937ef(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x24) & 2) != 0) {
    FUN_0044bb80((int *)(unaff_EBP + -0x20));
    return;
  }
  return;
}

// ===== 0x493806  FUN_00493806  (8 байт)
void Unwind_00493806(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x49380e  FUN_0049380e  (8 байт)
void Unwind_0049380e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x493820  FUN_00493820  (8 байт)
void Unwind_00493820(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x493828  FUN_00493828  (8 байт)
void Unwind_00493828(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x493830  FUN_00493830  (8 байт)
void Unwind_00493830(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x493838  FUN_00493838  (8 байт)
void Unwind_00493838(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x493840  FUN_00493840  (8 байт)
void Unwind_00493840(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x493848  FUN_00493848  (23 байт)
void Unwind_00493848(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x20) & 1) != 0) {
    FUN_0044bb80((int *)(unaff_EBP + -0x18));
    return;
  }
  return;
}

// ===== 0x49385f  FUN_0049385f  (23 байт)
void Unwind_0049385f(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x20) & 2) != 0) {
    FUN_0044bb80((int *)(unaff_EBP + -0x1c));
    return;
  }
  return;
}

// ===== 0x493876  FUN_00493876  (8 байт)
void Unwind_00493876(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x49387e  FUN_0049387e  (8 байт)
void Unwind_0049387e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x493890  FUN_00493890  (8 байт)
void Unwind_00493890(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x493898  FUN_00493898  (8 байт)
void Unwind_00493898(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4938a0  FUN_004938a0  (8 байт)
void Unwind_004938a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x4938a8  FUN_004938a8  (8 байт)
void Unwind_004938a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x5c));
  return;
}

// ===== 0x4938b0  FUN_004938b0  (8 байт)
void Unwind_004938b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x60));
  return;
}

// ===== 0x4938b8  FUN_004938b8  (8 байт)
void Unwind_004938b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x58));
  return;
}

// ===== 0x4938c0  FUN_004938c0  (8 байт)
void Unwind_004938c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x54));
  return;
}

// ===== 0x4938c8  FUN_004938c8  (8 байт)
void Unwind_004938c8(void)

{
  int unaff_EBP;
  
  FUN_0043ef40((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x4938d0  FUN_004938d0  (8 байт)
void Unwind_004938d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x4938d8  FUN_004938d8  (8 байт)
void Unwind_004938d8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x4938e0  FUN_004938e0  (8 байт)
void Unwind_004938e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x50));
  return;
}

// ===== 0x4938e8  FUN_004938e8  (8 байт)
void Unwind_004938e8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x4938f0  FUN_004938f0  (8 байт)
void Unwind_004938f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x493910  FUN_00493910  (8 байт)
void Unwind_00493910(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x493918  FUN_00493918  (8 байт)
void Unwind_00493918(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x493920  FUN_00493920  (8 байт)
void Unwind_00493920(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x68));
  return;
}

// ===== 0x493928  FUN_00493928  (11 байт)
void Unwind_00493928(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x84));
  return;
}

// ===== 0x493933  FUN_00493933  (8 байт)
void Unwind_00493933(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x70));
  return;
}

// ===== 0x49393b  FUN_0049393b  (8 байт)
void Unwind_0049393b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x80));
  return;
}

// ===== 0x493943  FUN_00493943  (11 байт)
void Unwind_00493943(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x88));
  return;
}

// ===== 0x49394e  FUN_0049394e  (8 байт)
void Unwind_0049394e(void)

{
  int unaff_EBP;
  
  FUN_0043ef40((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x493956  FUN_00493956  (8 байт)
void Unwind_00493956(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x49395e  FUN_0049395e  (8 байт)
void Unwind_0049395e(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x493966  FUN_00493966  (8 байт)
void Unwind_00493966(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -100));
  return;
}

// ===== 0x49396e  FUN_0049396e  (8 байт)
void Unwind_0049396e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x60));
  return;
}

// ===== 0x493976  FUN_00493976  (8 байт)
void Unwind_00493976(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x5c));
  return;
}

// ===== 0x49397e  FUN_0049397e  (8 байт)
void Unwind_0049397e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x58));
  return;
}

// ===== 0x493986  FUN_00493986  (8 байт)
void Unwind_00493986(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x54));
  return;
}

// ===== 0x49398e  FUN_0049398e  (8 байт)
void Unwind_0049398e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x50));
  return;
}

// ===== 0x493996  FUN_00493996  (8 байт)
void Unwind_00493996(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x49399e  FUN_0049399e  (8 байт)
void Unwind_0049399e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x4939a6  FUN_004939a6  (8 байт)
void Unwind_004939a6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x4939ae  FUN_004939ae  (8 байт)
void Unwind_004939ae(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x4939b6  FUN_004939b6  (23 байт)
void Unwind_004939b6(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x6c) & 1) != 0) {
    FUN_0044bb80((int *)(unaff_EBP + -0x44));
    return;
  }
  return;
}

// ===== 0x4939cd  FUN_004939cd  (23 байт)
void Unwind_004939cd(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x6c) & 2) != 0) {
    FUN_0044bb80((int *)(unaff_EBP + -0x40));
    return;
  }
  return;
}

// ===== 0x4939e4  FUN_004939e4  (8 байт)
void Unwind_004939e4(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x493a00  FUN_00493a00  (8 байт)
void Unwind_00493a00(void)

{
  int unaff_EBP;
  
  FUN_00404350(unaff_EBP + -0x50);
  return;
}

// ===== 0x493a20  FUN_00493a20  (11 байт)
void Unwind_00493a20(void)

{
  int unaff_EBP;
  
  FUN_00477c70((void *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x493a2b  FUN_00493a2b  (11 байт)
void Unwind_00493a2b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x18));
  return;
}

// ===== 0x493a40  FUN_00493a40  (11 байт)
void Unwind_00493a40(void)

{
  int unaff_EBP;
  
  FUN_00477c70((void *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x493a4b  FUN_00493a4b  (11 байт)
void Unwind_00493a4b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x18));
  return;
}

// ===== 0x493a56  FUN_00493a56  (11 байт)
void Unwind_00493a56(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x1c));
  return;
}

// ===== 0x493a70  FUN_00493a70  (8 байт)
void Unwind_00493a70(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x493a78  FUN_00493a78  (8 байт)
void Unwind_00493a78(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x493a80  FUN_00493a80  (8 байт)
void Unwind_00493a80(void)

{
  int unaff_EBP;
  
  FUN_00476a20((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x493aa0  FUN_00493aa0  (11 байт)
void Unwind_00493aa0(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x493ac0  FUN_00493ac0  (8 байт)
void Unwind_00493ac0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x493ac8  FUN_00493ac8  (8 байт)
void Unwind_00493ac8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x493ad0  FUN_00493ad0  (8 байт)
void Unwind_00493ad0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x493ad8  FUN_00493ad8  (8 байт)
void Unwind_00493ad8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x493ae0  FUN_00493ae0  (23 байт)
void Unwind_00493ae0(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x493b10  FUN_00493b10  (8 байт)
void Unwind_00493b10(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x493b18  FUN_00493b18  (8 байт)
void Unwind_00493b18(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x493b20  FUN_00493b20  (8 байт)
void Unwind_00493b20(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x493b28  FUN_00493b28  (8 байт)
void Unwind_00493b28(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x493b30  FUN_00493b30  (8 байт)
void Unwind_00493b30(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x493b38  FUN_00493b38  (8 байт)
void Unwind_00493b38(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x493b40  FUN_00493b40  (23 байт)
void Unwind_00493b40(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x493b70  FUN_00493b70  (8 байт)
void Unwind_00493b70(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x493b90  FUN_00493b90  (8 байт)
void Unwind_00493b90(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x493b98  FUN_00493b98  (8 байт)
void Unwind_00493b98(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x493ba0  FUN_00493ba0  (8 байт)
void Unwind_00493ba0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x493ba8  FUN_00493ba8  (8 байт)
void Unwind_00493ba8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x493bb0  FUN_00493bb0  (8 байт)
void Unwind_00493bb0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x38));
  return;
}

// ===== 0x493bb8  FUN_00493bb8  (8 байт)
void Unwind_00493bb8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x493bc0  FUN_00493bc0  (8 байт)
void Unwind_00493bc0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x38));
  return;
}

// ===== 0x493bc8  FUN_00493bc8  (8 байт)
void Unwind_00493bc8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x493bd0  FUN_00493bd0  (8 байт)
void Unwind_00493bd0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x493bf0  FUN_00493bf0  (8 байт)
void Unwind_00493bf0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x493bf8  FUN_00493bf8  (8 байт)
void Unwind_00493bf8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x493c00  FUN_00493c00  (8 байт)
void Unwind_00493c00(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x493c08  FUN_00493c08  (8 байт)
void Unwind_00493c08(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x20));
  return;
}

// ===== 0x493c10  FUN_00493c10  (8 байт)
void Unwind_00493c10(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x493c18  FUN_00493c18  (8 байт)
void Unwind_00493c18(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x20));
  return;
}

// ===== 0x493c20  FUN_00493c20  (8 байт)
void Unwind_00493c20(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x493c28  FUN_00493c28  (8 байт)
void Unwind_00493c28(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x493c30  FUN_00493c30  (8 байт)
void Unwind_00493c30(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x493c38  FUN_00493c38  (8 байт)
void Unwind_00493c38(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x493c40  FUN_00493c40  (8 байт)
void Unwind_00493c40(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x493c48  FUN_00493c48  (8 байт)
void Unwind_00493c48(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x493c50  FUN_00493c50  (8 байт)
void Unwind_00493c50(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x493c58  FUN_00493c58  (8 байт)
void Unwind_00493c58(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x493c70  FUN_00493c70  (8 байт)
void Unwind_00493c70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x493c78  FUN_00493c78  (23 байт)
void Unwind_00493c78(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x493ca0  FUN_00493ca0  (8 байт)
void Unwind_00493ca0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x493ca8  FUN_00493ca8  (8 байт)
void Unwind_00493ca8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x493cb0  FUN_00493cb0  (8 байт)
void Unwind_00493cb0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x493cb8  FUN_00493cb8  (8 байт)
void Unwind_00493cb8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x493cc0  FUN_00493cc0  (8 байт)
void Unwind_00493cc0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x493cc8  FUN_00493cc8  (8 байт)
void Unwind_00493cc8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x493cd0  FUN_00493cd0  (8 байт)
void Unwind_00493cd0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x28));
  return;
}

// ===== 0x493cd8  FUN_00493cd8  (8 байт)
void Unwind_00493cd8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x493ce0  FUN_00493ce0  (8 байт)
void Unwind_00493ce0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x493ce8  FUN_00493ce8  (8 байт)
void Unwind_00493ce8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x28));
  return;
}

// ===== 0x493cf0  FUN_00493cf0  (8 байт)
void Unwind_00493cf0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x493cf8  FUN_00493cf8  (8 байт)
void Unwind_00493cf8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x24));
  return;
}

// ===== 0x493d00  FUN_00493d00  (8 байт)
void Unwind_00493d00(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x20));
  return;
}

// ===== 0x493d08  FUN_00493d08  (8 байт)
void Unwind_00493d08(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x493d10  FUN_00493d10  (8 байт)
void Unwind_00493d10(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x493d18  FUN_00493d18  (8 байт)
void Unwind_00493d18(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x20));
  return;
}

// ===== 0x493d20  FUN_00493d20  (8 байт)
void Unwind_00493d20(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x24));
  return;
}

// ===== 0x493d28  FUN_00493d28  (8 байт)
void Unwind_00493d28(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x493d30  FUN_00493d30  (8 байт)
void Unwind_00493d30(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x493d38  FUN_00493d38  (8 байт)
void Unwind_00493d38(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x20));
  return;
}

// ===== 0x493d40  FUN_00493d40  (8 байт)
void Unwind_00493d40(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x24));
  return;
}

// ===== 0x493d48  FUN_00493d48  (8 байт)
void Unwind_00493d48(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x493d50  FUN_00493d50  (8 байт)
void Unwind_00493d50(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x493d58  FUN_00493d58  (8 байт)
void Unwind_00493d58(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x20));
  return;
}

// ===== 0x493d60  FUN_00493d60  (8 байт)
void Unwind_00493d60(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x24));
  return;
}

// ===== 0x493d68  FUN_00493d68  (8 байт)
void Unwind_00493d68(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x493d70  FUN_00493d70  (8 байт)
void Unwind_00493d70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x493d90  FUN_00493d90  (8 байт)
void Unwind_00493d90(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x493d98  FUN_00493d98  (8 байт)
void Unwind_00493d98(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x493da0  FUN_00493da0  (8 байт)
void Unwind_00493da0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x493da8  FUN_00493da8  (8 байт)
void Unwind_00493da8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x493db0  FUN_00493db0  (8 байт)
void Unwind_00493db0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x493db8  FUN_00493db8  (8 байт)
void Unwind_00493db8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x493dc0  FUN_00493dc0  (8 байт)
void Unwind_00493dc0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x493dc8  FUN_00493dc8  (8 байт)
void Unwind_00493dc8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x493de0  FUN_00493de0  (23 байт)
void Unwind_00493de0(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x10) & 1) != 0) {
    FUN_0044bb80((int *)(unaff_EBP + -0x14));
    return;
  }
  return;
}

// ===== 0x493df7  FUN_00493df7  (23 байт)
void Unwind_00493df7(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x10) & 2) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x493e20  FUN_00493e20  (8 байт)
void Unwind_00493e20(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x493e28  FUN_00493e28  (8 байт)
void Unwind_00493e28(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x493e40  FUN_00493e40  (8 байт)
void Unwind_00493e40(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x493e48  FUN_00493e48  (8 байт)
void Unwind_00493e48(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x493e50  FUN_00493e50  (8 байт)
void Unwind_00493e50(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x493e58  FUN_00493e58  (8 байт)
void Unwind_00493e58(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x493e60  FUN_00493e60  (8 байт)
void Unwind_00493e60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x493e68  FUN_00493e68  (8 байт)
void Unwind_00493e68(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x493e80  FUN_00493e80  (8 байт)
void Unwind_00493e80(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x493e88  FUN_00493e88  (23 байт)
void Unwind_00493e88(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x493eb0  FUN_00493eb0  (8 байт)
void Unwind_00493eb0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x493eb8  FUN_00493eb8  (8 байт)
void Unwind_00493eb8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x493ec0  FUN_00493ec0  (8 байт)
void Unwind_00493ec0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x493ec8  FUN_00493ec8  (8 байт)
void Unwind_00493ec8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x493ed0  FUN_00493ed0  (8 байт)
void Unwind_00493ed0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x493ed8  FUN_00493ed8  (8 байт)
void Unwind_00493ed8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x493ee0  FUN_00493ee0  (8 байт)
void Unwind_00493ee0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x493f00  FUN_00493f00  (8 байт)
void Unwind_00493f00(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x493f08  FUN_00493f08  (8 байт)
void Unwind_00493f08(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x493f20  FUN_00493f20  (8 байт)
void Unwind_00493f20(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x493f28  FUN_00493f28  (8 байт)
void Unwind_00493f28(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x493f30  FUN_00493f30  (11 байт)
void Unwind_00493f30(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x493f50  FUN_00493f50  (8 байт)
void Unwind_00493f50(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x493f58  FUN_00493f58  (8 байт)
void Unwind_00493f58(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x493f60  FUN_00493f60  (8 байт)
void Unwind_00493f60(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x493f68  FUN_00493f68  (8 байт)
void Unwind_00493f68(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x493f70  FUN_00493f70  (8 байт)
void Unwind_00493f70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x493f90  FUN_00493f90  (8 байт)
void Unwind_00493f90(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x493f98  FUN_00493f98  (8 байт)
void Unwind_00493f98(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x493fa0  FUN_00493fa0  (8 байт)
void Unwind_00493fa0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x493fa8  FUN_00493fa8  (8 байт)
void Unwind_00493fa8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x493fb0  FUN_00493fb0  (8 байт)
void Unwind_00493fb0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x493fd0  FUN_00493fd0  (8 байт)
void Unwind_00493fd0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x493fd8  FUN_00493fd8  (8 байт)
void Unwind_00493fd8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x493fe0  FUN_00493fe0  (8 байт)
void Unwind_00493fe0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x493fe8  FUN_00493fe8  (8 байт)
void Unwind_00493fe8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x493ff0  FUN_00493ff0  (8 байт)
void Unwind_00493ff0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x493ff8  FUN_00493ff8  (8 байт)
void Unwind_00493ff8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x494010  FUN_00494010  (8 байт)
void Unwind_00494010(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x494030  FUN_00494030  (8 байт)
void Unwind_00494030(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x494050  FUN_00494050  (8 байт)
void Unwind_00494050(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x494058  FUN_00494058  (8 байт)
void Unwind_00494058(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494060  FUN_00494060  (8 байт)
void Unwind_00494060(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x494068  FUN_00494068  (8 байт)
void Unwind_00494068(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x494070  FUN_00494070  (8 байт)
void Unwind_00494070(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + 0x10));
  return;
}

// ===== 0x494078  FUN_00494078  (8 байт)
void Unwind_00494078(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x494080  FUN_00494080  (8 байт)
void Unwind_00494080(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4940a0  FUN_004940a0  (8 байт)
void Unwind_004940a0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x4940a8  FUN_004940a8  (8 байт)
void Unwind_004940a8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x4940b0  FUN_004940b0  (8 байт)
void Unwind_004940b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4940b8  FUN_004940b8  (8 байт)
void Unwind_004940b8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4940c0  FUN_004940c0  (8 байт)
void Unwind_004940c0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4940c8  FUN_004940c8  (8 байт)
void Unwind_004940c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4940e0  FUN_004940e0  (8 байт)
void Unwind_004940e0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x4940e8  FUN_004940e8  (8 байт)
void Unwind_004940e8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4940f0  FUN_004940f0  (8 байт)
void Unwind_004940f0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4940f8  FUN_004940f8  (8 байт)
void Unwind_004940f8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x494100  FUN_00494100  (8 байт)
void Unwind_00494100(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494120  FUN_00494120  (8 байт)
void Unwind_00494120(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x494128  FUN_00494128  (8 байт)
void Unwind_00494128(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494130  FUN_00494130  (8 байт)
void Unwind_00494130(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x494138  FUN_00494138  (8 байт)
void Unwind_00494138(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x494140  FUN_00494140  (8 байт)
void Unwind_00494140(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x494160  FUN_00494160  (8 байт)
void Unwind_00494160(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x494168  FUN_00494168  (8 байт)
void Unwind_00494168(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494170  FUN_00494170  (8 байт)
void Unwind_00494170(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x494178  FUN_00494178  (8 байт)
void Unwind_00494178(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x494180  FUN_00494180  (8 байт)
void Unwind_00494180(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4941a0  FUN_004941a0  (8 байт)
void Unwind_004941a0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x4941a8  FUN_004941a8  (8 байт)
void Unwind_004941a8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x4941b0  FUN_004941b0  (8 байт)
void Unwind_004941b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4941b8  FUN_004941b8  (8 байт)
void Unwind_004941b8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4941c0  FUN_004941c0  (8 байт)
void Unwind_004941c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4941c8  FUN_004941c8  (8 байт)
void Unwind_004941c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4941e0  FUN_004941e0  (8 байт)
void Unwind_004941e0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4941e8  FUN_004941e8  (8 байт)
void Unwind_004941e8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4941f0  FUN_004941f0  (8 байт)
void Unwind_004941f0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4941f8  FUN_004941f8  (8 байт)
void Unwind_004941f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x494200  FUN_00494200  (8 байт)
void Unwind_00494200(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494220  FUN_00494220  (8 байт)
void Unwind_00494220(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x494228  FUN_00494228  (8 байт)
void Unwind_00494228(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x494230  FUN_00494230  (8 байт)
void Unwind_00494230(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494250  FUN_00494250  (8 байт)
void Unwind_00494250(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x494258  FUN_00494258  (8 байт)
void Unwind_00494258(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494260  FUN_00494260  (8 байт)
void Unwind_00494260(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494268  FUN_00494268  (8 байт)
void Unwind_00494268(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x494270  FUN_00494270  (8 байт)
void Unwind_00494270(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x494278  FUN_00494278  (8 байт)
void Unwind_00494278(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x494280  FUN_00494280  (8 байт)
void Unwind_00494280(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x494288  FUN_00494288  (8 байт)
void Unwind_00494288(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x494290  FUN_00494290  (8 байт)
void Unwind_00494290(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x494298  FUN_00494298  (23 байт)
void Unwind_00494298(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x20) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x4942af  FUN_004942af  (8 байт)
void Unwind_004942af(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4942b7  FUN_004942b7  (8 байт)
void Unwind_004942b7(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4942bf  FUN_004942bf  (8 байт)
void Unwind_004942bf(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4942c7  FUN_004942c7  (8 байт)
void Unwind_004942c7(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4942cf  FUN_004942cf  (8 байт)
void Unwind_004942cf(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4942d7  FUN_004942d7  (8 байт)
void Unwind_004942d7(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4942f0  FUN_004942f0  (8 байт)
void Unwind_004942f0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x4942f8  FUN_004942f8  (8 байт)
void Unwind_004942f8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x494300  FUN_00494300  (8 байт)
void Unwind_00494300(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494308  FUN_00494308  (8 байт)
void Unwind_00494308(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x24));
  return;
}

// ===== 0x494310  FUN_00494310  (8 байт)
void Unwind_00494310(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x494318  FUN_00494318  (8 байт)
void Unwind_00494318(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x494320  FUN_00494320  (8 байт)
void Unwind_00494320(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x494328  FUN_00494328  (8 байт)
void Unwind_00494328(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x494330  FUN_00494330  (8 байт)
void Unwind_00494330(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x494338  FUN_00494338  (8 байт)
void Unwind_00494338(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x494340  FUN_00494340  (8 байт)
void Unwind_00494340(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x494348  FUN_00494348  (8 байт)
void Unwind_00494348(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x494350  FUN_00494350  (23 байт)
void Unwind_00494350(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x20) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x494380  FUN_00494380  (8 байт)
void Unwind_00494380(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x494388  FUN_00494388  (8 байт)
void Unwind_00494388(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494390  FUN_00494390  (8 байт)
void Unwind_00494390(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x494398  FUN_00494398  (8 байт)
void Unwind_00494398(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x4943a0  FUN_004943a0  (8 байт)
void Unwind_004943a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4943a8  FUN_004943a8  (8 байт)
void Unwind_004943a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x4943b0  FUN_004943b0  (8 байт)
void Unwind_004943b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4943b8  FUN_004943b8  (8 байт)
void Unwind_004943b8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4943c0  FUN_004943c0  (8 байт)
void Unwind_004943c0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4943c8  FUN_004943c8  (8 байт)
void Unwind_004943c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4943d0  FUN_004943d0  (8 байт)
void Unwind_004943d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4943d8  FUN_004943d8  (8 байт)
void Unwind_004943d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4943e0  FUN_004943e0  (8 байт)
void Unwind_004943e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x494400  FUN_00494400  (8 байт)
void Unwind_00494400(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x494408  FUN_00494408  (8 байт)
void Unwind_00494408(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x494410  FUN_00494410  (8 байт)
void Unwind_00494410(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x494418  FUN_00494418  (8 байт)
void Unwind_00494418(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494420  FUN_00494420  (8 байт)
void Unwind_00494420(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x20));
  return;
}

// ===== 0x494428  FUN_00494428  (8 байт)
void Unwind_00494428(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x494430  FUN_00494430  (8 байт)
void Unwind_00494430(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x494438  FUN_00494438  (8 байт)
void Unwind_00494438(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x494440  FUN_00494440  (23 байт)
void Unwind_00494440(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x1c) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x494470  FUN_00494470  (8 байт)
void Unwind_00494470(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x494478  FUN_00494478  (8 байт)
void Unwind_00494478(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494480  FUN_00494480  (8 байт)
void Unwind_00494480(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x494488  FUN_00494488  (8 байт)
void Unwind_00494488(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x20));
  return;
}

// ===== 0x494490  FUN_00494490  (8 байт)
void Unwind_00494490(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x494498  FUN_00494498  (8 байт)
void Unwind_00494498(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x4944a0  FUN_004944a0  (8 байт)
void Unwind_004944a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x4944a8  FUN_004944a8  (8 байт)
void Unwind_004944a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x4944c0  FUN_004944c0  (8 байт)
void Unwind_004944c0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x4944c8  FUN_004944c8  (8 байт)
void Unwind_004944c8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4944d0  FUN_004944d0  (8 байт)
void Unwind_004944d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4944d8  FUN_004944d8  (8 байт)
void Unwind_004944d8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4944e0  FUN_004944e0  (8 байт)
void Unwind_004944e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4944e8  FUN_004944e8  (8 байт)
void Unwind_004944e8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4944f0  FUN_004944f0  (8 байт)
void Unwind_004944f0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4944f8  FUN_004944f8  (8 байт)
void Unwind_004944f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x494510  FUN_00494510  (8 байт)
void Unwind_00494510(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494518  FUN_00494518  (8 байт)
void Unwind_00494518(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x494520  FUN_00494520  (8 байт)
void Unwind_00494520(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x494528  FUN_00494528  (8 байт)
void Unwind_00494528(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494540  FUN_00494540  (11 байт)
void Unwind_00494540(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x494560  FUN_00494560  (8 байт)
void Unwind_00494560(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x494568  FUN_00494568  (8 байт)
void Unwind_00494568(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x494570  FUN_00494570  (8 байт)
void Unwind_00494570(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x494578  FUN_00494578  (8 байт)
void Unwind_00494578(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494580  FUN_00494580  (8 байт)
void Unwind_00494580(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x494588  FUN_00494588  (8 байт)
void Unwind_00494588(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x494590  FUN_00494590  (8 байт)
void Unwind_00494590(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494598  FUN_00494598  (8 байт)
void Unwind_00494598(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x4945a0  FUN_004945a0  (8 байт)
void Unwind_004945a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x4945a8  FUN_004945a8  (8 байт)
void Unwind_004945a8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4945b0  FUN_004945b0  (8 байт)
void Unwind_004945b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4945b8  FUN_004945b8  (8 байт)
void Unwind_004945b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4945c0  FUN_004945c0  (8 байт)
void Unwind_004945c0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4945c8  FUN_004945c8  (8 байт)
void Unwind_004945c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4945d0  FUN_004945d0  (8 байт)
void Unwind_004945d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4945d8  FUN_004945d8  (8 байт)
void Unwind_004945d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4945e0  FUN_004945e0  (8 байт)
void Unwind_004945e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4945e8  FUN_004945e8  (8 байт)
void Unwind_004945e8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494600  FUN_00494600  (8 байт)
void Unwind_00494600(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494608  FUN_00494608  (8 байт)
void Unwind_00494608(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x494610  FUN_00494610  (8 байт)
void Unwind_00494610(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494618  FUN_00494618  (8 байт)
void Unwind_00494618(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x494620  FUN_00494620  (8 байт)
void Unwind_00494620(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x494628  FUN_00494628  (8 байт)
void Unwind_00494628(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494640  FUN_00494640  (8 байт)
void Unwind_00494640(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494648  FUN_00494648  (8 байт)
void Unwind_00494648(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x494650  FUN_00494650  (8 байт)
void Unwind_00494650(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x494658  FUN_00494658  (8 байт)
void Unwind_00494658(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x494660  FUN_00494660  (8 байт)
void Unwind_00494660(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494668  FUN_00494668  (8 байт)
void Unwind_00494668(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494670  FUN_00494670  (8 байт)
void Unwind_00494670(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494690  FUN_00494690  (11 байт)
void Unwind_00494690(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4946b0  FUN_004946b0  (8 байт)
void Unwind_004946b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x4946b8  FUN_004946b8  (8 байт)
void Unwind_004946b8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4946c0  FUN_004946c0  (8 байт)
void Unwind_004946c0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4946c8  FUN_004946c8  (8 байт)
void Unwind_004946c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4946d0  FUN_004946d0  (8 байт)
void Unwind_004946d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4946d8  FUN_004946d8  (8 байт)
void Unwind_004946d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4946e0  FUN_004946e0  (8 байт)
void Unwind_004946e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4946e8  FUN_004946e8  (8 байт)
void Unwind_004946e8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4946f0  FUN_004946f0  (8 байт)
void Unwind_004946f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4946f8  FUN_004946f8  (8 байт)
void Unwind_004946f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494700  FUN_00494700  (8 байт)
void Unwind_00494700(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494708  FUN_00494708  (8 байт)
void Unwind_00494708(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494720  FUN_00494720  (8 байт)
void Unwind_00494720(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x494728  FUN_00494728  (8 байт)
void Unwind_00494728(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x494730  FUN_00494730  (8 байт)
void Unwind_00494730(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494738  FUN_00494738  (8 байт)
void Unwind_00494738(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x494750  FUN_00494750  (11 байт)
void Unwind_00494750(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x494770  FUN_00494770  (8 байт)
void Unwind_00494770(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x494778  FUN_00494778  (11 байт)
void Unwind_00494778(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x20) + 0xc));
  return;
}

// ===== 0x494790  FUN_00494790  (8 байт)
void Unwind_00494790(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x494798  FUN_00494798  (8 байт)
void Unwind_00494798(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x4947a0  FUN_004947a0  (8 байт)
void Unwind_004947a0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4947a8  FUN_004947a8  (11 байт)
void Unwind_004947a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x4947b3  FUN_004947b3  (11 байт)
void Unwind_004947b3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x18));
  return;
}

// ===== 0x4947be  FUN_004947be  (8 байт)
void Unwind_004947be(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x4947c6  FUN_004947c6  (8 байт)
void Unwind_004947c6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x4947e0  FUN_004947e0  (8 байт)
void Unwind_004947e0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x4947e8  FUN_004947e8  (8 байт)
void Unwind_004947e8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4947f0  FUN_004947f0  (11 байт)
void Unwind_004947f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x494810  FUN_00494810  (8 байт)
void Unwind_00494810(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494818  FUN_00494818  (8 байт)
void Unwind_00494818(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x494820  FUN_00494820  (8 байт)
void Unwind_00494820(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x494828  FUN_00494828  (8 байт)
void Unwind_00494828(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x494830  FUN_00494830  (8 байт)
void Unwind_00494830(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x494838  FUN_00494838  (8 байт)
void Unwind_00494838(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x494840  FUN_00494840  (8 байт)
void Unwind_00494840(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x494848  FUN_00494848  (8 байт)
void Unwind_00494848(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x494850  FUN_00494850  (8 байт)
void Unwind_00494850(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494858  FUN_00494858  (8 байт)
void Unwind_00494858(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494860  FUN_00494860  (8 байт)
void Unwind_00494860(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494880  FUN_00494880  (11 байт)
void Unwind_00494880(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4948a0  FUN_004948a0  (11 байт)
void Unwind_004948a0(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4948c0  FUN_004948c0  (8 байт)
void Unwind_004948c0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4948c8  FUN_004948c8  (8 байт)
void Unwind_004948c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4948d0  FUN_004948d0  (23 байт)
void Unwind_004948d0(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x494900  FUN_00494900  (8 байт)
void Unwind_00494900(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x18));
  return;
}

// ===== 0x494908  FUN_00494908  (8 байт)
void Unwind_00494908(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x494910  FUN_00494910  (8 байт)
void Unwind_00494910(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494918  FUN_00494918  (8 байт)
void Unwind_00494918(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x494920  FUN_00494920  (23 байт)
void Unwind_00494920(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x494950  FUN_00494950  (8 байт)
void Unwind_00494950(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x494958  FUN_00494958  (8 байт)
void Unwind_00494958(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494960  FUN_00494960  (8 байт)
void Unwind_00494960(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x494968  FUN_00494968  (23 байт)
void Unwind_00494968(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x494990  FUN_00494990  (8 байт)
void Unwind_00494990(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494998  FUN_00494998  (8 байт)
void Unwind_00494998(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4949b0  FUN_004949b0  (8 байт)
void Unwind_004949b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4949d0  FUN_004949d0  (11 байт)
void Unwind_004949d0(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4949f0  FUN_004949f0  (8 байт)
void Unwind_004949f0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4949f8  FUN_004949f8  (8 байт)
void Unwind_004949f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x494a00  FUN_00494a00  (23 байт)
void Unwind_00494a00(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x494a30  FUN_00494a30  (8 байт)
void Unwind_00494a30(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494a38  FUN_00494a38  (8 байт)
void Unwind_00494a38(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x494a40  FUN_00494a40  (8 байт)
void Unwind_00494a40(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494a48  FUN_00494a48  (23 байт)
void Unwind_00494a48(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x10) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x494a70  FUN_00494a70  (8 байт)
void Unwind_00494a70(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x494a78  FUN_00494a78  (8 байт)
void Unwind_00494a78(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x494a90  FUN_00494a90  (8 байт)
void Unwind_00494a90(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x494a98  FUN_00494a98  (8 байт)
void Unwind_00494a98(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494aa0  FUN_00494aa0  (8 байт)
void Unwind_00494aa0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x494aa8  FUN_00494aa8  (8 байт)
void Unwind_00494aa8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494ab0  FUN_00494ab0  (8 байт)
void Unwind_00494ab0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x494ab8  FUN_00494ab8  (8 байт)
void Unwind_00494ab8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x494ad0  FUN_00494ad0  (8 байт)
void Unwind_00494ad0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494ad8  FUN_00494ad8  (8 байт)
void Unwind_00494ad8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x494ae0  FUN_00494ae0  (8 байт)
void Unwind_00494ae0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x494ae8  FUN_00494ae8  (8 байт)
void Unwind_00494ae8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x30));
  return;
}

// ===== 0x494af0  FUN_00494af0  (8 байт)
void Unwind_00494af0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x494af8  FUN_00494af8  (8 байт)
void Unwind_00494af8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x30));
  return;
}

// ===== 0x494b00  FUN_00494b00  (8 байт)
void Unwind_00494b00(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x494b08  FUN_00494b08  (8 байт)
void Unwind_00494b08(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x494b10  FUN_00494b10  (8 байт)
void Unwind_00494b10(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x494b18  FUN_00494b18  (8 байт)
void Unwind_00494b18(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x494b20  FUN_00494b20  (8 байт)
void Unwind_00494b20(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x494b40  FUN_00494b40  (8 байт)
void Unwind_00494b40(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x494b48  FUN_00494b48  (23 байт)
void Unwind_00494b48(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x494b70  FUN_00494b70  (8 байт)
void Unwind_00494b70(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x494b78  FUN_00494b78  (8 байт)
void Unwind_00494b78(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494b80  FUN_00494b80  (8 байт)
void Unwind_00494b80(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x494b88  FUN_00494b88  (8 байт)
void Unwind_00494b88(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x494b90  FUN_00494b90  (8 байт)
void Unwind_00494b90(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x494b98  FUN_00494b98  (8 байт)
void Unwind_00494b98(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494ba0  FUN_00494ba0  (8 байт)
void Unwind_00494ba0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494ba8  FUN_00494ba8  (8 байт)
void Unwind_00494ba8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494bb0  FUN_00494bb0  (8 байт)
void Unwind_00494bb0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494bb8  FUN_00494bb8  (8 байт)
void Unwind_00494bb8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494bc0  FUN_00494bc0  (8 байт)
void Unwind_00494bc0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494bc8  FUN_00494bc8  (8 байт)
void Unwind_00494bc8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494be0  FUN_00494be0  (8 байт)
void Unwind_00494be0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x494be8  FUN_00494be8  (8 байт)
void Unwind_00494be8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x494bf0  FUN_00494bf0  (8 байт)
void Unwind_00494bf0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494bf8  FUN_00494bf8  (8 байт)
void Unwind_00494bf8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x494c10  FUN_00494c10  (8 байт)
void Unwind_00494c10(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x494c18  FUN_00494c18  (8 байт)
void Unwind_00494c18(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x494c20  FUN_00494c20  (8 байт)
void Unwind_00494c20(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494c28  FUN_00494c28  (8 байт)
void Unwind_00494c28(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x494c40  FUN_00494c40  (8 байт)
void Unwind_00494c40(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494c48  FUN_00494c48  (8 байт)
void Unwind_00494c48(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x494c50  FUN_00494c50  (8 байт)
void Unwind_00494c50(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x494c58  FUN_00494c58  (8 байт)
void Unwind_00494c58(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x494c60  FUN_00494c60  (8 байт)
void Unwind_00494c60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494c68  FUN_00494c68  (8 байт)
void Unwind_00494c68(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494c70  FUN_00494c70  (8 байт)
void Unwind_00494c70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494c78  FUN_00494c78  (8 байт)
void Unwind_00494c78(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494c80  FUN_00494c80  (8 байт)
void Unwind_00494c80(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494c88  FUN_00494c88  (8 байт)
void Unwind_00494c88(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494ca0  FUN_00494ca0  (8 байт)
void Unwind_00494ca0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x494ca8  FUN_00494ca8  (8 байт)
void Unwind_00494ca8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494cb0  FUN_00494cb0  (8 байт)
void Unwind_00494cb0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x494cb8  FUN_00494cb8  (8 байт)
void Unwind_00494cb8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494cc0  FUN_00494cc0  (8 байт)
void Unwind_00494cc0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494cc8  FUN_00494cc8  (8 байт)
void Unwind_00494cc8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494cd0  FUN_00494cd0  (8 байт)
void Unwind_00494cd0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494cd8  FUN_00494cd8  (8 байт)
void Unwind_00494cd8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494ce0  FUN_00494ce0  (8 байт)
void Unwind_00494ce0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494ce8  FUN_00494ce8  (23 байт)
void Unwind_00494ce8(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x494d10  FUN_00494d10  (8 байт)
void Unwind_00494d10(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x494d18  FUN_00494d18  (8 байт)
void Unwind_00494d18(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x494d20  FUN_00494d20  (8 байт)
void Unwind_00494d20(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494d28  FUN_00494d28  (8 байт)
void Unwind_00494d28(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x494d30  FUN_00494d30  (8 байт)
void Unwind_00494d30(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494d38  FUN_00494d38  (8 байт)
void Unwind_00494d38(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x494d40  FUN_00494d40  (8 байт)
void Unwind_00494d40(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x494d48  FUN_00494d48  (8 байт)
void Unwind_00494d48(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x494d50  FUN_00494d50  (8 байт)
void Unwind_00494d50(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x494d58  FUN_00494d58  (8 байт)
void Unwind_00494d58(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x494d60  FUN_00494d60  (8 байт)
void Unwind_00494d60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x494d68  FUN_00494d68  (23 байт)
void Unwind_00494d68(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x494d90  FUN_00494d90  (8 байт)
void Unwind_00494d90(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494d98  FUN_00494d98  (8 байт)
void Unwind_00494d98(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x494da0  FUN_00494da0  (8 байт)
void Unwind_00494da0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494da8  FUN_00494da8  (8 байт)
void Unwind_00494da8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x494db0  FUN_00494db0  (8 байт)
void Unwind_00494db0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x494dd0  FUN_00494dd0  (8 байт)
void Unwind_00494dd0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x494dd8  FUN_00494dd8  (8 байт)
void Unwind_00494dd8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x494de0  FUN_00494de0  (8 байт)
void Unwind_00494de0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494de8  FUN_00494de8  (8 байт)
void Unwind_00494de8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x494df0  FUN_00494df0  (8 байт)
void Unwind_00494df0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x494df8  FUN_00494df8  (8 байт)
void Unwind_00494df8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494e00  FUN_00494e00  (8 байт)
void Unwind_00494e00(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x494e08  FUN_00494e08  (8 байт)
void Unwind_00494e08(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494e10  FUN_00494e10  (8 байт)
void Unwind_00494e10(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x494e18  FUN_00494e18  (8 байт)
void Unwind_00494e18(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494e30  FUN_00494e30  (8 байт)
void Unwind_00494e30(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x494e38  FUN_00494e38  (23 байт)
void Unwind_00494e38(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x494e60  FUN_00494e60  (11 байт)
void Unwind_00494e60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x494e6b  FUN_00494e6b  (11 байт)
void Unwind_00494e6b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x10));
  return;
}

// ===== 0x494e80  FUN_00494e80  (8 байт)
void Unwind_00494e80(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x494e88  FUN_00494e88  (8 байт)
void Unwind_00494e88(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494e90  FUN_00494e90  (8 байт)
void Unwind_00494e90(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x494e98  FUN_00494e98  (11 байт)
void Unwind_00494e98(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x494ea3  FUN_00494ea3  (11 байт)
void Unwind_00494ea3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x10));
  return;
}

// ===== 0x494eae  FUN_00494eae  (11 байт)
void Unwind_00494eae(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x14));
  return;
}

// ===== 0x494ed0  FUN_00494ed0  (8 байт)
void Unwind_00494ed0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494ed8  FUN_00494ed8  (8 байт)
void Unwind_00494ed8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x494ee0  FUN_00494ee0  (8 байт)
void Unwind_00494ee0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494ee8  FUN_00494ee8  (8 байт)
void Unwind_00494ee8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x494ef0  FUN_00494ef0  (8 байт)
void Unwind_00494ef0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x494ef8  FUN_00494ef8  (8 байт)
void Unwind_00494ef8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494f00  FUN_00494f00  (8 байт)
void Unwind_00494f00(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494f20  FUN_00494f20  (11 байт)
void Unwind_00494f20(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x494f40  FUN_00494f40  (8 байт)
void Unwind_00494f40(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x494f48  FUN_00494f48  (8 байт)
void Unwind_00494f48(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494f50  FUN_00494f50  (8 байт)
void Unwind_00494f50(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x494f58  FUN_00494f58  (23 байт)
void Unwind_00494f58(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x494f80  FUN_00494f80  (8 байт)
void Unwind_00494f80(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494f88  FUN_00494f88  (8 байт)
void Unwind_00494f88(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x494f90  FUN_00494f90  (8 байт)
void Unwind_00494f90(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x494f98  FUN_00494f98  (8 байт)
void Unwind_00494f98(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x494fa0  FUN_00494fa0  (8 байт)
void Unwind_00494fa0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x494fa8  FUN_00494fa8  (8 байт)
void Unwind_00494fa8(void)

{
  int unaff_EBP;
  
  FUN_004461f0((void *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494fc0  FUN_00494fc0  (8 байт)
void Unwind_00494fc0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x494fc8  FUN_00494fc8  (8 байт)
void Unwind_00494fc8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x494fd0  FUN_00494fd0  (8 байт)
void Unwind_00494fd0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x20));
  return;
}

// ===== 0x494fd8  FUN_00494fd8  (8 байт)
void Unwind_00494fd8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x494fe0  FUN_00494fe0  (8 байт)
void Unwind_00494fe0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x494fe8  FUN_00494fe8  (8 байт)
void Unwind_00494fe8(void)

{
  int unaff_EBP;
  
  FUN_004461f0((void *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x494ff0  FUN_00494ff0  (8 байт)
void Unwind_00494ff0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x495010  FUN_00495010  (8 байт)
void Unwind_00495010(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x495018  FUN_00495018  (8 байт)
void Unwind_00495018(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x495020  FUN_00495020  (8 байт)
void Unwind_00495020(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x24));
  return;
}

// ===== 0x495028  FUN_00495028  (8 байт)
void Unwind_00495028(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x495030  FUN_00495030  (8 байт)
void Unwind_00495030(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x495038  FUN_00495038  (8 байт)
void Unwind_00495038(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x495040  FUN_00495040  (8 байт)
void Unwind_00495040(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x495048  FUN_00495048  (8 байт)
void Unwind_00495048(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x495050  FUN_00495050  (8 байт)
void Unwind_00495050(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x495058  FUN_00495058  (8 байт)
void Unwind_00495058(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x20));
  return;
}

// ===== 0x495060  FUN_00495060  (8 байт)
void Unwind_00495060(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x495068  FUN_00495068  (8 байт)
void Unwind_00495068(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x495070  FUN_00495070  (8 байт)
void Unwind_00495070(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x495090  FUN_00495090  (8 байт)
void Unwind_00495090(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4950b0  FUN_004950b0  (8 байт)
void Unwind_004950b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4950b8  FUN_004950b8  (11 байт)
void Unwind_004950b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x14));
  return;
}

// ===== 0x4950d0  FUN_004950d0  (11 байт)
void Unwind_004950d0(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4950f0  FUN_004950f0  (8 байт)
void Unwind_004950f0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x4950f8  FUN_004950f8  (8 байт)
void Unwind_004950f8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x495100  FUN_00495100  (8 байт)
void Unwind_00495100(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x495108  FUN_00495108  (8 байт)
void Unwind_00495108(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495110  FUN_00495110  (8 байт)
void Unwind_00495110(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495118  FUN_00495118  (8 байт)
void Unwind_00495118(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x495120  FUN_00495120  (23 байт)
void Unwind_00495120(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x495150  FUN_00495150  (8 байт)
void Unwind_00495150(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x495158  FUN_00495158  (8 байт)
void Unwind_00495158(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x495160  FUN_00495160  (8 байт)
void Unwind_00495160(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x495168  FUN_00495168  (8 байт)
void Unwind_00495168(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x495170  FUN_00495170  (8 байт)
void Unwind_00495170(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x495178  FUN_00495178  (8 байт)
void Unwind_00495178(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x495180  FUN_00495180  (8 байт)
void Unwind_00495180(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x495188  FUN_00495188  (8 байт)
void Unwind_00495188(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495190  FUN_00495190  (8 байт)
void Unwind_00495190(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4951b0  FUN_004951b0  (8 байт)
void Unwind_004951b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4951b8  FUN_004951b8  (8 байт)
void Unwind_004951b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4951c0  FUN_004951c0  (23 байт)
void Unwind_004951c0(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x4951e1  FUN_004951e1  (8 байт)
void Unwind_004951e1(void)

{
  int unaff_EBP;
  
  FUN_00404350(unaff_EBP + -0x28);
  return;
}

// ===== 0x495200  FUN_00495200  (11 байт)
void Unwind_00495200(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x495220  FUN_00495220  (11 байт)
void Unwind_00495220(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x38));
  return;
}

// ===== 0x49522b  FUN_0049522b  (11 байт)
void Unwind_0049522b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x3c));
  return;
}

// ===== 0x495250  FUN_00495250  (8 байт)
void Unwind_00495250(void)

{
  int unaff_EBP;
  
  FUN_00419930(*(undefined4 **)(unaff_EBP + 4));
  return;
}

// ===== 0x495270  FUN_00495270  (11 байт)
void Unwind_00495270(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 4));
  return;
}

// ===== 0x49527b  FUN_0049527b  (11 байт)
void Unwind_0049527b(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x495286  FUN_00495286  (11 байт)
void Unwind_00495286(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x495291  FUN_00495291  (11 байт)
void Unwind_00495291(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x49529c  FUN_0049529c  (11 байт)
void Unwind_0049529c(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4952a7  FUN_004952a7  (11 байт)
void Unwind_004952a7(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x20));
  return;
}

// ===== 0x4952b2  FUN_004952b2  (11 байт)
void Unwind_004952b2(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x24));
  return;
}

// ===== 0x4952bd  FUN_004952bd  (11 байт)
void Unwind_004952bd(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4952c8  FUN_004952c8  (11 байт)
void Unwind_004952c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x2c));
  return;
}

// ===== 0x4952d3  FUN_004952d3  (11 байт)
void Unwind_004952d3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x30));
  return;
}

// ===== 0x4952de  FUN_004952de  (11 байт)
void Unwind_004952de(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4952e9  FUN_004952e9  (11 байт)
void Unwind_004952e9(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4952f4  FUN_004952f4  (11 байт)
void Unwind_004952f4(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x3c));
  return;
}

// ===== 0x495310  FUN_00495310  (11 байт)
void Unwind_00495310(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 4));
  return;
}

// ===== 0x495330  FUN_00495330  (11 байт)
void Unwind_00495330(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x495350  FUN_00495350  (11 байт)
void Unwind_00495350(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 4));
  return;
}

// ===== 0x49535b  FUN_0049535b  (11 байт)
void Unwind_0049535b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 8));
  return;
}

// ===== 0x495370  FUN_00495370  (8 байт)
void Unwind_00495370(void)

{
  int unaff_EBP;
  
  FUN_0044bb80(*(int **)(unaff_EBP + 4));
  return;
}

// ===== 0x495390  FUN_00495390  (8 байт)
void Unwind_00495390(void)

{
  int unaff_EBP;
  
  FUN_00401060(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495398  FUN_00495398  (11 байт)
void Unwind_00495398(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0xc));
  return;
}

// ===== 0x4953a3  FUN_004953a3  (11 байт)
void Unwind_004953a3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x10));
  return;
}

// ===== 0x4953ae  FUN_004953ae  (11 байт)
void Unwind_004953ae(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x14));
  return;
}

// ===== 0x4953b9  FUN_004953b9  (11 байт)
void Unwind_004953b9(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x18));
  return;
}

// ===== 0x4953c4  FUN_004953c4  (11 байт)
void Unwind_004953c4(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x1c));
  return;
}

// ===== 0x4953cf  FUN_004953cf  (11 байт)
void Unwind_004953cf(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x20));
  return;
}

// ===== 0x4953da  FUN_004953da  (11 байт)
void Unwind_004953da(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4953e5  FUN_004953e5  (11 байт)
void Unwind_004953e5(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4953f0  FUN_004953f0  (11 байт)
void Unwind_004953f0(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4953fb  FUN_004953fb  (11 байт)
void Unwind_004953fb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x10) + 0x30));
  return;
}

// ===== 0x495406  FUN_00495406  (11 байт)
void Unwind_00495406(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x495430  FUN_00495430  (8 байт)
void Unwind_00495430(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x495450  FUN_00495450  (11 байт)
void Unwind_00495450(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 4));
  return;
}

// ===== 0x49545b  FUN_0049545b  (11 байт)
void Unwind_0049545b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 8));
  return;
}

// ===== 0x495466  FUN_00495466  (11 байт)
void Unwind_00495466(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0xc));
  return;
}

// ===== 0x495480  FUN_00495480  (8 байт)
void Unwind_00495480(void)

{
  FUN_00412690();
  return;
}

// ===== 0x495488  FUN_00495488  (11 байт)
void Unwind_00495488(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x214));
  return;
}

// ===== 0x495493  FUN_00495493  (11 байт)
void Unwind_00495493(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x21c));
  return;
}

// ===== 0x49549e  FUN_0049549e  (26 байт)
void Unwind_0049549e(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x218) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 8));
    return;
  }
  return;
}

// ===== 0x4954d0  FUN_004954d0  (8 байт)
void Unwind_004954d0(void)

{
  FUN_00412690();
  return;
}

// ===== 0x4954d8  FUN_004954d8  (8 байт)
void Unwind_004954d8(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4954f0  FUN_004954f0  (8 байт)
void Unwind_004954f0(void)

{
  FUN_00412690();
  return;
}

// ===== 0x4954f8  FUN_004954f8  (8 байт)
void Unwind_004954f8(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x495500  FUN_00495500  (8 байт)
void Unwind_00495500(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x495508  FUN_00495508  (8 байт)
void Unwind_00495508(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x495510  FUN_00495510  (8 байт)
void Unwind_00495510(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x495530  FUN_00495530  (8 байт)
void Unwind_00495530(void)

{
  FUN_00412690();
  return;
}

// ===== 0x495538  FUN_00495538  (8 байт)
void Unwind_00495538(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x495540  FUN_00495540  (8 байт)
void Unwind_00495540(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495560  FUN_00495560  (8 байт)
void Unwind_00495560(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x495568  FUN_00495568  (8 байт)
void Unwind_00495568(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495570  FUN_00495570  (8 байт)
void Unwind_00495570(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x495578  FUN_00495578  (8 байт)
void Unwind_00495578(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 4));
  return;
}

// ===== 0x495590  FUN_00495590  (8 байт)
void Unwind_00495590(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x495598  FUN_00495598  (8 байт)
void Unwind_00495598(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4955a0  FUN_004955a0  (8 байт)
void Unwind_004955a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 4));
  return;
}

// ===== 0x4955c0  FUN_004955c0  (8 байт)
void Unwind_004955c0(void)

{
  int unaff_EBP;
  
  FUN_00401060(*(undefined4 **)(unaff_EBP + 4));
  return;
}

// ===== 0x4955c8  FUN_004955c8  (11 байт)
void Unwind_004955c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0xc));
  return;
}

// ===== 0x4955d3  FUN_004955d3  (11 байт)
void Unwind_004955d3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x10));
  return;
}

// ===== 0x4955de  FUN_004955de  (11 байт)
void Unwind_004955de(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x14));
  return;
}

// ===== 0x4955e9  FUN_004955e9  (11 байт)
void Unwind_004955e9(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x495600  FUN_00495600  (11 байт)
void Unwind_00495600(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495620  FUN_00495620  (8 байт)
void Unwind_00495620(void)

{
  FUN_00412690();
  return;
}

// ===== 0x495628  FUN_00495628  (8 байт)
void Unwind_00495628(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x495630  FUN_00495630  (8 байт)
void Unwind_00495630(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x495638  FUN_00495638  (8 байт)
void Unwind_00495638(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x495640  FUN_00495640  (8 байт)
void Unwind_00495640(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495660  FUN_00495660  (8 байт)
void Unwind_00495660(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x495668  FUN_00495668  (8 байт)
void Unwind_00495668(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x495670  FUN_00495670  (8 байт)
void Unwind_00495670(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495678  FUN_00495678  (8 байт)
void Unwind_00495678(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495680  FUN_00495680  (8 байт)
void Unwind_00495680(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4956a0  FUN_004956a0  (8 байт)
void Unwind_004956a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80(*(int **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4956a8  FUN_004956a8  (8 байт)
void Unwind_004956a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 4));
  return;
}

// ===== 0x4956c0  FUN_004956c0  (8 байт)
void Unwind_004956c0(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4956c8  FUN_004956c8  (8 байт)
void Unwind_004956c8(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4956e0  FUN_004956e0  (8 байт)
void Unwind_004956e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 8));
  return;
}

// ===== 0x4956e8  FUN_004956e8  (8 байт)
void Unwind_004956e8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495700  FUN_00495700  (17 байт)
void Unwind_00495700(void)

{
  FUN_00416610();
  return;
}

// ===== 0x495720  FUN_00495720  (17 байт)
void Unwind_00495720(void)

{
  FUN_00416610();
  return;
}

// ===== 0x495740  FUN_00495740  (17 байт)
void Unwind_00495740(void)

{
  FUN_00416610();
  return;
}

// ===== 0x495760  FUN_00495760  (11 байт)
void Unwind_00495760(void)

{
  thunk_FUN_004044a0();
  return;
}

// ===== 0x49576b  FUN_0049576b  (11 байт)
void Unwind_0049576b(void)

{
  thunk_FUN_004044a0();
  return;
}

// ===== 0x495780  FUN_00495780  (11 байт)
void Unwind_00495780(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 4));
  return;
}

// ===== 0x49578b  FUN_0049578b  (11 байт)
void Unwind_0049578b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 8));
  return;
}

// ===== 0x4957a0  FUN_004957a0  (8 байт)
void Unwind_004957a0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4957a8  FUN_004957a8  (8 байт)
void Unwind_004957a8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4957b0  FUN_004957b0  (8 байт)
void Unwind_004957b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4957b8  FUN_004957b8  (8 байт)
void Unwind_004957b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x4957c0  FUN_004957c0  (8 байт)
void Unwind_004957c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4957c8  FUN_004957c8  (8 байт)
void Unwind_004957c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x4957d0  FUN_004957d0  (8 байт)
void Unwind_004957d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x4957d8  FUN_004957d8  (8 байт)
void Unwind_004957d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4957e0  FUN_004957e0  (8 байт)
void Unwind_004957e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x4957e8  FUN_004957e8  (8 байт)
void Unwind_004957e8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x4957f0  FUN_004957f0  (8 байт)
void Unwind_004957f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x4957f8  FUN_004957f8  (8 байт)
void Unwind_004957f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x495800  FUN_00495800  (8 байт)
void Unwind_00495800(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x495808  FUN_00495808  (8 байт)
void Unwind_00495808(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495810  FUN_00495810  (8 байт)
void Unwind_00495810(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x495818  FUN_00495818  (8 байт)
void Unwind_00495818(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495820  FUN_00495820  (8 байт)
void Unwind_00495820(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x495828  FUN_00495828  (8 байт)
void Unwind_00495828(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495830  FUN_00495830  (8 байт)
void Unwind_00495830(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x495838  FUN_00495838  (8 байт)
void Unwind_00495838(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495840  FUN_00495840  (8 байт)
void Unwind_00495840(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x495860  FUN_00495860  (8 байт)
void Unwind_00495860(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x495868  FUN_00495868  (11 байт)
void Unwind_00495868(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 4));
  return;
}

// ===== 0x495873  FUN_00495873  (11 байт)
void Unwind_00495873(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 8));
  return;
}

// ===== 0x495890  FUN_00495890  (8 байт)
void Unwind_00495890(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4958b0  FUN_004958b0  (8 байт)
void Unwind_004958b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x4958b8  FUN_004958b8  (8 байт)
void Unwind_004958b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x4958c0  FUN_004958c0  (8 байт)
void Unwind_004958c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4958c8  FUN_004958c8  (8 байт)
void Unwind_004958c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4958d0  FUN_004958d0  (8 байт)
void Unwind_004958d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4958d8  FUN_004958d8  (8 байт)
void Unwind_004958d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4958e0  FUN_004958e0  (8 байт)
void Unwind_004958e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4958e8  FUN_004958e8  (23 байт)
void Unwind_004958e8(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x10) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x495910  FUN_00495910  (8 байт)
void Unwind_00495910(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x495918  FUN_00495918  (8 байт)
void Unwind_00495918(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495920  FUN_00495920  (8 байт)
void Unwind_00495920(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495940  FUN_00495940  (8 байт)
void Unwind_00495940(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x495948  FUN_00495948  (11 байт)
void Unwind_00495948(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 4));
  return;
}

// ===== 0x495960  FUN_00495960  (8 байт)
void Unwind_00495960(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x495968  FUN_00495968  (8 байт)
void Unwind_00495968(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495970  FUN_00495970  (8 байт)
void Unwind_00495970(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495990  FUN_00495990  (8 байт)
void Unwind_00495990(void)

{
  FUN_00412690();
  return;
}

// ===== 0x495998  FUN_00495998  (8 байт)
void Unwind_00495998(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4959b0  FUN_004959b0  (8 байт)
void Unwind_004959b0(void)

{
  FUN_00412690();
  return;
}

// ===== 0x4959b8  FUN_004959b8  (11 байт)
void Unwind_004959b8(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4959d0  FUN_004959d0  (8 байт)
void Unwind_004959d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4959d8  FUN_004959d8  (8 байт)
void Unwind_004959d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4959e0  FUN_004959e0  (8 байт)
void Unwind_004959e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x495a00  FUN_00495a00  (8 байт)
void Unwind_00495a00(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x495a08  FUN_00495a08  (8 байт)
void Unwind_00495a08(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x495a10  FUN_00495a10  (8 байт)
void Unwind_00495a10(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x495a18  FUN_00495a18  (8 байт)
void Unwind_00495a18(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495a20  FUN_00495a20  (8 байт)
void Unwind_00495a20(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x495a28  FUN_00495a28  (8 байт)
void Unwind_00495a28(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495a30  FUN_00495a30  (8 байт)
void Unwind_00495a30(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495a38  FUN_00495a38  (8 байт)
void Unwind_00495a38(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495a40  FUN_00495a40  (8 байт)
void Unwind_00495a40(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x495a48  FUN_00495a48  (8 байт)
void Unwind_00495a48(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495a50  FUN_00495a50  (8 байт)
void Unwind_00495a50(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x495a58  FUN_00495a58  (8 байт)
void Unwind_00495a58(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x495a60  FUN_00495a60  (8 байт)
void Unwind_00495a60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495a68  FUN_00495a68  (8 байт)
void Unwind_00495a68(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495a70  FUN_00495a70  (8 байт)
void Unwind_00495a70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495a78  FUN_00495a78  (8 байт)
void Unwind_00495a78(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x495a80  FUN_00495a80  (8 байт)
void Unwind_00495a80(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x495a88  FUN_00495a88  (8 байт)
void Unwind_00495a88(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x495a90  FUN_00495a90  (8 байт)
void Unwind_00495a90(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x495a98  FUN_00495a98  (8 байт)
void Unwind_00495a98(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x495aa0  FUN_00495aa0  (8 байт)
void Unwind_00495aa0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x495aa8  FUN_00495aa8  (8 байт)
void Unwind_00495aa8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495ab0  FUN_00495ab0  (8 байт)
void Unwind_00495ab0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495ab8  FUN_00495ab8  (8 байт)
void Unwind_00495ab8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495ac0  FUN_00495ac0  (8 байт)
void Unwind_00495ac0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495ac8  FUN_00495ac8  (8 байт)
void Unwind_00495ac8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495ae0  FUN_00495ae0  (11 байт)
void Unwind_00495ae0(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495b00  FUN_00495b00  (11 байт)
void Unwind_00495b00(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x214));
  return;
}

// ===== 0x495b20  FUN_00495b20  (8 байт)
void Unwind_00495b20(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x495b28  FUN_00495b28  (8 байт)
void Unwind_00495b28(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x495b30  FUN_00495b30  (8 байт)
void Unwind_00495b30(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x495b38  FUN_00495b38  (8 байт)
void Unwind_00495b38(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495b40  FUN_00495b40  (8 байт)
void Unwind_00495b40(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495b48  FUN_00495b48  (8 байт)
void Unwind_00495b48(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495b50  FUN_00495b50  (8 байт)
void Unwind_00495b50(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495b58  FUN_00495b58  (8 байт)
void Unwind_00495b58(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495b60  FUN_00495b60  (8 байт)
void Unwind_00495b60(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495b68  FUN_00495b68  (8 байт)
void Unwind_00495b68(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495b70  FUN_00495b70  (8 байт)
void Unwind_00495b70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495b78  FUN_00495b78  (8 байт)
void Unwind_00495b78(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495b80  FUN_00495b80  (8 байт)
void Unwind_00495b80(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495b88  FUN_00495b88  (8 байт)
void Unwind_00495b88(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495b90  FUN_00495b90  (8 байт)
void Unwind_00495b90(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495b98  FUN_00495b98  (8 байт)
void Unwind_00495b98(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495ba0  FUN_00495ba0  (8 байт)
void Unwind_00495ba0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495ba8  FUN_00495ba8  (8 байт)
void Unwind_00495ba8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495bb0  FUN_00495bb0  (8 байт)
void Unwind_00495bb0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495bb8  FUN_00495bb8  (8 байт)
void Unwind_00495bb8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495bc0  FUN_00495bc0  (8 байт)
void Unwind_00495bc0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495be0  FUN_00495be0  (8 байт)
void Unwind_00495be0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x495be8  FUN_00495be8  (8 байт)
void Unwind_00495be8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x495bf0  FUN_00495bf0  (8 байт)
void Unwind_00495bf0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 4));
  return;
}

// ===== 0x495bf8  FUN_00495bf8  (8 байт)
void Unwind_00495bf8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x495c00  FUN_00495c00  (8 байт)
void Unwind_00495c00(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x495c08  FUN_00495c08  (8 байт)
void Unwind_00495c08(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 8));
  return;
}

// ===== 0x495c20  FUN_00495c20  (17 байт)
void Unwind_00495c20(void)

{
  FUN_00416610();
  return;
}

// ===== 0x495c50  FUN_00495c50  (8 байт)
void Unwind_00495c50(void)

{
  int unaff_EBP;
  
  exception::~exception(*(exception **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495c70  FUN_00495c70  (23 байт)
void Unwind_00495c70(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 1) != 0) {
    FUN_0044bb80((int *)(unaff_EBP + 0xc));
    return;
  }
  return;
}

// ===== 0x495c87  FUN_00495c87  (23 байт)
void Unwind_00495c87(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 2) != 0) {
    FUN_0044bb80((int *)(unaff_EBP + 0x10));
    return;
  }
  return;
}

// ===== 0x495c9e  FUN_00495c9e  (8 байт)
void Unwind_00495c9e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x495cb0  FUN_00495cb0  (23 байт)
void Unwind_00495cb0(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 1) != 0) {
    FUN_0044bb80((int *)(unaff_EBP + 0xc));
    return;
  }
  return;
}

// ===== 0x495cc7  FUN_00495cc7  (23 байт)
void Unwind_00495cc7(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 2) != 0) {
    FUN_0044bb80((int *)(unaff_EBP + 0x10));
    return;
  }
  return;
}

// ===== 0x495cde  FUN_00495cde  (8 байт)
void Unwind_00495cde(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x495cf0  FUN_00495cf0  (23 байт)
void Unwind_00495cf0(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 1) != 0) {
    FUN_0044bb80((int *)(unaff_EBP + 8));
    return;
  }
  return;
}

// ===== 0x495d07  FUN_00495d07  (23 байт)
void Unwind_00495d07(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 2) != 0) {
    FUN_0044bb80((int *)(unaff_EBP + 0x14));
    return;
  }
  return;
}

// ===== 0x495d1e  FUN_00495d1e  (8 байт)
void Unwind_00495d1e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x495d30  FUN_00495d30  (23 байт)
void Unwind_00495d30(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 1) != 0) {
    FUN_0044bb80((int *)(unaff_EBP + 8));
    return;
  }
  return;
}

// ===== 0x495d47  FUN_00495d47  (23 байт)
void Unwind_00495d47(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 2) != 0) {
    FUN_0044bb80((int *)(unaff_EBP + 0x14));
    return;
  }
  return;
}

// ===== 0x495d5e  FUN_00495d5e  (8 байт)
void Unwind_00495d5e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x495d70  FUN_00495d70  (8 байт)
void Unwind_00495d70(void)

{
  FUN_00412690();
  return;
}

// ===== 0x495d78  FUN_00495d78  (8 байт)
void Unwind_00495d78(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x495d80  FUN_00495d80  (8 байт)
void Unwind_00495d80(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x495d88  FUN_00495d88  (8 байт)
void Unwind_00495d88(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x495d90  FUN_00495d90  (8 байт)
void Unwind_00495d90(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495d98  FUN_00495d98  (8 байт)
void Unwind_00495d98(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x495db0  FUN_00495db0  (8 байт)
void Unwind_00495db0(void)

{
  FUN_00412690();
  return;
}

// ===== 0x495db8  FUN_00495db8  (8 байт)
void Unwind_00495db8(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x495dc0  FUN_00495dc0  (8 байт)
void Unwind_00495dc0(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x495dc8  FUN_00495dc8  (8 байт)
void Unwind_00495dc8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495dd0  FUN_00495dd0  (8 байт)
void Unwind_00495dd0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495df0  FUN_00495df0  (8 байт)
void Unwind_00495df0(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x495df8  FUN_00495df8  (8 байт)
void Unwind_00495df8(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x495e00  FUN_00495e00  (8 байт)
void Unwind_00495e00(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x495e08  FUN_00495e08  (8 байт)
void Unwind_00495e08(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495e10  FUN_00495e10  (8 байт)
void Unwind_00495e10(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495e18  FUN_00495e18  (8 байт)
void Unwind_00495e18(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x495e30  FUN_00495e30  (8 байт)
void Unwind_00495e30(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x495e38  FUN_00495e38  (8 байт)
void Unwind_00495e38(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x495e40  FUN_00495e40  (8 байт)
void Unwind_00495e40(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495e48  FUN_00495e48  (8 байт)
void Unwind_00495e48(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x495e50  FUN_00495e50  (8 байт)
void Unwind_00495e50(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x495e58  FUN_00495e58  (8 байт)
void Unwind_00495e58(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x495e60  FUN_00495e60  (8 байт)
void Unwind_00495e60(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x495e68  FUN_00495e68  (8 байт)
void Unwind_00495e68(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x495e80  FUN_00495e80  (17 байт)
void Unwind_00495e80(void)

{
  FUN_00416610();
  return;
}

// ===== 0x495ea0  FUN_00495ea0  (8 байт)
void Unwind_00495ea0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x495ea8  FUN_00495ea8  (8 байт)
void Unwind_00495ea8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x495eb0  FUN_00495eb0  (8 байт)
void Unwind_00495eb0(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x495eb8  FUN_00495eb8  (8 байт)
void Unwind_00495eb8(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x495ec0  FUN_00495ec0  (8 байт)
void Unwind_00495ec0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x495ec8  FUN_00495ec8  (8 байт)
void Unwind_00495ec8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x495ee0  FUN_00495ee0  (8 байт)
void Unwind_00495ee0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x495ee8  FUN_00495ee8  (8 байт)
void Unwind_00495ee8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80(*(int **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x495ef0  FUN_00495ef0  (23 байт)
void Unwind_00495ef0(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 1) != 0) {
    FUN_0044bb80((int *)(unaff_EBP + -0x14));
    return;
  }
  return;
}

// ===== 0x495f07  FUN_00495f07  (23 байт)
void Unwind_00495f07(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 2) != 0) {
    FUN_0044bb80((int *)(unaff_EBP + -0x18));
    return;
  }
  return;
}

// ===== 0x495f30  FUN_00495f30  (11 байт)
void Unwind_00495f30(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xc18));
  return;
}

// ===== 0x495f3b  FUN_00495f3b  (11 байт)
void Unwind_00495f3b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xc1c));
  return;
}

// ===== 0x495f46  FUN_00495f46  (11 байт)
void Unwind_00495f46(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xc1c));
  return;
}

// ===== 0x495f51  FUN_00495f51  (11 байт)
void Unwind_00495f51(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xc1c));
  return;
}

// ===== 0x495f5c  FUN_00495f5c  (11 байт)
void Unwind_00495f5c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0xc1c));
  return;
}

// ===== 0x495f80  FUN_00495f80  (17 байт)
void Unwind_00495f80(void)

{
  FUN_00416610();
  return;
}

// ===== 0x495fa0  FUN_00495fa0  (8 байт)
void Unwind_00495fa0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x495fa8  FUN_00495fa8  (8 байт)
void Unwind_00495fa8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x495fb0  FUN_00495fb0  (8 байт)
void Unwind_00495fb0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x495fb8  FUN_00495fb8  (8 байт)
void Unwind_00495fb8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x495fc0  FUN_00495fc0  (8 байт)
void Unwind_00495fc0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x495fc8  FUN_00495fc8  (8 байт)
void Unwind_00495fc8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x495fd0  FUN_00495fd0  (8 байт)
void Unwind_00495fd0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x495fd8  FUN_00495fd8  (8 байт)
void Unwind_00495fd8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x495fe0  FUN_00495fe0  (8 байт)
void Unwind_00495fe0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x495fe8  FUN_00495fe8  (8 байт)
void Unwind_00495fe8(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x495ff0  FUN_00495ff0  (8 байт)
void Unwind_00495ff0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x495ff8  FUN_00495ff8  (8 байт)
void Unwind_00495ff8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x496000  FUN_00496000  (8 байт)
void Unwind_00496000(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x496008  FUN_00496008  (8 байт)
void Unwind_00496008(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x496010  FUN_00496010  (8 байт)
void Unwind_00496010(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x496018  FUN_00496018  (8 байт)
void Unwind_00496018(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x496020  FUN_00496020  (8 байт)
void Unwind_00496020(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x496028  FUN_00496028  (8 байт)
void Unwind_00496028(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x496030  FUN_00496030  (8 байт)
void Unwind_00496030(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x496038  FUN_00496038  (8 байт)
void Unwind_00496038(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x496040  FUN_00496040  (8 байт)
void Unwind_00496040(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x496048  FUN_00496048  (8 байт)
void Unwind_00496048(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x496060  FUN_00496060  (8 байт)
void Unwind_00496060(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x496080  FUN_00496080  (8 байт)
void Unwind_00496080(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x496088  FUN_00496088  (23 байт)
void Unwind_00496088(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x4960b0  FUN_004960b0  (8 байт)
void Unwind_004960b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4960b8  FUN_004960b8  (8 байт)
void Unwind_004960b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4960c0  FUN_004960c0  (23 байт)
void Unwind_004960c0(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x1c) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 8));
    return;
  }
  return;
}

// ===== 0x4960f0  FUN_004960f0  (8 байт)
void Unwind_004960f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4960f8  FUN_004960f8  (23 байт)
void Unwind_004960f8(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x10) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x496120  FUN_00496120  (8 байт)
void Unwind_00496120(void)

{
  FUN_00412690();
  return;
}

// ===== 0x496128  FUN_00496128  (8 байт)
void Unwind_00496128(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x496130  FUN_00496130  (8 байт)
void Unwind_00496130(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x496138  FUN_00496138  (8 байт)
void Unwind_00496138(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x496140  FUN_00496140  (8 байт)
void Unwind_00496140(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496148  FUN_00496148  (8 байт)
void Unwind_00496148(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x496150  FUN_00496150  (8 байт)
void Unwind_00496150(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496158  FUN_00496158  (8 байт)
void Unwind_00496158(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x496160  FUN_00496160  (8 байт)
void Unwind_00496160(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x496168  FUN_00496168  (8 байт)
void Unwind_00496168(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x496170  FUN_00496170  (8 байт)
void Unwind_00496170(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x496178  FUN_00496178  (8 байт)
void Unwind_00496178(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x496180  FUN_00496180  (8 байт)
void Unwind_00496180(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x496188  FUN_00496188  (8 байт)
void Unwind_00496188(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x496190  FUN_00496190  (8 байт)
void Unwind_00496190(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x496198  FUN_00496198  (8 байт)
void Unwind_00496198(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4961b0  FUN_004961b0  (8 байт)
void Unwind_004961b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x4961b8  FUN_004961b8  (8 байт)
void Unwind_004961b8(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4961c0  FUN_004961c0  (8 байт)
void Unwind_004961c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x4961c8  FUN_004961c8  (8 байт)
void Unwind_004961c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4961d0  FUN_004961d0  (8 байт)
void Unwind_004961d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4961d8  FUN_004961d8  (8 байт)
void Unwind_004961d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x4961e0  FUN_004961e0  (8 байт)
void Unwind_004961e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4961e8  FUN_004961e8  (8 байт)
void Unwind_004961e8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x4961f0  FUN_004961f0  (8 байт)
void Unwind_004961f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x4961f8  FUN_004961f8  (8 байт)
void Unwind_004961f8(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x28));
  return;
}

// ===== 0x496200  FUN_00496200  (8 байт)
void Unwind_00496200(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x496208  FUN_00496208  (8 байт)
void Unwind_00496208(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x496210  FUN_00496210  (8 байт)
void Unwind_00496210(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x28));
  return;
}

// ===== 0x496218  FUN_00496218  (8 байт)
void Unwind_00496218(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496220  FUN_00496220  (8 байт)
void Unwind_00496220(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496228  FUN_00496228  (8 байт)
void Unwind_00496228(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496230  FUN_00496230  (8 байт)
void Unwind_00496230(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x30));
  return;
}

// ===== 0x496238  FUN_00496238  (8 байт)
void Unwind_00496238(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x496250  FUN_00496250  (8 байт)
void Unwind_00496250(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x496258  FUN_00496258  (11 байт)
void Unwind_00496258(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x41c));
  return;
}

// ===== 0x496263  FUN_00496263  (11 байт)
void Unwind_00496263(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x418));
  return;
}

// ===== 0x49626e  FUN_0049626e  (11 байт)
void Unwind_0049626e(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496279  FUN_00496279  (11 байт)
void Unwind_00496279(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496284  FUN_00496284  (11 байт)
void Unwind_00496284(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x49628f  FUN_0049628f  (11 байт)
void Unwind_0049628f(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x49629a  FUN_0049629a  (11 байт)
void Unwind_0049629a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x41c));
  return;
}

// ===== 0x4962a5  FUN_004962a5  (11 байт)
void Unwind_004962a5(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x41c));
  return;
}

// ===== 0x4962b0  FUN_004962b0  (11 байт)
void Unwind_004962b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x418));
  return;
}

// ===== 0x4962bb  FUN_004962bb  (11 байт)
void Unwind_004962bb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x424));
  return;
}

// ===== 0x4962c6  FUN_004962c6  (11 байт)
void Unwind_004962c6(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x424));
  return;
}

// ===== 0x4962d1  FUN_004962d1  (11 байт)
void Unwind_004962d1(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x418));
  return;
}

// ===== 0x4962dc  FUN_004962dc  (11 байт)
void Unwind_004962dc(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x41c));
  return;
}

// ===== 0x4962e7  FUN_004962e7  (11 байт)
void Unwind_004962e7(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x418));
  return;
}

// ===== 0x4962f2  FUN_004962f2  (11 байт)
void Unwind_004962f2(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x41c));
  return;
}

// ===== 0x4962fd  FUN_004962fd  (11 байт)
void Unwind_004962fd(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x424));
  return;
}

// ===== 0x496320  FUN_00496320  (8 байт)
void Unwind_00496320(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 4));
  return;
}

// ===== 0x496328  FUN_00496328  (8 байт)
void Unwind_00496328(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x496330  FUN_00496330  (8 байт)
void Unwind_00496330(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x496338  FUN_00496338  (8 байт)
void Unwind_00496338(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 8));
  return;
}

// ===== 0x496340  FUN_00496340  (8 байт)
void Unwind_00496340(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x496348  FUN_00496348  (8 байт)
void Unwind_00496348(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x496350  FUN_00496350  (8 байт)
void Unwind_00496350(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 8));
  return;
}

// ===== 0x496358  FUN_00496358  (8 байт)
void Unwind_00496358(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x496360  FUN_00496360  (8 байт)
void Unwind_00496360(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x496368  FUN_00496368  (8 байт)
void Unwind_00496368(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x496370  FUN_00496370  (8 байт)
void Unwind_00496370(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x496378  FUN_00496378  (8 байт)
void Unwind_00496378(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x496380  FUN_00496380  (8 байт)
void Unwind_00496380(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x496388  FUN_00496388  (8 байт)
void Unwind_00496388(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x496390  FUN_00496390  (8 байт)
void Unwind_00496390(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x496398  FUN_00496398  (8 байт)
void Unwind_00496398(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 8));
  return;
}

// ===== 0x4963a0  FUN_004963a0  (8 байт)
void Unwind_004963a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x4963a8  FUN_004963a8  (8 байт)
void Unwind_004963a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4963b0  FUN_004963b0  (8 байт)
void Unwind_004963b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x4963b8  FUN_004963b8  (8 байт)
void Unwind_004963b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4963c0  FUN_004963c0  (8 байт)
void Unwind_004963c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 8));
  return;
}

// ===== 0x4963c8  FUN_004963c8  (8 байт)
void Unwind_004963c8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4963e0  FUN_004963e0  (11 байт)
void Unwind_004963e0(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4963eb  FUN_004963eb  (11 байт)
void Unwind_004963eb(void)

{
  FUN_00412690();
  return;
}

// ===== 0x4963f6  FUN_004963f6  (11 байт)
void Unwind_004963f6(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496401  FUN_00496401  (11 байт)
void Unwind_00496401(void)

{
  FUN_00412690();
  return;
}

// ===== 0x49640c  FUN_0049640c  (11 байт)
void Unwind_0049640c(void)

{
  FUN_00412690();
  return;
}

// ===== 0x496417  FUN_00496417  (11 байт)
void Unwind_00496417(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x440));
  return;
}

// ===== 0x496422  FUN_00496422  (11 байт)
void Unwind_00496422(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x49642d  FUN_0049642d  (11 байт)
void Unwind_0049642d(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x438));
  return;
}

// ===== 0x496438  FUN_00496438  (11 байт)
void Unwind_00496438(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x444));
  return;
}

// ===== 0x496443  FUN_00496443  (11 байт)
void Unwind_00496443(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x444));
  return;
}

// ===== 0x49644e  FUN_0049644e  (11 байт)
void Unwind_0049644e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x444));
  return;
}

// ===== 0x496459  FUN_00496459  (11 байт)
void Unwind_00496459(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x448));
  return;
}

// ===== 0x496464  FUN_00496464  (11 байт)
void Unwind_00496464(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44c));
  return;
}

// ===== 0x49646f  FUN_0049646f  (11 байт)
void Unwind_0049646f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x434));
  return;
}

// ===== 0x49647a  FUN_0049647a  (11 байт)
void Unwind_0049647a(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x42c));
  return;
}

// ===== 0x496485  FUN_00496485  (11 байт)
void Unwind_00496485(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x424));
  return;
}

// ===== 0x496490  FUN_00496490  (11 байт)
void Unwind_00496490(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x448));
  return;
}

// ===== 0x49649b  FUN_0049649b  (11 байт)
void Unwind_0049649b(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x428));
  return;
}

// ===== 0x4964a6  FUN_004964a6  (11 байт)
void Unwind_004964a6(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x430));
  return;
}

// ===== 0x4964b1  FUN_004964b1  (11 байт)
void Unwind_004964b1(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x440));
  return;
}

// ===== 0x4964bc  FUN_004964bc  (11 байт)
void Unwind_004964bc(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44c));
  return;
}

// ===== 0x4964c7  FUN_004964c7  (11 байт)
void Unwind_004964c7(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x434));
  return;
}

// ===== 0x4964d2  FUN_004964d2  (11 байт)
void Unwind_004964d2(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x430));
  return;
}

// ===== 0x4964dd  FUN_004964dd  (11 байт)
void Unwind_004964dd(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x428));
  return;
}

// ===== 0x4964e8  FUN_004964e8  (11 байт)
void Unwind_004964e8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x440));
  return;
}

// ===== 0x4964f3  FUN_004964f3  (11 байт)
void Unwind_004964f3(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x424));
  return;
}

// ===== 0x4964fe  FUN_004964fe  (11 байт)
void Unwind_004964fe(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x42c));
  return;
}

// ===== 0x496509  FUN_00496509  (11 байт)
void Unwind_00496509(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44c));
  return;
}

// ===== 0x496514  FUN_00496514  (11 байт)
void Unwind_00496514(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x448));
  return;
}

// ===== 0x49651f  FUN_0049651f  (11 байт)
void Unwind_0049651f(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496540  FUN_00496540  (8 байт)
void Unwind_00496540(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x496548  FUN_00496548  (8 байт)
void Unwind_00496548(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x496560  FUN_00496560  (8 байт)
void Unwind_00496560(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496568  FUN_00496568  (8 байт)
void Unwind_00496568(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 4));
  return;
}

// ===== 0x496570  FUN_00496570  (8 байт)
void Unwind_00496570(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x496578  FUN_00496578  (8 байт)
void Unwind_00496578(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x496580  FUN_00496580  (8 байт)
void Unwind_00496580(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x496588  FUN_00496588  (8 байт)
void Unwind_00496588(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496590  FUN_00496590  (8 байт)
void Unwind_00496590(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x496598  FUN_00496598  (8 байт)
void Unwind_00496598(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x4965a0  FUN_004965a0  (8 байт)
void Unwind_004965a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x4965a8  FUN_004965a8  (8 байт)
void Unwind_004965a8(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4965b0  FUN_004965b0  (8 байт)
void Unwind_004965b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x4965b8  FUN_004965b8  (8 байт)
void Unwind_004965b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x4965c0  FUN_004965c0  (8 байт)
void Unwind_004965c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x4965c8  FUN_004965c8  (8 байт)
void Unwind_004965c8(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4965d0  FUN_004965d0  (8 байт)
void Unwind_004965d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x4965d8  FUN_004965d8  (8 байт)
void Unwind_004965d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x4965e0  FUN_004965e0  (8 байт)
void Unwind_004965e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x4965e8  FUN_004965e8  (8 байт)
void Unwind_004965e8(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4965f0  FUN_004965f0  (8 байт)
void Unwind_004965f0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x4965f8  FUN_004965f8  (8 байт)
void Unwind_004965f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x496600  FUN_00496600  (8 байт)
void Unwind_00496600(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x496608  FUN_00496608  (8 байт)
void Unwind_00496608(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496610  FUN_00496610  (8 байт)
void Unwind_00496610(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x496618  FUN_00496618  (8 байт)
void Unwind_00496618(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x496620  FUN_00496620  (8 байт)
void Unwind_00496620(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x496628  FUN_00496628  (8 байт)
void Unwind_00496628(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496630  FUN_00496630  (8 байт)
void Unwind_00496630(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x496638  FUN_00496638  (8 байт)
void Unwind_00496638(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x496640  FUN_00496640  (8 байт)
void Unwind_00496640(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x496648  FUN_00496648  (8 байт)
void Unwind_00496648(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496650  FUN_00496650  (8 байт)
void Unwind_00496650(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x496658  FUN_00496658  (8 байт)
void Unwind_00496658(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x496660  FUN_00496660  (8 байт)
void Unwind_00496660(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x496668  FUN_00496668  (8 байт)
void Unwind_00496668(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496670  FUN_00496670  (8 байт)
void Unwind_00496670(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x496678  FUN_00496678  (8 байт)
void Unwind_00496678(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x496680  FUN_00496680  (8 байт)
void Unwind_00496680(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x496688  FUN_00496688  (8 байт)
void Unwind_00496688(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496690  FUN_00496690  (8 байт)
void Unwind_00496690(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x496698  FUN_00496698  (8 байт)
void Unwind_00496698(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x4966a0  FUN_004966a0  (8 байт)
void Unwind_004966a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x4966a8  FUN_004966a8  (8 байт)
void Unwind_004966a8(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4966b0  FUN_004966b0  (8 байт)
void Unwind_004966b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x4966b8  FUN_004966b8  (8 байт)
void Unwind_004966b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x4966c0  FUN_004966c0  (8 байт)
void Unwind_004966c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x4966c8  FUN_004966c8  (8 байт)
void Unwind_004966c8(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4966d0  FUN_004966d0  (8 байт)
void Unwind_004966d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x30));
  return;
}

// ===== 0x4966d8  FUN_004966d8  (8 байт)
void Unwind_004966d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x4966e0  FUN_004966e0  (8 байт)
void Unwind_004966e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x4966e8  FUN_004966e8  (8 байт)
void Unwind_004966e8(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4966f0  FUN_004966f0  (8 байт)
void Unwind_004966f0(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4966f8  FUN_004966f8  (8 байт)
void Unwind_004966f8(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496700  FUN_00496700  (8 байт)
void Unwind_00496700(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496708  FUN_00496708  (8 байт)
void Unwind_00496708(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496710  FUN_00496710  (8 байт)
void Unwind_00496710(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496718  FUN_00496718  (8 байт)
void Unwind_00496718(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496720  FUN_00496720  (8 байт)
void Unwind_00496720(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496728  FUN_00496728  (8 байт)
void Unwind_00496728(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496730  FUN_00496730  (8 байт)
void Unwind_00496730(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496738  FUN_00496738  (8 байт)
void Unwind_00496738(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496740  FUN_00496740  (8 байт)
void Unwind_00496740(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496748  FUN_00496748  (8 байт)
void Unwind_00496748(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496760  FUN_00496760  (8 байт)
void Unwind_00496760(void)

{
  FUN_00412690();
  return;
}

// ===== 0x496768  FUN_00496768  (11 байт)
void Unwind_00496768(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496773  FUN_00496773  (11 байт)
void Unwind_00496773(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x49677e  FUN_0049677e  (8 байт)
void Unwind_0049677e(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496786  FUN_00496786  (8 байт)
void Unwind_00496786(void)

{
  FUN_00412690();
  return;
}

// ===== 0x49678e  FUN_0049678e  (8 байт)
void Unwind_0049678e(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496796  FUN_00496796  (8 байт)
void Unwind_00496796(void)

{
  FUN_00412690();
  return;
}

// ===== 0x49679e  FUN_0049679e  (8 байт)
void Unwind_0049679e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x4967a6  FUN_004967a6  (8 байт)
void Unwind_004967a6(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x4967ae  FUN_004967ae  (8 байт)
void Unwind_004967ae(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x4967b6  FUN_004967b6  (8 байт)
void Unwind_004967b6(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4967d0  FUN_004967d0  (8 байт)
void Unwind_004967d0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x4967d8  FUN_004967d8  (8 байт)
void Unwind_004967d8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4967e0  FUN_004967e0  (23 байт)
void Unwind_004967e0(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 8));
    return;
  }
  return;
}

// ===== 0x496810  FUN_00496810  (8 байт)
void Unwind_00496810(void)

{
  FUN_00412690();
  return;
}

// ===== 0x496818  FUN_00496818  (8 байт)
void Unwind_00496818(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496820  FUN_00496820  (8 байт)
void Unwind_00496820(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496840  FUN_00496840  (8 байт)
void Unwind_00496840(void)

{
  FUN_00412690();
  return;
}

// ===== 0x496860  FUN_00496860  (8 байт)
void Unwind_00496860(void)

{
  FUN_00412690();
  return;
}

// ===== 0x496868  FUN_00496868  (8 байт)
void Unwind_00496868(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496870  FUN_00496870  (8 байт)
void Unwind_00496870(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496878  FUN_00496878  (8 байт)
void Unwind_00496878(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x496890  FUN_00496890  (8 байт)
void Unwind_00496890(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x496898  FUN_00496898  (8 байт)
void Unwind_00496898(void)

{
  FUN_00412690();
  return;
}

// ===== 0x4968a0  FUN_004968a0  (8 байт)
void Unwind_004968a0(void)

{
  int unaff_EBP;
  
  FUN_00401060(*(undefined4 **)(unaff_EBP + 8));
  return;
}

// ===== 0x4968a8  FUN_004968a8  (11 байт)
void Unwind_004968a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 8) + 0xc));
  return;
}

// ===== 0x4968b3  FUN_004968b3  (11 байт)
void Unwind_004968b3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 8) + 0x10));
  return;
}

// ===== 0x4968be  FUN_004968be  (11 байт)
void Unwind_004968be(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 8) + 0x14));
  return;
}

// ===== 0x4968c9  FUN_004968c9  (11 байт)
void Unwind_004968c9(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4968d4  FUN_004968d4  (11 байт)
void Unwind_004968d4(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4968df  FUN_004968df  (8 байт)
void Unwind_004968df(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x4968e7  FUN_004968e7  (8 байт)
void Unwind_004968e7(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4968ef  FUN_004968ef  (8 байт)
void Unwind_004968ef(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x4968f7  FUN_004968f7  (8 байт)
void Unwind_004968f7(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x4968ff  FUN_004968ff  (8 байт)
void Unwind_004968ff(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496907  FUN_00496907  (8 байт)
void Unwind_00496907(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x49690f  FUN_0049690f  (8 байт)
void Unwind_0049690f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x496917  FUN_00496917  (8 байт)
void Unwind_00496917(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x49691f  FUN_0049691f  (8 байт)
void Unwind_0049691f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x496927  FUN_00496927  (8 байт)
void Unwind_00496927(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x49692f  FUN_0049692f  (8 байт)
void Unwind_0049692f(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496960  FUN_00496960  (8 байт)
void Unwind_00496960(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496980  FUN_00496980  (8 байт)
void Unwind_00496980(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x496988  FUN_00496988  (8 байт)
void Unwind_00496988(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4969a0  FUN_004969a0  (8 байт)
void Unwind_004969a0(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4969c0  FUN_004969c0  (8 байт)
void Unwind_004969c0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x4969e0  FUN_004969e0  (8 байт)
void Unwind_004969e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0x14));
  return;
}

// ===== 0x496a00  FUN_00496a00  (8 байт)
void Unwind_00496a00(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x496a08  FUN_00496a08  (8 байт)
void Unwind_00496a08(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x496a10  FUN_00496a10  (8 байт)
void Unwind_00496a10(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496a18  FUN_00496a18  (8 байт)
void Unwind_00496a18(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496a20  FUN_00496a20  (8 байт)
void Unwind_00496a20(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x496a28  FUN_00496a28  (8 байт)
void Unwind_00496a28(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x496a30  FUN_00496a30  (8 байт)
void Unwind_00496a30(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 8));
  return;
}

// ===== 0x496a38  FUN_00496a38  (8 байт)
void Unwind_00496a38(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496a40  FUN_00496a40  (8 байт)
void Unwind_00496a40(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496a48  FUN_00496a48  (8 байт)
void Unwind_00496a48(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x496a60  FUN_00496a60  (8 байт)
void Unwind_00496a60(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x496a68  FUN_00496a68  (8 байт)
void Unwind_00496a68(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x496a70  FUN_00496a70  (8 байт)
void Unwind_00496a70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x496a90  FUN_00496a90  (8 байт)
void Unwind_00496a90(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x496a98  FUN_00496a98  (8 байт)
void Unwind_00496a98(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x496aa0  FUN_00496aa0  (8 байт)
void Unwind_00496aa0(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496aa8  FUN_00496aa8  (11 байт)
void Unwind_00496aa8(void)

{
  int unaff_EBP;
  
  _free(*(void **)(unaff_EBP + -0x40));
  return;
}

// ===== 0x496ab3  FUN_00496ab3  (11 байт)
void Unwind_00496ab3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x40) + 4));
  return;
}

// ===== 0x496abe  FUN_00496abe  (11 байт)
void Unwind_00496abe(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + -0x40) + 8));
  return;
}

// ===== 0x496ac9  FUN_00496ac9  (8 байт)
void Unwind_00496ac9(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496ae0  FUN_00496ae0  (8 байт)
void Unwind_00496ae0(void)

{
  FUN_00412690();
  return;
}

// ===== 0x496ae8  FUN_00496ae8  (8 байт)
void Unwind_00496ae8(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x496af0  FUN_00496af0  (8 байт)
void Unwind_00496af0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x496b10  FUN_00496b10  (8 байт)
void Unwind_00496b10(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x496b18  FUN_00496b18  (11 байт)
void Unwind_00496b18(void)

{
  thunk_FUN_004044a0();
  return;
}

// ===== 0x496b23  FUN_00496b23  (11 байт)
void Unwind_00496b23(void)

{
  thunk_FUN_004044a0();
  return;
}

// ===== 0x496b2e  FUN_00496b2e  (11 байт)
void Unwind_00496b2e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x24));
  return;
}

// ===== 0x496b50  FUN_00496b50  (8 байт)
void Unwind_00496b50(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x496b58  FUN_00496b58  (8 байт)
void Unwind_00496b58(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496b60  FUN_00496b60  (8 байт)
void Unwind_00496b60(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496b68  FUN_00496b68  (8 байт)
void Unwind_00496b68(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x44));
  return;
}

// ===== 0x496b70  FUN_00496b70  (8 байт)
void Unwind_00496b70(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x30));
  return;
}

// ===== 0x496b78  FUN_00496b78  (8 байт)
void Unwind_00496b78(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x48));
  return;
}

// ===== 0x496b80  FUN_00496b80  (8 байт)
void Unwind_00496b80(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x2c));
  return;
}

// ===== 0x496b88  FUN_00496b88  (8 байт)
void Unwind_00496b88(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496b90  FUN_00496b90  (8 байт)
void Unwind_00496b90(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x496b98  FUN_00496b98  (8 байт)
void Unwind_00496b98(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x496ba0  FUN_00496ba0  (8 байт)
void Unwind_00496ba0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x496ba8  FUN_00496ba8  (8 байт)
void Unwind_00496ba8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x3c));
  return;
}

// ===== 0x496bb0  FUN_00496bb0  (10 байт)
void Unwind_00496bb0(void)

{
  int unaff_EBP;
  
  FUN_004081b0((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x496bba  FUN_00496bba  (8 байт)
void Unwind_00496bba(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496bc2  FUN_00496bc2  (8 байт)
void Unwind_00496bc2(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496bca  FUN_00496bca  (8 байт)
void Unwind_00496bca(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x30));
  return;
}

// ===== 0x496bd2  FUN_00496bd2  (8 байт)
void Unwind_00496bd2(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x40));
  return;
}

// ===== 0x496bf0  FUN_00496bf0  (8 байт)
void Unwind_00496bf0(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + 8));
  return;
}

// ===== 0x496bf8  FUN_00496bf8  (10 байт)
void Unwind_00496bf8(void)

{
  int unaff_EBP;
  
  FUN_004081b0((int *)(unaff_EBP + -0x80));
  return;
}

// ===== 0x496c02  FUN_00496c02  (8 байт)
void Unwind_00496c02(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x496c0a  FUN_00496c0a  (8 байт)
void Unwind_00496c0a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x28));
  return;
}

// ===== 0x496c12  FUN_00496c12  (8 байт)
void Unwind_00496c12(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x496c1a  FUN_00496c1a  (8 байт)
void Unwind_00496c1a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x496c22  FUN_00496c22  (8 байт)
void Unwind_00496c22(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496c2a  FUN_00496c2a  (23 байт)
void Unwind_00496c2a(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x30) & 1) != 0) {
    FUN_0044bb80((int *)(unaff_EBP + -0x2c));
    return;
  }
  return;
}

// ===== 0x496c41  FUN_00496c41  (8 байт)
void Unwind_00496c41(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x38));
  return;
}

// ===== 0x496c49  FUN_00496c49  (10 байт)
void Unwind_00496c49(void)

{
  int unaff_EBP;
  
  FUN_004081b0((int *)(unaff_EBP + -100));
  return;
}

// ===== 0x496c53  FUN_00496c53  (8 байт)
void Unwind_00496c53(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x34));
  return;
}

// ===== 0x496c70  FUN_00496c70  (8 байт)
void Unwind_00496c70(void)

{
  FUN_00412690();
  return;
}

// ===== 0x496c78  FUN_00496c78  (8 байт)
void Unwind_00496c78(void)

{
  int unaff_EBP;
  
  FUN_00401060(*(undefined4 **)(unaff_EBP + 4));
  return;
}

// ===== 0x496c80  FUN_00496c80  (11 байт)
void Unwind_00496c80(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0xc));
  return;
}

// ===== 0x496c8b  FUN_00496c8b  (11 байт)
void Unwind_00496c8b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x10));
  return;
}

// ===== 0x496c96  FUN_00496c96  (11 байт)
void Unwind_00496c96(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x14));
  return;
}

// ===== 0x496ca1  FUN_00496ca1  (11 байт)
void Unwind_00496ca1(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x18));
  return;
}

// ===== 0x496cac  FUN_00496cac  (11 байт)
void Unwind_00496cac(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x1c));
  return;
}

// ===== 0x496cb7  FUN_00496cb7  (11 байт)
void Unwind_00496cb7(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x20));
  return;
}

// ===== 0x496cc2  FUN_00496cc2  (11 байт)
void Unwind_00496cc2(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496ccd  FUN_00496ccd  (11 байт)
void Unwind_00496ccd(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496cd8  FUN_00496cd8  (11 байт)
void Unwind_00496cd8(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496ce3  FUN_00496ce3  (11 байт)
void Unwind_00496ce3(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x30));
  return;
}

// ===== 0x496cee  FUN_00496cee  (11 байт)
void Unwind_00496cee(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496cf9  FUN_00496cf9  (11 байт)
void Unwind_00496cf9(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x4c));
  return;
}

// ===== 0x496d04  FUN_00496d04  (8 байт)
void Unwind_00496d04(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x496d0c  FUN_00496d0c  (8 байт)
void Unwind_00496d0c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x496d14  FUN_00496d14  (8 байт)
void Unwind_00496d14(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x496d1c  FUN_00496d1c  (8 байт)
void Unwind_00496d1c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x496d24  FUN_00496d24  (8 байт)
void Unwind_00496d24(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x496d2c  FUN_00496d2c  (8 байт)
void Unwind_00496d2c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x496d34  FUN_00496d34  (8 байт)
void Unwind_00496d34(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496d3c  FUN_00496d3c  (8 байт)
void Unwind_00496d3c(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496d44  FUN_00496d44  (8 байт)
void Unwind_00496d44(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x496d60  FUN_00496d60  (8 байт)
void Unwind_00496d60(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x496d68  FUN_00496d68  (8 байт)
void Unwind_00496d68(void)

{
  FUN_00412690();
  return;
}

// ===== 0x496d70  FUN_00496d70  (8 байт)
void Unwind_00496d70(void)

{
  int unaff_EBP;
  
  FUN_00401060(*(undefined4 **)(unaff_EBP + 4));
  return;
}

// ===== 0x496d78  FUN_00496d78  (11 байт)
void Unwind_00496d78(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0xc));
  return;
}

// ===== 0x496d83  FUN_00496d83  (11 байт)
void Unwind_00496d83(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x10));
  return;
}

// ===== 0x496d8e  FUN_00496d8e  (11 байт)
void Unwind_00496d8e(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x14));
  return;
}

// ===== 0x496d99  FUN_00496d99  (11 байт)
void Unwind_00496d99(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x18));
  return;
}

// ===== 0x496da4  FUN_00496da4  (11 байт)
void Unwind_00496da4(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x1c));
  return;
}

// ===== 0x496daf  FUN_00496daf  (11 байт)
void Unwind_00496daf(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x20));
  return;
}

// ===== 0x496dba  FUN_00496dba  (11 байт)
void Unwind_00496dba(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496dc5  FUN_00496dc5  (11 байт)
void Unwind_00496dc5(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496dd0  FUN_00496dd0  (11 байт)
void Unwind_00496dd0(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496ddb  FUN_00496ddb  (11 байт)
void Unwind_00496ddb(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x30));
  return;
}

// ===== 0x496de6  FUN_00496de6  (11 байт)
void Unwind_00496de6(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496df1  FUN_00496df1  (11 байт)
void Unwind_00496df1(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x4c));
  return;
}

// ===== 0x496dfc  FUN_00496dfc  (8 байт)
void Unwind_00496dfc(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x496e04  FUN_00496e04  (8 байт)
void Unwind_00496e04(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x496e0c  FUN_00496e0c  (8 байт)
void Unwind_00496e0c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x496e14  FUN_00496e14  (8 байт)
void Unwind_00496e14(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x496e1c  FUN_00496e1c  (8 байт)
void Unwind_00496e1c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x496e24  FUN_00496e24  (8 байт)
void Unwind_00496e24(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x496e2c  FUN_00496e2c  (8 байт)
void Unwind_00496e2c(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496e34  FUN_00496e34  (8 байт)
void Unwind_00496e34(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496e50  FUN_00496e50  (8 байт)
void Unwind_00496e50(void)

{
  int unaff_EBP;
  
  FUN_00404350(unaff_EBP + -0x50);
  return;
}

// ===== 0x496e70  FUN_00496e70  (8 байт)
void Unwind_00496e70(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 4));
  return;
}

// ===== 0x496e90  FUN_00496e90  (8 байт)
void Unwind_00496e90(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x496e98  FUN_00496e98  (8 байт)
void Unwind_00496e98(void)

{
  FUN_00412690();
  return;
}

// ===== 0x496ea0  FUN_00496ea0  (8 байт)
void Unwind_00496ea0(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496ea8  FUN_00496ea8  (8 байт)
void Unwind_00496ea8(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496eb0  FUN_00496eb0  (23 байт)
void Unwind_00496eb0(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_00408c30();
    return;
  }
  return;
}

// ===== 0x496ee0  FUN_00496ee0  (8 байт)
void Unwind_00496ee0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x496ee8  FUN_00496ee8  (8 байт)
void Unwind_00496ee8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 8));
  return;
}

// ===== 0x496f00  FUN_00496f00  (8 байт)
void Unwind_00496f00(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0xc));
  return;
}

// ===== 0x496f08  FUN_00496f08  (8 байт)
void Unwind_00496f08(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 8));
  return;
}

// ===== 0x496f10  FUN_00496f10  (8 байт)
void Unwind_00496f10(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + 8));
  return;
}

// ===== 0x496f30  FUN_00496f30  (8 байт)
void Unwind_00496f30(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x496f38  FUN_00496f38  (8 байт)
void Unwind_00496f38(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x496f40  FUN_00496f40  (8 байт)
void Unwind_00496f40(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x496f48  FUN_00496f48  (8 байт)
void Unwind_00496f48(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x496f50  FUN_00496f50  (8 байт)
void Unwind_00496f50(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x14));
  return;
}

// ===== 0x496f58  FUN_00496f58  (8 байт)
void Unwind_00496f58(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x496f60  FUN_00496f60  (8 байт)
void Unwind_00496f60(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x10));
  return;
}

// ===== 0x496f68  FUN_00496f68  (8 байт)
void Unwind_00496f68(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x496f80  FUN_00496f80  (11 байт)
void Unwind_00496f80(void)

{
  thunk_FUN_004044a0();
  return;
}

// ===== 0x496f8b  FUN_00496f8b  (11 байт)
void Unwind_00496f8b(void)

{
  FUN_00410480();
  return;
}

// ===== 0x496fa0  FUN_00496fa0  (8 байт)
void Unwind_00496fa0(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496fa8  FUN_00496fa8  (8 байт)
void Unwind_00496fa8(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496fb0  FUN_00496fb0  (8 байт)
void Unwind_00496fb0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x496fb8  FUN_00496fb8  (8 байт)
void Unwind_00496fb8(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496fd0  FUN_00496fd0  (8 байт)
void Unwind_00496fd0(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496fd8  FUN_00496fd8  (8 байт)
void Unwind_00496fd8(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x496fe0  FUN_00496fe0  (8 байт)
void Unwind_00496fe0(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x497000  FUN_00497000  (8 байт)
void Unwind_00497000(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x497020  FUN_00497020  (8 байт)
void Unwind_00497020(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x497028  FUN_00497028  (8 байт)
void Unwind_00497028(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x497030  FUN_00497030  (8 байт)
void Unwind_00497030(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x10));
  return;
}

// ===== 0x497038  FUN_00497038  (23 байт)
void Unwind_00497038(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x497060  FUN_00497060  (8 байт)
void Unwind_00497060(void)

{
  FUN_00412690();
  return;
}

// ===== 0x497068  FUN_00497068  (8 байт)
void Unwind_00497068(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x497070  FUN_00497070  (8 байт)
void Unwind_00497070(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x497078  FUN_00497078  (23 байт)
void Unwind_00497078(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x20) & 1) != 0) {
    FUN_00408c30();
    return;
  }
  return;
}

// ===== 0x4970a0  FUN_004970a0  (8 байт)
void Unwind_004970a0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x4970a8  FUN_004970a8  (8 байт)
void Unwind_004970a8(void)

{
  FUN_00412690();
  return;
}

// ===== 0x4970b0  FUN_004970b0  (8 байт)
void Unwind_004970b0(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4970b8  FUN_004970b8  (8 байт)
void Unwind_004970b8(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4970c0  FUN_004970c0  (23 байт)
void Unwind_004970c0(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x20) & 1) != 0) {
    FUN_00408c30();
    return;
  }
  return;
}

// ===== 0x4970f0  FUN_004970f0  (8 байт)
void Unwind_004970f0(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4970f8  FUN_004970f8  (23 байт)
void Unwind_004970f8(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_00408c30();
    return;
  }
  return;
}

// ===== 0x497120  FUN_00497120  (8 байт)
void Unwind_00497120(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x497128  FUN_00497128  (8 байт)
void Unwind_00497128(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x497130  FUN_00497130  (8 байт)
void Unwind_00497130(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x497138  FUN_00497138  (8 байт)
void Unwind_00497138(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x497140  FUN_00497140  (8 байт)
void Unwind_00497140(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x497148  FUN_00497148  (8 байт)
void Unwind_00497148(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x497150  FUN_00497150  (8 байт)
void Unwind_00497150(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x497158  FUN_00497158  (8 байт)
void Unwind_00497158(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x497160  FUN_00497160  (8 байт)
void Unwind_00497160(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x497168  FUN_00497168  (8 байт)
void Unwind_00497168(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x497170  FUN_00497170  (8 байт)
void Unwind_00497170(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x497190  FUN_00497190  (8 байт)
void Unwind_00497190(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x497198  FUN_00497198  (8 байт)
void Unwind_00497198(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4971b0  FUN_004971b0  (8 байт)
void Unwind_004971b0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 4));
  return;
}

// ===== 0x4971b8  FUN_004971b8  (8 байт)
void Unwind_004971b8(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4971c0  FUN_004971c0  (8 байт)
void Unwind_004971c0(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4971e0  FUN_004971e0  (8 байт)
void Unwind_004971e0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x4971e8  FUN_004971e8  (8 байт)
void Unwind_004971e8(void)

{
  FUN_00412690();
  return;
}

// ===== 0x4971f0  FUN_004971f0  (8 байт)
void Unwind_004971f0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4971f8  FUN_004971f8  (11 байт)
void Unwind_004971f8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 4));
  return;
}

// ===== 0x497203  FUN_00497203  (11 байт)
void Unwind_00497203(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x49720e  FUN_0049720e  (11 байт)
void Unwind_0049720e(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x497219  FUN_00497219  (11 байт)
void Unwind_00497219(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x497224  FUN_00497224  (11 байт)
void Unwind_00497224(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x49722f  FUN_0049722f  (11 байт)
void Unwind_0049722f(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x20));
  return;
}

// ===== 0x49723a  FUN_0049723a  (11 байт)
void Unwind_0049723a(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x24));
  return;
}

// ===== 0x497245  FUN_00497245  (11 байт)
void Unwind_00497245(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x497250  FUN_00497250  (11 байт)
void Unwind_00497250(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x2c));
  return;
}

// ===== 0x49725b  FUN_0049725b  (11 байт)
void Unwind_0049725b(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x30));
  return;
}

// ===== 0x497266  FUN_00497266  (11 байт)
void Unwind_00497266(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x497271  FUN_00497271  (11 байт)
void Unwind_00497271(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x49727c  FUN_0049727c  (11 байт)
void Unwind_0049727c(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(*(int *)(unaff_EBP + 4) + 0x3c));
  return;
}

// ===== 0x497287  FUN_00497287  (11 байт)
void Unwind_00497287(void)

{
  int unaff_EBP;
  
  FUN_004196e0((undefined4 *)(*(int *)(unaff_EBP + 4) + 0x40));
  return;
}

// ===== 0x497292  FUN_00497292  (8 байт)
void Unwind_00497292(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x49729a  FUN_0049729a  (8 байт)
void Unwind_0049729a(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4972a2  FUN_004972a2  (8 байт)
void Unwind_004972a2(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4972aa  FUN_004972aa  (8 байт)
void Unwind_004972aa(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4972b2  FUN_004972b2  (8 байт)
void Unwind_004972b2(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x14));
  return;
}

// ===== 0x4972ba  FUN_004972ba  (8 байт)
void Unwind_004972ba(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4972d0  FUN_004972d0  (8 байт)
void Unwind_004972d0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 0x10));
  return;
}

// ===== 0x4972d8  FUN_004972d8  (8 байт)
void Unwind_004972d8(void)

{
  FUN_00412690();
  return;
}

// ===== 0x4972e0  FUN_004972e0  (8 байт)
void Unwind_004972e0(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x4972e8  FUN_004972e8  (8 байт)
void Unwind_004972e8(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4972f0  FUN_004972f0  (8 байт)
void Unwind_004972f0(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4972f8  FUN_004972f8  (23 байт)
void Unwind_004972f8(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x14) & 1) != 0) {
    FUN_00408c30();
    return;
  }
  return;
}

// ===== 0x497320  FUN_00497320  (8 байт)
void Unwind_00497320(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x497328  FUN_00497328  (8 байт)
void Unwind_00497328(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x497330  FUN_00497330  (23 байт)
void Unwind_00497330(void)

{
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + -0x18) & 1) != 0) {
    FUN_0044bb80(*(int **)(unaff_EBP + 4));
    return;
  }
  return;
}

// ===== 0x497360  FUN_00497360  (8 байт)
void Unwind_00497360(void)

{
  int unaff_EBP;
  
  FUN_004446b0((undefined4 *)(unaff_EBP + 8));
  return;
}

// ===== 0x497368  FUN_00497368  (8 байт)
void Unwind_00497368(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x497370  FUN_00497370  (8 байт)
void Unwind_00497370(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x497378  FUN_00497378  (8 байт)
void Unwind_00497378(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x497380  FUN_00497380  (8 байт)
void Unwind_00497380(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x497388  FUN_00497388  (8 байт)
void Unwind_00497388(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x497390  FUN_00497390  (8 байт)
void Unwind_00497390(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x20));
  return;
}

// ===== 0x497398  FUN_00497398  (8 байт)
void Unwind_00497398(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4973a0  FUN_004973a0  (8 байт)
void Unwind_004973a0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x4c));
  return;
}

// ===== 0x4973a8  FUN_004973a8  (8 байт)
void Unwind_004973a8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x1c));
  return;
}

// ===== 0x4973b0  FUN_004973b0  (8 байт)
void Unwind_004973b0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x18));
  return;
}

// ===== 0x4973b8  FUN_004973b8  (8 байт)
void Unwind_004973b8(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x24));
  return;
}

// ===== 0x4973c0  FUN_004973c0  (8 байт)
void Unwind_004973c0(void)

{
  FUN_00408c30();
  return;
}

// ===== 0x4973e0  FUN_004973e0  (11 байт)
void Unwind_004973e0(void)

{
  int unaff_EBP;
  
  FUN_0044bb80((int *)(unaff_EBP + -0x214));
  return;
}

// ===== 0x4973eb  FUN_004973eb  (11 байт)
void Unwind_004973eb(void)

{
  int unaff_EBP;
  
  FUN_004446b0(*(undefined4 **)(unaff_EBP + -0x218));
  return;
}

// ===== 0x4973f6  FUN_004973f6  (11 байт)
void Unwind_004973f6(void)

{
  FUN_00408c30();
  return;
}

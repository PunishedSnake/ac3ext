/* reviewed listing. visible returns 0 / invokes VSync, printf */

undefined4 resident_check_gpu_timeout_800aa6fc(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = VSync(-1);
  iVar1 = DAT_800bbaa4;
  if ((iVar2 <= DAT_800bbaa0) && (DAT_800bbaa4 = DAT_800bbaa4 + 1, iVar1 < 0xf0001)) {
    return 0;
  }
                    /* WARNING: Subroutine does not return */
  printf(&DAT_80015244,DAT_800bba8c - DAT_800bba90 & 0x3f,*DAT_800bba6c,*DAT_800bba78,*DAT_800bba70)
  ;
}


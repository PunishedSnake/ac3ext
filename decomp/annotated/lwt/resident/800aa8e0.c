/* reviewed listing. loop / visible returns 0xffffffff, 0 / invokes DMACallback, VSync */

undefined4 resident_LoadImage2_800aa8e0(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  uint uVar2;
  
  resident_gpu_check_rect_800a81fc(&DAT_80015278,param_1);
  iVar1 = VSync(-1);
  DAT_800bbaa0 = iVar1 + 0xf0;
  DAT_800bbaa4 = 0;
  uVar2 = *DAT_800bba78;
  while (((uVar2 & 0x1000000) != 0 || ((*DAT_800bba6c & 0x4000000) == 0))) {
    iVar1 = resident_check_gpu_timeout_800aa6fc();
    if (iVar1 != 0) {
      return 0xffffffff;
    }
    uVar2 = *DAT_800bba78;
  }
  DMACallback(2,&LAB_800aacf8);
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x20))(param_1,param_2);
  return 0;
}


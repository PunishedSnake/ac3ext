/* reviewed listing. Purpose unresolved */

undefined4 resident_MoveImage_800a8500(undefined4 *param_1,uint param_2,int param_3)

{
  undefined4 uVar1;
  
  resident_gpu_check_rect_800a81fc(&DAT_800151a8,param_1);
  uVar1 = 0xffffffff;
  if (*(short *)(param_1 + 1) != 0) {
    if (*(short *)((int)param_1 + 6) == 0) {
      uVar1 = 0xffffffff;
    }
    else {
      DAT_800bba08 = param_3 << 0x10 | param_2 & 0xffff;
      DAT_800bba04 = *param_1;
      DAT_800bba0c = param_1[1];
      uVar1 = (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 8))
                        (*(undefined4 *)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x18)
                         ,&DAT_800bb9fc,0x14,0);
    }
  }
  return uVar1;
}


/* reviewed listing. Purpose unresolved */

void resident_ClearImage_800a8318(undefined4 param_1,uint param_2,uint param_3,uint param_4)

{
  resident_gpu_check_rect_800a81fc(&DAT_80015178,param_1);
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 8))
            (*(undefined4 *)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0xc),param_1,8,
             (param_4 & 0xff) << 0x10 | (param_3 & 0xff) << 8 | param_2 & 0xff);
  return;
}


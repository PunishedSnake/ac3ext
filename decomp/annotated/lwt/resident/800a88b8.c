/* reviewed listing. invokes memcpy */

void resident_DrawOTagEnv_800a88b8(uint param_1,uchar *param_2)

{
  undefined *puVar1;
  
  if (1 < DAT_800bb966) {
    (*(code *)PTR_printf_800bb960)(&DAT_80015210,param_1,param_2);
    return;
  }
  resident_entry_800a91d8(param_2 + 0x1c,param_2);
  puVar1 = PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c;
  *(uint *)(param_2 + 0x1c) = *(uint *)(param_2 + 0x1c) & 0xff000000 | param_1 & 0xffffff;
  (**(code **)(puVar1 + 8))(*(undefined4 *)(puVar1 + 0x18),param_2 + 0x1c,0x40,0);
  memcpy(&DAT_800bb974,param_2,0x5c);
  return;
}


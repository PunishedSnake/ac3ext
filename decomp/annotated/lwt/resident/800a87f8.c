/* reviewed listing. visible returns param_1 / invokes memcpy */

uchar * resident_PutDrawEnv_800a87f8(uchar *param_1)

{
  undefined *puVar1;
  uchar *puVar2;
  
  if (1 < DAT_800bb966) {
    puVar2 = (uchar *)(*(code *)PTR_printf_800bb960)(&DAT_800151f8,param_1);
    return puVar2;
  }
  resident_entry_800a91d8(param_1 + 0x1c,param_1);
  puVar1 = PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c;
  *(uint *)(param_1 + 0x1c) = *(uint *)(param_1 + 0x1c) | 0xffffff;
  (**(code **)(puVar1 + 8))(*(undefined4 *)(puVar1 + 0x18),param_1 + 0x1c,0x40,0);
  memcpy(&DAT_800bb974,param_1,0x5c);
  return param_1;
}


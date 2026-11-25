/* reviewed listing. loop */

void resident_ClearOTag_800a85c0(uint *param_1,int param_2)

{
  uint in_v0;
  
  if (1 < in_v0) {
    (*(code *)PTR_printf_800bb960)(&DAT_800151b4,param_1,param_2);
    return;
  }
  for (param_2 = param_2 + -1; param_2 != 0; param_2 = param_2 + -1) {
    *(undefined *)((int)param_1 + 3) = 0;
    *param_1 = *param_1 & 0xff000000 | (uint)(param_1 + 1) & 0xffffff;
    param_1 = param_1 + 1;
  }
  DAT_800bba24 = 0x40bba10;
  *param_1 = 0xbba24;
  return;
}


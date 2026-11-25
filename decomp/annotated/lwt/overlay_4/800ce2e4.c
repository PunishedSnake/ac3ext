/* reviewed listing. Build a purge message from an indexed name and category suffix, emit it and report whether the next name pointer is null. */

bool overlay_4_terminal_emit_purge_message_800ce2e4(uint param_1)

{
  byte *pbVar1;
  byte bVar2;
  byte local_110;
  byte local_10f [255];
  
  local_110 = DAT_800cd690;
  local_10f[0] = DAT_800cd691;
  func_0x800add18(local_10f + 1,0,0xfe);
  func_0x800add88(&local_110,(&PTR_s_Abyssal_Dision_800d0fc4)[param_1]);
  if (param_1 < 10) {
    func_0x800add88(&local_110,s___special_data_800cd694);
  }
  if (param_1 - 10 < 0x49) {
    func_0x800add88(&local_110,s___special_data_800cd694);
  }
  if (param_1 - 0x53 < 0x15) {
    func_0x800add88(&local_110,s___parameter_800cd6a4);
  }
  if (0x67 < (int)param_1) {
    func_0x800add88(&local_110,s___subsystem_800cd6b0);
  }
  func_0x800add88(&local_110,s__purged_800cd6bc);
  pbVar1 = local_10f;
  bVar2 = local_110;
  while (bVar2 != 0) {
    if (bVar2 < 0x20) {
      overlay_4_terminal_control_800ce0c0(bVar2);
    }
    else {
      *(byte *)(DAT_800d1544 +
                (uint)*(byte *)(DAT_800d1544 + 0x451) * 0x2c + (uint)*(byte *)(DAT_800d1544 + 0x450)
               + 4) = bVar2;
      bVar2 = *(char *)(DAT_800d1544 + 0x450) + 1;
      *(byte *)(DAT_800d1544 + 0x450) = bVar2;
      if (0x2b < bVar2) {
        overlay_4_terminal_newline_800cdf88();
      }
    }
    bVar2 = *pbVar1;
    pbVar1 = pbVar1 + 1;
  }
  return (&PTR_s_Abyssal_Dision_800d0fc4)[param_1 + 1] == (undefined *)0x0;
}


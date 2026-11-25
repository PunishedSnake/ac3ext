/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800d4394 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_metadata_labels_draw_800d4394(void)

{
  if (*(short *)(DAT_80112ddc + 0xc) == 0) {
    overlay_2_o2_metadata_labels_full_800d3388();
  }
  if (*(short *)(DAT_80112ddc + 0xc) == 1) {
    overlay_2_o2_metadata_labels_first_800d38ec();
  }
  if (*(short *)(DAT_80112ddc + 0xc) == 2) {
    overlay_2_o2_metadata_labels_second_800d3be0();
  }
  if (*(short *)(DAT_80112ddc + 0xc) == 3) {
    overlay_2_o2_metadata_labels_third_800d3fa0();
  }
  return;
}



/* 800d4430 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_metadata_icons_full_800d4430(void)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  byte *pbVar6;
  ushort auStack_30 [4];
  uint uStack_28;
  uint uStack_24;
  uint uStack_20;
  uint uStack_1c;
  
  iVar2 = DAT_80112ddc;
  pbVar6 = (byte *)(DAT_80112ddc + 0x84);
  bVar1 = *(byte *)(DAT_80112ddc + 0x84);
  if (bVar1 == 6) {
LAB_800d4490:
    uStack_28 = (uint)*(byte *)(DAT_80112ddc + 0x9c);
  }
  else if (bVar1 < 7) {
    if (bVar1 == 0) goto LAB_800d4490;
    uStack_28 = 0;
  }
  else {
    if (bVar1 == 8) goto LAB_800d4490;
    uStack_28 = 0;
  }
  bVar1 = *(byte *)(DAT_80112ddc + 0x85);
  if (bVar1 == 6) {
LAB_800d44d0:
    uStack_24 = (uint)*(byte *)(DAT_80112ddc + 0x9d);
  }
  else if (bVar1 < 7) {
    if (bVar1 == 0) goto LAB_800d44d0;
    uStack_24 = 0;
  }
  else {
    if (bVar1 == 8) goto LAB_800d44d0;
    uStack_24 = 0;
  }
  bVar1 = *(byte *)(DAT_80112ddc + 0x86);
  if (bVar1 == 6) {
LAB_800d4510:
    uStack_20 = (uint)*(byte *)(DAT_80112ddc + 0x9e);
  }
  else if (bVar1 < 7) {
    if (bVar1 == 0) goto LAB_800d4510;
    uStack_20 = 0;
  }
  else {
    if (bVar1 == 8) goto LAB_800d4510;
    uStack_20 = 0;
  }
  bVar1 = *(byte *)(DAT_80112ddc + 0x87);
  if (bVar1 != 6) {
    if (bVar1 < 7) {
      if (bVar1 != 0) {
        uStack_1c = 0;
        goto LAB_800d4560;
      }
    }
    else if (bVar1 != 8) {
      uStack_1c = 0;
      goto LAB_800d4560;
    }
  }
  uStack_1c = (uint)*(byte *)(DAT_80112ddc + 0x9f);
LAB_800d4560:
  iVar3 = 1 << (*(byte *)(DAT_80112ddc + 0x1e) & 0x1f);
  overlay_2_o2_entry_position_read_800deda0(2,9,auStack_30);
  iVar5 = (iVar3 >> 1 & 1U) + 1;
  uVar4 = overlay_2_o2_metadata_quad_800d1588((int)((auStack_30[0] + 0x2d) * 0x10000) >> 0x10,0x9b,
                       (*pbVar6 + uStack_28) * 8 + -0x7fef5780,iVar5,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  uVar4 = overlay_2_o2_metadata_quad_800d1588((int)((auStack_30[0] + 0x2d) * 0x10000) >> 0x10,0x130,
                       ((*pbVar6 + 1) - uStack_28) * 8 + -0x7fef5780,iVar5,uVar4);
  iVar5 = (iVar3 >> 2 & 1U) + 1;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  uVar4 = overlay_2_o2_metadata_quad_800d1588((int)((auStack_30[0] - 1) * 0x10000) >> 0x10,0xe7,
                       (*(byte *)(iVar2 + 0x85) + uStack_24) * 8 + -0x7fef5780,iVar5,uVar4);
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  uVar4 = overlay_2_o2_metadata_quad_800d1588((int)((auStack_30[0] + 0x52) * 0x10000) >> 0x10,0xe7,
                       ((*(byte *)(iVar2 + 0x85) + 1) - uStack_24) * 8 + -0x7fef5780,iVar5,uVar4);
  iVar5 = (iVar3 >> 3 & 1U) + 1;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  uVar4 = overlay_2_o2_metadata_quad_800d1588((int)((auStack_30[0] + 0xeb) * 0x10000) >> 0x10,0x9b,
                       (*(byte *)(iVar2 + 0x86) + uStack_20) * 8 + -0x7fef5780,iVar5,uVar4);
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  uVar4 = overlay_2_o2_metadata_quad_800d1588((int)((auStack_30[0] + 0xeb) * 0x10000) >> 0x10,0x130,
                       ((*(byte *)(iVar2 + 0x86) + 1) - uStack_20) * 8 + -0x7fef5780,iVar5,uVar4);
  iVar3 = (iVar3 >> 4 & 1U) + 1;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  uVar4 = overlay_2_o2_metadata_quad_800d1588((int)((auStack_30[0] + 0xbc) * 0x10000) >> 0x10,0xe7,
                       (*(byte *)(iVar2 + 0x87) + uStack_1c) * 8 + -0x7fef5780,iVar3,uVar4);
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  uVar4 = overlay_2_o2_metadata_quad_800d1588((int)((auStack_30[0] + 0x10f) * 0x10000) >> 0x10,0xe7,
                       ((*(byte *)(iVar2 + 0x87) + 1) - uStack_1c) * 8 + -0x7fef5780,iVar3,uVar4);
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  return;
}



/* 800d4438 */
/* unresolved. Purpose unresolved */


void overlay_2_entry_800d4438(void)

{
  byte bVar1;
  int in_v0;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  ushort local_30 [4];
  uint local_28;
  uint local_24;
  uint local_20;
  uint local_1c;
  
  bVar1 = *(byte *)(in_v0 + 0x84);
  if (bVar1 == 6) {
LAB_800d4490:
    local_28 = (uint)*(byte *)(in_v0 + 0x9c);
  }
  else if (bVar1 < 7) {
    if (bVar1 == 0) goto LAB_800d4490;
    local_28 = 0;
  }
  else {
    if (bVar1 == 8) goto LAB_800d4490;
    local_28 = 0;
  }
  bVar1 = *(byte *)(in_v0 + 0x85);
  if (bVar1 == 6) {
LAB_800d44d0:
    local_24 = (uint)*(byte *)(in_v0 + 0x9d);
  }
  else if (bVar1 < 7) {
    if (bVar1 == 0) goto LAB_800d44d0;
    local_24 = 0;
  }
  else {
    if (bVar1 == 8) goto LAB_800d44d0;
    local_24 = 0;
  }
  bVar1 = *(byte *)(in_v0 + 0x86);
  if (bVar1 == 6) {
LAB_800d4510:
    local_20 = (uint)*(byte *)(in_v0 + 0x9e);
  }
  else if (bVar1 < 7) {
    if (bVar1 == 0) goto LAB_800d4510;
    local_20 = 0;
  }
  else {
    if (bVar1 == 8) goto LAB_800d4510;
    local_20 = 0;
  }
  bVar1 = *(byte *)(in_v0 + 0x87);
  if (bVar1 != 6) {
    if (bVar1 < 7) {
      if (bVar1 != 0) {
        local_1c = 0;
        goto LAB_800d4560;
      }
    }
    else if (bVar1 != 8) {
      local_1c = 0;
      goto LAB_800d4560;
    }
  }
  local_1c = (uint)*(byte *)(in_v0 + 0x9f);
LAB_800d4560:
  iVar2 = 1 << (*(byte *)(DAT_80112ddc + 0x1e) & 0x1f);
  overlay_2_o2_entry_position_read_800deda0(2,9,local_30);
  iVar4 = (iVar2 >> 1 & 1U) + 1;
  uVar3 = overlay_2_o2_metadata_quad_800d1588((int)((local_30[0] + 0x2d) * 0x10000) >> 0x10,0x9b,
                       (*(byte *)(in_v0 + 0x84) + local_28) * 8 + -0x7fef5780,iVar4,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar3;
  uVar3 = overlay_2_o2_metadata_quad_800d1588((int)((local_30[0] + 0x2d) * 0x10000) >> 0x10,0x130,
                       ((*(byte *)(in_v0 + 0x84) + 1) - local_28) * 8 + -0x7fef5780,iVar4,uVar3);
  iVar4 = (iVar2 >> 2 & 1U) + 1;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar3;
  uVar3 = overlay_2_o2_metadata_quad_800d1588((int)((local_30[0] - 1) * 0x10000) >> 0x10,0xe7,
                       (*(byte *)(in_v0 + 0x85) + local_24) * 8 + -0x7fef5780,iVar4,uVar3);
  *(undefined4 *)(DAT_80112ddc + 8) = uVar3;
  uVar3 = overlay_2_o2_metadata_quad_800d1588((int)((local_30[0] + 0x52) * 0x10000) >> 0x10,0xe7,
                       ((*(byte *)(in_v0 + 0x85) + 1) - local_24) * 8 + -0x7fef5780,iVar4,uVar3);
  iVar4 = (iVar2 >> 3 & 1U) + 1;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar3;
  uVar3 = overlay_2_o2_metadata_quad_800d1588((int)((local_30[0] + 0xeb) * 0x10000) >> 0x10,0x9b,
                       (*(byte *)(in_v0 + 0x86) + local_20) * 8 + -0x7fef5780,iVar4,uVar3);
  *(undefined4 *)(DAT_80112ddc + 8) = uVar3;
  uVar3 = overlay_2_o2_metadata_quad_800d1588((int)((local_30[0] + 0xeb) * 0x10000) >> 0x10,0x130,
                       ((*(byte *)(in_v0 + 0x86) + 1) - local_20) * 8 + -0x7fef5780,iVar4,uVar3);
  iVar2 = (iVar2 >> 4 & 1U) + 1;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar3;
  uVar3 = overlay_2_o2_metadata_quad_800d1588((int)((local_30[0] + 0xbc) * 0x10000) >> 0x10,0xe7,
                       (*(byte *)(in_v0 + 0x87) + local_1c) * 8 + -0x7fef5780,iVar2,uVar3);
  *(undefined4 *)(DAT_80112ddc + 8) = uVar3;
  uVar3 = overlay_2_o2_metadata_quad_800d1588((int)((local_30[0] + 0x10f) * 0x10000) >> 0x10,0xe7,
                       ((*(byte *)(in_v0 + 0x87) + 1) - local_1c) * 8 + -0x7fef5780,iVar2,uVar3);
  *(undefined4 *)(DAT_80112ddc + 8) = uVar3;
  return;
}



/* 800d47dc */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_metadata_icon_pair_800d47dc(void)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  
  iVar2 = DAT_80112ddc;
  bVar1 = *(byte *)(DAT_80112ddc + 0x8b);
  if (bVar1 != 6) {
    if (bVar1 < 7) {
      uVar5 = 0;
      if (bVar1 != 0) goto LAB_800d484c;
    }
    else {
      uVar5 = 0;
      if (bVar1 != 8) goto LAB_800d484c;
    }
  }
  uVar5 = (uint)*(byte *)(DAT_80112ddc + 0xa0);
LAB_800d484c:
  iVar4 = ((1 << (*(byte *)(DAT_80112ddc + 0x1e) & 0x1f)) >> 4 & 1U) + 1;
  uVar3 = overlay_2_o2_metadata_quad_800d1588(0x28,0x14f,(*(byte *)(DAT_80112ddc + 0x8b) + uVar5) * 8 + -0x7fef5780,iVar4,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar3;
  uVar3 = overlay_2_o2_metadata_quad_800d1588(0x7a,0x14f,((*(byte *)(iVar2 + 0x8b) + 1) - uVar5) * 8 + -0x7fef5780,iVar4,
                       uVar3);
  *(undefined4 *)(DAT_80112ddc + 8) = uVar3;
  return;
}



/* 800d47e4 */
/* unresolved. Purpose unresolved */


void overlay_2_entry_800d47e4(void)

{
  byte bVar1;
  int in_v0;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  
  bVar1 = *(byte *)(in_v0 + 0x8b);
  if (bVar1 != 6) {
    if (bVar1 < 7) {
      uVar4 = 0;
      if (bVar1 != 0) goto LAB_800d484c;
    }
    else {
      uVar4 = 0;
      if (bVar1 != 8) goto LAB_800d484c;
    }
  }
  uVar4 = (uint)*(byte *)(in_v0 + 0xa0);
LAB_800d484c:
  iVar3 = ((1 << (*(byte *)(DAT_80112ddc + 0x1e) & 0x1f)) >> 4 & 1U) + 1;
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0x28,0x14f,(*(byte *)(in_v0 + 0x8b) + uVar4) * 8 + -0x7fef5780,iVar3,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  uVar2 = overlay_2_o2_metadata_quad_800d1588(0x7a,0x14f,((*(byte *)(in_v0 + 0x8b) + 1) - uVar4) * 8 + -0x7fef5780,iVar3,
                       uVar2);
  *(undefined4 *)(DAT_80112ddc + 8) = uVar2;
  return;
}



/* 800d48f8 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_metadata_icons_third_800d48f8(void)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  byte *pbVar6;
  ushort auStack_30 [4];
  uint uStack_28;
  uint uStack_24;
  uint uStack_20;
  uint uStack_1c;
  
  iVar2 = DAT_80112ddc;
  pbVar6 = (byte *)(DAT_80112ddc + 0x90);
  bVar1 = *(byte *)(DAT_80112ddc + 0x90);
  if (bVar1 == 6) {
LAB_800d4958:
    uStack_28 = (uint)*(byte *)(DAT_80112ddc + 0xa8);
  }
  else if (bVar1 < 7) {
    if (bVar1 == 0) goto LAB_800d4958;
    uStack_28 = 0;
  }
  else {
    if (bVar1 == 8) goto LAB_800d4958;
    uStack_28 = 0;
  }
  bVar1 = *(byte *)(DAT_80112ddc + 0x91);
  if (bVar1 == 6) {
LAB_800d4998:
    uStack_24 = (uint)*(byte *)(DAT_80112ddc + 0xa9);
  }
  else if (bVar1 < 7) {
    if (bVar1 == 0) goto LAB_800d4998;
    uStack_24 = 0;
  }
  else {
    if (bVar1 == 8) goto LAB_800d4998;
    uStack_24 = 0;
  }
  bVar1 = *(byte *)(DAT_80112ddc + 0x92);
  if (bVar1 == 6) {
LAB_800d49d8:
    uStack_20 = (uint)*(byte *)(DAT_80112ddc + 0xaa);
  }
  else if (bVar1 < 7) {
    if (bVar1 == 0) goto LAB_800d49d8;
    uStack_20 = 0;
  }
  else {
    if (bVar1 == 8) goto LAB_800d49d8;
    uStack_20 = 0;
  }
  bVar1 = *(byte *)(DAT_80112ddc + 0x93);
  if (bVar1 != 6) {
    if (bVar1 < 7) {
      if (bVar1 != 0) {
        uStack_1c = 0;
        goto LAB_800d4a28;
      }
    }
    else if (bVar1 != 8) {
      uStack_1c = 0;
      goto LAB_800d4a28;
    }
  }
  uStack_1c = (uint)*(byte *)(DAT_80112ddc + 0xab);
LAB_800d4a28:
  iVar3 = 1 << (*(byte *)(DAT_80112ddc + 0x1e) & 0x1f);
  overlay_2_o2_entry_position_read_800deda0(2,0xb,auStack_30);
  iVar5 = (iVar3 >> 1 & 1U) + 1;
  uVar4 = overlay_2_o2_metadata_quad_800d1588((int)((auStack_30[0] + 0x2d) * 0x10000) >> 0x10,0x9b,
                       (*pbVar6 + uStack_28) * 8 + -0x7fef5780,iVar5,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  uVar4 = overlay_2_o2_metadata_quad_800d1588((int)((auStack_30[0] + 0x2d) * 0x10000) >> 0x10,0x130,
                       ((*pbVar6 + 1) - uStack_28) * 8 + -0x7fef5780,iVar5,uVar4);
  iVar5 = (iVar3 >> 2 & 1U) + 1;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  uVar4 = overlay_2_o2_metadata_quad_800d1588((int)((auStack_30[0] - 1) * 0x10000) >> 0x10,0xe7,
                       (*(byte *)(iVar2 + 0x91) + uStack_24) * 8 + -0x7fef5780,iVar5,uVar4);
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  uVar4 = overlay_2_o2_metadata_quad_800d1588((int)((auStack_30[0] + 0x52) * 0x10000) >> 0x10,0xe7,
                       ((*(byte *)(iVar2 + 0x91) + 1) - uStack_24) * 8 + -0x7fef5780,iVar5,uVar4);
  iVar5 = (iVar3 >> 3 & 1U) + 1;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  uVar4 = overlay_2_o2_metadata_quad_800d1588((int)((auStack_30[0] + 0xeb) * 0x10000) >> 0x10,0x9b,
                       (*(byte *)(iVar2 + 0x92) + uStack_20) * 8 + -0x7fef5780,iVar5,uVar4);
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  uVar4 = overlay_2_o2_metadata_quad_800d1588((int)((auStack_30[0] + 0xeb) * 0x10000) >> 0x10,0x130,
                       ((*(byte *)(iVar2 + 0x92) + 1) - uStack_20) * 8 + -0x7fef5780,iVar5,uVar4);
  iVar3 = (iVar3 >> 4 & 1U) + 1;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  uVar4 = overlay_2_o2_metadata_quad_800d1588((int)((auStack_30[0] + 0xbc) * 0x10000) >> 0x10,0xe7,
                       (*(byte *)(iVar2 + 0x93) + uStack_1c) * 8 + -0x7fef5780,iVar3,uVar4);
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  uVar4 = overlay_2_o2_metadata_quad_800d1588((int)((auStack_30[0] + 0x10f) * 0x10000) >> 0x10,0xe7,
                       ((*(byte *)(iVar2 + 0x93) + 1) - uStack_1c) * 8 + -0x7fef5780,iVar3,uVar4);
  *(undefined4 *)(DAT_80112ddc + 8) = uVar4;
  return;
}



/* 800d4900 */
/* unresolved. Purpose unresolved */


void overlay_2_entry_800d4900(void)

{
  byte bVar1;
  int in_v0;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  ushort local_30 [4];
  uint local_28;
  uint local_24;
  uint local_20;
  uint local_1c;
  
  bVar1 = *(byte *)(in_v0 + 0x90);
  if (bVar1 == 6) {
LAB_800d4958:
    local_28 = (uint)*(byte *)(in_v0 + 0xa8);
  }
  else if (bVar1 < 7) {
    if (bVar1 == 0) goto LAB_800d4958;
    local_28 = 0;
  }
  else {
    if (bVar1 == 8) goto LAB_800d4958;
    local_28 = 0;
  }
  bVar1 = *(byte *)(in_v0 + 0x91);
  if (bVar1 == 6) {
LAB_800d4998:
    local_24 = (uint)*(byte *)(in_v0 + 0xa9);
  }
  else if (bVar1 < 7) {
    if (bVar1 == 0) goto LAB_800d4998;
    local_24 = 0;
  }
  else {
    if (bVar1 == 8) goto LAB_800d4998;
    local_24 = 0;
  }
  bVar1 = *(byte *)(in_v0 + 0x92);
  if (bVar1 == 6) {
LAB_800d49d8:
    local_20 = (uint)*(byte *)(in_v0 + 0xaa);
  }
  else if (bVar1 < 7) {
    if (bVar1 == 0) goto LAB_800d49d8;
    local_20 = 0;
  }
  else {
    if (bVar1 == 8) goto LAB_800d49d8;
    local_20 = 0;
  }
  bVar1 = *(byte *)(in_v0 + 0x93);
  if (bVar1 != 6) {
    if (bVar1 < 7) {
      if (bVar1 != 0) {
        local_1c = 0;
        goto LAB_800d4a28;
      }
    }
    else if (bVar1 != 8) {
      local_1c = 0;
      goto LAB_800d4a28;
    }
  }
  local_1c = (uint)*(byte *)(in_v0 + 0xab);
LAB_800d4a28:
  iVar2 = 1 << (*(byte *)(DAT_80112ddc + 0x1e) & 0x1f);
  overlay_2_o2_entry_position_read_800deda0(2,0xb,local_30);
  iVar4 = (iVar2 >> 1 & 1U) + 1;
  uVar3 = overlay_2_o2_metadata_quad_800d1588((int)((local_30[0] + 0x2d) * 0x10000) >> 0x10,0x9b,
                       (*(byte *)(in_v0 + 0x90) + local_28) * 8 + -0x7fef5780,iVar4,
                       *(undefined4 *)(DAT_80112ddc + 8));
  *(undefined4 *)(DAT_80112ddc + 8) = uVar3;
  uVar3 = overlay_2_o2_metadata_quad_800d1588((int)((local_30[0] + 0x2d) * 0x10000) >> 0x10,0x130,
                       ((*(byte *)(in_v0 + 0x90) + 1) - local_28) * 8 + -0x7fef5780,iVar4,uVar3);
  iVar4 = (iVar2 >> 2 & 1U) + 1;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar3;
  uVar3 = overlay_2_o2_metadata_quad_800d1588((int)((local_30[0] - 1) * 0x10000) >> 0x10,0xe7,
                       (*(byte *)(in_v0 + 0x91) + local_24) * 8 + -0x7fef5780,iVar4,uVar3);
  *(undefined4 *)(DAT_80112ddc + 8) = uVar3;
  uVar3 = overlay_2_o2_metadata_quad_800d1588((int)((local_30[0] + 0x52) * 0x10000) >> 0x10,0xe7,
                       ((*(byte *)(in_v0 + 0x91) + 1) - local_24) * 8 + -0x7fef5780,iVar4,uVar3);
  iVar4 = (iVar2 >> 3 & 1U) + 1;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar3;
  uVar3 = overlay_2_o2_metadata_quad_800d1588((int)((local_30[0] + 0xeb) * 0x10000) >> 0x10,0x9b,
                       (*(byte *)(in_v0 + 0x92) + local_20) * 8 + -0x7fef5780,iVar4,uVar3);
  *(undefined4 *)(DAT_80112ddc + 8) = uVar3;
  uVar3 = overlay_2_o2_metadata_quad_800d1588((int)((local_30[0] + 0xeb) * 0x10000) >> 0x10,0x130,
                       ((*(byte *)(in_v0 + 0x92) + 1) - local_20) * 8 + -0x7fef5780,iVar4,uVar3);
  iVar2 = (iVar2 >> 4 & 1U) + 1;
  *(undefined4 *)(DAT_80112ddc + 8) = uVar3;
  uVar3 = overlay_2_o2_metadata_quad_800d1588((int)((local_30[0] + 0xbc) * 0x10000) >> 0x10,0xe7,
                       (*(byte *)(in_v0 + 0x93) + local_1c) * 8 + -0x7fef5780,iVar2,uVar3);
  *(undefined4 *)(DAT_80112ddc + 8) = uVar3;
  uVar3 = overlay_2_o2_metadata_quad_800d1588((int)((local_30[0] + 0x10f) * 0x10000) >> 0x10,0xe7,
                       ((*(byte *)(in_v0 + 0x93) + 1) - local_1c) * 8 + -0x7fef5780,iVar2,uVar3);
  *(undefined4 *)(DAT_80112ddc + 8) = uVar3;
  return;
}



/* 800d4ca4 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_metadata_icons_draw_800d4ca4(void)

{
  if (*(short *)(DAT_80112ddc + 0xc) == 0) {
    overlay_2_o2_metadata_icons_full_800d4430();
  }
  if (*(short *)(DAT_80112ddc + 0xc) == 1) {
    overlay_2_o2_metadata_icon_pair_800d47dc();
  }
  if (*(short *)(DAT_80112ddc + 0xc) == 3) {
    overlay_2_o2_metadata_icons_third_800d48f8();
  }
  return;
}



/* 800d4d20 */
/* upstream candidate. loop */


void overlay_2_o2_metadata_layout_reset_800d4d20(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar2 = DAT_80112ddc;
  iVar3 = 0;
  *(undefined *)(DAT_80112ddc + 0x1e) = 0;
  iVar1 = DAT_80112ddc;
  *(undefined4 *)(iVar2 + 0x10) = 1;
  *(undefined *)(iVar1 + 0x1f) = 0;
  do {
    iVar2 = iVar3 + *(int *)(DAT_80112dc0 + 0x5c);
    iVar3 = iVar3 + 1;
    *(undefined *)(iVar2 + 8) = 0;
  } while (iVar3 < 0xf);
  if (*(short *)(DAT_80112ddc + 0xc) == 0) {
    overlay_2_o2_entry_reset_800deca8(2,4);
    if (*(char *)(DAT_80112ddc + 0x1c) == '\0') {
      overlay_2_o2_entry_reset_800deca8(2,9);
      uVar4 = 0x210;
    }
    else {
      overlay_2_o2_entry_reset_800deca8(2,5);
      uVar4 = 0x30;
    }
    overlay_2_o2_group_set_800dedf0(2,uVar4);
  }
  if (*(short *)(DAT_80112ddc + 0xc) == 1) {
    overlay_2_o2_entry_reset_800deca8(2,4);
    if (*(char *)(DAT_80112ddc + 0x1c) == '\0') {
      overlay_2_o2_entry_reset_800deca8(2,10);
      uVar4 = 0x410;
    }
    else {
      overlay_2_o2_entry_reset_800deca8(2,6);
      uVar4 = 0x50;
    }
    overlay_2_o2_group_set_800dedf0(2,uVar4);
  }
  if (*(short *)(DAT_80112ddc + 0xc) == 2) {
    overlay_2_o2_entry_reset_800deca8(2,4);
    overlay_2_o2_entry_reset_800deca8(2,7);
    overlay_2_o2_group_set_800dedf0(2,0x90);
    *(undefined *)(DAT_80112ddc + 0x1c) = 1;
  }
  if (*(short *)(DAT_80112ddc + 0xc) == 3) {
    overlay_2_o2_entry_reset_800deca8(2,4);
    if (*(char *)(DAT_80112ddc + 0x1c) == '\0') {
      overlay_2_o2_entry_reset_800deca8(2,0xb);
      uVar4 = 0x810;
    }
    else {
      overlay_2_o2_entry_reset_800deca8(2,8);
      uVar4 = 0x110;
    }
    overlay_2_o2_group_set_800dedf0(2,uVar4);
    overlay_2_o2_fade_set_800dee08(4,2,10,10);
    overlay_2_o2_fade_set_800dee08(5,2,10,10);
    overlay_2_o2_fade_set_800dee08(6,0,0,0);
    overlay_2_o2_fade_set_800dee08(7,0,0,0);
    overlay_2_o2_fade_set_800dee08(2,0,0,0);
  }
  overlay_2_o2_fade_set_800dee08(1,0,0,0);
  return;
}



/* 800d4f78 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_metadata_summary_input_800d4f78(void)

{
  undefined *puVar1;
  undefined *puVar2;
  char cVar3;
  undefined uVar4;
  short sVar5;
  int iVar6;
  uint uVar7;
  
  uVar7 = (uint)*(short *)(DAT_80112ddc + 0xc);
  if ((uVar7 == 2) && (*(ushort *)(DAT_80112ddc + 0xe) - 2 < 2)) {
    *(undefined2 *)(DAT_80112ddc + 0xe) = 0;
  }
  if ((((*(uint *)(_DAT_800bce60 + 300) & 0x40) != 0) &&
      ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) && (*(short *)(DAT_80112ddc + 0xe) != 4)) {
    func_0x8002db4c(0x3c);
    puVar1 = DAT_80112ddc;
    *(undefined4 *)(_DAT_800bce60 + 300) = 0;
    puVar1[0x1e] = 0;
    puVar2 = DAT_80112ddc;
    *(undefined2 *)(puVar1 + 0xe) = 4;
    puVar2[0x1f] = 0;
  }
  if ((int)uVar7 < 4) {
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 2) != 0) {
      func_0x8002db4c(0x3d);
      if (*(short *)(DAT_80112ddc + 0xe) < 4) {
        *(short *)(DAT_80112ddc + 0xe) = *(short *)(DAT_80112ddc + 0xe) + 1;
      }
      else {
        *(undefined2 *)(DAT_80112ddc + 0xe) = 0;
      }
      if ((uVar7 == 2) && (*(short *)(DAT_80112ddc + 0xe) == 2)) {
        *(short *)(DAT_80112ddc + 0xe) = *(short *)(DAT_80112ddc + 0xe) + 2;
      }
    }
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 1) != 0) {
      func_0x8002db4c(0x3d);
      sVar5 = *(short *)(DAT_80112ddc + 0xe) + -1;
      if (*(short *)(DAT_80112ddc + 0xe) < 1) {
        sVar5 = 4;
      }
      *(short *)(DAT_80112ddc + 0xe) = sVar5;
      if ((uVar7 == 2) && (*(short *)(DAT_80112ddc + 0xe) == 3)) {
        *(short *)(DAT_80112ddc + 0xe) = *(short *)(DAT_80112ddc + 0xe) + -2;
      }
    }
  }
  else {
    *(undefined2 *)(DAT_80112ddc + 0xe) = 0;
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 8) != 0) {
    if (*(short *)(DAT_80112ddc + 0xe) < 4) {
      func_0x8002db4c(0x3d);
    }
    if ((*(short *)(DAT_80112ddc + 0xe) == 0) && ((int)uVar7 < 4)) {
      overlay_2_o2_metadata_layout_reset_800d4d20();
    }
    if (*(short *)(DAT_80112ddc + 0xe) == 1) {
      DAT_80112ddc[0x14] = '\x01' - DAT_80112ddc[0x14];
    }
    if (*(short *)(DAT_80112ddc + 0xe) == 2) {
      if ((byte)DAT_80112ddc[uVar7 + 0x15] < 2) {
        DAT_80112ddc[uVar7 + 0x15] = DAT_80112ddc[uVar7 + 0x15] + 1;
      }
      else {
        DAT_80112ddc[uVar7 + 0x15] = 0;
      }
    }
    if (*(short *)(DAT_80112ddc + 0xe) == 3) {
      if ((byte)DAT_80112ddc[0x1b] < 2) {
        DAT_80112ddc[0x1b] = DAT_80112ddc[0x1b] + 1;
      }
      else {
        DAT_80112ddc[0x1b] = 0;
      }
    }
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 4) != 0) {
    if (*(short *)(DAT_80112ddc + 0xe) < 4) {
      func_0x8002db4c(0x3d);
    }
    if ((*(short *)(DAT_80112ddc + 0xe) == 0) && ((int)uVar7 < 4)) {
      overlay_2_o2_metadata_layout_reset_800d4d20();
    }
    sVar5 = *(short *)(DAT_80112ddc + 0xe);
    if (sVar5 == 1) {
      DAT_80112ddc[0x14] = '\x01' - DAT_80112ddc[0x14];
      sVar5 = *(short *)(DAT_80112ddc + 0xe);
    }
    if (sVar5 == 2) {
      if (DAT_80112ddc[uVar7 + 0x15] == '\0') {
        DAT_80112ddc[uVar7 + 0x15] = 2;
      }
      else {
        DAT_80112ddc[uVar7 + 0x15] = DAT_80112ddc[uVar7 + 0x15] + -1;
      }
    }
    if (*(short *)(DAT_80112ddc + 0xe) == 3) {
      cVar3 = DAT_80112ddc[0x1b] + -1;
      if (DAT_80112ddc[0x1b] == '\0') {
        cVar3 = '\x02';
      }
      DAT_80112ddc[0x1b] = cVar3;
    }
  }
  if ((((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
      ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) && (*(short *)(DAT_80112ddc + 0xe) == 4)) {
    overlay_2_o2_campaign_presets_apply_800d1f54();
    func_0x8002db4c(0x3c);
    if ((uVar7 == 0) || (uVar7 == 2)) {
      overlay_2_o2_entry_enter_800debb8(0,1);
      *DAT_80112ddc = 0;
    }
    if ((uVar7 == 1) || (uVar7 == 3)) {
      overlay_2_o2_group_set_800dedf0(2,8);
      *DAT_80112ddc = 2;
    }
    DAT_80112ddc[1] = 0;
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    func_0x8002db4c(0x3b);
    overlay_2_o2_entry_enter_800debb8(0,1);
    *DAT_80112ddc = 0;
    DAT_80112ddc[1] = 0;
    *(undefined4 *)(_DAT_800bce60 + 300) = 0;
  }
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = DAT_80112ddc[0xe];
  if (DAT_80112ddc[0x14] == '\0') {
    if (*(short *)(DAT_80112ddc + 0xe) == 1) {
      iVar6 = *(int *)(DAT_80112dc0 + 0x5c);
      uVar4 = 2;
      goto LAB_800d5524;
    }
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 2) = 0;
  }
  else {
    iVar6 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar4 = 1;
LAB_800d5524:
    *(undefined *)(iVar6 + 2) = uVar4;
  }
  if (DAT_80112ddc[0x14] == '\x01') {
    if (*(short *)(DAT_80112ddc + 0xe) == 1) {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 3) = 2;
    }
    else {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 3) = 0;
    }
  }
  else {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 3) = 1;
  }
  if (DAT_80112ddc[uVar7 + 0x15] == '\0') {
    if (*(short *)(DAT_80112ddc + 0xe) == 2) {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 4) = 2;
    }
    else {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 4) = 0;
    }
  }
  else {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 4) = 1;
  }
  if (DAT_80112ddc[uVar7 + 0x15] == '\x01') {
    if (*(short *)(DAT_80112ddc + 0xe) == 2) {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 5) = 2;
    }
    else {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 5) = 0;
    }
  }
  else {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 5) = 1;
  }
  if (DAT_80112ddc[uVar7 + 0x15] == '\x02') {
    if (*(short *)(DAT_80112ddc + 0xe) == 2) {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 6) = 2;
    }
    else {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 6) = 0;
    }
  }
  else {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 6) = 1;
  }
  if (DAT_80112ddc[0x1b] == '\0') {
    if (*(short *)(DAT_80112ddc + 0xe) != 3) {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 7) = 0;
      goto LAB_800d5740;
    }
    iVar6 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar4 = 2;
  }
  else {
    iVar6 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar4 = 1;
  }
  *(undefined *)(iVar6 + 7) = uVar4;
LAB_800d5740:
  if (DAT_80112ddc[0x1b] == '\x01') {
    if (*(short *)(DAT_80112ddc + 0xe) == 3) {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x22) = 2;
    }
    else {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x22) = 0;
    }
  }
  else {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x22) = 1;
  }
  if (DAT_80112ddc[0x1b] == '\x02') {
    if (*(short *)(DAT_80112ddc + 0xe) == 3) {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 9) = 2;
    }
    else {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 9) = 0;
    }
  }
  else {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 9) = 1;
  }
  if (*(short *)(DAT_80112ddc + 0xe) == 4) {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 10) = 2;
  }
  else {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 10) = 0;
  }
  if ((uVar7 < 2) || (uVar7 == 3)) {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0xc) = 0;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0xd) = 0;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0xe) = 0;
  }
  if (uVar7 == 2) {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0xc) = 0;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0xd) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0xe) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 4) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 5) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 6) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 7) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x22) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 9) = 1;
  }
  if (uVar7 - 4 < 2) {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0xc) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0xd) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0xe) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 2) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 3) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 4) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 5) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 6) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 7) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x22) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 9) = 1;
  }
  if ((int)uVar7 < 4) {
    if (*(short *)(DAT_80112ddc + 0xe) == 0) {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x14) = 0;
    }
    if (*(short *)(DAT_80112ddc + 0xe) == 1) {
      *(char *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x14) = DAT_80112ddc[0x14] + '\x01';
    }
    if (*(short *)(DAT_80112ddc + 0xe) == 2) {
      *(char *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x14) = DAT_80112ddc[uVar7 + 0x15] + '\x03';
    }
    if (*(short *)(DAT_80112ddc + 0xe) == 3) {
      *(char *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x14) = DAT_80112ddc[0x1b] + 'e';
    }
    if (*(short *)(DAT_80112ddc + 0xe) != 4) {
      return;
    }
    if (uVar7 == 1) {
      iVar6 = *(int *)(DAT_80112dc0 + 0x5c);
      uVar4 = 9;
    }
    else {
      iVar6 = *(int *)(DAT_80112dc0 + 0x5c);
      uVar4 = 8;
    }
  }
  else if (uVar7 == 4) {
    iVar6 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar4 = 0x56;
  }
  else {
    if (uVar7 != 5) {
      return;
    }
    iVar6 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar4 = 0x57;
  }
  *(undefined *)(iVar6 + 0x14) = uVar4;
  return;
}



/* 800d4f80 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800d4f80(void)

{
  undefined *puVar1;
  undefined *puVar2;
  char cVar3;
  undefined uVar4;
  short sVar5;
  int in_v1;
  int iVar6;
  uint uVar7;
  
  uVar7 = (uint)*(short *)(in_v1 + 0xc);
  if ((uVar7 == 2) && (*(ushort *)(in_v1 + 0xe) - 2 < 2)) {
    *(undefined2 *)(in_v1 + 0xe) = 0;
  }
  if ((((*(uint *)(_DAT_800bce60 + 300) & 0x40) != 0) &&
      ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) && (*(short *)(DAT_80112ddc + 0xe) != 4)) {
    func_0x8002db4c(0x3c);
    puVar1 = DAT_80112ddc;
    *(undefined4 *)(_DAT_800bce60 + 300) = 0;
    puVar1[0x1e] = 0;
    puVar2 = DAT_80112ddc;
    *(undefined2 *)(puVar1 + 0xe) = 4;
    puVar2[0x1f] = 0;
  }
  if ((int)uVar7 < 4) {
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 2) != 0) {
      func_0x8002db4c(0x3d);
      if (*(short *)(DAT_80112ddc + 0xe) < 4) {
        *(short *)(DAT_80112ddc + 0xe) = *(short *)(DAT_80112ddc + 0xe) + 1;
      }
      else {
        *(undefined2 *)(DAT_80112ddc + 0xe) = 0;
      }
      if ((uVar7 == 2) && (*(short *)(DAT_80112ddc + 0xe) == 2)) {
        *(short *)(DAT_80112ddc + 0xe) = *(short *)(DAT_80112ddc + 0xe) + 2;
      }
    }
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 1) != 0) {
      func_0x8002db4c(0x3d);
      sVar5 = *(short *)(DAT_80112ddc + 0xe) + -1;
      if (*(short *)(DAT_80112ddc + 0xe) < 1) {
        sVar5 = 4;
      }
      *(short *)(DAT_80112ddc + 0xe) = sVar5;
      if ((uVar7 == 2) && (*(short *)(DAT_80112ddc + 0xe) == 3)) {
        *(short *)(DAT_80112ddc + 0xe) = *(short *)(DAT_80112ddc + 0xe) + -2;
      }
    }
  }
  else {
    *(undefined2 *)(DAT_80112ddc + 0xe) = 0;
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 8) != 0) {
    if (*(short *)(DAT_80112ddc + 0xe) < 4) {
      func_0x8002db4c(0x3d);
    }
    if ((*(short *)(DAT_80112ddc + 0xe) == 0) && ((int)uVar7 < 4)) {
      overlay_2_o2_metadata_layout_reset_800d4d20();
    }
    if (*(short *)(DAT_80112ddc + 0xe) == 1) {
      DAT_80112ddc[0x14] = '\x01' - DAT_80112ddc[0x14];
    }
    if (*(short *)(DAT_80112ddc + 0xe) == 2) {
      if ((byte)DAT_80112ddc[uVar7 + 0x15] < 2) {
        DAT_80112ddc[uVar7 + 0x15] = DAT_80112ddc[uVar7 + 0x15] + 1;
      }
      else {
        DAT_80112ddc[uVar7 + 0x15] = 0;
      }
    }
    if (*(short *)(DAT_80112ddc + 0xe) == 3) {
      if ((byte)DAT_80112ddc[0x1b] < 2) {
        DAT_80112ddc[0x1b] = DAT_80112ddc[0x1b] + 1;
      }
      else {
        DAT_80112ddc[0x1b] = 0;
      }
    }
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 4) != 0) {
    if (*(short *)(DAT_80112ddc + 0xe) < 4) {
      func_0x8002db4c(0x3d);
    }
    if ((*(short *)(DAT_80112ddc + 0xe) == 0) && ((int)uVar7 < 4)) {
      overlay_2_o2_metadata_layout_reset_800d4d20();
    }
    sVar5 = *(short *)(DAT_80112ddc + 0xe);
    if (sVar5 == 1) {
      DAT_80112ddc[0x14] = '\x01' - DAT_80112ddc[0x14];
      sVar5 = *(short *)(DAT_80112ddc + 0xe);
    }
    if (sVar5 == 2) {
      if (DAT_80112ddc[uVar7 + 0x15] == '\0') {
        DAT_80112ddc[uVar7 + 0x15] = 2;
      }
      else {
        DAT_80112ddc[uVar7 + 0x15] = DAT_80112ddc[uVar7 + 0x15] + -1;
      }
    }
    if (*(short *)(DAT_80112ddc + 0xe) == 3) {
      cVar3 = DAT_80112ddc[0x1b] + -1;
      if (DAT_80112ddc[0x1b] == '\0') {
        cVar3 = '\x02';
      }
      DAT_80112ddc[0x1b] = cVar3;
    }
  }
  if ((((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
      ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) && (*(short *)(DAT_80112ddc + 0xe) == 4)) {
    overlay_2_o2_campaign_presets_apply_800d1f54();
    func_0x8002db4c(0x3c);
    if ((uVar7 == 0) || (uVar7 == 2)) {
      overlay_2_o2_entry_enter_800debb8(0,1);
      *DAT_80112ddc = 0;
    }
    if ((uVar7 == 1) || (uVar7 == 3)) {
      overlay_2_o2_group_set_800dedf0(2,8);
      *DAT_80112ddc = 2;
    }
    DAT_80112ddc[1] = 0;
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    func_0x8002db4c(0x3b);
    overlay_2_o2_entry_enter_800debb8(0,1);
    *DAT_80112ddc = 0;
    DAT_80112ddc[1] = 0;
    *(undefined4 *)(_DAT_800bce60 + 300) = 0;
  }
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = DAT_80112ddc[0xe];
  if (DAT_80112ddc[0x14] == '\0') {
    if (*(short *)(DAT_80112ddc + 0xe) == 1) {
      iVar6 = *(int *)(DAT_80112dc0 + 0x5c);
      uVar4 = 2;
      goto LAB_800d5524;
    }
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 2) = 0;
  }
  else {
    iVar6 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar4 = 1;
LAB_800d5524:
    *(undefined *)(iVar6 + 2) = uVar4;
  }
  if (DAT_80112ddc[0x14] == '\x01') {
    if (*(short *)(DAT_80112ddc + 0xe) == 1) {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 3) = 2;
    }
    else {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 3) = 0;
    }
  }
  else {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 3) = 1;
  }
  if (DAT_80112ddc[uVar7 + 0x15] == '\0') {
    if (*(short *)(DAT_80112ddc + 0xe) == 2) {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 4) = 2;
    }
    else {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 4) = 0;
    }
  }
  else {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 4) = 1;
  }
  if (DAT_80112ddc[uVar7 + 0x15] == '\x01') {
    if (*(short *)(DAT_80112ddc + 0xe) == 2) {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 5) = 2;
    }
    else {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 5) = 0;
    }
  }
  else {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 5) = 1;
  }
  if (DAT_80112ddc[uVar7 + 0x15] == '\x02') {
    if (*(short *)(DAT_80112ddc + 0xe) == 2) {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 6) = 2;
    }
    else {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 6) = 0;
    }
  }
  else {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 6) = 1;
  }
  if (DAT_80112ddc[0x1b] == '\0') {
    if (*(short *)(DAT_80112ddc + 0xe) != 3) {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 7) = 0;
      goto LAB_800d5740;
    }
    iVar6 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar4 = 2;
  }
  else {
    iVar6 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar4 = 1;
  }
  *(undefined *)(iVar6 + 7) = uVar4;
LAB_800d5740:
  if (DAT_80112ddc[0x1b] == '\x01') {
    if (*(short *)(DAT_80112ddc + 0xe) == 3) {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x22) = 2;
    }
    else {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x22) = 0;
    }
  }
  else {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x22) = 1;
  }
  if (DAT_80112ddc[0x1b] == '\x02') {
    if (*(short *)(DAT_80112ddc + 0xe) == 3) {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 9) = 2;
    }
    else {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 9) = 0;
    }
  }
  else {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 9) = 1;
  }
  if (*(short *)(DAT_80112ddc + 0xe) == 4) {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 10) = 2;
  }
  else {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 10) = 0;
  }
  if ((uVar7 < 2) || (uVar7 == 3)) {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0xc) = 0;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0xd) = 0;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0xe) = 0;
  }
  if (uVar7 == 2) {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0xc) = 0;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0xd) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0xe) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 4) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 5) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 6) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 7) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x22) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 9) = 1;
  }
  if (uVar7 - 4 < 2) {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0xc) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0xd) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0xe) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 2) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 3) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 4) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 5) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 6) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 7) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x22) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 9) = 1;
  }
  if ((int)uVar7 < 4) {
    if (*(short *)(DAT_80112ddc + 0xe) == 0) {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x14) = 0;
    }
    if (*(short *)(DAT_80112ddc + 0xe) == 1) {
      *(char *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x14) = DAT_80112ddc[0x14] + '\x01';
    }
    if (*(short *)(DAT_80112ddc + 0xe) == 2) {
      *(char *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x14) = DAT_80112ddc[uVar7 + 0x15] + '\x03';
    }
    if (*(short *)(DAT_80112ddc + 0xe) == 3) {
      *(char *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x14) = DAT_80112ddc[0x1b] + 'e';
    }
    if (*(short *)(DAT_80112ddc + 0xe) != 4) {
      return;
    }
    if (uVar7 == 1) {
      iVar6 = *(int *)(DAT_80112dc0 + 0x5c);
      uVar4 = 9;
    }
    else {
      iVar6 = *(int *)(DAT_80112dc0 + 0x5c);
      uVar4 = 8;
    }
  }
  else if (uVar7 == 4) {
    iVar6 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar4 = 0x56;
  }
  else {
    if (uVar7 != 5) {
      return;
    }
    iVar6 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar4 = 0x57;
  }
  *(undefined *)(iVar6 + 0x14) = uVar4;
  return;
}



/* 800d5bd4 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_metadata_layout_toggle_800d5bd4(void)

{
  short sVar1;
  undefined4 uVar2;
  
  sVar1 = *(short *)(DAT_80112ddc + 0xc);
  if (sVar1 == 1) {
    if (*(char *)(DAT_80112ddc + 0x1c) == '\0') {
      overlay_2_o2_entry_reset_800deca8(2,6);
      overlay_2_o2_group_set_800dedf0(2,0x50);
    }
    if (*(char *)(DAT_80112ddc + 0x1c) != '\x01') goto LAB_800d5d38;
    overlay_2_o2_entry_reset_800deca8(2,10);
    uVar2 = 0x410;
  }
  else if (sVar1 < 2) {
    if (sVar1 != 0) goto LAB_800d5d38;
    if (*(char *)(DAT_80112ddc + 0x1c) == '\0') {
      overlay_2_o2_entry_reset_800deca8(2,5);
      overlay_2_o2_group_set_800dedf0(2,0x30);
    }
    if (*(char *)(DAT_80112ddc + 0x1c) != '\x01') goto LAB_800d5d38;
    overlay_2_o2_entry_reset_800deca8(2,9);
    uVar2 = 0x210;
  }
  else {
    if (sVar1 == 2) {
      *(undefined *)(DAT_80112ddc + 0x1c) = 0;
      goto LAB_800d5d38;
    }
    if (sVar1 != 3) goto LAB_800d5d38;
    if (*(char *)(DAT_80112ddc + 0x1c) == '\0') {
      overlay_2_o2_entry_reset_800deca8(2,8);
      overlay_2_o2_group_set_800dedf0(2,0x110);
    }
    if (*(char *)(DAT_80112ddc + 0x1c) != '\x01') goto LAB_800d5d38;
    overlay_2_o2_entry_reset_800deca8(2,0xb);
    uVar2 = 0x810;
  }
  overlay_2_o2_group_set_800dedf0(2,uVar2);
LAB_800d5d38:
  *(char *)(DAT_80112ddc + 0x1c) = '\x01' - *(char *)(DAT_80112ddc + 0x1c);
  return;
}



/* 800d5d64 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_metadata_unlock_input_800d5d64(void)

{
  byte bVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  
  bVar1 = *(byte *)(DAT_80112ddc + 0x21);
  if (0xd < bVar1) {
    if (bVar1 < 0x10) {
      if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
         ((*(uint *)(_DAT_800bce60 + 0x128) & 0x6f) == 0)) {
        *(undefined *)(DAT_80112ddc + 0xb5) = 1;
        func_0x8002db4c(0x3c);
      }
      if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
         ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
        func_0x8002db4c(0x3c);
        *(undefined *)(DAT_80112ddc + 0xb5) = 0;
      }
    }
    else if (bVar1 == 0x13) {
      if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
         ((*(uint *)(_DAT_800bce60 + 0x128) & 0x6f) == 0)) {
        *(undefined *)(DAT_80112ddc + 0xb4) = 1;
        func_0x8002db4c(0x3c);
      }
      if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
         ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
        func_0x8002db4c(0x3c);
        *(undefined *)(DAT_80112ddc + 0xb4) = 0;
      }
    }
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) ||
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x6f) != 0)) {
    iVar4 = 10;
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) {
      if ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) != 0) goto LAB_800d5f5c;
      goto LAB_800d5f10;
    }
  }
  else {
LAB_800d5f10:
    *(undefined *)(DAT_80112ddc + 0x23) = 0;
    overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
    *(undefined4 *)(_DAT_800bce60 + 300) = 0;
  }
  iVar4 = 10;
LAB_800d5f5c:
  do {
    puVar2 = (undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar4);
    iVar4 = iVar4 + 1;
    *puVar2 = 0;
  } while (iVar4 < 0x1f);
  iVar4 = 0;
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x21) = 0;
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x23) = 0;
  do {
    iVar3 = *(byte *)(DAT_80112ddc +
                      (uint)*(byte *)(*(int *)(DAT_80112ddc + *(short *)(DAT_80112ddc + 0xc) * 4 +
                                              200) + iVar4) + *(short *)(DAT_80112ddc + 0xc) * 0x10
                     + 0x24) + 10;
    if (iVar3 == 0x15) {
      iVar3 = 0x21;
    }
    if (iVar3 == 0xb) {
      iVar3 = 0x23;
    }
    iVar4 = iVar4 + 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar3) = 1;
  } while (iVar4 < 0xf);
  iVar4 = 0;
  do {
    iVar3 = DAT_80112ddc + iVar4 + *(short *)(DAT_80112ddc + 0xc) * 4;
    if (*(byte *)(iVar3 + 0x84) < 8) {
      iVar3 = *(byte *)(iVar3 + 0x84) + 10;
      if (iVar3 == 10) {
        *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 10) = 1;
        *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x23) = 1;
      }
      else {
        *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar3) = 1;
        *(undefined *)(iVar3 + *(int *)(DAT_80112dc0 + 0x5c) + 1) = 1;
      }
    }
    iVar4 = iVar4 + 1;
  } while (iVar4 < 4);
  return;
}



/* 800d5d6c */
/* unresolved. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800d5d6c(int param_1)

{
  byte bVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  
  bVar1 = *(byte *)(param_1 + 0x21);
  if (0xd < bVar1) {
    if (bVar1 < 0x10) {
      if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
         ((*(uint *)(_DAT_800bce60 + 0x128) & 0x6f) == 0)) {
        *(undefined *)(param_1 + 0xb5) = 1;
        func_0x8002db4c(0x3c);
      }
      if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
         ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
        func_0x8002db4c(0x3c);
        *(undefined *)(DAT_80112ddc + 0xb5) = 0;
      }
    }
    else if (bVar1 == 0x13) {
      if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
         ((*(uint *)(_DAT_800bce60 + 0x128) & 0x6f) == 0)) {
        *(undefined *)(param_1 + 0xb4) = 1;
        func_0x8002db4c(0x3c);
      }
      if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
         ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
        func_0x8002db4c(0x3c);
        *(undefined *)(DAT_80112ddc + 0xb4) = 0;
      }
    }
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) ||
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x6f) != 0)) {
    iVar4 = 10;
    if ((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) {
      if ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) != 0) goto LAB_800d5f5c;
      goto LAB_800d5f10;
    }
  }
  else {
LAB_800d5f10:
    *(undefined *)(DAT_80112ddc + 0x23) = 0;
    overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
    *(undefined4 *)(_DAT_800bce60 + 300) = 0;
  }
  iVar4 = 10;
LAB_800d5f5c:
  do {
    puVar2 = (undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar4);
    iVar4 = iVar4 + 1;
    *puVar2 = 0;
  } while (iVar4 < 0x1f);
  iVar4 = 0;
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x21) = 0;
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x23) = 0;
  do {
    iVar3 = *(byte *)(DAT_80112ddc +
                      (uint)*(byte *)(*(int *)(DAT_80112ddc + *(short *)(DAT_80112ddc + 0xc) * 4 +
                                              200) + iVar4) + *(short *)(DAT_80112ddc + 0xc) * 0x10
                     + 0x24) + 10;
    if (iVar3 == 0x15) {
      iVar3 = 0x21;
    }
    if (iVar3 == 0xb) {
      iVar3 = 0x23;
    }
    iVar4 = iVar4 + 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar3) = 1;
  } while (iVar4 < 0xf);
  iVar4 = 0;
  do {
    iVar3 = DAT_80112ddc + iVar4 + *(short *)(DAT_80112ddc + 0xc) * 4;
    if (*(byte *)(iVar3 + 0x84) < 8) {
      iVar3 = *(byte *)(iVar3 + 0x84) + 10;
      if (iVar3 == 10) {
        *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 10) = 1;
        *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x23) = 1;
      }
      else {
        *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar3) = 1;
        *(undefined *)(iVar3 + *(int *)(DAT_80112dc0 + 0x5c) + 1) = 1;
      }
    }
    iVar4 = iVar4 + 1;
  } while (iVar4 < 4);
  return;
}



/* 800d60fc */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_metadata_label_edit_800d60fc(void)

{
  byte bVar1;
  char cVar2;
  undefined *puVar3;
  char *pcVar4;
  byte *pbVar5;
  int iVar6;
  char *pcVar7;
  int iVar8;
  
  pcVar7 = (char *)(DAT_80112ddc + *(short *)(DAT_80112ddc + 0xc) * 0x10 + 0x24);
  iVar8 = DAT_80112ddc + *(short *)(DAT_80112ddc + 0xc) * 4 + 0x84;
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    func_0x8002db4c(0x3b);
    *(undefined *)(DAT_80112ddc + 0x23) = 0;
    overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
    *(undefined4 *)(_DAT_800bce60 + 300) = 0;
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 2) != 0) {
    func_0x8002db4c(0x3d);
    if (*(byte *)(DAT_80112ddc + 0x21) < 0x14) {
      *(byte *)(DAT_80112ddc + 0x21) = *(byte *)(DAT_80112ddc + 0x21) + 1;
    }
    else {
      *(undefined *)(DAT_80112ddc + 0x21) = 0;
    }
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 1) != 0) {
    func_0x8002db4c(0x3d);
    cVar2 = *(char *)(DAT_80112ddc + 0x21) + -1;
    if (*(char *)(DAT_80112ddc + 0x21) == '\0') {
      cVar2 = '\x14';
    }
    *(char *)(DAT_80112ddc + 0x21) = cVar2;
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x6f) == 0)) {
    func_0x8002db4c(0x3c);
    iVar6 = 0;
    pcVar4 = pcVar7;
    do {
      if (*pcVar4 == *(char *)(DAT_80112ddc + 0x21)) {
        *pcVar4 = '\x14';
      }
      iVar6 = iVar6 + 1;
      pcVar4 = pcVar7 + iVar6;
    } while (iVar6 < 0xf);
    iVar6 = 0;
    do {
      pbVar5 = (byte *)(iVar8 + iVar6);
      bVar1 = *pbVar5;
      if ((bVar1 == (*(byte *)(DAT_80112ddc + 0x21) & 0xfe)) && (bVar1 < 8)) {
        *pbVar5 = 0xc;
      }
      iVar6 = iVar6 + 1;
    } while (iVar6 < 4);
    pcVar7[*(byte *)((uint)*(byte *)(DAT_80112ddc + 0x1f) +
                     *(int *)(DAT_80112ddc + *(short *)(DAT_80112ddc + 0xc) * 4 + 200) + -1)] =
         *(char *)(DAT_80112ddc + 0x21);
    cVar2 = *(char *)(DAT_80112ddc + 0x21);
    if (((cVar2 == '\x0e') || (cVar2 == '\x13')) || (cVar2 == '\x0f')) {
      *(undefined *)(DAT_80112ddc + 0x23) = 2;
    }
    else {
      *(undefined *)(DAT_80112ddc + 0x23) = 0;
      overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
      overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
    }
  }
  if (*(char *)(DAT_80112ddc + 0x23) == '\0') {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 9) = 0;
  }
  else {
    *(char *)(*(int *)(DAT_80112dc0 + 0x5c) + 9) = *(char *)(DAT_80112ddc + 0x21) + '\x01';
  }
  iVar8 = 10;
  *(char *)(*(int *)(DAT_80112dc0 + 0x5c) + 7) = *(char *)(DAT_80112ddc + 0x21) + '0';
  do {
    puVar3 = (undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar8);
    iVar8 = iVar8 + 1;
    *puVar3 = 0;
  } while (iVar8 < 0x1f);
  iVar8 = 0;
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x21) = 0;
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x23) = 0;
  do {
    iVar6 = *(byte *)(DAT_80112ddc +
                      (uint)*(byte *)(*(int *)(DAT_80112ddc + *(short *)(DAT_80112ddc + 0xc) * 4 +
                                              200) + iVar8) + *(short *)(DAT_80112ddc + 0xc) * 0x10
                     + 0x24) + 10;
    if (iVar6 == 0x15) {
      iVar6 = 0x21;
    }
    if (iVar6 == 0xb) {
      iVar6 = 0x23;
    }
    iVar8 = iVar8 + 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar6) = 1;
  } while (iVar8 < 0xf);
  iVar8 = 0;
  do {
    iVar6 = DAT_80112ddc + iVar8 + *(short *)(DAT_80112ddc + 0xc) * 4;
    if (*(byte *)(iVar6 + 0x84) < 8) {
      iVar6 = *(byte *)(iVar6 + 0x84) + 10;
      if (iVar6 == 10) {
        *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 10) = 1;
        *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x23) = 1;
      }
      else {
        *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar6) = 1;
        *(undefined *)(iVar6 + *(int *)(DAT_80112dc0 + 0x5c) + 1) = 1;
      }
    }
    iVar8 = iVar8 + 1;
  } while (iVar8 < 4);
  return;
}



/* 800d65bc */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_metadata_label_input_800d65bc(void)

{
  short sVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  sVar1 = *(short *)(DAT_80112ddc + 0xc);
  if (sVar1 == 1) {
    if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
       ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
      overlay_2_o2_fade_set_800dee08(1,1,0,10);
      func_0x8002db4c(0x3c);
    }
    goto LAB_800d69b0;
  }
  if (sVar1 < 2) {
    if (((sVar1 != 0) || ((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0)) ||
       ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) != 0)) goto LAB_800d69b0;
    func_0x8002db4c(0x3c);
    uVar2 = 1;
    uVar3 = 10;
  }
  else if (sVar1 == 2) {
    if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) ||
       ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) != 0)) goto LAB_800d69b0;
    func_0x8002db4c(0x3c);
    uVar2 = 1;
    uVar3 = 10;
  }
  else {
    if (sVar1 != 3) goto LAB_800d69b0;
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 2) != 0) {
      func_0x8002db4c(0x3d);
      if (*(char *)(DAT_80112ddc + 0x1f) == '\x02') {
        overlay_2_o2_fade_set_800dee08(4,3,0xffffffff,0xffffffff);
        overlay_2_o2_fade_set_800dee08(6,1,0,10);
      }
      if (*(char *)(DAT_80112ddc + 0x1f) == '\x04') {
        overlay_2_o2_fade_set_800dee08(6,3,0xffffffff,0xffffffff);
        overlay_2_o2_fade_set_800dee08(4,1,0,10);
      }
      if (*(char *)(DAT_80112ddc + 0x1f) == '\v') {
        overlay_2_o2_fade_set_800dee08(5,3,0xffffffff,0xffffffff);
        overlay_2_o2_fade_set_800dee08(7,1,0,10);
      }
      if (*(char *)(DAT_80112ddc + 0x1f) == '\r') {
        overlay_2_o2_fade_set_800dee08(7,3,0xffffffff,0xffffffff);
        overlay_2_o2_fade_set_800dee08(5,1,0,10);
      }
    }
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 1) != 0) {
      func_0x8002db4c(0x3d);
      if (*(char *)(DAT_80112ddc + 0x1f) == '\x05') {
        overlay_2_o2_fade_set_800dee08(4,3,0xffffffff,0xffffffff);
        overlay_2_o2_fade_set_800dee08(6,1,0,10);
      }
      if (*(char *)(DAT_80112ddc + 0x1f) == '\x03') {
        overlay_2_o2_fade_set_800dee08(6,3,0xffffffff,0xffffffff);
        overlay_2_o2_fade_set_800dee08(4,1,0,10);
      }
      if (*(char *)(DAT_80112ddc + 0x1f) == '\f') {
        overlay_2_o2_fade_set_800dee08(7,3,0xffffffff,0xffffffff);
        overlay_2_o2_fade_set_800dee08(5,1,0,10);
      }
    }
    if ((((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) ||
        ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) != 0)) ||
       ((func_0x8002db4c(0x3c), 3 < *(byte *)(DAT_80112ddc + 0x1f) - 6 &&
        (overlay_2_o2_fade_set_800dee08(1,1,0,0x14), 3 < *(byte *)(DAT_80112ddc + 0x1f) - 6)))) goto LAB_800d69b0;
    uVar2 = 2;
    uVar3 = 0x14;
  }
  overlay_2_o2_fade_set_800dee08(uVar2,1,0,uVar3);
LAB_800d69b0:
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 2) != 0) {
    if (*(byte *)(DAT_80112ddc + 0x1f) < (byte)(&DAT_8010ac5c)[*(short *)(DAT_80112ddc + 0xc)]) {
      *(byte *)(DAT_80112ddc + 0x1f) = *(byte *)(DAT_80112ddc + 0x1f) + 1;
    }
    else {
      *(undefined *)(DAT_80112ddc + 0x1f) = 0;
      *(undefined2 *)(DAT_80112ddc + 0xe) = 0;
    }
    func_0x8002db4c(0x3d);
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 1) != 0) {
    func_0x8002db4c(0x3d);
    if (*(byte *)(DAT_80112ddc + 0x1f) < 2) {
      *(undefined *)(DAT_80112ddc + 0x1f) = 0;
      *(undefined2 *)(DAT_80112ddc + 0xe) = 2;
    }
    else {
      *(byte *)(DAT_80112ddc + 0x1f) = *(byte *)(DAT_80112ddc + 0x1f) - 1;
    }
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) {
    func_0x8002db4c(0x3c);
    *(undefined *)(DAT_80112ddc + 0x23) = 1;
    *(undefined *)(DAT_80112ddc + 0x21) =
         *(undefined *)
          (DAT_80112ddc +
           (uint)*(byte *)((uint)*(byte *)(DAT_80112ddc + 0x1f) +
                           *(int *)(DAT_80112ddc + *(short *)(DAT_80112ddc + 0xc) * 4 + 200) + -1) +
           *(short *)(DAT_80112ddc + 0xc) * 0x10 + 0x24);
  }
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 8) = *(undefined *)(DAT_80112ddc + 0x1f);
  return;
}



/* 800d6b3c */
/* upstream candidate. loop / visible returns 0, 1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_metadata_icon_option_800d6b3c(void)

{
  byte bVar1;
  char cVar2;
  undefined *puVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  char *pcVar7;
  
  pcVar7 = (char *)(DAT_80112ddc + *(short *)(DAT_80112ddc + 0xc) * 4 +
                   *(byte *)(DAT_80112ddc + 0x1e) + 0x9b);
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    *(undefined *)(DAT_80112ddc + 0x22) = 1;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x3e) = 0;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x3f) = 0;
    func_0x8002db4c(0x3c);
    *(undefined4 *)(_DAT_800bce60 + 300) = 0;
    return 0;
  }
  if (((*(uint *)(_DAT_800bce60 + 0x130) & 3) != 0) &&
     ((*(char *)(DAT_80112ddc + 0x1e) - 1U & 1) == 0)) {
    func_0x8002db4c(0x3d);
    *pcVar7 = '\x01' - *pcVar7;
    *(undefined4 *)(_DAT_800bce60 + 0x130) = 0;
  }
  if (((*(uint *)(_DAT_800bce60 + 0x130) & 0xc) != 0) &&
     ((int)(*(byte *)(DAT_80112ddc + 0x1e) - 1) % 2 == 1)) {
    func_0x8002db4c(0x3d);
    *pcVar7 = '\x01' - *pcVar7;
    *(undefined4 *)(_DAT_800bce60 + 0x130) = 0;
  }
  uVar6 = 0;
  if ((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) {
    uVar6 = (uint)((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0);
  }
  if ((uVar6 & (*(uint *)(_DAT_800bce60 + 0x128) >> 6 ^ 1) & 1) != 0) {
    *(undefined *)(DAT_80112ddc + 0x22) = 0;
    if (*(byte *)(DAT_80112ddc + 0x1e) - 1 < 2) {
      overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
    }
    if (*(byte *)(DAT_80112ddc + 0x1e) - 3 < 2) {
      overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
    }
    overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x3e) = 0;
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x3f) = 0;
    func_0x8002db4c(0x3c);
    return 0;
  }
  *(char *)(*(int *)(DAT_80112dc0 + 0x5c) + 7) = *(char *)(DAT_80112ddc + 0x20) * '\x05' + '\x12';
  if (*(short *)(DAT_80112ddc + 0xc) == 1) {
    cVar2 = *pcVar7;
joined_r0x800d6f48:
    if (cVar2 == '\0') {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x3e) = 0xf;
      *(char *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x3f) = *(char *)(DAT_80112ddc + 0x20) + '\x10';
      goto LAB_800d6fac;
    }
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x3f) = 0xf;
    iVar4 = *(int *)(DAT_80112dc0 + 0x5c);
    cVar2 = *(char *)(DAT_80112ddc + 0x20) + '\x10';
  }
  else {
    if (*(short *)(DAT_80112ddc + 0xc) == 2) {
      cVar2 = *pcVar7;
      goto joined_r0x800d6f48;
    }
    if (*pcVar7 == '\0') {
      *(char *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x3e) =
           (char)((int)(*(byte *)(DAT_80112ddc + 0x1e) - 1) % 2) * '\a' + '\x01';
      *(char *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x3f) =
           *(char *)(DAT_80112ddc + 0x20) +
           (char)((int)(*(byte *)(DAT_80112ddc + 0x1e) - 1) % 2) * '\a' + '\x02';
      goto LAB_800d6fac;
    }
    *(char *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x3f) =
         (char)((int)(*(byte *)(DAT_80112ddc + 0x1e) - 1) % 2) * '\a' + '\x01';
    iVar4 = *(int *)(DAT_80112dc0 + 0x5c);
    cVar2 = *(char *)(DAT_80112ddc + 0x20) +
            (char)((int)(*(byte *)(DAT_80112ddc + 0x1e) - 1) % 2) * '\a' + '\x02';
  }
  *(char *)(iVar4 + 0x3e) = cVar2;
LAB_800d6fac:
  iVar4 = 10;
  do {
    puVar3 = (undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar4);
    iVar4 = iVar4 + 1;
    *puVar3 = 0;
  } while (iVar4 < 0x12);
  if (*(short *)(DAT_80112ddc + 0xc) == 1) {
    iVar4 = (*(byte *)(DAT_80112ddc + 0x8b) >> 1) + 10;
    if (iVar4 == 0xb) {
      iVar4 = 0x11;
    }
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar4) = 1;
  }
  else {
    iVar4 = 0;
    do {
      iVar5 = (*(byte *)(DAT_80112ddc + iVar4 + *(short *)(DAT_80112ddc + 0xc) * 4 + 0x84) >> 1) +
              10;
      if (iVar5 == 0xb) {
        iVar5 = 0x11;
      }
      iVar4 = iVar4 + 1;
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar5) = 1;
    } while (iVar4 < 4);
  }
  iVar4 = 0;
  if ((&DAT_8010ac5c)[*(short *)(DAT_80112ddc + 0xc)] != '\0') {
    do {
      bVar1 = *(byte *)(DAT_80112ddc +
                        (uint)*(byte *)(*(int *)(DAT_80112ddc + *(short *)(DAT_80112ddc + 0xc) * 4 +
                                                200) + iVar4) +
                        *(short *)(DAT_80112ddc + 0xc) * 0x10 + 0x24);
      if (bVar1 < 8) {
        iVar5 = (bVar1 >> 1) + 10;
        if (iVar5 == 0xb) {
          iVar5 = 0x23;
        }
        *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar5) = 1;
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < (int)(uint)(byte)(&DAT_8010ac5c)[*(short *)(DAT_80112ddc + 0xc)]);
  }
  return 1;
}



/* 800d7194 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_metadata_icon_edit_800d7194(void)

{
  byte bVar1;
  char cVar2;
  undefined *puVar3;
  byte *pbVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  iVar8 = DAT_80112ddc + *(short *)(DAT_80112ddc + 0xc) * 4 + 0x84;
  iVar7 = DAT_80112ddc + *(short *)(DAT_80112ddc + 0xc) * 0x10 + 0x24;
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    *(undefined *)(DAT_80112ddc + 0x22) = 0;
    overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
    func_0x8002db4c(0x3b);
    *(undefined4 *)(_DAT_800bce60 + 300) = 0;
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 2) != 0) {
    func_0x8002db4c(0x3d);
    if (*(byte *)(DAT_80112ddc + 0x20) < 6) {
      *(byte *)(DAT_80112ddc + 0x20) = *(byte *)(DAT_80112ddc + 0x20) + 1;
    }
    else {
      *(undefined *)(DAT_80112ddc + 0x20) = 0;
    }
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 1) != 0) {
    func_0x8002db4c(0x3d);
    cVar2 = *(char *)(DAT_80112ddc + 0x20) + -1;
    if (*(char *)(DAT_80112ddc + 0x20) == '\0') {
      cVar2 = '\x06';
    }
    *(char *)(DAT_80112ddc + 0x20) = cVar2;
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x6f) == 0)) {
    func_0x8002db4c(0x3c);
    iVar6 = 0;
    do {
      pbVar4 = (byte *)(iVar8 + iVar6);
      if ((uint)*pbVar4 == (uint)*(byte *)(DAT_80112ddc + 0x20) << 1) {
        *pbVar4 = 0xc;
      }
      iVar6 = iVar6 + 1;
    } while (iVar6 < 0xf);
    iVar6 = 0;
    if ((&DAT_8010ac5c)[*(short *)(DAT_80112ddc + 0xc)] != '\0') {
      do {
        uVar5 = (uint)*(byte *)(DAT_80112ddc + 0x20) << 1;
        if (uVar5 < 8) {
          pbVar4 = (byte *)(iVar7 + (uint)*(byte *)(*(int *)(DAT_80112ddc +
                                                             *(short *)(DAT_80112ddc + 0xc) * 4 +
                                                            200) + iVar6));
          if (*pbVar4 == uVar5) {
            *pbVar4 = 0x14;
          }
          pbVar4 = (byte *)(iVar7 + (uint)*(byte *)(*(int *)(DAT_80112ddc +
                                                             *(short *)(DAT_80112ddc + 0xc) * 4 +
                                                            200) + iVar6));
          if ((uint)*pbVar4 == (uint)*(byte *)(DAT_80112ddc + 0x20) * 2 + 1) {
            *pbVar4 = 0x14;
          }
        }
        iVar6 = iVar6 + 1;
      } while (iVar6 < (int)(uint)(byte)(&DAT_8010ac5c)[*(short *)(DAT_80112ddc + 0xc)]);
    }
    *(char *)((uint)*(byte *)(DAT_80112ddc + 0x1e) + iVar8 + -1) =
         *(char *)(DAT_80112ddc + 0x20) << 1;
    cVar2 = *(char *)(DAT_80112ddc + 0x20);
    if (((cVar2 == '\0') || (cVar2 == '\x03')) || (cVar2 == '\x04')) {
      *(undefined *)(DAT_80112ddc + 0x22) = 2;
    }
    else {
      *(undefined *)(DAT_80112ddc + 0x22) = 0;
      overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
      overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
    }
  }
  if (*(char *)(DAT_80112ddc + 0x22) == '\0') {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 9) = 0;
  }
  else {
    *(char *)(*(int *)(DAT_80112dc0 + 0x5c) + 9) = *(char *)(DAT_80112ddc + 0x20) + '\x01';
  }
  if (*(char *)(DAT_80112ddc + 0x20) == '\x06') {
    iVar7 = *(int *)(DAT_80112dc0 + 0x5c);
    cVar2 = 'D';
  }
  else {
    iVar7 = *(int *)(DAT_80112dc0 + 0x5c);
    cVar2 = *(char *)(DAT_80112ddc + 0x20) * '\x05' + '\x11';
  }
  *(char *)(iVar7 + 7) = cVar2;
  iVar7 = 10;
  do {
    puVar3 = (undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar7);
    iVar7 = iVar7 + 1;
    *puVar3 = 0;
  } while (iVar7 < 0x12);
  if (*(short *)(DAT_80112ddc + 0xc) == 1) {
    iVar7 = (*(byte *)(DAT_80112ddc + 0x8b) >> 1) + 10;
    if (iVar7 == 0xb) {
      iVar7 = 0x11;
    }
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar7) = 1;
  }
  else {
    iVar7 = 0;
    do {
      iVar8 = (*(byte *)(DAT_80112ddc + iVar7 + *(short *)(DAT_80112ddc + 0xc) * 4 + 0x84) >> 1) +
              10;
      if (iVar8 == 0xb) {
        iVar8 = 0x11;
      }
      iVar7 = iVar7 + 1;
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar8) = 1;
    } while (iVar7 < 4);
  }
  iVar7 = 0;
  if ((&DAT_8010ac5c)[*(short *)(DAT_80112ddc + 0xc)] != '\0') {
    do {
      bVar1 = *(byte *)(DAT_80112ddc +
                        (uint)*(byte *)(*(int *)(DAT_80112ddc + *(short *)(DAT_80112ddc + 0xc) * 4 +
                                                200) + iVar7) +
                        *(short *)(DAT_80112ddc + 0xc) * 0x10 + 0x24);
      if (bVar1 < 8) {
        iVar8 = (bVar1 >> 1) + 10;
        if (iVar8 == 0xb) {
          iVar8 = 0x11;
        }
        *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar8) = 1;
      }
      iVar7 = iVar7 + 1;
    } while (iVar7 < (int)(uint)(byte)(&DAT_8010ac5c)[*(short *)(DAT_80112ddc + 0xc)]);
  }
  return;
}



/* 800d719c */
/* unresolved. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800d719c(void)

{
  byte bVar1;
  char cVar2;
  undefined *puVar3;
  byte *pbVar4;
  uint uVar5;
  int iVar6;
  int in_t0;
  int iVar7;
  int iVar8;
  
  iVar8 = in_t0 + *(short *)(in_t0 + 0xc) * 4 + 0x84;
  iVar7 = in_t0 + *(short *)(in_t0 + 0xc) * 0x10 + 0x24;
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    *(undefined *)(in_t0 + 0x22) = 0;
    overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
    overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
    func_0x8002db4c(0x3b);
    *(undefined4 *)(_DAT_800bce60 + 300) = 0;
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 2) != 0) {
    func_0x8002db4c(0x3d);
    if (*(byte *)(DAT_80112ddc + 0x20) < 6) {
      *(byte *)(DAT_80112ddc + 0x20) = *(byte *)(DAT_80112ddc + 0x20) + 1;
    }
    else {
      *(undefined *)(DAT_80112ddc + 0x20) = 0;
    }
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 1) != 0) {
    func_0x8002db4c(0x3d);
    cVar2 = *(char *)(DAT_80112ddc + 0x20) + -1;
    if (*(char *)(DAT_80112ddc + 0x20) == '\0') {
      cVar2 = '\x06';
    }
    *(char *)(DAT_80112ddc + 0x20) = cVar2;
  }
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x6f) == 0)) {
    func_0x8002db4c(0x3c);
    iVar6 = 0;
    do {
      pbVar4 = (byte *)(iVar8 + iVar6);
      if ((uint)*pbVar4 == (uint)*(byte *)(DAT_80112ddc + 0x20) << 1) {
        *pbVar4 = 0xc;
      }
      iVar6 = iVar6 + 1;
    } while (iVar6 < 0xf);
    iVar6 = 0;
    if ((&DAT_8010ac5c)[*(short *)(DAT_80112ddc + 0xc)] != '\0') {
      do {
        uVar5 = (uint)*(byte *)(DAT_80112ddc + 0x20) << 1;
        if (uVar5 < 8) {
          pbVar4 = (byte *)(iVar7 + (uint)*(byte *)(*(int *)(DAT_80112ddc +
                                                             *(short *)(DAT_80112ddc + 0xc) * 4 +
                                                            200) + iVar6));
          if (*pbVar4 == uVar5) {
            *pbVar4 = 0x14;
          }
          pbVar4 = (byte *)(iVar7 + (uint)*(byte *)(*(int *)(DAT_80112ddc +
                                                             *(short *)(DAT_80112ddc + 0xc) * 4 +
                                                            200) + iVar6));
          if ((uint)*pbVar4 == (uint)*(byte *)(DAT_80112ddc + 0x20) * 2 + 1) {
            *pbVar4 = 0x14;
          }
        }
        iVar6 = iVar6 + 1;
      } while (iVar6 < (int)(uint)(byte)(&DAT_8010ac5c)[*(short *)(DAT_80112ddc + 0xc)]);
    }
    *(char *)((uint)*(byte *)(DAT_80112ddc + 0x1e) + iVar8 + -1) =
         *(char *)(DAT_80112ddc + 0x20) << 1;
    cVar2 = *(char *)(DAT_80112ddc + 0x20);
    if (((cVar2 == '\0') || (cVar2 == '\x03')) || (cVar2 == '\x04')) {
      *(undefined *)(DAT_80112ddc + 0x22) = 2;
    }
    else {
      *(undefined *)(DAT_80112ddc + 0x22) = 0;
      overlay_2_o2_fade_set_800dee08(1,3,0xffffffff,0xffffffff);
      overlay_2_o2_fade_set_800dee08(2,3,0xffffffff,0xffffffff);
    }
  }
  if (*(char *)(DAT_80112ddc + 0x22) == '\0') {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 9) = 0;
  }
  else {
    *(char *)(*(int *)(DAT_80112dc0 + 0x5c) + 9) = *(char *)(DAT_80112ddc + 0x20) + '\x01';
  }
  if (*(char *)(DAT_80112ddc + 0x20) == '\x06') {
    iVar7 = *(int *)(DAT_80112dc0 + 0x5c);
    cVar2 = 'D';
  }
  else {
    iVar7 = *(int *)(DAT_80112dc0 + 0x5c);
    cVar2 = *(char *)(DAT_80112ddc + 0x20) * '\x05' + '\x11';
  }
  *(char *)(iVar7 + 7) = cVar2;
  iVar7 = 10;
  do {
    puVar3 = (undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar7);
    iVar7 = iVar7 + 1;
    *puVar3 = 0;
  } while (iVar7 < 0x12);
  if (*(short *)(DAT_80112ddc + 0xc) == 1) {
    iVar7 = (*(byte *)(DAT_80112ddc + 0x8b) >> 1) + 10;
    if (iVar7 == 0xb) {
      iVar7 = 0x11;
    }
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar7) = 1;
  }
  else {
    iVar7 = 0;
    do {
      iVar8 = (*(byte *)(DAT_80112ddc + iVar7 + *(short *)(DAT_80112ddc + 0xc) * 4 + 0x84) >> 1) +
              10;
      if (iVar8 == 0xb) {
        iVar8 = 0x11;
      }
      iVar7 = iVar7 + 1;
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar8) = 1;
    } while (iVar7 < 4);
  }
  iVar7 = 0;
  if ((&DAT_8010ac5c)[*(short *)(DAT_80112ddc + 0xc)] != '\0') {
    do {
      bVar1 = *(byte *)(DAT_80112ddc +
                        (uint)*(byte *)(*(int *)(DAT_80112ddc + *(short *)(DAT_80112ddc + 0xc) * 4 +
                                                200) + iVar7) +
                        *(short *)(DAT_80112ddc + 0xc) * 0x10 + 0x24);
      if (bVar1 < 8) {
        iVar8 = (bVar1 >> 1) + 10;
        if (iVar8 == 0xb) {
          iVar8 = 0x11;
        }
        *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + iVar8) = 1;
      }
      iVar7 = iVar7 + 1;
    } while (iVar7 < (int)(uint)(byte)(&DAT_8010ac5c)[*(short *)(DAT_80112ddc + 0xc)]);
  }
  return;
}



/* 800d7750 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_metadata_icon_input_800d7750(void)

{
  byte bVar1;
  short sVar2;
  char cVar3;
  int iVar4;
  undefined4 uVar5;
  
  sVar2 = *(short *)(DAT_80112ddc + 0xc);
  if (sVar2 == 1) {
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 2) != 0) {
      func_0x8002db4c(0x3d);
      *(undefined *)(DAT_80112ddc + 0x1e) = 0;
      *(undefined2 *)(DAT_80112ddc + 0xe) = 0;
    }
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 1) != 0) {
      func_0x8002db4c(0x3d);
      *(undefined *)(DAT_80112ddc + 0x1e) = 0;
      *(undefined2 *)(DAT_80112ddc + 0xe) = 2;
    }
    if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) ||
       ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) != 0)) goto LAB_800d7cd8;
    func_0x8002db4c(0x3c);
    overlay_2_o2_fade_set_800dee08(1,1,0,10);
    *(undefined *)(DAT_80112ddc + 0x22) = 1;
  }
  else {
    if (sVar2 < 2) {
      if (sVar2 != 0) goto LAB_800d7cd8;
      if ((*(uint *)(_DAT_800bce60 + 0x130) & 2) != 0) {
        func_0x8002db4c(0x3d);
        if (*(byte *)(DAT_80112ddc + 0x1e) < 4) {
          *(byte *)(DAT_80112ddc + 0x1e) = *(byte *)(DAT_80112ddc + 0x1e) + 1;
        }
        else {
          *(undefined *)(DAT_80112ddc + 0x1e) = 0;
          *(undefined2 *)(DAT_80112ddc + 0xe) = 0;
        }
      }
      if (*(char *)(DAT_80112ddc + 0x1e) == '\0') {
        overlay_2_o2_entry_position_800ded68(2,9,0,0);
      }
      if (*(char *)(DAT_80112ddc + 0x1e) == '\x01') {
        overlay_2_o2_entry_position_800ded68(2,9,0x28,0);
      }
      if (*(char *)(DAT_80112ddc + 0x1e) == '\x03') {
        overlay_2_o2_entry_position_800ded68(2,9,0xffffffd8,0);
      }
      if ((*(uint *)(_DAT_800bce60 + 0x130) & 1) != 0) {
        func_0x8002db4c(0x3d);
        if (*(byte *)(DAT_80112ddc + 0x1e) < 2) {
          *(undefined *)(DAT_80112ddc + 0x1e) = 0;
          *(undefined2 *)(DAT_80112ddc + 0xe) = 2;
        }
        else {
          *(byte *)(DAT_80112ddc + 0x1e) = *(byte *)(DAT_80112ddc + 0x1e) - 1;
        }
      }
      if (*(char *)(DAT_80112ddc + 0x1e) == '\0') {
        overlay_2_o2_entry_position_800ded68(2,9,0,0);
      }
      if (*(char *)(DAT_80112ddc + 0x1e) == '\x02') {
        overlay_2_o2_entry_position_800ded68(2,9,0x28,0);
      }
      if (*(char *)(DAT_80112ddc + 0x1e) == '\x04') {
        uVar5 = 9;
        goto LAB_800d7bf0;
      }
    }
    else {
      if ((sVar2 == 2) || (sVar2 != 3)) goto LAB_800d7cd8;
      if ((*(uint *)(_DAT_800bce60 + 0x130) & 2) != 0) {
        func_0x8002db4c(0x3d);
        if (*(byte *)(DAT_80112ddc + 0x1e) < 4) {
          *(byte *)(DAT_80112ddc + 0x1e) = *(byte *)(DAT_80112ddc + 0x1e) + 1;
        }
        else {
          *(undefined *)(DAT_80112ddc + 0x1e) = 0;
          *(undefined2 *)(DAT_80112ddc + 0xe) = 0;
        }
      }
      if (*(char *)(DAT_80112ddc + 0x1e) == '\0') {
        overlay_2_o2_entry_position_800ded68(2,0xb,0,0);
      }
      if (*(char *)(DAT_80112ddc + 0x1e) == '\x01') {
        overlay_2_o2_entry_position_800ded68(2,0xb,0x28,0);
      }
      if (*(char *)(DAT_80112ddc + 0x1e) == '\x03') {
        overlay_2_o2_entry_position_800ded68(2,0xb,0xffffffd8,0);
      }
      if ((*(uint *)(_DAT_800bce60 + 0x130) & 1) != 0) {
        func_0x8002db4c(0x3d);
        if (*(byte *)(DAT_80112ddc + 0x1e) < 2) {
          *(undefined *)(DAT_80112ddc + 0x1e) = 0;
          *(undefined2 *)(DAT_80112ddc + 0xe) = 2;
        }
        else {
          *(byte *)(DAT_80112ddc + 0x1e) = *(byte *)(DAT_80112ddc + 0x1e) - 1;
        }
      }
      if (*(char *)(DAT_80112ddc + 0x1e) == '\0') {
        overlay_2_o2_entry_position_800ded68(2,0xb,0,0);
      }
      if (*(char *)(DAT_80112ddc + 0x1e) == '\x02') {
        overlay_2_o2_entry_position_800ded68(2,0xb,0x28,0);
      }
      if (*(char *)(DAT_80112ddc + 0x1e) == '\x04') {
        uVar5 = 0xb;
LAB_800d7bf0:
        overlay_2_o2_entry_position_800ded68(2,uVar5,0xffffffd8,0);
      }
    }
    if (((*(uint *)(_DAT_800bce60 + 300) & 0x10) == 0) ||
       ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) != 0)) goto LAB_800d7cd8;
    func_0x8002db4c(0x3c);
    if (*(byte *)(DAT_80112ddc + 0x1e) - 1 < 2) {
      overlay_2_o2_fade_set_800dee08(1,1,0,10);
    }
    if (*(byte *)(DAT_80112ddc + 0x1e) - 3 < 2) {
      overlay_2_o2_fade_set_800dee08(2,1,0,10);
    }
    *(undefined *)(DAT_80112ddc + 0x22) = 1;
  }
  *(byte *)(DAT_80112ddc + 0x20) =
       *(byte *)(DAT_80112ddc +
                 (uint)*(byte *)(DAT_80112ddc + 0x1e) + *(short *)(DAT_80112ddc + 0xc) * 4 + 0x83)
       >> 1;
LAB_800d7cd8:
  bVar1 = *(byte *)(DAT_80112ddc +
                    (uint)*(byte *)(DAT_80112ddc + 0x1e) + *(short *)(DAT_80112ddc + 0xc) * 4 + 0x83
                   );
  if (bVar1 == 0xc) {
    iVar4 = *(int *)(DAT_80112dc0 + 0x5c);
    cVar3 = 'D';
  }
  else {
    iVar4 = *(int *)(DAT_80112dc0 + 0x5c);
    cVar3 = (bVar1 >> 1) * '\x05' + '\x11';
  }
  *(char *)(iVar4 + 7) = cVar3;
  if ((*(short *)(DAT_80112ddc + 0xc) == 1) && (*(char *)(DAT_80112ddc + 0x1e) == '\x04')) {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 8) = 1;
  }
  else {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 8) = *(undefined *)(DAT_80112ddc + 0x1e);
  }
  return;
}



/* 800d7db0 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_metadata_detail_input_800d7db0(void)

{
  char *pcVar1;
  char cVar2;
  byte bVar3;
  short sVar4;
  short sVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined uVar8;
  int iVar9;
  undefined4 uVar10;
  int *piVar11;
  int iVar12;
  int local_48;
  int local_44;
  int local_40;
  undefined local_3c;
  undefined local_3b;
  undefined local_3a;
  undefined local_39;
  undefined local_38;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  undefined local_20;
  undefined local_1f;
  undefined local_1e;
  undefined local_1d;
  undefined local_1c;
  
  sVar4 = *(short *)(DAT_80112ddc + 0xc);
  if (((((*(uint *)(_DAT_800bce60 + 300) & 0x40) != 0) &&
       ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) &&
      ((*(short *)(DAT_80112ddc + 0xe) != 2 || (DAT_80112ddc[0x1d] == '\x01')))) &&
     ((*(uint *)(DAT_80112ddc + 0x20) & 0xffff0000) == 0)) {
    func_0x8002db4c(0x3c);
    puVar6 = DAT_80112ddc;
    *(undefined4 *)(_DAT_800bce60 + 300) = 0;
    puVar6[0x1e] = 0;
    puVar7 = DAT_80112ddc;
    *(undefined2 *)(puVar6 + 0xe) = 2;
    puVar7[0x1f] = 0;
    DAT_80112ddc[0x1d] = 0;
    if (*(short *)(DAT_80112ddc + 0xc) == 0) {
      uVar10 = 9;
LAB_800d7ea0:
      overlay_2_o2_entry_position_800ded68(2,uVar10,0,0);
    }
    else if (*(short *)(DAT_80112ddc + 0xc) == 3) {
      uVar10 = 0xb;
      goto LAB_800d7ea0;
    }
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 8) = 0;
  }
  if (*(short *)(DAT_80112ddc + 0xe) < 3) {
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 2) != 0) {
      func_0x8002db4c(0x3d);
      puVar6 = DAT_80112ddc;
      sVar5 = *(short *)(DAT_80112ddc + 0xe);
      *(short *)(DAT_80112ddc + 0xe) = sVar5 + 1;
      if ((short)(sVar5 + 1) == 3) {
        if (puVar6[0x1c] == '\0') {
          if (*(short *)(puVar6 + 0xc) == 1) {
            puVar6[0x1e] = 4;
          }
          else {
            puVar6[0x1e] = 1;
          }
        }
        else {
          puVar6[0x1f] = 1;
        }
      }
    }
    if ((*(uint *)(_DAT_800bce60 + 0x130) & 1) != 0) {
      func_0x8002db4c(0x3d);
      puVar6 = DAT_80112ddc;
      if (*(short *)(DAT_80112ddc + 0xe) < 1) {
        pcVar1 = DAT_80112ddc + 0x1c;
        *(undefined2 *)(DAT_80112ddc + 0xe) = 3;
        if (*pcVar1 == '\0') {
          puVar6[0x1e] = 4;
        }
        else if ((*pcVar1 == '\x01') &&
                (puVar6[0x1f] = (&DAT_8010ac5c)[*(short *)(puVar6 + 0xc)],
                *(short *)(DAT_80112ddc + 0xc) == 3)) {
          overlay_2_o2_fade_set_800dee08(5,3,0xffffffff,0xffffffff);
          overlay_2_o2_fade_set_800dee08(7,1,0,10);
        }
      }
      else {
        *(short *)(DAT_80112ddc + 0xe) = *(short *)(DAT_80112ddc + 0xe) + -1;
      }
    }
    if ((*(short *)(DAT_80112ddc + 0xe) == 2) && (DAT_80112ddc[0x1d] == '\x01')) {
      if ((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) {
        if (((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) != 0) ||
           ((*(uint *)(_DAT_800bce60 + 0x128) & 0x40) != 0)) goto LAB_800d8128;
        func_0x8002db4c(0x3c);
        if (*(short *)(DAT_80112ddc + 0xc) == 0) {
          overlay_2_o2_dialog_preset_full_800d180c();
        }
        if (*(short *)(DAT_80112ddc + 0xc) == 1) {
          overlay_2_o2_dialog_preset_first_800d18e4();
        }
        if (*(short *)(DAT_80112ddc + 0xc) == 2) {
          overlay_2_o2_dialog_preset_second_800d19a8();
        }
        if (*(short *)(DAT_80112ddc + 0xc) == 3) {
          overlay_2_o2_dialog_preset_third_800d1a3c();
        }
      }
    }
    else {
LAB_800d8128:
      if ((((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) &&
          ((*(uint *)(_DAT_800bce60 + 0x128) & 0x2f) == 0)) && (*(short *)(DAT_80112ddc + 0xe) == 2)
         ) {
        func_0x8002db4c(0x3c);
        overlay_2_o2_campaign_presets_apply_800d1f54();
        if ((sVar4 == 0) || (sVar4 == 2)) {
          overlay_2_o2_entry_enter_800debb8(0,1);
          *DAT_80112ddc = 0;
        }
        if ((sVar4 == 1) || (sVar4 == 3)) {
          overlay_2_o2_group_set_800dedf0(2,8);
          *DAT_80112ddc = 2;
        }
        DAT_80112ddc[1] = 0;
        *(undefined4 *)(DAT_80112ddc + 0x10) = 0;
      }
    }
  }
  else {
    if (DAT_80112ddc[0x1c] == '\0') {
      cVar2 = DAT_80112ddc[0x22];
      if (cVar2 == '\0') {
        overlay_2_o2_metadata_icon_input_800d7750();
      }
      else if (cVar2 == '\x01') {
        overlay_2_o2_metadata_icon_edit_800d7194();
      }
      else if (cVar2 == '\x02') {
        overlay_2_o2_metadata_icon_option_800d6b3c();
      }
      goto LAB_800d8458;
    }
    cVar2 = DAT_80112ddc[0x23];
    if (cVar2 == '\0') {
      overlay_2_o2_metadata_label_input_800d65bc();
    }
    else if (cVar2 == '\x01') {
      overlay_2_o2_metadata_label_edit_800d60fc();
    }
    else if (cVar2 == '\x02') {
      overlay_2_o2_metadata_unlock_input_800d5d64();
    }
    bVar3 = DAT_80112ddc[0x23];
    if (bVar3 == 1) {
      iVar12 = (byte)DAT_80112ddc[0x21] + 0x30;
    }
    else if (bVar3 < 2) {
      if (bVar3 == 0) {
LAB_800d82ec:
        iVar12 = (byte)DAT_80112ddc
                       [(uint)*(byte *)((uint)(byte)DAT_80112ddc[0x1f] +
                                        *(int *)(DAT_80112ddc +
                                                *(short *)(DAT_80112ddc + 0xc) * 4 + 200) + -1) +
                        *(short *)(DAT_80112ddc + 0xc) * 0x10 + 0x24] + 0x30;
      }
      else {
        iVar12 = 0x30;
      }
    }
    else {
      if (bVar3 == 2) goto LAB_800d82ec;
      iVar12 = 0x30;
    }
    if (DAT_80112ddc[0x23] == '\x02') {
      if ((iVar12 == 0x3e) && (iVar12 = 0x58, (*(uint *)(_DAT_800bce60 + 0x124) & 0x10) != 0)) {
        iVar12 = 0x5d;
      }
      if ((iVar12 == 0x3f) && (iVar12 = 0x58, (*(uint *)(_DAT_800bce60 + 0x124) & 0x10) != 0)) {
        iVar12 = 0x5d;
      }
      if ((iVar12 == 0x43) && (iVar12 = 0x59, (*(uint *)(_DAT_800bce60 + 0x124) & 0x10) != 0)) {
        iVar12 = 0x5e;
      }
    }
    else {
      if ((iVar12 == 0x3e) && (DAT_80112ddc[0xb5] == '\x01')) {
        iVar12 = 0x5b;
      }
      if ((iVar12 == 0x3f) && (DAT_80112ddc[0xb5] == '\x01')) {
        iVar12 = 0x5c;
      }
      if ((iVar12 == 0x43) && (DAT_80112ddc[0xb4] == '\x01')) {
        iVar12 = 0x5a;
      }
    }
    *(char *)(*(int *)(DAT_80112dc0 + 0x5c) + 7) = (char)iVar12;
  }
LAB_800d8458:
  if (((*(uint *)(_DAT_800bce60 + 300) & 0x20) != 0) &&
     ((*(uint *)(_DAT_800bce60 + 0x128) & 0x5f) == 0)) {
    func_0x8002db4c(0x3b);
    overlay_2_o2_entry_enter_800debb8(0,1);
    *DAT_80112ddc = 0;
    DAT_80112ddc[1] = 0;
    iVar12 = _DAT_800bce60;
    *(undefined4 *)(DAT_80112ddc + 0x10) = 0;
    *(undefined4 *)(iVar12 + 300) = 0;
  }
  if (DAT_80112ddc[0x1c] == '\x01') {
    local_3c = 0;
    local_3b = 0;
    local_3a = 0;
    local_39 = 0;
    local_38 = 0;
    iVar12 = 0;
    if ((&DAT_8010ac5c)[*(short *)(DAT_80112ddc + 0xc)] != '\0') {
      do {
        piVar11 = (int *)(*(int *)(DAT_80112ddc + *(short *)(DAT_80112ddc + 0xc) * 4 + 0xb8) +
                         iVar12 * 0x10);
        if ((*piVar11 == 0) || (iVar9 = overlay_2_o2_fade_state_800dee84(), iVar9 == 2)) {
          local_48 = piVar11[1];
          local_44 = piVar11[2];
          local_40 = piVar11[3];
          uVar10 = overlay_2_o2_polyline3_double_800f6fb0(&local_48,*(undefined4 *)(DAT_80112ddc + 8),
                                *(int *)(DAT_80112dc4 + 8) + 4);
          *(undefined4 *)(DAT_80112ddc + 8) = uVar10;
        }
        iVar12 = iVar12 + 1;
      } while (iVar12 < (int)(uint)(byte)(&DAT_8010ac5c)[*(short *)(DAT_80112ddc + 0xc)]);
    }
    if (*(short *)(DAT_80112ddc + 0xc) == 3) {
      iVar12 = 0;
      piVar11 = &DAT_8010ac20;
      local_20 = 0;
      local_1f = 0;
      local_1e = 0;
      local_1d = 0;
      local_1c = 0;
      do {
        if ((*piVar11 == 0) || (iVar9 = overlay_2_o2_fade_state_800dee84(), iVar9 == 2)) {
          local_30 = piVar11[1];
          local_2c = piVar11[2];
          local_28 = piVar11[3];
          local_24 = piVar11[4];
          uVar10 = overlay_2_o2_polyline4_double_800f711c(&local_30,*(undefined4 *)(DAT_80112ddc + 8),
                                *(int *)(DAT_80112dc4 + 8) + 4);
          *(undefined4 *)(DAT_80112ddc + 8) = uVar10;
        }
        iVar12 = iVar12 + 1;
        piVar11 = piVar11 + 5;
      } while (iVar12 < 3);
    }
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 8) != 0) {
    if ((*(short *)(DAT_80112ddc + 0xe) < 3) && (*(int *)(DAT_80112ddc + 0xc) != 0x10002)) {
      func_0x8002db4c(0x3d);
    }
    if (*(short *)(DAT_80112ddc + 0xe) == 0) {
      *(undefined4 *)(DAT_80112ddc + 0x10) = 0;
      overlay_2_o2_entry_reset_800deca8(2,2);
      overlay_2_o2_entry_reset_800deca8(2,3);
      overlay_2_o2_group_set_800dedf0(2,0xc);
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 7) = 0;
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x14) = 0;
    }
    if (*(short *)(DAT_80112ddc + 0xe) == 1) {
      overlay_2_o2_metadata_layout_toggle_800d5bd4();
    }
    if (*(short *)(DAT_80112ddc + 0xe) == 2) {
      DAT_80112ddc[0x1d] = '\x01' - DAT_80112ddc[0x1d];
    }
  }
  if ((*(uint *)(_DAT_800bce60 + 0x130) & 4) == 0) {
LAB_800d88bc:
    if (*(short *)(DAT_80112ddc + 0xe) != 2) goto LAB_800d88d8;
  }
  else {
    if ((*(short *)(DAT_80112ddc + 0xe) < 3) && (*(int *)(DAT_80112ddc + 0xc) != 0x10002)) {
      func_0x8002db4c(0x3d);
    }
    if (*(short *)(DAT_80112ddc + 0xe) == 0) {
      *(undefined4 *)(DAT_80112ddc + 0x10) = 0;
      overlay_2_o2_entry_reset_800deca8(2,2);
      overlay_2_o2_entry_reset_800deca8(2,3);
      overlay_2_o2_group_set_800dedf0(2,0xc);
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 7) = 0;
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x14) = 0;
    }
    if (*(short *)(DAT_80112ddc + 0xe) == 1) {
      overlay_2_o2_metadata_layout_toggle_800d5bd4();
    }
    if (*(short *)(DAT_80112ddc + 0xe) == 2) {
      DAT_80112ddc[0x1d] = '\x01' - DAT_80112ddc[0x1d];
      goto LAB_800d88bc;
    }
LAB_800d88d8:
    DAT_80112ddc[0x1d] = 0;
  }
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = DAT_80112ddc[0xe];
  if (*(short *)(DAT_80112ddc + 0xc) == 2) {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x3b) = 1;
  }
  else {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x3b) = 0;
  }
  if (*(short *)(DAT_80112ddc + 0xe) == 0) {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 2) = 0;
  }
  else {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 2) = 1;
  }
  if (DAT_80112ddc[0x1c] == '\0') {
    if (*(short *)(DAT_80112ddc + 0xe) != 1) {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 3) = 0;
      goto LAB_800d89f4;
    }
    iVar12 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar8 = 2;
  }
  else {
    iVar12 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar8 = 1;
  }
  *(undefined *)(iVar12 + 3) = uVar8;
LAB_800d89f4:
  if (DAT_80112ddc[0x1c] == '\x01') {
    if (*(short *)(DAT_80112ddc + 0xe) == 1) {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 4) = 2;
    }
    else {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 4) = 0;
    }
  }
  else {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 4) = 1;
  }
  if (DAT_80112ddc[0x1d] == '\0') {
    if (*(short *)(DAT_80112ddc + 0xe) == 2) {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 5) = 2;
    }
    else {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 5) = 0;
    }
  }
  else {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 5) = 1;
  }
  if (DAT_80112ddc[0x1d] == '\x01') {
    if (*(short *)(DAT_80112ddc + 0xe) == 2) {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 6) = 2;
    }
    else {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 6) = 0;
    }
  }
  else {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 6) = 1;
  }
  *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x15) = 0;
  if (*(short *)(DAT_80112ddc + 0xe) == 0) {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 0x15) = 0xb;
  }
  if (*(short *)(DAT_80112ddc + 0xe) == 1) {
    if (DAT_80112ddc[0x1c] == '\0') {
      iVar12 = *(int *)(DAT_80112dc0 + 0x5c);
      uVar8 = 0xc;
    }
    else {
      iVar12 = *(int *)(DAT_80112dc0 + 0x5c);
      uVar8 = 0xd;
    }
    *(undefined *)(iVar12 + 0x15) = uVar8;
  }
  if (*(short *)(DAT_80112ddc + 0xe) == 2) {
    if (DAT_80112ddc[0x1d] == '\0') {
      if ((*(uint *)(_DAT_800bce60 + 0x124) & 0x10) == 0) {
        iVar12 = *(int *)(DAT_80112dc0 + 0x5c);
        uVar8 = 9;
      }
      else {
        iVar12 = *(int *)(DAT_80112dc0 + 0x5c);
        uVar8 = 10;
      }
    }
    else {
      iVar12 = *(int *)(DAT_80112dc0 + 0x5c);
      uVar8 = 0x10;
    }
    *(undefined *)(iVar12 + 0x15) = uVar8;
  }
  if (*(short *)(DAT_80112ddc + 0xe) < 3) {
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 7) = 0;
  }
  return;
}



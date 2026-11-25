/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800cdefc */
/* reviewed listing. Reset the cursor and zero all 1,100 character cells. */


void overlay_4_terminal_clear_800cdefc(void)

{
  undefined4 *puVar1;
  uint uVar2;
  
  puVar1 = DAT_800d1544;
  *(undefined *)((int)DAT_800d1544 + 0x451) = 0;
  *(undefined *)(puVar1 + 0x114) = 0;
  uVar2 = 0;
  puVar1 = DAT_800d1544;
  do {
    puVar1 = puVar1 + 1;
    *puVar1 = 0;
    uVar2 = uVar2 + 1;
  } while (uVar2 < 0x113);
  return;
}



/* 800cdf38 */
/* reviewed listing. Scroll up one row by copying 24 rows forward and clearing the last 44 cells. */


void overlay_4_terminal_scroll_up_800cdf38(void)

{
  undefined4 uVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  uVar2 = 0;
  puVar3 = (undefined4 *)(DAT_800d1544 + 4);
  puVar4 = (undefined4 *)(DAT_800d1544 + 0x30);
  do {
    uVar1 = *puVar4;
    puVar4 = puVar4 + 1;
    uVar2 = uVar2 + 1;
    *puVar3 = uVar1;
    puVar3 = puVar3 + 1;
  } while (uVar2 < 0x108);
  uVar2 = 0;
  do {
    *puVar3 = 0;
    uVar2 = uVar2 + 1;
    puVar3 = puVar3 + 1;
  } while (uVar2 < 0xb);
  return;
}



/* 800cdf88 */
/* reviewed listing. Start a new line at column zero, scrolling if already on row 24. */


void overlay_4_terminal_newline_800cdf88(void)

{
  *(undefined *)(DAT_800d1544 + 0x450) = 0;
  if (*(byte *)(DAT_800d1544 + 0x451) < 0x18) {
    *(byte *)(DAT_800d1544 + 0x451) = *(byte *)(DAT_800d1544 + 0x451) + 1;
  }
  else {
    overlay_4_terminal_scroll_up_800cdf38();
  }
  return;
}



/* 800cdf90 */
/* reviewed listing. Interior entry eight bytes into the newline routine. Continues using incoming v0/v1 register values. */


void overlay_4_terminal_newline_tail_800cdf90(void)

{
  byte bVar1;
  int in_v0;
  int in_v1;
  
  *(undefined *)(in_v1 + 0x450) = 0;
  bVar1 = *(byte *)(*(int *)(in_v0 + 0x1544) + 0x451);
  if (bVar1 < 0x18) {
    *(byte *)(*(int *)(in_v0 + 0x1544) + 0x451) = bVar1 + 1;
  }
  else {
    overlay_4_terminal_scroll_up_800cdf38();
  }
  return;
}



/* 800cdfdc */
/* reviewed listing. Carriage return. Reset the column and preserve the row. */


void overlay_4_terminal_carriage_return_800cdfdc(void)

{
  *(undefined *)(DAT_800d1544 + 0x450) = 0;
  return;
}



/* 800cdfec */
/* reviewed listing. Move left one cell, wrapping to the previous row and clamping at the origin. */


void overlay_4_terminal_move_left_800cdfec(void)

{
  if (*(char *)(DAT_800d1544 + 0x450) != '\0') {
    *(char *)(DAT_800d1544 + 0x450) = *(char *)(DAT_800d1544 + 0x450) + -1;
    return;
  }
  *(undefined *)(DAT_800d1544 + 0x450) = 0x2b;
  if (*(char *)(DAT_800d1544 + 0x451) == '\0') {
    *(undefined *)(DAT_800d1544 + 0x450) = 0;
    return;
  }
  *(char *)(DAT_800d1544 + 0x451) = *(char *)(DAT_800d1544 + 0x451) + -1;
  return;
}



/* 800ce040 */
/* reviewed listing. Destructive backspace. Move left, print a space and move left again. */


void overlay_4_terminal_backspace_800ce040(void)

{
  overlay_4_terminal_move_left_800cdfec();
  overlay_4_terminal_emit_byte_800ce154(0x20);
  overlay_4_terminal_move_left_800cdfec();
  return;
}



/* 800ce070 */
/* reviewed listing. Set cursor position, clamping column to 0..43 and row to 0..24. */


void overlay_4_terminal_set_cursor_800ce070(int param_1,int param_2)

{
  undefined uVar1;
  int iVar2;
  undefined uVar3;
  
  iVar2 = param_1;
  if (param_1 < 0) {
    iVar2 = 0;
  }
  uVar1 = (undefined)iVar2;
  if (0x2b < param_1) {
    uVar1 = 0x2b;
  }
  iVar2 = param_2;
  if (param_2 < 0) {
    iVar2 = 0;
  }
  uVar3 = (undefined)iVar2;
  if (0x18 < param_2) {
    uVar3 = 0x18;
  }
  *(undefined *)(DAT_800d1544 + 0x450) = uVar1;
  *(undefined *)(DAT_800d1544 + 0x451) = uVar3;
  return;
}



/* 800ce0c0 */
/* reviewed listing. Dispatch terminal controls 1/2 (cursor mode), 8 (backspace), 10 (newline) and 13 (carriage return). */


void overlay_4_terminal_control_800ce0c0(undefined4 param_1)

{
  undefined uVar1;
  
  switch(param_1) {
  case 1:
    uVar1 = 1;
    goto LAB_800ce140;
  case 2:
    uVar1 = 2;
LAB_800ce140:
    *(undefined *)(DAT_800d1544 + 0x452) = uVar1;
    break;
  case 8:
    overlay_4_terminal_backspace_800ce040();
    break;
  case 10:
    overlay_4_terminal_newline_800cdf88();
    break;
  case 0xd:
    overlay_4_terminal_carriage_return_800cdfdc();
  }
  return;
}



/* 800ce154 */
/* reviewed listing. Emit one byte, dispatch controls, wrap printable output and call the resident helper with 0x3F for nonzero input. */


void overlay_4_terminal_emit_byte_800ce154(int param_1)

{
  byte bVar1;
  
  if (param_1 < 0x20) {
    overlay_4_terminal_control_800ce0c0();
    if (param_1 == 0) {
      return;
    }
  }
  else {
    *(char *)(DAT_800d1544 +
              (uint)*(byte *)(DAT_800d1544 + 0x451) * 0x2c + (uint)*(byte *)(DAT_800d1544 + 0x450) +
             4) = (char)param_1;
    bVar1 = *(char *)(DAT_800d1544 + 0x450) + 1;
    *(byte *)(DAT_800d1544 + 0x450) = bVar1;
    if (0x2b < bVar1) {
      overlay_4_terminal_newline_800cdf88();
    }
    *(undefined *)(DAT_800d1544 + 0x453) = 0;
  }
  func_0x8002dbe0(0x3f);
  return;
}



/* 800ce218 */
/* reviewed listing. Write a NUL-terminated byte string to the grid, interpreting embedded controls and wrapping lines. */


void overlay_4_terminal_write_string_800ce218(byte *param_1)

{
  byte *pbVar1;
  byte bVar2;
  
  bVar2 = *param_1;
  pbVar1 = param_1 + 1;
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
  return;
}



/* 800ce2e4 */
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
    func_0x800add88(&local_110,s__especial_data_800cd694);
  }
  if (param_1 - 10 < 0x49) {
    func_0x800add88(&local_110,s__special_data_800cd6a4);
  }
  if (param_1 - 0x53 < 0x15) {
    func_0x800add88(&local_110,s__parameter_800cd6b4);
  }
  if (0x67 < (int)param_1) {
    func_0x800add88(&local_110,s__subsystem_800cd6c0);
  }
  func_0x800add88(&local_110,s__purged_800cd6cc);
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



/* 800ce498 */
/* reviewed listing. Print the indexed byte from the shared table at offset 0x948 if printable and reset the cursor animation counter. */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_4_terminal_emit_indexed_byte_800ce498(int param_1)

{
  byte bVar1;
  
  bVar1 = *(byte *)(_DAT_800bce60 + (uint)*(byte *)(param_1 + 3) + 0x948);
  if ((bVar1 != 0) && (0x1f < bVar1)) {
    *(byte *)(DAT_800d1544 +
              (uint)*(byte *)(DAT_800d1544 + 0x451) * 0x2c + (uint)*(byte *)(DAT_800d1544 + 0x450) +
             4) = bVar1;
    bVar1 = *(char *)(DAT_800d1544 + 0x450) + 1;
    *(byte *)(DAT_800d1544 + 0x450) = bVar1;
    if (0x2b < bVar1) {
      overlay_4_terminal_newline_800cdf88();
    }
    *(undefined *)(DAT_800d1544 + 0x453) = 0;
    func_0x8002dbe0(0x3f);
  }
  return;
}



/* 800ce4a0 */
/* reviewed listing. Interior entry eight bytes into the indexed-character routine. Requires the shared table base in v0. */


void overlay_4_terminal_emit_indexed_byte_tail_800ce4a0(int param_1)

{
  byte bVar1;
  int in_v0;
  
  bVar1 = *(byte *)(in_v0 + (uint)*(byte *)(param_1 + 3) + 0x948);
  if ((bVar1 != 0) && (0x1f < bVar1)) {
    *(byte *)(DAT_800d1544 +
              (uint)*(byte *)(DAT_800d1544 + 0x451) * 0x2c + (uint)*(byte *)(DAT_800d1544 + 0x450) +
             4) = bVar1;
    bVar1 = *(char *)(DAT_800d1544 + 0x450) + 1;
    *(byte *)(DAT_800d1544 + 0x450) = bVar1;
    if (0x2b < bVar1) {
      overlay_4_terminal_newline_800cdf88();
    }
    *(undefined *)(DAT_800d1544 + 0x453) = 0;
    func_0x8002dbe0(0x3f);
  }
  return;
}



/* 800ce554 */
/* reviewed listing. Draw the 44 by 25 grid with 6 by 16 glyphs and an optional blinking or cycling cursor. */


uint * overlay_4_terminal_draw_800ce554(uint *param_1,uint *param_2,int param_3,int param_4,uint param_5)

{
  byte bVar1;
  byte bVar2;
  uint uVar3;
  uint *puVar4;
  undefined2 *puVar5;
  int iVar6;
  byte *pbVar7;
  int iVar8;
  int local_28 [4];
  
  pbVar7 = (byte *)(DAT_800d1544 + 4);
  iVar8 = param_4;
  do {
    puVar5 = (undefined2 *)((int)param_2 + 10);
    puVar4 = param_2;
    iVar6 = param_3;
    do {
      bVar1 = *pbVar7;
      pbVar7 = pbVar7 + 1;
      param_2 = puVar4;
      if (0x20 < bVar1) {
        uVar3 = bVar1 - 0x20;
        *(uint *)(puVar5 + -3) = param_5 | 0x66000000;
        *(uint *)(puVar5 + 1) = (uVar3 & 0xf) << 3 | ((int)uVar3 >> 4) << 0xc | 0x18580000;
        *(undefined4 *)(puVar5 + 3) = 0x100006;
        puVar5[-1] = (short)iVar6;
        *puVar5 = (short)iVar8;
        puVar5 = puVar5 + 10;
        *puVar4 = *param_1 | 0x4000000;
        param_2 = puVar4 + 5;
        *param_1 = (uint)puVar4 & 0xffffff;
      }
      iVar6 = iVar6 + 6;
      puVar4 = param_2;
    } while (iVar6 < param_3 + 0x108);
    iVar8 = iVar8 + 0x10;
  } while (iVar8 < param_4 + 400);
  *(char *)(DAT_800d1544 + 0x453) = *(char *)(DAT_800d1544 + 0x453) + '\x01';
  if (*(char *)(DAT_800d1544 + 0x452) != '\0') {
    local_28[0] = DAT_800cd6d4;
    local_28[1] = DAT_800cd6d8;
    local_28[2] = DAT_800cd6dc;
    local_28[3] = DAT_800cd6e0;
    if (*(char *)(DAT_800d1544 + 0x452) == '\x01') {
      iVar8 = 0x7f;
      if ((*(byte *)(DAT_800d1544 + 0x453) & 0x10) != 0) {
        iVar8 = 0x20;
      }
    }
    else {
      iVar8 = 0x20;
      if (*(char *)(DAT_800d1544 + 0x452) == '\x02') {
        iVar8 = *(int *)((int)local_28 + (*(byte *)(DAT_800d1544 + 0x453) >> 1 & 0xc));
      }
    }
    uVar3 = iVar8 - 0x20;
    bVar1 = *(byte *)(DAT_800d1544 + 0x451);
    bVar2 = *(byte *)(DAT_800d1544 + 0x450);
    if (uVar3 != 0) {
      param_2[1] = param_5 | 0x66000000;
      param_2[3] = (uVar3 & 0xf) << 3 | ((int)uVar3 >> 4) << 0xc | 0x18580000;
      *(ushort *)(param_2 + 2) = (short)param_3 + (ushort)bVar2 * 6;
      *(ushort *)((int)param_2 + 10) = (short)param_4 + (ushort)bVar1 * 0x10;
      param_2[4] = 0x100006;
      *param_2 = *param_1 | 0x4000000;
      puVar4 = param_2 + 5;
      *param_1 = (uint)param_2 & 0xffffff;
    }
  }
  *(undefined *)((int)puVar4 + 3) = 1;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
  puVar4[1] = 0xe1000006;
                    /* Probable PsyQ macro: addPrim(). */
  *puVar4 = *puVar4 & 0xff000000 | *param_1 & 0xffffff;
  *param_1 = *param_1 & 0xff000000 | (uint)puVar4 & 0xffffff;
  return puVar4 + 2;
}



/* 800ce808 */
/* reviewed listing. Interpret timed four-byte script records. Emit characters, strings or up to two purge messages per invocation of opcode 4; opcode zero reports completion. */


undefined4 overlay_4_terminal_script_step_800ce808(int param_1,int param_2)

{
  short sVar1;
  int iVar2;
  char cVar3;
  char *pcVar4;
  
  sVar1 = *(short *)(DAT_800d1544 + 0x460);
  if ((*(short *)(DAT_800d1544 + 0x460) != 0) &&
     (*(short *)(DAT_800d1544 + 0x460) = sVar1 + -1, sVar1 != 1)) {
    return 0;
  }
  pcVar4 = (char *)(param_1 + *(short *)(DAT_800d1544 + 0x462) * 4);
  cVar3 = *pcVar4;
  switch(cVar3) {
  case '\0':
    return 1;
  case '\x01':
    overlay_4_terminal_emit_byte_800ce154(pcVar4[2]);
    break;
  case '\x02':
    overlay_4_terminal_write_string_800ce218(*(undefined4 *)((uint)(byte)pcVar4[3] * 4 + param_2));
    break;
  case '\x03':
    overlay_4_terminal_emit_indexed_byte_800ce498(pcVar4);
    break;
  case '\x04':
    iVar2 = overlay_4_terminal_emit_purge_message_800ce2e4(DAT_800d1520);
    if (iVar2 == 0) {
      DAT_800d1520 = DAT_800d1520 + 1;
      iVar2 = overlay_4_terminal_emit_purge_message_800ce2e4();
      if (iVar2 == 0) {
        DAT_800d1520 = DAT_800d1520 + 1;
        break;
      }
    }
    pcVar4 = pcVar4 + 4;
    *(short *)(DAT_800d1544 + 0x462) = *(short *)(DAT_800d1544 + 0x462) + 1;
    break;
  case '\x05':
    func_0x8002c6a8(0,0);
    func_0x8002c8d8(&DAT_800d14f8,0,0);
    break;
  default:
    goto switchD_800ce884_caseD_6;
  }
  cVar3 = *pcVar4;
switchD_800ce884_caseD_6:
  if (cVar3 != '\x04') {
    pcVar4 = pcVar4 + 4;
    *(short *)(DAT_800d1544 + 0x462) = *(short *)(DAT_800d1544 + 0x462) + 1;
  }
  *(ushort *)(DAT_800d1544 + 0x460) = (ushort)(byte)pcVar4[1];
  return 0;
}



/* 800ce9b4 */
/* reviewed listing. Select an eight-byte rectangle by the active buffer index and pass it to the resident MoveImage routine at 0x800A8500 with destination (704,0). */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_4_terminal_copy_vram_rect_800ce9b4(void)

{
  func_0x800a8500(*(int *)(_DAT_800bce60 + 4) * 8 + -0x7ff2eafc,0x2c0,0);
  return;
}



/* 800ce9f4 */
/* reviewed listing. Build transition primitives, including five textured strips, and switch the overlay to state 2 when their width collapses. */


uint * overlay_4_terminal_draw_transition_800ce9f4(uint *param_1,uint *param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint *puVar5;
  int iVar6;
  uint *puVar7;
  uint uVar8;
  uint uVar9;
  uint *puVar10;
  uint uVar11;
  
  uVar11 = 0x20;
  if (DAT_800d1528 < 0xb) {
    iVar1 = func_0x800a60f8((DAT_800d1528 << 10) / 10);
    iVar1 = iVar1 * 0xf0;
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0xfff;
    }
    iVar1 = 0xf0 - (iVar1 >> 0xc);
    uVar2 = DAT_800d1528 * 0x80808 + 0x808080;
  }
  else {
    iVar1 = 1;
    uVar11 = (DAT_800d1528 + -10) * -2 + 0x20;
    if ((int)uVar11 < 2) {
      uVar11 = 1;
      *DAT_800d1544 = 2;
    }
    uVar2 = 0xd8d8d8;
  }
  if (1 < iVar1) {
    puVar5 = param_2 + 0xb;
    uVar8 = uVar11 * -5 + 0xa0;
    param_2[1] = 0x4ea0a0a0;
    uVar3 = (0xf0 - iVar1) * 0x10000;
    uVar9 = uVar8 | uVar3;
    uVar4 = uVar11 * 5 + 0x9f;
    param_2[3] = uVar4 | uVar3;
    uVar3 = (iVar1 + 0xef) * 0x10000;
    uVar8 = uVar8 | uVar3;
    param_2[2] = uVar9;
    param_2[4] = uVar4 | uVar3;
    param_2[5] = uVar8;
    param_2[6] = 0x55555555;
    *param_2 = *param_1 | 0x6000000;
    *param_1 = (uint)param_2 & 0xffffff;
    param_2[10] = uVar8;
    param_2[8] = 0x42a0a0a0;
    param_2[9] = uVar9;
    param_2[7] = *param_1 | 0x3000000;
    *param_1 = (uint)(param_2 + 7) & 0xffffff;
    func_0x800ac7f8(puVar5,0,1,0x120,0);
                    /* Probable PsyQ macro: addPrim(). */
    param_2[0xb] = param_2[0xb] & 0xff000000 | *param_1 & 0xffffff;
    param_2 = param_2 + 0xe;
    *param_1 = *param_1 & 0xff000000 | (uint)puVar5 & 0xffffff;
  }
  iVar6 = 0;
  uVar4 = (0xf0 - iVar1) * 0x10000;
  uVar3 = (iVar1 + 0xef) * 0x10000;
  puVar7 = &DAT_800d1530;
  puVar5 = param_2 + 8;
  do {
    puVar10 = param_2;
    puVar5[-7] = uVar2 | 0x2c000000;
    puVar5[-5] = 0;
    uVar8 = *puVar7;
    puVar5[-1] = 0xf000;
    puVar5[1] = 0xf040;
    puVar5[-3] = uVar8 | 0x40;
    if ((int)uVar11 < 2) {
      uVar11 = (uint)(iVar6 == 2);
    }
    iVar1 = iVar6 * uVar11;
    puVar7 = puVar7 + 1;
    iVar6 = iVar6 + 1;
    uVar9 = iVar1 * 2 - (uVar11 * 5 + -0xa0);
    uVar8 = uVar9 + uVar11 * 2;
    puVar5[-6] = uVar9 | uVar4;
    puVar5[-4] = uVar8 | uVar4;
    puVar5[-2] = uVar9 | uVar3;
    *puVar5 = uVar8 | uVar3;
    puVar5 = puVar5 + 10;
    *puVar10 = *param_1 | 0x9000000;
    *param_1 = (uint)puVar10 & 0xffffff;
    param_2 = puVar10 + 10;
  } while (iVar6 < 5);
  puVar10[0xb] = 0x62000000;
  puVar10[0xc] = 0;
  puVar10[0xd] = 0x1e00140;
  *param_2 = *param_1 | 0x3000000;
  *param_1 = (uint)param_2 & 0xffffff;
  func_0x800ac7f8(puVar10 + 0xe,0,1,0x100,0);
                    /* Probable PsyQ macro: addPrim(). */
  puVar10[0xe] = puVar10[0xe] & 0xff000000 | *param_1 & 0xffffff;
  *param_1 = *param_1 & 0xff000000 | (uint)(puVar10 + 0xe) & 0xffffff;
  return puVar10 + 0x11;
}



/* 800ced74 */
/* reviewed listing. Allocate overlay state and paired drawing buffers, reset the terminal and initialize five texture-page descriptors. */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_4_terminal_init_800ced74(void)

{
  uint *puVar1;
  uint *puVar2;
  undefined uVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  int iVar10;
  
  puVar2 = _DAT_800bce60;
  puVar1 = _DAT_800bce48;
  _DAT_800bce48[1] = 1;
  puVar1[5] = 0;
  *puVar1 = *puVar1 | 1;
  *puVar2 = *puVar2 | 0x10000000;
  DAT_800d1544 = (undefined4 *)func_0x80027410(0x464);
  DAT_800d1548 = (undefined4 *)func_0x80027410(0xc);
  uVar6 = func_0x80027410(0x65f0);
  DAT_800d1544[0x115] = uVar6;
  uVar6 = func_0x80027410(0x65f0);
  DAT_800d1544[0x116] = uVar6;
  uVar6 = func_0x80027410(0x11c);
  *DAT_800d1548 = uVar6;
  uVar6 = func_0x80027410(0x11c);
  DAT_800d1548[1] = uVar6;
  overlay_4_terminal_clear_800cdefc();
  puVar4 = DAT_800d1544;
  *(undefined *)((int)DAT_800d1544 + 0x452) = 0;
  puVar5 = DAT_800d1544;
  *puVar4 = 0;
  *(undefined *)((int)puVar5 + 0x453) = 0;
  puVar4 = DAT_800d1544;
  *(undefined2 *)(DAT_800d1544 + 0x118) = 0;
  *(undefined2 *)((int)puVar4 + 0x462) = 0;
  func_0x800271a0(&LAB_800cf4d0);
  uVar3 = DAT_800cd700;
  puVar1 = _DAT_800bce60;
  iVar10 = 0;
  if (*(char *)(_DAT_800bce60 + 0x252) == '\0') {
    _DAT_800bce60[0x252] = DAT_800cd6fc;
    *(undefined *)(puVar1 + 0x253) = uVar3;
  }
  piVar9 = &DAT_800d1530;
  iVar8 = 0x2c0;
  DAT_800d1520 = 0;
  DAT_800d1524 = 0;
  DAT_800d1528 = 0;
  do {
    iVar7 = func_0x800ac6c8(2,1,iVar8,0);
    *piVar9 = iVar7 << 0x10;
    piVar9 = piVar9 + 1;
    iVar10 = iVar10 + 1;
    iVar8 = iVar8 + 0x40;
  } while (iVar10 < 5);
  overlay_4_terminal_copy_vram_rect_800ce9b4();
  return 0x4000000;
}



/* 800ceefc */
/* reviewed listing. Per-frame state machine. Select drawing buffers, render the terminal, run the transition and login script, and signal completion in state 11. */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint overlay_4_terminal_update_800ceefc(void)

{
  uint *puVar1;
  uint *puVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  int iVar7;
  undefined4 uVar8;
  
  iVar4 = DAT_800d1548;
  puVar3 = DAT_800d1544;
  iVar7 = _DAT_800bce60;
  _DAT_1f800004 = 0x140;
  _DAT_1f800006 = 0x1e0;
  _DAT_1f800000 = 0;
  _DAT_1f800002 = 0;
  puVar5 = (undefined4 *)(DAT_800d1548 + *(int *)(_DAT_800bce60 + 4) * 4);
  DAT_800d1544[0x117] = DAT_800d1544[*(int *)(_DAT_800bce60 + 4) + 0x115];
  *(undefined4 *)(iVar4 + 8) = *puVar5;
  uVar6 = overlay_4_terminal_draw_800ce554(*(undefined4 *)(iVar7 + 8),puVar3[0x117],4,0x28,0x808080);
  uVar8 = *DAT_800d1544;
  DAT_800d1544[0x117] = uVar6;
  switch(uVar8) {
  case 0:
    DAT_800d1524 = 0;
    DAT_800d1528 = 0;
    *DAT_800d1544 = 1;
    break;
  case 1:
    uVar6 = overlay_4_terminal_draw_transition_800ce9f4(*(undefined4 *)(_DAT_800bce60 + 8),*(undefined4 *)(DAT_800d1548 + 8));
    DAT_800d1524 = 0;
    DAT_800d1528 = DAT_800d1528 + 1;
    *(undefined4 *)(DAT_800d1548 + 8) = uVar6;
    break;
  case 2:
    DAT_800d1524 = DAT_800d1524 + -0x88;
    if (DAT_800d1524 < -0x1000) {
      *DAT_800d1544 = 3;
    }
    break;
  case 3:
    *(undefined *)(_DAT_800bce48 + 4) = 0;
    *(undefined *)((int)_DAT_800bce48 + 0x11) = 0;
    *(undefined *)((int)_DAT_800bce48 + 0x12) = 0;
    DAT_800d1524 = -0x1000;
    *_DAT_800bce48 = *_DAT_800bce48 | 8;
    *DAT_800d1544 = 4;
    break;
  case 4:
    DAT_800d1524 = -0x1000;
    *DAT_800d1544 = 5;
    break;
  case 5:
    overlay_4_terminal_script_step_800ce808(&DAT_800d0d50,&PTR_s_login__800d0d10);
    puVar3 = DAT_800d1544;
    DAT_800d1524 = -0x1000;
    *DAT_800d1544 = 6;
    *(undefined *)((int)puVar3 + 0x452) = 1;
    break;
  case 6:
    *(undefined *)((int)DAT_800d1544 + 0x452) = 1;
    DAT_800d1524 = DAT_800d1524 + 0x2a;
    if (-1 < DAT_800d1524) {
      DAT_800d1524 = 0;
      *DAT_800d1544 = 7;
    }
    break;
  case 7:
    iVar7 = overlay_4_terminal_script_step_800ce808(&DAT_800d0d50,&PTR_s_login__800d0d10);
    if (iVar7 != 0) {
      *DAT_800d1544 = 8;
    }
    DAT_800d1524 = 0;
    break;
  case 8:
    *(undefined *)((int)DAT_800d1544 + 0x452) = 1;
    DAT_800d1524 = DAT_800d1524 + -0x2a;
    if (DAT_800d1524 < -0xfff) {
      DAT_800d1524 = -0x1000;
      *DAT_800d1544 = 9;
    }
    break;
  case 9:
    DAT_800d1524 = -0x1000;
    *DAT_800d1544 = 10;
    break;
  case 10:
    func_0x8002c6a8(0,0);
    puVar1 = _DAT_800bce48;
    *(undefined *)(_DAT_800bce48 + 4) = 0;
    puVar2 = _DAT_800bce48;
    puVar1[1] = 0;
    puVar1[5] = 0;
    *(undefined *)((int)puVar2 + 0x11) = 0;
    *(undefined *)((int)_DAT_800bce48 + 0x12) = 0;
    DAT_800d1524 = -0x1000;
    *_DAT_800bce48 = *_DAT_800bce48 | 9;
    *DAT_800d1544 = 0xb;
    break;
  case 0xb:
    return *(uint *)(_DAT_800bce60 + 0x3a0) | 0x60000000;
  }
  uVar6 = func_0x80093b2c(*(undefined4 *)(_DAT_800bce60 + 0xc),DAT_800d1544[0x117],0x1f800000,
                          DAT_800d1524);
  DAT_800d1544[0x117] = uVar6;
  return 0;
}



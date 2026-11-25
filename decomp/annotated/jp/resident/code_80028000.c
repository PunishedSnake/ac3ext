/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 80028074 */
/* reviewed listing. Scans a NUL-terminated format string, emits literal bytes and dispatches percent conversions. */


int resident_format_and_emit_80028074(byte *param_1,int **param_2,undefined4 param_3)

{
  byte bVar1;
  int iVar2;
  char *pcVar3;
  void *pvVar4;
  uint uVar5;
  int *piVar6;
  int *piVar7;
  int iVar8;
  int **ppiVar9;
  int **ppiVar10;
  uint uVar11;
  byte *pbVar12;
  int *piVar13;
  int iVar14;
  int *piVar15;
  int *local_30;
  undefined local_2c;
  
  iVar14 = 0;
LAB_800280b8:
  bVar1 = *param_1;
  while ((param_1 = param_1 + 1, bVar1 != 0 && (bVar1 != 0x25))) {
    resident_text_put_80027c24(bVar1,param_3);
    iVar14 = iVar14 + 1;
    bVar1 = *param_1;
  }
  if (bVar1 == 0) {
switchD_8002813c_caseD_0:
    return iVar14;
  }
  uVar11 = 0;
  piVar15 = (int *)0x0;
  piVar13 = (int *)0xffffffff;
  iVar8 = 0;
  ppiVar9 = param_2;
  param_1 = param_1 + -1;
LAB_80028110:
  pbVar12 = param_1 + 1;
  ppiVar10 = ppiVar9;
  switch(*pbVar12) {
  case 0:
    goto switchD_8002813c_caseD_0;
  default:
    goto switchD_8002813c_caseD_1;
  case 0x20:
    param_1 = pbVar12;
    if (iVar8 == 0) {
      iVar8 = 0x20;
    }
    goto LAB_80028110;
  case 0x23:
    uVar11 = uVar11 | 0x10;
    param_1 = pbVar12;
    goto LAB_80028110;
  case 0x2a:
  case 0x31:
  case 0x32:
  case 0x33:
  case 0x34:
  case 0x35:
  case 0x36:
  case 0x37:
  case 0x38:
  case 0x39:
    piVar15 = (int *)0x0;
    if (*pbVar12 == 0x2a) {
      ppiVar10 = ppiVar9 + 1;
      piVar15 = *ppiVar9;
      ppiVar9 = ppiVar10;
      param_1 = pbVar12;
      if ((int)piVar15 < 0) {
        piVar15 = (int *)-(int)piVar15;
        goto switchD_8002813c_caseD_2d;
      }
    }
    else {
      do {
        param_1 = pbVar12;
        piVar15 = (int *)((int)piVar15 * 10 + -0x30 + (uint)*param_1);
        pbVar12 = param_1 + 1;
      } while (((&DAT_800bca55)[param_1[1]] & 4) != 0);
    }
    goto LAB_80028110;
  case 0x2b:
    iVar8 = 0x2b;
    param_1 = pbVar12;
    goto LAB_80028110;
  case 0x2d:
switchD_8002813c_caseD_2d:
    uVar11 = uVar11 | 0x20;
    ppiVar9 = ppiVar10;
    param_1 = pbVar12;
    goto LAB_80028110;
  case 0x2e:
    param_1 = param_1 + 2;
    uVar5 = (uint)*param_1;
    if (uVar5 == 0x2a) {
      piVar13 = *ppiVar9;
      ppiVar9 = ppiVar9 + 1;
    }
    else {
      piVar13 = (int *)0x0;
      if (((&DAT_800bca55)[uVar5] & 4) != 0) {
        iVar2 = 0;
        do {
          piVar13 = (int *)((iVar2 + (int)piVar13) * 2 + -0x30 + uVar5);
          param_1 = param_1 + 1;
          uVar5 = (uint)*param_1;
          iVar2 = (int)piVar13 * 4;
        } while (((&DAT_800bca55)[uVar5] & 4) != 0);
      }
      param_1 = param_1 + -1;
    }
    goto LAB_80028110;
  case 0x30:
    param_1 = pbVar12;
    if ((iVar8 != 0x2d) && ((int)piVar13 < 1)) {
      uVar11 = uVar11 | 0x40;
    }
    goto LAB_80028110;
  case 0x44:
  case 0x49:
    uVar11 = uVar11 | 2;
  case 100:
  case 0x69:
    if ((uVar11 & 4) == 0) {
      if ((uVar11 & 1) == 0) {
        piVar6 = *ppiVar9;
        piVar7 = piVar6;
      }
      else {
        piVar6 = (int *)((uint)*(ushort *)ppiVar9 << 0x10);
        piVar7 = (int *)((int)piVar6 >> 0x10);
      }
      param_2 = ppiVar9 + 1;
      piVar6 = (int *)((int)piVar6 >> 0x1f);
    }
    else {
      param_2 = ppiVar9 + 2;
      piVar7 = *ppiVar9;
      piVar6 = ppiVar9[1];
    }
    if ((int)piVar6 < 0) {
      piVar7 = (int *)-(int)piVar7;
      piVar6 = (int *)(-(uint)(piVar7 != (int *)0x0) - (int)piVar6);
      iVar8 = 0x2d;
    }
    pcVar3 = (char *)resident_number_digits_80027c3c(piVar7,piVar6,uVar11,piVar13,10,&local_30,
                                  s_0123456789abcdef_80010148);
    piVar7 = local_30;
    break;
  case 0x4c:
    uVar11 = uVar11 | 0xc;
    param_1 = pbVar12;
    goto LAB_80028110;
  case 0x55:
  case 0x5a:
    uVar11 = uVar11 | 2;
  case 0x75:
    if ((uVar11 & 4) == 0) {
      piVar7 = (int *)0x0;
      if ((uVar11 & 1) == 0) {
        piVar6 = *ppiVar9;
      }
      else {
        piVar6 = (int *)(uint)*(ushort *)ppiVar9;
      }
      param_2 = ppiVar9 + 1;
    }
    else {
      param_2 = ppiVar9 + 2;
      piVar6 = *ppiVar9;
      piVar7 = ppiVar9[1];
    }
    pcVar3 = (char *)resident_number_digits_80027c3c(piVar6,piVar7,uVar11,piVar13,10,&local_30,
                                  s_0123456789abcdef_80010148);
    iVar8 = 0;
    piVar7 = local_30;
    break;
  case 0x58:
    if ((uVar11 & 4) == 0) {
      piVar7 = (int *)0x0;
      if ((uVar11 & 1) == 0) {
        param_2 = ppiVar9 + 1;
        piVar6 = *ppiVar9;
      }
      else {
        param_2 = ppiVar9 + 1;
        piVar6 = (int *)(uint)*(ushort *)ppiVar9;
      }
    }
    else {
      param_2 = ppiVar9 + 2;
      piVar6 = *ppiVar9;
      piVar7 = ppiVar9[1];
    }
    if (((uVar11 & 0x10) != 0) && (((uint)piVar7 | (uint)piVar6) != 0)) {
      uVar11 = uVar11 | 0x100;
    }
    pcVar3 = (char *)resident_number_digits_80027c3c(piVar6,piVar7,uVar11,piVar13,0x10,&local_30,
                                  s_0123456789ABCDEF0123456789ABCDEF_80010124 + 0x10);
    iVar8 = 0;
    piVar7 = local_30;
    break;
  case 0x62:
    if ((uVar11 & 4) == 0) {
      piVar7 = (int *)0x0;
      if ((uVar11 & 1) == 0) {
        param_2 = ppiVar9 + 1;
        piVar6 = *ppiVar9;
      }
      else {
        param_2 = ppiVar9 + 1;
        piVar6 = (int *)(uint)*(ushort *)ppiVar9;
      }
    }
    else {
      param_2 = ppiVar9 + 2;
      piVar6 = *ppiVar9;
      piVar7 = ppiVar9[1];
    }
    if (((uVar11 & 0x10) != 0) && (((uint)piVar7 | (uint)piVar6) != 0)) {
      uVar11 = uVar11 | 0x400;
    }
    pcVar3 = (char *)resident_number_digits_80027c3c(piVar6,piVar7,uVar11,piVar13,2,&local_30,
                                  s_0123456789abcdef_80010148);
    iVar8 = 0;
    piVar7 = local_30;
    break;
  case 99:
    param_2 = ppiVar9 + 1;
    pcVar3 = &local_2c;
    local_2c = *(undefined *)ppiVar9;
    iVar8 = 0;
    piVar7 = (int *)0x1;
    break;
  case 0x68:
    uVar11 = uVar11 | 1;
    param_1 = pbVar12;
    goto LAB_80028110;
  case 0x6c:
    goto switchD_8002813c_caseD_6c;
  case 0x6e:
    if (((uVar11 & 2) == 0) && ((uVar11 & 1) != 0)) {
      param_2 = ppiVar9 + 1;
      *(short *)*ppiVar9 = (short)iVar14;
    }
    else {
      param_2 = ppiVar9 + 1;
      **ppiVar9 = iVar14;
    }
    goto LAB_80028744;
  case 0x6f:
    if ((uVar11 & 4) == 0) {
      piVar7 = (int *)0x0;
      if ((uVar11 & 1) == 0) {
        param_2 = ppiVar9 + 1;
        piVar6 = *ppiVar9;
      }
      else {
        param_2 = ppiVar9 + 1;
        piVar6 = (int *)(uint)*(ushort *)ppiVar9;
      }
    }
    else {
      param_2 = ppiVar9 + 2;
      piVar6 = *ppiVar9;
      piVar7 = ppiVar9[1];
    }
    if (((uVar11 & 0x10) != 0) && (((uint)piVar7 | (uint)piVar6) != 0)) {
      uVar11 = uVar11 | 0x200;
    }
    pcVar3 = (char *)resident_number_digits_80027c3c(piVar6,piVar7,uVar11,piVar13,8,&local_30,
                                  s_0123456789abcdef_80010148);
    iVar8 = 0;
    piVar7 = local_30;
    break;
  case 0x70:
    if (piVar13 == (int *)0xffffffff) {
      piVar13 = (int *)0x8;
    }
  case 0x78:
    if ((uVar11 & 4) == 0) {
      piVar7 = (int *)0x0;
      if ((uVar11 & 1) == 0) {
        param_2 = ppiVar9 + 1;
        piVar6 = *ppiVar9;
      }
      else {
        param_2 = ppiVar9 + 1;
        piVar6 = (int *)(uint)*(ushort *)ppiVar9;
      }
    }
    else {
      param_2 = ppiVar9 + 2;
      piVar6 = *ppiVar9;
      piVar7 = ppiVar9[1];
    }
    if (((uVar11 & 0x10) != 0) && (((uint)piVar7 | (uint)piVar6) != 0)) {
      uVar11 = uVar11 | 0x80;
    }
    pcVar3 = (char *)resident_number_digits_80027c3c(piVar6,piVar7,uVar11,piVar13,0x10,&local_30,
                                  s_0123456789abcdef_80010148);
    iVar8 = 0;
    piVar7 = local_30;
    break;
  case 0x73:
    param_2 = ppiVar9 + 1;
    pcVar3 = (char *)*ppiVar9;
    if ((int *)pcVar3 == (int *)0x0) {
      pcVar3 = s__null__800bcb9c;
    }
    if ((int)piVar13 < 0) {
      local_30 = (int *)resident_entry_800adef8(pcVar3);
    }
    else {
      pvVar4 = memchr((uchar *)pcVar3,'\0',(int)piVar13);
      local_30 = piVar13;
      if (pvVar4 != (void *)0x0) {
        local_30 = (int *)((int)pvVar4 - (int)pcVar3);
      }
    }
    iVar8 = 0;
    piVar7 = local_30;
    piVar13 = local_30;
  }
  iVar8 = resident_text_field_80027e80(param_3,pcVar3,uVar11,iVar8,piVar15,piVar13,piVar7);
  iVar14 = iVar14 + iVar8;
  goto LAB_80028744;
switchD_8002813c_caseD_6c:
  uVar11 = uVar11 | 2;
  param_1 = pbVar12;
  goto LAB_80028110;
switchD_8002813c_caseD_1:
  iVar14 = iVar14 + 1;
  resident_text_put_80027c24(*pbVar12,param_3);
  param_2 = ppiVar9;
LAB_80028744:
  param_1 = param_1 + 2;
  goto LAB_800280b8;
}



/* 8002877c */
/* upstream candidate. Purpose unresolved */


void resident_vsprintf_8002877c(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int local_10;
  int local_c;
  
  local_10 = param_1;
  local_c = param_1;
  iVar1 = resident_format_and_emit_80028074(param_2,param_3,&local_10);
  *(undefined *)(param_1 + iVar1) = 0;
  return;
}



/* 800287bc */
/* upstream candidate. loop */


void resident_copy_halfwords_32_800287bc(undefined2 *param_1,undefined2 *param_2)

{
  undefined2 uVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    uVar1 = *param_2;
    param_2 = param_2 + 1;
    iVar2 = iVar2 + 1;
    *param_1 = uVar1;
    param_1 = param_1 + 1;
  } while (iVar2 < 0x20);
  return;
}



/* 800287e4 */
/* upstream candidate. Purpose unresolved */


void resident_copy_words_6_800287e4(uint param_1,uint param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint *puVar2;
  uint in_v0;
  uint uVar3;
  uint in_v1;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  uVar1 = param_2 + 3 & 3;
  uVar6 = param_2 & 3;
  uVar3 = (*(int *)((param_2 + 3) - uVar1) << (3 - uVar1) * 8 |
          in_v0 & 0xffffffffU >> (uVar1 + 1) * 8) & -1 << (4 - uVar6) * 8 |
          *(uint *)(param_2 - uVar6) >> uVar6 * 8;
  uVar1 = param_2 + 7 & 3;
  uVar6 = param_2 + 4 & 3;
  uVar4 = (*(int *)((param_2 + 7) - uVar1) << (3 - uVar1) * 8 |
          in_v1 & 0xffffffffU >> (uVar1 + 1) * 8) & -1 << (4 - uVar6) * 8 |
          *(uint *)((param_2 + 4) - uVar6) >> uVar6 * 8;
  uVar1 = param_2 + 0xb & 3;
  uVar6 = param_2 + 8 & 3;
  uVar5 = (*(int *)((param_2 + 0xb) - uVar1) << (3 - uVar1) * 8 |
          param_3 & 0xffffffffU >> (uVar1 + 1) * 8) & -1 << (4 - uVar6) * 8 |
          *(uint *)((param_2 + 8) - uVar6) >> uVar6 * 8;
  uVar1 = param_2 + 0xf & 3;
  uVar6 = param_2 + 0xc & 3;
  uVar6 = (*(int *)((param_2 + 0xf) - uVar1) << (3 - uVar1) * 8 |
          param_4 & 0xffffffffU >> (uVar1 + 1) * 8) & -1 << (4 - uVar6) * 8 |
          *(uint *)((param_2 + 0xc) - uVar6) >> uVar6 * 8;
  uVar1 = param_1 + 3 & 3;
  puVar2 = (uint *)((param_1 + 3) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | uVar3 >> (3 - uVar1) * 8;
  uVar1 = param_1 & 3;
  *(uint *)(param_1 - uVar1) =
       *(uint *)(param_1 - uVar1) & 0xffffffffU >> (4 - uVar1) * 8 | uVar3 << uVar1 * 8;
  uVar1 = param_1 + 7 & 3;
  puVar2 = (uint *)((param_1 + 7) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | uVar4 >> (3 - uVar1) * 8;
  uVar1 = param_1 + 4 & 3;
  puVar2 = (uint *)((param_1 + 4) - uVar1);
  *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar4 << uVar1 * 8;
  uVar1 = param_1 + 0xb & 3;
  puVar2 = (uint *)((param_1 + 0xb) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | uVar5 >> (3 - uVar1) * 8;
  uVar1 = param_1 + 8 & 3;
  puVar2 = (uint *)((param_1 + 8) - uVar1);
  *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar5 << uVar1 * 8;
  uVar1 = param_1 + 0xf & 3;
  puVar2 = (uint *)((param_1 + 0xf) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | uVar6 >> (3 - uVar1) * 8;
  uVar1 = param_1 + 0xc & 3;
  puVar2 = (uint *)((param_1 + 0xc) - uVar1);
  *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar6 << uVar1 * 8;
  uVar1 = param_2 + 0x13 & 3;
  uVar6 = param_2 + 0x10 & 3;
  uVar3 = (*(int *)((param_2 + 0x13) - uVar1) << (3 - uVar1) * 8 |
          uVar3 & 0xffffffffU >> (uVar1 + 1) * 8) & -1 << (4 - uVar6) * 8 |
          *(uint *)((param_2 + 0x10) - uVar6) >> uVar6 * 8;
  uVar1 = param_2 + 0x17 & 3;
  uVar6 = param_2 + 0x14 & 3;
  uVar6 = (*(int *)((param_2 + 0x17) - uVar1) << (3 - uVar1) * 8 |
          uVar4 & 0xffffffffU >> (uVar1 + 1) * 8) & -1 << (4 - uVar6) * 8 |
          *(uint *)((param_2 + 0x14) - uVar6) >> uVar6 * 8;
  uVar1 = param_1 + 0x13 & 3;
  puVar2 = (uint *)((param_1 + 0x13) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | uVar3 >> (3 - uVar1) * 8;
  uVar1 = param_1 + 0x10 & 3;
  puVar2 = (uint *)((param_1 + 0x10) - uVar1);
  *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar3 << uVar1 * 8;
  uVar1 = param_1 + 0x17 & 3;
  puVar2 = (uint *)((param_1 + 0x17) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | uVar6 >> (3 - uVar1) * 8;
  uVar1 = param_1 + 0x14 & 3;
  puVar2 = (uint *)((param_1 + 0x14) - uVar1);
  *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar6 << uVar1 * 8;
  return;
}



/* 80028848 */
/* upstream candidate. switch dispatch */


void resident_input_config_default_80028848(undefined4 param_1,int param_2)

{
  uint uVar1;
  undefined *puVar2;
  
  *(undefined4 *)(param_2 + 0x58) = 0;
  switch(param_1) {
  case 1:
    resident_copy_halfwords_32_800287bc(param_2,&DAT_800b01e0);
    uVar1 = *(uint *)(param_2 + 0x58);
    *(undefined2 *)(param_2 + 0x50) = 0;
    goto code_r0x80028930;
  case 2:
    resident_copy_halfwords_32_800287bc(param_2,&DAT_800b0220);
    puVar2 = &DAT_800b02e0;
    break;
  default:
    resident_copy_halfwords_32_800287bc(param_2,&DAT_800b01e0);
    return;
  case 4:
    resident_copy_halfwords_32_800287bc(param_2,&DAT_800b0220);
    puVar2 = &DAT_800b02f8;
    break;
  case 8:
    resident_copy_halfwords_32_800287bc(param_2,&DAT_800b0260);
    puVar2 = &DAT_800b0310;
    break;
  case 0x10:
    resident_copy_halfwords_32_800287bc(param_2,&DAT_800b02a0);
    puVar2 = &DAT_800b0328;
  }
  resident_copy_words_6_800287e4(param_2 + 0x40,puVar2);
  uVar1 = *(uint *)(param_2 + 0x58);
code_r0x80028930:
  *(uint *)(param_2 + 0x58) = uVar1 | 0x18;
  return;
}



/* 8002895c */
/* upstream candidate. loop / invokes trap */


void resident_axes_calibrate_8002895c(ushort *param_1,byte *param_2)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  
  iVar8 = 0;
  do {
    bVar1 = *param_2;
    bVar2 = param_2[2];
    if ((int)(short)*param_1 < (int)(uint)bVar1) {
      *param_1 = (ushort)bVar1;
    }
    if ((int)(uint)bVar2 < (int)(short)*param_1) {
      *param_1 = (ushort)bVar2;
    }
    uVar7 = (uint)param_2[1];
    uVar6 = (uint)param_2[3];
    iVar4 = (int)((*param_1 - uVar7) * 0x10000) >> 0x10;
    if ((int)uVar6 < iVar4) {
      iVar5 = (iVar4 - uVar6) * 0x2000;
      iVar4 = ((bVar2 - uVar7) - uVar6) * 2;
      if (iVar4 == 0) {
        trap(0x1c00);
      }
      if ((iVar4 == -1) && (iVar5 == -0x80000000)) {
        trap(0x1800);
      }
      uVar3 = (short)(iVar5 / iVar4) - 1;
LAB_80028a5c:
      *param_1 = uVar3;
    }
    else {
      if ((int)-uVar6 <= iVar4) {
        uVar3 = 0;
        goto LAB_80028a5c;
      }
      iVar5 = (iVar4 + uVar6) * 0x2000;
      iVar4 = ((bVar1 - uVar7) + uVar6) * -2;
      if (iVar4 == 0) {
        trap(0x1c00);
      }
      if ((iVar4 == -1) && (iVar5 == -0x80000000)) {
        trap(0x1800);
      }
      *param_1 = (ushort)(iVar5 / iVar4);
    }
    param_2 = param_2 + 4;
    iVar8 = iVar8 + 1;
    param_1 = param_1 + 1;
    if (3 < iVar8) {
      return;
    }
  } while( true );
}



/* 80028a7c */
/* unresolved. invokes rsin */


int resident_entry_80028a7c(int param_1)

{
  int iVar1;
  
  iVar1 = rsin(((param_1 << 0x10) >> 0x10) - ((param_1 << 0x10) >> 0x1f) >> 1 & 0xfff);
  param_1 = param_1 + (iVar1 * 7) / 0x18;
  iVar1 = param_1 * 0x10000;
  if (param_1 * 0x10000 >> 0x10 < -0x1000) {
    param_1 = -0x1000;
    iVar1 = -0x10000000;
  }
  param_1 = param_1 << 0x10;
  if (0xfff < iVar1 >> 0x10) {
    param_1 = 0xfff0000;
  }
  return param_1 >> 0x10;
}



/* 80028b1c */
/* unresolved. invokes rsin */


int resident_entry_80028b1c(int param_1)

{
  int iVar1;
  
  iVar1 = rsin(-(((param_1 << 0x10) >> 0x10) - ((param_1 << 0x10) >> 0x1f) >> 1) & 0xfff);
  param_1 = param_1 + (iVar1 * 7) / 0x18;
  iVar1 = param_1 * 0x10000;
  if (param_1 * 0x10000 >> 0x10 < -0x1000) {
    param_1 = -0x1000;
    iVar1 = -0x10000000;
  }
  param_1 = param_1 << 0x10;
  if (0xfff < iVar1 >> 0x10) {
    param_1 = 0xfff0000;
  }
  return param_1 >> 0x10;
}



/* 80028bc0 */
/* upstream candidate. Purpose unresolved */


void resident_input_configs_default_80028bc0(int param_1)

{
  resident_rumble_clear_8002937c();
  if (param_1 != 0) {
    resident_input_config_default_80028848(1,param_1);
    resident_input_config_default_80028848(2,param_1 + 0x5c);
    resident_input_config_default_80028848(4,param_1 + 0xb8);
    resident_input_config_default_80028848(8,param_1 + 0x114);
    resident_input_config_default_80028848(0x10,param_1 + 0x170);
  }
  return;
}



/* 80028c24 */
/* upstream candidate. loop */


void resident_input_map_80028c24(int param_1,uint *param_2,short *param_3)

{
  byte bVar1;
  bool bVar2;
  short sVar3;
  ushort uVar4;
  short sVar5;
  uint uVar6;
  short *psVar7;
  int iVar8;
  byte *pbVar9;
  uint uVar10;
  uint *puVar11;
  uint uVar12;
  uint uVar13;
  short local_28 [4];
  
  uVar13 = (uint)*(ushort *)(param_1 + 0xe);
  param_2[6] = 0;
  *(undefined2 *)((int)param_2 + 0x36) = 0;
  bVar1 = *(byte *)(param_1 + 0xc);
  uVar12 = 0;
  if (bVar1 == 0x43) {
LAB_80028cc0:
    param_2[1] = 1;
  }
  else if (bVar1 < 0x44) {
    if (bVar1 == 0x41) goto LAB_80028cc0;
    if (bVar1 < 0x42) {
      if (bVar1 != 0) {
        if (bVar1 == 0x23) {
          param_2[1] = 0x10;
          local_28[0] = *(short *)(param_1 + 0x12);
          psVar7 = param_3 + 0xb8;
          local_28[1] = *(short *)(param_1 + 0x14);
          local_28[2] = *(short *)(param_1 + 0x16);
          local_28[3] = *(short *)(param_1 + 0x18);
          uVar10 = 0;
          resident_axes_calibrate_8002895c(local_28,param_3 + 0xd8);
          puVar11 = param_2;
          do {
            uVar6 = (uint)*(byte *)((int)psVar7 + uVar10 + 0x52);
            if (uVar6 == 0xff) {
              puVar11[7] = 0;
            }
            else {
              sVar3 = local_28[uVar6];
              param_2[6] = param_2[6] | 1 << (uVar10 & 0x1f);
              if ((param_3[0xe0] & 1U) == 0) {
                if ((param_3[0xe0] & 2U) == 0) {
                  puVar11[7] = (int)sVar3;
                  goto LAB_80028f20;
                }
                sVar3 = resident_entry_80028b1c();
              }
              else {
                sVar3 = resident_entry_80028a7c();
              }
              puVar11[7] = (int)sVar3;
            }
LAB_80028f20:
            uVar10 = uVar10 + 1;
            puVar11 = puVar11 + 1;
          } while ((int)uVar10 < 6);
          uVar10 = uVar13;
          if (0x600 < local_28[0]) {
            uVar10 = uVar13 | 0x4000;
          }
          if (0x600 < local_28[3]) {
            uVar10 = uVar10 | 0x8000;
          }
          uVar6 = uVar10 & 0x400;
          if (0x600 < local_28[2]) {
            uVar10 = uVar10 | 0x400;
            uVar6 = 0x400;
          }
          uVar13 = uVar10;
          if (uVar6 != 0) {
            uVar13 = uVar10 | 0x100;
          }
          param_3 = psVar7;
          if ((uVar10 & 0x800) != 0) {
            uVar13 = uVar13 | 0x200;
          }
          goto LAB_80028fec;
        }
        goto LAB_80028fac;
      }
      param_2[1] = 0;
    }
    else {
LAB_80028fac:
      param_2[1] = 0x20;
    }
    uVar13 = 0;
    param_2[4] = 0;
    param_2[3] = 0;
    param_2[2] = 0;
    param_2[6] = 0;
    param_2[9] = 0;
    param_2[8] = 0;
    param_2[7] = 0;
    param_2[0xc] = 0;
    param_2[0xb] = 0;
    param_2[10] = 0;
    *(undefined *)(param_2 + 0xe) = 0;
    *(undefined *)((int)param_2 + 0x3b) = 0;
    *(undefined *)((int)param_2 + 0x3a) = 0;
    *(undefined *)((int)param_2 + 0x39) = 0;
  }
  else {
    if ((bVar1 != 0x53) && (bVar1 != 0x73)) goto LAB_80028fac;
    uVar12 = 8;
    if (*(char *)(param_1 + 0xc) == 's') {
      uVar12 = 4;
      if (*(short *)(param_1 + 10) == 7) {
        param_3 = param_3 + 0x5c;
      }
      else {
        param_3 = param_3 + 0x2e;
        uVar12 = 2;
      }
    }
    else {
      param_3 = param_3 + 0x8a;
    }
    param_2[1] = uVar12;
    local_28[0] = *(short *)(param_1 + 0x12);
    local_28[1] = *(short *)(param_1 + 0x14);
    local_28[2] = *(short *)(param_1 + 0x16);
    local_28[3] = *(short *)(param_1 + 0x18);
    uVar12 = 0;
    resident_axes_calibrate_8002895c(local_28,param_3 + 0x20);
    puVar11 = param_2;
    do {
      uVar10 = (uint)*(byte *)((int)param_3 + uVar12 + 0x52);
      if (uVar10 == 0xff) {
        puVar11[7] = 0;
      }
      else {
        sVar3 = local_28[uVar10];
        param_2[6] = param_2[6] | 1 << (uVar12 & 0x1f);
        if ((param_3[0x28] & 1U) == 0) {
          if ((param_3[0x28] & 2U) == 0) {
            puVar11[7] = (int)sVar3;
            goto LAB_80028dc0;
          }
          sVar3 = resident_entry_80028b1c();
        }
        else {
          sVar3 = resident_entry_80028a7c();
        }
        puVar11[7] = (int)sVar3;
      }
LAB_80028dc0:
      uVar12 = uVar12 + 1;
      puVar11 = puVar11 + 1;
    } while ((int)uVar12 < 6);
    if (*(char *)(param_1 + 0xc) == 'S') {
      sVar3 = 0x600;
      uVar12 = (uint)(local_28[0] < -0x600);
      if (0x600 < local_28[0]) {
        uVar12 = uVar12 | 2;
      }
      bVar2 = local_28[1] < -0x600;
      sVar5 = local_28[1];
    }
    else {
      sVar3 = 0xeaa;
      uVar12 = (uint)(local_28[2] < -0xeaa);
      if (0xeaa < local_28[2]) {
        uVar12 = uVar12 | 2;
      }
      bVar2 = local_28[3] < -0xeaa;
      sVar5 = local_28[3];
    }
    if (bVar2) {
      uVar12 = uVar12 | 4;
    }
    if (sVar3 < sVar5) {
      uVar12 = uVar12 | 8;
    }
  }
LAB_80028fec:
  bVar1 = *(byte *)(param_1 + 0xd);
  if ((bVar1 & 1) == 0) {
    if ((bVar1 & 2) == 0) {
      if ((bVar1 & 8) == 0) goto LAB_80029044;
      uVar4 = *(ushort *)((int)param_2 + 0x36) | 1;
    }
    else {
      uVar4 = *(ushort *)((int)param_2 + 0x36) | 8;
    }
  }
  else {
    uVar4 = *(ushort *)((int)param_2 + 0x36) | 2;
  }
  *(ushort *)((int)param_2 + 0x36) = uVar4;
LAB_80029044:
  uVar10 = 0;
  psVar7 = param_3;
  do {
    if (((int)*psVar7 != 0) && ((uVar13 & (int)*psVar7) != 0)) {
      uVar12 = uVar12 | 1 << (uVar10 & 0x1f);
    }
    uVar10 = uVar10 + 1;
    psVar7 = psVar7 + 1;
  } while ((int)uVar10 < 0x20);
  if ((*(uint *)(param_3 + 0x2c) & 0x10) != 0) {
    if ((uVar12 & 0x200000) == 0) {
      if (*(byte *)((int)param_2 + 0x39) - 1 < 6) {
        uVar12 = uVar12 | 0x200000;
      }
      *(undefined *)((int)param_2 + 0x39) = 0;
    }
    else {
      bVar1 = *(byte *)((int)param_2 + 0x39);
      uVar12 = uVar12 & 0xffdfffff;
      if ((6 < bVar1) || (*(byte *)((int)param_2 + 0x39) = bVar1 + 1, 6 < (byte)(bVar1 + 1))) {
        uVar12 = uVar12 | 0x2000;
      }
    }
  }
  if ((*(uint *)(param_3 + 0x2c) & 8) != 0) {
    if ((uVar12 & 0x4000) == 0) {
      if (*(byte *)((int)param_2 + 0x3a) - 1 < 9) {
        uVar12 = uVar12 | 0x4000;
      }
      *(undefined *)((int)param_2 + 0x3a) = 0;
    }
    else {
      bVar1 = *(byte *)((int)param_2 + 0x3a);
      uVar12 = uVar12 & 0xffffbfff;
      if ((9 < bVar1) || (*(byte *)((int)param_2 + 0x3a) = bVar1 + 1, 9 < (byte)(bVar1 + 1))) {
        uVar12 = uVar12 | 0x80000000;
      }
    }
  }
  uVar10 = param_2[2];
  uVar13 = uVar12 & 0xf;
  param_2[2] = uVar12;
  param_2[3] = ~uVar10 & uVar12;
  param_2[4] = ~uVar10 & uVar12;
  param_2[5] = uVar10 & ~uVar12;
  if ((uVar13 == 0) || (uVar13 != (uVar10 & 0xf))) {
    *(undefined *)(param_2 + 0xe) = 0;
  }
  else {
    *(char *)(param_2 + 0xe) = *(char *)(param_2 + 0xe) + '\x01';
  }
  if ((0x16 < *(byte *)(param_2 + 0xe)) && ((*(byte *)(param_2 + 0xe) & 3) == 0)) {
    param_2[4] = param_2[4] | uVar13;
  }
  if ((param_3[0x28] & 4U) != 0) {
    param_2[7] = -param_2[7];
  }
  if ((param_3[0x28] & 8U) != 0) {
    param_2[10] = -param_2[10];
  }
  if ((param_3[0x28] & 0x10U) != 0) {
    param_2[0xb] = -param_2[0xb];
  }
  resident_rumble_update_80029734(param_2 + 0xd);
  if (((*param_2 & 1) == 0) || ((~*puGp000002ec & 0x20000000) == 0)) {
    *(undefined *)(param_1 + 2) = 0;
    *(undefined *)(param_1 + 3) = 0;
    *(undefined *)(param_1 + 4) = 0;
    *(undefined *)(param_1 + 5) = 0;
    *(undefined *)(param_1 + 6) = 0;
    *(undefined *)(param_1 + 7) = 0;
  }
  else {
    uVar12 = (uint)*(byte *)(param_2 + 0xd);
    uVar13 = (uint)*(byte *)((int)param_2 + 0x35);
    if ((~*(byte *)(param_1 + 1) & 1) != 0) {
      uVar13 = (int)(uVar13 + uVar12) >> 1;
    }
    if ((~*(byte *)(param_1 + 1) & 2) != 0) {
      uVar12 = (int)(uVar12 + uVar13) >> 1;
    }
    pbVar9 = (byte *)(param_1 + 2);
    uVar10 = puGp000002ec[9];
    iVar8 = *(int *)(&DAT_800b0340 + ((int)uVar12 >> 2 & 0x3c));
    if ((*(short *)(param_1 + 10) == 0) && (*(char *)(param_1 + 0xc) != '\0')) {
      *(undefined *)(param_1 + 2) = 0x40;
      pbVar9 = (byte *)(param_1 + 3);
    }
    if ((*(byte *)(param_1 + 1) & 1) != 0) {
      *pbVar9 = (byte)(iVar8 >> (uVar10 & 0x1f)) & 1;
      pbVar9 = pbVar9 + 1;
    }
    if ((*(byte *)(param_1 + 1) & 2) != 0) {
      *pbVar9 = (byte)uVar13;
    }
  }
  return;
}



/* 8002937c */
/* upstream candidate. loop */


void resident_rumble_clear_8002937c(void)

{
  int iVar1;
  undefined *puVar2;
  
  iVar1 = 5;
  puVar2 = puGp00000030;
  do {
    *puVar2 = 0;
    iVar1 = iVar1 + -1;
    puVar2 = puVar2 + 4;
  } while (-1 < iVar1);
  return;
}



/* 8002939c */
/* upstream candidate. loop */


char * resident_hud_alert_take_8002939c(int param_1)

{
  byte *pbVar1;
  char *pcVar2;
  int iVar3;
  
  iVar3 = 0;
  pbVar1 = (byte *)(pcGp00000030 + 1);
  pcVar2 = pcGp00000030;
  while ((*pcVar2 != '\0' && (iVar3 = iVar3 + 1, param_1 < (int)(uint)*pbVar1))) {
    pbVar1 = pbVar1 + 4;
    pcVar2 = pcVar2 + 4;
    if (5 < iVar3) {
      return (char *)0x0;
    }
  }
  *pbVar1 = (byte)param_1;
  return pcVar2;
}



/* 800293f0 */
/* upstream candidate. Purpose unresolved */


void resident_hud_alert_speed_800293f0(int param_1)

{
  undefined *puVar1;
  
  if ((0x1f < param_1) && (puVar1 = (undefined *)resident_hud_alert_take_8002939c(5), puVar1 != (undefined *)0x0)) {
    *puVar1 = 1;
    param_1 = param_1 >> 5;
    if (0x6c < param_1) {
      param_1 = 0x69;
    }
    puVar1[2] = (char)param_1;
  }
  return;
}



/* 80029448 */
/* upstream candidate. Purpose unresolved */


void resident_hud_alert_launch_80029448(int param_1)

{
  undefined uVar1;
  undefined *puVar2;
  
  if (((((*(uint *)(iGp000002ec + 0x120) & 3) == 3) && (param_1 != 7)) && (param_1 != 0xb)) &&
     (puVar2 = (undefined *)resident_hud_alert_take_8002939c(9), puVar2 != (undefined *)0x0)) {
    puVar2[2] = 0xff;
    if ((param_1 == 6) || (uVar1 = 1, param_1 == 10)) {
      uVar1 = 2;
    }
    *puVar2 = uVar1;
  }
  return;
}



/* 8002944c */
/* unresolved. Purpose unresolved */


void resident_entry_8002944c(int param_1)

{
  undefined uVar1;
  int in_v0;
  undefined *puVar2;
  
  if (((((*(uint *)(in_v0 + 0x120) & 3) == 3) && (param_1 != 7)) && (param_1 != 0xb)) &&
     (puVar2 = (undefined *)resident_hud_alert_take_8002939c(9), puVar2 != (undefined *)0x0)) {
    puVar2[2] = 0xff;
    if ((param_1 == 6) || (uVar1 = 1, param_1 == 10)) {
      uVar1 = 2;
    }
    *puVar2 = uVar1;
  }
  return;
}



/* 800294c4 */
/* upstream candidate. Purpose unresolved */


void resident_hud_alert_gun_800294c4(int param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  uint uVar3;
  undefined auStack_18 [4];
  undefined auStack_14 [4];
  undefined auStack_10 [8];
  
  if (((*(uint *)(iGp000002ec + 0x120) & 3) == 3) &&
     (puVar2 = (undefined *)resident_hud_alert_take_8002939c(3), puVar2 != (undefined *)0x0)) {
    puVar1 = auStack_18 + 3;
    uVar3 = (uint)puVar1 & 3;
    *(uint *)(puVar1 + -uVar3) =
         *(uint *)(puVar1 + -uVar3) & -1 << (uVar3 + 1) * 8 | DAT_80010380 >> (3 - uVar3) * 8;
    auStack_18 = (undefined  [4])DAT_80010380;
    puVar1 = auStack_14 + 3;
    uVar3 = (uint)puVar1 & 3;
    *(uint *)(puVar1 + -uVar3) =
         *(uint *)(puVar1 + -uVar3) & -1 << (uVar3 + 1) * 8 | DAT_80010384 >> (3 - uVar3) * 8;
    auStack_14 = (undefined  [4])DAT_80010384;
    puVar1 = auStack_10 + 3;
    uVar3 = (uint)puVar1 & 3;
    *(uint *)(puVar1 + -uVar3) =
         *(uint *)(puVar1 + -uVar3) & -1 << (uVar3 + 1) * 8 | DAT_80010388 >> (3 - uVar3) * 8;
    auStack_10._0_4_ = DAT_80010388;
    uVar3 = param_1 - 1;
    if (uVar3 < 6) {
      puVar2[2] = auStack_18[uVar3 * 2];
      *puVar2 = auStack_18[uVar3 * 2 + 1];
      if (uVar3 != 2) {
        puVar2[1] = 1;
      }
    }
    else {
      *puVar2 = 0;
    }
  }
  return;
}



/* 800294c8 */
/* unresolved. Purpose unresolved */


void resident_entry_800294c8(int param_1)

{
  undefined *puVar1;
  int in_v0;
  undefined *puVar2;
  uint uVar3;
  undefined auStack_18 [4];
  undefined auStack_14 [4];
  undefined auStack_10 [8];
  
  if (((*(uint *)(in_v0 + 0x120) & 3) == 3) &&
     (puVar2 = (undefined *)resident_hud_alert_take_8002939c(3), puVar2 != (undefined *)0x0)) {
    puVar1 = auStack_18 + 3;
    uVar3 = (uint)puVar1 & 3;
    *(uint *)(puVar1 + -uVar3) =
         *(uint *)(puVar1 + -uVar3) & -1 << (uVar3 + 1) * 8 | DAT_80010380 >> (3 - uVar3) * 8;
    auStack_18 = (undefined  [4])DAT_80010380;
    puVar1 = auStack_14 + 3;
    uVar3 = (uint)puVar1 & 3;
    *(uint *)(puVar1 + -uVar3) =
         *(uint *)(puVar1 + -uVar3) & -1 << (uVar3 + 1) * 8 | DAT_80010384 >> (3 - uVar3) * 8;
    auStack_14 = (undefined  [4])DAT_80010384;
    puVar1 = auStack_10 + 3;
    uVar3 = (uint)puVar1 & 3;
    *(uint *)(puVar1 + -uVar3) =
         *(uint *)(puVar1 + -uVar3) & -1 << (uVar3 + 1) * 8 | DAT_80010388 >> (3 - uVar3) * 8;
    auStack_10._0_4_ = DAT_80010388;
    uVar3 = param_1 - 1;
    if (uVar3 < 6) {
      puVar2[2] = auStack_18[uVar3 * 2];
      *puVar2 = auStack_18[uVar3 * 2 + 1];
      if (uVar3 != 2) {
        puVar2[1] = 1;
      }
    }
    else {
      *puVar2 = 0;
    }
  }
  return;
}



/* 80029588 */
/* upstream candidate. invokes rand */


void resident_hud_alert_damage_80029588(void)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = (undefined *)resident_hud_alert_take_8002939c(0x10);
  if (puVar1 != (undefined *)0x0) {
    *puVar1 = 10;
    iVar2 = rand();
    puVar1[2] = ((byte)iVar2 & 0x3f) + 0xa8;
  }
  return;
}



/* 800295cc */
/* upstream candidate. Purpose unresolved */


void resident_hud_alert_k3_800295cc(void)

{
  undefined *puVar1;
  
  puVar1 = (undefined *)resident_hud_alert_take_8002939c(0x14);
  if (puVar1 != (undefined *)0x0) {
    *puVar1 = 3;
    puVar1[2] = 0xe6;
  }
  return;
}



/* 80029604 */
/* upstream candidate. Purpose unresolved */


void resident_hud_alert_k15_80029604(void)

{
  undefined *puVar1;
  
  puVar1 = (undefined *)resident_hud_alert_take_8002939c(0x1e);
  if (puVar1 != (undefined *)0x0) {
    *puVar1 = 0xf;
    puVar1[2] = 0xfa;
  }
  return;
}



/* 8002963c */
/* upstream candidate. Purpose unresolved */


void resident_hud_alert_k60_8002963c(void)

{
  undefined *puVar1;
  
  puVar1 = (undefined *)resident_hud_alert_take_8002939c(0xfa);
  if (puVar1 != (undefined *)0x0) {
    *puVar1 = 0x3c;
    puVar1[2] = 0xff;
  }
  return;
}



/* 80029674 */
/* upstream candidate. invokes rand */


void resident_hud_alert_burning_80029674(void)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = (undefined *)resident_hud_alert_take_8002939c(0xa0);
  if (puVar1 != (undefined *)0x0) {
    *puVar1 = 1;
    iVar2 = rand();
    puVar1[2] = ((byte)iVar2 & 0x3f) + 0x41;
  }
  return;
}



/* 800296b8 */
/* upstream candidate. Purpose unresolved */


void resident_hud_alert_k9_800296b8(void)

{
  undefined *puVar1;
  
  puVar1 = (undefined *)resident_hud_alert_take_8002939c(0xb4);
  if (puVar1 != (undefined *)0x0) {
    *puVar1 = 9;
    puVar1[2] = 0xff;
  }
  return;
}



/* 800296f0 */
/* upstream candidate. invokes rand */


void resident_hud_alert_burning_hard_800296f0(void)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = (undefined *)resident_hud_alert_take_8002939c(0xa1);
  if (puVar1 != (undefined *)0x0) {
    *puVar1 = 1;
    iVar2 = rand();
    puVar1[2] = ((byte)iVar2 & 0x3f) + 0x61;
  }
  return;
}



/* 80029734 */
/* upstream candidate. loop */


void resident_rumble_update_80029734(undefined *param_1)

{
  byte bVar1;
  char cVar2;
  char cVar3;
  uint uVar4;
  undefined uVar5;
  uint uVar6;
  byte *pbVar7;
  undefined uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  byte *pbVar12;
  int iVar13;
  
  uVar9 = 0;
  uVar6 = 0;
  iVar13 = 0;
  pbVar7 = pbGp00000030 + 1;
  pbVar12 = pbGp00000030;
  do {
    uVar11 = (uint)*pbVar12;
    if (uVar11 != 0) {
      bVar1 = *pbVar7;
      uVar4 = (uint)pbVar7[1];
      uVar10 = (int)uVar4 >> 1;
      cVar3 = (char)((int)uVar4 >> 4);
      if (bVar1 == 0x14) {
        if (uVar9 < uVar4) {
          uVar9 = uVar4;
        }
        if (uVar6 < uVar10) {
          uVar6 = uVar10;
        }
        goto LAB_8002990c;
      }
      if (bVar1 < 0x15) {
        uVar10 = uVar9;
        if (bVar1 == 5) {
LAB_800298d4:
          uVar9 = uVar10;
          goto LAB_800298d8;
        }
        if (bVar1 < 6) {
          if ((bVar1 < 4) && (bVar1 != 0)) {
LAB_800297fc:
            if (((*pbVar7 & 1) != 0) && (uVar9 < uVar4)) {
              uVar9 = uVar4;
            }
            if ((*pbVar7 & 2) != 0) {
              cVar3 = (char)((int)uVar4 >> 2);
              if (uVar6 < uVar4) {
                uVar6 = uVar4;
              }
              goto LAB_8002990c;
            }
          }
        }
        else {
          if (bVar1 == 9) goto LAB_800297fc;
          if (bVar1 == 0x10) {
            cVar3 = (char)((int)uVar4 >> 3);
            if (uVar6 < uVar4) {
              uVar6 = uVar4;
            }
            goto LAB_8002990c;
          }
        }
      }
      else if (bVar1 == 0xa1) {
        uVar10 = uVar4;
        if (uVar9 < uVar4) goto LAB_800298d4;
LAB_800298d8:
        if (uVar6 < uVar4) {
          uVar6 = uVar4;
        }
      }
      else {
        cVar2 = (char)((int)uVar4 >> 5);
        if (bVar1 < 0xa2) {
          if (bVar1 == 0x1e) {
            if (uVar9 < uVar10) {
              uVar9 = uVar10;
            }
            cVar3 = cVar2;
            if (uVar6 < uVar4) {
              uVar6 = uVar4;
            }
LAB_8002990c:
            pbVar7[1] = pbVar7[1] - cVar3;
          }
          else if (bVar1 == 0xa0) goto LAB_800298d8;
        }
        else if (bVar1 == 0xb4) {
          if (uVar9 < uVar4) {
            uVar9 = uVar4;
          }
          if (uVar6 < uVar4) {
            uVar6 = uVar4;
          }
          if (uVar11 < 6) goto LAB_8002990c;
        }
        else if (bVar1 == 0xfa) {
          if (uVar9 < uVar4) {
            uVar9 = uVar4;
          }
          if (uVar6 < uVar4) {
            uVar6 = uVar4;
          }
          cVar3 = cVar2;
          if (uVar11 < 0x39) goto LAB_8002990c;
        }
      }
      *pbVar12 = (byte)(uVar11 - 1);
      if (uVar11 - 1 == 0) {
        *pbVar7 = 0;
      }
    }
    uVar5 = (undefined)uVar6;
    uVar8 = (undefined)uVar9;
    iVar13 = iVar13 + 1;
    pbVar7 = pbVar7 + 4;
    pbVar12 = pbVar12 + 4;
    if (5 < iVar13) {
      if (0xff < uVar9) {
        uVar8 = 0xff;
      }
      if (0xff < uVar6) {
        uVar5 = 0xff;
      }
      *param_1 = uVar8;
      param_1[1] = uVar5;
      return;
    }
  } while( true );
}



/* 8002995c */
/* upstream candidate. Purpose unresolved */


int resident_kcd_entry_8002995c(uint param_1)

{
  if ((param_1 & 0x800) == 0) {
    return *(int *)(iGp00000034 + 0x18) + (param_1 & 0x7ff) * 8;
  }
  return *(int *)(iGp00000034 + 0x1c) + (param_1 & 0x7ff) * 8;
}



/* 8002999c */
/* upstream candidate. invokes SpuSetCommonAttr */


void resident_kcd_cd_mix_8002999c(int param_1)

{
  SpuCommonAttr local_30;
  
  local_30.mask = 0x200;
  local_30.cd.mix = (long)(param_1 == 0);
  SpuSetCommonAttr(&local_30);
  return;
}



/* 800299d8 */
/* upstream candidate. invokes DsMix */


void resident_kcd_cd_volume_800299d8(int param_1,int param_2)

{
  DslATV local_10 [2];
  
  if (param_1 < 0x97) {
    if (param_1 < 0) {
      param_1 = 0;
    }
  }
  else {
    param_1 = 0x96;
  }
  if (param_2 == 0) {
    local_10[0].val2 = (u_char)param_1;
    local_10[0].val3 = '\0';
  }
  else {
    local_10[0].val2 = (u_char)(param_1 >> 1);
    local_10[0].val3 = local_10[0].val2;
  }
  local_10[0].val0 = local_10[0].val2;
  local_10[0].val1 = local_10[0].val3;
  DsMix(local_10);
  return;
}



/* 80029a44 */
/* unresolved. invokes DsGetSector, DsPosToInt */


void resident_entry_80029a44(char param_1,undefined4 *param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  DslLOC aDStack_20 [4];
  
  uVar3 = 0;
  *(undefined4 *)(iGp00000034 + 0x28) = *param_2;
  *(undefined4 *)(iGp00000034 + 0x2c) = param_2[1];
  if (param_1 == '\x01') {
    uVar1 = *puGp00000038;
    *puGp00000038 = uVar1 | 0x1000000;
    if ((uVar1 & 0x10) != 0) {
      *puGp00000038 = uVar1 & 0xffffffef | 0x1000000;
    }
    DsGetSector(aDStack_20,3);
    uVar1 = DsPosToInt(aDStack_20);
    if (puGp00000038[9] == 0) {
      if (uVar1 != puGp00000038[4]) {
        uVar3 = 3;
      }
    }
    else if (uVar1 != puGp00000038[9] + 1) {
      uVar3 = 4;
    }
    puGp00000038[9] = uVar1;
    uVar1 = 0x200;
    if ((int)puGp00000038[5] < 0x200) {
      uVar1 = puGp00000038[5];
    }
    DsGetSector((void *)puGp00000038[6],uVar1);
    uVar2 = puGp00000038[5];
    puGp00000038[6] = puGp00000038[6] + uVar1 * 4;
    puGp00000038[5] = uVar2 - uVar1;
    if ((int)(uVar2 - uVar1) < 1) {
      resident_entry_800a3040(0);
      resident_entry_800a3190(9,0);
    }
  }
  else {
    uVar3 = 2;
  }
  if (uVar3 != 0) {
    puGp00000038[8] = 0xff;
    puGp00000038[0xd] = uVar3;
    *puGp00000038 = *puGp00000038 & 0xffffffef | 0x20;
    if (puGp00000038[9] != 0) {
      puGp00000038[4] = puGp00000038[9] + 1;
      puGp00000038[9] = 0;
    }
    resident_entry_800a3040(0);
    resident_entry_800a3190(9,0);
  }
  return;
}



/* 80029a48 */
/* unresolved. invokes DsGetSector, DsPosToInt */


void resident_entry_80029a48(char param_1,undefined4 *param_2)

{
  uint uVar1;
  int in_v1;
  uint uVar2;
  uint uVar3;
  DslLOC aDStack_20 [4];
  
  uVar3 = 0;
  *(undefined4 *)(in_v1 + 0x28) = *param_2;
  *(undefined4 *)(in_v1 + 0x2c) = param_2[1];
  if (param_1 == '\x01') {
    uVar1 = *puGp00000038;
    *puGp00000038 = uVar1 | 0x1000000;
    if ((uVar1 & 0x10) != 0) {
      *puGp00000038 = uVar1 & 0xffffffef | 0x1000000;
    }
    DsGetSector(aDStack_20,3);
    uVar1 = DsPosToInt(aDStack_20);
    if (puGp00000038[9] == 0) {
      if (uVar1 != puGp00000038[4]) {
        uVar3 = 3;
      }
    }
    else if (uVar1 != puGp00000038[9] + 1) {
      uVar3 = 4;
    }
    puGp00000038[9] = uVar1;
    uVar1 = 0x200;
    if ((int)puGp00000038[5] < 0x200) {
      uVar1 = puGp00000038[5];
    }
    DsGetSector((void *)puGp00000038[6],uVar1);
    uVar2 = puGp00000038[5];
    puGp00000038[6] = puGp00000038[6] + uVar1 * 4;
    puGp00000038[5] = uVar2 - uVar1;
    if ((int)(uVar2 - uVar1) < 1) {
      resident_entry_800a3040(0);
      resident_entry_800a3190(9,0);
    }
  }
  else {
    uVar3 = 2;
  }
  if (uVar3 != 0) {
    puGp00000038[8] = 0xff;
    puGp00000038[0xd] = uVar3;
    *puGp00000038 = *puGp00000038 & 0xffffffef | 0x20;
    if (puGp00000038[9] != 0) {
      puGp00000038[4] = puGp00000038[9] + 1;
      puGp00000038[9] = 0;
    }
    resident_entry_800a3040(0);
    resident_entry_800a3190(9,0);
  }
  return;
}



/* 80029bd8 */
/* upstream candidate. invokes DsGetSector, DsPosToInt */


void resident_kcd_stream_reader_80029bd8(void)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  DslLOC DStack_18;
  undefined uStack_14;
  byte bStack_13;
  byte bStack_12;
  
  uVar3 = 0x100;
  uVar1 = *puGp00000038;
  *puGp00000038 = uVar1 | 0x1000000;
  if ((uVar1 & 0x10) != 0) {
    *puGp00000038 = uVar1 & 0xffffffef | 0x1000000;
  }
  DsGetSector(&DStack_18,3);
  if ((~bStack_12 & 8) == 0) {
    uVar1 = DsPosToInt(&DStack_18);
    if ((*puGp00000038 & 0x1000) != 0) {
      uVar3 = (uint)bStack_13;
    }
    puGp00000038[5] = puGp00000038[0xb] - uVar1;
    puGp00000038[9] = uVar1;
    uVar2 = **(uint **)(iGp00000034 + 0x20);
    puGp00000038[0x11] = uVar2;
    uVar2 = uVar2 + 2;
    puGp00000038[0xf] = uVar2;
    puGp00000038[0xf] = uVar2 + (int)((puGp00000038[0xb] - uVar1) * 6) / 0xf;
    if ((uVar3 == 0) && ((*puGp00000038 & 0x4000) != 0)) {
      resident_entry_800a3450(uGp0000003c,0x81);
    }
    else if (((~*puGp00000038 & 0x400) != 0) &&
            (((~*puGp00000038 & 0x2000) != 0 || (uVar3 == *(byte *)((int)puGp00000038 + 0x1d))))) {
      resident_kcd_ring_put_8002b760(&uStack_14);
    }
    if ((int)puGp00000038[5] < 1) {
      resident_kcd_cd_mix_8002999c(1);
      resident_entry_800a3040(0);
      resident_entry_800a3190(9,0);
    }
  }
  return;
}



/* 80029bdc */
/* unresolved. invokes DsGetSector, DsPosToInt */


void resident_entry_80029bdc(uint *param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  DslLOC DStack_18;
  undefined uStack_14;
  byte local_13;
  byte local_12;
  
  uVar3 = 0x100;
  uVar1 = *param_1;
  *param_1 = uVar1 | 0x1000000;
  if ((uVar1 & 0x10) != 0) {
    *param_1 = uVar1 & 0xffffffef | 0x1000000;
  }
  DsGetSector(&DStack_18,3);
  if ((~local_12 & 8) == 0) {
    uVar1 = DsPosToInt(&DStack_18);
    if ((*puGp00000038 & 0x1000) != 0) {
      uVar3 = (uint)local_13;
    }
    puGp00000038[5] = puGp00000038[0xb] - uVar1;
    puGp00000038[9] = uVar1;
    uVar2 = **(uint **)(iGp00000034 + 0x20);
    puGp00000038[0x11] = uVar2;
    uVar2 = uVar2 + 2;
    puGp00000038[0xf] = uVar2;
    puGp00000038[0xf] = uVar2 + (int)((puGp00000038[0xb] - uVar1) * 6) / 0xf;
    if ((uVar3 == 0) && ((*puGp00000038 & 0x4000) != 0)) {
      resident_entry_800a3450(uGp0000003c,0x81);
    }
    else if (((~*puGp00000038 & 0x400) != 0) &&
            (((~*puGp00000038 & 0x2000) != 0 || (uVar3 == *(byte *)((int)puGp00000038 + 0x1d))))) {
      resident_kcd_ring_put_8002b760(&uStack_14);
    }
    if ((int)puGp00000038[5] < 1) {
      resident_kcd_cd_mix_8002999c(1);
      resident_entry_800a3040(0);
      resident_entry_800a3190(9,0);
    }
  }
  return;
}



/* 80029d70 */
/* unresolved. invokes DecDCToutSync */


void resident_entry_80029d70(char param_1,undefined4 *param_2)

{
  int iVar1;
  
  *(undefined4 *)(iGp00000034 + 0x28) = *param_2;
  *(undefined4 *)(iGp00000034 + 0x2c) = param_2[1];
  if (param_1 == '\x01') {
    if ((*(int *)(iGp00000034 + 0x24) == 0) || (iVar1 = DecDCToutSync(1), iVar1 == 0)) {
      resident_kcd_stream_reader_80029bd8();
    }
    else {
      uGp0000030c = 1;
    }
  }
  else {
    *(undefined4 *)(iGp00000038 + 0x34) = 5;
  }
  return;
}



/* 80029d74 */
/* unresolved. invokes DecDCToutSync */


void resident_entry_80029d74(char param_1,undefined4 *param_2)

{
  int iVar1;
  int in_v1;
  
  *(undefined4 *)(in_v1 + 0x28) = *param_2;
  *(undefined4 *)(in_v1 + 0x2c) = param_2[1];
  if (param_1 == '\x01') {
    if ((*(int *)(in_v1 + 0x24) == 0) || (iVar1 = DecDCToutSync(1), iVar1 == 0)) {
      resident_kcd_stream_reader_80029bd8();
    }
    else {
      uGp0000030c = 1;
    }
  }
  else {
    *(undefined4 *)(iGp00000038 + 0x34) = 5;
  }
  return;
}



/* 80029dfc */
/* upstream candidate. Purpose unresolved */


void resident_kcd_seek_80029dfc(void)

{
  undefined auStack_10 [8];
  
  uGp0000030c = 0;
  puGp00000038[8] = 0;
  *puGp00000038 = *puGp00000038 & 0xfcffefef | 0x80000000;
  resident_entry_800a5f68(puGp00000038[4],auStack_10);
  resident_entry_800a302c(resident_entry_8002a200);
  *(undefined4 *)(iGp00000034 + 0x28) = 0;
  *(undefined4 *)(iGp00000034 + 0x2c) = 0;
  *puGp0000003c = 0;
  resident_entry_800a3190(2,auStack_10);
  return;
}



/* 80029e74 */
/* unresolved. indirect call expression */


void resident_entry_80029e74(void)

{
  code *pcVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined auStack_10 [8];
  
  uVar2 = puGp00000038[8];
  if (uVar2 == 1) {
    puGp00000038[9] = 0;
    resident_entry_800a3040(resident_entry_80029a44);
    puGp00000038[8] = 2;
    resident_entry_800a3190(6,0);
    return;
  }
  if ((int)uVar2 < 2) {
    if (uVar2 == 0) {
      auStack_10[0] = 0xa0;
      puGp00000038[8] = 1;
      resident_entry_800a3190(0xe,auStack_10);
      return;
    }
  }
  else {
    if (uVar2 == 2) {
      puGp00000038[0xc] = 300;
      puGp00000038[8] = 3;
      *puGp00000038 = *puGp00000038 | 0x10;
      return;
    }
    if (uVar2 == 3) {
      if (0 < (int)puGp00000038[5]) {
        return;
      }
      *puGp00000038 = *puGp00000038 & 0x7effffff;
      resident_entry_800a302c(0);
      pcVar1 = (code *)puGp00000038[2];
      uVar3 = 0;
      goto joined_r0x80029f64;
    }
  }
  uVar2 = *puGp00000038;
  if ((uVar2 & 0x20) != 0) {
    *puGp00000038 = uVar2 & 0xffffffdf;
    resident_kcd_seek_80029dfc();
    return;
  }
  *puGp00000038 = uVar2 | 0x80;
  resident_entry_800a302c(0);
  pcVar1 = (code *)puGp00000038[2];
  uVar3 = 0xfffffffe;
joined_r0x80029f64:
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)(uVar3);
  }
  return;
}



/* 80029e78 */
/* unresolved. indirect call expression */


void resident_entry_80029e78(undefined4 param_1,undefined4 param_2,uint *param_3)

{
  code *pcVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined local_10 [8];
  
  uVar2 = param_3[8];
  if (uVar2 == 1) {
    param_3[9] = 0;
    resident_entry_800a3040(resident_entry_80029a44);
    puGp00000038[8] = 2;
    resident_entry_800a3190(6,0);
    return;
  }
  if ((int)uVar2 < 2) {
    if (uVar2 == 0) {
      local_10[0] = 0xa0;
      param_3[8] = 1;
      resident_entry_800a3190(0xe,local_10);
      return;
    }
  }
  else {
    if (uVar2 == 2) {
      param_3[0xc] = 300;
      param_3[8] = 3;
      *param_3 = *param_3 | 0x10;
      return;
    }
    if (uVar2 == 3) {
      if (0 < (int)param_3[5]) {
        return;
      }
      *param_3 = *param_3 & 0x7effffff;
      resident_entry_800a302c(0);
      pcVar1 = (code *)puGp00000038[2];
      uVar3 = 0;
      goto joined_r0x80029f64;
    }
  }
  uVar2 = *puGp00000038;
  if ((uVar2 & 0x20) != 0) {
    *puGp00000038 = uVar2 & 0xffffffdf;
    resident_kcd_seek_80029dfc();
    return;
  }
  *puGp00000038 = uVar2 | 0x80;
  resident_entry_800a302c(0);
  pcVar1 = (code *)puGp00000038[2];
  uVar3 = 0xfffffffe;
joined_r0x80029f64:
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)(uVar3);
  }
  return;
}



/* 80029fe4 */
/* unresolved. indirect call expression */


void resident_entry_80029fe4(void)

{
  code *pcVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined auStack_10 [8];
  
  uVar2 = puGp00000038[8];
  if (uVar2 == 0x20) {
    puGp00000038[9] = 0;
    resident_entry_800a3040(resident_entry_80029d70);
    puGp00000038[8] = 0x30;
    resident_entry_800a3190(0x1b,0);
    return;
  }
  if ((int)uVar2 < 0x21) {
    if (uVar2 == 0) {
      puGp00000038[8] = 0x10;
      resident_entry_800a3190(0xd,puGp00000038 + 7);
      return;
    }
    if (uVar2 == 0x10) {
      auStack_10[0] = 0xe8;
      puGp00000038[8] = 0x20;
      *puGp00000038 = *puGp00000038 | 0x1000;
      resident_entry_800a3190(0xe,auStack_10);
      return;
    }
  }
  else {
    if (uVar2 == 0x30) {
      resident_kcd_cd_mix_8002999c(0);
      puGp00000038[0xc] = 300;
      puGp00000038[8] = 0x40;
      *puGp00000038 = *puGp00000038 & 0xbfffffff | 0x10;
      return;
    }
    if (uVar2 == 0x40) {
      if (0 < (int)puGp00000038[5]) {
        uVar2 = *puGp00000038;
        if ((uVar2 & 0x40000000) == 0) {
          return;
        }
        if ((uVar2 & 0x2000000) != 0) {
          *puGp00000038 = uVar2 & 0xfcffffff;
          puGp00000038[8] = 0x30;
          resident_entry_800a3190(0x1b,0);
          return;
        }
        *puGp00000038 = uVar2 | 0x2000000;
        return;
      }
      *puGp00000038 = *puGp00000038 & 0x7effffff;
      resident_entry_800a302c(0);
      puGp00000038[1] = 0;
      *puGp0000003c = 0;
      pcVar1 = (code *)puGp00000038[2];
      uVar3 = 0;
      goto joined_r0x8002a128;
    }
  }
  uVar2 = *puGp00000038;
  if ((uVar2 & 0x20) != 0) {
    *puGp00000038 = uVar2 & 0xffffffdf;
    resident_kcd_seek_80029dfc();
    return;
  }
  *puGp00000038 = uVar2 | 0x80;
  resident_entry_800a302c(0);
  puGp00000038[1] = 0;
  *puGp0000003c = 0;
  pcVar1 = (code *)puGp00000038[2];
  uVar3 = 0xfffffffe;
joined_r0x8002a128:
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)(uVar3);
  }
  return;
}



/* 80029fe8 */
/* unresolved. indirect call expression */


void resident_entry_80029fe8(undefined4 param_1,undefined4 param_2,uint *param_3)

{
  code *pcVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined local_10 [8];
  
  uVar2 = param_3[8];
  if (uVar2 == 0x20) {
    param_3[9] = 0;
    resident_entry_800a3040(resident_entry_80029d70);
    puGp00000038[8] = 0x30;
    resident_entry_800a3190(0x1b,0);
    return;
  }
  if ((int)uVar2 < 0x21) {
    if (uVar2 == 0) {
      param_3[8] = 0x10;
      resident_entry_800a3190(0xd,param_3 + 7);
      return;
    }
    if (uVar2 == 0x10) {
      local_10[0] = 0xe8;
      param_3[8] = 0x20;
      *param_3 = *param_3 | 0x1000;
      resident_entry_800a3190(0xe,local_10);
      return;
    }
  }
  else {
    if (uVar2 == 0x30) {
      resident_kcd_cd_mix_8002999c(0);
      puGp00000038[0xc] = 300;
      puGp00000038[8] = 0x40;
      *puGp00000038 = *puGp00000038 & 0xbfffffff | 0x10;
      return;
    }
    if (uVar2 == 0x40) {
      if (0 < (int)param_3[5]) {
        uVar2 = *param_3;
        if ((uVar2 & 0x40000000) == 0) {
          return;
        }
        if ((uVar2 & 0x2000000) != 0) {
          *param_3 = uVar2 & 0xfcffffff;
          param_3[8] = 0x30;
          resident_entry_800a3190(0x1b,0);
          return;
        }
        *param_3 = uVar2 | 0x2000000;
        return;
      }
      *param_3 = *param_3 & 0x7effffff;
      resident_entry_800a302c(0);
      puGp00000038[1] = 0;
      *puGp0000003c = 0;
      pcVar1 = (code *)puGp00000038[2];
      uVar3 = 0;
      goto joined_r0x8002a128;
    }
  }
  uVar2 = *puGp00000038;
  if ((uVar2 & 0x20) != 0) {
    *puGp00000038 = uVar2 & 0xffffffdf;
    resident_kcd_seek_80029dfc();
    return;
  }
  *puGp00000038 = uVar2 | 0x80;
  resident_entry_800a302c(0);
  puGp00000038[1] = 0;
  *puGp0000003c = 0;
  pcVar1 = (code *)puGp00000038[2];
  uVar3 = 0xfffffffe;
joined_r0x8002a128:
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)(uVar3);
  }
  return;
}



/* 8002a200 */
/* unresolved. Purpose unresolved */


void resident_entry_8002a200(char param_1,undefined4 *param_2)

{
  *(undefined4 *)(iGp00000034 + 0x28) = *param_2;
  *(undefined4 *)(iGp00000034 + 0x2c) = param_2[1];
  if (param_1 == '\x05') {
    if ((~*puGp00000038 & 0x80) == 0) {
      return;
    }
    puGp00000038[8] = 0xff;
    puGp00000038[0xd] = 1;
    *puGp00000038 = *puGp00000038 & 0xffffffef | 0x20;
    if (puGp00000038[9] != 0) {
      puGp00000038[4] = puGp00000038[9] + 1;
      puGp00000038[9] = 0;
    }
  }
  else if (param_1 != '\x02') {
    return;
  }
  if ((code *)puGp00000038[3] != (code *)0x0) {
    (*(code *)puGp00000038[3])(param_2);
  }
  return;
}



/* 8002a204 */
/* unresolved. Purpose unresolved */


void resident_entry_8002a204(char param_1,undefined4 *param_2)

{
  int in_v1;
  
  *(undefined4 *)(in_v1 + 0x28) = *param_2;
  *(undefined4 *)(in_v1 + 0x2c) = param_2[1];
  if (param_1 == '\x05') {
    if ((~*puGp00000038 & 0x80) == 0) {
      return;
    }
    puGp00000038[8] = 0xff;
    puGp00000038[0xd] = 1;
    *puGp00000038 = *puGp00000038 & 0xffffffef | 0x20;
    if (puGp00000038[9] != 0) {
      puGp00000038[4] = puGp00000038[9] + 1;
      puGp00000038[9] = 0;
    }
  }
  else if (param_1 != '\x02') {
    return;
  }
  if ((code *)puGp00000038[3] != (code *)0x0) {
    (*(code *)puGp00000038[3])(param_2);
  }
  return;
}



/* 8002a2c0 */
/* upstream candidate. switch dispatch */


void resident_kcd_frame_8002a2c0(void)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  
  switch(*puGp00000034) {
  case 0:
    if ((*(byte *)(puGp00000034 + 10) & 0x10) != 0) {
      puGp00000034[3] = 4;
      resident_entry_8002b428();
      return;
    }
    uVar1 = resident_entry_800a2fec(1,puGp00000034 + 10);
    iVar3 = 0;
    if ((code *)puGp00000038[1] != (code *)0x0) {
      iVar3 = (*(code *)puGp00000038[1])(uVar1);
    }
    if ((*puGp00000038 & 0x10) == 0) {
      return;
    }
    if (iVar3 != 0) {
      return;
    }
    uVar2 = puGp00000038[0xc];
    puGp00000038[0xc] = uVar2 - 1;
    if (0 < (int)uVar2) {
      return;
    }
    puGp00000038[8] = 0xff;
    *puGp00000038 = *puGp00000038 & 0xffffffef | 0x20;
    resident_entry_800a3190(9,0);
    return;
  default:
    goto switchD_8002a2f8_caseD_1;
  case 2:
    iVar3 = resident_kcd_spin_up_8002b094(puGp00000034 + 10);
    if (iVar3 != 1) {
      return;
    }
    *puGp00000034 = 3;
    break;
  case 3:
    iVar3 = resident_kcd_spin_ready_8002b194(puGp00000034 + 10);
    if (iVar3 < 0) goto LAB_8002a478;
    if (iVar3 != 1) {
      return;
    }
    *puGp00000034 = 4;
    break;
  case 4:
    if ((*(byte *)(puGp00000034 + 10) & 0x10) != 0) {
      resident_entry_8002b428();
      return;
    }
    iVar3 = resident_kcd_read_index_8002ae0c();
    if (iVar3 == 1) {
      *puGp00000034 = 0;
      puGp00000034[1] = 0;
      return;
    }
    if (-1 < iVar3) {
      return;
    }
LAB_8002a478:
    *puGp00000034 = 2;
  }
  puGp00000034[1] = 0;
switchD_8002a2f8_caseD_1:
  return;
}



/* 8002a2c4 */
/* unresolved. switch dispatch */


void resident_entry_8002a2c4(void)

{
  undefined4 *in_v0;
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  
  switch(*in_v0) {
  case 0:
    if ((*(byte *)(puGp00000034 + 10) & 0x10) != 0) {
      puGp00000034[3] = 4;
      resident_entry_8002b428();
      return;
    }
    uVar1 = resident_entry_800a2fec(1,puGp00000034 + 10);
    iVar3 = 0;
    if ((code *)puGp00000038[1] != (code *)0x0) {
      iVar3 = (*(code *)puGp00000038[1])(uVar1);
    }
    if ((*puGp00000038 & 0x10) == 0) {
      return;
    }
    if (iVar3 != 0) {
      return;
    }
    uVar2 = puGp00000038[0xc];
    puGp00000038[0xc] = uVar2 - 1;
    if (0 < (int)uVar2) {
      return;
    }
    puGp00000038[8] = 0xff;
    *puGp00000038 = *puGp00000038 & 0xffffffef | 0x20;
    resident_entry_800a3190(9,0);
    return;
  default:
    goto switchD_8002a2f8_caseD_1;
  case 2:
    iVar3 = resident_kcd_spin_up_8002b094(puGp00000034 + 10);
    if (iVar3 != 1) {
      return;
    }
    *puGp00000034 = 3;
    break;
  case 3:
    iVar3 = resident_kcd_spin_ready_8002b194(puGp00000034 + 10);
    if (iVar3 < 0) goto LAB_8002a478;
    if (iVar3 != 1) {
      return;
    }
    *puGp00000034 = 4;
    break;
  case 4:
    if ((*(byte *)(puGp00000034 + 10) & 0x10) != 0) {
      resident_entry_8002b428();
      return;
    }
    iVar3 = resident_kcd_read_index_8002ae0c();
    if (iVar3 == 1) {
      *puGp00000034 = 0;
      puGp00000034[1] = 0;
      return;
    }
    if (-1 < iVar3) {
      return;
    }
LAB_8002a478:
    *puGp00000034 = 2;
  }
  puGp00000034[1] = 0;
switchD_8002a2f8_caseD_1:
  return;
}



/* 8002a498 */
/* unresolved. visible returns 0 */


undefined4 resident_entry_8002a498(int param_1)

{
  bool bVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  
  uVar4 = *puGp00000038;
  if ((uVar4 & 0x1000000) == 0) {
    bVar1 = false;
    if ((int)uVar4 < 0) {
      if ((~uVar4 & 0x40000000) != 0) {
        bVar1 = (int)puGp00000038[0xf] <= **(int **)(iGp00000034 + 0x20);
      }
      if ((~uVar4 & 0x40000010) == 0x40000010) {
        uVar4 = puGp00000038[0xc];
        puGp00000038[0xc] = uVar4 - 1;
        if (((~*(byte *)(iGp00000034 + 0x28) & 2) != 0) || ((int)(uVar4 - 1) < 1)) {
          bVar1 = true;
        }
      }
    }
    uVar2 = 0;
    if (bVar1) {
      resident_kcd_cd_mix_8002999c(1);
      puGp00000038[5] = 0;
      resident_entry_800a3040(0);
      *puGp00000038 = *puGp00000038 & 0x7fffffff;
      resident_entry_800a302c(0);
      puGp00000038[1] = 0;
      *puGp0000003c = 0;
      if ((code *)puGp00000038[2] != (code *)0x0) {
        (*(code *)puGp00000038[2])(0xffffffff);
      }
      iVar3 = resident_entry_800a3054(9,0,iGp00000034 + 0x28);
      uVar2 = 1;
      if (iVar3 == 0) {
        resident_entry_800a2ee4(0);
        uVar2 = 1;
      }
    }
  }
  else {
    if ((~uVar4 & 0x40000000) != 0) {
      puGp00000038[10] =
           puGp00000038[9] + ((int)((**(int **)(iGp00000034 + 0x20) - puGp00000038[0x11]) * 5) >> 1)
      ;
    }
    if ((*puGp00000038 & 0x10) != 0) {
      *puGp00000038 = *puGp00000038 & 0xffffffef;
    }
    if (((((int)puGp00000038[5] < 1) || ((int)puGp00000038[0xf] <= **(int **)(iGp00000034 + 0x20)))
        && (param_1 == 2)) && ((~*puGp00000038 & 0x40000000) != 0)) {
      resident_kcd_cd_mix_8002999c(1);
      puGp00000038[5] = 0;
      resident_entry_800a3040(0);
    }
    else {
      if (((*puGp00000038 & 0x40) == 0) || (param_1 != 2)) {
        if ((~*puGp00000038 & 0x40000000) != 0) {
          puGp00000038[0x10] =
               ((int)((puGp00000038[9] - puGp00000038[4]) * 6) / 0xf +
               **(int **)(iGp00000034 + 0x20)) - puGp00000038[0x11];
        }
        return 0;
      }
      uVar4 = *puGp00000038 & 0xffffffbf;
      *puGp00000038 = uVar4;
      if ((~uVar4 & 0x40000000) != 0) {
        *puGp00000038 = uVar4 | 0x40000000;
      }
    }
    resident_entry_800a3190(9,0);
    uVar2 = 1;
  }
  return uVar2;
}



/* 8002a49c */
/* unresolved. visible returns 0 */


undefined4 resident_entry_8002a49c(int param_1,uint *param_2)

{
  bool bVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  
  uVar4 = *param_2;
  if ((uVar4 & 0x1000000) == 0) {
    bVar1 = false;
    if ((int)uVar4 < 0) {
      if ((~uVar4 & 0x40000000) != 0) {
        bVar1 = (int)param_2[0xf] <= **(int **)(iGp00000034 + 0x20);
      }
      if ((~uVar4 & 0x40000010) == 0x40000010) {
        uVar4 = param_2[0xc];
        param_2[0xc] = uVar4 - 1;
        if (((~*(byte *)(iGp00000034 + 0x28) & 2) != 0) || ((int)(uVar4 - 1) < 1)) {
          bVar1 = true;
        }
      }
    }
    uVar2 = 0;
    if (bVar1) {
      resident_kcd_cd_mix_8002999c(1);
      puGp00000038[5] = 0;
      resident_entry_800a3040(0);
      *puGp00000038 = *puGp00000038 & 0x7fffffff;
      resident_entry_800a302c(0);
      puGp00000038[1] = 0;
      *puGp0000003c = 0;
      if ((code *)puGp00000038[2] != (code *)0x0) {
        (*(code *)puGp00000038[2])(0xffffffff);
      }
      iVar3 = resident_entry_800a3054(9,0,iGp00000034 + 0x28);
      uVar2 = 1;
      if (iVar3 == 0) {
        resident_entry_800a2ee4(0);
        uVar2 = 1;
      }
    }
  }
  else {
    if ((~uVar4 & 0x40000000) != 0) {
      param_2[10] = param_2[9] + ((int)((**(int **)(iGp00000034 + 0x20) - param_2[0x11]) * 5) >> 1);
    }
    if ((*puGp00000038 & 0x10) != 0) {
      *puGp00000038 = *puGp00000038 & 0xffffffef;
    }
    if (((((int)puGp00000038[5] < 1) || ((int)puGp00000038[0xf] <= **(int **)(iGp00000034 + 0x20)))
        && (param_1 == 2)) && ((~*puGp00000038 & 0x40000000) != 0)) {
      resident_kcd_cd_mix_8002999c(1);
      puGp00000038[5] = 0;
      resident_entry_800a3040(0);
    }
    else {
      if (((*puGp00000038 & 0x40) == 0) || (param_1 != 2)) {
        if ((~*puGp00000038 & 0x40000000) != 0) {
          puGp00000038[0x10] =
               ((int)((puGp00000038[9] - puGp00000038[4]) * 6) / 0xf +
               **(int **)(iGp00000034 + 0x20)) - puGp00000038[0x11];
        }
        return 0;
      }
      uVar4 = *puGp00000038 & 0xffffffbf;
      *puGp00000038 = uVar4;
      if ((~uVar4 & 0x40000000) != 0) {
        *puGp00000038 = uVar4 | 0x40000000;
      }
    }
    resident_entry_800a3190(9,0);
    uVar2 = 1;
  }
  return uVar2;
}



/* 8002a79c */
/* upstream candidate. indirect call expression / visible returns 0xffffffff, 0, 1 */


undefined4 resident_kcd_request_start_8002a79c(uint *param_1,uint param_2,undefined4 param_3,code *param_4,uint param_5)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  if (*piGp00000034 != 0) {
    return 0xffffffff;
  }
  iVar1 = resident_entry_800a2fec(1,piGp00000034 + 10);
  if (iVar1 != 2) {
    return 0;
  }
  if (-1 < (int)*param_1) {
    *puGp0000003c = 0;
    (*param_4)(0xfffffffd);
    return 1;
  }
  piGp00000034[9] = 0;
  *puGp00000038 = 0;
  uVar2 = param_1[1];
  puGp00000038[0x10] = 0;
  puGp00000038[0xd] = 0;
  puGp00000038[2] = (uint)param_4;
  puGp00000038[4] = uVar2;
  uVar2 = *param_1 >> 0x1b & 3;
  iVar1 = *(int *)piGp00000034[8];
  if (uVar2 == 1) {
    puGp00000038[3] = (uint)resident_entry_80029fe4;
    puGp00000038[1] = (uint)resident_entry_8002a498;
    puGp00000038[6] = param_2;
    *(undefined *)(puGp00000038 + 7) = 1;
    *puGp00000038 = *puGp00000038 | 0x2000;
    *(byte *)((int)puGp00000038 + 0x1d) = (byte)(*param_1 >> 0x13) & 0x1f;
    uVar2 = (*param_1 & 0x7ffff) << (*param_1 >> 0x18 & 7);
    puGp00000038[5] = uVar2;
    puGp00000038[0xb] = (puGp00000038[4] + uVar2) - 1;
    if ((param_5 & 0x800) != 0) {
      piGp00000034[9] = 1;
    }
LAB_8002ab5c:
    resident_kcd_ring_init_8002b610(param_2,param_3,(param_5 & 0x2000) != 0);
    resident_kcd_ring_clear_8002b6d0();
    uVar2 = iVar1 + 2;
    puGp00000038[0xf] = uVar2;
    uVar2 = uVar2 + (int)(puGp00000038[5] * 6) / 0xf;
  }
  else {
    if (uVar2 < 2) {
      if (uVar2 != 0) {
        return 0xffffffff;
      }
      puGp00000038[3] = (uint)resident_entry_80029e74;
      puGp00000038[1] = 0;
      puGp00000038[6] = param_2;
      puGp00000038[5] = *param_1 & 0x7ffff;
      iVar1 = (*param_1 & 0x7ffff) - 1;
      if (iVar1 < 0) {
        iVar1 = (*param_1 & 0x7ffff) + 0x1fe;
      }
      puGp00000038[0xb] = puGp00000038[4] + (iVar1 >> 9);
      goto LAB_8002abb0;
    }
    if (uVar2 != 2) {
      if (uVar2 != 3) {
        return 0xffffffff;
      }
      resident_kcd_cd_mix_8002999c(1);
      if ((param_5 & 0x1000) == 0) {
        if ((param_5 & 0x4000) != 0) {
          uVar2 = *puGp00000038 | 0x8000;
          goto LAB_8002aab4;
        }
      }
      else {
        uVar2 = *puGp00000038 | 0x4000;
LAB_8002aab4:
        *puGp00000038 = uVar2;
      }
      if ((param_5 & 0x800) != 0) {
        piGp00000034[9] = 1;
      }
      puGp00000038[3] = (uint)resident_entry_80029fe4;
      puGp00000038[1] = (uint)resident_entry_8002a498;
      *(undefined *)(puGp00000038 + 7) = 1;
      puGp00000038[6] = param_2;
      *puGp00000038 = *puGp00000038 | 0x2000;
      *(byte *)((int)puGp00000038 + 0x1d) = (byte)(*param_1 >> 0x13) & 0x1f;
      uVar2 = (*param_1 & 0x7ffff) << (*param_1 >> 0x18 & 7);
      puGp00000038[5] = uVar2;
      puGp00000038[0xb] = (puGp00000038[4] + uVar2) - 1;
      goto LAB_8002ab5c;
    }
    resident_kcd_cd_mix_8002999c(1);
    if ((param_5 & 0x1000) != 0) {
      *puGp00000038 = *puGp00000038 | 0x4000;
    }
    puGp00000038[3] = (uint)resident_entry_80029fe4;
    puGp00000038[1] = (uint)resident_entry_8002a498;
    *(undefined *)(puGp00000038 + 7) = 1;
    *puGp00000038 = *puGp00000038 | 0x400;
    *(byte *)((int)puGp00000038 + 0x1d) = (byte)(*param_1 >> 0x13) & 0x1f;
    uVar3 = (*param_1 & 0x7ffff) << (*param_1 >> 0x18 & 7);
    puGp00000038[5] = uVar3;
    uVar2 = iVar1 + 2;
    puGp00000038[0xf] = uVar2;
    puGp00000038[0xb] = (puGp00000038[4] + uVar3) - 1;
    uVar2 = uVar2 + (int)(uVar3 * 6) / 0xf;
  }
  puGp00000038[0xf] = uVar2;
LAB_8002abb0:
  resident_kcd_seek_80029dfc();
  return 1;
}



/* 8002abe0 */
/* upstream candidate. visible returns 0xffffffff */


uint resident_kcd_pause_8002abe0(int param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar1 = *puGp00000038;
  uVar3 = ~uVar1;
  uVar2 = uVar1 >> 0x1e & 1;
  if (-1 < (int)uVar1) {
    return 0xffffffff;
  }
  if (param_1 != 0) {
    uVar3 = uVar1;
  }
  if ((uVar3 & 0x40000000) == 0) {
    *puGp00000038 = uVar1 | 0x40;
    return uVar2;
  }
  return uVar2;
}



/* 8002ac3c */
/* upstream candidate. Purpose unresolved */


bool resident_kcd_stop_8002ac3c(int param_1)

{
  bool bVar1;
  int iVar2;
  undefined4 uVar3;
  
  resident_entry_800a3040(0);
  resident_entry_800a302c(0);
  *puGp00000038 = 0;
  puGp00000038[1] = 0;
  puGp00000038[8] = 0;
  *puGp0000003c = 0;
  resident_kcd_cd_mix_8002999c(1);
  iVar2 = resident_entry_800a2fec(1,iGp00000034 + 0x28);
  bVar1 = false;
  if (iVar2 == 2) {
    uVar3 = 9;
    if ((param_1 != 0) && (uVar3 = 8, param_1 == 1)) {
      uVar3 = 7;
    }
    iVar2 = resident_entry_800a3054(uVar3,0,iGp00000034 + 0x28);
    bVar1 = iVar2 != 0;
  }
  return bVar1;
}



/* 8002acd4 */
/* upstream candidate. loop / visible returns 1 / invokes CdSearchFile, printf */


undefined4 resident_kcd_find_files_8002acd4(char **param_1,int param_2,uint param_3,u_long *param_4)

{
  uint uVar1;
  uint *puVar2;
  CdlFILE *pCVar3;
  int iVar4;
  CdlFILE CStack_38;
  
  iVar4 = 0;
  if (0 < param_2) {
    do {
      pCVar3 = CdSearchFile(&CStack_38,*param_1);
      iVar4 = iVar4 + 1;
      if (pCVar3 == (CdlFILE *)0x0) {
                    /* WARNING: Subroutine does not return */
        printf(s_ERR___File_Not_Found___s__8001038c,*param_1);
      }
      param_1 = param_1 + 1;
      uVar1 = param_3 + 3 & 3;
      puVar2 = (uint *)((param_3 + 3) - uVar1);
      *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | (uint)CStack_38.pos >> (3 - uVar1) * 8;
      uVar1 = param_3 & 3;
      *(uint *)(param_3 - uVar1) =
           *(uint *)(param_3 - uVar1) & 0xffffffffU >> (4 - uVar1) * 8 |
           (int)CStack_38.pos << uVar1 * 8;
      param_3 = param_3 + 4;
      *param_4 = CStack_38.size;
      param_4 = param_4 + 1;
    } while (iVar4 < param_2);
  }
  return 1;
}



/* 8002ad30 */
/* listing expression. visible returns 0xffffffff / body: return 0xffffffff; */


undefined4 resident_return_0xffffffff_8002ad30(void)

{
  return 0xffffffff;
}



/* 8002ad38 */
/* unresolved. loop / visible returns 1 / invokes CdSearchFile, printf */


undefined4 resident_entry_8002ad38(void)

{
  uint uVar1;
  uint *puVar2;
  CdlFILE *pCVar3;
  char **unaff_s0;
  int unaff_s1;
  uint unaff_s2;
  u_long *unaff_s3;
  int unaff_s4;
  int unaff_s5;
  CdlLOC param_5;
  u_long param_6;
  
  do {
    unaff_s0 = unaff_s0 + 1;
    uVar1 = unaff_s2 + 3 & 3;
    puVar2 = (uint *)((unaff_s2 + 3) - uVar1);
    *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | (uint)param_5 >> (3 - uVar1) * 8;
    uVar1 = unaff_s2 & 3;
    *(uint *)(unaff_s2 - uVar1) =
         *(uint *)(unaff_s2 - uVar1) & 0xffffffffU >> (4 - uVar1) * 8 | (int)param_5 << uVar1 * 8;
    unaff_s2 = unaff_s2 + 4;
    *unaff_s3 = param_6;
    unaff_s3 = unaff_s3 + 1;
    if (unaff_s4 <= unaff_s1) {
      return 1;
    }
    pCVar3 = CdSearchFile((CdlFILE *)&stack0x00000010,*unaff_s0);
    unaff_s1 = unaff_s1 + 1;
  } while (pCVar3 != (CdlFILE *)0x0);
                    /* WARNING: Subroutine does not return */
  printf((char *)(unaff_s5 + 0x38c),*unaff_s0);
}



/* 8002ad90 */
/* upstream candidate. loop / visible returns 1 / invokes CdRead, CdReadSync */


undefined4 resident_kcd_read_blocking_8002ad90(int param_1,undefined4 param_2,u_long *param_3)

{
  int iVar1;
  u_char auStack_18 [8];
  
  do {
    iVar1 = resident_entry_800a32c4(2,param_2,iGp00000034 + 0x28);
  } while (iVar1 == 0);
  do {
    iVar1 = CdRead(param_1,param_3,0x80);
  } while (iVar1 == 0);
  CdReadSync(0,auStack_18);
  return 1;
}



/* 8002ae0c */
/* upstream candidate. loop / invokes DsPosToInt, printf */


int resident_kcd_read_index_8002ae0c(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  
  piGp00000304 = piGp00000044;
  piGp00000308 = piGp00000044 + 0x800;
  resident_entry_800a302c(0);
  resident_entry_800a3470(0);
  resident_entry_800a3040(0);
  iVar1 = resident_kcd_find_files_8002acd4(&PTR_s__ACE_BPH_1_800b0380,4,0x800c1368,0x800c1378);
  if (iVar1 < 1) {
    *(undefined4 *)(iGp00000034 + 0xc) = 5;
  }
  else {
    resident_kcd_read_blocking_8002ad90(4,0x800c1368,piGp00000304);
    resident_kcd_read_blocking_8002ad90(4,0x800c136c,piGp00000308);
    piVar2 = piGp00000304;
    if ((*piGp00000304 != 0x45334341) || (piVar2 = piGp00000308, *piGp00000308 != 0x45334341)) {
      *(undefined4 *)(iGp00000034 + 0xc) = 5;
                    /* WARNING: Subroutine does not return */
      printf(s_KCD___Error_ID__08x_____08x_800103d8,*piVar2,0x45334341);
    }
    iVar1 = DsPosToInt((DslLOC *)0x800c1370);
    *(int *)(iGp00000034 + 0x10) = iVar1;
    iVar1 = DsPosToInt((DslLOC *)0x800c1374);
    iVar3 = 0;
    *(int *)(iGp00000034 + 0x14) = iVar1;
    *(int **)(iGp00000034 + 0x18) = piGp00000304 + 5;
    *(int **)(iGp00000034 + 0x1c) = piGp00000308 + 5;
    iVar4 = piGp00000304[4];
    iVar1 = *(int *)(iGp00000034 + 0x10);
    if (0 < iVar4) {
      piVar2 = piGp00000304 + 6;
      do {
        iVar3 = iVar3 + 1;
        *piVar2 = *piVar2 + iVar1;
        piVar2 = piVar2 + 2;
      } while (iVar3 < iVar4);
    }
    iVar4 = piGp00000308[4];
    iVar1 = *(int *)(iGp00000034 + 0x14);
    iVar3 = 0;
    if (0 < iVar4) {
      piVar2 = (int *)(*(int *)(iGp00000034 + 0x1c) + 4);
      do {
        iVar3 = iVar3 + 1;
        *piVar2 = *piVar2 + iVar1;
        piVar2 = piVar2 + 2;
      } while (iVar3 < iVar4);
    }
    *(undefined4 *)(iGp00000034 + 0xc) = 0;
    if (piGp00000308[1] != 0) {
      *(int *)(iGp00000034 + 0xc) = piGp00000308[1];
    }
    if (piGp00000304[2] != 0x427) {
                    /* WARNING: Subroutine does not return */
      *(undefined4 *)(iGp00000034 + 0xc) = 5;
      printf(s_KCD___Error_SBCODE_____08x_800103f8,0x427);
    }
    if (piGp00000308[2] != 0x19990427) {
                    /* WARNING: Subroutine does not return */
      *(undefined4 *)(iGp00000034 + 0xc) = 5;
      printf(s_KCD___Error_SPCODE_____08x_80010414,0x19990427);
    }
    iVar1 = 1;
  }
  return iVar1;
}



/* 8002aed4 */
/* listing expression. visible returns 1 / body: return 1; */


undefined4 resident_return_1_8002aed4(void)

{
  return 1;
}



/* 8002aedc */
/* unresolved. loop / visible returns 1 / invokes DsPosToInt, printf */


undefined4 resident_entry_8002aedc(int param_1)

{
  int iVar1;
  int in_v1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int unaff_s0;
  
  if (*piGp00000308 != in_v1) {
    *(undefined4 *)(iGp00000034 + 0xc) = 5;
                    /* WARNING: Subroutine does not return */
    printf((char *)(param_1 + 0x3d8),*piGp00000308,0x45334341);
  }
  iVar1 = DsPosToInt((DslLOC *)(unaff_s0 + 8));
  *(int *)(iGp00000034 + 0x10) = iVar1;
  iVar1 = DsPosToInt((DslLOC *)(unaff_s0 + 0xc));
  iVar3 = 0;
  *(int *)(iGp00000034 + 0x14) = iVar1;
  *(int *)(iGp00000034 + 0x18) = iGp00000304 + 0x14;
  *(int **)(iGp00000034 + 0x1c) = piGp00000308 + 5;
  iVar4 = *(int *)(iGp00000304 + 0x10);
  iVar1 = *(int *)(iGp00000034 + 0x10);
  if (0 < iVar4) {
    piVar2 = (int *)(iGp00000304 + 0x18);
    do {
      iVar3 = iVar3 + 1;
      *piVar2 = *piVar2 + iVar1;
      piVar2 = piVar2 + 2;
    } while (iVar3 < iVar4);
  }
  iVar4 = piGp00000308[4];
  iVar1 = *(int *)(iGp00000034 + 0x14);
  iVar3 = 0;
  if (0 < iVar4) {
    piVar2 = (int *)(*(int *)(iGp00000034 + 0x1c) + 4);
    do {
      iVar3 = iVar3 + 1;
      *piVar2 = *piVar2 + iVar1;
      piVar2 = piVar2 + 2;
    } while (iVar3 < iVar4);
  }
  *(undefined4 *)(iGp00000034 + 0xc) = 0;
  if (piGp00000308[1] != 0) {
    *(int *)(iGp00000034 + 0xc) = piGp00000308[1];
  }
  if (*(int *)(iGp00000304 + 8) == 0x427) {
    if (piGp00000308[2] == 0x19990427) {
      return 1;
    }
                    /* WARNING: Subroutine does not return */
    *(undefined4 *)(iGp00000034 + 0xc) = 5;
    printf(s_KCD___Error_SPCODE_____08x_80010414,0x19990427);
  }
                    /* WARNING: Subroutine does not return */
  *(undefined4 *)(iGp00000034 + 0xc) = 5;
  printf(s_KCD___Error_SBCODE_____08x_800103f8,0x427);
}



/* 8002b034 */
/* upstream candidate. loop / invokes VSync */


void resident_kcd_init_8002b034(undefined4 param_1)

{
  int iVar1;
  
  puGp00000034[8] = param_1;
  *puGp00000034 = 0;
  puGp00000034[1] = 0;
  puGp00000034[3] = 0;
  puGp00000034[2] = 0;
  puGp00000034[9] = 0;
  resident_kcd_cd_volume_800299d8(0xff,0);
  while (iVar1 = resident_kcd_read_index_8002ae0c(), iVar1 == 0) {
    VSync(0);
  }
  return;
}



/* 8002b094 */
/* upstream candidate. visible returns 0 */


undefined4 resident_kcd_spin_up_8002b094(byte *param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  uVar1 = 1;
  if ((*param_1 & 0x10) == 0) {
    iVar2 = resident_entry_800a2fec(1,param_1);
    uVar1 = 0;
    if (iVar2 == 2) {
      iVar2 = *(int *)(iGp00000034 + 4);
      if (iVar2 == 1) {
        iVar2 = resident_entry_800a3054(8,0,param_1);
        if (iVar2 == 0) {
          return 0;
        }
        *(undefined4 *)(iGp00000034 + 4) = 2;
      }
      else if (iVar2 < 2) {
        if (iVar2 != 0) {
          return 0;
        }
        uGp000002fc = 0;
        iVar2 = resident_entry_800a32c4(0xe,&uGp000002fc,param_1);
        if (iVar2 == 0) {
          return 0;
        }
        *(undefined4 *)(iGp00000034 + 4) = 1;
      }
      else {
        if (iVar2 != 2) {
          return 0;
        }
        resident_entry_800a32c4(1,0,param_1);
      }
      uVar1 = 0;
    }
  }
  return uVar1;
}



/* 8002b194 */
/* upstream candidate. switch dispatch / visible returns 0xffffffff, 0, 0xfffffffe, 1 */


undefined4 resident_kcd_spin_ready_8002b194(byte *param_1)

{
  int iVar1;
  
  if ((((*param_1 & 1) != 0) && ((param_1[1] & 0x40) != 0)) ||
     (((*param_1 & 4) != 0 && ((param_1[1] & 4) != 0)))) {
    *(undefined4 *)(iGp00000034 + 0xc) = 5;
    return 0xffffffff;
  }
  if ((*param_1 & 0x10) != 0) {
    *(undefined4 *)(iGp00000034 + 4) = 0;
    *(undefined4 *)(iGp00000034 + 0xc) = 4;
  }
  iVar1 = resident_entry_800a2fec(1,param_1);
  if (iVar1 != 2) {
    return 0;
  }
  switch(*(undefined4 *)(iGp00000034 + 4)) {
  case 0:
    if ((~*param_1 & 0x10) != 0) {
      *(undefined4 *)(iGp00000034 + 4) = 1;
      *(undefined4 *)(iGp00000034 + 0xc) = 0;
      *(undefined4 *)(iGp00000034 + 8) = **(undefined4 **)(iGp00000034 + 0x20);
    }
    goto LAB_8002b2f8;
  case 1:
    if (*(int *)(iGp00000034 + 8) + 0xb4 < **(int **)(iGp00000034 + 0x20)) {
      *(undefined4 *)(iGp00000034 + 0xc) = 4;
      return 0xfffffffe;
    }
    if ((*param_1 & 2) != 0) {
      *(undefined4 *)(iGp00000034 + 4) = 2;
    }
LAB_8002b2f8:
    resident_entry_800a32c4(1,0,param_1);
    return 0;
  case 2:
    iVar1 = resident_entry_800a32c4(0x13,0,param_1);
    if (iVar1 != 0) {
      *(undefined4 *)(iGp00000034 + 4) = 3;
    }
    break;
  case 3:
    uGp00000300 = 0;
    uGp00000301 = 2;
    uGp00000302 = 0;
    uGp00000303 = 0;
    iVar1 = resident_entry_800a3054(2,&uGp00000300,param_1);
    if (iVar1 != 0) {
      *(undefined4 *)(iGp00000034 + 4) = 4;
    }
    break;
  case 4:
    iVar1 = resident_entry_800a3054(0x15,0,param_1);
    if (iVar1 != 0) {
      *(undefined4 *)(iGp00000034 + 4) = 5;
    }
    break;
  case 5:
    iVar1 = resident_entry_800a3054(1,0,param_1);
    if (iVar1 != 0) {
      *(undefined4 *)(iGp00000034 + 4) = 6;
    }
    break;
  case 6:
    uGp000002fd = 0x80;
    iVar1 = resident_entry_800a3054(0xe,&uGp000002fd,param_1);
    if (iVar1 != 0) {
      *(undefined4 *)(iGp00000034 + 4) = 7;
      *(undefined4 *)(iGp00000034 + 8) = **(undefined4 **)(iGp00000034 + 0x20);
    }
    break;
  case 7:
    if (*(int *)(iGp00000034 + 8) + 3 < **(int **)(iGp00000034 + 0x20)) {
      return 1;
    }
  }
  return 0;
}



/* 8002b428 */
/* unresolved. Purpose unresolved */


void resident_entry_8002b428(void)

{
  if (*piGp00000034 == 0) {
    resident_kcd_stop_8002ac3c(1);
    *piGp00000034 = 2;
    piGp00000034[1] = 0;
  }
  return;
}



/* 8002b42c */
/* unresolved. Purpose unresolved */


void resident_entry_8002b42c(void)

{
  int *in_v0;
  
  if (*in_v0 == 0) {
    resident_kcd_stop_8002ac3c(1);
    *puGp00000034 = 2;
    puGp00000034[1] = 0;
  }
  return;
}



/* 8002b46c */
/* upstream candidate. visible returns 0, 1 */


undefined4 resident_kcd_lid_closed_8002b46c(void)

{
  int iVar1;
  
  if ((*(byte *)(piGp00000034 + 10) & 0x10) != 0) {
    return 0;
  }
  if (piGp00000034[3] - 1U < 2) {
    if (*piGp00000034 != 2) {
      return 0;
    }
    if (piGp00000034[1] != 2) {
      return 0;
    }
    iVar1 = resident_entry_800a3054(7,0,piGp00000034 + 10);
    if (iVar1 != 0) {
      *piGp00000034 = 0;
      piGp00000034[1] = 0;
      return 1;
    }
  }
  return 0;
}



/* 8002b470 */
/* unresolved. visible returns 0, 1 */


undefined4 resident_entry_8002b470(undefined4 param_1,undefined4 param_2,int *param_3)

{
  int iVar1;
  
  if ((*(byte *)(param_3 + 10) & 0x10) != 0) {
    return 0;
  }
  if (param_3[3] - 1U < 2) {
    if (*param_3 != 2) {
      return 0;
    }
    if (param_3[1] != 2) {
      return 0;
    }
    iVar1 = resident_entry_800a3054(7,0,param_3 + 10);
    if (iVar1 != 0) {
      *puGp00000034 = 0;
      puGp00000034[1] = 0;
      return 1;
    }
  }
  return 0;
}



/* 8002b504 */
/* upstream candidate. Purpose unresolved */


int resident_disc_number_8002b504(void)

{
  int iVar1;
  
  iVar1 = *(int *)(iGp00000034 + 0xc);
  if (iVar1 == 5) {
    iVar1 = -1;
  }
  return iVar1;
}



/* 8002b528 */
/* upstream candidate. Purpose unresolved */


bool resident_kcd_drive_state_8002b528(void)

{
  undefined uVar1;
  int iVar2;
  
  iVar2 = *piGp00000034;
  uVar1 = 2;
  if (iVar2 == 2) {
    if (piGp00000034[1] != 2) {
      return true;
    }
  }
  else {
    if (iVar2 != 3) {
      return iVar2 == 4;
    }
    uVar1 = 3;
    if (piGp00000034[1] != 0) {
      uVar1 = 1;
    }
  }
  return (bool)uVar1;
}



/* 8002b558 */
/* unresolved. Purpose unresolved */


bool resident_entry_8002b558(int param_1)

{
  undefined uVar1;
  int in_v1;
  
  if (param_1 != 3) {
    return param_1 == 4;
  }
  uVar1 = 3;
  if (*(int *)(in_v1 + 4) != 0) {
    uVar1 = 1;
  }
  return (bool)uVar1;
}



/* 8002b56c */
/* unresolved. Purpose unresolved */


undefined4 resident_entry_8002b56c(void)

{
  undefined4 uVar1;
  int in_v1;
  
  uVar1 = 3;
  if (*(int *)(in_v1 + 4) != 0) {
    uVar1 = 1;
  }
  return uVar1;
}



/* 8002b588 */
/* upstream candidate. body: return *puGp00000038; */


undefined4 resident_kcd_stream_flags_8002b588(void)

{
  return *puGp00000038;
}



/* 8002b59c */
/* upstream candidate. body: return *(undefined4 *)(iGp00000038 + 0x40); */


undefined4 resident_stream_played_8002b59c(void)

{
  return *(undefined4 *)(iGp00000038 + 0x40);
}



/* 8002b5b0 */
/* upstream candidate. Purpose unresolved */


uint * resident_stream_face_record_8002b5b0(void)

{
  uint uVar1;
  
  uVar1 = (uint)*(byte *)(iGp00000038 + 0x1d);
  if (uVar1 < 0x20) {
    if ((*puGp0000003c & 1 << (uVar1 & 0x1f)) != 0) {
      return puGp0000003c + uVar1 * 4 + 1;
    }
  }
  return (uint *)0x0;
}



/* 8002b5fc */
/* upstream candidate. body: return *(undefined4 *)(iGp00000038 + 0x18); */


undefined4 resident_stream_position_8002b5fc(void)

{
  return *(undefined4 *)(iGp00000038 + 0x18);
}



/* 8002b610 */
/* upstream candidate. invokes trap */


void resident_kcd_ring_init_8002b610(int param_1,int param_2,int param_3)

{
  int iVar1;
  
  iVar1 = 0x918;
  if (param_3 == 0) {
    iVar1 = 0x800;
  }
  if (iVar1 == 0) {
    trap(0x1c00);
  }
  if ((iVar1 == -1) && (param_2 == -0x80000000)) {
    trap(0x1800);
  }
  *puGp00000040 = 8;
  puGp00000040[4] = param_1;
  puGp00000040[2] = param_3;
  puGp00000040[6] = 0;
  puGp00000040[10] = 0;
  puGp00000040[0xd] = 0;
  puGp00000040[0xe] = 0;
  puGp00000040[3] = param_2 / iVar1;
  puGp00000040[5] = param_1 + (param_2 / iVar1) * 0x20;
  puGp00000040[7] = param_1;
  puGp00000040[1] = iVar1 + -0x20 >> 2;
  puGp00000040[8] = puGp00000040[5];
  puGp00000040[9] = 0xffffffff;
  puGp00000040[0xb] = puGp00000040[7];
  puGp00000040[0xc] = puGp00000040[8];
  puGp00000040[0xf] = puGp00000040[7];
  puGp00000040[0x10] = puGp00000040[8];
  return;
}



/* 8002b6d0 */
/* upstream candidate. loop */


void resident_kcd_ring_clear_8002b6d0(void)

{
  int iVar1;
  int iVar2;
  undefined *puVar3;
  
  puVar3 = (undefined *)piGp00000040[4];
  iVar1 = *piGp00000040;
  iVar2 = 0;
  if (0 < piGp00000040[3]) {
    do {
      *puVar3 = 0;
      iVar2 = iVar2 + 1;
      puVar3 = puVar3 + iVar1 * 4;
    } while (iVar2 < piGp00000040[3]);
  }
  return;
}



/* 8002b718 */
/* upstream candidate. loop / visible returns 1, 0 */


undefined4 resident_kcd_ring_release_8002b718(char *param_1)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  
  bVar1 = param_1[2];
  iVar3 = *piGp00000040;
  iVar2 = 0;
  if (bVar1 != 0) {
    do {
      iVar2 = iVar2 + 1;
      if (*param_1 != '\x02') {
        return 1;
      }
      *param_1 = '\0';
      param_1 = param_1 + iVar3;
    } while (iVar2 < (int)(uint)bVar1);
  }
  return 0;
}



/* 8002b748 */
/* unresolved. loop / visible returns 0, 1 */


undefined4 resident_entry_8002b748(byte *param_1,int param_2,int param_3,uint param_4)

{
  int in_v1;
  
  do {
    *param_1 = 0;
    param_1 = param_1 + param_3;
    if (param_2 <= in_v1) {
      return 0;
    }
    in_v1 = in_v1 + 1;
  } while (*param_1 == param_4);
  return 1;
}



/* 8002b760 */
/* upstream candidate. loop / invokes DsGetSector */


void resident_kcd_ring_put_8002b760(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined *puVar5;
  int iVar6;
  undefined4 *madr;
  undefined4 *puVar7;
  int iVar8;
  
  madr = (undefined4 *)piGp00000040[0xb];
  if ((*(char *)madr != '\x02') && (*(char *)madr != '\x04')) {
    DsGetSector(madr,*piGp00000040);
    if (*(char *)madr == '\x01') {
      puVar7 = madr;
      if (piGp00000040[9] == (uint)*(ushort *)((int)madr + 6)) {
        if (piGp00000040[10] + 1U != (uint)*(byte *)((int)madr + 1)) {
          return;
        }
      }
      else {
        if (*(char *)((int)madr + 1) != '\0') {
          return;
        }
        puVar1 = (undefined4 *)piGp00000040[7];
        piGp00000040[0xb] = (int)puVar1;
        piGp00000040[0xc] = piGp00000040[8];
        if (piGp00000040[3] < (int)(piGp00000040[6] + (uint)*(byte *)((int)madr + 2))) {
          *(char *)madr = '\x04';
          piGp00000040[7] = piGp00000040[4];
          puVar1 = (undefined4 *)piGp00000040[7];
          piGp00000040[6] = 0;
          piGp00000040[0xb] = (int)puVar1;
          piGp00000040[8] = piGp00000040[5];
          piGp00000040[0xc] = piGp00000040[5];
          if (*(char *)puVar1 == '\x02') {
            return;
          }
        }
        piGp00000040[9] = (uint)*(ushort *)((int)madr + 6);
        if (madr != puVar1) {
          puVar7 = (undefined4 *)piGp00000040[7];
          iVar3 = 0;
          if (0 < *piGp00000040) {
            do {
              uVar2 = *madr;
              madr = madr + 1;
              *puVar1 = uVar2;
              iVar3 = iVar3 + 1;
              puVar1 = puVar1 + 1;
            } while (iVar3 < *piGp00000040);
          }
        }
      }
      iVar3 = piGp00000040[1];
      iVar8 = *piGp00000040;
      piGp00000040[10] = (uint)*(byte *)((int)puVar7 + 1);
      DsGetSector((void *)piGp00000040[0xc],iVar3);
      if (piGp00000040[10] + 1U == (uint)*(byte *)((int)puVar7 + 2)) {
        puVar5 = (undefined *)piGp00000040[7];
        iVar6 = piGp00000040[8];
        iVar4 = 0;
        if (0 < (int)(piGp00000040[10] + 1U)) {
          do {
            *puVar5 = 2;
            puVar5 = puVar5 + iVar8 * 4;
            iVar4 = iVar4 + 1;
            iVar6 = iVar6 + iVar3 * 4;
          } while (iVar4 < (int)(uint)*(byte *)((int)puVar7 + 2));
        }
        piGp00000040[0xd] = piGp00000040[0xd] + 1;
        iVar3 = piGp00000040[6] + (uint)*(byte *)((int)puVar7 + 2);
        piGp00000040[6] = iVar3;
        if (iVar3 < piGp00000040[3]) {
          piGp00000040[7] = (int)puVar5;
          piGp00000040[8] = iVar6;
        }
        else {
          piGp00000040[6] = 0;
          piGp00000040[7] = piGp00000040[4];
          piGp00000040[8] = piGp00000040[5];
        }
        piGp00000040[0xb] = piGp00000040[7];
        piGp00000040[0xc] = piGp00000040[8];
      }
      else {
        piGp00000040[0xb] = piGp00000040[0xb] + iVar8 * 4;
        piGp00000040[0xc] = piGp00000040[0xc] + iVar3 * 4;
      }
    }
    else {
      *(char *)madr = '\0';
    }
  }
  return;
}



/* 8002b764 */
/* unresolved. loop / invokes DsGetSector */


void resident_entry_8002b764(undefined4 param_1,int *param_2)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined *puVar5;
  int iVar6;
  undefined4 *madr;
  undefined4 *puVar7;
  int iVar8;
  
  madr = (undefined4 *)param_2[0xb];
  if ((*(char *)madr != '\x02') && (*(char *)madr != '\x04')) {
    DsGetSector(madr,*param_2);
    if (*(char *)madr == '\x01') {
      puVar7 = madr;
      if (piGp00000040[9] == (uint)*(ushort *)((int)madr + 6)) {
        if (piGp00000040[10] + 1U != (uint)*(byte *)((int)madr + 1)) {
          return;
        }
      }
      else {
        if (*(char *)((int)madr + 1) != '\0') {
          return;
        }
        puVar1 = (undefined4 *)piGp00000040[7];
        piGp00000040[0xb] = (int)puVar1;
        piGp00000040[0xc] = piGp00000040[8];
        if (piGp00000040[3] < (int)(piGp00000040[6] + (uint)*(byte *)((int)madr + 2))) {
          *(char *)madr = '\x04';
          piGp00000040[7] = piGp00000040[4];
          puVar1 = (undefined4 *)piGp00000040[7];
          piGp00000040[6] = 0;
          piGp00000040[0xb] = (int)puVar1;
          piGp00000040[8] = piGp00000040[5];
          piGp00000040[0xc] = piGp00000040[5];
          if (*(char *)puVar1 == '\x02') {
            return;
          }
        }
        piGp00000040[9] = (uint)*(ushort *)((int)madr + 6);
        if (madr != puVar1) {
          puVar7 = (undefined4 *)piGp00000040[7];
          iVar3 = 0;
          if (0 < *piGp00000040) {
            do {
              uVar2 = *madr;
              madr = madr + 1;
              *puVar1 = uVar2;
              iVar3 = iVar3 + 1;
              puVar1 = puVar1 + 1;
            } while (iVar3 < *piGp00000040);
          }
        }
      }
      iVar3 = piGp00000040[1];
      iVar8 = *piGp00000040;
      piGp00000040[10] = (uint)*(byte *)((int)puVar7 + 1);
      DsGetSector((void *)piGp00000040[0xc],iVar3);
      if (piGp00000040[10] + 1U == (uint)*(byte *)((int)puVar7 + 2)) {
        puVar5 = (undefined *)piGp00000040[7];
        iVar6 = piGp00000040[8];
        iVar4 = 0;
        if (0 < (int)(piGp00000040[10] + 1U)) {
          do {
            *puVar5 = 2;
            puVar5 = puVar5 + iVar8 * 4;
            iVar4 = iVar4 + 1;
            iVar6 = iVar6 + iVar3 * 4;
          } while (iVar4 < (int)(uint)*(byte *)((int)puVar7 + 2));
        }
        piGp00000040[0xd] = piGp00000040[0xd] + 1;
        iVar3 = piGp00000040[6] + (uint)*(byte *)((int)puVar7 + 2);
        piGp00000040[6] = iVar3;
        if (iVar3 < piGp00000040[3]) {
          piGp00000040[7] = (int)puVar5;
          piGp00000040[8] = iVar6;
        }
        else {
          piGp00000040[6] = 0;
          piGp00000040[7] = piGp00000040[4];
          piGp00000040[8] = piGp00000040[5];
        }
        piGp00000040[0xb] = piGp00000040[7];
        piGp00000040[0xc] = piGp00000040[8];
      }
      else {
        piGp00000040[0xb] = piGp00000040[0xb] + iVar8 * 4;
        piGp00000040[0xc] = piGp00000040[0xc] + iVar3 * 4;
      }
    }
    else {
      *(char *)madr = '\0';
    }
  }
  return;
}



/* 8002b9ec */
/* upstream candidate. loop / visible returns 0, 1 */


undefined4 resident_kcd_ring_get_8002b9ec(int *param_1,int *param_2)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  char cVar4;
  uint uVar5;
  uint *puVar6;
  uint *puVar7;
  char *pcVar8;
  
  if ((puGp00000038[8] == 0x40) && (0 < piGp00000040[0xd])) {
    pcVar8 = (char *)piGp00000040[0xf];
    cVar4 = *pcVar8;
    if (cVar4 == '\x04') {
      *pcVar8 = '\0';
      pcVar8 = (char *)piGp00000040[4];
      piGp00000040[0xf] = (int)pcVar8;
      piGp00000040[0xe] = 0;
      piGp00000040[0x10] = piGp00000040[5];
      cVar4 = *pcVar8;
    }
    if (cVar4 == '\x02') {
      if ((*puGp00000038 & 0x8000) != 0) {
        puVar7 = (uint *)(pcVar8 + 0x10);
        uVar5 = 0;
        puVar6 = puGp0000003c + (uint)*(byte *)((int)puGp00000038 + 0x1d) * 4 + 1;
        *puGp0000003c = *puGp0000003c | 1 << (*(byte *)((int)puGp00000038 + 0x1d) & 0x1f);
        do {
          uVar2 = *puVar7;
          puVar7 = puVar7 + 1;
          uVar5 = uVar5 + 1;
          *puVar6 = uVar2;
          puVar6 = puVar6 + 1;
        } while (uVar5 < 4);
      }
      *param_2 = piGp00000040[0xf];
      *param_1 = piGp00000040[0x10];
      bVar1 = pcVar8[2];
      iVar3 = piGp00000040[0xe];
      piGp00000040[0xe] = iVar3 + (uint)bVar1;
      if ((int)(iVar3 + (uint)bVar1) < piGp00000040[3]) {
        iVar3 = 0;
        if (pcVar8[2] != '\0') {
          do {
            piGp00000040[0xf] = piGp00000040[0xf] + *piGp00000040 * 4;
            piGp00000040[0x10] = piGp00000040[0x10] + piGp00000040[1] * 4;
            iVar3 = iVar3 + 1;
          } while (iVar3 < (int)(uint)(byte)pcVar8[2]);
        }
      }
      else {
        piGp00000040[0xe] = 0;
        piGp00000040[0xf] = piGp00000040[4];
        piGp00000040[0x10] = piGp00000040[5];
      }
      piGp00000040[0xd] = piGp00000040[0xd] + -1;
      return 0;
    }
  }
  else if ((*puGp00000038 & 0x8000) != 0) {
    *puGp0000003c = *puGp0000003c & ~(1 << (*(byte *)((int)puGp00000038 + 0x1d) & 0x1f));
  }
  return 1;
}



/* 8002bbe0 */
/* upstream candidate. loop / visible returns 0 / invokes printf */


undefined4 resident_kcd_ring_free_8002bbe0(byte *param_1)

{
  byte bVar1;
  int iVar2;
  byte *pbVar3;
  
  iVar2 = 0;
  bVar1 = param_1[2];
  pbVar3 = param_1;
  if (bVar1 != 0) {
    do {
      if (*pbVar3 != 2) {
                    /* WARNING: Subroutine does not return */
        printf(s_ERR___KCdStFreeRing__d___08x__08_80010430,iVar2,param_1,pbVar3,(uint)*pbVar3,
               (uint)pbVar3[1],(uint)pbVar3[2]);
      }
      *pbVar3 = 0;
      iVar2 = iVar2 + 1;
      pbVar3 = pbVar3 + *piGp00000040 * 4;
    } while (iVar2 < (int)(uint)bVar1);
  }
  return 0;
}



/* 8002bc30 */
/* unresolved. invokes printf / body: printf(s___08x_80010464,*(undefined4 *)(iGp00000040 + 0x2c)); */


void resident_entry_8002bc30(void)

{
                    /* WARNING: Subroutine does not return */
  printf(s___08x_80010464,*(undefined4 *)(iGp00000040 + 0x2c));
}



/* 8002bc44 */
/* unresolved. visible returns 1 / invokes StopCallback / body: FUN_800a32c4(9,0,iGp00000034 + 0x28); StopCallback(); return 1; */


undefined4 resident_entry_8002bc44(void)

{
  resident_entry_800a32c4(9,0,iGp00000034 + 0x28);
  StopCallback();
  return 1;
}



/* 8002bca4 */
/* upstream candidate. visible returns 0 */


undefined4 resident_stream_ring_mark_8002bca4(void)

{
  if (*(int *)(iGp00000038 + 0x20) == 0x40) {
    return *(undefined4 *)(iGp00000040 + 0x34);
  }
  return 0;
}



/* 8002bcd8 */
/* upstream candidate. Purpose unresolved */


void resident_kcd_requests_init_8002bcd8(void)

{
  resident_kcd_init_8002b034(iGp000002ec + 0x20);
  puGp00000048[0x59] = 0xff;
  *puGp00000048 = 0;
  puGp00000048[1] = 0;
  puGp00000048[0x52] = 0;
  puGp00000048[0x58] = 0;
  puGp00000048[0x5a] = 1;
  puGp00000048[0x5b] = 0;
  puGp00000048[0x5e] = 0;
  return;
}



/* 8002bcdc */
/* unresolved. Purpose unresolved */


void resident_entry_8002bcdc(int param_1)

{
  resident_kcd_init_8002b034(param_1 + 0x20);
  puGp00000048[0x59] = 0xff;
  *puGp00000048 = 0;
  puGp00000048[1] = 0;
  puGp00000048[0x52] = 0;
  puGp00000048[0x58] = 0;
  puGp00000048[0x5a] = 1;
  puGp00000048[0x5b] = 0;
  puGp00000048[0x5e] = 0;
  return;
}



/* 8002bd28 */
/* upstream candidate. body: *(undefined4 *)(iGp00000048 + 0x160) = param_1; return; */


void resident_req_stereo_set_8002bd28(undefined4 param_1)

{
  *(undefined4 *)(iGp00000048 + 0x160) = param_1;
  return;
}



/* 8002bd34 */
/* upstream candidate. Purpose unresolved */


void resident_req_volume_set_8002bd34(int param_1)

{
  int iVar1;
  
  iVar1 = param_1;
  if (param_1 < 0) {
    iVar1 = 0;
  }
  if (0xff < param_1) {
    iVar1 = 0xff;
  }
  *(int *)(iGp00000048 + 0x164) = iVar1;
  return;
}



/* 8002bd5c */
/* upstream candidate. body: FUN_800299d8(*(undefined4 *)(iGp00000048 + 0x164),*(undefined4 *)(iGp00000048 + 0x160)); return; */


void resident_req_volume_apply_8002bd5c(void)

{
  resident_kcd_cd_volume_800299d8(*(undefined4 *)(iGp00000048 + 0x164),*(undefined4 *)(iGp00000048 + 0x160));
  return;
}



/* 8002bd60 */
/* unresolved. body: int in_v0; FUN_800299d8(*(undefined4 *)(in_v0 + 0x164),*(undefined4 *)(in_v0 + 0x160)); return; */


void resident_entry_8002bd60(void)

{
  int in_v0;
  
  resident_kcd_cd_volume_800299d8(*(undefined4 *)(in_v0 + 0x164),*(undefined4 *)(in_v0 + 0x160));
  return;
}



/* 8002bd88 */
/* upstream candidate. body: return *(undefined4 *)(iGp00000048 + 0x160); */


undefined4 resident_req_stereo_8002bd88(void)

{
  return *(undefined4 *)(iGp00000048 + 0x160);
}



/* 8002bd9c */
/* upstream candidate. body: return *(undefined4 *)(iGp00000048 + 0x164); */


undefined4 resident_req_volume_8002bd9c(void)

{
  return *(undefined4 *)(iGp00000048 + 0x164);
}



/* 8002bdb0 */
/* unresolved. body: *(undefined4 *)(iGp00000048 + 0x168) = 1; *(undefined4 *)(iGp00000048 + 0x16c) = param_1; return; */


void resident_entry_8002bdb0(undefined4 param_1)

{
  *(undefined4 *)(iGp00000048 + 0x168) = 1;
  *(undefined4 *)(iGp00000048 + 0x16c) = param_1;
  return;
}



/* 8002bdc4 */
/* upstream candidate. visible returns 1 / body: return 1; */


undefined4 resident_kcd_cmd_none_8002bdc4(void)

{
  return 1;
}



/* 8002bdcc */
/* upstream candidate. Purpose unresolved */


int resident_kcd_cmd_stop_8002bdcc(int param_1)

{
  int iVar1;
  
  *(undefined4 *)(iGp00000048 + 0x174) = 0xffffffff;
  iVar1 = resident_kcd_stop_8002ac3c(*(undefined4 *)(param_1 + 4));
  if (iVar1 != 0) {
    *(undefined4 *)(iGp00000048 + 0x178) = 0;
  }
  return iVar1;
}



/* 8002be14 */
/* upstream candidate. visible returns 1, 0 */


undefined4 resident_kcd_cmd_stream_8002be14(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  if (*(char *)(param_1 + 1) == '\0') {
    *(int *)(iGp00000048 + 0x174) = (int)*(short *)(param_1 + 2);
    *(undefined4 *)(iGp00000048 + 0x168) = 0;
    uVar1 = resident_kcd_entry_8002995c((int)*(short *)(param_1 + 2));
    iVar2 = resident_kcd_request_start_8002a79c(uVar1,*(undefined4 *)(param_1 + 4),0,resident_entry_8002bdb0,0);
    if (iVar2 == 1) {
      *(undefined *)(param_1 + 1) = 1;
    }
  }
  else if ((*(char *)(param_1 + 1) == '\x01') && (*(int *)(iGp00000048 + 0x168) != 0)) {
    if (*(int *)(iGp00000048 + 0x16c) != -2) {
      *(undefined4 *)(iGp00000048 + 0x174) = 0xffffffff;
      return 1;
    }
    *(undefined *)(param_1 + 1) = 0;
  }
  return 0;
}



/* 8002bee4 */
/* upstream candidate. visible returns 0, 1 / invokes trap */


/* WARNING: Removing unreachable block (ram,0x8002c008) */

undefined4 resident_kcd_cmd_voice_8002bee4(int param_1)

{
  byte bVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  short *psVar5;
  uint uVar6;
  int iVar7;
  uint local_18;
  int local_14;
  
  if (*(int *)(iGp00000048 + 0x178) != 0) {
    return 0;
  }
  bVar1 = *(byte *)(param_1 + 1);
  psVar5 = *(short **)(param_1 + 4);
  if (bVar1 == 1) {
    uVar6 = resident_kcd_stream_flags_8002b588();
    if ((uVar6 & 0x1000000) == 0) {
      *(undefined4 *)(iGp00000048 + 0x170) = *(undefined4 *)(iGp000002ec + 0x20);
    }
    else {
      iVar4 = (int)psVar5[2];
      iVar3 = *(int *)(iGp000002ec + 0x20) - *(int *)(iGp00000048 + 0x170);
      if (iVar4 == 0) {
        iVar7 = iVar3 * 0xff >> 7;
      }
      else {
        iVar3 = iVar3 * 0xff;
        iVar7 = iVar3 / iVar4;
        if (iVar4 == 0) {
          trap(0x1c00);
        }
        if ((iVar4 == -1) && (iVar3 == -0x80000000)) {
          trap(0x1800);
        }
      }
      iVar3 = iVar7;
      if (iVar7 < 0) {
        iVar3 = 0;
      }
      if (0xff < iVar7) {
        iVar3 = 0xff;
        *(undefined *)(param_1 + 1) = 2;
      }
      *(int *)(iGp00000048 + 0x164) = iVar3;
      resident_kcd_cd_volume_800299d8(iVar3,*(undefined4 *)(iGp00000048 + 0x160));
    }
    if (*(int *)(iGp00000048 + 0x168) == 0) {
      return 0;
    }
  }
  else {
    if (1 < bVar1) {
      if (bVar1 != 2) {
        return 0;
      }
      if (*(int *)(iGp00000048 + 0x168) == 0) {
        return 0;
      }
      if (*(int *)(iGp00000048 + 0x16c) == -2) {
        *(undefined *)(param_1 + 1) = 0;
        return 0;
      }
      if (*(int *)(psVar5 + 4) != 0) {
        *(undefined *)(param_1 + 1) = 0;
        *(undefined4 *)(param_1 + 4) = *(undefined4 *)(psVar5 + 4);
        return 0;
      }
      *(undefined4 *)(iGp00000048 + 0x174) = 0xffffffff;
      return 1;
    }
    if (bVar1 != 0) {
      return 0;
    }
    if (psVar5[1] == 0) {
      *(undefined4 *)(iGp00000048 + 0x164) = 0xff;
    }
    else {
      *(undefined4 *)(iGp00000048 + 0x164) = 0;
    }
    resident_kcd_cd_volume_800299d8(*(undefined4 *)(iGp00000048 + 0x164),*(undefined4 *)(iGp00000048 + 0x160));
    uVar6 = (uint)*psVar5;
    if (*(int *)(param_1 + 8) == 0) {
      uVar6 = uVar6 & 0xffffefff;
    }
    *(uint *)(iGp00000048 + 0x174) = uVar6;
    puVar2 = (uint *)resident_kcd_entry_8002995c(uVar6);
    local_14 = puVar2[1] + (int)psVar5[3];
    local_18 = *puVar2 & 0xfff80000 |
               (*puVar2 & 0x7ffff) - ((int)psVar5[3] >> (*(byte *)((int)puVar2 + 3) & 7)) & 0x7ffff;
    *(undefined4 *)(iGp00000048 + 0x168) = 0;
    iVar3 = resident_kcd_request_start_8002a79c(&local_18,0,0,resident_entry_8002bdb0,(uint)((uVar6 & 0x1000) != 0) << 0xc);
    if (iVar3 != 1) {
      return 0;
    }
    if (psVar5[1] != 0) {
      *(undefined *)(param_1 + 1) = 1;
      *(undefined4 *)(iGp00000048 + 0x170) = *(undefined4 *)(iGp000002ec + 0x20);
      return 0;
    }
  }
  *(undefined *)(param_1 + 1) = 2;
  return 0;
}



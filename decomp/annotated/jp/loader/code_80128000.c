/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 80128048 */
/* unresolved. invokes SetIntrMask */


undefined4 loader_entry_80128048(uint param_1)

{
  undefined4 uVar1;
  uint uVar2;
  
  DAT_80193060 = SetIntrMask(0);
  DAT_80193054 = 0;
  DAT_80193050 = 0;
  uVar2 = param_1 & 7;
  if (uVar2 == 1) {
LAB_80128118:
    *DAT_8019303c = 0x401;
    *DAT_8019304c = *DAT_8019304c | 0x800;
    *DAT_80193030 = 0x2000000;
    *DAT_80193030 = 0x1000000;
  }
  else {
    if (uVar2 < 2) {
      if (uVar2 != 0) goto LAB_80128164;
    }
    else {
      if (uVar2 == 3) goto LAB_80128118;
      if (uVar2 != 5) goto LAB_80128164;
    }
    *DAT_8019303c = 0x401;
    *DAT_8019304c = *DAT_8019304c | 0x800;
    *DAT_80193030 = 0;
    loader_entry_8012892c(0x801c9d48,0,0x100);
    loader_entry_8012892c(0x801c9e50,0,0x1800);
  }
LAB_80128164:
  SetIntrMask(DAT_80193060);
  uVar1 = 0;
  if ((param_1 & 7) == 0) {
    uVar1 = loader_entry_8012844c(param_1);
  }
  return uVar1;
}



/* 80128198 */
/* unresolved. loop / visible returns 0xffffffff, 0, 1 */


uint loader_entry_80128198(int param_1)

{
  int iVar1;
  uint uVar2;
  
  if (param_1 == 0) {
    loader_entry_801282d4();
    do {
      if (DAT_80193050 == DAT_80193054) {
        while (((*DAT_8019303c & 0x1000000) != 0 || ((*DAT_80193030 & 0x4000000) == 0))) {
          iVar1 = loader_entry_80128308();
          if (iVar1 != 0) {
            return 0xffffffff;
          }
        }
        return 0;
      }
      loader_entry_80127de8();
      iVar1 = loader_entry_80128308();
    } while (iVar1 == 0);
    return 0xffffffff;
  }
  uVar2 = DAT_80193050 - DAT_80193054 & 0x3f;
  if (uVar2 != 0) {
    loader_entry_80127de8();
  }
  if (((*DAT_8019303c & 0x1000000) == 0) && ((*DAT_80193030 & 0x4000000) != 0)) {
    return uVar2;
  }
  if (uVar2 != 0) {
    return uVar2;
  }
  return 1;
}



/* 801282d4 */
/* unresolved. invokes VSync */


void loader_entry_801282d4(void)

{
  int iVar1;
  
  iVar1 = VSync(-1);
  DAT_80193064 = iVar1 + 0xf0;
  DAT_80193068 = 0;
  return;
}



/* 80128308 */
/* unresolved. visible returns 0 / invokes VSync, printf */


undefined4 loader_entry_80128308(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = VSync(-1);
  iVar1 = DAT_80193068;
  if ((iVar2 <= DAT_80193064) && (DAT_80193068 = DAT_80193068 + 1, iVar1 < 0xf0001)) {
    return 0;
  }
                    /* WARNING: Subroutine does not return */
  printf(s_GPU_timeout_que__d_stat__08x_chc_80122ae8,DAT_80193050 - DAT_80193054 & 0x3f,
         *DAT_80193030,*DAT_8019303c,*DAT_80193034);
}



/* 801283ac */
/* unresolved. visible returns 0xffffffff / invokes SetIntrMask */


undefined4 loader_entry_801283ac(void)

{
  DAT_80193060 = SetIntrMask(0);
  DAT_80193054 = 0;
  DAT_80193050 = 0;
  *DAT_8019303c = 0x401;
  *DAT_8019304c = *DAT_8019304c | 0x800;
  *DAT_80193030 = 0x2000000;
  *DAT_80193030 = 0x1000000;
  SetIntrMask(DAT_80193060);
  return 0xffffffff;
}



/* 80128438 */
/* listing expression. visible returns 0 / body: return 0; */


undefined4 loader_return_0_80128438(void)

{
  return 0;
}



/* 8012844c */
/* unresolved. Purpose unresolved */


undefined8 loader_entry_8012844c(uint param_1)

{
  uint *puVar1;
  undefined4 uVar2;
  uint *puVar3;
  
  *DAT_80193030 = 0x10000007;
  puVar1 = DAT_80193030;
  puVar3 = (uint *)0xe1000000;
  if (((uint)*DAT_8019302c & 0xffffff) == 2) {
    if ((param_1 & 8) == 0) {
      uVar2 = 1;
    }
    else {
      uVar2 = 2;
      *DAT_80193030 = 0x9000001;
      puVar3 = puVar1;
    }
  }
  else {
    *DAT_8019302c = (uint *)(*DAT_80193030 & 0x3fff | 0xe1001000);
    uVar2 = 0;
    puVar3 = *DAT_8019302c;
  }
  return CONCAT44(puVar3,uVar2);
}



/* 801284ec */
/* unresolved. loop / visible returns 0xffffffff, 0 / invokes DMACallback, VSync */


undefined4 loader_entry_801284ec(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  uint uVar2;
  
  loader_entry_80125d2c(s_LoadImage2_80122b1c,param_1);
  iVar1 = VSync(-1);
  DAT_80193064 = iVar1 + 0xf0;
  DAT_80193068 = 0;
  uVar2 = *DAT_8019303c;
  while (((uVar2 & 0x1000000) != 0 || ((*DAT_80193030 & 0x4000000) == 0))) {
    iVar1 = loader_entry_80128308();
    if (iVar1 != 0) {
      return 0xffffffff;
    }
    uVar2 = *DAT_8019303c;
  }
  DMACallback(2,loader_entry_80128904);
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 0x20))(param_1,param_2);
  return 0;
}



/* 801285d8 */
/* unresolved. loop / visible returns 0xffffffff, 0 / invokes DMACallback, VSync */


undefined4 loader_entry_801285d8(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  uint uVar2;
  
  loader_entry_80125d2c(s_StoreImage_80122a40,param_1);
  iVar1 = VSync(-1);
  DAT_80193064 = iVar1 + 0xf0;
  DAT_80193068 = 0;
  uVar2 = *DAT_8019303c;
  while (((uVar2 & 0x1000000) != 0 || ((*DAT_80193030 & 0x4000000) == 0))) {
    iVar1 = loader_entry_80128308();
    if (iVar1 != 0) {
      return 0xffffffff;
    }
    uVar2 = *DAT_8019303c;
  }
  DMACallback(2,loader_entry_80128904);
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 0x1c))(param_1,param_2);
  return 0;
}



/* 801286c4 */
/* unresolved. loop / visible returns 0xffffffff / invokes DMACallback, VSync */


undefined4 loader_entry_801286c4(undefined4 *param_1,uint param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  
  loader_entry_80125d2c(s_MoveImage_80122a4c,param_1);
  iVar1 = VSync(-1);
  DAT_80193064 = iVar1 + 0xf0;
  DAT_80193068 = 0;
  uVar2 = *DAT_8019303c;
  while (((uVar2 & 0x1000000) != 0 || ((*DAT_80193030 & 0x4000000) == 0))) {
    iVar1 = loader_entry_80128308();
    if (iVar1 != 0) {
      return 0xffffffff;
    }
    uVar2 = *DAT_8019303c;
  }
  DMACallback(2,loader_entry_80128904);
  uVar3 = 0xffffffff;
  if (*(short *)(param_1 + 1) != 0) {
    if (*(short *)((int)param_1 + 6) == 0) {
      uVar3 = 0xffffffff;
    }
    else {
      DAT_80192fcc = param_3 << 0x10 | param_2 & 0xffff;
      DAT_80192fc8 = *param_1;
      DAT_80192fd0 = param_1[1];
      (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 0x18))(&DAT_80192fc0);
      uVar3 = 0;
    }
  }
  return uVar3;
}



/* 80128808 */
/* unresolved. loop / visible returns 0xffffffff, 0 / invokes DMACallback, VSync */


undefined4 loader_entry_80128808(undefined4 param_1)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  
  if (1 < DAT_80192f2a) {
    uVar1 = (*(code *)PTR_printf_80192f24)(s_DrawOTag__08x_____80122a88,param_1);
    return uVar1;
  }
  iVar2 = VSync(-1);
  DAT_80193064 = iVar2 + 0xf0;
  DAT_80193068 = 0;
  uVar3 = *DAT_8019303c;
  while (((uVar3 & 0x1000000) != 0 || ((*DAT_80193030 & 0x4000000) == 0))) {
    iVar2 = loader_entry_80128308();
    if (iVar2 != 0) {
      return 0xffffffff;
    }
    uVar3 = *DAT_8019303c;
  }
  DMACallback(2,loader_entry_80128904);
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 0x18))(param_1);
  return 0;
}



/* 80128810 */
/* unresolved. loop / visible returns 0xffffffff, 0 / invokes DMACallback, VSync */


undefined4 loader_entry_80128810(undefined4 param_1)

{
  uint in_v0;
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  
  if (1 < in_v0) {
    uVar1 = (*(code *)PTR_printf_80192f24)(s_DrawOTag__08x_____80122a88,param_1);
    return uVar1;
  }
  iVar2 = VSync(-1);
  DAT_80193064 = iVar2 + 0xf0;
  DAT_80193068 = 0;
  uVar3 = *DAT_8019303c;
  while (((uVar3 & 0x1000000) != 0 || ((*DAT_80193030 & 0x4000000) == 0))) {
    iVar2 = loader_entry_80128308();
    if (iVar2 != 0) {
      return 0xffffffff;
    }
    uVar3 = *DAT_8019303c;
  }
  DMACallback(2,loader_entry_80128904);
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_80192f20 + 0x18))(param_1);
  return 0;
}



/* 80128904 */
/* unresolved. invokes DMACallback / body: DMACallback(2,FUN_80127de8); return; */


void loader_entry_80128904(void)

{
  DMACallback(2,loader_entry_80127de8);
  return;
}



/* 8012892c */
/* unresolved. loop */


void loader_entry_8012892c(undefined *param_1,undefined param_2,int param_3)

{
  int iVar1;
  
  iVar1 = param_3 + -1;
  if (param_3 != 0) {
    do {
      *param_1 = param_2;
      iVar1 = iVar1 + -1;
      param_1 = param_1 + 1;
    } while (iVar1 != -1);
  }
  return;
}



/* 80128958 */
/* existing catalogue symbol. body: (*(code *)&LAB_000000a0)(); return; */


void GPU_cw(void)

{
  (*(code *)&LAB_000000a0)();
  return;
}



/* 80128968 */
/* existing catalogue symbol. loop */


void * memcpy(uchar *param_1,uchar *param_2,int param_3)

{
  uchar uVar1;
  uchar *puVar2;
  uchar *puVar3;
  
  puVar2 = (uchar *)0x0;
  if ((param_1 != (uchar *)0x0) && (puVar2 = param_1, puVar3 = param_1, 0 < param_3)) {
    do {
      uVar1 = *param_2;
      param_2 = param_2 + 1;
      param_3 = param_3 + -1;
      *puVar3 = uVar1;
      puVar3 = puVar3 + 1;
    } while (0 < param_3);
  }
  return puVar2;
}



/* 801289a8 */
/* existing catalogue symbol. invokes prnt */


int printf(char *fmt,...)

{
  int iVar1;
  undefined4 in_a1;
  undefined4 in_a2;
  undefined4 in_a3;
  undefined4 local_res4;
  undefined4 local_res8;
  undefined4 local_resc;
  
  local_res4 = in_a1;
  local_res8 = in_a2;
  local_resc = in_a3;
  iVar1 = prnt(1,fmt,&local_res4);
  return iVar1;
}



/* 801289e8 */
/* existing catalogue symbol. switch dispatch / loop / invokes PRNT_OBJ_168, PRNT_OBJ_244, PRNT_OBJ_334, PRNT_OBJ_3B4, PRNT_OBJ_3C8, PRNT_OBJ_3CC, PRNT_OBJ_46C, PRNT_OBJ_65C, PRNT_OBJ_664, PRNT_OBJ_7C, _putchar, _putchar_flash, memchr, trap */


void prnt(undefined4 param_1,byte *param_2,int **param_3)

{
  byte bVar1;
  uchar uVar2;
  bool bVar3;
  bool bVar4;
  bool bVar5;
  bool bVar6;
  void *pvVar7;
  int *piVar8;
  uint uVar9;
  int *piVar10;
  int **ppiVar11;
  uchar **ppuVar12;
  char *pcVar13;
  uint uVar14;
  int *piVar15;
  undefined *puVar16;
  byte *pbVar17;
  int iVar18;
  undefined auStack_78 [16];
  undefined local_68;
  undefined local_42 [2];
  uchar *local_40;
  int *local_3c;
  int local_38;
  int *local_34;
  char *local_30;
  
  if (param_2 == (byte *)0x0) {
    PRNT_OBJ_664();
    return;
  }
  local_30 = s_0123456789abcdef_80122b28;
  local_40 = (uchar *)0x0;
  do {
    uVar9 = (uint)*param_2;
    if (uVar9 == 0) {
PRNT_OBJ_630:
      _putchar_flash();
      PRNT_OBJ_664();
      return;
    }
    uVar14 = 0;
    bVar3 = false;
    bVar6 = false;
    bVar5 = false;
    bVar4 = false;
    if (uVar9 == 0x25) {
      piVar15 = (int *)0xffffffff;
      iVar18 = 0;
      local_3c = (int *)0x0;
      local_38 = 0;
      local_34 = (int *)0x0;
      uVar9 = 0x25;
      pbVar17 = param_2;
code_r0x80128a64:
      param_2 = pbVar17 + 1;
      ppiVar11 = param_3;
      switch(*param_2) {
      case 0:
        goto PRNT_OBJ_630;
      default:
        uVar9 = (uint)(char)*param_2;
        local_40 = local_40 + 1;
        break;
      case 0x20:
        pbVar17 = param_2;
        if (iVar18 == 0) {
          PRNT_OBJ_7C();
          return;
        }
        goto code_r0x80128a64;
      case 0x23:
        bVar6 = true;
        pbVar17 = param_2;
        goto code_r0x80128a64;
      case 0x2a:
        ppiVar11 = param_3 + 1;
        local_34 = *param_3;
        param_3 = ppiVar11;
        pbVar17 = param_2;
        if (-1 < (int)local_34) goto code_r0x80128a64;
        local_34 = (int *)-(int)local_34;
      case 0x2d:
        uVar14 = uVar14 | 0x10;
        param_3 = ppiVar11;
        pbVar17 = param_2;
        goto code_r0x80128a64;
      case 0x2b:
        iVar18 = 0x2b;
        pbVar17 = param_2;
        goto code_r0x80128a64;
      case 0x2e:
        pbVar17 = pbVar17 + 2;
        bVar1 = *pbVar17;
        if (bVar1 == 0x2a) {
          PRNT_OBJ_168();
          return;
        }
        piVar15 = (int *)0x0;
        while ((bVar1 < 0x80 && (uVar9 = (uint)*pbVar17, ((&DAT_80193079)[uVar9] & 4) != 0))) {
          pbVar17 = pbVar17 + 1;
          bVar1 = *pbVar17;
          piVar15 = (int *)((int)piVar15 * 10 + -0x30 + uVar9);
        }
        pbVar17 = pbVar17 + -1;
        if ((int)piVar15 < 0) {
          PRNT_OBJ_7C();
          return;
        }
        goto code_r0x80128a64;
      case 0x30:
        uVar14 = uVar14 | 0x20;
        pbVar17 = param_2;
        goto code_r0x80128a64;
      case 0x31:
      case 0x32:
      case 0x33:
      case 0x34:
      case 0x35:
      case 0x36:
      case 0x37:
      case 0x38:
      case 0x39:
        local_34 = (int *)0x0;
        goto PRNT_OBJ_184;
      case 0x44:
        bVar4 = true;
      case 100:
      case 0x69:
        if ((!bVar4) && (bVar5)) {
          PRNT_OBJ_244();
          return;
        }
        piVar8 = *param_3;
        uVar9 = 10;
        if ((int)piVar8 < 0) {
          PRNT_OBJ_3CC();
          return;
        }
        goto code_r0x80128db4;
      case 0x4c:
        pbVar17 = param_2;
        goto code_r0x80128a64;
      case 0x4f:
        bVar4 = true;
      case 0x6f:
        if ((!bVar4) && (bVar5)) {
          PRNT_OBJ_3CC(uVar9,8);
          return;
        }
        PRNT_OBJ_3C8(uVar9,8);
        return;
      case 0x55:
        bVar4 = true;
      case 0x75:
        if ((!bVar4) && (bVar5)) {
          PRNT_OBJ_3CC(uVar9,10);
          return;
        }
        PRNT_OBJ_3C8(uVar9,10);
        return;
      case 0x58:
        local_30 = s_0123456789ABCDEF_80122b44;
      case 0x78:
        if ((!bVar4) && (bVar5)) {
          PRNT_OBJ_3B4(uVar9,0x10);
          return;
        }
        piVar8 = *param_3;
        uVar9 = 0x10;
        iVar18 = 0;
        if ((bVar6) && (piVar8 != (int *)0x0)) {
          bVar3 = true;
          iVar18 = 0;
        }
code_r0x80128db4:
        local_3c = piVar15;
        if (-1 < (int)piVar15) {
          uVar14 = uVar14 & 0xffffffdf;
        }
        pcVar13 = (char *)&local_40;
        if ((piVar8 != (int *)0x0) || (puVar16 = auStack_78 + -(int)pcVar13, piVar15 != (int *)0x0))
        goto PRNT_OBJ_3F4;
        goto PRNT_OBJ_468;
      case 99:
        local_68 = *(undefined *)param_3;
        PRNT_OBJ_46C();
        return;
      case 0x68:
        bVar5 = true;
        pbVar17 = param_2;
        goto code_r0x80128a64;
      case 0x6c:
        goto PRNT_OBJ_1EC;
      case 0x6e:
        if ((!bVar4) && (bVar5)) {
          *(undefined2 *)*param_3 = local_40._0_2_;
          PRNT_OBJ_65C();
          return;
        }
        **param_3 = (int)local_40;
        PRNT_OBJ_65C();
        return;
      case 0x70:
        PRNT_OBJ_3C8(uVar9,0x10);
        return;
      case 0x73:
        pcVar13 = (char *)*param_3;
        if ((uchar **)pcVar13 == (uchar **)0x0) {
          pcVar13 = s__null__80122b3c;
        }
        if ((int)piVar15 < 0) {
          puVar16 = (undefined *)loader_entry_801293b8(pcVar13);
          iVar18 = 0;
        }
        else {
          pvVar7 = memchr((uchar *)pcVar13,'\0',(int)piVar15);
          puVar16 = (undefined *)((int)pvVar7 - (int)pcVar13);
          if ((pvVar7 == (void *)0x0) || (iVar18 = 0, (int)piVar15 < (int)puVar16)) {
            PRNT_OBJ_334();
            return;
          }
        }
        goto code_r0x80128e54;
      }
    }
    _putchar(uVar9);
    param_2 = param_2 + 1;
  } while( true );
PRNT_OBJ_1EC:
  bVar4 = true;
  pbVar17 = param_2;
  goto code_r0x80128a64;
  while (((&DAT_80193079)[*param_2] & 4) != 0) {
PRNT_OBJ_184:
    bVar1 = *param_2;
    param_2 = param_2 + 1;
    local_34 = (int *)((int)local_34 * 10 + -0x30 + (uint)bVar1);
    if (0x7f < *param_2) break;
  }
  PRNT_OBJ_7C();
  return;
PRNT_OBJ_3F4:
  do {
    ppuVar12 = (uchar **)pcVar13;
    piVar15 = (int *)((uint)piVar8 / uVar9);
    if (uVar9 == 0) {
      trap(0x1c00);
    }
    uVar2 = local_30[(uint)piVar8 % uVar9];
    pcVar13 = (char *)((int)ppuVar12 + -1);
    *pcVar13 = uVar2;
    piVar8 = piVar15;
  } while (piVar15 != (int *)0x0);
  local_30 = s_0123456789abcdef_80122b28;
  if (bVar6) {
    puVar16 = auStack_78 + -(int)pcVar13;
    if ((uVar9 != 8) || (puVar16 = auStack_78 + -(int)pcVar13, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar13 = (char *)((int)ppuVar12 + -2);
    *pcVar13 = '0';
  }
  puVar16 = auStack_78 + -(int)pcVar13;
PRNT_OBJ_468:
  puVar16 = puVar16 + 0x38;
code_r0x80128e54:
  piVar15 = (int *)(puVar16 + local_38);
  if (iVar18 != 0) {
    piVar15 = (int *)((int)piVar15 + 1);
  }
  if (bVar3) {
    piVar15 = (int *)((int)piVar15 + 2);
  }
  piVar8 = local_3c;
  if ((int)local_3c < (int)piVar15) {
    piVar8 = piVar15;
  }
  if (((uVar14 == 0) && (local_34 != (int *)0x0)) && (piVar10 = piVar8, (int)piVar8 < (int)local_34)
     ) {
    do {
      _putchar(0x20);
      piVar10 = (int *)((int)piVar10 + 1);
    } while ((int)piVar10 < (int)local_34);
  }
  if (iVar18 != 0) {
    _putchar();
  }
  if (bVar3) {
    _putchar(0x30);
    _putchar((int)(char)*param_2);
  }
  if ((uVar14 == 0x20) && (piVar10 = piVar8, (int)piVar8 < (int)local_34)) {
    do {
      _putchar(0x30);
      piVar10 = (int *)((int)piVar10 + 1);
    } while ((int)piVar10 < (int)local_34);
  }
  if ((int)piVar15 < (int)local_3c) {
    do {
      _putchar(0x30);
      piVar15 = (int *)((int)piVar15 + 1);
    } while ((int)piVar15 < (int)local_3c);
  }
  while (puVar16 = puVar16 + -1, -1 < (int)puVar16) {
    uVar2 = *pcVar13;
    pcVar13 = (char *)((int)pcVar13 + 1);
    _putchar((int)(char)uVar2);
  }
  while (local_38 = local_38 + -1, -1 < local_38) {
    _putchar(0x30);
  }
  if (((uVar14 & 0x10) != 0) && (piVar15 = piVar8, (int)piVar8 < (int)local_34)) {
    do {
      _putchar(0x20);
      piVar15 = (int *)((int)piVar15 + 1);
    } while ((int)piVar15 < (int)local_34);
  }
  piVar15 = local_34;
  if ((int)local_34 < (int)piVar8) {
    piVar15 = piVar8;
  }
  local_40 = local_40 + (int)piVar15;
  PRNT_OBJ_65C();
  return;
}



/* 80128a38 */
/* existing catalogue symbol. switch dispatch / loop / invokes PRNT_OBJ_168, PRNT_OBJ_244, PRNT_OBJ_334, PRNT_OBJ_3B4, PRNT_OBJ_3C8, PRNT_OBJ_3CC, PRNT_OBJ_46C, PRNT_OBJ_65C, PRNT_OBJ_664, PRNT_OBJ_7C, _putchar, _putchar_flash, memchr, trap */


void PRNT_OBJ_50(void)

{
  byte bVar1;
  uchar uVar2;
  bool bVar3;
  bool bVar4;
  bool bVar5;
  bool bVar6;
  void *pvVar7;
  int *piVar8;
  uint uVar9;
  int **unaff_s1;
  int **ppiVar10;
  char *pcVar11;
  uint uVar12;
  int *piVar13;
  int iVar14;
  byte *unaff_s7;
  byte *pbVar15;
  int iVar16;
  int *piVar17;
  undefined auStackX_0 [16];
  undefined2 uStack00000038;
  int *param_11;
  int param_12;
  int *param_13;
  char *in_stack_00000048;
  undefined auStack_38 [56];
  
  do {
    uVar9 = (uint)*unaff_s7;
    if (uVar9 == 0) {
PRNT_OBJ_630:
      _putchar_flash();
      PRNT_OBJ_664();
      return;
    }
    uVar12 = 0;
    bVar3 = false;
    bVar6 = false;
    bVar5 = false;
    bVar4 = false;
    if (uVar9 == 0x25) {
      piVar13 = (int *)0xffffffff;
      iVar16 = 0;
      param_11 = (int *)0x0;
      param_12 = 0;
      param_13 = (int *)0x0;
      uVar9 = 0x25;
      pbVar15 = unaff_s7;
code_r0x80128a64:
      unaff_s7 = pbVar15 + 1;
      ppiVar10 = unaff_s1;
      switch(*unaff_s7) {
      case 0:
        goto PRNT_OBJ_630;
      default:
        uVar9 = (uint)(char)*unaff_s7;
        _uStack00000038 = (uchar *)((int)_uStack00000038 + 1);
        break;
      case 0x20:
        pbVar15 = unaff_s7;
        if (iVar16 == 0) {
          PRNT_OBJ_7C();
          return;
        }
        goto code_r0x80128a64;
      case 0x23:
        bVar6 = true;
        pbVar15 = unaff_s7;
        goto code_r0x80128a64;
      case 0x2a:
        ppiVar10 = unaff_s1 + 1;
        param_13 = *unaff_s1;
        unaff_s1 = ppiVar10;
        pbVar15 = unaff_s7;
        if (-1 < (int)param_13) goto code_r0x80128a64;
        param_13 = (int *)-(int)param_13;
      case 0x2d:
        uVar12 = uVar12 | 0x10;
        unaff_s1 = ppiVar10;
        pbVar15 = unaff_s7;
        goto code_r0x80128a64;
      case 0x2b:
        iVar16 = 0x2b;
        pbVar15 = unaff_s7;
        goto code_r0x80128a64;
      case 0x2e:
        pbVar15 = pbVar15 + 2;
        bVar1 = *pbVar15;
        if (bVar1 == 0x2a) {
          PRNT_OBJ_168();
          return;
        }
        piVar13 = (int *)0x0;
        while ((bVar1 < 0x80 && (uVar9 = (uint)*pbVar15, ((&DAT_80193079)[uVar9] & 4) != 0))) {
          pbVar15 = pbVar15 + 1;
          bVar1 = *pbVar15;
          piVar13 = (int *)((int)piVar13 * 10 + -0x30 + uVar9);
        }
        pbVar15 = pbVar15 + -1;
        if ((int)piVar13 < 0) {
          PRNT_OBJ_7C();
          return;
        }
        goto code_r0x80128a64;
      case 0x30:
        uVar12 = uVar12 | 0x20;
        pbVar15 = unaff_s7;
        goto code_r0x80128a64;
      case 0x31:
      case 0x32:
      case 0x33:
      case 0x34:
      case 0x35:
      case 0x36:
      case 0x37:
      case 0x38:
      case 0x39:
        param_13 = (int *)0x0;
        goto PRNT_OBJ_184;
      case 0x44:
        bVar4 = true;
      case 100:
      case 0x69:
        if ((!bVar4) && (bVar5)) {
          PRNT_OBJ_244();
          return;
        }
        piVar8 = *unaff_s1;
        uVar9 = 10;
        if ((int)piVar8 < 0) {
          PRNT_OBJ_3CC();
          return;
        }
        goto code_r0x80128db4;
      case 0x4c:
        pbVar15 = unaff_s7;
        goto code_r0x80128a64;
      case 0x4f:
        bVar4 = true;
      case 0x6f:
        if ((!bVar4) && (bVar5)) {
          PRNT_OBJ_3CC(uVar9,8);
          return;
        }
        PRNT_OBJ_3C8(uVar9,8);
        return;
      case 0x55:
        bVar4 = true;
      case 0x75:
        if ((!bVar4) && (bVar5)) {
          PRNT_OBJ_3CC(uVar9,10);
          return;
        }
        PRNT_OBJ_3C8(uVar9,10);
        return;
      case 0x58:
        in_stack_00000048 = s_0123456789ABCDEF_80122b44;
      case 0x78:
        if ((!bVar4) && (bVar5)) {
          PRNT_OBJ_3B4(uVar9,0x10);
          return;
        }
        piVar8 = *unaff_s1;
        uVar9 = 0x10;
        iVar16 = 0;
        if ((bVar6) && (piVar8 != (int *)0x0)) {
          bVar3 = true;
          iVar16 = 0;
        }
code_r0x80128db4:
        param_11 = piVar13;
        if (-1 < (int)piVar13) {
          uVar12 = uVar12 & 0xffffffdf;
        }
        pcVar11 = (char *)&stack0x00000038;
        if ((piVar8 != (int *)0x0) ||
           (iVar14 = (int)auStackX_0 - (int)pcVar11, piVar13 != (int *)0x0)) goto PRNT_OBJ_3F4;
        goto PRNT_OBJ_468;
      case 99:
        PRNT_OBJ_46C();
        return;
      case 0x68:
        bVar5 = true;
        pbVar15 = unaff_s7;
        goto code_r0x80128a64;
      case 0x6c:
        goto PRNT_OBJ_1EC;
      case 0x6e:
        if ((!bVar4) && (bVar5)) {
          *(undefined2 *)*unaff_s1 = uStack00000038;
          PRNT_OBJ_65C();
          return;
        }
        **unaff_s1 = (int)_uStack00000038;
        PRNT_OBJ_65C();
        return;
      case 0x70:
        PRNT_OBJ_3C8(uVar9,0x10);
        return;
      case 0x73:
        pcVar11 = (char *)*unaff_s1;
        if ((int *)pcVar11 == (int *)0x0) {
          pcVar11 = s__null__80122b3c;
        }
        if ((int)piVar13 < 0) {
          iVar14 = loader_entry_801293b8(pcVar11);
          iVar16 = 0;
        }
        else {
          pvVar7 = memchr((uchar *)pcVar11,'\0',(int)piVar13);
          iVar14 = (int)pvVar7 - (int)pcVar11;
          if ((pvVar7 == (void *)0x0) || (iVar16 = 0, (int)piVar13 < iVar14)) {
            PRNT_OBJ_334();
            return;
          }
        }
        goto code_r0x80128e54;
      }
    }
    _putchar(uVar9);
    unaff_s7 = unaff_s7 + 1;
  } while( true );
PRNT_OBJ_1EC:
  bVar4 = true;
  pbVar15 = unaff_s7;
  goto code_r0x80128a64;
  while (((&DAT_80193079)[*unaff_s7] & 4) != 0) {
PRNT_OBJ_184:
    bVar1 = *unaff_s7;
    unaff_s7 = unaff_s7 + 1;
    param_13 = (int *)((int)param_13 * 10 + -0x30 + (uint)bVar1);
    if (0x7f < *unaff_s7) break;
  }
  PRNT_OBJ_7C();
  return;
PRNT_OBJ_3F4:
  do {
    piVar13 = (int *)pcVar11;
    piVar17 = (int *)((uint)piVar8 / uVar9);
    if (uVar9 == 0) {
      trap(0x1c00);
    }
    uVar2 = in_stack_00000048[(uint)piVar8 % uVar9];
    pcVar11 = (char *)((int)piVar13 + -1);
    *pcVar11 = uVar2;
    piVar8 = piVar17;
  } while (piVar17 != (int *)0x0);
  in_stack_00000048 = s_0123456789abcdef_80122b28;
  if (bVar6) {
    iVar14 = (int)auStackX_0 - (int)pcVar11;
    if ((uVar9 != 8) || (iVar14 = (int)auStackX_0 - (int)pcVar11, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar11 = (char *)((int)piVar13 + -2);
    *pcVar11 = '0';
  }
  iVar14 = (int)auStackX_0 - (int)pcVar11;
PRNT_OBJ_468:
  iVar14 = iVar14 + 0x38;
code_r0x80128e54:
  piVar13 = (int *)(iVar14 + param_12);
  if (iVar16 != 0) {
    piVar13 = (int *)((int)piVar13 + 1);
  }
  if (bVar3) {
    piVar13 = (int *)((int)piVar13 + 2);
  }
  piVar8 = param_11;
  if ((int)param_11 < (int)piVar13) {
    piVar8 = piVar13;
  }
  if (((uVar12 == 0) && (param_13 != (int *)0x0)) && (piVar17 = piVar8, (int)piVar8 < (int)param_13)
     ) {
    do {
      _putchar(0x20);
      piVar17 = (int *)((int)piVar17 + 1);
    } while ((int)piVar17 < (int)param_13);
  }
  if (iVar16 != 0) {
    _putchar();
  }
  if (bVar3) {
    _putchar(0x30);
    _putchar((int)(char)*unaff_s7);
  }
  if ((uVar12 == 0x20) && (piVar17 = piVar8, (int)piVar8 < (int)param_13)) {
    do {
      _putchar(0x30);
      piVar17 = (int *)((int)piVar17 + 1);
    } while ((int)piVar17 < (int)param_13);
  }
  if ((int)piVar13 < (int)param_11) {
    do {
      _putchar(0x30);
      piVar13 = (int *)((int)piVar13 + 1);
    } while ((int)piVar13 < (int)param_11);
  }
  while (iVar14 = iVar14 + -1, -1 < iVar14) {
    uVar2 = *pcVar11;
    pcVar11 = (char *)((int)pcVar11 + 1);
    _putchar((int)(char)uVar2);
  }
  while (param_12 = param_12 + -1, -1 < param_12) {
    _putchar(0x30);
  }
  if (((uVar12 & 0x10) != 0) && (piVar13 = piVar8, (int)piVar8 < (int)param_13)) {
    do {
      _putchar(0x20);
      piVar13 = (int *)((int)piVar13 + 1);
    } while ((int)piVar13 < (int)param_13);
  }
  piVar13 = param_13;
  if ((int)param_13 < (int)piVar8) {
    piVar13 = piVar8;
  }
  _uStack00000038 = (uchar *)((int)_uStack00000038 + (int)piVar13);
  PRNT_OBJ_65C();
  return;
}



/* 80128a64 */
/* existing catalogue symbol. switch dispatch / loop / invokes PRNT_OBJ_168, PRNT_OBJ_244, PRNT_OBJ_334, PRNT_OBJ_3B4, PRNT_OBJ_3C8, PRNT_OBJ_3CC, PRNT_OBJ_46C, PRNT_OBJ_65C, PRNT_OBJ_664, PRNT_OBJ_7C, _putchar, _putchar_flash, memchr, trap */


void PRNT_OBJ_7C(uint param_1)

{
  byte bVar1;
  uchar uVar2;
  void *pvVar3;
  int *piVar4;
  uint uVar5;
  int **unaff_s1;
  int **ppiVar6;
  char *pcVar7;
  uint unaff_s3;
  int *unaff_s4;
  int *piVar8;
  int iVar9;
  byte *unaff_s7;
  byte *pbVar10;
  int unaff_s8;
  int *piVar11;
  undefined auStackX_0 [16];
  undefined2 uStack00000038;
  int *in_stack_0000003c;
  int in_stack_00000040;
  int *in_stack_00000044;
  char *in_stack_00000048;
  undefined auStack_38 [56];
  
code_r0x80128a64:
  do {
    pbVar10 = unaff_s7 + 1;
    ppiVar6 = unaff_s1;
    switch(*pbVar10) {
    case 0:
PRNT_OBJ_630:
      _putchar_flash();
      PRNT_OBJ_664();
      return;
    default:
      uVar5 = (uint)(char)*pbVar10;
      _uStack00000038 = (uchar *)((int)_uStack00000038 + 1);
      do {
        _putchar(uVar5);
        pbVar10 = pbVar10 + 1;
        uVar5 = (uint)*pbVar10;
        if (uVar5 == 0) goto PRNT_OBJ_630;
        unaff_s3 = 0;
      } while (uVar5 != 0x25);
      unaff_s4 = (int *)0xffffffff;
      unaff_s8 = 0;
      in_stack_0000003c = (int *)0x0;
      in_stack_00000040 = 0;
      in_stack_00000044 = (int *)0x0;
      param_1 = 0x25;
      unaff_s7 = pbVar10;
      break;
    case 0x20:
      unaff_s7 = pbVar10;
      if (unaff_s8 == 0) {
        PRNT_OBJ_7C();
        return;
      }
      break;
    case 0x23:
      unaff_s3 = unaff_s3 | 8;
      unaff_s7 = pbVar10;
      break;
    case 0x2a:
      ppiVar6 = unaff_s1 + 1;
      in_stack_00000044 = *unaff_s1;
      unaff_s1 = ppiVar6;
      unaff_s7 = pbVar10;
      if (-1 < (int)in_stack_00000044) break;
      in_stack_00000044 = (int *)-(int)in_stack_00000044;
    case 0x2d:
      unaff_s3 = unaff_s3 | 0x10;
      unaff_s1 = ppiVar6;
      unaff_s7 = pbVar10;
      break;
    case 0x2b:
      unaff_s8 = 0x2b;
      unaff_s7 = pbVar10;
      break;
    case 0x2e:
      goto PRNT_OBJ_F0;
    case 0x30:
      unaff_s3 = unaff_s3 | 0x20;
      unaff_s7 = pbVar10;
      break;
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x39:
      in_stack_00000044 = (int *)0x0;
      goto PRNT_OBJ_184;
    case 0x44:
      unaff_s3 = unaff_s3 | 1;
    case 100:
    case 0x69:
      if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
        PRNT_OBJ_244();
        return;
      }
      piVar4 = *unaff_s1;
      uVar5 = 10;
      if ((int)piVar4 < 0) {
        PRNT_OBJ_3CC();
        return;
      }
      goto code_r0x80128db4;
    case 0x4c:
      unaff_s7 = pbVar10;
      break;
    case 0x4f:
      unaff_s3 = unaff_s3 | 1;
    case 0x6f:
      if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
        PRNT_OBJ_3CC(param_1,8);
        return;
      }
      PRNT_OBJ_3C8(param_1,8);
      return;
    case 0x55:
      unaff_s3 = unaff_s3 | 1;
    case 0x75:
      if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
        PRNT_OBJ_3CC(param_1,10);
        return;
      }
      PRNT_OBJ_3C8(param_1,10);
      return;
    case 0x58:
      in_stack_00000048 = s_0123456789ABCDEF_80122b44;
    case 0x78:
      if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
        PRNT_OBJ_3B4(param_1,0x10);
        return;
      }
      piVar4 = *unaff_s1;
      uVar5 = 0x10;
      unaff_s8 = 0;
      if (((unaff_s3 & 8) != 0) && (piVar4 != (int *)0x0)) {
        unaff_s3 = unaff_s3 | 0x40;
        unaff_s8 = 0;
      }
code_r0x80128db4:
      in_stack_0000003c = unaff_s4;
      if (-1 < (int)unaff_s4) {
        unaff_s3 = unaff_s3 & 0xffffffdf;
      }
      pcVar7 = (char *)&stack0x00000038;
      if ((piVar4 != (int *)0x0) || (iVar9 = (int)auStackX_0 - (int)pcVar7, unaff_s4 != (int *)0x0))
      goto PRNT_OBJ_3F4;
      goto PRNT_OBJ_468;
    case 99:
      PRNT_OBJ_46C();
      return;
    case 0x68:
      unaff_s3 = unaff_s3 | 4;
      unaff_s7 = pbVar10;
      break;
    case 0x6c:
      unaff_s3 = unaff_s3 | 1;
      unaff_s7 = pbVar10;
      break;
    case 0x6e:
      if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
        *(undefined2 *)*unaff_s1 = uStack00000038;
        PRNT_OBJ_65C();
        return;
      }
      **unaff_s1 = (int)_uStack00000038;
      PRNT_OBJ_65C();
      return;
    case 0x70:
      PRNT_OBJ_3C8(param_1,0x10);
      return;
    case 0x73:
      pcVar7 = (char *)*unaff_s1;
      if ((int *)pcVar7 == (int *)0x0) {
        pcVar7 = s__null__80122b3c;
      }
      if ((int)unaff_s4 < 0) {
        iVar9 = loader_entry_801293b8(pcVar7);
        unaff_s8 = 0;
      }
      else {
        pvVar3 = memchr((uchar *)pcVar7,'\0',(int)unaff_s4);
        iVar9 = (int)pvVar3 - (int)pcVar7;
        if ((pvVar3 == (void *)0x0) || (unaff_s8 = 0, (int)unaff_s4 < iVar9)) {
          PRNT_OBJ_334();
          return;
        }
      }
      goto code_r0x80128e54;
    }
  } while( true );
PRNT_OBJ_F0:
  pbVar10 = unaff_s7 + 2;
  bVar1 = *pbVar10;
  if (bVar1 == 0x2a) {
    PRNT_OBJ_168();
    return;
  }
  unaff_s4 = (int *)0x0;
  while ((bVar1 < 0x80 && (param_1 = (uint)*pbVar10, ((&DAT_80193079)[param_1] & 4) != 0))) {
    pbVar10 = pbVar10 + 1;
    bVar1 = *pbVar10;
    unaff_s4 = (int *)((int)unaff_s4 * 10 + -0x30 + param_1);
  }
  unaff_s7 = pbVar10 + -1;
  if ((int)unaff_s4 < 0) {
    PRNT_OBJ_7C();
    return;
  }
  goto code_r0x80128a64;
  while (((&DAT_80193079)[*pbVar10] & 4) != 0) {
PRNT_OBJ_184:
    bVar1 = *pbVar10;
    pbVar10 = pbVar10 + 1;
    in_stack_00000044 = (int *)((int)in_stack_00000044 * 10 + -0x30 + (uint)bVar1);
    if (0x7f < *pbVar10) break;
  }
  PRNT_OBJ_7C();
  return;
PRNT_OBJ_3F4:
  do {
    piVar8 = (int *)pcVar7;
    piVar11 = (int *)((uint)piVar4 / uVar5);
    if (uVar5 == 0) {
      trap(0x1c00);
    }
    uVar2 = in_stack_00000048[(uint)piVar4 % uVar5];
    pcVar7 = (char *)((int)piVar8 + -1);
    *pcVar7 = uVar2;
    piVar4 = piVar11;
  } while (piVar11 != (int *)0x0);
  in_stack_00000048 = s_0123456789abcdef_80122b28;
  if ((unaff_s3 & 8) != 0) {
    iVar9 = (int)auStackX_0 - (int)pcVar7;
    if ((uVar5 != 8) || (iVar9 = (int)auStackX_0 - (int)pcVar7, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar7 = (char *)((int)piVar8 + -2);
    *pcVar7 = '0';
  }
  iVar9 = (int)auStackX_0 - (int)pcVar7;
PRNT_OBJ_468:
  iVar9 = iVar9 + 0x38;
code_r0x80128e54:
  piVar4 = (int *)(iVar9 + in_stack_00000040);
  if (unaff_s8 != 0) {
    piVar4 = (int *)((int)piVar4 + 1);
  }
  if ((unaff_s3 & 0x40) != 0) {
    piVar4 = (int *)((int)piVar4 + 2);
  }
  piVar8 = in_stack_0000003c;
  if ((int)in_stack_0000003c < (int)piVar4) {
    piVar8 = piVar4;
  }
  if ((((unaff_s3 & 0x30) == 0) && (in_stack_00000044 != (int *)0x0)) &&
     (piVar11 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x20);
      piVar11 = (int *)((int)piVar11 + 1);
    } while ((int)piVar11 < (int)in_stack_00000044);
  }
  if (unaff_s8 != 0) {
    _putchar();
  }
  if ((unaff_s3 & 0x40) != 0) {
    _putchar(0x30);
    _putchar((int)(char)*pbVar10);
  }
  if (((unaff_s3 & 0x30) == 0x20) && (piVar11 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x30);
      piVar11 = (int *)((int)piVar11 + 1);
    } while ((int)piVar11 < (int)in_stack_00000044);
  }
  if ((int)piVar4 < (int)in_stack_0000003c) {
    do {
      _putchar(0x30);
      piVar4 = (int *)((int)piVar4 + 1);
    } while ((int)piVar4 < (int)in_stack_0000003c);
  }
  while (iVar9 = iVar9 + -1, -1 < iVar9) {
    uVar2 = *pcVar7;
    pcVar7 = (char *)((int)pcVar7 + 1);
    _putchar((int)(char)uVar2);
  }
  while (in_stack_00000040 = in_stack_00000040 + -1, -1 < in_stack_00000040) {
    _putchar(0x30);
  }
  if (((unaff_s3 & 0x10) != 0) && (piVar4 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x20);
      piVar4 = (int *)((int)piVar4 + 1);
    } while ((int)piVar4 < (int)in_stack_00000044);
  }
  piVar4 = in_stack_00000044;
  if ((int)in_stack_00000044 < (int)piVar8) {
    piVar4 = piVar8;
  }
  _uStack00000038 = (uchar *)((int)_uStack00000038 + (int)piVar4);
  PRNT_OBJ_65C();
  return;
}



/* 80128a94 */
/* existing catalogue symbol. switch dispatch / loop / invokes PRNT_OBJ_168, PRNT_OBJ_244, PRNT_OBJ_334, PRNT_OBJ_3B4, PRNT_OBJ_3C8, PRNT_OBJ_3CC, PRNT_OBJ_46C, PRNT_OBJ_65C, PRNT_OBJ_664, PRNT_OBJ_7C, _putchar, _putchar_flash, memchr, trap */


void PRNT_OBJ_AC(uint param_1)

{
  byte bVar1;
  uchar uVar2;
  void *pvVar3;
  int *piVar4;
  uint uVar5;
  int **unaff_s1;
  int **ppiVar6;
  char *pcVar7;
  uint unaff_s3;
  int *unaff_s4;
  int *piVar8;
  int iVar9;
  byte *unaff_s7;
  byte *pbVar10;
  int unaff_s8;
  int *piVar11;
  undefined auStackX_0 [16];
  undefined2 uStack00000038;
  int *in_stack_0000003c;
  int in_stack_00000040;
  int *in_stack_00000044;
  char *in_stack_00000048;
  undefined auStack_38 [56];
  
code_r0x80128a94:
  pbVar10 = unaff_s7;
  if (unaff_s8 == 0) {
    PRNT_OBJ_7C();
    return;
  }
code_r0x80128a64:
  unaff_s7 = pbVar10 + 1;
  ppiVar6 = unaff_s1;
  switch(*unaff_s7) {
  case 0:
PRNT_OBJ_630:
    _putchar_flash();
    PRNT_OBJ_664();
    return;
  default:
    uVar5 = (uint)(char)*unaff_s7;
    _uStack00000038 = (uchar *)((int)_uStack00000038 + 1);
    do {
      _putchar(uVar5);
      unaff_s7 = unaff_s7 + 1;
      uVar5 = (uint)*unaff_s7;
      if (uVar5 == 0) goto PRNT_OBJ_630;
      unaff_s3 = 0;
    } while (uVar5 != 0x25);
    unaff_s4 = (int *)0xffffffff;
    unaff_s8 = 0;
    in_stack_0000003c = (int *)0x0;
    in_stack_00000040 = 0;
    in_stack_00000044 = (int *)0x0;
    param_1 = 0x25;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x20:
    goto code_r0x80128a94;
  case 0x23:
    unaff_s3 = unaff_s3 | 8;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x2a:
    ppiVar6 = unaff_s1 + 1;
    in_stack_00000044 = *unaff_s1;
    unaff_s1 = ppiVar6;
    pbVar10 = unaff_s7;
    if (-1 < (int)in_stack_00000044) goto code_r0x80128a64;
    in_stack_00000044 = (int *)-(int)in_stack_00000044;
  case 0x2d:
    unaff_s3 = unaff_s3 | 0x10;
    unaff_s1 = ppiVar6;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x2b:
    unaff_s8 = 0x2b;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x2e:
    pbVar10 = pbVar10 + 2;
    bVar1 = *pbVar10;
    if (bVar1 == 0x2a) {
      PRNT_OBJ_168();
      return;
    }
    unaff_s4 = (int *)0x0;
    while ((bVar1 < 0x80 && (param_1 = (uint)*pbVar10, ((&DAT_80193079)[param_1] & 4) != 0))) {
      pbVar10 = pbVar10 + 1;
      bVar1 = *pbVar10;
      unaff_s4 = (int *)((int)unaff_s4 * 10 + -0x30 + param_1);
    }
    pbVar10 = pbVar10 + -1;
    if ((int)unaff_s4 < 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x80128a64;
  case 0x30:
    unaff_s3 = unaff_s3 | 0x20;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x31:
  case 0x32:
  case 0x33:
  case 0x34:
  case 0x35:
  case 0x36:
  case 0x37:
  case 0x38:
  case 0x39:
    in_stack_00000044 = (int *)0x0;
    goto PRNT_OBJ_184;
  case 0x44:
    unaff_s3 = unaff_s3 | 1;
  case 100:
  case 0x69:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_244();
      return;
    }
    piVar4 = *unaff_s1;
    uVar5 = 10;
    if ((int)piVar4 < 0) {
      PRNT_OBJ_3CC();
      return;
    }
    goto code_r0x80128db4;
  case 0x4c:
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x4f:
    unaff_s3 = unaff_s3 | 1;
  case 0x6f:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_3CC(param_1,8);
      return;
    }
    PRNT_OBJ_3C8(param_1,8);
    return;
  case 0x55:
    unaff_s3 = unaff_s3 | 1;
  case 0x75:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_3CC(param_1,10);
      return;
    }
    PRNT_OBJ_3C8(param_1,10);
    return;
  case 0x58:
    in_stack_00000048 = s_0123456789ABCDEF_80122b44;
  case 0x78:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_3B4(param_1,0x10);
      return;
    }
    piVar4 = *unaff_s1;
    uVar5 = 0x10;
    unaff_s8 = 0;
    if (((unaff_s3 & 8) != 0) && (piVar4 != (int *)0x0)) {
      unaff_s3 = unaff_s3 | 0x40;
      unaff_s8 = 0;
    }
code_r0x80128db4:
    in_stack_0000003c = unaff_s4;
    if (-1 < (int)unaff_s4) {
      unaff_s3 = unaff_s3 & 0xffffffdf;
    }
    pcVar7 = (char *)&stack0x00000038;
    if ((piVar4 != (int *)0x0) || (iVar9 = (int)auStackX_0 - (int)pcVar7, unaff_s4 != (int *)0x0))
    goto PRNT_OBJ_3F4;
    goto PRNT_OBJ_468;
  case 99:
    PRNT_OBJ_46C();
    return;
  case 0x68:
    unaff_s3 = unaff_s3 | 4;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x6c:
    break;
  case 0x6e:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      *(undefined2 *)*unaff_s1 = uStack00000038;
      PRNT_OBJ_65C();
      return;
    }
    **unaff_s1 = (int)_uStack00000038;
    PRNT_OBJ_65C();
    return;
  case 0x70:
    PRNT_OBJ_3C8(param_1,0x10);
    return;
  case 0x73:
    pcVar7 = (char *)*unaff_s1;
    if ((int *)pcVar7 == (int *)0x0) {
      pcVar7 = s__null__80122b3c;
    }
    if ((int)unaff_s4 < 0) {
      iVar9 = loader_entry_801293b8(pcVar7);
      unaff_s8 = 0;
    }
    else {
      pvVar3 = memchr((uchar *)pcVar7,'\0',(int)unaff_s4);
      iVar9 = (int)pvVar3 - (int)pcVar7;
      if ((pvVar3 == (void *)0x0) || (unaff_s8 = 0, (int)unaff_s4 < iVar9)) {
        PRNT_OBJ_334();
        return;
      }
    }
    goto code_r0x80128e54;
  }
  unaff_s3 = unaff_s3 | 1;
  pbVar10 = unaff_s7;
  goto code_r0x80128a64;
  while (((&DAT_80193079)[*unaff_s7] & 4) != 0) {
PRNT_OBJ_184:
    bVar1 = *unaff_s7;
    unaff_s7 = unaff_s7 + 1;
    in_stack_00000044 = (int *)((int)in_stack_00000044 * 10 + -0x30 + (uint)bVar1);
    if (0x7f < *unaff_s7) break;
  }
  PRNT_OBJ_7C();
  return;
PRNT_OBJ_3F4:
  do {
    piVar8 = (int *)pcVar7;
    piVar11 = (int *)((uint)piVar4 / uVar5);
    if (uVar5 == 0) {
      trap(0x1c00);
    }
    uVar2 = in_stack_00000048[(uint)piVar4 % uVar5];
    pcVar7 = (char *)((int)piVar8 + -1);
    *pcVar7 = uVar2;
    piVar4 = piVar11;
  } while (piVar11 != (int *)0x0);
  in_stack_00000048 = s_0123456789abcdef_80122b28;
  if ((unaff_s3 & 8) != 0) {
    iVar9 = (int)auStackX_0 - (int)pcVar7;
    if ((uVar5 != 8) || (iVar9 = (int)auStackX_0 - (int)pcVar7, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar7 = (char *)((int)piVar8 + -2);
    *pcVar7 = '0';
  }
  iVar9 = (int)auStackX_0 - (int)pcVar7;
PRNT_OBJ_468:
  iVar9 = iVar9 + 0x38;
code_r0x80128e54:
  piVar4 = (int *)(iVar9 + in_stack_00000040);
  if (unaff_s8 != 0) {
    piVar4 = (int *)((int)piVar4 + 1);
  }
  if ((unaff_s3 & 0x40) != 0) {
    piVar4 = (int *)((int)piVar4 + 2);
  }
  piVar8 = in_stack_0000003c;
  if ((int)in_stack_0000003c < (int)piVar4) {
    piVar8 = piVar4;
  }
  if ((((unaff_s3 & 0x30) == 0) && (in_stack_00000044 != (int *)0x0)) &&
     (piVar11 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x20);
      piVar11 = (int *)((int)piVar11 + 1);
    } while ((int)piVar11 < (int)in_stack_00000044);
  }
  if (unaff_s8 != 0) {
    _putchar();
  }
  if ((unaff_s3 & 0x40) != 0) {
    _putchar(0x30);
    _putchar((int)(char)*unaff_s7);
  }
  if (((unaff_s3 & 0x30) == 0x20) && (piVar11 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x30);
      piVar11 = (int *)((int)piVar11 + 1);
    } while ((int)piVar11 < (int)in_stack_00000044);
  }
  if ((int)piVar4 < (int)in_stack_0000003c) {
    do {
      _putchar(0x30);
      piVar4 = (int *)((int)piVar4 + 1);
    } while ((int)piVar4 < (int)in_stack_0000003c);
  }
  while (iVar9 = iVar9 + -1, -1 < iVar9) {
    uVar2 = *pcVar7;
    pcVar7 = (char *)((int)pcVar7 + 1);
    _putchar((int)(char)uVar2);
  }
  while (in_stack_00000040 = in_stack_00000040 + -1, -1 < in_stack_00000040) {
    _putchar(0x30);
  }
  if (((unaff_s3 & 0x10) != 0) && (piVar4 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x20);
      piVar4 = (int *)((int)piVar4 + 1);
    } while ((int)piVar4 < (int)in_stack_00000044);
  }
  piVar4 = in_stack_00000044;
  if ((int)in_stack_00000044 < (int)piVar8) {
    piVar4 = piVar8;
  }
  _uStack00000038 = (uchar *)((int)_uStack00000038 + (int)piVar4);
  PRNT_OBJ_65C();
  return;
}



/* 80128aa4 */
/* existing catalogue symbol. switch dispatch / loop / invokes PRNT_OBJ_168, PRNT_OBJ_244, PRNT_OBJ_334, PRNT_OBJ_3B4, PRNT_OBJ_3C8, PRNT_OBJ_3CC, PRNT_OBJ_46C, PRNT_OBJ_65C, PRNT_OBJ_664, PRNT_OBJ_7C, _putchar, _putchar_flash, memchr, trap */


void PRNT_OBJ_BC(uint param_1)

{
  byte bVar1;
  uchar uVar2;
  void *pvVar3;
  int *piVar4;
  uint uVar5;
  int **unaff_s1;
  int **ppiVar6;
  char *pcVar7;
  uint unaff_s3;
  int *unaff_s4;
  int *piVar8;
  int iVar9;
  byte *unaff_s7;
  byte *pbVar10;
  int unaff_s8;
  int *piVar11;
  undefined auStackX_0 [16];
  undefined2 uStack00000038;
  int *in_stack_0000003c;
  int in_stack_00000040;
  int *in_stack_00000044;
  char *in_stack_00000048;
  undefined auStack_38 [56];
  
code_r0x80128aa4:
  unaff_s3 = unaff_s3 | 8;
  pbVar10 = unaff_s7;
code_r0x80128a64:
  unaff_s7 = pbVar10 + 1;
  ppiVar6 = unaff_s1;
  switch(*unaff_s7) {
  case 0:
PRNT_OBJ_630:
    _putchar_flash();
    PRNT_OBJ_664();
    return;
  default:
    uVar5 = (uint)(char)*unaff_s7;
    _uStack00000038 = (uchar *)((int)_uStack00000038 + 1);
    do {
      _putchar(uVar5);
      unaff_s7 = unaff_s7 + 1;
      uVar5 = (uint)*unaff_s7;
      if (uVar5 == 0) goto PRNT_OBJ_630;
      unaff_s3 = 0;
    } while (uVar5 != 0x25);
    unaff_s4 = (int *)0xffffffff;
    unaff_s8 = 0;
    in_stack_0000003c = (int *)0x0;
    in_stack_00000040 = 0;
    in_stack_00000044 = (int *)0x0;
    param_1 = 0x25;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x20:
    pbVar10 = unaff_s7;
    if (unaff_s8 == 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x80128a64;
  case 0x23:
    goto code_r0x80128aa4;
  case 0x2a:
    ppiVar6 = unaff_s1 + 1;
    in_stack_00000044 = *unaff_s1;
    unaff_s1 = ppiVar6;
    pbVar10 = unaff_s7;
    if (-1 < (int)in_stack_00000044) goto code_r0x80128a64;
    in_stack_00000044 = (int *)-(int)in_stack_00000044;
  case 0x2d:
    unaff_s3 = unaff_s3 | 0x10;
    unaff_s1 = ppiVar6;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x2b:
    unaff_s8 = 0x2b;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x2e:
    pbVar10 = pbVar10 + 2;
    bVar1 = *pbVar10;
    if (bVar1 == 0x2a) {
      PRNT_OBJ_168();
      return;
    }
    unaff_s4 = (int *)0x0;
    while ((bVar1 < 0x80 && (param_1 = (uint)*pbVar10, ((&DAT_80193079)[param_1] & 4) != 0))) {
      pbVar10 = pbVar10 + 1;
      bVar1 = *pbVar10;
      unaff_s4 = (int *)((int)unaff_s4 * 10 + -0x30 + param_1);
    }
    pbVar10 = pbVar10 + -1;
    if ((int)unaff_s4 < 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x80128a64;
  case 0x30:
    unaff_s3 = unaff_s3 | 0x20;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x31:
  case 0x32:
  case 0x33:
  case 0x34:
  case 0x35:
  case 0x36:
  case 0x37:
  case 0x38:
  case 0x39:
    in_stack_00000044 = (int *)0x0;
    goto PRNT_OBJ_184;
  case 0x44:
    unaff_s3 = unaff_s3 | 1;
  case 100:
  case 0x69:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_244();
      return;
    }
    piVar4 = *unaff_s1;
    uVar5 = 10;
    if ((int)piVar4 < 0) {
      PRNT_OBJ_3CC();
      return;
    }
    goto code_r0x80128db4;
  case 0x4c:
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x4f:
    unaff_s3 = unaff_s3 | 1;
  case 0x6f:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_3CC(param_1,8);
      return;
    }
    PRNT_OBJ_3C8(param_1,8);
    return;
  case 0x55:
    unaff_s3 = unaff_s3 | 1;
  case 0x75:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_3CC(param_1,10);
      return;
    }
    PRNT_OBJ_3C8(param_1,10);
    return;
  case 0x58:
    in_stack_00000048 = s_0123456789ABCDEF_80122b44;
  case 0x78:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_3B4(param_1,0x10);
      return;
    }
    piVar4 = *unaff_s1;
    uVar5 = 0x10;
    unaff_s8 = 0;
    if (((unaff_s3 & 8) != 0) && (piVar4 != (int *)0x0)) {
      unaff_s3 = unaff_s3 | 0x40;
      unaff_s8 = 0;
    }
code_r0x80128db4:
    in_stack_0000003c = unaff_s4;
    if (-1 < (int)unaff_s4) {
      unaff_s3 = unaff_s3 & 0xffffffdf;
    }
    pcVar7 = (char *)&stack0x00000038;
    if ((piVar4 != (int *)0x0) || (iVar9 = (int)auStackX_0 - (int)pcVar7, unaff_s4 != (int *)0x0))
    goto PRNT_OBJ_3F4;
    goto PRNT_OBJ_468;
  case 99:
    PRNT_OBJ_46C();
    return;
  case 0x68:
    unaff_s3 = unaff_s3 | 4;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x6c:
    break;
  case 0x6e:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      *(undefined2 *)*unaff_s1 = uStack00000038;
      PRNT_OBJ_65C();
      return;
    }
    **unaff_s1 = (int)_uStack00000038;
    PRNT_OBJ_65C();
    return;
  case 0x70:
    PRNT_OBJ_3C8(param_1,0x10);
    return;
  case 0x73:
    pcVar7 = (char *)*unaff_s1;
    if ((int *)pcVar7 == (int *)0x0) {
      pcVar7 = s__null__80122b3c;
    }
    if ((int)unaff_s4 < 0) {
      iVar9 = loader_entry_801293b8(pcVar7);
      unaff_s8 = 0;
    }
    else {
      pvVar3 = memchr((uchar *)pcVar7,'\0',(int)unaff_s4);
      iVar9 = (int)pvVar3 - (int)pcVar7;
      if ((pvVar3 == (void *)0x0) || (unaff_s8 = 0, (int)unaff_s4 < iVar9)) {
        PRNT_OBJ_334();
        return;
      }
    }
    goto code_r0x80128e54;
  }
  unaff_s3 = unaff_s3 | 1;
  pbVar10 = unaff_s7;
  goto code_r0x80128a64;
  while (((&DAT_80193079)[*unaff_s7] & 4) != 0) {
PRNT_OBJ_184:
    bVar1 = *unaff_s7;
    unaff_s7 = unaff_s7 + 1;
    in_stack_00000044 = (int *)((int)in_stack_00000044 * 10 + -0x30 + (uint)bVar1);
    if (0x7f < *unaff_s7) break;
  }
  PRNT_OBJ_7C();
  return;
PRNT_OBJ_3F4:
  do {
    piVar8 = (int *)pcVar7;
    piVar11 = (int *)((uint)piVar4 / uVar5);
    if (uVar5 == 0) {
      trap(0x1c00);
    }
    uVar2 = in_stack_00000048[(uint)piVar4 % uVar5];
    pcVar7 = (char *)((int)piVar8 + -1);
    *pcVar7 = uVar2;
    piVar4 = piVar11;
  } while (piVar11 != (int *)0x0);
  in_stack_00000048 = s_0123456789abcdef_80122b28;
  if ((unaff_s3 & 8) != 0) {
    iVar9 = (int)auStackX_0 - (int)pcVar7;
    if ((uVar5 != 8) || (iVar9 = (int)auStackX_0 - (int)pcVar7, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar7 = (char *)((int)piVar8 + -2);
    *pcVar7 = '0';
  }
  iVar9 = (int)auStackX_0 - (int)pcVar7;
PRNT_OBJ_468:
  iVar9 = iVar9 + 0x38;
code_r0x80128e54:
  piVar4 = (int *)(iVar9 + in_stack_00000040);
  if (unaff_s8 != 0) {
    piVar4 = (int *)((int)piVar4 + 1);
  }
  if ((unaff_s3 & 0x40) != 0) {
    piVar4 = (int *)((int)piVar4 + 2);
  }
  piVar8 = in_stack_0000003c;
  if ((int)in_stack_0000003c < (int)piVar4) {
    piVar8 = piVar4;
  }
  if ((((unaff_s3 & 0x30) == 0) && (in_stack_00000044 != (int *)0x0)) &&
     (piVar11 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x20);
      piVar11 = (int *)((int)piVar11 + 1);
    } while ((int)piVar11 < (int)in_stack_00000044);
  }
  if (unaff_s8 != 0) {
    _putchar();
  }
  if ((unaff_s3 & 0x40) != 0) {
    _putchar(0x30);
    _putchar((int)(char)*unaff_s7);
  }
  if (((unaff_s3 & 0x30) == 0x20) && (piVar11 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x30);
      piVar11 = (int *)((int)piVar11 + 1);
    } while ((int)piVar11 < (int)in_stack_00000044);
  }
  if ((int)piVar4 < (int)in_stack_0000003c) {
    do {
      _putchar(0x30);
      piVar4 = (int *)((int)piVar4 + 1);
    } while ((int)piVar4 < (int)in_stack_0000003c);
  }
  while (iVar9 = iVar9 + -1, -1 < iVar9) {
    uVar2 = *pcVar7;
    pcVar7 = (char *)((int)pcVar7 + 1);
    _putchar((int)(char)uVar2);
  }
  while (in_stack_00000040 = in_stack_00000040 + -1, -1 < in_stack_00000040) {
    _putchar(0x30);
  }
  if (((unaff_s3 & 0x10) != 0) && (piVar4 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x20);
      piVar4 = (int *)((int)piVar4 + 1);
    } while ((int)piVar4 < (int)in_stack_00000044);
  }
  piVar4 = in_stack_00000044;
  if ((int)in_stack_00000044 < (int)piVar8) {
    piVar4 = piVar8;
  }
  _uStack00000038 = (uchar *)((int)_uStack00000038 + (int)piVar4);
  PRNT_OBJ_65C();
  return;
}



/* 80128aac */
/* existing catalogue symbol. switch dispatch / loop / invokes PRNT_OBJ_168, PRNT_OBJ_244, PRNT_OBJ_334, PRNT_OBJ_3B4, PRNT_OBJ_3C8, PRNT_OBJ_3CC, PRNT_OBJ_46C, PRNT_OBJ_65C, PRNT_OBJ_664, PRNT_OBJ_7C, _putchar, _putchar_flash, memchr, trap */


void PRNT_OBJ_C4(uint param_1)

{
  byte bVar1;
  uchar uVar2;
  void *pvVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int *unaff_s1;
  int *piVar7;
  undefined4 *puVar8;
  char *pcVar9;
  uint unaff_s3;
  int unaff_s4;
  int iVar10;
  int iVar11;
  int iVar12;
  byte *unaff_s7;
  byte *pbVar13;
  int unaff_s8;
  uint uVar14;
  undefined auStackX_0 [16];
  undefined2 uStack00000038;
  int in_stack_0000003c;
  int in_stack_00000040;
  int param_11;
  char *in_stack_00000048;
  undefined auStack_38 [56];
  
code_r0x80128aac:
  piVar7 = unaff_s1;
  param_11 = *piVar7;
  pbVar13 = unaff_s7;
  if (-1 < param_11) goto code_r0x80128a64;
  param_11 = -param_11;
PRNT_OBJ_E0:
  unaff_s3 = unaff_s3 | 0x10;
  pbVar13 = unaff_s7;
code_r0x80128a64:
  unaff_s7 = pbVar13 + 1;
  unaff_s1 = piVar7 + 1;
  switch(*unaff_s7) {
  case 0:
PRNT_OBJ_630:
    _putchar_flash();
    PRNT_OBJ_664();
    return;
  default:
    uVar4 = (uint)(char)*unaff_s7;
    _uStack00000038 = _uStack00000038 + 1;
    do {
      _putchar(uVar4);
      unaff_s7 = unaff_s7 + 1;
      uVar4 = (uint)*unaff_s7;
      if (uVar4 == 0) goto PRNT_OBJ_630;
      unaff_s3 = 0;
    } while (uVar4 != 0x25);
    unaff_s4 = -1;
    unaff_s8 = 0;
    in_stack_0000003c = 0;
    in_stack_00000040 = 0;
    param_11 = 0;
    param_1 = 0x25;
    pbVar13 = unaff_s7;
    goto code_r0x80128a64;
  case 0x20:
    pbVar13 = unaff_s7;
    if (unaff_s8 == 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x80128a64;
  case 0x23:
    unaff_s3 = unaff_s3 | 8;
    pbVar13 = unaff_s7;
    goto code_r0x80128a64;
  case 0x2a:
    goto code_r0x80128aac;
  case 0x2b:
    unaff_s8 = 0x2b;
    pbVar13 = unaff_s7;
    goto code_r0x80128a64;
  case 0x2d:
    goto PRNT_OBJ_E0;
  case 0x2e:
    pbVar13 = pbVar13 + 2;
    bVar1 = *pbVar13;
    if (bVar1 == 0x2a) {
      PRNT_OBJ_168();
      return;
    }
    unaff_s4 = 0;
    while ((bVar1 < 0x80 && (param_1 = (uint)*pbVar13, ((&DAT_80193079)[param_1] & 4) != 0))) {
      pbVar13 = pbVar13 + 1;
      bVar1 = *pbVar13;
      unaff_s4 = unaff_s4 * 10 + -0x30 + param_1;
    }
    pbVar13 = pbVar13 + -1;
    if (unaff_s4 < 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x80128a64;
  case 0x30:
    unaff_s3 = unaff_s3 | 0x20;
    pbVar13 = unaff_s7;
    goto code_r0x80128a64;
  case 0x31:
  case 0x32:
  case 0x33:
  case 0x34:
  case 0x35:
  case 0x36:
  case 0x37:
  case 0x38:
  case 0x39:
    param_11 = 0;
    goto PRNT_OBJ_184;
  case 0x44:
    unaff_s3 = unaff_s3 | 1;
  case 100:
  case 0x69:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_244();
      return;
    }
    uVar4 = piVar7[1];
    uVar5 = 10;
    if ((int)uVar4 < 0) {
      PRNT_OBJ_3CC();
      return;
    }
    break;
  case 0x4c:
    pbVar13 = unaff_s7;
    goto code_r0x80128a64;
  case 0x4f:
    unaff_s3 = unaff_s3 | 1;
  case 0x6f:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_3CC(param_1,8);
      return;
    }
    PRNT_OBJ_3C8(param_1,8);
    return;
  case 0x55:
    unaff_s3 = unaff_s3 | 1;
  case 0x75:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_3CC(param_1,10);
      return;
    }
    PRNT_OBJ_3C8(param_1,10);
    return;
  case 0x58:
    in_stack_00000048 = s_0123456789ABCDEF_80122b44;
  case 0x78:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_3B4(param_1,0x10);
      return;
    }
    uVar4 = piVar7[1];
    uVar5 = 0x10;
    unaff_s8 = 0;
    if (((unaff_s3 & 8) != 0) && (uVar4 != 0)) {
      unaff_s3 = unaff_s3 | 0x40;
      unaff_s8 = 0;
    }
    break;
  case 99:
    PRNT_OBJ_46C();
    return;
  case 0x68:
    unaff_s3 = unaff_s3 | 4;
    pbVar13 = unaff_s7;
    goto code_r0x80128a64;
  case 0x6c:
    goto PRNT_OBJ_1EC;
  case 0x6e:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      *(undefined2 *)piVar7[1] = uStack00000038;
      PRNT_OBJ_65C();
      return;
    }
    *(int *)piVar7[1] = _uStack00000038;
    PRNT_OBJ_65C();
    return;
  case 0x70:
    PRNT_OBJ_3C8(param_1,0x10);
    return;
  case 0x73:
    pcVar9 = (char *)piVar7[1];
    if ((undefined4 *)pcVar9 == (undefined4 *)0x0) {
      pcVar9 = s__null__80122b3c;
    }
    if (unaff_s4 < 0) {
      iVar12 = loader_entry_801293b8(pcVar9);
      unaff_s8 = 0;
    }
    else {
      pvVar3 = memchr((uchar *)pcVar9,'\0',unaff_s4);
      iVar12 = (int)pvVar3 - (int)pcVar9;
      if ((pvVar3 == (void *)0x0) || (unaff_s8 = 0, unaff_s4 < iVar12)) {
        PRNT_OBJ_334();
        return;
      }
    }
    goto code_r0x80128e54;
  }
  in_stack_0000003c = unaff_s4;
  if (-1 < unaff_s4) {
    unaff_s3 = unaff_s3 & 0xffffffdf;
  }
  pcVar9 = (char *)&stack0x00000038;
  if ((uVar4 != 0) || (iVar12 = (int)auStackX_0 - (int)pcVar9, unaff_s4 != 0)) goto PRNT_OBJ_3F4;
  goto PRNT_OBJ_468;
PRNT_OBJ_1EC:
  unaff_s3 = unaff_s3 | 1;
  pbVar13 = unaff_s7;
  goto code_r0x80128a64;
  while (((&DAT_80193079)[*unaff_s7] & 4) != 0) {
PRNT_OBJ_184:
    bVar1 = *unaff_s7;
    unaff_s7 = unaff_s7 + 1;
    param_11 = param_11 * 10 + -0x30 + (uint)bVar1;
    if (0x7f < *unaff_s7) break;
  }
  PRNT_OBJ_7C();
  return;
PRNT_OBJ_3F4:
  do {
    puVar8 = (undefined4 *)pcVar9;
    uVar14 = uVar4 / uVar5;
    if (uVar5 == 0) {
      trap(0x1c00);
    }
    uVar2 = in_stack_00000048[uVar4 % uVar5];
    pcVar9 = (char *)((int)puVar8 + -1);
    *pcVar9 = uVar2;
    uVar4 = uVar14;
  } while (uVar14 != 0);
  in_stack_00000048 = s_0123456789abcdef_80122b28;
  if ((unaff_s3 & 8) != 0) {
    iVar12 = (int)auStackX_0 - (int)pcVar9;
    if ((uVar5 != 8) || (iVar12 = (int)auStackX_0 - (int)pcVar9, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar9 = (char *)((int)puVar8 + -2);
    *pcVar9 = '0';
  }
  iVar12 = (int)auStackX_0 - (int)pcVar9;
PRNT_OBJ_468:
  iVar12 = iVar12 + 0x38;
code_r0x80128e54:
  iVar10 = iVar12 + in_stack_00000040;
  if (unaff_s8 != 0) {
    iVar10 = iVar10 + 1;
  }
  if ((unaff_s3 & 0x40) != 0) {
    iVar10 = iVar10 + 2;
  }
  iVar11 = in_stack_0000003c;
  if (in_stack_0000003c < iVar10) {
    iVar11 = iVar10;
  }
  if ((((unaff_s3 & 0x30) == 0) && (param_11 != 0)) && (iVar6 = iVar11, iVar11 < param_11)) {
    do {
      _putchar(0x20);
      iVar6 = iVar6 + 1;
    } while (iVar6 < param_11);
  }
  if (unaff_s8 != 0) {
    _putchar();
  }
  if ((unaff_s3 & 0x40) != 0) {
    _putchar(0x30);
    _putchar((int)(char)*unaff_s7);
  }
  if (((unaff_s3 & 0x30) == 0x20) && (iVar6 = iVar11, iVar11 < param_11)) {
    do {
      _putchar(0x30);
      iVar6 = iVar6 + 1;
    } while (iVar6 < param_11);
  }
  if (iVar10 < in_stack_0000003c) {
    do {
      _putchar(0x30);
      iVar10 = iVar10 + 1;
    } while (iVar10 < in_stack_0000003c);
  }
  while (iVar12 = iVar12 + -1, -1 < iVar12) {
    uVar2 = *pcVar9;
    pcVar9 = (char *)((int)pcVar9 + 1);
    _putchar((int)(char)uVar2);
  }
  while (in_stack_00000040 = in_stack_00000040 + -1, -1 < in_stack_00000040) {
    _putchar(0x30);
  }
  if (((unaff_s3 & 0x10) != 0) && (iVar12 = iVar11, iVar11 < param_11)) {
    do {
      _putchar(0x20);
      iVar12 = iVar12 + 1;
    } while (iVar12 < param_11);
  }
  iVar12 = param_11;
  if (param_11 < iVar11) {
    iVar12 = iVar11;
  }
  _uStack00000038 = _uStack00000038 + iVar12;
  PRNT_OBJ_65C();
  return;
}



/* 80128ac8 */
/* existing catalogue symbol. switch dispatch / loop / invokes PRNT_OBJ_168, PRNT_OBJ_244, PRNT_OBJ_334, PRNT_OBJ_3B4, PRNT_OBJ_3C8, PRNT_OBJ_3CC, PRNT_OBJ_46C, PRNT_OBJ_65C, PRNT_OBJ_664, PRNT_OBJ_7C, _putchar, _putchar_flash, memchr, trap */


void PRNT_OBJ_E0(uint param_1)

{
  byte bVar1;
  uchar uVar2;
  void *pvVar3;
  int *piVar4;
  uint uVar5;
  int **ppiVar6;
  int **unaff_s1;
  char *pcVar7;
  uint unaff_s3;
  int *unaff_s4;
  int *piVar8;
  int iVar9;
  byte *unaff_s7;
  byte *pbVar10;
  int unaff_s8;
  int *piVar11;
  undefined auStackX_0 [16];
  undefined2 uStack00000038;
  int *in_stack_0000003c;
  int in_stack_00000040;
  int *in_stack_00000044;
  char *in_stack_00000048;
  undefined auStack_38 [56];
  
code_r0x80128ac8:
  unaff_s3 = unaff_s3 | 0x10;
  ppiVar6 = unaff_s1;
  pbVar10 = unaff_s7;
code_r0x80128a64:
  do {
    unaff_s7 = pbVar10 + 1;
    unaff_s1 = ppiVar6;
    switch(*unaff_s7) {
    case 0:
PRNT_OBJ_630:
      _putchar_flash();
      PRNT_OBJ_664();
      return;
    default:
      uVar5 = (uint)(char)*unaff_s7;
      _uStack00000038 = (uchar *)((int)_uStack00000038 + 1);
      do {
        _putchar(uVar5);
        unaff_s7 = unaff_s7 + 1;
        uVar5 = (uint)*unaff_s7;
        if (uVar5 == 0) goto PRNT_OBJ_630;
        unaff_s3 = 0;
      } while (uVar5 != 0x25);
      unaff_s4 = (int *)0xffffffff;
      unaff_s8 = 0;
      in_stack_0000003c = (int *)0x0;
      in_stack_00000040 = 0;
      in_stack_00000044 = (int *)0x0;
      param_1 = 0x25;
      pbVar10 = unaff_s7;
      break;
    case 0x20:
      pbVar10 = unaff_s7;
      if (unaff_s8 == 0) {
        PRNT_OBJ_7C();
        return;
      }
      break;
    case 0x23:
      unaff_s3 = unaff_s3 | 8;
      pbVar10 = unaff_s7;
      break;
    case 0x2a:
      goto PRNT_OBJ_C4;
    case 0x2b:
      unaff_s8 = 0x2b;
      pbVar10 = unaff_s7;
      break;
    case 0x2d:
      goto code_r0x80128ac8;
    case 0x2e:
      pbVar10 = pbVar10 + 2;
      bVar1 = *pbVar10;
      if (bVar1 == 0x2a) {
        PRNT_OBJ_168();
        return;
      }
      unaff_s4 = (int *)0x0;
      while ((bVar1 < 0x80 && (param_1 = (uint)*pbVar10, ((&DAT_80193079)[param_1] & 4) != 0))) {
        pbVar10 = pbVar10 + 1;
        bVar1 = *pbVar10;
        unaff_s4 = (int *)((int)unaff_s4 * 10 + -0x30 + param_1);
      }
      pbVar10 = pbVar10 + -1;
      if ((int)unaff_s4 < 0) {
        PRNT_OBJ_7C();
        return;
      }
      break;
    case 0x30:
      unaff_s3 = unaff_s3 | 0x20;
      pbVar10 = unaff_s7;
      break;
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x39:
      in_stack_00000044 = (int *)0x0;
      goto PRNT_OBJ_184;
    case 0x44:
      unaff_s3 = unaff_s3 | 1;
    case 100:
    case 0x69:
      if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
        PRNT_OBJ_244();
        return;
      }
      piVar4 = *ppiVar6;
      uVar5 = 10;
      if ((int)piVar4 < 0) {
        PRNT_OBJ_3CC();
        return;
      }
code_r0x80128db4:
      in_stack_0000003c = unaff_s4;
      if (-1 < (int)unaff_s4) {
        unaff_s3 = unaff_s3 & 0xffffffdf;
      }
      pcVar7 = (char *)&stack0x00000038;
      if ((piVar4 != (int *)0x0) || (iVar9 = (int)auStackX_0 - (int)pcVar7, unaff_s4 != (int *)0x0))
      goto PRNT_OBJ_3F4;
      goto PRNT_OBJ_468;
    case 0x4c:
      pbVar10 = unaff_s7;
      break;
    case 0x4f:
      unaff_s3 = unaff_s3 | 1;
    case 0x6f:
      if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
        PRNT_OBJ_3CC(param_1,8);
        return;
      }
      PRNT_OBJ_3C8(param_1,8);
      return;
    case 0x55:
      unaff_s3 = unaff_s3 | 1;
    case 0x75:
      if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
        PRNT_OBJ_3CC(param_1,10);
        return;
      }
      PRNT_OBJ_3C8(param_1,10);
      return;
    case 0x58:
      in_stack_00000048 = s_0123456789ABCDEF_80122b44;
    case 0x78:
      if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
        PRNT_OBJ_3B4(param_1,0x10);
        return;
      }
      piVar4 = *ppiVar6;
      uVar5 = 0x10;
      unaff_s8 = 0;
      if (((unaff_s3 & 8) != 0) && (piVar4 != (int *)0x0)) {
        unaff_s3 = unaff_s3 | 0x40;
        unaff_s8 = 0;
      }
      goto code_r0x80128db4;
    case 99:
      PRNT_OBJ_46C();
      return;
    case 0x68:
      unaff_s3 = unaff_s3 | 4;
      pbVar10 = unaff_s7;
      break;
    case 0x6c:
      unaff_s3 = unaff_s3 | 1;
      pbVar10 = unaff_s7;
      break;
    case 0x6e:
      if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
        *(undefined2 *)*ppiVar6 = uStack00000038;
        PRNT_OBJ_65C();
        return;
      }
      **ppiVar6 = (int)_uStack00000038;
      PRNT_OBJ_65C();
      return;
    case 0x70:
      PRNT_OBJ_3C8(param_1,0x10);
      return;
    case 0x73:
      pcVar7 = (char *)*ppiVar6;
      if ((int *)pcVar7 == (int *)0x0) {
        pcVar7 = s__null__80122b3c;
      }
      if ((int)unaff_s4 < 0) {
        iVar9 = loader_entry_801293b8(pcVar7);
        unaff_s8 = 0;
      }
      else {
        pvVar3 = memchr((uchar *)pcVar7,'\0',(int)unaff_s4);
        iVar9 = (int)pvVar3 - (int)pcVar7;
        if ((pvVar3 == (void *)0x0) || (unaff_s8 = 0, (int)unaff_s4 < iVar9)) {
          PRNT_OBJ_334();
          return;
        }
      }
      goto code_r0x80128e54;
    }
  } while( true );
PRNT_OBJ_C4:
  unaff_s1 = ppiVar6 + 1;
  in_stack_00000044 = *ppiVar6;
  ppiVar6 = unaff_s1;
  pbVar10 = unaff_s7;
  if ((int)in_stack_00000044 < 0) goto code_r0x80128ac0;
  goto code_r0x80128a64;
code_r0x80128ac0:
  in_stack_00000044 = (int *)-(int)in_stack_00000044;
  goto code_r0x80128ac8;
  while (((&DAT_80193079)[*unaff_s7] & 4) != 0) {
PRNT_OBJ_184:
    bVar1 = *unaff_s7;
    unaff_s7 = unaff_s7 + 1;
    in_stack_00000044 = (int *)((int)in_stack_00000044 * 10 + -0x30 + (uint)bVar1);
    if (0x7f < *unaff_s7) break;
  }
  PRNT_OBJ_7C();
  return;
PRNT_OBJ_3F4:
  do {
    piVar8 = (int *)pcVar7;
    piVar11 = (int *)((uint)piVar4 / uVar5);
    if (uVar5 == 0) {
      trap(0x1c00);
    }
    uVar2 = in_stack_00000048[(uint)piVar4 % uVar5];
    pcVar7 = (char *)((int)piVar8 + -1);
    *pcVar7 = uVar2;
    piVar4 = piVar11;
  } while (piVar11 != (int *)0x0);
  in_stack_00000048 = s_0123456789abcdef_80122b28;
  if ((unaff_s3 & 8) != 0) {
    iVar9 = (int)auStackX_0 - (int)pcVar7;
    if ((uVar5 != 8) || (iVar9 = (int)auStackX_0 - (int)pcVar7, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar7 = (char *)((int)piVar8 + -2);
    *pcVar7 = '0';
  }
  iVar9 = (int)auStackX_0 - (int)pcVar7;
PRNT_OBJ_468:
  iVar9 = iVar9 + 0x38;
code_r0x80128e54:
  piVar4 = (int *)(iVar9 + in_stack_00000040);
  if (unaff_s8 != 0) {
    piVar4 = (int *)((int)piVar4 + 1);
  }
  if ((unaff_s3 & 0x40) != 0) {
    piVar4 = (int *)((int)piVar4 + 2);
  }
  piVar8 = in_stack_0000003c;
  if ((int)in_stack_0000003c < (int)piVar4) {
    piVar8 = piVar4;
  }
  if ((((unaff_s3 & 0x30) == 0) && (in_stack_00000044 != (int *)0x0)) &&
     (piVar11 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x20);
      piVar11 = (int *)((int)piVar11 + 1);
    } while ((int)piVar11 < (int)in_stack_00000044);
  }
  if (unaff_s8 != 0) {
    _putchar();
  }
  if ((unaff_s3 & 0x40) != 0) {
    _putchar(0x30);
    _putchar((int)(char)*unaff_s7);
  }
  if (((unaff_s3 & 0x30) == 0x20) && (piVar11 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x30);
      piVar11 = (int *)((int)piVar11 + 1);
    } while ((int)piVar11 < (int)in_stack_00000044);
  }
  if ((int)piVar4 < (int)in_stack_0000003c) {
    do {
      _putchar(0x30);
      piVar4 = (int *)((int)piVar4 + 1);
    } while ((int)piVar4 < (int)in_stack_0000003c);
  }
  while (iVar9 = iVar9 + -1, -1 < iVar9) {
    uVar2 = *pcVar7;
    pcVar7 = (char *)((int)pcVar7 + 1);
    _putchar((int)(char)uVar2);
  }
  while (in_stack_00000040 = in_stack_00000040 + -1, -1 < in_stack_00000040) {
    _putchar(0x30);
  }
  if (((unaff_s3 & 0x10) != 0) && (piVar4 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x20);
      piVar4 = (int *)((int)piVar4 + 1);
    } while ((int)piVar4 < (int)in_stack_00000044);
  }
  piVar4 = in_stack_00000044;
  if ((int)in_stack_00000044 < (int)piVar8) {
    piVar4 = piVar8;
  }
  _uStack00000038 = (uchar *)((int)_uStack00000038 + (int)piVar4);
  PRNT_OBJ_65C();
  return;
}



/* 80128ad0 */
/* existing catalogue symbol. switch dispatch / loop / invokes PRNT_OBJ_168, PRNT_OBJ_244, PRNT_OBJ_334, PRNT_OBJ_3B4, PRNT_OBJ_3C8, PRNT_OBJ_3CC, PRNT_OBJ_46C, PRNT_OBJ_65C, PRNT_OBJ_664, PRNT_OBJ_7C, _putchar, _putchar_flash, memchr, trap */


void PRNT_OBJ_E8(uint param_1)

{
  byte bVar1;
  uchar uVar2;
  void *pvVar3;
  int *piVar4;
  uint uVar5;
  int **ppiVar6;
  int **unaff_s1;
  char *pcVar7;
  uint unaff_s3;
  int *unaff_s4;
  int *piVar8;
  int iVar9;
  byte *unaff_s7;
  byte *pbVar10;
  int iVar11;
  int *piVar12;
  undefined auStackX_0 [16];
  undefined2 uStack00000038;
  int *in_stack_0000003c;
  int in_stack_00000040;
  int *in_stack_00000044;
  char *in_stack_00000048;
  undefined auStack_38 [56];
  
code_r0x80128ad0:
  iVar11 = 0x2b;
  pbVar10 = unaff_s7;
code_r0x80128a64:
  unaff_s7 = pbVar10 + 1;
  ppiVar6 = unaff_s1;
  switch(*unaff_s7) {
  case 0:
PRNT_OBJ_630:
    _putchar_flash();
    PRNT_OBJ_664();
    return;
  default:
    uVar5 = (uint)(char)*unaff_s7;
    _uStack00000038 = (uchar *)((int)_uStack00000038 + 1);
    do {
      _putchar(uVar5);
      unaff_s7 = unaff_s7 + 1;
      uVar5 = (uint)*unaff_s7;
      if (uVar5 == 0) goto PRNT_OBJ_630;
      unaff_s3 = 0;
    } while (uVar5 != 0x25);
    unaff_s4 = (int *)0xffffffff;
    iVar11 = 0;
    in_stack_0000003c = (int *)0x0;
    in_stack_00000040 = 0;
    in_stack_00000044 = (int *)0x0;
    param_1 = 0x25;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x20:
    pbVar10 = unaff_s7;
    if (iVar11 == 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x80128a64;
  case 0x23:
    unaff_s3 = unaff_s3 | 8;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x2a:
    ppiVar6 = unaff_s1 + 1;
    in_stack_00000044 = *unaff_s1;
    unaff_s1 = ppiVar6;
    pbVar10 = unaff_s7;
    if (-1 < (int)in_stack_00000044) goto code_r0x80128a64;
    in_stack_00000044 = (int *)-(int)in_stack_00000044;
  case 0x2d:
    unaff_s3 = unaff_s3 | 0x10;
    unaff_s1 = ppiVar6;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x2b:
    goto code_r0x80128ad0;
  case 0x2e:
    pbVar10 = pbVar10 + 2;
    bVar1 = *pbVar10;
    if (bVar1 == 0x2a) {
      PRNT_OBJ_168();
      return;
    }
    unaff_s4 = (int *)0x0;
    while ((bVar1 < 0x80 && (param_1 = (uint)*pbVar10, ((&DAT_80193079)[param_1] & 4) != 0))) {
      pbVar10 = pbVar10 + 1;
      bVar1 = *pbVar10;
      unaff_s4 = (int *)((int)unaff_s4 * 10 + -0x30 + param_1);
    }
    pbVar10 = pbVar10 + -1;
    if ((int)unaff_s4 < 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x80128a64;
  case 0x30:
    unaff_s3 = unaff_s3 | 0x20;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x31:
  case 0x32:
  case 0x33:
  case 0x34:
  case 0x35:
  case 0x36:
  case 0x37:
  case 0x38:
  case 0x39:
    in_stack_00000044 = (int *)0x0;
    goto PRNT_OBJ_184;
  case 0x44:
    unaff_s3 = unaff_s3 | 1;
  case 100:
  case 0x69:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_244();
      return;
    }
    piVar4 = *unaff_s1;
    uVar5 = 10;
    if ((int)piVar4 < 0) {
      PRNT_OBJ_3CC();
      return;
    }
    goto code_r0x80128db4;
  case 0x4c:
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x4f:
    unaff_s3 = unaff_s3 | 1;
  case 0x6f:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_3CC(param_1,8);
      return;
    }
    PRNT_OBJ_3C8(param_1,8);
    return;
  case 0x55:
    unaff_s3 = unaff_s3 | 1;
  case 0x75:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_3CC(param_1,10);
      return;
    }
    PRNT_OBJ_3C8(param_1,10);
    return;
  case 0x58:
    in_stack_00000048 = s_0123456789ABCDEF_80122b44;
  case 0x78:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_3B4(param_1,0x10);
      return;
    }
    piVar4 = *unaff_s1;
    uVar5 = 0x10;
    iVar11 = 0;
    if (((unaff_s3 & 8) != 0) && (piVar4 != (int *)0x0)) {
      unaff_s3 = unaff_s3 | 0x40;
      iVar11 = 0;
    }
code_r0x80128db4:
    in_stack_0000003c = unaff_s4;
    if (-1 < (int)unaff_s4) {
      unaff_s3 = unaff_s3 & 0xffffffdf;
    }
    pcVar7 = (char *)&stack0x00000038;
    if ((piVar4 != (int *)0x0) || (iVar9 = (int)auStackX_0 - (int)pcVar7, unaff_s4 != (int *)0x0))
    goto PRNT_OBJ_3F4;
    goto PRNT_OBJ_468;
  case 99:
    PRNT_OBJ_46C();
    return;
  case 0x68:
    unaff_s3 = unaff_s3 | 4;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x6c:
    break;
  case 0x6e:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      *(undefined2 *)*unaff_s1 = uStack00000038;
      PRNT_OBJ_65C();
      return;
    }
    **unaff_s1 = (int)_uStack00000038;
    PRNT_OBJ_65C();
    return;
  case 0x70:
    PRNT_OBJ_3C8(param_1,0x10);
    return;
  case 0x73:
    pcVar7 = (char *)*unaff_s1;
    if ((int *)pcVar7 == (int *)0x0) {
      pcVar7 = s__null__80122b3c;
    }
    if ((int)unaff_s4 < 0) {
      iVar9 = loader_entry_801293b8(pcVar7);
      iVar11 = 0;
    }
    else {
      pvVar3 = memchr((uchar *)pcVar7,'\0',(int)unaff_s4);
      iVar9 = (int)pvVar3 - (int)pcVar7;
      if ((pvVar3 == (void *)0x0) || (iVar11 = 0, (int)unaff_s4 < iVar9)) {
        PRNT_OBJ_334();
        return;
      }
    }
    goto code_r0x80128e54;
  }
  unaff_s3 = unaff_s3 | 1;
  pbVar10 = unaff_s7;
  goto code_r0x80128a64;
  while (((&DAT_80193079)[*unaff_s7] & 4) != 0) {
PRNT_OBJ_184:
    bVar1 = *unaff_s7;
    unaff_s7 = unaff_s7 + 1;
    in_stack_00000044 = (int *)((int)in_stack_00000044 * 10 + -0x30 + (uint)bVar1);
    if (0x7f < *unaff_s7) break;
  }
  PRNT_OBJ_7C();
  return;
PRNT_OBJ_3F4:
  do {
    piVar8 = (int *)pcVar7;
    piVar12 = (int *)((uint)piVar4 / uVar5);
    if (uVar5 == 0) {
      trap(0x1c00);
    }
    uVar2 = in_stack_00000048[(uint)piVar4 % uVar5];
    pcVar7 = (char *)((int)piVar8 + -1);
    *pcVar7 = uVar2;
    piVar4 = piVar12;
  } while (piVar12 != (int *)0x0);
  in_stack_00000048 = s_0123456789abcdef_80122b28;
  if ((unaff_s3 & 8) != 0) {
    iVar9 = (int)auStackX_0 - (int)pcVar7;
    if ((uVar5 != 8) || (iVar9 = (int)auStackX_0 - (int)pcVar7, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar7 = (char *)((int)piVar8 + -2);
    *pcVar7 = '0';
  }
  iVar9 = (int)auStackX_0 - (int)pcVar7;
PRNT_OBJ_468:
  iVar9 = iVar9 + 0x38;
code_r0x80128e54:
  piVar4 = (int *)(iVar9 + in_stack_00000040);
  if (iVar11 != 0) {
    piVar4 = (int *)((int)piVar4 + 1);
  }
  if ((unaff_s3 & 0x40) != 0) {
    piVar4 = (int *)((int)piVar4 + 2);
  }
  piVar8 = in_stack_0000003c;
  if ((int)in_stack_0000003c < (int)piVar4) {
    piVar8 = piVar4;
  }
  if ((((unaff_s3 & 0x30) == 0) && (in_stack_00000044 != (int *)0x0)) &&
     (piVar12 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x20);
      piVar12 = (int *)((int)piVar12 + 1);
    } while ((int)piVar12 < (int)in_stack_00000044);
  }
  if (iVar11 != 0) {
    _putchar();
  }
  if ((unaff_s3 & 0x40) != 0) {
    _putchar(0x30);
    _putchar((int)(char)*unaff_s7);
  }
  if (((unaff_s3 & 0x30) == 0x20) && (piVar12 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x30);
      piVar12 = (int *)((int)piVar12 + 1);
    } while ((int)piVar12 < (int)in_stack_00000044);
  }
  if ((int)piVar4 < (int)in_stack_0000003c) {
    do {
      _putchar(0x30);
      piVar4 = (int *)((int)piVar4 + 1);
    } while ((int)piVar4 < (int)in_stack_0000003c);
  }
  while (iVar9 = iVar9 + -1, -1 < iVar9) {
    uVar2 = *pcVar7;
    pcVar7 = (char *)((int)pcVar7 + 1);
    _putchar((int)(char)uVar2);
  }
  while (in_stack_00000040 = in_stack_00000040 + -1, -1 < in_stack_00000040) {
    _putchar(0x30);
  }
  if (((unaff_s3 & 0x10) != 0) && (piVar4 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x20);
      piVar4 = (int *)((int)piVar4 + 1);
    } while ((int)piVar4 < (int)in_stack_00000044);
  }
  piVar4 = in_stack_00000044;
  if ((int)in_stack_00000044 < (int)piVar8) {
    piVar4 = piVar8;
  }
  _uStack00000038 = (uchar *)((int)_uStack00000038 + (int)piVar4);
  PRNT_OBJ_65C();
  return;
}



/* 80128ad8 */
/* existing catalogue symbol. switch dispatch / loop / invokes PRNT_OBJ_168, PRNT_OBJ_244, PRNT_OBJ_334, PRNT_OBJ_3B4, PRNT_OBJ_3C8, PRNT_OBJ_3CC, PRNT_OBJ_46C, PRNT_OBJ_65C, PRNT_OBJ_664, PRNT_OBJ_7C, _putchar, _putchar_flash, memchr, trap */


void PRNT_OBJ_F0(uint param_1)

{
  byte bVar1;
  uchar uVar2;
  void *pvVar3;
  int *piVar4;
  uint uVar5;
  int *piVar6;
  int **ppiVar7;
  int **unaff_s1;
  char *pcVar8;
  uint unaff_s3;
  int iVar9;
  byte *unaff_s7;
  byte *pbVar10;
  int unaff_s8;
  int *piVar11;
  undefined auStackX_0 [16];
  undefined2 uStack00000038;
  int *in_stack_0000003c;
  int in_stack_00000040;
  int *in_stack_00000044;
  char *in_stack_00000048;
  undefined auStack_38 [56];
  
code_r0x80128ad8:
  pbVar10 = unaff_s7 + 1;
  bVar1 = *pbVar10;
  if (bVar1 == 0x2a) {
    PRNT_OBJ_168();
    return;
  }
  piVar6 = (int *)0x0;
  while ((bVar1 < 0x80 && (param_1 = (uint)*pbVar10, ((&DAT_80193079)[param_1] & 4) != 0))) {
    pbVar10 = pbVar10 + 1;
    bVar1 = *pbVar10;
    piVar6 = (int *)((int)piVar6 * 10 + -0x30 + param_1);
  }
  unaff_s7 = pbVar10 + -1;
  if ((int)piVar6 < 0) {
    PRNT_OBJ_7C();
    return;
  }
code_r0x80128a64:
  unaff_s7 = unaff_s7 + 1;
  ppiVar7 = unaff_s1;
  switch(*unaff_s7) {
  case 0:
PRNT_OBJ_630:
    _putchar_flash();
    PRNT_OBJ_664();
    return;
  default:
    uVar5 = (uint)(char)*unaff_s7;
    _uStack00000038 = (uchar *)((int)_uStack00000038 + 1);
    do {
      _putchar(uVar5);
      unaff_s7 = unaff_s7 + 1;
      uVar5 = (uint)*unaff_s7;
      if (uVar5 == 0) goto PRNT_OBJ_630;
      unaff_s3 = 0;
    } while (uVar5 != 0x25);
    piVar6 = (int *)0xffffffff;
    unaff_s8 = 0;
    in_stack_0000003c = (int *)0x0;
    in_stack_00000040 = 0;
    in_stack_00000044 = (int *)0x0;
    param_1 = 0x25;
    goto code_r0x80128a64;
  case 0x20:
    if (unaff_s8 == 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x80128a64;
  case 0x23:
    unaff_s3 = unaff_s3 | 8;
    goto code_r0x80128a64;
  case 0x2a:
    ppiVar7 = unaff_s1 + 1;
    in_stack_00000044 = *unaff_s1;
    unaff_s1 = ppiVar7;
    if (-1 < (int)in_stack_00000044) goto code_r0x80128a64;
    in_stack_00000044 = (int *)-(int)in_stack_00000044;
  case 0x2d:
    unaff_s3 = unaff_s3 | 0x10;
    unaff_s1 = ppiVar7;
    goto code_r0x80128a64;
  case 0x2b:
    unaff_s8 = 0x2b;
    goto code_r0x80128a64;
  case 0x2e:
    goto code_r0x80128ad8;
  case 0x30:
    unaff_s3 = unaff_s3 | 0x20;
    goto code_r0x80128a64;
  case 0x31:
  case 0x32:
  case 0x33:
  case 0x34:
  case 0x35:
  case 0x36:
  case 0x37:
  case 0x38:
  case 0x39:
    in_stack_00000044 = (int *)0x0;
    goto PRNT_OBJ_184;
  case 0x44:
    unaff_s3 = unaff_s3 | 1;
  case 100:
  case 0x69:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_244();
      return;
    }
    piVar4 = *unaff_s1;
    uVar5 = 10;
    if ((int)piVar4 < 0) {
      PRNT_OBJ_3CC();
      return;
    }
    goto code_r0x80128db4;
  case 0x4c:
    goto code_r0x80128a64;
  case 0x4f:
    unaff_s3 = unaff_s3 | 1;
  case 0x6f:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_3CC(param_1,8);
      return;
    }
    PRNT_OBJ_3C8(param_1,8);
    return;
  case 0x55:
    unaff_s3 = unaff_s3 | 1;
  case 0x75:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_3CC(param_1,10);
      return;
    }
    PRNT_OBJ_3C8(param_1,10);
    return;
  case 0x58:
    in_stack_00000048 = s_0123456789ABCDEF_80122b44;
  case 0x78:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_3B4(param_1,0x10);
      return;
    }
    piVar4 = *unaff_s1;
    uVar5 = 0x10;
    unaff_s8 = 0;
    if (((unaff_s3 & 8) != 0) && (piVar4 != (int *)0x0)) {
      unaff_s3 = unaff_s3 | 0x40;
      unaff_s8 = 0;
    }
code_r0x80128db4:
    in_stack_0000003c = piVar6;
    if (-1 < (int)piVar6) {
      unaff_s3 = unaff_s3 & 0xffffffdf;
    }
    pcVar8 = (char *)&stack0x00000038;
    if ((piVar4 != (int *)0x0) || (iVar9 = (int)auStackX_0 - (int)pcVar8, piVar6 != (int *)0x0))
    goto PRNT_OBJ_3F4;
    goto PRNT_OBJ_468;
  case 99:
    PRNT_OBJ_46C();
    return;
  case 0x68:
    unaff_s3 = unaff_s3 | 4;
    goto code_r0x80128a64;
  case 0x6c:
    break;
  case 0x6e:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      *(undefined2 *)*unaff_s1 = uStack00000038;
      PRNT_OBJ_65C();
      return;
    }
    **unaff_s1 = (int)_uStack00000038;
    PRNT_OBJ_65C();
    return;
  case 0x70:
    PRNT_OBJ_3C8(param_1,0x10);
    return;
  case 0x73:
    pcVar8 = (char *)*unaff_s1;
    if ((int *)pcVar8 == (int *)0x0) {
      pcVar8 = s__null__80122b3c;
    }
    if ((int)piVar6 < 0) {
      iVar9 = loader_entry_801293b8(pcVar8);
      unaff_s8 = 0;
    }
    else {
      pvVar3 = memchr((uchar *)pcVar8,'\0',(int)piVar6);
      iVar9 = (int)pvVar3 - (int)pcVar8;
      if ((pvVar3 == (void *)0x0) || (unaff_s8 = 0, (int)piVar6 < iVar9)) {
        PRNT_OBJ_334();
        return;
      }
    }
    goto code_r0x80128e54;
  }
  unaff_s3 = unaff_s3 | 1;
  goto code_r0x80128a64;
  while (((&DAT_80193079)[*unaff_s7] & 4) != 0) {
PRNT_OBJ_184:
    bVar1 = *unaff_s7;
    unaff_s7 = unaff_s7 + 1;
    in_stack_00000044 = (int *)((int)in_stack_00000044 * 10 + -0x30 + (uint)bVar1);
    if (0x7f < *unaff_s7) break;
  }
  PRNT_OBJ_7C();
  return;
PRNT_OBJ_3F4:
  do {
    piVar6 = (int *)pcVar8;
    piVar11 = (int *)((uint)piVar4 / uVar5);
    if (uVar5 == 0) {
      trap(0x1c00);
    }
    uVar2 = in_stack_00000048[(uint)piVar4 % uVar5];
    pcVar8 = (char *)((int)piVar6 + -1);
    *pcVar8 = uVar2;
    piVar4 = piVar11;
  } while (piVar11 != (int *)0x0);
  in_stack_00000048 = s_0123456789abcdef_80122b28;
  if ((unaff_s3 & 8) != 0) {
    iVar9 = (int)auStackX_0 - (int)pcVar8;
    if ((uVar5 != 8) || (iVar9 = (int)auStackX_0 - (int)pcVar8, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar8 = (char *)((int)piVar6 + -2);
    *pcVar8 = '0';
  }
  iVar9 = (int)auStackX_0 - (int)pcVar8;
PRNT_OBJ_468:
  iVar9 = iVar9 + 0x38;
code_r0x80128e54:
  piVar6 = (int *)(iVar9 + in_stack_00000040);
  if (unaff_s8 != 0) {
    piVar6 = (int *)((int)piVar6 + 1);
  }
  if ((unaff_s3 & 0x40) != 0) {
    piVar6 = (int *)((int)piVar6 + 2);
  }
  piVar4 = in_stack_0000003c;
  if ((int)in_stack_0000003c < (int)piVar6) {
    piVar4 = piVar6;
  }
  if ((((unaff_s3 & 0x30) == 0) && (in_stack_00000044 != (int *)0x0)) &&
     (piVar11 = piVar4, (int)piVar4 < (int)in_stack_00000044)) {
    do {
      _putchar(0x20);
      piVar11 = (int *)((int)piVar11 + 1);
    } while ((int)piVar11 < (int)in_stack_00000044);
  }
  if (unaff_s8 != 0) {
    _putchar();
  }
  if ((unaff_s3 & 0x40) != 0) {
    _putchar(0x30);
    _putchar((int)(char)*unaff_s7);
  }
  if (((unaff_s3 & 0x30) == 0x20) && (piVar11 = piVar4, (int)piVar4 < (int)in_stack_00000044)) {
    do {
      _putchar(0x30);
      piVar11 = (int *)((int)piVar11 + 1);
    } while ((int)piVar11 < (int)in_stack_00000044);
  }
  if ((int)piVar6 < (int)in_stack_0000003c) {
    do {
      _putchar(0x30);
      piVar6 = (int *)((int)piVar6 + 1);
    } while ((int)piVar6 < (int)in_stack_0000003c);
  }
  while (iVar9 = iVar9 + -1, -1 < iVar9) {
    uVar2 = *pcVar8;
    pcVar8 = (char *)((int)pcVar8 + 1);
    _putchar((int)(char)uVar2);
  }
  while (in_stack_00000040 = in_stack_00000040 + -1, -1 < in_stack_00000040) {
    _putchar(0x30);
  }
  if (((unaff_s3 & 0x10) != 0) && (piVar6 = piVar4, (int)piVar4 < (int)in_stack_00000044)) {
    do {
      _putchar(0x20);
      piVar6 = (int *)((int)piVar6 + 1);
    } while ((int)piVar6 < (int)in_stack_00000044);
  }
  piVar6 = in_stack_00000044;
  if ((int)in_stack_00000044 < (int)piVar4) {
    piVar6 = piVar4;
  }
  _uStack00000038 = (uchar *)((int)_uStack00000038 + (int)piVar6);
  PRNT_OBJ_65C();
  return;
}



/* 80128b50 */
/* existing catalogue symbol. switch dispatch / loop / invokes PRNT_OBJ_168, PRNT_OBJ_244, PRNT_OBJ_334, PRNT_OBJ_3B4, PRNT_OBJ_3C8, PRNT_OBJ_3CC, PRNT_OBJ_46C, PRNT_OBJ_65C, PRNT_OBJ_664, PRNT_OBJ_7C, _putchar, _putchar_flash, memchr, trap */


void PRNT_OBJ_168(uint param_1)

{
  byte bVar1;
  uchar uVar2;
  void *pvVar3;
  int *piVar4;
  uint uVar5;
  int *unaff_s0;
  int **ppiVar6;
  int **unaff_s1;
  char *pcVar7;
  uint unaff_s3;
  int *unaff_s4;
  int *piVar8;
  int iVar9;
  byte *pbVar10;
  byte *unaff_s7;
  int unaff_s8;
  int *piVar11;
  undefined auStackX_0 [16];
  undefined2 uStack00000038;
  int *in_stack_0000003c;
  int in_stack_00000040;
  int *in_stack_00000044;
  char *in_stack_00000048;
  undefined auStack_38 [56];
  
  do {
    if ((int)unaff_s0 < 0) {
      PRNT_OBJ_7C();
      return;
    }
code_r0x80128a64:
    pbVar10 = unaff_s7 + 1;
    ppiVar6 = unaff_s1;
    switch(*pbVar10) {
    case 0:
PRNT_OBJ_630:
      _putchar_flash();
      PRNT_OBJ_664();
      return;
    default:
      uVar5 = (uint)(char)*pbVar10;
      _uStack00000038 = (uchar *)((int)_uStack00000038 + 1);
      do {
        _putchar(uVar5);
        pbVar10 = pbVar10 + 1;
        uVar5 = (uint)*pbVar10;
        if (uVar5 == 0) goto PRNT_OBJ_630;
        unaff_s3 = 0;
      } while (uVar5 != 0x25);
      unaff_s4 = (int *)0xffffffff;
      unaff_s8 = 0;
      in_stack_0000003c = (int *)0x0;
      in_stack_00000040 = 0;
      in_stack_00000044 = (int *)0x0;
      param_1 = 0x25;
      unaff_s7 = pbVar10;
      goto code_r0x80128a64;
    case 0x20:
      unaff_s7 = pbVar10;
      if (unaff_s8 == 0) {
        PRNT_OBJ_7C();
        return;
      }
      goto code_r0x80128a64;
    case 0x23:
      unaff_s3 = unaff_s3 | 8;
      unaff_s7 = pbVar10;
      goto code_r0x80128a64;
    case 0x2a:
      ppiVar6 = unaff_s1 + 1;
      in_stack_00000044 = *unaff_s1;
      unaff_s1 = ppiVar6;
      unaff_s7 = pbVar10;
      if (-1 < (int)in_stack_00000044) goto code_r0x80128a64;
      in_stack_00000044 = (int *)-(int)in_stack_00000044;
    case 0x2d:
      unaff_s3 = unaff_s3 | 0x10;
      unaff_s1 = ppiVar6;
      unaff_s7 = pbVar10;
      goto code_r0x80128a64;
    case 0x2b:
      unaff_s8 = 0x2b;
      unaff_s7 = pbVar10;
      goto code_r0x80128a64;
    case 0x2e:
      pbVar10 = unaff_s7 + 2;
      bVar1 = *pbVar10;
      if (bVar1 == 0x2a) {
        PRNT_OBJ_168();
        return;
      }
      unaff_s0 = (int *)0x0;
      while ((bVar1 < 0x80 && (param_1 = (uint)*pbVar10, ((&DAT_80193079)[param_1] & 4) != 0))) {
        pbVar10 = pbVar10 + 1;
        bVar1 = *pbVar10;
        unaff_s0 = (int *)((int)unaff_s0 * 10 + -0x30 + param_1);
      }
      unaff_s7 = pbVar10 + -1;
      unaff_s4 = unaff_s0;
      break;
    case 0x30:
      unaff_s3 = unaff_s3 | 0x20;
      unaff_s7 = pbVar10;
      goto code_r0x80128a64;
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x39:
      in_stack_00000044 = (int *)0x0;
      goto PRNT_OBJ_184;
    case 0x44:
      unaff_s3 = unaff_s3 | 1;
    case 100:
    case 0x69:
      if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
        PRNT_OBJ_244();
        return;
      }
      piVar4 = *unaff_s1;
      uVar5 = 10;
      if ((int)piVar4 < 0) {
        PRNT_OBJ_3CC();
        return;
      }
      goto code_r0x80128db4;
    case 0x4c:
      unaff_s7 = pbVar10;
      goto code_r0x80128a64;
    case 0x4f:
      unaff_s3 = unaff_s3 | 1;
    case 0x6f:
      if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
        PRNT_OBJ_3CC(param_1,8);
        return;
      }
      PRNT_OBJ_3C8(param_1,8);
      return;
    case 0x55:
      unaff_s3 = unaff_s3 | 1;
    case 0x75:
      if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
        PRNT_OBJ_3CC(param_1,10);
        return;
      }
      PRNT_OBJ_3C8(param_1,10);
      return;
    case 0x58:
      in_stack_00000048 = s_0123456789ABCDEF_80122b44;
    case 0x78:
      if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
        PRNT_OBJ_3B4(param_1,0x10);
        return;
      }
      piVar4 = *unaff_s1;
      uVar5 = 0x10;
      unaff_s8 = 0;
      if (((unaff_s3 & 8) != 0) && (piVar4 != (int *)0x0)) {
        unaff_s3 = unaff_s3 | 0x40;
        unaff_s8 = 0;
      }
code_r0x80128db4:
      in_stack_0000003c = unaff_s4;
      if (-1 < (int)unaff_s4) {
        unaff_s3 = unaff_s3 & 0xffffffdf;
      }
      pcVar7 = (char *)&stack0x00000038;
      if ((piVar4 != (int *)0x0) || (iVar9 = (int)auStackX_0 - (int)pcVar7, unaff_s4 != (int *)0x0))
      goto PRNT_OBJ_3F4;
      goto PRNT_OBJ_468;
    case 99:
      PRNT_OBJ_46C();
      return;
    case 0x68:
      unaff_s3 = unaff_s3 | 4;
      unaff_s7 = pbVar10;
      goto code_r0x80128a64;
    case 0x6c:
      goto PRNT_OBJ_1EC;
    case 0x6e:
      if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
        *(undefined2 *)*unaff_s1 = uStack00000038;
        PRNT_OBJ_65C();
        return;
      }
      **unaff_s1 = (int)_uStack00000038;
      PRNT_OBJ_65C();
      return;
    case 0x70:
      PRNT_OBJ_3C8(param_1,0x10);
      return;
    case 0x73:
      pcVar7 = (char *)*unaff_s1;
      if ((int *)pcVar7 == (int *)0x0) {
        pcVar7 = s__null__80122b3c;
      }
      if ((int)unaff_s4 < 0) {
        iVar9 = loader_entry_801293b8(pcVar7);
        unaff_s8 = 0;
      }
      else {
        pvVar3 = memchr((uchar *)pcVar7,'\0',(int)unaff_s4);
        iVar9 = (int)pvVar3 - (int)pcVar7;
        if ((pvVar3 == (void *)0x0) || (unaff_s8 = 0, (int)unaff_s4 < iVar9)) {
          PRNT_OBJ_334();
          return;
        }
      }
      goto code_r0x80128e54;
    }
  } while( true );
PRNT_OBJ_1EC:
  unaff_s3 = unaff_s3 | 1;
  unaff_s7 = pbVar10;
  goto code_r0x80128a64;
  while (((&DAT_80193079)[*pbVar10] & 4) != 0) {
PRNT_OBJ_184:
    bVar1 = *pbVar10;
    pbVar10 = pbVar10 + 1;
    in_stack_00000044 = (int *)((int)in_stack_00000044 * 10 + -0x30 + (uint)bVar1);
    if (0x7f < *pbVar10) break;
  }
  PRNT_OBJ_7C();
  return;
PRNT_OBJ_3F4:
  do {
    piVar8 = (int *)pcVar7;
    piVar11 = (int *)((uint)piVar4 / uVar5);
    if (uVar5 == 0) {
      trap(0x1c00);
    }
    uVar2 = in_stack_00000048[(uint)piVar4 % uVar5];
    pcVar7 = (char *)((int)piVar8 + -1);
    *pcVar7 = uVar2;
    piVar4 = piVar11;
  } while (piVar11 != (int *)0x0);
  in_stack_00000048 = s_0123456789abcdef_80122b28;
  if ((unaff_s3 & 8) != 0) {
    iVar9 = (int)auStackX_0 - (int)pcVar7;
    if ((uVar5 != 8) || (iVar9 = (int)auStackX_0 - (int)pcVar7, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar7 = (char *)((int)piVar8 + -2);
    *pcVar7 = '0';
  }
  iVar9 = (int)auStackX_0 - (int)pcVar7;
PRNT_OBJ_468:
  iVar9 = iVar9 + 0x38;
code_r0x80128e54:
  piVar4 = (int *)(iVar9 + in_stack_00000040);
  if (unaff_s8 != 0) {
    piVar4 = (int *)((int)piVar4 + 1);
  }
  if ((unaff_s3 & 0x40) != 0) {
    piVar4 = (int *)((int)piVar4 + 2);
  }
  piVar8 = in_stack_0000003c;
  if ((int)in_stack_0000003c < (int)piVar4) {
    piVar8 = piVar4;
  }
  if ((((unaff_s3 & 0x30) == 0) && (in_stack_00000044 != (int *)0x0)) &&
     (piVar11 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x20);
      piVar11 = (int *)((int)piVar11 + 1);
    } while ((int)piVar11 < (int)in_stack_00000044);
  }
  if (unaff_s8 != 0) {
    _putchar();
  }
  if ((unaff_s3 & 0x40) != 0) {
    _putchar(0x30);
    _putchar((int)(char)*pbVar10);
  }
  if (((unaff_s3 & 0x30) == 0x20) && (piVar11 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x30);
      piVar11 = (int *)((int)piVar11 + 1);
    } while ((int)piVar11 < (int)in_stack_00000044);
  }
  if ((int)piVar4 < (int)in_stack_0000003c) {
    do {
      _putchar(0x30);
      piVar4 = (int *)((int)piVar4 + 1);
    } while ((int)piVar4 < (int)in_stack_0000003c);
  }
  while (iVar9 = iVar9 + -1, -1 < iVar9) {
    uVar2 = *pcVar7;
    pcVar7 = (char *)((int)pcVar7 + 1);
    _putchar((int)(char)uVar2);
  }
  while (in_stack_00000040 = in_stack_00000040 + -1, -1 < in_stack_00000040) {
    _putchar(0x30);
  }
  if (((unaff_s3 & 0x10) != 0) && (piVar4 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x20);
      piVar4 = (int *)((int)piVar4 + 1);
    } while ((int)piVar4 < (int)in_stack_00000044);
  }
  piVar4 = in_stack_00000044;
  if ((int)in_stack_00000044 < (int)piVar8) {
    piVar4 = piVar8;
  }
  _uStack00000038 = (uchar *)((int)_uStack00000038 + (int)piVar4);
  PRNT_OBJ_65C();
  return;
}



/* 80128b60 */
/* existing catalogue symbol. switch dispatch / loop / invokes PRNT_OBJ_168, PRNT_OBJ_244, PRNT_OBJ_334, PRNT_OBJ_3B4, PRNT_OBJ_3C8, PRNT_OBJ_3CC, PRNT_OBJ_46C, PRNT_OBJ_65C, PRNT_OBJ_664, PRNT_OBJ_7C, _putchar, _putchar_flash, memchr, trap */


void PRNT_OBJ_178(uint param_1)

{
  byte bVar1;
  uchar uVar2;
  void *pvVar3;
  int *piVar4;
  uint uVar5;
  int **ppiVar6;
  int **unaff_s1;
  char *pcVar7;
  uint unaff_s3;
  int *unaff_s4;
  int *piVar8;
  int iVar9;
  byte *pbVar10;
  byte *unaff_s7;
  int unaff_s8;
  int *piVar11;
  undefined auStackX_0 [16];
  undefined2 uStack00000038;
  int *in_stack_0000003c;
  int in_stack_00000040;
  int *in_stack_00000044;
  char *in_stack_00000048;
  undefined auStack_38 [56];
  
code_r0x80128b60:
  unaff_s3 = unaff_s3 | 0x20;
  pbVar10 = unaff_s7;
code_r0x80128a64:
  unaff_s7 = pbVar10 + 1;
  ppiVar6 = unaff_s1;
  switch(*unaff_s7) {
  case 0:
PRNT_OBJ_630:
    _putchar_flash();
    PRNT_OBJ_664();
    return;
  default:
    uVar5 = (uint)(char)*unaff_s7;
    _uStack00000038 = (uchar *)((int)_uStack00000038 + 1);
    do {
      _putchar(uVar5);
      unaff_s7 = unaff_s7 + 1;
      uVar5 = (uint)*unaff_s7;
      if (uVar5 == 0) goto PRNT_OBJ_630;
      unaff_s3 = 0;
    } while (uVar5 != 0x25);
    unaff_s4 = (int *)0xffffffff;
    unaff_s8 = 0;
    in_stack_0000003c = (int *)0x0;
    in_stack_00000040 = 0;
    in_stack_00000044 = (int *)0x0;
    param_1 = 0x25;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x20:
    pbVar10 = unaff_s7;
    if (unaff_s8 == 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x80128a64;
  case 0x23:
    unaff_s3 = unaff_s3 | 8;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x2a:
    ppiVar6 = unaff_s1 + 1;
    in_stack_00000044 = *unaff_s1;
    unaff_s1 = ppiVar6;
    pbVar10 = unaff_s7;
    if (-1 < (int)in_stack_00000044) goto code_r0x80128a64;
    in_stack_00000044 = (int *)-(int)in_stack_00000044;
  case 0x2d:
    unaff_s3 = unaff_s3 | 0x10;
    unaff_s1 = ppiVar6;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x2b:
    unaff_s8 = 0x2b;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x2e:
    pbVar10 = pbVar10 + 2;
    bVar1 = *pbVar10;
    if (bVar1 == 0x2a) {
      PRNT_OBJ_168();
      return;
    }
    unaff_s4 = (int *)0x0;
    while ((bVar1 < 0x80 && (param_1 = (uint)*pbVar10, ((&DAT_80193079)[param_1] & 4) != 0))) {
      pbVar10 = pbVar10 + 1;
      bVar1 = *pbVar10;
      unaff_s4 = (int *)((int)unaff_s4 * 10 + -0x30 + param_1);
    }
    pbVar10 = pbVar10 + -1;
    if ((int)unaff_s4 < 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x80128a64;
  case 0x30:
    goto code_r0x80128b60;
  case 0x31:
  case 0x32:
  case 0x33:
  case 0x34:
  case 0x35:
  case 0x36:
  case 0x37:
  case 0x38:
  case 0x39:
    in_stack_00000044 = (int *)0x0;
    goto PRNT_OBJ_184;
  case 0x44:
    unaff_s3 = unaff_s3 | 1;
  case 100:
  case 0x69:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_244();
      return;
    }
    piVar4 = *unaff_s1;
    uVar5 = 10;
    if ((int)piVar4 < 0) {
      PRNT_OBJ_3CC();
      return;
    }
    goto code_r0x80128db4;
  case 0x4c:
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x4f:
    unaff_s3 = unaff_s3 | 1;
  case 0x6f:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_3CC(param_1,8);
      return;
    }
    PRNT_OBJ_3C8(param_1,8);
    return;
  case 0x55:
    unaff_s3 = unaff_s3 | 1;
  case 0x75:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_3CC(param_1,10);
      return;
    }
    PRNT_OBJ_3C8(param_1,10);
    return;
  case 0x58:
    in_stack_00000048 = s_0123456789ABCDEF_80122b44;
  case 0x78:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_3B4(param_1,0x10);
      return;
    }
    piVar4 = *unaff_s1;
    uVar5 = 0x10;
    unaff_s8 = 0;
    if (((unaff_s3 & 8) != 0) && (piVar4 != (int *)0x0)) {
      unaff_s3 = unaff_s3 | 0x40;
      unaff_s8 = 0;
    }
code_r0x80128db4:
    in_stack_0000003c = unaff_s4;
    if (-1 < (int)unaff_s4) {
      unaff_s3 = unaff_s3 & 0xffffffdf;
    }
    pcVar7 = (char *)&stack0x00000038;
    if ((piVar4 != (int *)0x0) || (iVar9 = (int)auStackX_0 - (int)pcVar7, unaff_s4 != (int *)0x0))
    goto PRNT_OBJ_3F4;
    goto PRNT_OBJ_468;
  case 99:
    PRNT_OBJ_46C();
    return;
  case 0x68:
    unaff_s3 = unaff_s3 | 4;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x6c:
    break;
  case 0x6e:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      *(undefined2 *)*unaff_s1 = uStack00000038;
      PRNT_OBJ_65C();
      return;
    }
    **unaff_s1 = (int)_uStack00000038;
    PRNT_OBJ_65C();
    return;
  case 0x70:
    PRNT_OBJ_3C8(param_1,0x10);
    return;
  case 0x73:
    pcVar7 = (char *)*unaff_s1;
    if ((int *)pcVar7 == (int *)0x0) {
      pcVar7 = s__null__80122b3c;
    }
    if ((int)unaff_s4 < 0) {
      iVar9 = loader_entry_801293b8(pcVar7);
      unaff_s8 = 0;
    }
    else {
      pvVar3 = memchr((uchar *)pcVar7,'\0',(int)unaff_s4);
      iVar9 = (int)pvVar3 - (int)pcVar7;
      if ((pvVar3 == (void *)0x0) || (unaff_s8 = 0, (int)unaff_s4 < iVar9)) {
        PRNT_OBJ_334();
        return;
      }
    }
    goto code_r0x80128e54;
  }
  unaff_s3 = unaff_s3 | 1;
  pbVar10 = unaff_s7;
  goto code_r0x80128a64;
  while (((&DAT_80193079)[*unaff_s7] & 4) != 0) {
PRNT_OBJ_184:
    bVar1 = *unaff_s7;
    unaff_s7 = unaff_s7 + 1;
    in_stack_00000044 = (int *)((int)in_stack_00000044 * 10 + -0x30 + (uint)bVar1);
    if (0x7f < *unaff_s7) break;
  }
  PRNT_OBJ_7C();
  return;
PRNT_OBJ_3F4:
  do {
    piVar8 = (int *)pcVar7;
    piVar11 = (int *)((uint)piVar4 / uVar5);
    if (uVar5 == 0) {
      trap(0x1c00);
    }
    uVar2 = in_stack_00000048[(uint)piVar4 % uVar5];
    pcVar7 = (char *)((int)piVar8 + -1);
    *pcVar7 = uVar2;
    piVar4 = piVar11;
  } while (piVar11 != (int *)0x0);
  in_stack_00000048 = s_0123456789abcdef_80122b28;
  if ((unaff_s3 & 8) != 0) {
    iVar9 = (int)auStackX_0 - (int)pcVar7;
    if ((uVar5 != 8) || (iVar9 = (int)auStackX_0 - (int)pcVar7, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar7 = (char *)((int)piVar8 + -2);
    *pcVar7 = '0';
  }
  iVar9 = (int)auStackX_0 - (int)pcVar7;
PRNT_OBJ_468:
  iVar9 = iVar9 + 0x38;
code_r0x80128e54:
  piVar4 = (int *)(iVar9 + in_stack_00000040);
  if (unaff_s8 != 0) {
    piVar4 = (int *)((int)piVar4 + 1);
  }
  if ((unaff_s3 & 0x40) != 0) {
    piVar4 = (int *)((int)piVar4 + 2);
  }
  piVar8 = in_stack_0000003c;
  if ((int)in_stack_0000003c < (int)piVar4) {
    piVar8 = piVar4;
  }
  if ((((unaff_s3 & 0x30) == 0) && (in_stack_00000044 != (int *)0x0)) &&
     (piVar11 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x20);
      piVar11 = (int *)((int)piVar11 + 1);
    } while ((int)piVar11 < (int)in_stack_00000044);
  }
  if (unaff_s8 != 0) {
    _putchar();
  }
  if ((unaff_s3 & 0x40) != 0) {
    _putchar(0x30);
    _putchar((int)(char)*unaff_s7);
  }
  if (((unaff_s3 & 0x30) == 0x20) && (piVar11 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x30);
      piVar11 = (int *)((int)piVar11 + 1);
    } while ((int)piVar11 < (int)in_stack_00000044);
  }
  if ((int)piVar4 < (int)in_stack_0000003c) {
    do {
      _putchar(0x30);
      piVar4 = (int *)((int)piVar4 + 1);
    } while ((int)piVar4 < (int)in_stack_0000003c);
  }
  while (iVar9 = iVar9 + -1, -1 < iVar9) {
    uVar2 = *pcVar7;
    pcVar7 = (char *)((int)pcVar7 + 1);
    _putchar((int)(char)uVar2);
  }
  while (in_stack_00000040 = in_stack_00000040 + -1, -1 < in_stack_00000040) {
    _putchar(0x30);
  }
  if (((unaff_s3 & 0x10) != 0) && (piVar4 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x20);
      piVar4 = (int *)((int)piVar4 + 1);
    } while ((int)piVar4 < (int)in_stack_00000044);
  }
  piVar4 = in_stack_00000044;
  if ((int)in_stack_00000044 < (int)piVar8) {
    piVar4 = piVar8;
  }
  _uStack00000038 = (uchar *)((int)_uStack00000038 + (int)piVar4);
  PRNT_OBJ_65C();
  return;
}



/* 80128b68 */
/* existing catalogue symbol. loop / invokes PRNT_OBJ_7C */


void PRNT_OBJ_180(void)

{
  byte bVar1;
  byte *unaff_s7;
  int param_11;
  
  param_11 = 0;
  do {
    bVar1 = *unaff_s7;
    unaff_s7 = unaff_s7 + 1;
    param_11 = param_11 * 10 + -0x30 + (uint)bVar1;
    if (0x7f < *unaff_s7) break;
  } while (((&DAT_80193079)[*unaff_s7] & 4) != 0);
  PRNT_OBJ_7C();
  return;
}



/* 80128bc4 */
/* existing catalogue symbol. switch dispatch / loop / invokes PRNT_OBJ_168, PRNT_OBJ_244, PRNT_OBJ_334, PRNT_OBJ_3B4, PRNT_OBJ_3C8, PRNT_OBJ_3CC, PRNT_OBJ_46C, PRNT_OBJ_65C, PRNT_OBJ_664, PRNT_OBJ_7C, _putchar, _putchar_flash, memchr, trap */


void PRNT_OBJ_1DC(uint param_1)

{
  byte bVar1;
  uchar uVar2;
  void *pvVar3;
  int *piVar4;
  uint uVar5;
  int **ppiVar6;
  int **unaff_s1;
  char *pcVar7;
  uint unaff_s3;
  int *unaff_s4;
  int *piVar8;
  int iVar9;
  byte *pbVar10;
  byte *unaff_s7;
  int unaff_s8;
  int *piVar11;
  undefined auStackX_0 [16];
  undefined2 uStack00000038;
  int *in_stack_0000003c;
  int in_stack_00000040;
  int *in_stack_00000044;
  char *in_stack_00000048;
  undefined auStack_38 [56];
  
code_r0x80128a64:
  do {
    pbVar10 = unaff_s7;
    unaff_s7 = pbVar10 + 1;
    ppiVar6 = unaff_s1;
    switch(*unaff_s7) {
    case 0:
PRNT_OBJ_630:
      _putchar_flash();
      PRNT_OBJ_664();
      return;
    default:
      uVar5 = (uint)(char)*unaff_s7;
      _uStack00000038 = (uchar *)((int)_uStack00000038 + 1);
      do {
        _putchar(uVar5);
        unaff_s7 = unaff_s7 + 1;
        uVar5 = (uint)*unaff_s7;
        if (uVar5 == 0) goto PRNT_OBJ_630;
        unaff_s3 = 0;
      } while (uVar5 != 0x25);
      unaff_s4 = (int *)0xffffffff;
      unaff_s8 = 0;
      in_stack_0000003c = (int *)0x0;
      in_stack_00000040 = 0;
      in_stack_00000044 = (int *)0x0;
      param_1 = 0x25;
      break;
    case 0x20:
      if (unaff_s8 == 0) {
        PRNT_OBJ_7C();
        return;
      }
      break;
    case 0x23:
      unaff_s3 = unaff_s3 | 8;
      break;
    case 0x2a:
      ppiVar6 = unaff_s1 + 1;
      in_stack_00000044 = *unaff_s1;
      unaff_s1 = ppiVar6;
      if (-1 < (int)in_stack_00000044) break;
      in_stack_00000044 = (int *)-(int)in_stack_00000044;
    case 0x2d:
      unaff_s3 = unaff_s3 | 0x10;
      unaff_s1 = ppiVar6;
      break;
    case 0x2b:
      unaff_s8 = 0x2b;
      break;
    case 0x2e:
      pbVar10 = pbVar10 + 2;
      bVar1 = *pbVar10;
      if (bVar1 == 0x2a) {
        PRNT_OBJ_168();
        return;
      }
      unaff_s4 = (int *)0x0;
      while ((bVar1 < 0x80 && (param_1 = (uint)*pbVar10, ((&DAT_80193079)[param_1] & 4) != 0))) {
        pbVar10 = pbVar10 + 1;
        bVar1 = *pbVar10;
        unaff_s4 = (int *)((int)unaff_s4 * 10 + -0x30 + param_1);
      }
      unaff_s7 = pbVar10 + -1;
      if ((int)unaff_s4 < 0) {
        PRNT_OBJ_7C();
        return;
      }
      break;
    case 0x30:
      unaff_s3 = unaff_s3 | 0x20;
      break;
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x39:
      in_stack_00000044 = (int *)0x0;
      goto PRNT_OBJ_184;
    case 0x44:
      unaff_s3 = unaff_s3 | 1;
    case 100:
    case 0x69:
      if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
        PRNT_OBJ_244();
        return;
      }
      piVar4 = *unaff_s1;
      uVar5 = 10;
      if ((int)piVar4 < 0) {
        PRNT_OBJ_3CC();
        return;
      }
code_r0x80128db4:
      in_stack_0000003c = unaff_s4;
      if (-1 < (int)unaff_s4) {
        unaff_s3 = unaff_s3 & 0xffffffdf;
      }
      pcVar7 = (char *)&stack0x00000038;
      if ((piVar4 != (int *)0x0) || (iVar9 = (int)auStackX_0 - (int)pcVar7, unaff_s4 != (int *)0x0))
      goto PRNT_OBJ_3F4;
      goto PRNT_OBJ_468;
    case 0x4f:
      unaff_s3 = unaff_s3 | 1;
    case 0x6f:
      if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
        PRNT_OBJ_3CC(param_1,8);
        return;
      }
      PRNT_OBJ_3C8(param_1,8);
      return;
    case 0x55:
      unaff_s3 = unaff_s3 | 1;
    case 0x75:
      if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
        PRNT_OBJ_3CC(param_1,10);
        return;
      }
      PRNT_OBJ_3C8(param_1,10);
      return;
    case 0x58:
      in_stack_00000048 = s_0123456789ABCDEF_80122b44;
    case 0x78:
      if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
        PRNT_OBJ_3B4(param_1,0x10);
        return;
      }
      piVar4 = *unaff_s1;
      uVar5 = 0x10;
      unaff_s8 = 0;
      if (((unaff_s3 & 8) != 0) && (piVar4 != (int *)0x0)) {
        unaff_s3 = unaff_s3 | 0x40;
        unaff_s8 = 0;
      }
      goto code_r0x80128db4;
    case 99:
      PRNT_OBJ_46C();
      return;
    case 0x68:
      unaff_s3 = unaff_s3 | 4;
      break;
    case 0x6c:
      goto PRNT_OBJ_1EC;
    case 0x6e:
      if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
        *(undefined2 *)*unaff_s1 = uStack00000038;
        PRNT_OBJ_65C();
        return;
      }
      **unaff_s1 = (int)_uStack00000038;
      PRNT_OBJ_65C();
      return;
    case 0x70:
      PRNT_OBJ_3C8(param_1,0x10);
      return;
    case 0x73:
      pcVar7 = (char *)*unaff_s1;
      if ((int *)pcVar7 == (int *)0x0) {
        pcVar7 = s__null__80122b3c;
      }
      if ((int)unaff_s4 < 0) {
        iVar9 = loader_entry_801293b8(pcVar7);
        unaff_s8 = 0;
      }
      else {
        pvVar3 = memchr((uchar *)pcVar7,'\0',(int)unaff_s4);
        iVar9 = (int)pvVar3 - (int)pcVar7;
        if ((pvVar3 == (void *)0x0) || (unaff_s8 = 0, (int)unaff_s4 < iVar9)) {
          PRNT_OBJ_334();
          return;
        }
      }
      goto code_r0x80128e54;
    }
  } while( true );
PRNT_OBJ_1EC:
  unaff_s3 = unaff_s3 | 1;
  goto code_r0x80128a64;
  while (((&DAT_80193079)[*unaff_s7] & 4) != 0) {
PRNT_OBJ_184:
    bVar1 = *unaff_s7;
    unaff_s7 = unaff_s7 + 1;
    in_stack_00000044 = (int *)((int)in_stack_00000044 * 10 + -0x30 + (uint)bVar1);
    if (0x7f < *unaff_s7) break;
  }
  PRNT_OBJ_7C();
  return;
PRNT_OBJ_3F4:
  do {
    piVar8 = (int *)pcVar7;
    piVar11 = (int *)((uint)piVar4 / uVar5);
    if (uVar5 == 0) {
      trap(0x1c00);
    }
    uVar2 = in_stack_00000048[(uint)piVar4 % uVar5];
    pcVar7 = (char *)((int)piVar8 + -1);
    *pcVar7 = uVar2;
    piVar4 = piVar11;
  } while (piVar11 != (int *)0x0);
  in_stack_00000048 = s_0123456789abcdef_80122b28;
  if ((unaff_s3 & 8) != 0) {
    iVar9 = (int)auStackX_0 - (int)pcVar7;
    if ((uVar5 != 8) || (iVar9 = (int)auStackX_0 - (int)pcVar7, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar7 = (char *)((int)piVar8 + -2);
    *pcVar7 = '0';
  }
  iVar9 = (int)auStackX_0 - (int)pcVar7;
PRNT_OBJ_468:
  iVar9 = iVar9 + 0x38;
code_r0x80128e54:
  piVar4 = (int *)(iVar9 + in_stack_00000040);
  if (unaff_s8 != 0) {
    piVar4 = (int *)((int)piVar4 + 1);
  }
  if ((unaff_s3 & 0x40) != 0) {
    piVar4 = (int *)((int)piVar4 + 2);
  }
  piVar8 = in_stack_0000003c;
  if ((int)in_stack_0000003c < (int)piVar4) {
    piVar8 = piVar4;
  }
  if ((((unaff_s3 & 0x30) == 0) && (in_stack_00000044 != (int *)0x0)) &&
     (piVar11 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x20);
      piVar11 = (int *)((int)piVar11 + 1);
    } while ((int)piVar11 < (int)in_stack_00000044);
  }
  if (unaff_s8 != 0) {
    _putchar();
  }
  if ((unaff_s3 & 0x40) != 0) {
    _putchar(0x30);
    _putchar((int)(char)*unaff_s7);
  }
  if (((unaff_s3 & 0x30) == 0x20) && (piVar11 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x30);
      piVar11 = (int *)((int)piVar11 + 1);
    } while ((int)piVar11 < (int)in_stack_00000044);
  }
  if ((int)piVar4 < (int)in_stack_0000003c) {
    do {
      _putchar(0x30);
      piVar4 = (int *)((int)piVar4 + 1);
    } while ((int)piVar4 < (int)in_stack_0000003c);
  }
  while (iVar9 = iVar9 + -1, -1 < iVar9) {
    uVar2 = *pcVar7;
    pcVar7 = (char *)((int)pcVar7 + 1);
    _putchar((int)(char)uVar2);
  }
  while (in_stack_00000040 = in_stack_00000040 + -1, -1 < in_stack_00000040) {
    _putchar(0x30);
  }
  if (((unaff_s3 & 0x10) != 0) && (piVar4 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x20);
      piVar4 = (int *)((int)piVar4 + 1);
    } while ((int)piVar4 < (int)in_stack_00000044);
  }
  piVar4 = in_stack_00000044;
  if ((int)in_stack_00000044 < (int)piVar8) {
    piVar4 = piVar8;
  }
  _uStack00000038 = (uchar *)((int)_uStack00000038 + (int)piVar4);
  PRNT_OBJ_65C();
  return;
}



/* 80128bcc */
/* existing catalogue symbol. switch dispatch / loop / invokes PRNT_OBJ_168, PRNT_OBJ_244, PRNT_OBJ_334, PRNT_OBJ_3B4, PRNT_OBJ_3C8, PRNT_OBJ_3CC, PRNT_OBJ_46C, PRNT_OBJ_65C, PRNT_OBJ_664, PRNT_OBJ_7C, _putchar, _putchar_flash, memchr, trap */


void PRNT_OBJ_1E4(uint param_1)

{
  byte bVar1;
  uchar uVar2;
  void *pvVar3;
  int *piVar4;
  uint uVar5;
  int **ppiVar6;
  int **unaff_s1;
  char *pcVar7;
  uint unaff_s3;
  int *unaff_s4;
  int *piVar8;
  int iVar9;
  byte *pbVar10;
  byte *unaff_s7;
  int unaff_s8;
  int *piVar11;
  undefined auStackX_0 [16];
  undefined2 uStack00000038;
  int *in_stack_0000003c;
  int in_stack_00000040;
  int *in_stack_00000044;
  char *in_stack_00000048;
  undefined auStack_38 [56];
  
code_r0x80128bcc:
  unaff_s3 = unaff_s3 | 4;
  pbVar10 = unaff_s7;
code_r0x80128a64:
  unaff_s7 = pbVar10 + 1;
  ppiVar6 = unaff_s1;
  switch(*unaff_s7) {
  case 0:
PRNT_OBJ_630:
    _putchar_flash();
    PRNT_OBJ_664();
    return;
  default:
    uVar5 = (uint)(char)*unaff_s7;
    _uStack00000038 = (uchar *)((int)_uStack00000038 + 1);
    do {
      _putchar(uVar5);
      unaff_s7 = unaff_s7 + 1;
      uVar5 = (uint)*unaff_s7;
      if (uVar5 == 0) goto PRNT_OBJ_630;
      unaff_s3 = 0;
    } while (uVar5 != 0x25);
    unaff_s4 = (int *)0xffffffff;
    unaff_s8 = 0;
    in_stack_0000003c = (int *)0x0;
    in_stack_00000040 = 0;
    in_stack_00000044 = (int *)0x0;
    param_1 = 0x25;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x20:
    pbVar10 = unaff_s7;
    if (unaff_s8 == 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x80128a64;
  case 0x23:
    unaff_s3 = unaff_s3 | 8;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x2a:
    ppiVar6 = unaff_s1 + 1;
    in_stack_00000044 = *unaff_s1;
    unaff_s1 = ppiVar6;
    pbVar10 = unaff_s7;
    if (-1 < (int)in_stack_00000044) goto code_r0x80128a64;
    in_stack_00000044 = (int *)-(int)in_stack_00000044;
  case 0x2d:
    unaff_s3 = unaff_s3 | 0x10;
    unaff_s1 = ppiVar6;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x2b:
    unaff_s8 = 0x2b;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x2e:
    pbVar10 = pbVar10 + 2;
    bVar1 = *pbVar10;
    if (bVar1 == 0x2a) {
      PRNT_OBJ_168();
      return;
    }
    unaff_s4 = (int *)0x0;
    while ((bVar1 < 0x80 && (param_1 = (uint)*pbVar10, ((&DAT_80193079)[param_1] & 4) != 0))) {
      pbVar10 = pbVar10 + 1;
      bVar1 = *pbVar10;
      unaff_s4 = (int *)((int)unaff_s4 * 10 + -0x30 + param_1);
    }
    pbVar10 = pbVar10 + -1;
    if ((int)unaff_s4 < 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x80128a64;
  case 0x30:
    unaff_s3 = unaff_s3 | 0x20;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x31:
  case 0x32:
  case 0x33:
  case 0x34:
  case 0x35:
  case 0x36:
  case 0x37:
  case 0x38:
  case 0x39:
    in_stack_00000044 = (int *)0x0;
    goto PRNT_OBJ_184;
  case 0x44:
    unaff_s3 = unaff_s3 | 1;
  case 100:
  case 0x69:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_244();
      return;
    }
    piVar4 = *unaff_s1;
    uVar5 = 10;
    if ((int)piVar4 < 0) {
      PRNT_OBJ_3CC();
      return;
    }
    goto code_r0x80128db4;
  case 0x4c:
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x4f:
    unaff_s3 = unaff_s3 | 1;
  case 0x6f:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_3CC(param_1,8);
      return;
    }
    PRNT_OBJ_3C8(param_1,8);
    return;
  case 0x55:
    unaff_s3 = unaff_s3 | 1;
  case 0x75:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_3CC(param_1,10);
      return;
    }
    PRNT_OBJ_3C8(param_1,10);
    return;
  case 0x58:
    in_stack_00000048 = s_0123456789ABCDEF_80122b44;
  case 0x78:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_3B4(param_1,0x10);
      return;
    }
    piVar4 = *unaff_s1;
    uVar5 = 0x10;
    unaff_s8 = 0;
    if (((unaff_s3 & 8) != 0) && (piVar4 != (int *)0x0)) {
      unaff_s3 = unaff_s3 | 0x40;
      unaff_s8 = 0;
    }
code_r0x80128db4:
    in_stack_0000003c = unaff_s4;
    if (-1 < (int)unaff_s4) {
      unaff_s3 = unaff_s3 & 0xffffffdf;
    }
    pcVar7 = (char *)&stack0x00000038;
    if ((piVar4 != (int *)0x0) || (iVar9 = (int)auStackX_0 - (int)pcVar7, unaff_s4 != (int *)0x0))
    goto PRNT_OBJ_3F4;
    goto PRNT_OBJ_468;
  case 99:
    PRNT_OBJ_46C();
    return;
  case 0x68:
    goto code_r0x80128bcc;
  case 0x6c:
    break;
  case 0x6e:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      *(undefined2 *)*unaff_s1 = uStack00000038;
      PRNT_OBJ_65C();
      return;
    }
    **unaff_s1 = (int)_uStack00000038;
    PRNT_OBJ_65C();
    return;
  case 0x70:
    PRNT_OBJ_3C8(param_1,0x10);
    return;
  case 0x73:
    pcVar7 = (char *)*unaff_s1;
    if ((int *)pcVar7 == (int *)0x0) {
      pcVar7 = s__null__80122b3c;
    }
    if ((int)unaff_s4 < 0) {
      iVar9 = loader_entry_801293b8(pcVar7);
      unaff_s8 = 0;
    }
    else {
      pvVar3 = memchr((uchar *)pcVar7,'\0',(int)unaff_s4);
      iVar9 = (int)pvVar3 - (int)pcVar7;
      if ((pvVar3 == (void *)0x0) || (unaff_s8 = 0, (int)unaff_s4 < iVar9)) {
        PRNT_OBJ_334();
        return;
      }
    }
    goto code_r0x80128e54;
  }
  unaff_s3 = unaff_s3 | 1;
  pbVar10 = unaff_s7;
  goto code_r0x80128a64;
  while (((&DAT_80193079)[*unaff_s7] & 4) != 0) {
PRNT_OBJ_184:
    bVar1 = *unaff_s7;
    unaff_s7 = unaff_s7 + 1;
    in_stack_00000044 = (int *)((int)in_stack_00000044 * 10 + -0x30 + (uint)bVar1);
    if (0x7f < *unaff_s7) break;
  }
  PRNT_OBJ_7C();
  return;
PRNT_OBJ_3F4:
  do {
    piVar8 = (int *)pcVar7;
    piVar11 = (int *)((uint)piVar4 / uVar5);
    if (uVar5 == 0) {
      trap(0x1c00);
    }
    uVar2 = in_stack_00000048[(uint)piVar4 % uVar5];
    pcVar7 = (char *)((int)piVar8 + -1);
    *pcVar7 = uVar2;
    piVar4 = piVar11;
  } while (piVar11 != (int *)0x0);
  in_stack_00000048 = s_0123456789abcdef_80122b28;
  if ((unaff_s3 & 8) != 0) {
    iVar9 = (int)auStackX_0 - (int)pcVar7;
    if ((uVar5 != 8) || (iVar9 = (int)auStackX_0 - (int)pcVar7, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar7 = (char *)((int)piVar8 + -2);
    *pcVar7 = '0';
  }
  iVar9 = (int)auStackX_0 - (int)pcVar7;
PRNT_OBJ_468:
  iVar9 = iVar9 + 0x38;
code_r0x80128e54:
  piVar4 = (int *)(iVar9 + in_stack_00000040);
  if (unaff_s8 != 0) {
    piVar4 = (int *)((int)piVar4 + 1);
  }
  if ((unaff_s3 & 0x40) != 0) {
    piVar4 = (int *)((int)piVar4 + 2);
  }
  piVar8 = in_stack_0000003c;
  if ((int)in_stack_0000003c < (int)piVar4) {
    piVar8 = piVar4;
  }
  if ((((unaff_s3 & 0x30) == 0) && (in_stack_00000044 != (int *)0x0)) &&
     (piVar11 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x20);
      piVar11 = (int *)((int)piVar11 + 1);
    } while ((int)piVar11 < (int)in_stack_00000044);
  }
  if (unaff_s8 != 0) {
    _putchar();
  }
  if ((unaff_s3 & 0x40) != 0) {
    _putchar(0x30);
    _putchar((int)(char)*unaff_s7);
  }
  if (((unaff_s3 & 0x30) == 0x20) && (piVar11 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x30);
      piVar11 = (int *)((int)piVar11 + 1);
    } while ((int)piVar11 < (int)in_stack_00000044);
  }
  if ((int)piVar4 < (int)in_stack_0000003c) {
    do {
      _putchar(0x30);
      piVar4 = (int *)((int)piVar4 + 1);
    } while ((int)piVar4 < (int)in_stack_0000003c);
  }
  while (iVar9 = iVar9 + -1, -1 < iVar9) {
    uVar2 = *pcVar7;
    pcVar7 = (char *)((int)pcVar7 + 1);
    _putchar((int)(char)uVar2);
  }
  while (in_stack_00000040 = in_stack_00000040 + -1, -1 < in_stack_00000040) {
    _putchar(0x30);
  }
  if (((unaff_s3 & 0x10) != 0) && (piVar4 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x20);
      piVar4 = (int *)((int)piVar4 + 1);
    } while ((int)piVar4 < (int)in_stack_00000044);
  }
  piVar4 = in_stack_00000044;
  if ((int)in_stack_00000044 < (int)piVar8) {
    piVar4 = piVar8;
  }
  _uStack00000038 = (uchar *)((int)_uStack00000038 + (int)piVar4);
  PRNT_OBJ_65C();
  return;
}



/* 80128bd4 */
/* existing catalogue symbol. switch dispatch / loop / invokes PRNT_OBJ_168, PRNT_OBJ_244, PRNT_OBJ_334, PRNT_OBJ_3B4, PRNT_OBJ_3C8, PRNT_OBJ_3CC, PRNT_OBJ_46C, PRNT_OBJ_65C, PRNT_OBJ_664, PRNT_OBJ_7C, _putchar, _putchar_flash, memchr, trap */


void PRNT_OBJ_1EC(uint param_1)

{
  byte bVar1;
  uchar uVar2;
  void *pvVar3;
  int *piVar4;
  uint uVar5;
  int **ppiVar6;
  int **unaff_s1;
  char *pcVar7;
  uint unaff_s3;
  int *unaff_s4;
  int *piVar8;
  int iVar9;
  byte *pbVar10;
  byte *unaff_s7;
  int unaff_s8;
  int *piVar11;
  undefined auStackX_0 [16];
  undefined2 uStack00000038;
  int *in_stack_0000003c;
  int in_stack_00000040;
  int *in_stack_00000044;
  char *in_stack_00000048;
  undefined auStack_38 [56];
  
code_r0x80128bd4:
  unaff_s3 = unaff_s3 | 1;
  pbVar10 = unaff_s7;
code_r0x80128a64:
  unaff_s7 = pbVar10 + 1;
  ppiVar6 = unaff_s1;
  switch(*unaff_s7) {
  case 0:
PRNT_OBJ_630:
    _putchar_flash();
    PRNT_OBJ_664();
    return;
  default:
    uVar5 = (uint)(char)*unaff_s7;
    _uStack00000038 = (uchar *)((int)_uStack00000038 + 1);
    do {
      _putchar(uVar5);
      unaff_s7 = unaff_s7 + 1;
      uVar5 = (uint)*unaff_s7;
      if (uVar5 == 0) goto PRNT_OBJ_630;
      unaff_s3 = 0;
    } while (uVar5 != 0x25);
    unaff_s4 = (int *)0xffffffff;
    unaff_s8 = 0;
    in_stack_0000003c = (int *)0x0;
    in_stack_00000040 = 0;
    in_stack_00000044 = (int *)0x0;
    param_1 = 0x25;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x20:
    pbVar10 = unaff_s7;
    if (unaff_s8 == 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x80128a64;
  case 0x23:
    unaff_s3 = unaff_s3 | 8;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x2a:
    ppiVar6 = unaff_s1 + 1;
    in_stack_00000044 = *unaff_s1;
    unaff_s1 = ppiVar6;
    pbVar10 = unaff_s7;
    if (-1 < (int)in_stack_00000044) goto code_r0x80128a64;
    in_stack_00000044 = (int *)-(int)in_stack_00000044;
  case 0x2d:
    unaff_s3 = unaff_s3 | 0x10;
    unaff_s1 = ppiVar6;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x2b:
    unaff_s8 = 0x2b;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x2e:
    pbVar10 = pbVar10 + 2;
    bVar1 = *pbVar10;
    if (bVar1 == 0x2a) {
      PRNT_OBJ_168();
      return;
    }
    unaff_s4 = (int *)0x0;
    while ((bVar1 < 0x80 && (param_1 = (uint)*pbVar10, ((&DAT_80193079)[param_1] & 4) != 0))) {
      pbVar10 = pbVar10 + 1;
      bVar1 = *pbVar10;
      unaff_s4 = (int *)((int)unaff_s4 * 10 + -0x30 + param_1);
    }
    pbVar10 = pbVar10 + -1;
    if ((int)unaff_s4 < 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x80128a64;
  case 0x30:
    unaff_s3 = unaff_s3 | 0x20;
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x31:
  case 0x32:
  case 0x33:
  case 0x34:
  case 0x35:
  case 0x36:
  case 0x37:
  case 0x38:
  case 0x39:
    in_stack_00000044 = (int *)0x0;
    goto PRNT_OBJ_184;
  case 0x44:
    unaff_s3 = unaff_s3 | 1;
  case 100:
  case 0x69:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_244();
      return;
    }
    piVar4 = *unaff_s1;
    uVar5 = 10;
    if ((int)piVar4 < 0) {
      PRNT_OBJ_3CC();
      return;
    }
    goto code_r0x80128db4;
  case 0x4c:
    pbVar10 = unaff_s7;
    goto code_r0x80128a64;
  case 0x4f:
    unaff_s3 = unaff_s3 | 1;
  case 0x6f:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_3CC(param_1,8);
      return;
    }
    PRNT_OBJ_3C8(param_1,8);
    return;
  case 0x55:
    unaff_s3 = unaff_s3 | 1;
  case 0x75:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_3CC(param_1,10);
      return;
    }
    PRNT_OBJ_3C8(param_1,10);
    return;
  case 0x58:
    in_stack_00000048 = s_0123456789ABCDEF_80122b44;
  case 0x78:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      PRNT_OBJ_3B4(param_1,0x10);
      return;
    }
    piVar4 = *unaff_s1;
    uVar5 = 0x10;
    unaff_s8 = 0;
    if (((unaff_s3 & 8) != 0) && (piVar4 != (int *)0x0)) {
      unaff_s3 = unaff_s3 | 0x40;
      unaff_s8 = 0;
    }
code_r0x80128db4:
    in_stack_0000003c = unaff_s4;
    if (-1 < (int)unaff_s4) {
      unaff_s3 = unaff_s3 & 0xffffffdf;
    }
    pcVar7 = (char *)&stack0x00000038;
    if ((piVar4 != (int *)0x0) || (iVar9 = (int)auStackX_0 - (int)pcVar7, unaff_s4 != (int *)0x0))
    goto PRNT_OBJ_3F4;
    goto PRNT_OBJ_468;
  case 99:
    PRNT_OBJ_46C();
    return;
  case 0x68:
    break;
  case 0x6c:
    goto code_r0x80128bd4;
  case 0x6e:
    if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
      *(undefined2 *)*unaff_s1 = uStack00000038;
      PRNT_OBJ_65C();
      return;
    }
    **unaff_s1 = (int)_uStack00000038;
    PRNT_OBJ_65C();
    return;
  case 0x70:
    PRNT_OBJ_3C8(param_1,0x10);
    return;
  case 0x73:
    pcVar7 = (char *)*unaff_s1;
    if ((int *)pcVar7 == (int *)0x0) {
      pcVar7 = s__null__80122b3c;
    }
    if ((int)unaff_s4 < 0) {
      iVar9 = loader_entry_801293b8(pcVar7);
      unaff_s8 = 0;
    }
    else {
      pvVar3 = memchr((uchar *)pcVar7,'\0',(int)unaff_s4);
      iVar9 = (int)pvVar3 - (int)pcVar7;
      if ((pvVar3 == (void *)0x0) || (unaff_s8 = 0, (int)unaff_s4 < iVar9)) {
        PRNT_OBJ_334();
        return;
      }
    }
    goto code_r0x80128e54;
  }
  unaff_s3 = unaff_s3 | 4;
  pbVar10 = unaff_s7;
  goto code_r0x80128a64;
  while (((&DAT_80193079)[*unaff_s7] & 4) != 0) {
PRNT_OBJ_184:
    bVar1 = *unaff_s7;
    unaff_s7 = unaff_s7 + 1;
    in_stack_00000044 = (int *)((int)in_stack_00000044 * 10 + -0x30 + (uint)bVar1);
    if (0x7f < *unaff_s7) break;
  }
  PRNT_OBJ_7C();
  return;
PRNT_OBJ_3F4:
  do {
    piVar8 = (int *)pcVar7;
    piVar11 = (int *)((uint)piVar4 / uVar5);
    if (uVar5 == 0) {
      trap(0x1c00);
    }
    uVar2 = in_stack_00000048[(uint)piVar4 % uVar5];
    pcVar7 = (char *)((int)piVar8 + -1);
    *pcVar7 = uVar2;
    piVar4 = piVar11;
  } while (piVar11 != (int *)0x0);
  in_stack_00000048 = s_0123456789abcdef_80122b28;
  if ((unaff_s3 & 8) != 0) {
    iVar9 = (int)auStackX_0 - (int)pcVar7;
    if ((uVar5 != 8) || (iVar9 = (int)auStackX_0 - (int)pcVar7, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar7 = (char *)((int)piVar8 + -2);
    *pcVar7 = '0';
  }
  iVar9 = (int)auStackX_0 - (int)pcVar7;
PRNT_OBJ_468:
  iVar9 = iVar9 + 0x38;
code_r0x80128e54:
  piVar4 = (int *)(iVar9 + in_stack_00000040);
  if (unaff_s8 != 0) {
    piVar4 = (int *)((int)piVar4 + 1);
  }
  if ((unaff_s3 & 0x40) != 0) {
    piVar4 = (int *)((int)piVar4 + 2);
  }
  piVar8 = in_stack_0000003c;
  if ((int)in_stack_0000003c < (int)piVar4) {
    piVar8 = piVar4;
  }
  if ((((unaff_s3 & 0x30) == 0) && (in_stack_00000044 != (int *)0x0)) &&
     (piVar11 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x20);
      piVar11 = (int *)((int)piVar11 + 1);
    } while ((int)piVar11 < (int)in_stack_00000044);
  }
  if (unaff_s8 != 0) {
    _putchar();
  }
  if ((unaff_s3 & 0x40) != 0) {
    _putchar(0x30);
    _putchar((int)(char)*unaff_s7);
  }
  if (((unaff_s3 & 0x30) == 0x20) && (piVar11 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x30);
      piVar11 = (int *)((int)piVar11 + 1);
    } while ((int)piVar11 < (int)in_stack_00000044);
  }
  if ((int)piVar4 < (int)in_stack_0000003c) {
    do {
      _putchar(0x30);
      piVar4 = (int *)((int)piVar4 + 1);
    } while ((int)piVar4 < (int)in_stack_0000003c);
  }
  while (iVar9 = iVar9 + -1, -1 < iVar9) {
    uVar2 = *pcVar7;
    pcVar7 = (char *)((int)pcVar7 + 1);
    _putchar((int)(char)uVar2);
  }
  while (in_stack_00000040 = in_stack_00000040 + -1, -1 < in_stack_00000040) {
    _putchar(0x30);
  }
  if (((unaff_s3 & 0x10) != 0) && (piVar4 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x20);
      piVar4 = (int *)((int)piVar4 + 1);
    } while ((int)piVar4 < (int)in_stack_00000044);
  }
  piVar4 = in_stack_00000044;
  if ((int)in_stack_00000044 < (int)piVar8) {
    piVar4 = piVar8;
  }
  _uStack00000038 = (uchar *)((int)_uStack00000038 + (int)piVar4);
  PRNT_OBJ_65C();
  return;
}



/* 80128bdc */
/* existing catalogue symbol. invokes PRNT_OBJ_46C */


void PRNT_OBJ_1F4(void)

{
  undefined *unaff_s1;
  undefined uStack00000010;
  
  uStack00000010 = *unaff_s1;
  PRNT_OBJ_46C();
  return;
}



/* 80128bf8 */
/* existing catalogue symbol. loop / invokes PRNT_OBJ_3CC, PRNT_OBJ_65C, _putchar */


/* WARNING: Removing unreachable block (ram,0x80128de8) */
/* WARNING: Removing unreachable block (ram,0x80128e30) */
/* WARNING: Removing unreachable block (ram,0x80128e44) */
/* WARNING: Removing unreachable block (ram,0x80128c08) */
/* WARNING: Removing unreachable block (ram,0x80128c10) */

void PRNT_OBJ_210(void)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint *unaff_s1;
  undefined4 *puVar5;
  uint unaff_s3;
  int unaff_s4;
  int iVar6;
  int iVar7;
  char *unaff_s7;
  int unaff_s8;
  uint uVar8;
  undefined auStackX_1 [15];
  int in_stack_00000038;
  int in_stack_00000040;
  int in_stack_00000044;
  int in_stack_00000048;
  undefined auStack_38 [56];
  
  uVar3 = *unaff_s1;
  if ((int)uVar3 < 0) {
    PRNT_OBJ_3CC();
    return;
  }
  if (-1 < unaff_s4) {
    unaff_s3 = unaff_s3 & 0xffffffdf;
  }
  puVar5 = &stack0x00000038;
  if ((uVar3 != 0) || (iVar4 = (int)&stack0x00000000 - (int)puVar5, unaff_s4 != 0)) {
    do {
      uVar8 = uVar3 / 10;
      puVar5 = (undefined4 *)((int)puVar5 + -1);
      *(char *)puVar5 = *(char *)(in_stack_00000048 + uVar3 % 10);
      uVar3 = uVar8;
    } while (uVar8 != 0);
    if ((unaff_s3 & 8) == 0) {
      iVar4 = (int)&stack0x00000000 - (int)puVar5;
    }
    else {
      iVar4 = (int)&stack0x00000000 - (int)puVar5;
    }
  }
  iVar6 = iVar4 + 0x38 + in_stack_00000040;
  if (unaff_s8 != 0) {
    iVar6 = iVar6 + 1;
  }
  if ((unaff_s3 & 0x40) != 0) {
    iVar6 = iVar6 + 2;
  }
  iVar7 = unaff_s4;
  if (unaff_s4 < iVar6) {
    iVar7 = iVar6;
  }
  if (((unaff_s3 & 0x30) == 0) && (iVar2 = iVar7, in_stack_00000044 != 0)) {
    for (; iVar2 < in_stack_00000044; iVar2 = iVar2 + 1) {
      _putchar(0x20);
    }
  }
  if (unaff_s8 != 0) {
    _putchar();
  }
  if ((unaff_s3 & 0x40) != 0) {
    _putchar(0x30);
    _putchar((int)*unaff_s7);
  }
  iVar2 = iVar7;
  if ((unaff_s3 & 0x30) == 0x20) {
    for (; iVar2 < in_stack_00000044; iVar2 = iVar2 + 1) {
      _putchar(0x30);
    }
  }
  for (; iVar6 < unaff_s4; iVar6 = iVar6 + 1) {
    _putchar(0x30);
  }
  for (iVar4 = iVar4 + 0x37; -1 < iVar4; iVar4 = iVar4 + -1) {
    cVar1 = *(char *)puVar5;
    puVar5 = (undefined4 *)((int)puVar5 + 1);
    _putchar((int)cVar1);
  }
  while (in_stack_00000040 = in_stack_00000040 + -1, -1 < in_stack_00000040) {
    _putchar(0x30);
  }
  iVar4 = iVar7;
  if ((unaff_s3 & 0x10) != 0) {
    for (; iVar4 < in_stack_00000044; iVar4 = iVar4 + 1) {
      _putchar(0x20);
    }
  }
  if (in_stack_00000044 < iVar7) {
    in_stack_00000044 = iVar7;
  }
  in_stack_00000038 = in_stack_00000038 + in_stack_00000044;
  PRNT_OBJ_65C();
  return;
}



/* 80128bfc */
/* existing catalogue symbol. loop / invokes PRNT_OBJ_244, PRNT_OBJ_3CC, PRNT_OBJ_65C, _putchar */


/* WARNING: Removing unreachable block (ram,0x80128de8) */
/* WARNING: Removing unreachable block (ram,0x80128e30) */
/* WARNING: Removing unreachable block (ram,0x80128e44) */

void PRNT_OBJ_214(void)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint *unaff_s1;
  undefined4 *puVar5;
  uint unaff_s3;
  int unaff_s4;
  int iVar6;
  int iVar7;
  char *unaff_s7;
  int unaff_s8;
  uint uVar8;
  undefined auStackX_1 [15];
  int in_stack_00000038;
  int in_stack_00000040;
  int in_stack_00000044;
  int in_stack_00000048;
  undefined auStack_38 [56];
  
  if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
    PRNT_OBJ_244();
    return;
  }
  uVar3 = *unaff_s1;
  if ((int)uVar3 < 0) {
    PRNT_OBJ_3CC();
    return;
  }
  if (-1 < unaff_s4) {
    unaff_s3 = unaff_s3 & 0xffffffdf;
  }
  puVar5 = &stack0x00000038;
  if ((uVar3 != 0) || (iVar4 = (int)&stack0x00000000 - (int)puVar5, unaff_s4 != 0)) {
    do {
      uVar8 = uVar3 / 10;
      puVar5 = (undefined4 *)((int)puVar5 + -1);
      *(char *)puVar5 = *(char *)(in_stack_00000048 + uVar3 % 10);
      uVar3 = uVar8;
    } while (uVar8 != 0);
    if ((unaff_s3 & 8) == 0) {
      iVar4 = (int)&stack0x00000000 - (int)puVar5;
    }
    else {
      iVar4 = (int)&stack0x00000000 - (int)puVar5;
    }
  }
  iVar6 = iVar4 + 0x38 + in_stack_00000040;
  if (unaff_s8 != 0) {
    iVar6 = iVar6 + 1;
  }
  if ((unaff_s3 & 0x40) != 0) {
    iVar6 = iVar6 + 2;
  }
  iVar7 = unaff_s4;
  if (unaff_s4 < iVar6) {
    iVar7 = iVar6;
  }
  if (((unaff_s3 & 0x30) == 0) && (iVar2 = iVar7, in_stack_00000044 != 0)) {
    for (; iVar2 < in_stack_00000044; iVar2 = iVar2 + 1) {
      _putchar(0x20);
    }
  }
  if (unaff_s8 != 0) {
    _putchar();
  }
  if ((unaff_s3 & 0x40) != 0) {
    _putchar(0x30);
    _putchar((int)*unaff_s7);
  }
  iVar2 = iVar7;
  if ((unaff_s3 & 0x30) == 0x20) {
    for (; iVar2 < in_stack_00000044; iVar2 = iVar2 + 1) {
      _putchar(0x30);
    }
  }
  for (; iVar6 < unaff_s4; iVar6 = iVar6 + 1) {
    _putchar(0x30);
  }
  for (iVar4 = iVar4 + 0x37; -1 < iVar4; iVar4 = iVar4 + -1) {
    cVar1 = *(char *)puVar5;
    puVar5 = (undefined4 *)((int)puVar5 + 1);
    _putchar((int)cVar1);
  }
  while (in_stack_00000040 = in_stack_00000040 + -1, -1 < in_stack_00000040) {
    _putchar(0x30);
  }
  iVar4 = iVar7;
  if ((unaff_s3 & 0x10) != 0) {
    for (; iVar4 < in_stack_00000044; iVar4 = iVar4 + 1) {
      _putchar(0x20);
    }
  }
  if (in_stack_00000044 < iVar7) {
    in_stack_00000044 = iVar7;
  }
  in_stack_00000038 = in_stack_00000038 + in_stack_00000044;
  PRNT_OBJ_65C();
  return;
}



/* 80128c2c */
/* existing catalogue symbol. loop / invokes PRNT_OBJ_3CC, PRNT_OBJ_65C, _putchar */


/* WARNING: Removing unreachable block (ram,0x80128de8) */
/* WARNING: Removing unreachable block (ram,0x80128e30) */
/* WARNING: Removing unreachable block (ram,0x80128e44) */

void PRNT_OBJ_244(void)

{
  char cVar1;
  int iVar2;
  uint in_v1;
  int iVar3;
  undefined4 *puVar4;
  uint unaff_s3;
  int unaff_s4;
  int iVar5;
  int iVar6;
  char *unaff_s7;
  int unaff_s8;
  uint uVar7;
  undefined auStackX_1 [15];
  int in_stack_00000038;
  int in_stack_00000040;
  int in_stack_00000044;
  int in_stack_00000048;
  undefined auStack_38 [56];
  
  if ((int)in_v1 < 0) {
    PRNT_OBJ_3CC();
    return;
  }
  if (-1 < unaff_s4) {
    unaff_s3 = unaff_s3 & 0xffffffdf;
  }
  puVar4 = &stack0x00000038;
  if ((in_v1 != 0) || (iVar3 = (int)&stack0x00000000 - (int)puVar4, unaff_s4 != 0)) {
    do {
      uVar7 = in_v1 / 10;
      puVar4 = (undefined4 *)((int)puVar4 + -1);
      *(char *)puVar4 = *(char *)(in_stack_00000048 + in_v1 % 10);
      in_v1 = uVar7;
    } while (uVar7 != 0);
    if ((unaff_s3 & 8) == 0) {
      iVar3 = (int)&stack0x00000000 - (int)puVar4;
    }
    else {
      iVar3 = (int)&stack0x00000000 - (int)puVar4;
    }
  }
  iVar5 = iVar3 + 0x38 + in_stack_00000040;
  if (unaff_s8 != 0) {
    iVar5 = iVar5 + 1;
  }
  if ((unaff_s3 & 0x40) != 0) {
    iVar5 = iVar5 + 2;
  }
  iVar6 = unaff_s4;
  if (unaff_s4 < iVar5) {
    iVar6 = iVar5;
  }
  if (((unaff_s3 & 0x30) == 0) && (iVar2 = iVar6, in_stack_00000044 != 0)) {
    for (; iVar2 < in_stack_00000044; iVar2 = iVar2 + 1) {
      _putchar(0x20);
    }
  }
  if (unaff_s8 != 0) {
    _putchar();
  }
  if ((unaff_s3 & 0x40) != 0) {
    _putchar(0x30);
    _putchar((int)*unaff_s7);
  }
  iVar2 = iVar6;
  if ((unaff_s3 & 0x30) == 0x20) {
    for (; iVar2 < in_stack_00000044; iVar2 = iVar2 + 1) {
      _putchar(0x30);
    }
  }
  for (; iVar5 < unaff_s4; iVar5 = iVar5 + 1) {
    _putchar(0x30);
  }
  for (iVar3 = iVar3 + 0x37; -1 < iVar3; iVar3 = iVar3 + -1) {
    cVar1 = *(char *)puVar4;
    puVar4 = (undefined4 *)((int)puVar4 + 1);
    _putchar((int)cVar1);
  }
  while (in_stack_00000040 = in_stack_00000040 + -1, -1 < in_stack_00000040) {
    _putchar(0x30);
  }
  iVar3 = iVar6;
  if ((unaff_s3 & 0x10) != 0) {
    for (; iVar3 < in_stack_00000044; iVar3 = iVar3 + 1) {
      _putchar(0x20);
    }
  }
  if (in_stack_00000044 < iVar6) {
    in_stack_00000044 = iVar6;
  }
  in_stack_00000038 = in_stack_00000038 + in_stack_00000044;
  PRNT_OBJ_65C();
  return;
}



/* 80128c40 */
/* existing catalogue symbol. invokes PRNT_OBJ_65C */


void PRNT_OBJ_258(void)

{
  undefined4 *unaff_s1;
  uint unaff_s3;
  undefined2 param_11;
  
  if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
    *(undefined2 *)*unaff_s1 = param_11;
    PRNT_OBJ_65C();
    return;
  }
  *(undefined4 *)*unaff_s1 = _param_11;
  PRNT_OBJ_65C();
  return;
}



/* 80128c7c */
/* existing catalogue symbol. invokes PRNT_OBJ_3C8 / body: PRNT_OBJ_3C8(param_1,8); return; */


/* WARNING: Removing unreachable block (ram,0x80128c8c) */
/* WARNING: Removing unreachable block (ram,0x80128c94) */

void PRNT_OBJ_294(undefined4 param_1)

{
  PRNT_OBJ_3C8(param_1,8);
  return;
}



/* 80128c80 */
/* existing catalogue symbol. invokes PRNT_OBJ_3C8, PRNT_OBJ_3CC */


void PRNT_OBJ_298(undefined4 param_1)

{
  uint unaff_s3;
  
  if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
    PRNT_OBJ_3CC(param_1,8);
    return;
  }
  PRNT_OBJ_3C8(param_1,8);
  return;
}



/* 80128cb4 */
/* existing catalogue symbol. invokes PRNT_OBJ_3C8 / body: PRNT_OBJ_3C8(param_1,0x10); return; */


void PRNT_OBJ_2CC(undefined4 param_1)

{
  PRNT_OBJ_3C8(param_1,0x10);
  return;
}



/* 80128cc4 */
/* existing catalogue symbol. loop / invokes PRNT_OBJ_334, PRNT_OBJ_65C, _putchar, memchr */


/* WARNING: Removing unreachable block (ram,0x80128e60) */
/* WARNING: Removing unreachable block (ram,0x80128ed0) */

void PRNT_OBJ_2DC(void)

{
  uchar uVar1;
  int iVar2;
  void *pvVar3;
  int iVar4;
  uchar **unaff_s1;
  char *pcVar5;
  uint unaff_s3;
  int unaff_s4;
  int iVar6;
  int iVar7;
  char *unaff_s7;
  int in_stack_0000003c;
  int in_stack_00000040;
  int in_stack_00000044;
  
  pcVar5 = (char *)*unaff_s1;
  if ((uchar *)pcVar5 == (uchar *)0x0) {
    pcVar5 = s__null__80122b3c;
  }
  if (unaff_s4 < 0) {
    iVar7 = loader_entry_801293b8(pcVar5);
  }
  else {
    pvVar3 = memchr((uchar *)pcVar5,'\0',unaff_s4);
    iVar7 = (int)pvVar3 - (int)pcVar5;
    if ((pvVar3 == (void *)0x0) || (unaff_s4 < iVar7)) {
      PRNT_OBJ_334();
      return;
    }
  }
  iVar6 = iVar7 + in_stack_00000040;
  if ((unaff_s3 & 0x40) != 0) {
    iVar6 = iVar6 + 2;
  }
  iVar4 = in_stack_0000003c;
  if (in_stack_0000003c < iVar6) {
    iVar4 = iVar6;
  }
  if (((unaff_s3 & 0x30) == 0) && (iVar2 = iVar4, in_stack_00000044 != 0)) {
    for (; iVar2 < in_stack_00000044; iVar2 = iVar2 + 1) {
      _putchar(0x20);
    }
  }
  if ((unaff_s3 & 0x40) != 0) {
    _putchar(0x30);
    _putchar((int)*unaff_s7);
  }
  iVar2 = iVar4;
  if ((unaff_s3 & 0x30) == 0x20) {
    for (; iVar2 < in_stack_00000044; iVar2 = iVar2 + 1) {
      _putchar(0x30);
    }
  }
  for (; iVar6 < in_stack_0000003c; iVar6 = iVar6 + 1) {
    _putchar(0x30);
  }
  while (iVar7 = iVar7 + -1, -1 < iVar7) {
    uVar1 = *pcVar5;
    pcVar5 = (char *)((uchar *)pcVar5 + 1);
    _putchar((int)(char)uVar1);
  }
  while (in_stack_00000040 = in_stack_00000040 + -1, -1 < in_stack_00000040) {
    _putchar(0x30);
  }
  if ((unaff_s3 & 0x10) != 0) {
    for (; iVar4 < in_stack_00000044; iVar4 = iVar4 + 1) {
      _putchar(0x20);
    }
  }
  PRNT_OBJ_65C();
  return;
}



/* 80128d1c */
/* existing catalogue symbol. loop / invokes PRNT_OBJ_65C, _putchar */


/* WARNING: Removing unreachable block (ram,0x80128e60) */
/* WARNING: Removing unreachable block (ram,0x80128ed0) */

void PRNT_OBJ_334(void)

{
  char cVar1;
  int iVar2;
  int iVar3;
  char *unaff_s2;
  uint unaff_s3;
  int iVar4;
  int unaff_s6;
  char *unaff_s7;
  int in_stack_0000003c;
  int in_stack_00000040;
  int in_stack_00000044;
  
  iVar4 = unaff_s6 + in_stack_00000040;
  if ((unaff_s3 & 0x40) != 0) {
    iVar4 = iVar4 + 2;
  }
  iVar3 = in_stack_0000003c;
  if (in_stack_0000003c < iVar4) {
    iVar3 = iVar4;
  }
  if (((unaff_s3 & 0x30) == 0) && (iVar2 = iVar3, in_stack_00000044 != 0)) {
    for (; iVar2 < in_stack_00000044; iVar2 = iVar2 + 1) {
      _putchar(0x20);
    }
  }
  if ((unaff_s3 & 0x40) != 0) {
    _putchar(0x30);
    _putchar((int)*unaff_s7);
  }
  iVar2 = iVar3;
  if ((unaff_s3 & 0x30) == 0x20) {
    for (; iVar2 < in_stack_00000044; iVar2 = iVar2 + 1) {
      _putchar(0x30);
    }
  }
  for (; iVar4 < in_stack_0000003c; iVar4 = iVar4 + 1) {
    _putchar(0x30);
  }
  for (iVar4 = unaff_s6 + -1; -1 < iVar4; iVar4 = iVar4 + -1) {
    cVar1 = *unaff_s2;
    unaff_s2 = unaff_s2 + 1;
    _putchar((int)cVar1);
  }
  while (in_stack_00000040 = in_stack_00000040 + -1, -1 < in_stack_00000040) {
    _putchar(0x30);
  }
  if ((unaff_s3 & 0x10) != 0) {
    for (; iVar3 < in_stack_00000044; iVar3 = iVar3 + 1) {
      _putchar(0x20);
    }
  }
  PRNT_OBJ_65C();
  return;
}



/* 80128d24 */
/* existing catalogue symbol. invokes PRNT_OBJ_3C8 / body: PRNT_OBJ_3C8(param_1,10); return; */


/* WARNING: Removing unreachable block (ram,0x80128d34) */
/* WARNING: Removing unreachable block (ram,0x80128d3c) */

void PRNT_OBJ_33C(undefined4 param_1)

{
  PRNT_OBJ_3C8(param_1,10);
  return;
}



/* 80128d28 */
/* existing catalogue symbol. invokes PRNT_OBJ_3C8, PRNT_OBJ_3CC */


void PRNT_OBJ_340(undefined4 param_1)

{
  uint unaff_s3;
  
  if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
    PRNT_OBJ_3CC(param_1,10);
    return;
  }
  PRNT_OBJ_3C8(param_1,10);
  return;
}



/* 80128d5c */
/* existing catalogue symbol. loop / invokes PRNT_OBJ_3B4, PRNT_OBJ_65C, _putchar */


/* WARNING: Removing unreachable block (ram,0x80128e60) */
/* WARNING: Removing unreachable block (ram,0x80128de8) */
/* WARNING: Removing unreachable block (ram,0x80128e30) */
/* WARNING: Removing unreachable block (ram,0x80128e44) */
/* WARNING: Removing unreachable block (ram,0x80128ed0) */

void PRNT_OBJ_374(undefined4 param_1)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint *unaff_s1;
  undefined4 *puVar5;
  uint unaff_s3;
  int unaff_s4;
  int iVar6;
  int iVar7;
  char *unaff_s7;
  uint uVar8;
  undefined auStackX_1 [15];
  int in_stack_00000038;
  int in_stack_00000040;
  int in_stack_00000044;
  char *param_11;
  undefined auStack_38 [56];
  
  param_11 = s_0123456789ABCDEF_80122b44;
  if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
    PRNT_OBJ_3B4(param_1,0x10);
    return;
  }
  uVar3 = *unaff_s1;
  if (((unaff_s3 & 8) != 0) && (uVar3 != 0)) {
    unaff_s3 = unaff_s3 | 0x40;
  }
  if (-1 < unaff_s4) {
    unaff_s3 = unaff_s3 & 0xffffffdf;
  }
  puVar5 = &stack0x00000038;
  if ((uVar3 != 0) || (iVar4 = (int)&stack0x00000000 - (int)puVar5, unaff_s4 != 0)) {
    do {
      uVar8 = uVar3 / 0x10;
      puVar5 = (undefined4 *)((int)puVar5 + -1);
      *(char *)puVar5 = s_0123456789ABCDEF_80122b44[uVar3 % 0x10];
      uVar3 = uVar8;
    } while (uVar8 != 0);
    param_11 = s_0123456789abcdef_80122b28;
    if ((unaff_s3 & 8) == 0) {
      iVar4 = (int)&stack0x00000000 - (int)puVar5;
    }
    else {
      iVar4 = (int)&stack0x00000000 - (int)puVar5;
    }
  }
  iVar6 = iVar4 + 0x38 + in_stack_00000040;
  if ((unaff_s3 & 0x40) != 0) {
    iVar6 = iVar6 + 2;
  }
  iVar7 = unaff_s4;
  if (unaff_s4 < iVar6) {
    iVar7 = iVar6;
  }
  if (((unaff_s3 & 0x30) == 0) && (iVar2 = iVar7, in_stack_00000044 != 0)) {
    for (; iVar2 < in_stack_00000044; iVar2 = iVar2 + 1) {
      _putchar(0x20);
    }
  }
  if ((unaff_s3 & 0x40) != 0) {
    _putchar(0x30);
    _putchar((int)*unaff_s7);
  }
  iVar2 = iVar7;
  if ((unaff_s3 & 0x30) == 0x20) {
    for (; iVar2 < in_stack_00000044; iVar2 = iVar2 + 1) {
      _putchar(0x30);
    }
  }
  for (; iVar6 < unaff_s4; iVar6 = iVar6 + 1) {
    _putchar(0x30);
  }
  for (iVar4 = iVar4 + 0x37; -1 < iVar4; iVar4 = iVar4 + -1) {
    cVar1 = *(char *)puVar5;
    puVar5 = (undefined4 *)((int)puVar5 + 1);
    _putchar((int)cVar1);
  }
  while (in_stack_00000040 = in_stack_00000040 + -1, -1 < in_stack_00000040) {
    _putchar(0x30);
  }
  iVar4 = iVar7;
  if ((unaff_s3 & 0x10) != 0) {
    for (; iVar4 < in_stack_00000044; iVar4 = iVar4 + 1) {
      _putchar(0x20);
    }
  }
  if (in_stack_00000044 < iVar7) {
    in_stack_00000044 = iVar7;
  }
  in_stack_00000038 = in_stack_00000038 + in_stack_00000044;
  PRNT_OBJ_65C();
  return;
}



/* 80128d68 */
/* existing catalogue symbol. loop / invokes PRNT_OBJ_3B4, PRNT_OBJ_65C, _putchar */


/* WARNING: Removing unreachable block (ram,0x80128e60) */
/* WARNING: Removing unreachable block (ram,0x80128de8) */
/* WARNING: Removing unreachable block (ram,0x80128e30) */
/* WARNING: Removing unreachable block (ram,0x80128e44) */
/* WARNING: Removing unreachable block (ram,0x80128ed0) */

void PRNT_OBJ_380(undefined4 param_1)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint *unaff_s1;
  undefined4 *puVar5;
  uint unaff_s3;
  int unaff_s4;
  int iVar6;
  int iVar7;
  char *unaff_s7;
  uint uVar8;
  undefined auStackX_1 [15];
  int in_stack_00000038;
  int in_stack_00000040;
  int in_stack_00000044;
  int in_stack_00000048;
  undefined auStack_38 [56];
  
  if (((unaff_s3 & 1) == 0) && ((unaff_s3 & 4) != 0)) {
    PRNT_OBJ_3B4(param_1,0x10);
    return;
  }
  uVar3 = *unaff_s1;
  if (((unaff_s3 & 8) != 0) && (uVar3 != 0)) {
    unaff_s3 = unaff_s3 | 0x40;
  }
  if (-1 < unaff_s4) {
    unaff_s3 = unaff_s3 & 0xffffffdf;
  }
  puVar5 = &stack0x00000038;
  if ((uVar3 != 0) || (iVar4 = (int)&stack0x00000000 - (int)puVar5, unaff_s4 != 0)) {
    do {
      uVar8 = uVar3 / 0x10;
      puVar5 = (undefined4 *)((int)puVar5 + -1);
      *(char *)puVar5 = *(char *)(in_stack_00000048 + uVar3 % 0x10);
      uVar3 = uVar8;
    } while (uVar8 != 0);
    if ((unaff_s3 & 8) == 0) {
      iVar4 = (int)&stack0x00000000 - (int)puVar5;
    }
    else {
      iVar4 = (int)&stack0x00000000 - (int)puVar5;
    }
  }
  iVar6 = iVar4 + 0x38 + in_stack_00000040;
  if ((unaff_s3 & 0x40) != 0) {
    iVar6 = iVar6 + 2;
  }
  iVar7 = unaff_s4;
  if (unaff_s4 < iVar6) {
    iVar7 = iVar6;
  }
  if (((unaff_s3 & 0x30) == 0) && (iVar2 = iVar7, in_stack_00000044 != 0)) {
    for (; iVar2 < in_stack_00000044; iVar2 = iVar2 + 1) {
      _putchar(0x20);
    }
  }
  if ((unaff_s3 & 0x40) != 0) {
    _putchar(0x30);
    _putchar((int)*unaff_s7);
  }
  iVar2 = iVar7;
  if ((unaff_s3 & 0x30) == 0x20) {
    for (; iVar2 < in_stack_00000044; iVar2 = iVar2 + 1) {
      _putchar(0x30);
    }
  }
  for (; iVar6 < unaff_s4; iVar6 = iVar6 + 1) {
    _putchar(0x30);
  }
  for (iVar4 = iVar4 + 0x37; -1 < iVar4; iVar4 = iVar4 + -1) {
    cVar1 = *(char *)puVar5;
    puVar5 = (undefined4 *)((int)puVar5 + 1);
    _putchar((int)cVar1);
  }
  while (in_stack_00000040 = in_stack_00000040 + -1, -1 < in_stack_00000040) {
    _putchar(0x30);
  }
  iVar4 = iVar7;
  if ((unaff_s3 & 0x10) != 0) {
    for (; iVar4 < in_stack_00000044; iVar4 = iVar4 + 1) {
      _putchar(0x20);
    }
  }
  if (in_stack_00000044 < iVar7) {
    in_stack_00000044 = iVar7;
  }
  in_stack_00000038 = in_stack_00000038 + in_stack_00000044;
  PRNT_OBJ_65C();
  return;
}



/* 80128d9c */
/* existing catalogue symbol. loop / invokes PRNT_OBJ_65C, _putchar, trap */


/* WARNING: Removing unreachable block (ram,0x80128e60) */
/* WARNING: Removing unreachable block (ram,0x80128ed0) */

void PRNT_OBJ_3B4(undefined4 param_1,uint param_2)

{
  char cVar1;
  int iVar2;
  int in_v0;
  uint in_v1;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  uint unaff_s3;
  int unaff_s4;
  int iVar6;
  int iVar7;
  char *unaff_s7;
  uint uVar8;
  undefined auStackX_0 [16];
  int in_stack_00000038;
  int in_stack_00000040;
  int in_stack_00000044;
  int in_stack_00000048;
  undefined auStack_38 [56];
  
  if ((in_v0 != 0) && (in_v1 != 0)) {
    unaff_s3 = unaff_s3 | 0x40;
  }
  if (-1 < unaff_s4) {
    unaff_s3 = unaff_s3 & 0xffffffdf;
  }
  puVar5 = &stack0x00000038;
  if ((in_v1 != 0) || (iVar3 = (int)auStackX_0 - (int)puVar5, unaff_s4 != 0)) {
    do {
      puVar4 = puVar5;
      uVar8 = in_v1 / param_2;
      if (param_2 == 0) {
        trap(0x1c00);
      }
      cVar1 = *(char *)(in_stack_00000048 + in_v1 % param_2);
      puVar5 = (undefined4 *)((int)puVar4 + -1);
      *(char *)puVar5 = cVar1;
      in_v1 = uVar8;
    } while (uVar8 != 0);
    if ((unaff_s3 & 8) != 0) {
      iVar3 = (int)auStackX_0 - (int)puVar5;
      if ((param_2 != 8) || (iVar3 = (int)auStackX_0 - (int)puVar5, cVar1 == '0'))
      goto PRNT_OBJ_468;
      puVar5 = (undefined4 *)((int)puVar4 + -2);
      *(char *)puVar5 = '0';
    }
    iVar3 = (int)auStackX_0 - (int)puVar5;
  }
PRNT_OBJ_468:
  iVar6 = iVar3 + 0x38 + in_stack_00000040;
  if ((unaff_s3 & 0x40) != 0) {
    iVar6 = iVar6 + 2;
  }
  iVar7 = unaff_s4;
  if (unaff_s4 < iVar6) {
    iVar7 = iVar6;
  }
  if (((unaff_s3 & 0x30) == 0) && (iVar2 = iVar7, in_stack_00000044 != 0)) {
    for (; iVar2 < in_stack_00000044; iVar2 = iVar2 + 1) {
      _putchar(0x20);
    }
  }
  if ((unaff_s3 & 0x40) != 0) {
    _putchar(0x30);
    _putchar((int)*unaff_s7);
  }
  iVar2 = iVar7;
  if ((unaff_s3 & 0x30) == 0x20) {
    for (; iVar2 < in_stack_00000044; iVar2 = iVar2 + 1) {
      _putchar(0x30);
    }
  }
  if (iVar6 < unaff_s4) {
    do {
      _putchar(0x30);
      iVar6 = iVar6 + 1;
    } while (iVar6 < unaff_s4);
  }
  for (iVar3 = iVar3 + 0x37; -1 < iVar3; iVar3 = iVar3 + -1) {
    cVar1 = *(char *)puVar5;
    puVar5 = (undefined4 *)((int)puVar5 + 1);
    _putchar((int)cVar1);
  }
  while (in_stack_00000040 = in_stack_00000040 + -1, -1 < in_stack_00000040) {
    _putchar(0x30);
  }
  iVar3 = iVar7;
  if ((unaff_s3 & 0x10) != 0) {
    for (; iVar3 < in_stack_00000044; iVar3 = iVar3 + 1) {
      _putchar(0x20);
    }
  }
  if (in_stack_00000044 < iVar7) {
    in_stack_00000044 = iVar7;
  }
  in_stack_00000038 = in_stack_00000038 + in_stack_00000044;
  PRNT_OBJ_65C();
  return;
}



/* 80128db0 */
/* existing catalogue symbol. loop / invokes PRNT_OBJ_65C, _putchar, trap */


/* WARNING: Removing unreachable block (ram,0x80128e60) */
/* WARNING: Removing unreachable block (ram,0x80128ed0) */

void PRNT_OBJ_3C8(undefined4 param_1,uint param_2)

{
  char cVar1;
  int iVar2;
  uint in_v1;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  uint unaff_s3;
  int unaff_s4;
  int iVar6;
  int iVar7;
  char *unaff_s7;
  uint uVar8;
  undefined auStackX_0 [16];
  int in_stack_00000038;
  int in_stack_00000040;
  int in_stack_00000044;
  int in_stack_00000048;
  undefined auStack_38 [56];
  
  if (-1 < unaff_s4) {
    unaff_s3 = unaff_s3 & 0xffffffdf;
  }
  puVar5 = &stack0x00000038;
  if ((in_v1 != 0) || (iVar3 = (int)auStackX_0 - (int)puVar5, unaff_s4 != 0)) {
    do {
      puVar4 = puVar5;
      uVar8 = in_v1 / param_2;
      if (param_2 == 0) {
        trap(0x1c00);
      }
      cVar1 = *(char *)(in_stack_00000048 + in_v1 % param_2);
      puVar5 = (undefined4 *)((int)puVar4 + -1);
      *(char *)puVar5 = cVar1;
      in_v1 = uVar8;
    } while (uVar8 != 0);
    if ((unaff_s3 & 8) != 0) {
      iVar3 = (int)auStackX_0 - (int)puVar5;
      if ((param_2 != 8) || (iVar3 = (int)auStackX_0 - (int)puVar5, cVar1 == '0'))
      goto PRNT_OBJ_468;
      puVar5 = (undefined4 *)((int)puVar4 + -2);
      *(char *)puVar5 = '0';
    }
    iVar3 = (int)auStackX_0 - (int)puVar5;
  }
PRNT_OBJ_468:
  iVar6 = iVar3 + 0x38 + in_stack_00000040;
  if ((unaff_s3 & 0x40) != 0) {
    iVar6 = iVar6 + 2;
  }
  iVar7 = unaff_s4;
  if (unaff_s4 < iVar6) {
    iVar7 = iVar6;
  }
  if (((unaff_s3 & 0x30) == 0) && (iVar2 = iVar7, in_stack_00000044 != 0)) {
    for (; iVar2 < in_stack_00000044; iVar2 = iVar2 + 1) {
      _putchar(0x20);
    }
  }
  if ((unaff_s3 & 0x40) != 0) {
    _putchar(0x30);
    _putchar((int)*unaff_s7);
  }
  iVar2 = iVar7;
  if ((unaff_s3 & 0x30) == 0x20) {
    for (; iVar2 < in_stack_00000044; iVar2 = iVar2 + 1) {
      _putchar(0x30);
    }
  }
  if (iVar6 < unaff_s4) {
    do {
      _putchar(0x30);
      iVar6 = iVar6 + 1;
    } while (iVar6 < unaff_s4);
  }
  for (iVar3 = iVar3 + 0x37; -1 < iVar3; iVar3 = iVar3 + -1) {
    cVar1 = *(char *)puVar5;
    puVar5 = (undefined4 *)((int)puVar5 + 1);
    _putchar((int)cVar1);
  }
  while (in_stack_00000040 = in_stack_00000040 + -1, -1 < in_stack_00000040) {
    _putchar(0x30);
  }
  iVar3 = iVar7;
  if ((unaff_s3 & 0x10) != 0) {
    for (; iVar3 < in_stack_00000044; iVar3 = iVar3 + 1) {
      _putchar(0x20);
    }
  }
  if (in_stack_00000044 < iVar7) {
    in_stack_00000044 = iVar7;
  }
  in_stack_00000038 = in_stack_00000038 + in_stack_00000044;
  PRNT_OBJ_65C();
  return;
}



/* 80128db4 */
/* existing catalogue symbol. loop / invokes PRNT_OBJ_65C, _putchar, trap */


void PRNT_OBJ_3CC(undefined4 param_1,uint param_2)

{
  char cVar1;
  int iVar2;
  uint in_v1;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  uint unaff_s3;
  int unaff_s4;
  int iVar6;
  int iVar7;
  char *unaff_s7;
  int unaff_s8;
  uint uVar8;
  undefined auStackX_0 [16];
  int in_stack_00000038;
  int in_stack_00000040;
  int in_stack_00000044;
  int param_14;
  undefined auStack_38 [56];
  
  if (-1 < unaff_s4) {
    unaff_s3 = unaff_s3 & 0xffffffdf;
  }
  puVar5 = &stack0x00000038;
  if ((in_v1 != 0) || (iVar3 = (int)auStackX_0 - (int)puVar5, unaff_s4 != 0)) {
    do {
      puVar4 = puVar5;
      uVar8 = in_v1 / param_2;
      if (param_2 == 0) {
        trap(0x1c00);
      }
      cVar1 = *(char *)(param_14 + in_v1 % param_2);
      puVar5 = (undefined4 *)((int)puVar4 + -1);
      *(char *)puVar5 = cVar1;
      in_v1 = uVar8;
    } while (uVar8 != 0);
    if ((unaff_s3 & 8) != 0) {
      iVar3 = (int)auStackX_0 - (int)puVar5;
      if ((param_2 != 8) || (iVar3 = (int)auStackX_0 - (int)puVar5, cVar1 == '0'))
      goto PRNT_OBJ_468;
      puVar5 = (undefined4 *)((int)puVar4 + -2);
      *(char *)puVar5 = '0';
    }
    iVar3 = (int)auStackX_0 - (int)puVar5;
  }
PRNT_OBJ_468:
  iVar6 = iVar3 + 0x38 + in_stack_00000040;
  if (unaff_s8 != 0) {
    iVar6 = iVar6 + 1;
  }
  if ((unaff_s3 & 0x40) != 0) {
    iVar6 = iVar6 + 2;
  }
  iVar7 = unaff_s4;
  if (unaff_s4 < iVar6) {
    iVar7 = iVar6;
  }
  if (((unaff_s3 & 0x30) == 0) && (iVar2 = iVar7, in_stack_00000044 != 0)) {
    for (; iVar2 < in_stack_00000044; iVar2 = iVar2 + 1) {
      _putchar(0x20);
    }
  }
  if (unaff_s8 != 0) {
    _putchar();
  }
  if ((unaff_s3 & 0x40) != 0) {
    _putchar(0x30);
    _putchar((int)*unaff_s7);
  }
  iVar2 = iVar7;
  if ((unaff_s3 & 0x30) == 0x20) {
    for (; iVar2 < in_stack_00000044; iVar2 = iVar2 + 1) {
      _putchar(0x30);
    }
  }
  if (iVar6 < unaff_s4) {
    do {
      _putchar(0x30);
      iVar6 = iVar6 + 1;
    } while (iVar6 < unaff_s4);
  }
  for (iVar3 = iVar3 + 0x37; -1 < iVar3; iVar3 = iVar3 + -1) {
    cVar1 = *(char *)puVar5;
    puVar5 = (undefined4 *)((int)puVar5 + 1);
    _putchar((int)cVar1);
  }
  while (in_stack_00000040 = in_stack_00000040 + -1, -1 < in_stack_00000040) {
    _putchar(0x30);
  }
  iVar3 = iVar7;
  if ((unaff_s3 & 0x10) != 0) {
    for (; iVar3 < in_stack_00000044; iVar3 = iVar3 + 1) {
      _putchar(0x20);
    }
  }
  if (in_stack_00000044 < iVar7) {
    in_stack_00000044 = iVar7;
  }
  in_stack_00000038 = in_stack_00000038 + in_stack_00000044;
  PRNT_OBJ_65C();
  return;
}



/* 80128e54 */
/* existing catalogue symbol. loop / invokes PRNT_OBJ_65C, _putchar */


void PRNT_OBJ_46C(void)

{
  char cVar1;
  int iVar2;
  int iVar3;
  char *unaff_s2;
  uint unaff_s3;
  int iVar4;
  int unaff_s6;
  char *unaff_s7;
  int unaff_s8;
  int param_11;
  int param_12;
  int param_13;
  
  iVar4 = unaff_s6 + param_12;
  if (unaff_s8 != 0) {
    iVar4 = iVar4 + 1;
  }
  if ((unaff_s3 & 0x40) != 0) {
    iVar4 = iVar4 + 2;
  }
  iVar3 = param_11;
  if (param_11 < iVar4) {
    iVar3 = iVar4;
  }
  if (((unaff_s3 & 0x30) == 0) && (iVar2 = iVar3, param_13 != 0)) {
    for (; iVar2 < param_13; iVar2 = iVar2 + 1) {
      _putchar(0x20);
    }
  }
  if (unaff_s8 != 0) {
    _putchar();
  }
  if ((unaff_s3 & 0x40) != 0) {
    _putchar(0x30);
    _putchar((int)*unaff_s7);
  }
  iVar2 = iVar3;
  if ((unaff_s3 & 0x30) == 0x20) {
    for (; iVar2 < param_13; iVar2 = iVar2 + 1) {
      _putchar(0x30);
    }
  }
  for (; iVar4 < param_11; iVar4 = iVar4 + 1) {
    _putchar(0x30);
  }
  for (iVar4 = unaff_s6 + -1; -1 < iVar4; iVar4 = iVar4 + -1) {
    cVar1 = *unaff_s2;
    unaff_s2 = unaff_s2 + 1;
    _putchar((int)cVar1);
  }
  while (param_12 = param_12 + -1, -1 < param_12) {
    _putchar(0x30);
  }
  if ((unaff_s3 & 0x10) != 0) {
    for (; iVar3 < param_13; iVar3 = iVar3 + 1) {
      _putchar(0x20);
    }
  }
  PRNT_OBJ_65C();
  return;
}



/* 80128f74 */
/* existing catalogue symbol. loop / invokes PRNT_OBJ_65C, _putchar */


void PRNT_OBJ_58C(void)

{
  char cVar1;
  int unaff_s0;
  char *unaff_s2;
  uint unaff_s3;
  int unaff_s5;
  int param_12;
  int param_13;
  
  do {
    cVar1 = *unaff_s2;
    unaff_s2 = unaff_s2 + 1;
    unaff_s0 = unaff_s0 + -1;
    _putchar((int)cVar1);
  } while (-1 < unaff_s0);
  while (param_12 = param_12 + -1, -1 < param_12) {
    _putchar(0x30);
  }
  if (((unaff_s3 & 0x10) != 0) && (unaff_s5 < param_13)) {
    do {
      _putchar(0x20);
      unaff_s5 = unaff_s5 + 1;
    } while (unaff_s5 < param_13);
  }
  PRNT_OBJ_65C();
  return;
}



/* 80129018 */
/* existing catalogue symbol. invokes PRNT_OBJ_664, _putchar_flash / body: _putchar_flash(); PRNT_OBJ_664(); return; */


void PRNT_OBJ_630(void)

{
  _putchar_flash();
  PRNT_OBJ_664();
  return;
}



/* 8012902c */
/* existing catalogue symbol. switch dispatch / loop / invokes PRNT_OBJ_168, PRNT_OBJ_244, PRNT_OBJ_334, PRNT_OBJ_3B4, PRNT_OBJ_3C8, PRNT_OBJ_3CC, PRNT_OBJ_46C, PRNT_OBJ_65C, PRNT_OBJ_664, PRNT_OBJ_7C, _putchar, _putchar_flash, memchr, trap */


void PRNT_OBJ_644(void)

{
  byte bVar1;
  char cVar2;
  bool bVar3;
  bool bVar4;
  bool bVar5;
  bool bVar6;
  void *pvVar7;
  int *piVar8;
  uint uVar9;
  int **ppiVar10;
  int **unaff_s1;
  char *pcVar11;
  uint uVar12;
  int *piVar13;
  int iVar14;
  byte *pbVar15;
  byte *unaff_s7;
  int iVar16;
  int *piVar17;
  undefined auStackX_0 [16];
  undefined2 param_11;
  int *in_stack_0000003c;
  int in_stack_00000040;
  int *in_stack_00000044;
  char *in_stack_00000048;
  undefined auStack_38 [56];
  
code_r0x8012902c:
  uVar9 = (uint)(char)*unaff_s7;
  _param_11 = _param_11 + 1;
  do {
    _putchar(uVar9);
    unaff_s7 = unaff_s7 + 1;
    uVar9 = (uint)*unaff_s7;
    if (uVar9 == 0) goto PRNT_OBJ_630;
    uVar12 = 0;
    bVar3 = false;
    bVar6 = false;
    bVar5 = false;
    bVar4 = false;
  } while (uVar9 != 0x25);
  piVar13 = (int *)0xffffffff;
  iVar16 = 0;
  in_stack_0000003c = (int *)0x0;
  in_stack_00000040 = 0;
  in_stack_00000044 = (int *)0x0;
  uVar9 = 0x25;
  pbVar15 = unaff_s7;
code_r0x80128a64:
  unaff_s7 = pbVar15 + 1;
  ppiVar10 = unaff_s1;
  switch(*unaff_s7) {
  case 0:
    goto PRNT_OBJ_630;
  case 0x20:
    pbVar15 = unaff_s7;
    if (iVar16 == 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x80128a64;
  case 0x23:
    bVar6 = true;
    pbVar15 = unaff_s7;
    goto code_r0x80128a64;
  case 0x2a:
    ppiVar10 = unaff_s1 + 1;
    in_stack_00000044 = *unaff_s1;
    unaff_s1 = ppiVar10;
    pbVar15 = unaff_s7;
    if (-1 < (int)in_stack_00000044) goto code_r0x80128a64;
    in_stack_00000044 = (int *)-(int)in_stack_00000044;
  case 0x2d:
    uVar12 = uVar12 | 0x10;
    unaff_s1 = ppiVar10;
    pbVar15 = unaff_s7;
    goto code_r0x80128a64;
  case 0x2b:
    iVar16 = 0x2b;
    pbVar15 = unaff_s7;
    goto code_r0x80128a64;
  case 0x2e:
    pbVar15 = pbVar15 + 2;
    bVar1 = *pbVar15;
    if (bVar1 == 0x2a) {
      PRNT_OBJ_168();
      return;
    }
    piVar13 = (int *)0x0;
    while ((bVar1 < 0x80 && (uVar9 = (uint)*pbVar15, ((&DAT_80193079)[uVar9] & 4) != 0))) {
      pbVar15 = pbVar15 + 1;
      bVar1 = *pbVar15;
      piVar13 = (int *)((int)piVar13 * 10 + -0x30 + uVar9);
    }
    pbVar15 = pbVar15 + -1;
    if ((int)piVar13 < 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x80128a64;
  case 0x30:
    uVar12 = uVar12 | 0x20;
    pbVar15 = unaff_s7;
    goto code_r0x80128a64;
  case 0x31:
  case 0x32:
  case 0x33:
  case 0x34:
  case 0x35:
  case 0x36:
  case 0x37:
  case 0x38:
  case 0x39:
    in_stack_00000044 = (int *)0x0;
    goto PRNT_OBJ_184;
  case 0x44:
    bVar4 = true;
  case 100:
  case 0x69:
    if ((!bVar4) && (bVar5)) {
      PRNT_OBJ_244();
      return;
    }
    piVar8 = *unaff_s1;
    uVar9 = 10;
    if ((int)piVar8 < 0) {
      PRNT_OBJ_3CC();
      return;
    }
    goto code_r0x80128db4;
  case 0x4c:
    pbVar15 = unaff_s7;
    goto code_r0x80128a64;
  case 0x4f:
    bVar4 = true;
  case 0x6f:
    if ((!bVar4) && (bVar5)) {
      PRNT_OBJ_3CC(uVar9,8);
      return;
    }
    PRNT_OBJ_3C8(uVar9,8);
    return;
  case 0x55:
    bVar4 = true;
  case 0x75:
    if ((!bVar4) && (bVar5)) {
      PRNT_OBJ_3CC(uVar9,10);
      return;
    }
    PRNT_OBJ_3C8(uVar9,10);
    return;
  case 0x58:
    in_stack_00000048 = s_0123456789ABCDEF_80122b44;
  case 0x78:
    if ((!bVar4) && (bVar5)) {
      PRNT_OBJ_3B4(uVar9,0x10);
      return;
    }
    piVar8 = *unaff_s1;
    uVar9 = 0x10;
    iVar16 = 0;
    if ((bVar6) && (piVar8 != (int *)0x0)) {
      bVar3 = true;
      iVar16 = 0;
    }
code_r0x80128db4:
    in_stack_0000003c = piVar13;
    if (-1 < (int)piVar13) {
      uVar12 = uVar12 & 0xffffffdf;
    }
    pcVar11 = (char *)&stack0x00000038;
    if ((piVar8 != (int *)0x0) || (iVar14 = (int)auStackX_0 - (int)pcVar11, piVar13 != (int *)0x0))
    goto PRNT_OBJ_3F4;
    goto PRNT_OBJ_468;
  case 99:
    PRNT_OBJ_46C();
    return;
  case 0x68:
    bVar5 = true;
    pbVar15 = unaff_s7;
    goto code_r0x80128a64;
  case 0x6c:
    goto PRNT_OBJ_1EC;
  case 0x6e:
    if ((!bVar4) && (bVar5)) {
      *(undefined2 *)*unaff_s1 = param_11;
      PRNT_OBJ_65C();
      return;
    }
    **unaff_s1 = _param_11;
    PRNT_OBJ_65C();
    return;
  case 0x70:
    PRNT_OBJ_3C8(uVar9,0x10);
    return;
  case 0x73:
    pcVar11 = (char *)*unaff_s1;
    if ((int *)pcVar11 == (int *)0x0) {
      pcVar11 = s__null__80122b3c;
    }
    if ((int)piVar13 < 0) {
      iVar14 = loader_entry_801293b8(pcVar11);
      iVar16 = 0;
    }
    else {
      pvVar7 = memchr((uchar *)pcVar11,'\0',(int)piVar13);
      iVar14 = (int)pvVar7 - (int)pcVar11;
      if ((pvVar7 == (void *)0x0) || (iVar16 = 0, (int)piVar13 < iVar14)) {
        PRNT_OBJ_334();
        return;
      }
    }
    goto code_r0x80128e54;
  }
  goto code_r0x8012902c;
PRNT_OBJ_1EC:
  bVar4 = true;
  pbVar15 = unaff_s7;
  goto code_r0x80128a64;
PRNT_OBJ_630:
  _putchar_flash();
  PRNT_OBJ_664();
  return;
  while (((&DAT_80193079)[*unaff_s7] & 4) != 0) {
PRNT_OBJ_184:
    bVar1 = *unaff_s7;
    unaff_s7 = unaff_s7 + 1;
    in_stack_00000044 = (int *)((int)in_stack_00000044 * 10 + -0x30 + (uint)bVar1);
    if (0x7f < *unaff_s7) break;
  }
  PRNT_OBJ_7C();
  return;
PRNT_OBJ_3F4:
  do {
    piVar13 = (int *)pcVar11;
    piVar17 = (int *)((uint)piVar8 / uVar9);
    if (uVar9 == 0) {
      trap(0x1c00);
    }
    cVar2 = in_stack_00000048[(uint)piVar8 % uVar9];
    pcVar11 = (char *)((int)piVar13 + -1);
    *pcVar11 = cVar2;
    piVar8 = piVar17;
  } while (piVar17 != (int *)0x0);
  in_stack_00000048 = s_0123456789abcdef_80122b28;
  if (bVar6) {
    iVar14 = (int)auStackX_0 - (int)pcVar11;
    if ((uVar9 != 8) || (iVar14 = (int)auStackX_0 - (int)pcVar11, cVar2 == '0')) goto PRNT_OBJ_468;
    pcVar11 = (char *)((int)piVar13 + -2);
    *pcVar11 = '0';
  }
  iVar14 = (int)auStackX_0 - (int)pcVar11;
PRNT_OBJ_468:
  iVar14 = iVar14 + 0x38;
code_r0x80128e54:
  piVar13 = (int *)(iVar14 + in_stack_00000040);
  if (iVar16 != 0) {
    piVar13 = (int *)((int)piVar13 + 1);
  }
  if (bVar3) {
    piVar13 = (int *)((int)piVar13 + 2);
  }
  piVar8 = in_stack_0000003c;
  if ((int)in_stack_0000003c < (int)piVar13) {
    piVar8 = piVar13;
  }
  if (((uVar12 == 0) && (in_stack_00000044 != (int *)0x0)) &&
     (piVar17 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x20);
      piVar17 = (int *)((int)piVar17 + 1);
    } while ((int)piVar17 < (int)in_stack_00000044);
  }
  if (iVar16 != 0) {
    _putchar();
  }
  if (bVar3) {
    _putchar(0x30);
    _putchar((int)(char)*unaff_s7);
  }
  if ((uVar12 == 0x20) && (piVar17 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x30);
      piVar17 = (int *)((int)piVar17 + 1);
    } while ((int)piVar17 < (int)in_stack_00000044);
  }
  if ((int)piVar13 < (int)in_stack_0000003c) {
    do {
      _putchar(0x30);
      piVar13 = (int *)((int)piVar13 + 1);
    } while ((int)piVar13 < (int)in_stack_0000003c);
  }
  while (iVar14 = iVar14 + -1, -1 < iVar14) {
    cVar2 = *pcVar11;
    pcVar11 = (char *)((int)pcVar11 + 1);
    _putchar((int)cVar2);
  }
  while (in_stack_00000040 = in_stack_00000040 + -1, -1 < in_stack_00000040) {
    _putchar(0x30);
  }
  if (((uVar12 & 0x10) != 0) && (piVar13 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x20);
      piVar13 = (int *)((int)piVar13 + 1);
    } while ((int)piVar13 < (int)in_stack_00000044);
  }
  piVar13 = in_stack_00000044;
  if ((int)in_stack_00000044 < (int)piVar8) {
    piVar13 = piVar8;
  }
  _param_11 = _param_11 + (int)piVar13;
  PRNT_OBJ_65C();
  return;
}



/* 80129044 */
/* existing catalogue symbol. switch dispatch / loop / invokes PRNT_OBJ_168, PRNT_OBJ_244, PRNT_OBJ_334, PRNT_OBJ_3B4, PRNT_OBJ_3C8, PRNT_OBJ_3CC, PRNT_OBJ_46C, PRNT_OBJ_65C, PRNT_OBJ_664, PRNT_OBJ_7C, _putchar, _putchar_flash, memchr, trap */


void PRNT_OBJ_65C(void)

{
  byte bVar1;
  uchar uVar2;
  bool bVar3;
  bool bVar4;
  bool bVar5;
  bool bVar6;
  void *pvVar7;
  int *piVar8;
  uint uVar9;
  int **ppiVar10;
  int **unaff_s1;
  char *pcVar11;
  uint uVar12;
  int *piVar13;
  int iVar14;
  byte *pbVar15;
  byte *unaff_s7;
  int iVar16;
  int *piVar17;
  undefined auStackX_0 [16];
  undefined2 uStack00000038;
  int *in_stack_0000003c;
  int in_stack_00000040;
  int *in_stack_00000044;
  char *in_stack_00000048;
  undefined auStack_38 [56];
  
  do {
    unaff_s7 = unaff_s7 + 1;
    uVar9 = (uint)*unaff_s7;
    if (uVar9 == 0) {
PRNT_OBJ_630:
      _putchar_flash();
      PRNT_OBJ_664();
      return;
    }
    uVar12 = 0;
    bVar3 = false;
    bVar6 = false;
    bVar5 = false;
    bVar4 = false;
    if (uVar9 == 0x25) {
      piVar13 = (int *)0xffffffff;
      iVar16 = 0;
      in_stack_0000003c = (int *)0x0;
      in_stack_00000040 = 0;
      in_stack_00000044 = (int *)0x0;
      uVar9 = 0x25;
      pbVar15 = unaff_s7;
code_r0x80128a64:
      unaff_s7 = pbVar15 + 1;
      ppiVar10 = unaff_s1;
      switch(*unaff_s7) {
      case 0:
        goto PRNT_OBJ_630;
      default:
        uVar9 = (uint)(char)*unaff_s7;
        _uStack00000038 = (uchar *)((int)_uStack00000038 + 1);
        break;
      case 0x20:
        pbVar15 = unaff_s7;
        if (iVar16 == 0) {
          PRNT_OBJ_7C();
          return;
        }
        goto code_r0x80128a64;
      case 0x23:
        bVar6 = true;
        pbVar15 = unaff_s7;
        goto code_r0x80128a64;
      case 0x2a:
        ppiVar10 = unaff_s1 + 1;
        in_stack_00000044 = *unaff_s1;
        unaff_s1 = ppiVar10;
        pbVar15 = unaff_s7;
        if (-1 < (int)in_stack_00000044) goto code_r0x80128a64;
        in_stack_00000044 = (int *)-(int)in_stack_00000044;
      case 0x2d:
        uVar12 = uVar12 | 0x10;
        unaff_s1 = ppiVar10;
        pbVar15 = unaff_s7;
        goto code_r0x80128a64;
      case 0x2b:
        iVar16 = 0x2b;
        pbVar15 = unaff_s7;
        goto code_r0x80128a64;
      case 0x2e:
        pbVar15 = pbVar15 + 2;
        bVar1 = *pbVar15;
        if (bVar1 == 0x2a) {
          PRNT_OBJ_168();
          return;
        }
        piVar13 = (int *)0x0;
        while ((bVar1 < 0x80 && (uVar9 = (uint)*pbVar15, ((&DAT_80193079)[uVar9] & 4) != 0))) {
          pbVar15 = pbVar15 + 1;
          bVar1 = *pbVar15;
          piVar13 = (int *)((int)piVar13 * 10 + -0x30 + uVar9);
        }
        pbVar15 = pbVar15 + -1;
        if ((int)piVar13 < 0) {
          PRNT_OBJ_7C();
          return;
        }
        goto code_r0x80128a64;
      case 0x30:
        uVar12 = uVar12 | 0x20;
        pbVar15 = unaff_s7;
        goto code_r0x80128a64;
      case 0x31:
      case 0x32:
      case 0x33:
      case 0x34:
      case 0x35:
      case 0x36:
      case 0x37:
      case 0x38:
      case 0x39:
        in_stack_00000044 = (int *)0x0;
        goto PRNT_OBJ_184;
      case 0x44:
        bVar4 = true;
      case 100:
      case 0x69:
        if ((!bVar4) && (bVar5)) {
          PRNT_OBJ_244();
          return;
        }
        piVar8 = *unaff_s1;
        uVar9 = 10;
        if ((int)piVar8 < 0) {
          PRNT_OBJ_3CC();
          return;
        }
        goto code_r0x80128db4;
      case 0x4c:
        pbVar15 = unaff_s7;
        goto code_r0x80128a64;
      case 0x4f:
        bVar4 = true;
      case 0x6f:
        if ((!bVar4) && (bVar5)) {
          PRNT_OBJ_3CC(uVar9,8);
          return;
        }
        PRNT_OBJ_3C8(uVar9,8);
        return;
      case 0x55:
        bVar4 = true;
      case 0x75:
        if ((!bVar4) && (bVar5)) {
          PRNT_OBJ_3CC(uVar9,10);
          return;
        }
        PRNT_OBJ_3C8(uVar9,10);
        return;
      case 0x58:
        in_stack_00000048 = s_0123456789ABCDEF_80122b44;
      case 0x78:
        if ((!bVar4) && (bVar5)) {
          PRNT_OBJ_3B4(uVar9,0x10);
          return;
        }
        piVar8 = *unaff_s1;
        uVar9 = 0x10;
        iVar16 = 0;
        if ((bVar6) && (piVar8 != (int *)0x0)) {
          bVar3 = true;
          iVar16 = 0;
        }
code_r0x80128db4:
        in_stack_0000003c = piVar13;
        if (-1 < (int)piVar13) {
          uVar12 = uVar12 & 0xffffffdf;
        }
        pcVar11 = (char *)&stack0x00000038;
        if ((piVar8 != (int *)0x0) ||
           (iVar14 = (int)auStackX_0 - (int)pcVar11, piVar13 != (int *)0x0)) goto PRNT_OBJ_3F4;
        goto PRNT_OBJ_468;
      case 99:
        PRNT_OBJ_46C();
        return;
      case 0x68:
        bVar5 = true;
        pbVar15 = unaff_s7;
        goto code_r0x80128a64;
      case 0x6c:
        goto PRNT_OBJ_1EC;
      case 0x6e:
        if ((!bVar4) && (bVar5)) {
          *(undefined2 *)*unaff_s1 = uStack00000038;
          PRNT_OBJ_65C();
          return;
        }
        **unaff_s1 = (int)_uStack00000038;
        PRNT_OBJ_65C();
        return;
      case 0x70:
        PRNT_OBJ_3C8(uVar9,0x10);
        return;
      case 0x73:
        pcVar11 = (char *)*unaff_s1;
        if ((int *)pcVar11 == (int *)0x0) {
          pcVar11 = s__null__80122b3c;
        }
        if ((int)piVar13 < 0) {
          iVar14 = loader_entry_801293b8(pcVar11);
          iVar16 = 0;
        }
        else {
          pvVar7 = memchr((uchar *)pcVar11,'\0',(int)piVar13);
          iVar14 = (int)pvVar7 - (int)pcVar11;
          if ((pvVar7 == (void *)0x0) || (iVar16 = 0, (int)piVar13 < iVar14)) {
            PRNT_OBJ_334();
            return;
          }
        }
        goto code_r0x80128e54;
      }
    }
    _putchar(uVar9);
  } while( true );
PRNT_OBJ_1EC:
  bVar4 = true;
  pbVar15 = unaff_s7;
  goto code_r0x80128a64;
  while (((&DAT_80193079)[*unaff_s7] & 4) != 0) {
PRNT_OBJ_184:
    bVar1 = *unaff_s7;
    unaff_s7 = unaff_s7 + 1;
    in_stack_00000044 = (int *)((int)in_stack_00000044 * 10 + -0x30 + (uint)bVar1);
    if (0x7f < *unaff_s7) break;
  }
  PRNT_OBJ_7C();
  return;
PRNT_OBJ_3F4:
  do {
    piVar13 = (int *)pcVar11;
    piVar17 = (int *)((uint)piVar8 / uVar9);
    if (uVar9 == 0) {
      trap(0x1c00);
    }
    uVar2 = in_stack_00000048[(uint)piVar8 % uVar9];
    pcVar11 = (char *)((int)piVar13 + -1);
    *pcVar11 = uVar2;
    piVar8 = piVar17;
  } while (piVar17 != (int *)0x0);
  in_stack_00000048 = s_0123456789abcdef_80122b28;
  if (bVar6) {
    iVar14 = (int)auStackX_0 - (int)pcVar11;
    if ((uVar9 != 8) || (iVar14 = (int)auStackX_0 - (int)pcVar11, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar11 = (char *)((int)piVar13 + -2);
    *pcVar11 = '0';
  }
  iVar14 = (int)auStackX_0 - (int)pcVar11;
PRNT_OBJ_468:
  iVar14 = iVar14 + 0x38;
code_r0x80128e54:
  piVar13 = (int *)(iVar14 + in_stack_00000040);
  if (iVar16 != 0) {
    piVar13 = (int *)((int)piVar13 + 1);
  }
  if (bVar3) {
    piVar13 = (int *)((int)piVar13 + 2);
  }
  piVar8 = in_stack_0000003c;
  if ((int)in_stack_0000003c < (int)piVar13) {
    piVar8 = piVar13;
  }
  if (((uVar12 == 0) && (in_stack_00000044 != (int *)0x0)) &&
     (piVar17 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x20);
      piVar17 = (int *)((int)piVar17 + 1);
    } while ((int)piVar17 < (int)in_stack_00000044);
  }
  if (iVar16 != 0) {
    _putchar();
  }
  if (bVar3) {
    _putchar(0x30);
    _putchar((int)(char)*unaff_s7);
  }
  if ((uVar12 == 0x20) && (piVar17 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x30);
      piVar17 = (int *)((int)piVar17 + 1);
    } while ((int)piVar17 < (int)in_stack_00000044);
  }
  if ((int)piVar13 < (int)in_stack_0000003c) {
    do {
      _putchar(0x30);
      piVar13 = (int *)((int)piVar13 + 1);
    } while ((int)piVar13 < (int)in_stack_0000003c);
  }
  while (iVar14 = iVar14 + -1, -1 < iVar14) {
    uVar2 = *pcVar11;
    pcVar11 = (char *)((int)pcVar11 + 1);
    _putchar((int)(char)uVar2);
  }
  while (in_stack_00000040 = in_stack_00000040 + -1, -1 < in_stack_00000040) {
    _putchar(0x30);
  }
  if (((uVar12 & 0x10) != 0) && (piVar13 = piVar8, (int)piVar8 < (int)in_stack_00000044)) {
    do {
      _putchar(0x20);
      piVar13 = (int *)((int)piVar13 + 1);
    } while ((int)piVar13 < (int)in_stack_00000044);
  }
  piVar13 = in_stack_00000044;
  if ((int)in_stack_00000044 < (int)piVar8) {
    piVar13 = piVar8;
  }
  _uStack00000038 = (uchar *)((int)_uStack00000038 + (int)piVar13);
  PRNT_OBJ_65C();
  return;
}



/* 8012904c */
/* existing catalogue symbol. body: return; */


void PRNT_OBJ_664(void)

{
  return;
}



/* 80129088 */
/* unresolved. Purpose unresolved */


int loader_entry_80129088(byte param_1)

{
  if (((&DAT_80193079)[param_1] & 2) != 0) {
    param_1 = param_1 - 0x20;
  }
  return (int)(char)param_1;
}



/* 801290bc */
/* unresolved. Purpose unresolved */


int loader_entry_801290bc(byte param_1)

{
  if (((&DAT_80193079)[param_1] & 1) != 0) {
    param_1 = param_1 + 0x20;
  }
  return (int)(char)param_1;
}



/* 801290f8 */
/* existing catalogue symbol. invokes MEMCHR_OBJ_20 */


void * memchr(uchar *param_1,uchar param_2,int param_3)

{
  void *pvVar1;
  
  if ((param_1 != (uchar *)0x0) && (0 < param_3)) {
    pvVar1 = (void *)MEMCHR_OBJ_20(param_1,param_2,param_3 + -1);
    return pvVar1;
  }
  return (void *)0x0;
}



/* 80129118 */
/* existing catalogue symbol. loop / visible returns 0 / invokes MEMCHR_OBJ_48 */


undefined4 MEMCHR_OBJ_20(char *param_1,char param_2,int param_3)

{
  char cVar1;
  undefined4 uVar2;
  
  if (-1 < param_3) {
    do {
      cVar1 = *param_1;
      param_1 = param_1 + 1;
      if (cVar1 == param_2) {
        uVar2 = MEMCHR_OBJ_48();
        return uVar2;
      }
      param_3 = param_3 + -1;
    } while (-1 < param_3);
  }
  return 0;
}



/* 80129140 */
/* existing catalogue symbol. body: return; */


void MEMCHR_OBJ_48(void)

{
  return;
}



/* 80129148 */
/* existing catalogue symbol. loop / invokes PUTCHAR_OBJ_9C, _putchar, write */


void _putchar(byte param_1)

{
  if (param_1 == 9) {
    do {
      _putchar(0x20);
    } while ((DAT_80193108 & 7) != 0);
  }
  else {
    if (param_1 == 10) {
      _putchar(0xd);
      DAT_80193108 = 0;
      PUTCHAR_OBJ_9C();
      return;
    }
    if (((int)(char)(&DAT_80193079)[param_1] & 0x97U) != 0) {
      DAT_80193108 = DAT_80193108 + 1;
    }
    if (0x1f < DAT_8019310c) {
      write(1,(void *)0x801cb650,DAT_8019310c);
      DAT_8019310c = 0;
    }
    *(byte *)(DAT_8019310c + -0x7fe349b0) = param_1;
    DAT_8019310c = DAT_8019310c + 1;
  }
  return;
}



/* 80129188 */
/* existing catalogue symbol. loop / invokes _putchar */


void PUTCHAR_OBJ_40(void)

{
  do {
    _putchar(0x20);
  } while ((DAT_80193108 & 7) != 0);
  return;
}



/* 801291b0 */
/* existing catalogue symbol. invokes write */


void PUTCHAR_OBJ_68(void)

{
  int in_v0;
  undefined unaff_s0;
  
  if (((int)(char)(&DAT_80193079)[in_v0] & 0x97U) != 0) {
    DAT_80193108 = DAT_80193108 + 1;
  }
  if (0x1f < DAT_8019310c) {
    write(1,(void *)0x801cb650,DAT_8019310c);
    DAT_8019310c = 0;
  }
  *(undefined *)(DAT_8019310c + -0x7fe349b0) = unaff_s0;
  DAT_8019310c = DAT_8019310c + 1;
  return;
}



/* 801291e4 */
/* existing catalogue symbol. invokes write */


void PUTCHAR_OBJ_9C(void)

{
  undefined unaff_s0;
  
  if (0x1f < DAT_8019310c) {
    write(1,(void *)0x801cb650,DAT_8019310c);
    DAT_8019310c = 0;
  }
  *(undefined *)(DAT_8019310c + -0x7fe349b0) = unaff_s0;
  DAT_8019310c = DAT_8019310c + 1;
  return;
}



/* 80129244 */
/* existing catalogue symbol. invokes write */


void _putchar_flash(void)

{
  if (0 < DAT_8019310c) {
    write(1,(void *)0x801cb650,DAT_8019310c);
    DAT_8019310c = 0;
  }
  return;
}



/* 8012924c */
/* unresolved. invokes write */


void loader_entry_8012924c(undefined4 param_1,undefined4 param_2,int param_3)

{
  if (0 < param_3) {
    write(1,(void *)0x801cb650,param_3);
    DAT_8019310c = 0;
  }
  return;
}



/* 80129280 */
/* existing catalogue symbol. loop / invokes PUTCHAR_OBJ_1D4, _putchar, write */


void putchar(char param_1)

{
  if (param_1 == '\t') {
    do {
      _putchar(0x20);
    } while ((DAT_80193108 & 7) != 0);
  }
  else {
    if (param_1 == '\n') {
      _putchar(0xd);
      DAT_80193108 = 0;
      PUTCHAR_OBJ_1D4();
      return;
    }
    if (((int)(char)(&DAT_80193079)[(byte)param_1] & 0x97U) != 0) {
      DAT_80193108 = DAT_80193108 + 1;
    }
    if (0x1f < DAT_8019310c) {
      write(1,(void *)0x801cb650,DAT_8019310c);
      DAT_8019310c = 0;
    }
    *(char *)(DAT_8019310c + -0x7fe349b0) = param_1;
    DAT_8019310c = DAT_8019310c + 1;
  }
  if (0 < DAT_8019310c) {
    write(1,(void *)0x801cb650,DAT_8019310c);
    DAT_8019310c = 0;
  }
  return;
}



/* 801292c0 */
/* existing catalogue symbol. loop / invokes _putchar, write */


void PUTCHAR_OBJ_178(void)

{
  do {
    _putchar(0x20);
  } while ((DAT_80193108 & 7) != 0);
  if (0 < DAT_8019310c) {
    write(1,(void *)0x801cb650,DAT_8019310c);
    DAT_8019310c = 0;
  }
  return;
}



/* 801292e8 */
/* existing catalogue symbol. invokes write */


void PUTCHAR_OBJ_1A0(void)

{
  int in_v0;
  undefined unaff_s0;
  
  if (((int)(char)(&DAT_80193079)[in_v0] & 0x97U) != 0) {
    DAT_80193108 = DAT_80193108 + 1;
  }
  if (0x1f < DAT_8019310c) {
    write(1,(void *)0x801cb650,DAT_8019310c);
    DAT_8019310c = 0;
  }
  *(undefined *)(DAT_8019310c + -0x7fe349b0) = unaff_s0;
  DAT_8019310c = DAT_8019310c + 1;
  if (0 < DAT_8019310c) {
    write(1,(void *)0x801cb650,DAT_8019310c);
    DAT_8019310c = 0;
  }
  return;
}



/* 8012931c */
/* existing catalogue symbol. invokes write */


void PUTCHAR_OBJ_1D4(void)

{
  undefined unaff_s0;
  
  if (0x1f < DAT_8019310c) {
    write(1,(void *)0x801cb650,DAT_8019310c);
    DAT_8019310c = 0;
  }
  *(undefined *)(DAT_8019310c + -0x7fe349b0) = unaff_s0;
  DAT_8019310c = DAT_8019310c + 1;
  if (0 < DAT_8019310c) {
    write(1,(void *)0x801cb650,DAT_8019310c);
    DAT_8019310c = 0;
  }
  return;
}



/* 801293a8 */
/* existing catalogue symbol. body: long lVar1; lVar1 = (*(code *)&LAB_000000b0)(); return lVar1; */


long write(long param_1,void *param_2,long param_3)

{
  long lVar1;
  
  lVar1 = (*(code *)&LAB_000000b0)();
  return lVar1;
}



/* 801293b8 */
/* unresolved. loop */


/* Possible STRLEN.OBJ/strlen */

int loader_entry_801293b8(char *param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar2 = 0;
  if (param_1 != (char *)0x0) {
    while (iVar3 = iVar2, cVar1 = *param_1, param_1 = param_1 + 1, cVar1 != '\0') {
      iVar2 = iVar3 + 1;
    }
  }
  return iVar3;
}



/* 801293f8 */
/* existing catalogue symbol. Purpose unresolved */


u_short GetTPage(int tp,int abr,int x,int y)

{
  return (ushort)((tp & 3U) << 7) | (ushort)((abr & 3U) << 5) | (ushort)((int)(y & 0x100U) >> 4) |
         (ushort)((int)(x & 0x3ffU) >> 6) | (ushort)((y & 0x200U) << 2);
}



/* 80129438 */
/* existing catalogue symbol. body: return (ushort)(y << 6) | (ushort)(x >> 4) & 0x3f; */


u_short GetClut(int x,int y)

{
  return (ushort)(y << 6) | (ushort)(x >> 4) & 0x3f;
}



/* 80129458 */
/* existing catalogue symbol. loop / invokes EVENT_OBJ_80, EVENT_OBJ_90, printf */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int CdInit(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 4;
  do {
    iVar1 = EVENT_OBJ_90();
    if (iVar1 == 1) {
      DAT_801931b0 = EVENT_OBJ_CC;
      DAT_801931b4 = EVENT_OBJ_F4;
      DAT_80193118 = EVENT_OBJ_11C;
      DAT_8019311c = 0;
      iVar2 = EVENT_OBJ_80();
      return iVar2;
    }
    iVar2 = iVar2 + -1;
  } while (iVar2 != -1);
                    /* WARNING: Subroutine does not return */
  printf(s_CdInit__Init_failed_80122d48);
}



/* 801294d4 */
/* listing expression. visible returns 0 / body: return 0; */


undefined4 loader_return_0_801294d4(void)

{
  return 0;
}



/* 801294d8 */
/* existing catalogue symbol. body: return; */


void EVENT_OBJ_80(void)

{
  return;
}



/* 801294e8 */
/* existing catalogue symbol. visible returns 0 / invokes EVENT_OBJ_BC */


undefined4 EVENT_OBJ_90(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = loader_entry_8012ae90();
  if (iVar1 == 0) {
    loader_entry_8012ad54();
    uVar2 = EVENT_OBJ_BC();
    return uVar2;
  }
  return 0;
}



/* 80129514 */
/* existing catalogue symbol. body: return; */


void EVENT_OBJ_BC(void)

{
  return;
}



/* 80129524 */
/* existing catalogue symbol. invokes DeliverEvent / body: DeliverEvent(0xf0000003,0x20); return; */


void EVENT_OBJ_CC(void)

{
  DeliverEvent(0xf0000003,0x20);
  return;
}



/* 8012954c */
/* existing catalogue symbol. invokes DeliverEvent / body: DeliverEvent(0xf0000003,0x40); return; */


void EVENT_OBJ_F4(void)

{
  DeliverEvent(0xf0000003,0x40);
  return;
}



/* 80129574 */
/* existing catalogue symbol. invokes DeliverEvent / body: DeliverEvent(0xf0000003,0x40); return; */


void EVENT_OBJ_11C(void)

{
  DeliverEvent(0xf0000003,0x40);
  return;
}



/* 801295a8 */
/* existing catalogue symbol. body: (*(code *)&LAB_000000b0)(); return; */


void DeliverEvent(ulong param_1,ulong param_2)

{
  (*(code *)&LAB_000000b0)();
  return;
}



/* 801295b8 */
/* listing expression. body: return DAT_801931bc; */


/* Possible S_003.OBJ/CdStatus
   Possible S_004.OBJ/CdMode
   Possible S_005.OBJ/CdLastCom */

undefined loader_return_dat_801931bc_801295b8(void)

{
  return DAT_801931bc;
}



/* 801295c8 */
/* listing expression. body: return DAT_801931cc; */


/* Possible S_003.OBJ/CdStatus
   Possible S_004.OBJ/CdMode
   Possible S_005.OBJ/CdLastCom */

undefined loader_return_dat_801931cc_801295c8(void)

{
  return DAT_801931cc;
}



/* 801295d8 */
/* listing expression. body: return DAT_801931cd; */


/* Possible S_003.OBJ/CdStatus
   Possible S_004.OBJ/CdMode
   Possible S_005.OBJ/CdLastCom */

undefined loader_return_dat_801931cd_801295d8(void)

{
  return DAT_801931cd;
}



/* 801295e8 */
/* unresolved. body: return &DAT_801931c8; */


undefined1 * loader_entry_801295e8(void)

{
  return &DAT_801931c8;
}



/* 801295f4 */
/* unresolved. Purpose unresolved */


undefined4 loader_entry_801295f4(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  if (param_1 == 2) {
    loader_entry_8012ae44();
    uVar1 = 1;
  }
  else {
    iVar2 = loader_entry_8012ae90();
    uVar1 = 0;
    if ((iVar2 == 0) && (uVar1 = 1, param_1 == 1)) {
      iVar2 = loader_entry_8012ad54();
      uVar1 = 0;
      if (iVar2 == 0) {
        uVar1 = 1;
      }
    }
  }
  return uVar1;
}



/* 80129660 */
/* unresolved. body: FUN_8012ac80(); return; */


/* Possible ATOI_1.OBJ/atol
   Possible D2_001.OBJ/DsClose
   Possible D2_003.OBJ/DsShellOpen
   Possible D3_004.OBJ/DsDataSync
   Possible PADSTOP.OBJ/PadStop
   Possible SSNOFF.OBJ/SsSetNoiseOff
   Possible SSQUIT.OBJ/SsQuit
   Possible GS_106.OBJ/GsSetProjection
   Possible S_008.OBJ/CdFlush
   Possible S_012.OBJ/CdSync
   Possible S_013.OBJ/CdReady
   Possible S_024.OBJ/CdDataSync */

void loader_entry_80129660(void)

{
  loader_entry_8012ac80();
  return;
}



/* 80129680 */
/* unresolved. Purpose unresolved */


undefined4 loader_entry_80129680(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = DAT_801931b8;
  DAT_801931b8 = param_1;
  return uVar1;
}



/* 80129694 */
/* unresolved. Purpose unresolved */


undefined * loader_entry_80129694(uint param_1)

{
  undefined *puVar1;
  
  if ((param_1 & 0xff) < 0x1c) {
    puVar1 = (&PTR_s_CdlSync_801931d4)[param_1 & 0xff];
  }
  else {
    puVar1 = &DAT_80122d68;
  }
  return puVar1;
}



/* 801296c8 */
/* unresolved. Purpose unresolved */


undefined * loader_entry_801296c8(uint param_1)

{
  undefined *puVar1;
  
  if ((param_1 & 0xff) < 7) {
    puVar1 = (&PTR_s_NoIntr_80193254)[param_1 & 0xff];
  }
  else {
    puVar1 = &DAT_80122d68;
  }
  return puVar1;
}



/* 801296fc */
/* unresolved. body: FUN_8012a2a4(); return; */


/* Possible ATOI_1.OBJ/atol
   Possible D2_001.OBJ/DsClose
   Possible D2_003.OBJ/DsShellOpen
   Possible D3_004.OBJ/DsDataSync
   Possible PADSTOP.OBJ/PadStop
   Possible SSNOFF.OBJ/SsSetNoiseOff
   Possible SSQUIT.OBJ/SsQuit
   Possible GS_106.OBJ/GsSetProjection
   Possible S_008.OBJ/CdFlush
   Possible S_012.OBJ/CdSync
   Possible S_013.OBJ/CdReady
   Possible S_024.OBJ/CdDataSync */

void loader_entry_801296fc(void)

{
  loader_entry_8012a2a4();
  return;
}



/* 8012971c */
/* unresolved. body: FUN_8012a524(); return; */


/* Possible ATOI_1.OBJ/atol
   Possible D2_001.OBJ/DsClose
   Possible D2_003.OBJ/DsShellOpen
   Possible D3_004.OBJ/DsDataSync
   Possible PADSTOP.OBJ/PadStop
   Possible SSNOFF.OBJ/SsSetNoiseOff
   Possible SSQUIT.OBJ/SsQuit
   Possible GS_106.OBJ/GsSetProjection
   Possible S_008.OBJ/CdFlush
   Possible S_012.OBJ/CdSync
   Possible S_013.OBJ/CdReady
   Possible S_024.OBJ/CdDataSync */

void loader_entry_8012971c(void)

{
  loader_entry_8012a524();
  return;
}



/* 8012973c */
/* unresolved. Purpose unresolved */


undefined4 loader_entry_8012973c(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = DAT_801931b0;
  DAT_801931b0 = param_1;
  return uVar1;
}



/* 80129750 */
/* unresolved. Purpose unresolved */


undefined4 loader_entry_80129750(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = DAT_801931b4;
  DAT_801931b4 = param_1;
  return uVar1;
}



/* 80129764 */
/* unresolved. loop / visible returns 0, 1 */


undefined4 loader_entry_80129764(byte param_1,int param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = DAT_801931b0;
  iVar3 = 3;
  while( true ) {
    DAT_801931b0 = 0;
    if ((param_1 != 1) && ((DAT_801931bc & 0x10) != 0)) {
      loader_entry_8012a7ec(1,0,0,0);
    }
    if ((((param_2 == 0) || (*(int *)(&DAT_80193128 + (uint)param_1 * 4) == 0)) ||
        (iVar2 = loader_entry_8012a7ec(2,param_2,param_3,0), iVar2 == 0)) &&
       (DAT_801931b0 = uVar1, iVar2 = loader_entry_8012a7ec(param_1,param_2,param_3,0), iVar2 == 0)) break;
    iVar3 = iVar3 + -1;
    if (iVar3 == -1) {
      DAT_801931b0 = uVar1;
      return 0;
    }
  }
  return 1;
}



/* 801298a0 */
/* unresolved. loop / visible returns 0, 1 */


undefined4 loader_entry_801298a0(byte param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = DAT_801931b0;
  iVar3 = 3;
  while( true ) {
    DAT_801931b0 = 0;
    if ((param_1 != 1) && ((DAT_801931bc & 0x10) != 0)) {
      loader_entry_8012a7ec(1,0,0,0);
    }
    if ((((param_2 == 0) || (*(int *)(&DAT_80193128 + (uint)param_1 * 4) == 0)) ||
        (iVar2 = loader_entry_8012a7ec(2,param_2,0,0), iVar2 == 0)) &&
       (DAT_801931b0 = uVar1, iVar2 = loader_entry_8012a7ec(param_1,param_2,0,1), iVar2 == 0)) break;
    iVar3 = iVar3 + -1;
    if (iVar3 == -1) {
      DAT_801931b0 = uVar1;
      return 0;
    }
  }
  return 1;
}



/* 801299d4 */
/* unresolved. loop */


bool loader_entry_801299d4(byte param_1,int param_2,undefined4 param_3)

{
  undefined4 uVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  uVar1 = DAT_801931b0;
  iVar5 = 3;
  do {
    DAT_801931b0 = 0;
    if ((param_1 != 1) && ((DAT_801931bc & 0x10) != 0)) {
      loader_entry_8012a7ec(1,0,0,0);
    }
    if (((param_2 == 0) || (*(int *)(&DAT_80193128 + (uint)param_1 * 4) == 0)) ||
       (iVar3 = loader_entry_8012a7ec(2,param_2,param_3,0), iVar3 == 0)) {
      DAT_801931b0 = uVar1;
      iVar3 = loader_entry_8012a7ec(param_1,param_2,param_3,0);
      iVar4 = 0;
      if (iVar3 == 0) break;
    }
    iVar5 = iVar5 + -1;
    iVar4 = -1;
    DAT_801931b0 = uVar1;
  } while (iVar5 != -1);
  if (iVar4 == 0) {
    iVar5 = loader_entry_8012a2a4(0,param_3);
    bVar2 = iVar5 == 2;
  }
  else {
    bVar2 = false;
  }
  return bVar2;
}



/* 80129b20 */
/* existing catalogue symbol. visible returns 1 / body: FUN_8012abf8(); return 1; */


/* Possible S_020.OBJ/CdMix */

int DsMix(DslATV *vol)

{
  loader_entry_8012abf8();
  return 1;
}



/* 80129b40 */
/* existing catalogue symbol. invokes CD_getsector / body: int iVar1; iVar1 = CD_getsector(); return (uint)(iVar1 == 0); */


/* Possible D3_003.OBJ/DsGetSector2
   Possible S_021.OBJ/CdGetSector
   Possible S_022.OBJ/CdGetSector2 */

int DsGetSector(void *madr,int size)

{
  int iVar1;
  
  iVar1 = CD_getsector();
  return (uint)(iVar1 == 0);
}



/* 80129b60 */
/* unresolved. body: int iVar1; iVar1 = FUN_8012b2d8(); return iVar1 == 0; */


/* Possible D3_002.OBJ/DsGetSector
   Possible D3_003.OBJ/DsGetSector2
   Possible S_021.OBJ/CdGetSector
   Possible S_022.OBJ/CdGetSector2 */

bool loader_entry_80129b60(void)

{
  int iVar1;
  
  iVar1 = loader_entry_8012b2d8();
  return iVar1 == 0;
}



/* 80129b80 */
/* unresolved. invokes DMACallback / body: DMACallback(3,param_1); return; */


void loader_entry_80129b80(undefined4 param_1)

{
  DMACallback(3,param_1);
  return;
}



/* 80129ba4 */
/* unresolved. body: FUN_8012b070(); return; */


/* Possible ATOI_1.OBJ/atol
   Possible D2_001.OBJ/DsClose
   Possible D2_003.OBJ/DsShellOpen
   Possible D3_004.OBJ/DsDataSync
   Possible PADSTOP.OBJ/PadStop
   Possible SSNOFF.OBJ/SsSetNoiseOff
   Possible SSQUIT.OBJ/SsQuit
   Possible GS_106.OBJ/GsSetProjection
   Possible S_008.OBJ/CdFlush
   Possible S_012.OBJ/CdSync
   Possible S_013.OBJ/CdReady
   Possible S_024.OBJ/CdDataSync */

void loader_entry_80129ba4(void)

{
  loader_entry_8012b070();
  return;
}



/* 80129bc4 */
/* unresolved. Purpose unresolved */


void loader_entry_80129bc4(int param_1,char *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = (param_1 + 0x96) / 0x4b;
  iVar2 = (param_1 + 0x96) % 0x4b;
  iVar1 = iVar3 / 0x3c;
  iVar3 = iVar3 % 0x3c;
  param_2[2] = (char)iVar2 + (char)(iVar2 / 10) * '\x06';
  param_2[1] = (char)iVar3 + (char)(iVar3 / 10) * '\x06';
  *param_2 = (char)iVar1 + (char)(iVar1 / 10) * '\x06';
  return;
}



/* 80129cc8 */
/* existing catalogue symbol. Purpose unresolved */


/* Possible SYS.OBJ/CdPosToInt */

int DsPosToInt(DslLOC *p)

{
  return (((uint)(p->minute >> 4) * 10 + (p->minute & 0xf)) * 0x3c +
         (uint)(p->second >> 4) * 10 + (p->second & 0xf)) * 0x4b +
         (uint)(p->sector >> 4) * 10 + (p->sector & 0xf) + -0x96;
}



/* 80129d48 */
/* unresolved. switch dispatch / loop / invokes printf, puts */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 loader_entry_80129d48(void)

{
  byte bVar1;
  undefined4 uVar2;
  byte *pbVar3;
  byte *pbVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  byte local_20;
  byte local_18 [8];
  
  *DAT_80193474 = 1;
  local_20 = *DAT_80193480 & 7;
  uVar7 = 0;
  if (local_20 == 0) {
    uVar2 = 0;
  }
  else {
    while (iVar5 = 0, local_20 != (*DAT_80193480 & 7)) {
      local_20 = *DAT_80193480 & 7;
    }
    do {
      pbVar3 = local_18 + iVar5;
      iVar6 = iVar5;
      if ((*DAT_80193474 & 0x20) == 0) break;
      iVar5 = iVar5 + 1;
      *pbVar3 = *DAT_80193478;
      iVar6 = iVar5;
    } while (iVar5 < 8);
    for (; iVar5 < 8; iVar5 = iVar5 + 1) {
      local_18[iVar5] = 0;
    }
    *DAT_80193474 = 1;
    *DAT_80193480 = 7;
    *DAT_8019347c = 7;
    if ((local_20 != 3) || (*(int *)(&DAT_80193374 + (uint)DAT_801931cd * 4) != 0)) {
      if (((_DAT_801931bc & 0x10) == 0) && ((local_18[0] & 0x10) != 0)) {
        DAT_801931c4 = DAT_801931c4 + 1;
      }
      _DAT_801931bc = (uint)local_18[0];
      DAT_801931c0 = (uint)local_18[1];
      uVar7 = _DAT_801931bc & 0x1d;
    }
    if ((local_20 == 5) && (0 < DAT_801931b8)) {
                    /* WARNING: Subroutine does not return */
      printf(s_DiskError__80122ee0);
    }
    switch(local_20) {
    case 1:
      if ((uVar7 != 0) && (iVar6 == 1)) {
        uVar7 = 0;
      }
      DAT_8019348d = 1;
      if (uVar7 != 0) {
        DAT_8019348d = 5;
      }
      pbVar3 = &DAT_801cb678;
      pbVar4 = local_18;
      iVar5 = 7;
      do {
        bVar1 = *pbVar4;
        pbVar4 = pbVar4 + 1;
        iVar5 = iVar5 + -1;
        *pbVar3 = bVar1;
        pbVar3 = pbVar3 + 1;
      } while (iVar5 != -1);
      *DAT_80193474 = 0;
      uVar2 = 4;
      *DAT_80193480 = 0;
      break;
    case 2:
      DAT_8019348c = 2;
      if (uVar7 != 0) {
        DAT_8019348c = 5;
      }
      pbVar3 = &DAT_801cb670;
      pbVar4 = local_18;
      iVar5 = 7;
      do {
        bVar1 = *pbVar4;
        pbVar4 = pbVar4 + 1;
        iVar5 = iVar5 + -1;
        *pbVar3 = bVar1;
        pbVar3 = pbVar3 + 1;
      } while (iVar5 != -1);
      uVar2 = 2;
      break;
    case 3:
      if (uVar7 == 0) {
        if (*(int *)(&DAT_80193274 + (uint)DAT_801931cd * 4) == 0) {
          DAT_8019348c = 2;
          pbVar3 = &DAT_801cb670;
          pbVar4 = local_18;
          iVar5 = 7;
          do {
            bVar1 = *pbVar4;
            pbVar4 = pbVar4 + 1;
            iVar5 = iVar5 + -1;
            *pbVar3 = bVar1;
            pbVar3 = pbVar3 + 1;
          } while (iVar5 != -1);
          uVar2 = 2;
        }
        else {
          DAT_8019348c = 3;
          pbVar3 = &DAT_801cb670;
          pbVar4 = local_18;
          iVar5 = 7;
          do {
            bVar1 = *pbVar4;
            pbVar4 = pbVar4 + 1;
            iVar5 = iVar5 + -1;
            *pbVar3 = bVar1;
            pbVar3 = pbVar3 + 1;
          } while (iVar5 != -1);
          uVar2 = 1;
        }
      }
      else {
        DAT_8019348c = 5;
        pbVar3 = &DAT_801cb670;
        pbVar4 = local_18;
        iVar5 = 7;
        do {
          bVar1 = *pbVar4;
          pbVar4 = pbVar4 + 1;
          iVar5 = iVar5 + -1;
          *pbVar3 = bVar1;
          pbVar3 = pbVar3 + 1;
        } while (iVar5 != -1);
        uVar2 = 2;
      }
      break;
    case 4:
      pbVar3 = &DAT_801cb680;
      DAT_8019348e = 4;
      pbVar4 = local_18;
      DAT_8019348d = 4;
      iVar5 = 7;
      do {
        bVar1 = *pbVar4;
        pbVar4 = pbVar4 + 1;
        iVar5 = iVar5 + -1;
        *pbVar3 = bVar1;
        pbVar3 = pbVar3 + 1;
      } while (iVar5 != -1);
      pbVar3 = &DAT_801cb678;
      pbVar4 = local_18;
      iVar5 = 7;
      do {
        bVar1 = *pbVar4;
        pbVar4 = pbVar4 + 1;
        iVar5 = iVar5 + -1;
        *pbVar3 = bVar1;
        pbVar3 = pbVar3 + 1;
      } while (iVar5 != -1);
      uVar2 = 4;
      break;
    case 5:
      pbVar3 = &DAT_801cb670;
      DAT_8019348d = 5;
      pbVar4 = local_18;
      DAT_8019348c = 5;
      iVar5 = 7;
      do {
        bVar1 = *pbVar4;
        pbVar4 = pbVar4 + 1;
        iVar5 = iVar5 + -1;
        *pbVar3 = bVar1;
        pbVar3 = pbVar3 + 1;
      } while (iVar5 != -1);
      pbVar3 = &DAT_801cb678;
      pbVar4 = local_18;
      iVar5 = 7;
      do {
        bVar1 = *pbVar4;
        pbVar4 = pbVar4 + 1;
        iVar5 = iVar5 + -1;
        *pbVar3 = bVar1;
        pbVar3 = pbVar3 + 1;
      } while (iVar5 != -1);
      uVar2 = 6;
      break;
    default:
      puts(s_CDROM__unknown_intr_80122f08);
                    /* WARNING: Subroutine does not return */
      printf(s___d__80122f1c,(uint)local_20);
    }
  }
  return uVar2;
}



/* 80129f2c */
/* unresolved. switch dispatch / loop / invokes printf, puts */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 loader_entry_80129f2c(void)

{
  undefined uVar1;
  undefined4 uVar2;
  int iVar3;
  undefined *puVar4;
  undefined *puVar5;
  int unaff_s0;
  int unaff_s1;
  byte param_5;
  
  if (DAT_801931b8 < 1) {
    switch(param_5) {
    case 1:
      if ((unaff_s1 != 0) && (unaff_s0 == 1)) {
        unaff_s1 = 0;
      }
      DAT_8019348d = 1;
      if (unaff_s1 != 0) {
        DAT_8019348d = 5;
      }
      puVar4 = &DAT_801cb678;
      puVar5 = &stack0x00000018;
      iVar3 = 7;
      do {
        uVar1 = *puVar5;
        puVar5 = puVar5 + 1;
        iVar3 = iVar3 + -1;
        *puVar4 = uVar1;
        puVar4 = puVar4 + 1;
      } while (iVar3 != -1);
      *DAT_80193474 = 0;
      uVar2 = 4;
      *DAT_80193480 = 0;
      break;
    case 2:
      DAT_8019348c = 2;
      if (unaff_s1 != 0) {
        DAT_8019348c = 5;
      }
      puVar4 = &DAT_801cb670;
      puVar5 = &stack0x00000018;
      iVar3 = 7;
      do {
        uVar1 = *puVar5;
        puVar5 = puVar5 + 1;
        iVar3 = iVar3 + -1;
        *puVar4 = uVar1;
        puVar4 = puVar4 + 1;
      } while (iVar3 != -1);
      uVar2 = 2;
      break;
    case 3:
      if (unaff_s1 == 0) {
        if (*(int *)(&DAT_80193274 + (uint)DAT_801931cd * 4) == 0) {
          DAT_8019348c = 2;
          puVar4 = &DAT_801cb670;
          puVar5 = &stack0x00000018;
          iVar3 = 7;
          do {
            uVar1 = *puVar5;
            puVar5 = puVar5 + 1;
            iVar3 = iVar3 + -1;
            *puVar4 = uVar1;
            puVar4 = puVar4 + 1;
          } while (iVar3 != -1);
          uVar2 = 2;
        }
        else {
          DAT_8019348c = 3;
          puVar4 = &DAT_801cb670;
          puVar5 = &stack0x00000018;
          iVar3 = 7;
          do {
            uVar1 = *puVar5;
            puVar5 = puVar5 + 1;
            iVar3 = iVar3 + -1;
            *puVar4 = uVar1;
            puVar4 = puVar4 + 1;
          } while (iVar3 != -1);
          uVar2 = 1;
        }
      }
      else {
        DAT_8019348c = 5;
        puVar4 = &DAT_801cb670;
        puVar5 = &stack0x00000018;
        iVar3 = 7;
        do {
          uVar1 = *puVar5;
          puVar5 = puVar5 + 1;
          iVar3 = iVar3 + -1;
          *puVar4 = uVar1;
          puVar4 = puVar4 + 1;
        } while (iVar3 != -1);
        uVar2 = 2;
      }
      break;
    case 4:
      puVar4 = &DAT_801cb680;
      DAT_8019348e = 4;
      puVar5 = &stack0x00000018;
      DAT_8019348d = 4;
      iVar3 = 7;
      do {
        uVar1 = *puVar5;
        puVar5 = puVar5 + 1;
        iVar3 = iVar3 + -1;
        *puVar4 = uVar1;
        puVar4 = puVar4 + 1;
      } while (iVar3 != -1);
      puVar4 = &DAT_801cb678;
      puVar5 = &stack0x00000018;
      iVar3 = 7;
      do {
        uVar1 = *puVar5;
        puVar5 = puVar5 + 1;
        iVar3 = iVar3 + -1;
        *puVar4 = uVar1;
        puVar4 = puVar4 + 1;
      } while (iVar3 != -1);
      uVar2 = 4;
      break;
    case 5:
      puVar4 = &DAT_801cb670;
      DAT_8019348d = 5;
      puVar5 = &stack0x00000018;
      DAT_8019348c = 5;
      iVar3 = 7;
      do {
        uVar1 = *puVar5;
        puVar5 = puVar5 + 1;
        iVar3 = iVar3 + -1;
        *puVar4 = uVar1;
        puVar4 = puVar4 + 1;
      } while (iVar3 != -1);
      puVar4 = &DAT_801cb678;
      puVar5 = &stack0x00000018;
      iVar3 = 7;
      do {
        uVar1 = *puVar5;
        puVar5 = puVar5 + 1;
        iVar3 = iVar3 + -1;
        *puVar4 = uVar1;
        puVar4 = puVar4 + 1;
      } while (iVar3 != -1);
      uVar2 = 6;
      break;
    default:
      puts(s_CDROM__unknown_intr_80122f08);
                    /* WARNING: Subroutine does not return */
      printf(s___d__80122f1c,(uint)param_5);
    }
    return uVar2;
  }
                    /* WARNING: Subroutine does not return */
  printf(s_com__s_code___02x__02x__80122eec,(&PTR_s_CdlSync_801931d4)[DAT_801931cd],_DAT_801931bc,
         DAT_801931c0);
}



/* 8012a28c */
/* listing expression. visible returns 0 / body: return 0; */


undefined4 loader_return_0_8012a28c(void)

{
  return 0;
}



/* 8012a2a4 */
/* unresolved. loop / indirect call expression / visible returns 0 / invokes CheckCallback, VSync, printf, puts */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

byte loader_entry_8012a2a4(int param_1,undefined *param_2)

{
  byte bVar1;
  undefined uVar2;
  bool bVar3;
  int iVar4;
  uint uVar5;
  undefined *puVar6;
  
  _DAT_801cb688 = VSync(-1);
  _DAT_801cb688 = _DAT_801cb688 + 0x3c0;
  _DAT_801cb68c = 0;
  _DAT_801cb690 = s_CD_sync_80122f3c;
  while( true ) {
    iVar4 = VSync(-1);
    if ((_DAT_801cb688 < iVar4) ||
       (iVar4 = _DAT_801cb68c + 1, bVar3 = 0x3c0000 < _DAT_801cb68c, _DAT_801cb68c = iVar4, bVar3))
    {
      puts(s_CD_timeout__80122eb4);
                    /* WARNING: Subroutine does not return */
      printf(s__s___s__Sync__s__Ready__s_80122ec4,_DAT_801cb690,
             (&PTR_s_CdlSync_801931d4)[DAT_801931cd],(&PTR_s_NoIntr_80193254)[DAT_8019348c],
             (&PTR_s_NoIntr_80193254)[DAT_8019348d]);
    }
    iVar4 = CheckCallback();
    if (iVar4 != 0) {
      bVar1 = *DAT_80193474;
      while( true ) {
        uVar5 = loader_entry_80129d48();
        if (uVar5 == 0) break;
        if (((uVar5 & 4) != 0) && (DAT_801931b4 != (code *)0x0)) {
          (*DAT_801931b4)(DAT_8019348d,&DAT_801cb678);
        }
        if (((uVar5 & 2) != 0) && (DAT_801931b0 != (code *)0x0)) {
          (*DAT_801931b0)(DAT_8019348c,&DAT_801cb670);
        }
      }
      *DAT_80193474 = bVar1 & 3;
    }
    bVar1 = DAT_8019348c;
    if ((DAT_8019348c == 2) || (DAT_8019348c == 5)) break;
    if (param_1 != 0) {
      return 0;
    }
  }
  DAT_8019348c = 2;
  puVar6 = &DAT_801cb670;
  iVar4 = 7;
  if (param_2 == (undefined *)0x0) {
    DAT_8019348c = 2;
    return bVar1;
  }
  do {
    uVar2 = *puVar6;
    puVar6 = puVar6 + 1;
    iVar4 = iVar4 + -1;
    *param_2 = uVar2;
    param_2 = param_2 + 1;
  } while (iVar4 != -1);
  return bVar1;
}



/* 8012a3c8 */
/* unresolved. loop / indirect call expression / visible returns 0xffffffff, 0 / invokes CheckCallback, VSync, printf, puts */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint loader_entry_8012a3c8(void)

{
  byte bVar1;
  undefined uVar2;
  bool bVar3;
  int iVar4;
  uint uVar5;
  undefined *puVar6;
  byte *unaff_s2;
  uint unaff_s3;
  int unaff_s4;
  undefined *unaff_s5;
  int unaff_s6;
  undefined *unaff_s7;
  int unaff_s8;
  
  loader_entry_8012ac80();
  iVar4 = -1;
  while( true ) {
    if (iVar4 != 0) {
      return 0xffffffff;
    }
    iVar4 = CheckCallback();
    if (iVar4 != 0) {
      bVar1 = *DAT_80193474;
      while( true ) {
        uVar5 = loader_entry_80129d48();
        if (uVar5 == 0) break;
        if (((uVar5 & 4) != 0) && (DAT_801931b4 != (code *)0x0)) {
          (*DAT_801931b4)(*unaff_s5,&DAT_801cb678);
        }
        if (((uVar5 & 2) != 0) && (DAT_801931b0 != (code *)0x0)) {
          (*DAT_801931b0)(*unaff_s2,&DAT_801cb670);
        }
      }
      *DAT_80193474 = bVar1 & 3;
    }
    uVar5 = (uint)*unaff_s2;
    if ((uVar5 == unaff_s3) || (uVar5 == 5)) {
      *unaff_s2 = (byte)unaff_s3;
      puVar6 = &DAT_801cb670;
      iVar4 = 7;
      if (unaff_s7 == (undefined *)0x0) {
        return uVar5;
      }
      do {
        uVar2 = *puVar6;
        puVar6 = puVar6 + 1;
        iVar4 = iVar4 + -1;
        *unaff_s7 = uVar2;
        unaff_s7 = unaff_s7 + 1;
      } while (iVar4 != -1);
      return uVar5;
    }
    if (unaff_s6 != 0) {
      return 0;
    }
    iVar4 = VSync(-1);
    if ((_DAT_801cb688 < iVar4) ||
       (iVar4 = _DAT_801cb68c + 1, bVar3 = 0x3c0000 < _DAT_801cb68c, _DAT_801cb68c = iVar4, bVar3))
    break;
    iVar4 = 0;
  }
  puts(s_CD_timeout__80122eb4);
                    /* WARNING: Subroutine does not return */
  printf(s__s___s__Sync__s__Ready__s_80122ec4,_DAT_801cb690,
         *(undefined4 *)((uint)DAT_801931cd * 4 + unaff_s8),
         *(undefined4 *)((uint)*unaff_s2 * 4 + unaff_s4));
}



/* 8012a524 */
/* unresolved. loop / indirect call expression / visible returns 0 / invokes CheckCallback, VSync, printf, puts */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

byte loader_entry_8012a524(int param_1,undefined *param_2)

{
  byte bVar1;
  undefined uVar2;
  bool bVar3;
  byte bVar4;
  int iVar5;
  uint uVar6;
  undefined *puVar7;
  
  _DAT_801cb688 = VSync(-1);
  _DAT_801cb688 = _DAT_801cb688 + 0x3c0;
  _DAT_801cb68c = 0;
  _DAT_801cb690 = s_CD_ready_80122f44;
  while( true ) {
    iVar5 = VSync(-1);
    if ((_DAT_801cb688 < iVar5) ||
       (iVar5 = _DAT_801cb68c + 1, bVar3 = 0x3c0000 < _DAT_801cb68c, _DAT_801cb68c = iVar5, bVar3))
    {
      puts(s_CD_timeout__80122eb4);
                    /* WARNING: Subroutine does not return */
      printf(s__s___s__Sync__s__Ready__s_80122ec4,_DAT_801cb690,
             (&PTR_s_CdlSync_801931d4)[DAT_801931cd],(&PTR_s_NoIntr_80193254)[DAT_8019348c],
             (&PTR_s_NoIntr_80193254)[DAT_8019348d]);
    }
    iVar5 = CheckCallback();
    if (iVar5 != 0) {
      bVar1 = *DAT_80193474;
      while( true ) {
        uVar6 = loader_entry_80129d48();
        if (uVar6 == 0) break;
        if (((uVar6 & 4) != 0) && (DAT_801931b4 != (code *)0x0)) {
          (*DAT_801931b4)(DAT_8019348d,&DAT_801cb678);
        }
        if (((uVar6 & 2) != 0) && (DAT_801931b0 != (code *)0x0)) {
          (*DAT_801931b0)(DAT_8019348c,&DAT_801cb670);
        }
      }
      *DAT_80193474 = bVar1 & 3;
    }
    bVar4 = DAT_8019348e;
    bVar1 = DAT_8019348d;
    if (DAT_8019348e != 0) break;
    if (DAT_8019348d != 0) {
      DAT_8019348d = 0;
      puVar7 = &DAT_801cb678;
      iVar5 = 7;
      if (param_2 == (undefined *)0x0) {
        DAT_8019348d = 0;
        return bVar1;
      }
      do {
        uVar2 = *puVar7;
        puVar7 = puVar7 + 1;
        iVar5 = iVar5 + -1;
        *param_2 = uVar2;
        param_2 = param_2 + 1;
      } while (iVar5 != -1);
      return bVar1;
    }
    if (param_1 != 0) {
      return 0;
    }
  }
  DAT_8019348e = 0;
  puVar7 = &DAT_801cb680;
  if (param_2 == (undefined *)0x0) {
    DAT_8019348e = 0;
    return bVar4;
  }
  iVar5 = 7;
  do {
    uVar2 = *puVar7;
    puVar7 = puVar7 + 1;
    iVar5 = iVar5 + -1;
    *param_2 = uVar2;
    param_2 = param_2 + 1;
  } while (iVar5 != -1);
  return bVar4;
}



/* 8012a648 */
/* unresolved. loop / indirect call expression / visible returns 0xffffffff, 0 / invokes CheckCallback, VSync, printf, puts */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint loader_entry_8012a648(void)

{
  byte bVar1;
  undefined uVar2;
  bool bVar3;
  int iVar4;
  uint uVar5;
  undefined *puVar6;
  byte *unaff_s2;
  undefined *unaff_s3;
  byte *unaff_s4;
  int unaff_s5;
  undefined *unaff_s6;
  int unaff_s7;
  int unaff_s8;
  
  loader_entry_8012ac80();
  iVar4 = -1;
  while( true ) {
    if (iVar4 != 0) {
      return 0xffffffff;
    }
    iVar4 = CheckCallback();
    if (iVar4 != 0) {
      bVar1 = *DAT_80193474;
      while( true ) {
        uVar5 = loader_entry_80129d48();
        if (uVar5 == 0) break;
        if (((uVar5 & 4) != 0) && (DAT_801931b4 != (code *)0x0)) {
          (*DAT_801931b4)(*unaff_s6,&DAT_801cb678);
        }
        if (((uVar5 & 2) != 0) && (DAT_801931b0 != (code *)0x0)) {
          (*DAT_801931b0)(*unaff_s2,&DAT_801cb670);
        }
      }
      *DAT_80193474 = bVar1 & 3;
    }
    uVar5 = (uint)*unaff_s4;
    if (uVar5 != 0) {
      unaff_s2[2] = 0;
      puVar6 = &DAT_801cb680;
      if (unaff_s3 == (undefined *)0x0) {
        return uVar5;
      }
      iVar4 = 7;
      do {
        uVar2 = *puVar6;
        puVar6 = puVar6 + 1;
        iVar4 = iVar4 + -1;
        *unaff_s3 = uVar2;
        unaff_s3 = unaff_s3 + 1;
      } while (iVar4 != -1);
      return uVar5;
    }
    uVar5 = (uint)unaff_s4[-1];
    if (uVar5 != 0) {
      unaff_s2[1] = 0;
      puVar6 = &DAT_801cb678;
      iVar4 = 7;
      if (unaff_s3 == (undefined *)0x0) {
        return uVar5;
      }
      do {
        uVar2 = *puVar6;
        puVar6 = puVar6 + 1;
        iVar4 = iVar4 + -1;
        *unaff_s3 = uVar2;
        unaff_s3 = unaff_s3 + 1;
      } while (iVar4 != -1);
      return uVar5;
    }
    if (unaff_s7 != 0) break;
    iVar4 = VSync(-1);
    if ((_DAT_801cb688 < iVar4) ||
       (iVar4 = _DAT_801cb68c + 1, bVar3 = 0x3c0000 < _DAT_801cb68c, _DAT_801cb68c = iVar4, bVar3))
    {
      puts(s_CD_timeout__80122eb4);
                    /* WARNING: Subroutine does not return */
      printf(s__s___s__Sync__s__Ready__s_80122ec4,_DAT_801cb690,
             *(undefined4 *)((uint)DAT_801931cd * 4 + unaff_s8),
             *(undefined4 *)((uint)*unaff_s2 * 4 + unaff_s5));
    }
    iVar4 = 0;
  }
  return 0;
}



/* 8012a7ec */
/* unresolved. loop / indirect call expression / invokes CheckCallback, VSync, printf, puts */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 loader_entry_8012a7ec(byte param_1,undefined *param_2,undefined *param_3,int param_4)

{
  byte bVar1;
  undefined uVar2;
  bool bVar3;
  undefined4 uVar4;
  undefined *puVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  
  if (1 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
    printf(s__s____80122f50,(&PTR_s_CdlSync_801931d4)[param_1]);
  }
  if ((*(int *)(&DAT_801933f4 + (uint)param_1 * 4) == 0) || (param_2 != (undefined *)0x0)) {
    loader_entry_8012a2a4(0,0);
    if (param_1 == 2) {
      iVar7 = 0;
      puVar5 = param_2;
      do {
        (&DAT_801931c8)[iVar7] = *puVar5;
        iVar7 = iVar7 + 1;
        puVar5 = param_2 + iVar7;
      } while (iVar7 < 4);
    }
    if (param_1 == 0xe) {
      DAT_801931cc = *param_2;
    }
    iVar7 = (uint)param_1 * 4;
    DAT_8019348c = 0;
    if (*(int *)(&DAT_801932f4 + iVar7) != 0) {
      DAT_8019348d = 0;
    }
    *DAT_80193474 = 0;
    iVar8 = 0;
    puVar5 = param_2;
    if (0 < *(int *)(&DAT_801933f4 + iVar7)) {
      do {
        *DAT_8019347c = *puVar5;
        iVar8 = iVar8 + 1;
        puVar5 = param_2 + iVar8;
      } while (iVar8 < *(int *)(&DAT_801933f4 + iVar7));
    }
    DAT_801931cd = param_1;
    *DAT_80193478 = param_1;
    uVar4 = 0;
    if (param_4 == 0) {
      _DAT_801cb688 = VSync(-1);
      _DAT_801cb688 = _DAT_801cb688 + 0x3c0;
      _DAT_801cb68c = 0;
      _DAT_801cb690 = s_CD_cw_80122f68;
      while (DAT_8019348c == 0) {
        iVar7 = VSync(-1);
        if ((_DAT_801cb688 < iVar7) ||
           (iVar7 = _DAT_801cb68c + 1, bVar3 = 0x3c0000 < _DAT_801cb68c, _DAT_801cb68c = iVar7,
           bVar3)) {
          puts(s_CD_timeout__80122eb4);
                    /* WARNING: Subroutine does not return */
          printf(s__s___s__Sync__s__Ready__s_80122ec4,_DAT_801cb690,
                 (&PTR_s_CdlSync_801931d4)[DAT_801931cd],(&PTR_s_NoIntr_80193254)[DAT_8019348c],
                 (&PTR_s_NoIntr_80193254)[DAT_8019348d]);
        }
        iVar7 = CheckCallback();
        if (iVar7 != 0) {
          bVar1 = *DAT_80193474;
          while( true ) {
            uVar6 = loader_entry_80129d48();
            if (uVar6 == 0) break;
            if (((uVar6 & 4) != 0) && (DAT_801931b4 != (code *)0x0)) {
              (*DAT_801931b4)(DAT_8019348d,&DAT_801cb678);
            }
            if (((uVar6 & 2) != 0) && (DAT_801931b0 != (code *)0x0)) {
              (*DAT_801931b0)(DAT_8019348c,&DAT_801cb670);
            }
          }
          *DAT_80193474 = bVar1 & 3;
        }
      }
      puVar5 = &DAT_801cb670;
      iVar7 = 7;
      if (param_3 != (undefined *)0x0) {
        do {
          uVar2 = *puVar5;
          puVar5 = puVar5 + 1;
          iVar7 = iVar7 + -1;
          *param_3 = uVar2;
          param_3 = param_3 + 1;
        } while (iVar7 != -1);
      }
      uVar4 = 0;
      if (DAT_8019348c == 5) {
        uVar4 = 0xffffffff;
      }
    }
  }
  else {
    uVar4 = 0xfffffffe;
    if (0 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
      printf(s__s__no_param_80122f58,(&PTR_s_CdlSync_801931d4)[param_1]);
    }
  }
  return uVar4;
}



/* 8012a7f4 */
/* unresolved. loop / indirect call expression / invokes CheckCallback, VSync, printf, puts */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 loader_entry_8012a7f4(byte param_1,undefined *param_2,undefined *param_3,int param_4)

{
  byte bVar1;
  undefined uVar2;
  bool bVar3;
  int in_v0;
  undefined4 uVar4;
  undefined *puVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  
  if (1 < in_v0) {
                    /* WARNING: Subroutine does not return */
    printf(s__s____80122f50,(&PTR_s_CdlSync_801931d4)[param_1]);
  }
  if ((*(int *)(&DAT_801933f4 + (uint)param_1 * 4) == 0) || (param_2 != (undefined *)0x0)) {
    loader_entry_8012a2a4(0,0);
    if (param_1 == 2) {
      iVar7 = 0;
      puVar5 = param_2;
      do {
        (&DAT_801931c8)[iVar7] = *puVar5;
        iVar7 = iVar7 + 1;
        puVar5 = param_2 + iVar7;
      } while (iVar7 < 4);
    }
    if (param_1 == 0xe) {
      DAT_801931cc = *param_2;
    }
    iVar7 = (uint)param_1 * 4;
    DAT_8019348c = 0;
    if (*(int *)(&DAT_801932f4 + iVar7) != 0) {
      DAT_8019348d = 0;
    }
    *DAT_80193474 = 0;
    iVar8 = 0;
    puVar5 = param_2;
    if (0 < *(int *)(&DAT_801933f4 + iVar7)) {
      do {
        *DAT_8019347c = *puVar5;
        iVar8 = iVar8 + 1;
        puVar5 = param_2 + iVar8;
      } while (iVar8 < *(int *)(&DAT_801933f4 + iVar7));
    }
    DAT_801931cd = param_1;
    *DAT_80193478 = param_1;
    uVar4 = 0;
    if (param_4 == 0) {
      _DAT_801cb688 = VSync(-1);
      _DAT_801cb688 = _DAT_801cb688 + 0x3c0;
      _DAT_801cb68c = 0;
      _DAT_801cb690 = s_CD_cw_80122f68;
      while (DAT_8019348c == 0) {
        iVar7 = VSync(-1);
        if ((_DAT_801cb688 < iVar7) ||
           (iVar7 = _DAT_801cb68c + 1, bVar3 = 0x3c0000 < _DAT_801cb68c, _DAT_801cb68c = iVar7,
           bVar3)) {
          puts(s_CD_timeout__80122eb4);
                    /* WARNING: Subroutine does not return */
          printf(s__s___s__Sync__s__Ready__s_80122ec4,_DAT_801cb690,
                 (&PTR_s_CdlSync_801931d4)[DAT_801931cd],(&PTR_s_NoIntr_80193254)[DAT_8019348c],
                 (&PTR_s_NoIntr_80193254)[DAT_8019348d]);
        }
        iVar7 = CheckCallback();
        if (iVar7 != 0) {
          bVar1 = *DAT_80193474;
          while( true ) {
            uVar6 = loader_entry_80129d48();
            if (uVar6 == 0) break;
            if (((uVar6 & 4) != 0) && (DAT_801931b4 != (code *)0x0)) {
              (*DAT_801931b4)(DAT_8019348d,&DAT_801cb678);
            }
            if (((uVar6 & 2) != 0) && (DAT_801931b0 != (code *)0x0)) {
              (*DAT_801931b0)(DAT_8019348c,&DAT_801cb670);
            }
          }
          *DAT_80193474 = bVar1 & 3;
        }
      }
      puVar5 = &DAT_801cb670;
      iVar7 = 7;
      if (param_3 != (undefined *)0x0) {
        do {
          uVar2 = *puVar5;
          puVar5 = puVar5 + 1;
          iVar7 = iVar7 + -1;
          *param_3 = uVar2;
          param_3 = param_3 + 1;
        } while (iVar7 != -1);
      }
      uVar4 = 0;
      if (DAT_8019348c == 5) {
        uVar4 = 0xffffffff;
      }
    }
  }
  else {
    uVar4 = 0xfffffffe;
    if (0 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
      printf(s__s__no_param_80122f58,(&PTR_s_CdlSync_801931d4)[param_1]);
    }
  }
  return uVar4;
}



/* 8012a8a4 */
/* listing expression. visible returns 0xfffffffe / body: return 0xfffffffe; */


undefined4 loader_return_0xfffffffe_8012a8a4(void)

{
  return 0xfffffffe;
}



/* 8012a8ac */
/* unresolved. loop / indirect call expression / invokes CheckCallback, VSync, printf, puts */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 loader_entry_8012a8ac(undefined4 param_1)

{
  byte bVar1;
  undefined uVar2;
  bool bVar3;
  undefined *puVar4;
  undefined4 uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  undefined *unaff_s0;
  byte unaff_s1;
  int unaff_s2;
  undefined *unaff_s6;
  
  loader_entry_8012a2a4(param_1,0);
  if (unaff_s1 == 2) {
    iVar7 = 0;
    puVar4 = unaff_s0;
    do {
      (&DAT_801931c8)[iVar7] = *puVar4;
      iVar7 = iVar7 + 1;
      puVar4 = unaff_s0 + iVar7;
    } while (iVar7 < 4);
  }
  if (unaff_s1 == 0xe) {
    DAT_801931cc = *unaff_s0;
  }
  iVar7 = (uint)unaff_s1 * 4;
  DAT_8019348c = 0;
  if (*(int *)(&DAT_801932f4 + iVar7) != 0) {
    DAT_8019348d = 0;
  }
  *DAT_80193474 = 0;
  iVar8 = 0;
  puVar4 = unaff_s0;
  if (0 < *(int *)(&DAT_801933f4 + iVar7)) {
    do {
      *DAT_8019347c = *puVar4;
      iVar8 = iVar8 + 1;
      puVar4 = unaff_s0 + iVar8;
    } while (iVar8 < *(int *)(&DAT_801933f4 + iVar7));
  }
  DAT_801931cd = unaff_s1;
  *DAT_80193478 = unaff_s1;
  uVar5 = 0;
  if (unaff_s2 == 0) {
    _DAT_801cb688 = VSync(-1);
    _DAT_801cb688 = _DAT_801cb688 + 0x3c0;
    _DAT_801cb68c = 0;
    _DAT_801cb690 = s_CD_cw_80122f68;
    while (DAT_8019348c == 0) {
      iVar7 = VSync(-1);
      if ((_DAT_801cb688 < iVar7) ||
         (iVar7 = _DAT_801cb68c + 1, bVar3 = 0x3c0000 < _DAT_801cb68c, _DAT_801cb68c = iVar7, bVar3)
         ) {
        puts(s_CD_timeout__80122eb4);
                    /* WARNING: Subroutine does not return */
        printf(s__s___s__Sync__s__Ready__s_80122ec4,_DAT_801cb690,
               (&PTR_s_CdlSync_801931d4)[DAT_801931cd],(&PTR_s_NoIntr_80193254)[DAT_8019348c]);
      }
      iVar7 = CheckCallback();
      if (iVar7 != 0) {
        bVar1 = *DAT_80193474;
        while( true ) {
          uVar6 = loader_entry_80129d48();
          if (uVar6 == 0) break;
          if (((uVar6 & 4) != 0) && (DAT_801931b4 != (code *)0x0)) {
            (*DAT_801931b4)(DAT_8019348d,&DAT_801cb678);
          }
          if (((uVar6 & 2) != 0) && (DAT_801931b0 != (code *)0x0)) {
            (*DAT_801931b0)(DAT_8019348c,&DAT_801cb670);
          }
        }
        *DAT_80193474 = bVar1 & 3;
      }
    }
    puVar4 = &DAT_801cb670;
    iVar7 = 7;
    if (unaff_s6 != (undefined *)0x0) {
      do {
        uVar2 = *puVar4;
        puVar4 = puVar4 + 1;
        iVar7 = iVar7 + -1;
        *unaff_s6 = uVar2;
        unaff_s6 = unaff_s6 + 1;
      } while (iVar7 != -1);
    }
    uVar5 = 0;
    if (DAT_8019348c == 5) {
      uVar5 = 0xffffffff;
    }
  }
  return uVar5;
}



/* 8012aaa4 */
/* unresolved. loop / indirect call expression / visible returns 0xffffffff / invokes CheckCallback, VSync, printf, puts */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 loader_entry_8012aaa4(void)

{
  byte bVar1;
  undefined uVar2;
  bool bVar3;
  int iVar4;
  uint uVar5;
  undefined4 uVar6;
  undefined *puVar7;
  byte *unaff_s2;
  int unaff_s3;
  undefined *unaff_s4;
  int unaff_s5;
  undefined *unaff_s6;
  
  loader_entry_8012ac80();
  iVar4 = -1;
  while( true ) {
    if (iVar4 != 0) {
      return 0xffffffff;
    }
    iVar4 = CheckCallback();
    if (iVar4 != 0) {
      bVar1 = *DAT_80193474;
      while( true ) {
        uVar5 = loader_entry_80129d48();
        if (uVar5 == 0) break;
        if (((uVar5 & 4) != 0) && (DAT_801931b4 != (code *)0x0)) {
          (*DAT_801931b4)(*unaff_s4,&DAT_801cb678);
        }
        if (((uVar5 & 2) != 0) && (DAT_801931b0 != (code *)0x0)) {
          (*DAT_801931b0)(*unaff_s2,&DAT_801cb670);
        }
      }
      *DAT_80193474 = bVar1 & 3;
    }
    if (*unaff_s2 != 0) break;
    iVar4 = VSync(-1);
    if ((_DAT_801cb688 < iVar4) ||
       (iVar4 = _DAT_801cb68c + 1, bVar3 = 0x3c0000 < _DAT_801cb68c, _DAT_801cb68c = iVar4, bVar3))
    {
      puts(s_CD_timeout__80122eb4);
                    /* WARNING: Subroutine does not return */
      printf(s__s___s__Sync__s__Ready__s_80122ec4,_DAT_801cb690,
             *(undefined4 *)((uint)DAT_801931cd * 4 + unaff_s5),
             *(undefined4 *)((uint)*unaff_s2 * 4 + unaff_s3));
    }
    iVar4 = 0;
  }
  puVar7 = &DAT_801cb670;
  iVar4 = 7;
  if (unaff_s6 != (undefined *)0x0) {
    do {
      uVar2 = *puVar7;
      puVar7 = puVar7 + 1;
      iVar4 = iVar4 + -1;
      *unaff_s6 = uVar2;
      unaff_s6 = unaff_s6 + 1;
    } while (iVar4 != -1);
  }
  uVar6 = 0;
  if (DAT_8019348c == '\x05') {
    uVar6 = 0xffffffff;
  }
  return uVar6;
}



/* 8012abf8 */
/* unresolved. visible returns 0 */


undefined4 loader_entry_8012abf8(undefined *param_1)

{
  *DAT_80193474 = 2;
  *DAT_8019347c = *param_1;
  *DAT_80193480 = param_1[1];
  *DAT_80193474 = 3;
  *DAT_80193478 = param_1[2];
  *DAT_8019347c = param_1[3];
  *DAT_80193480 = 0x20;
  return 0;
}



/* 8012ac80 */
/* unresolved. loop */


void loader_entry_8012ac80(void)

{
  byte bVar1;
  
  *DAT_80193474 = 1;
  bVar1 = *DAT_80193480;
  while ((bVar1 & 7) != 0) {
    *DAT_80193474 = 1;
    *DAT_80193480 = 7;
    *DAT_8019347c = 7;
    bVar1 = *DAT_80193480;
  }
  DAT_8019348e = 0;
  DAT_8019348d = 0;
  DAT_8019348c = 2;
  *DAT_80193474 = 0;
  *DAT_80193480 = 0;
  *DAT_80193484 = 0x1325;
  return;
}



/* 8012ad54 */
/* unresolved. visible returns 0 */


undefined4 loader_entry_8012ad54(void)

{
  int iVar1;
  
  iVar1 = DAT_80193488;
  if ((*(short *)(DAT_80193488 + 0x1b8) == 0) && (*(short *)(DAT_80193488 + 0x1ba) == 0)) {
    *(undefined2 *)(DAT_80193488 + 0x180) = 0x3fff;
    *(undefined2 *)(iVar1 + 0x182) = 0x3fff;
  }
  iVar1 = DAT_80193488;
  *(undefined2 *)(DAT_80193488 + 0x1b0) = 0x3fff;
  *(undefined2 *)(iVar1 + 0x1b2) = 0x3fff;
  *(undefined2 *)(iVar1 + 0x1aa) = 0xc001;
  *DAT_80193474 = 2;
  *DAT_8019347c = 0x80;
  *DAT_80193480 = 0;
  *DAT_80193474 = 3;
  *DAT_80193478 = 0x80;
  *DAT_8019347c = 0;
  *DAT_80193480 = 0x20;
  return 0;
}



/* 8012ad6c */
/* unresolved. visible returns 0 */


undefined4 loader_entry_8012ad6c(void)

{
  int in_v1;
  
  if (*(short *)(in_v1 + 0x1ba) == 0) {
    *(undefined2 *)(in_v1 + 0x180) = 0x3fff;
    *(undefined2 *)(in_v1 + 0x182) = 0x3fff;
    in_v1 = DAT_80193488;
  }
  *(undefined2 *)(in_v1 + 0x1b0) = 0x3fff;
  *(undefined2 *)(in_v1 + 0x1b2) = 0x3fff;
  *(undefined2 *)(in_v1 + 0x1aa) = 0xc001;
  *DAT_80193474 = 2;
  *DAT_8019347c = 0x80;
  *DAT_80193480 = 0;
  *DAT_80193474 = 3;
  *DAT_80193478 = 0x80;
  *DAT_8019347c = 0;
  *DAT_80193480 = 0x20;
  return 0;
}



/* 8012ae44 */
/* unresolved. invokes InterruptCallback, ResetCallback */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void loader_entry_8012ae44(void)

{
  DAT_801931b4 = 0;
  DAT_801931b0 = 0;
  DAT_801931c0 = 0;
  _DAT_801931bc = 0;
  ResetCallback();
  InterruptCallback(2,loader_entry_8012b3d0);
  return;
}



/* 8012ae90 */
/* unresolved. invokes printf, puts / body: puts(s_CD_init__80122fa8); printf(s_addr__08x_80122fb4,&PTR_DAT_80193490); */


void loader_entry_8012ae90(void)

{
  puts(s_CD_init__80122fa8);
                    /* WARNING: Subroutine does not return */
  printf(s_addr__08x_80122fb4,&PTR_DAT_80193490);
}



/* 8012aebc */
/* unresolved. loop / invokes InterruptCallback, ResetCallback */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 loader_entry_8012aebc(void)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  
  DAT_801931cd = 0;
  DAT_801931cc = 0;
  DAT_801931b4 = 0;
  DAT_801931b0 = 0;
  DAT_801931c0 = 0;
  _DAT_801931bc = 0;
  ResetCallback();
  InterruptCallback(2,loader_entry_8012b3d0);
  *DAT_80193474 = 1;
  bVar1 = *DAT_80193480;
  while ((bVar1 & 7) != 0) {
    *DAT_80193474 = 1;
    *DAT_80193480 = 7;
    *DAT_8019347c = 7;
    bVar1 = *DAT_80193480;
  }
  DAT_8019348e = 0;
  DAT_8019348d = 0;
  DAT_8019348c = 2;
  *DAT_80193474 = 0;
  *DAT_80193480 = 0;
  *DAT_80193484 = 0x1325;
  loader_entry_8012a7ec(1,0,0,0);
  if ((_DAT_801931bc & 0x10) != 0) {
    loader_entry_8012a7ec(1,0,0,0);
  }
  iVar2 = loader_entry_8012a7ec(10,0,0,0);
  uVar3 = 0xffffffff;
  if (iVar2 == 0) {
    iVar2 = loader_entry_8012a7ec(0xc,0,0,0);
    if (iVar2 == 0) {
      iVar2 = loader_entry_8012a2a4(0,0);
      uVar3 = 0xffffffff;
      if (iVar2 == 2) {
        uVar3 = 0;
      }
    }
    else {
      uVar3 = 0xffffffff;
    }
  }
  return uVar3;
}



/* 8012b070 */
/* unresolved. loop / invokes VSync, printf, puts */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 loader_entry_8012b070(int param_1)

{
  bool bVar1;
  int iVar2;
  undefined4 uVar3;
  
  _DAT_801cb688 = VSync(-1);
  _DAT_801cb688 = _DAT_801cb688 + 0x3c0;
  _DAT_801cb68c = 0;
  _DAT_801cb690 = s_CD_datasync_80122fc0;
  while (iVar2 = VSync(-1), iVar2 <= _DAT_801cb688) {
    iVar2 = _DAT_801cb68c + 1;
    bVar1 = 0x3c0000 < _DAT_801cb68c;
    _DAT_801cb68c = iVar2;
    if (bVar1) break;
    uVar3 = 0;
    if (((*DAT_801934b8 & 0x1000000) == 0) || (uVar3 = 1, param_1 != 0)) {
      return uVar3;
    }
  }
  puts(s_CD_timeout__80122eb4);
                    /* WARNING: Subroutine does not return */
  printf(s__s___s__Sync__s__Ready__s_80122ec4,_DAT_801cb690,(&PTR_s_CdlSync_801931d4)[DAT_801931cd],
         (&PTR_s_NoIntr_80193254)[DAT_8019348c],(&PTR_s_NoIntr_80193254)[DAT_8019348d]);
}



/* 8012b174 */
/* unresolved. loop / invokes VSync, printf, puts */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 loader_entry_8012b174(void)

{
  bool bVar1;
  int iVar2;
  undefined4 uVar3;
  int unaff_s0;
  byte *unaff_s1;
  int unaff_s2;
  int unaff_s3;
  int unaff_s4;
  
  loader_entry_8012ac80();
  iVar2 = -1;
  while (((uVar3 = 0xffffffff, iVar2 == 0 && (uVar3 = 0, (*DAT_801934b8 & 0x1000000) != 0)) &&
         (uVar3 = 1, unaff_s2 == 0))) {
    iVar2 = VSync(-1);
    if ((_DAT_801cb688 < iVar2) ||
       (iVar2 = _DAT_801cb68c + 1, bVar1 = unaff_s4 < _DAT_801cb68c, _DAT_801cb68c = iVar2, bVar1))
    {
      puts(s_CD_timeout__80122eb4);
                    /* WARNING: Subroutine does not return */
      printf(s__s___s__Sync__s__Ready__s_80122ec4,_DAT_801cb690,
             *(undefined4 *)((uint)DAT_801931cd * 4 + unaff_s3),
             *(undefined4 *)((uint)*unaff_s1 * 4 + unaff_s0));
    }
    iVar2 = 0;
  }
  return uVar3;
}



/* 8012b1d8 */
/* existing catalogue symbol. loop / visible returns 0 */


undefined4 CD_getsector(undefined4 param_1,uint param_2)

{
  uint uVar1;
  
  *DAT_80193474 = 0;
  *DAT_80193480 = 0x80;
  *DAT_801934a8 = 0x20943;
  *DAT_80193484 = 0x1323;
  *DAT_801934ac = *DAT_801934ac | 0x8000;
  *DAT_801934b0 = param_1;
  *DAT_801934b4 = param_2 | 0x10000;
  do {
  } while ((*DAT_80193474 & 0x40) == 0);
  *DAT_801934b8 = 0x11000000;
  uVar1 = *DAT_801934b8;
  while ((uVar1 & 0x1000000) != 0) {
    uVar1 = *DAT_801934b8;
  }
  *DAT_80193484 = 0x1325;
  return 0;
}



/* 8012b2d8 */
/* unresolved. loop / visible returns 0 */


undefined4 loader_entry_8012b2d8(undefined4 param_1,uint param_2)

{
  byte bVar1;
  
  *DAT_80193474 = 0;
  *DAT_80193480 = 0x80;
  *DAT_801934a8 = 0x21020843;
  *DAT_80193484 = 0x1325;
  *DAT_801934ac = *DAT_801934ac | 0x8000;
  *DAT_801934b0 = param_1;
  *DAT_801934b4 = param_2 | 0x10000;
  bVar1 = *DAT_80193474;
  while ((bVar1 & 0x40) == 0) {
    bVar1 = *DAT_80193474;
  }
  *DAT_801934b8 = 0x11400100;
  return 0;
}



/* 8012b374 */
/* unresolved. loop / visible returns 0 */


undefined4 loader_entry_8012b374(void)

{
  byte *in_v1;
  
  do {
  } while ((*in_v1 & 0x40) == 0);
  *DAT_801934b8 = 0x11400100;
  return 0;
}



/* 8012b3c4 */
/* unresolved. body: DAT_80193458 = param_1; return; */


void loader_entry_8012b3c4(undefined4 param_1)

{
  DAT_80193458 = param_1;
  return;
}



/* 8012b3d0 */
/* unresolved. loop / indirect call expression */


void loader_entry_8012b3d0(void)

{
  byte bVar1;
  uint uVar2;
  
  bVar1 = *DAT_80193474;
  while( true ) {
    uVar2 = loader_entry_80129d48();
    if (uVar2 == 0) break;
    if (((uVar2 & 4) != 0) && (DAT_801931b4 != (code *)0x0)) {
      (*DAT_801931b4)(DAT_8019348d,&DAT_801cb678);
    }
    if (((uVar2 & 2) != 0) && (DAT_801931b0 != (code *)0x0)) {
      (*DAT_801931b0)(DAT_8019348c,&DAT_801cb670);
    }
  }
  *DAT_80193474 = bVar1 & 3;
  return;
}



/* 8012b3d8 */
/* unresolved. loop / indirect call expression */


void loader_entry_8012b3d8(void)

{
  byte bVar1;
  byte *in_v0;
  uint uVar2;
  
  bVar1 = *in_v0;
  while( true ) {
    uVar2 = loader_entry_80129d48();
    if (uVar2 == 0) break;
    if (((uVar2 & 4) != 0) && (DAT_801931b4 != (code *)0x0)) {
      (*DAT_801931b4)(DAT_8019348d,&DAT_801cb678);
    }
    if (((uVar2 & 2) != 0) && (DAT_801931b0 != (code *)0x0)) {
      (*DAT_801931b0)(DAT_8019348c,&DAT_801cb670);
    }
  }
  *DAT_80193474 = bVar1 & 3;
  return;
}



/* 8012b4a8 */
/* existing catalogue symbol. loop / invokes PUTS_OBJ_28, _putchar, _putchar_flash */


void puts(char *param_1)

{
  char cVar1;
  
  if (param_1 == (char *)0x0) {
    PUTS_OBJ_28();
    return;
  }
  while( true ) {
    cVar1 = *param_1;
    param_1 = param_1 + 1;
    if (cVar1 == '\0') break;
    _putchar((int)cVar1);
  }
  _putchar_flash();
  return;
}



/* 8012b4d0 */
/* existing catalogue symbol. loop / invokes _putchar, _putchar_flash */


void PUTS_OBJ_28(void)

{
  char cVar1;
  char *unaff_s0;
  
  while( true ) {
    cVar1 = *unaff_s0;
    unaff_s0 = unaff_s0 + 1;
    if (cVar1 == '\0') break;
    _putchar((int)cVar1);
  }
  _putchar_flash();
  return;
}



/* 8012b508 */
/* existing catalogue symbol. loop / invokes ISO9660_OBJ_108, ISO9660_OBJ_2A4, ISO9660_OBJ_2B0, ISO9660_OBJ_2D8, ISO9660_OBJ_2F8, ISO9660_OBJ_5BC, ISO9660_OBJ_660, printf */


CdlFILE * CdSearchFile(CdlFILE *_30,char *name)

{
  char cVar1;
  bool bVar2;
  char cVar3;
  int iVar4;
  CdlFILE *pCVar5;
  undefined *puVar6;
  int iVar7;
  CdlLOC CVar8;
  CdlLOC CVar9;
  CdlLOC CVar10;
  char *pcVar11;
  CdlLOC *pCVar12;
  char *pcVar13;
  int iVar14;
  char acStack_40 [32];
  
  if (DAT_801934dc != DAT_801931c4) {
    iVar4 = ISO9660_OBJ_2F8();
    if (iVar4 == 0) {
      return (CdlFILE *)0x0;
    }
    DAT_801934dc = DAT_801931c4;
  }
  if (*name != '\\') {
    pCVar5 = (CdlFILE *)ISO9660_OBJ_2B0();
    return pCVar5;
  }
  acStack_40[0] = '\0';
  iVar4 = 1;
  iVar14 = 0;
  pcVar11 = name;
  do {
    cVar3 = *pcVar11;
    cVar1 = *pcVar11;
    pcVar13 = acStack_40;
    if (cVar3 != '\\') {
      do {
        bVar2 = iVar14 < 8;
        if (cVar1 == '\0') goto ISO9660_OBJ_10C;
        pcVar11 = pcVar11 + 1;
        *pcVar13 = cVar1;
        cVar1 = *pcVar11;
        pcVar13 = pcVar13 + 1;
      } while (*pcVar11 != '\\');
      cVar3 = *pcVar11;
    }
    bVar2 = iVar14 < 8;
    if (cVar3 == '\0') goto ISO9660_OBJ_10C;
    pcVar11 = pcVar11 + 1;
    *pcVar13 = '\0';
    iVar4 = ISO9660_OBJ_5BC(iVar4,acStack_40);
    if (iVar4 == -1) {
      acStack_40[0] = '\0';
      pCVar5 = (CdlFILE *)ISO9660_OBJ_108();
      return pCVar5;
    }
    iVar14 = iVar14 + 1;
  } while (iVar14 < 8);
  bVar2 = iVar14 < 8;
ISO9660_OBJ_10C:
  if (bVar2) {
    if (acStack_40[0] == '\0') {
      if (0 < DAT_801931b8) {
        pCVar5 = (CdlFILE *)ISO9660_OBJ_2A4(s__s__dir_was_not_found_80123004,name);
        return pCVar5;
      }
    }
    else {
      *pcVar13 = '\0';
      iVar4 = ISO9660_OBJ_660();
      if (iVar4 == 0) {
        if (0 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
          printf(s_CdSearchFile__disc_error_8012301c);
        }
      }
      else {
        iVar4 = 0;
        if (1 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
          printf(s_CdSearchFile__searching__s____80123038,acStack_40);
        }
        puVar6 = &DAT_801cb6b0;
        pCVar12 = (CdlLOC *)&DAT_801cb6a8;
        iVar14 = 0;
        do {
          if ((&DAT_801cb6b0)[iVar14] == '\0') break;
          iVar7 = ISO9660_OBJ_2D8(puVar6,acStack_40);
          if (iVar7 != 0) {
            if (1 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
              printf(s__s__found_80123058,acStack_40);
            }
            CVar8 = pCVar12[1];
            CVar9 = pCVar12[2];
            CVar10 = pCVar12[3];
            _30->pos = *pCVar12;
            _30->size = (u_long)CVar8;
            *(CdlLOC *)_30->name = CVar9;
            *(CdlLOC *)(_30->name + 4) = CVar10;
            CVar8 = pCVar12[5];
            *(CdlLOC *)(_30->name + 8) = pCVar12[4];
            *(CdlLOC *)(_30->name + 0xc) = CVar8;
            pCVar5 = (CdlFILE *)ISO9660_OBJ_2B0();
            return pCVar5;
          }
          pCVar12 = pCVar12 + 6;
          puVar6 = puVar6 + 0x18;
          iVar4 = iVar4 + 1;
          iVar14 = iVar14 + 0x18;
        } while (iVar4 < 0x40);
        if (0 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
          printf(s__s__not_found_80123064,acStack_40);
        }
      }
    }
  }
  else if (0 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
    printf(s__s__path_level___d__error_80122fe8,name,iVar14);
  }
  return (CdlFILE *)0x0;
}



/* 8012b518 */
/* unresolved. loop / visible returns 0 / invokes ISO9660_OBJ_108, ISO9660_OBJ_2A4, ISO9660_OBJ_2B0, ISO9660_OBJ_2D8, ISO9660_OBJ_2F8, ISO9660_OBJ_5BC, ISO9660_OBJ_660, printf */


undefined4 loader_entry_8012b518(undefined4 *param_1,char *param_2)

{
  char cVar1;
  bool bVar2;
  char cVar3;
  int in_v0;
  int iVar4;
  undefined4 uVar5;
  undefined *puVar6;
  int iVar7;
  int in_v1;
  undefined4 uVar8;
  undefined4 uVar9;
  char *pcVar10;
  undefined4 *puVar11;
  char *pcVar12;
  int iVar13;
  char local_40 [32];
  
  if (in_v1 != in_v0) {
    iVar4 = ISO9660_OBJ_2F8();
    if (iVar4 == 0) {
      return 0;
    }
    DAT_801934dc = DAT_801931c4;
  }
  if (*param_2 != '\\') {
    uVar5 = ISO9660_OBJ_2B0();
    return uVar5;
  }
  local_40[0] = '\0';
  iVar4 = 1;
  iVar13 = 0;
  pcVar10 = param_2;
  do {
    cVar3 = *pcVar10;
    cVar1 = *pcVar10;
    pcVar12 = local_40;
    if (cVar3 != '\\') {
      do {
        bVar2 = iVar13 < 8;
        if (cVar1 == '\0') goto ISO9660_OBJ_10C;
        pcVar10 = pcVar10 + 1;
        *pcVar12 = cVar1;
        cVar1 = *pcVar10;
        pcVar12 = pcVar12 + 1;
      } while (*pcVar10 != '\\');
      cVar3 = *pcVar10;
    }
    bVar2 = iVar13 < 8;
    if (cVar3 == '\0') goto ISO9660_OBJ_10C;
    pcVar10 = pcVar10 + 1;
    *pcVar12 = '\0';
    iVar4 = ISO9660_OBJ_5BC(iVar4,local_40);
    if (iVar4 == -1) {
      local_40[0] = '\0';
      uVar5 = ISO9660_OBJ_108();
      return uVar5;
    }
    iVar13 = iVar13 + 1;
  } while (iVar13 < 8);
  bVar2 = iVar13 < 8;
ISO9660_OBJ_10C:
  if (bVar2) {
    if (local_40[0] == '\0') {
      if (0 < DAT_801931b8) {
        uVar5 = ISO9660_OBJ_2A4(s__s__dir_was_not_found_80123004,param_2);
        return uVar5;
      }
    }
    else {
      *pcVar12 = '\0';
      iVar4 = ISO9660_OBJ_660();
      if (iVar4 == 0) {
        if (0 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
          printf(s_CdSearchFile__disc_error_8012301c);
        }
      }
      else {
        iVar4 = 0;
        if (1 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
          printf(s_CdSearchFile__searching__s____80123038,local_40);
        }
        puVar6 = &DAT_801cb6b0;
        puVar11 = (undefined4 *)&DAT_801cb6a8;
        iVar13 = 0;
        do {
          if ((&DAT_801cb6b0)[iVar13] == '\0') break;
          iVar7 = ISO9660_OBJ_2D8(puVar6,local_40);
          if (iVar7 != 0) {
            if (1 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
              printf(s__s__found_80123058,local_40);
            }
            uVar5 = puVar11[1];
            uVar8 = puVar11[2];
            uVar9 = puVar11[3];
            *param_1 = *puVar11;
            param_1[1] = uVar5;
            param_1[2] = uVar8;
            param_1[3] = uVar9;
            uVar5 = puVar11[5];
            param_1[4] = puVar11[4];
            param_1[5] = uVar5;
            uVar5 = ISO9660_OBJ_2B0();
            return uVar5;
          }
          puVar11 = puVar11 + 6;
          puVar6 = puVar6 + 0x18;
          iVar4 = iVar4 + 1;
          iVar13 = iVar13 + 0x18;
        } while (iVar4 < 0x40);
        if (0 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
          printf(s__s__not_found_80123064,local_40);
        }
      }
    }
  }
  else if (0 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
    printf(s__s__path_level___d__error_80122fe8,param_2,iVar13);
  }
  return 0;
}



/* 8012b610 */
/* existing catalogue symbol. loop / visible returns 0 / invokes ISO9660_OBJ_2A4, ISO9660_OBJ_2B0, ISO9660_OBJ_2D8, ISO9660_OBJ_660, printf */


undefined4 ISO9660_OBJ_108(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined *puVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 *puVar7;
  undefined *unaff_s1;
  int iVar8;
  int unaff_s2;
  undefined4 *unaff_s6;
  char param_5;
  
  if (unaff_s2 < 8) {
    if (param_5 == '\0') {
      if (0 < DAT_801931b8) {
        uVar1 = ISO9660_OBJ_2A4(s__s__dir_was_not_found_80123004);
        return uVar1;
      }
    }
    else {
      *unaff_s1 = 0;
      iVar2 = ISO9660_OBJ_660();
      if (iVar2 == 0) {
        if (0 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
          printf(s_CdSearchFile__disc_error_8012301c);
        }
      }
      else {
        iVar2 = 0;
        if (1 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
          printf(s_CdSearchFile__searching__s____80123038,&stack0x00000010);
        }
        puVar3 = &DAT_801cb6b0;
        puVar7 = (undefined4 *)&DAT_801cb6a8;
        iVar8 = 0;
        do {
          if ((&DAT_801cb6b0)[iVar8] == '\0') break;
          iVar4 = ISO9660_OBJ_2D8(puVar3,&stack0x00000010);
          if (iVar4 != 0) {
            if (DAT_801931b8 < 2) {
              uVar1 = puVar7[1];
              uVar5 = puVar7[2];
              uVar6 = puVar7[3];
              *unaff_s6 = *puVar7;
              unaff_s6[1] = uVar1;
              unaff_s6[2] = uVar5;
              unaff_s6[3] = uVar6;
              uVar1 = puVar7[5];
              unaff_s6[4] = puVar7[4];
              unaff_s6[5] = uVar1;
              uVar1 = ISO9660_OBJ_2B0();
              return uVar1;
            }
                    /* WARNING: Subroutine does not return */
            printf(s__s__found_80123058,&stack0x00000010);
          }
          puVar7 = puVar7 + 6;
          puVar3 = puVar3 + 0x18;
          iVar2 = iVar2 + 1;
          iVar8 = iVar8 + 0x18;
        } while (iVar2 < 0x40);
        if (0 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
          printf(s__s__not_found_80123064,&stack0x00000010);
        }
      }
    }
  }
  else if (0 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
    printf(s__s__path_level___d__error_80122fe8);
  }
  return 0;
}



/* 8012b640 */
/* listing expression. visible returns 0 / body: return 0; */


undefined4 loader_return_0_8012b640(void)

{
  return 0;
}



/* 8012b6a8 */
/* listing expression. visible returns 0 / body: return 0; */


undefined4 loader_return_0_8012b6a8(void)

{
  return 0;
}



/* 8012b6d8 */
/* unresolved. loop / visible returns 0 / invokes ISO9660_OBJ_2B0, ISO9660_OBJ_2D8, printf */


undefined4 loader_entry_8012b6d8(void)

{
  undefined *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 *puVar6;
  int iVar7;
  int iVar8;
  undefined4 *unaff_s6;
  
  iVar8 = 0;
  puVar1 = &DAT_801cb6b0;
  puVar6 = (undefined4 *)&DAT_801cb6a8;
  iVar7 = 0;
  do {
    if ((&DAT_801cb6b0)[iVar7] == '\0') break;
    iVar2 = ISO9660_OBJ_2D8(puVar1,&stack0x00000010);
    if (iVar2 != 0) {
      if (1 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
        printf(s__s__found_80123058,&stack0x00000010);
      }
      uVar3 = puVar6[1];
      uVar4 = puVar6[2];
      uVar5 = puVar6[3];
      *unaff_s6 = *puVar6;
      unaff_s6[1] = uVar3;
      unaff_s6[2] = uVar4;
      unaff_s6[3] = uVar5;
      uVar3 = puVar6[5];
      unaff_s6[4] = puVar6[4];
      unaff_s6[5] = uVar3;
      uVar3 = ISO9660_OBJ_2B0();
      return uVar3;
    }
    puVar6 = puVar6 + 6;
    puVar1 = puVar1 + 0x18;
    iVar8 = iVar8 + 1;
    iVar7 = iVar7 + 0x18;
  } while (iVar8 < 0x40);
  if (0 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
    printf(s__s__not_found_80123064,&stack0x00000010);
  }
  return 0;
}



/* 8012b7ac */
/* existing catalogue symbol. invokes printf / body: printf(param_1); */


void ISO9660_OBJ_2A4(char *param_1)

{
                    /* WARNING: Subroutine does not return */
  printf(param_1);
}



/* 8012b7b4 */
/* existing catalogue symbol. visible returns 0 / body: return 0; */


undefined4 ISO9660_OBJ_2AC(void)

{
  return 0;
}



/* 8012b7b8 */
/* existing catalogue symbol. body: return; */


void ISO9660_OBJ_2B0(void)

{
  return;
}



/* 8012b7e0 */
/* existing catalogue symbol. invokes strncmp / body: int iVar1; iVar1 = strncmp(param_1,param_2,0xc); return iVar1 == 0; */


bool ISO9660_OBJ_2D8(char *param_1,char *param_2)

{
  int iVar1;
  
  iVar1 = strncmp(param_1,param_2,0xc);
  return iVar1 == 0;
}



/* 8012b800 */
/* existing catalogue symbol. loop / invokes ISO9660_OBJ_8FC, memcpy, printf, strncmp */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 ISO9660_OBJ_2F8(void)

{
  byte bVar1;
  uint uVar2;
  uint *puVar3;
  int iVar4;
  undefined4 uVar5;
  undefined *puVar6;
  uint uVar7;
  byte *pbVar8;
  int iVar9;
  uchar *puVar10;
  undefined local_28 [8];
  
  pbVar8 = &DAT_801cd2a8;
  iVar4 = ISO9660_OBJ_8FC(1,0x10,&DAT_801cd2a8);
  if (iVar4 == 1) {
    iVar4 = strncmp((char *)0x801cd2a9,s_CD001_801230a0,5);
    if (iVar4 == 0) {
      puVar6 = local_28 + 3;
      uVar2 = (uint)puVar6 & 3;
      *(uint *)(puVar6 + -uVar2) =
           *(uint *)(puVar6 + -uVar2) & -1 << (uVar2 + 1) * 8 | _DAT_801cd334 >> (3 - uVar2) * 8;
      local_28._0_4_ = _DAT_801cd334;
      iVar4 = ISO9660_OBJ_8FC(1,_DAT_801cd334,&DAT_801cd2a8);
      if (iVar4 == 1) {
        if (1 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
          printf(s_CD_newmedia__sarching_dir___801230fc);
        }
        puVar6 = &DAT_801cdaa8;
        iVar4 = 0;
        do {
          if (*pbVar8 == 0) break;
          iVar9 = iVar4 * 0x2c;
          uVar2 = (uint)(pbVar8 + 5) & 3;
          uVar7 = (uint)(pbVar8 + 2) & 3;
          uVar7 = (*(int *)(pbVar8 + 5 + -uVar2) << (3 - uVar2) * 8 |
                  (uint)puVar6 & 0xffffffffU >> (uVar2 + 1) * 8) & -1 << (4 - uVar7) * 8 |
                  *(uint *)(pbVar8 + 2 + -uVar7) >> uVar7 * 8;
          uVar2 = iVar9 + 0x801cbcb3U & 3;
          puVar3 = (uint *)((iVar9 + 0x801cbcb3U) - uVar2);
          *puVar3 = *puVar3 & -1 << (uVar2 + 1) * 8 | uVar7 >> (3 - uVar2) * 8;
          *(uint *)(iVar9 + -0x7fe34350) = uVar7;
          puVar10 = (uchar *)(iVar9 + -0x7fe3434c);
          bVar1 = pbVar8[6];
          iVar4 = iVar4 + 1;
          *(int *)(iVar9 + -0x7fe34358) = iVar4;
          *(uint *)(iVar9 + -0x7fe34354) = (uint)bVar1;
          memcpy(puVar10,pbVar8 + 8,(uint)*pbVar8);
          puVar10[*pbVar8] = '\0';
          puVar6 = (undefined *)((uint)*pbVar8 + (*pbVar8 & 1) + 8);
          pbVar8 = pbVar8 + (int)puVar6;
          if (1 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
            printf(s___08x__04x__04x__s_8012311c,*(undefined4 *)(iVar9 + -0x7fe34350),
                   *(undefined4 *)(iVar9 + -0x7fe34358),*(undefined4 *)(iVar9 + -0x7fe34354),puVar10
                  );
          }
          if (0x7f < iVar4) goto ISO9660_OBJ_564;
        } while (pbVar8 < &DAT_801cdaa8);
        if (iVar4 < 0x80) {
          *(undefined4 *)(iVar4 * 0x2c + -0x7fe34354) = 0;
        }
ISO9660_OBJ_564:
        DAT_801934d8 = 0;
        uVar5 = 1;
        if (1 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
          printf(s_CD_newmedia___d_dir_entries_foun_80123130,iVar4);
        }
      }
      else {
        uVar5 = 0;
        if (0 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
          printf(s_CD_newmedia__Read_error__PT__08x_801230d8,local_28._0_4_);
        }
      }
    }
    else {
      uVar5 = 0;
      if (0 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
        printf(s_CD_newmedia__Disc_format_error_i_801230a8);
      }
    }
  }
  else {
    uVar5 = 0;
    if (0 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
      printf(s_CD_newmedia__Read_error_in_cd_re_80123074);
    }
  }
  return uVar5;
}



/* 8012b86c */
/* listing expression. visible returns 0 / body: return 0; */


undefined4 loader_return_0_8012b86c(void)

{
  return 0;
}



/* 8012b8ac */
/* listing expression. visible returns 0 / body: return 0; */


undefined4 loader_return_0_8012b8ac(void)

{
  return 0;
}



/* 8012b904 */
/* listing expression. visible returns 0 / body: return 0; */


undefined4 loader_return_0_8012b904(void)

{
  return 0;
}



/* 8012ba98 */
/* listing expression. visible returns 1 / body: return 1; */


undefined4 loader_return_1_8012ba98(void)

{
  return 1;
}



/* 8012ba9c */
/* existing catalogue symbol. body: return; */


void ISO9660_OBJ_594(void)

{
  return;
}



/* 8012bac4 */
/* existing catalogue symbol. loop / visible returns 0xffffffff / invokes ISO9660_OBJ_640, strcmp */


undefined4 ISO9660_OBJ_5BC(int param_1,char *param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  char *pcVar5;
  
  iVar3 = 0;
  pcVar5 = (char *)0x801cbcb4;
  iVar4 = 0;
  while( true ) {
    if (*(int *)(iVar4 + -0x7fe34354) == 0) {
      return 0xffffffff;
    }
    if ((*(int *)(iVar4 + -0x7fe34354) == param_1) && (iVar1 = strcmp(param_2,pcVar5), iVar1 == 0))
    break;
    pcVar5 = pcVar5 + 0x2c;
    iVar3 = iVar3 + 1;
    iVar4 = iVar4 + 0x2c;
    if (0x7f < iVar3) {
      return 0xffffffff;
    }
  }
  uVar2 = ISO9660_OBJ_640();
  return uVar2;
}



/* 8012bb48 */
/* existing catalogue symbol. body: return; */


void ISO9660_OBJ_640(void)

{
  return;
}



/* 8012bb68 */
/* existing catalogue symbol. invokes ISO9660_OBJ_7F0, ISO9660_OBJ_8FC, printf */


/* WARNING: Removing unreachable block (ram,0x8012bca0) */
/* WARNING: Removing unreachable block (ram,0x8012bca8) */
/* WARNING: Removing unreachable block (ram,0x8012bcc0) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 ISO9660_OBJ_660(int param_1)

{
  undefined *puVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined auStack_28 [8];
  
  if (param_1 == DAT_801934d8) {
    uVar4 = 1;
  }
  else {
    iVar3 = ISO9660_OBJ_8FC(1,*(undefined4 *)(param_1 * 0x2c + -0x7fe3437c),&DAT_801cd2a8);
    if (iVar3 == 1) {
      if (1 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
        printf(s_CD_cachefile__searching____80123174);
      }
      if (DAT_801cd2a8 != '\0') {
        auStack_28._0_4_ = _DAT_801cd2ac << 0x10 | _DAT_801cd2a8 >> 0x10;
        puVar1 = auStack_28 + 3;
        uVar2 = (uint)puVar1 & 3;
        *(uint *)(puVar1 + -uVar2) =
             *(uint *)(puVar1 + -uVar2) & -1 << (uVar2 + 1) * 8 |
             (uint)auStack_28._0_4_ >> (3 - uVar2) * 8;
        loader_entry_80129bc4(auStack_28._0_4_,&DAT_801cb6a8);
        _DAT_801cb6ac = _DAT_801cd2b4 << 0x10 | _DAT_801cd2b0 >> 0x10;
        _DAT_801cb6b0 = DAT_80123190;
        uVar4 = ISO9660_OBJ_7F0();
        return uVar4;
      }
      _DAT_801cb6b0 = _DAT_801cb6b0 & 0xff00;
      uVar4 = 1;
      DAT_801934d8 = param_1;
      if (1 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
        printf(s_CD_cachefile___d_files_found_801231b4,0);
      }
    }
    else {
      uVar4 = 0xffffffff;
      if (0 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
        printf(s_CD_cachefile__dir_not_found_80123154);
      }
    }
  }
  return uVar4;
}



/* 8012bb70 */
/* unresolved. invokes ISO9660_OBJ_7F0, ISO9660_OBJ_8FC, printf */


/* WARNING: Removing unreachable block (ram,0x8012bca0) */
/* WARNING: Removing unreachable block (ram,0x8012bca8) */
/* WARNING: Removing unreachable block (ram,0x8012bcc0) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 loader_entry_8012bb70(int param_1)

{
  undefined *puVar1;
  uint uVar2;
  int in_v0;
  int iVar3;
  undefined4 uVar4;
  undefined local_28 [8];
  
  if (param_1 == in_v0) {
    uVar4 = 1;
  }
  else {
    iVar3 = ISO9660_OBJ_8FC(1,*(undefined4 *)(param_1 * 0x2c + -0x7fe3437c),&DAT_801cd2a8);
    if (iVar3 == 1) {
      if (1 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
        printf(s_CD_cachefile__searching____80123174);
      }
      if (DAT_801cd2a8 != '\0') {
        local_28._0_4_ = _DAT_801cd2ac << 0x10 | _DAT_801cd2a8 >> 0x10;
        puVar1 = local_28 + 3;
        uVar2 = (uint)puVar1 & 3;
        *(uint *)(puVar1 + -uVar2) =
             *(uint *)(puVar1 + -uVar2) & -1 << (uVar2 + 1) * 8 |
             (uint)local_28._0_4_ >> (3 - uVar2) * 8;
        loader_entry_80129bc4(local_28._0_4_,&DAT_801cb6a8);
        _DAT_801cb6ac = _DAT_801cd2b4 << 0x10 | _DAT_801cd2b0 >> 0x10;
        _DAT_801cb6b0 = DAT_80123190;
        uVar4 = ISO9660_OBJ_7F0();
        return uVar4;
      }
      _DAT_801cb6b0 = _DAT_801cb6b0 & 0xff00;
      uVar4 = 1;
      DAT_801934d8 = param_1;
      if (1 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
        printf(s_CD_cachefile___d_files_found_801231b4,0);
      }
    }
    else {
      uVar4 = 0xffffffff;
      if (0 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
        printf(s_CD_cachefile__dir_not_found_80123154);
      }
    }
  }
  return uVar4;
}



/* 8012bbfc */
/* listing expression. visible returns 0xffffffff / body: return 0xffffffff; */


undefined4 loader_return_0xffffffff_8012bbfc(void)

{
  return 0xffffffff;
}



/* 8012bc28 */
/* unresolved. visible returns 1 / invokes ISO9660_OBJ_7F0, printf */


/* WARNING: Removing unreachable block (ram,0x8012bca0) */
/* WARNING: Removing unreachable block (ram,0x8012bca8) */
/* WARNING: Removing unreachable block (ram,0x8012bcc0) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 loader_entry_8012bc28(void)

{
  uint uVar1;
  uint uVar2;
  uint *puVar3;
  undefined4 uVar4;
  uint extraout_v1;
  byte *unaff_s0;
  undefined4 unaff_s6;
  uint param_7;
  
  if ((unaff_s0 < unaff_s0 + 0x800) && (*unaff_s0 != 0)) {
    uVar1 = (uint)(unaff_s0 + 5) & 3;
    uVar2 = (uint)(unaff_s0 + 2) & 3;
    param_7 = (*(int *)(unaff_s0 + 5 + -uVar1) << (3 - uVar1) * 8 |
              (uint)*unaff_s0 & 0xffffffffU >> (uVar1 + 1) * 8) & -1 << (4 - uVar2) * 8 |
              *(uint *)(unaff_s0 + 2 + -uVar2) >> uVar2 * 8;
    uVar1 = (int)&stack0x00000018 + 3U & 3;
    puVar3 = (uint *)(((int)&stack0x00000018 + 3U) - uVar1);
    *puVar3 = *puVar3 & -1 << (uVar1 + 1) * 8 | param_7 >> (3 - uVar1) * 8;
    loader_entry_80129bc4(param_7,&DAT_801cb6a8);
    uVar1 = (uint)(unaff_s0 + 0xd) & 3;
    uVar2 = (uint)(unaff_s0 + 10) & 3;
    _DAT_801cb6ac =
         (*(int *)(unaff_s0 + 0xd + -uVar1) << (3 - uVar1) * 8 |
         extraout_v1 & 0xffffffffU >> (uVar1 + 1) * 8) & -1 << (4 - uVar2) * 8 |
         *(uint *)(unaff_s0 + 10 + -uVar2) >> uVar2 * 8;
    _DAT_801cb6b0 = DAT_80123190;
    uVar4 = ISO9660_OBJ_7F0();
    return uVar4;
  }
  DAT_801934d8 = unaff_s6;
  _DAT_801cb6b0 = _DAT_801cb6b0 & 0xff00;
  if (DAT_801931b8 < 2) {
    return 1;
  }
                    /* WARNING: Subroutine does not return */
  printf(s_CD_cachefile___d_files_found_801231b4,0);
}



/* 8012bcdc */
/* existing catalogue symbol. visible returns 1 / invokes ISO9660_OBJ_7D4, ISO9660_OBJ_7F0, memcpy, printf */


undefined4 ISO9660_OBJ_7D4(uchar *param_1)

{
  uint uVar1;
  uint *puVar2;
  undefined uVar3;
  uint uVar4;
  undefined4 uVar5;
  uint extraout_v1;
  uint uVar6;
  byte *unaff_s0;
  byte *pbVar7;
  int unaff_s1;
  int unaff_s2;
  int iVar8;
  int unaff_s3;
  int unaff_s4;
  int unaff_s5;
  undefined4 unaff_s6;
  uint in_stack_00000018;
  
  memcpy(param_1,unaff_s0 + 0x21,(uint)unaff_s0[0x20]);
  *(undefined *)(unaff_s3 + (uint)unaff_s0[0x20]) = 0;
  if (1 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
    printf(s____02x__02x__02x___8d__s_80123198,(uint)(byte)(&DAT_801cb6a8)[unaff_s1],
           (uint)*(byte *)(unaff_s1 + -0x7fe34957),(uint)*(byte *)(unaff_s1 + -0x7fe34956));
  }
  iVar8 = unaff_s2 + 1;
  pbVar7 = unaff_s0 + *unaff_s0;
  if (((0x3f < iVar8) || ((byte *)0x801cdaa7 < pbVar7)) || (*pbVar7 == 0)) {
    DAT_801934d8 = unaff_s6;
    if (iVar8 < 0x40) {
      (&DAT_801cb6b0)[iVar8 * 0x18] = 0;
    }
    if (1 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
      printf(s_CD_cachefile___d_files_found_801231b4,iVar8);
    }
    return 1;
  }
  uVar1 = (uint)(pbVar7 + 5) & 3;
  uVar6 = (uint)(pbVar7 + 2) & 3;
  in_stack_00000018 =
       (*(int *)(pbVar7 + 5 + -uVar1) << (3 - uVar1) * 8 |
       (uint)*pbVar7 & 0xffffffffU >> (uVar1 + 1) * 8) & -1 << (4 - uVar6) * 8 |
       *(uint *)(pbVar7 + 2 + -uVar6) >> uVar6 * 8;
  uVar1 = (int)&stack0x00000018 + 3U & 3;
  puVar2 = (uint *)(((int)&stack0x00000018 + 3U) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | in_stack_00000018 >> (3 - uVar1) * 8;
  loader_entry_80129bc4(in_stack_00000018,unaff_s4 + 0x18);
  uVar4 = unaff_s1 + unaff_s5 + 0x1c;
  uVar1 = (uint)(pbVar7 + 0xd) & 3;
  uVar6 = (uint)(pbVar7 + 10) & 3;
  uVar6 = (*(int *)(pbVar7 + 0xd + -uVar1) << (3 - uVar1) * 8 |
          extraout_v1 & 0xffffffffU >> (uVar1 + 1) * 8) & -1 << (4 - uVar6) * 8 |
          *(uint *)(pbVar7 + 10 + -uVar6) >> uVar6 * 8;
  uVar1 = uVar4 + 3 & 3;
  puVar2 = (uint *)((uVar4 + 3) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | uVar6 >> (3 - uVar1) * 8;
  uVar1 = uVar4 & 3;
  *(uint *)(uVar4 - uVar1) =
       *(uint *)(uVar4 - uVar1) & 0xffffffffU >> (4 - uVar1) * 8 | uVar6 << uVar1 * 8;
  uVar3 = DAT_80123196;
  if (iVar8 == 0) {
    *(undefined2 *)(unaff_s5 + 8) = DAT_80123190;
    uVar5 = ISO9660_OBJ_7F0();
    return uVar5;
  }
  if (iVar8 != 1) {
    uVar5 = ISO9660_OBJ_7D4();
    return uVar5;
  }
  *(undefined2 *)(unaff_s5 + 0x20) = DAT_80123194;
  *(undefined *)(unaff_s5 + 0x22) = uVar3;
  uVar5 = ISO9660_OBJ_7F0(unaff_s3 + 0x18);
  return uVar5;
}



/* 8012bcf8 */
/* existing catalogue symbol. visible returns 1 / invokes ISO9660_OBJ_7D4, ISO9660_OBJ_7F0, printf */


undefined4 ISO9660_OBJ_7F0(void)

{
  uint uVar1;
  uint *puVar2;
  undefined uVar3;
  uint uVar4;
  undefined4 uVar5;
  uint extraout_v1;
  uint uVar6;
  byte *unaff_s0;
  byte *pbVar7;
  int unaff_s1;
  int unaff_s2;
  int iVar8;
  int unaff_s3;
  int unaff_s4;
  int unaff_s5;
  undefined4 unaff_s6;
  uint in_stack_00000018;
  
  if (1 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
    printf(s____02x__02x__02x___8d__s_80123198,(uint)(byte)(&DAT_801cb6a8)[unaff_s1],
           (uint)*(byte *)(unaff_s1 + -0x7fe34957),(uint)*(byte *)(unaff_s1 + -0x7fe34956));
  }
  iVar8 = unaff_s2 + 1;
  pbVar7 = unaff_s0 + *unaff_s0;
  if (((0x3f < iVar8) || ((byte *)0x801cdaa7 < pbVar7)) || (*pbVar7 == 0)) {
    DAT_801934d8 = unaff_s6;
    if (iVar8 < 0x40) {
      (&DAT_801cb6b0)[iVar8 * 0x18] = 0;
    }
    if (1 < DAT_801931b8) {
                    /* WARNING: Subroutine does not return */
      printf(s_CD_cachefile___d_files_found_801231b4,iVar8);
    }
    return 1;
  }
  uVar1 = (uint)(pbVar7 + 5) & 3;
  uVar6 = (uint)(pbVar7 + 2) & 3;
  in_stack_00000018 =
       (*(int *)(pbVar7 + 5 + -uVar1) << (3 - uVar1) * 8 |
       (uint)*pbVar7 & 0xffffffffU >> (uVar1 + 1) * 8) & -1 << (4 - uVar6) * 8 |
       *(uint *)(pbVar7 + 2 + -uVar6) >> uVar6 * 8;
  uVar1 = (int)&stack0x00000018 + 3U & 3;
  puVar2 = (uint *)(((int)&stack0x00000018 + 3U) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | in_stack_00000018 >> (3 - uVar1) * 8;
  loader_entry_80129bc4(in_stack_00000018,unaff_s4 + 0x18);
  uVar4 = unaff_s1 + unaff_s5 + 0x1c;
  uVar1 = (uint)(pbVar7 + 0xd) & 3;
  uVar6 = (uint)(pbVar7 + 10) & 3;
  uVar6 = (*(int *)(pbVar7 + 0xd + -uVar1) << (3 - uVar1) * 8 |
          extraout_v1 & 0xffffffffU >> (uVar1 + 1) * 8) & -1 << (4 - uVar6) * 8 |
          *(uint *)(pbVar7 + 10 + -uVar6) >> uVar6 * 8;
  uVar1 = uVar4 + 3 & 3;
  puVar2 = (uint *)((uVar4 + 3) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | uVar6 >> (3 - uVar1) * 8;
  uVar1 = uVar4 & 3;
  *(uint *)(uVar4 - uVar1) =
       *(uint *)(uVar4 - uVar1) & 0xffffffffU >> (4 - uVar1) * 8 | uVar6 << uVar1 * 8;
  uVar3 = DAT_80123196;
  if (iVar8 == 0) {
    *(undefined2 *)(unaff_s5 + 8) = DAT_80123190;
    uVar5 = ISO9660_OBJ_7F0();
    return uVar5;
  }
  if (iVar8 != 1) {
    uVar5 = ISO9660_OBJ_7D4();
    return uVar5;
  }
  *(undefined2 *)(unaff_s5 + 0x20) = DAT_80123194;
  *(undefined *)(unaff_s5 + 0x22) = uVar3;
  uVar5 = ISO9660_OBJ_7F0(unaff_s3 + 0x18);
  return uVar5;
}



/* 8012bdd8 */
/* existing catalogue symbol. visible returns 1 / body: return 1; */


undefined4 ISO9660_OBJ_8D0(void)

{
  return 1;
}



/* 8012bddc */
/* existing catalogue symbol. body: return; */


void ISO9660_OBJ_8D4(void)

{
  return;
}



/* 8012be04 */
/* existing catalogue symbol. Purpose unresolved */


bool ISO9660_OBJ_8FC(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined auStack_18 [8];
  
  loader_entry_80129bc4(param_2,auStack_18);
  loader_entry_80129764(2,auStack_18,0);
  loader_entry_8012c528(param_1,param_3,0x80);
  iVar1 = loader_entry_8012c628(0,0);
  return iVar1 == 0;
}



/* 8012be78 */
/* existing catalogue symbol. loop / invokes STRCMP_OBJ_5C */


int strcmp(char *param_1,char *param_2)

{
  char cVar1;
  int iVar2;
  
  if ((param_1 == (char *)0x0) || (param_2 == (char *)0x0)) {
    iVar2 = 0;
    if ((param_1 != param_2) && (iVar2 = -1, param_1 != (char *)0x0)) {
      iVar2 = STRCMP_OBJ_5C();
      return iVar2;
    }
  }
  else {
    while( true ) {
      cVar1 = *param_1;
      if (*param_1 != *param_2) break;
      param_1 = param_1 + 1;
      param_2 = param_2 + 1;
      if (cVar1 == '\0') {
        iVar2 = STRCMP_OBJ_5C();
        return iVar2;
      }
    }
    iVar2 = (int)*param_1 - (int)*param_2;
  }
  return iVar2;
}



/* 8012bed4 */
/* existing catalogue symbol. body: return; */


/* Possible DMYNOT1.OBJ/dmy_nothing1
   Possible VM_KEY_2.OBJ/KeyOnCheck
   Possible COMB_3.OBJ/ChangeClearSIO */

void STRCMP_OBJ_5C(void)

{
  return;
}



/* 8012bee8 */
/* existing catalogue symbol. loop / invokes STRNCMP_OBJ_78 */


int strncmp(char *param_1,char *param_2,int param_3)

{
  char cVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  
  if ((param_1 == (char *)0x0) || (param_2 == (char *)0x0)) {
    iVar3 = 0;
    if ((param_1 != param_2) && (iVar3 = -1, param_1 != (char *)0x0)) {
      iVar3 = STRNCMP_OBJ_78();
      return iVar3;
    }
  }
  else {
    iVar4 = param_3 + -1;
    iVar3 = 0;
    if (-1 < iVar4) {
      do {
        cVar1 = *param_1;
        cVar2 = *param_2;
        param_2 = param_2 + 1;
        if (cVar1 != cVar2) break;
        param_1 = param_1 + 1;
        if (cVar1 == '\0') goto STRNCMP_OBJ_74;
        iVar4 = iVar4 + -1;
      } while (-1 < iVar4);
      if (-1 < iVar4) {
        iVar3 = STRNCMP_OBJ_78();
        return iVar3;
      }
STRNCMP_OBJ_74:
      iVar3 = 0;
    }
  }
  return iVar3;
}



/* 8012bf60 */
/* existing catalogue symbol. body: return; */


void STRNCMP_OBJ_78(void)

{
  return;
}



/* 8012bf68 */
/* unresolved. indirect call expression / invokes DsGetSector, DsPosToInt, VSync, puts */


void loader_entry_8012bf68(char param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  DslLOC aDStack_20 [4];
  
  DAT_80193518 = param_2;
  if (param_1 == '\x01') {
    if (0 < DAT_801934fc) {
      if (DAT_801934f8 == 0x200) {
        if ((DAT_8019311c & 1) == 0) {
          DsGetSector(aDStack_20,3);
        }
        else {
          loader_entry_80129b80(0);
          loader_entry_80129b60(aDStack_20,3);
          loader_entry_80129ba4(0);
          loader_entry_80129b80(loader_entry_8012c1e0);
        }
        iVar1 = DsPosToInt(aDStack_20);
        if (iVar1 != DAT_80193508) {
          puts(s_CdRead__sector_error_801231d8);
          DAT_801934fc = -1;
        }
      }
      if ((DAT_8019311c & 1) == 0) {
        DsGetSector(DAT_801934f0,DAT_801934f8);
        DAT_801934f0 = (void *)((int)DAT_801934f0 + DAT_801934f8 * 4);
        DAT_801934fc = DAT_801934fc + -1;
        DAT_80193508 = DAT_80193508 + 1;
      }
      else {
        loader_entry_80129b60(DAT_801934f0,DAT_801934f8);
      }
    }
  }
  else {
    DAT_801934fc = -1;
  }
  DAT_80193500 = VSync(-1);
  if (DAT_801934fc < 0) {
    loader_entry_8012c2b4(1);
  }
  iVar1 = VSync(-1);
  if (DAT_80193504 + 0x4b0 < iVar1) {
    DAT_801934fc = -1;
  }
  if ((DAT_801934fc == 0) || (iVar1 = VSync(-1), DAT_80193504 + 0x4b0 < iVar1)) {
    loader_entry_80129750(DAT_80193510);
    if ((DAT_8019311c & 1) != 0) {
      loader_entry_80129b80(DAT_80193514);
    }
    loader_entry_801299d4(9,0,0);
    loader_entry_8012973c(DAT_8019350c);
    if (DAT_80193118 != (code *)0x0) {
      uVar2 = 5;
      if (DAT_801934fc == 0) {
        uVar2 = 2;
      }
      (*DAT_80193118)(uVar2,param_2);
    }
  }
  return;
}



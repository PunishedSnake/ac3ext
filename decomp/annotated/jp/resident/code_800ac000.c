/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800ac5b0 */
/* listing expression. visible returns 0xffffffff / body: return 0xffffffff; */


undefined4 resident_return_0xffffffff_800ac5b0(void)

{
  return 0xffffffff;
}



/* 800ac5c8 */
/* existing catalogue symbol. invokes E03_OBJ_78 */


DRAWENV * SetDefDrawEnv(DRAWENV *env,int x,int y,int w,int h)

{
  int iVar1;
  DRAWENV *pDVar2;
  
  iVar1 = resident_get_video_mode_800a2d3c();
  (env->clip).x = (short)x;
  (env->clip).y = (short)y;
  (env->clip).w = (short)w;
  (env->tw).x = 0;
  (env->tw).y = 0;
  (env->tw).w = 0;
  (env->tw).h = 0;
  env->r0 = '\0';
  env->g0 = '\0';
  env->b0 = '\0';
  env->dtd = '\x01';
  (env->clip).h = (short)h;
  if (iVar1 != 0) {
    pDVar2 = (DRAWENV *)E03_OBJ_78();
    return pDVar2;
  }
  env->dfe = h < 0x101;
  env->ofs[0] = (short)x;
  env->ofs[1] = (short)y;
  env->tpage = 10;
  env->isbg = '\0';
  return env;
}



/* 800ac640 */
/* existing catalogue symbol. Purpose unresolved */


void E03_OBJ_78(void)

{
  undefined in_v0;
  int unaff_s1;
  undefined2 unaff_s3;
  undefined2 unaff_s4;
  
  *(undefined *)(unaff_s1 + 0x17) = in_v0;
  *(undefined2 *)(unaff_s1 + 8) = unaff_s3;
  *(undefined2 *)(unaff_s1 + 10) = unaff_s4;
  *(undefined2 *)(unaff_s1 + 0x14) = 10;
  *(undefined *)(unaff_s1 + 0x18) = 0;
  return;
}



/* 800ac688 */
/* existing catalogue symbol. Purpose unresolved */


DISPENV * SetDefDispEnv(DISPENV *env,int x,int y,int w,int h)

{
  (env->disp).x = (short)x;
  (env->disp).y = (short)y;
  (env->disp).w = (short)w;
  (env->screen).x = 0;
  (env->screen).y = 0;
  (env->screen).w = 0;
  (env->screen).h = 0;
  env->isrgb24 = '\0';
  env->isinter = '\0';
  env->pad1 = '\0';
  env->pad0 = '\0';
  (env->disp).h = (short)h;
  return env;
}



/* 800ac6c8 */
/* existing catalogue symbol. Purpose unresolved */


u_short GetTPage(int tp,int abr,int x,int y)

{
  return (ushort)((tp & 3U) << 7) | (ushort)((abr & 3U) << 5) | (ushort)((int)(y & 0x100U) >> 4) |
         (ushort)((int)(x & 0x3ffU) >> 6) | (ushort)((y & 0x200U) << 2);
}



/* 800ac708 */
/* existing catalogue symbol. body: return (ushort)(y << 6) | (ushort)(x >> 4) & 0x3f; */


u_short GetClut(int x,int y)

{
  return (ushort)(y << 6) | (ushort)(x >> 4) & 0x3f;
}



/* 800ac728 */
/* existing catalogue symbol. body: *(uint *)p0 = *p0 & 0xff000000 | (uint)p1 & 0xffffff; return; */


void CatPrim(void *p0,void *p1)

{
                    /* WARNING: Load size is inaccurate */
  *(uint *)p0 = *p0 & 0xff000000 | (uint)p1 & 0xffffff;
  return;
}



/* 800ac758 */
/* existing catalogue symbol. Purpose unresolved */


void SetDrawTPage(DR_TPAGE *p,int dfe,int dtd,int tpage)

{
  uint uVar1;
  uint uVar2;
  
  *(undefined *)((int)&p->tag + 3) = 1;
  uVar2 = 0xe1000000;
  if (dtd != 0) {
    uVar2 = 0xe1000200;
  }
  uVar1 = tpage & 0x9ff;
  if (dfe != 0) {
    uVar1 = uVar1 | 0x400;
  }
  p->code[0] = uVar2 | uVar1;
  return;
}



/* 800ac788 */
/* existing catalogue symbol. Purpose unresolved */


void SetDrawLoad(DR_LOAD *p,RECT *rect)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = ((int)rect->w * (int)rect->h + 1) / 2;
  iVar2 = uVar1 + 4;
  if (0xc < uVar1) {
    iVar2 = 0;
  }
  *(char *)((int)&p->tag + 3) = (char)iVar2;
  p->code[0] = 0xa0000000;
  p->code[1] = *(u_long *)rect;
  p->code[2] = *(u_long *)&rect->w;
  p->code[iVar2 + -1] = 0x1000000;
  return;
}



/* 800ac7f8 */
/* existing catalogue symbol. invokes P41_OBJ_8C */


void SetDrawMode(DR_MODE *p,int dfe,int dtd,int tpage,RECT *tw)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = 0xe1000000;
  *(undefined *)((int)&p->tag + 3) = 2;
  if (dtd != 0) {
    uVar2 = 0xe1000200;
  }
  uVar1 = tpage & 0x9ff;
  if (dfe != 0) {
    uVar1 = uVar1 | 0x400;
  }
  p->code[0] = uVar2 | uVar1;
  if (tw != (RECT *)0x0) {
    p->code[1] = (uint)(*(byte *)&tw->y >> 3) << 0xf |
                 (uint)(*(byte *)&tw->x >> 3) << 10 | 0xe2000000 | (-(int)tw->h & 0xf8U) << 2 |
                 (int)(-(int)tw->w & 0xffU) >> 3;
    P41_OBJ_8C();
    return;
  }
  p->code[1] = 0;
  return;
}



/* 800ac884 */
/* existing catalogue symbol. body: return; */


/* Possible DMYNOT1.OBJ/dmy_nothing1
   Possible VM_KEY_2.OBJ/KeyOnCheck
   Possible COMB_3.OBJ/ChangeClearSIO */

void P41_OBJ_8C(void)

{
  return;
}



/* 800ac898 */
/* existing catalogue symbol. invokes LIBPRESS_OBJ_2C0, ResetCallback */


void DecDCTReset(int mode)

{
  if (mode == 0) {
    ResetCallback();
  }
  LIBPRESS_OBJ_2C0(mode);
  return;
}



/* 800ac8cc */
/* existing catalogue symbol. loop */


DECDCTENV * DecDCTGetEnv(DECDCTENV *env)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  DECDCTENV *pDVar4;
  u_char *puVar5;
  short *psVar6;
  
  puVar3 = &DAT_800bbab8;
  iVar2 = 0xf;
  pDVar4 = env;
  do {
    uVar1 = *puVar3;
    puVar3 = puVar3 + 1;
    iVar2 = iVar2 + -1;
    *(undefined4 *)pDVar4->iq_y = uVar1;
    pDVar4 = (DECDCTENV *)(pDVar4->iq_y + 4);
  } while (iVar2 != -1);
  puVar5 = env->iq_c;
  puVar3 = &DAT_800bbaf8;
  iVar2 = 0xf;
  do {
    uVar1 = *puVar3;
    puVar3 = puVar3 + 1;
    iVar2 = iVar2 + -1;
    *(undefined4 *)puVar5 = uVar1;
    puVar5 = puVar5 + 4;
  } while (iVar2 != -1);
  psVar6 = env->dct;
  puVar3 = &DAT_800bbb3c;
  iVar2 = 0x1f;
  do {
    uVar1 = *puVar3;
    puVar3 = puVar3 + 1;
    iVar2 = iVar2 + -1;
    *(undefined4 *)psVar6 = uVar1;
    psVar6 = psVar6 + 2;
  } while (iVar2 != -1);
  return env;
}



/* 800ac958 */
/* existing catalogue symbol. loop / invokes LIBPRESS_OBJ_3B0 */


DECDCTENV * DecDCTPutEnv(DECDCTENV *env)

{
  undefined4 uVar1;
  int iVar2;
  DECDCTENV *pDVar3;
  u_char *puVar4;
  undefined4 *puVar5;
  
  puVar5 = &DAT_800bbab8;
  iVar2 = 0xf;
  pDVar3 = env;
  do {
    puVar4 = pDVar3->iq_y;
    pDVar3 = (DECDCTENV *)(pDVar3->iq_y + 4);
    iVar2 = iVar2 + -1;
    *puVar5 = *(undefined4 *)puVar4;
    puVar5 = puVar5 + 1;
  } while (iVar2 != -1);
  puVar5 = &DAT_800bbaf8;
  puVar4 = env->iq_c;
  iVar2 = 0xf;
  do {
    uVar1 = *(undefined4 *)puVar4;
    puVar4 = puVar4 + 4;
    iVar2 = iVar2 + -1;
    *puVar5 = uVar1;
    puVar5 = puVar5 + 1;
  } while (iVar2 != -1);
  LIBPRESS_OBJ_3B0(&DAT_800bbab4,0x20);
  LIBPRESS_OBJ_3B0(&DAT_800bbb38,0x20);
  return env;
}



/* 800ac9f0 */
/* existing catalogue symbol. invokes LIBPRESS_OBJ_188, LIBPRESS_OBJ_1B4, LIBPRESS_OBJ_3B0 */


void DecDCTin(u_long *buf,int mode)

{
  if ((mode & 1U) != 0) {
    LIBPRESS_OBJ_188();
    return;
  }
  *buf = *buf | 0x8000000;
  if ((mode & 2U) != 0) {
    LIBPRESS_OBJ_1B4();
    return;
  }
  *buf = *buf & 0xfdffffff;
  LIBPRESS_OBJ_3B0(buf,*(undefined2 *)buf);
  return;
}



/* 800aca20 */
/* existing catalogue symbol. invokes LIBPRESS_OBJ_1B4, LIBPRESS_OBJ_3B0 */


void LIBPRESS_OBJ_188(uint *param_1,uint param_2)

{
  uint in_v0;
  
  *param_1 = in_v0;
  if ((param_2 & 2) != 0) {
    LIBPRESS_OBJ_1B4();
    return;
  }
  *param_1 = *param_1 & 0xfdffffff;
  LIBPRESS_OBJ_3B0(param_1,*(undefined2 *)param_1);
  return;
}



/* 800aca4c */
/* existing catalogue symbol. invokes LIBPRESS_OBJ_3B0 */


void LIBPRESS_OBJ_1B4(undefined4 *param_1)

{
  undefined4 in_v0;
  
  *param_1 = in_v0;
  LIBPRESS_OBJ_3B0(param_1,*(undefined2 *)param_1);
  return;
}



/* 800aca6c */
/* existing catalogue symbol. invokes LIBPRESS_OBJ_440 / body: LIBPRESS_OBJ_440(); return; */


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

void DecDCTout(u_long *buf,int size)

{
  LIBPRESS_OBJ_440();
  return;
}



/* 800aca8c */
/* existing catalogue symbol. invokes LIBPRESS_OBJ_220, LIBPRESS_OBJ_4CC, LIBPRESS_OBJ_5F4 */


int DecDCTinSync(int mode)

{
  int iVar1;
  uint uVar2;
  
  if (mode == 0) {
    LIBPRESS_OBJ_4CC();
    iVar1 = LIBPRESS_OBJ_220();
    return iVar1;
  }
  uVar2 = LIBPRESS_OBJ_5F4();
  return uVar2 >> 0x1d & 1;
}



/* 800acab8 */
/* existing catalogue symbol. body: return; */


void LIBPRESS_OBJ_220(void)

{
  return;
}



/* 800acac8 */
/* existing catalogue symbol. invokes LIBPRESS_OBJ_268, LIBPRESS_OBJ_560 */


int DecDCToutSync(int mode)

{
  int iVar1;
  
  if (mode == 0) {
    LIBPRESS_OBJ_560();
    iVar1 = LIBPRESS_OBJ_268();
    return iVar1;
  }
  return *DAT_800bbbd8 >> 0x18 & 1;
}



/* 800acb00 */
/* existing catalogue symbol. body: return; */


void LIBPRESS_OBJ_268(void)

{
  return;
}



/* 800acb10 */
/* existing catalogue symbol. invokes DMACallback / body: int iVar1; iVar1 = DMACallback(0,func); return iVar1; */


int DecDCTinCallback(func *func)

{
  int iVar1;
  
  iVar1 = DMACallback(0,func);
  return iVar1;
}



/* 800acb34 */
/* existing catalogue symbol. invokes DMACallback / body: int iVar1; iVar1 = DMACallback(1,func); return iVar1; */


int DecDCToutCallback(func *func)

{
  int iVar1;
  
  iVar1 = DMACallback(1,func);
  return iVar1;
}



/* 800acb58 */
/* existing catalogue symbol. invokes LIBPRESS_OBJ_394, LIBPRESS_OBJ_3A0, LIBPRESS_OBJ_3B0 */


void LIBPRESS_OBJ_2C0(int param_1)

{
  if (param_1 == 0) {
    *DAT_800bbbf8 = 0x80000000;
    *DAT_800bbbcc = 0;
    *DAT_800bbbd8 = 0;
    *DAT_800bbbf8 = 0x60000000;
    LIBPRESS_OBJ_3B0(&DAT_800bbab4,0x20);
    LIBPRESS_OBJ_3B0(&DAT_800bbb38,0x20);
    LIBPRESS_OBJ_3A0();
    return;
  }
  if (param_1 != 1) {
    LIBPRESS_OBJ_394();
    return;
  }
  *DAT_800bbbf8 = 0x80000000;
  *DAT_800bbbcc = 0;
  *DAT_800bbbd8 = 0;
  *DAT_800bbbf8 = 0x60000000;
  LIBPRESS_OBJ_3A0();
  return;
}



/* 800acc2c */
/* existing catalogue symbol. invokes printf / body: printf(s_MDEC_rest_bad_option__d__800253c4); */


void LIBPRESS_OBJ_394(void)

{
                    /* WARNING: Subroutine does not return */
  printf(s_MDEC_rest_bad_option__d__800253c4);
}



/* 800acc38 */
/* existing catalogue symbol. body: return; */


void LIBPRESS_OBJ_3A0(void)

{
  return;
}



/* 800acc48 */
/* existing catalogue symbol. invokes LIBPRESS_OBJ_4CC */


void LIBPRESS_OBJ_3B0(undefined4 *param_1,uint param_2)

{
  LIBPRESS_OBJ_4CC();
  *DAT_800bbbfc = *DAT_800bbbfc | 0x88;
  *DAT_800bbbc4 = (int)(param_1 + 1);
  *DAT_800bbbc8 = (param_2 >> 5) << 0x10 | 0x20;
  *DAT_800bbbf4 = *param_1;
  *DAT_800bbbcc = 0x1000201;
  return;
}



/* 800accd8 */
/* existing catalogue symbol. invokes LIBPRESS_OBJ_560 */


void LIBPRESS_OBJ_440(undefined4 param_1,uint param_2)

{
  LIBPRESS_OBJ_560();
  *DAT_800bbbfc = *DAT_800bbbfc | 0x88;
  *DAT_800bbbd8 = 0;
  *DAT_800bbbd0 = param_1;
  *DAT_800bbbd4 = (param_2 >> 5) << 0x10 | 0x20;
  *DAT_800bbbd8 = 0x1000200;
  return;
}



/* 800acd64 */
/* existing catalogue symbol. loop / visible returns 0 / invokes LIBPRESS_OBJ_550, LIBPRESS_OBJ_60C */


undefined4 LIBPRESS_OBJ_4CC(void)

{
  uint uVar1;
  undefined4 uVar2;
  int local_10;
  
  local_10 = 0x100000;
  uVar1 = *DAT_800bbbf8;
  while( true ) {
    if ((uVar1 & 0x20000000) == 0) {
      return 0;
    }
    local_10 = local_10 + -1;
    if (local_10 == -1) break;
    uVar1 = *DAT_800bbbf8;
  }
  LIBPRESS_OBJ_60C(s_MDEC_in_sync_800253e0);
  uVar2 = LIBPRESS_OBJ_550();
  return uVar2;
}



/* 800acde8 */
/* existing catalogue symbol. body: return; */


void LIBPRESS_OBJ_550(void)

{
  return;
}



/* 800acdf8 */
/* existing catalogue symbol. loop / visible returns 0 / invokes LIBPRESS_OBJ_5E4, LIBPRESS_OBJ_60C */


undefined4 LIBPRESS_OBJ_560(void)

{
  uint uVar1;
  undefined4 uVar2;
  int local_10;
  
  local_10 = 0x100000;
  uVar1 = *DAT_800bbbd8;
  while( true ) {
    if ((uVar1 & 0x1000000) == 0) {
      return 0;
    }
    local_10 = local_10 + -1;
    if (local_10 == -1) break;
    uVar1 = *DAT_800bbbd8;
  }
  LIBPRESS_OBJ_60C(s_MDEC_out_sync_800253f0);
  uVar2 = LIBPRESS_OBJ_5E4();
  return uVar2;
}



/* 800ace7c */
/* existing catalogue symbol. body: return; */


void LIBPRESS_OBJ_5E4(void)

{
  return;
}



/* 800ace8c */
/* existing catalogue symbol. body: return *DAT_800bbbf8; */


undefined4 LIBPRESS_OBJ_5F4(void)

{
  return *DAT_800bbbf8;
}



/* 800acea4 */
/* existing catalogue symbol. invokes printf / body: printf(s__s_timeout__80025400,param_1); */


void LIBPRESS_OBJ_60C(undefined4 param_1)

{
                    /* WARNING: Subroutine does not return */
  printf(s__s_timeout__80025400,param_1);
}



/* 800acec0 */
/* unresolved. visible returns 0 */


undefined4 resident_entry_800acec0(void)

{
  *DAT_800bbbf8 = 0x80000000;
  *DAT_800bbbcc = 0;
  *DAT_800bbbd8 = 0;
  *DAT_800bbbf8 = 0x60000000;
  return 0;
}



/* 800acf28 */
/* existing catalogue symbol. Purpose unresolved */


int DecDCTvlcSize2(int size)

{
  int iVar1;
  
  iVar1 = DAT_800bbc04;
  if (0 < size + -1) {
    DAT_800bbc04 = size << 1;
    return iVar1;
  }
  DAT_800bbc04 = 0xffffff;
  return iVar1;
}



/* 800acf58 */
/* existing catalogue symbol. loop / visible returns 0, 1 */


int DecDCTvlc2(u_long *bs,u_long *buf,u_short *table)

{
  bool bVar1;
  ushort uVar2;
  u_long *puVar3;
  undefined2 *puVar4;
  u_short *puVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  u_long *puVar9;
  undefined2 *puVar10;
  undefined2 *puVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  int iVar15;
  uint uVar16;
  undefined2 *puVar17;
  int iVar18;
  int iVar19;
  int iVar20;
  
  if (bs != (u_long *)0x0) {
    iVar18 = 0;
    iVar19 = 0;
    iVar20 = 0;
    puVar17 = (undefined2 *)((int)buf + DAT_800bbc04 * 2);
    uVar6 = *bs;
    iVar15 = (uint)*(ushort *)(bs + 1) << 10;
    uVar16 = (uint)(-1 < (int)(*(ushort *)((int)bs + 6) - 3));
    puVar9 = bs + 3;
    uVar7 = CONCAT22(*(undefined2 *)(bs + 2),*(undefined2 *)((int)bs + 10));
    uVar8 = 0;
    *buf = uVar6;
    DAT_800bbc2c = buf + (uVar6 & 0xffff) + 1;
    puVar10 = (undefined2 *)((int)buf + 2);
    goto VLC_C_OBJ_F4;
  }
  puVar17 = DAT_800bbc0c + DAT_800bbc04;
  uVar6 = DAT_800bbc10;
  uVar8 = DAT_800bbc14;
  puVar9 = DAT_800bbc08;
  puVar4 = DAT_800bbc0c;
  iVar15 = DAT_800bbc18;
  uVar16 = DAT_800bbc1c;
  iVar18 = DAT_800bbc20;
  iVar19 = DAT_800bbc24;
  iVar20 = DAT_800bbc28;
VLC_C_OBJ_210:
  do {
    while( true ) {
      puVar11 = puVar4;
      uVar12 = *(uint *)(table + (uVar6 >> 0x13) * 4 + 0x400);
      if (uVar12 == 0) {
        uVar6 = uVar6 << 8;
        uVar7 = uVar8 + 8;
        uVar8 = uVar7 & 0xf;
        if ((uVar7 & 0x10) != 0) {
          uVar2 = *(ushort *)puVar9;
          puVar9 = (u_long *)((int)puVar9 + 2);
          uVar6 = uVar6 | (uint)uVar2 << uVar8;
        }
        uVar12 = *(uint *)(table + (uVar6 >> 0x17) * 2 + 0x8400);
        uVar14 = 0;
      }
      else {
        uVar14 = *(uint *)((int)(table + (uVar6 >> 0x13) * 4 + 0x400) + 4);
      }
      uVar6 = uVar6 << (uVar12 & 0x1f);
      uVar7 = uVar8 + (uVar12 & 0xff);
      uVar8 = uVar7 & 0xf;
      if ((uVar7 & 0x10) != 0) {
        uVar2 = *(ushort *)puVar9;
        puVar9 = (u_long *)((int)puVar9 + 2);
        uVar6 = uVar6 | (uint)uVar2 << uVar8;
      }
      puVar10 = puVar11;
      if (uVar12 >> 0x10 != 0x7c1f) break;
VLC_C_OBJ_2F4:
      *puVar10 = (short)(uVar6 >> 0x10);
      uVar2 = *(ushort *)puVar9;
      puVar9 = (u_long *)((int)puVar9 + 2);
      uVar6 = uVar6 << 0x10 | (uint)uVar2 << uVar8;
      puVar4 = puVar10 + 1;
    }
    *puVar11 = (short)(uVar12 >> 0x10);
    uVar7 = uVar6;
    if (uVar12 >> 0x10 != 0xfe00) {
      puVar10 = puVar11 + 1;
      puVar4 = puVar10;
      if (uVar14 == 0) goto VLC_C_OBJ_210;
      if ((uVar14 & 0xffff) == 0x7c1f) goto VLC_C_OBJ_2F4;
      *puVar10 = (short)uVar14;
      if ((uVar14 & 0xffff) != 0xfe00) {
        uVar12 = uVar14 >> 0x10;
        puVar10 = puVar11 + 2;
        puVar4 = puVar10;
        if (uVar12 == 0) goto VLC_C_OBJ_210;
        if (uVar12 == 0x7c1f) goto VLC_C_OBJ_2F4;
        *puVar10 = (short)(uVar14 >> 0x10);
        if (uVar12 != 0xfe00) {
          puVar4 = puVar11 + 3;
          goto VLC_C_OBJ_210;
        }
      }
    }
VLC_C_OBJ_F4:
    puVar3 = DAT_800bbc2c;
    if (uVar16 == 0) {
      if (uVar7 >> 0x16 == 0x1ff) goto VLC_C_OBJ_328;
      uVar6 = uVar7 << 10;
      uVar12 = uVar8 + 10;
      uVar8 = uVar12 & 0xf;
      if ((uVar12 & 0x10) != 0) {
        uVar2 = *(ushort *)puVar9;
        puVar9 = (u_long *)((int)puVar9 + 2);
        uVar6 = uVar6 | (uint)uVar2 << uVar8;
      }
      puVar10[1] = (ushort)iVar15 | (ushort)(uVar7 >> 0x16);
    }
    else {
      if (uVar7 >> 0x16 == 0x3ff) {
VLC_C_OBJ_328:
        while (puVar10 = puVar10 + 1, (int)puVar10 - (int)puVar3 < 0) {
          *puVar10 = 0xfe00;
        }
        return 0;
      }
      puVar5 = table + 0x200;
      if (-1 < (int)(uVar16 - 3)) {
        puVar5 = table;
      }
      uVar12 = (uint)puVar5[(uVar7 >> 0x18) * 2];
      uVar13 = (uint)(puVar5 + (uVar7 >> 0x18) * 2)[1];
      uVar14 = 0;
      uVar6 = uVar7 << (uVar12 & 0x1f);
      if (uVar13 != 0) {
        uVar14 = uVar6 >> (0x20 - uVar13 & 0x1f);
        bVar1 = -1 < (int)uVar6;
        uVar6 = uVar6 << (uVar13 & 0x1f);
        if (bVar1) {
          uVar14 = uVar14 - (0xffffffffU >> (0x20 - uVar13 & 0x1f));
        }
        uVar8 = uVar8 + uVar13;
      }
      uVar12 = uVar8 + uVar12;
      uVar8 = uVar12 & 0xf;
      if ((uVar12 & 0x10) != 0) {
        uVar2 = *(ushort *)puVar9;
        puVar9 = (u_long *)((int)puVar9 + 2);
        uVar6 = uVar6 | (uint)uVar2 << uVar8;
      }
      uVar7 = iVar20 + uVar14;
      if ((int)(uVar16 - 2) < 1) {
        uVar7 = iVar19 + uVar14;
        if (uVar16 == 2) {
          iVar19 = iVar19 + uVar14;
        }
        else {
          uVar7 = iVar18 + uVar14;
          iVar18 = iVar18 + uVar14;
        }
      }
      else {
        iVar20 = iVar20 + uVar14;
      }
      bVar1 = uVar16 == 6;
      puVar10[1] = (ushort)iVar15 | (ushort)((uVar7 & 0xff) << 2);
      uVar16 = uVar16 + 1;
      if (bVar1) {
        uVar16 = 1;
      }
    }
    puVar4 = puVar10 + 2;
    if (-1 < (int)puVar10 + (2 - (int)puVar17)) {
      DAT_800bbc08 = puVar9;
      DAT_800bbc0c = puVar10 + 2;
      DAT_800bbc10 = uVar6;
      DAT_800bbc14 = uVar8;
      DAT_800bbc18 = iVar15;
      DAT_800bbc1c = uVar16;
      DAT_800bbc20 = iVar18;
      DAT_800bbc24 = iVar19;
      DAT_800bbc28 = iVar20;
      return 1;
    }
  } while( true );
}



/* 800ad2a8 */
/* existing catalogue symbol. loop / invokes BUILD_OBJ_AC */


void DecDCTvlcBuild(u_short *table)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  ushort *puVar4;
  int iVar5;
  byte *pbVar6;
  byte *pbVar7;
  
  iVar3 = 0;
  pbVar6 = &DAT_800bbc34;
  do {
    uVar2 = (uint)*pbVar6;
    pbVar7 = pbVar6 + 1;
    if (uVar2 < 0xf0) {
      if (iVar3 == 0) {
        do {
          bVar1 = *pbVar7;
          pbVar7 = pbVar7 + 1;
          uVar2 = uVar2 - 1;
          *(byte *)table = bVar1;
          table = (u_short *)((int)table + 1);
        } while (-1 < (int)uVar2);
        BUILD_OBJ_AC();
        return;
      }
      do {
        uVar2 = uVar2 - 1;
        *(undefined *)table = *(undefined *)((int)table - iVar3);
        table = (u_short *)((int)table + 1);
      } while (-1 < (int)uVar2);
      BUILD_OBJ_AC();
      return;
    }
    iVar3 = 0;
    if (uVar2 != 0xf0) {
      bVar1 = *pbVar7;
      pbVar7 = pbVar6 + 2;
      iVar3 = CONCAT11(*pbVar6,bVar1) - 0xf0ff;
    }
    iVar5 = 4;
    pbVar6 = pbVar7;
  } while (iVar3 != 0xf00);
  puVar4 = table + 4;
  do {
    iVar5 = iVar5 + 1;
    *puVar4 = *puVar4 ^ puVar4[-4];
    puVar4 = puVar4 + 1;
  } while (iVar5 < 0x8800);
  return;
}



/* 800ad354 */
/* existing catalogue symbol. loop / invokes BUILD_OBJ_AC */


void BUILD_OBJ_AC(int param_1,undefined4 param_2,byte *param_3,byte *param_4)

{
  byte bVar1;
  uint uVar2;
  int in_v1;
  ushort *puVar3;
  int iVar4;
  byte *pbVar5;
  int in_t0;
  int in_t1;
  uint in_t2;
  
  while( true ) {
    pbVar5 = param_4;
    iVar4 = 4;
    if (in_v1 == in_t1) {
      puVar3 = (ushort *)(param_1 + 8);
      do {
        iVar4 = iVar4 + 1;
        *puVar3 = *puVar3 ^ puVar3[-4];
        puVar3 = puVar3 + 1;
      } while (iVar4 < 0x8800);
      return;
    }
    uVar2 = (uint)*pbVar5;
    param_4 = pbVar5 + 1;
    if (uVar2 < 0xf0) break;
    in_v1 = 0;
    if (uVar2 != in_t2) {
      in_v1 = (uint)CONCAT11(*pbVar5,*param_4) + in_t0;
      param_4 = pbVar5 + 2;
    }
  }
  if (in_v1 != 0) {
    do {
      uVar2 = uVar2 - 1;
      *param_3 = param_3[-in_v1];
      param_3 = param_3 + 1;
    } while (-1 < (int)uVar2);
    BUILD_OBJ_AC();
    return;
  }
  do {
    bVar1 = *param_4;
    param_4 = param_4 + 1;
    uVar2 = uVar2 - 1;
    *param_3 = bVar1;
    param_3 = param_3 + 1;
  } while (-1 < (int)uVar2);
  BUILD_OBJ_AC();
  return;
}



/* 800ad398 */
/* unresolved. body: return *param_1; */


/* Possible DCT002.OBJ/DecDCTBufSize */

undefined2 resident_entry_800ad398(undefined2 *param_1)

{
  return *param_1;
}



/* 800ad3a8 */
/* existing catalogue symbol. body: (*(code *)&LAB_000000a0)(); return; */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void _bu_init(void)

{
  (*(code *)&LAB_000000a0)();
  return;
}



/* 800ad3b8 */
/* existing catalogue symbol. body: long lVar1; lVar1 = (*(code *)&LAB_000000a0)(); return lVar1; */


long _card_info(long chan)

{
  long lVar1;
  
  lVar1 = (*(code *)&LAB_000000a0)();
  return lVar1;
}



/* 800ad3c8 */
/* existing catalogue symbol. body: long lVar1; lVar1 = (*(code *)&LAB_000000a0)(); return lVar1; */


long _card_load(long chan)

{
  long lVar1;
  
  lVar1 = (*(code *)&LAB_000000a0)();
  return lVar1;
}



/* 800ad3d8 */
/* existing catalogue symbol. invokes _card_write, _new_card */


long _card_clear(long chan)

{
  long lVar1;
  
  _new_card();
  lVar1 = _card_write(chan,0x3f,(uchar *)0x0);
  return lVar1;
}



/* 800ad418 */
/* existing catalogue symbol. body: long lVar1; lVar1 = (*(code *)&SUB_000000b0)(); return lVar1; */


long _card_write(long chan,long block,uchar *buf)

{
  long lVar1;
  
  lVar1 = (*(code *)&SUB_000000b0)();
  return lVar1;
}



/* 800ad428 */
/* existing catalogue symbol. body: (*(code *)&SUB_000000b0)(); return; */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void _new_card(void)

{
  (*(code *)&SUB_000000b0)();
  return;
}



/* 800ad438 */
/* existing catalogue symbol. invokes ChangeClearPAD, InitCARD2, VSync, _copy_memcard_patch, _patch_card, _patch_card2, _patch_card_info */


void InitCARD(long val)

{
  int iVar1;
  int iVar2;
  
  ChangeClearPAD(0);
  VSync(0);
  iVar1 = resident_entry_800af3b8();
  iVar2 = resident_api_read_init_pad_flag_800af8b4();
  if (iVar2 == 0) {
    val = 0;
  }
  InitCARD2(val);
  _copy_memcard_patch();
  _patch_card();
  _patch_card2();
  _patch_card_info();
  if (iVar1 == 1) {
    resident_entry_800af3c8();
  }
  return;
}



/* 800ad4c8 */
/* existing catalogue symbol. visible returns 0 / invokes ChangeClearPAD, StartCARD2 */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */

long StartCARD(void)

{
  int iVar1;
  
  iVar1 = resident_entry_800af3b8();
  StartCARD2();
  ChangeClearPAD(0);
  if (iVar1 == 1) {
    resident_entry_800af3c8();
  }
  return 0;
}



/* 800ad510 */
/* existing catalogue symbol. visible returns 0 / invokes StopCARD2 / body: StopCARD2(); FUN_800ad788(); return 0; */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */

long StopCARD(void)

{
  StopCARD2();
  resident_entry_800ad788();
  return 0;
}



/* 800ad538 */
/* existing catalogue symbol. body: (*(code *)&SUB_000000b0)(); return; */


void InitCARD2(void)

{
  (*(code *)&SUB_000000b0)();
  return;
}



/* 800ad548 */
/* existing catalogue symbol. body: (*(code *)&SUB_000000b0)(); return; */


void StartCARD2(void)

{
  (*(code *)&SUB_000000b0)();
  return;
}



/* 800ad558 */
/* existing catalogue symbol. body: (*(code *)&SUB_000000b0)(); return; */


void StopCARD2(void)

{
  (*(code *)&SUB_000000b0)();
  return;
}



/* 800ad568 */
/* existing catalogue symbol. invokes FlushCache */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void _patch_card_info(void)

{
  int iVar1;
  undefined4 unaff_retaddr;
  
  _DAT_800cbc78 = unaff_retaddr;
  iVar1 = (*(code *)&SUB_000000b0)();
  *(undefined4 *)(*(int *)(iVar1 + 0x16c) + 0x1988) = 0;
  FlushCache();
  return;
}



/* 800ad5ac */
/* existing catalogue symbol. loop */


void PATCH_OBJ_44(void)

{
  ushort in_v0;
  int in_v1;
  int iVar1;
  
  *(ushort *)(in_v1 + 10) = *(ushort *)(in_v1 + 10) | in_v0 | 0x12;
  iVar1 = 0x28;
  do {
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  return;
}



/* 800ad5d8 */
/* upstream candidate. loop / indirect call expression */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_card_tpl_wait_800ad5d8(void)

{
  int in_v1;
  
  if ((*(uint *)(in_v1 + 0x1074) & 0x80) != 0) {
    do {
    } while ((*(uint *)(in_v1 + 0x1044) & 0x80) != 0);
                    /* WARNING: Could not recover jumptable at 0x800ad60c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*_DAT_0000dffc)();
    return;
  }
  return;
}



/* 800ad61c */
/* existing catalogue symbol. body: (*(code *)&LAB_a000dfac)(); return; */


void PATCH_OBJ_B4(void)

{
  (*(code *)&LAB_a000dfac)();
  return;
}



/* 800ad644 */
/* existing catalogue symbol. loop / invokes FlushCache */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void _patch_card(void)

{
  int iVar1;
  code *pcVar2;
  undefined4 unaff_retaddr;
  
  _DAT_800cbc78 = unaff_retaddr;
  resident_entry_800af3b8();
  iVar1 = (*(code *)&SUB_000000b0)();
  _DAT_0000dffc =
       (undefined4 *)
       (*(int *)(*(int *)(iVar1 + 0x18) + 0x70) * 0x10000 +
        (*(uint *)(*(int *)(iVar1 + 0x18) + 0x74) & 0xffff) + 0x28);
  pcVar2 = PATCH_OBJ_B4;
  do {
    *_DAT_0000dffc = *(undefined4 *)pcVar2;
    pcVar2 = (code *)((int)pcVar2 + 4);
    _DAT_0000dffc = _DAT_0000dffc + 1;
  } while ((undefined4 *)pcVar2 != &PATCH_OBJ_C8);
  FlushCache();
  return;
}



/* 800ad6d8 */
/* existing catalogue symbol. loop / invokes FlushCache */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void _patch_card2(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 unaff_retaddr;
  
  _DAT_800cbc78 = unaff_retaddr;
  resident_entry_800af3b8();
  iVar1 = (*(code *)&SUB_000000b0)();
  iVar1 = *(int *)(iVar1 + 0x16c);
  puVar2 = &PATCH_OBJ_C8;
  do {
    *(undefined4 *)(iVar1 + 0x9c8) = *puVar2;
    puVar2 = puVar2 + 1;
    iVar1 = iVar1 + 4;
  } while (puVar2 != (undefined4 *)_patch_card);
  FlushCache();
  return;
}



/* 800ad748 */
/* existing catalogue symbol. loop */


void _copy_memcard_patch(void)

{
  undefined4 *puVar1;
  code *pcVar2;
  
  puVar1 = (undefined4 *)&DAT_0000df80;
  pcVar2 = PATCH_OBJ_44;
  do {
    *puVar1 = *(undefined4 *)pcVar2;
    pcVar2 = (code *)((int)pcVar2 + 4);
    puVar1 = puVar1 + 1;
  } while (pcVar2 != PATCH_OBJ_B4);
  return;
}



/* 800ad788 */
/* unresolved. loop / invokes FlushCache */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Possible END.OBJ/_ExitCard */

void resident_entry_800ad788(void)

{
  int iVar1;
  code *pcVar2;
  undefined4 unaff_retaddr;
  
  _DAT_800cbc88 = unaff_retaddr;
  resident_entry_800af3b8();
  iVar1 = (*(code *)&SUB_000000b0)();
  iVar1 = *(int *)(iVar1 + 0x18);
  pcVar2 = resident_entry_800ad7f8;
  do {
    *(undefined4 *)(iVar1 + 0x70) = *(undefined4 *)pcVar2;
    pcVar2 = (code *)((int)pcVar2 + 4);
    iVar1 = iVar1 + 4;
  } while ((undefined4 *)pcVar2 != (undefined4 *)0x800ad804);
  FlushCache();
  resident_entry_800af3c8();
  return;
}



/* 800ad7f8 */
/* unresolved. loop / visible returns 0 / invokes _card_load, _card_read, _card_status, _card_write, _new_card, bzero */


/* WARNING: Removing unreachable block (ram,0x800ad990) */
/* WARNING: Removing unreachable block (ram,0x800ada60) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Possible END.OBJ/END_OBJ_70 */

undefined4 resident_entry_800ad7f8(long param_1)

{
  byte bVar1;
  byte bVar2;
  long lVar3;
  uint uVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  byte *pbVar8;
  bool bVar9;
  int iVar10;
  undefined4 *puVar11;
  
  iVar10 = 0;
  puVar11 = (undefined4 *)&DAT_800cbc98;
  while( true ) {
    bzero(&DAT_800cbed8,0x80);
    bzero((uchar *)puVar11,0x20);
    iVar6 = iVar10 * 0x20;
    *(undefined4 *)(&DAT_800cbc98 + iVar6) = 0xa0;
    *(undefined4 *)(&DAT_800cbc9c + iVar6) = 0;
    *(undefined2 *)(&DAT_800cbca0 + iVar6) = 0xffff;
    _DAT_800cbed8 = *puVar11;
    _DAT_800cbedc = puVar11[1];
    _DAT_800cbee0 = puVar11[2];
    _DAT_800cbee4 = puVar11[3];
    _DAT_800cbee8 = puVar11[4];
    _DAT_800cbeec = puVar11[5];
    _DAT_800cbef0 = puVar11[6];
    _DAT_800cbef4 = puVar11[7];
    bVar2 = 0;
    iVar6 = 0x7e;
    pbVar8 = &DAT_800cbed8;
    do {
      bVar1 = *pbVar8;
      pbVar8 = pbVar8 + 1;
      iVar6 = iVar6 + -1;
      bVar2 = bVar2 ^ bVar1;
    } while (-1 < iVar6);
    *pbVar8 = bVar2;
    iVar6 = param_1 >> 4;
    _new_card();
    lVar3 = _card_write(param_1,iVar10 + 1,&DAT_800cbed8);
    bVar9 = false;
    if (lVar3 == 1) {
      do {
        uVar4 = _card_status(iVar6);
        bVar9 = true;
      } while ((uVar4 & 1) == 0);
    }
    iVar10 = iVar10 + 1;
    if (!bVar9) break;
    puVar11 = puVar11 + 8;
    if (0xe < iVar10) {
      iVar10 = 0;
      puVar11 = (undefined4 *)&DAT_800cbe78;
      while( true ) {
        *puVar11 = 0xffffffff;
        bzero(&DAT_800cbed8,0x80);
        _DAT_800cbed8 = *puVar11;
        bVar2 = 0;
        iVar7 = 0x7e;
        pbVar8 = &DAT_800cbed8;
        do {
          bVar1 = *pbVar8;
          pbVar8 = pbVar8 + 1;
          iVar7 = iVar7 + -1;
          bVar2 = bVar2 ^ bVar1;
        } while (-1 < iVar7);
        *pbVar8 = bVar2;
        _new_card();
        lVar3 = _card_write(param_1,iVar10 + 0x10,&DAT_800cbed8);
        bVar9 = false;
        if (lVar3 == 1) {
          do {
            uVar4 = _card_status(iVar6);
            bVar9 = true;
          } while ((uVar4 & 1) == 0);
        }
        iVar10 = iVar10 + 1;
        if (!bVar9) break;
        puVar11 = puVar11 + 1;
        if (0x13 < iVar10) {
          pbVar8 = &DAT_800cbed8;
          bzero(&DAT_800cbed8,0x80);
          bVar2 = 0;
          iVar10 = 0x7e;
          _DAT_800cbed8 = CONCAT22(DAT_800cbed8_2,0x434d);
          do {
            bVar1 = *pbVar8;
            pbVar8 = pbVar8 + 1;
            iVar10 = iVar10 + -1;
            bVar2 = bVar2 ^ bVar1;
          } while (-1 < iVar10);
          *pbVar8 = bVar2;
          _new_card();
          lVar3 = _card_write(param_1,0,&DAT_800cbed8);
          bVar9 = false;
          if (lVar3 == 1) {
            do {
              uVar4 = _card_status(iVar6);
              bVar9 = true;
            } while ((uVar4 & 1) == 0);
          }
          uVar5 = 0;
          if (bVar9) {
            bzero(&DAT_800cbed8,0x80);
            _new_card();
            lVar3 = _card_read(param_1,0,&DAT_800cbed8);
            bVar9 = false;
            if (lVar3 == 1) {
              do {
                uVar4 = _card_status(iVar6);
                bVar9 = true;
              } while ((uVar4 & 1) == 0);
            }
            uVar5 = 0;
            if (bVar9) {
              _new_card();
              lVar3 = _card_load(param_1);
              uVar5 = 0;
              if (lVar3 == 1) {
                do {
                  uVar4 = _card_status(iVar6);
                  uVar5 = 1;
                } while ((uVar4 & 1) == 0);
              }
            }
          }
          return uVar5;
        }
      }
      return 0;
    }
  }
  return 0;
}



/* 800ad808 */
/* unresolved. loop / visible returns 0 / invokes _card_load, _card_read, _card_status, _card_write, _new_card, bzero */


/* WARNING: Removing unreachable block (ram,0x800ad990) */
/* WARNING: Removing unreachable block (ram,0x800ada60) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_entry_800ad808(long param_1)

{
  byte bVar1;
  byte bVar2;
  long lVar3;
  uint uVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  byte *pbVar8;
  bool bVar9;
  int iVar10;
  undefined4 *puVar11;
  
  iVar10 = 0;
  puVar11 = (undefined4 *)&DAT_800cbc98;
  while( true ) {
    bzero(&DAT_800cbed8,0x80);
    bzero((uchar *)puVar11,0x20);
    iVar6 = iVar10 * 0x20;
    *(undefined4 *)(&DAT_800cbc98 + iVar6) = 0xa0;
    *(undefined4 *)(&DAT_800cbc9c + iVar6) = 0;
    *(undefined2 *)(&DAT_800cbca0 + iVar6) = 0xffff;
    _DAT_800cbed8 = *puVar11;
    _DAT_800cbedc = puVar11[1];
    _DAT_800cbee0 = puVar11[2];
    _DAT_800cbee4 = puVar11[3];
    _DAT_800cbee8 = puVar11[4];
    _DAT_800cbeec = puVar11[5];
    _DAT_800cbef0 = puVar11[6];
    _DAT_800cbef4 = puVar11[7];
    bVar2 = 0;
    iVar6 = 0x7e;
    pbVar8 = &DAT_800cbed8;
    do {
      bVar1 = *pbVar8;
      pbVar8 = pbVar8 + 1;
      iVar6 = iVar6 + -1;
      bVar2 = bVar2 ^ bVar1;
    } while (-1 < iVar6);
    *pbVar8 = bVar2;
    iVar6 = param_1 >> 4;
    _new_card();
    lVar3 = _card_write(param_1,iVar10 + 1,&DAT_800cbed8);
    bVar9 = false;
    if (lVar3 == 1) {
      do {
        uVar4 = _card_status(iVar6);
        bVar9 = true;
      } while ((uVar4 & 1) == 0);
    }
    iVar10 = iVar10 + 1;
    if (!bVar9) break;
    puVar11 = puVar11 + 8;
    if (0xe < iVar10) {
      iVar10 = 0;
      puVar11 = (undefined4 *)&DAT_800cbe78;
      while( true ) {
        *puVar11 = 0xffffffff;
        bzero(&DAT_800cbed8,0x80);
        _DAT_800cbed8 = *puVar11;
        bVar2 = 0;
        iVar7 = 0x7e;
        pbVar8 = &DAT_800cbed8;
        do {
          bVar1 = *pbVar8;
          pbVar8 = pbVar8 + 1;
          iVar7 = iVar7 + -1;
          bVar2 = bVar2 ^ bVar1;
        } while (-1 < iVar7);
        *pbVar8 = bVar2;
        _new_card();
        lVar3 = _card_write(param_1,iVar10 + 0x10,&DAT_800cbed8);
        bVar9 = false;
        if (lVar3 == 1) {
          do {
            uVar4 = _card_status(iVar6);
            bVar9 = true;
          } while ((uVar4 & 1) == 0);
        }
        iVar10 = iVar10 + 1;
        if (!bVar9) break;
        puVar11 = puVar11 + 1;
        if (0x13 < iVar10) {
          pbVar8 = &DAT_800cbed8;
          bzero(&DAT_800cbed8,0x80);
          bVar2 = 0;
          iVar10 = 0x7e;
          _DAT_800cbed8 = CONCAT22(DAT_800cbed8_2,0x434d);
          do {
            bVar1 = *pbVar8;
            pbVar8 = pbVar8 + 1;
            iVar10 = iVar10 + -1;
            bVar2 = bVar2 ^ bVar1;
          } while (-1 < iVar10);
          *pbVar8 = bVar2;
          _new_card();
          lVar3 = _card_write(param_1,0,&DAT_800cbed8);
          bVar9 = false;
          if (lVar3 == 1) {
            do {
              uVar4 = _card_status(iVar6);
              bVar9 = true;
            } while ((uVar4 & 1) == 0);
          }
          uVar5 = 0;
          if (bVar9) {
            bzero(&DAT_800cbed8,0x80);
            _new_card();
            lVar3 = _card_read(param_1,0,&DAT_800cbed8);
            bVar9 = false;
            if (lVar3 == 1) {
              do {
                uVar4 = _card_status(iVar6);
                bVar9 = true;
              } while ((uVar4 & 1) == 0);
            }
            uVar5 = 0;
            if (bVar9) {
              _new_card();
              lVar3 = _card_load(param_1);
              uVar5 = 0;
              if (lVar3 == 1) {
                do {
                  uVar4 = _card_status(iVar6);
                  uVar5 = 1;
                } while ((uVar4 & 1) == 0);
              }
            }
          }
          return uVar5;
        }
      }
      return 0;
    }
  }
  return 0;
}



/* 800adbc8 */
/* existing catalogue symbol. body: long lVar1; lVar1 = (*(code *)&SUB_000000b0)(); return lVar1; */


long _card_read(long chan,long block,uchar *buf)

{
  long lVar1;
  
  lVar1 = (*(code *)&SUB_000000b0)();
  return lVar1;
}



/* 800adbd8 */
/* existing catalogue symbol. body: long lVar1; lVar1 = (*(code *)&SUB_000000b0)(); return lVar1; */


long _card_status(long drv)

{
  long lVar1;
  
  lVar1 = (*(code *)&SUB_000000b0)();
  return lVar1;
}



/* 800adbe8 */
/* existing catalogue symbol. loop / invokes BZERO_OBJ_28 */


void * bzero(uchar *param_1,int param_2)

{
  void *pvVar1;
  uchar *puVar2;
  uchar *puVar3;
  
  puVar2 = (uchar *)0x0;
  if (param_1 != (uchar *)0x0) {
    puVar3 = param_1;
    if (param_2 < 1) {
      pvVar1 = (void *)BZERO_OBJ_28();
      return pvVar1;
    }
    do {
      *puVar3 = '\0';
      param_2 = param_2 + -1;
      puVar3 = puVar3 + 1;
      puVar2 = param_1;
    } while (0 < param_2);
  }
  return puVar2;
}



/* 800adc10 */
/* existing catalogue symbol. body: return; */


void BZERO_OBJ_28(void)

{
  return;
}



/* 800adc18 */
/* upstream candidate. Purpose unresolved */


int resident_libc_toupper_800adc18(byte param_1)

{
  if (((&DAT_800bca55)[param_1] & 2) != 0) {
    param_1 = param_1 - 0x20;
  }
  return (int)(char)param_1;
}



/* 800adc4c */
/* upstream candidate. Purpose unresolved */


int resident_libc_tolower_800adc4c(byte param_1)

{
  if (((&DAT_800bca55)[param_1] & 1) != 0) {
    param_1 = param_1 + 0x20;
  }
  return (int)(char)param_1;
}



/* 800adc88 */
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



/* 800adca8 */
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



/* 800adcd0 */
/* existing catalogue symbol. body: return; */


void MEMCHR_OBJ_48(void)

{
  return;
}



/* 800adcd8 */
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



/* 800add18 */
/* existing catalogue symbol. loop / invokes MEMSET_OBJ_28 */


void * memset(uchar *param_1,uchar param_2,int param_3)

{
  void *pvVar1;
  uchar *puVar2;
  uchar *puVar3;
  
  puVar2 = (uchar *)0x0;
  if (param_1 != (uchar *)0x0) {
    puVar3 = param_1;
    if (param_3 < 1) {
      pvVar1 = (void *)MEMSET_OBJ_28();
      return pvVar1;
    }
    do {
      *puVar3 = param_2;
      param_3 = param_3 + -1;
      puVar3 = puVar3 + 1;
      puVar2 = param_1;
    } while (0 < param_3);
  }
  return puVar2;
}



/* 800add40 */
/* existing catalogue symbol. body: return; */


void MEMSET_OBJ_28(void)

{
  return;
}



/* 800add48 */
/* existing catalogue symbol. body: _DAT_800cbf58 = _DAT_800cbf58 * 0x41c64e6d + 0x3039; return _DAT_800cbf58 >> 0x10 & 0x7fff; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int rand(void)

{
  _DAT_800cbf58 = _DAT_800cbf58 * 0x41c64e6d + 0x3039;
  return _DAT_800cbf58 >> 0x10 & 0x7fff;
}



/* 800add78 */
/* existing catalogue symbol. body: _DAT_800cbf58 = param_1; return; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Possible SSVM.OBJ/SsSetVoiceMask
   Possible GS_101.OBJ/GsSetNearClip
   Possible GS_102.OBJ/GsSetFarClip
   Possible GS_124.OBJ/GsSetWorkBase */

void srand(uint param_1)

{
  _DAT_800cbf58 = param_1;
  return;
}



/* 800add88 */
/* existing catalogue symbol. loop / invokes STRCAT_OBJ_8C */


char * strcat(char *param_1,char *param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  
  if ((param_1 != (char *)0x0) && (param_2 != (char *)0x0)) {
    iVar2 = resident_entry_800adef8(param_1);
    iVar3 = resident_entry_800adef8(param_2);
    if (param_1 + iVar2 != param_2 + iVar3) {
      cVar1 = *param_1;
      pcVar4 = param_1 + 1;
      while (cVar1 != '\0') {
        cVar1 = *pcVar4;
        pcVar4 = pcVar4 + 1;
      }
      pcVar4 = pcVar4 + -1;
      do {
        cVar1 = *param_2;
        param_2 = param_2 + 1;
        *pcVar4 = cVar1;
        pcVar4 = pcVar4 + 1;
      } while (cVar1 != '\0');
      pcVar4 = (char *)STRCAT_OBJ_8C();
      return pcVar4;
    }
  }
  return (char *)0x0;
}



/* 800ade14 */
/* existing catalogue symbol. body: return; */


void STRCAT_OBJ_8C(void)

{
  return;
}



/* 800ade38 */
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



/* 800ade94 */
/* existing catalogue symbol. body: return; */


/* Possible DMYNOT1.OBJ/dmy_nothing1
   Possible VM_KEY_2.OBJ/KeyOnCheck
   Possible COMB_3.OBJ/ChangeClearSIO */

void STRCMP_OBJ_5C(void)

{
  return;
}



/* 800adea8 */
/* existing catalogue symbol. loop */


char * strcpy(char *param_1,char *param_2)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  
  pcVar2 = (char *)0x0;
  if ((param_1 != (char *)0x0) && (param_2 != (char *)0x0)) {
    cVar1 = *param_2;
    pcVar4 = param_2 + 1;
    pcVar3 = param_1 + 1;
    *param_1 = cVar1;
    while (pcVar2 = param_1, cVar1 != '\0') {
      cVar1 = *pcVar4;
      pcVar4 = pcVar4 + 1;
      *pcVar3 = cVar1;
      pcVar3 = pcVar3 + 1;
    }
  }
  return pcVar2;
}



/* 800adef8 */
/* unresolved. loop */


/* Possible STRLEN.OBJ/strlen */

int resident_entry_800adef8(char *param_1)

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



/* 800adf38 */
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



/* 800adfb0 */
/* existing catalogue symbol. body: return; */


void STRNCMP_OBJ_78(void)

{
  return;
}



/* 800adfb8 */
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



/* 800adff8 */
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
  local_30 = s_0123456789abcdef_80025414;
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
code_r0x800ae074:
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
        goto code_r0x800ae074;
      case 0x23:
        bVar6 = true;
        pbVar17 = param_2;
        goto code_r0x800ae074;
      case 0x2a:
        ppiVar11 = param_3 + 1;
        local_34 = *param_3;
        param_3 = ppiVar11;
        pbVar17 = param_2;
        if (-1 < (int)local_34) goto code_r0x800ae074;
        local_34 = (int *)-(int)local_34;
      case 0x2d:
        uVar14 = uVar14 | 0x10;
        param_3 = ppiVar11;
        pbVar17 = param_2;
        goto code_r0x800ae074;
      case 0x2b:
        iVar18 = 0x2b;
        pbVar17 = param_2;
        goto code_r0x800ae074;
      case 0x2e:
        pbVar17 = pbVar17 + 2;
        bVar1 = *pbVar17;
        if (bVar1 == 0x2a) {
          PRNT_OBJ_168();
          return;
        }
        piVar15 = (int *)0x0;
        while ((bVar1 < 0x80 && (uVar9 = (uint)*pbVar17, ((&DAT_800bca55)[uVar9] & 4) != 0))) {
          pbVar17 = pbVar17 + 1;
          bVar1 = *pbVar17;
          piVar15 = (int *)((int)piVar15 * 10 + -0x30 + uVar9);
        }
        pbVar17 = pbVar17 + -1;
        if ((int)piVar15 < 0) {
          PRNT_OBJ_7C();
          return;
        }
        goto code_r0x800ae074;
      case 0x30:
        uVar14 = uVar14 | 0x20;
        pbVar17 = param_2;
        goto code_r0x800ae074;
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
        goto code_r0x800ae3c4;
      case 0x4c:
        pbVar17 = param_2;
        goto code_r0x800ae074;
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
        local_30 = s_0123456789ABCDEF_80025430;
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
code_r0x800ae3c4:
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
        goto code_r0x800ae074;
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
          pcVar13 = s__null__80025428;
        }
        if ((int)piVar15 < 0) {
          puVar16 = (undefined *)resident_entry_800adef8(pcVar13);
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
        goto code_r0x800ae464;
      }
    }
    _putchar(uVar9);
    param_2 = param_2 + 1;
  } while( true );
PRNT_OBJ_1EC:
  bVar4 = true;
  pbVar17 = param_2;
  goto code_r0x800ae074;
  while (((&DAT_800bca55)[*param_2] & 4) != 0) {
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
  local_30 = s_0123456789abcdef_80025414;
  if (bVar6) {
    puVar16 = auStack_78 + -(int)pcVar13;
    if ((uVar9 != 8) || (puVar16 = auStack_78 + -(int)pcVar13, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar13 = (char *)((int)ppuVar12 + -2);
    *pcVar13 = '0';
  }
  puVar16 = auStack_78 + -(int)pcVar13;
PRNT_OBJ_468:
  puVar16 = puVar16 + 0x38;
code_r0x800ae464:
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



/* 800ae048 */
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
code_r0x800ae074:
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
        goto code_r0x800ae074;
      case 0x23:
        bVar6 = true;
        pbVar15 = unaff_s7;
        goto code_r0x800ae074;
      case 0x2a:
        ppiVar10 = unaff_s1 + 1;
        param_13 = *unaff_s1;
        unaff_s1 = ppiVar10;
        pbVar15 = unaff_s7;
        if (-1 < (int)param_13) goto code_r0x800ae074;
        param_13 = (int *)-(int)param_13;
      case 0x2d:
        uVar12 = uVar12 | 0x10;
        unaff_s1 = ppiVar10;
        pbVar15 = unaff_s7;
        goto code_r0x800ae074;
      case 0x2b:
        iVar16 = 0x2b;
        pbVar15 = unaff_s7;
        goto code_r0x800ae074;
      case 0x2e:
        pbVar15 = pbVar15 + 2;
        bVar1 = *pbVar15;
        if (bVar1 == 0x2a) {
          PRNT_OBJ_168();
          return;
        }
        piVar13 = (int *)0x0;
        while ((bVar1 < 0x80 && (uVar9 = (uint)*pbVar15, ((&DAT_800bca55)[uVar9] & 4) != 0))) {
          pbVar15 = pbVar15 + 1;
          bVar1 = *pbVar15;
          piVar13 = (int *)((int)piVar13 * 10 + -0x30 + uVar9);
        }
        pbVar15 = pbVar15 + -1;
        if ((int)piVar13 < 0) {
          PRNT_OBJ_7C();
          return;
        }
        goto code_r0x800ae074;
      case 0x30:
        uVar12 = uVar12 | 0x20;
        pbVar15 = unaff_s7;
        goto code_r0x800ae074;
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
        goto code_r0x800ae3c4;
      case 0x4c:
        pbVar15 = unaff_s7;
        goto code_r0x800ae074;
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
        in_stack_00000048 = s_0123456789ABCDEF_80025430;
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
code_r0x800ae3c4:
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
        goto code_r0x800ae074;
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
          pcVar11 = s__null__80025428;
        }
        if ((int)piVar13 < 0) {
          iVar14 = resident_entry_800adef8(pcVar11);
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
        goto code_r0x800ae464;
      }
    }
    _putchar(uVar9);
    unaff_s7 = unaff_s7 + 1;
  } while( true );
PRNT_OBJ_1EC:
  bVar4 = true;
  pbVar15 = unaff_s7;
  goto code_r0x800ae074;
  while (((&DAT_800bca55)[*unaff_s7] & 4) != 0) {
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
  in_stack_00000048 = s_0123456789abcdef_80025414;
  if (bVar6) {
    iVar14 = (int)auStackX_0 - (int)pcVar11;
    if ((uVar9 != 8) || (iVar14 = (int)auStackX_0 - (int)pcVar11, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar11 = (char *)((int)piVar13 + -2);
    *pcVar11 = '0';
  }
  iVar14 = (int)auStackX_0 - (int)pcVar11;
PRNT_OBJ_468:
  iVar14 = iVar14 + 0x38;
code_r0x800ae464:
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



/* 800ae074 */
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
  
code_r0x800ae074:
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
      goto code_r0x800ae3c4;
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
      in_stack_00000048 = s_0123456789ABCDEF_80025430;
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
code_r0x800ae3c4:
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
        pcVar7 = s__null__80025428;
      }
      if ((int)unaff_s4 < 0) {
        iVar9 = resident_entry_800adef8(pcVar7);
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
      goto code_r0x800ae464;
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
  while ((bVar1 < 0x80 && (param_1 = (uint)*pbVar10, ((&DAT_800bca55)[param_1] & 4) != 0))) {
    pbVar10 = pbVar10 + 1;
    bVar1 = *pbVar10;
    unaff_s4 = (int *)((int)unaff_s4 * 10 + -0x30 + param_1);
  }
  unaff_s7 = pbVar10 + -1;
  if ((int)unaff_s4 < 0) {
    PRNT_OBJ_7C();
    return;
  }
  goto code_r0x800ae074;
  while (((&DAT_800bca55)[*pbVar10] & 4) != 0) {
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
  in_stack_00000048 = s_0123456789abcdef_80025414;
  if ((unaff_s3 & 8) != 0) {
    iVar9 = (int)auStackX_0 - (int)pcVar7;
    if ((uVar5 != 8) || (iVar9 = (int)auStackX_0 - (int)pcVar7, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar7 = (char *)((int)piVar8 + -2);
    *pcVar7 = '0';
  }
  iVar9 = (int)auStackX_0 - (int)pcVar7;
PRNT_OBJ_468:
  iVar9 = iVar9 + 0x38;
code_r0x800ae464:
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



/* 800ae0a4 */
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
  
code_r0x800ae0a4:
  pbVar10 = unaff_s7;
  if (unaff_s8 == 0) {
    PRNT_OBJ_7C();
    return;
  }
code_r0x800ae074:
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
    goto code_r0x800ae074;
  case 0x20:
    goto code_r0x800ae0a4;
  case 0x23:
    unaff_s3 = unaff_s3 | 8;
    pbVar10 = unaff_s7;
    goto code_r0x800ae074;
  case 0x2a:
    ppiVar6 = unaff_s1 + 1;
    in_stack_00000044 = *unaff_s1;
    unaff_s1 = ppiVar6;
    pbVar10 = unaff_s7;
    if (-1 < (int)in_stack_00000044) goto code_r0x800ae074;
    in_stack_00000044 = (int *)-(int)in_stack_00000044;
  case 0x2d:
    unaff_s3 = unaff_s3 | 0x10;
    unaff_s1 = ppiVar6;
    pbVar10 = unaff_s7;
    goto code_r0x800ae074;
  case 0x2b:
    unaff_s8 = 0x2b;
    pbVar10 = unaff_s7;
    goto code_r0x800ae074;
  case 0x2e:
    pbVar10 = pbVar10 + 2;
    bVar1 = *pbVar10;
    if (bVar1 == 0x2a) {
      PRNT_OBJ_168();
      return;
    }
    unaff_s4 = (int *)0x0;
    while ((bVar1 < 0x80 && (param_1 = (uint)*pbVar10, ((&DAT_800bca55)[param_1] & 4) != 0))) {
      pbVar10 = pbVar10 + 1;
      bVar1 = *pbVar10;
      unaff_s4 = (int *)((int)unaff_s4 * 10 + -0x30 + param_1);
    }
    pbVar10 = pbVar10 + -1;
    if ((int)unaff_s4 < 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x800ae074;
  case 0x30:
    unaff_s3 = unaff_s3 | 0x20;
    pbVar10 = unaff_s7;
    goto code_r0x800ae074;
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
    goto code_r0x800ae3c4;
  case 0x4c:
    pbVar10 = unaff_s7;
    goto code_r0x800ae074;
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
    in_stack_00000048 = s_0123456789ABCDEF_80025430;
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
code_r0x800ae3c4:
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
    goto code_r0x800ae074;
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
      pcVar7 = s__null__80025428;
    }
    if ((int)unaff_s4 < 0) {
      iVar9 = resident_entry_800adef8(pcVar7);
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
    goto code_r0x800ae464;
  }
  unaff_s3 = unaff_s3 | 1;
  pbVar10 = unaff_s7;
  goto code_r0x800ae074;
  while (((&DAT_800bca55)[*unaff_s7] & 4) != 0) {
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
  in_stack_00000048 = s_0123456789abcdef_80025414;
  if ((unaff_s3 & 8) != 0) {
    iVar9 = (int)auStackX_0 - (int)pcVar7;
    if ((uVar5 != 8) || (iVar9 = (int)auStackX_0 - (int)pcVar7, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar7 = (char *)((int)piVar8 + -2);
    *pcVar7 = '0';
  }
  iVar9 = (int)auStackX_0 - (int)pcVar7;
PRNT_OBJ_468:
  iVar9 = iVar9 + 0x38;
code_r0x800ae464:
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



/* 800ae0b4 */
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
  
code_r0x800ae0b4:
  unaff_s3 = unaff_s3 | 8;
  pbVar10 = unaff_s7;
code_r0x800ae074:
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
    goto code_r0x800ae074;
  case 0x20:
    pbVar10 = unaff_s7;
    if (unaff_s8 == 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x800ae074;
  case 0x23:
    goto code_r0x800ae0b4;
  case 0x2a:
    ppiVar6 = unaff_s1 + 1;
    in_stack_00000044 = *unaff_s1;
    unaff_s1 = ppiVar6;
    pbVar10 = unaff_s7;
    if (-1 < (int)in_stack_00000044) goto code_r0x800ae074;
    in_stack_00000044 = (int *)-(int)in_stack_00000044;
  case 0x2d:
    unaff_s3 = unaff_s3 | 0x10;
    unaff_s1 = ppiVar6;
    pbVar10 = unaff_s7;
    goto code_r0x800ae074;
  case 0x2b:
    unaff_s8 = 0x2b;
    pbVar10 = unaff_s7;
    goto code_r0x800ae074;
  case 0x2e:
    pbVar10 = pbVar10 + 2;
    bVar1 = *pbVar10;
    if (bVar1 == 0x2a) {
      PRNT_OBJ_168();
      return;
    }
    unaff_s4 = (int *)0x0;
    while ((bVar1 < 0x80 && (param_1 = (uint)*pbVar10, ((&DAT_800bca55)[param_1] & 4) != 0))) {
      pbVar10 = pbVar10 + 1;
      bVar1 = *pbVar10;
      unaff_s4 = (int *)((int)unaff_s4 * 10 + -0x30 + param_1);
    }
    pbVar10 = pbVar10 + -1;
    if ((int)unaff_s4 < 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x800ae074;
  case 0x30:
    unaff_s3 = unaff_s3 | 0x20;
    pbVar10 = unaff_s7;
    goto code_r0x800ae074;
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
    goto code_r0x800ae3c4;
  case 0x4c:
    pbVar10 = unaff_s7;
    goto code_r0x800ae074;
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
    in_stack_00000048 = s_0123456789ABCDEF_80025430;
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
code_r0x800ae3c4:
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
    goto code_r0x800ae074;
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
      pcVar7 = s__null__80025428;
    }
    if ((int)unaff_s4 < 0) {
      iVar9 = resident_entry_800adef8(pcVar7);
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
    goto code_r0x800ae464;
  }
  unaff_s3 = unaff_s3 | 1;
  pbVar10 = unaff_s7;
  goto code_r0x800ae074;
  while (((&DAT_800bca55)[*unaff_s7] & 4) != 0) {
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
  in_stack_00000048 = s_0123456789abcdef_80025414;
  if ((unaff_s3 & 8) != 0) {
    iVar9 = (int)auStackX_0 - (int)pcVar7;
    if ((uVar5 != 8) || (iVar9 = (int)auStackX_0 - (int)pcVar7, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar7 = (char *)((int)piVar8 + -2);
    *pcVar7 = '0';
  }
  iVar9 = (int)auStackX_0 - (int)pcVar7;
PRNT_OBJ_468:
  iVar9 = iVar9 + 0x38;
code_r0x800ae464:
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



/* 800ae0bc */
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
  
code_r0x800ae0bc:
  piVar7 = unaff_s1;
  param_11 = *piVar7;
  pbVar13 = unaff_s7;
  if (-1 < param_11) goto code_r0x800ae074;
  param_11 = -param_11;
PRNT_OBJ_E0:
  unaff_s3 = unaff_s3 | 0x10;
  pbVar13 = unaff_s7;
code_r0x800ae074:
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
    goto code_r0x800ae074;
  case 0x20:
    pbVar13 = unaff_s7;
    if (unaff_s8 == 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x800ae074;
  case 0x23:
    unaff_s3 = unaff_s3 | 8;
    pbVar13 = unaff_s7;
    goto code_r0x800ae074;
  case 0x2a:
    goto code_r0x800ae0bc;
  case 0x2b:
    unaff_s8 = 0x2b;
    pbVar13 = unaff_s7;
    goto code_r0x800ae074;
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
    while ((bVar1 < 0x80 && (param_1 = (uint)*pbVar13, ((&DAT_800bca55)[param_1] & 4) != 0))) {
      pbVar13 = pbVar13 + 1;
      bVar1 = *pbVar13;
      unaff_s4 = unaff_s4 * 10 + -0x30 + param_1;
    }
    pbVar13 = pbVar13 + -1;
    if (unaff_s4 < 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x800ae074;
  case 0x30:
    unaff_s3 = unaff_s3 | 0x20;
    pbVar13 = unaff_s7;
    goto code_r0x800ae074;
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
    goto code_r0x800ae074;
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
    in_stack_00000048 = s_0123456789ABCDEF_80025430;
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
    goto code_r0x800ae074;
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
      pcVar9 = s__null__80025428;
    }
    if (unaff_s4 < 0) {
      iVar12 = resident_entry_800adef8(pcVar9);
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
    goto code_r0x800ae464;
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
  goto code_r0x800ae074;
  while (((&DAT_800bca55)[*unaff_s7] & 4) != 0) {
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
  in_stack_00000048 = s_0123456789abcdef_80025414;
  if ((unaff_s3 & 8) != 0) {
    iVar12 = (int)auStackX_0 - (int)pcVar9;
    if ((uVar5 != 8) || (iVar12 = (int)auStackX_0 - (int)pcVar9, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar9 = (char *)((int)puVar8 + -2);
    *pcVar9 = '0';
  }
  iVar12 = (int)auStackX_0 - (int)pcVar9;
PRNT_OBJ_468:
  iVar12 = iVar12 + 0x38;
code_r0x800ae464:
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



/* 800ae0d8 */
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
  
code_r0x800ae0d8:
  unaff_s3 = unaff_s3 | 0x10;
  ppiVar6 = unaff_s1;
  pbVar10 = unaff_s7;
code_r0x800ae074:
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
      goto code_r0x800ae0d8;
    case 0x2e:
      pbVar10 = pbVar10 + 2;
      bVar1 = *pbVar10;
      if (bVar1 == 0x2a) {
        PRNT_OBJ_168();
        return;
      }
      unaff_s4 = (int *)0x0;
      while ((bVar1 < 0x80 && (param_1 = (uint)*pbVar10, ((&DAT_800bca55)[param_1] & 4) != 0))) {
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
code_r0x800ae3c4:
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
      in_stack_00000048 = s_0123456789ABCDEF_80025430;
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
      goto code_r0x800ae3c4;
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
        pcVar7 = s__null__80025428;
      }
      if ((int)unaff_s4 < 0) {
        iVar9 = resident_entry_800adef8(pcVar7);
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
      goto code_r0x800ae464;
    }
  } while( true );
PRNT_OBJ_C4:
  unaff_s1 = ppiVar6 + 1;
  in_stack_00000044 = *ppiVar6;
  ppiVar6 = unaff_s1;
  pbVar10 = unaff_s7;
  if ((int)in_stack_00000044 < 0) goto code_r0x800ae0d0;
  goto code_r0x800ae074;
code_r0x800ae0d0:
  in_stack_00000044 = (int *)-(int)in_stack_00000044;
  goto code_r0x800ae0d8;
  while (((&DAT_800bca55)[*unaff_s7] & 4) != 0) {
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
  in_stack_00000048 = s_0123456789abcdef_80025414;
  if ((unaff_s3 & 8) != 0) {
    iVar9 = (int)auStackX_0 - (int)pcVar7;
    if ((uVar5 != 8) || (iVar9 = (int)auStackX_0 - (int)pcVar7, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar7 = (char *)((int)piVar8 + -2);
    *pcVar7 = '0';
  }
  iVar9 = (int)auStackX_0 - (int)pcVar7;
PRNT_OBJ_468:
  iVar9 = iVar9 + 0x38;
code_r0x800ae464:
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



/* 800ae0e0 */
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
  
code_r0x800ae0e0:
  iVar11 = 0x2b;
  pbVar10 = unaff_s7;
code_r0x800ae074:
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
    goto code_r0x800ae074;
  case 0x20:
    pbVar10 = unaff_s7;
    if (iVar11 == 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x800ae074;
  case 0x23:
    unaff_s3 = unaff_s3 | 8;
    pbVar10 = unaff_s7;
    goto code_r0x800ae074;
  case 0x2a:
    ppiVar6 = unaff_s1 + 1;
    in_stack_00000044 = *unaff_s1;
    unaff_s1 = ppiVar6;
    pbVar10 = unaff_s7;
    if (-1 < (int)in_stack_00000044) goto code_r0x800ae074;
    in_stack_00000044 = (int *)-(int)in_stack_00000044;
  case 0x2d:
    unaff_s3 = unaff_s3 | 0x10;
    unaff_s1 = ppiVar6;
    pbVar10 = unaff_s7;
    goto code_r0x800ae074;
  case 0x2b:
    goto code_r0x800ae0e0;
  case 0x2e:
    pbVar10 = pbVar10 + 2;
    bVar1 = *pbVar10;
    if (bVar1 == 0x2a) {
      PRNT_OBJ_168();
      return;
    }
    unaff_s4 = (int *)0x0;
    while ((bVar1 < 0x80 && (param_1 = (uint)*pbVar10, ((&DAT_800bca55)[param_1] & 4) != 0))) {
      pbVar10 = pbVar10 + 1;
      bVar1 = *pbVar10;
      unaff_s4 = (int *)((int)unaff_s4 * 10 + -0x30 + param_1);
    }
    pbVar10 = pbVar10 + -1;
    if ((int)unaff_s4 < 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x800ae074;
  case 0x30:
    unaff_s3 = unaff_s3 | 0x20;
    pbVar10 = unaff_s7;
    goto code_r0x800ae074;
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
    goto code_r0x800ae3c4;
  case 0x4c:
    pbVar10 = unaff_s7;
    goto code_r0x800ae074;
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
    in_stack_00000048 = s_0123456789ABCDEF_80025430;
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
code_r0x800ae3c4:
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
    goto code_r0x800ae074;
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
      pcVar7 = s__null__80025428;
    }
    if ((int)unaff_s4 < 0) {
      iVar9 = resident_entry_800adef8(pcVar7);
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
    goto code_r0x800ae464;
  }
  unaff_s3 = unaff_s3 | 1;
  pbVar10 = unaff_s7;
  goto code_r0x800ae074;
  while (((&DAT_800bca55)[*unaff_s7] & 4) != 0) {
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
  in_stack_00000048 = s_0123456789abcdef_80025414;
  if ((unaff_s3 & 8) != 0) {
    iVar9 = (int)auStackX_0 - (int)pcVar7;
    if ((uVar5 != 8) || (iVar9 = (int)auStackX_0 - (int)pcVar7, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar7 = (char *)((int)piVar8 + -2);
    *pcVar7 = '0';
  }
  iVar9 = (int)auStackX_0 - (int)pcVar7;
PRNT_OBJ_468:
  iVar9 = iVar9 + 0x38;
code_r0x800ae464:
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



/* 800ae0e8 */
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
  
code_r0x800ae0e8:
  pbVar10 = unaff_s7 + 1;
  bVar1 = *pbVar10;
  if (bVar1 == 0x2a) {
    PRNT_OBJ_168();
    return;
  }
  piVar6 = (int *)0x0;
  while ((bVar1 < 0x80 && (param_1 = (uint)*pbVar10, ((&DAT_800bca55)[param_1] & 4) != 0))) {
    pbVar10 = pbVar10 + 1;
    bVar1 = *pbVar10;
    piVar6 = (int *)((int)piVar6 * 10 + -0x30 + param_1);
  }
  unaff_s7 = pbVar10 + -1;
  if ((int)piVar6 < 0) {
    PRNT_OBJ_7C();
    return;
  }
code_r0x800ae074:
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
    goto code_r0x800ae074;
  case 0x20:
    if (unaff_s8 == 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x800ae074;
  case 0x23:
    unaff_s3 = unaff_s3 | 8;
    goto code_r0x800ae074;
  case 0x2a:
    ppiVar7 = unaff_s1 + 1;
    in_stack_00000044 = *unaff_s1;
    unaff_s1 = ppiVar7;
    if (-1 < (int)in_stack_00000044) goto code_r0x800ae074;
    in_stack_00000044 = (int *)-(int)in_stack_00000044;
  case 0x2d:
    unaff_s3 = unaff_s3 | 0x10;
    unaff_s1 = ppiVar7;
    goto code_r0x800ae074;
  case 0x2b:
    unaff_s8 = 0x2b;
    goto code_r0x800ae074;
  case 0x2e:
    goto code_r0x800ae0e8;
  case 0x30:
    unaff_s3 = unaff_s3 | 0x20;
    goto code_r0x800ae074;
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
    goto code_r0x800ae3c4;
  case 0x4c:
    goto code_r0x800ae074;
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
    in_stack_00000048 = s_0123456789ABCDEF_80025430;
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
code_r0x800ae3c4:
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
    goto code_r0x800ae074;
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
      pcVar8 = s__null__80025428;
    }
    if ((int)piVar6 < 0) {
      iVar9 = resident_entry_800adef8(pcVar8);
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
    goto code_r0x800ae464;
  }
  unaff_s3 = unaff_s3 | 1;
  goto code_r0x800ae074;
  while (((&DAT_800bca55)[*unaff_s7] & 4) != 0) {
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
  in_stack_00000048 = s_0123456789abcdef_80025414;
  if ((unaff_s3 & 8) != 0) {
    iVar9 = (int)auStackX_0 - (int)pcVar8;
    if ((uVar5 != 8) || (iVar9 = (int)auStackX_0 - (int)pcVar8, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar8 = (char *)((int)piVar6 + -2);
    *pcVar8 = '0';
  }
  iVar9 = (int)auStackX_0 - (int)pcVar8;
PRNT_OBJ_468:
  iVar9 = iVar9 + 0x38;
code_r0x800ae464:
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



/* 800ae160 */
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
code_r0x800ae074:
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
      goto code_r0x800ae074;
    case 0x20:
      unaff_s7 = pbVar10;
      if (unaff_s8 == 0) {
        PRNT_OBJ_7C();
        return;
      }
      goto code_r0x800ae074;
    case 0x23:
      unaff_s3 = unaff_s3 | 8;
      unaff_s7 = pbVar10;
      goto code_r0x800ae074;
    case 0x2a:
      ppiVar6 = unaff_s1 + 1;
      in_stack_00000044 = *unaff_s1;
      unaff_s1 = ppiVar6;
      unaff_s7 = pbVar10;
      if (-1 < (int)in_stack_00000044) goto code_r0x800ae074;
      in_stack_00000044 = (int *)-(int)in_stack_00000044;
    case 0x2d:
      unaff_s3 = unaff_s3 | 0x10;
      unaff_s1 = ppiVar6;
      unaff_s7 = pbVar10;
      goto code_r0x800ae074;
    case 0x2b:
      unaff_s8 = 0x2b;
      unaff_s7 = pbVar10;
      goto code_r0x800ae074;
    case 0x2e:
      pbVar10 = unaff_s7 + 2;
      bVar1 = *pbVar10;
      if (bVar1 == 0x2a) {
        PRNT_OBJ_168();
        return;
      }
      unaff_s0 = (int *)0x0;
      while ((bVar1 < 0x80 && (param_1 = (uint)*pbVar10, ((&DAT_800bca55)[param_1] & 4) != 0))) {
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
      goto code_r0x800ae074;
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
      goto code_r0x800ae3c4;
    case 0x4c:
      unaff_s7 = pbVar10;
      goto code_r0x800ae074;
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
      in_stack_00000048 = s_0123456789ABCDEF_80025430;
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
code_r0x800ae3c4:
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
      goto code_r0x800ae074;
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
        pcVar7 = s__null__80025428;
      }
      if ((int)unaff_s4 < 0) {
        iVar9 = resident_entry_800adef8(pcVar7);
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
      goto code_r0x800ae464;
    }
  } while( true );
PRNT_OBJ_1EC:
  unaff_s3 = unaff_s3 | 1;
  unaff_s7 = pbVar10;
  goto code_r0x800ae074;
  while (((&DAT_800bca55)[*pbVar10] & 4) != 0) {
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
  in_stack_00000048 = s_0123456789abcdef_80025414;
  if ((unaff_s3 & 8) != 0) {
    iVar9 = (int)auStackX_0 - (int)pcVar7;
    if ((uVar5 != 8) || (iVar9 = (int)auStackX_0 - (int)pcVar7, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar7 = (char *)((int)piVar8 + -2);
    *pcVar7 = '0';
  }
  iVar9 = (int)auStackX_0 - (int)pcVar7;
PRNT_OBJ_468:
  iVar9 = iVar9 + 0x38;
code_r0x800ae464:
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



/* 800ae170 */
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
  
code_r0x800ae170:
  unaff_s3 = unaff_s3 | 0x20;
  pbVar10 = unaff_s7;
code_r0x800ae074:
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
    goto code_r0x800ae074;
  case 0x20:
    pbVar10 = unaff_s7;
    if (unaff_s8 == 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x800ae074;
  case 0x23:
    unaff_s3 = unaff_s3 | 8;
    pbVar10 = unaff_s7;
    goto code_r0x800ae074;
  case 0x2a:
    ppiVar6 = unaff_s1 + 1;
    in_stack_00000044 = *unaff_s1;
    unaff_s1 = ppiVar6;
    pbVar10 = unaff_s7;
    if (-1 < (int)in_stack_00000044) goto code_r0x800ae074;
    in_stack_00000044 = (int *)-(int)in_stack_00000044;
  case 0x2d:
    unaff_s3 = unaff_s3 | 0x10;
    unaff_s1 = ppiVar6;
    pbVar10 = unaff_s7;
    goto code_r0x800ae074;
  case 0x2b:
    unaff_s8 = 0x2b;
    pbVar10 = unaff_s7;
    goto code_r0x800ae074;
  case 0x2e:
    pbVar10 = pbVar10 + 2;
    bVar1 = *pbVar10;
    if (bVar1 == 0x2a) {
      PRNT_OBJ_168();
      return;
    }
    unaff_s4 = (int *)0x0;
    while ((bVar1 < 0x80 && (param_1 = (uint)*pbVar10, ((&DAT_800bca55)[param_1] & 4) != 0))) {
      pbVar10 = pbVar10 + 1;
      bVar1 = *pbVar10;
      unaff_s4 = (int *)((int)unaff_s4 * 10 + -0x30 + param_1);
    }
    pbVar10 = pbVar10 + -1;
    if ((int)unaff_s4 < 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x800ae074;
  case 0x30:
    goto code_r0x800ae170;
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
    goto code_r0x800ae3c4;
  case 0x4c:
    pbVar10 = unaff_s7;
    goto code_r0x800ae074;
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
    in_stack_00000048 = s_0123456789ABCDEF_80025430;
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
code_r0x800ae3c4:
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
    goto code_r0x800ae074;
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
      pcVar7 = s__null__80025428;
    }
    if ((int)unaff_s4 < 0) {
      iVar9 = resident_entry_800adef8(pcVar7);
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
    goto code_r0x800ae464;
  }
  unaff_s3 = unaff_s3 | 1;
  pbVar10 = unaff_s7;
  goto code_r0x800ae074;
  while (((&DAT_800bca55)[*unaff_s7] & 4) != 0) {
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
  in_stack_00000048 = s_0123456789abcdef_80025414;
  if ((unaff_s3 & 8) != 0) {
    iVar9 = (int)auStackX_0 - (int)pcVar7;
    if ((uVar5 != 8) || (iVar9 = (int)auStackX_0 - (int)pcVar7, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar7 = (char *)((int)piVar8 + -2);
    *pcVar7 = '0';
  }
  iVar9 = (int)auStackX_0 - (int)pcVar7;
PRNT_OBJ_468:
  iVar9 = iVar9 + 0x38;
code_r0x800ae464:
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



/* 800ae178 */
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
  } while (((&DAT_800bca55)[*unaff_s7] & 4) != 0);
  PRNT_OBJ_7C();
  return;
}



/* 800ae1d4 */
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
  
code_r0x800ae074:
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
      while ((bVar1 < 0x80 && (param_1 = (uint)*pbVar10, ((&DAT_800bca55)[param_1] & 4) != 0))) {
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
code_r0x800ae3c4:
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
      in_stack_00000048 = s_0123456789ABCDEF_80025430;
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
      goto code_r0x800ae3c4;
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
        pcVar7 = s__null__80025428;
      }
      if ((int)unaff_s4 < 0) {
        iVar9 = resident_entry_800adef8(pcVar7);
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
      goto code_r0x800ae464;
    }
  } while( true );
PRNT_OBJ_1EC:
  unaff_s3 = unaff_s3 | 1;
  goto code_r0x800ae074;
  while (((&DAT_800bca55)[*unaff_s7] & 4) != 0) {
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
  in_stack_00000048 = s_0123456789abcdef_80025414;
  if ((unaff_s3 & 8) != 0) {
    iVar9 = (int)auStackX_0 - (int)pcVar7;
    if ((uVar5 != 8) || (iVar9 = (int)auStackX_0 - (int)pcVar7, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar7 = (char *)((int)piVar8 + -2);
    *pcVar7 = '0';
  }
  iVar9 = (int)auStackX_0 - (int)pcVar7;
PRNT_OBJ_468:
  iVar9 = iVar9 + 0x38;
code_r0x800ae464:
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



/* 800ae1dc */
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
  
code_r0x800ae1dc:
  unaff_s3 = unaff_s3 | 4;
  pbVar10 = unaff_s7;
code_r0x800ae074:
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
    goto code_r0x800ae074;
  case 0x20:
    pbVar10 = unaff_s7;
    if (unaff_s8 == 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x800ae074;
  case 0x23:
    unaff_s3 = unaff_s3 | 8;
    pbVar10 = unaff_s7;
    goto code_r0x800ae074;
  case 0x2a:
    ppiVar6 = unaff_s1 + 1;
    in_stack_00000044 = *unaff_s1;
    unaff_s1 = ppiVar6;
    pbVar10 = unaff_s7;
    if (-1 < (int)in_stack_00000044) goto code_r0x800ae074;
    in_stack_00000044 = (int *)-(int)in_stack_00000044;
  case 0x2d:
    unaff_s3 = unaff_s3 | 0x10;
    unaff_s1 = ppiVar6;
    pbVar10 = unaff_s7;
    goto code_r0x800ae074;
  case 0x2b:
    unaff_s8 = 0x2b;
    pbVar10 = unaff_s7;
    goto code_r0x800ae074;
  case 0x2e:
    pbVar10 = pbVar10 + 2;
    bVar1 = *pbVar10;
    if (bVar1 == 0x2a) {
      PRNT_OBJ_168();
      return;
    }
    unaff_s4 = (int *)0x0;
    while ((bVar1 < 0x80 && (param_1 = (uint)*pbVar10, ((&DAT_800bca55)[param_1] & 4) != 0))) {
      pbVar10 = pbVar10 + 1;
      bVar1 = *pbVar10;
      unaff_s4 = (int *)((int)unaff_s4 * 10 + -0x30 + param_1);
    }
    pbVar10 = pbVar10 + -1;
    if ((int)unaff_s4 < 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x800ae074;
  case 0x30:
    unaff_s3 = unaff_s3 | 0x20;
    pbVar10 = unaff_s7;
    goto code_r0x800ae074;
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
    goto code_r0x800ae3c4;
  case 0x4c:
    pbVar10 = unaff_s7;
    goto code_r0x800ae074;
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
    in_stack_00000048 = s_0123456789ABCDEF_80025430;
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
code_r0x800ae3c4:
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
    goto code_r0x800ae1dc;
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
      pcVar7 = s__null__80025428;
    }
    if ((int)unaff_s4 < 0) {
      iVar9 = resident_entry_800adef8(pcVar7);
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
    goto code_r0x800ae464;
  }
  unaff_s3 = unaff_s3 | 1;
  pbVar10 = unaff_s7;
  goto code_r0x800ae074;
  while (((&DAT_800bca55)[*unaff_s7] & 4) != 0) {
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
  in_stack_00000048 = s_0123456789abcdef_80025414;
  if ((unaff_s3 & 8) != 0) {
    iVar9 = (int)auStackX_0 - (int)pcVar7;
    if ((uVar5 != 8) || (iVar9 = (int)auStackX_0 - (int)pcVar7, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar7 = (char *)((int)piVar8 + -2);
    *pcVar7 = '0';
  }
  iVar9 = (int)auStackX_0 - (int)pcVar7;
PRNT_OBJ_468:
  iVar9 = iVar9 + 0x38;
code_r0x800ae464:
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



/* 800ae1e4 */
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
  
code_r0x800ae1e4:
  unaff_s3 = unaff_s3 | 1;
  pbVar10 = unaff_s7;
code_r0x800ae074:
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
    goto code_r0x800ae074;
  case 0x20:
    pbVar10 = unaff_s7;
    if (unaff_s8 == 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x800ae074;
  case 0x23:
    unaff_s3 = unaff_s3 | 8;
    pbVar10 = unaff_s7;
    goto code_r0x800ae074;
  case 0x2a:
    ppiVar6 = unaff_s1 + 1;
    in_stack_00000044 = *unaff_s1;
    unaff_s1 = ppiVar6;
    pbVar10 = unaff_s7;
    if (-1 < (int)in_stack_00000044) goto code_r0x800ae074;
    in_stack_00000044 = (int *)-(int)in_stack_00000044;
  case 0x2d:
    unaff_s3 = unaff_s3 | 0x10;
    unaff_s1 = ppiVar6;
    pbVar10 = unaff_s7;
    goto code_r0x800ae074;
  case 0x2b:
    unaff_s8 = 0x2b;
    pbVar10 = unaff_s7;
    goto code_r0x800ae074;
  case 0x2e:
    pbVar10 = pbVar10 + 2;
    bVar1 = *pbVar10;
    if (bVar1 == 0x2a) {
      PRNT_OBJ_168();
      return;
    }
    unaff_s4 = (int *)0x0;
    while ((bVar1 < 0x80 && (param_1 = (uint)*pbVar10, ((&DAT_800bca55)[param_1] & 4) != 0))) {
      pbVar10 = pbVar10 + 1;
      bVar1 = *pbVar10;
      unaff_s4 = (int *)((int)unaff_s4 * 10 + -0x30 + param_1);
    }
    pbVar10 = pbVar10 + -1;
    if ((int)unaff_s4 < 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x800ae074;
  case 0x30:
    unaff_s3 = unaff_s3 | 0x20;
    pbVar10 = unaff_s7;
    goto code_r0x800ae074;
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
    goto code_r0x800ae3c4;
  case 0x4c:
    pbVar10 = unaff_s7;
    goto code_r0x800ae074;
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
    in_stack_00000048 = s_0123456789ABCDEF_80025430;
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
code_r0x800ae3c4:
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
    goto code_r0x800ae1e4;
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
      pcVar7 = s__null__80025428;
    }
    if ((int)unaff_s4 < 0) {
      iVar9 = resident_entry_800adef8(pcVar7);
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
    goto code_r0x800ae464;
  }
  unaff_s3 = unaff_s3 | 4;
  pbVar10 = unaff_s7;
  goto code_r0x800ae074;
  while (((&DAT_800bca55)[*unaff_s7] & 4) != 0) {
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
  in_stack_00000048 = s_0123456789abcdef_80025414;
  if ((unaff_s3 & 8) != 0) {
    iVar9 = (int)auStackX_0 - (int)pcVar7;
    if ((uVar5 != 8) || (iVar9 = (int)auStackX_0 - (int)pcVar7, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar7 = (char *)((int)piVar8 + -2);
    *pcVar7 = '0';
  }
  iVar9 = (int)auStackX_0 - (int)pcVar7;
PRNT_OBJ_468:
  iVar9 = iVar9 + 0x38;
code_r0x800ae464:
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



/* 800ae1ec */
/* existing catalogue symbol. invokes PRNT_OBJ_46C */


void PRNT_OBJ_1F4(void)

{
  undefined *unaff_s1;
  undefined uStack00000010;
  
  uStack00000010 = *unaff_s1;
  PRNT_OBJ_46C();
  return;
}



/* 800ae208 */
/* existing catalogue symbol. loop / invokes PRNT_OBJ_3CC, PRNT_OBJ_65C, _putchar */


/* WARNING: Removing unreachable block (ram,0x800ae3f8) */
/* WARNING: Removing unreachable block (ram,0x800ae440) */
/* WARNING: Removing unreachable block (ram,0x800ae454) */
/* WARNING: Removing unreachable block (ram,0x800ae218) */
/* WARNING: Removing unreachable block (ram,0x800ae220) */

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



/* 800ae20c */
/* existing catalogue symbol. loop / invokes PRNT_OBJ_244, PRNT_OBJ_3CC, PRNT_OBJ_65C, _putchar */


/* WARNING: Removing unreachable block (ram,0x800ae3f8) */
/* WARNING: Removing unreachable block (ram,0x800ae440) */
/* WARNING: Removing unreachable block (ram,0x800ae454) */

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



/* 800ae23c */
/* existing catalogue symbol. loop / invokes PRNT_OBJ_3CC, PRNT_OBJ_65C, _putchar */


/* WARNING: Removing unreachable block (ram,0x800ae3f8) */
/* WARNING: Removing unreachable block (ram,0x800ae440) */
/* WARNING: Removing unreachable block (ram,0x800ae454) */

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



/* 800ae250 */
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



/* 800ae28c */
/* existing catalogue symbol. invokes PRNT_OBJ_3C8 / body: PRNT_OBJ_3C8(param_1,8); return; */


/* WARNING: Removing unreachable block (ram,0x800ae29c) */
/* WARNING: Removing unreachable block (ram,0x800ae2a4) */

void PRNT_OBJ_294(undefined4 param_1)

{
  PRNT_OBJ_3C8(param_1,8);
  return;
}



/* 800ae290 */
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



/* 800ae2c4 */
/* existing catalogue symbol. invokes PRNT_OBJ_3C8 / body: PRNT_OBJ_3C8(param_1,0x10); return; */


void PRNT_OBJ_2CC(undefined4 param_1)

{
  PRNT_OBJ_3C8(param_1,0x10);
  return;
}



/* 800ae2d4 */
/* existing catalogue symbol. loop / invokes PRNT_OBJ_334, PRNT_OBJ_65C, _putchar, memchr */


/* WARNING: Removing unreachable block (ram,0x800ae470) */
/* WARNING: Removing unreachable block (ram,0x800ae4e0) */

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
    pcVar5 = s__null__80025428;
  }
  if (unaff_s4 < 0) {
    iVar7 = resident_entry_800adef8(pcVar5);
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



/* 800ae32c */
/* existing catalogue symbol. loop / invokes PRNT_OBJ_65C, _putchar */


/* WARNING: Removing unreachable block (ram,0x800ae470) */
/* WARNING: Removing unreachable block (ram,0x800ae4e0) */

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



/* 800ae334 */
/* existing catalogue symbol. invokes PRNT_OBJ_3C8 / body: PRNT_OBJ_3C8(param_1,10); return; */


/* WARNING: Removing unreachable block (ram,0x800ae344) */
/* WARNING: Removing unreachable block (ram,0x800ae34c) */

void PRNT_OBJ_33C(undefined4 param_1)

{
  PRNT_OBJ_3C8(param_1,10);
  return;
}



/* 800ae338 */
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



/* 800ae36c */
/* existing catalogue symbol. loop / invokes PRNT_OBJ_3B4, PRNT_OBJ_65C, _putchar */


/* WARNING: Removing unreachable block (ram,0x800ae470) */
/* WARNING: Removing unreachable block (ram,0x800ae3f8) */
/* WARNING: Removing unreachable block (ram,0x800ae440) */
/* WARNING: Removing unreachable block (ram,0x800ae454) */
/* WARNING: Removing unreachable block (ram,0x800ae4e0) */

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
  
  param_11 = s_0123456789ABCDEF_80025430;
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
      *(char *)puVar5 = s_0123456789ABCDEF_80025430[uVar3 % 0x10];
      uVar3 = uVar8;
    } while (uVar8 != 0);
    param_11 = s_0123456789abcdef_80025414;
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



/* 800ae378 */
/* existing catalogue symbol. loop / invokes PRNT_OBJ_3B4, PRNT_OBJ_65C, _putchar */


/* WARNING: Removing unreachable block (ram,0x800ae470) */
/* WARNING: Removing unreachable block (ram,0x800ae3f8) */
/* WARNING: Removing unreachable block (ram,0x800ae440) */
/* WARNING: Removing unreachable block (ram,0x800ae454) */
/* WARNING: Removing unreachable block (ram,0x800ae4e0) */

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



/* 800ae3ac */
/* existing catalogue symbol. loop / invokes PRNT_OBJ_65C, _putchar, trap */


/* WARNING: Removing unreachable block (ram,0x800ae470) */
/* WARNING: Removing unreachable block (ram,0x800ae4e0) */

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



/* 800ae3c0 */
/* existing catalogue symbol. loop / invokes PRNT_OBJ_65C, _putchar, trap */


/* WARNING: Removing unreachable block (ram,0x800ae470) */
/* WARNING: Removing unreachable block (ram,0x800ae4e0) */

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



/* 800ae3c4 */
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



/* 800ae464 */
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



/* 800ae584 */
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



/* 800ae628 */
/* existing catalogue symbol. invokes PRNT_OBJ_664, _putchar_flash / body: _putchar_flash(); PRNT_OBJ_664(); return; */


void PRNT_OBJ_630(void)

{
  _putchar_flash();
  PRNT_OBJ_664();
  return;
}



/* 800ae63c */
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
  
code_r0x800ae63c:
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
code_r0x800ae074:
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
    goto code_r0x800ae074;
  case 0x23:
    bVar6 = true;
    pbVar15 = unaff_s7;
    goto code_r0x800ae074;
  case 0x2a:
    ppiVar10 = unaff_s1 + 1;
    in_stack_00000044 = *unaff_s1;
    unaff_s1 = ppiVar10;
    pbVar15 = unaff_s7;
    if (-1 < (int)in_stack_00000044) goto code_r0x800ae074;
    in_stack_00000044 = (int *)-(int)in_stack_00000044;
  case 0x2d:
    uVar12 = uVar12 | 0x10;
    unaff_s1 = ppiVar10;
    pbVar15 = unaff_s7;
    goto code_r0x800ae074;
  case 0x2b:
    iVar16 = 0x2b;
    pbVar15 = unaff_s7;
    goto code_r0x800ae074;
  case 0x2e:
    pbVar15 = pbVar15 + 2;
    bVar1 = *pbVar15;
    if (bVar1 == 0x2a) {
      PRNT_OBJ_168();
      return;
    }
    piVar13 = (int *)0x0;
    while ((bVar1 < 0x80 && (uVar9 = (uint)*pbVar15, ((&DAT_800bca55)[uVar9] & 4) != 0))) {
      pbVar15 = pbVar15 + 1;
      bVar1 = *pbVar15;
      piVar13 = (int *)((int)piVar13 * 10 + -0x30 + uVar9);
    }
    pbVar15 = pbVar15 + -1;
    if ((int)piVar13 < 0) {
      PRNT_OBJ_7C();
      return;
    }
    goto code_r0x800ae074;
  case 0x30:
    uVar12 = uVar12 | 0x20;
    pbVar15 = unaff_s7;
    goto code_r0x800ae074;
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
    goto code_r0x800ae3c4;
  case 0x4c:
    pbVar15 = unaff_s7;
    goto code_r0x800ae074;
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
    in_stack_00000048 = s_0123456789ABCDEF_80025430;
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
code_r0x800ae3c4:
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
    goto code_r0x800ae074;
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
      pcVar11 = s__null__80025428;
    }
    if ((int)piVar13 < 0) {
      iVar14 = resident_entry_800adef8(pcVar11);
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
    goto code_r0x800ae464;
  }
  goto code_r0x800ae63c;
PRNT_OBJ_1EC:
  bVar4 = true;
  pbVar15 = unaff_s7;
  goto code_r0x800ae074;
PRNT_OBJ_630:
  _putchar_flash();
  PRNT_OBJ_664();
  return;
  while (((&DAT_800bca55)[*unaff_s7] & 4) != 0) {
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
  in_stack_00000048 = s_0123456789abcdef_80025414;
  if (bVar6) {
    iVar14 = (int)auStackX_0 - (int)pcVar11;
    if ((uVar9 != 8) || (iVar14 = (int)auStackX_0 - (int)pcVar11, cVar2 == '0')) goto PRNT_OBJ_468;
    pcVar11 = (char *)((int)piVar13 + -2);
    *pcVar11 = '0';
  }
  iVar14 = (int)auStackX_0 - (int)pcVar11;
PRNT_OBJ_468:
  iVar14 = iVar14 + 0x38;
code_r0x800ae464:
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



/* 800ae654 */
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
code_r0x800ae074:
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
        goto code_r0x800ae074;
      case 0x23:
        bVar6 = true;
        pbVar15 = unaff_s7;
        goto code_r0x800ae074;
      case 0x2a:
        ppiVar10 = unaff_s1 + 1;
        in_stack_00000044 = *unaff_s1;
        unaff_s1 = ppiVar10;
        pbVar15 = unaff_s7;
        if (-1 < (int)in_stack_00000044) goto code_r0x800ae074;
        in_stack_00000044 = (int *)-(int)in_stack_00000044;
      case 0x2d:
        uVar12 = uVar12 | 0x10;
        unaff_s1 = ppiVar10;
        pbVar15 = unaff_s7;
        goto code_r0x800ae074;
      case 0x2b:
        iVar16 = 0x2b;
        pbVar15 = unaff_s7;
        goto code_r0x800ae074;
      case 0x2e:
        pbVar15 = pbVar15 + 2;
        bVar1 = *pbVar15;
        if (bVar1 == 0x2a) {
          PRNT_OBJ_168();
          return;
        }
        piVar13 = (int *)0x0;
        while ((bVar1 < 0x80 && (uVar9 = (uint)*pbVar15, ((&DAT_800bca55)[uVar9] & 4) != 0))) {
          pbVar15 = pbVar15 + 1;
          bVar1 = *pbVar15;
          piVar13 = (int *)((int)piVar13 * 10 + -0x30 + uVar9);
        }
        pbVar15 = pbVar15 + -1;
        if ((int)piVar13 < 0) {
          PRNT_OBJ_7C();
          return;
        }
        goto code_r0x800ae074;
      case 0x30:
        uVar12 = uVar12 | 0x20;
        pbVar15 = unaff_s7;
        goto code_r0x800ae074;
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
        goto code_r0x800ae3c4;
      case 0x4c:
        pbVar15 = unaff_s7;
        goto code_r0x800ae074;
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
        in_stack_00000048 = s_0123456789ABCDEF_80025430;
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
code_r0x800ae3c4:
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
        goto code_r0x800ae074;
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
          pcVar11 = s__null__80025428;
        }
        if ((int)piVar13 < 0) {
          iVar14 = resident_entry_800adef8(pcVar11);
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
        goto code_r0x800ae464;
      }
    }
    _putchar(uVar9);
  } while( true );
PRNT_OBJ_1EC:
  bVar4 = true;
  pbVar15 = unaff_s7;
  goto code_r0x800ae074;
  while (((&DAT_800bca55)[*unaff_s7] & 4) != 0) {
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
  in_stack_00000048 = s_0123456789abcdef_80025414;
  if (bVar6) {
    iVar14 = (int)auStackX_0 - (int)pcVar11;
    if ((uVar9 != 8) || (iVar14 = (int)auStackX_0 - (int)pcVar11, uVar2 == '0')) goto PRNT_OBJ_468;
    pcVar11 = (char *)((int)piVar13 + -2);
    *pcVar11 = '0';
  }
  iVar14 = (int)auStackX_0 - (int)pcVar11;
PRNT_OBJ_468:
  iVar14 = iVar14 + 0x38;
code_r0x800ae464:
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



/* 800ae65c */
/* existing catalogue symbol. body: return; */


void PRNT_OBJ_664(void)

{
  return;
}



/* 800ae698 */
/* existing catalogue symbol. loop / invokes PUTCHAR_OBJ_9C, _putchar, write */


void _putchar(byte param_1)

{
  if (param_1 == 9) {
    do {
      _putchar(0x20);
    } while ((DAT_800bcae4 & 7) != 0);
  }
  else {
    if (param_1 == 10) {
      _putchar(0xd);
      DAT_800bcae4 = 0;
      PUTCHAR_OBJ_9C();
      return;
    }
    if (((int)(char)(&DAT_800bca55)[param_1] & 0x97U) != 0) {
      DAT_800bcae4 = DAT_800bcae4 + 1;
    }
    if (0x1f < DAT_800bcae8) {
      write(1,(void *)0x800cbf68,DAT_800bcae8);
      DAT_800bcae8 = 0;
    }
    *(byte *)(DAT_800bcae8 + -0x7ff34098) = param_1;
    DAT_800bcae8 = DAT_800bcae8 + 1;
  }
  return;
}



/* 800ae6d8 */
/* existing catalogue symbol. loop / invokes _putchar */


void PUTCHAR_OBJ_40(void)

{
  do {
    _putchar(0x20);
  } while ((DAT_800bcae4 & 7) != 0);
  return;
}



/* 800ae700 */
/* existing catalogue symbol. invokes write */


void PUTCHAR_OBJ_68(void)

{
  int in_v0;
  undefined unaff_s0;
  
  if (((int)(char)(&DAT_800bca55)[in_v0] & 0x97U) != 0) {
    DAT_800bcae4 = DAT_800bcae4 + 1;
  }
  if (0x1f < DAT_800bcae8) {
    write(1,(void *)0x800cbf68,DAT_800bcae8);
    DAT_800bcae8 = 0;
  }
  *(undefined *)(DAT_800bcae8 + -0x7ff34098) = unaff_s0;
  DAT_800bcae8 = DAT_800bcae8 + 1;
  return;
}



/* 800ae734 */
/* existing catalogue symbol. invokes write */


void PUTCHAR_OBJ_9C(void)

{
  undefined unaff_s0;
  
  if (0x1f < DAT_800bcae8) {
    write(1,(void *)0x800cbf68,DAT_800bcae8);
    DAT_800bcae8 = 0;
  }
  *(undefined *)(DAT_800bcae8 + -0x7ff34098) = unaff_s0;
  DAT_800bcae8 = DAT_800bcae8 + 1;
  return;
}



/* 800ae794 */
/* existing catalogue symbol. invokes write */


void _putchar_flash(void)

{
  if (0 < DAT_800bcae8) {
    write(1,(void *)0x800cbf68,DAT_800bcae8);
    DAT_800bcae8 = 0;
  }
  return;
}



/* 800ae79c */
/* unresolved. invokes write */


void resident_entry_800ae79c(undefined4 param_1,undefined4 param_2,int param_3)

{
  if (0 < param_3) {
    write(1,(void *)0x800cbf68,param_3);
    DAT_800bcae8 = 0;
  }
  return;
}



/* 800ae7d0 */
/* existing catalogue symbol. loop / invokes PUTCHAR_OBJ_1D4, _putchar, write */


void putchar(char param_1)

{
  if (param_1 == '\t') {
    do {
      _putchar(0x20);
    } while ((DAT_800bcae4 & 7) != 0);
  }
  else {
    if (param_1 == '\n') {
      _putchar(0xd);
      DAT_800bcae4 = 0;
      PUTCHAR_OBJ_1D4();
      return;
    }
    if (((int)(char)(&DAT_800bca55)[(byte)param_1] & 0x97U) != 0) {
      DAT_800bcae4 = DAT_800bcae4 + 1;
    }
    if (0x1f < DAT_800bcae8) {
      write(1,(void *)0x800cbf68,DAT_800bcae8);
      DAT_800bcae8 = 0;
    }
    *(char *)(DAT_800bcae8 + -0x7ff34098) = param_1;
    DAT_800bcae8 = DAT_800bcae8 + 1;
  }
  if (0 < DAT_800bcae8) {
    write(1,(void *)0x800cbf68,DAT_800bcae8);
    DAT_800bcae8 = 0;
  }
  return;
}



/* 800ae810 */
/* existing catalogue symbol. loop / invokes _putchar, write */


void PUTCHAR_OBJ_178(void)

{
  do {
    _putchar(0x20);
  } while ((DAT_800bcae4 & 7) != 0);
  if (0 < DAT_800bcae8) {
    write(1,(void *)0x800cbf68,DAT_800bcae8);
    DAT_800bcae8 = 0;
  }
  return;
}



/* 800ae838 */
/* existing catalogue symbol. invokes write */


void PUTCHAR_OBJ_1A0(void)

{
  int in_v0;
  undefined unaff_s0;
  
  if (((int)(char)(&DAT_800bca55)[in_v0] & 0x97U) != 0) {
    DAT_800bcae4 = DAT_800bcae4 + 1;
  }
  if (0x1f < DAT_800bcae8) {
    write(1,(void *)0x800cbf68,DAT_800bcae8);
    DAT_800bcae8 = 0;
  }
  *(undefined *)(DAT_800bcae8 + -0x7ff34098) = unaff_s0;
  DAT_800bcae8 = DAT_800bcae8 + 1;
  if (0 < DAT_800bcae8) {
    write(1,(void *)0x800cbf68,DAT_800bcae8);
    DAT_800bcae8 = 0;
  }
  return;
}



/* 800ae86c */
/* existing catalogue symbol. invokes write */


void PUTCHAR_OBJ_1D4(void)

{
  undefined unaff_s0;
  
  if (0x1f < DAT_800bcae8) {
    write(1,(void *)0x800cbf68,DAT_800bcae8);
    DAT_800bcae8 = 0;
  }
  *(undefined *)(DAT_800bcae8 + -0x7ff34098) = unaff_s0;
  DAT_800bcae8 = DAT_800bcae8 + 1;
  if (0 < DAT_800bcae8) {
    write(1,(void *)0x800cbf68,DAT_800bcae8);
    DAT_800bcae8 = 0;
  }
  return;
}



/* 800ae8f8 */
/* existing catalogue symbol. switch dispatch / loop / invokes SPRINTF_OBJ_1BC, SPRINTF_OBJ_258, SPRINTF_OBJ_29C, SPRINTF_OBJ_2E4, SPRINTF_OBJ_390, SPRINTF_OBJ_5A4, SPRINTF_OBJ_7A0, SPRINTF_OBJ_82C, memchr, memmove */


int sprintf(char *buffer,char *fmt,...)

{
  char cVar1;
  char *pcVar2;
  void *pvVar3;
  int *piVar4;
  char *pcVar5;
  int *piVar6;
  uchar *puVar7;
  int iVar8;
  int *in_a2;
  undefined4 in_a3;
  uint uVar9;
  int iVar10;
  char *local_res4;
  int *local_res8;
  undefined4 local_resc;
  byte bStack_39;
  undefined4 uStack_38;
  int *piStack_34;
  int *piStack_30;
  int **ppiStack_28;
  
  ppiStack_28 = &local_res8;
  iVar10 = 0;
  cVar1 = *fmt;
  local_res8 = in_a2;
  local_resc = in_a3;
  while (iVar8 = (int)cVar1, iVar8 != 0) {
    if (iVar8 != 0x25) {
SPRINTF_OBJ_794:
      buffer[iVar10] = (char)iVar8;
      iVar10 = SPRINTF_OBJ_82C();
      return iVar10;
    }
    uStack_38 = DAT_800bcaf4;
    piStack_34 = (int *)DAT_800bcaf8;
    piStack_30 = (int *)DAT_800bcafc;
    local_res4 = fmt;
    while( true ) {
      while( true ) {
        while( true ) {
          while( true ) {
            while( true ) {
              pcVar2 = local_res4 + 1;
              iVar8 = (int)local_res4[1];
              if (iVar8 != 0x2d) break;
              uStack_38 = uStack_38 | 1;
              local_res4 = pcVar2;
            }
            if (iVar8 != 0x2b) break;
            uStack_38 = uStack_38 | 2;
            local_res4 = pcVar2;
          }
          if (iVar8 != 0x20) break;
          uStack_38._0_2_ = CONCAT11(local_res4[1],(byte)uStack_38);
          local_res4 = pcVar2;
        }
        if (iVar8 != 0x23) break;
        uStack_38 = uStack_38 | 4;
        local_res4 = pcVar2;
      }
      if (iVar8 != 0x30) break;
      uStack_38 = uStack_38 | 8;
      local_res4 = pcVar2;
    }
    if (iVar8 == 0x2a) {
      piVar4 = *ppiStack_28;
      ppiStack_28 = ppiStack_28 + 1;
      piStack_34 = piVar4;
      if ((int)piVar4 < 0) {
        piStack_34 = (int *)-(int)piVar4;
        uStack_38 = uStack_38 | 1;
      }
      iVar10 = SPRINTF_OBJ_1BC(piVar4,(int)local_res4[2]);
      return iVar10;
    }
    while (local_res4 = pcVar2, pcVar2 = local_res4, iVar8 - 0x30U < 10) {
      piStack_34 = (int *)((int)piStack_34 * 10 + -0x30 + iVar8);
      pcVar2 = local_res4 + 1;
      iVar8 = (int)local_res4[1];
    }
    pcVar5 = (char *)0x23;
    if (iVar8 == 0x2e) {
      iVar8 = (int)local_res4[1];
      pcVar5 = local_res4;
      if (iVar8 == 0x2a) {
        piStack_30 = *ppiStack_28;
        ppiStack_28 = ppiStack_28 + 1;
        iVar10 = SPRINTF_OBJ_258(local_res4,(int)local_res4[2]);
        return iVar10;
      }
      while (local_res4 = pcVar5 + 1, iVar8 - 0x30U < 10) {
        piStack_30 = (int *)((int)piStack_30 * 10 + -0x30 + iVar8);
        iVar8 = (int)pcVar5[2];
        pcVar5 = local_res4;
      }
      pcVar5 = pcVar2;
      if (-1 < (int)piStack_30) {
        uStack_38 = uStack_38 | 0x10;
      }
    }
    piVar4 = &uStack_38;
    if ((uStack_38 & 1) != 0) {
      uStack_38 = uStack_38 & 0xfffffff7;
    }
    switch(iVar8) {
    case 0x4c:
      uStack_38 = uStack_38 | 0x80;
      iVar10 = SPRINTF_OBJ_29C(pcVar5,(int)local_res4[1]);
      return iVar10;
    default:
      if (iVar8 == 0x25) goto SPRINTF_OBJ_794;
      goto SPRINTF_OBJ_84C;
    case 99:
      ppiStack_28 = ppiStack_28 + 1;
      iVar10 = SPRINTF_OBJ_7A0();
      return iVar10;
    case 100:
    case 0x69:
      piVar6 = *ppiStack_28;
      if ((uStack_38 >> 5 & 1) != 0) {
        piVar6 = (int *)(int)(short)piVar6;
      }
      if ((int)piVar6 < 0) {
        uStack_38._0_2_ = CONCAT11(0x2d,(byte)uStack_38);
        ppiStack_28 = ppiStack_28 + 1;
        iVar10 = SPRINTF_OBJ_390(-(int)piVar6);
        return iVar10;
      }
      if ((uStack_38 >> 1 & 1) != 0) {
        uStack_38._0_2_ = CONCAT11(0x2b,(byte)uStack_38);
        ppiStack_28 = ppiStack_28 + 1;
        iVar10 = SPRINTF_OBJ_390();
        return iVar10;
      }
      goto code_r0x800aec88;
    case 0x68:
      iVar10 = SPRINTF_OBJ_2E4();
      return iVar10;
    case 0x6c:
      iVar10 = SPRINTF_OBJ_2E4();
      return iVar10;
    case 0x6e:
      piVar4 = *ppiStack_28;
      ppiStack_28 = ppiStack_28 + 1;
      if ((uStack_38 >> 5 & 1) != 0) {
        *(short *)piVar4 = (short)iVar10;
        iVar10 = SPRINTF_OBJ_82C();
        return iVar10;
      }
      *piVar4 = iVar10;
      iVar10 = SPRINTF_OBJ_82C();
      return iVar10;
    case 0x6f:
      piVar6 = *ppiStack_28;
      ppiStack_28 = ppiStack_28 + 1;
      if ((uStack_38 >> 5 & 1) != 0) {
        piVar6 = (int *)((uint)piVar6 & 0xffff);
      }
      if ((uStack_38 >> 4 & 1) == 0) {
        if ((uStack_38 >> 3 & 1) != 0) {
          piStack_30 = piStack_34;
        }
        if ((int)piStack_30 < 1) {
          piStack_30 = (int *)0x1;
        }
      }
      uVar9 = 0;
      for (; piVar6 != (int *)0x0; piVar6 = (int *)((uint)piVar6 >> 3)) {
        piVar4 = (int *)((int)piVar4 + -1);
        *(byte *)piVar4 = ((byte)piVar6 & 7) + 0x30;
        uVar9 = uVar9 + 1;
      }
      if ((((uStack_38 >> 2 & 1) != 0) && (uVar9 != 0)) && (*(byte *)piVar4 != 0x30)) {
        piVar4 = (int *)((int)piVar4 + -1);
        *(byte *)piVar4 = 0x30;
        uVar9 = uVar9 + 1;
      }
      if ((int)uVar9 < (int)piStack_30) {
        do {
          piVar4 = (int *)((int)piVar4 + -1);
          *(byte *)piVar4 = 0x30;
          uVar9 = uVar9 + 1;
        } while ((int)uVar9 < (int)piStack_30);
        iVar10 = SPRINTF_OBJ_7A0();
        return iVar10;
      }
      break;
    case 0x70:
      piStack_30 = (int *)0x8;
      uStack_38 = uStack_38 | 0x50;
    case 0x58:
      iVar10 = SPRINTF_OBJ_5A4();
      return iVar10;
    case 0x73:
      piVar4 = *ppiStack_28;
      ppiStack_28 = ppiStack_28 + 1;
      if ((uStack_38 >> 2 & 1) == 0) {
        if ((uStack_38 >> 4 & 1) == 0) {
          resident_entry_800adef8(piVar4);
          iVar10 = SPRINTF_OBJ_7A0();
          return iVar10;
        }
        pvVar3 = memchr((uchar *)piVar4,'\0',(int)piStack_30);
        uVar9 = (int)pvVar3 - (int)piVar4;
        if (pvVar3 == (void *)0x0) {
          iVar10 = SPRINTF_OBJ_7A0();
          return iVar10;
        }
      }
      else {
        uVar9 = (uint)*(byte *)piVar4;
        piVar4 = (int *)((int)piVar4 + 1);
        if (((uStack_38 >> 4 & 1) != 0) && ((int)piStack_30 < (int)uVar9)) {
          iVar10 = SPRINTF_OBJ_7A0();
          return iVar10;
        }
      }
      break;
    case 0x75:
      piVar6 = *ppiStack_28;
      if ((uStack_38 >> 5 & 1) != 0) {
        piVar6 = (int *)((uint)piVar6 & 0xffff);
      }
      uStack_38._0_2_ = (ushort)(byte)uStack_38;
code_r0x800aec88:
      ppiStack_28 = ppiStack_28 + 1;
      if ((uStack_38 >> 4 & 1) == 0) {
        if (((uStack_38 >> 3 & 1) != 0) && (piStack_30 = piStack_34, uStack_38._1_1_ != 0)) {
          piStack_30 = (int *)((int)piStack_34 + -1);
        }
        if ((int)piStack_30 < 1) {
          piStack_30 = (int *)0x1;
        }
      }
      uVar9 = 0;
      while (piVar6 != (int *)0x0) {
        piVar4 = (int *)((int)piVar4 + -1);
        uVar9 = uVar9 + 1;
        *(byte *)piVar4 = (char)piVar6 + (char)(int *)((uint)piVar6 / 10) * -10 + 0x30;
        piVar6 = (int *)((uint)piVar6 / 10);
      }
      for (; (int)uVar9 < (int)piStack_30; uVar9 = uVar9 + 1) {
        piVar4 = (int *)((int)piVar4 + -1);
        *(byte *)piVar4 = 0x30;
      }
      if (uStack_38._1_1_ != 0) {
        *(byte *)((int)piVar4 + -1) = uStack_38._1_1_;
        iVar10 = SPRINTF_OBJ_7A0();
        return iVar10;
      }
      break;
    case 0x78:
      piVar6 = *ppiStack_28;
      ppiStack_28 = ppiStack_28 + 1;
      if ((uStack_38 >> 5 & 1) != 0) {
        piVar6 = (int *)((uint)piVar6 & 0xffff);
      }
      if ((uStack_38 >> 4 & 1) == 0) {
        if (((uStack_38 >> 3 & 1) != 0) && (piStack_30 = piStack_34, (uStack_38 >> 2 & 1) != 0)) {
          piStack_30 = (int *)((int)piStack_34 + -2);
        }
        if ((int)piStack_30 < 1) {
          piStack_30 = (int *)0x1;
        }
      }
      uVar9 = 0;
      for (; piVar6 != (int *)0x0; piVar6 = (int *)((uint)piVar6 >> 4)) {
        piVar4 = (int *)((int)piVar4 + -1);
        uVar9 = uVar9 + 1;
        *(char *)piVar4 = s_0123456789abcdef_80025648[(uint)piVar6 & 0xf];
      }
      for (; (int)uVar9 < (int)piStack_30; uVar9 = uVar9 + 1) {
        piVar4 = (int *)((int)piVar4 + -1);
        *(byte *)piVar4 = 0x30;
      }
      if ((uStack_38 >> 2 & 1) != 0) {
        *(byte *)((int)piVar4 + -1) = (byte)iVar8;
        *(byte *)((int)piVar4 + -2) = 0x30;
        iVar10 = SPRINTF_OBJ_7A0();
        return iVar10;
      }
    }
    puVar7 = (uchar *)(buffer + iVar10);
    if (((int)uVar9 < (int)piStack_34) && ((uStack_38 & 1) == 0)) {
      do {
        buffer[iVar10] = ' ';
        piStack_34 = (int *)((int)piStack_34 + -1);
        iVar10 = iVar10 + 1;
      } while ((int)uVar9 < (int)piStack_34);
      puVar7 = (uchar *)(buffer + iVar10);
    }
    memmove(puVar7,(uchar *)piVar4,uVar9);
    iVar10 = iVar10 + uVar9;
    for (; (int)uVar9 < (int)piStack_34; uVar9 = uVar9 + 1) {
      buffer[iVar10] = ' ';
      iVar10 = iVar10 + 1;
    }
    fmt = local_res4 + 1;
    cVar1 = local_res4[1];
  }
SPRINTF_OBJ_84C:
  buffer[iVar10] = '\0';
  return iVar10;
}



/* 800ae904 */
/* unresolved. switch dispatch / loop / invokes SPRINTF_OBJ_1BC, SPRINTF_OBJ_258, SPRINTF_OBJ_29C, SPRINTF_OBJ_2E4, SPRINTF_OBJ_390, SPRINTF_OBJ_5A4, SPRINTF_OBJ_7A0, SPRINTF_OBJ_82C, memchr, memmove */


int resident_entry_800ae904(int param_1,char *param_2)

{
  char cVar1;
  char *pcVar2;
  void *pvVar3;
  int *piVar4;
  char *pcVar5;
  int *piVar6;
  uchar *puVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  char *local_res4;
  int *local_res8 [2];
  byte local_39;
  undefined4 local_38;
  int *local_34;
  int *local_30;
  int **local_28;
  
  local_28 = local_res8;
  iVar10 = 0;
  cVar1 = *param_2;
  while (iVar8 = (int)cVar1, iVar8 != 0) {
    if (iVar8 != 0x25) {
SPRINTF_OBJ_794:
      *(char *)(param_1 + iVar10) = (char)iVar8;
      iVar10 = SPRINTF_OBJ_82C();
      return iVar10;
    }
    local_38 = DAT_800bcaf4;
    local_34 = (int *)DAT_800bcaf8;
    local_30 = (int *)DAT_800bcafc;
    local_res4 = param_2;
    while( true ) {
      while( true ) {
        while( true ) {
          while( true ) {
            while( true ) {
              pcVar2 = local_res4 + 1;
              iVar8 = (int)local_res4[1];
              if (iVar8 != 0x2d) break;
              local_38 = local_38 | 1;
              local_res4 = pcVar2;
            }
            if (iVar8 != 0x2b) break;
            local_38 = local_38 | 2;
            local_res4 = pcVar2;
          }
          if (iVar8 != 0x20) break;
          local_38._0_2_ = CONCAT11(local_res4[1],(byte)local_38);
          local_res4 = pcVar2;
        }
        if (iVar8 != 0x23) break;
        local_38 = local_38 | 4;
        local_res4 = pcVar2;
      }
      if (iVar8 != 0x30) break;
      local_38 = local_38 | 8;
      local_res4 = pcVar2;
    }
    if (iVar8 == 0x2a) {
      piVar4 = *local_28;
      local_28 = local_28 + 1;
      local_34 = piVar4;
      if ((int)piVar4 < 0) {
        local_34 = (int *)-(int)piVar4;
        local_38 = local_38 | 1;
      }
      iVar10 = SPRINTF_OBJ_1BC(piVar4,(int)local_res4[2]);
      return iVar10;
    }
    while (local_res4 = pcVar2, pcVar2 = local_res4, iVar8 - 0x30U < 10) {
      local_34 = (int *)((int)local_34 * 10 + -0x30 + iVar8);
      pcVar2 = local_res4 + 1;
      iVar8 = (int)local_res4[1];
    }
    pcVar5 = (char *)0x23;
    if (iVar8 == 0x2e) {
      iVar8 = (int)local_res4[1];
      pcVar5 = local_res4;
      if (iVar8 == 0x2a) {
        local_30 = *local_28;
        local_28 = local_28 + 1;
        iVar10 = SPRINTF_OBJ_258(local_res4,(int)local_res4[2]);
        return iVar10;
      }
      while (local_res4 = pcVar5 + 1, iVar8 - 0x30U < 10) {
        local_30 = (int *)((int)local_30 * 10 + -0x30 + iVar8);
        iVar8 = (int)pcVar5[2];
        pcVar5 = local_res4;
      }
      pcVar5 = pcVar2;
      if (-1 < (int)local_30) {
        local_38 = local_38 | 0x10;
      }
    }
    piVar4 = &local_38;
    if ((local_38 & 1) != 0) {
      local_38 = local_38 & 0xfffffff7;
    }
    switch(iVar8) {
    case 0x4c:
      local_38 = local_38 | 0x80;
      iVar10 = SPRINTF_OBJ_29C(pcVar5,(int)local_res4[1]);
      return iVar10;
    default:
      if (iVar8 == 0x25) goto SPRINTF_OBJ_794;
      goto SPRINTF_OBJ_84C;
    case 99:
      local_28 = local_28 + 1;
      iVar10 = SPRINTF_OBJ_7A0();
      return iVar10;
    case 100:
    case 0x69:
      piVar6 = *local_28;
      if ((local_38 >> 5 & 1) != 0) {
        piVar6 = (int *)(int)(short)piVar6;
      }
      if ((int)piVar6 < 0) {
        local_38._0_2_ = CONCAT11(0x2d,(byte)local_38);
        local_28 = local_28 + 1;
        iVar10 = SPRINTF_OBJ_390(-(int)piVar6);
        return iVar10;
      }
      if ((local_38 >> 1 & 1) != 0) {
        local_38._0_2_ = CONCAT11(0x2b,(byte)local_38);
        local_28 = local_28 + 1;
        iVar10 = SPRINTF_OBJ_390();
        return iVar10;
      }
      goto code_r0x800aec88;
    case 0x68:
      iVar10 = SPRINTF_OBJ_2E4();
      return iVar10;
    case 0x6c:
      iVar10 = SPRINTF_OBJ_2E4();
      return iVar10;
    case 0x6e:
      piVar4 = *local_28;
      local_28 = local_28 + 1;
      if ((local_38 >> 5 & 1) != 0) {
        *(short *)piVar4 = (short)iVar10;
        iVar10 = SPRINTF_OBJ_82C();
        return iVar10;
      }
      *piVar4 = iVar10;
      iVar10 = SPRINTF_OBJ_82C();
      return iVar10;
    case 0x6f:
      piVar6 = *local_28;
      local_28 = local_28 + 1;
      if ((local_38 >> 5 & 1) != 0) {
        piVar6 = (int *)((uint)piVar6 & 0xffff);
      }
      if ((local_38 >> 4 & 1) == 0) {
        if ((local_38 >> 3 & 1) != 0) {
          local_30 = local_34;
        }
        if ((int)local_30 < 1) {
          local_30 = (int *)0x1;
        }
      }
      uVar9 = 0;
      for (; piVar6 != (int *)0x0; piVar6 = (int *)((uint)piVar6 >> 3)) {
        piVar4 = (int *)((int)piVar4 + -1);
        *(byte *)piVar4 = ((byte)piVar6 & 7) + 0x30;
        uVar9 = uVar9 + 1;
      }
      if ((((local_38 >> 2 & 1) != 0) && (uVar9 != 0)) && (*(byte *)piVar4 != 0x30)) {
        piVar4 = (int *)((int)piVar4 + -1);
        *(byte *)piVar4 = 0x30;
        uVar9 = uVar9 + 1;
      }
      if ((int)uVar9 < (int)local_30) {
        do {
          piVar4 = (int *)((int)piVar4 + -1);
          *(byte *)piVar4 = 0x30;
          uVar9 = uVar9 + 1;
        } while ((int)uVar9 < (int)local_30);
        iVar10 = SPRINTF_OBJ_7A0();
        return iVar10;
      }
      break;
    case 0x70:
      local_30 = (int *)0x8;
      local_38 = local_38 | 0x50;
    case 0x58:
      iVar10 = SPRINTF_OBJ_5A4();
      return iVar10;
    case 0x73:
      piVar4 = *local_28;
      local_28 = local_28 + 1;
      if ((local_38 >> 2 & 1) == 0) {
        if ((local_38 >> 4 & 1) == 0) {
          resident_entry_800adef8(piVar4);
          iVar10 = SPRINTF_OBJ_7A0();
          return iVar10;
        }
        pvVar3 = memchr((uchar *)piVar4,'\0',(int)local_30);
        uVar9 = (int)pvVar3 - (int)piVar4;
        if (pvVar3 == (void *)0x0) {
          iVar10 = SPRINTF_OBJ_7A0();
          return iVar10;
        }
      }
      else {
        uVar9 = (uint)*(byte *)piVar4;
        piVar4 = (int *)((int)piVar4 + 1);
        if (((local_38 >> 4 & 1) != 0) && ((int)local_30 < (int)uVar9)) {
          iVar10 = SPRINTF_OBJ_7A0();
          return iVar10;
        }
      }
      break;
    case 0x75:
      piVar6 = *local_28;
      if ((local_38 >> 5 & 1) != 0) {
        piVar6 = (int *)((uint)piVar6 & 0xffff);
      }
      local_38._0_2_ = (ushort)(byte)local_38;
code_r0x800aec88:
      local_28 = local_28 + 1;
      if ((local_38 >> 4 & 1) == 0) {
        if (((local_38 >> 3 & 1) != 0) && (local_30 = local_34, local_38._1_1_ != 0)) {
          local_30 = (int *)((int)local_34 + -1);
        }
        if ((int)local_30 < 1) {
          local_30 = (int *)0x1;
        }
      }
      uVar9 = 0;
      while (piVar6 != (int *)0x0) {
        piVar4 = (int *)((int)piVar4 + -1);
        uVar9 = uVar9 + 1;
        *(byte *)piVar4 = (char)piVar6 + (char)(int *)((uint)piVar6 / 10) * -10 + 0x30;
        piVar6 = (int *)((uint)piVar6 / 10);
      }
      for (; (int)uVar9 < (int)local_30; uVar9 = uVar9 + 1) {
        piVar4 = (int *)((int)piVar4 + -1);
        *(byte *)piVar4 = 0x30;
      }
      if (local_38._1_1_ != 0) {
        *(byte *)((int)piVar4 + -1) = local_38._1_1_;
        iVar10 = SPRINTF_OBJ_7A0();
        return iVar10;
      }
      break;
    case 0x78:
      piVar6 = *local_28;
      local_28 = local_28 + 1;
      if ((local_38 >> 5 & 1) != 0) {
        piVar6 = (int *)((uint)piVar6 & 0xffff);
      }
      if ((local_38 >> 4 & 1) == 0) {
        if (((local_38 >> 3 & 1) != 0) && (local_30 = local_34, (local_38 >> 2 & 1) != 0)) {
          local_30 = (int *)((int)local_34 + -2);
        }
        if ((int)local_30 < 1) {
          local_30 = (int *)0x1;
        }
      }
      uVar9 = 0;
      for (; piVar6 != (int *)0x0; piVar6 = (int *)((uint)piVar6 >> 4)) {
        piVar4 = (int *)((int)piVar4 + -1);
        uVar9 = uVar9 + 1;
        *(char *)piVar4 = s_0123456789abcdef_80025648[(uint)piVar6 & 0xf];
      }
      for (; (int)uVar9 < (int)local_30; uVar9 = uVar9 + 1) {
        piVar4 = (int *)((int)piVar4 + -1);
        *(byte *)piVar4 = 0x30;
      }
      if ((local_38 >> 2 & 1) != 0) {
        *(byte *)((int)piVar4 + -1) = (byte)iVar8;
        *(byte *)((int)piVar4 + -2) = 0x30;
        iVar10 = SPRINTF_OBJ_7A0();
        return iVar10;
      }
    }
    puVar7 = (uchar *)(param_1 + iVar10);
    if (((int)uVar9 < (int)local_34) && ((local_38 & 1) == 0)) {
      do {
        *(undefined *)(param_1 + iVar10) = 0x20;
        local_34 = (int *)((int)local_34 + -1);
        iVar10 = iVar10 + 1;
      } while ((int)uVar9 < (int)local_34);
      puVar7 = (uchar *)(param_1 + iVar10);
    }
    memmove(puVar7,(uchar *)piVar4,uVar9);
    iVar10 = iVar10 + uVar9;
    for (; (int)uVar9 < (int)local_34; uVar9 = uVar9 + 1) {
      *(undefined *)(param_1 + iVar10) = 0x20;
      iVar10 = iVar10 + 1;
    }
    param_2 = local_res4 + 1;
    cVar1 = local_res4[1];
  }
SPRINTF_OBJ_84C:
  *(undefined *)(param_1 + iVar10) = 0;
  return iVar10;
}



/* 800ae988 */
/* existing catalogue symbol. switch dispatch / loop / invokes SPRINTF_OBJ_1BC, SPRINTF_OBJ_258, SPRINTF_OBJ_29C, SPRINTF_OBJ_2E4, SPRINTF_OBJ_390, SPRINTF_OBJ_5A4, SPRINTF_OBJ_7A0, SPRINTF_OBJ_82C, memchr, memmove */


int SPRINTF_OBJ_90(int param_1)

{
  int iVar1;
  void *pvVar2;
  int in_v1;
  int *piVar3;
  uchar *puVar4;
  int iVar5;
  uint uVar6;
  int *piVar7;
  int unaff_s2;
  int unaff_s3;
  int unaff_s4;
  int unaff_s5;
  int unaff_s6;
  byte bVar8;
  uint in_stack_00000210;
  int in_stack_00000214;
  int in_stack_00000218;
  int **in_stack_00000220;
  int in_stack_0000024c;
  int iVar9;
  int iVar10;
  
  do {
    while( true ) {
      while( true ) {
        while( true ) {
          while( true ) {
            while( true ) {
              iVar1 = in_stack_0000024c + 1;
              iVar5 = (int)*(char *)(in_stack_0000024c + 1);
              if (iVar5 != unaff_s5) break;
              in_stack_00000210 = in_stack_00000210 | 1;
              in_stack_0000024c = iVar1;
            }
            if (iVar5 != unaff_s6) break;
            in_stack_00000210 = in_stack_00000210 | 2;
            in_stack_0000024c = iVar1;
          }
          if (iVar5 != unaff_s4) break;
          in_stack_00000210 =
               (uint)CONCAT11(*(char *)(in_stack_0000024c + 1),(char)in_stack_00000210);
          in_stack_0000024c = iVar1;
        }
        if (iVar5 != param_1) break;
        in_stack_00000210 = in_stack_00000210 | 4;
        in_stack_0000024c = iVar1;
      }
      if (iVar5 != in_v1) break;
      in_stack_00000210 = in_stack_00000210 | 8;
      in_stack_0000024c = iVar1;
    }
    if (iVar5 == 0x2a) {
      iVar1 = SPRINTF_OBJ_1BC(*in_stack_00000220,(int)*(char *)(in_stack_0000024c + 2));
      return iVar1;
    }
    while (iVar5 - 0x30U < 10) {
      in_stack_00000214 = in_stack_00000214 * 10 + -0x30 + iVar5;
      iVar5 = (int)*(char *)(iVar1 + 1);
      iVar1 = iVar1 + 1;
    }
    iVar9 = iVar1;
    if (iVar5 == 0x2e) {
      iVar5 = (int)*(char *)(iVar1 + 1);
      iVar10 = iVar1;
      if (iVar5 == 0x2a) {
        iVar1 = SPRINTF_OBJ_258(iVar1,(int)*(char *)(iVar1 + 2));
        return iVar1;
      }
      while (iVar9 = iVar10 + 1, iVar5 - 0x30U < 10) {
        in_stack_00000218 = in_stack_00000218 * 10 + -0x30 + iVar5;
        iVar5 = (int)*(char *)(iVar10 + 2);
        iVar10 = iVar9;
      }
      param_1 = iVar1;
      if (-1 < in_stack_00000218) {
        in_stack_00000210 = in_stack_00000210 | 0x10;
      }
    }
    piVar7 = (int *)&stack0x00000210;
    if ((in_stack_00000210 & 1) != 0) {
      in_stack_00000210 = in_stack_00000210 & 0xfffffff7;
    }
    switch(iVar5) {
    case 0x4c:
      iVar1 = SPRINTF_OBJ_29C(param_1,(int)*(char *)(iVar9 + 1));
      return iVar1;
    default:
      if (iVar5 != 0x25) goto SPRINTF_OBJ_84C;
SPRINTF_OBJ_794:
      *(char *)(unaff_s3 + unaff_s2) = (char)iVar5;
      iVar1 = SPRINTF_OBJ_82C();
      return iVar1;
    case 99:
      iVar1 = SPRINTF_OBJ_7A0();
      return iVar1;
    case 100:
    case 0x69:
      piVar3 = *in_stack_00000220;
      if ((in_stack_00000210 >> 5 & 1) != 0) {
        piVar3 = (int *)(int)(short)piVar3;
      }
      if ((int)piVar3 < 0) {
        iVar1 = SPRINTF_OBJ_390(-(int)piVar3);
        return iVar1;
      }
      if ((in_stack_00000210 >> 1 & 1) != 0) {
        iVar1 = SPRINTF_OBJ_390();
        return iVar1;
      }
      goto code_r0x800aec88;
    case 0x68:
      iVar1 = SPRINTF_OBJ_2E4();
      return iVar1;
    case 0x6c:
      iVar1 = SPRINTF_OBJ_2E4();
      return iVar1;
    case 0x6e:
      if ((in_stack_00000210 >> 5 & 1) != 0) {
        *(short *)*in_stack_00000220 = (short)unaff_s2;
        iVar1 = SPRINTF_OBJ_82C();
        return iVar1;
      }
      **in_stack_00000220 = unaff_s2;
      iVar1 = SPRINTF_OBJ_82C();
      return iVar1;
    case 0x6f:
      piVar3 = *in_stack_00000220;
      in_stack_00000220 = in_stack_00000220 + 1;
      if ((in_stack_00000210 >> 5 & 1) != 0) {
        piVar3 = (int *)((uint)piVar3 & 0xffff);
      }
      if ((in_stack_00000210 >> 4 & 1) == 0) {
        if ((in_stack_00000210 >> 3 & 1) != 0) {
          in_stack_00000218 = in_stack_00000214;
        }
        if (in_stack_00000218 < 1) {
          in_stack_00000218 = 1;
        }
      }
      uVar6 = 0;
      for (; piVar3 != (int *)0x0; piVar3 = (int *)((uint)piVar3 >> 3)) {
        piVar7 = (int *)((int)piVar7 + -1);
        *(byte *)piVar7 = ((byte)piVar3 & 7) + 0x30;
        uVar6 = uVar6 + 1;
      }
      if ((((in_stack_00000210 >> 2 & 1) != 0) && (uVar6 != 0)) && (*(byte *)piVar7 != 0x30)) {
        piVar7 = (int *)((int)piVar7 + -1);
        *(byte *)piVar7 = 0x30;
        uVar6 = uVar6 + 1;
      }
      if ((int)uVar6 < in_stack_00000218) {
        do {
          piVar7 = (int *)((int)piVar7 + -1);
          *(byte *)piVar7 = 0x30;
          uVar6 = uVar6 + 1;
        } while ((int)uVar6 < in_stack_00000218);
        iVar1 = SPRINTF_OBJ_7A0();
        return iVar1;
      }
      break;
    case 0x70:
    case 0x58:
      iVar1 = SPRINTF_OBJ_5A4();
      return iVar1;
    case 0x73:
      piVar7 = *in_stack_00000220;
      in_stack_00000220 = in_stack_00000220 + 1;
      if ((in_stack_00000210 >> 2 & 1) == 0) {
        if ((in_stack_00000210 >> 4 & 1) == 0) {
          resident_entry_800adef8(piVar7);
          iVar1 = SPRINTF_OBJ_7A0();
          return iVar1;
        }
        pvVar2 = memchr((uchar *)piVar7,'\0',in_stack_00000218);
        uVar6 = (int)pvVar2 - (int)piVar7;
        if (pvVar2 == (void *)0x0) {
          iVar1 = SPRINTF_OBJ_7A0();
          return iVar1;
        }
      }
      else {
        uVar6 = (uint)*(byte *)piVar7;
        piVar7 = (int *)((int)piVar7 + 1);
        if (((in_stack_00000210 >> 4 & 1) != 0) && (in_stack_00000218 < (int)uVar6)) {
          iVar1 = SPRINTF_OBJ_7A0();
          return iVar1;
        }
      }
      break;
    case 0x75:
      piVar3 = *in_stack_00000220;
      if ((in_stack_00000210 >> 5 & 1) != 0) {
        piVar3 = (int *)((uint)piVar3 & 0xffff);
      }
      in_stack_00000210 = in_stack_00000210 & 0xff;
code_r0x800aec88:
      in_stack_00000220 = in_stack_00000220 + 1;
      bVar8 = (byte)(in_stack_00000210 >> 8);
      if ((in_stack_00000210 >> 4 & 1) == 0) {
        if (((in_stack_00000210 >> 3 & 1) != 0) &&
           (in_stack_00000218 = in_stack_00000214, bVar8 != 0)) {
          in_stack_00000218 = in_stack_00000214 + -1;
        }
        if (in_stack_00000218 < 1) {
          in_stack_00000218 = 1;
        }
      }
      uVar6 = 0;
      while (piVar3 != (int *)0x0) {
        piVar7 = (int *)((int)piVar7 + -1);
        uVar6 = uVar6 + 1;
        *(byte *)piVar7 = (char)piVar3 + (char)(int *)((uint)piVar3 / 10) * -10 + 0x30;
        piVar3 = (int *)((uint)piVar3 / 10);
      }
      for (; (int)uVar6 < in_stack_00000218; uVar6 = uVar6 + 1) {
        piVar7 = (int *)((int)piVar7 + -1);
        *(byte *)piVar7 = 0x30;
      }
      if (bVar8 != 0) {
        *(byte *)((int)piVar7 + -1) = bVar8;
        iVar1 = SPRINTF_OBJ_7A0();
        return iVar1;
      }
      break;
    case 0x78:
      piVar3 = *in_stack_00000220;
      in_stack_00000220 = in_stack_00000220 + 1;
      if ((in_stack_00000210 >> 5 & 1) != 0) {
        piVar3 = (int *)((uint)piVar3 & 0xffff);
      }
      if ((in_stack_00000210 >> 4 & 1) == 0) {
        if (((in_stack_00000210 >> 3 & 1) != 0) &&
           (in_stack_00000218 = in_stack_00000214, (in_stack_00000210 >> 2 & 1) != 0)) {
          in_stack_00000218 = in_stack_00000214 + -2;
        }
        if (in_stack_00000218 < 1) {
          in_stack_00000218 = 1;
        }
      }
      uVar6 = 0;
      for (; piVar3 != (int *)0x0; piVar3 = (int *)((uint)piVar3 >> 4)) {
        piVar7 = (int *)((int)piVar7 + -1);
        uVar6 = uVar6 + 1;
        *(char *)piVar7 = s_0123456789abcdef_80025648[(uint)piVar3 & 0xf];
      }
      for (; (int)uVar6 < in_stack_00000218; uVar6 = uVar6 + 1) {
        piVar7 = (int *)((int)piVar7 + -1);
        *(byte *)piVar7 = 0x30;
      }
      if ((in_stack_00000210 >> 2 & 1) != 0) {
        *(byte *)((int)piVar7 + -1) = (byte)iVar5;
        *(byte *)((int)piVar7 + -2) = 0x30;
        iVar1 = SPRINTF_OBJ_7A0();
        return iVar1;
      }
    }
    puVar4 = (uchar *)(unaff_s3 + unaff_s2);
    if (((int)uVar6 < in_stack_00000214) && ((in_stack_00000210 & 1) == 0)) {
      do {
        *(char *)(unaff_s3 + unaff_s2) = (char)unaff_s4;
        in_stack_00000214 = in_stack_00000214 + -1;
        unaff_s2 = unaff_s2 + 1;
      } while ((int)uVar6 < in_stack_00000214);
      puVar4 = (uchar *)(unaff_s3 + unaff_s2);
    }
    memmove(puVar4,(uchar *)piVar7,uVar6);
    unaff_s2 = unaff_s2 + uVar6;
    for (; (int)uVar6 < in_stack_00000214; uVar6 = uVar6 + 1) {
      *(char *)(unaff_s3 + unaff_s2) = (char)unaff_s4;
      unaff_s2 = unaff_s2 + 1;
    }
    in_stack_0000024c = iVar9 + 1;
    iVar5 = (int)*(char *)(iVar9 + 1);
    if (iVar5 == 0) {
SPRINTF_OBJ_84C:
      *(undefined *)(unaff_s3 + unaff_s2) = 0;
      return unaff_s2;
    }
    if (iVar5 != 0x25) goto SPRINTF_OBJ_794;
    param_1 = 0x23;
    in_v1 = 0x30;
    in_stack_00000210 = DAT_800bcaf4;
    in_stack_00000214 = DAT_800bcaf8;
    in_stack_00000218 = DAT_800bcafc;
  } while( true );
}



/* 800aeab4 */
/* existing catalogue symbol. switch dispatch / loop / invokes SPRINTF_OBJ_1BC, SPRINTF_OBJ_258, SPRINTF_OBJ_29C, SPRINTF_OBJ_2E4, SPRINTF_OBJ_390, SPRINTF_OBJ_5A4, SPRINTF_OBJ_7A0, SPRINTF_OBJ_82C, memchr, memmove */


int SPRINTF_OBJ_1BC(int param_1,int param_2)

{
  int in_v0;
  void *pvVar1;
  int *piVar2;
  uchar *puVar3;
  uint uVar4;
  int *piVar5;
  int unaff_s2;
  int unaff_s3;
  int unaff_s4;
  int unaff_s5;
  int unaff_s6;
  byte bVar6;
  uint in_stack_00000210;
  int in_stack_00000214;
  int in_stack_00000218;
  int **in_stack_00000220;
  int in_stack_0000024c;
  int iVar7;
  int iVar8;
  
  do {
    iVar7 = in_stack_0000024c;
    if (param_2 == in_v0) {
      param_2 = (int)*(char *)(in_stack_0000024c + 1);
      iVar8 = in_stack_0000024c;
      if (param_2 == 0x2a) {
        iVar7 = SPRINTF_OBJ_258(in_stack_0000024c,(int)*(char *)(in_stack_0000024c + 2));
        return iVar7;
      }
      while (iVar7 = iVar8 + 1, param_2 - 0x30U < 10) {
        in_stack_00000218 = in_stack_00000218 * 10 + -0x30 + param_2;
        param_2 = (int)*(char *)(iVar8 + 2);
        iVar8 = iVar7;
      }
      param_1 = in_stack_0000024c;
      if (-1 < in_stack_00000218) {
        in_stack_00000210 = in_stack_00000210 | 0x10;
      }
    }
    piVar5 = (int *)&stack0x00000210;
    if ((in_stack_00000210 & 1) != 0) {
      in_stack_00000210 = in_stack_00000210 & 0xfffffff7;
    }
    switch(param_2) {
    case 0x4c:
      iVar7 = SPRINTF_OBJ_29C(param_1,(int)*(char *)(iVar7 + 1));
      return iVar7;
    default:
      if (param_2 != 0x25) goto SPRINTF_OBJ_84C;
      goto SPRINTF_OBJ_794;
    case 99:
      iVar7 = SPRINTF_OBJ_7A0();
      return iVar7;
    case 100:
    case 0x69:
      piVar2 = *in_stack_00000220;
      if ((in_stack_00000210 >> 5 & 1) != 0) {
        piVar2 = (int *)(int)(short)piVar2;
      }
      if ((int)piVar2 < 0) {
        iVar7 = SPRINTF_OBJ_390(-(int)piVar2);
        return iVar7;
      }
      if ((in_stack_00000210 >> 1 & 1) != 0) {
        iVar7 = SPRINTF_OBJ_390();
        return iVar7;
      }
      goto code_r0x800aec88;
    case 0x68:
      iVar7 = SPRINTF_OBJ_2E4();
      return iVar7;
    case 0x6c:
      iVar7 = SPRINTF_OBJ_2E4();
      return iVar7;
    case 0x6e:
      if ((in_stack_00000210 >> 5 & 1) != 0) {
        *(short *)*in_stack_00000220 = (short)unaff_s2;
        iVar7 = SPRINTF_OBJ_82C();
        return iVar7;
      }
      **in_stack_00000220 = unaff_s2;
      iVar7 = SPRINTF_OBJ_82C();
      return iVar7;
    case 0x6f:
      piVar2 = *in_stack_00000220;
      in_stack_00000220 = in_stack_00000220 + 1;
      if ((in_stack_00000210 >> 5 & 1) != 0) {
        piVar2 = (int *)((uint)piVar2 & 0xffff);
      }
      if ((in_stack_00000210 >> 4 & 1) == 0) {
        if ((in_stack_00000210 >> 3 & 1) != 0) {
          in_stack_00000218 = in_stack_00000214;
        }
        if (in_stack_00000218 < 1) {
          in_stack_00000218 = 1;
        }
      }
      uVar4 = 0;
      for (; piVar2 != (int *)0x0; piVar2 = (int *)((uint)piVar2 >> 3)) {
        piVar5 = (int *)((int)piVar5 + -1);
        *(byte *)piVar5 = ((byte)piVar2 & 7) + 0x30;
        uVar4 = uVar4 + 1;
      }
      if ((((in_stack_00000210 >> 2 & 1) != 0) && (uVar4 != 0)) && (*(byte *)piVar5 != 0x30)) {
        piVar5 = (int *)((int)piVar5 + -1);
        *(byte *)piVar5 = 0x30;
        uVar4 = uVar4 + 1;
      }
      if ((int)uVar4 < in_stack_00000218) {
        do {
          piVar5 = (int *)((int)piVar5 + -1);
          *(byte *)piVar5 = 0x30;
          uVar4 = uVar4 + 1;
        } while ((int)uVar4 < in_stack_00000218);
        iVar7 = SPRINTF_OBJ_7A0();
        return iVar7;
      }
      break;
    case 0x70:
    case 0x58:
      iVar7 = SPRINTF_OBJ_5A4();
      return iVar7;
    case 0x73:
      piVar5 = *in_stack_00000220;
      in_stack_00000220 = in_stack_00000220 + 1;
      if ((in_stack_00000210 >> 2 & 1) == 0) {
        if ((in_stack_00000210 >> 4 & 1) == 0) {
          resident_entry_800adef8(piVar5);
          iVar7 = SPRINTF_OBJ_7A0();
          return iVar7;
        }
        pvVar1 = memchr((uchar *)piVar5,'\0',in_stack_00000218);
        uVar4 = (int)pvVar1 - (int)piVar5;
        if (pvVar1 == (void *)0x0) {
          iVar7 = SPRINTF_OBJ_7A0();
          return iVar7;
        }
      }
      else {
        uVar4 = (uint)*(byte *)piVar5;
        piVar5 = (int *)((int)piVar5 + 1);
        if (((in_stack_00000210 >> 4 & 1) != 0) && (in_stack_00000218 < (int)uVar4)) {
          iVar7 = SPRINTF_OBJ_7A0();
          return iVar7;
        }
      }
      break;
    case 0x75:
      piVar2 = *in_stack_00000220;
      if ((in_stack_00000210 >> 5 & 1) != 0) {
        piVar2 = (int *)((uint)piVar2 & 0xffff);
      }
      in_stack_00000210 = in_stack_00000210 & 0xff;
code_r0x800aec88:
      in_stack_00000220 = in_stack_00000220 + 1;
      bVar6 = (byte)(in_stack_00000210 >> 8);
      if ((in_stack_00000210 >> 4 & 1) == 0) {
        if (((in_stack_00000210 >> 3 & 1) != 0) &&
           (in_stack_00000218 = in_stack_00000214, bVar6 != 0)) {
          in_stack_00000218 = in_stack_00000214 + -1;
        }
        if (in_stack_00000218 < 1) {
          in_stack_00000218 = 1;
        }
      }
      uVar4 = 0;
      while (piVar2 != (int *)0x0) {
        piVar5 = (int *)((int)piVar5 + -1);
        uVar4 = uVar4 + 1;
        *(byte *)piVar5 = (char)piVar2 + (char)(int *)((uint)piVar2 / 10) * -10 + 0x30;
        piVar2 = (int *)((uint)piVar2 / 10);
      }
      for (; (int)uVar4 < in_stack_00000218; uVar4 = uVar4 + 1) {
        piVar5 = (int *)((int)piVar5 + -1);
        *(byte *)piVar5 = 0x30;
      }
      if (bVar6 != 0) {
        *(byte *)((int)piVar5 + -1) = bVar6;
        iVar7 = SPRINTF_OBJ_7A0();
        return iVar7;
      }
      break;
    case 0x78:
      piVar2 = *in_stack_00000220;
      in_stack_00000220 = in_stack_00000220 + 1;
      if ((in_stack_00000210 >> 5 & 1) != 0) {
        piVar2 = (int *)((uint)piVar2 & 0xffff);
      }
      if ((in_stack_00000210 >> 4 & 1) == 0) {
        if (((in_stack_00000210 >> 3 & 1) != 0) &&
           (in_stack_00000218 = in_stack_00000214, (in_stack_00000210 >> 2 & 1) != 0)) {
          in_stack_00000218 = in_stack_00000214 + -2;
        }
        if (in_stack_00000218 < 1) {
          in_stack_00000218 = 1;
        }
      }
      uVar4 = 0;
      for (; piVar2 != (int *)0x0; piVar2 = (int *)((uint)piVar2 >> 4)) {
        piVar5 = (int *)((int)piVar5 + -1);
        uVar4 = uVar4 + 1;
        *(char *)piVar5 = s_0123456789abcdef_80025648[(uint)piVar2 & 0xf];
      }
      for (; (int)uVar4 < in_stack_00000218; uVar4 = uVar4 + 1) {
        piVar5 = (int *)((int)piVar5 + -1);
        *(byte *)piVar5 = 0x30;
      }
      if ((in_stack_00000210 >> 2 & 1) != 0) {
        *(byte *)((int)piVar5 + -1) = (byte)param_2;
        *(byte *)((int)piVar5 + -2) = 0x30;
        iVar7 = SPRINTF_OBJ_7A0();
        return iVar7;
      }
    }
    puVar3 = (uchar *)(unaff_s3 + unaff_s2);
    if (((int)uVar4 < in_stack_00000214) && ((in_stack_00000210 & 1) == 0)) {
      do {
        *(char *)(unaff_s3 + unaff_s2) = (char)unaff_s4;
        in_stack_00000214 = in_stack_00000214 + -1;
        unaff_s2 = unaff_s2 + 1;
      } while ((int)uVar4 < in_stack_00000214);
      puVar3 = (uchar *)(unaff_s3 + unaff_s2);
    }
    memmove(puVar3,(uchar *)piVar5,uVar4);
    unaff_s2 = unaff_s2 + uVar4;
    for (; (int)uVar4 < in_stack_00000214; uVar4 = uVar4 + 1) {
      *(char *)(unaff_s3 + unaff_s2) = (char)unaff_s4;
      unaff_s2 = unaff_s2 + 1;
    }
    param_2 = (int)*(char *)(iVar7 + 1);
    if (param_2 == 0) {
SPRINTF_OBJ_84C:
      *(undefined *)(unaff_s3 + unaff_s2) = 0;
      return unaff_s2;
    }
    if (param_2 != 0x25) {
SPRINTF_OBJ_794:
      *(char *)(unaff_s3 + unaff_s2) = (char)param_2;
      iVar7 = SPRINTF_OBJ_82C();
      return iVar7;
    }
    param_1 = 0x23;
    in_stack_00000210 = DAT_800bcaf4;
    iVar7 = iVar7 + 1;
    while( true ) {
      while( true ) {
        while( true ) {
          while( true ) {
            while( true ) {
              in_stack_0000024c = iVar7 + 1;
              param_2 = (int)*(char *)(iVar7 + 1);
              if (param_2 != unaff_s5) break;
              in_stack_00000210 = in_stack_00000210 | 1;
              iVar7 = in_stack_0000024c;
            }
            if (param_2 != unaff_s6) break;
            in_stack_00000210 = in_stack_00000210 | 2;
            iVar7 = in_stack_0000024c;
          }
          if (param_2 != unaff_s4) break;
          in_stack_00000210 = (uint)CONCAT11(*(char *)(iVar7 + 1),(char)in_stack_00000210);
          iVar7 = in_stack_0000024c;
        }
        if (param_2 != 0x23) break;
        in_stack_00000210 = in_stack_00000210 | 4;
        iVar7 = in_stack_0000024c;
      }
      if (param_2 != 0x30) break;
      in_stack_00000210 = in_stack_00000210 | 8;
      iVar7 = in_stack_0000024c;
    }
    in_stack_00000214 = DAT_800bcaf8;
    if (param_2 == 0x2a) {
      iVar7 = SPRINTF_OBJ_1BC(*in_stack_00000220,(int)*(char *)(iVar7 + 2));
      return iVar7;
    }
    while (in_v0 = 0x2e, in_stack_00000218 = DAT_800bcafc, param_2 - 0x30U < 10) {
      in_stack_00000214 = in_stack_00000214 * 10 + -0x30 + param_2;
      param_2 = (int)*(char *)(in_stack_0000024c + 1);
      in_stack_0000024c = in_stack_0000024c + 1;
    }
  } while( true );
}



/* 800aeb50 */
/* existing catalogue symbol. switch dispatch / loop / invokes SPRINTF_OBJ_1BC, SPRINTF_OBJ_258, SPRINTF_OBJ_29C, SPRINTF_OBJ_2E4, SPRINTF_OBJ_390, SPRINTF_OBJ_5A4, SPRINTF_OBJ_7A0, SPRINTF_OBJ_82C, memchr, memmove */


int SPRINTF_OBJ_258(int param_1,int param_2)

{
  void *pvVar1;
  int iVar2;
  int *piVar3;
  uchar *puVar4;
  uint uVar5;
  int *piVar6;
  int unaff_s2;
  int unaff_s3;
  int unaff_s4;
  int unaff_s5;
  int unaff_s6;
  byte bVar7;
  uint in_stack_00000210;
  int in_stack_00000214;
  int in_stack_00000218;
  int **in_stack_00000220;
  int iVar8;
  int in_stack_0000024c;
  
  do {
    iVar2 = param_1;
    if (-1 < in_stack_00000218) {
      in_stack_00000210 = in_stack_00000210 | 0x10;
    }
    do {
      piVar6 = (int *)&stack0x00000210;
      if ((in_stack_00000210 & 1) != 0) {
        in_stack_00000210 = in_stack_00000210 & 0xfffffff7;
      }
      switch(param_2) {
      case 0x4c:
        iVar2 = SPRINTF_OBJ_29C(iVar2,(int)*(char *)(in_stack_0000024c + 1));
        return iVar2;
      default:
        if (param_2 != 0x25) goto SPRINTF_OBJ_84C;
        goto SPRINTF_OBJ_794;
      case 99:
        iVar2 = SPRINTF_OBJ_7A0();
        return iVar2;
      case 100:
      case 0x69:
        piVar3 = *in_stack_00000220;
        if ((in_stack_00000210 >> 5 & 1) != 0) {
          piVar3 = (int *)(int)(short)piVar3;
        }
        if ((int)piVar3 < 0) {
          iVar2 = SPRINTF_OBJ_390(-(int)piVar3);
          return iVar2;
        }
        if ((in_stack_00000210 >> 1 & 1) != 0) {
          iVar2 = SPRINTF_OBJ_390();
          return iVar2;
        }
        goto code_r0x800aec88;
      case 0x68:
        iVar2 = SPRINTF_OBJ_2E4();
        return iVar2;
      case 0x6c:
        iVar2 = SPRINTF_OBJ_2E4();
        return iVar2;
      case 0x6e:
        if ((in_stack_00000210 >> 5 & 1) != 0) {
          *(short *)*in_stack_00000220 = (short)unaff_s2;
          iVar2 = SPRINTF_OBJ_82C();
          return iVar2;
        }
        **in_stack_00000220 = unaff_s2;
        iVar2 = SPRINTF_OBJ_82C();
        return iVar2;
      case 0x6f:
        piVar3 = *in_stack_00000220;
        in_stack_00000220 = in_stack_00000220 + 1;
        if ((in_stack_00000210 >> 5 & 1) != 0) {
          piVar3 = (int *)((uint)piVar3 & 0xffff);
        }
        if ((in_stack_00000210 >> 4 & 1) == 0) {
          if ((in_stack_00000210 >> 3 & 1) != 0) {
            in_stack_00000218 = in_stack_00000214;
          }
          if (in_stack_00000218 < 1) {
            in_stack_00000218 = 1;
          }
        }
        uVar5 = 0;
        for (; piVar3 != (int *)0x0; piVar3 = (int *)((uint)piVar3 >> 3)) {
          piVar6 = (int *)((int)piVar6 + -1);
          *(byte *)piVar6 = ((byte)piVar3 & 7) + 0x30;
          uVar5 = uVar5 + 1;
        }
        if ((((in_stack_00000210 >> 2 & 1) != 0) && (uVar5 != 0)) && (*(byte *)piVar6 != 0x30)) {
          piVar6 = (int *)((int)piVar6 + -1);
          *(byte *)piVar6 = 0x30;
          uVar5 = uVar5 + 1;
        }
        if ((int)uVar5 < in_stack_00000218) {
          do {
            piVar6 = (int *)((int)piVar6 + -1);
            *(byte *)piVar6 = 0x30;
            uVar5 = uVar5 + 1;
          } while ((int)uVar5 < in_stack_00000218);
          iVar2 = SPRINTF_OBJ_7A0();
          return iVar2;
        }
        break;
      case 0x70:
      case 0x58:
        iVar2 = SPRINTF_OBJ_5A4();
        return iVar2;
      case 0x73:
        piVar6 = *in_stack_00000220;
        in_stack_00000220 = in_stack_00000220 + 1;
        if ((in_stack_00000210 >> 2 & 1) == 0) {
          if ((in_stack_00000210 >> 4 & 1) == 0) {
            resident_entry_800adef8(piVar6);
            iVar2 = SPRINTF_OBJ_7A0();
            return iVar2;
          }
          pvVar1 = memchr((uchar *)piVar6,'\0',in_stack_00000218);
          uVar5 = (int)pvVar1 - (int)piVar6;
          if (pvVar1 == (void *)0x0) {
            iVar2 = SPRINTF_OBJ_7A0();
            return iVar2;
          }
        }
        else {
          uVar5 = (uint)*(byte *)piVar6;
          piVar6 = (int *)((int)piVar6 + 1);
          if (((in_stack_00000210 >> 4 & 1) != 0) && (in_stack_00000218 < (int)uVar5)) {
            iVar2 = SPRINTF_OBJ_7A0();
            return iVar2;
          }
        }
        break;
      case 0x75:
        piVar3 = *in_stack_00000220;
        if ((in_stack_00000210 >> 5 & 1) != 0) {
          piVar3 = (int *)((uint)piVar3 & 0xffff);
        }
        in_stack_00000210 = in_stack_00000210 & 0xff;
code_r0x800aec88:
        in_stack_00000220 = in_stack_00000220 + 1;
        bVar7 = (byte)(in_stack_00000210 >> 8);
        if ((in_stack_00000210 >> 4 & 1) == 0) {
          if (((in_stack_00000210 >> 3 & 1) != 0) &&
             (in_stack_00000218 = in_stack_00000214, bVar7 != 0)) {
            in_stack_00000218 = in_stack_00000214 + -1;
          }
          if (in_stack_00000218 < 1) {
            in_stack_00000218 = 1;
          }
        }
        uVar5 = 0;
        while (piVar3 != (int *)0x0) {
          piVar6 = (int *)((int)piVar6 + -1);
          uVar5 = uVar5 + 1;
          *(byte *)piVar6 = (char)piVar3 + (char)(int *)((uint)piVar3 / 10) * -10 + 0x30;
          piVar3 = (int *)((uint)piVar3 / 10);
        }
        for (; (int)uVar5 < in_stack_00000218; uVar5 = uVar5 + 1) {
          piVar6 = (int *)((int)piVar6 + -1);
          *(byte *)piVar6 = 0x30;
        }
        if (bVar7 != 0) {
          *(byte *)((int)piVar6 + -1) = bVar7;
          iVar2 = SPRINTF_OBJ_7A0();
          return iVar2;
        }
        break;
      case 0x78:
        piVar3 = *in_stack_00000220;
        in_stack_00000220 = in_stack_00000220 + 1;
        if ((in_stack_00000210 >> 5 & 1) != 0) {
          piVar3 = (int *)((uint)piVar3 & 0xffff);
        }
        if ((in_stack_00000210 >> 4 & 1) == 0) {
          if (((in_stack_00000210 >> 3 & 1) != 0) &&
             (in_stack_00000218 = in_stack_00000214, (in_stack_00000210 >> 2 & 1) != 0)) {
            in_stack_00000218 = in_stack_00000214 + -2;
          }
          if (in_stack_00000218 < 1) {
            in_stack_00000218 = 1;
          }
        }
        uVar5 = 0;
        for (; piVar3 != (int *)0x0; piVar3 = (int *)((uint)piVar3 >> 4)) {
          piVar6 = (int *)((int)piVar6 + -1);
          uVar5 = uVar5 + 1;
          *(char *)piVar6 = s_0123456789abcdef_80025648[(uint)piVar3 & 0xf];
        }
        for (; (int)uVar5 < in_stack_00000218; uVar5 = uVar5 + 1) {
          piVar6 = (int *)((int)piVar6 + -1);
          *(byte *)piVar6 = 0x30;
        }
        if ((in_stack_00000210 >> 2 & 1) != 0) {
          *(byte *)((int)piVar6 + -1) = (byte)param_2;
          *(byte *)((int)piVar6 + -2) = 0x30;
          iVar2 = SPRINTF_OBJ_7A0();
          return iVar2;
        }
      }
      puVar4 = (uchar *)(unaff_s3 + unaff_s2);
      if (((int)uVar5 < in_stack_00000214) && ((in_stack_00000210 & 1) == 0)) {
        do {
          *(char *)(unaff_s3 + unaff_s2) = (char)unaff_s4;
          in_stack_00000214 = in_stack_00000214 + -1;
          unaff_s2 = unaff_s2 + 1;
        } while ((int)uVar5 < in_stack_00000214);
        puVar4 = (uchar *)(unaff_s3 + unaff_s2);
      }
      memmove(puVar4,(uchar *)piVar6,uVar5);
      unaff_s2 = unaff_s2 + uVar5;
      for (; (int)uVar5 < in_stack_00000214; uVar5 = uVar5 + 1) {
        *(char *)(unaff_s3 + unaff_s2) = (char)unaff_s4;
        unaff_s2 = unaff_s2 + 1;
      }
      param_2 = (int)*(char *)(in_stack_0000024c + 1);
      if (param_2 == 0) {
SPRINTF_OBJ_84C:
        *(undefined *)(unaff_s3 + unaff_s2) = 0;
        return unaff_s2;
      }
      if (param_2 != 0x25) {
SPRINTF_OBJ_794:
        *(char *)(unaff_s3 + unaff_s2) = (char)param_2;
        iVar2 = SPRINTF_OBJ_82C();
        return iVar2;
      }
      iVar2 = 0x23;
      in_stack_00000210 = DAT_800bcaf4;
      iVar8 = in_stack_0000024c + 1;
      while( true ) {
        while( true ) {
          while( true ) {
            while( true ) {
              while( true ) {
                param_1 = iVar8 + 1;
                param_2 = (int)*(char *)(iVar8 + 1);
                if (param_2 != unaff_s5) break;
                in_stack_00000210 = in_stack_00000210 | 1;
                iVar8 = param_1;
              }
              if (param_2 != unaff_s6) break;
              in_stack_00000210 = in_stack_00000210 | 2;
              iVar8 = param_1;
            }
            if (param_2 != unaff_s4) break;
            in_stack_00000210 = (uint)CONCAT11(*(char *)(iVar8 + 1),(char)in_stack_00000210);
            iVar8 = param_1;
          }
          if (param_2 != 0x23) break;
          in_stack_00000210 = in_stack_00000210 | 4;
          iVar8 = param_1;
        }
        if (param_2 != 0x30) break;
        in_stack_00000210 = in_stack_00000210 | 8;
        iVar8 = param_1;
      }
      in_stack_00000214 = DAT_800bcaf8;
      if (param_2 == 0x2a) {
        iVar2 = SPRINTF_OBJ_1BC(*in_stack_00000220,(int)*(char *)(iVar8 + 2));
        return iVar2;
      }
      while (param_2 - 0x30U < 10) {
        in_stack_00000214 = in_stack_00000214 * 10 + -0x30 + param_2;
        param_2 = (int)*(char *)(param_1 + 1);
        param_1 = param_1 + 1;
      }
      in_stack_00000218 = DAT_800bcafc;
      in_stack_0000024c = param_1;
    } while (param_2 != 0x2e);
    param_2 = (int)*(char *)(param_1 + 1);
    iVar2 = param_1;
    if (param_2 == 0x2a) {
      iVar2 = SPRINTF_OBJ_258(param_1,(int)*(char *)(param_1 + 2));
      return iVar2;
    }
    while (in_stack_0000024c = iVar2 + 1, param_2 - 0x30U < 10) {
      in_stack_00000218 = in_stack_00000218 * 10 + -0x30 + param_2;
      param_2 = (int)*(char *)(iVar2 + 2);
      iVar2 = in_stack_0000024c;
    }
  } while( true );
}



/* 800aeb94 */
/* existing catalogue symbol. switch dispatch / loop / invokes SPRINTF_OBJ_1BC, SPRINTF_OBJ_258, SPRINTF_OBJ_29C, SPRINTF_OBJ_2E4, SPRINTF_OBJ_390, SPRINTF_OBJ_5A4, SPRINTF_OBJ_7A0, SPRINTF_OBJ_82C, memchr, memmove */


int SPRINTF_OBJ_29C(int param_1,int param_2)

{
  int iVar1;
  void *pvVar2;
  int iVar3;
  int in_v1;
  int *piVar4;
  uchar *puVar5;
  uint uVar6;
  int *unaff_s1;
  int unaff_s2;
  int unaff_s3;
  int unaff_s4;
  int unaff_s5;
  int unaff_s6;
  byte bVar7;
  uint in_stack_00000210;
  int in_stack_00000214;
  int in_stack_00000218;
  int **in_stack_00000220;
  int in_stack_0000024c;
  
  do {
    switch(in_v1) {
    case 0:
      iVar3 = SPRINTF_OBJ_29C(param_1,(int)*(char *)(in_stack_0000024c + 1));
      return iVar3;
    default:
      if (param_2 == 0x25) goto SPRINTF_OBJ_794;
      goto SPRINTF_OBJ_84C;
    case 0x17:
      *(byte *)((int)unaff_s1 + -1) = *(byte *)in_stack_00000220;
      iVar3 = SPRINTF_OBJ_7A0();
      return iVar3;
    case 0x18:
    case 0x1d:
      piVar4 = *in_stack_00000220;
      if ((in_stack_00000210 >> 5 & 1) != 0) {
        piVar4 = (int *)(int)(short)piVar4;
      }
      if ((int)piVar4 < 0) {
        iVar3 = SPRINTF_OBJ_390(-(int)piVar4);
        return iVar3;
      }
      if ((in_stack_00000210 >> 1 & 1) != 0) {
        iVar3 = SPRINTF_OBJ_390();
        return iVar3;
      }
      goto code_r0x800aec88;
    case 0x1c:
      iVar3 = SPRINTF_OBJ_2E4();
      return iVar3;
    case 0x20:
      iVar3 = SPRINTF_OBJ_2E4();
      return iVar3;
    case 0x22:
      if ((in_stack_00000210 >> 5 & 1) == 0) {
        **in_stack_00000220 = unaff_s2;
        iVar3 = SPRINTF_OBJ_82C();
        return iVar3;
      }
      *(short *)*in_stack_00000220 = (short)unaff_s2;
      iVar3 = SPRINTF_OBJ_82C();
      return iVar3;
    case 0x23:
      piVar4 = *in_stack_00000220;
      in_stack_00000220 = in_stack_00000220 + 1;
      if ((in_stack_00000210 >> 5 & 1) != 0) {
        piVar4 = (int *)((uint)piVar4 & 0xffff);
      }
      if ((in_stack_00000210 >> 4 & 1) == 0) {
        if ((in_stack_00000210 >> 3 & 1) != 0) {
          in_stack_00000218 = in_stack_00000214;
        }
        if (in_stack_00000218 < 1) {
          in_stack_00000218 = 1;
        }
      }
      uVar6 = 0;
      for (; piVar4 != (int *)0x0; piVar4 = (int *)((uint)piVar4 >> 3)) {
        unaff_s1 = (int *)((int)unaff_s1 + -1);
        *(byte *)unaff_s1 = ((byte)piVar4 & 7) + 0x30;
        uVar6 = uVar6 + 1;
      }
      if ((((in_stack_00000210 >> 2 & 1) != 0) && (uVar6 != 0)) && (*(byte *)unaff_s1 != 0x30)) {
        unaff_s1 = (int *)((int)unaff_s1 + -1);
        *(byte *)unaff_s1 = 0x30;
        uVar6 = uVar6 + 1;
      }
      if ((int)uVar6 < in_stack_00000218) {
        do {
          unaff_s1 = (int *)((int)unaff_s1 + -1);
          *(byte *)unaff_s1 = 0x30;
          uVar6 = uVar6 + 1;
        } while ((int)uVar6 < in_stack_00000218);
        iVar3 = SPRINTF_OBJ_7A0();
        return iVar3;
      }
      break;
    case 0x24:
    case 0xc:
      iVar3 = SPRINTF_OBJ_5A4();
      return iVar3;
    case 0x27:
      unaff_s1 = *in_stack_00000220;
      in_stack_00000220 = in_stack_00000220 + 1;
      if ((in_stack_00000210 >> 2 & 1) == 0) {
        if ((in_stack_00000210 >> 4 & 1) == 0) {
          resident_entry_800adef8(unaff_s1);
          iVar3 = SPRINTF_OBJ_7A0();
          return iVar3;
        }
        pvVar2 = memchr((uchar *)unaff_s1,'\0',in_stack_00000218);
        uVar6 = (int)pvVar2 - (int)unaff_s1;
        if (pvVar2 == (void *)0x0) {
          iVar3 = SPRINTF_OBJ_7A0();
          return iVar3;
        }
      }
      else {
        uVar6 = (uint)*(byte *)unaff_s1;
        unaff_s1 = (int *)((int)unaff_s1 + 1);
        if (((in_stack_00000210 >> 4 & 1) != 0) && (in_stack_00000218 < (int)uVar6)) {
          iVar3 = SPRINTF_OBJ_7A0();
          return iVar3;
        }
      }
      break;
    case 0x29:
      piVar4 = *in_stack_00000220;
      if ((in_stack_00000210 >> 5 & 1) != 0) {
        piVar4 = (int *)((uint)piVar4 & 0xffff);
      }
      in_stack_00000210 = in_stack_00000210 & 0xff;
code_r0x800aec88:
      in_stack_00000220 = in_stack_00000220 + 1;
      if ((in_stack_00000210 >> 4 & 1) == 0) {
        if (((in_stack_00000210 >> 3 & 1) != 0) &&
           (in_stack_00000218 = in_stack_00000214, (char)(in_stack_00000210 >> 8) != '\0')) {
          in_stack_00000218 = in_stack_00000214 + -1;
        }
        if (in_stack_00000218 < 1) {
          in_stack_00000218 = 1;
        }
      }
      uVar6 = 0;
      while (piVar4 != (int *)0x0) {
        unaff_s1 = (int *)((int)unaff_s1 + -1);
        uVar6 = uVar6 + 1;
        *(byte *)unaff_s1 = (char)piVar4 + (char)(int *)((uint)piVar4 / 10) * -10 + 0x30;
        piVar4 = (int *)((uint)piVar4 / 10);
      }
      if ((int)uVar6 < in_stack_00000218) {
        do {
          unaff_s1 = (int *)((int)unaff_s1 + -1);
          *(byte *)unaff_s1 = 0x30;
          uVar6 = uVar6 + 1;
        } while ((int)uVar6 < in_stack_00000218);
      }
      bVar7 = (byte)(in_stack_00000210 >> 8);
      if (bVar7 != 0) {
        *(byte *)((int)unaff_s1 + -1) = bVar7;
        iVar3 = SPRINTF_OBJ_7A0();
        return iVar3;
      }
      break;
    case 0x2c:
      piVar4 = *in_stack_00000220;
      in_stack_00000220 = in_stack_00000220 + 1;
      if ((in_stack_00000210 >> 5 & 1) != 0) {
        piVar4 = (int *)((uint)piVar4 & 0xffff);
      }
      if ((in_stack_00000210 >> 4 & 1) == 0) {
        if (((in_stack_00000210 >> 3 & 1) != 0) &&
           (in_stack_00000218 = in_stack_00000214, (in_stack_00000210 >> 2 & 1) != 0)) {
          in_stack_00000218 = in_stack_00000214 + -2;
        }
        if (in_stack_00000218 < 1) {
          in_stack_00000218 = 1;
        }
      }
      uVar6 = 0;
      for (; piVar4 != (int *)0x0; piVar4 = (int *)((uint)piVar4 >> 4)) {
        unaff_s1 = (int *)((int)unaff_s1 + -1);
        uVar6 = uVar6 + 1;
        *(char *)unaff_s1 = s_0123456789abcdef_80025648[(uint)piVar4 & 0xf];
      }
      if ((int)uVar6 < in_stack_00000218) {
        do {
          unaff_s1 = (int *)((int)unaff_s1 + -1);
          *(byte *)unaff_s1 = 0x30;
          uVar6 = uVar6 + 1;
        } while ((int)uVar6 < in_stack_00000218);
      }
      if ((in_stack_00000210 >> 2 & 1) != 0) {
        *(byte *)((int)unaff_s1 + -1) = (byte)param_2;
        *(byte *)((int)unaff_s1 + -2) = 0x30;
        iVar3 = SPRINTF_OBJ_7A0();
        return iVar3;
      }
    }
    puVar5 = (uchar *)(unaff_s3 + unaff_s2);
    if (((int)uVar6 < in_stack_00000214) && ((in_stack_00000210 & 1) == 0)) {
      do {
        *(char *)(unaff_s3 + unaff_s2) = (char)unaff_s4;
        in_stack_00000214 = in_stack_00000214 + -1;
        unaff_s2 = unaff_s2 + 1;
      } while ((int)uVar6 < in_stack_00000214);
      puVar5 = (uchar *)(unaff_s3 + unaff_s2);
    }
    memmove(puVar5,(uchar *)unaff_s1,uVar6);
    unaff_s2 = unaff_s2 + uVar6;
    for (; (int)uVar6 < in_stack_00000214; uVar6 = uVar6 + 1) {
      *(char *)(unaff_s3 + unaff_s2) = (char)unaff_s4;
      unaff_s2 = unaff_s2 + 1;
    }
    param_2 = (int)*(char *)(in_stack_0000024c + 1);
    if (param_2 == 0) {
SPRINTF_OBJ_84C:
      *(undefined *)(unaff_s3 + unaff_s2) = 0;
      return unaff_s2;
    }
    if (param_2 != 0x25) {
SPRINTF_OBJ_794:
      *(char *)(unaff_s3 + unaff_s2) = (char)param_2;
      iVar3 = SPRINTF_OBJ_82C();
      return iVar3;
    }
    in_stack_00000210 = DAT_800bcaf4;
    iVar3 = in_stack_0000024c + 1;
    while( true ) {
      while( true ) {
        while( true ) {
          while( true ) {
            while( true ) {
              iVar1 = iVar3 + 1;
              param_2 = (int)*(char *)(iVar3 + 1);
              if (param_2 != unaff_s5) break;
              in_stack_00000210 = in_stack_00000210 | 1;
              iVar3 = iVar1;
            }
            if (param_2 != unaff_s6) break;
            in_stack_00000210 = in_stack_00000210 | 2;
            iVar3 = iVar1;
          }
          if (param_2 != unaff_s4) break;
          in_stack_00000210 = (uint)CONCAT11(*(char *)(iVar3 + 1),(char)in_stack_00000210);
          iVar3 = iVar1;
        }
        if (param_2 != 0x23) break;
        in_stack_00000210 = in_stack_00000210 | 4;
        iVar3 = iVar1;
      }
      if (param_2 != 0x30) break;
      in_stack_00000210 = in_stack_00000210 | 8;
      iVar3 = iVar1;
    }
    in_stack_00000214 = DAT_800bcaf8;
    if (param_2 == 0x2a) {
      iVar3 = SPRINTF_OBJ_1BC(*in_stack_00000220,(int)*(char *)(iVar3 + 2));
      return iVar3;
    }
    while (param_2 - 0x30U < 10) {
      in_stack_00000214 = in_stack_00000214 * 10 + -0x30 + param_2;
      param_2 = (int)*(char *)(iVar1 + 1);
      iVar1 = iVar1 + 1;
    }
    param_1 = 0x23;
    in_stack_00000218 = DAT_800bcafc;
    in_stack_0000024c = iVar1;
    if (param_2 == 0x2e) {
      param_2 = (int)*(char *)(iVar1 + 1);
      iVar3 = iVar1;
      if (param_2 == 0x2a) {
        iVar3 = SPRINTF_OBJ_258(iVar1,(int)*(char *)(iVar1 + 2));
        return iVar3;
      }
      while (in_stack_0000024c = iVar3 + 1, param_2 - 0x30U < 10) {
        in_stack_00000218 = in_stack_00000218 * 10 + -0x30 + param_2;
        param_2 = (int)*(char *)(iVar3 + 2);
        iVar3 = in_stack_0000024c;
      }
      param_1 = iVar1;
      if (-1 < in_stack_00000218) {
        in_stack_00000210 = in_stack_00000210 | 0x10;
      }
    }
    unaff_s1 = (int *)&stack0x00000210;
    if ((in_stack_00000210 & 1) != 0) {
      in_stack_00000210 = in_stack_00000210 & 0xfffffff7;
    }
    in_v1 = param_2 + -0x4c;
  } while( true );
}



/* 800aebb8 */
/* existing catalogue symbol. invokes SPRINTF_OBJ_2E4 / body: SPRINTF_OBJ_2E4(); return; */


void SPRINTF_OBJ_2C0(void)

{
  SPRINTF_OBJ_2E4();
  return;
}



/* 800aebc4 */
/* existing catalogue symbol. invokes SPRINTF_OBJ_2E4 / body: SPRINTF_OBJ_2E4(); return; */


void SPRINTF_OBJ_2CC(void)

{
  SPRINTF_OBJ_2E4();
  return;
}



/* 800aebd0 */
/* existing catalogue symbol. invokes SPRINTF_OBJ_29C / body: int in_stack_0000024c; SPRINTF_OBJ_29C(param_1,(int)*(char *)(in_stack_0000024c + 1)); return; */


void SPRINTF_OBJ_2D8(undefined4 param_1)

{
  int in_stack_0000024c;
  
  SPRINTF_OBJ_29C(param_1,(int)*(char *)(in_stack_0000024c + 1));
  return;
}



/* 800aebdc */
/* existing catalogue symbol. invokes SPRINTF_OBJ_29C / body: int in_stack_0000024c; SPRINTF_OBJ_29C(param_1,(int)*(char *)(in_stack_0000024c + 1)); return; */


void SPRINTF_OBJ_2E4(undefined4 param_1)

{
  int in_stack_0000024c;
  
  SPRINTF_OBJ_29C(param_1,(int)*(char *)(in_stack_0000024c + 1));
  return;
}



/* 800aebfc */
/* existing catalogue symbol. switch dispatch / loop / invokes SPRINTF_OBJ_1BC, SPRINTF_OBJ_258, SPRINTF_OBJ_29C, SPRINTF_OBJ_2E4, SPRINTF_OBJ_390, SPRINTF_OBJ_5A4, SPRINTF_OBJ_7A0, SPRINTF_OBJ_82C, memchr, memmove */


int SPRINTF_OBJ_304(void)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  int iVar4;
  int *piVar5;
  uchar *puVar6;
  uint uVar7;
  int *unaff_s1;
  int unaff_s2;
  int unaff_s3;
  int unaff_s4;
  int unaff_s5;
  int unaff_s6;
  byte bVar8;
  uint in_stack_00000210;
  int in_stack_00000214;
  int in_stack_00000218;
  int **in_stack_00000220;
  int in_stack_0000024c;
  
code_r0x800aebfc:
  piVar5 = *in_stack_00000220;
  if ((in_stack_00000210 >> 5 & 1) != 0) {
    piVar5 = (int *)(int)(short)piVar5;
  }
  if ((int)piVar5 < 0) {
    iVar2 = SPRINTF_OBJ_390(-(int)piVar5);
    return iVar2;
  }
  if ((in_stack_00000210 >> 1 & 1) != 0) {
    iVar2 = SPRINTF_OBJ_390();
    return iVar2;
  }
code_r0x800aec88:
  in_stack_00000220 = in_stack_00000220 + 1;
  if ((in_stack_00000210 >> 4 & 1) == 0) {
    if (((in_stack_00000210 >> 3 & 1) != 0) &&
       (in_stack_00000218 = in_stack_00000214, (char)(in_stack_00000210 >> 8) != '\0')) {
      in_stack_00000218 = in_stack_00000214 + -1;
    }
    if (in_stack_00000218 < 1) {
      in_stack_00000218 = 1;
    }
  }
  uVar7 = 0;
  while (piVar5 != (int *)0x0) {
    unaff_s1 = (int *)((int)unaff_s1 + -1);
    uVar7 = uVar7 + 1;
    *(byte *)unaff_s1 = (char)piVar5 + (char)(int *)((uint)piVar5 / 10) * -10 + 0x30;
    piVar5 = (int *)((uint)piVar5 / 10);
  }
  if ((int)uVar7 < in_stack_00000218) {
    do {
      unaff_s1 = (int *)((int)unaff_s1 + -1);
      *(byte *)unaff_s1 = 0x30;
      uVar7 = uVar7 + 1;
    } while ((int)uVar7 < in_stack_00000218);
  }
  bVar8 = (byte)(in_stack_00000210 >> 8);
  if (bVar8 != 0) {
    *(byte *)((int)unaff_s1 + -1) = bVar8;
    iVar2 = SPRINTF_OBJ_7A0();
    return iVar2;
  }
  do {
    puVar6 = (uchar *)(unaff_s3 + unaff_s2);
    if (((int)uVar7 < in_stack_00000214) && ((in_stack_00000210 & 1) == 0)) {
      do {
        *(char *)(unaff_s3 + unaff_s2) = (char)unaff_s4;
        in_stack_00000214 = in_stack_00000214 + -1;
        unaff_s2 = unaff_s2 + 1;
      } while ((int)uVar7 < in_stack_00000214);
      puVar6 = (uchar *)(unaff_s3 + unaff_s2);
    }
    memmove(puVar6,(uchar *)unaff_s1,uVar7);
    unaff_s2 = unaff_s2 + uVar7;
    for (; (int)uVar7 < in_stack_00000214; uVar7 = uVar7 + 1) {
      *(char *)(unaff_s3 + unaff_s2) = (char)unaff_s4;
      unaff_s2 = unaff_s2 + 1;
    }
    iVar2 = (int)*(char *)(in_stack_0000024c + 1);
    if (iVar2 == 0) {
SPRINTF_OBJ_84C:
      *(undefined *)(unaff_s3 + unaff_s2) = 0;
      return unaff_s2;
    }
    if (iVar2 != 0x25) {
SPRINTF_OBJ_794:
      *(char *)(unaff_s3 + unaff_s2) = (char)iVar2;
      iVar2 = SPRINTF_OBJ_82C();
      return iVar2;
    }
    in_stack_00000210 = DAT_800bcaf4;
    iVar4 = in_stack_0000024c + 1;
    while( true ) {
      while( true ) {
        while( true ) {
          while( true ) {
            while( true ) {
              iVar1 = iVar4 + 1;
              iVar2 = (int)*(char *)(iVar4 + 1);
              if (iVar2 != unaff_s5) break;
              in_stack_00000210 = in_stack_00000210 | 1;
              iVar4 = iVar1;
            }
            if (iVar2 != unaff_s6) break;
            in_stack_00000210 = in_stack_00000210 | 2;
            iVar4 = iVar1;
          }
          if (iVar2 != unaff_s4) break;
          in_stack_00000210 = (uint)CONCAT11(*(char *)(iVar4 + 1),(char)in_stack_00000210);
          iVar4 = iVar1;
        }
        if (iVar2 != 0x23) break;
        in_stack_00000210 = in_stack_00000210 | 4;
        iVar4 = iVar1;
      }
      if (iVar2 != 0x30) break;
      in_stack_00000210 = in_stack_00000210 | 8;
      iVar4 = iVar1;
    }
    in_stack_00000214 = DAT_800bcaf8;
    if (iVar2 == 0x2a) {
      iVar2 = SPRINTF_OBJ_1BC(*in_stack_00000220,(int)*(char *)(iVar4 + 2));
      return iVar2;
    }
    while (iVar2 - 0x30U < 10) {
      in_stack_00000214 = in_stack_00000214 * 10 + -0x30 + iVar2;
      iVar2 = (int)*(char *)(iVar1 + 1);
      iVar1 = iVar1 + 1;
    }
    iVar4 = 0x23;
    in_stack_00000218 = DAT_800bcafc;
    in_stack_0000024c = iVar1;
    if (iVar2 == 0x2e) {
      iVar2 = (int)*(char *)(iVar1 + 1);
      iVar4 = iVar1;
      if (iVar2 == 0x2a) {
        iVar2 = SPRINTF_OBJ_258(iVar1,(int)*(char *)(iVar1 + 2));
        return iVar2;
      }
      while (in_stack_0000024c = iVar4 + 1, iVar2 - 0x30U < 10) {
        in_stack_00000218 = in_stack_00000218 * 10 + -0x30 + iVar2;
        iVar2 = (int)*(char *)(iVar4 + 2);
        iVar4 = in_stack_0000024c;
      }
      iVar4 = iVar1;
      if (-1 < in_stack_00000218) {
        in_stack_00000210 = in_stack_00000210 | 0x10;
      }
    }
    unaff_s1 = (int *)&stack0x00000210;
    if ((in_stack_00000210 & 1) != 0) {
      in_stack_00000210 = in_stack_00000210 & 0xfffffff7;
    }
    switch(iVar2) {
    case 0x4c:
      iVar2 = SPRINTF_OBJ_29C(iVar4,(int)*(char *)(in_stack_0000024c + 1));
      return iVar2;
    default:
      if (iVar2 != 0x25) goto SPRINTF_OBJ_84C;
      goto SPRINTF_OBJ_794;
    case 99:
      iVar2 = SPRINTF_OBJ_7A0();
      return iVar2;
    case 100:
    case 0x69:
      goto code_r0x800aebfc;
    case 0x68:
      iVar2 = SPRINTF_OBJ_2E4();
      return iVar2;
    case 0x6c:
      iVar2 = SPRINTF_OBJ_2E4();
      return iVar2;
    case 0x6e:
      if ((in_stack_00000210 >> 5 & 1) != 0) {
        *(short *)*in_stack_00000220 = (short)unaff_s2;
        iVar2 = SPRINTF_OBJ_82C();
        return iVar2;
      }
      **in_stack_00000220 = unaff_s2;
      iVar2 = SPRINTF_OBJ_82C();
      return iVar2;
    case 0x6f:
      piVar5 = *in_stack_00000220;
      in_stack_00000220 = in_stack_00000220 + 1;
      if ((in_stack_00000210 >> 5 & 1) != 0) {
        piVar5 = (int *)((uint)piVar5 & 0xffff);
      }
      if ((in_stack_00000210 >> 4 & 1) == 0) {
        if ((in_stack_00000210 >> 3 & 1) != 0) {
          in_stack_00000218 = in_stack_00000214;
        }
        if (in_stack_00000218 < 1) {
          in_stack_00000218 = 1;
        }
      }
      uVar7 = 0;
      for (; piVar5 != (int *)0x0; piVar5 = (int *)((uint)piVar5 >> 3)) {
        unaff_s1 = (int *)((int)unaff_s1 + -1);
        *(byte *)unaff_s1 = ((byte)piVar5 & 7) + 0x30;
        uVar7 = uVar7 + 1;
      }
      if ((((in_stack_00000210 >> 2 & 1) != 0) && (uVar7 != 0)) && (*(byte *)unaff_s1 != 0x30)) {
        unaff_s1 = (int *)((int)unaff_s1 + -1);
        *(byte *)unaff_s1 = 0x30;
        uVar7 = uVar7 + 1;
      }
      if ((int)uVar7 < in_stack_00000218) {
        do {
          unaff_s1 = (int *)((int)unaff_s1 + -1);
          *(byte *)unaff_s1 = 0x30;
          uVar7 = uVar7 + 1;
        } while ((int)uVar7 < in_stack_00000218);
        iVar2 = SPRINTF_OBJ_7A0();
        return iVar2;
      }
      break;
    case 0x70:
    case 0x58:
      iVar2 = SPRINTF_OBJ_5A4();
      return iVar2;
    case 0x73:
      unaff_s1 = *in_stack_00000220;
      in_stack_00000220 = in_stack_00000220 + 1;
      if ((in_stack_00000210 >> 2 & 1) == 0) {
        if ((in_stack_00000210 >> 4 & 1) == 0) {
          resident_entry_800adef8(unaff_s1);
          iVar2 = SPRINTF_OBJ_7A0();
          return iVar2;
        }
        pvVar3 = memchr((uchar *)unaff_s1,'\0',in_stack_00000218);
        uVar7 = (int)pvVar3 - (int)unaff_s1;
        if (pvVar3 == (void *)0x0) {
          iVar2 = SPRINTF_OBJ_7A0();
          return iVar2;
        }
      }
      else {
        uVar7 = (uint)*(byte *)unaff_s1;
        unaff_s1 = (int *)((int)unaff_s1 + 1);
        if (((in_stack_00000210 >> 4 & 1) != 0) && (in_stack_00000218 < (int)uVar7)) {
          iVar2 = SPRINTF_OBJ_7A0();
          return iVar2;
        }
      }
      break;
    case 0x75:
      goto SPRINTF_OBJ_35C;
    case 0x78:
      piVar5 = *in_stack_00000220;
      in_stack_00000220 = in_stack_00000220 + 1;
      if ((in_stack_00000210 >> 5 & 1) != 0) {
        piVar5 = (int *)((uint)piVar5 & 0xffff);
      }
      if ((in_stack_00000210 >> 4 & 1) == 0) {
        if (((in_stack_00000210 >> 3 & 1) != 0) &&
           (in_stack_00000218 = in_stack_00000214, (in_stack_00000210 >> 2 & 1) != 0)) {
          in_stack_00000218 = in_stack_00000214 + -2;
        }
        if (in_stack_00000218 < 1) {
          in_stack_00000218 = 1;
        }
      }
      uVar7 = 0;
      for (; piVar5 != (int *)0x0; piVar5 = (int *)((uint)piVar5 >> 4)) {
        unaff_s1 = (int *)((int)unaff_s1 + -1);
        uVar7 = uVar7 + 1;
        *(char *)unaff_s1 = s_0123456789abcdef_80025648[(uint)piVar5 & 0xf];
      }
      for (; (int)uVar7 < in_stack_00000218; uVar7 = uVar7 + 1) {
        unaff_s1 = (int *)((int)unaff_s1 + -1);
        *(byte *)unaff_s1 = 0x30;
      }
      if ((in_stack_00000210 >> 2 & 1) != 0) {
        *(byte *)((int)unaff_s1 + -1) = (byte)iVar2;
        *(byte *)((int)unaff_s1 + -2) = 0x30;
        iVar2 = SPRINTF_OBJ_7A0();
        return iVar2;
      }
    }
  } while( true );
SPRINTF_OBJ_35C:
  piVar5 = *in_stack_00000220;
  if ((in_stack_00000210 >> 5 & 1) != 0) {
    piVar5 = (int *)((uint)piVar5 & 0xffff);
  }
  in_stack_00000210 = in_stack_00000210 & 0xff;
  goto code_r0x800aec88;
}



/* 800aec54 */
/* existing catalogue symbol. switch dispatch / loop / invokes SPRINTF_OBJ_1BC, SPRINTF_OBJ_258, SPRINTF_OBJ_29C, SPRINTF_OBJ_2E4, SPRINTF_OBJ_390, SPRINTF_OBJ_5A4, SPRINTF_OBJ_7A0, SPRINTF_OBJ_82C, memchr, memmove */


int SPRINTF_OBJ_35C(void)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  int iVar4;
  int *piVar5;
  uchar *puVar6;
  uint uVar7;
  int *unaff_s1;
  int unaff_s2;
  int unaff_s3;
  int unaff_s4;
  int unaff_s5;
  int unaff_s6;
  byte bVar8;
  uint in_stack_00000210;
  int in_stack_00000214;
  int in_stack_00000218;
  int **in_stack_00000220;
  int in_stack_0000024c;
  
code_r0x800aec54:
  piVar5 = *in_stack_00000220;
  if ((in_stack_00000210 >> 5 & 1) != 0) {
    piVar5 = (int *)((uint)piVar5 & 0xffff);
  }
  in_stack_00000210 = in_stack_00000210 & 0xff;
code_r0x800aec88:
  in_stack_00000220 = in_stack_00000220 + 1;
  if ((in_stack_00000210 >> 4 & 1) == 0) {
    if (((in_stack_00000210 >> 3 & 1) != 0) &&
       (in_stack_00000218 = in_stack_00000214, (char)(in_stack_00000210 >> 8) != '\0')) {
      in_stack_00000218 = in_stack_00000214 + -1;
    }
    if (in_stack_00000218 < 1) {
      in_stack_00000218 = 1;
    }
  }
  uVar7 = 0;
  while (piVar5 != (int *)0x0) {
    unaff_s1 = (int *)((int)unaff_s1 + -1);
    uVar7 = uVar7 + 1;
    *(byte *)unaff_s1 = (char)piVar5 + (char)(int *)((uint)piVar5 / 10) * -10 + 0x30;
    piVar5 = (int *)((uint)piVar5 / 10);
  }
  if ((int)uVar7 < in_stack_00000218) {
    do {
      unaff_s1 = (int *)((int)unaff_s1 + -1);
      *(byte *)unaff_s1 = 0x30;
      uVar7 = uVar7 + 1;
    } while ((int)uVar7 < in_stack_00000218);
  }
  bVar8 = (byte)(in_stack_00000210 >> 8);
  if (bVar8 != 0) {
    *(byte *)((int)unaff_s1 + -1) = bVar8;
    iVar2 = SPRINTF_OBJ_7A0();
    return iVar2;
  }
  do {
    puVar6 = (uchar *)(unaff_s3 + unaff_s2);
    if (((int)uVar7 < in_stack_00000214) && ((in_stack_00000210 & 1) == 0)) {
      do {
        *(char *)(unaff_s3 + unaff_s2) = (char)unaff_s4;
        in_stack_00000214 = in_stack_00000214 + -1;
        unaff_s2 = unaff_s2 + 1;
      } while ((int)uVar7 < in_stack_00000214);
      puVar6 = (uchar *)(unaff_s3 + unaff_s2);
    }
    memmove(puVar6,(uchar *)unaff_s1,uVar7);
    unaff_s2 = unaff_s2 + uVar7;
    for (; (int)uVar7 < in_stack_00000214; uVar7 = uVar7 + 1) {
      *(char *)(unaff_s3 + unaff_s2) = (char)unaff_s4;
      unaff_s2 = unaff_s2 + 1;
    }
    iVar2 = (int)*(char *)(in_stack_0000024c + 1);
    if (iVar2 == 0) {
SPRINTF_OBJ_84C:
      *(undefined *)(unaff_s3 + unaff_s2) = 0;
      return unaff_s2;
    }
    if (iVar2 != 0x25) {
SPRINTF_OBJ_794:
      *(char *)(unaff_s3 + unaff_s2) = (char)iVar2;
      iVar2 = SPRINTF_OBJ_82C();
      return iVar2;
    }
    in_stack_00000210 = DAT_800bcaf4;
    iVar4 = in_stack_0000024c + 1;
    while( true ) {
      while( true ) {
        while( true ) {
          while( true ) {
            while( true ) {
              iVar1 = iVar4 + 1;
              iVar2 = (int)*(char *)(iVar4 + 1);
              if (iVar2 != unaff_s5) break;
              in_stack_00000210 = in_stack_00000210 | 1;
              iVar4 = iVar1;
            }
            if (iVar2 != unaff_s6) break;
            in_stack_00000210 = in_stack_00000210 | 2;
            iVar4 = iVar1;
          }
          if (iVar2 != unaff_s4) break;
          in_stack_00000210 = (uint)CONCAT11(*(char *)(iVar4 + 1),(char)in_stack_00000210);
          iVar4 = iVar1;
        }
        if (iVar2 != 0x23) break;
        in_stack_00000210 = in_stack_00000210 | 4;
        iVar4 = iVar1;
      }
      if (iVar2 != 0x30) break;
      in_stack_00000210 = in_stack_00000210 | 8;
      iVar4 = iVar1;
    }
    in_stack_00000214 = DAT_800bcaf8;
    if (iVar2 == 0x2a) {
      iVar2 = SPRINTF_OBJ_1BC(*in_stack_00000220,(int)*(char *)(iVar4 + 2));
      return iVar2;
    }
    while (iVar2 - 0x30U < 10) {
      in_stack_00000214 = in_stack_00000214 * 10 + -0x30 + iVar2;
      iVar2 = (int)*(char *)(iVar1 + 1);
      iVar1 = iVar1 + 1;
    }
    iVar4 = 0x23;
    in_stack_00000218 = DAT_800bcafc;
    in_stack_0000024c = iVar1;
    if (iVar2 == 0x2e) {
      iVar2 = (int)*(char *)(iVar1 + 1);
      iVar4 = iVar1;
      if (iVar2 == 0x2a) {
        iVar2 = SPRINTF_OBJ_258(iVar1,(int)*(char *)(iVar1 + 2));
        return iVar2;
      }
      while (in_stack_0000024c = iVar4 + 1, iVar2 - 0x30U < 10) {
        in_stack_00000218 = in_stack_00000218 * 10 + -0x30 + iVar2;
        iVar2 = (int)*(char *)(iVar4 + 2);
        iVar4 = in_stack_0000024c;
      }
      iVar4 = iVar1;
      if (-1 < in_stack_00000218) {
        in_stack_00000210 = in_stack_00000210 | 0x10;
      }
    }
    unaff_s1 = (int *)&stack0x00000210;
    if ((in_stack_00000210 & 1) != 0) {
      in_stack_00000210 = in_stack_00000210 & 0xfffffff7;
    }
    switch(iVar2) {
    case 0x4c:
      iVar2 = SPRINTF_OBJ_29C(iVar4,(int)*(char *)(in_stack_0000024c + 1));
      return iVar2;
    default:
      if (iVar2 != 0x25) goto SPRINTF_OBJ_84C;
      goto SPRINTF_OBJ_794;
    case 99:
      iVar2 = SPRINTF_OBJ_7A0();
      return iVar2;
    case 100:
    case 0x69:
      goto SPRINTF_OBJ_304;
    case 0x68:
      iVar2 = SPRINTF_OBJ_2E4();
      return iVar2;
    case 0x6c:
      iVar2 = SPRINTF_OBJ_2E4();
      return iVar2;
    case 0x6e:
      if ((in_stack_00000210 >> 5 & 1) != 0) {
        *(short *)*in_stack_00000220 = (short)unaff_s2;
        iVar2 = SPRINTF_OBJ_82C();
        return iVar2;
      }
      **in_stack_00000220 = unaff_s2;
      iVar2 = SPRINTF_OBJ_82C();
      return iVar2;
    case 0x6f:
      piVar5 = *in_stack_00000220;
      in_stack_00000220 = in_stack_00000220 + 1;
      if ((in_stack_00000210 >> 5 & 1) != 0) {
        piVar5 = (int *)((uint)piVar5 & 0xffff);
      }
      if ((in_stack_00000210 >> 4 & 1) == 0) {
        if ((in_stack_00000210 >> 3 & 1) != 0) {
          in_stack_00000218 = in_stack_00000214;
        }
        if (in_stack_00000218 < 1) {
          in_stack_00000218 = 1;
        }
      }
      uVar7 = 0;
      for (; piVar5 != (int *)0x0; piVar5 = (int *)((uint)piVar5 >> 3)) {
        unaff_s1 = (int *)((int)unaff_s1 + -1);
        *(byte *)unaff_s1 = ((byte)piVar5 & 7) + 0x30;
        uVar7 = uVar7 + 1;
      }
      if ((((in_stack_00000210 >> 2 & 1) != 0) && (uVar7 != 0)) && (*(byte *)unaff_s1 != 0x30)) {
        unaff_s1 = (int *)((int)unaff_s1 + -1);
        *(byte *)unaff_s1 = 0x30;
        uVar7 = uVar7 + 1;
      }
      if ((int)uVar7 < in_stack_00000218) {
        do {
          unaff_s1 = (int *)((int)unaff_s1 + -1);
          *(byte *)unaff_s1 = 0x30;
          uVar7 = uVar7 + 1;
        } while ((int)uVar7 < in_stack_00000218);
        iVar2 = SPRINTF_OBJ_7A0();
        return iVar2;
      }
      break;
    case 0x70:
    case 0x58:
      iVar2 = SPRINTF_OBJ_5A4();
      return iVar2;
    case 0x73:
      unaff_s1 = *in_stack_00000220;
      in_stack_00000220 = in_stack_00000220 + 1;
      if ((in_stack_00000210 >> 2 & 1) == 0) {
        if ((in_stack_00000210 >> 4 & 1) == 0) {
          resident_entry_800adef8(unaff_s1);
          iVar2 = SPRINTF_OBJ_7A0();
          return iVar2;
        }
        pvVar3 = memchr((uchar *)unaff_s1,'\0',in_stack_00000218);
        uVar7 = (int)pvVar3 - (int)unaff_s1;
        if (pvVar3 == (void *)0x0) {
          iVar2 = SPRINTF_OBJ_7A0();
          return iVar2;
        }
      }
      else {
        uVar7 = (uint)*(byte *)unaff_s1;
        unaff_s1 = (int *)((int)unaff_s1 + 1);
        if (((in_stack_00000210 >> 4 & 1) != 0) && (in_stack_00000218 < (int)uVar7)) {
          iVar2 = SPRINTF_OBJ_7A0();
          return iVar2;
        }
      }
      break;
    case 0x75:
      goto code_r0x800aec54;
    case 0x78:
      piVar5 = *in_stack_00000220;
      in_stack_00000220 = in_stack_00000220 + 1;
      if ((in_stack_00000210 >> 5 & 1) != 0) {
        piVar5 = (int *)((uint)piVar5 & 0xffff);
      }
      if ((in_stack_00000210 >> 4 & 1) == 0) {
        if (((in_stack_00000210 >> 3 & 1) != 0) &&
           (in_stack_00000218 = in_stack_00000214, (in_stack_00000210 >> 2 & 1) != 0)) {
          in_stack_00000218 = in_stack_00000214 + -2;
        }
        if (in_stack_00000218 < 1) {
          in_stack_00000218 = 1;
        }
      }
      uVar7 = 0;
      for (; piVar5 != (int *)0x0; piVar5 = (int *)((uint)piVar5 >> 4)) {
        unaff_s1 = (int *)((int)unaff_s1 + -1);
        uVar7 = uVar7 + 1;
        *(char *)unaff_s1 = s_0123456789abcdef_80025648[(uint)piVar5 & 0xf];
      }
      for (; (int)uVar7 < in_stack_00000218; uVar7 = uVar7 + 1) {
        unaff_s1 = (int *)((int)unaff_s1 + -1);
        *(byte *)unaff_s1 = 0x30;
      }
      if ((in_stack_00000210 >> 2 & 1) != 0) {
        *(byte *)((int)unaff_s1 + -1) = (byte)iVar2;
        *(byte *)((int)unaff_s1 + -2) = 0x30;
        iVar2 = SPRINTF_OBJ_7A0();
        return iVar2;
      }
    }
  } while( true );
SPRINTF_OBJ_304:
  piVar5 = *in_stack_00000220;
  if ((in_stack_00000210 >> 5 & 1) != 0) {
    piVar5 = (int *)(int)(short)piVar5;
  }
  if ((int)piVar5 < 0) {
    iVar2 = SPRINTF_OBJ_390(-(int)piVar5);
    return iVar2;
  }
  if ((in_stack_00000210 >> 1 & 1) != 0) {
    iVar2 = SPRINTF_OBJ_390();
    return iVar2;
  }
  goto code_r0x800aec88;
}



/* 800aec88 */
/* existing catalogue symbol. switch dispatch / loop / invokes SPRINTF_OBJ_1BC, SPRINTF_OBJ_258, SPRINTF_OBJ_29C, SPRINTF_OBJ_2E4, SPRINTF_OBJ_390, SPRINTF_OBJ_5A4, SPRINTF_OBJ_7A0, SPRINTF_OBJ_82C, memchr, memmove */


int SPRINTF_OBJ_390(int *param_1)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  int iVar4;
  int *piVar5;
  uchar *puVar6;
  uint uVar7;
  int *unaff_s1;
  int unaff_s2;
  int unaff_s3;
  int unaff_s4;
  int unaff_s5;
  int unaff_s6;
  byte bVar8;
  uint in_stack_00000210;
  int in_stack_00000214;
  int in_stack_00000218;
  int **in_stack_00000220;
  int in_stack_0000024c;
  
code_r0x800aec88:
  if ((in_stack_00000210 >> 4 & 1) == 0) {
    if (((in_stack_00000210 >> 3 & 1) != 0) &&
       (in_stack_00000218 = in_stack_00000214, (char)(in_stack_00000210 >> 8) != '\0')) {
      in_stack_00000218 = in_stack_00000214 + -1;
    }
    if (in_stack_00000218 < 1) {
      in_stack_00000218 = 1;
    }
  }
  uVar7 = 0;
  while (param_1 != (int *)0x0) {
    unaff_s1 = (int *)((int)unaff_s1 + -1);
    uVar7 = uVar7 + 1;
    *(byte *)unaff_s1 = (char)param_1 + (char)(int *)((uint)param_1 / 10) * -10 + 0x30;
    param_1 = (int *)((uint)param_1 / 10);
  }
  if ((int)uVar7 < in_stack_00000218) {
    do {
      unaff_s1 = (int *)((int)unaff_s1 + -1);
                    /* Possible PsyQ macro: setPolyG3() */
      *(byte *)unaff_s1 = 0x30;
      uVar7 = uVar7 + 1;
    } while ((int)uVar7 < in_stack_00000218);
  }
  bVar8 = (byte)(in_stack_00000210 >> 8);
  if (bVar8 != 0) {
    *(byte *)((int)unaff_s1 + -1) = bVar8;
    iVar2 = SPRINTF_OBJ_7A0();
    return iVar2;
  }
  do {
    puVar6 = (uchar *)(unaff_s3 + unaff_s2);
    if (((int)uVar7 < in_stack_00000214) && ((in_stack_00000210 & 1) == 0)) {
      do {
        *(char *)(unaff_s3 + unaff_s2) = (char)unaff_s4;
        in_stack_00000214 = in_stack_00000214 + -1;
        unaff_s2 = unaff_s2 + 1;
      } while ((int)uVar7 < in_stack_00000214);
      puVar6 = (uchar *)(unaff_s3 + unaff_s2);
    }
    memmove(puVar6,(uchar *)unaff_s1,uVar7);
    unaff_s2 = unaff_s2 + uVar7;
    for (; (int)uVar7 < in_stack_00000214; uVar7 = uVar7 + 1) {
      *(char *)(unaff_s3 + unaff_s2) = (char)unaff_s4;
      unaff_s2 = unaff_s2 + 1;
    }
    iVar2 = (int)*(char *)(in_stack_0000024c + 1);
    if (iVar2 == 0) {
SPRINTF_OBJ_84C:
      *(undefined *)(unaff_s3 + unaff_s2) = 0;
      return unaff_s2;
    }
    if (iVar2 != 0x25) {
SPRINTF_OBJ_794:
      *(char *)(unaff_s3 + unaff_s2) = (char)iVar2;
      iVar2 = SPRINTF_OBJ_82C();
      return iVar2;
    }
    in_stack_00000210 = DAT_800bcaf4;
    iVar4 = in_stack_0000024c + 1;
    while( true ) {
      while( true ) {
        while( true ) {
          while( true ) {
            while( true ) {
              iVar1 = iVar4 + 1;
              iVar2 = (int)*(char *)(iVar4 + 1);
              if (iVar2 != unaff_s5) break;
              in_stack_00000210 = in_stack_00000210 | 1;
              iVar4 = iVar1;
            }
            if (iVar2 != unaff_s6) break;
            in_stack_00000210 = in_stack_00000210 | 2;
            iVar4 = iVar1;
          }
          if (iVar2 != unaff_s4) break;
          in_stack_00000210 = (uint)CONCAT11(*(char *)(iVar4 + 1),(char)in_stack_00000210);
          iVar4 = iVar1;
        }
        if (iVar2 != 0x23) break;
        in_stack_00000210 = in_stack_00000210 | 4;
        iVar4 = iVar1;
      }
      if (iVar2 != 0x30) break;
      in_stack_00000210 = in_stack_00000210 | 8;
      iVar4 = iVar1;
    }
    in_stack_00000214 = DAT_800bcaf8;
    if (iVar2 == 0x2a) {
      iVar2 = SPRINTF_OBJ_1BC(*in_stack_00000220,(int)*(char *)(iVar4 + 2));
      return iVar2;
    }
    while (iVar2 - 0x30U < 10) {
      in_stack_00000214 = in_stack_00000214 * 10 + -0x30 + iVar2;
      iVar2 = (int)*(char *)(iVar1 + 1);
      iVar1 = iVar1 + 1;
    }
    iVar4 = 0x23;
    in_stack_00000218 = DAT_800bcafc;
    in_stack_0000024c = iVar1;
    if (iVar2 == 0x2e) {
      iVar2 = (int)*(char *)(iVar1 + 1);
      iVar4 = iVar1;
      if (iVar2 == 0x2a) {
        iVar2 = SPRINTF_OBJ_258(iVar1,(int)*(char *)(iVar1 + 2));
        return iVar2;
      }
      while (in_stack_0000024c = iVar4 + 1, iVar2 - 0x30U < 10) {
        in_stack_00000218 = in_stack_00000218 * 10 + -0x30 + iVar2;
        iVar2 = (int)*(char *)(iVar4 + 2);
        iVar4 = in_stack_0000024c;
      }
      iVar4 = iVar1;
      if (-1 < in_stack_00000218) {
        in_stack_00000210 = in_stack_00000210 | 0x10;
      }
    }
    unaff_s1 = (int *)&stack0x00000210;
    if ((in_stack_00000210 & 1) != 0) {
      in_stack_00000210 = in_stack_00000210 & 0xfffffff7;
    }
    switch(iVar2) {
    case 0x4c:
      iVar2 = SPRINTF_OBJ_29C(iVar4,(int)*(char *)(in_stack_0000024c + 1));
      return iVar2;
    default:
      if (iVar2 != 0x25) goto SPRINTF_OBJ_84C;
      goto SPRINTF_OBJ_794;
    case 99:
      iVar2 = SPRINTF_OBJ_7A0();
      return iVar2;
    case 100:
    case 0x69:
      goto SPRINTF_OBJ_304;
    case 0x68:
      iVar2 = SPRINTF_OBJ_2E4();
      return iVar2;
    case 0x6c:
      iVar2 = SPRINTF_OBJ_2E4();
      return iVar2;
    case 0x6e:
      if ((in_stack_00000210 >> 5 & 1) != 0) {
        *(short *)*in_stack_00000220 = (short)unaff_s2;
        iVar2 = SPRINTF_OBJ_82C();
        return iVar2;
      }
      **in_stack_00000220 = unaff_s2;
      iVar2 = SPRINTF_OBJ_82C();
      return iVar2;
    case 0x6f:
      piVar5 = *in_stack_00000220;
      in_stack_00000220 = in_stack_00000220 + 1;
      if ((in_stack_00000210 >> 5 & 1) != 0) {
        piVar5 = (int *)((uint)piVar5 & 0xffff);
      }
      if ((in_stack_00000210 >> 4 & 1) == 0) {
        if ((in_stack_00000210 >> 3 & 1) != 0) {
          in_stack_00000218 = in_stack_00000214;
        }
        if (in_stack_00000218 < 1) {
          in_stack_00000218 = 1;
        }
      }
      uVar7 = 0;
      for (; piVar5 != (int *)0x0; piVar5 = (int *)((uint)piVar5 >> 3)) {
        unaff_s1 = (int *)((int)unaff_s1 + -1);
        *(byte *)unaff_s1 = ((byte)piVar5 & 7) + 0x30;
        uVar7 = uVar7 + 1;
      }
      if ((((in_stack_00000210 >> 2 & 1) != 0) && (uVar7 != 0)) && (*(byte *)unaff_s1 != 0x30)) {
        unaff_s1 = (int *)((int)unaff_s1 + -1);
        *(byte *)unaff_s1 = 0x30;
        uVar7 = uVar7 + 1;
      }
      if ((int)uVar7 < in_stack_00000218) {
        do {
          unaff_s1 = (int *)((int)unaff_s1 + -1);
          *(byte *)unaff_s1 = 0x30;
          uVar7 = uVar7 + 1;
        } while ((int)uVar7 < in_stack_00000218);
        iVar2 = SPRINTF_OBJ_7A0();
        return iVar2;
      }
      break;
    case 0x70:
    case 0x58:
      iVar2 = SPRINTF_OBJ_5A4();
      return iVar2;
    case 0x73:
      unaff_s1 = *in_stack_00000220;
      in_stack_00000220 = in_stack_00000220 + 1;
      if ((in_stack_00000210 >> 2 & 1) == 0) {
        if ((in_stack_00000210 >> 4 & 1) == 0) {
          resident_entry_800adef8(unaff_s1);
          iVar2 = SPRINTF_OBJ_7A0();
          return iVar2;
        }
        pvVar3 = memchr((uchar *)unaff_s1,'\0',in_stack_00000218);
        uVar7 = (int)pvVar3 - (int)unaff_s1;
        if (pvVar3 == (void *)0x0) {
          iVar2 = SPRINTF_OBJ_7A0();
          return iVar2;
        }
      }
      else {
        uVar7 = (uint)*(byte *)unaff_s1;
        unaff_s1 = (int *)((int)unaff_s1 + 1);
        if (((in_stack_00000210 >> 4 & 1) != 0) && (in_stack_00000218 < (int)uVar7)) {
          iVar2 = SPRINTF_OBJ_7A0();
          return iVar2;
        }
      }
      break;
    case 0x75:
      param_1 = *in_stack_00000220;
      in_stack_00000220 = in_stack_00000220 + 1;
      if ((in_stack_00000210 >> 5 & 1) != 0) {
        param_1 = (int *)((uint)param_1 & 0xffff);
      }
      in_stack_00000210 = in_stack_00000210 & 0xff;
      goto code_r0x800aec88;
    case 0x78:
      piVar5 = *in_stack_00000220;
      in_stack_00000220 = in_stack_00000220 + 1;
      if ((in_stack_00000210 >> 5 & 1) != 0) {
        piVar5 = (int *)((uint)piVar5 & 0xffff);
      }
      if ((in_stack_00000210 >> 4 & 1) == 0) {
        if (((in_stack_00000210 >> 3 & 1) != 0) &&
           (in_stack_00000218 = in_stack_00000214, (in_stack_00000210 >> 2 & 1) != 0)) {
          in_stack_00000218 = in_stack_00000214 + -2;
        }
        if (in_stack_00000218 < 1) {
          in_stack_00000218 = 1;
        }
      }
      uVar7 = 0;
      for (; piVar5 != (int *)0x0; piVar5 = (int *)((uint)piVar5 >> 4)) {
        unaff_s1 = (int *)((int)unaff_s1 + -1);
        uVar7 = uVar7 + 1;
        *(char *)unaff_s1 = s_0123456789abcdef_80025648[(uint)piVar5 & 0xf];
      }
      for (; (int)uVar7 < in_stack_00000218; uVar7 = uVar7 + 1) {
        unaff_s1 = (int *)((int)unaff_s1 + -1);
        *(byte *)unaff_s1 = 0x30;
      }
      if ((in_stack_00000210 >> 2 & 1) != 0) {
        *(byte *)((int)unaff_s1 + -1) = (byte)iVar2;
        *(byte *)((int)unaff_s1 + -2) = 0x30;
        iVar2 = SPRINTF_OBJ_7A0();
        return iVar2;
      }
    }
  } while( true );
SPRINTF_OBJ_304:
  param_1 = *in_stack_00000220;
  in_stack_00000220 = in_stack_00000220 + 1;
  if ((in_stack_00000210 >> 5 & 1) != 0) {
    param_1 = (int *)(int)(short)param_1;
  }
  if ((int)param_1 < 0) {
    iVar2 = SPRINTF_OBJ_390(-(int)param_1);
    return iVar2;
  }
  if ((in_stack_00000210 >> 1 & 1) != 0) {
    iVar2 = SPRINTF_OBJ_390();
    return iVar2;
  }
  goto code_r0x800aec88;
}



/* 800aed74 */
/* existing catalogue symbol. switch dispatch / loop / invokes SPRINTF_OBJ_1BC, SPRINTF_OBJ_258, SPRINTF_OBJ_29C, SPRINTF_OBJ_2E4, SPRINTF_OBJ_390, SPRINTF_OBJ_5A4, SPRINTF_OBJ_7A0, SPRINTF_OBJ_82C, memchr, memmove */


int SPRINTF_OBJ_47C(void)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  int iVar4;
  int *piVar5;
  uchar *puVar6;
  uint uVar7;
  int *unaff_s1;
  int unaff_s2;
  int unaff_s3;
  int unaff_s4;
  int unaff_s5;
  int unaff_s6;
  byte bVar8;
  uint in_stack_00000210;
  int in_stack_00000214;
  int in_stack_00000218;
  int **in_stack_00000220;
  int in_stack_0000024c;
  
code_r0x800aed74:
  piVar5 = *in_stack_00000220;
  in_stack_00000220 = in_stack_00000220 + 1;
  if ((in_stack_00000210 >> 5 & 1) != 0) {
    piVar5 = (int *)((uint)piVar5 & 0xffff);
  }
  if ((in_stack_00000210 >> 4 & 1) == 0) {
    if ((in_stack_00000210 >> 3 & 1) != 0) {
      in_stack_00000218 = in_stack_00000214;
    }
    if (in_stack_00000218 < 1) {
      in_stack_00000218 = 1;
    }
  }
  uVar7 = 0;
  for (; piVar5 != (int *)0x0; piVar5 = (int *)((uint)piVar5 >> 3)) {
    unaff_s1 = (int *)((int)unaff_s1 + -1);
    *(byte *)unaff_s1 = ((byte)piVar5 & 7) + 0x30;
    uVar7 = uVar7 + 1;
  }
  if ((((in_stack_00000210 >> 2 & 1) != 0) && (uVar7 != 0)) && (*(byte *)unaff_s1 != 0x30)) {
    unaff_s1 = (int *)((int)unaff_s1 + -1);
                    /* Possible PsyQ macro: setPolyG3() */
    *(byte *)unaff_s1 = 0x30;
    uVar7 = uVar7 + 1;
  }
  if ((int)uVar7 < in_stack_00000218) {
    do {
      unaff_s1 = (int *)((int)unaff_s1 + -1);
                    /* Possible PsyQ macro: setPolyG3() */
      *(byte *)unaff_s1 = 0x30;
      uVar7 = uVar7 + 1;
    } while ((int)uVar7 < in_stack_00000218);
    iVar2 = SPRINTF_OBJ_7A0();
    return iVar2;
  }
code_r0x800af098:
  puVar6 = (uchar *)(unaff_s3 + unaff_s2);
  if (((int)uVar7 < in_stack_00000214) && ((in_stack_00000210 & 1) == 0)) {
    do {
      *(char *)(unaff_s3 + unaff_s2) = (char)unaff_s4;
      in_stack_00000214 = in_stack_00000214 + -1;
      unaff_s2 = unaff_s2 + 1;
    } while ((int)uVar7 < in_stack_00000214);
    puVar6 = (uchar *)(unaff_s3 + unaff_s2);
  }
  memmove(puVar6,(uchar *)unaff_s1,uVar7);
  unaff_s2 = unaff_s2 + uVar7;
  for (; (int)uVar7 < in_stack_00000214; uVar7 = uVar7 + 1) {
    *(char *)(unaff_s3 + unaff_s2) = (char)unaff_s4;
    unaff_s2 = unaff_s2 + 1;
  }
  iVar2 = (int)*(char *)(in_stack_0000024c + 1);
  if (iVar2 == 0) {
SPRINTF_OBJ_84C:
    *(undefined *)(unaff_s3 + unaff_s2) = 0;
    return unaff_s2;
  }
  if (iVar2 != 0x25) {
SPRINTF_OBJ_794:
    *(char *)(unaff_s3 + unaff_s2) = (char)iVar2;
    iVar2 = SPRINTF_OBJ_82C();
    return iVar2;
  }
  in_stack_00000210 = DAT_800bcaf4;
  iVar4 = in_stack_0000024c + 1;
  while( true ) {
    while( true ) {
      while( true ) {
        while( true ) {
          while( true ) {
            iVar1 = iVar4 + 1;
            iVar2 = (int)*(char *)(iVar4 + 1);
            if (iVar2 != unaff_s5) break;
            in_stack_00000210 = in_stack_00000210 | 1;
            iVar4 = iVar1;
          }
          if (iVar2 != unaff_s6) break;
          in_stack_00000210 = in_stack_00000210 | 2;
          iVar4 = iVar1;
        }
        if (iVar2 != unaff_s4) break;
        in_stack_00000210 = (uint)CONCAT11(*(char *)(iVar4 + 1),(char)in_stack_00000210);
        iVar4 = iVar1;
      }
      if (iVar2 != 0x23) break;
      in_stack_00000210 = in_stack_00000210 | 4;
      iVar4 = iVar1;
    }
    if (iVar2 != 0x30) break;
    in_stack_00000210 = in_stack_00000210 | 8;
    iVar4 = iVar1;
  }
  in_stack_00000214 = DAT_800bcaf8;
  if (iVar2 == 0x2a) {
    iVar2 = SPRINTF_OBJ_1BC(*in_stack_00000220,(int)*(char *)(iVar4 + 2));
    return iVar2;
  }
  while (iVar2 - 0x30U < 10) {
    in_stack_00000214 = in_stack_00000214 * 10 + -0x30 + iVar2;
    iVar2 = (int)*(char *)(iVar1 + 1);
    iVar1 = iVar1 + 1;
  }
  iVar4 = 0x23;
  in_stack_00000218 = DAT_800bcafc;
  in_stack_0000024c = iVar1;
  if (iVar2 == 0x2e) {
    iVar2 = (int)*(char *)(iVar1 + 1);
    iVar4 = iVar1;
    if (iVar2 == 0x2a) {
      iVar2 = SPRINTF_OBJ_258(iVar1,(int)*(char *)(iVar1 + 2));
      return iVar2;
    }
    while (in_stack_0000024c = iVar4 + 1, iVar2 - 0x30U < 10) {
      in_stack_00000218 = in_stack_00000218 * 10 + -0x30 + iVar2;
      iVar2 = (int)*(char *)(iVar4 + 2);
      iVar4 = in_stack_0000024c;
    }
    iVar4 = iVar1;
    if (-1 < in_stack_00000218) {
      in_stack_00000210 = in_stack_00000210 | 0x10;
    }
  }
  unaff_s1 = (int *)&stack0x00000210;
  if ((in_stack_00000210 & 1) != 0) {
    in_stack_00000210 = in_stack_00000210 & 0xfffffff7;
  }
  switch(iVar2) {
  case 0x4c:
    iVar2 = SPRINTF_OBJ_29C(iVar4,(int)*(char *)(in_stack_0000024c + 1));
    return iVar2;
  default:
    if (iVar2 != 0x25) goto SPRINTF_OBJ_84C;
    goto SPRINTF_OBJ_794;
  case 99:
    iVar2 = SPRINTF_OBJ_7A0();
    return iVar2;
  case 100:
  case 0x69:
    piVar5 = *in_stack_00000220;
    if ((in_stack_00000210 >> 5 & 1) != 0) {
      piVar5 = (int *)(int)(short)piVar5;
    }
    if ((int)piVar5 < 0) {
      iVar2 = SPRINTF_OBJ_390(-(int)piVar5);
      return iVar2;
    }
    if ((in_stack_00000210 >> 1 & 1) != 0) {
      iVar2 = SPRINTF_OBJ_390();
      return iVar2;
    }
    break;
  case 0x68:
    iVar2 = SPRINTF_OBJ_2E4();
    return iVar2;
  case 0x6c:
    iVar2 = SPRINTF_OBJ_2E4();
    return iVar2;
  case 0x6e:
    if ((in_stack_00000210 >> 5 & 1) != 0) {
      *(short *)*in_stack_00000220 = (short)unaff_s2;
      iVar2 = SPRINTF_OBJ_82C();
      return iVar2;
    }
    **in_stack_00000220 = unaff_s2;
    iVar2 = SPRINTF_OBJ_82C();
    return iVar2;
  case 0x6f:
    goto code_r0x800aed74;
  case 0x70:
  case 0x58:
    iVar2 = SPRINTF_OBJ_5A4();
    return iVar2;
  case 0x73:
    unaff_s1 = *in_stack_00000220;
    in_stack_00000220 = in_stack_00000220 + 1;
    if ((in_stack_00000210 >> 2 & 1) == 0) {
      if ((in_stack_00000210 >> 4 & 1) == 0) {
        resident_entry_800adef8(unaff_s1);
        iVar2 = SPRINTF_OBJ_7A0();
        return iVar2;
      }
      pvVar3 = memchr((uchar *)unaff_s1,'\0',in_stack_00000218);
      uVar7 = (int)pvVar3 - (int)unaff_s1;
      if (pvVar3 == (void *)0x0) {
        iVar2 = SPRINTF_OBJ_7A0();
        return iVar2;
      }
    }
    else {
      uVar7 = (uint)*(byte *)unaff_s1;
      unaff_s1 = (int *)((int)unaff_s1 + 1);
      if (((in_stack_00000210 >> 4 & 1) != 0) && (in_stack_00000218 < (int)uVar7)) {
        iVar2 = SPRINTF_OBJ_7A0();
        return iVar2;
      }
    }
    goto code_r0x800af098;
  case 0x75:
    piVar5 = *in_stack_00000220;
    if ((in_stack_00000210 >> 5 & 1) != 0) {
      piVar5 = (int *)((uint)piVar5 & 0xffff);
    }
    in_stack_00000210 = in_stack_00000210 & 0xff;
    break;
  case 0x78:
    goto SPRINTF_OBJ_59C;
  }
  in_stack_00000220 = in_stack_00000220 + 1;
  bVar8 = (byte)(in_stack_00000210 >> 8);
  if ((in_stack_00000210 >> 4 & 1) == 0) {
    if (((in_stack_00000210 >> 3 & 1) != 0) && (in_stack_00000218 = in_stack_00000214, bVar8 != 0))
    {
      in_stack_00000218 = in_stack_00000214 + -1;
    }
    if (in_stack_00000218 < 1) {
      in_stack_00000218 = 1;
    }
  }
  uVar7 = 0;
  while (piVar5 != (int *)0x0) {
    unaff_s1 = (int *)((int)unaff_s1 + -1);
    uVar7 = uVar7 + 1;
    *(byte *)unaff_s1 = (char)piVar5 + (char)(int *)((uint)piVar5 / 10) * -10 + 0x30;
    piVar5 = (int *)((uint)piVar5 / 10);
  }
  for (; (int)uVar7 < in_stack_00000218; uVar7 = uVar7 + 1) {
    unaff_s1 = (int *)((int)unaff_s1 + -1);
    *(byte *)unaff_s1 = 0x30;
  }
  if (bVar8 != 0) {
    *(byte *)((int)unaff_s1 + -1) = bVar8;
    iVar2 = SPRINTF_OBJ_7A0();
    return iVar2;
  }
  goto code_r0x800af098;
SPRINTF_OBJ_59C:
  piVar5 = *in_stack_00000220;
  in_stack_00000220 = in_stack_00000220 + 1;
  if ((in_stack_00000210 >> 5 & 1) != 0) {
    piVar5 = (int *)((uint)piVar5 & 0xffff);
  }
  if ((in_stack_00000210 >> 4 & 1) == 0) {
    if (((in_stack_00000210 >> 3 & 1) != 0) &&
       (in_stack_00000218 = in_stack_00000214, (in_stack_00000210 >> 2 & 1) != 0)) {
      in_stack_00000218 = in_stack_00000214 + -2;
    }
    if (in_stack_00000218 < 1) {
      in_stack_00000218 = 1;
    }
  }
  uVar7 = 0;
  for (; piVar5 != (int *)0x0; piVar5 = (int *)((uint)piVar5 >> 4)) {
    unaff_s1 = (int *)((int)unaff_s1 + -1);
    uVar7 = uVar7 + 1;
    *(char *)unaff_s1 = s_0123456789abcdef_80025648[(uint)piVar5 & 0xf];
  }
  for (; (int)uVar7 < in_stack_00000218; uVar7 = uVar7 + 1) {
    unaff_s1 = (int *)((int)unaff_s1 + -1);
    *(byte *)unaff_s1 = 0x30;
  }
  if ((in_stack_00000210 >> 2 & 1) != 0) {
    *(byte *)((int)unaff_s1 + -1) = (byte)iVar2;
    *(byte *)((int)unaff_s1 + -2) = 0x30;
    iVar2 = SPRINTF_OBJ_7A0();
    return iVar2;
  }
  goto code_r0x800af098;
}



/* 800aee74 */
/* existing catalogue symbol. invokes SPRINTF_OBJ_5A4 / body: SPRINTF_OBJ_5A4(); return; */


void SPRINTF_OBJ_57C(void)

{
  SPRINTF_OBJ_5A4();
  return;
}



/* 800aee88 */
/* existing catalogue symbol. invokes SPRINTF_OBJ_5A4 / body: SPRINTF_OBJ_5A4(); return; */


void SPRINTF_OBJ_590(void)

{
  SPRINTF_OBJ_5A4();
  return;
}



/* 800aee94 */
/* existing catalogue symbol. switch dispatch / loop / invokes SPRINTF_OBJ_1BC, SPRINTF_OBJ_258, SPRINTF_OBJ_29C, SPRINTF_OBJ_2E4, SPRINTF_OBJ_390, SPRINTF_OBJ_5A4, SPRINTF_OBJ_7A0, SPRINTF_OBJ_82C, memchr, memmove */


int SPRINTF_OBJ_59C(undefined4 param_1,int param_2)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  int *piVar4;
  uchar *puVar5;
  uint uVar6;
  int *unaff_s1;
  int unaff_s2;
  int unaff_s3;
  int unaff_s4;
  int unaff_s5;
  int unaff_s6;
  byte bVar7;
  uint in_stack_00000210;
  int in_stack_00000214;
  int in_stack_00000218;
  int **in_stack_00000220;
  int in_stack_0000024c;
  
code_r0x800aee94:
  piVar4 = *in_stack_00000220;
  in_stack_00000220 = in_stack_00000220 + 1;
  if ((in_stack_00000210 >> 5 & 1) != 0) {
    piVar4 = (int *)((uint)piVar4 & 0xffff);
  }
  if ((in_stack_00000210 >> 4 & 1) == 0) {
    if (((in_stack_00000210 >> 3 & 1) != 0) &&
       (in_stack_00000218 = in_stack_00000214, (in_stack_00000210 >> 2 & 1) != 0)) {
      in_stack_00000218 = in_stack_00000214 + -2;
    }
    if (in_stack_00000218 < 1) {
      in_stack_00000218 = 1;
    }
  }
  uVar6 = 0;
  for (; piVar4 != (int *)0x0; piVar4 = (int *)((uint)piVar4 >> 4)) {
    unaff_s1 = (int *)((int)unaff_s1 + -1);
    uVar6 = uVar6 + 1;
    *(char *)unaff_s1 = s_0123456789abcdef_80025648[(uint)piVar4 & 0xf];
  }
  if ((int)uVar6 < in_stack_00000218) {
    do {
      unaff_s1 = (int *)((int)unaff_s1 + -1);
      *(byte *)unaff_s1 = 0x30;
      uVar6 = uVar6 + 1;
    } while ((int)uVar6 < in_stack_00000218);
  }
  if ((in_stack_00000210 >> 2 & 1) != 0) {
    *(byte *)((int)unaff_s1 + -1) = (byte)param_2;
    *(byte *)((int)unaff_s1 + -2) = 0x30;
    iVar2 = SPRINTF_OBJ_7A0();
    return iVar2;
  }
code_r0x800af098:
  puVar5 = (uchar *)(unaff_s3 + unaff_s2);
  if (((int)uVar6 < in_stack_00000214) && ((in_stack_00000210 & 1) == 0)) {
    do {
      *(char *)(unaff_s3 + unaff_s2) = (char)unaff_s4;
      in_stack_00000214 = in_stack_00000214 + -1;
      unaff_s2 = unaff_s2 + 1;
    } while ((int)uVar6 < in_stack_00000214);
    puVar5 = (uchar *)(unaff_s3 + unaff_s2);
  }
  memmove(puVar5,(uchar *)unaff_s1,uVar6);
  unaff_s2 = unaff_s2 + uVar6;
  for (; (int)uVar6 < in_stack_00000214; uVar6 = uVar6 + 1) {
    *(char *)(unaff_s3 + unaff_s2) = (char)unaff_s4;
    unaff_s2 = unaff_s2 + 1;
  }
  param_2 = (int)*(char *)(in_stack_0000024c + 1);
  if (param_2 == 0) {
SPRINTF_OBJ_84C:
    *(undefined *)(unaff_s3 + unaff_s2) = 0;
    return unaff_s2;
  }
  if (param_2 != 0x25) {
SPRINTF_OBJ_794:
    *(char *)(unaff_s3 + unaff_s2) = (char)param_2;
    iVar2 = SPRINTF_OBJ_82C();
    return iVar2;
  }
  in_stack_00000210 = DAT_800bcaf4;
  iVar2 = in_stack_0000024c + 1;
  while( true ) {
    while( true ) {
      while( true ) {
        while( true ) {
          while( true ) {
            iVar1 = iVar2 + 1;
            param_2 = (int)*(char *)(iVar2 + 1);
            if (param_2 != unaff_s5) break;
            in_stack_00000210 = in_stack_00000210 | 1;
            iVar2 = iVar1;
          }
          if (param_2 != unaff_s6) break;
          in_stack_00000210 = in_stack_00000210 | 2;
          iVar2 = iVar1;
        }
        if (param_2 != unaff_s4) break;
        in_stack_00000210 = (uint)CONCAT11(*(char *)(iVar2 + 1),(char)in_stack_00000210);
        iVar2 = iVar1;
      }
      if (param_2 != 0x23) break;
      in_stack_00000210 = in_stack_00000210 | 4;
      iVar2 = iVar1;
    }
    if (param_2 != 0x30) break;
    in_stack_00000210 = in_stack_00000210 | 8;
    iVar2 = iVar1;
  }
  in_stack_00000214 = DAT_800bcaf8;
  if (param_2 == 0x2a) {
    iVar2 = SPRINTF_OBJ_1BC(*in_stack_00000220,(int)*(char *)(iVar2 + 2));
    return iVar2;
  }
  while (param_2 - 0x30U < 10) {
    in_stack_00000214 = in_stack_00000214 * 10 + -0x30 + param_2;
    param_2 = (int)*(char *)(iVar1 + 1);
    iVar1 = iVar1 + 1;
  }
  iVar2 = 0x23;
  in_stack_00000218 = DAT_800bcafc;
  in_stack_0000024c = iVar1;
  if (param_2 == 0x2e) {
    param_2 = (int)*(char *)(iVar1 + 1);
    iVar2 = iVar1;
    if (param_2 == 0x2a) {
      iVar2 = SPRINTF_OBJ_258(iVar1,(int)*(char *)(iVar1 + 2));
      return iVar2;
    }
    while (in_stack_0000024c = iVar2 + 1, param_2 - 0x30U < 10) {
      in_stack_00000218 = in_stack_00000218 * 10 + -0x30 + param_2;
      param_2 = (int)*(char *)(iVar2 + 2);
      iVar2 = in_stack_0000024c;
    }
    iVar2 = iVar1;
    if (-1 < in_stack_00000218) {
      in_stack_00000210 = in_stack_00000210 | 0x10;
    }
  }
  unaff_s1 = (int *)&stack0x00000210;
  if ((in_stack_00000210 & 1) != 0) {
    in_stack_00000210 = in_stack_00000210 & 0xfffffff7;
  }
  switch(param_2) {
  case 0x4c:
    iVar2 = SPRINTF_OBJ_29C(iVar2,(int)*(char *)(in_stack_0000024c + 1));
    return iVar2;
  default:
    if (param_2 != 0x25) goto SPRINTF_OBJ_84C;
    goto SPRINTF_OBJ_794;
  case 99:
    iVar2 = SPRINTF_OBJ_7A0();
    return iVar2;
  case 100:
  case 0x69:
    piVar4 = *in_stack_00000220;
    if ((in_stack_00000210 >> 5 & 1) != 0) {
      piVar4 = (int *)(int)(short)piVar4;
    }
    if ((int)piVar4 < 0) {
      iVar2 = SPRINTF_OBJ_390(-(int)piVar4);
      return iVar2;
    }
    if ((in_stack_00000210 >> 1 & 1) != 0) {
      iVar2 = SPRINTF_OBJ_390();
      return iVar2;
    }
    break;
  case 0x68:
    iVar2 = SPRINTF_OBJ_2E4();
    return iVar2;
  case 0x6c:
    iVar2 = SPRINTF_OBJ_2E4();
    return iVar2;
  case 0x6e:
    if ((in_stack_00000210 >> 5 & 1) != 0) {
      *(short *)*in_stack_00000220 = (short)unaff_s2;
      iVar2 = SPRINTF_OBJ_82C();
      return iVar2;
    }
    **in_stack_00000220 = unaff_s2;
    iVar2 = SPRINTF_OBJ_82C();
    return iVar2;
  case 0x6f:
    piVar4 = *in_stack_00000220;
    in_stack_00000220 = in_stack_00000220 + 1;
    if ((in_stack_00000210 >> 5 & 1) != 0) {
      piVar4 = (int *)((uint)piVar4 & 0xffff);
    }
    if ((in_stack_00000210 >> 4 & 1) == 0) {
      if ((in_stack_00000210 >> 3 & 1) != 0) {
        in_stack_00000218 = in_stack_00000214;
      }
      if (in_stack_00000218 < 1) {
        in_stack_00000218 = 1;
      }
    }
    uVar6 = 0;
    for (; piVar4 != (int *)0x0; piVar4 = (int *)((uint)piVar4 >> 3)) {
      unaff_s1 = (int *)((int)unaff_s1 + -1);
      *(byte *)unaff_s1 = ((byte)piVar4 & 7) + 0x30;
      uVar6 = uVar6 + 1;
    }
    if ((((in_stack_00000210 >> 2 & 1) != 0) && (uVar6 != 0)) && (*(byte *)unaff_s1 != 0x30)) {
      unaff_s1 = (int *)((int)unaff_s1 + -1);
      *(byte *)unaff_s1 = 0x30;
      uVar6 = uVar6 + 1;
    }
    if ((int)uVar6 < in_stack_00000218) {
      do {
        unaff_s1 = (int *)((int)unaff_s1 + -1);
        *(byte *)unaff_s1 = 0x30;
        uVar6 = uVar6 + 1;
      } while ((int)uVar6 < in_stack_00000218);
      iVar2 = SPRINTF_OBJ_7A0();
      return iVar2;
    }
    goto code_r0x800af098;
  case 0x70:
  case 0x58:
    iVar2 = SPRINTF_OBJ_5A4();
    return iVar2;
  case 0x73:
    goto SPRINTF_OBJ_6C8;
  case 0x75:
    piVar4 = *in_stack_00000220;
    if ((in_stack_00000210 >> 5 & 1) != 0) {
      piVar4 = (int *)((uint)piVar4 & 0xffff);
    }
    in_stack_00000210 = in_stack_00000210 & 0xff;
    break;
  case 0x78:
    goto code_r0x800aee94;
  }
  in_stack_00000220 = in_stack_00000220 + 1;
  bVar7 = (byte)(in_stack_00000210 >> 8);
  if ((in_stack_00000210 >> 4 & 1) == 0) {
    if (((in_stack_00000210 >> 3 & 1) != 0) && (in_stack_00000218 = in_stack_00000214, bVar7 != 0))
    {
      in_stack_00000218 = in_stack_00000214 + -1;
    }
    if (in_stack_00000218 < 1) {
      in_stack_00000218 = 1;
    }
  }
  uVar6 = 0;
  while (piVar4 != (int *)0x0) {
    unaff_s1 = (int *)((int)unaff_s1 + -1);
    uVar6 = uVar6 + 1;
    *(byte *)unaff_s1 = (char)piVar4 + (char)(int *)((uint)piVar4 / 10) * -10 + 0x30;
    piVar4 = (int *)((uint)piVar4 / 10);
  }
  for (; (int)uVar6 < in_stack_00000218; uVar6 = uVar6 + 1) {
    unaff_s1 = (int *)((int)unaff_s1 + -1);
    *(byte *)unaff_s1 = 0x30;
  }
  if (bVar7 != 0) {
    *(byte *)((int)unaff_s1 + -1) = bVar7;
    iVar2 = SPRINTF_OBJ_7A0();
    return iVar2;
  }
  goto code_r0x800af098;
SPRINTF_OBJ_6C8:
  unaff_s1 = *in_stack_00000220;
  in_stack_00000220 = in_stack_00000220 + 1;
  if ((in_stack_00000210 >> 2 & 1) == 0) {
    if ((in_stack_00000210 >> 4 & 1) == 0) {
      resident_entry_800adef8(unaff_s1);
      iVar2 = SPRINTF_OBJ_7A0();
      return iVar2;
    }
    pvVar3 = memchr((uchar *)unaff_s1,'\0',in_stack_00000218);
    uVar6 = (int)pvVar3 - (int)unaff_s1;
    if (pvVar3 == (void *)0x0) {
      iVar2 = SPRINTF_OBJ_7A0();
      return iVar2;
    }
  }
  else {
    uVar6 = (uint)*(byte *)unaff_s1;
    unaff_s1 = (int *)((int)unaff_s1 + 1);
    if (((in_stack_00000210 >> 4 & 1) != 0) && (in_stack_00000218 < (int)uVar6)) {
      iVar2 = SPRINTF_OBJ_7A0();
      return iVar2;
    }
  }
  goto code_r0x800af098;
}



/* 800aee9c */
/* existing catalogue symbol. switch dispatch / loop / invokes SPRINTF_OBJ_1BC, SPRINTF_OBJ_258, SPRINTF_OBJ_29C, SPRINTF_OBJ_2E4, SPRINTF_OBJ_390, SPRINTF_OBJ_5A4, SPRINTF_OBJ_7A0, SPRINTF_OBJ_82C, memchr, memmove */


int SPRINTF_OBJ_5A4(undefined4 param_1,int param_2,undefined4 param_3,char *param_4)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  int *piVar4;
  uchar *puVar5;
  uint uVar6;
  int *unaff_s1;
  int unaff_s2;
  int unaff_s3;
  int unaff_s4;
  int unaff_s5;
  int unaff_s6;
  byte bVar7;
  uint in_stack_00000210;
  int in_stack_00000214;
  int in_stack_00000218;
  int **in_stack_00000220;
  int in_stack_0000024c;
  
code_r0x800aee9c:
  piVar4 = *in_stack_00000220;
  in_stack_00000220 = in_stack_00000220 + 1;
  if ((in_stack_00000210 >> 5 & 1) != 0) {
    piVar4 = (int *)((uint)piVar4 & 0xffff);
  }
  if ((in_stack_00000210 >> 4 & 1) == 0) {
    if (((in_stack_00000210 >> 3 & 1) != 0) &&
       (in_stack_00000218 = in_stack_00000214, (in_stack_00000210 >> 2 & 1) != 0)) {
      in_stack_00000218 = in_stack_00000214 + -2;
    }
    if (in_stack_00000218 < 1) {
      in_stack_00000218 = 1;
    }
  }
  uVar6 = 0;
  for (; piVar4 != (int *)0x0; piVar4 = (int *)((uint)piVar4 >> 4)) {
    unaff_s1 = (int *)((int)unaff_s1 + -1);
    uVar6 = uVar6 + 1;
    *(char *)unaff_s1 = param_4[(uint)piVar4 & 0xf];
  }
  if ((int)uVar6 < in_stack_00000218) {
    do {
      unaff_s1 = (int *)((int)unaff_s1 + -1);
                    /* Possible PsyQ macro: setPolyG3() */
      *(byte *)unaff_s1 = 0x30;
      uVar6 = uVar6 + 1;
    } while ((int)uVar6 < in_stack_00000218);
  }
  if ((in_stack_00000210 >> 2 & 1) != 0) {
    *(byte *)((int)unaff_s1 + -1) = (byte)param_2;
    *(byte *)((int)unaff_s1 + -2) = 0x30;
    iVar2 = SPRINTF_OBJ_7A0();
    return iVar2;
  }
code_r0x800af098:
  puVar5 = (uchar *)(unaff_s3 + unaff_s2);
  if (((int)uVar6 < in_stack_00000214) && ((in_stack_00000210 & 1) == 0)) {
    do {
      *(char *)(unaff_s3 + unaff_s2) = (char)unaff_s4;
      in_stack_00000214 = in_stack_00000214 + -1;
      unaff_s2 = unaff_s2 + 1;
    } while ((int)uVar6 < in_stack_00000214);
    puVar5 = (uchar *)(unaff_s3 + unaff_s2);
  }
  memmove(puVar5,(uchar *)unaff_s1,uVar6);
  unaff_s2 = unaff_s2 + uVar6;
  for (; (int)uVar6 < in_stack_00000214; uVar6 = uVar6 + 1) {
    *(char *)(unaff_s3 + unaff_s2) = (char)unaff_s4;
    unaff_s2 = unaff_s2 + 1;
  }
  param_2 = (int)*(char *)(in_stack_0000024c + 1);
  if (param_2 == 0) {
SPRINTF_OBJ_84C:
    *(undefined *)(unaff_s3 + unaff_s2) = 0;
    return unaff_s2;
  }
  if (param_2 != 0x25) {
SPRINTF_OBJ_794:
    *(char *)(unaff_s3 + unaff_s2) = (char)param_2;
    iVar2 = SPRINTF_OBJ_82C();
    return iVar2;
  }
  in_stack_00000210 = DAT_800bcaf4;
  iVar2 = in_stack_0000024c + 1;
  while( true ) {
    while( true ) {
      while( true ) {
        while( true ) {
          while( true ) {
            iVar1 = iVar2 + 1;
            param_2 = (int)*(char *)(iVar2 + 1);
            if (param_2 != unaff_s5) break;
            in_stack_00000210 = in_stack_00000210 | 1;
            iVar2 = iVar1;
          }
          if (param_2 != unaff_s6) break;
          in_stack_00000210 = in_stack_00000210 | 2;
          iVar2 = iVar1;
        }
        if (param_2 != unaff_s4) break;
        in_stack_00000210 = (uint)CONCAT11(*(char *)(iVar2 + 1),(char)in_stack_00000210);
        iVar2 = iVar1;
      }
      if (param_2 != 0x23) break;
      in_stack_00000210 = in_stack_00000210 | 4;
      iVar2 = iVar1;
    }
    if (param_2 != 0x30) break;
    in_stack_00000210 = in_stack_00000210 | 8;
    iVar2 = iVar1;
  }
  in_stack_00000214 = DAT_800bcaf8;
  if (param_2 == 0x2a) {
    iVar2 = SPRINTF_OBJ_1BC(*in_stack_00000220,(int)*(char *)(iVar2 + 2));
    return iVar2;
  }
  while (param_2 - 0x30U < 10) {
    in_stack_00000214 = in_stack_00000214 * 10 + -0x30 + param_2;
    param_2 = (int)*(char *)(iVar1 + 1);
    iVar1 = iVar1 + 1;
  }
  iVar2 = 0x23;
  in_stack_00000218 = DAT_800bcafc;
  in_stack_0000024c = iVar1;
  if (param_2 == 0x2e) {
    param_2 = (int)*(char *)(iVar1 + 1);
    iVar2 = iVar1;
    if (param_2 == 0x2a) {
      iVar2 = SPRINTF_OBJ_258(iVar1,(int)*(char *)(iVar1 + 2));
      return iVar2;
    }
    while (in_stack_0000024c = iVar2 + 1, param_2 - 0x30U < 10) {
      in_stack_00000218 = in_stack_00000218 * 10 + -0x30 + param_2;
      param_2 = (int)*(char *)(iVar2 + 2);
      iVar2 = in_stack_0000024c;
    }
    iVar2 = iVar1;
    if (-1 < in_stack_00000218) {
      in_stack_00000210 = in_stack_00000210 | 0x10;
    }
  }
  unaff_s1 = (int *)&stack0x00000210;
  if ((in_stack_00000210 & 1) != 0) {
    in_stack_00000210 = in_stack_00000210 & 0xfffffff7;
  }
  switch(param_2) {
  case 0x4c:
    iVar2 = SPRINTF_OBJ_29C(iVar2,(int)*(char *)(in_stack_0000024c + 1));
    return iVar2;
  default:
    if (param_2 != 0x25) goto SPRINTF_OBJ_84C;
    goto SPRINTF_OBJ_794;
  case 99:
    iVar2 = SPRINTF_OBJ_7A0();
    return iVar2;
  case 100:
  case 0x69:
    piVar4 = *in_stack_00000220;
    if ((in_stack_00000210 >> 5 & 1) != 0) {
      piVar4 = (int *)(int)(short)piVar4;
    }
    if ((int)piVar4 < 0) {
      iVar2 = SPRINTF_OBJ_390(-(int)piVar4);
      return iVar2;
    }
    if ((in_stack_00000210 >> 1 & 1) != 0) {
      iVar2 = SPRINTF_OBJ_390();
      return iVar2;
    }
    break;
  case 0x68:
    iVar2 = SPRINTF_OBJ_2E4();
    return iVar2;
  case 0x6c:
    iVar2 = SPRINTF_OBJ_2E4();
    return iVar2;
  case 0x6e:
    if ((in_stack_00000210 >> 5 & 1) != 0) {
      *(short *)*in_stack_00000220 = (short)unaff_s2;
      iVar2 = SPRINTF_OBJ_82C();
      return iVar2;
    }
    **in_stack_00000220 = unaff_s2;
    iVar2 = SPRINTF_OBJ_82C();
    return iVar2;
  case 0x6f:
    piVar4 = *in_stack_00000220;
    in_stack_00000220 = in_stack_00000220 + 1;
    if ((in_stack_00000210 >> 5 & 1) != 0) {
      piVar4 = (int *)((uint)piVar4 & 0xffff);
    }
    if ((in_stack_00000210 >> 4 & 1) == 0) {
      if ((in_stack_00000210 >> 3 & 1) != 0) {
        in_stack_00000218 = in_stack_00000214;
      }
      if (in_stack_00000218 < 1) {
        in_stack_00000218 = 1;
      }
    }
    uVar6 = 0;
    for (; piVar4 != (int *)0x0; piVar4 = (int *)((uint)piVar4 >> 3)) {
      unaff_s1 = (int *)((int)unaff_s1 + -1);
      *(byte *)unaff_s1 = ((byte)piVar4 & 7) + 0x30;
      uVar6 = uVar6 + 1;
    }
    if ((((in_stack_00000210 >> 2 & 1) != 0) && (uVar6 != 0)) && (*(byte *)unaff_s1 != 0x30)) {
      unaff_s1 = (int *)((int)unaff_s1 + -1);
      *(byte *)unaff_s1 = 0x30;
      uVar6 = uVar6 + 1;
    }
    if ((int)uVar6 < in_stack_00000218) {
      do {
        unaff_s1 = (int *)((int)unaff_s1 + -1);
        *(byte *)unaff_s1 = 0x30;
        uVar6 = uVar6 + 1;
      } while ((int)uVar6 < in_stack_00000218);
      iVar2 = SPRINTF_OBJ_7A0();
      return iVar2;
    }
    goto code_r0x800af098;
  case 0x70:
  case 0x58:
    iVar2 = SPRINTF_OBJ_5A4();
    return iVar2;
  case 0x73:
    goto SPRINTF_OBJ_6C8;
  case 0x75:
    piVar4 = *in_stack_00000220;
    if ((in_stack_00000210 >> 5 & 1) != 0) {
      piVar4 = (int *)((uint)piVar4 & 0xffff);
    }
    in_stack_00000210 = in_stack_00000210 & 0xff;
    break;
  case 0x78:
    goto SPRINTF_OBJ_59C;
  }
  in_stack_00000220 = in_stack_00000220 + 1;
  bVar7 = (byte)(in_stack_00000210 >> 8);
  if ((in_stack_00000210 >> 4 & 1) == 0) {
    if (((in_stack_00000210 >> 3 & 1) != 0) && (in_stack_00000218 = in_stack_00000214, bVar7 != 0))
    {
      in_stack_00000218 = in_stack_00000214 + -1;
    }
    if (in_stack_00000218 < 1) {
      in_stack_00000218 = 1;
    }
  }
  uVar6 = 0;
  while (piVar4 != (int *)0x0) {
    unaff_s1 = (int *)((int)unaff_s1 + -1);
    uVar6 = uVar6 + 1;
    *(byte *)unaff_s1 = (char)piVar4 + (char)(int *)((uint)piVar4 / 10) * -10 + 0x30;
    piVar4 = (int *)((uint)piVar4 / 10);
  }
  for (; (int)uVar6 < in_stack_00000218; uVar6 = uVar6 + 1) {
    unaff_s1 = (int *)((int)unaff_s1 + -1);
    *(byte *)unaff_s1 = 0x30;
  }
  if (bVar7 != 0) {
    *(byte *)((int)unaff_s1 + -1) = bVar7;
    iVar2 = SPRINTF_OBJ_7A0();
    return iVar2;
  }
  goto code_r0x800af098;
SPRINTF_OBJ_59C:
  param_4 = s_0123456789abcdef_80025648;
  goto code_r0x800aee9c;
SPRINTF_OBJ_6C8:
  unaff_s1 = *in_stack_00000220;
  in_stack_00000220 = in_stack_00000220 + 1;
  if ((in_stack_00000210 >> 2 & 1) == 0) {
    if ((in_stack_00000210 >> 4 & 1) == 0) {
      resident_entry_800adef8(unaff_s1);
      iVar2 = SPRINTF_OBJ_7A0();
      return iVar2;
    }
    pvVar3 = memchr((uchar *)unaff_s1,'\0',in_stack_00000218);
    uVar6 = (int)pvVar3 - (int)unaff_s1;
    if (pvVar3 == (void *)0x0) {
      iVar2 = SPRINTF_OBJ_7A0();
      return iVar2;
    }
  }
  else {
    uVar6 = (uint)*(byte *)unaff_s1;
    unaff_s1 = (int *)((int)unaff_s1 + 1);
    if (((in_stack_00000210 >> 4 & 1) != 0) && (in_stack_00000218 < (int)uVar6)) {
      iVar2 = SPRINTF_OBJ_7A0();
      return iVar2;
    }
  }
  goto code_r0x800af098;
}



/* 800aefa0 */
/* existing catalogue symbol. invokes SPRINTF_OBJ_7A0 */


void SPRINTF_OBJ_6A8(void)

{
  int unaff_s1;
  undefined *in_stack_00000220;
  
  *(undefined *)(unaff_s1 + -1) = *in_stack_00000220;
  SPRINTF_OBJ_7A0();
  return;
}



/* 800aefc0 */
/* existing catalogue symbol. switch dispatch / loop / invokes SPRINTF_OBJ_1BC, SPRINTF_OBJ_258, SPRINTF_OBJ_29C, SPRINTF_OBJ_2E4, SPRINTF_OBJ_390, SPRINTF_OBJ_5A4, SPRINTF_OBJ_7A0, SPRINTF_OBJ_82C, memchr, memmove */


int SPRINTF_OBJ_6C8(void)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  int iVar4;
  int *piVar5;
  uchar *puVar6;
  uint uVar7;
  int *piVar8;
  int unaff_s2;
  int unaff_s3;
  int unaff_s4;
  int unaff_s5;
  int unaff_s6;
  byte bVar9;
  uint in_stack_00000210;
  int in_stack_00000214;
  int in_stack_00000218;
  int **in_stack_00000220;
  int in_stack_0000024c;
  
code_r0x800aefc0:
  piVar8 = *in_stack_00000220;
  in_stack_00000220 = in_stack_00000220 + 1;
  if ((in_stack_00000210 >> 2 & 1) == 0) {
    if ((in_stack_00000210 >> 4 & 1) == 0) {
      resident_entry_800adef8(piVar8);
      iVar2 = SPRINTF_OBJ_7A0();
      return iVar2;
    }
    pvVar3 = memchr((uchar *)piVar8,'\0',in_stack_00000218);
    uVar7 = (int)pvVar3 - (int)piVar8;
    if (pvVar3 == (void *)0x0) {
      iVar2 = SPRINTF_OBJ_7A0();
      return iVar2;
    }
  }
  else {
    uVar7 = (uint)*(byte *)piVar8;
    piVar8 = (int *)((int)piVar8 + 1);
    if (((in_stack_00000210 >> 4 & 1) != 0) && (in_stack_00000218 < (int)uVar7)) {
      iVar2 = SPRINTF_OBJ_7A0();
      return iVar2;
    }
  }
code_r0x800af098:
  puVar6 = (uchar *)(unaff_s3 + unaff_s2);
  if (((int)uVar7 < in_stack_00000214) && ((in_stack_00000210 & 1) == 0)) {
    do {
      *(char *)(unaff_s3 + unaff_s2) = (char)unaff_s4;
      in_stack_00000214 = in_stack_00000214 + -1;
      unaff_s2 = unaff_s2 + 1;
    } while ((int)uVar7 < in_stack_00000214);
    puVar6 = (uchar *)(unaff_s3 + unaff_s2);
  }
  memmove(puVar6,(uchar *)piVar8,uVar7);
  unaff_s2 = unaff_s2 + uVar7;
  for (; (int)uVar7 < in_stack_00000214; uVar7 = uVar7 + 1) {
    *(char *)(unaff_s3 + unaff_s2) = (char)unaff_s4;
    unaff_s2 = unaff_s2 + 1;
  }
  iVar2 = (int)*(char *)(in_stack_0000024c + 1);
  if (iVar2 == 0) {
SPRINTF_OBJ_84C:
    *(undefined *)(unaff_s3 + unaff_s2) = 0;
    return unaff_s2;
  }
  if (iVar2 != 0x25) {
SPRINTF_OBJ_794:
    *(char *)(unaff_s3 + unaff_s2) = (char)iVar2;
    iVar2 = SPRINTF_OBJ_82C();
    return iVar2;
  }
  in_stack_00000210 = DAT_800bcaf4;
  iVar4 = in_stack_0000024c + 1;
  while( true ) {
    while( true ) {
      while( true ) {
        while( true ) {
          while( true ) {
            iVar1 = iVar4 + 1;
            iVar2 = (int)*(char *)(iVar4 + 1);
            if (iVar2 != unaff_s5) break;
            in_stack_00000210 = in_stack_00000210 | 1;
            iVar4 = iVar1;
          }
          if (iVar2 != unaff_s6) break;
          in_stack_00000210 = in_stack_00000210 | 2;
          iVar4 = iVar1;
        }
        if (iVar2 != unaff_s4) break;
        in_stack_00000210 = (uint)CONCAT11(*(char *)(iVar4 + 1),(char)in_stack_00000210);
        iVar4 = iVar1;
      }
      if (iVar2 != 0x23) break;
      in_stack_00000210 = in_stack_00000210 | 4;
      iVar4 = iVar1;
    }
    if (iVar2 != 0x30) break;
    in_stack_00000210 = in_stack_00000210 | 8;
    iVar4 = iVar1;
  }
  in_stack_00000214 = DAT_800bcaf8;
  if (iVar2 == 0x2a) {
    iVar2 = SPRINTF_OBJ_1BC(*in_stack_00000220,(int)*(char *)(iVar4 + 2));
    return iVar2;
  }
  while (iVar2 - 0x30U < 10) {
    in_stack_00000214 = in_stack_00000214 * 10 + -0x30 + iVar2;
    iVar2 = (int)*(char *)(iVar1 + 1);
    iVar1 = iVar1 + 1;
  }
  iVar4 = 0x23;
  in_stack_00000218 = DAT_800bcafc;
  in_stack_0000024c = iVar1;
  if (iVar2 == 0x2e) {
    iVar2 = (int)*(char *)(iVar1 + 1);
    iVar4 = iVar1;
    if (iVar2 == 0x2a) {
      iVar2 = SPRINTF_OBJ_258(iVar1,(int)*(char *)(iVar1 + 2));
      return iVar2;
    }
    while (in_stack_0000024c = iVar4 + 1, iVar2 - 0x30U < 10) {
      in_stack_00000218 = in_stack_00000218 * 10 + -0x30 + iVar2;
      iVar2 = (int)*(char *)(iVar4 + 2);
      iVar4 = in_stack_0000024c;
    }
    iVar4 = iVar1;
    if (-1 < in_stack_00000218) {
      in_stack_00000210 = in_stack_00000210 | 0x10;
    }
  }
  piVar8 = (int *)&stack0x00000210;
  if ((in_stack_00000210 & 1) != 0) {
    in_stack_00000210 = in_stack_00000210 & 0xfffffff7;
  }
  switch(iVar2) {
  case 0x4c:
    iVar2 = SPRINTF_OBJ_29C(iVar4,(int)*(char *)(in_stack_0000024c + 1));
    return iVar2;
  default:
    if (iVar2 != 0x25) goto SPRINTF_OBJ_84C;
    goto SPRINTF_OBJ_794;
  case 99:
    iVar2 = SPRINTF_OBJ_7A0();
    return iVar2;
  case 100:
  case 0x69:
    piVar5 = *in_stack_00000220;
    if ((in_stack_00000210 >> 5 & 1) != 0) {
      piVar5 = (int *)(int)(short)piVar5;
    }
    if ((int)piVar5 < 0) {
      iVar2 = SPRINTF_OBJ_390(-(int)piVar5);
      return iVar2;
    }
    if ((in_stack_00000210 >> 1 & 1) != 0) {
      iVar2 = SPRINTF_OBJ_390();
      return iVar2;
    }
    break;
  case 0x68:
    iVar2 = SPRINTF_OBJ_2E4();
    return iVar2;
  case 0x6c:
    iVar2 = SPRINTF_OBJ_2E4();
    return iVar2;
  case 0x6e:
    if ((in_stack_00000210 >> 5 & 1) != 0) {
      *(short *)*in_stack_00000220 = (short)unaff_s2;
      iVar2 = SPRINTF_OBJ_82C();
      return iVar2;
    }
    **in_stack_00000220 = unaff_s2;
    iVar2 = SPRINTF_OBJ_82C();
    return iVar2;
  case 0x6f:
    piVar5 = *in_stack_00000220;
    in_stack_00000220 = in_stack_00000220 + 1;
    if ((in_stack_00000210 >> 5 & 1) != 0) {
      piVar5 = (int *)((uint)piVar5 & 0xffff);
    }
    if ((in_stack_00000210 >> 4 & 1) == 0) {
      if ((in_stack_00000210 >> 3 & 1) != 0) {
        in_stack_00000218 = in_stack_00000214;
      }
      if (in_stack_00000218 < 1) {
        in_stack_00000218 = 1;
      }
    }
    uVar7 = 0;
    for (; piVar5 != (int *)0x0; piVar5 = (int *)((uint)piVar5 >> 3)) {
      piVar8 = (int *)((int)piVar8 + -1);
      *(byte *)piVar8 = ((byte)piVar5 & 7) + 0x30;
      uVar7 = uVar7 + 1;
    }
    if ((((in_stack_00000210 >> 2 & 1) != 0) && (uVar7 != 0)) && (*(byte *)piVar8 != 0x30)) {
      piVar8 = (int *)((int)piVar8 + -1);
      *(byte *)piVar8 = 0x30;
      uVar7 = uVar7 + 1;
    }
    if ((int)uVar7 < in_stack_00000218) {
      do {
        piVar8 = (int *)((int)piVar8 + -1);
        *(byte *)piVar8 = 0x30;
        uVar7 = uVar7 + 1;
      } while ((int)uVar7 < in_stack_00000218);
      iVar2 = SPRINTF_OBJ_7A0();
      return iVar2;
    }
    goto code_r0x800af098;
  case 0x70:
  case 0x58:
    iVar2 = SPRINTF_OBJ_5A4();
    return iVar2;
  case 0x73:
    goto code_r0x800aefc0;
  case 0x75:
    piVar5 = *in_stack_00000220;
    if ((in_stack_00000210 >> 5 & 1) != 0) {
      piVar5 = (int *)((uint)piVar5 & 0xffff);
    }
    in_stack_00000210 = in_stack_00000210 & 0xff;
    break;
  case 0x78:
    goto SPRINTF_OBJ_59C;
  }
  in_stack_00000220 = in_stack_00000220 + 1;
  bVar9 = (byte)(in_stack_00000210 >> 8);
  if ((in_stack_00000210 >> 4 & 1) == 0) {
    if (((in_stack_00000210 >> 3 & 1) != 0) && (in_stack_00000218 = in_stack_00000214, bVar9 != 0))
    {
      in_stack_00000218 = in_stack_00000214 + -1;
    }
    if (in_stack_00000218 < 1) {
      in_stack_00000218 = 1;
    }
  }
  uVar7 = 0;
  while (piVar5 != (int *)0x0) {
    piVar8 = (int *)((int)piVar8 + -1);
    uVar7 = uVar7 + 1;
    *(byte *)piVar8 = (char)piVar5 + (char)(int *)((uint)piVar5 / 10) * -10 + 0x30;
    piVar5 = (int *)((uint)piVar5 / 10);
  }
  for (; (int)uVar7 < in_stack_00000218; uVar7 = uVar7 + 1) {
    piVar8 = (int *)((int)piVar8 + -1);
    *(byte *)piVar8 = 0x30;
  }
  if (bVar9 != 0) {
    *(byte *)((int)piVar8 + -1) = bVar9;
    iVar2 = SPRINTF_OBJ_7A0();
    return iVar2;
  }
  goto code_r0x800af098;
SPRINTF_OBJ_59C:
  piVar5 = *in_stack_00000220;
  in_stack_00000220 = in_stack_00000220 + 1;
  if ((in_stack_00000210 >> 5 & 1) != 0) {
    piVar5 = (int *)((uint)piVar5 & 0xffff);
  }
  if ((in_stack_00000210 >> 4 & 1) == 0) {
    if (((in_stack_00000210 >> 3 & 1) != 0) &&
       (in_stack_00000218 = in_stack_00000214, (in_stack_00000210 >> 2 & 1) != 0)) {
      in_stack_00000218 = in_stack_00000214 + -2;
    }
    if (in_stack_00000218 < 1) {
      in_stack_00000218 = 1;
    }
  }
  uVar7 = 0;
  for (; piVar5 != (int *)0x0; piVar5 = (int *)((uint)piVar5 >> 4)) {
    piVar8 = (int *)((int)piVar8 + -1);
    uVar7 = uVar7 + 1;
    *(char *)piVar8 = s_0123456789abcdef_80025648[(uint)piVar5 & 0xf];
  }
  for (; (int)uVar7 < in_stack_00000218; uVar7 = uVar7 + 1) {
    piVar8 = (int *)((int)piVar8 + -1);
    *(byte *)piVar8 = 0x30;
  }
  if ((in_stack_00000210 >> 2 & 1) != 0) {
    *(byte *)((int)piVar8 + -1) = (byte)iVar2;
    *(byte *)((int)piVar8 + -2) = 0x30;
    iVar2 = SPRINTF_OBJ_7A0();
    return iVar2;
  }
  goto code_r0x800af098;
}



/* 800af04c */
/* existing catalogue symbol. invokes SPRINTF_OBJ_82C */


void SPRINTF_OBJ_754(void)

{
  undefined4 unaff_s2;
  uint in_stack_00000210;
  undefined4 *in_stack_00000220;
  
  if ((in_stack_00000210 >> 5 & 1) != 0) {
    *(short *)(undefined4 *)*in_stack_00000220 = (short)unaff_s2;
    SPRINTF_OBJ_82C();
    return;
  }
  *(undefined4 *)*in_stack_00000220 = unaff_s2;
  SPRINTF_OBJ_82C();
  return;
}



/* 800af080 */
/* existing catalogue symbol. invokes SPRINTF_OBJ_82C */


void SPRINTF_OBJ_788(undefined4 param_1,int param_2)

{
  int unaff_s2;
  int unaff_s3;
  
  if (param_2 == 0x25) {
    *(undefined *)(unaff_s3 + unaff_s2) = 0x25;
    SPRINTF_OBJ_82C();
    return;
  }
  *(undefined *)(unaff_s3 + unaff_s2) = 0;
  return;
}



/* 800af098 */
/* existing catalogue symbol. switch dispatch / loop / invokes SPRINTF_OBJ_1BC, SPRINTF_OBJ_258, SPRINTF_OBJ_29C, SPRINTF_OBJ_2E4, SPRINTF_OBJ_390, SPRINTF_OBJ_5A4, SPRINTF_OBJ_7A0, SPRINTF_OBJ_82C, memchr, memmove */


int SPRINTF_OBJ_7A0(void)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  int iVar4;
  int *piVar5;
  uchar *puVar6;
  int iVar7;
  uint unaff_s0;
  int *unaff_s1;
  int unaff_s2;
  int unaff_s3;
  int unaff_s4;
  int unaff_s5;
  int unaff_s6;
  byte bVar8;
  uint in_stack_00000210;
  int in_stack_00000214;
  int **in_stack_00000220;
  int in_stack_0000024c;
  
code_r0x800af098:
  puVar6 = (uchar *)(unaff_s3 + unaff_s2);
  if (((int)unaff_s0 < in_stack_00000214) && ((in_stack_00000210 & 1) == 0)) {
    do {
      *(char *)(unaff_s3 + unaff_s2) = (char)unaff_s4;
      in_stack_00000214 = in_stack_00000214 + -1;
      unaff_s2 = unaff_s2 + 1;
    } while ((int)unaff_s0 < in_stack_00000214);
    puVar6 = (uchar *)(unaff_s3 + unaff_s2);
  }
  memmove(puVar6,(uchar *)unaff_s1,unaff_s0);
  unaff_s2 = unaff_s2 + unaff_s0;
  for (; (int)unaff_s0 < in_stack_00000214; unaff_s0 = unaff_s0 + 1) {
                    /* Possible PsyQ macro: setPolyF3() */
    *(char *)(unaff_s3 + unaff_s2) = (char)unaff_s4;
    unaff_s2 = unaff_s2 + 1;
  }
  iVar7 = (int)*(char *)(in_stack_0000024c + 1);
  if (iVar7 == 0) {
SPRINTF_OBJ_84C:
    *(undefined *)(unaff_s3 + unaff_s2) = 0;
    return unaff_s2;
  }
  if (iVar7 != 0x25) {
SPRINTF_OBJ_794:
    *(char *)(unaff_s3 + unaff_s2) = (char)iVar7;
    iVar7 = SPRINTF_OBJ_82C();
    return iVar7;
  }
  in_stack_00000210 = DAT_800bcaf4;
  iVar4 = in_stack_0000024c + 1;
  while( true ) {
    while( true ) {
      while( true ) {
        while( true ) {
          while( true ) {
            iVar1 = iVar4 + 1;
            iVar7 = (int)*(char *)(iVar4 + 1);
            if (iVar7 != unaff_s5) break;
            in_stack_00000210 = in_stack_00000210 | 1;
            iVar4 = iVar1;
          }
          if (iVar7 != unaff_s6) break;
          in_stack_00000210 = in_stack_00000210 | 2;
          iVar4 = iVar1;
        }
        if (iVar7 != unaff_s4) break;
        in_stack_00000210 = (uint)CONCAT11(*(char *)(iVar4 + 1),(char)in_stack_00000210);
        iVar4 = iVar1;
      }
      if (iVar7 != 0x23) break;
      in_stack_00000210 = in_stack_00000210 | 4;
      iVar4 = iVar1;
    }
    if (iVar7 != 0x30) break;
    in_stack_00000210 = in_stack_00000210 | 8;
    iVar4 = iVar1;
  }
  in_stack_00000214 = DAT_800bcaf8;
  if (iVar7 == 0x2a) {
    iVar7 = SPRINTF_OBJ_1BC(*in_stack_00000220,(int)*(char *)(iVar4 + 2));
    return iVar7;
  }
  while (iVar7 - 0x30U < 10) {
    in_stack_00000214 = in_stack_00000214 * 10 + -0x30 + iVar7;
    iVar7 = (int)*(char *)(iVar1 + 1);
    iVar1 = iVar1 + 1;
  }
  iVar4 = 0x23;
  iVar2 = DAT_800bcafc;
  in_stack_0000024c = iVar1;
  if (iVar7 == 0x2e) {
    iVar7 = (int)*(char *)(iVar1 + 1);
    iVar4 = iVar1;
    if (iVar7 == 0x2a) {
      iVar7 = SPRINTF_OBJ_258(iVar1,(int)*(char *)(iVar1 + 2));
      return iVar7;
    }
    while (in_stack_0000024c = iVar4 + 1, iVar7 - 0x30U < 10) {
      iVar2 = iVar2 * 10 + -0x30 + iVar7;
      iVar7 = (int)*(char *)(iVar4 + 2);
      iVar4 = in_stack_0000024c;
    }
    iVar4 = iVar1;
    if (-1 < iVar2) {
      in_stack_00000210 = in_stack_00000210 | 0x10;
    }
  }
  unaff_s1 = (int *)&stack0x00000210;
  if ((in_stack_00000210 & 1) != 0) {
    in_stack_00000210 = in_stack_00000210 & 0xfffffff7;
  }
  switch(iVar7) {
  case 0x4c:
    iVar7 = SPRINTF_OBJ_29C(iVar4,(int)*(char *)(in_stack_0000024c + 1));
    return iVar7;
  default:
    if (iVar7 != 0x25) goto SPRINTF_OBJ_84C;
    goto SPRINTF_OBJ_794;
  case 99:
    iVar7 = SPRINTF_OBJ_7A0();
    return iVar7;
  case 100:
  case 0x69:
    piVar5 = *in_stack_00000220;
    if ((in_stack_00000210 >> 5 & 1) != 0) {
      piVar5 = (int *)(int)(short)piVar5;
    }
    if ((int)piVar5 < 0) {
      iVar7 = SPRINTF_OBJ_390(-(int)piVar5);
      return iVar7;
    }
    if ((in_stack_00000210 >> 1 & 1) != 0) {
      iVar7 = SPRINTF_OBJ_390();
      return iVar7;
    }
    break;
  case 0x68:
    iVar7 = SPRINTF_OBJ_2E4();
    return iVar7;
  case 0x6c:
    iVar7 = SPRINTF_OBJ_2E4();
    return iVar7;
  case 0x6e:
    if ((in_stack_00000210 >> 5 & 1) != 0) {
      *(short *)*in_stack_00000220 = (short)unaff_s2;
      iVar7 = SPRINTF_OBJ_82C();
      return iVar7;
    }
    **in_stack_00000220 = unaff_s2;
    iVar7 = SPRINTF_OBJ_82C();
    return iVar7;
  case 0x6f:
    piVar5 = *in_stack_00000220;
    in_stack_00000220 = in_stack_00000220 + 1;
    if ((in_stack_00000210 >> 5 & 1) != 0) {
      piVar5 = (int *)((uint)piVar5 & 0xffff);
    }
    if ((in_stack_00000210 >> 4 & 1) == 0) {
      if ((in_stack_00000210 >> 3 & 1) != 0) {
        iVar2 = in_stack_00000214;
      }
      if (iVar2 < 1) {
        iVar2 = 1;
      }
    }
    unaff_s0 = 0;
    for (; piVar5 != (int *)0x0; piVar5 = (int *)((uint)piVar5 >> 3)) {
      unaff_s1 = (int *)((int)unaff_s1 + -1);
      *(byte *)unaff_s1 = ((byte)piVar5 & 7) + 0x30;
      unaff_s0 = unaff_s0 + 1;
    }
    if ((((in_stack_00000210 >> 2 & 1) != 0) && (unaff_s0 != 0)) && (*(byte *)unaff_s1 != 0x30)) {
      unaff_s1 = (int *)((int)unaff_s1 + -1);
      *(byte *)unaff_s1 = 0x30;
      unaff_s0 = unaff_s0 + 1;
    }
    if ((int)unaff_s0 < iVar2) {
      do {
        unaff_s1 = (int *)((int)unaff_s1 + -1);
        *(byte *)unaff_s1 = 0x30;
        unaff_s0 = unaff_s0 + 1;
      } while ((int)unaff_s0 < iVar2);
      iVar7 = SPRINTF_OBJ_7A0();
      return iVar7;
    }
    goto code_r0x800af098;
  case 0x70:
  case 0x58:
    iVar7 = SPRINTF_OBJ_5A4();
    return iVar7;
  case 0x73:
    unaff_s1 = *in_stack_00000220;
    in_stack_00000220 = in_stack_00000220 + 1;
    if ((in_stack_00000210 >> 2 & 1) == 0) {
      if ((in_stack_00000210 >> 4 & 1) == 0) {
        resident_entry_800adef8(unaff_s1);
        iVar7 = SPRINTF_OBJ_7A0();
        return iVar7;
      }
      pvVar3 = memchr((uchar *)unaff_s1,'\0',iVar2);
      unaff_s0 = (int)pvVar3 - (int)unaff_s1;
      if (pvVar3 == (void *)0x0) {
        iVar7 = SPRINTF_OBJ_7A0();
        return iVar7;
      }
    }
    else {
      unaff_s0 = (uint)*(byte *)unaff_s1;
      unaff_s1 = (int *)((int)unaff_s1 + 1);
      if (((in_stack_00000210 >> 4 & 1) != 0) && (iVar2 < (int)unaff_s0)) {
        iVar7 = SPRINTF_OBJ_7A0();
        return iVar7;
      }
    }
    goto code_r0x800af098;
  case 0x75:
    piVar5 = *in_stack_00000220;
    if ((in_stack_00000210 >> 5 & 1) != 0) {
      piVar5 = (int *)((uint)piVar5 & 0xffff);
    }
    in_stack_00000210 = in_stack_00000210 & 0xff;
    break;
  case 0x78:
    goto SPRINTF_OBJ_59C;
  }
  in_stack_00000220 = in_stack_00000220 + 1;
  bVar8 = (byte)(in_stack_00000210 >> 8);
  if ((in_stack_00000210 >> 4 & 1) == 0) {
    if (((in_stack_00000210 >> 3 & 1) != 0) && (iVar2 = in_stack_00000214, bVar8 != 0)) {
      iVar2 = in_stack_00000214 + -1;
    }
    if (iVar2 < 1) {
      iVar2 = 1;
    }
  }
  unaff_s0 = 0;
  while (piVar5 != (int *)0x0) {
    unaff_s1 = (int *)((int)unaff_s1 + -1);
    unaff_s0 = unaff_s0 + 1;
    *(byte *)unaff_s1 = (char)piVar5 + (char)(int *)((uint)piVar5 / 10) * -10 + 0x30;
    piVar5 = (int *)((uint)piVar5 / 10);
  }
  for (; (int)unaff_s0 < iVar2; unaff_s0 = unaff_s0 + 1) {
    unaff_s1 = (int *)((int)unaff_s1 + -1);
    *(byte *)unaff_s1 = 0x30;
  }
  if (bVar8 != 0) {
    *(byte *)((int)unaff_s1 + -1) = bVar8;
    iVar7 = SPRINTF_OBJ_7A0();
    return iVar7;
  }
  goto code_r0x800af098;
SPRINTF_OBJ_59C:
  piVar5 = *in_stack_00000220;
  in_stack_00000220 = in_stack_00000220 + 1;
  if ((in_stack_00000210 >> 5 & 1) != 0) {
    piVar5 = (int *)((uint)piVar5 & 0xffff);
  }
  if ((in_stack_00000210 >> 4 & 1) == 0) {
    if (((in_stack_00000210 >> 3 & 1) != 0) &&
       (iVar2 = in_stack_00000214, (in_stack_00000210 >> 2 & 1) != 0)) {
      iVar2 = in_stack_00000214 + -2;
    }
    if (iVar2 < 1) {
      iVar2 = 1;
    }
  }
  unaff_s0 = 0;
  for (; piVar5 != (int *)0x0; piVar5 = (int *)((uint)piVar5 >> 4)) {
    unaff_s1 = (int *)((int)unaff_s1 + -1);
    unaff_s0 = unaff_s0 + 1;
    *(char *)unaff_s1 = s_0123456789abcdef_80025648[(uint)piVar5 & 0xf];
  }
  for (; (int)unaff_s0 < iVar2; unaff_s0 = unaff_s0 + 1) {
    unaff_s1 = (int *)((int)unaff_s1 + -1);
    *(byte *)unaff_s1 = 0x30;
  }
  if ((in_stack_00000210 >> 2 & 1) != 0) {
    *(byte *)((int)unaff_s1 + -1) = (byte)iVar7;
    *(byte *)((int)unaff_s1 + -2) = 0x30;
    iVar7 = SPRINTF_OBJ_7A0();
    return iVar7;
  }
  goto code_r0x800af098;
}



/* 800af124 */
/* existing catalogue symbol. switch dispatch / loop / invokes SPRINTF_OBJ_1BC, SPRINTF_OBJ_258, SPRINTF_OBJ_29C, SPRINTF_OBJ_2E4, SPRINTF_OBJ_390, SPRINTF_OBJ_5A4, SPRINTF_OBJ_7A0, SPRINTF_OBJ_82C, memchr, memmove */


int SPRINTF_OBJ_82C(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  void *pvVar5;
  int iVar6;
  int *piVar7;
  uchar *puVar8;
  int iVar9;
  uint uVar10;
  int *piVar11;
  int unaff_s2;
  int unaff_s3;
  int unaff_s4;
  int unaff_s5;
  int unaff_s6;
  byte bVar12;
  int **in_stack_00000220;
  int in_stack_0000024c;
  
  while( true ) {
    iVar9 = (int)*(char *)(in_stack_0000024c + 1);
    if (iVar9 == 0) break;
    if (iVar9 != 0x25) {
SPRINTF_OBJ_794:
      *(char *)(unaff_s3 + unaff_s2) = (char)iVar9;
      iVar9 = SPRINTF_OBJ_82C();
      return iVar9;
    }
    uVar2 = DAT_800bcaf4;
    iVar6 = in_stack_0000024c + 1;
    while( true ) {
      while( true ) {
        while( true ) {
          while( true ) {
            while( true ) {
              iVar1 = iVar6 + 1;
              iVar9 = (int)*(char *)(iVar6 + 1);
              if (iVar9 != unaff_s5) break;
              uVar2 = uVar2 | 1;
              iVar6 = iVar1;
            }
            if (iVar9 != unaff_s6) break;
            uVar2 = uVar2 | 2;
            iVar6 = iVar1;
          }
          if (iVar9 != unaff_s4) break;
          uVar2 = (uint)CONCAT11(*(char *)(iVar6 + 1),(char)uVar2);
          iVar6 = iVar1;
        }
        if (iVar9 != 0x23) break;
        uVar2 = uVar2 | 4;
        iVar6 = iVar1;
      }
      if (iVar9 != 0x30) break;
      uVar2 = uVar2 | 8;
      iVar6 = iVar1;
    }
    iVar3 = DAT_800bcaf8;
    if (iVar9 == 0x2a) {
      iVar9 = SPRINTF_OBJ_1BC(*in_stack_00000220,(int)*(char *)(iVar6 + 2));
      return iVar9;
    }
    while (iVar9 - 0x30U < 10) {
      iVar3 = iVar3 * 10 + -0x30 + iVar9;
      iVar9 = (int)*(char *)(iVar1 + 1);
      iVar1 = iVar1 + 1;
    }
    iVar6 = 0x23;
    iVar4 = DAT_800bcafc;
    in_stack_0000024c = iVar1;
    if (iVar9 == 0x2e) {
      iVar9 = (int)*(char *)(iVar1 + 1);
      iVar6 = iVar1;
      if (iVar9 == 0x2a) {
        iVar9 = SPRINTF_OBJ_258(iVar1,(int)*(char *)(iVar1 + 2));
        return iVar9;
      }
      while (in_stack_0000024c = iVar6 + 1, iVar9 - 0x30U < 10) {
        iVar4 = iVar4 * 10 + -0x30 + iVar9;
        iVar9 = (int)*(char *)(iVar6 + 2);
        iVar6 = in_stack_0000024c;
      }
      iVar6 = iVar1;
      if (-1 < iVar4) {
        uVar2 = uVar2 | 0x10;
      }
    }
    piVar11 = (int *)&stack0x00000210;
    if ((uVar2 & 1) != 0) {
      uVar2 = uVar2 & 0xfffffff7;
    }
    switch(iVar9) {
    case 0x4c:
      iVar9 = SPRINTF_OBJ_29C(iVar6,(int)*(char *)(in_stack_0000024c + 1));
      return iVar9;
    default:
      if (iVar9 == 0x25) goto SPRINTF_OBJ_794;
      goto SPRINTF_OBJ_84C;
    case 99:
      iVar9 = SPRINTF_OBJ_7A0();
      return iVar9;
    case 100:
    case 0x69:
      piVar7 = *in_stack_00000220;
      if ((uVar2 >> 5 & 1) != 0) {
        piVar7 = (int *)(int)(short)piVar7;
      }
      if ((int)piVar7 < 0) {
        iVar9 = SPRINTF_OBJ_390(-(int)piVar7);
        return iVar9;
      }
      if ((uVar2 >> 1 & 1) != 0) {
        iVar9 = SPRINTF_OBJ_390();
        return iVar9;
      }
      goto code_r0x800aec88;
    case 0x68:
      iVar9 = SPRINTF_OBJ_2E4();
      return iVar9;
    case 0x6c:
      iVar9 = SPRINTF_OBJ_2E4();
      return iVar9;
    case 0x6e:
      if ((uVar2 >> 5 & 1) != 0) {
        *(short *)*in_stack_00000220 = (short)unaff_s2;
        iVar9 = SPRINTF_OBJ_82C();
        return iVar9;
      }
      **in_stack_00000220 = unaff_s2;
      iVar9 = SPRINTF_OBJ_82C();
      return iVar9;
    case 0x6f:
      piVar7 = *in_stack_00000220;
      in_stack_00000220 = in_stack_00000220 + 1;
      if ((uVar2 >> 5 & 1) != 0) {
        piVar7 = (int *)((uint)piVar7 & 0xffff);
      }
      if ((uVar2 >> 4 & 1) == 0) {
        if ((uVar2 >> 3 & 1) != 0) {
          iVar4 = iVar3;
        }
        if (iVar4 < 1) {
          iVar4 = 1;
        }
      }
      uVar10 = 0;
      for (; piVar7 != (int *)0x0; piVar7 = (int *)((uint)piVar7 >> 3)) {
        piVar11 = (int *)((int)piVar11 + -1);
        *(byte *)piVar11 = ((byte)piVar7 & 7) + 0x30;
        uVar10 = uVar10 + 1;
      }
      if ((((uVar2 >> 2 & 1) != 0) && (uVar10 != 0)) && (*(byte *)piVar11 != 0x30)) {
        piVar11 = (int *)((int)piVar11 + -1);
        *(byte *)piVar11 = 0x30;
        uVar10 = uVar10 + 1;
      }
      if ((int)uVar10 < iVar4) {
        do {
          piVar11 = (int *)((int)piVar11 + -1);
          *(byte *)piVar11 = 0x30;
          uVar10 = uVar10 + 1;
        } while ((int)uVar10 < iVar4);
        iVar9 = SPRINTF_OBJ_7A0();
        return iVar9;
      }
      break;
    case 0x70:
    case 0x58:
      iVar9 = SPRINTF_OBJ_5A4();
      return iVar9;
    case 0x73:
      piVar11 = *in_stack_00000220;
      in_stack_00000220 = in_stack_00000220 + 1;
      if ((uVar2 >> 2 & 1) == 0) {
        if ((uVar2 >> 4 & 1) == 0) {
          resident_entry_800adef8(piVar11);
          iVar9 = SPRINTF_OBJ_7A0();
          return iVar9;
        }
        pvVar5 = memchr((uchar *)piVar11,'\0',iVar4);
        uVar10 = (int)pvVar5 - (int)piVar11;
        if (pvVar5 == (void *)0x0) {
          iVar9 = SPRINTF_OBJ_7A0();
          return iVar9;
        }
      }
      else {
        uVar10 = (uint)*(byte *)piVar11;
        piVar11 = (int *)((int)piVar11 + 1);
        if (((uVar2 >> 4 & 1) != 0) && (iVar4 < (int)uVar10)) {
          iVar9 = SPRINTF_OBJ_7A0();
          return iVar9;
        }
      }
      break;
    case 0x75:
      piVar7 = *in_stack_00000220;
      if ((uVar2 >> 5 & 1) != 0) {
        piVar7 = (int *)((uint)piVar7 & 0xffff);
      }
      uVar2 = uVar2 & 0xff;
code_r0x800aec88:
      in_stack_00000220 = in_stack_00000220 + 1;
      bVar12 = (byte)(uVar2 >> 8);
      if ((uVar2 >> 4 & 1) == 0) {
        if (((uVar2 >> 3 & 1) != 0) && (iVar4 = iVar3, bVar12 != 0)) {
          iVar4 = iVar3 + -1;
        }
        if (iVar4 < 1) {
          iVar4 = 1;
        }
      }
      uVar10 = 0;
      while (piVar7 != (int *)0x0) {
        piVar11 = (int *)((int)piVar11 + -1);
        uVar10 = uVar10 + 1;
        *(byte *)piVar11 = (char)piVar7 + (char)(int *)((uint)piVar7 / 10) * -10 + 0x30;
        piVar7 = (int *)((uint)piVar7 / 10);
      }
      for (; (int)uVar10 < iVar4; uVar10 = uVar10 + 1) {
        piVar11 = (int *)((int)piVar11 + -1);
        *(byte *)piVar11 = 0x30;
      }
      if (bVar12 != 0) {
        *(byte *)((int)piVar11 + -1) = bVar12;
        iVar9 = SPRINTF_OBJ_7A0();
        return iVar9;
      }
      break;
    case 0x78:
      piVar7 = *in_stack_00000220;
      in_stack_00000220 = in_stack_00000220 + 1;
      if ((uVar2 >> 5 & 1) != 0) {
        piVar7 = (int *)((uint)piVar7 & 0xffff);
      }
      if ((uVar2 >> 4 & 1) == 0) {
        if (((uVar2 >> 3 & 1) != 0) && (iVar4 = iVar3, (uVar2 >> 2 & 1) != 0)) {
          iVar4 = iVar3 + -2;
        }
        if (iVar4 < 1) {
          iVar4 = 1;
        }
      }
      uVar10 = 0;
      for (; piVar7 != (int *)0x0; piVar7 = (int *)((uint)piVar7 >> 4)) {
        piVar11 = (int *)((int)piVar11 + -1);
        uVar10 = uVar10 + 1;
        *(char *)piVar11 = s_0123456789abcdef_80025648[(uint)piVar7 & 0xf];
      }
      for (; (int)uVar10 < iVar4; uVar10 = uVar10 + 1) {
        piVar11 = (int *)((int)piVar11 + -1);
        *(byte *)piVar11 = 0x30;
      }
      if ((uVar2 >> 2 & 1) != 0) {
        *(byte *)((int)piVar11 + -1) = (byte)iVar9;
        *(byte *)((int)piVar11 + -2) = 0x30;
        iVar9 = SPRINTF_OBJ_7A0();
        return iVar9;
      }
    }
    puVar8 = (uchar *)(unaff_s3 + unaff_s2);
    if (((int)uVar10 < iVar3) && ((uVar2 & 1) == 0)) {
      do {
        *(char *)(unaff_s3 + unaff_s2) = (char)unaff_s4;
        iVar3 = iVar3 + -1;
        unaff_s2 = unaff_s2 + 1;
      } while ((int)uVar10 < iVar3);
      puVar8 = (uchar *)(unaff_s3 + unaff_s2);
    }
    memmove(puVar8,(uchar *)piVar11,uVar10);
    unaff_s2 = unaff_s2 + uVar10;
    for (; (int)uVar10 < iVar3; uVar10 = uVar10 + 1) {
      *(char *)(unaff_s3 + unaff_s2) = (char)unaff_s4;
      unaff_s2 = unaff_s2 + 1;
    }
  }
SPRINTF_OBJ_84C:
  *(undefined *)(unaff_s3 + unaff_s2) = 0;
  return unaff_s2;
}



/* 800af178 */
/* existing catalogue symbol. loop / visible returns param_1 / invokes MEMMOVE_OBJ_64 */


void * memmove(uchar *param_1,uchar *param_2,int param_3)

{
  bool bVar1;
  uchar uVar2;
  void *pvVar3;
  int iVar4;
  
  if (param_1 < param_2) {
    iVar4 = param_3 + -1;
    if (0 < param_3) {
      do {
        uVar2 = *param_2;
        param_2 = param_2 + 1;
        *param_1 = uVar2;
        bVar1 = 0 < iVar4;
        param_1 = param_1 + 1;
        iVar4 = iVar4 + -1;
      } while (bVar1);
    }
  }
  else {
    iVar4 = param_3 + -1;
    if (0 < param_3) {
      do {
        bVar1 = 0 < iVar4;
        param_1[iVar4] = param_2[iVar4];
        iVar4 = iVar4 + -1;
      } while (bVar1);
      pvVar3 = (void *)MEMMOVE_OBJ_64();
      return pvVar3;
    }
  }
  return param_1;
}



/* 800af1dc */
/* existing catalogue symbol. body: return; */


void MEMMOVE_OBJ_64(void)

{
  return;
}



/* 800af1e8 */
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



/* 800af210 */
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



/* 800af248 */
/* existing catalogue symbol. visible returns 0 */


int setjmp(__jmp_buf_tag *__env)

{
  int unaff_s0;
  int unaff_s1;
  int unaff_s2;
  int unaff_s3;
  ulong unaff_s4;
  ulong unaff_s5;
  ulong unaff_s6;
  ulong unaff_s7;
  int unaff_s8;
  int unaff_retaddr;
  undefined auStackX_0 [16];
  
  __env->__jmpbuf[0] = unaff_retaddr;
  (__env->__saved_mask).__val[4] = (ulong)register0x00000070;
  __env->__jmpbuf[1] = (int)register0x00000074;
  __env->__jmpbuf[2] = unaff_s8;
  __env->__jmpbuf[3] = unaff_s0;
  __env->__jmpbuf[4] = unaff_s1;
  __env->__jmpbuf[5] = unaff_s2;
  __env->__mask_was_saved = unaff_s3;
  (__env->__saved_mask).__val[0] = unaff_s4;
  (__env->__saved_mask).__val[1] = unaff_s5;
  (__env->__saved_mask).__val[2] = unaff_s6;
  (__env->__saved_mask).__val[3] = unaff_s7;
  return 0;
}



/* 800af284 */
/* existing catalogue symbol. body: return; */


void longjmp(__jmp_buf_tag *__env,int __val)

{
  return;
}



/* 800af2c8 */
/* existing catalogue symbol. body: (*(code *)&LAB_000000a0)(); return; */


void InitHeap(ulong *param_1,ulong param_2)

{
  (*(code *)&LAB_000000a0)();
  return;
}



/* 800af2d8 */
/* existing catalogue symbol. body: (*(code *)&LAB_000000a0)(); return; */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void FlushCache(void)

{
  (*(code *)&LAB_000000a0)();
  return;
}



/* 800af2e8 */
/* existing catalogue symbol. body: (*(code *)&LAB_000000a0)(); return; */


void GPU_cw(void)

{
  (*(code *)&LAB_000000a0)();
  return;
}



/* 800af300 */
/* unresolved. body: (*(code *)&LAB_000000a0)(); return; */


void resident_entry_800af300(void)

{
  (*(code *)&LAB_000000a0)();
  return;
}



/* 800af318 */
/* existing catalogue symbol. body: (*(code *)&SUB_000000b0)(); return; */


void DeliverEvent(ulong param_1,ulong param_2)

{
  (*(code *)&SUB_000000b0)();
  return;
}



/* 800af328 */
/* existing catalogue symbol. body: long lVar1; lVar1 = (*(code *)&SUB_000000b0)(); return lVar1; */


long OpenEvent(ulong param_1,long param_2,long param_3,func *func)

{
  long lVar1;
  
  lVar1 = (*(code *)&SUB_000000b0)();
  return lVar1;
}



/* 800af338 */
/* existing catalogue symbol. body: long lVar1; lVar1 = (*(code *)&SUB_000000b0)(); return lVar1; */


long CloseEvent(long param_1)

{
  long lVar1;
  
  lVar1 = (*(code *)&SUB_000000b0)();
  return lVar1;
}



/* 800af348 */
/* existing catalogue symbol. body: long lVar1; lVar1 = (*(code *)&SUB_000000b0)(); return lVar1; */


long WaitEvent(long param_1)

{
  long lVar1;
  
  lVar1 = (*(code *)&SUB_000000b0)();
  return lVar1;
}



/* 800af358 */
/* existing catalogue symbol. body: long lVar1; lVar1 = (*(code *)&SUB_000000b0)(); return lVar1; */


long TestEvent(long param_1)

{
  long lVar1;
  
  lVar1 = (*(code *)&SUB_000000b0)();
  return lVar1;
}



/* 800af368 */
/* existing catalogue symbol. body: long lVar1; lVar1 = (*(code *)&SUB_000000b0)(); return lVar1; */


long EnableEvent(long param_1)

{
  long lVar1;
  
  lVar1 = (*(code *)&SUB_000000b0)();
  return lVar1;
}



/* 800af378 */
/* existing catalogue symbol. body: long lVar1; lVar1 = (*(code *)&SUB_000000b0)(); return lVar1; */


long DisableEvent(long param_1)

{
  long lVar1;
  
  lVar1 = (*(code *)&SUB_000000b0)();
  return lVar1;
}



/* 800af388 */
/* existing catalogue symbol. body: (*(code *)&SUB_000000b0)(); return; */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void ReturnFromException(void)

{
  (*(code *)&SUB_000000b0)();
  return;
}



/* 800af398 */
/* existing catalogue symbol. body: (*(code *)&SUB_000000b0)(); return; */


void ResetEntryInt(void)

{
  (*(code *)&SUB_000000b0)();
  return;
}



/* 800af3a8 */
/* existing catalogue symbol. body: (*(code *)&SUB_000000b0)(); return; */


void HookEntryInt(void)

{
  (*(code *)&SUB_000000b0)();
  return;
}



/* 800af3b8 */
/* unresolved. invokes syscall / body: syscall(0); return; */


/* Possible A36.OBJ/EnterCriticalSection */

void resident_entry_800af3b8(void)

{
  syscall(0);
  return;
}



/* 800af3c8 */
/* unresolved. invokes syscall / body: syscall(0); return; */


/* Possible A37.OBJ/ExitCriticalSection */

void resident_entry_800af3c8(void)

{
  syscall(0);
  return;
}



/* 800af3d8 */
/* existing catalogue symbol. body: long lVar1; lVar1 = (*(code *)&SUB_000000b0)(); return lVar1; */


long open(char *param_1,ulong param_2)

{
  long lVar1;
  
  lVar1 = (*(code *)&SUB_000000b0)();
  return lVar1;
}



/* 800af3e8 */
/* existing catalogue symbol. body: long lVar1; lVar1 = (*(code *)&SUB_000000b0)(); return lVar1; */


long lseek(long param_1,long param_2,long param_3)

{
  long lVar1;
  
  lVar1 = (*(code *)&SUB_000000b0)();
  return lVar1;
}



/* 800af3f8 */
/* existing catalogue symbol. body: long lVar1; lVar1 = (*(code *)&SUB_000000b0)(); return lVar1; */


long read(long param_1,void *param_2,long param_3)

{
  long lVar1;
  
  lVar1 = (*(code *)&SUB_000000b0)();
  return lVar1;
}



/* 800af408 */
/* existing catalogue symbol. body: long lVar1; lVar1 = (*(code *)&SUB_000000b0)(); return lVar1; */


long write(long param_1,void *param_2,long param_3)

{
  long lVar1;
  
  lVar1 = (*(code *)&SUB_000000b0)();
  return lVar1;
}



/* 800af418 */
/* existing catalogue symbol. body: long lVar1; lVar1 = (*(code *)&SUB_000000b0)(); return lVar1; */


long close(long param_1)

{
  long lVar1;
  
  lVar1 = (*(code *)&SUB_000000b0)();
  return lVar1;
}



/* 800af428 */
/* existing catalogue symbol. body: DIRENTRY *pDVar1; pDVar1 = (DIRENTRY *)(*(code *)&SUB_000000b0)(); return pDVar1; */


DIRENTRY * nextfile(DIRENTRY *param_1)

{
  DIRENTRY *pDVar1;
  
  pDVar1 = (DIRENTRY *)(*(code *)&SUB_000000b0)();
  return pDVar1;
}



/* 800af438 */
/* existing catalogue symbol. body: long lVar1; lVar1 = (*(code *)&SUB_000000b0)(); return lVar1; */


long Krom2RawAdd(ulong param_1)

{
  long lVar1;
  
  lVar1 = (*(code *)&SUB_000000b0)();
  return lVar1;
}



/* 800af448 */
/* existing catalogue symbol. body: (*(code *)&SUB_000000b0)(); return; */


void ChangeClearPAD(long param_1)

{
  (*(code *)&SUB_000000b0)();
  return;
}



/* 800af458 */
/* existing catalogue symbol. body: (*(code *)&LAB_000000c0)(); return; */


void SysEnqIntRP(void)

{
  (*(code *)&LAB_000000c0)();
  return;
}



/* 800af468 */
/* existing catalogue symbol. body: (*(code *)&LAB_000000c0)(); return; */


void SysDeqIntRP(void)

{
  (*(code *)&LAB_000000c0)();
  return;
}



/* 800af478 */
/* existing catalogue symbol. body: (*(code *)&LAB_000000c0)(); return; */


void ChangeClearRCnt(void)

{
  (*(code *)&LAB_000000c0)();
  return;
}



/* 800af488 */
/* existing catalogue symbol. visible returns 1 / invokes COUNTER_OBJ_74, COUNTER_OBJ_94 */


long SetRCnt(ulong param_1,ushort param_2,long param_3)

{
  long lVar1;
  int iVar2;
  ushort uVar3;
  uint uVar4;
  
  uVar4 = param_1 & 0xffff;
  uVar3 = 0x48;
  if (2 < uVar4) {
    lVar1 = COUNTER_OBJ_94();
    return lVar1;
  }
  iVar2 = uVar4 * 0x10 + DAT_800bcb18;
  *(undefined2 *)(iVar2 + 4) = 0;
  *(ushort *)(iVar2 + 8) = param_2;
  if (uVar4 < 2) {
    uVar3 = 0x48;
    if ((param_3 & 0x10U) != 0) {
      uVar3 = 0x49;
    }
    if ((param_3 & 1U) == 0) {
      lVar1 = COUNTER_OBJ_74();
      return lVar1;
    }
  }
  else if ((uVar4 == 2) && ((param_3 & 1U) == 0)) {
    uVar3 = 0x248;
  }
  if ((param_3 & 0x1000U) != 0) {
    uVar3 = uVar3 | 0x10;
  }
  *(ushort *)(uVar4 * 0x10 + DAT_800bcb18 + 4) = uVar3;
  return 1;
}



/* 800af4fc */
/* existing catalogue symbol. visible returns 1 */


undefined4 COUNTER_OBJ_74(void)

{
  int in_v0;
  ushort in_a3;
  int in_t0;
  
  if (in_v0 != 0) {
    in_a3 = in_a3 | 0x10;
  }
  *(ushort *)(in_t0 * 0x10 + DAT_800bcb18 + 4) = in_a3;
  return 1;
}



/* 800af51c */
/* existing catalogue symbol. body: return; */


void COUNTER_OBJ_94(void)

{
  return;
}



/* 800af524 */
/* existing catalogue symbol. visible returns 0 / invokes COUNTER_OBJ_CC */


long GetRCnt(ulong param_1)

{
  long lVar1;
  
  if ((param_1 & 0xffff) < 3) {
    lVar1 = COUNTER_OBJ_CC();
    return lVar1;
  }
  return 0;
}



/* 800af554 */
/* existing catalogue symbol. body: return; */


void COUNTER_OBJ_CC(void)

{
  return;
}



/* 800af55c */
/* existing catalogue symbol. body: *(uint *)(DAT_800bcb14 + 4) = *(uint *)(DAT_800bcb14 + 4) | *(uint *)(&DAT_800bcb1c + (param_1 & 0xffff) * 4); return (uint)((param_1 & 0xffff) < 3); */


long StartRCnt(ulong param_1)

{
  *(uint *)(DAT_800bcb14 + 4) =
       *(uint *)(DAT_800bcb14 + 4) | *(uint *)(&DAT_800bcb1c + (param_1 & 0xffff) * 4);
  return (uint)((param_1 & 0xffff) < 3);
}



/* 800af58c */
/* existing catalogue symbol. visible returns 1 / body: *(uint *)(DAT_800bcb14 + 4) = *(uint *)(DAT_800bcb14 + 4) & ~*(uint *)(&DAT_800bcb1c + (param_1 & 0xffff) * 4); return 1; */


long StopRCnt(ulong param_1)

{
  *(uint *)(DAT_800bcb14 + 4) =
       *(uint *)(DAT_800bcb14 + 4) & ~*(uint *)(&DAT_800bcb1c + (param_1 & 0xffff) * 4);
  return 1;
}



/* 800af5c0 */
/* existing catalogue symbol. visible returns 0 / invokes COUNTER_OBJ_164 */


long ResetRCnt(ulong param_1)

{
  long lVar1;
  
  if ((param_1 & 0xffff) < 3) {
    *(undefined2 *)((param_1 & 0xffff) * 0x10 + DAT_800bcb18) = 0;
    lVar1 = COUNTER_OBJ_164();
    return lVar1;
  }
  return 0;
}



/* 800af5ec */
/* existing catalogue symbol. body: return; */


void COUNTER_OBJ_164(void)

{
  return;
}



/* 800af5f8 */
/* existing catalogue symbol. loop / invokes FIRST_OBJ_180, FIRST_OBJ_D0, strcmp */


/* WARNING: Removing unreachable block (ram,0x800af6fc) */
/* WARNING: Removing unreachable block (ram,0x800af734) */
/* WARNING: Removing unreachable block (ram,0x800af738) */
/* WARNING: Removing unreachable block (ram,0x800af748) */
/* WARNING: Removing unreachable block (ram,0x800af6ec) */
/* WARNING: Removing unreachable block (ram,0x800af75c) */
/* WARNING: Removing unreachable block (ram,0x800af76c) */
/* WARNING: Removing unreachable block (ram,0x800af770) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

DIRENTRY * firstfile(char *param_1,DIRENTRY *param_2)

{
  char cVar1;
  int in_zero;
  int iVar2;
  DIRENTRY *pDVar3;
  char **ppcVar4;
  char *pcVar5;
  char **ppcVar6;
  
  pcVar5 = &DAT_800cbf90;
  cVar1 = *param_1;
  while (':' < cVar1) {
    cVar1 = *param_1;
    param_1 = param_1 + 1;
    *pcVar5 = cVar1;
    pcVar5 = pcVar5 + 1;
    cVar1 = *param_1;
  }
  *pcVar5 = '\0';
  ppcVar6 = *(char ***)(in_zero + 0x150);
  ppcVar4 = ppcVar6 + (*(uint *)(in_zero + 0x154) / 0x50) * 0x14;
  while( true ) {
    if (ppcVar4 <= ppcVar6) {
      pDVar3 = (DIRENTRY *)FIRST_OBJ_180();
      return pDVar3;
    }
    if ((*ppcVar6 != (char *)0x0) && (iVar2 = strcmp(*ppcVar6,&DAT_800cbf90), iVar2 == 0)) break;
    ppcVar6 = ppcVar6 + 0x14;
  }
  _DAT_800cbf88 = ppcVar6[0xd];
  pDVar3 = (DIRENTRY *)FIRST_OBJ_D0();
  return pDVar3;
}



/* 800af6c8 */
/* existing catalogue symbol. loop / invokes FIRST_OBJ_174, FIRST_OBJ_180, firstfile2, strcmp */


void FIRST_OBJ_D0(void)

{
  int in_zero;
  int iVar1;
  int in_v1;
  char **ppcVar2;
  char **ppcVar3;
  
  if (in_v1 == 0) {
    FIRST_OBJ_180();
    return;
  }
  ppcVar3 = *(char ***)(in_zero + 0x150);
  ppcVar2 = ppcVar3 + (*(uint *)(in_zero + 0x154) / 0x50) * 0x14;
  while( true ) {
    if (ppcVar2 <= ppcVar3) {
      firstfile2();
      return;
    }
    if ((*ppcVar3 != (char *)0x0) && (iVar1 = strcmp(*ppcVar3,&DAT_800cbf90), iVar1 == 0)) break;
    ppcVar3 = ppcVar3 + 0x14;
  }
  ppcVar3[0xd] = (char *)FIRST_OBJ_19C;
  FIRST_OBJ_174();
  return;
}



/* 800af6d8 */
/* existing catalogue symbol. invokes FIRST_OBJ_D0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FIRST_OBJ_E0(void)

{
  int unaff_s0;
  
  _DAT_800cbf88 = *(undefined4 *)(unaff_s0 + 0x34);
  FIRST_OBJ_D0();
  return;
}



/* 800af76c */
/* existing catalogue symbol. invokes firstfile2 / body: firstfile2(); return; */


void FIRST_OBJ_174(void)

{
  firstfile2();
  return;
}



/* 800af778 */
/* existing catalogue symbol. body: return; */


void FIRST_OBJ_180(void)

{
  return;
}



/* 800af794 */
/* existing catalogue symbol. loop / indirect call expression / invokes FIRST_OBJ_25C, strcmp */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FIRST_OBJ_19C(int *param_1,undefined4 param_2,undefined4 param_3)

{
  code *pcVar1;
  int in_zero;
  int iVar2;
  char **ppcVar3;
  char **ppcVar4;
  
  if (*param_1 == 0) {
    *param_1 = 1;
  }
  pcVar1 = _DAT_800cbf88;
  ppcVar4 = *(char ***)(in_zero + 0x150);
  ppcVar3 = ppcVar4 + (*(uint *)(in_zero + 0x154) / 0x50) * 0x14;
  while( true ) {
    if (ppcVar3 <= ppcVar4) {
      (*_DAT_800cbf88)(param_1,param_2,param_3);
      return;
    }
    if ((*ppcVar4 != (char *)0x0) && (iVar2 = strcmp(*ppcVar4,&DAT_800cbf90), iVar2 == 0)) break;
    ppcVar4 = ppcVar4 + 0x14;
  }
  ppcVar4[0xd] = (char *)pcVar1;
  FIRST_OBJ_25C();
  return;
}



/* 800af854 */
/* existing catalogue symbol. indirect call expression / body: (*_DAT_800cbf88)(); return; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FIRST_OBJ_25C(void)

{
  (*_DAT_800cbf88)();
  return;
}



/* 800af898 */
/* existing catalogue symbol. body: (*(code *)&SUB_000000b0)(); return; */


void firstfile2(void)

{
  (*(code *)&SUB_000000b0)();
  return;
}



/* 800af8a8 */
/* upstream candidate. body: DAT_800bcb34 = param_1; return; */


void resident_api_set_init_pad_flag_800af8a8(undefined4 param_1)

{
  DAT_800bcb34 = param_1;
  return;
}



/* 800af8b4 */
/* upstream candidate. body: return DAT_800bcb34; */


/* Possible SSVM_2.OBJ/SsGetVoiceMask
   Possible GS_125.OBJ/GsGetWorkBase */

undefined4 resident_api_read_init_pad_flag_800af8b4(void)

{
  return DAT_800bcb34;
}



/* 800af8c4 */
/* unresolved. invokes ChangeClearPAD, PAD_init2, _patch_pad, _remove_ChgclrPAD */


void resident_entry_800af8c4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  _remove_ChgclrPAD();
  resident_entry_800af3b8();
  _patch_pad();
  resident_entry_800af3c8();
  ChangeClearPAD(0);
  resident_api_pad_hook_install_800afa4c();
  PAD_init2(param_1,param_2,param_3,param_4);
  DAT_800bcb34 = 1;
  return;
}



/* 800af954 */
/* unresolved. invokes ChangeClearPAD, InitPAD2, _patch_pad, _remove_ChgclrPAD */


void resident_entry_800af954(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  _remove_ChgclrPAD();
  resident_entry_800af3b8();
  _patch_pad();
  resident_entry_800af3c8();
  ChangeClearPAD(0);
  resident_api_pad_hook_install_800afa4c();
  InitPAD2(param_1,param_2,param_3,param_4);
  DAT_800bcb34 = 1;
  return;
}



/* 800af9e4 */
/* upstream candidate. visible returns 1 / invokes ChangeClearPAD, EnablePAD, StartPAD2 */


undefined4 resident_api_start_pad_800af9e4(void)

{
  StartPAD2();
  ChangeClearPAD(0);
  EnablePAD();
  return 1;
}



/* 800afa14 */
/* upstream candidate. invokes DisablePAD, StopPAD2 */


void resident_api_stop_pad_800afa14(void)

{
  DisablePAD();
  StopPAD2();
  resident_api_pad_hook_remove_800afac4();
  DAT_800bcb34 = 0;
  return;
}



/* 800afa4c */
/* upstream candidate. visible returns 1 / invokes SysDeqIntRP, SysEnqIntRP */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_api_pad_hook_install_800afa4c(void)

{
  resident_entry_800af3b8();
  _DAT_800cbfbc = resident_api_pad_intr_800afafc;
  _DAT_800cbfc0 = resident_api_pad_intr_pending_800afb64;
  _DAT_800cbfb8 = 0;
  _DAT_800cbfc4 = 0;
  SysDeqIntRP(1,&DAT_800cbfb8);
  SysEnqIntRP(1,&DAT_800cbfb8);
  resident_entry_800af3c8();
  return 1;
}



/* 800afac4 */
/* upstream candidate. visible returns 1 / invokes SysDeqIntRP */


undefined4 resident_api_pad_hook_remove_800afac4(void)

{
  resident_entry_800af3b8();
  SysDeqIntRP(1,&DAT_800cbfb8);
  resident_entry_800af3c8();
  return 1;
}



/* 800afafc */
/* upstream candidate. loop / visible returns 0 */


undefined4 resident_api_pad_intr_800afafc(void)

{
  int iStack_10;
  
  *(undefined2 *)(DAT_800bcb38 + 10) = 0;
  iStack_10 = 9;
  do {
    iStack_10 = iStack_10 + -1;
  } while (iStack_10 != -1);
  return 0;
}



/* 800afb04 */
/* unresolved. loop / visible returns 0 */


undefined4 resident_entry_800afb04(void)

{
  int in_v0;
  int local_10;
  
  *(undefined2 *)(in_v0 + 10) = 0;
  local_10 = 9;
  do {
    local_10 = local_10 + -1;
  } while (local_10 != -1);
  return 0;
}



/* 800afb64 */
/* upstream candidate. Purpose unresolved */


undefined4 resident_api_pad_intr_pending_800afb64(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (((DAT_800bcb3c[1] & 1) != 0) && (uVar1 = 1, (*DAT_800bcb3c & 1) == 0)) {
    uVar1 = 0;
  }
  return uVar1;
}



/* 800afba8 */
/* existing catalogue symbol. body: (*(code *)&SUB_000000b0)(); return; */


void InitPAD2(void)

{
  (*(code *)&SUB_000000b0)();
  return;
}



/* 800afbb8 */
/* existing catalogue symbol. body: (*(code *)&SUB_000000b0)(); return; */


void StartPAD2(void)

{
  (*(code *)&SUB_000000b0)();
  return;
}



/* 800afbc8 */
/* existing catalogue symbol. body: (*(code *)&SUB_000000b0)(); return; */


void StopPAD2(void)

{
  (*(code *)&SUB_000000b0)();
  return;
}



/* 800afbd8 */
/* existing catalogue symbol. body: (*(code *)&SUB_000000b0)(); return; */


void PAD_init2(void)

{
  (*(code *)&SUB_000000b0)();
  return;
}



/* 800afbe8 */
/* existing catalogue symbol. indirect call expression / body: (*_DAT_800cbfd0)(); return; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void EnablePAD(void)

{
                    /* WARNING: Could not recover jumptable at 0x800afbf4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*_DAT_800cbfd0)();
  return;
}



/* 800afbfc */
/* existing catalogue symbol. indirect call expression / body: (*_DAT_800cbfd4)(); return; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void DisablePAD(void)

{
                    /* WARNING: Could not recover jumptable at 0x800afc08. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*_DAT_800cbfd4)();
  return;
}



/* 800afc10 */
/* existing catalogue symbol. loop / invokes FlushCache */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void _patch_pad(void)

{
  int iVar1;
  int iVar2;
  undefined4 unaff_retaddr;
  
  _DAT_800cbfc8 = unaff_retaddr;
  resident_entry_800af3b8();
  iVar1 = (*(code *)&SUB_000000b0)();
  iVar1 = *(int *)(iVar1 + 0x16c);
  iVar2 = 0xb;
  _DAT_800cbfd0 = iVar1 + 0x884;
  _DAT_800cbfd4 = iVar1 + 0x894;
  do {
    *(undefined4 *)(iVar1 + 0x594) = 0;
    iVar1 = iVar1 + 4;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  FlushCache();
  return;
}



/* 800afc88 */
/* existing catalogue symbol. loop / invokes FlushCache */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void _remove_ChgclrPAD(void)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 unaff_retaddr;
  
  _DAT_800cbfd8 = unaff_retaddr;
  resident_entry_800af3b8();
  iVar1 = (*(code *)&SUB_000000b0)();
  iVar3 = 9;
  puVar2 = (undefined4 *)(*(int *)(iVar1 + 0x16c) + 0x62c);
  do {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  FlushCache();
  resident_entry_800af3c8();
  return;
}



/* 800afcf8 */
/* upstream candidate. body: return CONCAT44(*param_1,0xffffffff); */


undefined8 resident_api_stub_minus1_800afcf8(undefined4 *param_1)

{
  return CONCAT44(*param_1,0xffffffff);
}



/* 800afd08 */
/* upstream candidate. body: (*(code *)(&PTR_FUN_800afd30)[*(byte *)(param_1 + 7)])(); return; */


void resident_ulz_decode_800afd08(int param_1)

{
                    /* WARNING: Could not recover jumptable at 0x800afd28. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)(&PTR_FUN_800afd30)[*(byte *)(param_1 + 7)])();
  return;
}



/* 800afd40 */
/* unresolved. loop */


void resident_entry_800afd40(int param_1)

{
  undefined uVar1;
  ushort uVar2;
  bool bVar3;
  undefined *in_v0;
  undefined *puVar4;
  ushort *puVar5;
  int iVar6;
  int iVar7;
  undefined *puVar8;
  int *piVar9;
  uint in_t7;
  
  piVar9 = (int *)(param_1 + 0x10);
  puVar8 = (undefined *)((*(uint *)(param_1 + 8) & 0xffffff) + param_1);
  puVar5 = (ushort *)((*(uint *)(param_1 + 0xc) & 0xffffff) + param_1);
  while( true ) {
    iVar7 = *piVar9;
    piVar9 = piVar9 + 1;
    bVar3 = 0 < iVar7;
    if (iVar7 == 0) break;
    while (iVar7 = iVar7 << 1, iVar7 != 0) {
      if (bVar3) {
        uVar2 = *puVar5;
        puVar5 = puVar5 + 1;
        iVar6 = (uVar2 >> (in_t7 & 0x1f)) + 3;
        puVar4 = in_v0 + -(((uint)uVar2 & (1 << (in_t7 & 0x1f)) - 1U) + 1);
        do {
          iVar6 = iVar6 + -1;
          *in_v0 = *puVar4;
          puVar4 = puVar4 + 1;
          in_v0 = in_v0 + 1;
          bVar3 = 0 < iVar7;
        } while (0 < iVar6);
      }
      else {
        uVar1 = *puVar8;
        puVar8 = puVar8 + 1;
        *in_v0 = uVar1;
        in_v0 = in_v0 + 1;
        bVar3 = 0 < iVar7;
      }
    }
  }
  return;
}



/* 800afde4 */
/* unresolved. loop */


void resident_entry_800afde4(int param_1)

{
  undefined2 uVar1;
  ushort uVar2;
  bool bVar3;
  undefined2 *in_v0;
  undefined2 *puVar4;
  ushort *puVar5;
  int iVar6;
  int iVar7;
  undefined2 *puVar8;
  int *piVar9;
  int in_t7;
  
  piVar9 = (int *)(param_1 + 0x10);
  puVar8 = (undefined2 *)((*(uint *)(param_1 + 8) & 0xffffff) + param_1);
  puVar5 = (ushort *)((*(uint *)(param_1 + 0xc) & 0xffffff) + param_1);
  while( true ) {
    iVar7 = *piVar9;
    piVar9 = piVar9 + 1;
    bVar3 = 0 < iVar7;
    if (iVar7 == 0) break;
    while (iVar7 = iVar7 << 1, iVar7 != 0) {
      if (bVar3) {
        uVar2 = *puVar5;
        puVar5 = puVar5 + 1;
        iVar6 = (uVar2 >> (in_t7 - 1U & 0x1f)) + 2;
        puVar4 = (undefined2 *)
                 ((int)in_v0 - (((uint)uVar2 & (1 << (in_t7 - 1U & 0x1f)) - 1U) * 2 + 2));
        do {
          iVar6 = iVar6 + -1;
          *in_v0 = *puVar4;
          puVar4 = puVar4 + 1;
          in_v0 = in_v0 + 1;
          bVar3 = 0 < iVar7;
        } while (0 < iVar6);
      }
      else {
        uVar1 = *puVar8;
        puVar8 = puVar8 + 1;
        *in_v0 = uVar1;
        in_v0 = in_v0 + 1;
        bVar3 = 0 < iVar7;
      }
    }
  }
  return;
}



/* 800afe90 */
/* unresolved. loop */


/* WARNING: Instruction at (ram,0x800afedc) overlaps instruction at (ram,0x800afed8)
    */

void resident_entry_800afe90(int param_1)

{
  bool bVar1;
  ushort uVar2;
  undefined *in_v0;
  uint uVar3;
  int iVar4;
  ushort *puVar5;
  int iVar6;
  undefined *puVar7;
  int iVar8;
  uint *puVar9;
  int *piVar10;
  uint in_t7;
  int iVar11;
  uint in_t9;
  
  puVar9 = (uint *)((*(uint *)(param_1 + 8) & 0xffffff) + param_1);
  puVar5 = (ushort *)((*(uint *)(param_1 + 0xc) & 0xffffff) + param_1);
  iVar11 = -1;
  uVar3 = *(uint *)(param_1 + 4) & 0xffffff;
  iVar8 = *(int *)(param_1 + 0x10);
  piVar10 = (int *)(param_1 + 0x14);
  iVar4 = 0x1f;
  if (uVar3 != 0) {
    do {
      while( true ) {
        if (iVar4 < 0) {
          iVar4 = 0x1f;
          iVar8 = *piVar10;
          piVar10 = piVar10 + 1;
        }
        bVar1 = -1 < iVar8;
        iVar8 = iVar8 << 1;
        if (bVar1) break;
        uVar3 = uVar3 - 1;
        bVar1 = iVar11 < 1;
        iVar11 = iVar11 + -1;
        if (bVar1) {
          in_t9 = *puVar9;
          puVar9 = puVar9 + 1;
          iVar11 = 3;
        }
        *in_v0 = (char)in_t9;
        in_t9 = in_t9 >> 8;
        in_v0 = in_v0 + 1;
        if ((int)uVar3 < 1) {
          return;
        }
        iVar4 = iVar4 + -1;
      }
      uVar2 = *puVar5;
      puVar5 = puVar5 + 1;
      iVar6 = (uVar2 >> (in_t7 & 0x1f)) + 3;
      puVar7 = in_v0 + -(((uint)uVar2 & (1 << (in_t7 & 0x1f)) - 1U) + 1);
      uVar3 = uVar3 - iVar6;
      do {
        iVar6 = iVar6 + -1;
        *in_v0 = *puVar7;
        puVar7 = puVar7 + 1;
        in_v0 = in_v0 + 1;
      } while (0 < iVar6);
      iVar4 = iVar4 + -1;
    } while (0 < (int)uVar3);
  }
  return;
}



/* 800aff74 */
/* unresolved. Purpose unresolved */


void resident_entry_800aff74(int param_1,undefined4 param_2,undefined4 param_3)

{
  DAT_800bcb68 = param_3;
  DAT_800bcb64 = param_2;
  DAT_800bcb48 = param_1 + (*(uint *)(param_1 + 8) & 0xffffff);
  DAT_800bcb4c = param_1 + (*(uint *)(param_1 + 0xc) & 0xffffff);
  DAT_800bcb58 = *(uint *)(param_1 + 4) & 0xffffff;
  DAT_800bcb5c = (uint)*(byte *)(param_1 + 0xb);
  DAT_800bcb60 = (1 << (*(byte *)(param_1 + 0xb) & 0x1f)) + -1;
  DAT_800bcb54 = 0x20;
  DAT_800bcb50 = *(undefined4 *)(param_1 + 0x10);
  DAT_800bcb44 = param_1 + 0x14;
  return;
}



/* 800afff0 */
/* unresolved. loop */


/* WARNING: Instruction at (ram,0x800b004c) overlaps instruction at (ram,0x800b0048)
    */

undefined * resident_entry_800afff0(void)

{
  bool bVar1;
  undefined uVar2;
  ushort uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  ushort *puVar9;
  int iVar10;
  undefined *puVar11;
  int iVar12;
  undefined *puVar13;
  int *piVar14;
  
  uVar5 = DAT_800bcb60;
  uVar4 = DAT_800bcb5c;
  if ((int)DAT_800bcb5c < 0) {
    DAT_800bcb5c = 0xffffffff;
    return (undefined *)0x0;
  }
  iVar6 = DAT_800bcb58;
  if (DAT_800bcb68 < DAT_800bcb58) {
    iVar6 = DAT_800bcb68;
  }
  DAT_800bcb6c = (uint)(DAT_800bcb68 >= DAT_800bcb58);
  iVar7 = DAT_800bcb54 + -1;
  iVar8 = DAT_800bcb54 + -1;
  DAT_800bcb70 = iVar6;
  piVar14 = DAT_800bcb44;
  puVar13 = DAT_800bcb48;
  puVar9 = DAT_800bcb4c;
  iVar12 = DAT_800bcb50;
  while (0 < iVar6) {
    while( true ) {
      if (iVar7 < 0) {
        iVar7 = 0x1f;
        iVar12 = *piVar14;
        piVar14 = piVar14 + 1;
      }
      bVar1 = -1 < iVar12;
      iVar12 = iVar12 << 1;
      iVar8 = iVar7;
      if (bVar1) break;
      iVar6 = iVar6 + -1;
      uVar2 = *puVar13;
      puVar13 = puVar13 + 1;
      *DAT_800bcb64 = uVar2;
      DAT_800bcb64 = DAT_800bcb64 + 1;
      if (iVar6 < 1) goto LAB_800b00d4;
      iVar7 = iVar7 + -1;
    }
    uVar3 = *puVar9;
    puVar9 = puVar9 + 1;
    iVar10 = (uVar3 >> (uVar4 & 0x1f)) + 3;
    puVar11 = DAT_800bcb64 + -((uVar3 & uVar5) + 1);
    iVar6 = iVar6 - iVar10;
    do {
      iVar10 = iVar10 + -1;
      *DAT_800bcb64 = *puVar11;
      puVar11 = puVar11 + 1;
      DAT_800bcb64 = DAT_800bcb64 + 1;
    } while (0 < iVar10);
    iVar7 = iVar7 + -1;
  }
LAB_800b00d4:
  if (DAT_800bcb6c == 0) {
    DAT_800bcb50 = iVar12;
    DAT_800bcb44 = piVar14;
    DAT_800bcb58 = DAT_800bcb58 - (DAT_800bcb70 - iVar6);
    DAT_800bcb54 = iVar8;
    DAT_800bcb48 = puVar13;
    DAT_800bcb4c = puVar9;
    return (undefined *)0x0;
  }
  return DAT_800bcb64;
}



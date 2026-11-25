/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800a401c */
/* listing expression. visible returns 0xfffffffe / body: return 0xfffffffe; */


undefined4 resident_return_0xfffffffe_800a401c(void)

{
  return 0xfffffffe;
}



/* 800a4024 */
/* unresolved. loop / indirect call expression / invokes CheckCallback, VSync, printf, puts */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_entry_800a4024(undefined4 param_1)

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
  
  resident_entry_800a3a1c(param_1,0);
  if (unaff_s1 == 2) {
    iVar7 = 0;
    puVar4 = unaff_s0;
    do {
      (&DAT_800b6274)[iVar7] = *puVar4;
      iVar7 = iVar7 + 1;
      puVar4 = unaff_s0 + iVar7;
    } while (iVar7 < 4);
  }
  if (unaff_s1 == 0xe) {
    DAT_800b6278 = *unaff_s0;
  }
  iVar7 = (uint)unaff_s1 * 4;
  DAT_800b6538 = 0;
  if (*(int *)(&DAT_800b63a0 + iVar7) != 0) {
    DAT_800b6539 = 0;
  }
  *DAT_800b6520 = 0;
  iVar8 = 0;
  puVar4 = unaff_s0;
  if (0 < *(int *)(&DAT_800b64a0 + iVar7)) {
    do {
      *DAT_800b6528 = *puVar4;
      iVar8 = iVar8 + 1;
      puVar4 = unaff_s0 + iVar8;
    } while (iVar8 < *(int *)(&DAT_800b64a0 + iVar7));
  }
  DAT_800b6279 = unaff_s1;
  *DAT_800b6524 = unaff_s1;
  uVar5 = 0;
  if (unaff_s2 == 0) {
    _DAT_800c7ed8 = VSync(-1);
    _DAT_800c7ed8 = _DAT_800c7ed8 + 0x3c0;
    _DAT_800c7edc = 0;
    _DAT_800c7ee0 = s_CD_cw_80024db4;
    while (DAT_800b6538 == 0) {
      iVar7 = VSync(-1);
      if ((_DAT_800c7ed8 < iVar7) ||
         (iVar7 = _DAT_800c7edc + 1, bVar3 = 0x3c0000 < _DAT_800c7edc, _DAT_800c7edc = iVar7, bVar3)
         ) {
        puts(s_CD_timeout__80024d00);
                    /* WARNING: Subroutine does not return */
        printf(s__s___s__Sync__s__Ready__s_80024d10,_DAT_800c7ee0,
               (&PTR_s_CdlSync_800b6280)[DAT_800b6279],(&PTR_s_NoIntr_800b6300)[DAT_800b6538]);
      }
      iVar7 = CheckCallback();
      if (iVar7 != 0) {
        bVar1 = *DAT_800b6520;
        while( true ) {
          uVar6 = resident_cd_getintr_800a34b8();
          if (uVar6 == 0) break;
          if (((uVar6 & 4) != 0) && (DAT_800b6260 != (code *)0x0)) {
            (*DAT_800b6260)(DAT_800b6539,&DAT_800c7ec8);
          }
          if (((uVar6 & 2) != 0) && (DAT_800b625c != (code *)0x0)) {
            (*DAT_800b625c)(DAT_800b6538,&DAT_800c7ec0);
          }
        }
        *DAT_800b6520 = bVar1 & 3;
      }
    }
    puVar4 = &DAT_800c7ec0;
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
    if (DAT_800b6538 == 5) {
      uVar5 = 0xffffffff;
    }
  }
  return uVar5;
}



/* 800a421c */
/* unresolved. loop / indirect call expression / visible returns 0xffffffff / invokes CheckCallback, VSync, printf, puts */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_entry_800a421c(void)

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
  
  resident_entry_800a43f8();
  iVar4 = -1;
  while( true ) {
    if (iVar4 != 0) {
      return 0xffffffff;
    }
    iVar4 = CheckCallback();
    if (iVar4 != 0) {
      bVar1 = *DAT_800b6520;
      while( true ) {
        uVar5 = resident_cd_getintr_800a34b8();
        if (uVar5 == 0) break;
        if (((uVar5 & 4) != 0) && (DAT_800b6260 != (code *)0x0)) {
          (*DAT_800b6260)(*unaff_s4,&DAT_800c7ec8);
        }
        if (((uVar5 & 2) != 0) && (DAT_800b625c != (code *)0x0)) {
          (*DAT_800b625c)(*unaff_s2,&DAT_800c7ec0);
        }
      }
      *DAT_800b6520 = bVar1 & 3;
    }
    if (*unaff_s2 != 0) break;
    iVar4 = VSync(-1);
    if ((_DAT_800c7ed8 < iVar4) ||
       (iVar4 = _DAT_800c7edc + 1, bVar3 = 0x3c0000 < _DAT_800c7edc, _DAT_800c7edc = iVar4, bVar3))
    {
      puts(s_CD_timeout__80024d00);
                    /* WARNING: Subroutine does not return */
      printf(s__s___s__Sync__s__Ready__s_80024d10,_DAT_800c7ee0,
             *(undefined4 *)((uint)DAT_800b6279 * 4 + unaff_s5),
             *(undefined4 *)((uint)*unaff_s2 * 4 + unaff_s3));
    }
    iVar4 = 0;
  }
  puVar7 = &DAT_800c7ec0;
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
  if (DAT_800b6538 == '\x05') {
    uVar6 = 0xffffffff;
  }
  return uVar6;
}



/* 800a4370 */
/* unresolved. visible returns 0 */


undefined4 resident_entry_800a4370(undefined *param_1)

{
  *DAT_800b6520 = 2;
  *DAT_800b6528 = *param_1;
  *DAT_800b652c = param_1[1];
  *DAT_800b6520 = 3;
  *DAT_800b6524 = param_1[2];
  *DAT_800b6528 = param_1[3];
  *DAT_800b652c = 0x20;
  return 0;
}



/* 800a43f8 */
/* unresolved. loop */


void resident_entry_800a43f8(void)

{
  byte bVar1;
  
  *DAT_800b6520 = 1;
  bVar1 = *DAT_800b652c;
  while ((bVar1 & 7) != 0) {
    *DAT_800b6520 = 1;
    *DAT_800b652c = 7;
    *DAT_800b6528 = 7;
    bVar1 = *DAT_800b652c;
  }
  DAT_800b653a = 0;
  DAT_800b6539 = 0;
  DAT_800b6538 = 2;
  *DAT_800b6520 = 0;
  *DAT_800b652c = 0;
  *DAT_800b6530 = 0x1325;
  return;
}



/* 800a44cc */
/* unresolved. visible returns 0 */


undefined4 resident_entry_800a44cc(void)

{
  int iVar1;
  
  iVar1 = DAT_800b6534;
  if ((*(short *)(DAT_800b6534 + 0x1b8) == 0) && (*(short *)(DAT_800b6534 + 0x1ba) == 0)) {
    *(undefined2 *)(DAT_800b6534 + 0x180) = 0x3fff;
    *(undefined2 *)(iVar1 + 0x182) = 0x3fff;
  }
  iVar1 = DAT_800b6534;
  *(undefined2 *)(DAT_800b6534 + 0x1b0) = 0x3fff;
  *(undefined2 *)(iVar1 + 0x1b2) = 0x3fff;
  *(undefined2 *)(iVar1 + 0x1aa) = 0xc001;
  *DAT_800b6520 = 2;
  *DAT_800b6528 = 0x80;
  *DAT_800b652c = 0;
  *DAT_800b6520 = 3;
  *DAT_800b6524 = 0x80;
  *DAT_800b6528 = 0;
  *DAT_800b652c = 0x20;
  return 0;
}



/* 800a44e4 */
/* unresolved. visible returns 0 */


undefined4 resident_entry_800a44e4(void)

{
  int in_v1;
  
  if (*(short *)(in_v1 + 0x1ba) == 0) {
    *(undefined2 *)(in_v1 + 0x180) = 0x3fff;
    *(undefined2 *)(in_v1 + 0x182) = 0x3fff;
    in_v1 = DAT_800b6534;
  }
  *(undefined2 *)(in_v1 + 0x1b0) = 0x3fff;
  *(undefined2 *)(in_v1 + 0x1b2) = 0x3fff;
  *(undefined2 *)(in_v1 + 0x1aa) = 0xc001;
  *DAT_800b6520 = 2;
  *DAT_800b6528 = 0x80;
  *DAT_800b652c = 0;
  *DAT_800b6520 = 3;
  *DAT_800b6524 = 0x80;
  *DAT_800b6528 = 0;
  *DAT_800b652c = 0x20;
  return 0;
}



/* 800a45bc */
/* unresolved. invokes InterruptCallback, ResetCallback */


void resident_entry_800a45bc(void)

{
  DAT_800b6260 = 0;
  DAT_800b625c = 0;
  DAT_800b626c = 0;
  DAT_800b6268 = 0;
  ResetCallback();
  InterruptCallback(2,resident_cd_intr_800a4b48);
  return;
}



/* 800a4608 */
/* unresolved. invokes printf, puts / body: puts(s_CD_init__80024df4); printf(s_addr__08x_80024e00,&PTR_DAT_800b653c); */


void resident_entry_800a4608(void)

{
  puts(s_CD_init__80024df4);
                    /* WARNING: Subroutine does not return */
  printf(s_addr__08x_80024e00,&PTR_DAT_800b653c);
}



/* 800a4634 */
/* unresolved. loop / invokes InterruptCallback, ResetCallback */


undefined4 resident_entry_800a4634(void)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  
  DAT_800b6279 = 0;
  DAT_800b6278 = 0;
  DAT_800b6260 = 0;
  DAT_800b625c = 0;
  DAT_800b626c = 0;
  DAT_800b6268 = 0;
  ResetCallback();
  InterruptCallback(2,resident_cd_intr_800a4b48);
  *DAT_800b6520 = 1;
  bVar1 = *DAT_800b652c;
  while ((bVar1 & 7) != 0) {
    *DAT_800b6520 = 1;
    *DAT_800b652c = 7;
    *DAT_800b6528 = 7;
    bVar1 = *DAT_800b652c;
  }
  DAT_800b653a = 0;
  DAT_800b6539 = 0;
  DAT_800b6538 = 2;
  *DAT_800b6520 = 0;
  *DAT_800b652c = 0;
  *DAT_800b6530 = 0x1325;
  resident_entry_800a3f64(1,0,0,0);
  if ((DAT_800b6268 & 0x10) != 0) {
    resident_entry_800a3f64(1,0,0,0);
  }
  iVar2 = resident_entry_800a3f64(10,0,0,0);
  uVar3 = 0xffffffff;
  if (iVar2 == 0) {
    iVar2 = resident_entry_800a3f64(0xc,0,0,0);
    if (iVar2 == 0) {
      iVar2 = resident_entry_800a3a1c(0,0);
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



/* 800a47e8 */
/* unresolved. loop / invokes VSync, printf, puts */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_entry_800a47e8(int param_1)

{
  bool bVar1;
  int iVar2;
  undefined4 uVar3;
  
  _DAT_800c7ed8 = VSync(-1);
  _DAT_800c7ed8 = _DAT_800c7ed8 + 0x3c0;
  _DAT_800c7edc = 0;
  _DAT_800c7ee0 = s_CD_datasync_80024e0c;
  while (iVar2 = VSync(-1), iVar2 <= _DAT_800c7ed8) {
    iVar2 = _DAT_800c7edc + 1;
    bVar1 = 0x3c0000 < _DAT_800c7edc;
    _DAT_800c7edc = iVar2;
    if (bVar1) break;
    uVar3 = 0;
    if (((*DAT_800b6564 & 0x1000000) == 0) || (uVar3 = 1, param_1 != 0)) {
      return uVar3;
    }
  }
  puts(s_CD_timeout__80024d00);
                    /* WARNING: Subroutine does not return */
  printf(s__s___s__Sync__s__Ready__s_80024d10,_DAT_800c7ee0,(&PTR_s_CdlSync_800b6280)[DAT_800b6279],
         (&PTR_s_NoIntr_800b6300)[DAT_800b6538],(&PTR_s_NoIntr_800b6300)[DAT_800b6539]);
}



/* 800a48ec */
/* unresolved. loop / invokes VSync, printf, puts */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_entry_800a48ec(void)

{
  bool bVar1;
  int iVar2;
  undefined4 uVar3;
  int unaff_s0;
  byte *unaff_s1;
  int unaff_s2;
  int unaff_s3;
  int unaff_s4;
  
  resident_entry_800a43f8();
  iVar2 = -1;
  while (((uVar3 = 0xffffffff, iVar2 == 0 && (uVar3 = 0, (*DAT_800b6564 & 0x1000000) != 0)) &&
         (uVar3 = 1, unaff_s2 == 0))) {
    iVar2 = VSync(-1);
    if ((_DAT_800c7ed8 < iVar2) ||
       (iVar2 = _DAT_800c7edc + 1, bVar1 = unaff_s4 < _DAT_800c7edc, _DAT_800c7edc = iVar2, bVar1))
    {
      puts(s_CD_timeout__80024d00);
                    /* WARNING: Subroutine does not return */
      printf(s__s___s__Sync__s__Ready__s_80024d10,_DAT_800c7ee0,
             *(undefined4 *)((uint)DAT_800b6279 * 4 + unaff_s3),
             *(undefined4 *)((uint)*unaff_s1 * 4 + unaff_s0));
    }
    iVar2 = 0;
  }
  return uVar3;
}



/* 800a4950 */
/* existing catalogue symbol. loop / visible returns 0 */


undefined4 CD_getsector(undefined4 param_1,uint param_2)

{
  uint uVar1;
  
  *DAT_800b6520 = 0;
  *DAT_800b652c = 0x80;
  *DAT_800b6554 = 0x20943;
  *DAT_800b6530 = 0x1323;
  *DAT_800b6558 = *DAT_800b6558 | 0x8000;
  *DAT_800b655c = param_1;
  *DAT_800b6560 = param_2 | 0x10000;
  do {
  } while ((*DAT_800b6520 & 0x40) == 0);
  *DAT_800b6564 = 0x11000000;
  uVar1 = *DAT_800b6564;
  while ((uVar1 & 0x1000000) != 0) {
    uVar1 = *DAT_800b6564;
  }
  *DAT_800b6530 = 0x1325;
  return 0;
}



/* 800a4a50 */
/* unresolved. loop / visible returns 0 */


undefined4 resident_entry_800a4a50(undefined4 param_1,uint param_2)

{
  byte bVar1;
  
  *DAT_800b6520 = 0;
  *DAT_800b652c = 0x80;
  *DAT_800b6554 = 0x21020843;
  *DAT_800b6530 = 0x1325;
  *DAT_800b6558 = *DAT_800b6558 | 0x8000;
  *DAT_800b655c = param_1;
  *DAT_800b6560 = param_2 | 0x10000;
  bVar1 = *DAT_800b6520;
  while ((bVar1 & 0x40) == 0) {
    bVar1 = *DAT_800b6520;
  }
  *DAT_800b6564 = 0x11400100;
  return 0;
}



/* 800a4aec */
/* unresolved. loop / visible returns 0 */


undefined4 resident_entry_800a4aec(void)

{
  byte *in_v1;
  
  do {
  } while ((*in_v1 & 0x40) == 0);
  *DAT_800b6564 = 0x11400100;
  return 0;
}



/* 800a4b3c */
/* unresolved. body: DAT_800b6504 = param_1; return; */


void resident_entry_800a4b3c(undefined4 param_1)

{
  DAT_800b6504 = param_1;
  return;
}



/* 800a4b48 */
/* upstream candidate. loop / indirect call expression */


void resident_cd_intr_800a4b48(void)

{
  byte bVar1;
  uint uVar2;
  
  bVar1 = *DAT_800b6520;
  while( true ) {
    uVar2 = resident_cd_getintr_800a34b8();
    if (uVar2 == 0) break;
    if (((uVar2 & 4) != 0) && (DAT_800b6260 != (code *)0x0)) {
      (*DAT_800b6260)(DAT_800b6539,&DAT_800c7ec8);
    }
    if (((uVar2 & 2) != 0) && (DAT_800b625c != (code *)0x0)) {
      (*DAT_800b625c)(DAT_800b6538,&DAT_800c7ec0);
    }
  }
  *DAT_800b6520 = bVar1 & 3;
  return;
}



/* 800a4b50 */
/* unresolved. loop / indirect call expression */


void resident_entry_800a4b50(void)

{
  byte bVar1;
  byte *in_v0;
  uint uVar2;
  
  bVar1 = *in_v0;
  while( true ) {
    uVar2 = resident_cd_getintr_800a34b8();
    if (uVar2 == 0) break;
    if (((uVar2 & 4) != 0) && (DAT_800b6260 != (code *)0x0)) {
      (*DAT_800b6260)(DAT_800b6539,&DAT_800c7ec8);
    }
    if (((uVar2 & 2) != 0) && (DAT_800b625c != (code *)0x0)) {
      (*DAT_800b625c)(DAT_800b6538,&DAT_800c7ec0);
    }
  }
  *DAT_800b6520 = bVar1 & 3;
  return;
}



/* 800a4c28 */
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
  
  if (DAT_800b6578 != DAT_800b6270) {
    iVar4 = ISO9660_OBJ_2F8();
    if (iVar4 == 0) {
      return (CdlFILE *)0x0;
    }
    DAT_800b6578 = DAT_800b6270;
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
      if (0 < DAT_800b6264) {
        pCVar5 = (CdlFILE *)ISO9660_OBJ_2A4(s__s__dir_was_not_found_80024e40,name);
        return pCVar5;
      }
    }
    else {
      *pcVar13 = '\0';
      iVar4 = ISO9660_OBJ_660();
      if (iVar4 == 0) {
        if (0 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
          printf(s_CdSearchFile__disc_error_80024e58);
        }
      }
      else {
        iVar4 = 0;
        if (1 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
          printf(s_CdSearchFile__searching__s____80024e74,acStack_40);
        }
        puVar6 = &DAT_800c7f00;
        pCVar12 = (CdlLOC *)&DAT_800c7ef8;
        iVar14 = 0;
        do {
          if ((&DAT_800c7f00)[iVar14] == '\0') break;
          iVar7 = ISO9660_OBJ_2D8(puVar6,acStack_40);
          if (iVar7 != 0) {
            if (1 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
              printf(s__s__found_80024e94,acStack_40);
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
        if (0 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
          printf(s__s__not_found_80024ea0,acStack_40);
        }
      }
    }
  }
  else if (0 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
    printf(s__s__path_level___d__error_80024e24,name,iVar14);
  }
  return (CdlFILE *)0x0;
}



/* 800a4c38 */
/* unresolved. loop / visible returns 0 / invokes ISO9660_OBJ_108, ISO9660_OBJ_2A4, ISO9660_OBJ_2B0, ISO9660_OBJ_2D8, ISO9660_OBJ_2F8, ISO9660_OBJ_5BC, ISO9660_OBJ_660, printf */


undefined4 resident_entry_800a4c38(undefined4 *param_1,char *param_2)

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
    DAT_800b6578 = DAT_800b6270;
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
      if (0 < DAT_800b6264) {
        uVar5 = ISO9660_OBJ_2A4(s__s__dir_was_not_found_80024e40,param_2);
        return uVar5;
      }
    }
    else {
      *pcVar12 = '\0';
      iVar4 = ISO9660_OBJ_660();
      if (iVar4 == 0) {
        if (0 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
          printf(s_CdSearchFile__disc_error_80024e58);
        }
      }
      else {
        iVar4 = 0;
        if (1 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
          printf(s_CdSearchFile__searching__s____80024e74,local_40);
        }
        puVar6 = &DAT_800c7f00;
        puVar11 = (undefined4 *)&DAT_800c7ef8;
        iVar13 = 0;
        do {
          if ((&DAT_800c7f00)[iVar13] == '\0') break;
          iVar7 = ISO9660_OBJ_2D8(puVar6,local_40);
          if (iVar7 != 0) {
            if (1 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
              printf(s__s__found_80024e94,local_40);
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
        if (0 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
          printf(s__s__not_found_80024ea0,local_40);
        }
      }
    }
  }
  else if (0 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
    printf(s__s__path_level___d__error_80024e24,param_2,iVar13);
  }
  return 0;
}



/* 800a4d30 */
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
      if (0 < DAT_800b6264) {
        uVar1 = ISO9660_OBJ_2A4(s__s__dir_was_not_found_80024e40);
        return uVar1;
      }
    }
    else {
      *unaff_s1 = 0;
      iVar2 = ISO9660_OBJ_660();
      if (iVar2 == 0) {
        if (0 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
          printf(s_CdSearchFile__disc_error_80024e58);
        }
      }
      else {
        iVar2 = 0;
        if (1 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
          printf(s_CdSearchFile__searching__s____80024e74,&stack0x00000010);
        }
        puVar3 = &DAT_800c7f00;
        puVar7 = (undefined4 *)&DAT_800c7ef8;
        iVar8 = 0;
        do {
          if ((&DAT_800c7f00)[iVar8] == '\0') break;
          iVar4 = ISO9660_OBJ_2D8(puVar3,&stack0x00000010);
          if (iVar4 != 0) {
            if (DAT_800b6264 < 2) {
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
            printf(s__s__found_80024e94,&stack0x00000010);
          }
          puVar7 = puVar7 + 6;
          puVar3 = puVar3 + 0x18;
          iVar2 = iVar2 + 1;
          iVar8 = iVar8 + 0x18;
        } while (iVar2 < 0x40);
        if (0 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
          printf(s__s__not_found_80024ea0,&stack0x00000010);
        }
      }
    }
  }
  else if (0 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
    printf(s__s__path_level___d__error_80024e24);
  }
  return 0;
}



/* 800a4d60 */
/* listing expression. visible returns 0 / body: return 0; */


undefined4 resident_return_0_800a4d60(void)

{
  return 0;
}



/* 800a4dc8 */
/* listing expression. visible returns 0 / body: return 0; */


undefined4 resident_return_0_800a4dc8(void)

{
  return 0;
}



/* 800a4df8 */
/* unresolved. loop / visible returns 0 / invokes ISO9660_OBJ_2B0, ISO9660_OBJ_2D8, printf */


undefined4 resident_entry_800a4df8(void)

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
  puVar1 = &DAT_800c7f00;
  puVar6 = (undefined4 *)&DAT_800c7ef8;
  iVar7 = 0;
  do {
    if ((&DAT_800c7f00)[iVar7] == '\0') break;
    iVar2 = ISO9660_OBJ_2D8(puVar1,&stack0x00000010);
    if (iVar2 != 0) {
      if (1 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
        printf(s__s__found_80024e94,&stack0x00000010);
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
  if (0 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
    printf(s__s__not_found_80024ea0,&stack0x00000010);
  }
  return 0;
}



/* 800a4ecc */
/* existing catalogue symbol. invokes printf / body: printf(param_1); */


void ISO9660_OBJ_2A4(char *param_1)

{
                    /* WARNING: Subroutine does not return */
  printf(param_1);
}



/* 800a4ed4 */
/* existing catalogue symbol. visible returns 0 / body: return 0; */


undefined4 ISO9660_OBJ_2AC(void)

{
  return 0;
}



/* 800a4ed8 */
/* existing catalogue symbol. body: return; */


void ISO9660_OBJ_2B0(void)

{
  return;
}



/* 800a4f00 */
/* existing catalogue symbol. invokes strncmp / body: int iVar1; iVar1 = strncmp(param_1,param_2,0xc); return iVar1 == 0; */


bool ISO9660_OBJ_2D8(char *param_1,char *param_2)

{
  int iVar1;
  
  iVar1 = strncmp(param_1,param_2,0xc);
  return iVar1 == 0;
}



/* 800a4f20 */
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
  
  pbVar8 = &DAT_800c9af8;
  iVar4 = ISO9660_OBJ_8FC(1,0x10,&DAT_800c9af8);
  if (iVar4 == 1) {
    iVar4 = strncmp((char *)0x800c9af9,s_CD001_80024edc,5);
    if (iVar4 == 0) {
      puVar6 = local_28 + 3;
      uVar2 = (uint)puVar6 & 3;
      *(uint *)(puVar6 + -uVar2) =
           *(uint *)(puVar6 + -uVar2) & -1 << (uVar2 + 1) * 8 | _DAT_800c9b84 >> (3 - uVar2) * 8;
      local_28._0_4_ = _DAT_800c9b84;
      iVar4 = ISO9660_OBJ_8FC(1,_DAT_800c9b84,&DAT_800c9af8);
      if (iVar4 == 1) {
        if (1 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
          printf(s_CD_newmedia__sarching_dir___80024f38);
        }
        puVar6 = &DAT_800ca2f8;
        iVar4 = 0;
        do {
          if (*pbVar8 == 0) break;
          iVar9 = iVar4 * 0x2c;
          uVar2 = (uint)(pbVar8 + 5) & 3;
          uVar7 = (uint)(pbVar8 + 2) & 3;
          uVar7 = (*(int *)(pbVar8 + 5 + -uVar2) << (3 - uVar2) * 8 |
                  (uint)puVar6 & 0xffffffffU >> (uVar2 + 1) * 8) & -1 << (4 - uVar7) * 8 |
                  *(uint *)(pbVar8 + 2 + -uVar7) >> uVar7 * 8;
          uVar2 = iVar9 + 0x800c8503U & 3;
          puVar3 = (uint *)((iVar9 + 0x800c8503U) - uVar2);
          *puVar3 = *puVar3 & -1 << (uVar2 + 1) * 8 | uVar7 >> (3 - uVar2) * 8;
          *(uint *)(iVar9 + -0x7ff37b00) = uVar7;
          puVar10 = (uchar *)(iVar9 + -0x7ff37afc);
          bVar1 = pbVar8[6];
          iVar4 = iVar4 + 1;
          *(int *)(iVar9 + -0x7ff37b08) = iVar4;
          *(uint *)(iVar9 + -0x7ff37b04) = (uint)bVar1;
          memcpy(puVar10,pbVar8 + 8,(uint)*pbVar8);
          puVar10[*pbVar8] = '\0';
          puVar6 = (undefined *)((uint)*pbVar8 + (*pbVar8 & 1) + 8);
          pbVar8 = pbVar8 + (int)puVar6;
          if (1 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
            printf(s___08x__04x__04x__s_80024f58,*(undefined4 *)(iVar9 + -0x7ff37b00),
                   *(undefined4 *)(iVar9 + -0x7ff37b08),*(undefined4 *)(iVar9 + -0x7ff37b04),puVar10
                  );
          }
          if (0x7f < iVar4) goto ISO9660_OBJ_564;
        } while (pbVar8 < &DAT_800ca2f8);
        if (iVar4 < 0x80) {
          *(undefined4 *)(iVar4 * 0x2c + -0x7ff37b04) = 0;
        }
ISO9660_OBJ_564:
        DAT_800b6574 = 0;
        uVar5 = 1;
        if (1 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
          printf(s_CD_newmedia___d_dir_entries_foun_80024f6c,iVar4);
        }
      }
      else {
        uVar5 = 0;
        if (0 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
          printf(s_CD_newmedia__Read_error__PT__08x_80024f14,local_28._0_4_);
        }
      }
    }
    else {
      uVar5 = 0;
      if (0 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
        printf(s_CD_newmedia__Disc_format_error_i_80024ee4);
      }
    }
  }
  else {
    uVar5 = 0;
    if (0 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
      printf(s_CD_newmedia__Read_error_in_cd_re_80024eb0);
    }
  }
  return uVar5;
}



/* 800a4f8c */
/* listing expression. visible returns 0 / body: return 0; */


undefined4 resident_return_0_800a4f8c(void)

{
  return 0;
}



/* 800a4fcc */
/* listing expression. visible returns 0 / body: return 0; */


undefined4 resident_return_0_800a4fcc(void)

{
  return 0;
}



/* 800a5024 */
/* listing expression. visible returns 0 / body: return 0; */


undefined4 resident_return_0_800a5024(void)

{
  return 0;
}



/* 800a51b8 */
/* listing expression. visible returns 1 / body: return 1; */


undefined4 resident_return_1_800a51b8(void)

{
  return 1;
}



/* 800a51bc */
/* existing catalogue symbol. body: return; */


void ISO9660_OBJ_594(void)

{
  return;
}



/* 800a51e4 */
/* existing catalogue symbol. loop / visible returns 0xffffffff / invokes ISO9660_OBJ_640, strcmp */


undefined4 ISO9660_OBJ_5BC(int param_1,char *param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  char *pcVar5;
  
  iVar3 = 0;
  pcVar5 = (char *)0x800c8504;
  iVar4 = 0;
  while( true ) {
    if (*(int *)(iVar4 + -0x7ff37b04) == 0) {
      return 0xffffffff;
    }
    if ((*(int *)(iVar4 + -0x7ff37b04) == param_1) && (iVar1 = strcmp(param_2,pcVar5), iVar1 == 0))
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



/* 800a5268 */
/* existing catalogue symbol. body: return; */


void ISO9660_OBJ_640(void)

{
  return;
}



/* 800a5288 */
/* existing catalogue symbol. invokes ISO9660_OBJ_7F0, ISO9660_OBJ_8FC, printf */


/* WARNING: Removing unreachable block (ram,0x800a53c0) */
/* WARNING: Removing unreachable block (ram,0x800a53c8) */
/* WARNING: Removing unreachable block (ram,0x800a53e0) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 ISO9660_OBJ_660(int param_1)

{
  undefined *puVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined auStack_28 [8];
  
  if (param_1 == DAT_800b6574) {
    uVar4 = 1;
  }
  else {
    iVar3 = ISO9660_OBJ_8FC(1,*(undefined4 *)(param_1 * 0x2c + -0x7ff37b2c),&DAT_800c9af8);
    if (iVar3 == 1) {
      if (1 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
        printf(s_CD_cachefile__searching____80024fb0);
      }
      if (DAT_800c9af8 != '\0') {
        auStack_28._0_4_ = _DAT_800c9afc << 0x10 | _DAT_800c9af8 >> 0x10;
        puVar1 = auStack_28 + 3;
        uVar2 = (uint)puVar1 & 3;
        *(uint *)(puVar1 + -uVar2) =
             *(uint *)(puVar1 + -uVar2) & -1 << (uVar2 + 1) * 8 |
             (uint)auStack_28._0_4_ >> (3 - uVar2) * 8;
        resident_entry_800a5f68(auStack_28._0_4_,&DAT_800c7ef8);
        _DAT_800c7efc = _DAT_800c9b04 << 0x10 | _DAT_800c9b00 >> 0x10;
        _DAT_800c7f00 = DAT_80024fcc;
        uVar4 = ISO9660_OBJ_7F0();
        return uVar4;
      }
      _DAT_800c7f00 = _DAT_800c7f00 & 0xff00;
      uVar4 = 1;
      DAT_800b6574 = param_1;
      if (1 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
        printf(s_CD_cachefile___d_files_found_80024ff0,0);
      }
    }
    else {
      uVar4 = 0xffffffff;
      if (0 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
        printf(s_CD_cachefile__dir_not_found_80024f90);
      }
    }
  }
  return uVar4;
}



/* 800a5290 */
/* unresolved. invokes ISO9660_OBJ_7F0, ISO9660_OBJ_8FC, printf */


/* WARNING: Removing unreachable block (ram,0x800a53c0) */
/* WARNING: Removing unreachable block (ram,0x800a53c8) */
/* WARNING: Removing unreachable block (ram,0x800a53e0) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_entry_800a5290(int param_1)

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
    iVar3 = ISO9660_OBJ_8FC(1,*(undefined4 *)(param_1 * 0x2c + -0x7ff37b2c),&DAT_800c9af8);
    if (iVar3 == 1) {
      if (1 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
        printf(s_CD_cachefile__searching____80024fb0);
      }
      if (DAT_800c9af8 != '\0') {
        local_28._0_4_ = _DAT_800c9afc << 0x10 | _DAT_800c9af8 >> 0x10;
        puVar1 = local_28 + 3;
        uVar2 = (uint)puVar1 & 3;
        *(uint *)(puVar1 + -uVar2) =
             *(uint *)(puVar1 + -uVar2) & -1 << (uVar2 + 1) * 8 |
             (uint)local_28._0_4_ >> (3 - uVar2) * 8;
        resident_entry_800a5f68(local_28._0_4_,&DAT_800c7ef8);
        _DAT_800c7efc = _DAT_800c9b04 << 0x10 | _DAT_800c9b00 >> 0x10;
        _DAT_800c7f00 = DAT_80024fcc;
        uVar4 = ISO9660_OBJ_7F0();
        return uVar4;
      }
      _DAT_800c7f00 = _DAT_800c7f00 & 0xff00;
      uVar4 = 1;
      DAT_800b6574 = param_1;
      if (1 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
        printf(s_CD_cachefile___d_files_found_80024ff0,0);
      }
    }
    else {
      uVar4 = 0xffffffff;
      if (0 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
        printf(s_CD_cachefile__dir_not_found_80024f90);
      }
    }
  }
  return uVar4;
}



/* 800a531c */
/* listing expression. visible returns 0xffffffff / body: return 0xffffffff; */


undefined4 resident_return_0xffffffff_800a531c(void)

{
  return 0xffffffff;
}



/* 800a5348 */
/* unresolved. visible returns 1 / invokes ISO9660_OBJ_7F0, printf */


/* WARNING: Removing unreachable block (ram,0x800a53c0) */
/* WARNING: Removing unreachable block (ram,0x800a53c8) */
/* WARNING: Removing unreachable block (ram,0x800a53e0) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_entry_800a5348(void)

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
    resident_entry_800a5f68(param_7,&DAT_800c7ef8);
    uVar1 = (uint)(unaff_s0 + 0xd) & 3;
    uVar2 = (uint)(unaff_s0 + 10) & 3;
    _DAT_800c7efc =
         (*(int *)(unaff_s0 + 0xd + -uVar1) << (3 - uVar1) * 8 |
         extraout_v1 & 0xffffffffU >> (uVar1 + 1) * 8) & -1 << (4 - uVar2) * 8 |
         *(uint *)(unaff_s0 + 10 + -uVar2) >> uVar2 * 8;
    _DAT_800c7f00 = DAT_80024fcc;
    uVar4 = ISO9660_OBJ_7F0();
    return uVar4;
  }
  DAT_800b6574 = unaff_s6;
  _DAT_800c7f00 = _DAT_800c7f00 & 0xff00;
  if (DAT_800b6264 < 2) {
    return 1;
  }
                    /* WARNING: Subroutine does not return */
  printf(s_CD_cachefile___d_files_found_80024ff0,0);
}



/* 800a53fc */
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
  if (1 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
    printf(s____02x__02x__02x___8d__s_80024fd4,(uint)(byte)(&DAT_800c7ef8)[unaff_s1],
           (uint)*(byte *)(unaff_s1 + -0x7ff38107),(uint)*(byte *)(unaff_s1 + -0x7ff38106));
  }
  iVar8 = unaff_s2 + 1;
  pbVar7 = unaff_s0 + *unaff_s0;
  if (((0x3f < iVar8) || ((byte *)0x800ca2f7 < pbVar7)) || (*pbVar7 == 0)) {
    DAT_800b6574 = unaff_s6;
    if (iVar8 < 0x40) {
      (&DAT_800c7f00)[iVar8 * 0x18] = 0;
    }
    if (1 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
      printf(s_CD_cachefile___d_files_found_80024ff0,iVar8);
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
  resident_entry_800a5f68(in_stack_00000018,unaff_s4 + 0x18);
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
  uVar3 = DAT_80024fd2;
  if (iVar8 == 0) {
    *(undefined2 *)(unaff_s5 + 8) = DAT_80024fcc;
    uVar5 = ISO9660_OBJ_7F0();
    return uVar5;
  }
  if (iVar8 != 1) {
    uVar5 = ISO9660_OBJ_7D4();
    return uVar5;
  }
  *(undefined2 *)(unaff_s5 + 0x20) = DAT_80024fd0;
  *(undefined *)(unaff_s5 + 0x22) = uVar3;
  uVar5 = ISO9660_OBJ_7F0(unaff_s3 + 0x18);
  return uVar5;
}



/* 800a5418 */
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
  
  if (1 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
    printf(s____02x__02x__02x___8d__s_80024fd4,(uint)(byte)(&DAT_800c7ef8)[unaff_s1],
           (uint)*(byte *)(unaff_s1 + -0x7ff38107),(uint)*(byte *)(unaff_s1 + -0x7ff38106));
  }
  iVar8 = unaff_s2 + 1;
  pbVar7 = unaff_s0 + *unaff_s0;
  if (((0x3f < iVar8) || ((byte *)0x800ca2f7 < pbVar7)) || (*pbVar7 == 0)) {
    DAT_800b6574 = unaff_s6;
    if (iVar8 < 0x40) {
      (&DAT_800c7f00)[iVar8 * 0x18] = 0;
    }
    if (1 < DAT_800b6264) {
                    /* WARNING: Subroutine does not return */
      printf(s_CD_cachefile___d_files_found_80024ff0,iVar8);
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
  resident_entry_800a5f68(in_stack_00000018,unaff_s4 + 0x18);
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
  uVar3 = DAT_80024fd2;
  if (iVar8 == 0) {
    *(undefined2 *)(unaff_s5 + 8) = DAT_80024fcc;
    uVar5 = ISO9660_OBJ_7F0();
    return uVar5;
  }
  if (iVar8 != 1) {
    uVar5 = ISO9660_OBJ_7D4();
    return uVar5;
  }
  *(undefined2 *)(unaff_s5 + 0x20) = DAT_80024fd0;
  *(undefined *)(unaff_s5 + 0x22) = uVar3;
  uVar5 = ISO9660_OBJ_7F0(unaff_s3 + 0x18);
  return uVar5;
}



/* 800a54f8 */
/* existing catalogue symbol. visible returns 1 / body: return 1; */


undefined4 ISO9660_OBJ_8D0(void)

{
  return 1;
}



/* 800a54fc */
/* existing catalogue symbol. body: return; */


void ISO9660_OBJ_8D4(void)

{
  return;
}



/* 800a5524 */
/* existing catalogue symbol. invokes CdRead, CdReadSync */


bool ISO9660_OBJ_8FC(int param_1,undefined4 param_2,u_long *param_3)

{
  int iVar1;
  undefined auStack_18 [8];
  
  resident_entry_800a5f68(param_2,auStack_18);
  resident_entry_800a3054(2,auStack_18,0);
  CdRead(param_1,param_3,0x80);
  iVar1 = CdReadSync(0,(u_char *)0x0);
  return iVar1 == 0;
}



/* 800a5598 */
/* existing catalogue symbol. body: FUN_800a302c(DAT_800b65ac); DAT_800b65a8 = 0; return; */


void CDR_1_OBJ_0(void)

{
  resident_entry_800a302c(DAT_800b65ac);
  DAT_800b65a8 = 0;
  return;
}



/* 800a55cc */
/* existing catalogue symbol. indirect call expression / invokes CDR_1_OBJ_19C, CDR_1_OBJ_378, CDR_1_OBJ_D4, DsGetSector, DsPosToInt, VSync, puts */


void CDR_1_OBJ_34(char param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  DslLOC aDStack_20 [4];
  
  DAT_800b65b8 = param_2;
  if (param_1 == '\x01') {
    if (0 < DAT_800b6598) {
      if (DAT_800b6594 == 0x200) {
        if ((DAT_800b61c8 & 1) != 0) {
          resident_entry_800a3470(0);
          resident_entry_800a3450(aDStack_20,3);
          resident_entry_800a3494(0);
          resident_entry_800a3470(CDR_1_OBJ_2A8);
          CDR_1_OBJ_D4();
          return;
        }
        DsGetSector(aDStack_20,3);
        iVar1 = DsPosToInt(aDStack_20);
        if (iVar1 != DAT_800b65a4) {
          puts(s_CdRead__sector_error_80025014);
          DAT_800b6598 = -1;
        }
      }
      if ((DAT_800b61c8 & 1) != 0) {
        resident_entry_800a3450(DAT_800b658c,DAT_800b6594);
        CDR_1_OBJ_19C();
        return;
      }
      DsGetSector(DAT_800b658c,DAT_800b6594);
      DAT_800b658c = (void *)((int)DAT_800b658c + DAT_800b6594 * 4);
      DAT_800b6598 = DAT_800b6598 + -1;
      DAT_800b65a4 = DAT_800b65a4 + 1;
      CDR_1_OBJ_19C();
      return;
    }
  }
  else {
    DAT_800b6598 = -1;
  }
  DAT_800b659c = VSync(-1);
  if (DAT_800b6598 < 0) {
    CDR_1_OBJ_378(1);
  }
  iVar1 = VSync(-1);
  if (DAT_800b65a0 + 0x4b0 < iVar1) {
    DAT_800b6598 = -1;
  }
  if ((DAT_800b6598 == 0) || (iVar1 = VSync(-1), DAT_800b65a0 + 0x4b0 < iVar1)) {
    resident_entry_800a3040(DAT_800b65b0);
    if ((DAT_800b61c8 & 1) != 0) {
      resident_entry_800a3470(DAT_800b65b4);
    }
    resident_entry_800a302c(CDR_1_OBJ_0);
    resident_entry_800a3190(9,0);
    DAT_800b65a8 = 1;
    if (DAT_800b61c4 != (code *)0x0) {
      uVar2 = 5;
      if (DAT_800b6598 == 0) {
        uVar2 = 2;
      }
      (*DAT_800b61c4)(uVar2,param_2);
    }
  }
  return;
}



/* 800a566c */
/* existing catalogue symbol. invokes CDR_1_OBJ_19C, DsGetSector, DsPosToInt, puts */


void CDR_1_OBJ_D4(void)

{
  int iVar1;
  
  iVar1 = DsPosToInt((DslLOC *)&stack0x00000010);
  if (iVar1 != DAT_800b65a4) {
    puts(s_CdRead__sector_error_80025014);
    DAT_800b6598 = -1;
  }
  if ((DAT_800b61c8 & 1) != 0) {
    resident_entry_800a3450(DAT_800b658c,DAT_800b6594);
    CDR_1_OBJ_19C();
    return;
  }
  DsGetSector(DAT_800b658c,DAT_800b6594);
  DAT_800b658c = (void *)((int)DAT_800b658c + DAT_800b6594 * 4);
  DAT_800b6598 = DAT_800b6598 + -1;
  DAT_800b65a4 = DAT_800b65a4 + 1;
  CDR_1_OBJ_19C();
  return;
}



/* 800a5730 */
/* existing catalogue symbol. indirect call expression / invokes CDR_1_OBJ_378, VSync */


void CDR_1_OBJ_198(void)

{
  undefined4 in_v0;
  int iVar1;
  int in_v1;
  undefined4 uVar2;
  
  *(undefined4 *)(in_v1 + 0x14) = in_v0;
  DAT_800b659c = VSync(-1);
  if (DAT_800b6598 < 0) {
    CDR_1_OBJ_378(1);
  }
  iVar1 = VSync(-1);
  if (DAT_800b65a0 + 0x4b0 < iVar1) {
    DAT_800b6598 = -1;
  }
  if ((DAT_800b6598 == 0) || (iVar1 = VSync(-1), DAT_800b65a0 + 0x4b0 < iVar1)) {
    resident_entry_800a3040(DAT_800b65b0);
    if ((DAT_800b61c8 & 1) != 0) {
      resident_entry_800a3470(DAT_800b65b4);
    }
    resident_entry_800a302c(CDR_1_OBJ_0);
    resident_entry_800a3190(9,0);
    DAT_800b65a8 = 1;
    if (DAT_800b61c4 != (code *)0x0) {
      uVar2 = 5;
      if (DAT_800b6598 == 0) {
        uVar2 = 2;
      }
      (*DAT_800b61c4)(uVar2);
    }
  }
  return;
}



/* 800a5734 */
/* existing catalogue symbol. indirect call expression / invokes CDR_1_OBJ_378, VSync */


void CDR_1_OBJ_19C(void)

{
  int iVar1;
  undefined4 uVar2;
  
  DAT_800b659c = VSync(-1);
  if (DAT_800b6598 < 0) {
    CDR_1_OBJ_378(1);
  }
  iVar1 = VSync(-1);
  if (DAT_800b65a0 + 0x4b0 < iVar1) {
    DAT_800b6598 = -1;
  }
  if ((DAT_800b6598 == 0) || (iVar1 = VSync(-1), DAT_800b65a0 + 0x4b0 < iVar1)) {
    resident_entry_800a3040(DAT_800b65b0);
    if ((DAT_800b61c8 & 1) != 0) {
      resident_entry_800a3470(DAT_800b65b4);
    }
    resident_entry_800a302c(CDR_1_OBJ_0);
    resident_entry_800a3190(9,0);
    DAT_800b65a8 = 1;
    if (DAT_800b61c4 != (code *)0x0) {
      uVar2 = 5;
      if (DAT_800b6598 == 0) {
        uVar2 = 2;
      }
      (*DAT_800b61c4)(uVar2);
    }
  }
  return;
}



/* 800a5840 */
/* existing catalogue symbol. indirect call expression */


void CDR_1_OBJ_2A8(void)

{
  DAT_800b658c = DAT_800b658c + DAT_800b6594 * 4;
  DAT_800b6598 = DAT_800b6598 + -1;
  DAT_800b65a4 = DAT_800b65a4 + 1;
  if (DAT_800b6598 == 0) {
    resident_entry_800a3040(DAT_800b65b0);
    if ((DAT_800b61c8 & 1) != 0) {
      resident_entry_800a3470(DAT_800b65b4);
    }
    resident_entry_800a302c(CDR_1_OBJ_0);
    resident_entry_800a3190(9,0);
    DAT_800b65a8 = 1;
    if (DAT_800b61c4 != (code *)0x0) {
      (*DAT_800b61c4)(2,DAT_800b65b8);
    }
  }
  return;
}



/* 800a5910 */
/* existing catalogue symbol. invokes CDR_1_OBJ_548, DsPosToInt, VSync, puts */


undefined4 CDR_1_OBJ_378(int param_1)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  DslLOC *p;
  uint uVar4;
  undefined local_18 [8];
  
  resident_entry_800a302c(0);
  resident_entry_800a3040(0);
  if ((DAT_800b61c8 & 1) != 0) {
    resident_entry_800a3470(0);
  }
  uVar1 = resident_cd_status_800a2ea8();
  if ((uVar1 & 0x10) != 0) {
    uVar1 = VSync(-1);
    if ((uVar1 & 0x3f) == 0) {
      puts(s_CdRead__Shell_open____8002502c);
    }
    resident_entry_800a3190(1,0);
    DAT_800b65a0 = VSync(-1);
    DAT_800b6598 = 0xffffffff;
    uVar2 = CDR_1_OBJ_548();
    return uVar2;
  }
  if (param_1 != 0) {
    puts(s_CdRead__retry____80025044);
    resident_entry_800a3054(9,0,0);
    uVar2 = resident_entry_800a2ed8();
    iVar3 = resident_entry_800a3054(2,uVar2,0);
    if (iVar3 == 0) goto CDR_1_OBJ_4B4;
  }
  resident_entry_800a2f50();
  local_18[0] = (undefined)DAT_800b6590;
  uVar4 = DAT_800b6590 & 0xff;
  uVar1 = resident_cd_mode_800a2eb8();
  if (((uVar4 == uVar1) && (param_1 == 0)) || (iVar3 = resident_entry_800a3054(0xe,local_18,0), iVar3 != 0)) {
    p = (DslLOC *)resident_entry_800a2ed8();
    DAT_800b65a4 = DsPosToInt(p);
    resident_entry_800a3040(CDR_1_OBJ_34);
    if ((DAT_800b61c8 & 1) != 0) {
      resident_entry_800a3470(CDR_1_OBJ_2A8);
    }
    DAT_800b658c = DAT_800b6588;
    resident_entry_800a3190(6,0);
    DAT_800b6598 = DAT_800b6584;
    DAT_800b659c = VSync(-1);
    return DAT_800b6598;
  }
CDR_1_OBJ_4B4:
  DAT_800b6598 = 0xffffffff;
  uVar2 = CDR_1_OBJ_548();
  return uVar2;
}



/* 800a5ae0 */
/* existing catalogue symbol. body: return; */


void CDR_1_OBJ_548(void)

{
  return;
}



/* 800a5af8 */
/* existing catalogue symbol. loop / invokes CDR_1_OBJ_634, VSync */


/* WARNING: Removing unreachable block (ram,0x800a5bd4) */
/* WARNING: Removing unreachable block (ram,0x800a5c00) */
/* WARNING: Removing unreachable block (ram,0x800a5c0c) */
/* WARNING: Removing unreachable block (ram,0x800a5c40) */
/* WARNING: Removing unreachable block (ram,0x800a5c58) */
/* WARNING: Removing unreachable block (ram,0x800a5c5c) */
/* WARNING: Removing unreachable block (ram,0x800a5b64) */
/* WARNING: Removing unreachable block (ram,0x800a5c74) */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void CdReadBreak(void)

{
  int iVar1;
  int iVar2;
  
  if ((DAT_800b61c8 & 1) != 0) {
    resident_entry_800a3494(0);
  }
  DAT_800b6598 = 0;
  if (DAT_800b65a8 == 0) {
    CDR_1_OBJ_634();
    return;
  }
  iVar1 = VSync(-1);
  do {
    if (DAT_800b65a8 == 0) {
      return;
    }
    iVar2 = VSync(-1);
  } while ((uint)(iVar2 - iVar1) < 0x79);
  resident_entry_800a302c(DAT_800b65ac);
  DAT_800b65a8 = 0;
  CDR_1_OBJ_634();
  return;
}



/* 800a5b00 */
/* unresolved. loop / invokes CDR_1_OBJ_634, VSync */


/* WARNING: Removing unreachable block (ram,0x800a5bd4) */
/* WARNING: Removing unreachable block (ram,0x800a5c00) */
/* WARNING: Removing unreachable block (ram,0x800a5c0c) */
/* WARNING: Removing unreachable block (ram,0x800a5c40) */
/* WARNING: Removing unreachable block (ram,0x800a5c58) */
/* WARNING: Removing unreachable block (ram,0x800a5c5c) */
/* WARNING: Removing unreachable block (ram,0x800a5b64) */
/* WARNING: Removing unreachable block (ram,0x800a5c74) */

void resident_entry_800a5b00(void)

{
  uint in_v0;
  int iVar1;
  int iVar2;
  
  if ((in_v0 & 1) != 0) {
    resident_entry_800a3494(0);
  }
  DAT_800b6598 = 0;
  if (DAT_800b65a8 == 0) {
    CDR_1_OBJ_634();
    return;
  }
  iVar1 = VSync(-1);
  do {
    if (DAT_800b65a8 == 0) {
      return;
    }
    iVar2 = VSync(-1);
  } while ((uint)(iVar2 - iVar1) < 0x79);
  resident_entry_800a302c(DAT_800b65ac);
  DAT_800b65a8 = 0;
  CDR_1_OBJ_634();
  return;
}



/* 800a5bcc */
/* existing catalogue symbol. loop / invokes CDR_1_OBJ_6EC, VSync */


void CDR_1_OBJ_634(void)

{
  int in_v0;
  int iVar1;
  int iVar2;
  
  if (in_v0 != 0) {
    resident_entry_800a3040(DAT_800b65b0);
    if ((DAT_800b61c8 & 1) != 0) {
      resident_entry_800a3470(DAT_800b65b4);
    }
    resident_entry_800a302c(CDR_1_OBJ_0);
    resident_entry_800a3190(9,0);
    DAT_800b65a8 = 1;
    iVar1 = VSync(-1);
    while (DAT_800b65a8 != 0) {
      iVar2 = VSync(-1);
      if (0x78 < (uint)(iVar2 - iVar1)) {
        resident_entry_800a302c(DAT_800b65ac);
        DAT_800b65a8 = 0;
        CDR_1_OBJ_6EC();
        return;
      }
    }
  }
  return;
}



/* 800a5c84 */
/* existing catalogue symbol. body: return; */


void CDR_1_OBJ_6EC(void)

{
  return;
}



/* 800a5c98 */
/* existing catalogue symbol. loop / invokes CDR_1_OBJ_77C, CDR_1_OBJ_7E4, CDR_1_OBJ_7F0, VSync */


int CdRead(int sectors,u_long *buf,int mode)

{
  int iVar1;
  int iVar2;
  
  if (DAT_800b65a8 != 0) {
    iVar1 = VSync(-1);
    while (DAT_800b65a8 != 0) {
      iVar2 = VSync(-1);
      if (0x78 < (uint)(iVar2 - iVar1)) {
        resident_entry_800a302c(DAT_800b65ac);
        DAT_800b65a8 = 0;
        iVar1 = CDR_1_OBJ_77C();
        return iVar1;
      }
    }
  }
  DAT_800b6590 = mode;
  if ((mode & 0x30U) != 0) {
    if ((mode & 0x30U) != 0x20) {
      iVar1 = CDR_1_OBJ_7E4();
      return iVar1;
    }
    DAT_800b6594 = 0x249;
    iVar1 = CDR_1_OBJ_7F0();
    return iVar1;
  }
  DAT_800b6594 = 0x200;
  iVar1 = CDR_1_OBJ_7F0();
  return iVar1;
}



/* 800a5d14 */
/* existing catalogue symbol. invokes CDR_1_OBJ_7E4, CDR_1_OBJ_7F0 */


void CDR_1_OBJ_77C(void)

{
  uint unaff_s2;
  
  DAT_800b6590 = unaff_s2;
  if ((unaff_s2 & 0x30) == 0) {
    DAT_800b6594 = 0x200;
    CDR_1_OBJ_7F0();
    return;
  }
  if ((unaff_s2 & 0x30) != 0x20) {
    CDR_1_OBJ_7E4();
    return;
  }
  DAT_800b6594 = 0x249;
  CDR_1_OBJ_7F0();
  return;
}



/* 800a5d44 */
/* existing catalogue symbol. invokes CDR_1_OBJ_77C */


void CDR_1_OBJ_7AC(void)

{
  resident_entry_800a302c(DAT_800b65ac);
  DAT_800b65a8 = 0;
  CDR_1_OBJ_77C();
  return;
}



/* 800a5d7c */
/* existing catalogue symbol. invokes CDR_1_OBJ_378, VSync */


bool CDR_1_OBJ_7E4(void)

{
  undefined4 in_v0;
  uint uVar1;
  int iVar2;
  undefined4 unaff_s3;
  undefined4 unaff_s4;
  
  DAT_800b6590 = DAT_800b6590 | 0x20;
  DAT_800b6584 = unaff_s4;
  DAT_800b6588 = unaff_s3;
  DAT_800b6594 = in_v0;
  DAT_800b65ac = resident_entry_800a302c(0);
  DAT_800b65b0 = resident_entry_800a3040(0);
  if ((DAT_800b61c8 & 1) != 0) {
    DAT_800b65b4 = resident_entry_800a3470(0);
  }
  DAT_800b65a0 = VSync(-1);
  uVar1 = resident_cd_status_800a2ea8();
  if ((uVar1 & 0xe0) != 0) {
    resident_entry_800a32c4(9,0,0);
  }
  iVar2 = CDR_1_OBJ_378(0);
  return 0 < iVar2;
}



/* 800a5d88 */
/* existing catalogue symbol. invokes CDR_1_OBJ_378, VSync */


bool CDR_1_OBJ_7F0(void)

{
  uint uVar1;
  int iVar2;
  undefined4 unaff_s3;
  undefined4 unaff_s4;
  
  DAT_800b6590 = DAT_800b6590 | 0x20;
  DAT_800b6584 = unaff_s4;
  DAT_800b6588 = unaff_s3;
  DAT_800b65ac = resident_entry_800a302c(0);
  DAT_800b65b0 = resident_entry_800a3040(0);
  if ((DAT_800b61c8 & 1) != 0) {
    DAT_800b65b4 = resident_entry_800a3470(0);
  }
  DAT_800b65a0 = VSync(-1);
  uVar1 = resident_cd_status_800a2ea8();
  if ((uVar1 & 0xe0) != 0) {
    resident_entry_800a32c4(9,0,0);
  }
  iVar2 = CDR_1_OBJ_378(0);
  return 0 < iVar2;
}



/* 800a5e34 */
/* existing catalogue symbol. loop / invokes CDR_1_OBJ_378, CDR_1_OBJ_934, VSync */


int CdReadSync(int mode,u_char *result)

{
  int iVar1;
  int iVar2;
  
  do {
    iVar1 = VSync(-1);
    iVar2 = -1;
    if ((iVar1 <= DAT_800b65a0 + 0x4b0) &&
       ((DAT_800b6598 < 0 || (iVar1 = VSync(-1), iVar2 = DAT_800b6598, DAT_800b659c + 0x3c < iVar1))
       )) {
      CDR_1_OBJ_378(1);
      iVar2 = CDR_1_OBJ_934();
      return iVar2;
    }
  } while ((mode == 0) && (((DAT_800b65a8 != 0 && (iVar2 == 0)) || (0 < iVar2))));
  resident_entry_800a300c(1,result);
  if ((DAT_800b65a8 != 0) && (iVar2 == 0)) {
    iVar2 = 1;
  }
  return iVar2;
}



/* 800a5ecc */
/* existing catalogue symbol. loop / invokes CDR_1_OBJ_378, CDR_1_OBJ_934, VSync */


int CDR_1_OBJ_934(void)

{
  int iVar1;
  int unaff_s0;
  int *unaff_s1;
  int *unaff_s2;
  int unaff_s3;
  
  while ((unaff_s3 == 0 && (((*unaff_s2 != 0 && (unaff_s0 == 0)) || (0 < unaff_s0))))) {
    iVar1 = VSync(-1);
    unaff_s0 = -1;
    if (iVar1 <= *unaff_s1 + 0x4b0) {
      if ((unaff_s1[-2] < 0) || (iVar1 = VSync(-1), unaff_s1[-1] + 0x3c < iVar1)) {
        CDR_1_OBJ_378(1);
        iVar1 = CDR_1_OBJ_934();
        return iVar1;
      }
      unaff_s0 = unaff_s1[-2];
    }
  }
  resident_entry_800a300c(1);
  if ((*unaff_s2 != 0) && (unaff_s0 == 0)) {
    unaff_s0 = 1;
  }
  return unaff_s0;
}



/* 800a5f38 */
/* upstream candidate. Purpose unresolved */


undefined4 resident_cd_read_callback_800a5f38(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = DAT_800b61c4;
  DAT_800b61c4 = param_1;
  return uVar1;
}



/* 800a5f4c */
/* upstream candidate. Purpose unresolved */


undefined4 resident_cd_read_mode_800a5f4c(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = DAT_800b61c8;
  DAT_800b61c8 = param_1;
  return uVar1;
}



/* 800a5f68 */
/* unresolved. Purpose unresolved */


void resident_entry_800a5f68(int param_1,char *param_2)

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



/* 800a606c */
/* existing catalogue symbol. Purpose unresolved */


/* Possible SYS.OBJ/CdPosToInt */

int DsPosToInt(DslLOC *p)

{
  return (((uint)(p->minute >> 4) * 10 + (p->minute & 0xf)) * 0x3c +
         (uint)(p->second >> 4) * 10 + (p->second & 0xf)) * 0x4b +
         (uint)(p->sector >> 4) * 10 + (p->sector & 0xf) + -0x96;
}



/* 800a60f8 */
/* existing catalogue symbol. invokes GEO_00_OBJ_2C, sin_1 */


int rsin(int a)

{
  int iVar1;
  
  if (-1 < a) {
    sin_1(a & 0xfff);
    iVar1 = GEO_00_OBJ_2C();
    return iVar1;
  }
  iVar1 = sin_1(-a & 0xfff);
  return -iVar1;
}



/* 800a6124 */
/* existing catalogue symbol. body: return; */


void GEO_00_OBJ_2C(void)

{
  return;
}



/* 800a6134 */
/* existing catalogue symbol. invokes GEO_00_OBJ_C4 */


int sin_1(int param_1)

{
  int iVar1;
  
  if (0x800 < param_1) {
    if (0xc00 < param_1) {
      iVar1 = GEO_00_OBJ_C4();
      return iVar1;
    }
    return -(int)*(short *)(&DAT_800b55c4 + param_1 * 2);
  }
  if (param_1 < 0x401) {
    iVar1 = GEO_00_OBJ_C4();
    return iVar1;
  }
  iVar1 = GEO_00_OBJ_C4();
  return iVar1;
}



/* 800a61bc */
/* existing catalogue symbol. body: return; */


void GEO_00_OBJ_C4(void)

{
  return;
}



/* 800a61c8 */
/* existing catalogue symbol. invokes GEO_01_OBJ_98 */


int rcos(int a)

{
  int iVar1;
  uint uVar2;
  
  if (a < 0) {
    a = -a;
  }
  uVar2 = a & 0xfff;
  if (uVar2 < 0x801) {
    if (uVar2 < 0x401) {
      iVar1 = GEO_01_OBJ_98();
      return iVar1;
    }
    iVar1 = GEO_01_OBJ_98();
    return iVar1;
  }
  if (0xc00 < uVar2) {
    iVar1 = GEO_01_OBJ_98();
    return iVar1;
  }
  return -(int)*(short *)(&DAT_800b65c4 + (0xc00 - uVar2) * 2);
}



/* 800a6260 */
/* existing catalogue symbol. body: return; */


void GEO_01_OBJ_98(void)

{
  return;
}



/* 800a6270 */
/* upstream candidate. invokes _patch_gte, gte_ldDQA, gte_ldDQB, gte_ldH, gte_ldOFX, gte_ldOFY, gte_ldZSF3, gte_ldZSF4, setCopReg */


uint resident_init_geom_800a6270(void)

{
  undefined4 unaff_retaddr;
  
  DAT_800b6f54 = unaff_retaddr;
  _patch_gte();
  setCopReg(0,Status,Status | 0x40000000,0);
  gte_ldZSF3(0x155);
  gte_ldZSF4(0x100);
  gte_ldH(1000);
  gte_ldDQA(0xffffef9e);
  gte_ldDQB(0x1400000);
  gte_ldOFX(0);
  gte_ldOFY(0);
  return Status | 0x40000000;
}



/* 800a62f8 */
/* existing catalogue symbol. visible returns 0 / invokes gte_ldLZCS, gte_stLZCR */


/* WARNING: Instruction at (ram,0x800a6340) overlaps instruction at (ram,0x800a633c)
    */

long SquareRoot0(long a)

{
  uint uVar1;
  int iVar2;
  
  gte_ldLZCS(a);
  uVar1 = gte_stLZCR();
  if (uVar1 != 0x20) {
    uVar1 = uVar1 & 0xfffffffe;
    if ((int)(uVar1 - 0x18) < 0) {
      iVar2 = a >> (0x18 - uVar1 & 0x1f);
    }
    else {
      iVar2 = a << (uVar1 - 0x18 & 0x1f);
    }
    return (uint)((int)*(short *)(&DAT_800b6dd4 + (iVar2 + -0x40) * 2) <<
                 ((int)(0x1f - uVar1) >> 1 & 0x1fU)) >> 0xc;
  }
  return 0;
}



/* 800a6388 */
/* existing catalogue symbol. invokes gte_ldLZCS, gte_stLZCR */


/* WARNING: Instruction at (ram,0x800a63d8) overlaps instruction at (ram,0x800a63d4)
    */

void InvSquareRoot(long a,long *b,long *c)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  
  gte_ldLZCS(a);
  uVar2 = gte_stLZCR();
  if ((uVar2 != 0x20) && (uVar2 != 0)) {
    uVar2 = uVar2 & 0xfffffffe;
    if ((int)(uVar2 - 0x18) < 0) {
      iVar3 = a >> (0x18 - uVar2 & 0x1f);
    }
    else {
      iVar3 = a << (uVar2 - 0x18 & 0x1f);
    }
    sVar1 = *(short *)(&DAT_800b6f78 + (iVar3 + -0x40) * 2);
    *c = (int)(0x1f - uVar2) >> 1;
    *b = (int)sVar1;
    return;
  }
  return;
}



/* 800a6414 */
/* existing catalogue symbol. invokes MSC02_OBJ_100 */


long VectorNormalS(VECTOR *_2,SVECTOR *_3)

{
  long lVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  
  sVar2 = (short)_2->vx;
  sVar3 = (short)_2->vy;
  sVar4 = (short)_2->vz;
  lVar1 = MSC02_OBJ_100();
  _3->vx = sVar2;
  _3->vy = sVar3;
  _3->vz = sVar4;
  return lVar1;
}



/* 800a6428 */
/* existing catalogue symbol. invokes MSC02_OBJ_100 */


long VectorNormal(VECTOR *_2,VECTOR *_3)

{
  long lVar1;
  long lVar2;
  long lVar3;
  long lVar4;
  
  lVar2 = _2->vx;
  lVar3 = _2->vy;
  lVar4 = _2->vz;
  lVar1 = MSC02_OBJ_100();
  _3->vx = lVar2;
  _3->vy = lVar3;
  _3->vz = lVar4;
  return lVar1;
}



/* 800a6458 */
/* existing catalogue symbol. invokes MSC02_OBJ_100 */


long VectorNormalSS(SVECTOR *_2,SVECTOR *_3)

{
  long lVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  
  sVar2 = _2->vx;
  sVar3 = _2->vy;
  sVar4 = _2->vz;
  lVar1 = MSC02_OBJ_100();
  _3->vx = sVar2;
  _3->vy = sVar3;
  _3->vz = sVar4;
  return lVar1;
}



/* 800a6488 */
/* existing catalogue symbol. invokes gte_gpf0, gte_ldIR0, gte_ldLZCS, gte_ldsv_, gte_sqr0_b, gte_stLZCR, read_mt */


void MSC02_OBJ_100(void)

{
  int iVar1;
  uint uVar2;
  undefined4 in_t0;
  undefined4 in_t1;
  undefined4 in_t2;
  int in_t3;
  uint uVar3;
  int in_t4;
  int in_t5;
  
  gte_ldsv_(in_t0,in_t1,in_t2);
  gte_sqr0_b(0);
  read_mt(in_t3,in_t4,in_t5);
  iVar1 = in_t3 + in_t4 + in_t5;
  gte_ldLZCS(iVar1);
  uVar2 = gte_stLZCR();
  uVar3 = (uVar2 & 0xfffffffe) - 0x18;
  if ((int)uVar3 < 0) {
    iVar1 = iVar1 >> (0x18 - (uVar2 & 0xfffffffe) & 0x1f);
  }
  else {
    iVar1 = iVar1 << (uVar3 & 0x1f);
  }
  gte_ldIR0((int)*(short *)(&DAT_800b6f78 + (iVar1 + -0x40) * 2));
  gte_ldsv_(in_t0,in_t1,in_t2);
  gte_gpf0(0);
  read_mt(in_t0,in_t1,in_t2);
  return;
}



/* 800a6548 */
/* existing catalogue symbol. invokes MSC02_OBJ_100, gte_ldIR1, gte_ldIR2, gte_ldIR3, gte_ldR11R12, gte_ldR22R23, gte_ldR33, gte_ldVXY0, gte_ldVXY1, gte_ldVZ0, gte_op12_b, gte_stR11R12, gte_stR22R23, gte_stR33, gte_stVXY0, gte_stVXY1, gte_stVZ0, read_mt */


void MatrixNormal(MATRIX *m,MATRIX *n)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  short sVar4;
  short sVar5;
  int iVar6;
  short sVar7;
  short sVar8;
  int iVar9;
  short sVar10;
  short sVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  undefined4 in_t7;
  undefined4 in_t8;
  undefined4 in_t9;
  
  iVar6 = (int)m->m[0][0];
  iVar9 = (int)m->m[0][1];
  iVar12 = (int)m->m[0][2];
  iVar13 = (int)m->m[1][0];
  iVar14 = (int)m->m[1][1];
  iVar15 = (int)m->m[1][2];
  uVar1 = gte_stR11R12();
  uVar2 = gte_stR22R23();
  uVar3 = gte_stR33();
  gte_ldR11R12(iVar6);
  gte_ldR22R23(iVar9);
  gte_ldR33(iVar12);
  gte_ldIR3(iVar15);
  gte_ldIR1(iVar13);
  gte_ldIR2(iVar14);
  gte_op12_b();
  read_mt(in_t7,in_t8,in_t9);
  gte_ldR11R12(iVar13);
  gte_ldR22R23(iVar14);
  gte_ldR33(iVar15);
  gte_op12_b();
  gte_ldVXY0(iVar13);
  gte_ldVZ0(iVar14);
  gte_ldVXY1(iVar15);
  read_mt(iVar6,iVar9,iVar12);
  gte_ldR11R12(uVar1);
  gte_ldR22R23(uVar2);
  gte_ldR33(uVar3);
  MSC02_OBJ_100(m,n,uVar3);
  sVar11 = (short)in_t9;
  sVar8 = (short)in_t8;
  sVar5 = (short)in_t7;
  n->m[0][0] = (short)iVar6;
  n->m[0][1] = (short)iVar9;
  n->m[0][2] = (short)iVar12;
  uVar1 = gte_stVXY0();
  sVar4 = (short)uVar1;
  uVar1 = gte_stVZ0();
  sVar7 = (short)uVar1;
  uVar1 = gte_stVXY1();
  sVar10 = (short)uVar1;
  MSC02_OBJ_100();
  n->m[1][0] = sVar4;
  n->m[1][1] = sVar7;
  n->m[1][2] = sVar10;
  MSC02_OBJ_100();
  n->m[2][0] = sVar5;
  n->m[2][1] = sVar8;
  n->m[2][2] = sVar11;
  return;
}



/* 800a6638 */
/* existing catalogue symbol. invokes gte_ldR11R12, gte_ldR13R21, gte_ldR22R23, gte_ldR31R32, gte_ldR33, gte_ldVXY0, gte_ldVZ0, gte_rtv0_b, gte_stIR1, gte_stIR2, gte_stIR3 */


MATRIX * MulMatrix0(MATRIX *m0,MATRIX *m1,MATRIX *m2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  
  gte_ldR11R12(*(undefined4 *)m0->m[0]);
  gte_ldR13R21(*(undefined4 *)(m0->m[0] + 2));
  gte_ldR22R23(*(undefined4 *)(m0->m[1] + 1));
  gte_ldR31R32(*(undefined4 *)m0->m[2]);
  gte_ldR33(*(undefined4 *)(m0->m[2] + 2));
  gte_ldVXY0((uint)(ushort)m1->m[0][0] | *(uint *)(m1->m[0] + 2) & 0xffff0000);
  gte_ldVZ0(*(undefined4 *)m1->m[2]);
  gte_rtv0_b();
  uVar1 = gte_stIR1();
  iVar2 = gte_stIR2();
  uVar3 = gte_stIR3();
  gte_ldVXY0((uint)(ushort)m1->m[0][1] | *(int *)(m1->m[1] + 1) << 0x10);
  gte_ldVZ0((int)m1->m[2][1]);
  gte_rtv0_b();
  iVar4 = gte_stIR1();
  uVar5 = gte_stIR2();
  iVar6 = gte_stIR3();
  gte_ldVXY0((uint)(ushort)m1->m[0][2] | *(uint *)(m1->m[1] + 1) & 0xffff0000);
  gte_ldVZ0(*(undefined4 *)(m1->m[2] + 2));
  gte_rtv0_b();
  *(uint *)m2->m[0] = iVar4 << 0x10 | uVar1 & 0xffff;
  *(uint *)m2->m[2] = iVar6 << 0x10 | uVar3 & 0xffff;
  uVar1 = gte_stIR1();
  iVar4 = gte_stIR2();
  *(uint *)(m2->m[0] + 2) = uVar1 & 0xffff | iVar2 << 0x10;
  *(uint *)(m2->m[1] + 1) = iVar4 << 0x10 | uVar5 & 0xffff;
  gte_stIR3();
  return m2;
}



/* 800a6748 */
/* existing catalogue symbol. invokes gte_ldR11R12, gte_ldR13R21, gte_ldR22R23, gte_ldR31R32, gte_ldR33, gte_ldVXY0, gte_ldVZ0, gte_rtv0_b, gte_stIR1, gte_stIR2, gte_stIR3, read_mt */


MATRIX * CompMatrix(MATRIX *m0,MATRIX *m1,MATRIX *m2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  
  gte_ldR11R12(*(undefined4 *)m0->m[0]);
  gte_ldR13R21(*(undefined4 *)(m0->m[0] + 2));
  gte_ldR22R23(*(undefined4 *)(m0->m[1] + 1));
  gte_ldR31R32(*(undefined4 *)m0->m[2]);
  gte_ldR33(*(undefined4 *)(m0->m[2] + 2));
  gte_ldVXY0((uint)(ushort)m1->m[0][0] | *(uint *)(m1->m[0] + 2) & 0xffff0000);
  gte_ldVZ0(*(undefined4 *)m1->m[2]);
  gte_rtv0_b();
  uVar1 = gte_stIR1();
  iVar2 = gte_stIR2();
  uVar3 = gte_stIR3();
  gte_ldVXY0((uint)(ushort)m1->m[0][1] | *(int *)(m1->m[1] + 1) << 0x10);
  gte_ldVZ0((int)m1->m[2][1]);
  gte_rtv0_b();
  iVar4 = gte_stIR1();
  uVar5 = gte_stIR2();
  iVar6 = gte_stIR3();
  gte_ldVXY0((uint)(ushort)m1->m[0][2] | *(uint *)(m1->m[1] + 1) & 0xffff0000);
  gte_ldVZ0(*(undefined4 *)(m1->m[2] + 2));
  gte_rtv0_b();
  *(uint *)m2->m[0] = iVar4 << 0x10 | uVar1 & 0xffff;
  *(uint *)m2->m[2] = iVar6 << 0x10 | uVar3 & 0xffff;
  uVar1 = gte_stIR1();
  iVar4 = gte_stIR2();
  gte_stIR3();
  iVar6 = m1->t[2];
  gte_ldVXY0((uint)*(ushort *)m1->t | m1->t[1] << 0x10);
  gte_ldVZ0(iVar6);
  gte_rtv0_b();
  uVar1 = uVar1 & 0xffff | iVar2 << 0x10;
  *(uint *)(m2->m[0] + 2) = uVar1;
  uVar3 = iVar4 << 0x10 | uVar5 & 0xffff;
  *(uint *)(m2->m[1] + 1) = uVar3;
  read_mt(uVar1,uVar3,iVar6);
  iVar4 = m0->t[1];
  iVar2 = m0->t[2];
  m2->t[0] = uVar1 + m0->t[0];
  m2->t[1] = uVar3 + iVar4;
  m2->t[2] = iVar6 + iVar2;
  return m2;
}



/* 800a68a8 */
/* existing catalogue symbol. invokes gte_ldR11R12, gte_ldR13R21, gte_ldR22R23, gte_ldR31R32, gte_ldR33, gte_ldsv_, gte_rtir_b, gte_rtir_sf0_b, read_mt */


VECTOR * ApplyMatrixLV(MATRIX *m,VECTOR *_2,VECTOR *_3)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  gte_ldR11R12(*(undefined4 *)m->m[0]);
  gte_ldR13R21(*(undefined4 *)(m->m[0] + 2));
  gte_ldR22R23(*(undefined4 *)(m->m[1] + 1));
  gte_ldR31R32(*(undefined4 *)m->m[2]);
  gte_ldR33(*(undefined4 *)(m->m[2] + 2));
  uVar1 = _2->vx;
  uVar2 = _2->vy;
  uVar3 = _2->vz;
  if ((int)uVar1 < 0) {
    iVar4 = -((int)-uVar1 >> 0xf);
    uVar1 = -(-uVar1 & 0x7fff);
  }
  else {
    iVar4 = (int)uVar1 >> 0xf;
    uVar1 = uVar1 & 0x7fff;
  }
  if ((int)uVar2 < 0) {
    iVar5 = -((int)-uVar2 >> 0xf);
    uVar2 = -(-uVar2 & 0x7fff);
  }
  else {
    iVar5 = (int)uVar2 >> 0xf;
    uVar2 = uVar2 & 0x7fff;
  }
  if ((int)uVar3 < 0) {
    iVar6 = -((int)-uVar3 >> 0xf);
    uVar3 = -(-uVar3 & 0x7fff);
  }
  else {
    iVar6 = (int)uVar3 >> 0xf;
    uVar3 = uVar3 & 0x7fff;
  }
  gte_ldsv_(iVar4,iVar5,iVar6);
  gte_rtir_sf0_b();
  read_mt(iVar4,iVar5,iVar6);
  gte_ldsv_(uVar1,uVar2,uVar3);
  gte_rtir_b();
  if (iVar4 < 0) {
    iVar4 = iVar4 * 8;
  }
  else {
    iVar4 = iVar4 << 3;
  }
  if (iVar5 < 0) {
    iVar5 = iVar5 * 8;
  }
  else {
    iVar5 = iVar5 << 3;
  }
  if (iVar6 < 0) {
    iVar6 = iVar6 * 8;
  }
  else {
    iVar6 = iVar6 << 3;
  }
  read_mt(uVar1,uVar2,uVar3);
  _3->vx = uVar1 + iVar4;
  _3->vy = uVar2 + iVar5;
  _3->vz = uVar3 + iVar6;
  return _3;
}



/* 800a6a08 */
/* existing catalogue symbol. invokes gte_ldR11R12, gte_ldR13R21, gte_ldR22R23, gte_ldR31R32, gte_ldR33, gte_ldVXY0, gte_ldVZ0, gte_rtv0_b, gte_stIR1, gte_stIR2, gte_stIR3 */


MATRIX * SetMulMatrix(MATRIX *m0,MATRIX *m1)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  
  gte_ldR11R12(*(undefined4 *)m0->m[0]);
  gte_ldR13R21(*(undefined4 *)(m0->m[0] + 2));
  gte_ldR22R23(*(undefined4 *)(m0->m[1] + 1));
  gte_ldR31R32(*(undefined4 *)m0->m[2]);
  gte_ldR33(*(undefined4 *)(m0->m[2] + 2));
  gte_ldVXY0((uint)(ushort)m1->m[0][0] | *(uint *)(m1->m[0] + 2) & 0xffff0000);
  gte_ldVZ0(*(undefined4 *)m1->m[2]);
  gte_rtv0_b();
  uVar4 = gte_stIR1();
  iVar5 = gte_stIR2();
  uVar6 = gte_stIR3();
  gte_ldVXY0((uint)(ushort)m1->m[0][1] | *(int *)(m1->m[1] + 1) << 0x10);
  gte_ldVZ0((int)m1->m[2][1]);
  gte_rtv0_b();
  iVar7 = gte_stIR1();
  uVar8 = gte_stIR2();
  iVar9 = gte_stIR3();
  gte_ldVXY0((uint)(ushort)m1->m[0][2] | *(uint *)(m1->m[1] + 1) & 0xffff0000);
  gte_ldVZ0(*(undefined4 *)(m1->m[2] + 2));
  gte_rtv0_b();
  uVar1 = gte_stIR1();
  iVar2 = gte_stIR2();
  uVar3 = gte_stIR3();
  gte_ldR11R12(iVar7 << 0x10 | uVar4 & 0xffff);
  gte_ldR13R21(uVar1 & 0xffff | iVar5 << 0x10);
  gte_ldR22R23(iVar2 << 0x10 | uVar8 & 0xffff);
  gte_ldR31R32(iVar9 << 0x10 | uVar6 & 0xffff);
  gte_ldR33(uVar3);
  return m0;
}



/* 800a6b18 */
/* existing catalogue symbol. invokes gte_ldsv_, gte_rtir_b, gte_rtir_sf0_b, read_mt */


VECTOR * ApplyRotMatrixLV(VECTOR *_2,VECTOR *_3)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  uVar1 = _2->vx;
  uVar2 = _2->vy;
  uVar3 = _2->vz;
  if ((int)uVar1 < 0) {
    iVar4 = -((int)-uVar1 >> 0xf);
    uVar1 = -(-uVar1 & 0x7fff);
  }
  else {
    iVar4 = (int)uVar1 >> 0xf;
    uVar1 = uVar1 & 0x7fff;
  }
  if ((int)uVar2 < 0) {
    iVar5 = -((int)-uVar2 >> 0xf);
    uVar2 = -(-uVar2 & 0x7fff);
  }
  else {
    iVar5 = (int)uVar2 >> 0xf;
    uVar2 = uVar2 & 0x7fff;
  }
  if ((int)uVar3 < 0) {
    iVar6 = -((int)-uVar3 >> 0xf);
    uVar3 = -(-uVar3 & 0x7fff);
  }
  else {
    iVar6 = (int)uVar3 >> 0xf;
    uVar3 = uVar3 & 0x7fff;
  }
  gte_ldsv_(iVar4,iVar5,iVar6);
  gte_rtir_sf0_b();
  read_mt(iVar4,iVar5,iVar6);
  gte_ldsv_(uVar1,uVar2,uVar3);
  gte_rtir_b();
  if (iVar4 < 0) {
    iVar4 = iVar4 * 8;
  }
  else {
    iVar4 = iVar4 << 3;
  }
  if (iVar5 < 0) {
    iVar5 = iVar5 * 8;
  }
  else {
    iVar5 = iVar5 << 3;
  }
  if (iVar6 < 0) {
    iVar6 = iVar6 * 8;
  }
  else {
    iVar6 = iVar6 << 3;
  }
  read_mt(uVar1,uVar2,uVar3);
  _3->vx = uVar1 + iVar4;
  _3->vy = uVar2 + iVar5;
  _3->vz = uVar3 + iVar6;
  return _3;
}



/* 800a6c58 */
/* existing catalogue symbol. invokes gte_ldR11R12, gte_ldR13R21, gte_ldR22R23, gte_ldR31R32, gte_ldR33, gte_ldVXY0, gte_ldVZ0, gte_rtv0_b, gte_stIR1, gte_stIR2, gte_stIR3 */


MATRIX * MulMatrix(MATRIX *m0,MATRIX *m1)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  
  gte_ldR11R12(*(undefined4 *)m0->m[0]);
  gte_ldR13R21(*(undefined4 *)(m0->m[0] + 2));
  gte_ldR22R23(*(undefined4 *)(m0->m[1] + 1));
  gte_ldR31R32(*(undefined4 *)m0->m[2]);
  gte_ldR33(*(undefined4 *)(m0->m[2] + 2));
  gte_ldVXY0((uint)(ushort)m1->m[0][0] | *(uint *)(m1->m[0] + 2) & 0xffff0000);
  gte_ldVZ0(*(undefined4 *)m1->m[2]);
  gte_rtv0_b();
  uVar1 = gte_stIR1();
  iVar2 = gte_stIR2();
  uVar3 = gte_stIR3();
  gte_ldVXY0((uint)(ushort)m1->m[0][1] | *(int *)(m1->m[1] + 1) << 0x10);
  gte_ldVZ0((int)m1->m[2][1]);
  gte_rtv0_b();
  iVar4 = gte_stIR1();
  uVar5 = gte_stIR2();
  iVar6 = gte_stIR3();
  gte_ldVXY0((uint)(ushort)m1->m[0][2] | *(uint *)(m1->m[1] + 1) & 0xffff0000);
  gte_ldVZ0(*(undefined4 *)(m1->m[2] + 2));
  gte_rtv0_b();
  *(uint *)m0->m[0] = iVar4 << 0x10 | uVar1 & 0xffff;
  *(uint *)m0->m[2] = iVar6 << 0x10 | uVar3 & 0xffff;
  uVar1 = gte_stIR1();
  iVar4 = gte_stIR2();
  *(uint *)(m0->m[0] + 2) = uVar1 & 0xffff | iVar2 << 0x10;
  *(uint *)(m0->m[1] + 1) = iVar4 << 0x10 | uVar5 & 0xffff;
  gte_stIR3();
  return m0;
}



/* 800a6d68 */
/* existing catalogue symbol. invokes gte_ldR11R12, gte_ldR13R21, gte_ldR22R23, gte_ldR31R32, gte_ldR33, gte_ldVXY0, gte_ldVZ0, gte_rtv0_b, gte_stIR1, gte_stIR2, gte_stIR3 */


MATRIX * MulMatrix2(MATRIX *m0,MATRIX *m1)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  
  gte_ldR11R12(*(undefined4 *)m0->m[0]);
  gte_ldR13R21(*(undefined4 *)(m0->m[0] + 2));
  gte_ldR22R23(*(undefined4 *)(m0->m[1] + 1));
  gte_ldR31R32(*(undefined4 *)m0->m[2]);
  gte_ldR33(*(undefined4 *)(m0->m[2] + 2));
  gte_ldVXY0((uint)(ushort)m1->m[0][0] | *(uint *)(m1->m[0] + 2) & 0xffff0000);
  gte_ldVZ0(*(undefined4 *)m1->m[2]);
  gte_rtv0_b();
  uVar1 = gte_stIR1();
  iVar2 = gte_stIR2();
  uVar3 = gte_stIR3();
  gte_ldVXY0((uint)(ushort)m1->m[0][1] | *(int *)(m1->m[1] + 1) << 0x10);
  gte_ldVZ0((int)m1->m[2][1]);
  gte_rtv0_b();
  iVar4 = gte_stIR1();
  uVar5 = gte_stIR2();
  iVar6 = gte_stIR3();
  gte_ldVXY0((uint)(ushort)m1->m[0][2] | *(uint *)(m1->m[1] + 1) & 0xffff0000);
  gte_ldVZ0(*(undefined4 *)(m1->m[2] + 2));
  gte_rtv0_b();
  *(uint *)m1->m[0] = iVar4 << 0x10 | uVar1 & 0xffff;
  *(uint *)m1->m[2] = iVar6 << 0x10 | uVar3 & 0xffff;
  uVar1 = gte_stIR1();
  iVar4 = gte_stIR2();
  *(uint *)(m1->m[0] + 2) = uVar1 & 0xffff | iVar2 << 0x10;
  *(uint *)(m1->m[1] + 1) = iVar4 << 0x10 | uVar5 & 0xffff;
  gte_stIR3();
  return m1;
}



/* 800a6e78 */
/* existing catalogue symbol. invokes gte_ldR11R12, gte_ldR13R21, gte_ldR22R23, gte_ldR31R32, gte_ldR33, gte_ldv0, gte_rtv0_b, gte_stIR1, gte_stIR2, gte_stIR3 */


SVECTOR * ApplyMatrixSV(MATRIX *m,SVECTOR *_2,SVECTOR *_3)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  gte_ldR11R12(*(undefined4 *)m->m[0]);
  gte_ldR13R21(*(undefined4 *)(m->m[0] + 2));
  gte_ldR22R23(*(undefined4 *)(m->m[1] + 1));
  gte_ldR31R32(*(undefined4 *)m->m[2]);
  gte_ldR33(*(undefined4 *)(m->m[2] + 2));
  gte_ldv0(_2);
  gte_rtv0_b();
  uVar1 = gte_stIR1();
  uVar2 = gte_stIR2();
  uVar3 = gte_stIR3();
  _3->vx = (short)uVar1;
  _3->vy = (short)uVar2;
  _3->vz = (short)uVar3;
  return _3;
}



/* 800a6ed8 */
/* upstream candidate. visible returns param_1 */


/* Possible MTX_07.OBJ/TransMatrix */

int resident_trans_matrix_800a6ed8(int param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  uVar1 = param_2[1];
  uVar2 = param_2[2];
  *(undefined4 *)(param_1 + 0x14) = *param_2;
  *(undefined4 *)(param_1 + 0x18) = uVar1;
  *(undefined4 *)(param_1 + 0x1c) = uVar2;
  return param_1;
}



/* 800a6f08 */
/* existing catalogue symbol. Purpose unresolved */


MATRIX * ScaleMatrix(MATRIX *m,VECTOR *v)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = v->vx;
  iVar3 = v->vy;
  iVar4 = v->vz;
  iVar1 = *(int *)m->m[0];
  *(uint *)m->m[0] =
       (short)iVar1 * iVar2 >> 0xc & 0xffffU | ((iVar1 >> 0x10) * iVar3 >> 0xc) << 0x10;
  iVar1 = *(int *)(m->m[0] + 2);
  *(uint *)(m->m[0] + 2) =
       (short)iVar1 * iVar4 >> 0xc & 0xffffU | ((iVar1 >> 0x10) * iVar2 >> 0xc) << 0x10;
  iVar1 = *(int *)(m->m[1] + 1);
  *(uint *)(m->m[1] + 1) =
       (short)iVar1 * iVar3 >> 0xc & 0xffffU | ((iVar1 >> 0x10) * iVar4 >> 0xc) << 0x10;
  iVar1 = *(int *)m->m[2];
  *(uint *)m->m[2] =
       (short)iVar1 * iVar2 >> 0xc & 0xffffU | ((iVar1 >> 0x10) * iVar3 >> 0xc) << 0x10;
  *(int *)(m->m[2] + 2) = (short)*(undefined4 *)(m->m[2] + 2) * iVar4 >> 0xc;
  return m;
}



/* 800a7048 */
/* existing catalogue symbol. invokes gte_ldR11R12, gte_ldR13R21, gte_ldR22R23, gte_ldR31R32, gte_ldR33 */


void SetRotMatrix(MATRIX *m)

{
  gte_ldR11R12(*(undefined4 *)m->m[0]);
  gte_ldR13R21(*(undefined4 *)(m->m[0] + 2));
  gte_ldR22R23(*(undefined4 *)(m->m[1] + 1));
  gte_ldR31R32(*(undefined4 *)m->m[2]);
  gte_ldR33(*(undefined4 *)(m->m[2] + 2));
  return;
}



/* 800a7078 */
/* existing catalogue symbol. invokes gte_ldLB1LB2, gte_ldLB3, gte_ldLG2LG3, gte_ldLR1LR2, gte_ldLR3LG1 */


void SetColorMatrix(MATRIX *m)

{
  gte_ldLR1LR2(*(undefined4 *)m->m[0]);
  gte_ldLR3LG1(*(undefined4 *)(m->m[0] + 2));
  gte_ldLG2LG3(*(undefined4 *)(m->m[1] + 1));
  gte_ldLB1LB2(*(undefined4 *)m->m[2]);
  gte_ldLB3(*(undefined4 *)(m->m[2] + 2));
  return;
}



/* 800a70a8 */
/* existing catalogue symbol. invokes gte_ldtr / body: gte_ldtr(m->t[0],m->t[1],m->t[2]); return; */


void SetTransMatrix(MATRIX *m)

{
  gte_ldtr(m->t[0],m->t[1],m->t[2]);
  return;
}



/* 800a70c8 */
/* existing catalogue symbol. invokes gte_stOFX, gte_stOFY */


void ReadGeomOffset(long *ofx,long *ofy)

{
  int iVar1;
  int iVar2;
  
  iVar1 = gte_stOFX();
  iVar2 = gte_stOFY();
  *ofx = iVar1 >> 0x10;
  *ofy = iVar2 >> 0x10;
  return;
}



/* 800a70e8 */
/* upstream candidate. invokes gte_stH / body: undefined4 uVar1; uVar1 = gte_stH(); return uVar1; */


/* Possible REG09.OBJ/ReadGeomScreen */

undefined4 resident_read_geom_screen_800a70e8(void)

{
  undefined4 uVar1;
  
  uVar1 = gte_stH();
  return uVar1;
}



/* 800a70f8 */
/* existing catalogue symbol. invokes gte_ldbkdir / body: gte_ldbkdir(rbk << 4,gbk << 4,bbk << 4); return; */


void SetBackColor(long rbk,long gbk,long bbk)

{
  gte_ldbkdir(rbk << 4,gbk << 4,bbk << 4);
  return;
}



/* 800a7118 */
/* upstream candidate. invokes gte_ldOFX, gte_ldOFY / body: gte_ldOFX(param_1 << 0x10); gte_ldOFY(param_2 << 0x10); return; */


/* Possible REG12.OBJ/SetGeomOffset */

void resident_set_geom_offset_800a7118(int param_1,int param_2)

{
  gte_ldOFX(param_1 << 0x10);
  gte_ldOFY(param_2 << 0x10);
  return;
}



/* 800a7138 */
/* upstream candidate. invokes gte_ldH / body: gte_ldH(param_1); return; */


/* Possible REG13.OBJ/SetGeomScreen */

void resident_set_geom_screen_800a7138(undefined4 param_1)

{
  gte_ldH(param_1);
  return;
}



/* 800a7148 */
/* upstream candidate. invokes gte_lc_b, gte_ldlvl, gte_stlvl */


void resident_light_color_800a7148(VECTOR *param_1,VECTOR *param_2)

{
  gte_ldlvl(param_1);
  gte_lc_b();
  gte_stlvl(param_2);
  return;
}



/* 800a7170 */
/* upstream candidate. invokes gte_dpcl_b, gte_ldIR0, gte_ldlvl, gte_ldrgb, gte_strgb */


void resident_dpq_color_light_800a7170(VECTOR *param_1,CVECTOR *param_2,undefined4 param_3,CVECTOR *param_4)

{
  gte_ldlvl(param_1);
  gte_ldrgb(param_2);
  gte_ldIR0(param_3);
  gte_dpcl_b();
  gte_strgb(param_4);
  return;
}



/* 800a7198 */
/* upstream candidate. invokes gte_dpct_b, gte_ldIR0, gte_ldrgb3, gte_strgb3 */


void resident_dpq_color3_800a7198(CVECTOR *param_1,CVECTOR *param_2,CVECTOR *param_3,undefined4 param_4)

{
  undefined auStackX_0 [16];
  
  gte_ldrgb3(param_1,param_2,param_3);
  gte_ldIR0(param_4);
  gte_dpct_b();
  gte_strgb3(*(CVECTOR **)((int)register0x00000074 + 0x10),
             *(CVECTOR **)((int)register0x00000074 + 0x14),
             *(CVECTOR **)((int)register0x00000074 + 0x18));
  return;
}



/* 800a71d4 */
/* upstream candidate. invokes gte_intpl_b, gte_ldIR0, gte_ldlvl, gte_strgb */


void resident_intpl_800a71d4(VECTOR *param_1,undefined4 param_2,CVECTOR *param_3)

{
  gte_ldlvl(param_1);
  gte_ldIR0(param_2);
  gte_intpl_b();
  gte_strgb(param_3);
  return;
}



/* 800a71f8 */
/* upstream candidate. visible returns param_2 / invokes gte_ldlvl, gte_sqr12_b, gte_stlvnl */


VECTOR * resident_square12_800a71f8(VECTOR *param_1,VECTOR *param_2)

{
  gte_ldlvl(param_1);
  gte_sqr12_b();
  gte_stlvnl(param_2);
  return param_2;
}



/* 800a7220 */
/* upstream candidate. visible returns param_2 / invokes gte_ldlvl, gte_sqr0_b, gte_stlvnl */


VECTOR * resident_square0_800a7220(VECTOR *param_1,VECTOR *param_2)

{
  gte_ldlvl(param_1);
  gte_sqr0_b(0);
  gte_stlvnl(param_2);
  return param_2;
}



/* 800a7248 */
/* existing catalogue symbol. invokes gte_avsz3_b, gte_ldsz3, gte_stOTZ */


long AverageZ3(long sz0,long sz1,long sz2)

{
  long lVar1;
  
  gte_ldsz3(sz0,sz1,sz2);
  gte_avsz3_b();
  lVar1 = gte_stOTZ();
  return lVar1;
}



/* 800a7268 */
/* upstream candidate. invokes gte_avsz4_b, gte_ldsz4, gte_stOTZ */


undefined4 resident_average_z4_800a7268(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  
  gte_ldsz4(param_1,param_2,param_3,param_4);
  gte_avsz4_b();
  uVar1 = gte_stOTZ();
  return uVar1;
}



/* 800a728c */
/* upstream candidate. invokes gte_ldR11R12, gte_ldR22R23, gte_ldR33, gte_ldopv2, gte_op12_b, gte_stR11R12, gte_stR22R23, gte_stR33, gte_stlvnl */


void resident_outer_product12_800a728c(undefined4 *param_1,VECTOR *param_2,VECTOR *param_3)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  uVar1 = gte_stR11R12();
  uVar2 = gte_stR22R23();
  uVar3 = gte_stR33();
  gte_ldR11R12(*param_1);
  gte_ldR22R23(param_1[1]);
  gte_ldR33(param_1[2]);
  gte_ldopv2(param_2);
  gte_op12_b();
  gte_stlvnl(param_3);
  gte_ldR11R12(uVar1);
  gte_ldR22R23(uVar2);
  gte_ldR33(uVar3);
  return;
}



/* 800a72e4 */
/* upstream candidate. invokes gte_ldR11R12, gte_ldR22R23, gte_ldR33, gte_ldopv2, gte_op0_b, gte_stR11R12, gte_stR22R23, gte_stR33, gte_stlvnl */


void resident_outer_product0_800a72e4(undefined4 *param_1,VECTOR *param_2,VECTOR *param_3)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  uVar1 = gte_stR11R12();
  uVar2 = gte_stR22R23();
  uVar3 = gte_stR33();
  gte_ldR11R12(*param_1);
  gte_ldR22R23(param_1[1]);
  gte_ldR33(param_1[2]);
  gte_ldopv2(param_2);
  gte_op0_b(0);
  gte_stlvnl(param_3);
  gte_ldR11R12(uVar1);
  gte_ldR22R23(uVar2);
  gte_ldR33(uVar3);
  return;
}



/* 800a733c */
/* upstream candidate. invokes gte_ldLZCS, gte_stLZCR */


undefined4 resident_lzc_800a733c(undefined4 param_1)

{
  undefined4 uVar1;
  
  gte_ldLZCS(param_1);
  uVar1 = gte_stLZCR();
  return uVar1;
}



/* 800a7358 */
/* existing catalogue symbol. invokes gte_ldv0, gte_rtps_b, gte_stFLAG, gte_stSZ3, gte_stdp, gte_stsxy */


long RotTransPers(SVECTOR *_2,long *sxy,long *p,long *flag)

{
  int iVar1;
  long lVar2;
  
  gte_ldv0(_2);
  gte_rtps_b();
  gte_stsxy(sxy);
  gte_stdp(p);
  lVar2 = gte_stFLAG();
  iVar1 = gte_stSZ3();
  *flag = lVar2;
  return iVar1 >> 2;
}



/* 800a7388 */
/* existing listing symbol. invokes gte_ldv3, gte_rtpt_b, gte_stFLAG, gte_stSZ3, gte_stdp, gte_stsxy3 */


long RotTransPers3(SVECTOR *_2,SVECTOR *_3,SVECTOR *v2,long *sxy0,long *sxy1,long *sxy2,long *p,
                  long *flag)

{
  int iVar1;
  undefined4 uVar2;
  long *r0;
  undefined4 *puVar3;
  undefined auStackX_0 [16];
  
  gte_ldv3(_2,_3,v2);
  gte_rtpt_b();
  r0 = *(long **)((int)register0x00000074 + 0x18);
  puVar3 = *(undefined4 **)((int)register0x00000074 + 0x1c);
  gte_stsxy3(sxy0,*(long **)((int)register0x00000074 + 0x10),
             *(long **)((int)register0x00000074 + 0x14));
  gte_stdp(r0);
  uVar2 = gte_stFLAG();
  iVar1 = gte_stSZ3();
  *puVar3 = uVar2;
  return iVar1 >> 2;
}



/* 800a73e8 */
/* existing catalogue symbol. invokes copFunction, gte_ldv0, gte_stFLAG, gte_stlvnl */


void RotTrans(SVECTOR *_2,VECTOR *_3,long *flag)

{
  long lVar1;
  
  gte_ldv0(_2);
  copFunction(2,0x480012);
  gte_stlvnl(_3);
  lVar1 = gte_stFLAG();
  *flag = lVar1;
  return;
}



/* 800a7418 */
/* upstream candidate. invokes gte_ldsxy3, gte_nclip, gte_stMAC0 */


/* Possible SMP_05.OBJ/NormalClip */

undefined4 resident_normal_clip_800a7418(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  gte_ldsxy3(param_1,param_3,param_2);
  gte_nclip();
  uVar1 = gte_stMAC0();
  return uVar1;
}



/* 800a7448 */
/* existing catalogue symbol. Purpose unresolved */


MATRIX * TransposeMatrix(MATRIX *m0,MATRIX *m1)

{
  short sVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  uVar2 = *(undefined4 *)m0->m[0];
  uVar3 = *(undefined4 *)(m0->m[0] + 2);
  *(undefined4 *)(m1->m[0] + 2) = uVar2;
  *(undefined4 *)m1->m[0] = uVar3;
  m1->m[0][0] = (short)uVar2;
  uVar4 = *(undefined4 *)(m0->m[1] + 1);
  uVar2 = *(undefined4 *)m0->m[2];
  *(undefined4 *)m1->m[2] = uVar4;
  *(undefined4 *)(m1->m[1] + 1) = uVar2;
  m1->m[2][0] = (short)uVar3;
  m1->m[1][1] = (short)uVar4;
  sVar1 = m0->m[2][2];
  m1->m[0][2] = (short)uVar2;
  m1->m[2][2] = sVar1;
  return m1;
}



/* 800a7488 */
/* existing catalogue symbol. invokes FGO_01_OBJ_160, FGO_01_OBJ_64, FGO_01_OBJ_CC */


MATRIX * RotMatrix(SVECTOR *r,MATRIX *m)

{
  short sVar1;
  MATRIX *pMVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  short sVar8;
  int iVar9;
  
  if (r->vx < 0) {
    pMVar2 = (MATRIX *)FGO_01_OBJ_64();
    return pMVar2;
  }
  iVar6 = (int)(short)(&DAT_800b7104)[(int)r->vx & 0xfff];
  iVar3 = (int)(&DAT_800b7104)[(int)r->vx & 0xfff] >> 0x10;
  if (-1 < r->vy) {
    sVar8 = (short)(&DAT_800b7104)[(int)r->vy & 0xfff];
    iVar9 = -(int)sVar8;
    iVar4 = (int)(&DAT_800b7104)[(int)r->vy & 0xfff] >> 0x10;
    sVar1 = r->vz;
    m->m[0][2] = sVar8;
    m->m[1][2] = (short)(-(iVar4 * iVar6) >> 0xc);
    sVar8 = (short)(iVar4 * iVar3 >> 0xc);
    if (-1 < sVar1) {
      m->m[2][2] = sVar8;
      iVar7 = (int)(short)(&DAT_800b7104)[(int)sVar1 & 0xfff];
      iVar5 = (int)(&DAT_800b7104)[(int)sVar1 & 0xfff] >> 0x10;
      m->m[0][0] = (short)(iVar5 * iVar4 >> 0xc);
      m->m[0][1] = (short)(-(iVar7 * iVar4) >> 0xc);
      iVar4 = iVar5 * iVar9 >> 0xc;
      m->m[1][0] = (short)(iVar7 * iVar3 >> 0xc) - (short)(iVar4 * iVar6 >> 0xc);
      m->m[2][0] = (short)(iVar7 * iVar6 >> 0xc) + (short)(iVar4 * iVar3 >> 0xc);
      iVar9 = iVar7 * iVar9 >> 0xc;
      m->m[1][1] = (short)(iVar5 * iVar3 >> 0xc) + (short)(iVar9 * iVar6 >> 0xc);
      m->m[2][1] = (short)(iVar5 * iVar6 >> 0xc) - (short)(iVar9 * iVar3 >> 0xc);
      return m;
    }
    m->m[2][2] = sVar8;
    pMVar2 = (MATRIX *)FGO_01_OBJ_160();
    return pMVar2;
  }
  pMVar2 = (MATRIX *)FGO_01_OBJ_CC();
  return pMVar2;
}



/* 800a74ec */
/* existing catalogue symbol. invokes FGO_01_OBJ_160, FGO_01_OBJ_CC */


void FGO_01_OBJ_64(int param_1,undefined2 *param_2)

{
  short sVar1;
  int in_t0;
  int iVar2;
  int iVar3;
  int in_t3;
  int iVar4;
  short sVar5;
  undefined2 uVar6;
  int iVar7;
  
  if (*(short *)(param_1 + 2) < 0) {
    FGO_01_OBJ_CC();
    return;
  }
  sVar5 = (short)(&DAT_800b7104)[(int)*(short *)(param_1 + 2) & 0xfff];
  iVar7 = -(int)sVar5;
  iVar2 = (int)(&DAT_800b7104)[(int)*(short *)(param_1 + 2) & 0xfff] >> 0x10;
  sVar1 = *(short *)(param_1 + 4);
  param_2[2] = sVar5;
  param_2[5] = (short)(-(iVar2 * in_t3) >> 0xc);
  uVar6 = (undefined2)(iVar2 * in_t0 >> 0xc);
  if (-1 < sVar1) {
    param_2[8] = uVar6;
    iVar4 = (int)(short)(&DAT_800b7104)[(int)sVar1 & 0xfff];
    iVar3 = (int)(&DAT_800b7104)[(int)sVar1 & 0xfff] >> 0x10;
    *param_2 = (short)(iVar3 * iVar2 >> 0xc);
    param_2[1] = (short)(-(iVar4 * iVar2) >> 0xc);
    iVar2 = iVar3 * iVar7 >> 0xc;
    param_2[3] = (short)(iVar4 * in_t0 >> 0xc) - (short)(iVar2 * in_t3 >> 0xc);
    param_2[6] = (short)(iVar4 * in_t3 >> 0xc) + (short)(iVar2 * in_t0 >> 0xc);
    iVar7 = iVar4 * iVar7 >> 0xc;
    param_2[4] = (short)(iVar3 * in_t0 >> 0xc) + (short)(iVar7 * in_t3 >> 0xc);
    param_2[7] = (short)(iVar3 * in_t3 >> 0xc) - (short)(iVar7 * in_t0 >> 0xc);
    return;
  }
  param_2[8] = uVar6;
  FGO_01_OBJ_160();
  return;
}



/* 800a7554 */
/* existing catalogue symbol. invokes FGO_01_OBJ_160 */


void FGO_01_OBJ_CC(int param_1,undefined2 *param_2)

{
  short sVar1;
  int in_t0;
  int in_t1;
  int iVar2;
  int in_t3;
  int in_t4;
  int iVar3;
  undefined2 in_t6;
  undefined2 uVar4;
  int iVar5;
  
  sVar1 = *(short *)(param_1 + 4);
  param_2[2] = in_t6;
  param_2[5] = (short)(-(in_t1 * in_t3) >> 0xc);
  uVar4 = (undefined2)(in_t1 * in_t0 >> 0xc);
  if (-1 < sVar1) {
    param_2[8] = uVar4;
    iVar3 = (int)(short)(&DAT_800b7104)[(int)sVar1 & 0xfff];
    iVar2 = (int)(&DAT_800b7104)[(int)sVar1 & 0xfff] >> 0x10;
    *param_2 = (short)(iVar2 * in_t1 >> 0xc);
    param_2[1] = (short)(-(iVar3 * in_t1) >> 0xc);
    iVar5 = iVar2 * in_t4 >> 0xc;
    param_2[3] = (short)(iVar3 * in_t0 >> 0xc) - (short)(iVar5 * in_t3 >> 0xc);
    param_2[6] = (short)(iVar3 * in_t3 >> 0xc) + (short)(iVar5 * in_t0 >> 0xc);
    iVar3 = iVar3 * in_t4 >> 0xc;
    param_2[4] = (short)(iVar2 * in_t0 >> 0xc) + (short)(iVar3 * in_t3 >> 0xc);
    param_2[7] = (short)(iVar2 * in_t3 >> 0xc) - (short)(iVar3 * in_t0 >> 0xc);
    return;
  }
  param_2[8] = uVar4;
  FGO_01_OBJ_160();
  return;
}



/* 800a75e8 */
/* existing catalogue symbol. Purpose unresolved */


void FGO_01_OBJ_160(undefined4 param_1,undefined2 *param_2)

{
  int in_t0;
  int in_t1;
  int in_t2;
  int in_t3;
  int in_t4;
  int in_t5;
  int iVar1;
  
  *param_2 = (short)(in_t2 * in_t1 >> 0xc);
  param_2[1] = (short)(-(in_t5 * in_t1) >> 0xc);
  iVar1 = in_t2 * in_t4 >> 0xc;
  param_2[3] = (short)(in_t5 * in_t0 >> 0xc) - (short)(iVar1 * in_t3 >> 0xc);
  param_2[6] = (short)(in_t5 * in_t3 >> 0xc) + (short)(iVar1 * in_t0 >> 0xc);
  iVar1 = in_t5 * in_t4 >> 0xc;
  param_2[4] = (short)(in_t2 * in_t0 >> 0xc) + (short)(iVar1 * in_t3 >> 0xc);
  param_2[7] = (short)(in_t2 * in_t3 >> 0xc) - (short)(iVar1 * in_t0 >> 0xc);
  return;
}



/* 800a7718 */
/* existing catalogue symbol. invokes FGO_02_OBJ_160, FGO_02_OBJ_68, FGO_02_OBJ_CC */


MATRIX * RotMatrixYXZ(SVECTOR *r,MATRIX *m)

{
  short sVar1;
  MATRIX *pMVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  short sVar8;
  short sVar9;
  
  if (r->vx < 0) {
    pMVar2 = (MATRIX *)FGO_02_OBJ_68();
    return pMVar2;
  }
  sVar9 = (short)(&DAT_800b7104)[(int)r->vx & 0xfff];
  iVar3 = (int)(&DAT_800b7104)[(int)r->vx & 0xfff] >> 0x10;
  if (-1 < r->vy) {
    iVar6 = (int)(short)(&DAT_800b7104)[(int)r->vy & 0xfff];
    iVar4 = (int)(&DAT_800b7104)[(int)r->vy & 0xfff] >> 0x10;
    sVar1 = r->vz;
    m->m[1][2] = -sVar9;
    m->m[0][2] = (short)(iVar6 * iVar3 >> 0xc);
    sVar8 = (short)(iVar4 * iVar3 >> 0xc);
    if (-1 < sVar1) {
      m->m[2][2] = sVar8;
      iVar7 = (int)(short)(&DAT_800b7104)[(int)sVar1 & 0xfff];
      iVar5 = (int)(&DAT_800b7104)[(int)sVar1 & 0xfff] >> 0x10;
      m->m[1][0] = (short)(iVar7 * iVar3 >> 0xc);
      m->m[1][1] = (short)(iVar5 * iVar3 >> 0xc);
      iVar3 = iVar6 * sVar9 >> 0xc;
      m->m[0][0] = (short)(iVar4 * iVar5 >> 0xc) + (short)(iVar3 * iVar7 >> 0xc);
      m->m[0][1] = (short)(iVar3 * iVar5 >> 0xc) - (short)(iVar4 * iVar7 >> 0xc);
      iVar3 = iVar4 * sVar9 >> 0xc;
      m->m[2][1] = (short)(iVar6 * iVar7 >> 0xc) + (short)(iVar3 * iVar5 >> 0xc);
      m->m[2][0] = (short)(iVar3 * iVar7 >> 0xc) - (short)(iVar6 * iVar5 >> 0xc);
      return m;
    }
    m->m[2][2] = sVar8;
    pMVar2 = (MATRIX *)FGO_02_OBJ_160();
    return pMVar2;
  }
  pMVar2 = (MATRIX *)FGO_02_OBJ_CC();
  return pMVar2;
}



/* 800a7780 */
/* existing catalogue symbol. invokes FGO_02_OBJ_160, FGO_02_OBJ_CC */


void FGO_02_OBJ_68(int param_1,short *param_2)

{
  short sVar1;
  int in_t0;
  int iVar2;
  int iVar3;
  int in_t3;
  int iVar4;
  int iVar5;
  short in_t6;
  short sVar6;
  int iVar7;
  
  if (*(short *)(param_1 + 2) < 0) {
    FGO_02_OBJ_CC();
    return;
  }
  iVar4 = (int)(short)(&DAT_800b7104)[(int)*(short *)(param_1 + 2) & 0xfff];
  iVar2 = (int)(&DAT_800b7104)[(int)*(short *)(param_1 + 2) & 0xfff] >> 0x10;
  sVar1 = *(short *)(param_1 + 4);
  param_2[5] = in_t6;
  param_2[2] = (short)(iVar4 * in_t0 >> 0xc);
  sVar6 = (short)(iVar2 * in_t0 >> 0xc);
  if (-1 < sVar1) {
    param_2[8] = sVar6;
    iVar5 = (int)(short)(&DAT_800b7104)[(int)sVar1 & 0xfff];
    iVar3 = (int)(&DAT_800b7104)[(int)sVar1 & 0xfff] >> 0x10;
    param_2[3] = (short)(iVar5 * in_t0 >> 0xc);
    param_2[4] = (short)(iVar3 * in_t0 >> 0xc);
    iVar7 = iVar4 * in_t3 >> 0xc;
    *param_2 = (short)(iVar2 * iVar3 >> 0xc) + (short)(iVar7 * iVar5 >> 0xc);
    param_2[1] = (short)(iVar7 * iVar3 >> 0xc) - (short)(iVar2 * iVar5 >> 0xc);
    iVar2 = iVar2 * in_t3 >> 0xc;
    param_2[7] = (short)(iVar4 * iVar5 >> 0xc) + (short)(iVar2 * iVar3 >> 0xc);
    param_2[6] = (short)(iVar2 * iVar5 >> 0xc) - (short)(iVar4 * iVar3 >> 0xc);
    return;
  }
  param_2[8] = sVar6;
  FGO_02_OBJ_160();
  return;
}



/* 800a77e4 */
/* existing catalogue symbol. invokes FGO_02_OBJ_160 */


void FGO_02_OBJ_CC(int param_1,short *param_2)

{
  short sVar1;
  int in_t0;
  int in_t1;
  int iVar2;
  int in_t3;
  int in_t4;
  int iVar3;
  short in_t6;
  short sVar4;
  int iVar5;
  
  sVar1 = *(short *)(param_1 + 4);
  param_2[5] = in_t6;
  param_2[2] = (short)(in_t4 * in_t0 >> 0xc);
  sVar4 = (short)(in_t1 * in_t0 >> 0xc);
  if (-1 < sVar1) {
    param_2[8] = sVar4;
    iVar3 = (int)(short)(&DAT_800b7104)[(int)sVar1 & 0xfff];
    iVar2 = (int)(&DAT_800b7104)[(int)sVar1 & 0xfff] >> 0x10;
    param_2[3] = (short)(iVar3 * in_t0 >> 0xc);
    param_2[4] = (short)(iVar2 * in_t0 >> 0xc);
    iVar5 = in_t4 * in_t3 >> 0xc;
    *param_2 = (short)(in_t1 * iVar2 >> 0xc) + (short)(iVar5 * iVar3 >> 0xc);
    param_2[1] = (short)(iVar5 * iVar2 >> 0xc) - (short)(in_t1 * iVar3 >> 0xc);
    iVar5 = in_t1 * in_t3 >> 0xc;
    param_2[7] = (short)(in_t4 * iVar3 >> 0xc) + (short)(iVar5 * iVar2 >> 0xc);
    param_2[6] = (short)(iVar5 * iVar3 >> 0xc) - (short)(in_t4 * iVar2 >> 0xc);
    return;
  }
  param_2[8] = sVar4;
  FGO_02_OBJ_160();
  return;
}



/* 800a7878 */
/* existing catalogue symbol. Purpose unresolved */


void FGO_02_OBJ_160(undefined4 param_1,short *param_2)

{
  int in_t0;
  int in_t1;
  int in_t2;
  int in_t3;
  int in_t4;
  int in_t5;
  int iVar1;
  
  param_2[3] = (short)(in_t5 * in_t0 >> 0xc);
  param_2[4] = (short)(in_t2 * in_t0 >> 0xc);
  iVar1 = in_t4 * in_t3 >> 0xc;
  *param_2 = (short)(in_t1 * in_t2 >> 0xc) + (short)(iVar1 * in_t5 >> 0xc);
  param_2[1] = (short)(iVar1 * in_t2 >> 0xc) - (short)(in_t1 * in_t5 >> 0xc);
  iVar1 = in_t1 * in_t3 >> 0xc;
  param_2[7] = (short)(in_t4 * in_t5 >> 0xc) + (short)(iVar1 * in_t2 >> 0xc);
  param_2[6] = (short)(iVar1 * in_t5 >> 0xc) - (short)(in_t4 * in_t2 >> 0xc);
  return;
}



/* 800a79a8 */
/* existing catalogue symbol. invokes gte_gpf12, gte_ldIR0, gte_ldIR1, gte_ldIR2, gte_ldIR3, gte_ldsv_, gte_stIR1, gte_stIR2, gte_stIR3 */


MATRIX * RotMatrix_gte(SVECTOR *r,MATRIX *m)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  uint uVar9;
  int iVar10;
  uint uVar11;
  int iVar12;
  uint uVar13;
  undefined4 uVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  
  iVar5._0_2_ = r->vx;
  iVar5._2_2_ = r->vy;
  uVar13 = (int)r->vz >> 0x1f;
  uVar11 = iVar5 >> 0x1f;
  uVar9 = (int)(short)iVar5 >> 0x1f;
  uVar1 = (&DAT_800b7104)[((int)r->vz + uVar13 ^ uVar13) & 0xfff] * 0x10000 + uVar13 ^ uVar13;
  uVar2 = (&DAT_800b7104)[((iVar5 >> 0x10) + uVar11 ^ uVar11) & 0xfff] * 0x10000 + uVar11 ^ uVar11;
  uVar3 = (&DAT_800b7104)[((int)(short)iVar5 + uVar9 ^ uVar9) & 0xfff] * 0x10000 + uVar9 ^ uVar9;
  iVar7 = (int)(((int)(&DAT_800b7104)[((int)(short)iVar5 + uVar9 ^ uVar9) & 0xfff] >> 0x10) << 0x10
               | uVar3 >> 0x10) >> 0x10;
  gte_ldIR0(iVar7);
  uVar9 = (int)uVar2 >> 0x10;
  gte_ldIR1(uVar9);
  iVar6 = (int)uVar1 >> 0x10;
  gte_ldIR2(iVar6);
  iVar4 = (int)(((int)(&DAT_800b7104)[((int)r->vz + uVar13 ^ uVar13) & 0xfff] >> 0x10) << 0x10 |
               uVar1 >> 0x10) >> 0x10;
  gte_ldIR3(iVar4);
  gte_gpf12();
  iVar5 = (int)(((int)(&DAT_800b7104)[((iVar5 >> 0x10) + uVar11 ^ uVar11) & 0xfff] >> 0x10) << 0x10
               | uVar2 >> 0x10) >> 0x10;
  uVar8 = gte_stIR1();
  iVar10 = gte_stIR2();
  iVar12 = gte_stIR3();
  iVar17 = (int)uVar3 >> 0x10;
  gte_ldIR0(iVar17);
  gte_ldIR1(uVar9);
  gte_ldIR2(iVar6);
  gte_ldIR3(iVar4);
  gte_gpf12();
  m->m[2][2] = (short)(iVar5 * iVar7 >> 0xc);
  uVar14 = gte_stIR1();
  iVar15 = gte_stIR2();
  iVar16 = gte_stIR3();
  gte_ldIR0(iVar4);
  gte_ldIR1(iVar5);
  gte_ldIR2(uVar14);
  gte_ldIR3(uVar8);
  gte_gpf12();
  uVar1 = gte_stIR1();
  iVar4 = gte_stIR2();
  iVar7 = gte_stIR3();
  gte_ldIR0(iVar6);
  gte_ldsv_(iVar5,uVar14,uVar8);
  gte_gpf12();
  *(uint *)(m->m[0] + 2) = (iVar4 + iVar10) * 0x10000 | uVar9 & 0xffff;
  iVar4 = gte_stIR1();
  *(uint *)m->m[0] = iVar4 * -0x10000 | uVar1 & 0xffff;
  iVar4 = gte_stIR2();
  iVar6 = gte_stIR3();
  *(uint *)(m->m[1] + 1) = (iVar5 * iVar17 >> 0xc) * -0x10000 | iVar12 - iVar4 & 0xffffU;
  *(uint *)m->m[2] = iVar15 - iVar7 & 0xffffU | (iVar16 + iVar6) * 0x10000;
  return m;
}



/* 800a7bb8 */
/* existing catalogue symbol. invokes RATAN_OBJ_13C, RATAN_OBJ_150, RATAN_OBJ_B4, trap */


long ratan2(long y,long x)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  long lVar4;
  
  bVar1 = x < 0;
  if (bVar1) {
    x = -x;
  }
  bVar2 = y < 0;
  if (bVar2) {
    y = -y;
  }
  if ((x != 0) || (iVar3 = 0, y != 0)) {
    if (y < x) {
      iVar3 = x >> 10;
      if ((y & 0x7fe00000U) == 0) {
        if (x == 0) {
          trap(0x1c00);
        }
        if ((x == 0xffffffff) && ((y & 0x3fffffU) == 0x200000)) {
          trap(0x1800);
        }
        lVar4 = RATAN_OBJ_150();
        return lVar4;
      }
      if (iVar3 == 0) {
        trap(0x1c00);
      }
      if ((iVar3 == -1) && (y == 0x80000000)) {
        trap(0x1800);
      }
      lVar4 = RATAN_OBJ_B4(y / iVar3);
      return lVar4;
    }
    iVar3 = y >> 10;
    if ((x & 0x7fe00000U) != 0) {
      if (iVar3 == 0) {
        trap(0x1c00);
      }
      if ((iVar3 == -1) && (x == 0x80000000)) {
        trap(0x1800);
      }
      lVar4 = RATAN_OBJ_13C(x / iVar3);
      return lVar4;
    }
    if (y == 0) {
      trap(0x1c00);
    }
    if ((y == 0xffffffff) && (x << 10 == -0x80000000)) {
      trap(0x1800);
    }
    iVar3 = 0x400 - *(short *)(&DAT_800bb104 + ((x << 10) / y) * 2);
    if (bVar1) {
      iVar3 = 0x800 - iVar3;
    }
    if (bVar2) {
      iVar3 = -iVar3;
    }
  }
  return iVar3;
}



/* 800a7c6c */
/* existing catalogue symbol. invokes RATAN_OBJ_150 / body: RATAN_OBJ_150(); return; */


void RATAN_OBJ_B4(void)

{
  RATAN_OBJ_150();
  return;
}



/* 800a7c80 */
/* existing catalogue symbol. invokes RATAN_OBJ_13C, trap */


int RATAN_OBJ_C8(int param_1,uint param_2,int param_3,int param_4)

{
  uint in_v0;
  int iVar1;
  
  iVar1 = param_1 >> 10;
  if ((param_2 & in_v0) != 0) {
    if (iVar1 == 0) {
      trap(0x1c00);
    }
    if ((iVar1 == -1) && (param_2 == 0x80000000)) {
      trap(0x1800);
    }
    iVar1 = RATAN_OBJ_13C((int)param_2 / iVar1);
    return iVar1;
  }
  if (param_1 == 0) {
    trap(0x1c00);
  }
  if ((param_1 == -1) && (param_2 << 10 == -0x80000000)) {
    trap(0x1800);
  }
  iVar1 = 0x400 - *(short *)(&DAT_800bb104 + ((int)(param_2 << 10) / param_1) * 2);
  if (param_3 != 0) {
    iVar1 = 0x800 - iVar1;
  }
  if (param_4 != 0) {
    iVar1 = -iVar1;
  }
  return iVar1;
}



/* 800a7cf4 */
/* existing catalogue symbol. Purpose unresolved */


int RATAN_OBJ_13C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  int in_v0;
  int iVar1;
  
  iVar1 = 0x400 - *(short *)(&DAT_800bb104 + in_v0);
  if (param_3 != 0) {
    iVar1 = 0x800 - iVar1;
  }
  if (param_4 != 0) {
    iVar1 = -iVar1;
  }
  return iVar1;
}



/* 800a7d08 */
/* existing catalogue symbol. Purpose unresolved */


int RATAN_OBJ_150(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  int in_v1;
  
  if (param_3 != 0) {
    in_v1 = 0x800 - in_v1;
  }
  if (param_4 != 0) {
    in_v1 = -in_v1;
  }
  return in_v1;
}



/* 800a7d38 */
/* existing catalogue symbol. loop / invokes FlushCache */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void _patch_gte(void)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  code *pcVar4;
  int iVar5;
  undefined4 unaff_retaddr;
  
  _DAT_800ca2f8 = unaff_retaddr;
  resident_entry_800af3b8();
  iVar1 = (*(code *)&SUB_000000b0)();
  piVar2 = (int *)(*(int *)(iVar1 + 0x18) + 0x28);
  pcVar4 = PATCHGTE_OBJ_AC;
  piVar3 = piVar2;
  do {
    iVar1 = *(int *)pcVar4;
    iVar5 = *piVar3;
    pcVar4 = (code *)((int)pcVar4 + 4);
    piVar3 = piVar3 + 1;
    if (iVar1 != iVar5) goto PATCHGTE_OBJ_88;
  } while (pcVar4 != PATCHGTE_OBJ_C4);
  pcVar4 = PATCHGTE_OBJ_C4;
  do {
    *piVar2 = *(int *)pcVar4;
    pcVar4 = (code *)((int)pcVar4 + 4);
    piVar2 = piVar2 + 1;
  } while (pcVar4 != PATCHGTE_OBJ_DC);
PATCHGTE_OBJ_88:
  FlushCache();
  resident_entry_800af3c8();
  return;
}



/* 800a7de4 */
/* existing catalogue symbol. invokes GPU_cw, ResetCallback, printf */


uint PATCHGTE_OBJ_AC(uint param_1)

{
  undefined4 in_at;
  undefined4 in_v0;
  undefined4 in_v1;
  uint uVar1;
  int in_k0;
  undefined4 unaff_retaddr;
  
  *(undefined4 *)(in_k0 + 4) = in_at;
  *(undefined4 *)(in_k0 + 8) = in_v0;
  *(undefined4 *)(in_k0 + 0xc) = in_v1;
  *(undefined4 *)(in_k0 + 0x7c) = unaff_retaddr;
  *(undefined4 *)(in_k0 + 4) = in_at;
  *(undefined4 *)(in_k0 + 8) = in_v0;
  *(undefined4 *)(in_k0 + 0xc) = EPC;
  *(undefined4 *)(in_k0 + 0x7c) = unaff_retaddr;
  uVar1 = param_1 & 7;
  if (uVar1 != 3) {
    if (uVar1 < 4) {
      if (uVar1 == 0) goto LAB_800a7e64;
    }
    else if (uVar1 == 5) {
      resident_gpu_memset_800aad20(&DAT_800bb964,0,0x80);
      ResetCallback();
      GPU_cw((uint)PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c & 0xffffff);
      DAT_800bb964 = resident_gpu_reset_800aa43c(param_1);
      DAT_800bb965 = 1;
      DAT_800bb968 = *(undefined2 *)(&DAT_800bb9e4 + (uint)DAT_800bb964 * 4);
      DAT_800bb96a = *(undefined2 *)(&DAT_800bb9f0 + (uint)DAT_800bb964 * 4);
      resident_gpu_memset_800aad20(&DAT_800bb974,0xffffffff,0x5c);
      resident_gpu_memset_800aad20(&DAT_800bb9d0,0xffffffff,0x14);
      return (uint)DAT_800bb964;
    }
    if (DAT_800bb966 < 2) {
      uVar1 = (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x34))(1);
      return uVar1;
    }
    uVar1 = (*(code *)PTR_printf_800bb960)(s_ResetGraph__d_____800250bc,param_1);
    return uVar1;
  }
LAB_800a7e64:
                    /* WARNING: Subroutine does not return */
  printf(s_ResetGraph_jtb__08x_env__08x_8002509c,&PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb91c,
         &DAT_800bb964);
}



/* 800a7dfc */
/* existing catalogue symbol. invokes GPU_cw, ResetCallback, printf */


uint PATCHGTE_OBJ_C4(uint param_1)

{
  undefined4 in_at;
  undefined4 in_v0;
  undefined4 in_v1;
  uint uVar1;
  int in_k0;
  undefined4 unaff_retaddr;
  
  *(undefined4 *)(in_k0 + 4) = in_at;
  *(undefined4 *)(in_k0 + 8) = in_v0;
  *(undefined4 *)(in_k0 + 0xc) = in_v1;
  *(undefined4 *)(in_k0 + 0x7c) = unaff_retaddr;
  uVar1 = param_1 & 7;
  if (uVar1 != 3) {
    if (uVar1 < 4) {
      if (uVar1 == 0) goto LAB_800a7e64;
    }
    else if (uVar1 == 5) {
      resident_gpu_memset_800aad20(&DAT_800bb964,0,0x80);
      ResetCallback();
      GPU_cw((uint)PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c & 0xffffff);
      DAT_800bb964 = resident_gpu_reset_800aa43c(param_1);
      DAT_800bb965 = 1;
      DAT_800bb968 = *(undefined2 *)(&DAT_800bb9e4 + (uint)DAT_800bb964 * 4);
      DAT_800bb96a = *(undefined2 *)(&DAT_800bb9f0 + (uint)DAT_800bb964 * 4);
      resident_gpu_memset_800aad20(&DAT_800bb974,0xffffffff,0x5c);
      resident_gpu_memset_800aad20(&DAT_800bb9d0,0xffffffff,0x14);
      return (uint)DAT_800bb964;
    }
    if (DAT_800bb966 < 2) {
      uVar1 = (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x34))(1);
      return uVar1;
    }
    uVar1 = (*(code *)PTR_printf_800bb960)(s_ResetGraph__d_____800250bc,param_1);
    return uVar1;
  }
LAB_800a7e64:
                    /* WARNING: Subroutine does not return */
  printf(s_ResetGraph_jtb__08x_env__08x_8002509c,&PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb91c,
         &DAT_800bb964);
}



/* 800a7e14 */
/* existing catalogue symbol. invokes GPU_cw, ResetCallback, printf */


uint PATCHGTE_OBJ_DC(uint param_1)

{
  uint uVar1;
  
  uVar1 = param_1 & 7;
  if (uVar1 != 3) {
    if (uVar1 < 4) {
      if (uVar1 == 0) goto LAB_800a7e64;
    }
    else if (uVar1 == 5) {
      resident_gpu_memset_800aad20(&DAT_800bb964,0,0x80);
      ResetCallback();
      GPU_cw((uint)PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c & 0xffffff);
      DAT_800bb964 = resident_gpu_reset_800aa43c(param_1);
      DAT_800bb965 = 1;
      DAT_800bb968 = *(undefined2 *)(&DAT_800bb9e4 + (uint)DAT_800bb964 * 4);
      DAT_800bb96a = *(undefined2 *)(&DAT_800bb9f0 + (uint)DAT_800bb964 * 4);
      resident_gpu_memset_800aad20(&DAT_800bb974,0xffffffff,0x5c);
      resident_gpu_memset_800aad20(&DAT_800bb9d0,0xffffffff,0x14);
      return (uint)DAT_800bb964;
    }
    if (DAT_800bb966 < 2) {
      uVar1 = (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x34))(1);
      return uVar1;
    }
    uVar1 = (*(code *)PTR_printf_800bb960)(s_ResetGraph__d_____800250bc,param_1);
    return uVar1;
  }
LAB_800a7e64:
                    /* WARNING: Subroutine does not return */
  printf(s_ResetGraph_jtb__08x_env__08x_8002509c,&PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb91c,
         &DAT_800bb964);
}



/* 800a7e18 */
/* unresolved. invokes GPU_cw, ResetCallback, printf */


uint resident_entry_800a7e18(uint param_1)

{
  uint uVar1;
  
  uVar1 = param_1 & 7;
  if (uVar1 != 3) {
    if (uVar1 < 4) {
      if (uVar1 == 0) goto LAB_800a7e64;
    }
    else if (uVar1 == 5) {
      resident_gpu_memset_800aad20(&DAT_800bb964,0,0x80);
      ResetCallback();
      GPU_cw((uint)PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c & 0xffffff);
      DAT_800bb964 = resident_gpu_reset_800aa43c(param_1);
      DAT_800bb965 = 1;
      DAT_800bb968 = *(undefined2 *)(&DAT_800bb9e4 + (uint)DAT_800bb964 * 4);
      DAT_800bb96a = *(undefined2 *)(&DAT_800bb9f0 + (uint)DAT_800bb964 * 4);
      resident_gpu_memset_800aad20(&DAT_800bb974,0xffffffff,0x5c);
      resident_gpu_memset_800aad20(&DAT_800bb9d0,0xffffffff,0x14);
      return (uint)DAT_800bb964;
    }
    if (DAT_800bb966 < 2) {
      uVar1 = (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x34))(1);
      return uVar1;
    }
    uVar1 = (*(code *)PTR_printf_800bb960)(s_ResetGraph__d_____800250bc,param_1);
    return uVar1;
  }
LAB_800a7e64:
                    /* WARNING: Subroutine does not return */
  printf(s_ResetGraph_jtb__08x_env__08x_8002509c,&PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb91c,
         &DAT_800bb964);
}



/* 800a7f8c */
/* unresolved. Purpose unresolved */


uint resident_entry_800a7f8c(char param_1)

{
  uint uVar1;
  
  uVar1 = (uint)DAT_800bb966;
  DAT_800bb966 = param_1;
  if (param_1 != '\0') {
    uVar1 = (*(code *)PTR_printf_800bb960)
                      (s_SetGraphDebug_level__d_type__d_r_800250d0,param_1,DAT_800bb964,DAT_800bb967
                      );
    return uVar1;
  }
  return uVar1;
}



/* 800a7fd4 */
/* listing expression. body: return; */


void resident_empty_return_800a7fd4(void)

{
  return;
}



/* 800a7fe8 */
/* unresolved. invokes DMACallback */


uint resident_entry_800a7fe8(uint param_1)

{
  uint uVar1;
  
  uVar1 = (uint)DAT_800bb965;
  if (1 < DAT_800bb966) {
    uVar1 = (*(code *)PTR_printf_800bb960)(s_SetGrapQue__d_____800250fc,param_1);
    return uVar1;
  }
  if (param_1 != DAT_800bb965) {
    (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x34))(1);
    DAT_800bb965 = (byte)param_1;
    DMACallback(2,0);
  }
  return uVar1;
}



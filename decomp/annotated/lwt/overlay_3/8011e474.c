/* reviewed. Scrolls the credits draw list. LWT extends the visibility threshold from -49 to -112. */

/* WARNING: Removing unreachable block (ram,0x8011e4d0) */
/* WARNING: Removing unreachable block (ram,0x8011e4e0) */
/* WARNING: Removing unreachable block (ram,0x8011e4e8) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint * overlay_3_credits_scroll_and_draw_8011e474(int param_1,uint *param_2,uint *param_3)

{
  byte bVar1;
  byte bVar2;
  short sVar3;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  ushort uVar7;
  ushort uVar8;
  int iVar9;
  int iVar10;
  uint *puVar11;
  uint *puVar12;
  short *psVar13;
  
  iVar10 = (int)*(short *)(param_1 + 0x1532);
  _DAT_8011eac4 = 0x202;
  if (iVar10 < 0x152) {
    iVar9 = iVar10 * 4 + param_1;
    do {
      if (*(int *)(param_1 + 0x1538) % 2 == 0) {
        *(int *)(iVar9 + 0x54c) = *(int *)(iVar9 + 0x54c) + -2;
      }
      iVar10 = iVar10 + 1;
      iVar9 = iVar9 + 4;
    } while (iVar10 < 0x152);
  }
  iVar10 = (int)*(short *)(param_1 + 0x1532);
  if (iVar10 < 0x152) {
    iVar9 = iVar10 * 4 + param_1;
    do {
      if (500 < *(int *)(iVar9 + 0x54c)) break;
      *(short *)(param_1 + 0x1534) = (short)iVar10;
      iVar10 = iVar10 + 1;
      iVar9 = iVar9 + 4;
    } while (iVar10 < 0x152);
  }
  iVar10 = 0;
  if (0 < *(short *)(param_1 + 0x1534)) {
    iVar9 = 0;
    do {
      iVar10 = iVar10 + 1;
      if (-0x71 < *(int *)(param_1 + iVar9 + 0x54c)) break;
      *(short *)(param_1 + 0x1532) = (short)iVar10;
      iVar9 = iVar10 * 4;
    } while (iVar10 < *(short *)(param_1 + 0x1534));
  }
  iVar10 = (int)*(short *)(param_1 + 0x1532);
  if (iVar10 <= *(short *)(param_1 + 0x1534)) {
    iVar9 = iVar10 * 2 + param_1;
    psVar13 = (short *)(iVar10 * 4 + param_1);
    puVar11 = param_3 + 1;
    do {
      sVar3 = *(short *)(iVar9 + 0xa98);
      uVar4 = *(ushort *)(iVar9 + 0xd3e);
      uVar5 = *(ushort *)(iVar9 + 0x128a);
      iVar9 = iVar9 + 2;
      sVar6 = *psVar13;
      uVar7 = psVar13[0x2a6];
      psVar13 = psVar13 + 2;
      bVar1 = *(byte *)(param_1 + iVar10 + 0xfe4);
      bVar2 = *(byte *)(param_1 + iVar10 + 0x1137);
      uVar8 = *(ushort *)(param_1 + 0x1530);
      iVar10 = iVar10 + 1;
      *puVar11 = 0x66808080;
      puVar11[1] = (uint)uVar7 << 0x10 | (int)sVar6;
      puVar11[2] = (uint)uVar8 << 0x10 | (uint)bVar2 << 8 | (uint)bVar1;
      puVar11[3] = (uint)uVar4 << 0x10 | (int)sVar3;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
      *param_3 = *param_2 | 0x4000000;
      puVar12 = param_3 + 5;
      *param_2 = (uint)param_3 & 0xffffff;
      *(undefined *)((int)puVar11 + 0x13) = 1;
      puVar11[5] = uVar5 & 0x9ff | 0xe1000200;
      puVar11 = puVar11 + 7;
                    /* Probable PsyQ macro: addPrim(). */
      *puVar12 = *puVar12 & 0xff000000 | *param_2 & 0xffffff;
      *param_2 = *param_2 & 0xff000000 | (uint)puVar12 & 0xffffff;
      param_3 = param_3 + 7;
    } while (iVar10 <= *(short *)(param_1 + 0x1534));
  }
  *(undefined *)((int)param_3 + 3) = 1;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
  param_3[1] = 0xe1000220;
                    /* Probable PsyQ macro: addPrim(). */
  *param_3 = *param_3 & 0xff000000 | *param_2 & 0xffffff;
  *param_2 = *param_2 & 0xff000000 | (uint)param_3 & 0xffffff;
  return param_3 + 2;
}


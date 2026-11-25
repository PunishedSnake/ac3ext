/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 80060cb8 */
/* upstream candidate. loop / invokes gte_ldSXY0, gte_ldSXY1, gte_ldSXY2, gte_nclip_b, gte_stMAC0, printf, trap */


void resident_terrain_outline_grid_80060cb8(int param_1)

{
  uint *puVar1;
  int iVar2;
  undefined4 *puVar3;
  uint uVar4;
  uint uVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  ushort *puVar8;
  ushort *puVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  ushort *puVar17;
  int iVar18;
  int iVar19;
  int iVar20;
  undefined4 local_268 [32];
  uint local_1e8 [32];
  uint local_168 [32];
  uint local_e8 [7];
  int local_cc [7];
  uint local_b0 [7];
  int local_94 [7];
  ushort local_78;
  ushort local_76;
  ushort local_74;
  ushort local_72;
  ushort local_70;
  ushort local_6e;
  ushort local_6c;
  ushort local_6a;
  undefined2 local_68 [28];
  undefined4 local_30;
  
  iVar15 = *(int *)(param_1 + 0x18);
  puVar7 = local_268;
  if (iVar15 == 0) {
    iVar15 = 0;
    *(undefined4 *)(param_1 + 0x48) = 0;
    *(undefined4 *)(param_1 + 0x4c) = 0;
    *(undefined4 *)(param_1 + 0x50) = 0;
    *(undefined4 *)(param_1 + 0x54) = 0;
    *(undefined4 *)(param_1 + 0x58) = 0;
    *(undefined4 *)(param_1 + 0x5c) = 0;
    do {
      puVar3 = puVar7 + 0x20;
      puVar7 = puVar7 + 1;
      iVar15 = iVar15 + 1;
      *(undefined4 *)(param_1 + 0x60) = *puVar3;
      param_1 = param_1 + 4;
    } while (iVar15 < 1);
  }
  else {
    puVar17 = (ushort *)(param_1 + 0x1c);
    iVar18 = 0;
    puVar3 = puVar7;
    do {
      puVar3[0x20] = 0;
      *puVar3 = 0xffffffff;
      iVar18 = iVar18 + 1;
      puVar3 = puVar3 + 1;
    } while (iVar18 < 0x20);
    iVar18 = 0;
    local_76 = 0x7fff;
    local_78 = 0x7fff;
    local_72 = 0x8000;
    local_74 = 0x8000;
    if (0 < iVar15) {
      puVar8 = (ushort *)(param_1 + 0x1e);
      puVar9 = puVar17;
      do {
        if ((short)local_74 < (short)*puVar9) {
          local_74 = *puVar9;
        }
        if ((short)local_72 < (short)*puVar8) {
          local_72 = *puVar8;
        }
        if ((short)*puVar9 < (short)local_78) {
          local_78 = *puVar9;
        }
        if ((short)*puVar8 < (short)local_76) {
          local_76 = *puVar8;
        }
        iVar18 = iVar18 + 1;
        puVar8 = puVar8 + 2;
        puVar9 = puVar9 + 2;
      } while (iVar18 < iVar15);
    }
    local_70 = local_78 & 0xf800;
    local_6c = local_74 + 0x7ff & 0xf800;
    iVar16 = (int)(short)local_6c - (int)(short)(local_78 & 0xf800) >> 0xb;
    local_6e = local_76 & 0xf800;
    local_6a = local_72 + 0x7ff & 0xf800;
    iVar18 = (int)(short)local_6a - (int)(short)(local_76 & 0xf800) >> 0xb;
    if ((((iVar16 < 0) || (iVar18 < 0)) || (0x1f < iVar16)) || (0x1f < iVar18)) {
                    /* WARNING: Subroutine does not return */
      printf(s_Error_test_makegrid__nx__d__ny___80024598,iVar16,iVar18);
    }
    iVar19 = 0;
    puVar3 = puVar7;
    if (0 < iVar15) {
      do {
        if (iVar15 == 0) {
          trap(0x1c00);
        }
        if ((iVar15 == -1) && (iVar19 == -0x80000000)) {
          trap(0x1800);
        }
        if (iVar15 == 0) {
          trap(0x1c00);
        }
        if ((iVar15 == -1) && (iVar19 + 1 == -0x80000000)) {
          trap(0x1800);
        }
        uVar10 = (uint)(short)puVar17[(iVar19 % iVar15) * 2];
        uVar4 = (uint)(short)puVar17[((iVar19 + 1) % iVar15) * 2];
        uVar11 = uVar4;
        if ((int)uVar4 < (int)uVar10) {
          uVar11 = uVar10;
          uVar10 = uVar4;
        }
        uVar12 = (uint)(short)(puVar17 + (iVar19 % iVar15) * 2)[1];
        uVar5 = (uint)(short)(puVar17 + ((iVar19 + 1) % iVar15) * 2)[1];
        uVar4 = uVar5;
        if ((int)uVar12 <= (int)uVar5) {
          uVar4 = uVar12;
          uVar12 = uVar5;
        }
        uVar10 = uVar10 & 0xfffff800;
        uVar4 = uVar4 & 0xfffff800;
        *(short *)(puVar3 + 0x80) = (short)uVar10;
        *(short *)((int)puVar3 + 0x202) = (short)uVar4;
        puVar3[0x6e] = (int)(uVar10 - (int)(short)local_70) >> 0xb;
        iVar19 = iVar19 + 1;
        puVar3[0x75] = (int)(uVar4 - (int)(short)local_6e) >> 0xb;
        puVar3[0x60] = puVar3[0x6e] + ((int)((uVar11 + 0x7ff & 0xfffff800) - uVar10) >> 0xb);
        puVar3[0x67] = puVar3[0x75] + ((int)((uVar12 + 0x7ff & 0xfffff800) - uVar4) >> 0xb);
        puVar3 = puVar3 + 1;
      } while (iVar19 < iVar15);
    }
    iVar19 = 0;
    puVar3 = puVar7;
    if (0 < iVar15) {
      do {
        if (iVar15 == 0) {
          trap(0x1c00);
        }
        if ((iVar15 == -1) && (iVar19 == -0x80000000)) {
          trap(0x1800);
        }
        if (iVar15 == 0) {
          trap(0x1c00);
        }
        if ((iVar15 == -1) && (iVar19 + 1 == -0x80000000)) {
          trap(0x1800);
        }
        gte_ldSXY0(*(undefined4 *)(puVar17 + (iVar19 % iVar15) * 2));
        gte_ldSXY1(*(undefined4 *)(puVar17 + ((iVar19 + 1) % iVar15) * 2));
        uVar11 = puVar3[0x6e];
        uVar10 = puVar3[0x60];
        iVar20 = puVar3[0x75];
        iVar14 = puVar3[0x67];
        local_30 = CONCAT22(*(undefined2 *)((int)puVar3 + 0x202),(short)local_30);
        if (iVar20 <= iVar14) {
          puVar6 = puVar7 + iVar20;
          iVar13 = iVar20;
          do {
            uVar12 = 0;
            local_30 = CONCAT22(local_30._2_2_,*(undefined2 *)(puVar3 + 0x80));
            gte_ldSXY2(local_30);
            uVar5 = 0xffffffff;
            for (uVar4 = uVar11; (int)uVar4 <= (int)uVar10; uVar4 = uVar4 + 1) {
              gte_nclip_b();
              local_30._2_2_ = (short)((uint)local_30 >> 0x10);
              local_30 = CONCAT22(local_30._2_2_,(short)local_30 + 0x800);
              iVar2 = gte_stMAC0();
              if (0 < iVar2) {
                uVar12 = uVar12 | 1 << (uVar4 & 0x1f);
              }
              gte_ldSXY2(local_30);
              uVar5 = ~uVar12;
            }
            puVar6[0x40] = uVar5;
            iVar13 = iVar13 + 1;
            local_30 = CONCAT22(local_30._2_2_ + 0x800,(short)local_30);
            puVar6 = puVar6 + 1;
          } while (iVar13 <= iVar14);
        }
        iVar13 = iVar20 + 1;
        uVar4 = uVar11;
        if (iVar13 < iVar14) {
          puVar6 = puVar7 + iVar13;
          iVar2 = iVar13 * 4 + -4;
          do {
            uVar4 = uVar11;
            do {
              uVar12 = uVar4;
              uVar4 = uVar12 + 1;
              if ((int)uVar10 <= (int)uVar4) goto LAB_800611d8;
            } while ((((int)puVar6[0x40] >> (uVar12 & 0x1f) ^ (int)puVar6[0x40] >> (uVar4 & 0x1f)) &
                     1U) == 0);
            uVar4 = 1 << (uVar12 & 0x1f);
            *(uint *)((int)local_1e8 + iVar2) = *(uint *)((int)local_1e8 + iVar2) | uVar4;
            puVar6[0x20] = puVar6[0x20] | uVar4;
LAB_800611d8:
            puVar6 = puVar6 + 1;
            iVar13 = iVar13 + 1;
            iVar2 = iVar2 + 4;
            uVar4 = uVar11;
          } while (iVar13 < iVar14);
        }
joined_r0x800611f4:
        uVar12 = uVar4;
        uVar4 = uVar12 + 1;
        if ((int)uVar4 < (int)uVar10) {
          iVar13 = iVar20 + 1;
          if (iVar13 < iVar14) {
            iVar2 = iVar13 * 4 + -4;
            puVar6 = puVar7 + iVar13;
            uVar5 = local_168[iVar20];
            do {
              puVar1 = puVar6 + 0x40;
              if (((uVar5 ^ *puVar1) & 1 << (uVar4 & 0x1f)) != 0) {
                *(uint *)((int)local_1e8 + iVar2) =
                     *(uint *)((int)local_1e8 + iVar2) | 3 << (uVar12 & 0x1f);
                break;
              }
              iVar2 = iVar2 + 4;
              iVar13 = iVar13 + 1;
              puVar6 = puVar6 + 1;
              uVar5 = *puVar1;
            } while (iVar13 < iVar14);
          }
          goto joined_r0x800611f4;
        }
        if ((int)(uVar10 - uVar11) < 2) {
          local_1e8[iVar14 + -1] = local_1e8[iVar14 + -1] | 1 << (uVar11 & 0x1f);
        }
        else {
          uVar11 = uVar11 + 1;
          if ((int)uVar11 < (int)uVar10) {
            iVar13 = iVar14 + -1;
            do {
              if (((local_168[iVar13] ^ local_168[iVar14]) & 1 << (uVar11 & 0x1f)) != 0) {
                local_1e8[iVar13] = local_1e8[iVar13] | 3 << (uVar11 - 1 & 0x1f);
              }
              uVar11 = uVar11 + 1;
            } while ((int)uVar11 < (int)uVar10);
          }
        }
        if (iVar14 - iVar20 < 2) {
          local_1e8[iVar20] = local_1e8[iVar20] | 1 << (uVar10 - 1 & 0x1f);
        }
        else {
          iVar20 = iVar20 + 1;
          if (iVar20 < iVar14) {
            uVar11 = 1 << (uVar10 - 1 & 0x1f);
            iVar13 = iVar20 * 4 + -4;
            puVar6 = puVar7 + iVar20;
            do {
              if ((((int)puVar6[0x40] >> (uVar10 - 1 & 0x1f) ^ (int)puVar6[0x40] >> (uVar10 & 0x1f))
                  & 1U) != 0) {
                *(uint *)((int)local_1e8 + iVar13) = *(uint *)((int)local_1e8 + iVar13) | uVar11;
                puVar6[0x20] = puVar6[0x20] | uVar11;
              }
              iVar13 = iVar13 + 4;
              iVar20 = iVar20 + 1;
              puVar6 = puVar6 + 1;
            } while (iVar20 < iVar14);
          }
        }
        iVar19 = iVar19 + 1;
        puVar3 = puVar3 + 1;
      } while (iVar19 < iVar15);
    }
    iVar15 = 0;
    puVar3 = puVar7;
    if (0 < iVar18) {
      do {
        uVar11 = 1;
        iVar19 = 0;
        if (0 < iVar16) {
          uVar10 = puVar3[0x20] & 1;
          do {
            if (uVar10 != 0) {
              puVar3[0x40] = (int)uVar11 >> 1;
              break;
            }
            uVar11 = uVar11 | uVar11 << 1;
            iVar19 = iVar19 + 1;
            uVar10 = uVar11 & puVar3[0x20];
          } while (iVar19 < iVar16);
        }
        iVar15 = iVar15 + 1;
        puVar3 = puVar3 + 1;
      } while (iVar15 < iVar18);
    }
    iVar15 = 0;
    puVar3 = puVar7;
    if (0 < iVar18) {
      do {
        uVar11 = 0x80000000;
        iVar19 = 0x1f;
        do {
          if ((uVar11 & puVar3[0x20]) != 0) {
            puVar3[0x20] = ~(uVar11 << 1 | puVar3[0x40]);
            break;
          }
          iVar19 = iVar19 + -1;
          uVar11 = uVar11 | (int)uVar11 >> 1;
        } while (-1 < iVar19);
        iVar15 = iVar15 + 1;
        puVar3 = puVar3 + 1;
      } while (iVar15 < iVar18);
    }
    *(int *)(param_1 + 0x48) = (int)((uint)local_70 << 0x10) >> 0x1b;
    *(int *)(param_1 + 0x4c) = (int)((uint)local_6e << 0x10) >> 0x1b;
    *(int *)(param_1 + 0x50) = (int)((uint)local_6c << 0x10) >> 0x1b;
    iVar15 = 0;
    *(int *)(param_1 + 0x58) = iVar16;
    *(int *)(param_1 + 0x5c) = iVar18;
    *(int *)(param_1 + 0x54) = (int)((uint)local_6a << 0x10) >> 0x1b;
    if (0 < iVar18) {
      do {
        puVar3 = puVar7 + 0x20;
        puVar7 = puVar7 + 1;
        iVar15 = iVar15 + 1;
        *(undefined4 *)(param_1 + 0x60) = *puVar3;
        param_1 = param_1 + 4;
      } while (iVar15 < iVar18);
    }
  }
  return;
}



/* 80060ea8 */
/* unresolved. Purpose unresolved */


void resident_entry_80060ea8(void)

{
  int unaff_s6;
  
  *(undefined4 *)(unaff_s6 + 0x48) = 0;
  *(undefined4 *)(unaff_s6 + 0x4c) = 0;
  *(undefined4 *)(unaff_s6 + 0x50) = 0;
  *(undefined4 *)(unaff_s6 + 0x54) = 0;
  *(undefined4 *)(unaff_s6 + 0x58) = 0;
  *(undefined4 *)(unaff_s6 + 0x5c) = 0;
  return;
}



/* 80060ec4 */
/* unresolved. loop / invokes gte_ldSXY0, gte_ldSXY1, gte_ldSXY2, gte_nclip_b, gte_stMAC0, trap */


void resident_entry_80060ec4(void)

{
  uint *puVar1;
  undefined4 *puVar2;
  ushort uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  short *psVar10;
  uint uVar11;
  int iVar12;
  short *psVar13;
  int in_t3;
  int iVar14;
  int unaff_s1;
  int unaff_s3;
  int unaff_s4;
  int unaff_s5;
  int unaff_s6;
  int iVar15;
  int iVar16;
  int iVar17;
  
  iVar15 = 0;
  iVar16 = in_t3;
  if (0 < unaff_s1) {
    do {
      if (unaff_s1 == 0) {
        trap(0x1c00);
      }
      if ((unaff_s1 == -1) && (iVar15 == -0x80000000)) {
        trap(0x1800);
      }
      if (unaff_s1 == 0) {
        trap(0x1c00);
      }
      if ((unaff_s1 == -1) && (iVar15 + 1 == -0x80000000)) {
        trap(0x1800);
      }
      psVar10 = (short *)(unaff_s5 + (iVar15 % unaff_s1) * 4);
      psVar13 = (short *)(unaff_s5 + ((iVar15 + 1) % unaff_s1) * 4);
      uVar7 = (uint)*psVar10;
      uVar5 = (uint)*psVar13;
      uVar9 = uVar5;
      if ((int)uVar5 < (int)uVar7) {
        uVar9 = uVar7;
        uVar7 = uVar5;
      }
      uVar11 = (uint)psVar10[1];
      uVar6 = (uint)psVar13[1];
      uVar5 = uVar6;
      if ((int)uVar11 <= (int)uVar6) {
        uVar5 = uVar11;
        uVar11 = uVar6;
      }
      uVar7 = uVar7 & 0xfffff800;
      uVar5 = uVar5 & 0xfffff800;
      *(short *)(iVar16 + 0x200) = (short)uVar7;
      *(short *)(iVar16 + 0x202) = (short)uVar5;
      *(int *)(iVar16 + 0x1b8) = (int)(uVar7 - (int)*(short *)(in_t3 + 0x1f8)) >> 0xb;
      iVar15 = iVar15 + 1;
      *(int *)(iVar16 + 0x1d4) = (int)(uVar5 - (int)*(short *)(in_t3 + 0x1fa)) >> 0xb;
      *(int *)(iVar16 + 0x180) =
           *(int *)(iVar16 + 0x1b8) + ((int)((uVar9 + 0x7ff & 0xfffff800) - uVar7) >> 0xb);
      *(int *)(iVar16 + 0x19c) =
           *(int *)(iVar16 + 0x1d4) + ((int)((uVar11 + 0x7ff & 0xfffff800) - uVar5) >> 0xb);
      iVar16 = iVar16 + 4;
    } while (iVar15 < unaff_s1);
  }
  iVar15 = 0;
  iVar16 = in_t3;
  if (0 < unaff_s1) {
    do {
      if (unaff_s1 == 0) {
        trap(0x1c00);
      }
      if ((unaff_s1 == -1) && (iVar15 == -0x80000000)) {
        trap(0x1800);
      }
      if (unaff_s1 == 0) {
        trap(0x1c00);
      }
      if ((unaff_s1 == -1) && (iVar15 + 1 == -0x80000000)) {
        trap(0x1800);
      }
      gte_ldSXY0(*(undefined4 *)(unaff_s5 + (iVar15 % unaff_s1) * 4));
      gte_ldSXY1(*(undefined4 *)(unaff_s5 + ((iVar15 + 1) % unaff_s1) * 4));
      uVar9 = *(uint *)(iVar16 + 0x1b8);
      uVar7 = *(uint *)(iVar16 + 0x180);
      iVar17 = *(int *)(iVar16 + 0x1d4);
      iVar14 = *(int *)(iVar16 + 0x19c);
      *(undefined2 *)(in_t3 + 0x23a) = *(undefined2 *)(iVar16 + 0x202);
      if (iVar17 <= iVar14) {
        iVar8 = iVar17 * 4 + in_t3;
        iVar12 = iVar17;
        do {
          uVar11 = 0;
          *(undefined2 *)(in_t3 + 0x238) = *(undefined2 *)(iVar16 + 0x200);
          gte_ldSXY2(*(undefined4 *)(in_t3 + 0x238));
          uVar6 = 0xffffffff;
          for (uVar5 = uVar9; (int)uVar5 <= (int)uVar7; uVar5 = uVar5 + 1) {
            gte_nclip_b();
            *(short *)(in_t3 + 0x238) = *(short *)(in_t3 + 0x238) + 0x800;
            iVar4 = gte_stMAC0();
            if (0 < iVar4) {
              uVar11 = uVar11 | 1 << (uVar5 & 0x1f);
            }
            gte_ldSXY2(*(undefined4 *)(in_t3 + 0x238));
            uVar6 = ~uVar11;
          }
          *(uint *)(iVar8 + 0x100) = uVar6;
          iVar12 = iVar12 + 1;
          *(short *)(in_t3 + 0x23a) = *(short *)(in_t3 + 0x23a) + 0x800;
          iVar8 = iVar8 + 4;
        } while (iVar12 <= iVar14);
      }
      iVar12 = iVar17 + 1;
      if (iVar12 < iVar14) {
        iVar8 = iVar12 * 4 + in_t3;
        iVar4 = iVar12 * 4 + -4;
        do {
          if ((int)(uVar9 + 1) < (int)uVar7) {
            uVar5 = uVar9 + 1;
            uVar11 = uVar9;
            do {
              uVar6 = uVar5;
              if (((*(int *)(iVar8 + 0x100) >> (uVar11 & 0x1f) ^
                   *(int *)(iVar8 + 0x100) >> (uVar6 & 0x1f)) & 1U) != 0) {
                uVar5 = 1 << (uVar11 & 0x1f);
                *(uint *)(in_t3 + iVar4 + 0x80) = *(uint *)(in_t3 + iVar4 + 0x80) | uVar5;
                *(uint *)(iVar8 + 0x80) = *(uint *)(iVar8 + 0x80) | uVar5;
                break;
              }
              uVar5 = uVar6 + 1;
              uVar11 = uVar6;
            } while ((int)(uVar6 + 1) < (int)uVar7);
          }
          iVar8 = iVar8 + 4;
          iVar12 = iVar12 + 1;
          iVar4 = iVar4 + 4;
        } while (iVar12 < iVar14);
      }
      uVar5 = uVar9 + 1;
      if ((int)uVar5 < (int)uVar7) {
        do {
          iVar12 = iVar17 + 1;
          if (iVar12 < iVar14) {
            iVar4 = iVar12 * 4 + -4;
            iVar8 = iVar12 * 4 + in_t3;
            uVar11 = *(uint *)(in_t3 + iVar17 * 4 + 0x100);
            do {
              puVar1 = (uint *)(iVar8 + 0x100);
              if (((uVar11 ^ *puVar1) & 1 << (uVar5 & 0x1f)) != 0) {
                *(uint *)(in_t3 + iVar4 + 0x80) =
                     *(uint *)(in_t3 + iVar4 + 0x80) | 3 << (uVar5 - 1 & 0x1f);
                break;
              }
              iVar4 = iVar4 + 4;
              iVar12 = iVar12 + 1;
              iVar8 = iVar8 + 4;
              uVar11 = *puVar1;
            } while (iVar12 < iVar14);
          }
          uVar5 = uVar5 + 1;
        } while ((int)uVar5 < (int)uVar7);
      }
      if ((int)(uVar7 - uVar9) < 2) {
        iVar12 = in_t3 + (iVar14 + -1) * 4;
        *(uint *)(iVar12 + 0x80) = *(uint *)(iVar12 + 0x80) | 1 << (uVar9 & 0x1f);
      }
      else {
        uVar9 = uVar9 + 1;
        if ((int)uVar9 < (int)uVar7) {
          iVar12 = in_t3 + (iVar14 + -1) * 4;
          do {
            if (((*(uint *)(iVar12 + 0x100) ^ *(uint *)(in_t3 + iVar14 * 4 + 0x100)) &
                1 << (uVar9 & 0x1f)) != 0) {
              *(uint *)(iVar12 + 0x80) = *(uint *)(iVar12 + 0x80) | 3 << (uVar9 - 1 & 0x1f);
            }
            uVar9 = uVar9 + 1;
          } while ((int)uVar9 < (int)uVar7);
        }
      }
      if (iVar14 - iVar17 < 2) {
        iVar17 = in_t3 + iVar17 * 4;
        *(uint *)(iVar17 + 0x80) = *(uint *)(iVar17 + 0x80) | 1 << (uVar7 - 1 & 0x1f);
      }
      else {
        iVar17 = iVar17 + 1;
        if (iVar17 < iVar14) {
          uVar9 = 1 << (uVar7 - 1 & 0x1f);
          iVar8 = iVar17 * 4 + -4;
          iVar12 = iVar17 * 4 + in_t3;
          do {
            if (((*(int *)(iVar12 + 0x100) >> (uVar7 - 1 & 0x1f) ^
                 *(int *)(iVar12 + 0x100) >> (uVar7 & 0x1f)) & 1U) != 0) {
              *(uint *)(in_t3 + iVar8 + 0x80) = *(uint *)(in_t3 + iVar8 + 0x80) | uVar9;
              *(uint *)(iVar12 + 0x80) = *(uint *)(iVar12 + 0x80) | uVar9;
            }
            iVar8 = iVar8 + 4;
            iVar17 = iVar17 + 1;
            iVar12 = iVar12 + 4;
          } while (iVar17 < iVar14);
        }
      }
      iVar15 = iVar15 + 1;
      iVar16 = iVar16 + 4;
    } while (iVar15 < unaff_s1);
  }
  iVar15 = 0;
  iVar16 = in_t3;
  if (0 < unaff_s3) {
    do {
      uVar9 = 1;
      iVar17 = 0;
      if (0 < unaff_s4) {
        uVar7 = *(uint *)(iVar16 + 0x80) & 1;
        do {
          if (uVar7 != 0) {
            *(int *)(iVar16 + 0x100) = (int)uVar9 >> 1;
            break;
          }
          uVar9 = uVar9 | uVar9 << 1;
          iVar17 = iVar17 + 1;
          uVar7 = uVar9 & *(uint *)(iVar16 + 0x80);
        } while (iVar17 < unaff_s4);
      }
      iVar15 = iVar15 + 1;
      iVar16 = iVar16 + 4;
    } while (iVar15 < unaff_s3);
  }
  iVar15 = 0;
  iVar16 = in_t3;
  if (0 < unaff_s3) {
    do {
      uVar9 = 0x80000000;
      iVar17 = 0x1f;
      do {
        if ((uVar9 & *(uint *)(iVar16 + 0x80)) != 0) {
          *(uint *)(iVar16 + 0x80) = ~(uVar9 << 1 | *(uint *)(iVar16 + 0x100));
          break;
        }
        iVar17 = iVar17 + -1;
        uVar9 = uVar9 | (int)uVar9 >> 1;
      } while (-1 < iVar17);
      iVar15 = iVar15 + 1;
      iVar16 = iVar16 + 4;
    } while (iVar15 < unaff_s3);
  }
  *(int *)(unaff_s6 + 0x48) = (int)((uint)*(ushort *)(in_t3 + 0x1f8) << 0x10) >> 0x1b;
  *(int *)(unaff_s6 + 0x4c) = (int)((uint)*(ushort *)(in_t3 + 0x1fa) << 0x10) >> 0x1b;
  *(int *)(unaff_s6 + 0x50) = (int)((uint)*(ushort *)(in_t3 + 0x1fc) << 0x10) >> 0x1b;
  uVar3 = *(ushort *)(in_t3 + 0x1fe);
  iVar16 = 0;
  *(int *)(unaff_s6 + 0x58) = unaff_s4;
  *(int *)(unaff_s6 + 0x5c) = unaff_s3;
  *(int *)(unaff_s6 + 0x54) = (int)((uint)uVar3 << 0x10) >> 0x1b;
  if (0 < unaff_s3) {
    do {
      puVar2 = (undefined4 *)(in_t3 + 0x80);
      in_t3 = in_t3 + 4;
      iVar16 = iVar16 + 1;
      *(undefined4 *)(unaff_s6 + 0x60) = *puVar2;
      unaff_s6 = unaff_s6 + 4;
    } while (iVar16 < unaff_s3);
  }
  return;
}



/* 80061534 */
/* upstream candidate. loop */


void resident_terrain_outline_place_80061534(int *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  
  iVar5 = 0;
  uVar8 = *param_1 + 0x8000 + iGp000004f4;
  uVar6 = param_1[2] + 0x8000 + iGp000004f8;
  uVar9 = uVar8 & 0x7ff;
  uVar7 = uVar6 & 0x7ff;
  param_1[0xf] = ((int)uVar6 >> 0xb) + 0x80;
  param_1[0xe] = ((int)uVar8 >> 0xb) + 0x80;
  param_1[0x10] = uVar9 - 0x400;
  param_1[0x11] = uVar7 - 0x400;
  piVar4 = param_1;
  if (0 < param_1[6]) {
    do {
      iVar3 = (int)*(short *)(piVar4 + 7) + uVar9;
      iVar1 = (int)*(short *)((int)piVar4 + 0x1e) + uVar7;
      if (iVar3 < -0x8000) {
        iVar2 = -0x8000;
      }
      else {
        iVar2 = 0x77ff;
        if (iVar3 < 0x7800) {
          iVar2 = iVar3;
        }
      }
      if (iVar1 < -0x8000) {
        iVar3 = -0x8000;
      }
      else {
        iVar3 = 0x77ff;
        if (iVar1 < 0x7800) {
          iVar3 = iVar1;
        }
      }
      *(short *)(piVar4 + 7) = (short)iVar2;
      *(short *)((int)piVar4 + 0x1e) = (short)iVar3;
      iVar5 = iVar5 + 1;
      piVar4 = piVar4 + 1;
    } while (iVar5 < param_1[6]);
  }
  return;
}



/* 80061614 */
/* upstream candidate. loop */


void resident_terrain_outline_80061614(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  resident_terrain_outline_build_8005f90c(param_3,param_1,param_2);
  iVar3 = 0;
  iVar1 = param_4;
  iVar2 = param_4;
  if (0 < *(int *)(param_4 + 0x18)) {
    do {
      *(undefined2 *)(iVar1 + 0xe0) = *(undefined2 *)(iVar2 + 0x1c);
      iVar3 = iVar3 + 1;
      *(short *)(iVar1 + 0xe2) = -*(short *)(param_4 + 4);
      *(undefined2 *)(iVar1 + 0xe4) = *(undefined2 *)(iVar2 + 0x1e);
      iVar1 = iVar1 + 8;
      iVar2 = iVar2 + 4;
    } while (iVar3 < *(int *)(param_4 + 0x18));
  }
  resident_terrain_outline_place_80061534(param_4);
  resident_terrain_outline_grid_80060cb8(param_4);
  return;
}



/* 800616b0 */
/* upstream candidate. loop / invokes gte_ldTRX, gte_ldTRY, gte_ldTRZ, gte_ldVXY0, gte_ldVXY1, gte_ldVXY2, gte_ldVZ0, gte_ldVZ1, gte_ldVZ2, gte_ldv0, gte_rt, gte_rtpt, gte_stIR0, gte_stMAC1, gte_stMAC2, gte_stMAC3, gte_stSXY1, gte_stSXY2, gte_stSZ1, gte_stSZ2, gte_stSZ3, gte_stsxy0 */


long * resident_terrain_project_model_800616b0(int *param_1,SVECTOR *param_2,int param_3)

{
  undefined4 uVar1;
  int iVar2;
  long *r0;
  undefined4 uVar3;
  int iVar4;
  long *plVar5;
  
  gte_ldv0(param_2);
  gte_rt();
  iVar4 = *param_1;
  param_1 = param_1 + 1;
  uVar1 = gte_stMAC1();
  uVar3 = gte_stMAC2();
  gte_ldTRX(uVar1);
  iVar2 = gte_stMAC3();
  gte_ldTRY(uVar3);
  gte_ldTRZ(iVar2);
  r0 = (long *)0x0;
  plVar5 = (long *)(param_3 + -0x30);
  if (iVar2 < 0x7001) {
    do {
      gte_ldVXY0(param_1);
      gte_ldVXY1(param_1 + 1);
      gte_ldVXY2(param_1 + 2);
      gte_ldVZ2(param_1 + 4);
      gte_ldVZ0(param_1[3]);
      gte_ldVZ1(param_1[3] >> 0x10);
      gte_rtpt();
      param_1 = param_1 + 5;
      iVar4 = iVar4 + -3;
      r0 = plVar5 + 0xc;
      gte_stsxy0(r0);
      gte_stSZ1();
      gte_stIR0();
      gte_stSXY1();
      gte_stSZ2();
      gte_stIR0();
      gte_stSXY2();
      gte_stSZ3();
      gte_stIR0();
      plVar5 = r0;
    } while (0 < iVar4);
  }
  return r0;
}



/* 80061768 */
/* upstream candidate. loop / invokes copFunction, gte_SetTransVector, gte_ldTRX, gte_ldTRY, gte_ldTRZ, gte_ldVXY0, gte_ldVXY1, gte_ldVXY2, gte_ldVZ0, gte_ldVZ1, gte_ldVZ2, gte_ldfcdir, gte_ldv0, gte_rtps, gte_rtpt_b, gte_stIR0, gte_stMAC1, gte_stMAC2, gte_stMAC3, gte_stSXY1, gte_stSXY2, gte_stSZ1, gte_stSZ2, gte_stSZ3, gte_stsxy0 */


void resident_terrain_draw_tiles_80061768(SVECTOR *param_1,int param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int *piVar5;
  int *piVar6;
  uint uVar7;
  int *piVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  undefined4 *puVar13;
  long *r0;
  undefined4 uVar14;
  uint uVar15;
  uint uVar16;
  int iVar17;
  
  gte_ldfcdir(0x830,0x830,0x830);
  while (uVar15._0_2_ = param_1[1].vx, uVar15._2_2_ = param_1[1].vy, (~uVar15 & 0x200000) != 0) {
    iVar17 = *(int *)((uVar15 & 0x1ff) * 4 + param_2);
    uVar16 = uVar15;
    gte_SetTransVector((VECTOR *)(param_3 + 0x14));
    gte_ldv0(param_1);
    if ((uVar15 & 0x400000) != 0) {
      uVar3 = *(undefined4 *)(param_3 + 0x10);
      *(undefined4 *)(param_3 + 0x10) = *(undefined4 *)(param_3 + 0xc);
      *(undefined4 *)(param_3 + 0xc) = uVar3;
    }
    copFunction(2,0x480012);
    r0 = (long *)(param_3 + -0x10);
    puVar13 = (undefined4 *)(param_3 + 0x20);
    uVar15 = uVar15 >> 0x10 & 0x1f;
    piVar6 = *(int **)(iVar17 + 4);
    uVar14 = *(undefined4 *)(param_3 + 0x50);
    piVar8 = piVar6 + 1;
    iVar12 = *piVar6;
    uVar3 = gte_stMAC1();
    uVar4 = gte_stMAC2();
    gte_ldTRX(uVar3);
    iVar1 = gte_stMAC3();
    gte_ldTRY(uVar4);
    gte_ldTRZ(iVar1);
    if (iVar1 < 0x7001) {
      iVar11 = piVar6[1];
      iVar10 = piVar6[2];
      iVar9 = piVar6[3];
      uVar2 = piVar6[4];
      iVar1 = piVar6[5];
      uVar7 = uVar2 >> 0x10;
      piVar6 = piVar6 + 5;
      do {
        gte_ldVXY0(iVar11);
        gte_ldVXY1(iVar10);
        gte_ldVXY2(iVar9);
        gte_ldVZ0(uVar2);
        gte_ldVZ1(uVar7);
        gte_ldVZ2(iVar1);
        piVar5 = piVar6 + 5;
        piVar8 = piVar8 + 5;
        gte_rtpt_b();
        iVar12 = iVar12 + -3;
        r0 = r0 + 0xc;
        iVar11 = *piVar8;
        iVar10 = piVar6[2];
        iVar9 = piVar6[3];
        uVar2 = piVar6[4];
        iVar1 = *piVar5;
        uVar7 = uVar2 >> 0x10;
        gte_stsxy0(r0);
        gte_stSZ1();
        gte_stIR0();
        gte_stSXY1();
        gte_stSZ2();
        gte_stIR0();
        gte_stSXY2();
        gte_stSZ3();
        gte_stIR0();
        piVar6 = piVar5;
      } while (0 < iVar12);
      uVar16 = uVar16 ^ uVar16 & uVar16 << 0x10;
      if ((uVar16 & 0x8000000) != 0) {
        puVar13[8] = uVar14;
      }
      if ((uVar16 & 0x2000000) != 0) {
        *puVar13 = *(undefined4 *)(uVar15 * 4 + *(int *)(param_3 + 0xc) + -4);
      }
      if ((uVar16 & 0x4000000) != 0) {
        puVar13[4] = *(undefined4 *)(uVar15 * 4 + *(int *)(param_3 + 0xc));
      }
      *(undefined4 *)(uVar15 * 4 + *(int *)(param_3 + 0x10)) = puVar13[0xc];
      *(int *)(param_3 + 0x230) = *(int *)(iVar17 + 4) + 4;
      *(undefined4 *)(param_3 + 8) = *(undefined4 *)(iVar17 + 0x10);
      resident_terrain_gouraud_polygons_80061c3c(param_3);
      *(undefined4 *)(param_3 + 8) = *(undefined4 *)(iVar17 + 0xc);
      resident_terrain_flat_polygons_800619e0(param_3);
    }
    else {
      gte_ldVXY0(piVar6 + 6);
      gte_ldVZ0(piVar6 + 9);
      gte_rtps();
      gte_stSXY2();
      *(undefined4 *)(uVar15 * 4 + *(int *)(param_3 + 0x10)) = *(undefined4 *)(param_3 + 0x50);
    }
    param_1 = (SVECTOR *)&param_1[1].vz;
  }
  return;
}



/* 800619e0 */
/* upstream candidate. loop / invokes gte_dpcs_b, gte_ldIR0, gte_ldRGB, gte_ldSXY0, gte_ldSXY1, gte_ldSXY2, gte_nclip_b, gte_stMAC0, gte_stRGB2, gte_stSXY0, gte_stSXY1, gte_stSXY2 */


void resident_terrain_flat_polygons_800619e0(int *param_1)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint *puVar5;
  uint uVar6;
  uint uVar7;
  uint *puVar8;
  uint *puVar9;
  uint *puVar10;
  int iVar11;
  uint uVar12;
  int iVar13;
  
  iVar11 = 0;
  puVar1 = (uint *)param_1[2];
  puVar8 = (uint *)param_1[1];
  iVar13 = *param_1;
  uVar12 = *puVar1;
  puVar10 = puVar1 + 1;
  if (0 < (int)uVar12) {
    do {
      uVar6 = puVar1[5];
      puVar9 = (uint *)(param_1 + (uVar6 & 0xff) * 4 + 8);
      gte_ldSXY1(param_1 + (uVar6 >> 8 & 0xff) * 4 + 8);
      gte_ldSXY2(param_1 + (uVar6 >> 0x10 & 0xff) * 4 + 8);
      gte_ldSXY0(*puVar9);
      gte_nclip_b();
      uVar7 = (param_1 + (uVar6 >> 8 & 0xff) * 4 + 8)[1];
      if ((int)uVar7 < (int)puVar9[1]) {
        uVar7 = puVar9[1];
      }
      uVar4 = (param_1 + (uVar6 >> 0x18) * 4 + 8)[1];
      uVar3 = (param_1 + (uVar6 >> 0x10 & 0xff) * 4 + 8)[1];
      if ((int)uVar4 < (int)uVar3) {
        uVar4 = uVar3;
      }
      if ((int)uVar4 < (int)uVar7) {
        uVar4 = uVar7;
      }
      iVar2 = gte_stMAC0();
      gte_ldSXY0(param_1[(uVar6 >> 0x18) * 4 + 8]);
      if (iVar2 < 1) {
        gte_nclip_b();
        iVar2 = gte_stMAC0();
        if (iVar2 < 0) goto LAB_80061b00;
      }
      else {
LAB_80061b00:
        iVar2 = (int)uVar4 >> 3;
        if (uVar4 - 0x79 < 0x777f) {
          if (iVar2 < 0x38f) {
            param_1[0x99] = iVar2;
            param_1[0x8d] = *puVar10;
            uVar7 = puVar1[4];
            param_1[0x8f] = puVar1[3];
            param_1[0x90] = uVar7;
            uVar7 = puVar1[6];
            uVar6 = puVar1[7];
            param_1[0x94] = puVar1[8];
            param_1[0x92] = uVar7;
            param_1[0x93] = uVar6;
            uVar7 = puVar1[9] & 0xffffff | 0x3c000000;
            param_1[0x95] = uVar7;
            param_1[0x96] = uVar7;
            param_1[0x97] = uVar7;
            param_1[0x98] = uVar7;
            param_1[1] = (int)puVar8;
            puVar8 = (uint *)resident_terrain_polygon_patch_8006258c(param_1 + 0x8d,param_1);
          }
          else {
            gte_ldIR0(puVar9 + 2);
            gte_ldRGB(puVar10 + 8);
            puVar5 = (uint *)(iVar13 + iVar2 * 4);
            puVar8[2] = *puVar9;
            *puVar8 = *puVar5 | 0x9000000;
            *puVar5 = (uint)puVar8 & 0xffffff;
            gte_dpcs_b();
            uVar6 = puVar1[8];
            uVar4 = puVar1[6];
            uVar7 = puVar1[7];
            puVar8[7] = uVar6;
            puVar8[3] = uVar4;
            puVar8[5] = uVar7;
            puVar8[9] = uVar6 >> 0x10;
            gte_stRGB2();
            gte_stSXY1();
            gte_stSXY2();
            gte_stSXY0();
            puVar8 = puVar8 + 10;
          }
        }
      }
      iVar11 = iVar11 + 1;
      puVar10 = puVar10 + 9;
      puVar1 = puVar1 + 9;
    } while (iVar11 < (int)uVar12);
  }
  param_1[1] = (int)puVar8;
  return;
}



/* 80061c3c */
/* upstream candidate. loop / invokes gte_dpcs_b, gte_dpct_b, gte_ldIR0, gte_ldRGB, gte_ldRGB0, gte_ldRGB1, gte_ldRGB2, gte_ldSXY0, gte_ldSXY1, gte_ldSXY2, gte_nclip_b, gte_stMAC0, gte_stRGB0, gte_stRGB1, gte_stRGB2, gte_stSXY0, gte_stSXY1, gte_stSXY2 */


void resident_terrain_gouraud_polygons_80061c3c(int *param_1)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  uint *puVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint *puVar8;
  uint *puVar9;
  int *piVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  
  iVar11 = 0;
  piVar1 = (int *)param_1[2];
  puVar8 = (uint *)param_1[1];
  iVar13 = *param_1;
  iVar12 = *piVar1;
  piVar10 = piVar1 + 1;
  if (0 < iVar12) {
    puVar9 = (uint *)(piVar1 + 7);
    do {
      uVar5 = puVar9[-2];
      puVar4 = (uint *)(param_1 + (uVar5 & 0xff) * 4 + 8);
      gte_ldSXY1(param_1 + (uVar5 >> 8 & 0xff) * 4 + 8);
      gte_ldSXY2(param_1 + (uVar5 >> 0x10 & 0xff) * 4 + 8);
      gte_ldSXY0(*puVar4);
      iVar6 = param_1[(uVar5 >> 0x18) * 4 + 8];
      gte_nclip_b();
      uVar7 = (param_1 + (uVar5 >> 8 & 0xff) * 4 + 8)[1];
      if ((int)uVar7 < (int)puVar4[1]) {
        uVar7 = puVar4[1];
      }
      uVar3 = (param_1 + (uVar5 >> 0x18) * 4 + 8)[1];
      uVar5 = (param_1 + (uVar5 >> 0x10 & 0xff) * 4 + 8)[1];
      if ((int)uVar3 < (int)uVar5) {
        uVar3 = uVar5;
      }
      if ((int)uVar3 < (int)uVar7) {
        uVar3 = uVar7;
      }
      iVar2 = gte_stMAC0();
      gte_ldSXY0(iVar6);
      if (iVar2 < 1) {
        gte_nclip_b();
        iVar2 = gte_stMAC0();
        if (iVar2 < 0) goto LAB_80061d54;
      }
      else {
LAB_80061d54:
        iVar2 = (int)uVar3 >> 3;
        if (uVar3 - 0x79 < 0x777f) {
          if (iVar2 < 0x38f) {
            param_1[0x99] = iVar2;
            param_1[1] = (int)puVar8;
            puVar8 = (uint *)resident_terrain_polygon_patch_8006258c(piVar10,param_1,iVar6);
          }
          else {
            gte_ldIR0(puVar4 + 2);
            gte_ldRGB(piVar10 + 8);
            gte_ldRGB0(piVar10 + 9);
            gte_ldRGB1(piVar10 + 10);
            gte_ldRGB2(piVar10 + 0xb);
            puVar8[2] = *puVar4;
            gte_dpct_b();
            puVar4 = (uint *)(iVar13 + iVar2 * 4);
            *puVar8 = *puVar4 | 0xc000000;
            *puVar4 = (uint)puVar8 & 0xffffff;
            uVar5 = puVar9[1];
            uVar7 = *puVar9;
            gte_stRGB0();
            gte_stRGB1();
            gte_stRGB2();
            puVar8[3] = puVar9[-1];
            puVar8[6] = uVar7;
            gte_dpcs_b();
            puVar8[9] = uVar5;
            puVar8[0xc] = uVar5 >> 0x10;
            gte_stRGB2();
            gte_stSXY1();
            gte_stSXY2();
            gte_stSXY0();
            puVar8 = puVar8 + 0xd;
          }
        }
      }
      iVar11 = iVar11 + 1;
      puVar9 = puVar9 + 0xc;
      piVar10 = piVar10 + 0xc;
    } while (iVar11 < iVar12);
  }
  param_1[1] = (int)puVar8;
  return;
}



/* 80061e50 */
/* upstream candidate. Purpose unresolved */


void resident_vertex_midpoint_80061e50(undefined2 *param_1,short *param_2,short *param_3)

{
  *param_1 = (short)((int)*param_2 + (int)*param_3 >> 1);
  param_1[1] = (short)((int)param_2[1] + (int)param_3[1] >> 1);
  param_1[2] = (short)((int)param_2[2] + (int)param_3[2] >> 1);
  *(int *)(param_1 + 4) =
       (int)((*(uint *)(param_2 + 4) & 0xfefefeff) + (*(uint *)(param_3 + 4) & 0xfefefeff)) >> 1;
  param_1[3] = (short)((int)(((int)param_2[3] & 0xfefefeffU) + ((int)param_3[3] & 0xfefefeffU)) >> 1
                      );
  return;
}



/* 80061ed4 */
/* upstream candidate. invokes gte_ldv3, gte_rtpt_b, gte_stFLAG, gte_stsxy3_gt3 */


void resident_terrain_triangle_80061ed4(SVECTOR *param_1,SVECTOR *param_2,SVECTOR *param_3,int *param_4)

{
  undefined2 uVar1;
  undefined2 uVar2;
  short sVar3;
  int iVar4;
  u_long uVar5;
  int iVar6;
  u_long *r0;
  
  gte_ldv3(param_1,param_2,param_3);
  r0 = (u_long *)param_4[1];
  gte_rtpt_b();
  uVar5 = *(u_long *)(param_2 + 1);
  r0[1] = *(u_long *)(param_1 + 1);
  r0[4] = uVar5;
  uVar5 = *(u_long *)(param_3 + 1);
  *(short *)(r0 + 9) = param_3->pad;
  r0[7] = uVar5;
  sVar3 = param_2->pad;
  *(short *)(r0 + 3) = param_1->pad;
  *(short *)(r0 + 6) = sVar3;
  uVar1 = *(undefined2 *)((int)param_4 + 0x26a);
  uVar2 = *(undefined2 *)(param_4 + 0x9a);
                    /* Probable PsyQ macro: setPolyGT3() */
  *(undefined *)((int)r0 + 7) = 0x34;
  *(undefined2 *)((int)r0 + 0xe) = uVar1;
  *(undefined2 *)((int)r0 + 0x1a) = uVar2;
  iVar6 = param_4[0x99];
  iVar4 = gte_stFLAG();
  if (-1 < iVar4) {
    param_4[1] = param_4[1] + 0x28;
    *r0 = *(uint *)(iVar6 * 4 + *param_4) | 0x9000000;
    *(uint *)(iVar6 * 4 + *param_4) = (uint)r0 & 0xffffff;
    gte_stsxy3_gt3(r0);
  }
  return;
}



/* 80061fa8 */
/* upstream candidate. loop / invokes gte_ldSXYP, gte_ldv3c_vertc, gte_nclip_b, gte_rtpt_b, gte_stMAC0, gte_stSZ1, gte_stSZ2, gte_stSZ3, gte_stsxy3c */


undefined4 resident_terrain_patch_80061fa8(VERTC *param_1,int *param_2,int param_3,uint param_4)

{
  short sVar1;
  short sVar2;
  short sVar3;
  ushort uVar4;
  ushort uVar5;
  u_char uVar6;
  u_char uVar7;
  undefined uVar8;
  undefined4 uVar9;
  CVECTOR CVar10;
  CVECTOR CVar11;
  int iVar12;
  int iVar13;
  VERTC *pVVar14;
  undefined2 uVar18;
  uint uVar15;
  int iVar16;
  VERTC *pVVar17;
  uint uVar19;
  uint uVar20;
  undefined2 uVar21;
  uint *puVar22;
  undefined2 uVar23;
  undefined2 uVar24;
  CVECTOR CVar25;
  CVECTOR CVar26;
  CVECTOR CVar27;
  VERTC *pVVar28;
  VERTC *pVVar29;
  VERTC *pVVar30;
  
  gte_ldv3c_vertc(param_1);
  uVar19 = 0;
  pVVar28 = param_1 + 6;
  gte_rtpt_b();
  puVar22 = (uint *)param_2[1];
  iVar12 = param_2[0x99];
  *(undefined2 *)((int)puVar22 + 0x1a) = *(undefined2 *)(param_2 + 0x9a);
  *(undefined2 *)((int)puVar22 + 0xe) = *(undefined2 *)((int)param_2 + 0x26a);
  gte_stsxy3c((long *)(param_1 + 4));
  uVar20 = uVar19;
  pVVar14 = param_1;
  do {
    uVar15 = 0;
    if (pVVar14[4].vx < -0xa0) {
      uVar20 = uVar20 | 1 << (uVar19 & 0x1f);
    }
    else if (pVVar14[4].vx < 0xa1) {
      uVar15 = 1;
    }
    else {
      uVar20 = uVar20 | 0x10 << (uVar19 & 0x1f);
    }
    if (pVVar14[4].vy < -0x78) {
      uVar20 = uVar20 | 0x100 << (uVar19 & 0x1f);
    }
    else if (pVVar14[4].vy < 0x79) {
      uVar15 = uVar15 + 1;
    }
    else {
      uVar20 = uVar20 | 0x1000 << (uVar19 & 0x1f);
    }
    uVar19 = uVar19 + 1;
    if (1 < uVar15) goto LAB_8006210c;
    pVVar14 = (VERTC *)&pVVar14->vz;
  } while ((int)uVar19 < 4);
  if ((((uVar20 & 0xf) == 0xf) || (((int)uVar20 >> 4 & 0xfU) == 0xf)) ||
     (((int)uVar20 >> 8 & 0xfU) == 0xf)) {
    uVar9 = 0;
  }
  else {
    uVar9 = 0;
    if (((int)uVar20 >> 0xc & 0xfU) != 0xf) {
LAB_8006210c:
      uVar9 = gte_stSZ1();
      param_1[5].vz = (short)uVar9;
      uVar9 = gte_stSZ2();
      param_1[5].tu = (char)(short)uVar9;
      param_1[5].tv = (char)((ushort)(short)uVar9 >> 8);
      uVar9 = gte_stSZ3();
      param_1[5].col.r = (char)(short)uVar9;
      param_1[5].col.g = (char)((ushort)(short)uVar9 >> 8);
      gte_nclip_b();
      sVar1._0_1_ = param_1[5].tu;
      sVar1._1_1_ = param_1[5].tv;
      uVar4._0_1_ = param_1[5].tu;
      uVar4._1_1_ = param_1[5].tv;
      if (sVar1 < param_1[5].vz) {
        uVar4 = param_1[5].vz;
      }
      sVar2._0_1_ = param_1[5].col.b;
      sVar2._1_1_ = param_1[5].col.cd;
      sVar3._0_1_ = param_1[5].col.r;
      sVar3._1_1_ = param_1[5].col.g;
      uVar5._0_1_ = param_1[5].col.r;
      uVar5._1_1_ = param_1[5].col.g;
      uVar20 = (int)sVar2;
      if ((int)sVar2 < (int)sVar3) {
        uVar20 = (uint)uVar5;
      }
      uVar5 = (ushort)uVar20;
      if ((int)(uVar20 << 0x10) < (int)((uint)uVar4 << 0x10)) {
        uVar5 = uVar4;
      }
      uVar9 = 0;
      if (0x1e < (short)uVar5) {
        iVar16 = gte_stMAC0();
        gte_ldSXYP(param_1 + 5);
        if (iVar16 < 0) {
          iVar16 = -iVar16;
        }
        gte_nclip_b();
        iVar13 = gte_stMAC0();
        if (iVar13 < 0) {
          iVar13 = -iVar13;
        }
        iVar16 = iVar16 + iVar13;
        if ((iVar16 < 0x13fff) && (3 < param_3)) {
          param_3 = 3;
        }
        if ((iVar16 < 0x703f) && (2 < param_3)) {
          param_3 = 2;
        }
        if ((iVar16 < 0x307f) && (1 < param_3)) {
          param_3 = 1;
        }
        if ((iVar16 < 0x14ff) && (0 < param_3)) {
          param_3 = 0;
        }
        param_3 = param_3 + -1;
        if (param_3 < 0) {
          if ((param_4 & 1) == 0) {
            CVar27 = param_1[1].col;
            CVar26 = param_1[2].col;
            CVar25 = param_1[3].col;
            uVar24._0_1_ = param_1->tu;
            uVar24._1_1_ = param_1->tv;
            uVar23._0_1_ = param_1[1].tu;
            uVar23._1_1_ = param_1[1].tv;
            uVar21._0_1_ = param_1[2].tu;
            uVar21._1_1_ = param_1[2].tv;
            uVar18._0_1_ = param_1[3].tu;
            uVar18._1_1_ = param_1[3].tv;
            uVar19._0_2_ = param_1[4].vx;
            uVar19._2_2_ = param_1[4].vy;
            uVar20._0_2_ = param_1[4].vz;
            uVar20._2_1_ = param_1[4].tu;
            uVar20._3_1_ = param_1[4].tv;
            CVar11 = param_1[4].col;
            CVar10 = *(CVECTOR *)(param_1 + 5);
            *(CVECTOR *)(puVar22 + 1) = param_1->col;
          }
          else {
            CVar27 = param_1[3].col;
            CVar26 = param_1->col;
            CVar25 = param_1[2].col;
            uVar24._0_1_ = param_1[1].tu;
            uVar24._1_1_ = param_1[1].tv;
            uVar23._0_1_ = param_1[3].tu;
            uVar23._1_1_ = param_1[3].tv;
            uVar21._0_1_ = param_1->tu;
            uVar21._1_1_ = param_1->tv;
            uVar18._0_1_ = param_1[2].tu;
            uVar18._1_1_ = param_1[2].tv;
            uVar19._0_2_ = param_1[4].vz;
            uVar19._2_1_ = param_1[4].tu;
            uVar19._3_1_ = param_1[4].tv;
            uVar20._0_2_ = param_1[5].vx;
            uVar20._2_2_ = param_1[5].vy;
            CVar11 = *(CVECTOR *)(param_1 + 4);
            CVar10 = param_1[4].col;
            *(CVECTOR *)(puVar22 + 1) = param_1[1].col;
          }
          *(CVECTOR *)(puVar22 + 4) = CVar27;
          *(CVECTOR *)(puVar22 + 7) = CVar26;
          *(CVECTOR *)(puVar22 + 10) = CVar25;
          *(undefined2 *)(puVar22 + 3) = uVar24;
          *(undefined2 *)(puVar22 + 6) = uVar23;
          *(undefined2 *)(puVar22 + 9) = uVar21;
          *(undefined2 *)(puVar22 + 0xc) = uVar18;
          puVar22[2] = uVar19;
          puVar22[5] = uVar20;
          *(CVECTOR *)(puVar22 + 8) = CVar11;
          *(CVECTOR *)(puVar22 + 0xb) = CVar10;
          *puVar22 = *(uint *)(iVar12 * 4 + *param_2) | 0xc000000;
          *(uint *)(iVar12 * 4 + *param_2) = (uint)puVar22 & 0xffffff;
          uVar9 = 1;
          param_2[1] = param_2[1] + 0x34;
        }
        else {
          if ((param_4 & 1) == 0) {
            pVVar14 = param_1 + 1;
            pVVar17 = param_1 + 2;
          }
          else {
            pVVar17 = param_1 + 3;
            pVVar14 = param_1;
          }
          pVVar30 = param_1 + 2;
          resident_vertex_midpoint_80061e50(pVVar28,pVVar14,pVVar17);
          resident_vertex_midpoint_80061e50(pVVar28 + 1,param_1,pVVar30);
          pVVar14 = pVVar28 + 2;
          pVVar17 = param_1 + 1;
          resident_vertex_midpoint_80061e50(pVVar14,param_1,pVVar17);
          sVar1 = param_1->vy;
          pVVar28[3].vx = param_1->vx;
          pVVar28[3].vy = sVar1;
          uVar6 = param_1->tu;
          uVar7 = param_1->tv;
          pVVar28[3].vz = param_1->vz;
          pVVar28[3].tu = uVar6;
          pVVar28[3].tv = uVar7;
          pVVar28[3].col = param_1->col;
          sVar1 = param_1[4].vy;
          pVVar28[5].vx = param_1[4].vx;
          pVVar28[5].vy = sVar1;
          uVar8 = *(undefined *)((int)&param_1[5].vz + 1);
          pVVar28[5].col.b = *(undefined *)&param_1[5].vz;
          pVVar28[5].col.cd = uVar8;
          iVar12 = resident_terrain_patch_80061fa8(pVVar28,param_2,param_3,param_4 + 2);
          if (iVar12 != 0) {
            resident_terrain_triangle_80061ed4(param_1,pVVar17,pVVar14,param_2);
          }
          pVVar29 = param_1 + 3;
          sVar1 = pVVar28[2].vy;
          sVar2 = pVVar28[2].vz;
          uVar6 = pVVar28[2].tu;
          uVar7 = pVVar28[2].tv;
          CVar10 = pVVar28[2].col;
          pVVar28[1].vx = pVVar28[2].vx;
          pVVar28[1].vy = sVar1;
          pVVar28[1].vz = sVar2;
          pVVar28[1].tu = uVar6;
          pVVar28[1].tv = uVar7;
          pVVar28[1].col = CVar10;
          resident_vertex_midpoint_80061e50(pVVar14,pVVar17,pVVar29);
          sVar1 = param_1[1].vy;
          pVVar28[3].vx = param_1[1].vx;
          pVVar28[3].vy = sVar1;
          uVar6 = param_1[1].tu;
          uVar7 = param_1[1].tv;
          pVVar28[3].vz = param_1[1].vz;
          pVVar28[3].tu = uVar6;
          pVVar28[3].tv = uVar7;
          pVVar28[3].col = param_1[1].col;
          uVar9._0_2_ = param_1[4].vz;
          uVar9._2_1_ = param_1[4].tu;
          uVar9._3_1_ = param_1[4].tv;
          pVVar28[5].vx = (short)uVar9;
          pVVar28[5].vy = (short)((uint)uVar9 >> 0x10);
          uVar6 = param_1[5].tv;
          pVVar28[5].col.b = param_1[5].tu;
          pVVar28[5].col.cd = uVar6;
          iVar12 = resident_terrain_patch_80061fa8(pVVar28,param_2,param_3,param_4 + 3);
          if (iVar12 != 0) {
            resident_terrain_triangle_80061ed4(pVVar17,pVVar29,pVVar14,param_2);
          }
          sVar1 = pVVar28[2].vy;
          sVar2 = pVVar28[2].vz;
          uVar6 = pVVar28[2].tu;
          uVar7 = pVVar28[2].tv;
          CVar10 = pVVar28[2].col;
          pVVar28[1].vx = pVVar28[2].vx;
          pVVar28[1].vy = sVar1;
          pVVar28[1].vz = sVar2;
          pVVar28[1].tu = uVar6;
          pVVar28[1].tv = uVar7;
          pVVar28[1].col = CVar10;
          resident_vertex_midpoint_80061e50(pVVar14,pVVar30,pVVar29);
          sVar1 = param_1[3].vy;
          pVVar28[3].vx = param_1[3].vx;
          pVVar28[3].vy = sVar1;
          uVar6 = param_1[3].tu;
          uVar7 = param_1[3].tv;
          pVVar28[3].vz = param_1[3].vz;
          pVVar28[3].tu = uVar6;
          pVVar28[3].tv = uVar7;
          pVVar28[3].col = param_1[3].col;
          sVar1 = param_1[5].vy;
          pVVar28[5].vx = param_1[5].vx;
          pVVar28[5].vy = sVar1;
          uVar6 = param_1[5].col.cd;
          pVVar28[5].col.b = param_1[5].col.b;
          pVVar28[5].col.cd = uVar6;
          iVar12 = resident_terrain_patch_80061fa8(pVVar28,param_2,param_3,param_4);
          if (iVar12 != 0) {
            resident_terrain_triangle_80061ed4(pVVar29,pVVar30,pVVar14,param_2);
          }
          sVar1 = pVVar28[2].vy;
          sVar2 = pVVar28[2].vz;
          uVar6 = pVVar28[2].tu;
          uVar7 = pVVar28[2].tv;
          CVar10 = pVVar28[2].col;
          pVVar28[1].vx = pVVar28[2].vx;
          pVVar28[1].vy = sVar1;
          pVVar28[1].vz = sVar2;
          pVVar28[1].tu = uVar6;
          pVVar28[1].tv = uVar7;
          pVVar28[1].col = CVar10;
          resident_vertex_midpoint_80061e50(pVVar14,param_1,pVVar30);
          sVar1 = param_1[2].vy;
          pVVar28[3].vx = param_1[2].vx;
          pVVar28[3].vy = sVar1;
          uVar6 = param_1[2].tu;
          uVar7 = param_1[2].tv;
          pVVar28[3].vz = param_1[2].vz;
          pVVar28[3].tu = uVar6;
          pVVar28[3].tv = uVar7;
          pVVar28[3].col = param_1[2].col;
          *(CVECTOR *)(pVVar28 + 5) = param_1[4].col;
          uVar6 = param_1[5].col.g;
          pVVar28[5].col.b = param_1[5].col.r;
          pVVar28[5].col.cd = uVar6;
          iVar12 = resident_terrain_patch_80061fa8(pVVar28,param_2,param_3,param_4 + 1);
          if (iVar12 != 0) {
            resident_terrain_triangle_80061ed4(pVVar30,param_1,pVVar14,param_2);
          }
          uVar9 = 1;
        }
      }
    }
  }
  return uVar9;
}



/* 8006258c */
/* upstream candidate. invokes gte_dpcs_b, gte_dpct_b, gte_ldRGB, gte_ldRGB0, gte_ldRGB1, gte_ldRGB2, gte_ldVXY0, gte_ldVZ0, gte_rtps_b, gte_stRGB0, gte_stRGB1, gte_stRGB2, gte_stSZ3, gte_stsxy */


undefined4 resident_terrain_polygon_patch_8006258c(int param_1,int param_2)

{
  ushort uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  int iVar4;
  undefined4 uVar5;
  uint uVar6;
  
  *(undefined2 *)(param_2 + 0x268) = *(undefined2 *)(param_1 + 0x1a);
  *(undefined2 *)(param_2 + 0x26a) = *(undefined2 *)(param_1 + 0x16);
  gte_ldRGB(param_1 + 0x20);
  gte_ldRGB0(param_1 + 0x24);
  gte_ldRGB1(param_1 + 0x28);
  gte_ldRGB2(param_1 + 0x2c);
  uVar6 = *(uint *)(param_1 + 0xc);
  iVar4 = *(int *)(param_2 + 0x230);
  uVar5 = *(undefined4 *)(iVar4 + (uVar6 & 0xff));
  *(undefined2 *)(param_2 + 0x28c) = *(undefined2 *)(iVar4 + (uVar6 >> 8 & 0xff));
  *(undefined4 *)(param_2 + 0x288) = uVar5;
  uVar5 = *(undefined4 *)(iVar4 + (uVar6 >> 0x10 & 0xff));
  uVar1 = *(ushort *)(iVar4 + (uVar6 >> 0x18));
  uVar6 = *(uint *)(param_1 + 8);
  gte_ldVXY0(uVar5);
  gte_ldVZ0((uint)uVar1);
  *(undefined4 *)(param_2 + 0x294) = uVar5;
  *(ushort *)(param_2 + 0x298) = uVar1;
  gte_rtps_b();
  uVar2 = *(undefined2 *)(iVar4 + (uVar6 >> 8 & 0xff));
  *(undefined4 *)(param_2 + 0x270) = *(undefined4 *)(iVar4 + (uVar6 & 0xff));
  *(undefined2 *)(param_2 + 0x274) = uVar2;
  gte_dpct_b();
  uVar2 = *(undefined2 *)(iVar4 + (uVar6 >> 0x18));
  gte_stRGB0();
  gte_stRGB1();
  gte_stRGB2();
  *(undefined4 *)(param_2 + 0x27c) = *(undefined4 *)(iVar4 + (uVar6 >> 0x10 & 0xff));
  *(undefined2 *)(param_2 + 0x280) = uVar2;
  gte_dpcs_b();
  uVar5 = *(undefined4 *)(param_1 + 0x1c);
  uVar2 = *(undefined2 *)(param_1 + 0x14);
  uVar3 = *(undefined2 *)(param_1 + 0x18);
  *(short *)(param_2 + 0x28e) = (short)uVar5;
  *(undefined2 *)(param_2 + 0x276) = uVar2;
  *(undefined2 *)(param_2 + 0x282) = uVar3;
  *(short *)(param_2 + 0x29a) = (short)((uint)uVar5 >> 0x10);
  gte_stRGB2();
  gte_stsxy((long *)(param_2 + 0x2ac));
  uVar5 = gte_stSZ3();
  *(short *)(param_2 + 0x2b6) = (short)uVar5;
  resident_terrain_patch_80061fa8();
  return *(undefined4 *)(param_2 + 4);
}



/* 800626e0 */
/* upstream candidate. loop / invokes gte_ldVXY0, gte_ldVXY1, gte_ldVXY2, gte_ldVZ0, gte_ldVZ1, gte_ldVZ2, gte_ldfcdir, gte_ldtr, gte_rtpt_b, gte_stIR0, gte_stSXY1, gte_stSXY2, gte_stSZ1, gte_stSZ2, gte_stSZ3, gte_stsxy0 */


void resident_terrain_models_800626e0(int param_1,int param_2)

{
  int *piVar1;
  uint uVar2;
  int *piVar3;
  int *piVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  long *r0;
  int iVar11;
  int *piVar12;
  
  gte_ldfcdir(0x830,0x830,0x830);
  piVar12 = (int *)(param_1 + 0x10);
  iVar11 = *(int *)(param_1 + 0x10);
  while (iVar11 != 0) {
    gte_ldtr((int)*(short *)(piVar12 + -2),(int)*(short *)((int)piVar12 + -6),
             (int)*(short *)(piVar12 + -1));
    piVar1 = *(int **)(iVar11 + 4);
    r0 = (long *)(param_2 + -0x10);
    piVar4 = piVar1 + 1;
    iVar10 = *piVar1;
    iVar9 = piVar1[1];
    iVar8 = piVar1[2];
    iVar7 = piVar1[3];
    uVar2 = piVar1[4];
    iVar6 = piVar1[5];
    uVar5 = uVar2 >> 0x10;
    piVar1 = piVar1 + 5;
    do {
      gte_ldVXY0(iVar9);
      gte_ldVXY1(iVar8);
      gte_ldVXY2(iVar7);
      gte_ldVZ0(uVar2);
      gte_ldVZ1(uVar5);
      gte_ldVZ2(iVar6);
      piVar3 = piVar1 + 5;
      piVar4 = piVar4 + 5;
      gte_rtpt_b();
      iVar10 = iVar10 + -3;
      r0 = r0 + 0xc;
      iVar9 = *piVar4;
      iVar8 = piVar1[2];
      iVar7 = piVar1[3];
      uVar2 = piVar1[4];
      iVar6 = *piVar3;
      uVar5 = uVar2 >> 0x10;
      gte_stsxy0(r0);
      gte_stSZ1();
      gte_stIR0();
      gte_stSXY1();
      gte_stSZ2();
      gte_stIR0();
      gte_stSXY2();
      gte_stSZ3();
      gte_stIR0();
      piVar1 = piVar3;
    } while (0 < iVar10);
    *(int *)(param_2 + 0x230) = *(int *)(iVar11 + 4) + 4;
    piVar12 = piVar12 + 5;
    *(undefined4 *)(param_2 + 8) = *(undefined4 *)(iVar11 + 0x10);
    resident_terrain_gouraud_polygons_80061c3c(param_2);
    *(undefined4 *)(param_2 + 8) = *(undefined4 *)(iVar11 + 0xc);
    resident_terrain_flat_polygons_800619e0(param_2);
    iVar11 = *piVar12;
  }
  return;
}



/* 80062828 */
/* upstream candidate. loop / invokes gte_ldVXY0, gte_ldVXY1, gte_ldVXY2, gte_ldVZ0, gte_ldVZ1, gte_ldVZ2, gte_rtpt, gte_stSZ1, gte_stSZ2, gte_stSZ3, gte_stsxy3c */


void resident_model_project_screens_80062828(int *param_1,int param_2)

{
  undefined4 uVar1;
  undefined2 *puVar2;
  int iVar3;
  long *r0;
  
  r0 = (long *)(param_2 + -0xc);
  puVar2 = (undefined2 *)(param_2 + 0x28e);
  iVar3 = *param_1;
  param_1 = param_1 + 1;
  do {
    gte_ldVXY0(param_1);
    gte_ldVXY1(param_1 + 1);
    gte_ldVXY2(param_1 + 2);
    gte_ldVZ2(param_1 + 4);
    gte_ldVZ0(param_1[3]);
    gte_ldVZ1(param_1[3] >> 0x10);
    gte_rtpt();
    param_1 = param_1 + 5;
    iVar3 = iVar3 + -3;
    r0 = r0 + 3;
    puVar2 = puVar2 + 3;
    gte_stsxy3c(r0);
    uVar1 = gte_stSZ1();
    *puVar2 = (short)uVar1;
    uVar1 = gte_stSZ2();
    puVar2[1] = (short)uVar1;
    uVar1 = gte_stSZ3();
    puVar2[2] = (short)uVar1;
  } while (0 < iVar3);
  return;
}



/* 800628bc */
/* upstream candidate. loop / visible returns param_3 / invokes gte_ldSXY0, gte_ldSXY1, gte_ldSXY2, gte_nclip_b, gte_stMAC0, gte_stSXY0, gte_stSXY1, gte_stSXY2 */


uint * resident_direct_flat_quads_800628bc(int *param_1,int param_2,uint *param_3,int param_4,uint param_5)

{
  int iVar1;
  uint *puVar2;
  uint *puVar3;
  uint uVar4;
  uint uVar5;
  uint *puVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  
  iVar10 = 0;
  iVar11 = *param_1;
  iVar9 = param_2 + 0x294;
  if (0 < iVar11) {
    puVar6 = (uint *)(param_1 + 6);
    puVar3 = param_3 + 9;
    do {
      uVar4 = puVar6[-4];
      uVar7 = uVar4 >> 8 & 0xff;
      uVar5 = *(uint *)((uVar4 & 0xff) * 4 + param_2);
      gte_ldSXY1(param_2 + uVar7 * 4);
      uVar8 = uVar4 >> 0x10 & 0xff;
      gte_ldSXY2(param_2 + uVar8 * 4);
      gte_ldSXY0(uVar5);
      gte_nclip_b();
      iVar1 = gte_stMAC0();
      gte_ldSXY0(*(undefined4 *)((uVar4 >> 0x18) * 4 + param_2));
      if (iVar1 < 1) {
        gte_nclip_b();
        iVar1 = gte_stMAC0();
        if (iVar1 < 0) goto LAB_8006295c;
      }
      else {
LAB_8006295c:
        iVar1 = ((int)*(short *)((uVar4 & 0xff) * 2 + iVar9) + (int)*(short *)(uVar7 * 2 + iVar9) +
                 (int)*(short *)(uVar8 * 2 + iVar9) + (int)*(short *)((uVar4 >> 0x18) * 2 + iVar9)
                >> 2) >> (param_5 & 0x1f);
        if (iVar1 - 0x10U < 0x77e8) {
          puVar2 = (uint *)((iVar1 >> 3) * 4 + param_4);
          *param_3 = *puVar2 | 0x9000000;
          *puVar2 = (uint)param_3 & 0xffffff;
          uVar4 = puVar6[-3];
          puVar3[-7] = uVar5;
          puVar3[-8] = uVar4;
          puVar3[-6] = puVar6[-2];
          gte_stSXY1();
          puVar3[-4] = puVar6[-1];
          gte_stSXY2();
          uVar4 = *puVar6;
          puVar3[-2] = uVar4;
          gte_stSXY0();
          *puVar3 = uVar4 >> 0x10;
          puVar3 = puVar3 + 10;
          param_3 = param_3 + 10;
        }
      }
      iVar10 = iVar10 + 1;
      puVar6 = puVar6 + 6;
    } while (iVar10 < iVar11);
  }
  return param_3;
}



/* 80062a38 */
/* upstream candidate. loop / visible returns param_3 / invokes gte_ldSXY0, gte_ldSXY1, gte_ldSXY2, gte_nclip_b, gte_stMAC0, gte_stSXY0, gte_stSXY1, gte_stSXY2 */


uint * resident_direct_gouraud_quads_80062a38(int *param_1,int param_2,uint *param_3,int param_4,uint param_5)

{
  int iVar1;
  uint *puVar2;
  uint *puVar3;
  uint uVar4;
  uint uVar5;
  uint *puVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  
  iVar10 = 0;
  iVar11 = *param_1;
  iVar9 = param_2 + 0x294;
  if (0 < iVar11) {
    puVar6 = (uint *)(param_1 + 6);
    puVar3 = param_3 + 0xc;
    do {
      uVar4 = puVar6[-4];
      uVar7 = uVar4 >> 8 & 0xff;
      uVar5 = *(uint *)((uVar4 & 0xff) * 4 + param_2);
      gte_ldSXY1(param_2 + uVar7 * 4);
      uVar8 = uVar4 >> 0x10 & 0xff;
      gte_ldSXY2(param_2 + uVar8 * 4);
      gte_ldSXY0(uVar5);
      gte_nclip_b();
      iVar1 = gte_stMAC0();
      gte_ldSXY0(*(undefined4 *)((uVar4 >> 0x18) * 4 + param_2));
      if (iVar1 < 1) {
        gte_nclip_b();
        iVar1 = gte_stMAC0();
        if (iVar1 < 0) goto LAB_80062ad8;
      }
      else {
LAB_80062ad8:
        iVar1 = ((int)*(short *)((uVar4 & 0xff) * 2 + iVar9) + (int)*(short *)(uVar7 * 2 + iVar9) +
                 (int)*(short *)(uVar8 * 2 + iVar9) + (int)*(short *)((uVar4 >> 0x18) * 2 + iVar9)
                >> 2) >> (param_5 & 0x1f);
        if (iVar1 - 0x1fU < 0x77d9) {
          puVar2 = (uint *)((iVar1 >> 3) * 4 + param_4);
          *param_3 = *puVar2 | 0xc000000;
          *puVar2 = (uint)param_3 & 0xffffff;
          uVar4 = puVar6[-3];
          puVar3[-10] = uVar5;
          puVar3[-0xb] = uVar4;
          puVar3[-9] = puVar6[1];
          puVar3[-8] = puVar6[-2];
          gte_stSXY1();
          puVar3[-6] = puVar6[2];
          puVar3[-5] = puVar6[-1];
          gte_stSXY2();
          uVar4 = puVar6[3];
          puVar3[-3] = uVar4;
          puVar3[-2] = *puVar6;
          gte_stSXY0();
          *puVar3 = uVar4 >> 0x10;
          puVar3 = puVar3 + 0xd;
          param_3 = param_3 + 0xd;
        }
      }
      iVar10 = iVar10 + 1;
      puVar6 = puVar6 + 9;
    } while (iVar10 < iVar11);
  }
  return param_3;
}



/* 80062bd4 */
/* upstream candidate. loop / invokes gte_SetRotMatrix, gte_SetTransMatrix, gte_ldVXY0, gte_ldVXY1, gte_ldVXY2, gte_ldVZ0, gte_ldVZ1, gte_ldVZ2, gte_rtpt_b, gte_stSZ1, gte_stSZ2, gte_stSZ3, gte_stsxy3c */


void resident_draw_submeshes_80062bd4(int param_1,int param_2)

{
  int iVar1;
  MATRIX *r0;
  int *piVar2;
  undefined4 uVar3;
  int *piVar4;
  int *piVar5;
  uint uVar6;
  undefined2 *puVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  long *r0_00;
  int *piVar13;
  
  iVar1 = *(int *)(param_1 + 8);
  if (-1 < iVar1) {
    piVar13 = (int *)(param_1 + 8);
    do {
      *(int *)(param_2 + 0xc) = iVar1;
      r0 = (MATRIX *)(param_1 + 0x14);
      gte_SetRotMatrix(r0);
      gte_SetTransMatrix(r0);
      if ((code *)piVar13[0xb] != (code *)0x0) {
        (*(code *)piVar13[0xb])(param_2);
      }
      r0_00 = (long *)(param_2 + 4);
      piVar2 = (int *)piVar13[1];
      puVar7 = (undefined2 *)(param_2 + 0x29e);
      piVar5 = piVar2 + 1;
      iVar12 = *piVar2;
      iVar11 = piVar2[1];
      iVar10 = piVar2[2];
      iVar9 = piVar2[3];
      uVar6 = piVar2[4];
      iVar1 = piVar2[5];
      uVar8 = uVar6 >> 0x10;
      piVar2 = piVar2 + 5;
      do {
        gte_ldVXY0(iVar11);
        gte_ldVXY1(iVar10);
        gte_ldVXY2(iVar9);
        gte_ldVZ0(uVar6);
        gte_ldVZ1(uVar8);
        gte_ldVZ2(iVar1);
        piVar4 = piVar2 + 5;
        piVar5 = piVar5 + 5;
        gte_rtpt_b();
        iVar12 = iVar12 + -3;
        r0_00 = r0_00 + 3;
        puVar7 = puVar7 + 3;
        iVar11 = *piVar5;
        iVar10 = piVar2[2];
        iVar9 = piVar2[3];
        uVar6 = piVar2[4];
        iVar1 = *piVar4;
        uVar8 = uVar6 >> 0x10;
        gte_stsxy3c(r0_00);
        uVar3 = gte_stSZ1();
        *puVar7 = (short)uVar3;
        uVar3 = gte_stSZ2();
        puVar7[1] = (short)uVar3;
        uVar3 = gte_stSZ3();
        puVar7[2] = (short)uVar3;
        piVar2 = piVar4;
      } while (0 < iVar12);
      *(undefined4 *)(param_2 + 8) = *(undefined4 *)(piVar13[2] + 0x14);
      resident_model_stored_triangles_80062d68(param_2);
      piVar2 = piVar13 + 2;
      piVar13 = piVar13 + 0xe;
      *(undefined4 *)(param_2 + 8) = *(undefined4 *)(*piVar2 + 0x18);
      resident_model_stored_quads_80062ec8(param_2);
      iVar1 = *piVar13;
      param_1 = param_1 + 0x38;
    } while (-1 < iVar1);
  }
  return;
}



/* 80062d68 */
/* upstream candidate. loop / invokes gte_avsz3, gte_ldSXY0, gte_ldSXY1, gte_ldSXY2, gte_ldsz3, gte_nclip, gte_stMAC0, gte_stSXY0, gte_stSXY1, gte_stSXY2 */


void resident_model_stored_triangles_80062d68(int *param_1)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  uint *puVar4;
  uint *puVar5;
  uint *puVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  
  iVar8 = 0;
  puVar6 = (uint *)param_1[1];
  uVar9 = *(uint *)param_1[2];
  iVar10 = *param_1;
  if (0 < (int)uVar9) {
    puVar5 = puVar6 + 9;
    puVar1 = (uint *)param_1[2];
    do {
      uVar3 = puVar1[2];
      uVar7 = uVar3 >> 8 & 0xff;
      gte_ldSXY0(param_1 + (uVar3 & 0xff) + 4);
      gte_ldSXY1(param_1 + uVar7 + 4);
      gte_ldSXY2(param_1 + (uVar3 >> 0x10) + 4);
      gte_nclip();
      iVar2 = gte_stMAC0();
      if (0 < iVar2) {
        gte_ldsz3((int)*(short *)((int)param_1 + (uVar3 & 0xff) * 2 + 0x2a4),
                  (int)*(short *)((int)param_1 + uVar7 * 2 + 0x2a4),
                  (int)*(short *)((int)param_1 + (uVar3 >> 0x10) * 2 + 0x2a4));
        gte_avsz3();
        iVar2 = gte_stMAC0();
        iVar2 = iVar2 >> (param_1[3] + 10U & 0x1f);
        if (iVar2 - 0x1fU < 0x77d9) {
          puVar4 = (uint *)(iVar10 + (iVar2 >> 3) * 4);
          *puVar6 = *puVar4 | 0x9000000;
          *puVar4 = (uint)puVar6 & 0xffffff;
          uVar7 = puVar1[6];
          uVar3 = puVar1[4];
          puVar5[-8] = puVar1[3];
          gte_stSXY0();
          puVar5[-6] = uVar7;
          puVar5[-5] = uVar3;
          uVar7 = puVar1[5];
          uVar3 = puVar1[8];
          gte_stSXY1();
          puVar5[-3] = puVar1[7];
          puVar5[-2] = uVar7;
          gte_stSXY2();
          *puVar5 = uVar3;
          puVar5 = puVar5 + 10;
          puVar6 = puVar6 + 10;
        }
      }
      iVar8 = iVar8 + 1;
      puVar1 = puVar1 + 8;
    } while (iVar8 < (int)uVar9);
  }
  param_1[1] = (int)puVar6;
  return;
}



/* 80062ec8 */
/* upstream candidate. loop / invokes gte_ldSXY0, gte_ldSXY1, gte_ldSXY2, gte_nclip_b, gte_stMAC0, gte_stSXY0, gte_stSXY1, gte_stSXY2 */


void resident_model_stored_quads_80062ec8(int *param_1)

{
  int iVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  uint *puVar5;
  uint *puVar6;
  uint *puVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  
  iVar10 = 0;
  puVar7 = (uint *)param_1[1];
  iVar11 = *(int *)param_1[2];
  iVar12 = *param_1;
  if (0 < iVar11) {
    puVar6 = (uint *)((int *)param_1[2] + 6);
    puVar5 = puVar7 + 0xc;
    do {
      uVar3 = puVar6[-4];
      uVar8 = uVar3 >> 8 & 0xff;
      uVar4 = param_1[(uVar3 & 0xff) + 4];
      gte_ldSXY1(param_1 + uVar8 + 4);
      uVar9 = uVar3 >> 0x10 & 0xff;
      gte_ldSXY2(param_1 + uVar9 + 4);
      gte_ldSXY0(uVar4);
      gte_nclip_b();
      iVar1 = gte_stMAC0();
      gte_ldSXY0(param_1[(uVar3 >> 0x18) + 4]);
      if (iVar1 < 1) {
        gte_nclip_b();
        iVar1 = gte_stMAC0();
        if (iVar1 < 0) goto LAB_80062f70;
      }
      else {
LAB_80062f70:
        iVar1 = ((int)*(short *)((int)param_1 + (uVar3 & 0xff) * 2 + 0x2a4) +
                 (int)*(short *)((int)param_1 + uVar8 * 2 + 0x2a4) +
                 (int)*(short *)((int)param_1 + uVar9 * 2 + 0x2a4) +
                 (int)*(short *)((int)param_1 + (uVar3 >> 0x18) * 2 + 0x2a4) >> 2) >>
                (param_1[3] & 0x1fU);
        if (iVar1 - 0x1fU < 0x77d9) {
          puVar2 = (uint *)(iVar12 + (iVar1 >> 3) * 4);
          *puVar7 = *puVar2 | 0xc000000;
          *puVar2 = (uint)puVar7 & 0xffffff;
          uVar3 = puVar6[-3];
          uVar8 = puVar6[1];
          puVar5[-10] = uVar4;
          puVar5[-0xb] = uVar3;
          puVar5[-9] = uVar8;
          uVar3 = puVar6[2];
          uVar4 = puVar6[-1];
          puVar5[-8] = puVar6[-2];
          gte_stSXY1();
          puVar5[-6] = uVar3;
          puVar5[-5] = uVar4;
          gte_stSXY2();
          uVar4 = puVar6[3];
          uVar3 = *puVar6;
          puVar5[-3] = uVar4;
          puVar5[-2] = uVar3;
          gte_stSXY0();
          *puVar5 = uVar4 >> 0x10;
          puVar5 = puVar5 + 0xd;
          puVar7 = puVar7 + 0xd;
        }
      }
      iVar10 = iVar10 + 1;
      puVar6 = puVar6 + 9;
    } while (iVar10 < iVar11);
  }
  param_1[1] = (int)puVar7;
  return;
}



/* 8006305c */
/* upstream candidate. loop / invokes gte_avsz3, gte_dpct, gte_ldRGB, gte_ldRGB0, gte_ldRGB1, gte_ldRGB2, gte_ldSXY0, gte_ldSXY1, gte_ldSXY2, gte_ldsz3, gte_nclip, gte_stMAC0, gte_strgb3_gt3, gte_stsxy3_gt3 */


void resident_model_fog_triangles_8006305c(int param_1)

{
  u_long *puVar1;
  int iVar2;
  uint uVar3;
  uint *puVar4;
  u_long *r0;
  u_long *puVar5;
  uint uVar6;
  u_long *puVar7;
  u_long *puVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  u_long uVar12;
  int iVar13;
  
  iVar9 = 0;
  iVar11 = param_1 + 0x10;
  iVar10 = param_1 + 0x2a4;
  puVar1 = *(u_long **)(param_1 + 8);
  r0 = *(u_long **)(param_1 + 4);
  iVar13 = *(int *)(param_1 + 0x3f8);
  uVar12 = *puVar1;
  puVar8 = puVar1 + 1;
  if (0 < (int)uVar12) {
    puVar7 = r0 + 9;
    do {
      puVar5 = puVar1 + 8;
      uVar3 = puVar1[2];
      uVar6 = uVar3 >> 8 & 0xff;
      gte_ldSXY0(iVar11 + (uVar3 & 0xff) * 4);
      gte_ldSXY1(iVar11 + uVar6 * 4);
      gte_ldSXY2(iVar11 + (uVar3 >> 0x10) * 4);
      gte_nclip();
      iVar2 = gte_stMAC0();
      if (0 < iVar2) {
        gte_ldsz3((int)*(short *)((uVar3 & 0xff) * 2 + iVar10),(int)*(short *)(uVar6 * 2 + iVar10),
                  (int)*(short *)((uVar3 >> 0x10) * 2 + iVar10));
        gte_avsz3();
        iVar2 = gte_stMAC0();
        iVar2 = ((iVar2 >> (*(int *)(param_1 + 0xc) + 10U & 0x1f)) + 4) -
                (int)*(short *)(param_1 + 0x3f6);
        if (iVar2 + 0x4bU < 0x98) {
          puVar4 = (uint *)(iVar13 + (iVar2 >> 2) * 4);
          *r0 = *puVar4 | 0x9000000;
          *puVar4 = (uint)r0 & 0xffffff;
          gte_stsxy3_gt3(r0);
          gte_ldRGB(puVar5[-5]);
          gte_ldRGB0(puVar5[-5]);
          gte_ldRGB1(puVar8 + 3);
          gte_ldRGB2(puVar8 + 4);
          gte_dpct();
          puVar7[-6] = puVar5[-2];
          puVar7[-3] = puVar5[-1];
          *puVar7 = *puVar5;
          gte_strgb3_gt3(r0);
          puVar7 = puVar7 + 10;
          r0 = r0 + 10;
        }
      }
      iVar9 = iVar9 + 1;
      puVar8 = puVar8 + 8;
      puVar1 = puVar5;
    } while (iVar9 < (int)uVar12);
  }
  *(u_long **)(param_1 + 4) = r0;
  return;
}



/* 800631f8 */
/* upstream candidate. loop / invokes gte_dpcs, gte_dpct, gte_ldRGB, gte_ldRGB0, gte_ldRGB1, gte_ldRGB2, gte_ldSXY0, gte_ldSXY1, gte_ldSXY2, gte_nclip_b, gte_stMAC0, gte_stRGB0, gte_stRGB1, gte_stRGB2, gte_stSXY0, gte_stSXY1, gte_stSXY2 */


void resident_model_fog_quads_800631f8(int param_1)

{
  uint *puVar1;
  int iVar2;
  uint *puVar3;
  uint uVar4;
  uint *puVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint *puVar9;
  uint *puVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  uint uVar15;
  
  iVar13 = 0;
  iVar12 = param_1 + 0x10;
  iVar11 = param_1 + 0x2a4;
  puVar1 = *(uint **)(param_1 + 8);
  puVar5 = *(uint **)(param_1 + 4);
  iVar14 = *(int *)(param_1 + 0x3f8);
  uVar15 = *puVar1;
  puVar10 = puVar1 + 1;
  if (0 < (int)uVar15) {
    puVar9 = puVar5 + 0xc;
    do {
      uVar4 = puVar1[2];
      uVar7 = uVar4 >> 8 & 0xff;
      uVar6 = *(uint *)((uVar4 & 0xff) * 4 + iVar12);
      gte_ldSXY1(iVar12 + uVar7 * 4);
      uVar8 = uVar4 >> 0x10 & 0xff;
      gte_ldSXY2(iVar12 + uVar8 * 4);
      gte_ldSXY0(uVar6);
      gte_nclip_b();
      iVar2 = gte_stMAC0();
      gte_ldSXY0(*(undefined4 *)((uVar4 >> 0x18) * 4 + iVar12));
      if (iVar2 < 1) {
        gte_nclip_b();
        iVar2 = gte_stMAC0();
        if (iVar2 < 0) goto LAB_800632b0;
      }
      else {
LAB_800632b0:
        iVar2 = ((((int)*(short *)((uVar4 & 0xff) * 2 + iVar11) +
                   (int)*(short *)(uVar7 * 2 + iVar11) + (int)*(short *)(uVar8 * 2 + iVar11) +
                   (int)*(short *)((uVar4 >> 0x18) * 2 + iVar11) >> 2) >>
                 (*(uint *)(param_1 + 0xc) & 0x1f)) + 4) - (int)*(short *)(param_1 + 0x3f6);
        if (iVar2 + 0x4bU < 0x98) {
          puVar3 = (uint *)(iVar14 + (iVar2 >> 2) * 4);
          *puVar5 = *puVar3 | 0xc000000;
          *puVar3 = (uint)puVar5 & 0xffffff;
          puVar9[-10] = uVar6;
          gte_stSXY1();
          gte_stSXY2();
          gte_stSXY0();
          gte_ldRGB(puVar10 + 2);
          gte_dpcs();
          puVar9[-9] = puVar1[7];
          puVar9[-6] = puVar1[8];
          gte_stRGB2();
          gte_ldRGB0(puVar10 + 3);
          gte_ldRGB1(puVar10 + 4);
          gte_ldRGB2(puVar10 + 5);
          gte_dpct();
          uVar4 = puVar1[9];
          puVar9[-3] = uVar4;
          *puVar9 = uVar4 >> 0x10;
          gte_stRGB0();
          gte_stRGB1();
          gte_stRGB2();
          puVar9 = puVar9 + 0xd;
          puVar5 = puVar5 + 0xd;
        }
      }
      iVar13 = iVar13 + 1;
      puVar10 = puVar10 + 9;
      puVar1 = puVar1 + 9;
    } while (iVar13 < (int)uVar15);
  }
  *(uint **)(param_1 + 4) = puVar5;
  return;
}



/* 800633d8 */
/* upstream candidate. loop / invokes gte_avsz3, gte_ldRGB, gte_ldSXY0, gte_ldSXY1, gte_ldSXY2, gte_ldsz3, gte_ldv3, gte_nclip, gte_nct, gte_stMAC0, gte_strgb3_gt3, gte_stsxy3_gt3 */


void resident_model_lit_triangles_800633d8(int param_1)

{
  u_long *puVar1;
  int iVar2;
  uint uVar3;
  uint *puVar4;
  u_long uVar5;
  uint uVar6;
  u_long uVar7;
  u_long *puVar8;
  u_long *r0;
  u_long *puVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  u_long uVar14;
  int iVar15;
  
  iVar13 = param_1 + 0x10;
  iVar12 = param_1 + 0x2a4;
  r0 = *(u_long **)(param_1 + 4);
  iVar15 = *(int *)(param_1 + 0x3f8);
  iVar11 = *(int *)(param_1 + 0x3f0);
  uVar14 = **(u_long **)(param_1 + 8);
  gte_ldRGB(0x34808080);
  iVar10 = 0;
  if (0 < (int)uVar14) {
    puVar9 = r0 + 9;
    puVar1 = *(u_long **)(param_1 + 8);
    do {
      puVar8 = puVar1 + 6;
      uVar3 = puVar1[2];
      uVar6 = uVar3 >> 8 & 0xff;
      gte_ldSXY0(iVar13 + (uVar3 & 0xff) * 4);
      gte_ldSXY1(iVar13 + uVar6 * 4);
      gte_ldSXY2(iVar13 + (uVar3 >> 0x10) * 4);
      gte_nclip();
      iVar2 = gte_stMAC0();
      if (0 < iVar2) {
        gte_ldsz3((int)*(short *)((uVar3 & 0xff) * 2 + iVar12),(int)*(short *)(uVar6 * 2 + iVar12),
                  (int)*(short *)((uVar3 >> 0x10) * 2 + iVar12));
        gte_avsz3();
        iVar2 = gte_stMAC0();
        iVar2 = (iVar2 >> (*(int *)(param_1 + 0xc) + 10U & 0x1f)) - (int)*(short *)(param_1 + 0x3f6)
        ;
        if (iVar2 + 0x4bU < 0x98) {
          gte_ldv3((SVECTOR *)(iVar11 + (uint)*(byte *)(puVar1 + 3) * 8),
                   (SVECTOR *)(iVar11 + (uint)*(byte *)((int)puVar1 + 0xd) * 8),
                   (SVECTOR *)(iVar11 + (uint)*(byte *)((int)puVar1 + 0xe) * 8));
          gte_nct();
          puVar4 = (uint *)(iVar15 + (iVar2 >> 2) * 4);
          *r0 = *puVar4 | 0x9000000;
          *puVar4 = (uint)r0 & 0xffffff;
          uVar7 = puVar8[-1];
          uVar5 = *puVar8;
          puVar9[-6] = puVar8[-2];
          puVar9[-3] = uVar7;
          *puVar9 = uVar5;
          gte_stsxy3_gt3(r0);
          gte_strgb3_gt3(r0);
          puVar9 = puVar9 + 10;
          r0 = r0 + 10;
        }
      }
      iVar10 = iVar10 + 1;
      puVar1 = puVar8;
    } while (iVar10 < (int)uVar14);
  }
  *(u_long **)(param_1 + 4) = r0;
  return;
}



/* 8006358c */
/* upstream candidate. loop / invokes gte_ldRGB, gte_ldSXY0, gte_ldSXY1, gte_ldSXY2, gte_ldv0, gte_ldv1, gte_ldv2, gte_nclip_b, gte_ncs, gte_nct, gte_stMAC0, gte_stRGB0, gte_stRGB1, gte_stRGB2, gte_stSXY0, gte_stSXY1, gte_stSXY2 */


void resident_model_lit_quads_8006358c(int param_1)

{
  int iVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  SVECTOR *r0;
  uint *puVar5;
  uint uVar6;
  SVECTOR *r0_00;
  uint uVar7;
  uint *puVar8;
  uint *puVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  uint uVar15;
  
  iVar12 = param_1 + 0x10;
  iVar11 = param_1 + 0x2a4;
  puVar8 = *(uint **)(param_1 + 4);
  iVar14 = *(int *)(param_1 + 0x3f8);
  iVar10 = *(int *)(param_1 + 0x3f0);
  uVar15 = **(uint **)(param_1 + 8);
  gte_ldRGB(0x3c808080);
  iVar13 = 0;
  if (0 < (int)uVar15) {
    puVar9 = puVar8 + 0xc;
    puVar2 = *(uint **)(param_1 + 8);
    do {
      puVar5 = puVar2 + 6;
      uVar3 = puVar2[2];
      uVar6 = uVar3 >> 8 & 0xff;
      uVar7 = *(uint *)((uVar3 & 0xff) * 4 + iVar12);
      gte_ldSXY1(iVar12 + uVar6 * 4);
      uVar4 = uVar3 >> 0x10 & 0xff;
      gte_ldSXY2(iVar12 + uVar4 * 4);
      gte_ldSXY0(uVar7);
      gte_nclip_b();
      iVar1 = gte_stMAC0();
      gte_ldSXY0(*(undefined4 *)((uVar3 >> 0x18) * 4 + iVar12));
      if (iVar1 < 1) {
        gte_nclip_b();
        iVar1 = gte_stMAC0();
        if (iVar1 < 0) goto LAB_80063650;
      }
      else {
LAB_80063650:
        iVar1 = (((int)*(short *)((uVar3 & 0xff) * 2 + iVar11) + (int)*(short *)(uVar6 * 2 + iVar11)
                  + (int)*(short *)(uVar4 * 2 + iVar11) +
                  (int)*(short *)((uVar3 >> 0x18) * 2 + iVar11) >> 2) >>
                (*(uint *)(param_1 + 0xc) & 0x1f)) - (int)*(short *)(param_1 + 0x3f6);
        if (iVar1 + 0x4bU < 0x98) {
          gte_ldv0((SVECTOR *)(iVar10 + (uint)*(byte *)(puVar2 + 3) * 8));
          gte_ncs();
          r0_00 = (SVECTOR *)(iVar10 + (uint)*(byte *)((int)puVar5 + -0xb) * 8);
          r0 = (SVECTOR *)(iVar10 + (uint)*(byte *)((int)puVar5 + -10) * 8);
          gte_ldv2((SVECTOR *)(iVar10 + (uint)*(byte *)((int)puVar5 + -9) * 8));
          gte_ldv1(r0);
          gte_stRGB2();
          gte_ldv0(r0_00);
          gte_nct();
          puVar2 = (uint *)(iVar14 + (iVar1 >> 2) * 4);
          *puVar8 = *puVar2 | 0xc000000;
          *puVar2 = (uint)puVar8 & 0xffffff;
          uVar3 = puVar5[-2];
          puVar9[-10] = uVar7;
          puVar9[-9] = uVar3;
          uVar4 = *puVar5;
          uVar3 = puVar5[-1];
          puVar9[-3] = uVar4;
          puVar9[-6] = uVar3;
          *puVar9 = uVar4 >> 0x10;
          gte_stSXY1();
          gte_stSXY2();
          gte_stSXY0();
          gte_stRGB0();
          gte_stRGB1();
          gte_stRGB2();
          puVar9 = puVar9 + 0xd;
          puVar8 = puVar8 + 0xd;
        }
      }
      iVar13 = iVar13 + 1;
      puVar2 = puVar5;
    } while (iVar13 < (int)uVar15);
  }
  *(uint **)(param_1 + 4) = puVar8;
  return;
}



/* 800637b0 */
/* upstream candidate. loop / indirect call expression / invokes gte_SetLightMatrix, gte_SetRotMatrix, gte_SetTransMatrix, gte_ldIR0, gte_ldVXY0, gte_ldVXY1, gte_ldVXY2, gte_ldVZ0, gte_ldVZ1, gte_ldVZ2, gte_ldfcdir, gte_rtpt, gte_stBBK, gte_stGBK, gte_stRBK, gte_stSZ1, gte_stSZ2, gte_stSZ3, gte_stsxy3c */


void resident_draw_aircraft_models_800637b0(int *param_1,int *param_2)

{
  MATRIX *r0;
  undefined4 uVar1;
  code *pcVar2;
  int iVar3;
  int iVar4;
  uint *puVar5;
  int *piVar6;
  int iVar7;
  undefined2 *puVar8;
  int iVar9;
  int *r0_00;
  uint *puVar10;
  int iVar11;
  int *piVar12;
  code **ppcVar13;
  uint uVar14;
  uint uVar15;
  
  if (-1 < *param_1) {
    uVar14 = 0xffffff;
    uVar15 = 0xff000000;
    ppcVar13 = (code **)(param_1 + 0x27);
    do {
      puVar10 = (uint *)param_2[1];
      param_2[1] = (int)(puVar10 + 0x27);
      resident_entry_800a8680(puVar10,0x27);
      pcVar2 = ppcVar13[-0x12];
      *(short *)((int)param_2 + 0x3f6) = (short)pcVar2;
      if (pcVar2 + -0x1f < (code *)0x77d9) {
        puVar5 = (uint *)(*param_2 + ((int)pcVar2 >> 3) * 4);
                    /* Probable PsyQ macro: addPrim(). */
        *puVar10 = *puVar10 & uVar15 | *puVar5 & uVar14;
        *puVar5 = *puVar5 & uVar15 | (uint)(puVar10 + 0x26) & uVar14;
      }
      iVar3 = *param_1;
      param_2[0xfe] = (int)(puVar10 + 0x13);
      r0 = (MATRIX *)(param_1 + 0x16);
      param_2[3] = iVar3;
      gte_SetRotMatrix(r0);
      gte_SetTransMatrix(r0);
      gte_SetLightMatrix((MATRIX *)(param_1 + 0x1e));
      pcVar2 = ppcVar13[-1];
      param_2[0xff] = (int)pcVar2;
      if ((pcVar2 != (code *)0x0) && (*ppcVar13 != (code *)0x0)) {
        (**ppcVar13)(param_2);
      }
      iVar3 = 0;
      piVar12 = param_1;
      do {
        r0_00 = param_2 + 1;
        puVar8 = (undefined2 *)((int)param_2 + 0x29e);
        iVar11 = param_1[6];
        piVar6 = (int *)param_1[1] + 1;
        iVar9 = *(int *)param_1[1];
        do {
          gte_ldVXY0(piVar6);
          gte_ldVXY1(piVar6 + 1);
          gte_ldVXY2(piVar6 + 2);
          gte_ldVZ2(piVar6 + 4);
          gte_ldVZ0(piVar6[3]);
          gte_ldVZ1(piVar6[3] >> 0x10);
          gte_rtpt();
          piVar6 = piVar6 + 5;
          iVar9 = iVar9 + -3;
          r0_00 = r0_00 + 3;
          puVar8 = puVar8 + 3;
          gte_stsxy3c(r0_00);
          uVar1 = gte_stSZ1();
          *puVar8 = (short)uVar1;
          uVar1 = gte_stSZ2();
          puVar8[1] = (short)uVar1;
          uVar1 = gte_stSZ3();
          puVar8[2] = (short)uVar1;
        } while (0 < iVar9);
        if (iVar3 == 0) {
          iVar9 = gte_stRBK();
          iVar4 = gte_stGBK();
          iVar7 = gte_stBBK();
          gte_ldfcdir(iVar9 >> 2,iVar4 >> 2,iVar7 >> 2);
          iVar9 = 0xe00;
          if (param_2[0xff] != 0) {
            iVar9 = (uint)*(ushort *)(param_2[0xff] + 6) << 0x10;
            iVar4 = iVar9 >> 0x10;
            if (iVar4 < 0x800) {
              iVar9 = 0x1000 - (iVar9 >> 0x12);
            }
            else {
              iVar4 = iVar4 + -0x800;
              iVar9 = 0xe00 - (iVar4 * 2 - (iVar4 >> 2));
            }
            if ((*(ushort *)(param_2 + 0xfd) & 1) != 0) {
              iVar9 = iVar9 + 8 + (iVar9 >> 5);
            }
          }
          gte_ldIR0(iVar9);
          param_2[2] = *(int *)(iVar11 + 0x14);
          resident_model_fog_triangles_8006305c(param_2);
          param_2[2] = *(int *)(iVar11 + 0x18);
          resident_model_fog_quads_800631f8(param_2);
        }
        else {
          param_2[0xfc] = *(int *)(iVar11 + 0x10);
          param_2[2] = *(int *)(iVar11 + 0x14);
          resident_model_lit_triangles_800633d8(param_2);
          param_2[2] = *(int *)(iVar11 + 0x18);
          resident_model_lit_quads_8006358c(param_2);
        }
        param_1 = param_1 + 1;
        iVar3 = iVar3 + 1;
      } while (iVar3 < 5);
      param_1 = piVar12 + 0x28;
      ppcVar13 = ppcVar13 + 0x28;
    } while (-1 < *param_1);
  }
  return;
}



/* 80063af0 */
/* upstream candidate. loop / invokes CatPrim, SetDrawTPage */


void resident_target_box_templates_80063af0(void)

{
  byte bVar1;
  undefined2 *puVar2;
  void *p0;
  undefined *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iGp00000500 = resident_mem_alloc_80027410(0x28);
  iVar6 = 0;
  do {
    pDGp00000504 = (DR_TPAGE *)resident_mem_alloc_80027410(0x9d4);
    iVar4 = 0;
    puVar3 = (undefined *)((int)pDGp00000504[1].code + 3);
    *(DR_TPAGE **)(iGp00000500 + iVar6 * 4) = pDGp00000504;
    do {
      puVar3[-4] = 5;
      *puVar3 = 0x2a;
      iVar4 = iVar4 + 1;
      puVar3 = puVar3 + 0x18;
    } while (iVar4 < 0x10);
    iVar4 = 0;
    puVar3 = (undefined *)((int)pDGp00000504[0x31].code + 3);
    do {
      puVar3[-4] = 6;
      *puVar3 = 0x32;
      iVar4 = iVar4 + 1;
      puVar3 = puVar3 + 0x1c;
    } while (iVar4 < 4);
    iVar4 = 0;
    puVar3 = (undefined *)((int)pDGp00000504[0x3f].code + 3);
    do {
      puVar3[-4] = 9;
      *puVar3 = 0x2e;
      iVar4 = iVar4 + 1;
      puVar3 = puVar3 + 0x28;
    } while (iVar4 < 0xc);
    iVar4 = 0;
    do {
      *(undefined *)((int)&pDGp00000504[iVar4 * 2 + 0x7b].tag + 3) = 3;
                    /* Possible PsyQ macro: setLineF2() */
      *(undefined *)((int)pDGp00000504[iVar4 * 2 + 0x7b].code + 3) = 0x40;
      iVar5 = iVar4 + 1;
      *(byte *)((int)pDGp00000504[iVar4 * 2 + 0x7b].code + 3) =
           *(byte *)((int)pDGp00000504[iVar4 * 2 + 0x7b].code + 3) | 2;
      iVar4 = iVar5;
    } while (iVar5 < 0x40);
    iVar5 = 0;
    iVar4 = 0;
    do {
      *(undefined *)((int)pDGp00000504[0xfb].code + iVar4 + -1) = 4;
                    /* Possible PsyQ macro: setLineG2() */
      *(undefined *)((int)pDGp00000504[0xfb].code + iVar4 + 3) = 0x50;
      iVar5 = iVar5 + 1;
      *(byte *)((int)pDGp00000504[0xfb].code + iVar4 + 3) =
           *(byte *)((int)pDGp00000504[0xfb].code + iVar4 + 3) | 2;
      iVar4 = iVar4 + 0x14;
    } while (iVar5 < 8);
    iVar5 = 0;
    iVar4 = 0;
    do {
      *(undefined *)((int)pDGp00000504[0x10f].code + iVar4 + -1) = 9;
                    /* Possible PsyQ macro: setLineG4() */
      *(undefined *)((int)pDGp00000504[0x10f].code + iVar4 + 3) = 0x5c;
      *(undefined *)((int)pDGp00000504[0x111].code + iVar4 + 3) = 0;
      *(undefined4 *)((int)pDGp00000504[0x113].code + iVar4) = 0x55555555;
      *(undefined *)((int)pDGp00000504[0x112].code + iVar4 + 3) = 0;
      iVar5 = iVar5 + 1;
      *(byte *)((int)pDGp00000504[0x10f].code + iVar4 + 3) =
           *(byte *)((int)pDGp00000504[0x10f].code + iVar4 + 3) | 2;
      iVar4 = iVar4 + 0x28;
    } while (iVar5 < 1);
    iVar4 = 0;
    iVar5 = 0x954;
    do {
      p0 = (void *)((int)pDGp00000504->code + iVar5 + -4);
      *(undefined *)((int)p0 + 3) = 7;
                    /* Probable PsyQ macro: setPolyFT3() */
      *(undefined *)((int)p0 + 7) = 0x24;
      *(undefined *)((int)p0 + 4) = 0x43;
      *(undefined *)((int)p0 + 5) = 0x13;
      *(undefined2 *)((int)p0 + 0x16) = 0x36;
      *(undefined2 *)((int)p0 + 0xe) = 0x7f98;
      *(undefined *)((int)p0 + 0xc) = 0x8a;
      *(undefined *)((int)p0 + 0x1d) = 0x35;
      *(undefined *)((int)p0 + 6) = 0;
      *(undefined *)((int)p0 + 0xd) = 0x21;
      *(undefined *)((int)p0 + 0x14) = 0x9d;
      *(undefined *)((int)p0 + 0x15) = 0x21;
      *(undefined *)((int)p0 + 0x1c) = 0x9d;
      *(byte *)((int)p0 + 7) = *(byte *)((int)p0 + 7) | 2;
      if (iVar4 != 3) {
        CatPrim(p0,(void *)((int)p0 + 0x20));
      }
      iVar4 = iVar4 + 1;
      iVar5 = iVar5 + 0x20;
    } while (iVar4 < 4);
    iVar4 = 0;
    puVar2 = (undefined2 *)((int)pDGp00000504[0x115].code + 2);
    do {
      *(undefined *)((int)puVar2 + -0xb) = 4;
                    /* Possible PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
      *(undefined *)((int)puVar2 + -7) = 0x66;
      *puVar2 = 0x7f98;
      iVar4 = iVar4 + 1;
      puVar2 = puVar2 + 10;
    } while (iVar4 < 8);
    iVar6 = iVar6 + 1;
    *(undefined *)((int)&pDGp00000504[0x128].tag + 3) = 4;
                    /* Possible PsyQ macro: setSprt() */
    *(undefined *)((int)pDGp00000504[0x128].code + 3) = 100;
    *(undefined *)pDGp00000504[0x129].code = 0xec;
    *(undefined *)((int)pDGp00000504[0x129].code + 1) = 0x8c;
    bVar1 = *(byte *)((int)pDGp00000504[0x128].code + 3);
    *(undefined2 *)((int)&pDGp00000504[0x12a].tag + 2) = 0x14;
    *(undefined2 *)&pDGp00000504[0x12a].tag = 0x14;
    *(byte *)((int)pDGp00000504[0x128].code + 3) = bVar1 | 2;
    SetDrawTPage(pDGp00000504,0,1,0x36);
  } while (iVar6 < 2);
  return;
}



/* 80063e4c */
/* upstream candidate. Purpose unresolved */


void resident_hud_markers_80063e4c(int param_1)

{
  undefined4 uVar1;
  uint uVar2;
  
  resident_hud_buffers_begin_80063f80();
  if ((*(uint *)(*(int *)(param_1 + 0x34) + 0x50) & 0x401) != 0) {
    resident_hud_attitude_if_tilted_80064400(param_1,0);
    resident_hud_horizontal_marks_80064cb4(0);
    uVar1 = resident_read_geom_screen_800a70e8();
    resident_hud_view_marker_8006447c(param_1,0);
    resident_hud_pitch_ladder_80064d98(param_1,0);
    resident_set_geom_screen_800a7138(0x78);
    resident_hud_compass_80065598(param_1,0);
    resident_set_geom_screen_800a7138(uVar1);
    resident_hud_view_brackets_800660f8(param_1,0);
  }
  if ((*(uint *)(iGp000002e0 + 4) & 4) != 0) {
    uVar2 = (uint)DAT_800c6d6e;
    resident_hud_target_arrow_80065d8c(param_1,0);
    if ((uVar2 != 0xff) && ((~**(uint **)(uVar2 * 4 + iGp000002e8) & 0x40) != 0)) {
      resident_gun_ring_update_800662b4();
    }
    if (DAT_800c6d70 == '\x01') {
      resident_hud_impact_cue_80066590(param_1);
    }
  }
  resident_hud_packets_link_80063fcc();
  return;
}



/* 80063f80 */
/* upstream candidate. Purpose unresolved */


void resident_hud_buffers_begin_80063f80(void)

{
  *(undefined4 *)(iGp00000500 + 0x24) = 0;
  *(undefined4 *)(iGp00000500 + 0x20) = 0;
  *(undefined4 *)(iGp00000500 + 0x1c) = 0;
  *(undefined4 *)(iGp00000500 + 0x18) = 0;
  *(undefined4 *)(iGp00000500 + 0x14) = 0;
  *(undefined4 *)(iGp00000500 + 0x10) = 0;
  *(undefined4 *)(iGp00000500 + 0xc) = 0;
  *(undefined4 *)(iGp00000500 + 8) = 0;
  uGp00000504 = *(undefined4 *)(iGp00000500 + *(int *)(iGp000002ec + 4) * 4);
  return;
}



/* 80063fcc */
/* upstream candidate. loop / invokes printf */


void resident_hud_packets_link_80063fcc(void)

{
  uint uVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  uint *puVar5;
  
  puVar5 = *(uint **)(iGp000002e0 + 0x10);
  if (*(uint *)(iGp00000500 + 8) < 0x10) {
    iVar3 = 0;
    if (0 < (int)*(uint *)(iGp00000500 + 8)) {
      iVar4 = 8;
      puVar2 = puGp00000504;
      do {
        uVar1 = (int)puGp00000504 + iVar4;
        iVar4 = iVar4 + 0x18;
        iVar3 = iVar3 + 1;
        puVar2[2] = puVar2[2] & 0xff000000 | *puVar5 & 0xffffff;
        *puVar5 = *puVar5 & 0xff000000 | uVar1 & 0xffffff;
        puVar2 = puVar2 + 6;
      } while (iVar3 < *(int *)(iGp00000500 + 8));
    }
    iVar3 = 0;
    if (0 < *(int *)(iGp00000500 + 0xc)) {
      iVar4 = 0x188;
      puVar2 = puGp00000504;
      do {
        uVar1 = (int)puGp00000504 + iVar4;
        iVar4 = iVar4 + 0x1c;
        iVar3 = iVar3 + 1;
        puVar2[0x62] = puVar2[0x62] & 0xff000000 | *puVar5 & 0xffffff;
        *puVar5 = *puVar5 & 0xff000000 | uVar1 & 0xffffff;
        puVar2 = puVar2 + 7;
      } while (iVar3 < *(int *)(iGp00000500 + 0xc));
    }
    iVar3 = 0;
    if (0 < *(int *)(iGp00000500 + 0x10)) {
      iVar4 = 0x1f8;
      puVar2 = puGp00000504;
      do {
        uVar1 = (int)puGp00000504 + iVar4;
        iVar4 = iVar4 + 0x28;
        iVar3 = iVar3 + 1;
        puVar2[0x7e] = puVar2[0x7e] & 0xff000000 | *puVar5 & 0xffffff;
        *puVar5 = *puVar5 & 0xff000000 | uVar1 & 0xffffff;
        puVar2 = puVar2 + 10;
      } while (iVar3 < *(int *)(iGp00000500 + 0x10));
    }
    iVar3 = 0;
    if (0 < *(int *)(iGp00000500 + 0x14)) {
      iVar4 = 0x3d8;
      puVar2 = puGp00000504;
      do {
        uVar1 = (int)puGp00000504 + iVar4;
        iVar4 = iVar4 + 0x10;
        iVar3 = iVar3 + 1;
        puVar2[0xf6] = puVar2[0xf6] & 0xff000000 | *puVar5 & 0xffffff;
        *puVar5 = *puVar5 & 0xff000000 | uVar1 & 0xffffff;
        puVar2 = puVar2 + 4;
      } while (iVar3 < *(int *)(iGp00000500 + 0x14));
    }
    iVar3 = 0;
    if (0 < *(int *)(iGp00000500 + 0x18)) {
      iVar4 = 0x7d8;
      puVar2 = puGp00000504;
      do {
        uVar1 = (int)puGp00000504 + iVar4;
        iVar4 = iVar4 + 0x14;
        iVar3 = iVar3 + 1;
        puVar2[0x1f6] = puVar2[0x1f6] & 0xff000000 | *puVar5 & 0xffffff;
        *puVar5 = *puVar5 & 0xff000000 | uVar1 & 0xffffff;
        puVar2 = puVar2 + 5;
      } while (iVar3 < *(int *)(iGp00000500 + 0x18));
    }
    iVar3 = 0;
    if (0 < *(int *)(iGp00000500 + 0x1c)) {
      iVar4 = 0x878;
      puVar2 = puGp00000504;
      do {
        uVar1 = (int)puGp00000504 + iVar4;
        iVar4 = iVar4 + 0x28;
        iVar3 = iVar3 + 1;
        puVar2[0x21e] = puVar2[0x21e] & 0xff000000 | *puVar5 & 0xffffff;
        *puVar5 = *puVar5 & 0xff000000 | uVar1 & 0xffffff;
        puVar2 = puVar2 + 10;
      } while (iVar3 < *(int *)(iGp00000500 + 0x1c));
    }
    iVar3 = 0;
    if (0 < *(int *)(iGp00000500 + 0x20)) {
      iVar4 = 0x8a0;
      puVar2 = puGp00000504;
      do {
        uVar1 = (int)puGp00000504 + iVar4;
        iVar4 = iVar4 + 0x14;
        iVar3 = iVar3 + 1;
        puVar2[0x228] = puVar2[0x228] & 0xff000000 | *puVar5 & 0xffffff;
        *puVar5 = *puVar5 & 0xff000000 | uVar1 & 0xffffff;
        puVar2 = puVar2 + 5;
      } while (iVar3 < *(int *)(iGp00000500 + 0x20));
    }
    if (*(int *)(iGp00000500 + 0x24) == 1) {
      puGp00000504[0x250] = puGp00000504[0x250] & 0xff000000 | *puVar5 & 0xffffff;
      *puVar5 = *puVar5 & 0xff000000 | (uint)(puGp00000504 + 0x250) & 0xffffff;
    }
    *puGp00000504 = *puGp00000504 & 0xff000000 | *puVar5 & 0xffffff;
    *puVar5 = *puVar5 & 0xff000000 | (uint)puGp00000504 & 0xffffff;
    return;
  }
                    /* WARNING: Subroutine does not return */
  printf(s_AVIPKT__d_800245bc);
}



/* 80063fd4 */
/* unresolved. loop / invokes printf */


void resident_entry_80063fd4(int param_1)

{
  int in_v0;
  uint uVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  uint *puVar5;
  
  puVar5 = *(uint **)(in_v0 + 0x10);
  if (*(uint *)(param_1 + 8) < 0x10) {
    iVar3 = 0;
    if (0 < (int)*(uint *)(param_1 + 8)) {
      iVar4 = 8;
      puVar2 = puGp00000504;
      do {
        uVar1 = (int)puGp00000504 + iVar4;
        iVar4 = iVar4 + 0x18;
        iVar3 = iVar3 + 1;
        puVar2[2] = puVar2[2] & 0xff000000 | *puVar5 & 0xffffff;
        *puVar5 = *puVar5 & 0xff000000 | uVar1 & 0xffffff;
        puVar2 = puVar2 + 6;
      } while (iVar3 < *(int *)(param_1 + 8));
    }
    iVar3 = 0;
    if (0 < *(int *)(iGp00000500 + 0xc)) {
      iVar4 = 0x188;
      puVar2 = puGp00000504;
      do {
        uVar1 = (int)puGp00000504 + iVar4;
        iVar4 = iVar4 + 0x1c;
        iVar3 = iVar3 + 1;
        puVar2[0x62] = puVar2[0x62] & 0xff000000 | *puVar5 & 0xffffff;
        *puVar5 = *puVar5 & 0xff000000 | uVar1 & 0xffffff;
        puVar2 = puVar2 + 7;
      } while (iVar3 < *(int *)(iGp00000500 + 0xc));
    }
    iVar3 = 0;
    if (0 < *(int *)(iGp00000500 + 0x10)) {
      iVar4 = 0x1f8;
      puVar2 = puGp00000504;
      do {
        uVar1 = (int)puGp00000504 + iVar4;
        iVar4 = iVar4 + 0x28;
        iVar3 = iVar3 + 1;
        puVar2[0x7e] = puVar2[0x7e] & 0xff000000 | *puVar5 & 0xffffff;
        *puVar5 = *puVar5 & 0xff000000 | uVar1 & 0xffffff;
        puVar2 = puVar2 + 10;
      } while (iVar3 < *(int *)(iGp00000500 + 0x10));
    }
    iVar3 = 0;
    if (0 < *(int *)(iGp00000500 + 0x14)) {
      iVar4 = 0x3d8;
      puVar2 = puGp00000504;
      do {
        uVar1 = (int)puGp00000504 + iVar4;
        iVar4 = iVar4 + 0x10;
        iVar3 = iVar3 + 1;
        puVar2[0xf6] = puVar2[0xf6] & 0xff000000 | *puVar5 & 0xffffff;
        *puVar5 = *puVar5 & 0xff000000 | uVar1 & 0xffffff;
        puVar2 = puVar2 + 4;
      } while (iVar3 < *(int *)(iGp00000500 + 0x14));
    }
    iVar3 = 0;
    if (0 < *(int *)(iGp00000500 + 0x18)) {
      iVar4 = 0x7d8;
      puVar2 = puGp00000504;
      do {
        uVar1 = (int)puGp00000504 + iVar4;
        iVar4 = iVar4 + 0x14;
        iVar3 = iVar3 + 1;
        puVar2[0x1f6] = puVar2[0x1f6] & 0xff000000 | *puVar5 & 0xffffff;
        *puVar5 = *puVar5 & 0xff000000 | uVar1 & 0xffffff;
        puVar2 = puVar2 + 5;
      } while (iVar3 < *(int *)(iGp00000500 + 0x18));
    }
    iVar3 = 0;
    if (0 < *(int *)(iGp00000500 + 0x1c)) {
      iVar4 = 0x878;
      puVar2 = puGp00000504;
      do {
        uVar1 = (int)puGp00000504 + iVar4;
        iVar4 = iVar4 + 0x28;
        iVar3 = iVar3 + 1;
        puVar2[0x21e] = puVar2[0x21e] & 0xff000000 | *puVar5 & 0xffffff;
        *puVar5 = *puVar5 & 0xff000000 | uVar1 & 0xffffff;
        puVar2 = puVar2 + 10;
      } while (iVar3 < *(int *)(iGp00000500 + 0x1c));
    }
    iVar3 = 0;
    if (0 < *(int *)(iGp00000500 + 0x20)) {
      iVar4 = 0x8a0;
      puVar2 = puGp00000504;
      do {
        uVar1 = (int)puGp00000504 + iVar4;
        iVar4 = iVar4 + 0x14;
        iVar3 = iVar3 + 1;
        puVar2[0x228] = puVar2[0x228] & 0xff000000 | *puVar5 & 0xffffff;
        *puVar5 = *puVar5 & 0xff000000 | uVar1 & 0xffffff;
        puVar2 = puVar2 + 5;
      } while (iVar3 < *(int *)(iGp00000500 + 0x20));
    }
    if (*(int *)(iGp00000500 + 0x24) == 1) {
      puGp00000504[0x250] = puGp00000504[0x250] & 0xff000000 | *puVar5 & 0xffffff;
      *puVar5 = *puVar5 & 0xff000000 | (uint)(puGp00000504 + 0x250) & 0xffffff;
    }
    *puGp00000504 = *puGp00000504 & 0xff000000 | *puVar5 & 0xffffff;
    *puVar5 = *puVar5 & 0xff000000 | (uint)puGp00000504 & 0xffffff;
    return;
  }
                    /* WARNING: Subroutine does not return */
  printf(s_AVIPKT__d_800245bc);
}



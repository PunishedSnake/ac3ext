/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 8006c20c */
/* upstream candidate. loop / invokes gte_ldVXY0, gte_ldVXY1, gte_ldVZ0, gte_ldVZ1, gte_rtpt, gte_stSXY0, gte_stSXY1, gte_stSZ1, gte_stSZ2 */


void resident_effect_segment_lists_8006c20c(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,undefined4 *param_4,
                 undefined4 *param_5,undefined4 *param_6)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  uint *puVar13;
  uint uVar14;
  int iVar15;
  uint uVar16;
  int iVar17;
  int iVar18;
  int iVar19;
  uint *puVar20;
  undefined4 uVar21;
  undefined4 *puVar22;
  
  iVar15 = 0;
  iVar1 = *(int *)(iGp000002e0 + 0x28);
  puVar20 = (uint *)(iGp0000050c + 0x33d0);
  iVar19 = *(int *)(iVar1 + 4);
  iVar18 = *(int *)(iVar1 + 8);
  iVar17 = *(int *)(iVar1 + 0xc);
  iVar1 = *(short *)(iVar1 + 0x24) * 0xc;
  do {
    uVar16 = *puVar20;
    if (uVar16 != 0) {
      uVar14 = 0;
      puVar4 = param_1;
      puVar5 = param_2;
      puVar6 = param_3;
      puVar7 = param_4;
      puVar22 = param_6;
      do {
        param_1 = puVar4;
        param_2 = puVar5;
        param_3 = puVar6;
        param_4 = puVar7;
        param_6 = puVar22;
        if ((uVar16 & 1 << (uVar14 & 0x1f)) != 0) {
          puVar13 = (uint *)(iGp0000050c + (iVar15 + uVar14) * 0x3c + 0x15d0);
          iVar12 = (int)(puVar13[2] - iVar19) >> 0xc;
          iVar10 = iVar12;
          if (iVar12 < 0) {
            iVar10 = -iVar12;
          }
          iVar11 = (int)(puVar13[4] - iVar17) >> 0xc;
          iVar2 = (int)(puVar13[3] - iVar18) >> 0xc;
          if (iVar10 < 0x8000) {
            iVar3 = iVar2;
            if (iVar2 < 0) {
              iVar3 = -iVar2;
            }
            if (iVar3 < 0x8000) {
              iVar8 = iVar11;
              if (iVar11 < 0) {
                iVar8 = -iVar11;
              }
              if (iVar8 < 0x8000) {
                iVar8 = iVar10 + iVar3 + iVar8;
                iVar10 = 0;
                if ((iVar8 <= iVar1) && (iVar10 = 2, iVar1 >> 1 < iVar8)) {
                  iVar10 = 1;
                }
                gte_ldVXY0(iVar12 << iVar10 & 0xffffU | (iVar2 << iVar10) << 0x10);
                gte_ldVZ0(iVar11 << iVar10);
                iVar11 = (int)(puVar13[6] - iVar19) >> 0xc;
                iVar2 = (int)(puVar13[8] - iVar17) >> 0xc;
                iVar12 = iVar11;
                if (iVar11 < 0) {
                  iVar12 = -iVar11;
                }
                iVar3 = (int)(puVar13[7] - iVar18) >> 0xc;
                if (iVar12 < 0x8000) {
                  iVar12 = iVar3;
                  if (iVar3 < 0) {
                    iVar12 = -iVar3;
                  }
                  if (iVar12 < 0x8000) {
                    iVar12 = iVar2;
                    if (iVar2 < 0) {
                      iVar12 = -iVar2;
                    }
                    if (iVar12 < 0x8000) {
                      gte_ldVXY1(iVar11 << iVar10 & 0xffffU | (iVar3 << iVar10) << 0x10);
                      gte_ldVZ1(iVar2 << iVar10);
                      gte_rtpt();
                      uVar9 = *puVar13;
                      if ((uVar9 & 0x10) == 0) {
                        if ((uVar9 & 0x20) == 0) {
                          if ((uVar9 & 0x40) == 0) {
                            if ((uVar9 & 0x80) == 0) {
                              if ((uVar9 & 0x100) == 0) {
                                param_6 = puVar22 + 4;
                                puVar7 = puVar22;
                              }
                              else {
                                puVar7 = param_5;
                                param_5 = param_5 + 4;
                              }
                            }
                            else {
                              param_4 = puVar7 + 4;
                            }
                          }
                          else {
                            param_3 = puVar6 + 4;
                            puVar7 = puVar6;
                          }
                        }
                        else {
                          param_2 = puVar5 + 4;
                          puVar7 = puVar5;
                        }
                      }
                      else {
                        param_1 = puVar4 + 4;
                        puVar7 = puVar4;
                      }
                      uVar9 = puVar13[1];
                      iVar12 = gte_stSZ1();
                      if (0x77f6 < iVar12 - 1U) {
                        uVar9 = 0;
                      }
                      uVar21 = gte_stSXY0();
                      *puVar7 = uVar21;
                      *(short *)(puVar7 + 2) = (short)(iVar12 >> iVar10);
                      gte_stSXY0();
                      iVar12 = gte_stSZ2();
                      if (0x77f6 < iVar12 - 1U) {
                        uVar9 = 0;
                      }
                      uVar21 = gte_stSXY1();
                      puVar7[1] = uVar21;
                      *(short *)((int)puVar7 + 10) = (short)(iVar12 >> iVar10);
                      puVar7[3] = uVar9;
                    }
                  }
                }
              }
            }
          }
        }
        uVar14 = uVar14 + 1;
        puVar4 = param_1;
        puVar5 = param_2;
        puVar6 = param_3;
        puVar7 = param_4;
        puVar22 = param_6;
      } while ((int)uVar14 < 0x20);
    }
    iVar15 = iVar15 + 0x20;
    puVar20 = puVar20 + 1;
  } while (iVar15 < 0x80);
  param_1[3] = 0xffffffff;
  param_2[3] = 0xffffffff;
  param_3[3] = 0xffffffff;
  param_4[3] = 0xffffffff;
  param_5[3] = 0xffffffff;
  param_6[3] = 0xffffffff;
  return;
}



/* 8006c530 */
/* upstream candidate. loop */


void resident_weapons_reset_8006c530(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  
  puGp0000050c[1] = 0;
  *puGp0000050c = 0;
  iVar3 = 0;
  do {
    iVar2 = iVar3 + 1;
    *(undefined *)((int)puGp0000050c + iVar3 + 8) = 0xff;
    *(undefined *)((int)puGp0000050c + iVar3 + 0x48) = 0;
    *(undefined *)((int)puGp0000050c + iVar3 + 0x88) = 0;
    puVar1 = puGp0000050c + 3;
    iVar3 = iVar2;
  } while (iVar2 < 0x40);
  puGp0000050c[0x553] = 0;
  iVar3 = 3;
  do {
    puVar1[0xcf4] = 0;
    iVar3 = iVar3 + -1;
    puVar1 = puVar1 + -1;
  } while (-1 < iVar3);
  puGp0000050c[0x552] = 0;
  puGp0000050c[0xcf8] = 0;
  return;
}



/* 8006c588 */
/* upstream candidate. body: uGp0000050c = FUN_80027410(0x3564); FUN_8006c530(); return; */


void resident_weapons_alloc_8006c588(void)

{
  uGp0000050c = resident_mem_alloc_80027410(0x3564);
  resident_weapons_reset_8006c530();
  return;
}



/* 8006c5b4 */
/* upstream candidate. Purpose unresolved */


void resident_sim_step6_8006c5b4(void)

{
  resident_bullets_spawn_8006b110();
  resident_bullets_update_8006b504();
  resident_weapons_update_8006af20();
  resident_damage_queue_update_800684d4();
  return;
}



/* 8006c5ec */
/* upstream candidate. Purpose unresolved */


void resident_draw_effect_segments_8006c5ec(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  undefined auStack_3080 [2064];
  undefined auStack_2870 [2064];
  undefined auStack_2060 [2064];
  undefined auStack_1850 [2064];
  undefined auStack_1040 [2064];
  undefined auStack_830 [2064];
  
  resident_effect_segment_lists_8006c20c(auStack_3080,auStack_2870,auStack_2060,auStack_1850,auStack_1040,auStack_830);
  uVar1 = resident_draw_fading_lines_80090a74(auStack_3080,param_1,param_2);
  uVar1 = resident_draw_narrow_beams_80090bf8(auStack_2870,param_1,uVar1);
  uVar1 = resident_draw_medium_beams_80090ed0(auStack_2060,param_1,uVar1);
  uVar1 = resident_draw_beam_squares_800911b0(auStack_1850,param_1,uVar1);
  resident_draw_broad_beams_80091370(auStack_830,param_1,uVar1);
  return;
}



/* 8006c6b8 */
/* upstream candidate. Purpose unresolved */


void resident_missile_replay_show_8006c6b8(uint param_1,undefined4 param_2,undefined4 *param_3)

{
  int iVar1;
  
  iVar1 = iGp0000050c + 200 + param_1 * 0xa4;
  *(uint *)(iGp0000050c + 0x1548) = *(uint *)(iGp0000050c + 0x1548) | 1 << (param_1 & 0x1f);
  *(char *)(iVar1 + 0x34) = (char)param_2;
  *(char *)(iVar1 + 0x35) = (char)((uint)param_2 >> 8);
  *(undefined4 *)(iVar1 + 0x1c) = *param_3;
  *(undefined4 *)(iVar1 + 0x20) = param_3[1];
  *(undefined4 *)(iVar1 + 0x24) = param_3[2];
  *(undefined2 *)(iVar1 + 0x2c) = *(undefined2 *)(param_3 + 4);
  *(undefined2 *)(iVar1 + 0x2e) = *(undefined2 *)((int)param_3 + 0x12);
  *(undefined2 *)(iVar1 + 0x30) = *(undefined2 *)(param_3 + 5);
  return;
}



/* 8006c740 */
/* upstream candidate. body: *(uint *)(iGp0000050c + 0x1548) = *(uint *)(iGp0000050c + 0x1548) & ~(1 << (param_1 & 0x1f)); return; */


void resident_missile_replay_hide_8006c740(uint param_1)

{
  *(uint *)(iGp0000050c + 0x1548) = *(uint *)(iGp0000050c + 0x1548) & ~(1 << (param_1 & 0x1f));
  return;
}



/* 8006c760 */
/* upstream candidate. switch dispatch / invokes gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl */


void resident_bullet_replay_spawn_8006c760(uint param_1,undefined4 *param_2,undefined4 *param_3,undefined4 param_4)

{
  undefined2 uVar1;
  undefined4 uVar2;
  uint *puVar3;
  undefined4 *puVar4;
  undefined *puVar5;
  undefined auStack_60 [16];
  MATRIX MStack_50;
  
  puVar5 = auStack_60;
  puVar3 = (uint *)(iGp0000050c + 0x33d0 + ((int)param_1 >> 5) * 4);
  *puVar3 = *puVar3 | 1 << (param_1 & 0x1f);
  resident_rot_matrix_yxz_80030778(param_2 + 4,&MStack_50);
  gte_SetRotMatrix(&MStack_50);
  puVar4 = (undefined4 *)(*(int *)((int)register0x00000070 + 0x50c) + param_1 * 0x3c + 0x15d0);
  switch(param_4) {
  case 0:
    *puVar4 = 0x20410;
    uVar2 = 0x25;
    goto LAB_8006c8c0;
  case 1:
    *puVar4 = 0x20820;
    puVar4[1] = 0x18;
    uVar1 = 0x990;
    break;
  case 2:
    *puVar4 = 0x41040;
    puVar4[1] = 0x3e;
    uVar1 = 0x4c0;
    break;
  case 3:
    *puVar4 = 0x82080;
    uVar2 = 0x23;
    goto LAB_8006c89c;
  case 4:
    *puVar4 = 0x94103;
    uVar2 = 0x10;
LAB_8006c89c:
    puVar4[1] = uVar2;
    *(undefined2 *)(puVar5 + 0x40) = 0;
    *(undefined2 *)(puVar5 + 0x42) = 0;
    *(undefined2 *)(puVar5 + 0x44) = 0;
    goto switchD_8006c824_caseD_6;
  case 5:
    *puVar4 = 0x98202;
    uVar2 = 0x10;
LAB_8006c8c0:
    puVar4[1] = uVar2;
    uVar1 = 0x800;
    break;
  default:
    goto switchD_8006c824_caseD_6;
  }
  *(undefined2 *)(puVar5 + 0x40) = 0;
  *(undefined2 *)(puVar5 + 0x42) = 0;
  *(undefined2 *)(puVar5 + 0x44) = uVar1;
switchD_8006c824_caseD_6:
  gte_ldv0((SVECTOR *)(puVar5 + 0x40));
  gte_rtv0();
  gte_stlvnl((VECTOR *)(puVar5 + 0x30));
  puVar4[2] = *param_2;
  puVar4[3] = param_2[1];
  puVar4[4] = param_2[2];
  puVar4[6] = puVar4[2] + *(int *)(puVar5 + 0x30) * 0x100;
  puVar4[7] = puVar4[3] + *(int *)(puVar5 + 0x34) * 0x100;
  puVar4[8] = puVar4[4] + *(int *)(puVar5 + 0x38) * 0x100;
  puVar4[10] = *param_3;
  puVar4[0xb] = param_3[1];
  puVar4[0xc] = param_3[2];
  return;
}



/* 8006c99c */
/* upstream candidate. body: *(undefined4 *)(param_1 * 0x3c + iGp0000050c + 0x15d4) = 0; return; */


void resident_bullet_replay_kill_8006c99c(int param_1)

{
  *(undefined4 *)(param_1 * 0x3c + iGp0000050c + 0x15d4) = 0;
  return;
}



/* 8006c9b8 */
/* upstream candidate. loop / invokes gte_gpf12, gte_ldIR0, gte_ldsv_, read_mt */


void resident_bullet_replay_update_8006c9b8(void)

{
  uint uVar1;
  uint *puVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  uint *puVar11;
  
  puVar11 = (uint *)(iGp0000050c + 0x33d0);
  gte_ldIR0(4000);
  iVar10 = 0;
  do {
    uVar9 = *puVar11;
    if (uVar9 != 0) {
      uVar8 = 0;
      do {
        uVar3 = 1 << (uVar8 & 0x1f);
        if ((uVar9 & uVar3) != 0) {
          puVar2 = (uint *)(iGp0000050c + (iVar10 + uVar8) * 0x3c + 0x15d0);
          uVar1 = puVar2[1];
          puVar2[1] = uVar1 - 1;
          if ((int)(uVar1 - 1) < 0) {
            uVar9 = uVar9 & ~uVar3;
          }
          else {
            uVar1 = puVar2[10];
            uVar3 = puVar2[0xb];
            uVar6 = puVar2[0xc];
            puVar2[2] = puVar2[2] + uVar1;
            puVar2[4] = puVar2[4] + uVar6;
            puVar2[3] = puVar2[3] + uVar3;
            puVar2[7] = puVar2[7] + uVar3;
            puVar2[6] = puVar2[6] + uVar1;
            puVar2[8] = puVar2[8] + uVar6;
            if ((~*puVar2 & 2) != 0) {
              uVar3 = uVar3 + 0x444;
            }
            iVar5 = (int)uVar1 >> 6;
            iVar4 = (int)uVar3 >> 6;
            iVar7 = (int)uVar6 >> 6;
            if ((~*puVar2 & 1) != 0) {
              gte_ldsv_(iVar5,iVar4,iVar7);
              gte_gpf12();
              read_mt(iVar5,iVar4,iVar7);
            }
            puVar2[10] = iVar5 << 6;
            puVar2[0xb] = iVar4 << 6;
            puVar2[0xc] = iVar7 << 6;
          }
        }
        uVar8 = uVar8 + 1;
      } while ((int)uVar8 < 0x20);
      *puVar11 = uVar9;
    }
    iVar10 = iVar10 + 0x20;
    puVar11 = puVar11 + 1;
  } while (iVar10 < 0x80);
  return;
}



/* 8006cb10 */
/* upstream candidate. body: FUN_8006c9b8(); return; */


/* Possible op_vnew.obj/__builtin_vec_new
   Possible op_vdel.obj/__builtin_vec_delete */

void resident_bullets_replay_8006cb10(void)

{
  resident_bullet_replay_update_8006c9b8();
  return;
}



/* 8006cb30 */
/* upstream candidate. body: return *puGp00000520; */


undefined4 resident_player_mode_8006cb30(void)

{
  return *puGp00000520;
}



/* 8006cb44 */
/* upstream candidate. Purpose unresolved */


void resident_rumble_add_8006cb44(int param_1)

{
  undefined *puVar1;
  int iVar2;
  uint uVar3;
  short *psVar4;
  
  if ((*(uint *)(*(int *)(iGp000002e0 + 0x28) + 0x50) & 3) != 0) {
    uVar3 = *(uint *)(iGp000002ec + 0x28) & 7;
    if (param_1 == 1) {
      iVar2 = uVar3 * 4;
      *(short *)(iGp000002e0 + 0x28c) =
           *(short *)(iGp000002e0 + 0x28c) + *(short *)(&DAT_800b2cbc + iVar2);
      *(short *)(iGp000002e0 + 0x28e) =
           *(short *)(iGp000002e0 + 0x28e) + *(short *)(&DAT_800b2cbe + iVar2);
      *(short *)(iGp000002e0 + 0x290) =
           *(short *)(iGp000002e0 + 0x290) + *(short *)(&DAT_800b2cbc + iVar2);
      *(short *)(iGp000002e0 + 0x292) =
           *(short *)(iGp000002e0 + 0x292) + *(short *)(&DAT_800b2cbe + iVar2);
    }
    if (param_1 == 0) {
      puVar1 = &DAT_800b2cdc;
    }
    else {
      puVar1 = &DAT_800b2cfc;
    }
    psVar4 = (short *)(puVar1 + uVar3 * 4);
    *(short *)(iGp000002e0 + 0x28c) = *(short *)(iGp000002e0 + 0x28c) + *psVar4;
    *(short *)(iGp000002e0 + 0x28e) = *(short *)(iGp000002e0 + 0x28e) + psVar4[1];
    *(short *)(iGp000002e0 + 0x290) = *(short *)(iGp000002e0 + 0x290) + *psVar4;
    *(short *)(iGp000002e0 + 0x292) = *(short *)(iGp000002e0 + 0x292) + psVar4[1];
    if (6 < *(short *)(iGp000002e0 + 0x28c)) {
      *(undefined2 *)(iGp000002e0 + 0x28c) = 6;
    }
    if (6 < *(short *)(iGp000002e0 + 0x28e)) {
      *(undefined2 *)(iGp000002e0 + 0x28e) = 6;
    }
    if (6 < *(short *)(iGp000002e0 + 0x290)) {
      *(undefined2 *)(iGp000002e0 + 0x290) = 6;
    }
    if (6 < *(short *)(iGp000002e0 + 0x292)) {
      *(undefined2 *)(iGp000002e0 + 0x292) = 6;
    }
  }
  return;
}



/* 8006cce0 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_player_blocks_alloc_8006cce0(void)

{
  puGp00000514 = (undefined2 *)resident_mem_alloc_80027410(8);
  *puGp00000514 = 0;
  puGp00000514[1] = 0;
  puGp00000514[2] = 0;
  puGp00000514[3] = 0;
  puGp0000051c = (undefined2 *)resident_mem_alloc_80027410(0x10);
  *puGp0000051c = 0;
  puGp0000051c[1] = 0;
  puGp0000051c[2] = 0;
  puGp0000051c[3] = 0;
  puGp0000051c[4] = 0;
  puGp0000051c[5] = 0;
  *(undefined4 *)(puGp0000051c + 6) = 0;
  uGp00000518 = resident_mem_alloc_80027410(0x10);
  uGp00000520 = resident_mem_alloc_80027410(0x70);
  uGp00000524 = resident_mem_alloc_80027410(0x3c);
  _DAT_800bd0a0 = resident_mem_alloc_80027410(0x38);
  return;
}



/* 8006cd6c */
/* upstream candidate. switch dispatch */


undefined * resident_player_def_8006cd6c(undefined4 param_1)

{
  int iVar1;
  
  switch(param_1) {
  case 1:
  case 0xc:
    iVar1 = 3;
    break;
  case 2:
  case 0xd:
    iVar1 = 4;
    break;
  case 3:
    iVar1 = 7;
    break;
  case 4:
    iVar1 = 8;
    break;
  case 5:
    iVar1 = 9;
    break;
  case 6:
    iVar1 = 10;
    break;
  case 7:
    iVar1 = 0xb;
    break;
  case 8:
  case 0x1c:
    iVar1 = 0x13;
    break;
  case 9:
    iVar1 = 0xc;
    break;
  case 10:
    iVar1 = 1;
    break;
  case 0xb:
    iVar1 = 2;
    break;
  case 0xe:
  case 0x12:
    iVar1 = 5;
    break;
  case 0xf:
  case 0x13:
    iVar1 = 6;
    break;
  case 0x10:
    iVar1 = 0xd;
    break;
  case 0x11:
  case 0x1d:
    iVar1 = 0x12;
    break;
  case 0x14:
    iVar1 = 0xf;
    break;
  case 0x15:
    iVar1 = 0x10;
    break;
  case 0x16:
  case 0x1e:
    iVar1 = 0x14;
    break;
  case 0x17:
    iVar1 = 0xe;
    break;
  case 0x18:
    iVar1 = 0x11;
    break;
  case 0x19:
    iVar1 = 0x16;
    break;
  case 0x1a:
    iVar1 = 0x15;
    break;
  case 0x1b:
    iVar1 = 0x17;
    break;
  default:
    iVar1 = 0;
  }
  return (&PTR_DAT_800b3ac8)[iVar1];
}



/* 8006ce70 */
/* upstream candidate. loop */


void resident_player_setup_8006ce70(int param_1)

{
  short sVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  
  resident_player_blocks_alloc_8006cce0();
  iVar6 = *piGp000002e8;
  iVar2 = resident_player_def_8006cd6c((int)*(short *)(param_1 + 0x48));
  *(undefined4 *)(iVar6 + 0x20) = 0;
  *(undefined4 *)(iVar6 + 0x24) = 0;
  *(undefined4 *)(iVar6 + 0x28) = 0x20000;
  *(undefined2 *)(iVar6 + 0x30) = 0;
  *(undefined2 *)(iVar6 + 0x32) = 0;
  *(undefined2 *)(iVar6 + 0x34) = 0;
  resident_rotate_by_angles_80030ef8(iVar6 + 0x20,iVar6 + 0x18,iVar6 + 0x38);
  *(undefined4 *)(iVar6 + 0x54) = 0x80000000;
  *puGp00000520 = 0;
  puGp00000520[1] = 2;
  puGp00000520[2] = 0;
  puGp00000520[3] = 0;
  puGp00000520[4] = 0;
  *(undefined2 *)(puGp00000520 + 5) = 0;
  *(undefined2 *)((int)puGp00000520 + 0x16) = 0;
  *(undefined2 *)(puGp00000520 + 6) = 0;
  puGp00000520[7] = 0;
  puGp00000520[8] = 0;
  puGp00000520[9] = 0;
  puGp00000520[0xb] = 0;
  *(undefined2 *)(puGp00000520 + 0xc) = 0;
  *(undefined2 *)((int)puGp00000520 + 0x32) = 0;
  *(undefined2 *)(puGp00000520 + 0xd) = 0;
  *(undefined2 *)(puGp00000520 + 0xe) = 0;
  *(undefined2 *)((int)puGp00000520 + 0x3a) = 0;
  *(undefined2 *)(puGp00000520 + 0xf) = 0;
  *(undefined2 *)(puGp00000520 + 0x10) = 0;
  *(undefined2 *)((int)puGp00000520 + 0x42) = 0;
  *(undefined2 *)(puGp00000520 + 0x11) = 0;
  uVar4 = *(undefined4 *)(iVar6 + 0x28);
  *(undefined2 *)(puGp00000520 + 0x13) = 0x1000;
  *(undefined2 *)(puGp00000520 + 0x15) = 0;
  *(undefined2 *)((int)puGp00000520 + 0x56) = 0;
  puGp00000520[0x12] = uVar4;
  iVar3 = 0;
  do {
    iVar5 = iVar3 + 1;
    *(undefined *)((int)puGp00000520 + iVar3 + 0x58) = 0;
    iVar3 = iVar5;
  } while (iVar5 < 0xc);
  iVar3 = 0;
  do {
    iVar5 = iVar3 + 1;
    *(undefined *)((int)puGp00000520 + iVar3 + 100) = 0;
    iVar3 = iVar5;
  } while (iVar5 < 0xc);
  *piGp00000524 = iVar2;
  iVar3 = *(int *)(iVar2 + 0x84);
  piGp00000524[5] = iVar3;
  *(short *)(iVar6 + 0x4e) = (short)iVar3;
  if (1 < *(int *)(iGp000002ec + 0x394)) {
    piGp00000524[5] = 0x1e;
    *(undefined2 *)(iVar6 + 0x4e) = 0x1e;
  }
  piGp00000524[2] = *(int *)(iVar2 + 0x74);
  piGp00000524[3] = (int)*(short *)(iVar2 + 0x80);
  sVar1 = *(short *)(iVar2 + 0x82);
  piGp00000524[6] = -1;
  piGp00000524[4] = (int)sVar1;
  piGp00000524[7] = *(int *)(iVar2 + 0x78);
  sVar1 = *(short *)(iVar2 + 0x7c);
  piGp00000524[1] = (int)sVar1;
  if ((int)*(short *)(&DAT_800b3b28 + (uint)*(byte *)(iGp000002ec + 0x3aa) * 2) < (int)sVar1) {
    piGp00000524[1] = (int)*(short *)(&DAT_800b3b28 + (uint)*(byte *)(iGp000002ec + 0x3aa) * 2);
  }
  piGp00000524[8] = 0;
  piGp00000524[9] = 0;
  piGp00000524[10] = 0;
  piGp00000524[0xb] = 0x7fffffff;
  *(undefined2 *)(piGp00000524 + 0xc) = 0;
  *(undefined2 *)((int)piGp00000524 + 0x32) = 0;
  *(undefined2 *)(piGp00000524 + 0xd) = 0;
  piGp00000524[0xe] = 0;
  resident_alert_levels_reset_80030178();
  return;
}



/* 8006d078 */
/* upstream candidate. Purpose unresolved */


void resident_player_activate_parameter_8006d078(void)

{
  int iVar1;
  uint *puVar2;
  
  puVar2 = *ppuGp000002e8;
  *puVar2 = *puVar2 | 0x1c000;
  iVar1 = resident_player_def_8006cd6c((int)*(short *)(puVar2 + 0x12));
  *(undefined2 *)((int)puVar2 + 0x4e) = *(undefined2 *)(iVar1 + 0x84);
  if (1 < *(int *)(iGp000002ec + 0x394)) {
    *(undefined2 *)((int)puVar2 + 0x4e) = 0x1e;
  }
  return;
}



/* 8006d0dc */
/* upstream candidate. Purpose unresolved */


void resident_controls_standard_8006d0dc(int param_1,short *param_2,int param_3,short *param_4)

{
  short sVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  
  iVar10 = 0;
  iVar7 = 0;
  iVar6 = 0;
  uVar4 = *(uint *)(param_1 + 8);
  iVar8 = 0;
  if ((*(uint *)(param_1 + 0x18) & 1) == 0) {
    if ((uVar4 & 0x800000) != 0) {
      iVar8 = 0x1000;
    }
    iVar13 = 0x1000;
    if ((uVar4 & 0x1000000) != 0) {
      iVar8 = iVar8 + -0x1000;
    }
  }
  else {
    iVar8 = *(int *)(param_1 + 0x1c);
    iVar13 = iVar8;
    if (iVar8 < 0) {
      iVar13 = -iVar8;
    }
  }
  if ((*(uint *)(param_1 + 0x18) & 4) == 0) {
    if ((uVar4 & 0x20000000) != 0) {
      iVar6 = -0x1000;
    }
    iVar11 = 0x1000;
    if ((uVar4 & 0x40000000) != 0) {
      iVar6 = iVar6 + 0x1000;
    }
  }
  else {
    iVar6 = *(int *)(param_1 + 0x24);
    iVar11 = iVar6;
    if (iVar6 < 0) {
      iVar11 = -iVar6;
    }
  }
  if ((*(uint *)(param_1 + 0x18) & 2) == 0) {
    if ((uVar4 & 0x2000000) != 0) {
      iVar7 = -0x1000;
    }
    iVar12 = 0x1000;
    if ((uVar4 & 0x4000000) != 0) {
      iVar7 = iVar7 + 0x1000;
    }
  }
  else {
    iVar7 = *(int *)(param_1 + 0x20);
    iVar12 = iVar7;
    if (iVar7 < 0) {
      iVar12 = -iVar7;
    }
  }
  if ((*(uint *)(param_1 + 0x18) & 8) == 0) {
    if ((uVar4 & 0x8000000) != 0) {
      iVar10 = 0x1000;
    }
    if ((uVar4 & 0x10000000) != 0) {
      iVar10 = iVar10 + -0x1000;
    }
  }
  else {
    iVar10 = *(int *)(param_1 + 0x28);
  }
  iVar5 = (int)*param_2;
  iVar2 = iVar8;
  if (iVar8 < 0) {
    iVar2 = -iVar8;
  }
  iVar9 = iVar5;
  if (iVar5 < 0) {
    iVar9 = -iVar5;
  }
  if (iVar2 < iVar9) {
    *param_2 = (short)((iVar5 << 7) / 200);
  }
  iVar5 = (int)param_2[1];
  iVar2 = iVar6;
  if (iVar6 < 0) {
    iVar2 = -iVar6;
  }
  iVar9 = iVar5;
  if (iVar5 < 0) {
    iVar9 = -iVar5;
  }
  if (iVar2 < iVar9) {
    param_2[1] = (short)((iVar5 << 7) / 200);
  }
  iVar5 = (int)param_2[2];
  iVar2 = iVar7;
  if (iVar7 < 0) {
    iVar2 = -iVar7;
  }
  iVar9 = iVar5;
  if (iVar5 < 0) {
    iVar9 = -iVar5;
  }
  if (iVar2 < iVar9) {
    param_2[2] = (short)((iVar5 << 7) / 200);
  }
  iVar5 = (int)param_2[3];
  iVar2 = iVar10;
  if (iVar10 < 0) {
    iVar2 = -iVar10;
  }
  iVar9 = iVar5;
  if (iVar5 < 0) {
    iVar9 = -iVar5;
  }
  if (iVar2 < iVar9) {
    param_2[3] = (short)((iVar5 * 0x80) / 0x8c);
  }
  iVar2 = *param_4 - iVar7;
  if (iVar2 < 0) {
    iVar2 = iVar7 - *param_4;
  }
  iVar5 = (iVar2 >> 2) + 2;
  iVar2 = param_4[1] - iVar8;
  if (iVar2 < 0) {
    iVar2 = iVar8 - param_4[1];
  }
  iVar9 = (iVar2 >> 2) + 2;
  iVar2 = param_4[2] - iVar6;
  if (iVar2 < 0) {
    iVar2 = iVar6 - param_4[2];
  }
  iVar2 = (iVar2 >> 2) + 2;
  if (iVar7 < *param_4) {
    *param_4 = *param_4 - (short)iVar5;
  }
  if (*param_4 < iVar7) {
    *param_4 = *param_4 + (short)iVar5;
  }
  if (iVar8 < param_4[1]) {
    param_4[1] = param_4[1] - (short)iVar9;
  }
  if (param_4[1] < iVar8) {
    param_4[1] = param_4[1] + (short)iVar9;
  }
  sVar1 = (short)iVar2;
  if (iVar6 < param_4[2]) {
    param_4[2] = param_4[2] - sVar1;
  }
  if (param_4[2] < iVar6) {
    param_4[2] = param_4[2] + sVar1;
  }
  iVar3 = *param_4 - iVar7;
  if (iVar3 < 0) {
    if (iVar7 - *param_4 < iVar5) {
      *param_4 = (short)iVar7;
    }
  }
  else if (iVar3 < iVar5) {
    *param_4 = (short)iVar7;
  }
  iVar5 = param_4[1] - iVar8;
  if (iVar5 < 0) {
    if (iVar8 - param_4[1] < iVar9) {
      param_4[1] = (short)iVar8;
    }
  }
  else if (iVar5 < iVar9) {
    param_4[1] = (short)iVar8;
  }
  iVar5 = param_4[2] - iVar6;
  if (iVar5 < 0) {
    iVar5 = iVar6 - param_4[2];
  }
  if (iVar5 < iVar2) {
    param_4[2] = (short)iVar6;
  }
  iVar2 = 0;
  if (iVar10 < -0x800) {
    iVar2 = (iVar10 + 0x800) * -2;
  }
  if (param_4[4] < iVar2) {
    param_4[4] = param_4[4] + 0x80;
  }
  if (iVar2 < param_4[4]) {
    param_4[4] = param_4[4] + -0x80;
  }
  param_4[3] = (short)(param_2[3] + 0x1000 >> 1);
  *param_2 = *param_2 + (short)(iVar8 >> 3);
  param_2[1] = param_2[1] + (short)(iVar6 >> 2);
  param_2[2] = param_2[2] + (short)(iVar7 >> 5);
  param_2[3] = param_2[3] + (short)(iVar10 >> 5);
  if ((int)*param_2 < -iVar13) {
    *param_2 = (short)-iVar13;
  }
  if (iVar13 < *param_2) {
    *param_2 = (short)iVar13;
  }
  if ((int)param_2[1] < -iVar11) {
    param_2[1] = (short)-iVar11;
  }
  if (iVar11 < param_2[1]) {
    param_2[1] = (short)iVar11;
  }
  if ((int)param_2[2] < -iVar12) {
    param_2[2] = (short)-iVar12;
  }
  if (iVar12 < param_2[2]) {
    param_2[2] = (short)iVar12;
  }
  if (param_2[3] < -0x1000) {
    param_2[3] = -0x1000;
  }
  if (0x1000 < param_2[3]) {
    param_2[3] = 0x1000;
  }
  *(short *)(param_3 + 4) = *param_2;
  *(short *)(param_3 + 6) = param_2[1];
  *(short *)(param_3 + 8) = param_2[2];
  *(short *)(param_3 + 0xe) = param_2[3];
  return;
}



/* 8006d678 */
/* upstream candidate. Purpose unresolved */


void resident_controls_ground_result_8006d678(int param_1,short *param_2,int param_3,short *param_4)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  
  if (*(int *)(param_1 + 8) < 0) {
    if (*(int *)(iGp000002ec + 4) == 0) {
      iVar2 = (int)*(short *)(*piGp000002e8 + 0x1c);
      if (iVar2 < 0) {
        iVar2 = -iVar2;
      }
      if (iVar2 < 0x223) goto LAB_8006d70c;
    }
    if (*(int *)(iGp00000520 + 4) == 0x1000000) {
      resident_controls_level_80073b18();
    }
    else {
      resident_controls_hold_8007407c();
    }
  }
  else {
LAB_8006d70c:
    iVar10 = 0;
    iVar7 = 0;
    iVar2 = 0;
    uVar5 = *(uint *)(param_1 + 8);
    iVar9 = 0;
    if ((*(uint *)(param_1 + 0x18) & 1) == 0) {
      if ((uVar5 & 0x800000) != 0) {
        iVar9 = 0x1000;
      }
      iVar13 = 0x1000;
      if ((uVar5 & 0x1000000) != 0) {
        iVar9 = iVar9 + -0x1000;
      }
    }
    else {
      iVar9 = *(int *)(param_1 + 0x1c);
      iVar13 = iVar9;
      if (iVar9 < 0) {
        iVar13 = -iVar9;
      }
    }
    if ((*(uint *)(param_1 + 0x18) & 4) == 0) {
      if ((uVar5 & 0x20000000) != 0) {
        iVar2 = -0x1000;
      }
      iVar11 = 0x1000;
      if ((uVar5 & 0x40000000) != 0) {
        iVar2 = iVar2 + 0x1000;
      }
    }
    else {
      iVar2 = *(int *)(param_1 + 0x24);
      iVar11 = iVar2;
      if (iVar2 < 0) {
        iVar11 = -iVar2;
      }
    }
    if ((*(uint *)(param_1 + 0x18) & 2) == 0) {
      if ((uVar5 & 0x2000000) != 0) {
        iVar7 = -0x1000;
      }
      iVar12 = 0x1000;
      if ((uVar5 & 0x4000000) != 0) {
        iVar7 = iVar7 + 0x1000;
      }
    }
    else {
      iVar7 = *(int *)(param_1 + 0x20);
      iVar12 = iVar7;
      if (iVar7 < 0) {
        iVar12 = -iVar7;
      }
    }
    if ((*(uint *)(param_1 + 0x18) & 8) == 0) {
      if ((uVar5 & 0x8000000) != 0) {
        iVar10 = 0x1000;
      }
      if ((uVar5 & 0x10000000) != 0) {
        iVar10 = iVar10 + -0x1000;
      }
    }
    else {
      iVar10 = *(int *)(param_1 + 0x28);
    }
    iVar6 = (int)*param_2;
    iVar3 = iVar9;
    if (iVar9 < 0) {
      iVar3 = -iVar9;
    }
    iVar8 = iVar6;
    if (iVar6 < 0) {
      iVar8 = -iVar6;
    }
    if (iVar3 < iVar8) {
      *param_2 = (short)((iVar6 << 7) / 0xdc);
    }
    iVar6 = (int)param_2[1];
    iVar3 = iVar2;
    if (iVar2 < 0) {
      iVar3 = -iVar2;
    }
    iVar8 = iVar6;
    if (iVar6 < 0) {
      iVar8 = -iVar6;
    }
    if (iVar3 < iVar8) {
      param_2[1] = (short)((iVar6 << 7) / 0xdc);
    }
    iVar6 = (int)param_2[2];
    iVar3 = iVar7;
    if (iVar7 < 0) {
      iVar3 = -iVar7;
    }
    iVar8 = iVar6;
    if (iVar6 < 0) {
      iVar8 = -iVar6;
    }
    if (iVar3 < iVar8) {
      param_2[2] = (short)((iVar6 << 7) / 0xdc);
    }
    iVar6 = (int)param_2[3];
    iVar3 = iVar10;
    if (iVar10 < 0) {
      iVar3 = -iVar10;
    }
    iVar8 = iVar6;
    if (iVar6 < 0) {
      iVar8 = -iVar6;
    }
    if (iVar3 < iVar8) {
      param_2[3] = (short)((iVar6 * 0x80) / 0x8c);
    }
    iVar3 = *param_4 - iVar7;
    if (iVar3 < 0) {
      iVar3 = iVar7 - *param_4;
    }
    iVar6 = (iVar3 >> 2) + 2;
    iVar3 = param_4[1] - iVar9;
    if (iVar3 < 0) {
      iVar3 = iVar9 - param_4[1];
    }
    iVar8 = (iVar3 >> 2) + 2;
    iVar3 = param_4[2] - iVar2;
    if (iVar3 < 0) {
      iVar3 = iVar2 - param_4[2];
    }
    iVar3 = (iVar3 >> 2) + 2;
    if (iVar7 < *param_4) {
      *param_4 = *param_4 - (short)iVar6;
    }
    if (*param_4 < iVar7) {
      *param_4 = *param_4 + (short)iVar6;
    }
    if (iVar9 < param_4[1]) {
      param_4[1] = param_4[1] - (short)iVar8;
    }
    if (param_4[1] < iVar9) {
      param_4[1] = param_4[1] + (short)iVar8;
    }
    sVar1 = (short)iVar3;
    if (iVar2 < param_4[2]) {
      param_4[2] = param_4[2] - sVar1;
    }
    if (param_4[2] < iVar2) {
      param_4[2] = param_4[2] + sVar1;
    }
    iVar4 = *param_4 - iVar7;
    if (iVar4 < 0) {
      if (iVar7 - *param_4 < iVar6) {
        *param_4 = (short)iVar7;
      }
    }
    else if (iVar4 < iVar6) {
      *param_4 = (short)iVar7;
    }
    iVar6 = param_4[1] - iVar9;
    if (iVar6 < 0) {
      if (iVar9 - param_4[1] < iVar8) {
        param_4[1] = (short)iVar9;
      }
    }
    else if (iVar6 < iVar8) {
      param_4[1] = (short)iVar9;
    }
    iVar6 = param_4[2] - iVar2;
    if (iVar6 < 0) {
      iVar6 = iVar2 - param_4[2];
    }
    if (iVar6 < iVar3) {
      param_4[2] = (short)iVar2;
    }
    iVar3 = 0;
    if (iVar10 < -0x800) {
      iVar3 = (iVar10 + 0x800) * -2;
    }
    if (param_4[4] < iVar3) {
      param_4[4] = param_4[4] + 0x80;
    }
    if (iVar3 < param_4[4]) {
      param_4[4] = param_4[4] + -0x80;
    }
    param_4[3] = (short)(param_2[3] + 0x1000 >> 1);
    *param_2 = *param_2 + (short)(iVar9 >> 5);
    param_2[1] = param_2[1] + (short)(iVar2 >> 5);
    param_2[2] = param_2[2] + (short)(iVar7 >> 5);
    param_2[3] = param_2[3] + (short)(iVar10 >> 5);
    if ((int)*param_2 < -iVar13) {
      *param_2 = (short)-iVar13;
    }
    if (iVar13 < *param_2) {
      *param_2 = (short)iVar13;
    }
    if ((int)param_2[1] < -iVar11) {
      param_2[1] = (short)-iVar11;
    }
    if (iVar11 < param_2[1]) {
      param_2[1] = (short)iVar11;
    }
    if ((int)param_2[2] < -iVar12) {
      param_2[2] = (short)-iVar12;
    }
    if (iVar12 < param_2[2]) {
      param_2[2] = (short)iVar12;
    }
    if (param_2[3] < -0x1000) {
      param_2[3] = -0x1000;
    }
    if (0x1000 < param_2[3]) {
      param_2[3] = 0x1000;
    }
    *(short *)(param_3 + 0xe) = param_2[3];
    *(short *)(param_3 + 4) = *param_2;
    if ((*(uint *)(iGp000002ec + 0x120) & 4) == 0) {
      *(short *)(param_3 + 6) = param_2[1];
      *(short *)(param_3 + 8) = param_2[2];
    }
    else {
      *(short *)(param_3 + 6) = param_2[2];
      iVar2 = (uint)(ushort)param_2[1] + ((int)((uint)(ushort)param_2[2] << 0x10) >> 0x15);
      *(short *)(param_3 + 8) = (short)iVar2;
      if (0x1000 < iVar2 * 0x10000 >> 0x10) {
        *(undefined2 *)(param_3 + 8) = 0x1000;
      }
      if (*(short *)(param_3 + 8) < -0x1000) {
        *(undefined2 *)(param_3 + 8) = 0xf000;
      }
      iVar2 = *piGp000002e8;
      if (0xc < *(short *)(iVar2 + 0x1c)) {
        *(short *)(iVar2 + 0x1c) = *(short *)(iVar2 + 0x1c) + -0xc;
      }
      if (*(short *)(iVar2 + 0x1c) < -0xc) {
        *(short *)(iVar2 + 0x1c) = *(short *)(iVar2 + 0x1c) + 0xc;
      }
    }
  }
  return;
}



/* 8006dd5c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Removing unreachable block (ram,0x8006e158) */
/* WARNING: Removing unreachable block (ram,0x8006e0c8) */
/* WARNING: Removing unreachable block (ram,0x8006df9c) */
/* WARNING: Removing unreachable block (ram,0x8006dfac) */
/* WARNING: Removing unreachable block (ram,0x8006dfb4) */
/* WARNING: Removing unreachable block (ram,0x8006e0d8) */
/* WARNING: Removing unreachable block (ram,0x8006e0e0) */
/* WARNING: Removing unreachable block (ram,0x8006e168) */
/* WARNING: Removing unreachable block (ram,0x8006e170) */

void resident_controls_novice_8006dd5c(int param_1,short *param_2,int param_3,short *param_4,int param_5,int *param_6,
                 int param_7)

{
  bool bVar1;
  bool bVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  short *psVar12;
  int iVar13;
  uint uVar14;
  int iVar15;
  int iVar16;
  
  iVar15 = 0x1000;
  iVar7 = 0;
  iVar13 = 0;
  iVar11 = 0;
  iVar9 = 0;
  uVar14 = *(uint *)(param_1 + 8);
  psVar12 = (short *)(param_5 + 0x18);
  if ((*(uint *)(param_1 + 0x18) & 2) == 0) {
    if ((uVar14 & 0x2000000) != 0) {
      iVar9 = -0x1000;
    }
    if ((uVar14 & 0x4000000) != 0) {
      iVar9 = iVar9 + 0x1000;
    }
  }
  else {
    iVar9 = *(int *)(param_1 + 0x20);
  }
  if ((*(uint *)(param_1 + 0x18) & 1) == 0) {
    if ((uVar14 & 0x800000) != 0) {
      iVar11 = 0x1000;
    }
    if ((uVar14 & 0x1000000) != 0) {
      iVar11 = iVar11 + -0x1000;
    }
  }
  else {
    iVar11 = *(int *)(param_1 + 0x1c);
  }
  iVar16 = iVar9;
  if (iVar9 < 0) {
    iVar16 = -iVar9;
  }
  iVar8 = (int)*(short *)(param_5 + 0x1c);
  iVar4 = (int)*psVar12;
  iVar5 = iVar8;
  if (iVar8 < 0) {
    iVar5 = -iVar8;
  }
  if (iVar4 < 0) {
    iVar4 = -iVar4;
  }
  iVar4 = 0x1000 - iVar4;
  iVar10 = 0;
  if (iVar16 < 0x800) {
    iVar16 = -iVar8 * (0x800 - iVar16);
    if (iVar16 < 0) {
      iVar16 = iVar16 + 0x7ff;
    }
    iVar16 = (iVar16 >> 0xb) * iVar4;
    iVar10 = iVar16 >> 0xc;
    if (iVar16 < 0) {
      iVar10 = iVar16 + 0xfff >> 0xc;
    }
  }
  if (0x800 < *(short *)(param_5 + 0x1c)) {
    iVar16 = (iVar5 + -0x800) * iVar4;
    if (iVar16 < 0) {
      iVar16 = iVar16 + 0xfff;
    }
    iVar10 = iVar10 - (iVar16 >> 0xc);
  }
  if (*(short *)(param_5 + 0x1c) < -0x800) {
    iVar4 = (iVar5 + -0x800) * iVar4;
    if (iVar4 < 0) {
      iVar4 = iVar4 + 0xfff;
    }
    iVar10 = iVar10 + (iVar4 >> 0xc);
  }
  iVar16 = iVar11;
  if (iVar11 < 0) {
    iVar16 = -iVar11;
  }
  iVar10 = iVar10 * (0x1000 - iVar16);
  if (iVar10 < 0) {
    iVar10 = iVar10 + 0xfff;
  }
  iVar5 = (int)*(short *)(param_5 + 0x1c);
  iVar16 = iVar5;
  if (iVar5 < 0) {
    iVar16 = -iVar5;
  }
  if (((iVar5 < 1) || (iVar9 < 1)) && ((-1 < iVar5 || (-1 < iVar9)))) {
    iVar16 = param_6[1];
    iVar5 = iVar9 * 0x1000;
  }
  else {
    iVar5 = 0x1000;
    if (0x3ff < iVar16) {
      iVar5 = 0x1000 - ((iVar16 + -0x400) * 0x1000) / 0x400;
    }
    if (0x1000 < iVar5) {
      iVar5 = 0x1000;
    }
    if (iVar5 < 0) {
      iVar5 = 0;
    }
    iVar16 = *param_6;
    iVar5 = iVar5 * iVar9;
  }
  if (iVar5 < 0) {
    iVar5 = iVar5 + 0xfff;
  }
  iVar4 = (iVar10 >> 0xc) + (iVar5 >> 0xc);
  iVar5 = (int)((uint)(ushort)(&DAT_800104ac)[*(ushort *)(param_5 + 0x1c) & 0x3fff] << 0x10) >> 0x12
  ;
  iVar9 = iVar5;
  if (0x1000 < iVar5) {
    iVar9 = 0x1000;
  }
  iVar9 = iVar9 * iVar16;
  if (iVar5 < -0x1000) {
    iVar9 = iVar16 * -0x1000;
  }
  if (iVar9 < 0) {
    iVar9 = iVar9 + 0xfff;
  }
  iVar9 = (iVar9 >> 0xc) * (int)*(short *)(param_7 + 0x4c);
  if (iVar9 < 0) {
    iVar9 = iVar9 + 0xfff;
  }
  *(short *)(param_5 + 0x1a) = *(short *)(param_5 + 0x1a) + (short)(iVar9 >> 0xc);
  iVar9 = (int)*(short *)(param_5 + 0x1c);
  if (iVar9 < 0) {
    iVar9 = -iVar9;
  }
  iVar16 = 0x1000;
  if (0x7ff < iVar9) {
    iVar16 = 0x1000 - ((iVar9 + -0x800) * 0x1000) / 0x800;
  }
  iVar16 = iVar16 * iVar11;
  if (iVar9 < 0x1000) {
    if (iVar16 < 0) {
      iVar16 = iVar16 + 0xfff;
    }
    iVar16 = iVar16 >> 0xc;
  }
  else {
    if (iVar16 < 0) {
      iVar16 = iVar16 + 0xfff;
    }
    iVar16 = -(iVar16 >> 0xc);
  }
  iVar5 = 0;
  if (0x7ff < iVar9) {
    iVar5 = ((iVar9 + -0x800) * 0x1000) / 0x800;
  }
  if (*(short *)(param_5 + 0x1c) < 0) {
    iVar8 = iVar11;
    if (iVar11 < 0) {
      iVar8 = -iVar11;
    }
    iVar5 = iVar5 * iVar8;
  }
  else {
    iVar8 = iVar11;
    if (iVar11 < 0) {
      iVar8 = -iVar11;
    }
    iVar5 = -iVar5 * iVar8;
  }
  if (iVar5 < 0) {
    iVar5 = iVar5 + 0xfff;
  }
  iVar8 = (int)*psVar12;
  if (iVar8 < 0) {
    iVar8 = -iVar8;
  }
  iVar5 = (iVar5 >> 0xc) * (0x1000 - iVar8);
  if (iVar9 < 0x1000) {
    if (iVar5 < 0) {
      iVar5 = iVar5 + 0xfff;
    }
    iVar4 = iVar4 + (iVar5 >> 0xc);
  }
  iVar5 = (int)*psVar12;
  if (iVar11 < 0) {
    iVar11 = -iVar11;
  }
  if (iVar5 < 0) {
    iVar5 = -iVar5;
  }
  iVar5 = iVar5 * iVar11;
  if (iVar5 < 0) {
    iVar5 = iVar5 + 0xfff;
  }
  iVar11 = param_6[1];
  if (0x1000 < iVar9) {
    iVar11 = -iVar11;
  }
  iVar11 = iVar11 * *(short *)(param_7 + 0x4c);
  if (iVar11 < 0) {
    iVar11 = iVar11 + 0xfff;
  }
  iVar11 = (iVar11 >> 0xc) * (iVar5 >> 0xc);
  if (iVar11 < 0) {
    iVar11 = iVar11 + 0xfff;
  }
  iVar9 = iVar16;
  if (iVar16 < 0) {
    iVar9 = -iVar16;
  }
  *psVar12 = *psVar12 + (short)(iVar11 >> 0xc);
  iVar11 = iVar4;
  if (iVar4 < 0) {
    iVar11 = -iVar4;
  }
  if ((*(uint *)(param_1 + 0x18) & 4) == 0) {
    if ((uVar14 & 0x20000000) != 0) {
      iVar13 = -0x1000;
    }
    bVar1 = iVar13 < 0x1001;
    if ((uVar14 & 0x40000000) != 0) {
      iVar13 = iVar13 + 0x1000;
      bVar1 = iVar13 < 0x1001;
    }
  }
  else {
    iVar13 = *(int *)(param_1 + 0x24);
    iVar15 = iVar13;
    if (iVar13 < 0) {
      iVar15 = -iVar13;
    }
    bVar1 = iVar13 < 0x1001;
  }
  bVar2 = iVar13 < -0x1000;
  if (!bVar1) {
    iVar13 = 0x1000;
  }
  if (bVar1 && bVar2) {
    iVar13 = -0x1000;
  }
  iVar5 = iVar15;
  if (0x1000 < iVar15) {
    iVar5 = 0x1000;
  }
  if (iVar15 < -0x1000) {
    iVar5 = -0x1000;
  }
  if ((*(uint *)(param_1 + 0x18) & 8) == 0) {
    if ((uVar14 & 0x8000000) != 0) {
      iVar7 = 0x1000;
    }
    if ((uVar14 & 0x10000000) != 0) {
      iVar7 = iVar7 + -0x1000;
    }
  }
  else {
    iVar7 = *(int *)(param_1 + 0x28);
  }
  iVar8 = (int)*param_2;
  iVar15 = iVar16;
  if (iVar16 < 0) {
    iVar15 = -iVar16;
  }
  iVar10 = iVar8;
  if (iVar8 < 0) {
    iVar10 = -iVar8;
  }
  if (iVar15 < iVar10) {
    *param_2 = (short)((iVar8 << 7) / 200);
  }
  iVar8 = (int)param_2[1];
  iVar15 = iVar13;
  if (iVar13 < 0) {
    iVar15 = -iVar13;
  }
  iVar10 = iVar8;
  if (iVar8 < 0) {
    iVar10 = -iVar8;
  }
  if (iVar15 < iVar10) {
    param_2[1] = (short)((iVar8 << 7) / 200);
  }
  iVar8 = (int)param_2[2];
  iVar15 = iVar4;
  if (iVar4 < 0) {
    iVar15 = -iVar4;
  }
  iVar10 = iVar8;
  if (iVar8 < 0) {
    iVar10 = -iVar8;
  }
  if (iVar15 < iVar10) {
    param_2[2] = (short)((iVar8 << 7) / 200);
  }
  iVar8 = (int)param_2[3];
  iVar15 = iVar7;
  if (iVar7 < 0) {
    iVar15 = -iVar7;
  }
  iVar10 = iVar8;
  if (iVar8 < 0) {
    iVar10 = -iVar8;
  }
  if (iVar15 < iVar10) {
    param_2[3] = (short)((iVar8 * 0x80) / 0x8c);
  }
  iVar15 = *param_4 - iVar4;
  if (iVar15 < 0) {
    iVar15 = iVar4 - *param_4;
  }
  iVar8 = (iVar15 >> 2) + 2;
  iVar15 = param_4[1] - iVar16;
  if (iVar15 < 0) {
    iVar15 = iVar16 - param_4[1];
  }
  iVar10 = (iVar15 >> 2) + 2;
  iVar15 = param_4[2] - iVar13;
  if (iVar15 < 0) {
    iVar15 = iVar13 - param_4[2];
  }
  iVar15 = (iVar15 >> 2) + 2;
  if (iVar4 < *param_4) {
    *param_4 = *param_4 - (short)iVar8;
  }
  if (*param_4 < iVar4) {
    *param_4 = *param_4 + (short)iVar8;
  }
  if (iVar16 < param_4[1]) {
    param_4[1] = param_4[1] - (short)iVar10;
  }
  if (param_4[1] < iVar16) {
    param_4[1] = param_4[1] + (short)iVar10;
  }
  sVar3 = (short)iVar15;
  if (iVar13 < param_4[2]) {
    param_4[2] = param_4[2] - sVar3;
  }
  if (param_4[2] < iVar13) {
    param_4[2] = param_4[2] + sVar3;
  }
  iVar6 = *param_4 - iVar4;
  if (iVar6 < 0) {
    if (iVar4 - *param_4 < iVar8) {
      *param_4 = (short)iVar4;
    }
  }
  else if (iVar6 < iVar8) {
    *param_4 = (short)iVar4;
  }
  iVar8 = param_4[1] - iVar16;
  if (iVar8 < 0) {
    if (iVar16 - param_4[1] < iVar10) {
      param_4[1] = (short)iVar16;
    }
  }
  else if (iVar8 < iVar10) {
    param_4[1] = (short)iVar16;
  }
  iVar8 = param_4[2] - iVar13;
  if (iVar8 < 0) {
    iVar8 = iVar13 - param_4[2];
  }
  if (iVar8 < iVar15) {
    param_4[2] = (short)iVar13;
  }
  iVar15 = 0;
  if (iVar7 < -0x800) {
    iVar15 = (iVar7 + 0x800) * -2;
  }
  if (param_4[4] < iVar15) {
    param_4[4] = param_4[4] + 0x80;
  }
  if (iVar15 < param_4[4]) {
    param_4[4] = param_4[4] + -0x80;
  }
  param_4[3] = (short)(param_2[3] + 0x1000 >> 1);
  *param_2 = *param_2 + (short)(iVar16 >> 3);
  param_2[1] = param_2[1] + (short)(iVar13 >> 2);
  param_2[2] = param_2[2] + (short)(iVar4 >> 5);
  param_2[3] = param_2[3] + (short)(iVar7 >> 5);
  if ((int)*param_2 < -iVar9) {
    *param_2 = (short)-iVar9;
  }
  if (iVar9 < *param_2) {
    *param_2 = (short)iVar9;
  }
  if ((int)param_2[1] < -iVar5) {
    param_2[1] = (short)-iVar5;
  }
  if (iVar5 < param_2[1]) {
    param_2[1] = (short)iVar5;
  }
  if ((int)param_2[2] < -iVar11) {
    param_2[2] = (short)-iVar11;
  }
  if (iVar11 < param_2[2]) {
    param_2[2] = (short)iVar11;
  }
  if (param_2[3] < -0x1000) {
    param_2[3] = -0x1000;
  }
  if (0x1000 < param_2[3]) {
    param_2[3] = 0x1000;
  }
  *(short *)(param_3 + 4) = *param_2;
  *(short *)(param_3 + 6) = param_2[1];
  *(short *)(param_3 + 8) = param_2[2];
  *(short *)(param_3 + 0xe) = param_2[3];
  return;
}



/* 8006e7e0 */
/* upstream candidate. Purpose unresolved */


void resident_distance_scale_vector_8006e7e0(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  if (param_1 < 0x15000) {
    param_1 = param_1 / 0x15;
  }
  else {
    param_1 = 0x1000;
  }
  iVar1 = *(short *)(param_2 + 4) * param_1;
  iVar2 = *(short *)(param_2 + 6) * param_1;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xfff;
  }
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xfff;
  }
  param_1 = *(short *)(param_2 + 8) * param_1;
  if (param_1 < 0) {
    param_1 = param_1 + 0xfff;
  }
  *(short *)(param_2 + 4) = (short)(iVar1 >> 0xc);
  *(short *)(param_2 + 6) = (short)(iVar2 >> 0xc);
  *(short *)(param_2 + 8) = (short)(param_1 >> 0xc);
  return;
}



/* 8006e874 */
/* upstream candidate. Purpose unresolved */


void resident_distance_scale_angles_8006e874(int param_1,short *param_2)

{
  int iVar1;
  int iVar2;
  
  if (param_1 < 0x15000) {
    param_1 = param_1 / 0x15;
  }
  else {
    param_1 = 0x1000;
  }
  iVar1 = param_2[1] * param_1;
  iVar2 = param_2[2] * param_1;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xfff;
  }
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xfff;
  }
  param_1 = *param_2 * param_1;
  if (param_1 < 0) {
    param_1 = param_1 + 0xfff;
  }
  param_2[1] = (short)(iVar1 >> 0xc);
  param_2[2] = (short)(iVar2 >> 0xc);
  *param_2 = (short)(param_1 >> 0xc);
  return;
}



/* 8006e908 */
/* upstream candidate. invokes trap */


int resident_flight_thrust_8006e908(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7
                )

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  
  bVar1 = param_2 < param_1;
  if (param_1 < 0) {
    param_1 = 0;
    bVar1 = param_2 < 0;
  }
  bVar2 = param_3 < param_1;
  if (bVar1) {
    bVar2 = param_3 < param_2;
    param_1 = param_2;
  }
  if (bVar2) {
    iVar3 = (param_1 - param_3) * 0x1000;
    param_2 = param_2 - param_3;
    if (param_2 == 0) {
      trap(0x1c00);
    }
    if ((param_2 == -1) && (iVar3 == -0x80000000)) {
      trap(0x1800);
    }
    iVar3 = (iVar3 / param_2 >> 1) + 0x800;
  }
  else {
    if (param_3 == 0) {
      trap(0x1c00);
    }
    if ((param_3 == -1) && (param_1 << 0xc == -0x80000000)) {
      trap(0x1800);
    }
    iVar3 = (param_1 << 0xc) / param_3 >> 1;
  }
  iVar4 = iVar3;
  if (0x1000 < iVar3) {
    iVar4 = 0x1000;
  }
  if (iVar3 < -0x1000) {
    iVar4 = -0x1000;
  }
  iVar4 = (param_4 + 0x1000 >> 1) - iVar4;
  if (0 < iVar4) {
    param_7 = param_6;
  }
  param_7 = param_7 * iVar4;
  if (param_7 < 0) {
    param_7 = param_7 + 0xfff;
  }
  param_5 = param_5 >> 0xc;
  if (param_5 < -0xd626) {
    param_5 = -0xd626;
  }
  iVar3 = (param_7 >> 0xc) * ((param_5 * 0xb33) / 0xd626 + 0x1000);
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xfff;
  }
  return iVar3 >> 0xc;
}



/* 8006ea88 */
/* upstream candidate. invokes trap */


int resident_flight_envelope_8006ea88(int param_1,undefined4 param_2,int param_3,int *param_4,int *param_5,int *param_6)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  
  param_1 = param_1 >> 0xc;
  iVar4 = *(int *)(param_3 + 0x2c);
  iVar7 = *(int *)(param_3 + 0x30);
  iVar6 = *(int *)(param_3 + 0x34);
  iVar5 = *(int *)(param_3 + 0x38);
  iVar8 = *(int *)(param_3 + 0x44);
  bVar1 = param_1 < iVar4;
  if (0 < param_1) {
    param_1 = 0;
    bVar1 = 0 < iVar4;
  }
  if (bVar1) {
    param_1 = iVar4;
  }
  iVar3 = (param_1 - iVar4) * -0x4000;
  iVar9 = iVar3 / iVar4;
  if (iVar4 == 0) {
    trap(0x1c00);
  }
  if ((iVar4 == -1) && (iVar3 == -0x80000000)) {
    trap(0x1800);
  }
  iVar3 = *(int *)(param_3 + 0x3c) - iVar6;
  uVar10 = (param_1 << 0xe) / iVar4;
  if (iVar4 == 0) {
    trap(0x1c00);
  }
  if ((iVar4 == -1) && (param_1 << 0xe == -0x80000000)) {
    trap(0x1800);
  }
  iVar2 = iVar7 - iVar5 >> 2;
  iVar3 = (iVar3 * iVar9 >> 0xe) + iVar6 +
          ((int)*(short *)((int)&DAT_800104ac + (iVar9 * 5 >> 2 & 0x7ffeU)) * (iVar3 >> 2) >> 0xd);
  iVar2 = (((int)(iVar2 * uVar10) >> 0xc) + iVar5) -
          (*(short *)((int)&DAT_800104ac + (uVar10 & 0x7ffe)) * iVar2 >> 0xe);
  iVar9 = iVar2 + (*(int *)(param_3 + 0x40) - iVar5);
  iVar5 = iVar4 >> 2;
  if (iVar9 < iVar3) {
    iVar3 = iVar9;
  }
  iVar4 = (param_1 - (iVar4 - iVar5)) * 0x1000;
  if (iVar5 == 0) {
    trap(0x1c00);
  }
  if ((iVar5 == -1) && (iVar4 == -0x80000000)) {
    trap(0x1800);
  }
  *param_4 = iVar2;
  *param_6 = iVar3;
  *param_5 = ((int)(((iVar7 + iVar6 >> 1) - iVar8 >> 2) * uVar10) >> 0xc) + iVar8;
  iVar4 = 0x1000 - iVar4 / iVar5;
  if (0x1000 < iVar4) {
    iVar4 = 0x1000;
  }
  if (iVar4 < 0) {
    iVar4 = 0;
  }
  return iVar4;
}



/* 8006ec70 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Removing unreachable block (ram,0x8006edd4) */
/* WARNING: Removing unreachable block (ram,0x8006ed08) */
/* WARNING: Removing unreachable block (ram,0x8006ecc0) */
/* WARNING: Removing unreachable block (ram,0x8006ecd0) */
/* WARNING: Removing unreachable block (ram,0x8006ecd8) */
/* WARNING: Removing unreachable block (ram,0x8006ed18) */
/* WARNING: Removing unreachable block (ram,0x8006ed20) */
/* WARNING: Removing unreachable block (ram,0x8006ede4) */
/* WARNING: Removing unreachable block (ram,0x8006edec) */

int resident_speed_limits_8006ec70(int param_1,int *param_2,int *param_3,int *param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  param_1 = param_1 >> 0xc;
  if (0 < param_1) {
    param_1 = 0;
  }
  iVar1 = param_1 + 50000;
  if (param_1 < -50000) {
    param_1 = -50000;
    iVar1 = 0;
  }
  iVar1 = (iVar1 * -0x4000) / -50000;
  uVar4 = (param_1 << 0xe) / -50000;
  iVar1 = (iVar1 * 0x7000 >> 0xe) + 0x52000 +
          (*(short *)((int)&DAT_800104ac + (iVar1 * 5 >> 2 & 0x7ffeU)) * 0x1c00 >> 0xd);
  iVar3 = (((int)(uVar4 * 0xb800) >> 0xc) + 0xd000) -
          (*(short *)((int)&DAT_800104ac + (uVar4 & 0x7ffe)) * 0xb800 >> 0xe);
  iVar2 = iVar3 + 0x4a000;
  if (iVar2 < iVar1) {
    iVar1 = iVar2;
  }
  *param_2 = iVar3;
  *param_4 = iVar1;
  *param_3 = ((int)(uVar4 * 0xa200) >> 0xc) + 0x1e000;
  iVar1 = 0x1000 - ((param_1 + 0x927c) * 0x1000) / -0x30d4;
  if (0x1000 < iVar1) {
    iVar1 = 0x1000;
  }
  return iVar1;
}



/* 8006ee38 */
/* upstream candidate. invokes MulMatrix, gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl */


void resident_player_view_angles_8006ee38(int param_1,int param_2)

{
  uint uVar1;
  uint *puVar2;
  undefined2 uVar3;
  SVECTOR *r0;
  undefined *puVar4;
  undefined auStack_78 [16];
  MATRIX MStack_68;
  MATRIX MStack_48;
  undefined8 uStack_18;
  
  puVar4 = auStack_78;
  uVar1 = (int)&uStack_18 + 3U & 3;
  puVar2 = (uint *)(((int)&uStack_18 + 3U) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | DAT_800bce0c >> (3 - uVar1) * 8;
  uStack_18._0_4_ = DAT_800bce0c;
  uVar1 = (int)&uStack_18 + 7U & 3;
  puVar2 = (uint *)(((int)&uStack_18 + 7U) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | DAT_800bce10 >> (3 - uVar1) * 8;
  uStack_18._4_4_ = DAT_800bce10;
  resident_rot_matrix_yxz_t_800308f0(param_1 + 0x18,&MStack_68);
  resident_rot_matrix_yxz_80030778(param_2 + 0x40,&MStack_48);
  MulMatrix(&MStack_68,&MStack_48);
  r0 = (SVECTOR *)&uStack_18;
  gte_SetRotMatrix(&MStack_68);
  gte_ldv0(r0);
  gte_rtv0();
  gte_stlvnl((VECTOR *)(puVar4 + 0x50));
  uVar3 = resident_ratan2_80030d54(-*(int *)(puVar4 + 0x54),*(undefined4 *)(puVar4 + 0x58));
  *(undefined2 *)(param_2 + 0x38) = uVar3;
  uVar3 = resident_ratan2_80030d54(*(undefined4 *)(puVar4 + 0x50),*(undefined4 *)(puVar4 + 0x58));
  *(undefined2 *)(param_2 + 0x3a) = uVar3;
  *(undefined2 *)(param_2 + 0x3c) = 0;
  return;
}



/* 8006ef30 */
/* upstream candidate. invokes gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl, memset, trap */


/* WARNING: Removing unreachable block (ram,0x8006f8a8) */
/* WARNING: Removing unreachable block (ram,0x8006f8b8) */
/* WARNING: Removing unreachable block (ram,0x8006f8c0) */

void resident_flight_model_8006ef30(int param_1,undefined4 param_2,int *param_3,int param_4)

{
  bool bVar1;
  undefined2 uVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  undefined4 uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  undefined *puVar14;
  ushort *puVar15;
  int iVar16;
  int iVar17;
  undefined auStack_158 [40];
  uchar local_130 [24];
  MATRIX aMStack_118 [6];
  int local_44;
  
  puVar14 = auStack_158;
  local_44 = param_4 + 0x38;
  puVar15 = (ushort *)(param_1 + 0x18);
  memset(local_130,'\0',0x10);
  resident_rot_matrix_yxz_t_800308f0(puVar15,aMStack_118);
  gte_SetRotMatrix(aMStack_118);
  iVar12 = *(int *)(puVar14 + 0x158);
  *(short *)(puVar14 + 0x38) = (short)(-*(int *)(iVar12 + 0x38) >> 5);
  *(short *)(puVar14 + 0x3a) = (short)(-*(int *)(iVar12 + 0x3c) >> 5);
  *(short *)(puVar14 + 0x3c) = (short)(-*(int *)(iVar12 + 0x40) >> 5);
  gte_ldv0((SVECTOR *)(puVar14 + 0x38));
  gte_rtv0();
  gte_stlvnl((VECTOR *)(puVar14 + 0x60));
  iVar12 = *(int *)(puVar14 + 0x68);
  iVar6 = param_3[0xf];
  if (iVar12 < 0) {
    iVar12 = -iVar12;
  }
  *(int *)(puVar14 + 0x118) = iVar12 << 5;
  iVar3 = iVar6 << 6;
  if (iVar6 < iVar12 << 5) {
    iVar6 = *(int *)(puVar14 + 0x118);
    iVar12 = iVar3 / iVar6;
    if (iVar6 == 0) {
      trap(0x1c00);
    }
    if ((iVar6 == -1) && (iVar3 == -0x80000000)) {
      trap(0x1800);
    }
    iVar6 = *(int *)(*(int *)(puVar14 + 0x158) + 0x38) * iVar12;
    if (iVar6 < 0) {
      iVar6 = iVar6 + 0x3f;
    }
    iVar3 = *(int *)(*(int *)(puVar14 + 0x158) + 0x3c) * iVar12;
    *(int *)(*(int *)(puVar14 + 0x158) + 0x38) = iVar6 >> 6;
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0x3f;
    }
    iVar12 = *(int *)(*(int *)(puVar14 + 0x158) + 0x40) * iVar12;
    *(int *)(*(int *)(puVar14 + 0x158) + 0x3c) = iVar3 >> 6;
    if (iVar12 < 0) {
      iVar12 = iVar12 + 0x3f;
    }
    *(int *)(*(int *)(puVar14 + 0x158) + 0x40) = iVar12 >> 6;
    *(int *)(puVar14 + 0x118) = param_3[0xf];
  }
  *(undefined **)(puVar14 + 0x10) = puVar14 + 0x10c;
  *(undefined4 *)(puVar14 + 0x120) = 0;
  *(undefined **)(puVar14 + 0x14) = puVar14 + 0x110;
  iVar12 = -0x29d;
  uVar4 = resident_flight_envelope_8006ea88(*(undefined4 *)(*(int *)(puVar14 + 0x158) + 0xc),
                       *(undefined4 *)(puVar14 + 0x118),param_3,puVar14 + 0x108);
  iVar6 = *(int *)(puVar14 + 0x108);
  *(undefined4 *)(puVar14 + 0x11c) = uVar4;
  if (iVar6 < 0x1d000) {
    iVar6 = 0x1d000;
  }
  if (iVar6 == 0) {
    trap(0x1c00);
  }
  if ((iVar6 == -1) && (*(int *)(puVar14 + 0x118) << 0xb == -0x80000000)) {
    trap(0x1800);
  }
  iVar3 = (int)**(short **)(puVar14 + 0x114);
  if (iVar3 < 0) {
    iVar9 = param_3[0x15];
    if (iVar3 < iVar9) {
      iVar3 = iVar9;
    }
    iVar5 = param_3[0x17];
  }
  else {
    iVar9 = param_3[0x16];
    if (iVar9 < iVar3) {
      iVar3 = iVar9;
    }
    iVar5 = param_3[0x18];
  }
  iVar3 = (iVar5 + -0x1000) * iVar3;
  if (iVar9 == 0) {
    trap(0x1c00);
  }
  if ((iVar9 == -1) && (iVar3 == -0x80000000)) {
    trap(0x1800);
  }
  iVar3 = iVar3 / iVar9 + 0x1000;
  iVar6 = ((*(int *)(puVar14 + 0x118) << 0xb) / iVar6) * 2 * iVar3;
  if (iVar6 < 0) {
    iVar6 = iVar6 + 0xfff;
  }
  iVar6 = iVar6 >> 0xc;
  if (((0x2320 < iVar6 + iVar3) && (0x1800 < iVar6)) && (0x1400 < iVar3)) {
    *(uint *)(*(int *)(puVar14 + 0x164) + 0x10) =
         *(uint *)(*(int *)(puVar14 + 0x164) + 0x10) | 0x1000;
  }
  if (iVar6 < param_3[0x19]) {
    *(undefined4 *)(puVar14 + 0x120) = 0x1000;
    iVar3 = 0;
  }
  else {
    iVar3 = (iVar6 - param_3[0x19]) * param_3[0x1a];
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xfff;
    }
    iVar3 = iVar3 >> 0xc;
    if (0x1000 < iVar3) {
      iVar3 = (iVar3 + -0x1000) * param_3[0x1b];
      if (iVar3 < 0) {
        iVar3 = iVar3 + 0xfff;
      }
      iVar3 = (iVar3 >> 0xc) + 0x1000;
    }
    if (param_3[0x17] < iVar3) {
      iVar3 = param_3[0x17];
    }
    if (iVar6 - param_3[0x19] < 0x100) {
      *(int *)(puVar14 + 0x120) = (iVar6 - param_3[0x19]) * -0x10 + 0x1000;
    }
  }
  *(int *)(puVar14 + 0x124) = iVar3;
  if (0x1000 < iVar3) {
    *(undefined4 *)(puVar14 + 0x124) = 0x1000;
  }
  *(undefined2 *)(*(int *)(puVar14 + 0x164) + 0x4c) = *(undefined2 *)(puVar14 + 0x124);
  iVar9 = iVar6;
  if (0x1000 < iVar6) {
    iVar9 = 0x1000;
  }
  iVar5 = (int)(short)*puVar15;
  if (iVar5 < 0) {
    iVar5 = -iVar5;
  }
  iVar9 = (0x1000 - iVar5) * iVar9;
  if (iVar9 < 0) {
    iVar9 = iVar9 + 0xfff;
  }
  iVar10 = (int)(short)(&DAT_800104ac)[(puVar15[2] & 0x3fff) + 0x1000];
  iVar5 = iVar10;
  if (iVar10 < 0) {
    iVar5 = -iVar10;
  }
  if ((iVar5 < 0x401) && (bVar1 = iVar10 < 0, iVar10 = 0x400, bVar1)) {
    iVar10 = -0x400;
  }
  iVar5 = ((int)(short)(&DAT_800104ac)[puVar15[2] & 0x3fff] << 0xc) / iVar10;
  if (iVar10 == 0) {
    trap(0x1c00);
  }
  if ((iVar10 == -1) && ((int)(short)(&DAT_800104ac)[puVar15[2] & 0x3fff] << 0xc == -0x80000000)) {
    trap(0x1800);
  }
  if (iVar5 < 0) {
    iVar5 = -iVar5;
  }
  iVar5 = (iVar9 >> 0xc) * iVar5;
  if (iVar5 < 0) {
    iVar5 = iVar5 + 0xfff;
  }
  iVar5 = iVar5 >> 0xc;
  bVar1 = iVar6 < iVar5;
  if (0x1785 < iVar6) {
    iVar6 = 0x1785;
    bVar1 = 0x1785 < iVar5;
  }
  if ((bVar1) || (iVar9 = resident_length3_80083f40(iVar5,iVar9 >> 0xc,0), iVar6 < iVar9)) {
    iVar9 = iVar6;
  }
  resident_rot_matrix_yxz_80030778(puVar15,(MATRIX *)(puVar14 + 0x88));
  gte_SetRotMatrix((MATRIX *)(puVar14 + 0x88));
  iVar6 = iVar12 * *(int *)(puVar14 + 0x11c);
  if ((*(int *)(puVar14 + 0x11c) < 0x1000) && (iVar12 = iVar6 >> 0xc, iVar6 < 0)) {
    iVar12 = iVar6 + 0xfff >> 0xc;
  }
  iVar12 = iVar12 * iVar9;
  if (iVar12 < 0) {
    iVar12 = iVar12 + 0xfff;
  }
  *(undefined2 *)(puVar14 + 0x70) = 0;
  *(short *)(puVar14 + 0x72) = (short)(iVar12 >> 0xc);
  *(undefined2 *)(puVar14 + 0x74) = 0;
  gte_ldv0((SVECTOR *)(puVar14 + 0x70));
  gte_rtv0();
  gte_stlvnl((VECTOR *)(puVar14 + 0x78));
  iVar9 = *(int *)(puVar14 + 0x28);
  iVar12 = (0x1000 - *(int *)(puVar14 + 0x11c)) * 0x29d;
  iVar6 = *(int *)(puVar14 + 0x2c);
  iVar5 = *(int *)(puVar14 + 0x30);
  *(int *)(puVar14 + 0x28) = iVar9 + *(int *)(puVar14 + 0x78);
  *(int *)(puVar14 + 0x2c) = iVar6 + *(int *)(puVar14 + 0x7c);
  *(int *)(puVar14 + 0x30) = iVar5 + *(int *)(puVar14 + 0x80);
  if (iVar12 < 0) {
    iVar12 = iVar12 + 0xfff;
  }
  iVar12 = (iVar12 >> 0xc) + 0x29d;
  *(int *)(puVar14 + 0xac) = iVar12;
  *(undefined4 *)(puVar14 + 0xa8) = 0;
  *(undefined4 *)(puVar14 + 0xb0) = 0;
  *(int *)(puVar14 + 0x28) = iVar9 + *(int *)(puVar14 + 0x78);
  *(int *)(puVar14 + 0x2c) = iVar6 + *(int *)(puVar14 + 0x7c) + iVar12;
  *(int *)(puVar14 + 0x30) = iVar5 + *(int *)(puVar14 + 0x80);
  iVar6 = param_3[8];
  iVar12 = param_3[10];
  iVar5 = param_3[5];
  iVar10 = param_3[6];
  iVar13 = param_3[7];
  iVar9 = *(int *)(puVar14 + 0x120);
  *(int *)(puVar14 + 0x128) = param_3[9];
  if (iVar9 != 0) {
    iVar6 = iVar6 + iVar9;
    iVar12 = iVar12 + iVar9;
    if (0x1000 < iVar6) {
      iVar6 = 0x1000;
    }
    if (0x1000 < iVar12) {
      iVar12 = 0x1000;
    }
  }
  *(undefined2 *)(puVar14 + 0x70) = 0;
  *(undefined2 *)(puVar14 + 0x72) = 0;
  *(ushort *)(puVar14 + 0x74) = puVar15[2];
  resident_rot_matrix_yxz_80030778(puVar14 + 0x70,(MATRIX *)(puVar14 + 0x88));
  gte_SetRotMatrix((MATRIX *)(puVar14 + 0x88));
  gte_ldv0(*(SVECTOR **)(puVar14 + 0x114));
  gte_rtv0();
  gte_stlvnl((VECTOR *)(puVar14 + 0x78));
  if ((*(uint *)(*(int *)(puVar14 + 0x164) + 4) & 0xc108) != 0) {
    iVar6 = iVar6 >> 2;
  }
  iVar6 = *(int *)(puVar14 + 0x78) * iVar6;
  if (iVar6 < 0) {
    iVar6 = iVar6 + 0xfff;
  }
  iVar9 = *(int *)(puVar14 + 0x7c) * *(int *)(puVar14 + 0x128);
  if (iVar9 < 0) {
    iVar9 = iVar9 + 0xfff;
  }
  iVar12 = *(int *)(puVar14 + 0x80) * iVar12;
  if (iVar12 < 0) {
    iVar12 = iVar12 + 0xfff;
  }
  iVar16 = iVar6 >> 0xc;
  if (iVar6 >> 0xc < -iVar5) {
    iVar16 = -iVar5;
  }
  if (iVar5 < iVar16) {
    iVar16 = iVar5;
  }
  iVar6 = iVar9 >> 0xc;
  if (iVar9 >> 0xc < -iVar10) {
    iVar6 = -iVar10;
  }
  if (iVar10 < iVar6) {
    iVar6 = iVar10;
  }
  iVar9 = iVar12 >> 0xc;
  if (iVar12 >> 0xc < -iVar13) {
    iVar9 = -iVar13;
  }
  if (iVar13 < iVar9) {
    iVar9 = iVar13;
  }
  if ((~*(uint *)(*(int *)(puVar14 + 0x164) + 0x10) & 2) != 0) {
    *puVar15 = *puVar15 + (short)iVar16;
    puVar15[2] = puVar15[2] + (short)iVar9;
    puVar15[1] = puVar15[1] + (short)iVar6;
  }
  if (((*(int *)(puVar14 + 0x120) != 0) && ((~*(uint *)(*(int *)(puVar14 + 0x164) + 0x10) & 1) != 0)
      ) && ((~*(uint *)(*(int *)(puVar14 + 0x164) + 0x10) & 10) == 10)) {
    iVar12 = *(int *)(puVar14 + 0x120) * -0x25;
    if (iVar12 < 0) {
      iVar12 = iVar12 + 0xfff;
    }
    if (-0x1000 - (iVar12 >> 0xc) < (int)(short)*puVar15) {
      *puVar15 = *puVar15 + (short)(iVar12 >> 0xc);
    }
  }
  iVar12 = *(int *)(puVar14 + 0x15c);
  if (*(short *)(iVar12 + 4) < 0) {
    iVar6 = param_3[1];
  }
  else {
    iVar6 = *param_3;
  }
  iVar9 = (int)**(short **)(puVar14 + 0x114) * (*(int *)(puVar14 + 0x118) >> 1);
  if (iVar9 < 0) {
    iVar9 = iVar9 + 0x1fff;
  }
  iVar9 = iVar9 >> 0xd;
  if (iVar9 < 0) {
    iVar9 = -iVar9;
  }
  iVar5 = iVar9 * 0xc78;
  if (0x3200 < iVar9) {
    iVar5 = 0x26f7000;
  }
  iVar9 = (int)*(short *)(*(int *)(puVar14 + 0x15c) + 4);
  if (iVar9 < 0) {
    iVar9 = -iVar9;
  }
  iVar5 = (0xc78 - iVar5 / 0x3200) * iVar9;
  if (iVar5 < 0) {
    iVar5 = iVar5 + 0xfff;
  }
  iVar5 = iVar6 * (iVar5 >> 0xc);
  if (iVar5 < 0) {
    iVar5 = iVar5 + 0xfff;
  }
  iVar10 = (int)*(short *)(*(int *)(puVar14 + 0x15c) + 8);
  if (iVar10 < 0) {
    iVar10 = -iVar10;
  }
  iVar13 = iVar9 + iVar10;
  iVar6 = iVar6 + (iVar5 >> 0xc);
  if (iVar13 == 0) {
    iVar5 = 0;
    iVar9 = 0;
  }
  else {
    iVar5 = (iVar9 << 0xc) / iVar13;
    if (iVar13 == 0) {
      trap(0x1c00);
    }
    if ((iVar13 == -1) && (iVar9 << 0xc == -0x80000000)) {
      trap(0x1800);
    }
    iVar9 = (iVar10 << 0xc) / iVar13;
    if (iVar13 == 0) {
      trap(0x1c00);
    }
    if ((iVar13 == -1) && (iVar10 << 0xc == -0x80000000)) {
      trap(0x1800);
    }
  }
  iVar5 = *(short *)(iVar12 + 4) * iVar5;
  iVar9 = *(short *)(iVar12 + 8) * iVar9;
  if (iVar5 < 0) {
    iVar5 = iVar5 + 0xfff;
  }
  if (iVar9 < 0) {
    iVar9 = iVar9 + 0xfff;
  }
  iVar5 = (iVar5 >> 0xc) * iVar3;
  if (iVar5 < 0) {
    iVar5 = iVar5 + 0xfff;
  }
  iVar9 = (iVar9 >> 0xc) * iVar3;
  if (iVar9 < 0) {
    iVar9 = iVar9 + 0xfff;
  }
  iVar12 = (int)*(short *)(iVar12 + 6) * (0x1000 - *(int *)(puVar14 + 0x120));
  if (iVar12 < 0) {
    iVar12 = iVar12 + 0xfff;
  }
  iVar5 = (iVar5 >> 0xc) * iVar6;
  if (iVar5 < 0) {
    iVar5 = iVar5 + 0xfff;
  }
  iVar12 = (iVar12 >> 0xc) * param_3[2];
  iVar5 = iVar5 >> 0xc;
  if (iVar12 < 0) {
    iVar12 = iVar12 + 0xfff;
  }
  iVar9 = (iVar9 >> 0xc) * param_3[3];
  iVar12 = iVar12 >> 0xc;
  if (iVar9 < 0) {
    iVar9 = iVar9 + 0xfff;
  }
  iVar13 = param_3[4];
  iVar10 = iVar5 * iVar13;
  iVar9 = iVar9 >> 0xc;
  if (iVar10 < 0) {
    iVar10 = iVar10 + 0xfff;
  }
  iVar16 = iVar12 * iVar13;
  iVar10 = (int)*(short *)(*(int *)(puVar14 + 0x164) + 0x30) + (iVar10 >> 0xc);
  iVar13 = iVar9 * iVar13;
  if (iVar16 < 0) {
    iVar16 = iVar16 + 0xfff;
  }
  iVar16 = (int)*(short *)(*(int *)(puVar14 + 0x164) + 0x32) + (iVar16 >> 0xc);
  if (iVar13 < 0) {
    iVar13 = iVar13 + 0xfff;
  }
  iVar13 = (int)*(short *)(*(int *)(puVar14 + 0x164) + 0x34) + (iVar13 >> 0xc);
  iVar11 = -iVar6;
  if ((-iVar6 <= iVar10) && (iVar11 = iVar6, iVar10 <= iVar6)) {
    iVar11 = iVar10;
  }
  iVar10 = param_3[2];
  iVar6 = -iVar10;
  if ((-iVar10 <= iVar16) && (iVar6 = iVar16, iVar10 < iVar16)) {
    iVar6 = iVar10;
  }
  iVar16 = param_3[3];
  iVar10 = -iVar16;
  if ((iVar13 < -iVar16) || (iVar10 = iVar16, iVar16 < iVar13)) {
    iVar13 = iVar10;
  }
  *(short *)(puVar14 + 0x20) = (short)iVar11;
  *(short *)(puVar14 + 0x22) = (short)iVar6;
  *(short *)(puVar14 + 0x24) = (short)iVar13;
  if (iVar3 < 0x1001) {
    iVar3 = param_3[4] * iVar3;
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xfff;
    }
    iVar3 = 0x1000 - (iVar3 >> 0xc);
    if (0xffc < iVar3) {
      iVar3 = 0xffc;
    }
  }
  else {
    iVar3 = 0x1000 - param_3[4];
  }
  iVar10 = iVar5;
  if (iVar5 < 0) {
    iVar10 = -iVar5;
  }
  iVar16 = iVar11;
  if (iVar11 < 0) {
    iVar16 = -iVar11;
  }
  iVar17 = iVar11 * iVar3;
  if (iVar10 < iVar16) {
    if (iVar17 < 0) {
      iVar17 = iVar17 + 0xfff;
    }
    iVar11 = iVar17 >> 0xc;
    iVar16 = iVar11;
    if (iVar11 < 0) {
      iVar16 = -iVar11;
    }
    if (iVar16 < iVar10) {
      iVar11 = iVar5;
    }
  }
  iVar5 = iVar12;
  if (iVar12 < 0) {
    iVar5 = -iVar12;
  }
  iVar10 = iVar6;
  if (iVar6 < 0) {
    iVar10 = -iVar6;
  }
  iVar16 = iVar6 * iVar3;
  if (iVar5 < iVar10) {
    if (iVar16 < 0) {
      iVar16 = iVar16 + 0xfff;
    }
    iVar6 = iVar16 >> 0xc;
    iVar10 = iVar6;
    if (iVar6 < 0) {
      iVar10 = -iVar6;
    }
    if (iVar10 < iVar5) {
      iVar6 = iVar12;
    }
  }
  iVar12 = iVar9;
  if (iVar9 < 0) {
    iVar12 = -iVar9;
  }
  iVar5 = iVar13;
  if (iVar13 < 0) {
    iVar5 = -iVar13;
  }
  if (iVar12 < iVar5) {
    iVar13 = iVar13 * iVar3;
    if (iVar13 < 0) {
      iVar13 = iVar13 + 0xfff;
    }
    iVar13 = iVar13 >> 0xc;
    iVar3 = iVar13;
    if (iVar13 < 0) {
      iVar3 = -iVar13;
    }
    if (iVar3 < iVar12) {
      iVar13 = iVar9;
    }
  }
  iVar12 = *(int *)(puVar14 + 0x11c);
  if (iVar12 < 0x1000) {
    if (iVar12 < 0x80) {
      iVar12 = 0x80;
    }
    iVar11 = iVar11 * iVar12;
    iVar6 = iVar6 * iVar12;
    if (iVar11 < 0) {
      iVar11 = iVar11 + 0xfff;
    }
    iVar11 = iVar11 >> 0xc;
    if (iVar6 < 0) {
      iVar6 = iVar6 + 0xfff;
    }
    iVar13 = iVar13 * iVar12;
    iVar6 = iVar6 >> 0xc;
    if (iVar13 < 0) {
      iVar13 = iVar13 + 0xfff;
    }
    iVar13 = iVar13 >> 0xc;
  }
  iVar12 = *(int *)(puVar14 + 0x164);
  uVar7 = *(uint *)(iVar12 + 4);
  *(short *)(iVar12 + 0x30) = (short)iVar11;
  *(short *)(iVar12 + 0x32) = (short)iVar6;
  *(short *)(iVar12 + 0x34) = (short)iVar13;
  iVar12 = param_3[0x12];
  if ((uVar7 & 8) == 0) {
    if ((uVar7 & 0x100) != 0) {
      *(undefined4 *)(puVar14 + 0x108) = 0x8000;
      *(undefined4 *)(puVar14 + 0x10c) = 0x19a00;
      *(undefined4 *)(puVar14 + 0x110) = 0x37000;
      goto LAB_8006fda0;
    }
    if ((uVar7 & 0xc000) == 0) goto LAB_8006fda0;
    uVar4 = 0x3c000;
    *(undefined4 *)(puVar14 + 0x108) = 0x1000;
    uVar8 = 0xf000;
  }
  else {
    uVar4 = 0x1a000;
    *(undefined4 *)(puVar14 + 0x108) = 0xa000;
    uVar8 = 0x10000;
  }
  *(undefined4 *)(puVar14 + 0x10c) = uVar8;
  *(undefined4 *)(puVar14 + 0x110) = uVar4;
  iVar12 = iVar12 >> 1;
LAB_8006fda0:
  if (*(int *)(puVar14 + 0x108) < 0) {
    *(undefined4 *)(puVar14 + 0x108) = 0;
  }
  if ((*(short *)(*(int *)(puVar14 + 0x15c) + 0xe) < 0) || (*(int *)(puVar14 + 0x124) < 0x1000)) {
    iVar6 = (int)*(short *)(*(int *)(puVar14 + 0x15c) + 0xe);
  }
  else {
    iVar6 = (int)**(short **)(puVar14 + 0x114);
    if (iVar6 < 0) {
      iVar6 = -iVar6;
    }
    iVar3 = (int)*(short *)(*(int *)(puVar14 + 0x15c) + 0xe) + iVar6 * 4;
    iVar6 = iVar3;
    if (iVar3 < -0x1000) {
      iVar6 = -0x1000;
    }
    if (0x1000 < iVar3) {
      iVar6 = 0x1000;
    }
  }
  uVar4 = *(undefined4 *)(*(int *)(puVar14 + 0x158) + 0xc);
  *(int *)(puVar14 + 0x14) = iVar12;
  *(int *)(puVar14 + 0x18) = iVar12;
  *(undefined4 *)(puVar14 + 0x10) = uVar4;
  iVar6 = resident_flight_thrust_8006e908(*(undefined4 *)(puVar14 + 0x118),*(undefined4 *)(puVar14 + 0x110),
                       *(undefined4 *)(puVar14 + 0x10c),iVar6);
  iVar12 = -0x2000;
  if ((-0x2001 < iVar6) && (iVar12 = 0x2000, iVar6 < 0x2001)) {
    iVar12 = iVar6;
  }
  iVar6 = param_3[0x13];
  if (0 < (int)((uint)*puVar15 << 0x10)) {
    iVar6 = (iVar6 - param_3[0x14]) *
            (0x1000 - ((int)((uint)(ushort)(&DAT_800104ac)[*puVar15 & 0x3fff] << 0x10) >> 0x12));
    if (iVar6 < 0) {
      iVar6 = iVar6 + 0xfff;
    }
    iVar6 = (iVar6 >> 0xc) + param_3[0x14];
  }
  if (iVar6 < iVar12) {
    iVar12 = iVar6;
  }
  if (iVar12 < -iVar6) {
    iVar12 = -iVar6;
  }
  iVar12 = iVar12 * *(int *)(puVar14 + 0x124);
  if (iVar12 < 0) {
    iVar12 = iVar12 + 0xfff;
  }
  *(undefined2 *)(puVar14 + 0xa8) = 0;
  *(undefined2 *)(puVar14 + 0xaa) = 0;
  *(short *)(puVar14 + 0xac) = (short)(iVar12 >> 0xc);
  resident_rot_matrix_yxz_80030778(puVar15,(MATRIX *)(puVar14 + 0xb8));
  gte_SetRotMatrix((MATRIX *)(puVar14 + 0xb8));
  gte_ldv0((SVECTOR *)(puVar14 + 0xa8));
  gte_rtv0();
  gte_stlvnl((VECTOR *)(puVar14 + 0xd8));
  if ((*(int *)(puVar14 + 0xdc) < 0) &&
     (iVar12 = *(int *)(puVar14 + 0xdc) * *(int *)(puVar14 + 0x11c),
     *(int *)(puVar14 + 0x11c) < 0x1000)) {
    if (iVar12 < 0) {
      iVar12 = iVar12 + 0xfff;
    }
    *(int *)(puVar14 + 0xdc) = iVar12 >> 0xc;
  }
  *(int *)(puVar14 + 0x28) = *(int *)(puVar14 + 0x28) + *(int *)(puVar14 + 0xd8);
  *(int *)(puVar14 + 0x2c) = *(int *)(puVar14 + 0x2c) + *(int *)(puVar14 + 0xdc);
  *(int *)(puVar14 + 0x30) = *(int *)(puVar14 + 0x30) + *(int *)(puVar14 + 0xe0);
  *(undefined4 *)(*(int *)(puVar14 + 0x164) + 0x48) = *(undefined4 *)(puVar14 + 0x118);
  iVar12 = param_3[0x1c] * 0x1000;
  if (iVar12 < 0) {
    iVar12 = iVar12 + 0xfff;
  }
  iVar12 = iVar12 >> 0xc;
  iVar6 = -*(int *)(*(int *)(puVar14 + 0x158) + 0x38) * iVar12;
  if (iVar6 < 0) {
    iVar6 = iVar6 + 0xfff;
  }
  *(int *)(puVar14 + 0xa8) = iVar6 >> 0xc;
  iVar6 = -*(int *)(*(int *)(puVar14 + 0x158) + 0x3c) * iVar12;
  if (iVar6 < 0) {
    iVar6 = iVar6 + 0xfff;
  }
  *(int *)(puVar14 + 0xac) = iVar6 >> 0xc;
  iVar12 = -*(int *)(*(int *)(puVar14 + 0x158) + 0x40) * iVar12;
  if (iVar12 < 0) {
    iVar12 = iVar12 + 0xfff;
  }
  *(int *)(puVar14 + 0xb0) = iVar12 >> 0xc;
  resident_rot_matrix_yxz_80030778(puVar15,(MATRIX *)(puVar14 + 0xe8));
  gte_SetRotMatrix((MATRIX *)(puVar14 + 0xe8));
  uVar2 = resident_length3_80083f40(*(int *)(puVar14 + 0xa8) >> 1,*(int *)(puVar14 + 0xac) >> 1,
                       *(int *)(puVar14 + 0xb0) >> 1);
  *(undefined2 *)(puVar14 + 0xbc) = uVar2;
  *(undefined2 *)(puVar14 + 0xb8) = 0;
  *(undefined2 *)(puVar14 + 0xba) = 0;
  gte_ldv0((SVECTOR *)(puVar14 + 0xb8));
  gte_rtv0();
  gte_stlvnl((VECTOR *)(puVar14 + 0xc0));
  *(int *)(puVar14 + 0xc0) = *(int *)(puVar14 + 0xc0) << 1;
  iVar12 = *(int *)(puVar14 + 0xc4) * 2;
  *(int *)(puVar14 + 0xc4) = iVar12;
  *(int *)(puVar14 + 200) = *(int *)(puVar14 + 200) << 1;
  if ((*(int *)(puVar14 + 0x11c) < 0x1000) && (iVar12 < 0)) {
    iVar12 = iVar12 * *(int *)(puVar14 + 0x11c);
    if (iVar12 < 0) {
      iVar12 = iVar12 + 0xfff;
    }
    *(int *)(puVar14 + 0xc4) = iVar12 >> 0xc;
  }
  *(int *)(puVar14 + 0x28) = *(int *)(puVar14 + 0x28) + *(int *)(puVar14 + 0xc0);
  *(int *)(puVar14 + 0x2c) = *(int *)(puVar14 + 0x2c) + *(int *)(puVar14 + 0xc4);
  *(int *)(puVar14 + 0x30) = *(int *)(puVar14 + 0x30) + *(int *)(puVar14 + 200);
  if ((*(int *)(puVar14 + 0x11c) < 0x1000) &&
     (iVar12 = *(int *)(puVar14 + 0xac) * *(int *)(puVar14 + 0x11c), *(int *)(puVar14 + 0xac) < 0))
  {
    if (iVar12 < 0) {
      iVar12 = iVar12 + 0xfff;
    }
    *(int *)(puVar14 + 0xac) = iVar12 >> 0xc;
  }
  iVar12 = *(int *)(puVar14 + 0x28);
  iVar6 = *(int *)(puVar14 + 0x158);
  *(int *)(puVar14 + 0x28) = iVar12 + *(int *)(puVar14 + 0xa8);
  *(int *)(puVar14 + 0x30) = *(int *)(puVar14 + 0x30) + *(int *)(puVar14 + 0xb0);
  *(int *)(puVar14 + 0x2c) = *(int *)(puVar14 + 0x2c) + *(int *)(puVar14 + 0xac);
  *(int *)(iVar6 + 0x38) = *(int *)(iVar6 + 0x38) + iVar12 + *(int *)(puVar14 + 0xa8);
  *(int *)(iVar6 + 0x3c) = *(int *)(iVar6 + 0x3c) + *(int *)(puVar14 + 0x2c);
  iVar12 = *(int *)(puVar14 + 0x164);
  *(int *)(iVar6 + 0x40) = *(int *)(iVar6 + 0x40) + *(int *)(puVar14 + 0x30);
  resident_vec_to_angles_80031bb4(iVar6 + 0x38,iVar12 + 0x40);
  iVar12 = *(int *)(puVar14 + 0x158);
  *(undefined2 *)(iVar12 + 0x30) = *(undefined2 *)(puVar14 + 0x20);
  *(undefined2 *)(iVar12 + 0x32) = *(undefined2 *)(puVar14 + 0x22);
  *(undefined2 *)(iVar12 + 0x34) = *(undefined2 *)(puVar14 + 0x24);
  resident_attitude_integrate_80030f64(iVar12 + 0x18,iVar12 + 0x30);
  resident_player_view_angles_8006ee38(*(undefined4 *)(puVar14 + 0x158),*(undefined4 *)(puVar14 + 0x164));
  resident_hud_alert_speed_800293f0(0x1000 - *(int *)(puVar14 + 0x124));
  return;
}



/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 8005c270 */
/* upstream candidate. Purpose unresolved */


void resident_mission_end_dispatch_8005c270(void)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  iVar3 = iGp00000334 * 4;
  iVar4 = *(int *)(iGp000002e0 + 4);
  if (iVar4 == 0x400) {
    resident_mission_ending_8005bc64();
  }
  else if (iVar4 == 0x2000) {
    resident_mission_end_transition_8005be0c();
  }
  else if (iVar4 != 0x1000) {
    uVar1 = resident_player_mode_8006cb30();
    uVar5 = (uint)(byte)(&DAT_800b1fc4)[iVar3];
    if ((((uVar5 != 7) && ((~uVar1 & 0x200) != 0)) &&
        ((uVar5 - 2 < 2 ||
         (((((uVar5 < 2 || (uVar5 == 5)) || (uVar5 == 6)) || (uVar5 == 4)) &&
          (*(int *)(iGp000002e0 + 0xc) < 300)))))) && ((~uVar1 & 0x40) != 0)) {
      if ((*(uint *)(iGp000002ec + 300) & 0x40) != 0) {
        resident_player_mode_second_stage_80073a30();
        resident_hud_message_8004291c(9);
        resident_rumble_clear_8002937c();
        *(undefined4 *)(iGp00000340 + 0x14) = 0;
        *(undefined *)(iGp00000340 + 0x1c) = 0xff;
      }
      if ((*(uint *)(iGp000002e0 + 0xc) & 0x10) != 0) {
        uVar2 = resident_text_line_8003563c(*(undefined4 *)(iGp000002e0 + 0x10),*(undefined4 *)(iGp000002e0 + 0x14)
                             ,0x50,0xd0,0x8300,s_PRESS_START_BUTTON_80024548);
        *(undefined4 *)(iGp000002e0 + 0x14) = uVar2;
        uVar2 = resident_text_line_8003563c(*(undefined4 *)(iGp000002e0 + 0x10),*(undefined4 *)(iGp000002e0 + 0x14)
                             ,0x60,0xd8,0x8300,s_FOR_AUTO_PILOT_8002455c);
        *(undefined4 *)(iGp000002e0 + 0x14) = uVar2;
      }
    }
    if (*(int *)(iGp000002e0 + 0xc) == 0xe10) {
      resident_message_show_8004ceb0(10);
    }
    if ((uVar1 & 0x7000) == 0) {
      if (*(int *)(iGp000002e0 + 0xc) < 0x1518) {
        if ((uVar1 & 0x80) == 0) {
          if ((uVar1 & 0x100) == 0) {
            if ((uVar1 & 0x200) == 0) {
              if ((&DAT_800b1fc4)[iVar3] == 7) {
                if (0x185 < *(short *)(iGp00000340 + 8)) {
                  resident_request_exit_80032f18(0x2000,2);
                  *(undefined *)(iGp00000340 + 0x2f) = 1;
                }
                if (*(short *)(iGp00000340 + 8) < 0) {
                  resident_request_exit_80032f18(0x2000,0x20);
                  *(undefined *)(iGp00000340 + 0x2f) = 0;
                }
                if (*(int *)(iGp000002e0 + 0xc) == 900) {
                  if (*(char *)(iGp00000340 + 10) == '\x01') {
                    resident_request_exit_80032f18(0x2000,2);
                    *(undefined *)(iGp00000340 + 0x2f) = 1;
                  }
                  else {
                    resident_request_exit_80032f18(0x2000,0x20);
                    *(undefined *)(iGp00000340 + 0x2f) = 0;
                  }
                }
              }
            }
            else {
              resident_request_exit_80032f18(0x2000,0);
            }
          }
          else {
            resident_request_exit_80032f18(0x2000,0x10);
          }
        }
        else {
          resident_request_exit_80032f18(0x2000,2);
        }
      }
      else {
        resident_request_exit_80032f18(0x2000,4);
      }
    }
    else {
      resident_request_exit_80032f18(0x2000,1);
    }
  }
  return;
}



/* 8005c5b0 */
/* upstream candidate. loop */


void resident_gauge_speed_8005c5b0(uint param_1)

{
  undefined *puVar1;
  int iVar2;
  
  iVar2 = 0;
  puVar1 = (undefined *)(param_1 + 0x6b);
  do {
    puVar1[-4] = 5;
    *puVar1 = 0x2a;
    iVar2 = iVar2 + 1;
    puVar1 = puVar1 + 0x18;
  } while (iVar2 < 2);
  iVar2 = 0;
  puVar1 = (undefined *)(param_1 + 7);
  do {
                    /* Probable PsyQ macro: setSprt() */
    *puVar1 = 100;
    iVar2 = iVar2 + 1;
    puVar1[-4] = 4;
    *(undefined2 *)(puVar1 + 7) = 0x7f98;
    *puVar1 = 0x66;
    puVar1 = puVar1 + 0x14;
  } while (iVar2 < 5);
  *(undefined *)(param_1 + 0xd) = 0x19;
  *(undefined2 *)(param_1 + 0x10) = 0x44;
  *(undefined2 *)(param_1 + 0x12) = 0x14;
  *(undefined2 *)(param_1 + 8) = 10;
  *(undefined2 *)(param_1 + 10) = 0x80;
  *(undefined *)(param_1 + 0xc) = 0;
  *(uint *)(param_1 + 100) = *(uint *)(param_1 + 100) & 0xff000000 | param_1 + 0x7c & 0xffffff;
  *(uint *)(param_1 + 0x7c) = *(uint *)(param_1 + 0x7c) & 0xff000000 | param_1 & 0xffffff;
  return;
}



/* 8005c680 */
/* upstream candidate. loop */


void resident_gauge_speed_fill_8005c680(int param_1,uint *param_2,uint *param_3)

{
  undefined uVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  uint *puVar10;
  int iVar11;
  int iVar12;
  
  puVar10 = param_3 + 5;
  iVar12 = 0x40;
  iVar11 = 0;
  iVar8 = *(int *)(param_1 + 8) * 0x1c >> 0xc;
  do {
    resident_hud_digit_8003b7b0(iVar8 % 10,iVar12,0x89,1,puVar10,(int)*(short *)(param_1 + 0x24));
                    /* Probable PsyQ macro: addPrim(). */
    *puVar10 = *puVar10 & 0xff000000 | *param_2 & 0xffffff;
    *param_2 = *param_2 & 0xff000000 | (uint)puVar10 & 0xffffff;
    if (iVar8 / 10 == 0) break;
    iVar12 = iVar12 + -10;
    iVar11 = iVar11 + 1;
    puVar10 = puVar10 + 5;
    iVar8 = iVar8 / 10;
  } while (iVar11 < 4);
  *(undefined *)(param_3 + 1) = *(undefined *)(param_1 + 0x20);
  *(undefined *)((int)param_3 + 5) = *(undefined *)(param_1 + 0x21);
  *(undefined *)((int)param_3 + 6) = *(undefined *)(param_1 + 0x22);
  uVar1 = *(undefined *)(param_1 + 0x1c);
  uVar9 = *(uint *)(param_1 + 8) & 0xfff;
  iVar8 = uVar9 * 4;
  uVar7 = iVar8 - 0x600U & 0x3fff;
  *(undefined *)(param_3 + 0x20) = uVar1;
  *(undefined *)(param_3 + 0x1a) = uVar1;
  sVar3 = (short)((uint)((short)(&DAT_800104ac)[uVar7] * 0x25) >> 0x10);
  sVar4 = (short)((uint)((short)(&DAT_800104ac)[uVar7 + 0x1000] * -0x25) >> 0x10);
  sVar5 = (short)((uint)((short)(&DAT_800104ac)[uVar9 * 4] * 0x25) >> 0x10);
  uVar9 = iVar8 + 0x600U & 0x3fff;
  sVar6 = (short)((uint)((short)(&DAT_800104ac)[iVar8 + 0x1000] * -0x25) >> 0x10);
  uVar1 = *(undefined *)(param_1 + 0x1d);
  *(undefined *)((int)param_3 + 0x81) = uVar1;
  *(undefined *)((int)param_3 + 0x69) = uVar1;
  sVar2 = (&DAT_800104ac)[uVar9];
  uVar1 = *(undefined *)(param_1 + 0x1e);
  *(undefined *)((int)param_3 + 0x82) = uVar1;
  *(undefined *)((int)param_3 + 0x6a) = uVar1;
  *(short *)(param_3 + 0x1b) = sVar3 + 0x14;
  *(short *)(param_3 + 0x21) = 0x14 - sVar3;
  *(short *)((int)param_3 + 0x6e) = sVar4 + 0x89;
  *(short *)((int)param_3 + 0x86) = 0x89 - sVar4;
  *(short *)(param_3 + 0x1c) = sVar5 + 0x14;
  *(short *)(param_3 + 0x22) = 0x14 - sVar5;
  *(short *)((int)param_3 + 0x72) = sVar6 + 0x89;
  *(short *)((int)param_3 + 0x8a) = 0x89 - sVar6;
  *(undefined2 *)(param_3 + 0x23) = 0x14;
  *(undefined2 *)(param_3 + 0x1d) = 0x14;
  *(undefined2 *)((int)param_3 + 0x8e) = 0x89;
  *(undefined2 *)((int)param_3 + 0x76) = 0x89;
  sVar3 = (short)((uint)(sVar2 * 0x25) >> 0x10);
  *(short *)(param_3 + 0x1e) = sVar3 + 0x14;
  sVar2 = (&DAT_800104ac)[uVar9 + 0x1000];
  *(short *)(param_3 + 0x24) = 0x14 - sVar3;
  sVar2 = (short)((uint)(sVar2 * -0x25) >> 0x10);
  *(short *)((int)param_3 + 0x7a) = sVar2 + 0x89;
  *(short *)((int)param_3 + 0x92) = 0x89 - sVar2;
                    /* Probable PsyQ macro: addPrim(). */
  *param_3 = *param_3 & 0xff000000 | *param_2 & 0xffffff;
  *param_2 = *param_2 & 0xff000000 | (uint)(param_3 + 0x19) & 0xffffff;
  return;
}



/* 8005c990 */
/* upstream candidate. loop / invokes CatPrim */


void resident_gauge_altitude_8005c990(void *param_1)

{
  uint *puVar1;
  uint *puVar2;
  undefined *puVar3;
  uint uVar4;
  int iVar5;
  
  *(undefined *)((int)param_1 + 0xc) = 0x82;
  *(undefined2 *)((int)param_1 + 0x10) = 0x36;
  *(undefined2 *)((int)param_1 + 0x12) = 0x10;
                    /* Probable PsyQ macro: setSprt() */
  *(undefined *)((int)param_1 + 7) = 100;
  *(undefined2 *)((int)param_1 + 8) = 0xef;
  *(undefined *)((int)param_1 + 3) = 4;
  *(undefined2 *)((int)param_1 + 0xe) = 0x7f98;
  *(undefined *)((int)param_1 + 0xd) = 0xf;
  *(undefined2 *)((int)param_1 + 10) = 0x60;
                    /* Probable PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
  *(undefined *)((int)param_1 + 7) = 0x66;
  CatPrim(param_1,(void *)((int)param_1 + 0x14));
  iVar5 = 2;
  *(undefined *)((int)param_1 + 0x20) = 0xb8;
  *(undefined2 *)((int)param_1 + 0x24) = 0x13;
                    /* Possible PsyQ macro: setSprt() */
  *(undefined *)((int)param_1 + 0x1b) = 100;
  *(undefined2 *)((int)param_1 + 0x26) = 0x29;
  *(undefined *)((int)param_1 + 0x17) = 4;
  *(undefined2 *)((int)param_1 + 0x22) = 0x7f98;
  *(undefined *)((int)param_1 + 0x21) = 0xf;
  *(undefined2 *)((int)param_1 + 0x1c) = 0x125;
  *(undefined2 *)((int)param_1 + 0x1e) = 0x60;
                    /* Possible PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
  *(undefined *)((int)param_1 + 0x1b) = 0x66;
  uVar4 = (int)param_1 + 0x3c;
  puVar1 = (uint *)((int)param_1 + 0x28);
  do {
    puVar2 = puVar1;
    *(undefined *)(uVar4 - 0xd) = 100;
    *(undefined *)(uVar4 - 0xd) = 0x66;
    *(undefined *)(uVar4 - 0x11) = 4;
    *(undefined2 *)(uVar4 - 6) = 0x7f98;
    *(undefined *)(uVar4 - 8) = 0x24;
    *(undefined *)(uVar4 - 7) = 0x2d;
    *(undefined2 *)(uVar4 - 4) = 6;
    *(undefined2 *)(uVar4 - 2) = 10;
    *(undefined2 *)(uVar4 - 0xc) = 0x12e;
    if (iVar5 < 6) {
      *puVar2 = *puVar2 & 0xff000000 | uVar4 & 0xffffff;
    }
    uVar4 = uVar4 + 0x14;
    iVar5 = iVar5 + 1;
    puVar1 = puVar2 + 5;
  } while (iVar5 < 7);
  iVar5 = 7;
  puVar3 = (undefined *)((int)puVar2 + 0x1b);
  do {
                    /* Possible PsyQ macro: setSprt() */
    *puVar3 = 100;
    iVar5 = iVar5 + 1;
    puVar3[-4] = 4;
    *(undefined2 *)(puVar3 + 7) = 0x7f98;
    *puVar3 = 0x66;
    puVar3 = puVar3 + 0x14;
  } while (iVar5 < 0xd);
  return;
}



/* 8005cb48 */
/* upstream candidate. loop / invokes CatPrim */


void resident_gauge_altitude_fill_8005cb48(int param_1,uint *param_2,uint param_3)

{
  undefined uVar1;
  short sVar2;
  short *psVar3;
  short sVar4;
  uint *puVar5;
  void *p1;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined2 local_38;
  undefined2 local_36;
  undefined2 local_34;
  undefined2 local_32;
  uint local_30;
  
  iVar6 = ((*(int *)(param_1 + 4) >> 0xc) * -2) / 3;
  iVar9 = (iVar6 / 10) % 10;
  if (iVar6 < 100000) {
    if (iVar6 < -9999) {
      iVar6 = -9999;
    }
  }
  else {
    iVar6 = 99999;
  }
  if (iVar6 < 0) {
    resident_hud_digit_8003b7b0(0xb,0xf3,0x67,0,param_3 + 0xf0,(int)*(short *)(param_1 + 0x24));
    iVar6 = -iVar6;
                    /* Probable PsyQ macro: addPrim(). */
    *(uint *)(param_3 + 0xf0) = *(uint *)(param_3 + 0xf0) & 0xff000000 | *param_2 & 0xffffff;
    *param_2 = *param_2 & 0xff000000 | param_3 + 0xf0 & 0xffffff;
  }
  puVar5 = (uint *)(param_3 + 0x8c);
  iVar8 = 0x11b;
  iVar7 = 0;
  local_30 = 0xff000000;
  do {
    resident_hud_digit_8003b7b0(iVar6 % 10,iVar8,0x66,1,puVar5,(int)*(short *)(param_1 + 0x24));
    *puVar5 = *puVar5 & local_30 | *param_2 & 0xffffff;
    *param_2 = *param_2 & local_30 | (uint)puVar5 & 0xffffff;
    if (iVar6 / 10 == 0) break;
    iVar8 = iVar8 + -10;
    iVar7 = iVar7 + 1;
    puVar5 = puVar5 + 5;
    iVar6 = iVar6 / 10;
  } while (iVar7 < 5);
  *(undefined *)(param_3 + 4) = *(undefined *)(param_1 + 0x20);
  *(undefined *)(param_3 + 5) = *(undefined *)(param_1 + 0x21);
  *(undefined *)(param_3 + 6) = *(undefined *)(param_1 + 0x22);
  *(undefined *)(param_3 + 0x18) = *(undefined *)(param_1 + 0x20);
  *(undefined *)(param_3 + 0x19) = *(undefined *)(param_1 + 0x21);
  *(undefined *)(param_3 + 0x1a) = *(undefined *)(param_1 + 0x22);
  if (iVar9 < 0) {
    iVar9 = iVar9 + 10;
  }
  iVar6 = 2;
  sVar4 = -10;
  psVar3 = (short *)(param_3 + 0x32);
  do {
    sVar2 = sVar4 + (short)iVar9 + 0x60;
    *(undefined *)(psVar3 + -3) = *(undefined *)(param_1 + 0x20);
    sVar4 = sVar4 + 10;
    *(undefined *)((int)psVar3 + -5) = *(undefined *)(param_1 + 0x21);
    uVar1 = *(undefined *)(param_1 + 0x22);
    iVar6 = iVar6 + 1;
    *psVar3 = sVar2;
    *(undefined *)(psVar3 + -2) = uVar1;
    psVar3 = psVar3 + 10;
  } while (iVar6 < 7);
  local_38 = 0x12e;
  local_36 = 0x60;
  local_34 = 6;
  local_32 = 0x28;
  p1 = (void *)(param_3 + 0x104);
  if (*(int *)(iGp000002ec + 4) == 1) {
    local_36 = 0x160;
  }
  resident_entry_800a8f20(p1,&local_38);
  local_34 = 0x140;
  local_38 = 0;
  local_36 = 0;
  local_32 = 0xf0;
  if (*(int *)(iGp000002ec + 4) == 1) {
    local_36 = 0x100;
  }
  resident_entry_800a8f20((void *)(param_3 + 0x110),&local_38);
  CatPrim((void *)(param_3 + 0x14),p1);
  CatPrim(p1,(void *)(param_3 + 0x28));
  CatPrim((void *)(param_3 + 0x78),(void *)(param_3 + 0x110));
                    /* Probable PsyQ macro: addPrim(). */
  *(uint *)(param_3 + 0x110) = *(uint *)(param_3 + 0x110) & 0xff000000 | *param_2 & 0xffffff;
  *param_2 = *param_2 & 0xff000000 | param_3 & 0xffffff;
  return;
}



/* 8005cedc */
/* upstream candidate. loop */


void resident_gauge_heading_8005cedc(uint *param_1)

{
  undefined *puVar1;
  int iVar2;
  
  iVar2 = 2;
  *(undefined *)(param_1 + 3) = 0x44;
  *(undefined *)((int)param_1 + 0xd) = 0x19;
  *(undefined2 *)(param_1 + 4) = 0x3c;
                    /* Probable PsyQ macro: setSprt() */
  *(undefined *)((int)param_1 + 7) = 100;
  *(undefined2 *)(param_1 + 2) = 0xc;
  *(undefined *)((int)param_1 + 3) = 4;
  *(undefined2 *)((int)param_1 + 0xe) = 0x7f98;
  *(undefined2 *)((int)param_1 + 0x12) = 0xe;
  *(undefined2 *)((int)param_1 + 10) = 0xce;
                    /* Probable PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
  *(undefined *)((int)param_1 + 7) = 0x66;
  puVar1 = (undefined *)((int)param_1 + 0x2f);
                    /* Possible PsyQ macro: setPolyG3() + setSemiTrans(polyG3, 1) */
  *(undefined *)(param_1 + 8) = 0x32;
  *(undefined *)((int)param_1 + 0x21) = 0x31;
  *(undefined2 *)(param_1 + 9) = 5;
                    /* Possible PsyQ macro: setSprt() */
  *(undefined *)((int)param_1 + 0x1b) = 100;
  *(undefined2 *)((int)param_1 + 0x26) = 6;
  *(undefined *)((int)param_1 + 0x17) = 4;
  *(undefined2 *)((int)param_1 + 0x22) = 0x7f98;
  *(undefined2 *)(param_1 + 7) = 0xe;
  *(undefined2 *)((int)param_1 + 0x1e) = 0xd2;
                    /* Possible PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
  *(undefined *)((int)param_1 + 0x1b) = 0x66;
  do {
    *puVar1 = 100;
    iVar2 = iVar2 + 1;
    puVar1[-4] = 4;
    *(undefined2 *)(puVar1 + 7) = 0x7f98;
    *puVar1 = 0x66;
    puVar1 = puVar1 + 0x14;
  } while (iVar2 < 7);
  iVar2 = 0;
  do {
    iVar2 = iVar2 + 1;
    *param_1 = *param_1 & 0xff000000 | (uint)(param_1 + 5) & 0xffffff;
    param_1 = param_1 + 5;
  } while (iVar2 < 6);
  return;
}



/* 8005d000 */
/* upstream candidate. Purpose unresolved */


void resident_gauge_heading_fill_8005d000(int param_1,uint *param_2,uint param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  
  if ((*(short *)(param_1 + 0x26) == 1) && (iVar2 = *(int *)(param_1 + 0x28), iVar2 < 0x708)) {
    iVar3 = iVar2 / 0x1e;
    iVar1 = (iVar2 % 0x1e) * 100;
    iVar2 = iVar1 >> 0x1f;
    iVar1 = iVar1 / 0x1e + iVar2;
  }
  else {
    iVar3 = *(int *)(param_1 + 0x28) / 0x708;
    iVar2 = iVar3 * 0x3c;
    iVar1 = *(int *)(param_1 + 0x28) / 0x1e;
  }
  uVar4 = 1;
  if ((*(short *)(param_1 + 0x26) != 1) && (*(char *)(param_1 + 0x20) == '\0')) {
    uVar4 = 0;
  }
  resident_hud_digit_8003b7b0(iVar3 / 10,0x18,0xd3,1,param_3 + 0x28,uVar4);
  resident_hud_digit_8003b7b0(iVar3 % 10,0x22,0xd3,1,param_3 + 0x3c,uVar4);
  resident_hud_digit_8003b7b0(10,0x2c,0xd3,1,param_3 + 0x50,uVar4);
  resident_hud_digit_8003b7b0((iVar1 - iVar2) / 10,0x31,0xd3,1,param_3 + 100,uVar4);
  resident_hud_digit_8003b7b0((iVar1 - iVar2) % 10,0x3b,0xd3,1,param_3 + 0x78,uVar4);
  if (*(short *)(param_1 + 0x26) == 1) {
    *(undefined *)(param_3 + 4) = 0x83;
    *(undefined *)(param_3 + 5) = 0;
    *(undefined *)(param_3 + 6) = 0;
  }
  else {
    *(undefined *)(param_3 + 4) = *(undefined *)(param_1 + 0x20);
    *(undefined *)(param_3 + 5) = *(undefined *)(param_1 + 0x21);
    *(undefined *)(param_3 + 6) = *(undefined *)(param_1 + 0x22);
  }
  if (*(short *)(param_1 + 0x26) == 1) {
    if ((*(uint *)(param_1 + 0x28) & 4) != 0) goto LAB_8005d2ac;
    *(undefined *)(param_3 + 0x18) = 0x83;
  }
  else {
    if (((*(int *)(param_1 + 0x28) * 2) / 0xf & 1U) == 0) {
      *(undefined *)(param_3 + 0x18) = *(undefined *)(param_1 + 0x20);
      *(undefined *)(param_3 + 0x19) = *(undefined *)(param_1 + 0x21);
      *(undefined *)(param_3 + 0x1a) = *(undefined *)(param_1 + 0x22);
      goto LAB_8005d2e0;
    }
LAB_8005d2ac:
    *(undefined *)(param_3 + 0x18) = 0;
  }
  *(undefined *)(param_3 + 0x19) = 0;
  *(undefined *)(param_3 + 0x1a) = 0;
LAB_8005d2e0:
                    /* Probable PsyQ macro: addPrim(). */
  *(uint *)(param_3 + 0x78) = *(uint *)(param_3 + 0x78) & 0xff000000 | *param_2 & 0xffffff;
  *param_2 = *param_2 & 0xff000000 | param_3 & 0xffffff;
  return;
}



/* 8005d344 */
/* upstream candidate. loop */


void resident_gauge_throttle_8005d344(uint *param_1)

{
  undefined2 *puVar1;
  int iVar2;
  
  iVar2 = 3;
  *(undefined2 *)((int)param_1 + 0xe) = 0x7f98;
  *(undefined *)(param_1 + 3) = 0xdc;
  *(undefined2 *)(param_1 + 4) = 0x24;
  *(undefined2 *)((int)param_1 + 0x12) = 0x11;
  *(undefined2 *)(param_1 + 2) = 0xee;
  *(undefined *)((int)param_1 + 3) = 4;
  *(undefined2 *)((int)param_1 + 10) = 0xd2;
                    /* Probable PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
  *(undefined *)((int)param_1 + 7) = 0x66;
  *(undefined *)((int)param_1 + 0xd) = 0;
  *param_1 = *param_1 & 0xff000000 | (uint)(param_1 + 5) & 0xffffff;
  *(undefined2 *)((int)param_1 + 0x22) = 0x7e18;
  *(undefined *)((int)param_1 + 0x21) = 0xa0;
  *(undefined2 *)(param_1 + 9) = 0x25;
  *(undefined2 *)((int)param_1 + 0x26) = 0x30;
  *(undefined2 *)(param_1 + 7) = 0x112;
  *(undefined *)((int)param_1 + 0x17) = 4;
                    /* Possible PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
  *(undefined *)((int)param_1 + 0x1b) = 0x66;
  *(undefined *)(param_1 + 8) = 0xd8;
  *(undefined2 *)((int)param_1 + 0x1e) = 0xb6;
  puVar1 = (undefined2 *)((int)param_1 + 0x4a);
  *(undefined2 *)((int)param_1 + 0x36) = 0x7f5b;
  *(undefined *)((int)param_1 + 0x35) = 0xd0;
  *(undefined2 *)(param_1 + 0xe) = 0x28;
  *(undefined2 *)((int)param_1 + 0x3a) = 0x28;
  *(undefined2 *)(param_1 + 0xc) = 0x107;
  *(undefined *)((int)param_1 + 0x2b) = 4;
                    /* Possible PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
  *(undefined *)((int)param_1 + 0x2f) = 0x66;
  *(undefined *)(param_1 + 0xd) = 0xd8;
  *(undefined2 *)((int)param_1 + 0x32) = 0xac;
  do {
    *(undefined *)((int)puVar1 + -0xb) = 4;
                    /* Possible PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
    *(undefined *)((int)puVar1 + -7) = 0x66;
    *puVar1 = 0x7f98;
    iVar2 = iVar2 + 1;
    puVar1 = puVar1 + 10;
  } while (iVar2 < 6);
  return;
}



/* 8005d468 */
/* upstream candidate. Purpose unresolved */


void resident_gauge_throttle_fill_8005d468(uint *param_1,uint *param_2,uint param_3,undefined param_4)

{
  int iVar1;
  ushort uVar2;
  uint uVar3;
  uint uVar4;
  undefined in_t0;
  uint *puVar5;
  int iVar6;
  
  uVar3 = param_1[3];
  uVar4 = 0x1000;
  if (((int)uVar3 < 0x1001) && (uVar4 = 0, -1 < (int)uVar3)) {
    uVar4 = uVar3;
  }
  *(undefined *)(param_3 + 4) = *(undefined *)(param_1 + 8);
  *(undefined *)(param_3 + 5) = *(undefined *)((int)param_1 + 0x21);
  iVar6 = (int)(uVar4 * 100) >> 0xc;
  *(undefined *)(param_3 + 6) = *(undefined *)((int)param_1 + 0x22);
  if ((DAT_800c6d6f == '\0') || ((*param_1 & 0x20) == 0)) {
    iVar1 = (iVar6 * 0x83) / 100;
    in_t0 = (undefined)iVar1;
    uVar3 = 0x83 - iVar1;
    param_4 = (undefined)uVar3;
    if ((iVar6 < 0x14) && ((param_1[10] & 1) != 0)) {
      param_4 = (undefined)((uVar3 & 0xff) >> 2);
    }
    *(undefined *)(param_3 + 0x18) = param_4;
    *(undefined *)(param_3 + 0x19) = in_t0;
    *(undefined *)(param_3 + 0x1a) = 0;
  }
  else {
    *(undefined *)(param_3 + 0x18) = *(undefined *)(param_1 + 8);
    *(undefined *)(param_3 + 0x19) = *(undefined *)((int)param_1 + 0x21);
    *(undefined *)(param_3 + 0x1a) = *(undefined *)((int)param_1 + 0x22);
  }
  iVar1 = 0xf - ((int)uVar4 >> 8);
  uVar2 = (ushort)iVar1 & 3;
  if (iVar1 < 0) {
    iVar1 = 0;
    uVar2 = 0;
  }
  *(ushort *)(param_3 + 0x22) = uVar2 + ((ushort)iVar1 & 0xc) * 0x10 + 0x7e18;
                    /* Probable PsyQ macro: addPrim(). */
  *(uint *)(param_3 + 0x14) = *(uint *)(param_3 + 0x14) & 0xff000000 | *param_2 & 0xffffff;
  *param_2 = *param_2 & 0xff000000 | param_3 & 0xffffff;
  if ((*param_1 & 0x20) != 0) {
    if (DAT_800c6d6f == '\0') {
      *(undefined *)(param_3 + 0x2c) = param_4;
      *(undefined *)(param_3 + 0x2d) = in_t0;
      *(undefined *)(param_3 + 0x2e) = 0;
    }
    else {
      *(undefined *)(param_3 + 0x2c) = *(undefined *)(param_1 + 8);
      *(undefined *)(param_3 + 0x2d) = *(undefined *)((int)param_1 + 0x21);
      *(undefined *)(param_3 + 0x2e) = *(undefined *)((int)param_1 + 0x22);
    }
                    /* Probable PsyQ macro: addPrim(). */
    *(uint *)(param_3 + 0x28) = *(uint *)(param_3 + 0x28) & 0xff000000 | *param_2 & 0xffffff;
    *param_2 = *param_2 & 0xff000000 | param_3 + 0x28 & 0xffffff;
  }
  iVar6 = 100 - iVar6;
  puVar5 = (uint *)(param_3 + 0x3c);
  if (99 < iVar6) {
    resident_hud_digit_8003b7b0(1,0xee,0xdb,1,puVar5,(int)*(short *)(param_1 + 9));
                    /* Probable PsyQ macro: addPrim(). */
    uVar4 = (uint)puVar5 & 0xffffff;
    *(uint *)(param_3 + 0x3c) = *(uint *)(param_3 + 0x3c) & 0xff000000 | *param_2 & 0xffffff;
    puVar5 = (uint *)(param_3 + 0x50);
    *param_2 = *param_2 & 0xff000000 | uVar4;
  }
  if (9 < iVar6) {
    resident_hud_digit_8003b7b0((iVar6 / 10) % 10,0xf4,0xdb,1,puVar5,(int)*(short *)(param_1 + 9));
                    /* Probable PsyQ macro: addPrim(). */
    uVar4 = (uint)puVar5 & 0xffffff;
    *puVar5 = *puVar5 & 0xff000000 | *param_2 & 0xffffff;
    puVar5 = puVar5 + 5;
    *param_2 = *param_2 & 0xff000000 | uVar4;
  }
  resident_hud_digit_8003b7b0(iVar6 % 10,0xfc,0xdb,1,puVar5,(int)*(short *)(param_1 + 9));
                    /* Probable PsyQ macro: addPrim(). */
  *puVar5 = *puVar5 & 0xff000000 | *param_2 & 0xffffff;
  *param_2 = *param_2 & 0xff000000 | (uint)puVar5 & 0xffffff;
  return;
}



/* 8005d844 */
/* upstream candidate. loop */


void resident_gauge_weapons_8005d844(int param_1)

{
  undefined2 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  short sVar5;
  
  *(undefined *)(param_1 + 3) = 4;
                    /* Probable PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
  *(undefined *)(param_1 + 7) = 0x66;
  *(undefined2 *)(param_1 + 0xe) = 0x7f98;
  *(undefined *)(param_1 + 0xc) = 0x9e;
  *(undefined *)(param_1 + 0xd) = 0x21;
  *(undefined2 *)(param_1 + 0x10) = 0x19;
  *(undefined2 *)(param_1 + 0x12) = 0x14;
  *(undefined2 *)(param_1 + 8) = 0xee;
  *(undefined2 *)(param_1 + 10) = 0xbe;
  iVar4 = 1;
  sVar5 = 0xf2;
  puVar1 = (undefined2 *)(param_1 + 0x1e);
  iVar2 = param_1 + 0x14;
  do {
    iVar3 = iVar2;
    *(undefined *)((int)puVar1 + -7) = 4;
                    /* Possible PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
    *(undefined *)((int)puVar1 + -3) = 0x66;
    puVar1[2] = 0x7f98;
    *(undefined *)(puVar1 + 1) = 0x38;
                    /* Possible PsyQ macro: setPolyG3() */
    *(undefined *)((int)puVar1 + 3) = 0x30;
    puVar1[3] = 5;
    puVar1[4] = 7;
    puVar1[-1] = sVar5;
    *puVar1 = 0xb6;
    puVar1 = puVar1 + 10;
    iVar2 = iVar3 + 0x14;
    iVar4 = iVar4 + 1;
    sVar5 = sVar5 + 5;
  } while (iVar4 < 5);
  iVar4 = 5;
  sVar5 = 0xfc;
  puVar1 = (undefined2 *)(iVar3 + 0x1e);
  do {
    iVar3 = iVar2;
    *(undefined *)((int)puVar1 + -7) = 4;
                    /* Possible PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
    *(undefined *)((int)puVar1 + -3) = 0x66;
    puVar1[2] = 0x7f98;
    *(undefined *)(puVar1 + 1) = 0x38;
                    /* Possible PsyQ macro: setPolyG3() */
    *(undefined *)((int)puVar1 + 3) = 0x30;
    puVar1[3] = 5;
    puVar1[4] = 7;
    puVar1[-1] = sVar5;
    *puVar1 = 0xad;
    puVar1 = puVar1 + 10;
    iVar4 = iVar4 + 1;
    sVar5 = sVar5 + 5;
    iVar2 = iVar3 + 0x14;
  } while (iVar4 < 7);
  iVar2 = 7;
  puVar1 = (undefined2 *)(iVar3 + 0x22);
  do {
    *(undefined *)((int)puVar1 + -0xb) = 4;
                    /* Possible PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
    *(undefined *)((int)puVar1 + -7) = 0x66;
    *puVar1 = 0x7f98;
    iVar2 = iVar2 + 1;
    puVar1 = puVar1 + 10;
  } while (iVar2 < 10);
  return;
}



/* 8005d998 */
/* upstream candidate. loop */


void resident_gauge_weapons_fill_8005d998(int param_1,uint *param_2,uint *param_3)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  byte *pbVar4;
  int iVar5;
  uint *puVar6;
  
  *(undefined *)(param_3 + 1) = *(undefined *)(param_1 + 0x20);
  iVar5 = 0;
  *(undefined *)((int)param_3 + 5) = *(undefined *)(param_1 + 0x21);
  *(undefined *)((int)param_3 + 6) = *(undefined *)(param_1 + 0x22);
                    /* Probable PsyQ macro: addPrim(). */
  *param_3 = *param_3 & 0xff000000 | *param_2 & 0xffffff;
  *param_2 = *param_2 & 0xff000000 | (uint)param_3 & 0xffffff;
  iVar3 = *(int *)(param_1 + 0x14);
  iVar2 = *(int *)(param_1 + 0x10);
  puVar6 = param_3 + 5;
  if (0 < iVar3) {
    pbVar4 = (byte *)((int)param_3 + 0x1a);
    do {
      if ((iVar5 < *(int *)(param_1 + 0x18)) || (iVar5 < iVar3 - iVar2)) {
        pbVar4[-2] = *(byte *)(param_1 + 0x20) >> 2;
        pbVar4[-1] = *(byte *)(param_1 + 0x21) >> 2;
        bVar1 = *(byte *)(param_1 + 0x22) >> 2;
      }
      else {
        pbVar4[-2] = *(byte *)(param_1 + 0x20);
        pbVar4[-1] = *(byte *)(param_1 + 0x21);
        bVar1 = *(byte *)(param_1 + 0x22);
      }
      *pbVar4 = bVar1;
      pbVar4 = pbVar4 + 0x14;
      iVar5 = iVar5 + 1;
                    /* Probable PsyQ macro: addPrim(). */
      *puVar6 = *puVar6 & 0xff000000 | *param_2 & 0xffffff;
      *param_2 = *param_2 & 0xff000000 | (uint)puVar6 & 0xffffff;
      puVar6 = puVar6 + 5;
    } while (iVar5 < *(int *)(param_1 + 0x14));
    iVar2 = *(int *)(param_1 + 0x10);
  }
  if (99 < iVar2) {
    resident_hud_digit_8003b7b0(1,0xed,200,1,param_3 + 0x23,(int)*(short *)(param_1 + 0x24));
                    /* Probable PsyQ macro: addPrim(). */
    param_3[0x23] = param_3[0x23] & 0xff000000 | *param_2 & 0xffffff;
    *param_2 = *param_2 & 0xff000000 | (uint)(param_3 + 0x23) & 0xffffff;
  }
  if (9 < *(int *)(param_1 + 0x10)) {
    resident_hud_digit_8003b7b0((*(int *)(param_1 + 0x10) / 10) % 10,0xf3,200,1,param_3 + 0x28,
                 (int)*(short *)(param_1 + 0x24));
                    /* Probable PsyQ macro: addPrim(). */
    param_3[0x28] = param_3[0x28] & 0xff000000 | *param_2 & 0xffffff;
    *param_2 = *param_2 & 0xff000000 | (uint)(param_3 + 0x28) & 0xffffff;
  }
  resident_hud_digit_8003b7b0(*(int *)(param_1 + 0x10) % 10,0xfb,200,1,param_3 + 0x2d,
               (int)*(short *)(param_1 + 0x24));
                    /* Probable PsyQ macro: addPrim(). */
  param_3[0x2d] = param_3[0x2d] & 0xff000000 | *param_2 & 0xffffff;
  *param_2 = *param_2 & 0xff000000 | (uint)(param_3 + 0x2d) & 0xffffff;
  return;
}



/* 8005dca8 */
/* upstream candidate. invokes CatPrim */


void resident_gauge_damage_8005dca8(void *param_1)

{
  *(undefined *)((int)param_1 + 0xc) = 0xda;
  *(undefined *)((int)param_1 + 0xd) = 0x11;
  *(undefined2 *)((int)param_1 + 0x10) = 0x26;
                    /* Probable PsyQ macro: setSprt() */
  *(undefined *)((int)param_1 + 7) = 100;
  *(undefined2 *)((int)param_1 + 0x12) = 0x27;
                    /* Probable PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
  *(undefined *)((int)param_1 + 7) = 0x66;
  *(undefined *)((int)param_1 + 3) = 4;
  *(undefined2 *)((int)param_1 + 0xe) = 0x7f18;
  *(undefined2 *)((int)param_1 + 8) = 0xe6;
  *(undefined2 *)((int)param_1 + 10) = 0xa4;
  *(undefined *)((int)param_1 + 0x20) = 0x2a;
                    /* Possible PsyQ macro: setPolyFT4() + setSemiTrans(polyFT4, 1) +
                       setShadeTex(polyFT4, 1) */
  *(undefined *)((int)param_1 + 0x21) = 0x2f;
  *(undefined2 *)((int)param_1 + 0x24) = 8;
  *(undefined2 *)((int)param_1 + 0x26) = 8;
                    /* Possible PsyQ macro: setSprt() */
  *(undefined *)((int)param_1 + 0x1b) = 100;
  *(undefined2 *)((int)param_1 + 0x1c) = 0xdf;
  *(undefined2 *)((int)param_1 + 0x22) = 0x7f18;
  *(undefined *)((int)param_1 + 0x17) = 4;
  *(undefined2 *)((int)param_1 + 0x1e) = 0xdb;
                    /* Possible PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
  *(undefined *)((int)param_1 + 0x1b) = 0x66;
                    /* Possible PsyQ macro: setLineF2() */
  *(undefined *)((int)param_1 + 0x2f) = 0x40;
  *(undefined *)((int)param_1 + 0x2b) = 3;
  *(undefined2 *)((int)param_1 + 0x30) = 0;
  *(undefined2 *)((int)param_1 + 0x32) = 0xe2;
  *(undefined2 *)((int)param_1 + 0x34) = 0xde;
  *(undefined2 *)((int)param_1 + 0x36) = 0xe2;
                    /* Possible PsyQ macro: setLineF2() + setSemiTrans(lineF2, 1) */
  *(undefined *)((int)param_1 + 0x2f) = 0x42;
  *(undefined *)((int)param_1 + 0x3b) = 3;
                    /* Possible PsyQ macro: setLineF2() */
  *(undefined *)((int)param_1 + 0x3f) = 0x40;
  *(undefined2 *)((int)param_1 + 0x40) = 0xe6;
  *(undefined2 *)((int)param_1 + 0x42) = 0xda;
  *(undefined2 *)((int)param_1 + 0x44) = 0xe6;
  *(undefined2 *)((int)param_1 + 0x46) = 0xcb;
                    /* Possible PsyQ macro: setLineF2() + setSemiTrans(lineF2, 1) */
  *(undefined *)((int)param_1 + 0x3f) = 0x42;
                    /* Possible PsyQ macro: setLineF2() */
  *(undefined *)((int)param_1 + 0x4f) = 0x40;
  *(undefined2 *)((int)param_1 + 0x50) = 0x10c;
  *(undefined *)((int)param_1 + 0x4b) = 3;
  *(undefined2 *)((int)param_1 + 0x52) = 0xa4;
  *(undefined2 *)((int)param_1 + 0x54) = 0x140;
  *(undefined2 *)((int)param_1 + 0x56) = 0xa4;
                    /* Possible PsyQ macro: setLineF2() + setSemiTrans(lineF2, 1) */
  *(undefined *)((int)param_1 + 0x4f) = 0x42;
  CatPrim(param_1,(void *)((int)param_1 + 0x14));
  CatPrim((void *)((int)param_1 + 0x14),(void *)((int)param_1 + 0x28));
  CatPrim((void *)((int)param_1 + 0x28),(void *)((int)param_1 + 0x38));
  CatPrim((void *)((int)param_1 + 0x38),(void *)((int)param_1 + 0x48));
  return;
}



/* 8005de40 */
/* upstream candidate. loop */


void resident_gauge_damage_fill_8005de40(int param_1,uint *param_2,uint param_3)

{
  undefined *puVar1;
  byte *pbVar2;
  int iVar3;
  
  iVar3 = 0;
  puVar1 = (undefined *)(param_3 + 6);
  do {
    puVar1[-2] = *(undefined *)(param_1 + 0x20);
    puVar1[-1] = *(undefined *)(param_1 + 0x21);
    iVar3 = iVar3 + 1;
    *puVar1 = *(undefined *)(param_1 + 0x22);
    puVar1 = puVar1 + 0x14;
  } while (iVar3 < 2);
  iVar3 = 0;
  pbVar2 = (byte *)(param_3 + 0x2e);
  do {
    pbVar2[-2] = *(byte *)(param_1 + 0x1c) >> 1;
    pbVar2[-1] = *(byte *)(param_1 + 0x1d) >> 1;
    iVar3 = iVar3 + 1;
    *pbVar2 = *(byte *)(param_1 + 0x1e) >> 1;
    pbVar2 = pbVar2 + 0x10;
  } while (iVar3 < 3);
                    /* Probable PsyQ macro: addPrim(). */
  *(uint *)(param_3 + 0x48) = *(uint *)(param_3 + 0x48) & 0xff000000 | *param_2 & 0xffffff;
  *param_2 = *param_2 & 0xff000000 | param_3 & 0xffffff;
  return;
}



/* 8005defc */
/* upstream candidate. invokes CatPrim */


void resident_gauge_timer_8005defc(void *param_1)

{
  *(undefined *)((int)param_1 + 0x2b) = 3;
                    /* Possible PsyQ macro: setLineF2() + setSemiTrans(lineF2, 1) */
  *(undefined *)((int)param_1 + 0x2f) = 0x42;
  *(undefined2 *)((int)param_1 + 0x30) = 0;
  *(undefined2 *)((int)param_1 + 0x32) = 0x2d;
  *(undefined2 *)((int)param_1 + 0x34) = 4;
  *(undefined2 *)((int)param_1 + 0x36) = 0x2d;
                    /* Possible PsyQ macro: setLineF2() + setSemiTrans(lineF2, 1) */
  *(undefined *)((int)param_1 + 0x3f) = 0x42;
  *(undefined *)((int)param_1 + 0x3b) = 3;
  *(undefined2 *)((int)param_1 + 0x40) = 0x55;
  *(undefined2 *)((int)param_1 + 0x44) = 0x140;
  *(undefined2 *)((int)param_1 + 0x42) = 0xe;
  *(undefined2 *)((int)param_1 + 0x46) = 0xe;
  *(undefined2 *)((int)param_1 + 8) = 5;
  *(undefined *)((int)param_1 + 0xd) = 0x37;
  *(undefined2 *)((int)param_1 + 0x10) = 0x50;
  *(undefined2 *)((int)param_1 + 0x12) = 0x49;
  *(undefined *)((int)param_1 + 3) = 4;
                    /* Probable PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
  *(undefined *)((int)param_1 + 7) = 0x66;
  *(undefined2 *)((int)param_1 + 0xe) = 0x7f98;
  *(undefined2 *)((int)param_1 + 10) = 0xc;
  *(undefined *)((int)param_1 + 0xc) = 0;
  *(undefined2 *)((int)param_1 + 0x1c) = 9;
  *(undefined *)((int)param_1 + 0x20) = 0x18;
  *(undefined *)((int)param_1 + 0x17) = 4;
                    /* Possible PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
  *(undefined *)((int)param_1 + 0x1b) = 0x66;
  *(undefined2 *)((int)param_1 + 0x22) = 0x7f98;
  *(undefined2 *)((int)param_1 + 0x1e) = 0xc;
                    /* Possible PsyQ macro: setPolyFT4() + setShadeTex(polyFT4, 1) */
  *(undefined *)((int)param_1 + 0x21) = 0x2d;
  *(undefined2 *)((int)param_1 + 0x24) = 0xc;
  *(undefined2 *)((int)param_1 + 0x26) = 10;
  CatPrim((void *)((int)param_1 + 0x28),(void *)((int)param_1 + 0x38));
  CatPrim((void *)((int)param_1 + 0x38),param_1);
  CatPrim(param_1,(void *)((int)param_1 + 0x14));
  return;
}



/* 8005e018 */
/* upstream candidate. Purpose unresolved */


void resident_gauge_timer_fill_8005e018(int param_1,uint *param_2,int param_3)

{
  *(byte *)(param_3 + 0x2c) = *(byte *)(param_1 + 0x1c) >> 1;
  *(byte *)(param_3 + 0x2d) = *(byte *)(param_1 + 0x1d) >> 1;
  *(byte *)(param_3 + 0x2e) = *(byte *)(param_1 + 0x1e) >> 1;
  *(byte *)(param_3 + 0x3c) = *(byte *)(param_1 + 0x1c) >> 1;
  *(byte *)(param_3 + 0x3d) = *(byte *)(param_1 + 0x1d) >> 1;
  *(byte *)(param_3 + 0x3e) = *(byte *)(param_1 + 0x1e) >> 1;
  *(byte *)(param_3 + 4) = *(byte *)(param_1 + 0x20) >> 1;
  *(byte *)(param_3 + 5) = *(byte *)(param_1 + 0x21) >> 1;
  *(byte *)(param_3 + 6) = *(byte *)(param_1 + 0x22) >> 1;
  *(byte *)(param_3 + 0x18) = *(byte *)(param_1 + 0x20) >> 1;
  *(byte *)(param_3 + 0x19) = *(byte *)(param_1 + 0x21) >> 1;
  *(byte *)(param_3 + 0x1a) = *(byte *)(param_1 + 0x22) >> 1;
                    /* Probable PsyQ macro: addPrim(). */
  *(uint *)(param_3 + 0x14) = *(uint *)(param_3 + 0x14) & 0xff000000 | *param_2 & 0xffffff;
  *param_2 = *param_2 & 0xff000000 | param_3 + 0x28U & 0xffffff;
  return;
}



/* 8005e10c */
/* upstream candidate. invokes SetDrawTPage */


void resident_gauge_templates_8005e10c(DR_TPAGE *param_1)

{
  resident_gauge_speed_8005c5b0(param_1 + 1);
  resident_gauge_altitude_8005c990(param_1[0x13].code);
  resident_gauge_heading_8005cedc(param_1 + 0x37);
  resident_gauge_throttle_8005d344(param_1[0x61].code);
  resident_gauge_weapons_8005d844(param_1[0x48].code);
  resident_gauge_damage_8005dca8(param_1[0x70].code);
  resident_gauge_timer_8005defc(param_1[0x7b].code);
  SetDrawTPage(param_1,0,1,0x36);
  return;
}



/* 8005e178 */
/* upstream candidate. Purpose unresolved */


void resident_gauges_draw_8005e178(uint *param_1,uint *param_2,uint *param_3)

{
  if ((*param_1 & 1) != 0) {
    resident_gauge_speed_fill_8005c680(param_1,param_2,param_3 + 2);
  }
  if ((*param_1 & 2) != 0) {
    resident_gauge_altitude_fill_8005cb48(param_1,param_2,param_3 + 0x27);
  }
  if ((*param_1 & 4) != 0) {
    resident_gauge_heading_fill_8005d000(param_1,param_2,param_3 + 0x6e);
  }
  if ((*param_1 & 0x10) != 0) {
    resident_gauge_throttle_fill_8005d468(param_1,param_2,param_3 + 0xc3);
  }
  if ((*param_1 & 8) != 0) {
    resident_gauge_weapons_fill_8005d998(param_1,param_2,param_3 + 0x91);
  }
  if ((*param_1 & 0x40) != 0) {
    resident_gauge_damage_fill_8005de40(param_1,param_2,param_3 + 0xe1);
  }
  if ((*param_1 & 0x80) != 0) {
    resident_gauge_timer_fill_8005e018(param_1,param_2,param_3 + 0xf7);
  }
                    /* Probable PsyQ macro: addPrim(). */
  *param_3 = *param_3 & 0xff000000 | *param_2 & 0xffffff;
  *param_2 = *param_2 & 0xff000000 | (uint)param_3 & 0xffffff;
  return;
}



/* 8005e2c0 */
/* upstream candidate. loop */


void resident_gauge_blocks_8005e2c0(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  
  iGp000004ec = resident_mem_alloc_80027410(8);
  iVar3 = 0;
  do {
    uVar1 = resident_mem_alloc_80027410(0x424);
    iVar2 = iVar3 * 4;
    iVar3 = iVar3 + 1;
    *(undefined4 *)(iGp000004ec + iVar2) = uVar1;
    resident_gauge_templates_8005e10c();
  } while (iVar3 < 2);
  return;
}



/* 8005e31c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_gauges_args_8005e31c(int param_1)

{
  undefined4 local_38;
  int local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined local_1c;
  undefined local_1b;
  undefined local_1a;
  undefined local_18;
  undefined local_17;
  undefined local_16;
  ushort local_14;
  undefined2 local_12;
  undefined4 local_10;
  
  local_38 = 0x7f;
  local_34 = *(int *)(*(int *)(param_1 + 4) + 4) + *(int *)(iGp0000033c + 4) + 0x42000;
  local_30 = *(undefined4 *)(param_1 + 0x14);
  local_2c = *(undefined4 *)(param_1 + 0x18);
  local_28 = *(undefined4 *)(param_1 + 0x1c);
  local_24 = *(undefined4 *)(param_1 + 0x24);
  local_20 = *(undefined4 *)(param_1 + 0x28);
  local_12 = _DAT_800c6d64;
  local_10 = _DAT_800c6d60;
  local_14 = (ushort)DAT_800c6d71;
  local_1c = DAT_800c6d68;
  local_1b = DAT_800c6d69;
  local_1a = DAT_800c6d6a;
  local_18 = DAT_800c6d6b;
  local_17 = DAT_800c6d6c;
  local_16 = DAT_800c6d6d;
  resident_gauges_draw_8005e178(&local_38,*(undefined4 *)(iGp000002e0 + 0x10),
               *(undefined4 *)(iGp000004ec + *(int *)(iGp000002ec + 4) * 4));
  return;
}



/* 8005e40c */
/* upstream candidate. body: FUN_8005e10c(param_3); FUN_8005e178(param_1,param_2,param_3); return param_3 + 0x424; */


int resident_gauges_build_8005e40c(undefined4 param_1,undefined4 param_2,int param_3)

{
  resident_gauge_templates_8005e10c(param_3);
  resident_gauges_draw_8005e178(param_1,param_2,param_3);
  return param_3 + 0x424;
}



/* 8005e460 */
/* upstream candidate. Purpose unresolved */


ushort resident_tile_set_8005e460(int param_1,int param_2,int param_3)

{
  ushort uVar1;
  ushort *puVar2;
  
  puVar2 = (ushort *)(param_2 * 0x200 + param_1 * 2 + puGp000002e0[0x92]);
  uVar1 = *puVar2;
  if ((param_3 != 0) && (*puVar2 = (ushort)param_3 | uVar1 & 0xfe00, (*puGp000002e0 & 2) != 0)) {
    resident_record_tile_8007eb30(param_1,param_2,param_3,uVar1 & 0x1ff);
  }
  return uVar1 & 0x1ff;
}



/* 8005e4cc */
/* upstream candidate. loop */


short * resident_terrain_tile_list_8005e4cc(int param_1,int param_2,short *param_3)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint *puVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  undefined4 uVar11;
  uint uVar12;
  undefined4 uVar13;
  int iVar14;
  int iVar15;
  uint uVar16;
  int iVar17;
  undefined4 uVar18;
  
  uVar12 = 0;
  iVar2 = 0;
  uVar11 = *(undefined4 *)(param_2 + 0x40);
  uVar13 = *(undefined4 *)(param_2 + 0x44);
  iVar17 = *(int *)(param_2 + 0x4c);
  uVar18 = *(undefined4 *)(param_2 + 4);
  iVar14 = *(int *)(param_2 + 0x38);
  iVar15 = *(int *)(param_2 + 0x3c);
  iVar10 = param_2;
  if (0 < *(int *)(param_2 + 0x5c)) {
    do {
      uVar9 = 0;
      uVar16 = 0xffffffff;
      iVar7 = *(int *)(param_2 + 0x48);
      uVar4 = 0;
      if (0 < *(int *)(param_2 + 0x58)) {
        puVar5 = (uint *)(param_3 + 4);
        uVar8 = iVar15 + iVar17;
        do {
          uVar6 = 1 << (uVar4 & 0x1f);
          if ((*(uint *)(iVar10 + 0x60) & uVar6) != 0) {
            uVar3 = iVar14 + iVar7;
            if ((int)(uVar3 * 0x10000) < 0) {
              uVar3 = uVar3 & 7;
            }
            uVar1 = uVar8;
            if ((int)(uVar8 * 0x10000) >> 0x10 < 0) {
              uVar1 = uVar8 & 7;
            }
            if (0xff < (short)uVar3) {
              uVar3 = uVar3 & 7 | 0xf8;
            }
            if (0xff < (short)uVar1) {
              uVar1 = uVar1 & 7 | 0xf8;
            }
            uVar3 = (uint)*(short *)(((int)(uVar1 << 0x10) >> 7) +
                                    ((int)(uVar3 << 0x10) >> 0xf) + param_1);
            if ((uVar3 & 0x1ff) != 0) {
              uVar9 = uVar9 | uVar6;
              if ((int)uVar16 < 0) {
                uVar6 = 0x400000;
                uVar16 = uVar4;
              }
              else {
                uVar6 = 0x8000000;
                if ((uVar12 >> (uVar4 - 1 & 0x1f) & 3) == 3) {
                  uVar6 = 0xe000000;
                }
              }
              *param_3 = (short)iVar7 * 0x800 - ((short)uVar11 + -0x400);
              *(short *)((int)puVar5 + -6) = -(short)uVar18;
              *(short *)(puVar5 + -1) = (short)iVar17 * 0x800 - ((short)uVar13 + -0x400);
              *puVar5 = uVar3 | uVar4 << 0x10 | uVar6;
              puVar5 = puVar5 + 3;
              param_3 = param_3 + 6;
            }
          }
          uVar4 = uVar4 + 1;
          iVar7 = iVar7 + 1;
        } while ((int)uVar4 < *(int *)(param_2 + 0x58));
      }
      iVar17 = iVar17 + 1;
      iVar2 = iVar2 + 1;
      iVar10 = iVar10 + 4;
      uVar12 = uVar9;
    } while (iVar2 < *(int *)(param_2 + 0x5c));
  }
  *(undefined4 *)(param_3 + 4) = 0x200000;
  return param_3 + 6;
}



/* 8005e6dc */
/* upstream candidate. invokes ApplyRotMatrixLV */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_terrain_draw_8005e6dc(int param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  undefined auStack_118 [128];
  undefined auStack_98 [128];
  
  _DAT_1f800004 = (uint *)resident_terrain_tile_list_8005e4cc(*(undefined4 *)(param_1 + 4));
  _DAT_1f80000c = auStack_118;
  _DAT_1f800010 = auStack_98;
  _DAT_1f800014 = _DAT_800bd068 + 0x7c00;
  _DAT_1f80001c = _DAT_800bd06c + 0x7c00;
  _DAT_1f800018 = *(undefined4 *)(iGp000002e0 + 100);
  _DAT_1f800000 = param_3;
  ApplyRotMatrixLV((VECTOR *)&DAT_1f800014,(VECTOR *)&DAT_1f800014);
  resident_terrain_draw_tiles_80061768(param_4,*(undefined4 *)(param_1 + 8),0x1f800000);
  *(undefined *)((int)_DAT_1f800004 + 3) = 1;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
  _DAT_1f800004[1] = 0xe1000228;
  *_DAT_1f800004 = *(uint *)(param_3 + 0x3ff8) | 0x1000000;
  *(uint *)(param_3 + 0x3ff8) = (uint)_DAT_1f800004 & 0xffffff;
  _DAT_1f800004 = _DAT_1f800004 + 2;
  return;
}



/* 8005e7ec */
/* upstream candidate. invokes gte_ldDQA, gte_ldDQB */


/* WARNING: Removing unreachable block (ram,0x8005ea60) */

int resident_depth_cue_8005e7ec(int param_1,int param_2,uint param_3)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  ulonglong uVar5;
  undefined8 uVar6;
  longlong lVar7;
  
  lVar7 = (longlong)(param_1 - param_2) * 0x1000000;
  iVar4 = param_1 >> 0x1f;
  uVar5 = resident_divdi3_8009e9b0((int)lVar7,(int)((ulonglong)lVar7 >> 0x20),param_1,iVar4);
  iVar3 = (int)param_3 >> 0x1f;
  lVar7 = (uVar5 & 0xffffffff) * (ulonglong)param_3;
  uVar6 = resident_divdi3_8009e9b0((int)lVar7,
                       (int)((ulonglong)lVar7 >> 0x20) + (int)uVar5 * iVar3 +
                       param_3 * (int)(uVar5 >> 0x20),param_2,param_2 >> 0x1f);
  uVar2 = resident_divdi3_8009e9b0(0,1,(int)uVar6,(int)((ulonglong)uVar6 >> 0x20));
  if (uVar2 + 0x8000 < 0x10000) {
    lVar7 = (ulonglong)(uVar2 * -0x10000) * (ulonglong)param_3;
    lVar7 = resident_divdi3_8009e9b0((int)lVar7,
                         (int)((ulonglong)lVar7 >> 0x20) + uVar2 * -0x10000 * iVar3 +
                         param_3 * (((int)-uVar2 >> 0x1f) << 0x10 | -uVar2 >> 0x10),param_1,iVar4);
  }
  else {
    bVar1 = (int)uVar2 < 1;
    uVar2 = 0x7fff;
    if (bVar1) {
      uVar2 = 0xffff8000;
    }
    lVar7 = (ulonglong)(uVar2 * -0x10000) * (ulonglong)param_3;
    resident_divdi3_8009e9b0((int)lVar7,
                 (int)((ulonglong)lVar7 >> 0x20) + uVar2 * -0x10000 * iVar3 +
                 param_3 * (((int)-uVar2 >> 0x1f) << 0x10 | -uVar2 >> 0x10),param_1,iVar4);
    lVar7 = (ulonglong)(uVar2 * 0x10000) * (ulonglong)param_3;
    uVar6 = resident_divdi3_8009e9b0((int)lVar7,
                         (int)((ulonglong)lVar7 >> 0x20) + uVar2 * 0x10000 * iVar3 +
                         param_3 * (((int)uVar2 >> 0x1f) << 0x10 | uVar2 >> 0x10),param_2,
                         param_2 >> 0x1f);
    lVar7 = CONCAT44(-(uint)(0x1000000 < (uint)uVar6) - (int)((ulonglong)uVar6 >> 0x20),
                     0x1000000 - (uint)uVar6);
  }
  iVar3 = (int)lVar7;
  if ((lVar7 < 0x100000000) && (((int)((ulonglong)lVar7 >> 0x20) != 0 || (-1 < iVar3)))) {
    if (lVar7 < -0x7fffffff) {
      iVar3 = -0x7fffffff;
    }
  }
  else {
    iVar3 = 0x7fffffff;
  }
  gte_ldDQA(uVar2);
  gte_ldDQB(iVar3);
  return iVar3;
}



/* 8005eab8 */
/* upstream candidate. loop */


void resident_fog_table_8005eab8(int param_1,int param_2,undefined2 *param_3)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  do {
    iVar1 = iVar1 + 1;
    iVar2 = iVar1 * (param_2 - param_1);
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0xf;
    }
    iVar2 = (iVar2 >> 4) + param_1 >> 3;
    if (0xffd < iVar2) {
      iVar2 = 0xffd;
    }
    if (iVar2 < 0) {
      iVar2 = 0;
    }
    *param_3 = (short)iVar2;
    param_3 = param_3 + 1;
  } while (iVar1 < 0x10);
  *param_3 = 0xffe;
  return;
}



/* 8005eb20 */
/* upstream candidate. loop / invokes gte_intpl, gte_ldIR0, gte_ldIRGB, gte_ldfcdir, gte_stORGB */


undefined8
resident_palette_fade_8005eb20(undefined2 *param_1,ushort *param_2,int param_3,byte *param_4,undefined4 param_5)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  uVar2 = (uint)param_4[1] << 4;
  uVar3 = (uint)param_4[2] << 4;
  gte_ldfcdir((uint)*param_4 << 4,uVar2,uVar3);
  gte_ldIR0(param_5);
  iVar4 = 0;
  if (0 < param_3) {
    do {
      uVar1 = *param_2;
      param_2 = param_2 + 1;
      if (uVar1 == 0) {
        uVar3 = 0;
      }
      else {
        gte_ldIRGB((uint)uVar1);
        gte_intpl();
        uVar3 = gte_stORGB();
        if ((uVar1 & 0x8000) != 0) {
          uVar3 = uVar3 | 0x8000;
        }
      }
      *param_1 = (short)uVar3;
      iVar4 = iVar4 + 1;
      uVar2 = (uint)(iVar4 < param_3);
      param_1 = param_1 + 1;
    } while (uVar2 != 0);
  }
  return CONCAT44(uVar3,uVar2);
}



/* 8005ebb8 */
/* upstream candidate. loop / invokes printf, rsin */


void resident_palette_fades_8005ebb8(undefined4 param_1,short *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  undefined *puVar3;
  uint uVar4;
  int iVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  short asStack_1038 [1024];
  undefined auStack_838 [512];
  undefined auStack_638 [512];
  undefined auStack_438 [512];
  undefined auStack_238 [512];
  undefined auStack_38 [4];
  undefined auStack_34 [4];
  short local_30;
  short local_2e;
  undefined2 local_2c;
  undefined2 local_2a;
  
  puVar3 = auStack_38 + 3;
  uVar4 = (uint)puVar3 & 3;
  *(uint *)(puVar3 + -uVar4) =
       *(uint *)(puVar3 + -uVar4) & -1 << (uVar4 + 1) * 8 | DAT_800bcdcc >> (3 - uVar4) * 8;
  auStack_38 = (undefined  [4])DAT_800bcdcc;
  puVar3 = auStack_34 + 3;
  uVar4 = (uint)puVar3 & 3;
  *(uint *)(puVar3 + -uVar4) =
       *(uint *)(puVar3 + -uVar4) & -1 << (uVar4 + 1) * 8 | DAT_800bcdd0 >> (3 - uVar4) * 8;
  auStack_34 = (undefined  [4])DAT_800bcdd0;
  resident_entry_800a8194(0);
  iVar1 = resident_entry_800a84a0(auStack_38,asStack_1038);
  if (iVar1 == -1) {
                    /* WARNING: Subroutine does not return */
    printf(s_StoreImage_is__1_8002456c);
  }
  resident_entry_800a8194(0);
  iVar5 = 0x140;
  sVar6 = 0x180;
  iVar1 = 0;
  sVar7 = 0xf0;
  uVar4 = 0;
  do {
    iVar2 = rsin(uVar4 << 6);
    resident_palette_fade_8005eb20(auStack_838,asStack_1038,0x400,param_1,iVar2);
    if ((uVar4 & 1) == 0) {
      local_30 = (short)iVar5;
      iVar5 = iVar5 + 0x10;
      local_2a = 0x40;
      local_2c = 0x10;
      puVar3 = auStack_838;
      local_2e = sVar6;
      if (0x17f < iVar5) {
        iVar5 = 0x140;
        sVar6 = sVar6 + 0x40;
      }
    }
    else {
      local_30 = (short)iVar1;
      iVar1 = iVar1 + 0x40;
      local_2c = 0x10;
      local_2a = 0x10;
      sVar8 = sVar7;
      if (0xff < iVar1) {
        iVar1 = 0;
        sVar8 = 0x1f0;
      }
      local_2e = sVar7;
      resident_LoadImage_800a8440(&local_30,auStack_838);
      local_30 = local_30 + 0x10;
      resident_LoadImage_800a8440(&local_30,auStack_638);
      local_30 = local_30 + 0x10;
      resident_LoadImage_800a8440(&local_30,auStack_438);
      local_30 = local_30 + 0x10;
      puVar3 = auStack_238;
      sVar7 = sVar8;
    }
    uVar4 = uVar4 + 1;
    resident_LoadImage_800a8440(&local_30,puVar3);
    resident_entry_800a8194(0);
  } while ((int)uVar4 < 0x10);
  iVar1 = 0;
  if (0 < param_3) {
    do {
      iVar1 = iVar1 + 1;
      param_2[3] = asStack_1038[*param_2];
      param_2 = param_2 + 6;
    } while (iVar1 < param_3);
  }
  return;
}



/* 8005edc8 */
/* upstream candidate. loop / visible returns param_2 / invokes gte_dpcs, gte_intpl, gte_ldIR0, gte_ldIRGB, gte_ldRGB, gte_ldfcdir, gte_stORGB, gte_stRGB2 */


uint * resident_palette_animate_8005edc8(int param_1,uint *param_2,ushort *param_3,int param_4)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  ushort uVar4;
  int iVar5;
  uint uVar6;
  undefined4 uVar7;
  uint *puVar8;
  ushort *puVar9;
  uint *puVar10;
  int iVar11;
  int iVar12;
  short *psVar13;
  int iVar14;
  
  iVar14 = 0;
  iVar5 = *(int *)(iGp000002e0 + 0x244);
  bVar1 = *(byte *)(iVar5 + 8);
  bVar2 = *(byte *)(iVar5 + 9);
  bVar3 = *(byte *)(iVar5 + 10);
  iVar5 = *(int *)(iGp000002ec + 0x28);
  if (0 < param_4) {
    puVar9 = param_3 + 2;
    do {
      gte_ldIRGB((int)(short)puVar9[1]);
      gte_ldfcdir((uint)*(byte *)(puVar9 + 2) << 4,(uint)*(byte *)((int)puVar9 + 5) << 4,
                  (uint)*(byte *)(puVar9 + 3) << 4);
      gte_ldIR0(((int)((uint)(ushort)(&DAT_800104ac)
                                     [(iVar5 << ((int)(short)puVar9[-1] & 0x1fU)) +
                                      (int)(short)*puVar9 & 0x3fff] << 0x10) >> 0x13) + 0x800);
      gte_intpl();
      iVar11 = 0;
      psVar13 = *(short **)(iGp000002e0 + 0x288);
      uVar4 = *param_3;
      uVar7 = gte_stRGB2();
      gte_ldfcdir((uint)bVar1 << 4,(uint)bVar2 << 4,(uint)bVar3 << 4);
      gte_ldRGB(uVar7);
      iVar12 = 0;
      puVar10 = param_2 + 5;
      do {
        gte_ldIR0(iVar11);
        gte_dpcs();
        puVar8 = (uint *)(param_1 + *psVar13 * 4);
        uVar6 = gte_stORGB();
        *param_2 = 0x5000000;
        puVar10[-1] = uVar6;
        puVar10[-4] = 0xa0000000;
        puVar10[-3] = (((int)((uint)uVar4 << 0x10) >> 0x14) + 0x100) * 0x10000 |
                      (uVar4 & 0xf) + 0x140;
        puVar10[-2] = 0x10001;
        *puVar10 = 0x1000000;
        puVar10 = puVar10 + 6;
        iVar12 = iVar12 + 1;
        iVar11 = iVar11 + 0x100;
        psVar13 = psVar13 + 1;
                    /* Probable PsyQ macro: addPrim(). */
        *param_2 = *param_2 & 0xff000000 | *puVar8 & 0xffffff;
        *puVar8 = *puVar8 & 0xff000000 | (uint)param_2 & 0xffffff;
        param_2 = param_2 + 6;
      } while (iVar12 < 0x10);
      iVar14 = iVar14 + 1;
      puVar9 = puVar9 + 6;
      param_3 = param_3 + 6;
    } while (iVar14 < param_4);
  }
  return param_2;
}



/* 8005eff0 */
/* upstream candidate. loop / visible returns param_2 */


uint * resident_terrain_draw_modes_8005eff0(int param_1,uint *param_2)

{
  short sVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint *puVar8;
  uint *puVar9;
  short *psVar10;
  int iVar11;
  
  uVar7 = DAT_80024594;
  uVar6 = DAT_80024590;
  uVar5 = DAT_8002458c;
  uVar4 = DAT_80024588;
  uVar3 = DAT_80024584;
  uVar2 = DAT_80024580;
  iVar11 = 0;
  puVar9 = param_2 + 5;
  psVar10 = *(short **)(iGp000002e0 + 0x288);
  do {
    sVar1 = *psVar10;
    psVar10 = psVar10 + 1;
    iVar11 = iVar11 + 1;
    *param_2 = uVar2;
    puVar9[-4] = uVar3;
    puVar8 = (uint *)(param_1 + sVar1 * 4);
    puVar9[-2] = uVar5;
    puVar9[-1] = uVar6;
    *puVar9 = uVar7;
    puVar9[-3] = uVar4;
    puVar9 = puVar9 + 6;
                    /* Probable PsyQ macro: addPrim(). */
    *param_2 = *param_2 & 0xff000000 | *puVar8 & 0xffffff;
    *puVar8 = *puVar8 & 0xff000000 | (uint)param_2 & 0xffffff;
    param_2 = param_2 + 6;
  } while (iVar11 < 0x10);
  return param_2;
}



/* 8005f0e4 */
/* upstream candidate. Purpose unresolved */


void resident_world_flag4_8005f0e4(int param_1)

{
  if (param_1 != 0) {
    *puGp000002e0 = *puGp000002e0 | 4;
    return;
  }
  *puGp000002e0 = *puGp000002e0 & 0xfffffffb;
  return;
}



/* 8005f124 */
/* upstream candidate. loop */


int resident_outline_max_x_8005f124(int param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  iVar1 = 1;
  iVar3 = 0;
  if (1 < param_2) {
    piVar2 = (int *)(param_1 + 0x10);
    do {
      if (*(int *)(iVar3 * 0x10 + param_1) < *piVar2) {
        iVar3 = iVar1;
      }
      iVar1 = iVar1 + 1;
      piVar2 = piVar2 + 4;
    } while (iVar1 < param_2);
  }
  return iVar3;
}



/* 8005f174 */
/* upstream candidate. loop */


int resident_outline_min_x_8005f174(int param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  iVar1 = 1;
  iVar3 = 0;
  if (1 < param_2) {
    piVar2 = (int *)(param_1 + 0x10);
    do {
      if (*piVar2 < *(int *)(iVar3 * 0x10 + param_1)) {
        iVar3 = iVar1;
      }
      iVar1 = iVar1 + 1;
      piVar2 = piVar2 + 4;
    } while (iVar1 < param_2);
  }
  return iVar3;
}



/* 8005f1c4 */
/* upstream candidate. loop */


undefined4 resident_outline_same_facing_8005f1c4(int *param_1,int param_2)

{
  undefined *puVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  undefined local_24 [4];
  uint local_20;
  
  iVar7 = 0;
  iVar5 = 0;
  local_20 = CONCAT22((short)(param_1[param_2 * 4 + -2] >> 1),
                      (short)(param_1[param_2 * 4 + -4] >> 1));
  if (0 < param_2) {
    do {
      uVar3 = local_20;
      puVar1 = local_24 + 3;
      uVar2 = (uint)puVar1 & 3;
      *(uint *)(puVar1 + -uVar2) =
           *(uint *)(puVar1 + -uVar2) & -1 << (uVar2 + 1) * 8 | local_20 >> (3 - uVar2) * 8;
      local_24 = (undefined  [4])local_20;
      local_20 = CONCAT22((short)(param_1[2] >> 1),(short)(*param_1 >> 1));
      iVar4 = resident_normal_clip_800a7418(0,uVar3,local_20);
      if (0 < iVar4) {
        iVar7 = iVar7 + 1;
      }
      iVar5 = iVar5 + 1;
      param_1 = param_1 + 4;
    } while (iVar5 < param_2);
  }
  uVar6 = 1;
  if ((iVar7 != 0) && (uVar6 = 0, iVar7 == param_2)) {
    uVar6 = 1;
  }
  return uVar6;
}



/* 8005f2b4 */
/* upstream candidate. loop / visible returns 0, 1 / invokes trap */


undefined4 resident_clip_screen_line_8005f2b4(short *param_1,short *param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  short *psVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  
  uVar8 = 0;
  uVar5 = 0;
  iVar1 = -param_3;
  iVar2 = -param_4;
  if (*param_1 < iVar1) {
    uVar5 = 1;
  }
  else if (param_3 < *param_1) {
    uVar5 = 2;
  }
  if (param_1[1] < iVar2) {
    uVar5 = uVar5 | 4;
  }
  else if (param_4 < param_1[1]) {
    uVar5 = uVar5 | 8;
  }
  if (*param_2 < iVar1) {
    uVar8 = 1;
  }
  else if (param_3 < *param_2) {
    uVar8 = 2;
  }
  if (param_2[1] < iVar2) {
    uVar8 = uVar8 | 4;
  }
  else if (param_4 < param_2[1]) {
    uVar8 = uVar8 | 8;
  }
  iVar9 = 0;
  uVar3 = uVar5 & uVar8;
  while( true ) {
    if (uVar3 != 0) {
      return 0;
    }
    if ((uVar5 | uVar8) == 0) break;
    if (uVar5 == 0) {
      uVar8 = 0;
      psVar6 = param_1;
      param_1 = param_2;
    }
    else {
      psVar6 = param_2;
      if ((uVar5 & 3) == 0) {
        if ((uVar5 & 0xc) != 0) {
          iVar7 = param_4;
          if ((uVar5 & 4) != 0) {
            iVar7 = iVar2;
          }
          iVar10 = ((int)*param_2 - (int)*param_1) * (iVar7 - param_1[1]);
          iVar4 = (int)param_2[1] - (int)param_1[1];
          if (iVar4 == 0) {
            trap(0x1c00);
          }
          if ((iVar4 == -1) && (iVar10 == -0x80000000)) {
            trap(0x1800);
          }
          param_1[1] = (short)iVar7;
          *param_1 = *param_1 + (short)(iVar10 / iVar4);
        }
      }
      else {
        iVar7 = param_3;
        if ((uVar5 & 1) != 0) {
          iVar7 = iVar1;
        }
        iVar10 = ((int)param_2[1] - (int)param_1[1]) * (iVar7 - *param_1);
        iVar4 = (int)*param_2 - (int)*param_1;
        if (iVar4 == 0) {
          trap(0x1c00);
        }
        if ((iVar4 == -1) && (iVar10 == -0x80000000)) {
          trap(0x1800);
        }
        *param_1 = (short)iVar7;
        param_1[1] = param_1[1] + (short)(iVar10 / iVar4);
      }
    }
    uVar5 = 0;
    if (*param_1 < iVar1) {
      uVar5 = 1;
    }
    else if (param_3 < *param_1) {
      uVar5 = 2;
    }
    if (param_1[1] < iVar2) {
      uVar5 = uVar5 | 4;
    }
    else if (param_4 < param_1[1]) {
      uVar5 = uVar5 | 8;
    }
    iVar9 = iVar9 + 1;
    uVar3 = uVar5 & uVar8;
    param_2 = psVar6;
    if (7 < iVar9) {
      return 1;
    }
  }
  return 1;
}



/* 8005f510 */
/* upstream candidate. invokes trap */


bool resident_clip_segment_height_8005f510(int param_1,int *param_2,int param_3,int *param_4)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = *(int *)(param_1 + 4);
  iVar3 = param_2[1];
  iVar4 = param_3 - iVar2;
  if (iVar3 < 1) {
    if (iVar3 < 0) {
      if (iVar2 < param_3) {
        return false;
      }
      if (iVar3 == 0) {
        trap(0x1c00);
      }
      if ((iVar3 == -1) && (*param_2 * iVar4 == -0x80000000)) {
        trap(0x1800);
      }
      *param_4 = (*param_2 * iVar4) / iVar3;
      iVar3 = param_2[1];
      iVar2 = (param_2[2] * iVar4) / iVar3;
      if (iVar3 == 0) {
        trap(0x1c00);
      }
      if ((iVar3 == -1) && (param_2[2] * iVar4 == -0x80000000)) {
        trap(0x1800);
      }
      param_4[1] = iVar4;
    }
    else {
      if (param_3 != iVar2) {
        return false;
      }
      *param_4 = *param_2;
      iVar2 = param_2[2];
      param_4[1] = iVar4;
    }
  }
  else {
    if (param_3 < iVar2) {
      return false;
    }
    if (iVar3 == 0) {
      trap(0x1c00);
    }
    if ((iVar3 == -1) && (*param_2 * iVar4 == -0x80000000)) {
      trap(0x1800);
    }
    *param_4 = (*param_2 * iVar4) / iVar3;
    iVar3 = param_2[1];
    iVar2 = (param_2[2] * iVar4) / iVar3;
    if (iVar3 == 0) {
      trap(0x1c00);
    }
    if ((iVar3 == -1) && (param_2[2] * iVar4 == -0x80000000)) {
      trap(0x1800);
    }
    param_4[1] = iVar4;
  }
  param_4[2] = iVar2;
  iVar2 = *param_2;
  if (iVar2 < 0) {
    bVar1 = *param_4 < iVar2;
  }
  else {
    bVar1 = iVar2 < *param_4;
  }
  if (bVar1) {
    *param_4 = iVar2;
    param_4[1] = param_2[1];
  }
  iVar2 = param_2[2];
  if (iVar2 < 0) {
    bVar1 = param_4[2] < iVar2;
  }
  else {
    bVar1 = iVar2 < param_4[2];
  }
  if (bVar1) {
    param_4[2] = iVar2;
    param_4[1] = param_2[1];
  }
  return param_4[1] != param_2[1];
}



/* 8005f734 */
/* upstream candidate. invokes ApplyRotMatrixLV, trap */


void resident_unproject_rotated_8005f734(short *param_1,VECTOR *param_2,undefined4 param_3,int param_4)

{
  VECTOR local_18;
  
  local_18.vx = ((int)*param_1 * (int)param_1[2]) / param_4;
  if (param_4 == 0) {
    trap(0x1c00);
  }
  if ((param_4 == -1) && ((int)*param_1 * (int)param_1[2] == -0x80000000)) {
    trap(0x1800);
  }
  local_18.vy = ((int)param_1[1] * (int)param_1[2]) / param_4;
  if (param_4 == 0) {
    trap(0x1c00);
  }
  if ((param_4 == -1) && ((int)param_1[1] * (int)param_1[2] == -0x80000000)) {
    trap(0x1800);
  }
  local_18.vz = (long)param_1[2];
  ApplyRotMatrixLV(&local_18,param_2);
  return;
}



/* 8005f7fc */
/* upstream candidate. invokes ApplyRotMatrixLV, ReadGeomOffset, trap */


void resident_project_rotated_8005f7fc(VECTOR *param_1,short *param_2)

{
  int iVar1;
  VECTOR local_28;
  short local_18;
  short local_14;
  
  iVar1 = resident_read_geom_screen_800a70e8();
  ReadGeomOffset((long *)&local_18,(long *)&local_14);
  ApplyRotMatrixLV(param_1,&local_28);
  if (local_28.vz == 0) {
    local_28.vz = 1;
  }
  if (local_28.vz == 0) {
    trap(0x1c00);
  }
  if ((local_28.vz == -1) && (local_28.vx * iVar1 == -0x80000000)) {
    trap(0x1800);
  }
  *param_2 = local_18 + (short)((local_28.vx * iVar1) / local_28.vz);
  if (local_28.vz == 0) {
    trap(0x1c00);
  }
  if ((local_28.vz == -1) && (local_28.vy * iVar1 == -0x80000000)) {
    trap(0x1800);
  }
  param_2[1] = local_14 + (short)((local_28.vy * iVar1) / local_28.vz);
  return;
}



/* 8005f90c */
/* upstream candidate. loop / invokes ApplyRotMatrixLV, RotMatrixYXZ, RotTrans, RotTransPers, SetRotMatrix, SetTransMatrix, TransposeMatrix, trap */


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void resident_terrain_outline_build_8005f90c(int param_1,int *param_2,short *param_3,int *param_4)

{
  ushort uVar1;
  bool bVar2;
  long *plVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint *puVar7;
  VECTOR *pVVar8;
  VECTOR *pVVar9;
  int iVar10;
  VECTOR *pVVar11;
  int *piVar12;
  int *piVar13;
  int iVar14;
  uint uVar15;
  uint uVar16;
  bool bVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  uint uVar21;
  int iVar22;
  int iVar23;
  VECTOR aVStack_3c0 [4];
  int local_380 [4];
  int local_370 [4];
  int local_360 [4];
  int local_350 [4];
  uint local_340 [4];
  undefined auStack_330 [16];
  undefined auStack_320 [16];
  undefined auStack_310 [16];
  long local_300 [4];
  undefined auStack_2f0 [16];
  undefined auStack_2e0 [16];
  undefined auStack_2d0 [16];
  int local_2c0;
  undefined4 local_2bc;
  int local_2b8;
  int local_2b0;
  undefined4 local_2ac;
  int local_2a8;
  int local_2a0;
  undefined4 local_29c;
  int local_298;
  int local_290;
  undefined4 local_28c;
  int local_288;
  int local_280;
  undefined4 local_27c;
  int local_278;
  int local_270;
  undefined4 local_26c;
  int local_268;
  int local_260;
  undefined4 local_25c;
  int local_258;
  int local_250;
  undefined4 local_24c;
  int local_248;
  VECTOR local_240 [4];
  uint local_200 [4];
  int local_1f0;
  uint local_1ec;
  int local_1e8;
  SVECTOR local_1e0;
  SVECTOR local_1d8;
  SVECTOR local_1d0;
  SVECTOR local_1c8;
  long lStack_1c0;
  undefined2 local_1bc;
  long lStack_1b8;
  undefined2 local_1b4;
  long lStack_1b0;
  undefined2 local_1ac;
  long lStack_1a8;
  undefined2 local_1a4;
  MATRIX MStack_1a0;
  MATRIX MStack_180;
  undefined local_160 [20];
  long local_14c;
  long local_148;
  long local_144;
  int local_140;
  int local_13c;
  int local_138;
  short local_130;
  short local_12e;
  short local_12c;
  short local_12a;
  short local_128;
  short local_126;
  short local_124;
  short local_122;
  short local_120;
  short local_11e;
  short local_11c;
  short local_11a;
  short local_118;
  short local_116;
  short local_114;
  short local_112;
  VECTOR local_110;
  uint local_100 [4];
  uint local_f0 [14];
  int local_b8;
  long local_b4;
  long local_b0 [26];
  long lStack_48;
  long lStack_44;
  int *local_40;
  int local_3c;
  uint local_38;
  long *local_34;
  int local_30;
  int local_2c;
  
  param_4[6] = 0;
  local_3c = resident_read_geom_screen_800a70e8();
  uVar21 = 0xf;
  uVar20 = 0x25;
  iVar4 = ((int)((uint)*(ushort *)(param_1 + 4) << 0x10) >> 0x11) * 0x7fff;
  iVar22 = iVar4 / local_3c;
  if (local_3c == 0) {
    trap(0x1c00);
  }
  if ((local_3c == -1) && (iVar4 == -0x80000000)) {
    trap(0x1800);
  }
  uVar18 = 0;
  uVar1 = *(ushort *)(param_1 + 6);
  local_140 = *param_2 >> 0xc;
  local_40 = &local_140;
  local_13c = param_2[1] >> 0xc;
  local_138 = param_2[2] >> 0xc;
  *param_4 = local_140;
  param_4[1] = local_13c;
  param_4[2] = local_138;
  iVar4 = ((int)((uint)uVar1 << 0x10) >> 0x11) * 0x7fff;
  *(short *)(param_4 + 4) = *param_3;
  local_30 = 0xc0;
  *(short *)((int)param_4 + 0x12) = param_3[1];
  iVar23 = iVar4 / local_3c;
  if (local_3c == 0) {
    trap(0x1c00);
  }
  if ((local_3c == -1) && (iVar4 == -0x80000000)) {
    trap(0x1800);
  }
  local_2c = 0x80;
  *(short *)(param_4 + 5) = param_3[2];
  local_1e0.vx = *param_3;
  local_1e0.vy = 0;
  local_1e0.vz = param_3[2];
  local_38 = (uint)(local_13c < -3000);
  RotMatrixYXZ(&local_1e0,&MStack_1a0);
  TransposeMatrix(&MStack_1a0,&MStack_180);
  MStack_1a0.t[2] = 0;
  MStack_1a0.t[1] = 0;
  MStack_1a0.t[0] = 0;
  MStack_180.t[2] = 0;
  MStack_180.t[1] = 0;
  MStack_180.t[0] = 0;
  local_1e0.vz = 0x7fff;
  local_1d8.vz = 0x7fff;
  local_1d0.vz = 0x7fff;
  local_1c8.vz = 0x7fff;
  local_1d8.vx = (short)iVar22;
  local_1e0.vx = -local_1d8.vx;
  local_1d0.vy = (short)iVar23;
  local_1e0.vy = -local_1d0.vy;
  local_1d8.vy = local_1e0.vy;
  local_1d0.vx = local_1d8.vx;
  local_1c8.vx = local_1e0.vx;
  local_1c8.vy = local_1d0.vy;
  SetRotMatrix(&MStack_1a0);
  SetTransMatrix(&MStack_1a0);
  RotTrans(&local_1e0,aVStack_3c0,&lStack_48);
  RotTrans(&local_1d8,aVStack_3c0 + 1,&lStack_48);
  RotTrans(&local_1d0,aVStack_3c0 + 2,&lStack_48);
  RotTrans(&local_1c8,aVStack_3c0 + 3,&lStack_48);
  local_160._0_2_ = (short)DAT_800b2bf8;
  local_160._2_2_ = DAT_800b2bf8._2_2_;
  local_160._4_2_ = (short)DAT_800b2bfc;
  local_160._6_2_ = DAT_800b2bfc._2_2_;
  local_160._8_2_ = (short)DAT_800b2c00;
  local_160._10_2_ = DAT_800b2c00._2_2_;
  local_160._12_2_ = (short)DAT_800b2c04;
  local_160._14_2_ = DAT_800b2c04._2_2_;
  local_160._16_2_ = (short)DAT_800b2c08;
  local_160._18_2_ = DAT_800b2c08._2_2_;
  local_14c = DAT_800b2c0c;
  local_148 = DAT_800b2c10;
  local_144 = DAT_800b2c14;
  local_200[0] = 0xffffffff;
  local_200[2] = resident_outline_min_x_8005f174(aVStack_3c0,4);
  local_1ec = resident_outline_max_x_8005f124(aVStack_3c0,4);
  pVVar8 = aVStack_3c0;
  do {
    iVar4 = resident_clip_segment_height_8005f510(local_40,pVVar8,0,(int)&aVStack_3c0[0].vx + local_2c);
    if (iVar4 != 0) {
      uVar21 = uVar21 | 0x100 << (uVar18 & 0x1f);
    }
    iVar4 = resident_clip_segment_height_8005f510(local_40,pVVar8,0xfffff448,(int)&aVStack_3c0[0].vx + local_30);
    if (iVar4 != 0) {
      uVar21 = uVar21 | 0x1000 << (uVar18 & 0x1f);
    }
    pVVar8 = pVVar8 + 1;
    uVar18 = uVar18 + 1;
    local_30 = local_30 + 0x10;
    local_2c = local_2c + 0x10;
  } while ((int)uVar18 < 4);
  if ((uVar21 & 0xf00) != 0) {
    SetRotMatrix((MATRIX *)local_160);
    SetTransMatrix((MATRIX *)local_160);
    resident_project_rotated_8005f7fc(local_340,&local_130);
    resident_project_rotated_8005f7fc(auStack_330,&local_12c);
    resident_project_rotated_8005f7fc(auStack_320,&local_128);
    resident_project_rotated_8005f7fc(auStack_310,&local_124);
    local_2c0 = (int)local_130;
    local_2bc = 0;
    local_2b8 = (int)local_12e;
    local_2b0 = (int)local_12c;
    local_2ac = 0;
    local_2a8 = (int)local_12a;
    local_2a0 = (int)local_128;
    local_29c = 0;
    local_298 = (int)local_126;
    local_290 = (int)local_124;
    local_28c = 0;
    local_288 = (int)local_122;
  }
  if ((uVar21 & 0xf000) != 0) {
    SetRotMatrix((MATRIX *)local_160);
    SetTransMatrix((MATRIX *)local_160);
    resident_project_rotated_8005f7fc(local_300,&local_120);
    resident_project_rotated_8005f7fc(auStack_2f0,&local_11c);
    resident_project_rotated_8005f7fc(auStack_2e0,&local_118);
    resident_project_rotated_8005f7fc(auStack_2d0,&local_114);
    local_280 = (int)local_120;
    local_27c = 0;
    local_278 = (int)local_11e;
    local_270 = (int)local_11c;
    local_26c = 0;
    local_268 = (int)local_11a;
    local_260 = (int)local_118;
    local_25c = 0;
    local_258 = (int)local_116;
    local_250 = (int)local_114;
    local_24c = 0;
    local_248 = (int)local_112;
  }
  if ((local_38 != 0) && ((uVar21 & 0xff00) == 0)) {
    return;
  }
  local_1e0.vx = -0x8000;
  local_1e0.vz = 0x7fff;
  local_1d8.vx = 0x7fff;
  local_1e0.vy = -(short)local_13c;
  local_1d8.vz = 0x7fff;
  local_1d0.vx = -0x8000;
  local_1d8.vy = -(short)local_13c;
  local_1d0.vz = 0x7fff;
  local_1c8.vx = 0x7fff;
  local_1d0.vy = -3000 - (short)local_13c;
  local_1c8.vz = 0x7fff;
  local_1c8.vy = -3000 - (short)local_13c;
  SetRotMatrix(&MStack_180);
  RotTransPers(&local_1e0,&lStack_1c0,&lStack_44,&lStack_48);
  RotTransPers(&local_1d8,&lStack_1b8,&lStack_44,&lStack_48);
  RotTransPers(&local_1d0,&lStack_1b0,&lStack_44,&lStack_48);
  local_34 = &lStack_1a8;
  RotTransPers(&local_1c8,local_34,&lStack_44,&lStack_48);
  SetRotMatrix(&MStack_1a0);
  iVar4 = resident_clip_screen_line_8005f2b4(&lStack_1c0,&lStack_1b8,(int)((uint)*(ushort *)(param_1 + 4) << 0x10) >> 0x11
                       ,(int)((uint)*(ushort *)(param_1 + 6) << 0x10) >> 0x11);
  if (iVar4 != 0) {
    local_1bc = 0x7fff;
    local_1b4 = 0x7fff;
    resident_unproject_rotated_8005f734(&lStack_1c0,local_380,local_40,local_3c);
    resident_unproject_rotated_8005f734(&lStack_1b8,local_370,local_40,local_3c);
    uVar21 = uVar21 | 0x30;
    uVar20 = 0x3d;
    local_200[3] = 4;
    local_1f0 = 5;
  }
  iVar4 = resident_clip_screen_line_8005f2b4(&lStack_1b0,local_34,(int)((uint)*(ushort *)(param_1 + 4) << 0x10) >> 0x11,
                       (int)((uint)*(ushort *)(param_1 + 6) << 0x10) >> 0x11);
  if (iVar4 != 0) {
    local_1ac = 0x7fff;
    local_1a4 = 0x7fff;
    resident_unproject_rotated_8005f734(&lStack_1b0,local_360,local_40,local_3c);
    resident_unproject_rotated_8005f734(local_34,local_350,local_40,local_3c);
    uVar21 = uVar21 | 0xc0;
    if (((~uVar20 & 8) != 0) ||
       ((uVar18 = ~uVar20, (uVar20 & 8) != 0 && (uVar18 = ~uVar20, local_360[0] < local_380[0])))) {
      local_200[3] = 6;
      uVar20 = uVar20 | 8;
      uVar18 = ~uVar20;
    }
    if (((uVar18 & 0x10) != 0) || (((uVar20 & 0x10) != 0 && (local_370[0] < local_350[0])))) {
      local_1f0 = 7;
      uVar20 = uVar20 | 0x10;
    }
  }
  bVar17 = false;
  if (local_38 == 0) {
    if (((uVar21 & 0xf00) != 0xf00) && (((uVar21 & 0xf000) != 0xf000 || (local_40[1] == -3000))))
    goto LAB_80060060;
  }
  else if ((uVar21 & 0xf00) != 0xf00) {
    if (((uVar21 & 0xf000) == 0xf000) && (local_40[1] != 0)) {
      bVar17 = true;
    }
    goto LAB_80060060;
  }
  bVar17 = true;
LAB_80060060:
  uVar18 = 0;
  if (bVar17) {
    uVar20 = 0;
    bVar17 = (uVar21 & 0xf000) != 0xf000;
    if (!bVar17) {
      uVar20 = resident_outline_min_x_8005f174(local_300,4);
      uVar18 = resident_outline_max_x_8005f124(local_300,4);
    }
    if ((uVar21 & 0xf00) == 0xf00) {
      uVar20 = resident_outline_min_x_8005f174(local_340,4);
      uVar18 = resident_outline_max_x_8005f124(local_340,4);
    }
    uVar19 = 0;
    puVar7 = local_100;
    uVar15 = 1;
    do {
      if ((~(1 << (uVar18 & 0x1f)) & 0xfU & ~(1 << (uVar20 & 0x1f)) & uVar15) != 0) {
        *puVar7 = uVar19;
        puVar7 = puVar7 + 1;
      }
      uVar19 = uVar19 + 1;
      uVar15 = 1 << (uVar19 & 0x1f);
    } while ((int)uVar19 < 4);
    iVar4 = uVar20 - uVar18;
    if (iVar4 < 0) {
      iVar4 = -iVar4;
    }
    bVar2 = true;
    local_110.pad = uVar18;
    if (iVar4 == 2) {
      uVar18 = (uint)(aVStack_3c0[local_100[1]].vz < aVStack_3c0[local_100[0]].vz);
      local_110.vy = uVar20;
      local_110.vx = local_100[uVar18];
      local_110.vz = local_100[uVar18 ^ 1];
    }
    else {
      uVar15 = (uint)(aVStack_3c0[local_100[1]].vx < aVStack_3c0[local_100[0]].vx);
      uVar19 = local_100[uVar15 ^ 1];
      local_110.vy = local_100[uVar15];
      bVar2 = false;
      local_110.vx = uVar20;
      local_110.vz = uVar19;
      if (aVStack_3c0[uVar19].vz < aVStack_3c0[uVar18].vz) {
        local_110.vx = local_110.vy;
        local_110.vy = uVar20;
        local_110.vz = uVar18;
        local_110.pad = uVar19;
      }
    }
    iVar4 = resident_outline_same_facing_8005f1c4(aVStack_3c0,4);
    if (iVar4 == 0) {
      if ((local_38 == 0) && (local_40[1] != -3000)) {
        if (bVar17) {
          local_200[1] = local_110.vx + 8;
          local_200[2] = local_110.vy + 8;
          local_200[3] = local_110.vz + 8;
          local_1f0 = local_110.pad + 8;
        }
        else {
          local_200[1] = local_110.vx + 0xc;
          local_200[2] = local_110.vy + 0xc;
          local_200[3] = local_110.vz + 0xc;
          local_1f0 = local_110.pad + 0xc;
        }
        local_200[0] = 0xffffffff;
        uVar18 = 0x1f;
      }
      else {
        uVar18 = 0xf;
        if (bVar2) {
          local_200[0] = local_110.vx + 0xc;
          local_200[1] = local_110.vy + 8;
          local_200[2] = local_110.vz + 8;
          local_200[3] = local_110.pad + 8;
        }
        else {
          local_200[0] = local_110.vx + 0xc;
          local_200[1] = local_110.vx + 8;
          local_200[2] = local_110.vy + 8;
          local_200[3] = local_110.vz + 8;
          local_1f0 = local_110.pad + 8;
          uVar18 = 0x3f;
          local_1ec = local_110.pad + 0xc;
        }
      }
    }
    else {
      iVar4 = 0;
      if (local_38 == 0) {
        pVVar9 = &local_110;
        pVVar8 = aVStack_3c0;
        if (*(short *)(param_4 + 4) < 1) {
          iVar4 = 0;
          do {
            plVar3 = &pVVar9->vx;
            pVVar9 = (VECTOR *)&pVVar9->vy;
            iVar4 = iVar4 + 1;
            pVVar8[0x1c].vx = *plVar3 + 8;
            pVVar8 = (VECTOR *)&pVVar8->vy;
          } while (iVar4 < 4);
          uVar18 = 0xf;
        }
        else {
          do {
            plVar3 = &pVVar9->vx;
            pVVar9 = (VECTOR *)&pVVar9->vy;
            iVar4 = iVar4 + 1;
            pVVar8[0x1c].vx = *plVar3 + 0xc;
            pVVar8 = (VECTOR *)&pVVar8->vy;
          } while (iVar4 < 4);
          uVar18 = 0xf;
        }
      }
      else {
        pVVar9 = &local_110;
        pVVar8 = aVStack_3c0;
        do {
          uVar20 = pVVar9->vx;
          if ((uVar21 & 0x100 << (uVar20 & 0x1f)) == 0) {
            pVVar8[0x1c].vx = uVar20;
          }
          else {
            pVVar8[0x1c].vx = uVar20 + 8;
          }
          pVVar8 = (VECTOR *)&pVVar8->vy;
          iVar4 = iVar4 + 1;
          pVVar9 = (VECTOR *)&pVVar9->vy;
        } while (iVar4 < 4);
        uVar18 = 0xf;
      }
    }
  }
  else {
    uVar15 = 0;
    if (local_38 == 0) {
      iVar22 = 0;
      iVar4 = 0x80;
      pVVar8 = &local_110;
      puVar7 = local_f0 + 2;
      uVar18 = 0;
      do {
        if ((uVar21 & 0x100 << (uVar18 & 0x1f)) != 0) {
          uVar15 = *(uint *)((int)&aVStack_3c0[0].vy + iVar4);
          uVar19 = *(uint *)((int)&aVStack_3c0[0].vz + iVar4);
          uVar5 = *(uint *)((int)&aVStack_3c0[0].pad + iVar4);
          *puVar7 = *(uint *)((int)&aVStack_3c0[0].vx + iVar4);
          puVar7[1] = uVar15;
          puVar7[2] = uVar19;
          puVar7[3] = uVar5;
          pVVar8->vx = uVar18 + 8;
          pVVar8 = (VECTOR *)&pVVar8->vy;
          puVar7 = puVar7 + 4;
          iVar22 = iVar22 + 1;
        }
        uVar18 = uVar18 + 1;
        iVar4 = iVar4 + 0x10;
      } while ((int)uVar18 < 4);
      uVar18 = uVar20;
      if (2 < iVar22) {
        iVar4 = resident_outline_min_x_8005f174(local_f0 + 2,iVar22);
        iVar22 = resident_outline_max_x_8005f124(local_f0 + 2,iVar22);
        local_200[2] = (&local_110.vx)[iVar4];
        local_1ec = (&local_110.vx)[iVar22];
      }
    }
    else {
      uVar18 = uVar20 & 0xfffffffe;
      iVar4 = 0;
      iVar22 = 0xc0;
      pVVar9 = &local_110;
      uVar19 = 0;
      pVVar8 = aVStack_3c0;
      do {
        pVVar11 = pVVar8;
        if ((uVar21 & 0x1000 << (uVar19 & 0x1f)) != 0) {
          uVar15 = uVar19 + 0xc;
          pVVar9->vx = uVar15;
          pVVar9 = (VECTOR *)&pVVar9->vy;
          iVar4 = iVar4 + 1;
          pVVar8[0x18].vx = *(long *)((int)&aVStack_3c0[0].vx + iVar22);
          pVVar8[0x18].vy = *(long *)((int)&aVStack_3c0[0].vy + iVar22);
          pVVar11 = pVVar8 + 1;
          pVVar8[0x18].vz = *(long *)((int)&aVStack_3c0[0].vz + iVar22);
        }
        uVar19 = uVar19 + 1;
        iVar22 = iVar22 + 0x10;
        pVVar8 = pVVar11;
      } while ((int)uVar19 < 4);
      if (iVar4 == 2) {
        iVar4 = resident_outline_max_x_8005f124(local_240,2);
        iVar22 = resident_outline_min_x_8005f174(local_240,2);
        local_200[1] = (&local_110.vx)[iVar22];
        local_1e8 = (&local_110.vx)[iVar4];
        uVar18 = uVar18 | 0x42;
      }
      else if (iVar4 < 3) {
        if (iVar4 == 1) {
          if ((uVar20 & 8) != 0) {
            uVar18 = uVar20 & 0xfffffffa;
          }
          if ((uVar18 & 0x10) != 0) {
            uVar18 = uVar18 & 0xffffffdf;
          }
          local_200[0] = local_110.vx;
          uVar18 = uVar18 | 1;
        }
      }
      else if (iVar4 == 3) {
        uVar19 = resident_outline_max_x_8005f124(local_240,3);
        uVar5 = resident_outline_min_x_8005f174(local_240,3);
        local_200[1] = (&local_110.vx)[uVar5];
        local_1e8 = (&local_110.vx)[uVar19];
        uVar6 = 1;
        uVar20 = 0;
        do {
          uVar16 = uVar20;
          if ((~(1 << (uVar19 & 0x1f)) & 7U & ~(1 << (uVar5 & 0x1f)) & uVar6) != 0) break;
          uVar20 = uVar16 + 1;
          uVar6 = 1 << (uVar20 & 0x1f);
          uVar16 = uVar15;
        } while ((int)uVar20 < 3);
        local_200[0] = (&local_110.vx)[uVar16];
        uVar20 = uVar18 | 0x43;
        if ((uVar21 & 0x100 << ((&local_110.vx)[uVar5] - 0xcU & 0x1f)) != 0) {
          local_200[2] = (&local_110.vx)[uVar5] - 4;
          uVar20 = uVar18 | 0x47;
        }
        uVar18 = uVar20;
        if ((uVar21 & 0x100 << ((&local_110.vx)[uVar19] - 0xcU & 0x1f)) != 0) {
          uVar18 = uVar20 | 0x20;
          local_1ec = (&local_110.vx)[uVar19] - 4;
        }
      }
      else if (iVar4 == 4) {
        uVar20 = resident_outline_max_x_8005f124(local_240,4);
        local_100[1] = resident_outline_min_x_8005f174(local_240,4);
        uVar15 = 0;
        puVar7 = local_f0;
        uVar18 = 1;
        do {
          if ((~(1 << (uVar20 & 0x1f)) & 0xfU & ~(1 << (local_100[1] & 0x1f)) & uVar18) != 0) {
            *puVar7 = uVar15;
            puVar7 = puVar7 + 1;
          }
          uVar15 = uVar15 + 1;
          uVar18 = 1 << (uVar15 & 0x1f);
        } while ((int)uVar15 < 4);
        iVar4 = local_100[1] - uVar20;
        if (iVar4 < 0) {
          iVar4 = -iVar4;
        }
        if (iVar4 == 2) {
          uVar18 = (uint)(local_240[local_f0[1]].vz < local_240[local_f0[0]].vz);
          local_100[0] = (&local_110.vx)[local_f0[uVar18]];
          local_100[1] = (&local_110.vx)[local_100[1]];
          local_100[2] = (&local_110.vx)[local_f0[uVar18 ^ 1]];
          local_100[3] = (&local_110.vx)[uVar20];
        }
        else {
          uVar18 = (uint)(local_240[local_f0[1]].vx < local_240[local_f0[0]].vx);
          local_100[3] = local_f0[uVar18 ^ 1];
          if (aVStack_3c0[local_100[3]].vz < aVStack_3c0[uVar20].vz) {
            local_100[0] = local_f0[uVar18];
            local_100[2] = uVar20;
          }
          else {
            local_100[0] = local_100[1];
            local_100[1] = local_f0[uVar18];
            local_100[2] = local_100[3];
            local_100[3] = uVar20;
          }
        }
        local_200[1] = (&local_110.vx)[local_100[0]];
        if ((uVar21 & 0x100 << (local_100[0] & 0x1f)) != 0) {
          local_200[1] = (&local_110.vx)[local_100[0]] + -4;
        }
        local_200[2] = (&local_110.vx)[local_100[1]];
        if ((uVar21 & 0x100 << (local_100[1] & 0x1f)) != 0) {
          local_200[2] = (&local_110.vx)[local_100[1]] - 4;
        }
        local_1ec = (&local_110.vx)[local_100[2]];
        if ((uVar21 & 0x100 << (local_100[2] & 0x1f)) != 0) {
          local_1ec = (&local_110.vx)[local_100[2]] - 4;
        }
        local_1e8 = (&local_110.vx)[local_100[3]];
        if ((uVar21 & 0x100 << (local_100[3] & 0x1f)) != 0) {
          local_1e8 = (&local_110.vx)[local_100[3]] + -4;
        }
        if ((uVar21 & 0x100 << (local_200[2] & 0x1f)) != 0) {
          local_200[2] = local_200[2] + 8;
        }
        uVar18 = 0x66;
        if ((uVar21 & 0x100 << (local_1ec & 0x1f)) != 0) {
          local_1ec = local_1ec + 8;
        }
      }
    }
  }
  iVar22 = 0x7fffffff;
  iVar4 = 0x7fffffff;
  uVar20 = 0;
  local_1e0.vx = 0;
  local_1e0.vy = param_3[1];
  local_1e0.vz = 0;
  RotMatrixYXZ(&local_1e0,&MStack_1a0);
  SetRotMatrix(&MStack_1a0);
  pVVar8 = aVStack_3c0;
  do {
    if ((uVar18 & 1 << (uVar20 & 0x1f)) != 0) {
      iVar23 = pVVar8[0x1c].vx;
      iVar14 = param_4[6];
      if (iVar23 < 0) {
        local_b0[iVar14 * 4] = 0;
        (&local_b8)[iVar14 * 4] = 0;
      }
      else {
        local_110.vx = aVStack_3c0[iVar23].vx;
        local_110.vy = aVStack_3c0[iVar23].vy;
        local_110.vz = aVStack_3c0[iVar23].vz;
        ApplyRotMatrixLV(&local_110,local_240);
        (&local_b8)[iVar14 * 4] = local_240[0].vx;
        local_b0[iVar14 * 4] = local_240[0].vz;
      }
      if ((&local_b8)[iVar14 * 4] < iVar22) {
        iVar22 = (&local_b8)[iVar14 * 4];
      }
      if (local_b0[iVar14 * 4] < iVar4) {
        iVar4 = local_b0[iVar14 * 4];
      }
      param_4[6] = iVar14 + 1;
    }
    uVar20 = uVar20 + 1;
    pVVar8 = (VECTOR *)&pVVar8->vy;
  } while ((int)uVar20 < 7);
  iVar23 = 0;
  if (0 < param_4[6]) {
    piVar12 = &local_b8;
    pVVar8 = aVStack_3c0;
    piVar13 = param_4;
    do {
      *piVar12 = (*piVar12 + -0x8000) - iVar22;
      piVar12[2] = (piVar12[2] + -0x8000) - iVar4;
      iVar14 = pVVar8[0x30].vz;
      if (iVar14 < -0x8000) {
        iVar10 = -0x8000;
      }
      else {
        iVar10 = 0x7fff;
        if (iVar14 < 0x8000) {
          iVar10 = iVar14;
        }
      }
      pVVar8[0x30].vz = iVar10;
      iVar10 = pVVar8[0x30].pad;
      iVar14 = -0x8000;
      if ((-0x8001 < iVar10) && (iVar14 = 0x7fff, iVar10 < 0x8000)) {
        iVar14 = iVar10;
      }
      pVVar8[0x30].pad = iVar14;
      iVar10 = pVVar8[0x31].vx;
      iVar14 = -0x8000;
      if ((-0x8001 < iVar10) && (iVar14 = 0x7fff, iVar10 < 0x8000)) {
        iVar14 = iVar10;
      }
      pVVar8[0x31].vx = iVar14;
      pVVar8 = pVVar8 + 1;
      *(undefined2 *)(piVar13 + 7) = *(undefined2 *)piVar12;
      iVar23 = iVar23 + 1;
      *(undefined2 *)((int)piVar13 + 0x1e) = *(undefined2 *)(piVar12 + 2);
      piVar12 = piVar12 + 4;
      piVar13 = piVar13 + 1;
    } while (iVar23 < param_4[6]);
  }
  iGp000004f4 = iVar22;
  iGp000004f8 = iVar4;
  return;
}



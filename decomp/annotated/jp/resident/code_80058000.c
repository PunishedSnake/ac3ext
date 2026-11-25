/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 80058134 */
/* upstream candidate. visible returns 1 / invokes DecDCToutCallback, VSync */


undefined4 resident_gmv_end_80058134(void)

{
  undefined *puVar1;
  uint uVar2;
  uint *puVar3;
  undefined auStack_10 [4];
  undefined4 uStack_c;
  
  resident_cd_reset_8002c6a8(0,0);
  DecDCToutCallback((func *)0x0);
  puVar1 = auStack_10 + 3;
  uVar2 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar2) =
       *(uint *)(puVar1 + -uVar2) & -1 << (uVar2 + 1) * 8 | DAT_800bcd98 >> (3 - uVar2) * 8;
  auStack_10 = (undefined  [4])DAT_800bcd98;
  uVar2 = (int)&uStack_c + 3U & 3;
  puVar3 = (uint *)(((int)&uStack_c + 3U) - uVar2);
  *puVar3 = *puVar3 & -1 << (uVar2 + 1) * 8 | DAT_800bcd9c >> (3 - uVar2) * 8;
  uStack_c = DAT_800bcd9c;
  VSync(0);
  resident_LoadImage_800a8440(auStack_10,*(undefined4 *)(iGp000004d0 + 0x3c));
  resident_entry_800a8194(0);
  *puGp000002ec = *puGp000002ec & 0xfffffffb;
  return 1;
}



/* 800581c4 */
/* upstream candidate. switch dispatch / visible returns 0x60000007 */


uint resident_gmv_phase3_800581c4(void)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  
  iVar4 = *(int *)(iGp000002ec + 4);
  iVar1 = iGp000004d0 + iVar4 * 8 + 0xc;
  *(int *)(iGp000004d0 + 0x20) = iVar1;
  *(undefined4 *)(iGp000004d0 + 0x1c) = *(undefined4 *)(iGp000004d0 + iVar4 * 4 + 4);
  resident_entry_800a8680(iVar1,2);
  iVar1 = resident_gmv_play_80057720();
  if (iVar1 == 0) {
    if (*(int *)(iGp00000218 + 4) != 0) {
      uVar3 = resident_update_stream_face_display_8002d3f4(*(undefined4 *)(iGp000004d0 + 0x20),*(undefined4 *)(iGp000004d0 + 0x1c));
      *(undefined4 *)(iGp000004d0 + 0x1c) = uVar3;
    }
    resident_entry_800a8788(*(int *)(iGp000004d0 + 0x20) + 4);
    uVar2 = 0;
  }
  else {
    resident_gmv_end_80058134();
    if ((~*(uint *)(iGp000002ec + 0x96c) & 0x10) != 0) {
      switch(*(undefined *)(iGp000002ec + 0x3a8)) {
      case 9:
      case 0x15:
      case 0x17:
      case 0x19:
      case 0x1c:
        return 0x60000007;
      }
    }
    uVar2 = *(uint *)(iGp000002ec + 0x3a0) | 0x60000000;
  }
  return uVar2;
}



/* 800581c8 */
/* unresolved. switch dispatch / visible returns 0x60000007 */


uint resident_entry_800581c8(void)

{
  int in_v0;
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  
  iVar4 = *(int *)(in_v0 + 4);
  iVar1 = iGp000004d0 + iVar4 * 8 + 0xc;
  *(int *)(iGp000004d0 + 0x20) = iVar1;
  *(undefined4 *)(iGp000004d0 + 0x1c) = *(undefined4 *)(iGp000004d0 + iVar4 * 4 + 4);
  resident_entry_800a8680(iVar1,2);
  iVar1 = resident_gmv_play_80057720();
  if (iVar1 == 0) {
    if (*(int *)(iGp00000218 + 4) != 0) {
      uVar3 = resident_update_stream_face_display_8002d3f4(*(undefined4 *)(iGp000004d0 + 0x20),*(undefined4 *)(iGp000004d0 + 0x1c));
      *(undefined4 *)(iGp000004d0 + 0x1c) = uVar3;
    }
    resident_entry_800a8788(*(int *)(iGp000004d0 + 0x20) + 4);
    uVar2 = 0;
  }
  else {
    resident_gmv_end_80058134();
    if ((~*(uint *)(iGp000002ec + 0x96c) & 0x10) != 0) {
      switch(*(undefined *)(iGp000002ec + 0x3a8)) {
      case 9:
      case 0x15:
      case 0x17:
      case 0x19:
      case 0x1c:
        return 0x60000007;
      }
    }
    uVar2 = *(uint *)(iGp000002ec + 0x3a0) | 0x60000000;
  }
  return uVar2;
}



/* 800582f8 */
/* upstream candidate. switch dispatch / visible returns 0, 1 */


undefined4 resident_movie_phase_800582f8(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined2 uStack_18;
  undefined2 uStack_16;
  undefined2 uStack_14;
  undefined2 uStack_12;
  undefined2 uStack_10;
  undefined2 uStack_e;
  undefined2 uStack_c;
  undefined2 uStack_a;
  
  switch(*puGp000004dc) {
  case 0:
    uVar1 = resident_mem_peek_80027478(0);
    resident_stream_player_setup_8005860c(puGp000004dc[0x14],puGp000004dc[0x15],uVar1,0x47c0,
                 (int)*(short *)(puGp000004dc + 0xf),(int)*(short *)((int)puGp000004dc + 0x3e),
                 (int)*(short *)(puGp000004dc + 0x10),(int)*(short *)((int)puGp000004dc + 0x42),
                 (int)*(short *)(puGp000004dc + 0x11),(int)*(short *)((int)puGp000004dc + 0x46),
                 (int)*(short *)(puGp000004dc + 0x12),(int)*(short *)((int)puGp000004dc + 0x4a));
    resident_stream_video_request_80058800();
    *puGp000004dc = 1;
    break;
  case 1:
    if (puGp000002ec[1] == 0) {
      puGp000002ec[1] = 0;
      iVar2 = resident_movie_wait_8005889c(1);
      if (iVar2 == 0) {
        iVar2 = puGp000004dc[0x18];
        puGp000004dc[0x18] = iVar2 + -1;
        if (iVar2 + -1 < 1) {
          *(undefined *)(iGp000004e0 + 0xa0) = 1;
        }
        if (*(char *)(iGp000004e0 + 0xa0) != '\0') {
          if (*(int *)(iGp0000022c + 4) != 0) {
            resident_radio_face_8002cc44(0xff,0,0);
          }
          *puGp000004dc = 3;
        }
      }
      else {
        *puGp000004dc = 2;
      }
    }
    *(int *)(iGp000004e0 + 4) = *(int *)(iGp000004e0 + 4) + 1;
    break;
  case 2:
    if ((puGp000002ec[0x4b] & 0x40) != 0) {
      *(undefined *)(iGp000004e0 + 0xa0) = 1;
    }
    iVar2 = resident_movie_tick_8005911c(0);
    if (iVar2 != 0) {
      *puGp000004dc = 3;
      *(undefined4 *)(iGp000004e0 + 4) = 0;
    }
    break;
  case 3:
    resident_stream_video_reset_80058864();
    resident_stream_video_ready_80058888();
    uStack_14 = 0x140;
    uStack_18 = 0;
    uStack_16 = 0;
    uStack_12 = 0x1e0;
    resident_ClearImage_800a8318(&uStack_18,0,0,0);
    if (puGp000002ec[1] != 0) {
      return 0;
    }
    *puGp000004dc = 4;
    break;
  case 4:
    uStack_c = 0x140;
    uStack_10 = 0;
    uStack_e = 0;
    uStack_a = 0x1e0;
    resident_ClearImage_800a8318(&uStack_10,0,0,0);
    *puGp000004dc = 5;
    break;
  case 5:
    *puGp000004dc = 6;
    break;
  case 6:
    *puGp000002ec = *puGp000002ec & 0xefffffff;
    puGp000002d4[5] = 2;
    puGp000002d4[1] = 0;
    *puGp000002d4 = *puGp000002d4 | 5;
    *puGp000004dc = 7;
    break;
  case 7:
    *puGp000004dc = 8;
    break;
  case 8:
    *puGp000004dc = 9;
    break;
  case 9:
    return 1;
  }
  return 0;
}



/* 800582fc */
/* unresolved. switch dispatch / visible returns 0, 1 */


undefined4 resident_entry_800582fc(void)

{
  undefined4 *in_v0;
  undefined4 uVar1;
  int iVar2;
  undefined2 local_18;
  undefined2 local_16;
  undefined2 local_14;
  undefined2 local_12;
  undefined2 local_10;
  undefined2 local_e;
  undefined2 local_c;
  undefined2 local_a;
  
  switch(*in_v0) {
  case 0:
    uVar1 = resident_mem_peek_80027478(0);
    resident_stream_player_setup_8005860c(puGp000004dc[0x14],puGp000004dc[0x15],uVar1,0x47c0,
                 (int)*(short *)(puGp000004dc + 0xf),(int)*(short *)((int)puGp000004dc + 0x3e),
                 (int)*(short *)(puGp000004dc + 0x10),(int)*(short *)((int)puGp000004dc + 0x42),
                 (int)*(short *)(puGp000004dc + 0x11),(int)*(short *)((int)puGp000004dc + 0x46),
                 (int)*(short *)(puGp000004dc + 0x12),(int)*(short *)((int)puGp000004dc + 0x4a));
    resident_stream_video_request_80058800();
    *puGp000004dc = 1;
    break;
  case 1:
    if (puGp000002ec[1] == 0) {
      puGp000002ec[1] = 0;
      iVar2 = resident_movie_wait_8005889c(1);
      if (iVar2 == 0) {
        iVar2 = puGp000004dc[0x18];
        puGp000004dc[0x18] = iVar2 + -1;
        if (iVar2 + -1 < 1) {
          *(undefined *)(iGp000004e0 + 0xa0) = 1;
        }
        if (*(char *)(iGp000004e0 + 0xa0) != '\0') {
          if (*(int *)(iGp0000022c + 4) != 0) {
            resident_radio_face_8002cc44(0xff,0,0);
          }
          *puGp000004dc = 3;
        }
      }
      else {
        *puGp000004dc = 2;
      }
    }
    *(int *)(iGp000004e0 + 4) = *(int *)(iGp000004e0 + 4) + 1;
    break;
  case 2:
    if ((puGp000002ec[0x4b] & 0x40) != 0) {
      *(undefined *)(iGp000004e0 + 0xa0) = 1;
    }
    iVar2 = resident_movie_tick_8005911c(0);
    if (iVar2 != 0) {
      *puGp000004dc = 3;
      *(undefined4 *)(iGp000004e0 + 4) = 0;
    }
    break;
  case 3:
    resident_stream_video_reset_80058864();
    resident_stream_video_ready_80058888();
    local_14 = 0x140;
    local_18 = 0;
    local_16 = 0;
    local_12 = 0x1e0;
    resident_ClearImage_800a8318(&local_18,0,0,0);
    if (puGp000002ec[1] != 0) {
      return 0;
    }
    *puGp000004dc = 4;
    break;
  case 4:
    local_c = 0x140;
    local_10 = 0;
    local_e = 0;
    local_a = 0x1e0;
    resident_ClearImage_800a8318(&local_10,0,0,0);
    *puGp000004dc = 5;
    break;
  case 5:
    *puGp000004dc = 6;
    break;
  case 6:
    *puGp000002ec = *puGp000002ec & 0xefffffff;
    puGp000002d4[5] = 2;
    puGp000002d4[1] = 0;
    *puGp000002d4 = *puGp000002d4 | 5;
    *puGp000004dc = 7;
    break;
  case 7:
    *puGp000004dc = 8;
    break;
  case 8:
    *puGp000004dc = 9;
    break;
  case 9:
    return 1;
  }
  return 0;
}



/* 8005860c */
/* upstream candidate. Purpose unresolved */


int resident_stream_player_setup_8005860c(undefined4 param_1,undefined4 param_2,int param_3,int param_4,undefined2 param_5,
                undefined2 param_6,undefined2 param_7,undefined2 param_8,undefined2 param_9,
                undefined2 param_10,undefined2 param_11,undefined2 param_12)

{
  int iVar1;
  undefined4 local_28;
  undefined4 local_24;
  uint local_20;
  int local_1c;
  undefined2 local_18;
  undefined2 local_16;
  undefined2 local_14;
  undefined2 local_12;
  undefined2 local_10;
  undefined2 local_e;
  undefined2 local_c;
  undefined2 local_a;
  
  local_1c = param_3 + 0xd8;
  local_20 = param_4 + 3U & 0xfffffffc;
  iVar1 = local_1c + local_20;
  local_18 = param_5;
  local_16 = param_6;
  local_14 = param_7;
  local_12 = param_8;
  local_10 = param_9;
  local_e = param_10;
  local_c = param_11;
  local_a = param_12;
  local_28 = param_2;
  local_24 = param_1;
  iGp000004e0 = param_3;
  resident_stream_player_reset_800586ac(&local_28);
  resident_cd_reset_8002c6a8(0,0);
  return iVar1;
}



/* 800586ac */
/* upstream candidate. loop */


void resident_stream_player_reset_800586ac(undefined *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  *(undefined4 *)(puGp000004e0 + 0xcc) = *(undefined4 *)(param_1 + 4);
  *(undefined4 *)(puGp000004e0 + 0xd0) = *(undefined4 *)(param_1 + 8);
  *(undefined4 *)(puGp000004e0 + 0xd4) = *(undefined4 *)(param_1 + 0xc);
  puGp000004e0[0xa1] = *param_1;
  puGp000004e0[0x9e] = 0;
  puGp000004e0[0x9f] = 0;
  puGp000004e0[0xa0] = 0;
  puGp000004e0[10] = 0;
  puGp000004e0[1] = 0;
  iVar7 = 0;
  *(undefined4 *)(puGp000004e0 + 0xc) = 0;
  *(undefined4 *)(puGp000004e0 + 4) = 0;
  *puGp000004e0 = 0;
  puGp000004e0[0x10] = 0;
  iVar6 = 0;
  *(undefined2 *)(puGp000004e0 + 8) = 0;
  do {
    iVar2 = 0;
    iVar5 = 0;
    iVar4 = iVar6;
    do {
      iVar3 = 0;
      puGp000004e0[iVar4 + 0x12] = 0;
      *(undefined2 *)(puGp000004e0 + iVar4 + 0x14) = 0;
      *(undefined2 *)(puGp000004e0 + iVar4 + 0x16) = 0;
      iVar1 = iVar5;
      do {
        *(undefined2 *)(puGp000004e0 + iVar1 + iVar6 + 0x18) = 0xffff;
        iVar3 = iVar3 + 1;
        iVar1 = iVar1 + 2;
      } while (iVar3 < 4);
      iVar5 = iVar5 + 0xe;
      iVar2 = iVar2 + 1;
      iVar4 = iVar4 + 0xe;
    } while (iVar2 < 5);
    iVar7 = iVar7 + 1;
    iVar6 = iVar6 + 0x46;
  } while (iVar7 < 2);
  iVar7 = 0;
  iVar6 = 0;
  do {
    iVar4 = 0;
    do {
      iVar2 = iVar4 + iVar6;
      iVar4 = iVar4 + 1;
      puGp000004e0[iVar2 + 0xa2] = 0;
    } while (iVar4 < 0x14);
    iVar7 = iVar7 + 1;
    iVar6 = iVar6 + 0x14;
  } while (iVar7 < 2);
  return;
}



/* 80058800 */
/* upstream candidate. Purpose unresolved */


void resident_stream_video_request_80058800(void)

{
  undefined4 uVar1;
  
  uVar1 = 0x2000;
  if (*(int *)(iGp0000022c + 4) != 0) {
    uVar1 = 0x3000;
  }
  resident_kcd_request_video_8002c928(*(undefined4 *)(iGp000004e0 + 0xcc),*(undefined4 *)(iGp000004e0 + 0xd4),
               *(undefined4 *)(iGp000004e0 + 0xd0),uVar1,resident_stream_video_complete_80058854);
  return;
}



/* 80058804 */
/* unresolved. Purpose unresolved */


void resident_entry_80058804(void)

{
  int in_v0;
  undefined4 uVar1;
  
  uVar1 = 0x2000;
  if (*(int *)(in_v0 + 4) != 0) {
    uVar1 = 0x3000;
  }
  resident_kcd_request_video_8002c928(*(undefined4 *)(iGp000004e0 + 0xcc),*(undefined4 *)(iGp000004e0 + 0xd4),
               *(undefined4 *)(iGp000004e0 + 0xd0),uVar1,resident_stream_video_complete_80058854);
  return;
}



/* 80058854 */
/* upstream candidate. body: *(undefined *)(iGp000004e0 + 0xa0) = 1; return; */


void resident_stream_video_complete_80058854(void)

{
  *(undefined *)(iGp000004e0 + 0xa0) = 1;
  return;
}



/* 80058864 */
/* upstream candidate. visible returns 1 / body: FUN_8002c6a8(0,0); return 1; */


undefined4 resident_stream_video_reset_80058864(void)

{
  resident_cd_reset_8002c6a8(0,0);
  return 1;
}



/* 80058888 */
/* upstream candidate. body: return *(char *)(iGp000004e0 + 0x9e) == '\0'; */


bool resident_stream_video_ready_80058888(void)

{
  return *(char *)(iGp000004e0 + 0x9e) == '\0';
}



/* 8005889c */
/* upstream candidate. loop / visible returns 1 / invokes VSync */


undefined4 resident_movie_wait_8005889c(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  int local_10;
  
  if (param_1 == 0) {
    local_10 = 0x78;
    do {
      iVar1 = resident_movie_poll_80058938(iGp000004e0);
      if (iVar1 != 0) {
        return 1;
      }
      resident_kcd_pump_8002c4dc();
      VSync(0);
      local_10 = local_10 + -1;
    } while (-1 < local_10);
    *(undefined *)(iGp000004e0 + 0xa0) = 1;
    uVar2 = 1;
  }
  else {
    iVar1 = resident_movie_poll_80058938(iGp000004e0);
    uVar2 = 1;
    if (iVar1 == 0) {
      uVar2 = 0;
    }
  }
  return uVar2;
}



/* 80058938 */
/* upstream candidate. switch dispatch / loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_movie_poll_80058938(undefined *param_1)

{
  undefined2 *puVar1;
  byte bVar2;
  byte bVar3;
  char cVar4;
  short sVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 *puVar8;
  int iVar9;
  ushort *puVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  short sVar14;
  uint uVar15;
  int local_18;
  int local_14;
  
  iVar6 = resident_kcd_ring_get_8002b9ec(&local_18,&local_14);
  uVar7 = 0;
  if (iVar6 == 0) {
    if (*(short *)(local_14 + 6) == 0) {
      param_1[0xa0] = 1;
    }
    bVar2 = *(byte *)(local_14 + 0xc);
    uVar15 = (uint)*(byte *)(local_14 + 0xf);
    bVar3 = *(byte *)(local_14 + 0x13);
    cVar4 = *(char *)(local_14 + 0xd);
    iVar6 = 0;
    if (uVar15 < 2) {
      puVar10 = (ushort *)(local_18 + 0x14);
      do {
        if (*puVar10 != 0) {
          *puVar10 = *puVar10 | 0x8000;
        }
        iVar6 = iVar6 + 1;
        puVar10 = puVar10 + 1;
      } while (iVar6 < 0x100);
    }
    else {
      iVar6 = 0x23d;
      puVar8 = (undefined4 *)(local_18 + 0x8f4);
      do {
        iVar6 = iVar6 + 1;
        *puVar8 = puVar8[1];
        puVar8 = puVar8 + 1;
      } while (iVar6 < 0x465);
    }
    if (uVar15 == (bVar3 & 0xf) + 0xf) {
      param_1[0x9e] = param_1[0x9e] == '\0';
      iVar6 = 0;
      if (cVar4 == '\x01') {
        param_1[0x9e] = 0;
      }
      iVar13 = 0;
      do {
        param_1[iVar13 + (uint)(byte)param_1[0x9e] * 0x46 + 0x12] = 0;
        iVar12 = 0;
        *(undefined2 *)(param_1 + iVar13 + (uint)(byte)param_1[0x9e] * 0x46 + 0x14) = 0xffff;
        *(undefined2 *)(param_1 + iVar13 + (uint)(byte)param_1[0x9e] * 0x46 + 0x16) = 0xffff;
        iVar11 = iVar13;
        do {
          iVar12 = iVar12 + 1;
          iVar9 = iVar11 + (uint)(byte)param_1[0x9e] * 0x46;
          iVar11 = iVar11 + 2;
          *(undefined2 *)(param_1 + iVar9 + 0x18) = 0;
        } while (iVar12 < 4);
        iVar6 = iVar6 + 1;
        iVar13 = iVar13 + 0xe;
      } while (iVar6 < 5);
    }
    switch(uVar15) {
    case 2:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xb1] = *(byte *)(local_14 + 0x13) >> 4;
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xb5] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 3:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xb0] = *(byte *)(local_14 + 0x13) >> 4;
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xb4] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 4:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xaf] = *(byte *)(local_14 + 0x13) >> 4;
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xb3] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 5:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xae] = *(byte *)(local_14 + 0x13) >> 4;
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xb2] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 6:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xad] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 7:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xac] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 8:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xab] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 9:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xaa] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 10:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xa9] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 0xb:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xa8] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 0xc:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xa7] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 0xd:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xa6] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 0xe:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xa5] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 0xf:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xa4] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 0x10:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xa3] = *(byte *)(local_14 + 0x13) >> 4;
      break;
    case 0x11:
      param_1[(uint)(byte)param_1[0x9e] * 0x14 + 0xa2] = *(byte *)(local_14 + 0x13) >> 4;
    }
    if ((*(byte *)(local_14 + 0x10) & 0xf) == 1) {
      iVar11 = 0;
      iVar13 = (uint)(*(byte *)(local_14 + 0x10) >> 4) * 0xe;
      param_1[iVar13 + (uint)(byte)param_1[0x9e] * 0x46 + 0x12] = *(byte *)(local_14 + 0x11) & 0xf;
      *(undefined2 *)(param_1 + iVar13 + (uint)(byte)param_1[0x9e] * 0x46 + 0x14) =
           *(undefined2 *)(local_14 + 0x14);
      *(undefined2 *)(param_1 + iVar13 + (uint)(byte)param_1[0x9e] * 0x46 + 0x16) =
           *(undefined2 *)(local_14 + 0x16);
      iVar6 = local_14;
      do {
        puVar1 = (undefined2 *)(iVar6 + 0x18);
        iVar6 = iVar6 + 2;
        iVar11 = iVar11 + 1;
        *(undefined2 *)(param_1 + iVar13 + (uint)(byte)param_1[0x9e] * 0x46 + 0x18) = *puVar1;
        iVar13 = iVar13 + 2;
      } while (iVar11 < 4);
    }
    if ((bVar2 & 0xf) == 0) {
      if (uVar15 < 2) {
        iVar6 = uVar15 * 8;
        *(undefined2 *)(iVar6 + -0x7ff38800) = 0x300;
        *(undefined2 *)(iVar6 + -0x7ff387fc) = 0x100;
        *(undefined2 *)(iVar6 + -0x7ff387fa) = 1;
        if (param_1[0x9e] == '\0') {
          if (uVar15 == 0) {
            _DAT_800c7802 = 0x119;
          }
          else if (uVar15 == 1) {
            _DAT_800c780a = 0x118;
          }
        }
        else if (uVar15 == 0) {
          _DAT_800c7802 = 0x11b;
        }
        else if (uVar15 == 1) {
          _DAT_800c780a = 0x11a;
        }
      }
      else {
        sVar14 = 0x380;
        if (param_1[0x9e] == '\0') {
          sVar14 = 0x300;
        }
        iVar11 = uVar15 - 2;
        iVar13 = uVar15 * 8;
        iVar6 = iVar11;
        if (iVar11 < 0) {
          iVar6 = uVar15 + 1;
        }
        sVar5 = (short)(iVar6 >> 2);
        *(short *)(iVar13 + -0x7ff38800) = sVar14 + ((short)iVar11 + sVar5 * -4 + -3) * -0x20;
        *(short *)(&DAT_800c7802 + iVar13) = (sVar5 + -3) * -0x46;
        *(undefined2 *)(iVar13 + -0x7ff387fc) = 0x20;
        *(undefined2 *)(iVar13 + -0x7ff387fa) = 0x46;
      }
      *(int *)(uVar15 * 4 + -0x7ff38760) = local_18 + 0x14;
      resident_LoadImage_800a8440(uVar15 * 8 + -0x7ff38800);
    }
    if (bVar2 >> 4 == 1) {
      if (cVar4 == '\x01') {
        *param_1 = 2;
      }
      else {
        *param_1 = 1;
      }
    }
    resident_kcd_ring_free_8002bbe0(local_14);
    uVar7 = 1;
  }
  return uVar7;
}



/* 8005911c */
/* upstream candidate. Purpose unresolved */


bool resident_movie_tick_8005911c(void)

{
  undefined *puVar1;
  uint *puVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  undefined auStack_10 [4];
  undefined4 uStack_c;
  
  if (*pcGp000004e0 != '\0') {
    if (*pcGp000004e0 == '\x01') {
      pcGp000004e0[0x9f] = pcGp000004e0[0x9f] ^ 1;
      *(short *)(pcGp000004e0 + 8) = *(short *)(pcGp000004e0 + 8) + 1;
    }
    else {
      pcGp000004e0[0x9f] = '\0';
      *(undefined2 *)(pcGp000004e0 + 8) = 0;
      pcGp000004e0[1] = '\x01';
    }
    *pcGp000004e0 = '\0';
    pcGp000004e0[0x10] = '\0';
    *(undefined4 *)(pcGp000004e0 + 4) = 0;
    pcGp000004e0[10] = '\0';
  }
  if (pcGp000004e0[1] == '\x01') {
    uVar3 = resident_movie_draw_cues_800592e0(pcGp000004e0,*(undefined4 *)(iGp000004dc + 0x34),
                         *(undefined4 *)(iGp000004dc + 0x38));
  }
  else {
    puVar1 = auStack_10 + 3;
    uVar4 = (uint)puVar1 & 3;
    *(uint *)(puVar1 + -uVar4) =
         *(uint *)(puVar1 + -uVar4) & -1 << (uVar4 + 1) * 8 | DAT_800bcda4 >> (3 - uVar4) * 8;
    auStack_10 = (undefined  [4])DAT_800bcda4;
    uVar4 = (int)&uStack_c + 3U & 3;
    puVar2 = (uint *)(((int)&uStack_c + 3U) - uVar4);
    *puVar2 = *puVar2 & -1 << (uVar4 + 1) * 8 | DAT_800bcda8 >> (3 - uVar4) * 8;
    uStack_c = DAT_800bcda8;
    iVar5 = *(int *)(pcGp000004e0 + 4);
    uVar4 = iVar5 - 0x1e;
    if (uVar4 < 0xb5) {
      if (uVar4 < 0x40) {
        iVar6 = uVar4 * -0x40 + 0x1000;
      }
      else {
        iVar6 = 0;
        if (0x33 < iVar5 - 0x5eU) {
          iVar6 = 0x1000;
          if (iVar5 - 0x92U < 0x40) {
            iVar6 = (iVar5 - 0x92U) * 0x40;
          }
        }
      }
      if (iVar6 < 0) {
        iVar6 = 0;
      }
      uVar3 = resident_noise_rect_800846cc(*(int *)(iGp000004dc + 0x38) + 0xc,*(undefined4 *)(iGp000004dc + 0x34),
                           auStack_10,iVar6);
      *(undefined4 *)(iGp000004dc + 0x34) = uVar3;
    }
    uVar3 = resident_movie_draw_border_8005a2c4(*(undefined4 *)(iGp000004dc + 0x34),*(undefined4 *)(iGp000004dc + 0x38));
  }
  *(undefined4 *)(iGp000004dc + 0x34) = uVar3;
  resident_movie_poll_80058938(pcGp000004e0);
  *(int *)(pcGp000004e0 + 4) = *(int *)(pcGp000004e0 + 4) + 1;
  return pcGp000004e0[0xa0] == '\x01';
}



/* 80059120 */
/* unresolved. Purpose unresolved */


bool resident_entry_80059120(void)

{
  undefined *puVar1;
  uint *puVar2;
  undefined4 uVar3;
  char *in_v1;
  uint uVar4;
  int iVar5;
  int iVar6;
  undefined auStack_10 [4];
  undefined4 uStack_c;
  
  if (*in_v1 != '\0') {
    if (*in_v1 == '\x01') {
      in_v1[0x9f] = in_v1[0x9f] ^ 1;
      *(short *)(puGp000004e0 + 8) = *(short *)(puGp000004e0 + 8) + 1;
    }
    else {
      in_v1[0x9f] = '\0';
      *(undefined2 *)(puGp000004e0 + 8) = 0;
      puGp000004e0[1] = 1;
    }
    *puGp000004e0 = 0;
    puGp000004e0[0x10] = 0;
    *(undefined4 *)(puGp000004e0 + 4) = 0;
    puGp000004e0[10] = 0;
  }
  if (puGp000004e0[1] == '\x01') {
    uVar3 = resident_movie_draw_cues_800592e0(puGp000004e0,*(undefined4 *)(iGp000004dc + 0x34),
                         *(undefined4 *)(iGp000004dc + 0x38));
  }
  else {
    puVar1 = auStack_10 + 3;
    uVar4 = (uint)puVar1 & 3;
    *(uint *)(puVar1 + -uVar4) =
         *(uint *)(puVar1 + -uVar4) & -1 << (uVar4 + 1) * 8 | DAT_800bcda4 >> (3 - uVar4) * 8;
    auStack_10 = (undefined  [4])DAT_800bcda4;
    uVar4 = (int)&uStack_c + 3U & 3;
    puVar2 = (uint *)(((int)&uStack_c + 3U) - uVar4);
    *puVar2 = *puVar2 & -1 << (uVar4 + 1) * 8 | DAT_800bcda8 >> (3 - uVar4) * 8;
    uStack_c = DAT_800bcda8;
    iVar5 = *(int *)(puGp000004e0 + 4);
    uVar4 = iVar5 - 0x1e;
    if (uVar4 < 0xb5) {
      if (uVar4 < 0x40) {
        iVar6 = uVar4 * -0x40 + 0x1000;
      }
      else {
        iVar6 = 0;
        if (0x33 < iVar5 - 0x5eU) {
          iVar6 = 0x1000;
          if (iVar5 - 0x92U < 0x40) {
            iVar6 = (iVar5 - 0x92U) * 0x40;
          }
        }
      }
      if (iVar6 < 0) {
        iVar6 = 0;
      }
      uVar3 = resident_noise_rect_800846cc(*(int *)(iGp000004dc + 0x38) + 0xc,*(undefined4 *)(iGp000004dc + 0x34),
                           auStack_10,iVar6);
      *(undefined4 *)(iGp000004dc + 0x34) = uVar3;
    }
    uVar3 = resident_movie_draw_border_8005a2c4(*(undefined4 *)(iGp000004dc + 0x34),*(undefined4 *)(iGp000004dc + 0x38));
  }
  *(undefined4 *)(iGp000004dc + 0x34) = uVar3;
  resident_movie_poll_80058938(puGp000004e0);
  *(int *)(puGp000004e0 + 4) = *(int *)(puGp000004e0 + 4) + 1;
  return puGp000004e0[0xa0] == '\x01';
}



/* 800592e0 */
/* upstream candidate. switch dispatch */


void resident_movie_draw_cues_800592e0(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined uVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = param_1 + (uint)*(byte *)(param_1 + 0x9f) * 0x46 + (uint)*(byte *)(param_1 + 0x10) * 0xe;
  if (*(int *)(param_1 + 4) == (int)*(short *)(iVar2 + 0x16) + (int)*(short *)(iVar2 + 0x1e)) {
    *(undefined *)(param_1 + 10) = 0;
    *(undefined4 *)(param_1 + 0xc) = 0;
    *(char *)(param_1 + 0x10) = *(char *)(param_1 + 0x10) + '\x01';
  }
  iVar2 = param_1 + (uint)*(byte *)(param_1 + 0x9f) * 0x46 + (uint)*(byte *)(param_1 + 0x10) * 0xe;
  if (*(int *)(param_1 + 4) == (int)*(short *)(iVar2 + 0x14)) {
    uVar1 = *(undefined *)(iVar2 + 0x12);
    *(undefined4 *)(param_1 + 0xc) = 0;
    *(undefined *)(param_1 + 10) = uVar1;
  }
  switch(*(undefined *)(param_1 + 10)) {
  case 0:
    param_2 = resident_movie_draw_bank_80059488(param_1,param_2,param_3);
    goto switchD_800593c0_caseD_a;
  case 1:
    uVar3 = resident_movie_draw_bank_80059488(param_1,param_2,param_3);
    param_2 = resident_movie_draw_crossfade_800598bc(param_1,uVar3,param_3);
    break;
  case 2:
  case 3:
  case 4:
  case 5:
    uVar3 = resident_movie_draw_bank_80059488(param_1,param_2,param_3);
    param_2 = resident_movie_draw_fade_80059bd8(param_1,uVar3,param_3);
    break;
  case 6:
    param_2 = resident_movie_draw_zoom_80059e1c(param_1,param_2,param_3);
    break;
  case 7:
    param_2 = resident_movie_draw_shrink_8005a034(param_1,param_2,param_3);
    break;
  case 8:
  case 9:
    param_2 = resident_movie_draw_bank_80059488(param_1,param_2,param_3);
    break;
  default:
    goto switchD_800593c0_caseD_a;
  }
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
switchD_800593c0_caseD_a:
  resident_movie_draw_border_8005a2c4(param_2,param_3);
  return;
}



/* 80059488 */
/* upstream candidate. loop / visible returns param_2 / invokes trap */


uint * resident_movie_draw_bank_80059488(int param_1,uint *param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  char cVar3;
  int iVar4;
  short sVar5;
  short sVar6;
  undefined *puVar7;
  int iVar8;
  undefined4 uVar9;
  int iVar10;
  int iVar11;
  uint uVar12;
  uint uVar13;
  
  iVar8 = 0;
  uVar9 = 0;
  sVar6 = 0x80;
  cVar3 = *(char *)(param_1 + 10);
  if (cVar3 == '\x01') {
    iVar1 = param_1 + (uint)*(byte *)(iGp000004e0 + 0x9f) * 0x46 +
                      (uint)*(byte *)(iGp000004e0 + 0x10) * 0xe;
    iVar4 = ((int)*(short *)(iVar1 + 0x16) - (int)*(short *)(iVar1 + 0x14)) + -1;
    iVar1 = *(int *)(param_1 + 0xc) * -0x80;
    if (iVar4 == 0) {
      trap(0x1c00);
    }
    if ((iVar4 == -1) && (iVar1 == -0x80000000)) {
      trap(0x1800);
    }
    iVar1 = iVar1 / iVar4 + 0x80;
    sVar6 = (short)iVar1;
    iVar4 = iVar1 * 0x10000;
    if (0x80 < iVar1 * 0x10000 >> 0x10) {
      sVar6 = 0x80;
      iVar4 = 0x800000;
    }
    if (iVar4 < 0) {
      sVar6 = 0;
    }
    cVar3 = *(char *)(param_1 + 10);
  }
  if (cVar3 == '\b') {
    iVar1 = param_1 + (uint)*(byte *)(param_1 + 0x9f) * 0x46 + (uint)*(byte *)(param_1 + 0x10) * 0xe
    ;
    sVar6 = *(short *)(iVar1 + 0x1a);
    iVar4 = (uint)*(ushort *)(iVar1 + 0x18) << 0x10;
    if (*(short *)(iVar1 + 0x18) == 0) {
      sVar6 = 8;
      iVar4 = 0x100000;
    }
    iVar4 = iVar4 >> 0x10;
    sVar5 = 0;
    if (*(int *)(param_1 + 0xc) < iVar4 << 1) {
      sVar5 = *(short *)(param_1 + 0xc);
    }
    iVar1 = (int)sVar5;
    iVar10 = iVar1 * iVar1 * -(int)sVar6;
    iVar11 = iVar4 * iVar4;
    if (iVar11 == 0) {
      trap(0x1c00);
    }
    if ((iVar11 == -1) && (iVar10 == -0x80000000)) {
      trap(0x1800);
    }
    iVar1 = iVar1 * sVar6 * 2;
    if (iVar4 == 0) {
      trap(0x1c00);
    }
    if ((iVar4 == -1) && (iVar1 == -0x80000000)) {
      trap(0x1800);
    }
    iVar1 = iVar10 / iVar11 + iVar1 / iVar4 + 0x80;
    sVar6 = (short)iVar1;
    iVar4 = iVar1 * 0x10000;
    if (0xff < iVar1 * 0x10000 >> 0x10) {
      sVar6 = 0xff;
      iVar4 = 0xff0000;
    }
    if (iVar4 < 0) {
      sVar6 = 0;
    }
  }
  uVar2 = (uint)sVar6;
  iVar1 = 0;
  puVar7 = (undefined *)((int)param_2 + 6);
  do {
    iVar4 = iVar1;
    if (iVar1 < 0) {
      iVar4 = iVar1 + 3;
    }
    iVar10 = 0x2e;
    if ((iVar4 >> 2 != 3) && (iVar10 = 0x46, iVar4 >> 2 == 4)) {
      iVar10 = 0x18;
    }
    if (*(char *)(param_1 + 0x9f) == '\0') {
      uVar9 = 0x9c;
      if (iVar1 < 0x10) {
        uVar9 = 0x8c;
      }
      iVar8 = 0x4670;
      if (*(char *)(param_1 + iVar1 + 0xa2) == '\0') {
        iVar8 = 0x4630;
      }
    }
    else if (*(char *)(param_1 + 0x9f) == '\x01') {
      uVar9 = 0x9e;
      if (iVar1 < 0x10) {
        uVar9 = 0x8e;
      }
      iVar8 = 0x46f0;
      if (*(char *)(iVar1 + param_1 + 0xb6) == '\0') {
        iVar8 = 0x46b0;
      }
    }
    iVar4 = iVar1;
    if (iVar1 < 0) {
      iVar4 = iVar1 + 3;
    }
    iVar4 = iVar4 >> 2;
    uVar12 = (iVar1 + iVar4 * -4) * 0x40;
    if (iVar4 == 3) {
      iVar4 = 0x136;
      uVar13 = 0xd2;
    }
    else if (iVar4 == 4) {
      iVar4 = 0x164;
      uVar13 = 0;
    }
    else {
      iVar4 = iVar1;
      if (iVar1 < 0) {
        iVar4 = iVar1 + 3;
      }
      uVar13 = iVar10 * (iVar4 >> 2);
      iVar4 = uVar13 + 100;
    }
    *(int *)(puVar7 + 6) = iVar4 << 0x10 | (int)(short)((ushort)uVar12 | 0x20);
    *(uint *)(puVar7 + 0xe) = iVar10 << 0x10 | 0x40;
    *(uint *)(puVar7 + 2) = uVar2 << 0x10 | uVar2 << 8 | uVar2;
    puVar7[5] = 100;
    *(undefined4 *)(puVar7 + -2) = uVar9;
    *(uint *)(puVar7 + 10) = iVar8 << 0x10 | (uVar13 & 0xff) << 8 | uVar12 & 0xff;
    puVar7[1] = 0xe1;
    *puVar7 = 0;
    puVar7 = puVar7 + 0x18;
    iVar1 = iVar1 + 1;
    *param_2 = *(uint *)(param_3 + 0xc) | 0x5000000;
    *(uint *)(param_3 + 0xc) = (uint)param_2 & 0xffffff;
    param_2 = param_2 + 6;
  } while (iVar1 < 0x14);
  return param_2;
}



/* 800598bc */
/* upstream candidate. loop / visible returns param_2 / invokes trap */


uint * resident_movie_draw_crossfade_800598bc(int param_1,uint *param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  short sVar4;
  uint *puVar5;
  uint *puVar6;
  int iVar7;
  uint uVar8;
  byte bVar9;
  int iVar10;
  uint uVar11;
  uint uVar12;
  
  iVar1 = param_1 + (uint)*(byte *)(iGp000004e0 + 0x9f) * 0x46 +
                    (uint)*(byte *)(iGp000004e0 + 0x10) * 0xe;
  iVar3 = ((int)*(short *)(iVar1 + 0x16) - (int)*(short *)(iVar1 + 0x14)) + -1;
  iVar1 = *(int *)(param_1 + 0xc) << 7;
  iVar10 = iVar1 / iVar3;
  if (iVar3 == 0) {
    trap(0x1c00);
  }
  if ((iVar3 == -1) && (iVar1 == -0x80000000)) {
    trap(0x1800);
  }
  iVar1 = 0;
  uVar8 = 0;
  bVar9 = *(byte *)(param_1 + 0x9f) ^ 1;
  if (0x80 < (short)iVar10) {
    iVar10 = 0x80;
  }
  sVar4 = (short)iVar10;
  iVar3 = 0;
  if (iVar10 << 0x10 < 0) {
    sVar4 = 0;
  }
  uVar2 = (uint)sVar4;
  puVar5 = param_2 + 1;
  do {
    iVar10 = iVar3;
    if (iVar3 < 0) {
      iVar10 = iVar3 + 3;
    }
    iVar7 = 0x2e;
    if ((iVar10 >> 2 != 3) && (iVar7 = 0x46, iVar10 >> 2 == 4)) {
      iVar7 = 0x18;
    }
    if (bVar9 == 0) {
      uVar8 = 0xbc;
      if (iVar3 < 0x10) {
        uVar8 = 0xac;
      }
      iVar1 = 0x4670;
      if (*(char *)(param_1 + iVar3 + 0xa2) == '\0') {
        iVar1 = 0x4630;
      }
    }
    else if (bVar9 == 1) {
      uVar8 = 0xbe;
      if (iVar3 < 0x10) {
        uVar8 = 0xae;
      }
      iVar1 = 0x46f0;
      if (*(char *)(iVar3 + param_1 + 0xb6) == '\0') {
        iVar1 = 0x46b0;
      }
    }
    iVar10 = iVar3;
    if (iVar3 < 0) {
      iVar10 = iVar3 + 3;
    }
    iVar10 = iVar10 >> 2;
    uVar11 = (iVar3 + iVar10 * -4) * 0x40;
    if (iVar10 == 3) {
      iVar10 = 0x136;
      uVar12 = 0xd2;
    }
    else if (iVar10 == 4) {
      iVar10 = 0x164;
      uVar12 = 0;
    }
    else {
      iVar10 = iVar3;
      if (iVar3 < 0) {
        iVar10 = iVar3 + 3;
      }
      uVar12 = iVar7 * (iVar10 >> 2);
      iVar10 = uVar12 + 100;
    }
    iVar3 = iVar3 + 1;
    puVar5[1] = iVar10 << 0x10 | (int)(short)((ushort)uVar11 | 0x20);
    *puVar5 = uVar2 << 0x10 | uVar2 << 8 | uVar2 | 0x66000000;
    puVar5[2] = iVar1 << 0x10 | (uVar12 & 0xff) << 8 | uVar11 & 0xff;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    puVar5[3] = iVar7 << 0x10 | 0x40;
    *(byte *)((int)puVar5 + 3) = *(byte *)((int)puVar5 + 3) | 2;
    *param_2 = *(uint *)(param_3 + 8) | 0x4000000;
    puVar6 = param_2 + 5;
    *(uint *)(param_3 + 8) = (uint)param_2 & 0xffffff;
    *(undefined *)((int)puVar5 + 0x13) = 1;
    puVar5[5] = uVar8 | 0xe1000200;
    puVar5 = puVar5 + 7;
                    /* Probable PsyQ macro: addPrim(). */
    *puVar6 = *puVar6 & 0xff000000 | *(uint *)(param_3 + 8) & 0xffffff;
    *(uint *)(param_3 + 8) = *(uint *)(param_3 + 8) & 0xff000000 | (uint)puVar6 & 0xffffff;
    param_2 = param_2 + 7;
  } while (iVar3 < 0x14);
  return param_2;
}



/* 80059bd8 */
/* upstream candidate. invokes trap */


uint * resident_movie_draw_fade_80059bd8(int param_1,uint *param_2,int param_3)

{
  byte bVar1;
  short sVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint *puVar7;
  short sVar8;
  
  sVar8 = 0;
  uVar6 = 0;
  iVar5 = param_1 + (uint)*(byte *)(param_1 + 0x9f) * 0x46 + (uint)*(byte *)(param_1 + 0x10) * 0xe;
  sVar2 = *(short *)(iVar5 + 0x1a);
  iVar3 = (uint)*(ushort *)(iVar5 + 0x14) + (uint)*(ushort *)(iVar5 + 0x18);
  if (*(short *)(iVar5 + 0x1a) == 0) {
    sVar2 = *(short *)(iVar5 + 0x16);
  }
  iVar5 = (int)sVar2 - (iVar3 * 0x10000 >> 0x10);
  bVar1 = *(byte *)(param_1 + 10);
  if (bVar1 == 3) {
LAB_80059ca4:
    sVar8 = -0xff;
    uVar6 = 0xff;
  }
  else {
    if (bVar1 < 4) {
      if (bVar1 != 2) goto LAB_80059cb0;
    }
    else if (bVar1 != 4) {
      if (bVar1 != 5) goto LAB_80059cb0;
      goto LAB_80059ca4;
    }
    sVar8 = 0xff;
    uVar6 = 0;
  }
LAB_80059cb0:
  if (iVar3 * 0x10000 >> 0x10 <= *(int *)(param_1 + 4)) {
    iVar3 = *(int *)(param_1 + 0xc) * (int)sVar8;
    if (iVar5 == 0) {
      trap(0x1c00);
    }
    if ((iVar5 == -1) && (iVar3 == -0x80000000)) {
      trap(0x1800);
    }
    uVar6 = uVar6 + iVar3 / iVar5;
  }
  uVar4 = 0xff;
  if (((short)uVar6 < 0x100) && (uVar4 = uVar6, (short)uVar6 < 0)) {
    uVar4 = 0;
  }
  uVar6 = 0;
  uVar4 = uVar4 & 0xff;
  param_2[1] = uVar4 << 0x10 | uVar4 << 8 | uVar4 | 0x62000000;
  param_2[2] = 0x640020;
  param_2[3] = 0x1180100;
  *param_2 = *(uint *)(param_3 + 4) | 0x3000000;
  *(uint *)(param_3 + 4) = (uint)param_2 & 0xffffff;
  bVar1 = *(byte *)(param_1 + 10);
  puVar7 = param_2 + 4;
  if (1 < bVar1) {
    if (bVar1 < 4) {
      uVar6 = 0x20;
    }
    else if (bVar1 < 6) {
      uVar6 = 0x40;
    }
  }
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
  *(undefined *)((int)param_2 + 0x13) = 1;
  param_2[5] = uVar6 | 0xe1000200;
                    /* Probable PsyQ macro: addPrim(). */
  *puVar7 = *puVar7 & 0xff000000 | *(uint *)(param_3 + 4) & 0xffffff;
  *(uint *)(param_3 + 4) = *(uint *)(param_3 + 4) & 0xff000000 | (uint)puVar7 & 0xffffff;
  return param_2 + 6;
}



/* 80059e1c */
/* upstream candidate. invokes trap */


/* WARNING: Removing unreachable block (ram,0x80059e78) */
/* WARNING: Removing unreachable block (ram,0x80059eac) */

uint * resident_movie_draw_zoom_80059e1c(int param_1,uint *param_2,int param_3)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  
  uVar8 = (uint)*(byte *)(param_1 + 0x9f);
  param_1 = param_1 + uVar8 * 0x46 + (uint)*(byte *)(param_1 + 0x10) * 0xe;
  iVar3 = (int)*(short *)(param_1 + 0x1c);
  if (iVar3 == 0) {
    trap(0x1c00);
  }
  if (iVar3 == 0) {
    trap(0x1c00);
  }
  iVar10 = 0;
  iVar11 = 0;
  iVar4 = 0x100 / iVar3 << 0x10;
  bVar1 = *(byte *)(param_1 + 0x18);
  iVar5 = 0x118 / iVar3 << 0x10;
  bVar2 = *(byte *)(param_1 + 0x1a);
  if (uVar8 == 0) {
    iVar11 = 0x8c;
    iVar10 = 0x4630;
  }
  else if (uVar8 == 1) {
    iVar11 = 0x8e;
    iVar10 = 0x46b0;
  }
  param_2[1] = 0x808080;
  param_2[2] = 0x640020;
  uVar7 = (uint)bVar2 - ((iVar5 >> 0x10) - (iVar5 >> 0x1f) >> 1) & 0xff;
  uVar8 = uVar7 << 8;
  uVar9 = (uint)bVar1 - ((iVar4 >> 0x10) - (iVar4 >> 0x1f) >> 1) & 0xff;
  param_2[3] = iVar10 << 0x10 | uVar8 | uVar9;
  uVar6 = (uVar9 + (int)(short)(0x100 / iVar3)) - 1;
  param_2[4] = 0x640120;
  param_2[5] = iVar11 << 0x10 | uVar8 | uVar6;
  uVar8 = (uVar7 + (int)(short)(0x118 / iVar3) + -1) * 0x100;
  *(undefined *)((int)param_2 + 3) = 9;
  param_2[8] = 0x17c0120;
  param_2[6] = 0x17c0020;
  param_2[7] = uVar8 | uVar9;
  param_2[9] = uVar8 | uVar6;
                    /* Probable PsyQ macro: setPolyFT4() */
  *(undefined *)((int)param_2 + 7) = 0x2c;
                    /* Probable PsyQ macro: addPrim(). */
  *param_2 = *param_2 & 0xff000000 | *(uint *)(param_3 + 0xc) & 0xffffff;
  *(uint *)(param_3 + 0xc) = *(uint *)(param_3 + 0xc) & 0xff000000 | (uint)param_2 & 0xffffff;
  return param_2 + 10;
}



/* 8005a034 */
/* upstream candidate. loop / visible returns param_2 */


uint * resident_movie_draw_shrink_8005a034(int param_1,uint *param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  undefined *puVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  int iVar12;
  int iVar13;
  uint uVar14;
  int local_30;
  
  iVar1 = *(int *)(param_1 + 0xc);
  iVar12 = 0;
  iVar8 = 0;
  iVar13 = 100;
  uVar3 = iVar1 * 4;
  if ((int)((uVar3 & 0xff) + ((iVar1 * -8 + 0x118) * 0x10000 >> 0x10)) < 0x100) {
    local_30 = 1;
    uVar11 = 0x118;
    uVar10 = iVar1 * -8 + 0x18;
  }
  else {
    local_30 = 2;
    uVar11 = uVar3 + 0x100;
    uVar10 = ~uVar3;
  }
  iVar7 = 0;
  if (local_30 != 0) {
    uVar9 = iVar1 * 3 & 0xff;
    uVar14 = uVar9 + (~(iVar1 * 6) & 0xffU);
    puVar6 = (undefined *)((int)param_2 + 7);
    do {
      if (iVar7 == 1) {
        uVar3 = 0;
        iVar13 = *(int *)(param_1 + 0xc) * 4 + 0x164;
        uVar10 = *(int *)(param_1 + 0xc) * -4 + 0x18;
        uVar11 = uVar10;
      }
      if (*(char *)(param_1 + 0x9f) == '\0') {
        iVar8 = 0x9c;
        if (iVar7 == 0) {
          iVar8 = 0x8c;
        }
        iVar12 = 0x4630;
      }
      else if (*(char *)(param_1 + 0x9f) == '\x01') {
        iVar8 = 0x9e;
        if (iVar7 == 0) {
          iVar8 = 0x8e;
        }
        iVar12 = 0x46b0;
      }
      uVar4 = (int)(short)iVar13 << 0x10;
      *(uint *)(puVar6 + 1) = uVar4 | 0x20;
      uVar5 = (uVar3 & 0xff) << 8;
      *(uint *)(puVar6 + 5) = iVar12 << 0x10 | uVar5 | uVar9;
      *(uint *)(puVar6 + 0xd) = iVar8 << 0x10 | uVar5 | uVar14;
      uVar5 = ((int)(short)iVar13 + (int)(short)uVar11) * 0x10000;
      *(uint *)(puVar6 + 0x11) = uVar5 | 0x20;
      uVar2 = ((uVar3 & 0xff) + (uVar10 & 0xff)) * 0x100;
      *(uint *)(puVar6 + 0x15) = uVar2 | uVar9;
      puVar6[-4] = 9;
      *(undefined4 *)(puVar6 + -3) = 0x808080;
      *(uint *)(puVar6 + 9) = uVar4 | 0x120;
      *(uint *)(puVar6 + 0x19) = uVar5 | 0x120;
      *(uint *)(puVar6 + 0x1d) = uVar2 | uVar14;
      *puVar6 = 0x2c;
      puVar6 = puVar6 + 0x28;
      iVar7 = iVar7 + 1;
                    /* Probable PsyQ macro: addPrim(). */
      *param_2 = *param_2 & 0xff000000 | *(uint *)(param_3 + 0xc) & 0xffffff;
      *(uint *)(param_3 + 0xc) = *(uint *)(param_3 + 0xc) & 0xff000000 | (uint)param_2 & 0xffffff;
      param_2 = param_2 + 10;
    } while (iVar7 < local_30);
  }
  return param_2;
}



/* 8005a2c4 */
/* upstream candidate. loop / invokes rand */


/* WARNING: Removing unreachable block (ram,0x8005a674) */
/* WARNING: Removing unreachable block (ram,0x8005a67c) */
/* WARNING: Removing unreachable block (ram,0x8005a57c) */
/* WARNING: Removing unreachable block (ram,0x8005a584) */
/* WARNING: Removing unreachable block (ram,0x8005a56c) */
/* WARNING: Removing unreachable block (ram,0x8005a508) */
/* WARNING: Removing unreachable block (ram,0x8005a4d4) */
/* WARNING: Removing unreachable block (ram,0x8005a3c8) */
/* WARNING: Removing unreachable block (ram,0x8005a308) */
/* WARNING: Removing unreachable block (ram,0x8005a30c) */
/* WARNING: Removing unreachable block (ram,0x8005a358) */
/* WARNING: Removing unreachable block (ram,0x8005a3d8) */
/* WARNING: Removing unreachable block (ram,0x8005a3e0) */
/* WARNING: Removing unreachable block (ram,0x8005a4e4) */
/* WARNING: Removing unreachable block (ram,0x8005a4ec) */
/* WARNING: Removing unreachable block (ram,0x8005a518) */
/* WARNING: Removing unreachable block (ram,0x8005a520) */
/* WARNING: Removing unreachable block (ram,0x8005a664) */
/* WARNING: Removing unreachable block (ram,0x8005a5f8) */
/* WARNING: Removing unreachable block (ram,0x8005a600) */
/* WARNING: Removing unreachable block (ram,0x8005a5e8) */

uint * resident_movie_draw_border_8005a2c4(uint *param_1,uint *param_2)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  uint *puVar4;
  byte *pbVar5;
  int iVar6;
  uint uVar7;
  short sVar8;
  uint *puVar9;
  uint uVar10;
  uint *puVar11;
  uint *puVar12;
  int *piVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  uint uVar18;
  uint local_168 [38];
  byte local_d0 [152];
  int local_38;
  undefined4 local_30;
  int local_2c;
  
  puVar11 = &DAT_80024420;
  puVar12 = local_168;
  do {
    puVar9 = puVar12;
    puVar4 = puVar11;
    uVar7 = puVar4[1];
    uVar10 = puVar4[2];
    uVar18 = puVar4[3];
    *puVar9 = *puVar4;
    puVar9[1] = uVar7;
    puVar9[2] = uVar10;
    puVar9[3] = uVar18;
    puVar11 = puVar4 + 4;
    puVar12 = puVar9 + 4;
  } while (puVar4 + 4 != (uint *)0x800244b0);
  uVar7 = puVar4[5];
  uVar10 = (int)puVar9 + 0x13U & 3;
  puVar11 = (uint *)(((int)puVar9 + 0x13U) - uVar10);
  *puVar11 = *puVar11 & -1 << (uVar10 + 1) * 8 | uRam800244b0 >> (3 - uVar10) * 8;
  puVar9[4] = uRam800244b0;
  uVar10 = (int)puVar9 + 0x17U & 3;
  puVar11 = (uint *)(((int)puVar9 + 0x17U) - uVar10);
  *puVar11 = *puVar11 & -1 << (uVar10 + 1) * 8 | uVar7 >> (3 - uVar10) * 8;
  puVar9[5] = uVar7;
  if (*(int *)(iGp000002ec + 0x24) % 0x50 == 0x4f) {
    iVar17 = 0;
    iVar16 = 0;
    do {
      iVar14 = 0;
      local_2c = iVar17 << 2;
      do {
        iVar3 = rand();
        *(char *)(iVar14 + iVar16 + -0x7ff38710) = (char)((iVar3 * 8) / 0x7fff);
        iVar3 = rand();
        iVar14 = iVar14 + 1;
        *(int *)(local_2c + -0x7ff38670) = (iVar3 * 4) / 0x7fff;
      } while (iVar14 < 0x26);
      iVar17 = iVar17 + 1;
      iVar16 = iVar16 + 0x26;
    } while (iVar17 < 4);
  }
  iVar14 = (*(int *)(iGp000002ec + 0x24) % 0x50) / 8;
  iVar17 = 0;
  iVar16 = 0;
  do {
    iVar15 = 0;
    piVar13 = (int *)(iVar17 * 4 + -0x7ff38670);
    iVar3 = iVar16;
    do {
      if (iVar14 % 10 < 5) {
        bVar2 = (char)((int)(iVar14 * ((uint)*(byte *)((int)local_168 + iVar15 + *piVar13 * 0x26) +
                                      (uint)*(byte *)(iVar3 + -0x7ff38710))) / 5) + 0x10;
      }
      else {
        bVar2 = *(byte *)(iVar3 + -0x7ff38710);
        pbVar5 = (byte *)((int)local_168 + iVar15 + *piVar13 * 0x26);
        bVar2 = (*pbVar5 + bVar2 + '\x10') -
                (char)((int)((iVar14 + -5) * ((uint)*pbVar5 + (uint)bVar2)) / 5);
      }
      local_d0[iVar3] = bVar2;
      iVar15 = iVar15 + 1;
      iVar3 = iVar3 + 1;
    } while (iVar15 < 0x26);
    iVar17 = iVar17 + 1;
    iVar16 = iVar16 + 0x26;
  } while (iVar17 < 4);
  iVar16 = 0;
  local_2c = 0;
  local_30 = 0x3a030303;
  local_38 = 1;
  do {
    if (iVar16 == 1) {
      iVar14 = 0;
      iVar17 = 100;
      puVar11 = param_1 + 7;
      do {
        puVar12 = param_1;
        iVar6 = iVar17 + 8;
        uVar10 = iVar17 << 0x10;
        iVar17 = iVar17 + 8;
        iVar3 = iVar14 + local_2c;
        iVar15 = iVar14 + local_38;
        iVar14 = iVar14 + 1;
        bVar2 = local_d0[iVar3];
        bVar1 = local_d0[iVar15];
        uVar7 = iVar6 * 0x10000;
        puVar11[-5] = uVar10 | 0x120;
        puVar11[-1] = uVar7 | 0x120;
        puVar11[-6] = 0x3affffff;
        puVar11[-4] = 0x30303;
        puVar11[-2] = 0xffffff;
        *puVar11 = 0x30303;
        puVar11[-3] = uVar10 | 0x120 - bVar2;
        puVar11[1] = uVar7 | 0x120 - bVar1;
        puVar11 = puVar11 + 9;
        *puVar12 = *param_2 | 0x8000000;
        *param_2 = (uint)puVar12 & 0xffffff;
        param_1 = puVar12 + 9;
      } while (iVar14 < 0x24);
      puVar11 = puVar12 + 0x11;
      iVar17 = 0;
      do {
        puVar12 = param_1;
        iVar14 = iVar17 + 1;
        puVar11[-7] = 0x3affffff;
        puVar11[-3] = 0x3affffff;
        puVar11[-5] = 0x3a030303;
        puVar11[-1] = 0x3a030303;
        uVar7 = (iVar17 * 4 + 100) * 0x10000;
        puVar11[-6] = uVar7 | 0x120;
        puVar11[-4] = uVar7 | 0x120U - (((iVar17 * iVar17) / 2 + iVar17 * -8 + 0x20) * 0x10000 >>
                                       0x10);
        uVar7 = (iVar14 * 4 + 100) * 0x10000;
        puVar11[-2] = uVar7 | 0x120;
        *puVar11 = uVar7 | 0x120U - (((iVar14 * iVar14) / 2 + iVar14 * -8 + 0x20) * 0x10000 >> 0x10)
        ;
        puVar11 = puVar11 + 9;
        *puVar12 = *param_2 | 0x8000000;
        *param_2 = (uint)puVar12 & 0xffffff;
        param_1 = puVar12 + 9;
        iVar17 = iVar14;
      } while (iVar14 < 8);
      puVar12 = puVar12 + 0x11;
      iVar17 = 0;
      do {
        iVar14 = iVar17 + 1;
        puVar12[-7] = 0x3affffff;
        puVar12[-3] = 0x3affffff;
        puVar12[-5] = 0x3a030303;
        puVar12[-1] = 0x3a030303;
        uVar10 = (iVar17 * 4 + 0x15c) * 0x10000;
        puVar12[-6] = uVar10 | 0x120;
        uVar7 = (iVar14 * 4 + 0x15c) * 0x10000;
        puVar12[-4] = uVar10 | 0x120U - ((iVar17 * iVar17 - (iVar17 * iVar17 >> 0x1f)) * 0x8000 >>
                                        0x10);
        puVar12[-2] = uVar7 | 0x120;
        *puVar12 = uVar7 | 0x120U - ((iVar14 * iVar14 - (iVar14 * iVar14 >> 0x1f)) * 0x8000 >> 0x10)
        ;
        puVar12 = puVar12 + 9;
        *param_1 = *param_2 | 0x8000000;
        *param_2 = (uint)param_1 & 0xffffff;
        param_1 = param_1 + 9;
        iVar17 = iVar14;
      } while (iVar14 < 8);
    }
    else if (iVar16 < 2) {
      if (iVar16 == 0) {
        iVar14 = 0;
        iVar17 = 100;
        puVar11 = param_1 + 7;
        do {
          puVar12 = param_1;
          iVar6 = iVar17 + 8;
          uVar10 = iVar17 << 0x10;
          iVar17 = iVar17 + 8;
          iVar3 = iVar14 + local_2c;
          iVar15 = iVar14 + local_38;
          iVar14 = iVar14 + 1;
          bVar2 = local_d0[iVar3];
          bVar1 = local_d0[iVar15];
          uVar7 = iVar6 * 0x10000;
          puVar11[-5] = uVar10 | 0x20;
          puVar11[-1] = uVar7 | 0x20;
          puVar11[-6] = 0x3affffff;
          puVar11[-4] = 0x30303;
          puVar11[-2] = 0xffffff;
          *puVar11 = 0x30303;
          puVar11[-3] = uVar10 | bVar2 + 0x20;
          puVar11[1] = uVar7 | bVar1 + 0x20;
          puVar11 = puVar11 + 9;
          *puVar12 = *param_2 | 0x8000000;
          *param_2 = (uint)puVar12 & 0xffffff;
          param_1 = puVar12 + 9;
        } while (iVar14 < 0x24);
        puVar11 = puVar12 + 0x11;
        iVar17 = 0;
        do {
          puVar12 = param_1;
          iVar14 = iVar17 + 1;
          puVar11[-7] = 0x3affffff;
          puVar11[-3] = 0x3affffff;
          puVar11[-5] = 0x3a030303;
          puVar11[-1] = 0x3a030303;
          uVar7 = (iVar17 * 4 + 100) * 0x10000;
          puVar11[-6] = uVar7 | 0x20;
          puVar11[-4] = uVar7 | (((iVar17 * iVar17) / 2 + iVar17 * -8 + 0x20) * 0x10000 >> 0x10) +
                                0x20U;
          uVar7 = (iVar14 * 4 + 100) * 0x10000;
          puVar11[-2] = uVar7 | 0x20;
          *puVar11 = uVar7 | (((iVar14 * iVar14) / 2 + iVar14 * -8 + 0x20) * 0x10000 >> 0x10) +
                             0x20U;
          puVar11 = puVar11 + 9;
          *puVar12 = *param_2 | 0x8000000;
          *param_2 = (uint)puVar12 & 0xffffff;
          param_1 = puVar12 + 9;
          iVar17 = iVar14;
        } while (iVar14 < 8);
        puVar12 = puVar12 + 0x11;
        iVar17 = 0;
        do {
          iVar14 = iVar17 + 1;
          puVar12[-7] = 0x3affffff;
          puVar12[-3] = 0x3affffff;
          puVar12[-5] = 0x3a030303;
          puVar12[-1] = 0x3a030303;
          uVar10 = (iVar17 * 4 + 0x15c) * 0x10000;
          puVar12[-6] = uVar10 | 0x20;
          uVar7 = (iVar14 * 4 + 0x15c) * 0x10000;
          puVar12[-4] = uVar10 | ((iVar17 * iVar17 - (iVar17 * iVar17 >> 0x1f)) * 0x8000 >> 0x10) +
                                 0x20U;
          puVar12[-2] = uVar7 | 0x20;
          *puVar12 = uVar7 | ((iVar14 * iVar14 - (iVar14 * iVar14 >> 0x1f)) * 0x8000 >> 0x10) +
                             0x20U;
          puVar12 = puVar12 + 9;
          *param_1 = *param_2 | 0x8000000;
          *param_2 = (uint)param_1 & 0xffffff;
          param_1 = param_1 + 9;
          iVar17 = iVar14;
        } while (iVar14 < 8);
      }
    }
    else if (iVar16 == 2) {
      iVar14 = 0;
      iVar17 = 0x20;
      puVar11 = param_1 + 7;
      do {
        iVar3 = iVar17 + 8;
        sVar8 = (short)iVar17;
        iVar17 = iVar17 + 8;
        uVar7 = iVar3 * 0x10000 >> 0x10;
        bVar2 = local_d0[iVar14 + local_38];
        iVar3 = iVar14 + local_2c;
        iVar14 = iVar14 + 1;
        bVar1 = local_d0[iVar3];
        puVar11[-5] = (int)sVar8 | 0x640000;
        puVar11[-1] = uVar7 | 0x640000;
        puVar11[-6] = 0x3affffff;
        puVar11[-4] = 0x30303;
        puVar11[-2] = 0xffffff;
        *puVar11 = 0x30303;
        puVar11[-3] = (bVar1 + 100) * 0x10000 | (int)sVar8;
        puVar11[1] = (bVar2 + 100) * 0x10000 | uVar7;
        puVar11 = puVar11 + 9;
        *param_1 = *param_2 | 0x8000000;
        *param_2 = (uint)param_1 & 0xffffff;
        param_1 = param_1 + 9;
      } while (iVar14 < 0x21);
    }
    else if (iVar16 == 3) {
      iVar14 = 0;
      iVar17 = 0x20;
      puVar11 = param_1 + 7;
      do {
        iVar3 = iVar17 + 8;
        sVar8 = (short)iVar17;
        iVar17 = iVar17 + 8;
        uVar7 = iVar3 * 0x10000 >> 0x10;
        bVar2 = local_d0[iVar14 + local_38];
        iVar3 = iVar14 + local_2c;
        iVar14 = iVar14 + 1;
        bVar1 = local_d0[iVar3];
        puVar11[-5] = (int)sVar8 | 0x17c0000;
        puVar11[-1] = uVar7 | 0x17c0000;
        puVar11[-6] = 0x3affffff;
        puVar11[-4] = 0x30303;
        puVar11[-2] = 0xffffff;
        *puVar11 = 0x30303;
        puVar11[-3] = (0x17c - (uint)bVar1) * 0x10000 | (int)sVar8;
        puVar11[1] = (0x17c - (uint)bVar2) * 0x10000 | uVar7;
        puVar11 = puVar11 + 9;
        *param_1 = *param_2 | 0x8000000;
        *param_2 = (uint)param_1 & 0xffffff;
        param_1 = param_1 + 9;
      } while (iVar14 < 0x21);
    }
    local_2c = local_2c + 0x26;
    iVar16 = iVar16 + 1;
    local_38 = local_38 + 0x26;
  } while (iVar16 < 4);
  *(undefined *)((int)param_1 + 3) = 1;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
  param_1[1] = 0xe1000240;
                    /* Probable PsyQ macro: addPrim(). */
  *param_1 = *param_1 & 0xff000000 | *param_2 & 0xffffff;
  *param_2 = *param_2 & 0xff000000 | (uint)param_1 & 0xffffff;
  return param_1 + 2;
}



/* 8005ae8c */
/* upstream candidate. Purpose unresolved */


void resident_movie_mission_init_8005ae8c(void)

{
  undefined *puVar1;
  short sVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined local_20 [4];
  undefined local_1c [4];
  undefined2 local_18;
  undefined2 local_16;
  undefined2 local_14;
  undefined2 local_12;
  
  *puGp000002ec = *puGp000002ec | 0x10000000;
  puGp000002d4[5] = 0;
  resident_heap_set_80027538(*(undefined4 *)(iGp000002e0 + 0x2b8));
  *(undefined *)(puGp000002d4 + 4) = 0;
  puGp000002d4[1] = 1;
  *(undefined *)((int)puGp000002d4 + 0x11) = 0;
  *(undefined *)((int)puGp000002d4 + 0x12) = 0;
  *puGp000002d4 = *puGp000002d4 | 9;
  puGp000004dc = (undefined4 *)resident_mem_alloc_80027410(100);
  uVar4 = resident_mem_alloc_80027410(0x2000);
  puGp000004dc[1] = uVar4;
  uVar4 = resident_mem_alloc_80027410(0x2000);
  puGp000004dc[2] = uVar4;
  *(undefined2 *)((int)puGp000004dc + 0x4e) = 0x1e0;
  *puGp000004dc = 0;
  *(undefined2 *)(puGp000004dc + 0x13) = 0x140;
  puGp000004dc[0x18] = 0x78;
  sVar2 = *(short *)(PTR_DAT_800bcd94 + (uint)*(byte *)(puGp000002ec + 0xea) * 8);
  puGp000004dc[0x15] = 0;
  puGp000004dc[0x14] = (int)sVar2;
  puVar1 = local_20 + 3;
  uVar3 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar3) =
       *(uint *)(puVar1 + -uVar3) & -1 << (uVar3 + 1) * 8 | DAT_800bcdac >> (3 - uVar3) * 8;
  local_20 = (undefined  [4])DAT_800bcdac;
  puVar1 = local_1c + 3;
  uVar3 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar3) =
       *(uint *)(puVar1 + -uVar3) & -1 << (uVar3 + 1) * 8 | DAT_800bcdb0 >> (3 - uVar3) * 8;
  local_1c = (undefined  [4])DAT_800bcdb0;
  uVar4 = resident_mem_alloc_80027410(0x2800);
  puGp000004dc[0x16] = uVar4;
  resident_entry_800a84a0(local_20);
  local_20 = (undefined  [4])0x300;
  local_1c = (undefined  [4])0x11c0100;
  uVar4 = resident_mem_alloc_80027410(0x23800);
  puGp000004dc[0x17] = uVar4;
  resident_entry_800a84a0(local_20);
  local_18 = 0;
  local_16 = 0;
  local_14 = 0x140;
  local_12 = 0x1f0;
  resident_ClearImage_800a8318(&local_18,0,0,0);
  resident_entry_800a8194(0);
  if ((*(byte *)(puGp000002ec + 0xe7) & *(byte *)((int)puGp000002ec + 0x3a7)) == 0) {
    *(undefined4 *)(iGp0000022c + 4) = 0;
  }
  else {
    *(uint *)(iGp0000022c + 4) =
         (uint)(*(short *)(PTR_DAT_800bcd94 + (uint)*(byte *)(puGp000002ec + 0xea) * 8 + 2) == 1);
  }
  if (*(int *)(iGp0000022c + 4) != 0) {
    resident_radio_face_8002cc44(10,0,0);
  }
  if ((*(short *)(puGp000002ec + 0xeb) == 0) ||
     ((*(char *)(puGp000002ec + 0xea) != '\f' && (*(char *)(puGp000002ec + 0xea) != '\x1b')))) {
    uVar5 = *(undefined4 *)(iGp000002e0 + 8);
    uVar4 = 0x40000;
  }
  else {
    puGp000002d4[5] = 2;
    puGp000002d4[1] = 0;
    *puGp000002d4 = *puGp000002d4 | 5;
    uVar5 = *(undefined4 *)(iGp000002e0 + 8);
    uVar4 = 0x80000;
  }
  resident_request_exit_80032f18(uVar4,uVar5);
  return;
}



/* 8005b124 */
/* upstream candidate. Purpose unresolved */


void resident_movie_mission_draw_8005b124(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  if (*(int *)(iGp000002e0 + 4) == 0x20000) {
    resident_movie_mission_init_8005ae8c();
  }
  else if (*(int *)(iGp000002e0 + 4) == 0x80000) {
    resident_video_restore_mission_8005b234();
  }
  else {
    iVar1 = *(int *)(iGp000002ec + 4);
    iVar2 = iGp000004dc + iVar1 * 0x14 + 0xc;
    *(int *)(iGp000004dc + 0x38) = iVar2;
    *(undefined4 *)(iGp000004dc + 0x34) = *(undefined4 *)(iGp000004dc + iVar1 * 4 + 4);
    resident_entry_800a8680(iVar2,5);
    iVar1 = resident_movie_phase_800582f8();
    if (iVar1 == 0) {
      if (*(int *)(iGp0000022c + 4) != 0) {
        uVar3 = resident_update_stream_face_display_8002d3f4(*(undefined4 *)(iGp000004dc + 0x38),*(undefined4 *)(iGp000004dc + 0x34)
                            );
        *(undefined4 *)(iGp000004dc + 0x34) = uVar3;
      }
      resident_entry_800a8788(*(int *)(iGp000004dc + 0x38) + 0x10);
    }
    else {
      resident_request_exit_80032f18(0x80000,*(undefined4 *)(iGp000002e0 + 8));
    }
  }
  return;
}



/* 8005b128 */
/* unresolved. Purpose unresolved */


void resident_entry_8005b128(void)

{
  int in_v0;
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  if (*(int *)(in_v0 + 4) == 0x20000) {
    resident_movie_mission_init_8005ae8c();
  }
  else if (*(int *)(in_v0 + 4) == 0x80000) {
    resident_video_restore_mission_8005b234();
  }
  else {
    iVar1 = *(int *)(iGp000002ec + 4);
    iVar2 = iGp000004dc + iVar1 * 0x14 + 0xc;
    *(int *)(iGp000004dc + 0x38) = iVar2;
    *(undefined4 *)(iGp000004dc + 0x34) = *(undefined4 *)(iGp000004dc + iVar1 * 4 + 4);
    resident_entry_800a8680(iVar2,5);
    iVar1 = resident_movie_phase_800582f8();
    if (iVar1 == 0) {
      if (*(int *)(iGp0000022c + 4) != 0) {
        uVar3 = resident_update_stream_face_display_8002d3f4(*(undefined4 *)(iGp000004dc + 0x38),*(undefined4 *)(iGp000004dc + 0x34)
                            );
        *(undefined4 *)(iGp000004dc + 0x34) = uVar3;
      }
      resident_entry_800a8788(*(int *)(iGp000004dc + 0x38) + 0x10);
    }
    else {
      resident_request_exit_80032f18(0x80000,*(undefined4 *)(iGp000002e0 + 8));
    }
  }
  return;
}



/* 8005b234 */
/* upstream candidate. Purpose unresolved */


void resident_video_restore_mission_8005b234(void)

{
  undefined2 local_10;
  undefined2 local_e;
  undefined2 local_c;
  undefined2 local_a;
  
  resident_cd_reset_8002c6a8(0,0);
  resident_heap_set_80027538(*(undefined4 *)(iGp000002e0 + 0x2b8));
  resident_display_buffers_alloc_recorded_800323f8(*(undefined4 *)(iGp000002e0 + 0x2b8));
  local_c = 0x140;
  local_10 = 0;
  local_e = 0;
  local_a = 0x1e0;
  resident_ClearImage_800a8318(&local_10,0,0,0);
  resident_LoadImage_800a8440(&gp0x00000240,*(undefined4 *)(iGp000004dc + 0x58));
  resident_LoadImage_800a8440(&gp0x00000248,*(undefined4 *)(iGp000004dc + 0x5c));
  if (*(int *)(iGp0000022c + 4) != 0) {
    resident_radio_face_8002cc44(0xff,0,0);
  }
  resident_mission_end_80037e50();
  return;
}



/* 8005b308 */
/* upstream candidate. Purpose unresolved */


undefined4 resident_movie_standalone_init_8005b308(void)

{
  undefined *puVar1;
  short sVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined auStack_20 [4];
  undefined auStack_1c [4];
  undefined2 uStack_18;
  undefined2 uStack_16;
  undefined2 uStack_14;
  undefined2 uStack_12;
  
  if (puGp000002ec[1] == 0) {
    uVar4 = 0;
  }
  else {
    *puGp000002ec = *puGp000002ec | 0x10000000;
    *(undefined *)(puGp000002d4 + 4) = 0;
    puGp000002d4[5] = 0;
    puGp000002d4[1] = 1;
    *(undefined *)((int)puGp000002d4 + 0x11) = 0;
    *(undefined *)((int)puGp000002d4 + 0x12) = 0;
    *puGp000002d4 = *puGp000002d4 | 9;
    puGp000004dc = (undefined4 *)resident_mem_alloc_80027410(100);
    uVar4 = resident_mem_alloc_80027410(0x2000);
    puGp000004dc[1] = uVar4;
    uVar4 = resident_mem_alloc_80027410(0x2000);
    puGp000004dc[2] = uVar4;
    *puGp000004dc = 0;
    *(undefined2 *)(puGp000004dc + 0x13) = 0x140;
    *(undefined2 *)((int)puGp000004dc + 0x4e) = 0x1e0;
    sVar2 = *(short *)(PTR_DAT_800bcd94 + (uint)*(byte *)(puGp000002ec + 0xea) * 8);
    puGp000004dc[0x15] = 0;
    puGp000004dc[0x14] = (int)sVar2;
    puVar1 = auStack_20 + 3;
    uVar3 = (uint)puVar1 & 3;
    *(uint *)(puVar1 + -uVar3) =
         *(uint *)(puVar1 + -uVar3) & -1 << (uVar3 + 1) * 8 | DAT_800bcdac >> (3 - uVar3) * 8;
    auStack_20 = (undefined  [4])DAT_800bcdac;
    puVar1 = auStack_1c + 3;
    uVar3 = (uint)puVar1 & 3;
    *(uint *)(puVar1 + -uVar3) =
         *(uint *)(puVar1 + -uVar3) & -1 << (uVar3 + 1) * 8 | DAT_800bcdb0 >> (3 - uVar3) * 8;
    auStack_1c = (undefined  [4])DAT_800bcdb0;
    uVar4 = resident_mem_alloc_80027410(0x2800);
    puGp000004dc[0x16] = uVar4;
    resident_entry_800a84a0(auStack_20);
    uStack_18 = 0;
    uStack_16 = 0;
    uStack_14 = 0x140;
    uStack_12 = 0x1e0;
    resident_ClearImage_800a8318(&uStack_18,0,0,0);
    resident_entry_800a8194(0);
    if ((*(byte *)(puGp000002ec + 0xe7) & *(byte *)((int)puGp000002ec + 0x3a7)) == 0) {
      *(undefined4 *)(iGp0000022c + 4) = 0;
    }
    else {
      *(uint *)(iGp0000022c + 4) =
           (uint)(*(short *)(PTR_DAT_800bcd94 + (uint)*(byte *)(puGp000002ec + 0xea) * 8 + 2) == 1);
    }
    if (*(int *)(iGp0000022c + 4) != 0) {
      resident_radio_face_8002cc44(10,0,0);
    }
    uVar4 = 0x4000000;
  }
  return uVar4;
}



/* 8005b30c */
/* unresolved. Purpose unresolved */


undefined4 resident_entry_8005b30c(undefined4 param_1,uint *param_2)

{
  undefined *puVar1;
  short sVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined auStack_20 [4];
  undefined auStack_1c [4];
  undefined2 local_18;
  undefined2 local_16;
  undefined2 local_14;
  undefined2 local_12;
  
  if (param_2[1] == 0) {
    uVar4 = 0;
  }
  else {
    *param_2 = *param_2 | 0x10000000;
    *(undefined *)(puGp000002d4 + 4) = 0;
    puGp000002d4[5] = 0;
    puGp000002d4[1] = 1;
    *(undefined *)((int)puGp000002d4 + 0x11) = 0;
    *(undefined *)((int)puGp000002d4 + 0x12) = 0;
    *puGp000002d4 = *puGp000002d4 | 9;
    puGp000004dc = (undefined4 *)resident_mem_alloc_80027410(100);
    uVar4 = resident_mem_alloc_80027410(0x2000);
    puGp000004dc[1] = uVar4;
    uVar4 = resident_mem_alloc_80027410(0x2000);
    puGp000004dc[2] = uVar4;
    *puGp000004dc = 0;
    *(undefined2 *)(puGp000004dc + 0x13) = 0x140;
    *(undefined2 *)((int)puGp000004dc + 0x4e) = 0x1e0;
    sVar2 = *(short *)(PTR_DAT_800bcd94 + (uint)*(byte *)(iGp000002ec + 0x3a8) * 8);
    puGp000004dc[0x15] = 0;
    puGp000004dc[0x14] = (int)sVar2;
    puVar1 = auStack_20 + 3;
    uVar3 = (uint)puVar1 & 3;
    *(uint *)(puVar1 + -uVar3) =
         *(uint *)(puVar1 + -uVar3) & -1 << (uVar3 + 1) * 8 | DAT_800bcdac >> (3 - uVar3) * 8;
    auStack_20 = (undefined  [4])DAT_800bcdac;
    puVar1 = auStack_1c + 3;
    uVar3 = (uint)puVar1 & 3;
    *(uint *)(puVar1 + -uVar3) =
         *(uint *)(puVar1 + -uVar3) & -1 << (uVar3 + 1) * 8 | DAT_800bcdb0 >> (3 - uVar3) * 8;
    auStack_1c = (undefined  [4])DAT_800bcdb0;
    uVar4 = resident_mem_alloc_80027410(0x2800);
    puGp000004dc[0x16] = uVar4;
    resident_entry_800a84a0(auStack_20);
    local_18 = 0;
    local_16 = 0;
    local_14 = 0x140;
    local_12 = 0x1e0;
    resident_ClearImage_800a8318(&local_18,0,0,0);
    resident_entry_800a8194(0);
    if ((*(byte *)(iGp000002ec + 0x39c) & *(byte *)(iGp000002ec + 0x3a7)) == 0) {
      *(undefined4 *)(iGp0000022c + 4) = 0;
    }
    else {
      *(uint *)(iGp0000022c + 4) =
           (uint)(*(short *)(PTR_DAT_800bcd94 + (uint)*(byte *)(iGp000002ec + 0x3a8) * 8 + 2) == 1);
    }
    if (*(int *)(iGp0000022c + 4) != 0) {
      resident_radio_face_8002cc44(10,0,0);
    }
    uVar4 = 0x4000000;
  }
  return uVar4;
}



/* 8005b4e4 */
/* upstream candidate. Purpose unresolved */


uint resident_movie_standalone_draw_8005b4e4(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  
  iVar1 = *(int *)(iGp000002ec + 4);
  iVar2 = iGp000004dc + iVar1 * 0x14 + 0xc;
  *(int *)(iGp000004dc + 0x38) = iVar2;
  *(undefined4 *)(iGp000004dc + 0x34) = *(undefined4 *)(iGp000004dc + iVar1 * 4 + 4);
  resident_entry_800a8680(iVar2,5);
  iVar1 = resident_movie_phase_800582f8();
  if (iVar1 == 0) {
    if (*(int *)(iGp0000022c + 4) != 0) {
      uVar4 = resident_update_stream_face_display_8002d3f4(*(undefined4 *)(iGp000004dc + 0x38),*(undefined4 *)(iGp000004dc + 0x34));
      *(undefined4 *)(iGp000004dc + 0x34) = uVar4;
    }
    resident_entry_800a8788(*(int *)(iGp000004dc + 0x38) + 0x10);
    uVar3 = 0;
  }
  else {
    resident_video_restore_image_8005b5bc();
    uVar3 = *(uint *)(iGp000002ec + 0x3a0) | 0x60000000;
  }
  return uVar3;
}



/* 8005b4e8 */
/* unresolved. Purpose unresolved */


uint resident_entry_8005b4e8(void)

{
  int in_v0;
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  
  iVar1 = *(int *)(in_v0 + 4);
  iVar2 = iGp000004dc + iVar1 * 0x14 + 0xc;
  *(int *)(iGp000004dc + 0x38) = iVar2;
  *(undefined4 *)(iGp000004dc + 0x34) = *(undefined4 *)(iGp000004dc + iVar1 * 4 + 4);
  resident_entry_800a8680(iVar2,5);
  iVar1 = resident_movie_phase_800582f8();
  if (iVar1 == 0) {
    if (*(int *)(iGp0000022c + 4) != 0) {
      uVar4 = resident_update_stream_face_display_8002d3f4(*(undefined4 *)(iGp000004dc + 0x38),*(undefined4 *)(iGp000004dc + 0x34));
      *(undefined4 *)(iGp000004dc + 0x34) = uVar4;
    }
    resident_entry_800a8788(*(int *)(iGp000004dc + 0x38) + 0x10);
    uVar3 = 0;
  }
  else {
    resident_video_restore_image_8005b5bc();
    uVar3 = *(uint *)(iGp000002ec + 0x3a0) | 0x60000000;
  }
  return uVar3;
}



/* 8005b5bc */
/* upstream candidate. visible returns 1 */


undefined4 resident_video_restore_image_8005b5bc(void)

{
  undefined2 local_10;
  undefined2 local_e;
  undefined2 local_c;
  undefined2 local_a;
  
  resident_cd_reset_8002c6a8(0,0);
  local_c = 0x140;
  local_10 = 0;
  local_e = 0;
  local_a = 0x1e0;
  resident_ClearImage_800a8318(&local_10,0,0,0);
  resident_LoadImage_800a8440(&gp0x00000250,*(undefined4 *)(iGp000004dc + 0x58));
  if (*(int *)(iGp0000022c + 4) != 0) {
    resident_radio_face_8002cc44(0xff,0,0);
  }
  return 1;
}



/* 8005b648 */
/* upstream candidate. body: uGp000004e8 = 0; return; */


void resident_mission_status_clear_8005b648(void)

{
  uGp000004e8 = 0;
  return;
}



/* 8005b654 */
/* upstream candidate. invokes rand */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_restart_setup_result_8005b654(void)

{
  short sVar1;
  bool bVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint unaff_s3;
  int iStack_30;
  int iStack_2c;
  int iStack_28;
  undefined4 uStack_24;
  int iStack_20;
  undefined4 uStack_1c;
  
  uVar6 = 0;
  sVar1 = *(short *)(puGp000002ec + 0xe3);
  iVar5 = *(int *)(iGp000002e0 + 8);
  *(undefined *)(iGp00000340 + 0x28) = *(undefined *)(iGp00000340 + 0x25);
  bVar2 = false;
  if (sVar1 == 4) {
    if (iVar5 == 0) {
      iGp00000334 = 0;
      uVar6 = 0x207;
      goto LAB_8005b8b8;
    }
    if (iVar5 == 1) {
      uVar6 = 0x100;
      iGp00000334 = iVar5;
      goto LAB_8005b8b8;
    }
    if (iVar5 == 2) {
      uVar6 = 0x8000;
      iGp00000334 = iVar5;
      goto LAB_8005b8b8;
    }
  }
  if (sVar1 == 7) {
    if (iVar5 == 0) {
      uVar6 = 0x2001;
      bVar2 = true;
      iGp00000334 = 3;
      goto LAB_8005b8b8;
    }
    if (iVar5 == 1) {
      uVar6 = 0x8000;
      iGp00000334 = 4;
      goto LAB_8005b8b8;
    }
    if (iVar5 == 2) {
      uVar6 = 0x101;
      iGp00000334 = 5;
      goto LAB_8005b8b8;
    }
  }
  if (sVar1 == 9) {
    if (iVar5 == 0) {
      uVar6 = 0x400;
      iGp00000334 = 6;
      goto LAB_8005b8b8;
    }
    if (iVar5 == 1) {
      uVar6 = 0x401;
      iGp00000334 = 7;
      goto LAB_8005b8b8;
    }
  }
  if (sVar1 == 0xe) {
    uVar6 = 0x101;
    iGp00000334 = 8;
  }
  else if (sVar1 == 0x18) {
    uVar6 = 0x402;
    iGp00000334 = 9;
  }
  else if (sVar1 == 0x19) {
    uVar6 = 0x102;
    iGp00000334 = 10;
  }
  else {
    if (sVar1 == 0x1d) {
      if (iVar5 == 0) {
        uVar6 = 0x208;
        iGp00000334 = 0xb;
        goto LAB_8005b8b8;
      }
      if (iVar5 == 1) {
        uVar6 = 0x803;
        iGp00000334 = 0xc;
        goto LAB_8005b8b8;
      }
      if (iVar5 == 2) {
        uVar6 = 0x8000;
        iGp00000334 = 0xd;
        goto LAB_8005b8b8;
      }
    }
    if (sVar1 == 0x1f) {
      uVar6 = 0x4009;
      bVar2 = true;
      iGp00000334 = 0xe;
    }
    else if (sVar1 == 0x21) {
      uVar6 = 0x104;
      iGp00000334 = 0xf;
    }
    else if (sVar1 == 0x22) {
      uVar6 = 0x2003;
      bVar2 = true;
      iGp00000334 = 0x10;
    }
    else {
      if (sVar1 == 0x29) {
        if (iVar5 == 0) {
          uVar6 = 0x2006;
          bVar2 = true;
          iGp00000334 = 0x11;
          goto LAB_8005b8b8;
        }
        if (iVar5 == 1) {
          uVar6 = 0x105;
          iGp00000334 = 0x12;
          goto LAB_8005b8b8;
        }
      }
      if (sVar1 == 0x2a) {
        uVar6 = 0x1000;
        iGp00000334 = 0x13;
      }
      else {
        if (sVar1 == 0x2c) {
          if (iVar5 == 0) {
            uVar6 = 0x803;
            iGp00000334 = 0x14;
            goto LAB_8005b8b8;
          }
          if (iVar5 == 1) {
            uVar6 = 0x20b;
            iGp00000334 = 0x15;
            goto LAB_8005b8b8;
          }
          if (iVar5 == 2) {
            uVar6 = 0x8000;
            iGp00000334 = 0x16;
            goto LAB_8005b8b8;
          }
        }
        if (sVar1 == 0x32) {
          uVar6 = 0x2003;
          bVar2 = true;
          iGp00000334 = 0x17;
        }
      }
    }
  }
LAB_8005b8b8:
  uGp000004e4 = uVar6;
  resident_prompt_reset_800428ec();
  if ((uVar6 & 0x6000) == 0) {
    if ((uVar6 & 0x8000) == 0) {
      *(undefined *)(iGp00000340 + 0x1c) = 1;
      *(undefined4 *)(iGp00000340 + 0x14) = 0x1518;
    }
    else {
      *(undefined *)(iGp00000340 + 0x1c) = 0;
    }
  }
  else {
    *(undefined *)(iGp00000340 + 0x1c) = 0xff;
    *(undefined4 *)(iGp00000340 + 0x14) = 0;
  }
  resident_effects_reset_800849ec();
  resident_message_reset_8004ce9c();
  if ((~uVar6 & 0x8000) != 0) {
    resident_player_start_mode_80073928(uVar6);
  }
  resident_view_start_8007961c(uVar6);
  if (bVar2) {
    resident_player_mode_80076DBC_80076dbc();
  }
  else if ((uVar6 & 0x8000) == 0) {
    if ((uVar6 & 0x1000) == 0) {
      resident_player_mode_800762D0_800762d0();
    }
    else {
      resident_player_mode_800762B0_800762b0();
    }
  }
  else {
    resident_player_mode_800762D0_800762d0();
    *(undefined2 *)(iGp00000340 + 8) = 0;
  }
  *puGp000002ec = *puGp000002ec | 0x10000000;
  resident_alert_channels_init_80030464();
  resident_radio_face_8002cc44(0,0,0);
  uVar3 = uVar6 & 0xff;
  if ((uVar6 & 0x300) == 0) {
    if (((uVar6 & 0xc00) == 0) && ((uVar6 & 0x1000) == 0)) {
      if (cGp000004e8 == '\0') {
        iVar5 = *piGp000002e8;
        _DAT_800c79b0 = *(int *)(iVar5 + 8);
        _DAT_800c79b8 = *(int *)(iVar5 + 0x10);
        _DAT_800c79bc = *(undefined4 *)(iVar5 + 0x14);
        iStack_2c = -0x2710000;
        uStack_1c = (uint)uStack_1c._2_2_ << 0x10;
        iStack_20 = (uint)*(ushort *)(*piGp000002e8 + 0x1a) << 0x10;
      }
      else {
        iStack_2c = _DAT_800c79b4;
        iStack_20 = _DAT_800c79c0;
        uStack_1c = _DAT_800c79c4;
      }
      cGp000004e8 = cGp000004e8 + '\x01';
      _DAT_800c79b4 = iStack_2c;
      _DAT_800c79c0 = iStack_20;
      _DAT_800c79c4 = uStack_1c;
      iStack_30 = _DAT_800c79b0;
      iStack_28 = _DAT_800c79b8;
      uStack_24 = _DAT_800c79bc;
    }
    else {
      iStack_30 = 0;
      iStack_2c = -0x2710000;
      iStack_28 = 0;
      iStack_20 = 0;
      uStack_1c = (uint)uStack_1c._2_2_ << 0x10;
    }
  }
  else {
    iStack_30 = (&DAT_800b3b94)[uVar3 * 0xe];
    iStack_2c = (&DAT_800b3b98)[uVar3 * 0xe] + -0x1000000;
    iStack_28 = (&DAT_800b3b9c)[uVar3 * 0xe];
    uStack_1c = (uint)uStack_1c._2_2_ << 0x10;
    iStack_20 = (uint)(ushort)(&DAT_800b3ba6)[uVar3 * 0x1c] << 0x10;
    iVar5 = 0x6000;
    if (*(short *)(puGp000002ec + 0xe3) == 0x21) {
      iVar5 = 0x9000;
    }
    uVar4 = puGp000002ec[0xe5];
    if (uVar4 == 0) {
      unaff_s3 = (ushort)(&DAT_800b3ba6)[uVar3 * 0x1c] + 0x2000;
    }
    else if (uVar4 == 1) {
      uVar4 = rand();
      unaff_s3 = (uint)(ushort)(&DAT_800b3ba6)[uVar3 * 0x1c] + (uVar4 & 0x3ff) + 0x1e00;
    }
    else if (1 < (int)uVar4) {
      uVar4 = rand();
      unaff_s3 = (uint)(ushort)(&DAT_800b3ba6)[uVar3 * 0x1c] + (uVar4 & 0xfff) + 0x1800;
      iStack_20 = CONCAT22((short)unaff_s3 + -0x2000,(undefined2)iStack_20);
    }
    iStack_30 = iStack_30 + (iVar5 * (short)(&DAT_800104ac)[unaff_s3 & 0x3fff] >> 2);
    iStack_28 = iStack_28 + (iVar5 * (short)(&DAT_800104ac)[(unaff_s3 & 0x3fff) + 0x1000] >> 2);
  }
  if ((uVar6 & 0x6000) == 0) {
    resident_player_place_80072780(&iStack_30);
  }
  resident_wingmen_start_8004dc38();
  resident_ground_start_units_8004e80c();
  resident_target_hud_reset_8003a07c();
  return;
}



/* 8005b658 */
/* unresolved. invokes rand */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_entry_8005b658(void)

{
  short sVar1;
  bool bVar2;
  int in_v0;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint unaff_s3;
  int local_30;
  int local_2c;
  int local_28;
  undefined4 local_24;
  int local_20;
  undefined4 local_1c;
  
  uVar6 = 0;
  sVar1 = *(short *)(in_v0 + 0x38c);
  iVar5 = *(int *)(iGp000002e0 + 8);
  *(undefined *)(iGp00000340 + 0x28) = *(undefined *)(iGp00000340 + 0x25);
  bVar2 = false;
  if (sVar1 == 4) {
    if (iVar5 == 0) {
      iGp00000334 = 0;
      uVar6 = 0x207;
      goto LAB_8005b8b8;
    }
    if (iVar5 == 1) {
      uVar6 = 0x100;
      iGp00000334 = iVar5;
      goto LAB_8005b8b8;
    }
    if (iVar5 == 2) {
      uVar6 = 0x8000;
      iGp00000334 = iVar5;
      goto LAB_8005b8b8;
    }
  }
  if (sVar1 == 7) {
    if (iVar5 == 0) {
      uVar6 = 0x2001;
      bVar2 = true;
      iGp00000334 = 3;
      goto LAB_8005b8b8;
    }
    if (iVar5 == 1) {
      uVar6 = 0x8000;
      iGp00000334 = 4;
      goto LAB_8005b8b8;
    }
    if (iVar5 == 2) {
      uVar6 = 0x101;
      iGp00000334 = 5;
      goto LAB_8005b8b8;
    }
  }
  if (sVar1 == 9) {
    if (iVar5 == 0) {
      uVar6 = 0x400;
      iGp00000334 = 6;
      goto LAB_8005b8b8;
    }
    if (iVar5 == 1) {
      uVar6 = 0x401;
      iGp00000334 = 7;
      goto LAB_8005b8b8;
    }
  }
  if (sVar1 == 0xe) {
    uVar6 = 0x101;
    iGp00000334 = 8;
  }
  else if (sVar1 == 0x18) {
    uVar6 = 0x402;
    iGp00000334 = 9;
  }
  else if (sVar1 == 0x19) {
    uVar6 = 0x102;
    iGp00000334 = 10;
  }
  else {
    if (sVar1 == 0x1d) {
      if (iVar5 == 0) {
        uVar6 = 0x208;
        iGp00000334 = 0xb;
        goto LAB_8005b8b8;
      }
      if (iVar5 == 1) {
        uVar6 = 0x803;
        iGp00000334 = 0xc;
        goto LAB_8005b8b8;
      }
      if (iVar5 == 2) {
        uVar6 = 0x8000;
        iGp00000334 = 0xd;
        goto LAB_8005b8b8;
      }
    }
    if (sVar1 == 0x1f) {
      uVar6 = 0x4009;
      bVar2 = true;
      iGp00000334 = 0xe;
    }
    else if (sVar1 == 0x21) {
      uVar6 = 0x104;
      iGp00000334 = 0xf;
    }
    else if (sVar1 == 0x22) {
      uVar6 = 0x2003;
      bVar2 = true;
      iGp00000334 = 0x10;
    }
    else {
      if (sVar1 == 0x29) {
        if (iVar5 == 0) {
          uVar6 = 0x2006;
          bVar2 = true;
          iGp00000334 = 0x11;
          goto LAB_8005b8b8;
        }
        if (iVar5 == 1) {
          uVar6 = 0x105;
          iGp00000334 = 0x12;
          goto LAB_8005b8b8;
        }
      }
      if (sVar1 == 0x2a) {
        uVar6 = 0x1000;
        iGp00000334 = 0x13;
      }
      else {
        if (sVar1 == 0x2c) {
          if (iVar5 == 0) {
            uVar6 = 0x803;
            iGp00000334 = 0x14;
            goto LAB_8005b8b8;
          }
          if (iVar5 == 1) {
            uVar6 = 0x20b;
            iGp00000334 = 0x15;
            goto LAB_8005b8b8;
          }
          if (iVar5 == 2) {
            uVar6 = 0x8000;
            iGp00000334 = 0x16;
            goto LAB_8005b8b8;
          }
        }
        if (sVar1 == 0x32) {
          uVar6 = 0x2003;
          bVar2 = true;
          iGp00000334 = 0x17;
        }
      }
    }
  }
LAB_8005b8b8:
  uGp000004e4 = uVar6;
  resident_prompt_reset_800428ec();
  if ((uVar6 & 0x6000) == 0) {
    if ((uVar6 & 0x8000) == 0) {
      *(undefined *)(iGp00000340 + 0x1c) = 1;
      *(undefined4 *)(iGp00000340 + 0x14) = 0x1518;
    }
    else {
      *(undefined *)(iGp00000340 + 0x1c) = 0;
    }
  }
  else {
    *(undefined *)(iGp00000340 + 0x1c) = 0xff;
    *(undefined4 *)(iGp00000340 + 0x14) = 0;
  }
  resident_effects_reset_800849ec();
  resident_message_reset_8004ce9c();
  if ((~uVar6 & 0x8000) != 0) {
    resident_player_start_mode_80073928(uVar6);
  }
  resident_view_start_8007961c(uVar6);
  if (bVar2) {
    resident_player_mode_80076DBC_80076dbc();
  }
  else if ((uVar6 & 0x8000) == 0) {
    if ((uVar6 & 0x1000) == 0) {
      resident_player_mode_800762D0_800762d0();
    }
    else {
      resident_player_mode_800762B0_800762b0();
    }
  }
  else {
    resident_player_mode_800762D0_800762d0();
    *(undefined2 *)(iGp00000340 + 8) = 0;
  }
  *puGp000002ec = *puGp000002ec | 0x10000000;
  resident_alert_channels_init_80030464();
  resident_radio_face_8002cc44(0,0,0);
  uVar3 = uVar6 & 0xff;
  if ((uVar6 & 0x300) == 0) {
    if (((uVar6 & 0xc00) == 0) && ((uVar6 & 0x1000) == 0)) {
      if (cGp000004e8 == '\0') {
        iVar5 = *piGp000002e8;
        _DAT_800c79b0 = *(int *)(iVar5 + 8);
        _DAT_800c79b8 = *(int *)(iVar5 + 0x10);
        _DAT_800c79bc = *(undefined4 *)(iVar5 + 0x14);
        local_2c = -0x2710000;
        local_1c = (uint)local_1c._2_2_ << 0x10;
        local_20 = (uint)*(ushort *)(*piGp000002e8 + 0x1a) << 0x10;
      }
      else {
        local_2c = _DAT_800c79b4;
        local_20 = _DAT_800c79c0;
        local_1c = _DAT_800c79c4;
      }
      cGp000004e8 = cGp000004e8 + '\x01';
      _DAT_800c79b4 = local_2c;
      _DAT_800c79c0 = local_20;
      _DAT_800c79c4 = local_1c;
      local_30 = _DAT_800c79b0;
      local_28 = _DAT_800c79b8;
      local_24 = _DAT_800c79bc;
    }
    else {
      local_30 = 0;
      local_2c = -0x2710000;
      local_28 = 0;
      local_20 = 0;
      local_1c = (uint)local_1c._2_2_ << 0x10;
    }
  }
  else {
    local_30 = (&DAT_800b3b94)[uVar3 * 0xe];
    local_2c = (&DAT_800b3b98)[uVar3 * 0xe] + -0x1000000;
    local_28 = (&DAT_800b3b9c)[uVar3 * 0xe];
    local_1c = (uint)local_1c._2_2_ << 0x10;
    local_20 = (uint)(ushort)(&DAT_800b3ba6)[uVar3 * 0x1c] << 0x10;
    iVar5 = 0x6000;
    if (*(short *)(puGp000002ec + 0xe3) == 0x21) {
      iVar5 = 0x9000;
    }
    uVar4 = puGp000002ec[0xe5];
    if (uVar4 == 0) {
      unaff_s3 = (ushort)(&DAT_800b3ba6)[uVar3 * 0x1c] + 0x2000;
    }
    else if (uVar4 == 1) {
      uVar4 = rand();
      unaff_s3 = (uint)(ushort)(&DAT_800b3ba6)[uVar3 * 0x1c] + (uVar4 & 0x3ff) + 0x1e00;
    }
    else if (1 < (int)uVar4) {
      uVar4 = rand();
      unaff_s3 = (uint)(ushort)(&DAT_800b3ba6)[uVar3 * 0x1c] + (uVar4 & 0xfff) + 0x1800;
      local_20 = CONCAT22((short)unaff_s3 + -0x2000,(undefined2)local_20);
    }
    local_30 = local_30 + (iVar5 * (short)(&DAT_800104ac)[unaff_s3 & 0x3fff] >> 2);
    local_28 = local_28 + (iVar5 * (short)(&DAT_800104ac)[(unaff_s3 & 0x3fff) + 0x1000] >> 2);
  }
  if ((uVar6 & 0x6000) == 0) {
    resident_player_place_80072780(&local_30);
  }
  resident_wingmen_start_8004dc38();
  resident_ground_start_units_8004e80c();
  resident_target_hud_reset_8003a07c();
  return;
}



/* 8005bc64 */
/* upstream candidate. Purpose unresolved */


void resident_mission_ending_8005bc64(void)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  undefined4 unaff_s1;
  
  uVar3 = uGp000004e4;
  if ((*(char *)(iGp00000340 + 0x3f) == '\x01') && ((uGp000004e4 & 0x6000) != 0)) {
    if (*(int *)(iGp000002e0 + 0xc) < 0x10) {
      uVar1 = resident_noise_fade_80084560(*(int *)(iGp000002e0 + 0x10) + 8,*(undefined4 *)(iGp000002e0 + 0x14),
                           *(int *)(iGp000002e0 + 0xc) * -0x100 + 0x1000);
      *(undefined4 *)(iGp000002e0 + 0x14) = uVar1;
    }
  }
  if (0x3c < *(int *)(iGp000002e0 + 0xc)) {
    iVar2 = resident_radio_busy_8005650c();
    if (iVar2 == 0) {
      if ((uVar3 & 0x8000) == 0) {
        resident_player_mode_first_stage_80076f04();
      }
      else {
        resident_player_mode_800762D0_800762d0();
      }
      if ((uVar3 & 0x300) == 0) {
        if ((uVar3 & 0x400) == 0) {
          if ((uVar3 & 0x800) == 0) {
            if ((uVar3 & 0x2000) == 0) {
              if ((uVar3 & 0x4000) == 0) {
                if ((uVar3 & 0x1000) == 0) {
                  if ((uVar3 & 0x8000) != 0) {
                    unaff_s1 = 0x2d;
                  }
                }
                else {
                  unaff_s1 = 0x27;
                }
              }
              else {
                unaff_s1 = 0x1b;
              }
            }
            else {
              unaff_s1 = 0xf;
            }
          }
          else {
            unaff_s1 = 0x1d;
          }
        }
        else {
          unaff_s1 = 0x13;
        }
      }
      else {
        unaff_s1 = 0xb;
      }
      resident_message_show_8004ceb0(unaff_s1);
      resident_request_exit_80032f18(0x800,*(undefined4 *)(iGp000002e0 + 8));
    }
  }
  uVar3 = resident_player_mode_8006cb30();
  if ((uVar3 & 0x7000) != 0) {
    resident_radio_stop_80056518();
    *(undefined *)(iGp00000340 + 0x25) = *(undefined *)(iGp00000340 + 0x28);
    resident_request_exit_80032f18(0x2000,1);
    *puGp000002ec = *puGp000002ec | 0x10000000;
  }
  return;
}



/* 8005be0c */
/* upstream candidate. Purpose unresolved */


void resident_mission_end_transition_8005be0c(void)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int unaff_s0;
  int unaff_s1;
  int iVar5;
  
  uVar2 = resident_player_mode_8006cb30();
  uVar4 = *(uint *)(iGp000002e0 + 8);
  iVar5 = 0xff;
  if ((uVar4 & 2) == 0) {
    if ((uVar4 & 0x20) != 0) {
      if ((uVar2 & 0x7000) != 0) {
        resident_radio_stop_80056518();
        *(undefined *)(iGp00000340 + 0x25) = *(undefined *)(iGp00000340 + 0x28);
        *(uint *)(iGp000002e0 + 8) = (uint)*(byte *)(iGp00000340 + 0x28);
        resident_request_exit_80032f18(0x2000,1);
        *puGp000002ec = *puGp000002ec | 0x10000000;
      }
      if (*(int *)(iGp000002e0 + 0xc) == 0x78) {
        *(undefined *)(iGp00000340 + 0x31) = 2;
        *(undefined *)(iGp00000340 + 0x30) = 1;
        *(undefined2 *)(iGp00000340 + 0x32) = 0x1e;
        *(undefined2 *)(iGp00000340 + 0x1a) = 0;
      }
      if (*(int *)(iGp000002e0 + 0xc) < 0x78) goto LAB_8005c22c;
      goto LAB_8005bfd8;
    }
    if (uVar4 != 0) {
      if ((uGp000004e4 & 0x300) == 0) {
        if ((uGp000004e4 & 0x400) == 0) {
          if ((uGp000004e4 & 0x800) == 0) {
            if ((uGp000004e4 & 0x1000) != 0) {
              iVar5 = 0x30;
            }
          }
          else {
            iVar5 = 0x2c;
          }
        }
        else {
          iVar5 = 0x2a;
        }
      }
      else {
        iVar5 = 0x29;
      }
      if (*(int *)(iGp000002e0 + 0xc) == 0) {
        resident_radio_stop_80056518();
      }
      if (0x77 < *(int *)(iGp000002e0 + 0xc)) {
        resident_wingmen_route_reset_8004e060();
        resident_sound_reset_8003048c();
        resident_radio_stop_80056518();
        *(undefined *)(iGp00000340 + 0x25) = *(undefined *)(iGp00000340 + 0x28);
        resident_request_exit_80032f18(0x1000,*(undefined *)(iGp00000340 + 0x28));
        resident_view_player_80079924();
      }
      goto LAB_8005c22c;
    }
    if ((*(int *)(iGp000002e0 + 0xc) < 0x96) || (iVar3 = resident_radio_busy_8005650c(), iVar3 != 0))
    goto LAB_8005c22c;
    resident_wingmen_route_reset_8004e060();
    cVar1 = *(char *)(iGp00000340 + 0x29);
  }
  else {
    if ((uVar2 & 0x7000) != 0) {
      resident_radio_stop_80056518();
      *(undefined *)(iGp00000340 + 0x25) = *(undefined *)(iGp00000340 + 0x28);
      *(uint *)(iGp000002e0 + 8) = (uint)*(byte *)(iGp00000340 + 0x28);
      resident_request_exit_80032f18(0x2000,1);
      *puGp000002ec = *puGp000002ec | 0x10000000;
      return;
    }
    if ((uGp000004e4 & 0x300) == 0) {
      if ((uGp000004e4 & 0x400) == 0) {
        if ((uGp000004e4 & 0x800) == 0) {
          if ((uGp000004e4 & 0x6000) == 0) {
            if ((uGp000004e4 & 0x1000) == 0) {
              if ((uGp000004e4 & 0x8000) != 0) {
                unaff_s1 = 0x5a;
                unaff_s0 = 0x5a;
                uVar2 = 0x200;
              }
            }
            else {
              iVar5 = 0x2f;
              unaff_s1 = 0xb4;
              unaff_s0 = 0xb4;
            }
          }
          else {
            iVar5 = 0x31;
            unaff_s1 = 0x78;
            unaff_s0 = -1;
          }
          goto LAB_8005bf70;
        }
        iVar5 = 0x2b;
      }
      else {
        iVar5 = 0x14;
      }
      unaff_s1 = 0x168;
      unaff_s0 = 0x168;
    }
    else {
      iVar5 = 0xc;
      unaff_s1 = 0x10e;
      unaff_s0 = 0x10e;
      if (*(int *)(iGp000002e0 + 0xc) == 0) {
        resident_voice_level_8002df40(0,0,0x96);
        resident_voice_level_8002df40(1,0x1e,0x96);
        resident_voice_level_8002df40(2,0x14,0x96);
      }
    }
LAB_8005bf70:
    if (*(int *)(iGp000002e0 + 0xc) == unaff_s0) {
      *(undefined *)(iGp00000340 + 0x31) = 2;
      *(undefined *)(iGp00000340 + 0x30) = 1;
      *(undefined2 *)(iGp00000340 + 0x32) = 0x1e;
      *(undefined2 *)(iGp00000340 + 0x1a) = 0;
    }
    if (((uVar2 & 0x200) == 0) || (*(int *)(iGp000002e0 + 0xc) <= unaff_s1)) goto LAB_8005c22c;
LAB_8005bfd8:
    iVar3 = resident_radio_busy_8005650c();
    if ((iVar3 != 0) || (*(char *)(iGp00000340 + 0x30) != '\0')) goto LAB_8005c22c;
    resident_wingmen_route_reset_8004e060();
    cVar1 = *(char *)(iGp00000340 + 0x29);
  }
  if (cVar1 == '\0') {
    resident_snd_nothing_b_800304ec();
  }
  else {
    resident_sound_reset_8003048c();
  }
  resident_mission_end_80037e50();
LAB_8005c22c:
  if ((*(int *)(iGp000002e0 + 0xc) == 0) && (iVar5 != 0xff)) {
    resident_message_show_8004ceb0(iVar5);
  }
  return;
}



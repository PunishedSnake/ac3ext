/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 80025724 */
/* existing catalogue symbol. body: return; */


void __main(void)

{
  return;
}



/* 8002572c */
/* existing catalogue symbol. loop / invokes InitHeap, halt_baddata, trap */


/* WARNING: Control flow encountered bad instruction data */
/* Possible 2MBYTE.OBJ/__SN_ENTRY_POINT */

void stup2(void)

{
  undefined4 *puVar1;
  undefined4 unaff_retaddr;
  
  puVar1 = &DAT_800bce40;
  do {
    *puVar1 = 0;
    puVar1 = puVar1 + 1;
  } while (puVar1 < (undefined4 *)0x800cbfe8);
  DAT_800bce40 = unaff_retaddr;
  InitHeap((ulong *)0x800cbfec,(DAT_800257dc - DAT_800b473c) - 0xcbfe8);
  resident_main_start_800261a8();
  trap(1);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



/* 80025750 */
/* existing catalogue symbol. invokes InitHeap, halt_baddata, trap */


/* WARNING: Control flow encountered bad instruction data */

void stup1(void)

{
  undefined4 unaff_retaddr;
  
  DAT_800bce40 = unaff_retaddr;
  InitHeap((ulong *)0x800cbfec,(DAT_800257dc - DAT_800b473c) - 0xcbfe8);
  resident_main_start_800261a8();
  trap(1);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



/* 800257cc */
/* existing catalogue symbol. invokes halt_baddata, trap / body: FUN_800261a8(); trap(1); halt_baddata(); */


/* WARNING: Control flow encountered bad instruction data */

void stup0(void)

{
  resident_main_start_800261a8();
  trap(1);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



/* 800257e8 */
/* upstream candidate. invokes SetDefDispEnv, SetDefDrawEnv */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_flow_globals_init_800257e8(void)

{
  int iVar1;
  
  puGp000002d4 = (undefined4 *)&DAT_800bd220;
  puGp000002ec = (undefined4 *)&DAT_800bf2d0;
  iGp000002dc = -0x7ff3fc64;
  SetDefDrawEnv((DRAWENV *)0x800bd0d0,0,0,0x140,0xf0);
  SetDefDispEnv((DISPENV *)0x800bd1e4,0,0x100,0x140,0xf0);
  SetDefDrawEnv((DRAWENV *)0x800bd12c,0,0x100,0x140,0xf0);
  SetDefDispEnv((DISPENV *)0x800bd1f8,0,0,0x140,0xf0);
  SetDefDrawEnv((DRAWENV *)0x800bd188,0,0,0x140,0x1e0);
  SetDefDispEnv((DISPENV *)0x800bd20c,0,0,0x140,0x1e0);
  DAT_800bd21c = 1;
  DAT_800bd0e9 = 4;
  DAT_800bd0ea = 0x38;
  DAT_800bd0eb = 0x48;
  DAT_800bd145 = 4;
  DAT_800bd146 = 0x38;
  DAT_800bd147 = 0x48;
  DAT_800bd1a1 = 4;
  DAT_800bd1a2 = 0x38;
  DAT_800bd1a3 = 0x48;
  DAT_800bd0e8 = 0;
  DAT_800bd144 = 0;
  DAT_800bd1a0 = 0;
  _DAT_800bd1ec = -2;
  _DAT_800bd1ee = 0;
  *puGp000002d4 = 0;
  puGp000002d4[1] = 0;
  puGp000002d4[2] = (int)_DAT_800bd1ec;
  iVar1 = (int)_DAT_800bd1ee;
  uGp000002e4 = 0x800bd2a8;
  *(undefined *)(puGp000002d4 + 4) = 0;
  puGp000002d4[5] = 0;
  puGp000002d4[3] = iVar1;
  *(undefined *)((int)puGp000002d4 + 0x11) = 0;
  *(undefined *)((int)puGp000002d4 + 0x12) = 0;
  *puGp000002ec = 0;
  puGp000002ec[0x11] = 0;
  puGp000002ec[1] = 0;
  puGp000002ec[8] = 0;
  puGp000002ec[0xd] = 0xffffffff;
  puGp000002ec[0xe] = 0xffffffff;
  puGp000002ec[0xf] = s__bye_bye___80010000;
  puGp000002ec[0x10] = &DAT_800cbfb8;
  *(undefined *)(puGp000002ec + 0xe6) = 0xd0;
  puGp000002ec[9] = 0;
  puGp000002ec[10] = 0;
  puGp000002ec[0xb] = 0;
  puGp000002ec[0xc] = 0;
  *(undefined2 *)(puGp000002ec + 0xe3) = 1;
  *(undefined2 *)((int)puGp000002ec + 0x38e) = 1;
  *(undefined2 *)(puGp000002ec + 0xe4) = 1;
  *(undefined2 *)((int)puGp000002ec + 0x392) = 1;
  puGp000002ec[0xe5] = 1;
  *(undefined *)((int)puGp000002ec + 0x399) = 0xd0;
  *(undefined *)((int)puGp000002ec + 0x39a) = 0;
  *(undefined *)(puGp000002ec + 0xe7) = 1;
  *(undefined *)((int)puGp000002ec + 0x39d) = 0;
  *(undefined *)((int)puGp000002ec + 0x39e) = 0;
  *(undefined *)((int)puGp000002ec + 0x39f) = 0;
  *(undefined *)(puGp000002ec + 0xe9) = 0;
  puGp000002ec[0xe8] = 0;
  *(undefined *)((int)puGp000002ec + 0x3a5) = 0;
  *(undefined *)((int)puGp000002ec + 0x3a6) = 0;
  *(undefined2 *)((int)puGp000002ec + 0x3ae) = 0;
  *(undefined *)((int)puGp000002ec + 0x3a7) = 1;
  *(undefined *)(puGp000002ec + 0xea) = 0;
  *(undefined *)((int)puGp000002ec + 0x3a9) = 1;
  *(undefined *)((int)puGp000002ec + 0x3aa) = 1;
  *(undefined *)((int)puGp000002ec + 0x3ab) = 1;
  *(undefined *)((int)puGp000002ec + 0x95e) = 0;
  *(undefined2 *)(puGp000002ec + 0xeb) = 0;
  puGp000002ec[0xec] = 0;
  puGp000002ec[0xed] = 0;
  *(undefined2 *)(puGp000002ec + 0x255) = 0;
  *(undefined *)(puGp000002ec + 0x56) = 0;
  puGp000002ec[0x25b] = 0;
  puGp000002ec[0x40e] = 0;
  puGp000002ec[0x48] = 0;
  *(undefined *)((int)puGp000002ec + 0x15b) = 0;
  *(undefined *)((int)puGp000002ec + 0x15a) = 0;
  *(undefined *)((int)puGp000002ec + 0x159) = 0;
  puGp000002ec[0x412] = 0;
  puGp000002ec[0x41b] = 0;
  puGp000002ec[0x13] = 0;
  puGp000002ec[0x12] = 0;
  puGp000002ec[0x41a] = 0;
  puGp000002ec[0x419] = 0;
  puGp000002ec[0x418] = 0;
  puGp000002ec[0x417] = 0;
  puGp000002ec[0x416] = 0;
  puGp000002ec[0x415] = 0;
  puGp000002ec[0x414] = 0;
  puGp000002ec[0x413] = 0;
  puGp000002ec[0x41d] = 0;
  puGp000002ec[0x41c] = 0;
  *(undefined4 *)(iGp000002dc + 0x70) = 1;
  *(undefined4 *)(iGp000002dc + 0x74) = 0;
  resident_mem_heap_reset_800273fc(puGp000002ec[0x10]);
  return;
}



/* 80025b00 */
/* upstream candidate. loop / invokes CdInit, InitCARD, ResetCallback, SsUtReverbOff, StartCARD, VSync, _bu_init */


void resident_hw_init_80025b00(void)

{
  undefined *puVar1;
  uint uVar2;
  uint *puVar3;
  int iVar4;
  undefined auStack_10 [4];
  undefined4 uStack_c;
  
  puVar1 = auStack_10 + 3;
  uVar2 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar2) =
       *(uint *)(puVar1 + -uVar2) & -1 << (uVar2 + 1) * 8 | DAT_800bcb7c >> (3 - uVar2) * 8;
  auStack_10 = (undefined  [4])DAT_800bcb7c;
  uVar2 = (int)&uStack_c + 3U & 3;
  puVar3 = (uint *)(((int)&uStack_c + 3U) - uVar2);
  *puVar3 = *puVar3 & -1 << (uVar2 + 1) * 8 | DAT_800bcb80 >> (3 - uVar2) * 8;
  uStack_c = DAT_800bcb80;
  ResetCallback();
  resident_set_video_mode_800a2d28(0);
  do {
    iVar4 = CdInit();
  } while (iVar4 == 0);
  resident_cd_set_debug_800a2f70(0);
  VSync(3);
  resident_entry_800a7e18(0);
  resident_entry_800a80fc(1);
  resident_init_geom_800a6270();
  SsUtReverbOff();
  InitCARD(0);
  StartCARD();
  _bu_init();
  resident_pads_init_8002654c(iGp000002ec + 0x50,register0x00000070,2,3);
  resident_entry_800af3c8();
  return;
}



/* 80025bc8 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_display_env_update_80025bc8(void)

{
  uint *puVar1;
  uint uVar2;
  
  uVar2 = *puGp000002d4;
  if (uVar2 == 0) {
    return;
  }
  if ((uVar2 & 0x40) != 0) {
    *puGp000002d4 = uVar2 & 0xffffffbf;
    if (puGp000002d4[1] == 0) {
      ppuGp000002e4[1] = (uint *)0x800bd1e4;
      puVar1 = (uint *)0x800bd1f8;
LAB_80025c2c:
      ppuGp000002e4[0x406] = puVar1;
    }
    else {
      puVar1 = (uint *)0x800bd20c;
      if (puGp000002d4[1] == 1) {
        ppuGp000002e4[1] = (uint *)0x800bd20c;
        goto LAB_80025c2c;
      }
    }
    uVar2 = *puGp000002d4;
  }
  if ((uVar2 & 1) != 0) {
    *puGp000002d4 = uVar2 & 0xfffffffe | 0x40;
    if (puGp000002d4[1] == 0) {
      puVar1 = (uint *)0x800bd12c;
      *ppuGp000002e4 = (uint *)0x800bd0d0;
    }
    else {
      puVar1 = (uint *)0x800bd188;
      if (puGp000002d4[1] != 1) goto LAB_80025c80;
      *ppuGp000002e4 = (uint *)0x800bd188;
    }
    ppuGp000002e4[0x405] = puVar1;
  }
LAB_80025c80:
  uVar2 = *puGp000002d4;
  if ((uVar2 & 0x10) != 0) {
    *puGp000002d4 = uVar2 & 0xffffffef;
    ppuGp000002e4[1] = puGp000002d4 + 6;
    ppuGp000002e4[0x406] = puGp000002d4 + 6;
    *puGp000002d4 = *puGp000002d4 | 1;
    uVar2 = *puGp000002d4;
  }
  if ((uVar2 & 0x20) != 0) {
    *puGp000002d4 = uVar2 & 0xffffffdf;
    *ppuGp000002e4 = puGp000002d4 + 0xb;
    ppuGp000002e4[0x405] = puGp000002d4 + 0xb;
    *puGp000002d4 = *puGp000002d4 | 1;
  }
  if ((*puGp000002d4 & 2) != 0) {
    _DAT_800bd1ec = *(undefined2 *)(puGp000002d4 + 2);
    *puGp000002d4 = *puGp000002d4 & 0xfffffffd;
    _DAT_800bd1ee = *(undefined2 *)(puGp000002d4 + 3);
    _DAT_800bd200 = *(undefined2 *)(puGp000002d4 + 2);
    _DAT_800bd202 = *(undefined2 *)(puGp000002d4 + 3);
    _DAT_800bd214 = *(undefined2 *)(puGp000002d4 + 2);
    _DAT_800bd216 = *(undefined2 *)(puGp000002d4 + 3);
  }
  uVar2 = *puGp000002d4;
  if ((uVar2 & 4) != 0) {
    *puGp000002d4 = uVar2 & 0xfffffffb;
    DAT_800bd1a0 = 0;
    DAT_800bd144 = 0;
    DAT_800bd0e8 = 0;
    uVar2 = *puGp000002d4;
  }
  if ((uVar2 & 8) != 0) {
    DAT_800bd0e9 = *(undefined *)(puGp000002d4 + 4);
    DAT_800bd0ea = *(undefined *)((int)puGp000002d4 + 0x11);
    *puGp000002d4 = uVar2 & 0xfffffff7;
    DAT_800bd0eb = *(undefined *)((int)puGp000002d4 + 0x12);
    DAT_800bd1a0 = 1;
    DAT_800bd144 = 1;
    DAT_800bd0e8 = 1;
    DAT_800bd145 = DAT_800bd0e9;
    DAT_800bd146 = DAT_800bd0ea;
    DAT_800bd147 = DAT_800bd0eb;
    DAT_800bd1a1 = DAT_800bd0e9;
    DAT_800bd1a2 = DAT_800bd0ea;
    DAT_800bd1a3 = DAT_800bd0eb;
  }
  return;
}



/* 80025ddc */
/* upstream candidate. invokes SetRCnt, StartRCnt */


void resident_display_init_80025ddc(void)

{
  resident_set_geom_offset_800a7118(0,0);
  resident_set_geom_screen_800a7138(0x115);
  *puGp000002d4 = 0xb;
  resident_display_env_update_80025bc8();
  SetRCnt(0xf2000001,0x1e00,0x2000);
  StartRCnt(0xf2000001);
  return;
}



/* 80025e38 */
/* upstream candidate. invokes DsMix, SpuSetCommonAttr */


void resident_volumes_init_80025e38(void)

{
  SpuCommonAttr local_38;
  DslATV local_10 [2];
  
  local_38.mask = 0x3c3;
  local_38.mvol.left = 0x3fff;
  local_38.mvol.right = 0x3fff;
  local_38.cd.volume.left = 0x7fff;
  local_38.cd.volume.right = 0x7fff;
  local_38.cd.reverb = 1;
  local_38.cd.mix = 1;
  SpuSetCommonAttr(&local_38);
  local_10[0].val0 = 0xff;
  local_10[0].val1 = '\0';
  local_10[0].val2 = 0xff;
  local_10[0].val3 = '\0';
  DsMix(local_10);
  return;
}



/* 80025ea0 */
/* upstream candidate. Purpose unresolved */


void resident_boot_record_load_80025ea0(void)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  
  uVar1 = resident_ld_record_size_8002c5e0(0);
  uVar1 = resident_mem_peek_80027478(uVar1);
  resident_ld_request_8002c7ac(0,uVar1,0);
  resident_cd_pending_8002c580(0);
  puVar2 = (undefined4 *)resident_ld_relocate_dir_80027338(uVar1);
  resident_snd_load_bank_8002d96c(puVar2[4]);
  uVar1 = resident_ld_relocate_dir_80027338(*puVar2);
  resident_ld_upload_tims_8002722c(uVar1,*(undefined4 *)*puVar2);
  resident_load_tim_800271a0(puVar2[1]);
  resident_load_tim_800271a0(puVar2[2]);
  uVar1 = resident_ld_relocate_dir_80027338(puVar2[3]);
  resident_ld_upload_tims_8002722c(uVar1,*(undefined4 *)puVar2[3]);
  resident_entry_800a8194(0);
  resident_debug_text_reset_800275c8();
  return;
}



/* 80025f68 */
/* upstream candidate. Purpose unresolved */


void resident_flow_init_80025f68(void)

{
  resident_flow_globals_init_800257e8();
  resident_input_configs_default_80028bc0(iGp000002ec + 0x15c);
  *(uint *)(iGp000002ec + 0x120) = *(uint *)(iGp000002ec + 0x120) | 1;
  resident_hw_init_80025b00();
  resident_display_init_80025ddc();
  resident_volumes_init_80025e38();
  resident_kcd_requests_init_8002bcd8();
  resident_boot_record_load_80025ea0();
  resident_sound_init_8002d75c();
  resident_kcd_voice_reset_8002cbcc();
  resident_snd_cd_mix_8002d880(1);
  return;
}



/* 80025fe8 */
/* upstream candidate. invokes StopCARD, StopCallback, VSyncCallback, printf */


void resident_flow_shutdown_80025fe8(void)

{
  resident_entry_800a8194(0);
  VSyncCallback((f *)0x0);
  resident_entry_800a2f50();
  resident_pads_stop_80027064();
  StopCARD();
  resident_entry_800a7e18(3);
  StopCallback();
                    /* WARNING: Subroutine does not return */
  printf(s__bye_bye___80010000);
}



/* 80026034 */
/* listing expression. body: return; */


void resident_empty_return_80026034(void)

{
  return;
}



/* 80026044 */
/* upstream candidate. visible returns 0x60000004 / body: return 0x60000004; */


undefined4 resident_boot_phase_80026044(void)

{
  return 0x60000004;
}



/* 80026050 */
/* upstream candidate. Purpose unresolved */


void resident_buffers_flip_80026050(void)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = *(uint *)(iGp000002ec + 4) ^ 1;
  *(uint *)(iGp000002ec + 4) = uVar1;
  iVar2 = iGp000002e4 + uVar1 * 0x1014;
  *(int *)(iGp000002ec + 8) = iVar2 + 0xc;
  *(int *)(iGp000002ec + 0xc) = iVar2 + 8;
  *(int *)(iGp000002ec + 0x10) = iVar2 + 0x10;
  *(int *)(iGp000002ec + 0x14) = iVar2 + 0x14;
  resident_entry_800a8680(iVar2 + 8,3);
  return;
}



/* 80026054 */
/* unresolved. Purpose unresolved */


void resident_entry_80026054(undefined4 param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = *(uint *)(param_2 + 4) ^ 1;
  *(uint *)(param_2 + 4) = uVar1;
  iVar2 = iGp000002e4 + uVar1 * 0x1014;
  *(int *)(param_2 + 8) = iVar2 + 0xc;
  *(int *)(param_2 + 0xc) = iVar2 + 8;
  *(int *)(param_2 + 0x10) = iVar2 + 0x10;
  *(int *)(param_2 + 0x14) = iVar2 + 0x14;
  resident_entry_800a8680(iVar2 + 8,3);
  return;
}



/* 800260c0 */
/* upstream candidate. Purpose unresolved */


void resident_frame_present_800260c0(void)

{
  uint uVar1;
  undefined4 *puVar2;
  
  puVar2 = (undefined4 *)(iGp000002e4 + puGp000002ec[1] * 0x1014);
  resident_entry_800a89c4(puVar2[1]);
  resident_PutDrawEnv_800a87f8(*puVar2);
  if ((~*puGp000002ec & 4) != 0) {
    resident_entry_800a8788(puVar2 + 4);
  }
  uVar1 = ~*puGp000002ec;
  if ((uVar1 & 0x20000000) != 0) {
    if ((uVar1 & 0x2000000) == 0) {
      *puGp000002ec = *puGp000002ec & 0xfdffffff;
    }
    else {
      puGp000002ec[10] = puGp000002ec[10] + 1;
    }
  }
  puGp000002ec[9] = puGp000002ec[9] + 1;
  return;
}



/* 800260c4 */
/* unresolved. Purpose unresolved */


void resident_entry_800260c4(void)

{
  int in_v0;
  uint uVar1;
  undefined4 *puVar2;
  
  puVar2 = (undefined4 *)(iGp000002e4 + *(int *)(in_v0 + 4) * 0x1014);
  resident_entry_800a89c4(puVar2[1]);
  resident_PutDrawEnv_800a87f8(*puVar2);
  if ((~*puGp000002ec & 4) != 0) {
    resident_entry_800a8788(puVar2 + 4);
  }
  uVar1 = ~*puGp000002ec;
  if ((uVar1 & 0x20000000) != 0) {
    if ((uVar1 & 0x2000000) == 0) {
      *puGp000002ec = *puGp000002ec & 0xfdffffff;
    }
    else {
      puGp000002ec[10] = puGp000002ec[10] + 1;
    }
  }
  puGp000002ec[9] = puGp000002ec[9] + 1;
  return;
}



/* 800261a8 */
/* reviewed. Startup transfers control here after initializing the resident heap. */


void resident_main_start_800261a8(void)

{
  uint uVar1;
  
  __main();
  resident_flow_init_80025f68();
  VSync(0);
  resident_entry_800a80fc(1);
  do {
    while( true ) {
      resident_display_env_update_80025bc8();
      resident_buffers_flip_80026050();
      resident_pad_poll_80026e84();
      resident_input_map_80028c24(puGp000002ec + 0x14,puGp000002ec + 0x48,puGp000002ec + 0x57);
      resident_sound_driver_8002e1f4();
      resident_flow_scene_machine_80026350();
      resident_kcd_pump_8002c4dc();
      uVar1 = resident_overlay_packets_800278a8(puGp000002ec[3],puGp000002ec[5]);
      puGp000002ec[5] = uVar1;
      uVar1 = GetRCnt(0xf2000001);
      puGp000002ec[0x12] = uVar1;
      resident_entry_800a8194(0);
      uVar1 = GetRCnt(0xf2000001);
      puGp000002ec[0x13] = uVar1;
      VSync(*(int *)(iGp000002d4 + 0x14));
      uVar1 = VSync(-1);
      puGp000002ec[8] = uVar1;
      ResetRCnt(0xf2000001);
      resident_frame_present_800260c0();
      if ((*puGp000002ec & 8) != 0) {
        *puGp000002ec = *puGp000002ec & 0xfffffff7;
        resident_entry_800a8194(0);
      }
      uVar1 = *puGp000002ec;
      if ((uVar1 & 0x10000000) == 0) break;
      *puGp000002ec = uVar1 & 0xd3ffffff;
    }
    if ((uVar1 & 0x4000000) != 0) {
      *puGp000002ec = uVar1 & 0xfbffffff | 0x20000000;
    }
    if ((*puGp000002ec & 0x8000000) != 0) {
      *puGp000002ec = *puGp000002ec & 0xd7ffffff;
    }
  } while( true );
}



/* 80026350 */
/* upstream candidate. visible returns 0 */


undefined4 resident_flow_scene_machine_80026350(void)

{
  uint uVar1;
  
  if (puGp000002ec[0xd] == puGp000002ec[0xe]) {
    uVar1 = (**(code **)((&PTR_PTR_FUN_800b0134)[puGp000002ec[0xb] * 4] + puGp000002ec[0xc] * 4))();
  }
  else {
    uVar1 = (*(code *)(&PTR_FUN_800b4674)[puGp000002ec[0xc]])(puGp000002ec[0xd],puGp000002ec[0xf]);
    if ((uVar1 & 0x2000000) != 0) {
      puGp000002ec[0xc] = 0;
      puGp000002ec[0xe] = puGp000002ec[0xd];
    }
  }
  if (uVar1 != 0) {
    if ((uVar1 & 0x20000000) == 0) {
      if ((uVar1 & 0x8000000) == 0) {
        if ((uVar1 & 0x10000000) == 0) {
          if ((uVar1 & 0x4000000) != 0) {
            puGp000002ec[0xc] = puGp000002ec[0xc] + 1;
          }
        }
        else {
          puGp000002ec[0xc] = uVar1 & 0xff;
        }
      }
      else {
        puGp000002ec[0xc] = 0;
        puGp000002ec[0xb] = puGp000002ec[0xb] + 1;
      }
    }
    else {
      puGp000002ec[0xb] = uVar1 & 0xff;
      puGp000002ec[0xc] = 0;
    }
    if ((uVar1 & 0x28000000) != 0) {
      puGp000002ec[0xd] = *(uint *)(&DAT_800b0138 + puGp000002ec[0xb] * 0x10);
      puGp000002ec[0xf] = (uint)(&PTR_s__bye_bye___800b013c)[puGp000002ec[0xb] * 4];
      puGp000002ec[0x10] = *(uint *)(&DAT_800b0140 + puGp000002ec[0xb] * 0x10);
      if ((int)puGp000002ec[0xd] < 0) {
        puGp000002ec[0xe] = 0xffffffff;
      }
    }
    if ((uVar1 & 0x40000000) != 0) {
      resident_mem_heap_reset_800273fc(puGp000002ec[0x10]);
      *puGp000002ec = *puGp000002ec | 8;
    }
  }
  return 0;
}



/* 80026354 */
/* unresolved. visible returns 0 */


undefined4 resident_entry_80026354(undefined4 param_1,int param_2)

{
  uint uVar1;
  
  if (*(int *)(param_2 + 0x34) == *(int *)(param_2 + 0x38)) {
    uVar1 = (**(code **)((&PTR_PTR_FUN_800b0134)[*(int *)(param_2 + 0x2c) * 4] +
                        *(int *)(param_2 + 0x30) * 4))();
  }
  else {
    uVar1 = (*(code *)(&PTR_FUN_800b4674)[*(int *)(param_2 + 0x30)])
                      (*(int *)(param_2 + 0x34),*(undefined4 *)(param_2 + 0x3c));
    if ((uVar1 & 0x2000000) != 0) {
      puGp000002ec[0xc] = 0;
      puGp000002ec[0xe] = puGp000002ec[0xd];
    }
  }
  if (uVar1 != 0) {
    if ((uVar1 & 0x20000000) == 0) {
      if ((uVar1 & 0x8000000) == 0) {
        if ((uVar1 & 0x10000000) == 0) {
          if ((uVar1 & 0x4000000) != 0) {
            puGp000002ec[0xc] = puGp000002ec[0xc] + 1;
          }
        }
        else {
          puGp000002ec[0xc] = uVar1 & 0xff;
        }
      }
      else {
        puGp000002ec[0xc] = 0;
        puGp000002ec[0xb] = puGp000002ec[0xb] + 1;
      }
    }
    else {
      puGp000002ec[0xb] = uVar1 & 0xff;
      puGp000002ec[0xc] = 0;
    }
    if ((uVar1 & 0x28000000) != 0) {
      puGp000002ec[0xd] = *(uint *)(&DAT_800b0138 + puGp000002ec[0xb] * 0x10);
      puGp000002ec[0xf] = (uint)(&PTR_s__bye_bye___800b013c)[puGp000002ec[0xb] * 4];
      puGp000002ec[0x10] = *(uint *)(&DAT_800b0140 + puGp000002ec[0xb] * 0x10);
      if ((int)puGp000002ec[0xd] < 0) {
        puGp000002ec[0xe] = 0xffffffff;
      }
    }
    if ((uVar1 & 0x40000000) != 0) {
      resident_mem_heap_reset_800273fc(puGp000002ec[0x10]);
      *puGp000002ec = *puGp000002ec | 8;
    }
  }
  return 0;
}



/* 8002654c */
/* upstream candidate. loop */


void resident_pads_init_8002654c(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  char cVar4;
  char *pcVar5;
  undefined *puVar6;
  int iVar7;
  
  uVar2 = 0;
  puVar6 = puGp00000010;
  do {
    *puVar6 = 0;
    uVar2 = uVar2 + 1;
    puVar6 = puVar6 + 1;
  } while (uVar2 < 0xd0);
  iVar3 = 0;
  iVar7 = 0x44;
  *(undefined4 *)(puGp00000010 + 200) = param_2;
  *(undefined4 *)(puGp00000010 + 0xc4) = param_3;
  *(undefined4 *)(puGp00000010 + 0xcc) = param_4;
  do {
    pcVar5 = puGp00000010 + iVar7;
    cVar4 = '\0';
    if (3 < iVar3) {
      cVar4 = '\f';
    }
    cVar1 = (char)iVar3;
    *(int *)(pcVar5 + 4) = param_1;
    param_1 = param_1 + 0x1a;
    iVar7 = iVar7 + 0x10;
    iVar3 = iVar3 + 1;
    *pcVar5 = cVar4 + cVar1;
  } while (iVar3 < 8);
  resident_pad_init_direct_8009ddd0(puGp00000010,puGp00000010 + 0x22);
  resident_pad_start_com_api_8009cd30();
  resident_entry_8009b910(3);
  return;
}



/* 800265f0 */
/* upstream candidate. loop / visible returns 0 */


int resident_pad_id_cmp_800265f0(short *param_1,short *param_2)

{
  short sVar1;
  
  while( true ) {
    sVar1 = *param_1;
    if ((int)*param_1 != (int)*param_2) {
      return (int)*param_1 - (int)*param_2;
    }
    param_1 = param_1 + 1;
    if (sVar1 == 0) break;
    param_2 = param_2 + 1;
  }
  return 0;
}



/* 8002660c */
/* unresolved. loop / visible returns 0 */


int resident_entry_8002660c(short *param_1,short *param_2)

{
  short sVar1;
  
  while( true ) {
    sVar1 = *param_1;
    if ((int)*param_1 != (int)*param_2) {
      return (int)*param_1 - (int)*param_2;
    }
    param_1 = param_1 + 1;
    if (sVar1 == 0) break;
    param_2 = param_2 + 1;
  }
  return 0;
}



/* 80026628 */
/* upstream candidate. loop / visible returns 0xfffffffe / invokes thunk_FUN_8002660c */


undefined4 resident_pad_id_lookup_80026628(undefined4 param_1)

{
  int iVar1;
  undefined4 *puVar2;
  uint uVar3;
  
  uVar3 = 0;
  puVar2 = &DAT_800b01c4;
  do {
    iVar1 = thunk_FUN_8002660c(param_1,puVar2[1]);
    uVar3 = uVar3 + 1;
    if (iVar1 == 0) {
      return *puVar2;
    }
    puVar2 = puVar2 + 2;
  } while (uVar3 < 2);
  return 0xfffffffe;
}



/* 80026694 */
/* upstream candidate. switch dispatch */


undefined4 resident_pad_mode_code_80026694(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0xffffffff;
  switch(param_1) {
  case 1:
    uVar1 = 3;
    break;
  case 2:
    uVar1 = 2;
    break;
  case 3:
    uVar1 = 5;
    break;
  case 4:
    uVar1 = 1;
    break;
  case 5:
    uVar1 = 4;
    break;
  case 6:
    uVar1 = 7;
    break;
  case 7:
    uVar1 = 6;
  }
  return uVar1;
}



/* 80026700 */
/* unresolved. loop / visible returns 0 */


byte resident_entry_80026700(uint param_1)

{
  byte *pbVar1;
  int iVar2;
  
  iVar2 = 0;
  if (0 < *(int *)(iGp00000010 + 0xc4)) {
    pbVar1 = *(byte **)(iGp00000010 + 200);
    do {
      iVar2 = iVar2 + 1;
      if (*pbVar1 == param_1) {
        return pbVar1[1];
      }
      pbVar1 = pbVar1 + 3;
    } while (iVar2 < *(int *)(iGp00000010 + 0xc4));
  }
  return 0;
}



/* 80026754 */
/* unresolved. loop / visible returns 0 */


byte resident_entry_80026754(uint param_1)

{
  byte *pbVar1;
  int iVar2;
  
  iVar2 = 0;
  if (0 < *(int *)(iGp00000010 + 0xc4)) {
    pbVar1 = *(byte **)(iGp00000010 + 200);
    do {
      iVar2 = iVar2 + 1;
      if (*pbVar1 == param_1) {
        return pbVar1[2];
      }
      pbVar1 = pbVar1 + 3;
    } while (iVar2 < *(int *)(iGp00000010 + 0xc4));
  }
  return 0;
}



/* 800267a8 */
/* upstream candidate. Purpose unresolved */


undefined4 resident_bytes3_differ_800267a8(char *param_1,char *param_2)

{
  undefined4 uVar1;
  
  uVar1 = 1;
  if (((*param_1 == *param_2) && (uVar1 = 1, param_1[1] == param_2[1])) &&
     (uVar1 = 0, param_1[2] != param_2[2])) {
    uVar1 = 1;
  }
  return uVar1;
}



/* 800267f0 */
/* upstream candidate. loop / visible returns 0 */


undefined resident_pad_act_bit_800267f0(undefined4 param_1)

{
  int iVar1;
  undefined1 *puVar2;
  uint uVar3;
  
  uVar3 = 0;
  puVar2 = &DAT_800b01d4;
  do {
    iVar1 = resident_bytes3_differ_800267a8(param_1,puVar2 + 1);
    uVar3 = uVar3 + 1;
    if (iVar1 == 0) {
      return *puVar2;
    }
    puVar2 = puVar2 + 4;
  } while (uVar3 < 3);
  return 0;
}



/* 8002685c */
/* upstream candidate. loop / visible returns 0 */


undefined4 resident_pad_setup_8002685c(undefined *param_1)

{
  undefined uVar1;
  bool bVar2;
  undefined uVar3;
  byte bVar4;
  undefined2 uVar5;
  int iVar6;
  undefined4 uVar7;
  undefined2 *puVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  uint uVar11;
  uint uVar12;
  int iVar13;
  undefined2 local_38 [7];
  undefined2 local_2a;
  undefined local_28;
  undefined local_27;
  undefined local_26;
  
  uVar1 = *param_1;
  iVar6 = resident_entry_8009cdbc(uVar1);
  uVar7 = resident_entry_8009ce88(uVar1,1,0);
  uVar5 = resident_entry_8009ce88(uVar1,2,0);
  param_1[2] = (char)iVar6;
  if (iVar6 == 0) {
    **(undefined **)(param_1 + 4) = 0;
    *(undefined *)(*(int *)(param_1 + 4) + 1) = 0;
    *(undefined2 *)(*(int *)(param_1 + 4) + 10) = 0;
    param_1[1] = 0;
    uVar7 = 0;
  }
  else {
    bVar4 = param_1[1];
    if (bVar4 == 1) {
      uVar7 = 0;
      if (iVar6 == 6) {
        param_1[0xd] = 0xff;
        param_1[0xc] = 0xff;
        param_1[0xb] = 0xff;
        param_1[10] = 0xff;
        param_1[9] = 0xff;
        param_1[8] = 0xff;
        bVar4 = resident_entry_8009cf80(uVar1,0xffffffff,0);
        iVar6 = 0;
        if (bVar4 != 0) {
          bVar2 = true;
          uVar11 = 0;
          do {
            if (!bVar2) break;
            local_28 = resident_entry_8009cf80(uVar1,iVar6,1);
            local_27 = resident_entry_8009cf80(uVar1,iVar6,2);
            local_26 = resident_entry_8009cf80(uVar1,iVar6,3);
            iVar13 = resident_pad_act_bit_800267f0(&local_28);
            uVar12 = uVar11;
            if (iVar13 != 0) {
              uVar12 = uVar11 + 1;
              param_1[(uVar11 & 0xff) + 8] = (char)iVar6;
            }
            iVar6 = iVar6 + 1;
            *(byte *)(*(int *)(param_1 + 4) + 1) =
                 *(byte *)(*(int *)(param_1 + 4) + 1) | (byte)iVar13;
            bVar2 = iVar6 < 6;
            uVar11 = uVar12;
          } while (iVar6 < (int)(uint)bVar4);
        }
        resident_libpad_set_act_align_8009d0fc(uVar1,param_1 + 8);
        param_1[1] = 2;
        uVar7 = 0;
      }
    }
    else {
      if (bVar4 < 2) {
        if (bVar4 != 0) {
          param_1[1] = 0;
          return 0;
        }
        if (iVar6 != 2) {
          if (iVar6 != 6) {
            return 0;
          }
          iVar6 = resident_entry_8009ce88(uVar1,4,0xffffffff);
          iVar13 = 7;
          puVar8 = &local_2a;
          do {
            *puVar8 = 0;
            iVar13 = iVar13 + -1;
            puVar8 = puVar8 + -1;
          } while (-1 < iVar13);
          iVar13 = 0;
          if (0 < iVar6) {
            puVar8 = local_38;
            do {
              if (6 < iVar13) break;
              uVar5 = resident_entry_8009ce88(uVar1,4,iVar13);
              *puVar8 = uVar5;
              iVar13 = iVar13 + 1;
              puVar8 = puVar8 + 1;
            } while (iVar13 < iVar6);
          }
          uVar7 = resident_pad_id_lookup_80026628(local_38);
          uVar9 = resident_entry_80026700(uVar7);
          uVar10 = resident_entry_80026754(uVar7);
          **(undefined **)(param_1 + 4) = (char)uVar7;
          resident_libpad_set_main_mode_8009d134(uVar1,uVar9,uVar10);
          *(undefined *)(*(int *)(param_1 + 4) + 1) = 0;
          param_1[1] = 1;
          return 0;
        }
        uVar3 = resident_pad_mode_code_80026694(uVar7);
        **(undefined **)(param_1 + 4) = uVar3;
        *(byte *)(*(int *)(param_1 + 4) + 1) = *(byte *)(iGp00000010 + 0xcc) & 1;
        iVar13 = *(int *)(param_1 + 4);
        iVar6 = 2;
      }
      else {
        if (bVar4 != 2) {
          param_1[1] = 0;
          return 0;
        }
        if (iVar6 != 6) {
          return 0;
        }
        iVar6 = 0;
        uVar12 = 0;
        uVar11 = (uint)*(byte *)(*(int *)(param_1 + 4) + 1);
        do {
          if ((uVar11 & 1) != 0) {
            iVar6 = iVar6 + 1;
          }
          uVar12 = uVar12 + 1;
          uVar11 = (int)(uint)*(byte *)(*(int *)(param_1 + 4) + 1) >> (uVar12 & 0x1f);
        } while ((int)uVar12 < 6);
        iVar13 = *(int *)(param_1 + 4);
      }
      resident_libpad_set_act_8009d17c(uVar1,iVar13 + 2,iVar6);
      *(undefined2 *)(*(int *)(param_1 + 4) + 10) = uVar5;
    }
  }
  return uVar7;
}



/* 80026ba4 */
/* upstream candidate. Purpose unresolved */


void resident_pad_parse_80026ba4(ushort *param_1,undefined *param_2)

{
  int iVar1;
  uint uVar2;
  ushort uVar3;
  ushort uVar4;
  undefined *puVar5;
  ushort *puVar6;
  uint uVar7;
  
  puVar5 = *(undefined **)(param_2 + 4);
  uVar7 = (uint)*param_1;
  puVar5[0xd] = 0;
  if ((puVar5[0xc] == '\0') && ((~uVar7 & 0xff) == 0xff)) {
    iVar1 = resident_pad_setup_8002685c(param_2);
    if (iVar1 == 0) {
      uVar7 = 0;
LAB_80026c28:
      puVar5[0xd] = 2;
    }
  }
  else if (param_2[0xe] != '\0') {
    iVar1 = resident_pad_setup_8002685c(param_2);
    if (iVar1 == 0) goto LAB_80026c28;
    param_2[0xe] = 0;
  }
  if ((~uVar7 & 0xff) == 0xff) {
    uVar7 = uVar7 >> 8;
    if ((puVar5[0xc] != '\0') && (*(short *)(puVar5 + 10) != 0)) {
      resident_entry_8009cdbc(*param_2);
      uVar2 = resident_entry_8009ce88(*param_2,2,0);
      if (uVar2 != *(ushort *)(puVar5 + 10)) {
        uVar7 = 0;
        puVar5[0xd] = 4;
        param_2[1] = 1;
        param_2[0xe] = 1;
      }
    }
    puVar5[0xc] = (char)uVar7;
    uVar4 = param_1[1];
    uVar3 = *(ushort *)(puVar5 + 0xe);
    *(ushort *)(puVar5 + 0xe) = ~uVar4;
    *(ushort *)(puVar5 + 0x10) = ~uVar4 & ~uVar3;
    puVar6 = param_1 + 2;
    if (uVar7 != 0x43) {
      if (0x43 < uVar7) {
        if (uVar7 == 99) {
          uVar4 = *puVar6;
          uVar3 = param_1[3];
          *(undefined2 *)(puVar5 + 0x18) = 0;
          *(undefined2 *)(puVar5 + 0x16) = 0;
LAB_80026dfc:
          *(ushort *)(puVar5 + 0x12) = uVar4;
          *(ushort *)(puVar5 + 0x14) = uVar3;
          return;
        }
        if (uVar7 < 100) {
          if (uVar7 == 0x53) {
LAB_80026d4c:
            uVar4 = *puVar6;
            uVar3 = param_1[3];
            *(ushort *)(puVar5 + 0x12) = uVar4 >> 8;
            *(ushort *)(puVar5 + 0x14) = uVar4 & 0xff;
            *(ushort *)(puVar5 + 0x16) = uVar3 >> 8;
            *(ushort *)(puVar5 + 0x18) = uVar3 & 0xff;
            return;
          }
          *(undefined2 *)(puVar5 + 0x18) = 0;
        }
        else {
          if (uVar7 == 0x73) goto LAB_80026d4c;
          if (uVar7 == 0xe3) {
            uVar4 = *puVar6;
            uVar3 = param_1[3];
            *(undefined2 *)(puVar5 + 0x18) = 0;
            *(ushort *)(puVar5 + 0x16) = uVar4 - *(short *)(puVar5 + 0x12);
            goto LAB_80026dfc;
          }
          *(undefined2 *)(puVar5 + 0x18) = 0;
        }
        goto LAB_80026e5c;
      }
      if (uVar7 == 0x23) goto LAB_80026d4c;
      if (uVar7 < 0x24) {
        if (uVar7 == 0x12) {
          uVar4 = *puVar6;
          *(short *)(puVar5 + 0x12) = (short)(char)(uVar4 >> 8);
          *(short *)(puVar5 + 0x14) = (short)(char)uVar4;
          *(short *)(puVar5 + 0x16) = *(short *)(puVar5 + 0x16) + *(short *)(puVar5 + 0x12);
          *(short *)(puVar5 + 0x18) = *(short *)(puVar5 + 0x18) + *(short *)(puVar5 + 0x14);
          return;
        }
        *(undefined2 *)(puVar5 + 0x18) = 0;
        goto LAB_80026e5c;
      }
    }
  }
  else {
    puVar5[0xd] = 1;
    if (puVar5[0xc] != '\0') {
      puVar5[0xd] = 8;
    }
    param_2[1] = 0;
    *puVar5 = 0;
    puVar5[1] = 0;
    puVar5[7] = 0;
    puVar5[6] = 0;
    puVar5[5] = 0;
    puVar5[4] = 0;
    puVar5[3] = 0;
    puVar5[2] = 0;
    *(undefined2 *)(puVar5 + 8) = 0;
    *(undefined2 *)(puVar5 + 10) = 0;
    puVar5[0xc] = 0;
    *(undefined2 *)(puVar5 + 0x10) = 0;
    *(undefined2 *)(puVar5 + 0xe) = 0;
  }
  *(undefined2 *)(puVar5 + 0x18) = 0;
LAB_80026e5c:
  *(undefined2 *)(puVar5 + 0x16) = 0;
  *(undefined2 *)(puVar5 + 0x14) = 0;
  *(undefined2 *)(puVar5 + 0x12) = 0;
  return;
}



/* 80026e84 */
/* upstream candidate. loop */


void resident_pad_poll_80026e84(void)

{
  bool bVar1;
  int iVar2;
  ushort *puVar3;
  int iVar4;
  int iVar5;
  
  iVar2 = resident_pad_chk_vsync_api_8009cd10();
  puVar3 = puGp00000010;
  if (iVar2 != 0) {
    if (((~*puGp00000010 & 0xff) == 0xff) && (*puGp00000010 >> 8 == 0x80)) {
      iVar5 = 0x44;
      puVar3 = puGp00000010 + 1;
      iVar2 = 1;
      do {
        iVar4 = iVar2;
        iVar2 = (int)puGp00000010 + iVar5;
        iVar5 = iVar5 + 0x10;
        resident_pad_parse_80026ba4(puVar3,iVar2);
        puVar3 = puVar3 + 4;
        iVar2 = iVar4 + 1;
      } while (iVar4 < 4);
    }
    else {
      resident_pad_parse_80026ba4(puGp00000010,puGp00000010 + 0x22);
      iVar5 = 0x54;
      iVar2 = 2;
      do {
        iVar4 = iVar2;
        puVar3 = puVar3 + 4;
        *puVar3 = 0xffff;
        iVar2 = (int)puGp00000010 + iVar5;
        iVar5 = iVar5 + 0x10;
        resident_pad_parse_80026ba4(puVar3,iVar2);
        iVar2 = iVar4 + 1;
      } while (iVar4 < 4);
    }
    if (((~puGp00000010[0x11] & 0xff) == 0xff) && (puGp00000010[0x11] >> 8 == 0x80)) {
      if (iVar4 < 8) {
        iVar2 = iVar4 * 0x10 + 0x44;
        puVar3 = puGp00000010 + 0x12;
        do {
          iVar4 = iVar4 + 1;
          iVar5 = (int)puGp00000010 + iVar2;
          iVar2 = iVar2 + 0x10;
          resident_pad_parse_80026ba4(puVar3,iVar5);
          puVar3 = puVar3 + 4;
        } while (iVar4 < 8);
      }
    }
    else {
      puVar3 = puGp00000010 + 0x15;
      resident_pad_parse_80026ba4(puGp00000010 + 0x11,puGp00000010 + iVar4 * 8 + 0x22);
      if (iVar4 + 1 < 8) {
        iVar2 = (iVar4 + 1) * 0x10 + 0x44;
        iVar4 = iVar4 + 2;
        do {
          *puVar3 = 0xffff;
          iVar5 = (int)puGp00000010 + iVar2;
          iVar2 = iVar2 + 0x10;
          resident_pad_parse_80026ba4(puVar3,iVar5);
          bVar1 = iVar4 < 8;
          iVar4 = iVar4 + 1;
          puVar3 = puVar3 + 4;
        } while (bVar1);
      }
    }
  }
  return;
}



/* 80027064 */
/* upstream candidate. body: FUN_8009cd50(); return; */


/* Possible op_vnew.obj/__builtin_vec_new
   Possible op_vdel.obj/__builtin_vec_delete */

void resident_pads_stop_80027064(void)

{
  resident_pad_stop_com_api_8009cd50();
  return;
}



/* 80027084 */
/* upstream candidate. invokes printf */


void resident_load_tim_at_80027084(undefined4 *param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,
                 undefined2 param_5)

{
  undefined *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint *puVar5;
  int iVar6;
  uint extraout_v1;
  uint uVar7;
  uint in_t0;
  uint uVar8;
  undefined8 uVar9;
  undefined auStack_38 [4];
  undefined *local_34;
  int local_30;
  undefined *local_2c;
  int local_28;
  undefined local_20 [4];
  undefined4 uStack_1c;
  
  iVar6 = resident_open_tim_800aad48();
  if (iVar6 != 0) {
                    /* WARNING: Subroutine does not return */
    printf(s_Can_t_open_TIM___08x__80010030,*param_1);
  }
  uVar9 = resident_read_tim_800aad58(auStack_38);
  uVar7 = (uint)((ulonglong)uVar9 >> 0x20);
  if ((int)uVar9 == 0) {
                    /* WARNING: Subroutine does not return */
    printf(s_Can_t_read_TIM___08x__80010048,*param_1);
  }
  if (local_30 != 0) {
    uVar2 = (uint)(local_34 + 3) & 3;
    uVar4 = (uint)local_34 & 3;
    uVar3 = (uint)(local_34 + 7) & 3;
    uVar8 = (uint)(local_34 + 4) & 3;
    in_t0 = (*(int *)(local_34 + 7 + -uVar3) << (3 - uVar3) * 8 |
            in_t0 & 0xffffffffU >> (uVar3 + 1) * 8) & -1 << (4 - uVar8) * 8 |
            *(uint *)(local_34 + 4 + -uVar8) >> uVar8 * 8;
    puVar1 = local_20 + 3;
    uVar3 = (uint)puVar1 & 3;
    *(uint *)(puVar1 + -uVar3) =
         *(uint *)(puVar1 + -uVar3) & -1 << (uVar3 + 1) * 8 |
         ((*(int *)(local_34 + 3 + -uVar2) << (3 - uVar2) * 8 |
          uVar7 & 0xffffffffU >> (uVar2 + 1) * 8) & -1 << (4 - uVar4) * 8 |
         *(uint *)(local_34 + -uVar4) >> uVar4 * 8) >> (3 - uVar3) * 8;
    uVar7 = (int)&uStack_1c + 3U & 3;
    puVar5 = (uint *)(((int)&uStack_1c + 3U) - uVar7);
    *puVar5 = *puVar5 & -1 << (uVar7 + 1) * 8 | in_t0 >> (3 - uVar7) * 8;
    local_20 = (undefined  [4])CONCAT22(param_5,param_4);
    local_34 = local_20;
    uStack_1c = in_t0;
    resident_LoadImage_800a8440(local_20,local_30);
    uVar7 = extraout_v1;
  }
  if (local_28 != 0) {
    uVar2 = (int)local_2c + 3U & 3;
    uVar4 = (uint)local_2c & 3;
    uVar3 = (int)local_2c + 7U & 3;
    uVar8 = (int)local_2c + 4U & 3;
    uVar8 = (*(int *)(((int)local_2c + 7U) - uVar3) << (3 - uVar3) * 8 |
            in_t0 & 0xffffffffU >> (uVar3 + 1) * 8) & -1 << (4 - uVar8) * 8 |
            *(uint *)(((int)local_2c + 4U) - uVar8) >> uVar8 * 8;
    puVar1 = local_20 + 3;
    uVar3 = (uint)puVar1 & 3;
    *(uint *)(puVar1 + -uVar3) =
         *(uint *)(puVar1 + -uVar3) & -1 << (uVar3 + 1) * 8 |
         ((*(int *)(((int)local_2c + 3U) - uVar2) << (3 - uVar2) * 8 |
          uVar7 & 0xffffffffU >> (uVar2 + 1) * 8) & -1 << (4 - uVar4) * 8 |
         *(uint *)((int)local_2c - uVar4) >> uVar4 * 8) >> (3 - uVar3) * 8;
    uVar7 = (int)&uStack_1c + 3U & 3;
    puVar5 = (uint *)(((int)&uStack_1c + 3U) - uVar7);
    *puVar5 = *puVar5 & -1 << (uVar7 + 1) * 8 | uVar8 >> (3 - uVar7) * 8;
    local_20 = (undefined  [4])CONCAT22(param_3,param_2);
    local_2c = local_20;
    uStack_1c = uVar8;
    resident_LoadImage_800a8440(local_20,local_28);
  }
  return;
}



/* 800271a0 */
/* upstream candidate. invokes printf */


void resident_load_tim_800271a0(undefined4 param_1)

{
  int iVar1;
  undefined auStack_20 [4];
  undefined4 local_1c;
  int local_18;
  undefined4 local_14;
  int local_10;
  
  iVar1 = resident_open_tim_800aad48();
  if (iVar1 != 0) {
                    /* WARNING: Subroutine does not return */
    printf(s_Can_t_open_TIM___08x__80010030,param_1);
  }
  iVar1 = resident_read_tim_800aad58(auStack_20);
  if (iVar1 == 0) {
                    /* WARNING: Subroutine does not return */
    printf(s_Can_t_read_TIM___08x__80010048,param_1);
  }
  if (local_10 != 0) {
    resident_LoadImage_800a8440(local_14);
  }
  if (local_18 != 0) {
    resident_LoadImage_800a8440(local_1c);
  }
  return;
}



/* 8002722c */
/* upstream candidate. loop / invokes printf */


void resident_ld_upload_tims_8002722c(undefined4 *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined auStack_28 [4];
  undefined4 local_24;
  int local_20;
  undefined4 local_1c;
  int local_18;
  
  iVar2 = 0;
  if (0 < param_2) {
    do {
      iVar1 = resident_open_tim_800aad48(*param_1);
      if (iVar1 != 0) {
                    /* WARNING: Subroutine does not return */
        printf(s_Can_t_open_TIM___08x__80010030,*param_1);
      }
      iVar1 = resident_read_tim_800aad58(auStack_28);
      if (iVar1 == 0) {
                    /* WARNING: Subroutine does not return */
        printf(s_Can_t_read_TIM___08x__80010048,*param_1);
      }
      if (local_18 != 0) {
        resident_LoadImage_800a8440(local_1c);
      }
      if (local_20 != 0) {
        resident_LoadImage_800a8440(local_24);
      }
      iVar2 = iVar2 + 1;
      param_1 = param_1 + 1;
    } while (iVar2 < param_2);
  }
  return;
}



/* 800272f0 */
/* upstream candidate. Purpose unresolved */


undefined4 resident_ld_texture_set_800272f0(undefined4 param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  uVar1 = resident_ulz_decode_800afd08();
  uVar2 = resident_ld_relocate_dir_80027338(param_2);
  resident_ld_upload_tims_8002722c(uVar2,*param_2);
  return uVar1;
}



/* 80027338 */
/* upstream candidate. loop */


ushort * resident_ld_relocate_dir_80027338(ushort *param_1)

{
  ushort uVar1;
  int iVar2;
  uint *puVar3;
  
  puVar3 = (uint *)(param_1 + 2);
  uVar1 = *param_1;
  iVar2 = 0;
  if (uVar1 != 0) {
    do {
      if ((*puVar3 & 0x80000000) == 0) {
        *puVar3 = *puVar3 + (int)param_1;
      }
      iVar2 = iVar2 + 1;
      puVar3 = puVar3 + 1;
    } while (iVar2 < (int)(uint)uVar1);
  }
  return param_1 + 2;
}



/* 80027380 */
/* upstream candidate. loop / visible returns param_1 */


int resident_ld_relocate_words_80027380(int param_1,uint *param_2,int param_3)

{
  int iVar1;
  
  iVar1 = 0;
  if (0 < param_3) {
    do {
      if ((*param_2 & 0x80000000) == 0) {
        *param_2 = *param_2 + param_1;
      }
      iVar1 = iVar1 + 1;
      param_2 = param_2 + 1;
    } while (iVar1 < param_3);
  }
  return param_1;
}



/* 800273bc */
/* upstream candidate. loop */


int resident_record_checksum_800273bc(int param_1,int param_2,int param_3)

{
  int iVar1;
  byte *pbVar2;
  
  pbVar2 = (byte *)(param_1 + 4);
  iVar1 = 0;
  for (param_2 = param_2 + -4; param_2 != 0; param_2 = param_2 + -2) {
    iVar1 = iVar1 + (uint)*pbVar2 + 0x10001 + param_2;
    pbVar2 = pbVar2 + 2;
  }
  return iVar1 - param_3;
}



/* 800273fc */
/* upstream candidate. body: *(undefined4 *)(iGp000002ec + 0x1c) = param_1; *(undefined4 *)(iGp000002ec + 0x18) = param_1; return; */


void resident_mem_heap_reset_800273fc(undefined4 param_1)

{
  *(undefined4 *)(iGp000002ec + 0x1c) = param_1;
  *(undefined4 *)(iGp000002ec + 0x18) = param_1;
  return;
}



/* 80027410 */
/* upstream candidate. invokes printf */


int resident_mem_alloc_80027410(int param_1)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = *(int *)(iGp000002ec + 0x1c);
  uVar2 = iVar1 + (param_1 + 3U & 0xfffffffc);
  *(uint *)(iGp000002ec + 0x1c) = uVar2;
  if (uVar2 < 0x801fb701) {
    return iVar1;
  }
                    /* WARNING: Subroutine does not return */
  printf(s_Error__MemAlloc__Overflow__d_byt_80010060,uVar2 + 0x7fe04900);
}



/* 80027464 */
/* listing expression. visible returns 0 / body: return 0; */


undefined4 resident_return_0_80027464(void)

{
  return 0;
}



/* 80027478 */
/* upstream candidate. invokes printf */


undefined4 resident_mem_peek_80027478(int param_1)

{
  uint uVar1;
  
  uVar1 = *(int *)(iGp000002ec + 0x1c) + (param_1 + 3U & 0xfffffffc);
  if (uVar1 < 0x801fb701) {
    return *(undefined4 *)(iGp000002ec + 0x1c);
  }
                    /* WARNING: Subroutine does not return */
  printf(s_Error__MemNoAlloc__Overflow__d_b_80010094,uVar1 + 0x7fe04900);
}



/* 800274cc */
/* listing expression. visible returns 0 / body: return 0; */


undefined4 resident_return_0_800274cc(void)

{
  return 0;
}



/* 800274e0 */
/* upstream candidate. invokes printf */


undefined4 resident_mem_low_check_800274e0(uint param_1)

{
  uint uVar1;
  
  uVar1 = *(int *)(iGp000002ec + 0x1c) + (param_1 & 0xfffffffc);
  if (*(uint *)(iGp000002ec + 0x18) <= uVar1) {
    return *(undefined4 *)(iGp000002ec + 0x1c);
  }
                    /* WARNING: Subroutine does not return */
  printf(s_Error__MemFree__Underflow__d_byt_800100cc,*(uint *)(iGp000002ec + 0x18) - uVar1);
}



/* 80027524 */
/* listing expression. visible returns 0 / body: return 0; */


undefined4 resident_return_0_80027524(void)

{
  return 0;
}



/* 80027538 */
/* upstream candidate. visible returns param_1 / invokes printf */


uint resident_heap_set_80027538(uint param_1)

{
  *(uint *)(iGp000002ec + 0x1c) = param_1;
  if (*(uint *)(iGp000002ec + 0x18) <= param_1) {
    return param_1;
  }
                    /* WARNING: Subroutine does not return */
  printf(s_Error__MemSet__Underflow__d_byte_80010100,*(uint *)(iGp000002ec + 0x18) - param_1);
}



/* 8002753c */
/* unresolved. visible returns param_1 / invokes printf */


uint resident_entry_8002753c(uint param_1)

{
  int in_v0;
  
  *(uint *)(in_v0 + 0x1c) = param_1;
  if (*(uint *)(in_v0 + 0x18) <= param_1) {
    return param_1;
  }
                    /* WARNING: Subroutine does not return */
  printf(s_Error__MemSet__Underflow__d_byte_80010100,*(uint *)(in_v0 + 0x18) - param_1);
}



/* 80027570 */
/* listing expression. visible returns 0 / body: return 0; */


undefined4 resident_return_0_80027570(void)

{
  return 0;
}



/* 80027584 */
/* upstream candidate. body: return -0x7fe04900 - *(int *)(iGp000002ec + 0x1c); */


int resident_heap_free_80027584(void)

{
  return -0x7fe04900 - *(int *)(iGp000002ec + 0x1c);
}



/* 8002759c */
/* upstream candidate. loop / visible returns param_1 */


undefined4 * resident_word_copy_8002759c(undefined4 *param_1,undefined4 *param_2,int param_3)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = 0;
  if (0 < param_3) {
    do {
      uVar1 = *param_2;
      param_2 = param_2 + 1;
      iVar2 = iVar2 + 1;
      *param_1 = uVar1;
      param_1 = param_1 + 1;
    } while (iVar2 < param_3);
  }
  return param_1;
}



/* 800275c8 */
/* upstream candidate. Purpose unresolved */


void resident_debug_text_reset_800275c8(void)

{
  uGp000002f4 = 0x100010;
  puGp00000024[0x385] = 0x56140000;
  puGp00000024[0x386] = 0x56540000;
  *puGp00000024 = 0;
  puGp00000024[0x387] = 0x56940000;
  puGp00000024[0x388] = 0;
  return;
}



/* 800275fc */
/* upstream candidate. body: *(undefined4 *)(iGp00000024 + 0xe20) = param_1; return; */


void resident_debug_font_page_800275fc(undefined4 param_1)

{
  *(undefined4 *)(iGp00000024 + 0xe20) = param_1;
  return;
}



/* 80027608 */
/* upstream candidate. loop / visible returns param_1 */


uint resident_debug_text_80027608(uint param_1,int param_2,byte *param_3)

{
  byte bVar1;
  byte *pbVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint *puVar6;
  uint uVar7;
  
  puVar6 = (uint *)(piGp00000024 + *piGp00000024 * 2 + 1);
  uVar7 = piGp00000024[piGp00000024[0x388] + 0x385];
  bVar1 = *param_3;
  pbVar2 = param_3 + 1;
  iVar3 = *piGp00000024;
  while (bVar1 != 0) {
    uVar5 = bVar1 - 0x20;
    if (0x1c2 < iVar3 + 1) break;
    uVar4 = param_1 & 0xffff;
    param_1 = param_1 + 6;
    *puVar6 = uVar4 | param_2 << 0x10;
    puVar6[1] = (uVar5 & 0xf) * 6 | (((int)uVar5 >> 4) * 6 + 0x40) * 0x100 | uVar7;
    puVar6 = puVar6 + 2;
    bVar1 = *pbVar2;
    pbVar2 = pbVar2 + 1;
    iVar3 = iVar3 + 1;
  }
  *piGp00000024 = iVar3;
  return param_1;
}



/* 800276c8 */
/* upstream candidate. loop */


undefined4 resident_debug_number_800276c8(undefined4 param_1,undefined4 param_2,int param_3,ushort param_4)

{
  char cVar1;
  ushort uVar2;
  undefined4 uVar3;
  char *pcVar4;
  char *pcVar5;
  int iVar6;
  ushort uVar7;
  char local_10 [8];
  
  uVar2 = param_4 & 0xff;
  if (uVar2 < 10) {
    iVar6 = param_3;
    if (param_3 < 0) {
      iVar6 = -param_3;
    }
    uVar7 = 0;
    local_10[1] = 0;
    local_10[0] = '0';
    pcVar5 = local_10 + 1;
    if (uVar2 != 0) {
      do {
        pcVar4 = pcVar5 + -1;
        if (iVar6 == 0) {
          if (uVar7 != 0) {
            if ((param_4 & 0x400) != 0) break;
            if ((param_4 & 0x100) == 0) {
              *pcVar4 = ' ';
            }
            else {
              *pcVar4 = '0';
            }
          }
        }
        else {
          *pcVar4 = (char)iVar6 + (char)(iVar6 / 10) * -10 + '0';
          iVar6 = iVar6 / 10;
        }
        uVar7 = uVar7 + 1;
        pcVar5 = pcVar4;
      } while (uVar7 < uVar2);
    }
    if ((param_4 & 0x200) != 0) {
      if (param_3 < 0) {
        cVar1 = '-';
      }
      else {
        cVar1 = '+';
      }
      pcVar5[-1] = cVar1;
    }
    uVar3 = resident_debug_text_80027608();
  }
  else {
    uVar3 = 0xffffffff;
  }
  return uVar3;
}



/* 800277f0 */
/* upstream candidate. loop */


undefined4 resident_debug_hex_800277f0(undefined4 param_1,undefined4 param_2,uint param_3,int param_4)

{
  uint uVar1;
  uint *puVar2;
  undefined4 uVar3;
  int iVar4;
  undefined *puVar5;
  undefined auStack_28 [4];
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined local_11 [9];
  
  puVar5 = auStack_28 + 3;
  uVar1 = (uint)puVar5 & 3;
  *(uint *)(puVar5 + -uVar1) =
       *(uint *)(puVar5 + -uVar1) & -1 << (uVar1 + 1) * 8 |
       (uint)s_0123456789ABCDEF0123456789ABCDEF_80010124._0_4_ >> (3 - uVar1) * 8;
  auStack_28 = (undefined  [4])s_0123456789ABCDEF0123456789ABCDEF_80010124._0_4_;
  uVar1 = (uint)((uint *)((int)register0x00000074 + -0x25) + 1) & 3;
  puVar2 = (uint *)((int)((uint *)((int)register0x00000074 + -0x25) + 1) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 |
            (uint)s_0123456789ABCDEF0123456789ABCDEF_80010124._4_4_ >> (3 - uVar1) * 8;
  uStack_24 = s_0123456789ABCDEF0123456789ABCDEF_80010124._4_4_;
  uVar1 = (uint)((uint *)((int)register0x00000074 + -0x25) + 2) & 3;
  puVar2 = (uint *)((int)((uint *)((int)register0x00000074 + -0x25) + 2) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 |
            (uint)s_0123456789ABCDEF0123456789ABCDEF_80010124._8_4_ >> (3 - uVar1) * 8;
  uStack_20 = s_0123456789ABCDEF0123456789ABCDEF_80010124._8_4_;
  uVar1 = (uint)((uint *)((int)register0x00000074 + -0x25) + 3) & 3;
  puVar2 = (uint *)((int)((uint *)((int)register0x00000074 + -0x25) + 3) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 |
            (uint)s_0123456789ABCDEF0123456789ABCDEF_80010124._12_4_ >> (3 - uVar1) * 8;
  uStack_1c = s_0123456789ABCDEF0123456789ABCDEF_80010124._12_4_;
  if (param_4 < 10) {
    puVar5 = local_11 + 1;
    local_11[1] = 0;
    iVar4 = 0;
    if (0 < param_4) {
      do {
        puVar5 = puVar5 + -1;
        iVar4 = iVar4 + 1;
        *puVar5 = auStack_28[param_3 & 0xf];
        param_3 = (int)param_3 >> 4;
      } while (iVar4 < param_4);
    }
    uVar3 = resident_debug_text_80027608();
  }
  else {
    uVar3 = 0xffffffff;
  }
  return uVar3;
}



/* 800278a8 */
/* upstream candidate. loop */


uint * resident_overlay_packets_800278a8(uint *param_1,uint *param_2)

{
  uint uVar1;
  uint *puVar2;
  int iVar3;
  uint *puVar4;
  int iVar5;
  
  iVar3 = 0;
  iVar5 = *piGp00000024;
  puVar2 = (uint *)(piGp00000024 + 1);
  if (0 < iVar5) {
    puVar4 = param_2 + 4;
    do {
      puVar4[-3] = 0x64808080;
      iVar3 = iVar3 + 1;
      puVar4[-2] = *puVar2;
      uVar1 = puVar2[1];
      puVar2 = puVar2 + 2;
      *puVar4 = 0x60006;
      puVar4[-1] = uVar1;
      puVar4 = puVar4 + 5;
      *param_2 = *param_1 | 0x4000000;
      *param_1 = (uint)param_2 & 0xffffff;
      param_2 = param_2 + 5;
    } while (iVar3 < iVar5);
  }
  *(undefined *)((int)param_2 + 3) = 1;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
  param_2[1] = 0xe1000015;
  uGp000002f4 = 0x100010;
                    /* Probable PsyQ macro: addPrim(). */
  *param_2 = *param_2 & 0xff000000 | *param_1 & 0xffffff;
  *param_1 = *param_1 & 0xff000000 | (uint)param_2 & 0xffffff;
  *piGp00000024 = 0;
  return param_2 + 2;
}



/* 80027990 */
/* upstream candidate. loop */


uint resident_debug_print_at_80027990(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 local_resc;
  char acStack_220 [512];
  
  local_resc = param_4;
  iVar1 = resident_vsprintf_8002877c(acStack_220,param_3,&local_resc);
  iVar7 = 0;
  iVar5 = 0;
  iVar6 = param_1;
  if (0 < iVar1) {
    pcVar4 = acStack_220;
    do {
      if (*pcVar4 == '\t') {
        *pcVar4 = '\0';
        iVar2 = resident_debug_text_80027608(iVar6,param_2,acStack_220 + iVar5);
        iVar5 = iVar7 + 1;
        iVar6 = iVar6 + (((((iVar2 - iVar6) * 0x10000 >> 0x10) / 6) * 0x10000 >> 0x10) + 4 >> 2) *
                        0x18;
      }
      else if (*pcVar4 == '\n') {
        *pcVar4 = '\0';
        resident_debug_text_80027608(iVar6,param_2,acStack_220 + iVar5);
        iVar5 = iVar7 + 1;
        param_2 = param_2 + 6;
        iVar6 = (int)(short)param_1;
      }
      iVar7 = iVar7 + 1;
      pcVar4 = acStack_220 + iVar7;
    } while (iVar7 < iVar1);
  }
  uVar3 = resident_debug_text_80027608(iVar6,param_2,acStack_220 + iVar5);
  return uVar3 & 0xffff | param_2 << 0x10;
}



/* 80027998 */
/* unresolved. loop */


uint resident_entry_80027998(int param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined auStackX_c [4];
  char local_220 [512];
  
  iVar1 = resident_vsprintf_8002877c(local_220,param_3,auStackX_c);
  iVar7 = 0;
  iVar5 = 0;
  iVar6 = param_1;
  if (0 < iVar1) {
    pcVar4 = local_220;
    do {
      if (*pcVar4 == '\t') {
        *pcVar4 = '\0';
        iVar2 = resident_debug_text_80027608(iVar6,param_2,local_220 + iVar5);
        iVar5 = iVar7 + 1;
        iVar6 = iVar6 + (((((iVar2 - iVar6) * 0x10000 >> 0x10) / 6) * 0x10000 >> 0x10) + 4 >> 2) *
                        0x18;
      }
      else if (*pcVar4 == '\n') {
        *pcVar4 = '\0';
        resident_debug_text_80027608(iVar6,param_2,local_220 + iVar5);
        iVar5 = iVar7 + 1;
        param_2 = param_2 + 6;
        iVar6 = (int)(short)param_1;
      }
      iVar7 = iVar7 + 1;
      pcVar4 = local_220 + iVar7;
    } while (iVar7 < iVar1);
  }
  uVar3 = resident_debug_text_80027608(iVar6,param_2,local_220 + iVar5);
  return uVar3 & 0xffff | param_2 << 0x10;
}



/* 80027ae0 */
/* upstream candidate. loop */


void resident_debug_print_80027ae0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  uint uVar2;
  char *pcVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  undefined4 local_res4;
  undefined4 local_res8;
  undefined4 local_resc;
  char acStack_218 [512];
  
  iVar6 = 0;
  uVar5 = uGp000002f4 & 0xffff;
  uVar7 = uGp000002f4 >> 0x10;
  local_res4 = param_2;
  local_res8 = param_3;
  local_resc = param_4;
  iVar1 = resident_vsprintf_8002877c(acStack_218,param_1,&local_res4);
  iVar4 = 0;
  if (0 < iVar1) {
    pcVar3 = acStack_218;
    do {
      if (*pcVar3 == '\t') {
        *pcVar3 = '\0';
        uVar2 = resident_debug_text_80027608(uVar5,uVar7,acStack_218 + iVar4);
        iVar4 = iVar6 + 1;
        uVar5 = uVar5 + ((int)((uVar2 & 0xffff) - uVar5) / 6 + 4 >> 2) * 0x18;
      }
      else if (*pcVar3 == '\n') {
        *pcVar3 = '\0';
        resident_debug_text_80027608(uVar5,uVar7,acStack_218 + iVar4);
        iVar4 = iVar6 + 1;
        uVar7 = uVar7 + 6;
        uVar5 = 0x10;
      }
      iVar6 = iVar6 + 1;
      pcVar3 = acStack_218 + iVar6;
    } while (iVar6 < iVar1);
  }
  uVar5 = resident_debug_text_80027608(uVar5,uVar7,acStack_218 + iVar4);
  uGp000002f4 = uVar5 & 0xffff | uVar7 << 0x10;
  return;
}



/* 80027af0 */
/* unresolved. loop */


void resident_entry_80027af0(undefined4 param_1)

{
  int iVar1;
  uint uVar2;
  char *pcVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  undefined auStackX_4 [12];
  char local_218 [512];
  
  iVar6 = 0;
  uVar5 = uGp000002f4 & 0xffff;
  uVar7 = uGp000002f4 >> 0x10;
  iVar1 = resident_vsprintf_8002877c(local_218,param_1,auStackX_4);
  iVar4 = 0;
  if (0 < iVar1) {
    pcVar3 = local_218;
    do {
      if (*pcVar3 == '\t') {
        *pcVar3 = '\0';
        uVar2 = resident_debug_text_80027608(uVar5,uVar7,local_218 + iVar4);
        iVar4 = iVar6 + 1;
        uVar5 = uVar5 + ((int)((uVar2 & 0xffff) - uVar5) / 6 + 4 >> 2) * 0x18;
      }
      else if (*pcVar3 == '\n') {
        *pcVar3 = '\0';
        resident_debug_text_80027608(uVar5,uVar7,local_218 + iVar4);
        iVar4 = iVar6 + 1;
        uVar7 = uVar7 + 6;
        uVar5 = 0x10;
      }
      iVar6 = iVar6 + 1;
      pcVar3 = local_218 + iVar6;
    } while (iVar6 < iVar1);
  }
  uVar5 = resident_debug_text_80027608(uVar5,uVar7,local_218 + iVar4);
  uGp000002f4 = uVar5 & 0xffff | uVar7 << 0x10;
  return;
}



/* 80027c24 */
/* upstream candidate. Purpose unresolved */


void resident_text_put_80027c24(undefined param_1,int *param_2)

{
  undefined *puVar1;
  
  puVar1 = (undefined *)*param_2;
  *puVar1 = param_1;
  *param_2 = (int)(puVar1 + 1);
  return;
}



/* 80027c3c */
/* upstream candidate. loop / invokes trap */


undefined *
resident_number_digits_80027c3c(uint param_1,uint param_2,uint param_3,int param_4,uint param_5,int *param_6,
            int param_7)

{
  undefined *puVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  undefined *puVar5;
  longlong lVar6;
  
  lVar6 = CONCAT44(param_2,param_1);
  puVar5 = (undefined *)0x800c1350;
  if (param_5 == 8) {
    iVar3 = 3;
    uVar4 = 7;
  }
  else if ((int)param_5 < 9) {
    iVar3 = 0;
    if (param_5 == 2) {
      iVar3 = 1;
      uVar4 = 1;
    }
    else {
      uVar4 = 0;
    }
  }
  else {
    iVar3 = 0;
    if (param_5 == 0x10) {
      iVar3 = 4;
      uVar4 = 0xf;
    }
    else {
      uVar4 = 0;
    }
  }
  if (param_4 != 0) {
    if ((param_3 & 4) == 0) {
      if (iVar3 == 0) {
        do {
          uVar4 = param_1 / param_5;
          if (param_5 == 0) {
            trap(0x1c00);
          }
          puVar5 = puVar5 + -1;
          *puVar5 = *(undefined *)(param_7 + (param_1 - uVar4 * param_5));
          param_1 = uVar4;
        } while (uVar4 != 0);
      }
      else {
        do {
          puVar5 = puVar5 + -1;
          uVar2 = param_1 & uVar4;
          param_1 = param_1 >> iVar3;
          *puVar5 = *(undefined *)(param_7 + uVar2);
        } while (param_1 != 0);
      }
    }
    else if (iVar3 == 0) {
      do {
        iVar3 = (int)lVar6;
        lVar6 = resident_udivdi3_8009ea48(iVar3,(int)((ulonglong)lVar6 >> 0x20),param_5,(int)param_5 >> 0x1f);
        puVar5 = puVar5 + -1;
        *puVar5 = *(undefined *)(param_7 + (iVar3 - (int)lVar6 * param_5));
      } while (lVar6 != 0);
    }
    else {
      puVar1 = &DAT_800c134f;
      do {
        puVar5 = puVar1;
        uVar2 = uVar4 & param_1;
        if (iVar3 << 0x1a < 0) {
          param_1 = param_2 >> iVar3;
          param_2 = 0;
        }
        else {
          param_1 = param_1 >> iVar3;
          if (iVar3 != 0) {
            param_1 = param_1 | param_2 << (-iVar3 & 0x1fU);
          }
          param_2 = param_2 >> iVar3;
        }
        *puVar5 = *(undefined *)(param_7 + uVar2);
        puVar1 = puVar5 + -1;
      } while ((param_2 | param_1) != 0);
    }
  }
  *param_6 = -0x7ff3ecb0 - (int)puVar5;
  return puVar5;
}



/* 80027e80 */
/* upstream candidate. loop */


int resident_text_field_80027e80(undefined4 param_1,undefined *param_2,uint param_3,int param_4,int param_5,
                int param_6,int param_7)

{
  undefined uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = (param_3 >> 9 & 1) + param_7 + (uint)(param_4 != 0);
  if ((param_3 & 0x180) != 0) {
    iVar4 = iVar4 + 2;
  }
  iVar3 = iVar4;
  if (iVar4 < param_6) {
    iVar3 = param_6;
  }
  iVar2 = iVar3;
  if ((param_3 & 0x60) == 0) {
    for (; iVar2 < param_5; iVar2 = iVar2 + 1) {
      resident_text_put_80027c24(0x20,param_1);
    }
  }
  if (param_4 == 0) {
    if ((param_3 & 0x380) == 0) goto LAB_80027f70;
    resident_text_put_80027c24(0x30,param_1);
    param_4 = 0x78;
    if ((((param_3 & 0x80) == 0) && (param_4 = 0x58, (param_3 & 0x100) == 0)) &&
       (param_4 = 0x62, (param_3 & 0x400) == 0)) goto LAB_80027f70;
  }
  resident_text_put_80027c24(param_4,param_1);
LAB_80027f70:
  iVar2 = iVar3;
  if ((param_3 & 0x60) == 0x40) {
    for (; iVar2 < param_5; iVar2 = iVar2 + 1) {
      resident_text_put_80027c24(0x30,param_1);
    }
  }
  for (; iVar4 < param_6; iVar4 = iVar4 + 1) {
    resident_text_put_80027c24(0x30,param_1);
  }
  if (0 < param_7) {
    do {
      param_7 = param_7 + -1;
      uVar1 = *param_2;
      param_2 = param_2 + 1;
      resident_text_put_80027c24(uVar1,param_1);
    } while (0 < param_7);
  }
  iVar4 = iVar3;
  if ((param_3 & 0x20) != 0) {
    for (; iVar4 < param_5; iVar4 = iVar4 + 1) {
      resident_text_put_80027c24(0x20,param_1);
    }
  }
  if (iVar3 < param_5) {
    iVar3 = param_5;
  }
  return iVar3;
}



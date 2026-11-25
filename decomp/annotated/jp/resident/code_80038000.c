/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 80038054 */
/* upstream candidate. body: *(uint *)(iGp000002ec + 0x1038) = (uint)(byte)(&DAT_800b0da0)[param_2 + param_1 * 4]; return; */


void resident_set_next_4152_80038054(int param_1,int param_2)

{
  *(uint *)(iGp000002ec + 0x1038) = (uint)(byte)(&DAT_800b0da0)[param_2 + param_1 * 4];
  return;
}



/* 80038078 */
/* upstream candidate. body: *(undefined *)(iGp000002ec + 0x3a8) = (&DAT_800b0e94)[param_2 + param_1 * 2]; return; */


void resident_set_next_936_80038078(int param_1,int param_2)

{
  *(undefined *)(iGp000002ec + 0x3a8) = (&DAT_800b0e94)[param_2 + param_1 * 2];
  return;
}



/* 8003809c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_ai_update_8003809c(void)

{
  _DAT_800c6ecc = _DAT_800c6ecc & 0xfffffffe;
  resident_ai_deaths_80046600();
  resident_ai_routes_80046854();
  resident_ai_goals_800469ec();
  resident_ai_behaviours_80046dfc();
  resident_ai_states_8004701c();
  resident_ai_engine_sounds_8004833c();
  resident_radio_message_update_80049438();
  return;
}



/* 80038100 */
/* upstream candidate. loop */


void resident_ai_flags_update_80038100(void)

{
  uint uVar1;
  uint uVar2;
  uint *puVar3;
  uint *puVar4;
  int iVar5;
  undefined *puVar6;
  uint **ppuVar7;
  int iVar8;
  int iVar9;
  
  iVar9 = 2;
  puVar6 = &DAT_800c6d88;
  iVar5 = 8;
  puVar4 = (uint *)&DAT_800c6fd8;
  iVar8 = iGp0000034c + 0x170;
  ppuVar7 = (uint **)(iGp000002e8 + 8);
  do {
    puVar3 = *ppuVar7;
    uVar1 = *puVar3;
    *puVar3 = uVar1 & 0xffff7fff;
    if ((~(uVar1 & 0xffff7fff) & 0x4000) == 0) {
      uVar1 = *puVar4;
      uVar2 = uVar1 & 0xfffbffff;
      *puVar4 = uVar2;
      if (((9999 < *(short *)((int)puVar3 + 0x4e)) && ((uVar1 & 0x800000) != 0)) &&
         ((*puVar3 & 0x80) != 0)) {
        *puVar4 = uVar2 | 0x40000;
      }
      uVar1 = *puVar4;
      if ((uVar1 & 0x400000) == 0) {
        if ((uVar1 & 1) == 0) {
          uVar1 = uVar1 & 2;
        }
        else {
          if ((((uVar1 & 0x10) != 0) || ((**(uint **)(&DAT_800c6ed0 + iVar5) & 0x80) != 0)) ||
             ((*(short *)(*(int *)(iVar5 + iGp000002e8) + 0x4e) < 1 ||
              (*(char *)(iVar8 + 0x60) == '\0')))) {
            *puVar3 = *puVar3 | 0x8000;
          }
          if (((byte)puVar6[2] != 0xff) &&
             ((**(uint **)((uint)(byte)puVar6[2] * 4 + iGp000002e8) & 0x40) != 0)) {
            *puVar3 = *puVar3 | 0x8000;
          }
          if ((byte)puVar6[3] == 0xff) goto LAB_800382ac;
          uVar1 = **(uint **)((uint)(byte)puVar6[3] * 4 + iGp000002e8) & 0x40;
        }
        if (uVar1 != 0) {
          *puVar3 = *puVar3 | 0x8000;
        }
      }
    }
LAB_800382ac:
    puVar6 = puVar6 + 4;
    iVar5 = iVar5 + 4;
    iVar8 = iVar8 + 0xb8;
    puVar4 = puVar4 + 1;
    iVar9 = iVar9 + 1;
    ppuVar7 = ppuVar7 + 1;
    if (0x1f < iVar9) {
      return;
    }
  } while( true );
}



/* 800382d4 */
/* upstream candidate. body: *(uint *)(&DAT_800c6fd0 + param_1 * 4) = *(uint *)(&DAT_800c6fd0 + param_1 * 4) & 0xffef8ffe | 2; return; */


void resident_ai_slot_dead_800382d4(int param_1)

{
  *(uint *)(&DAT_800c6fd0 + param_1 * 4) = *(uint *)(&DAT_800c6fd0 + param_1 * 4) & 0xffef8ffe | 2;
  return;
}



/* 80038320 */
/* upstream candidate. Purpose unresolved */


void resident_entity_destroy_80038320(int param_1)

{
  uint *puVar1;
  uint *puVar2;
  
  puVar2 = *(uint **)(param_1 * 4 + iGp000002e8);
  *puVar2 = *puVar2 & 0xffff79ff;
  puVar1 = (uint *)(&DAT_800c6fd0 + param_1 * 4);
  *puVar1 = *puVar1 & 0xff000000;
  *puVar2 = *puVar2 & 0xfffeffff;
  *puVar1 = *puVar1 | 4;
  *(undefined *)(param_1 + -0x7ff38f30) = 0x96;
  return;
}



/* 800383ac */
/* upstream candidate. loop */


void resident_ai_move_800383ac(void)

{
  uint uVar1;
  short sVar2;
  uint **ppuVar3;
  uint *puVar4;
  uint *puVar5;
  int iVar6;
  int iVar7;
  
  iVar6 = 2;
  do {
    puVar5 = *(uint **)(iVar6 * 4 + iGp000002e8);
    if ((~*puVar5 & 0xc000) == 0) {
      if ((puVar5[0x15] & 0x800000) != 0) {
        resident_attitude_integrate_80030f64(puVar5 + 6,puVar5 + 0xc);
      }
      if ((puVar5[0x15] & 0x400000) != 0) {
        resident_rotate_by_angles_80030ef8(puVar5 + 8,puVar5 + 0xc,puVar5 + 0xe);
      }
      if ((puVar5[0x15] & 0x200000) != 0) {
        resident_rotate_by_angles_80030ef8(puVar5 + 8,puVar5 + 6,puVar5 + 0xe);
      }
      uVar1 = puVar5[0x15];
      if ((int)uVar1 < 0) {
        puVar5[2] = puVar5[2] + puVar5[0xe];
        puVar5[3] = puVar5[3] + puVar5[0xf];
        puVar5[4] = puVar5[4] + puVar5[0x10];
        uVar1 = puVar5[0x15];
      }
      puVar5[0x15] = uVar1 & 0xff000000;
    }
    iVar6 = iVar6 + 1;
  } while (iVar6 < 0x20);
  if (*(int *)(iGp000002e0 + 4) == 4) {
    resident_ai_weapons_80047a54();
  }
  iVar6 = (int)*(short *)(iGp000002ec + 0x38c);
  if (((iVar6 == 0x20) || (iVar6 == 0x2f)) || (iVar6 == 0x35)) {
    iVar7 = 2;
    ppuVar3 = (uint **)(iGp000002e8 + 8);
    do {
      puVar5 = *ppuVar3;
      if ((~*puVar5 & 0xc000) == 0) {
        if ((int)puVar5[3] < -0xb54000) {
          puVar5[3] = 0xff4ac000;
        }
        if (-0x64000 < (int)puVar5[3]) {
          puVar5[3] = 0xfff9c000;
        }
      }
      iVar7 = iVar7 + 1;
      ppuVar3 = ppuVar3 + 1;
    } while (iVar7 < 0x20);
  }
  if (iVar6 == 6) {
    iVar7 = 2;
    do {
      puVar5 = *(uint **)(iVar7 * 4 + iGp000002e8);
      if ((~*puVar5 & 0xc000) == 0) {
        resident_water_wake_80082e80(puVar5 + 2,puVar5 + 0xe,-*(int *)(iGp0000033c + 4));
      }
      iVar7 = iVar7 + 1;
    } while (iVar7 < 0x20);
  }
  if ((((iVar6 == 0x11) || (iVar6 == 0x1f)) || ((iVar6 == 0x26 || (iVar6 == 0x2e)))) &&
     (2 < *(byte *)(puGp00000340 + 0xf))) {
    iVar7 = 2;
    puVar5 = (uint *)&DAT_800c6fd8;
    do {
      puVar4 = *(uint **)(iVar7 * 4 + iGp000002e8);
      if ((((~*puVar4 & 0xc000) == 0) && (*(short *)(puVar4 + 0x12) == 0x2d)) &&
         ((*puVar5 & 0x200000) != 0)) {
        resident_smoke_80081c30(puVar4 + 2,puVar4 + 0xe,*(int *)(iGp000002e0 + 0xc) + iVar7,3);
        break;
      }
      iVar7 = iVar7 + 1;
      puVar5 = puVar5 + 1;
    } while (iVar7 < 0x20);
  }
  if (((((iVar6 - 0x1fU < 3) || (iVar6 == 0x26)) || (iVar6 == 0x2e)) ||
      ((iVar6 == 0x2f || (iVar6 == 0x30)))) || (iVar6 == 0x35)) {
    iVar7 = 2;
    do {
      puVar5 = *(uint **)(iVar7 * 4 + iGp000002e8);
      if ((~*puVar5 & 0xc000) == 0) {
        sVar2 = *(short *)(puVar5 + 0x12);
        if (sVar2 == 0x1a) {
          if (((((iVar6 == 0x21) || (iVar6 == 0x30)) || (iVar6 == 0x35)) &&
              ((*(short *)((int)puVar5 + 0x4e) < 0xc9 && (0 < *(short *)((int)puVar5 + 0x4e))))) ||
             ((iVar6 == 0x26 && (*(int *)(iGp000002e0 + 8) == 1)))) {
            resident_smoke_80081c30(puVar5 + 2,puVar5 + 0xe,*(int *)(iGp000002e0 + 0xc) + iVar7,2);
LAB_8003881c:
            *(byte *)((int)puVar5 + 5) = *(byte *)((int)puVar5 + 5) & 0xf7;
          }
          else if (((((~*puGp00000340 & 2) != 0) &&
                    ((iVar6 != 0x26 || (*(int *)(iGp000002e0 + 8) < 1)))) &&
                   ((iVar6 != 0x30 || (*(int *)(iGp000002e0 + 8) < 2)))) &&
                  ((*(byte *)((int)puVar5 + 5) & 8) != 0)) {
            resident_puff_spawn_recorded_800829bc(puVar5 + 2,puVar5 + 0xe,2);
            goto LAB_8003881c;
          }
          sVar2 = *(short *)(puVar5 + 0x12);
        }
        if (((sVar2 == 0x1b) && (((iVar6 == 0x21 || (iVar6 == 0x2e)) || (iVar6 == 0x35)))) &&
           ((*(short *)((int)puVar5 + 0x4e) < 0xc9 && (0 < *(short *)((int)puVar5 + 0x4e))))) {
          resident_smoke_80081c30(puVar5 + 2,puVar5 + 0xe,*(int *)(iGp000002e0 + 0xc) + iVar7,2);
          *(byte *)((int)puVar5 + 5) = *(byte *)((int)puVar5 + 5) & 0xf7;
        }
      }
      iVar7 = iVar7 + 1;
    } while (iVar7 < 0x20);
  }
  if ((iVar6 == 0x22) || (iVar6 == 0x36)) {
    iVar7 = 2;
    do {
      puVar5 = *(uint **)(iVar7 * 4 + iGp000002e8);
      if ((((~*puVar5 & 0xc000) == 0) && (*(short *)(puVar5 + 0x12) == 0x19)) &&
         ((*(byte *)((int)puVar5 + 5) & 8) != 0)) {
        resident_puff_spawn_recorded_800829bc(puVar5 + 2,puVar5 + 0xe,3);
        *(byte *)((int)puVar5 + 5) = *(byte *)((int)puVar5 + 5) & 0xf7;
      }
      iVar7 = iVar7 + 1;
    } while (iVar7 < 0x20);
  }
  if (iVar6 == 0x1b) {
    iVar7 = 2;
    puVar5 = (uint *)&DAT_800c6fd8;
    do {
      puVar4 = *(uint **)(iVar7 * 4 + iGp000002e8);
      if ((((~*puVar4 & 0xc000) == 0) && ((~*puVar5 & 1) == 0)) &&
         ((*(short *)(puVar4 + 0x12) == 0x27 && ((*puVar5 & 0x200000) != 0)))) {
        resident_spark_shower_80082d38(puVar4 + 2,puVar4 + 0xe);
      }
      iVar7 = iVar7 + 1;
      puVar5 = puVar5 + 1;
    } while (iVar7 < 0x20);
  }
  iVar7 = 2;
  if (iVar6 == 0x3a) {
    do {
      puVar5 = *(uint **)(iVar7 * 4 + iGp000002e8);
      if ((~*puVar5 & 0xc000) == 0) {
        resident_puff_spawn_recorded_800829bc(puVar5 + 2,puVar5 + 0xe,4);
      }
      iVar7 = iVar7 + 1;
    } while (iVar7 < 0x20);
  }
  return;
}



/* 80038a3c */
/* upstream candidate. Purpose unresolved */


void resident_sim_step3_80038a3c(void)

{
  resident_ai_flags_update_80038100();
  resident_ai_update_8003809c();
  resident_ai_move_800383ac();
  return;
}



/* 80038a6c */
/* upstream candidate. Purpose unresolved */


void resident_air_units_init_80038a6c(void)

{
  undefined4 *puVar1;
  
  resident_air_units_setup_8004d84c();
  puVar1 = (undefined4 *)*puGp000002e8;
  *(undefined *)(puVar1 + 1) = 0;
  *puVar1 = 0x1c240;
  puVar1[2] = 0;
  puVar1[3] = 0xffb50000;
  puVar1[4] = 0;
  *(undefined2 *)(puVar1 + 6) = 0;
  *(undefined2 *)((int)puVar1 + 0x1a) = 0;
  *(undefined2 *)(puVar1 + 7) = 0;
  *(undefined4 *)puGp000002e8[1] = 1;
  return;
}



/* 80038ad4 */
/* upstream candidate. body: FUN_8004e3a8(); return; */


/* Possible op_vnew.obj/__builtin_vec_new
   Possible op_vdel.obj/__builtin_vec_delete */

void resident_ground_units_init_all_80038ad4(void)

{
  resident_ground_units_setup_8004e3a8();
  return;
}



/* 80038af4 */
/* upstream candidate. Purpose unresolved */


void resident_view_attach_player_80038af4(uint *param_1)

{
  int iVar1;
  
  *param_1 = *param_1 | 0x100;
  iVar1 = *piGp000002e8;
  param_1[0xe] = 0;
  param_1[0xf] = 0;
  param_1[0x10] = 0;
  *(undefined2 *)(param_1 + 0x12) = 0;
  *(undefined2 *)((int)param_1 + 0x4a) = 0;
  *(undefined2 *)(param_1 + 0x13) = 0;
  param_1[0xd] = iVar1 + 8;
  return;
}



/* 80038b2c */
/* upstream candidate. invokes rand */


void resident_world_setup_80038b2c(void)

{
  int iVar1;
  
  piGp000003dc = *(int **)(iGp000002e0 + 0x260);
  if (*piGp000003dc == 3) {
    iVar1 = rand();
    piGp000003dc = (int *)((int)piGp000003dc + piGp000003dc[iVar1 % 3 + 1]);
  }
  resident_units_parse_8004d1ac();
  resident_scripts_parse_80053e08();
  resident_mission_state_init_80053bac();
  resident_kcd_voice_reset_8002cbcc();
  resident_radio_setup_80056198();
  resident_message_reset_8004ce9c();
  resident_mission_status_clear_8005b648();
  resident_flight_log_init_8004856c();
  resident_air_units_init_80038a6c();
  resident_ground_units_init_all_80038ad4();
  resident_pairs_reset_80045ff0();
  resident_view_attach_player_80038af4(*(undefined4 *)(iGp000002e0 + 0x28));
  resident_lock_target_reset_80048bdc();
  resident_lock_reset_80051824();
  return;
}



/* 80038b30 */
/* unresolved. invokes rand */


void resident_entry_80038b30(void)

{
  int in_v0;
  int iVar1;
  
  piGp000003dc = *(int **)(in_v0 + 0x260);
  if (*piGp000003dc == 3) {
    iVar1 = rand();
    piGp000003dc = (int *)((int)piGp000003dc + piGp000003dc[iVar1 % 3 + 1]);
  }
  resident_units_parse_8004d1ac();
  resident_scripts_parse_80053e08();
  resident_mission_state_init_80053bac();
  resident_kcd_voice_reset_8002cbcc();
  resident_radio_setup_80056198();
  resident_message_reset_8004ce9c();
  resident_mission_status_clear_8005b648();
  resident_flight_log_init_8004856c();
  resident_air_units_init_80038a6c();
  resident_ground_units_init_all_80038ad4();
  resident_pairs_reset_80045ff0();
  resident_view_attach_player_80038af4(*(undefined4 *)(iGp000002e0 + 0x28));
  resident_lock_target_reset_80048bdc();
  resident_lock_reset_80051824();
  return;
}



/* 80038c28 */
/* upstream candidate. Purpose unresolved */


void resident_intro_setup_80038c28(void)

{
  resident_mission_timer_setup_80053da0();
  resident_air_phase_units_8004db40();
  resident_ground_phase_units_8004e620();
  resident_alert_channels_init_80030464();
  *puGp000002ec = *puGp000002ec | 0x10000000;
  return;
}



/* 80038c78 */
/* upstream candidate. loop */


void resident_phase16_setup_80038c78(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = 0;
  iVar4 = 0x18c;
  *puGp000002ec = *puGp000002ec | 0x10000000;
  resident_weapons_reset_8006c530();
  uGp000003e8 = resident_mem_peek_80027478(0);
  iGp000003e4 = resident_mem_alloc_80027410(0x98c);
  resident_word_copy_8002759c(iGp000003e4,*(undefined4 *)(iGp000002e0 + 0x28),99);
  do {
    iVar1 = iVar3 * 4;
    iVar3 = iVar3 + 1;
    iVar2 = iGp000003e4 + iVar4;
    iVar4 = iVar4 + 0x20;
    resident_word_copy_8002759c(iVar2,*(undefined4 *)(iVar1 + iGp000002e8),8);
  } while (iVar3 < 0x40);
  return;
}



/* 80038c7c */
/* unresolved. loop */


void resident_entry_80038c7c(uint *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = 0;
  iVar4 = 0x18c;
  *param_1 = *param_1 | 0x10000000;
  resident_weapons_reset_8006c530();
  uGp000003e8 = resident_mem_peek_80027478(0);
  iGp000003e4 = resident_mem_alloc_80027410(0x98c);
  resident_word_copy_8002759c(iGp000003e4,*(undefined4 *)(iGp000002e0 + 0x28),99);
  do {
    iVar1 = iVar3 * 4;
    iVar3 = iVar3 + 1;
    iVar2 = iGp000003e4 + iVar4;
    iVar4 = iVar4 + 0x20;
    resident_word_copy_8002759c(iVar2,*(undefined4 *)(iVar1 + iGp000002e8),8);
  } while (iVar3 < 0x40);
  return;
}



/* 80038d1c */
/* upstream candidate. loop */


void resident_scene_restore_80038d1c(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 local_30 [8];
  
  iVar4 = *(int *)(iGp000002e0 + 0x28);
  resident_word_copy_8002759c(iVar4,iGp000003e4,99);
  resident_view_fog_800777b0(iVar4,(int)*(short *)(iVar4 + 0x28),(int)*(short *)(iVar4 + 0x2a),
               (int)*(short *)(iVar4 + 0x24),*(undefined4 *)(iGp000002e0 + 0x288));
  iVar4 = 0;
  if (param_1 == 0) {
    iVar5 = 0x18c;
    do {
      iVar1 = iVar4 * 4;
      iVar4 = iVar4 + 1;
      iVar3 = iGp000003e4 + iVar5;
      iVar5 = iVar5 + 0x20;
      resident_word_copy_8002759c(*(undefined4 *)(iVar1 + iGp000002e8),iVar3,8);
    } while (iVar4 < 0x40);
  }
  else {
    iVar5 = 0x18c;
    do {
      resident_word_copy_8002759c(local_30,iGp000003e4 + iVar5,8);
      puVar2 = *(undefined4 **)(iVar4 * 4 + iGp000002e8);
      *puVar2 = local_30[0];
      if (iVar4 == 0) {
        resident_player_place_80072780(puVar2 + 2);
      }
      iVar4 = iVar4 + 1;
      iVar5 = iVar5 + 0x20;
    } while (iVar4 < 0x40);
  }
  resident_heap_set_80027538(uGp000003e8);
  resident_effects_reset_800849ec();
  *puGp000002ec = *puGp000002ec & 0xefffffff;
  resident_weapons_reset_8006c530();
  resident_mission_end_80037e50();
  return;
}



/* 80038e48 */
/* upstream candidate. body: *(undefined4 *)(_DAT_800bd080 + 0x1548) = 0; return; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_scene_weapons_clear_80038e48(void)

{
  *(undefined4 *)(_DAT_800bd080 + 0x1548) = 0;
  return;
}



/* 80038e58 */
/* upstream candidate. loop */


void resident_scene_entities_hide_80038e58(void)

{
  uint **ppuVar1;
  int iVar2;
  
  iVar2 = 0;
  ppuVar1 = ppuGp000002e8;
  do {
    iVar2 = iVar2 + 1;
    **ppuVar1 = **ppuVar1 & 0xfffeffff;
    ppuVar1 = ppuVar1 + 1;
  } while (iVar2 < 0x40);
  return;
}



/* 80038e98 */
/* upstream candidate. Purpose unresolved */


int resident_scene_rec_view_80038e98(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(iGp000002e0 + 0x28);
  *(undefined2 *)(iVar1 + 0x14) = *(undefined2 *)(param_1 + 4);
  *(undefined2 *)(iVar1 + 0x16) = *(undefined2 *)(param_1 + 6);
  *(undefined2 *)(iVar1 + 0x18) = *(undefined2 *)(param_1 + 8);
  *(int *)(iVar1 + 4) = *(int *)(param_1 + 0xc) << 0xc;
  *(int *)(iVar1 + 8) = *(int *)(param_1 + 0x10) << 0xc;
  *(int *)(iVar1 + 0xc) = *(int *)(param_1 + 0x14) << 0xc;
  return param_1 + 0x18;
}



/* 80038f00 */
/* upstream candidate. Purpose unresolved */


uint * resident_scene_rec_camera_80038f00(uint *param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  undefined4 uVar8;
  int iVar9;
  int iVar10;
  
  iVar10 = *(int *)(iGp000002e0 + 0x28);
  iVar1 = (int)*(short *)((int)param_1 + 2);
  iVar9 = (int)*(short *)(iVar10 + 0x24);
  iVar5 = (int)*(short *)(iVar10 + 0x28);
  iVar7 = (int)*(short *)(iVar10 + 0x2a);
  iVar3 = 0;
  if ((iVar1 != 0) && (iVar9 != iVar1)) {
    iVar3 = 1;
    iVar9 = iVar1;
  }
  iVar1 = (int)*(short *)(param_1 + 1);
  if ((iVar1 != 0) && (iVar5 != iVar1)) {
    iVar3 = 2;
    iVar5 = iVar1;
  }
  iVar1 = (int)*(short *)((int)param_1 + 6);
  if ((iVar1 != 0) && (iVar7 != iVar1)) {
    iVar3 = 2;
    iVar7 = iVar1;
  }
  if (iVar3 == 1) {
    resident_view_projection_80077768(iVar10,iVar9);
  }
  else if (iVar3 == 2) {
    resident_view_fog_800777b0(iVar10,iVar5,iVar7,iVar9,*(undefined4 *)(iGp000002e0 + 0x288));
  }
  uVar4 = *param_1 >> 8 & 3;
  uVar8 = *puGp000002e8;
  uVar6 = 0x2000;
  if (uVar4 != 0) {
    uVar8 = *(undefined4 *)((*param_1 >> 8 & 0xfc) + (int)puGp000002e8);
    uVar2 = 1;
    if ((uVar4 == 1) || (uVar2 = 2, uVar4 == 2)) {
      uVar6 = uVar2;
    }
  }
  resident_view_set_800793c4(iVar10,uVar6,uVar8);
  return param_1 + 2;
}



/* 80039028 */
/* unresolved. Purpose unresolved */


uint * resident_entry_80039028(uint *param_1)

{
  byte bVar1;
  uint *puVar2;
  
  puVar2 = *(uint **)((*param_1 >> 6 & 0xfc) + iGp000002e8);
  *puVar2 = *puVar2 | 0x14000;
  *(undefined2 *)(puVar2 + 6) = *(undefined2 *)(param_1 + 1);
  *(undefined2 *)((int)puVar2 + 0x1a) = *(undefined2 *)((int)param_1 + 6);
  *(undefined2 *)(puVar2 + 7) = *(undefined2 *)(param_1 + 2);
  puVar2[2] = param_1[3] << 0xc;
  puVar2[3] = param_1[4] << 0xc;
  puVar2[4] = param_1[5] << 0xc;
  if ((*param_1 >> 0xe & 1) == 0) {
    bVar1 = *(byte *)((int)puVar2 + 5) & 0xf7;
  }
  else {
    bVar1 = *(byte *)((int)puVar2 + 5) | 8;
  }
  *(byte *)((int)puVar2 + 5) = bVar1;
  return param_1 + 6;
}



/* 800390e4 */
/* unresolved. Purpose unresolved */


uint * resident_entry_800390e4(uint *param_1)

{
  uint *puVar1;
  
  puVar1 = *(uint **)((*param_1 >> 6 & 0xfc) + iGp000002e8);
  *puVar1 = *puVar1 | 0x14000;
  *(undefined2 *)(puVar1 + 6) = *(undefined2 *)(param_1 + 1);
  *(undefined2 *)((int)puVar1 + 0x1a) = *(undefined2 *)((int)param_1 + 6);
  *(undefined2 *)(puVar1 + 7) = *(undefined2 *)(param_1 + 2);
  puVar1[2] = param_1[3] << 0xc;
  puVar1[3] = param_1[4] << 0xc;
  puVar1[4] = param_1[5] << 0xc;
  return param_1 + 6;
}



/* 8003916c */
/* upstream candidate. Purpose unresolved */


uint * resident_scene_rec_missile_8003916c(uint *param_1)

{
  uint uVar1;
  int local_20;
  int local_1c;
  int local_18;
  undefined2 local_10;
  undefined2 local_e;
  undefined2 local_c;
  
  local_20 = param_1[3] << 0xc;
  local_1c = param_1[4] << 0xc;
  local_18 = param_1[5] << 0xc;
  local_10 = *(undefined2 *)(param_1 + 1);
  local_e = *(undefined2 *)((int)param_1 + 6);
  local_c = *(undefined2 *)(param_1 + 2);
  uVar1 = *param_1;
  if ((uVar1 >> 8 & 7) == 0) {
    if ((uVar1 >> 0x15 & 1) == 0) {
      resident_missile_replay_hide_8006c740(uVar1 >> 0xb & 0x1f,0x1801);
    }
    else {
      resident_missile_replay_show_8006c6b8(uVar1 >> 0xb & 0x1f,0x1801,&local_20);
    }
  }
  return param_1 + 6;
}



/* 80039230 */
/* upstream candidate. switch dispatch */


uint * resident_scene_rec_effect_80039230(uint *param_1)

{
  uint uVar1;
  
  uVar1 = *param_1 >> 8 & 0x1f;
  switch(uVar1) {
  case 0:
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
    resident_emit_transient_particle_8009351c(param_1);
    break;
  case 8:
  case 9:
    resident_emit_billboard_80093484(param_1,uVar1 - 8);
    break;
  case 10:
    resident_emit_seeded_cloud_800935ac(param_1,(int)*(short *)(param_1 + 2),0);
    break;
  case 0xb:
    resident_emit_seeded_cloud_800935ac(param_1,(int)*(short *)(param_1 + 2),1);
    break;
  case 0xc:
    resident_emit_seeded_cloud_800935ac(param_1,(int)*(short *)(param_1 + 2),2);
    break;
  case 0xd:
  case 0x11:
    resident_emit_hot_puff_80092b80(param_1);
    break;
  case 0xe:
  case 0x12:
  case 0x13:
    resident_emit_fire_smoke_80092d90(param_1);
    break;
  case 0xf:
    resident_emit_rising_smoke_80093040(param_1);
    break;
  case 0x14:
    resident_emit_trailing_smoke_8009319c(param_1);
    break;
  case 0x15:
    resident_emit_travelling_debris_80093324(param_1,0);
    break;
  case 0x16:
    resident_emit_travelling_debris_80093324(param_1,1);
    break;
  case 0x17:
    resident_emit_travelling_debris_80093324(param_1,2);
    break;
  case 0x1f:
    resident_emit_debris_burst_800937d8(param_1,4);
  }
  return param_1 + 6;
}



/* 80039380 */
/* unresolved. body: return param_1 + 4; */


int resident_entry_80039380(int param_1)

{
  return param_1 + 4;
}



/* 80039388 */
/* upstream candidate. body: FUN_80093944(); return param_1 + 0x20; */


int resident_scene_rec_segment_80039388(int param_1)

{
  resident_emit_short_segment_80093944();
  return param_1 + 0x20;
}



/* 800393b0 */
/* unresolved. body: return param_1 + 4; */


int resident_entry_800393b0(int param_1)

{
  return param_1 + 4;
}



/* 800393b8 */
/* upstream candidate. loop / visible returns param_1 */


uint * resident_scene_records_run_800393b8(uint *param_1)

{
  uint uVar1;
  
  uVar1 = *param_1;
  while ((uVar1 & 0x7f) != 0) {
    param_1 = (uint *)(*(code *)(&PTR_FUN_800b0f10)[uVar1 & 0x7f])();
    uVar1 = *param_1;
  }
  return param_1;
}



/* 80039420 */
/* upstream candidate. body: uGp00000404 = 1; return; */


void resident_scene_stream_loaded_80039420(void)

{
  uGp00000404 = 1;
  return;
}



/* 80039430 */
/* upstream candidate. switch dispatch */


void resident_scene_begin_80039430(void)

{
  undefined4 uVar1;
  
  uGp000003ec = 0x80201000;
  iGp000003f4 = **(int **)((uint)(byte)(&DAT_800b0ff4)[puGp000002ec[0x40e]] * 4 + puGp000002e0[0x9b]
                          ) + -1;
  uGp000003fc = 0;
  uGp00000400 = (undefined2)iGp000003f4;
  resident_view_fixed_800798ec();
  *puGp000002e0 = *puGp000002e0 | 1;
  *puGp000002ec = *puGp000002ec | 0x10000000;
  resident_cd_reset_8002c6a8(0,0);
  uVar1 = resident_mem_alloc_80027410(0x48c0);
  uGp00000404 = 0;
  resident_kcd_request_video_8002c928((int)*(short *)(&DAT_800b0f34 + puGp000002ec[0x40e] * 2),uVar1,0x48c0,0x3000,
               resident_scene_stream_loaded_80039420);
  resident_sound_scene_reset_800304f4();
  resident_effects_reset_800849ec();
  resident_trails_reset_8007da1c();
  resident_weapons_reset_8006c530();
  resident_radio_face_8002cc44(1,0,0);
  uGp000003f8 = 0;
  if (*(short *)(puGp000002ec + 0xeb) != 0) {
    switch(puGp000002ec[0x40e]) {
    case 5:
    case 0xf:
    case 0x13:
    case 0x15:
    case 0x25:
    case 0x27:
    case 0x28:
    case 0x2e:
    case 0x36:
    case 0x3c:
    case 0x48:
    case 0x4b:
    case 0x4c:
    case 0x54:
    case 0x58:
    case 0x59:
    case 0x5a:
    case 0x5c:
    case 0x5d:
      resident_request_exit_80032f18(0x40,puGp000002e0[2]);
      uGp000003f0 = 5;
      return;
    }
  }
  resident_request_exit_80032f18(0x20,puGp000002e0[2]);
  uGp000003f0 = 0;
  return;
}



/* 800395d4 */
/* upstream candidate. Purpose unresolved */


void resident_scene_end_800395d4(void)

{
  uint uVar1;
  undefined4 uVar2;
  
  resident_cd_reset_8002c6a8(0,0);
  iGp000003ec = *(int *)((uint)(byte)(&DAT_800b0ff4)[puGp000002ec[0x40e]] * 4 +
                        *(int *)(iGp000002e0 + 0x26c)) + 4;
  resident_scene_weapons_clear_80038e48();
  resident_scene_entities_hide_80038e58();
  resident_scene_records_run_800393b8(iGp000003ec);
  resident_radio_face_8002cc44(0xff,0,0);
  resident_sound_scene_stop_80030750();
  *puGp000002ec = *puGp000002ec & 0xefffffff;
  uVar1 = puGp000002ec[0x40e];
  if (uVar1 != 0x14) {
    if ((int)uVar1 < 0x15) {
      if ((uVar1 != 2) && (uVar2 = 0, uVar1 != 4)) goto LAB_800396d0;
    }
    else if (uVar1 != 0x44) {
      if ((int)uVar1 < 0x45) {
        uVar2 = 0;
        if (uVar1 != 0x1e) goto LAB_800396d0;
      }
      else {
        uVar2 = 0;
        if (uVar1 != 0x55) goto LAB_800396d0;
      }
    }
  }
  uVar2 = 1;
LAB_800396d0:
  resident_scene_restore_80038d1c(uVar2);
  return;
}



/* 800396e8 */
/* upstream candidate. Purpose unresolved */


void resident_scene_tick_800396e8(void)

{
  int iVar1;
  uint uVar2;
  
  if (*(int *)(iGp000002e0 + 4) == 0x10) {
    resident_scene_begin_80039430();
    resident_scene_fades_800399d4();
    sGp00000416 = 0;
    iGp00000418 = 0;
    return;
  }
  if (*(int *)(iGp000002e0 + 4) == 0x40) {
    resident_scene_fades_800399d4();
    resident_scene_end_800395d4();
    iGp000003f0 = 0;
    return;
  }
  if (uGp00000400 < 0x17) {
    resident_radio_face_8002cc44(0xff,0,0);
  }
  resident_scene_fades_800399d4();
  iVar1 = resident_stream_ring_mark_8002bca4();
  if (iGp000003f8 == 0) {
    if ((3 < iVar1) || (iGp00000404 == 1)) {
      if (iGp000003f0 != 0) {
        iGp000003f8 = 1;
        sGp00000416 = 0;
        iGp00000418 = 0;
        return;
      }
      iGp000003f0 = 1;
      iGp000003f8 = 1;
      sGp00000416 = 0;
      iGp00000418 = 0;
      return;
    }
    iGp00000418 = iGp00000418 + 1;
    if (iGp00000418 < 0x96) {
      return;
    }
LAB_80039900:
    iGp000003f0 = 5;
    resident_request_exit_80032f18(0x40,*(undefined4 *)(iGp000002e0 + 8));
  }
  else {
    if ((iVar1 < 2) && (iGp00000404 != 1)) {
      iGp000003f8 = 0;
      return;
    }
    if (sGp00000416 == 0) {
      iVar1 = resident_kcd_ring_get_8002b9ec(&iGp0000040c,&iGp00000410);
      if (iVar1 != 0) {
        iGp000003f8 = 0;
        if (iGp00000404 == 0) {
          iGp000003f8 = 0;
          return;
        }
        goto LAB_80039900;
      }
      uGp00000414 = (ushort)*(byte *)(iGp00000410 + 8);
    }
    puGp000003ec = (uint *)(iGp0000040c + sGp00000416 * 0x23c);
    uGp00000400 = *(short *)(iGp00000410 + 6) - sGp00000416;
    if (*(int *)(iGp000002ec + 0x1038) == 0x26) {
      resident_cinematic_fire_update_80093fc0((iGp000003f4 - (uint)uGp00000400) + 2);
    }
    else if (*(int *)(iGp000002ec + 0x1038) == 0x48) {
      resident_scenery_fire_trigger_80094380((iGp000003f4 - (uint)uGp00000400) + 2);
    }
    resident_scene_weapons_clear_80038e48();
    resident_scene_entities_hide_80038e58();
    uVar2 = *puGp000003ec;
    resident_transient_particles_clear_80092ab8();
    resident_scene_records_run_800393b8(puGp000003ec + 1);
    resident_sim_step8_800850d8();
    if ((*(int *)(iGp000002ec + 0x1038) != 0x4b) && (*(int *)(iGp000002ec + 0x1038) != 0x25)) {
      resident_sound_scene_80030528((int)puGp000003ec + (uVar2 & 0xfffffffc));
    }
    sGp00000416 = sGp00000416 + 1;
    if ((short)uGp00000414 <= sGp00000416) {
      resident_kcd_ring_free_8002bbe0(iGp00000410);
      sGp00000416 = 0;
    }
  }
  return;
}



/* 800396ec */
/* unresolved. Purpose unresolved */


void resident_entry_800396ec(void)

{
  int in_v0;
  int iVar1;
  uint uVar2;
  
  if (*(int *)(in_v0 + 4) == 0x10) {
    resident_scene_begin_80039430();
    resident_scene_fades_800399d4();
    sGp00000416 = 0;
    iGp00000418 = 0;
    return;
  }
  if (*(int *)(in_v0 + 4) == 0x40) {
    resident_scene_fades_800399d4();
    resident_scene_end_800395d4();
    iGp000003f0 = 0;
    return;
  }
  if (uGp00000400 < 0x17) {
    resident_radio_face_8002cc44(0xff,0,0);
  }
  resident_scene_fades_800399d4();
  iVar1 = resident_stream_ring_mark_8002bca4();
  if (iGp000003f8 == 0) {
    if ((3 < iVar1) || (iGp00000404 == 1)) {
      if (iGp000003f0 != 0) {
        iGp000003f8 = 1;
        sGp00000416 = 0;
        iGp00000418 = 0;
        return;
      }
      iGp000003f0 = 1;
      iGp000003f8 = 1;
      sGp00000416 = 0;
      iGp00000418 = 0;
      return;
    }
    iGp00000418 = iGp00000418 + 1;
    if (iGp00000418 < 0x96) {
      return;
    }
LAB_80039900:
    iGp000003f0 = 5;
    resident_request_exit_80032f18(0x40,*(undefined4 *)(iGp000002e0 + 8));
  }
  else {
    if ((iVar1 < 2) && (iGp00000404 != 1)) {
      iGp000003f8 = 0;
      return;
    }
    if (sGp00000416 == 0) {
      iVar1 = resident_kcd_ring_get_8002b9ec(&iGp0000040c,&iGp00000410);
      if (iVar1 != 0) {
        iGp000003f8 = 0;
        if (iGp00000404 == 0) {
          iGp000003f8 = 0;
          return;
        }
        goto LAB_80039900;
      }
      uGp00000414 = (ushort)*(byte *)(iGp00000410 + 8);
    }
    puGp000003ec = (uint *)(iGp0000040c + sGp00000416 * 0x23c);
    uGp00000400 = *(short *)(iGp00000410 + 6) - sGp00000416;
    if (*(int *)(iGp000002ec + 0x1038) == 0x26) {
      resident_cinematic_fire_update_80093fc0((iGp000003f4 - (uint)uGp00000400) + 2);
    }
    else if (*(int *)(iGp000002ec + 0x1038) == 0x48) {
      resident_scenery_fire_trigger_80094380((iGp000003f4 - (uint)uGp00000400) + 2);
    }
    resident_scene_weapons_clear_80038e48();
    resident_scene_entities_hide_80038e58();
    uVar2 = *puGp000003ec;
    resident_transient_particles_clear_80092ab8();
    resident_scene_records_run_800393b8(puGp000003ec + 1);
    resident_sim_step8_800850d8();
    if ((*(int *)(iGp000002ec + 0x1038) != 0x4b) && (*(int *)(iGp000002ec + 0x1038) != 0x25)) {
      resident_sound_scene_80030528((int)puGp000003ec + (uVar2 & 0xfffffffc));
    }
    sGp00000416 = sGp00000416 + 1;
    if ((short)uGp00000414 <= sGp00000416) {
      resident_kcd_ring_free_8002bbe0(iGp00000410);
      sGp00000416 = 0;
    }
  }
  return;
}



/* 800399d4 */
/* upstream candidate. switch dispatch / invokes trap */


void resident_scene_fades_800399d4(void)

{
  bool bVar1;
  undefined4 uVar2;
  int iVar3;
  bool bVar4;
  int iVar5;
  int iVar6;
  
  bVar4 = false;
  iVar6 = 0;
  iVar3 = iGp000003f4 - (uint)uGp00000400;
  iVar5 = iVar3 + 2;
  if ((*(uint *)(iGp000002ec + 300) & 0x40) != 0) {
    iGp000003fc = 1;
    if (iGp000003f0 == 1) {
      iGp000003f0 = 3;
    }
    else if ((1 < iGp000003f0) && (iGp000003f0 == 2)) {
      iGp000003f0 = 4;
      iGp0000009c = 0x1680;
      iGp000000a0 = 0x1800;
    }
  }
  if (iGp000003f0 - 1U < 3) {
    if (iGp000003f4 < 1) {
      iGp0000009c = 0;
      iGp000000a0 = 0;
    }
    else {
      iGp0000009c = (iVar3 + 1) * 0x80;
      iGp000000a0 = (iVar3 + 1) * 0x100;
    }
    if (iGp0000009c < 0) {
      iGp0000009c = 0;
    }
    if (iGp000000a0 < 0) {
      iGp000000a0 = 0;
    }
    if (0x17ff < iGp0000009c) {
      if (iGp000003f0 == 1) {
        iGp000003f0 = 2;
      }
      else if (iGp000003f0 == 3) {
        iGp000003f0 = 4;
        iGp0000009c = 0x1680;
        iGp000000a0 = 0x1800;
      }
    }
    if (uGp00000400 < 0x31) {
      iGp000003f0 = 4;
      iGp0000009c = 0x1680;
      iGp000000a0 = 0x1800;
    }
  }
  else if (iGp000003f0 == 4) {
    iGp0000009c = iGp0000009c + -0x80;
    if (iGp0000009c < 1) {
      iGp0000009c = 0;
      iGp000003f0 = 5;
      resident_request_exit_80032f18(0x40,*(undefined4 *)(iGp000002e0 + 8));
    }
    if ((iGp000003fc == 0) && (uGp00000400 < 0x19)) {
      iGp000000a0 = iGp000000a0 + -0x100;
    }
    if (iGp000000a0 < 1) {
      iGp000000a0 = 0;
    }
  }
  else if ((iGp000003f0 == 0) || (iGp000003f0 == 5)) {
    iGp0000009c = 0;
    iGp000000a0 = 0;
    iGp000000a4 = 0;
  }
  if (iGp000003f0 - 4U < 2) {
    switch(*(undefined4 *)(iGp000002ec + 0x1038)) {
    case 9:
    case 0xc:
    case 0x1a:
    case 0x1c:
    case 0x30:
    case 0x3a:
    case 0x3d:
    case 0x3e:
    case 0x40:
    case 0x42:
    case 0x43:
    case 0x5b:
      bVar4 = true;
      break;
    default:
      bVar4 = false;
    }
  }
  else if (((iGp000003f0 == 1) || (iGp000003f0 == 3)) || (iGp000003f0 == 0)) {
    bVar4 = *(int *)(iGp000002ec + 0x1038) == 0x2a;
  }
  uVar2 = resident_effect_masked_flash_80093bc4(*(undefined4 *)(iGp000002ec + 0xc),*(undefined4 *)(iGp000002e0 + 0x14),bVar4,
                       iGp0000009c);
  *(undefined4 *)(iGp000002e0 + 0x14) = uVar2;
  uVar2 = resident_effect_letterbox_800939d4(*(undefined4 *)(iGp000002e0 + 0x10),uVar2,iGp000000a0 + -0x800);
  *(undefined4 *)(iGp000002e0 + 0x14) = uVar2;
  bVar4 = false;
  bVar1 = false;
  switch(*(undefined4 *)(iGp000002ec + 0x1038)) {
  case 0x27:
    bVar1 = false;
    if ((iVar5 < 0x97) || (bVar1 = false, iGp000003f4 < iVar5)) break;
    bVar4 = false;
    bVar1 = true;
    iVar3 = iGp000003f4 + -0x96;
    goto LAB_80039e54;
  case 0x28:
  case 0x5a:
    if (iVar3 + 1U < 0x5a) {
      bVar4 = false;
      bVar1 = true;
      iVar6 = 0x1000 - (iGp000000a4 * 0x1000) / 0x5a;
    }
    break;
  case 0x2a:
    bVar4 = iVar3 + 1U < 0x70;
    if (bVar4) {
      *(uint *)(iGp0000041c + 0x5c8) = *(uint *)(iGp0000041c + 0x5c8) | 1;
      iVar6 = 0xa00 - (iGp000000a4 * 0xa00) / 0x72;
    }
    bVar1 = false;
    if (iVar3 - 0x6fU < 0x10) {
      bVar1 = true;
      iVar6 = 0x400;
      *(uint *)(iGp0000041c + 0x5c8) = *(uint *)(iGp0000041c + 0x5c8) | 1;
    }
    break;
  case 0x34:
    bVar1 = false;
    if ((iVar5 < 0x97) || (bVar1 = false, iGp000003f4 < iVar5)) break;
    bVar4 = false;
    bVar1 = true;
    iVar3 = iGp000003f4 + -0x96;
    goto LAB_80039e54;
  case 0x35:
    if (iVar3 + 1U < 0x5a) {
      bVar4 = false;
      bVar1 = true;
      iVar6 = 0x1000 - (iGp000000a4 * 0x1000) / 0x5a;
    }
    break;
  case 0x3a:
    bVar1 = false;
    if ((iVar5 < 0x1ff) || (bVar1 = false, iGp000003f4 < iVar5)) break;
    bVar4 = true;
    bVar1 = false;
    iVar3 = iGp000003f4 + -0x1fe;
    goto LAB_80039e54;
  case 0x59:
    bVar1 = false;
    if ((iVar5 < 0x23b) || (bVar1 = false, iGp000003f4 < iVar5)) break;
    bVar4 = false;
    bVar1 = true;
    iVar3 = iGp000003f4 + -0x23a;
LAB_80039e54:
    iVar6 = (iGp000000a4 << 0xc) / iVar3;
    if (iVar3 == 0) {
      trap(0x1c00);
    }
    if ((iVar3 == -1) && (iGp000000a4 << 0xc == -0x80000000)) {
      trap(0x1800);
    }
    break;
  case 0x5b:
    bVar1 = false;
    if ((0x14a < iVar5) && (bVar1 = false, iVar5 <= iGp000003f4)) {
      iVar3 = iGp000003f4 + -0x14a;
      iVar6 = (iGp000000a4 << 0xb) / iVar3;
      if (iVar3 == 0) {
        trap(0x1c00);
      }
      if ((iVar3 == -1) && (iGp000000a4 << 0xb == -0x80000000)) {
        trap(0x1800);
      }
      bVar4 = true;
      bVar1 = false;
    }
  }
  if (bVar1) {
    uVar2 = resident_noise_overlay_80084474(*(int *)(iGp000002e0 + 0x10) + 8,*(undefined4 *)(iGp000002e0 + 0x14),iVar6)
    ;
    *(undefined4 *)(iGp000002e0 + 0x14) = uVar2;
    iGp000000a4 = iGp000000a4 + 1;
    *(uint *)(iGp0000041c + 0x5c8) = *(uint *)(iGp0000041c + 0x5c8) | 1;
  }
  if (bVar4) {
    uVar2 = resident_fade_overlay_8008fc9c(*(undefined4 *)(iGp000002e0 + 0x10),*(undefined4 *)(iGp000002e0 + 0x14),
                         iVar6);
    iGp000000a4 = iGp000000a4 + 1;
    *(undefined4 *)(iGp000002e0 + 0x14) = uVar2;
  }
  return;
}



/* 800399e0 */
/* unresolved. switch dispatch / invokes trap */


void resident_entry_800399e0(int param_1)

{
  bool bVar1;
  int in_v0;
  undefined4 uVar2;
  int in_v1;
  bool bVar3;
  int iVar4;
  int iVar5;
  
  bVar3 = false;
  iVar5 = 0;
  param_1 = in_v1 - param_1;
  iVar4 = param_1 + 2;
  if ((*(uint *)(in_v0 + 300) & 0x40) != 0) {
    iGp000003fc = 1;
    if (iGp000003f0 == 1) {
      iGp000003f0 = 3;
    }
    else if ((1 < iGp000003f0) && (iGp000003f0 == 2)) {
      iGp000003f0 = 4;
      iGp0000009c = 0x1680;
      iGp000000a0 = 0x1800;
    }
  }
  if (iGp000003f0 - 1U < 3) {
    if (iGp000003f4 < 1) {
      iGp0000009c = 0;
      iGp000000a0 = 0;
    }
    else {
      iGp0000009c = (param_1 + 1) * 0x80;
      iGp000000a0 = (param_1 + 1) * 0x100;
    }
    if (iGp0000009c < 0) {
      iGp0000009c = 0;
    }
    if (iGp000000a0 < 0) {
      iGp000000a0 = 0;
    }
    if (0x17ff < iGp0000009c) {
      if (iGp000003f0 == 1) {
        iGp000003f0 = 2;
      }
      else if (iGp000003f0 == 3) {
        iGp000003f0 = 4;
        iGp0000009c = 0x1680;
        iGp000000a0 = 0x1800;
      }
    }
    if (uGp00000400 < 0x31) {
      iGp000003f0 = 4;
      iGp0000009c = 0x1680;
      iGp000000a0 = 0x1800;
    }
  }
  else if (iGp000003f0 == 4) {
    iGp0000009c = iGp0000009c + -0x80;
    if (iGp0000009c < 1) {
      iGp0000009c = 0;
      iGp000003f0 = 5;
      resident_request_exit_80032f18(0x40,*(undefined4 *)(iGp000002e0 + 8));
    }
    if ((iGp000003fc == 0) && (uGp00000400 < 0x19)) {
      iGp000000a0 = iGp000000a0 + -0x100;
    }
    if (iGp000000a0 < 1) {
      iGp000000a0 = 0;
    }
  }
  else if ((iGp000003f0 == 0) || (iGp000003f0 == 5)) {
    iGp0000009c = 0;
    iGp000000a0 = 0;
    iGp000000a4 = 0;
  }
  if (iGp000003f0 - 4U < 2) {
    switch(*(undefined4 *)(iGp000002ec + 0x1038)) {
    case 9:
    case 0xc:
    case 0x1a:
    case 0x1c:
    case 0x30:
    case 0x3a:
    case 0x3d:
    case 0x3e:
    case 0x40:
    case 0x42:
    case 0x43:
    case 0x5b:
      bVar3 = true;
      break;
    default:
      bVar3 = false;
    }
  }
  else if (((iGp000003f0 == 1) || (iGp000003f0 == 3)) || (iGp000003f0 == 0)) {
    bVar3 = *(int *)(iGp000002ec + 0x1038) == 0x2a;
  }
  uVar2 = resident_effect_masked_flash_80093bc4(*(undefined4 *)(iGp000002ec + 0xc),*(undefined4 *)(iGp000002e0 + 0x14),bVar3,
                       iGp0000009c);
  *(undefined4 *)(iGp000002e0 + 0x14) = uVar2;
  uVar2 = resident_effect_letterbox_800939d4(*(undefined4 *)(iGp000002e0 + 0x10),uVar2,iGp000000a0 + -0x800);
  *(undefined4 *)(iGp000002e0 + 0x14) = uVar2;
  bVar3 = false;
  bVar1 = false;
  switch(*(undefined4 *)(iGp000002ec + 0x1038)) {
  case 0x27:
    bVar1 = false;
    if ((iVar4 < 0x97) || (bVar1 = false, iGp000003f4 < iVar4)) break;
    bVar3 = false;
    bVar1 = true;
    iVar4 = iGp000003f4 + -0x96;
    goto LAB_80039e54;
  case 0x28:
  case 0x5a:
    if (param_1 + 1U < 0x5a) {
      bVar3 = false;
      bVar1 = true;
      iVar5 = 0x1000 - (iGp000000a4 * 0x1000) / 0x5a;
    }
    break;
  case 0x2a:
    bVar3 = param_1 + 1U < 0x70;
    if (bVar3) {
      *(uint *)(iGp0000041c + 0x5c8) = *(uint *)(iGp0000041c + 0x5c8) | 1;
      iVar5 = 0xa00 - (iGp000000a4 * 0xa00) / 0x72;
    }
    bVar1 = false;
    if (param_1 - 0x6fU < 0x10) {
      bVar1 = true;
      iVar5 = 0x400;
      *(uint *)(iGp0000041c + 0x5c8) = *(uint *)(iGp0000041c + 0x5c8) | 1;
    }
    break;
  case 0x34:
    bVar1 = false;
    if ((iVar4 < 0x97) || (bVar1 = false, iGp000003f4 < iVar4)) break;
    bVar3 = false;
    bVar1 = true;
    iVar4 = iGp000003f4 + -0x96;
    goto LAB_80039e54;
  case 0x35:
    if (param_1 + 1U < 0x5a) {
      bVar3 = false;
      bVar1 = true;
      iVar5 = 0x1000 - (iGp000000a4 * 0x1000) / 0x5a;
    }
    break;
  case 0x3a:
    bVar1 = false;
    if ((iVar4 < 0x1ff) || (bVar1 = false, iGp000003f4 < iVar4)) break;
    bVar3 = true;
    bVar1 = false;
    iVar4 = iGp000003f4 + -0x1fe;
    goto LAB_80039e54;
  case 0x59:
    bVar1 = false;
    if ((iVar4 < 0x23b) || (bVar1 = false, iGp000003f4 < iVar4)) break;
    bVar3 = false;
    bVar1 = true;
    iVar4 = iGp000003f4 + -0x23a;
LAB_80039e54:
    iVar5 = (iGp000000a4 << 0xc) / iVar4;
    if (iVar4 == 0) {
      trap(0x1c00);
    }
    if ((iVar4 == -1) && (iGp000000a4 << 0xc == -0x80000000)) {
      trap(0x1800);
    }
    break;
  case 0x5b:
    bVar1 = false;
    if ((0x14a < iVar4) && (bVar1 = false, iVar4 <= iGp000003f4)) {
      iVar4 = iGp000003f4 + -0x14a;
      iVar5 = (iGp000000a4 << 0xb) / iVar4;
      if (iVar4 == 0) {
        trap(0x1c00);
      }
      if ((iVar4 == -1) && (iGp000000a4 << 0xb == -0x80000000)) {
        trap(0x1800);
      }
      bVar3 = true;
      bVar1 = false;
    }
  }
  if (bVar1) {
    uVar2 = resident_noise_overlay_80084474(*(int *)(iGp000002e0 + 0x10) + 8,*(undefined4 *)(iGp000002e0 + 0x14),iVar5)
    ;
    *(undefined4 *)(iGp000002e0 + 0x14) = uVar2;
    iGp000000a4 = iGp000000a4 + 1;
    *(uint *)(iGp0000041c + 0x5c8) = *(uint *)(iGp0000041c + 0x5c8) | 1;
  }
  if (bVar3) {
    uVar2 = resident_fade_overlay_8008fc9c(*(undefined4 *)(iGp000002e0 + 0x10),*(undefined4 *)(iGp000002e0 + 0x14),
                         iVar5);
    iGp000000a4 = iGp000000a4 + 1;
    *(undefined4 *)(iGp000002e0 + 0x14) = uVar2;
  }
  return;
}



/* 8003a008 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_hud_setup_8003a008(void)

{
  _DAT_800c6d60 = 0;
  DAT_800c6d6e = 0xff;
  DAT_800c6d72 = 0xff;
  DAT_800c6d73 = 0xff;
  DAT_800c6d6f = 0;
  _DAT_800c6d66 = 0;
  _DAT_800c6ec8 = 0xc80;
  resident_target_box_templates_80063af0();
  resident_gauge_blocks_8005e2c0();
  resident_hud_gauge_templates_8003b924();
  resident_hud_radar_templates_8003ecbc();
  resident_hud_warning_templates_80041120();
  resident_hud_ladder_templates_80042938();
  return;
}



/* 8003a07c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_target_hud_reset_8003a07c(void)

{
  DAT_800c6d69 = 0xff;
  DAT_800c6d6f = 0;
  _DAT_800c6d66 = 0;
  DAT_800c6d68 = 0;
  DAT_800c6d6a = 0;
  DAT_800c6d6b = 0;
  DAT_800c6d6c = 0x83;
  DAT_800c6d6d = 0;
  DAT_800c6d71 = 0;
  return;
}



/* 8003a0b4 */
/* upstream candidate. Purpose unresolved */


void resident_hud_draw_8003a0b4(undefined4 param_1)

{
  resident_hud_colors_8003a12c();
  resident_hud_name_tag_8003a68c(param_1);
  resident_hud_warnings_800413fc(param_1);
  resident_radar_update_8003c5b0(param_1);
  resident_lock_draw_8003efe0(param_1);
  resident_hud_markers_80063e4c(param_1);
  resident_gauges_args_8005e31c(param_1);
  if ((*(uint *)(iGp000002e0 + 4) & 0x800) != 0) {
    resident_landing_guidance_80042b20(param_1);
  }
  return;
}



/* 8003a12c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_hud_colors_8003a12c(uint *param_1)

{
  if ((*param_1 & 7) != 0) {
    _DAT_800c6d66 = 0xf;
  }
  if ((_DAT_800c6ecc & 2) == 0) {
    if (_DAT_800c6d66 < 1) {
      DAT_800c6d6f = '\0';
    }
    else {
      DAT_800c6d6f = '\x02';
      _DAT_800c6d66 = _DAT_800c6d66 + -1;
    }
  }
  else {
    DAT_800c6d6f = '\x01';
  }
  if (DAT_800c6d6f == '\x01') {
    DAT_800c6d6b = 0x83;
    DAT_800c6d68 = 0xff;
  }
  else {
    if ((DAT_800c6d6f != '\x02') || (3 < _DAT_800c6d60 % 6)) {
      DAT_800c6d6c = 0x83;
      DAT_800c6d6b = 0;
      DAT_800c6d6d = 0;
      DAT_800c6d68 = 0;
      DAT_800c6d69 = 0xff;
      DAT_800c6d6a = 0;
      DAT_800c6d71 = 0;
      return;
    }
    DAT_800c6d6b = 0x43;
    DAT_800c6d68 = 0x83;
  }
  DAT_800c6d6c = 0;
  DAT_800c6d6d = 0;
  DAT_800c6d69 = 0;
  DAT_800c6d6a = 0;
  DAT_800c6d71 = 1;
  return;
}



/* 8003a23c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_targeting_update_8003a23c(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  resident_target_update_8003aa60();
  resident_missile_alert_8003adb4();
  uVar1 = resident_target_shown_8003a444();
  *(undefined4 *)(param_1 + 0x10) = uVar1;
  uVar1 = resident_locked_by_8003a598();
  *(undefined4 *)(param_1 + 0x14) = uVar1;
  _DAT_800c6ec0 = *(undefined4 *)(param_1 + 4);
  iVar2 = resident_target_is_lockable_8003a5c0();
  if (iVar2 == 0) {
    _DAT_800c6ec4 = *(undefined4 *)(param_1 + 8);
  }
  else {
    _DAT_800c6ec4 = *(undefined4 *)(param_1 + 0xc);
  }
  return;
}



/* 8003a2b8 */
/* upstream candidate. invokes trap */


void resident_hud_update_8003a2b8(void)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  
  resident_hud_blips_8003b34c();
  resident_hud_lock_8003ef40();
  resident_radio_hold_update_80041698();
  resident_hud_panel_update_800419c0();
  if ((*puGp000002e0 & 1) != 0) {
    resident_warning_reset_80042524();
  }
  if (*(char *)(iGp00000340 + 0x30) != '\x01') {
    return;
  }
  iVar2 = resident_radio_busy_8005650c();
  if (iVar2 != 0) {
    return;
  }
  if (*(char *)(iGp00000340 + 0x31) == '\x01') {
    iVar4 = (int)*(short *)(iGp00000340 + 0x32);
    iVar2 = (iVar4 - *(short *)(iGp00000340 + 0x1a)) * 0x555;
    iVar5 = iVar2 / iVar4;
    if (iVar4 == 0) {
      trap(0x1c00);
    }
    if ((iVar4 == -1) && (iVar2 == -0x80000000)) {
      trap(0x1800);
    }
  }
  else {
    if (*(char *)(iGp00000340 + 0x31) != '\x02') goto LAB_8003a404;
    iVar2 = (int)*(short *)(iGp00000340 + 0x32);
    iVar4 = (int)*(short *)(iGp00000340 + 0x1a) << 0xc;
    iVar5 = iVar4 / iVar2;
    if (iVar2 == 0) {
      trap(0x1c00);
    }
    if ((iVar2 == -1) && (iVar4 == -0x80000000)) {
      trap(0x1800);
    }
  }
  uVar3 = resident_fade_overlay_8008fc9c(puGp000002e0[4],puGp000002e0[5],iVar5);
  puGp000002e0[5] = uVar3;
LAB_8003a404:
  sVar1 = *(short *)(iGp00000340 + 0x1a) + 1;
  *(short *)(iGp00000340 + 0x1a) = sVar1;
  if (*(short *)(iGp00000340 + 0x32) <= sVar1) {
    *(undefined *)(iGp00000340 + 0x30) = 0;
  }
  return;
}



/* 8003a444 */
/* upstream candidate. Purpose unresolved */


uint resident_target_shown_8003a444(void)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = (uint)DAT_800c6d73;
  uVar1 = uVar2;
  if (((uVar2 == 0xff) && (uVar1 = (uint)DAT_800c6d6e, uVar1 == 0xff)) &&
     (uVar1 = uVar2, (*(uint *)(iGp000002ec + 300) & 0x2000) != 0)) {
    uVar1 = resident_nearest_on_radar_8003a4e8();
  }
  if ((*(uint *)(iGp000002ec + 0x128) & 0x2000) == 0) {
    uVar1 = (uint)DAT_800c6d6e;
  }
  DAT_800c6d73 = (char)uVar1;
  uVar2 = 0xffffffff;
  if (uVar1 != 0xff) {
    uVar2 = uVar1;
  }
  return uVar2;
}



/* 8003a4e8 */
/* upstream candidate. loop */


int resident_nearest_on_radar_8003a4e8(void)

{
  uint **ppuVar1;
  int iVar2;
  int iVar3;
  uint *puVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  
  iVar6 = 0x1000000;
  iVar7 = 0xff;
  iVar3 = 2;
  piVar5 = (int *)&DAT_800c6ed8;
  puVar4 = (uint *)&DAT_800c6fd8;
  ppuVar1 = (uint **)(iGp000002e8 + 8);
  do {
    if (((((~**ppuVar1 & 0xc000) == 0) && ((*puVar4 & 0x800000) != 0)) && (*piVar5 != 0)) &&
       (iVar2 = *(int *)(*piVar5 + 4), iVar2 < iVar6)) {
      iVar6 = iVar2;
      iVar7 = iVar3;
    }
    piVar5 = piVar5 + 1;
    puVar4 = puVar4 + 1;
    iVar3 = iVar3 + 1;
    ppuVar1 = ppuVar1 + 1;
  } while (iVar3 < 0x20);
  return iVar7;
}



/* 8003a598 */
/* upstream candidate. visible returns 0xffffffff */


uint resident_locked_by_8003a598(void)

{
  if (DAT_800c6d72 == 0xff) {
    return 0xffffffff;
  }
  return (uint)DAT_800c6d72;
}



/* 8003a5c0 */
/* upstream candidate. Purpose unresolved */


bool resident_target_is_lockable_8003a5c0(void)

{
  int iVar1;
  
  iVar1 = (uint)DAT_800c6d6e * 4;
  if (DAT_800c6d6e == 0xff) {
    return false;
  }
  if (*(short *)(*(int *)(iVar1 + iGp000002e8) + 0x48) != 0x51) {
    return (*(uint *)(&DAT_800c6fd0 + iVar1) & 0x400) == 0;
  }
  return false;
}



/* 8003a624 */
/* upstream candidate. visible returns 0xffffffff / body: return 0xffffffff; */


undefined4 resident_special_weapon_none_8003a624(void)

{
  return 0xffffffff;
}



/* 8003a62c */
/* upstream candidate. Purpose unresolved */


undefined4 resident_special_weapon_override_8003a62c(void)

{
  undefined4 uVar1;
  
  uVar1 = 0xffffffff;
  if ((*(short *)(iGp000002ec + 0x38c) == 0x16) &&
     (((DAT_800c6d72 == 0xff || ((*(uint *)(&DAT_800c6fd0 + (uint)DAT_800c6d72 * 4) & 0x100) == 0))
      || (uVar1 = 0xb, (~*(uint *)(&DAT_800c6fd0 + (uint)DAT_800c6d72 * 4) & 0x400) == 0)))) {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}



/* 8003a68c */
/* upstream candidate. loop */


void resident_hud_name_tag_8003a68c(void)

{
  int iVar1;
  undefined4 uVar2;
  byte bVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  char local_20;
  undefined local_1f;
  
  uVar6 = (uint)(DAT_800c6d6d >> 1) << 0x10 | (uint)(DAT_800c6d6c >> 1) << 8 |
          (uint)(DAT_800c6d6b >> 1);
  if (*(short *)(iGp000002ec + 0x38c) == 0x1e) {
    if ((*(int *)(iGp000002e0 + 8) == 0) && (*(int *)(iGp000002e0 + 0xc) == 0)) {
      iVar4 = 0;
      do {
        bVar3 = *(byte *)(iGp000002ec + iVar4 + 0x948);
        if (bVar3 - 0x61 < 0x1a) {
          bVar3 = bVar3 - 0x20;
        }
        *(byte *)(iVar4 + -0x7ff38eb0) = bVar3;
        iVar4 = iVar4 + 1;
      } while (iVar4 < 0x10);
    }
    if ((*(short *)(iGp000002ec + 0x38c) == 0x1e) &&
       ((*(char *)(iGp00000340 + 0x3d) == '\0' || ((*(uint *)(iGp000002e0 + 4) & 2) != 0)))) {
      uVar2 = resident_text_line_8003563c(*(undefined4 *)(iGp000002e0 + 0x10),*(undefined4 *)(iGp000002e0 + 0x14),
                           0xde,0x50,uVar6,0x800c7150);
      *(undefined4 *)(iGp000002e0 + 0x14) = uVar2;
      local_1f = 0;
      local_20 = *(byte *)(iGp00000340 + 0x2e) / 10 + 0x30;
      uVar2 = resident_text_line_8003563c(*(undefined4 *)(iGp000002e0 + 0x10),*(undefined4 *)(iGp000002e0 + 0x14),
                           0x128,0x50,uVar6,&local_20);
      *(undefined4 *)(iGp000002e0 + 0x14) = uVar2;
      local_20 = *(byte *)(iGp00000340 + 0x2e) % 10 + 0x30;
      uVar2 = resident_text_line_8003563c(*(undefined4 *)(iGp000002e0 + 0x10),*(undefined4 *)(iGp000002e0 + 0x14),
                           0x130,0x50,uVar6,&local_20);
      *(undefined4 *)(iGp000002e0 + 0x14) = uVar2;
      uVar2 = resident_text_line_8003563c(*(undefined4 *)(iGp000002e0 + 0x10),*(undefined4 *)(iGp000002e0 + 0x14),
                           0xde,0x58,uVar6,s_KEITH_800bcc1c);
      *(undefined4 *)(iGp000002e0 + 0x14) = uVar2;
      local_20 = *(byte *)(iGp00000340 + 0x2d) / 10 + 0x30;
      uVar2 = resident_text_line_8003563c(*(undefined4 *)(iGp000002e0 + 0x10),*(undefined4 *)(iGp000002e0 + 0x14),
                           0x128,0x58,uVar6,&local_20);
      *(undefined4 *)(iGp000002e0 + 0x14) = uVar2;
      local_20 = *(byte *)(iGp00000340 + 0x2d) % 10 + 0x30;
      uVar2 = resident_text_line_8003563c(*(undefined4 *)(iGp000002e0 + 0x10),*(undefined4 *)(iGp000002e0 + 0x14),
                           0x130,0x58,uVar6,&local_20);
      *(undefined4 *)(iGp000002e0 + 0x14) = uVar2;
    }
  }
  if ((*(short *)(iGp000002ec + 0x38c) == 3) &&
     (((*(char *)(iGp00000340 + 0x3d) == '\0' || (*(char *)(iGp00000340 + 0x3d) == '\x03')) ||
      ((*(uint *)(iGp000002e0 + 4) & 2) != 0)))) {
    local_1f = 0;
    uVar2 = resident_text_line_8003563c(*(undefined4 *)(iGp000002e0 + 0x10),*(undefined4 *)(iGp000002e0 + 0x14),
                         0x110,0x50,uVar6,s_POINT_800bcc24);
    *(undefined4 *)(iGp000002e0 + 0x14) = uVar2;
    if (*(int *)(iGp00000340 + 4) != 0) {
      iVar4 = *(int *)(iGp00000340 + 4);
      iVar5 = 0x130;
      do {
        iVar1 = iVar4 / 10;
        local_20 = (char)iVar4 + (char)iVar1 * -10 + '0';
        uVar2 = resident_text_line_8003563c(*(undefined4 *)(iGp000002e0 + 0x10),*(undefined4 *)(iGp000002e0 + 0x14)
                             ,iVar5,0x58,uVar6,&local_20);
        *(undefined4 *)(iGp000002e0 + 0x14) = uVar2;
        iVar4 = iVar1;
        iVar5 = iVar5 + -8;
      } while (iVar1 != 0);
    }
  }
  return;
}



/* 8003aa60 */
/* upstream candidate. Purpose unresolved */


void resident_target_update_8003aa60(void)

{
  int iVar1;
  byte bVar2;
  
  if (DAT_800c6d6e != 0xff) {
    iVar1 = (uint)DAT_800c6d6e * 4;
    if ((((~*(uint *)(&DAT_800c6fd0 + iVar1) & 1) != 0) ||
        ((~**(uint **)(&DAT_800c6ed0 + iVar1) & 1) != 0)) ||
       ((*(uint *)(&DAT_800c6fd0 + iVar1) & 0x40000) != 0)) {
      DAT_800c6d6e = resident_pair_drop_target_800464b0(0);
    }
  }
  if ((*(uint *)(iGp000002e0 + 4) & 4) == 0) {
    if ((*(uint *)(iGp000002e0 + 4) & 0x800) == 0) {
      DAT_800c6d6e = 0xff;
      resident_pair_drop_target_800464b0(0);
      bVar2 = 0xff;
    }
    else {
      bVar2 = (&DAT_800b1054)[iGp00000334];
      if (bVar2 == DAT_800c6d6e) {
        return;
      }
      DAT_800c6d6e = bVar2;
      resident_pair_drop_target_800464b0(0);
    }
  }
  else {
    if ((*(short *)(iGp000002ec + 0x38c) != 3) || (*(int *)(iGp000002e0 + 8) != 0)) {
      resident_target_switch_8003abec();
      resident_target_auto_8003ac8c();
      return;
    }
    if (DAT_800c6d6e == 2) {
      return;
    }
    DAT_800c6d6e = 2;
    resident_pair_drop_target_800464b0(0);
    bVar2 = 2;
  }
  resident_pair_add_800463b8(0,bVar2);
  return;
}



/* 8003abec */
/* upstream candidate. visible returns 0 */


undefined4 resident_target_switch_8003abec(void)

{
  uint uVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if ((*(uint *)(iGp000002ec + 300) & 0x200000) == 0) {
    if ((*(uint *)(iGp000002ec + 300) & 0x400000) == 0) {
      return 0;
    }
    uVar2 = 1;
  }
  uVar1 = resident_target_search_8003afc0(DAT_800c6d6e,uVar2,0);
  if ((uVar1 != 0xff) && (uVar1 != DAT_800c6d6e)) {
    DAT_800c6d6e = (byte)uVar1;
    resident_pair_drop_target_800464b0(0);
    resident_pair_add_800463b8(0,uVar1);
  }
  return 0;
}



/* 8003abf0 */
/* unresolved. visible returns 0 */


undefined4 resident_entry_8003abf0(void)

{
  int in_v0;
  uint uVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if ((*(uint *)(in_v0 + 300) & 0x200000) == 0) {
    if ((*(uint *)(in_v0 + 300) & 0x400000) == 0) {
      return 0;
    }
    uVar2 = 1;
  }
  uVar1 = resident_target_search_8003afc0(DAT_800c6d6e,uVar2,0);
  if ((uVar1 != 0xff) && (uVar1 != DAT_800c6d6e)) {
    DAT_800c6d6e = (byte)uVar1;
    resident_pair_drop_target_800464b0(0);
    resident_pair_add_800463b8(0,uVar1);
  }
  return 0;
}



/* 8003ac8c */
/* upstream candidate. visible returns 0 */


uint resident_target_auto_8003ac8c(void)

{
  uint uVar1;
  uint uVar2;
  
  if (DAT_800c6d6e != 0xff) {
    if (((**(uint **)(&DAT_800c6ed0 + (uint)DAT_800c6d6e * 4) & 2) != 0) ||
       (((*(uint **)(&DAT_800c6ed0 + (uint)DAT_800c6d6e * 4))[8] & 0x20000) != 0)) {
      iGp00000424 = 0;
      return 0;
    }
    iGp00000424 = iGp00000424 + 1;
  }
  uVar1 = resident_target_search_8003afc0(0xff,0,1);
  if (uVar1 == 0xff) {
    uVar2 = 0;
  }
  else {
    uVar2 = (uint)DAT_800c6d6e;
    if ((uVar1 != uVar2) &&
       ((uVar2 == 0xff ||
        ((uVar2 = (uint)(iGp00000424 < 0x1f), uVar2 == 0 &&
         (uVar2 = (uint)(*(short *)(*(int *)(&DAT_800c6ed0 + uVar1 * 4) + 0x1e) < 0x1f), uVar2 == 0)
         ))))) {
      DAT_800c6d6e = (byte)uVar1;
      resident_pair_drop_target_800464b0(0);
      uVar2 = resident_pair_add_800463b8(0,uVar1);
      iGp00000424 = 0;
    }
  }
  return uVar2;
}



/* 8003adb4 */
/* upstream candidate. invokes trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_missile_alert_8003adb4(void)

{
  int iVar1;
  int iVar2;
  uint *puVar3;
  undefined auStack_28 [8];
  int iStack_20;
  
  _DAT_800c6d60 = *(int *)(iGp00000340 + 0x14);
  _DAT_800c6ecc = _DAT_800c6ecc & 0xfffffffd;
  _DAT_800c6d64 = (ushort)*(byte *)(iGp00000340 + 0x1c);
  if ((~*(uint *)(iGp000002e0 + 4) & 4) == 0) {
    if (*(int *)(iGp000002e0 + 0xc) == 0) {
      resident_alert_init_8002ed08(&gp0x0000042c,3,3,0x400,0x10);
    }
    if ((*_DAT_800bd080 & 1) != 0) {
      puVar3 = _DAT_800bd080 + (uint)*(byte *)(_DAT_800bd080 + 2) * 0x29 + 0x39;
      iVar2 = *piGp000002e8;
      resident_sound_listener_8002e6dc(0x800c7160,*(int *)(iGp000002e0 + 0x28) + 4,puVar3);
      resident_alert_sound_8002ed2c(0x800c7160,&gp0x0000042c);
      if (cGp0000042f != -1) {
        resident_voice_reset_mix_8002e67c(cGp0000042f);
        resident_sound_pan_8002e8dc(cGp0000042f,0x800c7160);
      }
      iVar1 = resident_distance_80083dfc(puVar3,iVar2 + 8);
      if ((iVar1 < 0x2000) && (resident_to_local_80044f94(puVar3,iVar2 + 8,auStack_28), -1 < iStack_20)) {
        iVar2 = resident_off_axis_angle_80045090(auStack_28);
        if ((iVar2 < 0x600) || (iVar1 < 0x800)) {
          iVar1 = iVar1 >> 9;
          _DAT_800c6ecc = _DAT_800c6ecc | 2;
          if (iVar1 < 2) {
            iVar1 = 2;
          }
          if (iVar1 == 0) {
            trap(0x1c00);
          }
          if ((iVar1 == -1) && (_DAT_800c6d60 == -0x80000000)) {
            trap(0x1800);
          }
          if (_DAT_800c6d60 % iVar1 == 0) {
            resident_voice_for_repeat_8002dbe0(0x2c);
          }
        }
      }
    }
  }
  return;
}



/* 8003adb8 */
/* unresolved. invokes trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_entry_8003adb8(int param_1)

{
  int iVar1;
  int iVar2;
  uint *puVar3;
  undefined auStack_28 [8];
  int local_20;
  
  _DAT_800c6d60 = *(int *)(param_1 + 0x14);
  _DAT_800c6ecc = _DAT_800c6ecc & 0xfffffffd;
  _DAT_800c6d64 = (ushort)*(byte *)(param_1 + 0x1c);
  if ((~*(uint *)(iGp000002e0 + 4) & 4) == 0) {
    if (*(int *)(iGp000002e0 + 0xc) == 0) {
      resident_alert_init_8002ed08(&gp0x0000042c,3,3,0x400,0x10);
    }
    if ((*_DAT_800bd080 & 1) != 0) {
      puVar3 = _DAT_800bd080 + (uint)*(byte *)(_DAT_800bd080 + 2) * 0x29 + 0x39;
      iVar2 = *piGp000002e8;
      resident_sound_listener_8002e6dc(0x800c7160,*(int *)(iGp000002e0 + 0x28) + 4,puVar3);
      resident_alert_sound_8002ed2c(0x800c7160,&gp0x0000042c);
      if (cGp0000042f != -1) {
        resident_voice_reset_mix_8002e67c(cGp0000042f);
        resident_sound_pan_8002e8dc(cGp0000042f,0x800c7160);
      }
      iVar1 = resident_distance_80083dfc(puVar3,iVar2 + 8);
      if ((iVar1 < 0x2000) && (resident_to_local_80044f94(puVar3,iVar2 + 8,auStack_28), -1 < local_20)) {
        iVar2 = resident_off_axis_angle_80045090(auStack_28);
        if ((iVar2 < 0x600) || (iVar1 < 0x800)) {
          iVar1 = iVar1 >> 9;
          _DAT_800c6ecc = _DAT_800c6ecc | 2;
          if (iVar1 < 2) {
            iVar1 = 2;
          }
          if (iVar1 == 0) {
            trap(0x1c00);
          }
          if ((iVar1 == -1) && (_DAT_800c6d60 == -0x80000000)) {
            trap(0x1800);
          }
          if (_DAT_800c6d60 % iVar1 == 0) {
            resident_voice_for_repeat_8002dbe0(0x2c);
          }
        }
      }
    }
  }
  return;
}



/* 8003afc0 */
/* upstream candidate. loop */


uint resident_target_search_8003afc0(uint param_1,int param_2,int param_3)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int *piVar5;
  uint uVar6;
  uint *puVar7;
  uint **ppuVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  int aiStack_140 [64];
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  byte local_30;
  byte local_2f;
  
  iVar11 = 0;
  local_34 = 0x800000;
  local_3c = 0x800000;
  uVar10 = 0xff;
  uVar9 = 0xff;
  bVar1 = false;
  local_38 = 0;
  local_40 = 0;
  local_2f = 0xff;
  local_30 = 0xff;
  if ((param_1 & 0xff) != 0xff) {
    iVar11 = resident_target_score_8003b2e4();
    bVar1 = 0x3fffff < iVar11;
  }
  uVar6 = 2;
  ppuVar8 = (uint **)&DAT_800c6ed8;
  puVar7 = (uint *)&DAT_800c6fd8;
  do {
    aiStack_140[uVar6] = -1;
    if ((uVar6 != (param_1 & 0xff)) &&
       (uVar4 = **(uint **)(uVar6 * 4 + iGp000002e8), (~uVar4 & 0x4000) == 0)) {
      uVar3 = ~*puVar7;
      if (((((uVar3 & 1) == 0) && (((uVar3 & 0x8000) == 0 && ((uVar4 & 0x40) == 0)))) &&
          (((*puVar7 & 0x40000) == 0 || ((uVar3 & 0x100) == 0)))) &&
         (((param_3 != 1 || ((uVar4 & 0x100) == 0)) && ((~**ppuVar8 & 1) == 0)))) {
        iVar2 = resident_target_score_8003b2e4(uVar6);
        aiStack_140[uVar6] = iVar2;
        if ((!bVar1) && (0x3fffff < iVar2)) {
          param_1 = 0xff;
          bVar1 = true;
        }
      }
    }
    ppuVar8 = ppuVar8 + 1;
    uVar6 = uVar6 + 1;
    puVar7 = puVar7 + 1;
  } while ((int)uVar6 < 0x40);
  uVar6 = 2;
  piVar5 = aiStack_140 + 2;
  do {
    iVar2 = *piVar5;
    if ((iVar2 != -1) && ((!bVar1 || (0x3fffff < iVar2)))) {
      if (local_38 < iVar2) {
        local_38 = iVar2;
        local_30 = (byte)uVar6;
      }
      if ((param_1 & 0xff) != 0xff) {
        if (iVar2 < local_34) {
          local_34 = iVar2;
          local_2f = (byte)uVar6;
        }
        if ((iVar11 < iVar2) && (iVar2 < local_3c)) {
          local_3c = iVar2;
          uVar10 = uVar6;
        }
        else {
          iVar2 = *piVar5;
          if ((local_40 < iVar2) && (iVar2 < iVar11)) {
            local_40 = iVar2;
            uVar9 = uVar6;
          }
        }
      }
    }
    uVar6 = uVar6 + 1;
    piVar5 = piVar5 + 1;
  } while ((int)uVar6 < 0x40);
  uVar6 = uVar9 & 0xff;
  if ((param_1 & 0xff) == 0xff) {
    uVar6 = (uint)local_30;
    uVar9 = uVar6;
  }
  if (uVar6 == 0xff) {
    uVar9 = (uint)local_30;
  }
  if ((uVar10 & 0xff) == 0xff) {
    uVar10 = (uint)local_2f;
  }
  if ((uVar9 & 0xff) == 0xff) {
    uVar9 = param_1;
  }
  if ((uVar10 & 0xff) == 0xff) {
    uVar10 = param_1;
  }
  if (param_2 == 0) {
    uVar10 = uVar9;
  }
  return uVar10 & 0xff;
}



/* 8003b2e4 */
/* upstream candidate. visible returns param_1 */


int resident_target_score_8003b2e4(int param_1)

{
  uint *puVar1;
  
  puVar1 = *(uint **)(&DAT_800c6ed0 + param_1 * 4);
  if ((puVar1 != (uint *)0x0) && ((*puVar1 & 1) != 0)) {
    if ((*puVar1 & 2) != 0) {
      param_1 = param_1 + 0x400000;
    }
    return param_1 + (0x8000 - puVar1[1]) * 0x40;
  }
  return param_1;
}



/* 8003b34c */
/* upstream candidate. loop / visible returns 0 / invokes RotTransPers, SetRotMatrix, SetTransMatrix */


undefined4 resident_hud_blips_8003b34c(void)

{
  undefined2 uVar1;
  long lVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint *puVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int *piVar11;
  int *piVar12;
  MATRIX MStack_58;
  SVECTOR SStack_38;
  long lStack_30;
  int iStack_2c;
  
  iVar9 = 2;
  SetRotMatrix((MATRIX *)(iGp000002e0 + 0x4c));
  MStack_58.t[2] = 0;
  MStack_58.t[1] = 0;
  MStack_58.t[0] = 0;
  SetTransMatrix(&MStack_58);
  piVar12 = (int *)&DAT_800c67a8;
  piVar11 = (int *)&DAT_800c6ed8;
  do {
    puVar6 = *(uint **)(iVar9 * 4 + iGp000002e8);
    iVar7 = *piVar11;
    iVar8 = *piVar12;
    if ((((~*puVar6 & 0x4000) == 0) && (iVar7 != 0)) && (iVar8 != 0)) {
      *(undefined4 *)(iVar7 + 0x20) = 0;
      iVar3 = (int)(puVar6[2] - *(int *)(*(int *)(iGp000002e0 + 0x28) + 4)) >> 0xc;
      if (iVar3 + 0x8000U < 0x10000) {
        SStack_38.vx = (short)iVar3;
        iVar3 = (int)(puVar6[3] - *(int *)(*(int *)(iGp000002e0 + 0x28) + 8)) >> 0xc;
        if (iVar3 + 0x8000U < 0x10000) {
          SStack_38.vy = (short)iVar3;
          iVar3 = (int)(puVar6[4] - *(int *)(*(int *)(iGp000002e0 + 0x28) + 0xc)) >> 0xc;
          if (iVar3 + 0x8000U < 0x10000) {
            SStack_38.vz = (short)iVar3;
            *(uint *)(iVar7 + 0x20) = *(uint *)(iVar7 + 0x20) | 0x10000;
            lVar2 = RotTransPers(&SStack_38,(long *)(iVar8 + 8),&lStack_30,&iStack_2c);
            uVar1 = resident_blip_size_8003b758(lVar2);
            *(undefined2 *)(iVar8 + 6) = uVar1;
            if (-1 < iStack_2c) {
              uVar4 = *(uint *)(iVar7 + 0x20);
              *(uint *)(iVar7 + 0x20) = uVar4 | 0x40000;
              if (((*(ushort *)(iVar8 + 8) < 0x141) && (*(short *)(iVar8 + 10) < 0xf1)) &&
                 (-1 < *(short *)(iVar8 + 10))) {
                *(uint *)(iVar7 + 0x20) = uVar4 | 0x60000;
              }
            }
          }
        }
      }
    }
    piVar12 = piVar12 + 1;
    iVar9 = iVar9 + 1;
    piVar11 = piVar11 + 1;
  } while (iVar9 < 0x40);
  iVar7 = -0x4b0;
  iVar9 = 0x80;
  puVar6 = (uint *)&DAT_800c6fd8;
  iVar8 = 8;
  piVar11 = (int *)&DAT_800c6ed8;
  do {
    iVar3 = *piVar11;
    if ((~**(uint **)(iVar8 + iGp000002e8) & 0x4000) == 0) {
      if (((*(uint *)(iVar3 + 0x20) & 0x20000) == 0) || ((*(uint *)(iGp000002e0 + 4) & 4) == 0)) {
        *(undefined4 *)(iVar3 + 0x24) = 0;
      }
      else {
        if ((~*puGp000002ec & 0x20000000) != 0) {
          *(int *)(iVar3 + 0x24) = *(int *)(iVar3 + 0x24) + 1;
        }
        iVar10 = 0x5a;
        if (*(short *)(puGp000002ec + 0xe3) == 6) {
          iVar10 = 0;
        }
        if (((~*puVar6 & 0x1000000) != 0) && (iVar10 <= *(int *)(iVar3 + 0x24))) {
          *puVar6 = *puVar6 | 0x1000000;
          if ((int)puVar6 < -0x7ff38fb0) {
            iVar5 = *(int *)(iVar9 + iGp00000384 + 0x38);
          }
          else {
            iVar5 = *(int *)(iVar7 + iGp00000388 + 0x20);
          }
          if (iVar5 != 0) {
            resident_script_dispatch_80054ebc();
          }
        }
        if (((0 < *(int *)(iGp000002e0 + 8)) && ((~*puVar6 & 0x2000000) != 0)) &&
           (iVar10 <= *(int *)(iVar3 + 0x24))) {
          *puVar6 = *puVar6 | 0x2000000;
          if ((int)puVar6 < -0x7ff38fb0) {
            iVar3 = *(int *)(iVar9 + iGp00000384 + 0x3c);
          }
          else {
            iVar3 = *(int *)(iVar7 + iGp00000388 + 0x24);
          }
          if (iVar3 != 0) {
            resident_script_dispatch_80054ebc();
          }
        }
      }
    }
    iVar7 = iVar7 + 0x28;
    iVar9 = iVar9 + 0x40;
    puVar6 = puVar6 + 1;
    iVar8 = iVar8 + 4;
    piVar11 = piVar11 + 1;
  } while ((int)puVar6 < -0x7ff38f30);
  return 0;
}



/* 8003b350 */
/* unresolved. loop / visible returns 0 / invokes RotTransPers, SetRotMatrix, SetTransMatrix */


undefined4 resident_entry_8003b350(int param_1)

{
  undefined2 uVar1;
  long lVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint *puVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int *piVar11;
  int *piVar12;
  MATRIX MStack_58;
  SVECTOR local_38;
  long lStack_30;
  int local_2c;
  
  iVar9 = 2;
  SetRotMatrix((MATRIX *)(param_1 + 0x4c));
  MStack_58.t[2] = 0;
  MStack_58.t[1] = 0;
  MStack_58.t[0] = 0;
  SetTransMatrix(&MStack_58);
  piVar12 = (int *)&DAT_800c67a8;
  piVar11 = (int *)&DAT_800c6ed8;
  do {
    puVar6 = *(uint **)(iVar9 * 4 + iGp000002e8);
    iVar7 = *piVar11;
    iVar8 = *piVar12;
    if ((((~*puVar6 & 0x4000) == 0) && (iVar7 != 0)) && (iVar8 != 0)) {
      *(undefined4 *)(iVar7 + 0x20) = 0;
      iVar3 = (int)(puVar6[2] - *(int *)(*(int *)(iGp000002e0 + 0x28) + 4)) >> 0xc;
      if (iVar3 + 0x8000U < 0x10000) {
        local_38.vx = (short)iVar3;
        iVar3 = (int)(puVar6[3] - *(int *)(*(int *)(iGp000002e0 + 0x28) + 8)) >> 0xc;
        if (iVar3 + 0x8000U < 0x10000) {
          local_38.vy = (short)iVar3;
          iVar3 = (int)(puVar6[4] - *(int *)(*(int *)(iGp000002e0 + 0x28) + 0xc)) >> 0xc;
          if (iVar3 + 0x8000U < 0x10000) {
            local_38.vz = (short)iVar3;
            *(uint *)(iVar7 + 0x20) = *(uint *)(iVar7 + 0x20) | 0x10000;
            lVar2 = RotTransPers(&local_38,(long *)(iVar8 + 8),&lStack_30,&local_2c);
            uVar1 = resident_blip_size_8003b758(lVar2);
            *(undefined2 *)(iVar8 + 6) = uVar1;
            if (-1 < local_2c) {
              uVar4 = *(uint *)(iVar7 + 0x20);
              *(uint *)(iVar7 + 0x20) = uVar4 | 0x40000;
              if (((*(ushort *)(iVar8 + 8) < 0x141) && (*(short *)(iVar8 + 10) < 0xf1)) &&
                 (-1 < *(short *)(iVar8 + 10))) {
                *(uint *)(iVar7 + 0x20) = uVar4 | 0x60000;
              }
            }
          }
        }
      }
    }
    piVar12 = piVar12 + 1;
    iVar9 = iVar9 + 1;
    piVar11 = piVar11 + 1;
  } while (iVar9 < 0x40);
  iVar7 = -0x4b0;
  iVar9 = 0x80;
  puVar6 = (uint *)&DAT_800c6fd8;
  iVar8 = 8;
  piVar11 = (int *)&DAT_800c6ed8;
  do {
    iVar3 = *piVar11;
    if ((~**(uint **)(iVar8 + iGp000002e8) & 0x4000) == 0) {
      if (((*(uint *)(iVar3 + 0x20) & 0x20000) == 0) || ((*(uint *)(iGp000002e0 + 4) & 4) == 0)) {
        *(undefined4 *)(iVar3 + 0x24) = 0;
      }
      else {
        if ((~*puGp000002ec & 0x20000000) != 0) {
          *(int *)(iVar3 + 0x24) = *(int *)(iVar3 + 0x24) + 1;
        }
        iVar10 = 0x5a;
        if (*(short *)(puGp000002ec + 0xe3) == 6) {
          iVar10 = 0;
        }
        if (((~*puVar6 & 0x1000000) != 0) && (iVar10 <= *(int *)(iVar3 + 0x24))) {
          *puVar6 = *puVar6 | 0x1000000;
          if ((int)puVar6 < -0x7ff38fb0) {
            iVar5 = *(int *)(iVar9 + iGp00000384 + 0x38);
          }
          else {
            iVar5 = *(int *)(iVar7 + iGp00000388 + 0x20);
          }
          if (iVar5 != 0) {
            resident_script_dispatch_80054ebc();
          }
        }
        if (((0 < *(int *)(iGp000002e0 + 8)) && ((~*puVar6 & 0x2000000) != 0)) &&
           (iVar10 <= *(int *)(iVar3 + 0x24))) {
          *puVar6 = *puVar6 | 0x2000000;
          if ((int)puVar6 < -0x7ff38fb0) {
            iVar3 = *(int *)(iVar9 + iGp00000384 + 0x3c);
          }
          else {
            iVar3 = *(int *)(iVar7 + iGp00000388 + 0x24);
          }
          if (iVar3 != 0) {
            resident_script_dispatch_80054ebc();
          }
        }
      }
    }
    iVar7 = iVar7 + 0x28;
    iVar9 = iVar9 + 0x40;
    puVar6 = puVar6 + 1;
    iVar8 = iVar8 + 4;
    piVar11 = piVar11 + 1;
  } while ((int)puVar6 < -0x7ff38f30);
  return 0;
}



/* 8003b758 */
/* upstream candidate. visible returns 2 */


int resident_blip_size_8003b758(int param_1)

{
  int iVar1;
  int iVar2;
  
  if (0x1000 < param_1) {
    return 2;
  }
  iVar1 = ((0x1000 - param_1) * (0x1000 - param_1) >> 0xc) * 3 >> 9;
  iVar2 = iVar1;
  if (iVar1 < 2) {
    iVar2 = 2;
  }
  if (0x18 < iVar1) {
    iVar2 = 0x18;
  }
  return iVar2;
}



/* 8003b7b0 */
/* upstream candidate. Purpose unresolved */


void resident_hud_digit_8003b7b0(int param_1,undefined2 param_2,short param_3,int param_4,int param_5,int param_6)

{
  char *pcVar1;
  
  if (param_4 == 0) {
    pcVar1 = &DAT_800b1074;
  }
  else if (param_4 == 1) {
    pcVar1 = (char *)0x800b107c;
  }
  else {
    pcVar1 = (char *)0x800b1084;
  }
  if (param_6 == 0) {
    *(undefined *)(param_5 + 4) = 0;
  }
  else {
    if (param_6 == 1) {
      *(undefined *)(param_5 + 4) = 0x83;
      *(undefined *)(param_5 + 5) = 0;
      *(undefined *)(param_5 + 6) = 0;
      goto LAB_8003b84c;
    }
    if (param_6 != 2) {
      if (param_6 == 3) {
        *(undefined *)(param_5 + 4) = 0x83;
        *(undefined *)(param_5 + 5) = 0x83;
        *(undefined *)(param_5 + 6) = 0x83;
      }
      goto LAB_8003b84c;
    }
    *(undefined *)(param_5 + 4) = 0x83;
  }
  *(undefined *)(param_5 + 5) = 0x83;
  *(undefined *)(param_5 + 6) = 0;
LAB_8003b84c:
  if (param_1 == 10) {
    *(short *)(param_5 + 10) = param_3 + 3;
    *(undefined2 *)(param_5 + 0x10) = 4;
    *(undefined2 *)(param_5 + 8) = param_2;
    *(undefined2 *)(param_5 + 0x12) = 3;
    *(undefined *)(param_5 + 0xc) = 0;
    *(undefined *)(param_5 + 0xd) = 0;
    return;
  }
  if (param_1 != 0xb) {
    if (param_1 != -1) {
      *(undefined2 *)(param_5 + 8) = param_2;
      *(short *)(param_5 + 10) = param_3;
      *(undefined2 *)(param_5 + 0x10) = *(undefined2 *)(pcVar1 + 4);
      *(ushort *)(param_5 + 0x12) = (ushort)(byte)pcVar1[3];
      *(char *)(param_5 + 0xc) = *pcVar1 + (char)param_1 * (char)*(undefined4 *)(pcVar1 + 4);
      *(char *)(param_5 + 0xd) = pcVar1[1];
      return;
    }
    *(undefined2 *)(param_5 + 0x10) = 4;
    *(undefined2 *)(param_5 + 8) = param_2;
    *(short *)(param_5 + 10) = param_3;
    *(undefined2 *)(param_5 + 0x12) = 6;
    *(undefined *)(param_5 + 0xc) = 0x28;
    *(undefined *)(param_5 + 0xd) = 6;
    return;
  }
  *(short *)(param_5 + 10) = param_3 + 2;
  *(undefined2 *)(param_5 + 0x10) = 6;
  *(undefined2 *)(param_5 + 0x12) = 2;
  *(undefined2 *)(param_5 + 8) = param_2;
  *(undefined *)(param_5 + 0xc) = 0x2c;
  *(undefined *)(param_5 + 0xd) = 10;
  return;
}



/* 8003b924 */
/* upstream candidate. loop */


void resident_hud_gauge_templates_8003b924(void)

{
  byte bVar1;
  undefined uVar2;
  undefined2 uVar3;
  byte *pbVar4;
  undefined2 *puVar5;
  undefined *puVar6;
  byte *pbVar7;
  byte *pbVar8;
  undefined2 *puVar9;
  undefined2 *puVar10;
  short *psVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined2 local_1a;
  
  iGp00000434 = resident_mem_alloc_80027410(0x1c);
  iVar14 = 0;
  do {
    iGp00000438 = resident_mem_alloc_80027410(0x1080);
    iVar12 = 0;
    puVar6 = (undefined *)(iGp00000438 + 0x1f);
    *(int *)(iGp00000434 + iVar14 * 4) = iGp00000438;
    do {
                    /* Possible PsyQ macro: setSprt() */
      *puVar6 = 100;
      iVar12 = iVar12 + 1;
      puVar6[-4] = 4;
      *(undefined2 *)(puVar6 + 7) = 0x7f98;
      *puVar6 = 0x66;
      puVar6 = puVar6 + 0x14;
    } while (iVar12 < 0x40);
    iVar12 = 0;
    puVar6 = (undefined *)(iGp00000438 + 0x51f);
    do {
      puVar6[-4] = 3;
      *puVar6 = 0x62;
      iVar12 = iVar12 + 1;
      puVar6 = puVar6 + 0x10;
    } while (iVar12 < 0x40);
    iVar12 = 0;
    puVar6 = (undefined *)(iGp00000438 + 0x91f);
    do {
                    /* Possible PsyQ macro: setLineF2() */
      *puVar6 = 0x40;
      iVar12 = iVar12 + 1;
      puVar6[-4] = 3;
      puVar6[-3] = 0;
      puVar6[-2] = 0x80;
      puVar6[-1] = 0;
      *puVar6 = 0x42;
      puVar6 = puVar6 + 0x10;
    } while (iVar12 < 8);
    iVar12 = 0;
    puVar6 = (undefined *)(iGp00000438 + 0x99f);
    do {
                    /* Possible PsyQ macro: setLineF3() */
      *puVar6 = 0x48;
      iVar12 = iVar12 + 1;
      puVar6[-4] = 5;
      *(undefined4 *)(puVar6 + 0xd) = 0x55555555;
      puVar6[-3] = 0;
      puVar6[-2] = 0x80;
      puVar6[-1] = 0;
      *puVar6 = 0x4a;
      puVar6 = puVar6 + 0x18;
    } while (iVar12 < 8);
    local_20 = 0xc;
    local_1e = 0xe;
    local_1c = 0x40;
    local_1a = 0x40;
    if (iVar14 == 1) {
      local_1e = 0x10e;
    }
    resident_entry_800a8f20(iGp00000438,&local_20);
    local_1c = 0x140;
    local_20 = 0;
    local_1e = 0;
    local_1a = 0xf0;
    if (iVar14 == 1) {
      local_1e = 0x100;
    }
    resident_entry_800a8f20(iGp00000438 + 0xc,&local_20);
    iVar12 = 0;
    puVar6 = (undefined *)(iGp00000438 + 0xc5b);
    do {
      puVar6[-4] = 3;
      *puVar6 = 0x42;
      iVar12 = iVar12 + 1;
      puVar6 = puVar6 + 0x10;
    } while (iVar12 < 2);
    iVar13 = 0;
    iVar12 = 0;
    do {
      *(undefined *)(iVar12 + iGp00000438 + 0xc77) = 4;
                    /* Possible PsyQ macro: setPolyF3() */
      *(undefined *)(iVar12 + iGp00000438 + 0xc7b) = 0x20;
      iVar13 = iVar13 + 1;
      *(byte *)(iVar12 + iGp00000438 + 0xc7b) = *(byte *)(iVar12 + iGp00000438 + 0xc7b) | 2;
      iVar12 = iVar12 + 0x14;
    } while (iVar13 < 3);
    iVar12 = 0;
    psVar11 = (short *)(iGp00000438 + 0xcf6);
    do {
      psVar11[-6] = 5;
      pbVar7 = &gp0x000000b8 + iVar12;
      pbVar8 = &gp0x000000c0 + iVar12;
      *(undefined *)((int)psVar11 + -0x1f) = 9;
                    /* Possible PsyQ macro: setPolyFT4() + setSemiTrans(polyFT4, 1) */
      *(undefined *)((int)psVar11 + -0x1b) = 0x2e;
      *(undefined *)(psVar11 + -0xf) = 0x83;
      *(undefined *)((int)psVar11 + -0x1d) = 0x83;
      *(undefined *)(psVar11 + -0xe) = 0x83;
      psVar11[-10] = 0x5714;
      psVar11[-0xd] = (ushort)*pbVar7;
      psVar11[-0xc] = (ushort)*pbVar8;
      psVar11[-9] = (ushort)*pbVar7 + (ushort)(byte)(&gp0x000000c8)[iVar12];
      psVar11[-8] = (ushort)*pbVar8;
      pbVar4 = &gp0x000000d0 + iVar12;
      psVar11[-5] = (ushort)*pbVar7;
      psVar11[-4] = (ushort)*pbVar8 + (ushort)*pbVar4;
      psVar11[-1] = (ushort)*pbVar7 + (ushort)(byte)(&gp0x000000c8)[iVar12];
      iVar12 = iVar12 + 1;
      *psVar11 = (ushort)*pbVar8 + (ushort)*pbVar4;
      psVar11 = psVar11 + 0x14;
    } while (iVar12 < 7);
    iVar12 = 0;
    puVar9 = (undefined2 *)(iGp00000438 + 0xe9a);
    psVar11 = (short *)(iGp00000438 + 0xe0e);
    do {
      *(undefined *)((int)psVar11 + -0x1f) = 9;
                    /* Possible PsyQ macro: setPolyFT4() + setSemiTrans(polyFT4, 1) */
      *(undefined *)((int)psVar11 + -0x1b) = 0x2e;
      pbVar7 = &gp0x000000d8 + iVar12;
      *(undefined *)(psVar11 + -0xf) = 0x83;
      *(undefined *)((int)psVar11 + -0x1d) = 0x83;
      *(undefined *)(psVar11 + -0xe) = 0x83;
      psVar11[-6] = 0x36;
      psVar11[-10] = 0x7f99;
      pbVar4 = &gp0x000000dc + iVar12;
      psVar11[-0xd] = (ushort)*pbVar7;
      psVar11[-0xc] = (ushort)*pbVar4;
      psVar11[-9] = *pbVar7 + 0x10;
      psVar11[-8] = (ushort)*pbVar4;
      psVar11[-5] = (ushort)*pbVar7;
      psVar11[-4] = *pbVar4 + 0x10;
      psVar11[-1] = *pbVar7 + 0x10;
      *psVar11 = *pbVar4 + 0x10;
      *(undefined *)((int)puVar9 + -0xb) = 3;
                    /* Possible PsyQ macro: setTile() + setSemiTrans(tile, 1) */
      *(undefined *)((int)puVar9 + -7) = 0x62;
      *(undefined *)(puVar9 + -5) = 0;
      *(undefined *)((int)puVar9 + -9) = 0;
      *(undefined *)(puVar9 + -4) = 0;
      iVar12 = iVar12 + 1;
      puVar9[-3] = (ushort)*pbVar7;
      bVar1 = *pbVar4;
      psVar11 = psVar11 + 0x14;
      puVar9[-1] = 0x10;
      puVar9[-2] = (ushort)bVar1;
      *puVar9 = 0x10;
      puVar9 = puVar9 + 8;
    } while (iVar12 < 4);
    *(undefined *)(iGp00000438 + 0xdf8) = 0x70;
    *(undefined *)(iGp00000438 + 0xdf9) = 0x37;
    *(undefined *)(iGp00000438 + 0xe00) = 0x80;
    *(undefined *)(iGp00000438 + 0xe01) = 0x37;
    *(undefined *)(iGp00000438 + 0xe08) = 0x70;
    *(undefined *)(iGp00000438 + 0xe09) = 0x47;
    *(undefined *)(iGp00000438 + 0xe10) = 0x80;
    *(undefined *)(iGp00000438 + 0xe11) = 0x47;
    *(undefined *)(iGp00000438 + 0xe20) = 0x7f;
    *(undefined *)(iGp00000438 + 0xe21) = 0x37;
    *(undefined *)(iGp00000438 + 0xe28) = 0x6f;
    *(undefined *)(iGp00000438 + 0xe29) = 0x37;
    *(undefined *)(iGp00000438 + 0xe30) = 0x7f;
    *(undefined *)(iGp00000438 + 0xe31) = 0x47;
    *(undefined *)(iGp00000438 + 0xe38) = 0x6f;
    *(undefined *)(iGp00000438 + 0xe39) = 0x47;
    *(undefined *)(iGp00000438 + 0xe48) = 0x70;
    *(undefined *)(iGp00000438 + 0xe49) = 0x46;
    *(undefined *)(iGp00000438 + 0xe50) = 0x80;
    *(undefined *)(iGp00000438 + 0xe51) = 0x46;
    *(undefined *)(iGp00000438 + 0xe58) = 0x70;
                    /* Possible PsyQ macro: setPolyGT3() + setSemiTrans(polyGT3, 1) */
    *(undefined *)(iGp00000438 + 0xe59) = 0x36;
    *(undefined *)(iGp00000438 + 0xe60) = 0x80;
                    /* Possible PsyQ macro: setPolyGT3() + setSemiTrans(polyGT3, 1) */
    *(undefined *)(iGp00000438 + 0xe61) = 0x36;
    *(undefined *)(iGp00000438 + 0xe70) = 0x7f;
    *(undefined *)(iGp00000438 + 0xe71) = 0x46;
    *(undefined *)(iGp00000438 + 0xe78) = 0x6f;
    iVar12 = 0;
    *(undefined *)(iGp00000438 + 0xe79) = 0x46;
    *(undefined *)(iGp00000438 + 0xe80) = 0x7f;
                    /* Possible PsyQ macro: setPolyGT3() + setSemiTrans(polyGT3, 1) */
    *(undefined *)(iGp00000438 + 0xe81) = 0x36;
    *(undefined *)(iGp00000438 + 0xe88) = 0x6f;
                    /* Possible PsyQ macro: setPolyGT3() + setSemiTrans(polyGT3, 1) */
    *(undefined *)(iGp00000438 + 0xe89) = 0x36;
    puVar6 = (undefined *)(iGp00000438 + 0xed2);
    do {
      puVar6[1] = 0x48;
      iVar12 = iVar12 + 1;
      puVar6[-3] = 5;
      *(undefined4 *)(puVar6 + 0xe) = 0x55555555;
      puVar6[-2] = 0;
      puVar6[-1] = 0xff;
      *puVar6 = 0;
      puVar6[1] = 0x4a;
      puVar6 = puVar6 + 0x18;
    } while (iVar12 < 4);
    iVar12 = 0;
    puVar6 = (undefined *)(iGp00000438 + 0xf32);
    *(undefined2 *)(iGp00000438 + 0xed6) = 0x58;
    *(undefined2 *)(iGp00000438 + 0xeda) = 0x58;
    *(undefined2 *)(iGp00000438 + 0xeee) = 0x58;
    *(undefined2 *)(iGp00000438 + 0xef2) = 0x58;
    *(undefined2 *)(iGp00000438 + 0xed8) = 0x80;
    *(undefined2 *)(iGp00000438 + 0xedc) = 0x80;
    *(undefined2 *)(iGp00000438 + 0xf08) = 0x80;
    *(undefined2 *)(iGp00000438 + 0xf0c) = 0x80;
    *(undefined2 *)(iGp00000438 + 0xed4) = 0x88;
    *(undefined2 *)(iGp00000438 + 0xede) = 0x60;
    *(undefined2 *)(iGp00000438 + 0xeec) = 0xb8;
    *(undefined2 *)(iGp00000438 + 0xef0) = 0xc0;
    *(undefined2 *)(iGp00000438 + 0xef4) = 0xc0;
    *(undefined2 *)(iGp00000438 + 0xef6) = 0x60;
    *(undefined2 *)(iGp00000438 + 0xf04) = 0x88;
    *(undefined2 *)(iGp00000438 + 0xf06) = 0x98;
    *(undefined2 *)(iGp00000438 + 0xf0a) = 0x98;
    *(undefined2 *)(iGp00000438 + 0xf0e) = 0x90;
    *(undefined2 *)(iGp00000438 + 0xf1c) = 0xb8;
    *(undefined2 *)(iGp00000438 + 0xf1e) = 0x98;
    *(undefined2 *)(iGp00000438 + 0xf20) = 0xc0;
    *(undefined2 *)(iGp00000438 + 0xf22) = 0x98;
    *(undefined2 *)(iGp00000438 + 0xf24) = 0xc0;
    *(undefined2 *)(iGp00000438 + 0xf26) = 0x90;
    do {
      puVar6[-3] = 3;
      puVar6[1] = 0x42;
      puVar6[-2] = 0;
      puVar6[-1] = 0xff;
      *puVar6 = 0;
      iVar12 = iVar12 + 1;
      puVar6 = puVar6 + 0x10;
    } while (iVar12 < 10);
    iVar12 = 0;
    puVar6 = (undefined *)(iGp00000438 + 0xfd2);
    *(undefined2 *)(iGp00000438 + 0xf38) = 0xa4;
    *(undefined2 *)(iGp00000438 + 0xf48) = 0xa4;
    *(undefined2 *)(iGp00000438 + 0xf58) = 0xa4;
    *(undefined2 *)(iGp00000438 + 0xf68) = 0x84;
    *(undefined2 *)(iGp00000438 + 0xf34) = 0x9c;
    *(undefined2 *)(iGp00000438 + 0xf44) = 0x9c;
    *(undefined2 *)(iGp00000438 + 0xf54) = 0x9c;
    *(undefined2 *)(iGp00000438 + 0xf74) = 0xbc;
    *(undefined2 *)(iGp00000438 + 0xf46) = 0x78;
    *(undefined2 *)(iGp00000438 + 0xf4a) = 0x78;
    *(undefined2 *)(iGp00000438 + 0xf66) = 0x78;
    *(undefined2 *)(iGp00000438 + 0xf6a) = 0x78;
    *(undefined2 *)(iGp00000438 + 0xf76) = 0x78;
    *(undefined2 *)(iGp00000438 + 0xf7a) = 0x78;
    *(undefined2 *)(iGp00000438 + 0xf8a) = 0x7c;
    *(undefined2 *)(iGp00000438 + 0xf9a) = 0x7c;
    *(undefined2 *)(iGp00000438 + 0xfaa) = 0x7c;
    *(undefined2 *)(iGp00000438 + 0xf36) = 0x58;
    *(undefined2 *)(iGp00000438 + 0xf3a) = 0x58;
    *(undefined2 *)(iGp00000438 + 0xf56) = 0x98;
    *(undefined2 *)(iGp00000438 + 0xf5a) = 0x98;
    *(undefined2 *)(iGp00000438 + 0xf64) = 0x80;
    *(undefined2 *)(iGp00000438 + 0xf78) = 0xc0;
    *(undefined2 *)(iGp00000438 + 0xf84) = 0x80;
    *(undefined2 *)(iGp00000438 + 0xf86) = 0x74;
    *(undefined2 *)(iGp00000438 + 0xf88) = 0x80;
    *(undefined2 *)(iGp00000438 + 0xf94) = 0xa0;
    *(undefined2 *)(iGp00000438 + 0xf96) = 0x74;
    *(undefined2 *)(iGp00000438 + 0xf98) = 0xa0;
    *(undefined2 *)(iGp00000438 + 0xfa4) = 0xc0;
    *(undefined2 *)(iGp00000438 + 0xfa6) = 0x74;
    *(undefined2 *)(iGp00000438 + 0xfa8) = 0xc0;
    *(undefined2 *)(iGp00000438 + 0xfb4) = 0xa0;
    *(undefined2 *)(iGp00000438 + 0xfba) = 0x5c;
    *(undefined2 *)(iGp00000438 + 0xfb6) = 0x58;
    *(undefined2 *)(iGp00000438 + 0xfb8) = 0xa0;
    *(undefined2 *)(iGp00000438 + 0xfc4) = 0xa0;
    *(undefined2 *)(iGp00000438 + 0xfc6) = 0x98;
    *(undefined2 *)(iGp00000438 + 0xfc8) = 0xa0;
    *(undefined2 *)(iGp00000438 + 0xfca) = 0x94;
    do {
      puVar6[-3] = 5;
      puVar6[1] = 0x2a;
      puVar6[-2] = 0x10;
      puVar6[-1] = 0x20;
      *puVar6 = 0x10;
      iVar12 = iVar12 + 1;
      puVar6 = puVar6 + 0x18;
    } while (iVar12 < 2);
    iVar12 = 0;
    puVar10 = (undefined2 *)&gp0x000000e8;
                    /* Possible PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
    *(undefined *)(iGp00000438 + 0x1003) = 0x66;
    *(undefined *)(iGp00000438 + 0xfff) = 4;
    *(undefined *)(iGp00000438 + 0x1000) = 0x83;
    *(undefined *)(iGp00000438 + 0x1001) = 0x83;
    *(undefined *)(iGp00000438 + 0x1002) = 0x83;
    *(undefined2 *)(iGp00000438 + 0x100a) = 0x7f98;
    *(undefined2 *)(iGp00000438 + 0x1004) = 0x9c;
    *(undefined2 *)(iGp00000438 + 0x1006) = 0x74;
    *(undefined2 *)(iGp00000438 + 0x100c) = 8;
    *(undefined2 *)(iGp00000438 + 0x100e) = 9;
    puVar5 = (undefined2 *)(iGp00000438 + 0x1022);
    puVar9 = (undefined2 *)&gp0x000000e0;
    do {
      *(undefined *)((int)puVar5 + -0xf) = 4;
                    /* Possible PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
      *(undefined *)((int)puVar5 + -0xb) = 0x66;
      *(undefined *)(puVar5 + -7) = 0;
      *(undefined *)((int)puVar5 + -0xd) = 0x83;
      *(undefined *)(puVar5 + -6) = 0;
      puVar5[-2] = 0x7f98;
      uVar3 = *puVar9;
      puVar9 = puVar9 + 1;
      puVar6 = &gp0x000000f0 + iVar12;
      iVar12 = iVar12 + 1;
      puVar5[-5] = uVar3;
      uVar3 = *puVar10;
      puVar10 = puVar10 + 1;
      puVar5[-4] = uVar3;
      uVar2 = *puVar6;
                    /* Possible PsyQ macro: setSprt() + setSemiTrans(sprt, 1) + setShadeTex(sprt, 1)
                        */
      *(undefined *)((int)puVar5 + -5) = 0x67;
      puVar5[-1] = 0xc;
      *puVar5 = 7;
      *(undefined *)(puVar5 + -3) = uVar2;
      puVar5 = puVar5 + 10;
    } while (iVar12 < 4);
    *(undefined *)(iGp00000438 + 0x1063) = 1;
    *(undefined *)(iGp00000438 + 0x106b) = 1;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    *(undefined4 *)(iGp00000438 + 0x1064) = 0xe1000205;
    *(undefined *)(iGp00000438 + 0x1073) = 1;
    iVar14 = iVar14 + 1;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    *(undefined4 *)(iGp00000438 + 0x106c) = 0xe1000236;
    *(undefined *)(iGp00000438 + 0x107b) = 1;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    *(undefined4 *)(iGp00000438 + 0x1074) = 0xe1000236;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    *(undefined4 *)(iGp00000438 + 0x107c) = 0xe1000236;
    *(undefined4 *)(iGp00000438 + 0xcb4) = 0xe6000000;
    *(undefined4 *)(iGp00000438 + 0xcb8) = 0;
    *(undefined4 *)(iGp00000438 + 0xcc0) = 0xe6000002;
    *(undefined4 *)(iGp00000438 + 0xcc4) = 0;
    *(undefined4 *)(iGp00000438 + 0xccc) = 0xe6000000;
    *(undefined4 *)(iGp00000438 + 0xcd0) = 0;
  } while (iVar14 < 2);
  resident_hud_frame_templates_8003c250();
  return;
}



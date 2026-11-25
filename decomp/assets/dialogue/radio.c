/* Ace Combat 3: Electrosphere NTSC-J. Annotated Ghidra excerpts.
 * Addresses identify original entries. Types and external symbols follow the listings. */

/* 80056234 */
void radio_schedule_cue(undefined cue_index,undefined2 delay_ticks)

{
  int slot_or_record_address;
  
  slot_or_record_address = 0;
  do {
    if (*(char *)(radio_queue + slot_or_record_address + 0x14) == -1) {
      *(undefined *)(radio_queue + slot_or_record_address + 0x14) = cue_index;
      slot_or_record_address = radio_queue + slot_or_record_address * 2;
      *(undefined2 *)(slot_or_record_address + 0xc) = delay_ticks;
      *(undefined2 *)(slot_or_record_address + 4) = 0;
      return;
    }
    slot_or_record_address = slot_or_record_address + 1;
  } while (slot_or_record_address < 4);
  return;
}

/* 800565e8 */
void radio_begin_stream_cue(undefined4 cue_index)

{
  radio_mode = 1;
  stream_phase = 2;
  radio_queue_mission_stream((int)*(short *)(game_state + 0x38c),cue_index);
  FUN_8002cc44(0,0,0);
  return;
}

/* 80056a54 */
int radio_queue_mission_stream(int mission_index,int cue_index)

{
  int result;
  
  FUN_8002c71c(0);
  result = 0xff;
  if (cue_index != 0xff) {
    FUN_8002c8d8((&mission_stream_lists)[mission_index] + cue_index * 0xc,1,radio_stream_completed);
    result = cue_index;
  }
  return result;
}

/* 80056a44 */
void radio_stream_completed(void)

{
  stream_phase = 1;
  return;
}

/* 8005671c */
void radio_begin_timed_sequence(undefined4 events)

{
  *(undefined *)((int)timed_state + 7) = 0xff;
  *(undefined *)((int)timed_state + 6) = 0xff;
  *timed_state = events;
  *(undefined2 *)(timed_state + 1) = 0;
  *(undefined *)((int)timed_state + 9) = 0;
  *(undefined *)(timed_state + 2) = 0;
  radio_mode = 2;
  timed_state[3] = 0;
  FUN_8002cc44(0,0,0);
  return;
}

/* 80056778 */
undefined4 radio_step_timed_sequence(void)

{
  byte event_type;
  short previous_tick;
  undefined voice_handle;
  int voice_active;
  undefined4 result_or_window_x;
  byte *event_value;
  short *event;
  
  event = *timed_state;
  if (event == (short *)0x0) {
    if ((*(char *)((int)timed_state + 7) != -1) &&
       (voice_active = FUN_8002dd7c(*(char *)((int)timed_state + 7)), voice_active == 0)) {
      FUN_8002cc44(0xff,0,0);
      *(undefined *)((int)timed_state + 7) = 0xff;
      radio_close_panel(1);
    }
    result_or_window_x = 0;
  }
  else {
    if (*event == *(short *)(timed_state + 1)) {
      event_value = (byte *)((int)event + 3);
      do {
        event_type = event_value[-1];
        if (event_type == 0) {
          *(byte *)((int)timed_state + 6) = *event_value;
          voice_handle = FUN_8002db4c(*event_value);
          *(undefined *)((int)timed_state + 7) = voice_handle;
        }
        else if ((byte)(event_type - 1) < 2) {
          *(byte *)((int)timed_state + event_value[-1] + 7) = *event_value;
        }
        else if (event_type == 4) {
          panel_id = *event_value;
          result_or_window_x = 0x10c;
          if (*(char *)(iGp000002ec + 0x39c) == '\x01') {
            result_or_window_x = 0x52;
          }
          radio_set_panel(panel_id,result_or_window_x,0x1e);
          timed_state[3] = (short *)(uint)*event_value;
        }
        event_value = event_value + 4;
        event = event + 2;
        *timed_state = event;
        if (*event == -1) {
          *timed_state = (short *)0x0;
          break;
        }
      } while (*event == *(short *)(timed_state + 1));
    }
    display_id_1 = *(undefined *)(timed_state + 2);
    display_id_2 = *(undefined *)((int)timed_state + 9);
    display_id_3 = 0;
    result_or_window_x = 1;
    if (*timed_state != (short *)0x0) {
      previous_tick = *(short *)(timed_state + 1);
      *(short *)(timed_state + 1) = previous_tick + 1;
      result_or_window_x = 1;
      if (*event < (short)(previous_tick + 1)) {
        *timed_state = (short *)0x0;
      }
    }
  }
  return result_or_window_x;
}

/* 80041920 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void radio_set_panel(int panel_id,undefined2 x,undefined2 y)

{
  if (panel_id == 0) {
    radio_close_panel(1);
  }
  else if ((uint)panel_atlas_index != panel_id - 1U) {
    panel_state = 1;
    panel_counter = 0;
    panel_atlas_index = (byte)(panel_id - 1U);
    panel_x = x;
    panel_y = y;
  }
  return;
}

/* 8004197c */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void radio_close_panel(int animate)

{
  panel_counter = 0;
  if (panel_state != '\0') {
    if (animate == 1) {
      panel_state = '\x03';
    }
    else {
      panel_state = '\0';
    }
    panel_atlas_index = 0xff;
  }
  return;
}

/* 8002d3f4 */
undefined4 radio_update_caption_display(undefined4 ordering_table,undefined4 packet_cursor)

{
  int metadata_available;
  uint layout_mode;
  int stream_metadata [2];
  
  metadata_available = FUN_8002c980(stream_metadata,0);
  if (metadata_available != 0) {
    if ((stream_metadata[0] != -1) && (previous_metadata != stream_metadata[0])) {
      display_id_1 = (byte)((uint)stream_metadata[0] >> 0x19);
      display_id_2 = (byte)(stream_metadata[0] >> 0x12) & 0x7f;
      display_id_3 = (byte)(stream_metadata[0] >> 0xb) & 0x7f;
      panel_id = (byte)(stream_metadata[0] >> 5) & 0x3f;
      control_bits = (byte)(stream_metadata[0] >> 2) & 7;
    }
    previous_metadata = stream_metadata[0];
  }
  FUN_8002cd24();
  layout_mode = *display_state;
  if ((((((1 < layout_mode) && (layout_mode != 7)) && (layout_mode != 10)) && (layout_mode != 9)) ||
      (*(char *)(iGp000002ec + 0x39c) == '\x01')) && (display_enabled == '\x01')) {
    if (*display_state == 9) {
      packet_cursor = FUN_8002d330(ordering_table,packet_cursor);
    }
    else if (*display_state == 10) {
      packet_cursor = FUN_8002d10c(ordering_table,packet_cursor);
    }
    else {
      packet_cursor = FUN_8002ce70(ordering_table,packet_cursor);
    }
  }
  return packet_cursor;
}

/* reviewed. Command 0x37 uses this replacement. After the cancel check, state 30 (0x1e) forces selector 4 for lookup and return. */

int resident_lwt_music_play_selector_80025178(int selector)

{
  ushort requested_stream;
  ushort current_stream;
  
  if (selector == 0xff) {
    resident_cd_cancel_streams_8002c71c(0);
  }
  else {
    if (DAT_800bf65c == '\x1e') {
      selector = 4;
    }
    requested_stream = *(ushort *)(&PTR_DAT_800b2334)[selector];
    current_stream = resident_cd_current_8002cad0();
    if ((requested_stream & 0x7ff) != (current_stream & 0x7ff)) {
      resident_cd_cancel_streams_8002c71c(0);
      resident_cd_request_stream_8002c8d8((&PTR_DAT_800b2334)[selector],0,0);
    }
  }
  return selector;
}


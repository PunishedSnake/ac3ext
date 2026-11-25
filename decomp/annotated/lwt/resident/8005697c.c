/* reviewed. Selector 255 cancels playback. Compare the low 11 stream-ID bits before restarting. Return the selector to the caller. */

int resident_music_play_selector_8005697c(int selector)

{
  ushort requested_stream;
  ushort current_stream;
  
  if (selector == 0xff) {
    resident_cd_cancel_streams_8002c71c(0);
    selector = 0xff;
  }
  else {
    requested_stream = *(ushort *)(&PTR_DAT_800b2334)[selector];
    current_stream = resident_cd_current_8002cad0();
    if ((requested_stream & 0x7ff) != (current_stream & 0x7ff)) {
      resident_cd_cancel_streams_8002c71c(0);
      resident_cd_request_stream_8002c8d8((&PTR_DAT_800b2334)[selector],0,0);
    }
  }
  return selector;
}


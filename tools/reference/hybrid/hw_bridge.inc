// generated: PsyQ-level services -> upstream PS1 machine model
#ifndef AC3_OWN_MACHINE
u32 psx_vsync(s32 mode) { return g_machine->vsync(mode); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_get_rcnt(u32 spec) { return g_machine->get_rcnt(spec); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_reset_callback(void) { return g_machine->reset_callback(); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_set_rcnt(u32 spec, u32 target, u32 mode) { return g_machine->set_rcnt(spec, target, mode); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_start_rcnt(u32 spec) { return g_machine->start_rcnt(spec); }
#endif
#ifndef AC3_OWN_CD
u32 psx_cd_init(void) { return g_machine->cd_init(); }
#endif
#ifndef AC3_OWN_CD
u32 psx_cd_both_discs(void) { return g_machine->cd_both_discs(); }
#endif
#ifndef AC3_OWN_CD
void psx_cd_pack_follow(u32 number) { g_machine->cd_pack_follow(number); }
#endif
#ifndef AC3_OWN_SPU
void psx_spu_init(void) { g_machine->spu_init(); }
#endif
#ifndef AC3_OWN_SPU
u32 psx_spu_set_reverb_mode_param(u32 attr) { return g_machine->spu_set_reverb_mode_param(attr); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_pad_start_com(void) { return g_machine->pad_start_com(); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_pad_enable_com(u32 mode) { return g_machine->pad_enable_com(mode); }
#endif
#ifndef AC3_OWN_CARD
void psx_init_card(u32 pad_enable) { g_machine->init_card(pad_enable); }
#endif
#ifndef AC3_OWN_CARD
u32 psx_start_card(void) { return g_machine->start_card(); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_dma_callback(u32 ch, u32 fn) { return g_machine->dma_callback(ch, fn); }
#endif
#ifndef AC3_OWN_SPU
void psx_spu_set_reverb_attr(u32 attr) { g_machine->spu_set_reverb_attr(attr); }
#endif
#ifndef AC3_OWN_SPU
void psx_spu_start(void) { g_machine->spu_start(); }
#endif
#ifndef AC3_OWN_SPU
void psx_spu_quit(void) { g_machine->spu_quit(); }
#endif
#ifndef AC3_OWN_SPU
u32 psx_spu_write0(u32 size) { return g_machine->spu_write0(size); }
#endif
#ifndef AC3_OWN_CARD
u32 psx_stop_card(void) { return g_machine->stop_card(); }
#endif
#ifndef AC3_OWN_MACHINE
void psx_deliver_event_hw(u32 cls, u32 spec) { g_machine->deliver_event_hw(cls, spec); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_vsync_callback(u32 fn) { return g_machine->vsync_callback(fn); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_set_intr_mask(u32 mask) { return g_machine->set_intr_mask(mask); }
#endif
#ifndef AC3_OWN_MACHINE
void psx_put_disp_env(u32 env) { g_machine->put_disp_env(env); }
#endif
#ifndef AC3_OWN_MACHINE
void psx_put_draw_env(u32 env) { g_machine->put_draw_env(env); }
#endif
#ifndef AC3_OWN_MACHINE
void psx_draw_otag(u32 ot) { g_machine->draw_otag(ot); }
#endif
#ifndef AC3_OWN_MACHINE
void psx_clear_image(u32 rect, u32 r, u32 g, u32 b) { g_machine->clear_image(rect, r, g, b); }
#endif
#ifndef AC3_OWN_MACHINE
void psx_load_image(u32 rect, u32 src) { g_machine->load_image(rect, src); }
#endif
#ifndef AC3_OWN_MACHINE
void psx_store_image(u32 rect, u32 dst) { g_machine->store_image(rect, dst); }
#endif
#ifndef AC3_OWN_MACHINE
void psx_move_image(u32 rect, u32 x, u32 y) { g_machine->move_image(rect, x, y); }
#endif
#ifndef AC3_OWN_MACHINE
void psx_draw_prim(u32 prim) { g_machine->draw_prim(prim); }
#endif
#ifndef AC3_OWN_MACHINE
void psx_reset_graph(u32 mode) { g_machine->reset_graph(mode); }
#endif
#ifndef AC3_OWN_MACHINE
void psx_set_disp_mask(u32 on) { g_machine->set_disp_mask(on); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_pad_get_state(u32 port) { return g_machine->pad_get_state(port); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_pad_info_mode(u32 port, u32 term, u32 offs) { return g_machine->pad_info_mode(port, term, offs); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_pad_info_act(u32 port, u32 act, u32 term) { return g_machine->pad_info_act(port, act, term); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_pad_chk_vsync(void) { return g_machine->pad_chk_vsync(); }
#endif
#ifndef AC3_OWN_SPU
void psx_spu_set_key(s32 on, u32 voices) { g_machine->spu_set_key(on, voices); }
#endif
#ifndef AC3_OWN_SPU
void psx_spu_set_voice_attr(u32 attr) { g_machine->spu_set_voice_attr(attr); }
#endif
#ifndef AC3_OWN_SPU
void psx_spu_set_common_attr(u32 attr) { g_machine->spu_set_common_attr(attr); }
#endif
#ifndef AC3_OWN_SPU
void psx_spu_get_all_keys_status(u32 out) { g_machine->spu_get_all_keys_status(out); }
#endif
#ifndef AC3_OWN_SPU
u32 psx_spu_set_transfer_mode(u32 mode) { return g_machine->spu_set_transfer_mode(mode); }
#endif
#ifndef AC3_OWN_SPU
u32 psx_spu_set_transfer_start_addr(u32 addr) { return g_machine->spu_set_transfer_start_addr(addr); }
#endif
#ifndef AC3_OWN_SPU
u32 psx_spu_write(u32 src, u32 size) { return g_machine->spu_write(src, size); }
#endif
#ifndef AC3_OWN_SPU
u32 psx_spu_is_transfer_completed(u32 flag) { return g_machine->spu_is_transfer_completed(flag); }
#endif
#ifndef AC3_OWN_SPU
u32 psx_spu_set_reverb(s32 on) { return g_machine->spu_set_reverb(on); }
#endif
#ifndef AC3_OWN_SPU
void psx_spu_set_reverb_depth(u32 attr) { g_machine->spu_set_reverb_depth(attr); }
#endif
#ifndef AC3_OWN_SPU
u32 psx_spu_set_reverb_voice(s32 on, u32 voices) { return g_machine->spu_set_reverb_voice(on, voices); }
#endif
#ifndef AC3_OWN_SPU
u32 psx_spu_clear_reverb_work_area(u32 mode) { return g_machine->spu_clear_reverb_work_area(mode); }
#endif
#ifndef AC3_OWN_SPU
u32 psx_spu_read_decoded_data(u32 dst, s32 flag) { return g_machine->spu_read_decoded_data(dst, flag); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_open_event(u32 cls, u32 spec, u32 mode, u32 func) { return g_machine->open_event(cls, spec, mode, func); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_close_event(u32 desc) { return g_machine->close_event(desc); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_enable_event(u32 desc) { return g_machine->enable_event(desc); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_disable_event(u32 desc) { return g_machine->disable_event(desc); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_test_event(u32 desc) { return g_machine->test_event(desc); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_enter_critical_section(void) { return g_machine->enter_critical_section(); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_exit_critical_section(void) { return g_machine->exit_critical_section(); }
#endif
#ifndef AC3_OWN_CARD
u32 psx_card_info(u32 chan) { return g_machine->card_info(chan); }
#endif
#ifndef AC3_OWN_CARD
u32 psx_card_load(u32 chan) { return g_machine->card_load(chan); }
#endif
#ifndef AC3_OWN_CARD
u32 psx_card_clear(u32 chan) { return g_machine->card_clear(chan); }
#endif
#ifndef AC3_OWN_CARD
u32 psx_card_read(u32 chan, u32 frame, u32 dst) { return g_machine->card_read(chan, frame, dst); }
#endif
#ifndef AC3_OWN_CARD
u32 psx_card_write(u32 chan, u32 frame, u32 src) { return g_machine->card_write(chan, frame, src); }
#endif
#ifndef AC3_OWN_CARD
u32 psx_card_chan(void) { return g_machine->card_chan(); }
#endif
#ifndef AC3_OWN_CARD
u32 psx_file_open(u32 path, u32 flags) { return g_machine->file_open(path, flags); }
#endif
#ifndef AC3_OWN_CARD
u32 psx_file_close(u32 fd) { return g_machine->file_close(fd); }
#endif
#ifndef AC3_OWN_CARD
u32 psx_file_lseek(u32 fd, u32 off, u32 whence) { return g_machine->file_lseek(fd, off, whence); }
#endif
#ifndef AC3_OWN_CARD
u32 psx_file_read(u32 fd, u32 dst, u32 n) { return g_machine->file_read(fd, dst, n); }
#endif
#ifndef AC3_OWN_CARD
u32 psx_file_write(u32 fd, u32 src, u32 n) { return g_machine->file_write(fd, src, n); }
#endif
#ifndef AC3_OWN_CARD
u32 psx_first_file(u32 path, u32 out) { return g_machine->first_file(path, out); }
#endif
#ifndef AC3_OWN_CARD
u32 psx_next_file(u32 out) { return g_machine->next_file(out); }
#endif
#ifndef AC3_OWN_CD
u32 psx_cd_control(u32 com, u32 param, u32 result) { return g_machine->cd_control(com, param, result); }
#endif
#ifndef AC3_OWN_CD
u32 psx_cd_control_b(u32 com, u32 param, u32 result) { return g_machine->cd_control_b(com, param, result); }
#endif
#ifndef AC3_OWN_CD
u32 psx_cd_control_f(u32 com, u32 param) { return g_machine->cd_control_f(com, param); }
#endif
#ifndef AC3_OWN_CD
u32 psx_cd_sync(u32 mode, u32 result) { return g_machine->cd_sync(mode, result); }
#endif
#ifndef AC3_OWN_CD
u32 psx_cd_get_sector(u32 dst, u32 words) { return g_machine->cd_get_sector(dst, words); }
#endif
#ifndef AC3_OWN_CD
u32 psx_cd_ready_callback(u32 fn) { return g_machine->cd_ready_callback(fn); }
#endif
#ifndef AC3_OWN_CD
u32 psx_cd_sync_callback(u32 fn) { return g_machine->cd_sync_callback(fn); }
#endif
#ifndef AC3_OWN_CD
u32 psx_cd_data_callback(u32 fn) { return g_machine->cd_data_callback(fn); }
#endif
#ifndef AC3_OWN_CD
u32 psx_cd_search_file(u32 fp, u32 name) { return g_machine->cd_search_file(fp, name); }
#endif
#ifndef AC3_OWN_CD
s32 psx_cd_pos_to_int(u32 loc) { return g_machine->cd_pos_to_int(loc); }
#endif
#ifndef AC3_OWN_CD
u32 psx_cd_int_to_pos(s32 lba, u32 loc) { return g_machine->cd_int_to_pos(lba, loc); }
#endif
#ifndef AC3_OWN_CD
u32 psx_cd_read(u32 sectors, u32 dst, u32 mode) { return g_machine->cd_read(sectors, dst, mode); }
#endif
#ifndef AC3_OWN_CD
u32 psx_cd_read_sync(u32 mode, u32 result) { return g_machine->cd_read_sync(mode, result); }
#endif
#ifndef AC3_OWN_CD
u32 psx_cd_reset(u32 mode) { return g_machine->cd_reset(mode); }
#endif
#ifndef AC3_OWN_CD
u32 psx_cd_mix(u32 vol) { return g_machine->cd_mix(vol); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_dec_dct_out_sync(u32 mode) { return g_machine->dec_dct_out_sync(mode); }
#endif
#ifndef AC3_OWN_MDEC
u32 psx_dec_dct_reset(u32 mode) { return g_machine->dec_dct_reset(mode); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_dec_dct_in(u32 buf, u32 mode) { return g_machine->dec_dct_in(buf, mode); }
#endif
#ifndef AC3_OWN_MDEC
u32 psx_dec_dct_out(u32 dst, u32 words) { return g_machine->dec_dct_out(dst, words); }
#endif
#ifndef AC3_OWN_MDEC
u32 psx_dec_dct_in_callback(u32 fn) { return g_machine->dec_dct_in_callback(fn); }
#endif
#ifndef AC3_OWN_MDEC
u32 psx_dec_dct_out_callback(u32 fn) { return g_machine->dec_dct_out_callback(fn); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_stop_callback(void) { return g_machine->stop_callback(); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_restart_callback(void) { return g_machine->restart_callback(); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_check_callback(void) { return g_machine->check_callback(); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_interrupt_callback(u32 arg0, u32 arg1) { return g_machine->interrupt_callback(arg0, arg1); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_vsync_callbacks(u32 arg0, u32 arg1) { return g_machine->vsync_callbacks(arg0, arg1); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_get_intr_mask(void) { return g_machine->get_intr_mask(); }
#endif
#ifndef AC3_OWN_MACHINE
u32 psx_wait_event(u32 arg0) { return g_machine->wait_event(arg0); }
#endif
#ifndef AC3_OWN_CD
u32 psx_cd_ready(u32 arg0, u32 arg1) { return g_machine->cd_ready(arg0, arg1); }
#endif
#ifndef AC3_OWN_CD
u32 psx_cd_ready_raw(u32 arg0) { return g_machine->cd_ready_raw(arg0); }
#endif
#ifndef AC3_OWN_SPU
u32 psx_spu_fset_rxx(u32 reg, u32 arg1, u32 arg2) { return g_machine->spu_fset_rxx(reg, arg1, arg2); }
#endif
#ifndef AC3_OWN_SPU
u32 psx_spu_is_in_allocate_area(u32 arg0) { return g_machine->spu_is_in_allocate_area(arg0); }
#endif
#ifndef AC3_OWN_SPU
u32 psx_spu_rget_all_keys_status(s32 arg0, s32 arg1, u32 arg2) { return g_machine->spu_rget_all_keys_status(arg0, arg1, arg2); }
#endif
#ifndef AC3_OWN_MACHINE
void psx_get_draw_env(u32 arg0) { g_machine->get_draw_env(arg0); }
#endif
#ifndef AC3_OWN_MACHINE
void psx_get_disp_env(u32 arg0) { g_machine->get_disp_env(arg0); }
#endif
#ifndef AC3_OWN_MDEC
u32 psx_dec_dct_put_env(u32 arg0) { return g_machine->dec_dct_put_env(arg0); }
#endif

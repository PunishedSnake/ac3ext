/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 8009c0a4 */
/* upstream candidate. indirect call expression */


void resident_pad_xfer_step_8009c0a4(int param_1)

{
  code **ppcVar1;
  int iVar2;
  
  ppcVar1 = (code **)(&PTR_FUN_800b470c + DAT_800b46c8);
  DAT_800b46c8 = DAT_800b46c8 + 1;
  iVar2 = (**ppcVar1)();
  if (iVar2 < 0) {
    (*DAT_800b4684)();
  }
  else {
    if ((DAT_800b46c8 != 0) && ((DAT_800b46c8 != 3 || (**(char **)(param_1 + 0x3c) != -0x80)))) {
      resident_pad_wait_set_8009e8f0(0x3c);
      iVar2 = resident_entry_8009c61c();
      if (iVar2 == 0) {
        (*DAT_800b4684)(0xfffffffd);
      }
    }
    if (4 < DAT_800b46c8) {
      DAT_800b46c8 = DAT_800b46c8 + -1;
    }
  }
  return;
}



/* 8009c194 */
/* upstream candidate. loop / visible returns 0xffffffec */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint resident_pad_sio_next_8009c194(int param_1,int param_2)

{
  byte bVar1;
  ushort uVar2;
  byte bVar3;
  uint *puVar4;
  byte *pbVar5;
  int iVar6;
  uint uVar7;
  short sVar8;
  
  puVar4 = DAT_800b46e4;
  bVar3 = (byte)param_2;
  if (param_2 < 0) {
    bVar1 = *DAT_800b46e8;
    *(undefined *)(param_1 + 0x44) = 0xff;
    *(undefined *)(param_1 + 0x45) = 1;
    **(byte **)(param_1 + 0x40) = ~bVar3;
    uVar2 = *(ushort *)(DAT_800b46e8 + 4);
    while ((uVar2 & 1) == 0) {
      uVar2 = *(ushort *)(DAT_800b46e8 + 4);
    }
    do {
      iVar6 = resident_pad_wait_over_8009e910();
    } while (iVar6 == 0);
    *DAT_800b46e8 = ~bVar3;
  }
  else {
    sVar8 = 0x88;
    if (((int)(uint)**(byte **)(param_1 + 0x3c) >> 4 == 8) && (8 < *(byte *)(param_1 + 0x44))) {
      sVar8 = 0x22;
    }
    _DAT_800c7e98 = (uint)_DAT_1f801120;
    uVar2 = *(ushort *)(DAT_800b46e8 + 4);
    _DAT_800c7e9c = 0x1ae;
    while ((uVar2 & 2) == 0) {
      uVar2 = *(ushort *)(DAT_800b46e8 + 4);
    }
    bVar1 = *DAT_800b46e8;
    *(short *)(DAT_800b46e8 + 0xe) = sVar8;
    uVar7 = *puVar4;
    while ((uVar7 & 0x80) == 0) {
      iVar6 = resident_pad_wait_over_8009e910();
      if (iVar6 != 0) {
        return 0xffffffec;
      }
      uVar7 = *DAT_800b46e4;
    }
    *DAT_800b46e8 = bVar3;
    pbVar5 = DAT_800b46e8;
    if (sVar8 == 0x22) {
      *DAT_800b46e4 = 0xffffff7f;
      *(ushort *)(pbVar5 + 10) = *(ushort *)(pbVar5 + 10) | 0x10;
    }
    *(char *)(param_1 + 0x45) = *(char *)(param_1 + 0x45) + '\x01';
    *(byte *)(*(int *)(param_1 + 0x3c) + (uint)*(byte *)(param_1 + 0x44)) = bVar1;
    *(char *)(param_1 + 0x44) = *(char *)(param_1 + 0x44) + '\x01';
  }
  return (uint)bVar1;
}



/* 8009c3a4 */
/* upstream candidate. loop / visible returns 0xfffffffe */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint resident_pad_sio_first_8009c3a4(int param_1,byte param_2)

{
  byte bVar1;
  byte *pbVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  undefined2 uVar6;
  
  uVar6 = 0x88;
  if (((int)(uint)**(byte **)(param_1 + 0x3c) >> 4 == 8) && (8 < *(byte *)(param_1 + 0x44))) {
    uVar6 = 0x22;
  }
  do {
  } while ((*(ushort *)(DAT_800b46e8 + 4) & 2) == 0);
  resident_pad_wait_set_8009e8f0(400);
  bVar1 = *DAT_800b46e8;
  uVar3 = (uint)bVar1;
  if ((*(char *)(param_1 + 0x44) == '\0') && ((int)uVar3 >> 4 == 8)) {
    *(undefined2 *)(DAT_800b46e8 + 0xe) = 0x22;
  }
  else {
    *(undefined2 *)(DAT_800b46e8 + 0xe) = uVar6;
  }
  uVar4 = *DAT_800b46e4;
  while( true ) {
    if ((uVar4 & 0x80) != 0) {
      if ((*(char *)(param_1 + 0xe8) != '\b') && (DAT_800b46c8 == 2)) {
        resident_pad_wait_set_8009e8f0(0x3c);
        do {
          iVar5 = resident_pad_wait_over_8009e910();
        } while (iVar5 == 0);
      }
      *DAT_800b46e8 = param_2;
      pbVar2 = DAT_800b46e8;
      if ((DAT_800b46c8 == 3) && (uVar3 == 0x80)) {
        *DAT_800b46e4 = 0xffffff7f;
        *(ushort *)(pbVar2 + 10) = *(ushort *)(pbVar2 + 10) | 0x10;
      }
      *(char *)(param_1 + 0x45) = *(char *)(param_1 + 0x45) + '\x01';
      if (*(char *)(param_1 + 0x44) != -1) {
        *(byte *)(*(int *)(param_1 + 0x3c) + (uint)*(byte *)(param_1 + 0x44)) = bVar1;
      }
      *(char *)(param_1 + 0x44) = *(char *)(param_1 + 0x44) + '\x01';
      return uVar3;
    }
    uVar4 = (uint)_DAT_1f801120;
    if (uVar4 < _DAT_800c7e98) {
      if (_DAT_1f801128 == 0) {
        uVar4 = uVar4 + 0x10000;
      }
      else {
        uVar4 = _DAT_1f801128 + uVar4;
      }
    }
    uVar4 = uVar4 - _DAT_800c7e98;
    if ((_DAT_1f801124 & 0x200) == 0) {
      uVar4 = uVar4 >> 3;
    }
    if (_DAT_800c7e9c <= uVar4) break;
    uVar4 = *DAT_800b46e4;
  }
  return 0xfffffffe;
}



/* 8009c61c */
/* unresolved. loop / visible returns 1, 0 */


undefined4 resident_entry_8009c61c(void)

{
  ushort uVar1;
  int iVar2;
  
  iVar2 = DAT_800b46e8;
  *DAT_800b46e4 = 0xffffff7f;
  uVar1 = *(ushort *)(iVar2 + 4);
  while( true ) {
    if ((uVar1 & 0x80) == 0) {
      *(ushort *)(DAT_800b46e8 + 10) = *(ushort *)(DAT_800b46e8 + 10) | 0x10;
      return 1;
    }
    iVar2 = resident_pad_wait_over_8009e910();
    if (iVar2 != 0) break;
    uVar1 = *(ushort *)(DAT_800b46e8 + 4);
  }
  return 0;
}



/* 8009c6ac */
/* unresolved. loop */


void resident_entry_8009c6ac(void)

{
  do {
  } while ((*(ushort *)(DAT_800b46e8 + 4) & 2) == 0);
  return;
}



/* 8009c6e0 */
/* upstream candidate. indirect call expression */


void resident_pad_xfer_start_8009c6e0(int param_1)

{
  DAT_800b4704 = (*DAT_800b469c)();
  **(undefined **)(param_1 + 0x3c) = 0;
  resident_pad_sio_next_8009c194(param_1,0xfffffffe);
  return;
}



/* 8009c728 */
/* upstream candidate. indirect call expression */


void resident_pad_xfer_command_8009c728(int param_1)

{
  undefined uVar1;
  
  if ((DAT_800b46c4 == DAT_800b46d4) && (DAT_800b46c0 != 0)) {
    (*DAT_800b46b4)();
    (*DAT_800b46b0)();
  }
  if (DAT_800b4704 != 0) {
    (*DAT_800b469c)(*(undefined4 *)(param_1 + 0xc));
    (*DAT_800b469c)(*(int *)(param_1 + 0xc) + 0xf0);
  }
  if (*(char *)(param_1 + 0x37) == '\0') {
    uVar1 = 0x42;
  }
  else {
    uVar1 = *(undefined *)(param_1 + 0x37);
  }
  resident_pad_sio_first_8009c3a4(param_1,uVar1);
  return;
}



/* 8009c738 */
/* unresolved. indirect call expression */


void resident_entry_8009c738(int param_1)

{
  int in_v0;
  int in_v1;
  undefined uVar1;
  
  if ((in_v1 == in_v0) && (DAT_800b46c0 != 0)) {
    (*DAT_800b46b4)();
    (*DAT_800b46b0)();
  }
  if (DAT_800b4704 != 0) {
    (*DAT_800b469c)(*(undefined4 *)(param_1 + 0xc));
    (*DAT_800b469c)(*(int *)(param_1 + 0xc) + 0xf0);
  }
  if (*(char *)(param_1 + 0x37) == '\0') {
    uVar1 = 0x42;
  }
  else {
    uVar1 = *(undefined *)(param_1 + 0x37);
  }
  resident_pad_sio_first_8009c3a4(param_1,uVar1);
  return;
}



/* 8009c800 */
/* upstream candidate. indirect call expression */


uint resident_pad_xfer_id_8009c800(int param_1)

{
  uint uVar1;
  uint uVar2;
  undefined4 uVar3;
  
  if (DAT_800b4704 != 0) {
    (*DAT_800b469c)(*(int *)(param_1 + 0xc) + 0x1e0);
    (*DAT_800b469c)(*(int *)(param_1 + 0xc) + 0x2d0);
  }
  uVar3 = 0;
  if (*(char *)(param_1 + 0x37) == '\0') {
    uVar3 = DAT_800b46d0;
  }
  uVar1 = resident_pad_sio_first_8009c3a4(param_1,uVar3);
  if (-1 < (int)uVar1) {
    uVar2 = uVar1 & 0xf;
    DAT_800b46fc = uVar2 << 1;
    uVar1 = 0;
    if (uVar2 == 0) {
      DAT_800b46fc = 0x20;
      uVar1 = 0;
    }
  }
  return uVar1;
}



/* 8009c808 */
/* unresolved. indirect call expression */


uint resident_entry_8009c808(int param_1)

{
  int in_v0;
  uint uVar1;
  uint uVar2;
  undefined4 uVar3;
  
  if (in_v0 != 0) {
    (*DAT_800b469c)(*(int *)(param_1 + 0xc) + 0x1e0);
    (*DAT_800b469c)(*(int *)(param_1 + 0xc) + 0x2d0);
  }
  uVar3 = 0;
  if (*(char *)(param_1 + 0x37) == '\0') {
    uVar3 = DAT_800b46d0;
  }
  uVar1 = resident_pad_sio_first_8009c3a4(param_1,uVar3);
  if (-1 < (int)uVar1) {
    uVar2 = uVar1 & 0xf;
    DAT_800b46fc = uVar2 << 1;
    uVar1 = 0;
    if (uVar2 == 0) {
      DAT_800b46fc = 0x20;
      uVar1 = 0;
    }
  }
  return uVar1;
}



/* 8009c8ac */
/* upstream candidate. indirect call expression */


int resident_pad_xfer_ready_8009c8ac(int param_1)

{
  undefined uVar1;
  int iVar2;
  int iVar3;
  
  DAT_800b4708 = 0;
  if ((DAT_800b46d0 != 0) && (**(byte **)(param_1 + 0x3c) >> 4 == 8)) {
    DAT_800b4708 = (uint)(*(char *)(param_1 + 0x37) == '\0');
  }
  if (DAT_800b4708 == 0) {
    (*DAT_800b4690)(param_1);
  }
  uVar1 = (*DAT_800b468c)(param_1,DAT_800b4708);
  iVar2 = resident_pad_sio_first_8009c3a4(param_1,uVar1);
  iVar3 = iVar2;
  if (((iVar2 != 0x5a) && (iVar2 != 0)) && (iVar3 = -4, iVar2 < 0)) {
    iVar3 = iVar2;
  }
  return iVar3;
}



/* 8009c970 */
/* upstream candidate. loop / indirect call expression / visible returns -3, 0 */


int resident_pad_xfer_data_8009c970(int param_1)

{
  byte bVar1;
  int iVar2;
  undefined uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  
  if (DAT_800b4708 != 0) {
    (*DAT_800b4690)();
  }
  iVar2 = DAT_800b4708;
  iVar5 = -1;
  if (DAT_800b4708 != 0) {
    iVar6 = -0xf0;
    do {
      DAT_800b46fc = DAT_800b46fc + -1;
      if (DAT_800b46fc < 1) break;
      if (-1 < iVar5) {
        (*DAT_800b4690)(*(int *)(param_1 + 0xc) + iVar6);
      }
      uVar3 = (*DAT_800b468c)(param_1,1);
      iVar4 = resident_pad_sio_first_8009c3a4(param_1,uVar3);
      if (iVar4 < 0) {
        return iVar4;
      }
      resident_pad_wait_set_8009e8f0(0x3c);
      iVar4 = resident_entry_8009c61c();
      iVar5 = iVar5 + 1;
      if (iVar4 == 0) {
        return -3;
      }
      iVar6 = iVar6 + 0xf0;
    } while (iVar5 < 4);
  }
  iVar5 = 0;
  if (1 < DAT_800b46fc) {
    piVar7 = (int *)(&DAT_800b46dc + (uint)(DAT_800b46c4 == 0) * 4);
    iVar6 = (uint)(DAT_800b46c4 == 0) * 0xf0;
    do {
      iVar4 = *piVar7;
      if (iVar4 < 0) break;
      if (0 < iVar4) {
        iVar5 = *(int *)(iVar6 + DAT_800b46b8 + 0xc) + iVar4 * 0xf0 + -0xf0;
        (*DAT_800b46a4)(iVar5);
      }
      iVar4 = *piVar7;
      if (iVar4 == 3) {
        (*DAT_800b46a4)(iVar5 + -0xf0);
        iVar4 = 1;
LAB_8009cb88:
        *piVar7 = iVar4;
      }
      else if (iVar4 < 4) {
        if ((iVar4 < 2) && (-1 < iVar4)) {
          iVar5 = DAT_800b46b8 + iVar6;
          (*DAT_800b46a4)(iVar5);
          (*DAT_800b46a8)(iVar5);
          iVar4 = -1;
          goto LAB_8009cb88;
        }
      }
      else if (iVar4 == 4) {
        *piVar7 = 3;
      }
      uVar3 = (*DAT_800b468c)(param_1,iVar2);
      iVar4 = resident_pad_sio_next_8009c194(param_1,uVar3);
      if (iVar4 < 0) {
        return iVar4;
      }
      resident_pad_wait_set_8009e8f0(0x3c);
      iVar4 = resident_entry_8009c61c();
      if (iVar4 == 0) {
        return -3;
      }
      DAT_800b46fc = DAT_800b46fc + -1;
    } while (1 < DAT_800b46fc);
  }
  while( true ) {
    DAT_800b46fc = DAT_800b46fc + -1;
    if (DAT_800b46fc < 1) {
      resident_entry_8009c6ac();
      bVar1 = *(byte *)(param_1 + 0x44);
      *(byte *)(param_1 + 0x44) = bVar1 + 1;
      *(undefined *)((uint)bVar1 + *(int *)(param_1 + 0x3c)) = *DAT_800b4700;
      (*DAT_800b4684)(0);
      return 0;
    }
    uVar3 = (*DAT_800b468c)(param_1,iVar2);
    iVar5 = resident_pad_sio_next_8009c194(param_1,uVar3);
    if (iVar5 < 0) break;
    if (*(short *)(DAT_800b4700 + 0xe) != 0x22) {
      resident_pad_wait_set_8009e8f0(0x3c);
      iVar5 = resident_entry_8009c61c();
      if (iVar5 == 0) {
        return -3;
      }
    }
  }
  return iVar5;
}



/* 8009c978 */
/* unresolved. loop / indirect call expression / visible returns -3, 0 */


int resident_entry_8009c978(int param_1)

{
  byte bVar1;
  int iVar2;
  undefined uVar3;
  int in_v0;
  int iVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  
  if (in_v0 != 0) {
    (*DAT_800b4690)();
  }
  iVar2 = DAT_800b4708;
  iVar5 = -1;
  if (DAT_800b4708 != 0) {
    iVar6 = -0xf0;
    do {
      DAT_800b46fc = DAT_800b46fc + -1;
      if (DAT_800b46fc < 1) break;
      if (-1 < iVar5) {
        (*DAT_800b4690)(*(int *)(param_1 + 0xc) + iVar6);
      }
      uVar3 = (*DAT_800b468c)(param_1,1);
      iVar4 = resident_pad_sio_first_8009c3a4(param_1,uVar3);
      if (iVar4 < 0) {
        return iVar4;
      }
      resident_pad_wait_set_8009e8f0(0x3c);
      iVar4 = resident_entry_8009c61c();
      iVar5 = iVar5 + 1;
      if (iVar4 == 0) {
        return -3;
      }
      iVar6 = iVar6 + 0xf0;
    } while (iVar5 < 4);
  }
  iVar5 = 0;
  if (1 < DAT_800b46fc) {
    piVar7 = (int *)(&DAT_800b46dc + (uint)(DAT_800b46c4 == 0) * 4);
    iVar6 = (uint)(DAT_800b46c4 == 0) * 0xf0;
    do {
      iVar4 = *piVar7;
      if (iVar4 < 0) break;
      if (0 < iVar4) {
        iVar5 = *(int *)(iVar6 + DAT_800b46b8 + 0xc) + iVar4 * 0xf0 + -0xf0;
        (*DAT_800b46a4)(iVar5);
      }
      iVar4 = *piVar7;
      if (iVar4 == 3) {
        (*DAT_800b46a4)(iVar5 + -0xf0);
        iVar4 = 1;
LAB_8009cb88:
        *piVar7 = iVar4;
      }
      else if (iVar4 < 4) {
        if ((iVar4 < 2) && (-1 < iVar4)) {
          iVar5 = DAT_800b46b8 + iVar6;
          (*DAT_800b46a4)(iVar5);
          (*DAT_800b46a8)(iVar5);
          iVar4 = -1;
          goto LAB_8009cb88;
        }
      }
      else if (iVar4 == 4) {
        *piVar7 = 3;
      }
      uVar3 = (*DAT_800b468c)(param_1,iVar2);
      iVar4 = resident_pad_sio_next_8009c194(param_1,uVar3);
      if (iVar4 < 0) {
        return iVar4;
      }
      resident_pad_wait_set_8009e8f0(0x3c);
      iVar4 = resident_entry_8009c61c();
      if (iVar4 == 0) {
        return -3;
      }
      DAT_800b46fc = DAT_800b46fc + -1;
    } while (1 < DAT_800b46fc);
  }
  while( true ) {
    DAT_800b46fc = DAT_800b46fc + -1;
    if (DAT_800b46fc < 1) {
      resident_entry_8009c6ac();
      bVar1 = *(byte *)(param_1 + 0x44);
      *(byte *)(param_1 + 0x44) = bVar1 + 1;
      *(undefined *)((uint)bVar1 + *(int *)(param_1 + 0x3c)) = *DAT_800b4700;
      (*DAT_800b4684)(0);
      return 0;
    }
    uVar3 = (*DAT_800b468c)(param_1,iVar2);
    iVar5 = resident_pad_sio_next_8009c194(param_1,uVar3);
    if (iVar5 < 0) break;
    if (*(short *)(DAT_800b4700 + 0xe) != 0x22) {
      resident_pad_wait_set_8009e8f0(0x3c);
      iVar5 = resident_entry_8009c61c();
      if (iVar5 == 0) {
        return -3;
      }
    }
  }
  return iVar5;
}



/* 8009cd10 */
/* upstream candidate. body: FUN_8009bc4c(); return; */


/* Possible ATOI_1.OBJ/atol
   Possible D2_001.OBJ/DsClose
   Possible D2_003.OBJ/DsShellOpen
   Possible D3_004.OBJ/DsDataSync
   Possible PADSTOP.OBJ/PadStop
   Possible SSNOFF.OBJ/SsSetNoiseOff
   Possible SSQUIT.OBJ/SsQuit
   Possible GS_106.OBJ/GsSetProjection
   Possible S_008.OBJ/CdFlush
   Possible S_012.OBJ/CdSync
   Possible S_013.OBJ/CdReady
   Possible S_024.OBJ/CdDataSync */

void resident_pad_chk_vsync_api_8009cd10(void)

{
  resident_entry_8009bc4c();
  return;
}



/* 8009cd30 */
/* upstream candidate. invokes PadStartCom / body: PadStartCom(); return; */


/* Possible ATOI_1.OBJ/atol
   Possible D2_001.OBJ/DsClose
   Possible D2_003.OBJ/DsShellOpen
   Possible D3_004.OBJ/DsDataSync
   Possible PADSTOP.OBJ/PadStop
   Possible SSNOFF.OBJ/SsSetNoiseOff
   Possible SSQUIT.OBJ/SsQuit
   Possible GS_106.OBJ/GsSetProjection
   Possible S_008.OBJ/CdFlush
   Possible S_012.OBJ/CdSync
   Possible S_013.OBJ/CdReady
   Possible S_024.OBJ/CdDataSync */

void resident_pad_start_com_api_8009cd30(void)

{
  PadStartCom();
  return;
}



/* 8009cd50 */
/* upstream candidate. invokes PadStopCom / body: PadStopCom(); return; */


/* Possible ATOI_1.OBJ/atol
   Possible D2_001.OBJ/DsClose
   Possible D2_003.OBJ/DsShellOpen
   Possible D3_004.OBJ/DsDataSync
   Possible PADSTOP.OBJ/PadStop
   Possible SSNOFF.OBJ/SsSetNoiseOff
   Possible SSQUIT.OBJ/SsQuit
   Possible GS_106.OBJ/GsSetProjection
   Possible S_008.OBJ/CdFlush
   Possible S_012.OBJ/CdSync
   Possible S_013.OBJ/CdReady
   Possible S_024.OBJ/CdDataSync */

void resident_pad_stop_com_api_8009cd50(void)

{
  PadStopCom();
  return;
}



/* 8009cd70 */
/* unresolved. Purpose unresolved */


bool resident_entry_8009cd70(int param_1)

{
  bool bVar1;
  
  if (DAT_800b46d0 == 0) {
    bVar1 = false;
  }
  else {
    bVar1 = *(char *)((param_1 >> 4) * 0xf0 + DAT_800b46b8 + 0xe8) == '\b';
  }
  return bVar1;
}



/* 8009cdbc */
/* unresolved. indirect call expression / visible returns 1, 4 */


undefined resident_entry_8009cdbc(void)

{
  byte bVar1;
  int iVar2;
  
  iVar2 = (*DAT_800b4698)();
  if ((((*(char *)(iVar2 + 0x37) != '\0') || (*(char *)(iVar2 + 0x38) != '\0')) ||
      ((iVar2 != *(int *)(iVar2 + 0x10) && (*(char *)(iVar2 + 0x39) != '\0')))) ||
     (**(char **)(iVar2 + 0x30) != '\0')) {
    bVar1 = *(byte *)(iVar2 + 0x49);
    if (bVar1 == 3) {
      return 1;
    }
    if (bVar1 < 4) {
      if (bVar1 == 2) {
        return 1;
      }
    }
    else if (bVar1 == 6) {
      return 4;
    }
  }
  return *(undefined *)(iVar2 + 0x49);
}



/* 8009cdc4 */
/* unresolved. indirect call expression / visible returns 1, 4 */


undefined resident_entry_8009cdc4(void)

{
  byte bVar1;
  code *in_v0;
  int iVar2;
  
  iVar2 = (*in_v0)();
  if ((((*(char *)(iVar2 + 0x37) != '\0') || (*(char *)(iVar2 + 0x38) != '\0')) ||
      ((iVar2 != *(int *)(iVar2 + 0x10) && (*(char *)(iVar2 + 0x39) != '\0')))) ||
     (**(char **)(iVar2 + 0x30) != '\0')) {
    bVar1 = *(byte *)(iVar2 + 0x49);
    if (bVar1 == 3) {
      return 1;
    }
    if (bVar1 < 4) {
      if (bVar1 == 2) {
        return 1;
      }
    }
    else if (bVar1 == 6) {
      return 4;
    }
  }
  return *(undefined *)(iVar2 + 0x49);
}



/* 8009ce88 */
/* unresolved. indirect call expression */


uint resident_entry_8009ce88(undefined4 param_1,int param_2,int param_3)

{
  int *piVar1;
  uint uVar2;
  
  piVar1 = (int *)(*DAT_800b4698)();
  if (param_2 == 3) {
    uVar2 = (uint)*(byte *)(piVar1 + 0x39);
  }
  else if (param_2 < 4) {
    if (param_2 == 1) {
      uVar2 = (uint)*(byte *)(piVar1 + 0x3a);
    }
    else {
      uVar2 = 0;
      if (param_2 == 2) {
        uVar2 = (uint)*(ushort *)((int)piVar1 + 0xe6);
      }
    }
  }
  else if (param_2 == 4) {
    if (param_3 < 0) {
      uVar2 = (uint)*(byte *)((int)piVar1 + 0xe3);
    }
    else if (param_3 < (int)(uint)*(byte *)((int)piVar1 + 0xe3)) {
      uVar2 = (uint)*(ushort *)(param_3 * 2 + *piVar1);
    }
    else {
      uVar2 = 0;
    }
  }
  else {
    uVar2 = 0;
    if (param_2 == 100) {
      uVar2 = piVar1[0x13];
    }
  }
  return uVar2;
}



/* 8009ce90 */
/* unresolved. indirect call expression */


uint resident_entry_8009ce90(undefined4 param_1,int param_2,int param_3)

{
  code *in_v0;
  int *piVar1;
  uint uVar2;
  
  piVar1 = (int *)(*in_v0)();
  if (param_2 == 3) {
    uVar2 = (uint)*(byte *)(piVar1 + 0x39);
  }
  else if (param_2 < 4) {
    if (param_2 == 1) {
      uVar2 = (uint)*(byte *)(piVar1 + 0x3a);
    }
    else {
      uVar2 = 0;
      if (param_2 == 2) {
        uVar2 = (uint)*(ushort *)((int)piVar1 + 0xe6);
      }
    }
  }
  else if (param_2 == 4) {
    if (param_3 < 0) {
      uVar2 = (uint)*(byte *)((int)piVar1 + 0xe3);
    }
    else if (param_3 < (int)(uint)*(byte *)((int)piVar1 + 0xe3)) {
      uVar2 = (uint)*(ushort *)(param_3 * 2 + *piVar1);
    }
    else {
      uVar2 = 0;
    }
  }
  else {
    uVar2 = 0;
    if (param_2 == 100) {
      uVar2 = piVar1[0x13];
    }
  }
  return uVar2;
}



/* 8009cf80 */
/* unresolved. switch dispatch / indirect call expression */


undefined resident_entry_8009cf80(undefined4 param_1,int param_2,undefined4 param_3)

{
  undefined uVar1;
  int iVar2;
  undefined *puVar3;
  
  iVar2 = (*DAT_800b4698)();
  if (param_2 < 0) {
    uVar1 = *(undefined *)(iVar2 + 0xe9);
  }
  else {
    if (param_2 < (int)(uint)*(byte *)(iVar2 + 0xe9)) {
      puVar3 = (undefined *)(*(int *)(iVar2 + 4) + param_2 * 5);
      switch(param_3) {
      case 1:
        return *puVar3;
      case 2:
        return puVar3[1];
      case 3:
        return puVar3[2];
      case 4:
        return puVar3[3];
      case 5:
        return puVar3[4];
      }
    }
    uVar1 = 0;
  }
  return uVar1;
}



/* 8009cf88 */
/* unresolved. switch dispatch / indirect call expression */


undefined resident_entry_8009cf88(undefined4 param_1,int param_2,undefined4 param_3)

{
  undefined uVar1;
  code *in_v0;
  int iVar2;
  undefined *puVar3;
  
  iVar2 = (*in_v0)();
  if (param_2 < 0) {
    uVar1 = *(undefined *)(iVar2 + 0xe9);
  }
  else {
    if (param_2 < (int)(uint)*(byte *)(iVar2 + 0xe9)) {
      puVar3 = (undefined *)(*(int *)(iVar2 + 4) + param_2 * 5);
      switch(param_3) {
      case 1:
        return *puVar3;
      case 2:
        return puVar3[1];
      case 3:
        return puVar3[2];
      case 4:
        return puVar3[3];
      case 5:
        return puVar3[4];
      }
    }
    uVar1 = 0;
  }
  return uVar1;
}



/* 8009d054 */
/* unresolved. indirect call expression */


byte resident_entry_8009d054(undefined4 param_1,int param_2,int param_3)

{
  byte bVar1;
  int iVar2;
  byte *pbVar3;
  
  iVar2 = (*DAT_800b4698)();
  if (param_2 < 0) {
    bVar1 = *(byte *)(iVar2 + 0xea);
  }
  else if (param_2 < (int)(uint)*(byte *)(iVar2 + 0xea)) {
    pbVar3 = (byte *)(*(int *)(iVar2 + 8) + param_2 * 8);
    if (param_3 < 0) {
      bVar1 = *pbVar3;
    }
    else {
      bVar1 = 0;
      if (param_3 < (int)(uint)*pbVar3) {
        bVar1 = *(byte *)(*(int *)(pbVar3 + 4) + param_3);
      }
    }
  }
  else {
    bVar1 = 0;
  }
  return bVar1;
}



/* 8009d05c */
/* unresolved. indirect call expression */


byte resident_entry_8009d05c(undefined4 param_1,int param_2,int param_3)

{
  byte bVar1;
  code *in_v0;
  int iVar2;
  byte *pbVar3;
  
  iVar2 = (*in_v0)();
  if (param_2 < 0) {
    bVar1 = *(byte *)(iVar2 + 0xea);
  }
  else if (param_2 < (int)(uint)*(byte *)(iVar2 + 0xea)) {
    pbVar3 = (byte *)(*(int *)(iVar2 + 8) + param_2 * 8);
    if (param_3 < 0) {
      bVar1 = *pbVar3;
    }
    else {
      bVar1 = 0;
      if (param_3 < (int)(uint)*pbVar3) {
        bVar1 = *(byte *)(*(int *)(pbVar3 + 4) + param_3);
      }
    }
  }
  else {
    bVar1 = 0;
  }
  return bVar1;
}



/* 8009d0fc */
/* upstream candidate. indirect call expression */


void resident_libpad_set_act_align_8009d0fc(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  uVar1 = (*DAT_800b4698)();
  resident_pad_align_queue_8009da8c(uVar1,param_2);
  return;
}



/* 8009d104 */
/* unresolved. indirect call expression */


void resident_entry_8009d104(undefined4 param_1,undefined4 param_2)

{
  code *in_v0;
  undefined4 uVar1;
  
  uVar1 = (*in_v0)();
  resident_pad_align_queue_8009da8c(uVar1,param_2);
  return;
}



/* 8009d134 */
/* upstream candidate. indirect call expression */


void resident_libpad_set_main_mode_8009d134(undefined4 param_1,undefined param_2,undefined param_3)

{
  undefined4 uVar1;
  
  uVar1 = (*DAT_800b4698)();
  resident_pad_mode_queue_8009dbd8(uVar1,param_2,param_3);
  return;
}



/* 8009d13c */
/* unresolved. indirect call expression */


void resident_entry_8009d13c(undefined4 param_1,undefined param_2,undefined param_3)

{
  code *in_v0;
  undefined4 uVar1;
  
  uVar1 = (*in_v0)();
  resident_pad_mode_queue_8009dbd8(uVar1,param_2,param_3);
  return;
}



/* 8009d17c */
/* upstream candidate. indirect call expression */


void resident_libpad_set_act_8009d17c(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  uVar1 = (*DAT_800b4698)();
  resident_pad_act_set_8009d1d0(uVar1,param_2,param_3);
  return;
}



/* 8009d184 */
/* unresolved. indirect call expression */


void resident_entry_8009d184(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  code *in_v0;
  undefined4 uVar1;
  
  uVar1 = (*in_v0)();
  resident_pad_act_set_8009d1d0(uVar1,param_2,param_3);
  return;
}



/* 8009d1d0 */
/* upstream candidate. body: *(undefined4 *)(param_1 + 0x28) = param_2; *(undefined *)(param_1 + 0x34) = param_3; return; */


void resident_pad_act_set_8009d1d0(int param_1,undefined4 param_2,undefined param_3)

{
  *(undefined4 *)(param_1 + 0x28) = param_2;
  *(undefined *)(param_1 + 0x34) = param_3;
  return;
}



/* 8009d1dc */
/* unresolved. Purpose unresolved */


void resident_entry_8009d1dc(int param_1,undefined param_2,undefined4 param_3,undefined param_4)

{
  *(undefined *)(param_1 + 0x37) = param_2;
  *(undefined4 *)(param_1 + 0x2c) = param_3;
  *(undefined *)(param_1 + 0x36) = param_4;
  return;
}



/* 8009d1ec */
/* unresolved. Purpose unresolved */


void resident_entry_8009d1ec(int param_1)

{
  byte bVar1;
  
  bVar1 = *(byte *)(param_1 + 0x46);
  if (bVar1 == 3) {
    resident_entry_8009dd58(param_1,*(undefined *)(param_1 + 0xe4));
  }
  else if (bVar1 < 4) {
    if (bVar1 == 2) {
      resident_entry_8009dd44();
    }
  }
  else if (bVar1 == 4) {
    resident_entry_8009dd98(param_1,*(undefined *)(param_1 + 0x47));
  }
  return;
}



/* 8009d270 */
/* unresolved. indirect call expression / visible returns 0, 1 */


undefined4 resident_entry_8009d270(int param_1)

{
  byte bVar1;
  undefined uVar2;
  byte bVar3;
  short sVar4;
  int iVar5;
  
  bVar1 = *(byte *)(param_1 + 0x46);
  if (bVar1 == 3) {
    iVar5 = *(int *)(param_1 + 0x3c);
    if (*(char *)(iVar5 + 2) != '\0') {
      return 0;
    }
    if (*(char *)(iVar5 + 3) != '\0') {
      return 0;
    }
    sVar4 = (ushort)*(byte *)(iVar5 + 5) + (ushort)*(byte *)(iVar5 + 4) * 0x100;
    *(short *)(param_1 + 0xe6) = sVar4;
    if (*(short *)(param_1 + 0xee) == sVar4) {
      *(undefined2 *)(param_1 + 0xee) = 0xffff;
      *(undefined *)(param_1 + 0xeb) = 0;
      *(undefined *)(param_1 + 0x47) = 0;
      return 1;
    }
    *(short *)(param_1 + 0xee) = sVar4;
  }
  else if (bVar1 < 4) {
    if (bVar1 != 2) {
      return 1;
    }
    iVar5 = *(int *)(param_1 + 0x3c);
    if (*(char *)(iVar5 + 7) != '\0') {
      return 0;
    }
    if ((((*(char *)(param_1 + 0xe3) == *(char *)(iVar5 + 3)) &&
         (*(char *)(param_1 + 0xe4) == *(char *)(iVar5 + 4))) &&
        (*(char *)(param_1 + 0xe9) == *(char *)(iVar5 + 5))) &&
       (*(char *)(param_1 + 0xea) == *(char *)(iVar5 + 6))) {
      *(undefined2 *)(param_1 + 0xee) = 0;
    }
    else {
      *(undefined2 *)(param_1 + 0xee) = 0xffff;
    }
    *(undefined *)(param_1 + 0xe3) = *(undefined *)(*(int *)(param_1 + 0x3c) + 3);
    uVar2 = *(undefined *)(*(int *)(param_1 + 0x3c) + 4);
    *(undefined2 *)(param_1 + 0xe6) = 0;
    *(undefined *)(param_1 + 0xe4) = uVar2;
    *(undefined *)(param_1 + 0xe9) = *(undefined *)(*(int *)(param_1 + 0x3c) + 5);
    uVar2 = *(undefined *)(*(int *)(param_1 + 0x3c) + 6);
    *(undefined2 *)(param_1 + 0xec) = 0;
    *(undefined *)(param_1 + 0xea) = uVar2;
    if (*(short *)(param_1 + 0xee) == 0) {
      *(undefined *)(param_1 + 0xeb) = 0;
      return 1;
    }
  }
  else {
    if (bVar1 != 4) {
      return 1;
    }
    iVar5 = *(int *)(param_1 + 0x3c);
    if (*(char *)(iVar5 + 2) != '\0') {
      return 0;
    }
    if (*(char *)(iVar5 + 3) != '\0') {
      return 0;
    }
    bVar1 = *(byte *)(iVar5 + 4);
    bVar3 = *(char *)(param_1 + 0x47) + 1;
    *(byte *)(param_1 + 0x47) = bVar3;
    *(ushort *)(param_1 + 0xec) = *(short *)(param_1 + 0xec) + 8 + (bVar1 + 3 & 0x1fc);
    if (*(byte *)(param_1 + 0xea) <= bVar3) {
      iVar5 = resident_entry_8009d4e0(param_1);
      if (iVar5 < 0x81) {
        if (*(short *)(param_1 + 0xee) != *(short *)(param_1 + 0xec)) {
          *(short *)(param_1 + 0xee) = *(short *)(param_1 + 0xec);
          *(undefined *)(param_1 + 0x47) = 0;
          *(undefined2 *)(param_1 + 0xec) = 0;
          return 0;
        }
        *(undefined2 *)(param_1 + 0xee) = 0;
        *(undefined *)(param_1 + 0xeb) = 0;
        *(undefined *)(param_1 + 0x46) = 0xff;
        resident_entry_8009d518(param_1,param_1 + 99);
        *(undefined *)(param_1 + 0x46) = 2;
      }
      else {
        (*DAT_800b4688)(param_1);
        *(undefined *)(param_1 + 0x46) = 0xfe;
        *(undefined *)(param_1 + 0x49) = 2;
      }
    }
  }
  return 0;
}



/* 8009d4e0 */
/* unresolved. body: return ((int)(*(byte *)(param_1 + 0xe3) + 1) >> 1) * 4 + ((uint)*(byte *)(param_1 + 0xe9) * 5 + 3 & 0xffc) + 4 + (uint)*(ushort *)(param_1 + 0xec); */


int resident_entry_8009d4e0(int param_1)

{
  return ((int)(*(byte *)(param_1 + 0xe3) + 1) >> 1) * 4 +
         ((uint)*(byte *)(param_1 + 0xe9) * 5 + 3 & 0xffc) + 4 + (uint)*(ushort *)(param_1 + 0xec);
}



/* 8009d518 */
/* unresolved. indirect call expression / visible returns 0, 1 */


undefined4 resident_entry_8009d518(int *param_1,int param_2)

{
  int iVar1;
  
  if (param_2 != 0) {
    if (param_1[1] != 0) {
      return 0;
    }
    iVar1 = (*DAT_800b46a0)();
    if (iVar1 == 0) {
      *(undefined *)((int)param_1 + 0x49) = 4;
      *(undefined *)((int)param_1 + 0x46) = 1;
      param_1[5] = (int)resident_pad_info_request_8009d5ec;
      param_1[6] = (int)resident_pad_info_result_8009d694;
      iVar1 = (param_2 + 3 >> 2) * 4;
      *param_1 = iVar1;
      *(undefined *)((int)param_1 + 0x47) = 0;
      iVar1 = iVar1 + ((int)(*(byte *)((int)param_1 + 0xe3) + 1) >> 1) * 4;
      param_1[1] = iVar1;
      param_1[2] = iVar1 + ((uint)*(byte *)((int)param_1 + 0xe9) * 5 + 3 & 0xffc);
      return 1;
    }
  }
  return 0;
}



/* 8009d5ec */
/* upstream candidate. Purpose unresolved */


void resident_pad_info_request_8009d5ec(int param_1)

{
  byte bVar1;
  
  bVar1 = *(byte *)(param_1 + 0x46);
  if (bVar1 == 3) {
    resident_entry_8009dd78(param_1,*(undefined *)(param_1 + 0x47));
  }
  else if (bVar1 < 4) {
    if (bVar1 == 2) {
      resident_entry_8009dd58(param_1,*(undefined *)(param_1 + 0x47));
    }
  }
  else if (bVar1 == 4) {
    if (*(char *)(param_1 + 0x48) == '\0') {
      resident_entry_8009dd98(param_1,*(undefined *)(param_1 + 0x47));
    }
    else {
      resident_entry_8009ddb8();
    }
  }
  return;
}



/* 8009d694 */
/* upstream candidate. loop / visible returns 0, 1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_pad_info_result_8009d694(int *param_1)

{
  undefined uVar1;
  char cVar2;
  short sVar3;
  byte bVar4;
  undefined4 uVar5;
  uint uVar6;
  int iVar7;
  char *pcVar8;
  undefined *puVar9;
  
  bVar4 = *(byte *)((int)param_1 + 0x46);
  if (bVar4 == 3) {
    iVar7 = param_1[0xf];
    if (*(char *)(iVar7 + 2) != '\0') {
      return 0;
    }
    if (*(char *)(iVar7 + 3) != '\0') {
      return 0;
    }
    pcVar8 = (char *)(param_1[1] + (uint)*(byte *)((int)param_1 + 0x47) * 5);
    if ((((*pcVar8 == *(char *)(iVar7 + 4)) && (pcVar8[1] == (*(byte *)(iVar7 + 5) & 0x7f))) &&
        (pcVar8[2] == *(char *)(iVar7 + 6))) &&
       ((pcVar8[3] == *(char *)(iVar7 + 7) &&
        ((uint)(byte)pcVar8[4] == (int)(uint)*(byte *)(iVar7 + 5) >> 7)))) {
      *(undefined2 *)((int)param_1 + 0xee) = 0;
    }
    else {
      *(undefined2 *)((int)param_1 + 0xee) = 0xffff;
    }
    *pcVar8 = *(char *)(param_1[0xf] + 4);
    pcVar8[1] = *(byte *)(param_1[0xf] + 5) & 0x7f;
    pcVar8[2] = *(char *)(param_1[0xf] + 6);
    pcVar8[3] = *(char *)(param_1[0xf] + 7);
    pcVar8[4] = (char)((int)(uint)*(byte *)(param_1[0xf] + 5) >> 7);
    if (*(short *)((int)param_1 + 0xee) != 0) {
      return 0;
    }
    *(undefined *)((int)param_1 + 0xeb) = 0;
    bVar4 = *(char *)((int)param_1 + 0x47) + 1;
    *(byte *)((int)param_1 + 0x47) = bVar4;
    if (bVar4 < *(byte *)((int)param_1 + 0xe9)) {
      return 0;
    }
    *(undefined *)((int)param_1 + 0x47) = 0;
    *(undefined *)(param_1 + 0x12) = 0;
LAB_8009da80:
    uVar5 = 1;
  }
  else {
    if (bVar4 < 4) {
      if (bVar4 != 2) {
        return 1;
      }
      iVar7 = param_1[0xf];
      if (*(char *)(iVar7 + 2) != '\0') {
        return 0;
      }
      if (*(char *)(iVar7 + 3) != '\0') {
        return 0;
      }
      *(ushort *)((uint)*(byte *)((int)param_1 + 0x47) * 2 + *param_1) =
           (ushort)*(byte *)(iVar7 + 5) + (ushort)*(byte *)(iVar7 + 4) * 0x100;
      sVar3 = *(short *)((uint)*(byte *)((int)param_1 + 0x47) * 2 + *param_1);
      if (*(short *)((int)param_1 + 0xee) == sVar3) {
        *(undefined2 *)((int)param_1 + 0xee) = 0;
        *(undefined *)((int)param_1 + 0xeb) = 0;
        bVar4 = *(char *)((int)param_1 + 0x47) + 1;
        *(byte *)((int)param_1 + 0x47) = bVar4;
        if (bVar4 < *(byte *)((int)param_1 + 0xe3)) {
          return 0;
        }
        *(undefined *)((int)param_1 + 0x47) = 0;
        goto LAB_8009da80;
      }
      *(short *)((int)param_1 + 0xee) = sVar3;
    }
    else {
      if (bVar4 != 4) {
        return 1;
      }
      iVar7 = param_1[0xf];
      if (*(char *)(iVar7 + 2) == '\0') {
        puVar9 = (undefined *)(param_1[2] + (uint)*(byte *)((int)param_1 + 0x47) * 8);
        if (*(char *)(param_1 + 0x12) == '\0') {
          uVar1 = *(undefined *)(iVar7 + 4);
          *(undefined *)(param_1 + 0x12) = uVar1;
          *puVar9 = uVar1;
          pcVar8 = (char *)(param_1[0xf] + 5);
          if (*(char *)((int)param_1 + 0x47) == '\0') {
            iVar7 = param_1[2];
            uVar6 = (uint)*(byte *)((int)param_1 + 0xea) << 3;
          }
          else {
            iVar7 = *(int *)(puVar9 + -4);
            uVar6 = (byte)puVar9[-8] + 3 & 0x1fc;
          }
          _DAT_800c7c18 = (char *)(iVar7 + uVar6);
          *(char **)(puVar9 + 4) = _DAT_800c7c18;
          iVar7 = 2;
        }
        else {
          pcVar8 = (char *)(iVar7 + 3);
          iVar7 = 4;
        }
        if (iVar7 != -1) {
          do {
            if (*(char *)(param_1 + 0x12) == '\0') goto LAB_8009da14;
            if ((char *)((int)param_1 + 0xe3) <= _DAT_800c7c18) {
              *(undefined *)((int)param_1 + 0x47) = 0;
              *(undefined *)(param_1 + 0x12) = 0;
              return 0;
            }
            if (*_DAT_800c7c18 != *pcVar8) {
              *(undefined2 *)((int)param_1 + 0xee) = 0xffff;
            }
            cVar2 = *pcVar8;
            pcVar8 = pcVar8 + 1;
            *_DAT_800c7c18 = cVar2;
            _DAT_800c7c18 = _DAT_800c7c18 + 1;
            iVar7 = iVar7 + -1;
            *(char *)(param_1 + 0x12) = *(char *)(param_1 + 0x12) + -1;
          } while (iVar7 != -1);
        }
        if (*(char *)(param_1 + 0x12) != '\0') {
          return 0;
        }
LAB_8009da14:
        if (*(short *)((int)param_1 + 0xee) != 0) {
          *(undefined2 *)((int)param_1 + 0xee) = 0;
          *(undefined *)(param_1 + 0x12) = 0;
          return 0;
        }
        bVar4 = *(char *)((int)param_1 + 0x47) + 1;
        *(byte *)((int)param_1 + 0x47) = bVar4;
        if (*(byte *)((int)param_1 + 0xea) <= bVar4) {
          *(undefined *)((int)param_1 + 0x49) = 6;
          *(undefined *)((int)param_1 + 0x46) = 0xfe;
          *(undefined *)((int)param_1 + 0xeb) = 0;
          return 0;
        }
        *(undefined *)(param_1 + 0x12) = 0;
        *(undefined *)((int)param_1 + 0xeb) = 0;
        return 0;
      }
      *(undefined *)(param_1 + 0x12) = 0;
    }
    uVar5 = 0;
  }
  return uVar5;
}



/* 8009da8c */
/* upstream candidate. indirect call expression */


bool resident_pad_align_queue_8009da8c(int param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = (*DAT_800b46a0)();
  if (iVar1 == 0) {
    *(undefined *)(param_1 + 0x46) = 1;
    *(code **)(param_1 + 0x14) = resident_pad_align_request_8009daf4;
    *(undefined4 *)(param_1 + 0x20) = param_2;
    *(code **)(param_1 + 0x18) = resident_pad_align_result_8009db10;
  }
  return iVar1 == 0;
}



/* 8009daf4 */
/* upstream candidate. Purpose unresolved */


void resident_pad_align_request_8009daf4(int param_1)

{
  *(undefined *)(param_1 + 0x37) = 0x4d;
  *(undefined *)(param_1 + 0x36) = 6;
  *(undefined4 *)(param_1 + 0x2c) = *(undefined4 *)(param_1 + 0x20);
  return;
}



/* 8009db10 */
/* upstream candidate. loop / visible returns 0 */


undefined4 resident_pad_align_result_8009db10(int param_1)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  byte *pbVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  
  uVar6 = 0;
  if (*(char *)(param_1 + 0xe9) != '\0') {
    iVar8 = 0;
    do {
      pbVar4 = *(byte **)(param_1 + 0x20);
      iVar5 = 0;
      iVar2 = 5;
      do {
        bVar1 = *pbVar4;
        pbVar4 = pbVar4 + 1;
        if (bVar1 == uVar6) {
          iVar5 = iVar5 + 1;
        }
        iVar2 = iVar2 + -1;
      } while (-1 < iVar2);
      uVar7 = (uint)*(byte *)(iVar8 + *(int *)(param_1 + 4) + 2);
      pbVar4 = *(byte **)(param_1 + 0x20);
      iVar3 = 0;
      iVar2 = param_1;
      if (uVar7 == 0) {
        uVar7 = 1;
      }
      do {
        bVar1 = *pbVar4;
        pbVar4 = pbVar4 + 1;
        if (bVar1 == uVar6) {
          if (iVar5 < (int)uVar7) {
            *(undefined *)(iVar2 + 0x5d) = 0xff;
            iVar5 = iVar5 + -1;
          }
          else {
            *(char *)(iVar2 + 0x5d) = (char)uVar6;
          }
        }
        iVar3 = iVar3 + 1;
        iVar2 = iVar2 + 1;
      } while (iVar3 < 6);
      uVar6 = uVar6 + 1;
      iVar8 = iVar8 + 5;
    } while ((int)uVar6 < (int)(uint)*(byte *)(param_1 + 0xe9));
  }
  *(undefined *)(param_1 + 0x46) = 0xfe;
  return 0;
}



/* 8009dbd8 */
/* upstream candidate. indirect call expression */


bool resident_pad_mode_queue_8009dbd8(int param_1,char param_2,undefined param_3)

{
  int iVar1;
  
  iVar1 = (*DAT_800b46a0)();
  if (iVar1 == 0) {
    *(undefined *)(param_1 + 0x46) = 1;
    *(code **)(param_1 + 0x14) = resident_pad_mode_request_8009dc70;
    *(code **)(param_1 + 0x18) = resident_pad_mode_result_8009dcc4;
    *(char *)(param_1 + 0x51) = param_2;
    *(undefined *)(param_1 + 0x52) = param_3;
    *(bool *)(param_1 + 0x53) = param_2 == *(char *)(param_1 + 0xe4);
  }
  return iVar1 == 0;
}



/* 8009dc70 */
/* upstream candidate. Purpose unresolved */


void resident_pad_mode_request_8009dc70(int param_1)

{
  if (*(char *)(param_1 + 0x46) == '\x02') {
    *(undefined *)(param_1 + 0x37) = 0x44;
    *(int *)(param_1 + 0x2c) = param_1 + 0x51;
    *(undefined *)(param_1 + 0x36) = 2;
  }
  else if (*(char *)(param_1 + 0x46) == '\x03') {
    *(undefined *)(param_1 + 0x37) = 0x4d;
    *(int *)(param_1 + 0x2c) = param_1 + 0x5d;
    *(undefined *)(param_1 + 0x36) = 6;
  }
  return;
}



/* 8009dcc4 */
/* upstream candidate. indirect call expression / visible returns 1, 0 */


undefined4 resident_pad_mode_result_8009dcc4(int param_1)

{
  if (*(char *)(param_1 + 0x53) == '\0') {
    (*DAT_800b4688)();
  }
  else {
    if (*(char *)(param_1 + 0x46) == '\x02') {
      return 1;
    }
    *(undefined *)(param_1 + 0x46) = 0xfe;
  }
  return 0;
}



/* 8009dd24 */
/* unresolved. Purpose unresolved */


void resident_entry_8009dd24(int param_1,undefined param_2)

{
  *(undefined *)(param_1 + 0x37) = 0x43;
  *(int *)(param_1 + 0x2c) = param_1 + 0x24;
  *(undefined *)(param_1 + 0x24) = param_2;
  *(undefined *)(param_1 + 0x36) = 1;
  return;
}



/* 8009dd44 */
/* unresolved. Purpose unresolved */


void resident_entry_8009dd44(int param_1)

{
  *(undefined *)(param_1 + 0x37) = 0x45;
  *(undefined4 *)(param_1 + 0x2c) = 0;
  *(undefined *)(param_1 + 0x36) = 0;
  return;
}



/* 8009dd58 */
/* unresolved. Purpose unresolved */


void resident_entry_8009dd58(int param_1,undefined param_2)

{
                    /* Possible PsyQ macro: setLineF4() */
  *(undefined *)(param_1 + 0x37) = 0x4c;
  *(int *)(param_1 + 0x2c) = param_1 + 0x24;
  *(undefined *)(param_1 + 0x24) = param_2;
  *(undefined *)(param_1 + 0x36) = 1;
  return;
}



/* 8009dd78 */
/* unresolved. Purpose unresolved */


void resident_entry_8009dd78(int param_1,undefined param_2)

{
  *(undefined *)(param_1 + 0x37) = 0x46;
  *(int *)(param_1 + 0x2c) = param_1 + 0x24;
  *(undefined *)(param_1 + 0x24) = param_2;
  *(undefined *)(param_1 + 0x36) = 1;
  return;
}



/* 8009dd98 */
/* unresolved. Purpose unresolved */


void resident_entry_8009dd98(int param_1,undefined param_2)

{
  *(undefined *)(param_1 + 0x37) = 0x47;
  *(int *)(param_1 + 0x2c) = param_1 + 0x24;
  *(undefined *)(param_1 + 0x24) = param_2;
  *(undefined *)(param_1 + 0x36) = 1;
  return;
}



/* 8009ddb8 */
/* unresolved. Purpose unresolved */


void resident_entry_8009ddb8(int param_1)

{
  *(undefined *)(param_1 + 0x37) = 0x4b;
  *(undefined4 *)(param_1 + 0x2c) = 0;
  *(undefined *)(param_1 + 0x36) = 0;
  return;
}



/* 8009ddd0 */
/* upstream candidate. loop / invokes bzero */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_pad_init_direct_8009ddd0(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int *piVar2;
  undefined *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  DAT_800b46bc = 0;
  DAT_800b46d0 = 0;
  resident_pad_direct_handlers_8009e430();
  iVar7 = -0x7ff38348;
  DAT_800b4684 = resident_pad_xfer_end_8009df98;
  DAT_800b4688 = resident_pad_port_reset_8009df30;
  DAT_800b468c = resident_pad_tx_byte_8009e09c;
  DAT_800b4690 = resident_pad_act_prepare_8009e158;
  DAT_800b4694 = resident_pad_port_number_8009e3d4;
  DAT_800b4698 = resident_libpad_port_8009e40c;
  DAT_800b46b8 = 0x800c7cb8;
  DAT_800b46a8 = resident_pad_command_done_8009e08c;
  bzero((uchar *)0x800c7cb8,0x1e0);
  iVar6 = 0;
  piVar2 = (int *)&DAT_800c7cf8;
  iVar5 = -0x7ff38390;
  iVar4 = -0x7ff383d8;
  _DAT_800c7ce8 = param_1;
  _DAT_800c7dd8 = param_2;
  do {
    puVar3 = (undefined *)(iVar7 + 0x5d);
    piVar2[-0xd] = 0;
    piVar2[-0xc] = iVar7;
    *(undefined *)piVar2[-4] = 0xff;
    iVar1 = 5;
    *(undefined *)(piVar2[-4] + 1) = 0;
    piVar2[-1] = iVar4;
    *piVar2 = iVar5;
    do {
      *puVar3 = 0xff;
      iVar1 = iVar1 + -1;
      puVar3 = puVar3 + 1;
    } while (-1 < iVar1);
    iVar5 = iVar5 + 0x23;
    iVar4 = iVar4 + 0x23;
    iVar6 = iVar6 + 1;
    piVar2 = piVar2 + 0x3c;
    iVar7 = iVar7 + 0xf0;
  } while (iVar6 < 2);
  resident_pad_set_vsync_param_8009ba28();
  DAT_800b46bc = 1;
  return;
}



/* 8009df30 */
/* upstream candidate. loop */


void resident_pad_port_reset_8009df30(undefined4 *param_1)

{
  int iVar1;
  undefined *puVar2;
  
  if (*(char *)((int)param_1 + 0x49) != '\0') {
    puVar2 = (undefined *)((int)param_1 + 0x5d);
    iVar1 = 5;
    *(undefined *)((int)param_1 + 0x49) = 0;
    *(undefined *)((int)param_1 + 0x46) = 0;
    *(undefined2 *)((int)param_1 + 0xe6) = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    *(undefined *)((int)param_1 + 0xe3) = 0;
    *(undefined *)(param_1 + 0x39) = 0;
    *(undefined2 *)((int)param_1 + 0xe6) = 0;
    *(undefined *)((int)param_1 + 0xe9) = 0;
    *(undefined *)((int)param_1 + 0xea) = 0;
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    do {
      *puVar2 = 0xff;
      iVar1 = iVar1 + -1;
      puVar2 = puVar2 + 1;
    } while (-1 < iVar1);
  }
  return;
}



/* 8009df98 */
/* upstream candidate. loop */


void resident_pad_xfer_end_8009df98(int param_1)

{
  int iVar1;
  
  do {
    iVar1 = DAT_800b46c4 * 0xf0 + -0x7ff38348;
    if (param_1 != -9) {
      if (param_1 == 0) {
        *(undefined4 *)(&DAT_800b46dc + DAT_800b46c4 * 4) = 0;
      }
      else {
        resident_entry_8009e7d8(iVar1);
        resident_pad_command_done_8009e08c(iVar1);
      }
    }
    DAT_800b46c8 = 0;
    *(undefined2 *)(DAT_800b472c + 10) = 0;
    DAT_800b46c4 = DAT_800b46c4 + 1;
    iVar1 = 1;
    if (DAT_800b46c4 <= DAT_800b46d8) {
      iVar1 = resident_entry_8009bd70(DAT_800b46c4 * 0xf0 + -0x7ff38348);
    }
    param_1 = 0xffff;
  } while (iVar1 == 0);
  return;
}



/* 8009e08c */
/* upstream candidate. Purpose unresolved */


void resident_pad_command_done_8009e08c(int param_1)

{
  undefined uVar1;
  
  uVar1 = *(undefined *)(param_1 + 0x37);
  *(undefined *)(param_1 + 0x37) = 0;
  *(undefined *)(param_1 + 0x38) = uVar1;
  return;
}



/* 8009e09c */
/* upstream candidate. visible returns 0, 0xff */


undefined resident_pad_tx_byte_8009e09c(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *(byte *)(param_1 + 0x45) - 3;
  if (*(char *)(param_1 + 0x37) == '\0') {
    if ((iVar2 < 6) && (*(char *)(param_1 + iVar2 + 0x57) == '\0')) {
      return 0;
    }
    if ((int)(uint)*(byte *)(param_1 + 0x34) <= iVar2) {
      return 0;
    }
    iVar1 = *(int *)(param_1 + 0x28);
  }
  else {
    if (*(char *)(param_1 + 0x37) != 'M') {
      if ((int)(uint)*(byte *)(param_1 + 0x36) <= iVar2) {
        return 0;
      }
      return *(undefined *)(*(int *)(param_1 + 0x2c) + iVar2);
    }
    if ((int)(uint)*(byte *)(param_1 + 0x36) <= iVar2) {
      return 0xff;
    }
    iVar1 = *(int *)(param_1 + 0x2c);
  }
  return *(undefined *)(iVar1 + iVar2);
}



/* 8009e158 */
/* upstream candidate. loop / invokes bzero */


void resident_pad_act_prepare_8009e158(int param_1)

{
  bool bVar1;
  int iVar2;
  byte *pbVar3;
  undefined *puVar4;
  byte *pbVar5;
  byte bVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  
  bzero((uchar *)(param_1 + 0x57),6);
  if ((*(short *)(param_1 + 0xe6) == 0) || (*(int *)(param_1 + 0x28) == 0)) {
    if (((*(byte *)(param_1 + 0xe8) - 4 < 2) || (*(byte *)(param_1 + 0xe8) == 7)) &&
       ((*(short *)(param_1 + 0xe6) == 0 && (1 < *(byte *)(param_1 + 0x34))))) {
      if ((((**(byte **)(param_1 + 0x28) & 0xc0) == 0x40) &&
          (((*(byte **)(param_1 + 0x28))[1] & 1) != 0)) && (DAT_800b46cc + 10 < 0x3d)) {
        *(undefined *)(param_1 + 0x58) = 1;
        *(undefined *)(param_1 + 0x57) = 1;
        DAT_800b46cc = DAT_800b46cc + 10;
      }
    }
    else if (*(char *)(param_1 + 0xe8) == '\x03') {
      *(undefined *)(param_1 + 0x57) = 1;
    }
    else if (*(short *)(param_1 + 0xe6) == 0) {
      iVar9 = 5;
      param_1 = param_1 + 5;
      do {
        *(undefined *)(param_1 + 0x57) = 1;
        iVar9 = iVar9 + -1;
        param_1 = param_1 + -1;
      } while (-1 < iVar9);
    }
  }
  else {
    uVar8 = 6;
    if (*(byte *)(param_1 + 0x34) < 7) {
      uVar8 = (uint)*(byte *)(param_1 + 0x34);
    }
    uVar7 = 0;
    if (*(char *)(param_1 + 0xe9) != '\0') {
      iVar9 = 0;
      do {
        bVar1 = false;
        bVar6 = 1;
        if (*(char *)(iVar9 + *(int *)(param_1 + 4) + 2) != '\0') {
          bVar6 = 0xff;
        }
        pbVar5 = (byte *)(param_1 + 0x5d);
        pbVar3 = *(byte **)(param_1 + 0x28);
        iVar2 = 0;
        if (uVar8 != 0) {
          do {
            if ((*pbVar5 == uVar7) && ((*pbVar3 & bVar6) != 0)) {
              bVar1 = true;
              break;
            }
            pbVar5 = pbVar5 + 1;
            iVar2 = iVar2 + 1;
            pbVar3 = pbVar3 + 1;
          } while (iVar2 < (int)uVar8);
        }
        if (bVar1) {
          iVar2 = DAT_800b46cc + (uint)*(byte *)(iVar9 + *(int *)(param_1 + 4) + 3);
          if (0x3c < iVar2) {
            bVar1 = false;
            iVar2 = DAT_800b46cc;
          }
          DAT_800b46cc = iVar2;
          if (bVar1) {
            pbVar3 = (byte *)(param_1 + 0x5d);
            puVar4 = (undefined *)(param_1 + 0x57);
            iVar2 = 0;
            if (uVar8 != 0) {
              do {
                bVar6 = *pbVar3;
                pbVar3 = pbVar3 + 1;
                if (bVar6 == uVar7) {
                  *puVar4 = 1;
                }
                iVar2 = iVar2 + 1;
                puVar4 = puVar4 + 1;
              } while (iVar2 < (int)uVar8);
            }
          }
        }
        uVar7 = uVar7 + 1;
        iVar9 = iVar9 + 5;
      } while ((int)uVar7 < (int)(uint)*(byte *)(param_1 + 0xe9));
    }
  }
  return;
}



/* 8009e3d4 */
/* upstream candidate. loop / visible returns 0xff */


int resident_pad_port_number_8009e3d4(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  iVar3 = 0x10;
  iVar1 = -0x7ff38348;
  do {
    if (param_1 == iVar1) {
      return iVar3;
    }
    iVar3 = iVar3 + 0x10;
    iVar2 = iVar2 + 1;
    iVar1 = iVar1 + 0xf0;
  } while (iVar2 < 2);
  return 0xff;
}



/* 8009e40c */
/* upstream candidate. Purpose unresolved */


undefined4 resident_libpad_port_8009e40c(uint param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0x800c7cb8;
  if ((param_1 & 0xf0) != 0) {
    uVar1 = 0x800c7da8;
  }
  return uVar1;
}



/* 8009e430 */
/* upstream candidate. Purpose unresolved */


void resident_pad_direct_handlers_8009e430(void)

{
  DAT_800b469c = resident_pad_direct_request_8009e464;
  DAT_800b46a0 = resident_libpad_busy_8009e8b8;
  DAT_800b46a4 = resident_pad_direct_result_8009e574;
  return;
}



/* 8009e464 */
/* upstream candidate. indirect call expression / visible returns 0 */


undefined4 resident_pad_direct_request_8009e464(int param_1)

{
  byte bVar1;
  
  if (**(char **)(param_1 + 0x3c) == -0xd) {
    if ((*(char *)(param_1 + 0xe8) != '\0') && (*(char *)(param_1 + 0x46) != -1)) {
      if (*(char *)(param_1 + 0x49) == '\x02') {
        (*DAT_800b4688)(param_1);
      }
      goto LAB_8009e4d0;
    }
LAB_8009e528:
    resident_entry_8009dd24(param_1,0);
  }
  else {
LAB_8009e4d0:
    bVar1 = *(byte *)(param_1 + 0x46);
    if (bVar1 == 1) {
      resident_entry_8009dd24(param_1,1);
      return 0;
    }
    if (bVar1 < 2) {
      if (bVar1 == 0) {
        return 0;
      }
    }
    else {
      if (bVar1 == 0xfe) goto LAB_8009e528;
      if (bVar1 == 0xff) {
        return 0;
      }
    }
    if (*(code **)(param_1 + 0x14) == (code *)0x0) {
      resident_entry_8009d1ec(param_1);
    }
    else {
      (**(code **)(param_1 + 0x14))(param_1);
    }
  }
  return 0;
}



/* 8009e574 */
/* upstream candidate. loop / indirect call expression */


void resident_pad_direct_result_8009e574(int param_1)

{
  byte bVar1;
  char cVar2;
  int iVar3;
  
  bVar1 = **(byte **)(param_1 + 0x3c) >> 4;
  if ((**(byte **)(param_1 + 0x3c) & 0xf0) == 0) {
    **(undefined **)(param_1 + 0x30) = 0xff;
    *(undefined *)(*(int *)(param_1 + 0x30) + 1) = 0;
    *(undefined *)(param_1 + 0xe8) = 0;
    *(undefined *)(param_1 + 0x35) = 0;
    (*DAT_800b4688)();
    return;
  }
  cVar2 = *(char *)(param_1 + 0xe8);
  *(byte *)(param_1 + 0xe8) = bVar1;
  if (bVar1 == 0xf) {
    *(char *)(param_1 + 0xe8) = cVar2;
  }
  else {
    **(undefined **)(param_1 + 0x30) = 0;
    iVar3 = 2;
    *(undefined *)(*(int *)(param_1 + 0x30) + 1) = **(undefined **)(param_1 + 0x3c);
    *(undefined *)(param_1 + 0x35) = *(undefined *)(param_1 + 0x44);
    if (2 < *(byte *)(param_1 + 0x44)) {
      do {
        *(undefined *)(*(int *)(param_1 + 0x30) + iVar3) =
             *(undefined *)(*(int *)(param_1 + 0x3c) + iVar3);
        iVar3 = iVar3 + 1;
      } while (iVar3 < (int)(uint)*(byte *)(param_1 + 0x44));
    }
  }
  if (((*(char *)(*(int *)(param_1 + 0x3c) + 1) == '\0') &&
      (((*(char *)(param_1 + 0x46) != '\x01' || (*(int *)(param_1 + 0x14) != 0)) &&
       (*(char *)(param_1 + 0x50) == '\0')))) || (*(char *)(param_1 + 0xe8) != cVar2)) {
    (*DAT_800b4688)(param_1);
  }
  cVar2 = *(char *)(param_1 + 0x46);
  *(undefined *)(param_1 + 0x4a) = 0;
  if (cVar2 == -1) {
    return;
  }
  if ((cVar2 != '\0') && (*(char *)(param_1 + 0x37) == '\0')) {
    return;
  }
  if (((byte)(cVar2 - 2U) < 0xfc) && (**(char **)(param_1 + 0x3c) != -0xd)) {
    (*DAT_800b4688)(param_1);
    return;
  }
  bVar1 = *(byte *)(param_1 + 0x46);
  if (bVar1 == 1) {
    cVar2 = *(char *)(param_1 + 0x46);
    *(undefined *)(param_1 + 0x47) = 0;
LAB_8009e77c:
    *(char *)(param_1 + 0x46) = cVar2 + '\x01';
  }
  else {
    if (bVar1 < 2) {
      if (bVar1 == 0) {
        cVar2 = *(char *)(param_1 + 0x46);
        *(undefined *)(param_1 + 0x49) = 1;
        goto LAB_8009e77c;
      }
    }
    else if (bVar1 == 0xfe) {
      *(undefined *)(param_1 + 0x46) = 0xff;
      return;
    }
    if (*(code **)(param_1 + 0x18) == (code *)0x0) {
      cVar2 = resident_entry_8009d270(param_1);
    }
    else {
      cVar2 = (**(code **)(param_1 + 0x18))(param_1);
    }
    *(char *)(param_1 + 0x46) = *(char *)(param_1 + 0x46) + cVar2;
  }
  return;
}



/* 8009e7d8 */
/* unresolved. indirect call expression */


void resident_entry_8009e7d8(int param_1)

{
  byte bVar1;
  
  *(int *)(param_1 + 0x4c) = *(int *)(param_1 + 0x4c) + 1;
  if (*(char *)(param_1 + 0x46) == '\0') {
LAB_8009e870:
    if (**(char **)(param_1 + 0x3c) != -0xd) {
      **(undefined **)(param_1 + 0x30) = 0xff;
      *(undefined *)(*(int *)(param_1 + 0x30) + 1) = 0;
      *(undefined *)(param_1 + 0xe8) = 0;
      *(undefined *)(param_1 + 0x35) = 0;
    }
  }
  else {
    if (*(char *)(param_1 + 0x46) == '\x01') {
      bVar1 = *(byte *)(param_1 + 0x4a);
      if (10 < bVar1) {
        *(undefined *)(param_1 + 0x49) = 2;
        *(undefined *)(param_1 + 0x46) = 0xff;
        return;
      }
    }
    else {
      bVar1 = *(byte *)(param_1 + 0x4a);
      if (10 < bVar1) {
        if (*(char *)(param_1 + 0x49) != '\0') {
          (*DAT_800b4688)(param_1);
        }
        goto LAB_8009e870;
      }
    }
    *(byte *)(param_1 + 0x4a) = bVar1 + 1;
  }
  return;
}



/* 8009e8b8 */
/* upstream candidate. Purpose unresolved */


undefined4 resident_libpad_busy_8009e8b8(int param_1)

{
  undefined4 uVar1;
  
  if ((*(short *)(param_1 + 0xe6) == 0) || (uVar1 = 0, *(char *)(param_1 + 0x46) != -1)) {
    uVar1 = 1;
  }
  return uVar1;
}



/* 8009e8f0 */
/* upstream candidate. body: _DAT_800c7e9c = param_1; _DAT_800c7e98 = (uint)_DAT_1f801120; return; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_pad_wait_set_8009e8f0(undefined4 param_1)

{
  _DAT_800c7e9c = param_1;
  _DAT_800c7e98 = (uint)_DAT_1f801120;
  return;
}



/* 8009e910 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool resident_pad_wait_over_8009e910(void)

{
  uint uVar1;
  
  uVar1 = (uint)_DAT_1f801120;
  if (uVar1 < _DAT_800c7e98) {
    if (_DAT_1f801128 == 0) {
      uVar1 = uVar1 + 0x10000;
    }
    else {
      uVar1 = uVar1 + _DAT_1f801128;
    }
  }
  if ((_DAT_1f801124 & 0x200) == 0) {
    uVar1 = uVar1 - _DAT_800c7e98 >> 3;
  }
  else {
    uVar1 = uVar1 - _DAT_800c7e98;
  }
  return _DAT_800c7e9c <= uVar1;
}



/* 8009e9b0 */
/* upstream candidate. Purpose unresolved */


int resident_divdi3_8009e9b0(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = 0;
  if (param_2 < 0) {
    uVar2 = 0xffffffff;
    param_1 = -param_1;
    param_2 = -(uint)(param_1 != 0) - param_2;
  }
  if (param_4 < 0) {
    uVar2 = ~uVar2;
    param_4 = -(uint)(-param_3 != 0) - param_4;
    param_3 = -param_3;
  }
  iVar1 = resident_udivmoddi4_8009ea68(param_1,param_2,param_3,param_4,0);
  if (uVar2 != 0) {
    iVar1 = -iVar1;
  }
  return iVar1;
}



/* 8009ea48 */
/* upstream candidate. body: FUN_8009ea68(); return; */


void resident_udivdi3_8009ea48(void)

{
  resident_udivmoddi4_8009ea68();
  return;
}



/* 8009ea68 */
/* upstream candidate. invokes trap */


undefined8 resident_udivmoddi4_8009ea68(uint param_1,uint param_2,uint param_3,uint param_4,uint *param_5)

{
  bool bVar1;
  longlong lVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  
  if (param_4 == 0) {
    if (param_2 < param_3) {
      if (param_3 < 0x10000) {
        iVar3 = (param_3 < 0x100 ^ 1) << 3;
      }
      else {
        iVar3 = 0x18;
        if (param_3 < 0x1000000) {
          iVar3 = 0x10;
        }
      }
      uVar7 = 0x20 - ((uint)(byte)(&DAT_80024914)[param_3 >> iVar3] + iVar3);
      if (uVar7 != 0) {
        param_3 = param_3 << (uVar7 & 0x1f);
        param_2 = param_2 << (uVar7 & 0x1f) | param_1 >> (0x20 - uVar7 & 0x1f);
        param_1 = param_1 << (uVar7 & 0x1f);
      }
      uVar5 = param_3 >> 0x10;
      uVar8 = param_2 / uVar5;
      if (uVar5 == 0) {
        trap(0x1c00);
      }
      uVar9 = uVar8 * (param_3 & 0xffff);
      uVar4 = param_2 % uVar5 << 0x10 | param_1 >> 0x10;
      uVar6 = uVar8;
      if (uVar4 < uVar9) {
        uVar4 = uVar4 + param_3;
        uVar6 = uVar8 - 1;
        if ((param_3 <= uVar4) && (uVar4 < uVar9)) {
          uVar6 = uVar8 - 2;
          uVar4 = uVar4 + param_3;
        }
      }
      uVar8 = (uVar4 - uVar9) / uVar5;
      if (uVar5 == 0) {
        trap(0x1c00);
      }
      uVar10 = uVar8 * (param_3 & 0xffff);
      param_1 = (uVar4 - uVar9) % uVar5 << 0x10 | param_1 & 0xffff;
      uVar4 = 0;
      uVar5 = uVar8;
      if (param_1 < uVar10) {
        param_1 = param_1 + param_3;
        uVar5 = uVar8 - 1;
        if ((param_3 <= param_1) && (param_1 < uVar10)) {
          uVar5 = uVar8 - 2;
          param_1 = param_1 + param_3;
        }
      }
      uVar5 = uVar6 << 0x10 | uVar5;
      param_1 = param_1 - uVar10;
    }
    else {
      bVar1 = 0xffff < param_3;
      if (param_3 == 0) {
        param_3 = 1 / 0;
        trap(0x1c00);
        bVar1 = 0xffff < param_3;
      }
      if (bVar1) {
        iVar3 = 0x18;
        if (param_3 < 0x1000000) {
          iVar3 = 0x10;
        }
      }
      else {
        iVar3 = (param_3 < 0x100 ^ 1) << 3;
      }
      uVar7 = 0x20 - ((uint)(byte)(&DAT_80024914)[param_3 >> iVar3] + iVar3);
      if (uVar7 == 0) {
        param_2 = param_2 - param_3;
        uVar4 = 1;
      }
      else {
        param_3 = param_3 << (uVar7 & 0x1f);
        uVar5 = param_2 >> (0x20 - uVar7 & 0x1f);
        uVar8 = param_2 << (uVar7 & 0x1f) | param_1 >> (0x20 - uVar7 & 0x1f);
        uVar6 = param_3 >> 0x10;
        uVar4 = uVar5 / uVar6;
        if (uVar6 == 0) {
          trap(0x1c00);
        }
        uVar10 = uVar4 * (param_3 & 0xffff);
        uVar9 = uVar5 % uVar6 << 0x10 | uVar8 >> 0x10;
        param_1 = param_1 << (uVar7 & 0x1f);
        uVar5 = uVar4;
        if (uVar9 < uVar10) {
          uVar9 = uVar9 + param_3;
          uVar5 = uVar4 - 1;
          if ((param_3 <= uVar9) && (uVar9 < uVar10)) {
            uVar5 = uVar4 - 2;
            uVar9 = uVar9 + param_3;
          }
        }
        uVar12 = (uVar9 - uVar10) / uVar6;
        if (uVar6 == 0) {
          trap(0x1c00);
        }
        uVar11 = uVar12 * (param_3 & 0xffff);
        param_2 = (uVar9 - uVar10) % uVar6 << 0x10 | uVar8 & 0xffff;
        uVar4 = uVar12;
        if (param_2 < uVar11) {
          param_2 = param_2 + param_3;
          uVar4 = uVar12 - 1;
          if ((param_3 <= param_2) && (param_2 < uVar11)) {
            uVar4 = uVar12 - 2;
            param_2 = param_2 + param_3;
          }
        }
        uVar4 = uVar5 << 0x10 | uVar4;
        param_2 = param_2 - uVar11;
      }
      uVar5 = param_3 >> 0x10;
      uVar8 = param_2 / uVar5;
      if (uVar5 == 0) {
        trap(0x1c00);
      }
      uVar10 = uVar8 * (param_3 & 0xffff);
      uVar9 = param_2 % uVar5 << 0x10 | param_1 >> 0x10;
      uVar6 = uVar8;
      if (uVar9 < uVar10) {
        uVar9 = uVar9 + param_3;
        uVar6 = uVar8 - 1;
        if ((param_3 <= uVar9) && (uVar9 < uVar10)) {
          uVar6 = uVar8 - 2;
          uVar9 = uVar9 + param_3;
        }
      }
      uVar8 = (uVar9 - uVar10) / uVar5;
      if (uVar5 == 0) {
        trap(0x1c00);
      }
      uVar12 = uVar8 * (param_3 & 0xffff);
      param_1 = (uVar9 - uVar10) % uVar5 << 0x10 | param_1 & 0xffff;
      uVar5 = uVar8;
      if (param_1 < uVar12) {
        param_1 = param_1 + param_3;
        uVar5 = uVar8 - 1;
        if ((param_3 <= param_1) && (param_1 < uVar12)) {
          uVar5 = uVar8 - 2;
          param_1 = param_1 + param_3;
        }
      }
      uVar5 = uVar6 << 0x10 | uVar5;
      param_1 = param_1 - uVar12;
    }
    param_1 = param_1 >> (uVar7 & 0x1f);
    if (param_5 == (uint *)0x0) goto LAB_8009f054;
    param_2 = 0;
  }
  else {
    uVar5 = 0;
    if (param_4 <= param_2) {
      if (param_4 < 0x10000) {
        iVar3 = (param_4 < 0x100 ^ 1) << 3;
      }
      else {
        iVar3 = 0x18;
        if (param_4 < 0x1000000) {
          iVar3 = 0x10;
        }
      }
      uVar7 = 0x20 - ((uint)(byte)(&DAT_80024914)[param_4 >> iVar3] + iVar3);
      uVar8 = 0x20 - uVar7;
      if (uVar7 != 0) {
        uVar4 = param_4 << (uVar7 & 0x1f) | param_3 >> (uVar8 & 0x1f);
        param_3 = param_3 << (uVar7 & 0x1f);
        uVar5 = param_2 >> (uVar8 & 0x1f);
        uVar6 = param_2 << (uVar7 & 0x1f) | param_1 >> (uVar8 & 0x1f);
        uVar9 = uVar4 >> 0x10;
        uVar10 = uVar5 / uVar9;
        if (uVar9 == 0) {
          trap(0x1c00);
        }
        uVar11 = uVar10 * (uVar4 & 0xffff);
        uVar5 = uVar5 % uVar9 << 0x10 | uVar6 >> 0x10;
        param_1 = param_1 << (uVar7 & 0x1f);
        uVar12 = uVar10;
        if (uVar5 < uVar11) {
          uVar5 = uVar5 + uVar4;
          uVar12 = uVar10 - 1;
          if ((uVar4 <= uVar5) && (uVar5 < uVar11)) {
            uVar12 = uVar10 - 2;
            uVar5 = uVar5 + uVar4;
          }
        }
        uVar10 = (uVar5 - uVar11) / uVar9;
        if (uVar9 == 0) {
          trap(0x1c00);
        }
        uVar13 = uVar10 * (uVar4 & 0xffff);
        uVar6 = (uVar5 - uVar11) % uVar9 << 0x10 | uVar6 & 0xffff;
        uVar5 = uVar10;
        if (uVar6 < uVar13) {
          uVar6 = uVar6 + uVar4;
          uVar5 = uVar10 - 1;
          if ((uVar4 <= uVar6) && (uVar6 < uVar13)) {
            uVar5 = uVar10 - 2;
            uVar6 = uVar6 + uVar4;
          }
        }
        uVar5 = uVar12 << 0x10 | uVar5;
        uVar6 = uVar6 - uVar13;
        lVar2 = (ulonglong)uVar5 * (ulonglong)param_3;
        uVar10 = (uint)lVar2;
        uVar9 = (uint)((ulonglong)lVar2 >> 0x20);
        param_3 = uVar10 - param_3;
        if ((uVar6 < uVar9) || ((uVar9 == uVar6 && (param_1 < uVar10)))) {
          uVar5 = uVar5 - 1;
          lVar2 = CONCAT44((uVar9 - uVar4) - (uint)(uVar10 < param_3),param_3);
        }
        uVar4 = 0;
        if (param_5 == (uint *)0x0) goto LAB_8009f054;
        uVar9 = param_1 - (int)lVar2;
        param_2 = (uVar6 - (int)((ulonglong)lVar2 >> 0x20)) - (uint)(param_1 < uVar9);
        param_1 = param_2 << (uVar8 & 0x1f) | uVar9 >> (uVar7 & 0x1f);
        param_2 = param_2 >> (uVar7 & 0x1f);
        goto LAB_8009f04c;
      }
      uVar5 = 1;
      if ((param_4 < param_2) || (param_3 <= param_1)) {
        param_2 = (param_2 - param_4) - (uint)(param_1 < param_1 - param_3);
        param_1 = param_1 - param_3;
      }
      else {
        uVar5 = 0;
      }
    }
    uVar4 = 0;
    if (param_5 == (uint *)0x0) goto LAB_8009f054;
  }
LAB_8009f04c:
  *param_5 = param_1;
  param_5[1] = param_2;
LAB_8009f054:
  return CONCAT44(uVar4,uVar5);
}



/* 8009f078 */
/* existing catalogue symbol. loop / invokes ResetCallback, SpuStart, _spu_FsetRXX, _spu_init */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void _SpuInit(void)

{
  undefined2 *puVar1;
  int iVar2;
  int in_a0;
  
  ResetCallback();
  _spu_init();
  if (in_a0 == 0) {
    iVar2 = 0x17;
    puVar1 = &DAT_800b47ae;
    do {
      *puVar1 = 0xc000;
      iVar2 = iVar2 + -1;
      puVar1 = puVar1 + -1;
    } while (-1 < iVar2);
  }
  SpuStart();
  DAT_800b4758 = 0;
  DAT_800b475c = 0;
  DAT_800b4768 = 0;
  DAT_800b476c = 0;
  DAT_800b476e = 0;
  DAT_800b4770 = 0;
  DAT_800b4774 = 0;
  DAT_800b4760 = DAT_800b4d54;
  _spu_FsetRXX(0xd1,DAT_800b4d54,0);
  DAT_800b4824 = 0;
  DAT_800b4828 = 0;
  DAT_800b482c = 0;
  DAT_800b4754 = 0;
  DAT_800b47e0 = 0;
  DAT_800b4750 = 0;
  DAT_800b477c = 0;
  DAT_800b4778 = 0;
  DAT_800b47b0 = 0;
  return;
}



/* 8009f160 */
/* existing catalogue symbol. invokes EnableEvent, OpenEvent */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void SpuStart(void)

{
  if (DAT_800b47b4 == 0) {
    DAT_800b47b4 = 1;
    resident_entry_800af3b8();
    resident_entry_8009fd18(_spu_FiDMA);
    DAT_800b474c = OpenEvent(0xf0000009,0x20,0x2000,(func *)0x0);
    EnableEvent(DAT_800b474c);
    resident_entry_800af3c8();
  }
  return;
}



/* 8009f168 */
/* unresolved. invokes EnableEvent, OpenEvent */


void resident_entry_8009f168(void)

{
  int in_v0;
  
  if (in_v0 == 0) {
    DAT_800b47b4 = 1;
    resident_entry_800af3b8();
    resident_entry_8009fd18(_spu_FiDMA);
    DAT_800b474c = OpenEvent(0xf0000009,0x20,0x2000,(func *)0x0);
    EnableEvent(DAT_800b474c);
    resident_entry_800af3c8();
  }
  return;
}



/* 8009f1d8 */
/* existing catalogue symbol. loop / visible returns 0 / invokes SPU_OBJ_280, _spu_Fw1ts, printf */


undefined4 _spu_init(int param_1)

{
  undefined2 *puVar1;
  uint uVar2;
  int iVar3;
  undefined2 *puVar4;
  
  *DAT_800b47d4 = *DAT_800b47d4 | 0xb0000;
  puVar4 = DAT_800b47c4;
  DAT_800b47e0 = 0;
  DAT_800b47e4 = 0;
  DAT_800b47dc = 0;
  DAT_800b47c4[0xc0] = 0;
  puVar4[0xc1] = 0;
  puVar4[0xd5] = 0;
  _spu_Fw1ts();
  puVar4 = DAT_800b47c4;
  DAT_800b47c4[0xc0] = 0;
  puVar4[0xc1] = 0;
  puVar1 = DAT_800b47c4;
  if ((puVar4[0xd7] & 0x7ff) != 0) {
    uVar2 = 1;
    do {
      if (0xf00 < uVar2) {
                    /* WARNING: Subroutine does not return */
        printf(s_SPU_T_O___s__80024a14,s_wait__reset__80024a24);
      }
      uVar2 = uVar2 + 1;
    } while ((DAT_800b47c4[0xd7] & 0x7ff) != 0);
  }
  iVar3 = 0;
  puVar4 = (undefined2 *)&DAT_800c7ea0;
  DAT_800b47e8 = 2;
  DAT_800b47ec = 3;
  DAT_800b47f0 = 8;
  DAT_800b47f4 = 7;
  DAT_800b47c4[0xd6] = 4;
  puVar1[0xc2] = 0;
  puVar1[0xc3] = 0;
  puVar1[0xc6] = 0xffff;
  puVar1[199] = 0xffff;
  puVar1[0xcc] = 0;
  puVar1[0xcd] = 0;
  do {
    *puVar4 = 0;
    puVar1 = DAT_800b47c4;
    iVar3 = iVar3 + 1;
    puVar4 = puVar4 + 1;
  } while (iVar3 < 10);
  if (param_1 == 0) {
    DAT_800b47dc = 0x200;
    DAT_800b47c4[200] = 0;
    puVar1[0xc9] = 0;
    puVar1[0xca] = 0;
    puVar1[0xcb] = 0;
    puVar1[0xd8] = 0;
    puVar1[0xd9] = 0;
    puVar1[0xda] = 0;
    puVar1[0xdb] = 0;
    SPU_OBJ_280(&DAT_800b4804,0x10);
    iVar3 = 0;
    puVar4 = DAT_800b47c4;
    do {
      *puVar4 = 0;
      puVar4[1] = 0;
      puVar4[2] = 0x3fff;
      puVar4[3] = 0x200;
      puVar4[4] = 0;
      puVar4[5] = 0;
      puVar1 = DAT_800b47c4;
      iVar3 = iVar3 + 1;
      puVar4 = puVar4 + 8;
    } while (iVar3 < 0x18);
    DAT_800b47c4[0xc4] = 0xffff;
    puVar1[0xc5] = 0xff;
    _spu_Fw1ts();
    _spu_Fw1ts();
    _spu_Fw1ts();
    _spu_Fw1ts();
    puVar4 = DAT_800b47c4;
    DAT_800b47c4[0xc6] = 0xffff;
    puVar4[199] = 0xff;
    _spu_Fw1ts();
    _spu_Fw1ts();
    _spu_Fw1ts();
    _spu_Fw1ts();
  }
  DAT_800b47f8 = 1;
  DAT_800b47c4[0xd5] = 0xc000;
  DAT_800b47fc = 0;
  DAT_800b4800 = 0;
  return 0;
}



/* 8009f280 */
/* unresolved. loop / visible returns 0 / invokes SPU_OBJ_280, _spu_Fw1ts */


undefined4 resident_entry_8009f280(void)

{
  undefined2 *puVar1;
  int iVar2;
  undefined2 *puVar3;
  int unaff_s0;
  
  puVar1 = DAT_800b47c4;
  iVar2 = 0;
  puVar3 = (undefined2 *)&DAT_800c7ea0;
  DAT_800b47e8 = 2;
  DAT_800b47ec = 3;
  DAT_800b47f0 = 8;
  DAT_800b47f4 = 7;
  DAT_800b47c4[0xd6] = 4;
  puVar1[0xc2] = 0;
  puVar1[0xc3] = 0;
  puVar1[0xc6] = 0xffff;
  puVar1[199] = 0xffff;
  puVar1[0xcc] = 0;
  puVar1[0xcd] = 0;
  do {
    *puVar3 = 0;
    puVar1 = DAT_800b47c4;
    iVar2 = iVar2 + 1;
    puVar3 = puVar3 + 1;
  } while (iVar2 < 10);
  if (unaff_s0 == 0) {
    DAT_800b47dc = 0x200;
    DAT_800b47c4[200] = 0;
    puVar1[0xc9] = 0;
    puVar1[0xca] = 0;
    puVar1[0xcb] = 0;
    puVar1[0xd8] = 0;
    puVar1[0xd9] = 0;
    puVar1[0xda] = 0;
    puVar1[0xdb] = 0;
    SPU_OBJ_280(&DAT_800b4804,0x10);
    iVar2 = 0;
    puVar1 = DAT_800b47c4;
    do {
      *puVar1 = 0;
      puVar1[1] = 0;
      puVar1[2] = 0x3fff;
      puVar1[3] = 0x200;
      puVar1[4] = 0;
      puVar1[5] = 0;
      puVar3 = DAT_800b47c4;
      iVar2 = iVar2 + 1;
      puVar1 = puVar1 + 8;
    } while (iVar2 < 0x18);
    DAT_800b47c4[0xc4] = 0xffff;
    puVar3[0xc5] = 0xff;
    _spu_Fw1ts();
    _spu_Fw1ts();
    _spu_Fw1ts();
    _spu_Fw1ts();
    puVar1 = DAT_800b47c4;
    DAT_800b47c4[0xc6] = 0xffff;
    puVar1[199] = 0xff;
    _spu_Fw1ts();
    _spu_Fw1ts();
    _spu_Fw1ts();
    _spu_Fw1ts();
  }
  DAT_800b47f8 = 1;
  DAT_800b47c4[0xd5] = 0xc000;
  DAT_800b47fc = 0;
  DAT_800b4800 = 0;
  return 0;
}



/* 8009f2ac */
/* existing catalogue symbol. loop / visible returns 0 / invokes SPU_OBJ_280, _spu_Fw1ts */


undefined4 SPU_OBJ_D4(int param_1)

{
  undefined2 *puVar1;
  int iVar2;
  undefined2 *puVar3;
  int unaff_s0;
  
  puVar1 = DAT_800b47c4;
  puVar3 = (undefined2 *)&DAT_800c7ea0;
  DAT_800b47e8 = 2;
  DAT_800b47ec = 3;
  DAT_800b47f0 = 8;
  DAT_800b47f4 = 7;
  DAT_800b47c4[0xd6] = 4;
  puVar1[0xc2] = 0;
  puVar1[0xc3] = 0;
  puVar1[0xc6] = 0xffff;
  puVar1[199] = 0xffff;
  puVar1[0xcc] = 0;
  puVar1[0xcd] = 0;
  do {
    *puVar3 = 0;
    puVar1 = DAT_800b47c4;
    param_1 = param_1 + 1;
    puVar3 = puVar3 + 1;
  } while (param_1 < 10);
  if (unaff_s0 == 0) {
    DAT_800b47dc = 0x200;
    DAT_800b47c4[200] = 0;
    puVar1[0xc9] = 0;
    puVar1[0xca] = 0;
    puVar1[0xcb] = 0;
    puVar1[0xd8] = 0;
    puVar1[0xd9] = 0;
    puVar1[0xda] = 0;
    puVar1[0xdb] = 0;
    SPU_OBJ_280(&DAT_800b4804,0x10);
    iVar2 = 0;
    puVar1 = DAT_800b47c4;
    do {
      *puVar1 = 0;
      puVar1[1] = 0;
      puVar1[2] = 0x3fff;
      puVar1[3] = 0x200;
      puVar1[4] = 0;
      puVar1[5] = 0;
      puVar3 = DAT_800b47c4;
      iVar2 = iVar2 + 1;
      puVar1 = puVar1 + 8;
    } while (iVar2 < 0x18);
    DAT_800b47c4[0xc4] = 0xffff;
    puVar3[0xc5] = 0xff;
    _spu_Fw1ts();
    _spu_Fw1ts();
    _spu_Fw1ts();
    _spu_Fw1ts();
    puVar1 = DAT_800b47c4;
    DAT_800b47c4[0xc6] = 0xffff;
    puVar1[199] = 0xff;
    _spu_Fw1ts();
    _spu_Fw1ts();
    _spu_Fw1ts();
    _spu_Fw1ts();
  }
  DAT_800b47f8 = 1;
  DAT_800b47c4[0xd5] = 0xc000;
  DAT_800b47fc = 0;
  DAT_800b4800 = 0;
  return 0;
}



/* 8009f458 */
/* existing catalogue symbol. loop / invokes _spu_Fw1ts, printf */


void SPU_OBJ_280(undefined2 *param_1,uint param_2)

{
  ushort *puVar1;
  undefined2 uVar2;
  bool bVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  ushort uVar8;
  
  puVar1 = (ushort *)(DAT_800b47c4 + 0x1ae);
  *(undefined2 *)(DAT_800b47c4 + 0x1a6) = DAT_800b47dc;
  uVar8 = *puVar1 & 0x7ff;
  _spu_Fw1ts();
  bVar3 = param_2 < 0x41;
  if (param_2 != 0) {
    do {
      iVar4 = DAT_800b47c4;
      uVar7 = 0x40;
      if (bVar3) {
        uVar7 = param_2;
      }
      iVar5 = 0;
      if (0 < (int)uVar7) {
        do {
          uVar2 = *param_1;
          param_1 = param_1 + 1;
          iVar5 = iVar5 + 2;
          *(undefined2 *)(iVar4 + 0x1a8) = uVar2;
        } while (iVar5 < (int)uVar7);
      }
      *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) & 0xffcf | 0x10;
      _spu_Fw1ts();
      if ((*(ushort *)(DAT_800b47c4 + 0x1ae) & 0x400) != 0) {
        uVar6 = 1;
        do {
          if (0xf00 < uVar6) {
                    /* WARNING: Subroutine does not return */
            printf(s_SPU_T_O___s__80024a14,s_wait__wrdy_H__>_L__80024a34);
          }
          uVar6 = uVar6 + 1;
        } while ((*(ushort *)(DAT_800b47c4 + 0x1ae) & 0x400) != 0);
      }
      param_2 = param_2 - uVar7;
      _spu_Fw1ts();
      _spu_Fw1ts();
      bVar3 = param_2 < 0x41;
    } while (param_2 != 0);
  }
  iVar4 = DAT_800b47c4;
  *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) & 0xffcf;
  if ((*(ushort *)(iVar4 + 0x1ae) & 0x7ff) != uVar8) {
    uVar7 = 1;
    do {
      if (0xf00 < uVar7) {
                    /* WARNING: Subroutine does not return */
        printf(s_SPU_T_O___s__80024a14,s_wait__dmaf_clear_W__80024a48);
      }
      uVar7 = uVar7 + 1;
    } while ((*(ushort *)(DAT_800b47c4 + 0x1ae) & 0x7ff) != uVar8);
  }
  return;
}



/* 8009f468 */
/* unresolved. loop / invokes _spu_Fw1ts, printf */


void resident_entry_8009f468(undefined2 *param_1,uint param_2)

{
  undefined2 uVar1;
  bool bVar2;
  int iVar3;
  int in_v0;
  undefined2 in_v1;
  int iVar4;
  uint uVar5;
  uint uVar6;
  ushort uVar7;
  
  *(undefined2 *)(in_v0 + 0x1a6) = in_v1;
  uVar7 = *(ushort *)(in_v0 + 0x1ae) & 0x7ff;
  _spu_Fw1ts();
  bVar2 = param_2 < 0x41;
  if (param_2 != 0) {
    do {
      iVar3 = DAT_800b47c4;
      uVar6 = 0x40;
      if (bVar2) {
        uVar6 = param_2;
      }
      iVar4 = 0;
      if (0 < (int)uVar6) {
        do {
          uVar1 = *param_1;
          param_1 = param_1 + 1;
          iVar4 = iVar4 + 2;
          *(undefined2 *)(iVar3 + 0x1a8) = uVar1;
        } while (iVar4 < (int)uVar6);
      }
      *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) & 0xffcf | 0x10;
      _spu_Fw1ts();
      if ((*(ushort *)(DAT_800b47c4 + 0x1ae) & 0x400) != 0) {
        uVar5 = 1;
        do {
          if (0xf00 < uVar5) {
                    /* WARNING: Subroutine does not return */
            printf(s_SPU_T_O___s__80024a14,s_wait__wrdy_H__>_L__80024a34);
          }
          uVar5 = uVar5 + 1;
        } while ((*(ushort *)(DAT_800b47c4 + 0x1ae) & 0x400) != 0);
      }
      param_2 = param_2 - uVar6;
      _spu_Fw1ts();
      _spu_Fw1ts();
      bVar2 = param_2 < 0x41;
    } while (param_2 != 0);
  }
  iVar3 = DAT_800b47c4;
  *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) & 0xffcf;
  if ((*(ushort *)(iVar3 + 0x1ae) & 0x7ff) != uVar7) {
    uVar6 = 1;
    do {
      if (0xf00 < uVar6) {
                    /* WARNING: Subroutine does not return */
        printf(s_SPU_T_O___s__80024a14,s_wait__dmaf_clear_W__80024a48);
      }
      uVar6 = uVar6 + 1;
    } while ((*(ushort *)(DAT_800b47c4 + 0x1ae) & 0x7ff) != uVar7);
  }
  return;
}



/* 8009f540 */
/* existing catalogue symbol. loop / invokes _spu_Fw1ts, printf */


void SPU_OBJ_390(void)

{
  undefined2 uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint unaff_s0;
  uint unaff_s1;
  undefined2 *unaff_s2;
  ushort unaff_s3;
  
  do {
    do {
      unaff_s1 = unaff_s1 - unaff_s0;
      _spu_Fw1ts();
      _spu_Fw1ts();
      iVar2 = DAT_800b47c4;
      if (unaff_s1 == 0) {
        *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) & 0xffcf;
        if ((*(ushort *)(iVar2 + 0x1ae) & 0x7ff) != unaff_s3) {
          uVar4 = 1;
          do {
            if (0xf00 < uVar4) {
                    /* WARNING: Subroutine does not return */
              printf(s_SPU_T_O___s__80024a14,s_wait__dmaf_clear_W__80024a48);
            }
            uVar4 = uVar4 + 1;
          } while ((*(ushort *)(DAT_800b47c4 + 0x1ae) & 0x7ff) != unaff_s3);
        }
        return;
      }
      unaff_s0 = 0x40;
      if (unaff_s1 < 0x41) {
        unaff_s0 = unaff_s1;
      }
      iVar3 = 0;
      if (0 < (int)unaff_s0) {
        do {
          uVar1 = *unaff_s2;
          unaff_s2 = unaff_s2 + 1;
          iVar3 = iVar3 + 2;
          *(undefined2 *)(iVar2 + 0x1a8) = uVar1;
        } while (iVar3 < (int)unaff_s0);
      }
      *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) & 0xffcf | 0x10;
      _spu_Fw1ts();
    } while ((*(ushort *)(DAT_800b47c4 + 0x1ae) & 0x400) == 0);
    uVar4 = 1;
    do {
      if (0xf00 < uVar4) {
                    /* WARNING: Subroutine does not return */
        printf(s_SPU_T_O___s__80024a14,s_wait__wrdy_H__>_L__80024a34);
      }
      uVar4 = uVar4 + 1;
    } while ((*(ushort *)(DAT_800b47c4 + 0x1ae) & 0x400) != 0);
  } while( true );
}



/* 8009f568 */
/* existing catalogue symbol. loop / invokes _spu_Fw1ts, printf */


void SPU_OBJ_390(void)

{
  undefined2 uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint unaff_s0;
  uint unaff_s1;
  undefined2 *unaff_s2;
  ushort unaff_s3;
  
  do {
    do {
      unaff_s1 = unaff_s1 - unaff_s0;
      _spu_Fw1ts();
      _spu_Fw1ts();
      iVar2 = DAT_800b47c4;
      if (unaff_s1 == 0) {
        *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) & 0xffcf;
        if ((*(ushort *)(iVar2 + 0x1ae) & 0x7ff) != unaff_s3) {
          uVar4 = 1;
          do {
            if (0xf00 < uVar4) {
                    /* WARNING: Subroutine does not return */
              printf(s_SPU_T_O___s__80024a14,s_wait__dmaf_clear_W__80024a48);
            }
            uVar4 = uVar4 + 1;
          } while ((*(ushort *)(DAT_800b47c4 + 0x1ae) & 0x7ff) != unaff_s3);
        }
        return;
      }
      unaff_s0 = 0x40;
      if (unaff_s1 < 0x41) {
        unaff_s0 = unaff_s1;
      }
      iVar3 = 0;
      if (0 < (int)unaff_s0) {
        do {
          uVar1 = *unaff_s2;
          unaff_s2 = unaff_s2 + 1;
          iVar3 = iVar3 + 2;
          *(undefined2 *)(iVar2 + 0x1a8) = uVar1;
        } while (iVar3 < (int)unaff_s0);
      }
      *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) & 0xffcf | 0x10;
      _spu_Fw1ts();
    } while ((*(ushort *)(DAT_800b47c4 + 0x1ae) & 0x400) == 0);
    uVar4 = 1;
    do {
      if (0xf00 < uVar4) {
                    /* WARNING: Subroutine does not return */
        printf(s_SPU_T_O___s__80024a14,s_wait__wrdy_H__>_L__80024a34);
      }
      uVar4 = uVar4 + 1;
    } while ((*(ushort *)(DAT_800b47c4 + 0x1ae) & 0x400) != 0);
  } while( true );
}



/* 8009f5d4 */
/* existing catalogue symbol. body: return; */


void SPU_OBJ_424(void)

{
  return;
}



/* 8009f5fc */
/* existing catalogue symbol. body: return; */


void SPU_OBJ_424(void)

{
  return;
}



/* 8009f618 */
/* existing catalogue symbol. loop / indirect call expression / invokes DeliverEvent, SPU_OBJ_4EC, _spu_Fw1ts */


void _spu_FiDMA(void)

{
  int iVar1;
  uint uVar2;
  
  if (DAT_800b4814 == 0) {
    _spu_Fw1ts();
  }
  iVar1 = DAT_800b47c4;
  *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) & 0xffcf;
  if ((*(ushort *)(iVar1 + 0x1aa) & 0x30) != 0) {
    uVar2 = 1;
    do {
      if (0xf00 < uVar2) break;
      uVar2 = uVar2 + 1;
    } while ((*(ushort *)(iVar1 + 0x1aa) & 0x30) != 0);
  }
  if (DAT_800b47fc != (code *)0x0) {
    (*DAT_800b47fc)();
    SPU_OBJ_4EC();
    return;
  }
  DeliverEvent(0xf0000009,0x20);
  return;
}



/* 8009f620 */
/* unresolved. loop / indirect call expression / invokes DeliverEvent, SPU_OBJ_4EC, _spu_Fw1ts */


void resident_entry_8009f620(void)

{
  int iVar1;
  int in_v0;
  uint uVar2;
  
  if (in_v0 == 0) {
    _spu_Fw1ts();
  }
  iVar1 = DAT_800b47c4;
  *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) & 0xffcf;
  if ((*(ushort *)(iVar1 + 0x1aa) & 0x30) != 0) {
    uVar2 = 1;
    do {
      if (0xf00 < uVar2) break;
      uVar2 = uVar2 + 1;
    } while ((*(ushort *)(iVar1 + 0x1aa) & 0x30) != 0);
  }
  if (DAT_800b47fc != (code *)0x0) {
    (*DAT_800b47fc)();
    SPU_OBJ_4EC();
    return;
  }
  DeliverEvent(0xf0000009,0x20);
  return;
}



/* 8009f6c4 */
/* existing catalogue symbol. body: return; */


void SPU_OBJ_4EC(void)

{
  return;
}



/* 8009f6d4 */
/* existing catalogue symbol. invokes SPU_OBJ_AB0, _spu_Fw1ts */


void _spu_Fr_(undefined4 param_1,undefined2 param_2,int param_3)

{
  *(undefined2 *)(DAT_800b47c4 + 0x1a6) = param_2;
  _spu_Fw1ts();
  *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 0x30;
  _spu_Fw1ts();
  SPU_OBJ_AB0();
  *DAT_800b47c8 = param_1;
  *DAT_800b47cc = param_3 << 0x10 | 0x10;
  DAT_800b4814 = 1;
  *DAT_800b47d0 = 0x1000200;
  return;
}



/* 8009f6dc */
/* unresolved. invokes SPU_OBJ_AB0, _spu_Fw1ts */


void resident_entry_8009f6dc(undefined4 param_1,undefined2 param_2,int param_3)

{
  int in_v0;
  
  *(undefined2 *)(in_v0 + 0x1a6) = param_2;
  _spu_Fw1ts();
  *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 0x30;
  _spu_Fw1ts();
  SPU_OBJ_AB0();
  *DAT_800b47c8 = param_1;
  *DAT_800b47cc = param_3 << 0x10 | 0x10;
  DAT_800b4814 = 1;
  *DAT_800b47d0 = 0x1000200;
  return;
}



/* 8009f77c */
/* existing catalogue symbol. loop / visible returns 0xfffffffe, 0 / invokes SPU_OBJ_78C, SPU_OBJ_814, SPU_OBJ_A88, SPU_OBJ_AB0 */


undefined4 _spu_t(int param_1,uint param_2,uint param_3)

{
  ushort uVar1;
  undefined4 uVar2;
  uint uVar3;
  ushort uVar4;
  
  if (param_1 == 1) {
    DAT_800b4814 = 0;
    if (*(short *)(DAT_800b47c4 + 0x1a6) != DAT_800b47dc) {
      uVar3 = 1;
      do {
        if (0xf00 < uVar3) {
          DAT_800b4814 = 0;
          return 0xfffffffe;
        }
        uVar3 = uVar3 + 1;
      } while (*(short *)(DAT_800b47c4 + 0x1a6) != DAT_800b47dc);
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) & 0xffcf | 0x20;
    uVar2 = SPU_OBJ_814();
    return uVar2;
  }
  if (param_1 < 2) {
    if (param_1 != 0) {
      uVar2 = SPU_OBJ_814();
      return uVar2;
    }
    DAT_800b4814 = 1;
    if (*(short *)(DAT_800b47c4 + 0x1a6) != DAT_800b47dc) {
      uVar3 = 1;
      do {
        if (0xf00 < uVar3) {
          DAT_800b4814 = 1;
          return 0xfffffffe;
        }
        uVar3 = uVar3 + 1;
      } while (*(short *)(DAT_800b47c4 + 0x1a6) != DAT_800b47dc);
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 0x30;
    uVar2 = SPU_OBJ_814();
    return uVar2;
  }
  if (param_1 == 2) {
    DAT_800b47dc = (short)(param_2 >> (DAT_800b47ec & 0x1f));
    *(short *)(DAT_800b47c4 + 0x1a6) = DAT_800b47dc;
    uVar2 = SPU_OBJ_814();
    return uVar2;
  }
  if (param_1 == 3) {
    uVar4 = 0x20;
    if (DAT_800b4814 == 1) {
      uVar4 = 0x30;
    }
    uVar3 = 1;
    uVar1 = *(ushort *)(DAT_800b47c4 + 0x1aa);
    while ((uVar1 & 0x30) != uVar4) {
      if (0xf00 < uVar3) {
        return 0xfffffffe;
      }
      uVar3 = uVar3 + 1;
      uVar1 = *(ushort *)(DAT_800b47c4 + 0x1aa);
    }
    if (DAT_800b4814 != 1) {
      SPU_OBJ_A88();
      DAT_800b481c = (param_3 >> 6) + (uint)((param_3 & 0x3f) != 0);
      DAT_800b4818 = param_2;
      *DAT_800b47c8 = param_2;
      *DAT_800b47cc = DAT_800b481c << 0x10 | 0x10;
      uVar2 = 0x1000201;
      if (DAT_800b4814 == 1) {
        uVar2 = 0x1000200;
      }
      *DAT_800b47d0 = uVar2;
      return 0;
    }
    SPU_OBJ_AB0();
    uVar2 = SPU_OBJ_78C();
    return uVar2;
  }
  uVar2 = SPU_OBJ_814();
  return uVar2;
}



/* 8009f78c */
/* unresolved. loop / visible returns 0xfffffffe, 0 / invokes SPU_OBJ_78C, SPU_OBJ_814, SPU_OBJ_A88, SPU_OBJ_AB0 */


undefined4 resident_entry_8009f78c(int param_1)

{
  ushort uVar1;
  undefined4 uVar2;
  uint uVar3;
  ushort uVar4;
  uint local_res4;
  uint local_res8;
  
  if (param_1 == 1) {
    DAT_800b4814 = 0;
    if (*(short *)(DAT_800b47c4 + 0x1a6) != DAT_800b47dc) {
      uVar3 = 1;
      do {
        if (0xf00 < uVar3) {
          DAT_800b4814 = 0;
          return 0xfffffffe;
        }
        uVar3 = uVar3 + 1;
      } while (*(short *)(DAT_800b47c4 + 0x1a6) != DAT_800b47dc);
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) & 0xffcf | 0x20;
    uVar2 = SPU_OBJ_814();
    return uVar2;
  }
  if (param_1 < 2) {
    if (param_1 != 0) {
      uVar2 = SPU_OBJ_814();
      return uVar2;
    }
    DAT_800b4814 = 1;
    if (*(short *)(DAT_800b47c4 + 0x1a6) != DAT_800b47dc) {
      uVar3 = 1;
      do {
        if (0xf00 < uVar3) {
          DAT_800b4814 = 1;
          return 0xfffffffe;
        }
        uVar3 = uVar3 + 1;
      } while (*(short *)(DAT_800b47c4 + 0x1a6) != DAT_800b47dc);
    }
    *(ushort *)(DAT_800b47c4 + 0x1aa) = *(ushort *)(DAT_800b47c4 + 0x1aa) | 0x30;
    uVar2 = SPU_OBJ_814();
    return uVar2;
  }
  if (param_1 == 2) {
    DAT_800b47dc = (short)(local_res4 >> (DAT_800b47ec & 0x1f));
    *(short *)(DAT_800b47c4 + 0x1a6) = DAT_800b47dc;
    uVar2 = SPU_OBJ_814();
    return uVar2;
  }
  if (param_1 == 3) {
    uVar4 = 0x20;
    if (DAT_800b4814 == 1) {
      uVar4 = 0x30;
    }
    uVar3 = 1;
    uVar1 = *(ushort *)(DAT_800b47c4 + 0x1aa);
    while ((uVar1 & 0x30) != uVar4) {
      if (0xf00 < uVar3) {
        return 0xfffffffe;
      }
      uVar3 = uVar3 + 1;
      uVar1 = *(ushort *)(DAT_800b47c4 + 0x1aa);
    }
    if (DAT_800b4814 != 1) {
      SPU_OBJ_A88();
      DAT_800b4818 = local_res4;
      DAT_800b481c = (local_res8 >> 6) + (uint)((local_res8 & 0x3f) != 0);
      *DAT_800b47c8 = local_res4;
      *DAT_800b47cc = DAT_800b481c << 0x10 | 0x10;
      uVar2 = 0x1000201;
      if (DAT_800b4814 == 1) {
        uVar2 = 0x1000200;
      }
      *DAT_800b47d0 = uVar2;
      return 0;
    }
    SPU_OBJ_AB0();
    uVar2 = SPU_OBJ_78C();
    return uVar2;
  }
  uVar2 = SPU_OBJ_814();
  return uVar2;
}



/* 8009f964 */
/* existing catalogue symbol. visible returns 0 */


undefined4 SPU_OBJ_78C(undefined4 param_1,undefined4 param_2,uint param_3)

{
  uint *unaff_s0;
  
  DAT_800b4818 = unaff_s0[-1];
  DAT_800b481c = (*unaff_s0 >> 6) + (uint)((*unaff_s0 & 0x3f) != 0);
  *DAT_800b47c8 = DAT_800b4818;
  *DAT_800b47cc = DAT_800b481c << 0x10 | 0x10;
  param_3 = param_3 | 0x201;
  if (DAT_800b4814 == 1) {
    param_3 = 0x1000200;
  }
  *DAT_800b47d0 = param_3;
  return 0;
}



/* 8009f9ec */
/* existing catalogue symbol. body: return; */


void SPU_OBJ_814(void)

{
  return;
}



/* 8009f9fc */
/* existing catalogue symbol. visible returns param_2 / invokes SPU_OBJ_280, SPU_OBJ_894, _spu_t */


undefined4 _spu_Fw(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  if (DAT_800b47e0 == 0) {
    _spu_t(2,(uint)DAT_800b47dc << (DAT_800b47ec & 0x1f));
    _spu_t(1);
    _spu_t(3,param_1,param_2);
    uVar1 = SPU_OBJ_894();
    return uVar1;
  }
  SPU_OBJ_280(param_1,param_2);
  return param_2;
}



/* 8009fa04 */
/* unresolved. visible returns param_2 / invokes SPU_OBJ_280, SPU_OBJ_894, _spu_t */


undefined4 resident_entry_8009fa04(undefined4 param_1,undefined4 param_2)

{
  int in_v0;
  undefined4 uVar1;
  
  if (in_v0 == 0) {
    _spu_t(2,(uint)DAT_800b47dc << (DAT_800b47ec & 0x1f));
    _spu_t(1);
    _spu_t(3,param_1,param_2);
    uVar1 = SPU_OBJ_894();
    return uVar1;
  }
  SPU_OBJ_280(param_1,param_2);
  return param_2;
}



/* 8009fa6c */
/* existing catalogue symbol. body: return; */


void SPU_OBJ_894(void)

{
  return;
}



/* 8009fa80 */
/* existing catalogue symbol. visible returns param_2 / invokes _spu_t */


undefined4 _spu_Fr(undefined4 param_1,undefined4 param_2)

{
  _spu_t(2,(uint)DAT_800b47dc << (DAT_800b47ec & 0x1f));
  _spu_t(0);
  _spu_t(3,param_1,param_2);
  return param_2;
}



/* 8009fae4 */
/* existing catalogue symbol. invokes SPU_OBJ_948 */


void _spu_FsetRXX(int param_1,uint param_2,int param_3)

{
  if (param_3 == 0) {
    *(short *)(param_1 * 2 + DAT_800b47c4) = (short)param_2;
    SPU_OBJ_948();
    return;
  }
  *(short *)(param_1 * 2 + DAT_800b47c4) = (short)(param_2 >> (DAT_800b47ec & 0x1f));
  return;
}



/* 8009fb20 */
/* existing catalogue symbol. body: return; */


void SPU_OBJ_948(void)

{
  return;
}



/* 8009fb28 */
/* existing catalogue symbol. visible returns param_2 / invokes SPU_OBJ_9EC, trap */


uint _spu_FsetRXXa(int param_1,uint param_2)

{
  uint uVar1;
  
  if (DAT_800b47e8 != 0) {
    if (DAT_800b47f0 == 0) {
      trap(0x1c00);
    }
    if (param_2 % DAT_800b47f0 != 0) {
      param_2 = param_2 + DAT_800b47f0 & ~DAT_800b47f4;
    }
  }
  if (param_1 != -2) {
    if (param_1 == -1) {
      uVar1 = SPU_OBJ_9EC();
      return uVar1;
    }
    *(short *)(param_1 * 2 + DAT_800b47c4) = (short)(param_2 >> (DAT_800b47ec & 0x1f));
    return param_2;
  }
  uVar1 = SPU_OBJ_9EC();
  return uVar1;
}



/* 8009fbc4 */
/* existing catalogue symbol. body: return; */


void SPU_OBJ_9EC(void)

{
  return;
}



/* 8009fbcc */
/* existing catalogue symbol. invokes SPU_OBJ_A28 */


uint _spu_FgetRXXa(int param_1,int param_2)

{
  uint uVar1;
  
  if (param_2 != -1) {
    uVar1 = SPU_OBJ_A28();
    return uVar1;
  }
  return (uint)*(ushort *)(param_1 * 2 + DAT_800b47c4);
}



/* 8009fc00 */
/* existing catalogue symbol. body: return; */


void SPU_OBJ_A28(void)

{
  return;
}



/* 8009fc08 */
/* existing catalogue symbol. invokes SPU_OBJ_A7C */


void _spu_FsetPCR(int param_1)

{
  *DAT_800b47d4 = *DAT_800b47d4 & 0xfff8ffff;
  if (param_1 != 0) {
    SPU_OBJ_A7C(0x30000);
    return;
  }
  *DAT_800b47d4 = *DAT_800b47d4 | 0x50000;
  return;
}



/* 8009fc54 */
/* existing catalogue symbol. Purpose unresolved */


void SPU_OBJ_A7C(uint param_1)

{
  uint *in_v0;
  uint in_v1;
  
  *in_v0 = in_v1 | param_1;
  return;
}



/* 8009fc60 */
/* existing catalogue symbol. body: *DAT_800b47d8 = *DAT_800b47d8 & 0xf0ffffff | 0x20000000; return; */


void SPU_OBJ_A88(void)

{
  *DAT_800b47d8 = *DAT_800b47d8 & 0xf0ffffff | 0x20000000;
  return;
}



/* 8009fc88 */
/* existing catalogue symbol. body: *DAT_800b47d8 = *DAT_800b47d8 & 0xf0ffffff | 0x22000000; return; */


void SPU_OBJ_AB0(void)

{
  *DAT_800b47d8 = *DAT_800b47d8 & 0xf0ffffff | 0x22000000;
  return;
}



/* 8009fcb0 */
/* existing catalogue symbol. invokes SPU_OBJ_B18 / body: SPU_OBJ_B18(); return; */


void _spu_Fw1ts(void)

{
  SPU_OBJ_B18();
  return;
}



/* 8009fcf0 */
/* existing catalogue symbol. loop */


void SPU_OBJ_B18(void)

{
  int local_res0;
  
  for (; local_res0 < 0x3c; local_res0 = local_res0 + 1) {
  }
  return;
}



/* 8009fd18 */
/* unresolved. invokes DMACallback / body: DMACallback(4,param_1); return; */


/* Possible S_DCB.OBJ/_SpuDataCallback */

void resident_entry_8009fd18(undefined4 param_1)

{
  DMACallback(4,param_1);
  return;
}



/* 8009fd48 */
/* existing catalogue symbol. invokes _SpuInit / body: _SpuInit(); return; */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* Possible S_I.OBJ/SpuInit */

void SsUtReverbOff(void)

{
  _SpuInit();
  return;
}



/* 8009fd68 */
/* unresolved. invokes CloseEvent, DisableEvent */


/* Possible S_Q.OBJ/SpuQuit */

void resident_entry_8009fd68(void)

{
  if (DAT_800b47b4 == 1) {
    DAT_800b47b4 = 0;
    resident_entry_800af3b8();
    DAT_800b47fc = 0;
    DAT_800b4800 = 0;
    resident_entry_8009fd18(0);
    CloseEvent(DAT_800b474c);
    DisableEvent(DAT_800b474c);
    resident_entry_800af3c8();
  }
  return;
}



/* 8009fde8 */
/* unresolved. invokes _SpuIsInAllocateArea_ */


undefined4 resident_entry_8009fde8(int param_1)

{
  ushort uVar1;
  int iVar2;
  
  if (param_1 == 0) {
    DAT_800b4758 = 0;
    uVar1 = *(ushort *)(DAT_800b47c4 + 0x1aa) & 0xff7f;
  }
  else {
    if (param_1 != 1) {
      return DAT_800b4758;
    }
    if ((DAT_800b475c == 1) || (iVar2 = _SpuIsInAllocateArea_(DAT_800b4760), iVar2 == 0)) {
      uVar1 = *(ushort *)(DAT_800b47c4 + 0x1aa) | 0x80;
      DAT_800b4758 = 1;
    }
    else {
      DAT_800b4758 = 0;
      uVar1 = *(ushort *)(DAT_800b47c4 + 0x1aa) & 0xff7f;
    }
  }
  *(ushort *)(DAT_800b47c4 + 0x1aa) = uVar1;
  return DAT_800b4758;
}



/* 8009feb8 */
/* existing catalogue symbol. loop / visible returns 0, 1 / invokes S_M_UTIL_OBJ_78 */


undefined4 _SpuIsInAllocateArea(uint param_1)

{
  undefined4 uVar1;
  uint uVar2;
  uint *puVar3;
  
  puVar3 = DAT_800b482c;
  if (DAT_800b482c == (uint *)0x0) {
    uVar1 = S_M_UTIL_OBJ_78();
    return uVar1;
  }
  do {
    uVar2 = *puVar3;
    if ((uVar2 & 0x80000000) == 0) {
      if ((uVar2 & 0x40000000) != 0) {
        return 0;
      }
      if (param_1 <= (uVar2 & 0xfffffff)) {
        return 1;
      }
      if (param_1 < (uVar2 & 0xfffffff) + puVar3[1]) {
        return 1;
      }
    }
    puVar3 = puVar3 + 2;
  } while( true );
}



/* 8009fee4 */
/* existing catalogue symbol. loop / visible returns 0, 1 */


undefined4 S_M_UTIL_OBJ_2C(uint param_1,uint *param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint in_t0;
  
  do {
    uVar1 = *param_2;
    if ((uVar1 & in_t0) == 0) {
      if ((uVar1 & param_4) != 0) {
        return 0;
      }
      if (param_1 <= (uVar1 & param_3)) {
        return 1;
      }
      if (param_1 < (uVar1 & param_3) + param_2[1]) {
        return 1;
      }
    }
    param_2 = param_2 + 2;
  } while( true );
}



/* 8009ff30 */
/* existing catalogue symbol. body: return; */


void S_M_UTIL_OBJ_78(void)

{
  return;
}



/* 8009ff38 */
/* existing catalogue symbol. loop / visible returns 0, 1 / invokes S_M_UTIL_OBJ_104 */


undefined4 _SpuIsInAllocateArea_(int param_1)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  uint *puVar4;
  
  uVar3 = param_1 << (DAT_800b47ec & 0x1f);
  puVar4 = DAT_800b482c;
  if (DAT_800b482c == (uint *)0x0) {
    uVar1 = S_M_UTIL_OBJ_104();
    return uVar1;
  }
  do {
    uVar2 = *puVar4;
    if ((uVar2 & 0x80000000) == 0) {
      if ((uVar2 & 0x40000000) != 0) {
        return 0;
      }
      if (uVar3 <= (uVar2 & 0xfffffff)) {
        return 1;
      }
      if (uVar3 < (uVar2 & 0xfffffff) + puVar4[1]) {
        return 1;
      }
    }
    puVar4 = puVar4 + 2;
  } while( true );
}



/* 8009ff70 */
/* existing catalogue symbol. loop / visible returns 0, 1 */


undefined4 S_M_UTIL_OBJ_B8(uint param_1,uint *param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint in_t0;
  
  do {
    uVar1 = *param_2;
    if ((uVar1 & in_t0) == 0) {
      if ((uVar1 & param_4) != 0) {
        return 0;
      }
      if (param_1 <= (uVar1 & param_3)) {
        return 1;
      }
      if (param_1 < (uVar1 & param_3) + param_2[1]) {
        return 1;
      }
    }
    param_2 = param_2 + 2;
  } while( true );
}



/* 8009ffbc */
/* existing catalogue symbol. body: return; */


void S_M_UTIL_OBJ_104(void)

{
  return;
}



/* 8009ffc8 */
/* existing catalogue symbol. loop / visible returns 0 / invokes S_SRMP_OBJ_158, S_SRMP_OBJ_168, S_SRMP_OBJ_31C, S_SRMP_OBJ_424, S_SRMP_OBJ_4A4, SpuClearReverbWorkArea, _SpuIsInAllocateArea_, _spu_setReverbAttr */


/* WARNING: Removing unreachable block (ram,0x800a032c) */
/* WARNING: Removing unreachable block (ram,0x800a0350) */
/* WARNING: Removing unreachable block (ram,0x800a03c8) */
/* WARNING: Removing unreachable block (ram,0x800a0434) */
/* WARNING: Removing unreachable block (ram,0x800a044c) */

long SpuSetReverbModeParam(SpuReverbAttr *attr)

{
  undefined uVar1;
  bool bVar2;
  bool bVar3;
  bool bVar4;
  int iVar5;
  long lVar6;
  undefined *puVar7;
  uint *puVar8;
  uint uVar9;
  uint local_78;
  short local_74;
  short local_72;
  undefined2 local_66;
  short local_60;
  short local_5e;
  short local_5c;
  short local_5a;
  short local_54;
  short local_52;
  short local_40;
  short local_3e;
  short local_3c;
  short local_3a;
  uint local_30;
  
  bVar3 = false;
  local_30 = 0;
  uVar9 = attr->mask;
  bVar4 = false;
  bVar2 = uVar9 == 0;
  local_78 = 0;
  if ((!bVar2) && ((uVar9 & 1) == 0)) {
    if ((((bVar2) || ((uVar9 & 8) != 0)) && ((int)DAT_800b4768 < 9)) && (6 < (int)DAT_800b4768)) {
      bVar3 = true;
      puVar8 = &local_78;
      iVar5 = 0x43;
      puVar7 = &DAT_800b4d84 + DAT_800b4768 * 0x44;
      do {
        uVar1 = *puVar7;
        puVar7 = puVar7 + 1;
        iVar5 = iVar5 + -1;
        *(undefined *)puVar8 = uVar1;
        puVar8 = (uint *)((int)puVar8 + 1);
      } while (iVar5 != -1);
      local_78 = 0xc011c00;
      DAT_800b4770 = attr->delay;
      local_60 = (short)((DAT_800b4770 * 0x2000) / 0x7f) - local_74;
      local_40 = (short)((DAT_800b4770 * 0x1000) / 0x7f);
      local_5e = local_40 - local_72;
      local_54 = local_52 + local_40;
      local_5c = local_5a + local_40;
      local_3e = local_3a + local_40;
      local_40 = local_3c + local_40;
    }
    if (((bVar2) || ((uVar9 & 0x10) != 0)) && (((int)DAT_800b4768 < 9 && (6 < (int)DAT_800b4768))))
    {
      bVar4 = true;
      puVar8 = &local_78;
      if (!bVar3) {
        iVar5 = 0x43;
        puVar7 = &DAT_800b4d84 + DAT_800b4768 * 0x44;
        do {
          uVar1 = *puVar7;
          puVar7 = puVar7 + 1;
          iVar5 = iVar5 + -1;
          *(undefined *)puVar8 = uVar1;
          puVar8 = (uint *)((int)puVar8 + 1);
        } while (iVar5 != -1);
        lVar6 = S_SRMP_OBJ_31C();
        return lVar6;
      }
      local_78 = local_78 | 0x80;
      DAT_800b4774 = attr->feedback;
      local_66 = (undefined2)((DAT_800b4774 * 0x8100) / 0x7f);
    }
    if ((bVar2) || ((uVar9 & 2) != 0)) {
      *(short *)(DAT_800b47c4 + 0x184) = (attr->depth).left;
      DAT_800b476c = (attr->depth).left;
    }
    if ((!bVar2) && ((uVar9 & 4) == 0)) {
      if ((bVar3) || (bVar4)) {
        _spu_setReverbAttr(&local_78);
      }
      if (local_30 != 0) {
        SpuClearReverbWorkArea(DAT_800b4768);
      }
      return 0;
    }
    *(short *)(DAT_800b47c4 + 0x186) = (attr->depth).right;
    DAT_800b476e = (attr->depth).right;
    lVar6 = S_SRMP_OBJ_424();
    return lVar6;
  }
  uVar9 = attr->mode;
  bVar2 = (uVar9 & 0x100) != 0;
  if (bVar2) {
    uVar9 = uVar9 & 0xfffffeff;
  }
  local_30 = (uint)bVar2;
  if ((9 < uVar9) || (iVar5 = _SpuIsInAllocateArea_((&DAT_800b4d54)[uVar9]), iVar5 != 0)) {
    lVar6 = S_SRMP_OBJ_4A4();
    return lVar6;
  }
  puVar8 = &local_78;
  iVar5 = 0x43;
  DAT_800b4760 = (&DAT_800b4d54)[uVar9];
  puVar7 = &DAT_800b4d84 + uVar9 * 0x44;
  do {
    uVar1 = *puVar7;
    puVar7 = puVar7 + 1;
    iVar5 = iVar5 + -1;
    *(undefined *)puVar8 = uVar1;
    puVar8 = (uint *)((int)puVar8 + 1);
  } while (iVar5 != -1);
  DAT_800b4768 = uVar9;
  if (uVar9 == 7) {
    DAT_800b4774 = 0x7f;
    DAT_800b4770 = 0x7f;
    lVar6 = S_SRMP_OBJ_168();
    return lVar6;
  }
  if (uVar9 == 8) {
    DAT_800b4774 = 0;
    DAT_800b4770 = 0x7f;
    lVar6 = S_SRMP_OBJ_168();
    return lVar6;
  }
  lVar6 = S_SRMP_OBJ_158();
  return lVar6;
}



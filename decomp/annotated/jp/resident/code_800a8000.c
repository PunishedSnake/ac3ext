/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800a808c */
/* upstream candidate. body: return DAT_800bb966; */


/* Possible S_003.OBJ/CdStatus
   Possible S_004.OBJ/CdMode
   Possible S_005.OBJ/CdLastCom */

undefined resident_get_graph_debug_800a808c(void)

{
  return DAT_800bb966;
}



/* 800a809c */
/* unresolved. Purpose unresolved */


undefined4 resident_entry_800a809c(undefined4 param_1)

{
  undefined4 uVar1;
  
  if (1 < DAT_800bb966) {
    uVar1 = (*(code *)PTR_printf_800bb960)(s_DrawSyncCallback__08x_____80025110,param_1);
    return uVar1;
  }
  uVar1 = DAT_800bb970;
  DAT_800bb970 = param_1;
  return uVar1;
}



/* 800a80fc */
/* unresolved. Purpose unresolved */


void resident_entry_800a80fc(int param_1)

{
  undefined4 uVar1;
  
  if (1 < DAT_800bb966) {
    (*(code *)PTR_printf_800bb960)(s_SetDispMask__d_____8002512c,param_1);
    return;
  }
  if (param_1 == 0) {
    resident_gpu_memset_800aad20(&DAT_800bb9d0,0xffffffff,0x14);
  }
  uVar1 = 0x3000001;
  if (param_1 != 0) {
    uVar1 = 0x3000000;
  }
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x10))(uVar1);
  return;
}



/* 800a8194 */
/* unresolved. Purpose unresolved */


void resident_entry_800a8194(undefined4 param_1)

{
  if (1 < DAT_800bb966) {
    (*(code *)PTR_printf_800bb960)(s_DrawSync__d_____80025140,param_1);
    return;
  }
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x3c))(param_1);
  return;
}



/* 800a819c */
/* unresolved. Purpose unresolved */


void resident_entry_800a819c(undefined4 param_1)

{
  uint in_v0;
  
  if (1 < in_v0) {
    (*(code *)PTR_printf_800bb960)(s_DrawSync__d_____80025140,param_1);
    return;
  }
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x3c))(param_1);
  return;
}



/* 800a81fc */
/* upstream candidate. Purpose unresolved */


void resident_gpu_check_rect_800a81fc(undefined4 param_1,short *param_2)

{
  int iVar1;
  char *pcVar2;
  int iVar3;
  
  if (DAT_800bb966 == '\x01') {
    iVar3 = (int)param_2[2];
    if ((iVar3 <= DAT_800bb968) && (iVar3 + *param_2 <= (int)DAT_800bb968)) {
      iVar1 = (int)param_2[1];
      if (((iVar1 <= DAT_800bb96a) &&
          (((iVar1 + param_2[3] <= (int)DAT_800bb96a && (0 < iVar3)) && (-1 < *param_2)))) &&
         ((-1 < iVar1 && (0 < param_2[3])))) {
        return;
      }
    }
    pcVar2 = s__s_bad_RECT_80025154;
  }
  else {
    if (DAT_800bb966 != '\x02') {
      return;
    }
    pcVar2 = &DAT_80025174;
  }
  (*(code *)PTR_printf_800bb960)(pcVar2,param_1);
  return;
}



/* 800a82e0 */
/* unresolved. Purpose unresolved */


void resident_entry_800a82e0(void)

{
  short *unaff_s0;
  int param_5;
  
  param_5 = (int)unaff_s0[3];
  (*(code *)PTR_printf_800bb960)
            (s___d__d____d__d__80025160,(int)*unaff_s0,(int)unaff_s0[1],(int)unaff_s0[2]);
  return;
}



/* 800a8308 */
/* listing expression. body: return; */


void resident_empty_return_800a8308(void)

{
  return;
}



/* 800a8318 */
/* reviewed listing. Purpose unresolved */


void resident_ClearImage_800a8318(undefined4 param_1,uint param_2,uint param_3,uint param_4)

{
  resident_gpu_check_rect_800a81fc(s_ClearImage_80025178,param_1);
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 8))
            (*(undefined4 *)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0xc),param_1,8,
             (param_4 & 0xff) << 0x10 | (param_3 & 0xff) << 8 | param_2 & 0xff);
  return;
}



/* 800a83a8 */
/* unresolved. Purpose unresolved */


void resident_entry_800a83a8(undefined4 param_1,uint param_2,uint param_3,uint param_4)

{
  resident_gpu_check_rect_800a81fc(s_ClearImage2_80025184,param_1);
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 8))
            (*(undefined4 *)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0xc),param_1,8,
             (param_4 & 0xff) << 0x10 | (param_3 & 0xff) << 8 | 0x80000000 | param_2 & 0xff);
  return;
}



/* 800a8440 */
/* reviewed listing. Purpose unresolved */


void resident_LoadImage_800a8440(undefined4 param_1,undefined4 param_2)

{
  resident_gpu_check_rect_800a81fc(s_LoadImage_80025190,param_1);
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 8))
            (*(undefined4 *)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x20),param_1,8,
             param_2);
  return;
}



/* 800a84a0 */
/* unresolved. Purpose unresolved */


void resident_entry_800a84a0(undefined4 param_1,undefined4 param_2)

{
  resident_gpu_check_rect_800a81fc(s_StoreImage_8002519c,param_1);
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 8))
            (*(undefined4 *)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x1c),param_1,8,
             param_2);
  return;
}



/* 800a8500 */
/* reviewed listing. Purpose unresolved */


undefined4 resident_MoveImage_800a8500(undefined4 *param_1,uint param_2,int param_3)

{
  undefined4 uVar1;
  
  resident_gpu_check_rect_800a81fc(s_MoveImage_800251a8,param_1);
  uVar1 = 0xffffffff;
  if (*(short *)(param_1 + 1) != 0) {
    if (*(short *)((int)param_1 + 6) == 0) {
      uVar1 = 0xffffffff;
    }
    else {
      DAT_800bba08 = param_3 << 0x10 | param_2 & 0xffff;
      DAT_800bba04 = *param_1;
      DAT_800bba0c = param_1[1];
      uVar1 = (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 8))
                        (*(undefined4 *)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x18)
                         ,&DAT_800bb9fc,0x14,0);
    }
  }
  return uVar1;
}



/* 800a85b8 */
/* unresolved. loop */


void resident_entry_800a85b8(uint *param_1,int param_2)

{
  if (1 < DAT_800bb966) {
    (*(code *)PTR_printf_800bb960)(s_ClearOTag__08x__d_____800251b4,param_1,param_2);
    return;
  }
  for (param_2 = param_2 + -1; param_2 != 0; param_2 = param_2 + -1) {
    *(undefined *)((int)param_1 + 3) = 0;
    *param_1 = *param_1 & 0xff000000 | (uint)(param_1 + 1) & 0xffffff;
    param_1 = param_1 + 1;
  }
  DAT_800bba24 = 0x40bba10;
  *param_1 = 0xbba24;
  return;
}



/* 800a85c0 */
/* reviewed listing. loop */


void resident_ClearOTag_800a85c0(uint *param_1,int param_2)

{
  uint in_v0;
  
  if (1 < in_v0) {
    (*(code *)PTR_printf_800bb960)(s_ClearOTag__08x__d_____800251b4,param_1,param_2);
    return;
  }
  for (param_2 = param_2 + -1; param_2 != 0; param_2 = param_2 + -1) {
    *(undefined *)((int)param_1 + 3) = 0;
    *param_1 = *param_1 & 0xff000000 | (uint)(param_1 + 1) & 0xffffff;
    param_1 = param_1 + 1;
  }
  DAT_800bba24 = 0x40bba10;
  *param_1 = 0xbba24;
  return;
}



/* 800a8680 */
/* unresolved. Purpose unresolved */


void resident_entry_800a8680(undefined4 *param_1,undefined4 param_2)

{
  if (1 < DAT_800bb966) {
    (*(code *)PTR_printf_800bb960)(s_ClearOTagR__08x__d_____800251cc,param_1,param_2);
    return;
  }
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x2c))(param_1,param_2);
  DAT_800bba24 = 0x40bba10;
  *param_1 = 0xbba24;
  return;
}



/* 800a8688 */
/* reviewed listing. Purpose unresolved */


void resident_ClearOTagR_800a8688(undefined4 *param_1,undefined4 param_2)

{
  uint in_v0;
  
  if (1 < in_v0) {
    (*(code *)PTR_printf_800bb960)(s_ClearOTagR__08x__d_____800251cc,param_1,param_2);
    return;
  }
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x2c))(param_1,param_2);
  DAT_800bba24 = 0x40bba10;
  *param_1 = 0xbba24;
  return;
}



/* 800a872c */
/* unresolved. Purpose unresolved */


void resident_entry_800a872c(int param_1)

{
  undefined uVar1;
  
  uVar1 = *(undefined *)(param_1 + 3);
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x3c))(0);
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x14))(param_1 + 4,uVar1);
  return;
}



/* 800a8788 */
/* unresolved. Purpose unresolved */


void resident_entry_800a8788(undefined4 param_1)

{
  if (1 < DAT_800bb966) {
    (*(code *)PTR_printf_800bb960)(s_DrawOTag__08x_____800251e4,param_1);
    return;
  }
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 8))
            (*(undefined4 *)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x18),param_1,0,0
            );
  return;
}



/* 800a8790 */
/* unresolved. Purpose unresolved */


void resident_entry_800a8790(undefined4 param_1)

{
  uint in_v0;
  
  if (1 < in_v0) {
    (*(code *)PTR_printf_800bb960)(s_DrawOTag__08x_____800251e4,param_1);
    return;
  }
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 8))
            (*(undefined4 *)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x18),param_1,0,0
            );
  return;
}



/* 800a87f8 */
/* reviewed listing. visible returns param_1 / invokes memcpy */


uchar * resident_PutDrawEnv_800a87f8(uchar *param_1)

{
  undefined *puVar1;
  uchar *puVar2;
  
  if (1 < DAT_800bb966) {
    puVar2 = (uchar *)(*(code *)PTR_printf_800bb960)(s_PutDrawEnv__08x_____800251f8,param_1);
    return puVar2;
  }
  resident_entry_800a91d8(param_1 + 0x1c,param_1);
  puVar1 = PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c;
  *(uint *)(param_1 + 0x1c) = *(uint *)(param_1 + 0x1c) | 0xffffff;
  (**(code **)(puVar1 + 8))(*(undefined4 *)(puVar1 + 0x18),param_1 + 0x1c,0x40,0);
  memcpy(&DAT_800bb974,param_1,0x5c);
  return param_1;
}



/* 800a88b8 */
/* reviewed listing. invokes memcpy */


void resident_DrawOTagEnv_800a88b8(uint param_1,uchar *param_2)

{
  undefined *puVar1;
  
  if (1 < DAT_800bb966) {
    (*(code *)PTR_printf_800bb960)(s_DrawOTagEnv__08x__08x_____80025210,param_1,param_2);
    return;
  }
  resident_entry_800a91d8(param_2 + 0x1c,param_2);
  puVar1 = PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c;
  *(uint *)(param_2 + 0x1c) = *(uint *)(param_2 + 0x1c) & 0xff000000 | param_1 & 0xffffff;
  (**(code **)(puVar1 + 8))(*(undefined4 *)(puVar1 + 0x18),param_2 + 0x1c,0x40,0);
  memcpy(&DAT_800bb974,param_2,0x5c);
  return;
}



/* 800a8990 */
/* unresolved. visible returns param_1 / invokes memcpy / body: memcpy(param_1,&DAT_800bb974,0x5c); return param_1; */


uchar * resident_entry_800a8990(uchar *param_1)

{
  memcpy(param_1,&DAT_800bb974,0x5c);
  return param_1;
}



/* 800a89c4 */
/* unresolved. visible returns param_1 / invokes memcpy */


ushort * resident_entry_800a89c4(ushort *param_1)

{
  ushort uVar1;
  bool bVar2;
  char cVar3;
  ushort *puVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  uint uVar11;
  uint uVar12;
  
  uVar11 = 0x8000000;
  if (1 < DAT_800bb966) {
    puVar4 = (ushort *)(*(code *)PTR_printf_800bb960)(s_PutDispEnv__08x_____8002522c,param_1);
    return puVar4;
  }
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x10))
            ((param_1[1] & 0x3ff) << 10 | *param_1 & 0x3ff | 0x5000000);
  if ((((DAT_800bb9e0 != *(int *)(param_1 + 8)) || (DAT_800bb9d0 != *param_1)) ||
      (DAT_800bb9d2 != param_1[1])) ||
     ((DAT_800bb9d4 != param_1[2] || (DAT_800bb9d6 != param_1[3])))) {
    cVar3 = resident_get_video_mode_800a2d3c();
    *(char *)(param_1 + 9) = cVar3;
    if (cVar3 == '\x01') {
      uVar11 = 0x8000008;
    }
    if (*(char *)((int)param_1 + 0x11) != '\0') {
      uVar11 = uVar11 | 0x10;
    }
    if (*(char *)(param_1 + 8) != '\0') {
      uVar11 = uVar11 | 0x20;
    }
    if (DAT_800bb967 != '\0') {
      uVar11 = uVar11 | 0x80;
    }
    uVar1 = param_1[2];
    if (0x118 < (short)uVar1) {
      if ((short)uVar1 < 0x161) {
        uVar11 = uVar11 | 1;
      }
      else if ((short)uVar1 < 0x191) {
        uVar11 = uVar11 | 0x40;
      }
      else if ((short)uVar1 < 0x231) {
        uVar11 = uVar11 | 2;
      }
      else {
        uVar11 = uVar11 | 3;
      }
    }
    bVar2 = (short)param_1[3] < 0x121;
    if (*(char *)(param_1 + 9) == '\0') {
      bVar2 = (short)param_1[3] < 0x101;
    }
    if (!bVar2) {
      uVar11 = uVar11 | 0x24;
    }
    (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x10))(uVar11);
    *(undefined *)(param_1 + 9) = 8;
  }
  if (((DAT_800bb9d8 == param_1[4]) && (DAT_800bb9da == param_1[5])) &&
     ((DAT_800bb9dc == param_1[6] &&
      ((DAT_800bb9de == param_1[7] && (*(char *)(param_1 + 9) != '\b')))))) goto LAB_800a8e8c;
  cVar3 = resident_get_video_mode_800a2d3c();
  *(char *)(param_1 + 9) = cVar3;
  uVar11 = (int)(short)param_1[5] + 0x13;
  if (cVar3 == '\0') {
    uVar11 = (int)(short)param_1[5] + 0x10;
  }
  uVar12 = uVar11 + (int)(short)param_1[7];
  if ((short)param_1[7] == 0) {
    uVar12 = uVar11 + 0xf0;
  }
  uVar1 = param_1[2];
  iVar10 = 0;
  if ((((0x118 < (short)uVar1) && (iVar10 = 1, 0x160 < (short)uVar1)) &&
      (iVar10 = 2, 400 < (short)uVar1)) && (iVar10 = 4, (short)uVar1 < 0x231)) {
    iVar10 = 3;
  }
  iVar5 = ((uint)*(byte *)(param_1 + 9) * 5 + iVar10) * 4;
  iVar6 = (uint)*(ushort *)(&DAT_800bba3a + iVar5) - (uint)*(ushort *)(&DAT_800bba38 + iVar5);
  uVar8 = (uint)*(ushort *)(&DAT_800bba38 + iVar5) +
          (int)(short)param_1[4] * (uint)(byte)(&DAT_800bba60)[iVar10];
  if ((short)param_1[6] != 0) {
    iVar6 = iVar6 * (short)param_1[6] >> 8;
  }
  uVar7 = uVar8 + iVar6;
  if (*(char *)(param_1 + 9) == '\0') {
    uVar9 = 500;
    if ((499 < (int)uVar8) && (uVar9 = 0xcb2, (int)uVar8 < 0xcb3)) {
      uVar9 = uVar8;
    }
    uVar8 = uVar9 + (uint)(byte)(&DAT_800bba60)[iVar10] * 4;
    if (((int)uVar8 <= (int)uVar7) && (uVar8 = 0xcda, (int)uVar7 < 0xcdb)) {
      uVar8 = uVar7;
    }
    if ((int)uVar11 < 0x10) {
      uVar7 = 0x10;
    }
    else {
      uVar7 = 0x101;
      if ((int)uVar11 < 0x102) {
        uVar7 = uVar11;
      }
    }
    uVar11 = uVar7 + 2;
    bVar2 = (int)uVar12 < 0x103;
    if ((int)uVar11 <= (int)uVar12) {
      uVar11 = 0x102;
      goto LAB_800a8e24;
    }
  }
  else {
    uVar9 = 0x21c;
    if ((0x21b < (int)uVar8) && (uVar9 = 0xc94, (int)uVar8 < 0xc95)) {
      uVar9 = uVar8;
    }
    uVar8 = uVar9 + (uint)(byte)(&DAT_800bba60)[iVar10] * 4;
    if (((int)uVar8 <= (int)uVar7) && (uVar8 = 0xcbc, (int)uVar7 < 0xcbd)) {
      uVar8 = uVar7;
    }
    if ((int)uVar11 < 0x13) {
      uVar7 = 0x13;
    }
    else {
      uVar7 = 0x12f;
      if ((int)uVar11 < 0x130) {
        uVar7 = uVar11;
      }
    }
    bVar2 = (int)uVar12 < 0x132;
    uVar11 = uVar7 + 2;
    if ((int)(uVar7 + 2) <= (int)uVar12) {
      uVar11 = 0x131;
LAB_800a8e24:
      if (bVar2) {
        uVar11 = uVar12;
      }
    }
  }
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x10))
            ((uVar8 & 0xfff) << 0xc | uVar9 & 0xfff | 0x6000000);
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x10))
            ((uVar11 & 0x3ff) << 10 | uVar7 & 0x3ff | 0x7000000);
LAB_800a8e8c:
  memcpy((uchar *)&DAT_800bb9d0,(uchar *)param_1,0x14);
  return param_1;
}



/* 800a8ebc */
/* unresolved. visible returns param_1 / invokes memcpy / body: memcpy(param_1,(uchar *)&DAT_800bb9d0,0x14); return param_1; */


uchar * resident_entry_800a8ebc(uchar *param_1)

{
  memcpy(param_1,(uchar *)&DAT_800bb9d0,0x14);
  return param_1;
}



/* 800a8ef0 */
/* unresolved. body: uint uVar1; uVar1 = (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x38))(); return uVar1 >> 0x1f; */


uint resident_entry_800a8ef0(void)

{
  uint uVar1;
  
  uVar1 = (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x38))();
  return uVar1 >> 0x1f;
}



/* 800a8ef8 */
/* unresolved. Purpose unresolved */


uint resident_entry_800a8ef8(void)

{
  int in_v0;
  uint uVar1;
  
  uVar1 = (**(code **)(in_v0 + 0x38))();
  return uVar1 >> 0x1f;
}



/* 800a8f20 */
/* unresolved. Purpose unresolved */


void resident_entry_800a8f20(int param_1,ushort *param_2)

{
  undefined4 uVar1;
  
  *(undefined *)(param_1 + 3) = 2;
  uVar1 = resident_entry_800a9468((int)(short)*param_2,(int)(short)param_2[1]);
  *(undefined4 *)(param_1 + 4) = uVar1;
  uVar1 = resident_entry_800a9500((int)(((uint)*param_2 + (uint)param_2[2] + -1) * 0x10000) >> 0x10,
                       (int)(((uint)param_2[1] + (uint)param_2[3] + -1) * 0x10000) >> 0x10);
  *(undefined4 *)(param_1 + 8) = uVar1;
  return;
}



/* 800a8fa0 */
/* unresolved. Purpose unresolved */


void resident_entry_800a8fa0(int param_1,short *param_2)

{
  undefined4 uVar1;
  
  *(undefined *)(param_1 + 3) = 2;
  uVar1 = resident_gpu_offset_word_800a9598((int)*param_2,(int)param_2[1]);
  *(undefined4 *)(param_1 + 4) = uVar1;
  *(undefined4 *)(param_1 + 8) = 0;
  return;
}



/* 800a8fe0 */
/* unresolved. Purpose unresolved */


void resident_entry_800a8fe0(int param_1,ushort *param_2)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined4 uVar4;
  char cVar5;
  undefined4 local_18;
  undefined4 local_14;
  
  uVar4 = resident_entry_800a9468((int)(short)*param_2,(int)(short)param_2[1]);
  *(undefined4 *)(param_1 + 4) = uVar4;
  uVar4 = resident_entry_800a9500((int)(((uint)param_2[2] + (uint)*param_2 + -1) * 0x10000) >> 0x10,
                       (int)(((uint)param_2[1] + (uint)param_2[3] + -1) * 0x10000) >> 0x10);
  *(undefined4 *)(param_1 + 8) = uVar4;
  uVar4 = resident_gpu_offset_word_800a9598((int)(short)param_2[4],(int)(short)param_2[5]);
  *(undefined4 *)(param_1 + 0xc) = uVar4;
  uVar4 = resident_gpu_mode_word_800a9448(*(undefined *)((int)param_2 + 0x17),*(undefined *)(param_2 + 0xb),param_2[10]
                      );
  *(undefined4 *)(param_1 + 0x10) = uVar4;
  uVar4 = resident_gpu_window_word_800a95b4(param_2 + 6);
  *(undefined4 *)(param_1 + 0x14) = uVar4;
  *(undefined4 *)(param_1 + 0x18) = 0xe6000000;
  cVar5 = '\a';
  if (*(char *)(param_2 + 0xc) != '\0') {
    uVar3 = param_2[2];
    uVar1 = param_2[3];
    uVar2 = 0;
    if ((-1 < (short)uVar3) && (uVar2 = DAT_800bb968 - 1, (int)(short)uVar3 <= DAT_800bb968 + -1)) {
      uVar2 = uVar3;
    }
    if ((short)uVar1 < 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = DAT_800bb96a - 1;
      if ((int)(short)uVar1 <= DAT_800bb96a + -1) {
        uVar3 = uVar1;
      }
    }
    cVar5 = '\n';
    local_14 = CONCAT22(uVar3,uVar2);
    local_18 = CONCAT22(param_2[1] - param_2[5],*param_2 - param_2[4]);
    *(uint *)(param_1 + 0x1c) =
         (uint)*(byte *)((int)param_2 + 0x1b) << 0x10 |
         (uint)*(byte *)(param_2 + 0xd) << 8 | 0x60000000 | (uint)*(byte *)((int)param_2 + 0x19);
    *(undefined4 *)(param_1 + 0x20) = local_18;
    *(undefined4 *)(param_1 + 0x24) = local_14;
  }
  *(char *)(param_1 + 3) = cVar5 + -1;
  return;
}



/* 800a91d8 */
/* unresolved. Purpose unresolved */


void resident_entry_800a91d8(int param_1,undefined4 *param_2)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined4 uVar4;
  char cVar5;
  undefined4 local_18;
  undefined4 local_14;
  
  uVar4 = resident_entry_800a9468((int)(short)*(ushort *)param_2,(int)(short)*(ushort *)((int)param_2 + 2));
  *(undefined4 *)(param_1 + 4) = uVar4;
  uVar4 = resident_entry_800a9500((int)(((uint)*(ushort *)(param_2 + 1) + (uint)*(ushort *)param_2 + -1) *
                            0x10000) >> 0x10,
                       (int)(((uint)*(ushort *)((int)param_2 + 2) +
                              (uint)*(ushort *)((int)param_2 + 6) + -1) * 0x10000) >> 0x10);
  *(undefined4 *)(param_1 + 8) = uVar4;
  uVar4 = resident_gpu_offset_word_800a9598((int)(short)*(ushort *)(param_2 + 2),
                       (int)(short)*(ushort *)((int)param_2 + 10));
  *(undefined4 *)(param_1 + 0xc) = uVar4;
  uVar4 = resident_gpu_mode_word_800a9448(*(undefined *)((int)param_2 + 0x17),*(undefined *)((int)param_2 + 0x16),
                       *(ushort *)(param_2 + 5));
  *(undefined4 *)(param_1 + 0x10) = uVar4;
  uVar4 = resident_gpu_window_word_800a95b4(param_2 + 3);
  *(undefined4 *)(param_1 + 0x14) = uVar4;
  *(undefined4 *)(param_1 + 0x18) = 0xe6000000;
  cVar5 = '\a';
  if (*(char *)(param_2 + 6) != '\0') {
    uVar4 = *param_2;
    uVar3 = *(ushort *)(param_2 + 1);
    uVar1 = *(ushort *)((int)param_2 + 6);
    uVar2 = 0;
    if ((-1 < (short)uVar3) && (uVar2 = DAT_800bb968 - 1, (int)(short)uVar3 <= DAT_800bb968 + -1)) {
      uVar2 = uVar3;
    }
    if ((short)uVar1 < 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = DAT_800bb96a - 1;
      if ((int)(short)uVar1 <= DAT_800bb96a + -1) {
        uVar3 = uVar1;
      }
    }
    local_14 = CONCAT22(uVar3,uVar2);
    if (((*(ushort *)param_2 & 0x3f) == 0) && ((uVar2 & 0x3f) == 0)) {
      cVar5 = '\n';
      *(uint *)(param_1 + 0x1c) =
           (uint)*(byte *)((int)param_2 + 0x1b) << 0x10 |
           (uint)*(byte *)((int)param_2 + 0x1a) << 8 | 0x2000000 |
           (uint)*(byte *)((int)param_2 + 0x19);
      *(undefined4 *)(param_1 + 0x20) = uVar4;
      *(undefined4 *)(param_1 + 0x24) = local_14;
    }
    else {
      cVar5 = '\n';
      local_18 = CONCAT22(*(ushort *)((int)param_2 + 2) - *(ushort *)((int)param_2 + 10),
                          *(ushort *)param_2 - *(ushort *)(param_2 + 2));
      *(uint *)(param_1 + 0x1c) =
           (uint)*(byte *)((int)param_2 + 0x1b) << 0x10 |
           (uint)*(byte *)((int)param_2 + 0x1a) << 8 | 0x60000000 |
           (uint)*(byte *)((int)param_2 + 0x19);
      *(undefined4 *)(param_1 + 0x20) = local_18;
      *(undefined4 *)(param_1 + 0x24) = local_14;
    }
  }
  *(char *)(param_1 + 3) = cVar5 + -1;
  return;
}



/* 800a9448 */
/* upstream candidate. Purpose unresolved */


uint resident_gpu_mode_word_800a9448(int param_1,int param_2,uint param_3)

{
  uint uVar1;
  
  uVar1 = 0xe1000000;
  if (param_2 != 0) {
    uVar1 = 0xe1000200;
  }
  param_3 = param_3 & 0x9ff;
  if (param_1 != 0) {
    param_3 = param_3 | 0x400;
  }
  return uVar1 | param_3;
}



/* 800a9468 */
/* unresolved. Purpose unresolved */


uint resident_entry_800a9468(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = 0;
  if ((-1 < (short)param_1) &&
     (uVar1 = DAT_800bb968 - 1, (int)(short)param_1 <= (short)DAT_800bb968 + -1)) {
    uVar1 = param_1;
  }
  if ((short)param_2 < 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = param_2 & 0x3ff;
    if ((int)(short)param_2 <= (short)DAT_800bb96a + -1) goto LAB_800a94e8;
    uVar2 = DAT_800bb96a - 1;
  }
  uVar2 = uVar2 & 0x3ff;
LAB_800a94e8:
  return uVar2 << 10 | uVar1 & 0x3ff | 0xe3000000;
}



/* 800a9500 */
/* unresolved. Purpose unresolved */


uint resident_entry_800a9500(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = 0;
  if ((-1 < (short)param_1) &&
     (uVar1 = DAT_800bb968 - 1, (int)(short)param_1 <= (short)DAT_800bb968 + -1)) {
    uVar1 = param_1;
  }
  if ((short)param_2 < 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = param_2 & 0x3ff;
    if ((int)(short)param_2 <= (short)DAT_800bb96a + -1) goto LAB_800a9580;
    uVar2 = DAT_800bb96a - 1;
  }
  uVar2 = uVar2 & 0x3ff;
LAB_800a9580:
  return uVar2 << 10 | uVar1 & 0x3ff | 0xe4000000;
}



/* 800a9598 */
/* upstream candidate. body: return (param_2 & 0x7ff) << 0xb | param_1 & 0x7ff | 0xe5000000; */


uint resident_gpu_offset_word_800a9598(uint param_1,uint param_2)

{
  return (param_2 & 0x7ff) << 0xb | param_1 & 0x7ff | 0xe5000000;
}



/* 800a95b4 */
/* upstream candidate. Purpose unresolved */


uint resident_gpu_window_word_800a95b4(byte *param_1)

{
  uint uVar1;
  
  if (param_1 == (byte *)0x0) {
    uVar1 = 0;
  }
  else {
    uVar1 = (uint)(param_1[2] >> 3) << 0xf | (uint)(*param_1 >> 3) << 10 | 0xe2000000 |
            ((int)(-(int)*(short *)(param_1 + 6) & 0xffU) >> 3) << 5 |
            (int)(-(int)*(short *)(param_1 + 4) & 0xffU) >> 3;
  }
  return uVar1;
}



/* 800a95b8 */
/* listing expression. visible returns 0 / body: return 0; */


undefined4 resident_return_0_800a95b8(void)

{
  return 0;
}



/* 800a9634 */
/* upstream candidate. body: return *DAT_800bba6c; */


undefined4 resident_gpu_status_800a9634(void)

{
  return *DAT_800bba6c;
}



/* 800a964c */
/* upstream candidate. loop / visible returns param_2, -1 */


int resident_gpu_clear_otag_800a964c(int param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  
  *DAT_800bba88 = *DAT_800bba88 | 0x8000000;
  *DAT_800bba84 = 0;
  *DAT_800bba7c = param_1 + param_2 * 4 + -4;
  *DAT_800bba80 = param_2;
  *DAT_800bba84 = 0x11000002;
  resident_gpu_timeout_start_800aa6c8();
  uVar1 = *DAT_800bba84;
  while( true ) {
    if ((uVar1 & 0x1000000) == 0) {
      return param_2;
    }
    iVar2 = resident_check_gpu_timeout_800aa6fc();
    if (iVar2 != 0) break;
    uVar1 = *DAT_800bba84;
  }
  return -1;
}



/* 800a972c */
/* upstream candidate. visible returns 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_gpu_clear_image_800a972c(undefined4 *param_1,uint param_2)

{
  ushort uVar1;
  
  if ((short)*(ushort *)(param_1 + 1) < 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = DAT_800bb968 - 1;
    if ((int)(short)*(ushort *)(param_1 + 1) <= DAT_800bb968 + -1) {
      uVar1 = *(ushort *)(param_1 + 1);
    }
  }
  *(ushort *)(param_1 + 1) = uVar1;
  if ((short)*(ushort *)((int)param_1 + 6) < 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = DAT_800bb96a - 1;
    if ((int)(short)*(ushort *)((int)param_1 + 6) <= DAT_800bb96a + -1) {
      uVar1 = *(ushort *)((int)param_1 + 6);
    }
  }
  *(ushort *)((int)param_1 + 6) = uVar1;
  if (((*(ushort *)param_1 & 0x3f) == 0) && ((*(ushort *)(param_1 + 1) & 0x3f) == 0)) {
    _DAT_800ca308 = 0x5ffffff;
    _DAT_800ca30c = 0xe6000000;
    _DAT_800ca314 = param_2 & 0xffffff | 0x2000000;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    _DAT_800ca310 = *DAT_800bba6c & 0x7ff | (param_2 >> 0x1f) << 10 | 0xe1000000;
    _DAT_800ca318 = *param_1;
    _DAT_800ca31c = param_1[1];
  }
  else {
    _DAT_800ca308 = 0x80ca330;
    _DAT_800ca320 = param_2 & 0xffffff | 0x60000000;
    _DAT_800ca318 = 0xe6000000;
    _DAT_800ca30c = 0xe3000000;
    _DAT_800ca310 = 0xe4ffffff;
    _DAT_800ca314 = 0xe5000000;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    _DAT_800ca31c = *DAT_800bba6c & 0x7ff | (param_2 >> 0x1f) << 10 | 0xe1000000;
    _DAT_800ca324 = *param_1;
    _DAT_800ca328 = param_1[1];
    _DAT_800ca330 = 0x3ffffff;
    _DAT_800ca334 = resident_gpu_read_info_800a9ed8(3);
    _DAT_800ca334 = _DAT_800ca334 | 0xe3000000;
    _DAT_800ca338 = resident_gpu_read_info_800a9ed8(4);
    _DAT_800ca338 = _DAT_800ca338 | 0xe4000000;
    _DAT_800ca33c = resident_gpu_read_info_800a9ed8(5);
    _DAT_800ca33c = _DAT_800ca33c | 0xe5000000;
  }
  resident_gpu_send_list_800a9e90(&DAT_800ca308);
  return 0;
}



/* 800a995c */
/* upstream candidate. loop / visible returns 0xffffffff */


/* WARNING: Removing unreachable block (ram,0x800a9ac8) */

undefined4 resident_gpu_load_image_800a995c(undefined4 *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  short sVar5;
  short sVar6;
  int iVar7;
  
  resident_gpu_timeout_start_800aa6c8();
  if (*(short *)(param_1 + 1) < 0) {
    sVar5 = 0;
  }
  else {
    sVar5 = *(short *)(param_1 + 1);
    if (DAT_800bb968 < *(short *)(param_1 + 1)) {
      sVar5 = DAT_800bb968;
    }
  }
  sVar6 = *(short *)((int)param_1 + 6);
  *(short *)(param_1 + 1) = sVar5;
  if (*(short *)((int)param_1 + 6) < 0) {
    sVar5 = 0;
  }
  else {
    sVar5 = DAT_800bb96a;
    if (*(short *)((int)param_1 + 6) <= DAT_800bb96a) goto LAB_800a9a04;
  }
  sVar6 = sVar5;
LAB_800a9a04:
  *(short *)((int)param_1 + 6) = sVar6;
  iVar4 = (int)*(short *)(param_1 + 1) * (int)sVar6 + 1;
  iVar7 = iVar4 - (iVar4 >> 0x1f) >> 5;
  if (iVar4 / 2 < 1) {
    uVar1 = 0xffffffff;
  }
  else {
    iVar4 = iVar4 / 2 + iVar7 * -0x10;
    uVar2 = *DAT_800bba6c;
    while ((uVar2 & 0x4000000) == 0) {
      iVar3 = resident_check_gpu_timeout_800aa6fc();
      if (iVar3 != 0) {
        return 0xffffffff;
      }
      uVar2 = *DAT_800bba6c;
    }
    *DAT_800bba6c = 0x4000000;
    *DAT_800bba68 = 0x1000000;
    *DAT_800bba68 = 0xa0000000;
    *DAT_800bba68 = *param_1;
    *DAT_800bba68 = param_1[1];
    while (iVar4 = iVar4 + -1, iVar4 != -1) {
      uVar1 = *param_2;
      param_2 = param_2 + 1;
      *DAT_800bba68 = uVar1;
    }
    if (iVar7 != 0) {
      *DAT_800bba6c = 0x4000002;
      *DAT_800bba70 = (int)param_2;
      *DAT_800bba74 = iVar7 << 0x10 | 0x10;
      *DAT_800bba78 = 0x1000201;
    }
    uVar1 = 0;
  }
  return uVar1;
}



/* 800a9b98 */
/* upstream candidate. loop / visible returns 0xffffffff */


undefined4 resident_gpu_store_image_800a9b98(undefined4 *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  short sVar5;
  short sVar6;
  int iVar7;
  
  resident_gpu_timeout_start_800aa6c8();
  if (*(short *)(param_1 + 1) < 0) {
    sVar5 = 0;
  }
  else {
    sVar5 = *(short *)(param_1 + 1);
    if (DAT_800bb968 < *(short *)(param_1 + 1)) {
      sVar5 = DAT_800bb968;
    }
  }
  sVar6 = *(short *)((int)param_1 + 6);
  *(short *)(param_1 + 1) = sVar5;
  if (*(short *)((int)param_1 + 6) < 0) {
    sVar5 = 0;
  }
  else {
    sVar5 = DAT_800bb96a;
    if (*(short *)((int)param_1 + 6) <= DAT_800bb96a) goto LAB_800a9c38;
  }
  sVar6 = sVar5;
LAB_800a9c38:
  *(short *)((int)param_1 + 6) = sVar6;
  iVar4 = (int)*(short *)(param_1 + 1) * (int)sVar6 + 1;
  iVar7 = iVar4 - (iVar4 >> 0x1f) >> 5;
  if (iVar4 / 2 < 1) {
    uVar1 = 0xffffffff;
  }
  else {
    iVar4 = iVar4 / 2 + iVar7 * -0x10;
    uVar2 = *DAT_800bba6c;
    while ((uVar2 & 0x4000000) == 0) {
      iVar3 = resident_check_gpu_timeout_800aa6fc();
      if (iVar3 != 0) {
        return 0xffffffff;
      }
      uVar2 = *DAT_800bba6c;
    }
    *DAT_800bba6c = 0x4000000;
    *DAT_800bba68 = 0x1000000;
    *DAT_800bba68 = 0xc0000000;
    *DAT_800bba68 = *param_1;
    *DAT_800bba68 = param_1[1];
    uVar2 = *DAT_800bba6c;
    while ((uVar2 & 0x8000000) == 0) {
      iVar3 = resident_check_gpu_timeout_800aa6fc();
      if (iVar3 != 0) {
        return 0xffffffff;
      }
      uVar2 = *DAT_800bba6c;
    }
    while (iVar4 = iVar4 + -1, iVar4 != -1) {
      *param_2 = *DAT_800bba68;
      param_2 = param_2 + 1;
    }
    if (iVar7 != 0) {
      *DAT_800bba6c = 0x4000003;
      *DAT_800bba70 = (int)param_2;
      *DAT_800bba74 = iVar7 << 0x10 | 0x10;
      *DAT_800bba78 = 0x1000200;
    }
    uVar1 = 0;
  }
  return uVar1;
}



/* 800a9e18 */
/* upstream candidate. body: *DAT_800bba6c = param_1; *(char *)((param_1 >> 0x18) + 0x800ca350) = (char)param_1; return; */


void resident_gpu_ctl_800a9e18(uint param_1)

{
  *DAT_800bba6c = param_1;
  *(char *)((param_1 >> 0x18) + 0x800ca350) = (char)param_1;
  return;
}



/* 800a9e3c */
/* upstream candidate. body: return *(undefined *)(param_1 + -0x7ff35cb0); */


undefined resident_gpu_ctl_last_800a9e3c(int param_1)

{
  return *(undefined *)(param_1 + -0x7ff35cb0);
}



/* 800a9e50 */
/* upstream candidate. loop / visible returns 0 */


undefined4 resident_gpu_write_words_800a9e50(undefined4 *param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = param_2 + -1;
  *DAT_800bba6c = 0x4000000;
  if (param_2 != 0) {
    do {
      uVar1 = *param_1;
      param_1 = param_1 + 1;
      iVar2 = iVar2 + -1;
      *DAT_800bba68 = uVar1;
    } while (iVar2 != -1);
  }
  return 0;
}



/* 800a9e90 */
/* upstream candidate. Purpose unresolved */


void resident_gpu_send_list_800a9e90(undefined4 param_1)

{
  *DAT_800bba6c = 0x4000002;
  *DAT_800bba70 = param_1;
  *DAT_800bba74 = 0;
  *DAT_800bba78 = 0x1000401;
  return;
}



/* 800a9ed8 */
/* upstream candidate. body: *DAT_800bba6c = param_1 | 0x10000000; return *DAT_800bba68 & 0xffffff; */


uint resident_gpu_read_info_800a9ed8(uint param_1)

{
  *DAT_800bba6c = param_1 | 0x10000000;
  return *DAT_800bba68 & 0xffffff;
}



/* 800a9f08 */
/* upstream candidate. body: FUN_800a9f2c(param_1,param_2,0,param_3); return; */


void resident_gpu_add_queue_ptr_800a9f08(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  resident_gpu_add_queue_800a9f2c(param_1,param_2,0,param_3);
  return;
}



/* 800a9f2c */
/* upstream candidate. loop / indirect call expression / visible returns 0xffffffff / invokes DMACallback, SetIntrMask */


uint resident_gpu_add_queue_800a9f2c(code *param_1,undefined4 *param_2,int param_3,undefined4 param_4)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  
  resident_gpu_timeout_start_800aa6c8();
  while( true ) {
    if ((DAT_800bba8c + 1 & 0x3f) != DAT_800bba90) {
      DAT_800bba94 = SetIntrMask(0);
      DAT_800bb96c = 1;
      if ((DAT_800bb965 == '\0') ||
         (((DAT_800bba8c == DAT_800bba90 && ((*DAT_800bba78 & 0x1000000) == 0)) &&
          (DAT_800bb970 == 0)))) {
        do {
        } while ((*DAT_800bba6c & 0x4000000) == 0);
        (*param_1)(param_2,param_4);
        SetIntrMask(DAT_800bba94);
        uVar1 = 0;
      }
      else {
        DMACallback(2,resident_gpu_run_queue_800aa1dc);
        iVar5 = 0;
        if (param_3 == 0) {
          *(undefined4 **)(DAT_800bba8c * 0x60 + -0x7ff35ba4) = param_2;
        }
        else {
          while( true ) {
            iVar2 = param_3;
            if (param_3 < 0) {
              iVar2 = param_3 + 3;
            }
            iVar3 = iVar5 * 4;
            if (iVar2 >> 2 <= iVar5) break;
            uVar4 = *param_2;
            param_2 = param_2 + 1;
            iVar5 = iVar5 + 1;
            *(undefined4 *)(iVar3 + DAT_800bba8c * 0x60 + -0x7ff35b9c) = uVar4;
          }
          *(uint *)(DAT_800bba8c * 0x60 + -0x7ff35ba4) = DAT_800bba8c * 0x60 + -0x7ff35b9c;
        }
        *(undefined4 *)(DAT_800bba8c * 0x60 + -0x7ff35ba0) = param_4;
        *(code **)(DAT_800bba8c * 0x60 + -0x7ff35ba8) = param_1;
        DAT_800bba8c = DAT_800bba8c + 1 & 0x3f;
        SetIntrMask(DAT_800bba94);
        resident_gpu_run_queue_800aa1dc();
        uVar1 = DAT_800bba8c - DAT_800bba90 & 0x3f;
      }
      return uVar1;
    }
    iVar5 = resident_check_gpu_timeout_800aa6fc();
    if (iVar5 != 0) break;
    resident_gpu_run_queue_800aa1dc();
  }
  return 0xffffffff;
}



/* 800aa1dc */
/* upstream candidate. loop / indirect call expression / invokes DMACallback, SetIntrMask */


uint resident_gpu_run_queue_800aa1dc(void)

{
  uint uVar1;
  
  uVar1 = 1;
  if ((*DAT_800bba78 & 0x1000000) == 0) {
    DAT_800bba98 = SetIntrMask(0);
    if (DAT_800bba8c != DAT_800bba90) {
      uVar1 = *DAT_800bba78;
      while ((uVar1 & 0x1000000) == 0) {
        if (((DAT_800bba90 + 1 & 0x3f) == DAT_800bba8c) && (DAT_800bb970 == (code *)0x0)) {
          DMACallback(2,0);
        }
        uVar1 = *DAT_800bba6c;
        while ((uVar1 & 0x4000000) == 0) {
          uVar1 = *DAT_800bba6c;
        }
        (**(code **)(DAT_800bba90 * 0x60 + -0x7ff35ba8))
                  (*(undefined4 *)(DAT_800bba90 * 0x60 + -0x7ff35ba4),
                   *(undefined4 *)(DAT_800bba90 * 0x60 + -0x7ff35ba0));
        DAT_800bba90 = DAT_800bba90 + 1 & 0x3f;
        if (DAT_800bba8c == DAT_800bba90) break;
        uVar1 = *DAT_800bba78;
      }
    }
    SetIntrMask(DAT_800bba98);
    if ((((DAT_800bba8c == DAT_800bba90) && ((*DAT_800bba78 & 0x1000000) == 0)) &&
        (DAT_800bb96c != 0)) && (DAT_800bb970 != (code *)0x0)) {
      DAT_800bb96c = 0;
      (*DAT_800bb970)();
    }
    uVar1 = DAT_800bba8c - DAT_800bba90 & 0x3f;
  }
  return uVar1;
}



/* 800aa1e4 */
/* unresolved. loop / indirect call expression / invokes DMACallback, SetIntrMask */


uint resident_entry_800aa1e4(void)

{
  uint *in_v0;
  uint uVar1;
  
  uVar1 = 1;
  if ((*in_v0 & 0x1000000) == 0) {
    DAT_800bba98 = SetIntrMask(0);
    if (DAT_800bba8c != DAT_800bba90) {
      uVar1 = *DAT_800bba78;
      while ((uVar1 & 0x1000000) == 0) {
        if (((DAT_800bba90 + 1 & 0x3f) == DAT_800bba8c) && (DAT_800bb970 == (code *)0x0)) {
          DMACallback(2,0);
        }
        uVar1 = *DAT_800bba6c;
        while ((uVar1 & 0x4000000) == 0) {
          uVar1 = *DAT_800bba6c;
        }
        (**(code **)(DAT_800bba90 * 0x60 + -0x7ff35ba8))
                  (*(undefined4 *)(DAT_800bba90 * 0x60 + -0x7ff35ba4),
                   *(undefined4 *)(DAT_800bba90 * 0x60 + -0x7ff35ba0));
        DAT_800bba90 = DAT_800bba90 + 1 & 0x3f;
        if (DAT_800bba8c == DAT_800bba90) break;
        uVar1 = *DAT_800bba78;
      }
    }
    SetIntrMask(DAT_800bba98);
    if ((((DAT_800bba8c == DAT_800bba90) && ((*DAT_800bba78 & 0x1000000) == 0)) &&
        (DAT_800bb96c != 0)) && (DAT_800bb970 != (code *)0x0)) {
      DAT_800bb96c = 0;
      (*DAT_800bb970)();
    }
    uVar1 = DAT_800bba8c - DAT_800bba90 & 0x3f;
  }
  return uVar1;
}



/* 800aa43c */
/* upstream candidate. invokes SetIntrMask */


undefined4 resident_gpu_reset_800aa43c(uint param_1)

{
  undefined4 uVar1;
  uint uVar2;
  
  DAT_800bba9c = SetIntrMask(0);
  DAT_800bba90 = 0;
  DAT_800bba8c = 0;
  uVar2 = param_1 & 7;
  if (uVar2 == 1) {
LAB_800aa50c:
    *DAT_800bba78 = 0x401;
    *DAT_800bba88 = *DAT_800bba88 | 0x800;
    *DAT_800bba6c = 0x2000000;
    *DAT_800bba6c = 0x1000000;
  }
  else {
    if (uVar2 < 2) {
      if (uVar2 != 0) goto LAB_800aa558;
    }
    else {
      if (uVar2 == 3) goto LAB_800aa50c;
      if (uVar2 != 5) goto LAB_800aa558;
    }
    *DAT_800bba78 = 0x401;
    *DAT_800bba88 = *DAT_800bba88 | 0x800;
    *DAT_800bba6c = 0;
    resident_gpu_memset_800aad20(0x800ca350,0,0x100);
    resident_gpu_memset_800aad20(0x800ca458,0,0x1800);
  }
LAB_800aa558:
  SetIntrMask(DAT_800bba9c);
  uVar1 = 0;
  if ((param_1 & 7) == 0) {
    uVar1 = resident_gpu_version_800aa840(param_1);
  }
  return uVar1;
}



/* 800aa58c */
/* upstream candidate. loop / visible returns 0xffffffff, 0, 1 */


uint resident_gpu_sync_800aa58c(int param_1)

{
  int iVar1;
  uint uVar2;
  
  if (param_1 == 0) {
    resident_gpu_timeout_start_800aa6c8();
    do {
      if (DAT_800bba8c == DAT_800bba90) {
        while (((*DAT_800bba78 & 0x1000000) != 0 || ((*DAT_800bba6c & 0x4000000) == 0))) {
          iVar1 = resident_check_gpu_timeout_800aa6fc();
          if (iVar1 != 0) {
            return 0xffffffff;
          }
        }
        return 0;
      }
      resident_gpu_run_queue_800aa1dc();
      iVar1 = resident_check_gpu_timeout_800aa6fc();
    } while (iVar1 == 0);
    return 0xffffffff;
  }
  uVar2 = DAT_800bba8c - DAT_800bba90 & 0x3f;
  if (uVar2 != 0) {
    resident_gpu_run_queue_800aa1dc();
  }
  if (((*DAT_800bba78 & 0x1000000) == 0) && ((*DAT_800bba6c & 0x4000000) != 0)) {
    return uVar2;
  }
  if (uVar2 != 0) {
    return uVar2;
  }
  return 1;
}



/* 800aa6c8 */
/* upstream candidate. invokes VSync */


void resident_gpu_timeout_start_800aa6c8(void)

{
  int iVar1;
  
  iVar1 = VSync(-1);
  DAT_800bbaa0 = iVar1 + 0xf0;
  DAT_800bbaa4 = 0;
  return;
}



/* 800aa6fc */
/* reviewed listing. visible returns 0 / invokes VSync, printf */


undefined4 resident_check_gpu_timeout_800aa6fc(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = VSync(-1);
  iVar1 = DAT_800bbaa4;
  if ((iVar2 <= DAT_800bbaa0) && (DAT_800bbaa4 = DAT_800bbaa4 + 1, iVar1 < 0xf0001)) {
    return 0;
  }
                    /* WARNING: Subroutine does not return */
  printf(s_GPU_timeout_que__d_stat__08x_chc_80025244,DAT_800bba8c - DAT_800bba90 & 0x3f,
         *DAT_800bba6c,*DAT_800bba78,*DAT_800bba70);
}



/* 800aa7a0 */
/* unresolved. visible returns 0xffffffff / invokes SetIntrMask */


undefined4 resident_entry_800aa7a0(void)

{
  DAT_800bba9c = SetIntrMask(0);
  DAT_800bba90 = 0;
  DAT_800bba8c = 0;
  *DAT_800bba78 = 0x401;
  *DAT_800bba88 = *DAT_800bba88 | 0x800;
  *DAT_800bba6c = 0x2000000;
  *DAT_800bba6c = 0x1000000;
  SetIntrMask(DAT_800bba9c);
  return 0xffffffff;
}



/* 800aa82c */
/* listing expression. visible returns 0 / body: return 0; */


undefined4 resident_return_0_800aa82c(void)

{
  return 0;
}



/* 800aa840 */
/* upstream candidate. Purpose unresolved */


undefined8 resident_gpu_version_800aa840(uint param_1)

{
  uint *puVar1;
  undefined4 uVar2;
  uint *puVar3;
  
  *DAT_800bba6c = 0x10000007;
  puVar1 = DAT_800bba6c;
  puVar3 = (uint *)0xe1000000;
  if (((uint)*DAT_800bba68 & 0xffffff) == 2) {
    if ((param_1 & 8) == 0) {
      uVar2 = 1;
    }
    else {
      uVar2 = 2;
      *DAT_800bba6c = 0x9000001;
      puVar3 = puVar1;
    }
  }
  else {
    *DAT_800bba68 = (uint *)(*DAT_800bba6c & 0x3fff | 0xe1001000);
    uVar2 = 0;
    puVar3 = *DAT_800bba68;
  }
  return CONCAT44(puVar3,uVar2);
}



/* 800aa8e0 */
/* reviewed listing. loop / visible returns 0xffffffff, 0 / invokes DMACallback, VSync */


undefined4 resident_LoadImage2_800aa8e0(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  uint uVar2;
  
  resident_gpu_check_rect_800a81fc(s_LoadImage2_80025278,param_1);
  iVar1 = VSync(-1);
  DAT_800bbaa0 = iVar1 + 0xf0;
  DAT_800bbaa4 = 0;
  uVar2 = *DAT_800bba78;
  while (((uVar2 & 0x1000000) != 0 || ((*DAT_800bba6c & 0x4000000) == 0))) {
    iVar1 = resident_check_gpu_timeout_800aa6fc();
    if (iVar1 != 0) {
      return 0xffffffff;
    }
    uVar2 = *DAT_800bba78;
  }
  DMACallback(2,resident_entry_800aacf8);
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x20))(param_1,param_2);
  return 0;
}



/* 800aa9cc */
/* unresolved. loop / visible returns 0xffffffff, 0 / invokes DMACallback, VSync */


undefined4 resident_entry_800aa9cc(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  uint uVar2;
  
  resident_gpu_check_rect_800a81fc(s_StoreImage_8002519c,param_1);
  iVar1 = VSync(-1);
  DAT_800bbaa0 = iVar1 + 0xf0;
  DAT_800bbaa4 = 0;
  uVar2 = *DAT_800bba78;
  while (((uVar2 & 0x1000000) != 0 || ((*DAT_800bba6c & 0x4000000) == 0))) {
    iVar1 = resident_check_gpu_timeout_800aa6fc();
    if (iVar1 != 0) {
      return 0xffffffff;
    }
    uVar2 = *DAT_800bba78;
  }
  DMACallback(2,resident_entry_800aacf8);
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x1c))(param_1,param_2);
  return 0;
}



/* 800aaab8 */
/* unresolved. loop / visible returns 0xffffffff / invokes DMACallback, VSync */


undefined4 resident_entry_800aaab8(undefined4 *param_1,uint param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  
  resident_gpu_check_rect_800a81fc(s_MoveImage_800251a8,param_1);
  iVar1 = VSync(-1);
  DAT_800bbaa0 = iVar1 + 0xf0;
  DAT_800bbaa4 = 0;
  uVar2 = *DAT_800bba78;
  while (((uVar2 & 0x1000000) != 0 || ((*DAT_800bba6c & 0x4000000) == 0))) {
    iVar1 = resident_check_gpu_timeout_800aa6fc();
    if (iVar1 != 0) {
      return 0xffffffff;
    }
    uVar2 = *DAT_800bba78;
  }
  DMACallback(2,resident_entry_800aacf8);
  uVar3 = 0xffffffff;
  if (*(short *)(param_1 + 1) != 0) {
    if (*(short *)((int)param_1 + 6) == 0) {
      uVar3 = 0xffffffff;
    }
    else {
      DAT_800bba08 = param_3 << 0x10 | param_2 & 0xffff;
      DAT_800bba04 = *param_1;
      DAT_800bba0c = param_1[1];
      (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x18))(&DAT_800bb9fc);
      uVar3 = 0;
    }
  }
  return uVar3;
}



/* 800aabfc */
/* unresolved. loop / visible returns 0xffffffff, 0 / invokes DMACallback, VSync */


undefined4 resident_entry_800aabfc(undefined4 param_1)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  
  if (1 < DAT_800bb966) {
    uVar1 = (*(code *)PTR_printf_800bb960)(s_DrawOTag__08x_____800251e4,param_1);
    return uVar1;
  }
  iVar2 = VSync(-1);
  DAT_800bbaa0 = iVar2 + 0xf0;
  DAT_800bbaa4 = 0;
  uVar3 = *DAT_800bba78;
  while (((uVar3 & 0x1000000) != 0 || ((*DAT_800bba6c & 0x4000000) == 0))) {
    iVar2 = resident_check_gpu_timeout_800aa6fc();
    if (iVar2 != 0) {
      return 0xffffffff;
    }
    uVar3 = *DAT_800bba78;
  }
  DMACallback(2,resident_entry_800aacf8);
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x18))(param_1);
  return 0;
}



/* 800aac04 */
/* unresolved. loop / visible returns 0xffffffff, 0 / invokes DMACallback, VSync */


undefined4 resident_entry_800aac04(undefined4 param_1)

{
  uint in_v0;
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  
  if (1 < in_v0) {
    uVar1 = (*(code *)PTR_printf_800bb960)(s_DrawOTag__08x_____800251e4,param_1);
    return uVar1;
  }
  iVar2 = VSync(-1);
  DAT_800bbaa0 = iVar2 + 0xf0;
  DAT_800bbaa4 = 0;
  uVar3 = *DAT_800bba78;
  while (((uVar3 & 0x1000000) != 0 || ((*DAT_800bba6c & 0x4000000) == 0))) {
    iVar2 = resident_check_gpu_timeout_800aa6fc();
    if (iVar2 != 0) {
      return 0xffffffff;
    }
    uVar3 = *DAT_800bba78;
  }
  DMACallback(2,resident_entry_800aacf8);
  (**(code **)(PTR_PTR_s__Id__sys_c_v_1_140_1998_01_12_07_800bb95c + 0x18))(param_1);
  return 0;
}



/* 800aacf8 */
/* unresolved. invokes DMACallback / body: DMACallback(2,FUN_800aa1dc); return; */


void resident_entry_800aacf8(void)

{
  DMACallback(2,resident_gpu_run_queue_800aa1dc);
  return;
}



/* 800aad20 */
/* upstream candidate. loop */


void resident_gpu_memset_800aad20(undefined *param_1,undefined param_2,int param_3)

{
  int iVar1;
  
  iVar1 = param_3 + -1;
  if (param_3 != 0) {
    do {
      *param_1 = param_2;
      iVar1 = iVar1 + -1;
      param_1 = param_1 + 1;
    } while (iVar1 != -1);
  }
  return;
}



/* 800aad48 */
/* upstream candidate. visible returns 0 / body: _DAT_800cbc58 = param_1; return 0; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_open_tim_800aad48(undefined4 param_1)

{
  _DAT_800cbc58 = param_1;
  return 0;
}



/* 800aad58 */
/* upstream candidate. visible returns param_1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_read_tim_800aad58(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = resident_parse_tim_blocks_800ab0a4(_DAT_800cbc58,param_1);
  if (iVar1 == -1) {
    param_1 = 0;
  }
  else {
    _DAT_800cbc58 = _DAT_800cbc58 + iVar1 * 4;
  }
  return param_1;
}



/* 800aadbc */
/* upstream candidate. body: _DAT_800cbc68 = FUN_800ab1bc(param_1,param_2,&DAT_800cbc64,&DAT_800cbc5c,&DAT_800cbc60); return; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_tmd_open_800aadbc(undefined4 param_1,undefined4 param_2)

{
  _DAT_800cbc68 = resident_tmd_object_800ab1bc(param_1,param_2,&DAT_800cbc64,&DAT_800cbc5c,&DAT_800cbc60);
  return;
}



/* 800aadfc */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int resident_tmd_read_800aadfc(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined2 *puVar4;
  int iVar5;
  
  iVar3 = resident_tmd_prim_800ab330(_DAT_800cbc64,param_1);
  iVar2 = _DAT_800cbc60;
  iVar1 = _DAT_800cbc5c;
  iVar5 = 0;
  if (-1 < iVar3) {
    puVar4 = (undefined2 *)((uint)*(ushort *)(param_1 + 0x70) * 8 + _DAT_800cbc60);
    *(int *)(param_1 + 0x60) = _DAT_800cbc5c;
    *(int *)(param_1 + 100) = iVar2;
    *(undefined2 *)(param_1 + 0x40) = *puVar4;
    *(undefined2 *)(param_1 + 0x42) =
         *(undefined2 *)((uint)*(ushort *)(param_1 + 0x70) * 8 + iVar2 + 2);
    *(undefined2 *)(param_1 + 0x44) =
         *(undefined2 *)((uint)*(ushort *)(param_1 + 0x70) * 8 + iVar2 + 4);
    *(undefined2 *)(param_1 + 0x48) = *(undefined2 *)((uint)*(ushort *)(param_1 + 0x72) * 8 + iVar2)
    ;
    *(undefined2 *)(param_1 + 0x4a) =
         *(undefined2 *)((uint)*(ushort *)(param_1 + 0x72) * 8 + iVar2 + 2);
    *(undefined2 *)(param_1 + 0x4c) =
         *(undefined2 *)((uint)*(ushort *)(param_1 + 0x72) * 8 + iVar2 + 4);
    *(undefined2 *)(param_1 + 0x50) = *(undefined2 *)((uint)*(ushort *)(param_1 + 0x74) * 8 + iVar2)
    ;
    *(undefined2 *)(param_1 + 0x52) =
         *(undefined2 *)((uint)*(ushort *)(param_1 + 0x74) * 8 + iVar2 + 2);
    *(undefined2 *)(param_1 + 0x54) =
         *(undefined2 *)((uint)*(ushort *)(param_1 + 0x74) * 8 + iVar2 + 4);
    _DAT_800cbc64 = _DAT_800cbc64 + iVar3;
    *(undefined2 *)(param_1 + 0x58) = *(undefined2 *)((uint)*(ushort *)(param_1 + 0x76) * 8 + iVar2)
    ;
    *(undefined2 *)(param_1 + 0x5a) =
         *(undefined2 *)((uint)*(ushort *)(param_1 + 0x76) * 8 + iVar2 + 2);
    *(undefined2 *)(param_1 + 0x5c) =
         *(undefined2 *)((uint)*(ushort *)(param_1 + 0x76) * 8 + iVar2 + 4);
    *(undefined2 *)(param_1 + 0x20) = *(undefined2 *)((uint)*(ushort *)(param_1 + 0x68) * 8 + iVar1)
    ;
    *(undefined2 *)(param_1 + 0x22) =
         *(undefined2 *)((uint)*(ushort *)(param_1 + 0x68) * 8 + iVar1 + 2);
    *(undefined2 *)(param_1 + 0x24) =
         *(undefined2 *)((uint)*(ushort *)(param_1 + 0x68) * 8 + iVar1 + 4);
    *(undefined2 *)(param_1 + 0x28) = *(undefined2 *)((uint)*(ushort *)(param_1 + 0x6a) * 8 + iVar1)
    ;
    *(undefined2 *)(param_1 + 0x2a) =
         *(undefined2 *)((uint)*(ushort *)(param_1 + 0x6a) * 8 + iVar1 + 2);
    *(undefined2 *)(param_1 + 0x2c) =
         *(undefined2 *)((uint)*(ushort *)(param_1 + 0x6a) * 8 + iVar1 + 4);
    *(undefined2 *)(param_1 + 0x30) = *(undefined2 *)((uint)*(ushort *)(param_1 + 0x6c) * 8 + iVar1)
    ;
    *(undefined2 *)(param_1 + 0x32) =
         *(undefined2 *)((uint)*(ushort *)(param_1 + 0x6c) * 8 + iVar1 + 2);
    *(undefined2 *)(param_1 + 0x34) =
         *(undefined2 *)((uint)*(ushort *)(param_1 + 0x6c) * 8 + iVar1 + 4);
    *(undefined2 *)(param_1 + 0x38) = *(undefined2 *)((uint)*(ushort *)(param_1 + 0x6e) * 8 + iVar1)
    ;
    *(undefined2 *)(param_1 + 0x3a) =
         *(undefined2 *)((uint)*(ushort *)(param_1 + 0x6e) * 8 + iVar1 + 2);
    *(undefined2 *)(param_1 + 0x3c) =
         *(undefined2 *)((uint)*(ushort *)(param_1 + 0x6e) * 8 + iVar1 + 4);
    iVar5 = param_1;
  }
  return iVar5;
}



/* 800ab0a4 */
/* reviewed listing. invokes printf */


int resident_parse_tim_blocks_800ab0a4(int *param_1,uint *param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint *puVar4;
  
  if (*param_1 == 0x10) {
    puVar4 = (uint *)(param_1 + 2);
    *param_2 = param_1[1];
    iVar1 = resident_get_graph_debug_800a808c();
    if (iVar1 == 2) {
                    /* WARNING: Subroutine does not return */
      printf(s_id___08x_80025284,0x10);
    }
    iVar1 = resident_get_graph_debug_800a808c();
    if (iVar1 == 2) {
                    /* WARNING: Subroutine does not return */
      printf(s_mode__08x_80025290,*param_2);
    }
    iVar1 = resident_get_graph_debug_800a808c();
    if (iVar1 == 2) {
                    /* WARNING: Subroutine does not return */
      printf(s_timaddr__08x_8002529c,puVar4);
    }
    if ((*param_2 & 8) == 0) {
      uVar3 = 0;
      param_2[1] = 0;
      param_2[2] = 0;
    }
    else {
      uVar2 = *puVar4;
      param_2[1] = (uint)(param_1 + 3);
      param_2[2] = (uint)(param_1 + 5);
      uVar3 = uVar2 >> 2;
      puVar4 = (uint *)((int)puVar4 + (uVar2 & 0xfffffffc));
    }
    uVar2 = *puVar4;
    param_2[3] = (uint)(puVar4 + 1);
    param_2[4] = (uint)(puVar4 + 3);
    iVar1 = uVar3 + (uVar2 >> 2) + 2;
  }
  else {
    iVar1 = -1;
  }
  return iVar1;
}



/* 800ab1bc */
/* upstream candidate. invokes printf */


int resident_tmd_object_800ab1bc(undefined4 *param_1,int param_2,int *param_3,int *param_4,int *param_5)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = resident_get_graph_debug_800a808c();
  if (iVar1 == 2) {
                    /* WARNING: Subroutine does not return */
    printf(s_analizing_TMD____800252ac);
  }
  iVar1 = resident_get_graph_debug_800a808c();
  if (iVar1 == 2) {
                    /* WARNING: Subroutine does not return */
    printf(s__id__08X__flags__d__nobj__d__obj_800252c0,*param_1,param_1[1],param_1[2],param_2);
  }
  iVar1 = resident_get_graph_debug_800a808c();
  if (iVar1 == 2) {
                    /* WARNING: Subroutine does not return */
    printf(s__vert__08X__nvert__d_800252e8,param_1[param_2 * 7 + 3],(param_1 + param_2 * 7 + 3)[1]);
  }
  iVar1 = resident_get_graph_debug_800a808c();
  if (iVar1 == 2) {
                    /* WARNING: Subroutine does not return */
    printf(s__norm__08X__nnorm__d_80025300,param_1[param_2 * 7 + 5],param_1[param_2 * 7 + 6]);
  }
  iVar1 = resident_get_graph_debug_800a808c();
  if (iVar1 == 2) {
                    /* WARNING: Subroutine does not return */
    printf(s__prim__08X__nprim__d_80025318,param_1[param_2 * 7 + 7],param_1[param_2 * 7 + 8]);
  }
  piVar2 = param_1 + param_2 * 7 + 3;
  *param_4 = (int)param_1 + *piVar2 + 0xc;
  *param_5 = (int)param_1 + piVar2[2] + 0xc;
  *param_3 = (int)param_1 + piVar2[4] + 0xc;
  return piVar2[5];
}



/* 800ab2c8 */
/* unresolved. Purpose unresolved */


int resident_entry_800ab2c8(void)

{
  int *piVar1;
  int unaff_s1;
  int unaff_s2;
  int *unaff_s4;
  int *unaff_s5;
  int *param_14;
  
  piVar1 = (int *)(unaff_s1 * 0x1c + unaff_s2);
  *unaff_s4 = unaff_s2 + *piVar1;
  *param_14 = unaff_s2 + piVar1[2];
  *unaff_s5 = unaff_s2 + piVar1[4];
  return piVar1[5];
}



/* 800ab330 */
/* upstream candidate. visible returns 0x20, 0x24, 0x1c, 0x18, 0x2c, 0x14, 0x10 / invokes memset, printf */


undefined4 resident_tmd_prim_800ab330(uint *param_1,uint *param_2)

{
  int iVar1;
  uint uVar2;
  
  memset((uchar *)param_2,'\0',0x78);
  uVar2 = *param_1 & 0xfdffffff;
  *param_2 = *param_1;
  if (uVar2 == 0x2d030709) {
LAB_800ac2e4:
    iVar1 = resident_get_graph_debug_800a808c();
    if (iVar1 != 2) {
      *(undefined2 *)(param_2 + 5) = *(undefined2 *)((int)param_1 + 10);
      *(undefined2 *)((int)param_2 + 0x16) = *(undefined2 *)((int)param_1 + 6);
      *(undefined *)(param_2 + 6) = *(undefined *)(param_1 + 1);
      *(undefined *)((int)param_2 + 0x19) = *(undefined *)((int)param_1 + 5);
      *(undefined *)((int)param_2 + 0x1a) = *(undefined *)(param_1 + 2);
      *(undefined *)((int)param_2 + 0x1b) = *(undefined *)((int)param_1 + 9);
      *(undefined *)(param_2 + 7) = *(undefined *)(param_1 + 3);
      *(undefined *)((int)param_2 + 0x1d) = *(undefined *)((int)param_1 + 0xd);
      *(undefined *)((int)param_2 + 0x1e) = *(undefined *)(param_1 + 4);
      *(undefined *)((int)param_2 + 0x1f) = *(undefined *)((int)param_1 + 0x11);
      *(undefined *)(param_2 + 1) = *(undefined *)(param_1 + 5);
      *(undefined *)((int)param_2 + 5) = *(undefined *)((int)param_1 + 0x15);
      *(undefined *)((int)param_2 + 6) = *(undefined *)((int)param_1 + 0x16);
      *(undefined *)(param_2 + 2) = *(undefined *)(param_1 + 5);
      *(undefined *)((int)param_2 + 9) = *(undefined *)((int)param_1 + 0x15);
      *(undefined *)((int)param_2 + 10) = *(undefined *)((int)param_1 + 0x16);
      *(undefined *)(param_2 + 3) = *(undefined *)(param_1 + 5);
      *(undefined *)((int)param_2 + 0xd) = *(undefined *)((int)param_1 + 0x15);
      *(undefined *)((int)param_2 + 0xe) = *(undefined *)((int)param_1 + 0x16);
      *(undefined *)(param_2 + 4) = *(undefined *)(param_1 + 5);
      *(undefined *)((int)param_2 + 0x11) = *(undefined *)((int)param_1 + 0x15);
      *(undefined *)((int)param_2 + 0x12) = *(undefined *)((int)param_1 + 0x16);
      *(undefined2 *)(param_2 + 0x1a) = *(undefined2 *)(param_1 + 6);
      *(undefined2 *)((int)param_2 + 0x6a) = *(undefined2 *)((int)param_1 + 0x1a);
      *(undefined2 *)(param_2 + 0x1b) = *(undefined2 *)(param_1 + 7);
      *(undefined2 *)((int)param_2 + 0x6e) = *(undefined2 *)((int)param_1 + 0x1e);
      return 0x20;
    }
                    /* WARNING: Subroutine does not return */
    printf(&DAT_80025390);
  }
  if (0x2d030709 < uVar2) {
    if (uVar2 == 0x35030809) {
LAB_800abbe8:
      iVar1 = resident_get_graph_debug_800a808c();
      if (iVar1 != 2) {
        *(undefined2 *)(param_2 + 5) = *(undefined2 *)((int)param_1 + 10);
        *(undefined2 *)((int)param_2 + 0x16) = *(undefined2 *)((int)param_1 + 6);
        *(undefined *)(param_2 + 6) = *(undefined *)(param_1 + 1);
        *(undefined *)((int)param_2 + 0x19) = *(undefined *)((int)param_1 + 5);
        *(undefined *)((int)param_2 + 0x1a) = *(undefined *)(param_1 + 2);
        *(undefined *)((int)param_2 + 0x1b) = *(undefined *)((int)param_1 + 9);
        *(undefined *)(param_2 + 7) = *(undefined *)(param_1 + 3);
        *(undefined *)((int)param_2 + 0x1d) = *(undefined *)((int)param_1 + 0xd);
        *(undefined2 *)(param_2 + 0x1a) = *(undefined2 *)(param_1 + 7);
        *(undefined2 *)((int)param_2 + 0x6a) = *(undefined2 *)((int)param_1 + 0x1e);
        *(undefined2 *)(param_2 + 0x1b) = *(undefined2 *)(param_1 + 8);
        *(undefined *)(param_2 + 1) = *(undefined *)(param_1 + 4);
        *(undefined *)((int)param_2 + 5) = *(undefined *)((int)param_1 + 0x11);
        *(undefined *)((int)param_2 + 6) = *(undefined *)((int)param_1 + 0x12);
        *(undefined *)(param_2 + 2) = *(undefined *)(param_1 + 5);
        *(undefined *)((int)param_2 + 9) = *(undefined *)((int)param_1 + 0x15);
        *(undefined *)((int)param_2 + 10) = *(undefined *)((int)param_1 + 0x16);
        *(undefined *)(param_2 + 3) = *(undefined *)(param_1 + 6);
        *(undefined *)((int)param_2 + 0xd) = *(undefined *)((int)param_1 + 0x19);
        *(undefined *)((int)param_2 + 0xe) = *(undefined *)((int)param_1 + 0x1a);
        return 0x24;
      }
                    /* WARNING: Subroutine does not return */
      printf(&DAT_80025360);
    }
    if (0x35030809 < uVar2) {
      if (uVar2 == 0x39030608) {
LAB_800ac200:
        iVar1 = resident_get_graph_debug_800a808c();
        if (iVar1 != 2) {
          *(undefined *)(param_2 + 1) = *(undefined *)(param_1 + 1);
          *(undefined *)((int)param_2 + 5) = *(undefined *)((int)param_1 + 5);
          *(undefined *)((int)param_2 + 6) = *(undefined *)((int)param_1 + 6);
          *(undefined *)(param_2 + 2) = *(undefined *)(param_1 + 2);
          *(undefined *)((int)param_2 + 9) = *(undefined *)((int)param_1 + 9);
          *(undefined *)((int)param_2 + 10) = *(undefined *)((int)param_1 + 10);
          *(undefined *)(param_2 + 3) = *(undefined *)(param_1 + 3);
          *(undefined *)((int)param_2 + 0xd) = *(undefined *)((int)param_1 + 0xd);
          *(undefined *)((int)param_2 + 0xe) = *(undefined *)((int)param_1 + 0xe);
          *(undefined *)(param_2 + 4) = *(undefined *)(param_1 + 4);
          *(undefined *)((int)param_2 + 0x11) = *(undefined *)((int)param_1 + 0x11);
          *(undefined *)((int)param_2 + 0x12) = *(undefined *)((int)param_1 + 0x12);
          *(undefined2 *)(param_2 + 0x1a) = *(undefined2 *)(param_1 + 5);
          *(undefined2 *)((int)param_2 + 0x6a) = *(undefined2 *)((int)param_1 + 0x16);
          *(undefined2 *)(param_2 + 0x1b) = *(undefined2 *)(param_1 + 6);
          *(undefined2 *)((int)param_2 + 0x6e) = *(undefined2 *)((int)param_1 + 0x1a);
          return 0x1c;
        }
                    /* WARNING: Subroutine does not return */
        printf(&DAT_8002538c);
      }
      if (uVar2 < 0x39030609) {
        if (uVar2 == 0x38020508) {
LAB_800abe10:
          iVar1 = resident_get_graph_debug_800a808c();
          if (iVar1 != 2) {
            *(undefined *)(param_2 + 1) = *(undefined *)(param_1 + 1);
            *(undefined *)((int)param_2 + 5) = *(undefined *)((int)param_1 + 5);
            *(undefined *)((int)param_2 + 6) = *(undefined *)((int)param_1 + 6);
            *(undefined *)(param_2 + 2) = *(undefined *)(param_1 + 1);
            *(undefined *)((int)param_2 + 9) = *(undefined *)((int)param_1 + 5);
            *(undefined *)((int)param_2 + 10) = *(undefined *)((int)param_1 + 6);
            *(undefined *)(param_2 + 3) = *(undefined *)(param_1 + 1);
            *(undefined *)((int)param_2 + 0xd) = *(undefined *)((int)param_1 + 5);
            *(undefined *)((int)param_2 + 0xe) = *(undefined *)((int)param_1 + 6);
            *(undefined *)(param_2 + 4) = *(undefined *)(param_1 + 1);
            *(undefined *)((int)param_2 + 0x11) = *(undefined *)((int)param_1 + 5);
            *(undefined *)((int)param_2 + 0x12) = *(undefined *)((int)param_1 + 6);
            *(undefined2 *)(param_2 + 0x1a) = *(undefined2 *)((int)param_1 + 10);
            *(undefined2 *)((int)param_2 + 0x6a) = *(undefined2 *)((int)param_1 + 0xe);
            *(undefined2 *)(param_2 + 0x1b) = *(undefined2 *)((int)param_1 + 0x12);
            *(undefined2 *)((int)param_2 + 0x6e) = *(undefined2 *)((int)param_1 + 0x16);
            *(undefined2 *)(param_2 + 0x1c) = *(undefined2 *)(param_1 + 2);
            *(undefined2 *)((int)param_2 + 0x72) = *(undefined2 *)(param_1 + 3);
            *(undefined2 *)(param_2 + 0x1d) = *(undefined2 *)(param_1 + 4);
            *(undefined2 *)((int)param_2 + 0x76) = *(undefined2 *)(param_1 + 5);
            return 0x18;
          }
                    /* WARNING: Subroutine does not return */
          printf(&DAT_80025370);
        }
        if (uVar2 < 0x38020509) {
          if (uVar2 == 0x38000508) goto LAB_800abe10;
        }
        else if (uVar2 == 0x39010608) goto LAB_800ac200;
      }
      else {
        if (uVar2 == 0x3c02080c) {
LAB_800ac020:
          iVar1 = resident_get_graph_debug_800a808c();
          if (iVar1 != 2) {
            *(undefined2 *)(param_2 + 5) = *(undefined2 *)((int)param_1 + 10);
            *(undefined2 *)((int)param_2 + 0x16) = *(undefined2 *)((int)param_1 + 6);
            *(undefined *)(param_2 + 6) = *(undefined *)(param_1 + 1);
            *(undefined *)((int)param_2 + 0x19) = *(undefined *)((int)param_1 + 5);
            *(undefined *)((int)param_2 + 0x1a) = *(undefined *)(param_1 + 2);
            *(undefined *)((int)param_2 + 0x1b) = *(undefined *)((int)param_1 + 9);
            *(undefined *)(param_2 + 7) = *(undefined *)(param_1 + 3);
            *(undefined *)((int)param_2 + 0x1d) = *(undefined *)((int)param_1 + 0xd);
            *(undefined *)((int)param_2 + 0x1e) = *(undefined *)(param_1 + 4);
            *(undefined *)((int)param_2 + 0x1f) = *(undefined *)((int)param_1 + 0x11);
            *(undefined2 *)(param_2 + 0x1a) = *(undefined2 *)((int)param_1 + 0x16);
            *(undefined2 *)((int)param_2 + 0x6a) = *(undefined2 *)((int)param_1 + 0x1a);
            *(undefined2 *)(param_2 + 0x1b) = *(undefined2 *)((int)param_1 + 0x1e);
            *(undefined2 *)((int)param_2 + 0x6e) = *(undefined2 *)((int)param_1 + 0x22);
            *(undefined2 *)(param_2 + 0x1c) = *(undefined2 *)(param_1 + 5);
            *(undefined2 *)((int)param_2 + 0x72) = *(undefined2 *)(param_1 + 6);
            *(undefined2 *)(param_2 + 0x1d) = *(undefined2 *)(param_1 + 7);
            *(undefined2 *)((int)param_2 + 0x76) = *(undefined2 *)(param_1 + 8);
            return 0x24;
          }
                    /* WARNING: Subroutine does not return */
          printf(s_GT4L_80025380);
        }
        if (uVar2 < 0x3c02080d) {
          if (uVar2 == 0x3c00080c) goto LAB_800ac020;
        }
        else if ((uVar2 == 0x3d010a0c) || (uVar2 == 0x3d030a0c)) {
          iVar1 = resident_get_graph_debug_800a808c();
          if (iVar1 != 2) {
            *(undefined2 *)(param_2 + 5) = *(undefined2 *)((int)param_1 + 10);
            *(undefined2 *)((int)param_2 + 0x16) = *(undefined2 *)((int)param_1 + 6);
            *(undefined *)(param_2 + 6) = *(undefined *)(param_1 + 1);
            *(undefined *)((int)param_2 + 0x19) = *(undefined *)((int)param_1 + 5);
            *(undefined *)((int)param_2 + 0x1a) = *(undefined *)(param_1 + 2);
            *(undefined *)((int)param_2 + 0x1b) = *(undefined *)((int)param_1 + 9);
            *(undefined *)(param_2 + 7) = *(undefined *)(param_1 + 3);
            *(undefined *)((int)param_2 + 0x1d) = *(undefined *)((int)param_1 + 0xd);
            *(undefined *)((int)param_2 + 0x1e) = *(undefined *)(param_1 + 4);
            *(undefined *)((int)param_2 + 0x1f) = *(undefined *)((int)param_1 + 0x11);
            *(undefined2 *)(param_2 + 0x1a) = *(undefined2 *)(param_1 + 9);
            *(undefined2 *)((int)param_2 + 0x6a) = *(undefined2 *)((int)param_1 + 0x26);
            *(undefined2 *)(param_2 + 0x1b) = *(undefined2 *)(param_1 + 10);
            *(undefined2 *)((int)param_2 + 0x6e) = *(undefined2 *)((int)param_1 + 0x2a);
            *(undefined *)(param_2 + 1) = *(undefined *)(param_1 + 5);
            *(undefined *)((int)param_2 + 5) = *(undefined *)((int)param_1 + 0x15);
            *(undefined *)((int)param_2 + 6) = *(undefined *)((int)param_1 + 0x16);
            *(undefined *)(param_2 + 2) = *(undefined *)(param_1 + 6);
            *(undefined *)((int)param_2 + 9) = *(undefined *)((int)param_1 + 0x19);
            *(undefined *)((int)param_2 + 10) = *(undefined *)((int)param_1 + 0x1a);
            *(undefined *)(param_2 + 3) = *(undefined *)(param_1 + 7);
            *(undefined *)((int)param_2 + 0xd) = *(undefined *)((int)param_1 + 0x1d);
            *(undefined *)((int)param_2 + 0xe) = *(undefined *)((int)param_1 + 0x1e);
            *(undefined *)(param_2 + 4) = *(undefined *)(param_1 + 8);
            *(undefined *)((int)param_2 + 0x11) = *(undefined *)((int)param_1 + 0x21);
            *(undefined *)((int)param_2 + 0x12) = *(undefined *)((int)param_1 + 0x22);
            return 0x2c;
          }
                    /* WARNING: Subroutine does not return */
          printf(&DAT_80025398);
        }
      }
      goto LAB_800ac59c;
    }
    if (uVar2 == 0x31030506) {
LAB_800aba20:
      iVar1 = resident_get_graph_debug_800a808c();
      if (iVar1 != 2) {
        *(undefined *)(param_2 + 1) = *(undefined *)(param_1 + 1);
        *(undefined *)((int)param_2 + 5) = *(undefined *)((int)param_1 + 5);
        *(undefined *)((int)param_2 + 6) = *(undefined *)((int)param_1 + 6);
        *(undefined *)(param_2 + 2) = *(undefined *)(param_1 + 2);
        *(undefined *)((int)param_2 + 9) = *(undefined *)((int)param_1 + 9);
        *(undefined *)((int)param_2 + 10) = *(undefined *)((int)param_1 + 10);
        *(undefined *)(param_2 + 3) = *(undefined *)(param_1 + 3);
        *(undefined *)((int)param_2 + 0xd) = *(undefined *)((int)param_1 + 0xd);
        *(undefined *)((int)param_2 + 0xe) = *(undefined *)((int)param_1 + 0xe);
        *(undefined2 *)(param_2 + 0x1a) = *(undefined2 *)(param_1 + 4);
        *(undefined2 *)((int)param_2 + 0x6a) = *(undefined2 *)((int)param_1 + 0x12);
        *(undefined2 *)(param_2 + 0x1b) = *(undefined2 *)(param_1 + 5);
        return 0x18;
      }
                    /* WARNING: Subroutine does not return */
      printf(&DAT_80025354);
    }
    if (uVar2 < 0x31030507) {
      if (uVar2 == 0x30020406) {
LAB_800ab6fc:
        iVar1 = resident_get_graph_debug_800a808c();
        if (iVar1 != 2) {
          *(undefined *)(param_2 + 1) = *(undefined *)(param_1 + 1);
          *(undefined *)((int)param_2 + 5) = *(undefined *)((int)param_1 + 5);
          *(undefined *)((int)param_2 + 6) = *(undefined *)((int)param_1 + 6);
          *(undefined *)(param_2 + 2) = *(undefined *)(param_1 + 1);
          *(undefined *)((int)param_2 + 9) = *(undefined *)((int)param_1 + 5);
          *(undefined *)((int)param_2 + 10) = *(undefined *)((int)param_1 + 6);
          *(undefined *)(param_2 + 3) = *(undefined *)(param_1 + 1);
          *(undefined *)((int)param_2 + 0xd) = *(undefined *)((int)param_1 + 5);
          *(undefined *)((int)param_2 + 0xe) = *(undefined *)((int)param_1 + 6);
          *(undefined2 *)(param_2 + 0x1a) = *(undefined2 *)((int)param_1 + 10);
          *(undefined2 *)((int)param_2 + 0x6a) = *(undefined2 *)((int)param_1 + 0xe);
          *(undefined2 *)(param_2 + 0x1b) = *(undefined2 *)((int)param_1 + 0x12);
          *(undefined2 *)(param_2 + 0x1c) = *(undefined2 *)(param_1 + 2);
          *(undefined2 *)((int)param_2 + 0x72) = *(undefined2 *)(param_1 + 3);
          *(undefined2 *)(param_2 + 0x1d) = *(undefined2 *)(param_1 + 4);
          return 0x14;
        }
                    /* WARNING: Subroutine does not return */
        printf(&DAT_80025338);
      }
      if (uVar2 < 0x30020407) {
        if (uVar2 == 0x30000406) goto LAB_800ab6fc;
      }
      else if (uVar2 == 0x31010506) goto LAB_800aba20;
    }
    else {
      if (uVar2 == 0x34020609) {
LAB_800ab8a0:
        iVar1 = resident_get_graph_debug_800a808c();
        if (iVar1 != 2) {
          *(undefined2 *)(param_2 + 5) = *(undefined2 *)((int)param_1 + 10);
          *(undefined2 *)((int)param_2 + 0x16) = *(undefined2 *)((int)param_1 + 6);
          *(undefined *)(param_2 + 6) = *(undefined *)(param_1 + 1);
          *(undefined *)((int)param_2 + 0x19) = *(undefined *)((int)param_1 + 5);
          *(undefined *)((int)param_2 + 0x1a) = *(undefined *)(param_1 + 2);
          *(undefined *)((int)param_2 + 0x1b) = *(undefined *)((int)param_1 + 9);
          *(undefined *)(param_2 + 7) = *(undefined *)(param_1 + 3);
          *(undefined *)((int)param_2 + 0x1d) = *(undefined *)((int)param_1 + 0xd);
          *(undefined2 *)(param_2 + 0x1a) = *(undefined2 *)((int)param_1 + 0x12);
          *(undefined2 *)((int)param_2 + 0x6a) = *(undefined2 *)((int)param_1 + 0x16);
          *(undefined2 *)(param_2 + 0x1b) = *(undefined2 *)((int)param_1 + 0x1a);
          *(undefined2 *)(param_2 + 0x1c) = *(undefined2 *)(param_1 + 4);
          *(undefined2 *)((int)param_2 + 0x72) = *(undefined2 *)(param_1 + 5);
          *(undefined2 *)(param_2 + 0x1d) = *(undefined2 *)(param_1 + 6);
          return 0x1c;
        }
                    /* WARNING: Subroutine does not return */
        printf(s_GT3L_80025348);
      }
      if (uVar2 < 0x3402060a) {
        if (uVar2 == 0x34000609) goto LAB_800ab8a0;
      }
      else if (uVar2 == 0x35010809) goto LAB_800abbe8;
    }
    goto LAB_800ac59c;
  }
  if (uVar2 == 0x25030607) {
LAB_800abad4:
    iVar1 = resident_get_graph_debug_800a808c();
    if (iVar1 != 2) {
      *(undefined2 *)(param_2 + 5) = *(undefined2 *)((int)param_1 + 10);
      *(undefined2 *)((int)param_2 + 0x16) = *(undefined2 *)((int)param_1 + 6);
      *(undefined *)(param_2 + 6) = *(undefined *)(param_1 + 1);
      *(undefined *)((int)param_2 + 0x19) = *(undefined *)((int)param_1 + 5);
      *(undefined *)((int)param_2 + 0x1a) = *(undefined *)(param_1 + 2);
      *(undefined *)((int)param_2 + 0x1b) = *(undefined *)((int)param_1 + 9);
      *(undefined *)(param_2 + 7) = *(undefined *)(param_1 + 3);
      *(undefined *)((int)param_2 + 0x1d) = *(undefined *)((int)param_1 + 0xd);
      *(undefined *)(param_2 + 1) = *(undefined *)(param_1 + 4);
      *(undefined *)((int)param_2 + 5) = *(undefined *)((int)param_1 + 0x11);
      *(undefined *)((int)param_2 + 6) = *(undefined *)((int)param_1 + 0x12);
      *(undefined *)(param_2 + 2) = *(undefined *)(param_1 + 4);
      *(undefined *)((int)param_2 + 9) = *(undefined *)((int)param_1 + 0x11);
      *(undefined *)((int)param_2 + 10) = *(undefined *)((int)param_1 + 0x12);
      *(undefined *)(param_2 + 3) = *(undefined *)(param_1 + 4);
      *(undefined *)((int)param_2 + 0xd) = *(undefined *)((int)param_1 + 0x11);
      *(undefined *)((int)param_2 + 0xe) = *(undefined *)((int)param_1 + 0x12);
      *(undefined2 *)(param_2 + 0x1a) = *(undefined2 *)(param_1 + 5);
      *(undefined2 *)((int)param_2 + 0x6a) = *(undefined2 *)((int)param_1 + 0x16);
      *(undefined2 *)(param_2 + 0x1b) = *(undefined2 *)(param_1 + 6);
      return 0x1c;
    }
                    /* WARNING: Subroutine does not return */
    printf(&DAT_80025358);
  }
  if (0x25030607 < uVar2) {
    if (uVar2 == 0x29030305) {
LAB_800ac11c:
      iVar1 = resident_get_graph_debug_800a808c();
      if (iVar1 != 2) {
        *(undefined *)(param_2 + 1) = *(undefined *)(param_1 + 1);
        *(undefined *)((int)param_2 + 5) = *(undefined *)((int)param_1 + 5);
        *(undefined *)((int)param_2 + 6) = *(undefined *)((int)param_1 + 6);
        *(undefined *)(param_2 + 2) = *(undefined *)(param_1 + 1);
        *(undefined *)((int)param_2 + 9) = *(undefined *)((int)param_1 + 5);
        *(undefined *)((int)param_2 + 10) = *(undefined *)((int)param_1 + 6);
        *(undefined *)(param_2 + 3) = *(undefined *)(param_1 + 1);
        *(undefined *)((int)param_2 + 0xd) = *(undefined *)((int)param_1 + 5);
        *(undefined *)((int)param_2 + 0xe) = *(undefined *)((int)param_1 + 6);
        *(undefined *)(param_2 + 4) = *(undefined *)(param_1 + 1);
        *(undefined *)((int)param_2 + 0x11) = *(undefined *)((int)param_1 + 5);
        *(undefined *)((int)param_2 + 0x12) = *(undefined *)((int)param_1 + 6);
        *(undefined2 *)(param_2 + 0x1a) = *(undefined2 *)(param_1 + 2);
        *(undefined2 *)((int)param_2 + 0x6a) = *(undefined2 *)((int)param_1 + 10);
        *(undefined2 *)(param_2 + 0x1b) = *(undefined2 *)(param_1 + 3);
        *(undefined2 *)((int)param_2 + 0x6e) = *(undefined2 *)((int)param_1 + 0xe);
        return 0x10;
      }
                    /* WARNING: Subroutine does not return */
      printf(&DAT_80025388);
    }
    if (uVar2 < 0x29030306) {
      if (uVar2 == 0x28020405) {
LAB_800abcfc:
        iVar1 = resident_get_graph_debug_800a808c();
        if (iVar1 != 2) {
          *(undefined *)(param_2 + 1) = *(undefined *)(param_1 + 1);
          *(undefined *)((int)param_2 + 5) = *(undefined *)((int)param_1 + 5);
          *(undefined *)((int)param_2 + 6) = *(undefined *)((int)param_1 + 6);
          *(undefined *)(param_2 + 2) = *(undefined *)(param_1 + 1);
          *(undefined *)((int)param_2 + 9) = *(undefined *)((int)param_1 + 5);
          *(undefined *)((int)param_2 + 10) = *(undefined *)((int)param_1 + 6);
          *(undefined *)(param_2 + 3) = *(undefined *)(param_1 + 1);
          *(undefined *)((int)param_2 + 0xd) = *(undefined *)((int)param_1 + 5);
          *(undefined *)((int)param_2 + 0xe) = *(undefined *)((int)param_1 + 6);
          *(undefined *)(param_2 + 4) = *(undefined *)(param_1 + 1);
          *(undefined *)((int)param_2 + 0x11) = *(undefined *)((int)param_1 + 5);
          *(undefined *)((int)param_2 + 0x12) = *(undefined *)((int)param_1 + 6);
          *(undefined2 *)(param_2 + 0x1a) = *(undefined2 *)((int)param_1 + 10);
          *(undefined2 *)((int)param_2 + 0x6a) = *(undefined2 *)(param_1 + 3);
          *(undefined2 *)(param_2 + 0x1b) = *(undefined2 *)((int)param_1 + 0xe);
          *(undefined2 *)((int)param_2 + 0x6e) = *(undefined2 *)(param_1 + 4);
          *(undefined2 *)(param_2 + 0x1c) = *(undefined2 *)(param_1 + 2);
          *(undefined2 *)((int)param_2 + 0x72) = *(undefined2 *)(param_1 + 2);
          *(undefined2 *)(param_2 + 0x1d) = *(undefined2 *)(param_1 + 2);
          *(undefined2 *)((int)param_2 + 0x76) = *(undefined2 *)(param_1 + 2);
          return 0x14;
        }
                    /* WARNING: Subroutine does not return */
        printf(&DAT_80025368);
      }
      if (uVar2 < 0x28020406) {
        if (uVar2 == 0x28000405) goto LAB_800abcfc;
      }
      else if (uVar2 == 0x29010305) goto LAB_800ac11c;
    }
    else {
      if (uVar2 == 0x2c020709) {
LAB_800abf24:
        iVar1 = resident_get_graph_debug_800a808c();
        if (iVar1 != 2) {
          *(undefined2 *)(param_2 + 5) = *(undefined2 *)((int)param_1 + 10);
          *(undefined2 *)((int)param_2 + 0x16) = *(undefined2 *)((int)param_1 + 6);
          *(undefined *)(param_2 + 6) = *(undefined *)(param_1 + 1);
          *(undefined *)((int)param_2 + 0x19) = *(undefined *)((int)param_1 + 5);
          *(undefined *)((int)param_2 + 0x1a) = *(undefined *)(param_1 + 2);
          *(undefined *)((int)param_2 + 0x1b) = *(undefined *)((int)param_1 + 9);
          *(undefined *)(param_2 + 7) = *(undefined *)(param_1 + 3);
          *(undefined *)((int)param_2 + 0x1d) = *(undefined *)((int)param_1 + 0xd);
          *(undefined *)((int)param_2 + 0x1e) = *(undefined *)(param_1 + 4);
          *(undefined *)((int)param_2 + 0x1f) = *(undefined *)((int)param_1 + 0x11);
          *(undefined2 *)(param_2 + 0x1a) = *(undefined2 *)((int)param_1 + 0x16);
          *(undefined2 *)((int)param_2 + 0x6a) = *(undefined2 *)(param_1 + 6);
          *(undefined2 *)(param_2 + 0x1b) = *(undefined2 *)((int)param_1 + 0x1a);
          *(undefined2 *)((int)param_2 + 0x6e) = *(undefined2 *)(param_1 + 7);
          *(undefined2 *)(param_2 + 0x1c) = *(undefined2 *)(param_1 + 5);
          *(undefined2 *)((int)param_2 + 0x72) = *(undefined2 *)(param_1 + 5);
          *(undefined2 *)(param_2 + 0x1d) = *(undefined2 *)(param_1 + 5);
          *(undefined2 *)((int)param_2 + 0x76) = *(undefined2 *)(param_1 + 5);
          return 0x20;
        }
                    /* WARNING: Subroutine does not return */
        printf(s_FT4L_80025378);
      }
      if (uVar2 < 0x2c02070a) {
        if (uVar2 == 0x2c000709) goto LAB_800abf24;
      }
      else if (uVar2 == 0x2d010709) goto LAB_800ac2e4;
    }
    goto LAB_800ac59c;
  }
  if (uVar2 == 0x21030304) {
LAB_800ab96c:
    iVar1 = resident_get_graph_debug_800a808c();
    if (iVar1 == 2) {
                    /* WARNING: Subroutine does not return */
      printf(&DAT_80025350);
    }
    *(undefined *)(param_2 + 1) = *(undefined *)(param_1 + 1);
    *(undefined *)((int)param_2 + 5) = *(undefined *)((int)param_1 + 5);
    *(undefined *)((int)param_2 + 6) = *(undefined *)((int)param_1 + 6);
    *(undefined *)(param_2 + 2) = *(undefined *)(param_1 + 1);
    *(undefined *)((int)param_2 + 9) = *(undefined *)((int)param_1 + 5);
    *(undefined *)((int)param_2 + 10) = *(undefined *)((int)param_1 + 6);
    *(undefined *)(param_2 + 3) = *(undefined *)(param_1 + 1);
    *(undefined *)((int)param_2 + 0xd) = *(undefined *)((int)param_1 + 5);
    *(undefined *)((int)param_2 + 0xe) = *(undefined *)((int)param_1 + 6);
    *(undefined2 *)(param_2 + 0x1a) = *(undefined2 *)(param_1 + 2);
    *(undefined2 *)((int)param_2 + 0x6a) = *(undefined2 *)((int)param_1 + 10);
    *(undefined2 *)(param_2 + 0x1b) = *(undefined2 *)(param_1 + 3);
  }
  else {
    if (0x21030304 < uVar2) {
      if (uVar2 == 0x24020507) {
LAB_800ab7d4:
        iVar1 = resident_get_graph_debug_800a808c();
        if (iVar1 != 2) {
          *(undefined2 *)(param_2 + 5) = *(undefined2 *)((int)param_1 + 10);
          *(undefined2 *)((int)param_2 + 0x16) = *(undefined2 *)((int)param_1 + 6);
          *(undefined *)(param_2 + 6) = *(undefined *)(param_1 + 1);
          *(undefined *)((int)param_2 + 0x19) = *(undefined *)((int)param_1 + 5);
          *(undefined *)((int)param_2 + 0x1a) = *(undefined *)(param_1 + 2);
          *(undefined *)((int)param_2 + 0x1b) = *(undefined *)((int)param_1 + 9);
          *(undefined *)(param_2 + 7) = *(undefined *)(param_1 + 3);
          *(undefined *)((int)param_2 + 0x1d) = *(undefined *)((int)param_1 + 0xd);
          *(undefined2 *)(param_2 + 0x1a) = *(undefined2 *)((int)param_1 + 0x12);
          *(undefined2 *)((int)param_2 + 0x6a) = *(undefined2 *)(param_1 + 5);
          *(undefined2 *)(param_2 + 0x1b) = *(undefined2 *)((int)param_1 + 0x16);
          *(undefined2 *)(param_2 + 0x1c) = *(undefined2 *)(param_1 + 4);
          *(undefined2 *)((int)param_2 + 0x72) = *(undefined2 *)(param_1 + 4);
          *(undefined2 *)(param_2 + 0x1d) = *(undefined2 *)(param_1 + 4);
          return 0x18;
        }
                    /* WARNING: Subroutine does not return */
        printf(s_FT3L_80025340);
      }
      if (uVar2 < 0x24020508) {
        if (uVar2 == 0x24000507) goto LAB_800ab7d4;
      }
      else if (uVar2 == 0x25010607) goto LAB_800abad4;
      goto LAB_800ac59c;
    }
    if (uVar2 != 0x20020304) {
      if (0x20020304 < uVar2) {
        if (uVar2 != 0x21010304) goto LAB_800ac59c;
        goto LAB_800ab96c;
      }
      if (uVar2 != 0x20000304) {
LAB_800ac59c:
                    /* WARNING: Subroutine does not return */
        printf(s_unsupported_type___08x__800253a0,*param_2 & 0xfdffffff);
      }
    }
    iVar1 = resident_get_graph_debug_800a808c();
    if (iVar1 == 2) {
                    /* WARNING: Subroutine does not return */
      printf(&DAT_80025330);
    }
    *(undefined *)(param_2 + 1) = *(undefined *)(param_1 + 1);
    *(undefined *)((int)param_2 + 5) = *(undefined *)((int)param_1 + 5);
    *(undefined *)((int)param_2 + 6) = *(undefined *)((int)param_1 + 6);
    *(undefined *)(param_2 + 2) = *(undefined *)(param_1 + 1);
    *(undefined *)((int)param_2 + 9) = *(undefined *)((int)param_1 + 5);
    *(undefined *)((int)param_2 + 10) = *(undefined *)((int)param_1 + 6);
    *(undefined *)(param_2 + 3) = *(undefined *)(param_1 + 1);
    *(undefined *)((int)param_2 + 0xd) = *(undefined *)((int)param_1 + 5);
    *(undefined *)((int)param_2 + 0xe) = *(undefined *)((int)param_1 + 6);
    *(undefined2 *)(param_2 + 0x1a) = *(undefined2 *)((int)param_1 + 10);
    *(undefined2 *)((int)param_2 + 0x6a) = *(undefined2 *)(param_1 + 3);
    *(undefined2 *)(param_2 + 0x1b) = *(undefined2 *)((int)param_1 + 0xe);
    *(undefined2 *)(param_2 + 0x1c) = *(undefined2 *)(param_1 + 2);
    *(undefined2 *)((int)param_2 + 0x72) = *(undefined2 *)(param_1 + 2);
    *(undefined2 *)(param_2 + 0x1d) = *(undefined2 *)(param_1 + 2);
  }
  return 0x10;
}



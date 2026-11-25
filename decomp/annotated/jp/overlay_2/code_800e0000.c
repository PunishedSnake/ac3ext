/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800e019c */
/* unresolved. body: return param_1 + 0x10; */


int overlay_2_entry_800e019c(int param_1)

{
  return param_1 + 0x10;
}



/* 800e01ac */
/* unresolved. body: *(int *)(DAT_80112dc0 + 0x3c) = param_1; return param_1 + 0x10; */


int overlay_2_entry_800e01ac(int param_1)

{
  *(int *)(DAT_80112dc0 + 0x3c) = param_1;
  return param_1 + 0x10;
}



/* 800e01c4 */
/* upstream candidate. Purpose unresolved */


undefined4 * overlay_2_o2_line_command_800e01c4(undefined4 *param_1,int param_2,int param_3)

{
  uint3 uVar1;
  undefined4 *puVar2;
  undefined uVar3;
  int iVar4;
  uint *puVar5;
  uint *puVar6;
  
  iVar4 = DAT_80112dc0;
  puVar2 = DAT_80112db4;
  if ((*(short *)(param_1 + 3) == 0) ||
     (*(ushort *)((int)param_1 + 0xe) ==
      (ushort)*(byte *)(*(int *)(DAT_80112dc0 + 0x5c) + (int)*(short *)(param_1 + 3)))) {
    puVar6 = *(uint **)(DAT_80112dc0 + 4);
    *(uint **)(DAT_80112dc0 + 4) = puVar6 + 4;
    *puVar2 = *param_1;
    puVar2[1] = param_1[1];
    iVar4 = (*(code *)(&PTR_FUN_8010aeac)[*(short *)(*(int *)(iVar4 + 0x3c) + 10)])();
    puVar2 = DAT_80112db4;
    if (iVar4 != 0) {
      *(short *)(puVar6 + 2) = *(short *)DAT_80112db4 + *(short *)(param_3 + 4);
      *(short *)((int)puVar6 + 10) = *(short *)((int)puVar2 + 2) + *(short *)(param_3 + 6);
      *(short *)(puVar6 + 3) = *(short *)(puVar2 + 1) + *(short *)(param_3 + 4);
      *(short *)((int)puVar6 + 0xe) = *(short *)((int)puVar2 + 6) + *(short *)(param_3 + 6);
      uVar1 = *(uint3 *)(param_1 + 2);
      *(undefined *)((int)puVar6 + 3) = 3;
      puVar6[1] = (uint)uVar1;
                    /* Probable PsyQ macro: setLineF2() */
      *(undefined *)((int)puVar6 + 7) = 0x40;
      uVar3 = 0x42;
      if (*(char *)((int)param_1 + 0xb) == '\0') {
        uVar3 = 0x40;
      }
      *(undefined *)((int)puVar6 + 7) = uVar3;
      iVar4 = DAT_80112dc0;
                    /* Probable PsyQ macro: addPrim(). */
      *puVar6 = *puVar6 & 0xff000000 |
                *(uint *)(*(short *)(*(int *)(DAT_80112dc0 + 0x3c) + 0xe) * 4 + param_2) & 0xffffff;
      puVar5 = (uint *)(*(short *)(*(int *)(iVar4 + 0x3c) + 0xe) * 4 + param_2);
      *puVar5 = *puVar5 & 0xff000000 | (uint)puVar6 & 0xffffff;
    }
  }
  return param_1 + 5;
}



/* 800e03cc */
/* listing expression. body: return; */


void overlay_2_empty_return_800e03cc(void)

{
  return;
}



/* 800e03d4 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_slide_screen_side_800e03d4(int param_1)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = DAT_80112dc4;
  param_1 = param_1 * 0xc;
  iVar4 = param_1 + *(int *)(DAT_80112dc4 + 0x16c);
  sVar1 = *(short *)(iVar4 + 10);
  if (sVar1 != 1) {
    if (sVar1 < 2) {
      if ((sVar1 == 0) && (iVar3 = *(int *)(DAT_80112dc4 + 0x1a4), 0 < iVar3)) {
        if (iVar3 < 0x1b) {
          *(short *)(iVar4 + 4) = *(short *)(iVar4 + 4) + *(short *)(iVar4 + 8);
          param_1 = param_1 + *(int *)(iVar2 + 0x16c);
          if (0 < *(short *)(param_1 + 8)) {
            *(short *)(param_1 + 8) = *(short *)(param_1 + 8) + -1;
          }
        }
        else if (iVar3 < 0x1d) {
          *(short *)(iVar4 + 4) = *(short *)(iVar4 + 4) + 3;
        }
        else if (iVar3 < 0x1f) {
          if (iVar3 == 0x1d) {
            func_0x8002db4c(0x5c);
          }
          param_1 = param_1 + *(int *)(DAT_80112dc4 + 0x16c);
          *(short *)(param_1 + 4) = *(short *)(param_1 + 4) + -1;
        }
        else {
          *(undefined2 *)(iVar4 + 8) = 0;
          *(undefined2 *)(param_1 + *(int *)(iVar2 + 0x16c) + 10) = 1;
        }
      }
    }
    else if (sVar1 == 2) {
      *(short *)(iVar4 + 4) = *(short *)(iVar4 + 4) - *(short *)(iVar4 + 8);
      param_1 = param_1 + *(int *)(iVar2 + 0x16c);
      if (*(short *)(param_1 + 4) < -0x13f) {
        *(undefined2 *)(param_1 + 10) = 3;
      }
      else {
        *(short *)(param_1 + 8) = *(short *)(param_1 + 8) + 2;
      }
    }
  }
  return;
}



/* 800e056c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_slide_screen_top_800e056c(int param_1)

{
  short sVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = DAT_80112dc4;
  param_1 = param_1 * 0xc;
  iVar3 = param_1 + *(int *)(DAT_80112dc4 + 0x16c);
  sVar1 = *(short *)(iVar3 + 10);
  if (sVar1 == 1) {
    if (399 < *(int *)(DAT_80112dc4 + 0x1a4)) {
      return;
    }
    *(int *)(DAT_80112dc4 + 0x1a4) = *(int *)(DAT_80112dc4 + 0x1a4) + 1;
    return;
  }
  if (sVar1 < 2) {
    if (sVar1 != 0) {
      return;
    }
    if (*(int *)(DAT_80112dc4 + 0x1a4) == 0x2b) {
      func_0x8002db4c(0x5c);
    }
    iVar2 = DAT_80112dc4;
    iVar3 = *(int *)(DAT_80112dc4 + 0x1a4);
    if (iVar3 < 0x1f) {
      iVar3 = param_1 + *(int *)(DAT_80112dc4 + 0x16c);
      *(short *)(iVar3 + 6) = *(short *)(iVar3 + 6) + *(short *)(iVar3 + 8);
      param_1 = param_1 + *(int *)(iVar2 + 0x16c);
      if (0 < *(short *)(param_1 + 8)) {
        *(short *)(param_1 + 8) = *(short *)(param_1 + 8) + -1;
      }
    }
    else if (iVar3 < 0x21) {
      param_1 = param_1 + *(int *)(DAT_80112dc4 + 0x16c);
      *(short *)(param_1 + 6) = *(short *)(param_1 + 6) + 8;
    }
    else if (iVar3 < 0x23) {
      param_1 = param_1 + *(int *)(DAT_80112dc4 + 0x16c);
      *(short *)(param_1 + 6) = *(short *)(param_1 + 6) + -4;
    }
    else {
      *(undefined2 *)(param_1 + *(int *)(DAT_80112dc4 + 0x16c) + 10) = 1;
      *(undefined2 *)(*(int *)(iVar2 + 0x16c) + 0x5c) = 0xffd4;
    }
    if (*(int *)(DAT_80112dc4 + 0x1a4) == 0x21) {
      func_0x8002db4c(0x5c);
    }
    iVar2 = *(int *)(DAT_80112dc4 + 0x1a4) + 1;
  }
  else {
    if (sVar1 != 2) {
      return;
    }
    *(short *)(iVar3 + 6) = *(short *)(iVar3 + 6) + *(short *)(iVar3 + 8);
    param_1 = param_1 + *(int *)(iVar2 + 0x16c);
    if (*(short *)(param_1 + 6) < -0x1df) {
      *(undefined2 *)(param_1 + 10) = 3;
    }
    else {
      *(short *)(param_1 + 8) = *(short *)(param_1 + 8) + -2;
    }
    if (*(int *)(DAT_80112dc4 + 0x1a4) < 1) {
      return;
    }
    iVar2 = *(int *)(DAT_80112dc4 + 0x1a4) + -1;
  }
  *(int *)(DAT_80112dc4 + 0x1a4) = iVar2;
  return;
}



/* 800e0798 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_slide_screen_bottom_800e0798(int param_1)

{
  short sVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = DAT_80112dc4;
  param_1 = param_1 * 0xc;
  iVar3 = param_1 + *(int *)(DAT_80112dc4 + 0x16c);
  sVar1 = *(short *)(iVar3 + 10);
  if (sVar1 == 1) {
    if (*(short *)(iVar3 + 6) < 0) {
      *(undefined2 *)(iVar3 + 6) = 0;
      return;
    }
  }
  else if (sVar1 < 2) {
    if (sVar1 != 0) {
      return;
    }
    if (*(short *)(*(int *)(DAT_80112dc4 + 0x16c) + 0x46) == 1) {
      *(short *)(iVar3 + 6) = *(short *)(iVar3 + 6) + *(short *)(iVar3 + 8);
      iVar2 = param_1 + *(int *)(iVar2 + 0x16c);
      if (*(short *)(iVar2 + 6) < 0) {
        *(undefined2 *)(iVar2 + 6) = 0;
      }
      param_1 = param_1 + *(int *)(DAT_80112dc4 + 0x16c);
      if (*(short *)(param_1 + 8) < 0) {
        *(short *)(param_1 + 8) = *(short *)(param_1 + 8) + 2;
        return;
      }
      *(undefined2 *)(param_1 + 10) = 1;
      return;
    }
  }
  else {
    if (sVar1 != 2) {
      return;
    }
    *(short *)(iVar3 + 6) = *(short *)(iVar3 + 6) + *(short *)(iVar3 + 8);
    param_1 = param_1 + *(int *)(iVar2 + 0x16c);
    if (*(short *)(param_1 + 6) < 0x1e0) {
      *(short *)(param_1 + 8) = *(short *)(param_1 + 8) + 4;
      return;
    }
    *(undefined2 *)(param_1 + 10) = 3;
  }
  return;
}



/* 800e08d4 */
/* upstream candidate. switch dispatch */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_entry_motion_800e08d4(int param_1)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = DAT_80112dc4;
  switch(param_1) {
  case 0:
    overlay_2_empty_return_800e03cc(param_1);
    break;
  case 1:
    overlay_2_o2_slide_screen_side_800e03d4(param_1);
    break;
  case 5:
    overlay_2_o2_slide_screen_top_800e056c(param_1);
    break;
  case 7:
    overlay_2_o2_slide_screen_bottom_800e0798(param_1);
    break;
  case 0xb:
    iVar4 = param_1 * 0xc;
    iVar3 = iVar4 + *(int *)(DAT_80112dc4 + 0x16c);
    sVar1 = *(short *)(iVar3 + 10);
    if (sVar1 == 1) {
      return;
    }
    if (1 < sVar1) {
      if (sVar1 != 2) {
        return;
      }
      *(short *)(iVar3 + 4) = *(short *)(iVar3 + 4) + *(short *)(iVar3 + 8);
      iVar3 = iVar4 + *(int *)(iVar2 + 0x16c);
      *(short *)(iVar3 + 8) = *(short *)(iVar3 + 8) + 1;
      param_1 = iVar4 + *(int *)(iVar2 + 0x16c);
      if (*(short *)(param_1 + 8) < 0x1a) {
        return;
      }
      goto LAB_800e0dc0;
    }
    if (sVar1 != 0) {
      return;
    }
    *(short *)(iVar3 + 4) = *(short *)(iVar3 + 4) + *(short *)(iVar3 + 8);
    iVar4 = iVar4 + *(int *)(iVar2 + 0x16c);
    goto LAB_800e0c78;
  case 0xc:
    iVar3 = param_1 * 0xc;
    iVar4 = iVar3 + *(int *)(DAT_80112dc4 + 0x16c);
    sVar1 = *(short *)(iVar4 + 10);
    if (sVar1 == 1) {
      return;
    }
    if (sVar1 < 2) {
      if (sVar1 != 0) {
        return;
      }
      *(short *)(iVar4 + 4) = *(short *)(iVar4 + 4) + *(short *)(iVar4 + 8);
      iVar2 = iVar3 + *(int *)(iVar2 + 0x16c);
      if (0 < *(short *)(iVar2 + 8)) {
        *(short *)(iVar2 + 8) = *(short *)(iVar2 + 8) + -1;
      }
      iVar2 = iVar3 + *(int *)(DAT_80112dc4 + 0x16c);
      if (*(short *)(iVar2 + 8) == 0) {
        *(undefined2 *)(iVar2 + 10) = 1;
      }
      iVar2 = DAT_80112dc4;
      if (((*(uint *)(_DAT_800bce60 + 0x128) & 8) != 0) &&
         ((*(uint *)(_DAT_800bce60 + 300) & 8) != 0)) {
        iVar4 = iVar3 + *(int *)(DAT_80112dc4 + 0x16c);
        *(short *)(iVar4 + 8) = -*(short *)(iVar4 + 8);
        *(undefined2 *)(iVar3 + *(int *)(iVar2 + 0x16c) + 10) = 2;
      }
      iVar2 = DAT_80112dc4;
      if ((*(uint *)(_DAT_800bce60 + 0x128) & 4) == 0) {
        return;
      }
      if ((*(uint *)(_DAT_800bce60 + 300) & 4) == 0) {
        return;
      }
      iVar4 = param_1 * 0xc + *(int *)(DAT_80112dc4 + 0x16c);
      *(short *)(iVar4 + 8) = -*(short *)(iVar4 + 8);
      *(undefined2 *)(param_1 * 0xc + *(int *)(iVar2 + 0x16c) + 10) = 2;
      return;
    }
    if (sVar1 != 2) {
      return;
    }
    *(short *)(iVar4 + 4) = *(short *)(iVar4 + 4) + *(short *)(iVar4 + 8);
    iVar4 = iVar3 + *(int *)(iVar2 + 0x16c);
    *(short *)(iVar4 + 8) = *(short *)(iVar4 + 8) + -1;
    param_1 = iVar3 + *(int *)(iVar2 + 0x16c);
    if (-0x19 < *(short *)(param_1 + 8)) {
      return;
    }
LAB_800e0dc0:
    *(undefined2 *)(param_1 + 10) = 3;
    break;
  case 0xd:
    iVar4 = param_1 * 0xc;
    iVar3 = iVar4 + *(int *)(DAT_80112dc4 + 0x16c);
    sVar1 = *(short *)(iVar3 + 10);
    if (sVar1 == 1) {
      return;
    }
    if (1 < sVar1) {
      if (sVar1 != 2) {
        return;
      }
      *(short *)(iVar3 + 4) = *(short *)(iVar3 + 4) + *(short *)(iVar3 + 8);
      iVar4 = iVar4 + *(int *)(iVar2 + 0x16c);
      *(short *)(iVar4 + 8) = *(short *)(iVar4 + 8) + 1;
      return;
    }
    if (sVar1 != 0) {
      return;
    }
    *(short *)(iVar3 + 4) = *(short *)(iVar3 + 4) + *(short *)(iVar3 + 8);
    iVar4 = iVar4 + *(int *)(iVar2 + 0x16c);
LAB_800e0c78:
    if (*(short *)(iVar4 + 8) < 0) {
      *(short *)(iVar4 + 8) = *(short *)(iVar4 + 8) + 1;
    }
    iVar2 = param_1 * 0xc + *(int *)(DAT_80112dc4 + 0x16c);
    if (*(short *)(iVar2 + 8) == 0) {
      *(undefined2 *)(iVar2 + 10) = 1;
    }
    break;
  case 0xe:
    param_1 = param_1 * 0xc;
    iVar4 = param_1 + *(int *)(DAT_80112dc4 + 0x16c);
    sVar1 = *(short *)(iVar4 + 10);
    if (sVar1 == 1) {
      return;
    }
    if (sVar1 < 2) {
      if (sVar1 != 0) {
        return;
      }
      *(short *)(iVar4 + 6) = *(short *)(iVar4 + 6) + *(short *)(iVar4 + 8);
      param_1 = param_1 + *(int *)(iVar2 + 0x16c);
      sVar1 = *(short *)(param_1 + 8);
      if (*(short *)(param_1 + 8) < 1) {
        *(undefined2 *)(param_1 + 10) = 1;
        return;
      }
    }
    else {
      if (sVar1 != 2) {
        return;
      }
      *(short *)(iVar4 + 6) = *(short *)(iVar4 + 6) + *(short *)(iVar4 + 8);
      param_1 = param_1 + *(int *)(iVar2 + 0x16c);
      sVar1 = *(short *)(param_1 + 8);
      if (*(short *)(param_1 + 8) < -0x18) goto LAB_800e0dc0;
    }
    *(short *)(param_1 + 8) = sVar1 + -1;
    break;
  case 0xf:
    param_1 = param_1 * 0xc;
    iVar4 = param_1 + *(int *)(DAT_80112dc4 + 0x16c);
    sVar1 = *(short *)(iVar4 + 10);
    if (sVar1 != 1) {
      if (sVar1 < 2) {
        if (sVar1 != 0) {
          return;
        }
        iVar3 = *(int *)(DAT_80112dc4 + 0x1a4);
        if (iVar3 < 0x21) {
          *(short *)(iVar4 + 6) = *(short *)(iVar4 + 6) + *(short *)(iVar4 + 8);
          param_1 = param_1 + *(int *)(iVar2 + 0x16c);
          if (*(short *)(param_1 + 8) < 0) {
            *(short *)(param_1 + 8) = *(short *)(param_1 + 8) + 1;
          }
        }
        else if (iVar3 < 0x24) {
          *(short *)(iVar4 + 6) = *(short *)(iVar4 + 6) + -8;
        }
        else if (iVar3 < 0x26) {
          if (iVar3 == 0x24) {
            func_0x8002db4c(0x5c);
          }
          param_1 = param_1 + *(int *)(DAT_80112dc4 + 0x16c);
          *(short *)(param_1 + 6) = *(short *)(param_1 + 6) + 4;
        }
        else {
          *(undefined2 *)(iVar4 + 10) = 1;
        }
        iVar2 = *(int *)(DAT_80112dc4 + 0x1a4) + 1;
      }
      else {
        if (sVar1 != 2) {
          return;
        }
        *(short *)(iVar4 + 6) = *(short *)(iVar4 + 6) + *(short *)(iVar4 + 8);
        param_1 = param_1 + *(int *)(iVar2 + 0x16c);
        if (*(short *)(param_1 + 6) < 0x1e0) {
          *(short *)(param_1 + 8) = *(short *)(param_1 + 8) + 2;
        }
        else {
          *(undefined2 *)(param_1 + 10) = 3;
        }
        if (*(int *)(DAT_80112dc4 + 0x1a4) < 1) {
          return;
        }
        iVar2 = *(int *)(DAT_80112dc4 + 0x1a4) + -1;
      }
      *(int *)(DAT_80112dc4 + 0x1a4) = iVar2;
    }
  }
  return;
}



/* 800e0f88 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_menu_line_800e0f88(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4)

{
  int iVar1;
  uint *puVar2;
  int iVar3;
  
  puVar2 = *(uint **)(DAT_80112dc4 + 0x274);
  iVar3 = *(int *)(DAT_80112dc4 + 8);
  *(uint **)(DAT_80112dc4 + 0x274) = puVar2 + 4;
  *(undefined *)((int)puVar2 + 3) = 3;
                    /* Probable PsyQ macro: setLineF2() */
  *(undefined *)((int)puVar2 + 7) = 0x40;
  *(undefined *)(puVar2 + 1) = 0x60;
                    /* Possible PsyQ macro: setTile() */
  *(undefined *)((int)puVar2 + 5) = 0x60;
  *(undefined *)((int)puVar2 + 6) = 0x60;
  iVar1 = DAT_80112dc0;
  iVar3 = iVar3 + 0x20;
  *(undefined2 *)(puVar2 + 2) = param_1;
  *(undefined2 *)((int)puVar2 + 10) = param_2;
  *(undefined2 *)(puVar2 + 3) = param_3;
  *(undefined2 *)((int)puVar2 + 0xe) = param_4;
                    /* Probable PsyQ macro: addPrim(). */
  *puVar2 = *puVar2 & 0xff000000 |
            *(uint *)(*(short *)(*(int *)(iVar1 + 0x3c) + 0xe) * 4 + iVar3 + 4) & 0xffffff;
  iVar3 = *(short *)(*(int *)(iVar1 + 0x3c) + 0xe) * 4 + iVar3;
  *(uint *)(iVar3 + 4) = *(uint *)(iVar3 + 4) & 0xff000000 | (uint)puVar2 & 0xffffff;
  return;
}



/* 800e1040 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_menu_tile_800e1040(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,
                 char param_5)

{
  int iVar1;
  undefined uVar2;
  int iVar3;
  uint *puVar4;
  
  iVar3 = DAT_80112dc4;
  puVar4 = *(uint **)(DAT_80112dc4 + 0x274);
  *(uint **)(DAT_80112dc4 + 0x274) = puVar4 + 4;
  iVar3 = *(int *)(iVar3 + 8);
  *(undefined *)((int)puVar4 + 3) = 3;
                    /* Probable PsyQ macro: setTile() */
  *(undefined *)((int)puVar4 + 7) = 0x60;
  iVar3 = iVar3 + 0x20;
  uVar2 = 0x60;
  if (param_5 != '\0') {
    uVar2 = 0x62;
  }
  *(undefined *)((int)puVar4 + 7) = uVar2;
                    /* Probable PsyQ macro: setTile() */
  *(undefined *)(puVar4 + 1) = 0x60;
                    /* Possible PsyQ macro: setTile() */
  *(undefined *)((int)puVar4 + 5) = 0x60;
  *(undefined *)((int)puVar4 + 6) = 0x60;
  iVar1 = DAT_80112dc0;
  *(undefined2 *)(puVar4 + 2) = param_1;
  *(undefined2 *)((int)puVar4 + 10) = param_2;
  *(undefined2 *)(puVar4 + 3) = param_3;
  *(undefined2 *)((int)puVar4 + 0xe) = param_4;
                    /* Probable PsyQ macro: addPrim(). */
  *puVar4 = *puVar4 & 0xff000000 |
            *(uint *)(*(short *)(*(int *)(iVar1 + 0x3c) + 0xe) * 4 + iVar3 + 4) & 0xffffff;
  iVar3 = *(short *)(*(int *)(iVar1 + 0x3c) + 0xe) * 4 + iVar3;
  *(uint *)(iVar3 + 4) = *(uint *)(iVar3 + 4) & 0xff000000 | (uint)puVar4 & 0xffffff;
  return;
}



/* 800e1118 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_screen_draw_mode_800e1118(uint param_1)

{
  int iVar1;
  uint *puVar2;
  uint *puVar3;
  int iVar4;
  
  puVar3 = *(uint **)(DAT_80112dc0 + 4);
  iVar4 = *(int *)(DAT_80112dc4 + 8);
  *(uint **)(DAT_80112dc0 + 4) = puVar3 + 3;
  func_0x800ac7f8(puVar3,0,0,(param_1 & 3) << 5,0);
  iVar1 = DAT_80112dc0;
                    /* Probable PsyQ macro: addPrim(). */
  *puVar3 = *puVar3 & 0xff000000 |
            *(uint *)(*(short *)(*(int *)(DAT_80112dc0 + 0x3c) + 0xe) * 4 + iVar4) & 0xffffff;
  puVar2 = (uint *)(*(short *)(*(int *)(iVar1 + 0x3c) + 0xe) * 4 + iVar4);
  *puVar2 = *puVar2 & 0xff000000 | (uint)puVar3 & 0xffffff;
  return;
}



/* 800e11e4 */
/* listing expression. body: return; */


void overlay_2_empty_return_800e11e4(void)

{
  return;
}



/* 800e11ec */
/* listing expression. body: return; */


void overlay_2_empty_return_800e11ec(void)

{
  return;
}



/* 800e11f4 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_marker_select_800e11f4(undefined2 param_1,undefined2 param_2)

{
  short sVar1;
  undefined2 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = DAT_80112dc0;
  iVar4 = _DAT_800bce60;
  *(undefined2 *)(DAT_80112dc0 + 0x172) = param_1;
  *(undefined2 *)(iVar3 + 0x170) = param_2;
  iVar5 = *(short *)(iVar4 + 0x38c) * 4;
  sVar1 = *(short *)(&DAT_8010adac + iVar5);
  iVar4 = iVar3 + *(short *)(&DAT_8010adac + iVar5) * 4;
  uVar2 = *(undefined2 *)(&DAT_8010adae + iVar5);
  *(uint *)(iVar4 + 0xf0) =
       *(uint *)(iVar4 + 0xf0) | 1 << ((int)*(short *)(&DAT_8010adae + iVar5) & 0x1fU);
  *(short *)(iVar3 + 0x174) = sVar1;
  *(undefined2 *)(iVar3 + 0x176) = uVar2;
  return;
}



/* 800e1258 */
/* upstream candidate. Purpose unresolved */


int overlay_2_o2_marker_tick_800e1258(void)

{
  short sVar1;
  int iVar2;
  
  sVar1 = *(short *)(DAT_80112dc0 + 0x172);
  if ((sVar1 == 0) || (sVar1 == 2)) {
    iVar2 = 0;
  }
  else {
    if (sVar1 == 1) {
      if (*(short *)(DAT_80112dc0 + 0x170) < 0x78) {
        *(short *)(DAT_80112dc0 + 0x170) = *(short *)(DAT_80112dc0 + 0x170) + 1;
      }
      else {
        *(undefined2 *)(DAT_80112dc0 + 0x172) = 2;
        overlay_2_o2_hangar_effect2_begin_8010097c();
      }
    }
    if (*(short *)(DAT_80112dc0 + 0x172) == 3) {
      if (*(short *)(DAT_80112dc0 + 0x170) < 1) {
        *(undefined2 *)(DAT_80112dc0 + 0x172) = 0;
      }
      else {
        *(short *)(DAT_80112dc0 + 0x170) = *(short *)(DAT_80112dc0 + 0x170) + -1;
      }
    }
    iVar2 = 1;
    if (*(short *)(DAT_80112dc0 + 0x170) < 0x1f) {
      iVar2 = *(int *)(DAT_80112dc0 + 0x5c);
      *(undefined *)(iVar2 + 2) = 0;
    }
    else {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 2) = 1;
    }
  }
  return iVar2;
}



/* 800e1260 */
/* unresolved. Purpose unresolved */


int overlay_2_entry_800e1260(int param_1)

{
  short sVar1;
  int iVar2;
  
  sVar1 = *(short *)(param_1 + 0x172);
  if ((sVar1 == 0) || (sVar1 == 2)) {
    iVar2 = 0;
  }
  else {
    if (sVar1 == 1) {
      if (*(short *)(param_1 + 0x170) < 0x78) {
        *(short *)(param_1 + 0x170) = *(short *)(param_1 + 0x170) + 1;
      }
      else {
        *(undefined2 *)(param_1 + 0x172) = 2;
        overlay_2_o2_hangar_effect2_begin_8010097c();
      }
    }
    if (*(short *)(DAT_80112dc0 + 0x172) == 3) {
      if (*(short *)(DAT_80112dc0 + 0x170) < 1) {
        *(undefined2 *)(DAT_80112dc0 + 0x172) = 0;
      }
      else {
        *(short *)(DAT_80112dc0 + 0x170) = *(short *)(DAT_80112dc0 + 0x170) + -1;
      }
    }
    iVar2 = 1;
    if (*(short *)(DAT_80112dc0 + 0x170) < 0x1f) {
      iVar2 = *(int *)(DAT_80112dc0 + 0x5c);
      *(undefined *)(iVar2 + 2) = 0;
    }
    else {
      *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 2) = 1;
    }
  }
  return iVar2;
}



/* 800e1334 */
/* upstream candidate. loop */


bool overlay_2_o2_marker_spread_800e1334(void)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  uint *puVar11;
  uint *puVar12;
  uint *puVar13;
  
  bVar1 = false;
  if (*(short *)(DAT_80112dc0 + 0x172) == 1) {
    puVar11 = (uint *)(DAT_80112dc0 + 0x70);
    puVar12 = (uint *)(DAT_80112dc0 + 0xf0);
    uVar9 = 0;
    puVar13 = (uint *)(DAT_80112dc0 + 0x74);
    do {
      uVar3 = 0;
      uVar7 = 1;
      uVar6 = 0xffffffff;
      uVar4 = puVar13[-2];
      uVar8 = *puVar11;
      uVar5 = *puVar13;
      do {
        uVar2 = 1 << (uVar3 & 0x1f);
        if ((*puVar12 & uVar2) != 0) {
          if (0 < (int)uVar3) {
            uVar8 = uVar8 | 1 << (uVar6 & 0x1f);
          }
          if ((int)uVar3 < 0x1f) {
            uVar8 = uVar8 | 1 << (uVar7 & 0x1f);
          }
          if ((uVar9 & 1) == 0) {
            if ((int)uVar9 < 0x1f) {
              if (uVar3 == 0) {
                uVar5 = uVar5 | 3;
              }
              else if (uVar3 == 0x1f) {
                uVar5 = uVar5 | 0xc0000000;
              }
              else {
                uVar5 = uVar5 | 1 << (uVar6 & 0x1f) | uVar2 | 1 << (uVar7 & 0x1f);
              }
            }
            uVar2 = 1 << (uVar3 & 0x1f);
            if (0 < (int)uVar9) {
LAB_800e144c:
              uVar4 = uVar4 | uVar2;
            }
          }
          else {
            if ((int)uVar9 < 0x1f) {
              uVar5 = uVar5 | uVar2;
            }
            if (0 < (int)uVar9) {
              if (uVar3 == 0) {
                uVar4 = uVar4 | 3;
              }
              else {
                if (uVar3 != 0x1f) {
                  uVar2 = 1 << (uVar6 & 0x1f) | uVar2 | 1 << (uVar7 & 0x1f);
                  goto LAB_800e144c;
                }
                uVar4 = uVar4 | 0xc0000000;
              }
            }
          }
        }
        uVar7 = uVar7 + 1;
        uVar3 = uVar3 + 1;
        uVar6 = uVar6 + 1;
      } while ((int)uVar3 < 0x20);
      uVar9 = uVar9 + 1;
      puVar13[-2] = uVar4;
      *puVar11 = uVar8;
      *puVar13 = uVar5;
      puVar13 = puVar13 + 1;
      puVar11 = puVar11 + 1;
      puVar12 = puVar12 + 1;
    } while ((int)uVar9 < 0x20);
    iVar10 = 0;
    puVar11 = (uint *)(DAT_80112dc0 + 0x70);
    puVar12 = (uint *)(DAT_80112dc0 + 0xf0);
    do {
      iVar10 = iVar10 + 1;
      *puVar12 = *puVar12 | *puVar11;
      *puVar11 = 0;
      puVar11 = puVar11 + 1;
      bVar1 = iVar10 < 0x20;
      puVar12 = puVar12 + 1;
    } while (bVar1);
  }
  return bVar1;
}



/* 800e133c */
/* unresolved. loop */


bool overlay_2_entry_800e133c(int param_1)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  uint *puVar11;
  uint *puVar12;
  uint *puVar13;
  
  bVar1 = false;
  if (*(short *)(param_1 + 0x172) == 1) {
    puVar11 = (uint *)(param_1 + 0x70);
    puVar12 = (uint *)(param_1 + 0xf0);
    uVar9 = 0;
    puVar13 = (uint *)(param_1 + 0x74);
    do {
      uVar3 = 0;
      uVar7 = 1;
      uVar6 = 0xffffffff;
      uVar4 = puVar13[-2];
      uVar8 = *puVar11;
      uVar5 = *puVar13;
      do {
        uVar2 = 1 << (uVar3 & 0x1f);
        if ((*puVar12 & uVar2) != 0) {
          if (0 < (int)uVar3) {
            uVar8 = uVar8 | 1 << (uVar6 & 0x1f);
          }
          if ((int)uVar3 < 0x1f) {
            uVar8 = uVar8 | 1 << (uVar7 & 0x1f);
          }
          if ((uVar9 & 1) == 0) {
            if ((int)uVar9 < 0x1f) {
              if (uVar3 == 0) {
                uVar5 = uVar5 | 3;
              }
              else if (uVar3 == 0x1f) {
                uVar5 = uVar5 | 0xc0000000;
              }
              else {
                uVar5 = uVar5 | 1 << (uVar6 & 0x1f) | uVar2 | 1 << (uVar7 & 0x1f);
              }
            }
            uVar2 = 1 << (uVar3 & 0x1f);
            if (0 < (int)uVar9) {
LAB_800e144c:
              uVar4 = uVar4 | uVar2;
            }
          }
          else {
            if ((int)uVar9 < 0x1f) {
              uVar5 = uVar5 | uVar2;
            }
            if (0 < (int)uVar9) {
              if (uVar3 == 0) {
                uVar4 = uVar4 | 3;
              }
              else {
                if (uVar3 != 0x1f) {
                  uVar2 = 1 << (uVar6 & 0x1f) | uVar2 | 1 << (uVar7 & 0x1f);
                  goto LAB_800e144c;
                }
                uVar4 = uVar4 | 0xc0000000;
              }
            }
          }
        }
        uVar7 = uVar7 + 1;
        uVar3 = uVar3 + 1;
        uVar6 = uVar6 + 1;
      } while ((int)uVar3 < 0x20);
      uVar9 = uVar9 + 1;
      puVar13[-2] = uVar4;
      *puVar11 = uVar8;
      *puVar13 = uVar5;
      puVar13 = puVar13 + 1;
      puVar11 = puVar11 + 1;
      puVar12 = puVar12 + 1;
    } while ((int)uVar9 < 0x20);
    iVar10 = 0;
    puVar11 = (uint *)(DAT_80112dc0 + 0x70);
    puVar12 = (uint *)(DAT_80112dc0 + 0xf0);
    do {
      iVar10 = iVar10 + 1;
      *puVar12 = *puVar12 | *puVar11;
      *puVar11 = 0;
      puVar11 = puVar11 + 1;
      bVar1 = iVar10 < 0x20;
      puVar12 = puVar12 + 1;
    } while (bVar1);
  }
  return bVar1;
}



/* 800e14d0 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_marker_map_draw_800e14d0(void)

{
  short sVar1;
  short sVar2;
  undefined uVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  uint *puVar7;
  uint uVar8;
  char *pcVar9;
  uint *puVar10;
  uint uVar11;
  short sVar12;
  short sVar13;
  int iVar14;
  uint uVar15;
  int iVar16;
  uint uVar17;
  uint *puVar18;
  
  iVar5 = DAT_80112dc0;
  iVar6 = _DAT_800bce60;
  puVar10 = (uint *)(DAT_80112dc0 + *(int *)(_DAT_800bce60 + 4) * 0x28 + 0x56c8);
  *(short *)(puVar10 + 2) = *(short *)(DAT_80112dc0 + 0x174) * 5 + 0x96;
  *(short *)((int)puVar10 + 10) =
       *(short *)(iVar5 + 0x176) * 10 + (short)((*(short *)(iVar5 + 0x174) + 1) % 2) * 5 + 0xbe;
  *(short *)(puVar10 + 4) = *(short *)(iVar5 + 0x174) * 5 + 0xa2;
  *(short *)((int)puVar10 + 0x12) =
       *(short *)(iVar5 + 0x176) * 10 + (short)((*(short *)(iVar5 + 0x174) + 1) % 2) * 5 + 0xbe;
  *(short *)(puVar10 + 6) = *(short *)(iVar5 + 0x174) * 5 + 0x96;
  *(short *)((int)puVar10 + 0x1a) =
       (short)((*(short *)(iVar5 + 0x174) + 1) % 2) * 5 + *(short *)(iVar5 + 0x176) * 10 + 0xd2;
  *(short *)(puVar10 + 8) = *(short *)(iVar5 + 0x174) * 5 + 0xa2;
  *(short *)((int)puVar10 + 0x22) =
       (short)((*(short *)(iVar5 + 0x174) + 1) % 2) * 5 + *(short *)(iVar5 + 0x176) * 10 + 0xd2;
  iVar5 = *(int *)(iVar6 + 0x20);
  iVar6 = iVar5;
  if (iVar5 < 0) {
    iVar6 = iVar5 + 0x7f;
  }
  iVar6 = 0x40 - (iVar5 + (iVar6 >> 7) * -0x80);
  if (iVar6 < 0) {
    iVar6 = -iVar6;
  }
  iVar14 = 0;
  sVar13 = 0x9e;
  uVar3 = (undefined)(iVar6 << 1);
  *(undefined *)(puVar10 + 1) = uVar3;
  *(undefined *)((int)puVar10 + 5) = uVar3;
  *(undefined *)((int)puVar10 + 6) = uVar3;
  iVar5 = DAT_80112dc4;
  iVar6 = DAT_80112dc0;
  sVar12 = 0x96;
                    /* Probable PsyQ macro: addPrim(). */
  *puVar10 = *puVar10 & 0xff000000 |
             *(uint *)(*(short *)(*(int *)(DAT_80112dc0 + 0x3c) + 0xe) * 4 +
                      *(int *)(DAT_80112dc4 + 8)) & 0xffffff;
  iVar16 = 0;
  puVar7 = (uint *)(*(short *)(*(int *)(iVar6 + 0x3c) + 0xe) * 4 + *(int *)(iVar5 + 8));
  *puVar7 = *puVar7 & 0xff000000 | (uint)puVar10 & 0xffffff;
  puVar18 = &DAT_8010ad2c;
  sVar1 = *(short *)(iVar6 + 0x170);
  puVar10 = (uint *)(iVar6 + *(int *)(_DAT_800bce60 + 4) * 0x2aa8 + 0x178);
  puVar7 = (uint *)(*(int *)(iVar5 + 8) + *(short *)(*(int *)(iVar6 + 0x3c) + 0xe) * 4);
  do {
    uVar11 = 0;
    iVar6 = ((iVar14 + 1) % 2) * 5 + 0xbe;
    pcVar9 = (char *)((int)puVar10 + 6);
    uVar17 = *puVar18;
    uVar15 = *(uint *)(DAT_80112dc0 + iVar16 + 0xf0);
    do {
      uVar8 = 1 << (uVar11 & 0x1f);
      if (((uVar17 & uVar8) != 0) && (sVar2 = (short)iVar6, (uVar15 & uVar8) != 0)) {
        *(short *)(pcVar9 + 0x14) = sVar2 + 0xc;
        *(short *)(pcVar9 + 0x1c) = sVar2 + 0xc;
        *(short *)(pcVar9 + 2) = sVar12;
        *(short *)(pcVar9 + 4) = sVar2;
        *(short *)(pcVar9 + 10) = sVar13;
        *(short *)(pcVar9 + 0xc) = sVar2;
        *(short *)(pcVar9 + 0x12) = sVar12;
        *(short *)(pcVar9 + 0x1a) = sVar13;
        if (0x1e < sVar1) {
          cVar4 = -0x80 - (char)(((sVar1 + -0x1e) * 0x80) / 0x5a);
          pcVar9[-2] = cVar4;
          pcVar9[-1] = cVar4;
          *pcVar9 = cVar4;
        }
        pcVar9 = pcVar9 + 0x28;
                    /* Probable PsyQ macro: addPrim(). */
        uVar8 = (uint)puVar10 & 0xffffff;
        *puVar10 = *puVar10 & 0xff000000 | *puVar7 & 0xffffff;
        puVar10 = puVar10 + 10;
        *puVar7 = *puVar7 & 0xff000000 | uVar8;
      }
      uVar11 = uVar11 + 1;
      iVar6 = iVar6 + 10;
    } while ((int)uVar11 < 0x20);
    sVar13 = sVar13 + 5;
    sVar12 = sVar12 + 5;
    iVar16 = iVar16 + 4;
    iVar14 = iVar14 + 1;
    puVar18 = puVar18 + 1;
  } while (iVar14 < 0x20);
  return;
}



/* 800e18b8 */
/* upstream candidate. loop */


void overlay_2_o2_marker_grid_draw_800e18b8(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar2 = overlay_2_o2_fade_value_800deea8(2);
  iVar3 = overlay_2_o2_fade_state_800dee84(2);
  if (iVar3 != 1) {
    if (iVar3 < 2) {
      return;
    }
    if (iVar3 == 2) {
      iVar2 = 0;
      iVar3 = 0x1020000;
      do {
        overlay_2_o2_menu_tile_800e1040(0xa8,iVar3 >> 0x10,0x8c,2,0);
        iVar3 = iVar3 + 0x90000;
        iVar2 = iVar2 + 1;
      } while (iVar2 < 0x11);
      overlay_2_o2_menu_tile_800e1040(0xe8,0xa0,0x4b,2,0);
      iVar3 = 0;
      iVar5 = 0xe80000;
      iVar2 = 0xe8;
      do {
        overlay_2_o2_menu_line_800e0f88(iVar2,0xa0,iVar2,0x192);
        iVar5 = iVar5 + 0x50000;
        iVar3 = iVar3 + 1;
        iVar2 = iVar5 >> 0x10;
      } while (iVar3 < 0x10);
      iVar2 = 0x192;
      goto LAB_800e1b28;
    }
    if (iVar3 != 3) {
      return;
    }
  }
  iVar3 = 0;
  iVar5 = 0x1020000;
  bVar1 = iVar2 < 0;
  do {
    if (bVar1) break;
    iVar4 = (iVar2 - iVar3) * 7;
    if (0x8c < iVar4) {
      iVar4 = 0x8c;
    }
    overlay_2_o2_menu_tile_800e1040(0xa8,iVar5 >> 0x10,(int)(short)iVar4,2,0);
    iVar5 = iVar5 + 0x90000;
    iVar3 = iVar3 + 1;
    bVar1 = iVar2 < iVar3;
  } while (iVar3 < 0x11);
  iVar3 = (iVar2 * 0x4b) / 0x11;
  if (0x4b < iVar3) {
    iVar3 = 0x4b;
  }
  overlay_2_o2_menu_tile_800e1040(0xe8,0xa0,(int)(short)iVar3,2,0);
  iVar3 = 0;
  iVar5 = 0xe80000;
  bVar1 = iVar2 < 0;
  do {
    if (bVar1) break;
    iVar4 = ((iVar2 - iVar3) * 0xf2) / 0x14;
    if (0xf2 < iVar4) {
      iVar4 = 0xf2;
    }
    overlay_2_o2_menu_line_800e0f88(iVar5 >> 0x10,0xa0,iVar5 >> 0x10,(iVar4 + 0xa0) * 0x10000 >> 0x10);
    iVar5 = iVar5 + 0x50000;
    iVar3 = iVar3 + 1;
    bVar1 = iVar2 < iVar3;
  } while (iVar3 < 0x10);
  iVar2 = (iVar2 * 0x90) / 0x11;
  if (0x90 < iVar2) {
    iVar2 = 0x90;
  }
  iVar2 = (iVar2 + 0x102) * 0x10000 >> 0x10;
LAB_800e1b28:
  overlay_2_o2_menu_line_800e0f88(0xa8,0x102,0xa8,iVar2);
  return;
}



/* 800e1b48 */
/* upstream candidate. loop */


void overlay_2_o2_markers_800e1b48(void)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint *puVar8;
  uint *puVar9;
  int iVar10;
  int iVar11;
  uint uVar12;
  
  uVar12 = 0;
  iVar11 = 0;
  iVar5 = *(int *)(DAT_80112dc4 + 8);
  do {
    iVar7 = DAT_80112dc4 + iVar11;
    if (uVar12 == *(byte *)(DAT_80112dc4 + 0x7e)) {
      if (*(ushort *)(iVar7 + 0x19c) < 0x80) {
        *(ushort *)(iVar7 + 0x19c) = *(ushort *)(iVar7 + 0x19c) + 1;
      }
    }
    else {
      if (0 < *(short *)(iVar7 + 0x19c)) {
        *(short *)(iVar7 + 0x19c) = *(short *)(iVar7 + 0x19c) + -1;
      }
      iVar7 = DAT_80112dc4 + iVar11;
      if (*(short *)(iVar7 + 0x19c) == 5) {
        *(short *)(iVar7 + 0x194) = *(short *)(iVar7 + 0x194) + -0x20;
      }
      if (*(short *)(DAT_80112dc4 + iVar11 + 0x19c) < 5) {
        *(undefined2 *)(DAT_80112dc4 + iVar11 + 0x19c) = 0;
      }
    }
    iVar7 = DAT_80112dc0;
    iVar6 = DAT_80112dc4 + iVar11;
    *(short *)(iVar6 + 0x194) = *(short *)(iVar6 + 0x194) + *(short *)(iVar6 + 0x19c);
    puVar9 = *(uint **)(iVar7 + 4);
    *(uint **)(iVar7 + 4) = puVar9 + 6;
    *(undefined *)((int)puVar9 + 3) = 5;
                    /* Probable PsyQ macro: setPolyF4() */
    *(undefined *)((int)puVar9 + 7) = 0x28;
    *(undefined *)(puVar9 + 1) = 0;
    *(undefined *)((int)puVar9 + 5) = 0;
    *(undefined *)((int)puVar9 + 6) = 0;
    iVar6 = (int)*(short *)(DAT_80112dc4 + iVar11 + 0x194);
    iVar7 = DAT_80112dc4 + uVar12 * 4;
    sVar1 = *(short *)(iVar7 + 0x184);
    sVar2 = *(short *)(iVar7 + 0x186);
    iVar10 = iVar6 + -0x80;
    sVar3 = *(short *)(*(int *)(DAT_80112dc4 + 0x16c) + 0x10);
    sVar4 = *(short *)(*(int *)(DAT_80112dc4 + 0x16c) + 0x12);
    iVar7 = func_0x800a61c8(iVar10);
    iVar7 = iVar7 * 0x16;
    if (iVar7 < 0) {
      iVar7 = iVar7 + 0xfff;
    }
    *(short *)(puVar9 + 2) = (short)(iVar7 >> 0xc) + sVar1 + sVar3;
    iVar7 = func_0x800a60f8(iVar10);
    iVar7 = iVar7 * 0x28;
    if (iVar7 < 0) {
      iVar7 = iVar7 + 0xfff;
    }
    *(short *)((int)puVar9 + 10) = (short)(iVar7 >> 0xc) + sVar2 + sVar4;
    iVar6 = iVar6 + 0x80;
    iVar7 = func_0x800a61c8(iVar6);
    iVar7 = iVar7 * 0x16;
    if (iVar7 < 0) {
      iVar7 = iVar7 + 0xfff;
    }
    *(short *)(puVar9 + 3) = (short)(iVar7 >> 0xc) + sVar1 + sVar3;
    iVar7 = func_0x800a60f8(iVar6);
    iVar7 = iVar7 * 0x28;
    if (iVar7 < 0) {
      iVar7 = iVar7 + 0xfff;
    }
    *(short *)((int)puVar9 + 0xe) = (short)(iVar7 >> 0xc) + sVar2 + sVar4;
    iVar7 = func_0x800a61c8(iVar10);
    iVar7 = iVar7 * 0x12;
    if (iVar7 < 0) {
      iVar7 = iVar7 + 0xfff;
    }
    *(short *)(puVar9 + 4) = (short)(iVar7 >> 0xc) + sVar1 + sVar3;
    iVar7 = func_0x800a60f8(iVar10);
    iVar7 = iVar7 * 0x1d;
    if (iVar7 < 0) {
      iVar7 = iVar7 + 0xfff;
    }
    *(short *)((int)puVar9 + 0x12) = (short)(iVar7 >> 0xc) + sVar2 + sVar4;
    iVar7 = func_0x800a61c8(iVar6);
    iVar7 = iVar7 * 0x12;
    if (iVar7 < 0) {
      iVar7 = iVar7 + 0xfff;
    }
    *(short *)(puVar9 + 5) = (short)(iVar7 >> 0xc) + sVar1 + sVar3;
    iVar7 = func_0x800a60f8(iVar6);
    iVar6 = DAT_80112dc0;
    iVar7 = iVar7 * 0x1d;
    if (iVar7 < 0) {
      iVar7 = iVar7 + 0xfff;
    }
    *(short *)((int)puVar9 + 0x16) = (short)(iVar7 >> 0xc) + sVar2 + sVar4;
    *puVar9 = *puVar9 & 0xff000000 |
              *(uint *)(*(short *)(*(int *)(iVar6 + 0x3c) + 0xe) * 4 + iVar5) & 0xffffff;
    iVar11 = iVar11 + 2;
    puVar8 = (uint *)(*(short *)(*(int *)(iVar6 + 0x3c) + 0xe) * 4 + iVar5);
    uVar12 = uVar12 + 1;
    *puVar8 = *puVar8 & 0xff000000 | (uint)puVar9 & 0xffffff;
  } while ((int)uVar12 < 4);
  return;
}



/* 800e1f04 */
/* listing expression. body: return; */


/* Possible VM_VIB.OBJ/SeVibOn */

void overlay_2_empty_return_800e1f04(void)

{
  return;
}



/* 800e1f0c */
/* listing expression. body: return; */


/* Possible VM_VIB.OBJ/SetVib
   Possible VM_VIB.OBJ/SeVibOn */

void overlay_2_empty_return_800e1f0c(void)

{
  return;
}



/* 800e1f14 */
/* listing expression. body: return; */


/* Possible VM_VIB.OBJ/SsUtVibrateOn
   Possible VM_VIB.OBJ/SetVib
   Possible VM_VIB.OBJ/SeVibOn */

void overlay_2_empty_return_800e1f14(void)

{
  return;
}



/* 800e1f1c */
/* listing expression. body: return; */


/* Possible VM_VIB.OBJ/SsUtVibrateOff
   Possible VM_VIB.OBJ/SsUtVibrateOn
   Possible VM_VIB.OBJ/SetVib
   Possible VM_VIB.OBJ/SeVibOn */

void overlay_2_empty_return_800e1f1c(void)

{
  return;
}



/* 800e1f24 */
/* listing expression. body: return; */


/* Possible VM_VIB.OBJ/SsUtVibrateOff
   Possible VM_VIB.OBJ/SsUtVibrateOn
   Possible VM_VIB.OBJ/SetVib
   Possible VM_VIB.OBJ/SeVibOn */

void overlay_2_empty_return_800e1f24(void)

{
  return;
}



/* 800e1f2c */
/* listing expression. body: return; */


/* Possible VM_VIB.OBJ/SsUtVibrateOff
   Possible VM_VIB.OBJ/SsUtVibrateOn
   Possible VM_VIB.OBJ/SetVib
   Possible VM_VIB.OBJ/SeVibOn */

void overlay_2_empty_return_800e1f2c(void)

{
  return;
}



/* 800e1f34 */
/* listing expression. body: return; */


/* Possible VM_VIB.OBJ/SsUtVibrateOff
   Possible VM_VIB.OBJ/SsUtVibrateOn
   Possible VM_VIB.OBJ/SetVib
   Possible VM_VIB.OBJ/SeVibOn */

void overlay_2_empty_return_800e1f34(void)

{
  return;
}



/* 800e1f3c */
/* listing expression. body: return; */


/* Possible VM_VIB.OBJ/SsUtVibrateOff
   Possible VM_VIB.OBJ/SsUtVibrateOn
   Possible VM_VIB.OBJ/SetVib
   Possible VM_VIB.OBJ/SeVibOn */

void overlay_2_empty_return_800e1f3c(void)

{
  return;
}



/* 800e1f44 */
/* listing expression. body: return; */


/* Possible VM_VIB.OBJ/SsUtVibrateOff
   Possible VM_VIB.OBJ/SsUtVibrateOn
   Possible VM_VIB.OBJ/SetVib
   Possible VM_VIB.OBJ/SeVibOn */

void overlay_2_empty_return_800e1f44(void)

{
  return;
}



/* 800e1f4c */
/* listing expression. body: return; */


/* Possible VM_VIB.OBJ/SsUtVibrateOff
   Possible VM_VIB.OBJ/SsUtVibrateOn
   Possible VM_VIB.OBJ/SetVib
   Possible VM_VIB.OBJ/SeVibOn */

void overlay_2_empty_return_800e1f4c(void)

{
  return;
}



/* 800e1f54 */
/* listing expression. body: return; */


/* Possible VM_VIB.OBJ/SsUtVibrateOff
   Possible VM_VIB.OBJ/SsUtVibrateOn
   Possible VM_VIB.OBJ/SetVib
   Possible VM_VIB.OBJ/SeVibOn */

void overlay_2_empty_return_800e1f54(void)

{
  return;
}



/* 800e1f5c */
/* listing expression. body: return; */


/* Possible VM_VIB.OBJ/SsUtVibrateOff
   Possible VM_VIB.OBJ/SsUtVibrateOn
   Possible VM_VIB.OBJ/SetVib
   Possible VM_VIB.OBJ/SeVibOn */

void overlay_2_empty_return_800e1f5c(void)

{
  return;
}



/* 800e1f64 */
/* listing expression. body: return; */


/* Possible VM_VIB.OBJ/SsUtVibrateOff
   Possible VM_VIB.OBJ/SsUtVibrateOn
   Possible VM_VIB.OBJ/SetVib
   Possible VM_VIB.OBJ/SeVibOn */

void overlay_2_empty_return_800e1f64(void)

{
  return;
}



/* 800e1f6c */
/* listing expression. body: return; */


/* Possible VM_VIB.OBJ/SsUtVibrateOff
   Possible VM_VIB.OBJ/SsUtVibrateOn
   Possible VM_VIB.OBJ/SetVib
   Possible VM_VIB.OBJ/SeVibOn */

void overlay_2_empty_return_800e1f6c(void)

{
  return;
}



/* 800e1f74 */
/* listing expression. body: return; */


/* Possible VM_VIB.OBJ/SsUtVibrateOff
   Possible VM_VIB.OBJ/SsUtVibrateOn
   Possible VM_VIB.OBJ/SetVib
   Possible VM_VIB.OBJ/SeVibOn */

void overlay_2_empty_return_800e1f74(void)

{
  return;
}



/* 800e1f7c */
/* listing expression. body: return; */


/* Possible VM_VIB.OBJ/SsUtVibrateOff
   Possible VM_VIB.OBJ/SsUtVibrateOn
   Possible VM_VIB.OBJ/SetVib */

void overlay_2_empty_return_800e1f7c(void)

{
  return;
}



/* 800e1f84 */
/* listing expression. body: return; */


/* Possible VM_VIB.OBJ/SsUtVibrateOff
   Possible VM_VIB.OBJ/SsUtVibrateOn */

void overlay_2_empty_return_800e1f84(void)

{
  return;
}



/* 800e1f8c */
/* listing expression. body: return; */


/* Possible VM_VIB.OBJ/SsUtVibrateOff */

void overlay_2_empty_return_800e1f8c(void)

{
  return;
}



/* 800e1f94 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_pilot_selection_text_800e1f94(undefined param_1,undefined param_2)

{
  undefined4 uVar1;
  int iVar2;
  char *pcVar3;
  
  overlay_2_o2_text_font_800f35b8(4);
  overlay_2_o2_text_semi_800f33f8(2);
  overlay_2_o2_text_fold_800f34c8(1,10,0x14);
  uVar1 = overlay_2_o2_fade_value_800deea8(0xf);
  overlay_2_o2_text_frame_mode_800f34b0(uVar1);
  overlay_2_o2_text_rgb_800f33d0(0x80,0x80,0x80);
  overlay_2_o2_text_font_800f35b8(3);
  iVar2 = overlay_2_o2_pilot_progress_bit_800e42ac(param_1,param_2);
  if (iVar2 == 0) {
    overlay_2_o2_text_at_800f33a8(0x8c,0x141);
    pcVar3 = s_no_data_800cc934;
  }
  else {
    overlay_2_o2_text_at_800f33a8(0x60,0x11c);
    uVar1 = overlay_2_o2_pilot_record_label_800e44e0(param_2);
    overlay_2_o2_text_printf_800f4ae0(uVar1);
    overlay_2_o2_text_at_800f33a8(0x60,0x135);
    overlay_2_o2_text_printf_800f4ae0(s_level_800cc914);
    overlay_2_o2_text_at_800f33a8(0x8e,0x135);
    uVar1 = overlay_2_o2_pilot_record_name_800e435c(param_2);
    overlay_2_o2_text_printf_800f4ae0(uVar1);
    overlay_2_o2_text_at_800f33a8(0x60,0x145);
    overlay_2_o2_text_printf_800f4ae0(&DAT_800cc91c);
    overlay_2_o2_text_at_800f33a8(0x8e,0x145);
    uVar1 = overlay_2_o2_pilot_time_text_800e43b4(param_2);
    overlay_2_o2_text_printf_800f4ae0(uVar1);
    overlay_2_o2_text_at_800f33a8(0x60,0x155);
    overlay_2_o2_text_printf_800f4ae0(&DAT_800cc924);
    overlay_2_o2_text_at_800f33a8(0x8e,0x155);
    uVar1 = overlay_2_o2_pilot_record_category_800e4518(param_2);
    overlay_2_o2_text_printf_800f4ae0(uVar1);
    overlay_2_o2_text_at_800f33a8(0x60,0x165);
    overlay_2_o2_text_printf_800f4ae0(s_control_800cc92c);
    overlay_2_o2_text_at_800f33a8(0x8e,0x165);
    pcVar3 = (char *)overlay_2_o2_pilot_ending_label_800e45ac(param_2);
  }
  overlay_2_o2_text_printf_800f4ae0(pcVar3);
  return;
}



/* 800e2124 */
/* upstream candidate. loop */


void overlay_2_o2_marker_scan_draw_800e2124(void)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  overlay_2_o2_screen_draw_mode_800e1118(0);
  overlay_2_o2_menu_tile_800e1040((int)((*(ushort *)(*(int *)(DAT_80112dc4 + 0x16c) + 0x10) + 0xe) * 0x10000) >> 0x10,
               (int)((*(int *)(DAT_80112dc0 + 0x60) % 0x9c +
                     *(ushort *)(*(int *)(DAT_80112dc4 + 0x16c) + 0x12) + 0xfc) * 0x10000) >> 0x10,
               0x80,4,1);
  overlay_2_o2_screen_draw_mode_800e1118(3);
  iVar5 = 0;
  *(int *)(DAT_80112dc0 + 0x60) = *(int *)(DAT_80112dc0 + 0x60) + 1;
  do {
    iVar2 = func_0x800add48();
    iVar4 = iVar2;
    if (iVar2 < 0) {
      iVar4 = iVar2 + 0x7f;
    }
    uVar1 = *(ushort *)(*(int *)(DAT_80112dc4 + 0x16c) + 0x10);
    iVar3 = func_0x800add48();
    iVar5 = iVar5 + 1;
    overlay_2_o2_menu_tile_800e1040((int)(((uint)uVar1 + iVar2 + (iVar4 >> 7) * -0x80 + 0xe) * 0x10000) >> 0x10,
                 (int)(((uint)*(ushort *)(*(int *)(DAT_80112dc4 + 0x16c) + 0x12) + iVar3 % 0x9c +
                       0xfc) * 0x10000) >> 0x10,1,2,1);
  } while (iVar5 < 0x14);
  overlay_2_o2_screen_draw_mode_800e1118(2);
  overlay_2_o2_marker_spread_800e1334();
  overlay_2_o2_marker_map_draw_800e14d0();
  overlay_2_o2_marker_tick_800e1258();
  return;
}



/* 800e22e4 */
/* upstream candidate. loop */


void overlay_2_o2_screen_800e22e4(int param_1,int param_2)

{
  int *piVar1;
  undefined4 uVar2;
  
  uVar2 = *(undefined4 *)(DAT_80112dc4 + 8);
  piVar1 = *(int **)(param_1 * 4 + *(int *)(DAT_80112dc4 + param_2 * 4 + 0x160));
  if (param_2 == 0) {
    overlay_2_o2_entry_motion_800e08d4(param_1);
  }
  if (*piVar1 != -1) {
    do {
      piVar1 = (int *)(*(code *)(&PTR_FUN_8010aec4)[*piVar1])
                                (piVar1 + 1,uVar2,
                                 *(int *)(DAT_80112dc4 + param_2 * 4 + 0x16c) + param_1 * 0xc);
    } while (*piVar1 != -1);
  }
  (**(code **)((&PTR_PTR_FUN_8010b060)[param_2] + param_1 * 4))();
  return;
}



/* 800e23fc */
/* upstream candidate. loop */


void overlay_2_o2_screens_run_800e23fc(void)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    uVar1 = 0;
    do {
      if ((*(uint *)(DAT_80112dc4 + iVar2 * 4 + 0x178) & 1 << (uVar1 & 0x1f)) != 0) {
        overlay_2_o2_screen_800e22e4(uVar1,iVar2);
      }
      uVar1 = uVar1 + 1;
    } while ((int)uVar1 < 0x20);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 3);
  return;
}



/* 800e2494 */
/* upstream candidate. Purpose unresolved */


undefined4 overlay_2_o2_screens_frame_800e2494(uint *param_1)

{
  int iVar1;
  uint *puVar2;
  
  DAT_80112db4 = 0x1f800000;
  func_0x800a2098(1);
  *(uint **)(DAT_80112dc0 + 4) = param_1 + 3;
  func_0x800ac7f8(param_1,0,0,0,0);
  iVar1 = DAT_80112dc4;
                    /* Probable PsyQ macro: addPrim(). */
  *param_1 = *param_1 & 0xff000000 | **(uint **)(DAT_80112dc4 + 8) & 0xffffff;
  **(uint **)(iVar1 + 8) = **(uint **)(iVar1 + 8) & 0xff000000 | (uint)param_1 & 0xffffff;
  overlay_2_o2_screens_run_800e23fc();
  puVar2 = *(uint **)(DAT_80112dc0 + 4);
  *(uint **)(DAT_80112dc0 + 4) = puVar2 + 3;
  func_0x800ac7f8(puVar2,0,0,0,0);
  iVar1 = DAT_80112dc4;
                    /* Probable PsyQ macro: addPrim(). */
  *puVar2 = *puVar2 & 0xff000000 | **(uint **)(DAT_80112dc4 + 8) & 0xffffff;
  **(uint **)(iVar1 + 8) = **(uint **)(iVar1 + 8) & 0xff000000 | (uint)puVar2 & 0xffffff;
  overlay_2_o2_fades_800deecc();
  return *(undefined4 *)(DAT_80112dc0 + 4);
}



/* 800e25d4 */
/* upstream candidate. visible returns 1 */


undefined4 overlay_2_o2_cards_poll_begin_800e25d4(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_80112df0;
  *(undefined *)(DAT_80112df0 + 0x34c) = 1;
  iVar2 = DAT_80112df0;
  *(undefined4 *)(iVar1 + 0x28) = 1;
  *(undefined *)(iVar2 + 0x348) = 0;
  *(undefined *)(DAT_80112df0 + 0x34a) = 0;
  iVar1 = DAT_80112df0;
  *(undefined *)(DAT_80112df0 + 0x350) = 0;
  iVar2 = DAT_80112df0;
  *(undefined2 *)(iVar1 + 0x30) = 0;
  *(undefined *)(iVar2 + 0x34d) = 1;
  *(undefined *)(DAT_80112df0 + 0x349) = 0;
  *(undefined *)(DAT_80112df0 + 0x34b) = 0;
  iVar1 = DAT_80112df0;
  *(undefined *)(DAT_80112df0 + 0x351) = 0;
  iVar2 = DAT_80112df0;
  *(undefined2 *)(iVar1 + 0x32) = 0;
  *(undefined4 *)(iVar2 + 0x354) = 0;
  return 1;
}



/* 800e264c */
/* upstream candidate. Purpose unresolved */


bool overlay_2_o2_cards_poll_end_800e264c(void)

{
  char *pcVar1;
  int iVar2;
  
  iVar2 = DAT_80112df0;
  pcVar1 = (char *)(DAT_80112df0 + 0x34c);
  *(undefined4 *)(DAT_80112df0 + 0x28) = 0;
  if (*pcVar1 == '\0') {
    return *(char *)(iVar2 + 0x34d) == '\0';
  }
  return false;
}



/* 800e267c */
/* upstream candidate. visible returns 0, 6, 0xffffffff, 2, 1, 3 */


undefined4 overlay_2_o2_card_status_800e267c(int param_1)

{
  char cVar1;
  short sVar2;
  undefined4 uVar3;
  
  if (*(char *)(DAT_80112df0 + param_1 + 0x348) == '\0') {
    if (*(short *)(DAT_80112df0 + param_1 * 2 + 0x2c) != 2) {
      return 0;
    }
    return 6;
  }
  sVar2 = *(short *)(DAT_80112df0 + param_1 * 2 + 0x2c);
  if (sVar2 != 1) {
    if (sVar2 < 2) {
      if (sVar2 != 0) {
        return 0xffffffff;
      }
    }
    else {
      if (sVar2 == 2) {
        return 2;
      }
      if (sVar2 != 3) {
        return 0xffffffff;
      }
    }
    sVar2 = *(short *)(DAT_80112df0 + param_1 * 2 + 0x30);
    if (sVar2 != 1) {
      if (sVar2 < 2) {
        if (sVar2 != 0) {
          return 0xffffffff;
        }
        cVar1 = *(char *)(DAT_80112df0 + param_1 + 0x34a);
        uVar3 = 5;
        if ((cVar1 != '\x01') && (uVar3 = 4, cVar1 != '\0')) {
          return 1;
        }
      }
      else {
        if (sVar2 == 2) {
          return 2;
        }
        uVar3 = 0xffffffff;
        if (sVar2 == 3) {
          return 3;
        }
      }
      return uVar3;
    }
  }
  return 1;
}



/* 800e2794 */
/* upstream candidate. visible returns 0xffffffff */


undefined4 overlay_2_o2_card_event_software_800e2794(int param_1,undefined param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = func_0x800af358(*(undefined4 *)(DAT_80112df0 + 4));
  uVar2 = 0;
  if (iVar1 == 1) {
    param_1 = DAT_80112df0 + param_1;
  }
  else {
    iVar1 = func_0x800af358(*(undefined4 *)(DAT_80112df0 + 8));
    uVar2 = 1;
    if (iVar1 == 1) {
      param_1 = DAT_80112df0 + param_1;
    }
    else {
      iVar1 = func_0x800af358(*(undefined4 *)(DAT_80112df0 + 0xc));
      uVar2 = 2;
      if (iVar1 == 1) {
        param_1 = DAT_80112df0 + param_1;
      }
      else {
        iVar1 = func_0x800af358(*(undefined4 *)(DAT_80112df0 + 0x10));
        if (iVar1 != 1) {
          return 0xffffffff;
        }
        uVar2 = 3;
        param_1 = DAT_80112df0 + param_1;
      }
    }
  }
  *(undefined *)(param_1 + 0x34c) = param_2;
  return uVar2;
}



/* 800e2874 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_card_events_software_800e2874(void)

{
  func_0x800af358(*(undefined4 *)(DAT_80112df0 + 4));
  func_0x800af358(*(undefined4 *)(DAT_80112df0 + 8));
  func_0x800af358(*(undefined4 *)(DAT_80112df0 + 0xc));
  func_0x800af358(*(undefined4 *)(DAT_80112df0 + 0x10));
  return;
}



/* 800e28e0 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_card_events_hardware_800e28e0(void)

{
  func_0x800af358(*(undefined4 *)(DAT_80112df0 + 0x14));
  func_0x800af358(*(undefined4 *)(DAT_80112df0 + 0x18));
  func_0x800af358(*(undefined4 *)(DAT_80112df0 + 0x1c));
  func_0x800af358(*(undefined4 *)(DAT_80112df0 + 0x20));
  return;
}



/* 800e294c */
/* upstream candidate. visible returns 0xffffffff */


undefined4 overlay_2_o2_card_event_hardware_800e294c(int param_1,undefined param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = func_0x800af358(*(undefined4 *)(DAT_80112df0 + 0x14));
  uVar2 = 0;
  if (iVar1 == 1) {
    param_1 = DAT_80112df0 + param_1;
  }
  else {
    iVar1 = func_0x800af358(*(undefined4 *)(DAT_80112df0 + 0x18));
    uVar2 = 1;
    if (iVar1 == 1) {
      param_1 = DAT_80112df0 + param_1;
    }
    else {
      iVar1 = func_0x800af358(*(undefined4 *)(DAT_80112df0 + 0x1c));
      uVar2 = 2;
      if (iVar1 == 1) {
        param_1 = DAT_80112df0 + param_1;
      }
      else {
        iVar1 = func_0x800af358(*(undefined4 *)(DAT_80112df0 + 0x20));
        if (iVar1 != 1) {
          return 0xffffffff;
        }
        uVar2 = 3;
        param_1 = DAT_80112df0 + param_1;
      }
    }
  }
  *(undefined *)(param_1 + 0x34c) = param_2;
  return uVar2;
}



/* 800e2a2c */
/* upstream candidate. body: return *(undefined4 *)(_DAT_800bce60 + 0x20); */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_card_clock_800e2a2c(void)

{
  return *(undefined4 *)(_DAT_800bce60 + 0x20);
}



/* 800e2a44 */
/* upstream candidate. body: func_0x800adea8(_DAT_800bce60 + 0x948,*(int *)(DAT_80112df0 + 0x2f8) + 8); return; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_pilot_name_load_800e2a44(void)

{
  func_0x800adea8(_DAT_800bce60 + 0x948,*(int *)(DAT_80112df0 + 0x2f8) + 8);
  return;
}



/* 800e2a54 */
/* unresolved. body: int in_v0; func_0x800adea8(param_1 + 0x948,*(int *)(in_v0 + 0x2f8) + 8); return; */


void overlay_2_entry_800e2a54(int param_1)

{
  int in_v0;
  
  func_0x800adea8(param_1 + 0x948,*(int *)(in_v0 + 0x2f8) + 8);
  return;
}



/* 800e2a7c */
/* upstream candidate. body: func_0x800adea8(*(int *)(DAT_80112df0 + 0x2f8) + 8,_DAT_800bce60 + 0x948); return; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_pilot_name_store_800e2a7c(void)

{
  func_0x800adea8(*(int *)(DAT_80112df0 + 0x2f8) + 8,_DAT_800bce60 + 0x948);
  return;
}



/* 800e2a8c */
/* unresolved. body: int in_v0; func_0x800adea8(*(int *)(in_v0 + 0x2f8) + 8,param_2 + 0x948); return; */


void overlay_2_entry_800e2a8c(undefined4 param_1,int param_2)

{
  int in_v0;
  
  func_0x800adea8(*(int *)(in_v0 + 0x2f8) + 8,param_2 + 0x948);
  return;
}



/* 800e2ab4 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_pilot_snapshot_store_800e2ab4(void)

{
  undefined2 *puVar1;
  byte *pbVar2;
  byte bVar3;
  uint *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  int iVar18;
  uint in_t7;
  uint uVar19;
  uint unaff_s0;
  uint uVar20;
  uint in_t8;
  uint in_t9;
  
  iVar12 = _DAT_800bce60;
  iVar9 = 0;
  iVar15 = 0;
  iVar18 = 0x2c4;
  iVar16 = *(int *)(DAT_80112df0 + 0x2f8);
  iVar17 = _DAT_800bce60 + 0x95c;
  *(undefined4 *)(iVar16 + 4) = *(undefined4 *)(_DAT_800bce60 + 0x968);
  do {
    iVar6 = _DAT_800bce60;
    iVar14 = iVar16 + iVar18;
    iVar13 = 0xb;
    iVar8 = iVar15 + 0x16;
    iVar7 = 0;
    do {
      iVar5 = iVar6 + iVar8;
      iVar8 = iVar8 + 2;
      iVar13 = iVar13 + 1;
      *(undefined2 *)(iVar14 + iVar7) = *(undefined2 *)(iVar5 + 0x15c);
      iVar5 = _DAT_800bce60;
      iVar7 = iVar7 + 2;
    } while (iVar13 < 0x1f);
    iVar6 = _DAT_800bce60 + iVar15;
    uVar10 = iVar6 + 0x19fU & 3;
    uVar11 = iVar6 + 0x19cU & 3;
    uVar19 = (*(int *)((iVar6 + 0x19fU) - uVar10) << (3 - uVar10) * 8 |
             in_t7 & 0xffffffffU >> (uVar10 + 1) * 8) & -1 << (4 - uVar11) * 8 |
             *(uint *)((iVar6 + 0x19cU) - uVar11) >> uVar11 * 8;
    uVar10 = iVar6 + 0x1a3U & 3;
    uVar11 = iVar6 + 0x1a0U & 3;
    uVar20 = (*(int *)((iVar6 + 0x1a3U) - uVar10) << (3 - uVar10) * 8 |
             unaff_s0 & 0xffffffffU >> (uVar10 + 1) * 8) & -1 << (4 - uVar11) * 8 |
             *(uint *)((iVar6 + 0x1a0U) - uVar11) >> uVar11 * 8;
    uVar10 = iVar6 + 0x1a7U & 3;
    uVar11 = iVar6 + 0x1a4U & 3;
    in_t8 = (*(int *)((iVar6 + 0x1a7U) - uVar10) << (3 - uVar10) * 8 |
            in_t8 & 0xffffffffU >> (uVar10 + 1) * 8) & -1 << (4 - uVar11) * 8 |
            *(uint *)((iVar6 + 0x1a4U) - uVar11) >> uVar11 * 8;
    uVar10 = iVar6 + 0x1abU & 3;
    uVar11 = iVar6 + 0x1a8U & 3;
    in_t9 = (*(int *)((iVar6 + 0x1abU) - uVar10) << (3 - uVar10) * 8 |
            in_t9 & 0xffffffffU >> (uVar10 + 1) * 8) & -1 << (4 - uVar11) * 8 |
            *(uint *)((iVar6 + 0x1a8U) - uVar11) >> uVar11 * 8;
    uVar10 = iVar14 + 0x2bU & 3;
    puVar4 = (uint *)((iVar14 + 0x2bU) - uVar10);
    *puVar4 = *puVar4 & -1 << (uVar10 + 1) * 8 | uVar19 >> (3 - uVar10) * 8;
    uVar10 = iVar14 + 0x28U & 3;
    puVar4 = (uint *)((iVar14 + 0x28U) - uVar10);
    *puVar4 = *puVar4 & 0xffffffffU >> (4 - uVar10) * 8 | uVar19 << uVar10 * 8;
    uVar10 = iVar14 + 0x2fU & 3;
    puVar4 = (uint *)((iVar14 + 0x2fU) - uVar10);
    *puVar4 = *puVar4 & -1 << (uVar10 + 1) * 8 | uVar20 >> (3 - uVar10) * 8;
    uVar10 = iVar14 + 0x2cU & 3;
    puVar4 = (uint *)((iVar14 + 0x2cU) - uVar10);
    *puVar4 = *puVar4 & 0xffffffffU >> (4 - uVar10) * 8 | uVar20 << uVar10 * 8;
    uVar10 = iVar14 + 0x33U & 3;
    puVar4 = (uint *)((iVar14 + 0x33U) - uVar10);
    *puVar4 = *puVar4 & -1 << (uVar10 + 1) * 8 | in_t8 >> (3 - uVar10) * 8;
    uVar10 = iVar14 + 0x30U & 3;
    puVar4 = (uint *)((iVar14 + 0x30U) - uVar10);
    *puVar4 = *puVar4 & 0xffffffffU >> (4 - uVar10) * 8 | in_t8 << uVar10 * 8;
    uVar10 = iVar14 + 0x37U & 3;
    puVar4 = (uint *)((iVar14 + 0x37U) - uVar10);
    *puVar4 = *puVar4 & -1 << (uVar10 + 1) * 8 | in_t9 >> (3 - uVar10) * 8;
    uVar10 = iVar14 + 0x34U & 3;
    puVar4 = (uint *)((iVar14 + 0x34U) - uVar10);
    *puVar4 = *puVar4 & 0xffffffffU >> (4 - uVar10) * 8 | in_t9 << uVar10 * 8;
    uVar10 = iVar6 + 0x1afU & 3;
    uVar11 = iVar6 + 0x1acU & 3;
    in_t7 = (*(int *)((iVar6 + 0x1afU) - uVar10) << (3 - uVar10) * 8 |
            uVar19 & 0xffffffffU >> (uVar10 + 1) * 8) & -1 << (4 - uVar11) * 8 |
            *(uint *)((iVar6 + 0x1acU) - uVar11) >> uVar11 * 8;
    uVar10 = iVar6 + 0x1b3U & 3;
    uVar11 = iVar6 + 0x1b0U & 3;
    unaff_s0 = (*(int *)((iVar6 + 0x1b3U) - uVar10) << (3 - uVar10) * 8 |
               uVar20 & 0xffffffffU >> (uVar10 + 1) * 8) & -1 << (4 - uVar11) * 8 |
               *(uint *)((iVar6 + 0x1b0U) - uVar11) >> uVar11 * 8;
    uVar10 = iVar14 + 0x3bU & 3;
    puVar4 = (uint *)((iVar14 + 0x3bU) - uVar10);
    *puVar4 = *puVar4 & -1 << (uVar10 + 1) * 8 | in_t7 >> (3 - uVar10) * 8;
    uVar10 = iVar14 + 0x38U & 3;
    puVar4 = (uint *)((iVar14 + 0x38U) - uVar10);
    *puVar4 = *puVar4 & 0xffffffffU >> (4 - uVar10) * 8 | in_t7 << uVar10 * 8;
    uVar10 = iVar14 + 0x3fU & 3;
    puVar4 = (uint *)((iVar14 + 0x3fU) - uVar10);
    *puVar4 = *puVar4 & -1 << (uVar10 + 1) * 8 | unaff_s0 >> (3 - uVar10) * 8;
    uVar10 = iVar14 + 0x3cU & 3;
    puVar4 = (uint *)((iVar14 + 0x3cU) - uVar10);
    *puVar4 = *puVar4 & 0xffffffffU >> (4 - uVar10) * 8 | unaff_s0 << uVar10 * 8;
    *(undefined4 *)(iVar14 + 0x40) = *(undefined4 *)(iVar5 + iVar15 + 0x1b4);
    if ((*(uint *)(iVar5 + 0x120) & 4) == 0) {
      *(undefined *)(iVar16 + 0x464) = 1;
    }
    else {
      *(undefined *)(iVar16 + 0x464) = 0;
    }
    iVar15 = iVar15 + 0x5c;
    iVar9 = iVar9 + 1;
    iVar18 = iVar18 + 0x44;
  } while (iVar9 < 6);
  iVar15 = 0;
  iVar9 = iVar16;
  do {
    *(undefined *)(iVar9 + 0x1a) = 0;
    uVar10 = 0;
    do {
      iVar18 = iVar15 * 8 + uVar10;
      uVar11 = uVar10 & 0x1f;
      uVar10 = uVar10 + 1;
      *(byte *)(iVar9 + 0x1a) =
           *(byte *)(iVar9 + 0x1a) | (byte)((*(byte *)(iVar17 + iVar18 + 0x18) & 1) << uVar11);
    } while ((int)uVar10 < 8);
    iVar15 = iVar15 + 1;
    iVar9 = iVar9 + 1;
  } while (iVar15 < 8);
  iVar15 = 0;
  iVar9 = iVar16;
  do {
    *(undefined *)(iVar9 + 0x18) = 0;
    uVar10 = 0;
    do {
      iVar18 = iVar15 * 8 + uVar10;
      uVar11 = uVar10 & 0x1f;
      uVar10 = uVar10 + 1;
      *(byte *)(iVar9 + 0x18) =
           *(byte *)(iVar9 + 0x18) | (byte)((*(byte *)(iVar17 + iVar18 + 0x58) & 1) << uVar11);
    } while ((int)uVar10 < 8);
    iVar15 = iVar15 + 1;
    iVar9 = iVar9 + 1;
  } while (iVar15 < 2);
  iVar18 = 0;
  iVar9 = iVar16;
  iVar15 = iVar17;
  do {
    *(undefined2 *)(iVar9 + 0x22) = *(undefined2 *)(iVar15 + 0x68);
    *(undefined2 *)(iVar9 + 0x9a) = *(undefined2 *)(iVar15 + 0xe0);
    iVar18 = iVar18 + 1;
    *(undefined2 *)(iVar9 + 0x112) = *(undefined2 *)(iVar15 + 0x158);
    puVar1 = (undefined2 *)(iVar15 + 0x1d0);
    iVar15 = iVar15 + 2;
    *(undefined2 *)(iVar9 + 0x18a) = *puVar1;
    iVar9 = iVar9 + 2;
  } while (iVar18 < 0x3c);
  iVar15 = 0;
  iVar18 = 1;
  iVar9 = iVar17;
  do {
    iVar6 = iVar17 + iVar18;
    iVar18 = iVar18 + 2;
    iVar7 = iVar16 + iVar15;
    iVar15 = iVar15 + 1;
    *(byte *)(iVar7 + 0x202) =
         *(byte *)(iVar9 + 0x2c0) & 0xf | (byte)((*(byte *)(iVar6 + 0x2c0) & 0xf) << 4);
    *(byte *)(iVar7 + 0x220) =
         *(byte *)(iVar9 + 0x2fc) & 0xf | (byte)((*(byte *)(iVar6 + 0x2fc) & 0xf) << 4);
    *(byte *)(iVar7 + 0x23e) =
         *(byte *)(iVar9 + 0x338) & 0xf | (byte)((*(byte *)(iVar6 + 0x338) & 0xf) << 4);
    pbVar2 = (byte *)(iVar9 + 0x374);
    iVar9 = iVar9 + 2;
    *(byte *)(iVar7 + 0x25c) = *pbVar2 & 0xf | (byte)((*(byte *)(iVar6 + 0x374) & 0xf) << 4);
  } while (iVar15 < 0x1e);
  iVar15 = 0;
  iVar9 = iVar16;
  do {
    *(undefined *)(iVar9 + 0x27a) = 0;
    uVar10 = 0;
    do {
      uVar11 = uVar10 + 1;
      *(byte *)(iVar9 + 0x27a) =
           *(byte *)(iVar9 + 0x27a) |
           (byte)((*(byte *)(iVar17 + iVar15 * 4 + uVar10 + 0x3ec) & 3) << ((uVar10 & 0xf) << 1));
      uVar10 = uVar11;
    } while ((int)uVar11 < 4);
    iVar15 = iVar15 + 1;
    iVar9 = iVar9 + 1;
  } while (iVar15 < 0x14);
  iVar15 = 0;
  iVar9 = iVar16;
  do {
    *(undefined *)(iVar9 + 0x28e) = 0;
    uVar10 = 0;
    do {
      uVar11 = uVar10 + 1;
      *(byte *)(iVar9 + 0x28e) =
           *(byte *)(iVar9 + 0x28e) |
           (byte)((*(byte *)(iVar17 + iVar15 * 4 + uVar10 + 0x43c) & 3) << ((uVar10 & 0xf) << 1));
      iVar18 = _DAT_800bce48;
      uVar10 = uVar11;
    } while ((int)uVar11 < 4);
    iVar15 = iVar15 + 1;
    iVar9 = iVar9 + 1;
  } while (iVar15 < 0x2d);
  *(undefined2 *)(iVar16 + 0x460) = *(undefined2 *)(_DAT_800bce48 + 8);
  iVar9 = _DAT_800bce60;
  *(undefined2 *)(iVar16 + 0x462) = *(undefined2 *)(iVar18 + 0xc);
  *(undefined *)(iVar16 + 0x45d) = *(undefined *)(iVar9 + 0x398);
  *(undefined *)(iVar16 + 0x45e) = *(undefined *)(_DAT_800bce60 + 0x399);
  *(undefined *)(iVar16 + 0x45c) = *(undefined *)(_DAT_800bce60 + 0x39a);
  iVar9 = _DAT_800bce60;
  *(undefined2 *)(iVar16 + 0x2c0) = *(undefined2 *)(iVar12 + 0x1030);
  *(undefined2 *)(iVar16 + 0x2c2) = *(undefined2 *)(iVar12 + 0x1034);
  bVar3 = *(byte *)(iVar12 + 0x95d);
  *(undefined4 *)(iVar16 + 0x468) = 0;
  *(ushort *)(iVar16 + 0x14) = (ushort)bVar3;
  if ((*(byte *)(iVar9 + 0x39c) & 1) != 0) {
    *(undefined4 *)(iVar16 + 0x468) = 1;
  }
  if ((*(uint *)(_DAT_800bce60 + 0x120) & 1) != 0) {
    *(uint *)(iVar16 + 0x468) = *(uint *)(iVar16 + 0x468) | 2;
  }
  if ((*(uint *)(_DAT_800bce60 + 0x120) & 2) != 0) {
    *(uint *)(iVar16 + 0x468) = *(uint *)(iVar16 + 0x468) | 4;
  }
  iVar12 = 0x10;
  if (*(char *)(_DAT_800bce60 + 0x95a) == '\x01') {
    *(uint *)(iVar16 + 0x468) = *(uint *)(iVar16 + 0x468) | 8;
  }
  iVar16 = iVar16 + 0x10;
  do {
    *(undefined *)(iVar16 + 0x46c) = 0;
    iVar12 = iVar12 + -1;
    iVar16 = iVar16 + -1;
  } while (-1 < iVar12);
  return;
}



/* 800e2f44 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_pilot_summary_store_800e2f44(void)

{
  byte *pbVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  iVar2 = _DAT_800bce60;
  iVar8 = _DAT_800bce60 + 0x95c;
  iVar7 = *(int *)(DAT_80112df0 + 0x314);
  func_0x800adfb8(s_pNetMcrd_>my_data____8x_800ccd1c,iVar7);
  iVar5 = _DAT_800bce60;
  iVar4 = 0;
  *(undefined4 *)(iVar7 + 0x114) = *(undefined4 *)(iVar2 + 0x102c);
  *(undefined *)(iVar7 + 0x113) = *(undefined *)(iVar5 + 0x38c);
  *(undefined *)(iVar7 + 0x112) = *(undefined *)(_DAT_800bce60 + 0x394);
  iVar2 = iVar8;
  iVar5 = iVar7;
  iVar6 = iVar8;
  do {
    *(undefined2 *)(iVar5 + 4) = *(undefined2 *)(iVar6 + 0x248);
    *(undefined *)(iVar7 + iVar4 + 0x9a) = *(undefined *)(iVar2 + 0x4f0);
    *(undefined *)(iVar7 + iVar4 + 0xd6) = *(undefined *)(iVar2 + 0x5e0);
    *(undefined *)(iVar7 + 0x118) = *(undefined *)(_DAT_800bce60 + 0x38e);
    *(undefined *)(iVar7 + 0x119) = *(undefined *)(_DAT_800bce60 + 0x3a9);
    iVar6 = iVar6 + 2;
    iVar4 = iVar4 + 1;
    *(undefined *)(iVar7 + 0x11a) = *(undefined *)(_DAT_800bce60 + 0x3aa);
    iVar5 = iVar5 + 2;
    *(undefined *)(iVar7 + 0x11b) = *(undefined *)(_DAT_800bce60 + 0x3ab);
    iVar2 = iVar2 + 4;
  } while (iVar4 < 0x3c);
  iVar5 = 0;
  iVar6 = 1;
  iVar2 = iVar8;
  do {
    iVar4 = iVar8 + iVar6;
    iVar6 = iVar6 + 2;
    pbVar1 = (byte *)(iVar2 + 0x3b0);
    iVar2 = iVar2 + 2;
    iVar3 = iVar7 + iVar5;
    iVar5 = iVar5 + 1;
    *(byte *)(iVar3 + 0x7c) = *pbVar1 & 0xf | (byte)((*(byte *)(iVar4 + 0x3b0) & 0xf) << 4);
  } while (iVar5 < 0x1e);
  iVar2 = 99;
  iVar7 = iVar7 + 99;
  do {
    *(undefined *)(iVar7 + 0x11c) = 0;
    iVar2 = iVar2 + -1;
    iVar7 = iVar7 + -1;
  } while (-1 < iVar2);
  return;
}



/* 800e30a4 */
/* upstream candidate. loop */


void overlay_2_o2_pilot_slot_load_800e30a4(int param_1)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  
  puVar2 = *(undefined4 **)(DAT_80112df0 + param_1 * 4 + 0x2ec);
  puVar1 = *(undefined4 **)(DAT_80112df0 + 0x2f8);
  puVar3 = puVar2 + 0x120;
  do {
    uVar4 = puVar2[1];
    uVar5 = puVar2[2];
    uVar6 = puVar2[3];
    *puVar1 = *puVar2;
    puVar1[1] = uVar4;
    puVar1[2] = uVar5;
    puVar1[3] = uVar6;
    puVar2 = puVar2 + 4;
    puVar1 = puVar1 + 4;
  } while (puVar2 != puVar3);
  return;
}



/* 800e30f4 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_pilot_snapshot_load_800e30f4(undefined *param_1)

{
  uint *puVar1;
  byte bVar2;
  undefined2 *puVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  uint in_t5;
  uint uVar14;
  uint in_t6;
  uint uVar15;
  uint in_t7;
  int iVar16;
  int iVar17;
  uint in_t8;
  
  iVar4 = _DAT_800bce60;
  iVar16 = *(int *)(DAT_80112df0 + 0x2f8);
  iVar17 = _DAT_800bce60 + 0x95c;
  *param_1 = *(undefined *)(iVar16 + 0x14);
  func_0x800adea8(_DAT_800bce60 + 0x948,*(int *)(DAT_80112df0 + 0x2f8) + 8);
  iVar9 = 0;
  *(undefined4 *)(_DAT_800bce60 + 0x968) = *(undefined4 *)(*(int *)(DAT_80112df0 + 0x2f8) + 4);
  iVar5 = iVar17;
  iVar7 = iVar16;
  do {
    *(undefined2 *)(iVar5 + 0x68) = *(undefined2 *)(iVar7 + 0x22);
    *(undefined2 *)(iVar5 + 0xe0) = *(undefined2 *)(iVar7 + 0x9a);
    iVar9 = iVar9 + 1;
    *(undefined2 *)(iVar5 + 0x158) = *(undefined2 *)(iVar7 + 0x112);
    puVar3 = (undefined2 *)(iVar7 + 0x18a);
    iVar7 = iVar7 + 2;
    *(undefined2 *)(iVar5 + 0x1d0) = *puVar3;
    iVar5 = iVar5 + 2;
  } while (iVar9 < 0x3c);
  iVar5 = 0;
  do {
    iVar9 = 0;
    iVar11 = iVar16 + iVar5;
    iVar7 = iVar5 * 2;
    do {
      iVar7 = iVar17 + iVar7;
      uVar6 = iVar9 << 2;
      *(byte *)(iVar7 + 0x2c0) =
           (byte)((int)(uint)*(byte *)(iVar11 + 0x202) >> (uVar6 & 0x1f)) & 0xf;
      *(byte *)(iVar7 + 0x2fc) =
           (byte)((int)(uint)*(byte *)(iVar11 + 0x220) >> (uVar6 & 0x1f)) & 0xf;
      *(byte *)(iVar7 + 0x338) =
           (byte)((int)(uint)*(byte *)(iVar11 + 0x23e) >> (uVar6 & 0x1f)) & 0xf;
      iVar9 = iVar9 + 1;
      *(byte *)(iVar7 + 0x374) =
           (byte)((int)(uint)*(byte *)(iVar11 + 0x25c) >> (uVar6 & 0x1f)) & 0xf;
      iVar7 = iVar5 * 2 + iVar9;
    } while (iVar9 < 2);
    iVar5 = iVar5 + 1;
    iVar7 = 0;
  } while (iVar5 < 0x1e);
  *(int *)(iVar4 + 0x1030) = (int)*(short *)(iVar16 + 0x2c0);
  iVar5 = 0;
  *(int *)(iVar4 + 0x1034) = (int)*(short *)(iVar16 + 0x2c2);
  iVar9 = 0x2c4;
  *(undefined *)(iVar4 + 0x95d) = *(undefined *)(iVar16 + 0x14);
  do {
    iVar4 = _DAT_800bce60;
    iVar13 = iVar16 + iVar9;
    iVar10 = 0xb;
    iVar12 = 0;
    iVar11 = iVar5 + 0x16;
    do {
      puVar3 = (undefined2 *)(iVar13 + iVar12);
      iVar12 = iVar12 + 2;
      iVar10 = iVar10 + 1;
      *(undefined2 *)(iVar4 + iVar11 + 0x15c) = *puVar3;
      iVar11 = iVar11 + 2;
    } while (iVar10 < 0x1f);
    iVar9 = iVar9 + 0x44;
    iVar7 = iVar7 + 1;
    iVar4 = _DAT_800bce60 + iVar5;
    iVar11 = _DAT_800bce60 + iVar5;
    uVar6 = iVar13 + 0x2bU & 3;
    uVar8 = iVar13 + 0x28U & 3;
    uVar14 = (*(int *)((iVar13 + 0x2bU) - uVar6) << (3 - uVar6) * 8 |
             in_t5 & 0xffffffffU >> (uVar6 + 1) * 8) & -1 << (4 - uVar8) * 8 |
             *(uint *)((iVar13 + 0x28U) - uVar8) >> uVar8 * 8;
    uVar6 = iVar13 + 0x2fU & 3;
    uVar8 = iVar13 + 0x2cU & 3;
    uVar15 = (*(int *)((iVar13 + 0x2fU) - uVar6) << (3 - uVar6) * 8 |
             in_t6 & 0xffffffffU >> (uVar6 + 1) * 8) & -1 << (4 - uVar8) * 8 |
             *(uint *)((iVar13 + 0x2cU) - uVar8) >> uVar8 * 8;
    uVar6 = iVar13 + 0x33U & 3;
    uVar8 = iVar13 + 0x30U & 3;
    in_t7 = (*(int *)((iVar13 + 0x33U) - uVar6) << (3 - uVar6) * 8 |
            in_t7 & 0xffffffffU >> (uVar6 + 1) * 8) & -1 << (4 - uVar8) * 8 |
            *(uint *)((iVar13 + 0x30U) - uVar8) >> uVar8 * 8;
    uVar6 = iVar13 + 0x37U & 3;
    uVar8 = iVar13 + 0x34U & 3;
    in_t8 = (*(int *)((iVar13 + 0x37U) - uVar6) << (3 - uVar6) * 8 |
            in_t8 & 0xffffffffU >> (uVar6 + 1) * 8) & -1 << (4 - uVar8) * 8 |
            *(uint *)((iVar13 + 0x34U) - uVar8) >> uVar8 * 8;
    uVar6 = iVar4 + 0x19fU & 3;
    puVar1 = (uint *)((iVar4 + 0x19fU) - uVar6);
    *puVar1 = *puVar1 & -1 << (uVar6 + 1) * 8 | uVar14 >> (3 - uVar6) * 8;
    uVar6 = iVar4 + 0x19cU & 3;
    puVar1 = (uint *)((iVar4 + 0x19cU) - uVar6);
    *puVar1 = *puVar1 & 0xffffffffU >> (4 - uVar6) * 8 | uVar14 << uVar6 * 8;
    uVar6 = iVar4 + 0x1a3U & 3;
    puVar1 = (uint *)((iVar4 + 0x1a3U) - uVar6);
    *puVar1 = *puVar1 & -1 << (uVar6 + 1) * 8 | uVar15 >> (3 - uVar6) * 8;
    uVar6 = iVar4 + 0x1a0U & 3;
    puVar1 = (uint *)((iVar4 + 0x1a0U) - uVar6);
    *puVar1 = *puVar1 & 0xffffffffU >> (4 - uVar6) * 8 | uVar15 << uVar6 * 8;
    uVar6 = iVar4 + 0x1a7U & 3;
    puVar1 = (uint *)((iVar4 + 0x1a7U) - uVar6);
    *puVar1 = *puVar1 & -1 << (uVar6 + 1) * 8 | in_t7 >> (3 - uVar6) * 8;
    uVar6 = iVar4 + 0x1a4U & 3;
    puVar1 = (uint *)((iVar4 + 0x1a4U) - uVar6);
    *puVar1 = *puVar1 & 0xffffffffU >> (4 - uVar6) * 8 | in_t7 << uVar6 * 8;
    uVar6 = iVar4 + 0x1abU & 3;
    puVar1 = (uint *)((iVar4 + 0x1abU) - uVar6);
    *puVar1 = *puVar1 & -1 << (uVar6 + 1) * 8 | in_t8 >> (3 - uVar6) * 8;
    uVar6 = iVar4 + 0x1a8U & 3;
    puVar1 = (uint *)((iVar4 + 0x1a8U) - uVar6);
    *puVar1 = *puVar1 & 0xffffffffU >> (4 - uVar6) * 8 | in_t8 << uVar6 * 8;
    uVar6 = iVar13 + 0x3bU & 3;
    uVar8 = iVar13 + 0x38U & 3;
    in_t5 = (*(int *)((iVar13 + 0x3bU) - uVar6) << (3 - uVar6) * 8 |
            uVar14 & 0xffffffffU >> (uVar6 + 1) * 8) & -1 << (4 - uVar8) * 8 |
            *(uint *)((iVar13 + 0x38U) - uVar8) >> uVar8 * 8;
    uVar6 = iVar13 + 0x3fU & 3;
    uVar8 = iVar13 + 0x3cU & 3;
    in_t6 = (*(int *)((iVar13 + 0x3fU) - uVar6) << (3 - uVar6) * 8 |
            uVar15 & 0xffffffffU >> (uVar6 + 1) * 8) & -1 << (4 - uVar8) * 8 |
            *(uint *)((iVar13 + 0x3cU) - uVar8) >> uVar8 * 8;
    uVar6 = iVar4 + 0x1afU & 3;
    puVar1 = (uint *)((iVar4 + 0x1afU) - uVar6);
    *puVar1 = *puVar1 & -1 << (uVar6 + 1) * 8 | in_t5 >> (3 - uVar6) * 8;
    uVar6 = iVar4 + 0x1acU & 3;
    puVar1 = (uint *)((iVar4 + 0x1acU) - uVar6);
    *puVar1 = *puVar1 & 0xffffffffU >> (4 - uVar6) * 8 | in_t5 << uVar6 * 8;
    uVar6 = iVar4 + 0x1b3U & 3;
    puVar1 = (uint *)((iVar4 + 0x1b3U) - uVar6);
    *puVar1 = *puVar1 & -1 << (uVar6 + 1) * 8 | in_t6 >> (3 - uVar6) * 8;
    uVar6 = iVar4 + 0x1b0U & 3;
    puVar1 = (uint *)((iVar4 + 0x1b0U) - uVar6);
    *puVar1 = *puVar1 & 0xffffffffU >> (4 - uVar6) * 8 | in_t6 << uVar6 * 8;
    *(undefined4 *)(iVar11 + 0x1b4) = *(undefined4 *)(iVar13 + 0x40);
    iVar5 = iVar5 + 0x5c;
  } while (iVar7 < 6);
  if (*(char *)(iVar16 + 0x464) == '\0') {
    *(uint *)(_DAT_800bce60 + 0x120) = *(uint *)(_DAT_800bce60 + 0x120) | 4;
  }
  else {
    *(uint *)(_DAT_800bce60 + 0x120) = *(uint *)(_DAT_800bce60 + 0x120) & 0xfffffffb;
  }
  iVar4 = DAT_80112df0;
  puVar1 = _DAT_800bce48;
  _DAT_800bce48[2] = (int)*(short *)(*(int *)(DAT_80112df0 + 0x2f8) + 0x460);
  puVar1[3] = (int)*(short *)(*(int *)(iVar4 + 0x2f8) + 0x462);
  *(undefined *)(_DAT_800bce60 + 0x398) = *(undefined *)(iVar16 + 0x45d);
  *(undefined *)(_DAT_800bce60 + 0x399) = *(undefined *)(iVar16 + 0x45e);
  *(undefined *)(_DAT_800bce60 + 0x39a) = *(undefined *)(iVar16 + 0x45c);
  func_0x8002bd28((*(byte *)(_DAT_800bce60 + 0x39a) & 1) != 0);
  func_0x8002bd5c();
  iVar4 = 0;
  do {
    uVar6 = 0;
    iVar5 = iVar4 * 8;
    do {
      uVar8 = uVar6 & 0x1f;
      uVar6 = uVar6 + 1;
      *(byte *)(iVar17 + iVar5 + 0x18) =
           (byte)((int)(uint)*(byte *)(iVar16 + iVar4 + 0x1a) >> uVar8) & 1;
      iVar5 = iVar4 * 8 + uVar6;
    } while ((int)uVar6 < 8);
    iVar4 = iVar4 + 1;
  } while (iVar4 < 8);
  iVar4 = 0;
  do {
    uVar6 = 0;
    iVar5 = iVar4 * 8;
    do {
      uVar8 = uVar6 & 0x1f;
      uVar6 = uVar6 + 1;
      *(byte *)(iVar17 + iVar5 + 0x58) =
           (byte)((int)(uint)*(byte *)(iVar16 + iVar4 + 0x18) >> uVar8) & 1;
      iVar5 = iVar4 * 8 + uVar6;
    } while ((int)uVar6 < 8);
    iVar4 = iVar4 + 1;
  } while (iVar4 < 2);
  iVar4 = 0;
  do {
    iVar5 = iVar4 * 4;
    uVar6 = 0;
    do {
      uVar8 = uVar6 + 1;
      *(byte *)(iVar17 + iVar5 + 0x3ec) =
           (byte)((int)(uint)*(byte *)(iVar16 + iVar4 + 0x27a) >> ((uVar6 & 0xf) << 1)) & 3;
      iVar5 = iVar4 * 4 + uVar8;
      uVar6 = uVar8;
    } while ((int)uVar8 < 4);
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x14);
  iVar4 = 0;
  do {
    uVar6 = 0;
    do {
      uVar8 = uVar6 + 1;
      *(byte *)(iVar17 + iVar4 * 4 + uVar6 + 0x43c) =
           (byte)((int)(uint)*(byte *)(iVar16 + iVar4 + 0x28e) >> ((uVar6 & 0xf) << 1)) & 3;
      uVar6 = uVar8;
    } while ((int)uVar8 < 4);
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x2d);
  if ((*(uint *)(iVar16 + 0x468) & 1) == 0) {
    bVar2 = *(byte *)(_DAT_800bce60 + 0x39c) & 0xfe;
  }
  else {
    bVar2 = *(byte *)(_DAT_800bce60 + 0x39c) | 1;
  }
  *(byte *)(_DAT_800bce60 + 0x39c) = bVar2;
  if ((*(uint *)(iVar16 + 0x468) & 2) == 0) {
    *(uint *)(_DAT_800bce60 + 0x120) = *(uint *)(_DAT_800bce60 + 0x120) & 0xfffffffe;
  }
  else {
    *(uint *)(_DAT_800bce60 + 0x120) = *(uint *)(_DAT_800bce60 + 0x120) | 1;
  }
  if ((*(uint *)(iVar16 + 0x468) & 4) == 0) {
    *(uint *)(_DAT_800bce60 + 0x120) = *(uint *)(_DAT_800bce60 + 0x120) & 0xfffffffd;
  }
  else {
    *(uint *)(_DAT_800bce60 + 0x120) = *(uint *)(_DAT_800bce60 + 0x120) | 2;
  }
  if ((*(uint *)(iVar16 + 0x468) & 8) == 0) {
    *(undefined *)(_DAT_800bce60 + 0x95a) = 0;
  }
  else {
    *(undefined *)(_DAT_800bce60 + 0x95a) = 1;
  }
  *_DAT_800bce48 = *_DAT_800bce48 | 2;
  return;
}



/* 800e3640 */
/* upstream candidate. body: *(undefined *)(*(int *)(DAT_80112df0 + 0x2e8) + 8) = 0; return; */


void overlay_2_o2_pilot_slots_clear_800e3640(void)

{
  *(undefined *)(*(int *)(DAT_80112df0 + 0x2e8) + 8) = 0;
  return;
}



/* 800e3658 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_pilot_slot_reset_800e3658(int param_1)

{
  int iVar1;
  
  iVar1 = DAT_80112df0;
  if (param_1 == -1) {
    *(undefined2 *)(*(int *)(DAT_80112df0 + 0x2f8) + 0x16) = 0;
    iVar1 = *(int *)(iVar1 + 0x2f8);
  }
  else {
    if (2 < param_1) {
      return;
    }
    iVar1 = DAT_80112df0 + param_1 * 4;
    *(undefined2 *)(*(int *)(iVar1 + 0x2ec) + 0x16) = 0;
    iVar1 = *(int *)(iVar1 + 0x2ec);
  }
  func_0x800adea8(iVar1 + 8,_DAT_800bce60 + 0x948);
  return;
}



/* 800e36e0 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_pilot_record_load_800e36e0(byte param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  iVar5 = _DAT_800bce60;
  iVar3 = 0;
  iVar4 = *(int *)(DAT_80112df0 + (uint)param_1 * 4 + 0x2fc);
  iVar7 = _DAT_800bce60 + 0x95c;
  *(byte *)(_DAT_800bce60 + 0x95d) = param_1;
  iVar6 = _DAT_800bce60;
  *(undefined4 *)(iVar5 + 0x102c) = *(undefined4 *)(iVar4 + 0x114);
  *(ushort *)(iVar6 + 0x38c) = (ushort)*(byte *)(iVar4 + 0x113);
  *(uint *)(iVar6 + 0x394) = (uint)*(byte *)(iVar4 + 0x112);
  iVar5 = iVar7;
  iVar6 = iVar4;
  iVar8 = iVar7;
  do {
    iVar1 = iVar4 + iVar3;
    *(undefined2 *)(iVar8 + 0x248) = *(undefined2 *)(iVar6 + 4);
    *(undefined *)(iVar7 + iVar3 + 0x3b0) = *(undefined *)(iVar1 + 0x7c);
    *(uint *)(iVar5 + 0x4f0) = (uint)*(byte *)(iVar1 + 0x9a);
    iVar2 = _DAT_800bce60;
    *(uint *)(iVar5 + 0x5e0) = (uint)*(byte *)(iVar1 + 0xd6);
    iVar6 = iVar6 + 2;
    *(ushort *)(iVar2 + 0x38e) = (ushort)*(byte *)(iVar4 + 0x118);
    iVar3 = iVar3 + 1;
    *(undefined *)(iVar2 + 0x3a9) = *(undefined *)(iVar4 + 0x119);
    iVar8 = iVar8 + 2;
    *(undefined *)(_DAT_800bce60 + 0x3aa) = *(undefined *)(iVar4 + 0x11a);
    *(undefined *)(_DAT_800bce60 + 0x3ab) = *(undefined *)(iVar4 + 0x11b);
    iVar5 = iVar5 + 4;
  } while (iVar3 < 0x3c);
  iVar6 = 0;
  iVar8 = 1;
  iVar5 = iVar7;
  do {
    iVar2 = iVar7 + iVar8;
    iVar8 = iVar8 + 2;
    iVar3 = iVar4 + iVar6;
    iVar6 = iVar6 + 1;
    *(byte *)(iVar5 + 0x3b0) = *(byte *)(iVar3 + 0x7c) & 0xf;
    *(byte *)(iVar2 + 0x3b0) = *(byte *)(iVar3 + 0x7c) >> 4;
    iVar5 = iVar5 + 2;
  } while (iVar6 < 0x1e);
  return;
}



/* 800e37f8 */
/* upstream candidate. loop */


void overlay_2_o2_pilots_alloc_800e37f8(void)

{
  bool bVar1;
  undefined4 uVar2;
  int iVar3;
  
  DAT_80112df0 = func_0x80027410(0x360);
  uVar2 = func_0x80027410(0x80);
  iVar3 = 0;
  *(undefined4 *)(DAT_80112df0 + 0x2e8) = uVar2;
  bVar1 = true;
  do {
    if (bVar1) {
      uVar2 = func_0x80027410(0x480);
      *(undefined4 *)(DAT_80112df0 + iVar3 * 4 + 0x2ec) = uVar2;
    }
    else {
      uVar2 = func_0x80027410(0x480);
      *(undefined4 *)(DAT_80112df0 + 0x2f8) = uVar2;
    }
    iVar3 = iVar3 + 1;
    bVar1 = iVar3 < 3;
  } while (iVar3 < 4);
  iVar3 = 0;
  do {
    uVar2 = func_0x80027410(0x180);
    if (iVar3 < 6) {
      *(undefined4 *)(DAT_80112df0 + iVar3 * 4 + 0x2fc) = uVar2;
    }
    else {
      *(undefined4 *)(DAT_80112df0 + 0x314) = uVar2;
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 < 7);
  return;
}



/* 800e38dc */
/* upstream candidate. loop */


void overlay_2_o2_cards_setup_800e38dc(undefined4 param_1,undefined4 *param_2)

{
  undefined uVar1;
  undefined2 uVar2;
  uint uVar3;
  uint *puVar4;
  uint uVar5;
  undefined2 *puVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  undefined2 *puVar9;
  int iVar10;
  undefined4 *puVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  undefined4 *puVar15;
  int *piVar16;
  undefined4 uVar17;
  undefined4 uVar18;
  undefined4 uVar19;
  int local_20 [4];
  
  puVar9 = (undefined2 *)func_0x80027410(0x280);
  uVar1 = DAT_800ccd3a;
  DAT_80112dec = puVar9;
  *puVar9 = DAT_800ccd38;
  *(undefined *)(puVar9 + 1) = uVar1;
  *(undefined *)(DAT_80112dec + 1) = 0x13;
  *(undefined *)((int)DAT_80112dec + 3) = 2;
  puVar7 = (undefined4 *)(DAT_80112dec + 2);
  puVar8 = &DAT_800ccd3c;
  do {
    puVar15 = puVar8;
    puVar11 = puVar7;
    uVar17 = puVar15[1];
    uVar18 = puVar15[2];
    uVar19 = puVar15[3];
    *puVar11 = *puVar15;
    puVar11[1] = uVar17;
    puVar11[2] = uVar18;
    puVar11[3] = uVar19;
    puVar9 = DAT_80112dec;
    puVar7 = puVar11 + 4;
    puVar8 = puVar15 + 4;
  } while (puVar15 + 4 != (undefined4 *)0x800ccd5c);
  iVar12 = 2;
  uVar2 = *(undefined2 *)(puVar15 + 5);
  uVar1 = *(undefined *)((int)puVar15 + 0x16);
  puVar11[4] = uRam800ccd5c;
  *(undefined2 *)(puVar11 + 5) = uVar2;
  *(undefined *)((int)puVar11 + 0x16) = uVar1;
  puVar9 = puVar9 + 4;
  do {
    *(undefined4 *)(puVar9 + 0x22) = 0;
    puVar6 = DAT_80112dec;
    iVar12 = iVar12 + -1;
    puVar9 = puVar9 + -2;
  } while (-1 < iVar12);
  DAT_80112dec[0x28] = 1;
  uVar1 = DAT_800ccd68;
  uVar5 = DAT_800ccd64;
  uVar3 = (int)puVar6 + 0x55U & 3;
  puVar4 = (uint *)(((int)puVar6 + 0x55U) - uVar3);
  *puVar4 = *puVar4 & -1 << (uVar3 + 1) * 8 | DAT_800ccd64 >> (3 - uVar3) * 8;
  uVar3 = (uint)(puVar6 + 0x29) & 3;
  puVar4 = (uint *)((int)(puVar6 + 0x29) - uVar3);
  *puVar4 = *puVar4 & 0xffffffffU >> (4 - uVar3) * 8 | uVar5 << uVar3 * 8;
  *(undefined *)(puVar6 + 0x2b) = uVar1;
  *(undefined *)(puVar6 + 0x2b) = 0;
  *(undefined *)((int)DAT_80112dec + 0x57) = 0;
  puVar9 = DAT_80112dec;
  *(undefined4 *)(DAT_80112dec + 0x2c) = 0;
  *(undefined4 *)(puVar9 + 0x2e) = 0;
  iVar10 = overlay_2_o2_dir_entries_800ecd4c(param_1,local_20);
  *(char *)(DAT_80112dec + 1) = (char)iVar10 + '\x10';
  iVar12 = 0;
  do {
    iVar13 = iVar12 + 1;
    *(undefined4 *)(DAT_80112dec + iVar12 * 2 + 0x30) =
         *(undefined4 *)(iVar12 * 4 + local_20[0] + 0x14);
    iVar12 = iVar13;
  } while (iVar13 < 8);
  iVar12 = 0;
  if (0 < iVar10) {
    piVar16 = local_20;
    do {
      iVar13 = 0;
      do {
        iVar14 = iVar13 + 1;
        *(undefined4 *)(DAT_80112dec + iVar12 * 0x40 + iVar13 * 2 + 0x40) =
             *(undefined4 *)(iVar13 * 4 + *piVar16 + 0x40);
        iVar13 = iVar14;
      } while (iVar14 < 0x20);
      iVar12 = iVar12 + 1;
      piVar16 = piVar16 + 1;
    } while (iVar12 < iVar10);
  }
  iVar12 = 0;
  puVar9 = DAT_80112dec;
  do {
    uVar17 = *param_2;
    param_2 = param_2 + 1;
    iVar12 = iVar12 + 1;
    *(undefined4 *)(puVar9 + 0x100) = uVar17;
    puVar9 = puVar9 + 2;
  } while (iVar12 < 0x20);
  return;
}



/* 800e3ae8 */
/* upstream candidate. loop */


void overlay_2_o2_pilot_header_reset_800e3ae8(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = DAT_80112df0;
  *(undefined4 *)(*(int *)(DAT_80112df0 + 0x2e8) + 4) = 0x990426;
  *(undefined *)(*(int *)(iVar2 + 0x2e8) + 8) = 0;
  iVar2 = 0;
  *(undefined *)(*(int *)(DAT_80112df0 + 0x2e8) + 9) = 0;
  do {
    iVar1 = *(int *)(DAT_80112df0 + 0x2e8) + iVar2;
    iVar2 = iVar2 + 1;
    *(undefined *)(iVar1 + 0x10) = 0;
  } while (iVar2 < 0x70);
  *(undefined4 *)(*(int *)(DAT_80112df0 + 0x2e8) + 0xc) = 0;
  return;
}



/* 800e3b5c */
/* upstream candidate. body: FUN_800e3ae8(); return; */


/* Possible op_vnew.obj/__builtin_vec_new
   Possible op_vdel.obj/__builtin_vec_delete */

void overlay_2_o2_pilot_header_init_800e3b5c(void)

{
  overlay_2_o2_pilot_header_reset_800e3ae8();
  return;
}



/* 800e3b7c */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_pilot_records_reset_800e3b7c(void)

{
  uint uVar1;
  uint *puVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined2 *puVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  undefined2 *puVar13;
  int iVar14;
  uint uVar15;
  uint uVar16;
  uint uVar17;
  uint uVar18;
  uint in_t8;
  undefined4 *puVar19;
  
  iVar14 = 0;
  do {
    cVar3 = DAT_800ccd70;
    uVar16 = DAT_800ccd6c;
    iVar10 = 0;
    if (iVar14 < 3) {
      iVar12 = *(int *)(DAT_80112df0 + iVar14 * 4 + 0x2ec);
    }
    else {
      iVar12 = *(int *)(DAT_80112df0 + 0x2f8);
    }
    puVar19 = &DAT_800ccd6c;
    uVar17 = (uint)DAT_800ccd70;
    *(uint *)(iVar12 + 8) = DAT_800ccd6c;
    *(char *)(iVar12 + 0xc) = cVar3;
    *(undefined2 *)(iVar12 + 0x14) = 0;
    *(undefined2 *)(iVar12 + 0x16) = 0;
    iVar7 = iVar12;
    do {
      *(undefined2 *)(iVar7 + 0x18a) = 0;
      *(undefined2 *)(iVar7 + 0x112) = 0;
      *(undefined2 *)(iVar7 + 0x9a) = 0;
      *(undefined2 *)(iVar7 + 0x22) = 0;
      iVar4 = iVar12 + iVar10;
      iVar10 = iVar10 + 1;
      *(undefined *)(iVar4 + 0x202) = 0;
      *(undefined *)(iVar4 + 0x220) = 0;
      *(undefined *)(iVar4 + 0x23e) = 0;
      *(undefined *)(iVar4 + 0x25c) = 0;
      iVar7 = iVar7 + 2;
    } while (iVar10 < 0x3c);
    iVar10 = 0;
    iVar7 = 0;
    iVar4 = 0x2c4;
    *(undefined2 *)(iVar12 + 0x2c0) = 0;
    *(undefined2 *)(iVar12 + 0x2c2) = 0;
    do {
      iVar6 = _DAT_800bce60;
      iVar11 = 0;
      puVar13 = (undefined2 *)(iVar12 + iVar4);
      iVar8 = 0x16;
      puVar9 = puVar13;
      do {
        iVar5 = iVar8 + iVar7;
        iVar8 = iVar8 + 2;
        iVar11 = iVar11 + 1;
        *puVar9 = *(undefined2 *)(iVar6 + iVar5 + 0x15c);
        puVar9 = puVar9 + 1;
      } while (iVar11 < 0x14);
      iVar4 = iVar4 + 0x44;
      iVar10 = iVar10 + 1;
      iVar6 = _DAT_800bce60 + iVar7;
      iVar8 = _DAT_800bce60 + iVar7;
      uVar1 = iVar6 + 0x19fU & 3;
      uVar15 = iVar6 + 0x19cU & 3;
      uVar15 = (*(int *)((iVar6 + 0x19fU) - uVar1) << (3 - uVar1) * 8 |
               uVar16 & 0xffffffffU >> (uVar1 + 1) * 8) & -1 << (4 - uVar15) * 8 |
               *(uint *)((iVar6 + 0x19cU) - uVar15) >> uVar15 * 8;
      uVar16 = iVar6 + 0x1a3U & 3;
      uVar1 = iVar6 + 0x1a0U & 3;
      uVar18 = (*(int *)((iVar6 + 0x1a3U) - uVar16) << (3 - uVar16) * 8 |
               uVar17 & 0xffffffffU >> (uVar16 + 1) * 8) & -1 << (4 - uVar1) * 8 |
               *(uint *)((iVar6 + 0x1a0U) - uVar1) >> uVar1 * 8;
      uVar16 = iVar6 + 0x1a7U & 3;
      uVar17 = iVar6 + 0x1a4U & 3;
      in_t8 = (*(int *)((iVar6 + 0x1a7U) - uVar16) << (3 - uVar16) * 8 |
              in_t8 & 0xffffffffU >> (uVar16 + 1) * 8) & -1 << (4 - uVar17) * 8 |
              *(uint *)((iVar6 + 0x1a4U) - uVar17) >> uVar17 * 8;
      uVar16 = iVar6 + 0x1abU & 3;
      uVar17 = iVar6 + 0x1a8U & 3;
      puVar19 = (undefined4 *)
                ((*(int *)((iVar6 + 0x1abU) - uVar16) << (3 - uVar16) * 8 |
                 (uint)puVar19 & 0xffffffffU >> (uVar16 + 1) * 8) & -1 << (4 - uVar17) * 8 |
                *(uint *)((iVar6 + 0x1a8U) - uVar17) >> uVar17 * 8);
      uVar16 = (int)puVar13 + 0x2bU & 3;
      puVar2 = (uint *)(((int)puVar13 + 0x2bU) - uVar16);
      *puVar2 = *puVar2 & -1 << (uVar16 + 1) * 8 | uVar15 >> (3 - uVar16) * 8;
      uVar16 = (uint)(puVar13 + 0x14) & 3;
      puVar2 = (uint *)((int)(puVar13 + 0x14) - uVar16);
      *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar16) * 8 | uVar15 << uVar16 * 8;
      uVar16 = (int)puVar13 + 0x2fU & 3;
      puVar2 = (uint *)(((int)puVar13 + 0x2fU) - uVar16);
      *puVar2 = *puVar2 & -1 << (uVar16 + 1) * 8 | uVar18 >> (3 - uVar16) * 8;
      uVar16 = (uint)(puVar13 + 0x16) & 3;
      puVar2 = (uint *)((int)(puVar13 + 0x16) - uVar16);
      *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar16) * 8 | uVar18 << uVar16 * 8;
      uVar16 = (int)puVar13 + 0x33U & 3;
      puVar2 = (uint *)(((int)puVar13 + 0x33U) - uVar16);
      *puVar2 = *puVar2 & -1 << (uVar16 + 1) * 8 | in_t8 >> (3 - uVar16) * 8;
      uVar16 = (uint)(puVar13 + 0x18) & 3;
      puVar2 = (uint *)((int)(puVar13 + 0x18) - uVar16);
      *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar16) * 8 | in_t8 << uVar16 * 8;
      uVar16 = (int)puVar13 + 0x37U & 3;
      puVar2 = (uint *)(((int)puVar13 + 0x37U) - uVar16);
      *puVar2 = *puVar2 & -1 << (uVar16 + 1) * 8 | (uint)puVar19 >> (3 - uVar16) * 8;
      uVar16 = (uint)(puVar13 + 0x1a) & 3;
      puVar2 = (uint *)((int)(puVar13 + 0x1a) - uVar16);
      *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar16) * 8 | (int)puVar19 << uVar16 * 8;
      uVar16 = iVar6 + 0x1afU & 3;
      uVar17 = iVar6 + 0x1acU & 3;
      uVar16 = (*(int *)((iVar6 + 0x1afU) - uVar16) << (3 - uVar16) * 8 |
               uVar15 & 0xffffffffU >> (uVar16 + 1) * 8) & -1 << (4 - uVar17) * 8 |
               *(uint *)((iVar6 + 0x1acU) - uVar17) >> uVar17 * 8;
      uVar17 = iVar6 + 0x1b3U & 3;
      uVar1 = iVar6 + 0x1b0U & 3;
      uVar17 = (*(int *)((iVar6 + 0x1b3U) - uVar17) << (3 - uVar17) * 8 |
               uVar18 & 0xffffffffU >> (uVar17 + 1) * 8) & -1 << (4 - uVar1) * 8 |
               *(uint *)((iVar6 + 0x1b0U) - uVar1) >> uVar1 * 8;
      uVar1 = (int)puVar13 + 0x3bU & 3;
      puVar2 = (uint *)(((int)puVar13 + 0x3bU) - uVar1);
      *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | uVar16 >> (3 - uVar1) * 8;
      uVar1 = (uint)(puVar13 + 0x1c) & 3;
      puVar2 = (uint *)((int)(puVar13 + 0x1c) - uVar1);
      *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar16 << uVar1 * 8;
      uVar1 = (int)puVar13 + 0x3fU & 3;
      puVar2 = (uint *)(((int)puVar13 + 0x3fU) - uVar1);
      *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | uVar17 >> (3 - uVar1) * 8;
      uVar1 = (uint)(puVar13 + 0x1e) & 3;
      puVar2 = (uint *)((int)(puVar13 + 0x1e) - uVar1);
      *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar17 << uVar1 * 8;
      *(undefined4 *)(puVar13 + 0x20) = *(undefined4 *)(iVar8 + 0x1b4);
      iVar7 = iVar7 + 0x5c;
    } while (iVar10 < 6);
    *(undefined *)(iVar12 + 0x45c) = 0;
    *(undefined *)(iVar12 + 0x45d) = 0xcc;
    *(undefined *)(iVar12 + 0x45e) = 0xcc;
    iVar10 = _DAT_800bce60;
    *(undefined2 *)(iVar12 + 0x462) = 0;
    *(undefined2 *)(iVar12 + 0x460) = 0;
    *(undefined2 *)(iVar12 + 0x16) = 0;
    if ((*(uint *)(iVar10 + 0x120) & 4) == 0) {
      *(undefined *)(iVar12 + 0x464) = 1;
    }
    else {
      *(undefined *)(iVar12 + 0x464) = 0;
    }
    iVar10 = _DAT_800bce60;
    *(undefined4 *)(iVar12 + 0x468) = 0;
    if ((*(byte *)(iVar10 + 0x39c) & 1) != 0) {
      *(undefined4 *)(iVar12 + 0x468) = 1;
    }
    if ((*(uint *)(_DAT_800bce60 + 0x120) & 1) != 0) {
      *(uint *)(iVar12 + 0x468) = *(uint *)(iVar12 + 0x468) | 2;
    }
    if ((*(uint *)(_DAT_800bce60 + 0x120) & 2) != 0) {
      *(uint *)(iVar12 + 0x468) = *(uint *)(iVar12 + 0x468) | 4;
    }
    iVar10 = 0x10;
    if (*(char *)(_DAT_800bce60 + 0x95a) == '\x01') {
      *(uint *)(iVar12 + 0x468) = *(uint *)(iVar12 + 0x468) | 8;
    }
    iVar12 = iVar12 + 0x10;
    do {
      *(undefined *)(iVar12 + 0x46c) = 0;
      iVar10 = iVar10 + -1;
      iVar12 = iVar12 + -1;
    } while (-1 < iVar10);
    iVar14 = iVar14 + 1;
  } while (iVar14 < 4);
  return;
}



/* 800e3e14 */
/* upstream candidate. body: FUN_800e3b7c(); return; */


/* Possible op_vnew.obj/__builtin_vec_new
   Possible op_vdel.obj/__builtin_vec_delete */

void overlay_2_o2_pilot_records_init_800e3e14(void)

{
  overlay_2_o2_pilot_records_reset_800e3b7c();
  return;
}



/* 800e3e34 */
/* listing expression. body: return; */


void overlay_2_empty_return_800e3e34(void)

{
  return;
}



/* 800e3e3c */
/* upstream candidate. loop */


void overlay_2_o2_pilot_state_init_800e3e3c(void)

{
  uint uVar1;
  uint *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined2 uVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  iVar7 = DAT_80112df0;
  *(undefined2 *)(DAT_80112df0 + 0x358) = 0;
  *(undefined2 *)(iVar7 + 0x35a) = 0;
  *(undefined2 *)(iVar7 + 0x35c) = 0;
  overlay_2_o2_pilot_header_reset_800e3ae8();
  overlay_2_o2_pilot_records_reset_800e3b7c();
  overlay_2_empty_return_800e3e34();
  overlay_2_o2_cards_poll_begin_800e25d4();
  iVar7 = DAT_80112df0;
  iVar9 = 0;
  *(undefined *)(DAT_80112df0 + 0x336) = 0;
  iVar8 = DAT_80112df0;
  *(undefined4 *)(iVar7 + 800) = 0;
  *(undefined2 *)(iVar7 + 0x4c) = 0;
  *(undefined2 *)(iVar7 + 0x4e) = 0;
  *(undefined2 *)(iVar7 + 0x50) = 0;
  *(undefined2 *)(iVar7 + 0x52) = 0;
  *(undefined *)(iVar8 + 0x334) = 0;
  iVar7 = DAT_80112df0;
  uVar4 = s_empty_account_800ccd74._8_4_;
  uVar3 = s_empty_account_800ccd74._4_4_;
  *(undefined4 *)(DAT_80112df0 + 0x338) = s_empty_account_800ccd74._0_4_;
  *(undefined4 *)(iVar7 + 0x33c) = uVar3;
  *(undefined4 *)(iVar7 + 0x340) = uVar4;
  *(undefined2 *)(iVar7 + 0x344) = s_empty_account_800ccd74._12_2_;
  iVar8 = DAT_80112df0;
  uVar4 = s_bu00_BISLPSP02020AC3ES_800ccd84._8_4_;
  uVar3 = s_bu00_BISLPSP02020AC3ES_800ccd84._4_4_;
  *(undefined4 *)(DAT_80112df0 + 0x2b4) = s_bu00_BISLPSP02020AC3ES_800ccd84._0_4_;
  *(undefined4 *)(iVar8 + 0x2b8) = uVar3;
  *(undefined4 *)(iVar8 + 700) = uVar4;
  uVar5 = s_bu00_BISLPSP02020AC3ES_800ccd84._20_2_;
  uVar3 = s_bu00_BISLPSP02020AC3ES_800ccd84._16_4_;
  *(undefined4 *)(iVar8 + 0x2c0) = s_bu00_BISLPSP02020AC3ES_800ccd84._12_4_;
  *(undefined4 *)(iVar8 + 0x2c4) = uVar3;
  *(undefined2 *)(iVar8 + 0x2c8) = uVar5;
  *(char *)(iVar8 + 0x2ca) = s_bu00_BISLPSP02020AC3ES_800ccd84[22];
  iVar8 = DAT_80112df0;
  uVar6 = s_bu10_BISLPSP02020AC3ES_800ccd9c._8_4_;
  uVar4 = s_bu10_BISLPSP02020AC3ES_800ccd9c._4_4_;
  uVar3 = s_bu10_BISLPSP02020AC3ES_800ccd9c._0_4_;
  uVar1 = DAT_80112df0 + 0x2d1U & 3;
  puVar2 = (uint *)((DAT_80112df0 + 0x2d1U) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 |
            (uint)s_bu10_BISLPSP02020AC3ES_800ccd9c._0_4_ >> (3 - uVar1) * 8;
  uVar1 = iVar8 + 0x2ceU & 3;
  puVar2 = (uint *)((iVar8 + 0x2ceU) - uVar1);
  *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar3 << uVar1 * 8;
  uVar1 = iVar8 + 0x2d5U & 3;
  puVar2 = (uint *)((iVar8 + 0x2d5U) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | (uint)uVar4 >> (3 - uVar1) * 8;
  uVar1 = iVar8 + 0x2d2U & 3;
  puVar2 = (uint *)((iVar8 + 0x2d2U) - uVar1);
  *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar4 << uVar1 * 8;
  uVar1 = iVar8 + 0x2d9U & 3;
  puVar2 = (uint *)((iVar8 + 0x2d9U) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | (uint)uVar6 >> (3 - uVar1) * 8;
  uVar1 = iVar8 + 0x2d6U & 3;
  puVar2 = (uint *)((iVar8 + 0x2d6U) - uVar1);
  *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar6 << uVar1 * 8;
  uVar5 = s_bu10_BISLPSP02020AC3ES_800ccd9c._20_2_;
  uVar4 = s_bu10_BISLPSP02020AC3ES_800ccd9c._16_4_;
  uVar3 = s_bu10_BISLPSP02020AC3ES_800ccd9c._12_4_;
  uVar1 = iVar8 + 0x2ddU & 3;
  puVar2 = (uint *)((iVar8 + 0x2ddU) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 |
            (uint)s_bu10_BISLPSP02020AC3ES_800ccd9c._12_4_ >> (3 - uVar1) * 8;
  uVar1 = iVar8 + 0x2daU & 3;
  puVar2 = (uint *)((iVar8 + 0x2daU) - uVar1);
  *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar3 << uVar1 * 8;
  uVar1 = iVar8 + 0x2e1U & 3;
  puVar2 = (uint *)((iVar8 + 0x2e1U) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | (uint)uVar4 >> (3 - uVar1) * 8;
  uVar1 = iVar8 + 0x2deU & 3;
  puVar2 = (uint *)((iVar8 + 0x2deU) - uVar1);
  *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar4 << uVar1 * 8;
  *(undefined2 *)(iVar8 + 0x2e2) = uVar5;
  *(char *)(iVar8 + 0x2e4) = s_bu10_BISLPSP02020AC3ES_800ccd9c[22];
  do {
    iVar8 = iVar9 << 0x10;
    iVar9 = iVar9 + 1;
    iVar8 = iVar7 + (iVar8 >> 0xf);
    *(undefined2 *)(iVar8 + 0x2c) = 2;
    *(undefined2 *)(iVar8 + 0x30) = 2;
  } while (iVar9 * 0x10000 >> 0x10 < 2);
  return;
}



/* 800e3fcc */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_card_events_open_800e3fcc(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  func_0x800af3b8();
  uVar2 = func_0x800af328(0xf4000001,4,0x2000,0);
  *(undefined4 *)(DAT_80112df0 + 4) = uVar2;
  uVar2 = func_0x800af328(0xf4000001,0x8000,0x2000,0);
  *(undefined4 *)(DAT_80112df0 + 8) = uVar2;
  uVar2 = func_0x800af328(0xf4000001,0x100,0x2000,0);
  *(undefined4 *)(DAT_80112df0 + 0xc) = uVar2;
  uVar2 = func_0x800af328(0xf4000001,0x2000,0x2000,0);
  *(undefined4 *)(DAT_80112df0 + 0x10) = uVar2;
  uVar2 = func_0x800af328(0xf0000011,4,0x2000,0);
  *(undefined4 *)(DAT_80112df0 + 0x14) = uVar2;
  uVar2 = func_0x800af328(0xf0000011,0x8000,0x2000,0);
  *(undefined4 *)(DAT_80112df0 + 0x18) = uVar2;
  uVar2 = func_0x800af328(0xf0000011,0x100,0x2000,0);
  puVar1 = (undefined4 *)(DAT_80112df0 + 4);
  *(undefined4 *)(DAT_80112df0 + 0x1c) = uVar2;
  func_0x800af368(*puVar1);
  func_0x800af368(*(undefined4 *)(DAT_80112df0 + 8));
  func_0x800af368(*(undefined4 *)(DAT_80112df0 + 0xc));
  func_0x800af368(*(undefined4 *)(DAT_80112df0 + 0x10));
  func_0x800af368(*(undefined4 *)(DAT_80112df0 + 0x14));
  func_0x800af368(*(undefined4 *)(DAT_80112df0 + 0x18));
  func_0x800af368(*(undefined4 *)(DAT_80112df0 + 0x1c));
  func_0x800af3c8();
  return;
}



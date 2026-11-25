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
      printf(&DAT_80015284,0x10);
    }
    iVar1 = resident_get_graph_debug_800a808c();
    if (iVar1 == 2) {
                    /* WARNING: Subroutine does not return */
      printf(s__bye_bye___80010000,*param_2);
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


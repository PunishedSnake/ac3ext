
int FUN_80025178(int param_1)

{
  ushort uVar1;
  ushort uVar2;
  
  if (param_1 == 0xff) {
    FUN_8002c71c(0);
  }
  else {
    if (DAT_800bf65c == '\x1e') {
      param_1 = 4;
    }
    uVar1 = *(ushort *)(&PTR_DAT_800b2334)[param_1];
    uVar2 = FUN_8002cad0();
    if ((uVar1 & 0x7ff) != (uVar2 & 0x7ff)) {
      FUN_8002c71c(0);
      FUN_8002c8d8((&PTR_DAT_800b2334)[param_1],0,0);
    }
  }
  return param_1;
}


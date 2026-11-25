/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 801233e8 */
/* reviewed. Sets up the CD drive, locates the executable, flushes the cache and hands off through Exec. */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void loader_boot_from_cd_801233e8(void)

{
  undefined *puVar1;
  undefined4 *puVar2;
  short sVar3;
  int iVar4;
  undefined4 *puVar5;
  uint uVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  int iVar12;
  undefined auStack_40 [4];
  undefined auStack_3c [4];
  undefined auStack_38 [8];
  undefined local_30 [8];
  
  __main();
  ResetCallback();
  do {
    iVar4 = CdInit();
  } while (iVar4 == 0);
  VSync(3);
  puVar1 = auStack_40 + 3;
  uVar6 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar6) =
       *(uint *)(puVar1 + -uVar6) & -1 << (uVar6 + 1) * 8 | DAT_8012000c >> (3 - uVar6) * 8;
  auStack_40 = (undefined  [4])DAT_8012000c;
  puVar1 = auStack_3c + 3;
  uVar6 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar6) =
       *(uint *)(puVar1 + -uVar6) & -1 << (uVar6 + 1) * 8 | DAT_80120010 >> (3 - uVar6) * 8;
  auStack_3c = (undefined  [4])DAT_80120010;
  puVar1 = auStack_38 + 3;
  uVar6 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar6) =
       *(uint *)(puVar1 + -uVar6) & -1 << (uVar6 + 1) * 8 | DAT_80120014 >> (3 - uVar6) * 8;
  auStack_38._0_4_ = DAT_80120014;
  local_30[0] = 0x80;
  loader_entry_801299d4(0xe,local_30,0);
  VSync(3);
  CdSearchFile((CdlFILE *)&DAT_80194fd0,auStack_40);
  do {
    if (iGp00000000 == 1) {
      do {
        iVar4 = loader_entry_8012c528(1,iGp00000004,0x80);
      } while (iVar4 == 0);
      iGp00000000 = 2;
    }
    else if (iGp00000000 == 0) {
      do {
        iVar4 = loader_entry_801299d4(2,&DAT_80194fd0,0);
      } while (iVar4 == 0);
      iGp00000000 = 1;
    }
    else if (iGp00000000 == 2) {
      iVar4 = loader_entry_8012c628(1,0);
      if (iVar4 < 0) {
        iGp00000000 = 0;
      }
      else if (iVar4 == 0) {
        iGp00000000 = 3;
      }
    }
    else if (iGp00000000 == 3) {
      puVar2 = &DAT_80194f90;
      puVar8 = (undefined4 *)(iGp00000004 + 0x10);
      do {
        puVar7 = puVar8;
        puVar5 = puVar2;
        uVar9 = puVar7[1];
        uVar10 = puVar7[2];
        uVar11 = puVar7[3];
        *puVar5 = *puVar7;
        puVar5[1] = uVar9;
        puVar5[2] = uVar10;
        puVar5[3] = uVar11;
        puVar8 = puVar7 + 4;
        puVar2 = puVar5 + 4;
      } while (puVar8 != (undefined4 *)(iGp00000004 + 0x40));
      uVar9 = puVar7[5];
      uVar10 = puVar7[6];
      puVar5[4] = *puVar8;
      puVar5[5] = uVar9;
      puVar5[6] = uVar10;
      iGp00000000 = 4;
    }
  } while (iGp00000000 != 4);
  iGp00000000 = 0;
  do {
    if (iGp00000000 == 0) {
      DAT_80194fd2 = DAT_80194fd2 + '\x01';
      do {
        iVar4 = loader_entry_801299d4(2,&DAT_80194fd0,0);
      } while (iVar4 == 0);
      iGp00000000 = 1;
    }
    else if (iGp00000000 == 1) {
      do {
        iVar4 = loader_entry_8012c528(DAT_80194fd4 - 0x800U >> 0xb,DAT_80194f98,0x80);
      } while (iVar4 == 0);
      iGp00000000 = 2;
    }
  } while (iGp00000000 != 2);
  loader_initialize_sound_bank_80123e14(0x801957f0,0x801957f0);
  iVar4 = 0;
  loader_entry_801240e8();
  iVar12 = 0x2ef40;
  DAT_801c4710 = 1;
  _DAT_801c4714 = -0x7fe53080;
  _DAT_801c4718 = -0x7fe53010;
  _DAT_801c4720 = 0;
  _DAT_801c4724 = 0;
  _DAT_801c4728 = 0;
  _DAT_801c472c = 0;
  _DAT_801c4ed4 = 0;
  _DAT_801c4ed8 = 0;
  _DAT_801c471c = -0x7fe52ff0;
  do {
    loader_entry_80124cec(iVar12 + -0x7fe6a810,iVar4);
    iVar4 = iVar4 + 1;
    iVar12 = iVar12 + 0xfc;
  } while (iVar4 < 5);
  loader_entry_801250ec(&DAT_801c4c1c);
  loader_entry_80124e98(0x801c4e14);
  loader_entry_8012539c(0x801c4e40);
  loader_entry_80125578(0x801c4e50);
  _DAT_801c4730 = 0x93;
  _DAT_801c4732 = 0xce;
  _DAT_801c482c = _DAT_801c4734 + 0x93;
  _DAT_801c482e = 0xce;
  _DAT_801c4c1c = 0x140 - (_DAT_801c4c20 >> 1);
  _DAT_801c4c1e = 0xbf - _DAT_801c4c22;
  _DAT_801c4928 = _DAT_801c482c + _DAT_801c4830;
  _DAT_801c4a24 = _DAT_801c4928 + _DAT_801c492c;
  _DAT_801c492a = 0xce;
  _DAT_801c4a26 = 0xce;
  _DAT_801c4b22 = 0xce;
  _DAT_801c4b20 = _DAT_801c4a24 + _DAT_801c4a28;
  loader_entry_80124120(loader_entry_80123bec,0,0x801957f0,0,0);
  loader_entry_80124120(loader_entry_80125258,loader_entry_801252b4,0x801957f0,0,0);
  do {
    if (iGp00000000 == 1) {
      do {
        iVar4 = loader_entry_8012c528(DAT_80194fd4 - 0x800U >> 0xb,DAT_80194f98,0x80);
      } while (iVar4 == 0);
      iVar4 = 2;
LAB_801238ac:
      iGp00000000 = iVar4;
    }
    else if (iGp00000000 == 0) {
      DAT_80194fd2 = DAT_80194fd2 + '\x01';
      do {
        iVar4 = loader_entry_801299d4(2,&DAT_80194fd0,0);
      } while (iVar4 == 0);
      iGp00000000 = 1;
    }
    else if (iGp00000000 == 2) {
      iVar12 = loader_entry_8012c628(1,0);
      if (iVar12 < 0) {
        iGp00000000 = 0;
      }
      else {
        iVar4 = 4;
        if (iVar12 == 0) goto LAB_801238ac;
      }
    }
    if (iGp00000000 == 4) {
      _DAT_801c472c = 1;
    }
    if (_DAT_801c4714 == -0x7fe6a810) {
      _DAT_801c4714 = -0x7fe53080;
    }
    else {
      _DAT_801c4714 = -0x7fe6a810;
    }
    DAT_801c4710 = DAT_801c4710 ^ 1;
    _DAT_801c4820 = 100;
    _DAT_801c4718 = _DAT_801c4714 + 0x70;
    _DAT_801c471c = _DAT_801c4714 + 0x90;
    uVar6 = loader_entry_80124030();
    _DAT_801c4824 = (int)((uVar6 & 0xffff) * _DAT_801c4820) / 0x7fff;
    if (_DAT_801c4824 < -100) {
      _DAT_801c4824 = -100;
    }
    if (100 < _DAT_801c4824) {
      _DAT_801c4824 = 100;
    }
    uVar6 = loader_entry_80124030();
    _DAT_801c4828 = -((int)((uVar6 & 0xffff) * _DAT_801c4820) / 0x7fff);
    if (_DAT_801c4828 < -100) {
      _DAT_801c4828 = -100;
    }
    iVar12 = 1;
    iVar4 = -0x7fe6a810;
    if (100 < _DAT_801c4828) {
      _DAT_801c4828 = 100;
    }
    do {
      *(int *)(iVar4 + 0x2f130) = _DAT_801c4824;
      iVar12 = iVar12 + 1;
      *(int *)(iVar4 + 0x2f134) = _DAT_801c4828;
      iVar4 = iVar4 + 0xfc;
    } while (iVar12 < 5);
    if (_DAT_801c4720 == 1) {
      sVar3 = loader_entry_8012f048(0,(int)_DAT_801c4e62,0,0,(int)_DAT_801c4e68,(int)_DAT_801c4e66,0x7f,0x7f)
      ;
      _DAT_801c4e74 = (int)sVar3;
    }
    if (_DAT_801c4720 == 0x73) {
      sVar3 = loader_entry_8012f048(1,(int)_DAT_801c4e62,0,1,(int)_DAT_801c4e68,(int)_DAT_801c4e66,0x7f,0x7f)
      ;
      _DAT_801c4e78 = (int)sVar3;
      sVar3 = loader_entry_8012f048(2,(int)_DAT_801c4e62,0,2,(int)_DAT_801c4e68,(int)_DAT_801c4e66,0x7f,0x7f)
      ;
      _DAT_801c4e7c = (int)sVar3;
    }
    if ((_DAT_801c4728 == 1) && (_DAT_801c472c == 1)) {
      loader_entry_8012f390((int)_DAT_801c4e74);
      loader_entry_8012f390((int)_DAT_801c4e78);
      loader_entry_8012f390((int)_DAT_801c4e7c);
      loader_entry_80124060(0x801957f0);
      DAT_80194fb0 = 0x801ffff0;
      DAT_80194fb4 = 0;
      FlushCache();
      loader_entry_80125698();
      Exec((EXEC *)&DAT_80194f90,1,(char **)0x0);
      return;
    }
    loader_entry_801261b0(_DAT_801c4718,8);
    loader_entry_80124220();
    loader_entry_80124348();
    loader_entry_80125cc4(0);
    VSync(0);
    loader_entry_801264f4(_DAT_801c4714 + 0x5c);
    loader_entry_80126328(_DAT_801c4714);
    loader_entry_801262b8(_DAT_801c4718 + 0x1c);
    _DAT_801c4720 = _DAT_801c4720 + 1;
  } while( true );
}



/* 80123bec */
/* unresolved. Purpose unresolved */


void loader_entry_80123bec(int param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 + 0x2ef30) == DAT_80120000) {
    *(undefined4 *)(param_1 + 0x2f6e8) = 1;
    *(undefined4 *)(param_1 + 0x2f6e4) = 1;
  }
  iVar1 = *(int *)(param_1 + 0x2ef30);
  if (iVar1 == DAT_80120004) {
    *(undefined4 *)(param_1 + 0x2f6e8) = 1;
    *(undefined4 *)(param_1 + 0x2f6e4) = 2;
    iVar1 = *(int *)(param_1 + 0x2ef30);
  }
  if (iVar1 == DAT_80120008) {
    *(undefined4 *)(param_1 + 0x2f6e8) = 1;
    *(undefined4 *)(param_1 + 0x2f6e4) = 3;
  }
  if (*(int *)(param_1 + 0x2f6e8) == 1) {
    if (*(int *)(param_1 + 0x2f6e4) == 1) {
      loader_entry_80124188(loader_entry_80125258,loader_entry_801252b4,param_1,0,0);
      loader_entry_80124120(loader_entry_80124464,loader_entry_801249a4,param_1 + 0x2ef40,param_1,0);
      loader_entry_80124120(loader_entry_80124464,loader_entry_801249a4,param_1 + 0x2f03c,param_1,0);
      loader_entry_80124120(loader_entry_80124464,loader_entry_801249a4,param_1 + 0x2f138,param_1,0);
      loader_entry_80124120(loader_entry_80124464,loader_entry_801249a4,param_1 + 0x2f234,param_1,0);
      loader_entry_80124120(loader_entry_80124464,loader_entry_801249a4,param_1 + 0x2f330,param_1,0);
      *(undefined4 *)(param_1 + 0x2f6e8) = 0;
    }
    if (*(int *)(param_1 + 0x2f6e8) == 1) {
      if (*(int *)(param_1 + 0x2f6e4) == 2) {
        loader_entry_80124120(loader_entry_80124f40,loader_entry_80124f74,param_1 + 0x2f42c,param_1,0);
        *(undefined4 *)(param_1 + 0x2f6e8) = 0;
      }
      if ((*(int *)(param_1 + 0x2f6e8) == 1) && (*(int *)(param_1 + 0x2f6e4) == 3)) {
        loader_entry_80124120(loader_entry_801253d8,loader_entry_80125478,param_1,0,0);
        *(undefined4 *)(param_1 + 0x2f6e8) = 0;
      }
    }
  }
  return;
}



/* 80123e14 */
/* reviewed. Configures sound volumes and tick mode, opens the VAB header and waits for the bank transfer. */


void loader_initialize_sound_bank_80123e14(int param_1,int param_2)

{
  short sVar1;
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined2 local_1a;
  
  loader_entry_80125948(0);
  local_1c = 0x400;
  local_20 = 0;
  local_1e = 0;
  local_1a = 0x200;
  loader_entry_80125e48(&local_20,0xff,0xff,0xff);
  loader_entry_80125858(param_1,0,0,0x280,0x1e0);
  loader_SetDefDispEnv_8012590c(param_1 + 0x5c,0,0,0x280,0x1e0);
  loader_entry_80125858(param_1 + 0x17790,0,0,0x280,0x1e0);
  loader_SetDefDispEnv_8012590c(param_1 + 0x177ec,0,0,0x280,0x1e0);
  *(undefined *)(param_1 + 0x17) = 0;
  *(undefined *)(param_1 + 0x177a7) = 0;
  *(undefined *)(param_1 + 0x6c) = 1;
  *(undefined *)(param_1 + 0x177fc) = 1;
  *(undefined2 *)(param_1 + 100) = 0;
  *(undefined2 *)(param_1 + 0x66) = 0;
  *(undefined2 *)(param_1 + 0x177f4) = 0;
  *(undefined2 *)(param_1 + 0x177f6) = 0;
  local_20 = 0;
  local_1e = 0;
  local_1c = 0x280;
  local_1a = 0x1e0;
  loader_entry_80125e48(&local_20,0,0,0);
  loader_entry_80125cc4(0);
  *(undefined *)(param_1 + 0x18) = 1;
  *(undefined *)(param_1 + 0x19) = 0;
  *(undefined *)(param_1 + 0x1a) = 0;
  *(undefined *)(param_1 + 0x1b) = 0;
  *(undefined *)(param_1 + 0x177a8) = 1;
  *(undefined *)(param_1 + 0x177a9) = 0;
  *(undefined *)(param_1 + 0x177aa) = 0;
  *(undefined *)(param_1 + 0x177ab) = 0;
  loader_entry_80125c2c(1);
  *(short *)(param_2 + 0x2f670) = 0x7f;
  loader_entry_8012d4d8();
  SsSetTickMode(1);
  sVar1 = SsVabOpenHead(&DAT_80136618,-1);
  *(short *)(param_2 + 0x2f672) = sVar1;
  sVar1 = SsVabTransBody(&DAT_80137238,sVar1);
  if (sVar1 == *(short *)(param_2 + 0x2f672)) {
    SsVabTransCompleted(1);
    SsStart();
    sVar1 = *(short *)(param_2 + 0x2f670);
    SsSetMVol(sVar1,sVar1);
    SsSetSerialAttr('\0','\0','\x01');
    SsSetSerialVol('\0',0x7f,0x7f);
    *(undefined2 *)(param_2 + 0x2f674) = 0;
    *(undefined2 *)(param_2 + 0x2f676) = 0;
    *(undefined2 *)(param_2 + 0x2f678) = 0x40;
    *(undefined2 *)(param_2 + 0x2f67a) = 0x40;
  }
  return;
}



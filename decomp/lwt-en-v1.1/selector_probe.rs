use psx_core::{
    cpu::Cpu,
    mmu::bus::{Bus8, Bus16, Bus32},
};
fn main() {
    let inputs: Vec<_> = std::env::args().skip(1).collect();
    assert_eq!(inputs.len(), 2, "supply JP and LWT ACE3.BIN");
    for (file, lwt) in [(&inputs[0], false), (&inputs[1], true)] {
        let b = std::fs::read(file).unwrap();
        let mut cpu = Cpu::new();
        cpu.mmu.load(0x80010000, &b[0x800..]);
        for index in 0..256u32 {
            cpu.mmu
                .write_u32(0x800b2334 + 4 * index, 0x80130000 + 4 * index);
        }
        let mut count = 0;
        for cmd in [0x37, 0x38] {
            for state in [29u8, 30, 31] {
                for selector in 0..256u32 {
                    for matched in [false, true] {
                        let effective = if cmd == 0x37 && lwt && state == 30 && selector != 255 {
                            4
                        } else {
                            selector
                        };
                        let entry = 0x80130000 + 4 * effective;
                        cpu.mmu.write_u8(0x800bf65c, state);
                        cpu.mmu.write_u16(entry, 0xf8ab);
                        cpu.registers[4] = selector;
                        cpu.registers[29] = 0x801f0000;
                        let call = if cmd == 0x37 { 0x80055a3c } else { 0x80055a50 };
                        cpu.pc = call;
                        let queue = 0x80150000;
                        cpu.registers[28] = 0x80160000;
                        cpu.mmu.write_u32(0x80160048, queue);
                        cpu.mmu.write_u32(queue, 0);
                        cpu.mmu.write_u32(queue + 4, 0);
                        cpu.mmu.write_u32(queue + 8, 0);
                        cpu.mmu
                            .write_u32(queue + 0x174, if matched { 0x88ab } else { 0x8801 });
                        let mut calls = vec![];
                        let mut target = false;
                        for _ in 0..300 {
                            if cpu.pc == call + 8 {
                                break;
                            }
                            if cpu.pc
                                == if cmd == 0x37 && lwt {
                                    0x80025178
                                } else {
                                    0x8005697c
                                }
                            {
                                target = true
                            }
                            match cpu.pc {
                                0x8002cad0 => calls.push(1),
                                0x8002c71c => calls.push(2),
                                0x8002c8d8 => calls.push(3),
                                _ => {}
                            }
                            cpu.tick().unwrap();
                        }
                        assert!(target);
                        assert_eq!(cpu.pc, call + 8);
                        assert_eq!(cpu.registers[2], effective);
                        assert_eq!(
                            calls,
                            if selector == 255 {
                                vec![2]
                            } else if matched {
                                vec![1]
                            } else {
                                vec![1, 2, 3]
                            }
                        );
                        let enqueued = selector != 255 && !matched;
                        assert_eq!(cpu.mmu.read_u32(queue + 4), u32::from(enqueued));
                        if enqueued {
                            assert_eq!(cpu.mmu.read_u8(queue + 8), 3);
                            assert_eq!(cpu.mmu.read_u32(queue + 12), entry);
                        }
                        count += 1;
                    }
                }
            }
        }
        println!("{file}: {count} passed");
    }
}

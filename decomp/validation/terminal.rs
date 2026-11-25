use psx_core::{
    cpu::Cpu,
    mmu::bus::{Bus8, Bus32},
};
fn main() {
    for path in std::env::args().skip(1) {
        let mut c = Cpu::new();
        c.mmu.load(0x800cbfe8, &std::fs::read(&path).unwrap());
        let base = 0x80140000;
        c.mmu.write_u32(0x800d1544, base);
        let mut count = 0;
        for addr in [
            0x800cdefc, 0x800cdf38, 0x800cdf88, 0x800cdfdc, 0x800cdfec, 0x800ce040, 0x800ce070,
            0x800ce0c0, 0x800ce154, 0x800ce218,
        ] {
            for x in [0, 1, 42, 43] {
                for y in [0, 1, 23, 24] {
                    for val in [0, 1, 2, 8, 10, 13, 31, 32, 65, 255] {
                        let mut m = (0..0x468).map(|n| (n * 19 + val) as u8).collect::<Vec<_>>();
                        m[0x450] = x;
                        m[0x451] = y;
                        c.mmu.load(base, &m);
                        let line = |m: &mut Vec<u8>| {
                            m[0x450] = 0;
                            if m[0x451] < 24 {
                                m[0x451] += 1
                            } else {
                                m.copy_within(48..1104, 4);
                                m[1060..1104].fill(0)
                            }
                        };
                        let left = |m: &mut Vec<u8>| {
                            if m[0x450] > 0 {
                                m[0x450] -= 1
                            } else if m[0x451] > 0 {
                                m[0x451] -= 1;
                                m[0x450] = 43
                            }
                        };
                        let put = |m: &mut Vec<u8>, b: u8| {
                            let i = 4 + m[0x451] as usize * 44 + m[0x450] as usize;
                            m[i] = b;
                            m[0x450] += 1;
                            if m[0x450] == 44 {
                                line(m)
                            }
                        };
                        let ctrl = |m: &mut Vec<u8>, v: u8| match v {
                            1 | 2 => m[0x452] = v,
                            8 => {
                                left(m);
                                put(m, 32);
                                m[0x453] = 0;
                                left(m)
                            }
                            10 => line(m),
                            13 => m[0x450] = 0,
                            _ => {}
                        };
                        c.registers[4] = val as u32;
                        c.registers[5] = (val - 9) as u32;
                        match addr {
                            0x800cdefc => {
                                m[4..1104].fill(0);
                                m[0x450] = 0;
                                m[0x451] = 0
                            }
                            0x800cdf38 => {
                                m.copy_within(48..1104, 4);
                                m[1060..1104].fill(0)
                            }
                            0x800cdf88 => line(&mut m),
                            0x800cdfdc => m[0x450] = 0,
                            0x800cdfec => left(&mut m),
                            0x800ce040 => ctrl(&mut m, 8),
                            0x800ce070 => {
                                m[0x450] = val.clamp(0, 43) as u8;
                                m[0x451] = (val - 9).clamp(0, 24) as u8
                            }
                            0x800ce0c0 => ctrl(&mut m, val as u8),
                            0x800ce154 => {
                                if val < 32 {
                                    ctrl(&mut m, val as u8)
                                } else {
                                    put(&mut m, val as u8);
                                    m[0x453] = 0
                                }
                            }
                            _ => {
                                let bytes = [65, val as u8, 66, 0];
                                c.registers[4] = 0x80160000;
                                c.mmu.load(0x80160000, &bytes);
                                for b in bytes {
                                    if b == 0 {
                                        break;
                                    }
                                    if b < 32 {
                                        ctrl(&mut m, b)
                                    } else {
                                        put(&mut m, b)
                                    }
                                }
                            }
                        }
                        c.pc = addr;
                        c.registers[29] = 0x801f0000;
                        c.registers[31] = 0x801ff000;
                        for _ in 0..20000 {
                            if c.pc == 0x801ff000 {
                                break;
                            }
                            if c.pc == 0x8002dbe0 {
                                assert_eq!(c.registers[4], 63);
                                c.pc = c.registers[31];
                                continue;
                            }
                            c.tick().unwrap();
                        }
                        assert_eq!(c.pc, 0x801ff000);
                        for (i, b) in m.iter().enumerate() {
                            assert_eq!(
                                c.mmu.read_u8(base + i as u32),
                                *b,
                                "{addr:x} {x} {y} {val} +{i:x}"
                            );
                        }
                        count += 1;
                    }
                }
            }
        }
        println!("{path}: {count} passed");
    }
}

use psx_core::{cpu::Cpu, mmu::bus::Bus32};
fn main() {
    let image = std::fs::read(std::env::args().nth(1).unwrap()).unwrap();
    let mut c = Cpu::new();
    c.mmu.load(0x80010000, &image[2048..]);
    for seed in 0..64u32 {
        c.pc = 0x80025f68;
        c.registers[28] = 0x800bcb74;
        c.registers[29] = 0x801f0000;
        c.registers[31] = 0x801ff000;
        c.mmu.write_u32(0x800bce60, 0);
        let flags = seed.wrapping_mul(0x1020408);
        c.mmu.write_u32(0x80140120, flags);
        c.mmu.write_u32(0x80141120, !flags);
        for _ in 0..512 {
            let pc = c.pc;
            match pc {
                0x800257e8 | 0x80028bc0 | 0x80025b00 | 0x80025ddc | 0x80025e38 | 0x8002bcd8
                | 0x80025ea0 | 0x8002d75c | 0x8002cbcc | 0x8002d880 | 0x801ff000 => {
                    let a = match pc {
                        0x80028bc0 | 0x8002d880 => c.registers[4],
                        0x801ff000 => c.registers[2],
                        _ => 0,
                    };
                    let id = if pc == 0x801ff000 { u32::MAX } else { pc };
                    println!(
                        "{id:08x} {a:08x} {:08x} {:08x}",
                        c.mmu.read_u32(0x80140120),
                        c.mmu.read_u32(0x80141120)
                    );
                    match pc {
                        0x800257e8 => c.mmu.write_u32(0x800bce60, 0x80140000),
                        0x80028bc0 if seed & 1 == 1 => c.mmu.write_u32(0x800bce60, 0x80141000),
                        0x8002d880 => c.registers[2] = seed ^ 0xa5a50000,
                        0x801ff000 => break,
                        _ => {}
                    }
                    c.pc = c.registers[31];
                }
                _ => {
                    c.tick().unwrap();
                }
            }
        }
        assert_eq!(c.pc, 0x801ff000);
    }
}

use psx_core::{
    cpu::Cpu,
    mmu::bus::{Bus8, Bus32},
};
fn main() {
    let args: Vec<_> = std::env::args().collect();
    let lwt = match args[1].as_str() {
        "jp" => false,
        "lwt" => true,
        _ => panic!("expected jp or lwt"),
    };
    let mut c = Cpu::new();
    c.mmu
        .load(0x80010000, &std::fs::read(&args[2]).unwrap()[2048..]);
    c.mmu.load(0x800cbfe8, &std::fs::read(&args[3]).unwrap());
    let base = 0x80180000;
    c.mmu.write_u32(0x800d1544, base);
    for i in 0..332u32 {
        let ptr = c.mmu.read_u32(0x800d0fc4 + 4 * i);
        assert!(ptr != 0);
        let mut msg = vec![];
        for n in 0..256 {
            let b = c.mmu.read_u8(ptr + n);
            if b == 0 {
                break;
            }
            assert!(b >= 32);
            msg.push(b);
        }
        let suffix = match (lwt, i) {
            (false, 0..10) => ":especial data",
            (false, 10..83) => ":special data",
            (false, 83..104) => ":parameter",
            (false, _) => ":subsystem",
            (true, 0..83) => ": special data",
            (true, 83..104) => ": parameter",
            (true, _) => ": subsystem",
        };
        msg.extend_from_slice(suffix.as_bytes());
        msg.extend_from_slice(b" purged");
        c.mmu.load(base, &[0; 0x464]);
        c.registers[4] = i;
        c.registers[29] = 0x801f0000;
        c.registers[31] = 0x801ff000;
        c.pc = 0x800ce2e4;
        for _ in 0..30000 {
            if c.pc == 0x801ff000 {
                break;
            }
            c.tick().unwrap();
        }
        assert_eq!(c.pc, 0x801ff000);
        assert_eq!(c.registers[2], u32::from(i == 331));
        assert_eq!(c.mmu.read_u8(base + 0x451), 1 + (msg.len() / 44) as u8);
        assert_eq!(c.mmu.read_u8(base + 0x450), (msg.len() % 44) as u8);
        for n in 0..1100 {
            assert_eq!(
                c.mmu.read_u8(base + 4 + n),
                if n >= 44 {
                    *msg.get((n - 44) as usize).unwrap_or(&0)
                } else {
                    0
                },
                "index {i} offset {n}"
            );
        }
    }
    println!("332 purge messages passed ({})", args[1]);
}

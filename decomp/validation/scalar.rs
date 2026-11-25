use psx_core::cpu::Cpu;
use std::path::PathBuf;
fn main() {
    let dir = PathBuf::from(std::env::args().nth(1).expect("case directory"));
    let mut cpu = Cpu::new();
    let mut last = "";
    let mut failed = 0;
    let mut ok = 0;
    use psx_core::mmu::bus::Bus32;
    if std::env::args().nth(2).as_deref() == Some("frame") {
        for off in (0..4096).step_by(4) {
            cpu.mmu.write_u32(0x801f0000 + off, 0x801ff000);
        }
    }
    let vectors = std::fs::read_to_string(dir.join("vectors")).unwrap();
    for l in vectors.lines() {
        let mut fields = l.split_whitespace();
        let name = fields.next().unwrap();
        let v: Vec<u32> = fields.map(|x| x.parse().unwrap()).collect();
        if last != name {
            cpu.mmu.load(v[0], &std::fs::read(dir.join(name)).unwrap());
            last = name;
        }
        cpu.pc = v[1];
        cpu.delay_slot = None;
        cpu.load_delay = None;
        cpu.load_delay_pending = false;
        cpu.registers = [0x5a5a5a5a; 32];
        cpu.registers[0] = 0;
        cpu.registers[4..8].copy_from_slice(&v[2..6]);
        cpu.registers[29] = 0x801f0000;
        cpu.registers[31] = 0x801ff000;
        for _ in 0..64 {
            if cpu.pc == 0x801ff000 {
                break;
            }
            if cpu.tick().is_err() {
                break;
            }
        }
        if cpu.pc != 0x801ff000 || cpu.registers[2] & v[6] != v[7] {
            failed += 1;
            println!("FAIL {name} {:08x}", v[1]);
        } else {
            ok += 1
        }
    }
    println!("matched {ok} failed {failed}");
    if failed > 0 {
        std::process::exit(1)
    }
}

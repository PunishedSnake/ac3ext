// node tools/ace_marks.cjs <extracted EMBLEMS> <planes EU+JAP> > game/logic/guest_marks.h
// Offline conversion. ImageMagick supplies raw RGBA. No images needed at runtime.
const {join} = require('node:path');
const {execFileSync} = require('node:child_process');
const [guest, factory] = process.argv.slice(2);
const sources = [
    ['CIPHER PIXY', 'Official_Galm_Team_Emblem.webp', '100919 FFB836 EE1234'],
    ['GRABACR_1', 'Grabacr_Squadron_Emblem.webp', '262522 FCEC77 A39D82'],
    ['ZOE', 'Z.O.E._Project_02_Emblem_Icon.webp', '070707 FFFFFF A8A8AA', '124x124+28+25'],
    ['ARCHANGE WIT', 'Sol_Squadron_Emblem.webp', '25191D F7DFB4 D5A334'],
    ['YELLOW_13', 'Yellow_Squadron_Emblem.webp', '17171B F5F5E9 E8AE00'],
    ['MOBIUS_1', 'Official_Mobius_Squadron_Emblem.png', '25353A FFFFFF 0796C6'],
    ['OFNIR_1', 'Ofnir_emblem.webp', '43263D FFFFFF A22E50'],
    ['PASTERNAK', 'Strigon_Team_Emblem.webp', '0F0A07 F9D23C C20D12'],
    ['HUGIN', 'Erusean_Air_Force_AC7_Emblem_Crop.webp', 'DF4919 FA6825 C94010'],
    ['ARES SELENE', 'LuxLunae22nd.webp', '0D0B06 C5B465 817335'],
    ['TRIGGER', 'Trigger_Personal_Emblem.webp', '272326 FFFFFF EAA219'],
    ['BLAZE', 'Official_Razgriz_Squadron_Emblem.webp', '382420 FFF8DE A93416'],
    ['GR', 'F-22C (GR).bmp', '677376 A0A2A2 7B858A', '28x19+55+27'],
    ['UPEO', 'Su-37 (UPEO).bmp', '606060 767676 515151', '32x28+72+153'],
    ['NEUCOM', 'R-311.bmp', 'AE2C23 D2C8C7 A35430', '22x18+190+76'],
    ['OUROBOROS', 'R-103 (O).bmp', '162D3A A0ADAD 546977', '22x19+41+10']
];

console.log(`/* Converted by tools/ace_marks.cjs. Rows run from nose to tail. */
typedef struct {
    const char *name;
    u32 ink[3];
    u8 pixels[247];  /* 23, 17, 11, 7 square. Four 2-bit indices per byte. */
} WingMark;

static const WingMark k_wing_marks[] = {`);
for (const [names, file, palette, crop] of sources) {
    if (names === 'GR') console.log('};\n\nstatic const WingMark k_factory_marks[] = {');
    const path = join(file.endsWith('.bmp') ? factory : guest, file);
    const [w,h] = (crop || execFileSync('identify',['-format','%wx%h',path]).toString()).split('+')[0].split('x').map(Number);
    const data = execFileSync('convert',[path, ...(crop ? ['-crop',crop,'+repage'] : []),'-depth','8','rgba:-'], {maxBuffer: 8<<20});
    if (data.length !== w*h*4) throw Error(path);
    const inks = palette.split(' ');
    const colors = inks.map(hex => [...Buffer.from(hex,'hex')]);
    // Clear the matte of opaque references before sampling the three ink masks.
    const mask = new Uint8Array(w*h);
    for (let i=0; i<w*h; i++) {
        const [r,g,b,a] = data.subarray(i*4,i*4+4);
        if (a<100 || (names==='GR' && r<=102) || (names==='UPEO' && r>=125) ||
            (names==='NEUCOM' && r<=g+17 && !(r>=169 && g<191)) ||
            (names==='OUROBOROS' && b<=r+6 && g<75) ||
            (names==='OFNIR_1' && b-r>18 && r<=g) ||
            (names==='ZOE' && Math.hypot(i%w+.5-w/2,Math.floor(i/w)+.5-h/2)>w/2)) continue;
        const d = colors.map(([x,y,z]) => (x-r)**2+(y-g)**2+(z-b)**2);
        mask[i] = d.indexOf(Math.min(...d))+1;
    }
    function stamp(n) {
        const by = Math.max(w,h)/n;
        const pixels=[];
        for (let j=0;j<n;j++) {
            for (let i=0;i<n;i++) {
                const scores=[0,0,0,0];
                for (let v=0;v<16;v++) for (let u=0;u<16;u++) {
                    const x=Math.floor(w/2+(i+(u+.5)/16-n/2)*by);
                    const y=Math.floor(h/2+(j+(v+.5)/16-n/2)*by);
                    scores[x<0||y<0||x>=w||y>=h ? 0 : mask[x+y*w]]++;
                }
                // Strengthen white strokes of the ZOE wordmark and ring.
                if (names==='ZOE') scores[2]*=2.8;
                if (names==='OFNIR_1') scores[3]*=1.6;
                if (names==="GR" || names==="UPEO" || names==="OFNIR_1") scores[0]*=.30;
                else scores[0]*=.55;
                if (names==="GRABACR_1") scores[2]*=1.85;
                if (names==="CIPHER PIXY" || names==="ARCHANGE WIT") scores[1]*=1.24;
                pixels.push(scores.indexOf(Math.max(...scores)));
            }
        }
        return pixels;
    }
    const pixels = [23,17,11,7].flatMap(stamp);
    const bytes = [];
    for (let k=0;k<pixels.length;k+=4)
        bytes.push('0x'+pixels.slice(k,k+4).reduceRight((v,x)=>v*4+x,0).toString(16).padStart(2,'0'));
    const lines = [];
    while (bytes.length) lines.push(bytes.splice(0,16).join(', '));
    for (const name of names.split(' ')) console.log('    { "'+name.replaceAll('_',' ')+'", { 0x'+inks.join(', 0x')+' },\n      { '+lines.join(',\n        ')+' } },');
}
console.log('};');

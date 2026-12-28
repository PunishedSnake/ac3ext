// node tools/ace_marks.cjs <extracted EMBLEMS> <planes EU+JAP> > game/logic/guest_marks.h
// Offline conversion. ImageMagick supplies raw RGBA. No images needed at runtime.
const {join} = require('node:path');
const {execFileSync} = require('node:child_process');
const [guest, factory] = process.argv.slice(2);
const sources = [
    // Source colours select the masks. The final column, where present, is
    // the smaller AC3 paint palette (muted colours or a low-visibility stencil).
    ['GALM', 'Official_Galm_Team_Emblem.webp', '100919 FFB836 EE1234', null, '271E2B D9A763 B43237'],
    ['USTIO', 'AC7_Republic_of_Ustio_Emblem_Hangar.webp', '110E19 FFFFFF C42120', '450x251+0+100', '242533 E6E6DF B63736'],
    ['GRABACR', 'Grabacr_Squadron_Emblem.webp', '262522 FCEC77 A39D82'],
    ['SOL', 'Sol_Squadron_Emblem.webp', '25191D F7DFB4 D5A334', null, '352627 D8C8A9 C2953B'],
    ['ERUSEA', 'Erusean_Air_Force_AC7_Emblem_Crop.webp', 'DF4919 FA6825 C94010', null, 'DADEDA DADEDA DADEDA'],
    ['YELLOW', 'Yellow_Squadron_Emblem.webp', '17171B F5F5E9 E8AE00', null, '262829 DBDDD3 D8AC30'],
    ['MOBIUS', 'Official_Mobius_Squadron_Emblem.png', '25353A FFFFFF 0796C6', null, '263641 D7DEDD 397D9B'],
    ['ISAF', 'ISAF_Wallpaper_800x600.webp', 'FFFFFF FFFFFF FFFFFF', '268x320+266+98', 'CED5D5 CED5D5 CED5D5'],
    ['OFNIR', 'Ofnir_emblem.webp', '43263D FFFFFF A22E50'],
    ['STRIGON', 'Strigon_Team_Emblem.webp', '0F0A07 F9D23C C20D12', null, '211D1B CCB161 9F2930'],
    ['LUX22', 'LuxLunae22nd.webp', '0D0B06 C5B465 817335'],
    ['STRIKES', '8w2egfjvkng21.png', 'FFFFFF FFFFFF FFFFFF', null, 'E1E5E8 E1E5E8 E1E5E8'],
    ['RAZGRIZ', 'Official_Razgriz_Squadron_Emblem.webp', '382420 FFF8DE A93416', null, '452624 DDD7BD A13D2B'],
    ['GR', 'F-22C (GR).bmp', '677376 A0A2A2 7B858A', '28x19+55+27'],
    ['UPEO', 'Su-37 (UPEO).bmp', '606060 767676 515151', '32x28+72+153'],
    ['NEUCOM', 'R-311.bmp', 'AE2C23 D2C8C7 A35430', '22x18+190+76'],
    ['OUROBOROS', 'R-103 (O).bmp', '162D3A A0ADAD 546977', '22x19+41+10']
];

console.log(`/* Converted by tools/ace_marks.cjs. Packed row-major, two bits per pixel. */
typedef struct {
    const char *name;
    u32 ink[3];
    u8 pixels[247];  /* 23, 17, 11, 7 square. Four 2-bit indices per byte. */
} WingMark;

typedef struct { u32 ink[3]; u8 pixels[95]; } Insignia; /* 15, 9, 7, 5 */
enum { BADGE_NONE, ${sources.filter(s=>!s[1].endsWith('.bmp')).map(s=>'BADGE_'+s[0]).join(', ')} };
static const Insignia k_badges[] = {`);
for (const [names, file, palette, crop, paint] of sources) {
    if (names === 'GR') console.log('};\n\nstatic const WingMark k_factory_marks[] = {');
    const local = file.endsWith('.bmp');
    const path = join(local ? factory : guest, file);
    const [w,h] = (crop || execFileSync('identify',['-format','%wx%h',path]).toString()).split('+')[0].split('x').map(Number);
    const data = execFileSync('convert',[path, ...(crop ? ['-crop',crop,'+repage'] : []),'-depth','8','rgba:-'], {maxBuffer: 24<<20});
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
            (names==='OFNIR' && b-r>18 && r<=g) ||
            (names==='ISAF' && r<153)) continue;
        // The Ustio photo has a dark hangar behind the white triangle.
        if (names==='USTIO' && r<150 && Math.abs(i%w-w/2)>Math.floor(i/w)*.56) continue;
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
                    // Keep a gap between the three narrow claw strokes at fin scale.
                    const y=Math.floor(h/2+(j+(v+.5)/16-n/2)*by/(names==="STRIKES" ? 1.66 : 1));
                    scores[x<0||y<0||x>=w||y>=h ? 0 : mask[x+y*w]]++;
                }
                if (names==="USTIO") scores[3]*=1.5;
                if (names==="STRIKES") scores[0]*=1.94;
                if (names==="GRABACR") scores[1]*=1.7;
                if (names==='ISAF') scores[0]*=.36;
                if (names==='OFNIR') scores[3]*=1.6;
                if (names==="GR" || names==="UPEO" || names==="OFNIR") scores[0]*=.30;
                else scores[0]*=.55;
                if (names==="GRABACR") scores[2]*=1.85;
                if (names==="GALM" || names==="SOL") scores[1]*=1.24;
                pixels.push(scores.indexOf(Math.max(...scores)));
            }
        }
        return pixels;
    }
    const pixels = (local ? [23,17,11,7] : [15,9,7,5]).flatMap(stamp);
    const bytes = [];
    for (let k=0;k<pixels.length;k+=4)
        bytes.push('0x'+pixels.slice(k,k+4).reduceRight((v,x)=>v*4+x,0).toString(16).padStart(2,'0'));
    const lines = [];
    while (bytes.length) lines.push(bytes.splice(0,16).join(', '));
    const prefix = local ? '    { "' + names + '", ' : '    [BADGE_' + names + '] = { ';
    const out = paint ? paint.split(' ') : inks;
    console.log(prefix+'{ 0x'+out.join(', 0x')+' },\n      { '+lines.join(',\n        ')+' } },');
}
console.log('};');

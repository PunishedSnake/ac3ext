// Original low-poly UPEO Fulcrum SS. Model axes: span, nose, dorsal.
function browserAssets() {
  const triangles = [];
  const pearl = [102,110,117], underside = [52,63,77], navy = [27,47,69];
  const glass = [31,71,89], orange = [127,61,22];
  function face(a,b,c,color) { triangles.push([a,b,c,color]); }
  function plate(a,b,c,color) {
    face(a,b,c,color);
    face(c,b,a,color);
  }
  // Faceted hull sections, paired engines and raised canopy.
  function hull(cx, sections, top, bottom) {
    const rings = sections.map(([y,r,h,z]) =>
      [[cx+r,y,z],[cx,y,z+h],[cx-r,y,z],[cx,y,z-h]]);
    for (let i=1; i<rings.length; i++) {
      for (let j=0; j<4; j++) {
        const k=(j+1)%4, p=rings[i-1], q=rings[i], color=j<2?top:bottom;
        face(p[j],q[j],q[k],color);
        face(p[j],q[k],p[k],color);
      }
    }
    for (const [ring,reverse] of [[rings[0],false],[rings.at(-1),true]]) {
      for (const ids of [[0,1,2],[0,2,3]]) {
        const [a,b,c]=ids.map(i=>ring[i]);
        face(a,reverse?c:b,reverse?b:c,bottom);
      }
    }
  }
  hull(0,[[-.72,.17,.09,0],[-.15,.23,.14,0],[.49,.15,.12,0],[1.03,.012,.012,0]],pearl,underside);
  hull(0,[[.08,.045,.015,.13],[.31,.105,.08,.14],[.53,.035,.02,.11]],glass,navy);
  for (const side of [-1,1]) {
    const p=(x,y,z)=>[x*side,y,z];
    hull(.15*side,[[-.87,.075,.07,-.035],[-.72,.095,.09,-.035],[.18,.085,.065,-.045]],underside,navy);
    const root=p(.11,.38,0), tip=p(.77,-.34,0), rear=p(.67,-.47,0), base=p(.12,-.37,0);
    plate(root,tip,rear,pearl); plate(root,rear,base,pearl);
    plate(p(.54,-.10,.008),p(.61,-.18,.008),p(.46,-.28,.008),orange);
    plate(p(.51,-.14,.012),p(.56,-.19,.012),p(.49,-.22,.012),navy);
    plate(p(.12,-.48,.02),p(.46,-.83,.02),p(.13,-.75,.02),pearl);
    plate(p(.15,-.35,.05),p(.24,-.74,.39),p(.19,-.82,.07),navy);
    plate(p(.22,-.68,.31),p(.242,-.74,.39),p(.23,-.76,.31),orange);
  }
  // Bank and pitch together so the dorsal silhouette reads in the front view.
  function pose([x,y,z]) {
    const u=.94*x+.342*y, v=-.342*x+.94*y;
    return [u,-.87*v+.49*z,-.49*v-.87*z];
  }
  const bytes=[];
  const u16=n=>bytes.push(n&255,(n>>8)&255);
  const u32=n=>{u16(n);u16(n>>>16);};
  const f32=n=>{const b=new DataView(new ArrayBuffer(4));b.setFloat32(0,n,true);for(let i=0;i<4;i++)bytes.push(b.getUint8(i));};
  [0x10000,1,7,0x3f800000,triangles.length*3].forEach(u32);
  for (const [a,b,c,color] of triangles) {
    const points=[a,b,c].map(pose);
    const [v,w]=points.slice(1).map(p=>p.map((x,i)=>x-points[0][i]));
    const n=[v[1]*w[2]-v[2]*w[1],v[2]*w[0]-v[0]*w[2],v[0]*w[1]-v[1]*w[0]];
    const len=Math.hypot(...n);
    if (!len) throw Error("degenerate triangle");
    for(const point of points){
      point.forEach(x=>u16(Math.round(x*4096))); u16(0);
      n.forEach(x=>u16(Math.round(x/len*4096))); u16(0);
      u16(2048);u16(2048);bytes.push(...color,128);
    }
  }
  u32(1);u32(1);f32(1);u32(0);u32(1);
  u32(0);u32(1);f32(0);f32(1);
  for(let i=0;i<128*128;i++)u16(0xffff);
  const icon=Uint8Array.from(bytes);
  const sys=new Uint8Array(964), view=new DataView(sys.buffer);
  const ascii=(off,str)=>Array.from(str).forEach((c,i)=>sys[off+i]=c.charCodeAt(0));
  ascii(0,"PS2D");view.setUint32(12,64,true);
  [[8,16,33],[19,46,65],[6,13,28],[9,26,45]].flatMap(c=>[...c,0]).forEach((v,i)=>view.setUint32(16+4*i,v,true));
  [[-.5,-.6,-.6,0],[.8,-.2,.4,0],[0,.8,-.4,0],[.8,.8,.8,0],[.4,.48,.55,0],[.3,.3,.35,0],[.5,.5,.5,0]].flat().forEach((v,i)=>view.setFloat32(80+i*4,v,true));
  // Full-width Shift-JIS Latin title for the console Browser.
  const title="ACE COMBAT 3ELECTROSPHERE";
  let offset=192;
  for(const ch of title){
    const code=ch===" "?0x8140:ch==="3"?0x8252:0x8260+ch.charCodeAt(0)-65;
    sys[offset++]=code>>8;sys[offset++]=code&255;
  }
  view.setUint16(6,24,true);
  for(const at of [260,324,388])ascii(at,"upeo.icn");
  return {icon,sys};
}

import { writeFileSync } from 'node:fs';
const {icon,sys} = browserAssets();
writeFileSync('game/assets/card/upeo.icn',icon);
writeFileSync('game/assets/card/icon.sys',sys);

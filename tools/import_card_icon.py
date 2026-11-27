"""Convert a single indexed VRML mesh and BMP atlas to a static PS2 Browser icon.

Usage: python tools/import_card_icon.py MiG-33.wrl MiG-33.bmp candidate.icn
Requires Pillow. Inspect the generated icon before replacing the shipped asset.
Axes refer to source coordinates: the default assumes Y up and nose toward -Z.
"""
import argparse
import math
import re
import struct
from pathlib import Path

from PIL import Image


def field(scene, name, required=True):
    blocks = re.findall(r'\b(?:' + name + r')\s*\[([^\]]*)\]', scene)
    if not blocks and not required:
        return None
    if len(blocks) != 1:
        raise ValueError(f'Expected one {name} array, found {len(blocks)}')
    return blocks[0].replace(',', ' ').split()


def points(scene, node, width):
    matches = re.findall(r'\b(?:' + node + r')\s*\{([^{}]*)\}', scene)
    if len(matches) != 1:
        raise ValueError(f'Expected one explicit {node} node')
    values = list(map(float, field(matches[0], 'point')))
    if not values or len(values) % width or not all(map(math.isfinite, values)):
        raise ValueError(f'Invalid {node} coordinates')
    return list(zip(*[iter(values)] * width))


def faces(values):
    result, face = [], []
    for index in map(int, values):
        if index == -1:
            if len(face) < 3:
                raise ValueError('Face has fewer than three vertices')
            result.append(face)
            face = []
        elif index < 0:
            raise ValueError('Invalid negative index')
        else:
            face.append(index)
    if face:
        if len(face) < 3:
            raise ValueError('Incomplete final face')
        result.append(face)
    return result


def axis(name):
    return 'xyz'.index(name[-1]), -1 if name.startswith('-') else 1


def build(args):
    scene = re.sub(r'#[^\n]*', '', args.mesh.read_text(encoding='utf-8-sig'))
    if re.search(r'\b(?:translation|rotation|scaleFactor|scaleOrientation|scale|matrix|center)\s+[-+.\d]', scene):
        raise ValueError('Bake scene transforms before conversion')
    # VRML lists LOD children nearest first. Their shapes share one atlas.
    levels = re.split(r'\bDEF\s+LOD\d+\s+Group\s*\{', scene)
    level = levels[1] if len(levels) > 1 else scene
    shapes = re.split(r'\bIndexedFaceSet\s*\{', level)[1:]
    xyz, uv, polygons, texfaces = [], [], [], []
    for shape in shapes:
        vertices = points(shape, 'Coordinate3|Coordinate', 3)
        coords = points(shape, 'TextureCoordinate2|TextureCoordinate', 2)
        mesh_faces = faces(field(shape, 'coordIndex'))
        indices = field(shape, 'texCoordIndex|textureCoordIndex', False)
        uv_faces = faces(indices) if indices and indices != ['-1'] else mesh_faces
        if [len(f) for f in mesh_faces] != [len(f) for f in uv_faces]:
            raise ValueError('Geometry and UV face boundaries differ')
        if any(max(f) >= len(vertices) for f in mesh_faces) or any(max(f) >= len(coords) for f in uv_faces):
            raise ValueError('Shape index outside source array')
        polygons.extend([[i + len(xyz) for i in f] for f in mesh_faces])
        texfaces.extend([[i + len(uv) for i in f] for f in uv_faces])
        xyz.extend(vertices)
        uv.extend(coords)
    up, us = axis(args.up)
    nose, ns = axis(args.nose)
    if up == nose:
        raise ValueError('Up and nose must be different axes')
    right = 3 - up - nose
    sign = us * ns * (1 if (nose - up) % 3 == 2 else -1)
    posed = []
    for p in xyz:
        x, y, z = sign*p[right], ns*p[nose], us*p[up]
        screen_y = -.97*y-.243*z
        posed.append((.94*x-.342*screen_y, .342*x+.94*screen_y, .243*y-.97*z))
    bounds = [(min(v), max(v)) for v in zip(*posed)]
    span = max(b-a for a,b in bounds)
    if not span:
        raise ValueError('Empty geometry bounds')
    centered = [tuple((v-(a+b)/2)*2/span for v,(a,b) in zip(p,bounds)) for p in posed]
    vertices = bytearray()
    for poly, tex in zip(polygons, texfaces):
        if max(poly) >= len(xyz) or max(tex) >= len(uv):
            raise ValueError('Index outside source array')
        for j in range(1,len(poly)-1):
            corners = (0,j,j+1)
            a,b,c = (centered[poly[k]] for k in corners)
            v = [q-p for p,q in zip(a,b)]
            w = [q-p for p,q in zip(a,c)]
            n = [v[(i+1)%3]*w[(i+2)%3]-v[(i+2)%3]*w[(i+1)%3] for i in range(3)]
            length = math.hypot(*n)
            if not length:
                continue
            normal = [round(x*4096/length) for x in n]
            for k in corners:
                u,t = uv[tex[k]]
                if not (0 <= u <= 1 and 0 <= t <= 1):
                    raise ValueError('Atlas requires wrapped UVs; bake UVs first')
                vertices.extend(struct.pack('<4h4h2H4B', *[round(x*4096) for x in centered[poly[k]]],
                    0, *normal, 0, round(u*4095), round((1-t)*4095), 128,128,128,128))
    if not vertices:
        raise ValueError('No triangles')
    header = struct.pack('<5I',65536,1,7,0x3f800000,len(vertices)//24)
    animation = struct.pack('<IIfIIIIff',1,1,1.0,0,1,0,1,0.0,1.0)
    with Image.open(args.texture) as source:
        atlas = source.convert('RGB').resize((128,128),Image.Resampling.LANCZOS)
    texture = b''.join(struct.pack('<H',0x8000 | (r>>3) | ((g>>3)<<5) | ((b>>3)<<10))
                       for r,g,b in atlas.getdata())
    with args.output.open('xb') as output:
        output.write(header + vertices + animation + texture)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for path in ('mesh','texture','output'):
        parser.add_argument(path,type=Path)
    for flag,default in [('--up','y'),('--nose','-z')]:
        parser.add_argument(flag,choices=['x','y','z','-x','-y','-z'],default=default)
    build(parser.parse_args())


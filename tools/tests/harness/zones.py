import re,sys
# average the zone lines (ms/field) over the flight (from the 3rd zone report on)
rows=[l for l in open(sys.argv[1]) if 'zones (ms/field)' in l]
acc={}; n={}
for l in rows[2:]:
    for name,ms in re.findall(r'([a-z0-9-]+) ([0-9.]+)/\d+',l):
        acc[name]=acc.get(name,0)+float(ms); n[name]=n.get(name,0)+1
games=[int(m) for m in re.findall(r'game (\d+) raster',open(sys.argv[1]).read())]
print('game ms/s (last 20):', sum(games[-20:])/max(1,len(games[-20:])))
print(' '.join('%s %.2f'%(k,acc[k]/n[k]) for k in acc))

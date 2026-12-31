/* Model tables retry only at a load boundary. */
#include <assert.h>
#include "logic/planes.h"
#include "logic/own_mission.h"
static int opens;
void rt_log(const char *fmt, ...) {}
FILE *storage_open_mode(const char *name, const char *mode)
{
    if (++opens <= 2) return NULL;
    FILE *f = tmpfile();
    unsigned head[] = {name[0]=='U' ? 0x55334341u : 0x50334341u,1,1,0};
    const u32 first = sizeof head + sizeof(Plane);
    head[3] = first + 16;
    Plane item = {.like = 1, .choice = {1,1,0,1,0,0,0,0,1},
        .hangar_at=first,.hangar_size=4,.model_at=first+4,.model_size=4,
        .pictures_at=first+8,.pictures_size=4,.flight_at=first+12,.flight_size=4};
    if (opens == 3) item.like = PLANE_FIRST;
    if (opens == 4) item.choice[1] = 5;
    if (opens == 5) item.flight_at = ~0u;
    if (opens == 6) head[3]++;
    UnitModel unit = {.details=1,.squares=1,.palettes=1,.model_size=32};
    if (name[0]=='U') memcpy(&item,&unit,sizeof unit);
    assert(f && fwrite(head,sizeof head,1,f) && fwrite(&item,sizeof item,1,f));
    assert(fwrite(head,sizeof head,1,f));
    rewind(f);
    return f;
}
int main(void)
{
    assert(!planes() && !unit_models() && !planes() && !unit_models() && opens==2);
    for (int i=0;i<4;i++) { planes_retry(); assert(!planes()); }
    planes_retry(); unit_models_retry();
    assert(planes()==1 && unit_models()==1);
    planes_retry(); unit_models_retry();
    assert(planes()==1 && unit_models()==1 && opens==8);
    UnitModel m = {.squares=4,.palettes=8};
    assert(unit_texture_valid(&m));
    assert(!unit_record_valid(&m));
    m.details=4; m.model_size=128;
    for (int i=0;i<4;i++) m.detail_at[i]=32*i;
    assert(unit_record_valid(&m));
    u32 model[32] = {0};
    for (int i=0;i<4;i++) model[8*i + (m.kind==UNIT_STANDS ? 1 : 3)] = 28;
    assert(unit_geometry_valid(&m,(u8 *)model));
    model[31]=1;
    assert(!unit_geometry_valid(&m,(u8 *)model));
    m.details=5;
    assert(!unit_record_valid(&m));
    m.details=4; m.detail_at[3]=128;
    assert(!unit_record_valid(&m));
    m.palettes=0;
    assert(!unit_texture_valid(&m));
    m.palettes=9;
    assert(!unit_texture_valid(&m));
    m.palettes=1; m.squares=2;
    assert(!unit_texture_valid(&m));
}

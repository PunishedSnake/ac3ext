#include "logic/wingmen.c"
#include <assert.h>
#include <stdio.h>
#include "logic/flares.h"

u32 special_of(s32 type) { return type == 1 ? SPECIAL_BOMB : SPECIAL_OSL; }

int main(void)
{
    for (int repeat = 0; repeat < 2; ++repeat) {
        wing_mission(3);
        wing_plane_set(2, 15);
        wing_order_first(2, 1);
        wing_weapon_step(2, 1, 1);
        wing_mission(3);  /* hangar to mission loading */
        assert(wing_plane(2) == 15 && wing_weapon(2, 1) != SPECIAL_BOMB);
        wing_reset();
        assert(wing_plane(2) == 15 && wing_first_order(2) == 1);
        wing_mission(repeat ? 3 : 4);
        assert(!wing_plane(2) && !wing_first_order(2));
        assert(wing_weapon(2, 1) == SPECIAL_BOMB && wing_weapon(2, 2) == SPECIAL_OSL);
    }
    assert(wing_weapon_store(SPECIAL_OSL) == 2);
    assert(flares_carried(-1) == 4 && flares_carried(37) == 4);
    assert(flares_carried(2) == 6 && flares_carried(23) == 3);
    puts("sortie ok");
    return 0;
}

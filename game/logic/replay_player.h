/*
 * logic/replay_player.h - the Mission Replay's speed and cameras
 * (logic/replay_player.c) as the flight's frame (logic/frame.c) needs them; after logic/port.h.
 */
#ifndef AC3_LOGIC_REPLAY_PLAYER_H
#define AC3_LOGIC_REPLAY_PLAYER_H

typedef struct ReplayPace {
    u32 ticks;                     /* to run before this picture */
    u32 picture, pictures;         /* this picture's place among those its tick is spread over */
    u32 since;                     /* pictures between the last two ticks */
    bool held;                          /* paused */
} ReplayPace;

const ReplayPace *replay_player_pace(bool replay);
void replay_player_ticked(void);        /* after a tick */
void replay_player_look(u32 view, float part);
void replay_player_put_back(void);
bool replay_player_text(void);
s32 replay_player_star(void);           /* once a tick: whom the director's shots are of, 0 the player */
u32 replay_player_draw(u32 ot, u32 p);

#endif

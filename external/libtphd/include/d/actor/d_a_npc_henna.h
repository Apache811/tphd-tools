#pragma once

#include "f_op/f_op_actor.h"
#include "f_op/f_op_actor_mng.h"
#include "libtphd/addr_v81.h"
#include "libtphd/assert.h"
#include "libtphd/types.h"

struct npc_henna_class : fopAc_ac_c {
    u8  field_0x0568[0x0756 - 0x0568];
    s16 cam_mode;    // state machine selector
    s16 state_timer; // frames spent in the current cam_mode
    u8  field_0x075a[0x07BD - 0x075A];
    u8  playing;     // Rollgoal round is running; clear it only through npc_henna_setPlaying
};

TPHD_ASSERT_OFFSET(npc_henna_class, cam_mode, 0x0756);
TPHD_ASSERT_OFFSET(npc_henna_class, state_timer, 0x0758);
TPHD_ASSERT_OFFSET(npc_henna_class, playing, 0x07BD);

// cam_mode values at the end of a Rollgoal round.
// The ball sets WIN when it reaches the goal with every path section visited. Reaching the goal
// with sections left out sets LOSE and actor.health = 3 instead, and Hena accuses the player
// of cheating.
#define npc_henna_CAM_MODE_ROLLGOAL_LOSE 0x49u
#define npc_henna_CAM_MODE_ROLLGOAL_WIN  0x4Cu

// Search callback matching the Rollgoal ball (shop actor with parameters byte 0x23).
#define npc_henna_s_koro2ball_sub ((fpcM_JudgeFunc_t)TPHD_ADDR_npc_henna_s_koro2ball_sub)

// Writes npc_henna_class::playing and runs the teardown that goes with it, which a plain byte
// write would skip.
typedef void (*npc_henna_setPlaying_t)(npc_henna_class* henna, u32 playing);
#define npc_henna_setPlaying ((npc_henna_setPlaying_t)TPHD_ADDR_npc_henna_setPlaying)

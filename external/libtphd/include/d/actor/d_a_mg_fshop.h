#pragma once

#include "f_op/f_op_actor.h"
#include "libtphd/assert.h"
#include "libtphd/types.h"

// Hena's shop actor. The Rollgoal ball is the instance whose parameters byte is 0x23.
struct fshop_class : fopAc_ac_c {
    u8 field_0x0568[0x056B - 0x0568];
    s8 ball_state;
};

TPHD_ASSERT_OFFSET(fshop_class, ball_state, 0x056B);

// Values of fshop_class::ball_state on the Rollgoal ball.
#define fshop_BALL_STATE_ROLLING  0 // still in play
#define fshop_BALL_STATE_FELL     1 // fell off the course, the round is lost
#define fshop_BALL_STATE_RESOLVED 2 // the round was already resolved, the ball stops checking

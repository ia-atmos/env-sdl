#include "atmos.h"

#line 57 "/home/user/env-sdl/env.atm"

// What the C of other files sees: the C of a module (a file taken by
// `import`) is compiled apart, and gets only this `:prelude.h`. The
// definitions are in the `:prelude.c` below.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>

// The unit of the clock, in microseconds: `A_CLOCK_US` of the runtime
// (`ATMOS_CLOCK`), or `A_TIME_US` of a runtime from before the rename
// (`ATMOS_TIME`, `ia-atmos/lang` before the branch `float`).
#ifndef A_CLOCK_US
#define A_CLOCK_US A_TIME_US
#endif

// The door in C (see THE DOOR IN C, below).
SDL_Window*   sdl_win  (void);
SDL_Renderer* sdl_ren  (void);
SDL_Surface*  sdl_scr  (void);
void          sdl_size (int* w, int* h);
SDL_Surface*  sdl_sfc  (AVal img);
SDL_Texture*  sdl_tex  (AVal img);
AVal          sdl_new_image (SDL_Surface* sfc);
void          sdl_on_flush (void (*f) (int render));
extern int    SDL_FRAME;        // the current frame, from 1
extern int    SDL_TESTING;      // in the test mode (SDL_ATM_FRAMES, or --test)
extern int    SDL_TEST;         // under --test
extern int    SDL_MX, SDL_MY;   // the last position of the mouse


AVal atm_G_ts_atm_between;
AVal atm_G_ts_atm_random_signal;
AVal atm_G_ts_atm_Move_T;
AVal atm_G_ts_atm_Meteor;
AVal atm_G_ts_atm_Shot;
AVal atm_G_ts_atm_Ship;
AVal atm_G_ts_atm_SHIP_FRAMES;
AVal atm_G_ts_atm_SHIP_ACC_DIV;
AVal atm_G_ts_atm_SHIP_VEL_MAX;
AVal atm_G_ts_atm_SHOT_DIM;
AVal atm_G_ts_atm_SHOT_COLOR;
AVal atm_G_ts_atm_METEOR_FRAMES;
AVal atm_G_ts_atm_METEOR_AWAIT;
extern AVal atm_G_main_W;
extern AVal atm_G_main_H;
extern AVal atm_G_main_sdl;
extern AVal atm_G_main_SND;

static AVal atm_K[35];

void atm_U_ts_atm_init (void) {
    atm_K[0] = a_str("x", 1);
    atm_K[1] = a_str("y", 1);
    atm_K[2] = a_str("w", 1);
    atm_K[3] = a_str("h", 1);
    atm_K[4] = a_str("random", 6);
    atm_K[5] = a_str("clock", 5);
    atm_K[6] = a_str("image", 5);
    atm_K[7] = a_str("imgs/meteor.gif", 15);
    atm_K[8] = a_str("size", 4);
    atm_K[9] = a_str("tag", 3);
    atm_K[10] = a_str("M", 1);
    atm_K[11] = a_str("rect", 4);
    atm_K[12] = a_str("collided", 8);
    atm_K[13] = a_str("play", 4);
    atm_K[14] = a_str("meteor", 6);
    atm_K[15] = a_str("draw", 4);
    atm_K[16] = a_str("part", 4);
    atm_K[17] = a_str("pow", 3);
    atm_K[18] = a_str("shot", 4);
    atm_K[19] = a_str("fill", 4);
    atm_K[20] = a_str("img", 3);
    atm_K[21] = a_str("pos", 3);
    atm_K[22] = a_str("key.dn", 6);
    atm_K[23] = a_str("key", 3);
    atm_K[24] = a_str("ctl", 3);
    atm_K[25] = a_str("move", 4);
    atm_K[26] = a_str("l", 1);
    atm_K[27] = a_str("r", 1);
    atm_K[28] = a_str("u", 1);
    atm_K[29] = a_str("d", 1);
    atm_K[30] = a_str("key.up", 6);
    atm_K[31] = a_str("frame", 5);
    atm_K[32] = a_str("lim", 3);
    atm_K[33] = a_str("x1", 2);
    atm_K[34] = a_str("x2", 2);
}

static AStatus atm_F1 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F2 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F4 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F5 (AFunc* self, int argc, AVal* argv);
static AStatus atm_T3_1 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T3_2 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T3 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T6_4 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T6_5 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T6_1 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T6_2 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T6_3 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T6 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T7_1 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T7_2 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T7_3 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T7 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T8_2 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T8_3 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T8_1 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T8_4 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T8_6 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T8_7 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T8_5 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T8_8 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T8_10 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T8_11 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T8_9 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T8 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T0 (ATask* t, ATrail* tr, AKind k);

// line 9
static AStatus atm_F1 (AFunc* self, int argc, AVal* argv) {
    AVal L[5];
    a_nils(L, 5);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    a_lin = 3145737;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    if (argc > 1) a_cpy(&L[1], argv[1]);
    a_name(L[1], D);
    if (argc > 2) a_cpy(&L[2], argv[2]);
    a_name(L[2], D);
    {
        a_depth = D + 0;
#line 10 "ts.atm"
        a_lin = 3145738;
        if ((st = a_lt(&L[3], L[1], L[0])) != A_OK) goto CL_1;
        if (a_truthy(L[3])) {
            a_clr(&L[3]);
            {
                a_depth = D + 1;
#line 11 "ts.atm"
                a_lin = 3145739;
                a_pushc(L[0]);
                n0 = 1;
CL_2: A_UNUSED;
                a_depth = D + 1;
                a_depth = D + 0;
                if (a_ndrop) st = a_drop_flush(st);
                if (st != A_OK) {
                    a_settop(base);
                    goto CL_1;
                }
            }
        } else {
            a_clr(&L[3]);
            if ((st = a_lt(&L[4], L[2], L[1])) != A_OK) goto CL_1;
            if (a_truthy(L[4])) {
                a_clr(&L[4]);
                {
                    a_depth = D + 1;
#line 12 "ts.atm"
                    a_lin = 3145740;
                    a_pushc(L[2]);
                    n0 = 1;
CL_3: A_UNUSED;
                    a_depth = D + 1;
                    a_depth = D + 0;
                    if (a_ndrop) st = a_drop_flush(st);
                    if (st != A_OK) {
                        a_settop(base);
                        goto CL_1;
                    }
                }
            } else {
                a_clr(&L[4]);
                if (a_truthy(a_bool(1))) {
                    {
                        a_depth = D + 1;
#line 13 "ts.atm"
                        a_lin = 3145741;
                        a_pushc(L[1]);
                        n0 = 1;
CL_4: A_UNUSED;
                        a_depth = D + 1;
                        a_depth = D + 0;
                        if (a_ndrop) st = a_drop_flush(st);
                        if (st != A_OK) {
                            a_settop(base);
                            goto CL_1;
                        }
                    }
                } else {
                    n0 = 0;
                }
            }
        }
CL_1: A_UNUSED;
        a_depth = D + 0;
        a_clrs(&L[3], 2);
        a_unname(&L[0], 3, D);
        a_depth = D + -1;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    goto CL_0;
CL_0:
    a_clrs(L, 5);
    if (st == A_RETURN) {
        st = A_OK;
        a_pay_push();
    }
    return st;
}

// line 17
static AStatus atm_F2 (AFunc* self, int argc, AVal* argv) {
    AVal L[4];
    a_nils(L, 4);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    int n1 A_UNUSED = 0;
    {
        a_depth = D + 0;
#line 18 "ts.atm"
        a_lin = 3145746;
        if ((st = a_index(&L[1], atm_g_math, atm_K[4])) != A_OK) goto CL_1;
        a_pushc(a_int((AInt)0ULL));
        a_pushc(a_int((AInt)1ULL));
        n1 = 2;
        {
            int b = a_top - n1;
            a_lin = 3145746;
            if ((st = a_call(L[1], b)) != A_OK) goto CL_1;
            a_ret1(&L[0], b);
        }
        a_clr(&L[1]);
        a_set(&L[2], a_bool(a_eq(L[0], a_int((AInt)1ULL))));
        a_clr(&L[0]);
        if (a_truthy(L[2])) {
            a_clr(&L[2]);
            {
                a_depth = D + 1;
#line 18 "ts.atm"
                a_lin = 3145746;
                a_pushc(a_int((AInt)1ULL));
                n0 = 1;
CL_2: A_UNUSED;
                a_depth = D + 1;
                a_depth = D + 0;
                if (a_ndrop) st = a_drop_flush(st);
                if (st != A_OK) {
                    a_settop(base);
                    goto CL_1;
                }
            }
        } else {
            a_clr(&L[2]);
            if (a_truthy(a_bool(1))) {
                {
                    a_depth = D + 1;
#line 18 "ts.atm"
                    a_lin = 3145746;
                    if ((st = a_neg(&L[3], a_int((AInt)1ULL))) != A_OK) goto CL_3;
                    a_pushm(&L[3]);
                    n0 = 1;
CL_3: A_UNUSED;
                    a_depth = D + 1;
                    a_clrs(&L[3], 1);
                    a_depth = D + 0;
                    if (a_ndrop) st = a_drop_flush(st);
                    if (st != A_OK) {
                        a_settop(base);
                        goto CL_1;
                    }
                }
            } else {
                n0 = 0;
            }
        }
CL_1: A_UNUSED;
        a_depth = D + 0;
        a_clrs(&L[0], 4);
        a_depth = D + -1;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    goto CL_0;
CL_0:
    a_clrs(L, 4);
    if (st == A_RETURN) {
        st = A_OK;
        a_pay_push();
    }
    return st;
}

// line 33
static AStatus atm_F4 (AFunc* self, int argc, AVal* argv) {
    AVal L[8];
    a_nils(L, 8);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    {
        a_depth = D + 0;
#line 34 "ts.atm"
        a_lin = 3145762;
        if ((st = a_index(&L[0], self->caps[0], atm_K[0])) != A_OK) goto CL_1;
        if ((st = a_lt(&L[1], L[0], a_int((AInt)0ULL))) != A_OK) goto CL_1;
        a_clr(&L[0]);
        if (a_truthy(L[1])) {
            a_clr(&L[1]);
            {
                a_depth = D + 1;
#line 35 "ts.atm"
                a_lin = 3145763;
                a_pushc(a_bool(1));
                n0 = 1;
CL_2: A_UNUSED;
                a_depth = D + 1;
                a_depth = D + 0;
                if (a_ndrop) st = a_drop_flush(st);
                if (st != A_OK) {
                    a_settop(base);
                    goto CL_1;
                }
            }
        } else {
            a_clr(&L[1]);
            if ((st = a_index(&L[2], self->caps[0], atm_K[0])) != A_OK) goto CL_1;
            if ((st = a_lt(&L[3], atm_G_main_W, L[2])) != A_OK) goto CL_1;
            a_clr(&L[2]);
            if (a_truthy(L[3])) {
                a_clr(&L[3]);
                {
                    a_depth = D + 1;
#line 36 "ts.atm"
                    a_lin = 3145764;
                    a_pushc(a_bool(1));
                    n0 = 1;
CL_3: A_UNUSED;
                    a_depth = D + 1;
                    a_depth = D + 0;
                    if (a_ndrop) st = a_drop_flush(st);
                    if (st != A_OK) {
                        a_settop(base);
                        goto CL_1;
                    }
                }
            } else {
                a_clr(&L[3]);
                if ((st = a_index(&L[4], self->caps[0], atm_K[1])) != A_OK) goto CL_1;
                if ((st = a_lt(&L[5], L[4], a_int((AInt)0ULL))) != A_OK) goto CL_1;
                a_clr(&L[4]);
                if (a_truthy(L[5])) {
                    a_clr(&L[5]);
                    {
                        a_depth = D + 1;
#line 37 "ts.atm"
                        a_lin = 3145765;
                        a_pushc(a_bool(1));
                        n0 = 1;
CL_4: A_UNUSED;
                        a_depth = D + 1;
                        a_depth = D + 0;
                        if (a_ndrop) st = a_drop_flush(st);
                        if (st != A_OK) {
                            a_settop(base);
                            goto CL_1;
                        }
                    }
                } else {
                    a_clr(&L[5]);
                    if ((st = a_index(&L[6], self->caps[0], atm_K[1])) != A_OK) goto CL_1;
                    if ((st = a_lt(&L[7], atm_G_main_H, L[6])) != A_OK) goto CL_1;
                    a_clr(&L[6]);
                    if (a_truthy(L[7])) {
                        a_clr(&L[7]);
                        {
                            a_depth = D + 1;
#line 38 "ts.atm"
                            a_lin = 3145766;
                            a_pushc(a_bool(1));
                            n0 = 1;
CL_5: A_UNUSED;
                            a_depth = D + 1;
                            a_depth = D + 0;
                            if (a_ndrop) st = a_drop_flush(st);
                            if (st != A_OK) {
                                a_settop(base);
                                goto CL_1;
                            }
                        }
                    } else {
                        a_clr(&L[7]);
                        if (a_truthy(a_bool(1))) {
                            {
                                a_depth = D + 1;
#line 39 "ts.atm"
                                a_lin = 3145767;
                                a_pushc(a_bool(0));
                                n0 = 1;
CL_6: A_UNUSED;
                                a_depth = D + 1;
                                a_depth = D + 0;
                                if (a_ndrop) st = a_drop_flush(st);
                                if (st != A_OK) {
                                    a_settop(base);
                                    goto CL_1;
                                }
                            }
                        } else {
                            n0 = 0;
                        }
                    }
                }
            }
        }
CL_1: A_UNUSED;
        a_depth = D + 0;
        a_clrs(&L[0], 8);
        a_depth = D + -1;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    goto CL_0;
CL_0:
    a_clrs(L, 8);
    if (st == A_RETURN) {
        st = A_OK;
        a_pay_push();
    }
    return st;
}

// line 26
static AStatus atm_F5 (AFunc* self, int argc, AVal* argv) {
    AVal L[1];
    a_nils(L, 1);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    int n1 A_UNUSED = 0;
    a_lin = 3145754;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    {
        a_depth = D + 0;
#line 26 "ts.atm"
        a_lin = 3145754;
        n1 = 0;
        {
            int b = a_top - n1;
            a_lin = 3145754;
            if ((st = a_call(self->caps[0], b)) != A_OK) goto CL_1;
            n0 = a_top - b;
        }
CL_1: A_UNUSED;
        a_depth = D + 0;
        a_unname(&L[0], 1, D);
        a_depth = D + -1;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    goto CL_0;
CL_0:
    a_clrs(L, 1);
    if (st == A_RETURN) {
        st = A_OK;
        a_pay_push();
    }
    return st;
}

// line 26
static AStatus atm_T3_1 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
    }
    {
        a_depth = D + 3;
#line 26 "ts.atm"
        a_lin = 3145754;
        a_set(&L[5], a_func(atm_F5, 1));
        a_cpy(&A_FUNC_OF(L[5])->caps[0], L[2]);
        a_func_scope(L[5]);
        a_lin = 3145754;
        {
            APatt* p0 = a_pt_pred(1, NULL, L[5]);
            st = a_await(tr, p0);
        }
        a_clr(&L[5]);
        if (st == A_AWAIT) {
            tr->pc = 1;
            return A_AWAIT;
AW_1:
            base = a_top;
            a_lin = 3145754;
            a_depth = D + 3;
            st = a_resumed(tr, k);
        }
        if (st != A_OK) goto CL_1;
        a_pay_clear();
CL_1: A_UNUSED;
        a_depth = D + 3;
LW_2: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 2;
            return A_AWAIT;
AW_2:
            base = a_top;
            a_lin = 3145754;
            a_depth = D + 3;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
        a_clrs(&L[5], 1);
        a_depth = D + 2;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_push(a_bool(0));
    a_pay_pull(1);
    a_join_key = &L[4];
    st = A_JOIN;
    goto CL_0;
CL_0:
    return st;
}

// line 26
static AStatus atm_T3_2 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
    }
    {
        a_depth = D + 3;
#line 27 "ts.atm"
        a_lin = 3145755;
        while (1) {
            {
                a_depth = D + 4;
#line 27 "ts.atm"
                a_lin = 3145755;
                a_lin = 3145755;
                st = a_await_val(tr, atm_K[5]);
                if (st == A_AWAIT) {
                    tr->pc = 1;
                    return A_AWAIT;
AW_1:
                    base = a_top;
                    a_lin = 3145755;
                    a_depth = D + 4;
                    st = a_resumed(tr, k);
                }
                if (st != A_OK) goto CL_4;
                a_pay_take(&L[7], 0);
                a_pay_clear();
                a_lin = 3145755;
                a_mov(&L[6], &L[7]);
                a_name(L[6], D + 4);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 28 "ts.atm"
                a_lin = 3145756;
                if ((st = a_div(&L[8], L[6], a_int((AInt)1000000))) != A_OK) goto CL_4;
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 29 "ts.atm"
                a_lin = 3145757;
                if ((st = a_index(&L[9], L[0], atm_K[0])) != A_OK) goto CL_4;
                if ((st = a_index(&L[10], L[1], atm_K[0])) != A_OK) goto CL_4;
                if ((st = a_mul(&L[11], L[10], L[8])) != A_OK) goto CL_4;
                a_clr(&L[10]);
                if ((st = a_add(&L[12], L[9], L[11])) != A_OK) goto CL_4;
                a_clr(&L[9]);
                a_clr(&L[11]);
                a_lin = 3145757;
                if ((st = a_setindex(L[0], atm_K[0], L[12])) != A_OK) goto CL_4;
                a_clr(&L[12]);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 30 "ts.atm"
                a_lin = 3145758;
                if ((st = a_index(&L[13], L[0], atm_K[1])) != A_OK) goto CL_4;
                if ((st = a_index(&L[14], L[1], atm_K[1])) != A_OK) goto CL_4;
                if ((st = a_mul(&L[15], L[14], L[8])) != A_OK) goto CL_4;
                a_clr(&L[14]);
                if ((st = a_add(&L[16], L[13], L[15])) != A_OK) goto CL_4;
                a_clr(&L[13]);
                a_clr(&L[15]);
                a_lin = 3145758;
                if ((st = a_setindex(L[0], atm_K[1], L[16])) != A_OK) goto CL_4;
                a_clr(&L[16]);
CL_4: A_UNUSED;
                a_depth = D + 4;
                a_unname(&L[6], 1, D + 4);
                a_unname(&L[8], 1, D + 4);
                a_clrs(&L[6], 11);
                a_depth = D + 3;
                if (a_ndrop) st = a_drop_flush(st);
                if (st == A_BREAK) {
                    st = A_OK;
                    a_settop(base);
                    a_pay_clear();
                    goto LE_2;
                }
                if (st == A_SKIP) {
                    st = A_OK;
                    a_settop(base);
                    goto LE_3;
                }
                if (st != A_OK) {
                    a_settop(base);
                    goto CL_1;
                }
            }
LE_3: ;
        }
LE_2: ;
CL_1: A_UNUSED;
        a_depth = D + 3;
LW_2: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 2;
            return A_AWAIT;
AW_2:
            base = a_top;
            a_lin = 3145758;
            a_depth = D + 3;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
        a_unname(&L[6], 1, D + 3);
        a_unname(&L[8], 1, D + 3);
        a_clrs(&L[6], 11);
        a_depth = D + 2;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_push(a_bool(1));
    a_pay_pull(1);
    a_join_key = &L[4];
    st = A_JOIN;
    goto CL_0;
CL_0:
    return st;
}

// line 25
static AStatus atm_T3 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
        case 3: goto AW_3;
        case 4: goto AW_4;
    }
    a_lin = 3145753;
    a_name_arg(L[0], D);
    a_name_arg(L[1], D);
    {
        a_depth = D + 0;
#line 32 "ts.atm"
        a_lin = 3145760;
        {
            a_depth = D + 1;
#line 32 "ts.atm"
            a_lin = 3145760;
            a_set(&L[3], a_func(atm_F4, 1));
            a_cpy(&A_FUNC_OF(L[3])->caps[0], L[0]);
            a_func_scope(L[3]);
            a_lin = 3145760;
            a_mov(&L[2], &L[3]);
            a_name(L[2], D + 1);
            if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_2;
#line 26 "ts.atm"
            a_lin = 3145754;
            {
                a_depth = D + 2;
                a_lin = 3145754;
                if ((st = a_trail_spawn(t, 1)) != A_OK) goto CL_4;
                a_lin = 3145754;
                if ((st = a_trail_spawn(t, 2)) != A_OK) goto CL_4;
                st = a_await_val(tr, a_bool(0));
                if (st == A_AWAIT) {
                    tr->pc = 1;
                    return A_AWAIT;
AW_1:
                    base = a_top;
                    a_lin = 3145754;
                    a_depth = D + 2;
                    st = a_resumed(tr, k);
                }
                if (st != A_OK) goto CL_4;
                a_pay_clear();
CL_4: A_UNUSED;
                a_depth = D + 2;
LW_2: ;
                if (a_trail_end(tr, 1, &st, base)) {
                    a_trail_doom(t, 2);
                    tr->pc = 2;
                    return A_AWAIT;
AW_2:
                    base = a_top;
                    a_lin = 3145754;
                    a_depth = D + 2;
                    st = a_pin_resumed(tr);
                    goto LW_2;
                }
LW_3: ;
                if (a_trail_end(tr, 2, &st, base)) {
                    tr->pc = 3;
                    return A_AWAIT;
AW_3:
                    base = a_top;
                    a_lin = 3145754;
                    a_depth = D + 2;
                    st = a_pin_resumed(tr);
                    goto LW_3;
                }
                a_unname(&L[6], 1, D + 2);
                a_unname(&L[8], 1, D + 2);
                a_clrs(&L[5], 12);
                a_depth = D + 1;
                if (a_ndrop) st = a_drop_flush(st);
                if (st==A_JOIN && a_join_key==&L[4]) {
                    st = A_OK;
                    a_settop(base);
                    a_pay_take(&t->ret, 0);
                    a_pay_clear();
                    goto LE_3;
                }
                if (st != A_OK) {
                    a_settop(base);
                    goto CL_2;
                }
            }
            a_clr(&t->ret);
LE_3: ;
CL_2: A_UNUSED;
            a_depth = D + 1;
            a_unname(&L[2], 1, D + 1);
            a_unname(&L[6], 1, D + 1);
            a_unname(&L[8], 1, D + 1);
            a_clrs(&L[2], 15);
            a_depth = D + 0;
            if (a_ndrop) st = a_drop_flush(st);
            if (st != A_OK) {
                a_settop(base);
                goto CL_1;
            }
        }
CL_1: A_UNUSED;
        a_depth = D + 0;
LW_4: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 4;
            return A_AWAIT;
AW_4:
            base = a_top;
            a_lin = 3145754;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_4;
        }
        a_unname(&L[2], 1, D + 0);
        a_unname(&L[6], 1, D + 0);
        a_unname(&L[8], 1, D + 0);
        a_clrs(&L[2], 15);
        a_unname(&L[0], 2, D);
        a_depth = D + -1;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    goto CL_0;
CL_0:
    if (st == A_RETURN) {
        st = A_OK;
        a_pay_take(&t->ret, 0);
        a_pay_clear();
    }
    return st;
}

static const ATrailD atm_P3_T[] = {
    { atm_T3, -1, 1, -1, 0 },
    { atm_T3_1, 0, -1, 2, 3 },
    { atm_T3_2, 0, -1, -1, 3 },
};
static const AProto atm_P3 = { 17, 2, 0, 3, atm_P3_T };

// line 69
static AStatus atm_T6_4 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
    }
    {
        a_depth = D + 4;
#line 70 "ts.atm"
        a_lin = 3145798;
        a_cpy(&L[41], atm_G_ts_atm_Move_T);
        a_set(&L[42], a_tab());
        a_set(&L[43], a_tab());
        a_born(L[43], atm_K[0]);
        a_born(L[43], L[9]);
        if ((st = a_setindex(L[43], atm_K[0], L[9])) != A_OK) goto CL_1;
        a_born(L[43], atm_K[1]);
        a_born(L[43], L[16]);
        if ((st = a_setindex(L[43], atm_K[1], L[16])) != A_OK) goto CL_1;
        a_pushc(L[23]);
        a_pushm(&L[43]);
        n0 = 2;
        a_args_pack(L[42], n0);
        a_lin = 3145798;
        {
            APatt* p0 = a_pt_spawn(L[41], L[42]);
            st = a_await(tr, p0);
        }
        a_clr(&L[41]);
        a_clr(&L[42]);
        if (st == A_AWAIT) {
            tr->pc = 1;
            return A_AWAIT;
AW_1:
            base = a_top;
            a_lin = 3145798;
            a_depth = D + 4;
            st = a_resumed(tr, k);
        }
        if (st != A_OK) goto CL_1;
        a_pay_take(&L[40], 0);
        a_pay_clear();
CL_1: A_UNUSED;
        a_depth = D + 4;
LW_2: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 2;
            return A_AWAIT;
AW_2:
            base = a_top;
            a_lin = 3145798;
            a_depth = D + 4;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
        a_clrs(&L[41], 3);
        a_depth = D + 3;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pushc(L[40]);
    a_clr(&L[40]);
    a_pay_pull(1);
    a_join_key = &L[39];
    st = A_JOIN;
    goto CL_0;
CL_0:
    return st;
}

// line 71
static AStatus atm_T6_5 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
    }
    {
        a_depth = D + 4;
#line 72 "ts.atm"
        a_lin = 3145800;
        a_lin = 3145800;
        st = a_await_val(tr, atm_K[12]);
        if (st == A_AWAIT) {
            tr->pc = 1;
            return A_AWAIT;
AW_1:
            base = a_top;
            a_lin = 3145800;
            a_depth = D + 4;
            st = a_resumed(tr, k);
        }
        if (st != A_OK) goto CL_1;
        a_pay_clear();
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 73 "ts.atm"
        a_lin = 3145801;
        if ((st = a_index(&L[45], atm_G_main_sdl, atm_K[13])) != A_OK) goto CL_1;
        if ((st = a_index(&L[46], atm_G_main_SND, atm_K[14])) != A_OK) goto CL_1;
        a_pushm(&L[46]);
        n0 = 1;
        {
            int b = a_top - n0;
            a_lin = 3145801;
            if ((st = a_call(L[45], b)) != A_OK) goto CL_1;
            a_ret1(&L[44], b);
        }
        a_clr(&L[45]);
CL_1: A_UNUSED;
        a_depth = D + 4;
LW_2: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 2;
            return A_AWAIT;
AW_2:
            base = a_top;
            a_lin = 3145801;
            a_depth = D + 4;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
        a_clrs(&L[45], 2);
        a_depth = D + 3;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pushc(L[44]);
    a_clr(&L[44]);
    a_pay_pull(1);
    a_join_key = &L[39];
    st = A_JOIN;
    goto CL_0;
CL_0:
    return st;
}

// line 66
static AStatus atm_T6_1 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
        case 3: goto AW_3;
        case 4: goto AW_4;
        case 5: goto AW_5;
    }
    {
        a_depth = D + 2;
#line 67 "ts.atm"
        a_lin = 3145795;
        if ((st = a_index(&L[37], atm_g_math, atm_K[4])) != A_OK) goto CL_1;
        a_pushc(a_int((AInt)1ULL));
        a_pushc(atm_G_ts_atm_METEOR_AWAIT);
        n0 = 2;
        {
            int b = a_top - n0;
            a_lin = 3145795;
            if ((st = a_call(L[37], b)) != A_OK) goto CL_1;
            a_ret1(&L[36], b);
        }
        a_clr(&L[37]);
        a_lin = 3145795;
        a_mov(&L[35], &L[36]);
        a_name(L[35], D + 2);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 68 "ts.atm"
        a_lin = 3145796;
        if ((st = a_mul(&L[38], L[35], a_int((AInt)1000))) != A_OK) goto CL_1;
        a_lin = 3145796;
        st = a_await_val(tr, L[38]);
        a_clr(&L[38]);
        if (st == A_AWAIT) {
            tr->pc = 1;
            return A_AWAIT;
AW_1:
            base = a_top;
            a_lin = 3145796;
            a_depth = D + 2;
            st = a_resumed(tr, k);
        }
        if (st != A_OK) goto CL_1;
        a_pay_clear();
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 69 "ts.atm"
        a_lin = 3145797;
        {
            a_depth = D + 3;
            a_lin = 3145797;
            if ((st = a_trail_spawn(t, 4)) != A_OK) goto CL_3;
            a_lin = 3145799;
            if ((st = a_trail_spawn(t, 5)) != A_OK) goto CL_3;
            st = a_await_val(tr, a_bool(0));
            if (st == A_AWAIT) {
                tr->pc = 2;
                return A_AWAIT;
AW_2:
                base = a_top;
                a_lin = 3145797;
                a_depth = D + 3;
                st = a_resumed(tr, k);
            }
            if (st != A_OK) goto CL_3;
            a_pay_clear();
CL_3: A_UNUSED;
            a_depth = D + 3;
LW_3: ;
            if (a_trail_end(tr, 4, &st, base)) {
                a_trail_doom(t, 5);
                tr->pc = 3;
                return A_AWAIT;
AW_3:
                base = a_top;
                a_lin = 3145797;
                a_depth = D + 3;
                st = a_pin_resumed(tr);
                goto LW_3;
            }
LW_4: ;
            if (a_trail_end(tr, 5, &st, base)) {
                tr->pc = 4;
                return A_AWAIT;
AW_4:
                base = a_top;
                a_lin = 3145797;
                a_depth = D + 3;
                st = a_pin_resumed(tr);
                goto LW_4;
            }
            a_clrs(&L[40], 7);
            a_depth = D + 2;
            if (a_ndrop) st = a_drop_flush(st);
            if (st==A_JOIN && a_join_key==&L[39]) {
                st = A_OK;
                a_settop(base);
                a_pay_take(&L[34], 0);
                a_pay_clear();
                goto LE_2;
            }
            if (st != A_OK) {
                a_settop(base);
                goto CL_1;
            }
        }
        a_clr(&L[34]);
LE_2: ;
CL_1: A_UNUSED;
        a_depth = D + 2;
LW_5: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 5;
            return A_AWAIT;
AW_5:
            base = a_top;
            a_lin = 3145797;
            a_depth = D + 2;
            st = a_pin_resumed(tr);
            goto LW_5;
        }
        a_unname(&L[35], 1, D + 2);
        a_clrs(&L[35], 12);
        a_depth = D + 1;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pushc(L[34]);
    a_clr(&L[34]);
    a_pay_pull(1);
    a_join_key = &L[33];
    st = A_JOIN;
    goto CL_0;
CL_0:
    return st;
}

// line 75
static AStatus atm_T6_2 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
    }
    {
        a_depth = D + 2;
#line 76 "ts.atm"
        a_lin = 3145804;
        while (1) {
            {
                a_depth = D + 3;
#line 76 "ts.atm"
                a_lin = 3145804;
                a_lin = 3145804;
                st = a_await_val(tr, atm_K[15]);
                if (st == A_AWAIT) {
                    tr->pc = 1;
                    return A_AWAIT;
AW_1:
                    base = a_top;
                    a_lin = 3145804;
                    a_depth = D + 3;
                    st = a_resumed(tr, k);
                }
                if (st != A_OK) goto CL_4;
                a_pay_clear();
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 77 "ts.atm"
                a_lin = 3145805;
                if ((st = a_index(&L[48], atm_G_main_sdl, atm_K[16])) != A_OK) goto CL_4;
                a_cpy(&L[49], L[22]);
                if ((st = a_index(&L[50], L[23], atm_K[0])) != A_OK) goto CL_4;
                if ((st = a_index(&L[51], L[23], atm_K[1])) != A_OK) goto CL_4;
                a_pushc(L[2]);
                a_pushm(&L[49]);
                a_pushc(a_int((AInt)0ULL));
                a_pushc(L[21]);
                a_pushc(L[5]);
                a_pushm(&L[50]);
                a_pushm(&L[51]);
                n0 = 7;
                {
                    int b = a_top - n0;
                    a_lin = 3145805;
                    if ((st = a_call(L[48], b)) != A_OK) goto CL_4;
                    a_settop(b);
                }
                a_clr(&L[48]);
CL_4: A_UNUSED;
                a_depth = D + 3;
                a_clrs(&L[48], 4);
                a_depth = D + 2;
                if (a_ndrop) st = a_drop_flush(st);
                if (st == A_BREAK) {
                    st = A_OK;
                    a_settop(base);
                    a_pay_take(&L[47], 0);
                    a_pay_clear();
                    goto LE_2;
                }
                if (st == A_SKIP) {
                    st = A_OK;
                    a_settop(base);
                    goto LE_3;
                }
                if (st != A_OK) {
                    a_settop(base);
                    goto CL_1;
                }
            }
LE_3: ;
        }
        a_clr(&L[47]);
LE_2: ;
CL_1: A_UNUSED;
        a_depth = D + 2;
LW_2: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 2;
            return A_AWAIT;
AW_2:
            base = a_top;
            a_lin = 3145805;
            a_depth = D + 2;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
        a_clrs(&L[48], 4);
        a_depth = D + 1;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pushc(L[47]);
    a_clr(&L[47]);
    a_pay_pull(1);
    a_join_key = &L[33];
    st = A_JOIN;
    goto CL_0;
CL_0:
    return st;
}

// line 79
static AStatus atm_T6_3 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    int n1 A_UNUSED = 0;
    int n2 A_UNUSED = 0;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
    }
    {
        a_depth = D + 2;
#line 80 "ts.atm"
        a_lin = 3145808;
        if ((st = a_index(&L[55], atm_g_math, atm_K[17])) != A_OK) goto CL_1;
        if ((st = a_index(&L[57], atm_g_math, atm_K[17])) != A_OK) goto CL_1;
        a_pushc(L[9]);
        a_pushc(a_int((AInt)2ULL));
        n1 = 2;
        {
            int b = a_top - n1;
            a_lin = 3145808;
            if ((st = a_call(L[57], b)) != A_OK) goto CL_1;
            a_ret1(&L[56], b);
        }
        a_clr(&L[57]);
        if ((st = a_index(&L[59], atm_g_math, atm_K[17])) != A_OK) goto CL_1;
        a_pushc(L[16]);
        a_pushc(a_int((AInt)2ULL));
        n2 = 2;
        {
            int b = a_top - n2;
            a_lin = 3145808;
            if ((st = a_call(L[59], b)) != A_OK) goto CL_1;
            a_ret1(&L[58], b);
        }
        a_clr(&L[59]);
        if ((st = a_add(&L[60], L[56], L[58])) != A_OK) goto CL_1;
        a_clr(&L[56]);
        a_clr(&L[58]);
        if ((st = a_div(&L[61], a_int((AInt)1ULL), a_int((AInt)2ULL))) != A_OK) goto CL_1;
        a_pushm(&L[60]);
        a_pushm(&L[61]);
        n0 = 2;
        {
            int b = a_top - n0;
            a_lin = 3145808;
            if ((st = a_call(L[55], b)) != A_OK) goto CL_1;
            a_ret1(&L[54], b);
        }
        a_clr(&L[55]);
        a_lin = 3145808;
        a_mov(&L[53], &L[54]);
        a_name(L[53], D + 2);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 81 "ts.atm"
        a_lin = 3145809;
        a_lin = 3145809;
        a_cpy(&L[62], a_int((AInt)0ULL));
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 82 "ts.atm"
        a_lin = 3145810;
        while (1) {
            {
                a_depth = D + 3;
#line 82 "ts.atm"
                a_lin = 3145810;
                a_lin = 3145810;
                st = a_await_val(tr, atm_K[5]);
                if (st == A_AWAIT) {
                    tr->pc = 1;
                    return A_AWAIT;
AW_1:
                    base = a_top;
                    a_lin = 3145810;
                    a_depth = D + 3;
                    st = a_resumed(tr, k);
                }
                if (st != A_OK) goto CL_4;
                a_pay_take(&L[64], 0);
                a_pay_clear();
                a_lin = 3145810;
                a_mov(&L[63], &L[64]);
                a_name(L[63], D + 3);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 83 "ts.atm"
                a_lin = 3145811;
                if ((st = a_mul(&L[65], L[53], L[63])) != A_OK) goto CL_4;
                if ((st = a_div(&L[66], L[65], a_int((AInt)1000000))) != A_OK) goto CL_4;
                a_clr(&L[65]);
                if ((st = a_add(&L[62], L[62], L[66])) != A_OK) goto CL_4;
                a_clr(&L[66]);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 84 "ts.atm"
                a_lin = 3145812;
                if ((st = a_mod(&L[67], L[62], L[4])) != A_OK) goto CL_4;
                if ((st = a_mod(&L[68], L[62], L[21])) != A_OK) goto CL_4;
                if ((st = a_sub(&L[22], L[67], L[68])) != A_OK) goto CL_4;
                a_clr(&L[67]);
                a_clr(&L[68]);
CL_4: A_UNUSED;
                a_depth = D + 3;
                a_unname(&L[63], 1, D + 3);
                a_clrs(&L[63], 6);
                a_depth = D + 2;
                if (a_ndrop) st = a_drop_flush(st);
                if (st == A_BREAK) {
                    st = A_OK;
                    a_settop(base);
                    a_pay_take(&L[52], 0);
                    a_pay_clear();
                    goto LE_2;
                }
                if (st == A_SKIP) {
                    st = A_OK;
                    a_settop(base);
                    goto LE_3;
                }
                if (st != A_OK) {
                    a_settop(base);
                    goto CL_1;
                }
            }
LE_3: ;
        }
        a_clr(&L[52]);
LE_2: ;
CL_1: A_UNUSED;
        a_depth = D + 2;
LW_2: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 2;
            return A_AWAIT;
AW_2:
            base = a_top;
            a_lin = 3145812;
            a_depth = D + 2;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
        a_unname(&L[53], 1, D + 2);
        a_unname(&L[62], 2, D + 2);
        a_clrs(&L[53], 16);
        a_depth = D + 1;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pushc(L[52]);
    a_clr(&L[52]);
    a_pay_pull(1);
    a_join_key = &L[33];
    st = A_JOIN;
    goto CL_0;
CL_0:
    return st;
}

// line 45
static AStatus atm_T6 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    int n1 A_UNUSED = 0;
    int n2 A_UNUSED = 0;
    int n3 A_UNUSED = 0;
    int n4 A_UNUSED = 0;
    int n5 A_UNUSED = 0;
    int n6 A_UNUSED = 0;
    int n7 A_UNUSED = 0;
    int n8 A_UNUSED = 0;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
        case 3: goto AW_3;
        case 4: goto AW_4;
        case 5: goto AW_5;
        case 6: goto AW_6;
        case 7: goto AW_7;
    }
    {
        a_depth = D + 0;
#line 46 "ts.atm"
        a_lin = 3145774;
        if ((st = a_index(&L[1], atm_G_main_sdl, atm_K[6])) != A_OK) goto CL_1;
        a_pushc(atm_K[7]);
        n1 = 1;
        {
            int b = a_top - n1;
            a_lin = 3145774;
            if ((st = a_call(L[1], b)) != A_OK) goto CL_1;
            n0 = a_top - b;
        }
        a_clr(&L[1]);
        {
            int b = a_top - n0;
            a_lin = 3145774;
            if ((st = a_call(atm_g_assert, b)) != A_OK) goto CL_1;
            a_ret1(&L[0], b);
        }
        a_lin = 3145774;
        a_mov(&L[2], &L[0]);
        if ((st = a_pin(&L[2])) != A_OK) goto CL_1;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 47 "ts.atm"
        a_lin = 3145775;
        if ((st = a_index(&L[3], atm_G_main_sdl, atm_K[8])) != A_OK) goto CL_1;
        a_pushc(L[2]);
        n3 = 1;
        {
            int b = a_top - n3;
            a_lin = 3145775;
            if ((st = a_call(L[3], b)) != A_OK) goto CL_1;
            n2 = a_top - b;
        }
        a_clr(&L[3]);
        a_lin = 3145775;
        a_adj(n2, 2);
        a_pop(&L[5]);
        a_pop(&L[4]);
        a_name(L[4], D + 0);
        a_name(L[5], D + 0);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 49 "ts.atm"
        a_lin = 3145777;
        a_cpy(&L[8], atm_G_ts_atm_random_signal);
        n4 = 0;
        {
            int b = a_top - n4;
            a_lin = 3145777;
            if ((st = a_call(L[8], b)) != A_OK) goto CL_1;
            a_ret1(&L[7], b);
        }
        a_clr(&L[8]);
        a_lin = 3145777;
        a_mov(&L[6], &L[7]);
        a_name(L[6], D + 0);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 51 "ts.atm"
        a_lin = 3145779;
        if ((st = a_index(&L[11], atm_g_math, atm_K[4])) != A_OK) goto CL_1;
        if ((st = a_idiv(&L[12], atm_G_main_W, a_int((AInt)5ULL))) != A_OK) goto CL_1;
        a_pushc(a_int((AInt)0ULL));
        a_pushm(&L[12]);
        n5 = 2;
        {
            int b = a_top - n5;
            a_lin = 3145779;
            if ((st = a_call(L[11], b)) != A_OK) goto CL_1;
            a_ret1(&L[10], b);
        }
        a_clr(&L[11]);
        if ((st = a_add(&L[13], a_int((AInt)1ULL), L[10])) != A_OK) goto CL_1;
        a_clr(&L[10]);
        a_cpy(&L[15], atm_G_ts_atm_random_signal);
        n6 = 0;
        {
            int b = a_top - n6;
            a_lin = 3145779;
            if ((st = a_call(L[15], b)) != A_OK) goto CL_1;
            a_ret1(&L[14], b);
        }
        a_clr(&L[15]);
        if ((st = a_mul(&L[9], L[13], L[14])) != A_OK) goto CL_1;
        a_clr(&L[13]);
        a_clr(&L[14]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 52 "ts.atm"
        a_lin = 3145780;
        if ((st = a_index(&L[18], atm_g_math, atm_K[4])) != A_OK) goto CL_1;
        if ((st = a_idiv(&L[19], atm_G_main_H, a_int((AInt)5ULL))) != A_OK) goto CL_1;
        a_pushc(a_int((AInt)0ULL));
        a_pushm(&L[19]);
        n7 = 2;
        {
            int b = a_top - n7;
            a_lin = 3145780;
            if ((st = a_call(L[18], b)) != A_OK) goto CL_1;
            a_ret1(&L[17], b);
        }
        a_clr(&L[18]);
        if ((st = a_add(&L[20], a_int((AInt)1ULL), L[17])) != A_OK) goto CL_1;
        a_clr(&L[17]);
        if ((st = a_mul(&L[16], L[20], L[6])) != A_OK) goto CL_1;
        a_clr(&L[20]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 54 "ts.atm"
        a_lin = 3145782;
        if ((st = a_div(&L[21], L[4], atm_G_ts_atm_METEOR_FRAMES)) != A_OK) goto CL_1;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 55 "ts.atm"
        a_lin = 3145783;
        a_lin = 3145783;
        a_cpy(&L[22], a_int((AInt)0ULL));
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 57 "ts.atm"
        a_lin = 3145785;
        {
            a_depth = D + 1;
#line 57 "ts.atm"
            a_lin = 3145785;
            if ((st = a_index(&L[27], atm_g_math, atm_K[4])) != A_OK) goto CL_2;
            a_pushc(a_int((AInt)0ULL));
            a_pushc(atm_G_main_W);
            n8 = 2;
            {
                int b = a_top - n8;
                a_lin = 3145786;
                if ((st = a_call(L[27], b)) != A_OK) goto CL_2;
                a_ret1(&L[26], b);
            }
            a_clr(&L[27]);
            a_lin = 3145785;
            a_mov(&L[25], &L[26]);
            a_name(L[25], D + 1);
            if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_2;
#line 58 "ts.atm"
            a_lin = 3145786;
            a_set(&L[30], a_bool(a_eq(L[6], a_int((AInt)1ULL))));
            if (a_truthy(L[30])) {
                a_clr(&L[30]);
                {
                    a_depth = D + 2;
#line 59 "ts.atm"
                    a_lin = 3145787;
                    a_cpy(&L[29], a_int((AInt)0ULL));
CL_3: A_UNUSED;
                    a_depth = D + 2;
                    a_depth = D + 1;
                    if (a_ndrop) st = a_drop_flush(st);
                    if (st != A_OK) {
                        a_settop(base);
                        goto CL_2;
                    }
                }
            } else {
                a_clr(&L[30]);
                if (a_truthy(a_bool(1))) {
                    {
                        a_depth = D + 2;
#line 59 "ts.atm"
                        a_lin = 3145787;
                        a_cpy(&L[29], atm_G_main_H);
CL_4: A_UNUSED;
                        a_depth = D + 2;
                        a_depth = D + 1;
                        if (a_ndrop) st = a_drop_flush(st);
                        if (st != A_OK) {
                            a_settop(base);
                            goto CL_2;
                        }
                    }
                } else {
                    a_clr(&L[29]);
                }
            }
            a_lin = 3145786;
            a_mov(&L[28], &L[29]);
            a_name(L[28], D + 1);
            if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_2;
#line 57 "ts.atm"
            a_lin = 3145785;
            a_set(&L[31], a_tab());
            a_born(L[31], atm_K[0]);
            a_born(L[31], L[25]);
            if ((st = a_setindex(L[31], atm_K[0], L[25])) != A_OK) goto CL_2;
            a_born(L[31], atm_K[1]);
            a_born(L[31], L[28]);
            if ((st = a_setindex(L[31], atm_K[1], L[28])) != A_OK) goto CL_2;
            a_born(L[31], atm_K[2]);
            a_born(L[31], L[21]);
            if ((st = a_setindex(L[31], atm_K[2], L[21])) != A_OK) goto CL_2;
            a_born(L[31], atm_K[3]);
            a_born(L[31], L[5]);
            if ((st = a_setindex(L[31], atm_K[3], L[5])) != A_OK) goto CL_2;
            a_mov(&L[24], &L[31]);
CL_2: A_UNUSED;
            a_depth = D + 1;
            a_unname(&L[25], 1, D + 1);
            a_unname(&L[28], 1, D + 1);
            a_clrs(&L[25], 7);
            a_depth = D + 0;
            if (a_ndrop) st = a_drop_flush(st);
            if (st != A_OK) {
                a_settop(base);
                goto CL_1;
            }
        }
        a_lin = 3145785;
        a_mov(&L[23], &L[24]);
        a_name(L[23], D + 0);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 61 "ts.atm"
        a_lin = 3145789;
        a_set(&L[32], a_tab());
        a_born(L[32], atm_K[9]);
        a_born(L[32], atm_K[10]);
        if ((st = a_setindex(L[32], atm_K[9], atm_K[10])) != A_OK) goto CL_1;
        a_born(L[32], atm_K[11]);
        a_born(L[32], L[23]);
        if ((st = a_setindex(L[32], atm_K[11], L[23])) != A_OK) goto CL_1;
        a_lin = 3145789;
        if ((st = a_pub_set(NULL, L[32])) != A_OK) goto CL_1;
        a_clr(&L[32]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 66 "ts.atm"
        a_lin = 3145794;
        {
            a_depth = D + 1;
            a_lin = 3145794;
            if ((st = a_trail_spawn(t, 1)) != A_OK) goto CL_6;
            a_lin = 3145803;
            if ((st = a_trail_spawn(t, 2)) != A_OK) goto CL_6;
            a_lin = 3145807;
            if ((st = a_trail_spawn(t, 3)) != A_OK) goto CL_6;
            st = a_await_val(tr, a_bool(0));
            if (st == A_AWAIT) {
                tr->pc = 1;
                return A_AWAIT;
AW_1:
                base = a_top;
                a_lin = 3145794;
                a_depth = D + 1;
                st = a_resumed(tr, k);
            }
            if (st != A_OK) goto CL_6;
            a_pay_clear();
CL_6: A_UNUSED;
            a_depth = D + 1;
LW_2: ;
            if (a_trail_end(tr, 1, &st, base)) {
                a_trail_doom(t, 3);
                a_trail_doom(t, 2);
                tr->pc = 2;
                return A_AWAIT;
AW_2:
                base = a_top;
                a_lin = 3145794;
                a_depth = D + 1;
                st = a_pin_resumed(tr);
                goto LW_2;
            }
LW_3: ;
            if (a_trail_end(tr, 2, &st, base)) {
                a_trail_doom(t, 3);
                tr->pc = 3;
                return A_AWAIT;
AW_3:
                base = a_top;
                a_lin = 3145794;
                a_depth = D + 1;
                st = a_pin_resumed(tr);
                goto LW_3;
            }
LW_4: ;
            if (a_trail_end(tr, 3, &st, base)) {
                tr->pc = 4;
                return A_AWAIT;
AW_4:
                base = a_top;
                a_lin = 3145794;
                a_depth = D + 1;
                st = a_pin_resumed(tr);
                goto LW_4;
            }
            a_unname(&L[35], 1, D + 1);
            a_unname(&L[53], 1, D + 1);
            a_unname(&L[62], 2, D + 1);
            a_clrs(&L[34], 35);
            a_depth = D + 0;
            if (a_ndrop) st = a_drop_flush(st);
            if (st==A_JOIN && a_join_key==&L[33]) {
                st = A_OK;
                a_settop(base);
                a_pay_take(&t->ret, 0);
                a_pay_clear();
                goto LE_5;
            }
            if (st != A_OK) {
                a_settop(base);
                goto CL_1;
            }
        }
        a_clr(&t->ret);
LE_5: ;
CL_1: A_UNUSED;
        a_depth = D + 0;
        st = a_blk_xfer(st, &t->ret, 1);
LW_5: ;
        if (a_conf_end(tr, &st, base)) {
            a_orph_doom(tr);
            a_pin_doom(&L[2]);
            tr->pc = 5;
            return A_AWAIT;
AW_5:
            base = a_top;
            a_lin = 3145794;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_5;
        }
LW_6: ;
        if (a_pin_end(tr, &L[2], &st, base)) {
            a_orph_doom(tr);
            tr->pc = 6;
            return A_AWAIT;
AW_6:
            base = a_top;
            a_lin = 3145794;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_6;
        }
LW_7: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 7;
            return A_AWAIT;
AW_7:
            base = a_top;
            a_lin = 3145794;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_7;
        }
        a_pin_clr(&L[2]);
        a_unname(&L[2], 1, D + 0);
        a_unname(&L[4], 3, D + 0);
        a_unname(&L[9], 1, D + 0);
        a_unname(&L[16], 1, D + 0);
        a_unname(&L[21], 3, D + 0);
        a_unname(&L[25], 1, D + 0);
        a_unname(&L[28], 1, D + 0);
        a_unname(&L[35], 1, D + 0);
        a_unname(&L[53], 1, D + 0);
        a_unname(&L[62], 2, D + 0);
        a_clrs(&L[0], 69);
        a_depth = D + -1;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    goto CL_0;
CL_0:
    if (st == A_RETURN) {
        st = A_OK;
        a_pay_take(&t->ret, 0);
        a_pay_clear();
    }
    return st;
}

static const ATrailD atm_P6_T[] = {
    { atm_T6, -1, 1, -1, 0 },
    { atm_T6_1, 0, 4, 2, 2 },
    { atm_T6_2, 0, -1, 3, 2 },
    { atm_T6_3, 0, -1, -1, 2 },
    { atm_T6_4, 1, -1, 5, 4 },
    { atm_T6_5, 1, -1, -1, 4 },
};
static const AProto atm_P6 = { 69, 0, 0, 6, atm_P6_T };

// line 96
static AStatus atm_T7_1 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
    }
    {
        a_depth = D + 2;
#line 97 "ts.atm"
        a_lin = 3145825;
        a_lin = 3145825;
        st = a_await_val(tr, atm_K[12]);
        if (st == A_AWAIT) {
            tr->pc = 1;
            return A_AWAIT;
AW_1:
            base = a_top;
            a_lin = 3145825;
            a_depth = D + 2;
            st = a_resumed(tr, k);
        }
        if (st != A_OK) goto CL_1;
        a_pay_take(&L[22], 0);
        a_pay_clear();
CL_1: A_UNUSED;
        a_depth = D + 2;
LW_2: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 2;
            return A_AWAIT;
AW_2:
            base = a_top;
            a_lin = 3145825;
            a_depth = D + 2;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
        a_depth = D + 1;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pushc(L[22]);
    a_clr(&L[22]);
    a_pay_pull(1);
    a_join_key = &L[21];
    st = A_JOIN;
    goto CL_0;
CL_0:
    return st;
}

// line 98
static AStatus atm_T7_2 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
    }
    {
        a_depth = D + 2;
#line 99 "ts.atm"
        a_lin = 3145827;
        a_cpy(&L[24], atm_G_ts_atm_Move_T);
        a_set(&L[25], a_tab());
        a_set(&L[26], a_tab());
        if ((st = a_div(&L[27], atm_G_main_W, a_int((AInt)3ULL))) != A_OK) goto CL_1;
        if ((st = a_index(&L[28], L[0], atm_K[0])) != A_OK) goto CL_1;
        if ((st = a_mul(&L[29], L[27], L[28])) != A_OK) goto CL_1;
        a_clr(&L[27]);
        a_clr(&L[28]);
        a_born(L[26], atm_K[0]);
        a_born(L[26], L[29]);
        if ((st = a_setindex(L[26], atm_K[0], L[29])) != A_OK) goto CL_1;
        a_clr(&L[29]);
        a_born(L[26], atm_K[1]);
        a_born(L[26], L[2]);
        if ((st = a_setindex(L[26], atm_K[1], L[2])) != A_OK) goto CL_1;
        a_pushc(L[5]);
        a_pushm(&L[26]);
        n0 = 2;
        a_args_pack(L[25], n0);
        a_lin = 3145827;
        {
            APatt* p0 = a_pt_spawn(L[24], L[25]);
            st = a_await(tr, p0);
        }
        a_clr(&L[24]);
        a_clr(&L[25]);
        if (st == A_AWAIT) {
            tr->pc = 1;
            return A_AWAIT;
AW_1:
            base = a_top;
            a_lin = 3145827;
            a_depth = D + 2;
            st = a_resumed(tr, k);
        }
        if (st != A_OK) goto CL_1;
        a_pay_take(&L[23], 0);
        a_pay_clear();
CL_1: A_UNUSED;
        a_depth = D + 2;
LW_2: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 2;
            return A_AWAIT;
AW_2:
            base = a_top;
            a_lin = 3145827;
            a_depth = D + 2;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
        a_clrs(&L[24], 6);
        a_depth = D + 1;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pushc(L[23]);
    a_clr(&L[23]);
    a_pay_pull(1);
    a_join_key = &L[21];
    st = A_JOIN;
    goto CL_0;
CL_0:
    return st;
}

// line 100
static AStatus atm_T7_3 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
    }
    {
        a_depth = D + 2;
#line 101 "ts.atm"
        a_lin = 3145829;
        while (1) {
            {
                a_depth = D + 3;
#line 101 "ts.atm"
                a_lin = 3145829;
                a_lin = 3145829;
                st = a_await_val(tr, atm_K[15]);
                if (st == A_AWAIT) {
                    tr->pc = 1;
                    return A_AWAIT;
AW_1:
                    base = a_top;
                    a_lin = 3145829;
                    a_depth = D + 3;
                    st = a_resumed(tr, k);
                }
                if (st != A_OK) goto CL_4;
                a_pay_clear();
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 102 "ts.atm"
                a_lin = 3145830;
                if ((st = a_index(&L[31], atm_G_main_sdl, atm_K[19])) != A_OK) goto CL_4;
                if ((st = a_index(&L[32], L[5], atm_K[0])) != A_OK) goto CL_4;
                if ((st = a_index(&L[33], L[5], atm_K[1])) != A_OK) goto CL_4;
                if ((st = a_index(&L[34], L[5], atm_K[2])) != A_OK) goto CL_4;
                if ((st = a_index(&L[35], L[5], atm_K[3])) != A_OK) goto CL_4;
                a_pushc(atm_G_ts_atm_SHOT_COLOR);
                a_pushm(&L[32]);
                a_pushm(&L[33]);
                a_pushm(&L[34]);
                a_pushm(&L[35]);
                n0 = 5;
                {
                    int b = a_top - n0;
                    a_lin = 3145830;
                    if ((st = a_call(L[31], b)) != A_OK) goto CL_4;
                    a_settop(b);
                }
                a_clr(&L[31]);
CL_4: A_UNUSED;
                a_depth = D + 3;
                a_clrs(&L[31], 5);
                a_depth = D + 2;
                if (a_ndrop) st = a_drop_flush(st);
                if (st == A_BREAK) {
                    st = A_OK;
                    a_settop(base);
                    a_pay_take(&L[30], 0);
                    a_pay_clear();
                    goto LE_2;
                }
                if (st == A_SKIP) {
                    st = A_OK;
                    a_settop(base);
                    goto LE_3;
                }
                if (st != A_OK) {
                    a_settop(base);
                    goto CL_1;
                }
            }
LE_3: ;
        }
        a_clr(&L[30]);
LE_2: ;
CL_1: A_UNUSED;
        a_depth = D + 2;
LW_2: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 2;
            return A_AWAIT;
AW_2:
            base = a_top;
            a_lin = 3145830;
            a_depth = D + 2;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
        a_clrs(&L[31], 5);
        a_depth = D + 1;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pushc(L[30]);
    a_clr(&L[30]);
    a_pay_pull(1);
    a_join_key = &L[21];
    st = A_JOIN;
    goto CL_0;
CL_0:
    return st;
}

// line 89
static AStatus atm_T7 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
        case 3: goto AW_3;
        case 4: goto AW_4;
        case 5: goto AW_5;
    }
    a_lin = 3145817;
    a_name_arg(L[0], D);
    a_name_arg(L[1], D);
    a_name_arg(L[2], D);
    {
        a_depth = D + 0;
#line 90 "ts.atm"
        a_lin = 3145818;
        if ((st = a_index(&L[3], atm_G_main_sdl, atm_K[13])) != A_OK) goto CL_1;
        if ((st = a_index(&L[4], atm_G_main_SND, atm_K[18])) != A_OK) goto CL_1;
        a_pushm(&L[4]);
        n0 = 1;
        {
            int b = a_top - n0;
            a_lin = 3145818;
            if ((st = a_call(L[3], b)) != A_OK) goto CL_1;
            a_settop(b);
        }
        a_clr(&L[3]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 91 "ts.atm"
        a_lin = 3145819;
        a_set(&L[6], a_tab());
        if ((st = a_index(&L[7], L[1], atm_K[0])) != A_OK) goto CL_1;
        if ((st = a_index(&L[8], L[0], atm_K[0])) != A_OK) goto CL_1;
        if ((st = a_index(&L[9], atm_G_ts_atm_SHOT_DIM, atm_K[2])) != A_OK) goto CL_1;
        if ((st = a_mul(&L[10], L[8], L[9])) != A_OK) goto CL_1;
        a_clr(&L[8]);
        a_clr(&L[9]);
        if ((st = a_div(&L[11], L[10], a_int((AInt)2ULL))) != A_OK) goto CL_1;
        a_clr(&L[10]);
        if ((st = a_add(&L[12], L[7], L[11])) != A_OK) goto CL_1;
        a_clr(&L[7]);
        a_clr(&L[11]);
        a_born(L[6], atm_K[0]);
        a_born(L[6], L[12]);
        if ((st = a_setindex(L[6], atm_K[0], L[12])) != A_OK) goto CL_1;
        a_clr(&L[12]);
        if ((st = a_index(&L[13], L[1], atm_K[1])) != A_OK) goto CL_1;
        if ((st = a_index(&L[14], atm_G_ts_atm_SHOT_DIM, atm_K[3])) != A_OK) goto CL_1;
        if ((st = a_div(&L[15], L[14], a_int((AInt)2ULL))) != A_OK) goto CL_1;
        a_clr(&L[14]);
        if ((st = a_sub(&L[16], L[13], L[15])) != A_OK) goto CL_1;
        a_clr(&L[13]);
        a_clr(&L[15]);
        a_born(L[6], atm_K[1]);
        a_born(L[6], L[16]);
        if ((st = a_setindex(L[6], atm_K[1], L[16])) != A_OK) goto CL_1;
        a_clr(&L[16]);
        if ((st = a_index(&L[17], atm_G_ts_atm_SHOT_DIM, atm_K[2])) != A_OK) goto CL_1;
        a_born(L[6], atm_K[2]);
        a_born(L[6], L[17]);
        if ((st = a_setindex(L[6], atm_K[2], L[17])) != A_OK) goto CL_1;
        a_clr(&L[17]);
        if ((st = a_index(&L[18], atm_G_ts_atm_SHOT_DIM, atm_K[3])) != A_OK) goto CL_1;
        a_born(L[6], atm_K[3]);
        a_born(L[6], L[18]);
        if ((st = a_setindex(L[6], atm_K[3], L[18])) != A_OK) goto CL_1;
        a_clr(&L[18]);
        a_lin = 3145819;
        a_mov(&L[5], &L[6]);
        a_name(L[5], D + 0);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 92 "ts.atm"
        a_lin = 3145820;
        a_set(&L[19], a_tab());
        if ((st = a_index(&L[20], L[0], atm_K[9])) != A_OK) goto CL_1;
        a_born(L[19], atm_K[9]);
        a_born(L[19], L[20]);
        if ((st = a_setindex(L[19], atm_K[9], L[20])) != A_OK) goto CL_1;
        a_clr(&L[20]);
        a_born(L[19], atm_K[11]);
        a_born(L[19], L[5]);
        if ((st = a_setindex(L[19], atm_K[11], L[5])) != A_OK) goto CL_1;
        a_lin = 3145820;
        if ((st = a_pub_set(NULL, L[19])) != A_OK) goto CL_1;
        a_clr(&L[19]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 96 "ts.atm"
        a_lin = 3145824;
        {
            a_depth = D + 1;
            a_lin = 3145824;
            if ((st = a_trail_spawn(t, 1)) != A_OK) goto CL_3;
            a_lin = 3145826;
            if ((st = a_trail_spawn(t, 2)) != A_OK) goto CL_3;
            a_lin = 3145828;
            if ((st = a_trail_spawn(t, 3)) != A_OK) goto CL_3;
            st = a_await_val(tr, a_bool(0));
            if (st == A_AWAIT) {
                tr->pc = 1;
                return A_AWAIT;
AW_1:
                base = a_top;
                a_lin = 3145824;
                a_depth = D + 1;
                st = a_resumed(tr, k);
            }
            if (st != A_OK) goto CL_3;
            a_pay_clear();
CL_3: A_UNUSED;
            a_depth = D + 1;
LW_2: ;
            if (a_trail_end(tr, 1, &st, base)) {
                a_trail_doom(t, 3);
                a_trail_doom(t, 2);
                tr->pc = 2;
                return A_AWAIT;
AW_2:
                base = a_top;
                a_lin = 3145824;
                a_depth = D + 1;
                st = a_pin_resumed(tr);
                goto LW_2;
            }
LW_3: ;
            if (a_trail_end(tr, 2, &st, base)) {
                a_trail_doom(t, 3);
                tr->pc = 3;
                return A_AWAIT;
AW_3:
                base = a_top;
                a_lin = 3145824;
                a_depth = D + 1;
                st = a_pin_resumed(tr);
                goto LW_3;
            }
LW_4: ;
            if (a_trail_end(tr, 3, &st, base)) {
                tr->pc = 4;
                return A_AWAIT;
AW_4:
                base = a_top;
                a_lin = 3145824;
                a_depth = D + 1;
                st = a_pin_resumed(tr);
                goto LW_4;
            }
            a_clrs(&L[22], 14);
            a_depth = D + 0;
            if (a_ndrop) st = a_drop_flush(st);
            if (st==A_JOIN && a_join_key==&L[21]) {
                st = A_OK;
                a_settop(base);
                a_pay_take(&t->ret, 0);
                a_pay_clear();
                goto LE_2;
            }
            if (st != A_OK) {
                a_settop(base);
                goto CL_1;
            }
        }
        a_clr(&t->ret);
LE_2: ;
CL_1: A_UNUSED;
        a_depth = D + 0;
LW_5: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 5;
            return A_AWAIT;
AW_5:
            base = a_top;
            a_lin = 3145824;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_5;
        }
        a_unname(&L[5], 1, D + 0);
        a_clrs(&L[3], 33);
        a_unname(&L[0], 3, D);
        a_depth = D + -1;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    goto CL_0;
CL_0:
    if (st == A_RETURN) {
        st = A_OK;
        a_pay_take(&t->ret, 0);
        a_pay_clear();
    }
    return st;
}

static const ATrailD atm_P7_T[] = {
    { atm_T7, -1, 1, -1, 0 },
    { atm_T7_1, 0, -1, 2, 2 },
    { atm_T7_2, 0, -1, 3, 2 },
    { atm_T7_3, 0, -1, -1, 2 },
};
static const AProto atm_P7 = { 36, 3, 0, 4, atm_P7_T };

// line 121
static AStatus atm_T8_2 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
    }
    {
        a_depth = D + 3;
#line 122 "ts.atm"
        a_lin = 3145850;
        while (1) {
            {
                a_depth = D + 4;
#line 122 "ts.atm"
                a_lin = 3145850;
                a_lin = 3145850;
                st = a_await_val(tr, atm_K[22]);
                if (st == A_AWAIT) {
                    tr->pc = 1;
                    return A_AWAIT;
AW_1:
                    base = a_top;
                    a_lin = 3145850;
                    a_depth = D + 4;
                    st = a_resumed(tr, k);
                }
                if (st != A_OK) goto CL_4;
                a_pay_take(&L[30], 0);
                a_pay_clear();
                a_lin = 3145850;
                a_mov(&L[29], &L[30]);
                a_name(L[29], D + 4);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 123 "ts.atm"
                a_lin = 3145851;
                if ((st = a_index(&L[31], L[29], atm_K[23])) != A_OK) goto CL_4;
                if ((st = a_index(&L[33], L[0], atm_K[24])) != A_OK) goto CL_4;
                if ((st = a_index(&L[34], L[33], atm_K[18])) != A_OK) goto CL_4;
                a_clr(&L[33]);
                if (a_is(L[31], L[34])) {
                    a_cpy(&L[32], (a_truthy(L[31]) ? L[31] : a_bool(1)));
                }
                a_clr(&L[34]);
                if (a_truthy(L[32])) {
                    a_clr(&L[32]);
                    {
                        a_depth = D + 5;
#line 124 "ts.atm"
                        a_lin = 3145852;
                        a_cpy(&L[35], atm_G_ts_atm_Shot);
                        if ((st = a_index(&L[36], L[0], atm_K[18])) != A_OK) goto CL_5;
                        a_set(&L[37], a_tab());
                        if ((st = a_index(&L[38], L[12], atm_K[0])) != A_OK) goto CL_5;
                        if ((st = a_index(&L[39], L[12], atm_K[2])) != A_OK) goto CL_5;
                        if ((st = a_div(&L[40], L[39], a_int((AInt)2ULL))) != A_OK) goto CL_5;
                        a_clr(&L[39]);
                        if ((st = a_add(&L[41], L[38], L[40])) != A_OK) goto CL_5;
                        a_clr(&L[38]);
                        a_clr(&L[40]);
                        a_born(L[37], atm_K[0]);
                        a_born(L[37], L[41]);
                        if ((st = a_setindex(L[37], atm_K[0], L[41])) != A_OK) goto CL_5;
                        a_clr(&L[41]);
                        if ((st = a_index(&L[42], L[12], atm_K[1])) != A_OK) goto CL_5;
                        if ((st = a_index(&L[43], L[12], atm_K[3])) != A_OK) goto CL_5;
                        if ((st = a_div(&L[44], L[43], a_int((AInt)2ULL))) != A_OK) goto CL_5;
                        a_clr(&L[43]);
                        if ((st = a_add(&L[45], L[42], L[44])) != A_OK) goto CL_5;
                        a_clr(&L[42]);
                        a_clr(&L[44]);
                        a_born(L[37], atm_K[1]);
                        a_born(L[37], L[45]);
                        if ((st = a_setindex(L[37], atm_K[1], L[45])) != A_OK) goto CL_5;
                        a_clr(&L[45]);
                        if ((st = a_index(&L[46], L[9], atm_K[1])) != A_OK) goto CL_5;
                        a_pushm(&L[36]);
                        a_pushm(&L[37]);
                        a_pushm(&L[46]);
                        n0 = 3;
                        a_lin = 3145852;
                        if ((st = a_spawn_pool(L[1])) != A_OK) goto CL_5;
                        if ((st = a_spawn(&L[47], L[35], L[1], a_top-n0)) != A_OK) goto CL_5;
                        a_clr(&L[35]);
                        a_clr(&L[47]);
CL_5: A_UNUSED;
                        a_depth = D + 5;
                        a_clrs(&L[35], 13);
                        a_depth = D + 4;
                        if (a_ndrop) st = a_drop_flush(st);
                        if (st != A_OK) {
                            a_settop(base);
                            goto CL_4;
                        }
                    }
                } else {
                    a_clr(&L[32]);
                    if ((st = a_index(&L[49], L[0], atm_K[24])) != A_OK) goto CL_4;
                    if ((st = a_index(&L[50], L[49], atm_K[25])) != A_OK) goto CL_4;
                    a_clr(&L[49]);
                    if ((st = a_index(&L[51], L[50], atm_K[26])) != A_OK) goto CL_4;
                    a_clr(&L[50]);
                    if (a_is(L[31], L[51])) {
                        a_cpy(&L[48], (a_truthy(L[31]) ? L[31] : a_bool(1)));
                    }
                    a_clr(&L[51]);
                    if (a_truthy(L[48])) {
                        a_clr(&L[48]);
                        {
                            a_depth = D + 5;
#line 125 "ts.atm"
                            a_lin = 3145853;
                            a_cpy(&L[52], L[24]);
                            if ((st = a_neg(&L[53], atm_G_main_W)) != A_OK) goto CL_6;
                            if ((st = a_div(&L[54], L[53], atm_G_ts_atm_SHIP_ACC_DIV)) != A_OK) goto CL_6;
                            a_clr(&L[53]);
                            a_lin = 3145853;
                            if ((st = a_setindex(L[52], atm_K[0], L[54])) != A_OK) goto CL_6;
                            a_clr(&L[54]);
                            a_clr(&L[52]);
CL_6: A_UNUSED;
                            a_depth = D + 5;
                            a_clrs(&L[52], 3);
                            a_depth = D + 4;
                            if (a_ndrop) st = a_drop_flush(st);
                            if (st != A_OK) {
                                a_settop(base);
                                goto CL_4;
                            }
                        }
                    } else {
                        a_clr(&L[48]);
                        if ((st = a_index(&L[56], L[0], atm_K[24])) != A_OK) goto CL_4;
                        if ((st = a_index(&L[57], L[56], atm_K[25])) != A_OK) goto CL_4;
                        a_clr(&L[56]);
                        if ((st = a_index(&L[58], L[57], atm_K[27])) != A_OK) goto CL_4;
                        a_clr(&L[57]);
                        if (a_is(L[31], L[58])) {
                            a_cpy(&L[55], (a_truthy(L[31]) ? L[31] : a_bool(1)));
                        }
                        a_clr(&L[58]);
                        if (a_truthy(L[55])) {
                            a_clr(&L[55]);
                            {
                                a_depth = D + 5;
#line 126 "ts.atm"
                                a_lin = 3145854;
                                a_cpy(&L[59], L[24]);
                                if ((st = a_div(&L[60], atm_G_main_W, atm_G_ts_atm_SHIP_ACC_DIV)) != A_OK) goto CL_7;
                                a_lin = 3145854;
                                if ((st = a_setindex(L[59], atm_K[0], L[60])) != A_OK) goto CL_7;
                                a_clr(&L[60]);
                                a_clr(&L[59]);
CL_7: A_UNUSED;
                                a_depth = D + 5;
                                a_clrs(&L[59], 2);
                                a_depth = D + 4;
                                if (a_ndrop) st = a_drop_flush(st);
                                if (st != A_OK) {
                                    a_settop(base);
                                    goto CL_4;
                                }
                            }
                        } else {
                            a_clr(&L[55]);
                            if ((st = a_index(&L[62], L[0], atm_K[24])) != A_OK) goto CL_4;
                            if ((st = a_index(&L[63], L[62], atm_K[25])) != A_OK) goto CL_4;
                            a_clr(&L[62]);
                            if ((st = a_index(&L[64], L[63], atm_K[28])) != A_OK) goto CL_4;
                            a_clr(&L[63]);
                            if (a_is(L[31], L[64])) {
                                a_cpy(&L[61], (a_truthy(L[31]) ? L[31] : a_bool(1)));
                            }
                            a_clr(&L[64]);
                            if (a_truthy(L[61])) {
                                a_clr(&L[61]);
                                {
                                    a_depth = D + 5;
#line 127 "ts.atm"
                                    a_lin = 3145855;
                                    a_cpy(&L[65], L[24]);
                                    if ((st = a_neg(&L[66], atm_G_main_H)) != A_OK) goto CL_8;
                                    if ((st = a_div(&L[67], L[66], atm_G_ts_atm_SHIP_ACC_DIV)) != A_OK) goto CL_8;
                                    a_clr(&L[66]);
                                    a_lin = 3145855;
                                    if ((st = a_setindex(L[65], atm_K[1], L[67])) != A_OK) goto CL_8;
                                    a_clr(&L[67]);
                                    a_clr(&L[65]);
CL_8: A_UNUSED;
                                    a_depth = D + 5;
                                    a_clrs(&L[65], 3);
                                    a_depth = D + 4;
                                    if (a_ndrop) st = a_drop_flush(st);
                                    if (st != A_OK) {
                                        a_settop(base);
                                        goto CL_4;
                                    }
                                }
                            } else {
                                a_clr(&L[61]);
                                if ((st = a_index(&L[69], L[0], atm_K[24])) != A_OK) goto CL_4;
                                if ((st = a_index(&L[70], L[69], atm_K[25])) != A_OK) goto CL_4;
                                a_clr(&L[69]);
                                if ((st = a_index(&L[71], L[70], atm_K[29])) != A_OK) goto CL_4;
                                a_clr(&L[70]);
                                if (a_is(L[31], L[71])) {
                                    a_cpy(&L[68], (a_truthy(L[31]) ? L[31] : a_bool(1)));
                                }
                                a_clr(&L[71]);
                                if (a_truthy(L[68])) {
                                    a_clr(&L[68]);
                                    {
                                        a_depth = D + 5;
#line 128 "ts.atm"
                                        a_lin = 3145856;
                                        a_cpy(&L[72], L[24]);
                                        if ((st = a_div(&L[73], atm_G_main_H, atm_G_ts_atm_SHIP_ACC_DIV)) != A_OK) goto CL_9;
                                        a_lin = 3145856;
                                        if ((st = a_setindex(L[72], atm_K[1], L[73])) != A_OK) goto CL_9;
                                        a_clr(&L[73]);
                                        a_clr(&L[72]);
CL_9: A_UNUSED;
                                        a_depth = D + 5;
                                        a_clrs(&L[72], 2);
                                        a_depth = D + 4;
                                        if (a_ndrop) st = a_drop_flush(st);
                                        if (st != A_OK) {
                                            a_settop(base);
                                            goto CL_4;
                                        }
                                    }
                                } else {
                                    a_clr(&L[68]);
                                }
                            }
                        }
                    }
                }
                a_clr(&L[31]);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 130 "ts.atm"
                a_lin = 3145858;
                if ((st = a_index(&L[74], L[29], atm_K[23])) != A_OK) goto CL_4;
                a_lin = 3145858;
                a_name(L[74], D + 0);
                if ((st = a_chk_store(L[74], D + 0)) != A_OK) goto CL_4;
                a_mov(&L[26], &L[74]);
CL_4: A_UNUSED;
                a_depth = D + 4;
                a_unname(&L[29], 1, D + 4);
                a_clrs(&L[29], 46);
                a_depth = D + 3;
                if (a_ndrop) st = a_drop_flush(st);
                if (st == A_BREAK) {
                    st = A_OK;
                    a_settop(base);
                    a_pay_take(&L[28], 0);
                    a_pay_clear();
                    goto LE_2;
                }
                if (st == A_SKIP) {
                    st = A_OK;
                    a_settop(base);
                    goto LE_3;
                }
                if (st != A_OK) {
                    a_settop(base);
                    goto CL_1;
                }
            }
LE_3: ;
        }
        a_clr(&L[28]);
LE_2: ;
CL_1: A_UNUSED;
        a_depth = D + 3;
LW_2: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 2;
            return A_AWAIT;
AW_2:
            base = a_top;
            a_lin = 3145858;
            a_depth = D + 3;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
        a_unname(&L[29], 1, D + 3);
        a_clrs(&L[29], 46);
        a_depth = D + 2;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pay_clear();
    a_pay_addc(L[28]);
    a_clr(&L[28]);
    goto CL_0;
CL_0:
    return st;
}

// line 132
static AStatus atm_T8_3 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
    }
    {
        a_depth = D + 3;
#line 133 "ts.atm"
        a_lin = 3145861;
        while (1) {
            {
                a_depth = D + 4;
#line 133 "ts.atm"
                a_lin = 3145861;
                a_lin = 3145861;
                st = a_await_val(tr, atm_K[30]);
                if (st == A_AWAIT) {
                    tr->pc = 1;
                    return A_AWAIT;
AW_1:
                    base = a_top;
                    a_lin = 3145861;
                    a_depth = D + 4;
                    st = a_resumed(tr, k);
                }
                if (st != A_OK) goto CL_4;
                a_pay_clear();
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 134 "ts.atm"
                a_lin = 3145862;
                a_lin = 3145862;
                a_cpy(&L[26], a_nil());
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 135 "ts.atm"
                a_lin = 3145863;
                a_set(&L[76], a_tab());
                a_born(L[76], atm_K[0]);
                a_born(L[76], a_int((AInt)0ULL));
                if ((st = a_setindex(L[76], atm_K[0], a_int((AInt)0ULL))) != A_OK) goto CL_4;
                a_born(L[76], atm_K[1]);
                a_born(L[76], a_int((AInt)0ULL));
                if ((st = a_setindex(L[76], atm_K[1], a_int((AInt)0ULL))) != A_OK) goto CL_4;
                a_lin = 3145863;
                a_name(L[76], D + 0);
                if ((st = a_chk_store(L[76], D + 0)) != A_OK) goto CL_4;
                a_mov(&L[24], &L[76]);
CL_4: A_UNUSED;
                a_depth = D + 4;
                a_clrs(&L[76], 1);
                a_depth = D + 3;
                if (a_ndrop) st = a_drop_flush(st);
                if (st == A_BREAK) {
                    st = A_OK;
                    a_settop(base);
                    a_pay_take(&L[75], 0);
                    a_pay_clear();
                    goto LE_2;
                }
                if (st == A_SKIP) {
                    st = A_OK;
                    a_settop(base);
                    goto LE_3;
                }
                if (st != A_OK) {
                    a_settop(base);
                    goto CL_1;
                }
            }
LE_3: ;
        }
        a_clr(&L[75]);
LE_2: ;
CL_1: A_UNUSED;
        a_depth = D + 3;
LW_2: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 2;
            return A_AWAIT;
AW_2:
            base = a_top;
            a_lin = 3145863;
            a_depth = D + 3;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
        a_clrs(&L[76], 1);
        a_depth = D + 2;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pay_clear();
    a_pay_addc(L[75]);
    a_clr(&L[75]);
    goto CL_0;
CL_0:
    return st;
}

// line 120
static AStatus atm_T8_1 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
        case 3: goto AW_3;
        case 4: goto AW_4;
    }
    {
        a_depth = D + 1;
#line 121 "ts.atm"
        a_lin = 3145849;
        {
            a_depth = D + 2;
            a_lin = 3145849;
            if ((st = a_trail_spawn(t, 2)) != A_OK) goto CL_2;
            a_lin = 3145860;
            if ((st = a_trail_spawn(t, 3)) != A_OK) goto CL_2;
            st = a_await_val(tr, a_bool(0));
            if (st == A_AWAIT) {
                tr->pc = 1;
                return A_AWAIT;
AW_1:
                base = a_top;
                a_lin = 3145849;
                a_depth = D + 2;
                st = a_resumed(tr, k);
            }
            if (st != A_OK) goto CL_2;
            a_pay_clear();
CL_2: A_UNUSED;
            a_depth = D + 2;
LW_2: ;
            if (a_trail_end(tr, 2, &st, base)) {
                a_trail_doom(t, 3);
                tr->pc = 2;
                return A_AWAIT;
AW_2:
                base = a_top;
                a_lin = 3145849;
                a_depth = D + 2;
                st = a_pin_resumed(tr);
                goto LW_2;
            }
LW_3: ;
            if (a_trail_end(tr, 3, &st, base)) {
                tr->pc = 3;
                return A_AWAIT;
AW_3:
                base = a_top;
                a_lin = 3145849;
                a_depth = D + 2;
                st = a_pin_resumed(tr);
                goto LW_3;
            }
            a_unname(&L[29], 1, D + 2);
            a_clrs(&L[28], 49);
            a_depth = D + 1;
            if (a_ndrop) st = a_drop_flush(st);
            if (st != A_OK) {
                a_settop(base);
                goto CL_1;
            }
        }
        a_clr(&L[27]);
CL_1: A_UNUSED;
        a_depth = D + 1;
LW_4: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 4;
            return A_AWAIT;
AW_4:
            base = a_top;
            a_lin = 3145849;
            a_depth = D + 1;
            st = a_pin_resumed(tr);
            goto LW_4;
        }
        a_unname(&L[29], 1, D + 1);
        a_clrs(&L[28], 49);
        a_depth = D + 0;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pay_clear();
    a_pay_addc(L[27]);
    a_clr(&L[27]);
    goto CL_0;
CL_0:
    return st;
}

// line 140
static AStatus atm_T8_4 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
    }
    {
        a_depth = D + 2;
#line 140 "ts.atm"
        a_lin = 3145868;
        a_lin = 3145868;
        st = a_await_val(tr, atm_K[12]);
        if (st == A_AWAIT) {
            tr->pc = 1;
            return A_AWAIT;
AW_1:
            base = a_top;
            a_lin = 3145868;
            a_depth = D + 2;
            st = a_resumed(tr, k);
        }
        if (st != A_OK) goto CL_1;
        a_pay_clear();
CL_1: A_UNUSED;
        a_depth = D + 2;
LW_2: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 2;
            return A_AWAIT;
AW_2:
            base = a_top;
            a_lin = 3145868;
            a_depth = D + 2;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
        a_depth = D + 1;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pay_pull(0);
    a_join_key = &L[77];
    st = A_JOIN;
    goto CL_0;
CL_0:
    return st;
}

// line 141
static AStatus atm_T8_6 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
    }
    {
        a_depth = D + 4;
#line 142 "ts.atm"
        a_lin = 3145870;
        while (1) {
            {
                a_depth = D + 5;
#line 142 "ts.atm"
                a_lin = 3145870;
                a_lin = 3145870;
                st = a_await_val(tr, atm_K[15]);
                if (st == A_AWAIT) {
                    tr->pc = 1;
                    return A_AWAIT;
AW_1:
                    base = a_top;
                    a_lin = 3145870;
                    a_depth = D + 5;
                    st = a_resumed(tr, k);
                }
                if (st != A_OK) goto CL_4;
                a_pay_clear();
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 143 "ts.atm"
                a_lin = 3145871;
                a_cpy(&L[81], L[26]);
                if ((st = a_index(&L[83], L[0], atm_K[24])) != A_OK) goto CL_4;
                if ((st = a_index(&L[84], L[83], atm_K[25])) != A_OK) goto CL_4;
                a_clr(&L[83]);
                if ((st = a_index(&L[85], L[84], atm_K[26])) != A_OK) goto CL_4;
                a_clr(&L[84]);
                if (a_is(L[81], L[85])) {
                    a_cpy(&L[82], (a_truthy(L[81]) ? L[81] : a_bool(1)));
                }
                a_clr(&L[85]);
                if (a_truthy(L[82])) {
                    a_clr(&L[82]);
                    {
                        a_depth = D + 6;
#line 144 "ts.atm"
                        a_lin = 3145872;
                        if ((st = a_index(&L[86], L[0], atm_K[24])) != A_OK) goto CL_5;
                        if ((st = a_index(&L[87], L[86], atm_K[31])) != A_OK) goto CL_5;
                        a_clr(&L[86]);
                        if ((st = a_index(&L[88], L[87], atm_K[26])) != A_OK) goto CL_5;
                        a_clr(&L[87]);
                        a_mov(&L[80], &L[88]);
CL_5: A_UNUSED;
                        a_depth = D + 6;
                        a_clrs(&L[86], 3);
                        a_depth = D + 5;
                        if (a_ndrop) st = a_drop_flush(st);
                        if (st != A_OK) {
                            a_settop(base);
                            goto CL_4;
                        }
                    }
                } else {
                    a_clr(&L[82]);
                    if ((st = a_index(&L[90], L[0], atm_K[24])) != A_OK) goto CL_4;
                    if ((st = a_index(&L[91], L[90], atm_K[25])) != A_OK) goto CL_4;
                    a_clr(&L[90]);
                    if ((st = a_index(&L[92], L[91], atm_K[27])) != A_OK) goto CL_4;
                    a_clr(&L[91]);
                    if (a_is(L[81], L[92])) {
                        a_cpy(&L[89], (a_truthy(L[81]) ? L[81] : a_bool(1)));
                    }
                    a_clr(&L[92]);
                    if (a_truthy(L[89])) {
                        a_clr(&L[89]);
                        {
                            a_depth = D + 6;
#line 145 "ts.atm"
                            a_lin = 3145873;
                            if ((st = a_index(&L[93], L[0], atm_K[24])) != A_OK) goto CL_6;
                            if ((st = a_index(&L[94], L[93], atm_K[31])) != A_OK) goto CL_6;
                            a_clr(&L[93]);
                            if ((st = a_index(&L[95], L[94], atm_K[27])) != A_OK) goto CL_6;
                            a_clr(&L[94]);
                            a_mov(&L[80], &L[95]);
CL_6: A_UNUSED;
                            a_depth = D + 6;
                            a_clrs(&L[93], 3);
                            a_depth = D + 5;
                            if (a_ndrop) st = a_drop_flush(st);
                            if (st != A_OK) {
                                a_settop(base);
                                goto CL_4;
                            }
                        }
                    } else {
                        a_clr(&L[89]);
                        if ((st = a_index(&L[97], L[0], atm_K[24])) != A_OK) goto CL_4;
                        if ((st = a_index(&L[98], L[97], atm_K[25])) != A_OK) goto CL_4;
                        a_clr(&L[97]);
                        if ((st = a_index(&L[99], L[98], atm_K[28])) != A_OK) goto CL_4;
                        a_clr(&L[98]);
                        if (a_is(L[81], L[99])) {
                            a_cpy(&L[96], (a_truthy(L[81]) ? L[81] : a_bool(1)));
                        }
                        a_clr(&L[99]);
                        if (a_truthy(L[96])) {
                            a_clr(&L[96]);
                            {
                                a_depth = D + 6;
#line 146 "ts.atm"
                                a_lin = 3145874;
                                if ((st = a_index(&L[100], L[0], atm_K[24])) != A_OK) goto CL_7;
                                if ((st = a_index(&L[101], L[100], atm_K[31])) != A_OK) goto CL_7;
                                a_clr(&L[100]);
                                if ((st = a_index(&L[102], L[101], atm_K[28])) != A_OK) goto CL_7;
                                a_clr(&L[101]);
                                a_mov(&L[80], &L[102]);
CL_7: A_UNUSED;
                                a_depth = D + 6;
                                a_clrs(&L[100], 3);
                                a_depth = D + 5;
                                if (a_ndrop) st = a_drop_flush(st);
                                if (st != A_OK) {
                                    a_settop(base);
                                    goto CL_4;
                                }
                            }
                        } else {
                            a_clr(&L[96]);
                            if ((st = a_index(&L[104], L[0], atm_K[24])) != A_OK) goto CL_4;
                            if ((st = a_index(&L[105], L[104], atm_K[25])) != A_OK) goto CL_4;
                            a_clr(&L[104]);
                            if ((st = a_index(&L[106], L[105], atm_K[29])) != A_OK) goto CL_4;
                            a_clr(&L[105]);
                            if (a_is(L[81], L[106])) {
                                a_cpy(&L[103], (a_truthy(L[81]) ? L[81] : a_bool(1)));
                            }
                            a_clr(&L[106]);
                            if (a_truthy(L[103])) {
                                a_clr(&L[103]);
                                {
                                    a_depth = D + 6;
#line 147 "ts.atm"
                                    a_lin = 3145875;
                                    if ((st = a_index(&L[107], L[0], atm_K[24])) != A_OK) goto CL_8;
                                    if ((st = a_index(&L[108], L[107], atm_K[31])) != A_OK) goto CL_8;
                                    a_clr(&L[107]);
                                    if ((st = a_index(&L[109], L[108], atm_K[29])) != A_OK) goto CL_8;
                                    a_clr(&L[108]);
                                    a_mov(&L[80], &L[109]);
CL_8: A_UNUSED;
                                    a_depth = D + 6;
                                    a_clrs(&L[107], 3);
                                    a_depth = D + 5;
                                    if (a_ndrop) st = a_drop_flush(st);
                                    if (st != A_OK) {
                                        a_settop(base);
                                        goto CL_4;
                                    }
                                }
                            } else {
                                a_clr(&L[103]);
                                a_cpy(&L[110], (a_truthy(L[81]) ? L[81] : a_bool(1)));
                                if (a_truthy(L[110])) {
                                    a_clr(&L[110]);
                                    {
                                        a_depth = D + 6;
#line 148 "ts.atm"
                                        a_lin = 3145876;
                                        a_cpy(&L[80], a_int((AInt)0ULL));
CL_9: A_UNUSED;
                                        a_depth = D + 6;
                                        a_depth = D + 5;
                                        if (a_ndrop) st = a_drop_flush(st);
                                        if (st != A_OK) {
                                            a_settop(base);
                                            goto CL_4;
                                        }
                                    }
                                } else {
                                    a_clr(&L[110]);
                                    a_clr(&L[80]);
                                }
                            }
                        }
                    }
                }
                a_clr(&L[81]);
                a_lin = 3145871;
                a_mov(&L[79], &L[80]);
                a_name(L[79], D + 5);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 150 "ts.atm"
                a_lin = 3145878;
                if ((st = a_index(&L[111], atm_G_main_sdl, atm_K[16])) != A_OK) goto CL_4;
                if ((st = a_mul(&L[112], L[79], L[11])) != A_OK) goto CL_4;
                if ((st = a_index(&L[113], L[12], atm_K[2])) != A_OK) goto CL_4;
                if ((st = a_index(&L[114], L[12], atm_K[0])) != A_OK) goto CL_4;
                if ((st = a_index(&L[115], L[12], atm_K[1])) != A_OK) goto CL_4;
                a_pushc(L[5]);
                a_pushc(a_int((AInt)0ULL));
                a_pushm(&L[112]);
                a_pushm(&L[113]);
                a_pushc(L[11]);
                a_pushm(&L[114]);
                a_pushm(&L[115]);
                n0 = 7;
                {
                    int b = a_top - n0;
                    a_lin = 3145878;
                    if ((st = a_call(L[111], b)) != A_OK) goto CL_4;
                    a_settop(b);
                }
                a_clr(&L[111]);
CL_4: A_UNUSED;
                a_depth = D + 5;
                a_unname(&L[79], 1, D + 5);
                a_clrs(&L[79], 37);
                a_depth = D + 4;
                if (a_ndrop) st = a_drop_flush(st);
                if (st == A_BREAK) {
                    st = A_OK;
                    a_settop(base);
                    a_pay_take(&L[78], 0);
                    a_pay_clear();
                    goto LE_2;
                }
                if (st == A_SKIP) {
                    st = A_OK;
                    a_settop(base);
                    goto LE_3;
                }
                if (st != A_OK) {
                    a_settop(base);
                    goto CL_1;
                }
            }
LE_3: ;
        }
        a_clr(&L[78]);
LE_2: ;
CL_1: A_UNUSED;
        a_depth = D + 4;
LW_2: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 2;
            return A_AWAIT;
AW_2:
            base = a_top;
            a_lin = 3145878;
            a_depth = D + 4;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
        a_unname(&L[79], 1, D + 4);
        a_clrs(&L[79], 37);
        a_depth = D + 3;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pay_clear();
    a_pay_addc(L[78]);
    a_clr(&L[78]);
    goto CL_0;
CL_0:
    return st;
}

// line 152
static AStatus atm_T8_7 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    int n1 A_UNUSED = 0;
    int n2 A_UNUSED = 0;
    int n3 A_UNUSED = 0;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
    }
    {
        a_depth = D + 4;
#line 153 "ts.atm"
        a_lin = 3145881;
        while (1) {
            {
                a_depth = D + 5;
#line 153 "ts.atm"
                a_lin = 3145881;
                a_lin = 3145881;
                st = a_await_val(tr, atm_K[5]);
                if (st == A_AWAIT) {
                    tr->pc = 1;
                    return A_AWAIT;
AW_1:
                    base = a_top;
                    a_lin = 3145881;
                    a_depth = D + 5;
                    st = a_resumed(tr, k);
                }
                if (st != A_OK) goto CL_4;
                a_pay_take(&L[118], 0);
                a_pay_clear();
                a_lin = 3145881;
                a_mov(&L[117], &L[118]);
                a_name(L[117], D + 5);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 154 "ts.atm"
                a_lin = 3145882;
                if ((st = a_div(&L[119], L[117], a_int((AInt)1000000))) != A_OK) goto CL_4;
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 155 "ts.atm"
                a_lin = 3145883;
                a_cpy(&L[121], atm_G_ts_atm_between);
                if ((st = a_index(&L[122], atm_G_ts_atm_SHIP_VEL_MAX, atm_K[0])) != A_OK) goto CL_4;
                if ((st = a_neg(&L[123], L[122])) != A_OK) goto CL_4;
                a_clr(&L[122]);
                if ((st = a_index(&L[124], L[9], atm_K[0])) != A_OK) goto CL_4;
                a_cpy(&L[125], L[24]);
                if ((st = a_index(&L[126], L[125], atm_K[0])) != A_OK) goto CL_4;
                a_clr(&L[125]);
                if ((st = a_mul(&L[127], L[126], L[119])) != A_OK) goto CL_4;
                a_clr(&L[126]);
                if ((st = a_add(&L[128], L[124], L[127])) != A_OK) goto CL_4;
                a_clr(&L[124]);
                a_clr(&L[127]);
                if ((st = a_index(&L[129], atm_G_ts_atm_SHIP_VEL_MAX, atm_K[0])) != A_OK) goto CL_4;
                a_pushm(&L[123]);
                a_pushm(&L[128]);
                a_pushm(&L[129]);
                n0 = 3;
                {
                    int b = a_top - n0;
                    a_lin = 3145883;
                    if ((st = a_call(L[121], b)) != A_OK) goto CL_4;
                    a_ret1(&L[120], b);
                }
                a_clr(&L[121]);
                a_lin = 3145883;
                if ((st = a_setindex(L[9], atm_K[0], L[120])) != A_OK) goto CL_4;
                a_clr(&L[120]);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 156 "ts.atm"
                a_lin = 3145884;
                a_cpy(&L[131], atm_G_ts_atm_between);
                if ((st = a_index(&L[132], atm_G_ts_atm_SHIP_VEL_MAX, atm_K[1])) != A_OK) goto CL_4;
                if ((st = a_neg(&L[133], L[132])) != A_OK) goto CL_4;
                a_clr(&L[132]);
                if ((st = a_index(&L[134], L[9], atm_K[1])) != A_OK) goto CL_4;
                a_cpy(&L[135], L[24]);
                if ((st = a_index(&L[136], L[135], atm_K[1])) != A_OK) goto CL_4;
                a_clr(&L[135]);
                if ((st = a_mul(&L[137], L[136], L[119])) != A_OK) goto CL_4;
                a_clr(&L[136]);
                if ((st = a_add(&L[138], L[134], L[137])) != A_OK) goto CL_4;
                a_clr(&L[134]);
                a_clr(&L[137]);
                if ((st = a_index(&L[139], atm_G_ts_atm_SHIP_VEL_MAX, atm_K[1])) != A_OK) goto CL_4;
                a_pushm(&L[133]);
                a_pushm(&L[138]);
                a_pushm(&L[139]);
                n1 = 3;
                {
                    int b = a_top - n1;
                    a_lin = 3145884;
                    if ((st = a_call(L[131], b)) != A_OK) goto CL_4;
                    a_ret1(&L[130], b);
                }
                a_clr(&L[131]);
                a_lin = 3145884;
                if ((st = a_setindex(L[9], atm_K[1], L[130])) != A_OK) goto CL_4;
                a_clr(&L[130]);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 158 "ts.atm"
                a_lin = 3145886;
                if ((st = a_index(&L[141], L[12], atm_K[0])) != A_OK) goto CL_4;
                if ((st = a_index(&L[142], L[9], atm_K[0])) != A_OK) goto CL_4;
                if ((st = a_mul(&L[143], L[142], L[119])) != A_OK) goto CL_4;
                a_clr(&L[142]);
                if ((st = a_add(&L[140], L[141], L[143])) != A_OK) goto CL_4;
                a_clr(&L[141]);
                a_clr(&L[143]);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 159 "ts.atm"
                a_lin = 3145887;
                if ((st = a_index(&L[145], L[12], atm_K[1])) != A_OK) goto CL_4;
                if ((st = a_index(&L[146], L[9], atm_K[1])) != A_OK) goto CL_4;
                if ((st = a_mul(&L[147], L[146], L[119])) != A_OK) goto CL_4;
                a_clr(&L[146]);
                if ((st = a_add(&L[144], L[145], L[147])) != A_OK) goto CL_4;
                a_clr(&L[145]);
                a_clr(&L[147]);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 160 "ts.atm"
                a_lin = 3145888;
                a_cpy(&L[149], atm_G_ts_atm_between);
                if ((st = a_index(&L[150], L[0], atm_K[32])) != A_OK) goto CL_4;
                if ((st = a_index(&L[151], L[150], atm_K[33])) != A_OK) goto CL_4;
                a_clr(&L[150]);
                if ((st = a_index(&L[152], L[0], atm_K[32])) != A_OK) goto CL_4;
                if ((st = a_index(&L[153], L[152], atm_K[34])) != A_OK) goto CL_4;
                a_clr(&L[152]);
                if ((st = a_sub(&L[154], L[153], L[7])) != A_OK) goto CL_4;
                a_clr(&L[153]);
                a_pushm(&L[151]);
                a_pushc(L[140]);
                a_pushm(&L[154]);
                n2 = 3;
                {
                    int b = a_top - n2;
                    a_lin = 3145888;
                    if ((st = a_call(L[149], b)) != A_OK) goto CL_4;
                    a_ret1(&L[148], b);
                }
                a_clr(&L[149]);
                a_lin = 3145888;
                if ((st = a_setindex(L[12], atm_K[0], L[148])) != A_OK) goto CL_4;
                a_clr(&L[148]);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 161 "ts.atm"
                a_lin = 3145889;
                a_cpy(&L[156], atm_G_ts_atm_between);
                if ((st = a_sub(&L[157], atm_G_main_H, L[11])) != A_OK) goto CL_4;
                a_pushc(a_int((AInt)0ULL));
                a_pushc(L[144]);
                a_pushm(&L[157]);
                n3 = 3;
                {
                    int b = a_top - n3;
                    a_lin = 3145889;
                    if ((st = a_call(L[156], b)) != A_OK) goto CL_4;
                    a_ret1(&L[155], b);
                }
                a_clr(&L[156]);
                a_lin = 3145889;
                if ((st = a_setindex(L[12], atm_K[1], L[155])) != A_OK) goto CL_4;
                a_clr(&L[155]);
CL_4: A_UNUSED;
                a_depth = D + 5;
                a_unname(&L[117], 1, D + 5);
                a_unname(&L[119], 1, D + 5);
                a_unname(&L[140], 1, D + 5);
                a_unname(&L[144], 1, D + 5);
                a_clrs(&L[117], 41);
                a_depth = D + 4;
                if (a_ndrop) st = a_drop_flush(st);
                if (st == A_BREAK) {
                    st = A_OK;
                    a_settop(base);
                    a_pay_take(&L[116], 0);
                    a_pay_clear();
                    goto LE_2;
                }
                if (st == A_SKIP) {
                    st = A_OK;
                    a_settop(base);
                    goto LE_3;
                }
                if (st != A_OK) {
                    a_settop(base);
                    goto CL_1;
                }
            }
LE_3: ;
        }
        a_clr(&L[116]);
LE_2: ;
CL_1: A_UNUSED;
        a_depth = D + 4;
LW_2: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 2;
            return A_AWAIT;
AW_2:
            base = a_top;
            a_lin = 3145889;
            a_depth = D + 4;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
        a_unname(&L[117], 1, D + 4);
        a_unname(&L[119], 1, D + 4);
        a_unname(&L[140], 1, D + 4);
        a_unname(&L[144], 1, D + 4);
        a_clrs(&L[117], 41);
        a_depth = D + 3;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pay_clear();
    a_pay_addc(L[116]);
    a_clr(&L[116]);
    goto CL_0;
CL_0:
    return st;
}

// line 140
static AStatus atm_T8_5 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
        case 3: goto AW_3;
        case 4: goto AW_4;
    }
    {
        a_depth = D + 2;
#line 141 "ts.atm"
        a_lin = 3145869;
        {
            a_depth = D + 3;
            a_lin = 3145869;
            if ((st = a_trail_spawn(t, 6)) != A_OK) goto CL_2;
            a_lin = 3145880;
            if ((st = a_trail_spawn(t, 7)) != A_OK) goto CL_2;
            st = a_await_val(tr, a_bool(0));
            if (st == A_AWAIT) {
                tr->pc = 1;
                return A_AWAIT;
AW_1:
                base = a_top;
                a_lin = 3145869;
                a_depth = D + 3;
                st = a_resumed(tr, k);
            }
            if (st != A_OK) goto CL_2;
            a_pay_clear();
CL_2: A_UNUSED;
            a_depth = D + 3;
LW_2: ;
            if (a_trail_end(tr, 6, &st, base)) {
                a_trail_doom(t, 7);
                tr->pc = 2;
                return A_AWAIT;
AW_2:
                base = a_top;
                a_lin = 3145869;
                a_depth = D + 3;
                st = a_pin_resumed(tr);
                goto LW_2;
            }
LW_3: ;
            if (a_trail_end(tr, 7, &st, base)) {
                tr->pc = 3;
                return A_AWAIT;
AW_3:
                base = a_top;
                a_lin = 3145869;
                a_depth = D + 3;
                st = a_pin_resumed(tr);
                goto LW_3;
            }
            a_unname(&L[79], 1, D + 3);
            a_unname(&L[117], 1, D + 3);
            a_unname(&L[119], 1, D + 3);
            a_unname(&L[140], 1, D + 3);
            a_unname(&L[144], 1, D + 3);
            a_clrs(&L[78], 80);
            a_depth = D + 2;
            if (a_ndrop) st = a_drop_flush(st);
            if (st != A_OK) {
                a_settop(base);
                goto CL_1;
            }
        }
CL_1: A_UNUSED;
        a_depth = D + 2;
LW_4: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 4;
            return A_AWAIT;
AW_4:
            base = a_top;
            a_lin = 3145869;
            a_depth = D + 2;
            st = a_pin_resumed(tr);
            goto LW_4;
        }
        a_unname(&L[79], 1, D + 2);
        a_unname(&L[117], 1, D + 2);
        a_unname(&L[119], 1, D + 2);
        a_unname(&L[140], 1, D + 2);
        a_unname(&L[144], 1, D + 2);
        a_clrs(&L[78], 80);
        a_depth = D + 1;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pay_pull(0);
    a_join_key = &L[77];
    st = A_JOIN;
    goto CL_0;
CL_0:
    return st;
}

// line 166
static AStatus atm_T8_8 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
    }
    {
        a_depth = D + 2;
#line 166 "ts.atm"
        a_lin = 3145894;
        a_lin = 3145894;
        st = a_await_val(tr, a_int((AInt)100000));
        if (st == A_AWAIT) {
            tr->pc = 1;
            return A_AWAIT;
AW_1:
            base = a_top;
            a_lin = 3145894;
            a_depth = D + 2;
            st = a_resumed(tr, k);
        }
        if (st != A_OK) goto CL_1;
        a_pay_clear();
CL_1: A_UNUSED;
        a_depth = D + 2;
LW_2: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 2;
            return A_AWAIT;
AW_2:
            base = a_top;
            a_lin = 3145894;
            a_depth = D + 2;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
        a_depth = D + 1;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pay_pull(0);
    a_join_key = &L[158];
    st = A_JOIN;
    goto CL_0;
CL_0:
    return st;
}

// line 168
static AStatus atm_T8_10 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
    }
    {
        a_depth = D + 4;
#line 169 "ts.atm"
        a_lin = 3145897;
        while (1) {
            {
                a_depth = D + 5;
#line 169 "ts.atm"
                a_lin = 3145897;
                a_lin = 3145897;
                st = a_await_val(tr, atm_K[5]);
                if (st == A_AWAIT) {
                    tr->pc = 1;
                    return A_AWAIT;
AW_1:
                    base = a_top;
                    a_lin = 3145897;
                    a_depth = D + 5;
                    st = a_resumed(tr, k);
                }
                if (st != A_OK) goto CL_4;
                a_pay_take(&L[162], 0);
                a_pay_clear();
                a_lin = 3145897;
                a_mov(&L[161], &L[162]);
                a_name(L[161], D + 5);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 170 "ts.atm"
                a_lin = 3145898;
                if ((st = a_mul(&L[163], a_int((AInt)10ULL), L[159])) != A_OK) goto CL_4;
                if ((st = a_mul(&L[164], L[163], L[161])) != A_OK) goto CL_4;
                a_clr(&L[163]);
                if ((st = a_div(&L[165], L[164], a_int((AInt)1000000))) != A_OK) goto CL_4;
                a_clr(&L[164]);
                if ((st = a_add(&L[159], L[159], L[165])) != A_OK) goto CL_4;
                a_clr(&L[165]);
CL_4: A_UNUSED;
                a_depth = D + 5;
                a_unname(&L[161], 1, D + 5);
                a_clrs(&L[161], 5);
                a_depth = D + 4;
                if (a_ndrop) st = a_drop_flush(st);
                if (st == A_BREAK) {
                    st = A_OK;
                    a_settop(base);
                    a_pay_take(&L[160], 0);
                    a_pay_clear();
                    goto LE_2;
                }
                if (st == A_SKIP) {
                    st = A_OK;
                    a_settop(base);
                    goto LE_3;
                }
                if (st != A_OK) {
                    a_settop(base);
                    goto CL_1;
                }
            }
LE_3: ;
        }
        a_clr(&L[160]);
LE_2: ;
CL_1: A_UNUSED;
        a_depth = D + 4;
LW_2: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 2;
            return A_AWAIT;
AW_2:
            base = a_top;
            a_lin = 3145898;
            a_depth = D + 4;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
        a_unname(&L[161], 1, D + 4);
        a_clrs(&L[161], 5);
        a_depth = D + 3;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pay_clear();
    a_pay_addc(L[160]);
    a_clr(&L[160]);
    goto CL_0;
CL_0:
    return st;
}

// line 172
static AStatus atm_T8_11 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
    }
    {
        a_depth = D + 4;
#line 173 "ts.atm"
        a_lin = 3145901;
        while (1) {
            {
                a_depth = D + 5;
#line 173 "ts.atm"
                a_lin = 3145901;
                a_lin = 3145901;
                st = a_await_val(tr, atm_K[15]);
                if (st == A_AWAIT) {
                    tr->pc = 1;
                    return A_AWAIT;
AW_1:
                    base = a_top;
                    a_lin = 3145901;
                    a_depth = D + 5;
                    st = a_resumed(tr, k);
                }
                if (st != A_OK) goto CL_4;
                a_pay_clear();
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 174 "ts.atm"
                a_lin = 3145902;
                if ((st = a_index(&L[167], atm_G_main_sdl, atm_K[19])) != A_OK) goto CL_4;
                if ((st = a_index(&L[168], L[12], atm_K[0])) != A_OK) goto CL_4;
                if ((st = a_index(&L[169], L[12], atm_K[1])) != A_OK) goto CL_4;
                a_cpy(&L[170], L[159]);
                a_cpy(&L[171], L[159]);
                a_pushc(a_int((AInt)4278190335ULL));
                a_pushm(&L[168]);
                a_pushm(&L[169]);
                a_pushm(&L[170]);
                a_pushm(&L[171]);
                n0 = 5;
                {
                    int b = a_top - n0;
                    a_lin = 3145902;
                    if ((st = a_call(L[167], b)) != A_OK) goto CL_4;
                    a_settop(b);
                }
                a_clr(&L[167]);
CL_4: A_UNUSED;
                a_depth = D + 5;
                a_clrs(&L[167], 5);
                a_depth = D + 4;
                if (a_ndrop) st = a_drop_flush(st);
                if (st == A_BREAK) {
                    st = A_OK;
                    a_settop(base);
                    a_pay_take(&L[166], 0);
                    a_pay_clear();
                    goto LE_2;
                }
                if (st == A_SKIP) {
                    st = A_OK;
                    a_settop(base);
                    goto LE_3;
                }
                if (st != A_OK) {
                    a_settop(base);
                    goto CL_1;
                }
            }
LE_3: ;
        }
        a_clr(&L[166]);
LE_2: ;
CL_1: A_UNUSED;
        a_depth = D + 4;
LW_2: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 2;
            return A_AWAIT;
AW_2:
            base = a_top;
            a_lin = 3145902;
            a_depth = D + 4;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
        a_clrs(&L[167], 5);
        a_depth = D + 3;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pay_clear();
    a_pay_addc(L[166]);
    a_clr(&L[166]);
    goto CL_0;
CL_0:
    return st;
}

// line 166
static AStatus atm_T8_9 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
        case 3: goto AW_3;
        case 4: goto AW_4;
    }
    {
        a_depth = D + 2;
#line 167 "ts.atm"
        a_lin = 3145895;
        if ((st = a_div(&L[159], L[11], a_int((AInt)2ULL))) != A_OK) goto CL_1;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 168 "ts.atm"
        a_lin = 3145896;
        {
            a_depth = D + 3;
            a_lin = 3145896;
            if ((st = a_trail_spawn(t, 10)) != A_OK) goto CL_2;
            a_lin = 3145900;
            if ((st = a_trail_spawn(t, 11)) != A_OK) goto CL_2;
            st = a_await_val(tr, a_bool(0));
            if (st == A_AWAIT) {
                tr->pc = 1;
                return A_AWAIT;
AW_1:
                base = a_top;
                a_lin = 3145896;
                a_depth = D + 3;
                st = a_resumed(tr, k);
            }
            if (st != A_OK) goto CL_2;
            a_pay_clear();
CL_2: A_UNUSED;
            a_depth = D + 3;
LW_2: ;
            if (a_trail_end(tr, 10, &st, base)) {
                a_trail_doom(t, 11);
                tr->pc = 2;
                return A_AWAIT;
AW_2:
                base = a_top;
                a_lin = 3145896;
                a_depth = D + 3;
                st = a_pin_resumed(tr);
                goto LW_2;
            }
LW_3: ;
            if (a_trail_end(tr, 11, &st, base)) {
                tr->pc = 3;
                return A_AWAIT;
AW_3:
                base = a_top;
                a_lin = 3145896;
                a_depth = D + 3;
                st = a_pin_resumed(tr);
                goto LW_3;
            }
            a_unname(&L[161], 1, D + 3);
            a_clrs(&L[160], 12);
            a_depth = D + 2;
            if (a_ndrop) st = a_drop_flush(st);
            if (st != A_OK) {
                a_settop(base);
                goto CL_1;
            }
        }
CL_1: A_UNUSED;
        a_depth = D + 2;
LW_4: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 4;
            return A_AWAIT;
AW_4:
            base = a_top;
            a_lin = 3145896;
            a_depth = D + 2;
            st = a_pin_resumed(tr);
            goto LW_4;
        }
        a_unname(&L[159], 1, D + 2);
        a_unname(&L[161], 1, D + 2);
        a_clrs(&L[159], 13);
        a_depth = D + 1;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pay_pull(0);
    a_join_key = &L[158];
    st = A_JOIN;
    goto CL_0;
CL_0:
    return st;
}

// line 107
static AStatus atm_T8 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    int n1 A_UNUSED = 0;
    int n2 A_UNUSED = 0;
    int n3 A_UNUSED = 0;
    int n4 A_UNUSED = 0;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
        case 3: goto AW_3;
        case 4: goto AW_4;
        case 5: goto AW_5;
        case 6: goto AW_6;
        case 7: goto AW_7;
        case 8: goto AW_8;
        case 9: goto AW_9;
        case 10: goto AW_10;
    }
    a_lin = 3145835;
    a_name_arg(L[0], D);
    a_name_arg(L[1], D);
    {
        a_depth = D + 0;
#line 108 "ts.atm"
        a_lin = 3145836;
        if ((st = a_index(&L[3], atm_G_main_sdl, atm_K[6])) != A_OK) goto CL_1;
        if ((st = a_index(&L[4], L[0], atm_K[20])) != A_OK) goto CL_1;
        a_pushm(&L[4]);
        n1 = 1;
        {
            int b = a_top - n1;
            a_lin = 3145836;
            if ((st = a_call(L[3], b)) != A_OK) goto CL_1;
            n0 = a_top - b;
        }
        a_clr(&L[3]);
        {
            int b = a_top - n0;
            a_lin = 3145836;
            if ((st = a_call(atm_g_assert, b)) != A_OK) goto CL_1;
            a_ret1(&L[2], b);
        }
        a_lin = 3145836;
        a_mov(&L[5], &L[2]);
        if ((st = a_pin(&L[5])) != A_OK) goto CL_1;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 109 "ts.atm"
        a_lin = 3145837;
        if ((st = a_index(&L[6], atm_G_main_sdl, atm_K[8])) != A_OK) goto CL_1;
        a_pushc(L[5]);
        n3 = 1;
        {
            int b = a_top - n3;
            a_lin = 3145837;
            if ((st = a_call(L[6], b)) != A_OK) goto CL_1;
            n2 = a_top - b;
        }
        a_clr(&L[6]);
        a_lin = 3145837;
        a_adj(n2, 2);
        a_pop(&L[8]);
        a_pop(&L[7]);
        a_name(L[7], D + 0);
        a_name(L[8], D + 0);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 110 "ts.atm"
        a_lin = 3145838;
        a_set(&L[10], a_tab());
        a_born(L[10], atm_K[0]);
        a_born(L[10], a_int((AInt)0ULL));
        if ((st = a_setindex(L[10], atm_K[0], a_int((AInt)0ULL))) != A_OK) goto CL_1;
        a_born(L[10], atm_K[1]);
        a_born(L[10], a_int((AInt)0ULL));
        if ((st = a_setindex(L[10], atm_K[1], a_int((AInt)0ULL))) != A_OK) goto CL_1;
        a_lin = 3145838;
        a_mov(&L[9], &L[10]);
        a_name(L[9], D + 0);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 111 "ts.atm"
        a_lin = 3145839;
        if ((st = a_div(&L[11], L[8], atm_G_ts_atm_SHIP_FRAMES)) != A_OK) goto CL_1;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 112 "ts.atm"
        a_lin = 3145840;
        a_set(&L[13], a_tab());
        if ((st = a_index(&L[14], L[0], atm_K[21])) != A_OK) goto CL_1;
        if ((st = a_index(&L[15], L[14], atm_K[0])) != A_OK) goto CL_1;
        a_clr(&L[14]);
        if ((st = a_div(&L[16], L[7], a_int((AInt)2ULL))) != A_OK) goto CL_1;
        if ((st = a_sub(&L[17], L[15], L[16])) != A_OK) goto CL_1;
        a_clr(&L[15]);
        a_clr(&L[16]);
        a_born(L[13], atm_K[0]);
        a_born(L[13], L[17]);
        if ((st = a_setindex(L[13], atm_K[0], L[17])) != A_OK) goto CL_1;
        a_clr(&L[17]);
        if ((st = a_index(&L[18], L[0], atm_K[21])) != A_OK) goto CL_1;
        if ((st = a_index(&L[19], L[18], atm_K[1])) != A_OK) goto CL_1;
        a_clr(&L[18]);
        if ((st = a_div(&L[20], L[11], a_int((AInt)2ULL))) != A_OK) goto CL_1;
        if ((st = a_sub(&L[21], L[19], L[20])) != A_OK) goto CL_1;
        a_clr(&L[19]);
        a_clr(&L[20]);
        a_born(L[13], atm_K[1]);
        a_born(L[13], L[21]);
        if ((st = a_setindex(L[13], atm_K[1], L[21])) != A_OK) goto CL_1;
        a_clr(&L[21]);
        a_born(L[13], atm_K[2]);
        a_born(L[13], L[7]);
        if ((st = a_setindex(L[13], atm_K[2], L[7])) != A_OK) goto CL_1;
        a_born(L[13], atm_K[3]);
        a_born(L[13], L[11]);
        if ((st = a_setindex(L[13], atm_K[3], L[11])) != A_OK) goto CL_1;
        a_lin = 3145840;
        a_mov(&L[12], &L[13]);
        a_name(L[12], D + 0);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 113 "ts.atm"
        a_lin = 3145841;
        a_set(&L[22], a_tab());
        if ((st = a_index(&L[23], L[0], atm_K[9])) != A_OK) goto CL_1;
        a_born(L[22], atm_K[9]);
        a_born(L[22], L[23]);
        if ((st = a_setindex(L[22], atm_K[9], L[23])) != A_OK) goto CL_1;
        a_clr(&L[23]);
        a_born(L[22], atm_K[11]);
        a_born(L[22], L[12]);
        if ((st = a_setindex(L[22], atm_K[11], L[12])) != A_OK) goto CL_1;
        a_lin = 3145841;
        if ((st = a_pub_set(NULL, L[22])) != A_OK) goto CL_1;
        a_clr(&L[22]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 118 "ts.atm"
        a_lin = 3145846;
        a_set(&L[25], a_tab());
        a_born(L[25], atm_K[0]);
        a_born(L[25], a_int((AInt)0ULL));
        if ((st = a_setindex(L[25], atm_K[0], a_int((AInt)0ULL))) != A_OK) goto CL_1;
        a_born(L[25], atm_K[1]);
        a_born(L[25], a_int((AInt)0ULL));
        if ((st = a_setindex(L[25], atm_K[1], a_int((AInt)0ULL))) != A_OK) goto CL_1;
        a_lin = 3145846;
        a_mov(&L[24], &L[25]);
        a_name(L[24], D + 0);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 119 "ts.atm"
        a_lin = 3145847;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 120 "ts.atm"
        a_lin = 3145848;
        a_lin = 3145848;
        if ((st = a_trail_spawn(t, 1)) != A_OK) goto CL_1;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 140 "ts.atm"
        a_lin = 3145868;
        {
            a_depth = D + 1;
            a_lin = 3145868;
            if ((st = a_trail_spawn(t, 4)) != A_OK) goto CL_3;
            a_lin = 3145868;
            if ((st = a_trail_spawn(t, 5)) != A_OK) goto CL_3;
            st = a_await_val(tr, a_bool(0));
            if (st == A_AWAIT) {
                tr->pc = 1;
                return A_AWAIT;
AW_1:
                base = a_top;
                a_lin = 3145868;
                a_depth = D + 1;
                st = a_resumed(tr, k);
            }
            if (st != A_OK) goto CL_3;
            a_pay_clear();
CL_3: A_UNUSED;
            a_depth = D + 1;
LW_2: ;
            if (a_trail_end(tr, 4, &st, base)) {
                a_trail_doom(t, 5);
                tr->pc = 2;
                return A_AWAIT;
AW_2:
                base = a_top;
                a_lin = 3145868;
                a_depth = D + 1;
                st = a_pin_resumed(tr);
                goto LW_2;
            }
LW_3: ;
            if (a_trail_end(tr, 5, &st, base)) {
                tr->pc = 3;
                return A_AWAIT;
AW_3:
                base = a_top;
                a_lin = 3145868;
                a_depth = D + 1;
                st = a_pin_resumed(tr);
                goto LW_3;
            }
            a_unname(&L[79], 1, D + 1);
            a_unname(&L[117], 1, D + 1);
            a_unname(&L[119], 1, D + 1);
            a_unname(&L[140], 1, D + 1);
            a_unname(&L[144], 1, D + 1);
            a_clrs(&L[78], 80);
            a_depth = D + 0;
            if (a_ndrop) st = a_drop_flush(st);
            if (st==A_JOIN && a_join_key==&L[77]) {
                st = A_OK;
                a_settop(base);
                a_pay_clear();
                goto LE_2;
            }
            if (st != A_OK) {
                a_settop(base);
                goto CL_1;
            }
        }
LE_2: ;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 166 "ts.atm"
        a_lin = 3145894;
        {
            a_depth = D + 1;
            a_lin = 3145894;
            if ((st = a_trail_spawn(t, 8)) != A_OK) goto CL_5;
            a_lin = 3145894;
            if ((st = a_trail_spawn(t, 9)) != A_OK) goto CL_5;
            st = a_await_val(tr, a_bool(0));
            if (st == A_AWAIT) {
                tr->pc = 4;
                return A_AWAIT;
AW_4:
                base = a_top;
                a_lin = 3145894;
                a_depth = D + 1;
                st = a_resumed(tr, k);
            }
            if (st != A_OK) goto CL_5;
            a_pay_clear();
CL_5: A_UNUSED;
            a_depth = D + 1;
LW_5: ;
            if (a_trail_end(tr, 8, &st, base)) {
                a_trail_doom(t, 9);
                tr->pc = 5;
                return A_AWAIT;
AW_5:
                base = a_top;
                a_lin = 3145894;
                a_depth = D + 1;
                st = a_pin_resumed(tr);
                goto LW_5;
            }
LW_6: ;
            if (a_trail_end(tr, 9, &st, base)) {
                tr->pc = 6;
                return A_AWAIT;
AW_6:
                base = a_top;
                a_lin = 3145894;
                a_depth = D + 1;
                st = a_pin_resumed(tr);
                goto LW_6;
            }
            a_unname(&L[159], 1, D + 1);
            a_unname(&L[161], 1, D + 1);
            a_clrs(&L[159], 13);
            a_depth = D + 0;
            if (a_ndrop) st = a_drop_flush(st);
            if (st==A_JOIN && a_join_key==&L[158]) {
                st = A_OK;
                a_settop(base);
                a_pay_clear();
                goto LE_4;
            }
            if (st != A_OK) {
                a_settop(base);
                goto CL_1;
            }
        }
LE_4: ;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 179 "ts.atm"
        a_lin = 3145907;
        {
            AVal* pub;
            if ((st = a_pub(&pub)) != A_OK) goto CL_1;
            a_cpy(&L[172], *pub);
        }
        if ((st = a_index(&L[173], L[172], atm_K[9])) != A_OK) goto CL_1;
        a_clr(&L[172]);
        a_pushm(&L[173]);
        n4 = 1;
        a_pay_pull(n4);
        st = A_RETURN;
        goto CL_1;
        a_clr(&t->ret);
CL_1: A_UNUSED;
        a_depth = D + 0;
        st = a_blk_xfer(st, &t->ret, 1);
LW_7: ;
        if (a_conf_end(tr, &st, base)) {
            a_orph_doom(tr);
            a_pin_doom(&L[5]);
            a_trail_doom(t, 1);
            tr->pc = 7;
            return A_AWAIT;
AW_7:
            base = a_top;
            a_lin = 3145907;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_7;
        }
LW_8: ;
        if (a_trail_end(tr, 1, &st, base)) {
            a_orph_doom(tr);
            a_pin_doom(&L[5]);
            tr->pc = 8;
            return A_AWAIT;
AW_8:
            base = a_top;
            a_lin = 3145907;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_8;
        }
LW_9: ;
        if (a_pin_end(tr, &L[5], &st, base)) {
            a_orph_doom(tr);
            tr->pc = 9;
            return A_AWAIT;
AW_9:
            base = a_top;
            a_lin = 3145907;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_9;
        }
LW_10: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 10;
            return A_AWAIT;
AW_10:
            base = a_top;
            a_lin = 3145907;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_10;
        }
        a_pin_clr(&L[5]);
        a_unname(&L[5], 1, D + 0);
        a_unname(&L[7], 3, D + 0);
        a_unname(&L[11], 2, D + 0);
        a_unname(&L[24], 1, D + 0);
        a_unname(&L[26], 1, D + 0);
        a_unname(&L[29], 1, D + 0);
        a_unname(&L[79], 1, D + 0);
        a_unname(&L[117], 1, D + 0);
        a_unname(&L[119], 1, D + 0);
        a_unname(&L[140], 1, D + 0);
        a_unname(&L[144], 1, D + 0);
        a_unname(&L[159], 1, D + 0);
        a_unname(&L[161], 1, D + 0);
        a_clrs(&L[2], 172);
        a_unname(&L[0], 2, D);
        a_depth = D + -1;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    goto CL_0;
CL_0:
    if (st == A_RETURN) {
        st = A_OK;
        a_pay_take(&t->ret, 0);
        a_pay_clear();
    }
    return st;
}

static const ATrailD atm_P8_T[] = {
    { atm_T8, -1, 1, -1, 0 },
    { atm_T8_1, 0, 2, 4, 1 },
    { atm_T8_2, 1, -1, 3, 3 },
    { atm_T8_3, 1, -1, -1, 3 },
    { atm_T8_4, 0, -1, 5, 2 },
    { atm_T8_5, 0, 6, 8, 2 },
    { atm_T8_6, 5, -1, 7, 4 },
    { atm_T8_7, 5, -1, -1, 4 },
    { atm_T8_8, 0, -1, 9, 2 },
    { atm_T8_9, 0, 10, -1, 2 },
    { atm_T8_10, 9, -1, 11, 4 },
    { atm_T8_11, 9, -1, -1, 4 },
};
static const AProto atm_P8 = { 174, 2, 0, 12, atm_P8_T };

// line 1
static AStatus atm_T0 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
    }
    {
        a_depth = D + 0;
#line 1 "ts.atm"
        a_lin = 3145729;
        a_lin = 3145729;
        a_cpy(&atm_G_ts_atm_SHIP_FRAMES, a_int((AInt)4ULL));
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 2 "ts.atm"
        a_lin = 3145730;
        a_lin = 3145730;
        a_cpy(&atm_G_ts_atm_SHIP_ACC_DIV, a_int((AInt)10ULL));
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 3 "ts.atm"
        a_lin = 3145731;
        a_set(&L[0], a_tab());
        if ((st = a_div(&L[1], atm_G_main_W, a_num(2.5))) != A_OK) goto CL_1;
        a_born(L[0], atm_K[0]);
        a_born(L[0], L[1]);
        if ((st = a_setindex(L[0], atm_K[0], L[1])) != A_OK) goto CL_1;
        a_clr(&L[1]);
        if ((st = a_div(&L[2], atm_G_main_H, a_num(2.5))) != A_OK) goto CL_1;
        a_born(L[0], atm_K[1]);
        a_born(L[0], L[2]);
        if ((st = a_setindex(L[0], atm_K[1], L[2])) != A_OK) goto CL_1;
        a_clr(&L[2]);
        a_lin = 3145731;
        a_mov(&atm_G_ts_atm_SHIP_VEL_MAX, &L[0]);
        a_name(atm_G_ts_atm_SHIP_VEL_MAX, 1);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 4 "ts.atm"
        a_lin = 3145732;
        a_set(&L[3], a_tab());
        if ((st = a_div(&L[4], atm_G_main_W, a_int((AInt)50ULL))) != A_OK) goto CL_1;
        a_born(L[3], atm_K[2]);
        a_born(L[3], L[4]);
        if ((st = a_setindex(L[3], atm_K[2], L[4])) != A_OK) goto CL_1;
        a_clr(&L[4]);
        if ((st = a_div(&L[5], atm_G_main_H, a_int((AInt)100ULL))) != A_OK) goto CL_1;
        a_born(L[3], atm_K[3]);
        a_born(L[3], L[5]);
        if ((st = a_setindex(L[3], atm_K[3], L[5])) != A_OK) goto CL_1;
        a_clr(&L[5]);
        a_lin = 3145732;
        a_mov(&atm_G_ts_atm_SHOT_DIM, &L[3]);
        a_name(atm_G_ts_atm_SHOT_DIM, 1);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 5 "ts.atm"
        a_lin = 3145733;
        a_lin = 3145733;
        a_cpy(&atm_G_ts_atm_SHOT_COLOR, a_int((AInt)4294936831ULL));
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 6 "ts.atm"
        a_lin = 3145734;
        a_lin = 3145734;
        a_cpy(&atm_G_ts_atm_METEOR_FRAMES, a_int((AInt)6ULL));
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 7 "ts.atm"
        a_lin = 3145735;
        a_lin = 3145735;
        a_cpy(&atm_G_ts_atm_METEOR_AWAIT, a_int((AInt)5000ULL));
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 9 "ts.atm"
        a_lin = 3145737;
        a_set(&L[6], a_func(atm_F1, 0));
        a_lin = 3145737;
        a_name(L[6], 1);
        if ((st = a_chk_store(L[6], 1)) != A_OK) goto CL_1;
        a_mov(&atm_G_ts_atm_between, &L[6]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 17 "ts.atm"
        a_lin = 3145745;
        a_set(&L[7], a_func(atm_F2, 0));
        a_lin = 3145745;
        a_name(L[7], 1);
        if ((st = a_chk_store(L[7], 1)) != A_OK) goto CL_1;
        a_mov(&atm_G_ts_atm_random_signal, &L[7]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 25 "ts.atm"
        a_lin = 3145753;
        a_set(&L[8], a_task(&atm_P3, 0));
        a_lin = 3145753;
        a_name(L[8], 1);
        if ((st = a_chk_store(L[8], 1)) != A_OK) goto CL_1;
        a_mov(&atm_G_ts_atm_Move_T, &L[8]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 45 "ts.atm"
        a_lin = 3145773;
        a_set(&L[9], a_task(&atm_P6, 0));
        a_lin = 3145773;
        a_name(L[9], 1);
        if ((st = a_chk_store(L[9], 1)) != A_OK) goto CL_1;
        a_mov(&atm_G_ts_atm_Meteor, &L[9]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 89 "ts.atm"
        a_lin = 3145817;
        a_set(&L[10], a_task(&atm_P7, 0));
        a_lin = 3145817;
        a_name(L[10], 1);
        if ((st = a_chk_store(L[10], 1)) != A_OK) goto CL_1;
        a_mov(&atm_G_ts_atm_Shot, &L[10]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 107 "ts.atm"
        a_lin = 3145835;
        a_set(&L[11], a_task(&atm_P8, 0));
        a_lin = 3145835;
        a_name(L[11], 1);
        if ((st = a_chk_store(L[11], 1)) != A_OK) goto CL_1;
        a_mov(&atm_G_ts_atm_Ship, &L[11]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 1 "ts.atm"
        a_lin = 3145729;
        a_lin = 3145729;
        st = a_await_val(tr, a_bool(0));
        if (st == A_AWAIT) {
            tr->pc = 1;
            return A_AWAIT;
AW_1:
            base = a_top;
            a_lin = 3145729;
            a_depth = D + 0;
            st = a_resumed(tr, k);
        }
        if (st != A_OK) goto CL_1;
        a_pay_clear();
CL_1: A_UNUSED;
        a_depth = D + 0;
LW_2: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 2;
            return A_AWAIT;
AW_2:
            base = a_top;
            a_lin = 3145729;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
        a_clrs(&L[0], 12);
        a_depth = D + -1;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    goto CL_0;
CL_0:
    if (st == A_RETURN) {
        st = A_OK;
        a_pay_take(&t->ret, 0);
        a_pay_clear();
    }
    return st;
}

static const ATrailD atm_P0_T[] = {
    { atm_T0, -1, -1, -1, 0 },
};
const AProto atm_M_ts_atm = { 12, 0, 0, 1, atm_P0_T };

void atm_U_ts_atm_free (int consts) {
    if (consts) {
        a_clrs(atm_K, 35);
        return;
    }
    a_clr(&atm_G_ts_atm_METEOR_AWAIT);
    a_clr(&atm_G_ts_atm_METEOR_FRAMES);
    a_clr(&atm_G_ts_atm_SHOT_COLOR);
    a_clr(&atm_G_ts_atm_SHOT_DIM);
    a_clr(&atm_G_ts_atm_SHIP_VEL_MAX);
    a_clr(&atm_G_ts_atm_SHIP_ACC_DIV);
    a_clr(&atm_G_ts_atm_SHIP_FRAMES);
    a_clr(&atm_G_ts_atm_Ship);
    a_clr(&atm_G_ts_atm_Shot);
    a_clr(&atm_G_ts_atm_Meteor);
    a_clr(&atm_G_ts_atm_Move_T);
    a_clr(&atm_G_ts_atm_random_signal);
    a_clr(&atm_G_ts_atm_between);
}


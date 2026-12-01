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


AVal atm_G_battle_atm_Battle;
AVal atm_G_battle_atm_V;
extern AVal atm_G_main_PP;
extern AVal atm_G_main_W;
extern AVal atm_G_ts_atm_Ship;
extern AVal atm_G_ts_atm_Meteor;
extern AVal atm_G_main_rect_vs_rect;
extern AVal atm_G_main_sdl;
extern AVal atm_G_main_SND;

static AVal atm_K[37];

void atm_U_battle_atm_init (void) {
    atm_K[0] = a_str("l", 1);
    atm_K[1] = a_str("tag", 3);
    atm_K[2] = a_str("L", 1);
    atm_K[3] = a_str("pos", 3);
    atm_K[4] = a_str("ctl", 3);
    atm_K[5] = a_str("move", 4);
    atm_K[6] = a_str("A", 1);
    atm_K[7] = a_str("r", 1);
    atm_K[8] = a_str("D", 1);
    atm_K[9] = a_str("u", 1);
    atm_K[10] = a_str("W", 1);
    atm_K[11] = a_str("d", 1);
    atm_K[12] = a_str("S", 1);
    atm_K[13] = a_str("frame", 5);
    atm_K[14] = a_str("shot", 4);
    atm_K[15] = a_str("Left Shift", 10);
    atm_K[16] = a_str("lim", 3);
    atm_K[17] = a_str("x1", 2);
    atm_K[18] = a_str("x2", 2);
    atm_K[19] = a_str("x", 1);
    atm_K[20] = a_str("img", 3);
    atm_K[21] = a_str("imgs/ship-L.gif", 15);
    atm_K[22] = a_str("R", 1);
    atm_K[23] = a_str("Left", 4);
    atm_K[24] = a_str("Right", 5);
    atm_K[25] = a_str("Up", 2);
    atm_K[26] = a_str("Down", 4);
    atm_K[27] = a_str("Right Shift", 11);
    atm_K[28] = a_str("imgs/ship-R.gif", 15);
    atm_K[29] = a_str("random", 6);
    atm_K[30] = a_str("clock", 5);
    atm_K[31] = a_str("pub", 3);
    atm_K[32] = a_str("M", 1);
    atm_K[33] = a_str("rect", 4);
    atm_K[34] = a_str("collided", 8);
    atm_K[35] = a_str("play", 4);
    atm_K[36] = a_str("explosion", 9);
}

static AStatus atm_T1_1 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T1_3 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T1_4 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T1_2 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T1 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T0 (ATask* t, ATrail* tr, AKind k);

// line 55
static AStatus atm_T1_1 (ATask* t, ATrail* tr, AKind k) {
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
#line 55 "battle.atm"
        a_lin = 4194359;
        a_lin = 4194359;
        {
            APatt* p0 = a_pt_pool(0, L[7]);
            st = a_await(tr, p0);
        }
        if (st == A_AWAIT) {
            tr->pc = 1;
            return A_AWAIT;
AW_1:
            base = a_top;
            a_lin = 4194359;
            a_depth = D + 2;
            st = a_resumed(tr, k);
        }
        if (st != A_OK) goto CL_1;
        n0 = a_pay_push();
CL_1: A_UNUSED;
        a_depth = D + 2;
LW_2: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 2;
            return A_AWAIT;
AW_2:
            base = a_top;
            a_lin = 4194359;
            a_depth = D + 2;
            st = a_pin_resumed(tr);
            n0 = a_top - base;
            goto LW_2;
        }
        a_depth = D + 1;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_open(n0, 1);
    a_putc(a_top-n0-1, a_bool(0));
    a_pay_pull(n0 + 1);
    a_join_key = &L[14];
    st = A_JOIN;
    goto CL_0;
CL_0:
    return st;
}

// line 61
static AStatus atm_T1_3 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    int n1 A_UNUSED = 0;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
    }
    {
        a_depth = D + 4;
#line 63 "battle.atm"
        a_lin = 4194367;
        while (1) {
            {
                a_depth = D + 5;
#line 64 "battle.atm"
                a_lin = 4194368;
                if ((st = a_index(&L[18], atm_g_math, atm_K[29])) != A_OK) goto CL_4;
                a_pushc(a_int((AInt)1000ULL));
                a_pushc(a_int((AInt)5000ULL));
                n0 = 2;
                {
                    int b = a_top - n0;
                    a_lin = 4194368;
                    if ((st = a_call(L[18], b)) != A_OK) goto CL_4;
                    a_ret1(&L[17], b);
                }
                a_clr(&L[18]);
                a_lin = 4194368;
                a_mov(&L[16], &L[17]);
                a_name(L[16], D + 5);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 65 "battle.atm"
                a_lin = 4194369;
                if ((st = a_mul(&L[19], L[16], a_int((AInt)1000))) != A_OK) goto CL_4;
                a_lin = 4194369;
                st = a_await_val(tr, L[19]);
                a_clr(&L[19]);
                if (st == A_AWAIT) {
                    tr->pc = 1;
                    return A_AWAIT;
AW_1:
                    base = a_top;
                    a_lin = 4194369;
                    a_depth = D + 5;
                    st = a_resumed(tr, k);
                }
                if (st != A_OK) goto CL_4;
                a_pay_clear();
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 66 "battle.atm"
                a_lin = 4194370;
                a_cpy(&L[20], atm_G_ts_atm_Meteor);
                n1 = 0;
                a_lin = 4194370;
                if ((st = a_spawn_pool(L[1])) != A_OK) goto CL_4;
                if ((st = a_spawn(&L[21], L[20], L[1], a_top-n1)) != A_OK) goto CL_4;
                a_clr(&L[20]);
                a_clr(&L[21]);
CL_4: A_UNUSED;
                a_depth = D + 5;
                a_unname(&L[16], 1, D + 5);
                a_clrs(&L[16], 6);
                a_depth = D + 4;
                if (a_ndrop) st = a_drop_flush(st);
                if (st == A_BREAK) {
                    st = A_OK;
                    a_settop(base);
                    a_pay_take(&L[15], 0);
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
        a_clr(&L[15]);
LE_2: ;
CL_1: A_UNUSED;
        a_depth = D + 4;
LW_2: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 2;
            return A_AWAIT;
AW_2:
            base = a_top;
            a_lin = 4194370;
            a_depth = D + 4;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
        a_unname(&L[16], 1, D + 4);
        a_clrs(&L[16], 6);
        a_depth = D + 3;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pay_clear();
    a_pay_addc(L[15]);
    a_clr(&L[15]);
    goto CL_0;
CL_0:
    return st;
}

// line 68
static AStatus atm_T1_4 (ATask* t, ATrail* tr, AKind k) {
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
        a_depth = D + 4;
#line 69 "battle.atm"
        a_lin = 4194373;
        while (1) {
            {
                a_depth = D + 5;
#line 69 "battle.atm"
                a_lin = 4194373;
                a_lin = 4194373;
                st = a_await_val(tr, atm_K[30]);
                if (st == A_AWAIT) {
                    tr->pc = 1;
                    return A_AWAIT;
AW_1:
                    base = a_top;
                    a_lin = 4194373;
                    a_depth = D + 5;
                    st = a_resumed(tr, k);
                }
                if (st != A_OK) goto CL_4;
                a_pay_clear();
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 80 "battle.atm"
                a_lin = 4194384;
                a_set(&L[24], a_tab());
                if ((st = a_cat(&L[25], L[24], L[7])) != A_OK) goto CL_4;
                a_clr(&L[24]);
                if ((st = a_cat(&L[26], L[25], L[3])) != A_OK) goto CL_4;
                a_clr(&L[25]);
                if ((st = a_cat(&L[27], L[26], L[5])) != A_OK) goto CL_4;
                a_clr(&L[26]);
                if ((st = a_cat(&L[28], L[27], L[1])) != A_OK) goto CL_4;
                a_clr(&L[27]);
                a_lin = 4194384;
                a_mov(&L[23], &L[28]);
                a_name(L[23], D + 5);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 84 "battle.atm"
                a_lin = 4194388;
                a_pushc(L[23]);
                n0 = 1;
                a_adj(n0, 3);
                a_pop(&L[31]);
                a_pop(&L[30]);
                a_pop(&L[29]);
                if ((st = ((L[29].type == A_NIL) ? a_error("invalid loop : unexpected nil") : A_OK)) != A_OK) goto CL_4;
                while (1) {
                    if ((st = a_next(L[29], L[30], L[31], &L[32], &L[33], &L[34])) != A_OK) goto CL_4;
                    if (L[33].type == A_NIL) break;
                    a_name(L[33], D + 5);
                    a_name(L[34], D + 5);
                    {
                        a_depth = D + 6;
#line 85 "battle.atm"
                        a_lin = 4194389;
                        a_pushc(L[23]);
                        n1 = 1;
                        a_adj(n1, 3);
                        a_pop(&L[37]);
                        a_pop(&L[36]);
                        a_pop(&L[35]);
                        if ((st = ((L[35].type == A_NIL) ? a_error("invalid loop : unexpected nil") : A_OK)) != A_OK) goto CL_7;
                        while (1) {
                            if ((st = a_next(L[35], L[36], L[37], &L[38], &L[39], &L[40])) != A_OK) goto CL_7;
                            if (L[39].type == A_NIL) break;
                            a_name(L[39], D + 6);
                            a_name(L[40], D + 6);
                            {
                                a_depth = D + 7;
#line 86 "battle.atm"
                                a_lin = 4194390;
                                a_set(&L[47], a_bool(a_eq(L[34], L[40])));
                                a_mov(&L[46], &L[47]);
                                if (!a_truthy(L[46])) {
                                    if ((st = a_index(&L[49], L[34], atm_K[31])) != A_OK) goto CL_10;
                                    if ((st = a_index(&L[50], L[49], atm_K[1])) != A_OK) goto CL_10;
                                    a_clr(&L[49]);
                                    a_set(&L[51], a_bool(a_eq(L[50], atm_K[22])));
                                    a_clr(&L[50]);
                                    a_mov(&L[48], &L[51]);
                                    if (a_truthy(L[48])) {
                                        if ((st = a_index(&L[52], L[40], atm_K[31])) != A_OK) goto CL_10;
                                        if ((st = a_index(&L[53], L[52], atm_K[1])) != A_OK) goto CL_10;
                                        a_clr(&L[52]);
                                        a_set(&L[54], a_bool(a_eq(L[53], atm_K[7])));
                                        a_clr(&L[53]);
                                        a_mov(&L[48], &L[54]);
                                    }
                                    a_mov(&L[46], &L[48]);
                                }
                                a_mov(&L[45], &L[46]);
                                if (!a_truthy(L[45])) {
                                    if ((st = a_index(&L[56], L[34], atm_K[31])) != A_OK) goto CL_10;
                                    if ((st = a_index(&L[57], L[56], atm_K[1])) != A_OK) goto CL_10;
                                    a_clr(&L[56]);
                                    a_set(&L[58], a_bool(a_eq(L[57], atm_K[7])));
                                    a_clr(&L[57]);
                                    a_mov(&L[55], &L[58]);
                                    if (a_truthy(L[55])) {
                                        if ((st = a_index(&L[59], L[40], atm_K[31])) != A_OK) goto CL_10;
                                        if ((st = a_index(&L[60], L[59], atm_K[1])) != A_OK) goto CL_10;
                                        a_clr(&L[59]);
                                        a_set(&L[61], a_bool(a_eq(L[60], atm_K[22])));
                                        a_clr(&L[60]);
                                        a_mov(&L[55], &L[61]);
                                    }
                                    a_mov(&L[45], &L[55]);
                                }
                                a_mov(&L[44], &L[45]);
                                if (!a_truthy(L[44])) {
                                    if ((st = a_index(&L[63], L[34], atm_K[31])) != A_OK) goto CL_10;
                                    if ((st = a_index(&L[64], L[63], atm_K[1])) != A_OK) goto CL_10;
                                    a_clr(&L[63]);
                                    a_set(&L[65], a_bool(a_eq(L[64], atm_K[2])));
                                    a_clr(&L[64]);
                                    a_mov(&L[62], &L[65]);
                                    if (a_truthy(L[62])) {
                                        if ((st = a_index(&L[66], L[40], atm_K[31])) != A_OK) goto CL_10;
                                        if ((st = a_index(&L[67], L[66], atm_K[1])) != A_OK) goto CL_10;
                                        a_clr(&L[66]);
                                        a_set(&L[68], a_bool(a_eq(L[67], atm_K[0])));
                                        a_clr(&L[67]);
                                        a_mov(&L[62], &L[68]);
                                    }
                                    a_mov(&L[44], &L[62]);
                                }
                                a_mov(&L[43], &L[44]);
                                if (!a_truthy(L[43])) {
                                    if ((st = a_index(&L[70], L[34], atm_K[31])) != A_OK) goto CL_10;
                                    if ((st = a_index(&L[71], L[70], atm_K[1])) != A_OK) goto CL_10;
                                    a_clr(&L[70]);
                                    a_set(&L[72], a_bool(a_eq(L[71], atm_K[0])));
                                    a_clr(&L[71]);
                                    a_mov(&L[69], &L[72]);
                                    if (a_truthy(L[69])) {
                                        if ((st = a_index(&L[73], L[40], atm_K[31])) != A_OK) goto CL_10;
                                        if ((st = a_index(&L[74], L[73], atm_K[1])) != A_OK) goto CL_10;
                                        a_clr(&L[73]);
                                        a_set(&L[75], a_bool(a_eq(L[74], atm_K[2])));
                                        a_clr(&L[74]);
                                        a_mov(&L[69], &L[75]);
                                    }
                                    a_mov(&L[43], &L[69]);
                                }
                                a_mov(&L[42], &L[43]);
                                if (!a_truthy(L[42])) {
                                    if ((st = a_index(&L[77], L[34], atm_K[31])) != A_OK) goto CL_10;
                                    if ((st = a_index(&L[78], L[77], atm_K[1])) != A_OK) goto CL_10;
                                    a_clr(&L[77]);
                                    a_set(&L[79], a_bool(a_eq(L[78], atm_K[32])));
                                    a_clr(&L[78]);
                                    a_mov(&L[76], &L[79]);
                                    if (a_truthy(L[76])) {
                                        if ((st = a_index(&L[80], L[40], atm_K[31])) != A_OK) goto CL_10;
                                        if ((st = a_index(&L[81], L[80], atm_K[1])) != A_OK) goto CL_10;
                                        a_clr(&L[80]);
                                        a_set(&L[82], a_bool(a_eq(L[81], atm_K[32])));
                                        a_clr(&L[81]);
                                        a_mov(&L[76], &L[82]);
                                    }
                                    a_mov(&L[42], &L[76]);
                                }
                                a_lin = 4194390;
                                a_mov(&L[41], &L[42]);
                                a_name(L[41], D + 7);
                                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_10;
#line 94 "battle.atm"
                                a_lin = 4194398;
                                a_not(&L[84], L[41]);
                                a_mov(&L[83], &L[84]);
                                if (a_truthy(L[83])) {
                                    a_cpy(&L[86], atm_G_main_rect_vs_rect);
                                    if ((st = a_index(&L[87], L[34], atm_K[31])) != A_OK) goto CL_10;
                                    if ((st = a_index(&L[88], L[87], atm_K[33])) != A_OK) goto CL_10;
                                    a_clr(&L[87]);
                                    if ((st = a_index(&L[89], L[40], atm_K[31])) != A_OK) goto CL_10;
                                    if ((st = a_index(&L[90], L[89], atm_K[33])) != A_OK) goto CL_10;
                                    a_clr(&L[89]);
                                    a_pushm(&L[88]);
                                    a_pushm(&L[90]);
                                    n2 = 2;
                                    {
                                        int b = a_top - n2;
                                        a_lin = 4194398;
                                        if ((st = a_call(L[86], b)) != A_OK) goto CL_10;
                                        a_ret1(&L[85], b);
                                    }
                                    a_clr(&L[86]);
                                    a_mov(&L[83], &L[85]);
                                }
                                if (a_truthy(L[83])) {
                                    a_clr(&L[83]);
                                    {
                                        a_depth = D + 8;
#line 95 "battle.atm"
                                        a_lin = 4194399;
                                        a_lin = 4194399;
                                        if ((st = a_emit(L[34], atm_K[34])) != A_OK) goto CL_11;
                                        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_11;
#line 96 "battle.atm"
                                        a_lin = 4194400;
                                        a_lin = 4194400;
                                        if ((st = a_emit(L[40], atm_K[34])) != A_OK) goto CL_11;
CL_11: A_UNUSED;
                                        a_depth = D + 8;
                                        a_depth = D + 7;
                                        if (a_ndrop) st = a_drop_flush(st);
                                        if (st != A_OK) {
                                            a_settop(base);
                                            goto CL_10;
                                        }
                                    }
                                } else {
                                    a_clr(&L[83]);
                                }
CL_10: A_UNUSED;
                                a_depth = D + 7;
                                a_unname(&L[41], 1, D + 7);
                                a_clrs(&L[41], 50);
                                a_depth = D + 6;
                                if (a_ndrop) st = a_drop_flush(st);
                                if (st == A_BREAK) {
                                    st = A_OK;
                                    a_settop(base);
                                    a_pay_clear();
                                    goto LE_8;
                                }
                                if (st == A_SKIP) {
                                    st = A_OK;
                                    a_settop(base);
                                    goto LE_9;
                                }
                                if (st != A_OK) {
                                    a_settop(base);
                                    goto CL_7;
                                }
                            }
LE_9: ;
                        }
LE_8: ;
                        a_clr(&L[35]);
                        a_clr(&L[36]);
                        a_clr(&L[38]);
CL_7: A_UNUSED;
                        a_depth = D + 6;
                        a_unname(&L[39], 3, D + 6);
                        a_clrs(&L[35], 56);
                        a_depth = D + 5;
                        if (a_ndrop) st = a_drop_flush(st);
                        if (st == A_BREAK) {
                            st = A_OK;
                            a_settop(base);
                            a_pay_clear();
                            goto LE_5;
                        }
                        if (st == A_SKIP) {
                            st = A_OK;
                            a_settop(base);
                            goto LE_6;
                        }
                        if (st != A_OK) {
                            a_settop(base);
                            goto CL_4;
                        }
                    }
LE_6: ;
                }
LE_5: ;
                a_clr(&L[29]);
                a_clr(&L[30]);
                a_clr(&L[32]);
CL_4: A_UNUSED;
                a_depth = D + 5;
                a_unname(&L[23], 1, D + 5);
                a_unname(&L[33], 2, D + 5);
                a_unname(&L[39], 3, D + 5);
                a_clrs(&L[23], 68);
                a_depth = D + 4;
                if (a_ndrop) st = a_drop_flush(st);
                if (st == A_BREAK) {
                    st = A_OK;
                    a_settop(base);
                    a_pay_take(&L[22], 0);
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
        a_clr(&L[22]);
LE_2: ;
CL_1: A_UNUSED;
        a_depth = D + 4;
LW_2: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 2;
            return A_AWAIT;
AW_2:
            base = a_top;
            a_lin = 4194400;
            a_depth = D + 4;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
        a_unname(&L[23], 1, D + 4);
        a_unname(&L[33], 2, D + 4);
        a_unname(&L[39], 3, D + 4);
        a_clrs(&L[23], 68);
        a_depth = D + 3;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pay_clear();
    a_pay_addc(L[22]);
    a_clr(&L[22]);
    goto CL_0;
CL_0:
    return st;
}

// line 55
static AStatus atm_T1_2 (ATask* t, ATrail* tr, AKind k) {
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
    }
    {
        a_depth = D + 2;
#line 61 "battle.atm"
        a_lin = 4194365;
        {
            a_depth = D + 3;
            a_lin = 4194365;
            if ((st = a_trail_spawn(t, 3)) != A_OK) goto CL_2;
            a_lin = 4194372;
            if ((st = a_trail_spawn(t, 4)) != A_OK) goto CL_2;
            st = a_await_val(tr, a_bool(0));
            if (st == A_AWAIT) {
                tr->pc = 1;
                return A_AWAIT;
AW_1:
                base = a_top;
                a_lin = 4194365;
                a_depth = D + 3;
                st = a_resumed(tr, k);
            }
            if (st != A_OK) goto CL_2;
            a_pay_clear();
CL_2: A_UNUSED;
            a_depth = D + 3;
LW_2: ;
            if (a_trail_end(tr, 3, &st, base)) {
                a_trail_doom(t, 4);
                tr->pc = 2;
                return A_AWAIT;
AW_2:
                base = a_top;
                a_lin = 4194365;
                a_depth = D + 3;
                st = a_pin_resumed(tr);
                goto LW_2;
            }
LW_3: ;
            if (a_trail_end(tr, 4, &st, base)) {
                tr->pc = 3;
                return A_AWAIT;
AW_3:
                base = a_top;
                a_lin = 4194365;
                a_depth = D + 3;
                st = a_pin_resumed(tr);
                goto LW_3;
            }
            a_unname(&L[16], 1, D + 3);
            a_unname(&L[23], 1, D + 3);
            a_unname(&L[33], 2, D + 3);
            a_unname(&L[39], 3, D + 3);
            a_clrs(&L[15], 76);
            a_depth = D + 2;
            if (a_ndrop) st = a_drop_flush(st);
            if (st != A_OK) {
                a_settop(base);
                goto CL_1;
            }
        }
        n0 = 0;
CL_1: A_UNUSED;
        a_depth = D + 2;
LW_4: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 4;
            return A_AWAIT;
AW_4:
            base = a_top;
            a_lin = 4194365;
            a_depth = D + 2;
            st = a_pin_resumed(tr);
            n0 = a_top - base;
            goto LW_4;
        }
        a_unname(&L[16], 1, D + 2);
        a_unname(&L[23], 1, D + 2);
        a_unname(&L[33], 2, D + 2);
        a_unname(&L[39], 3, D + 2);
        a_clrs(&L[15], 76);
        a_depth = D + 1;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_open(n0, 1);
    a_putc(a_top-n0-1, a_bool(1));
    a_pay_pull(n0 + 1);
    a_join_key = &L[14];
    st = A_JOIN;
    goto CL_0;
CL_0:
    return st;
}

// line 40
static AStatus atm_T1 (ATask* t, ATrail* tr, AKind k) {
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
        case 3: goto AW_3;
        case 4: goto AW_4;
        case 5: goto AW_5;
        case 6: goto AW_6;
        case 7: goto AW_7;
        case 8: goto AW_8;
        case 9: goto AW_9;
    }
    {
        a_depth = D + 0;
#line 42 "battle.atm"
        a_lin = 4194346;
        if ((st = a_tasks(&L[0], a_nil())) != A_OK) goto CL_1;
        a_lin = 4194346;
        a_mov(&L[1], &L[0]);
        if ((st = a_pin(&L[1])) != A_OK) goto CL_1;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 45 "battle.atm"
        a_lin = 4194349;
        if ((st = a_tasks(&L[2], a_int((AInt)3ULL))) != A_OK) goto CL_1;
        a_lin = 4194349;
        a_mov(&L[3], &L[2]);
        if ((st = a_pin(&L[3])) != A_OK) goto CL_1;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 46 "battle.atm"
        a_lin = 4194350;
        if ((st = a_tasks(&L[4], a_int((AInt)3ULL))) != A_OK) goto CL_1;
        a_lin = 4194350;
        a_mov(&L[5], &L[4]);
        if ((st = a_pin(&L[5])) != A_OK) goto CL_1;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 49 "battle.atm"
        a_lin = 4194353;
        if ((st = a_tasks(&L[6], a_int((AInt)2ULL))) != A_OK) goto CL_1;
        a_lin = 4194353;
        a_mov(&L[7], &L[6]);
        if ((st = a_pin(&L[7])) != A_OK) goto CL_1;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 50 "battle.atm"
        a_lin = 4194354;
        a_cpy(&L[8], atm_G_ts_atm_Ship);
        if ((st = a_index(&L[9], atm_G_battle_atm_V, atm_K[0])) != A_OK) goto CL_1;
        a_pushm(&L[9]);
        a_pushc(L[3]);
        n0 = 2;
        a_lin = 4194354;
        if ((st = a_spawn_pool(L[7])) != A_OK) goto CL_1;
        if ((st = a_spawn(&L[10], L[8], L[7], a_top-n0)) != A_OK) goto CL_1;
        a_clr(&L[8]);
        a_clr(&L[10]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 51 "battle.atm"
        a_lin = 4194355;
        a_cpy(&L[11], atm_G_ts_atm_Ship);
        if ((st = a_index(&L[12], atm_G_battle_atm_V, atm_K[7])) != A_OK) goto CL_1;
        a_pushm(&L[12]);
        a_pushc(L[5]);
        n1 = 2;
        a_lin = 4194355;
        if ((st = a_spawn_pool(L[7])) != A_OK) goto CL_1;
        if ((st = a_spawn(&L[13], L[11], L[7], a_top-n1)) != A_OK) goto CL_1;
        a_clr(&L[11]);
        a_clr(&L[13]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 55 "battle.atm"
        a_lin = 4194359;
        {
            a_depth = D + 1;
            a_lin = 4194359;
            if ((st = a_trail_spawn(t, 1)) != A_OK) goto CL_3;
            a_lin = 4194359;
            if ((st = a_trail_spawn(t, 2)) != A_OK) goto CL_3;
            st = a_await_val(tr, a_bool(0));
            if (st == A_AWAIT) {
                tr->pc = 1;
                return A_AWAIT;
AW_1:
                base = a_top;
                a_lin = 4194359;
                a_depth = D + 1;
                st = a_resumed(tr, k);
            }
            if (st != A_OK) goto CL_3;
            a_pay_clear();
CL_3: A_UNUSED;
            a_depth = D + 1;
LW_2: ;
            if (a_trail_end(tr, 1, &st, base)) {
                a_trail_doom(t, 2);
                tr->pc = 2;
                return A_AWAIT;
AW_2:
                base = a_top;
                a_lin = 4194359;
                a_depth = D + 1;
                st = a_pin_resumed(tr);
                goto LW_2;
            }
LW_3: ;
            if (a_trail_end(tr, 2, &st, base)) {
                tr->pc = 3;
                return A_AWAIT;
AW_3:
                base = a_top;
                a_lin = 4194359;
                a_depth = D + 1;
                st = a_pin_resumed(tr);
                goto LW_3;
            }
            a_unname(&L[16], 1, D + 1);
            a_unname(&L[23], 1, D + 1);
            a_unname(&L[33], 2, D + 1);
            a_unname(&L[39], 3, D + 1);
            a_clrs(&L[15], 76);
            a_depth = D + 0;
            if (a_ndrop) st = a_drop_flush(st);
            if (st==A_JOIN && a_join_key==&L[14]) {
                st = A_OK;
                a_settop(base);
                n2 = a_pay_push();
                goto LE_2;
            }
            if (st != A_OK) {
                a_settop(base);
                goto CL_1;
            }
        }
        n2 = 0;
LE_2: ;
        a_lin = 4194359;
        a_adj(n2, 2);
        a_pop(&L[92]);
        a_pop(&L[91]);
        a_name(L[91], D + 0);
        a_name(L[92], D + 0);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 104 "battle.atm"
        a_lin = 4194408;
        if ((st = a_index(&L[93], atm_G_main_sdl, atm_K[35])) != A_OK) goto CL_1;
        if ((st = a_index(&L[94], atm_G_main_SND, atm_K[36])) != A_OK) goto CL_1;
        a_pushm(&L[94]);
        n3 = 1;
        {
            int b = a_top - n3;
            a_lin = 4194408;
            if ((st = a_call(L[93], b)) != A_OK) goto CL_1;
            a_settop(b);
        }
        a_clr(&L[93]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 111 "battle.atm"
        a_lin = 4194415;
        if (a_is(L[92], atm_K[2])) {
            a_cpy(&L[95], (a_truthy(L[92]) ? L[92] : a_bool(1)));
        }
        if (a_truthy(L[95])) {
            a_clr(&L[95]);
            {
                a_depth = D + 1;
#line 112 "battle.atm"
                a_lin = 4194416;
                a_cpy(&t->ret, atm_K[22]);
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
            a_clr(&L[95]);
            if (a_is(L[92], atm_K[22])) {
                a_cpy(&L[96], (a_truthy(L[92]) ? L[92] : a_bool(1)));
            }
            if (a_truthy(L[96])) {
                a_clr(&L[96]);
                {
                    a_depth = D + 1;
#line 113 "battle.atm"
                    a_lin = 4194417;
                    a_cpy(&t->ret, atm_K[2]);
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
                a_clr(&L[96]);
                a_clr(&t->ret);
            }
        }
CL_1: A_UNUSED;
        a_depth = D + 0;
        st = a_blk_xfer(st, &t->ret, 1);
LW_4: ;
        if (a_conf_end(tr, &st, base)) {
            a_orph_doom(tr);
            a_pin_doom(&L[1]);
            a_pin_doom(&L[3]);
            a_pin_doom(&L[5]);
            a_pin_doom(&L[7]);
            tr->pc = 4;
            return A_AWAIT;
AW_4:
            base = a_top;
            a_lin = 4194417;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_4;
        }
LW_5: ;
        if (a_pin_end(tr, &L[7], &st, base)) {
            a_orph_doom(tr);
            a_pin_doom(&L[1]);
            a_pin_doom(&L[3]);
            a_pin_doom(&L[5]);
            tr->pc = 5;
            return A_AWAIT;
AW_5:
            base = a_top;
            a_lin = 4194417;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_5;
        }
LW_6: ;
        if (a_pin_end(tr, &L[5], &st, base)) {
            a_orph_doom(tr);
            a_pin_doom(&L[1]);
            a_pin_doom(&L[3]);
            tr->pc = 6;
            return A_AWAIT;
AW_6:
            base = a_top;
            a_lin = 4194417;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_6;
        }
LW_7: ;
        if (a_pin_end(tr, &L[3], &st, base)) {
            a_orph_doom(tr);
            a_pin_doom(&L[1]);
            tr->pc = 7;
            return A_AWAIT;
AW_7:
            base = a_top;
            a_lin = 4194417;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_7;
        }
LW_8: ;
        if (a_pin_end(tr, &L[1], &st, base)) {
            a_orph_doom(tr);
            tr->pc = 8;
            return A_AWAIT;
AW_8:
            base = a_top;
            a_lin = 4194417;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_8;
        }
LW_9: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 9;
            return A_AWAIT;
AW_9:
            base = a_top;
            a_lin = 4194417;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_9;
        }
        a_pin_clr(&L[7]);
        a_pin_clr(&L[5]);
        a_pin_clr(&L[3]);
        a_pin_clr(&L[1]);
        a_unname(&L[1], 1, D + 0);
        a_unname(&L[3], 1, D + 0);
        a_unname(&L[5], 1, D + 0);
        a_unname(&L[7], 1, D + 0);
        a_unname(&L[16], 1, D + 0);
        a_unname(&L[23], 1, D + 0);
        a_unname(&L[33], 2, D + 0);
        a_unname(&L[39], 3, D + 0);
        a_unname(&L[91], 2, D + 0);
        a_clrs(&L[0], 97);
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

static const ATrailD atm_P1_T[] = {
    { atm_T1, -1, 1, -1, 0 },
    { atm_T1_1, 0, -1, 2, 2 },
    { atm_T1_2, 0, 3, -1, 2 },
    { atm_T1_3, 2, -1, 4, 4 },
    { atm_T1_4, 2, -1, -1, 4 },
};
static const AProto atm_P1 = { 97, 0, 0, 5, atm_P1_T };

// line 1
static AStatus atm_T0 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    int n1 A_UNUSED = 0;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
    }
    {
        a_depth = D + 0;
#line 3 "battle.atm"
        a_lin = 4194307;
        a_set(&L[0], a_tab());
        a_set(&L[1], a_tab());
        a_born(L[1], atm_K[1]);
        a_born(L[1], atm_K[2]);
        if ((st = a_setindex(L[1], atm_K[1], atm_K[2])) != A_OK) goto CL_1;
        a_cpy(&L[3], atm_G_main_PP);
        a_pushc(a_int((AInt)10ULL));
        a_pushc(a_int((AInt)50ULL));
        n0 = 2;
        {
            int b = a_top - n0;
            a_lin = 4194310;
            if ((st = a_call(L[3], b)) != A_OK) goto CL_1;
            a_ret1(&L[2], b);
        }
        a_clr(&L[3]);
        a_born(L[1], atm_K[3]);
        a_born(L[1], L[2]);
        if ((st = a_setindex(L[1], atm_K[3], L[2])) != A_OK) goto CL_1;
        a_clr(&L[2]);
        a_set(&L[4], a_tab());
        a_set(&L[5], a_tab());
        a_born(L[5], atm_K[0]);
        a_born(L[5], atm_K[6]);
        if ((st = a_setindex(L[5], atm_K[0], atm_K[6])) != A_OK) goto CL_1;
        a_born(L[5], atm_K[7]);
        a_born(L[5], atm_K[8]);
        if ((st = a_setindex(L[5], atm_K[7], atm_K[8])) != A_OK) goto CL_1;
        a_born(L[5], atm_K[9]);
        a_born(L[5], atm_K[10]);
        if ((st = a_setindex(L[5], atm_K[9], atm_K[10])) != A_OK) goto CL_1;
        a_born(L[5], atm_K[11]);
        a_born(L[5], atm_K[12]);
        if ((st = a_setindex(L[5], atm_K[11], atm_K[12])) != A_OK) goto CL_1;
        a_born(L[4], atm_K[5]);
        a_born(L[4], L[5]);
        if ((st = a_setindex(L[4], atm_K[5], L[5])) != A_OK) goto CL_1;
        a_clr(&L[5]);
        a_set(&L[6], a_tab());
        a_born(L[6], atm_K[0]);
        a_born(L[6], a_int((AInt)0ULL));
        if ((st = a_setindex(L[6], atm_K[0], a_int((AInt)0ULL))) != A_OK) goto CL_1;
        a_born(L[6], atm_K[7]);
        a_born(L[6], a_int((AInt)1ULL));
        if ((st = a_setindex(L[6], atm_K[7], a_int((AInt)1ULL))) != A_OK) goto CL_1;
        a_born(L[6], atm_K[9]);
        a_born(L[6], a_int((AInt)2ULL));
        if ((st = a_setindex(L[6], atm_K[9], a_int((AInt)2ULL))) != A_OK) goto CL_1;
        a_born(L[6], atm_K[11]);
        a_born(L[6], a_int((AInt)3ULL));
        if ((st = a_setindex(L[6], atm_K[11], a_int((AInt)3ULL))) != A_OK) goto CL_1;
        a_born(L[4], atm_K[13]);
        a_born(L[4], L[6]);
        if ((st = a_setindex(L[4], atm_K[13], L[6])) != A_OK) goto CL_1;
        a_clr(&L[6]);
        a_born(L[4], atm_K[14]);
        a_born(L[4], atm_K[15]);
        if ((st = a_setindex(L[4], atm_K[14], atm_K[15])) != A_OK) goto CL_1;
        a_born(L[1], atm_K[4]);
        a_born(L[1], L[4]);
        if ((st = a_setindex(L[1], atm_K[4], L[4])) != A_OK) goto CL_1;
        a_clr(&L[4]);
        a_set(&L[7], a_tab());
        a_born(L[7], atm_K[17]);
        a_born(L[7], a_int((AInt)0ULL));
        if ((st = a_setindex(L[7], atm_K[17], a_int((AInt)0ULL))) != A_OK) goto CL_1;
        if ((st = a_div(&L[8], atm_G_main_W, a_int((AInt)2ULL))) != A_OK) goto CL_1;
        a_born(L[7], atm_K[18]);
        a_born(L[7], L[8]);
        if ((st = a_setindex(L[7], atm_K[18], L[8])) != A_OK) goto CL_1;
        a_clr(&L[8]);
        a_born(L[1], atm_K[16]);
        a_born(L[1], L[7]);
        if ((st = a_setindex(L[1], atm_K[16], L[7])) != A_OK) goto CL_1;
        a_clr(&L[7]);
        a_set(&L[9], a_tab());
        a_born(L[9], atm_K[1]);
        a_born(L[9], atm_K[0]);
        if ((st = a_setindex(L[9], atm_K[1], atm_K[0])) != A_OK) goto CL_1;
        a_born(L[9], atm_K[19]);
        a_born(L[9], a_int((AInt)1ULL));
        if ((st = a_setindex(L[9], atm_K[19], a_int((AInt)1ULL))) != A_OK) goto CL_1;
        a_born(L[1], atm_K[14]);
        a_born(L[1], L[9]);
        if ((st = a_setindex(L[1], atm_K[14], L[9])) != A_OK) goto CL_1;
        a_clr(&L[9]);
        a_born(L[1], atm_K[20]);
        a_born(L[1], atm_K[21]);
        if ((st = a_setindex(L[1], atm_K[20], atm_K[21])) != A_OK) goto CL_1;
        a_born(L[0], atm_K[0]);
        a_born(L[0], L[1]);
        if ((st = a_setindex(L[0], atm_K[0], L[1])) != A_OK) goto CL_1;
        a_clr(&L[1]);
        a_set(&L[10], a_tab());
        a_born(L[10], atm_K[1]);
        a_born(L[10], atm_K[22]);
        if ((st = a_setindex(L[10], atm_K[1], atm_K[22])) != A_OK) goto CL_1;
        a_cpy(&L[12], atm_G_main_PP);
        a_pushc(a_int((AInt)90ULL));
        a_pushc(a_int((AInt)50ULL));
        n1 = 2;
        {
            int b = a_top - n1;
            a_lin = 4194322;
            if ((st = a_call(L[12], b)) != A_OK) goto CL_1;
            a_ret1(&L[11], b);
        }
        a_clr(&L[12]);
        a_born(L[10], atm_K[3]);
        a_born(L[10], L[11]);
        if ((st = a_setindex(L[10], atm_K[3], L[11])) != A_OK) goto CL_1;
        a_clr(&L[11]);
        a_set(&L[13], a_tab());
        a_set(&L[14], a_tab());
        a_born(L[14], atm_K[0]);
        a_born(L[14], atm_K[23]);
        if ((st = a_setindex(L[14], atm_K[0], atm_K[23])) != A_OK) goto CL_1;
        a_born(L[14], atm_K[7]);
        a_born(L[14], atm_K[24]);
        if ((st = a_setindex(L[14], atm_K[7], atm_K[24])) != A_OK) goto CL_1;
        a_born(L[14], atm_K[9]);
        a_born(L[14], atm_K[25]);
        if ((st = a_setindex(L[14], atm_K[9], atm_K[25])) != A_OK) goto CL_1;
        a_born(L[14], atm_K[11]);
        a_born(L[14], atm_K[26]);
        if ((st = a_setindex(L[14], atm_K[11], atm_K[26])) != A_OK) goto CL_1;
        a_born(L[13], atm_K[5]);
        a_born(L[13], L[14]);
        if ((st = a_setindex(L[13], atm_K[5], L[14])) != A_OK) goto CL_1;
        a_clr(&L[14]);
        a_set(&L[15], a_tab());
        a_born(L[15], atm_K[0]);
        a_born(L[15], a_int((AInt)1ULL));
        if ((st = a_setindex(L[15], atm_K[0], a_int((AInt)1ULL))) != A_OK) goto CL_1;
        a_born(L[15], atm_K[7]);
        a_born(L[15], a_int((AInt)0ULL));
        if ((st = a_setindex(L[15], atm_K[7], a_int((AInt)0ULL))) != A_OK) goto CL_1;
        a_born(L[15], atm_K[9]);
        a_born(L[15], a_int((AInt)2ULL));
        if ((st = a_setindex(L[15], atm_K[9], a_int((AInt)2ULL))) != A_OK) goto CL_1;
        a_born(L[15], atm_K[11]);
        a_born(L[15], a_int((AInt)3ULL));
        if ((st = a_setindex(L[15], atm_K[11], a_int((AInt)3ULL))) != A_OK) goto CL_1;
        a_born(L[13], atm_K[13]);
        a_born(L[13], L[15]);
        if ((st = a_setindex(L[13], atm_K[13], L[15])) != A_OK) goto CL_1;
        a_clr(&L[15]);
        a_born(L[13], atm_K[14]);
        a_born(L[13], atm_K[27]);
        if ((st = a_setindex(L[13], atm_K[14], atm_K[27])) != A_OK) goto CL_1;
        a_born(L[10], atm_K[4]);
        a_born(L[10], L[13]);
        if ((st = a_setindex(L[10], atm_K[4], L[13])) != A_OK) goto CL_1;
        a_clr(&L[13]);
        a_set(&L[16], a_tab());
        if ((st = a_div(&L[17], atm_G_main_W, a_int((AInt)2ULL))) != A_OK) goto CL_1;
        a_born(L[16], atm_K[17]);
        a_born(L[16], L[17]);
        if ((st = a_setindex(L[16], atm_K[17], L[17])) != A_OK) goto CL_1;
        a_clr(&L[17]);
        a_born(L[16], atm_K[18]);
        a_born(L[16], atm_G_main_W);
        if ((st = a_setindex(L[16], atm_K[18], atm_G_main_W)) != A_OK) goto CL_1;
        a_born(L[10], atm_K[16]);
        a_born(L[10], L[16]);
        if ((st = a_setindex(L[10], atm_K[16], L[16])) != A_OK) goto CL_1;
        a_clr(&L[16]);
        a_set(&L[18], a_tab());
        a_born(L[18], atm_K[1]);
        a_born(L[18], atm_K[7]);
        if ((st = a_setindex(L[18], atm_K[1], atm_K[7])) != A_OK) goto CL_1;
        if ((st = a_neg(&L[19], a_int((AInt)1ULL))) != A_OK) goto CL_1;
        a_born(L[18], atm_K[19]);
        a_born(L[18], L[19]);
        if ((st = a_setindex(L[18], atm_K[19], L[19])) != A_OK) goto CL_1;
        a_clr(&L[19]);
        a_born(L[10], atm_K[14]);
        a_born(L[10], L[18]);
        if ((st = a_setindex(L[10], atm_K[14], L[18])) != A_OK) goto CL_1;
        a_clr(&L[18]);
        a_born(L[10], atm_K[20]);
        a_born(L[10], atm_K[28]);
        if ((st = a_setindex(L[10], atm_K[20], atm_K[28])) != A_OK) goto CL_1;
        a_born(L[0], atm_K[7]);
        a_born(L[0], L[10]);
        if ((st = a_setindex(L[0], atm_K[7], L[10])) != A_OK) goto CL_1;
        a_clr(&L[10]);
        a_lin = 4194307;
        a_mov(&atm_G_battle_atm_V, &L[0]);
        a_name(atm_G_battle_atm_V, 1);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 40 "battle.atm"
        a_lin = 4194344;
        a_set(&L[20], a_task(&atm_P1, 0));
        a_lin = 4194344;
        a_name(L[20], 1);
        if ((st = a_chk_store(L[20], 1)) != A_OK) goto CL_1;
        a_mov(&atm_G_battle_atm_Battle, &L[20]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 1 "battle.atm"
        a_lin = 4194305;
        a_lin = 4194305;
        st = a_await_val(tr, a_bool(0));
        if (st == A_AWAIT) {
            tr->pc = 1;
            return A_AWAIT;
AW_1:
            base = a_top;
            a_lin = 4194305;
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
            a_lin = 4194305;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
        a_clrs(&L[0], 21);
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
const AProto atm_M_battle_atm = { 21, 0, 0, 1, atm_P0_T };

void atm_U_battle_atm_free (int consts) {
    if (consts) {
        a_clrs(atm_K, 37);
        return;
    }
    a_clr(&atm_G_battle_atm_V);
    a_clr(&atm_G_battle_atm_Battle);
}


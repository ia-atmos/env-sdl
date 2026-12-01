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

#line 5 "res/drawmod.atm"

static void drawmod_rect (int x, int y, int w, int h) {
    SDL_SetRenderDrawColor(sdl_ren(), 0, 255, 0, 255);
    SDL_Rect r = { x, y, w, h };
    SDL_RenderFillRect(sdl_ren(), &r);
}


AVal atm_G_res_drawmod_atm_drawmod;
AVal atm_G_res_drawmod_atm_drawmod_info;
extern AVal atm_G_main_sdl;

static AVal atm_K[1];

void atm_U_res_drawmod_atm_init (void) {
    atm_K[0] = a_str("fill", 4);
}

static AStatus atm_F1 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F2 (AFunc* self, int argc, AVal* argv);
static AStatus atm_T0 (ATask* t, ATrail* tr, AKind k);

// line 13
static AStatus atm_F1 (AFunc* self, int argc, AVal* argv) {
    AVal L[2];
    a_nils(L, 2);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    int n1 A_UNUSED = 0;
    a_lin = 2097165;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    {
        a_depth = D + 0;
#line 14 "res/drawmod.atm"
        a_lin = 2097166;
#line 14 "res/drawmod.atm"
drawmod_rect(4, 0, 4, 2);
;
        if (st != A_OK) goto CL_1;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 15 "res/drawmod.atm"
        a_lin = 2097167;
#line 15 "res/drawmod.atm"
SDL_RenderCopy(sdl_ren(), sdl_tex(L[0]), NULL, &(SDL_Rect){0,2,4,2});
;
        if (st != A_OK) goto CL_1;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 16 "res/drawmod.atm"
        a_lin = 2097168;
        if ((st = a_index(&L[1], atm_G_main_sdl, atm_K[0])) != A_OK) goto CL_1;
        a_pushc(a_int((AInt)4278190335ULL));
        a_pushc(a_int((AInt)0ULL));
        a_pushc(a_int((AInt)0ULL));
        a_pushc(a_int((AInt)4ULL));
        a_pushc(a_int((AInt)2ULL));
        n1 = 5;
        {
            int b = a_top - n1;
            a_lin = 2097168;
            if ((st = a_call(L[1], b)) != A_OK) goto CL_1;
            n0 = a_top - b;
        }
        a_clr(&L[1]);
CL_1: A_UNUSED;
        a_depth = D + 0;
        a_clrs(&L[1], 1);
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
    a_clrs(L, 2);
    if (st == A_RETURN) {
        st = A_OK;
        a_pay_push();
    }
    return st;
}

// line 19
static AStatus atm_F2 (AFunc* self, int argc, AVal* argv) {
    AVal L[5];
    a_nils(L, 5);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    int n1 A_UNUSED = 0;
    {
        a_depth = D + 0;
#line 20 "res/drawmod.atm"
        a_lin = 2097172;
#line 20 "res/drawmod.atm"
a_set(&L[2], a_number(( ({ int w, h; sdl_size(&w, &h); w; }))));
        if (st != A_OK) goto CL_1;
        a_mov(&L[1], &L[2]);
        a_lin = 2097172;
        a_mov(&L[0], &L[1]);
        a_name(L[0], D + 0);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 21 "res/drawmod.atm"
        a_lin = 2097173;
#line 21 "res/drawmod.atm"
a_set(&L[4], a_number(( SDL_FRAME)));
        if (st != A_OK) goto CL_1;
        a_mov(&L[3], &L[4]);
        a_pushc(L[0]);
        a_pushm(&L[3]);
        n1 = 2;
        a_pay_pull(n1);
        st = A_RETURN;
        goto CL_1;
        n0 = 0;
CL_1: A_UNUSED;
        a_depth = D + 0;
        a_unname(&L[0], 1, D + 0);
        a_clrs(&L[0], 5);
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
#line 5 "res/drawmod.atm"
        a_lin = 2097157;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 13 "res/drawmod.atm"
        a_lin = 2097165;
        a_set(&L[0], a_func(atm_F1, 0));
        a_lin = 2097165;
        a_name(L[0], 1);
        if ((st = a_chk_store(L[0], 1)) != A_OK) goto CL_1;
        a_mov(&atm_G_res_drawmod_atm_drawmod, &L[0]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 19 "res/drawmod.atm"
        a_lin = 2097171;
        a_set(&L[1], a_func(atm_F2, 0));
        a_lin = 2097171;
        a_name(L[1], 1);
        if ((st = a_chk_store(L[1], 1)) != A_OK) goto CL_1;
        a_mov(&atm_G_res_drawmod_atm_drawmod_info, &L[1]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 1 "res/drawmod.atm"
        a_lin = 2097153;
        a_lin = 2097153;
        st = a_await_val(tr, a_bool(0));
        if (st == A_AWAIT) {
            tr->pc = 1;
            return A_AWAIT;
AW_1:
            base = a_top;
            a_lin = 2097153;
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
            a_lin = 2097153;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
        a_clrs(&L[0], 2);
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
const AProto atm_M_res_drawmod_atm = { 2, 0, 0, 1, atm_P0_T };

void atm_U_res_drawmod_atm_free (int consts) {
    if (consts) {
        a_clrs(atm_K, 1);
        return;
    }
    a_clr(&atm_G_res_drawmod_atm_drawmod_info);
    a_clr(&atm_G_res_drawmod_atm_drawmod);
}


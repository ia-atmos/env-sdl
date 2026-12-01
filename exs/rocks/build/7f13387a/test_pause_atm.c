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

#line 92 "/home/user/env-sdl/env.atm"


// The tags of the events, all in this place.
#define SDL_EVT_QUIT    "quit"
#define SDL_EVT_KEY_DN  "key.dn"
#define SDL_EVT_KEY_UP  "key.up"
#define SDL_EVT_MOTION  "mouse.motion"
#define SDL_EVT_BUT_DN  "mouse.button.dn"
#define SDL_EVT_BUT_UP  "mouse.button.up"
#define SDL_EVT_FRAME   "frame"
#define SDL_EVT_DRAW    "draw"

// The fields of the events.
#define SDL_FLD_KEY     "key"
#define SDL_FLD_CODE    "code"
#define SDL_FLD_X       "x"
#define SDL_FLD_Y       "y"
#define SDL_FLD_BUTTON  "button"
#define SDL_FLD_N       "n"
#define SDL_FLD_US      "us"

static SDL_Window*   SDL_WIN = NULL;
static SDL_Renderer* SDL_REN = NULL;
static SDL_Surface*  SDL_SCR = NULL;    // the screen, in the software path
static SDL_Texture*  SDL_SCR_TEX = NULL;
static int           SDL_LW  = 0;       // the logical size, or 0
static int           SDL_LH  = 0;
static int           SDL_FPS = 60;      // the cap of frames per second (0: none)
static int           SDL_FIXED = 0;     // frames of exactly 1/SDL_FPS s
static int           SDL_CLEAR = 1;     // clears the screen before the passes
static int           SDL_SND = 0;       // the audio device is open
static int           SDL_SND_TRIED = 0; // its opening was tried (sdl_audio)
static double        SDL_SND_VOL = 1.0; // the volume of the sounds
static Mix_Music*    SDL_MUS = NULL;    // the music, and its file
static double        SDL_MUS_FROM = 0;  // its loop: from `to` back to `from`
static double        SDL_MUS_TO   = 0;  //  (seconds; no loop if `to` is 0)
static char*         SDL_MUS_PATH = NULL;
int                  SDL_MX  = 0;       // the last position of the mouse
int                  SDL_MY  = 0;
static Uint8         SDL_KEYS[SDL_NUM_SCANCODES];  // pressed, by scancode
static double        SDL_CLOCK = 1.0;   // the factor of the clock
int                  SDL_FRAME = 0;     // the current frame, from 1
int                  SDL_TESTING = 0;   // in the test mode (SDL_ATM_FRAMES, or --test)
int                  SDL_TEST = 0;      // under --test (set by a `test` block below)
static void        (*SDL_FLUSH) (int) = NULL;  // see sdl_on_flush
static char*         SDL_PASSES[8] = { NULL };  // the tags of the passes

static const char SDL_KIND_IMG[] = "sdl.image";
static const char SDL_KIND_FNT[] = "sdl.font";
static const char SDL_KIND_SND[] = "sdl.sound";

// An image: its pixels in a surface, and a texture made from it at its
// first draw. The surface has the format of the file; in the software
// path, it is converted to ARGB8888 at its first draw, unless `raw`.
typedef struct {
    SDL_Surface* sfc;
    SDL_Texture* tex;
    int          raw;   // keeps the format of the file
    int          cvt;   // converted to ARGB8888 (software path)
} SDL_Image;

static void sdl_img_fin (void* p) {
    SDL_Image* img = p;
    if (img->tex != NULL) {
        SDL_DestroyTexture(img->tex);
    }
    SDL_FreeSurface(img->sfc);
    free(img);
}

static void sdl_fnt_fin (void* p) { TTF_CloseFont(p); }

// A sound: its chunk, or NULL with no audio device.
typedef struct {
    Mix_Chunk* chk;
} SDL_Sound;

static void sdl_snd_fin (void* p) {
    SDL_Sound* snd = p;
    if (snd->chk != NULL) {
        Mix_FreeChunk(snd->chk);
    }
    free(snd);
}

// A number as an int (truncated), or `def`.
static int sdl_int (AVal v, int def) {
    return a_isnum(v) ? (int)a_dbl(v) : def;
}

// 0xRRGGBBAA as a color, or `def`.
static SDL_Color sdl_rgba (AVal v, uint32_t def) {
    uint32_t c = a_isnum(v) ? (uint32_t)(int64_t)a_dbl(v) : def;
    SDL_Color clr = { (c>>24)&0xFF, (c>>16)&0xFF, (c>>8)&0xFF, c&0xFF };
    return clr;
}

// Field of a table as a number, or `def`.
static double sdl_fld (AVal t, const char* k, double def) {
    if (t.type != A_TAB) {
        return def;
    }
    AVal key = a_strz(k);
    AVal v = a_tab_get(A_TAB_OF(t), key);
    a_dec(key);
    return a_isnum(v) ? a_dbl(v) : def;
}

// Field of a table as a C string, or `def`.
static const char* sdl_str (AVal t, const char* k, const char* def) {
    if (t.type != A_TAB) {
        return def;
    }
    AVal key = a_strz(k);
    AVal v = a_tab_get(A_TAB_OF(t), key);
    a_dec(key);
    return (v.type == A_STR) ? A_STR_OF(v)->s : def;
}

// The scancode of a name: the name of a key ('A', 'Left Shift'), or
// else of a scancode; SDL_SCANCODE_UNKNOWN if none.
static SDL_Scancode sdl_code (AVal name) {
    if (name.type != A_STR) {
        return SDL_SCANCODE_UNKNOWN;
    }
    SDL_Keycode key = SDL_GetKeyFromName(A_STR_OF(name)->s);
    SDL_Scancode code = (key != SDLK_UNKNOWN) ? SDL_GetScancodeFromKey(key)
        : SDL_GetScancodeFromName(A_STR_OF(name)->s);
    return (code>SDL_SCANCODE_UNKNOWN && code<SDL_NUM_SCANCODES) ? code : SDL_SCANCODE_UNKNOWN;
}

// Whether the key of a name is pressed.
static int sdl_key (AVal name) {
    SDL_Scancode code = sdl_code(name);
    return (code != SDL_SCANCODE_UNKNOWN) ? SDL_KEYS[code] : 0;
}

// Sets the state of the key of a name (sdl.test.key).
static void sdl_key_set (AVal name, int down) {
    SDL_Scancode code = sdl_code(name);
    if (code != SDL_SCANCODE_UNKNOWN) {
        SDL_KEYS[code] = down;
    }
}

// The window in fullscreen or not, its size (if not in fullscreen, and
// greater than 0), the mouse grabbed in it, and the cursor shown. In
// the test mode, the window keeps its size.
static void sdl_display (int full, int w, int h, int grab, int cursor) {
    if (SDL_WIN == NULL) {
        return;
    }
    if (!SDL_TESTING && !SDL_TEST) {
        SDL_SetWindowFullscreen(SDL_WIN, full ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0);
        if (!full && w>0 && h>0) {
            SDL_SetWindowSize(SDL_WIN, w, h);
            SDL_SetWindowPosition(SDL_WIN, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
        }
    }
    SDL_SetWindowGrab(SDL_WIN, grab ? SDL_TRUE : SDL_FALSE);
    SDL_ShowCursor(cursor ? SDL_ENABLE : SDL_DISABLE);
}

// Field `k` of a table, borrowed, or nil.
static AVal sdl_get (AVal t, AVal k) {
    return (t.type == A_TAB) ? a_tab_get(A_TAB_OF(t), k) : a_nil();
}

static void sdl_window (AVal t) {
    int w = (int) sdl_fld(t, "width",  640);
    int h = (int) sdl_fld(t, "height", 480);
    int fps = (int) sdl_fld(t, "fps", 60);
    SDL_FPS = (fps > 0) ? fps : 0;
    AVal k = a_strz("fixed");
    SDL_FIXED = a_truthy(sdl_get(t, k));
    a_dec(k);
    k = a_strz("logical");
    AVal lg = sdl_get(t, k);
    a_dec(k);
    SDL_LW = sdl_int(sdl_get(lg, a_int(0)), 0);
    SDL_LH = sdl_int(sdl_get(lg, a_int(1)), 0);
    // under --test, no window is shown: the dummy driver, unless the test
    // names another
    if (SDL_TEST && getenv("SDL_VIDEODRIVER")==NULL) {
        SDL_setenv("SDL_VIDEODRIVER", "dummy", 1);
    }
    if (SDL_InitSubSystem(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "sdl : %s\n", SDL_GetError());
        exit(1);
    }
    SDL_WIN = SDL_CreateWindow(sdl_str(t,"title","Atmos"),
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, w, h, 0);
    if (SDL_WIN != NULL) {
        SDL_REN = SDL_CreateRenderer(SDL_WIN, -1, 0);
    }
    if (SDL_REN == NULL) {
        fprintf(stderr, "sdl : %s\n", SDL_GetError());
        exit(1);
    }
    // the passes of drawing: the tags of a vector, or "draw"
    k = a_strz("passes");
    AVal ps = sdl_get(t, k);
    a_dec(k);
    for (int i=0; i<7; i++) {
        AVal p = sdl_get(ps, a_int(i));
        if (p.type != A_STR) {
            break;
        }
        SDL_PASSES[i] = strdup(A_STR_OF(p)->s);
    }
    k = a_strz("clear");
    AVal cl = sdl_get(t, k);
    a_dec(k);
    SDL_CLEAR = (cl.type == A_NIL) || a_truthy(cl);
    k = a_strz("software");
    int soft = a_truthy(sdl_get(t, k));
    a_dec(k);
    if (soft) {
        // the screen is a surface of the logical size, copied to a
        // texture at each frame, and scaled to the window by SDL (below)
        int sw = (SDL_LW>0 && SDL_LH>0) ? SDL_LW : w;
        int sh = (SDL_LW>0 && SDL_LH>0) ? SDL_LH : h;
        SDL_SCR = SDL_CreateRGBSurfaceWithFormat(0, sw, sh, 32, SDL_PIXELFORMAT_ARGB8888);
        SDL_SCR_TEX = SDL_CreateTexture(SDL_REN, SDL_PIXELFORMAT_ARGB8888,
            SDL_TEXTUREACCESS_STREAMING, sw, sh);
    }
    // the logical size on the renderer, in both paths: SDL scales the
    // picture (one scale, letterboxed) and the events of the mouse
    if (SDL_LW>0 && SDL_LH>0) {
        SDL_RenderSetLogicalSize(SDL_REN, SDL_LW, SDL_LH);
    }
}

// An image from a file, or nil. `raw`: see SDL_Image.
static AVal sdl_image (AVal path, int raw) {
    SDL_Surface* sfc = (path.type == A_STR) ? IMG_Load(A_STR_OF(path)->s) : NULL;
    if (sfc == NULL) {
        return a_nil();
    }
    SDL_Image* img = malloc(sizeof(SDL_Image));
    img->sfc = sfc;
    img->tex = NULL;
    img->raw = raw;
    img->cvt = 0;
    return a_nat(img, sdl_img_fin, SDL_KIND_IMG);
}

// The image of a value, or NULL.
static SDL_Image* sdl_img (AVal v) {
    return (a_nat_is(v,SDL_KIND_IMG)) ? a_nat_ptr(v) : NULL;
}

// The texture of an image, made at its first use, or NULL.
static SDL_Texture* sdl_img_tex (SDL_Image* img) {
    if (img==NULL || SDL_REN==NULL) {
        return NULL;
    }
    if (img->tex == NULL) {
        img->tex = SDL_CreateTextureFromSurface(SDL_REN, img->sfc);
    }
    return img->tex;
}

///////////////////////////////////////////////////////////////////////////////
// THE DOOR IN C
//
// For the C of a program, which draws by itself or keeps pointers of
// SDL. The program keeps the values alive: a pointer that it takes from
// an image is valid while the image is.
//
//  SDL_Window*   sdl_win  (void)       the window, or NULL
//  SDL_Renderer* sdl_ren  (void)       the renderer, or NULL
//  SDL_Surface*  sdl_scr  (void)       the screen, in the software path
//  void          sdl_size (int* w, int* h)
//                                      the size the program draws in
//  SDL_Surface*  sdl_sfc  (AVal img)   the pixels of an image, or NULL;
//                                      in the software path, as the
//                                      environment blits them (ARGB8888,
//                                      unless raw)
//  SDL_Texture*  sdl_tex  (AVal img)   the texture of an image, or NULL
//  AVal          sdl_new_image (SDL_Surface* sfc)
//                                      an image that owns `sfc`
//  void          sdl_on_flush (void (*f) (int render))
//                                      `f` runs at each frame, after the
//                                      passes of drawing, and before the
//                                      screenshot and the present;
//                                      `render` is 0 in a frame of the
//                                      test mode with no screenshot
//  int           SDL_FRAME, SDL_TESTING, SDL_TEST
//                                      the frame, the test mode of the
//                                      variables, and --test
///////////////////////////////////////////////////////////////////////////////

SDL_Window*   sdl_win (void) { return SDL_WIN; }
SDL_Renderer* sdl_ren (void) { return SDL_REN; }
SDL_Surface*  sdl_scr (void) { return SDL_SCR; }

void sdl_size (int* w, int* h) {
    *w = *h = 0;
    if (SDL_SCR != NULL) {
        *w = SDL_SCR->w;
        *h = SDL_SCR->h;
    } else if (SDL_LW>0 && SDL_LH>0) {
        *w = SDL_LW;
        *h = SDL_LH;
    } else if (SDL_REN != NULL) {
        SDL_GetRendererOutputSize(SDL_REN, w, h);
    }
}

static void sdl_blit (AVal v, SDL_Rect* src, SDL_Rect* dst, int alpha);

SDL_Surface* sdl_sfc (AVal v) {
    SDL_Image* img = sdl_img(v);
    if (img == NULL) {
        return NULL;
    }
    if (SDL_SCR != NULL) {
        sdl_blit(v, NULL, NULL, 255);   // converts it, if it is not raw
    }
    return img->sfc;
}

SDL_Texture* sdl_tex (AVal v) {
    return sdl_img_tex(sdl_img(v));
}

AVal sdl_new_image (SDL_Surface* sfc) {
    if (sfc == NULL) {
        return a_nil();
    }
    SDL_Image* img = malloc(sizeof(SDL_Image));
    img->sfc = sfc;
    img->tex = NULL;
    img->raw = 1;
    img->cvt = 0;
    return a_nat(img, sdl_img_fin, SDL_KIND_IMG);
}

void sdl_on_flush (void (*f) (int render)) {
    SDL_FLUSH = f;
}

static AVal sdl_font (AVal path, AVal size) {
    TTF_Font* fnt = (path.type == A_STR && a_isnum(size))
        ? TTF_OpenFont(A_STR_OF(path)->s, (int)a_dbl(size)) : NULL;
    return (fnt == NULL) ? a_nil() : a_nat(fnt, sdl_fnt_fin, SDL_KIND_FNT);
}

static int sdl_img_dim (AVal v, int width) {
    SDL_Image* img = sdl_img(v);
    if (img == NULL) {
        return 0;
    }
    return width ? img->sfc->w : img->sfc->h;
}

// Draws the part `src` of an image into `dst`, with an alpha.
static void sdl_blit (AVal v, SDL_Rect* src, SDL_Rect* dst, int alpha) {
    if (SDL_SCR != NULL) {
        SDL_Image* img = sdl_img(v);
        if (img == NULL) {
            return;
        }
        if (!img->raw && !img->cvt) {
            SDL_Surface* cvt = SDL_ConvertSurfaceFormat(img->sfc, SDL_PIXELFORMAT_ARGB8888, 0);
            if (cvt == NULL) {
                return;
            }
            SDL_FreeSurface(img->sfc);
            img->sfc = cvt;
            img->cvt = 1;
        }
        if (dst == NULL) {
            return;     // only converts it
        }
        SDL_SetSurfaceBlendMode(img->sfc, SDL_BLENDMODE_BLEND);
        SDL_SetSurfaceAlphaMod(img->sfc, alpha);
        int w = src ? src->w : img->sfc->w;
        int h = src ? src->h : img->sfc->h;
        if (dst->w==w && dst->h==h) {
            SDL_BlitSurface(img->sfc, src, SDL_SCR, dst);
        } else {
            SDL_BlitScaled(img->sfc, src, SDL_SCR, dst);
        }
        SDL_SetSurfaceAlphaMod(img->sfc, 255);
        return;
    }
    SDL_Texture* tex = sdl_img_tex(sdl_img(v));
    if (tex == NULL) {
        return;
    }
    if (alpha != 255) {
        SDL_SetTextureAlphaMod(tex, alpha);
    }
    SDL_RenderCopy(SDL_REN, tex, src, dst);
    if (alpha != 255) {
        SDL_SetTextureAlphaMod(tex, 255);
    }
}

// Draws a whole image at a position.
static void sdl_draw (AVal v, int x, int y) {
    SDL_Image* img = sdl_img(v);
    if (img != NULL) {
        SDL_Rect d = { x, y, img->sfc->w, img->sfc->h };
        sdl_blit(v, NULL, &d, 255);
    }
}

// Draws the part `s` of an image into `d`, with an alpha.
static void sdl_part (AVal v, int sx, int sy, int sw, int sh,
    int x, int y, int w, int h, int alpha)
{
    SDL_Rect s = { sx, sy, sw, sh };
    SDL_Rect d = { x, y, w, h };
    sdl_blit(v, &s, &d, alpha);
}

// Draws the part `s` of an image into `d`, rotated by `angle` degrees
// (clockwise, around the center of `d`), flipped (1 horizontally, 2
// vertically, 3 both), modulated by the color `rgba` (its alpha too),
// with a blend mode (0 blend, 1 add, 2 mod, 3 none). In the software
// path, the rotation and the flips are ignored.
static void sdl_draw_ex (AVal v, int sx, int sy, int sw, int sh,
    int x, int y, int w, int h, double angle, int flip, AVal rgba, int blend)
{
    static const SDL_BlendMode MODES[] = {
        SDL_BLENDMODE_BLEND, SDL_BLENDMODE_ADD, SDL_BLENDMODE_MOD, SDL_BLENDMODE_NONE
    };
    SDL_BlendMode mode = MODES[(blend>=0 && blend<=3) ? blend : 0];
    SDL_Color c = sdl_rgba(rgba, 0xFFFFFFFF);
    SDL_Rect src = { sx, sy, sw, sh };
    SDL_Rect dst = { x, y, w, h };
    SDL_Image* img = sdl_img(v);
    if (img == NULL) {
        return;
    }
    if (SDL_SCR != NULL) {
        sdl_blit(v, NULL, NULL, -1);    // converts it, if it is not raw
        SDL_SetSurfaceBlendMode(img->sfc, mode);
        SDL_SetSurfaceColorMod(img->sfc, c.r, c.g, c.b);
        SDL_SetSurfaceAlphaMod(img->sfc, c.a);
        if (dst.w==sw && dst.h==sh) {
            SDL_BlitSurface(img->sfc, &src, SDL_SCR, &dst);
        } else {
            SDL_BlitScaled(img->sfc, &src, SDL_SCR, &dst);
        }
        SDL_SetSurfaceBlendMode(img->sfc, SDL_BLENDMODE_BLEND);
        SDL_SetSurfaceColorMod(img->sfc, 255, 255, 255);
        SDL_SetSurfaceAlphaMod(img->sfc, 255);
        return;
    }
    SDL_Texture* tex = sdl_img_tex(img);
    if (tex == NULL) {
        return;
    }
    SDL_BlendMode old;
    SDL_GetTextureBlendMode(tex, &old);
    SDL_SetTextureBlendMode(tex, mode);
    SDL_SetTextureColorMod(tex, c.r, c.g, c.b);
    SDL_SetTextureAlphaMod(tex, c.a);
    SDL_RenderCopyEx(SDL_REN, tex, &src, &dst, angle, NULL,
        (SDL_RendererFlip)(((flip&1) ? SDL_FLIP_HORIZONTAL : 0) | ((flip&2) ? SDL_FLIP_VERTICAL : 0)));
    SDL_SetTextureBlendMode(tex, old);
    SDL_SetTextureColorMod(tex, 255, 255, 255);
    SDL_SetTextureAlphaMod(tex, 255);
}

// Fills a rectangle of the screen surface, blending its color.
static void sdl_scr_fill (SDL_Color c, int x, int y, int w, int h) {
    SDL_Rect r = { x, y, w, h };
    if (c.a == 255) {
        SDL_FillRect(SDL_SCR, &r, SDL_MapRGBA(SDL_SCR->format, c.r, c.g, c.b, 255));
        return;
    }
    if (w<=0 || h<=0) {
        return;
    }
    SDL_Surface* sfc = SDL_CreateRGBSurfaceWithFormat(0, w, h, 32, SDL_PIXELFORMAT_ARGB8888);
    SDL_FillRect(sfc, NULL, SDL_MapRGBA(sfc->format, c.r, c.g, c.b, c.a));
    SDL_SetSurfaceBlendMode(sfc, SDL_BLENDMODE_BLEND);
    SDL_BlitSurface(sfc, NULL, SDL_SCR, &r);
    SDL_FreeSurface(sfc);
}

// Fills (`fill`) or outlines a rectangle, with a color.
static void sdl_rect (AVal rgba, int x, int y, int w, int h, int fill) {
    SDL_Color c = sdl_rgba(rgba, 0xFFFFFFFF);
    if (SDL_SCR != NULL) {
        if (fill) {
            sdl_scr_fill(c, x, y, w, h);
        } else if (w>0 && h>0) {
            sdl_scr_fill(c, x, y, w, 1);
            if (h > 1) {
                sdl_scr_fill(c, x, y+h-1, w, 1);
            }
            if (h > 2) {
                sdl_scr_fill(c, x, y+1, 1, h-2);
                if (w > 1) {
                    sdl_scr_fill(c, x+w-1, y+1, 1, h-2);
                }
            }
        }
        return;
    }
    if (SDL_REN == NULL) {
        return;
    }
    SDL_Rect r = { x, y, w, h };
    SDL_SetRenderDrawBlendMode(SDL_REN, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(SDL_REN, c.r, c.g, c.b, c.a);
    if (fill) {
        SDL_RenderFillRect(SDL_REN, &r);
    } else {
        SDL_RenderDrawRect(SDL_REN, &r);
    }
}

static void sdl_line (AVal rgba, int x1, int y1, int x2, int y2) {
    SDL_Color c = sdl_rgba(rgba, 0xFFFFFFFF);
    if (SDL_SCR != NULL) {
        // Bresenham, a pixel at a time
        int dx = abs(x2-x1), sx = (x1<x2) ? 1 : -1;
        int dy = -abs(y2-y1), sy = (y1<y2) ? 1 : -1;
        int err = dx + dy;
        while (1) {
            sdl_scr_fill(c, x1, y1, 1, 1);
            if (x1==x2 && y1==y2) {
                break;
            }
            int e2 = 2 * err;
            if (e2 >= dy) {
                err += dy;
                x1 += sx;
            }
            if (e2 <= dx) {
                err += dx;
                y1 += sy;
            }
        }
        return;
    }
    if (SDL_REN == NULL) {
        return;
    }
    SDL_SetRenderDrawBlendMode(SDL_REN, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(SDL_REN, c.r, c.g, c.b, c.a);
    SDL_RenderDrawLine(SDL_REN, x1, y1, x2, y2);
}

// The size of a text in a font, or 0, 0.
static int sdl_text_dim (AVal fnt, AVal txt, int width) {
    int w=0, h=0;
    if (a_nat_is(fnt,SDL_KIND_FNT) && txt.type==A_STR) {
        TTF_SizeUTF8(a_nat_ptr(fnt), A_STR_OF(txt)->s, &w, &h);
    }
    return width ? w : h;
}

// Writes a text with a color, at `x` (aligned: 0 left, 1 center, 2
// right) and `y` (its top).
static void sdl_text (AVal fnt, AVal txt, int x, int y, AVal rgba, int align) {
    if (!a_nat_is(fnt,SDL_KIND_FNT) || txt.type!=A_STR || SDL_REN==NULL) {
        return;
    }
    SDL_Color c = sdl_rgba(rgba, 0xFFFFFFFF);
    SDL_Surface* sfc = TTF_RenderUTF8_Blended(a_nat_ptr(fnt), A_STR_OF(txt)->s, c);
    if (sfc == NULL) {
        return;
    }
    SDL_Rect r = { x - (align*sfc->w)/2, y, sfc->w, sfc->h };
    if (SDL_SCR != NULL) {
        SDL_BlitSurface(sfc, NULL, SDL_SCR, &r);
    } else {
        SDL_Texture* tex = SDL_CreateTextureFromSurface(SDL_REN, sfc);
        SDL_RenderCopy(SDL_REN, tex, NULL, &r);
        SDL_DestroyTexture(tex);
    }
    SDL_FreeSurface(sfc);
}

// The audio device, opened at the first use, unless SDL_ATM_MUTE or
// under --test: whether it is open.
static int sdl_audio (void) {
    if (!SDL_SND_TRIED) {
        SDL_SND_TRIED = 1;
        if (!SDL_TEST && getenv("SDL_ATM_MUTE")==NULL
            && SDL_InitSubSystem(SDL_INIT_AUDIO)==0
            && Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 1024)==0)
        {
            SDL_SND = 1;
            Mix_AllocateChannels(64);
        }
    }
    return SDL_SND;
}

// A sound from a file, or nil. With no audio device (SDL_ATM_MUTE),
// a sound has no chunk, and plays nothing, if its file exists.
static AVal sdl_sound (AVal path) {
    if (path.type != A_STR) {
        return a_nil();
    }
    Mix_Chunk* chk = NULL;
    if (sdl_audio()) {
        chk = Mix_LoadWAV(A_STR_OF(path)->s);
        if (chk == NULL) {
            return a_nil();
        }
    } else {
        SDL_RWops* f = SDL_RWFromFile(A_STR_OF(path)->s, "rb");
        if (f == NULL) {
            return a_nil();
        }
        SDL_RWclose(f);
    }
    SDL_Sound* snd = malloc(sizeof(SDL_Sound));
    snd->chk = chk;
    return a_nat(snd, sdl_snd_fin, SDL_KIND_SND);
}

// Plays a sound once, with a volume (0 to 1) times the volume of the
// sounds. Returns its channel, or -1.
static int sdl_play (AVal v, double vol) {
    SDL_Sound* snd = a_nat_is(v,SDL_KIND_SND) ? a_nat_ptr(v) : NULL;
    if (snd==NULL || snd->chk==NULL) {
        return -1;
    }
    int ch = Mix_PlayChannel(-1, snd->chk, 0);
    if (ch >= 0) {
        Mix_Volume(ch, (int)(vol * SDL_SND_VOL * MIX_MAX_VOLUME));
    }
    return ch;
}

// Stops the music, at once (`fade` is 0) or fading out in `fade` ms.
static void sdl_music_stop (int fade) {
    if (SDL_MUS == NULL) {
        return;
    }
    if (fade > 0) {
        Mix_FadeOutMusic(fade);     // freed by the next music, or at the end
    } else {
        Mix_HaltMusic();
        Mix_FreeMusic(SDL_MUS);
        SDL_MUS = NULL;
    }
    free(SDL_MUS_PATH);
    SDL_MUS_PATH = NULL;
}

// Plays a music, `loops` times (-1 forever), in place of the current
// one. The same music that already plays goes on. Returns whether the
// file was loaded (always true with no audio device).
static int sdl_music (AVal path, int loops, double from, double to) {
    if (path.type != A_STR) {
        return 0;
    }
    if (!sdl_audio()) {
        return 1;
    }
    const char* p = A_STR_OF(path)->s;
    if (SDL_MUS_PATH!=NULL && !strcmp(SDL_MUS_PATH,p) && Mix_PlayingMusic()) {
        return 1;
    }
    SDL_MUS_FROM = from;
    SDL_MUS_TO   = to;
    if (SDL_MUS != NULL) {
        Mix_HaltMusic();
        Mix_FreeMusic(SDL_MUS);
        SDL_MUS = NULL;
    }
    free(SDL_MUS_PATH);
    SDL_MUS_PATH = NULL;
    SDL_MUS = Mix_LoadMUS(p);
    if (SDL_MUS == NULL) {
        return 0;
    }
    SDL_MUS_PATH = strdup(p);
    Mix_PlayMusic(SDL_MUS, (to > 0) ? -1 : loops);
    return 1;
}

// The loop of the music, once per frame: past `to`, back to `from`.
static void sdl_music_loop (void) {
    if (SDL_MUS!=NULL && SDL_MUS_TO>0 && SDL_MUS_PATH!=NULL) {
        double pos = Mix_GetMusicPosition(SDL_MUS);
        if (pos >= SDL_MUS_TO) {
            Mix_SetMusicPosition(SDL_MUS_FROM + (pos - SDL_MUS_TO));
        }
    }
}

// The position of the music, in seconds, or -1.
static double sdl_music_pos (void) {
    return (SDL_MUS!=NULL && SDL_MUS_PATH!=NULL) ? Mix_GetMusicPosition(SDL_MUS) : -1;
}

// The volumes of the sounds and of the music, from 0 to 1.
static void sdl_volume (double snd, double mus) {
    SDL_SND_VOL = snd;
    if (sdl_audio()) {
        Mix_Volume(-1, (int)(snd * MIX_MAX_VOLUME));
        Mix_VolumeMusic((int)(mus * MIX_MAX_VOLUME));
    }
}

///////////////////////////////////////////////////////////////////////////////
// DRIVER
///////////////////////////////////////////////////////////////////////////////

// The fields of an event: up to two strings and three numbers. A field
// with a NULL name is not set.
typedef struct {
    const char* sk[2];
    const char* sv[2];
    const char* nk[3];
    int64_t     nv[3];
} SDL_Fields;

// Emits the tag alone (`f` is NULL), or a table with the tag and the
// fields.
static AStatus sdl_emit_f (const char* tag, const SDL_Fields* f) {
    AVal t = a_strz(tag);
    if (f == NULL) {
        AStatus st = atm_emit(t);
        a_dec(t);
        return st;
    }
    AVal evt = a_tab();
    a_tag(evt, t);
    for (int i=0; i<2; i++) {
        if (f->sk[i] != NULL) {
            AVal k = a_strz(f->sk[i]);
            AVal v = a_strz(f->sv[i]);
            a_setindex(evt, k, v);
            a_dec(k);
            a_dec(v);
        }
    }
    for (int i=0; i<3; i++) {
        if (f->nk[i] != NULL) {
            AVal k = a_strz(f->nk[i]);
            a_setindex(evt, k, a_int(f->nv[i]));
            a_dec(k);
        }
    }
    AStatus st = atm_emit(evt);
    a_dec(evt);
    a_dec(t);
    return st;
}

static AStatus sdl_emit (const char* tag) {
    return sdl_emit_f(tag, NULL);
}

// A key, by its keycode and its scancode.
static AStatus sdl_emit_key (const char* tag, SDL_Keycode key, SDL_Scancode code) {
    if (code>SDL_SCANCODE_UNKNOWN && code<SDL_NUM_SCANCODES) {
        SDL_KEYS[code] = !strcmp(tag, SDL_EVT_KEY_DN);
    }
    SDL_Fields f = {
        { SDL_FLD_KEY, SDL_FLD_CODE },
        { SDL_GetKeyName(key), SDL_GetScancodeName(code) },
        { NULL, NULL, NULL }, { 0, 0, 0 }
    };
    return sdl_emit_f(tag, &f);
}

// A key of a script, by its name: the scancode is that of the key.
static AStatus sdl_emit_key_name (const char* tag, const char* name) {
    SDL_Keycode key = SDL_GetKeyFromName(name);
    if (key == SDLK_UNKNOWN) {
        SDL_Fields f = {
            { SDL_FLD_KEY, NULL }, { name, NULL },
            { NULL, NULL, NULL }, { 0, 0, 0 }
        };
        return sdl_emit_f(tag, &f);
    }
    return sdl_emit_key(tag, key, SDL_GetScancodeFromKey(key));
}

// The name of a button of the mouse ("left", "middle", "right"), or
// NULL for another one, which stays its number.
static const char* sdl_but_name (int but) {
    switch (but) {
        case SDL_BUTTON_LEFT:   return "left";
        case SDL_BUTTON_MIDDLE: return "middle";
        case SDL_BUTTON_RIGHT:  return "right";
        default:                return NULL;
    }
}

// The number of a button of a script: its name or its number.
static int sdl_but_num (const char* s) {
    if (!strcmp(s,"left"))   { return SDL_BUTTON_LEFT;   }
    if (!strcmp(s,"middle")) { return SDL_BUTTON_MIDDLE; }
    if (!strcmp(s,"right"))  { return SDL_BUTTON_RIGHT;  }
    return atoi(s);
}

// A motion (`but` is 0) or a button of the mouse, at a position. The
// button is a tag (:left, :middle, :right), or a number for another.
static AStatus sdl_emit_mouse (const char* tag, int x, int y, int but) {
    SDL_MX = x;
    SDL_MY = y;
    const char* name = sdl_but_name(but);
    SDL_Fields f = {
        { (but!=0 && name!=NULL) ? SDL_FLD_BUTTON : NULL, NULL }, { name, NULL },
        { SDL_FLD_X, SDL_FLD_Y, (but!=0 && name==NULL) ? SDL_FLD_BUTTON : NULL },
        { x, y, but }
    };
    return sdl_emit_f(tag, &f);
}

// The frame: its number and its time.
static AStatus sdl_emit_frame (int n, int64_t us) {
    SDL_Fields f = {
        { NULL, NULL }, { NULL, NULL },
        { SDL_FLD_N, SDL_FLD_US, NULL }, { n, us, 0 }
    };
    return sdl_emit_f(SDL_EVT_FRAME, &f);
}

// The entries of a variable of the test mode, separated by commas or
// new lines: its value, or the contents of the file `x` if its value is
// `@x`. Read once. NULL if not set.
static const char* sdl_script_src (const char* var) {
    static struct { const char* var; char* src; } CACHE[8];
    static int N = 0;
    for (int i=0; i<N; i++) {
        if (!strcmp(CACHE[i].var, var)) {
            return CACHE[i].src;
        }
    }
    const char* v = getenv(var);
    char* src = NULL;
    if (v != NULL && v[0] == '@') {
        FILE* f = fopen(v+1, "rb");
        if (f == NULL) {
            fprintf(stderr, "sdl : %s : cannot open %s\n", var, v+1);
            exit(1);
        }
        fseek(f, 0, SEEK_END);
        long n = ftell(f);
        fseek(f, 0, SEEK_SET);
        src = malloc(n + 1);
        src[fread(src, 1, n, f)] = '\0';
        fclose(f);
    } else if (v != NULL) {
        src = strdup(v);
    }
    if (N < 8) {
        CACHE[N].var = var;
        CACHE[N].src = src;
        N++;
    }
    return src;
}

// Saves the screen as a PNG: the screen surface (at the logical size),
// or what the renderer drew (at the size of the window).
static void sdl_shot (const char* path) {
    if (SDL_REN == NULL) {
        return;
    }
    SDL_Surface* sfc;
    if (SDL_SCR != NULL) {
        sfc = SDL_ConvertSurfaceFormat(SDL_SCR, SDL_PIXELFORMAT_RGBA32, 0);
    } else {
        int w, h;
        SDL_GetRendererOutputSize(SDL_REN, &w, &h);
        sfc = SDL_CreateRGBSurfaceWithFormat(0, w, h, 32, SDL_PIXELFORMAT_RGBA32);
        SDL_RenderReadPixels(SDL_REN, NULL, SDL_PIXELFORMAT_RGBA32,
            sfc->pixels, sfc->pitch);
    }
    IMG_SavePNG(sfc, path);
    SDL_FreeSurface(sfc);
}

// Whether a variable of the test mode has an entry for a frame.
static int sdl_script_has (const char* var, int frame) {
    const char* s = sdl_script_src(var);
    while (s!=NULL && *s!='\0') {
        if (atoi(s) == frame) {
            return 1;
        }
        s += strcspn(s, ",\n");
        s += (*s==',' || *s=='\n');
    }
    return 0;
}

// Test script: the entries `frame:...` of a variable that are due.
static AStatus sdl_script (const char* var, int frame) {
    AStatus st = A_OK;
    const char* s = sdl_script_src(var);
    while (s!=NULL && *s!='\0' && st==A_OK) {
        char item[256];
        size_t n = strcspn(s, ",\n");
        snprintf(item, sizeof(item), "%.*s", (int)n, s);
        s += n + (s[n]==',' || s[n]=='\n');
        char* arg = strchr(item, ':');
        if (arg==NULL || atoi(item)!=frame) {
            continue;
        }
        arg++;
        if (!strcmp(var, "SDL_ATM_SHOT")) {
            sdl_shot(arg);
        } else if (!strcmp(var, "SDL_ATM_MOUSE")) {
            int x=0, y=0, but=SDL_BUTTON_LEFT;
            char b[16] = "";
            if (sscanf(arg, "mv:%d:%d", &x, &y) == 2) {
                st = sdl_emit_mouse(SDL_EVT_MOTION, x, y, 0);
            } else if (sscanf(arg, "dn:%d:%d:%15s", &x, &y, b) >= 2
                    || sscanf(arg, "up:%d:%d:%15s", &x, &y, b) >= 2) {
                if (b[0] != '\0') {
                    but = sdl_but_num(b);
                }
                // as a real mouse, it moves to where the button changes
                if (x!=SDL_MX || y!=SDL_MY) {
                    st = sdl_emit_mouse(SDL_EVT_MOTION, x, y, 0);
                }
                if (st == A_OK) {
                    st = sdl_emit_mouse((arg[0]=='d') ? SDL_EVT_BUT_DN : SDL_EVT_BUT_UP, x, y, but);
                }
            }
        } else if (!strncmp(arg, "dn:", 3)) {
            st = sdl_emit_key_name(SDL_EVT_KEY_DN, arg+3);
        } else if (!strncmp(arg, "up:", 3)) {
            st = sdl_emit_key_name(SDL_EVT_KEY_UP, arg+3);
        }
    }
    return st;
}

int main (int argc, char** argv) {
    // the video and the audio are opened when used: the window by
    // sdl.window, the audio by the first sound (sdl_audio)
    SDL_Init(SDL_INIT_EVENTS);
    TTF_Init();

    // test mode: a fixed number of frames with a fixed duration
    int frames = -1;
    SDL_TESTING = (getenv("SDL_ATM_FRAMES") != NULL);
    int fixed  = 0;
    if (getenv("SDL_ATM_FRAMES") != NULL) {
        sscanf(getenv("SDL_ATM_FRAMES"), "%d:%d", &frames, &fixed);
    }

    atm_init(argc, argv);
    AStatus st = atm_main();

    Uint64 freq = SDL_GetPerformanceFrequency();
    Uint64 prv  = SDL_GetPerformanceCounter();
    int quit = 0;
    for (int frame=1; st==A_OK && !quit && atm_alive(); frame++) {
        SDL_FRAME = frame;
        SDL_Event e;
        while (st==A_OK && SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                st = sdl_emit(SDL_EVT_QUIT);
                quit = 1;
            } else if (e.type==SDL_KEYDOWN && !e.key.repeat) {
                st = sdl_emit_key(SDL_EVT_KEY_DN, e.key.keysym.sym, e.key.keysym.scancode);
            } else if (e.type == SDL_KEYUP) {
                st = sdl_emit_key(SDL_EVT_KEY_UP, e.key.keysym.sym, e.key.keysym.scancode);
            } else if (e.type == SDL_MOUSEMOTION) {
                st = sdl_emit_mouse(SDL_EVT_MOTION, e.motion.x, e.motion.y, 0);
            } else if (e.type == SDL_MOUSEBUTTONDOWN) {
                st = sdl_emit_mouse(SDL_EVT_BUT_DN, e.button.x, e.button.y, e.button.button);
            } else if (e.type == SDL_MOUSEBUTTONUP) {
                st = sdl_emit_mouse(SDL_EVT_BUT_UP, e.button.x, e.button.y, e.button.button);
            }
        }
        if (st == A_OK) {
            st = sdl_script("SDL_ATM_KEYS", frame);
        }
        if (st == A_OK) {
            st = sdl_script("SDL_ATM_MOUSE", frame);
        }

        // time
        // The test mode, or a program with fixed frames, has frames of
        // exactly 1/SDL_FPS s: the n-th frame ends at n*1000000/SDL_FPS
        // us, so that SDL_FPS frames are exactly 1 s.
        Uint64 now = SDL_GetPerformanceCounter();
        int64_t us;
        if (fixed) {
            us = (int64_t)fixed * 1000;
        } else if (frames>0 || SDL_FIXED) {
            int fps = (SDL_FPS > 0) ? SDL_FPS : 60;
            us = ((int64_t)frame*1000000)/fps - ((int64_t)(frame-1)*1000000)/fps;
        } else {
            us = (int64_t)((now-prv)*1000000/freq);
        }
        prv = now;
        // logic
        if (st == A_OK) {
            st = sdl_emit_frame(frame, us);
        }

        if (st==A_OK && us>0) {
            // the clock of Atmos goes `SDL_CLOCK` times as fast, in the
            // unit of time of the build (A_CLOCK_US microseconds), and
            // carries what is less than a unit to the next frame
            static double acc = 0;
            acc += us * SDL_CLOCK;
            int64_t n = (int64_t)(acc / A_CLOCK_US);
            acc -= (double)n * A_CLOCK_US;
            if (n > 0) {
                st = atm_emit(a_int((AInt)n));
            }
        }

        // screen
        if (st==A_OK && SDL_REN!=NULL) {
            if (SDL_CLEAR) {
                SDL_SetRenderDrawColor(SDL_REN, 0, 0, 0, 255);
                SDL_RenderClear(SDL_REN);
                if (SDL_SCR != NULL) {
                    SDL_FillRect(SDL_SCR, NULL, SDL_MapRGBA(SDL_SCR->format, 0, 0, 0, 255));
                }
            }
            if (SDL_PASSES[0] == NULL) {
                st = sdl_emit(SDL_EVT_DRAW);
            }
            for (int i=0; st==A_OK && SDL_PASSES[i]!=NULL; i++) {
                st = sdl_emit(SDL_PASSES[i]);
            }
            int shot = sdl_script_has("SDL_ATM_SHOT", frame);
            if (st==A_OK && SDL_FLUSH!=NULL) {
                SDL_FLUSH(!SDL_TESTING || shot || getenv("SDL_ATM_RENDER")!=NULL);
            }
            if (shot) {
                sdl_script("SDL_ATM_SHOT", frame);
            }
            if (SDL_SCR != NULL) {
                SDL_UpdateTexture(SDL_SCR_TEX, NULL, SDL_SCR->pixels, SDL_SCR->pitch);
                SDL_RenderCopy(SDL_REN, SDL_SCR_TEX, NULL, NULL);
            }
            SDL_RenderPresent(SDL_REN);
        }

        sdl_music_loop();

        // the cap: the rest of the frame, but not in the test mode
        if (frames>0 && frame>=frames) {
            quit = 1;
        } else if (frames<=0 && SDL_FPS>0) {
            Uint64 per   = freq / SDL_FPS;
            Uint64 spent = SDL_GetPerformanceCounter() - now;
            if (spent < per) {
                SDL_Delay((Uint32)((per-spent)*1000/freq));
            }
        }
    }

    if (st == A_OK) {
        st = atm_stop();
    }
    fflush(stdout);
    if (st == A_ESCAPE) {
        st = a_escape_err();
    }
    if (st != A_OK) {
        a_error_dump();
    }
    atm_quit();
    if (SDL_MUS != NULL) {
        Mix_HaltMusic();
        Mix_FreeMusic(SDL_MUS);
    }
    if (SDL_SCR != NULL) {
        SDL_FreeSurface(SDL_SCR);
        SDL_DestroyTexture(SDL_SCR_TEX);
    }
    for (int i=0; SDL_PASSES[i]!=NULL; i++) {
        free(SDL_PASSES[i]);
    }
    free(SDL_MUS_PATH);
    if (SDL_SND) {
        Mix_CloseAudio();
    }
    TTF_Quit();
    SDL_Quit();
    return (st == A_OK) ? 0 : 1;
}


const char* atm_files[] = {
    "test-pause.atm",
    "/home/user/env-sdl/env.atm",
    "main.atm",
    "ts.atm",
    "battle.atm",
};

AVal atm_G_main_PP;
AVal atm_G_main_rect_vs_rect;
AVal atm_G_main_write;
AVal atm_G_main_sdl;
AVal atm_G_main_W;
AVal atm_G_main_H;
AVal atm_G_main_FNT;
AVal atm_G_main_SND;
AVal atm_G_main_SEED;
AVal atm_G_main_points;
extern AVal atm_G_battle_atm_Battle;
extern const AProto atm_M_ts_atm;
extern const AProto atm_M_battle_atm;

static AVal atm_K[61];

void atm_U_main_init (void) {
    atm_K[0] = a_str("window", 6);
    atm_K[1] = a_str("image", 5);
    atm_K[2] = a_str("size", 4);
    atm_K[3] = a_str("draw", 4);
    atm_K[4] = a_str("part", 4);
    atm_K[5] = a_str("scale", 5);
    atm_K[6] = a_str("draw_ex", 7);
    atm_K[7] = a_str("h", 1);
    atm_K[8] = a_str("v", 1);
    atm_K[9] = a_str("hv", 2);
    atm_K[10] = a_str("add", 3);
    atm_K[11] = a_str("mod", 3);
    atm_K[12] = a_str("none", 4);
    atm_K[13] = a_str("fill", 4);
    atm_K[14] = a_str("rect", 4);
    atm_K[15] = a_str("line", 4);
    atm_K[16] = a_str("font", 4);
    atm_K[17] = a_str("text", 4);
    atm_K[18] = a_str("center", 6);
    atm_K[19] = a_str("right", 5);
    atm_K[20] = a_str("text_size", 9);
    atm_K[21] = a_str("sound", 5);
    atm_K[22] = a_str("play", 4);
    atm_K[23] = a_str("music", 5);
    atm_K[24] = a_str("music_pos", 9);
    atm_K[25] = a_str("music_stop", 10);
    atm_K[26] = a_str("volume", 6);
    atm_K[27] = a_str("display", 7);
    atm_K[28] = a_str("key", 3);
    atm_K[29] = a_str("clock", 5);
    atm_K[30] = a_str("frame", 5);
    atm_K[31] = a_str("testing", 7);
    atm_K[32] = a_str("test", 4);
    atm_K[33] = a_str("mouse", 5);
    atm_K[34] = a_str("clear", 5);
    atm_K[35] = a_str("shot", 4);
    atm_K[36] = a_str("title", 5);
    atm_K[37] = a_str("The Battle of Ships", 19);
    atm_K[38] = a_str("width", 5);
    atm_K[39] = a_str("height", 6);
    atm_K[40] = a_str("x", 1);
    atm_K[41] = a_str("y", 1);
    atm_K[42] = a_str("w", 1);
    atm_K[43] = a_str("tiny.ttf", 8);
    atm_K[44] = a_str("explosion", 9);
    atm_K[45] = a_str("snds/explosion.wav", 18);
    atm_K[46] = a_str("meteor", 6);
    atm_K[47] = a_str("snds/meteor.wav", 15);
    atm_K[48] = a_str("snds/shot.wav", 13);
    atm_K[49] = a_str("start", 5);
    atm_K[50] = a_str("snds/start.wav", 14);
    atm_K[51] = a_str("randomseed", 10);
    atm_K[52] = a_str("time", 4);
    atm_K[53] = a_str("imgs/bg.png", 11);
    atm_K[54] = a_str("L", 1);
    atm_K[55] = a_str("R", 1);
    atm_K[56] = a_str("Return", 6);
    atm_K[57] = a_str("key.dn", 6);
    atm_K[58] = a_str("= PRESS ENTER TO START =", 24);
    atm_K[59] = a_str("P", 1);
    atm_K[60] = a_str("imgs/pause.png", 14);
}

static AStatus atm_F1 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F2 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F3 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F4 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F5 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F6 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F7 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F8 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F9 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F10 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F11 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F12 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F13 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F14 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F15 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F16 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F17 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F18 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F19 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F20 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F21 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F22 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F23 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F24 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F25 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F26 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F27 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F28 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F29 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F30 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F31 (AFunc* self, int argc, AVal* argv);
static AStatus atm_F32 (AFunc* self, int argc, AVal* argv);
static AStatus atm_T0_1 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T0_2 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T0_3 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T0_5 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T0_6 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T0_4 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T0_8 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T0_7 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T0 (ATask* t, ATrail* tr, AKind k);

// line 1208
static AStatus atm_F1 (AFunc* self, int argc, AVal* argv) {
    AVal L[1];
    a_nils(L, 1);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    a_lin = 1049784;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    {
        a_depth = D + 0;
#line 1209 "/home/user/env-sdl/env.atm"
        a_lin = 1049785;
#line 1209 "/home/user/env-sdl/env.atm"
sdl_window(L[0]);
;
        if (st != A_OK) goto CL_1;
        n0 = 0;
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

// line 1216
static AStatus atm_F2 (AFunc* self, int argc, AVal* argv) {
    AVal L[3];
    a_nils(L, 3);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    a_lin = 1049792;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    if (argc > 1) a_cpy(&L[1], argv[1]);
    a_name(L[1], D);
    {
        a_depth = D + 0;
#line 1217 "/home/user/env-sdl/env.atm"
        a_lin = 1049793;
#line 1217 "/home/user/env-sdl/env.atm"
a_set(&L[2], (( sdl_image(L[0], a_truthy(L[1])))));
        if (st != A_OK) goto CL_1;
        a_pushm(&L[2]);
        n0 = 1;
CL_1: A_UNUSED;
        a_depth = D + 0;
        a_clrs(&L[2], 1);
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
    a_clrs(L, 3);
    if (st == A_RETURN) {
        st = A_OK;
        a_pay_push();
    }
    return st;
}

// line 1221
static AStatus atm_F3 (AFunc* self, int argc, AVal* argv) {
    AVal L[5];
    a_nils(L, 5);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    int n1 A_UNUSED = 0;
    a_lin = 1049797;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    {
        a_depth = D + 0;
#line 1222 "/home/user/env-sdl/env.atm"
        a_lin = 1049798;
#line 1222 "/home/user/env-sdl/env.atm"
a_set(&L[2], a_number(( sdl_img_dim(L[0], 1))));
        if (st != A_OK) goto CL_1;
        a_mov(&L[1], &L[2]);
#line 1222 "/home/user/env-sdl/env.atm"
a_set(&L[4], a_number(( sdl_img_dim(L[0], 0))));
        if (st != A_OK) goto CL_1;
        a_mov(&L[3], &L[4]);
        a_pushm(&L[1]);
        a_pushm(&L[3]);
        n1 = 2;
        a_pay_pull(n1);
        st = A_RETURN;
        goto CL_1;
        n0 = 0;
CL_1: A_UNUSED;
        a_depth = D + 0;
        a_clrs(&L[1], 4);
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
    a_clrs(L, 5);
    if (st == A_RETURN) {
        st = A_OK;
        a_pay_push();
    }
    return st;
}

// line 1226
static AStatus atm_F4 (AFunc* self, int argc, AVal* argv) {
    AVal L[3];
    a_nils(L, 3);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    a_lin = 1049802;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    if (argc > 1) a_cpy(&L[1], argv[1]);
    a_name(L[1], D);
    if (argc > 2) a_cpy(&L[2], argv[2]);
    a_name(L[2], D);
    {
        a_depth = D + 0;
#line 1227 "/home/user/env-sdl/env.atm"
        a_lin = 1049803;
#line 1227 "/home/user/env-sdl/env.atm"
sdl_draw(L[0], sdl_int(L[1],0), sdl_int(L[2],0));
;
        if (st != A_OK) goto CL_1;
        n0 = 0;
CL_1: A_UNUSED;
        a_depth = D + 0;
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
    a_clrs(L, 3);
    if (st == A_RETURN) {
        st = A_OK;
        a_pay_push();
    }
    return st;
}

// line 1232
static AStatus atm_F5 (AFunc* self, int argc, AVal* argv) {
    AVal L[8];
    a_nils(L, 8);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    a_lin = 1049808;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    if (argc > 1) a_cpy(&L[1], argv[1]);
    a_name(L[1], D);
    if (argc > 2) a_cpy(&L[2], argv[2]);
    a_name(L[2], D);
    if (argc > 3) a_cpy(&L[3], argv[3]);
    a_name(L[3], D);
    if (argc > 4) a_cpy(&L[4], argv[4]);
    a_name(L[4], D);
    if (argc > 5) a_cpy(&L[5], argv[5]);
    a_name(L[5], D);
    if (argc > 6) a_cpy(&L[6], argv[6]);
    a_name(L[6], D);
    if (argc > 7) a_cpy(&L[7], argv[7]);
    a_name(L[7], D);
    {
        a_depth = D + 0;
#line 1233 "/home/user/env-sdl/env.atm"
        a_lin = 1049809;
#line 1233 "/home/user/env-sdl/env.atm"
sdl_part(L[0], sdl_int(L[1],0), sdl_int(L[2],0), sdl_int(L[3],0), sdl_int(L[4],0), sdl_int(L[5],0), sdl_int(L[6],0), sdl_int(L[3],0), sdl_int(L[4],0), sdl_int(L[7],255));
;
        if (st != A_OK) goto CL_1;
        n0 = 0;
CL_1: A_UNUSED;
        a_depth = D + 0;
        a_unname(&L[0], 8, D);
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

// line 1238
static AStatus atm_F6 (AFunc* self, int argc, AVal* argv) {
    AVal L[10];
    a_nils(L, 10);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    a_lin = 1049814;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    if (argc > 1) a_cpy(&L[1], argv[1]);
    a_name(L[1], D);
    if (argc > 2) a_cpy(&L[2], argv[2]);
    a_name(L[2], D);
    if (argc > 3) a_cpy(&L[3], argv[3]);
    a_name(L[3], D);
    if (argc > 4) a_cpy(&L[4], argv[4]);
    a_name(L[4], D);
    if (argc > 5) a_cpy(&L[5], argv[5]);
    a_name(L[5], D);
    if (argc > 6) a_cpy(&L[6], argv[6]);
    a_name(L[6], D);
    if (argc > 7) a_cpy(&L[7], argv[7]);
    a_name(L[7], D);
    if (argc > 8) a_cpy(&L[8], argv[8]);
    a_name(L[8], D);
    if (argc > 9) a_cpy(&L[9], argv[9]);
    a_name(L[9], D);
    {
        a_depth = D + 0;
#line 1239 "/home/user/env-sdl/env.atm"
        a_lin = 1049815;
#line 1239 "/home/user/env-sdl/env.atm"
sdl_part(L[0], sdl_int(L[1],0), sdl_int(L[2],0), sdl_int(L[3],0), sdl_int(L[4],0), sdl_int(L[5],0), sdl_int(L[6],0), sdl_int(L[7],0), sdl_int(L[8],0), sdl_int(L[9],255));
;
        if (st != A_OK) goto CL_1;
        n0 = 0;
CL_1: A_UNUSED;
        a_depth = D + 0;
        a_unname(&L[0], 10, D);
        a_depth = D + -1;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    goto CL_0;
CL_0:
    a_clrs(L, 10);
    if (st == A_RETURN) {
        st = A_OK;
        a_pay_push();
    }
    return st;
}

// line 1248
static AStatus atm_F7 (AFunc* self, int argc, AVal* argv) {
    AVal L[25];
    a_nils(L, 25);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    a_lin = 1049824;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    if (argc > 1) a_cpy(&L[1], argv[1]);
    a_name(L[1], D);
    if (argc > 2) a_cpy(&L[2], argv[2]);
    a_name(L[2], D);
    if (argc > 3) a_cpy(&L[3], argv[3]);
    a_name(L[3], D);
    if (argc > 4) a_cpy(&L[4], argv[4]);
    a_name(L[4], D);
    if (argc > 5) a_cpy(&L[5], argv[5]);
    a_name(L[5], D);
    if (argc > 6) a_cpy(&L[6], argv[6]);
    a_name(L[6], D);
    if (argc > 7) a_cpy(&L[7], argv[7]);
    a_name(L[7], D);
    if (argc > 8) a_cpy(&L[8], argv[8]);
    a_name(L[8], D);
    if (argc > 9) a_cpy(&L[9], argv[9]);
    a_name(L[9], D);
    if (argc > 10) a_cpy(&L[10], argv[10]);
    a_name(L[10], D);
    if (argc > 11) a_cpy(&L[11], argv[11]);
    a_name(L[11], D);
    if (argc > 12) a_cpy(&L[12], argv[12]);
    a_name(L[12], D);
    {
        a_depth = D + 0;
#line 1249 "/home/user/env-sdl/env.atm"
        a_lin = 1049825;
        if (a_is(L[10], atm_K[7])) {
            a_cpy(&L[15], (a_truthy(L[10]) ? L[10] : a_bool(1)));
        }
        if (a_truthy(L[15])) {
            a_clr(&L[15]);
            {
                a_depth = D + 1;
#line 1250 "/home/user/env-sdl/env.atm"
                a_lin = 1049826;
                a_cpy(&L[14], a_int((AInt)1ULL));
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
            a_clr(&L[15]);
            if (a_is(L[10], atm_K[8])) {
                a_cpy(&L[16], (a_truthy(L[10]) ? L[10] : a_bool(1)));
            }
            if (a_truthy(L[16])) {
                a_clr(&L[16]);
                {
                    a_depth = D + 1;
#line 1251 "/home/user/env-sdl/env.atm"
                    a_lin = 1049827;
                    a_cpy(&L[14], a_int((AInt)2ULL));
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
                a_clr(&L[16]);
                if (a_is(L[10], atm_K[9])) {
                    a_cpy(&L[17], (a_truthy(L[10]) ? L[10] : a_bool(1)));
                }
                if (a_truthy(L[17])) {
                    a_clr(&L[17]);
                    {
                        a_depth = D + 1;
#line 1252 "/home/user/env-sdl/env.atm"
                        a_lin = 1049828;
                        a_cpy(&L[14], a_int((AInt)3ULL));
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
                    a_clr(&L[17]);
                    a_cpy(&L[18], (a_truthy(L[10]) ? L[10] : a_bool(1)));
                    if (a_truthy(L[18])) {
                        a_clr(&L[18]);
                        {
                            a_depth = D + 1;
#line 1253 "/home/user/env-sdl/env.atm"
                            a_lin = 1049829;
                            a_cpy(&L[14], a_int((AInt)0ULL));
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
                        a_clr(&L[18]);
                        a_clr(&L[14]);
                    }
                }
            }
        }
        a_lin = 1049825;
        a_mov(&L[13], &L[14]);
        a_name(L[13], D + 0);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 1255 "/home/user/env-sdl/env.atm"
        a_lin = 1049831;
        if (a_is(L[12], atm_K[10])) {
            a_cpy(&L[21], (a_truthy(L[12]) ? L[12] : a_bool(1)));
        }
        if (a_truthy(L[21])) {
            a_clr(&L[21]);
            {
                a_depth = D + 1;
#line 1256 "/home/user/env-sdl/env.atm"
                a_lin = 1049832;
                a_cpy(&L[20], a_int((AInt)1ULL));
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
            a_clr(&L[21]);
            if (a_is(L[12], atm_K[11])) {
                a_cpy(&L[22], (a_truthy(L[12]) ? L[12] : a_bool(1)));
            }
            if (a_truthy(L[22])) {
                a_clr(&L[22]);
                {
                    a_depth = D + 1;
#line 1257 "/home/user/env-sdl/env.atm"
                    a_lin = 1049833;
                    a_cpy(&L[20], a_int((AInt)2ULL));
CL_7: A_UNUSED;
                    a_depth = D + 1;
                    a_depth = D + 0;
                    if (a_ndrop) st = a_drop_flush(st);
                    if (st != A_OK) {
                        a_settop(base);
                        goto CL_1;
                    }
                }
            } else {
                a_clr(&L[22]);
                if (a_is(L[12], atm_K[12])) {
                    a_cpy(&L[23], (a_truthy(L[12]) ? L[12] : a_bool(1)));
                }
                if (a_truthy(L[23])) {
                    a_clr(&L[23]);
                    {
                        a_depth = D + 1;
#line 1258 "/home/user/env-sdl/env.atm"
                        a_lin = 1049834;
                        a_cpy(&L[20], a_int((AInt)3ULL));
CL_8: A_UNUSED;
                        a_depth = D + 1;
                        a_depth = D + 0;
                        if (a_ndrop) st = a_drop_flush(st);
                        if (st != A_OK) {
                            a_settop(base);
                            goto CL_1;
                        }
                    }
                } else {
                    a_clr(&L[23]);
                    a_cpy(&L[24], (a_truthy(L[12]) ? L[12] : a_bool(1)));
                    if (a_truthy(L[24])) {
                        a_clr(&L[24]);
                        {
                            a_depth = D + 1;
#line 1259 "/home/user/env-sdl/env.atm"
                            a_lin = 1049835;
                            a_cpy(&L[20], a_int((AInt)0ULL));
CL_9: A_UNUSED;
                            a_depth = D + 1;
                            a_depth = D + 0;
                            if (a_ndrop) st = a_drop_flush(st);
                            if (st != A_OK) {
                                a_settop(base);
                                goto CL_1;
                            }
                        }
                    } else {
                        a_clr(&L[24]);
                        a_clr(&L[20]);
                    }
                }
            }
        }
        a_lin = 1049831;
        a_mov(&L[19], &L[20]);
        a_name(L[19], D + 0);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 1261 "/home/user/env-sdl/env.atm"
        a_lin = 1049837;
#line 1261 "/home/user/env-sdl/env.atm"
sdl_draw_ex(L[0], sdl_int(L[1],0), sdl_int(L[2],0), sdl_int(L[3],0), sdl_int(L[4],0), sdl_int(L[5],0), sdl_int(L[6],0), sdl_int(L[7],0), sdl_int(L[8],0), a_isnum(L[9]) ? a_dbl(L[9]) : 0.0, sdl_int(L[13],0), L[11], sdl_int(L[19],0));
;
        if (st != A_OK) goto CL_1;
        n0 = 0;
CL_1: A_UNUSED;
        a_depth = D + 0;
        a_unname(&L[13], 1, D + 0);
        a_unname(&L[19], 1, D + 0);
        a_clrs(&L[13], 12);
        a_unname(&L[0], 13, D);
        a_depth = D + -1;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    goto CL_0;
CL_0:
    a_clrs(L, 25);
    if (st == A_RETURN) {
        st = A_OK;
        a_pay_push();
    }
    return st;
}

// line 1266
static AStatus atm_F8 (AFunc* self, int argc, AVal* argv) {
    AVal L[5];
    a_nils(L, 5);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    a_lin = 1049842;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    if (argc > 1) a_cpy(&L[1], argv[1]);
    a_name(L[1], D);
    if (argc > 2) a_cpy(&L[2], argv[2]);
    a_name(L[2], D);
    if (argc > 3) a_cpy(&L[3], argv[3]);
    a_name(L[3], D);
    if (argc > 4) a_cpy(&L[4], argv[4]);
    a_name(L[4], D);
    {
        a_depth = D + 0;
#line 1267 "/home/user/env-sdl/env.atm"
        a_lin = 1049843;
#line 1267 "/home/user/env-sdl/env.atm"
sdl_rect(L[0], sdl_int(L[1],0), sdl_int(L[2],0), sdl_int(L[3],0), sdl_int(L[4],0), 1);
;
        if (st != A_OK) goto CL_1;
        n0 = 0;
CL_1: A_UNUSED;
        a_depth = D + 0;
        a_unname(&L[0], 5, D);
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

// line 1271
static AStatus atm_F9 (AFunc* self, int argc, AVal* argv) {
    AVal L[5];
    a_nils(L, 5);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    a_lin = 1049847;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    if (argc > 1) a_cpy(&L[1], argv[1]);
    a_name(L[1], D);
    if (argc > 2) a_cpy(&L[2], argv[2]);
    a_name(L[2], D);
    if (argc > 3) a_cpy(&L[3], argv[3]);
    a_name(L[3], D);
    if (argc > 4) a_cpy(&L[4], argv[4]);
    a_name(L[4], D);
    {
        a_depth = D + 0;
#line 1272 "/home/user/env-sdl/env.atm"
        a_lin = 1049848;
#line 1272 "/home/user/env-sdl/env.atm"
sdl_rect(L[0], sdl_int(L[1],0), sdl_int(L[2],0), sdl_int(L[3],0), sdl_int(L[4],0), 0);
;
        if (st != A_OK) goto CL_1;
        n0 = 0;
CL_1: A_UNUSED;
        a_depth = D + 0;
        a_unname(&L[0], 5, D);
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

// line 1276
static AStatus atm_F10 (AFunc* self, int argc, AVal* argv) {
    AVal L[5];
    a_nils(L, 5);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    a_lin = 1049852;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    if (argc > 1) a_cpy(&L[1], argv[1]);
    a_name(L[1], D);
    if (argc > 2) a_cpy(&L[2], argv[2]);
    a_name(L[2], D);
    if (argc > 3) a_cpy(&L[3], argv[3]);
    a_name(L[3], D);
    if (argc > 4) a_cpy(&L[4], argv[4]);
    a_name(L[4], D);
    {
        a_depth = D + 0;
#line 1277 "/home/user/env-sdl/env.atm"
        a_lin = 1049853;
#line 1277 "/home/user/env-sdl/env.atm"
sdl_line(L[0], sdl_int(L[1],0), sdl_int(L[2],0), sdl_int(L[3],0), sdl_int(L[4],0));
;
        if (st != A_OK) goto CL_1;
        n0 = 0;
CL_1: A_UNUSED;
        a_depth = D + 0;
        a_unname(&L[0], 5, D);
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

// line 1281
static AStatus atm_F11 (AFunc* self, int argc, AVal* argv) {
    AVal L[3];
    a_nils(L, 3);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    a_lin = 1049857;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    if (argc > 1) a_cpy(&L[1], argv[1]);
    a_name(L[1], D);
    {
        a_depth = D + 0;
#line 1282 "/home/user/env-sdl/env.atm"
        a_lin = 1049858;
#line 1282 "/home/user/env-sdl/env.atm"
a_set(&L[2], (( sdl_font(L[0], L[1]))));
        if (st != A_OK) goto CL_1;
        a_pushm(&L[2]);
        n0 = 1;
CL_1: A_UNUSED;
        a_depth = D + 0;
        a_clrs(&L[2], 1);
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
    a_clrs(L, 3);
    if (st == A_RETURN) {
        st = A_OK;
        a_pay_push();
    }
    return st;
}

// line 1288
static AStatus atm_F12 (AFunc* self, int argc, AVal* argv) {
    AVal L[11];
    a_nils(L, 11);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    a_lin = 1049864;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    if (argc > 1) a_cpy(&L[1], argv[1]);
    a_name(L[1], D);
    if (argc > 2) a_cpy(&L[2], argv[2]);
    a_name(L[2], D);
    if (argc > 3) a_cpy(&L[3], argv[3]);
    a_name(L[3], D);
    if (argc > 4) a_cpy(&L[4], argv[4]);
    a_name(L[4], D);
    if (argc > 5) a_cpy(&L[5], argv[5]);
    a_name(L[5], D);
    {
        a_depth = D + 0;
#line 1289 "/home/user/env-sdl/env.atm"
        a_lin = 1049865;
        if (a_is(L[5], atm_K[18])) {
            a_cpy(&L[8], (a_truthy(L[5]) ? L[5] : a_bool(1)));
        }
        if (a_truthy(L[8])) {
            a_clr(&L[8]);
            {
                a_depth = D + 1;
#line 1290 "/home/user/env-sdl/env.atm"
                a_lin = 1049866;
                a_cpy(&L[7], a_int((AInt)1ULL));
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
            a_clr(&L[8]);
            if (a_is(L[5], atm_K[19])) {
                a_cpy(&L[9], (a_truthy(L[5]) ? L[5] : a_bool(1)));
            }
            if (a_truthy(L[9])) {
                a_clr(&L[9]);
                {
                    a_depth = D + 1;
#line 1291 "/home/user/env-sdl/env.atm"
                    a_lin = 1049867;
                    a_cpy(&L[7], a_int((AInt)2ULL));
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
                a_clr(&L[9]);
                a_cpy(&L[10], (a_truthy(L[5]) ? L[5] : a_bool(1)));
                if (a_truthy(L[10])) {
                    a_clr(&L[10]);
                    {
                        a_depth = D + 1;
#line 1292 "/home/user/env-sdl/env.atm"
                        a_lin = 1049868;
                        a_cpy(&L[7], a_int((AInt)0ULL));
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
                    a_clr(&L[10]);
                    a_clr(&L[7]);
                }
            }
        }
        a_lin = 1049865;
        a_mov(&L[6], &L[7]);
        a_name(L[6], D + 0);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 1294 "/home/user/env-sdl/env.atm"
        a_lin = 1049870;
#line 1294 "/home/user/env-sdl/env.atm"
sdl_text(L[0], L[1], sdl_int(L[2],0), sdl_int(L[3],0), L[4], sdl_int(L[6],0));
;
        if (st != A_OK) goto CL_1;
        n0 = 0;
CL_1: A_UNUSED;
        a_depth = D + 0;
        a_unname(&L[6], 1, D + 0);
        a_clrs(&L[6], 5);
        a_unname(&L[0], 6, D);
        a_depth = D + -1;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    goto CL_0;
CL_0:
    a_clrs(L, 11);
    if (st == A_RETURN) {
        st = A_OK;
        a_pay_push();
    }
    return st;
}

// line 1298
static AStatus atm_F13 (AFunc* self, int argc, AVal* argv) {
    AVal L[6];
    a_nils(L, 6);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    int n1 A_UNUSED = 0;
    a_lin = 1049874;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    if (argc > 1) a_cpy(&L[1], argv[1]);
    a_name(L[1], D);
    {
        a_depth = D + 0;
#line 1299 "/home/user/env-sdl/env.atm"
        a_lin = 1049875;
#line 1299 "/home/user/env-sdl/env.atm"
a_set(&L[3], a_number(( sdl_text_dim(L[0], L[1], 1))));
        if (st != A_OK) goto CL_1;
        a_mov(&L[2], &L[3]);
#line 1299 "/home/user/env-sdl/env.atm"
a_set(&L[5], a_number(( sdl_text_dim(L[0], L[1], 0))));
        if (st != A_OK) goto CL_1;
        a_mov(&L[4], &L[5]);
        a_pushm(&L[2]);
        a_pushm(&L[4]);
        n1 = 2;
        a_pay_pull(n1);
        st = A_RETURN;
        goto CL_1;
        n0 = 0;
CL_1: A_UNUSED;
        a_depth = D + 0;
        a_clrs(&L[2], 4);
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
    a_clrs(L, 6);
    if (st == A_RETURN) {
        st = A_OK;
        a_pay_push();
    }
    return st;
}

// line 1303
static AStatus atm_F14 (AFunc* self, int argc, AVal* argv) {
    AVal L[2];
    a_nils(L, 2);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    a_lin = 1049879;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    {
        a_depth = D + 0;
#line 1304 "/home/user/env-sdl/env.atm"
        a_lin = 1049880;
#line 1304 "/home/user/env-sdl/env.atm"
a_set(&L[1], (( sdl_sound(L[0]))));
        if (st != A_OK) goto CL_1;
        a_pushm(&L[1]);
        n0 = 1;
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

// line 1309
static AStatus atm_F15 (AFunc* self, int argc, AVal* argv) {
    AVal L[3];
    a_nils(L, 3);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    a_lin = 1049885;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    if (argc > 1) a_cpy(&L[1], argv[1]);
    a_name(L[1], D);
    {
        a_depth = D + 0;
#line 1310 "/home/user/env-sdl/env.atm"
        a_lin = 1049886;
#line 1310 "/home/user/env-sdl/env.atm"
a_set(&L[2], a_number(( sdl_play(L[0], a_isnum(L[1]) ? a_dbl(L[1]) : 1.0))));
        if (st != A_OK) goto CL_1;
        a_pushm(&L[2]);
        n0 = 1;
CL_1: A_UNUSED;
        a_depth = D + 0;
        a_clrs(&L[2], 1);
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
    a_clrs(L, 3);
    if (st == A_RETURN) {
        st = A_OK;
        a_pay_push();
    }
    return st;
}

// line 1318
static AStatus atm_F16 (AFunc* self, int argc, AVal* argv) {
    AVal L[5];
    a_nils(L, 5);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    a_lin = 1049894;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    if (argc > 1) a_cpy(&L[1], argv[1]);
    a_name(L[1], D);
    if (argc > 2) a_cpy(&L[2], argv[2]);
    a_name(L[2], D);
    if (argc > 3) a_cpy(&L[3], argv[3]);
    a_name(L[3], D);
    {
        a_depth = D + 0;
#line 1319 "/home/user/env-sdl/env.atm"
        a_lin = 1049895;
#line 1319 "/home/user/env-sdl/env.atm"
a_set(&L[4], a_bool(0 != ( sdl_music(L[0], sdl_int(L[1],-1), a_isnum(L[2]) ? a_dbl(L[2]) : 0.0, a_isnum(L[3]) ? a_dbl(L[3]) : 0.0))));
        if (st != A_OK) goto CL_1;
        a_pushm(&L[4]);
        n0 = 1;
CL_1: A_UNUSED;
        a_depth = D + 0;
        a_clrs(&L[4], 1);
        a_unname(&L[0], 4, D);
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

// line 1323
static AStatus atm_F17 (AFunc* self, int argc, AVal* argv) {
    AVal L[1];
    a_nils(L, 1);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    {
        a_depth = D + 0;
#line 1324 "/home/user/env-sdl/env.atm"
        a_lin = 1049900;
#line 1324 "/home/user/env-sdl/env.atm"
a_set(&L[0], a_number(( sdl_music_pos())));
        if (st != A_OK) goto CL_1;
        a_pushm(&L[0]);
        n0 = 1;
CL_1: A_UNUSED;
        a_depth = D + 0;
        a_clrs(&L[0], 1);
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

// line 1329
static AStatus atm_F18 (AFunc* self, int argc, AVal* argv) {
    AVal L[1];
    a_nils(L, 1);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    a_lin = 1049905;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    {
        a_depth = D + 0;
#line 1330 "/home/user/env-sdl/env.atm"
        a_lin = 1049906;
#line 1330 "/home/user/env-sdl/env.atm"
sdl_music_stop(sdl_int(L[0],0));
;
        if (st != A_OK) goto CL_1;
        n0 = 0;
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

// line 1334
static AStatus atm_F19 (AFunc* self, int argc, AVal* argv) {
    AVal L[2];
    a_nils(L, 2);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    a_lin = 1049910;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    if (argc > 1) a_cpy(&L[1], argv[1]);
    a_name(L[1], D);
    {
        a_depth = D + 0;
#line 1335 "/home/user/env-sdl/env.atm"
        a_lin = 1049911;
#line 1335 "/home/user/env-sdl/env.atm"
sdl_volume(a_isnum(L[0]) ? a_dbl(L[0]) : 1.0, a_isnum(L[1]) ? a_dbl(L[1]) : 1.0);
;
        if (st != A_OK) goto CL_1;
        n0 = 0;
CL_1: A_UNUSED;
        a_depth = D + 0;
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
    a_clrs(L, 2);
    if (st == A_RETURN) {
        st = A_OK;
        a_pay_push();
    }
    return st;
}

// line 1342
static AStatus atm_F20 (AFunc* self, int argc, AVal* argv) {
    AVal L[5];
    a_nils(L, 5);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    a_lin = 1049918;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    if (argc > 1) a_cpy(&L[1], argv[1]);
    a_name(L[1], D);
    if (argc > 2) a_cpy(&L[2], argv[2]);
    a_name(L[2], D);
    if (argc > 3) a_cpy(&L[3], argv[3]);
    a_name(L[3], D);
    if (argc > 4) a_cpy(&L[4], argv[4]);
    a_name(L[4], D);
    {
        a_depth = D + 0;
#line 1343 "/home/user/env-sdl/env.atm"
        a_lin = 1049919;
#line 1343 "/home/user/env-sdl/env.atm"
sdl_display(a_truthy(L[0]), sdl_int(L[1],0), sdl_int(L[2],0), a_truthy(L[3]), a_truthy(L[4]));
;
        if (st != A_OK) goto CL_1;
        n0 = 0;
CL_1: A_UNUSED;
        a_depth = D + 0;
        a_unname(&L[0], 5, D);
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

// line 1348
static AStatus atm_F21 (AFunc* self, int argc, AVal* argv) {
    AVal L[2];
    a_nils(L, 2);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    a_lin = 1049924;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    {
        a_depth = D + 0;
#line 1349 "/home/user/env-sdl/env.atm"
        a_lin = 1049925;
#line 1349 "/home/user/env-sdl/env.atm"
a_set(&L[1], a_bool(0 != ( sdl_key(L[0]))));
        if (st != A_OK) goto CL_1;
        a_pushm(&L[1]);
        n0 = 1;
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

// line 1355
static AStatus atm_F22 (AFunc* self, int argc, AVal* argv) {
    AVal L[1];
    a_nils(L, 1);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    a_lin = 1049931;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    {
        a_depth = D + 0;
#line 1356 "/home/user/env-sdl/env.atm"
        a_lin = 1049932;
#line 1356 "/home/user/env-sdl/env.atm"
SDL_CLOCK = a_isnum(L[0]) ? a_dbl(L[0]) : 1.0;
;
        if (st != A_OK) goto CL_1;
        n0 = 0;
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

// line 1360
static AStatus atm_F23 (AFunc* self, int argc, AVal* argv) {
    AVal L[1];
    a_nils(L, 1);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    {
        a_depth = D + 0;
#line 1361 "/home/user/env-sdl/env.atm"
        a_lin = 1049937;
#line 1361 "/home/user/env-sdl/env.atm"
a_set(&L[0], a_number(( SDL_FRAME)));
        if (st != A_OK) goto CL_1;
        a_pushm(&L[0]);
        n0 = 1;
CL_1: A_UNUSED;
        a_depth = D + 0;
        a_clrs(&L[0], 1);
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

// line 1365
static AStatus atm_F24 (AFunc* self, int argc, AVal* argv) {
    AVal L[1];
    a_nils(L, 1);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    {
        a_depth = D + 0;
#line 1366 "/home/user/env-sdl/env.atm"
        a_lin = 1049942;
#line 1366 "/home/user/env-sdl/env.atm"
a_set(&L[0], a_bool(0 != ( (SDL_TESTING || SDL_TEST))));
        if (st != A_OK) goto CL_1;
        a_pushm(&L[0]);
        n0 = 1;
CL_1: A_UNUSED;
        a_depth = D + 0;
        a_clrs(&L[0], 1);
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

// line 1375
static AStatus atm_F25 (AFunc* self, int argc, AVal* argv) {
    AVal L[2];
    a_nils(L, 2);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    a_lin = 1049951;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    if (argc > 1) a_cpy(&L[1], argv[1]);
    a_name(L[1], D);
    {
        a_depth = D + 0;
#line 1376 "/home/user/env-sdl/env.atm"
        a_lin = 1049952;
#line 1376 "/home/user/env-sdl/env.atm"
sdl_key_set(L[0], a_truthy(L[1]));
;
        if (st != A_OK) goto CL_1;
        n0 = 0;
CL_1: A_UNUSED;
        a_depth = D + 0;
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
    a_clrs(L, 2);
    if (st == A_RETURN) {
        st = A_OK;
        a_pay_push();
    }
    return st;
}

// line 1378
static AStatus atm_F26 (AFunc* self, int argc, AVal* argv) {
    AVal L[2];
    a_nils(L, 2);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    a_lin = 1049954;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    if (argc > 1) a_cpy(&L[1], argv[1]);
    a_name(L[1], D);
    {
        a_depth = D + 0;
#line 1379 "/home/user/env-sdl/env.atm"
        a_lin = 1049955;
#line 1379 "/home/user/env-sdl/env.atm"
SDL_MX = sdl_int(L[0],0); SDL_MY = sdl_int(L[1],0);
;
        if (st != A_OK) goto CL_1;
        n0 = 0;
CL_1: A_UNUSED;
        a_depth = D + 0;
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
    a_clrs(L, 2);
    if (st == A_RETURN) {
        st = A_OK;
        a_pay_push();
    }
    return st;
}

// line 1381
static AStatus atm_F27 (AFunc* self, int argc, AVal* argv) {
    AVal L[1];
    a_nils(L, 1);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    {
        a_depth = D + 0;
#line 1382 "/home/user/env-sdl/env.atm"
        a_lin = 1049958;
#line 1382 "/home/user/env-sdl/env.atm"
if (SDL_SCR != NULL) { SDL_FillRect(SDL_SCR, NULL, SDL_MapRGBA(SDL_SCR->format, 0, 0, 0, 255)); } else if (SDL_REN != NULL) { SDL_SetRenderDrawColor(SDL_REN, 0, 0, 0, 255); SDL_RenderClear(SDL_REN); }
;
        if (st != A_OK) goto CL_1;
        n0 = 0;
CL_1: A_UNUSED;
        a_depth = D + 0;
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

// line 1384
static AStatus atm_F28 (AFunc* self, int argc, AVal* argv) {
    AVal L[1];
    a_nils(L, 1);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    a_lin = 1049960;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    {
        a_depth = D + 0;
#line 1385 "/home/user/env-sdl/env.atm"
        a_lin = 1049961;
#line 1385 "/home/user/env-sdl/env.atm"
if (L[0].type == A_STR) { sdl_shot(A_STR_OF(L[0])->s); }
;
        if (st != A_OK) goto CL_1;
        n0 = 0;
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

// line 1390
static AStatus atm_F29 (AFunc* self, int argc, AVal* argv) {
    AVal L[4];
    a_nils(L, 4);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    int n1 A_UNUSED = 0;
    {
        a_depth = D + 0;
#line 1391 "/home/user/env-sdl/env.atm"
        a_lin = 1049967;
#line 1391 "/home/user/env-sdl/env.atm"
a_set(&L[1], a_number(( SDL_MX)));
        if (st != A_OK) goto CL_1;
        a_mov(&L[0], &L[1]);
#line 1391 "/home/user/env-sdl/env.atm"
a_set(&L[3], a_number(( SDL_MY)));
        if (st != A_OK) goto CL_1;
        a_mov(&L[2], &L[3]);
        a_pushm(&L[0]);
        a_pushm(&L[2]);
        n1 = 2;
        a_pay_pull(n1);
        st = A_RETURN;
        goto CL_1;
        n0 = 0;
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

// line 24
static AStatus atm_F30 (AFunc* self, int argc, AVal* argv) {
    AVal L[7];
    a_nils(L, 7);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    a_lin = 2097176;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    if (argc > 1) a_cpy(&L[1], argv[1]);
    a_name(L[1], D);
    {
        a_depth = D + 0;
#line 25 "main.atm"
        a_lin = 2097177;
        a_set(&L[2], a_tab());
        if ((st = a_mul(&L[3], atm_G_main_W, L[0])) != A_OK) goto CL_1;
        if ((st = a_idiv(&L[4], L[3], a_int((AInt)100ULL))) != A_OK) goto CL_1;
        a_clr(&L[3]);
        a_born(L[2], atm_K[40]);
        a_born(L[2], L[4]);
        if ((st = a_setindex(L[2], atm_K[40], L[4])) != A_OK) goto CL_1;
        a_clr(&L[4]);
        if ((st = a_mul(&L[5], atm_G_main_H, L[1])) != A_OK) goto CL_1;
        if ((st = a_idiv(&L[6], L[5], a_int((AInt)100ULL))) != A_OK) goto CL_1;
        a_clr(&L[5]);
        a_born(L[2], atm_K[41]);
        a_born(L[2], L[6]);
        if ((st = a_setindex(L[2], atm_K[41], L[6])) != A_OK) goto CL_1;
        a_clr(&L[6]);
        a_pushm(&L[2]);
        n0 = 1;
CL_1: A_UNUSED;
        a_depth = D + 0;
        a_clrs(&L[2], 5);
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
    a_clrs(L, 7);
    if (st == A_RETURN) {
        st = A_OK;
        a_pay_push();
    }
    return st;
}

// line 29
static AStatus atm_F31 (AFunc* self, int argc, AVal* argv) {
    AVal L[25];
    a_nils(L, 25);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    a_lin = 2097181;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    if (argc > 1) a_cpy(&L[1], argv[1]);
    a_name(L[1], D);
    {
        a_depth = D + 0;
#line 31 "main.atm"
        a_lin = 2097183;
        if ((st = a_index(&L[5], L[0], atm_K[40])) != A_OK) goto CL_1;
        if ((st = a_index(&L[6], L[1], atm_K[40])) != A_OK) goto CL_1;
        if ((st = a_index(&L[7], L[1], atm_K[42])) != A_OK) goto CL_1;
        if ((st = a_add(&L[8], L[6], L[7])) != A_OK) goto CL_1;
        a_clr(&L[6]);
        a_clr(&L[7]);
        if ((st = a_lt(&L[9], L[5], L[8])) != A_OK) goto CL_1;
        a_clr(&L[5]);
        a_clr(&L[8]);
        a_mov(&L[4], &L[9]);
        if (a_truthy(L[4])) {
            if ((st = a_index(&L[10], L[1], atm_K[40])) != A_OK) goto CL_1;
            if ((st = a_index(&L[11], L[0], atm_K[40])) != A_OK) goto CL_1;
            if ((st = a_index(&L[12], L[0], atm_K[42])) != A_OK) goto CL_1;
            if ((st = a_add(&L[13], L[11], L[12])) != A_OK) goto CL_1;
            a_clr(&L[11]);
            a_clr(&L[12]);
            if ((st = a_lt(&L[14], L[10], L[13])) != A_OK) goto CL_1;
            a_clr(&L[10]);
            a_clr(&L[13]);
            a_mov(&L[4], &L[14]);
        }
        a_mov(&L[3], &L[4]);
        if (a_truthy(L[3])) {
            if ((st = a_index(&L[15], L[0], atm_K[41])) != A_OK) goto CL_1;
            if ((st = a_index(&L[16], L[1], atm_K[41])) != A_OK) goto CL_1;
            if ((st = a_index(&L[17], L[1], atm_K[7])) != A_OK) goto CL_1;
            if ((st = a_add(&L[18], L[16], L[17])) != A_OK) goto CL_1;
            a_clr(&L[16]);
            a_clr(&L[17]);
            if ((st = a_lt(&L[19], L[15], L[18])) != A_OK) goto CL_1;
            a_clr(&L[15]);
            a_clr(&L[18]);
            a_mov(&L[3], &L[19]);
        }
        a_mov(&L[2], &L[3]);
        if (a_truthy(L[2])) {
            if ((st = a_index(&L[20], L[1], atm_K[41])) != A_OK) goto CL_1;
            if ((st = a_index(&L[21], L[0], atm_K[41])) != A_OK) goto CL_1;
            if ((st = a_index(&L[22], L[0], atm_K[7])) != A_OK) goto CL_1;
            if ((st = a_add(&L[23], L[21], L[22])) != A_OK) goto CL_1;
            a_clr(&L[21]);
            a_clr(&L[22]);
            if ((st = a_lt(&L[24], L[20], L[23])) != A_OK) goto CL_1;
            a_clr(&L[20]);
            a_clr(&L[23]);
            a_mov(&L[2], &L[24]);
        }
        a_pushm(&L[2]);
        n0 = 1;
CL_1: A_UNUSED;
        a_depth = D + 0;
        a_clrs(&L[2], 23);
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
    a_clrs(L, 25);
    if (st == A_RETURN) {
        st = A_OK;
        a_pay_push();
    }
    return st;
}

// line 44
static AStatus atm_F32 (AFunc* self, int argc, AVal* argv) {
    AVal L[10];
    a_nils(L, 10);
    int D = a_depth + 1;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    int n1 A_UNUSED = 0;
    int n2 A_UNUSED = 0;
    int n3 A_UNUSED = 0;
    a_lin = 2097196;
    if (argc > 0) a_cpy(&L[0], argv[0]);
    a_name(L[0], D);
    if (argc > 1) a_cpy(&L[1], argv[1]);
    a_name(L[1], D);
    {
        a_depth = D + 0;
#line 45 "main.atm"
        a_lin = 2097197;
        if ((st = a_index(&L[2], atm_G_main_sdl, atm_K[20])) != A_OK) goto CL_1;
        a_pushc(atm_G_main_FNT);
        a_pushc(L[0]);
        n2 = 2;
        {
            int b = a_top - n2;
            a_lin = 2097197;
            if ((st = a_call(L[2], b)) != A_OK) goto CL_1;
            n1 = a_top - b;
        }
        a_clr(&L[2]);
        a_lin = 2097197;
        a_adj(n1, 2);
        a_pop(&L[4]);
        a_pop(&L[3]);
        a_name(L[3], D + 0);
        a_name(L[4], D + 0);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 46 "main.atm"
        a_lin = 2097198;
        if ((st = a_index(&L[5], atm_G_main_sdl, atm_K[17])) != A_OK) goto CL_1;
        if ((st = a_index(&L[6], L[1], atm_K[40])) != A_OK) goto CL_1;
        if ((st = a_index(&L[7], L[1], atm_K[41])) != A_OK) goto CL_1;
        if ((st = a_idiv(&L[8], L[4], a_int((AInt)2ULL))) != A_OK) goto CL_1;
        if ((st = a_sub(&L[9], L[7], L[8])) != A_OK) goto CL_1;
        a_clr(&L[7]);
        a_clr(&L[8]);
        a_pushc(atm_G_main_FNT);
        a_pushc(L[0]);
        a_pushm(&L[6]);
        a_pushm(&L[9]);
        a_pushc(a_int((AInt)4294967295ULL));
        a_pushc(atm_K[18]);
        n3 = 6;
        {
            int b = a_top - n3;
            a_lin = 2097198;
            if ((st = a_call(L[5], b)) != A_OK) goto CL_1;
            n0 = a_top - b;
        }
        a_clr(&L[5]);
CL_1: A_UNUSED;
        a_depth = D + 0;
        a_unname(&L[3], 2, D + 0);
        a_clrs(&L[2], 8);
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
    a_clrs(L, 10);
    if (st == A_RETURN) {
        st = A_OK;
        a_pay_push();
    }
    return st;
}

// line 57
static AStatus atm_T0_1 (ATask* t, ATrail* tr, AKind k) {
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
    }
    {
        a_depth = D + 1;
#line 62 "main.atm"
        a_lin = 2097214;
        if ((st = a_index(&L[61], atm_G_main_sdl, atm_K[1])) != A_OK) goto CL_1;
        a_pushc(atm_K[53]);
        n1 = 1;
        {
            int b = a_top - n1;
            a_lin = 2097214;
            if ((st = a_call(L[61], b)) != A_OK) goto CL_1;
            n0 = a_top - b;
        }
        a_clr(&L[61]);
        {
            int b = a_top - n0;
            a_lin = 2097214;
            if ((st = a_call(atm_g_assert, b)) != A_OK) goto CL_1;
            a_ret1(&L[60], b);
        }
        a_lin = 2097214;
        a_mov(&L[62], &L[60]);
        if ((st = a_pin(&L[62])) != A_OK) goto CL_1;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 63 "main.atm"
        a_lin = 2097215;
        if ((st = a_index(&L[63], atm_G_main_sdl, atm_K[2])) != A_OK) goto CL_1;
        a_pushc(L[62]);
        n3 = 1;
        {
            int b = a_top - n3;
            a_lin = 2097215;
            if ((st = a_call(L[63], b)) != A_OK) goto CL_1;
            n2 = a_top - b;
        }
        a_clr(&L[63]);
        a_lin = 2097215;
        a_adj(n2, 2);
        a_pop(&L[65]);
        a_pop(&L[64]);
        a_name(L[64], D + 1);
        a_name(L[65], D + 1);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 64 "main.atm"
        a_lin = 2097216;
        while (1) {
            {
                a_depth = D + 2;
#line 64 "main.atm"
                a_lin = 2097216;
                a_lin = 2097216;
                st = a_await_val(tr, atm_K[3]);
                if (st == A_AWAIT) {
                    tr->pc = 1;
                    return A_AWAIT;
AW_1:
                    base = a_top;
                    a_lin = 2097216;
                    a_depth = D + 2;
                    st = a_resumed(tr, k);
                }
                if (st != A_OK) goto CL_4;
                a_pay_clear();
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 65 "main.atm"
                a_lin = 2097217;
                if ((st = a_index(&L[66], atm_G_main_sdl, atm_K[5])) != A_OK) goto CL_4;
                a_pushc(L[62]);
                a_pushc(a_int((AInt)0ULL));
                a_pushc(a_int((AInt)0ULL));
                a_pushc(L[64]);
                a_pushc(L[65]);
                a_pushc(a_int((AInt)0ULL));
                a_pushc(a_int((AInt)0ULL));
                a_pushc(atm_G_main_W);
                a_pushc(atm_G_main_H);
                n4 = 9;
                {
                    int b = a_top - n4;
                    a_lin = 2097217;
                    if ((st = a_call(L[66], b)) != A_OK) goto CL_4;
                    a_settop(b);
                }
                a_clr(&L[66]);
CL_4: A_UNUSED;
                a_depth = D + 2;
                a_clrs(&L[66], 1);
                a_depth = D + 1;
                if (a_ndrop) st = a_drop_flush(st);
                if (st == A_BREAK) {
                    st = A_OK;
                    a_settop(base);
                    a_pay_take(&L[59], 0);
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
        a_clr(&L[59]);
LE_2: ;
CL_1: A_UNUSED;
        a_depth = D + 1;
        st = a_blk_xfer(st, &L[59], 1);
LW_2: ;
        if (a_conf_end(tr, &st, base)) {
            a_orph_doom(tr);
            a_pin_doom(&L[62]);
            tr->pc = 2;
            return A_AWAIT;
AW_2:
            base = a_top;
            a_lin = 2097217;
            a_depth = D + 1;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
LW_3: ;
        if (a_pin_end(tr, &L[62], &st, base)) {
            a_orph_doom(tr);
            tr->pc = 3;
            return A_AWAIT;
AW_3:
            base = a_top;
            a_lin = 2097217;
            a_depth = D + 1;
            st = a_pin_resumed(tr);
            goto LW_3;
        }
LW_4: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 4;
            return A_AWAIT;
AW_4:
            base = a_top;
            a_lin = 2097217;
            a_depth = D + 1;
            st = a_pin_resumed(tr);
            goto LW_4;
        }
        a_pin_clr(&L[62]);
        a_unname(&L[62], 1, D + 1);
        a_unname(&L[64], 2, D + 1);
        a_clrs(&L[60], 7);
        a_depth = D + 0;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pay_clear();
    a_pay_addc(L[59]);
    a_clr(&L[59]);
    goto CL_0;
CL_0:
    return st;
}

// line 71
static AStatus atm_T0_2 (ATask* t, ATrail* tr, AKind k) {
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
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
    }
    {
        a_depth = D + 1;
#line 79 "main.atm"
        a_lin = 2097231;
        a_cpy(&L[71], atm_G_main_PP);
        a_pushc(a_int((AInt)10ULL));
        a_pushc(a_int((AInt)90ULL));
        n0 = 2;
        {
            int b = a_top - n0;
            a_lin = 2097231;
            if ((st = a_call(L[71], b)) != A_OK) goto CL_1;
            a_ret1(&L[70], b);
        }
        a_clr(&L[71]);
        a_lin = 2097231;
        a_mov(&L[69], &L[70]);
        a_name(L[69], D + 1);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 80 "main.atm"
        a_lin = 2097232;
        a_cpy(&L[74], atm_G_main_PP);
        a_pushc(a_int((AInt)90ULL));
        a_pushc(a_int((AInt)90ULL));
        n1 = 2;
        {
            int b = a_top - n1;
            a_lin = 2097232;
            if ((st = a_call(L[74], b)) != A_OK) goto CL_1;
            a_ret1(&L[73], b);
        }
        a_clr(&L[74]);
        a_lin = 2097232;
        a_mov(&L[72], &L[73]);
        a_name(L[72], D + 1);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 81 "main.atm"
        a_lin = 2097233;
        while (1) {
            {
                a_depth = D + 2;
#line 81 "main.atm"
                a_lin = 2097233;
                a_lin = 2097233;
                st = a_await_val(tr, atm_K[3]);
                if (st == A_AWAIT) {
                    tr->pc = 1;
                    return A_AWAIT;
AW_1:
                    base = a_top;
                    a_lin = 2097233;
                    a_depth = D + 2;
                    st = a_resumed(tr, k);
                }
                if (st != A_OK) goto CL_4;
                a_pay_clear();
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 82 "main.atm"
                a_lin = 2097234;
                a_cpy(&L[75], atm_G_main_write);
                if ((st = a_index(&L[77], atm_G_main_points, atm_K[54])) != A_OK) goto CL_4;
                a_pushm(&L[77]);
                n3 = 1;
                {
                    int b = a_top - n3;
                    a_lin = 2097234;
                    if ((st = a_call(atm_g_tostring, b)) != A_OK) goto CL_4;
                    a_ret1(&L[76], b);
                }
                a_pushm(&L[76]);
                a_pushc(L[69]);
                n2 = 2;
                {
                    int b = a_top - n2;
                    a_lin = 2097234;
                    if ((st = a_call(L[75], b)) != A_OK) goto CL_4;
                    a_settop(b);
                }
                a_clr(&L[75]);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 83 "main.atm"
                a_lin = 2097235;
                a_cpy(&L[78], atm_G_main_write);
                if ((st = a_index(&L[80], atm_G_main_points, atm_K[55])) != A_OK) goto CL_4;
                a_pushm(&L[80]);
                n5 = 1;
                {
                    int b = a_top - n5;
                    a_lin = 2097235;
                    if ((st = a_call(atm_g_tostring, b)) != A_OK) goto CL_4;
                    a_ret1(&L[79], b);
                }
                a_pushm(&L[79]);
                a_pushc(L[72]);
                n4 = 2;
                {
                    int b = a_top - n4;
                    a_lin = 2097235;
                    if ((st = a_call(L[78], b)) != A_OK) goto CL_4;
                    a_settop(b);
                }
                a_clr(&L[78]);
CL_4: A_UNUSED;
                a_depth = D + 2;
                a_clrs(&L[75], 6);
                a_depth = D + 1;
                if (a_ndrop) st = a_drop_flush(st);
                if (st == A_BREAK) {
                    st = A_OK;
                    a_settop(base);
                    a_pay_take(&L[68], 0);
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
        a_clr(&L[68]);
LE_2: ;
CL_1: A_UNUSED;
        a_depth = D + 1;
LW_2: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 2;
            return A_AWAIT;
AW_2:
            base = a_top;
            a_lin = 2097235;
            a_depth = D + 1;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
        a_unname(&L[69], 1, D + 1);
        a_unname(&L[72], 1, D + 1);
        a_clrs(&L[69], 12);
        a_depth = D + 0;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pay_clear();
    a_pay_addc(L[68]);
    a_clr(&L[68]);
    goto CL_0;
CL_0:
    return st;
}

// line 96
static AStatus atm_T0_3 (ATask* t, ATrail* tr, AKind k) {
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
#line 96 "main.atm"
        a_lin = 2097248;
        a_set(&L[82], a_tab());
        a_born(L[82], atm_K[28]);
        a_born(L[82], atm_K[56]);
        if ((st = a_setindex(L[82], atm_K[28], atm_K[56])) != A_OK) goto CL_1;
        if ((st = a_tag(L[82], atm_K[57])) != A_OK) goto CL_1;
        a_lin = 2097248;
        st = a_await_val(tr, L[82]);
        a_clr(&L[82]);
        if (st == A_AWAIT) {
            tr->pc = 1;
            return A_AWAIT;
AW_1:
            base = a_top;
            a_lin = 2097248;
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
            a_lin = 2097248;
            a_depth = D + 3;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
        a_clrs(&L[82], 1);
        a_depth = D + 2;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pay_pull(0);
    a_join_key = &L[81];
    st = A_JOIN;
    goto CL_0;
CL_0:
    return st;
}

// line 102
static AStatus atm_T0_5 (ATask* t, ATrail* tr, AKind k) {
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
        a_depth = D + 6;
#line 102 "main.atm"
        a_lin = 2097254;
        a_lin = 2097254;
        st = a_await_val(tr, a_int((AInt)500000));
        if (st == A_AWAIT) {
            tr->pc = 1;
            return A_AWAIT;
AW_1:
            base = a_top;
            a_lin = 2097254;
            a_depth = D + 6;
            st = a_resumed(tr, k);
        }
        if (st != A_OK) goto CL_1;
        a_pay_clear();
CL_1: A_UNUSED;
        a_depth = D + 6;
LW_2: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 2;
            return A_AWAIT;
AW_2:
            base = a_top;
            a_lin = 2097254;
            a_depth = D + 6;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
        a_depth = D + 5;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pay_pull(0);
    a_join_key = &L[83];
    st = A_JOIN;
    goto CL_0;
CL_0:
    return st;
}

// line 102
static AStatus atm_T0_6 (ATask* t, ATrail* tr, AKind k) {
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
        a_depth = D + 6;
#line 103 "main.atm"
        a_lin = 2097255;
        a_cpy(&L[86], atm_G_main_PP);
        a_pushc(a_int((AInt)50ULL));
        a_pushc(a_int((AInt)50ULL));
        n0 = 2;
        {
            int b = a_top - n0;
            a_lin = 2097255;
            if ((st = a_call(L[86], b)) != A_OK) goto CL_1;
            a_ret1(&L[85], b);
        }
        a_clr(&L[86]);
        a_lin = 2097255;
        a_mov(&L[84], &L[85]);
        a_name(L[84], D + 6);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 104 "main.atm"
        a_lin = 2097256;
        while (1) {
            {
                a_depth = D + 7;
#line 104 "main.atm"
                a_lin = 2097256;
                a_lin = 2097256;
                st = a_await_val(tr, atm_K[3]);
                if (st == A_AWAIT) {
                    tr->pc = 1;
                    return A_AWAIT;
AW_1:
                    base = a_top;
                    a_lin = 2097256;
                    a_depth = D + 7;
                    st = a_resumed(tr, k);
                }
                if (st != A_OK) goto CL_4;
                a_pay_clear();
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 105 "main.atm"
                a_lin = 2097257;
                a_cpy(&L[87], atm_G_main_write);
                a_pushc(atm_K[58]);
                a_pushc(L[84]);
                n1 = 2;
                {
                    int b = a_top - n1;
                    a_lin = 2097257;
                    if ((st = a_call(L[87], b)) != A_OK) goto CL_4;
                    a_settop(b);
                }
                a_clr(&L[87]);
CL_4: A_UNUSED;
                a_depth = D + 7;
                a_clrs(&L[87], 1);
                a_depth = D + 6;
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
        a_depth = D + 6;
LW_2: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 2;
            return A_AWAIT;
AW_2:
            base = a_top;
            a_lin = 2097257;
            a_depth = D + 6;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
        a_unname(&L[84], 1, D + 6);
        a_clrs(&L[84], 4);
        a_depth = D + 5;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pay_pull(0);
    a_join_key = &L[83];
    st = A_JOIN;
    goto CL_0;
CL_0:
    return st;
}

// line 96
static AStatus atm_T0_4 (ATask* t, ATrail* tr, AKind k) {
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
        case 5: goto AW_5;
    }
    {
        a_depth = D + 3;
#line 100 "main.atm"
        a_lin = 2097252;
        while (1) {
            {
                a_depth = D + 4;
#line 102 "main.atm"
                a_lin = 2097254;
                {
                    a_depth = D + 5;
                    a_lin = 2097254;
                    if ((st = a_trail_spawn(t, 5)) != A_OK) goto CL_6;
                    a_lin = 2097254;
                    if ((st = a_trail_spawn(t, 6)) != A_OK) goto CL_6;
                    st = a_await_val(tr, a_bool(0));
                    if (st == A_AWAIT) {
                        tr->pc = 1;
                        return A_AWAIT;
AW_1:
                        base = a_top;
                        a_lin = 2097254;
                        a_depth = D + 5;
                        st = a_resumed(tr, k);
                    }
                    if (st != A_OK) goto CL_6;
                    a_pay_clear();
CL_6: A_UNUSED;
                    a_depth = D + 5;
LW_2: ;
                    if (a_trail_end(tr, 5, &st, base)) {
                        a_trail_doom(t, 6);
                        tr->pc = 2;
                        return A_AWAIT;
AW_2:
                        base = a_top;
                        a_lin = 2097254;
                        a_depth = D + 5;
                        st = a_pin_resumed(tr);
                        goto LW_2;
                    }
LW_3: ;
                    if (a_trail_end(tr, 6, &st, base)) {
                        tr->pc = 3;
                        return A_AWAIT;
AW_3:
                        base = a_top;
                        a_lin = 2097254;
                        a_depth = D + 5;
                        st = a_pin_resumed(tr);
                        goto LW_3;
                    }
                    a_unname(&L[84], 1, D + 5);
                    a_clrs(&L[84], 4);
                    a_depth = D + 4;
                    if (a_ndrop) st = a_drop_flush(st);
                    if (st==A_JOIN && a_join_key==&L[83]) {
                        st = A_OK;
                        a_settop(base);
                        a_pay_clear();
                        goto LE_5;
                    }
                    if (st != A_OK) {
                        a_settop(base);
                        goto CL_4;
                    }
                }
LE_5: ;
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 109 "main.atm"
                a_lin = 2097261;
                a_lin = 2097261;
                st = a_await_val(tr, a_int((AInt)500000));
                if (st == A_AWAIT) {
                    tr->pc = 4;
                    return A_AWAIT;
AW_4:
                    base = a_top;
                    a_lin = 2097261;
                    a_depth = D + 4;
                    st = a_resumed(tr, k);
                }
                if (st != A_OK) goto CL_4;
                a_pay_clear();
CL_4: A_UNUSED;
                a_depth = D + 4;
                a_unname(&L[84], 1, D + 4);
                a_clrs(&L[83], 5);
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
LW_5: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 5;
            return A_AWAIT;
AW_5:
            base = a_top;
            a_lin = 2097261;
            a_depth = D + 3;
            st = a_pin_resumed(tr);
            goto LW_5;
        }
        a_unname(&L[84], 1, D + 3);
        a_clrs(&L[83], 5);
        a_depth = D + 2;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pay_pull(0);
    a_join_key = &L[81];
    st = A_JOIN;
    goto CL_0;
CL_0:
    return st;
}

// line 127
static AStatus atm_T0_8 (ATask* t, ATrail* tr, AKind k) {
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
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
        case 3: goto AW_3;
        case 4: goto AW_4;
    }
    {
        a_depth = D + 4;
#line 128 "main.atm"
        a_lin = 2097280;
        if ((st = a_index(&L[98], atm_G_main_sdl, atm_K[1])) != A_OK) goto CL_1;
        a_pushc(atm_K[60]);
        n1 = 1;
        {
            int b = a_top - n1;
            a_lin = 2097280;
            if ((st = a_call(L[98], b)) != A_OK) goto CL_1;
            n0 = a_top - b;
        }
        a_clr(&L[98]);
        {
            int b = a_top - n0;
            a_lin = 2097280;
            if ((st = a_call(atm_g_assert, b)) != A_OK) goto CL_1;
            a_ret1(&L[97], b);
        }
        a_lin = 2097280;
        a_mov(&L[99], &L[97]);
        if ((st = a_pin(&L[99])) != A_OK) goto CL_1;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 129 "main.atm"
        a_lin = 2097281;
        if ((st = a_index(&L[100], atm_G_main_sdl, atm_K[2])) != A_OK) goto CL_1;
        a_pushc(L[99]);
        n3 = 1;
        {
            int b = a_top - n3;
            a_lin = 2097281;
            if ((st = a_call(L[100], b)) != A_OK) goto CL_1;
            n2 = a_top - b;
        }
        a_clr(&L[100]);
        a_lin = 2097281;
        a_adj(n2, 2);
        a_pop(&L[102]);
        a_pop(&L[101]);
        a_name(L[101], D + 4);
        a_name(L[102], D + 4);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 130 "main.atm"
        a_lin = 2097282;
        a_cpy(&L[105], atm_G_main_PP);
        a_pushc(a_int((AInt)50ULL));
        a_pushc(a_int((AInt)50ULL));
        n4 = 2;
        {
            int b = a_top - n4;
            a_lin = 2097282;
            if ((st = a_call(L[105], b)) != A_OK) goto CL_1;
            a_ret1(&L[104], b);
        }
        a_clr(&L[105]);
        a_lin = 2097282;
        a_mov(&L[103], &L[104]);
        a_name(L[103], D + 4);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 131 "main.atm"
        a_lin = 2097283;
        while (1) {
            {
                a_depth = D + 5;
#line 131 "main.atm"
                a_lin = 2097283;
                a_lin = 2097283;
                st = a_await_val(tr, atm_K[3]);
                if (st == A_AWAIT) {
                    tr->pc = 1;
                    return A_AWAIT;
AW_1:
                    base = a_top;
                    a_lin = 2097283;
                    a_depth = D + 5;
                    st = a_resumed(tr, k);
                }
                if (st != A_OK) goto CL_4;
                a_pay_clear();
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 132 "main.atm"
                a_lin = 2097284;
                if ((st = a_index(&L[106], atm_G_main_sdl, atm_K[3])) != A_OK) goto CL_4;
                if ((st = a_index(&L[107], L[103], atm_K[40])) != A_OK) goto CL_4;
                if ((st = a_div(&L[108], L[101], a_int((AInt)2ULL))) != A_OK) goto CL_4;
                if ((st = a_sub(&L[109], L[107], L[108])) != A_OK) goto CL_4;
                a_clr(&L[107]);
                a_clr(&L[108]);
                if ((st = a_index(&L[110], L[103], atm_K[41])) != A_OK) goto CL_4;
                if ((st = a_div(&L[111], L[102], a_int((AInt)2ULL))) != A_OK) goto CL_4;
                if ((st = a_sub(&L[112], L[110], L[111])) != A_OK) goto CL_4;
                a_clr(&L[110]);
                a_clr(&L[111]);
                a_pushc(L[99]);
                a_pushm(&L[109]);
                a_pushm(&L[112]);
                n5 = 3;
                {
                    int b = a_top - n5;
                    a_lin = 2097284;
                    if ((st = a_call(L[106], b)) != A_OK) goto CL_4;
                    a_settop(b);
                }
                a_clr(&L[106]);
CL_4: A_UNUSED;
                a_depth = D + 5;
                a_clrs(&L[106], 7);
                a_depth = D + 4;
                if (a_ndrop) st = a_drop_flush(st);
                if (st == A_BREAK) {
                    st = A_OK;
                    a_settop(base);
                    a_pay_take(&L[96], 0);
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
        a_clr(&L[96]);
LE_2: ;
CL_1: A_UNUSED;
        a_depth = D + 4;
        st = a_blk_xfer(st, &L[96], 1);
LW_2: ;
        if (a_conf_end(tr, &st, base)) {
            a_orph_doom(tr);
            a_pin_doom(&L[99]);
            tr->pc = 2;
            return A_AWAIT;
AW_2:
            base = a_top;
            a_lin = 2097284;
            a_depth = D + 4;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
LW_3: ;
        if (a_pin_end(tr, &L[99], &st, base)) {
            a_orph_doom(tr);
            tr->pc = 3;
            return A_AWAIT;
AW_3:
            base = a_top;
            a_lin = 2097284;
            a_depth = D + 4;
            st = a_pin_resumed(tr);
            goto LW_3;
        }
LW_4: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 4;
            return A_AWAIT;
AW_4:
            base = a_top;
            a_lin = 2097284;
            a_depth = D + 4;
            st = a_pin_resumed(tr);
            goto LW_4;
        }
        a_pin_clr(&L[99]);
        a_unname(&L[99], 1, D + 4);
        a_unname(&L[101], 3, D + 4);
        a_clrs(&L[97], 16);
        a_depth = D + 3;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pay_clear();
    a_pay_addc(L[96]);
    a_clr(&L[96]);
    goto CL_0;
CL_0:
    return st;
}

// line 123
static AStatus atm_T0_7 (ATask* t, ATrail* tr, AKind k) {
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
#line 124 "main.atm"
        a_lin = 2097276;
        while (1) {
            {
                a_depth = D + 3;
#line 125 "main.atm"
                a_lin = 2097277;
                a_set(&L[95], a_tab());
                a_born(L[95], atm_K[28]);
                a_born(L[95], atm_K[59]);
                if ((st = a_setindex(L[95], atm_K[28], atm_K[59])) != A_OK) goto CL_4;
                if ((st = a_tag(L[95], atm_K[57])) != A_OK) goto CL_4;
                a_lin = 2097277;
                st = a_await_val(tr, L[95]);
                a_clr(&L[95]);
                if (st == A_AWAIT) {
                    tr->pc = 1;
                    return A_AWAIT;
AW_1:
                    base = a_top;
                    a_lin = 2097277;
                    a_depth = D + 3;
                    st = a_resumed(tr, k);
                }
                if (st != A_OK) goto CL_4;
                a_pay_clear();
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 126 "main.atm"
                a_lin = 2097278;
                {
                    APatt* fs[1];
                    a_lin = 2097278;
                    st = a_mute(L[93], a_bool(1), fs, 0);
                }
                if (st != A_OK) goto CL_4;
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 127 "main.atm"
                a_lin = 2097279;
                a_lin = 2097279;
                if ((st = a_trail_spawn(t, 8)) != A_OK) goto CL_4;
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 135 "main.atm"
                a_lin = 2097287;
                a_set(&L[113], a_tab());
                a_born(L[113], atm_K[28]);
                a_born(L[113], atm_K[59]);
                if ((st = a_setindex(L[113], atm_K[28], atm_K[59])) != A_OK) goto CL_4;
                if ((st = a_tag(L[113], atm_K[57])) != A_OK) goto CL_4;
                a_lin = 2097287;
                st = a_await_val(tr, L[113]);
                a_clr(&L[113]);
                if (st == A_AWAIT) {
                    tr->pc = 2;
                    return A_AWAIT;
AW_2:
                    base = a_top;
                    a_lin = 2097287;
                    a_depth = D + 3;
                    st = a_resumed(tr, k);
                }
                if (st != A_OK) goto CL_4;
                a_pay_clear();
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 136 "main.atm"
                a_lin = 2097288;
                {
                    APatt* fs[1];
                    a_lin = 2097288;
                    st = a_mute(L[93], a_bool(0), fs, 0);
                }
                if (st != A_OK) goto CL_4;
CL_4: A_UNUSED;
                a_depth = D + 3;
LW_3: ;
                if (a_trail_end(tr, 8, &st, base)) {
                    tr->pc = 3;
                    return A_AWAIT;
AW_3:
                    base = a_top;
                    a_lin = 2097288;
                    a_depth = D + 3;
                    st = a_pin_resumed(tr);
                    goto LW_3;
                }
                a_unname(&L[99], 1, D + 3);
                a_unname(&L[101], 3, D + 3);
                a_clrs(&L[95], 19);
                a_depth = D + 2;
                if (a_ndrop) st = a_drop_flush(st);
                if (st == A_BREAK) {
                    st = A_OK;
                    a_settop(base);
                    a_pay_take(&L[94], 0);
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
        a_clr(&L[94]);
LE_2: ;
CL_1: A_UNUSED;
        a_depth = D + 2;
LW_4: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 4;
            return A_AWAIT;
AW_4:
            base = a_top;
            a_lin = 2097288;
            a_depth = D + 2;
            st = a_pin_resumed(tr);
            goto LW_4;
        }
        a_unname(&L[99], 1, D + 2);
        a_unname(&L[101], 3, D + 2);
        a_clrs(&L[95], 19);
        a_depth = D + 1;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    a_pay_clear();
    a_pay_addc(L[94]);
    a_clr(&L[94]);
    goto CL_0;
CL_0:
    return st;
}

// line 1
static AStatus atm_T0 (ATask* t, ATrail* tr, AKind k) {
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
    int n9 A_UNUSED = 0;
    int n10 A_UNUSED = 0;
    int n11 A_UNUSED = 0;
    int n12 A_UNUSED = 0;
    int n13 A_UNUSED = 0;
    int n14 A_UNUSED = 0;
    int n15 A_UNUSED = 0;
    int n16 A_UNUSED = 0;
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
        case 11: goto AW_11;
        case 12: goto AW_12;
        case 13: goto AW_13;
        case 14: goto AW_14;
        case 15: goto AW_15;
        case 16: goto AW_16;
        case 17: goto AW_17;
    }
    {
        a_depth = D + 0;
#line 57 "/home/user/env-sdl/env.atm"
        a_lin = 1048633;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 92 "/home/user/env-sdl/env.atm"
        a_lin = 1048668;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 1187 "/home/user/env-sdl/env.atm"
        a_lin = 1049763;
        {
            a_depth = D + 1;
CL_2: A_UNUSED;
            a_depth = D + 1;
            a_depth = D + 0;
            if (a_ndrop) st = a_drop_flush(st);
            if (st != A_OK) {
                a_settop(base);
                goto CL_1;
            }
        }
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 1191 "/home/user/env-sdl/env.atm"
        a_lin = 1049767;
        a_set(&L[1], a_tab());
        if ((st = a_pin(&L[1])) != A_OK) goto CL_1;
        a_set(&L[2], a_func(atm_F1, 0));
        a_born(L[1], atm_K[0]);
        a_born(L[1], L[2]);
        if ((st = a_setindex(L[1], atm_K[0], L[2])) != A_OK) goto CL_1;
        a_clr(&L[2]);
        a_set(&L[3], a_func(atm_F2, 0));
        a_born(L[1], atm_K[1]);
        a_born(L[1], L[3]);
        if ((st = a_setindex(L[1], atm_K[1], L[3])) != A_OK) goto CL_1;
        a_clr(&L[3]);
        a_set(&L[4], a_func(atm_F3, 0));
        a_born(L[1], atm_K[2]);
        a_born(L[1], L[4]);
        if ((st = a_setindex(L[1], atm_K[2], L[4])) != A_OK) goto CL_1;
        a_clr(&L[4]);
        a_set(&L[5], a_func(atm_F4, 0));
        a_born(L[1], atm_K[3]);
        a_born(L[1], L[5]);
        if ((st = a_setindex(L[1], atm_K[3], L[5])) != A_OK) goto CL_1;
        a_clr(&L[5]);
        a_set(&L[6], a_func(atm_F5, 0));
        a_born(L[1], atm_K[4]);
        a_born(L[1], L[6]);
        if ((st = a_setindex(L[1], atm_K[4], L[6])) != A_OK) goto CL_1;
        a_clr(&L[6]);
        a_set(&L[7], a_func(atm_F6, 0));
        a_born(L[1], atm_K[5]);
        a_born(L[1], L[7]);
        if ((st = a_setindex(L[1], atm_K[5], L[7])) != A_OK) goto CL_1;
        a_clr(&L[7]);
        a_set(&L[8], a_func(atm_F7, 0));
        a_born(L[1], atm_K[6]);
        a_born(L[1], L[8]);
        if ((st = a_setindex(L[1], atm_K[6], L[8])) != A_OK) goto CL_1;
        a_clr(&L[8]);
        a_set(&L[9], a_func(atm_F8, 0));
        a_born(L[1], atm_K[13]);
        a_born(L[1], L[9]);
        if ((st = a_setindex(L[1], atm_K[13], L[9])) != A_OK) goto CL_1;
        a_clr(&L[9]);
        a_set(&L[10], a_func(atm_F9, 0));
        a_born(L[1], atm_K[14]);
        a_born(L[1], L[10]);
        if ((st = a_setindex(L[1], atm_K[14], L[10])) != A_OK) goto CL_1;
        a_clr(&L[10]);
        a_set(&L[11], a_func(atm_F10, 0));
        a_born(L[1], atm_K[15]);
        a_born(L[1], L[11]);
        if ((st = a_setindex(L[1], atm_K[15], L[11])) != A_OK) goto CL_1;
        a_clr(&L[11]);
        a_set(&L[12], a_func(atm_F11, 0));
        a_born(L[1], atm_K[16]);
        a_born(L[1], L[12]);
        if ((st = a_setindex(L[1], atm_K[16], L[12])) != A_OK) goto CL_1;
        a_clr(&L[12]);
        a_set(&L[13], a_func(atm_F12, 0));
        a_born(L[1], atm_K[17]);
        a_born(L[1], L[13]);
        if ((st = a_setindex(L[1], atm_K[17], L[13])) != A_OK) goto CL_1;
        a_clr(&L[13]);
        a_set(&L[14], a_func(atm_F13, 0));
        a_born(L[1], atm_K[20]);
        a_born(L[1], L[14]);
        if ((st = a_setindex(L[1], atm_K[20], L[14])) != A_OK) goto CL_1;
        a_clr(&L[14]);
        a_set(&L[15], a_func(atm_F14, 0));
        a_born(L[1], atm_K[21]);
        a_born(L[1], L[15]);
        if ((st = a_setindex(L[1], atm_K[21], L[15])) != A_OK) goto CL_1;
        a_clr(&L[15]);
        a_set(&L[16], a_func(atm_F15, 0));
        a_born(L[1], atm_K[22]);
        a_born(L[1], L[16]);
        if ((st = a_setindex(L[1], atm_K[22], L[16])) != A_OK) goto CL_1;
        a_clr(&L[16]);
        a_set(&L[17], a_func(atm_F16, 0));
        a_born(L[1], atm_K[23]);
        a_born(L[1], L[17]);
        if ((st = a_setindex(L[1], atm_K[23], L[17])) != A_OK) goto CL_1;
        a_clr(&L[17]);
        a_set(&L[18], a_func(atm_F17, 0));
        a_born(L[1], atm_K[24]);
        a_born(L[1], L[18]);
        if ((st = a_setindex(L[1], atm_K[24], L[18])) != A_OK) goto CL_1;
        a_clr(&L[18]);
        a_set(&L[19], a_func(atm_F18, 0));
        a_born(L[1], atm_K[25]);
        a_born(L[1], L[19]);
        if ((st = a_setindex(L[1], atm_K[25], L[19])) != A_OK) goto CL_1;
        a_clr(&L[19]);
        a_set(&L[20], a_func(atm_F19, 0));
        a_born(L[1], atm_K[26]);
        a_born(L[1], L[20]);
        if ((st = a_setindex(L[1], atm_K[26], L[20])) != A_OK) goto CL_1;
        a_clr(&L[20]);
        a_set(&L[21], a_func(atm_F20, 0));
        a_born(L[1], atm_K[27]);
        a_born(L[1], L[21]);
        if ((st = a_setindex(L[1], atm_K[27], L[21])) != A_OK) goto CL_1;
        a_clr(&L[21]);
        a_set(&L[22], a_func(atm_F21, 0));
        a_born(L[1], atm_K[28]);
        a_born(L[1], L[22]);
        if ((st = a_setindex(L[1], atm_K[28], L[22])) != A_OK) goto CL_1;
        a_clr(&L[22]);
        a_set(&L[23], a_func(atm_F22, 0));
        a_born(L[1], atm_K[29]);
        a_born(L[1], L[23]);
        if ((st = a_setindex(L[1], atm_K[29], L[23])) != A_OK) goto CL_1;
        a_clr(&L[23]);
        a_set(&L[24], a_func(atm_F23, 0));
        a_born(L[1], atm_K[30]);
        a_born(L[1], L[24]);
        if ((st = a_setindex(L[1], atm_K[30], L[24])) != A_OK) goto CL_1;
        a_clr(&L[24]);
        a_set(&L[25], a_func(atm_F24, 0));
        a_born(L[1], atm_K[31]);
        a_born(L[1], L[25]);
        if ((st = a_setindex(L[1], atm_K[31], L[25])) != A_OK) goto CL_1;
        a_clr(&L[25]);
        a_set(&L[26], a_tab());
        a_set(&L[27], a_func(atm_F25, 0));
        a_born(L[26], atm_K[28]);
        a_born(L[26], L[27]);
        if ((st = a_setindex(L[26], atm_K[28], L[27])) != A_OK) goto CL_1;
        a_clr(&L[27]);
        a_set(&L[28], a_func(atm_F26, 0));
        a_born(L[26], atm_K[33]);
        a_born(L[26], L[28]);
        if ((st = a_setindex(L[26], atm_K[33], L[28])) != A_OK) goto CL_1;
        a_clr(&L[28]);
        a_set(&L[29], a_func(atm_F27, 0));
        a_born(L[26], atm_K[34]);
        a_born(L[26], L[29]);
        if ((st = a_setindex(L[26], atm_K[34], L[29])) != A_OK) goto CL_1;
        a_clr(&L[29]);
        a_set(&L[30], a_func(atm_F28, 0));
        a_born(L[26], atm_K[35]);
        a_born(L[26], L[30]);
        if ((st = a_setindex(L[26], atm_K[35], L[30])) != A_OK) goto CL_1;
        a_clr(&L[30]);
        a_born(L[1], atm_K[32]);
        a_born(L[1], L[26]);
        if ((st = a_setindex(L[1], atm_K[32], L[26])) != A_OK) goto CL_1;
        a_clr(&L[26]);
        a_set(&L[31], a_func(atm_F29, 0));
        a_born(L[1], atm_K[33]);
        a_born(L[1], L[31]);
        if ((st = a_setindex(L[1], atm_K[33], L[31])) != A_OK) goto CL_1;
        a_clr(&L[31]);
        a_lin = 1049767;
        a_mov(&atm_G_main_sdl, &L[1]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 16 "main.atm"
        a_lin = 2097168;
        a_pushc(a_int((AInt)640ULL));
        a_pushc(a_int((AInt)480ULL));
        n0 = 2;
        a_lin = 2097168;
        a_adj(n0, 2);
        a_pop(&atm_G_main_H);
        a_pop(&atm_G_main_W);
        a_name(atm_G_main_W, 1);
        a_name(atm_G_main_H, 1);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 17 "main.atm"
        a_lin = 2097169;
        if ((st = a_index(&L[32], atm_G_main_sdl, atm_K[0])) != A_OK) goto CL_1;
        a_set(&L[33], a_tab());
        a_born(L[33], atm_K[36]);
        a_born(L[33], atm_K[37]);
        if ((st = a_setindex(L[33], atm_K[36], atm_K[37])) != A_OK) goto CL_1;
        a_born(L[33], atm_K[38]);
        a_born(L[33], atm_G_main_W);
        if ((st = a_setindex(L[33], atm_K[38], atm_G_main_W)) != A_OK) goto CL_1;
        a_born(L[33], atm_K[39]);
        a_born(L[33], atm_G_main_H);
        if ((st = a_setindex(L[33], atm_K[39], atm_G_main_H)) != A_OK) goto CL_1;
        a_pushm(&L[33]);
        n1 = 1;
        {
            int b = a_top - n1;
            a_lin = 2097169;
            if ((st = a_call(L[32], b)) != A_OK) goto CL_1;
            a_settop(b);
        }
        a_clr(&L[32]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 24 "main.atm"
        a_lin = 2097176;
        a_set(&L[34], a_func(atm_F30, 0));
        a_lin = 2097176;
        a_name(L[34], 1);
        if ((st = a_chk_store(L[34], 1)) != A_OK) goto CL_1;
        a_mov(&atm_G_main_PP, &L[34]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 29 "main.atm"
        a_lin = 2097181;
        a_set(&L[35], a_func(atm_F31, 0));
        a_lin = 2097181;
        a_name(L[35], 1);
        if ((st = a_chk_store(L[35], 1)) != A_OK) goto CL_1;
        a_mov(&atm_G_main_rect_vs_rect, &L[35]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 34 "main.atm"
        a_lin = 2097186;
        if ((st = a_index(&L[37], atm_G_main_sdl, atm_K[16])) != A_OK) goto CL_1;
        if ((st = a_idiv(&L[38], atm_G_main_H, a_int((AInt)15ULL))) != A_OK) goto CL_1;
        a_pushc(atm_K[43]);
        a_pushm(&L[38]);
        n3 = 2;
        {
            int b = a_top - n3;
            a_lin = 2097186;
            if ((st = a_call(L[37], b)) != A_OK) goto CL_1;
            n2 = a_top - b;
        }
        a_clr(&L[37]);
        {
            int b = a_top - n2;
            a_lin = 2097186;
            if ((st = a_call(atm_g_assert, b)) != A_OK) goto CL_1;
            a_ret1(&L[36], b);
        }
        a_lin = 2097186;
        a_mov(&atm_G_main_FNT, &L[36]);
        if ((st = a_pin(&atm_G_main_FNT)) != A_OK) goto CL_1;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 36 "main.atm"
        a_lin = 2097188;
        a_set(&L[39], a_tab());
        if ((st = a_pin(&L[39])) != A_OK) goto CL_1;
        if ((st = a_index(&L[41], atm_G_main_sdl, atm_K[21])) != A_OK) goto CL_1;
        a_pushc(atm_K[45]);
        n5 = 1;
        {
            int b = a_top - n5;
            a_lin = 2097189;
            if ((st = a_call(L[41], b)) != A_OK) goto CL_1;
            n4 = a_top - b;
        }
        a_clr(&L[41]);
        {
            int b = a_top - n4;
            a_lin = 2097189;
            if ((st = a_call(atm_g_assert, b)) != A_OK) goto CL_1;
            a_ret1(&L[40], b);
        }
        a_born(L[39], atm_K[44]);
        a_born(L[39], L[40]);
        if ((st = a_setindex(L[39], atm_K[44], L[40])) != A_OK) goto CL_1;
        a_clr(&L[40]);
        if ((st = a_index(&L[43], atm_G_main_sdl, atm_K[21])) != A_OK) goto CL_1;
        a_pushc(atm_K[47]);
        n7 = 1;
        {
            int b = a_top - n7;
            a_lin = 2097190;
            if ((st = a_call(L[43], b)) != A_OK) goto CL_1;
            n6 = a_top - b;
        }
        a_clr(&L[43]);
        {
            int b = a_top - n6;
            a_lin = 2097190;
            if ((st = a_call(atm_g_assert, b)) != A_OK) goto CL_1;
            a_ret1(&L[42], b);
        }
        a_born(L[39], atm_K[46]);
        a_born(L[39], L[42]);
        if ((st = a_setindex(L[39], atm_K[46], L[42])) != A_OK) goto CL_1;
        a_clr(&L[42]);
        if ((st = a_index(&L[45], atm_G_main_sdl, atm_K[21])) != A_OK) goto CL_1;
        a_pushc(atm_K[48]);
        n9 = 1;
        {
            int b = a_top - n9;
            a_lin = 2097191;
            if ((st = a_call(L[45], b)) != A_OK) goto CL_1;
            n8 = a_top - b;
        }
        a_clr(&L[45]);
        {
            int b = a_top - n8;
            a_lin = 2097191;
            if ((st = a_call(atm_g_assert, b)) != A_OK) goto CL_1;
            a_ret1(&L[44], b);
        }
        a_born(L[39], atm_K[35]);
        a_born(L[39], L[44]);
        if ((st = a_setindex(L[39], atm_K[35], L[44])) != A_OK) goto CL_1;
        a_clr(&L[44]);
        if ((st = a_index(&L[47], atm_G_main_sdl, atm_K[21])) != A_OK) goto CL_1;
        a_pushc(atm_K[50]);
        n11 = 1;
        {
            int b = a_top - n11;
            a_lin = 2097192;
            if ((st = a_call(L[47], b)) != A_OK) goto CL_1;
            n10 = a_top - b;
        }
        a_clr(&L[47]);
        {
            int b = a_top - n10;
            a_lin = 2097192;
            if ((st = a_call(atm_g_assert, b)) != A_OK) goto CL_1;
            a_ret1(&L[46], b);
        }
        a_born(L[39], atm_K[49]);
        a_born(L[39], L[46]);
        if ((st = a_setindex(L[39], atm_K[49], L[46])) != A_OK) goto CL_1;
        a_clr(&L[46]);
        a_lin = 2097188;
        a_mov(&atm_G_main_SND, &L[39]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 44 "main.atm"
        a_lin = 2097196;
        a_set(&L[48], a_func(atm_F32, 0));
        a_lin = 2097196;
        a_name(L[48], 1);
        if ((st = a_chk_store(L[48], 1)) != A_OK) goto CL_1;
        a_mov(&atm_G_main_write, &L[48]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 49 "main.atm"
        a_lin = 2097201;
        a_cpy(&L[49], a_tab_get(A_TAB_OF(L[0]), a_int(0)));
        a_lin = 2097201;
        a_mov(&atm_G_main_SEED, &L[49]);
        a_name(atm_G_main_SEED, 1);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 50 "main.atm"
        a_lin = 2097202;
        if ((st = a_index(&L[50], atm_g_math, atm_K[51])) != A_OK) goto CL_1;
        a_pushc(atm_G_main_SEED);
        n13 = 1;
        {
            int b = a_top - n13;
            a_lin = 2097202;
            if ((st = a_call(atm_g_tonumber, b)) != A_OK) goto CL_1;
            a_ret1(&L[52], b);
        }
        a_mov(&L[51], &L[52]);
        if (!a_truthy(L[51])) {
            if ((st = a_index(&L[54], atm_g_os, atm_K[52])) != A_OK) goto CL_1;
            n14 = 0;
            {
                int b = a_top - n14;
                a_lin = 2097202;
                if ((st = a_call(L[54], b)) != A_OK) goto CL_1;
                a_ret1(&L[53], b);
            }
            a_clr(&L[54]);
            a_mov(&L[51], &L[53]);
        }
        a_pushm(&L[51]);
        n12 = 1;
        {
            int b = a_top - n12;
            a_lin = 2097202;
            if ((st = a_call(L[50], b)) != A_OK) goto CL_1;
            a_settop(b);
        }
        a_clr(&L[50]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 52 "main.atm"
        a_lin = 2097204;
        a_lin = 2097204;
        a_set(&L[55], a_task(&atm_M_ts_atm, 0));
        if ((st = a_spawn_mod(&L[56], L[55], a_top)) != A_OK) goto CL_1;
        a_clr(&L[55]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 53 "main.atm"
        a_lin = 2097205;
        a_lin = 2097205;
        a_set(&L[57], a_task(&atm_M_battle_atm, 0));
        if ((st = a_spawn_mod(&L[58], L[57], a_top)) != A_OK) goto CL_1;
        a_clr(&L[57]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 57 "main.atm"
        a_lin = 2097209;
        a_lin = 2097209;
        if ((st = a_trail_spawn(t, 1)) != A_OK) goto CL_1;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 69 "main.atm"
        a_lin = 2097221;
        a_set(&L[67], a_tab());
        a_born(L[67], atm_K[54]);
        a_born(L[67], a_int((AInt)0ULL));
        if ((st = a_setindex(L[67], atm_K[54], a_int((AInt)0ULL))) != A_OK) goto CL_1;
        a_born(L[67], atm_K[55]);
        a_born(L[67], a_int((AInt)0ULL));
        if ((st = a_setindex(L[67], atm_K[55], a_int((AInt)0ULL))) != A_OK) goto CL_1;
        a_lin = 2097221;
        a_mov(&atm_G_main_points, &L[67]);
        a_name(atm_G_main_points, 1);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 71 "main.atm"
        a_lin = 2097223;
        a_lin = 2097223;
        if ((st = a_trail_spawn(t, 2)) != A_OK) goto CL_1;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 94 "main.atm"
        a_lin = 2097246;
        while (1) {
            {
                a_depth = D + 1;
#line 96 "main.atm"
                a_lin = 2097248;
                {
                    a_depth = D + 2;
                    a_lin = 2097248;
                    if ((st = a_trail_spawn(t, 3)) != A_OK) goto CL_7;
                    a_lin = 2097248;
                    if ((st = a_trail_spawn(t, 4)) != A_OK) goto CL_7;
                    st = a_await_val(tr, a_bool(0));
                    if (st == A_AWAIT) {
                        tr->pc = 1;
                        return A_AWAIT;
AW_1:
                        base = a_top;
                        a_lin = 2097248;
                        a_depth = D + 2;
                        st = a_resumed(tr, k);
                    }
                    if (st != A_OK) goto CL_7;
                    a_pay_clear();
CL_7: A_UNUSED;
                    a_depth = D + 2;
LW_2: ;
                    if (a_trail_end(tr, 3, &st, base)) {
                        a_trail_doom(t, 4);
                        tr->pc = 2;
                        return A_AWAIT;
AW_2:
                        base = a_top;
                        a_lin = 2097248;
                        a_depth = D + 2;
                        st = a_pin_resumed(tr);
                        goto LW_2;
                    }
LW_3: ;
                    if (a_trail_end(tr, 4, &st, base)) {
                        tr->pc = 3;
                        return A_AWAIT;
AW_3:
                        base = a_top;
                        a_lin = 2097248;
                        a_depth = D + 2;
                        st = a_pin_resumed(tr);
                        goto LW_3;
                    }
                    a_unname(&L[84], 1, D + 2);
                    a_clrs(&L[82], 6);
                    a_depth = D + 1;
                    if (a_ndrop) st = a_drop_flush(st);
                    if (st==A_JOIN && a_join_key==&L[81]) {
                        st = A_OK;
                        a_settop(base);
                        a_pay_clear();
                        goto LE_6;
                    }
                    if (st != A_OK) {
                        a_settop(base);
                        goto CL_5;
                    }
                }
LE_6: ;
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_5;
#line 114 "main.atm"
                a_lin = 2097266;
                if ((st = a_index(&L[88], atm_G_main_sdl, atm_K[22])) != A_OK) goto CL_5;
                if ((st = a_index(&L[89], atm_G_main_SND, atm_K[49])) != A_OK) goto CL_5;
                a_pushm(&L[89]);
                n15 = 1;
                {
                    int b = a_top - n15;
                    a_lin = 2097266;
                    if ((st = a_call(L[88], b)) != A_OK) goto CL_5;
                    a_settop(b);
                }
                a_clr(&L[88]);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_5;
#line 117 "main.atm"
                a_lin = 2097269;
                a_cpy(&L[91], atm_G_battle_atm_Battle);
                n16 = 0;
                a_lin = 2097269;
                if ((st = a_spawn_pin(&L[92], L[91], a_top-n16)) != A_OK) goto CL_5;
                a_clr(&L[91]);
                a_mov(&L[90], &L[92]);
                a_lin = 2097269;
                a_mov(&L[93], &L[90]);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_5;
#line 123 "main.atm"
                a_lin = 2097275;
                a_lin = 2097275;
                if ((st = a_trail_spawn(t, 7)) != A_OK) goto CL_5;
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_5;
#line 144 "main.atm"
                a_lin = 2097296;
                a_lin = 2097296;
                st = a_await_val(tr, L[93]);
                if (st == A_AWAIT) {
                    tr->pc = 4;
                    return A_AWAIT;
AW_4:
                    base = a_top;
                    a_lin = 2097296;
                    a_depth = D + 1;
                    st = a_resumed(tr, k);
                }
                if (st != A_OK) goto CL_5;
                a_pay_take(&L[115], 0);
                a_pay_clear();
                a_lin = 2097296;
                a_mov(&L[114], &L[115]);
                a_name(L[114], D + 1);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_5;
#line 145 "main.atm"
                a_lin = 2097297;
                if ((st = a_index(&L[116], atm_G_main_points, L[114])) != A_OK) goto CL_5;
                if ((st = a_add(&L[117], L[116], a_int((AInt)1ULL))) != A_OK) goto CL_5;
                a_clr(&L[116]);
                if ((st = a_setindex(atm_G_main_points, L[114], L[117])) != A_OK) goto CL_5;
                a_clr(&L[117]);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_5;
#line 146 "main.atm"
                a_lin = 2097298;
                a_lin = 2097298;
                st = a_await_val(tr, a_int((AInt)1000000));
                if (st == A_AWAIT) {
                    tr->pc = 5;
                    return A_AWAIT;
AW_5:
                    base = a_top;
                    a_lin = 2097298;
                    a_depth = D + 1;
                    st = a_resumed(tr, k);
                }
                if (st != A_OK) goto CL_5;
                a_pay_clear();
CL_5: A_UNUSED;
                a_depth = D + 1;
                st = a_blk_xfer(st, NULL, 0);
LW_6: ;
                if (a_conf_end(tr, &st, base)) {
                    a_pin_doom(&L[93]);
                    a_trail_doom(t, 7);
                    tr->pc = 6;
                    return A_AWAIT;
AW_6:
                    base = a_top;
                    a_lin = 2097298;
                    a_depth = D + 1;
                    st = a_pin_resumed(tr);
                    goto LW_6;
                }
LW_7: ;
                if (a_trail_end(tr, 7, &st, base)) {
                    a_pin_doom(&L[93]);
                    tr->pc = 7;
                    return A_AWAIT;
AW_7:
                    base = a_top;
                    a_lin = 2097298;
                    a_depth = D + 1;
                    st = a_pin_resumed(tr);
                    goto LW_7;
                }
LW_8: ;
                if (a_pin_end(tr, &L[93], &st, base)) {
                    tr->pc = 8;
                    return A_AWAIT;
AW_8:
                    base = a_top;
                    a_lin = 2097298;
                    a_depth = D + 1;
                    st = a_pin_resumed(tr);
                    goto LW_8;
                }
                a_pin_clr(&L[93]);
                a_unname(&L[84], 1, D + 1);
                a_unname(&L[93], 1, D + 1);
                a_unname(&L[99], 1, D + 1);
                a_unname(&L[101], 3, D + 1);
                a_unname(&L[114], 1, D + 1);
                a_clrs(&L[81], 37);
                a_depth = D + 0;
                if (a_ndrop) st = a_drop_flush(st);
                if (st == A_BREAK) {
                    st = A_OK;
                    a_settop(base);
                    a_pay_clear();
                    goto LE_3;
                }
                if (st == A_SKIP) {
                    st = A_OK;
                    a_settop(base);
                    goto LE_4;
                }
                if (st != A_OK) {
                    a_settop(base);
                    goto CL_1;
                }
            }
LE_4: ;
        }
LE_3: ;
CL_1: A_UNUSED;
        a_depth = D + 0;
        st = a_blk_xfer(st, NULL, 0);
LW_9: ;
        if (a_conf_end(tr, &st, base)) {
            a_orph_doom(tr);
            a_pin_doom(&atm_G_main_sdl);
            a_pin_doom(&atm_G_main_FNT);
            a_pin_doom(&atm_G_main_SND);
            a_pin_doom(&L[56]);
            a_pin_doom(&L[58]);
            a_trail_doom(t, 1);
            a_trail_doom(t, 2);
            tr->pc = 9;
            return A_AWAIT;
AW_9:
            base = a_top;
            a_lin = 2097298;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_9;
        }
LW_10: ;
        if (a_trail_end(tr, 2, &st, base)) {
            a_orph_doom(tr);
            a_pin_doom(&atm_G_main_sdl);
            a_pin_doom(&atm_G_main_FNT);
            a_pin_doom(&atm_G_main_SND);
            a_pin_doom(&L[56]);
            a_pin_doom(&L[58]);
            a_trail_doom(t, 1);
            tr->pc = 10;
            return A_AWAIT;
AW_10:
            base = a_top;
            a_lin = 2097298;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_10;
        }
LW_11: ;
        if (a_trail_end(tr, 1, &st, base)) {
            a_orph_doom(tr);
            a_pin_doom(&atm_G_main_sdl);
            a_pin_doom(&atm_G_main_FNT);
            a_pin_doom(&atm_G_main_SND);
            a_pin_doom(&L[56]);
            a_pin_doom(&L[58]);
            tr->pc = 11;
            return A_AWAIT;
AW_11:
            base = a_top;
            a_lin = 2097298;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_11;
        }
LW_12: ;
        if (a_pin_end(tr, &L[58], &st, base)) {
            a_orph_doom(tr);
            a_pin_doom(&atm_G_main_sdl);
            a_pin_doom(&atm_G_main_FNT);
            a_pin_doom(&atm_G_main_SND);
            a_pin_doom(&L[56]);
            tr->pc = 12;
            return A_AWAIT;
AW_12:
            base = a_top;
            a_lin = 2097298;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_12;
        }
LW_13: ;
        if (a_pin_end(tr, &L[56], &st, base)) {
            a_orph_doom(tr);
            a_pin_doom(&atm_G_main_sdl);
            a_pin_doom(&atm_G_main_FNT);
            a_pin_doom(&atm_G_main_SND);
            tr->pc = 13;
            return A_AWAIT;
AW_13:
            base = a_top;
            a_lin = 2097298;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_13;
        }
LW_14: ;
        if (a_pin_end(tr, &atm_G_main_SND, &st, base)) {
            a_orph_doom(tr);
            a_pin_doom(&atm_G_main_sdl);
            a_pin_doom(&atm_G_main_FNT);
            tr->pc = 14;
            return A_AWAIT;
AW_14:
            base = a_top;
            a_lin = 2097298;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_14;
        }
LW_15: ;
        if (a_pin_end(tr, &atm_G_main_FNT, &st, base)) {
            a_orph_doom(tr);
            a_pin_doom(&atm_G_main_sdl);
            tr->pc = 15;
            return A_AWAIT;
AW_15:
            base = a_top;
            a_lin = 2097298;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_15;
        }
LW_16: ;
        if (a_pin_end(tr, &atm_G_main_sdl, &st, base)) {
            a_orph_doom(tr);
            tr->pc = 16;
            return A_AWAIT;
AW_16:
            base = a_top;
            a_lin = 2097298;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_16;
        }
LW_17: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 17;
            return A_AWAIT;
AW_17:
            base = a_top;
            a_lin = 2097298;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_17;
        }
        a_pin_clr(&L[58]);
        a_pin_clr(&L[56]);
        a_pin_clr(&atm_G_main_SND);
        a_pin_clr(&atm_G_main_FNT);
        a_pin_clr(&atm_G_main_sdl);
        a_unname(&L[62], 1, D + 0);
        a_unname(&L[64], 2, D + 0);
        a_unname(&L[69], 1, D + 0);
        a_unname(&L[72], 1, D + 0);
        a_unname(&L[84], 1, D + 0);
        a_unname(&L[93], 1, D + 0);
        a_unname(&L[99], 1, D + 0);
        a_unname(&L[101], 3, D + 0);
        a_unname(&L[114], 1, D + 0);
        a_clrs(&L[1], 117);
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
    { atm_T0, -1, 1, -1, 0 },
    { atm_T0_1, 0, -1, 2, 1 },
    { atm_T0_2, 0, -1, 3, 1 },
    { atm_T0_3, 0, -1, 4, 3 },
    { atm_T0_4, 0, 5, 7, 3 },
    { atm_T0_5, 4, -1, 6, 6 },
    { atm_T0_6, 4, -1, -1, 6 },
    { atm_T0_7, 0, 8, -1, 2 },
    { atm_T0_8, 7, -1, -1, 4 },
};
static const AProto atm_P0 = { 118, 0, 1, 9, atm_P0_T };

void atm_U_main_free (int consts) {
    if (consts) {
        a_clrs(atm_K, 61);
        return;
    }
    a_clr(&atm_G_main_points);
    a_clr(&atm_G_main_SEED);
    a_clr(&atm_G_main_SND);
    a_clr(&atm_G_main_FNT);
    a_clr(&atm_G_main_H);
    a_clr(&atm_G_main_W);
    a_clr(&atm_G_main_sdl);
    a_clr(&atm_G_main_write);
    a_clr(&atm_G_main_rect_vs_rect);
    a_clr(&atm_G_main_PP);
}

void atm_U_ts_atm_init (void);
void atm_U_ts_atm_free (int consts);
void atm_U_battle_atm_init (void);
void atm_U_battle_atm_free (int consts);

AStatus atm_main (void) {
    atm_U_main_init();
    atm_U_ts_atm_init();
    atm_U_battle_atm_init();
    return a_main(&atm_P0);
}

void atm_free (void) {
    atm_U_battle_atm_free(0);
    atm_U_ts_atm_free(0);
    atm_U_main_free(0);
    atm_env_quit();
    atm_U_battle_atm_free(1);
    atm_U_ts_atm_free(1);
    atm_U_main_free(1);
}

/*
 * vid_set_mode サンプル (KallistiOS / Dreamcast)
 *
 * vid_set_mode(解像度, ピクセルモード) で画面モードを切り替え、
 * 各モードでカラーバーとグラデーションを描画します。
 *
 * 操作:
 *   A      : 解像度を切り替え (320x240 / 640x480 / 768x480)
 *   X      : ピクセルモードを切り替え (RGB555 / RGB565 / RGB0888)
 *   Y      : 自動切り替え ON/OFF (初期値 ON, 約4秒ごと)
 *   START  : 終了
 */

#include <kos.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct {
    int         dm;
    const char *name;
} res_entry_t;

typedef struct {
    vid_pixel_mode_t pm;
    const char      *name;
} pm_entry_t;

/* 汎用 DM_* を渡すと、KOS がケーブル種別 (VGA/NTSC/PAL) に応じて
   実際のモードを選んでくれます */
static const res_entry_t resolutions[] = {
    { DM_320x240, "320x240" },
    { DM_640x480, "640x480" },
    { DM_768x480, "768x480" },
};

/* PM_RGB888P (24bit パック) は bfont が未対応なので除外 */
static const pm_entry_t pixel_modes[] = {
    { PM_RGB555,  "RGB555 (15bit)" },
    { PM_RGB565,  "RGB565 (16bit)" },
    { PM_RGB0888, "RGB0888 (32bit)" },
};

#define NUM_RES (sizeof(resolutions) / sizeof(resolutions[0]))
#define NUM_PM  (sizeof(pixel_modes) / sizeof(pixel_modes[0]))

/* 8bit RGB を現在のピクセルモードの値に変換 */
static uint32_t pack_color(uint8_t r, uint8_t g, uint8_t b) {
    switch(vid_mode->pm) {
        case PM_RGB555:
            return ((r >> 3) << 10) | ((g >> 3) << 5) | (b >> 3);
        case PM_RGB565:
            return ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3);
        default: /* PM_RGB0888 */
            return (r << 16) | (g << 8) | b;
    }
}

static inline void put_pixel(int x, int y, uint32_t c) {
    if(vid_mode->pm == PM_RGB0888)
        vram_l[y * vid_mode->width + x] = c;
    else
        vram_s[y * vid_mode->width + x] = (uint16_t)c;
}

static void fill_rect(int x0, int y0, int w, int h, uint32_t c) {
    for(int y = y0; y < y0 + h; y++)
        for(int x = x0; x < x0 + w; x++)
            put_pixel(x, y, c);
}

static void draw_screen(size_t ri, size_t pi, bool auto_mode) {
    int w = vid_mode->width;
    int h = vid_mode->height;

    vid_clear(0, 0, 0);

    /* 上半分: 8色のカラーバー */
    static const uint8_t bars[8][3] = {
        {255,255,255}, {255,255,0}, {0,255,255}, {0,255,0},
        {255,0,255},   {255,0,0},   {0,0,255},   {0,0,0},
    };
    int bar_h = h / 2;
    for(int i = 0; i < 8; i++) {
        int x0 = w * i / 8;
        int x1 = w * (i + 1) / 8;
        fill_rect(x0, 0, x1 - x0, bar_h, pack_color(bars[i][0], bars[i][1], bars[i][2]));
    }

    /* 下半分: R/G/B のグラデーション (ビット深度の違いが見える) */
    int grad_h = (h - bar_h) / 4;
    for(int x = 0; x < w; x++) {
        uint8_t v = (uint8_t)(x * 255 / (w - 1));
        uint32_t cr = pack_color(v, 0, 0);
        uint32_t cg = pack_color(0, v, 0);
        uint32_t cb = pack_color(0, 0, v);
        uint32_t cw = pack_color(v, v, v);
        for(int y = 0; y < grad_h; y++) {
            put_pixel(x, bar_h + y,              cr);
            put_pixel(x, bar_h + grad_h + y,     cg);
            put_pixel(x, bar_h + grad_h * 2 + y, cb);
            put_pixel(x, bar_h + grad_h * 3 + y, cw);
        }
    }

    /* 画面外枠 (解像度の端が分かるように) */
    uint32_t frame = pack_color(255, 128, 0);
    for(int x = 0; x < w; x++) { put_pixel(x, 0, frame); put_pixel(x, h - 1, frame); }
    for(int y = 0; y < h; y++) { put_pixel(0, y, frame); put_pixel(w - 1, y, frame); }

    /* 文字表示 (BIOSフォント 12x24) */
    bfont_set_foreground_color(pack_color(255, 255, 255));
    bfont_set_background_color(pack_color(0, 0, 64));
    bfont_draw_str_vram_fmt(8, 8,  true, "vid_set_mode sample");
    bfont_draw_str_vram_fmt(8, 36, true, "%s  %dx%d", resolutions[ri].name, w, h);
    bfont_draw_str_vram_fmt(8, 64, true, "%s", pixel_modes[pi].name);
    if(h >= 300) {
        bfont_draw_str_vram_fmt(8, 92,  true, "A:Res X:Pixel Y:Auto(%s)", auto_mode ? "ON" : "OFF");
        bfont_draw_str_vram_fmt(8, 120, true, "START:Exit");
    }
    else {
        bfont_draw_str_vram_fmt(8, 92, true, "A/X/Y Auto:%s", auto_mode ? "ON" : "OFF");
    }
}

static void apply_mode(size_t ri, size_t pi, bool auto_mode) {
    /* ここがサンプルの主役 */
    vid_set_mode(resolutions[ri].dm, pixel_modes[pi].pm);

    printf("vid_set_mode(%s, %s) -> %dx%d\n",
           resolutions[ri].name, pixel_modes[pi].name,
           vid_mode->width, vid_mode->height);

    draw_screen(ri, pi, auto_mode);
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;

    size_t ri = 0, pi = 1;    /* 320x240 / RGB565 から開始 */
    bool auto_mode = true;
    uint32_t prev_buttons = 0;
    int frames = 0;
    const int AUTO_FRAMES = 60 * 4;
    int step = 0;

    apply_mode(ri, pi, auto_mode);

    for(;;) {
        vid_waitvbl();

        uint32_t buttons = 0;
        maple_device_t *cont = maple_enum_type(0, MAPLE_FUNC_CONTROLLER);
        if(cont) {
            cont_state_t *st = (cont_state_t *)maple_dev_status(cont);
            if(st)
                buttons = st->buttons;
        }
        uint32_t pressed = buttons & ~prev_buttons;
        prev_buttons = buttons;

        if(pressed & CONT_START)
            break;

        bool changed = false;
        if(pressed & CONT_A) { ri = (ri + 1) % NUM_RES; changed = true; }
        if(pressed & CONT_X) { pi = (pi + 1) % NUM_PM;  changed = true; }
        if(pressed & CONT_Y) { auto_mode = !auto_mode;  changed = true; }

        if(auto_mode && ++frames >= AUTO_FRAMES) {
            /* 全組み合わせ (3x3) を順に巡回 */
            step = (step + 1) % (NUM_RES * NUM_PM);
            ri = step % NUM_RES;
            pi = step / NUM_RES;
            changed = true;
        }

        if(changed) {
            frames = 0;
            apply_mode(ri, pi, auto_mode);
        }
    }

    /* 終了前にデフォルトモードへ戻す */
    vid_set_mode(DM_640x480, PM_RGB565);
    vid_clear(0, 0, 0);
    return 0;
}

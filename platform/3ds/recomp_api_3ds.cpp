// The Goemon-specific host functions (patches/syms.ld) for the 3DS. The
// desktop versions in src/game/recomp_api.cpp read the launcher's
// configuration; here the values are fixed or come from the 3DS settings
// (main_3ds.cpp, goemon_settings.h).
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>

#include "recomp.h"
#include "librecomp/helpers.hpp"
#include "librecomp/overlays.hpp"
#include "ultramodern/ultramodern.hpp"
#include "recomp3ds.h"
#include "rt64_3ds.h"
#include "goemon_settings.h"

namespace {

// The top screen, the "window" the desktop's aspect ratio options see.
constexpr int kScreenWidth = 400;
constexpr int kScreenHeight = 240;
constexpr float kScreenAspect = (float)kScreenWidth / (float)kScreenHeight;

// goemon64::CameraInvertMode: 0 none, 1 X, 2 Y, 3 both.
void return_axes(uint8_t* rdram, recomp_context* ctx, int invert_mode) {
    s32* x_out = _arg<0, s32*>(rdram, ctx);
    s32* y_out = _arg<1, s32*>(rdram, ctx);
    *x_out = (invert_mode & 1) != 0;
    *y_out = (invert_mode & 2) != 0;
}

}   // namespace

// The desktop's options, in its units, set from the 3DS settings menu.
// Defaults as on the desktop (src/game/config.cpp, src/ui/ui_config.cpp).
int g_goemon_bgm_volume = 100;
int g_goemon_se_volume = 100;
int g_goemon_sky_3d = 1;
int g_goemon_camera_invert = 0;
int g_goemon_first_person_invert = 3;

// The host functions below that only the Majora's Mask template used
// (targeting, autosave, recomp_get_inverted_axes): no Goemon patch calls
// them. They stay for the symbol table (patches/syms.ld) and answer with
// the desktop's defaults.
constexpr s32 kTargetingSwitch = 0;
constexpr int kInvertY = 2;

// The desktop polls its input devices here; the 3DS reads the buttons when
// the game reads the controller.
extern "C" void recomp_update_inputs(uint8_t* rdram, recomp_context* ctx) {
    (void)rdram; (void)ctx;
}

extern "C" void recomp_puts(uint8_t* rdram, recomp_context* ctx) {
    PTR(char) cur_str = _arg<0, PTR(char)>(rdram, ctx);
    u32 length = _arg<1, u32>(rdram, ctx);
    for (u32 i = 0; i < length; i++) {
        fputc(MEM_B(i, (gpr)cur_str), stderr);
    }
}

extern "C" void recomp_exit(uint8_t* rdram, recomp_context* ctx) {
    (void)rdram; (void)ctx;
    ultramodern::quit();
}

extern "C" void recomp_get_gyro_deltas(uint8_t* rdram, recomp_context* ctx) {
    float* x_out = _arg<0, float*>(rdram, ctx);
    float* y_out = _arg<1, float*>(rdram, ctx);
    *x_out = 0.0f; *y_out = 0.0f;
}

extern "C" void recomp_get_mouse_deltas(uint8_t* rdram, recomp_context* ctx) {
    float* x_out = _arg<0, float*>(rdram, ctx);
    float* y_out = _arg<1, float*>(rdram, ctx);
    *x_out = 0.0f; *y_out = 0.0f;
}

extern "C" void recomp_powf(uint8_t* rdram, recomp_context* ctx) {
    float a = _arg<0, float>(rdram, ctx);
    float b = ctx->f14.fl;
    _return(ctx, std::pow(a, b));
}

extern "C" void recomp_get_target_framerate(uint8_t* rdram, recomp_context* ctx) {
    int frame_divisor = _arg<0, u32>(rdram, ctx);
    _return(ctx, ultramodern::get_target_framerate(60 / frame_divisor));
}

extern "C" void recomp_get_window_resolution(uint8_t* rdram, recomp_context* ctx) {
    gpr width_out = _arg<0, PTR(u32)>(rdram, ctx);
    gpr height_out = _arg<1, PTR(u32)>(rdram, ctx);
    MEM_W(0, width_out) = kScreenWidth;
    MEM_W(0, height_out) = kScreenHeight;
}

// The desktop's Expand option (its default): the window's shape, never
// narrower than the game's.
extern "C" void recomp_get_target_aspect_ratio(uint8_t* rdram, recomp_context* ctx) {
    float original = _arg<0, float>(rdram, ctx);
    _return(ctx, std::max(kScreenAspect, original));
}

extern "C" void recomp_get_targeting_mode(uint8_t* rdram, recomp_context* ctx) {
    (void)rdram;
    _return<s32>(ctx, kTargetingSwitch);
}

// The game's volumes are scaled by these factors (1.0 = unchanged).
extern "C" void recomp_get_bgm_volume(uint8_t* rdram, recomp_context* ctx) {
    (void)rdram;
    _return(ctx, (float)g_goemon_bgm_volume / 100.0f);
}

// The sky cylinder or the game's flat scroll (patches/background.c, the Sky row).
extern "C" void recomp_get_sky_3d(uint8_t* rdram, recomp_context* ctx) {
    (void)rdram;
    _return(ctx, static_cast<s32>(g_goemon_sky_3d != 0 ? 1 : 0));
}

extern "C" void recomp_get_se_volume(uint8_t* rdram, recomp_context* ctx) {
    (void)rdram;
    _return(ctx, (float)g_goemon_se_volume / 100.0f);
}

extern "C" void recomp_time_us(uint8_t* rdram, recomp_context* ctx) {
    (void)rdram;
    _return(ctx, static_cast<u32>(std::chrono::duration_cast<std::chrono::microseconds>(ultramodern::time_since_start()).count()));
}

extern "C" void recomp_get_autosave_enabled(uint8_t* rdram, recomp_context* ctx) {
    (void)rdram;
    _return<s32>(ctx, 1);   // on
}

extern "C" void recomp_load_overlays(uint8_t* rdram, recomp_context* ctx) {
    u32 rom = _arg<0, u32>(rdram, ctx);
    PTR(void) ram = _arg<1, PTR(void)>(rdram, ctx);
    u32 size = _arg<2, u32>(rdram, ctx);
    load_overlays(rom, ram, size);
}

extern "C" void recomp_unload_overlays(uint8_t* rdram, recomp_context* ctx) {
    PTR(void) vram_addr = _arg<0, PTR(void)>(rdram, ctx);
    u32 size = _arg<1, u32>(rdram, ctx);
    unload_overlays(vram_addr, size);
}

extern "C" void recomp_high_precision_fb_enabled(uint8_t* rdram, recomp_context* ctx) { (void)rdram; _return(ctx, static_cast<s32>(0)); }
extern "C" void recomp_get_resolution_scale(uint8_t* rdram, recomp_context* ctx) { (void)rdram; _return(ctx, 1.0f); }

extern "C" void recomp_get_inverted_axes(uint8_t* rdram, recomp_context* ctx) { return_axes(rdram, ctx, kInvertY); }
extern "C" void recomp_get_analog_inverted_axes(uint8_t* rdram, recomp_context* ctx) { return_axes(rdram, ctx, g_goemon_camera_invert); }

// The first-person view's stick (mnsg.toml's hooks in func_801D6B80_592A90),
// negated by the Controls page's row: `axis` 0 x, 1 y.
extern "C" float goemon3ds_first_person_stick(float value, int axis) {
    return (g_goemon_first_person_invert & (1 << axis)) ? -value : value;
}

// The analog camera (patches/camera.c): on while the Controls page's C-Stick
// row is on Camera (GameDesc::cstick_camera_analog_x).
extern "C" void recomp_get_analog_cam_enabled(uint8_t* rdram, recomp_context* ctx) {
    (void)rdram;
    _return<s32>(ctx, recomp3ds::cstick_camera_analog() ? 1 : 0);
}

// The HUD on the touch screen (patches/hud_screen.c): the Game page's HUD row.
extern "C" void recomp_get_hud_on_bottom(uint8_t* rdram, recomp_context* ctx) {
    (void)rdram;
    _return<s32>(ctx, recomp3ds::hud_on_bottom() ? 1 : 0);
}

// patches/hud_backdrop.c: the touch-screen HUD's backdrop (the pause
// screen's blue diamonds) made the touch screen's picture, as the patch drew
// it before in 30 rectangles: its 16x16 RGBA16 tile repeated from the top
// left, each 8-line band multiplied by its level (0..255), opaque.
extern "C" void recomp_set_hud_backdrop(uint8_t* rdram, recomp_context* ctx) {
    static uint16_t picture[320 * 240];
    const gpr tile = ctx->r4, levels = ctx->r5;
    for (uint32_t y = 0; y < 240; y++) {
        const uint32_t level = MEM_BU((int32_t)(y / 8), levels);
        for (uint32_t x = 0; x < 320; x++) {
            const uint16_t c = MEM_HU((int32_t)(((y & 15) * 16 + (x & 15)) * 2), tile);    // RGBA5551
            const uint32_t r5 = c >> 11, g5 = (c >> 6) & 31, b5 = (c >> 1) & 31;
            const uint32_t r = (((r5 << 3) | (r5 >> 2)) * level + 127) / 255;
            const uint32_t g = (((g5 << 3) | (g5 >> 2)) * level + 127) / 255;
            const uint32_t b = (((b5 << 3) | (b5 >> 2)) * level + 127) / 255;
            picture[y * 320 + x] = (uint16_t)(((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3));
        }
    }
    rt64_3ds::set_bottom_background(picture);
}

// The analog camera's stick: the C-Stick, with the C-Stick deadzone of the
// Controls page.
extern "C" void recomp_get_camera_inputs(uint8_t* rdram, recomp_context* ctx) {
    float* x_out = _arg<0, float*>(rdram, ctx);
    float* y_out = _arg<1, float*>(rdram, ctx);
    recomp3ds::input_get_right_stick(x_out, y_out);
}

// Set by the game while the analog camera may turn: the C-Stick then stops
// pressing C buttons (the desktop drops the right stick's button bindings).
extern "C" void recomp_set_right_analog_suppressed(uint8_t* rdram, recomp_context* ctx) {
    recomp3ds::input_set_cstick_buttons(_arg<0, s32>(rdram, ctx) == 0);
}

// The desktop runs its UI's queued callbacks here (patches/main.c, every
// frame); the 3DS has none.
extern "C" void recomp_run_ui_callbacks(uint8_t* rdram, recomp_context* ctx) {
    (void)rdram; (void)ctx;
}

// The ending's sepia photos (mnsg.toml's hooks). The game makes each one from
// the frame it has just drawn, reading its framebuffer in RDRAM, which the
// renderer never writes: rt64-3ds copies its last frame there first, from the
// frames it keeps while a photo may come. `what`: 0 the first call of the
// ending director's update (func_8020D2A0, its object in a0; it takes the
// last scene's full-screen photo in state 23), 1 the credits' director's (a
// photo beside each name), 2 a photo about to be made from the framebuffer
// in a0 (320x240, RGBA16).
extern "C" void goemon3ds_photo_hook(uint8_t* rdram, void* context, int what) {
    recomp_context* ctx = static_cast<recomp_context*>(context);
    constexpr int kKeepMs = 500;               // renewed every game frame
    constexpr uint32_t kEndingDirector = 0x8021F9CC;
    constexpr uint8_t kLastScene = 23;
    switch (what) {
    case 0: {
        // func_8020D2A0's other callers pass other objects.
        const uint32_t obj = (uint32_t)ctx->r4;
        if (obj < 0x80000000u || obj >= 0x807FFF00u) return;
        if ((uint32_t)MEM_W(0xC, ctx->r4) == kEndingDirector && MEM_BU(0x5C, ctx->r4) == kLastScene) rt64_3ds::keep_frames(kKeepMs);
        break;
    }
    case 1:
        rt64_3ds::keep_frames(kKeepMs);
        break;
    case 2:
        rt64_3ds::read_back_frame(rdram, (uint32_t)ctx->r4, 320, 0, 0, 320, 240);
        break;
    }
}

/*---------------------------------------------------------*\
| RGBController_Ikbc.cpp                                    |
|                                                           |
|   RGBController for ikbc keyboards                        |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include "RGBControllerKeyNames.h"
#include "RGBController_Ikbc.h"

#define NA 0xFFFFFFFF

typedef struct
{
    const unsigned int                      width;
    const unsigned int                      height;
    std::vector<std::vector<unsigned int>>  matrix_map;
    std::vector<std::string>                led_names;
    std::vector<unsigned int>               led_sequence_positions;
} ikbc_layout;

static ikbc_layout ikbc_87s_layout =
{
    18,
    6,
    {
        {   0,  NA,   1,   2,   3,   4,   5,   6,   7,   8,  NA,   9,  10,  11,  12,  13,  14,  15 },
        {  16,  17,  18,  19,  20,  21,  22,  23,  24,  25,  26,  27,  28,  29,  NA,  30,  31,  32 },
        {  33,  NA,  34,  35,  36,  37,  38,  39,  40,  41,  42,  43,  44,  45,  46,  47,  48,  49 },
        {  50,  NA,  51,  52,  53,  54,  55,  56,  57,  58,  59,  60,  61,  NA,  62,  NA,  NA,  NA },
        {  63,  NA,  64,  65,  66,  67,  68,  69,  70,  71,  72,  73,  NA,  74,  NA,  NA,  75,  NA },
        {  76,  77,  78,  NA,  NA,  NA,  79,  NA,  NA,  NA,  80,  81,  NA,  82,  83,  84,  85,  86 }
    },
    {
        // 0
        KEY_EN_ESCAPE,
        KEY_EN_F1,
        KEY_EN_F2,
        KEY_EN_F3,
        KEY_EN_F4,
        KEY_EN_F5,
        KEY_EN_F6,
        KEY_EN_F7,
        KEY_EN_F8,
        KEY_EN_F9,
        // 10
        KEY_EN_F10,
        KEY_EN_F11,
        KEY_EN_F12,
        KEY_EN_PRINT_SCREEN,
        KEY_EN_SCROLL_LOCK,
        KEY_EN_PAUSE_BREAK,
        KEY_EN_BACK_TICK,
        KEY_EN_1,
        KEY_EN_2,
        KEY_EN_3,
        // 20
        KEY_EN_4,
        KEY_EN_5,
        KEY_EN_6,
        KEY_EN_7,
        KEY_EN_8,
        KEY_EN_9,
        KEY_EN_0,
        KEY_EN_MINUS,
        KEY_EN_EQUALS,
        KEY_EN_BACKSPACE,
        // 30
        KEY_EN_INSERT,
        KEY_EN_HOME,
        KEY_EN_PAGE_UP,
        KEY_EN_TAB,
        KEY_EN_Q,
        KEY_EN_W,
        KEY_EN_E,
        KEY_EN_R,
        KEY_EN_T,
        KEY_EN_Y,
        // 40
        KEY_EN_U,
        KEY_EN_I,
        KEY_EN_O,
        KEY_EN_P,
        KEY_EN_LEFT_BRACKET,
        KEY_EN_RIGHT_BRACKET,
        KEY_EN_ANSI_BACK_SLASH,
        KEY_EN_DELETE,
        KEY_EN_END,
        KEY_EN_PAGE_DOWN,
        // 50
        KEY_EN_CAPS_LOCK,
        KEY_EN_A,
        KEY_EN_S,
        KEY_EN_D,
        KEY_EN_F,
        KEY_EN_G,
        KEY_EN_H,
        KEY_EN_J,
        KEY_EN_K,
        KEY_EN_L,
        // 60
        KEY_EN_SEMICOLON,
        KEY_EN_QUOTE,
        KEY_EN_ANSI_ENTER,
        KEY_EN_LEFT_SHIFT,
        KEY_EN_Z,
        KEY_EN_X,
        KEY_EN_C,
        KEY_EN_V,
        KEY_EN_B,
        KEY_EN_N,
        // 70
        KEY_EN_M,
        KEY_EN_COMMA,
        KEY_EN_PERIOD,
        KEY_EN_FORWARD_SLASH,
        KEY_EN_RIGHT_SHIFT,
        KEY_EN_UP_ARROW,
        KEY_EN_LEFT_CONTROL,
        KEY_EN_LEFT_WINDOWS,
        KEY_EN_LEFT_ALT,
        KEY_EN_SPACE,
        // 80
        KEY_EN_RIGHT_ALT,
        KEY_EN_RIGHT_FUNCTION,
        KEY_EN_MENU,
        KEY_EN_RIGHT_CONTROL,
        KEY_EN_LEFT_ARROW,
        KEY_EN_DOWN_ARROW,
        KEY_EN_RIGHT_ARROW,
    },
    {
        15, 14, 13, 12, 11, 10,  9,  8,  7,  6,  5,  4,  3,  2,  1,  0,
        16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32,
        57, 56, 55, 54, 53, 52, 51, 50, 49, 48, 47, 46, 45, 44, 43, 42, 41,
        58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70,
        90, 89, 88, 87, 86, 85, 84, 83, 82, 81, 80, 79, 78,
        91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101
    }
};

typedef struct
{
    std::string     name;
    int             value;
    unsigned int    flags;
} ikbc_effect;

RGBController_Ikbc::RGBController_Ikbc(IkbcController* controller_ptr)
{
    controller  = controller_ptr;

    name        = controller->GetNameString();
    vendor      = "ikbc";
    type        = DEVICE_TYPE_KEYBOARD;
    description = "ikbc Keyboard Device";
    location    = controller->GetDeviceLocation();
    serial      = controller->GetSerialString();

    ikbc_effect ikbc_effects[] =
    {
        { "Direct",             IKBC_MODE_DIRECT,       MODE_FLAG_HAS_PER_LED_COLOR },
        { "Custom",             IKBC_MODE_CUSTOM,       MODE_FLAG_HAS_PER_LED_COLOR },
        { "Off",                IKBC_MODE_OFF,          0 },
        { "Static",             IKBC_MODE_STATIC,       MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_RANDOM_COLOR | MODE_FLAG_HAS_MODE_SPECIFIC_COLOR },
        { "Breathing",          IKBC_MODE_BREATHING,    MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_RANDOM_COLOR | MODE_FLAG_HAS_MODE_SPECIFIC_COLOR },
        { "Spectrum Cycle",     IKBC_MODE_SPECTRUM,     MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
        { "Rainbow Wave",       IKBC_MODE_STREAMER,     MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
        { "Stars",              IKBC_MODE_STARS,        MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
        { "Ripple",             IKBC_MODE_RIPPLE_UD,    MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_RANDOM_COLOR | MODE_FLAG_HAS_MODE_SPECIFIC_COLOR },
        { "Laser",              IKBC_MODE_LASER,        MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_RANDOM_COLOR | MODE_FLAG_HAS_MODE_SPECIFIC_COLOR },
        { "Kaleidoscope",       IKBC_MODE_KALEIDOSCOPE, MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
        { "Cross Stream",       IKBC_MODE_CROSS_STREAM, MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
        { "Shadow",             IKBC_MODE_SHADOW,       MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
        { "Snow Trace",         IKBC_MODE_SNOW_TRACE,   MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_RANDOM_COLOR | MODE_FLAG_HAS_MODE_SPECIFIC_COLOR },
        { "Scroll",             IKBC_MODE_SCROLL,       MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
        { "Snake",              IKBC_MODE_SNAKE,        MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
        { "Tornado",            IKBC_MODE_TORNADO,      MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
        { "Impact",             IKBC_MODE_IMPACT,       MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
        { "Rain",               IKBC_MODE_RAIN,         MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
        { "Windmill",           IKBC_MODE_WINDMILL,     MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
        { "Sine Wave",          IKBC_MODE_SINE_WAVE,    MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
        { "Gallop",             IKBC_MODE_GALLOP,       MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
        { "Crossfire",          IKBC_MODE_CROSSFIRE,    MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
    };

    for(const ikbc_effect& effect : ikbc_effects)
    {
        mode m;
        m.name  = effect.name;
        m.value = effect.value;
        m.flags = effect.flags;

        if(m.flags & MODE_FLAG_HAS_PER_LED_COLOR)
        {
            m.color_mode = MODE_COLORS_PER_LED;
        }
        else if(m.flags & MODE_FLAG_HAS_RANDOM_COLOR)
        {
            m.color_mode = MODE_COLORS_RANDOM;
            m.colors_min = 1;
            m.colors_max = 1;
            m.colors.resize(1, ToRGBColor(255, 255, 255));
        }
        else
        {
            m.color_mode = MODE_COLORS_NONE;
        }

        if(m.flags & MODE_FLAG_HAS_SPEED)
        {
            m.speed_min = IKBC_SPEED_MIN;
            m.speed_max = IKBC_SPEED_MAX;
            m.speed     = 3;
        }

        if(m.flags & MODE_FLAG_HAS_BRIGHTNESS)
        {
            m.brightness_min = IKBC_BRIGHTNESS_MIN;
            m.brightness_max = IKBC_BRIGHTNESS_MAX;
            m.brightness     = IKBC_BRIGHTNESS_MAX;
        }

        modes.push_back(m);
    }

    SetupZones();
}

RGBController_Ikbc::~RGBController_Ikbc()
{
    Shutdown();

    delete controller;
}

void RGBController_Ikbc::SetupZones()
{
    ikbc_layout* keyboard = &ikbc_87s_layout;

    controller->SetLedSequencePositions(keyboard->led_sequence_positions);

    unsigned int zone_size = 0;

    zone z;
    z.name              = ZONE_EN_KEYBOARD;
    z.type              = ZONE_TYPE_MATRIX;
    z.matrix_map.height = keyboard->height;
    z.matrix_map.width  = keyboard->width;
    z.matrix_map.map.resize(keyboard->height * keyboard->width);

    for(unsigned int h = 0; h < keyboard->height; h++)
    {
        for(unsigned int w = 0; w < keyboard->width; w++)
        {
            unsigned int key = keyboard->matrix_map[h][w];
            z.matrix_map.map[h * keyboard->width + w] = key;

            if(key != NA)
            {
                led l;
                l.name = keyboard->led_names[key];
                leds.push_back(l);
                zone_size++;
            }
        }
    }

    z.leds_min   = zone_size;
    z.leds_max   = zone_size;
    z.leds_count = zone_size;

    zones.push_back(z);

    SetupColors();
}

unsigned char RGBController_Ikbc::GetColorIndex(const mode& m)
{
    if(m.color_mode != MODE_COLORS_MODE_SPECIFIC || m.colors.empty())
    {
        return 7;
    }

    static const unsigned char palette[7][3] =
    {
        { 255,   0,   0 },
        { 255, 128,   0 },
        { 255, 255,   0 },
        {   0, 255,   0 },
        {   0, 255, 255 },
        {   0,   0, 255 },
        { 128,   0, 255 },
    };

    int r = RGBGetRValue(m.colors[0]);
    int g = RGBGetGValue(m.colors[0]);
    int b = RGBGetBValue(m.colors[0]);

    unsigned char best_idx = 0;
    int best_dist = 0x7FFFFFFF;

    for(unsigned char i = 0; i < 7; i++)
    {
        int dr = r - palette[i][0];
        int dg = g - palette[i][1];
        int db = b - palette[i][2];
        int dist = dr * dr + dg * dg + db * db;
        if(dist < best_dist)
        {
            best_dist = dist;
            best_idx  = i;
        }
    }

    return best_idx;
}

void RGBController_Ikbc::DeviceUpdateLEDs()
{
    if(modes[active_mode].value == IKBC_MODE_DIRECT)
    {
        controller->SetDirectLEDs(colors);
    }
    else if(modes[active_mode].value == IKBC_MODE_CUSTOM)
    {
        controller->SetCustomLEDs(colors);
    }
}

void RGBController_Ikbc::DeviceUpdateZoneLEDs(int /*zone*/)
{
    DeviceUpdateLEDs();
}

void RGBController_Ikbc::DeviceUpdateSingleLED(int /*led*/)
{
    DeviceUpdateLEDs();
}

void RGBController_Ikbc::DeviceUpdateMode()
{
    const mode& m = modes[active_mode];

    if(m.value == IKBC_MODE_CUSTOM)
    {
        controller->SetCustomLEDs(colors);
        return;
    }

    unsigned char brightness  = (m.flags & MODE_FLAG_HAS_BRIGHTNESS) ? static_cast<unsigned char>(m.brightness) : IKBC_BRIGHTNESS_MAX;
    unsigned char speed       = (m.flags & MODE_FLAG_HAS_SPEED) ? static_cast<unsigned char>(m.speed) : 3;
    unsigned char color_index = GetColorIndex(m);

    controller->SetMode(m.value, brightness, speed, 0, color_index);

    if(m.value == IKBC_MODE_DIRECT)
    {
        controller->SetDirectLEDs(colors);
    }
}

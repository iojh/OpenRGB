/*---------------------------------------------------------*\
| IkbcController.h                                          |
|                                                           |
|   Driver for ikbc keyboards                               |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#pragma once

#include <string>
#include <vector>
#include <hidapi.h>
#include "RGBController.h"

#define IKBC_PACKET_SIZE                65
#define IKBC_RGB_PAYLOAD_SIZE           54
#define IKBC_RGB_PACKET_COUNT           6
#define IKBC_RGB_BUFFER_SIZE            600

enum
{
    IKBC_VARIANT_87S,
};

enum
{
    IKBC_CMD_SET_OFF                    = 0x05,
    IKBC_CMD_SET_LIGHT_MODE             = 0x07,
    IKBC_CMD_SAVE_CUSTOM_LIGHT          = 0x0A,
    IKBC_CMD_PREPARE_CUSTOM_LIGHT       = 0x0B,
    IKBC_CMD_AURORA_LIGHT_BASE          = 0xF0,
    IKBC_CMD_CUSTOM_LIGHT_BASE          = 0xF6,
};

enum
{
    IKBC_MODE_STREAMER                  = 1,
    IKBC_MODE_STARS                     = 2,
    IKBC_MODE_RIPPLE_UD                 = 3,
    IKBC_MODE_LASER                     = 4,
    IKBC_MODE_SPECTRUM                  = 5,
    IKBC_MODE_KALEIDOSCOPE              = 6,
    IKBC_MODE_STATIC                    = 7,
    IKBC_MODE_BREATHING                 = 8,
    IKBC_MODE_CROSS_STREAM              = 9,
    IKBC_MODE_SHADOW                    = 10,
    IKBC_MODE_SNOW_TRACE                = 11,
    IKBC_MODE_SCROLL                    = 12,
    IKBC_MODE_SNAKE                     = 13,
    IKBC_MODE_TORNADO                   = 14,
    IKBC_MODE_IMPACT                    = 15,
    IKBC_MODE_RAIN                      = 16,
    IKBC_MODE_WINDMILL                  = 17,
    IKBC_MODE_SINE_WAVE                 = 18,
    IKBC_MODE_GALLOP                    = 19,
    IKBC_MODE_CROSSFIRE                 = 20,
    IKBC_MODE_OFF                       = 21,
    IKBC_MODE_CUSTOM                    = 23,
    IKBC_MODE_DIRECT                    = 128,
};

enum
{
    IKBC_BRIGHTNESS_MIN                 = 1,
    IKBC_BRIGHTNESS_MAX                 = 5,
    IKBC_SPEED_MIN                      = 1,
    IKBC_SPEED_MAX                      = 5,
};

class IkbcController
{
public:
    IkbcController(hid_device* dev_handle, const hid_device_info& info, int variant, std::string dev_name);
    ~IkbcController();

    int                 GetVariant();
    std::string         GetDeviceLocation();
    std::string         GetNameString();
    std::string         GetSerialString();

    void                SetLedSequencePositions(const std::vector<unsigned int>& positions);
    void                SetMode(int mode_value, unsigned char brightness, unsigned char speed, unsigned char direction, unsigned char color_index);
    void                SetDirectLEDs(const std::vector<RGBColor>& colors);
    void                SetCustomLEDs(const std::vector<RGBColor>& colors);

private:
    hid_device*                 dev;
    int                         variant;
    std::string                 location;
    std::string                 name;
    std::string                 serial_number;
    std::vector<unsigned int>   led_sequence_positions;

    void                SendPacket(unsigned char cmd, const unsigned char* payload, unsigned int payload_len);
    void                BuildRGBBuffer(const std::vector<RGBColor>& colors, unsigned char* rgb_buffer);
};

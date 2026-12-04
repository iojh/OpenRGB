/*---------------------------------------------------------*\
| IkbcController.cpp                                        |
|                                                           |
|   Driver for ikbc keyboards                               |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include <chrono>
#include <cstring>
#include <thread>
#include "IkbcController.h"
#include "LogManager.h"

using namespace std::chrono_literals;

IkbcController::IkbcController(hid_device* dev_handle, const hid_device_info& info, int variant, std::string dev_name)
{
    dev             = dev_handle;
    location        = info.path;
    name            = dev_name;
    this->variant   = variant;

    wchar_t serial_wchar[128] = { 0 };
    if(hid_get_serial_number_string(dev, serial_wchar, 128) == 0)
    {
        std::wstring serial_wstring(serial_wchar);
        serial_number = std::string(serial_wstring.begin(), serial_wstring.end());
    }
}

IkbcController::~IkbcController()
{
    hid_close(dev);
}

int IkbcController::GetVariant()
{
    return variant;
}

std::string IkbcController::GetDeviceLocation()
{
    return("HID: " + location);
}

std::string IkbcController::GetNameString()
{
    return(name);
}

std::string IkbcController::GetSerialString()
{
    return(serial_number);
}

void IkbcController::SetLedSequencePositions(const std::vector<unsigned int>& positions)
{
    led_sequence_positions = positions;
}

void IkbcController::SendPacket(unsigned char cmd, const unsigned char* payload, unsigned int payload_len)
{
    unsigned char buf[IKBC_PACKET_SIZE];
    std::memset(buf, 0, sizeof(buf));

    buf[0] = 0x00;
    buf[1] = 0xAA;
    buf[2] = 0x55;
    buf[3] = 0xCC;
    buf[4] = 0x33;
    buf[5] = cmd;

    if(payload != nullptr && payload_len > 0)
    {
        unsigned int copy_len = (payload_len > (IKBC_PACKET_SIZE - 6)) ? (IKBC_PACKET_SIZE - 6) : payload_len;
        std::memcpy(&buf[6], payload, copy_len);
    }

    int res = hid_write(dev, buf, IKBC_PACKET_SIZE);
    if(res < 0)
    {
        LOG_ERROR("[IkbcController] Failed to write HID packet (cmd 0x%02X): %ls", cmd, hid_error(dev));
    }
}

void IkbcController::SetMode(int mode_value, unsigned char brightness, unsigned char speed, unsigned char direction, unsigned char color_index)
{
    unsigned char payload[5] = { 0 };

    if(mode_value == IKBC_MODE_OFF)
    {
        payload[0] = 0x01;
        SendPacket(IKBC_CMD_SET_OFF, payload, sizeof(payload));
    }
    else if(mode_value == IKBC_MODE_DIRECT)
    {
        SendPacket(IKBC_CMD_PREPARE_CUSTOM_LIGHT, payload, sizeof(payload));
        std::this_thread::sleep_for(10ms);
        return;
    }
    else
    {
        payload[0] = static_cast<unsigned char>(mode_value - 1);
        payload[1] = (brightness >= IKBC_BRIGHTNESS_MIN) ? static_cast<unsigned char>(brightness - 1) : 0;
        payload[2] = (speed >= IKBC_SPEED_MIN) ? static_cast<unsigned char>(speed - 1) : 0;
        payload[3] = direction;
        payload[4] = color_index;
        SendPacket(IKBC_CMD_SET_LIGHT_MODE, payload, sizeof(payload));
    }

    std::this_thread::sleep_for(50ms);
}

void IkbcController::BuildRGBBuffer(const std::vector<RGBColor>& colors, unsigned char* rgb_buffer)
{
    std::memset(rgb_buffer, 0, IKBC_RGB_BUFFER_SIZE);

    unsigned int count = (colors.size() < led_sequence_positions.size()) ? static_cast<unsigned int>(colors.size()) : static_cast<unsigned int>(led_sequence_positions.size());

    for(unsigned int i = 0; i < count; i++)
    {
        unsigned int led_idx = led_sequence_positions[i];
        if((led_idx * 3 + 2) < IKBC_RGB_BUFFER_SIZE)
        {
            rgb_buffer[led_idx * 3 + 0] = RGBGetRValue(colors[i]);
            rgb_buffer[led_idx * 3 + 1] = RGBGetGValue(colors[i]);
            rgb_buffer[led_idx * 3 + 2] = RGBGetBValue(colors[i]);
        }
    }
}

void IkbcController::SetDirectLEDs(const std::vector<RGBColor>& colors)
{
    unsigned char rgb_buffer[IKBC_RGB_BUFFER_SIZE];
    BuildRGBBuffer(colors, rgb_buffer);

    for(unsigned int pkg = 0; pkg < IKBC_RGB_PACKET_COUNT; pkg++)
    {
        SendPacket(static_cast<unsigned char>(IKBC_CMD_CUSTOM_LIGHT_BASE + pkg),
                   &rgb_buffer[pkg * IKBC_RGB_PAYLOAD_SIZE],
                   IKBC_RGB_PAYLOAD_SIZE);
        std::this_thread::sleep_for(1ms);
    }
}

void IkbcController::SetCustomLEDs(const std::vector<RGBColor>& colors)
{
    unsigned char rgb_buffer[IKBC_RGB_BUFFER_SIZE];
    BuildRGBBuffer(colors, rgb_buffer);

    unsigned char zero_payload[5] = { 0 };
    SendPacket(IKBC_CMD_PREPARE_CUSTOM_LIGHT, zero_payload, sizeof(zero_payload));
    std::this_thread::sleep_for(10ms);

    for(unsigned int pkg = 0; pkg < IKBC_RGB_PACKET_COUNT; pkg++)
    {
        SendPacket(static_cast<unsigned char>(IKBC_CMD_CUSTOM_LIGHT_BASE + pkg),
                   &rgb_buffer[pkg * IKBC_RGB_PAYLOAD_SIZE],
                   IKBC_RGB_PAYLOAD_SIZE);
        std::this_thread::sleep_for(1ms);
    }

    SendPacket(IKBC_CMD_SAVE_CUSTOM_LIGHT, nullptr, 0);
    std::this_thread::sleep_for(10ms);
}

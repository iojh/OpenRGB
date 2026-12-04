/*---------------------------------------------------------*\
| RGBController_Ikbc.h                                      |
|                                                           |
|   RGBController for ikbc keyboards                        |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#pragma once

#include "RGBController.h"
#include "IkbcController.h"

class RGBController_Ikbc : public RGBController
{
public:
    RGBController_Ikbc(IkbcController* controller_ptr);
    ~RGBController_Ikbc();

    void                SetupZones();

    void                DeviceUpdateLEDs();
    void                DeviceUpdateZoneLEDs(int zone);
    void                DeviceUpdateSingleLED(int led);

    void                DeviceUpdateMode();

private:
    IkbcController*     controller;
    unsigned char       GetColorIndex(const mode& m);
};

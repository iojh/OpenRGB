/*---------------------------------------------------------*\
| IkbcControllerDetect.cpp                                  |
|                                                           |
|   Detector for ikbc keyboards                             |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include <hidapi.h>
#include "DetectionManager.h"
#include "IkbcController.h"
#include "RGBController_Ikbc.h"

/*---------------------------------------------------------*\
| ikbc vendor ID                                            |
\*---------------------------------------------------------*/
#define IKBC_VID                            0x1A2C

/*---------------------------------------------------------*\
| ikbc product IDs                                          |
\*---------------------------------------------------------*/
#define IKBC_87S_USB_PID                    0xA120
#define IKBC_87S_24G_PID                    0x8FFF

DetectedControllers DetectIkbc87S(hid_device_info* info, const std::string& name)
{
    DetectedControllers detected_controllers;
    hid_device*         dev = hid_open_path(info->path);

    if(dev)
    {
        IkbcController*     controller     = new IkbcController(dev, *info, IKBC_VARIANT_87S, name);
        RGBController_Ikbc* rgb_controller = new RGBController_Ikbc(controller);

        detected_controllers.push_back(rgb_controller);
    }

    return(detected_controllers);
}

REGISTER_HID_DETECTOR_PU("ikbc 87S (USB)",  DetectIkbc87S, IKBC_VID, IKBC_87S_USB_PID, 0xFF02, 0x0002);
REGISTER_HID_DETECTOR_PU("ikbc 87S (2.4G)", DetectIkbc87S, IKBC_VID, IKBC_87S_24G_PID, 0xFF02, 0x0002);

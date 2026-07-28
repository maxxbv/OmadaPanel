#pragma once

#if __has_include("secrets.h")
#include "secrets.h"
#endif

#ifndef WIFI_SSID
#define WIFI_SSID ""
#endif

#ifndef WIFI_PASS
#define WIFI_PASS ""
#endif

#ifndef OMADA_CONTROLLER_IP
#define OMADA_CONTROLLER_IP ""
#endif

#ifndef OMADA_ID
#define OMADA_ID ""
#endif

#ifndef OMADA_CLIENT_ID
#define OMADA_CLIENT_ID ""
#endif

#ifndef OMADA_CLIENT_SECRET
#define OMADA_CLIENT_SECRET ""
#endif

#define OMADA_CONTROLLER_PORT 443
#define FW_VERSION "1.0.0"
#define DEVICE_NAME "OmadaPanel"

#define TFT_BL 21

/*
  user_config_override.h - user configuration overrides my_user_config.h for Tasmota

  Copyright (C) 2021  Theo Arends

  This program is free software: you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation, either version 3 of the License, or
  (at your option) any later version.

  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#ifndef _USER_CONFIG_OVERRIDE_H_
#define _USER_CONFIG_OVERRIDE_H_

/*****************************************************************************************************\
 * USAGE:
 *   To modify the stock configuration without changing the my_user_config.h file:
 *   (1) copy this file to "user_config_override.h" (It will be ignored by Git)
 *   (2) define your own settings below
 *
 ******************************************************************************************************
 * ATTENTION:
 *   - Changes to SECTION1 PARAMETER defines will only override flash settings if you change define CFG_HOLDER.
 *   - Expect compiler warnings when no ifdef/undef/endif sequence is used.
 *   - You still need to update my_user_config.h for major define USE_MQTT_TLS.
 *   - All parameters can be persistent changed online using commands via MQTT, WebConsole or Serial.
\*****************************************************************************************************/

/*
Examples :

// -- Master parameter control --------------------
#undef  CFG_HOLDER
#define CFG_HOLDER        4617                   // [Reset 1] Change this value to load SECTION1 configuration parameters to flash

// -- Setup your own Wifi settings  ---------------
#undef  STA_SSID1
#define STA_SSID1         "YourSSID"             // [Ssid1] Wifi SSID

#undef  STA_PASS1
#define STA_PASS1         "YourWifiPassword"     // [Password1] Wifi password

// -- Setup your own MQTT settings  ---------------
#undef  MQTT_HOST
#define MQTT_HOST         "your-mqtt-server.com" // [MqttHost]

#undef  MQTT_PORT
#define MQTT_PORT         1883                   // [MqttPort] MQTT port (10123 on CloudMQTT)

#undef  MQTT_USER
#define MQTT_USER         "YourMqttUser"         // [MqttUser] Optional user

#undef  MQTT_PASS
#define MQTT_PASS         "YourMqttPass"         // [MqttPassword] Optional password

// You might even pass some parameters from the command line ----------------------------
// Ie:  export PLATFORMIO_BUILD_FLAGS='-DUSE_CONFIG_OVERRIDE -DMY_IP="192.168.1.99" -DMY_GW="192.168.1.1" -DMY_DNS="192.168.1.1"'

#ifdef MY_IP
#undef  WIFI_IP_ADDRESS
#define WIFI_IP_ADDRESS     MY_IP                // Set to 0.0.0.0 for using DHCP or enter a static IP address
#endif

#ifdef MY_GW
#undef  WIFI_GATEWAY
#define WIFI_GATEWAY        MY_GW                // if not using DHCP set Gateway IP address
#endif

#ifdef MY_DNS
#undef  WIFI_DNS
#define WIFI_DNS            MY_DNS               // If not using DHCP set DNS IP address (might be equal to WIFI_GATEWAY)
#endif

#ifdef MY_DNS2
#undef  WIFI_DNS2
#define WIFI_DNS2           MY_DNS2              // If not using DHCP set DNS IP address (might be equal to WIFI_GATEWAY)
#endif

// !!! Remember that your changes GOES AT THE BOTTOM OF THIS FILE right before the last #endif !!!
*/

#undef  CFG_HOLDER
#define CFG_HOLDER 4620

#undef  USER_TEMPLATE
#define USER_TEMPLATE "{\"NAME\":\"TL-S157\",\"GPIO\":[0,3200,0,3232,224,160,0,0,33,288,0,0,0,0],\"FLAG\":0,\"BASE\":18}"  // [Template] Set JSON template

#undef  MODULE 
#define MODULE USER_MODULE                       // Set template enabled by default

#undef  BOOT_LOOP_OFFSET
#define BOOT_LOOP_OFFSET 0

#undef  MDNS_ENABLED
#define MDNS_ENABLED    true

// -- Time - Start Daylight Saving Time and timezone offset from UTC in minutes
#undef  TIME_DST_OFFSET
#define TIME_DST_OFFSET        +180              // Offset from UTC in minutes (-780 to +780)

// -- Time - Start Standard Time and timezone offset from UTC in minutes
#undef  TIME_STD_OFFSET
#define TIME_STD_OFFSET        +120               // Offset from UTC in minutes (-780 to +780)

#undef  APP_POWERON_STATE
#define APP_POWERON_STATE POWER_ALL_ON

#undef  SWITCH_MODE
#define SWITCH_MODE FOLLOW

#undef  MQTT_SWITCHES
#define MQTT_SWITCHES true

#undef  APP_DISABLE_POWERCYCLE
#define APP_DISABLE_POWERCYCLE true

#undef  MQTT_HOST
#define MQTT_HOST   "192.168.1.20"

#undef  USE_PING
#define USE_PING

#undef  USER_RULE1
#define USER_RULE1 "ON Switch1#state=1 DO publish %topic%/DOOR Door open ENDON ON Switch1#state=0 DO publish %topic%/DOOR Door closed ENDON"  //still on 
#undef  USER_RULE2
#define USER_RULE2 "ON System#Init DO RuleTimer1 60 ENDON ON Rules#Timer=1 Do Power1 0 ENDON ON Mqtt#Connected DO BACKLOG var1 %switch1%; if (var1 == 1) publish %topic%/DOOR Door open ELSE publish %topic%/DOOR Door closed ENDIF; RuleTimer2 15 ENDON ON Rules#Timer=2 DO Power1 0 ENDON"
#undef  USER_RULE3
#define USER_RULE3 "ON button2#state=3 DO reset 1 ENDON"

#undef  USER_BACKLOG
#define USER_BACKLOG "Rule1 1;Rule2 1;Rule3 1"

#endif  // _USER_CONFIG_OVERRIDE_H_

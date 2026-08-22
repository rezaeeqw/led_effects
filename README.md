# led_effects
Reusable LED effects and animations for Arduino projects.
# led_effects
Reusable LED effects and animations for Arduino projects.
# Arm Decorative Cyberpunk – README

```text
###############################################################################
#                                                                             #
#      ██████╗ ███╗    ███╗   ██╗        ██╗ ███████╗               #
#    ██╔════╝ ████╗  ████║   ██║       ██║ ██╔════╝               #
#    ███████╗ ██╔ ████╔██║   ██║  █╗  ██║ ███████╗               #
#    ╚════██║ ██║ ╚██╔╝██║   ██║ ███  ██║ ╚════██║                #
#    ███████║ ██║  ╚═╝  ██║  ╚███  ╔███╔╝ ███████║               #
#    ╚══════╝ ╚═╝        ╚═╝   ╚══╝ ╚══╝    ╚══════╝               #
#                                                                             #
#                         [ 5M WORKSHOP ]                                     #
###############################################################################

PROJECT: Arm Decorative Cyberpunk
VERSION: 1.1.2
AUTHOR:  Rez.R
DATE:    2026-08-19

===============================================================================
[ PROJECT OVERVIEW ]
===============================================================================
A professional-grade rhythmic lighting controller designed for Cyberpunk
wearable props. This firmware implements a high-performance state machine
to drive LED sequences with smooth transitions.

This project is part of the LED Effects collection by 5M Workshop

===============================================================================
[ HARDWARE CONFIGURATION ]
===============================================================================
- MCU:        Arduino (ATmega328P / Nano / Uno)
- LED:        Blue 1206 SMD LED (PWM Output on Pin 9)
- INPUT:      Tactile Push Button (Pin 5)
- LOGIC:      Active-Low (Internal Pull-up recommended)

===============================================================================
[ OPERATIONAL LOGIC ]
===============================================================================
The device uses an intelligent button handling system:

* MODE SWITCHING:
  Perform a single momentary press to cycle through the lighting modes.

* POWER CONTROL (ON/OFF):
  Press and HOLD the button for 2 SECONDS to toggle the system power.

[ LIGHTING MODES ]
- OFF        : System standby (All LEDs OFF)
- ON         : Static luminance
- FADE       : Smooth breathing effect
- HEARTBEAT  : Rhythmic double-pulse
- BLINK      : Rapid rhythmic flashing
- LIGHTNING  : Stochastic high-frequency flicker
- SPECIAL    : Custom advanced animation

===============================================================================
[ INSTALLATION & UPLOAD GUIDE ]
===============================================================================
1. Open the "Arm_Decorative_Cyberpunk_5MWORKSHOP.ino" file in your Arduino IDE.
2. Connect your Arduino via USB.
3. Select your board under Tools > Board (e.g., Arduino Nano).
4. Select the correct COM Port under Tools > Port.
5. Click 'Upload'.

===============================================================================
[ CONNECT WITH US ]
===============================================================================
For tutorials, schematics, and more Cyberpunk DIY projects, subscribe to:
YouTube: 5M WORKSHOP
Link: https://www.youtube.com/@5METERWORKSHOP

-------------------------------------------------------------------------------
Copyright (c) 2026 Rez.R (5M Workshop)

Licensed under the MIT License.
See the LICENSE file for details.
===============================================================================
```

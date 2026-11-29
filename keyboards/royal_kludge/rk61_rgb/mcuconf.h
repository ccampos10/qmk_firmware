#pragma once

#include_next <mcuconf.h>

#undef SN32_PWM_USE_CT16B1
#define SN32_PWM_USE_CT16B1 TRUE

#undef SN32_PWM_NO_RESET
#define SN32_PWM_NO_RESET TRUE
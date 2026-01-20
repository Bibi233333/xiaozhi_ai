#pragma once
#include "driver/gpio.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TALK_GPIO GPIO_NUM_17   // 你用哪个脚就写哪个

// 函数声明
void talk_gpio_init(void);
void talk_poke(void);
void talk_poll(void);

// 简单的内联函数
static inline void talk_on(void)  { gpio_set_level(TALK_GPIO, 1); }
static inline void talk_off(void) { gpio_set_level(TALK_GPIO, 0); }

#ifdef __cplusplus
}
#endif

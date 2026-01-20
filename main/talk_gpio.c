#include "talk_gpio.h"
#include "esp_timer.h"

static volatile int64_t s_last_poke_us = 0;
static bool s_is_on = false;

// 200~400ms都行：越大嘴越"黏"
static const int64_t TALK_HOLD_US = 300 * 1000;

void talk_gpio_init(void) {
    gpio_config_t io = {
        .pin_bit_mask = 1ULL << (int)TALK_GPIO,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&io);
    gpio_set_level(TALK_GPIO, 0);
    s_is_on = false;
    s_last_poke_us = 0;
}

void talk_poke(void) {
    s_last_poke_us = esp_timer_get_time();
    if (!s_is_on) {
        s_is_on = true;
        gpio_set_level(TALK_GPIO, 1);
    }
}

void talk_poll(void) {
    if (!s_is_on) return;
    int64_t now = esp_timer_get_time();
    if (s_last_poke_us == 0) return;
    if (now - s_last_poke_us > TALK_HOLD_US) {
        s_is_on = false;
        gpio_set_level(TALK_GPIO, 0);
    }
}

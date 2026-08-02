# esp_lcd_touch_gsl3680

Silead GSL3680 capacitive touch controller driver, implementing the
[`esp_lcd_touch`](https://components.espressif.com/components/espressif/esp_lcd_touch)
interface.

## License

**GPL-2.0-or-later.**

`gsl_point_id.c` is Silead's touch tracking algorithm, carried over from the
Linux kernel driver at `drivers/input/touchscreen/mediatek/gslX680/`
(© 2010–2016 Silead Inc.) and released under GPL-2.0-or-later. Because it links
into the same library, the component as a whole is GPL-2.0-or-later.

This matters if your project is MIT or Apache licensed — the component cannot be
vendored into such a codebase. Depend on it as a separate component instead, so
the license boundary stays intact.

`esp_lcd_gsl3680.c` and the headers came from the Guition JC8012P4A1C vendor SDK
without license headers of their own.

## Fixes over the vendor source

**`chazhi` was `uint16_t`.** It holds `distance - pre_distance`, a signed
difference, so the `chazhi < -900` branch was unreachable and zoom-out gestures
never fired. Now `int32_t`.

**`distance` was `uint16_t`.** It holds a squared pixel distance —
`(x1-x2)² + (y1-y2)²` — which reaches 2278400 on an 800×1280 panel and
overflowed. `pre_distance` was already `uint32_t`, so the two were inconsistent.
Now both are `uint32_t`.

## Usage

```c
#include "esp_lcd_gsl3680.h"

esp_lcd_panel_io_i2c_config_t io_cfg = ESP_LCD_TOUCH_IO_I2C_GSL3680_CONFIG();
io_cfg.scl_speed_hz = 400 * 1000;

esp_lcd_panel_io_handle_t io = NULL;
ESP_ERROR_CHECK(esp_lcd_new_panel_io_i2c(i2c_bus, &io_cfg, &io));

esp_lcd_touch_config_t tp_cfg = {
    .x_max = 800,
    .y_max = 1280,
    .rst_gpio_num = GPIO_NUM_22,
    .int_gpio_num = GPIO_NUM_21,
    .levels = { .reset = 0, .interrupt = 0 },
    .flags = { .swap_xy = 0, .mirror_x = 0, .mirror_y = 1 },
};

esp_lcd_touch_handle_t tp = NULL;
ESP_ERROR_CHECK(esp_lcd_touch_new_i2c_gsl3680(io, &tp_cfg, &tp));
```

I2C address is `0x40`. Reset and interrupt lines are active low.

Firmware upload takes roughly 800ms at startup — budget for it in your boot
sequence.

## Known issue

After loading firmware the driver logs:

```
gsl3680 startup_chip failed read 0xb0 = 5a,5a,5a,5a
```

then reports success and continues. `5a5a5a5a` is a placeholder pattern, so the
chip is not returning a real startup status. Firmware upload itself succeeds and
the controller responds, but this path has not been traced to a root cause.

Probe the I2C address before initializing if your board should tolerate a
missing or unpopulated touch panel.

## Tested on

Guition JC8012P4A1C — ESP32-P4, 10.1" 800×1280 JD9365 panel.

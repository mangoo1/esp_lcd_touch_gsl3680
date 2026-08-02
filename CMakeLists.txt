idf_component_register(
    SRCS "esp_lcd_gsl3680.c" "gsl_point_id.c"
    INCLUDE_DIRS "include"
    REQUIRES driver esp_lcd
)

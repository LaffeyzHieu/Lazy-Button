/* Minimal output-status widget test for Lazy Button. */
#include <lvgl.h>
#include <zmk/display.h>
#include <zmk/display/widgets/output_status.h>

static struct zmk_widget_output_status output_widget;

lv_obj_t *zmk_display_status_screen(void) {
    lv_obj_t *screen = lv_obj_create(NULL);

    lv_obj_set_style_pad_all(screen, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(screen, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(screen, 0, LV_PART_MAIN);

    zmk_widget_output_status_init(&output_widget, screen);

    /* Use the ZMK small font explicitly so its LVGL symbol glyphs are used. */
    lv_obj_set_style_text_font(zmk_widget_output_status_obj(&output_widget),
                               &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_align(zmk_widget_output_status_obj(&output_widget),
                 LV_ALIGN_CENTER, 0, 0);

    return screen;
}

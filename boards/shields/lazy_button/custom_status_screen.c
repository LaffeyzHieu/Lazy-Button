/* Output, battery, and layer status widgets for Lazy Button. */
#include <lvgl.h>
#include <zmk/display.h>
#include <zmk/display/widgets/output_status.h>
#include <zmk/display/widgets/battery_status.h>
#include <zmk/display/widgets/layer_status.h>

static struct zmk_widget_output_status output_widget;
static struct zmk_widget_battery_status battery_widget;
static struct zmk_widget_layer_status layer_widget;

lv_obj_t *zmk_display_status_screen(void) {
    lv_obj_t *screen = lv_obj_create(NULL);

    lv_obj_set_style_pad_all(screen, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(screen, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(screen, 0, LV_PART_MAIN);

    /* Output Status: fixed at the top-left. */
    zmk_widget_output_status_init(&output_widget, screen);
    lv_obj_set_style_text_font(zmk_widget_output_status_obj(&output_widget),
                               &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_align(zmk_widget_output_status_obj(&output_widget),
                 LV_ALIGN_TOP_LEFT, 2, 2);

    /* Battery Status: keep its tested position at the top-right. */
    zmk_widget_battery_status_init(&battery_widget, screen);
    lv_obj_set_style_text_font(zmk_widget_battery_status_obj(&battery_widget),
                               &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_align(zmk_widget_battery_status_obj(&battery_widget),
                 LV_ALIGN_TOP_RIGHT, -2, 2);

    /* Layer Status: fixed at the bottom-center. */
    zmk_widget_layer_status_init(&layer_widget, screen);
    lv_obj_set_style_text_font(zmk_widget_layer_status_obj(&layer_widget),
                               &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_align(zmk_widget_layer_status_obj(&layer_widget),
                 LV_ALIGN_BOTTOM_MID, 0, -2);

    return screen;
}

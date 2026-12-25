/*
 * Lazy Button custom OLED status screen.
 * SPDX-License-Identifier: MIT
 */

#include <lvgl.h>
#include <zmk/display.h>
#include <zmk/display/widgets/battery_status.h>
#include <zmk/display/widgets/output_status.h>
#include <zmk/display/widgets/layer_status.h>

static struct zmk_widget_output_status output_widget;
static struct zmk_widget_battery_status battery_widget;
static struct zmk_widget_layer_status layer_widget;

lv_obj_t *zmk_display_status_screen(void) {
    lv_obj_t *screen = lv_obj_create(NULL);

    /* Use the full 128x64 canvas; remove the default card-like container. */
    lv_obj_set_style_pad_all(screen, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(screen, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(screen, 0, LV_PART_MAIN);

    /* Header: active output on the left, battery/charging on the right. */
    zmk_widget_output_status_init(&output_widget, screen);
    lv_obj_align(zmk_widget_output_status_obj(&output_widget),
                 LV_ALIGN_TOP_LEFT, 3, 1);

    zmk_widget_battery_status_init(&battery_widget, screen);
    lv_obj_align(zmk_widget_battery_status_obj(&battery_widget),
                 LV_ALIGN_TOP_RIGHT, -3, 1);

    /* Main area: make the active layer the visual focus. */
    zmk_widget_layer_status_init(&layer_widget, screen);
    lv_obj_set_style_text_font(zmk_widget_layer_status_obj(&layer_widget),
                               &lv_font_montserrat_16, LV_PART_MAIN);
    lv_obj_align(zmk_widget_layer_status_obj(&layer_widget),
                 LV_ALIGN_CENTER, 0, -2);

    /* Footer: a small hint for the layer toggle shortcut. */
    lv_obj_t *hint = lv_label_create(screen);
    lv_label_set_text(hint, "FN + ESC  /  LAYER");
    lv_obj_set_style_text_font(hint, &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_align(hint, LV_ALIGN_BOTTOM_MID, 0, -1);

    /* Thin separators create structure without wasting display area. */
    lv_obj_t *top_rule = lv_obj_create(screen);
    lv_obj_set_size(top_rule, 122, 1);
    lv_obj_set_style_border_width(top_rule, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(top_rule, 0, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(top_rule, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_align(top_rule, LV_ALIGN_TOP_MID, 0, 15);

    lv_obj_t *bottom_rule = lv_obj_create(screen);
    lv_obj_set_size(bottom_rule, 122, 1);
    lv_obj_set_style_border_width(bottom_rule, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(bottom_rule, 0, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(bottom_rule, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_align(bottom_rule, LV_ALIGN_BOTTOM_MID, 0, -15);

    return screen;
}

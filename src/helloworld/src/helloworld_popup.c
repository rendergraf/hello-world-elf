#include "helloworld.h"

static void
_close_cb(void *data, Evas_Object *obj, void *event_info)
{
    Helloworld *hw = data;
    helloworld_config_save(hw);
    evas_object_del(hw->popup);
    elm_exit();
}

Evas_Object *
helloworld_popup_add(Helloworld *hw)
{
    hw->popup = elm_popup_add(hw->win);
    elm_object_part_text_set(hw->popup, "title,text", hw->config->title);

    Evas_Object *content_label = elm_label_add(hw->popup);
    elm_object_text_set(content_label, hw->config->content);
    elm_object_content_set(hw->popup, content_label);

    elm_popup_item_append(hw->popup, _("Cerrar"), NULL, _close_cb, hw);

    return hw->popup;
}
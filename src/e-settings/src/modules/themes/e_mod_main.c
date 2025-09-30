#include <Elementary.h>
#include <Eina.h>
#include "../e_mod_api.h"

static char *
_theme_label_get(void *data, Evas_Object *obj EINA_UNUSED, const char *part EINA_UNUSED)
{
    return strdup(data);
}

static void
_theme_selected_cb(void *data, Evas_Object *obj EINA_UNUSED, void *event_info EINA_UNUSED)
{
    const char *theme = data;
    // Placeholder: apply theme
    printf("Selected theme: %s\n", theme);
    // TODO: use enlightenment_remote -theme-set theme
}

static void
_accept_cb(void *data, Evas_Object *obj EINA_UNUSED, void *event_info EINA_UNUSED)
{
    // Placeholder for accept action
    printf("Themes accepted\n");
}

static void
_cancel_cb(void *data, Evas_Object *obj EINA_UNUSED, void *event_info EINA_UNUSED)
{
    // Placeholder for cancel action
    printf("Themes cancelled\n");
}

static Evas_Object *
_themes_create(Evas_Object *parent)
{
    Evas_Object *box = elm_box_add(parent);
    elm_box_horizontal_set(box, EINA_FALSE);
    evas_object_size_hint_weight_set(box, EVAS_HINT_EXPAND, EVAS_HINT_EXPAND);
    evas_object_size_hint_align_set(box, EVAS_HINT_FILL, EVAS_HINT_FILL);

    // Título
    Evas_Object *title_label = elm_label_add(box);
    elm_object_text_set(title_label, "<b>Themes Module</b>");
    elm_box_pack_end(box, title_label);
    evas_object_show(title_label);

    // Descripción
    Evas_Object *desc_label = elm_label_add(box);
    elm_object_text_set(desc_label, "Configure the appearance themes for Enlightenment. "
                                    "You can select different themes to change the look and feel of your desktop environment. "
                                    "Choose from available themes or install new ones.");
    elm_label_line_wrap_set(desc_label, ELM_WRAP_MIXED);
    evas_object_size_hint_weight_set(desc_label, EVAS_HINT_EXPAND, 0);
    evas_object_size_hint_align_set(desc_label, EVAS_HINT_FILL, 0);
    elm_box_pack_end(box, desc_label);
    evas_object_show(desc_label);

    // Genlist para temas
    Evas_Object *genlist = elm_genlist_add(box);
    evas_object_size_hint_weight_set(genlist, EVAS_HINT_EXPAND, EVAS_HINT_EXPAND);
    evas_object_size_hint_align_set(genlist, EVAS_HINT_FILL, EVAS_HINT_FILL);
    elm_box_pack_end(box, genlist);
    evas_object_show(genlist);

    // Item class
    Elm_Genlist_Item_Class *itc = elm_genlist_item_class_new();
    itc->item_style = "default";
    itc->func.text_get = _theme_label_get;
    itc->func.content_get = NULL;
    itc->func.state_get = NULL;
    itc->func.del = NULL;

    // Agregar temas (hardcode por ahora)
    elm_genlist_item_append(genlist, itc, "default", NULL, ELM_GENLIST_ITEM_NONE, _theme_selected_cb, "default");
    elm_genlist_item_append(genlist, itc, "dark", NULL, ELM_GENLIST_ITEM_NONE, _theme_selected_cb, "dark");
    elm_genlist_item_append(genlist, itc, "bling", NULL, ELM_GENLIST_ITEM_NONE, _theme_selected_cb, "bling");

    // Espaciador
    Evas_Object *spacer = elm_box_add(box);
    evas_object_size_hint_weight_set(spacer, EVAS_HINT_EXPAND, 1.0);
    elm_box_pack_end(box, spacer);
    evas_object_show(spacer);

    // Box horizontal para botones
    Evas_Object *button_box = elm_box_add(box);
    elm_box_horizontal_set(button_box, EINA_TRUE);
    elm_box_pack_end(box, button_box);
    evas_object_show(button_box);

    // Botón Cancelar
    Evas_Object *cancel_btn = elm_button_add(button_box);
    elm_object_text_set(cancel_btn, "Cancelar");
    elm_box_pack_end(button_box, cancel_btn);
    evas_object_smart_callback_add(cancel_btn, "clicked", _cancel_cb, NULL);
    evas_object_show(cancel_btn);

    // Botón Aceptar
    Evas_Object *accept_btn = elm_button_add(button_box);
    elm_object_text_set(accept_btn, "Aceptar");
    elm_box_pack_end(button_box, accept_btn);
    evas_object_smart_callback_add(accept_btn, "clicked", _accept_cb, NULL);
    evas_object_show(accept_btn);

    evas_object_show(box);
    return box;
}

E_Mod_Api themes_modapi =
    {
        "Themes",
        "Appearance",
        _themes_create};
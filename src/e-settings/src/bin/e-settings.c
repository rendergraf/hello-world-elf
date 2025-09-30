#include <Elementary.h>
#include "config.h"
#include "../modules/e_mod_api.h"

extern E_Mod_Api themes_modapi;

static void _exit_cb(void *data, Evas_Object *obj, void *event_info);
static Evas_Object *_create_aside(Evas_Object *parent);
static Evas_Object *_create_content(Evas_Object *parent);
static void _category_selected_cb(void *data, Evas_Object *obj, void *event_info);
static Evas_Object *_create_appearance_module(Evas_Object *parent);

int main(int argc, char *argv[])
{
    elm_init(argc, (char **)argv);
    elm_need_efreet();
    elm_language_set("");
    elm_app_compile_data_dir_set(PACKAGE_DATA_DIR);
    elm_app_info_set(main, "e-settings", "themes/e-settings.edj");

    elm_policy_set(ELM_POLICY_QUIT, ELM_POLICY_QUIT_LAST_WINDOW_CLOSED);

    // Crear ventana principal
    Evas_Object *win = elm_win_add(NULL, "e-settings", ELM_WIN_BASIC);
    elm_win_title_set(win, "E-Settings");
    elm_win_autodel_set(win, EINA_TRUE);
    evas_object_size_hint_min_set(win, 800, 600);
    evas_object_smart_callback_add(win, "delete,request", _exit_cb, NULL);

    // Crear box horizontal para aside y content
    Evas_Object *hbox = elm_box_add(win);
    elm_box_horizontal_set(hbox, EINA_TRUE);
    elm_win_resize_object_add(win, hbox);
    evas_object_size_hint_weight_set(hbox, EVAS_HINT_EXPAND, EVAS_HINT_EXPAND);
    evas_object_size_hint_align_set(hbox, EVAS_HINT_FILL, EVAS_HINT_FILL);

    // Crear content primero
    Evas_Object *content = _create_content(hbox);
    elm_box_pack_end(hbox, content);
    evas_object_show(content);

    // Crear aside y pasarle el content y win
    Evas_Object *aside = _create_aside(hbox);
    evas_object_data_set(aside, "navi", content);
    evas_object_data_set(aside, "win", win);
    elm_box_pack_end(hbox, aside);
    evas_object_show(aside);

    evas_object_show(hbox);
    evas_object_show(win);

    // Establecer tamaño inicial
    evas_object_resize(win, 800, 600);

    elm_run();
    elm_shutdown();

    return 0;
}

static char *
_group_label_get(void *data, Evas_Object *obj EINA_UNUSED, const char *part EINA_UNUSED)
{
    return strdup(data);
}

static char *
_item_label_get(void *data, Evas_Object *obj EINA_UNUSED, const char *part EINA_UNUSED)
{
    return strdup(data);
}

static Evas_Object *
_create_aside(Evas_Object *parent)
{
    Evas_Object *genlist = elm_genlist_add(parent);
    evas_object_size_hint_weight_set(genlist, 0.3, EVAS_HINT_EXPAND);
    evas_object_size_hint_align_set(genlist, EVAS_HINT_FILL, EVAS_HINT_FILL);

    // Item class para grupos
    Elm_Genlist_Item_Class *group_itc = elm_genlist_item_class_new();
    group_itc->item_style = "group_index";
    group_itc->func.text_get = _group_label_get;
    group_itc->func.content_get = NULL;
    group_itc->func.state_get = NULL;
    group_itc->func.del = NULL;

    // Item class para items
    Elm_Genlist_Item_Class *item_itc = elm_genlist_item_class_new();
    item_itc->item_style = "default";
    item_itc->func.text_get = _item_label_get;
    item_itc->func.content_get = NULL;
    item_itc->func.state_get = NULL;
    item_itc->func.del = NULL;

    // Grupo Appearance
    Elm_Object_Item *group_appearance = elm_genlist_item_append(genlist, group_itc, "Appearance", NULL, ELM_GENLIST_ITEM_GROUP, NULL, NULL);
    elm_genlist_item_append(genlist, item_itc, "Themes", group_appearance, ELM_GENLIST_ITEM_NONE, _category_selected_cb, "themes");

    // Grupo Hardware
    Elm_Object_Item *group_hardware = elm_genlist_item_append(genlist, group_itc, "Hardware", NULL, ELM_GENLIST_ITEM_GROUP, NULL, NULL);

    // Grupo Applications
    Elm_Object_Item *group_applications = elm_genlist_item_append(genlist, group_itc, "Applications", NULL, ELM_GENLIST_ITEM_GROUP, NULL, NULL);

    return genlist;
}

static Evas_Object *
_create_content(Evas_Object *parent)
{
    Evas_Object *navi = elm_naviframe_add(parent);
    evas_object_size_hint_weight_set(navi, 0.7, EVAS_HINT_EXPAND);
    evas_object_size_hint_align_set(navi, EVAS_HINT_FILL, EVAS_HINT_FILL);

    // Agregar módulo por defecto (Appearance)
    Evas_Object *appearance = _create_appearance_module(navi);
    elm_naviframe_item_push(navi, "Appearance", NULL, NULL, appearance, NULL);

    return navi;
}

static void
_category_selected_cb(void *data, Evas_Object *obj, void *event_info)
{
    const char *category = data;
    Evas_Object *navi = evas_object_data_get(obj, "navi");
    Evas_Object *win = evas_object_data_get(obj, "win");

    if (!navi)
        return;

    // Limpiar naviframe
    elm_naviframe_item_pop(navi);

    if (!strcmp(category, "appearance"))
    {
        // Por ahora, mostrar el módulo Themes como ejemplo
        Evas_Object *mod = themes_modapi.create(navi);
        elm_naviframe_item_push(navi, "Appearance", NULL, NULL, mod, NULL);
        if (win)
            elm_win_title_set(win, "E-Settings - Appearance");
    }
    else if (!strcmp(category, "themes"))
    {
        Evas_Object *mod = themes_modapi.create(navi);
        elm_naviframe_item_push(navi, themes_modapi.name, NULL, NULL, mod, NULL);
        if (win)
            elm_win_title_set(win, "E-Settings - Themes");
    }
    else if (!strcmp(category, "hardware"))
    {
        Evas_Object *mod = _create_appearance_module(navi); // Placeholder
        elm_naviframe_item_push(navi, "Hardware", NULL, NULL, mod, NULL);
        if (win)
            elm_win_title_set(win, "E-Settings - Hardware");
    }
    else if (!strcmp(category, "applications"))
    {
        Evas_Object *mod = _create_appearance_module(navi); // Placeholder
        elm_naviframe_item_push(navi, "Applications", NULL, NULL, mod, NULL);
        if (win)
            elm_win_title_set(win, "E-Settings - Applications");
    }
}

static Evas_Object *
_create_appearance_module(Evas_Object *parent)
{
    Evas_Object *box = elm_box_add(parent);
    elm_box_horizontal_set(box, EINA_FALSE);
    evas_object_size_hint_weight_set(box, EVAS_HINT_EXPAND, EVAS_HINT_EXPAND);
    evas_object_size_hint_align_set(box, EVAS_HINT_FILL, EVAS_HINT_FILL);

    Evas_Object *label = elm_label_add(box);
    elm_object_text_set(label, "<b>Appearance Module</b>");
    elm_box_pack_end(box, label);
    evas_object_show(label);

    evas_object_show(box);
    return box;
}

static void
_exit_cb(void *data, Evas_Object *obj, void *event_info)
{
    if (data)
        evas_object_del(data);
    else
        elm_exit();
}
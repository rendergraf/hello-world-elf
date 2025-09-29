#include <Elementary.h>

static void
_close_cb(void *data, Evas_Object *obj, void *event_info)
{
    evas_object_del(obj);
}

EAPI_MAIN int elm_main(int argc, char **argv)
{
    elm_init(argc, argv);

    Evas_Object *win = elm_win_util_standard_add("hello", "Hello World");
    elm_win_autodel_set(win, EINA_TRUE);

    Evas_Object *popup = elm_popup_add(win);
    elm_object_part_text_set(popup, "title,text", "Diálogo");

    Evas_Object *content_label = elm_label_add(popup);
    elm_object_text_set(content_label, "Este es el contenido del diálogo.");
    elm_object_content_set(popup, content_label);

    elm_popup_item_append(popup, "Cerrar", NULL, _close_cb, NULL);

    elm_win_resize_object_add(win, popup);

    evas_object_show(popup);
    evas_object_show(win);

    elm_run();
    elm_shutdown();

    return 0;
}

ELM_MAIN()
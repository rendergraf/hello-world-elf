#include <Elementary.h>
#include "config.h"

static void _exit_cb(void *data, Evas_Object *obj, void *event_info);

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
    evas_object_smart_callback_add(win, "delete,request", _exit_cb, NULL);

    // Crear box vertical
    Evas_Object *box = elm_box_add(win);
    elm_box_horizontal_set(box, EINA_FALSE);
    elm_win_resize_object_add(win, box);
    evas_object_size_hint_weight_set(box, EVAS_HINT_EXPAND, EVAS_HINT_EXPAND);
    evas_object_size_hint_align_set(box, EVAS_HINT_FILL, EVAS_HINT_FILL);

    // Etiqueta de bienvenida
    Evas_Object *label = elm_label_add(box);
    elm_object_text_set(label, "<b>E-Settings</b><br/>Centro de Control Unificado para Enlightenment<br/>Autor: Xavier Araque");
    elm_box_pack_end(box, label);
    evas_object_show(label);

    // Botón de salir
    Evas_Object *btn_exit = elm_button_add(box);
    elm_object_text_set(btn_exit, "Salir");
    elm_box_pack_end(box, btn_exit);
    evas_object_smart_callback_add(btn_exit, "clicked", _exit_cb, win);
    evas_object_show(btn_exit);

    evas_object_show(box);
    evas_object_show(win);

    elm_run();
    elm_shutdown();

    return 0;
}

static void
_exit_cb(void *data, Evas_Object *obj, void *event_info)
{
    if (data)
        evas_object_del(data);
    else
        elm_exit();
}
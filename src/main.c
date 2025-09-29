#include <Elementary.h>

EAPI_MAIN int elm_main(int argc, char **argv)
{
    elm_init(argc, argv);

    Evas_Object *win = elm_win_util_standard_add("hello", "Hello World");
    elm_win_autodel_set(win, EINA_TRUE);

    Evas_Object *label = elm_label_add(win);
    elm_object_text_set(label, "Hello World!");

    elm_win_resize_object_add(win, label);

    evas_object_show(label);
    evas_object_show(win);

    elm_run();
    elm_shutdown();

    return 0;
}

ELM_MAIN()
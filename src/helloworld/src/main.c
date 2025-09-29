#include "helloworld.h"

EAPI_MAIN int elm_main(int argc, char **argv)
{
    Helloworld hw = {0};

    elm_init(argc, argv);

    hw.win = elm_win_util_standard_add("hello", "Hello World");
    elm_win_autodel_set(hw.win, EINA_TRUE);

    if (!helloworld_config_init(&hw))
    {
        fprintf(stderr, "Failed to initialize config\n");
        return 1;
    }

    Evas_Object *popup = helloworld_popup_add(&hw);

    elm_win_resize_object_add(hw.win, popup);

    evas_object_show(popup);
    evas_object_show(hw.win);

    elm_run();

    helloworld_config_free(&hw);
    elm_shutdown();

    return 0;
}

ELM_MAIN()
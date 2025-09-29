#ifndef _HELLOWORLD_H_
#define _HELLOWORLD_H_

#include <Elementary.h>
#include <Eet.h>
#include <Eina.h>

#include "config.h"

#if HAVE_GETTEXT
#include <locale.h>
#include <libintl.h>
#define _(string) gettext(string)
#else
#define _(string) (string)
#endif

typedef struct _Helloworld_Config Helloworld_Config;
typedef struct _Helloworld Helloworld;

struct _Helloworld_Config
{
    int config_version;
    const char *title;
    const char *content;
};

struct _Helloworld
{
    Evas_Object *win;
    Evas_Object *popup;
    Helloworld_Config *config;
};

Eina_Bool helloworld_config_init(Helloworld *hw);
void helloworld_config_save(Helloworld *hw);
void helloworld_config_free(Helloworld *hw);
Evas_Object *helloworld_popup_add(Helloworld *hw);

#endif
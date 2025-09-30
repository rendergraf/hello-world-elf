#ifndef E_MOD_API_H
#define E_MOD_API_H

#include <Evas.h>

typedef struct E_Mod_Api
{
    const char *name;
    const char *category;
    Evas_Object *(*create)(Evas_Object *parent);
} E_Mod_Api;

#endif
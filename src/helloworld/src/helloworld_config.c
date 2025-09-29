#include "helloworld.h"

static Eet_Data_Descriptor *edd_config = NULL;

static void
_helloworld_config_descriptor_init(void)
{
    Eet_Data_Descriptor_Class eddc;

    EET_EINA_STREAM_DATA_DESCRIPTOR_CLASS_SET(&eddc, Helloworld_Config);
    edd_config = eet_data_descriptor_stream_new(&eddc);

    EET_DATA_DESCRIPTOR_ADD_BASIC(edd_config, Helloworld_Config, "config_version", config_version, EET_T_INT);
    EET_DATA_DESCRIPTOR_ADD_BASIC(edd_config, Helloworld_Config, "title", title, EET_T_STRING);
    EET_DATA_DESCRIPTOR_ADD_BASIC(edd_config, Helloworld_Config, "content", content, EET_T_STRING);
}

Eina_Bool
helloworld_config_init(Helloworld *hw)
{
    char buf[4096];
    Eet_File *ef;

    if (!edd_config)
        _helloworld_config_descriptor_init();

    hw->config = calloc(1, sizeof(Helloworld_Config));
    if (!hw->config)
        return EINA_FALSE;

    hw->config->config_version = 1;
    hw->config->title = eina_stringshare_add("Diálogo");
    hw->config->content = eina_stringshare_add("Este es el contenido del diálogo.");

    snprintf(buf, sizeof(buf), "%s/.config/helloworld.cfg", getenv("HOME"));
    ef = eet_open(buf, EET_FILE_MODE_READ);
    if (ef)
    {
        Helloworld_Config *cfg;

        cfg = eet_data_read(ef, edd_config, "config");
        if (cfg)
        {
            eina_stringshare_del(hw->config->title);
            eina_stringshare_del(hw->config->content);
            hw->config->title = cfg->title;
            hw->config->content = cfg->content;
            hw->config->config_version = cfg->config_version;
            free(cfg);
        }
        eet_close(ef);
    }

    return EINA_TRUE;
}

void helloworld_config_save(Helloworld *hw)
{
    char buf[4096], buf2[4096];
    Eet_File *ef;

    snprintf(buf, sizeof(buf), "%s/.config", getenv("HOME"));
    ecore_file_mkpath(buf);

    snprintf(buf, sizeof(buf), "%s/.config/helloworld.cfg", getenv("HOME"));
    snprintf(buf2, sizeof(buf2), "%s.tmp", buf);

    ef = eet_open(buf2, EET_FILE_MODE_WRITE);
    if (ef)
    {
        eet_data_write(ef, edd_config, "config", hw->config, EINA_TRUE);
        eet_close(ef);

        ecore_file_mv(buf2, buf);
    }
}

void helloworld_config_free(Helloworld *hw)
{
    if (!hw->config)
        return;

    eina_stringshare_del(hw->config->title);
    eina_stringshare_del(hw->config->content);
    free(hw->config);
    hw->config = NULL;
}
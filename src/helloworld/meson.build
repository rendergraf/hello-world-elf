project('helloworld', 'c')

conf = configuration_data()
conf.set('HAVE_GETTEXT', 1)
configure_file(output: 'config.h', configuration: conf)

executable('hello', ['src/main.c', 'src/helloworld_config.c', 'src/helloworld_popup.c'], dependencies: [dependency('elementary'), dependency('eet'), dependency('eina')])

subdir('po')
inc = include_directories('.', '../..')
deps = [
    elm,
    edje,
    eipc,
    depe,
    depnls
]
executable('e-settings', [
    'e-settings.c'
  ],
  include_directories: inc,
  dependencies       : deps,
  gui_app            : true,
  install            : true)
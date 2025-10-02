project(
  'http',
  'c',
  meson_version : '>= 1.3.0',
  version : '0.1',
  default_options : ['warning_level=3', 'werror=true'],
)

dependencies = [
]

exe = executable(
  'http',
  ['http.c'],
  dependencies : dependencies,
  install : true,
)

test('basic', exe)

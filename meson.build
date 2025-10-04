project(
  'http',
  'c',
  meson_version : '>= 1.3.0',
  version : '0.1',
  default_options : ['warning_level=3', 'werror=true', 'b_sanitize=address'],
)

dependencies = [
]

exe = executable(
  'http',
  ['src/http.c', 'src/headers.c', 'src/request.c'],
  dependencies : dependencies,
  install : true,
)

test('basic', exe)

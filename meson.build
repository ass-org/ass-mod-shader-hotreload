# This file is part of ASS.
#
# ASS is free software: you can redistribute it and/or modify it under the terms of the Affero GNU
# General Public License as published by the Free Software Foundation, either version 3 of the
# License, or (at your option) any later version.
#
# ASS is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even
# the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the Affero GNU
# General Public License for more details.
#
# You should have received a copy of the Affero GNU General Public License along with ASS.
# If not, see <https://www.gnu.org/licenses/>
#
# Copyright 2026 ludolpif <ludolpif@ass-project.org> and ASS contributors.

project('ass-mod-shader-hotreload', 'c',
  version : files('VERSION'),
  default_options : [
    'c_std=gnu11',
    'warning_level=2',
    'b_lundef=true',
  ]
)

if host_machine.system() != 'linux'
  error('Meson build is supported exclusively on Linux.')
endif

cc = meson.get_compiler('c')
fs = import('fs')

sdk_lib_dirs = [
  meson.current_source_dir() / '../ass-sdk/build-lin/Debug',
  meson.current_source_dir() / '../ass-sdk/build-lin/RelWithDebInfo',
  meson.current_source_dir() / '../install/ass-sdk/lib',
  meson.current_source_dir() / '../prebuilt/ass-sdk/lib',
]

sdl3_dep = dependency('sdl3', required : true)

sc_candidates = [
  meson.current_source_dir() / 'external/linux64/sdl3_shadercross',
  meson.current_source_dir() / '../prebuilt/external/linux/sdl3_shadercross',
  meson.current_source_dir() / '../ass-desktop/external/linux64/sdl_shadercross',
]
sc_dir = sc_candidates[0]
foreach c : sc_candidates
  if fs.is_dir(c)
    sc_dir = c
    break
  endif
endforeach
sc_lib = cc.find_library('SDL3_shadercross', dirs : [sc_dir / 'lib'], required : true)
sc_dep = declare_dependency(dependencies : [sc_lib], compile_args : ['-I' + (sc_dir / 'include')])

ass_sdk_dep = dependency('ass-sdk', required : false)
if ass_sdk_dep.found()
  sdk_deps = [ass_sdk_dep]
  sdk_inc = []
else
  sdk_inc = [include_directories('../ass-sdk/include', '../ass-sdk/include/third_party')]
  ass_engine_stub = cc.find_library('ass-engine', dirs : sdk_lib_dirs, required : true)
  ass_ui_stub = cc.find_library('ass-ui', dirs : sdk_lib_dirs, required : true)
  sdk_deps = [ass_engine_stub, ass_ui_stub]
endif

_manage_py = '../ass/manage.py'
sources = files(run_command('python3', _manage_py, 'targets', 'meta/targets.toml', 'mod_shader_hotreload', 'linux', check: true).stdout().strip().split('\n'))

deps = sdk_deps + [sdl3_dep, sc_dep]
mod_inc_dirs = [include_directories('meta')] + sdk_inc

mod_lib = shared_library('mod_shader_hotreload',
  sources,
  include_directories : mod_inc_dirs,
  dependencies : deps,
  build_rpath : '$ORIGIN:' + (sc_dir / 'lib'),
  install_rpath : '$ORIGIN',
  install : true,
)

test_mod_shader_hotreload = executable('test_mod_shader_hotreload',
  'tests/test_mod_shader_hotreload.c',
  include_directories : mod_inc_dirs,
  dependencies : [sdl3_dep],
)
test('unit',
  test_mod_shader_hotreload,
  args : [mod_lib.full_path()],
  env : {'LD_LIBRARY_PATH': ':'.join(sdk_lib_dirs + [sc_dir / 'lib'])},
  depends : [mod_lib],
)

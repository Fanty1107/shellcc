project('shell', 'cpp', default_options : ['warning_level=3', 'cpp_std=c++17'] )
inc_dirs = include_directories('include')

sources = files(
  'src/main.cpp',
  'src/shell.cpp',
  'src/utils.cpp',
  'src/sys.cpp',
  )

executable('shell',
  sources,
  include_directories : inc_dirs,
  install : false,
  )

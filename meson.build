project(
  'gollang',
  'cpp',
  version : '0.1',
  meson_version : '>= 1.3.0',
  default_options : ['warning_level=3', 'cpp_std=c++23'],
)

CPP = meson.get_compiler('cpp')
message('Detacted compiler:' + CPP.get_id())

inc_dir=include_directories('src')

cmake = import('cmake')
opt_var = cmake.subproject_options()
opt_var.set_override_option('warning_level', '0')
opt_var.add_cmake_defines({
  'REFLEX_COMPILER_HAS_AVX512BW':false,
  'WITH_AVX512': false,  # 크래시 주범인 AVX-512만 끔
  'WITH_AVX2': true,     # AVX2 고속 스캐닝은 유지!
  'WITH_SIMD': true
})

if CPP.get_define('_MSC_VER') != ''
  reflex_proj = cmake.subproject('reflex', options: opt_var)
    dependencies = [
    reflex_proj.dependency('ReflexLib').as_system()
  ]
else
  reflex_proj = cmake.subproject('reflex', options: opt_var)
  dependencies = [
  reflex_proj.dependency('ReflexLibStatic').as_system()
  ]
endif

# Reflex 설정
reflex_exe = reflex_proj.target('Reflex')
lex_src = custom_target(
  'reflex_gen',
  input : 'src/scanner.ll',          
  output : ['lex.yy.cpp','lex.yy.h'],
  command : [reflex_exe,
   '--outfile=@OUTPUT0@',
   '--header-file=@OUTPUT1@',
   '@INPUT@'],
)

lex_lib = static_library(
  'lex_lib',
  lex_src,
  include_directories:inc_dir,
  dependencies:dependencies,
  override_options: ['warning_level=0']
)


main_sources = [
  lex_src
]

subdir('src')

exe = executable(
  'gollang',
  main_sources,
  include_directories: inc_dir,
  install : true,
  dependencies : dependencies,
  link_with: [lex_lib]
)

test('basic', exe)

reflex_proj = cmake.subproject('reflex', options: opt_var)


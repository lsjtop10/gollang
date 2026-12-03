project(
  'gollang',
  'cpp',
  version : '0.1',
  meson_version : '>= 1.3.0',
  default_options : ['warning_level=3', 'cpp_std=c++20'],
)

cmake = import('cmake')
opt_var = cmake.subproject_options()
opt_var.set_override_option('warning_level', '0')
opt_var.add_cmake_defines({
  'REFLEX_COMPILER_HAS_AVX512BW':false,
  'WITH_AVX512': false,  # 크래시 주범인 AVX-512만 끔
  'WITH_AVX2': true,     # AVX2 고속 스캐닝은 유지!
  'WITH_SIMD': true
})

reflex_proj = cmake.subproject('reflex', options: opt_var)
dependencies = [
  reflex_proj.dependency('ReflexLibStatic')
]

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

sources = [
  lex_src,
  'src/main.cpp'
]

exe = executable(
  'gollang',
  sources,
  install : true,
  dependencies : dependencies,
)

test('basic', exe)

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

if not CPP.has_header('print')
  # clang은 libc++(LLVM 18+)로 바꿔 볼 수 있다. (gcc는 gcc 14 이상으로 올려야 함)
  # RE/flex도 같은 표준 라이브러리로 빌드해야 std::string ABI가 맞는다.
  if CPP.get_id() == 'clang' and CPP.has_header('print', args : ['-stdlib=libc++'])
    add_project_arguments('-stdlib=libc++', language : 'cpp')
    add_project_link_arguments('-stdlib=libc++', language : 'cpp')
    opt_var.add_cmake_defines({'CMAKE_CXX_FLAGS': '-stdlib=libc++'})
  else
    error('<print>를 사용할 수 없습니다. gcc 14+ / libstdc++ 14+ 또는 clang + libc++ 18+가 필요합니다.')
  endif
endif

# MSVC 타겟이면 윈도우 공식 clang++이더라도 CMake target이 MSVC몯로 만듬
# MSVC모드일 때는 기본이 Static이고 ReflexLib 타겟밖에는 없음.
# 아마 리눅스 개열은 공유 라이브러리를 lib에 설치해서 공유하는 방식이 흔하지만.
# 윈도우에서는 그런 방식이 아니므로 기본이 정적인 듯함. 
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

gtest_dep = dependency('gtest', main: true, fallback: ['gtest', 'gtest_main_dep'], default_options: ['default_library=static'])

main_sources = [
  lex_src
]

subdir('src')

test_sources = []
test_sources += main_sources
subdir('test')

exe = executable(
  'gollang',
  main_sources,
  include_directories: inc_dir,
  install : true,
  dependencies : dependencies,
)


exe = executable(
  'gollang_test',
  test_sources,
  include_directories: inc_dir,
  install : true,
  dependencies : dependencies + gtest_dep,
)


test('basic', exe)

reflex_proj = cmake.subproject('reflex', options: opt_var)


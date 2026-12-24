project(
  'gollang',
  'cpp',
  version : '0.1',
  meson_version : '>= 1.3.0',
  default_options : ['warning_level=3', 'cpp_std=c++23'],
)

CPP = meson.get_compiler('cpp')
message('Detacted compiler:' + CPP.get_id())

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

# MSVC 타겟이면 윈도우 공식 clang++이더라도 RE/flex CMake 타겟이 MSVC용으로 만들어지며,
# 이때는 ReflexLib 타겟만 존재한다(기본이 정적). 그 외 환경은 ReflexLibStatic을 쓴다.
reflex_proj = cmake.subproject('reflex', options : opt_var)
if CPP.get_define('_MSC_VER') != ''
  reflex_lib_name = 'ReflexLib'
else
  reflex_lib_name = 'ReflexLibStatic'
endif

core_deps = [reflex_proj.dependency(reflex_lib_name).as_system()]

# magic_enum 서브프로젝트 내부에만 <ostream> 강제 포함 옵션을 적용해 로드
# meson test 명령어로 테스트하면 magic_enum 테스트까지 수행하는데 이때 ostream을 include하지 않으면 실행에 에러가 발생함.
# 우리 테스트로만 하고 싶으면 --suite gollang 추가
core_deps +=  subproject('magic_enum', default_options: ['cpp_args=-include ostream']).get_variable('magic_enum_dep').as_system()


root_inc = include_directories('.')

subdir('internal')
subdir('apps')
subdir('test')

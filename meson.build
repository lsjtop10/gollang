project(
  'gollang',
  'cpp',
  version : '0.1',
  meson_version : '>= 1.3.0',
  default_options : ['warning_level=3', 'cpp_std=c++23'],
)

CPP = meson.get_compiler('cpp')
message('Detacted compiler:' + CPP.get_id())

# Windows + clang + lld-link: meson이 b_sanitize를 링크 단계에 넘기지 않아 asan 런타임이 자동으로 붙지 않는다.
# clang에게 직접 경로를 물어 링크한다. (VS 번들 asan 라이브러리와 섞이는 것을 방지)
# add_project_link_arguments는 CMake 서브프로젝트(Reflex)에는 적용되지 않으므로 Reflex.exe는 asan 없이 링크된다.
asan_runtime_dir = ''
asan_dll = ''

fs = import('fs')

if (get_option('b_sanitize').contains('address') # -b_santitize=address
    and host_machine.system() == 'windows' 
    and CPP.get_id() == 'clang')
  foreach lib : ['clang_rt.asan_dynamic-x86_64.lib', 'clang_rt.asan_dynamic_runtime_thunk-x86_64.lib']
    lib_path = run_command(CPP.cmd_array(), '-print-file-name=' + lib, check : true).stdout().strip()
    
    if lib_path == lib
      error('asan 런타임 ' + lib + '을(를) clang에서 찾지 못했습니다.')
    endif
    
    add_project_link_arguments(lib_path, language : 'cpp')
    # .lib와 같은 폴더에 asan DLL이 있다 (-print-runtime-dir는 다른 폴더를 가리킴)
    asan_runtime_dir = fs.parent(lib_path)
    asan_dll = asan_runtime_dir / 'clang_rt.asan_dynamic-x86_64.dll'
  endforeach
  
  # MSVC STL은 asan 빌드에서 std::string/vector에 annotation을 켜는데, asan 없이 빌드된 RE/flex(CMake)와
  # annotate_string 값이 달라 링크가 실패하고 stl_asan.lib도 요구한다. 서로 맞추기 위해 끈다.
  add_global_arguments('-D_DISABLE_STL_ANNOTATION', language : 'cpp')
  # annotation을 끈 대신 STL hardening으로 operator[] 등의 범위 검사를 켠다 (범위 밖이면 즉시 종료).
  add_global_arguments('-D_MSVC_STL_HARDENING=1', language : 'cpp')
endif

cmake = import('cmake')
opt_var = cmake.subproject_options()
opt_var.set_override_option('warning_level', '0')
opt_var.set_override_option('b_sanitize', 'none')
opt_var.add_cmake_defines({
  'REFLEX_COMPILER_HAS_AVX512BW':false,
  'WITH_AVX512': false,  # 크래시 주범인 AVX-512만 끔
  'WITH_AVX2': true,     # AVX2 고속 스캐닝은 유지!
  'WITH_SIMD': true
})

reflex_cxx_flags = []

if not CPP.has_header('print')
  # clang은 libc++(LLVM 18+)로 바꿔 볼 수 있다. (gcc는 gcc 14 이상으로 올려야 함)
  # RE/flex도 같은 표준 라이브러리로 빌드해야 std::string ABI가 맞는다.
  if CPP.get_id() == 'clang' and CPP.has_header('print', args : ['-stdlib=libc++'])
    add_project_arguments('-stdlib=libc++', language : 'cpp')
    add_project_link_arguments('-stdlib=libc++', language : 'cpp')
    reflex_cxx_flags += ['-stdlib=libc++']
  else
    error('<print>를 사용할 수 없습니다. gcc 14+ / libstdc++ 14+ 또는 clang + libc++ 18+가 필요합니다.')
  endif
endif

# 리눅스(GCC libstdc++ 기반)에서 std::stacktrace 링크를 위해 추가
if host_machine.system() == 'linux'
  # GCC 14 이상은 stdc++exp, 구버전 GCC 12~13은 stdc++_libbacktrace 사용
  stacktrace_dep = CPP.find_library('stdc++exp', required: false)
  if not stacktrace_dep.found()
    stacktrace_dep = CPP.find_library('stdc++_libbacktrace', required: true)
  endif
  
  core_deps += stacktrace_dep
endif


# RE/flex 서드파티 코드의 무해한 경고 억제 (Windows clang: input.cpp의 st_size 비교가 항상 참이라는 경고)
if CPP.has_argument('-Wno-tautological-constant-out-of-range-compare')
  reflex_cxx_flags += ['-Wno-tautological-constant-out-of-range-compare']
endif
if reflex_cxx_flags.length() > 0
  opt_var.add_cmake_defines({'CMAKE_CXX_FLAGS': ' '.join(reflex_cxx_flags)})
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

# 단위 테스트 (googletest)
gtest_dep = dependency(
  'gtest',
  main : true,
  fallback : ['gtest', 'gtest_main_dep'],
  default_options : ['default_library=static'],
)

test_sources = files(
  'test_reflex-lexer-literals.cpp',
  'test_lexer-wrapper.cpp'
)

test_exe = executable(
  'gollang_test',
  test_sources,
  include_directories: root_inc,
  dependencies : [internal_dep, gtest_dep],
)

# asan DLL을 실행 파일 옆에 복사한다 (IDE 등 meson을 거치지 않고 직접 실행해도 동작하도록)
if asan_dll != ''
  fs.copyfile(asan_dll)
endif

test_env = environment()
if asan_runtime_dir != ''
  test_env.prepend('PATH', asan_runtime_dir)
endif

test('run_test', test_exe, env : test_env)

# 단위 테스트 (googletest)
gtest_dep = dependency(
  'gtest',
  main : true,
  fallback : ['gtest', 'gtest_main_dep'],
  default_options : ['default_library=static'],
)

test_exe = executable(
  'gollang_test',
  'test_literal.cpp',
  dependencies : [internal_dep, gtest_dep],
)

test('run_test', test_exe)

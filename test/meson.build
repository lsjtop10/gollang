# 단위 테스트 (googletest)
gtest_dep = dependency(
  'gtest',
  main : true,
  fallback : ['gtest', 'gtest_main_dep'],
  default_options : ['default_library=static'],
)

test_sources = files(
'test_literal.cpp'
)

test_exe = executable(
  'gollang_test',
  test_sources,
  include_directories: root_inc,
  dependencies : [internal_dep, gtest_dep],
)

test('run_test', test_exe)

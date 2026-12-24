# 렉서 등 핵심 로직을 정적 라이브러리(gollang_internal)로 묶는다.
# apps/ 의 실행 파일과 test/ 의 테스트가 모두 이 라이브러리를 사용한다.

reflex_exe = reflex_proj.target('Reflex')

# scanner.ll -> lex.yy.cpp / lex.yy.h (빌드 디렉터리에 생성)
lex_src = custom_target(
  'reflex_gen',
  input : 'scanner.ll',
  output : ['lex.yy.cpp', 'lex.yy.h'],
  command : [
    reflex_exe,
    '--outfile=@OUTPUT0@',
    '--header-file=@OUTPUT1@',
    '@INPUT@',
  ],
)

# '.'  : tokens.h 등과 lex.yy.h 를 "lex.yy.h" 로 include 하기 위함.
# '..' : RE/flex가 생성한 lex.yy.cpp 는 빌드 루트 기준 경로("internal/lex.yy.h")로
#        헤더를 include 하므로 빌드 루트도 include 경로에 있어야 한다.
internal_inc = include_directories('.', '..')

internal_lib = static_library(
  'gollang_internal',
  lex_src,
  include_directories : internal_inc,
  dependencies : reflex_deps,
)

internal_dep = declare_dependency(
  link_with : internal_lib,
  include_directories : internal_inc,
  sources : lex_src[1],   # lex.yy.h 가 먼저 생성되도록 보장
  dependencies : reflex_deps,
)

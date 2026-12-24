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

# include 규칙: 모든 프로젝트 헤더는 루트 기준 경로로 쓴다. (예: "internal/tokens.h")
#   root_inc : 프로젝트 루트(소스 루트 + 빌드 루트). 루트 meson.build 에서 정의하며
#              소비자(apps/test)에게도 노출된다.
#              빌드 루트가 있어야 생성 헤더 "internal/lex.yy.h" 도 같은 방식으로 찾는다.
#   '.'      : 라이브러리 내부 전용. 외부에는 노출하지 않아 "../" 나 짧은 이름 include를 막는다.
# 서드파티(reflex 등)는 as_system() 으로 경고 대상에서 제외한다.


internal_lib = static_library(
  'gollang_internal',
  lex_src,
  include_directories : [root_inc, include_directories('.')],
  dependencies : reflex_deps,
)

internal_dep = declare_dependency(
  link_with : internal_lib,
  include_directories : root_inc,
  sources : lex_src[1],   # lex.yy.h 가 먼저 생성되도록 보장
  dependencies : reflex_deps,
)

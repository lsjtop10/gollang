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

internal_sources += lex_src
internal_sources += files(
  'lexer.cpp',
)

internal_includes += include_directories('.')

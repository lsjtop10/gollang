# 실행 파일 gollang
executable(
  'gollang',
  'main.cpp',
  dependencies : internal_dep,
  install : true,
)

# asan DLL을 실행 파일 옆에 복사한다 (IDE 등 meson을 거치지 않고 직접 실행해도 동작하도록)
if asan_dll != ''
  fs.copyfile(asan_dll)
endif

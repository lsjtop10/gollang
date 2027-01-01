# gollang

**고릴라어**(Gorilla language)를 위한 인터프리터/컴파일러 프로젝트입니다. 고릴라어는 튜링 완전한 난해한 프로그래밍 언어(Esoteric Programming Language)로, `우호오오`로 블록을 열고 `오후우우`로 닫습니다.


언어의 구문과 어휘 규칙은 [docs/고릴라어 구문 및 어휘 사양.md](docs/고릴라어%20구문%20및%20어휘%20사양.md)에 정리되어 있습니다.

## 디렉터리 구조

```
gollang/
├── apps/            실행 파일 (gollang 진입점)
├── internal/        핵심 로직: 렉서 정의, 토큰, 유틸 (정적 라이브러리 gollang_internal)
├── test/            단위 테스트 (googletest)
├── docs/            언어 사양 문서
├── subprojects/     Meson wrap 파일 (RE/flex, googletest)
├── .github/         CI 워크플로
├── meson.build      루트 빌드 정의
└── native.ini*      Meson native file (로컬용 native.ini, 플랫폼별 예시)
```

### 빌드 구조

루트 `meson.build`가 컴파일러 검사와 RE/flex 서브프로젝트 설정을 맡고, 아래 순서로 하위 디렉터리를 처리합니다.

1. `internal/`: `scanner.ll`을 RE/flex로 변환하고 `libgollang_internal.a`를 만듭니다. 다른 타깃이 쓰는 `internal_dep` 의존성도 여기서 선언합니다.
2. `apps/`: `internal_dep`에 링크해 `gollang` 실행 파일을 만듭니다.
3. `test/`: `internal_dep`과 googletest에 링크해 `gollang_test`를 만들고 `meson test`에 등록합니다.

새 소스는 `internal/`에 두고 `internal/meson.build`의 `static_library` 소스 목록에 추가합니다. 새 테스트 파일은 `test/meson.build`의 `executable` 소스 목록에 추가합니다.

### include 규칙

프로젝트 헤더는 항상 **프로젝트 루트 기준 경로**로 include합니다. `../`를 쓴 상대 경로는 쓰지 않습니다.

```cpp
#include "internal/tokens.h"      // O
#include "internal/lex.yy.h"      // O: 빌드 디렉터리에 생성되는 헤더도 같은 방식
#include "tokens.h"               // X: 짧은 이름
#include "../internal/tokens.h"   // X: 상대 경로
```

- 루트 `meson.build`가 `root_inc = include_directories('.')`를 정의합니다. 소스 루트와 빌드 루트를 함께 가리키므로 생성 헤더도 같은 형태로 찾습니다.
- `internal_dep`은 `root_inc`만 소비자(`apps/`, `test/`)에 내보냅니다. `internal/` 자신의 디렉터리는 `gollang_internal`을 컴파일할 때만 쓰고 내보내지 않습니다.
- 서드파티(RE/flex, googletest)는 꺾쇠 `<...>`로 include합니다. RE/flex는 `as_system()`으로 선언해 경고 대상에서 제외합니다.
- 컴파일러 옵션으로는 `../` include를 막을 수 없습니다. clang-tidy에도 이를 검사하는 체크가 없어서, CI의 `include-rules` 잡이 `git grep`으로 검사하고 위반하면 실패합니다. 로컬에서는 다음 명령으로 확인할 수 있습니다.
  ```bash
  git grep -nE '^\s*#\s*include\s*"[^"]*\.\./' -- '*.h' '*.hpp' '*.cpp' '*.ll'
  ```

## 빌드 환경 구축

### 요구 사항

| 도구 | 버전 | 용도 |
|------|------|------|
| Clang / clang++ | C++23 지원 (`<print>` 사용) | 컴파일러 |
| LLVM 도구 (`llvm-ar`, `llvm-strip`, `llvm-rc`) | | 아카이버, 스트립, 리소스 컴파일러 |
| [Meson](https://mesonbuild.com/) | 1.3.0 이상 | 빌드 시스템 |
| [Ninja](https://ninja-build.org/) | | Meson 백엔드 |
| [CMake](https://cmake.org/) | | RE/flex를 서브프로젝트로 빌드할 때 필요 |
| pkg-config | | `native.ini`에서 지정함 |
| Git | | 서브프로젝트(RE/flex) 내려받기 |

RE/flex(v6.5.0)와 googletest(1.18.0)는 `subprojects/`의 wrap 파일을 통해 Meson이 자동으로 내려받으므로 따로 설치하지 않아도 됩니다. 처음 설정할 때 네트워크 연결이 필요합니다.

### Windows

1. winget으로 LLVM, CMake, Ninja, Meson을 설치합니다.
   ```powershell
   winget install LLVM.LLVM Kitware.CMake Ninja-build.Ninja mesonbuild.meson
   ```
   설치 후 터미널을 다시 열어 PATH를 갱신합니다. LLVM은 기본적으로 `C:\Program Files\LLVM`에 설치됩니다.
2. `clang++ --version`, `meson --version`으로 설치를 확인합니다.
3. `native.ini.windows.example`을 참고해 `native.ini`를 만듭니다. ([native.ini 사용법](#nativeini-사용법) 참고)

Windows에서 clang이 MSVC 호환 모드로 동작하면 `meson.build`가 이를 감지해 RE/flex의 `ReflexLib` 타겟을 사용하고, 그 외에는 `ReflexLibStatic`을 사용합니다.

### Linux / macOS

패키지 매니저로 clang, llvm, meson, ninja, cmake, pkg-config를 설치합니다.

```bash
# Debian/Ubuntu 예시
sudo apt install clang llvm meson ninja-build cmake pkg-config
```

`native.ini.linux.example`을 `native.ini`로 복사해 사용합니다. (`windres = 'llvm-rc.exe'`는 Windows 전용이라 Linux 예시에는 없습니다.)

## native.ini 사용법

`native.ini`는 Meson의 [native file](https://mesonbuild.com/Native-environments.html)로, 빌드에 사용할 툴체인을 Clang/LLVM으로 고정합니다. 내용은 다음과 같습니다.

```ini
[binaries]
c = 'clang'
cpp = 'clang++'
ar = 'llvm-ar'
strip = 'llvm-strip'
pkg-config = 'pkg-config'
windres = 'llvm-rc.exe'
```

`[binaries]`에 적힌 이름은 PATH에서 찾습니다. PATH에 LLVM이 없으면 전체 경로로 적어야 합니다.

### 설정 방법

**기본 (LLVM이 PATH에 있을 때)**

`native.ini`는 git에서 제외되므로, 플랫폼에 맞는 예시 파일(`native.ini.linux.example` 또는 `native.ini.windows.example`)을 `native.ini`로 복사해 사용합니다.

**LLVM이 PATH에 없을 때 (Windows)**

`native.ini.windows.example`을 `native.ini`로 복사하고, 맨 위에 `[constants]` 섹션을 추가해 LLVM 설치 경로를 지정합니다. 예시 파일은 `llvm_dir` 변수를 쓰지만 이를 정의하는 부분이 없으므로 직접 추가해야 합니다.

```ini
[constants]
llvm_dir = 'C:/Program Files/LLVM/bin'

[binaries]
c = llvm_dir / 'clang.exe'
cpp = llvm_dir / 'clang++.exe'
ar = llvm_dir / 'llvm-ar.exe'
strip = llvm_dir / 'llvm-strip.exe'
pkg-config = 'pkg-config'
windres = llvm_dir / 'llvm-rc.exe'
```

예시 파일에서는 `c`, `cpp`, `ar`, `strip`이 이름만 적혀 있습니다. 이 도구들도 PATH에 없다면 위처럼 `llvm_dir / '...'`로 바꿔 주세요.

### 적용

`meson setup` 때 `--native-file`로 넘깁니다. 빌드 디렉터리를 만들 때 한 번만 지정하면 됩니다. 나중에 `native.ini`를 고쳤다면 `--wipe`로 빌드 디렉터리를 다시 설정합니다.

```bash
meson setup builddir --native-file native.ini
```

## 빌드와 실행

```bash
# 1. 빌드 디렉터리 설정 (처음 한 번)
meson setup builddir --native-file native.ini

# 2. 빌드
meson compile -C builddir

# 3. 실행
./builddir/apps/gollang     # Windows: .builddirppsgollang.exe

# 4. 테스트
meson test -C builddir
```

현재 `apps/main.cpp`는 아직 아무 동작도 하지 않는 골격입니다. 렉서 동작은 `test/`의 단위 테스트로 확인합니다.

빌드 중 `internal/scanner.ll`이 RE/flex로 `lex.yy.cpp`, `lex.yy.h`로 변환됩니다. 이 파일들은 빌드 디렉터리의 `internal/` 아래에 생성되고 저장소에는 포함되지 않습니다.

### 설정 값 바꾸기

디버그/릴리스 빌드는 `buildtype` 옵션으로 고릅니다.

```bash
meson setup build-debug --native-file native.ini --buildtype=debug
meson setup build-release --native-file native.ini --buildtype=release
```

`builddir*` 이름의 디렉터리는 `.gitignore`에 들어 있어 커밋되지 않습니다.

### AddressSanitizer (ASan)

메모리 오류(버퍼 오버플로, use-after-free 등)를 찾으려면 Meson의 `b_sanitize` 옵션으로 ASan을 켭니다. 일반 빌드와 섞이지 않게 별도 빌드 디렉터리를 쓰세요.

```bash
meson setup builddir-asan --native-file native.ini \
  -Db_sanitize=address -Db_lundef=false --buildtype=debug
meson compile -C builddir-asan
meson test -C builddir-asan
```

- UBSan(정의되지 않은 동작 검사)도 함께 쓰려면 `-Db_sanitize=address,undefined`로 지정합니다.
- 이미 만든 디렉터리에는 `meson configure builddir-asan -Db_sanitize=address`로 적용할 수 있습니다.
- `-Db_lundef=false`는 clang에서 공유 라이브러리를 링크할 때 ASan과 충돌하는 `--no-undefined`를 끄는 옵션입니다. 정적 링크만 쓰는 지금은 없어도 되지만 넣어 두어도 문제없습니다.
- 계측되는 대상은 이 프로젝트의 타깃(`gollang`, `lex_lib`, 생성된 `lex.yy.cpp` 포함)입니다. CMake 서브프로젝트인 RE/flex는 계측되지 않습니다.
- 스택 트레이스가 읽기 좋도록 `--buildtype=debug`와 함께 사용하세요.

**Windows (clang + lld-link)**

```powershell
meson setup builddir-asan --native-file native.ini `
  -Db_sanitize=address -Db_vscrt=md --buildtype=debugoptimized
meson compile -C builddir-asan
meson test -C builddir-asan
```

Windows에서는 `meson.build` 상단의 asan 블록이 아래 작업을 자동으로 처리합니다. `cpp_link_args`나 PATH를 직접 설정할 필요가 없습니다.

- **링크:** Meson이 `lld-link`에는 `b_sanitize`를 링크 단계에 넘기지 않아 ASan 런타임이 자동으로 붙지 않습니다. 그래서 `clang -print-file-name=`으로 얻은
  `clang_rt.asan_dynamic-x86_64.lib`와 `clang_rt.asan_dynamic_runtime_thunk-x86_64.lib`의 절대 경로를 링크 인자로 추가합니다. Visual
  Studio에 번들된 ASan 라이브러리와 섞이는 것을 막기 위해 경로를 직접 지정합니다. 이 인자는 CMake 서브프로젝트(RE/flex)에는 적용되지 않으므로 코드 생성기 `Reflex.exe`는 ASan
  없이 링크됩니다.
- **DLL 복사:** 실행에 필요한 `clang_rt.asan_dynamic-x86_64.dll`을 `apps/`와 `test/`의 실행 파일 옆에 복사합니다. IDE에서 `meson`을 거치지 않고 exe를
  직접 실행해도 동작합니다. 동적 라이브러리에 링크하는 실행 파일을 새로 추가할 때도 같은 방식으로 복사 절차를 넣습니다.
- **STL 설정:** MSVC STL은 ASan 빌드에서 `std::string`, `std::vector`, `std::optional`에 annotation을 켜는데, ASan 없이 빌드된 RE/flex와
  `annotate_*` 값이 달라 링크가 실패합니다. 그래서 `_DISABLE_STL_ANNOTATION`으로 끕니다. 대신 `_MSVC_STL_HARDENING=1`로 `operator[]` 등의 범위 검사를
  켜서, 범위를 벗어난 접근이 있으면 즉시 종료되도록 합니다(ASan 리포트가 아니라 fast-fail입니다).
- 같은 디렉터리에서 `meson setup --wipe`를 다시 실행하면 이전 `cpp_link_args`가 남을 수 있습니다. 이전에 `cpp_link_args`를 직접 넘긴 적이 있다면
  `-Dcpp_link_args=`로 비우세요.
- Debug CRT(`/MDd`)와 충돌하므로 `-Db_vscrt=md`가 필요합니다.
- gtest는 SEH 예외를 가로채서 ASan 리포트가 보이지 않을 수 있습니다. 이때는 `gollang_test.exe --gtest_catch_exceptions=0`으로 실행하세요.

## `std::print` 사용 시 주의사항

이 프로젝트는 출력에 C++23 `<print>`(`std::print`, `std::println`)를 사용하므로 표준 라이브러리 요구 사항이 높습니다.

| 환경 | 요구 사항 |
|------|-----------|
| MSVC STL (Visual Studio) | `/std:c++latest`. Meson의 `cl`은 `cpp_std=c++23`을 받지 않으므로 `c++latest`를 지정해야 합니다. |
| libc++ (clang) | LLVM 18 이상 |
| libstdc++ | GCC 14 이상 |

- **기존 빌드 디렉터리**: Meson은 `default_options`를 처음 `setup`할 때만 적용합니다. `meson.build`의 `cpp_std`를 바꿨다면 `meson configure <디렉터리> -Dcpp_std=...`로 직접 바꾸거나 `--wipe`로 다시 설정하세요. 예전 설정이 남아 있으면 `<print>`를 찾지 못합니다.
- **한글 출력**: 소스 파일은 UTF-8로 저장하고 컴파일러에 UTF-8 옵션이 있어야 합니다. Meson은 MSVC에서 `/utf-8`을 자동으로 전달합니다. 출력이 터미널이면 `std::print`가 UTF-8을 처리하지만, 리다이렉트하는 파일이나 파이프는 바이트가 그대로 나갑니다.
- **사용자 정의 타입**: `operator<<`로는 출력되지 않습니다. `std::formatter`를 특수화해야 합니다.
- **컴파일 시간**: `<print>`와 `<format>`은 무거운 헤더입니다. 여러 파일에서 포함하면 빌드가 느려질 수 있습니다.

## 에디터 설정 (VS Code)

`.vscode/settings.json`은 clangd가 `builddir`의 `compile_commands.json`을 사용하도록 설정되어 있습니다. 코드 자동 완성을 쓰려면 `builddir`로 빌드 디렉터리를 만들어야 합니다. `.clang-format`, `.clang-tidy`로 코드 스타일과 린트 규칙을 정합니다.

## 문제 해결

- **`<print>` 헤더를 찾을 수 없음**: Clang/표준 라이브러리 버전이 C++23 `<print>`를 지원하지 않는 경우입니다. 최신 LLVM과 libc++ 또는 libstdc++ 14 이상을 사용하세요.
- **RE/flex 서브프로젝트 오류**: CMake가 설치되어 있는지, 네트워크로 GitHub에 접근할 수 있는지 확인하세요.
- **Windows에서 `llvm-rc.exe`를 찾을 수 없음**: LLVM의 `bin` 폴더가 PATH에 없는 경우입니다. 위의 `[constants]` 방식으로 경로를 지정하세요.
- **ASan 빌드 실행 시 DLL을 찾을 수 없음 (Windows, `0xC0000135`)**: `clang_rt.asan_dynamic-x86_64.dll`이 실행 파일 옆에 복사되지 않은 경우입니다. 빌드
  디렉터리에서 `meson setup --reconfigure` 후 다시 빌드하세요. 자세한 내용은 [AddressSanitizer](#addresssanitizer-asan) 항목을 참고하세요.
- **ASan 링크 오류 (`__asan_init` 미정의, `annotate_string` 불일치 등)**: 이전 `setup`의 `cpp_link_args`가 남아 있거나 Visual Studio의 ASan
  라이브러리가 먼저 잡힌 경우입니다. `meson setup --wipe ... -Dcpp_link_args=`로 다시 설정하세요.
- **AVX-512 관련 크래시**: `meson.build`에서 RE/flex의 AVX-512를 끄고 AVX2만 사용하도록 설정해 두었습니다.

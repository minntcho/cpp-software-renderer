# C++ Software Renderer Lab

그래픽스 API 없이 CPU에서 3D 모델을 픽셀로 변환하는 과정을 직접 구현하는 실습 프로젝트.

이 프로젝트는 [TinyRenderer 시작 코드](https://github.com/ssloy/tinyrenderer/blob/706b2dfecff65daeb93de568ee2c2bd87f277860/main.cpp) 및 [공식 과정](https://github.com/ssloy/tinyrenderer/blob/master/README.md)을 학습 순서의 참고 자료로 사용한다. 원본 완성 렌더러를 복사하지 않고, 별도 실습 코드와 테스트를 제공한다.

## 시작하기

C++17 컴파일러(GCC, Clang 또는 MSVC)와 CMake 3.16 이상이 필요하다.

```sh
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

실행 (Linux/macOS 또는 단일 구성 생성기): `./build/renderer_lab`

Windows Visual Studio 생성기 (PowerShell): `.\build\Debug\renderer_lab.exe`

실행한 디렉터리에 64×64 TGA 이미지(`framebuffer.tga`)가 만들어진다. TGA 뷰어 또는 이미지 편집기로 확인한다.

## 실습 방법

1. [학습 목차](lessons/README.md)에서 현재 단계의 문제와 공식 강의를 읽는다.
2. `src/exercises.cpp`의 해당 TODO를 직접 구현한다. 01단계는 완성된 시작 코드다.
3. 예: 02단계를 시작할 때 `cmake -S . -B build -DRENDERER_LESSON=2`로 재설정하고 빌드한다.
4. `ctest --test-dir build -C Debug --output-on-failure`로 검사한다. 선택한 단계까지 누적 테스트가 활성화된다. 아직 구현하지 않은 단계의 실패는 정상이다.
5. `src/main.cpp`를 수정하여 직접 이미지로도 결과를 확인한다.

기본 CI는 첫 단계만 검증한다. GitHub Actions에서 수동 실행할 때 원하는 단계 번호를 선택할 수 있다.

## 구조

- `include/renderer/image.hpp`, `src/image.cpp`: 제공되는 RGB 프레임버퍼와 TGA 저장기
- `include/renderer/exercises.hpp`: 실습 함수의 계약
- `src/exercises.cpp`: 직접 구현할 TODO
- `src/main.cpp`: 픽셀 세 개를 찍는 시작 프로그램
- `tests/test_renderer.cpp`: 단계별 검증
- `lessons/`: 한국어 과제, 힌트, 공식 강의 링크

## 학습 범위

픽셀 → 선 → 삼각형 → 무게중심 좌표 → 깊이 버퍼 → 기초 투영 → 카메라 → 조명 → 텍스처. 이후 OBJ 메시 로딩, 원근 보정 보간, 노멀 매핑, 그림자, SSAO 등을 확장한다. 이 프로젝트는 GPU 프로그래밍이 아니라 CPU 소프트웨어 렌더링의 원리를 학습한다.

좌표계는 이미지의 왼쪽 위가 (0, 0), 오른쪽으로 x, 아래로 y가 증가한다. 색상은 메모리에서 RGB이며 TGA 파일에 기록할 때 BGR로 변환한다. 카메라는 +z를 보는 학습용 규약을 사용한다.

참고: 공개 저장소이며 외부 원본 자산이나 라이브러리를 포함하지 않는다.

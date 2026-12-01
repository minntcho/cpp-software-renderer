# 실습 과정

각 단계는 이전 구현을 보존한 채 다음 기능을 추가한다. 한 단계씩 직접 구현하고 테스트한다. 아래 계약은 이 프로젝트의 학습용 좌표 규약이며 원본과 완전히 동일할 필요는 없다.

| 단계 | 구현할 것 | 공식 자료 |
|---|---|---|
| 01 | 프레임버퍼 이해 | [Introduction](https://haqr.eu/tinyrenderer/) |
| 02 | Bresenham 직선 | [Line drawing](https://haqr.eu/tinyrenderer/bresenham/) |
| 03 | 삼각형 채우기 | [Rasterization](https://haqr.eu/tinyrenderer/rasterization/) |
| 04 | 무게중심 좌표 | [Barycentric](https://haqr.eu/tinyrenderer/barycentric/) |
| 05 | 깊이 버퍼 | [Z-buffer](https://haqr.eu/tinyrenderer/z-buffer/) |
| 06 | 원근 투영 | [Naive camera](https://haqr.eu/tinyrenderer/camera-naive/) |
| 07 | 뷰 좌표 | [Camera](https://haqr.eu/tinyrenderer/camera/) |
| 08 | Lambert 조명 | [Shading](https://haqr.eu/tinyrenderer/shading/) |
| 09 | 텍스처 표본 | [Textures](https://haqr.eu/tinyrenderer/textures/) |

## 01 — 픽셀

시작 프로그램을 실행한다. 64×64 검은 이미지에 흰 점 3개가 생긴다. (7,3)을 빨간색으로 바꿔 보고, 좌표를 변경해서 이미지 원점을 확인한다. 프레임버퍼에서 (x,y)는 y * width + x 위치다. TGA 저장기는 제공된다.

## 02 — 선

목표: 두 정수 좌표 사이를 연결한다. 기울기가 가파르거나 음수인 선도 그려야 한다. 끝점 두 개와 길이 0인 선도 포함한다.
힌트: 긴 축을 매번 한 칸 이동시키고 누적 오차에 따라 짧은 축을 이동한다. 픽셀 범위 처리는 Image::set을 이용한다.
시각 검증: 중심에서 여덟 방향으로 선을 그려라.

## 03 — 삼각형

목표: 정수 격자의 내부와 경계 픽셀을 채운다. 꼭짓점 순서가 바뀌어도 결과는 같다. 넓이가 0인 삼각형은 무시한다.
힌트: 최소/최대 x,y를 이미지 경계로 제한한 뒤 각 변에 대한 부호 있는 외적을 조사한다. 정수 곱의 오버플로를 조심한다.
시각 검증: 서로 겹치는 두 삼각형을 다른 색으로 채워라.

## 04 — 무게중심 좌표

목표: 점 P를 세 꼭짓점의 가중합으로 표현한다. 외부 점도 가중치를 반환한다. 퇴화 삼각형만 false.
힌트: 세 부분 삼각형의 부호 있는 넓이를 전체 넓이로 나눈다. 가중치 합은 1이다.
확장: 가중치로 RGB 색을 보간해 삼각형을 그려라.

## 05 — 깊이

목표: 더 가까운 픽셀만 보존한다. 이 실습에서는 작은 z가 가깝다. 같은 깊이는 먼저 그린 색을 유지한다.
힌트: 이미지와 같은 크기의 배열을 무한대로 초기화한다. 좌표 범위, 배열 크기, 유한한 깊이를 검사한 뒤 갱신한다.
확장: 무게중심 가중치로 깊이를 보간하고 겹치는 삼각형의 그리기 순서를 바꿔 비교한다. 원근 투영 이후에는 올바른 깊이 표현과 보간을 추가로 공부한다.

## 06 — 원근 투영

목표: 카메라 앞의 점을 2D로 투영한다. z <= 0은 거절한다.
힌트: 닮은 삼각형으로 x/z와 y/z를 계산한다. f는 픽셀 단위 초점 거리다. 결과는 화면 중심 기준이므로 실제 그리기에서는 중심 오프셋을 적용한다.
확장: 같은 크기의 정사각형을 서로 다른 깊이에서 그려라.

## 07 — 카메라

목표: 월드 좌표를 카메라 상대 좌표로 바꾼다. 첫 실습은 위치 이동만 한다.
힌트: 점에서 카메라 위치를 뺀다.
확장: 정규직교 기저, look-at 뷰 행렬, 동차 좌표와 행렬 곱, near-plane clipping을 구현한다.

## 08 — 조명

목표: 법선 방향과 광원 방향 사이 각도에 따라 기본 색을 어둡게 한다.
힌트: 두 벡터를 단위 벡터로 만든 뒤 내적을 0~1로 제한한다. 길이 0인 벡터는 검은색 처리한다.
확장: 삼각형의 두 변 외적으로 면 법선을 계산하고 면마다 색을 바꿔라.

## 09 — 텍스처

목표: 0~1 범위 UV를 가장 가까운 텍셀에 매핑한다. 범위 밖은 clamp, v=0은 이미지 위쪽이다.
힌트: u*(width-1), v*(height-1)을 가장 가까운 정수로 반올림한다.
확장: 무게중심 보간 UV, 원근 보정 보간, TGA 읽기를 구현한다.

## 다음 단계 (자율 구현, 자동 테스트 미제공)

- OBJ의 v/vt/vn/f를 읽고 삼각형 메시를 그리기
- 정점/프래그먼트 셰이더 계약 분리
- [Tangent-space normal mapping](https://haqr.eu/tinyrenderer/tangent/)
- [Shadow mapping](https://haqr.eu/tinyrenderer/shadow/)
- [Indirect lighting / SSAO](https://haqr.eu/tinyrenderer/ssao/)
- [Toon shading](https://haqr.eu/tinyrenderer/toon/)

첫 목표는 복잡한 엔진 구조가 아니라 한 장의 이미지가 만들어지는 원리를 이해하는 것이다.

# macOS 코드 사이닝 가이드

## 개요

DBExplorer-Probe는 빌드 과정에서 `install_name_tool`로 Qt 절대경로를 `@rpath`로 변환합니다.
이 작업은 기존 코드 서명을 무효화하므로, 변환 후 반드시 재서명이 필요합니다.

> **Apple Silicon (M1/M2/M3/M4)** 에서는 모든 실행 바이너리에 최소한 ad-hoc 서명이 필수입니다.
> 서명이 무효화된 바이너리를 실행하면 macOS가 즉시 SIGKILL (exit 137)로 종료합니다.

## 현재 설정 (Ad-hoc 서명)

현재는 **무료 ad-hoc 서명** (`codesign -fs -`)을 사용합니다.

- 인증서 불필요
- 비용 없음
- 로컬 실행 및 사내 배포에 적합
- 외부 배포 시 macOS Gatekeeper 경고 발생

해당 로직은 [`cmake/fix_rpath.cmake`](../cmake/fix_rpath.cmake)의 **섹션 6**에 구현되어 있습니다.

## Developer ID 서명으로 전환하기

외부 배포 또는 Gatekeeper 경고 제거가 필요한 경우, Apple Developer ID 서명으로 전환합니다.

### 1단계: Apple Developer Program 가입

- https://developer.apple.com/programs/ 에서 가입 (연 $99)
- **Developer ID Application** 인증서 생성
- Keychain Access에 인증서 설치

### 2단계: 인증서 이름 확인

```bash
# Keychain에 설치된 Developer ID 인증서 확인
security find-identity -v -p codesigning

# 출력 예시:
# 1) ABCDEF1234... "Developer ID Application: Your Company (TEAM_ID)"
```

### 3단계: CMake 변수 설정

`fix_rpath.cmake`는 `CODESIGN_IDENTITY` 변수를 지원합니다.
빌드 시 다음과 같이 전달합니다:

```bash
# CMake configure 시 서명 ID 지정
cmake -B build-release \
  -DCMAKE_BUILD_TYPE=Release \
  -DCODESIGN_IDENTITY="Developer ID Application: Your Company (TEAM_ID)"

# 또는 환경변수 사용
export CODESIGN_IDENTITY="Developer ID Application: Your Company (TEAM_ID)"
cmake -B build-release -DCMAKE_BUILD_TYPE=Release
```

| 변수 | 기본값 | 설명 |
|------|--------|------|
| `CODESIGN_IDENTITY` | `-` (ad-hoc) | 코드사이닝에 사용할 인증서 ID |

### 4단계: 공증 (Notarization) — 선택 사항

외부 배포 시 Apple 공증도 함께 진행하면 Gatekeeper 경고가 완전히 사라집니다.

```bash
# 1. 앱을 zip으로 묶기
ditto -c -k --keepParent DBExplorer-Probe.app DBExplorer-Probe.zip

# 2. Apple에 공증 요청
xcrun notarytool submit DBExplorer-Probe.zip \
  --apple-id "your@email.com" \
  --team-id "TEAM_ID" \
  --password "app-specific-password" \
  --wait

# 3. 공증 스탬프 적용
xcrun stapler staple DBExplorer-Probe.app
```

## 서명 방식 비교

| 항목 | Ad-hoc (`-`) | Developer ID |
|------|:---:|:---:|
| **비용** | 무료 | 연 $99 |
| **인증서 필요** | ❌ | ✅ |
| **로컬 실행** | ✅ | ✅ |
| **사내 배포** | ✅ | ✅ |
| **외부 배포** | ⚠️ 경고 | ✅ |
| **Gatekeeper 통과** | ❌ | ✅ (공증 시) |
| **Apple Silicon 호환** | ✅ | ✅ |

## Windows 코드 사이닝 (참고)

Windows에서는 코드사이닝이 macOS처럼 필수는 아니지만,
배포 시 SmartScreen 경고를 제거하려면 별도 인증서가 필요합니다.

| 종류 | 비용 | 발급처 |
|------|------|--------|
| OV (Organization Validation) | 연 $200~$500 | DigiCert, Sectigo, GlobalSign 등 |
| EV (Extended Validation) | 연 $300~$600 | 위와 동일 (USB 토큰 필요) |

> EV 인증서는 SmartScreen 경고를 즉시 해제하며, OV는 일정 다운로드 수 이후 해제됩니다.
> 현재 DBExplorer-Probe의 Windows 빌드는 사내 사용 목적이므로 코드사이닝 미적용 상태입니다.

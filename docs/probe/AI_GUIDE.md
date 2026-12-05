# DBExplorer-Probe AI 연동 및 자동화 가이드 (AI Automation Guide)

본 문서는 GUI 화면을 직접 띄우지 않고, **CLI(명령줄 인터페이스) 및 헤드리스 환경**에서 DBExplorer-Probe를 실행하여 테스트 결과를 수집하고, 이를 **AI 코딩 어시스턴트(Claude, Gemini 등)**에게 전달하여 버그 분석 및 코드 수정을 자동화하는 방법을 안내합니다.

---

## 1. 개요 및 워크플로우

DBExplorer-Probe는 GUI 러너(`dbexplorer-probe.exe`)뿐만 아니라, CI/CD 및 AI 에이전트를 위한 헤드리스 CLI 인터페이스를 내장하고 있습니다.

```mermaid
flowchart LR
    A[AI Agent / Developer] -->|1. CLI 명령 실행| B(dbexplorer-probe.exe --cli)
    B -->|2. 테스트 프로세스 구동| C[Bin/Debug/tests/*.exe]
    C -->|3. Markdown 리포트 출력| D[Bin/Debug/Report/*.md]
    C -->|4. JSON 요약 / Exit Code| B
    B -->|5. 종합 결과 반환| A
    A -->|6. 리포트 분석 및 코드 패치| E[C++ 소스 코드 수정]
```

---

## 2. CLI 실행 방법 (Headless Mode)

DBExplorer-Probe 러너는 `--cli` 인수를 전달하여 헤드리스 모드로 실행할 수 있습니다.

### 2.1 기본 실행 명령

```powershell
# DBExplorer-Probe 실행 디렉토리로 이동
cd "<저장소 경로>/DBExplorer-Probe/Bin/Debug"

# 전체 활성화된 테스트 일괄 실행
.\dbexplorer-probe.exe --cli

# 특정 DB 대상 테스트만 실행 (예: Oracle)
.\dbexplorer-probe.exe --cli --db oracle

# 특정 레벨 테스트만 실행 (unit, integration, gui)
.\dbexplorer-probe.exe --cli --level unit
.\dbexplorer-probe.exe --cli --db oracle --level smoke
.\dbexplorer-probe.exe --cli --db oracle --level gui

# 특정 테스트명 검색 필터링
.\dbexplorer-probe.exe --cli --name "ConnectionDialog"

# 결과를 기계 판독용 JSON으로 stdout 출력
.\dbexplorer-probe.exe --cli --db oracle --json
```

### 2.2 CLI 옵션 상세 레퍼런스

| 옵션 | 설명 | 예시 값 |
|:---|:---|:---|
| `--cli` | CLI(헤드리스) 모드로 실행 | (필수 플래그) |
| `--db <name>` | 대상 데이터베이스 필터링 (소문자) | `oracle`, `postgresql`, `mariadb` |
| `--level <level>` | 테스트 레벨 필터링 | `unit`, `integration`, `gui` |
| `--name <substr>` | 테스트 이름 부분 일치 검색 | `Smoke`, `TableEditor` |
| `--build <config>` | 빌드 구성 선택 (기본값: `Debug`) | `Debug`, `Release` |
| `--json` | 결과를 표준 출력(stdout)에 JSON 형식으로 출력 | (플래그) |
| `--config <path>` | 사용자 지정 `test_config.json` 경로 | `C:\path\to\custom_config.json` |

### 2.3 개별 테스트 바이너리 직접 실행

러너를 거치지 않고 개별 테스트를 직접 실행할 수도 있습니다.
작업 디렉토리는 반드시 DLL들이 위치한 `Bin\Debug`여야 합니다.

```powershell
cd "<저장소 경로>/DBExplorer-Probe/Bin/Debug"

# Unit Test 직접 실행 (DB/JVM 무관)
.\tests\oracle_unit_test.exe

# Integration Smoke Test 직접 실행
.\tests\oracle_smoke_test.exe

# GUI Test 직접 실행 (GUI 환경이 없는 경우 환경변수 설정 필수)
$env:QT_QPA_PLATFORM="offscreen"
.\tests\oracle_gui_test.exe
```

---

## 3. 종료 코드 (Exit Code) 규격

DBExplorer-Probe 및 모든 하위 테스트 실행 바이너리는 표준 종료 코드를 준수합니다:

| 종료 코드 | 상태 | 의미 및 조치 가이드 |
|:---:|:---:|:---|
| **`0`** | **PASS** | 모든 검증 항목 성공. 추가 조치 불필요. |
| **`1`** | **FAIL** | 1개 이상의 검증 항목 실패. 생성된 `Report/*.md`를 열어 실패 원인(Reason) 분석 필요. |
| **`2`** | **SKIP** | 대상 DB 접속 정보가 없거나 비활성화되어 안전하게 건너뜀 (결함 아님). |

> [!IMPORTANT]
> `test_config.json`에 등록된 테스트가 `return 2`(SKIP)로 종료되면 러너는 이를 **정상 건너뜀**으로 취급하며 전체 결과 실패로 집계하지 않습니다.

---

## 4. 리포트 파일 연동 및 분석 (`Report/*.md`)

테스트가 완료되면 `Bin/Debug/Report/` 폴더에 타임스탬프가 포함된 Markdown 리포트가 생성됩니다.

### 4.1 리포트 파일 명명 규칙
- 형식: `{db}_{level}_{YYYYMMDD_HHmmss}.md`
- 예시:
  - `oracle_gui_20261117_060637.md`
  - `oracle_smoke_20261117_060641.md`
  - `postgresql_unit_20261117_061520.md`

### 4.2 리포트 내부 주요 섹션
1. **1. 테스트 실행 환경**: OS, 빌드 구성, DB 제품명 및 세부 버전, 총 소요 시간
2. **2. 결과 종합 요약**: 전체/성공/실패/건너뜀 건수 및 성공률 통계 테이블
3. **3. 상세 검증 내역**: 각 테스트 항목별
   - 검증 목적 (What)
   - 수행 방법 (How)
   - 판정 결과 및 근거 (Reason / Detail)
   - 소요 시간 (ms)

---

## 5. AI 에이전트 지시 프롬프트 템플릿

AI(Claude, Gemini 등)에게 테스트 실행 및 디버깅을 지시할 때 다음 프롬프트를 활용하십시오.

### 템플릿 1: 특정 DB 테스트 실행 및 리포트 분석
```markdown
DBExplorer-Probe의 Oracle 테스트를 실행하고 결과를 확인해줘.

1. `Bin/Debug/` 디렉토리에서 `dbexplorer-probe.exe --cli --db oracle --json` 실행
2. 만약 실패(Exit code 1)한 항목이 있다면, `Report/` 폴더에 생성된 최신 Oracle 리포트 마크다운 파일을 읽고 실패 원인을 요약해줘.
3. 원인이 되는 소스 코드 위치를 찾아 수정 계획을 제시해줘.
```

### 템플릿 2: 헤드리스 GUI 테스트 검증
```markdown
PostgreSQL GUI 테스트를 offscreen 모드로 실행해서 위젯 렌더링 및 모델 데이터가 정상인지 확인해줘.

명령어:
cd "<저장소 경로>/DBExplorer-Probe/Bin/Debug"
.\tests\pg_gui_test.exe

실행 후 생성된 최신 리포트에서 `DBInfo_CellText` 또는 `TableEditor` 단계의 검증 근거를 확인해줘.
```

### 템플릿 3: 새 DB 추가 후 일괄 검증
```markdown
새로 추가된 CUBRID의 Unit/Smoke/GUI 테스트를 검증해줘.

1. `cmake --build build --config Debug --target cubrid_unit_test cubrid_smoke_test cubrid_gui_test` 빌드
2. `Bin/Debug/tests/`에서 3개 exe 순차 실행
3. connections.json에 접속 정보가 없는 경우 정상적으로 SKIP(코드 2) 처리되는지 확인
```

---

## 6. CI/CD 파이프라인 연계 예시 (GitHub Actions / GitLab CI)

```yaml
# GitHub Actions 예시 snippet
jobs:
  test:
    runs-on: windows-latest
    steps:
      - uses: actions/checkout@v4
      - name: Build Tests
        run: |
          cmake -B build -G "Visual Studio 17 2022" -A x64
          cmake --build build --config Debug --target dbexplorer-probe
      - name: Run Unit Tests (Headless)
        run: |
          cd Bin\Debug
          .\dbexplorer-probe.exe --cli --level unit --json | Out-File -Encoding utf8 test_results.json
      - name: Archive Reports
        if: always()
        uses: actions/upload-artifact@v4
        with:
          name: probe-reports
          path: Bin/Debug/Report/*.md
```

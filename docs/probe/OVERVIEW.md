# DBExplorer-Probe

**DBExplorer Multi-Database Automated Verification Suite**  
27개 이기종 데이터베이스 플러그인의 Unit, Integration(Smoke), GUI 레벨 자동화 검증 시스템

---

## 📌 주요 특징

- **27개 이기종 DB 완벽 지원**: Oracle, PostgreSQL, MySQL, MariaDB, SQL Server, Altibase, SQLite, DuckDB, BigQuery, DB2, Vertica, Tibero, CUBRID, SAP HANA, Greenplum, Goldilocks, Teradata, Sybase ASE, Sybase IQ, Cassandra, Hive, TDV, MongoDB, Elasticsearch, SunDB, Snowflake, MachBase
- **3계층 검증 아키텍처**:
  - `Unit`: 라이브 DB 접속 없이 C++ 쿼리 빌더 및 메타데이터 파서 검증
  - `Smoke`: JDBC 및 Native 커넥터를 통한 실제 접속, 세션 관리, 메타데이터/DML 검증
  - `GUI`: `QPluginLoader` 기반 플러그인 로드, Offscreen 위젯 생성 및 `GuiModelInspector` 기반 셀 텍스트 검증
- **GUI 러너 & 헤드리스 CLI 동시 지원**: 시각적 GUI 트리 뷰어 및 CI/CD / AI 에이전트를 위한 `--cli` 모드 지원
- **구조화된 Markdown 리포트 자동 생성**: `Report/*.md`로 상세 실행 이력 보존

---

## 📚 가이드 및 문서 목록 (Documentation)

사용자 및 AI 에이전트를 위해 제공되는 상세 가이드입니다:

1. 🤖 [**AI 연동 및 자동화 가이드**](docs/AI_GUIDE.md)  
   - GUI 없이 CLI/헤드리스 환경에서 실행하는 방법
   - 표준 종료 코드(Exit Code) 및 `Report/*.md` 자동 분석 워크플로우
   - AI 에이전트 지시 프롬프트 템플릿 및 CI/CD 파이프라인 연동 예제
2. 🛠️ [**테스트 케이스 개발 및 수정 가이드**](docs/TEST_DEVELOPMENT.md)  
   - Unit / Smoke / GUI 레벨별 표준 C++ 구현 패턴 및 템플릿
   - `TestReportWriter` API 명세 및 리포트 테이블 주의사항
   - 신규 데이터베이스 테스트 추가 5단계 절차
3. ⚙️ [**설정 파일 상세 레퍼런스**](docs/CONFIG_REFERENCE.md)  
   - `connections.json` 스키마 및 27개 DB별 기본 포트/계정/JDBC 드라이버 매핑표
   - `test_config.json` 스키마 및 테스트 활성화 플래그 설명
   - 파일 배치 경로 규격
4. 🖥️ **설정 생성기 데스크톱 앱 (`dbexplorer-config-generator.exe`)**  
   - 러너(`dbexplorer-probe.exe`) 옆에 함께 배포되는 독립 실행형 C++ / Qt6 GUI 도구
   - 러너 디렉토리의 실제 `connections.json`과 `test_config.json`을 자동 감지하여 로드
   - 27개 DB 프리셋 자동 완성, 레벨별/DB별 조건부 일괄 토글, 실시간 JSON 유효성 검사 및 파일 즉시 저장

---

## 🚀 빠른 시작 (Quick Start)

### 1. 빌드
```powershell
# DBExplorer-Probe 루트 디렉토리에서 Build.bat 실행
.\Build.bat
```

### 2. GUI 러너 실행
```powershell
.\Bin\Debug\dbexplorer-probe.exe
```

### 3. CLI 헤드리스 실행 (전체 또는 특정 DB)
```powershell
cd Bin\Debug
# 전체 테스트 실행
.\dbexplorer-probe.exe --cli

# Oracle 테스트만 실행
.\dbexplorer-probe.exe --cli --db oracle

# JSON 결과 출력
.\dbexplorer-probe.exe --cli --db oracle --json
```

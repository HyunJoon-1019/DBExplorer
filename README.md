# DBExplorer

[![Interfaces](https://github.com/HyunJoon-1019/DBExplorer/actions/workflows/interfaces.yml/badge.svg)](https://github.com/HyunJoon-1019/DBExplorer/actions/workflows/interfaces.yml)
[![Docs](https://github.com/HyunJoon-1019/DBExplorer/actions/workflows/docs.yml/badge.svg)](https://github.com/HyunJoon-1019/DBExplorer/actions/workflows/docs.yml)

> **포트폴리오 공개 저장소** — 실행 화면, 아키텍처 인터페이스, 검증 스위트 문서를 담았습니다.
> 구현부는 공개하지 않습니다. 코드 리뷰나 상세 내용이 필요하시면 연락 주세요.

**29종 데이터베이스를 하나의 도구로 다루는 크로스플랫폼 DBMS 관리 도구**

Qt 6 기반으로 Windows · macOS · Linux 에서 동작합니다. 데이터베이스별 기능을 런타임에 로드되는 플러그인으로 분리해, 신규 DB 추가가 코어 수정 없이 끝나도록 설계했습니다.

![DBExplorer 메인 화면](docs/images/01-main-ui.png)

---

## 규모

| 구성 | 역할 | 규모 |
|---|---|---:|
| `SrcCore/` | 애플리케이션 · 코어 · 공용 도구 | **91,203줄** |
| `Src/` | 데이터베이스 플러그인 **29종** | **35,096줄** |
| `DBExplorer-Probe/` | 자동 검증 스위트 (385파일) | **29,364줄** |
| | | **155,663줄** |

여기에 직접 만든 기반 라이브러리 3종(**107,333줄**)을 더해 전체 **263,000줄** 규모입니다.

| 라이브러리 | 역할 |
|---|---|
| [JDBCHelper](https://github.com/HyunJoon-1019/JDBCHelper) | JNI 브리지 + 내장 JVM + SSH 터널링 |
| [DBExplorerUI](https://github.com/HyunJoon-1019/DBExplorerUI) | Qt 컴포넌트 라이브러리 42종 |
| [FileDBHelper](https://github.com/HyunJoon-1019/FileDBHelper) | DuckDB 기반 Parquet 입출력 |

---

## 플러그인 아키텍처

각 데이터베이스는 **독립된 DLL**로 빌드되어 `QPluginLoader` 로 런타임에 로드됩니다.

```
DBExplorer.exe
├─ DBExplorerCore.dll      코어 · 도구 프레임워크
├─ DBExplorerUI.dll        UI 컴포넌트
├─ JDBCHelper.dll          JDBC 접속 (내장 JVM)
├─ FileDBHelper.dll        Parquet 입출력
└─ Plugins/
   ├─ OraclePlugin.dll     ┐
   ├─ TiberoPlugin.dll     │  29개 플러그인
   ├─ AltibasePlugin.dll   │  각자 DatabasePluginInterface 구현
   └─ ... (26개 더)        ┘
```

플러그인이 구현하는 계약은 [`DatabasePluginInterface`](docs/architecture/DatabasePluginInterface.h) 하나입니다.

```cpp
class DatabasePluginInterface {
public:
    virtual QString databaseType() const = 0;
    virtual QWidget* createTool(const QString& toolName) = 0;
    virtual ConnectionDialog* createConnectionDialog(QWidget* parent) = 0;
    virtual QObject* createSchemaBrowser(QWidget* parent) = 0;

    // 선택적 기능 — 지원하지 않는 DB는 구현하지 않아도 됩니다
    virtual DBExplorer::ERQuery*            createERQuery()            const { return nullptr; }
    virtual DBExplorer::ASHMonitorQuery*    createASHMonitorQuery()    const { return nullptr; }
    virtual DBExplorer::PlanQuery*          createPlanQuery()          const { return nullptr; }
    // ... 총 17개 팩토리 메서드
};
```

**필수는 4개, 나머지 13개는 `nullptr` 기본 구현**입니다. ASH 모니터처럼 Oracle 계열에만 있는 기능은 해당 플러그인만 구현하고, 코어는 반환값이 `nullptr` 인지로 메뉴 노출 여부를 결정합니다. 덕분에 SQLite 같은 경량 DB도 같은 인터페이스로 붙습니다.

인터페이스 전문은 [`docs/architecture/`](docs/architecture/) 에 있습니다.

| 인터페이스 | 역할 |
|---|---|
| [`DatabasePluginInterface.h`](docs/architecture/DatabasePluginInterface.h) | DB 플러그인 진입점 — 팩토리 17개 |
| [`SchemaBrowserInterface.h`](docs/architecture/SchemaBrowserInterface.h) | 스키마 트리 탐색 |
| [`SqlToolInterface.h`](docs/architecture/SqlToolInterface.h) | SQL 실행 · 결과 처리 |
| [`ToolInterface.h`](docs/architecture/ToolInterface.h) | 공용 도구 수명주기 |

---

## 지원 데이터베이스

<img src="docs/images/03-database-plugins.png" align="right" width="190" alt="연결 생성 시 선택 가능한 데이터베이스">

| 분류 | 데이터베이스 |
|---|---|
| **상용 RDBMS** | Oracle · SQL Server · DB2 · Sybase ASE · Sybase IQ · Teradata · SAP HANA |
| **국산 DBMS** | Altibase · Tibero · CUBRID · Goldilocks · SunDB · MachBase |
| **오픈소스** | MySQL · MariaDB · PostgreSQL · SQLite · Greenplum |
| **클라우드 · DW** | Snowflake · Redshift · BigQuery · Vertica · TDV |
| **NoSQL · 검색** | MongoDB · Cassandra · Elasticsearch · OpenSearch |
| **분석 · 임베디드** | Apache Hive · DuckDB |
| **Generic** | 드라이버 클래스 + JDBC URL 직접 지정 |

국산 DBMS 6종을 상용 제품과 동일한 인터페이스로 다루는 점이 이 도구의 차별점입니다. 국내 현장에서는 Oracle 과 Tibero, Altibase 가 함께 쓰이는 경우가 많은데, 보통은 도구를 따로 써야 합니다.

<br clear="right"/>

---

## 주요 기능

**편집 · 조회** — SQL 에디터(구문 강조 · 자동완성 · 포매터 · Linter · 실행 이력), 테이블 에디터, 결과 그리드, Chart/Pivot, JSON 뷰

**분석** — 실행 계획 뷰어, ER 다이어그램, 스키마 비교(Code Diff), PL/SQL 도구, DB 정보

**모니터링** — 세션 · 락 · 인스턴스 · SQL · 트랜잭션 · 대기 이벤트 · ASH

**연결 관리** — 트리 / 리포트 / 카드 3가지 보기, 연결 설정 내보내기·가져오기, SSH 터널링

![연결 관리자](docs/images/02-logon.png)

**다국어** — 한국어 · 일본어 · 중국어 (각 2,514개 문자열)

---

## 자동 검증 스위트 (DBExplorer-Probe)

27종 이기종 DB를 **3계층으로 검증**하는 전용 하네스를 함께 만들었습니다. 테스트 코드만 385파일 29,364줄입니다.

![Probe Runner](docs/images/04-probe-runner.png)

| 계층 | 검증 내용 | 라이브 DB |
|---|---|:---:|
| **Unit** | C++ 쿼리 빌더, 메타데이터 파서 | 불필요 |
| **Smoke** | 실제 접속, 세션 관리, 메타데이터/DML | 필요 |
| **GUI** | `QPluginLoader` 로 플러그인 로드 → Offscreen 위젯 생성 → 셀 텍스트 검증 | 필요 |

GUI 러너와 헤드리스 CLI(`--cli`)를 모두 지원하며, 실행 결과를 Markdown 리포트로 남깁니다. CI 파이프라인에 그대로 물릴 수 있는 구조입니다.

문서: [개요](docs/probe/OVERVIEW.md) · [CLI 연동](docs/probe/AI_GUIDE.md) · [설정 레퍼런스](docs/probe/CONFIG_REFERENCE.md) · [테스트 작성](docs/probe/TEST_DEVELOPMENT.md)

---

## 빌드 환경

| 플랫폼 | 컴파일러 | Qt |
|---|---|---|
| Windows 10/11 x64 | MSVC 2022 | 6.11 |
| macOS (Apple Silicon / Intel) | Clang | 6.11 |
| Linux x64 | GCC 11+ | 6.11 |

CMake 기반이며, 플러그인은 `Bin/<CONFIG>/Plugins/<DB>/` 로 출력되어 실행 파일이 런타임에 탐색합니다.

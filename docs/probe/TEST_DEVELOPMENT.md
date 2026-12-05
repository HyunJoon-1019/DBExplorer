# DBExplorer-Probe 테스트 케이스 개발 및 수정 가이드 (Test Development Guide)

본 문서는 DBExplorer-Probe에 새로운 데이터베이스 테스트 케이스를 추가하거나, 기존 테스트 로직을 수정 및 확장할 때 지켜야 할 표준 아키텍처와 코딩 패턴을 설명합니다.

---

## 1. 테스트 계층 구조 (Test Levels)

DBExplorer-Probe는 각 데이터베이스마다 3단계의 독립된 테스트 레벨을 제공합니다.

| 레벨 | 디렉토리 | 실행 파일 접미사 | 라이브 DB 필요 | GUI 윈도우 필요 | 주요 검증 대상 |
|:---|:---|:---|:---:|:---:|:---|
| **Unit** | `tests/{db}/unit/` | `*_unit_test.exe` | ❌ | ❌ | DB 전용 Query 클래스(SchemaQuery, TableEditorQuery 등)의 SQL 문법 생성, 식별자 인용, 파서 인스턴스화 |
| **Smoke (Integration)** | `tests/{db}/smoke/` | `*_smoke_test.exe` | ✅ | ❌ | `SessionManager` 연결, 메타데이터 쿼리 실행, DML 라운드트립(INSERT/SELECT/DROP) |
| **GUI** | `tests/{db}/gui/` | `*_gui_test.exe` | ✅ | ✅ (Offscreen) | `QPluginLoader` 동적 로드, 도구 위젯 생성, 세션 주입, `GuiModelInspector` 기반 데이터 그리드 검증 |

---

## 2. TestReportWriter API 사용 표준

모든 테스트는 리포트 작성을 위해 `common/TestReportWriter.h`를 사용합니다.

### 2.1 인스턴스 초기화

```cpp
#include "TestReportWriter.h"
#include "TestBaseDir.h"

// 1) 리포트 객체 생성 (테스트 고유 ID, 저장 디렉토리)
QString reportDir = DBExplorer::testBaseDir() + "/Report";
TestReportWriter report("oracle_smoke", reportDir);

// 2) 빌드 구성 및 연결 정보 설정
#ifdef _DEBUG
report.setConfiguration("Debug");
#else
report.setConfiguration("Release");
#endif

// DB 연결 성공 후 실제 버전 문자열 반영
report.setConnectionInfo("Oracle", conn.displayName, entry.dbProductVersion);
```

### 2.2 결과 기록 메서드

#### ✅ 성공 기록 (`report.pass`)
```cpp
report.pass(
    "Connect",                          // 검증 항목명 (영문 식별자)
    "Integration/Oracle",               // 카테고리
    "Oracle DB 연결 (SessionManager)",   // 검증 목적 (What)
    QString("SessionHandle=%1, Version=%2").arg(session).arg(ver), // 판정 근거 (Detail)
    elapsedMs                           // 소요 시간 (ms)
);
```

#### ❌ 실패 기록 (`report.fail`)
```cpp
report.fail(
    "DML",
    "Integration/Oracle",
    "테이블 생성 및 데이터 삽입",
    QString("CREATE TABLE 실패: %1").arg(errorMsg),
    elapsedMs
);
```

#### ⏭ 건너뜀 기록 (`report.skip`)
접속 설정이 없거나 비활성화된 경우, 실패가 아닌 **건너뜀**으로 기록하고 프로세스 종료 코드로 **`2`**를 반환해야 합니다.
```cpp
if (targets.isEmpty()) {
    report.skip(
        "LoadConfig",
        "Integration/Oracle",
        "Oracle 커넥션 탐색",
        "connections.json에 활성화된 Oracle 항목 없음"
    );
    report.writeReport();
    return 2; // SKIP 표준 종료 코드
}
```

> [!CAUTION]
> **리포트 Markdown 테이블 주의사항**:
> Markdown 테이블 셀(`| ... |`) 내부에 원시 줄바꿈(`\n`)이나 `<br>` 태그가 직접 들어가면 Qt의 CommonMark 파서가 테이블 렌더링을 중단할 수 있습니다. `TestReportWriter` 내부의 `escapeMarkdownPipe()`가 자동으로 `\n`을 `" / "`로 치환하므로, 사용자 코드에서는 별도의 HTML `<br>` 태그를 삽입하지 마십시오.

---

## 3. 레벨별 테스트 구현 패턴

### 3.1 Unit Test 표준 패턴 (`tests/{db}/unit/main.cpp`)

라이브 DB 연결 없이 C++ 클래스의 논리적 동작만을 신속하게 검증합니다.

```cpp
// Oracle Unit Test - SQL 생성 및 메타데이터 로직을 라이브 DB 없이 검증한다.
#include "TestBaseDir.h"
#include "TestReportWriter.h"
#include "OracleSchemaQuery.h"
#include "OracleTableEditorQuery.h"
#include <QCoreApplication>
#include <QElapsedTimer>

using namespace DBExplorer;

static int g_passed = 0;
static int g_failed = 0;

static void check(bool cond, const char* name, TestReportWriter& report,
                  const QString& cat, const QString& desc, qint64 ms) {
    if (cond) {
        ++g_passed;
        report.pass(name, cat, desc, "OK", ms);
    } else {
        ++g_failed;
        report.fail(name, cat, desc, "검증 실패", ms);
    }
}

int main(int argc, char** argv) {
    QCoreApplication app(argc, argv);
    QString reportDir = DBExplorer::testBaseDir() + "/Report";
    TestReportWriter report("oracle_unit", reportDir);
    report.setConnectionInfo("Oracle", "Oracle Unit Tests", "");
    const QString CAT = "Unit/Oracle";
    QElapsedTimer t;

    // SchemaQuery 검증
    {
        OracleSchemaQuery q;
        t.start(); check(!q.querySchemas().isEmpty(), "Schema_Schemas", report, CAT, "스키마 목록 쿼리 생성", t.elapsed());
        t.start(); check(!q.queryTables("SYS").isEmpty(), "Schema_Tables", report, CAT, "테이블 목록 쿼리 생성", t.elapsed());
    }

    report.writeReport();
    return g_failed > 0 ? 1 : 0;
}
```

### 3.2 Smoke Test 표준 패턴 (`tests/{db}/smoke/main.cpp`)

`connections.json`에서 설정을 읽고, JVM 및 드라이버를 로드한 뒤 실제 DB 질의를 수행합니다.

```cpp
// 1. JVM/JDBCHelper 초기화 대기
#ifdef Q_OS_WIN
QElapsedTimer waitTimer; waitTimer.start();
while (!JDBC_IsLibraryInitialized() && waitTimer.elapsed() < 10000) {
    QThread::msleep(50);
}
if (!JDBC_IsLibraryInitialized()) {
    report.fail("JVM_Init", CAT, "JDBCHelper 초기화", "10초 타임아웃");
    report.writeReport();
    return 1;
}
#endif

// 2. connections.json 로드 & 없으면 skip
QString jsonPath = DBExplorer::testBaseDir() + "/connections.json";
QList<TestConnection> targets = loadConnections(jsonPath, DatabaseType::Oracle);
if (targets.isEmpty()) {
    report.skip("LoadConfig", CAT, "Oracle 커넥션 탐색", "JSON에 활성화된 항목 없음");
    report.writeReport();
    return 2; // 중요: return 2
}

// 3. SessionManager 연결 & 쿼리 수행
QString errorMsg;
JDBCSessionHandle session = SessionManager::instance().connect(target.info, target.dbType, "smoke", errorMsg);
if (!session) {
    report.fail("Connect", CAT, "DB 연결", "연결 실패: " + errorMsg);
    report.writeReport();
    return 1;
}
// ... 쿼리 및 DML 검증 ...
SessionManager::instance().disconnect(session);
report.writeReport();
return 0;
```

### 3.3 GUI Test 표준 패턴 (`tests/{db}/gui/main.cpp`)

플러그인 DLL 동적 로드와 위젯 렌더링, `GuiModelInspector`를 활용한 실제 셀 데이터 검증을 수행합니다.

```cpp
// 1. QApplication (GUI 지원) & Offscreen 설정
QApplication app(argc, argv);

// 2. 플러그인 로드
QString pluginPath = DBExplorer::testBaseDir() + "/Plugins/OraclePluginD.dll";
QPluginLoader loader(pluginPath);
auto* plugin = qobject_cast<DatabasePluginInterface*>(loader.instance());

// 3. 위젯 생성 및 세션 주입
QWidget* widget = plugin->createTool("DBInfoTool");
auto* toolBase = qobject_cast<ToolBase*>(widget);
if (toolBase) {
    toolBase->setSessionHandle(session);
    toolBase->onSessionChanged();
}
widget->resize(800, 600);
widget->show();

// 4. GuiModelInspector로 비동기 모델 로드 대기 및 셀 텍스트 검증
auto snap = GuiModelInspector::waitForAndCapture(widget, 1 /* 최소 1행 */, 5000 /* 최대 5초 대기 */);
if (snap.isValid && GuiModelInspector::findInAnyCell(snap, "ORCLCDB")) {
    report.pass("DBInfo_Grid", CAT, "DBInfo Grid 텍스트 검증", "PASS: 'ORCLCDB' 발견");
} else {
    report.fail("DBInfo_Grid", CAT, "DBInfo Grid 텍스트 검증", snap.errorString);
}
delete widget;
```

---

## 4. 새 데이터베이스 테스트 추가 5단계 절차

새로운 DB(예: `MyNewDB`)를 DBExplorer-Probe에 추가할 때 다음 단계를 준수하십시오.

```mermaid
flowchart TD
    S1["1. 소스 디렉토리 및 main.cpp 작성<br>(tests/mynewdb/{unit,smoke,gui}/)"] --> S2["2. CMakeLists.txt 타겟 등록<br>(tests/mynewdb/CMakeLists.txt 및 루트 CMake)"]
    S2 --> S3["3. connections.json 프로필 추가<br>(Bin/Debug/connections.json)"]
    S3 --> S4["4. test_config.json 테스트 3종 등록<br>(Bin/Debug/test_config.json)"]
    S4 --> S5["5. 빌드 및 CLI 검증 실행<br>(dbexplorer-probe.exe --cli --db mynewdb)"]
```

1. **디렉토리 생성**: `tests/mynewdb/unit/`, `tests/mynewdb/smoke/`, `tests/mynewdb/gui/` 생성.
2. **CMake 등록**:
   - `tests/mynewdb/CMakeLists.txt` 작성 (`add_executable(mynewdb_unit_test ...)` 등 3개 타겟)
   - 루트 `CMakeLists.txt`에 `add_subdirectory(tests/mynewdb)` 추가.
3. **`connections.json` 등록**: `dbType: "MyNewDB"`, 호스트, 포트, 드라이버 경로 설정.
4. **`test_config.json` 등록**:
   ```json
   { "name": "MyNewDB Unit Tests", "db": "mynewdb", "level": "unit", "exe": "mynewdb_unit_test", "requires_db": false, "requires_gui": false, "enabled": true },
   { "name": "MyNewDB Smoke Test", "db": "mynewdb", "level": "integration", "exe": "mynewdb_smoke_test", "requires_db": true, "requires_gui": false, "enabled": true },
   { "name": "MyNewDB GUI Test", "db": "mynewdb", "level": "gui", "exe": "mynewdb_gui_test", "requires_db": true, "requires_gui": true, "enabled": true }
   ```
5. **빌드 및 검증**:
   ```powershell
   cmake --build build --config Debug --target mynewdb_unit_test mynewdb_smoke_test mynewdb_gui_test
   .\Bin\Debug\dbexplorer-probe.exe --cli --db mynewdb
   ```

# DBExplorer-Probe 설정 파일 상세 레퍼런스 (Configuration Reference)

본 문서는 DBExplorer-Probe의 핵심 동작을 제어하는 두 가지 설정 파일인 `connections.json`과 `test_config.json`의 스키마 및 27개 지원 데이터베이스별 상세 파라미터를 설명합니다.

---

## 1. 파일 배치 위치 규칙

설정 파일은 실행 파일이 직접 참조할 수 있도록 **빌드 출력 디렉토리 루트**에 위치해야 합니다.

```
DBExplorer-Probe/
├── Bin/
│   ├── Debug/
│   │   ├── dbexplorer-probe.exe          (러너 실행 파일)
│   │   ├── connections.json       (단일 커넥션 프로필 설정)
│   │   ├── test_config.json      (테스트 항목 등록 및 활성화 설정)
│   │   ├── tests/
│   │   │   ├── oracle_smoke_test.exe
│   │   │   └── ...
│   │   └── Report/               (생성된 리포트 저장 폴더)
│   └── Release/
│       ├── connections.json
│       └── test_config.json
```

> [!WARNING]
> `connections.json`과 `test_config.json`을 `Bin/Debug/tests/` 하위 폴더에 복사하지 마십시오. 모든 테스트 바이너리는 상위 디렉토리(`Bin/Debug/`)에서 단일 설정 파일을 참조합니다.

---

## 2. `connections.json` 스키마 및 필드 명세

데이터베이스 연결 프로필 목록을 정의합니다.

### 2.1 최상위 구조

```json
{
  "_comment": "설명 주석",
  "version": 3,
  "connections": [
    { ... 커넥션 객체 ... }
  ]
}
```

### 2.2 커넥션 객체 공통 필드

| 필드명 | 타입 | 필수 여부 | 설명 및 예시 |
|:---|:---:|:---:|:---|
| `id` | string | **필수** | 고유 식별자 (예: `"oracle19c"`, `"pg16"`) |
| `displayName` | string | **필수** | 러너 UI 및 리포트에 표시될 이름 |
| `enabled` | boolean | **필수** | 해당 커넥션의 활성화 여부 (`true` 또는 `false`) |
| `dbType` | string | **필수** | 데이터베이스 타입 식별자 (대소문자 무관, 아래 27개 DB 목록 참조) |
| `host` | string | **필수** | 데이터베이스 서버 IP 또는 도메인 (`"localhost"`) |
| `port` | number | **필수** | 접속 포트 번호 (예: `1521`, `5432`, `3306`) |
| `username` | string | **필수** | 데이터베이스 접속 계정명 |
| `password` | string | **필수** | 데이터베이스 접속 비밀번호 |
| `database` | string | 선택 | 접속할 기본 데이터베이스명 (PostgreSQL, MySQL, SQL Server 등) |
| `driver` | object | **필수** | 드라이버 클래스 및 JAR 파일 경로 설정 |
| `timeouts` | object | 선택 | `{ "connectionMs": 10000, "queryMs": 10000 }` (밀리초) |
| `autoCommit` | boolean | 선택 | 자동 커밋 여부 (기본값: `true`) |
| `jdbcUrl` | string | 선택 | 사용자 정의 JDBC 전체 URL (지정 시 호스트/포트 대신 우선 사용) |

### 2.3 드라이버(`driver`) 하위 필드

```json
"driver": {
  "className": "oracle.jdbc.OracleDriver",
  "jarPath": "C:\\Users\\USER\\Desktop\\JDBC\\ojdbc10.jar"
}
```
- `className`: JDBC 드라이버의 FQCN (Fully Qualified Class Name)
- `jarPath`: 해당 드라이버 `.jar` 파일의 절대 경로

### 2.4 Oracle 전용 확장 필드

Oracle 데이터베이스는 연결 방식에 따라 추가 필드를 사용합니다:

```json
{
  "connectionMethod": "SID",          // "SID" 또는 "ServiceName"
  "sid": "ORCLCDB",                   // connectionMethod가 "SID"일 때 필수
  "serviceName": "freepdb1",          // connectionMethod가 "ServiceName"일 때 필수
  "authMode": "sysdba"                // "normal" 또는 "sysdba"
}
```

---

## 3. 27개 지원 데이터베이스별 기본값 레퍼런스

| DB 타입 (`dbType`) | 기본 포트 | 기본 계정 | 기본 JDBC 드라이버 클래스 (`className`) | 접속 방식 |
|:---|:---:|:---:|:---|:---:|
| **Oracle** | 1521 | `sys` / `system` | `oracle.jdbc.OracleDriver` | JDBC |
| **PostgreSQL** | 5432 | `postgres` | `org.postgresql.Driver` | JDBC |
| **MySQL** | 3306 | `root` | `com.mysql.cj.jdbc.Driver` | JDBC |
| **MariaDB** | 3306 | `root` | `org.mariadb.jdbc.Driver` | JDBC |
| **SQL Server** | 1433 | `sa` | `com.microsoft.sqlserver.jdbc.SQLServerDriver` | JDBC |
| **Altibase** | 20300 | `sys` | `Altibase.jdbc.driver.AltibaseDriver` | JDBC |
| **SQLite** | - | - | `org.sqlite.JDBC` | JDBC / Native |
| **DuckDB** | - | - | `org.duckdb.DuckDBDriver` | JDBC / Native |
| **BigQuery** | 443 | - | `com.simba.googlebigquery.jdbc.Driver` | Cloud JDBC |
| **DB2** | 50000 | `db2inst1` | `com.ibm.db2.jcc.DB2Driver` | JDBC |
| **Vertica** | 5433 | `dbadmin` | `com.vertica.jdbc.Driver` | JDBC |
| **Tibero** | 8629 | `sys` | `com.tmax.tibero.jdbc.TbDriver` | JDBC |
| **CUBRID** | 33000 | `dba` | `cubrid.jdbc.driver.CUBRIDDriver` | JDBC |
| **SAP HANA** | 39015 | `system` | `com.sap.db.jdbc.Driver` | JDBC |
| **Greenplum** | 5432 | `gpadmin` | `org.postgresql.Driver` / `com.pivotal.jdbc.GreenplumDriver` | JDBC |
| **Goldilocks** | 22581 | `test` | `sun.jdbc.goldilocks.GoldilocksDriver` | JDBC |
| **Teradata** | 1025 | `dbc` | `com.teradata.jdbc.TeraDriver` | JDBC |
| **Sybase ASE** | 5000 | `sa` | `com.sybase.jdbc4.jdbc.SybDriver` | JDBC |
| **Sybase IQ** | 2638 | `DBA` | `com.sybase.jdbc4.jdbc.SybDriver` | JDBC |
| **Cassandra** | 9042 | `cassandra` | `com.dbschema.CassandraJdbcDriver` | JDBC |
| **Hive** | 10000 | `hive` | `org.apache.hive.jdbc.HiveDriver` | JDBC |
| **TDV** | 9401 | `admin` | `cs.jdbc.driver.CompositeDriver` | JDBC |
| **MongoDB** | 27017 | `admin` | (Native Driver / `JDBCMongoDB_API` 사용) | **Native Driver** |
| **Elasticsearch** | 9200 | `elastic` | (REST API Native / `JDBCElasticsearch_API` 사용) | **Native REST** |
| **SunDB** | 1489 | `sysdba` | `com.sun.solarisdb.jdbc.SunDBDriver` | JDBC |
| **Snowflake** | 443 | `user` | `net.snowflake.client.jdbc.SnowflakeDriver` | Cloud JDBC |
| **MachBase** | 5656 | `SYS` | `com.machbase.jdbc.Driver` | JDBC |

> [!NOTE]
> **MongoDB**와 **Elasticsearch**는 JVM 및 JDBC를 거치지 않고 전용 네이티브 C++/REST 드라이버를 직접 사용합니다. 이 두 DB의 경우 `driver.className`과 `driver.jarPath`를 빈 문자열(`""`)로 둘 수 있습니다.

---

## 4. `test_config.json` 스키마 및 필드 명세

실행 대상 테스트 바이너리 목록과 레벨, 실행 조건을 정의합니다.

### 4.1 스키마 예시

```json
{
  "_comment": "DBExplorer-Probe 테스트 구성",
  "version": 3,
  "tests": [
    {
      "name": "Oracle Unit Tests",
      "db": "oracle",
      "level": "unit",
      "exe": "oracle_unit_test",
      "requires_db": false,
      "requires_gui": false,
      "enabled": true
    },
    {
      "name": "Oracle Integration Smoke",
      "db": "oracle",
      "level": "integration",
      "exe": "oracle_smoke_test",
      "requires_db": true,
      "requires_gui": false,
      "enabled": true
    },
    {
      "name": "Oracle GUI Test",
      "db": "oracle",
      "level": "gui",
      "exe": "oracle_gui_test",
      "requires_db": true,
      "requires_gui": true,
      "enabled": true
    }
  ]
}
```

### 4.2 필드 명세

| 필드명 | 타입 | 설명 |
|:---|:---:|:---|
| `name` | string | 테스트 표시 이름 (러너 UI 트리 및 CLI에 표시) |
| `db` | string | 대상 DB 식별자 (`oracle`, `postgresql` 등 소문자) |
| `level` | string | 테스트 계층 (`"unit"`, `"integration"`, `"gui"`) |
| `exe` | string | 실행 파일 기본명 (`.exe` 확장자 제외) |
| `requires_db` | boolean | 라이브 DB 커넥션이 필요한지 여부 |
| `requires_gui` | boolean | GUI 서브시스템(Offscreen QPA 포함)이 필요한지 여부 |
| `enabled` | boolean | 활성화 여부 (`false` 시 실행 큐에서 제외됨) |

---

## 5. 데스크톱 설정 생성기 (`dbexplorer-config-generator.exe`)

설정 파일을 직접 JSON 텍스트 에디터로 수정하지 않고, 러너(`dbexplorer-probe.exe`) 옆에 함께 배포되는 전용 GUI 프로그램을 통해 직관적으로 생성 및 편집할 수 있습니다.

### 5.1 실행 방법
- **위치**: `Bin/Debug/dbexplorer-config-generator.exe`
- **실행**: 파일 탐색기에서 더블 클릭하거나, 러너 프로그램의 [⚙ 설정] 다이얼로그 내부에서 **[🛠 설정 생성기 (Generator) 앱 실행]** 버튼을 클릭하여 즉시 실행 가능합니다.

### 5.2 주요 기능
1. **실제 설정 자동 감지**: 실행 시 동일 폴더(`Bin/Debug/`)에 있는 `connections.json`과 `test_config.json`을 자동으로 긁어와 화면에 바인딩합니다.
2. **27개 DB 프리셋 원클릭 적용**: 드롭다운에서 DB를 선택하면 기본 포트, 드라이버 클래스, 기본 계정 및 JAR 경로 템플릿이 자동으로 채워집니다.
3. **조건부 일괄 토글**:
   - `Unit만 켜기`, `Smoke만 켜기`, `GUI만 켜기`
   - 특정 DB(예: Oracle, PostgreSQL)의 테스트 항목들만 선택적으로 활성화
4. **즉시 저장**: `Ctrl+S` 또는 상단 [💾 저장] 버튼을 누르면 러너가 참조하는 실제 `connections.json`과 `test_config.json`에 즉시 반영됩니다.


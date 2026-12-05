#pragma once
/**
 * @file SqlToolInterface.h
 * @brief SqlTool 전용 인터페이스 — PluginManager 동적 로드 시 사용
 *
 * App(MainWindow)은 SqlTool 구현체를 직접 링크하지 않고,
 * 이 인터페이스를 통해 SqlTool의 전용 기능에 접근합니다.
 *
 * SqlTool (DLL) ─── implements ──▶ SqlToolInterface (Core 헤더)
 * MainWindow ────── uses ─────────▶ SqlToolInterface*
 */

#include <QString>
#include <QJsonArray>
#include <QtPlugin>

// Forward declarations — 실제 타입은 DLL 내부
namespace DBExplorer { class SqlQuery; }
namespace DBExplorerUI { class DBExplorerEditor; }

class SqlToolInterface {
public:
    virtual ~SqlToolInterface() = default;

    // 탭 관리
    /// 새 SQL 탭 추가, 반환값은 SqlPage* (QWidget*)
    virtual QWidget* addNewTab(const QString& title = {}) = 0;
    /// 탭 닫기 (최소 1개 유지)
    virtual void closeTab(int index) = 0;
    /// 현재 활성 페이지 위젯
    virtual QWidget* currentPage() const = 0;
    /// 열린 탭 수
    virtual int pageCount() const = 0;

    // SQL 조작
    /// 현재 탭에 SQL 텍스트 설정
    virtual void setQuery(const QString& sql) = 0;
    /// SQL 설정 후 즉시 실행
    virtual void setQueryAndExecute(const QString& sql) = 0;

    // DB 특화
    /// DB별 SqlQuery 설정 (세션 전환 시)
    virtual void setSqlQuery(DBExplorer::SqlQuery* query) = 0;
    /// 현재 SqlQuery 접근
    virtual DBExplorer::SqlQuery* sqlQuery() const = 0;
    /// DB별 SqlQuery 팩토리
    virtual DBExplorer::SqlQuery* createSqlQuery() const = 0;
    /// SqlQuery에 서버 버전 정보 주입 (인터페이스 경유 — exe가 SqlQuery 구현체를 직접 참조하지 않도록)
    virtual void setServerVersionOnQuery(DBExplorer::SqlQuery* query,
                                         int major, int minor,
                                         const QString& fullVersion) = 0;

    // 에디터 접근
    virtual DBExplorerUI::DBExplorerEditor* editor() const = 0;

    // 실행
    virtual void executeQuery() = 0;
    virtual void executeCurrentStatement() = 0;
    virtual void executeAllStatements() = 0;
    virtual void explainPlan() = 0;
    virtual void cancelExecution() = 0;
    virtual void showHistory() = 0;
    virtual void openScript() = 0;
    virtual void saveScript() = 0;
    virtual void saveScriptAs() = 0;

    // 세션 저장/복원
    /// 모든 SqlPage의 텍스트·파일 경로·커서 위치를 JSON 배열로 반환
    virtual QJsonArray saveSession() const = 0;
    /// JSON 배열에서 SqlPage 복원 (탭 추가 + 텍스트/커서 설정)
    virtual void restoreSession(const QJsonArray& pages) = 0;

    // 페이지 순회 및 이동 (전역 검색용)
    virtual QString pageText(int index) const = 0;
    virtual QString pageTitle(int index) const = 0;
    virtual void activatePageAndGoToLine(int index, int line) = 0;
};

#define DBEXPLORER_SQLTOOL_IID "com.dbexplorer.DBExplorer.SqlToolInterface/1.0"
Q_DECLARE_INTERFACE(SqlToolInterface, DBEXPLORER_SQLTOOL_IID)

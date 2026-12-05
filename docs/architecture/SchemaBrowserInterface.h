#pragma once
/**
 * @file SchemaBrowserInterface.h
 * @brief SchemaBrowser 전용 인터페이스 — PluginManager 동적 로드 시 사용
 *
 * App(MainWindow)은 SchemaBrowser 구현체를 직접 링크하지 않고,
 * 이 인터페이스를 통해 SchemaBrowser의 전용 기능에 접근합니다.
 */

#include <QString>
#include <QtPlugin>

namespace DBExplorer { class SchemaQuery; }

class SchemaBrowserInterface {
public:
    virtual ~SchemaBrowserInterface() = default;

    // 위젯 접근
    /// 트리 브라우저 위젯 (DockWidget에 배치용)
    virtual QWidget* treeBrowser() const = 0;
    /// 프로퍼티 그리드 위젯 (DockWidget에 배치용)
    virtual QWidget* propertyGrid() const = 0;

    // 세션 / DB 타입
    /// 세션 전환 시 호출 — 트리 갱신
    virtual void onSessionChanged(const QString& dbType) = 0;
    /// 세션 해제 시 호출 — 트리 초기화
    virtual void onDisconnected() = 0;
    /// DB별 SchemaQuery 팩토리
    virtual DBExplorer::SchemaQuery* createSchemaQuery() const = 0;

    /// 글로벌 객체 검색 다이얼로그 (Ctrl+Shift+O)
    virtual void showObjectSearchDialog() = 0;
};

#define DBEXPLORER_SCHEMABROWSER_IID "com.dbexplorer.DBExplorer.SchemaBrowserInterface/1.0"
Q_DECLARE_INTERFACE(SchemaBrowserInterface, DBEXPLORER_SCHEMABROWSER_IID)

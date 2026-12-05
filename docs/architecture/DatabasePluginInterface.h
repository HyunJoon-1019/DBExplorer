#pragma once

#include <QString>
#include <QWidget>
#include <QtPlugin>

#include "DBExplorerDef.h"

namespace DBExplorer { 
    class ERQuery; 
    class UnloadQuery;
    class LoadQuery;
    class SessionMonitorQuery;
    class LockMonitorQuery;
    class InstanceMonitorQuery;
    class SQLMonitorQuery;
    class TransactionMonitorQuery;
    class WaitEventMonitorQuery;
    class ASHMonitorQuery;
    class DescriptionQuery;
    class DataGenQuery;
    class SqlQuery;
    class PlanQuery;
    class DBInfoQuery;
    class SchemaQuery;
}

class DatabasePluginInterface {
public:
    virtual ~DatabasePluginInterface() = default;

    /// @brief Returns the database type this plugin handles (e.g. "Oracle", "MySQL")
    virtual QString databaseType() const = 0;

    /// @brief Factory method to create a specific tool widget for this database
    /// @param toolName The name of the tool to create (e.g. "SqlTool", "SchemaBrowser")
    /// @return A pointer to the newly created tool widget, or nullptr if unsupported.
    virtual QWidget* createTool(const QString& toolName) = 0;

    /// @brief Factory method to create the connection dialog for this database
    virtual class ConnectionDialog* createConnectionDialog(class QWidget* parent = nullptr) = 0;

    /// @brief Factory method to create the schema browser for this database
    /// @return QObject* that implements SchemaBrowserInterface
    virtual QObject* createSchemaBrowser(class QWidget* parent = nullptr) = 0;

    /// @brief Factory method to create DB-specific ERQuery for ER Viewer
    virtual DBExplorer::ERQuery* createERQuery() const { return nullptr; }

    /// @brief Factory method to create DB-specific UnloadQuery for Unload Tool
    virtual DBExplorer::UnloadQuery* createUnloadQuery() const { return nullptr; }

    /// @brief Factory method to create DB-specific LoadQuery for Load Tool
    virtual DBExplorer::LoadQuery* createLoadQuery() const { return nullptr; }

    /// @brief Factory method to create DB-specific SessionMonitorQuery for Session Monitor
    virtual DBExplorer::SessionMonitorQuery* createSessionMonitorQuery() const { return nullptr; }

    /// @brief Factory method to create DB-specific LockMonitorQuery for Lock Monitor
    virtual DBExplorer::LockMonitorQuery* createLockMonitorQuery() const { return nullptr; }

    /// @brief Factory method to create DB-specific InstanceMonitorQuery for Instance Monitor
    virtual DBExplorer::InstanceMonitorQuery* createInstanceMonitorQuery() const { return nullptr; }

    /// @brief Factory method to create DB-specific SQLMonitorQuery for SQL Monitor
    virtual DBExplorer::SQLMonitorQuery* createSQLMonitorQuery() const { return nullptr; }

    /// @brief Factory method to create DB-specific TransactionMonitorQuery for Transaction Monitor
    virtual DBExplorer::TransactionMonitorQuery* createTransactionMonitorQuery() const { return nullptr; }

    /// @brief Factory method to create DB-specific WaitEventMonitorQuery for Wait Event Monitor
    virtual DBExplorer::WaitEventMonitorQuery* createWaitEventMonitorQuery() const { return nullptr; }

    /// @brief Factory method to create DB-specific ASHMonitorQuery for ASH Monitor
    virtual DBExplorer::ASHMonitorQuery* createASHMonitorQuery() const { return nullptr; }

    /// @brief Factory method to create DB-specific DescriptionQuery
    virtual DBExplorer::DescriptionQuery* createDescriptionQuery() const { return nullptr; }

    /// @brief Factory method to create DB-specific DataGenQuery
    virtual DBExplorer::DataGenQuery* createDataGenQuery() const { return nullptr; }

    /// @brief Factory method to create DB-specific SqlQuery for SqlTool and TableEditor
    virtual DBExplorer::SqlQuery* createSqlQuery() const { return nullptr; }

    /// @brief Factory method to create DB-specific PlanQuery for PlanTool
    virtual DBExplorer::PlanQuery* createPlanQuery() const { return nullptr; }

    /// @brief Factory method to create DB-specific DBInfoQuery for DBInfoTool
    virtual DBExplorer::DBInfoQuery* createDBInfoQuery() const { return nullptr; }

    /// @brief Factory method to create DB-specific SchemaQuery for TableEditor
    virtual DBExplorer::SchemaQuery* createSchemaQuery() const { return nullptr; }
};

#define DBEXPLORER_DATABASE_PLUGIN_IID "com.dbexplorer.DBExplorer.DatabasePluginInterface/1.0"
Q_DECLARE_INTERFACE(DatabasePluginInterface, DBEXPLORER_DATABASE_PLUGIN_IID)

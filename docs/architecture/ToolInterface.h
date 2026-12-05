#pragma once

#include <QIcon>
#include <QString>
#include <QWidget>
#include <QtPlugin>

#include "DBExplorerDef.h"

class ToolInterface {
public:
    virtual ~ToolInterface() = default;
    virtual QString toolName() const = 0;
    virtual QString databaseType() const { return QString(); }
    virtual QString displayName() const = 0;
    virtual QIcon toolIcon() const { return QIcon(); }
    virtual QWidget* createWidget(QWidget* parent = nullptr) = 0;
    virtual bool supportsDatabase(const QString& dbType) const {
        Q_UNUSED(dbType); return true;
    }
};

Q_DECLARE_INTERFACE(ToolInterface, DBEXPLORER_TOOL_IID)

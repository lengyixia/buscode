#pragma once

#include <QObject>

class DiagnosticParser : public QObject
{
    Q_OBJECT
public:
    explicit DiagnosticParser(QObject *parent = nullptr);

signals:

};


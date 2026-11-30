#ifndef FILES_H
#define FILES_H

//c++
#include <vector>
//qt
#include <QString>
#include <QObject>

class QDateTime;
class QStringList;


class Files : public QObject
{
    Q_OBJECT


public:
    Files();
    static const QString &onlyName(const QString &entireFileName);
    static const QString &onlyExtension(const QString &entireFileName);
    static const QString &onlyPath(const QString &entireFileName);
};

#endif // FILES_H

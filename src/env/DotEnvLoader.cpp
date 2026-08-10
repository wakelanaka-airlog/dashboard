#include "DotEnvLoader.h"

#include <QFile>
#include <QTextStream>

namespace
{
    QString unquote(const QString& value)
    {
        if (value.length() >= 2)
        {
            const QChar first = value.front();
            const QChar last = value.back();
            if ((first == QLatin1Char('"') && last == QLatin1Char('"'))
                || (first == QLatin1Char('\'') && last == QLatin1Char('\'')))
                return value.mid(1, value.length() - 2);
        }
        return value;
    }
}

int DotEnvLoader::loadFile(const QString& path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return 0;

    int applied = 0;
    QTextStream stream(&file);
    while (!stream.atEnd())
    {
        const QString line = stream.readLine().trimmed();
        if (line.isEmpty() || line.startsWith(QLatin1Char('#')))
            continue;

        const int separator = line.indexOf(QLatin1Char('='));
        if (separator <= 0)
            continue;

        const QByteArray key = line.left(separator).trimmed().toUtf8();
        const QString value = unquote(line.mid(separator + 1).trimmed());

        if (qEnvironmentVariableIsSet(key.constData()))
            continue;

        qputenv(key.constData(), value.toUtf8());
        ++applied;
    }
    return applied;
}

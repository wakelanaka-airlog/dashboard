#include <QTemporaryFile>
#include <QTest>
#include <QTextStream>

#include "env/DotEnvLoader.h"

class DotEnvLoader_test : public QObject
{
    Q_OBJECT

private:
    static QString writeTempEnvFile(const QString& contents)
    {
        auto* file = new QTemporaryFile(QStringLiteral("XXXXXX.env"));
        file->setAutoRemove(false);
        file->open();
        file->write(contents.toUtf8());
        file->close();
        const QString path = file->fileName();
        delete file;
        return path;
    }

private slots:
    void cleanup()
    {
        qunsetenv("DOTENV_TEST_A");
        qunsetenv("DOTENV_TEST_B");
        qunsetenv("DOTENV_TEST_QUOTED");
    }

    void missingFileAppliesNothingAndDoesNotCrash()
    {
        QCOMPARE(DotEnvLoader::loadFile(QStringLiteral("/nonexistent/path/.env")), 0);
    }

    void appliesKeyValueLinesToTheEnvironment()
    {
        const QString path = writeTempEnvFile(QStringLiteral("DOTENV_TEST_A=one\nDOTENV_TEST_B=two\n"));

        QCOMPARE(DotEnvLoader::loadFile(path), 2);
        QCOMPARE(qEnvironmentVariable("DOTENV_TEST_A"), QStringLiteral("one"));
        QCOMPARE(qEnvironmentVariable("DOTENV_TEST_B"), QStringLiteral("two"));

        QFile::remove(path);
    }

    void skipsBlankLinesAndComments()
    {
        const QString path = writeTempEnvFile(QStringLiteral(
            "# a comment\n"
            "\n"
            "DOTENV_TEST_A=one\n"
            "   \n"
            "# DOTENV_TEST_B=ignored\n"));

        QCOMPARE(DotEnvLoader::loadFile(path), 1);
        QCOMPARE(qEnvironmentVariable("DOTENV_TEST_A"), QStringLiteral("one"));
        QVERIFY(!qEnvironmentVariableIsSet("DOTENV_TEST_B"));

        QFile::remove(path);
    }

    void stripsMatchingSurroundingQuotes()
    {
        const QString path = writeTempEnvFile(QStringLiteral("DOTENV_TEST_QUOTED=\"has spaces\"\n"));

        QCOMPARE(DotEnvLoader::loadFile(path), 1);
        QCOMPARE(qEnvironmentVariable("DOTENV_TEST_QUOTED"), QStringLiteral("has spaces"));

        QFile::remove(path);
    }

    void realEnvironmentVariableTakesPrecedenceOverDotEnvFile()
    {
        qputenv("DOTENV_TEST_A", "real-value");
        const QString path = writeTempEnvFile(QStringLiteral("DOTENV_TEST_A=from-file\n"));

        QCOMPARE(DotEnvLoader::loadFile(path), 0);
        QCOMPARE(qEnvironmentVariable("DOTENV_TEST_A"), QStringLiteral("real-value"));

        QFile::remove(path);
    }
};

QTEST_MAIN(DotEnvLoader_test)
#include "DotEnvLoader_test.moc"

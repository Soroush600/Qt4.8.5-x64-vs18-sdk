#include <QtCore>
#include <QtGui>
#include <QtNetwork>
#include <QtSql>
#include <QtXml>
#include <QtOpenGL>
#include <stdio.h>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    printf("QT_VERSION=%s\n", qVersion());
    printf("BuildKey=%s\n", QLibraryInfo::buildKey().toUtf8().constData());
    printf("CORE=%s\n", QCoreApplication::libraryPaths().join(";").toUtf8().constData());

    // exercise core
    QStringList l; l << "a" << "b"; QString joined = l.join("-");
    // exercise gui
    QWidget w; w.setWindowTitle("test");
    // exercise network
    QHostInfo hi = QHostInfo::fromName("localhost");
    // exercise sql
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    printf("SQL_DRIVER_AVAILABLE=%d\n", db.isValid());
    // exercise xml
    QDomDocument doc; doc.setContent(QString("<r/>"));
    printf("ALL_MODULES_OK joined=%s host=%s\n", qPrintable(joined), qPrintable(hi.hostName()));

    // exercise opengl
#ifdef QT_OPENGL_LIB
    QGLWidget glw;
    bool glok = glw.isValid();
    printf("OPENGL_VALID=%d\n", glok);
    if (glok) {
        glw.makeCurrent();
        printf("OPENGL_VERSION=%s\n", (const char*)glGetString(GL_VERSION));
        printf("OPENGL_VENDOR=%s\n", (const char*)glGetString(GL_VENDOR));
    }
#else
    printf("OPENGL_VALID=-1 (module disabled)\n");
#endif
    return 0;
}

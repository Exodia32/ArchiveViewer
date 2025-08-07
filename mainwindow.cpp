#include "mainwindow.h"
#include <QFileInfo>
#include <QMimeData>
#include <QDir>
#include <QProcess>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setAcceptDrops(true);
    setWindowTitle("Arşiv Görüntüleyici");
    resize(800, 600);
}

MainWindow::~MainWindow() {}

void MainWindow::dragEnterEvent(QDragEnterEvent *event)
{
    if (event->mimeData()->hasUrls()) {
        QString filePath = event->mimeData()->urls().first().toLocalFile();
        if (filePath.endsWith(".tar.gz"))
            event->acceptProposedAction();
    }
}

void MainWindow::dropEvent(QDropEvent *event)
{
    QString filePath = event->mimeData()->urls().first().toLocalFile();
    QString extractedPath = extractTarGz(filePath);
    if (extractedPath.isEmpty()) return;

    if (treeView) {
        delete treeView;
        treeView = nullptr;
    }

    model = new QFileSystemModel(this);
    model->setRootPath(extractedPath); // çıkarılan klasör

    treeView = new QTreeView(this);
    treeView->setModel(model);
    treeView->setRootIndex(model->index(extractedPath)); // o klasörü göster
    setCentralWidget(treeView);
}


QString MainWindow::extractTarGz(const QString &filePath)
{
    QFileInfo fileInfo(filePath);
    QString destinationDir = fileInfo.absolutePath();

    // .tar.gz -> base name (örn. "dosya")
    QString baseName = fileInfo.completeBaseName();
    QString outFolder = destinationDir + "/" + baseName;

    QDir().mkpath(outFolder); // klasör yoksa oluştur

    QStringList args = { "-xzf", filePath, "-C", outFolder };

    QProcess tar;
    tar.start("tar", args);
    tar.waitForFinished();

    if (tar.exitCode() == 0) {
        return outFolder; // Çıkan klasörün yolu dönülüyor
    } else {
        qDebug() << "Çıkarma hatası:" << tar.readAllStandardError();
        return QString();
    }
}



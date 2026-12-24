#include "mainwindow.h"

#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QMessageBox>
#include "../include/Library.h"
#include <string>

using namespace std;

namespace{
    QString findDataFile(const QString& fileName){
        QStringList startPaths;
        startPaths << QDir::currentPath() << QCoreApplication::applicationDirPath();
        for(const QString& startPath : startPaths){
            QDir directory(startPath);
            for(int depth = 0; depth < 7; ++depth){
                const QString candidate = directory.filePath("data/" + fileName);
                if(QFileInfo::exists(candidate)){
                    return QDir::cleanPath(candidate);
                }
                if(!directory.cdUp()){
                    break;
                }
            }
        }
        return QString();
    }

}

int main(int argc, char *argv[]){
    QApplication a(argc, argv);
    a.setStyleSheet(
        "QMessageBox {"
        "  min-width: 480px;"
        "  min-height: 180px;"
        "}"
        "QMessageBox QLabel {"
        "  min-width: 430px;"
        "  font-size: 12pt;"
        "}"
        "QMessageBox QPushButton {"
        "  min-width: 90px;"
        "  min-height: 32px;"
        "  font-size: 11pt;"
        "}"
    );
    Library library;
    string error;
    QString filePath = findDataFile("books.txt");
    if(filePath.isEmpty()){
        QMessageBox::warning(nullptr, "Không tìm thấy dữ liệu", "Không tìm thấy tệp danh sách sách (books.txt).");
    }else if(!library.loadBooksFromFile(filePath.toStdString(), error)){
        QMessageBox::warning(nullptr, "Lỗi tải dữ liệu", QString::fromStdString(error));
    }

    filePath = findDataFile("readers.txt");
    if(filePath.isEmpty()){
        QMessageBox::warning(nullptr, "Không tìm thấy dữ liệu", "Không tìm thấy tệp danh sách độc giả (readers.txt).");
    }else if(!library.loadReadersFromFile(filePath.toStdString(), error)){
        QMessageBox::warning(nullptr, "Lỗi tải dữ liệu", QString::fromStdString(error));
    }

    filePath = findDataFile("borrow_slips.txt");
    if(filePath.isEmpty()){
        QMessageBox::warning(nullptr, "Không tìm thấy dữ liệu", "Không tìm thấy tệp danh sách phiếu mượn (borrow_slips.txt).");
    }else if(!library.loadBorrowSlipsFromFile(filePath.toStdString(), error)){
        QMessageBox::warning(nullptr, "Lỗi tải dữ liệu", QString::fromStdString(error));
    }
    MainWindow w(library);
    w.show();
    return QApplication::exec();
}

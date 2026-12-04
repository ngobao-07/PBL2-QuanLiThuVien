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
    Library library;
    string error;
    QString filePath = findDataFile("books.txt");
    if(filePath.isEmpty()){
        QMessageBox::warning(nullptr, "Không tìm thấy dữ liệu", "Không tìm thấy file books.txt.");
    }else if(!library.books().loadFromFile(filePath.toStdString(), error)){
        QMessageBox::warning(nullptr, "Lỗi tải dữ liệu", QString::fromStdString(error));
    }

    filePath = findDataFile("readers.txt");
    if(filePath.isEmpty()){
        QMessageBox::warning(nullptr, "Không tìm thấy dữ liệu", "Không tìm thấy file readers.txt.");
    }else if(!library.readers().loadFromFile(filePath.toStdString(), error)){
        QMessageBox::warning(nullptr, "Lỗi tải dữ liệu", QString::fromStdString(error));
    }

    filePath = findDataFile("borrow_slips.txt");
    if(filePath.isEmpty()){
        QMessageBox::warning(nullptr, "Không tìm thấy dữ liệu", "Không tìm thấy file borrow_slips.txt.");
    }else if(!library.borrows().loadFromFile(filePath.toStdString(), error)){
        QMessageBox::warning(nullptr, "Lỗi tải dữ liệu", QString::fromStdString(error));
    }
    MainWindow w(library);
    w.show();
    return QApplication::exec();
}

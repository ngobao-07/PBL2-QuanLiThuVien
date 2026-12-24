#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "BorrowDialog.h"
#include "ReaderDialog.h"
#include "../include/Library.h"

#include <QStringList>
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QFileDialog>
#include <QDir>
#include <QFileInfo>
#include <QCoreApplication>
#include <QPushButton>
#include <cstddef>
#include <string>
#include <vector>

using namespace std;

namespace{
    QString toQString(const string& value){
        return QString::fromStdString(value);
    }

    string toString(const QString& value){
        return value.toStdString();
    }

    QString findDataDirectory(){
        QStringList startPaths;
        startPaths << QDir::currentPath() << QCoreApplication::applicationDirPath();
        for(const QString& startPath : startPaths){
            QDir directory(startPath);
            for(int depth = 0; depth < 7; ++depth){
                if(QFileInfo::exists(directory.filePath("data"))){
                    return QDir::cleanPath(directory.filePath("data"));
                }
                if(!directory.cdUp()){
                    break;
                }
            }
        }
        return QString();
    }
}

MainWindow::MainWindow(Library& library, QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow),
    m_library(library){
    ui->setupUi(this);
    ui->tableBooks->setHorizontalHeaderLabels(QStringList() << "Mã sách" << "Tên sách" << "Tác giả" << "Thể loại" << "Số lượng" << "Còn lại");
    ui->tableBooks->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableBooks->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableBooks->setSelectionMode(QAbstractItemView::SingleSelection);
    renderBooks();
}

MainWindow::~MainWindow(){
    delete ui;
}

void MainWindow::on_btnAdd_clicked(){
    Book book;
    book.setBookID(toString(ui->txtBookId->text().trimmed()));
    book.setTitle(toString(ui->txtTitle->text().trimmed()));
    book.setAuthor(toString(ui->txtAuthor->text().trimmed()));
    book.setCategory(toString(ui->txtCategory->text().trimmed()));

    const QString quantityText = ui->txtQuantity->text().trimmed();
    if(quantityText.isEmpty()){
        QMessageBox::warning(this, "Dữ liệu không hợp lệ", "Tổng số lượng không được để trống.");
        return;
    }
    bool quantityOK = false;
    const int quantity = quantityText.toInt(&quantityOK);
    if(!quantityOK){
        QMessageBox::warning(this, "Dữ liệu không hợp lệ", "Tổng số lượng phải là số nguyên.");
        return;
    }
    const QString availableText = ui->txtAvailable->text().trimmed();
    if(availableText.isEmpty()){
        QMessageBox::warning(this, "Dữ liệu không hợp lệ", "Số lượng còn lại không được để trống.");
        return;
    }
    bool availableOK = false;
    const int available = availableText.toInt(&availableOK);
    if(!availableOK){
        QMessageBox::warning(this, "Dữ liệu không hợp lệ", "Số lượng còn lại phải là số nguyên.");
        return;
    }
    book.setQuantity(quantity);
    book.setAvailableQuantity(available);

    string error;
    bool saved = false;
    const bool addingBook = editingRow < 0;
    if(editingRow >= 0){
        const vector<Book> books = m_library.books().records();
        if(editingRow >= static_cast<int>(books.size())){
            QMessageBox::critical(this, "Lỗi cập nhật", "Không tìm thấy sách đang được sửa.");
            return;
        }
        saved = m_library.books().updateRecord(books[editingRow].getBookID(), book, error);
    }else{
        saved = m_library.books().addRecord(book, error);
    }
    if(!saved){
        QMessageBox::warning(this, "Không thể lưu sách", QString::fromStdString(error));
        return;
    }
    renderBooks();
    clearBookForm();
    m_library.markBooksDirty();
    if(addingBook){
        QMessageBox::information(this, "Thêm sách thành công", "Sách đã được thêm vào danh sách.");
    }
}

void MainWindow::on_btnSave_clicked(){
    QString defaultPath = "books.txt";
    QStringList startPaths;
    startPaths << QDir::currentPath() << QCoreApplication::applicationDirPath();
    for(const QString& startPath : startPaths){
        QDir directory(startPath);
        for(int depth = 0; depth < 7; ++depth){
            const QString candidate = directory.filePath("data/books.txt");
            if(QFileInfo::exists(candidate)){
                defaultPath = QDir::cleanPath(candidate);
                break;
            }
            if(!directory.cdUp()){
                break;
            }
        }
        if(defaultPath != "books.txt"){
            break;
        }
    }
    const QString filePath = QFileDialog::getSaveFileName(this, "Lưu danh sách sách", defaultPath, "Tệp văn bản (*.txt)");
    if(filePath.isEmpty()){
        return;
    }
    string error;
    if(!m_library.books().saveToFile(toString(filePath), error)){
        QMessageBox::critical(this, "Lỗi lưu tệp", QString::fromStdString(error));
        return;
    }
    m_library.markBooksSaved();
    QMessageBox::information(this, "Đã lưu", "Danh sách đã được lưu.");
}

void MainWindow::on_btnReload_clicked(){
    const QString filePath = QFileDialog::getOpenFileName(this, "Mở danh sách sách", QString(), "Tệp văn bản (*.txt)");
    if(filePath.isEmpty()){
        return;
    }
    string error;
    if(!m_library.loadBooksFromFile(toString(filePath), error)){
        QMessageBox::warning(this, "Tệp không hợp lệ", QString::fromStdString(error));
        return;
    }
    renderBooks();
    clearBookForm();
    m_library.markBooksSaved();
    QMessageBox::information(this, "Đã đọc tệp", "Danh sách sách đã được tải.");
}

void MainWindow::on_btnSearch_clicked(){
    const QString query = ui->txtSearch->text().trimmed();
    int visibleRows = 0;
    for(int row = 0; row < ui->tableBooks->rowCount(); ++row){
        const QTableWidgetItem *id = ui->tableBooks->item(row, 0);
        const QTableWidgetItem *title = ui->tableBooks->item(row, 1);
        const bool matches = query.isEmpty() ||
            (id != nullptr && id->text().contains(query, Qt::CaseInsensitive)) ||
            (title != nullptr && title->text().contains(query, Qt::CaseInsensitive));
        ui->tableBooks->setRowHidden(row, !matches);
        if(matches){
            ++visibleRows;
        }
    }
    if(!query.isEmpty() && visibleRows == 0){
        QMessageBox::information(this, "Không tìm thấy", "Không có sách khớp với từ khóa.");
    }
}

void MainWindow::on_btnShowAll_clicked(){
    ui->txtSearch->clear();
    for(int row = 0; row < ui->tableBooks->rowCount(); ++row){
        ui->tableBooks->setRowHidden(row, false);
    }
}

void MainWindow::on_btnDelete_clicked(){
    const int row = ui->tableBooks->currentRow();
    const vector<Book> books = m_library.books().records();
    if(row < 0 || row >= static_cast<int>(books.size())){
        QMessageBox::warning(this, "Chưa chọn sách", "Hãy chọn một dòng sách cần xóa.");
        return;
    }
    QMessageBox confirmation(QMessageBox::Question, "Xác nhận xóa", "Bạn có chắc muốn xóa sách đã chọn?", QMessageBox::NoButton, this);
    QPushButton* confirmButton = confirmation.addButton("Có", QMessageBox::YesRole);
    confirmation.addButton("Không", QMessageBox::NoRole);
    confirmation.exec();
    if(confirmation.clickedButton() != confirmButton){
        return;
    }
    string error;
    if(!m_library.removeBook(books[row].getBookID(), error)){
        QMessageBox::warning(this, "Không thể xóa sách", QString::fromStdString(error));
        return;
    }
    renderBooks();
    clearBookForm();
}

void MainWindow::on_btnEdit_clicked(){
    const int row = ui->tableBooks->currentRow();
    const vector<Book> books = m_library.books().records();
    if(row < 0 || row >= static_cast<int>(books.size())){
        QMessageBox::warning(this, "Chưa chọn sách", "Hãy chọn dòng sách cần sửa.");
        return;
    }
    const Book& book = books[row];
    ui->txtBookId->setText(toQString(book.getBookID()));
    ui->txtTitle->setText(toQString(book.getTitle()));
    ui->txtAuthor->setText(toQString(book.getAuthor()));
    ui->txtCategory->setText(toQString(book.getCategory()));
    ui->txtQuantity->setText(QString::number(book.getQuantity()));
    ui->txtAvailable->setText(QString::number(book.getAvailableQuantity()));
    editingRow = row;
    ui->btnAdd->setText("Cập nhật sách");
    ui->btnSort->setEnabled(false);
}

void MainWindow::on_btnClear_clicked(){
    clearBookForm();
}

void MainWindow::on_btnSort_clicked(){
    const int sortColumn = ui->comboSortColumn->currentIndex();
    m_library.books().sortByColumn(sortColumn, false);
    m_library.markBooksDirty();
    renderBooks();
    on_btnSearch_clicked();
}

void MainWindow::on_btnSortDescending_clicked(){
    const int sortColumn = ui->comboSortColumn->currentIndex();
    m_library.books().sortByColumn(sortColumn, true);
    m_library.markBooksDirty();
    renderBooks();
    on_btnSearch_clicked();
}

void MainWindow::on_btnBorrowManagement_clicked(){
    if(m_library.books().empty()){
        QMessageBox::warning(this, "Chưa có danh sách sách", "Hãy mở danh sách sách trước khi lập phiếu mượn.");
        return;
    }
    BorrowDialog dialog(m_library, this);
    dialog.exec();
    renderBooks();
}

void MainWindow::on_btnReaderManagement_clicked(){
    ReaderDialog dialog(m_library, this);
    dialog.exec();
}

void MainWindow::clearBookForm(){
    ui->txtBookId->clear();
    ui->txtTitle->clear();
    ui->txtAuthor->clear();
    ui->txtCategory->clear();
    ui->txtQuantity->clear();
    ui->txtAvailable->clear();
    editingRow = -1;
    ui->btnAdd->setText("Thêm sách");
    ui->btnSort->setEnabled(true);
}

void MainWindow::renderBooks(){
    const vector<Book> books = m_library.books().records();
    ui->tableBooks->setRowCount(static_cast<int>(books.size()));
    for(int row = 0; row < static_cast<int>(books.size()); ++row){
        const Book& book = books[static_cast<size_t>(row)];
        const QStringList values{
            toQString(book.getBookID()),
            toQString(book.getTitle()),
            toQString(book.getAuthor()),
            toQString(book.getCategory()),
            QString::number(book.getQuantity()),
            QString::number(book.getAvailableQuantity())
        };
        for(int column = 0; column < values.size(); ++column){
            ui->tableBooks->setItem(row, column, new QTableWidgetItem(values[column]));
        }
        ui->tableBooks->setRowHidden(row, false);
    }
}

void MainWindow::closeEvent(QCloseEvent *event){
    if(!m_library.hasUnsavedChanges()){
        event->accept();
        return;
    }

    QMessageBox confirmation(
        QMessageBox::Question,
        "Dữ liệu chưa được lưu",
        "Bạn có dữ liệu chưa lưu. Bạn có muốn lưu trước khi thoát không?",
        QMessageBox::NoButton,
        this
    );
    QPushButton *saveButton = confirmation.addButton("Lưu", QMessageBox::YesRole);
    confirmation.addButton("Không lưu", QMessageBox::DestructiveRole);
    confirmation.addButton("Hủy", QMessageBox::RejectRole);
    confirmation.exec();

    if(confirmation.clickedButton() == saveButton){
        if(saveAllChanges()){
            event->accept();
        }else{
            event->ignore();
        }
    }else if(confirmation.clickedButton()->text() == "Không lưu"){
        event->accept();
    }else{
        event->ignore();
    }
}

bool MainWindow::saveAllChanges(){
    const QString dataDirectory = findDataDirectory();
    if(dataDirectory.isEmpty()){
        QMessageBox::critical(this, "Không thể lưu", "Không tìm thấy thư mục data của chương trình.");
        return false;
    }

    string error;
    if(m_library.hasUnsavedBooks()
        && !m_library.books().saveToFile(dataDirectory.toStdString() + "/books.txt", error)){
        QMessageBox::critical(this, "Lỗi lưu danh sách sách", QString::fromStdString(error));
        return false;
    }
    if(m_library.hasUnsavedReaders()
        && !m_library.readers().saveToFile(dataDirectory.toStdString() + "/readers.txt", error)){
        QMessageBox::critical(this, "Lỗi lưu danh sách độc giả", QString::fromStdString(error));
        return false;
    }
    if(m_library.hasUnsavedBorrows()
        && !m_library.borrows().saveToFile(dataDirectory.toStdString() + "/borrow_slips.txt", error)){
        QMessageBox::critical(this, "Lỗi lưu danh sách phiếu mượn", QString::fromStdString(error));
        return false;
    }

    m_library.markBooksSaved();
    m_library.markReadersSaved();
    m_library.markBorrowsSaved();
    return true;
}

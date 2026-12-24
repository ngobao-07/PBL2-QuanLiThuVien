#include "BorrowDialog.h"
#include "ui_BorrowDialog.h"

#include <QAbstractItemView>
#include <QCoreApplication>
#include <QDate>
#include <QDir>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QFileInfo>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QComboBox>
#include <QVBoxLayout>
#include "../include/Library.h"
#include <cstddef>
#include <string>
#include <vector>

using namespace std;

namespace{
    QString toQString(const string& value){
        return QString::fromStdString(value);
    }
}

BorrowDialog::BorrowDialog(Library& library, QWidget *parent) :
    QDialog(parent),
    m_library(library),
    m_borrowTable(nullptr),
    m_slipIdEdit(nullptr),
    m_readerIdEdit(nullptr),
    m_bookIdEdit(nullptr),
    m_borrowDateEdit(nullptr),
    m_dueDateEdit(nullptr),
    m_searchEdit(nullptr),
    m_readerFileButton(nullptr),
    m_sortColumn(nullptr),
    m_sortButton(nullptr),
    ui(nullptr){
    buildInterface();
    m_readerFilePath = findDefaultFile("readers.txt");
    m_borrowFilePath = findDefaultFile("borrow_slips.txt");
    renderRecords();
    m_readerFileButton->setText("Độc giả: " + QString::number(m_library.readers().records().size()));
}

BorrowDialog::~BorrowDialog(){
    delete ui;
}

void BorrowDialog::buildInterface(){
    ui = new Ui::BorrowDialog();
    ui->setupUi(this);
    m_borrowTable = ui->m_borrowTable;
    m_slipIdEdit = ui->m_slipIdEdit;
    m_readerIdEdit = ui->m_readerIdEdit;
    m_bookIdEdit = ui->m_bookIdEdit;
    m_borrowDateEdit = ui->m_borrowDateEdit;
    m_dueDateEdit = ui->m_dueDateEdit;
    m_searchEdit = ui->m_searchEdit;
    m_readerFileButton = ui->m_readerFileButton;
    m_sortColumn = ui->m_sortColumn;
    m_sortButton = ui->sortButton;

    m_borrowTable->setColumnCount(7);
    m_borrowTable->setHorizontalHeaderLabels(
        QStringList() << "Mã phiếu" << "Mã độc giả" << "Mã sách" << "Ngày mượn"
                      << "Hạn trả" << "Ngày trả" << "Trạng thái"
    );
    m_borrowTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    connect(ui->addButton, &QPushButton::clicked, this, &BorrowDialog::addBorrow);
    connect(ui->clearButton, &QPushButton::clicked, this, &BorrowDialog::clearForm);
    connect(m_readerFileButton, &QPushButton::clicked, this, &BorrowDialog::openReaderFile);
    connect(ui->searchButton, &QPushButton::clicked, this, &BorrowDialog::searchRecords);
    connect(m_searchEdit, &QLineEdit::returnPressed, this, &BorrowDialog::searchRecords);
    connect(ui->showAllButton, &QPushButton::clicked, this, &BorrowDialog::showAllRecords);
    connect(ui->returnButton, &QPushButton::clicked, this, &BorrowDialog::returnBook);
    connect(ui->deleteButton, &QPushButton::clicked, this, &BorrowDialog::deleteBorrow);
    connect(ui->openButton, &QPushButton::clicked, this, &BorrowDialog::openBorrowFile);
    connect(ui->saveButton, &QPushButton::clicked, this, &BorrowDialog::saveBorrowFile);
    connect(m_sortButton, &QPushButton::clicked, this, &BorrowDialog::sortRecords);
    connect(ui->sortDescendingButton, &QPushButton::clicked, this, &BorrowDialog::sortRecordsDescending);
}

void BorrowDialog::sortRecords(){
    m_library.borrows().sortByColumn(m_sortColumn->currentIndex(), false);
    m_library.markBorrowsDirty();
    renderRecords();
}

void BorrowDialog::sortRecordsDescending(){
    m_library.borrows().sortByColumn(m_sortColumn->currentIndex(), true);
    m_library.markBorrowsDirty();
    renderRecords();
}

void BorrowDialog::addBorrow(){
    BorrowSlip slip;
    slip.setSlipID(m_slipIdEdit->text().trimmed().toStdString());
    slip.setReaderID(m_readerIdEdit->text().trimmed().toStdString());
    slip.setBookID(m_bookIdEdit->text().trimmed().toStdString());
    slip.setBorrowDate(m_borrowDateEdit->text().trimmed().toStdString());
    slip.setDueDate(m_dueDateEdit->text().trimmed().toStdString());
    slip.setReturnDate("");
    slip.setStatus("Dang Muon");
    string error;
    if(!m_library.createBorrow(slip, error)){
        QMessageBox::warning(this, "Không thể lập phiếu", QString::fromStdString(error));
        return;
    }
    renderRecords();
    clearForm();
}

void BorrowDialog::returnBook(){
    const int row = m_borrowTable->currentRow();
    const vector<BorrowSlip> slips = m_library.borrows().records();
    if(row < 0 || row >= static_cast<int>(slips.size())){
        QMessageBox::warning(this, "Chưa chọn phiếu", "Hãy chọn phiếu mượn cần trả.");
        return;
    }
    const BorrowSlip& selected = slips[static_cast<size_t>(row)];
    if(selected.getStatus() != "Dang Muon"){
        QMessageBox::information(this, "Phiếu đã trả", "Phiếu mượn này đã được trả trước đó.");
        return;
    }

    const QString returnDate = QDate::currentDate().toString("dd-MM-yyyy");
    string error;
    if(!m_library.returnBorrow(selected.getSlipID(), returnDate.toStdString(), error)){
        QMessageBox::warning(this, "Không thể trả sách", QString::fromStdString(error));
        return;
    }
    renderRecords();
}

void BorrowDialog::deleteBorrow(){
    const int row = m_borrowTable->currentRow();
    const vector<BorrowSlip> slips = m_library.borrows().records();
    if(row < 0 || row >= static_cast<int>(slips.size())){
        QMessageBox::warning(this, "Chưa chọn phiếu", "Hãy chọn phiếu cần xóa.");
        return;
    }
    QMessageBox confirmation(QMessageBox::Question, "Xác nhận xóa", "Bạn có chắc muốn xóa phiếu đã chọn?", QMessageBox::NoButton, this);
    QPushButton* confirmButton = confirmation.addButton("Có", QMessageBox::YesRole);
    confirmation.addButton("Không", QMessageBox::NoRole);
    confirmation.exec();
    if(confirmation.clickedButton() != confirmButton){
        return;
    }

    string error;
    if(!m_library.removeBorrow(slips[static_cast<size_t>(row)].getSlipID(), error)){
        QMessageBox::warning(this, "Không thể xóa phiếu", QString::fromStdString(error));
        return;
    }
    renderRecords();
}

void BorrowDialog::searchRecords(){
    const QString query = m_searchEdit->text().trimmed();
    const vector<BorrowSlip> slips = m_library.borrows().records();
    for(int row = 0; row < static_cast<int>(slips.size()); ++row){
        const BorrowSlip& slip = slips[static_cast<size_t>(row)];
        const bool matches = query.isEmpty() ||
            toQString(slip.getSlipID()).contains(query, Qt::CaseInsensitive) ||
            toQString(slip.getReaderID()).contains(query, Qt::CaseInsensitive) ||
            toQString(slip.getBookID()).contains(query, Qt::CaseInsensitive);
        m_borrowTable->setRowHidden(row, !matches);
    }
}

void BorrowDialog::showAllRecords(){
    m_searchEdit->clear();
    for(int row = 0; row < static_cast<int>(m_library.borrows().records().size()); ++row){
        m_borrowTable->setRowHidden(row, false);
    }
}

void BorrowDialog::openBorrowFile(){
    const QString filePath = QFileDialog::getOpenFileName(
        this, "Mở danh sách phiếu mượn", m_borrowFilePath, "Tệp văn bản (*.txt)"
    );
    if(!filePath.isEmpty() && loadBorrowFile(filePath, true)){
        m_borrowFilePath = filePath;
    }
}

bool BorrowDialog::saveBorrowFile(){
    const QString filePath = QFileDialog::getSaveFileName(
        this,
        "Lưu danh sách phiếu mượn",
        m_borrowFilePath.isEmpty() ? "borrow_slips.txt" : m_borrowFilePath,
        "Tệp văn bản (*.txt)"
    );
    if(filePath.isEmpty()){
        return false;
    }

    string error;
    if(!m_library.borrows().saveToFile(filePath.toStdString(), error)){
        QMessageBox::critical(this, "Lỗi lưu tệp", QString::fromStdString(error));
        return false;
    }

    m_borrowFilePath = filePath;
    m_library.markBorrowsSaved();
    QMessageBox::information(this, "Đã lưu", "Danh sách phiếu mượn đã được lưu.");
    return true;
}

void BorrowDialog::openReaderFile(){
    const QString filePath = QFileDialog::getOpenFileName(
        this, "Mở danh sách độc giả", m_readerFilePath, "Tệp văn bản (*.txt)"
    );
    if(!filePath.isEmpty() && loadReaderFile(filePath, true)){
        m_readerFilePath = filePath;
    }
}

void BorrowDialog::renderRecords(){
    const vector<BorrowSlip> slips = m_library.borrows().records();
    m_borrowTable->setRowCount(static_cast<int>(slips.size()));
    for(int row = 0; row < static_cast<int>(slips.size()); ++row){
        const BorrowSlip& slip = slips[static_cast<size_t>(row)];
        const QString status = slip.getStatus() == "Dang Muon" ? "Đang mượn" :
            slip.getStatus() == "Da Tra" ? "Đã trả" : toQString(slip.getStatus());
        const QStringList values{
            toQString(slip.getSlipID()), toQString(slip.getReaderID()), toQString(slip.getBookID()),
            toQString(slip.getBorrowDate()), toQString(slip.getDueDate()),
            toQString(slip.getReturnDate()), status
        };
        for(int column = 0; column < values.size(); ++column){
            m_borrowTable->setItem(row, column, new QTableWidgetItem(values[column]));
        }
    }
    searchRecords();
}

void BorrowDialog::clearForm(){
    m_slipIdEdit->clear();
    m_readerIdEdit->clear();
    m_bookIdEdit->clear();
    m_borrowDateEdit->clear();
    m_dueDateEdit->clear();
}

bool BorrowDialog::loadBorrowFile(const QString& filePath, bool showMessages){
    string error;
    if(!m_library.loadBorrowSlipsFromFile(filePath.toStdString(), error)){
        if(showMessages){
            QMessageBox::warning(this, "Tệp không hợp lệ", QString::fromStdString(error));
        }
        return false;
    }
    m_borrowFilePath = filePath;
    renderRecords();
    if(showMessages){
        QMessageBox::information(this, "Đã đọc tệp", "Danh sách phiếu mượn đã được tải.");
    }
    return true;
}

bool BorrowDialog::loadReaderFile(const QString& filePath, bool showMessages){
    string error;
    if(!m_library.loadReadersFromFile(filePath.toStdString(), error)){
        if(showMessages){
            QMessageBox::warning(this, "Tệp độc giả không hợp lệ", QString::fromStdString(error));
        }
        return false;
    }
    m_readerFilePath = filePath;
    const int readerCount = static_cast<int>(m_library.readers().records().size());
    m_readerFileButton->setText("Độc giả: " + QString::number(readerCount));
    if(showMessages){
        QMessageBox::information(this, "Đã đọc tệp", "Đã nạp " + QString::number(readerCount) + " mã độc giả.");
    }
    return true;
}

QString BorrowDialog::findDefaultFile(const QString& fileName) const{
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

void BorrowDialog::closeEvent(QCloseEvent *event){
    if(!m_library.hasUnsavedBorrows() && !m_library.hasUnsavedBooks()){
        event->accept();
        return;
    }

    QMessageBox confirmation(
        QMessageBox::Question,
        "Chưa lưu dữ liệu mượn sách",
        "Danh sách phiếu mượn hoặc tình trạng sách có thay đổi chưa lưu. Bạn có muốn lưu không?",
        QMessageBox::NoButton,
        this
    );
    QPushButton *saveButton = confirmation.addButton("Lưu", QMessageBox::YesRole);
    confirmation.addButton("Không lưu", QMessageBox::DestructiveRole);
    confirmation.addButton("Hủy", QMessageBox::RejectRole);
    confirmation.exec();

    if(confirmation.clickedButton() == saveButton){
        if(saveBorrowFile()){
            m_library.markBooksSaved();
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


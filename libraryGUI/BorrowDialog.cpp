#include "BorrowDialog.h"

#include <QAbstractItemView>
#include <QCoreApplication>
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
    m_readerFileButton(nullptr){
    buildInterface();
    m_readerFilePath = findDefaultFile("readers.txt");
    m_borrowFilePath = findDefaultFile("borrow_slips.txt");
    renderRecords();
    m_readerFileButton->setText("Độc giả: " + QString::number(m_library.readers().records().size()));
}

void BorrowDialog::buildInterface(){
    setWindowTitle("Quản lý mượn / trả sách");
    resize(1050, 680);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    QLabel *title = new QLabel("Quản lý mượn / trả sách", this);
    title->setStyleSheet("font-size: 20px; font-weight: 700; color: #f9fafb; padding: 4px 0;");
    mainLayout->addWidget(title);

    QGroupBox *formGroup = new QGroupBox("Lập phiếu mượn", this);
    QGridLayout *formLayout = new QGridLayout(formGroup);
    m_slipIdEdit = new QLineEdit(formGroup);
    m_readerIdEdit = new QLineEdit(formGroup);
    m_bookIdEdit = new QLineEdit(formGroup);
    m_borrowDateEdit = new QLineEdit(formGroup);
    m_dueDateEdit = new QLineEdit(formGroup);
    m_slipIdEdit->setPlaceholderText("Ví dụ: P019");
    m_readerIdEdit->setPlaceholderText("Mã độc giả");
    m_bookIdEdit->setPlaceholderText("Mã sách");
    m_borrowDateEdit->setPlaceholderText("dd-MM-yyyy");
    m_dueDateEdit->setPlaceholderText("dd-MM-yyyy");

    formLayout->addWidget(new QLabel("Mã phiếu", formGroup), 0, 0);
    formLayout->addWidget(new QLabel("Mã độc giả", formGroup), 0, 1);
    formLayout->addWidget(new QLabel("Mã sách", formGroup), 0, 2);
    formLayout->addWidget(new QLabel("Ngày mượn", formGroup), 0, 3);
    formLayout->addWidget(new QLabel("Hạn trả", formGroup), 0, 4);
    formLayout->addWidget(m_slipIdEdit, 1, 0);
    formLayout->addWidget(m_readerIdEdit, 1, 1);
    formLayout->addWidget(m_bookIdEdit, 1, 2);
    formLayout->addWidget(m_borrowDateEdit, 1, 3);
    formLayout->addWidget(m_dueDateEdit, 1, 4);

    QHBoxLayout *formActions = new QHBoxLayout();
    QPushButton *addButton = new QPushButton("Lập phiếu", formGroup);
    QPushButton *clearButton = new QPushButton("Xóa trắng", formGroup);
    m_readerFileButton = new QPushButton("Nạp độc giả", formGroup);
    formActions->addWidget(addButton);
    formActions->addWidget(clearButton);
    formActions->addStretch();
    formActions->addWidget(m_readerFileButton);
    formLayout->addLayout(formActions, 2, 0, 1, 5);
    mainLayout->addWidget(formGroup);

    QHBoxLayout *searchLayout = new QHBoxLayout();
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("Tìm theo mã phiếu, độc giả hoặc sách");
    QPushButton *searchButton = new QPushButton("Tìm", this);
    QPushButton *showAllButton = new QPushButton("Hiện tất cả", this);
    QPushButton *returnButton = new QPushButton("Trả sách", this);
    QPushButton *deleteButton = new QPushButton("Xóa phiếu", this);
    QPushButton *openButton = new QPushButton("Mở phiếu", this);
    QPushButton *saveButton = new QPushButton("Lưu phiếu", this);
    searchLayout->addWidget(m_searchEdit, 1);
    searchLayout->addWidget(searchButton);
    searchLayout->addWidget(showAllButton);
    searchLayout->addStretch();
    searchLayout->addWidget(returnButton);
    searchLayout->addWidget(deleteButton);
    searchLayout->addWidget(openButton);
    searchLayout->addWidget(saveButton);
    mainLayout->addLayout(searchLayout);

    m_borrowTable = new QTableWidget(this);
    m_borrowTable->setColumnCount(7);
    m_borrowTable->setHorizontalHeaderLabels(
        QStringList() << "Mã phiếu" << "Mã độc giả" << "Mã sách" << "Ngày mượn"
                      << "Hạn trả" << "Ngày trả" << "Trạng thái"
    );
    m_borrowTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_borrowTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_borrowTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_borrowTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_borrowTable->setAlternatingRowColors(true);
    mainLayout->addWidget(m_borrowTable, 1);

    QLabel *footer = new QLabel(this);
    footer->setObjectName("borrowInventoryNotice");
    footer->setText("Khi mượn/trả sách, số lượng còn sẽ cập nhật trong danh sách sách. Hãy lưu danh sách sách để ghi nhận thay đổi.");
    footer->setWordWrap(true);
    mainLayout->addWidget(footer);

    connect(addButton, &QPushButton::clicked, this, &BorrowDialog::addBorrow);
    connect(clearButton, &QPushButton::clicked, this, &BorrowDialog::clearForm);
    connect(m_readerFileButton, &QPushButton::clicked, this, &BorrowDialog::openReaderFile);
    connect(searchButton, &QPushButton::clicked, this, &BorrowDialog::searchRecords);
    connect(m_searchEdit, &QLineEdit::returnPressed, this, &BorrowDialog::searchRecords);
    connect(showAllButton, &QPushButton::clicked, this, &BorrowDialog::showAllRecords);
    connect(returnButton, &QPushButton::clicked, this, &BorrowDialog::returnBook);
    connect(deleteButton, &QPushButton::clicked, this, &BorrowDialog::deleteBorrow);
    connect(openButton, &QPushButton::clicked, this, &BorrowDialog::openBorrowFile);
    connect(saveButton, &QPushButton::clicked, this, &BorrowDialog::saveBorrowFile);

    setStyleSheet(
        "QDialog { background: #17191d; color: #e5e7eb; }"
        "QLabel { color: #e5e7eb; font-size: 10pt; }"
        "QGroupBox { background: #202329; color: #f3f4f6; border: 1px solid #3b404a; "
        "border-radius: 6px; margin-top: 12px; padding-top: 12px; font-weight: 600; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 12px; padding: 0 6px; }"
        "QLineEdit { min-height: 34px; padding: 3px 9px; border: 1px solid #4b515d; "
        "border-radius: 4px; background: #2b2f36; color: #f3f4f6; }"
        "QPushButton { min-height: 34px; padding: 4px 13px; border: 1px solid #4b515d; "
        "border-radius: 4px; background: #30343c; color: #f3f4f6; }"
        "QPushButton:hover { background: #3b414b; }"
        "QTableWidget { background: #202329; color: #f3f4f6; alternate-background-color: #252930; "
        "gridline-color: #3b404a; border: 1px solid #3b404a; }"
        "QTableWidget::item:selected { background: #1d4ed8; color: white; }"
        "QHeaderView::section { background: #30343c; color: #f3f4f6; padding: 9px; "
        "border: none; border-right: 1px solid #454b56; font-weight: 600; }"
    );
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

    QDialog returnDateDialog(this);
    returnDateDialog.setWindowTitle("Nhập ngày trả");
    QVBoxLayout *dialogLayout = new QVBoxLayout(&returnDateDialog);
    dialogLayout->addWidget(new QLabel("Ngày trả (dd-MM-yyyy):", &returnDateDialog));
    QLineEdit *returnDateEdit = new QLineEdit(&returnDateDialog);
    returnDateEdit->setPlaceholderText("dd-MM-yyyy");
    dialogLayout->addWidget(returnDateEdit);
    QDialogButtonBox *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel,
        &returnDateDialog
    );
    dialogLayout->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &returnDateDialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &returnDateDialog, &QDialog::reject);
    if(returnDateDialog.exec() != QDialog::Accepted){
        return;
    }

    const QString returnDate = returnDateEdit->text().trimmed();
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
    if(QMessageBox::question(this, "Xác nhận xóa", "Bạn có chắc muốn xóa phiếu đã chọn?") != QMessageBox::Yes){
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
        this, "Mở danh sách phiếu mượn", m_borrowFilePath, "Text Files (*.txt)"
    );
    if(!filePath.isEmpty() && loadBorrowFile(filePath, true)){
        m_borrowFilePath = filePath;
    }
}

void BorrowDialog::saveBorrowFile(){
    const QString filePath = QFileDialog::getSaveFileName(
        this,
        "Lưu danh sách phiếu mượn",
        m_borrowFilePath.isEmpty() ? "borrow_slips.txt" : m_borrowFilePath,
        "Text Files (*.txt)"
    );
    if(filePath.isEmpty()){
        return;
    }

    string error;
    if(!m_library.borrows().saveToFile(filePath.toStdString(), error)){
        QMessageBox::critical(this, "Lỗi lưu file", QString::fromStdString(error));
        return;
    }

    m_borrowFilePath = filePath;
    QMessageBox::information(this, "Đã lưu", "Danh sách phiếu mượn đã được lưu.");
}

void BorrowDialog::openReaderFile(){
    const QString filePath = QFileDialog::getOpenFileName(
        this, "Mở danh sách độc giả", m_readerFilePath, "Text Files (*.txt)"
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
        const QStringList values{
            toQString(slip.getSlipID()), toQString(slip.getReaderID()), toQString(slip.getBookID()),
            toQString(slip.getBorrowDate()), toQString(slip.getDueDate()),
            toQString(slip.getReturnDate()), toQString(slip.getStatus())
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
    if(!m_library.borrows().loadFromFile(filePath.toStdString(), error)){
        if(showMessages){
            QMessageBox::warning(this, "File không hợp lệ", QString::fromStdString(error));
        }
        return false;
    }
    m_borrowFilePath = filePath;
    renderRecords();
    if(showMessages){
        QMessageBox::information(this, "Đã đọc file", "Danh sách phiếu mượn đã được tải.");
    }
    return true;
}

bool BorrowDialog::loadReaderFile(const QString& filePath, bool showMessages){
    string error;
    if(!m_library.readers().loadFromFile(filePath.toStdString(), error)){
        if(showMessages){
            QMessageBox::warning(this, "File độc giả không hợp lệ", QString::fromStdString(error));
        }
        return false;
    }
    m_readerFilePath = filePath;
    const int readerCount = static_cast<int>(m_library.readers().records().size());
    m_readerFileButton->setText("Độc giả: " + QString::number(readerCount));
    if(showMessages){
        QMessageBox::information(this, "Đã đọc file", "Đã nạp " + QString::number(readerCount) + " mã độc giả.");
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


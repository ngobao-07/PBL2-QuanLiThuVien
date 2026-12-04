#include "ReaderDialog.h"

#include <QAbstractItemView>
#include <QComboBox>
#include <QCoreApplication>
#include <QDir>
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

ReaderDialog::ReaderDialog(Library& library, QWidget *parent) :
    QDialog(parent),
    m_library(library),
    m_idEdit(nullptr),
    m_nameEdit(nullptr),
    m_birthEdit(nullptr),
    m_addressEdit(nullptr),
    m_phoneEdit(nullptr),
    m_searchEdit(nullptr),
    m_sortColumn(nullptr),
    m_readerTable(nullptr),
    m_saveFormButton(nullptr),
    m_editingRow(-1){
    buildInterface();
    m_filePath = findDefaultFile("readers.txt");
    renderReaders();
}

void ReaderDialog::buildInterface(){
    setWindowTitle("Quản lý độc giả");
    resize(1100, 700);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    QLabel *title = new QLabel("Quản lý độc giả", this);
    title->setStyleSheet("font-size: 20px; font-weight: 700; color: #f9fafb; padding: 4px 0;");
    mainLayout->addWidget(title);

    QGroupBox *formGroup = new QGroupBox("Thông tin độc giả", this);
    QGridLayout *formLayout = new QGridLayout(formGroup);
    m_idEdit = new QLineEdit(formGroup);
    m_nameEdit = new QLineEdit(formGroup);
    m_birthEdit = new QLineEdit(formGroup);
    m_addressEdit = new QLineEdit(formGroup);
    m_phoneEdit = new QLineEdit(formGroup);
    m_idEdit->setPlaceholderText("Ví dụ: R013");
    m_nameEdit->setPlaceholderText("Họ và tên");
    m_birthEdit->setPlaceholderText("dd-MM-yyyy");
    m_addressEdit->setPlaceholderText("Địa chỉ");
    m_phoneEdit->setPlaceholderText("Số điện thoại");

    formLayout->addWidget(new QLabel("Mã độc giả", formGroup), 0, 0);
    formLayout->addWidget(new QLabel("Họ và tên", formGroup), 0, 1);
    formLayout->addWidget(new QLabel("Ngày sinh", formGroup), 0, 2);
    formLayout->addWidget(m_idEdit, 1, 0);
    formLayout->addWidget(m_nameEdit, 1, 1);
    formLayout->addWidget(m_birthEdit, 1, 2);
    formLayout->addWidget(new QLabel("Địa chỉ", formGroup), 2, 0, 1, 2);
    formLayout->addWidget(new QLabel("Số điện thoại", formGroup), 2, 2);
    formLayout->addWidget(m_addressEdit, 3, 0, 1, 2);
    formLayout->addWidget(m_phoneEdit, 3, 2);
    formLayout->setColumnStretch(0, 1);
    formLayout->setColumnStretch(1, 1);
    formLayout->setColumnStretch(2, 1);

    QHBoxLayout *formActions = new QHBoxLayout();
    m_saveFormButton = new QPushButton("Thêm độc giả", formGroup);
    m_saveFormButton->setObjectName("readerSaveFormButton");
    QPushButton *clearButton = new QPushButton("Xóa trắng", formGroup);
    QPushButton *openButton = new QPushButton("Mở file", formGroup);
    QPushButton *saveButton = new QPushButton("Lưu file", formGroup);
    formActions->addWidget(m_saveFormButton);
    formActions->addWidget(clearButton);
    formActions->addStretch();
    formActions->addWidget(openButton);
    formActions->addWidget(saveButton);
    formLayout->addLayout(formActions, 4, 0, 1, 3);
    mainLayout->addWidget(formGroup);

    QHBoxLayout *toolsLayout = new QHBoxLayout();
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("Tìm theo mã, tên, địa chỉ hoặc số điện thoại");
    QPushButton *searchButton = new QPushButton("Tìm", this);
    QPushButton *showAllButton = new QPushButton("Hiện tất cả", this);
    m_sortColumn = new QComboBox(this);
    m_sortColumn->addItems(QStringList() << "Mã độc giả" << "Họ và tên" << "Ngày sinh" << "Địa chỉ" << "Số điện thoại");
    QPushButton *sortButton = new QPushButton("Sắp xếp A-Z", this);
    QPushButton *editButton = new QPushButton("Sửa", this);
    QPushButton *deleteButton = new QPushButton("Xóa", this);
    toolsLayout->addWidget(m_searchEdit, 1);
    toolsLayout->addWidget(searchButton);
    toolsLayout->addWidget(showAllButton);
    toolsLayout->addStretch();
    toolsLayout->addWidget(m_sortColumn);
    toolsLayout->addWidget(sortButton);
    toolsLayout->addWidget(editButton);
    toolsLayout->addWidget(deleteButton);
    mainLayout->addLayout(toolsLayout);

    m_readerTable = new QTableWidget(this);
    m_readerTable->setColumnCount(5);
    m_readerTable->setHorizontalHeaderLabels(
        QStringList() << "Mã độc giả" << "Họ và tên" << "Ngày sinh" << "Địa chỉ" << "Số điện thoại"
    );
    m_readerTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_readerTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_readerTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_readerTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_readerTable->setAlternatingRowColors(true);
    mainLayout->addWidget(m_readerTable, 1);

    connect(m_saveFormButton, &QPushButton::clicked, this, &ReaderDialog::addOrUpdateReader);
    connect(clearButton, &QPushButton::clicked, this, &ReaderDialog::clearForm);
    connect(openButton, &QPushButton::clicked, this, &ReaderDialog::openReaderFile);
    connect(saveButton, &QPushButton::clicked, this, &ReaderDialog::saveReaderFile);
    connect(searchButton, &QPushButton::clicked, this, &ReaderDialog::searchReaders);
    connect(m_searchEdit, &QLineEdit::returnPressed, this, &ReaderDialog::searchReaders);
    connect(showAllButton, &QPushButton::clicked, this, &ReaderDialog::showAllReaders);
    connect(sortButton, &QPushButton::clicked, this, &ReaderDialog::sortReaders);
    connect(editButton, &QPushButton::clicked, this, &ReaderDialog::loadSelectedReader);
    connect(deleteButton, &QPushButton::clicked, this, &ReaderDialog::deleteSelectedReader);
    connect(m_readerTable, &QTableWidget::cellDoubleClicked, this, &ReaderDialog::onReaderCellDoubleClicked);

    setStyleSheet(
        "QDialog { background: #17191d; color: #e5e7eb; }"
        "QLabel { color: #e5e7eb; font-size: 10pt; }"
        "QGroupBox { background: #202329; color: #f3f4f6; border: 1px solid #3b404a; "
        "border-radius: 6px; margin-top: 12px; padding-top: 12px; font-weight: 600; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 12px; padding: 0 6px; }"
        "QLineEdit, QComboBox { min-height: 34px; padding: 3px 9px; border: 1px solid #4b515d; "
        "border-radius: 4px; background: #2b2f36; color: #f3f4f6; }"
        "QPushButton { min-height: 34px; padding: 4px 13px; border: 1px solid #4b515d; "
        "border-radius: 4px; background: #30343c; color: #f3f4f6; }"
        "QPushButton:hover { background: #3b414b; }"
        "QPushButton#readerSaveFormButton { background: #2563eb; color: white; font-weight: 600; }"
        "QTableWidget { background: #202329; color: #f3f4f6; alternate-background-color: #252930; "
        "gridline-color: #3b404a; border: 1px solid #3b404a; }"
        "QTableWidget::item:selected { background: #1d4ed8; color: white; }"
        "QHeaderView::section { background: #30343c; color: #f3f4f6; padding: 9px; "
        "border: none; border-right: 1px solid #454b56; font-weight: 600; }"
    );
}

void ReaderDialog::addOrUpdateReader(){
    Reader reader;
    reader.setId(m_idEdit->text().trimmed().toStdString());
    reader.setName(m_nameEdit->text().trimmed().toStdString());
    reader.setBirth(m_birthEdit->text().trimmed().toStdString());
    reader.setAddress(m_addressEdit->text().trimmed().toStdString());
    reader.setPhoneNumber(m_phoneEdit->text().trimmed().toStdString());

    string error;
    bool saved = false;
    if(m_editingRow >= 0){
        const vector<Reader> readers = m_library.readers().records();
        if(m_editingRow >= static_cast<int>(readers.size())){
            QMessageBox::critical(this, "Lỗi cập nhật", "Không tìm thấy độc giả đang được sửa.");
            return;
        }
        saved = m_library.readers().updateRecord(readers[static_cast<size_t>(m_editingRow)].getId(), reader, error);
    }else{
        saved = m_library.readers().addRecord(reader, error);
    }
    if(!saved){
        QMessageBox::warning(this, "Không thể lưu độc giả", QString::fromStdString(error));
        return;
    }
    renderReaders();
    clearForm();
}

void ReaderDialog::loadSelectedReader(){
    const int row = m_readerTable->currentRow();
    if(row < 0 || row >= static_cast<int>(m_library.readers().records().size())){
        QMessageBox::warning(this, "Chưa chọn độc giả", "Hãy chọn độc giả cần sửa.");
        return;
    }
    setEditingRow(row);
}

void ReaderDialog::deleteSelectedReader(){
    const int row = m_readerTable->currentRow();
    const vector<Reader> readers = m_library.readers().records();
    if(row < 0 || row >= static_cast<int>(readers.size())){
        QMessageBox::warning(this, "Chưa chọn độc giả", "Hãy chọn độc giả cần xóa.");
        return;
    }
    if(QMessageBox::question(this, "Xác nhận xóa", "Bạn có chắc muốn xóa độc giả đã chọn?") != QMessageBox::Yes){
        return;
    }
    string error;
    if(!m_library.removeReader(readers[static_cast<size_t>(row)].getId(), error)){
        QMessageBox::warning(this, "Không thể xóa độc giả", QString::fromStdString(error));
        return;
    }
    renderReaders();
    clearForm();
}

void ReaderDialog::searchReaders(){
    const QString query = m_searchEdit->text().trimmed();
    const vector<Reader> readers = m_library.readers().records();
    for(int row = 0; row < static_cast<int>(readers.size()); ++row){
        const Reader& reader = readers[static_cast<size_t>(row)];
        const bool matches = query.isEmpty() ||
            toQString(reader.getId()).contains(query, Qt::CaseInsensitive) ||
            toQString(reader.getName()).contains(query, Qt::CaseInsensitive) ||
            toQString(reader.getAddress()).contains(query, Qt::CaseInsensitive) ||
            toQString(reader.getPhoneNumber()).contains(query, Qt::CaseInsensitive);
        m_readerTable->setRowHidden(row, !matches);
    }
}

void ReaderDialog::showAllReaders(){
    m_searchEdit->clear();
    for(int row = 0; row < static_cast<int>(m_library.readers().records().size()); ++row){
        m_readerTable->setRowHidden(row, false);
    }
}

void ReaderDialog::sortReaders(){
    m_library.readers().sortByColumn(m_sortColumn->currentIndex());
    renderReaders();
}

void ReaderDialog::openReaderFile(){
    const QString filePath = QFileDialog::getOpenFileName(
        this, "Mở danh sách độc giả", m_filePath, "Text Files (*.txt)"
    );
    if(!filePath.isEmpty() && loadFile(filePath, true)){
        m_filePath = filePath;
        clearForm();
    }
}

void ReaderDialog::saveReaderFile(){
    const QString filePath = QFileDialog::getSaveFileName(
        this,
        "Lưu danh sách độc giả",
        m_filePath.isEmpty() ? "readers.txt" : m_filePath,
        "Text Files (*.txt)"
    );
    if(filePath.isEmpty()){
        return;
    }

    string error;
    if(!m_library.readers().saveToFile(filePath.toStdString(), error)){
        QMessageBox::critical(this, "Lỗi lưu file", QString::fromStdString(error));
        return;
    }
    m_filePath = filePath;
    QMessageBox::information(this, "Đã lưu", "Danh sách độc giả đã được lưu.");
}

void ReaderDialog::clearForm(){
    m_idEdit->clear();
    m_nameEdit->clear();
    m_birthEdit->clear();
    m_addressEdit->clear();
    m_phoneEdit->clear();
    setEditingRow(-1);
}

void ReaderDialog::renderReaders(){
    const vector<Reader> readers = m_library.readers().records();
    m_readerTable->setRowCount(static_cast<int>(readers.size()));
    for(int row = 0; row < static_cast<int>(readers.size()); ++row){
        const Reader& reader = readers[static_cast<size_t>(row)];
        const QStringList values{
            toQString(reader.getId()), toQString(reader.getName()), toQString(reader.getBirth()),
            toQString(reader.getAddress()), toQString(reader.getPhoneNumber())
        };
        for(int column = 0; column < values.size(); ++column){
            m_readerTable->setItem(row, column, new QTableWidgetItem(values[column]));
        }
    }
    searchReaders();
}

bool ReaderDialog::loadFile(const QString& filePath, bool showMessages){
    string error;
    if(!m_library.readers().loadFromFile(filePath.toStdString(), error)){
        if(showMessages){
            QMessageBox::warning(this, "File không hợp lệ", QString::fromStdString(error));
        }
        return false;
    }
    renderReaders();
    if(showMessages){
        QMessageBox::information(this, "Đã đọc file", "Đã nạp " + QString::number(m_library.readers().records().size()) + " độc giả.");
    }
    return true;
}

QString ReaderDialog::findDefaultFile(const QString& fileName) const{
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

void ReaderDialog::setEditingRow(int row){
    m_editingRow = row;
    m_saveFormButton->setText(row >= 0 ? "Cập nhật độc giả" : "Thêm độc giả");
    const vector<Reader> readers = m_library.readers().records();
    if(row < 0 || row >= static_cast<int>(readers.size())){
        return;
    }

    const Reader& reader = readers[static_cast<size_t>(row)];
    m_idEdit->setText(toQString(reader.getId()));
    m_nameEdit->setText(toQString(reader.getName()));
    m_birthEdit->setText(toQString(reader.getBirth()));
    m_addressEdit->setText(toQString(reader.getAddress()));
    m_phoneEdit->setText(toQString(reader.getPhoneNumber()));
}

void ReaderDialog::onReaderCellDoubleClicked(int row, int){
    setEditingRow(row);
}

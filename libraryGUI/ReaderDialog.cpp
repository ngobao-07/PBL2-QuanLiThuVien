#include "ReaderDialog.h"
#include "ui_ReaderDialog.h"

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
    m_editingRow(-1),
    ui(nullptr){
    buildInterface();
    m_filePath = findDefaultFile("readers.txt");
    renderReaders();
}

ReaderDialog::~ReaderDialog(){
    delete ui;
}

void ReaderDialog::buildInterface(){
    ui = new Ui::ReaderDialog();
    ui->setupUi(this);
    m_idEdit = ui->m_idEdit;
    m_nameEdit = ui->m_nameEdit;
    m_birthEdit = ui->m_birthEdit;
    m_addressEdit = ui->m_addressEdit;
    m_phoneEdit = ui->m_phoneEdit;
    m_searchEdit = ui->m_searchEdit;
    m_sortColumn = ui->m_sortColumn;
    m_readerTable = ui->m_readerTable;
    m_saveFormButton = ui->m_saveFormButton;

    m_readerTable->setColumnCount(5);
    m_readerTable->setHorizontalHeaderLabels(
        QStringList() << "Mã độc giả" << "Họ và tên" << "Ngày sinh" << "Địa chỉ" << "Số điện thoại"
    );
    m_readerTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    connect(m_saveFormButton, &QPushButton::clicked, this, &ReaderDialog::addOrUpdateReader);
    connect(ui->clearButton, &QPushButton::clicked, this, &ReaderDialog::clearForm);
    connect(ui->openButton, &QPushButton::clicked, this, &ReaderDialog::openReaderFile);
    connect(ui->saveButton, &QPushButton::clicked, this, &ReaderDialog::saveReaderFile);
    connect(ui->searchButton, &QPushButton::clicked, this, &ReaderDialog::searchReaders);
    connect(m_searchEdit, &QLineEdit::returnPressed, this, &ReaderDialog::searchReaders);
    connect(ui->showAllButton, &QPushButton::clicked, this, &ReaderDialog::showAllReaders);
    connect(ui->sortButton, &QPushButton::clicked, this, &ReaderDialog::sortReaders);
    connect(ui->sortDescendingButton, &QPushButton::clicked, this, &ReaderDialog::sortReadersDescending);
    connect(ui->editButton, &QPushButton::clicked, this, &ReaderDialog::loadSelectedReader);
    connect(ui->deleteButton, &QPushButton::clicked, this, &ReaderDialog::deleteSelectedReader);
    connect(m_readerTable, &QTableWidget::cellDoubleClicked, this, &ReaderDialog::onReaderCellDoubleClicked);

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
    m_library.markReadersDirty();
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
    QMessageBox confirmation(QMessageBox::Question, "Xác nhận xóa", "Bạn có chắc muốn xóa độc giả đã chọn?", QMessageBox::NoButton, this);
    QPushButton* confirmButton = confirmation.addButton("Có", QMessageBox::YesRole);
    confirmation.addButton("Không", QMessageBox::NoRole);
    confirmation.exec();
    if(confirmation.clickedButton() != confirmButton){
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
    m_library.readers().sortByColumn(m_sortColumn->currentIndex(), false);
    m_library.markReadersDirty();
    renderReaders();
    clearForm();
}

void ReaderDialog::sortReadersDescending(){
    m_library.readers().sortByColumn(m_sortColumn->currentIndex(), true);
    m_library.markReadersDirty();
    renderReaders();
    clearForm();
}

void ReaderDialog::openReaderFile(){
    const QString filePath = QFileDialog::getOpenFileName(
        this, "Mở danh sách độc giả", m_filePath, "Tệp văn bản (*.txt)"
    );
    if(!filePath.isEmpty() && loadFile(filePath, true)){
        m_filePath = filePath;
        clearForm();
    }
}

bool ReaderDialog::saveReaderFile(){
    const QString filePath = QFileDialog::getSaveFileName(
        this,
        "Lưu danh sách độc giả",
        m_filePath.isEmpty() ? "readers.txt" : m_filePath,
        "Tệp văn bản (*.txt)"
    );
    if(filePath.isEmpty()){
        return false;
    }

    string error;
    if(!m_library.readers().saveToFile(filePath.toStdString(), error)){
        QMessageBox::critical(this, "Lỗi lưu tệp", QString::fromStdString(error));
        return false;
    }
    m_filePath = filePath;
    m_library.markReadersSaved();
    QMessageBox::information(this, "Đã lưu", "Danh sách độc giả đã được lưu.");
    return true;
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
    if(!m_library.loadReadersFromFile(filePath.toStdString(), error)){
        if(showMessages){
            QMessageBox::warning(this, "Tệp không hợp lệ", QString::fromStdString(error));
        }
        return false;
    }
    renderReaders();
    if(showMessages){
        QMessageBox::information(this, "Đã đọc tệp", "Đã nạp " + QString::number(m_library.readers().records().size()) + " độc giả.");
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

void ReaderDialog::closeEvent(QCloseEvent *event){
    if(!m_library.hasUnsavedReaders()){
        event->accept();
        return;
    }

    QMessageBox confirmation(
        QMessageBox::Question,
        "Chưa lưu dữ liệu độc giả",
        "Danh sách độc giả có thay đổi chưa lưu. Bạn có muốn lưu không?",
        QMessageBox::NoButton,
        this
    );
    QPushButton *saveButton = confirmation.addButton("Lưu", QMessageBox::YesRole);
    confirmation.addButton("Không lưu", QMessageBox::DestructiveRole);
    confirmation.addButton("Hủy", QMessageBox::RejectRole);
    confirmation.exec();

    if(confirmation.clickedButton() == saveButton){
        if(saveReaderFile()){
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

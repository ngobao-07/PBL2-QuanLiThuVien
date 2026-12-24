#ifndef BORROWDIALOG_H
#define BORROWDIALOG_H

#include <QDialog>
#include <QString>
#include <QCloseEvent>

class Library;
class QLineEdit;
class QPushButton;
class QComboBox;
class QTableWidget;
class QTableWidgetItem;
namespace Ui { class BorrowDialog; }

class BorrowDialog : public QDialog{
    Q_OBJECT

public:
    explicit BorrowDialog(Library& library, QWidget *parent = nullptr);
    ~BorrowDialog() override;

private slots:
    void addBorrow();
    void returnBook();
    void deleteBorrow();
    void searchRecords();
    void showAllRecords();
    void openBorrowFile();
    bool saveBorrowFile();
    void openReaderFile();
    void sortRecords();
    void sortRecordsDescending();

private:
    void buildInterface();
    void renderRecords();
    void clearForm();
    bool loadBorrowFile(const QString& filePath, bool showMessages);
    bool loadReaderFile(const QString& filePath, bool showMessages);
    QString findDefaultFile(const QString& fileName) const;
    void closeEvent(QCloseEvent *event) override;

    Library& m_library;
    QTableWidget *m_borrowTable;
    QLineEdit *m_slipIdEdit;
    QLineEdit *m_readerIdEdit;
    QLineEdit *m_bookIdEdit;
    QLineEdit *m_borrowDateEdit;
    QLineEdit *m_dueDateEdit;
    QLineEdit *m_searchEdit;
    QPushButton *m_readerFileButton;
    QComboBox *m_sortColumn;
    QPushButton *m_sortButton;
    QString m_borrowFilePath;
    QString m_readerFilePath;
    bool m_sortDescending = false;
    Ui::BorrowDialog *ui;
};

#endif

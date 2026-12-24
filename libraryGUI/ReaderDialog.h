#ifndef READERDIALOG_H
#define READERDIALOG_H

#include <QDialog>
#include <QString>
#include <QCloseEvent>

class Library;
class QComboBox;
class QLineEdit;
class QPushButton;
class QTableWidget;
namespace Ui { class ReaderDialog; }

class ReaderDialog : public QDialog{
    Q_OBJECT

public:
    explicit ReaderDialog(Library& library, QWidget *parent = nullptr);
    ~ReaderDialog() override;

private slots:
    void addOrUpdateReader();
    void loadSelectedReader();
    void deleteSelectedReader();
    void searchReaders();
    void showAllReaders();
    void sortReaders();
    void sortReadersDescending();
    void openReaderFile();
    bool saveReaderFile();
    void clearForm();
    void onReaderCellDoubleClicked(int row, int column);

private:
    void buildInterface();
    void renderReaders();
    bool loadFile(const QString& filePath, bool showMessages);
    QString findDefaultFile(const QString& fileName) const;
    void setEditingRow(int row);
    void closeEvent(QCloseEvent *event) override;

    Library& m_library;
    QLineEdit *m_idEdit;
    QLineEdit *m_nameEdit;
    QLineEdit *m_birthEdit;
    QLineEdit *m_addressEdit;
    QLineEdit *m_phoneEdit;
    QLineEdit *m_searchEdit;
    QComboBox *m_sortColumn;
    QTableWidget *m_readerTable;
    QPushButton *m_saveFormButton;
    QString m_filePath;
    int m_editingRow;
    bool m_sortDescending = false;
    Ui::ReaderDialog *ui;
};

#endif

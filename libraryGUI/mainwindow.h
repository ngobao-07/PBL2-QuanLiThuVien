#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>

class Library;

QT_BEGIN_NAMESPACE
namespace Ui{
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(Library& library, QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_btnAdd_clicked();

    void on_btnSave_clicked();

    void on_btnReload_clicked();

    void on_btnSearch_clicked();

    void on_btnShowAll_clicked();

    void on_btnDelete_clicked();

    void on_btnEdit_clicked();

    void on_btnClear_clicked();

    void on_btnSort_clicked();

    void on_btnBorrowManagement_clicked();

    void on_btnReaderManagement_clicked();

private:
    void clearBookForm();
    void renderBooks();

    Ui::MainWindow *ui;
    Library& m_library;
    int editingRow = -1;
};
#endif // MAINWINDOW_H

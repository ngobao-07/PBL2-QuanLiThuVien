#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <QCloseEvent>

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
    void on_btnSortDescending_clicked();

    void on_btnBorrowManagement_clicked();

    void on_btnReaderManagement_clicked();

private:
    void clearBookForm();
    void renderBooks();
    void closeEvent(QCloseEvent *event) override;
    bool saveAllChanges();

    Ui::MainWindow *ui;
    Library& m_library;
    int editingRow = -1;
    bool m_sortDescending = false;
};
#endif // MAINWINDOW_H

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_actionAbout_triggered();

    void on_actionFind_triggered();

    void on_actionReplace_triggered();

    void on_actionOpen_triggered();

    void on_actionNew_triggered();

    void on_actionSaveAs_triggered();

    void on_actionSave_triggered();

    void on_TextEdit_textChanged();

    void on_actionUndo_triggered();

    void on_actionCut_triggered();

    void on_actionCopy_triggered();

    void on_actionPaste_triggered();

    void on_actionRedo_triggered();

    void on_TextEdit_undoAvailable(bool b);

    void on_TextEdit_copyAvailable(bool b);

    void on_TextEdit_redoAvailable(bool b);

    void on_action_fColor_triggered();

    void on_action_dfColor_triggered();

    void on_action_dfColor_2_triggered();

    void on_actionWrap_triggered();

    void on_actionFont_triggered();

    void on_actionTool_triggered();

    void on_actionStatus_triggered();

    void on_action_A_triggered();

    void on_actionExit_triggered();

    void on_TextEdit_cursorPositionChanged();

    void on_actionLinenumber_triggered(bool checked);

private:
    Ui::MainWindow *ui;

    QLabel statusCursorLabel;
    QLabel statusLabel;

    QString filePath;
    QString currentFileName;
    bool textChanged;

    bool userEditConfirmed();
};
#endif // MAINWINDOW_H

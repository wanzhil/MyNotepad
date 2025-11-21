#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "aboutdialog.h"
#include "searchdialog.h"
#include "replacedialog.h"
#include <QFileDialog.h>
#include <QMessageBox>
#include <QTextStream>
#include <QSaveFile>
#include <QColorDialog>
#include <QFontDialog>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    textChanged = false;
    on_actionNew_triggered();


    statusLabel.setMaximumWidth(180);
    statusLabel.setText("length: " + QString::number(0) + "    lines: " + QString::number(1));
    ui->statusbar->addPermanentWidget(&statusLabel);


    statusCursorLabel.setMaximumWidth(180);
    statusCursorLabel.setText("ln: " + QString::number(0) + "    Col: " + QString::number(1));
    ui->statusbar->addPermanentWidget(&statusCursorLabel);

    QLabel *author = new QLabel(ui->statusbar);
    author->setText(tr("万芷琳"));
    ui->statusbar->addPermanentWidget(author);

    ui->actionUndo->setEnabled(false);
    ui->actionRedo->setEnabled(false);
    ui->actionCopy->setEnabled(false);
    ui->actionCut->setEnabled(false);
    ui->actionPaste->setEnabled(false);

    QPlainTextEdit::LineWrapMode mode = ui->TextEdit->lineWrapMode();
    if (mode == QPlainTextEdit::NoWrap) {
        ui->TextEdit->setLineWrapMode(QPlainTextEdit::WidgetWidth);
        ui->actionWrap->setChecked(false);
    } else {
        ui->TextEdit->setLineWrapMode(QPlainTextEdit::NoWrap);
        ui->actionWrap->setChecked(true);
    }

    ui->actionStatus->setChecked(true);
    ui->actionTool->setChecked(true);
    ui->actionLinenumber->setChecked(false);
    on_actionLinenumber_triggered(false);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_actionAbout_triggered()
{
    AboutDialog dlg;
    dlg.exec();

}


void MainWindow::on_actionFind_triggered()
{
    SearchDialog dlg(this, ui->TextEdit);
    dlg.exec();

}


void MainWindow::on_actionReplace_triggered()
{
    ReplaceDialog dlg(this, ui->TextEdit);
    dlg.exec();

}


void MainWindow::on_actionNew_triggered()
{
    if(!userEditConfirmed())
        return;

    filePath = "";

    ui->TextEdit->clear();
    this->setWindowTitle(tr("新建文本文件 - 编辑器"));

        textChanged = false;

}


void MainWindow::on_actionOpen_triggered()
{
    if(!userEditConfirmed())
        return;

    QString filename = QFileDialog::getOpenFileName(this, "打开文件", ".",tr("Text files (*.txt) ;; All (*.*)"));
    QFile file(filename);

    if(!file.open(QFile::ReadOnly | QFile::Text)){
        QMessageBox::warning(this, "...", "打开文件失败");
        return;
    }

    filePath = filename;

    QTextStream in(&file);
    QString text = in.readAll();
    ui->TextEdit->insertPlainText(text);
    file.close();

    this->setWindowTitle(QFileInfo(filename).absoluteFilePath());

    textChanged = false;

}


void MainWindow::on_actionSave_triggered()
{
    if (currentFileName.isEmpty())
    {
        on_actionSaveAs_triggered();
        return;
    }

    QSaveFile saveFile(currentFileName);

    if (!saveFile.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QMessageBox::warning(this, tr("保存失败"), tr("无法打开文件：%1").arg(saveFile.errorString()));
        return;
    }

    QTextStream out(&saveFile);
    out << ui->TextEdit->toPlainText();

    if (!saveFile.commit())
    {
        QMessageBox::warning(this, tr("保存失败"), tr("文件写入失败：%1").arg(saveFile.errorString()));
        return;
    }

    this->setWindowTitle(tr("%1 - 编辑器").arg(QFileInfo(currentFileName).fileName()));

}


void MainWindow::on_actionSaveAs_triggered()
{
    QString saveFileName = QFileDialog::getSaveFileName(
        this,
        tr("另存为"),
        ".",
        tr("Text files (*.txt);;All files (*.*)")
        );

    if (saveFileName.isEmpty())
        return;

    QSaveFile saveFile(saveFileName);

    if (!saveFile.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QMessageBox::warning(this, tr("保存失败"), tr("无法打开文件：%1").arg(saveFile.errorString()));
        return;
    }

    QTextStream out(&saveFile);
    out << ui->TextEdit->toPlainText();

    if (!saveFile.commit())
    {
        QMessageBox::warning(this, tr("保存失败"), tr("文件写入失败：%1").arg(saveFile.errorString()));
        return;
    }

    currentFileName = saveFileName;
    this->setWindowTitle(tr("%1 - 编辑器").arg(QFileInfo(saveFileName).fileName()));

}




void MainWindow::on_TextEdit_textChanged()
{
    if (!textChanged) {
        this->setWindowTitle("*" + this->windowTitle());
        textChanged = true;
    }

    statusLabel.setText("length: " + QString::number(ui->TextEdit->toPlainText().length()) + "    lines: " + QString::number(ui->TextEdit->document()->lineCount()));

}

bool MainWindow::userEditConfirmed()
{
    if(textChanged){
        QString path = (filePath != "") ? filePath : "无标题.txt";

        QMessageBox msg(this);
        msg.setIcon(QMessageBox::Question);
        msg.setWindowTitle("...");
        msg.setWindowFlag(Qt::Drawer);
        msg.setText(QString("是否将更改保存到\n") + "\"" + path + "\" ?");
        msg.setStandardButtons(QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
        int r = msg.exec();

        switch (r) {
        case QMessageBox::Yes:
            on_actionSave_triggered();
            break;
        case QMessageBox::No:
            textChanged = false;
            break;
        case QMessageBox::Cancel:
            return false;
        }
    }
    return true;
}

void MainWindow::on_actionUndo_triggered()
{
    ui->TextEdit->undo();

}


void MainWindow::on_actionCut_triggered()
{
    ui->TextEdit->cut();
    ui->actionPaste->setEnabled(true);
}


void MainWindow::on_actionCopy_triggered()
{
    ui->TextEdit->copy();
    ui->actionPaste->setEnabled(true);
}


void MainWindow::on_actionPaste_triggered()
{
    ui->TextEdit->paste();
}


void MainWindow::on_actionRedo_triggered()
{
    ui->TextEdit->redo();
}


void MainWindow::on_TextEdit_undoAvailable(bool b)
{
    ui->actionUndo->setEnabled(b);
}


void MainWindow::on_TextEdit_copyAvailable(bool b)
{
    ui->actionCopy->setEnabled(b);
    ui->actionCut->setEnabled(b);
}


void MainWindow::on_TextEdit_redoAvailable(bool b)
{
    ui->actionRedo->setEnabled(b);
}


void MainWindow::on_action_fColor_triggered()
{

    QColor color = QColorDialog::getColor(Qt::black, this, "选择颜色");
    if (color.isValid()) {
        ui->TextEdit->setStyleSheet(QString("QPlainTextEdit {color: %1}").arg(color.name()));
    }
}


void MainWindow::on_action_dfColor_triggered()
{
    QColor color = QColorDialog::getColor(Qt::black, this, "选择颜色");
    if (color.isValid()) {
        ui->TextEdit->setStyleSheet(QString("QPlainTextEdit {background-color: %1}").arg(color.name()));
    }
}


void MainWindow::on_action_dfColor_2_triggered()
{

}


void MainWindow::on_actionWrap_triggered()
{
    QPlainTextEdit::LineWrapMode mode = ui->TextEdit->lineWrapMode();
    if (mode == QPlainTextEdit::NoWrap) {
        ui->TextEdit->setLineWrapMode(QPlainTextEdit::WidgetWidth);
        ui->actionWrap->setChecked(true);
    } else {
        ui->TextEdit->setLineWrapMode(QPlainTextEdit::NoWrap);
        ui->actionWrap->setChecked(false);
    }
}


void MainWindow::on_actionFont_triggered()
{
    bool ok = false;
    QFont font = QFontDialog::getFont(&ok, this);
    if (ok)
        ui->TextEdit->setFont(font);
}


void MainWindow::on_actionTool_triggered()
{
    bool visible = ui->toolBar->isVisible();
    ui->toolBar->setVisible(!visible);
    ui->actionTool->setChecked(!visible);
}


void MainWindow::on_actionStatus_triggered()
{
    bool visible = ui->statusbar->isVisible();
    ui->statusbar->setVisible(!visible);
    ui->actionStatus->setChecked(!visible);
}


void MainWindow::on_action_A_triggered()
{
    ui->TextEdit->selectAll();
}


void MainWindow::on_actionExit_triggered()
{
    if (userEditConfirmed())
    exit(0);
}


void MainWindow::on_TextEdit_cursorPositionChanged()
{

    int col = 0;
    int ln = 0;
    int flg = -1;
    int pos = ui->TextEdit->textCursor().position();
    QString text = ui->TextEdit->toPlainText();

    for (int i = 0; i < pos; i++) {
        if (text[i] == '\n') {
            ln++;
            flg = i;
        }
    }

    flg++;
    col = pos - flg;
    statusCursorLabel.setText("Ln: " + QString::number(ln + 1) + "  Col: " + QString::number(col + 1));

}


void MainWindow::on_actionLinenumber_triggered(bool checked)
{
    ui->TextEdit->hideLineNumberArea(!checked);
}


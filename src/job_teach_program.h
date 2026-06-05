#ifndef JOB_TEACH_PROGRAM_H
#define JOB_TEACH_PROGRAM_H

#include <QWidget>
#include <QListWidgetItem>
#include <QPushButton>

#include "define_default.h"
#include "dlg_keyboard.h"
#include "systemstatus.h"
#include "mainwindow.h"

namespace Ui {
class job_teach_program;
}

class job_teach_program : public QWidget{
    Q_OBJECT
private:
    Ui::job_teach_program *ui;
    static job_teach_program* m_pInstance;
    QList<QPushButton *> buttons;
    QStringList m_listProgram;
    QString m_selectedProgram;
    SystemStatus* system;

public:
    static job_teach_program* getInstance();
    ~job_teach_program();


private:
    explicit job_teach_program(QWidget *parent = 0);

signals:
    void keyBoardString(const QString &contents);

private slots:
    void on_pushButton_teach_program_setstep_clicked();
    void on_pushButton_keyboardShow_clicked();
    void on_pushButton_shift_clicked();
    void handdleButton();
    void on_btn_open_clicked();
};

#endif // JOB_TEACH_PROGRAM_H

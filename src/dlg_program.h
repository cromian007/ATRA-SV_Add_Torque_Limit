#ifndef DLG_PROGRAM_H
#define DLG_PROGRAM_H

#include <QDialog>
#include <QStringList>
#include <QListWidgetItem>

#include "corerobotdefine.h"
#include "systemstatus.h"

namespace Ui {
class dlg_program;
}

/**
 * @brief The dlg_program class
 *
 *      Program open dialog
 */
class dlg_program : public QDialog{
    Q_OBJECT
private:
    Ui::dlg_program *ui;
    SystemStatus* system;
    QStringList m_listProgram;
    QString m_selectedProgram;

public:
    /**
     * @brief dlg_program : Constructor of object
     * @param parent : Parent object
     */
    explicit dlg_program(QWidget *parent = 0);
    ~dlg_program();
    /**
     * @brief getSelectedProgram : Getter function of selectedProgram
     * @return : Selected program name
     */
    QString& getSelectedProgram() { return m_selectedProgram; }

private slots:
    void on_pushButton_dlg_program_cancel_clicked();
    void on_pushButton_dlg_program_open_clicked();
    void on_listWidget_dlg_program_itemDoubleClicked(QListWidgetItem *item);
    void onItemChanged(QString item);
    void on_btn_del_clicked();
};

#endif // DLG_PROGRAM_H

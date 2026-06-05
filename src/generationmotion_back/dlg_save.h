#ifndef DLG_SAVE_H
#define DLG_SAVE_H

#include <QDialog>
#include "clickablewidgets.h"

class QDir;
class QFile;
class QListWidgetItem;

namespace Ui {
class Dlg_Save;
}

class Dlg_Save : public QDialog
{
    Q_OBJECT

public:
    explicit Dlg_Save(QString path, QWidget *parent = 0);
    ~Dlg_Save();
    QString GetSaveMotion() { return m_strSaveMotion;}

private:
    Ui::Dlg_Save *ui;
    QString m_strPath;
    QString m_strSaveMotion;
    QSharedPointer<ClickableLineEdit> m_lineEdit;

    void Initialize();
    void initUI();
    void initConnect();

private slots:
    void Save();
    void Cancel();
    void listItemClicked(QListWidgetItem* item);
    void clickedLineEdit();
};

#endif // DLG_SAVE_H

#ifndef DLG_OPEN_H
#define DLG_OPEN_H

class QDir;
class QFile;
class QListWidgetItem;
class QString;
#include <QDialog>

namespace Ui {
class Dlg_Open;
}

class Dlg_Open : public QDialog
{
    Q_OBJECT

public:
    explicit Dlg_Open(QString path , QWidget *parent = 0);
    ~Dlg_Open();

    QString GetSelectedMotion() {return m_strSelectedMotion;}

private:
    Ui::Dlg_Open *ui;
    QString m_strPath;
    QString m_strSelectedMotion;

    void InitUI();
    void InputFileNames();

private slots:
    void Open();
    void Delete();
    void Cancel();
    void Up();
    void Down();
    void listItemClicked(QListWidgetItem* item);
    void changedRow(int index);

};

#endif // DLG_OPEN_H

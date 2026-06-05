#ifndef ALIGNCOMBOBOX_H
#define ALIGNCOMBOBOX_H

#include <QComboBox>
#include <QIcon>

class AlignComboBox : public QComboBox
{
    Q_OBJECT
public:
    AlignComboBox(Qt::Alignment flag, QWidget* parent = 0);

    void sortItems();

private:
    struct Compare {
            bool operator()(const QPair<QString, QIcon> &a, const QPair<QString, QIcon> &b) const {
                return a.first < b.first;
            }
        };
};

#endif // ALIGNCOMBOBOX_H

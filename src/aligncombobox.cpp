#include "aligncombobox.h"

#include <QLineEdit>
#include <QStyledItemDelegate>
#include <QProxyStyle>
#include <QIcon>
#include <QStringList>
#include <QVector>
#include <QPair>
#include <algorithm>

////////// DropBox Alignment ////////////////////////////////
///////// AlignDelegate & AlignComboboxProxy ////////////////
class AlignDelegate: public QStyledItemDelegate
{
public:
    AlignDelegate(Qt::Alignment alignment, QObject *parent = 0):
        QStyledItemDelegate(parent), m_alignment(alignment)
    {

    }
protected:
    void initStyleOption(QStyleOptionViewItem *option, const QModelIndex &index) const
    {
        QStyledItemDelegate::initStyleOption(option, index);
        option->displayAlignment = m_alignment;
    }
    Qt::Alignment m_alignment;
};

class AlignComboBoxProxy: public QProxyStyle
{
public:
    using QProxyStyle::QProxyStyle;
    void drawItemText(QPainter *painter, const QRect &rect,
                      int flags, const QPalette &pal,
                      bool enabled, const QString &text,
                      QPalette::ColorRole textRole) const
    {
        QProxyStyle::drawItemText(painter, rect, flags, pal, enabled, text, textRole);
    }
};


AlignComboBox::AlignComboBox(Qt::Alignment flag, QWidget* parent)
    : QComboBox(parent)
{
    if(parent != 0)
        this->setParent(parent);
    ////// DropBox Align Center //////
    this->setStyle(new AlignComboBoxProxy(this->style()));
    this->setItemDelegate(new AlignDelegate(flag, this));

    ///////// Current view align center /////////
    this->setEditable(true);
    this->lineEdit()->setReadOnly(true);
    this->lineEdit()->setAlignment(flag);
}

void AlignComboBox::sortItems()
{
    QVector<QPair<QString, QIcon> > items;
    for (int i = 0; i < count(); ++i)
    {
        items.append(qMakePair(itemText(i), itemIcon(i)));
    }

    // 텍스트를 기준으로 정렬
    std::sort(items.begin(), items.end(), Compare());

    clear();  // 기존 아이템 삭제

    // 정렬된 아이템을 다시 추가
    for (int i = 0; i < items.size(); ++i)
    {
        const QPair<QString, QIcon> &item = items[i];
        addItem(item.second, item.first);
    }
}




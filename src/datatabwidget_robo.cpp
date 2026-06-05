//#include "pch.h"
#include "datatabwidget_robo.h"
#include "dlg_numpad.h"
#include "aligncombobox.h"
#include "boolpushbutton.h"
#include <QScrollBar>
#include <QHeaderView>
#include <QDebug>
#include <QString>


DataTabWidget_Robo::DataTabWidget_Robo(RDataList* arrData, int nArrSize, bool bStation, QWidget* parent)
    :m_pParent(parent)
{
    m_nCurTab = 0;
    m_strError = "";
    if(InitUI(arrData, nArrSize, bStation))
        changedTab(m_nCurTab);
}

DataTabWidget_Robo::~DataTabWidget_Robo()
{

}

bool DataTabWidget_Robo::InitUI(RDataList *arrData, int nArrSize, bool bStation)
{
    m_pDataManager = QSharedPointer<DataManager_Robo>(new DataManager_Robo(arrData, nArrSize, bStation));
    m_pTabWidget = QSharedPointer<QTabWidget>(new QTabWidget(m_pParent));

    int nTabSize = 0;
    int nTotalSize = m_pDataManager->GetDataSize();
    QStringList strNameList;
    QList<int> nCntList;
    strNameList.clear();
    nCntList.clear();
    m_listTabSize.clear();

    if(nTotalSize == 0)
    {
        m_strError = m_pDataManager->GetError();
        //qDebug() << "TotalSize : 0";
        return false;
    }

    for(int i = 0; i < nTotalSize; i++)
    {
        if(m_pDataManager->GetDataList(i).bUseValue == false)
        {
            strNameList.push_back(m_pDataManager->GetDataList(i).strDescription);
            nCntList.push_back(i);
            nTabSize++;
        }
    }

    if(nTabSize == 0)
    {
        QTableWidget* table = new QTableWidget(this);
        m_pTabWidget->addTab(table, QString("PARAM"));
    }
    else
    {
        for(int i = 0; i < nTabSize; i++)
        {
            QTableWidget* table = new QTableWidget(this);
            m_pTabWidget->addTab(table, strNameList[i]);
        }
    }

    int nRowSize = 0;
    for(int i = 0; i < nTabSize; i++)
    {
        if(nTabSize == 1)
        {
            if(nCntList.size() == 0)
                nRowSize = m_pDataManager->GetDataSize();
            else
                nRowSize = m_pDataManager->GetDataSize() - 1;
        }
        else
        {
            if(i == nTabSize-1)
            {
                nRowSize = m_pDataManager->GetDataSize() - nCntList[i] - 1;
            }
            else
            {
                nRowSize = nCntList[i+1] - nCntList[i] - 1;
            }
        }

        m_listTabSize.append(nRowSize);
    }

    m_bShowPageBtn = false;
    for(int i = 0; i < m_listTabSize.size(); i++)
    {
        if(m_listTabSize[i] > TAB_VISIABLE_CELL_CNT)
            m_bShowPageBtn = true;
    }

    if(m_bShowPageBtn)
    {
        m_pTabWidget->setGeometry(10, 70, 400, 295);
    }
    else
    {
        m_pTabWidget->setGeometry(10, 70, 450, 295);
    }
    connect(m_pTabWidget.data(), SIGNAL(currentChanged(int)), this, SLOT(changedTab(int)));    

    InitTable(nCntList);

    return true;
}

void DataTabWidget_Robo::InitTable(QList<int> list)
{
    QStringList nameList;
    nameList.push_back("Description");
    nameList.push_back("Value");
    nameList.push_back("Unit");

    int nTabSize = m_pTabWidget->count();
    for(int i = 0; i < nTabSize; i++)
    {
        QTableWidget* table = qobject_cast<QTableWidget*>(m_pTabWidget->widget(i));
        table->setColumnCount(nameList.size());
        table->horizontalHeader()->setFixedHeight(HEADER_HEIGHT);
        table->setHorizontalHeaderLabels(nameList);
        table->setEditTriggers(0);
        table->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        table->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        table->verticalHeader()->setVisible(false);

        table->setRowCount(m_listTabSize[i]);

        ResizeColumn(table, m_pTabWidget->rect().width());

        int nHeight = (m_pTabWidget->rect().height() - 32 - HEADER_HEIGHT) / TAB_VISIABLE_CELL_CNT;

        m_nPageStep = TAB_VISIABLE_CELL_CNT;
        m_listCurPage.push_back(0);
        m_listMinPage.push_back(0);
        if(table->rowCount() % TAB_VISIABLE_CELL_CNT > 0)
        {
            int nCnt = table->rowCount() % TAB_VISIABLE_CELL_CNT;
            int nDivide = table->rowCount() / TAB_VISIABLE_CELL_CNT;

            m_listMaxPage.push_back((TAB_VISIABLE_CELL_CNT * nDivide) - (TAB_VISIABLE_CELL_CNT - nCnt));
        }
        else
        {
            int nDivide = table->rowCount() / TAB_VISIABLE_CELL_CNT;
            m_listMaxPage.push_back(TAB_VISIABLE_CELL_CNT * (nDivide - 1));
        }

        int nGap;
        if(list.size() == 0)
            nGap = 0;
        else
            nGap = list[i]+1;

        for(int j = 0; j < table->rowCount(); j++)
        {
            table->setRowHeight(j, nHeight);
            table->setItem(j, 0, new QTableWidgetItem(m_pDataManager->GetDataList(j + nGap).strDescription));
            table->setItem(j, 2, new QTableWidgetItem(m_pDataManager->GetDataList(j + nGap).strUnit));
            table->item(j, 0)->setTextAlignment(Qt::AlignHCenter|Qt::AlignVCenter);
            table->item(j, 2)->setTextAlignment(Qt::AlignHCenter|Qt::AlignVCenter);

            QVariant qValue = GetDataValue(j + nGap);
            if(m_pDataManager->GetDataList(j + nGap).bUseValue == true )
            {
                if(m_pDataManager->GetDataList(j + nGap).bUseCombo == true)
                {
                    AlignComboBox* combo = new AlignComboBox(Qt::AlignCenter);
                    combo->addItems(m_pDataManager->GetDataList(j + nGap).listCombo);
                    combo->setCurrentIndex(qValue.toInt());

                    table->setCellWidget(j, 1, combo);
                }
                else if(m_pDataManager->GetDataList(j + nGap).bUseBtn == true)
                {
                    BoolPushButton* btn = new BoolPushButton(qValue.toBool(), m_pDataManager->GetDataList(j + nGap).strBtnType, this);

                    table->setCellWidget(j, 1, btn);
                }
                else
                {
                    table->setItem(j, 1, new QTableWidgetItem(qValue.toString()));
                    table->item(j, 1)->setTextAlignment(Qt::AlignHCenter|Qt::AlignVCenter);
                }
            }
        }
    }
}

void DataTabWidget_Robo::ResizeColumn(QTableWidget *table, int nWidth)
{
    QHeaderView* header = table->horizontalHeader();
    QList<int> widthlist;
    double sumWidth = 0;

    for(int i = 0; i < table->columnCount(); i++)
    {
        header->setResizeMode(i, QHeaderView::ResizeToContents);
        widthlist.append(header->sectionSize(i));
        sumWidth += header->sectionSize(i);
    }

    double wFactor = nWidth / sumWidth;
    for(int i = 0; i < table->columnCount(); i++)
    {
        header->setResizeMode(i, QHeaderView::Interactive);
        header->resizeSection(i, widthlist[i]*wFactor);
    }
}

QVariant DataTabWidget_Robo::GetDataValue(int idx)
{
    QVariant val;

    if(m_pDataManager->GetDataList(idx).strValueType == UI8)
        val = m_pDataManager->GetDataValue(idx).value.val.ui8;
    else if(m_pDataManager->GetDataList(idx).strValueType == UI16)
        val = m_pDataManager->GetDataValue(idx).value.val.ui16;
    else if(m_pDataManager->GetDataList(idx).strValueType == UI32)
        val = m_pDataManager->GetDataValue(idx).value.val.ui32;
    else if(m_pDataManager->GetDataList(idx).strValueType == I8)
        val = m_pDataManager->GetDataValue(idx).value.val.i8;
    else if(m_pDataManager->GetDataList(idx).strValueType == I16)
        val = m_pDataManager->GetDataValue(idx).value.val.i16;
    else if(m_pDataManager->GetDataList(idx).strValueType == I32)
        val = m_pDataManager->GetDataValue(idx).value.val.i32;
    else if(m_pDataManager->GetDataList(idx).strValueType == F32)
        val = m_pDataManager->GetDataValue(idx).value.val.f32;
    else if(m_pDataManager->GetDataList(idx).strValueType == F64)
        val = m_pDataManager->GetDataValue(idx).value.val.f64;
    else if(m_pDataManager->GetDataList(idx).strValueType == CH)
        val = m_pDataManager->GetDataValue(idx).qValue.toString();
    else
        val = "";

    return val;
}

void DataTabWidget_Robo::changedTab(int nIndex)
{
    QTableWidget* table = qobject_cast<QTableWidget*>(m_pTabWidget->widget(m_nCurTab));
    disconnect(table, SIGNAL(itemClicked(QTableWidgetItem*)), this, SLOT(clickedOnItem(QTableWidgetItem*)));
    disconnect(this, SIGNAL(pageChange(int)), table->verticalScrollBar(), SLOT(setValue(int)));

    m_nCurTab = nIndex;

    table = qobject_cast<QTableWidget*>(m_pTabWidget->widget(m_nCurTab));
    connect(table, SIGNAL(itemClicked(QTableWidgetItem*)), this, SLOT(clickedOnItem(QTableWidgetItem*)));
    connect(this, SIGNAL(pageChange(int)), table->verticalScrollBar(), SLOT(setValue(int)));
}

void DataTabWidget_Robo::clickedPageUp()
{
    int result = m_listCurPage[m_nCurTab] - m_nPageStep;

    if(result < m_listMinPage[m_nCurTab])
        result = m_listMinPage[m_nCurTab];

    m_listCurPage.replace(m_nCurTab, result);

    emit pageChange(m_listCurPage[m_nCurTab]);
}

void DataTabWidget_Robo::clickedPageDown()
{
    int result = m_listCurPage[m_nCurTab] + m_nPageStep;

    if(result > m_listMaxPage[m_nCurTab])
        result = m_listMaxPage[m_nCurTab];

    m_listCurPage.replace(m_nCurTab, result);

    emit pageChange(m_listCurPage[m_nCurTab]);
}

void DataTabWidget_Robo::clickedOnItem(QTableWidgetItem *itm)
{
    int nRow = itm->row();
    int nCol = itm->column();
    QString strTemp = "";

    int nIndex = GetIndex(nRow);

    QTableWidget* table = qobject_cast<QTableWidget*>(m_pTabWidget->widget(m_nCurTab));

    if(m_pDataManager->GetDataList(nIndex).bUseValue == true)
    {
        if(nCol == 1)
        {
            if(m_pDataManager->GetDataList(nIndex).strValueType == UI8 ||
                    m_pDataManager->GetDataList(nIndex).strValueType == UI16 ||
                    m_pDataManager->GetDataList(nIndex).strValueType == UI32 ||
                    m_pDataManager->GetDataList(nIndex).strValueType == I8 ||
                    m_pDataManager->GetDataList(nIndex).strValueType == I16 ||
                    m_pDataManager->GetDataList(nIndex).strValueType == I32 ||
                    m_pDataManager->GetDataList(nIndex).strValueType == F32 ||
                    m_pDataManager->GetDataList(nIndex).strValueType == F64)
                if(QWidget* widget = qobject_cast<QWidget*>(sender()))
                {
                    Dlg_Numpad numDlg(this);

                    numDlg.autoPosition(widget);
                    numDlg.setPrevValue(table->item(nRow, nCol)->text());
                    numDlg.setMinMaxValue(m_pDataManager->GetDataList(nIndex).dMin, m_pDataManager->GetDataList(nIndex).dMax);

                    if(numDlg.exec() == QDialog::Accepted)
                    {
                        strTemp = QString::number(numDlg.getFValue());
                        QTableWidgetItem* val = new QTableWidgetItem(strTemp);
                        table->setItem(nRow, nCol, val);
                        table->item(nRow, nCol)->setTextAlignment(Qt::AlignHCenter|Qt::AlignVCenter);
                    }
                    else
                        return;
                }
        }
    }
}

void DataTabWidget_Robo::stnNumChange(int nStn)
{
    m_pDataManager.data()->SetStn(nStn);
    RefreshData();
}

void DataTabWidget_Robo::clickedBtnSave(int nStn)
{
    Save(nStn);
}

void DataTabWidget_Robo::clickedBtnRefresh()
{
    RefreshData();
}

int DataTabWidget_Robo::GetIndex(int nRow)
{
    int nIndex = 0;
    for(int i = 0; i < m_nCurTab; i++)
    {
        nIndex += m_listTabSize[i] + 1;
    }

    if(m_pTabWidget->tabText(m_nCurTab) == "PARAM")
        nIndex += nRow;
    else
        nIndex += nRow + 1;

    return nIndex;
}

void DataTabWidget_Robo::RefreshData()
{
    m_pDataManager->GetValueRobo();

    int nTabSize = m_pTabWidget->count();
    for(int i = 0; i < nTabSize; i++)
    {
        int nGap = 0;
        if(m_listTabSize.size() == 1)
        {
            if(m_pTabWidget->tabText(0) == "PARAM")
                nGap = 0;
            else
                nGap = 1;
        }
        else
        {
            for(int z = 0; z < i; z++)
                nGap += m_listTabSize[z] + 1;
            nGap += 1;
        }

        QTableWidget* table = qobject_cast<QTableWidget*>(m_pTabWidget->widget(i));
        for(int j = 0; j < table->rowCount(); j++)
        {
            QVariant qValue = GetDataValue(j + nGap);

            if(m_pDataManager->GetDataList(j + nGap).bUseValue == true)
            {
                if(m_pDataManager->GetDataList(j + nGap).bUseCombo == true)
                {
                    AlignComboBox* combo = new AlignComboBox(Qt::AlignCenter);
                    combo->addItems(m_pDataManager->GetDataList(j + nGap).listCombo);
                    combo->setCurrentIndex(qValue.toInt());

                    table->setCellWidget(j, 1, combo);
                }
                else if(m_pDataManager->GetDataList(j + nGap).bUseBtn == true)
                {
                    BoolPushButton* btn = new BoolPushButton(qValue.toBool(), m_pDataManager->GetDataList(j + nGap).strBtnType, this);

                    table->setCellWidget(j, 1, btn);
                }
                else
                {
                    table->setItem(j, 1, new QTableWidgetItem(qValue.toString()));
                    table->item(j, 1)->setTextAlignment(Qt::AlignHCenter|Qt::AlignVCenter);
                }
            }
        }
    }
}

void DataTabWidget_Robo::Save(int nStn)
{
    int nCurTab = 0;
    int nAddTabSize = 0;
    int nSize = m_pDataManager->GetDataSize();
    m_pDataManager->ClearDataValue();

    if(m_listTabSize.size() == 1)
    {
        for(int i = 0; i < nSize; i++)
        {
            RDataValue value;
            value.bUse = m_pDataManager->GetDataList(i).bUseValue;
            value.strDescription = m_pDataManager->GetDataList(i).strDescription;

            if(value.bUse == true)
            {
                QTableWidget* table = qobject_cast<QTableWidget*>(m_pTabWidget->widget(nCurTab));
                int nGap = 0;

                if(m_pTabWidget->tabText(nCurTab) == "PARAM")
                    nGap = 0;
                else
                    nGap = 1;

                QVariant ret;
                if(m_pDataManager->GetDataList(i).bUseCombo)
                {
                    QComboBox* combo = qobject_cast<QComboBox*>(table->cellWidget(i-nGap, 1));
                    ret = combo->currentIndex();
                }
                else if(m_pDataManager->GetDataList(i).bUseBtn)
                {
                    BoolPushButton* btn = qobject_cast<BoolPushButton*>(table->cellWidget(i-nGap, 1));
                    ret = btn->isChecked();
                }
                else
                {
                    ret = table->item(i-nGap, 1)->text();
                }

                if(m_pDataManager->GetDataList(i).strValueType == UI8)
                {
                    value.value.val.ui8 = ret.toInt();
                }
                else if(m_pDataManager->GetDataList(i).strValueType == UI16)
                {
                    value.value.val.ui16 = ret.toInt();
                }
                else if(m_pDataManager->GetDataList(i).strValueType == UI32)
                {
                    value.value.val.ui32 = ret.toInt();
                }
                else if(m_pDataManager->GetDataList(i).strValueType == I8)
                {
                    value.value.val.i8 = ret.toInt();
                }
                else if(m_pDataManager->GetDataList(i).strValueType == I16)
                {
                    value.value.val.i16 = ret.toInt();
                }
                else if(m_pDataManager->GetDataList(i).strValueType == I32)
                {
                    value.value.val.i32 = ret.toInt();
                }
                else if(m_pDataManager->GetDataList(i).strValueType == F32)
                {
                    value.value.val.f32 = ret.toFloat();
                }
                else if(m_pDataManager->GetDataList(i).strValueType == F64)
                {
                    value.value.val.f64 = ret.toDouble();
                }
            }
            m_pDataManager->PushDataValue(value);
        }
        m_pDataManager->Save(nStn);
    }
    else
    {
        for(int i = 0; i < nSize; i++)
        {
            if(m_listTabSize[nCurTab] + nAddTabSize == i - 1)
            {
                nAddTabSize += m_listTabSize[nCurTab] + 1;
                nCurTab++;
            }

            RDataValue value;
            value.bUse = m_pDataManager->GetDataList(i).bUseValue;
            value.strDescription = m_pDataManager->GetDataList(i).strDescription;

            if(value.bUse == true)
            {
                QTableWidget* table = qobject_cast<QTableWidget*>(m_pTabWidget->widget(nCurTab));

                QVariant ret;
                if(m_pDataManager->GetDataList(i).bUseCombo)
                {
                    QComboBox* combo = qobject_cast<QComboBox*>(table->cellWidget(i-nAddTabSize-1, 1));
                    ret = combo->currentIndex();
                }
                else if(m_pDataManager->GetDataList(i).bUseBtn)
                {
                    BoolPushButton* btn = qobject_cast<BoolPushButton*>(table->cellWidget(i-nAddTabSize-1, 1));
                    ret = btn->isChecked();
                }
                else
                {
                    ret = table->item(i-nAddTabSize-1, 1)->text();
                }

                if(m_pDataManager->GetDataList(i).strValueType == UI8)
                {
                    value.value.val.ui8 = ret.toInt();
                }
                else if(m_pDataManager->GetDataList(i).strValueType == UI16)
                {
                    value.value.val.ui16 = ret.toInt();
                }
                else if(m_pDataManager->GetDataList(i).strValueType == UI32)
                {
                    value.value.val.ui32 = ret.toInt();
                }
                else if(m_pDataManager->GetDataList(i).strValueType == I8)
                {
                    value.value.val.i8 = ret.toInt();
                }
                else if(m_pDataManager->GetDataList(i).strValueType == I16)
                {
                    value.value.val.i16 = ret.toInt();
                }
                else if(m_pDataManager->GetDataList(i).strValueType == I32)
                {
                    value.value.val.i32 = ret.toInt();
                }
                else if(m_pDataManager->GetDataList(i).strValueType == F32)
                {
                    value.value.val.f32 = ret.toFloat();
                }
                else if(m_pDataManager->GetDataList(i).strValueType == F64)
                {
                    value.value.val.f64 = ret.toDouble();
                }
            }
            m_pDataManager->PushDataValue(value);
        }
        m_pDataManager->Save(nStn);
    }
}

void DataTabWidget_Robo::copySave(int nFromStn, int nToStn)
{
    m_pDataManager->ClearDataValue();

    m_pDataManager->GetValueRobo(nFromStn);

    m_pDataManager->Save(nToStn);
}

void DataTabWidget_Robo::Move(int x, int y)
{
    m_pTabWidget->move(x, y);
}

void DataTabWidget_Robo::SetPageBtn()
{
    emit showPageBtn(m_bShowPageBtn);
}

bool DataTabWidget_Robo::isChanged()
{
    int tabSize = m_pTabWidget->count();
    QList<QPair<QPair<QString, QVariant>, QPair<bool, bool> > > data;

    for(int i = 0; i < m_pDataManager->GetDataSize(); i++)
    {
        if(m_pDataManager->GetDataValue(i).bUse)
        {
            QPair<QString, QVariant> firstPair(m_pDataManager->GetDataValue(i).strDescription, GetDataValue(i));
            QPair<bool, bool>   secondPair(m_pDataManager->GetDataList(i).bUseCombo, m_pDataManager->GetDataList(i).bUseBtn);

            QPair<QPair<QString, QVariant>, QPair<bool, bool> > combinedPair(firstPair, secondPair);

            data.append(combinedPair);
        }
    }

    int nDataCount = 0;
    for(int i = 0; i < tabSize; i++)
    {
        QTableWidget* table = qobject_cast<QTableWidget*>(m_pTabWidget->widget(i));
        for(int j = 0; j < table->rowCount(); j++)
        {
            if(data[nDataCount].first.first == table->item(j, 0)->text() )
            {
                QVariant ret;
                if(data[nDataCount].second.first)
                {
                    QComboBox* combo = qobject_cast<QComboBox*>(table->cellWidget(j, 1));
                    ret = combo->currentIndex();
                }
                else if(data[nDataCount].second.second)
                {
                    BoolPushButton* btn = qobject_cast<BoolPushButton*>(table->cellWidget(j, 1));
                    if(btn->isChecked())
                        ret = 1;
                    else
                        ret = 0;
                }
                else
                {
                    ret = table->item(j, 1)->text();
                }

                if(data[nDataCount].first.second.toString() != ret.toString())
                {
                    qDebug("%s>>>>[%d]%s =>  %s : %s",
                           Q_FUNC_INFO,
                           nDataCount,
                           table->item(j, 0)->text().toLocal8Bit().data(),
                           data[nDataCount].first.second.toString().toLocal8Bit().data(),
                           ret.toString().toLocal8Bit().data() );

                    return true;
                }
                else
                {
                    nDataCount++;
                }
            }
        }
    }

    return false;
}

void DataTabWidget_Robo::clearTable()
{
    int nTabSize = m_pTabWidget->count();
    for(int i = 0; i < nTabSize; i++)
    {
        int nGap = 0;
        if(m_listTabSize.size() == 1)
        {
            if(m_pTabWidget->tabText(0) == "PARAM")
                nGap = 0;
            else
                nGap = 1;
        }
        else
        {
            for(int z = 0; z < i; z++)
                nGap += m_listTabSize[z] + 1;
            nGap += 1;
        }

        QTableWidget* table = qobject_cast<QTableWidget*>(m_pTabWidget->widget(i));
        for(int j = 0; j < table->rowCount(); j++)
        {
            if(m_pDataManager->GetDataList(j + nGap).bUseValue == true)
            {
                if(m_pDataManager->GetDataList(j + nGap).bUseCombo == true)
                {
                    AlignComboBox* combo = new AlignComboBox(Qt::AlignCenter);
                    combo->addItems(m_pDataManager->GetDataList(j + nGap).listCombo);
                    combo->setCurrentIndex(0);

                    table->setCellWidget(j, 1, combo);
                }
                else if(m_pDataManager->GetDataList(j + nGap).bUseBtn == true)
                {
                    BoolPushButton* btn = new BoolPushButton(false, m_pDataManager->GetDataList(j + nGap).strBtnType, this);

                    table->setCellWidget(j, 1, btn);
                }
                else
                {
                    table->setItem(j, 1, new QTableWidgetItem("0"));
                    table->item(j, 1)->setTextAlignment(Qt::AlignHCenter|Qt::AlignVCenter);
                }
            }
        }
    }
}

bool DataTabWidget_Robo::getButtonChecked(QString strType)
{
    int nTabSize = m_pTabWidget->count();
    for(int i = 0; i < nTabSize; i++)
    {
        int nGap = 0;
        if(m_listTabSize.size() == 1)
        {
            if(m_pTabWidget->tabText(0) == "PARAM")
                nGap = 0;
            else
                nGap = 1;
        }
        else
        {
            for(int z = 0; z < i; z++)
                nGap += m_listTabSize[z] + 1;
            nGap += 1;
        }

        QTableWidget* table = qobject_cast<QTableWidget*>(m_pTabWidget->widget(i));
        for(int j = 0; j < table->rowCount(); j++)
        {
            if(m_pDataManager->GetDataList(j + nGap).bUseValue == true)
            {
                if(m_pDataManager->GetDataList(j + nGap).bUseBtn == true)
                {
                    if(m_pDataManager->GetDataList(j + nGap).strBtnType  == "MOTION_METHOD")
                    {
                        BoolPushButton* btn = qobject_cast<BoolPushButton*>(table->cellWidget(j, 1));

                        return btn->isChecked();
                    }
                }
            }
        }
    }
}

void DataTabWidget_Robo::getValueRobo(int nStn)
{
    m_pDataManager->GetValueRobo(nStn);
}

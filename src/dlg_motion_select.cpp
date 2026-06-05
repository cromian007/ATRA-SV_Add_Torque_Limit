#include "dlg_motion_select.h"
#include "ui_dlg_motion_select.h"
#include "clickablewidgets.h"
#include "define_default.h"
#include "dlg_numpad.h"
#include "dlg_messagebox.h"
#include <QDebug>

Dlg_Motion_Select::Dlg_Motion_Select(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dlg_Motion_Select)
{
    ui->setupUi(this);

    Initialize();
}

Dlg_Motion_Select::~Dlg_Motion_Select()
{
    delete ui;
}

void Dlg_Motion_Select::Initialize()
{
    initStruct();
    initButton();
    initWidget();
    initConnect();

    setStationNo(1);
}

void Dlg_Motion_Select::initButton()
{
    m_pButtGroup = new QButtonGroup(this);

    QList<QPushButton*> buttons = findChildren<QPushButton*>();
    for(QPushButton* button : buttons)
    {
        if(button != ui->btn_cancel && button != ui->btn_ok
                && button != ui->btn_stn_up && button != ui->btn_stn_down
                && button != ui->btn_slot_up && button != ui->btn_slot_down)
        {

            button->setCheckable(true);
        }
    }

    m_pButtGroup->addButton(ui->btn_home, GM_HOME);
    m_pButtGroup->addButton(ui->btn_ready, GM_READY);
    m_pButtGroup->addButton(ui->btn_pick, GM_PICK);
    m_pButtGroup->addButton(ui->btn_place, GM_PLACE);
    m_pButtGroup->addButton(ui->btn_wait, GM_WAIT);
    m_pButtGroup->addButton(ui->btn_extend, GM_EXT);
    m_pButtGroup->addButton(ui->btn_retract, GM_RET);
    m_pButtGroup->addButton(ui->btn_up, GM_UP);
    m_pButtGroup->addButton(ui->btn_down, GM_DOWN);
    m_pButtGroup->addButton(ui->btn_teach, GM_TEACH);
    m_pButtGroup->addButton(ui->btn_map, GM_MAP);
    m_pButtGroup->addButton(ui->btn_vision, GM_VISION);
    m_pButtGroup->addButton(ui->btn_deley_set, GM_DELAY);
    m_pButtGroup->addButton(ui->btn_offset_set, GM_OFFSET);

    m_pButtGroup->setExclusive(true);

    ui->btn_stn_up->setIcon(QIcon(":/icon/resource/up.png"));
    ui->btn_stn_up->setIconSize(QSize(20, 20));
    ui->btn_stn_down->setIcon(QIcon(":/icon/resource/down.png"));
    ui->btn_stn_down->setIconSize(QSize(20, 20));

    ui->btn_slot_up->setIcon(QIcon(":/icon/resource/up.png"));
    ui->btn_slot_up->setIconSize(QSize(20, 20));
    ui->btn_slot_down->setIcon(QIcon(":/icon/resource/down.png"));
    ui->btn_slot_down->setIconSize(QSize(20, 20));

    ui->radioButton_arm_lower->setChecked(true);
    ui->radioButton_dual_single->setChecked(true);
    ui->radioButton_pick->setChecked(true);
}

void Dlg_Motion_Select::initConnect()
{
    connect(ui->btn_stn_up, SIGNAL(clicked()), this, SLOT(onHandleButtons()));
    connect(ui->btn_stn_down, SIGNAL(clicked()), this, SLOT(onHandleButtons()));
    connect(ui->btn_slot_up, SIGNAL(clicked()), this, SLOT(onHandleButtons()));
    connect(ui->btn_slot_down, SIGNAL(clicked()), this, SLOT(onHandleButtons()));
    connect(ui->btn_ok, SIGNAL(clicked()), this, SLOT(onHandleButtons()));
    connect(ui->btn_cancel, SIGNAL(clicked()), this, SLOT(onHandleButtons()));

    connect(ui->line_station, SIGNAL(clicked()), this, SLOT(onClickedLineEdit()));
    connect(ui->line_slot, SIGNAL(clicked()), this, SLOT(onClickedLineEdit()));

    connect(ui->line_delay, SIGNAL(clicked()), this, SLOT(onClickedLineEdit()));
    connect(ui->line_offset_t_value, SIGNAL(clicked()), this, SLOT(onClickedLineEdit()));
    connect(ui->line_offset_z_value, SIGNAL(clicked()), this, SLOT(onClickedLineEdit()));

    connect( m_pButtGroup, SIGNAL(buttonClicked(QAbstractButton *)), this, SLOT(onHandleButtonGroup(QAbstractButton *)) );
    //dual/single
    connect(ui->radioButton_dual_dual, SIGNAL(clicked()), this, SLOT(onHandleRadioButton()));
    connect(ui->radioButton_dual_single, SIGNAL(clicked()), this, SLOT(onHandleRadioButton()));

    //upper/lower
    connect(ui->radioButton_arm_upper, SIGNAL(clicked()), this, SLOT(onHandleRadioButton()));
    connect(ui->radioButton_arm_lower, SIGNAL(clicked()), this, SLOT(onHandleRadioButton()));

    //cur cmd
    connect(ui->radioButton_pick, SIGNAL(clicked()), this, SLOT(onHandleRadioButton()));
    connect(ui->radioButton_place, SIGNAL(clicked()), this, SLOT(onHandleRadioButton()));

}

void Dlg_Motion_Select::initStruct()
{
    m_stGmSetting.nStation  = 1;
    m_stGmSetting.nSlot = 1;
    m_stGmSetting.nDual = GM_SINGLE;
    m_stGmSetting.nArm = GM_LOWER;
    m_stGmSetting.nCmd = 0;
    m_stGmSetting.nMotion = GM_NONE;
    m_stGmSetting.nDelay = 0;
    m_stGmSetting.dOffT = 0;
    m_stGmSetting.dOffZ = 0;

    m_stListDisplay = m_stGmSetting;
}

void Dlg_Motion_Select::initWidget()
{
    addClickable(&ui->line_station);
    addClickable(&ui->line_slot);
    addClickable(&ui->line_delay);
    addClickable(&ui->line_offset_t_value);
    addClickable(&ui->line_offset_z_value);

    ui->line_delay->setText("0");
    ui->line_offset_t_value->setText("0");
    ui->line_offset_z_value->setText("0");
}

void Dlg_Motion_Select::setStationNo(int stnNo)
{
    m_nStnNo = stnNo;

    if(stnNo < 1){
        m_nStnNo = 1;
    }

    if(stnNo > DEF_MAX_NUM_STATION){
        m_nStnNo = DEF_MAX_NUM_STATION;
    }

    ui->line_station->setText(QString::number(m_nStnNo));
    m_stListDisplay.nStation = stnNo;
    setSlotNo(1);

    if(m_stListDisplay.nMotion >= GM_HOME && m_stListDisplay.nMotion<=GM_MAP)
        updateList();
}

void Dlg_Motion_Select::setSlotNo(int slotNo)
{
    if(slotNo < 1)
    {
        m_nSlotNo = 0;
        ui->line_slot->setText(QString::number(m_nSlotNo));
        return;
    }

    QString valName = tr(VAR_STNPARAM_NUMSLOT).arg(m_nStnNo);
    cn_variant value;

    if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) == CN_ERR_NONE)
    {
        if(slotNo > value.val.f32)
            m_nSlotNo = value.val.f32;
        else
            m_nSlotNo = slotNo;
    }
    else
    {
        m_nSlotNo = 0;
    }

    ui->line_slot->setText(QString::number(m_nSlotNo));
    m_stListDisplay.nSlot = m_nSlotNo;

    if(m_stListDisplay.nMotion >= GM_HOME && m_stListDisplay.nMotion<=GM_MAP)
        updateList();
}

void Dlg_Motion_Select::setDelayNum(double dDelay)
{
    ui->line_delay->setText(QString::number(dDelay));
    m_stListDisplay.nDelay = dDelay;

    if(m_stListDisplay.nMotion == GM_DELAY)
        updateList();
}

void Dlg_Motion_Select::setOffsetNum(bool bZAxis, double dOffset)
{
    if(bZAxis)
    {
        ui->line_offset_z_value->setText(QString::number(dOffset));
        m_stListDisplay.dOffZ = dOffset;
    }
    else
    {
        ui->line_offset_t_value->setText(QString::number(dOffset));
        m_stListDisplay.dOffT = dOffset;
    }

    if( m_stListDisplay.nMotion == GM_OFFSET )
        updateList();
}

void Dlg_Motion_Select::resultSetting()
{
    initStruct();
    m_stGmSetting.nMotion = (GM_MOTION)m_pButtGroup->checkedId();

    if(m_stGmSetting.nMotion == GM_DELAY)
    {
        m_stGmSetting.nDelay = ui->line_delay->text().toDouble();
        return;
    }
    else if(m_stGmSetting.nMotion == GM_OFFSET)
    {
        m_stGmSetting.dOffT = ui->line_offset_t_value->text().toDouble();
        m_stGmSetting.dOffZ = ui->line_offset_z_value->text().toDouble();
        return;
    }
    else if(m_stGmSetting.nMotion == GM_VISION)
    {
        return;
    }

    m_stGmSetting.nStation  = m_nStnNo;
    m_stGmSetting.nSlot = m_nSlotNo;

    m_stGmSetting.nDual = ui->radioButton_dual_dual->isChecked() ? GM_DUAL : GM_SINGLE;
    m_stGmSetting.nArm = ui->radioButton_arm_upper->isChecked() ? GM_UPPER : GM_LOWER;
    m_stGmSetting.nCmd = ui->radioButton_pick->isChecked() ? 0 : 1;


    if(m_stGmSetting.nMotion == GM_PICK)
    {
        if(m_stGmSetting.nCmd != 0)
            m_stGmSetting.nCmd = 0;
    }
    else if(m_stGmSetting.nMotion == GM_PLACE)
    {
        if(m_stGmSetting.nCmd != 1)
            m_stGmSetting.nCmd = 1;
    }    
}

void Dlg_Motion_Select::onClickedLineEdit()
{
    //if(QWidget* widget = qobject_cast<QWidget*>(sender()))

    if(QLineEdit* widget = qobject_cast<QLineEdit*>(sender()))
    {
        Dlg_Numpad numpad;

        if(widget == ui->line_station)
        {
            numpad.setMinMaxValue(1, DEF_MAX_NUM_STATION);
        }

        if(numpad.exec() == QDialog::Accepted)
        {
            if(widget == ui->line_station)
                setStationNo((int)numpad.getFValue());
            else if(widget == ui->line_slot)
                setSlotNo((int)numpad.getFValue());
            else if(widget == ui->line_delay)
                setDelayNum(numpad.getFValue());
            else if(widget == ui->line_offset_t_value)
                setOffsetNum(false, numpad.getFValue());
            else if(widget == ui->line_offset_z_value)
                setOffsetNum(true, numpad.getFValue());
        }
    }    
}

void Dlg_Motion_Select::onHandleButtons()
{
    dlg_messagebox message;

    if(QPushButton* btn = qobject_cast<QPushButton*>(sender()))
    {
        if(btn == ui->btn_ok)
        {
            if(m_pButtGroup->checkedId() == -1)
            {
                message.msgInfo(MSG_FORBID, "SETTING", "Check Motion Set");
                message.exec();                
                return;
            }
            else if( (GM_MOTION)m_pButtGroup->checkedId() == GM_DELAY)
            {
                if(m_stListDisplay.nDelay == 0)
                {
                    message.msgInfo(MSG_FORBID, "SETTING", "Check Motion Set");
                    message.exec();
                    return;
                }
            }
            else if( (GM_MOTION)m_pButtGroup->checkedId() == GM_OFFSET)
            {
                if(m_stListDisplay.dOffT == 0.0f && m_stListDisplay.dOffZ == 0.0f)
                {
                    message.msgInfo(MSG_FORBID, "SETTING", "Check Motion Set");
                    message.exec();
                    return;
                }
            }
            resultSetting();
            accept();
        }
        else if(btn == ui->btn_cancel)
        {
            reject();
        }
        else if(btn == ui->btn_stn_up)
        {
            setStationNo(m_nStnNo + 1);
        }
        else if(btn == ui->btn_stn_down)
        {
            setStationNo(m_nStnNo - 1);
        }
        else if(btn == ui->btn_slot_up)
        {
            setSlotNo(m_nSlotNo + 1);
        }
        else if(btn == ui->btn_slot_down)
        {
            setSlotNo(m_nSlotNo - 1);
        }
    }

    if(m_stListDisplay.nMotion >= GM_HOME && m_stListDisplay.nMotion<=GM_MAP)
        updateList();
}

QString Dlg_Motion_Select :: MotionToString(GM_MOTION nMotion)
{
    QMap<GM_MOTION, QString> motionMap;

    motionMap.insert(GM_NONE, "NONE");
    motionMap.insert(GM_HOME, "HOME");
    motionMap.insert(GM_READY, "REDY");
    motionMap.insert(GM_PICK, "PICK");
    motionMap.insert(GM_PLACE, "PLACE");
    motionMap.insert(GM_WAIT, "WAIT");
    motionMap.insert(GM_EXT, "EXTEND");
    motionMap.insert(GM_RET, "RETRACT");
    motionMap.insert(GM_UP, "UP");
    motionMap.insert(GM_TEACH, "TEACH");
    motionMap.insert(GM_DOWN, "DOWN");
    motionMap.insert(GM_MAP, "MAP");
    motionMap.insert(GM_VISION, "VISION");
    motionMap.insert(GM_DELAY, "DELAY");
    motionMap.insert(GM_OFFSET, "OFFSET");

    return motionMap.value(nMotion, "UNKNOWN");
}

QString Dlg_Motion_Select :: DualToString(GM_DUALARM nDual)
{
    QString str;
    if(nDual == GM_DUAL)
        str = "DUAL";
    else
        str = "SINGLE";

    return str;
}

QString Dlg_Motion_Select :: ArmToString(GM_ARM nArm)
{
    QString str;
    if(nArm == GM_UPPER)
        str = "UPPER";
    else
        str = "LOWER";

    return str;
}

void Dlg_Motion_Select :: onHandleButtonGroup(QAbstractButton *)
{
    m_stListDisplay.nMotion = (GM_MOTION)m_pButtGroup->checkedId();
    updateList();
}

void Dlg_Motion_Select :: onHandleRadioButton()
{
    if(QRadioButton *btn = qobject_cast<QRadioButton*>(sender()))
    {
        m_stListDisplay.nDual = ui->radioButton_dual_dual->isChecked() ? GM_DUAL : GM_SINGLE;
        m_stListDisplay.nArm = ui->radioButton_arm_upper->isChecked() ?  GM_UPPER : GM_LOWER;
        m_stListDisplay.nCmd = ui->radioButton_pick->isChecked() ?       0 : 1;

        if(m_stListDisplay.nMotion >= GM_HOME && m_stListDisplay.nMotion<=GM_MAP)
            updateList();
    }

}

void Dlg_Motion_Select :: updateList()
{
    QStringList strList;
    ui->CurListWidget->clear();

    strList.append(QString("MOTION: %1").arg(MotionToString(m_stListDisplay.nMotion)));
    if(m_stListDisplay.nMotion == GM_DELAY)
    {
        strList.append(QString("DELAY: %1").arg(m_stListDisplay.nDelay));//delay
    }
    else if(m_stListDisplay.nMotion == GM_OFFSET)
    {
        strList.append(QString("Z OFFSET: %1").arg(m_stListDisplay.dOffZ));//offset Z
        strList.append(QString("T OFFSET: %1").arg(m_stListDisplay.dOffT));//offset T
    }
    else if(m_stListDisplay.nMotion == GM_VISION)
    {

    }
    else
    {
        strList.append(QString("CUR_CMD: %1").arg(m_stListDisplay.nCmd));
        strList.append(QString("STATION: %1").arg(m_stListDisplay.nStation));        
        strList.append(QString("SLOT: %1").arg(m_stListDisplay.nSlot));
        strList.append(QString("DUAL: %1").arg(DualToString(m_stListDisplay.nDual)));
        strList.append(QString("ARM: %1").arg(ArmToString(m_stListDisplay.nArm)));
    }
    ui->CurListWidget->addItems(strList);

    //qDebug() <<Q_FUNC_INFO <<ui->line_station->text();
    //ui->CurListWidget->addItem(QString("STN: %1").arg(m_stGmSetting.nMotion));
}

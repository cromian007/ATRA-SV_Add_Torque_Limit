#include "setup_robotspeed.h"
#include "ui_setup_robotspeed.h"


setup_robotspeed* setup_robotspeed::m_pInstance = NULL;

setup_robotspeed* setup_robotspeed::getInstance()
{
    if(m_pInstance == NULL){
        m_pInstance = new setup_robotspeed();
    }
    return m_pInstance;
}



setup_robotspeed::setup_robotspeed(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::setup_robotspeed)
{
    ui->setupUi(this);

    //connect(ui->btn_reset,SIGNAL(clicked()),this,SLOT(slotsetData()));
    //connect(ui->btn_save,SIGNAL(clicked()),this,SLOT(slotresetData()));
    loadData();
}

setup_robotspeed::~setup_robotspeed()
{
    delete ui;
}


void setup_robotspeed::loadData()
{
    QStringList valNames;
    QList<cn_variant> values;

    memset(&speed,0,sizeof(struct MOTIONSPEED));

    valNames.append(DEF_VAL_NONEWAFERSPD);
    valNames.append(DEF_VAL_ONWAFERSPD);
    valNames.append(DEF_VAL_HOMEPSD);
    valNames.append(DEF_VAL_UPDOWNSPD);

    nrobo->getVariables(valNames, values);

    if(values.size() == valNames.size()){
        speed.noneWaferspd = values[0].val.i16;
        speed.onWaferspd = values[0].val.i16;
        speed.homespd = values[0].val.i16;
        speed.updownSpd = values[0].val.i16;
    }

    switch(speed.noneWaferspd)
    {
        case SPEED_LOW:
        ui->nonwafer_low->setChecked(true);
        ui->nonwafer_mid->setChecked(false);
        ui->nonwafer_high->setChecked(false);
        break;

        case SPEED_MID:
        ui->nonwafer_low->setChecked(false);
        ui->nonwafer_mid->setChecked(true);
        ui->nonwafer_high->setChecked(false);
        break;

        case SPEED_HIGH:
        ui->nonwafer_low->setChecked(false);
        ui->nonwafer_mid->setChecked(false);
        ui->nonwafer_high->setChecked(true);
        break;
    }

    switch(speed.onWaferspd)
    {
        case SPEED_LOW:
        ui->onwafer_low->setChecked(true);
        ui->onwafer_mid->setChecked(false);
        ui->onwafer_high->setChecked(false);
        break;

        case SPEED_MID:
        ui->onwafer_low->setChecked(false);
        ui->onwafer_mid->setChecked(true);
        ui->onwafer_high->setChecked(false);
        break;

        case SPEED_HIGH:
        ui->onwafer_low->setChecked(false);
        ui->onwafer_mid->setChecked(false);
        ui->onwafer_high->setChecked(true);
        break;
    }


    switch(speed.homespd)
    {
        case HOME_LOW:
        ui->home_low->setChecked(true);
        ui->home_mid->setChecked(false);
        ui->home_high->setChecked(false);
        break;

        case HOME_MID:
        ui->home_low->setChecked(false);
        ui->home_mid->setChecked(true);
        ui->home_high->setChecked(false);
        break;

        case HOME_HIGH:
        ui->home_low->setChecked(false);
        ui->home_mid->setChecked(false);
        ui->home_high->setChecked(true);
        break;
    }

    switch(speed.updownSpd)
    {
        case SPEED_LOW:
        ui->updown_low->setChecked(true);
        ui->updown_mid->setChecked(false);
        ui->updown_high->setChecked(false);
        break;

        case SPEED_MID:
        ui->updown_low->setChecked(false);
        ui->updown_mid->setChecked(true);
        ui->updown_high->setChecked(false);
        break;

        case SPEED_HIGH:
        ui->updown_low->setChecked(false);
        ui->updown_mid->setChecked(false);
        ui->updown_high->setChecked(true);
        break;
    }
}

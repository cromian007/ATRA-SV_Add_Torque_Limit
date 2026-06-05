#include "dlg_stn_param_copy.h"
#include "ui_dlg_stn_param_copy.h"
#include "mainwindow.h"

dlg_stn_param_copy::dlg_stn_param_copy(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::dlg_stn_param_copy),
    station(job_test_station::getInstance()){
    ui->setupUi(this);

    setWindowTitle("Station Parameter Copy");

    connect(ui->btn_copy, SIGNAL(clicked()), this, SLOT(handdleButton()));
    connect(ui->btn_exit, SIGNAL(clicked()), this, SLOT(handdleButton()));
    connect(ui->btn_all_select, SIGNAL(clicked()), this, SLOT(handdleButton()));
    connect(ui->btn_all_deselect, SIGNAL(clicked()), this, SLOT(handdleButton()));
    connect(ui->btn_from_edit, SIGNAL(clicked()), this, SLOT(handdleButton()));

    for(int i=0; i<DEF_MAX_NUM_STATION; i++){
        add(QString::number(i+1));
    }

    align(3, 5);
}

dlg_stn_param_copy::~dlg_stn_param_copy(){
    delete ui;
}

void dlg_stn_param_copy::add(QString name){

    QPushButton* btn = new QPushButton(name);

    btn->setParent(ui->frame_station_btn);
    btn->setCheckable(true);
    btn->show();

    lstBtn.append(btn);
}

void dlg_stn_param_copy::align(int gap, int cut){

    int width_btn = 0;
    int height_btn = 0;

    width_btn = (ui->frame_station_btn->geometry().width() - (gap * 2)) / cut;

    if((lstBtn.size() % cut) != 0){
        height_btn = (ui->frame_station_btn->geometry().height() - (gap * 2)) / ((lstBtn.size() / cut) + 1);
    }
    else{
        height_btn = (ui->frame_station_btn->geometry().height() - (gap * 2)) / (lstBtn.size() / cut);
    }

    for(int i=0; i<lstBtn.size(); i++){

        lstBtn[i]->setGeometry(QRect(gap + ((width_btn + gap) * (i % cut)),
                                     gap + ((height_btn + gap) * (i / cut)),
                                     width_btn,
                                     height_btn));
    }
}

void dlg_stn_param_copy::autoPosition(QWidget *hint){

    QWidget* parentWidget = MainWindow::getInstance()->
                                getSubMenu()->widgetFrame;
    QPoint targetPos;

    targetPos.setX(parentWidget->width() - width() - 5);
    targetPos.setY(parentWidget->height() - height() - 35);

    if(hint){
        QPoint hintPos = hint->mapTo(parentWidget, QPoint(0, 0));

        if((hintPos.x() + (hint->width() / 2.0))
                        > (parentWidget->width() / 2.0)){
            targetPos.setX(0);
        }

        if((hintPos.y() + (hint->height() /2.0))
                        > (parentWidget->height() / 2.0)){
            targetPos.setY(0);
        }
    }

    move(parentWidget->mapToGlobal(targetPos));
}

void dlg_stn_param_copy::handdleButton(){

    QPushButton* btn = qobject_cast<QPushButton*>(sender());
    dlg_number numDlg(this);
    dlg_messagebox msg(this);

    if(btn == ui->btn_from_edit){
        if(numDlg.exec() == dlg_number::Accepted){

            float value = numDlg.getFValue();

            if(value != (int)value){
                msg.msgInfo(MSG_FORBID, "critical",
                                "Please enter the intager");
                msg.exec();
                return;
            }
            else if((value < 1.0f) || (value > DEF_MAX_NUM_STATION)){
                msg.msgInfo(MSG_FORBID, "critical",
                                "Not Valid Station Number!");
                msg.exec();
                return;
            }

            ui->lcdnumber_from->display(value);
        }
    }
    else if(btn == ui->btn_all_select){
        for(int i=0; i<lstBtn.size(); i++){
            lstBtn[i]->setChecked(true);
        }
    }
    else if(btn == ui->btn_all_deselect){
        for(int i=0; i<lstBtn.size(); i++){
            lstBtn[i]->setChecked(false);
        }
    }
    else if(btn == ui->btn_copy){
        parameterCopy();
    }
    else if(btn == ui->btn_exit){
        reject();
    }
}

void dlg_stn_param_copy::parameterCopy()
{
    int ret;
    dlg_messagebox msg(this);
    QList<QPushButton*> selectedBtn;
    QString valName;
    cn_variant value;

    station->readStnParam(ui->lcdnumber_from->intValue());
    station->getLoadedParam();

    for(int i=0; i<lstBtn.size(); i++)
    {
        if(lstBtn[i]->isChecked()){
            selectedBtn.append(lstBtn[i]);
        }
    }

    for(int i=0; i<selectedBtn.size(); i++){

        if((station->parameterSave(selectedBtn[i]->text().toInt())) != 0)
        {
            msg.msgInfo(MSG_FORBID, "variable save", "Save failed..");
            msg.exec();
            return;
        }


        station->getTabWidget()->copySave(ui->lcdnumber_from->intValue(), selectedBtn[i]->text().toInt());
        valName = VAR_STNPARAM_STATION_NUMBER_BG;
        value.val.f32 = selectedBtn[i]->text().toFloat();

        if((nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true)) != 0){
            msg.msgInfo(MSG_FORBID, "variable save", "Save failed..");
            msg.exec();
            return;
        }

        valName = VAR_STNPARAM_STATION_SAVE_FLAG;
        value.val.f32 = 1.0;

        if((nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true)) != 0){
            msg.msgInfo(MSG_FORBID, "variable save", "Save failed..");
            msg.exec();
            return;
        }

        do{
            ret = nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,VAR_STNPARAM_STATION_SAVE_FLAG, &value);
            //if((nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,VAR_STNPARAM_STATION_SAVE_FLAG, &value)) != 0)
            if(ret!=0)
            {
                msg.msgInfo(MSG_FORBID, "variable save", "Save failed..");
                msg.exec();
                return;
            }
            //qDebug("%s ret %d, value %f", Q_FUNC_INFO, ret, value.val.f32);
        }while(value.val.f32 != 0.0);
    }

    msg.msgInfo(MSG_INFORM, "variable save", "Save completed");
    msg.exec();

    nrobo->saveVariable();
    station->RefreshData();
}

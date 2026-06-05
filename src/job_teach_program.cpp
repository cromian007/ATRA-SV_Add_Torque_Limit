#include <QDebug>

#include "job_teach_program.h"
#include "ui_job_teach_program.h"
#include "dlg_program.h"
#include "dlg_keyboard.h"
#include "mainwindow.h"
#include "dlg_messagebox.h"

job_teach_program* job_teach_program::m_pInstance = NULL;

job_teach_program* job_teach_program::getInstance(){
    if(m_pInstance == NULL){
        m_pInstance = new job_teach_program();
    }
    return m_pInstance;
}

job_teach_program::job_teach_program(QWidget *parent) : QWidget(parent),
        ui(new Ui::job_teach_program),
        system(SystemStatus::getInstance()){
    ui->setupUi(this);
    ui->pushButton_teach_program_setstep->setText("SAVE");
    ui->label_teach_program->setText("MACRO NAME : ");

    ui->btn_copy->setPalette(Qt::darkBlue);
    ui->widget->hide();

    foreach (QObject* child, this->children()){
        foreach(QObject* element, child->children()){
            if(QWidget *widget = qobject_cast<QWidget *>(element)){
                if(QPushButton *button = qobject_cast<QPushButton *>(widget)){
                    connect(button, SIGNAL(clicked()),
                        this, SLOT(handdleButton()));
                    buttons.append(button);
                }
            }
        }
    }
}

job_teach_program::~job_teach_program(){
    delete ui;
}

void job_teach_program::on_btn_open_clicked()
{
    dlg_messagebox msg;
    dlg_program dlg;
    QStringList steps;
    QString strTrim;

    dlg.move(MainWindow::getInstance()->
             mapToGlobal(QPoint(120,105)));

    if(dlg.exec()){

        QString program = dlg.getSelectedProgram();

        ui->plainTextEdit_teach_program->clear();
        nrobo->getProgramSteps(program, steps);
        ui->lineEdit_teach_program->setText(program);

        for(int i = 0; i < steps.count(); i++){
            strTrim = steps[i];
            ui->plainTextEdit_teach_program->appendPlainText(strTrim.trimmed());
        }
    }
    else return;
}

void job_teach_program::on_pushButton_teach_program_setstep_clicked(){
    dlg_messagebox msg;

    if(!system->isLock()){
        msg.msgInfo(MSG_FORBID,"critical","Unauthorized..");
        msg.exec();
        return;
    }

    if(system->getMode() != TEACH_MANUAL){ //set step not able in repeat mode.
        msg.msgInfo(MSG_FORBID, "critical",
                    "You can't save program\nChange to Manual Mode!");
        msg.exec();
        return;
    }

    QTextDocument* txtdoc = ui->plainTextEdit_teach_program->document();

    QString prgName;
    QString strText = txtdoc->toPlainText();
    QStringList steps;

    prgName = ui->lineEdit_teach_program->text();
    steps = strText.split("\n", QString::SkipEmptyParts);

    if(strText==NULL){ //when the steps are no input!
        msg.msgInfo(MSG_FORBID,"critical","Input the Steps!");
        msg.exec();
        return;
    }

    if(prgName==NULL){ //when the prgName is no input!
       msg.msgInfo(MSG_FORBID,"critical","Input the Macro Name!");
       msg.exec();
       return;
    }    

   QStringList prgList;

   //clear Prgstep because bug..

   nrobo->clearCurProgram(0);

   if(nrobo->setProgramSteps(prgName,steps) == 0){
       msg.msgInfo(MSG_INFORM,"SAVE","Save Complete!");
       msg.exec();

       nrobo->saveProgram(prgName);
   }
   else{
       msg.msgInfo(MSG_FORBID,"SAVE","Save Failed..");
       msg.exec();
       return;
   }
}

//=================== KEY BOARD ===============================================


void job_teach_program::on_pushButton_keyboardShow_clicked()
{
    if(ui->widget->isHidden()){
        ui->widget->show();
        ui->plainTextEdit_teach_program->setGeometry(10,60,770,120);
    }
    else{
        ui->widget->hide();
        ui->plainTextEdit_teach_program->setGeometry(10,60,770,250);
    }
}

void job_teach_program::on_pushButton_shift_clicked()
{
    if(ui->pushButton_shift->isChecked()){

        foreach (QPushButton *button, buttons){
            if(button->text().length() == 1){
                QChar val = button->text().at(0);

                if(val.isLetter()){
                    button->setText(button->text().toUpper());
                }
            }
        }

        ui->btn_1->setText("!");
        ui->btn_2->setText("@");
        ui->btn_3->setText("#");
        ui->btn_4->setText("$");
        ui->btn_5->setText("%");
        ui->btn_6->setText("^");
        ui->btn_7->setText("&&");
        ui->btn_8->setText("*");
        ui->btn_9->setText("(");
        ui->btn_0->setText(")");
        ui->btn_minus->setText("_");
        ui->btn_plus->setText("=");
        ui->btn_largeleft->setText("{");
        ui->btn_largeright->setText("}");
        ui->btn_upperstr->setText("~");
        ui->btn_str->setText("\"");
        ui->btn_semicol->setText(":");
        ui->btn_comma->setText("<");
        ui->btn_dot->setText(">");
        ui->btn_slash->setText("?");
    }

    else{
        foreach (QPushButton *button, buttons){
            if(button->text().length() == 1){
                QChar val = button->text().at(0);

                if(val.isLetter()){
                    button->setText(button->text().toLower());
                }
            }
        }

        ui->btn_1->setText("1");
        ui->btn_2->setText("2");
        ui->btn_3->setText("3");
        ui->btn_4->setText("4");
        ui->btn_5->setText("5");
        ui->btn_6->setText("6");
        ui->btn_7->setText("7");
        ui->btn_8->setText("8");
        ui->btn_9->setText("9");
        ui->btn_0->setText("0");
        ui->btn_minus->setText("-");
        ui->btn_plus->setText("+");
        ui->btn_largeleft->setText("[");
        ui->btn_largeright->setText("]");
        ui->btn_upperstr->setText("`");
        ui->btn_str->setText("'");
        ui->btn_semicol->setText(";");
        ui->btn_comma->setText(",");
        ui->btn_dot->setText(".");
        ui->btn_slash->setText("/");
    }
}


void job_teach_program::handdleButton()
{
    if(QPushButton *btn = qobject_cast<QPushButton *>(sender()))
    {
        if(btn == ui->btn_Delete){
            if(ui->plainTextEdit_teach_program->hasFocus())
                ui->plainTextEdit_teach_program->textCursor().deletePreviousChar();
            else
                ui->lineEdit_teach_program->backspace();
        }
        if(btn == ui->btn_space){
            if(ui->plainTextEdit_teach_program->hasFocus())
                ui->plainTextEdit_teach_program->textCursor().insertText(" ");
        }
        else if(btn == ui->btn_enter){
            if(ui->plainTextEdit_teach_program->hasFocus())
                ui->plainTextEdit_teach_program->textCursor().insertText("\n");
        }
        else if(btn->text().length() == 1){
            if(ui->plainTextEdit_teach_program->hasFocus())
                ui->plainTextEdit_teach_program->textCursor().insertText(btn->text());
            else
                ui->lineEdit_teach_program->insert(btn->text());
        }
        else if(btn == ui->btn_left){
            if(ui->plainTextEdit_teach_program->hasFocus())
                ui->plainTextEdit_teach_program->moveCursor(QTextCursor::Left,QTextCursor::MoveAnchor);
            else
                ui->lineEdit_teach_program->cursorBackward(false, 1);
        }
        else if(btn == ui->btn_right){
            if(ui->plainTextEdit_teach_program->hasFocus())
                ui->plainTextEdit_teach_program->moveCursor(QTextCursor::Right,QTextCursor::MoveAnchor);
            else
                ui->lineEdit_teach_program->cursorForward(false, 1);
        }
        else if(btn == ui->btn_copy){
            if(ui->plainTextEdit_teach_program->hasFocus())
                ui->plainTextEdit_teach_program->copy();
            else
                ui->lineEdit_teach_program->copy();
        }
        else if(btn == ui->btn_paste){
            if(ui->plainTextEdit_teach_program->hasFocus())
                ui->plainTextEdit_teach_program->paste();
            else
                ui->lineEdit_teach_program->paste();
        }
        else if(btn == ui->btn_selectAll){
            if(ui->plainTextEdit_teach_program->hasFocus())
                ui->plainTextEdit_teach_program->selectAll();
            else
                ui->lineEdit_teach_program->selectAll();
        }
        else if(btn == ui->btn_undo){
            if(ui->plainTextEdit_teach_program->hasFocus())
                ui->plainTextEdit_teach_program->undo();
            else
                ui->lineEdit_teach_program->undo();
        }
        /*
        else
        {
            emit error("Not defined button");
        }
    }
    else
    {
        emit error("Not from button");*/
    }
}

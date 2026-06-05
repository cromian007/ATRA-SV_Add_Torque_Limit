#include <QXmlStreamReader>
#include <QXmlStreamWriter>
#include <QDebug>

#include "define_default.h"
#include "userparamter.h"

ParamTree::ParamTree(QString treeName, ParamTree *parent){
    name = treeName;
    parentPointer = parent;
}

ParamTree::ParamTree(ParamTree *parent){
    parentPointer = parent;
}

ParamTree::~ParamTree(){

}

ParamTree* ParamTree::appendChild(QString name){
    ParamTree* child = new ParamTree(this);

    child->setName(name);

    return appendChild(child);
}

ParamTree* ParamTree::appendChild(ParamTree *child){
    child->setParent(this);

    childrenNames.append(child->getName());
    children.append(child);

    return child;
}

bool ParamTree::deleteChild(ParamTree *child){
    int index = children.indexOf(child);

    if((index >= 0) && (index < childrenNames.size())){
        children.removeAt(index);
        childrenNames.removeAt(index);

        return true;
    }
    else{
        return false;
    }
}

void ParamTree::setParent(ParamTree *parent){
    parentPointer = parent;
}

ParamTree* ParamTree::getParent(){
    return parentPointer;
}

QList<QString> ParamTree::getChildrenNames(){
    return childrenNames;
}

QList<ParamTree *> ParamTree::getChildren(){
    return children;
}

void ParamTree::setDatas(QMap<QString, QString> treeDatas){
    datas = treeDatas;
}

QMap<QString, QString> ParamTree::getDatas(){
    return datas;
}

void ParamTree::clear(){
    childrenNames.clear();
    children.clear();
    datas.clear();
}

void ParamTree::appendDatas(QXmlStreamAttributes attrs){
    foreach(QXmlStreamAttribute attr, attrs){
        datas.insert(attr.name().toString(), attr.value().toString());
    }
}

ParamTree* ParamTree::operator[](QString key){
    int index = childrenNames.indexOf(key);

    if((index >= 0) && (index < children.size())){
        return children[index];
    }
    else{
        return NULL;
    }
}

void ParamTree::setName(QString treeName){
    name = treeName;
}

QString ParamTree::getName(){
    return name;
}


UserParamter::UserParamter(QObject *parent) : QObject(parent),
        userPara(new ParamTree()){
    readUserParam();
}

bool UserParamter::readUserParam(){
    QStringList oriForm;

    int err = nrobo->getUserParams(oriForm);

    switch(err){
        case CN_ERR_NONE:
            break;

        case CN_ERR_FAILED_LOADING:
        case CN_ERR_RETURN_ERROR:
            //qDebug() << "readUserParam() loading fail : " << err;
            break;

        default:
            //qDebug() << "readUserParam() unknown err : " << err;
            return false;
    }

    QString upStr;
    foreach(QString str, oriForm){
        upStr.append(str).append('\n');
    }

    QXmlStreamReader reader(upStr);

    ParamTree* buffer = userPara;
    buffer->clear();

    while(!reader.atEnd()){
        if(reader.readNextStartElement()){
            buffer = buffer->appendChild(reader.name().toString());
            buffer->appendDatas(reader.attributes());
        }
        else{
            buffer = buffer->getParent();
        }
    }

    if(userPara->getChildren().size() < 1){
        userPara->appendChild(DEF_UP_USERPARAM);

        writeUserParam();
    }

#if 0   //test code
    ParamTree* tree;
    if((tree = getParamTree("userparam/viewDIOs/", userPara)) != NULL){
        tree->deleteChild(tree->getChildren()[0]);
        QStringList test = treeToString(userPara).split('\n');
        foreach(QString str, test){
            //qDebug() << str;
        }

//        foreach(ParamTree* pt, tree->getChildren()){
//            foreach(QString key, pt->getDatas().keys()){
//                qDebug() << key << pt->getDatas()[key];
//            }

//            qDebug() << " ";
//        }
    }
#endif

    return true;
}

QString UserParamter::treeToString(ParamTree* tree){
    QString retVal;
    QXmlStreamWriter writer(&retVal);

    writer.setAutoFormatting(true);

    treeDecoder(tree, writer);

    return retVal;
}

void UserParamter::treeDecoder(ParamTree* tree, QXmlStreamWriter &writer){
    QList<QString> names = tree->getChildrenNames();
    QList<ParamTree*> treeList = tree->getChildren();
    int size = treeList.size();

    for(int i=0; i<size; i++){
        writer.writeStartElement(names[i]);

        QMap<QString, QString> dataMap = treeList[i]->getDatas();
        foreach(QString key, dataMap.keys()){
            writer.writeAttribute(key, dataMap[key]);
        }

        treeDecoder(treeList[i], writer);

        writer.writeEndElement();
    }
}

bool UserParamter::writeUserParam(){
    QStringList userParams = treeToString(userPara).split('\n');
    int err = nrobo->setUserParams(userParams);

    return err == CN_ERR_NONE;
}

ParamTree* UserParamter::getParamTree(QString addr, ParamTree *tree){
    ParamTree* retVal = NULL;
    int index = addr.indexOf('/');

    if((addr.size() > 0) && (tree != NULL)){
        if(index < 0){
            retVal = tree[0][addr];
        }
        else if(index == 0){
            retVal = getParamTree(addr.mid(1), tree);
        }
        else{
            retVal = getParamTree(addr.mid(index + 1), tree[0][addr.left(index)]);
        }
    }

    return retVal;
}

ParamTree* UserParamter::getParamTree(QString addr){
    return getParamTree(addr, userPara);
}


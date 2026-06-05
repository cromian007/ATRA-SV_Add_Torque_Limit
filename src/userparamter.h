#ifndef USERPARAMTER_H
#define USERPARAMTER_H

#include <QObject>
#include <QMap>
#include <QXmlStreamAttributes>

class ParamTree{
private:
    QString name;
    QList<QString> childrenNames;
    QList<ParamTree*> children;
    QMap<QString, QString> datas;
    ParamTree* parentPointer;

public:
    explicit ParamTree(QString treeName = "", ParamTree* parent = 0);
    explicit ParamTree(ParamTree* parent);
    ~ParamTree();
    void setParent(ParamTree* parent);
    ParamTree* getParent();
    QList<QString> getChildrenNames();
    QList<ParamTree*> getChildren();
    void setDatas(QMap<QString, QString> treeDatas);
    QMap<QString, QString> getDatas();
    ParamTree* appendChild(QString name);
    ParamTree* appendChild(ParamTree* child);
    bool deleteChild(ParamTree* child);
    void clear();
    void appendDatas(QXmlStreamAttributes attrs);
    ParamTree* operator[](QString key);
    void setName(QString treeName);
    QString getName();
};

class UserParamter : public QObject{
    Q_OBJECT
private:
    ParamTree* userPara;

private:
    QString treeToString(ParamTree* tree);
    void treeDecoder(ParamTree* tree, QXmlStreamWriter& writer);

public:
    explicit UserParamter(QObject *parent = 0);
    bool readUserParam();
    bool writeUserParam();
    ParamTree* getParamTree(QString addr, ParamTree* tree);
    ParamTree* getParamTree(QString addr);
};

#endif // USERPARAMTER_H

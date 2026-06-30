#ifndef ITEMCHOOSE_H
#define ITEMCHOOSE_H

#include <QDialog>
#include <QList>
//道具选择
class myButton;
class QLabel;

class ItemChoose : public QDialog
{
    Q_OBJECT
public:
    explicit ItemChoose(QWidget *parent = nullptr);
    ~ItemChoose();

    void setItems(int _idx1, int _idx2);

signals:
    // 选择完成，传出被选中的道具编号
    void itemPicked(int _idx);

private:
    myButton* itemBtn1 = nullptr;
    myButton* itemBtn2 = nullptr;
    QLabel*   nameLabel1 = nullptr;
    QLabel*   nameLabel2 = nullptr;
    QLabel*   descLabel1 = nullptr;
    QLabel*   descLabel2 = nullptr;
    QLabel*   tipLabel = nullptr;

    int mIdx1 = 0;
    int mIdx2 = 0;
};

#endif // ITEMCHOOSE_H

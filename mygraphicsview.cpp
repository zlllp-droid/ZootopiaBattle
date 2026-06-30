#include "mygraphicsview.h"
#include "gamewidget.h"
#include <QCoreApplication>

// 实现构造函数，和头文件声明严格对应
myGraphicsView::myGraphicsView(QWidget *parent)
    : QGraphicsView(parent)
{}

void myGraphicsView::mousePressEvent(QMouseEvent *event)
{
    if (GameWidget::widget) {
        QCoreApplication::sendEvent(GameWidget::widget, event);
    }
    QGraphicsView::mousePressEvent(event);
}

void myGraphicsView::mouseMoveEvent(QMouseEvent *event)
{
    if (GameWidget::widget) {
        QCoreApplication::sendEvent(GameWidget::widget, event);
    }
    QGraphicsView::mouseMoveEvent(event);
}

void myGraphicsView::mouseReleaseEvent(QMouseEvent *event)
{
    if (GameWidget::widget) {
        QCoreApplication::sendEvent(GameWidget::widget, event);
    }
    QGraphicsView::mouseReleaseEvent(event);
}
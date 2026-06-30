#include "gameobject.h"
//图片父类
GameObject::GameObject(QObject *parent)
    :QObject(parent)
{}

GameObject::~GameObject()
{
}


QPointF GameObject::getCenterPos()
{
    return QPointF(pos().x()+(pixmap().width()*scale()/2),pos().y()+(pixmap().height()*scale()/2));
}

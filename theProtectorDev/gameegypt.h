#ifndef GAMEEGYPT_H
#define GAMEEGYPT_H

#include <QWidget>
#include <QTimer>
#include <QKeyEvent>
#include <QDebug>

class gameEgypt : public QWidget
{
    Q_OBJECT
public:
    explicit gameEgypt(QWidget *parent = nullptr);

protected:
    void keyPressEvent(QKeyEvent *event) override;

signals:
    void goToPause();

};

#endif // GAMEEGYPT_H

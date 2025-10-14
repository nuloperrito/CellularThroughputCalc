#ifndef CALC5GWIDGET_H
#define CALC5GWIDGET_H

#include <QWidget>

class CarrierRow5G;

namespace Ui {
class Calc5gWidget;
}

class Calc5gWidget : public QWidget
{
    Q_OBJECT

public:
    explicit Calc5gWidget(QWidget *parent = nullptr);
    ~Calc5gWidget();

private slots:
    void addCarrierRow();
    void removeCarrierRow(int carrierId);
    void calculateAll();

private:
    Ui::Calc5gWidget *ui;
    QList<CarrierRow5G*> m_carrierRows;
    int m_nextCarrierId = 0;
    const int m_primaryCarrierId = 0;

    void updateCarrierRowIndices();
};

#endif // CALC5GWIDGET_H

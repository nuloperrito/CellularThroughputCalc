#ifndef CALC4GWIDGET_H
#define CALC4GWIDGET_H

#include <QWidget>
#include <QSet>

class CarrierRow4G;

namespace Ui {
class Calc4gWidget;
}

class Calc4gWidget : public QWidget
{
    Q_OBJECT

public:
    explicit Calc4gWidget(QWidget *parent = nullptr);
    ~Calc4gWidget();

private slots:
    void addCarrierRow();
    void removeCarrierRow(int carrierId);
    void toggleUplinkAggregation(int carrierId);
    void calculateAll();

private:
    Ui::Calc4gWidget *ui;
    QList<CarrierRow4G*> m_carrierRows;
    const int m_primaryCarrierId = 0;
    QSet<int> m_uplinkCarriers;

    void reindexCarriers();
};

#endif // CALC4GWIDGET_H

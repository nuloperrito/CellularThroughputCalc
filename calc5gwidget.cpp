#include "calc5gwidget.h"
#include "ui_calc5gwidget.h"
#include "carrierrow5g.h"
#include <QJsonArray>
#include <QOpenGLWidget>
#include <QScroller>

Calc5gWidget::Calc5gWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Calc5gWidget)
{
    ui->setupUi(this);

    // Fix scrolling and gesture recognition
    QScroller::grabGesture(ui->scrollArea, QScroller::TouchGesture);

    if (isOpenGLSupported()) {
        QWidget* contentWidget = ui->scrollArea->takeWidget();
        ui->scrollArea->setViewport(new QOpenGLWidget());
        ui->scrollArea->setWidget(contentWidget);
    }

    connect(ui->addCarrierButton, &QPushButton::clicked, this, &Calc5gWidget::addCarrierRow);
    addCarrierRow();
}

Calc5gWidget::~Calc5gWidget()
{
    delete ui;
}

void Calc5gWidget::addCarrierRow()
{
    bool isPrimary = (m_nextCarrierId == m_primaryCarrierId);
    CarrierRow5G *row = new CarrierRow5G(m_nextCarrierId, isPrimary, this);
    row->setCarrierIndex(m_carrierRows.count() + 1);
    ui->carriersLayout->addWidget(row);
    m_carrierRows.append(row);

    connect(row, &CarrierRow5G::removeClicked, this, &Calc5gWidget::removeCarrierRow);
    connect(row, &CarrierRow5G::dataChanged, this, &Calc5gWidget::calculateAll, Qt::QueuedConnection);
    
    m_nextCarrierId++;
    calculateAll();
}

void Calc5gWidget::removeCarrierRow(int carrierId)
{
    if (carrierId == m_primaryCarrierId) return;

    CarrierRow5G *rowToRemove = nullptr;
    for (CarrierRow5G* row : m_carrierRows) {
        if (row->id() == carrierId) {
            rowToRemove = row;
            break;
        }
    }

    if (rowToRemove) {
        m_carrierRows.removeOne(rowToRemove);
        ui->carriersLayout->removeWidget(rowToRemove);
        rowToRemove->deleteLater();
        updateCarrierRowIndices();
        calculateAll();
    }
}

void Calc5gWidget::updateCarrierRowIndices()
{
    for(int i = 0; i < m_carrierRows.size(); ++i) {
        m_carrierRows[i]->setCarrierIndex(i + 1);
    }
}

void Calc5gWidget::calculateAll()
{
    double sumDl = 0.0;
    double sumUl = 0.0;
    QString errorMsg;

    for (int i = 0; i < m_carrierRows.size(); ++i) {
        CarrierRow5G *row = m_carrierRows[i];
        Calc5GResult result = row->calculate();

        if (!result.error.isEmpty()) {
            errorMsg = result.error;
            break;
        }

        sumDl += result.downlink;

        if (row->getCarrierInfo().uplinkAggregation || i == m_primaryCarrierId) {
            sumUl += result.uplink;
        }
    }

    if (!errorMsg.isEmpty()) {
        ui->totalSpeedLabel->setText(errorMsg);
    } else {
        QString dlTxt = sumDl > 0 ? QString::number(round2(sumDl)) + "Mbps ↓" : "";
        QString ulTxt = sumUl > 0 ? QString::number(round2(sumUl)) + "Mbps ↑" : "";
        QStringList parts;
        if (!dlTxt.isEmpty()) parts << dlTxt;
        if (!ulTxt.isEmpty()) parts << ulTxt;

        QString displayText = parts.join(" & ");
        if (displayText.isEmpty()) {
            displayText = "Please select carrier options";
        }
        ui->totalSpeedLabel->setText(displayText);
    }
}

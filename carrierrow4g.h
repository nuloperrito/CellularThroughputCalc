#ifndef CARRIERROW4G_H
#define CARRIERROW4G_H

#include <QWidget>
#include <QJsonObject>
#include <QComboBox>
#include <QVariantMap>
#include "utils.h"

namespace Ui {
class CarrierRow4G;
}

class CarrierRow4G : public QWidget
{
    Q_OBJECT

public:
    explicit CarrierRow4G(int carrierId, bool isPrimary, QWidget *parent = nullptr);
    ~CarrierRow4G();

    int id() const;
    void setId(int newId);
    void updateTitle(const QString& newTitle);
    Calc4GResult calculate();
    bool isSUL() const;

signals:
    void removeClicked(int carrierId);
    void uplinkAggClicked(int carrierId);
    void dataChanged();

private slots:
    void onHeaderClicked();
    void onRemoveClicked();
    void onUplinkAggClicked();
    void onBandChanged(int index);
    void onEarfcnUpdated();
    void onWidthChanged();
    void onRbUpdated();
    void onLbandDirChanged();

private:
    Ui::CarrierRow4G *ui;
    int m_carrierId;
    bool m_isPrimary;
    bool m_isUplinkAggregated = false;

    // Helper methods
    void setupInitialState();
    void populateBands();
    void populateSelectors();
    void reset4GSelectors();
    void connectSignals();
    void setCarrierTitle(const QString& band, const Calc4GResult& result);
    void populateSelectorsForBand(const QString& band);
    void handleBandOptions(const QString& band);
    double getRbsForCarrier() const;
    void populateGenericSelector(QComboBox* comboBox, const QVariantMap& data,
                                 const QVariant& selectedValue = QVariant(),
                                 const QString& placeholderText = QString(),
                                 const QVariant& placeholderData = QVariant());

    // Calculation logic
    double calcTdd(int selModulation, int selMimo, int selTddCnf, const QString& selTddCpl, int selTddFrm, const QString& link);
    double calcFdd(int selMod, int selMimo);
};

#endif // CARRIERROW4G_H

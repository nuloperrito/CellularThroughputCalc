#ifndef CARRIERROW5G_H
#define CARRIERROW5G_H

#include <QWidget>
#include <QComboBox>
#include "utils.h"

namespace Ui {
class CarrierRow5G;
}

class CarrierRow5G : public QWidget
{
    Q_OBJECT

public:
    explicit CarrierRow5G(int carrierId, bool isPrimary, QWidget *parent = nullptr);
    ~CarrierRow5G();

    int id() const;
    void setCarrierIndex(int index); // For display "#1", "#2" etc.
    Carrier5GInfo getCarrierInfo() const;
    void updateTitle(const QString& html);
    Calc5GResult calculate();

    struct CalculationResult {
        double dl = 0.0;
        double ul = 0.0;
    };

signals:
    void removeClicked(int carrierId);
    void dataChanged();

private slots:
    void onHeaderClicked();
    void onRemoveClicked();
    void onUplinkAggClicked();
    void onFlexSymbolClicked();
    void onStateChanged();

private:
    Ui::CarrierRow5G *ui;
    int m_carrierId;
    int m_carrierIndex;
    bool m_isPrimary;
    Carrier5GInfo m_info;

    // UI Initialization and Updates
    void setupInitialState();
    void connectSignals();
    void populateBands();
    void reset5GSelectors();
    void setCarrierDefaults(const QJsonObject& bandData);
    void updateCarrierStructure(const QJsonObject& bandData);
    void updateAllInputsFromState();

    // Selectors Population
    void populateScs(const QJsonObject& bandData);
    void populateBandwidth(const QJsonObject& bandData);
    void populateGenericSelector(QComboBox* comboBox, const QVariantMap& data, const QVariant& selectedValue, const QString& unit = "", bool valueAsText = false);
    void populateAllSelectors(const QJsonObject& bandData);

    // Getters for UI state
    void updateStateFromUI();
};

#endif // CARRIERROW5G_H

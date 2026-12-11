#pragma once
#include <QWidget>
#include <vector>
#include "Discipline.h"

class PopularityChartWidget : public QWidget {
    Q_OBJECT
public:
    explicit PopularityChartWidget(QWidget* parent = nullptr);
    void setData(const std::vector<Discipline>& data);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    std::vector<Discipline> data_;
};

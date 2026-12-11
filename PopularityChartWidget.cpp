#include "PopularityChartWidget.h"
#include "FacultySystem.h"
#include <QPainter>
#include <algorithm>

PopularityChartWidget::PopularityChartWidget(QWidget* parent) : QWidget(parent) {
    setMinimumHeight(240);
}

void PopularityChartWidget::setData(const std::vector<Discipline>& data) {
    data_ = data;
    update();
}

void PopularityChartWidget::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), Qt::white);

    if (data_.empty()) return;

    int maxVal = FacultySystem::LIMIT + 5;
    for (const auto& d : data_) {
        maxVal = std::max(maxVal, d.count + 2);
    }

    int leftMargin = 45;
    int rightMargin = 20;
    int topMargin = 30;
    int bottomMargin = 45;

    int chartW = width() - leftMargin - rightMargin;
    int chartH = height() - topMargin - bottomMargin;
    if (chartW <= 0 || chartH <= 0) return;

    // Оси координат
    painter.setPen(QPen(Qt::darkGray, 1));
    painter.drawLine(leftMargin, topMargin, leftMargin, topMargin + chartH);
    painter.drawLine(leftMargin, topMargin + chartH, leftMargin + chartW, topMargin + chartH);

    // Линия лимита (15 человек)
    int limitY = topMargin + chartH - (FacultySystem::LIMIT * chartH / maxVal);
    painter.setPen(QPen(Qt::red, 1, Qt::DashLine));
    painter.drawLine(leftMargin, limitY, leftMargin + chartW, limitY);
    painter.drawText(leftMargin + 5, limitY - 4, QString("Лимит (%1 чел.)").arg(FacultySystem::LIMIT));

    int count = static_cast<int>(data_.size());
    int slotW = chartW / count;
    int barW = std::min(60, slotW - 24);

    for (int i = 0; i < count; ++i) {
        int val = data_[i].count;
        int barH = (val * chartH) / maxVal;
        int x = leftMargin + i * slotW + (slotW - barW) / 2;
        int y = topMargin + chartH - barH;

        QColor barColor = (val > FacultySystem::LIMIT) ? QColor(230, 126, 34) : QColor(52, 152, 219);
        painter.fillRect(x, y, barW, barH, barColor);
        painter.setPen(Qt::black);
        painter.drawRect(x, y, barW, barH);

        // Число записавшихся над столбцом
        painter.drawText(QRect(x - 10, y - 20, barW + 20, 18), Qt::AlignCenter, QString::number(val));

        // Название дисциплины под осью
        QString name = QString::fromStdString(data_[i].name);
        painter.drawText(QRect(leftMargin + i * slotW + 2, topMargin + chartH + 5, slotW - 4, 35),
                         Qt::AlignHCenter | Qt::TextWordWrap, name);
    }
}

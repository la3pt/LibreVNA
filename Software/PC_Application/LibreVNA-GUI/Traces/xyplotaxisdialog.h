#ifndef XYPLOTAXISDIALOG_H
#define XYPLOTAXISDIALOG_H

#include "tracexyplot.h"

#include <QDialog>
#include <QCheckBox>
#include <vector>
#include <utility>

namespace Ui {
class XYplotAxisDialog;
}

class XYplotAxisDialog : public QDialog
{
    Q_OBJECT

public:
    explicit XYplotAxisDialog(TraceXYPlot *plot);
    ~XYplotAxisDialog();

private slots:
    void on_buttonBox_accepted();
    void XAxisTypeChanged(int XAxisIndex);

private:
    std::set<YAxis::Type> supportedYAxis(XAxis::Type type);
    bool isSupported(XAxis::Type type);
    Ui::XYplotAxisDialog *ui;
    TraceXYPlot *plot;
    void removeLine(int index);
    // trace selection per Y axis (shown above the axis type selection)
    void createTraceSelection(int axis);
    void updateTraceSelection(int axis);
    void applyTraceSelection();
    std::vector<std::pair<Trace*, QCheckBox*>> traceBoxes[2];
};

#endif // XYPLOTAXISDIALOG_H

#ifndef GRAPHCURSOR_H
#define GRAPHCURSOR_H

#include "qcustomplot.h"
#include <QPointer>

// Plot owns its items. Guarded pointers become null if QCustomPlot deletes them.
namespace GraphCursor {
inline void ensure(QCustomPlot *plot, QPointer<QCPItemText> &text,
                   QPointer<QCPItemTracer> &tracer, const QFont &font)
{
    if (!text) {
        text = new QCPItemText(plot);
        text->position->setType(QCPItemPosition::ptAxisRectRatio);
        text->position->setCoords(QPointF(0.16, 0.03));
        text->setText(QStringLiteral("X: 0  Y: 0"));
        text->setFont(font);
    }
    if (!tracer) {
        tracer = new QCPItemTracer(plot);
        tracer->setInterpolating(true);
        tracer->setVisible(false);
        tracer->setStyle(QCPItemTracer::tsCircle);
        tracer->setSize(20);
    }
}

inline void updateText(const QPointer<QCPItemText> &text, double x, double y)
{
    if (text)
        text->setText(QStringLiteral("X: ") + QString::number(x, 'f', 3) +
                      QStringLiteral(" Y: ") + QString::number(y, 'f', 3));
}

inline void reset(const QPointer<QCPItemText> &text,
                  const QPointer<QCPItemTracer> &tracer)
{
    if (tracer) {
        tracer->setGraph(nullptr);
        tracer->setVisible(false);
    }
    if (text) text->setText(QStringLiteral("X: 0  Y: 0"));
}

inline void clear(QCustomPlot *plot, const QPointer<QCPItemText> &text,
                  const QPointer<QCPItemTracer> &tracer)
{
    reset(text, tracer);
    plot->clearGraphs();
    for (int i = plot->itemCount() - 1; i >= 0; --i) {
        QCPAbstractItem *item = plot->item(i);
        if (item != text.data() && item != tracer.data()) plot->removeItem(item);
    }
}
}
#endif

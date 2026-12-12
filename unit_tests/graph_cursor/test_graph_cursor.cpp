#include <QtTest>
#include "graphcursor.h"

class TestGraphCursor : public QObject
{
    Q_OBJECT
private slots:
    void clearAndRecreate()
    {
        QCustomPlot plot;
        QPointer<QCPItemText> text;
        QPointer<QCPItemTracer> tracer;
        GraphCursor::ensure(&plot, text, tracer, plot.font());
        QPointer<QCPItemText> originalText = text;
        QPointer<QCPItemTracer> originalTracer = tracer;
        QVector<double> x(40000), y(40000);
        for (int i = 0; i < x.size(); ++i) { x[i] = i; y[i] = i % 31; }
        for (int i = 0; i < 10; ++i) {
            QCPGraph *graph = plot.addGraph();
            graph->setData(x, y, true);
            tracer->setGraph(graph);
            tracer->setVisible(true);
            GraphCursor::updateText(text, 1.25, 14.5);
            QCOMPARE(text->text(), QStringLiteral("X: 1.250 Y: 14.500"));
            new QCPItemText(&plot); // e.g. a graph annotation
            GraphCursor::clear(&plot, text, tracer);
            QCOMPARE(plot.graphCount(), 0);
            QCOMPARE(plot.itemCount(), 2);
            QCOMPARE(text.data(), originalText.data());
            QCOMPARE(tracer.data(), originalTracer.data());
            QVERIFY(!tracer->graph());
            QVERIFY(!tracer->visible());
        }
        // Unexpected deletion of all plot items must also be recoverable.
        plot.clearItems();
        QVERIFY(text.isNull());
        QVERIFY(tracer.isNull());
        GraphCursor::updateText(text, 1, 2); // guarded no-op
        GraphCursor::ensure(&plot, text, tracer, plot.font());
        QVERIFY(text && tracer);
        QCOMPARE(plot.itemCount(), 2);
        GraphCursor::updateText(text, 2.5, 13.0);
        QCOMPARE(text->text(), QStringLiteral("X: 2.500 Y: 13.000"));
    }
};
QTEST_MAIN(TestGraphCursor)
#include "test_graph_cursor.moc"

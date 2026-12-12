#include <QtTest/QtTest>
#include <QSettings>
#include <QTemporaryDir>
#include <utility>
#include "canframemodel.h"

class TestLargeLogMemory : public QObject
{
    Q_OBJECT
private slots:
    void importAndFilter();
};

void TestLargeLogMemory::importAndFilter()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, dir.path());
    QCoreApplication::setOrganizationName("SavvyCAN_YFA_Test");
    QCoreApplication::setApplicationName("LargeLogMemory");
    QSettings().setValue("Main/MaximumFrames", 100000);
    CommFrameModel model;
    model.clearFrames();
    QVector<CommFrame> input;
    const int count = 40000;
    input.reserve(count);
    for (int i = 0; i < count; ++i)
    {
        CommFrame frame;
        frame.setFrameId(i % 2 ? 0x662 : 0x7E8);
        frame.setBus(0);
        frame.setReceived(true);
        frame.setFrameType(CommFrame::CANDataFrame);
        QByteArray data(i % 2 ? 62 : 256, char(0xA5));
        data[0] = char(0x61);
        data[1] = char(i % 2 ? 0x08 : 0x00);
        frame.setPayload(data);
        input.append(frame);
    }
    const CommFrame *original = input.constData();
    model.insertFrames(std::move(input));
    QCOMPARE(model.totalFrameCount(), count);
    QCOMPARE(model.rowCount(), count);
    // Moving the decoded array must retain the backing allocation.
    QVERIFY(model.getListReference()->constData() == original);
    QCOMPARE(model.getListReference()->at(0).payload().size(), qsizetype(256));
    QCOMPARE(model.getFrameCountForId(0x662), count / 2);
    QSignalSpy resets(&model, &QAbstractItemModel::modelReset);
    model.setSearchFilter("");
    QCOMPARE(resets.count(), 0);
    model.setSearchFilter("0x7E8");
    QCOMPARE(model.rowCount(), count / 2);
    const auto n = resets.count();
    model.setSearchFilter("7e8");
    QCOMPARE(resets.count(), n);
    model.setSearchFilter("61 08");
    QCOMPARE(model.rowCount(), count / 2);
    model.setSearchFilter("");
    QCOMPARE(model.rowCount(), count);
    model.setLengthFilterState(256, false);
    QCOMPARE(model.rowCount(), count / 2);
    model.setLengthFilterState(256, true);
    QCOMPARE(model.rowCount(), count);
    model.setFilterState(0x662, false);
    QCOMPARE(model.rowCount(), count / 2);
    model.setFilterState(0x662, true);
    model.setDirFilterState(1, false);
    QCOMPARE(model.rowCount(), 0);
    model.setDirFilterState(1, true);
    model.setBusFilterState(0, false);
    QCOMPARE(model.rowCount(), 0);
    model.setBusFilterState(0, true);
    QCOMPARE(model.rowCount(), count);
    model.setChangingOnly(true);
    QCOMPARE(model.rowCount(), 2);
    model.setChangingOnly(false);
    QCOMPARE(model.rowCount(), count);
    model.setSearchFilter("7e8");
    model.clearFrames();
    QVector<CommFrame> second;
    CommFrame frame;
    frame.setFrameId(0x662);
    frame.setBus(0);
    frame.setReceived(true);
    frame.setFrameType(CommFrame::CANDataFrame);
    frame.setPayload(QByteArray(62, char(0xA5)));
    second.append(frame);
    model.insertFrames(std::move(second));
    QCOMPARE(model.totalFrameCount(), 1);
    QCOMPARE(model.rowCount(), 0);
    model.setSearchFilter("");
    QCOMPARE(model.rowCount(), 1);
}

QTEST_MAIN(TestLargeLogMemory)
#include "test_large_log_memory.moc"

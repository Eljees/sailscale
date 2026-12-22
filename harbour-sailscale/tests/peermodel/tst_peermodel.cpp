#include <QtTest>
#include "peermodel.h"

class PeerModelTest : public QObject
{
    Q_OBJECT

private slots:
    void identicalPollKeepsRows()
    {
        PeerModel model;
        QVariantMap peer;
        peer["name"] = "Laptop";
        peer["online"] = true;
        const QVariantList peers = {peer};

        model.setPeers(peers);
        QPersistentModelIndex index(model.index(0, 0));
        QSignalSpy resets(&model, SIGNAL(modelReset()));
        QSignalSpy counts(&model, SIGNAL(countChanged()));

        model.setPeers(peers);
        QCOMPARE(resets.count(), 0);
        QCOMPARE(counts.count(), 0);
        QVERIFY(index.isValid());
        QCOMPARE(index.data(PeerModel::NameRole).toString(), QString("Laptop"));
    }

    void changedPollUpdatesRows()
    {
        PeerModel model;
        QVariantMap peer;
        peer["name"] = "Laptop";
        model.setPeers({peer});

        peer["online"] = true;
        model.setPeers({peer});
        QVERIFY(model.index(0, 0).data(PeerModel::OnlineRole).toBool());

        peer["name"] = "Desktop";
        model.setPeers({peer});
        QCOMPARE(model.index(0, 0).data(PeerModel::NameRole).toString(), QString("Desktop"));

        peer["ips"] = QStringList() << "192.0.2.1";
        model.setPeers({peer});
        QCOMPARE(model.index(0, 0).data(PeerModel::IPsRole).toStringList(), peer["ips"].toStringList());

        peer["exitNodeOption"] = true;
        model.setPeers({peer});
        QVERIFY(model.index(0, 0).data(PeerModel::IsExitNodeRole).toBool());

        QVariantMap other;
        other["name"] = "Laptop";
        model.setPeers({peer, other});
        QCOMPARE(model.count(), 2);
        model.setPeers({other, peer});
        QCOMPARE(model.index(0, 0).data(PeerModel::NameRole).toString(), QString("Laptop"));

        model.setPeers({});
        QCOMPARE(model.count(), 0);
    }
};

QTEST_GUILESS_MAIN(PeerModelTest)
#include "tst_peermodel.moc"

#include "insula_catalog.hpp"

#include <QTest>

class InsulaCatalogTests final : public QObject {
    Q_OBJECT

private slots:
    void parsesSearchRowsAndNextPage();
    void parsesHomepageSections();
};

void InsulaCatalogTests::parsesSearchRowsAndNextPage()
{
    const QString html = QStringLiteral(R"(
<div id="results">
  <div class="row header"><span class="name">Name</span></div>
  <div class="row">
    <span class="name"><a data-hash="3ea6371a4ec7ad6a01cd5caf789497f01e35a423">Dune Part Two</a></span>
    <span class="category">movie</span>
    <span class="size">18.3 GB</span>
    <span class="age">19 hours ago</span>
    <span class="health">0/2</span>
    <span class="magnet"><a data-magnet="magnet:?xt=urn:btih:3ea6371a4ec7ad6a01cd5caf789497f01e35a423&amp;dn=Dune"></a></span>
    <span class="torrent"><a href="/torrent/3ea6371a4ec7ad6a01cd5caf789497f01e35a423.torrent"></a></span>
  </div>
</div>
<a class="page-btn" href="?q=dune&amp;page=2" rel="next">Next</a>
)");
    i2p::InsulaQuery query;
    query.search = QStringLiteral("dune");
    query.page = 1;
    const i2p::PostmanPage page = i2p::parseInsulaPage(html, query);
    QCOMPARE(page.rows.size(), 1);
    QCOMPARE(page.rows.first().name, QStringLiteral("Dune Part Two"));
    QCOMPARE(page.rows.first().category, QStringLiteral("movie"));
    QCOMPARE(page.rows.first().sizeText, QStringLiteral("18.3 GB"));
    QCOMPARE(page.rows.first().seeders, 0);
    QCOMPARE(page.rows.first().leechers, 2);
    QCOMPARE(page.rows.first().magnet,
             QStringLiteral("magnet:?xt=urn:btih:3ea6371a4ec7ad6a01cd5caf789497f01e35a423&dn=Dune"));
    QCOMPARE(page.rows.first().torrentUrl,
             QStringLiteral("http://insulaocculta.i2p/torrent/3ea6371a4ec7ad6a01cd5caf789497f01e35a423.torrent"));
    QCOMPARE(page.rows.first().pageUrl,
             QStringLiteral("http://insulaocculta.i2p/files/3ea6371a4ec7ad6a01cd5caf789497f01e35a423"));
    QCOMPARE(page.pageNumber, 1);
    QCOMPARE(page.nextStart, 2);
    QCOMPARE(page.prevStart, -1);
}

void InsulaCatalogTests::parsesHomepageSections()
{
    const QString html = QStringLiteral(R"(
<section class="panel announce"><h2>Announcement</h2></section>
<section class="panel">
  <a href="/?cat=movie&theme=">Movies</a>
  <div class="row compact">
    <span class="name"><a data-hash="aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa">One Piece</a></span>
    <span class="size">1.4 GB</span>
    <span class="age">46 min ago</span>
    <span class="health">1/0</span>
    <span class="magnet"><a href="magnet:?xt=urn:btih:aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"></a></span>
  </div>
</section>
)");
    const i2p::PostmanPage page = i2p::parseInsulaPage(html, {});
    QCOMPARE(page.rows.size(), 1);
    QCOMPARE(page.rows.first().name, QStringLiteral("One Piece"));
    QCOMPARE(page.rows.first().category, QStringLiteral("movie"));
    QCOMPARE(page.rows.first().seeders, 1);
    QCOMPARE(page.nextStart, -1);
    QCOMPARE(page.pageNumber, 1);
}

int runInsulaCatalogTests(int argc, char *argv[])
{
    InsulaCatalogTests tests;
    return QTest::qExec(&tests, argc, argv);
}

#include "test_insula_catalog.moc"

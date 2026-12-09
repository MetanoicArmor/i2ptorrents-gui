#include "insula_catalog.hpp"

#include "i18n.hpp"

#include <algorithm>

#include <QEventLoop>
#include <QNetworkAccessManager>
#include <QNetworkProxy>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QRegularExpression>
#include <QThread>
#include <QTimer>
#include <QUrlQuery>

namespace i2p {

namespace {

constexpr int INSULA_TIMEOUT_MS = 60000;

QString decodeHtml(QString text)
{
    text.replace(QStringLiteral("&amp;"), QStringLiteral("&"));
    text.replace(QStringLiteral("&lt;"), QStringLiteral("<"));
    text.replace(QStringLiteral("&gt;"), QStringLiteral(">"));
    text.replace(QStringLiteral("&quot;"), QStringLiteral("\""));
    text.replace(QStringLiteral("&#39;"), QStringLiteral("'"));
    text.replace(QStringLiteral("&apos;"), QStringLiteral("'"));
    text.replace(QStringLiteral("&nbsp;"), QStringLiteral(" "));
    text.replace(QStringLiteral("&middot;"), QStringLiteral("·"));
    const QRegularExpression numeric(QStringLiteral("&#(x[0-9A-Fa-f]+|[0-9]+);"));
    for (int guard = 0; guard < 32; ++guard) {
        const QRegularExpressionMatch match = numeric.match(text);
        if (!match.hasMatch()) {
            break;
        }
        const QString raw = match.captured(1);
        bool ok = false;
        const uint code = raw.startsWith(QLatin1Char('x'), Qt::CaseInsensitive) ? raw.mid(1).toUInt(&ok, 16)
                                                                                 : raw.toUInt(&ok, 10);
        text.replace(match.capturedStart(), match.capturedLength(), ok ? QString(QChar(code)) : QString());
    }
    return text;
}

QString plainText(QString html)
{
    html.remove(QRegularExpression(QStringLiteral("<[^>]*>")));
    return decodeHtml(html).simplified();
}

QString spanInner(const QString &row, const QString &className)
{
    const QRegularExpression re(
        QStringLiteral("<span\\b[^>]*\\bclass\\s*=\\s*\"[^\"]*\\b%1\\b[^\"]*\"[^>]*>(.*?)</span>")
            .arg(QRegularExpression::escape(className)),
        QRegularExpression::CaseInsensitiveOption | QRegularExpression::DotMatchesEverythingOption);
    const QRegularExpressionMatch match = re.match(row);
    return match.hasMatch() ? match.captured(1) : QString();
}

QString firstAttr(const QString &html, const QString &pattern)
{
    const QRegularExpression re(pattern, QRegularExpression::CaseInsensitiveOption);
    const QRegularExpressionMatch match = re.match(html);
    if (!match.hasMatch()) {
        return {};
    }
    return decodeHtml(match.captured(match.lastCapturedIndex()));
}

QString origin()
{
    return QString::fromLatin1(INSULA_ORIGIN);
}

QUrl catalogUrl(const InsulaQuery &query)
{
    QUrl url(origin());
    QUrlQuery params;
    if (!query.search.trimmed().isEmpty()) {
        params.addQueryItem(QStringLiteral("q"), query.search.trimmed());
    } else if (!query.category.trimmed().isEmpty()) {
        params.addQueryItem(QStringLiteral("cat"), query.category.trimmed());
    }
    if (query.page > 1 && !params.isEmpty()) {
        params.addQueryItem(QStringLiteral("page"), QString::number(query.page));
    }
    if (!params.isEmpty()) {
        url.setQuery(params);
    }
    return url;
}

struct ProxyEndpoint {
    QNetworkProxy::ProxyType type = QNetworkProxy::HttpProxy;
    int port = POSTMAN_PROXY_PORT;
};

ProxyEndpoint proxyEndpoint(const PostmanProxy &proxy)
{
    ProxyEndpoint endpoint;
    endpoint.type = proxy.socks ? QNetworkProxy::Socks5Proxy : QNetworkProxy::HttpProxy;
    endpoint.port = proxy.port >= 1 && proxy.port <= 65535 ? proxy.port : POSTMAN_PROXY_PORT;
    return endpoint;
}

QString proxyKind(const ProxyEndpoint &proxy)
{
    return proxy.type == QNetworkProxy::Socks5Proxy ? QStringLiteral("SOCKS5") : QStringLiteral("HTTP");
}

QString proxyFailure(const ProxyEndpoint &proxy, const QString &reason)
{
    return trArgs(QStringLiteral("insula_proxy_error"),
                  {{QStringLiteral("kind"), proxyKind(proxy)},
                   {QStringLiteral("port"), QString::number(proxy.port)},
                   {QStringLiteral("error"), reason}});
}

bool looksThrottled(const QNetworkReply *reply, const QByteArray &body)
{
    const QString phrase = reply->attribute(QNetworkRequest::HttpReasonPhraseAttribute).toString();
    const QString blob = phrase + QLatin1Char('\n') + QString::fromUtf8(body.left(512)) + QLatin1Char('\n') +
                         reply->errorString();
    return blob.contains(QLatin1String("throttl"), Qt::CaseInsensitive);
}

struct HttpBody {
    QByteArray bytes;
    bool ok = false;
    bool throttled = false;
};

HttpBody exchange(QNetworkAccessManager &manager,
                  const QUrl &url,
                  const ProxyEndpoint &proxy,
                  QString *error)
{
    QNetworkRequest request{url};
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);
    request.setTransferTimeout(INSULA_TIMEOUT_MS);
    request.setRawHeader("User-Agent", "i2ptorrents-gui");
    request.setRawHeader("Accept", "text/html,application/x-bittorrent,*/*");
    request.setRawHeader("Connection", "close");

    QNetworkReply *reply = manager.get(request);
    QTimer timer;
    timer.setSingleShot(true);
    timer.setInterval(INSULA_TIMEOUT_MS);
    QEventLoop loop;
    QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    QObject::connect(&timer, &QTimer::timeout, &loop, &QEventLoop::quit);
    timer.start();
    loop.exec();

    HttpBody result;
    if (!reply->isFinished()) {
        reply->abort();
        if (error) {
            *error = proxyFailure(proxy, trKey(QStringLiteral("postman_timeout")));
        }
        reply->deleteLater();
        return result;
    }
    result.bytes = reply->readAll();
    if (reply->error() != QNetworkReply::NoError) {
        result.throttled = looksThrottled(reply, result.bytes);
        if (error) {
            *error = result.throttled ? trArgs(QStringLiteral("insula_throttled"),
                                               {{QStringLiteral("kind"), proxyKind(proxy)},
                                                {QStringLiteral("port"), QString::number(proxy.port)}})
                                      : proxyFailure(proxy,
                                                     reply->errorString().trimmed().isEmpty()
                                                         ? trKey(QStringLiteral("postman_timeout"))
                                                         : reply->errorString().trimmed());
        }
        reply->deleteLater();
        return result;
    }
    result.ok = true;
    reply->deleteLater();
    return result;
}

HttpBody request(QNetworkAccessManager &manager, const QUrl &url, const ProxyEndpoint &proxy, QString *error)
{
    HttpBody result = exchange(manager, url, proxy, error);
    if (result.ok || !result.throttled) {
        return result;
    }
    QThread::msleep(2000);
    if (error) {
        error->clear();
    }
    return exchange(manager, url, proxy, error);
}

PostmanTorrent parseRow(const QString &row, const QString &fallbackCategory)
{
    PostmanTorrent item;
    item.name = plainText(spanInner(row, QStringLiteral("name")));
    if (item.name.isEmpty()) {
        return {};
    }
    item.category = plainText(spanInner(row, QStringLiteral("category")));
    if (item.category.isEmpty()) {
        item.category = fallbackCategory;
    }
    item.sizeText = plainText(spanInner(row, QStringLiteral("size")));
    item.added = plainText(spanInner(row, QStringLiteral("age")));
    const QString health = plainText(spanInner(row, QStringLiteral("health")));
    const QRegularExpression swarm(QStringLiteral("(\\d+)\\s*/\\s*(\\d+)"));
    const QRegularExpressionMatch swarmMatch = swarm.match(health);
    if (swarmMatch.hasMatch()) {
        item.seeders = swarmMatch.captured(1).toInt();
        item.leechers = swarmMatch.captured(2).toInt();
    }
    item.magnet = firstAttr(row, QStringLiteral("data-magnet\\s*=\\s*\"(magnet:[^\"]+)\""));
    if (item.magnet.isEmpty()) {
        item.magnet = firstAttr(row, QStringLiteral("href\\s*=\\s*\"(magnet:[^\"]+)\""));
    }
    const QString hash = firstAttr(row, QStringLiteral("data-hash\\s*=\\s*\"([0-9a-fA-F]{40})\""));
    const QString torrentPath =
        firstAttr(row, QStringLiteral("href\\s*=\\s*\"(/torrent/[0-9a-fA-F]{40}\\.torrent)\""));
    if (!hash.isEmpty()) {
        item.pageUrl = origin() + QStringLiteral("files/") + hash;
    }
    if (!torrentPath.isEmpty()) {
        item.torrentUrl = origin() + torrentPath.mid(1);
    }
    return item;
}

QVector<PostmanTorrent> parseRows(const QString &html, const QString &fallbackCategory)
{
    QVector<PostmanTorrent> rows;
    const QRegularExpression rowRe(QStringLiteral("<div class=\"row(?: compact)?\">(.*?)</div>"),
                                   QRegularExpression::CaseInsensitiveOption |
                                       QRegularExpression::DotMatchesEverythingOption);
    auto matches = rowRe.globalMatch(html);
    while (matches.hasNext()) {
        const PostmanTorrent item = parseRow(matches.next().captured(1), fallbackCategory);
        if (!item.name.isEmpty()) {
            rows.append(item);
        }
    }
    return rows;
}

} // namespace

const QVector<InsulaCategory> &insulaCategories()
{
    static const QVector<InsulaCategory> rows = {
        {"", "insula_all"},
        {"movie", "insula_cat_movie"},
        {"tv", "insula_cat_tv"},
        {"game", "insula_cat_game"},
        {"software", "insula_cat_software"},
        {"music", "insula_cat_music"},
        {"book", "insula_cat_book"},
        {"xxx", "insula_cat_xxx"},
        {"other", "insula_cat_other"},
    };
    return rows;
}

PostmanPage parseInsulaPage(const QString &html, const InsulaQuery &query)
{
    PostmanPage page;
    page.pageNumber = std::max(query.page, 1);
    const bool listing = !query.search.trimmed().isEmpty() || !query.category.trimmed().isEmpty();
    if (!listing) {
        const QRegularExpression sectionRe(QStringLiteral("<section\\b[^>]*>(.*?)</section>"),
                                            QRegularExpression::CaseInsensitiveOption |
                                                QRegularExpression::DotMatchesEverythingOption);
        const QRegularExpression catRe(QStringLiteral("[?&]cat=([a-z0-9]+)"));
        auto sections = sectionRe.globalMatch(html);
        while (sections.hasNext()) {
            const QString section = sections.next().captured(1);
            const QString category = catRe.match(section).captured(1);
            page.rows += parseRows(section, category);
        }
    } else {
        page.rows = parseRows(html, query.category.trimmed());
        if (html.contains(QStringLiteral("rel=\"next\""))) {
            page.nextStart = page.pageNumber + 1;
        }
        if (page.pageNumber > 1) {
            page.prevStart = page.pageNumber - 1;
        }
    }
    return page;
}

PostmanPage InsulaCatalog::fetch(const InsulaQuery &query, const PostmanProxy &proxy, QString *error)
{
    if (error) {
        error->clear();
    }
    const ProxyEndpoint endpoint = proxyEndpoint(proxy);
    QNetworkAccessManager manager;
    manager.setProxy(QNetworkProxy(endpoint.type, QString::fromLatin1(POSTMAN_PROXY_HOST), endpoint.port));
    const HttpBody body = request(manager, catalogUrl(query), endpoint, error);
    if (!body.ok) {
        return {};
    }
    if (error) {
        error->clear();
    }
    return parseInsulaPage(QString::fromUtf8(body.bytes), query);
}

QByteArray InsulaCatalog::downloadTorrent(const QString &url, const PostmanProxy &proxy, QString *error)
{
    if (error) {
        error->clear();
    }
    const QUrl target(url);
    if (!target.isValid() || target.host().compare(QStringLiteral("insulaocculta.i2p"), Qt::CaseInsensitive) != 0) {
        if (error) {
            *error = trKey(QStringLiteral("insula_download_failed"));
        }
        return {};
    }
    const ProxyEndpoint endpoint = proxyEndpoint(proxy);
    QNetworkAccessManager manager;
    manager.setProxy(QNetworkProxy(endpoint.type, QString::fromLatin1(POSTMAN_PROXY_HOST), endpoint.port));
    const HttpBody body = request(manager, target, endpoint, error);
    const bool torrent = body.ok && !body.bytes.isEmpty() && body.bytes.at(0) == 'd';
    if (!torrent) {
        if (error && error->isEmpty()) {
            *error = trKey(QStringLiteral("insula_download_failed"));
        }
        return {};
    }
    if (error) {
        error->clear();
    }
    return body.bytes;
}

} // namespace i2p

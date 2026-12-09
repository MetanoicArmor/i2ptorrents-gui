#pragma once

#include "postman_catalog.hpp"

#include <QString>
#include <QVector>

namespace i2p {

inline constexpr char INSULA_ORIGIN[] = "http://insulaocculta.i2p/";

struct InsulaQuery {
    QString search;
    QString category;
    int page = 1;
};

struct InsulaCategory {
    const char *slug = nullptr;
    const char *labelKey = nullptr;
};

const QVector<InsulaCategory> &insulaCategories();
PostmanPage parseInsulaPage(const QString &html, const InsulaQuery &query);

class InsulaCatalog {
public:
    PostmanPage fetch(const InsulaQuery &query, const PostmanProxy &proxy, QString *error = nullptr);
    QByteArray downloadTorrent(const QString &url, const PostmanProxy &proxy, QString *error = nullptr);
};

} // namespace i2p

#pragma once

#include <QAbstractListModel>
#include <QStringList>

class SearchListModel : public QAbstractListModel
{
    Q_OBJECT

public:
    enum SearchRoles { TitleRole = Qt::UserRole + 1 };

    explicit SearchListModel(QObject *parent = nullptr);

    // Required overrides for QAbstractListModel
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    // Modify data from network callbacks or QML
    Q_INVOKABLE void addSearch(const QString &title);
    Q_INVOKABLE void removeSearch(int index);
    void setSearches(const QStringList &searches);

private:
    QStringList m_searches;
};

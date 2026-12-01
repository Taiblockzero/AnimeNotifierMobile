#include "searchListModel.h"

SearchListModel::SearchListModel(QObject *parent)
    : QAbstractListModel(parent)
{
    // Mock initial data for testing the UI layout
    m_searches << "Black Clover" << "MarriageToxin" << "Chainsaw Man";
}

int SearchListModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return m_searches.count();
}

QVariant SearchListModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_searches.count())
        return QVariant();

    if (role == TitleRole) {
        return m_searches.at(index.row());
    }

    return QVariant();
}

QHash<int, QByteArray> SearchListModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[TitleRole] = "title"; // Exposes 'title' property inside QML delegates
    return roles;
}

void SearchListModel::addSearch(const QString &title)
{
    if (title.trimmed().isEmpty())
        return;

    beginInsertRows(QModelIndex(), m_searches.count(), m_searches.count());
    m_searches.append(title.trimmed());
    endInsertRows();
}

void SearchListModel::removeSearch(int index)
{
    if (index < 0 || index >= m_searches.count())
        return;

    beginRemoveRows(QModelIndex(), index, index);
    m_searches.removeAt(index);
    endRemoveRows();
}

void SearchListModel::setSearches(const QStringList &searches)
{
    beginResetModel();
    m_searches = searches;
    endResetModel();
}

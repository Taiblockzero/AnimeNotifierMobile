#include "searchListModel.h"

SearchListModel::SearchListModel(QObject *parent)
    : QAbstractListModel(parent)
{
    // Mock initial data for testing the UI layout
    searches_ << "Black Clover" << "MarriageToxin" << "Chainsaw Man";
}

int SearchListModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return searches_.count();
}

QVariant SearchListModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= searches_.count())
        return QVariant();

    if (role == TitleRole) {
        return searches_.at(index.row());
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

    beginInsertRows(QModelIndex(), searches_.count(), searches_.count());
    searches_.append(title.trimmed());
    endInsertRows();
}

void SearchListModel::removeSearch(int index)
{
    if (index < 0 || index >= searches_.count())
        return;

    beginRemoveRows(QModelIndex(), index, index);
    searches_.removeAt(index);
    endRemoveRows();
}

void SearchListModel::setSearches(const QStringList &searches)
{
    beginResetModel();
    searches_ = searches;
    endResetModel();
}
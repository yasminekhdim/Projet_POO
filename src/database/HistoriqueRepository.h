
#ifndef HISTORIQUEREPOSITORY_H
#define HISTORIQUEREPOSITORY_H

#include <QSqlDatabase>
#include <vector>
#include <string>

#include "../core/IHistorique.h"

class HistoriqueRepository : public IHistorique
{
private:
    QSqlDatabase db;

public:
    explicit HistoriqueRepository(QSqlDatabase database);

    std::vector<std::string> chargerHistorique(
        int idEquipement
    ) override;
};

#endif

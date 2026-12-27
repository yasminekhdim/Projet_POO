
#ifndef FENETREJOURNALACCES_H
#define FENETREJOURNALACCES_H

#include <QWidget>

class QTableWidget;
class JournalAccesRepository;

class FenetreJournalAcces : public QWidget
{
    Q_OBJECT

private:
    JournalAccesRepository &repository;
    QTableWidget *tableau;

    void chargerJournaux();

public:
    explicit FenetreJournalAcces(
        JournalAccesRepository &repository,
        QWidget *parent = nullptr);
};

#endif

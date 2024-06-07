#ifndef SERIE_H
#define SERIE_H

#include <string>
#include <vector>
#include "season.h"

// Classe Serie représente une série TV avec ses saisons et métadonnées
class Serie {
private:
    int id; // Identifiant unique de la série
    std::string name; // Nom de la série
    std::string url; // URL du répertoire contenant les fichiers de la série
    std::vector<Season*> seasons; // Liste des saisons de la série
    std::string coverImageUrl; // URL de l'image de couverture de la série
    int numberSeasons; // Nombre de saisons dans la série

public:
    // Constructeur de la classe Serie
    Serie(int id, std::string name, std::string url, std::string coverImageUrl);

    // Destructeur de la classe Serie
    ~Serie();

    // Méthode pour obtenir l'identifiant de la série
    int getId() const;

    // Méthode pour obtenir le nom de la série
    std::string getName() const;

    // Méthode pour obtenir l'URL de la série
    std::string getUrl() const;

    // Méthode pour obtenir la liste des saisons de la série
    const std::vector<Season*>& getSeasons() const;

    // Méthode pour obtenir le nombre de saisons de la série
    int getNumberSeasons() const;

    // Méthode pour obtenir l'URL de l'image de couverture
    std::string getCoverImageUrl() const;

    // Méthode pour charger les saisons de la série
    void loadSeasons();
};

#endif // SERIE_H

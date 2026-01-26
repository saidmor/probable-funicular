#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

struct Voiture
{
    std::string marque;
    std::string ville;
    int prix;
    std::string annee;
    std::string telephone;
    std::string email;
    bool estPremium;

};    

    void sauvegarderDonnees(const std::vector<Voiture> &stock)
    {
        std::ofstream fichier("annonces.txt");
        if (fichier)
        {
            for (const auto &v : stock)
            {
                fichier << v.marque << "|" << v.ville << "|" << v.prix << "|" << v.annee << "|" << v.estPremium << "\n";
            }
            fichier.close();
        }
    }
    void genererSiteWeb(std::vector<Voiture> stock)
    {
        std::stable_sort(stock.begin(), stock.end(), [](const Voiture &a, const Voiture &b)
                         {
            if (a.estPremium != b.estPremium) {
                return a.estPremium > b.estPremium;
            }
            return false; });
        std::ofstream site("indrx.html");
        site << "<!DOCTYPE html><html> lang='fr'><head><meta chaeset='UTF-8'>";
        site << "<style>";
        site << "body { font-family: 'Arial',sans-serif; background-color: #f4f4f4; padding: 20px; }";
        site << ".container { max-width: 800px; margin: auto; }";
        site << ".annonce { background: white; padding: 20px; margin-bottom: 15px; border-radius: 8px; box-shadow: 0 2px 4px rgba(0,0,0,0,1); position: relative; }";
        site << ".premium { border: 3px solid #FFD700; background-color: #fffef0; }";
        site << ".badge-gratuit { background: #2ecc71; color: white; padding: 3px 8px; border-radius: 4px; font-size: 0.8em; }";
        site << ".badge-premium { background: #FFD700; color: black; padding: 3px 8px; border-radius: 4px; font-size: 0.8em; font-weight: bold; }";
        site << "h2 { margin: 10px 0: color: #333; }";
        site << ".prix { color: #e74c3c; font-size: 1.2em; font-weight; bold; }";

        site << "<div class='container'><h1> VOITURES OCCASION MAROC</h1>";

        for (const auto &v : stock)
        {
            if (v.estPremium)
            {
                site << "<div class='annonce premium'><span class='badge-premium'> TOP ANNONCE</span";
            }
            else
            {
                site << "<div class='annonce'><span class='badge-gratuit'>OFFRE GRATUITE</span>";
            }
            site << "<h2>" << v.marque << " (" << v.annee << ")</h2>";
            site << "<p> Ville : " << v.ville << "</p>";
            site << "<p class='prix'>" << v.prix << " DH</p>";
            site << "</div>";
        }

        site << "</div></body></html>";
        site.close();
    }
    void chargerDonnees(std::vector<Voiture>& stock) {
        std::ifstream fichier("annonces.txt");
        if (fichier) {
            std::string ligne;
            while (std::getline(fichier, ligne)) {
                Voiture v;
                size_t pos = 0;

                pos = ligne.find('|');
                v.marque = ligne.substr(0, pos);
                ligne.erase(0, pos + 1);

                pos = ligne.find('|');
                v.ville = ligne.substr(0, pos);
                ligne.erase(0, pos + 1);

                pos = ligne.find('|');
                v.prix = std::stoi(ligne.substr(0, pos));
                ligne.erase(0, pos + 1);

                pos = ligne.find('|');
                v.annee = ligne.substr(0, pos);
                ligne.erase(0, pos + 1);

                v.estPremium = (ligne == "1");

                stock.push_back(v);
            }
            fichier.close();
        }
    }

int main()
{
    std::vector<Voiture> stock;
    
    chargerDonnees(stock);
    std::cout << "--- " << stock.size() << " annonces chargees ---\n";
    char continuer;

    std::cout << "---PLATEFORME AUTOMOBILE MAROC---\n";

    do
    {
        Voiture v; // Declaration propre au debut de la boucle

        std::cout << "\nMarque et Modele : ";
        std::getline(std::cin >> std::ws, v.marque);

        std::cout << "Ville : ";
        std::getline(std::cin, v.ville);

        std::cout << "Prix (DH) ";
        std::cin >> v.prix;

        std::cout << "Annee : ";
        std::cin >> v.annee;

        int choix;
        std::cout << "Activer le mode Premium ? (1 pour Oui, 0 pour Gratuit) : ";
        std::cin >> choix;
        v.estPremium = (choix == 1);

        stock.push_back(v);

        std::cout << "Numero de telephone : ";
        std::getline(std::cin >> std::ws, v.telephone);

        std::cout << "Email de contact : ";
        std::getline(std::cin, v.email);
        
        std::cout << "\nAjouter une autre voiture ? (o/n) : ";
        std::cin >> continuer;

    } while (continuer == 'o' || continuer == 'O');

    sauvegarderDonnees(stock);
    genererSiteWeb(stock);

    std::cout << "\nTermine ! Consultez 'index.html' pour voir votre site.\n";
    
    std::cout << "Site mis a jour avec succes !";
    return 0;
}


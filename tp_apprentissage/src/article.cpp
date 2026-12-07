#include "../include/article.hpp"

article::article(const std::string n, const double p) : name(n) , prixBase(p) {}
double article::calculerPrixTTC() const{
    return prixBase * 1.20;
}

void article::afficher(std::ostream& os) const{
    os << "Le nom de l'article est : " << name << "\n";
    os << "Le prix de base de l'article est de : " << prixBase << "\n";
}

materiel::materiel(const std::string n, const double p, const double e) : article(n,p) , ecoParticipation(e){}
double materiel::calculerPrixTTC() const {
    return (prixBase + ecoParticipation) * 1.20;
}
void materiel::afficher(std::ostream& os) const {
    article::afficher(os);
    os << "L'ecoparticipation est de : " << ecoParticipation << "\n";
    os << "Le prix TTC est de : " << calculerPrixTTC() << "\n";
}

logiciel::logiciel(const std::string n, const double p, const bool a) : article(n,p) , estAbonnement(a){}
double logiciel::calculerPrixTTC() const {
    if (estAbonnement) {
        return article::calculerPrixTTC() * 0.9;
    } else {
         return article::calculerPrixTTC();
    }
}
void logiciel::afficher(std::ostream& os) const {
    article::afficher(os);
    bool ok = estAbonnement;
    os << "L'abonnement est activé : " << (ok ? "true" : "false") << "\n";
    os << "Le prix TTC est de : " << calculerPrixTTC() << "\n";
}

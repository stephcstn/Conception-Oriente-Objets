Vehicule::Vehicule(const std::string i, const double p) : immatriculation(i) , poidsVide(p){}
Vehicule::~Vehicule(){}
double Vehicule::calculerCoutPeage() const{
    return 0;
}
void Vehicule::afficher(std::ostream& os) const{
    os << "L'immatriculation est : " << immatriculation << "\n";
    os << "Le poids vide est : " << poidsVide << "\n";
}

Voiture::Voiture(const std::string i, const double p, const bool e) : Vehicule(i,p) , estElectrique(e){}
double Voiture::calculerCoutPeage() const{
    if (estElectrique) {
        return 12.5 * 0.5;
    }
    return 12.5;
}
void Voiture::afficher(std::ostream& os) const{
    Vehicule::afficher(os);
    os << "La motorisation est : " << (estElectrique : "electrique" ? "thermique") << "\n";
}

Camion::Camion(const std::string i, const double p, const double c) : Vehicule(i,p), chargeActuelle(c) {}
double Camion::calculerCoutPeage() const{
    return 25.0 + 4.5 * (poidsVide + chargeActuelle);
}
void Camion::afficher(std::ostream& os) const{
    Vehicule::afficher(os);
    os << "La charge actuelle : " << chargeActuelle << "\n";
    os << "Le cout du peage est : " << Camion::calculerCoutPeage() << "\n";
}

std::ostream& operator<<(std::ostream& os, const Vehicule& v){
    v.afficher(os);
    return os;
}
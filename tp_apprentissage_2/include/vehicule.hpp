class Vehicule {
    protected:
    std::string immatriculation;
    double poidsVide;
    public:
    Vehicule(const std::string i, const double p);
    virtual ~Vehicule();
    virtual double calculerCoutPeage() const;
    virtual void afficher(std::ostream& os) const;
};

std::ostream& operator<<(std::ostream& os, const Vehicule& v);

class Voiture : public Vehicule {
    private:
    bool estElectrique;
    public:
    Voiture(const std::string i, const double p, const bool e);
    double calculerCoutPeage() const override;
    void afficher(std::ostream& os) const override;
};

class Camion : public Vehicule {
    private:
    double chargeActuelle;
    public:
    Camion(const std::string i, const double p, const double c);
    double calculerCoutPeage() const override;
    void afficher(std::ostream& os) const override;
};
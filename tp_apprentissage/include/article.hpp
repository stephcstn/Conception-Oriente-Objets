class article{
    protected:
    std::string name;
    double prixBase; 
    public:
    article(const std::string n, const double p);
    virtual ~article() = default;
    virtual double calculerPrixTTC() const;
    virtual void afficher(std::ostream& os) const;

};

std::ostream& operator<<(std::ostream& os, const article& a);

class materiel : public article {
    private:
    double ecoParticipation;
    public:
    materiel(const std::string n, const double p, const double e);
    double calculerPrixTTC() const override;
    void afficher(std::ostream& os) const override;

};

class logiciel : public article {
    private:
    bool estAbonnement;
    public:
    logiciel(const std::string n, const double p, const bool a);
    double calculerPrixTTC() const override;
    void afficher(std::ostream& os) const override;

};
#include "app.hpp"
#include <gtest/gtest.h>
#include <string>

// =========================================================
// Callbacks et variables globales de test
// =========================================================
namespace {
    int largeur = 0;
    int hauteur = 0;
    bool verbose = false;
    bool actionExecutee = false;

    void cbGeometry(const std::string* args, std::size_t count) {
        if (count == 2) {
            largeur = std::stoi(args[0]);
            hauteur = std::stoi(args[1]);
        }
    }

    void cbVerbose(const std::string* /*args*/, std::size_t /*count*/) {
        verbose = true;
    }

    void cbAction() {
        actionExecutee = true;
    }
}

// =========================================================
// Fixture Google Test : prépare un environnement propre avant chaque TEST_F
// =========================================================
class ParsingTest : public ::testing::Test {
protected:
    Parsing* parser;

    void SetUp() override {
        largeur = 0;
        hauteur = 0;
        verbose = false;
        actionExecutee = false;

        Targets t("fichiers_images", false); // Au moins 1 cible requise
        parser = new Parsing(t);

        std::string aliasGeom[2] = {"-g", "--geom"};
        std::string aliasVerb[1] = {"-v"};

        parser->addCommand("--geometry", aliasGeom, 2, 2, "Definit la taille (L H)", true, false, cbGeometry, cbAction);
        parser->addCommand("--verbose", aliasVerb, 1, 0, "Mode bavard", false, false, cbVerbose, nullptr);
        parser->addHelpCommand();
    }

    void TearDown() override {
        delete parser;
    }
};

// =========================================================
// Cas de tests
// =========================================================

TEST_F(ParsingTest, NominalCaseWithAliasesAndTargets) {
    EXPECT_TRUE(parser->parser("-g 1920 1080 -v image1.png image2.jpg"));
    EXPECT_EQ(largeur, 1920);
    EXPECT_EQ(hauteur, 1080);
    EXPECT_TRUE(verbose);
    EXPECT_TRUE(actionExecutee);

    ASSERT_EQ(parser->getTargets().size(), 2u);
    EXPECT_EQ(parser->getTargets().getHead()->value, "image1.png");
    EXPECT_EQ(parser->getTargets().getHead()->next->value, "image2.jpg");
}

TEST_F(ParsingTest, MissingRequiredCommandFails) {
    // --geometry est obligatoire (required = true)
    EXPECT_FALSE(parser->parser("-v image1.png"));
}

TEST_F(ParsingTest, MissingCommandArgumentsFails) {
    // --geometry attend 2 arguments, 1 seul fourni
    EXPECT_FALSE(parser->parser("-g 800"));
}

TEST_F(ParsingTest, UnknownOptionFails) {
    EXPECT_FALSE(parser->parser("--inconnu image1.png"));
}

TEST_F(ParsingTest, MissingTargetsWhenNotAllowedFails) {
    // Aucune cible fournie alors que estVide = false
    EXPECT_FALSE(parser->parser("--geometry 640 480"));
}

TEST_F(ParsingTest, EmptyTargetsAllowedWhenConfigured) {
    Targets optionalTargets("fichiers_optionnels", true);
    Parsing p(optionalTargets);
    p.addCommand("--verbose", nullptr, 0, 0, "Mode bavard", false, false, cbVerbose, nullptr);

    EXPECT_TRUE(p.parser("--verbose"));
    EXPECT_TRUE(p.getTargets().isEmpty());
}

TEST_F(ParsingTest, ImmediateHelpCommandSucceedsWithoutRequiredOrTargets) {
    // -h est immediate = true : doit réussir et afficher l'aide même sans --geometry ni cible
    testing::internal::CaptureStdout();
    EXPECT_TRUE(parser->parser("-h"));
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_NE(output.find("--geometry"), std::string::npos);
    EXPECT_NE(output.find("--help"), std::string::npos);
}

TEST_F(ParsingTest, CanonicalFormCopyAndAssignment) {
    // Test constructeur de copie
    Parsing copie(*parser);
    EXPECT_TRUE(copie.parser("--geom 1280 720 photo.bmp"));
    EXPECT_EQ(largeur, 1280);
    EXPECT_EQ(hauteur, 720);
    EXPECT_EQ(copie.getTargets().size(), 1u);

    // Test opérateur d'affectation
    Parsing affecte(Targets("temp", true));
    affecte = *parser;

    testing::internal::CaptureStdout();
    EXPECT_TRUE(affecte.parser("-h"));
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_NE(output.find("--help"), std::string::npos);
}

TEST_F(ParsingTest, MultipleParseCallsClearPreviousTargets) {
    EXPECT_TRUE(parser->parser("-g 100 100 img1.png img2.png"));
    EXPECT_EQ(parser->getTargets().size(), 2u);

    // Un second appel doit vider les cibles précédentes
    EXPECT_TRUE(parser->parser("-g 200 200 img3.png"));
    ASSERT_EQ(parser->getTargets().size(), 1u);
    EXPECT_EQ(parser->getTargets().getHead()->value, "img3.png");
}
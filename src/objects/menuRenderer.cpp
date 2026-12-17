#include "menuRenderer.hpp"

#include <filesystem>
#include <iomanip>
#include <sstream>
#include <system_error>

namespace
{
constexpr float windowCenterX = 750.0f;
const sf::Color backgroundColor(20, 25, 32);
const sf::Color accentColor(120, 220, 150);
}

MenuRenderer::MenuRenderer()
{
    if (!loadFont())
    {
        error = "Aucune police compatible trouvee. Installez DejaVu Sans ou placez "
                "assets/DejaVuSans.ttf dans le repertoire du jeu.";
    }
}

bool MenuRenderer::isReady() const
{
    return error.empty();
}

const std::string &MenuRenderer::getError() const
{
    return error;
}

void MenuRenderer::drawMainMenu(sf::RenderWindow &window,
                               const std::vector<HighScore> &scores,
                               const std::string &leaderboardError,
                               const std::string &gridSize, bool wallsAvailable,
                               bool wallsEnabled) const
{
    window.clear(backgroundColor);
    drawCenteredText(window, "SNAKE", 56, accentColor, windowCenterX, 35.0f);
    drawLeaderboard(window, scores, 215.0f);
    drawCenteredText(window, "Taille de la grille : " + gridSize,
                     20, sf::Color::White, windowCenterX, 535.0f);

    const std::string wallsLabel = wallsAvailable
                                       ? "Murs : " + std::string(wallsEnabled ? "actives" : "desactives")
                                       : "Murs : disponibles uniquement sur la grande grille";
    drawCenteredText(window, wallsLabel, 18, sf::Color(210, 210, 210),
                     windowCenterX, 570.0f);
    if (!leaderboardError.empty())
    {
        drawCenteredText(window, "Classement indisponible : " + leaderboardError,
                         15, sf::Color(255, 130, 130), windowCenterX, 603.0f);
    }
    drawCenteredText(window, "Gauche / droite : choisir   |   Entree : jouer",
                     18, sf::Color::White, windowCenterX, 640.0f);
    drawCenteredText(window, "M : murs (grande grille)   |   Echap : quitter",
                     16, sf::Color(180, 180, 180), windowCenterX, 680.0f);
    window.display();
}

void MenuRenderer::drawPauseMenu(sf::RenderWindow &window,
                                const std::vector<HighScore> &scores,
                                const std::string &leaderboardError) const
{
    window.clear(backgroundColor);
    drawLeaderboardMenu(window, "PAUSE", scores, leaderboardError, "ESPACE : reprendre");
    drawCenteredText(window, "ECHAP : quitter", 18, sf::Color(180, 180, 180),
                     windowCenterX, 680.0f);
    window.display();
}

void MenuRenderer::drawNameEntry(sf::RenderWindow &window, const sf::String &name) const
{
    window.clear(backgroundColor);
    drawCenteredText(window, "NOUVEAU RECORD !", 38, accentColor, windowCenterX, 105.0f);
    drawCenteredText(window, "Entrez votre nom (16 caracteres max.)", 22,
                     sf::Color::White, windowCenterX, 190.0f);
    sf::String displayedName = name;
    displayedName += "_";
    drawCenteredText(window, displayedName, 30, sf::Color(255, 220, 120),
                     windowCenterX, 245.0f);
    drawCenteredText(window, "ENTREE : enregistrer   |   ECHAP : annuler",
                     18, sf::Color(190, 190, 190), windowCenterX, 310.0f);
    window.display();
}

void MenuRenderer::drawSummary(sf::RenderWindow &window, float score,
                              const std::string &message) const
{
    std::ostringstream scoreText;
    scoreText << "Votre score : " << std::fixed << std::setprecision(1) << score;

    window.clear(backgroundColor);
    drawCenteredText(window, "PARTIE TERMINEE", 38, accentColor, windowCenterX, 100.0f);
    drawCenteredText(window, scoreText.str(), 24, sf::Color::White, windowCenterX, 165.0f);
    drawCenteredText(window, message, 18, sf::Color(220, 220, 220), windowCenterX, 205.0f);
    drawCenteredText(window, "ECHAP : quitter", 18, sf::Color(180, 180, 180),
                     windowCenterX, 250.0f);
    drawCenteredText(window, "R ou Entree : nouvelle partie et configuration",
                     18, sf::Color::White, windowCenterX, 295.0f);
    window.display();
}

void MenuRenderer::drawCurrentScores(
    sf::RenderWindow &window, const std::vector<SnakeScoreDisplay> &scores) const
{
    if (scores.empty())
        return;

    constexpr float barHeight = 34.0f;
    const sf::Vector2u windowSize = window.getSize();
    const float windowWidth = static_cast<float>(windowSize.x);
    sf::RectangleShape background({windowWidth, barHeight});
    background.setPosition(0.0f, static_cast<float>(windowSize.y) - barHeight);
    background.setFillColor(sf::Color(0, 0, 0, 210));
    window.draw(background);

    const float sectionWidth = windowWidth / static_cast<float>(scores.size());
    for (std::size_t i = 0; i < scores.size(); ++i)
    {
        std::ostringstream text;
        text << scores[i].label << ": " << std::fixed << std::setprecision(1)
             << scores[i].score;
        drawCenteredText(window, text.str(), 18, scores[i].color,
                         sectionWidth * (static_cast<float>(i) + 0.5f),
                         static_cast<float>(windowSize.y) - barHeight + 7.0f);
    }
}

bool MenuRenderer::loadFont()
{
    const std::vector<std::string> candidates = {
        "assets/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/liberation2/LiberationSans-Regular.ttf",
        "/usr/share/fonts/opentype/urw-base35/NimbusSans-Regular.otf",
        "C:/Windows/Fonts/arial.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf"};

    for (const std::string &path : candidates)
    {
        std::error_code filesystemError;
        if (!std::filesystem::exists(path, filesystemError))
            continue;
        if (font.loadFromFile(path))
            return true;
    }
    return false;
}

void MenuRenderer::drawCenteredText(sf::RenderWindow &window, const sf::String &text,
                                    unsigned int size, sf::Color color,
                                    float centerX, float y) const
{
    sf::Text renderedText(text, font, size);
    renderedText.setFillColor(color);
    const sf::FloatRect bounds = renderedText.getLocalBounds();
    renderedText.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top);
    renderedText.setPosition(centerX, y);
    window.draw(renderedText);
}

void MenuRenderer::drawLeaderboard(sf::RenderWindow &window,
                                   const std::vector<HighScore> &scores,
                                   float firstRowY) const
{
    drawCenteredText(window, "MEILLEURS SCORES", 30, accentColor,
                     windowCenterX, firstRowY - 48.0f);

    for (std::size_t i = 0; i < 10; ++i)
    {
        std::ostringstream row;
        row << std::setw(2) << i + 1 << ".  ";
        if (i < scores.size())
        {
            row << scores[i].name << "  -  " << std::fixed << std::setprecision(1)
                << scores[i].score;
        }
        else
        {
            row << "---";
        }
        drawCenteredText(window, row.str(), 22, sf::Color::White, windowCenterX,
                         firstRowY + static_cast<float>(i) * 32.0f);
    }
}

void MenuRenderer::drawLeaderboardMenu(sf::RenderWindow &window, const std::string &title,
                                      const std::vector<HighScore> &scores,
                                      const std::string &leaderboardError,
                                      const std::string &primaryAction) const
{
    drawCenteredText(window, title, 56, accentColor, windowCenterX, 55.0f);
    drawLeaderboard(window, scores, 230.0f);
    if (!leaderboardError.empty())
    {
        drawCenteredText(window, "Classement indisponible : " + leaderboardError,
                         16, sf::Color(255, 130, 130), windowCenterX, 605.0f);
    }
    drawCenteredText(window, primaryAction, 22, sf::Color::White,
                     windowCenterX, 645.0f);
}

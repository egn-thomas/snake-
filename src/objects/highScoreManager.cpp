#include "highScoreManager.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iterator>
#include <limits>
#include <system_error>
#include <utility>

namespace
{
class ScoreJsonParser
{
public:
    explicit ScoreJsonParser(const std::string &json) : json(json) {}

    bool parse(std::vector<HighScore> &scores)
    {
        skipWhitespace();
        if (!consume('['))
            return false;

        if (consume(']'))
            return isAtEnd();

        while (true)
        {
            HighScore score{};
            if (!parseScore(score))
                return false;
            scores.push_back(std::move(score));

            if (consume(']'))
                return isAtEnd();
            if (!consume(','))
                return false;
        }
    }

private:
    const std::string &json;
    std::size_t position = 0;

    void skipWhitespace()
    {
        while (position < json.size() &&
               (json[position] == ' ' || json[position] == '\n' ||
                json[position] == '\r' || json[position] == '\t'))
            ++position;
    }

    bool consume(char expected)
    {
        skipWhitespace();
        if (position >= json.size() || json[position] != expected)
            return false;
        ++position;
        return true;
    }

    bool isAtEnd()
    {
        skipWhitespace();
        return position == json.size();
    }

    bool parseString(std::string &value)
    {
        if (!consume('"'))
            return false;

        while (position < json.size())
        {
            const unsigned char character = static_cast<unsigned char>(json[position++]);
            if (character == '"')
                return true;
            if (character < 0x20)
                return false;
            if (character != '\\')
            {
                value.push_back(static_cast<char>(character));
                continue;
            }

            if (position >= json.size())
                return false;
            switch (json[position++])
            {
            case '"':
            case '\\':
            case '/':
                value.push_back(json[position - 1]);
                break;
            case 'b':
                value.push_back('\b');
                break;
            case 'f':
                value.push_back('\f');
                break;
            case 'n':
                value.push_back('\n');
                break;
            case 'r':
                value.push_back('\r');
                break;
            case 't':
                value.push_back('\t');
                break;
            default:
                return false;
            }
        }
        return false;
    }

    bool parseScore(HighScore &score)
    {
        if (!consume('{') || !consume('"'))
            return false;

        std::string key;
        --position;
        if (!parseString(key) || key != "name" || !consume(':') ||
            !parseString(score.name) || !consume(',') || !consume('"'))
            return false;

        key.clear();
        --position;
        if (!parseString(key) || key != "score" || !consume(':'))
            return false;

        skipWhitespace();
        const char *start = json.c_str() + position;
        char *end = nullptr;
        score.score = std::strtof(start, &end);
        if (end == start || !std::isfinite(score.score))
            return false;
        position += static_cast<std::size_t>(end - start);
        return consume('}');
    }
};
}

HighScoreManager::HighScoreManager(const std::string &path) : path(path)
{
    available = load();
}

const std::vector<HighScore> &HighScoreManager::getScores() const
{
    return scores;
}

const std::string &HighScoreManager::getError() const
{
    return error;
}

bool HighScoreManager::isAvailable() const
{
    return available;
}

bool HighScoreManager::qualifies(float score) const
{
    return available && (scores.size() < 10 || score > scores.back().score);
}

bool HighScoreManager::record(const std::string &name, float score)
{
    if (!available)
        return false;
    if (!qualifies(score))
    {
        error = "Le score ne fait pas partie du top 10.";
        return false;
    }

    std::vector<HighScore> updatedScores = scores;
    updatedScores.push_back({name, score});
    std::stable_sort(updatedScores.begin(), updatedScores.end(),
                     [](const HighScore &left, const HighScore &right)
                     {
                         return left.score > right.score;
                     });
    if (updatedScores.size() > 10)
        updatedScores.resize(10);

    if (!save(updatedScores))
        return false;

    scores = std::move(updatedScores);
    error.clear();
    return true;
}

bool HighScoreManager::load()
{
    std::ifstream input(path);
    if (!input)
    {
        std::error_code filesystemError;
        if (!std::filesystem::exists(path, filesystemError) && !filesystemError)
            return true;
        error = "Impossible d'ouvrir " + path + ".";
        return false;
    }

    const std::string contents((std::istreambuf_iterator<char>(input)),
                               std::istreambuf_iterator<char>());
    if (input.bad())
    {
        error = "Erreur lors de la lecture de " + path + ".";
        return false;
    }

    std::vector<HighScore> loadedScores;
    ScoreJsonParser parser(contents);
    if (!parser.parse(loadedScores))
    {
        error = "Le fichier " + path + " contient un classement JSON invalide.";
        return false;
    }

    std::stable_sort(loadedScores.begin(), loadedScores.end(),
                     [](const HighScore &left, const HighScore &right)
                     {
                         return left.score > right.score;
                     });
    if (loadedScores.size() > 10)
        loadedScores.resize(10);
    scores = std::move(loadedScores);
    return true;
}

bool HighScoreManager::save(const std::vector<HighScore> &updatedScores)
{
    const std::string temporaryPath = path + ".tmp";
    std::ofstream output(temporaryPath, std::ios::trunc);
    if (!output)
    {
        error = "Impossible de créer " + temporaryPath + ".";
        return false;
    }

    output << "[\n";
    for (std::size_t i = 0; i < updatedScores.size(); ++i)
    {
        output << "  {\"name\":\"";
        for (const unsigned char character : updatedScores[i].name)
        {
            if (character == '"' || character == '\\')
                output << '\\';
            if (character < 0x20)
            {
                output << "\\u"
                       << std::hex << std::setw(4) << std::setfill('0')
                       << static_cast<int>(character) << std::dec << std::setfill(' ');
            }
            else
            {
                output << character;
            }
        }
        output << "\",\"score\":"
               << std::setprecision(std::numeric_limits<float>::max_digits10)
               << updatedScores[i].score << "}";
        if (i + 1 < updatedScores.size())
            output << ',';
        output << '\n';
    }
    output << "]\n";
    output.close();
    if (!output)
    {
        error = "Erreur lors de l'ecriture de " + temporaryPath + ".";
        return false;
    }

    std::error_code filesystemError;
    std::filesystem::rename(temporaryPath, path, filesystemError);
    if (filesystemError)
    {
        error = "Impossible de remplacer " + path + ": " + filesystemError.message();
        std::error_code cleanupError;
        std::filesystem::remove(temporaryPath, cleanupError);
        return false;
    }
    return true;
}

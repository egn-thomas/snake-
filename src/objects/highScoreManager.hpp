#pragma once

#include <string>
#include <vector>

struct HighScore
{
    std::string name;
    float score;
};

class HighScoreManager
{
public:
    explicit HighScoreManager(const std::string &path);

    const std::vector<HighScore> &getScores() const;
    const std::string &getError() const;
    bool isAvailable() const;
    bool qualifies(float score) const;
    bool record(const std::string &name, float score);

private:
    std::string path;
    std::string error;
    bool available = true;
    std::vector<HighScore> scores;

    bool load();
    bool save(const std::vector<HighScore> &updatedScores);
};

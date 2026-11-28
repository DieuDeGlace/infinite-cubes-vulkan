#pragma once
#include "cube/widgets/BaseWidget.h"

namespace plasma {
class Node;
class Texture;
}

namespace cube {

class Game;

// At the middle left: a row for each of swimming, climbing, riding and pet taming trained lately, fading out 30 seconds
// after its last gain (Game::travelBarAlphas). The widget draws each row's icon; Interface places a copy of the level bar
// ("levelinfo") beside it with the name, level and progress to the next level.
class TravelSkillBarWidget : public BaseWidget {
public:
    TravelSkillBarWidget(Game *game, plasma::Node *node);

    // One skill's row: alpha 0 when it is not shown.
    struct Row {
        float alpha = 0.0f;
        int level = 0;
        float progress = 0.0f; // towards the next level, 1 at the cap
    };

    virtual void draw();
    // Refresh the rows once for both the icons and their neighbouring bars.
    int updateRows();
    const Row &row(int skill) const { return m_rows[skill]; }

    static constexpr int SkillCount = 4;
    static constexpr const wchar_t *Names[SkillCount] = {L"Swimming", L"Climbing", L"Riding", L"Pet Taming"};
    static constexpr float RowHeight = 32.0f; // a 26-unit icon and a gap
    static constexpr float IconSize = 26.0f;
    static constexpr float IconGap = 6.0f; // between the icon and its bar

private:
    Row m_rows[SkillCount];
    Game *m_game;
    plasma::Texture *m_icons[SkillCount] = {}; // swimming, climbing, riding, pet taming
};

}

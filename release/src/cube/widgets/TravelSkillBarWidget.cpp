// See cube/widgets/TravelSkillBarWidget.h.
#include <algorithm>
#include "cube/widgets/TravelSkillBarWidget.h"
#include "cube/Creature.h"
#include "cube/Game.h"
#include "cube/SkillIcons.h"
#include "cube/World.h"
#include "plasma/Engine.h"
#include "plasma/Texture.h"

namespace cube {

TravelSkillBarWidget::TravelSkillBarWidget(Game *game, plasma::Node *node)
    : BaseWidget(game->m_engine, node, L""),
      m_game(game)
{
    setFont(L"resource1.dat");
    plasma::TextureFormat format;
    format.minFilter = format.maxFilter = plasma::TEXTURE_FILTER_NEAREST; // pixel art
    format.horizontalWrap = format.verticalWrap = plasma::TEXTURE_WRAP_NONE;
    m_icons[0] = m_engine->createTexture(SkillIconSize, SkillIconSize, SwimmingIconPixels, format);
    m_icons[1] = m_engine->createTexture(SkillIconSize, SkillIconSize, ClimbingIconPixels, format);
    m_icons[2] = m_engine->createTexture(SkillIconSize, SkillIconSize, RidingIconPixels, format);
    m_icons[3] = m_engine->createTexture(SkillIconSize, SkillIconSize, TamingIconPixels, format);
}

int TravelSkillBarWidget::updateRows()
{
    const Creature *player = m_game->m_world->m_localCreature;
    if (!player || !player->m_playerData) {
        for (Row &row : m_rows)
            row.alpha = 0.0f;
        return 0;
    }
    const auto &data = *player->m_playerData;
    const float training[] = {data.swimmingSeconds, data.climbingSeconds, data.ridingSeconds, data.tamingPoints};
    const auto alphas = m_game->travelBarAlphas();
    int visible = 0;
    for (int i = 0; i < SkillCount; ++i) {
        Row &row = m_rows[i];
        row.alpha = alphas[i];
        if (row.alpha <= 0.0f)
            continue;
        ++visible;
        row.level = Creature::travelSkillLevel(training[i]);
        row.progress = 1.0f;
        if (row.level < Creature::TravelSkillCap) {
            const float from = 6.0f * row.level * row.level, to = 6.0f * (row.level + 1) * (row.level + 1);
            row.progress = std::clamp((training[i] - from) / (to - from), 0.0f, 1.0f);
        }
    }
    return visible;
}

void TravelSkillBarWidget::draw()
{
    // The icons, one row each, in the order Interface places the bars.
    float y = 0.0f;
    for (int i = 0; i < SkillCount; ++i) {
        const float alpha = m_rows[i].alpha;
        if (alpha <= 0.0f)
            continue;
        renderImage(m_icons[i], 0.0f, y + (RowHeight - IconSize) * 0.5f, IconSize, IconSize, alpha);
        y += RowHeight;
    }
}

}

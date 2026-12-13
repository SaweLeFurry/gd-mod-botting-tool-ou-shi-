#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <cfloat>

using namespace geode::prelude;

class $modify(GapLayer, GJBaseGameLayer) {
    struct Fields {
        bool holding = false;
    };

    void update(float dt) {
        auto mod = Mod::get();
        bool active = PlayLayer::get()
            && mod->getSettingValue<bool>("enabled")
            && m_player1 && m_player1->m_isDart
            && m_objects;

        if (active) {
            float lookahead = mod->getSettingValue<double>("lookahead");
            float dz = mod->getSettingValue<double>("deadzone");
            float px = m_player1->getPositionX();
            float py = m_player1->getPositionY();

            float above = FLT_MAX;
            float below = -FLT_MAX;

            for (auto obj : CCArrayExt<GameObject*>(m_objects)) {
                if (!obj) continue;
                if (obj->m_objectType != GameObjectType::Solid &&
                    obj->m_objectType != GameObjectType::Hazard) continue;

                CCRect r = obj->getObjectRect();
                if (r.getMaxX() < px || r.getMinX() > px + lookahead) continue;

                if (r.getMinY() > py) above = std::min(above, r.getMinY());
                else if (r.getMaxY() < py) below = std::max(below, r.getMaxY());
            }

            if (above != FLT_MAX && below != -FLT_MAX) {
                float target = (above + below) / 2.f;
                bool flipped = m_player1->m_isUpsideDown;
                bool hold = m_fields->holding;

                if (py < target - dz) hold = !flipped;
                else if (py > target + dz) hold = flipped;

                if (hold != m_fields->holding) {
                    this->handleButton(hold, 1, true);
                    m_fields->holding = hold;
                }
            }
        } else if (m_fields->holding) {
            this->handleButton(false, 1, true);
            m_fields->holding = false;
        }

        GJBaseGameLayer::update(dt);
    }
};

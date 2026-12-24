#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/CCKeyboardDispatcher.hpp>

using namespace geode::prelude;

// 1. Разделяем клавиши W (только P1) и Up Arrow (только P2) в 2-Player Mode
class $modify(Fix2PKeys, cocos2d::CCKeyboardDispatcher) {
    bool dispatchKeyboardMSG(cocos2d::enumKeyCodes key, bool isKeyDown, bool isKeyRepeat) {
        auto playLayer = PlayLayer::get();
        if (playLayer && playLayer->m_levelSettings && playLayer->m_levelSettings->m_twoPlayerMode) {
            if (!isKeyRepeat) {
                // W — жестко только первый игрок
                if (key == cocos2d::KEY_W) {
                    playLayer->handleButton(isKeyDown, 1, true);
                    return true;
                }
                // Стрелка вверх — жестко только второй игрок
                if (key == cocos2d::KEY_Up) {
                    playLayer->handleButton(isKeyDown, 1, false);
                    return true;
                }
            }
        }
        return CCKeyboardDispatcher::dispatchKeyboardMSG(key, isKeyDown, isKeyRepeat);
    }
};

// 2. Гарантируем независимое отпускание кнопки P2 при зажатом P1
class $modify(Fix2PRelease, GJBaseGameLayer) {
    struct Fields {
        bool p1Holding = false;
    };

    void handleButton(bool down, int button, bool isPlayer1) {
        if (m_levelSettings && m_levelSettings->m_twoPlayerMode) {
            if (isPlayer1) m_fields->p1Holding = down;
        }

        GJBaseGameLayer::handleButton(down, button, isPlayer1);

        if (m_levelSettings && m_levelSettings->m_twoPlayerMode) {
            if (!isPlayer1 && !down && m_fields->p1Holding) {
                this->releaseButton(button, false);
            }
        }
    }
};
};

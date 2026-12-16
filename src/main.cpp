#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include "patterns.hpp"

using namespace geode::prelude;

namespace {
    int g_styleIndex = 0;
    const deco::Style g_styles[] = {
        deco::Style::Pattern, deco::Style::Frame, deco::Style::Scatter,
        deco::Style::Gradient, deco::Style::Columns, deco::Style::Wave
    };
    const char* g_names[] = { "Patron", "Marco", "Estrellas", "Degradado", "Columnas", "Onda" };
    constexpr int STYLE_COUNT = 6;

    deco::Params makeParams(deco::Style style) {
        deco::Params p;
        p.style = style;
        p.x0 = 0; p.y0 = 0; p.x1 = 20; p.y1 = 8;
        p.ids = { 1 };
        p.spacing = 1;
        return p;
    }
}

class $modify(AutoDecoEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editor) {
        if (!EditorUI::init(editor)) return false;

        auto menu = CCMenu::create();
        auto styleBtn = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Estilo"), this, menu_selector(AutoDecoEditorUI::onCycleStyle));
        auto applyBtn = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Auto Deco"), this, menu_selector(AutoDecoEditorUI::onApply));

        menu->addChild(styleBtn);
        menu->addChild(applyBtn);
        menu->alignItemsVerticallyWithPadding(5.f);

        auto win = CCDirector::sharedDirector()->getWinSize();
        menu->setPosition(win.width - 60.f, win.height / 2.f);
        this->addChild(menu);
        return true;
    }

    void onCycleStyle(CCObject*) {
        g_styleIndex = (g_styleIndex + 1) % STYLE_COUNT;
        Notification::create(std::string("Estilo: ") + g_names[g_styleIndex], NotificationIcon::Info)->show();
    }

    void onApply(CCObject*) {
        if (!m_editorLayer) return;

        auto objs = deco::generate(makeParams(g_styles[g_styleIndex]));
        int placed = 0;
        for (auto& o : objs) {
            auto* obj = m_editorLayer->createObject(o.id, CCPoint{ o.x, o.y });
            if (!obj) continue;
            obj->setScaleX(o.scaleX);
            obj->setScaleY(o.scaleY);
            obj->setRotation(o.rotation);
            ++placed;
        }
        Notification::create("Decoracion colocada: " + std::to_string(placed) + " objetos",
                             NotificationIcon::Success)->show();
    }
};

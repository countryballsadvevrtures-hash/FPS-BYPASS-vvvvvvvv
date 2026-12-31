#include <Geode/Geode.hpp>
#include <Geode/modify/MoreOptionsLayer.hpp>

using namespace geode::prelude;

namespace {
    bool isBismuthLoaded() {
        return Loader::get()->isModLoaded("iliashdz.bismuth");
    }

    void applyBismuthState(bool enabled) {
        Mod::get()->setSavedValue<bool>("bismuth-enabled", enabled);

        if (enabled && !isBismuthLoaded()) {
            FLAlertLayer::create(
                "Bismuth",
                "No se detectó el módulo <cy>iliashdz.bismuth</c> para esta plataforma/versión.",
                "OK"
            )->show();
        }
    }
}

class $modify(BismuthMoreOptionsLayer, MoreOptionsLayer) {
    bool init() {
        if (!MoreOptionsLayer::init()) return false;

        if (auto* mainLayer = getChildByID("main-layer")) {
            for (auto* child : CCArrayExt<CCNode*>(mainLayer->getChildren())) {
                auto* label = typeinfo_cast<CCLabelBMFont*>(child);
                if (!label) continue;

                std::string txt = label->getString();
                if (txt.find("Smooth Fix") != std::string::npos) {
                    label->setString("Bismuth");

                    for (auto* sibling : CCArrayExt<CCNode*>(mainLayer->getChildren())) {
                        auto* toggler = typeinfo_cast<CCMenuItemToggler*>(sibling);
                        if (!toggler) continue;

                        if (ccpDistance(toggler->getPosition(), label->getPosition()) < 180.f) {
                            bool saved = Mod::get()->getSavedValue<bool>("bismuth-enabled", false);
                            toggler->toggle(saved && isBismuthLoaded());
                            break;
                        }
                    }
                    break;
                }
            }
        }
        return true;
    }
};

#include <Geode/Geode.hpp>

using namespace geode::prelude;

$on_mod(Loaded) {
    bool enabled = Mod::get()->getSavedValue<bool>("bismuth-enabled", false);
    log::info("Bismuth Advance Toggle cargado. Estado guardado: {}", enabled);
}

#include "FontManager.h"
#include "Debug.h"

using namespace engine::debug;

namespace engine::ui {
    bool FontManager::init() {
        Debug::log(DBG_BLUE, "[INIT]") << "Font Manager Inititialized";
        return true;
    }
    void FontManager::cleanup() {
        Debug::log(debug::DBG_YELLOW, "[CLEANUP]") << "Cleaning up Font Manager";
    }

    void FontManager::registerFont(const std::string& key, const std::string& filename, int fontSize) {
        auto it = mFonts.find(key);
        if (it != mFonts.end()) {
            Debug::error() << "Font Key: " << key << " already registered!";
            return; // return if font already in
        }
        Font* newFont = new Font(filename, fontSize);
        mFonts.insert({key, newFont});
    };

    Font* FontManager::getFont(const std::string& key) {
        auto it = mFonts.find(key);
        if (it == mFonts.end()) {
            Debug::error() << "Font Key: " << key << " not found!";
            return nullptr;
        }
        return it->second;
    }
}

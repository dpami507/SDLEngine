#pragma once
#include <string>
#include <unordered_map>
#include "Font.h"

namespace engine::ui {
    class FontManager : public memory::Tracked
    {
    public:
        bool init();
        void cleanup();

        void registerFont(const std::string& key, const std::string& filename, int fontSize);
        Font* getFont(const std::string& key);
    private:
        std::unordered_map<std::string, Font*> mFonts;
    };
}

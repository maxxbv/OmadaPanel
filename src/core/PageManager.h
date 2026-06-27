#pragma once

enum class Page {
    HOME = 0,
    NETWORK,
    SYSTEM,
    ABOUT
};

class PageManagerClass {
public:
    void begin();
    void next();
    void previous();
    void draw();

private:
    Page currentPage = Page::HOME;
};

extern PageManagerClass PageManager;
#include "PageManager.h"
#include "../ui/home.h"

PageManagerClass PageManager;

void PageManagerClass::begin() {
    currentPage = Page::HOME;
}

void PageManagerClass::next() {
    int page = (int)currentPage + 1;
    if (page > (int)Page::ABOUT) page = 0;
    currentPage = (Page)page;
    draw();
}

void PageManagerClass::previous() {
    int page = (int)currentPage - 1;
    if (page < 0) page = (int)Page::ABOUT;
    currentPage = (Page)page;
    draw();
}

void PageManagerClass::draw() {
    switch (currentPage) {
        case Page::HOME:
            drawHomePage();
            break;

        default:
            drawHomePage();
            break;
    }
}
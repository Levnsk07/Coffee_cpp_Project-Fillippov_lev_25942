#include "Gui_ray.h"
#include <iostream>

// #include "raylib.h"
// #define RAYGUI_IMPLEMENTATION
// #include "raygui.h"

#include <vector>
#include <string>
#include <sstream>
#include <algorithm>

struct Column {
    std::string title;
    float width;
};

static std::vector<std::string> parseFoodRow(int index, Food& f) {
    std::ostringstream oss;
    oss << f;
    std::string raw = oss.str();

    std::string name = raw;
    std::string basePrice = "-";
    std::string discount = "0%";

    size_t colonPos = raw.find(":\t");
    if (colonPos != std::string::npos) {
        name = raw.substr(0, colonPos);
        size_t discWordPos = raw.find(" discount: ", colonPos);
        if (discWordPos != std::string::npos) {
            basePrice = raw.substr(colonPos + 2, discWordPos - (colonPos + 2));
            size_t arrowPos = raw.find(" --> ", discWordPos);
            if (arrowPos != std::string::npos) {
                discount = raw.substr(discWordPos + 11, arrowPos - (discWordPos + 11));
            }
        }
    }

    return {
        std::to_string(index + 1),
        name,
        basePrice,
        discount,
        std::to_string(f.getPrice())
    };
}

static int drawTable(Rectangle bounds,
                     const std::string& title,
                     const std::vector<Column>& cols,
                     const std::vector<std::vector<std::string>>& rows,
                     float& scrollOffset,
                     bool clickable = false) {
    int clickedRow = -1;

    GuiLabel({ bounds.x, bounds.y, bounds.width, 25 }, title.c_str());

    float headerY = bounds.y + 30;
    float headerH = 30.0f;
    float rowH = 28.0f;

    float curX = bounds.x;
    for (const auto& col : cols) {
        DrawRectangleRec({ curX, headerY, col.width, headerH }, GetColor(GuiGetStyle(DEFAULT, BASE_COLOR_NORMAL)));
        DrawRectangleLinesEx({ curX, headerY, col.width, headerH }, 1, GetColor(GuiGetStyle(DEFAULT, BORDER_COLOR_NORMAL)));
        GuiLabel({ curX + 8, headerY, col.width - 10, headerH }, col.title.c_str());
        curX += col.width;
    }

    Rectangle bodyRect = { bounds.x, headerY + headerH, bounds.width, bounds.height - (headerH + 30) };
    DrawRectangleLinesEx(bodyRect, 1, GetColor(GuiGetStyle(DEFAULT, BORDER_COLOR_NORMAL)));

    Vector2 mouse = GetMousePosition();
    if (CheckCollisionPointRec(mouse, bodyRect)) {
        scrollOffset -= GetMouseWheelMove() * rowH;
        float maxScroll = std::max(0.0f, rows.size() * rowH - bodyRect.height);
        if (scrollOffset < 0) scrollOffset = 0;
        if (scrollOffset > maxScroll) scrollOffset = maxScroll;
    }

    BeginScissorMode(static_cast<int>(bodyRect.x), static_cast<int>(bodyRect.y),
                     static_cast<int>(bodyRect.width), static_cast<int>(bodyRect.height));

    for (size_t r = 0; r < rows.size(); ++r) {
        float y = bodyRect.y + r * rowH - scrollOffset;
        if (y + rowH < bodyRect.y || y > bodyRect.y + bodyRect.height) continue;

        Rectangle rowRect = { bodyRect.x, y, bodyRect.width, rowH };
        bool hovered = clickable && CheckCollisionPointRec(mouse, rowRect) && CheckCollisionPointRec(mouse, bodyRect);

        if (hovered) {
            DrawRectangleRec(rowRect, Fade(SKYBLUE, 0.35f));
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                clickedRow = static_cast<int>(r);
            }
        } else if (r % 2 == 1) {
            DrawRectangleRec(rowRect, Fade(LIGHTGRAY, 0.2f));
        }

        float cellX = bodyRect.x;
        for (size_t c = 0; c < cols.size() && c < rows[r].size(); ++c) {
            DrawRectangleLinesEx({ cellX, y, cols[c].width, rowH }, 1, Fade(LIGHTGRAY, 0.5f));
            GuiLabel({ cellX + 8, y, cols[c].width - 10, rowH }, rows[r][c].c_str());
            cellX += cols[c].width;
        }
    }

    EndScissorMode();
    return clickedRow;
}

int Gui_ray::start() {
    const int screenWidth = 800;
    const int screenHeight = 540;

    InitWindow(screenWidth, screenHeight, "Coffee Shop Manager (raygui)");
    // -----------------------------------------------
    #if !defined(_WIN32) && !defined(_WIN64)
        //   InitWindow(screenWidth, screenHeight, "Coffee Shop Manager (raygui)");
        SetTargetFPS(60);

        std::vector<int> codepoints;
        for (int i = 32; i <= 126; ++i) codepoints.push_back(i);
        for (int i = 0x0400; i <= 0x04FF; ++i) codepoints.push_back(i);

        ///!TIP PROBLEM: in any linux diferent file way to fonts + will it work on windows?

    //    Font cyrillicFont = LoadFontEx("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 20, codepoints.data(), codepoints.size());
        Font cyrillicFont = LoadFontEx("/usr/share/fonts/Adwaita/AdwaitaMono-Bold.ttf", 20, codepoints.data(), codepoints.size());
        if (cyrillicFont.texture.id == 0) {
            cyrillicFont = LoadFontEx("/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf", 20, codepoints.data(), codepoints.size());
        }

        if (cyrillicFont.texture.id != 0) {
            SetTextureFilter(cyrillicFont.texture, TEXTURE_FILTER_BILINEAR);
            GuiSetFont(cyrillicFont);
        }

        GuiSetStyle(DEFAULT, TEXT_SIZE, 18);
    #endif
    // -----------------------------------------------
    SetTargetFPS(60);

    GuiSetStyle(DEFAULT, TEXT_SIZE, 16);

    enum class Screen { MENU, ORDERS, ADD_ORDER };
    Screen currentScreen = Screen::MENU;

    float scrollOffset = 0.0f;
    std::vector<Food> cart;
    std::string statusBanner;
    float bannerTimer = 0.0f;

    while (!WindowShouldClose()) {
        if (bannerTimer > 0.0f) {
            bannerTimer -= GetFrameTime();
            if (bannerTimer <= 0.0f) statusBanner.clear();
        }

        BeginDrawing();
        ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));

        if (GuiButton({ 20, 15, 240, 40 }, "Show Menu")) {
            currentScreen = Screen::MENU;
            scrollOffset = 0.0f;
        }
        if (GuiButton({ 280, 15, 240, 40 }, "Show Orders")) {
            currentScreen = Screen::ORDERS;
            scrollOffset = 0.0f;
        }
        if (GuiButton({ 540, 15, 240, 40 }, "Add Order")) {
            currentScreen = Screen::ADD_ORDER;
            scrollOffset = 0.0f;
        }
        if(GuiButton({540,55,240,40}, "Step")){
          std::cout << "step\n";
          currentScreen = Screen::ORDERS;
          orderService.step();
        }


        if (currentScreen == Screen::MENU) {
            auto foodList = foodService.getFoodList();

            
            std::vector<Column> cols = {
                { "#", 50 }, { "Name", 300 }, { "Base Price", 130 }, { "Discount", 130 }, { "Final Price", 150 }
            };
            std::vector<std::vector<std::string>> rows;
            for (size_t i = 0; i < foodList.size(); ++i) {
                rows.push_back(parseFoodRow(static_cast<int>(i), foodList[i]));
            }

            drawTable({ 20, 70, 760, 440 }, "Coffee Shop Menu:", cols, rows, scrollOffset, false);
        }
        else if (currentScreen == Screen::ORDERS) {
            auto orders = orderService.getOrders();
            std::vector<Column> cols = {
                { "Order ID", 100 }, { "Status", 140 }, { "Items", 400 }, { "Total", 120 }
            };
            std::vector<std::vector<std::string>> rows;
            for (auto& o : orders) {
                if (o.getStatus() == 0) continue;

                int totalPrice = 0;
                std::string foodsStr;
                for (auto& f : o.getFoods()) {
                    totalPrice += f.getPrice();
                    foodsStr += f.shortPrint() + ", ";
                }
                if (!foodsStr.empty()) foodsStr.erase(foodsStr.size() - 2);

                std::vector<std::string> row = {
                    std::string("#") + std::to_string(o.getID()),
                    o.getStatusString(),
                    foodsStr,
                    std::to_string(totalPrice)
                };
                rows.push_back(row);
            }

            drawTable({ 20, 70, 760, 440 }, "Current Orders:", cols, rows, scrollOffset, false);
        }
        else if (currentScreen == Screen::ADD_ORDER) {
            auto foodList = foodService.getFoodList();
            std::vector<Column> cols = {
                { "#", 50 }, { "Name", 300 }, { "Base Price", 130 }, { "Discount", 130 }, { "Final Price", 150 }
            };
            std::vector<std::vector<std::string>> rows;
            for (size_t i = 0; i < foodList.size(); ++i) {
                rows.push_back(parseFoodRow(static_cast<int>(i), foodList[i]));
            }

            int totalCartSum = 0;
            for (auto& item : cart) totalCartSum += item.getPrice();

            std::string title = "Click a row to add item | Cart: " + std::to_string(cart.size()) +
                                " items (Sum: " + std::to_string(totalCartSum) + ")";

            int clicked = drawTable({ 20, 70, 760, 380 }, title, cols, rows, scrollOffset, true);
            if (clicked >= 0 && clicked < static_cast<int>(foodList.size())) {
                cart.push_back(foodList[clicked]);
                statusBanner = "Added: " + foodList[clicked].shortPrint();
                bannerTimer = 2.0f;
            }

            std::string createBtnText = "Create Order (" + std::to_string(cart.size()) + ")";
            if (GuiButton({ 20, 465, 370, 45 }, createBtnText.c_str())) {
                if (cart.empty()) {
                    statusBanner = "Cart is empty! Click on items above first.";
                    bannerTimer = 2.5f;
                } else {
                    orderService.makeNewOrder(cart);
                    cart.clear();
                    statusBanner = "Order created successfully!";
                    bannerTimer = 2.5f;
                    currentScreen = Screen::ORDERS;
                    scrollOffset = 0.0f;
                }
            }

            if (GuiButton({ 410, 465, 370, 45 }, "Clear Cart")) {
                cart.clear();
                statusBanner = "Cart cleared.";
                bannerTimer = 1.5f;
            }
        }

        if (!statusBanner.empty()) {
            GuiStatusBar({ 20, 515, 760, 20 }, statusBanner.c_str());
        }

        EndDrawing();
    }
    // ----------------------------------------------------

    if (cyrillicFont.texture.id != 0) {
        UnloadFont(cyrillicFont);
    }
    CloseWindow();
    return 0;


    // ----------------------------------------------------

    CloseWindow();
    return 0;
}

std::unique_ptr<I_View> create_view() {
    return std::make_unique<Gui_ray>();
}

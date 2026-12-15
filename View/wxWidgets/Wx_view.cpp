#include "Wx_view.h"

#include <wx/wx.h>
#include <wx/listbox.h>
#include <vector>
#include <string>
#include <functional>
#include <sstream>

// Описание кнопки для универсального рендера
struct ActionBtn {
    wxString label;
    std::function<void()> callback;
};

// Главное окно приложения
class MainFrame : public wxFrame {
private:
    FoodService& foodService;
    OrderService& orderService;

    wxPanel* mainPanel;
    wxBoxSizer* rootSizer;
    wxPanel* contentPanel;

public:
    MainFrame(FoodService& fs, OrderService& os)
        : wxFrame(nullptr, wxID_ANY, "Coffee Shop Manager", wxDefaultPosition, wxSize(650, 480)),
          foodService(fs), orderService(os) {

        mainPanel = new wxPanel(this);
        rootSizer = new wxBoxSizer(wxVERTICAL);

        // Верхняя панель навигации с 3 основными кнопками
        wxBoxSizer* navSizer = new wxBoxSizer(wxHORIZONTAL);
        auto* btnShowMenu = new wxButton(mainPanel, wxID_ANY, "Show Menu");
        auto* btnShowOrders = new wxButton(mainPanel, wxID_ANY, "Show Orders");
        auto* btnAddOrder = new wxButton(mainPanel, wxID_ANY, "Add Order");

        navSizer->Add(btnShowMenu, 1, wxALL | wxEXPAND, 5);
        navSizer->Add(btnShowOrders, 1, wxALL | wxEXPAND, 5);
        navSizer->Add(btnAddOrder, 1, wxALL | wxEXPAND, 5);

        rootSizer->Add(navSizer, 0, wxEXPAND | wxALL, 5);

        // Контейнер для меняющегося содержимого
        contentPanel = new wxPanel(mainPanel);
        rootSizer->Add(contentPanel, 1, wxEXPAND | wxALL, 5);

        mainPanel->SetSizer(rootSizer);

        // Безопасная привязка событий навигации через CallAfter
        btnShowMenu->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) {
            CallAfter([this]() { showMenu(); });
        });
        btnShowOrders->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) {
            CallAfter([this]() { showOrders(); });
        });
        btnAddOrder->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) {
            CallAfter([this]() { addOrder(); });
        });

        // При старте показываем меню
        showMenu();
    }

    /**
     * Универсальная функция отрисовки экрана.
     * Выводит заголовок, список элементов (с опцией двойного клика) и нижние кнопки.
     */
    void renderScreen(const wxString& title,
                      const std::vector<wxString>& items,
                      const std::vector<ActionBtn>& buttons = {},
                      std::function<void(int)> onDoubleClick = nullptr) {

        contentPanel->DestroyChildren();
        auto* sizer = new wxBoxSizer(wxVERTICAL);

        // Заголовок экрана
        auto* titleText = new wxStaticText(contentPanel, wxID_ANY, title);
        wxFont font = titleText->GetFont();
        font.SetPointSize(12);
        font.SetWeight(wxFONTWEIGHT_BOLD);
        titleText->SetFont(font);
        sizer->Add(titleText, 0, wxALL, 5);

        // Список элементов
        auto* listBox = new wxListBox(contentPanel, wxID_ANY);
        for (const auto& item : items) {
            listBox->Append(item);
        }
        sizer->Add(listBox, 1, wxEXPAND | wxALL, 5);

        // Обработка выбора элемента двойным кликом
        if (onDoubleClick) {
            listBox->Bind(wxEVT_LISTBOX_DCLICK, [listBox, onDoubleClick](wxCommandEvent&) {
                int sel = listBox->GetSelection();
                if (sel != wxNOT_FOUND) {
                    onDoubleClick(sel);
                }
            });
        }

        // Панель дополнительных кнопок
        if (!buttons.empty()) {
            auto* btnSizer = new wxBoxSizer(wxHORIZONTAL);
            for (const auto& b : buttons) {
                auto* btn = new wxButton(contentPanel, wxID_ANY, b.label);
                auto cb = b.callback;
                btn->Bind(wxEVT_BUTTON, [cb](wxCommandEvent&) { cb(); });
                btnSizer->Add(btn, 1, wxALL | wxEXPAND, 5);
            }
            sizer->Add(btnSizer, 0, wxEXPAND);
        }

        contentPanel->SetSizer(sizer, true);
        contentPanel->Layout();
        mainPanel->Layout();
    }

    // 1. Отображение меню
    void showMenu() {
        std::vector<Food> foodList = foodService.getFoodList();
        std::vector<wxString> displayItems;

        for (const auto& f : foodList) {
            std::ostringstream oss;
            oss << f;
            displayItems.push_back(wxString::FromUTF8(oss.str()));
        }

        renderScreen(wxString::FromUTF8("Меню кофейни:"), displayItems);
    }

    // 2. Отображение всех заказов и еды в них
    void showOrders() {
        std::vector<Order> orders = orderService.getOrders();
        std::vector<wxString> displayItems;

        for (auto& o : orders) {
            if (o.getStatus() == 0) continue;

            int totalPrice = 0;
            std::string foodsStr;
            for (auto& f : o.getFoods()) {
                totalPrice += f.getPrice();
                foodsStr += f.shortPrint() + ", ";
            }
            if (!foodsStr.empty()) {
                foodsStr.erase(foodsStr.size() - 2);
            }

            wxString line = wxString::FromUTF8("Заказ #") + std::to_string(o.getID()) +
                            " [" + wxString::FromUTF8(o.getStatusString()) + "]: " +
                            wxString::FromUTF8(foodsStr) +
                            wxString::FromUTF8(" | Итого: ") + std::to_string(totalPrice);

            displayItems.push_back(line);
        }

        renderScreen(wxString::FromUTF8("Текущие заказы:"), displayItems);
    }

    // 3. Создание нового заказа
    void addOrder() {
        auto availableFood = std::make_shared<std::vector<Food>>(foodService.getFoodList());
        auto cart = std::make_shared<std::vector<Food>>();

        auto refreshScreen = std::make_shared<std::function<void()>>();
        *refreshScreen = [this, availableFood, cart, refreshScreen]() {
            std::vector<wxString> displayItems;
            for (auto& f : *availableFood) {
                displayItems.push_back(wxString::FromUTF8(f.shortPrint()));
            }

            int currentSum = 0;
            for (auto& item : *cart) {
                currentSum += item.getPrice();
            }

            wxString title = wxString::FromUTF8("Двойной клик добавит в заказ (Позиций: ") +
                             std::to_string(cart->size()) +
                             wxString::FromUTF8(" | Сумма: ") +
                             std::to_string(currentSum) + "):";

            std::vector<ActionBtn> actions = {
                {
                    wxString::FromUTF8("Создать заказ (") + std::to_string(cart->size()) + ")",
                    [this, cart]() {
                        if (cart->empty()) {
                            wxMessageBox(
                                wxString::FromUTF8("Сначала добавьте хотя бы один продукт двойным кликом!"),
                                wxString::FromUTF8("Пустой заказ"),
                                wxICON_WARNING
                            );
                            return;
                        }
                        orderService.makeNewOrder(*cart);
                        wxMessageBox(
                            wxString::FromUTF8("Заказ успешно оформлен!"),
                            wxString::FromUTF8("Успех"),
                            wxICON_INFORMATION
                        );
                        CallAfter([this]() { showOrders(); });
                    }
                },
                {
                    wxString::FromUTF8("Очистить выбор"),
                    [this, cart, refreshScreen]() {
                        cart->clear();
                        CallAfter([refreshScreen]() { (*refreshScreen)(); });
                    }
                }
            };

            renderScreen(title, displayItems, actions, [this, availableFood, cart, refreshScreen](int index) {
                cart->push_back((*availableFood)[index]);
                CallAfter([refreshScreen]() { (*refreshScreen)(); });
            });
        };

        (*refreshScreen)();
    }
};

// Класс приложения wxWidgets
class CoffeeApp : public wxApp {
private:
    FoodService& fs;
    OrderService& os;

public:
    CoffeeApp(FoodService& f, OrderService& o) : fs(f), os(o) {}

    bool OnInit() override {
        auto* frame = new MainFrame(fs, os);
        frame->Show(true);
        return true;
    }
};

int Wx_view::start() {
    int argc = 0;
    char** argv = nullptr;

    wxApp::SetInstance(new CoffeeApp(foodService, orderService));
    if (!wxEntryStart(argc, argv)) {
        return -1;
    }

    if (wxTheApp->CallOnInit()) {
        wxTheApp->OnRun();
    }

    wxEntryCleanup();
    return 0;
}

std::unique_ptr<I_View> create_view() {
    return std::make_unique<Wx_view>();
}

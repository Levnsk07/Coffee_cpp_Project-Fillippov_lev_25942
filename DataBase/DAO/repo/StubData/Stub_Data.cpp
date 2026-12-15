//
// Created by leo on 29.11.2026.
//

#include "Stub_Data.h"


std::unique_ptr<DAO> create_DB() {
    return std::make_unique<Stub_Data>();
}


std::vector<Order> orderList;
int maxID = 1;

std::vector<Food> foods = {
    Food(1, "Капучино 300 мл", 220.0, 0),
    Food(2, "Латте Карамель", 260.0, 10),
    Food(3, "Круассан с шоколадом", 180.0, 15),
//    Food(4, "Чизкейк Нью-Йорк", 310.0, 0),
    Food(4, "что", 400.0, 50)
};

std::vector<Food> Stub_Data::getFoodList() {
    return foods;
}

std::vector<Order> Stub_Data::getOrders() {
    return orderList;
}

int Stub_Data::makeNewOrder(std::vector<Food> foodList) {
    orderList.push_back(Order(maxID++, foodList));
    return 1;
}
int Stub_Data::orderStep(int ID) {
    orderList[ID].nextStatus();
    return 1;
}

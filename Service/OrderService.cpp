//
// Created by leo on 23.11.2026.
//

#include "OrderService.h"

// std::vector<Order> orderList;
// int maxID = 1;
//
//
// int OrderService::makeNewOrder(std::vector<Food> foodList) {
//     orderList.push_back(Order(maxID++, foodList));
//     return 1;
// }
//
// std::vector<Order> OrderService::getOrders() {
//     return orderList;
// }

int OrderService::makeNewOrder(std::vector<Food> foodList) {
    return dao->makeNewOrder(foodList);
}

std::vector<Order> OrderService::getOrders() {
    return dao->getOrders();
}

#include <random>

int getRand(int maxID) {
    if (maxID <= 0) {
        return 0;
    }
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0, maxID - 1);
    return dist(gen);
}


#include <iostream>

int OrderService::step() {
    int size = dao->getOrders().size();
    if (size == 0) return 0;
    std::cout << size << '\n';
    size = (dao->getOrders())[getRand(size)].getID();
    std::cout << size << '\n';

    dao->orderStep(size);

    return 1;
}

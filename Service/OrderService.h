//
// Created by leo on 23.11.2026.
//

#ifndef COFFEE_CPP_PROJECT_V1_ORDERSERVICE_H
#define COFFEE_CPP_PROJECT_V1_ORDERSERVICE_H
#include <vector>

#include "DAO.h"
#include "Food.h"
#include "Order.h"


class OrderService {
private:
    std::unique_ptr<DAO> dao;

    public:
    OrderService() : dao(create_DB()){}
    int makeNewOrder(std::vector<Food> foodList);

    std::vector<Order> getOrders();

    int step();
};


#endif //COFFEE_CPP_PROJECT_V1_ORDERSERVICE_H

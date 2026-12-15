//
// Created by leo on 29.11.2026.
//

#ifndef COFFEE_CPP_PROJECT_V1_STUB_DATA_H
#define COFFEE_CPP_PROJECT_V1_STUB_DATA_H
#include "DAO.h"


class Stub_Data : public DAO{
public:
    Stub_Data() = default;
    ~Stub_Data() override = default;

    std::vector<Food> getFoodList() override;

    std::vector<Order> getOrders() override;

    int makeNewOrder(std::vector<Food> foodList) override;

    std::unique_ptr<Stub_Data> create_DB();

    int orderStep(int ID) override;


};


#endif //COFFEE_CPP_PROJECT_V1_TUB_DATA_H

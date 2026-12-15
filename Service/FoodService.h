//
// Created by leo on 22.11.2026.
//

#ifndef COFFEE_CPP_PROJECT_V1_FOODSERVICE_H
#define COFFEE_CPP_PROJECT_V1_FOODSERVICE_H
#include <list>

#include <Food.h>
#include <vector>

#include "DAO.h"


class FoodService {
private:
    std::unique_ptr<DAO> dao;

    public:
    // FoodService() = default;

    FoodService() : dao(create_DB()) {}
    std::vector<Food> getFoodList();
};


#endif //COFFEE_CPP_PROJECT_V1_FOODSERVICE_H
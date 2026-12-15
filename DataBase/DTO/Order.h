//
// Created by leo on 22.11.2026.
//

#ifndef COFFEE_CPP_PROJECT_V1_ORDER_H
#define COFFEE_CPP_PROJECT_V1_ORDER_H

#include <Food.h>
#include <list>
#include <vector>

class Order {
private:
    int ID;
    std::vector<Food> foods;

    int status;
    inline static const std::string statusName[] = {
        "remove",
        "in Queue",
        "in progress",
        "Done"
    };

public:
    Order(int id, const std::vector<Food> &foods) : ID(id), foods(foods), status(1) {
    }
    Order(int id, const std::vector<Food> &foods, int status) : ID(id), foods(foods), status(status) {
    }

    int getStatus() {
        return status;
    }

   std::string getStatusString() {
        return statusName[status];
    }

    // 0- remove
    // 1- in Queue
    // 2- in progress
    // 3- Done
    // 1-> 2 -> 3 -> 0
    void nextStatus() {
        if(status == 0) {status = 0;
        return;}
        status++;
        if (status > 3) status = 0;
    }

    std::vector<Food> getFoods() {
        return foods;
    }

    int getID() {
        return ID;
    }
};


#endif //COFFEE_CPP_PROJECT_V1_ORDER_H

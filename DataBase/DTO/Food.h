//
// Created by leo on 22.11.2026.
//

#ifndef COFFEE_CPP_PROJECT_V1_FOOD_H
#define COFFEE_CPP_PROJECT_V1_FOOD_H
#include <string>
#pragma once
#include <ostream>

class Food {
private:
    int ID;
    std::string name;
    double price;
    int discount;

public:
    Food(int id, const std::string &name, double price, int discount) : ID(id), name(name), price(price),
                                                                        discount(discount) {
    }

    friend std::ostream &operator<<(std::ostream &os, const Food &food) {
        os
                // << food.ID << ") \""
                << food.name << "\":\t"
                << food.price << " discount: " << food.discount << "% --> "
                << food.price - (food.discount / 100.0) * food.price;
        return os;
    }

    int getPrice() {
        return (price - (discount / 100.0) * price);
    }

    std::string shortPrint() {
        return name + " " + std::to_string(int(price - (discount / 100.0) * price));
    }

    int getId() const {
        return ID;
    }

    std::string getName() const {
        return name;
    }

    double getPrice() const {
        return price;
    }

    int getDiscount() const {
        return discount;
    }
};


#endif //COFFEE_CPP_PROJECT_V1_FOOD_H

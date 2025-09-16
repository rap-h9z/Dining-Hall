#ifndef SHOPPINGCART_H_INCLUDED
#define SHOPPINGCART_H_INCLUDED
#include <iostream>
#include "reservation.h"
#include  "transaction.h"
#include "student.h"
#include "json.hpp"
using namespace std;
using json = nlohmann::json;

class Shoppingcart
{
    vector<Reservation> _reservations;

    public:
    Shoppingcart() = default;
    Transaction confirm(float total,Student &student);
    void addreservation(vector<Reservation> reservation,Student &student);
    void removereservation(int ID,Student &student);
    void viewshoppingcartitems(Student *stu);
    void clear();
    void setreservations(const vector<Reservation>& reservations) { _reservations = reservations;}
    vector<Reservation> getreservations()const{return _reservations;}
};

namespace nlohmann {
    template <>
    struct adl_serializer<Shoppingcart> {
        static void to_json(json& j, const Shoppingcart& cart) {
            j =cart.getreservations();
        }

        static void from_json(const json& j, Shoppingcart& cart) {
            cart.clear();
            vector<Reservation> item;
            for(int i=0;i<j.size();++i){
                item.push_back(j[i].get<Reservation>());
            }
            cart.setreservations(item);
        }
    };
}
#endif

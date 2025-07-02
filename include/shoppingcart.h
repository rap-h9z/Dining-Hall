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
    Transaction confirm(Student &student);
    void addreservation(Reservation reservation,Student &student);
    void removereservation(int ID,Student &student);
    void viewshoppingcartitems();
    void clear();
    void setreservations(const vector<Reservation>& reservations) { _reservations = reservations;}
    vector<Reservation> getreservations()const{return _reservations;}
};

namespace nlohmann {
    template <>
    struct adl_serializer<Shoppingcart> {
        static void to_json(json& j, const Shoppingcart& cart) {
            j = json{{"reservations", cart.getreservations()}};
        }

        static void from_json(const json& j, Shoppingcart& cart) {
            vector<Reservation> temp;
            j.at("reservations").get_to(temp);
            cart.setreservations(temp);
        }
    };
}
#endif

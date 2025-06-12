#ifndef RESERVATION_H_INCLUDED
#define RESERVATION_H_INCLUDED
#include <string.h>
#include <iostream>
#include "dininghall.h"
#include "meal.h"
#include "json.hpp"
using namespace std;
using json=nlohmann::json;

enum RStatus{Success,Cancelled,Failed,Not_Paid};

class Reservation
{
    int _reservation_id;
    DiningHall *_dHall;
    Meal *_meal;
    RStatus _rstatus;
    time_t _created_at;
    public:
    Reservation(int reservatinid=1,RStatus rstatus=Failed,time_t createtime=time(nullptr),DiningHall *dininghall=nullptr,Meal *meal=nullptr);
    void print()const;
    bool cancel();

    //setters()
    void setreserveid(int reservationid){_reservation_id=reservationid;}
    void setdininghall(DiningHall dhall){_dHall=&dhall;}
    void setmeal(Meal meal){_meal=&meal;}
    void setrstatus(RStatus rstatus){_rstatus=rstatus;}
    void setcareatedat(time_t createdat)
    {
        _created_at=((createdat>=0)?createdat:0);
    }

    //getters()
    int getreserveid()const{return _reservation_id;}
    DiningHall getdininghall()const{return *_dHall;}
    Meal getmeal()const{return *_meal;}
    RStatus getrstatus()const{return _rstatus;}
    time_t getcreatedat()const{return _created_at;}
};

namespace nlohmann {
    template <>
    struct adl_serializer<Reservation> {
        static void to_json(json& j, const Reservation& r) {
            j = json{{"reservation"},
                     {"reservation_id", r.getreserveid()},
                     {"dining_hall", r.getdininghall().getname()},
                     {"meal", r.getmeal().getname()},
                     {"status", r.getrstatus()},
                     {"created_at", r.getcreatedat()}};
        }

        static void from_json(const json& j, Reservation& r) {
            r.setreserveid(j.at("reservation_id").get<int>());
            r.setdininghall(DiningHall(j.at("dining_hall").get<string>()));
            r.setmeal(Meal(j.at("meal").get<string>()));
            r.setrstatus(static_cast<RStatus>(j.at("status").get<int>()));
            r.setcareatedat(j.at("created_at").get<time_t>());
        }
    };
}
#endif
#ifndef MEAL_H
#define MEAL_H
#include <iostream>
#include <string.h>
#include <vector>
#include "json.hpp"
using namespace std;
enum MealT{Breakfast,Lunch,Dinner};
enum ReserveDay{Saturday,Sunday,Monday,Tuesday,Wednesday};
NLOHMANN_JSON_SERIALIZE_ENUM(MealT, {
    {Breakfast, "Breakfast"},
    {Lunch, "Lunch"},
    {Dinner, "Dinner"}
})

NLOHMANN_JSON_SERIALIZE_ENUM(ReserveDay, {
    {Saturday, "Saturday"},
    {Sunday, "Sunday"},
    {Monday, "Monday"},
    {Tuesday, "Tuesday"},
    {Wednesday, "Wednesday"},
})
class Meal
{
    int _meal_id;
    string _name;
    float _price;
    MealT _meal_type;
    vector<string> _side_items;
    bool _is_active;
    ReserveDay _reserveday;
    public:
    Meal(string name=" ",MealT mealtype=Lunch,float price=0.00,int mealid=0,bool isactive=0,ReserveDay reserveday=Saturday);
    void print()const;
    void update_price(float new_price);
    void add_side_item(string item);
    bool isactive();

    //setters()
    void setmealid(int mealid)
    {
        _meal_id=((mealid>0)?mealid:0);
    }
    void setname(string name){_name=name;}
    void setprice(float price)
    {
        _price=((price>=0)?price:0);
    }
    void setmealtype(MealT mealtype){_meal_type=mealtype;}
    void setsideitems(vector<string> sideitem){_side_items=sideitem;}
    void setreserveday(ReserveDay reserveday){_reserveday=reserveday;}
    void setisactive(bool isactive){_is_active=isactive;}

    //getters()
    int getmealid()const{return _meal_id;}
    string getname()const{return _name;}
    float getprice()const{return _price;}
    MealT getmealtype()const{return _meal_type;}
    vector<string> getsideitems()const{return _side_items;}
    ReserveDay getreserveday()const{return _reserveday;}
    bool getisactive()const{return _is_active;}
};
namespace nlohmann
{
    template<>
    struct adl_serializer<Meal>
    {
        
         static void to_json(json& j, const Meal& m)
        {
            j = json{
                {"day",m.getreserveday()},
                {"meal_type", m.getmealtype()},
                {"name", m.getname()},
                {"side_item",m.getsideitems()},
                {"price",m.getprice()},
                {"meal_id", m.getmealid()},
                {"is_active", m.getisactive()}
            };
        }

        static void from_json(const json& j, Meal& m)
        {
            m.setreserveday(j.at("day").get<ReserveDay>());
            m.setmealtype(j.at("meal_type").get<MealT>());
            m.setname(j.at("name").get<string>());
            m.setsideitems(j.at("side_item").get<vector<string>>());
            m.setprice(j.at("price").get<float>());
            m.setmealid(j.at("meal_id").get<int>());
            m.setisactive(j.at("is_active").get<bool>());
        }
    };
}
#endif
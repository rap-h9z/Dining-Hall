#ifndef DINING_HALL_H_INCLUDED
#define DINING_HALL_H_INCLUDED
#include <iostream>
#include <string.h>
#include <vector>
using namespace std;
class DiningHall
{
    int _hall_id;
    string _name;
    string _address;
    int _capacity;
    public:
    DiningHall(string name=" ",string add=" ",int capacity=200,int hallid=0);
    void print()const;

    //setters()
    void sethallid(int hallid)
    {
        _hall_id=(hallid>=0&&hallid<11)?hallid:0;
    }
    void setname(string name){_name=name;}
    void setadd(string add){_address=add;}
    void setcapacity(int capacity)
    {
        _capacity=(capacity>=0)?capacity:0;
    }

    //getters()
    int gethallid()const{return _hall_id;}
    string getname()const{return _name;}
    string getadd()const{return _address;}
    int getcapacity()const{return _capacity;}
};
namespace nlohmann
{   
    template<>
    struct adl_serializer<DiningHall>
    {
         static void to_json(json& j, const DiningHall& d)
        {
            adl_serializer<DiningHall>::to_json(j, static_cast<const DiningHall&>(d));
            j = json{{"name", d.getname()},
                     {"hall_ID", d.gethallid()},
                     {"capacity", d.getcapacity()},
                     {"address",d.getadd()},
                    };
        }

        static void from_json(const json& j, DiningHall& d)
        {
            adl_serializer<DiningHall>::from_json(j, static_cast<DiningHall&>(d));
            d.setname(j.at("name").get<string>());
            d.sethallid(j.at("hall_ID").get<int>());
            d.setcapacity(j.at("capacity").get<int>());
            d.setadd(j.at("address").get<string>());
        }
    };
}
#endif
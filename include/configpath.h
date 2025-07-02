#ifndef CONFIG_PATH_H_INCLUDED
#define CONFIG_PATH_H_INCLUDED
#include<iostream>
#include "filesystem"
#include"student.h"
using namespace std;
namespace fs=std::filesystem;

class ConfigPaths
{
    fs::path Config;
    fs::path Json;
    fs::path Txt;
    fs::path Csv;
    fs::path j_student;
    fs::path j_meals;
    fs::path j_dininghalls;
    fs::path j_admin;
    fs::path t_log;
    fs::path log_students;
    fs::path log_admin;
    ConfigPaths();
    public:
    
    fs::path getmeal()const{return j_meals;}
    fs::path gethall()const{return j_dininghalls;}
    fs::path getc_student()const{return Csv;}
    static ConfigPaths& instance();
    fs::path j_reservations(Student* = nullptr);
    fs::path j_transactions(Student* = nullptr);
    fs::path j_shoppingcart(Student* = nullptr);
    fs::path adminpath(Admin* =nullptr);
};
#endif
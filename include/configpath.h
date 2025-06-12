#ifndef CONFIG_PATH_H_INCLUDED
#define CONFIG_PATH_H_INCLUDED
#include<iostream>
#include "filesystem"
#include"student.h"
using namespace std;
namespace fs=std::filesystem;

class ConfigPaths
{
    fs::path base_path;
    fs::path d_config;
    fs::path c_students;
    fs::path d_foodservice;
    fs::path d_sessions;
    fs::path j_admin_config;
    fs::path j_ConfigPaths;
    fs::path j_meals;
    fs::path j_dininghalls;
    fs::path d_student_sessions;
    fs::path d_admin_sessions;
    fs::path j_foodservice_ids;
    fs::path l_students_log_file;
    fs::path l_admins_log_file;
    fs::path d_logs;
    fs::path t_student_transactions;
    ConfigPaths();
    public:

    fs::path getc_student()const{return c_students;}
    static ConfigPaths& instance();
    fs::path j_reservations(Student* = nullptr);
};
#endif
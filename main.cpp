#include <iostream>
#include <fstream>
#include <filesystem>
#include <algorithm>
#include <sstream>
#include "include/student.h"
#include "include/reservation.h"
#include "include/meal.h"
#include "include/dininghall.h"
#include "include/admin.h"
#include "include/panel.h"
#include "include/storage.h"
#include "include/user.h"
#include "include/shoppingcart.h"
#include "include/transaction.h"
#include "include/session.h"
#include "bcrypt/BCrypt.hpp"
#include "include/json.hpp"
#include "include/adminpanel.h"
#include "include/configpath.h"
using namespace std;
using json=nlohmann::json;
namespace fs=std::filesystem;

//user
User::User(int userid,string name,string lastname,string hashedpass)
{
    setuserid(userid);
    setname(name);
    setlastname(lastname);
    sethashedpass(hashedpass);
}
void User::print()const
{
 cout<<"\nUser ID:"<<User::getuserid()<<"\nFull Name:"<<User::getname()<<" "<<getlastname()
 <<"\nHashed password: "<<gethashedpass();
}

void User::getType()
{cout<<"User";}

void User::setPassword(string password)
{
    string hash = BCrypt::generateHash(password);
    sethashedpass(hash);
}
bool User::checkPassword(string password)
{
    return BCrypt::validatePassword(password, gethashedpass());
}

//student
Student:: Student(int userid,string name,string lastname,string hashedpass,string studentid,string email,string phone,float balance,bool active)
:User(userid,name,lastname,hashedpass)
{
   _student_id=studentid;
   _email=email;
   _balance=balance;
   _is_active=active;
   _phone=phone;
}
void Student::print()const
{
    cout<<"\n---Student info---";
    User::print();
    cout<<"\nPhone: "<<getphone()<<"\nEmail: "<<getemail()<<"\nBalance: "<<getbalance()<<"\tStatus: ";
    if(getactive())
       cout<<"Active";
    else
        cout<<"Inactive"; 
}
void Student::reserve_meal(Meal food)
{

        Reservation reserve;
        reserve.setmeal(food);
       //reserve.setdininghall();
        reserve.setreserveid(rand() % 1000000);
        reserve.setrstatus(Success);
        reserve.setcareatedat(time(nullptr));
}
bool Student:: cancel_reservation(Reservation reserve)
{
     char ans;
     if(reserve.getrstatus()==Success){
     cout<<"\nAre you sure you want to cancel? Y/N";
     cin>>ans;
     if (ans=='y'||ans=='Y')
     {
        reserve.setrstatus(Cancelled);
        _balance+=reserve.getmeal().getprice();
        return true;
     }
    }
    return false; 
}
bool Student::isactive()
{
    return _is_active;
}
void Student::activated()
{
    _is_active=true;
}
void Student::deavtivated()
{
    _is_active=false;
}
void Student::getType()
{
    _t=student;
}

//admin
Admin::Admin(User user):User(user){}

void Admin::print()const
{
    cout<<"\n---Admin Info---";
    User::print();
}
void Admin::getType()
{
    _t=admin;
}
//reservation

Reservation::Reservation(int reservatinid,RStatus rstatus,time_t createtime,DiningHall *dininghall,Meal *meal)
{
    setreserveid(reservatinid);
    setrstatus(rstatus);
    setcareatedat(createtime);
    setdininghall(*dininghall);
    setmeal(*meal);
}
void Reservation::print()const
{
    _meal->print();
    cout<<"\nTime:"<<getcreatedat();
    cout<<"\nReservation ID: "<<getreserveid()<<"\tReservation status: "<<getrstatus()
    <<"\nDining Hall: ";
    _dHall->print();
}
bool Reservation::cancel()
{
    setrstatus(Cancelled);
    cout<<"Reservation cancelled.";
    return true;
}

//meal
Meal::Meal(string name,MealT mealtype,float price,int mealid,bool isactive,ReserveDay reserveday)
{
    setname(name);
    setmealtype(mealtype);
    setprice(price);
    setmealid(mealid);
    setisactive(isactive);
    setreserveday(reserveday);
}
void Meal::print()const
{
    cout<<"\n▶︎Day: "<<getreserveday()<<"\tMeal type: "<<getmealtype()<<"\tMeal name: "<<getname()<<"\nSide items: ";
    for (const string& item : _side_items) {
        cout << item << ",";
    }
     
    cout<<"\nPrice: "<<getprice()<<"\tMeal ID: "<<getmealid();
}

void Meal::update_price(float new_price)
{
    setprice(new_price);
    cout<<"Price Updated.";
}
void Meal::add_side_item(string item)
{   
    for (const string &sideitems:_side_items)
        if (sideitems==item)
           {cout<<"You already have it!";}
    
    _side_items.push_back(item);
}

//dininghall

DiningHall::DiningHall(string name,string add,int capacity,int hallid)
{
    setname(name);
    setadd(add);
    setcapacity(capacity);
    sethallid(hallid);
}
void DiningHall::print()const
{
    cout<<"Dining Hall name: "<<getname()<<gethallid()<<"\tCapacity: "<<getcapacity()<<"\nAddress: "<<getadd();
}

//panel
Panel::Panel(Student* student, Shoppingcart* cart) {
    _student = student;
    _shoppingcart = cart;
}
void Panel::action(int act)
{
    switch (act)
    {
    case 1:
        showStudentInfo();
        break;
    case 2:
        
        break;
    case 3:
        viewReservations();
        break;
    case 4:
        checkBalance();
        break;
    case 5:
        increaseBalance();
        break;
    case 6:
        
        break;
    case 7:
        exit();    
    default:
        break;
    }
}
void Panel::showmenu()
{
    cout<<"\n---student Panel 👩🏻‍💼---"
        <<"\n1.My info"
        <<"\n2.Meal reservation 🍽️"
        <<"\n3.My reservations✅"
        <<"\n4.My balance💶"
        <<"\n5.Add credit💰"
        <<"\n6.Transaction history📁"
        <<"\n7.exit👋🏻";
}
void Panel::showStudentInfo()
{
   _student->print();
}
void Panel::checkBalance()
{
    cout<<"\nYour Balance: "<<_student->getbalance();
}
void Panel::viewReservations()
{
    vector<Reservation> reservations = _student->getreserves();
    cout<<"\n---Reservations---";

    if(_student->getreserves().empty()){
       cout<<"\nNo reservations.";}

    for (unsigned long i = 0; i < reservations.size(); ++i) {
        reservations[i].print();}

}
void Panel::addToShoppingCart()
{
    int mealID;
    cout << "Enter the Meal ID to reserve: ";
    cin >> mealID;

    vector<Meal>::iterator meal = Storage::instance().findMeal(mealID);
    if (meal == Storage::instance().getallmeals().end()) {
        cout << "Meal not found." << endl;
        return;
    }

    Reservation reservation;
    reservation.setmeal(*meal);
    //reservation.setdininghall();
    reservation.setreserveid(rand() % 1000000);
    reservation.setrstatus(Not_Paid);
    reservation.setcareatedat(time(nullptr));

    _shoppingcart->addreservation(reservation,*_student);
}
void Panel::confirmShoppingCart()
{
    _shoppingcart->confirm(*_student);
}
void Panel::removeShoppingCartItem()
{
    int ID;
    cout<<"Enter the reservation ID :";
    cin>>ID;
    _shoppingcart->removereservation(ID,*_student);
     cout<<"Successfully Removed";
}
void Panel::increaseBalance()
{float amount;
    cout<<"Enter the deposit amount: ";
    cin>>amount;
    _student->setbalance(_student->getbalance()+amount);
    cout<<"your balance increased succesfully"<<"\nBalance:"<<_student->getbalance();
    amount=_student->getbalance();

    Transaction t{rand() % 1000000,                         
        "TRK" + to_string(rand() % 10000000),
        amount,
        TransactionE::TransactionType::Transfer,
        TransactionE::TransactionStatus::Completed,
        time(nullptr)
    };

    fs::path transactionpath=ConfigPaths::instance().j_transactions(_student);
    json all_transactions = json::array();
    if (fs::exists(transactionpath))
    {
        ifstream read(transactionpath);
        try {
            read >> all_transactions;
        } catch (...) {
            all_transactions = json::array();
        }
        read.close();
    }
    all_transactions.push_back(t);

    ofstream writetransaction (transactionpath);
    if(!writetransaction.is_open())
       cout<<"Unable to open the file for save transaction history.";
    else
        writetransaction<<all_transactions.dump(4);
    writetransaction.close();    

}

void Panel::viewRecentTransactions()
{
    fs::path viewtran=ConfigPaths::instance().j_transactions(_student);
    if(!fs::exists(viewtran)){
        cout<<"Nothing to show.";
        return;}
    ifstream read (viewtran);
    if(!read.is_open()){
       cout<<"Unable to open file to read transactions.";
       return;}
    json all_transactions;
    try {
        read>>all_transactions;
    } catch (...) {
        cout << "Failed to parse transaction file.\n";
        return;
    } 
    read.close();
    if (!all_transactions.is_array() ||all_transactions.empty()) {
        cout << "No transactions available.\n";
        return;
    }

    cout << "\nTransaction History:\n";
    for(int i=0;i<all_transactions.size();++i)
    {
        Transaction t=all_transactions[i].get<Transaction>();
        cout << "ID: " << t.gettranid() << "\n";
        cout << "TrackـCode: " << t.gettarckcode() << "\n";
        cout << "Amount: " << t.getamount() << "\n";
        cout << "Type: " << static_cast<int>(t.gettype()) << "\n";
        cout << "Status: " << static_cast<int>(t.getstatus()) << "\n";
        time_t created = t.getcreatedat();
        cout << "Created At: " << ctime(&created);

        cout << "--------------------\n";
    }
}

void Panel::cancelReservation(int id)
{ 
    vector<Reservation> reserves = _student->getreserves();
    for (unsigned long i = 0; i < reserves.size(); ++i) {
        if (reserves[i].getreserveid() ==id) {
            if (_student->cancel_reservation(reserves[i])) {
                cout << "Reservation cancelled successfully.";
            } else {
                cout << "Failed to cancel reservation.";
            }
            return;
        }
    }
    cout << "Reservation not found.";
}
void Panel::exit(){exit();}

//storage
Storage& Storage::instance()
{
    static Storage _storage;
    return _storage;
}
void Storage::addmeal(Meal meal)
{
    allmeals.push_back(meal);
    json jmeal=json::array();
    fs::path addmeal=ConfigPaths::instance().getmeal();
    ofstream writemeal(addmeal);
    if(!writemeal.is_open())
        cout<<"Unable to open file to add new meal! ";
    else
        for(int i=0;i<allmeals.size();++i)
            jmeal.push_back(allmeals[i]);

        writemeal<<jmeal.dump(4);
        writemeal.close();       
    
}
void Storage::adddininghall(DiningHall dininghall)
{
    alldininghalls.push_back(dininghall);
    json jhall=json::array();
    fs::path addhall=ConfigPaths::instance().gethall();
    ofstream writehall(addhall);
    if(!writehall.is_open())
        cout<<"Unable to open file to add new hall! ";
    else
        for(int i=0;i<alldininghalls.size();++i)
            jhall.push_back(alldininghalls[i]);

        writehall<<jhall.dump(4);
        writehall.close();    
               
}
void Storage::removemeal(int id)
{
    bool found = false;
    for (unsigned long i = 0; i < allmeals.size(); i++) {
        if (allmeals[i].getmealid() == id) {
            allmeals.erase(allmeals.begin() + i);
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Meal not found.\n";
        return;
    }
    json jmeals = json::array();
    for (int i = 0; i < allmeals.size(); ++i) {
        jmeals.push_back(allmeals[i]);
    }

    fs::path mealpath = ConfigPaths::instance().getmeal();
    ofstream write(mealpath);
    if (!write.is_open()) {
        cout << "Failed to open meal file for rewriting.\n";
        return;
    }

    write << jmeals.dump(4);
    write.close();

    cout << "Meal removed successfully.\n";
}
void Storage::removedininghall(int id)
{
    bool found = false;
    for (unsigned long i = 0; i < alldininghalls.size(); i++) {
        if (alldininghalls[i].gethallid() == id) {
            alldininghalls.erase(alldininghalls.begin() + i);
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Dining hall not found.\n";
        return;
    }
    json jhalls = json::array();
    for (int i = 0; i < alldininghalls.size(); ++i) {
        jhalls.push_back(alldininghalls[i]); 
    }
    fs::path hallpath = ConfigPaths::instance().gethall();  
    ofstream write(hallpath);
    if (!write.is_open()) {
        cout << "Failed to open dining hall file for rewriting.\n";
        return;
    }

    write << jhalls.dump(4);
    write.close();

    cout << "Dining hall removed successfully.\n";
}
void Storage::mealactivation(int id,bool active)
{ 
    for(unsigned long i=0;i<allmeals.size();++i)
    {
        if(allmeals[i].getmealid()==id)
        { 
            allmeals[i].setisactive(active);
            cout<<"Meal is activated successfully.";
            return;
        }           
    }
    cout<<"Meal id: "<<id<<" not found!";
}
vector<Meal>::iterator Storage::findMeal(int mealid)
{
    for(unsigned long i=0 ; i < allmeals.size() ;++i)
    {
        if(allmeals[i].getmealid()==mealid)
            return allmeals.begin()+i;
    }
    return allmeals.end();
}
vector<DiningHall>::iterator Storage::findDiningHall(int hallid)
{
    for (unsigned long i=0 ; i<alldininghalls.size() ; ++i)
    {
        if(alldininghalls[i].gethallid()==hallid)
            return alldininghalls.begin()+i;
    }
    return alldininghalls.end();
}


//shoppintcart
Transaction Shoppingcart::confirm(Student &student)
{
    float totalamount=0.00;
   if(_reservations.empty())
      __throw_runtime_error("Your shopping cart is empty");
    else{  
    student.setreserves(_reservations);
    fs::path reservespath=ConfigPaths::instance().j_reservations(&student);
    if(!fs::exists(reservespath))
        cout<<"Nothing to show.";
    else
    {
        ofstream writereserves (reservespath);
        if(!writereserves.is_open()){
            cout<<"Unable to open the file to write the rservations.";
            return;}
        json j_reservations = json::array();
        for (int i = 0; i < _reservations.size(); ++i)
            j_reservations.push_back(_reservations[i]);

        writereserves << j_reservations.dump(4);
        writereserves.close();
    }    
    for( unsigned long i=0; i<_reservations.size() ;++i)
    {
        if(_reservations[i].getrstatus()==Not_Paid)
            totalamount+=_reservations[i].getmeal().getprice();
    }
    if(totalamount<=student.getbalance())
        student.setbalance(student.getbalance()-totalamount);
    else
        __throw_runtime_error("Not enough balance!\nplease add credit to your account first.");
    }
    Transaction t(
        rand() % 1000000,                         
        "TRK" + to_string(rand() % 10000000),
        totalamount,
        TransactionE::TransactionType::Payment,
        TransactionE::TransactionStatus::Completed,
        time(nullptr)
    );
    fs::path transactionpath=ConfigPaths::instance().j_transactions(&student);
    json all_transactions = json::array();
    if (fs::exists(transactionpath))
    {
        ifstream read(transactionpath);
        try {
            read >> all_transactions;
        } catch (...) {
            all_transactions = json::array();
        }
        read.close();
    }
    all_transactions.push_back(t);

    ofstream writetransaction (transactionpath);
    if(!writetransaction.is_open())
       cout<<"Unable to open the file for save transaction history.";
    else
        writetransaction<<all_transactions.dump(4);
    writetransaction.close();
    clear();
    fs::path cartpath = ConfigPaths::instance().j_shoppingcart(&student);
    if (fs::exists(cartpath))
    fs::remove(cartpath);


    cout << "Shopping cart confirmed.";
    return t;

}
void Shoppingcart::addreservation(Reservation reservation,Student &student)
{
    _reservations.push_back(reservation);
    reservation.setrstatus(Not_Paid);
    fs::path addcart=ConfigPaths::instance().j_shoppingcart(&student);
    ofstream writecart(addcart);
    if(!writecart.is_open())
       cout<<"Unable to open the file to write the ShoppingCart items.";

    json jcart=json::array();
    for(int i=0;i<_reservations.size();++i)
        jcart.push_back(_reservations[i]);

    writecart<<jcart.dump(4);
    writecart.close();    
    cout<<"Added to Shppingcart";
}
void Shoppingcart::removereservation(int ID,Student &student)
{
    for (unsigned long i=0; i < _reservations.size(); i++)
        if (_reservations[i].getreserveid()==ID){
            _reservations.erase(_reservations.begin()+i);
            break;
        }
    fs::path removecart=ConfigPaths::instance().j_shoppingcart(&student);
    ofstream writecart(removecart);
    if(!writecart.is_open())
       cout<<"Unable to open the file to write the ShoppingCart items.";

    json jcart=json::array();
    for(int i=0;i<_reservations.size();++i)
        jcart.push_back(_reservations[i]);

    writecart<<jcart.dump(4);
    writecart.close();        
}
void Shoppingcart::viewshoppingcartitems()
{
    cout<<"\n---Shoppingcart 🛒---";
    for (unsigned long i=0; i <_reservations.size(); i++)
    {
        _reservations[i].print();
    }
    
}
void Shoppingcart::clear()
{
    _reservations.clear();
}
//Trnsaction
Transaction::Transaction(int tid,string trackcode,float amount,TransactionE::TransactionType type,TransactionE::TransactionStatus status,time_t careatedat)
{
    settranid(tid);
    settrackcode(trackcode);
    setamout(amount);
    settrantype(type);
    settranstatus(status);
    setcreatedat(careatedat);
}

//Studentsession
StudentSession::SessionManager::SessionManager()
{
    _currentStudent = nullptr;
    _shopping_cart = nullptr;
    _studentID = 0;
}

StudentSession::SessionManager& StudentSession::SessionManager::instance() {
    static SessionManager _studentmanager;
    return _studentmanager;
}
void StudentSession::SessionManager::load_session()
{
    fs::path path= ConfigPaths::instance().j_reservations(nullptr)/(_currentStudent->getstudentid()+".json");
    json j;
    if(!fs::exists(path))
       cout<<"File not exist!";
    ifstream readstu (path);
    if(!readstu.is_open())
       cout<<"\nFailed to open the file";
    _currentStudent=new Student(j.at("student").get<Student>());
    readstu.close();

    fs::path path= ConfigPaths::instance().j_reservations(_currentStudent);
    json j;
    if(!fs::exists(path))
       cout<<"File not exist!";
    ifstream readreserves (path);
    if(!readreserves.is_open())
       cout<<"\nFailed to open the file";
    _currentStudent->setreserves(j.at("reservation").get<vector<Reservation>>());
    readreserves.close();

    fs::path path= ConfigPaths::instance().j_shoppingcart(_currentStudent);
    json j;
    if(!fs::exists(path))
       cout<<"File not exist!";
    ifstream readcart(path);
    if(!readcart.is_open())
       cout<<"\nFailed to open the file";
    _shopping_cart=new Shoppingcart(j.at("shoppingcart").get<Shoppingcart>());
    readcart.close();

    cout<<"\nWelcome "<<_currentStudent->getname()<<"🤩";
}
void StudentSession::SessionManager::save_session()
{
    fs::path session_path = ConfigPaths::instance().j_reservations(nullptr)/(_currentStudent->getstudentid()+".json");
    json j;
    ofstream writestu(session_path);
    if (!writestu.is_open())
        cout<<"\nFailed to open the file";

    j["student"]=*_currentStudent;
    writestu<< j.dump(4);
    writestu.close();

    fs::path session_path = ConfigPaths::instance().j_reservations(_currentStudent);
    json j;
    ofstream writereserves(session_path);
    if (!writereserves.is_open())
        cout<<"\nFailed to open the file";

    j["reservation"]=_currentStudent->getreserves();
    writereserves<< j.dump(4);
    writereserves.close();
    
    fs::path session_path = ConfigPaths::instance().j_shoppingcart(_currentStudent);
    json j;
    ofstream writecart(session_path);
    if (!writecart.is_open())
        cout<<"\nFailed to open the file";
    j["shoppingcart"] = *_shopping_cart;

    writecart << j.dump(4);
    writecart.close();

}
void StudentSession::SessionManager::login(string studentid, string pass)
{
    fs::path loginpath=ConfigPaths::instance().j_reservations(nullptr)/(studentid+".json");

    if (fs::exists(loginpath))
    {
        if(_currentStudent->checkPassword(pass))
        {
            load_session();
            cout<<"\nLogin successful";
            return;
        }
        else
        {
            throw runtime_error("Incorrect password!");
        }
    }
    
    fs::path csvfile=ConfigPaths::instance().getc_student();
    ifstream file(csvfile);
    if (!file.is_open())
        throw runtime_error("Failed to open the CSV file.");

    string line;
    while (getline(file, line)) {
        istringstream ss(line);
        string stuid, name, lastname, hashedpass, email, phone;

        getline(ss, stuid, ',');
        getline(ss, name, ',');
        getline(ss, lastname, ',');
        getline(ss, hashedpass, ',');
        getline(ss, email, ',');
        getline(ss, phone, ',');
        

        if (stuid == studentid) {
            _currentStudent = new Student(stoi(studentid), name, lastname, hashedpass,stuid, email, phone,0.00,true);
            _currentStudent->setPassword(pass);
            _shopping_cart = new Shoppingcart();
            _studentID = stoi(studentid);
            save_session();
            cout << "\nWelcom new friend😃";
            return;
        }
        file.close();
    }
    throw runtime_error("\nStudent ID not found!");
}

void StudentSession::SessionManager::logout()
{
    fs::path logoutpath=ConfigPaths::instance().j_reservations(nullptr)/(_currentStudent->getstudentid()+".json");
    json j;

    if(fs::exists(logoutpath))
        fs::remove(logoutpath);
    ofstream upstu(logoutpath);
    if(!upstu.is_open())
        cout<<"\nUnable to open the file for logging out.";
    j["student"]= *_currentStudent;
    upstu<<j.dump(4);
    upstu.close();

    fs::path logoutpath=ConfigPaths::instance().j_reservations(_currentStudent);
    json j;

    if(fs::exists(logoutpath))
        fs::remove(logoutpath);
    ofstream upreserves(logoutpath);
    if(!upreserves.is_open())
        cout<<"\nUnable to open the file for logging out.";
    j["reservation"]=_currentStudent->getreserves();
    upreserves<<j.dump(4);
    upreserves.close();

    fs::path logoutpath=ConfigPaths::instance().j_shoppingcart(_currentStudent);
    json j;

    if(fs::exists(logoutpath))
        fs::remove(logoutpath);
    ofstream upcart(logoutpath);
    if(!upcart.is_open())
        cout<<"\nUnable to open the file for logging out.";
    j["shoppingcart"]=*_shopping_cart;
    upcart<<j.dump(4);
    upcart.close();

    delete _currentStudent;
    _currentStudent=nullptr;
    delete _shopping_cart;
    _shopping_cart=nullptr;

    cout<<"\nBye👋🏻.comeback soon.";
}
//AdminSession
AdminSession::SessionManager::SessionManager(Admin *currentadmin,int adminid)
{
    _currentAdmin=currentadmin;
    _adminID=adminid;
}
void AdminSession::SessionManager::load_session()
{
    fs::path adminload=ConfigPaths::instance().adminpath(nullptr)/(_adminID+".json");
    ifstream load (adminload);
    if (!load.is_open())
        return;

    json j;
    load>>j;
    load.close();  
    
    _currentAdmin=new Admin(j["Admin"]);
    _createdat = j["created_at"];
    _lasttimeLogin = j["last_login"];
    _status = Authenticated;
}
void AdminSession::SessionManager::save_session()
{
    if(_currentAdmin==nullptr){
        cout<<"No admin to save.";
        return;}
    json j;
    j["Admin"]=*_currentAdmin;
    j["created_at"]=_createdat;
    j["last_login"]=_lasttimeLogin;

    fs::path saveadmin=ConfigPaths::instance().adminpath(nullptr)/(getadminid()+".json");
    ofstream file(saveadmin);
    if (!file.is_open()){
        cout<<"Unable to open file.";
        return;
    }
    file<<j.dump(4);
    file.close();
}
void AdminSession::SessionManager::login(string userid, string pass)
{
    fs::path loginadmin=ConfigPaths::instance().adminpath(nullptr)/(userid+".json");
    if(fs::exists(loginadmin)){
        cout<<"Admin not found!";
        return;}
    ifstream login (loginadmin);
    if(!login.is_open())
    {
        cout<<"Failed to open Admin file";
        return;
    }    

    json j;
    login>>j;
    login.close();

    User temp;
    j["admin"].get_to(temp);

    if(!temp.checkPassword(pass))
        __throw_runtime_error("Incorrect password!");
    
    _adminID=temp.getuserid();
    _currentAdmin=new Admin(temp); 
    _createdat=j["created_at"];
    _lasttimeLogin=time(nullptr);
    _status=Authenticated;
    
    save_session();
    cout<<"Welcome"<<_currentAdmin->getname()<<"(admin 👩🏻‍💻)";

}
void AdminSession::SessionManager::logout()
{
    fs::path outadmin =ConfigPaths::instance().adminpath(nullptr)/(getadminid()+".json");
    if(fs::exists(outadmin))
       fs::remove(outadmin);

    ofstream upadmin(outadmin);
    if(!upadmin.is_open())
       cout<<"Unable to open the file for logout";
    
    json j;   
    j["Admin"]=*_currentAdmin;
    j["created_at"]=_createdat;
    j["las_login"]=_lasttimeLogin;
    
    cout<<"\nBye.Come back soon.👋🏻😃";      
}
bool AdminSession::SessionManager::sign_in()
{
    string name,lastname,pass;
    int id;
    User newuser;

    if (IsThereAanyAadmin()){
        cout<<"Already an Admin exists.";
        return false;
    }
    cout<<"\n Sign in as an Admin:";
    cout<<"name: ";
    cin.ignore();
    getline(cin,name);
    newuser.setname(name);

    cout<<"\nlastname: ";
    cin.ignore();
    getline(cin,lastname);
    newuser.setlastname(lastname);

    cout<<"\nPassword: (enter at least 8character letters and sings included.)";
    cin.ignore();
    getline(cin,pass);
    newuser.setPassword(pass);
    cout<<"Id: ";
    cin>>id;
    cin.ignore();
    newuser.setuserid(id);

   SessionManager::instance()._currentAdmin=new Admin(newuser);
   SessionManager::instance()._adminID=id;
   SessionManager::instance()._lasttimeLogin=time(nullptr);
   SessionManager::instance()._status=Authenticated;

   SessionManager::instance().save_session();
   cout<<"Signed in successfully.";
   return true;
}
bool AdminSession::SessionManager::IsThereAanyAadmin()
{
    fs::path isthere=ConfigPaths::instance().adminpath(nullptr);
    return fs::exists(isthere)&& !fs::is_empty(isthere);
}
AdminSession::SessionManager& AdminSession::SessionManager::instance() {
    static SessionManager _adminmanager;
    return _adminmanager;
}
//adminpanel
void AdminPanel::chooseCsvFile(fs::path path)
{}
void AdminPanel::displayAllMeals()
{
    vector<Meal> dismeal;
    json jmeal=json::array();
    fs::path dmeal=ConfigPaths::instance().getmeal();
    ifstream readmeal(dmeal);
    if(!readmeal.is_open())
        cout<<"\nUnable to open file to dispaly meals!";
    else
        readmeal>>jmeal;
        readmeal.close();
        for(int i=0;i<jmeal.size();++i)
            dismeal.push_back(jmeal[i]);
        
        for(int i=0;i<dismeal.size();++i){
            dismeal[i].print();
            cout<<"\n-----------------------------\n";}     

}
void AdminPanel::displayAllDiningHalls()
{
    vector<DiningHall> dishall;
    fs::path dhall=ConfigPaths::instance().gethall();
    json jhall=json::array();
    ifstream readhall(dhall);
    if(!readhall.is_open())
        cout<<"Unable to open the file to display Dininghalls!";
    else
        readhall>>jhall;
        readhall.close();
        for(int i=0;i<jhall.size();++i)
            dishall.push_back(jhall[i]);
        for(int i=0;i<dishall.size();++i)
            dishall[i].print();
            cout<<"\n--------------------------------\n";        
}
void AdminPanel::addNewMealIntractive()
{
    string name;int id;float price;
    vector<string>sitem;
    int ans;
    string tempans;
    Meal meal;
    
    cout<<"\nEnter the day of the week: ";
    cin.ignore();
    getline(cin,tempans);
    if(tempans=="Saturday"||tempans=="saturday");
        meal.setreserveday(Saturday);
    if(tempans=="Sunday"||tempans=="sunday")
        meal.setreserveday(Sunday);
    if(tempans=="Monday"||tempans=="monday")
        meal.setreserveday(Monday);
    if(tempans=="Tuesday"||tempans=="tuesday")
        meal.setreserveday(Tuesday);
    if(tempans=="Wednesday"||tempans=="wednesday")
        meal.setreserveday(Wednesday);                   

    cout<<"\nMeal type: ";
    cin.ignore();
    getline(cin,tempans);
    if(tempans=="Breakfast"||tempans=="breakfast")
        meal.setmealtype(Breakfast);
    if(tempans=="Lunch"||tempans=="lunch")
        meal.setmealtype(Lunch);
    if(tempans=="Dinner"||tempans=="dinner")
        meal.setmealtype(Dinner);        
    cout<<"\nEnter name: ";
    cin.ignore();
    getline(cin,name);
    meal.setname(name);
    cout<<"\nside items: ";
    cin.ignore();
    getline(cin,tempans);
    sitem.push_back(tempans);
    meal.setsideitems(sitem);
    cout<<"\nPrice: ";
    cin>>price;
    meal.setprice(price);
    cout<<"\nEnter meal ID:";
    cin>>id;
    meal.setmealid(id);
    cout<<"\nIs active? y/n ";
    cin>>ans;
    if(ans=='y'||ans=='Y')
        meal.setisactive(true);
    else if (ans=='n'||ans=='N')
        meal.setisactive(false);
    
    Storage::instance().addmeal(meal);
}
void AdminPanel::addNewDiningHallIntractive()
{
    string name,add;
    int id,capacity;
    DiningHall dhall;

    cout<<"\nEnter name: ";
    cin.ignore();
    getline(cin,name);
    dhall.setname(name);
    cout<<"\nAddress: ";
    cin.ignore();
    getline(cin,add);
    dhall.setadd(add);
    cout<<"\nEnter hall ID: ";
    cin>>id;
    dhall.sethallid(id);
    cout<<"\nCapacity: ";
    cin>>capacity;
    dhall.setcapacity(capacity);
    
    Storage::instance().adddininghall(dhall);
}
void AdminPanel::removeMeal(int id)
{
    Storage::instance().removemeal(id);
}
void AdminPanel::mealAcitvation(int id, bool status)
{
    Meal temp;
    json jmeal;
    fs::path fmeal=ConfigPaths::instance().getmeal();
    ifstream readmeaal(fmeal);
    if(!readmeaal.is_open())
        cout<<"\nUnable to open file to read meals info!";
    else
        readmeaal>>jmeal;
        readmeaal.close();
        for(int i=0;i<jmeal.size();++i){
            temp=jmeal[i].get<Meal>();
            if(temp.getmealid()==id){
               temp.setisactive(status);
               jmeal[i]=temp;
               break;
            }
        }
        ofstream writemeal(fmeal);
        if(!writemeal.is_open())
            cout<<"\nUnable to open file to write meal info!";
        else
            writemeal<<jmeal.dump(4);
            writemeal.close();
    cout<<"\nMeal status is changed.";           
}
void AdminPanel::removeDiningHall(int id)
{
    Storage::instance().removedininghall(id);
}
void AdminPanel::showMenu()
{
    cout<<"\n---Admin panel 👩🏻‍💻---\n"
        <<"1.Csv file 📄"
        <<"2.Meal list"
        <<"3.Dininghall list"
        <<"4.Add meal"
        <<"5.Add hall"
        <<"6.remove meal"
        <<"7.remove hall"
        <<"8.exit";
}
void AdminPanel::action(int ans)
{
    switch (ans)
    {
    case 1:
       //chooseCsvFile();
       break;
    case 2:
        displayAllMeals();
        break;
    case 3:
        displayAllDiningHalls();
        break;
    case 4:
        addNewMealIntractive();
        break;
    case 5:
        addNewDiningHallIntractive();
        break;
    case 6:
        int idm;
        cout<<"\nEnter meal ID: ";
        cin>>idm;
        removeMeal(idm);
        break;
    case 7:                       
        int idh;
        cout<<"\nEnter hall ID: ";
        cin>>idh;
        removeDiningHall(idh);
        break;
    case 8:
        exit(0);    
    default:
        break;
    }
}

//ConfigPaths
ConfigPaths::ConfigPaths()
{
    Config="Configpath";
    Json=Config/"Json";
    Txt=Config/"Txt";
    Csv=Config/"studentsCsvFile.csv";
    j_student=Json/"students";
    j_meals=Json/"meals.json";
    j_dininghalls=Json/"dininghalls.json";
    j_admin=Json/"admin";
    t_log=Txt/"log";
    log_students=t_log/"students_log.txt";
    log_admin=t_log/"admin_logs.txt";
    

}
ConfigPaths &ConfigPaths::instance()
{
    static ConfigPaths instance;
    return instance;
}
fs::path ConfigPaths::j_reservations(Student *stu )
{
    if (stu == nullptr)
        return j_student/stu->getstudentid();
    return j_student /(stu->getstudentid()+"/reservations.json");
}
fs::path ConfigPaths::j_transactions(Student *stu )
{
    if (stu == nullptr)
        return j_student/stu->getstudentid();
    return j_student /(stu->getstudentid()+"/transactions.json");
}
fs::path ConfigPaths::j_shoppingcart(Student *stu )
{
    if (stu == nullptr)
        return j_student/stu->getstudentid();
    return j_student /(stu->getstudentid()+"/shoppingcart.json");
}
fs::path ConfigPaths::adminpath(Admin *admin)
{
    if(admin==nullptr)
       return j_admin;
    return j_admin/(admin->getuserid()+".json");   
}

int main()
{}
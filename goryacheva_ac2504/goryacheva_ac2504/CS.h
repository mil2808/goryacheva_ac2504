#pragma once
#include <string>
#include <iostream>

class CS
{
private:
    static int next_id;  

    int id = 0;
    std::string name;
    int amount_ws = 1;
    int amount_ws_in_prog = 0;
    std::string class_cs;

public:
    void input();
    void show() const;
    void save(std::ostream& out) const;
    bool load(std::istream& in);

    double unusedPercent() const;
    void startShop();
    void stopShop();

    int getId() const { return id; }
    const std::string& getName() const { return name; }

    static int getNextId() { return next_id; }  
};
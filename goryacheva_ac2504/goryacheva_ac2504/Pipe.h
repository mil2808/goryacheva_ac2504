#pragma once
#include <string>
#include <iostream>

class Pipe
{
private:
    static int next_id;  

    int id = 0;
    std::string name;
    int diam = 0;
    double length = 0;
    bool repair = false;
    int in_cs = 0;
    int out_cs = 0;

public:
    void input(int fixed_diam = 0);
    void show() const;
    void save(std::ostream& out) const;
    bool load(std::istream& in);

    int getId() const { return id; }
    const std::string& getName() const { return name; }
    int getDiam() const { return diam; }
    bool isRepair() const { return repair; }
    void setRepair(bool value) { repair = value; }

    int getIn() const { return in_cs; }
    int getOut() const { return out_cs; }
    bool isConnected() const { return in_cs != 0; }
    void connect(int from, int to) { in_cs = from; out_cs = to; }
    void disconnect() { in_cs = 0; out_cs = 0; }

    static int getNextId() { return next_id; }  
    static bool isValidDiam(int value);
    static int inputDiam();
};
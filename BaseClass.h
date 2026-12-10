#ifndef BASECLASS_H
#define BASECLASS_H
#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
using namespace std;

class BaseClass {
protected:
    int id;
    string name;
    string status;
    static int totalCount;

public:
    BaseClass();
    BaseClass(int id, const string& name, const string& status = "Active");
    BaseClass(const BaseClass& o);
    virtual ~BaseClass();

    int getId() const { return id; }
    string getName() const { return name; }
    string getStatus() const { return status; }
    static int getTotalCount() { return totalCount; }

    void setName(const string& n);
    void setStatus(const string& s);

    virtual string getType() const { return "BaseClass"; }
    virtual void display() const = 0;

    static void writeStrBin(ofstream& out, const string& s) {
        size_t len = s.size();
        out.write((char*)&len, sizeof(len));
        out.write(s.data(), len);
    }

    static string readStrBin(ifstream& in) {
        size_t len = 0;
        in.read((char*)&len, sizeof(len));
        string s(len, '\0');
        in.read(&s[0], len);
        return s;
    }
};

template <typename T>
class Repo {
    T items[100];
    int count = 0;
public:
    void add(const T& val) {
        if (count < 100) items[count++] = val;
    }
    int size() const { return count; }
};
#endif

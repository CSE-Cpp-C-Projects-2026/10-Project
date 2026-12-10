#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <stdexcept>
using namespace std;
class BaseClass {
protected:
    int id;
    string name, status;
    static int totalCount;
public:
    BaseClass();
    BaseClass(int id, const string& name, const string& status = "Active");
    BaseClass(const BaseClass& o);
    virtual ~BaseClass() {}
    int getId() const { return id; }
    string getName() const { return name; }
    string getStatus() const { return status; }
    static int getTotalCount() { return totalCount; }
    void setName(const string& n);
    void setStatus(const string& s);
    virtual string getType() const { return "BaseClass"; }
    virtual void display() const = 0;
    template <typename T> static void writeBin(ofstream& out, const T& v) { out.write((char*)&v, sizeof(v)); }
    template <typename T> static void readBin(ifstream& in, T& v) { in.read((char*)&v, sizeof(v)); }
    static void writeStrBin(ofstream& out, const string& s) {
        size_t len = s.size(); writeBin(out, len); out.write(s.data(), len);
    }
    static string readStrBin(ifstream& in) {
        size_t len = 0; readBin(in, len); string s(len, '\0'); in.read(&s[0], len); return s;
    }
    static bool openLine(ifstream& in, stringstream& ss) {
        string line; if (!getline(in, line) || line.empty()) return false;
        ss.str(line); ss.clear(); return true;
    }
    static int nextInt(stringstream& ss) { string t; getline(ss, t, '|'); return stoi(t); }
    static double nextDbl(stringstream& ss) { string t; getline(ss, t, '|'); return stod(t); }
    static string nextStr(stringstream& ss, char d = '|') { string t; getline(ss, t, d); return t; }
};
template <typename T> class Repo {
    T items[100]; int count = 0;
public:
    void add(const T& val) { if (count < 100) items[count++] = val; }
    int size() const { return count; }
};

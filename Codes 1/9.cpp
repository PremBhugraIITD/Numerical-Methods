#include<iostream>
using namespace std;
class People{
    public:
    string name;
    int age;
    char gender;
    People(string name,int age,char sex){
        this->name = name;
        this->age = age;
        gender = sex;
    }
    void print(){
        cout<<"Name: "<<this->name<<endl<<"Age: "<<age<<endl<<"Gender: "<<this->gender<<endl;
    }
};
int main(){
    People Prem("Prem Bhugra",19,'M');
    Prem.print();
}
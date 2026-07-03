
#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
using namespace std;

struct Patient{
    int id;
    string name;
    int age;
    string disease;
};

vector<Patient> load(){
    vector<Patient> p;
    ifstream f("patients.txt");
    string line;
    while(getline(f,line)){
        if(line.empty()) continue;
        stringstream ss(line);
        Patient x; string age;
        getline(ss,line,','); x.id=stoi(line);
        getline(ss,x.name,',');
        getline(ss,age,','); x.age=stoi(age);
        getline(ss,x.disease);
        p.push_back(x);
    }
    return p;
}

void save(vector<Patient>& p){
    ofstream f("patients.txt");
    for(auto &x:p)
        f<<x.id<<","<<x.name<<","<<x.age<<","<<x.disease<<"\n";
}

int main(){
while(true){
cout<<"\n===== HOSPITAL MANAGEMENT SYSTEM =====\n";
cout<<"1.Add Patient\n2.View Patients\n3.Search Patient\n4.Update Patient\n5.Delete Patient\n6.Exit\nChoice: ";
int c;cin>>c;
auto p=load();

if(c==1){
Patient x;
cout<<"ID: ";cin>>x.id;
cin.ignore();
cout<<"Name: ";getline(cin,x.name);
cout<<"Age: ";cin>>x.age;
cin.ignore();
cout<<"Disease: ";getline(cin,x.disease);
p.push_back(x);
save(p);
cout<<"Patient Added!\n";
}
else if(c==2){
cout<<"\nID\tName\tAge\tDisease\n";
for(auto &x:p)
cout<<x.id<<"\t"<<x.name<<"\t"<<x.age<<"\t"<<x.disease<<"\n";
}
else if(c==3){
int id;cout<<"Enter ID: ";cin>>id;
bool found=false;
for(auto &x:p){
if(x.id==id){
cout<<"\nFound\n";
cout<<"Name: "<<x.name<<"\nAge: "<<x.age<<"\nDisease: "<<x.disease<<"\n";
found=true;
}
}
if(!found) cout<<"Not Found\n";
}
else if(c==4){
int id;cout<<"Enter ID: ";cin>>id;cin.ignore();
for(auto &x:p){
if(x.id==id){
cout<<"New Name: ";getline(cin,x.name);
cout<<"New Age: ";cin>>x.age;cin.ignore();
cout<<"New Disease: ";getline(cin,x.disease);
}
}
save(p);
}
else if(c==5){
int id;cout<<"Enter ID: ";cin>>id;
vector<Patient> np;
for(auto &x:p) if(x.id!=id) np.push_back(x);
save(np);
}
else break;
}
return 0;
}

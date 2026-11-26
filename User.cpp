#include <iostream>
using namespace std;

class UserNode{
    public:
     string Username;
     string Password;
     string Fullname;
     string Phone;
     string BookingHistory;
     UserNode*next;

     UserNode(string u,string p,string f,string ph){
        Username=u;
        Password=p;
        Fullname=f;
        Phone=ph;
        BookingHistory="";
        next=nullptr;
     }
};

class UserAccount{
 public:
    UserNode*head;
    UserNode*current;

    UserAccount(){
     head=nullptr;
     current=nullptr;
    }

    void Register(string u,string p,string f,string ph){
        UserNode*temp=head;
        while(temp!=nullptr){
            if(temp->Username==u){
                cout<<"Username already exists!Please choose anotehr name."<<endl;
                return;
            }
            temp=temp->next;
        }
        UserNode*newuser=new UserNode(u,p,f,ph);
        if(head==nullptr){
            head=newuser;
        }else{
         UserNode*temp=head;
         while(temp->next!=nullptr){
            temp=temp->next;
         }
         temp->next=newuser;
        }
        current=newuser;
        cout<<"Account  created! Welcome, "<<current->Fullname <<"!"<<endl;
    }
    void Login(string u,string p){
        UserNode*temp=head;
        while(temp!=nullptr){
            if(temp->Username==u&&temp->Password==p){
                current=temp;
                cout<<"Login successful! Welcome Back."<<current->Fullname<<"!"<<endl;
                return;
            }
            temp=temp->next;
        }
        cout<<" Invalid Username or Password!"<<endl;
    }
    void Logout(){
        if(current==nullptr){
            cout<<"You are not logged in."<<endl;
            return;
        }
        cout<<"Goodbye, "<<current->Fullname<<"! logged out."<<endl;
        current=nullptr;
    }
    void Showprofile(){
        if(current==nullptr){
            cout<<"No user"<<endl;
            return;
        }
        cout<<endl;
        cout<<"_____ USER PROFILE _____"<<endl;
        cout<<"Full Name : "<<current->Fullname<<endl;
        cout<<"Username : "<<current->Username<<endl;
        cout<<"Phone : "<<current->Phone<<endl;
        cout<<"_____ Booking History _____"<<endl;
        if(current->BookingHistory==""){
            cout<<"No Tickets Booked yet."<<endl;
        }else{
            cout<<current->BookingHistory;
        }
        cout<<"_________________________"<<endl;
    }
    
    void AddHistory(string record){
        if(current!=nullptr){
            current->BookingHistory+=record+"\n";
        }
    }
};

class Ticket{
    public:
     void PrintReceipt(string Title,double Price,int Duration,string ShowTime,int TotalSeats){
     double TotalPrice=Price*TotalSeats;

     cout<<"_____ CINEBOOK TICKET _____"<<endl;
     cout<<endl;
     cout<<"Movie    : "<<Title<<endl;
     cout<<"Duration : "<<Duration<<endl;
     cout<<"ShowTime : "<<ShowTime<<endl;
     cout<<"Tickets  : "<<TotalSeats<<endl;
     cout<<"Total    : $"<<TotalPrice<<endl;
     cout<<"___________________________"<<endl;
     cout<<endl;
     cout<<"_____ Thank You! Enjoy _____"<<endl;
    }
};
int main(){
    UserAccount user;
    int Userchoice=0;
  while(Userchoice!=5){
    cout<<"_____ User Account _____"<<endl;
    cout<<"1.Register"<<endl;
    cout<<"2.Login"<<endl;
    cout<<"3.View Profile & Booking  History"<<endl;
    cout<<"4.Logout"<<endl;
    cout<<"5.Back to Main Menu"<<endl;
    cout<<"Choose an option : ";
    cin>>Userchoice;

    if(Userchoice==1){
        string name,phone,username,password;
        cin.ignore();
        cout<<"Enter Full Name : ";
        getline(cin,name);
        cout<<"Enter Phone : ";
        cin>>phone;
        cout<<"Enter Username : ";
        cin>>username;
        cout<<"Enter Password : ";
        cin>>password;
        user.Register(username,password,name,phone);

    }else if(Userchoice==2){
        string username,password;
        cout<<"Enter Username : ";
        cin>>username;
        cout<<"Enter Password : ";
        cin>>password;
        user.Login(username,password);
    }else if(Userchoice==3){
        user.Showprofile();
    }else if(Userchoice==4){
        user.Logout();
    }else if(Userchoice==5){
        cout<<"Return to Main Menu"<<endl;
    }else{
        cout<<" Invalid choice.Please enter again 1-5"<<endl;
    }
  }
  return 0;

}
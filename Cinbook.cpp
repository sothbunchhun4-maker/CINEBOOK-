#include <iostream>
#include <string>
using namespace std;

class Node{
public:
    string Title;
    double Price;
    int Duration;
    Node* next;
    Node(string Tit,double Pri,int Dur){
        Title=Tit;
        Price=Pri;
        Duration=Dur;
        next=nullptr;
    }
};

class  Movie{
    public:
    Node*head;
    Movie(){
        head=nullptr;
    }

    void ADDMOVIE(string Title,double Price,int Duration){
        Node*newMovie=new Node(Title,Price,Duration);
        if(head==nullptr){
            head=newMovie;        
        }else{
            Node*temp=head;
            while(temp->next!=nullptr){
                temp=temp->next;
            }
            temp->next=newMovie;
        }
    }

    void MOVIESHOW(){
        Node*temp=head;
        int count=1;
        cout<<endl;
        cout<<"_____ Movie _____"<<endl;
        if(head==nullptr){
            cout<<endl;
            cout<<"No Movie Show"<<endl;
            cout<<endl;
            return;
        }
        cout<<endl;
        while(temp!=nullptr){
            cout<<count<<". "<<temp->Title<<" ($" << temp->Price<<") - "<<temp->Duration<<" mins"<<endl;
            temp=temp->next;
            count++;
        }

    }
    Node* getMovie(int movieNum) {
        Node* temp = head;
        int count = 1;
        while (temp != nullptr) {
            if (count == movieNum) {
                return temp;
            }
            temp = temp->next;
            count++;
        }
        return nullptr;
    }    
};

class Auditorium{
    public:
    char Seats[5][10];

    Auditorium(){
        for(int R=0;R<5;R++){
            for(int C=0;C<10;C++){
                Seats[R][C]='O';
            }
        }
    }
    void  SeatsShow(){
        cout<<"     [SCREEN]     "<<endl;
        cout<<endl;
        cout<<"  1 2 3 4 5 6 7 8 9 10"<<endl;
        for(int R=0;R<5;R++){
            cout<<R+1<<" ";
            for(int C=0;C<10;C++){
                cout<<Seats[R][C]<<" ";
            }
            cout<<endl;
        }
        cout<<"( O = Available, X = Taken )"<<endl;
    }

    bool BookSeat(int R,int C){
        if(R<0 || R>=5 || C<0 || C>=10){
            cout<<"Invalid Seat !"<<endl;
            return false;
        }
        if(Seats[R][C]=='X'){
            cout<<"Sorry, That seat is already Taken!"<<endl;
            return false;
        }
        Seats[R][C]='X';
        cout<<"Seat ["<<R+1<<"]["<<C+1<<"] Booked!"<<endl;
        return true;
    }

    void CancelSeat(int R,int C){
        Seats[R][C]='O';
        cout<<"Undo Success!Seat [" << R+1<< "][" << C+1 << "] is available again." << endl;
    }
};

class Stack{
    public:
     int Row[50];
     int Column[50];
     int Top;

     Stack(){
        Top=-1;
     }
     
     void push(int r,int c){
        if(Top<49){
            Top++;
            Row[Top]=r;
            Column[Top]=c;
        }
     }

     bool pop(int &r,int &c){
        if(Top==-1){
          cout<<"Nothing to Undo"<<endl;
          return false;
        }
        r=Row[Top];
        c=Column[Top];
        Top--;
        return true;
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
    Movie LIST;
    Auditorium ROOM;
    Stack UNDO;
    Ticket TICKET;
    int choice=0;

    while(choice!=6){
        cout<<endl;
        cout<<"_____ CINEBOOK MENU _____"<<endl;
        cout<<endl;
        cout<<"1. Show All Movies"<<endl;
        cout<<"2. Add a New Movie"<<endl;
        cout<<"3. Book a Seat"<<endl;
        cout<<"4. Undo the last Seat"<<endl;
        cout<<"5. Checkout & Ticket"<<endl;
        cout<<"6. Exit"<<endl;
        cout<<endl;
        cout<<"Choose an option: ";
        cin>>choice;
        
        if(choice==1){
            LIST.MOVIESHOW();
        }else if(choice==2){
            string Title;
            double Price;
            int Duration;
            cin.ignore();
            cout<<"Enter movie title : ";
            getline(cin,Title);
            cout<<"Enter ticket price : ";
            cin>>Price;
            while(Price<0){
                cout<<"Price cannot be negative. Pleas Enter again: ";
                cin>>Price;
            }
            cout<<"Enter Duration (mins) : ";
            cin>> Duration;
            LIST.ADDMOVIE(Title,Price,Duration);
            cout<<"Movie added successfully"<<endl;
        }else if(choice==3){
            ROOM.SeatsShow();
            int R;
            int C;
            cout<<"Enter Row (1-5): ";
            cin>>R;
            cout<<"Enter Column (1-10): ";
            cin>>C;
            if(ROOM.BookSeat(R-1,C-1)){
                UNDO.push(R-1,C-1);
            }
        }else if(choice==4){
            int R;
            int C;
            if(UNDO.pop(R,C)){
                ROOM.CancelSeat(R,C);
            }
        }else if(choice==5){
            if(UNDO.Top==-1){
                cout<<endl;
                cout<<"You haven't Booked any seats yet!"<<endl;
            }else if(LIST.head==nullptr){
                cout<<endl;
                cout<<"No movies available! Please add a movie first"<<endl;
            }else{
                LIST.MOVIESHOW();
                int MovieNumber;
                cout<<"Enter the movie number to check checkout: ";
                cin>>MovieNumber;
                Node*Selected=LIST.getMovie(MovieNumber);
                if(Selected==nullptr){
                    cout<<"Invalid Movie Number!"<<endl;
                }else{
                    string Times[4]={"1:00 PM","4:00 PM","7:00 PM","9:30 PM"};
                    int TimeChoice;
                    cout<<"_____ Available ShowTimes _____"<<endl;
                    for(int i=0;i<4;i++){
                        cout<<i+1<<". "<<Times[i]<<endl;
                    }
                    cout<< "Choose a ShowTime (1-4): ";
                    cin>>TimeChoice;

                    while(TimeChoice<1 || TimeChoice>4){
                        cout<<"Invalid .Please enter 1-4: ";
                        cin>>TimeChoice;
                    }

                    string SelectedTime=Times[TimeChoice-1];
                    TICKET.PrintReceipt(Selected->Title,Selected->Price,Selected->Duration,SelectedTime,UNDO.Top+1);
                    UNDO.Top=-1;
                }
            }
        }else if(choice==6){
            cout<<"GoodBye"<<endl;
        }else{
            cout<<"Invalid choice. Please try again."<<endl; 
        }
    }
    return 0;
}
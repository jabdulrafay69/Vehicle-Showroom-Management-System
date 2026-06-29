#include<iostream>
#include<fstream>
#include<windows.h>
#include<conio.h>
using namespace std;

//T1=string AND T2=INT
template<typename T1,typename T2>
class Vehicle{
 private:
  T1 name;	
 public:
  static const T1 make;
  static T2 count;
  T2 carID;
  T2 engine;
  T2 ex_price;
  T2 model; 

  
  Vehicle(){}
  
  Vehicle(T1 n,T2 m,T2 e, T2 p):name(n),model(m),engine(e),ex_price(p){
  carID=count+1;
  count++; }
    
  virtual void showDetails(){
  	//storing in file
    ofstream fout;
    fout.open("Car Record.txt",ios::app | ios::out);
	if(!fout) cout<<"File Car Record not opened\n";
	else{
    fout<<"Car ID= "<<carID<<endl;
    fout<<"Make= "<<make<<endl; 
    fout<<"Name : "<<name<<endl;
    fout<<"Model : "<<model<<endl;
    fout<<"Engine : "<<engine<<endl;
    fout<<"EX-Price : "<<ex_price<<endl;
    fout<<endl;
    fout<<"-----------"<<endl;
    fout.close(); }
    
    HANDLE h=GetStdHandle(STD_OUTPUT_HANDLE);
   SetConsoleTextAttribute(h,6);
   cout<<"Car ID= "<<carID<<endl;
   SetConsoleTextAttribute(h,10);
   cout<<"Make= "<<make<<endl;
   SetConsoleTextAttribute(h,10);
   cout<<"Name= "<<name<<endl;
   SetConsoleTextAttribute(h,10);
   cout<<"Model= "<<model<<endl;
   SetConsoleTextAttribute(h,10);
   cout<<"Engine= "<<engine<<endl;
   SetConsoleTextAttribute(h,10);
   cout<<"EX-Price= "<<ex_price<<endl;
   cout<<endl;
  }
  
        void compare(Vehicle* v, int feature){
        if(feature==1){
            cout<<"Comparing Prices: "<<ex_price<<" vs "<<v->ex_price<<endl;
   if(ex_price<v->ex_price)
            cout<<name<<" is cheaper than "<<v->name<<endl;
         else if(ex_price>v->ex_price)
            cout<<v->name<<" is cheaper than "<<name<<endl;
         else
            cout<<"Both "<<name<<" and "<<v->name<<" have the same price.\n";        
  }
  else if(feature==2){
            cout<<"Comparing Models: "<<model<<" vs "<<v->model<<endl;
         cout<<((model==v->model)? "Models are the same.\n" : "Models are different.\n");
        } 
  else if(feature==3){
            cout<<"Comparing Engines: "<<engine<<" vs "<<v->engine<<endl;
            cout<<((engine==v->engine)? "Engines are the same.\n" : "Engines are different.\n");
        } else{
            cout<<"Invalid feature.\n";
        }
    }

  //getter
  T1 getName() const{
   return name;
  }
  //virtual destructor
  virtual ~Vehicle(){
      cout<<name<<" is removed.\n";
  }
  
  friend class Book;
};

//constant member
template<class T1,class T2> 
const T1 Vehicle<T1,T2>::make="Tipu Motors";
//static member
template<class T1,class T2> 
T2 Vehicle<T1,T2>::count=0;

//derived class
template<class T1,class T2> 
class Sedan: public Vehicle<T1,T2>{
public:
  T1 bodyType;

    Sedan(T1 n,T2 m,T2 e,T2 p,T1 bt):Vehicle<T1,T2>(n,m,e,p), bodyType(bt){}
    
    void showDetails()override{
    	HANDLE h=GetStdHandle(STD_OUTPUT_HANDLE);
   SetConsoleTextAttribute(h,11);
     cout<<"BodyType= "<<bodyType<<endl;
     Vehicle<T1,T2>::showDetails();
 }
	
 ~Sedan(){
     cout<<"Deleting Sedan: ID="<<this->carID<<endl;
 }
};

//derived class
template<typename T1, typename T2>
class SUV : public Vehicle <T1,T2>{
public:
  T1 bodyType;

    SUV(T1 n,T2 m,T2 e,T2 p,T1 bt):Vehicle<T1,T2>(n,m,e,p), bodyType(bt){}
    
    void showDetails()override{
    	HANDLE h=GetStdHandle(STD_OUTPUT_HANDLE);
   SetConsoleTextAttribute(h,12);
     cout<<"BodyType= "<<bodyType<<endl;
     Vehicle<T1,T2>::showDetails();
 }
	
 ~SUV(){
     cout<<"Deleting SUV: ID="<<this->carID<<endl;
 }
};

//derived class
template<typename T1, typename T2>
class Hatchback : public Vehicle<T1,T2> {
public:
  T1 bodyType;

    Hatchback(T1 n,T2 m,T2 e,T2 p,T1 bt):Vehicle<T1,T2>(n,m,e,p), bodyType(bt){}
    
    void showDetails()override{
    	HANDLE h=GetStdHandle(STD_OUTPUT_HANDLE);
   SetConsoleTextAttribute(h,9);
     cout<<"BodyType= "<<bodyType<<endl;
     Vehicle<T1,T2>::showDetails();
 }
	
 ~Hatchback(){
     cout<<"Deleting Hatchback: ID="<<this->carID<<endl;
 }
};



class Customer{
 public:
  string name;
  int age;
  string cnic;
  string TaxType;
  int sd_price;
  
  
  Customer(){}
  Customer(string n,int a, string c, string tt,int sd):name(n),age(a),cnic(c),TaxType(tt),sd_price(sd){
  }
	
  
  void CustomerDetails(){
   cout<<"Customer Name: "<<name<<endl;
   cout<<"Age: "<<age<<endl;
   cout<<"CNIC: "<<cnic<<endl;
   cout<<"TaxType: "<<TaxType<<endl;
   
  }
  
  friend class Book;
  
};

//friend class of Vehicle & Customer
class Book {
 public:
  static int bookings;
 template<typename T1, typename T2>
 void BookCar( Customer c, Vehicle<T1,T2> v){
        cout<<"Car Name: "<<v.name<<" (BOOKED)\n"; 
        bookings++;
  }
  template<typename T1, typename T2>
 void TokenMoney(Vehicle<T1,T2> v){
  cout<<"Token Money: "<<v.ex_price*0.1<<endl;
 }

 void TaxCalculator(Customer c){
  if (c.TaxType=="Filer"||c.TaxType=="filer"){
   cout<<"Tax: "<<50000<<endl;
  }else{
   cout<<"Tax: "<<100000<<endl;
  }
 }  
};

int Book::bookings=0;

//profit/loss calculation
void salesCalculation(Vehicle<string,int>* v[], Customer c[]) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    ofstream fout("Sales Calculation.txt");
    if(!fout) cout<<"File Sales Calculation not opened\n";
    else{
    SetConsoleTextAttribute(h, 14);
    cout << "\n======= SALES PROFIT/LOSS REPORT =======" << endl;
    fout << "======= SALES PROFIT/LOSS REPORT =======" << endl;

    for (int i = 1; i <= Vehicle<string,int>::count; i++) {
        if (v[i] != NULL && c[i].name != "") {
            SetConsoleTextAttribute(h, 11);
            cout << "\n--- CAR ID " << i << " ---" << endl;
            fout << "\n--- CAR ID " << i << " ---" << endl;

            SetConsoleTextAttribute(h, 15);
            cout << "Ex Price: " << v[i]->ex_price << endl;
            cout << "Sold Price: " << c[i].sd_price << endl;
            fout << "Ex Price: " << v[i]->ex_price << endl;
            fout << "Sold Price: " << c[i].sd_price << endl;

            if (v[i]->ex_price > c[i].sd_price) {
                SetConsoleTextAttribute(h, 4);
                cout << "Loss: $" << v[i]->ex_price - c[i].sd_price << endl;
                fout << "Loss: $" << v[i]->ex_price - c[i].sd_price << endl;
            } 
            else if (c[i].sd_price > v[i]->ex_price) {
                SetConsoleTextAttribute(h, 10);
                cout << "Profit: $" << c[i].sd_price - v[i]->ex_price << endl;
                fout << "Profit: $" << c[i].sd_price - v[i]->ex_price << endl;
            } 
            else {
                SetConsoleTextAttribute(h, 7);
                cout << "No profit, no loss" << endl;
                fout << "No profit, no loss" << endl;
            }
        }
    }

    SetConsoleTextAttribute(h, 14);
    cout << "=====================================" << endl << endl;
    fout << "=====================================" << endl << endl;

    fout.close();
    SetConsoleTextAttribute(h, 10);
    cout << "Sales report saved to 'Sales Calculation.txt'" << endl; }
}

//accurate input handling
template <typename T1>
T1 safeInput(const string& statement) {
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    T1 value;
    while (true) {
        try {
            cout << statement;
            cin >> value;

            if (cin.fail()) {
                cin.clear();    
                cin.ignore();   
                SetConsoleTextAttribute(h, 4);
                throw "Invalid choice. Please try again.\n";
            }

            return value;        
        }
        catch (const char* message) {
            cout << message << endl;
            SetConsoleTextAttribute(h, 10);
        }
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
int main(){
 
 int id;
 int ex_price;
 int sd_price;
 int flag =0;
 int choice;
 HANDLE h=GetStdHandle(STD_OUTPUT_HANDLE);              

 SetConsoleTextAttribute(h,8); 
 cout<<" **************************************"<<endl;
 SetConsoleTextAttribute(h,3);  
 cout<<" VEHICLE SHOWROOM MANAGEMENT SYSTEM\n";
 SetConsoleTextAttribute(h,8);
 cout<<" **************************************"<<endl;
	
//runtime polymorphism
Vehicle<string, int>* v[100];
//already present vehicles
v[1] = new Sedan<string, int>("Civic", 2022, 1500, 550000, "Sedan");
v[2] = new SUV<string, int>("Grande", 2021, 1400, 670000, "SUV");   
v[3] = new Hatchback<string, int>("Revo", 2020, 1800, 180000, "Hatchback");

   
  Customer c[100];
  Book b[100];
 do{ 
	
 cout<<"*\n";
  SetConsoleTextAttribute(h,15);
 cout<<"1. Enter New Car\n2. Show Inventory\n3. Book A Car\n4. Compare Cars\n5. Showroom Information\n6. Show Net Profit/Loss\n7. Remove A Car\n8. Exit\n\n";
 cout<<"*\n";
 SetConsoleTextAttribute(h,10);
 choice = safeInput<int>("Please enter the number of your choice: ");
	
 switch(choice){
  case 1:{
    SetConsoleTextAttribute(h, 10);
	std::string name = safeInput<std::string>("Name: ");
	SetConsoleTextAttribute(h, 10);
	int model = safeInput<int>("Model: ");
	SetConsoleTextAttribute(h, 10);
	std::string bodyType = safeInput<std::string>("Body Type (Sedan, SUV, Hatchback): ");
	SetConsoleTextAttribute(h, 10);
	int engine = safeInput<int>("Engine: ");
	SetConsoleTextAttribute(h, 10);
	int ex_price = safeInput<int>("EX-Price: ");

      //sedan object
   if(bodyType=="Sedan"){
   v[Vehicle<string,int>::count]=new Sedan<string,int>(name,model,engine,ex_price,bodyType);
   }
   //SUV object
   else if(bodyType=="SUV"){
   v[Vehicle<string,int>::count]=new SUV<string,int>(name,model,engine,ex_price,bodyType);
   }
   //Hatchback object
   else if(bodyType=="Hatchback") {
   v[Vehicle<string,int>::count]=new Hatchback<string,int>(name,model,engine,ex_price,bodyType);
   }                                                                         
   else
   cout<<"Incorrect vehicle type!\n";
   
      
   break; 
  }
  
  case 2:{
	
   if(Vehicle<string,int>::count==0){
    cout<<"\nNo Cars yet!\n";
   }
  else{
   for(int i=1;i<=Vehicle<string,int>::count;i++){
   	//checks for no vehicle
    if(v[i] != NULL) 
        v[i]->showDetails();
      } }
   break;
  }
  
  case 3:{
  if(Vehicle<string,int>::count==0){
    HANDLE h=GetStdHandle(STD_OUTPUT_HANDLE);
  cout<<"\n\n";
  SetConsoleTextAttribute(h,4);
   cout<<"\nNo cars to book!\n";
  }
  else{
    int age;
            
    HANDLE h=GetStdHandle(STD_OUTPUT_HANDLE);
      cout<<"\n\n";
   SetConsoleTextAttribute(h,10);
   	std::string name=safeInput<std::string>("Enter Customer Name: ");
   		
    bool flagg=false;
    //exceptional handling for Age
	do{
	SetConsoleTextAttribute(h,10);
    age=safeInput<int>("Enter Age: ");
	
	try{
		if(age<18)  throw "Not Enough AGE to Book a Car!\nPlease ";
		flagg=true;
}
	catch(const char* msg){
		SetConsoleTextAttribute(h,4);
		cout<<msg;
	}
	catch(...){
		SetConsoleTextAttribute(h,4);
		cout<<"Unknown error detected\nPlease ";
	}
	}while(flagg==false);
            
            SetConsoleTextAttribute(h,10);
            std::string cnic=safeInput<std::string>("Enter CNIC: ");
            SetConsoleTextAttribute(h,10);
            std::string TaxType=safeInput<std::string>("Enter Tax Type(Filer/Non-Filer): ");
            SetConsoleTextAttribute(h,15);
            cout<<"\nAvailable cars (1 to "<<Vehicle<string,int>::count<<"):\n";
            for(int i=1;i<=Vehicle<string,int>::count;i++) {
             if(v[i] != NULL) 
                 cout<<i<<". "<<v[i]->getName()<<"\n";
            }
    do {
    	id = safeInput<int>("Enter the car ID which you wish to book: ");

    	if (id<1 || id>Vehicle<string, int>::count || v[id]==NULL)
        cout<<"Invalid ID!\nPlease ";

	} while(id<1 || id>Vehicle<string, int>::count || v[id]==NULL);

   SetConsoleTextAttribute(h,15);
	int sd_price = safeInput<int>("Enter the car Selling price (" + std::to_string(v[id]->ex_price) + "): ");
       
   if(id>0 && id<=Vehicle<string,int>::count){
    flag=1;
    
    SetConsoleTextAttribute(h,10);
        cout<<"\nBOOKING CONFIRMED!\n";
        //Customer object is created 
       c[id]=Customer(name,age,cnic,TaxType,sd_price);
    c[id].CustomerDetails();
    cout<<"Purchased Price :"<<c[id].sd_price<<endl;
    //car is booked and friend class function is called
       b[id].BookCar(c[id],*v[id]); 
       //token money calculated
       b[id].TokenMoney(*v[id]);
       //tax calculated
       b[id].TaxCalculator(c[id]); 
    }
        }
   break;
  }
  
  case 4:{
   int id1,id2,feature;
   
   for(int i=1;i<=Vehicle<string,int>::count;i++) {
    if(v[i] != NULL) 
        cout<<i<<". "<<v[i]->getName()<<"\n";
        }
   cout<<"Enter Car IDs you want to compare: \n";
   //validates input by accepting only available car IDs
    do {
    	id1 = safeInput<int>("Enter first carID: ");

    	if (id1<1 || id1>Vehicle<string, int>::count || v[id1]==NULL)
        cout<<"Invalid ID!\nPlease ";

	} while(id1<1 || id1>Vehicle<string, int>::count || v[id1]==NULL);
	do {
    	id2 = safeInput<int>("Enter second carID: ");

    	if (id2<1 || id2>Vehicle<string, int>::count || v[id2]==NULL)
        cout<<"Invalid ID!\nPlease ";

	} while(id2<1 || id2>Vehicle<string, int>::count || v[id2]==NULL);
   
  if((id1>0 && id1<=Vehicle<string,int>::count) && (id2>0 && id2<=Vehicle<string,int>::count)){
        feature=safeInput<int>("Enter feature to compare (1. Price, 2. Model, 3. Engine): ");
        v[id1]->compare(v[id2], feature);
   cout<<endl; }
  else{
   cout<<"Invalid CarIDs!\n";}
   break;
  }
  
   case 5:{
     SetConsoleTextAttribute(h,10);
      cout<<endl<<"===== SHOWROOM INFORMATION ====="<<endl;
      cout<<"SHOWROOM NAME: "<<Vehicle<string,int>::make<<endl;
      SetConsoleTextAttribute(h,14);
      cout<<"Head Office: Buch Villas, Multan"<<endl;
      SetConsoleTextAttribute(h,12);
      cout<<"Phone: +92-309-7552323"<<endl;
      cout<<"================================="<<endl<<endl;
      
      //checks if any vehicle is booked or not
      if(Book::bookings==0){
          cout<<"No bookings found yet!\n";
      }
      else{
          cout<<"===== CUSTOMER BOOKING RECORD ====="<<endl;
           cout << "Total Bookings: " << Book::bookings << endl;
          for(int i=1;i<=Vehicle<string,int>::count;i++){
              if(c[i].name != "" && v[i] != NULL) { 
              //display booked vehicles data for showroom record
                  cout<<"Booking ID: "<<i<<endl;
                  c[i].CustomerDetails();
                  cout<<"Car Details:"<<endl;
                  v[i]->showDetails();
              }
          }
      }
      break;
  }
  
 	case 6: {
 		//calculates profit/loss if any vehicle is booked or not
    if (flag == 1) {
    	//salesCalculation function call 
        salesCalculation(v, c);
    } else {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 4);
        cout << "No cars sold yet!" << endl;
    }
    break;
}

     case 7:{
      int id;
      
   for(int i=1;i<=Vehicle<string,int>::count;i++){
    	if(v[i] != NULL)
        	cout<<i<<". "<<v[i]->getName()<<"\n";
    }
      id=safeInput<int>("\nEnter ID of car to delete: ");
      if(id>0 && id<=Vehicle<string,int>::count && v[id]!=NULL){
          delete v[id];   //deleting object of vehicle having specific ID
          v[id]=NULL;     //sets v[id] to NULL to avoid dangling pointers & garbage value
          cout<<"Car deleted successfully.\n"; 
           }
         else{
          cout<<"Invalid car ID!\n";
   }
            break;
        }
    
     case 8:{
       SetConsoleTextAttribute(h,10);
      cout<<"Thank you for visiting Vehicle Showroom Management System!\n";
            break;
        }

        }
        
    }while(choice != 8);
     return 0; 
}

#include<iostream>
#include<vector>
#include<iomanip>
#include<ctime>
#include<fstream>
#include<string>
#include<cstdlib>
using namespace std;

class Vehicle
{
	private:
		string number;
		string type;
	protected:
		time_t entryTime;
	public:
		Vehicle(string num, string t){
			number=num;
			type=t;
			entryTime=time(0);
		}
		virtual double charge_cal(int hrs)=0;
		string getNumber(){return number;
		}
		string getType(){return type;
		}
		time_t getEntryTime(){return entryTime;
		}
		
};
class Car: public Vehicle{
	public:
		Car(string num): Vehicle(num,"Car"){
		}
		double charge_cal(int hrs){
		return hrs*50;
	}
};

class Bike: public Vehicle{
	public:
		Bike(string num): Vehicle(num,"Bike"){
		}
		double charge_cal(int hrs){
			return hrs*20;
		}
};


class ParkingLot{
	vector<Vehicle*>parkedVehicles;
	int capacity;
	public:
		ParkingLot(int c){
			capacity=c;
			
		}
	void park_vehicle(){
		if(parkedVehicles.size()>= (size_t)capacity){
			cout<<"SORRY! Parking full!! you cannot park now."<<endl;
			return;
		}
	
	string num,type;
	cout<<"Enter Vehicle Number: \n";
	cin>>num;
	cout<<"Enter Vehicle type(Car/ Bike): ";
	cin>>type;
	
	Vehicle*v=NULL;
	if(type=="Car" || type=="car" || type=="CAR")
	{
		v= new Car(num);
	}
	else if(type=="Bike" || type=="bike" || type=="BIKE"){
		v= new Bike(num);
	}
	else{
		cout<<"Invalid vehicle type!"<<endl;
		return;
	}
	parkedVehicles.push_back(v);
	cout<<type<<" number "<<num<<" parked successfully..\n";
	saveToFile();
	}
	void remove_vehicle(){
		string num;
		cout<<"Enter a vehicle number to remove: ";
		cin>>num;
		for(size_t i=0;i<parkedVehicles.size();i++){
			if(parkedVehicles[i]->getNumber()==num){
				time_t now =time(0);
				int hours=(int)difftime(now, parkedVehicles[i]->getEntryTime())/3600;
				if (hours <= 0) hours = 1;
                double charge = parkedVehicles[i]->charge_cal(hours);

                cout << "Vehicle Type: " << parkedVehicles[i]->getType() << endl;
                cout << "Parked Hours: " << hours << endl;
                cout << "Total Charge: " << charge << endl;
				
				ofstream hist("Car_history.txt", ios::app);
                hist << parkedVehicles[i]->getNumber() << " " 
                     << parkedVehicles[i]->getType() << " " 
                     << charge << " " << ctime(&now);
                hist.close();
                delete parkedVehicles[i];
                parkedVehicles.erase(parkedVehicles.begin() + i);
                cout << "Vehicle removed successfully.\n";
                saveToFile();
                return;
			}
			
		}
	}
	
	void view_vehicle() {
        cout << "\nCurrent Parked Vehicles:\n";
        for (size_t i = 0; i < parkedVehicles.size(); i++) {
            Vehicle* v = parkedVehicles[i];
            time_t entry = v->getEntryTime();
			cout <<"Number:"<< v->getNumber() << " Type-" << v->getType() <<
			 "["<< ctime(&entry)<<"]"<<endl; 
        }
        cout << "Occupied Slots: " << parkedVehicles.size() << "/" << capacity << endl;
    }
    
    void search_vehicle(){
    	string num;
    	bool found= false;
    	cout<<"Enter a num to search: ";
    	cin>>num;
    	for(size_t i = 0; i < parkedVehicles.size(); i++){
    		Vehicle* v=parkedVehicles[i];
    		if(v->getNumber()==num)
    		{
    			time_t entry=v->getEntryTime();
				cout<<"Vehicle Found here!"<<v->getType()<<" Entry time: "<<v->getEntryTime(); 
				found= true;
				break;
			}
		}
		if(!found)
		{
			cout<<"Vehicle not found!!";
		}
	}
	
	void view_history(){
		ifstream hist("Car_history.txt");
		string line;
		cout<<"Fully updated parking history..";
		while(getline(hist,line))
		{
			cout<<line<<endl;
		}
		hist.close();
	}
	
	void show_slots() {
        cout << "Total Slots: " << capacity << endl;
        cout << "Occupied Slots: " << parkedVehicles.size() << endl;
        cout << "Available Slots: " << capacity - parkedVehicles.size() << endl;
    }
    
    void saveToFile(){
    	ofstream pfile("Parking data.txt");
    	for (size_t i = 0; i < parkedVehicles.size(); i++) {
            Vehicle* v = parkedVehicles[i];
            pfile<<v->getNumber()<<"\t"<<v->getType()<<"\t"<<v->getEntryTime()<<endl;
		}
	}
	void loadFromFile() {
    ifstream infile("Parking data.txt");
    if (!infile.is_open()) {
        cout << "No previous data found.\n";
        return;
    }

    string num, type;
    time_t timeVal;

    while (infile >> num >> type >> timeVal) {
        Vehicle* v = NULL;

        if (type == "Car") {
            v = new Car(num);
        } else if (type == "Bike") {
            v = new Bike(num);
        }

        if (v != NULL) {
            struct Accessor : public Vehicle {
                Accessor(string n, string t2) : Vehicle(n, t2) {}
                void setTime(time_t t) { entryTime = t; }
            };

            Accessor* acc = static_cast<Accessor*>(v);
            acc->setTime(timeVal);

            parkedVehicles.push_back(v);
        }
    }

    infile.close();
    cout << "Previous data loaded successfully.\n";
}

};

void parkingMenu(){
	cout << "\n====== SMART PARKING SYSTEM ======\n";
    cout << "1. Park a Vehicle\n";
    cout << "2. Remove a Vehicle\n";
    cout << "3. View Parked Vehicles\n";
    cout << "4. Search Vehicle by Number\n";
    cout << "5. View Parking History\n";
    cout << "6. Show Available Slots\n";
    cout << "7. Exit\n";
    cout << "Enter your choice: ";
}
int main(){
	ParkingLot lot(10);
	lot.loadFromFile();
	int ch;
	while(true){
		parkingMenu();
		cin>>ch;
		switch(ch){
			case 1:
				lot.park_vehicle();
				break;
			case 2:
				lot.remove_vehicle();
				break;
			case 3:
				lot.view_vehicle();
				break;
			case 4:
				lot.search_vehicle();
				break;
			case 5:
				lot.view_history();
				break;
			case 6:
				lot.show_slots();
				break;
			case 7:
				cout<<"Thank you..Exiting!"<<endl;
				exit(0);
				break;return 0;
			default:
				cout<<"Invalid choice..try again.."<<endl;
	    }
	}
	
}


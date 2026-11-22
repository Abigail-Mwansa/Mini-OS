#include<iostream>
#include<vector>
using namespace std;

struct Process{
    int pid;
    string name;
    int priority;
    int burstTime;
    int arrivalTime;
};

//Global process list
vector<Process>processes;
int nextPID = 1;

//FUNCTION TO CREATE A PROCESS
void createProcess(){
    Process newProcess;

    newProcess.pid = nextPID;

    cout<<"\nEnter Process Name: ";
    cin>>newProcess.name;
    cout<<"\nEnter Process Priority: ";
    cin>>newProcess.priority;
    cout<<"\nEnter Process Burst Time: ";
    cin>>newProcess.burstTime;
    cout<<"\nEnter Process Arrival Time: ";
    cin>>newProcess.arrivalTime;

    processes.push_back(newProcess);

    nextPID++;

    cout<<"\nProcess Created Successfully!"<<endl;
    cout<<"Process PID: "<<newProcess.pid<<endl;

}

//FUNCTION TO DISPLAY ALL PROCESSES
void displayProcess(){
    if(processes.empty()){
        cout<<"\nNo Processes Available."<<endl;
    }
    else{
        cout<<"\n-------PROCESS LIST------"<<endl;
        for(int i = 0;i<processes.size();i++){
            cout<<"\n Process ID: "<<processes[i].pid;
            cout<<"\n Process Name: "<<processes[i].name;
            cout<<"\n Process Priority: "<<processes[i].priority;
            cout<<"\n Process Burst Time: "<<processes[i].burstTime;
            cout<<"\n Process Arrival Time: "<<processes[i].arrivalTime;
        }
    }
}

//FUNCTION FOR PROCESS MANAGEMENT
void p
rocessManagement(){
    int choice;
    do{
        cout<<"\n---------PROCESS MANAGENT-------"<<endl;
        cout<<"1. Create Process"<<endl;
        cout<<"2. Display Processes"<<endl;
        cout<<"3. Return to Main Menu"<<endl;

        cout<<"Enter your choice: ";
        cin>>choice;

        switch(choice){
        case 1: createProcess();
        break;
        case 2: displayProcess();
        break;
        case 3: cout<<"\nReturning to Main Menu....."<<endl;
        break;
        default: cout<<"\nInvalid choice Please Try Again."<<endl;
        }
    }while(choice =! 3);
}
//function to display the main menu
void displayMenu(){
    cout<<"\n-------------MiniOS MAIN MENU------------"<<endl;
    cout<<"1.Process Management"<<endl;
    cout<<"2.CPU Scheduling"<<endl;
    cout<<"3.Memory Management"<<endl;
    cout<<"4.Deadlock Management"<<endl;
    cout<<"5.File Management"<<endl;
    cout<<"6.Input/Output Management"<<endl;
    cout<<"7.Exit MiniOS"<<endl;

    cout<<"Enter your choice: ";

}

    //MAIN FUNCTION
int main(){
        int choice;
        cout<<"-------------------------------------------"<<endl;
        cout<<"------------------WELCOME TO MiniOS----------------"<<endl;
        cout<<"-----------------OPERATING SYSTEM SIMULATOR---------"<<endl;
        cout<<"------------------------------------------------"<<endl;

        do{
            displayMenu();
            cin>>choice;
            switch(choice){
                case 1: processManagement();
                break;
                case 2: cout<<"\nCPU Scheduling Selected"<<endl;
                break;
                case 3: cout<<"\nMemory Management Selected"<<endl;
                break;
                case 4: cout<<"\nDeadlock Management Selected"<<endl;
                break;
                case 5: cout<<"\nFile Management Selected"<<endl;
                break;
                case 6: cout<<"\nInput/Output Management Selected"<<endl;
                break;
                case 7: cout<<"\nExiting MiniOS."<<endl;
                break;
                default: cout<<"\nInvalid choice.Please Try again."<<endl;
            }
        }while(choice =! 7);

}

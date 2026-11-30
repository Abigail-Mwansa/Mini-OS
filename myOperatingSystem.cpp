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
void processManagement(){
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
//FUNCTION TO PERFORM CPU SCHEDULING
void runScheduling(int algorithm){
    if(processes.empty()){
        cout<<"\n No processes found for scheduling."<<endl;
    }
    vector<bool>completed(processes.size(), false);
    int currentTime = 0;
    int completedCount = 0;
    int totalWaitingTime = 0;
    int totalTurnaroundTime = 0;

    int selected;

    cout<<"\n--------CPU SCHEDULING--------"<<endl;
    if(algorithm == 1){
        cout<<"Algorithm: FCFS"<<endl;
    }
    else if(algorithm == 2){
            cout<<"Algorithm: SJF"<<endl;
        }
    else if(algorithm == 3){
            cout<<"Algorithm: Priority Scheduling"<<endl;
        }
        while(completedCount < processes.size()){
            selected = -1;
            //finding the next process
            for(int i = 0;i<processes.size();i++){
                if(completed[i] == false && processes[i].arrivalTime <= currentTime){
                    if(selected == -1){
                        selected = i;
                    }else {
                       //The FCFS Selection
                       if(algorithm == 1){
                           if(processes[i].arrivalTime < processes[selected].arrivalTime){
                            selected = i;
                           }
                       }
                       //FOR SJF SELECTION
                       else if(algorithm == 2){
                          if(processes[i].burstTime < processes[selected].burstTime){
                          selected = i;
                          }
                          else if(processes[i].burstTime == processes[selected].burstTime){
                            if(processes[i].arrivalTime < processes[selected].arrivalTime){
                                selected = i;
                            }
                          }
                       }
                       //FOR PRIORITY SELECTION
                       else if(algorithm == 3){
                        if(processes[i].priority < processes[selected].priority){
                            selected = i;
                        }
                        else if(processes[i].priority == processes[selected].priority){
                           if(processes[i].arrivalTime < processes[selected].arrivalTime){
                                selected = i;
                           }
                       }

                    }

                }
            }
        }
    //Handling CPU Idle Time
    if(selected == -1){
       int nextArrival = -1;
       for(int i = 0;i<processes.size();i++){
        if(completed[i] == false){
            if(nextArrival == -1 || processes[i].arrivalTime <= nextArrival){
                nextArrival = processes[i].arrivalTime;
            }
        }
       }
       cout<<"\nCPU is idle from"<<currentTime<<" to "<<nextArrival<<endl;
       currentTime = nextArrival;
       continue;
    }
    //CALCULATING SCHEDULING TIMES
    int startTime = currentTime;
    int waitingTime = startTime - processes[selected].arrivalTime;
    int completionTime = startTime + processes[selected].burstTime;
    int turnAroundTime = completionTime - processes[selected].arrivalTime;

    //Display process execution
    cout<<"\nProcess: "<<processes[selected].name<<endl;
    cout<<"PID: "<<processes[selected].pid<<endl;
    cout<<"Start Time: "<<startTime<<endl;
    cout<<"Completion Time: "<<completionTime<<endl;
    cout<<"Waiting Time: "<<waitingTime<<endl;
    cout<<"TurnAround Time: "<<turnAroundTime<<endl;

    //Updating Totals
    totalWaitingTime += waitingTime;
    totalTurnaroundTime += totalTurnaroundTime;

    completed[selected] = true;

    completedCount++;
    //moving cpu time forward
    currentTime = completionTime;
    }
    //calculating Averages
    double averageWaitingTime = (double) totalWaitingTime/ processes.size();
    double averageTurnaroundTime = (double) totalTurnaroundTime/ processes.size();

    cout<<"\n-----------The Scheduling Summary--------------"<<endl;
    cout<<"Total Waiting Time: "<<totalWaitingTime<<endl;
    cout<<"Total Turnaround Time: "<<totalTurnaroundTime<<endl;
    cout<<"Average Waiting Time: "<<averageWaitingTime<<endl;
    cout<<"TAverage Turnaround Time: "<<averageTurnaroundTime<<endl;

}
//Function To Display CPU Scheduling Menu
void cpuScheduling(){
    int choice;
    do{
        cout<<"\n-----------CPU SCHEDULING---------"<<endl;
        cout<<"1. FCFS Scheduling"<<endl;
        cout<<"2. SJF Scheduling"<<endl;
        cout<<"3. Priority Scheduling"<<endl;
        cout<<"4. Return to Main Menu"<<endl;

        cout<<"Enter your choice: ";
        cin>>choice;

        switch(choice){
            case 1: runScheduling(1);
            break;
            case 2: runScheduling(2);
            break;
            case 3: runScheduling(3);
            break;
            case 4:
                cout<<"\nReturning to Main Menu...."<<endl;
                break;
                default: cout<<"\nInvalid Choice Please Try Again."<<endl;
        }
    }while(choice != 4);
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
                case 2: cpuScheduling();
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

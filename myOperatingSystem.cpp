#include<iostream>
#include<vector>
using namespace std;

struct ResourceInfo{
    int pid;
    int allocatedA;
    int allocatedB;
    int requestA;
    int requestB;
};
vector<ResourceInfo>resourceTable;
int availableA = 0;
int availableB = 0;

struct memoryBlock{
    int blockID;
    int size;
    int processID;
    bool allocated;
};
vector<memoryBlock>memoryBlocks;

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
    }while(choice != 3);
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

//INITIALISING MEMORY BLOCKS
void initialiseMemory(){
    memoryBlock block1 = {1, 100, -1,false};
    memoryBlock block2 = {2, 300, -1,false};
    memoryBlock block3 = {3, 400, -1,false};

    memoryBlocks.push_back(block1);
    memoryBlocks.push_back(block2);
    memoryBlocks.push_back(block3);
}

//MEMORY ALLOCATION FUNCTION
void allocateMemory(){
    int pid;
    int requestedSize;

    cout<<"\nEnter Process ID: ";
    cin>>pid;
    cout<<"\nEnter Memory Required: ";
    cin>>requestedSize;

    for(int i=0;i<memoryBlocks.size();i++){
        if(memoryBlocks[i].allocated == false && memoryBlocks[i].size >= requestedSize){
            memoryBlocks[i].allocated == true;
            memoryBlocks[i].processID = pid;

            cout<<"\nMemory allocated Successfully!"<<endl;
            cout<<"Block ID: "<<memoryBlocks[i].blockID<<endl;
            return;
        }
    }
    cout<<"Memory allocation failed!"<<endl;
}
//MEMORY DEALLOCATION
void deallocateMemory(){
    int pid;
    cout<<"Enter Process ID: ";
    cin>>pid;

    for(int i = 0;i<memoryBlocks.size();i++){
        if(memoryBlocks[i].processID == pid){
            memoryBlocks[i].allocated == false;
            memoryBlocks[i].processID = -1;
            cout<<"Memory deallocated successfully!"<<endl;
            return;
        }
    }
    cout<<"\nProcess Not Found in memory."<<endl;
}
//DISPLAYING MEMORY STATUS
void displayMemory(){
    cout<<"\n-----Memory Status-----\n";
    for(int i=0;i<memoryBlocks.size();i++){
        cout<<"\nMemory Block Id: "<<memoryBlocks[i].blockID<<endl;
        cout<<"\nMemory Size: "<<memoryBlocks[i].size<<"KB"<<endl;

        if(memoryBlocks[i].allocated == true){
            cout<<"Status: Allocated"<<endl;
            cout<<"Process ID: "<<memoryBlocks[i].processID<<endl;
        }
        else{
            cout<<"Status: Free"<<endl;
        }

    }
}
//MEMORY MANAGEMENT MENU
void memoryManagement(){
    int choice;
    do{
        cout<<"\n----MEMORY MANAGEMENT----\n";
        cout<<"1.Allocate Memory\n";
        cout<<"2.Deallocate Memory\n";
        cout<<"3.Display Memory Status\n";
        cout<<"4.Return to Main Menu\n";

        cout<<"Enter choice: ";
        cin>>choice;

        switch(choice){
            case 1:allocateMemory();
            break;
            case 2:deallocateMemory();
            break;
            case 3:displayMemory();
            break;
            case 4:
                cout<<"Returning to Main Menu....\n";
                break;

            default:
                cout<<"Invalid choice!\n";
        }
    }while(choice != 4);
}
//THE PROCESS RESOURCE INFORMATION
void enterResourceInfo(){
    ResourceInfo newInfo;

    cout<<"Enter Process ID: ";
    cin>>newInfo.pid;
    cout<<"Enter allocated Resource A: ";
    cin>>newInfo.allocatedA;
    cout<<"Enter allocated Resource B: ";
    cin>>newInfo.allocatedB;
    cout<<"Enter Requested for Resource A: ";
    cin>>newInfo.requestA;
    cout<<"Enter Requested for Resource B: ";
    cin>>newInfo.requestB;

    resourceTable.push_back(newInfo);

    cout<<"Resource Information Added Successfully!"<<endl;
}
//SETTING AVAILABLE RESOURCES
void setAvailableResources(){
    cout<<"Enter available Resource A: ";
    cin>>availableA;
    cout<<"Enter available Resource B: ";
    cin>>availableB;
    cout<<"Available Resources Updated!"<<endl;
}
//DISPLAYING THE RESOURCE INFORMATION
void displayResourceInfo(){
    cout<<"\n-------THE RESOURCES INFORMATION-------\n";
    for(int i = 0;i<resourceTable.size();i++){
        cout<<"Process ID: "<<resourceTable[i].pid<<endl;
        cout<<"Allocated A: "<<resourceTable[i].allocatedA<<endl;
        cout<<"Allocated B: "<<resourceTable[i].allocatedB<<endl;
        cout<<"Requested A: "<<resourceTable[i].requestA<<endl;
        cout<<"Requested B: "<<resourceTable[i].requestB<<endl;
        cout<<endl;

    }
    cout<<"Available A: "<<availableA<<endl;
    cout<<"Available B: "<<availableB<<endl;
}
//DETECTING DEADLOCK
void detectDeadlock(){
    if(resourceTable.empty()){
        cout<<"No process resource information available!"<<endl;
    }
    int workA = availableA;
    int workB = availableB;
    vector<bool>finished(resourceTable.size(), false);
    bool progress = true;

    while(progress == true){
        progress = false;
        for(int i = 0;i<resourceTable.size();i++){
            if(finished[i] == false && resourceTable[i].requestA <= workA && resourceTable[i].requestB <= workB){
                workA += resourceTable[i].allocatedA;
                workB += resourceTable[i].allocatedB;

                finished[i] = true;
                progress = true;
                cout<<"Process "<<resourceTable[i].pid<<" can complete."<<endl;
            }
        }
    }
    bool deadlockFound = false;

    for(int i = 0;i<resourceTable.size();i++){
        if(finished[i] == false){
            cout<<"Process "<<resourceTable[i].pid<<" is deadlocked."<<endl;
            deadlockFound = true;
        }
    }
    if(deadlockFound == false){
        cout<<"No deadlock detected! "<<endl;
    }
}
//DEADLOCK MANAGEMENT MENU
void deadlockManagement(){
    int choice;
    do{
        cout<<"\n=====DEADLOCK MANAGEMENT=====\n";
        cout<<"1.Enter Process Resource Information\n";
        cout<<"2.Set Available Resources\n";
        cout<<"3.Display Resource Information\n";
        cout<<"4.Detect Deadlock\n";
        cout<<"5.Return to Main Menu\n";
        cout<<"Enter Choice: ";
        cin>>choice;
         switch(choice){
             case 1: enterResourceInfo();
             break;
             case 2: setAvailableResources();
             break;
             case 3: displayResourceInfo();
             break;
             case 4: detectDeadlock();
             break;
             case 5: cout<<"Returning to main menu....."<<endl;
             break;
             default: cout<<"Invalid choice!"<<endl;
         }
    }while(choice != 5);
}
//MAIN FUNCTION
int main(){

        initialiseMemory();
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
                case 3: memoryManagement();
                break;
                case 4: deadlockManagement();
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

#include <stdio.h>

//      FCFS FUNCTION

void fcfs() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int pid[n], arr[n], burst[n];
    int start[n], finish[n], wait[n], tat[n];

    for (int i = 0; i < n; i++) {
        pid[i] = i + 1;
        printf("\nP%d Arrival: ", pid[i]);
        scanf("%d", &arr[i]);
        printf("P%d Burst: ", pid[i]);
        scanf("%d", &burst[i]);
    }

    // Sorting by arrival
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int t;

                t = arr[j]; arr[j] = arr[j+1]; arr[j+1] = t;
                t = burst[j]; burst[j] = burst[j+1]; burst[j+1] = t;
                t = pid[j]; pid[j] = pid[j+1]; pid[j+1] = t;
            }
        }
    }

    int time = 0;
    for (int i = 0; i < n; i++) {
        if (time < arr[i])
            time = arr[i];

        start[i] = time;
        finish[i] = time + burst[i];
        time = finish[i];

        wait[i] = start[i] - arr[i];
        tat[i]  = finish[i] - arr[i];
    }

    printf("\n=========== FCFS Results ===========\n");
    printf("PID\tArr\tBurst\tStart\tFinish\tWait\tTAT\n");

    float avg_wait = 0, avg_tat = 0;

    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               pid[i], arr[i], burst[i],
               start[i], finish[i], wait[i], tat[i]);

        avg_wait += wait[i];
        avg_tat  += tat[i];
    }

    avg_wait /= n;
    avg_tat  /= n;

    printf("\nAverage Waiting Time: %.2f", avg_wait);
    printf("\nAverage Turnaround Time: %.2f\n", avg_tat);
    printf("\nExecution Order: ");
    for (int i = 0; i < n; i++) {
        printf("P%d", pid[i]);
        if (i < n - 1) printf(" -> ");
    }
    printf("\n");
}




//    PRIORITY FUNCTION 

void priority_scheduling() {

    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int pid[n], burst[n], prio[n];
    int start[n], finish[n], wait[n], tat[n];

    for (int i = 0; i < n; i++) {
        pid[i] = i + 1;

        printf("\nP%d Burst: ", pid[i]);
        scanf("%d", &burst[i]);

        printf("P%d Priority (smaller runs first): ", pid[i]);
        scanf("%d", &prio[i]);
    }

    // Sort by priority  
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (prio[j] > prio[j + 1]) {
                int t;

                t = prio[j];  prio[j]  = prio[j+1];  prio[j+1] = t;
                t = burst[j]; burst[j] = burst[j+1]; burst[j+1] = t;
                t = pid[j];   pid[j]   = pid[j+1];   pid[j+1]   = t;
            }
        }
    }

    int time = 0;

 
    for (int i = 0; i < n; i++) {
        start[i] = time;
        finish[i] = time + burst[i];
        time = finish[i];

        wait[i] = start[i];
        tat[i] = wait[i] + burst[i];
    }

    printf("\n=========== PRIORITY Results ===========\n");
    printf("PID\tBurst\tPrio\tStart\tFinish\tWait\tTAT\n");

    float avg_wait = 0, avg_tat = 0;

    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               pid[i], burst[i], prio[i],
               start[i], finish[i], wait[i], tat[i]);

        avg_wait += wait[i];
        avg_tat  += tat[i];
    }

    avg_wait /= n;
    avg_tat  /= n;

    printf("\nAverage Waiting Time: %.2f", avg_wait);
    printf("\nAverage Turnaround Time: %.2f\n", avg_tat);

 
    printf("\nExecution Order: ");
    for (int i = 0; i < n; i++) {
        printf("P%d", pid[i]);
        if (i < n - 1) printf(" -> ");
    }
    printf("\n");
}




//     SJF FUNCTION 

void sjf() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int pid[n], arrival[n], burst[n];
    int start[n], finish[n], wait[n], tat[n];


    for (int i = 0; i < n; i++) {
        pid[i] = i + 1;

        printf("\nP%d Arrival: ", pid[i]);
        scanf("%d", &arrival[i]);

        printf("P%d Burst: ", pid[i]);
        scanf("%d", &burst[i]);
    }

    // Sort by burst time
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (burst[j] > burst[j + 1]) {
                int t;

                t = burst[j];   burst[j] = burst[j+1]; burst[j+1] = t;
                t = arrival[j]; arrival[j] = arrival[j+1]; arrival[j+1] = t;
                t = pid[j];     pid[j] = pid[j+1];         pid[j+1] = t;
            }
        }
    }


    int time = 0;

    for (int i = 0; i < n; i++) {

        if (time < arrival[i])   
            time = arrival[i];

        start[i] = time;
        finish[i] = time + burst[i];
        time = finish[i];

        wait[i] = start[i] - arrival[i];
        tat[i]  = finish[i] - arrival[i];
    }

    printf("\n=========== SJF Results ===========\n");
    printf("PID\tArr\tBurst\tStart\tFinish\tWait\tTAT\n");

    float avg_wait = 0, avg_tat = 0;

    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               pid[i], arrival[i], burst[i],
               start[i], finish[i], wait[i], tat[i]);

        avg_wait += wait[i];
        avg_tat  += tat[i];
    }

    avg_wait /= n;
    avg_tat  /= n;

    printf("\nAverage Waiting Time: %.2f", avg_wait);
    printf("\nAverage Turnaround Time: %.2f\n", avg_tat);

    // execution order
    printf("\nOrder: ");
    for (int i = 0; i < n; i++) {
        printf("P%d", pid[i]);
        if (i < n - 1) printf(" -> ");
    }
    printf("\n");
}





//      ROUND ROBIN FUNCTION


void round_robin() {

    int n, quantum;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int pid[n], burst[n];

    for (int i = 0; i < n; i++) {
        pid[i] = i + 1;

        printf("P%d Burst: ", pid[i]);
        scanf("%d", &burst[i]);

    }

    printf("Enter Quantum: ");
    scanf("%d", &quantum);
    

    int i=0;
    int count=0;


while (count < n) {

    if (burst[i] > 0) {            
        printf("P%d", pid[i]);

        burst[i] -= 2;             

        if (burst[i] <= 0) {      
            count++;
        }

        if (count < n) printf(" -> ");
    }

    if (i == n - 1)
        i = 0;
    else
        i++;
}
}





int main() {

    int choice;

    printf("\nChoose Scheduling Algorithm:\n");
    printf("1. FCFS\n");
    printf("2. Priority Scheduling\n");
    printf("3. Shortest Job First (SJF)\n");
    printf("4. Round Robin (RR)\n\n");

    printf("Enter choice: ");
    scanf("%d", &choice);

    if (choice == 1) fcfs();
    else if (choice == 2) priority_scheduling();
    else if (choice == 3) sjf();
    else if (choice == 4) round_robin();
    else printf("Invalid choice!");

    return 0;
}

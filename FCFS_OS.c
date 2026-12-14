#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include<limits.h>
#include<string.h>
#include <windows.h>



typedef enum{
    NEW,
    READY,
    RUNNING,
    WAITING,
    TERMINATED
}ProcessState;

typedef struct PCB
{
     int PID;
     char name[51];

     int burstTime;
     int remTime;

     int ioSTime;
     int ioDuration;
     int ioRemaining;

     int cpuExecuted;
     int ioElapsed;

     int completionTime;

     bool ioTriggered;
     bool killed;

     ProcessState state;

    struct  PCB *hashnext;
    struct PCB *queuenext;
}PCB;

typedef struct {
    int PID;
    int killTime;
}KillEvent;

PCB* hashTable[1009];

PCB *readyFront = NULL;
PCB *readyRear = NULL;

PCB *waitingFront = NULL;
PCB *waitingRear = NULL;

PCB *terminatedFront = NULL;
PCB *terminatedRear = NULL;

int readySize = 0;
int waitingSize = 0;
int terminatedSize = 0;

int currentTime = 0;

int hashFunction(int PID)
{
    return PID%1009;
}

PCB *searchProcess(int PID)
{
    int index = hashFunction(PID);
    PCB*temp = hashTable[index];

    while(temp != NULL)
    {
        if(temp->PID == PID)
        {
            return temp;
        }
        temp = temp->hashnext;
    }
    return NULL;
}

bool insertProcess(PCB *p)
{
    if(searchProcess(p->PID) != NULL)
    {
        return false;
    }

    int index = hashFunction(p->PID);
    p->hashnext = hashTable[index];

    hashTable[index] = p;
    return true;
}

void enqueue(PCB **front,PCB **rear,int *size,PCB *p)
{
    p->queuenext = NULL;

    if(*front == NULL)
    {
        *rear = p;
        *front = p;
    }
    else{
        (*rear)->queuenext = p;
        *rear = p;
    }
    (*size)++;
}

PCB *dequeue(PCB **front,PCB **rear,int *size)
{
    if(*front == NULL)
    {
        return NULL;
    }

    PCB *temp = *front;

    *front = temp->queuenext;

    if(*front == NULL)
    {
        *rear = NULL;
    }

    temp->queuenext = NULL;
    (*size)--;

    return temp;
}

bool removeFronQueue(PCB **front,PCB **rear,int *size,int PID)
{
     
    PCB* curr = *front;
    PCB *prev = NULL;

    while(curr != NULL)
    {
       if(curr->PID == PID)
       {
         if(prev == NULL)
         {
            *front = curr->queuenext;
         }
         else 
         {
            prev->queuenext = curr->queuenext;
         }

         if(curr == *rear)
         {
            *rear = prev;
         }
         curr->queuenext = NULL;

         (*size)--;
         return true;
       }
       prev = curr;
       curr = curr->queuenext;
    }
    return false;
}

PCB *createProcess(char *name,int PID,int burstTime,int ioSTime,int ioDuration)
{
    if(PID <=0 || burstTime<=0||ioSTime<0 || ioDuration<0)
    {
        printf("Invalid process details.\n");
        return NULL;
    }

    if(ioDuration>0 && (ioSTime == 0 || ioSTime >= burstTime))
    {
        printf("Invalid I/O details for PID %d.\n",PID);
        return NULL;
    }

    PCB *p = calloc(1,sizeof(PCB));

    if(p == NULL)
    {
        printf("Memory allocation failed.\n");
        exit(1);
    }

    p->PID = PID;

    strcpy(p->name,name);

    p->burstTime = burstTime;
    p->remTime = burstTime;

    p->ioSTime = ioSTime;
    p->ioDuration = ioDuration;
    p->ioRemaining = ioDuration;

    p->cpuExecuted = 0;
    p->ioElapsed = 0;

    p->completionTime = 0;

    p->ioTriggered = false;
    p->killed = false;

    p->state = READY;

    p->hashnext = NULL;
    p->queuenext = NULL;

    return p;
}

void displayProcess(PCB *p)
{
    if(p == NULL)
    {
        return;
    }

    printf("PID: %d | Name: %s | CPU Remaining: %d |",p->PID,p->name,p->remTime);

    printf("IO Remaining: %d | State: ",p->ioRemaining);

    switch(p->state)
    {
        case NEW:
            printf("NEW");
            break;

        case READY:
            printf("READY");
            break;

        case RUNNING:
            printf("RUNNING");
            break;

        case WAITING:
            printf("WAITING");
            break;

        case TERMINATED:
            printf("TERMINATED");
            break;
    }
    printf("\n");
}

void displayQueue(PCB *front,char *name)
{
    PCB *temp = front;
    printf("%s: ",name);

    while(temp != NULL)
    {
        printf("%d-> ",temp->PID);

        temp = temp->queuenext;
    }
    printf("NULL\n");
}

void displaySystemState(PCB *running)
{
    printf("\n====== TIME %d ========\n",currentTime);

    if(running != NULL)
    {
        displayProcess(running);
    }
    else{
        printf("CPU: IDLE\n");
    }

    displayQueue(readyFront, "READY");

    displayQueue(waitingFront, "WAITING");

    displayQueue(terminatedFront, "TERMINATED");

    printf("=============================\n");
}

void terminateProcess(PCB *p,bool killed, int time)
{
      if(p == NULL || p->state == TERMINATED)
      {
        return;
      }

      p->state = TERMINATED;

      p->killed = killed;

      p->completionTime = time;

      enqueue(&terminatedFront,&terminatedRear,&terminatedSize,p);

      if(killed)
      {
        printf("[TIME %d] PID %d KILLED\n",time,p->PID);
      }
      else{
        printf("[TIME %d] PID %d COMPLETED\n",
               time, p->PID);
      }
}


void applyKillEvent(KillEvent event,PCB **running)
{
    PCB *p = searchProcess(event.PID);
    if(p == NULL)
    {
        printf("[TIME %d] PID %d NOT FOUND\n",
               currentTime, event.PID);
        return;
    }

    if(p->state == TERMINATED)
        return;

    printf("[TIME %d] KILL EVENT PID %d\n",
           currentTime, event.PID);


    removeFronQueue(&readyFront,&readyRear,&readySize,event.PID);

    removeFronQueue(&waitingFront,&waitingRear,&waitingSize,event.PID);


    if(*running != NULL &&
       (*running)->PID == event.PID)
    {
        *running = NULL;
    }

    terminateProcess(p, true, currentTime);

}

void updateIO()
{
    int count = waitingSize;

    for(int i=0;i<count;i++)
    {
        PCB *p = dequeue(&waitingFront,
                         &waitingRear,
                         &waitingSize);

        if(p == NULL)
            break;

        p->ioRemaining--;

        p->ioElapsed++;

        printf("[IO] PID %d | Remaining: %d\n",
               p->PID, p->ioRemaining);

        if(p->ioRemaining == 0)
        {
            p->state = READY;

            printf("[IO COMPLETE] PID %d\n", p->PID);

            enqueue(&readyFront, &readyRear,
                    &readySize, p);
        }
        else
        {
            enqueue(&waitingFront, &waitingRear,
                    &waitingSize, p);
        }
    }
}

int compareEvents(const void *a,const void *b)
{
    KillEvent *x = (KillEvent *)a;
    KillEvent *y = (KillEvent *)b;

    if(x->killTime < y->killTime)
        return -1;

    if(x->killTime > y->killTime)
        return 1;

    return 0;
}
void scheduler(KillEvent events[],
               int eventCount,
               int totalProcesses)
{
    PCB *running = NULL;

    int killIndex = 0;

    while(terminatedSize < totalProcesses)
    {

        while(killIndex < eventCount &&
              events[killIndex].killTime == currentTime)
        {
            applyKillEvent(events[killIndex], &running);

            killIndex++;
        }

        if(terminatedSize == totalProcesses)
            break;

        if(running == NULL)
        {
            running = dequeue(&readyFront, &readyRear,
                              &readySize);

            if(running != NULL)
            {
                running->state = RUNNING;

                printf("\n[TIME %d] CPU SELECTED PID %d (%s)\n",
                       currentTime,
                       running->PID,
                       running->name);
            }
        }

        if(running != NULL)
        {
            running->cpuExecuted++;

            running->remTime--;

            printf("[CPU] PID %d | Executed: %d | Remaining: %d\n",
                   running->PID,
                   running->cpuExecuted,
                   running->remTime);
        }

        updateIO();

        if(running != NULL)
        {
            PCB *p = running;

            if(!p->ioTriggered &&
               p->cpuExecuted == p->ioSTime &&
               p->ioDuration > 0)
            {
                p->ioTriggered = true;

                p->state = WAITING;

                printf("[TIME %d] PID %d BLOCKED FOR I/O\n",
                       currentTime + 1, p->PID);

                enqueue(&waitingFront, &waitingRear,
                        &waitingSize, p);

                running = NULL;
            }

            else if(p->remTime == 0)
            {
                terminateProcess(p, false, currentTime + 1);

                running = NULL;
            }
        }

        currentTime++;

        displaySystemState(running);

        if(terminatedSize < totalProcesses)
            Sleep(1000);
    }
}


void displayReport()
{
    printf("\n============== FINAL REPORT ==============\n");

    printf("%-8s %-12s %-8s %-8s %-16s %-12s %-10s\n",
           "PID", "NAME", "CPU", "IO",
           "STATUS", "TURNAROUND", "WAITING");

    printf("--------------------------------------------------------------------------\n");

    while(terminatedFront != NULL)
    {
        PCB *p = dequeue(&terminatedFront,
                         &terminatedRear,
                         &terminatedSize);

        if(p->killed)
        {
            printf("%-8d %-12s %-8d %-8d KILLED at %-7d %-10s\n",
                   p->PID,
                   p->name,
                   p->burstTime,
                   p->ioDuration,
                   p->completionTime,
                   "-");
        }
        else
        {
            int turnaround = p->completionTime;


            int waiting = turnaround - p->burstTime;

            printf("%-8d %-12s %-8d %-8d %-16s %-12d %-10d\n",
                   p->PID,
                   p->name,
                   p->burstTime,
                   p->ioDuration,
                   "OK",
                   turnaround,
                   waiting);
        }
    }

    printf("==========================================\n");
}


bool parseInteger(char *str, int *value)
{
    char *end;

    long num = strtol(str, &end, 10);

    if(str == end || *end != '\0' ||
       num < INT_MIN || num > INT_MAX)
        return false;

    *value = (int)num;

    return true;
}


int main()
{
    KillEvent *events = NULL;

    int eventCount = 0;
    int eventCapacity = 0;

    int totalProcesses = 0;

    char line[256];

    printf("========== FCFS PROCESS SCHEDULER ==========\n");

    printf("Enter process details:\n");
    printf("name PID burstTime ioStartTime ioDuration\n");

    printf("Enter KILL events:\n");
    printf("KILL PID killTime\n");

    printf("Press Ctrl+Z and Enter to start simulation.\n\n");


    while(fgets(line, sizeof(line), stdin) != NULL)
    {
        char command[51];

        if(sscanf(line, "%50s", command) != 1)
            continue;

        if(strcmp(command, "KILL") == 0)
        {
            char pidStr[30];
            char timeStr[30];

            if(sscanf(line, "%50s %29s %29s",
                      command, pidStr, timeStr) != 3)
            {
                printf("Invalid KILL event.\n");
                continue;
            }

            int PID, killTime;

            if(!parseInteger(pidStr, &PID) ||
               !parseInteger(timeStr, &killTime) ||
               PID <= 0 || killTime < 0)
            {
                printf("Invalid KILL values.\n");
                continue;
            }

            if(eventCount == eventCapacity)
            {
                int newCapacity;

                if(eventCapacity == 0)
                    newCapacity = 4;
                else
                    newCapacity = eventCapacity * 2;

                KillEvent *temp = realloc(
                    events,
                    newCapacity * sizeof(KillEvent)
                );

                if(temp == NULL)
                {
                    printf("Memory allocation failed.\n");
                    free(events);
                    exit(1);
                }

                events = temp;

                eventCapacity = newCapacity;
            }

            events[eventCount].PID = PID;

            events[eventCount].killTime = killTime;

            eventCount++;
        }

        /* PROCESS INPUT */

        else
        {
            char name[51];

            char pidStr[30];
            char burstStr[30];
            char ioStartStr[30];
            char ioDurationStr[30];

            int fields = sscanf(
                line,
                "%50s %29s %29s %29s %29s",
                name,
                pidStr,
                burstStr,
                ioStartStr,
                ioDurationStr
            );

            if(fields != 5)
            {
                printf("Invalid process input.\n");
                continue;
            }

            int PID, burstTime;
            int ioSTime = 0;
            int ioDuration = 0;

            if(!parseInteger(pidStr, &PID) ||
               !parseInteger(burstStr, &burstTime))
            {
                printf("Invalid PID or burst time.\n");
                continue;
            }

            if(strcmp(ioStartStr, "-") == 0 &&
               strcmp(ioDurationStr, "-") == 0)
            {
                ioSTime = 0;
                ioDuration = 0;
            }
            else
            {
                if(!parseInteger(ioStartStr, &ioSTime) ||
                   !parseInteger(ioDurationStr, &ioDuration))
                {
                    printf("Invalid I/O values.\n");
                    continue;
                }
            }

            PCB *p = createProcess(
                name,
                PID,
                burstTime,
                ioSTime,
                ioDuration
            );

            if(p == NULL)
                continue;

            if(!insertProcess(p))
            {
                printf("Duplicate PID: %d\n", PID);

                free(p);

                continue;
            }


            enqueue(&readyFront, &readyRear,
                    &readySize, p);

            totalProcesses++;

            printf("[CREATED] PID %d | %s\n",
                   PID, name);
        }
    }


    if(eventCount > 1)
    {
        qsort(events, eventCount,
              sizeof(KillEvent), compareEvents);
    }


    if(totalProcesses == 0)
    {
        printf("No processes available.\n");

        free(events);

        return 0;
    }

    printf("\n========== STARTING SIMULATION ==========\n");

    scheduler(events, eventCount, totalProcesses);


    displayReport();


    free(events);

    for(int i = 0; i < 1009; i++)
    {
        PCB *temp = hashTable[i];

        while(temp != NULL)
        {
            PCB *next = temp->hashnext;

            free(temp);

            temp = next;
        }

        hashTable[i] = NULL;
    }

    printf("\nSimulation completed successfully.\n");

    return 0;
}


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
// part 1.1
typedef struct Passenger {
    int id;
    char* name;
    struct Passenger* next;
} Passenger;
// part 1.2
typedef struct PassengerQueue {
    Passenger* head;
    Passenger* tail;
} PassengerQueue;
// part 1.3
typedef struct PassengerStack {
    Passenger* top;
} PassengerStack;
// part 1.4
typedef struct Flight {
    int id;
    char destination[50];
    int capacity;
    int passenger_count;
    PassengerQueue waiting_queue;
    PassengerStack boarded_passengers;
} Flight;
//Bonus Challenges.2.1
typedef struct FlightsManager {
    Flight** flights;
    int capacity;
    int flight_count;
} FlightsManager;
// part 2.1.1
Passenger* initPassenger( int id, const char* name ){
	Passenger* newpassenger= (Passenger*)malloc(sizeof(Passenger));
if(newpassenger== NULL){
	printf("memory allocation FAILED for passenger :( \n");
	return NULL ;
}
(*newpassenger).id=id;
(*newpassenger).name= (char*)malloc(strlen(name)+1);
if((*newpassenger).name==NULL){
		printf("memory allocation FAILED for name \n :(");
free(newpassenger);
return NULL;
}
strcpy((*newpassenger).name , name);
(*newpassenger).next=NULL;
return newpassenger ;
}

// part 2.1.2
void print_passenger(Passenger* passenger){
	if (passenger != NULL){
		printf("passenger ID : %d \n", (*passenger).id);
				printf("passenger NAME : %s \n", (*passenger).name);
	} else {
		printf("there is no passenger \n.");
	}
}

// part 2.2.1
PassengerQueue initQueue(){
	PassengerQueue queue ;
	queue.head= NULL ;
		queue.tail= NULL ;

return queue ;
}
// part 2.2.2
bool isEmptyQ(PassengerQueue* queue) {
    return (*queue).head == NULL;
}

// part 2.2.3
void enqueue(PassengerQueue* queue, Passenger* passenger ){
    if ((*queue).tail != NULL) {
        (*queue).tail->next = passenger;
    }
   (*queue).tail = passenger;
    if ((*queue).head == NULL) {
       (*queue).head = passenger;
    }
}
// part 2.2.4
Passenger* dequeue(PassengerQueue* queue) {
    if (isEmptyQ(queue)) {
        return NULL;
    }
    Passenger* dequeued = (*queue).head;
    (*queue).head = (*queue).head->next;
    if ((*queue).head == NULL) {
        (*queue).tail = NULL;
    }
    return dequeued;
}
// part 2.2.5
void print_queue(PassengerQueue* queue ){
	Passenger* current = (*queue).head ; 
	while( current != NULL){
	print_passenger(current);
	current = (*current).next;
	}
}

// part 2.2.6
 void free_queue(PassengerQueue* queue ){
 	Passenger* current = (*queue).head ;
 		while( current != NULL){
	free((*current).name);
	free(current);
	current = (*current).next;
	}
		    (*queue).head = NULL;
   (*queue).tail = NULL;
    printf("Queue is free NOW freed.\n");
 }
 // part 2.2.7
bool search_queue(PassengerQueue* queue , int passenger_id ){
	Passenger* current = (*queue).head ;
	while(current!= NULL ){
		if((*current).id ==passenger_id ){
			return true ;
		} else {
    current = (*current).next;
		}
		return false ; 
}
}

// part 2.3.1
PassengerStack* initStack() {
    PassengerStack* stack = (PassengerStack*)malloc(sizeof(PassengerStack));
    stack->top = NULL;
    return stack;
}

//part 2.3.2
bool isEmptyS(PassengerStack* stack) {
    return stack->top == NULL;
}

// part 2.3.3
void stack_passenger(PassengerStack* stack, Passenger* passenger) {
     (*passenger).next = (*stack).top;
    (*stack).top = passenger;
}


// part 2.3.4
Passenger* unstack(PassengerStack* stack) {
    if (isEmptyS(stack)) {
        printf("Stack is empty. Nothing to unstack \n");
        return NULL;
    }
    Passenger* removed = (*stack).top;
    (*stack).top = (*stack).top->next;
    (*removed).next = NULL;
    printf("Passenger ID %d has been removed from the stack.\n",  (*removed).id);
    if (isEmptyS(stack)) {
        printf("The stack is now empty.\n");
    }

    return removed;
}

// part 2.3.5
void print_stack(PassengerStack* stack) {
   	Passenger* current = (*stack).top ; 
	while( current != NULL){
	print_passenger(current);
	current = (*current).next;
	}
}

// part 2.3.6
void free_stack(PassengerStack* stack) {
    while (!isEmptyS(stack)) {
        unstack(stack);
    }
    free(stack);
}

// part 2.3.7
bool search_stack(PassengerStack* stack, int passenger_id) {
  	Passenger* current = (*stack).top ;
	while(current!= NULL ){
		if((*current).id ==passenger_id ){
			return true ;
		} else {
    current = (*current).next;
		}
		return false ; 
}
}
 
// part 3.1
Flight* initFlight(int id , const char* destination , int capacity){
	Flight* newflight = (Flight*)malloc(sizeof(Flight));
if(newflight== NULL){
	printf("memory allocation FAILED for flight :( \n");
	return NULL ;
}
(*newflight).id=id;
strcpy((*newflight).destination , destination);
(*newflight).capacity=capacity;
(*newflight).passenger_count=0;
(*newflight).waiting_queue= initQueue();
(*newflight).boarded_passengers = *initStack();
return newflight ;
}
// part 3.2
void addPassengerToFlightQueue(Flight* flight,Passenger* passenger ){
	if((*flight).passenger_count < (*flight).capacity ){
		enqueue(&(*flight).waiting_queue, passenger);
	}else {
		printf("the %d flight is full ", (*flight).id);
	}
}

// part 3.3
void finish_passenger_check_in(Flight* flight ){
	if(!isEmptyQ(&(*flight).waiting_queue)){
		Passenger* passenger = dequeue(&(*flight).waiting_queue);
		    stack_passenger(&(*flight).boarded_passengers, passenger);
        (*flight).passenger_count++;
        printf("Check-in for Passenger: ID %d on Flight %d is done :) \n", (*passenger).id, (*flight).id);
    } else {
        printf("No passengers in waiting queue for Flight %d \n", (*flight).id);
    }
      if ((*flight).passenger_count == (*flight).capacity) {
            printf("Flight %d has reached full capacity. Remaining passengers in the queue are being cleared.\n", (*flight).id);
            free_queue(&(*flight).waiting_queue);
        } else {
        printf("No passengers in queue for Flight %d.\n", (*flight).id);
    }
}

// part 3.4
void print_flight(Flight* flight ) {
	printf("the flight id:%d \n destination: %s \n capacity:%d number of passengers: %d ", (*flight).id , (*flight).destination, (*flight).capacity,(*flight).passenger_count);
 printf("Waiting Queue:\n");
    print_queue(&(*flight).waiting_queue);
    printf("Boarded Passengers:\n");
    print_stack(&(*flight).boarded_passengers);
	}
// part 3.5
int find_passenger(Flight* flight,int  passenger_id ){
   if (search_stack( &(*flight).boarded_passengers, passenger_id )){
		return 2;
	}
	 if (search_queue(&(*flight).waiting_queue, passenger_id )){
		return 1;
	}
	return 0;
}
//Bonus Challenges.1.1
void merge_queues(PassengerQueue* queue1,PassengerQueue* queue2 ){
	if(isEmptyQ(queue1)){
		return ;
	}
	if (isEmptyQ(queue2)){
		(*queue2).head = (*queue1).head ;
		(*queue2).tail = (*queue1).tail ;
	}else{
	queue2->tail->next = (*queue1).head ;
	queue2->tail = queue1->tail ;	
	}
	free_queue(queue1);
}
//Bonus Challenges.1.2
void cancel_flight(Flight* flight, Flight* alternative_flight) {
    printf("We inform the passengers that flight %d has been cancelled and they have been transferred to flight %d \n", flight->id, alternative_flight->id);
    merge_queues(&flight->waiting_queue, &alternative_flight->waiting_queue);
while (!isEmptyS(&flight->boarded_passengers)) {
Passenger* passenger = unstack(&flight->boarded_passengers);
    free(passenger->name);
    free(passenger);
    }
    free(flight);
}
//Bonus Challenges.2.2
FlightsManager* initFlightsManager(int capacity) { 
   FlightsManager* manager = (FlightsManager*)malloc(sizeof(FlightsManager));
    manager->flights = (Flight**)malloc(sizeof(Flight*) * capacity);
    manager->capacity = capacity;
    manager->flight_count = 0;
    return manager;  
}
//Bonus Challenges.2.3
void add_flight( FlightsManager* manager,Flight* flight ){
	if(manager->flight_count == manager->capacity){
    manager->capacity= manager->capacity*2 ;
    manager->flights = (Flight**)realloc(manager->flights, sizeof(Flight*) * manager->capacity);
    }
    manager->flights[manager->flight_count++] = flight;
}	
//Bonus Challenges.2.4
int find_flight_by_ID( FlightsManager* manager,int flightID ){
	int i;
	for (i=0 ; i < manager->flight_count ; i++ ){
		 if(manager->flights[i]->id == flightID){
		 	return i ;
		 }
	}
	return -1;
} 

//Bonus Challenges.2.5
void remove_flight(FlightsManager* manager ,int  flightID ){
int index = find_flight_by_ID(manager, flightID);
    if (index == -1) {
        printf("Flight %d not found.\n", flightID);
        return;
    }
    printf("Removing flight %d.\n", flightID);
    free_queue(&manager->flights[index]->waiting_queue);
    free_stack(&manager->flights[index]->boarded_passengers);
    free(manager->flights[index]);
    int i ;
    for (i = index; i < manager->flight_count - 1; i++) {
        manager->flights[i] = manager->flights[i + 1];
    }
    manager->flight_count--;
}
//Bonus Challenges.2.6
void print_flight_manager( FlightsManager* manager ){
	    printf("Flight Manager: %d flights (Capacity: %d)\n", manager->flight_count, manager->capacity);
	    int i ;
for (i = 0 ; i < manager->flight_count; i++){
	print_flight(manager->flights[i]);
}
}


int main() {
    Flight* flight3 = initFlight(1, "Alger", 5);
    Flight* flight1 = initFlight(2, "New York", 5);
    Flight* flight2 = initFlight(3, "London", 5);
    Flight* flight4 = initFlight(4, "Tokyo", 5);
    

    Passenger* p1 = initPassenger(1, "Souheil");
    Passenger* p2 = initPassenger(2, "Bob");
    Passenger* p3 = initPassenger(3, "Mohamed");
    Passenger* p4 = initPassenger(4, "Lilya");
    Passenger* p5 = initPassenger(5, "Alaa");
    Passenger* p6 = initPassenger(6, "Frank");
    Passenger* p7 = initPassenger(7, "Selsabil");
    Passenger* p8 = initPassenger(8, "Hannah");
    Passenger* p9 = initPassenger(9, "Nazim");
    Passenger* p10 = initPassenger(10, "Jack");
    Passenger* p11 = initPassenger(11, "Soumeya");
    Passenger* p12 = initPassenger(12, "Younes");
    Passenger* p13 = initPassenger(13, "Mona");
    Passenger* p14 = initPassenger(14, "Wassim");
    Passenger* p15 = initPassenger(15, "Amira");
    Passenger* p16 = initPassenger(16, "Johan");
    Passenger* p17 = initPassenger(17, "Tima");
    Passenger* p18 = initPassenger(18, "Yacine");
    Passenger* p19 = initPassenger(19, "Elsa");
    Passenger* p20 = initPassenger(20, "Max");

    addPassengerToFlightQueue(flight1, p1);
    addPassengerToFlightQueue(flight1, p2);
    addPassengerToFlightQueue(flight1, p3);
    addPassengerToFlightQueue(flight1, p4);
    addPassengerToFlightQueue(flight1, p5);

    addPassengerToFlightQueue(flight2, p6);
    addPassengerToFlightQueue(flight2, p7);
    addPassengerToFlightQueue(flight2, p8);
    addPassengerToFlightQueue(flight2, p9);
    addPassengerToFlightQueue(flight2, p10);

    addPassengerToFlightQueue(flight3, p11);
    addPassengerToFlightQueue(flight3, p12);
    addPassengerToFlightQueue(flight3, p13);
    addPassengerToFlightQueue(flight3, p14);
    addPassengerToFlightQueue(flight3, p15);

    addPassengerToFlightQueue(flight1, p16);
    addPassengerToFlightQueue(flight1, p17);
    addPassengerToFlightQueue(flight1, p18);
    addPassengerToFlightQueue(flight1, p19);
    addPassengerToFlightQueue(flight1, p20);
    print_flight(flight1);
    print_flight(flight2);
    print_flight(flight3);
    print_flight(flight4);


    finish_passenger_check_in(flight1);
    finish_passenger_check_in(flight1);
    finish_passenger_check_in(flight1);
    finish_passenger_check_in(flight1);
    finish_passenger_check_in(flight1);

    finish_passenger_check_in(flight2);
    finish_passenger_check_in(flight2);
    finish_passenger_check_in(flight2);
    finish_passenger_check_in(flight2);
    finish_passenger_check_in(flight2);

    finish_passenger_check_in(flight3);
    finish_passenger_check_in(flight3);
    finish_passenger_check_in(flight3);
    finish_passenger_check_in(flight3);
    finish_passenger_check_in(flight3);
    
    finish_passenger_check_in(flight4);
    finish_passenger_check_in(flight4);
    finish_passenger_check_in(flight4);
    finish_passenger_check_in(flight4);
    finish_passenger_check_in(flight4);

    print_flight(flight1);
    print_flight(flight2);
    print_flight(flight3);
    print_flight(flight4);


    printf("Passenger search results:\n");
    printf("Passenger 1: %d\n", find_passenger(flight1, 1));
    printf("Passenger 2: %d\n", find_passenger(flight1, 2));
    printf("Passenger 3: %d\n", find_passenger(flight1, 3));
    printf("Passenger 4: %d\n", find_passenger(flight1, 4));
    printf("Passenger 5: %d\n", find_passenger(flight1, 5));

    free_queue(&flight1->waiting_queue);
    free_stack(&flight1->boarded_passengers);
    free(flight1);

    free_queue(&flight2->waiting_queue);
    free_stack(&flight2->boarded_passengers);
    free(flight2);

    free_queue(&flight3->waiting_queue);
    free_stack(&flight3->boarded_passengers);
    free(flight3);

    return 0;
}

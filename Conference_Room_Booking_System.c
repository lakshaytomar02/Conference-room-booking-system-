/******************************************************
* *
* Conference Room Booking System *
* (Queue and Stack) *
* *
* Project Created By: *
* LAKSHAY TOMAR *
* *
 ******************************************************

Objective:
Create a conference room booking system where users can book or cancel reservations.
The system should allow changes to bookings and track the booking history.

Scope:
1. Use a queue to manage the booking requests for the conference room.
2. Use a stack to store booking history for undo/redo purposes.
3. Implement features for: - Booking - Canceling - Viewing room availability
4. Generate a report showing: - Number of bookings - Cancellations - Room availability for future dates.

********************************************************/

/*CODE*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUEUE_SIZE 100
#define MAX_STACK_SIZE 100

typedef struct {
char name[50];
char date[15];
} Booking;

// Queue for booking requests
typedef struct {
Booking data[MAX_QUEUE_SIZE];
int front, rear;
} Queue;

// Stack for booking history
typedef struct {
Booking data[MAX_STACK_SIZE];
int top;
} Stack;

// Function prototypes
void initQueue(Queue *q);
int isQueueFull(Queue *q);
int isQueueEmpty(Queue *q);
void enqueue(Queue *q, Booking booking);
Booking dequeue(Queue *q);
void initStack(Stack *s);
int isStackFull(Stack *s);
int isStackEmpty(Stack *s);
void push(Stack *s, Booking booking);
Booking pop(Stack *s);
void bookRoom(Queue *q, Stack *history);
void cancelBooking(Queue *q, Stack *history);
void viewQueue(Queue *q);
void generateReport(Queue *q, Stack *history);
// Main function
int main() {
Queue bookingQueue;
Stack bookingHistory;
initQueue(&bookingQueue);
initStack(&bookingHistory);
int choice;
do {
printf("\n=== Conference Room Booking System ===\n");
printf("1. Book Room\n");
printf("2. Cancel Booking\n");
printf("3. View Bookings\n");
printf("4. Generate Report\n");
printf("5. Exit\n");
printf("Enter your choice: ");
scanf("%d", &choice);
switch (choice) {
case 1:
bookRoom(&bookingQueue, &bookingHistory);
break;
 case 2:
cancelBooking(&bookingQueue, &bookingHistory);
break;
 case 3:
viewQueue(&bookingQueue);
break;
 case 4:
generateReport(&bookingQueue, &bookingHistory);
break;
 case 5:
printf("Exiting...\n");
break;
 default:
printf("Invalid choice. Please try again.\n");
}
 } while (choice != 5);
return 0;
}
 // Queue functions
void initQueue(Queue *q) {
q->front = 0;
q->rear = -1;
}
 int isQueueFull(Queue *q) {
return q->rear == MAX_QUEUE_SIZE - 1;
}
int isQueueEmpty(Queue *q) {
return q->front > q->rear;
}
 void enqueue(Queue *q, Booking booking) {
if (isQueueFull(q)) {
printf("Queue is full! Cannot add more bookings.\n");
return;
}
 q->data[++q->rear] = booking;
}
 Booking dequeue(Queue *q) {
Booking empty = {"", ""};
if (isQueueEmpty(q)) {
printf("Queue is empty! No bookings to remove.\n");
return empty;
}
 return q->data[q->front++];
}
 // Stack functions
void initStack(Stack *s) {
s->top = -1;
}
 int isStackFull(Stack *s) {
return s->top == MAX_STACK_SIZE - 1;
}
 int isStackEmpty(Stack *s) {
return s->top == -1;
}
 void push(Stack *s, Booking booking) {
if (isStackFull(s)) {
printf("Stack is full! Cannot add more history.\n");
return;
}
 s->data[++s->top] = booking;
}
 Booking pop(Stack *s) {
Booking empty = {"", ""};
if (isStackEmpty(s)) {
printf("Stack is empty! No history to undo.\n");
return empty;
}
 return s->data[s->top--];
}
 // Booking functions
void bookRoom(Queue *q, Stack *history) {
if (isQueueFull(q)) {
printf("No slots available for booking.\n");
return;
}
 Booking newBooking;
printf("Enter your name: ");
scanf("%s", newBooking.name);
printf("Enter date (DD-MM-YYYY): ");
scanf("%s", newBooking.date);
enqueue(q, newBooking);
push(history, newBooking);
printf("Room booked successfully for %s on %s.\n", newBooking.name, newBooking.date);
}

void cancelBooking(Queue *q, Stack *history) {
if (isQueueEmpty(q)) {
printf("No bookings to cancel.\n");
return;
}
 Booking canceledBooking = dequeue(q);
printf("Booking for %s on %s canceled.\n", canceledBooking.name, canceledBooking.date);
push(history, canceledBooking);
}
 void viewQueue(Queue *q) {
if (isQueueEmpty(q)) {
printf("No bookings available.\n");
return;
}
 printf("\nCurrent Bookings:\n");
for (int i = q->front; i <= q->rear; i++) {
printf("%s on %s\n", q->data[i].name, q->data[i].date);
}
 }
 void generateReport(Queue *q, Stack *history) {
printf("\n=== Booking Report ===\n");
printf("Total bookings in queue: %d\n", q->rear - q->front + 1);
printf("Total actions in history: %d\n", history->top + 1);
printf("Future bookings available: %d\n", MAX_QUEUE_SIZE - (q->rear - q->front + 1));
}

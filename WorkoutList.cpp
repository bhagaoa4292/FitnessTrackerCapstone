/*
 * WorkoutList.cpp
 * Oshan Bhagat
 * This file contains the implementation of the WorkoutList class.
 */

#include "WorkoutList.h"
#include <iostream>
#include <iomanip>

using namespace std;

WorkoutList::WorkoutList(){
    head = nullptr;
    tail = nullptr;
    size = 0;
}

WorkoutList::~WorkoutList(){
    clear();
}

void WorkoutList::addRecord(string exerciseName,
                            int weightUsed,
                            int repsCompleted,
                            int targetReps,
                            int orderPerformed){

    // REQUIRED CONCEPT: Singly linked list implemented from scratch.
    // Create a new node containing the user's workout results.
    Node* newNode = new Node;

    newNode->exerciseName = exerciseName;
    newNode->weightUsed = weightUsed;
    newNode->repsCompleted = repsCompleted;
    newNode->targetReps = targetReps;
    newNode->orderPerformed = orderPerformed;
    newNode->next = nullptr;

    // If the list is empty, the new node becomes both head and tail.
    if(head == nullptr){
        head = newNode;
        tail = newNode;
    }

    // Otherwise, add the new node to the end of the linked list.
    else{
        tail->next = newNode;
        tail = newNode;
    }

    size++;
}

double WorkoutList::getPerformance(Node* node){

    // Prevent division by zero.
    if(node->targetReps == 0){
        return 0.0;
    }

    return (double)node->repsCompleted / node->targetReps;
}

void WorkoutList::displayRecords(){

    Node* current = head;

    cout << endl;
    cout << "----- COMPLETED WORKOUT -----" << endl;

    // Traverse through each node in the linked list.
    while(current != nullptr){

        cout << endl;
        cout << "Exercise: " << current->exerciseName << endl;

        // A weight of 0 represents a bodyweight exercise.
        if(current->weightUsed == 0){
            cout << "Weight Used: Bodyweight" << endl;
        }
        else{
            cout << "Weight Used: " << current->weightUsed << " lbs" << endl;
        }

        cout << "Reps Completed: " << current->repsCompleted << endl;
        cout << "Target Reps: " << current->targetReps << endl;
        cout << "Order Performed: " << current->orderPerformed << endl;

        double performance = getPerformance(current) * 100;

        cout << fixed << setprecision(1);
        cout << "Performance: " << performance << "%" << endl;

        current = current->next;
    }
}

int WorkoutList::getSize(){
    return size;
}

bool WorkoutList::isEmpty(){
    return head == nullptr;
}

void WorkoutList::clear(){

    Node* current = head;

    // Delete every dynamically allocated node in the linked list.
    while(current != nullptr){

        Node* nextNode = current->next;

        delete current;

        current = nextNode;
    }

    head = nullptr;
    tail = nullptr;
    size = 0;
}

void WorkoutList::sortByPerformance(){

    // No sorting is needed if the list has zero or one node.
    if(head == nullptr || head->next == nullptr){
        return;
    }

    // REQUIRED CONCEPT: Selection sort implemented manually.
    // Sorts the linked list from lowest performance to highest performance.
    Node* current = head;

    while(current != nullptr){

        Node* lowest = current;
        Node* search = current->next;

        // Search the remaining nodes for the lowest performance.
        while(search != nullptr){

            if(getPerformance(search) < getPerformance(lowest)){
                lowest = search;
            }

            search = search->next;
        }

        // Swap the data stored in the nodes.
        if(lowest != current){

            string tempName = current->exerciseName;
            int tempWeight = current->weightUsed;
            int tempReps = current->repsCompleted;
            int tempTarget = current->targetReps;
            int tempOrder = current->orderPerformed;

            current->exerciseName = lowest->exerciseName;
            current->weightUsed = lowest->weightUsed;
            current->repsCompleted = lowest->repsCompleted;
            current->targetReps = lowest->targetReps;
            current->orderPerformed = lowest->orderPerformed;

            lowest->exerciseName = tempName;
            lowest->weightUsed = tempWeight;
            lowest->repsCompleted = tempReps;
            lowest->targetReps = tempTarget;
            lowest->orderPerformed = tempOrder;
        }

        current = current->next;
    }
}
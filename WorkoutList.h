#ifndef WORKOUTLIST_H
#define WORKOUTLIST_H

#include <string>

using namespace std;

class WorkoutList {
private:
    struct Node {
        string exerciseName;
        int weightUsed;
        int repsCompleted;
        int targetReps;
        int orderPerformed;

        Node* next;
    };

    Node* head;
    Node* tail;
    int size;

    double getPerformance(Node* node);

    public:
    WorkoutList();
    ~WorkoutList();
    //required concept
    //Singly linked list to store the exercises performed in a workout
    void addRecord(string exerciseName,
                   int weightUsed,
                   int repsCompleted,
                   int targetReps,
                   int orderPerformed);

    void displayRecords();
    void clear();
    int getSize();
    bool isEmpty();

    //required concept::
    // Selection sort implemented manually
    void sortByPerformance();
};
#endif
/*
 * main.cpp
 * Oshan Bhagat
 * This file contains the main function for the Fitness Tracker application,
 * including the user interface and program flow.
 */

#include <iostream>
#include "User.h"
#include "Exercise.h"
#include "Workout.h"
#include "WorkoutList.h"

using namespace std;

int main(){

    cout << "Welcome to the Fitness Tracker! Please enter your details." << endl;

    cout << "Enter your name: " << endl;
    string name;
    cin >> name;

    cout << "Enter your age: " << endl;
    int age;
    cin >> age;

    cout << "Enter your weight (in lbs): " << endl;
    double weight;
    cin >> weight;

    cout << "Enter your squat, bench, and deadlift goals (in lbs) separated by spaces: " << endl;
    int squatGoal, benchGoal, deadliftGoal;
    cin >> squatGoal >> benchGoal >> deadliftGoal;

    cout << "Enter your squat, bench, and deadlift (in lbs) separated by spaces: " << endl;
    int squat, bench, deadlift;
    cin >> squat >> bench >> deadlift;


    // Create user object with the provided information
    User user(
        name,
        age,
        weight,
        squatGoal,
        benchGoal,
        deadliftGoal,
        squat,
        bench,
        deadlift
    );

    cout << endl;

    user.displayUserInfo();
    user.displayUserGoals();


    cout << endl;
    cout << "Thank you! Now let's set up your exercises." << endl;


    // Create a workout
    Workout workout;

    // Generate a workout based on the user's weakest lift
    workout.generateWorkout(user);


    // REQUIRED CONCEPTS:
    // Workout stores Exercise pointers that can point to either
    // WeightedExercise or BodyweightExercise objects.
    // This demonstrates inheritance and polymorphism.
    workout.displayWorkout();


    cout << endl;
    cout << "Workout generated successfully." << endl;


    // REQUIRED CONCEPT:
    // WorkoutList is a singly linked list implemented from scratch.
    WorkoutList completedWorkout;


    cout << endl;
    cout << "Enter the results of your workout." << endl;


    // Go through every exercise in the generated workout.
    for(int i = 0; i < workout.getExerciseCount(); i++){

        Exercise* exercise = workout.getExercise(i);

        cout << endl;
        cout << "Exercise: " << exercise->getName() << endl;

        // The weight used is the weight recommended by the program.
        int weightUsed = exercise->getWeight();

        if(weightUsed == 0){
            cout << "Weight Used: Bodyweight" << endl;
        }
        else{
            cout << "Weight Used: " << weightUsed << " lbs" << endl;
        }

        cout << "Enter the number of reps you completed: " << endl;

        int repsCompleted = 0;
        cin >> repsCompleted;


        // Add the user's results to the custom linked list.
        completedWorkout.addRecord(
            exercise->getName(),
            weightUsed,
            repsCompleted,
            exercise->getTargetReps(),
            i + 1
        );


        // REQUIRED CONCEPT: Polymorphism
        // Calls the correct update() function depending on whether the
        // exercise is a WeightedExercise or BodyweightExercise.
        exercise->update(repsCompleted);
    }


    cout << endl;
    cout << "Workout results in the order completed:" << endl;

    // Display the linked list before sorting.
    completedWorkout.displayRecords();


    // REQUIRED CONCEPT: Selection sort implemented manually.
    // Sort the linked list from lowest performance to highest performance.
    completedWorkout.sortByPerformance();


    cout << endl;
    cout << "Workout results sorted by performance:" << endl;

    // Display the linked list after sorting.
    completedWorkout.displayRecords();


    return 0;
}
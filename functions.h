#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "TrainArray.h"

void printTrainMenu();
void handleAddTrain(TrainArray& arr);
void handleRemoveTrain(TrainArray& arr);
void handleEditTrain(TrainArray& arr);
void handleFindByDestination(const TrainArray& arr);

#endif
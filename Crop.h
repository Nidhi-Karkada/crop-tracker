#ifndef CROP_H
#define CROP_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_NAME 50
typedef struct PriceNode //Linked List structure definition
{
    float price;
    struct PriceNode *next;
} PriceNode;

typedef struct CropNode //Defining BST
{
    char cropName[MAX_NAME];
    char market[MAX_NAME];
    PriceNode *priceList;
    struct CropNode *left;
    struct CropNode *right;
} CropNode;

PriceNode* createPriceNode(float price);
CropNode* createCropNode(const char cropName[], const char market[]);

//Operations on Binary search tree
CropNode* insertCrop(CropNode* root, const char cropName[], const char market[]);
CropNode* searchCrop(CropNode* root, const char cropName[]);
void displayCrops(CropNode* root);
//Performing operations on linked list
int insertPrice(CropNode* crop, float price);
void displayPrices(const CropNode* crop);

void priceStatistics(const CropNode* crop);

//Freeing allocated memory
void freePriceList(PriceNode* head);
void freeCropTree(CropNode* root);

#endif

#include "crop.h" //Impporting header file

PriceNode* createPriceNode(float price) 
{
    PriceNode* newNode = (PriceNode*)malloc(sizeof(PriceNode));
    if (!newNode) 
    {
        fprintf(stderr, "Failure in Memory Allocation for Price Node.\n");
        return NULL;
    }
    newNode->price = price;
    newNode->next = NULL;
    return newNode;
}

CropNode* createCropNode(const char cropName[], const char market[]) 
{
    CropNode* newNode = (CropNode*)malloc(sizeof(CropNode));
    if (!newNode) 
    {
        fprintf(stderr, "Failed to create Crop Node.\n");
        return NULL;
    }
    strncpy(newNode->cropName, cropName, MAX_NAME - 1);
    strncpy(newNode->market, market, MAX_NAME - 1);
    newNode->priceList = NULL;
    newNode->left = newNode->right = NULL;
    return newNode;
}

CropNode* insertCrop(CropNode* root, const char cropName[], const char market[]) 
{
    if (root == NULL) 
    {
        return createCropNode(cropName, market);
    }
    int cmp = strcmp(cropName, root->cropName); //0 if equal, negative if less, positive if greater
    if (cmp < 0) 
    {
        root->left = insertCrop(root->left, cropName, market);
    }
    else if (cmp > 0) 
    {
        root->right = insertCrop(root->right, cropName, market);
    } 
    else 
    {
        printf("Crop '%s' already exists.\n", cropName);
    }

    return root;
}

CropNode* searchCrop(CropNode* root, const char cropName[]) 
{
    if (root == NULL) return NULL;
    int cmp = strcmp(cropName, root->cropName);
    if (cmp == 0)
    {
        return root;
    }
    else if (cmp < 0) 
    {
        return searchCrop(root->left, cropName);
    }
    else 
    {
        return searchCrop(root->right, cropName);
    }
}

void displayCrops(CropNode* root) 
{
    if (root == NULL) return;
    displayCrops(root->left);
    printf("Crop: %-15s | Market: %-15s\n", root->cropName, root->market);
    displayCrops(root->right);
}

int insertPrice(CropNode* crop, float price) 
{
    if (crop == NULL) return 0;
    PriceNode* newNode = createPriceNode(price);
    if (!newNode) return 0;
    if (crop->priceList == NULL) 
    {
        crop->priceList = newNode;
        return 1;
    }
    PriceNode* temp = crop->priceList;
    while (temp->next) temp = temp->next;
    temp->next = newNode;
    return 1;
}

void displayPrices(const CropNode* crop) 
{
    if (!crop || !crop->priceList) 
    {
        printf("Prices unavailable.\n");
        return;
    }

    printf("Prices for %s:\n", crop->cropName);
    const PriceNode* temp = crop->priceList;
    while (temp) //While true
    {
        printf("Rs.%.2f  ", temp->price);
        temp = temp->next;
    }
    printf("\n");
}
void priceStatistics(const CropNode* crop) 
{
    if (!crop || !crop->priceList) 
    {
        printf("Price data not found for crop.\n");
        return;
    }

    float sum = 0;
    float max = crop->priceList->price;
    float min = crop->priceList->price;
    int count = 0;

    const PriceNode* temp = crop->priceList;
    while (temp) 
    {
        sum += temp->price;
        if (temp->price > max)
        {
            max = temp->price;
        }
        if (temp->price < min) 
        {
            min = temp->price;
        }
        count++;
        temp = temp->next;
    }
    printf("\nCrop: %s | Market: %s\n", crop->cropName, crop->market);
    printf("Average Price: ₹%.2f\n", sum / count);
    printf("Max Price: ₹%.2f\n", max);
    printf("Min Price: ₹%.2f\n\n", min);
}

//Freeing allocated memory
void freePriceList(PriceNode* head) 
{
    while (head) 
    {
        PriceNode* temp = head;
        head = head->next;
        free(temp);
    }
}

void freeCropTree(CropNode* root) 
{
    if (!root) 
    {
        return;
    }
    freeCropTree(root->left);
    freeCropTree(root->right);
    freePriceList(root->priceList);
    free(root);
}
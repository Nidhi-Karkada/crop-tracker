#include "crop.h"

int main(void) 
{
    CropNode* root = NULL;
    int choice;
    char cropName[MAX_NAME], market[MAX_NAME];
    float price;
    while (1) //While true
    {
        //Menu driven program
        printf("\n----- Farmer's Crop Market Price Tracker -----\n");
        printf("1. Add new crop and market info\n");
        printf("2. Insert daily price for a crop\n");
        printf("3. Display average/max/min price of a crop\n");
        printf("4. View all crops\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) 
        {
            printf("Invalid input.\n");
            break;
        }
        getchar(); 

        switch (choice) 
        {
            case 1:
                printf("Enter crop name: ");
                fgets(cropName, MAX_NAME, stdin);
                cropName[strcspn(cropName, "\n")] = '\0';
                printf("Enter market name: ");
                fgets(market, MAX_NAME, stdin);
                market[strcspn(market, "\n")] = '\0';
                root = insertCrop(root, cropName, market);
                break;
            case 2:
                printf("Enter crop name: ");
                fgets(cropName, MAX_NAME, stdin);
                cropName[strcspn(cropName, "\n")] = '\0';
                {
                    CropNode* crop = searchCrop(root, cropName);
                    if (!crop) 
                    {
                        printf("Crop not found.\n");
                        break;
                    }
                    printf("Enter today's price: ");
                    if (scanf("%f", &price) != 1) 
                    {
                        printf("Invalid price input.\n");
                        break;
                    }
                    if (insertPrice(crop, price))
                    {
                        printf("Price added successfully.\n");
                    }
                    else
                    {
                        printf("Failed to add price.\n");
                    }
                }
                break;
            case 3:
                printf("Enter crop name: ");
                fgets(cropName, MAX_NAME, stdin);
                cropName[strcspn(cropName, "\n")] = '\0';
                {
                    CropNode* crop = searchCrop(root, cropName);
                    if (crop)
                    {
                        priceStatistics(crop);
                    }
                    else
                    {
                        printf("Crop not found.\n");
                    }
                }
                break;
            case 4:
                printf("\nAll Crops:\n");
                displayCrops(root);
                break;
            case 5:
                freeCropTree(root);
                printf("Exiting program. Deallocation of memory successful\n");
                return 0;
            default:
                printf("Invalid choice\n");
        }
    }
    freeCropTree(root);
    return 0;
}
#include <stdio.h>
int main()
{
    int choice=0;
    do
    {
        printf("Welcome! What do you want to do?\n");
        printf("1. Load Collection\n");
        printf("2. Build Index\n");
        printf("3. Show Statistics\n");
        printf("4. Search Documents\n");
        printf("5. Save Report\n");
        printf("6. Run Benchmark\n");
        printf("-1. Exit\n");

        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("You've entered invalid choice, please try again.\n");
            while (getchar() != '\n'); 
            continue; 
        }
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
              printf("A\n");break;
            case 2:
              printf("B\n");break;
            case 3:
              printf("C\n");break;
            case 4:
              printf("D\n");break;
            case 5:
              printf("E\n");break;
            case 6:
              printf("F\n");break;
            case -1:
              break;
            default:
              printf("You've entered invalid choice, please try again.\n");
        }
    } while (choice != -1);
      printf("Thanks for using!\n");
      return 0;
}

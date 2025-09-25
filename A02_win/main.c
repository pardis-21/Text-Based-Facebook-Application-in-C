/********* main.c ********
    Student Name 	= Pardis Ehsani
    Student Number	= 10130040
*/

// Includes go here

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "a2_nodes.h"
#include "a2_functions.h"
#define NUMBER 3

int main()
{

    FILE *csv_file = fopen("user_details.csv", "r");
    if (csv_file == NULL)
    {
        perror("Error opening the CSV file");
        return 1;
    }
    // Parse CSV data and create users
    // printf("HELP");

    user_t *users = read_CSV_and_create_users(csv_file, 50);

    fclose(csv_file);

    char username[30];
    char password[15];

    // user_t *users = NULL;

    /////////////////////////////////////////////////////////////////

    printf("\n\n\n~Welcome to facebook online!~\n\n\n\n");

    int choice = 1;
    _Bool menu_bool = true;
    _Bool bonus_choice = true;

    while (bonus_choice == true)
    {

        while (menu_bool == true)
        {
            // printing main menu
            print_menu();
            printf("Enter choice: \n");
            scanf("%d", &choice);

            // when choice is invalid
            if (choice > 3 || choice < 1)
            {
                printf("Invalid choice. Please try again\n\n");
            }

            // choice is valid
            while (choice > 0 && choice <= 3)
            {
                // Registering a new user
                if (choice == 1)
                {
                    printf("Enter username: \n");
                    scanf("%s", username);

                    bonus_lowercase(username);

                    user_t *bonus_user_found = find_user(users, username);
                    _Bool bonus_password_loop_1 = true;
                    _Bool bonus_password_loop_2 = true;

                    if (bonus_user_found == NULL)
                    {

                        do
                        {
                            printf("Enter password up to 8 characters: \n");
                            scanf("%s", password);

                            if (strlen(password) < 7)
                            {
                                printf("Your password is less than 8 characters\n");
                                bonus_password_loop_2 = false;
                            }

                            else
                            {
                                printf("Password is sucsesful\n");
                                add_user(users, username, password);
                            }
                        } while (strlen(password) < 7);
                    }
                    else
                    {
                        printf("\n****User already exists****\n");
                        break;
                    }

                    break;
                }

                // existing users profile
                else if (choice == 2)
                {
                    printf("Enter username: \n");
                    scanf("%s", username);

                    user_t *managing_user = find_user(users, username);

                    if (managing_user == NULL)
                    {
                        printf("USER NOT FOUND\n");
                    }
                    while (managing_user != NULL)
                    {
                        {
                            printf("Enter password: \n");
                            scanf("%s", password);
                            if (strcmp(password, managing_user->password) != 0)
                            {
                                printf("Incorrect password\n");
                            }

                            while (strcmp(managing_user->password, password) == 0)
                            {

                                int bonus_user_choice;
                                bonus_menu(username);

                                printf("Enter your choice: \n");
                                scanf("%d", &bonus_user_choice);

                                if (bonus_user_choice > 5 || bonus_user_choice < 1)
                                {
                                    printf("Choice invalid. Try again\n");
                                }

                                while (bonus_user_choice >= 1 && bonus_user_choice <= 5)
                                {

                                    if (bonus_user_choice == 1)
                                    {

                                        user_t *bonus_found_users = find_user(users, username);
                                        if (bonus_found_users == NULL)
                                        {
                                            printf("USER NOT FOUND\n");
                                        }

                                        else
                                        {
                                            char bonus_update_password[15];
                                            printf("Enter the password: \n");
                                            scanf("%s", bonus_update_password);

                                            if (strcmp(bonus_found_users->password, bonus_update_password) == 0)
                                            {
                                                printf("Enter new password: \n");
                                                scanf("%s", bonus_found_users->password);
                                                printf("Password updated sucsessfuly \n");

                                                break;
                                            }
                                            else
                                            {
                                                printf("Wrong password\n");
                                            }
                                        }
                                    }
                                    else if (bonus_user_choice == 2)
                                    {

                                        user_t *choice_3_user = find_user(users, username);
                                        _Bool menu_bool_3 = true;
                                        int choice_3 = 0;
                                        display_all_user_posts(choice_3_user);

                                        // there is no user
                                        if (choice_3_user == NULL)
                                        {
                                            printf("USER NOT FOUND\n");
                                        }
                                        else
                                        {
                                            // there is a user found
                                            while (menu_bool_3)
                                            {

                                                if (choice_3_user != NULL)
                                                {
                                                    // displaying submenu
                                                    printf("\nChoose an option:\n1: Add a post\n2: Remove a post\n3: Return to the main menu\n");
                                                    scanf("%d", &choice_3);

                                                    // invalid choice
                                                    if (choice_3 > 3 || choice_3 < 1)
                                                    {
                                                        printf("INVALID CHOICE \n");
                                                    }

                                                    else
                                                    {
                                                        // adding a new post
                                                        if (choice_3 == 1)
                                                        {
                                                            printf("\nWhat content do you want to add to your post\n");
                                                            char content_3[250];
                                                            scanf(" %[^\n]s", content_3);
                                                            add_post(choice_3_user, content_3);
                                                            display_all_user_posts(choice_3_user);
                                                        }
                                                        // removing a post
                                                        else if (choice_3 == 2)
                                                        {
                                                            if (choice_3_user->posts != NULL)
                                                            {
                                                                delete_post(choice_3_user);
                                                                display_all_user_posts(choice_3_user);
                                                            }
                                                            else
                                                            {
                                                                printf("No posts available to delete\n");
                                                            }
                                                        }
                                                        // returning to main menu
                                                        else if (choice_3 == 3)
                                                        {
                                                            printf("~~~Returning to the main menu~~~\n");
                                                            menu_bool_3 = false;
                                                        }
                                                    }
                                                }
                                                // break;
                                            }
                                            break;
                                        }
                                    }

                                    else if (bonus_user_choice == 3)
                                    {

                                        user_t *choice_4_user = find_user(users, username);
                                        _Bool menu_bool_4 = true;
                                        int choice_4 = 0;

                                        // when the user is not found
                                        if (choice_4_user == NULL)
                                        {
                                            printf("USER NOT FOUND\n");
                                        }
                                        else
                                        {
                                            while (menu_bool_4)
                                            {
                                                // displaying submenu
                                                printf("\n\nChoose an option:\n1. Add a new friend\n2. Remove a friend\n3. Return to main menu\nEnter your choice:");
                                                scanf("%d", &choice_4);
                                                // display_all_user_posts(choice_4_user);

                                                // invalid choice
                                                if (choice_4 > 3 || choice_4 < 1)
                                                {

                                                    printf("Please enter a valid choice: \n");
                                                }
                                                else
                                                {

                                                    char username_2[30];
                                                    // adding a new friend
                                                    if (choice_4 == 1)
                                                    {

                                                        printf("Enter a friends username: \n");
                                                        scanf("%s", username_2);
                                                        user_t *bonus_choice_4_user = find_user(users, username_2);
                                                        if (bonus_choice_4_user == NULL){
                                                            printf("Friend does not exist\n");
                                                        }
                                                        else {
                                                        // add a new friend
                                                        add_friend(bonus_choice_4_user, username_2);
                                                        // add_user()
                                                        printf("Friend has been added!\n");
                                                        // menu_bool_4 = false;
                                                        }
                                                    }
                                                    // removing friend
                                                    else if (choice_4 == 2)
                                                    {
                                                        display_user_friends(choice_4_user);
                                                        printf("\nEnter a friends username: \n");

                                                        scanf("%s", username_2);
                                                        user_t *found_5 = find_user(users, username_2);

                                                        // if the friend was found
                                                        if (found_5 != NULL)
                                                        {
                                                            delete_friend(found_5, username_2);
                                                            printf("Friend has been REMOVED!\n\n");
                                                        }
                                                        // if there was no friend found
                                                        else
                                                        {
                                                            printf("USER NOT FOUND\n");
                                                        }
                                                        display_user_friends(choice_4_user);
                                                    }
                                                    // returning to the main menu
                                                    else if (choice_4 == 3)
                                                    {
                                                        printf("~~~Returning to the main menu~~~\n");
                                                        menu_bool_4 = false;
                                                    }
                                                }
                                            }
                                            break;
                                        }

                                        break;
                                    }

                                    // displaying all posts from user
                                    else if (bonus_user_choice == 4)
                                    {
                                        char bonus_friend[30];
                                        _Bool menu_boolmenu_bool_5 = true;
                                        printf("Enter user FRIEND you want to show all posts for: \n");
                                        scanf("%s", bonus_friend);

                                        user_t *found = find_user(users, bonus_friend);

                                        while (menu_boolmenu_bool_5)
                                        {

                                            user_t *found = find_user(users, bonus_friend);

                                            // if no user is found
                                            if (found == NULL)
                                            {
                                                printf("There was an error, this FRIEND: '%s' was not found\n\n", found);
                                                menu_boolmenu_bool_5 = false;
                                            }

                                            // if user is found
                                            else
                                            {
                                                display_posts_by_n(found, NUMBER);
                                                // break;
                                                menu_boolmenu_bool_5 = false;
                                            }
                                        }
                                        break;
                                    }
                                    // quiting the program
                                    else if (bonus_user_choice == 5)
                                    {
                                        printf("\nGoodbye, exiting program\n");
                                        menu_bool = false;
                                        teardown(users);
                                        break;
                                    }
                                }
                            }
                        }
                    }
                    break;
                }
            }
        }
    }
}
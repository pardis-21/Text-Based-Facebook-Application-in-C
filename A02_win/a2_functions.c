/*****************
    Student Name 	= Pardis Ehsani
    Student Number	= 101300400
*/
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>
#include <time.h>
#include "a2_nodes.h"
#include "a2_functions.h"
#include <ctype.h>

// Your solution goes here

user_t *add_user(user_t *users, const char *username, const char *password)
{
    // Registering New User
    user_t *new_user = malloc(sizeof(user_t));
    assert(new_user != NULL);
    strcpy(new_user->username, username);
    strcpy(new_user->password, password);
    new_user->friends = NULL;
    new_user->posts = NULL;
    new_user->next = NULL;

    // comparing the usernames
    if (users == NULL || strcmp(users->username, username) > 0)
    {
        new_user->next = users;
        // users = new_user;
        return new_user;
    }
    // more than one node
    // if users!= NULL;
    user_t *current = users;
    // for (current; current->next != NULL; current = current->next)

    // going through while loop to check that the current->next is not null and comparing them at once
    while (current->next != NULL && strcmp(current->next->username, username) < 0)
    {
        current = current->next;
    }
    new_user->next = current->next;
    current->next = new_user;
    return users;
}

/*
   Function that searches if the user is available in the database
   Return a pointer to the user if found and NULL if not found.
*/

user_t *find_user(user_t *users, const char *username)
{

    user_t *current_user = users;

    // ensuring that it goes through the each user
    while (current_user != NULL)
    {

        // comparing the usernames to see if its in the data base
        if (strcmp(current_user->username, username) == 0)
        {
            return current_user;
        }
        // if not found, it will go to the next one
        current_user = current_user->next;
    }

    return NULL;
}

friend_t *create_friend(const char *username)
{
    friend_t *new_friend = malloc(sizeof(friend_t));
    assert(new_friend != NULL);

    // copying the username into the username
    strcpy(new_friend->username, username);
    new_friend->next = NULL;

    return new_friend;
}
void add_friend(user_t *user, const char *friend)
{

    friend_t *new_friend = create_friend(friend);

    // this case is when theres no node at all and to just add it as the first node
    if (user->friends == NULL || strcmp(user->friends->username, friend) > 0)
    {
        new_friend->next = user->friends;
        user->friends = new_friend;
    }
    else
    {
        // more than one node
        // essentially : if (users!= NULL);
        friend_t *current = user->friends;

        // iterating through the loop
        for (current; current->next != NULL; current = current->next)
        {

            // ensuring it is added in alphabetical order
            if (strcmp(current->next->username, friend) > 0)
            {
                new_friend->next = current->next;
                current->next = new_friend;
                break;
            }
        }
        // if last node, add it as the last one
        if (current->next == NULL)
        {
            current->next = new_friend;
        }
    }
}

/*
   Function that removes a friend from a user's friend list.
   Return true of the friend was deleted and false otherwise.
*/

_Bool delete_friend(user_t *user, char *friend_name)
{

    friend_t *delete_friend_node = user->friends;
    // empty list
    if (delete_friend_node == NULL)
    {
        return false;
    }
    // deleting head node
    if (strcmp(delete_friend_node->username, friend_name) == 0)
    {
        user->friends = delete_friend_node->next;
        free(delete_friend_node);
        return true;
    }
    // deleting friend in list
    for (delete_friend_node; delete_friend_node->next != NULL; delete_friend_node = delete_friend_node->next)
    {
        if (strcmp(delete_friend_node->next->username, friend_name) == 0)
        {
            friend_t *temp = delete_friend_node->next;
            delete_friend_node->next = delete_friend_node->next->next;
            free(temp);
            return true;
        }
    }
    return false;
}

/*
   Function that removes a post from a user's list of posts.
   Return true if the post was deleted and false otherwise.
*/

_Bool delete_post(user_t *user)
{

    post_t *delete_user_post = user->posts;

    // if there are no posts for that user
    if (delete_user_post == NULL)
    {
        printf("No posts to delete\n");
        return false;
    }
    // if there are posts to delete
    else
    {
        user->posts = delete_user_post->next;
        free(delete_user_post);
        delete_user_post = NULL;
        // display_all_user_posts(user);
        return true;
    }
}

/*
   Function that creates a new user's post.
   Return the newly created post.
*/
post_t *create_post(const char *text)
{

    // creating a new post
    post_t *new_post = malloc(sizeof(post_t));
    assert(new_post != NULL);
    new_post->next = NULL;
    strcpy(new_post->content, text);
    return new_post;
}

/*
   Function that adds a post to a user's timeline following a stack.
*/

void add_post(user_t *user, const char *text)
{

    // adding a new post into the list for that user
    post_t *new_post = create_post(text);
    new_post->next = user->posts;
    user->posts = new_post;
}

void print_menu()
{

    printf("***********************************************\n                MAIN MENU: \n***********************************************\n1. Register a new user\n2. Loging with existing user information\n3. Exit: \n");
}

void bonus_menu(char *bonus_user){
    printf("***********************************************\n");
    printf("                 Welcome %s\n", bonus_user);
    printf("***********************************************\n");
    printf("1. Manage user's profile (change password)\n");
    printf("2. Manage user's posts (add/remove)\n");
    printf("3. Manage user's friends (add/remove)\n");
    printf("4. Display user's posts\n");
    printf("5. Exit\n");

}

/*
   Function that  displays a specific user's posts (All posts)
*/

void display_all_user_posts(user_t *user)
{

    // no trace of the user
    if (user == NULL)
    {
        printf("There is no user to be found");
    }
    // no posts for the user
    if (user->posts == NULL)
    {
        printf("There are no posts for this user\n");
    }
    post_t *current_post = user->posts;
    int post_counter = 1;

    // that user exists with posts
    while (current_post != NULL)
    {
        printf("Post number: '%d'.\nContent: '%s' \n", post_counter, current_post->content);
        current_post = current_post->next;
        post_counter++;
    }
}

/*
   Function that displays a specific user's friends (All friends)
*/

void display_user_friends(user_t *user)
{

    if (user == NULL)
    {
        printf("USER NOT FOUND\n");
    }

    if (user->friends == NULL)
    {
        printf("FRIENDS NOT FOUND\n");
    }

    friend_t *current_friend = user->friends;

    while (current_friend != NULL)
    {
        printf("Friend list: '%s'", current_friend->username);
        current_friend = current_friend->next;
    }
}

/*
   Function that displays "number" of posts for a given user.
   After displaying "number" posts, it prompts if you want to display
   more posts.
   If there are no more post or the user types “n” or “N”, the function returns.
*/

void display_posts_by_n(user_t *users, int number)
{

    post_t *current_display_post = users->posts;

    if (users == NULL || current_display_post == NULL)
    {
        printf("There is nothing to display!\nReturning to main menu\n");
        return;
    }
    char user_choice[1];
    int display_post_counter = 0;
    int display_post_counter_2 = 0;

    while (current_display_post != NULL)
    {
        display_post_counter++;

        printf("Post Number: '%d': %s\n", display_post_counter, current_display_post->content);
        current_display_post = current_display_post->next;

        if (display_post_counter % number == 0)
        {

            printf("Would you like to display more posts?(Y/N): \n");
            scanf("%s", user_choice);
            if (user_choice[0] == 'y' || user_choice[0] == 'Y')
            {
                printf("Post Number: '%d': %s\n", display_post_counter, current_display_post->content);
                continue;
            }
            else if (user_choice[0] == 'n' || user_choice[0] == 'N')
            {
                printf("Returning to main menu\n");
                return;
            }
            else
            {
                printf("INVALID CHOICE\n");
                return;
            }
        }

        if (current_display_post == NULL || display_post_counter == 0)
        {
            printf("There is nothing to display!\nReturning to main menu!\n");
        }

        if (display_post_counter == number)
        {
            printf("From user: '%s', Post number: '%d', Posted: '%s'\n", users->username, display_post_counter, current_display_post->content);
        }
    }
}
/*
   Function that free all users from the database before quitting the application.
*/
void teardown(user_t *users)
{
    // have to free everything individually
    user_t *current_user = users;
    post_t *current_post = users->posts;
    friend_t *current_friend = users->friends;

    for (current_post; current_post != NULL; current_post = current_post->next)
    {
        current_post = current_post->next;
        free(current_post);

        for (current_friend; current_friend != NULL; current_friend = current_friend->next)
        {
            current_friend = current_friend->next;
            free(current_friend);
        }
        for (current_user; current_user != NULL; current_user = current_user->next)
        {
            current_user = current_user->next;
            free(current_friend);
        }
    }
    printf("Your facebook has been cleared!\n");
}

//lower case function checker for password bonus

void bonus_lowercase(char* bonus_username) {
    while (*bonus_username) 
    {
        *bonus_username = tolower((unsigned char)*bonus_username); 
        bonus_username++; 
    }
}

/*
   ******** DONT MODIFY THIS FUNCTION ********
   Function that reads users from the text file.
   IMPORTANT: This function shouldn't be modified and used as is
   ******** DONT MODIFY THIS FUNCTION ********
*/
user_t *read_CSV_and_create_users(FILE *file, int num_users)
{
    srand(time(NULL));
    user_t *users = NULL;
    char buffer[500];
    fgets(buffer, sizeof(buffer), file); // Read and discard the header line
    int count = 0;
    for (int i = 0; i < num_users; i++)
    {
        fgets(buffer, sizeof(buffer), file);
        buffer[strcspn(buffer, "\r\n")] = 0; // Remove newline characters

        char *token = strtok(buffer, ",");
        char *token2 = strtok(NULL, ",");
        users = add_user(users, token, token2);
        char *username = token;

        token = strtok(NULL, ",");

        user_t *current_user = users;
        for (; current_user != NULL && strcmp(current_user->username, username) != 0; current_user = current_user->next)
            ;

        while (token != NULL && strcmp(token, ",") != 0 && count < 3)
        {
            if (strcmp(token, " ") != 0)
            {
                add_friend(current_user, token);
            }
            token = strtok(NULL, ",");
            count++;
        }
        count = 0;

        // token = strtok(NULL, ",");
        while (token != NULL && strcmp(token, ",") != 0)
        {
            add_post(current_user, token);
            token = strtok(NULL, ",");
        }
    }
    return users;
}

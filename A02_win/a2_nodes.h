/********* nodes.h ********
    Student Name 	= Pardis Ehsani
    Student Number	= 101300400
*/

/********** DON'T MODIFY **********/
// Structure to represent a linked list of users

#ifndef NODE
#define NODE

//#include <stdio.h> // For FILE


typedef struct user
{
    char username[30];
    char password[15];
    struct friend *friends;
    struct post *posts;
    struct user *next;
} user_t;




// Structure to represent a linked list of a user's posts
typedef struct post
{
    char content[250];
    struct post *next;
} post_t;

//bonus friend structure
typedef struct friend{
 char username[30];
 struct post **posts;
 struct friend *next;
}friend_t;

#endif
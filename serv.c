#include <netinet/in.h> //structure for storing address information 
#include <stdio.h> 
#include <string.h>
#include <stdlib.h> 
#include <sys/socket.h> //for socket APIs 
#include <sys/types.h> 
#include "list.h"
#include <signal.h>

#define PORT 9001
#define ACK "ACK"
 
list_t *mylist; // making list a global variable for signal handler

void sigint_handler(int sig){
 printf("Ctrl-C activated! Freeing the list and terminating \n"); // FIXED: Added missing semicolon
 if (mylist){
   list_free(mylist);
 }
 exit(0);
}

int main(int argc, char const* argv[])
{
   int n, val, idx;
   int servSockD = socket(AF_INET, SOCK_STREAM, 0);

   char buf[1024];
   char sbuf[1024];
   char* token;

   struct sockaddr_in servAddr;

   servAddr.sin_family = AF_INET;
   servAddr.sin_port = htons(PORT);
   servAddr.sin_addr.s_addr = INADDR_ANY;

   bind(servSockD, (struct sockaddr*)&servAddr,
        sizeof(servAddr));

   listen(servSockD, 1);
   printf("Server listening on port %d...\n", PORT); 

   int clientSocket = accept(servSockD, NULL, NULL);
   printf("Client connected.\n"); 
   mylist = list_alloc();  // create the list
   signal(SIGINT, sigint_handler);

   while(1){
       n = recv(clientSocket, buf, sizeof(buf), 0);
       
       if (n <= 0){
         printf("Client has been disconnected\n"); // Added newline
         break;
       }

       buf[n] = '\0';

       if(n > 0){
           token = strtok(buf, " ");
  
           if(strcmp(token,"exit") == 0){
             list_free(mylist);
             exit(0); 
           }
           else if(strcmp(token,"get_length") == 0){
             val = list_length(mylist);
             sprintf(sbuf,"%d", val);
           }
           else if(strcmp(token,"add_front") == 0){
             token = strtok(NULL, " ");
             val = atoi(token);
             list_add_to_front(mylist,val);
             sprintf(sbuf,"%s", ACK);
           }
           else if(strcmp(token,"remove_position") == 0){
             token = strtok(NULL, " ");
             idx = atoi(token);
             val = list_remove_at_index(mylist,idx);
             sprintf(sbuf,"%d",val);
           }
           else if(strcmp(token,"print") == 0){
             sprintf(sbuf,"%s", listToString(mylist));
           }
           else if(strcmp(token,"add_back")== 0){
             token = strtok(NULL, " ");
             val = atoi(token);
             list_add_to_back(mylist, val);
             sprintf(sbuf, "%s", ACK);
           }
           else if(strcmp(token,"add_position") == 0){
               token = strtok(NULL, " ");
               idx = atoi(token);
               token = strtok(NULL, " ");
               val = atoi(token);
               list_add_at_index(mylist, idx, val);
               sprintf(sbuf, "%s", ACK);
           }
           else if(strcmp(token,"remove_back") == 0){
               val = list_remove_from_back(mylist);
               sprintf(sbuf, "%d", val);
           }
           else if(strcmp(token,"remove_front") == 0){
               val = list_remove_from_front(mylist);
               sprintf(sbuf, "%d", val);
           }
           else if(strcmp(token,"get") == 0){
               token = strtok(NULL, " ");
               idx = atoi(token);
               val = list_get_elem_at(mylist, idx);
               sprintf(sbuf, "%d", val);
           }
           else {
               sprintf(sbuf, "Unknown command");
           }
           send(clientSocket, sbuf, sizeof(sbuf), 0);
       }
       memset(buf, '\0', 1024);
       memset(sbuf, '\0', 1024); // clear send buffer too
   }
   
   // Cleanup if loop breaks (client disconnect)
   list_free(mylist);
   return 0;
}

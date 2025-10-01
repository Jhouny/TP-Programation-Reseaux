/* Client pour les sockets
 *    socket_client ip_server port
 */

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

int main(int argc, char** argv )
{ 
  int    sockfd,newsockfd,clilen,chilpid,ok,nleft,nbwriten;
  char c;
  struct sockaddr_in cli_addr,serv_addr;

  if (argc!=3) {printf ("usage  socket_client server port\n");exit(0);}
 

  /*
   *  partie client 
   */
  printf ("client starting\n");  

  /* initialise la structure de donnee */
  bzero((char*) &serv_addr, sizeof(serv_addr));
  serv_addr.sin_family       = AF_INET;
  serv_addr.sin_addr.s_addr  = inet_addr(argv[1]);
  serv_addr.sin_port         = htons(atoi(argv[2]));
  
  /* ouvre le socket */
  if ((sockfd=socket(AF_INET,SOCK_STREAM,0))<0)
    {printf("socket error\n");exit(0);}
  
  /* effectue la connection */
  if (connect(sockfd,(struct sockaddr*)&serv_addr,sizeof(serv_addr))<0)
    {
      perror("connect");
      printf("socket EEerror\n");
      exit(EXIT_FAILURE);
    }
    
  // Listen for the time from the server
  char buffer[256];
  bzero(buffer, 256);
  int n = read(sockfd, buffer, 255);
  if (n < 0) {
      perror("ERROR reading from socket");
      exit(EXIT_FAILURE);
  }
  
  printf("Received %d bytes from server\n", n);

  // Convert network byte order to host byte order
  unsigned long time_val = ntohl(*(unsigned long *)buffer);
  // RFC 868 time is seconds since Jan 1, 1900
  // Unix time is seconds since Jan 1, 1970
  // Difference is 70 years = 2208988800 seconds
  if (time_val > 2208988800UL)
  {
    time_val -= 2208988800UL; // Convert to Unix timestamp
    printf("Current time from server: %lu (Unix timestamp)\n", time_val);
    printf("Human readable: %s", ctime((time_t *)&time_val));
  } else {
    printf("Current time from server: %lu\n", time_val);
  }

   close(sockfd);
   return 1;

}

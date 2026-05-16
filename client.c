#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <netdb.h>
 
# define SERVER_PORT 1234
# define CLIENT_PORT 1235
# define BUFFER_SIZE 4096

void run_client(struct sockaddr_in server_info, char* message, char* buffer){
 
	socklen_t address_len = sizeof(server_info);
	struct hostent *client;

	int client_socket_fd = socket(AF_INET, SOCK_STREAM, 0);

	if (client_socket_fd == -1){
		perror("client error");
		exit(1);
		close(client_socket_fd);
	}

	struct sockaddr_in client_info;
	memset(&client_info, 0, sizeof(client_info)); 
	client_info.sin_family = AF_INET;
    client = gethostbyname("localhost");
    if (client == NULL) {
        perror("host name resolve error");
    }

    memcpy(&server_info.sin_addr, client->h_addr_list[0], client->h_length);
	client_info.sin_port = htons(CLIENT_PORT);
 
	printf("%s","[client][info] socket done\n");

	int connect_state = connect(client_socket_fd, (struct sockaddr *)&server_info, address_len);
    if (connect_state != 0){
        perror("error");
    }
    printf("%s","[client][info] connect done\n");
	
	while (1){
		ssize_t write_size = write(client_socket_fd, message, strlen(message));
		if (write_size <= 0){
			continue;
		}
		printf("%s \"%s\" [%d %s]\n","[client][info] Wrote", message, (int)write_size, " chars");
		break;
	}
    
	memset(buffer, 0, BUFFER_SIZE);
	
	ssize_t read_size = recv(client_socket_fd, buffer, BUFFER_SIZE, 0);
	if (read_size < 0){
		perror("recv");
 	}
	else if(read_size == 0){
		printf("%s\n","[client][info] Connection Closed");
 	}
	else{
	buffer[read_size] = '\0';
	printf("%s\r\n%s\r\n[%d %s]\n","[client][info] Recieved", buffer, (int)read_size, " chars");
	}

	close(client_socket_fd);
	printf("%s", "[client][info] socket closed");
}

 

int main(int argc, char* const argv[]){
	struct sockaddr_in server_info;
	struct hostent *host;
	
	char message[BUFFER_SIZE];
	char buffer[BUFFER_SIZE];
	char* query = "2+10\0";

	if (argc == 2){
		query = argv[1];
	}

	memset(message, 0, BUFFER_SIZE);

	sprintf(message, "%s %s%s %s","GET", "/calc?query=", query, "HTTP/1.1");
    
	memset(&server_info, 0, sizeof(server_info)); 
	host = gethostbyname("localhost");
    if (host == NULL) {
        perror("host name resolve error");
    }

    memcpy(&server_info.sin_addr, host->h_addr_list[0], host->h_length);
	server_info.sin_family = AF_INET;
	server_info.sin_port = htons(SERVER_PORT);	
	run_client(server_info, message, buffer);

}

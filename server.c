#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <netdb.h>

# define SERVER_PORT 1234
# define BUFFER_SIZE 4096


void request_to_response(char* response, char* request){
    char* request_type = "GET \0";
    char* endpoint = "calc\0";
    char* query_str = "?query=\0";
    char* http_version = "HTTP/1.1\0";
    char* additional = "Content-Type: text/plain\0";
    char leftover[BUFFER_SIZE];

    int formula_start_index;
    int a,b;
    
    if (memcmp(request_type, request, 3) != 0){
        sprintf(response, "%s %d %s", http_version, 400, "Bad Request\0" );
        return;
    }
    char* calc_start_ptr = strstr(request, query_str);
    if (calc_start_ptr != NULL){
        
        formula_start_index = calc_start_ptr - request + strlen(query_str);
        sscanf(request + formula_start_index, "%d+%d %s", &a, &b, leftover);
        sprintf(response, "%s %s\r\n%s\r\n\r\n%d", http_version, "200 OK\0", additional, a+b);
        return;
    }
    perror("request_to_response");
    sprintf(response, "%s %d %s", http_version, 400, " Bad Request\0" );
    return;
}


void run_server(struct sockaddr_in server_info, char* message, char* buffer){

	socklen_t address_len = sizeof(server_info);
	printf("[server][info] addr_len : %d\n", (int)address_len);
	
    int server_socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    printf("[server][info] fd : %d\n", server_socket_fd);
	
    if (server_socket_fd < 0){
		perror("socket error");
		close(server_socket_fd);
		exit(1);
	}

	int socket_bind = bind(server_socket_fd, (struct sockaddr *)&server_info, address_len);

	if (socket_bind < 0){
		perror("bind error");
		close(server_socket_fd);
		exit(1);
	}
	
    printf("%s","[server][info] bind done\n");
	
    int listen_state = listen(server_socket_fd, 5);
	
    if (listen_state != 0){
		perror("listen error");
		close(server_socket_fd);
		exit(1);
	}
	
    printf("%s","[server][info] listen done\n");
	
	int accept_state = accept(server_socket_fd, (struct sockaddr *)&server_info, &address_len);

	if (accept_state < 0){
		perror("accept error");
		close(server_socket_fd);
		exit(1);
	}
	
    printf("%s","[server][info] accept done\n");
    memset(buffer, 0, BUFFER_SIZE);
    while (1){
		ssize_t read_size = recv(accept_state, buffer, BUFFER_SIZE, 0);
		if (read_size <= 0){
            perror("recv");
			continue;
		}
        buffer[read_size] = '\0';
        printf("%s \"%s\" [%d %s]\n","[server][info] Recieved", buffer, (int)read_size, " chars");
		break;
	}
    memset(message, 0, BUFFER_SIZE);
   	request_to_response(message, buffer);

    while (1){
        ssize_t write_size = write(accept_state, message, strlen(message));
        if (write_size <= 0){
            perror("write");
			continue;
		}
		printf("%s\r\n%s\r\n[%d %s]\n","[server][info] Wrote", message, (int)write_size, " chars");
		break;
	}
    close(server_socket_fd);
    close(accept_state);
    printf("%s", "[server][info] socket closed");
}

int main(){
    
    struct sockaddr_in server_info;
	struct hostent *host;

    char message[BUFFER_SIZE];
    char buffer[BUFFER_SIZE];
    
    memset(&server_info, 0, sizeof(server_info)); 
    
    host = gethostbyname("localhost");
    if (host == NULL) {
        perror("host name resolve error");
    }

    memcpy(&server_info.sin_addr, host->h_addr_list[0], host->h_length);
    server_info.sin_family = AF_INET;
	server_info.sin_port = htons(SERVER_PORT);

	run_server(server_info, message, buffer);

}
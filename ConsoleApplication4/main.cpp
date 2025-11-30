#include <sys/socket.h>
#include <iostream>
#include <string.h>
#include <netinet/in.h>
#include <unistd.h>
int main()
{
	int cfd, rd, we;
	struct sockaddr_in server_addr;
	char s0[1024], s1[1024];
	cfd = socket(AF_INET, SOCK_STREAM, 0);
	if (cfd == -1)
	{
		std::cerr << "Socket creation failed!" << std::endl;
		return -1;
	}
	bzero(&server_addr, sizeof(server_addr));
	server_addr.sin_family = AF_INET;
	server_addr.sin_port = htons(8082);
	server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
	if (connect(cfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1)
	{
		std::cerr << "Connection failed!" << std::endl;
		return -1;
	}
	rd = read(cfd, s0, 1024);
	if (rd == -1)
	{
		std::cerr << "Read failed!" << std::endl;
		return -1;
	}
	std::cout << "Received from server: " << s0 << std::endl;
	while (1) {
		std::scanf("%s", s1);
		we = write(cfd, s1, 1024);
		if (we == -1)
		{
			std::cerr << "Write failed!" << std::endl;
			return -1;
		}
		rd = read(cfd, s0, 1024);
		if (rd == -1)
		{
			std::cerr << "Read failed!" << std::endl;
			return -1;
		}
		std::cout << "Echo from server: " << s0 << std::endl;
	}
	close(cfd);
	return 0;

}
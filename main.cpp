#include "./Common.h"

char *SERVERIP = (char *)"127.0.0.1";
#define SERVERPORT 9000
#define BUFSIZE    50

int main(int argc, char *argv[]) {
	int retval;

	// 명령행 인수가 있으면 IP 주소로 사용
	if (argc > 1) SERVERIP = argv[1];

	// 소켓 생성
	SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
	if (sock == INVALID_SOCKET) err_quit("socket()");

	// connect()
	struct sockaddr_in serveraddr;
	memset(&serveraddr, 0, sizeof(serveraddr));
	serveraddr.sin_family = AF_INET;
	inet_pton(AF_INET, SERVERIP, &serveraddr.sin_addr);
	serveraddr.sin_port = htons(SERVERPORT);
	retval = connect(sock, (struct sockaddr *)&serveraddr, sizeof(serveraddr));
	if (retval == SOCKET_ERROR) err_quit("connect()");

	// 데이터 통신에 사용할 변수
	char buf[BUFSIZE];
	const char *testdata[] = {
		"안녕하세요",
		"반가워요",
		"오늘따라 할 이야기가 많을 것 같네요",
		"저도 그렇네요",
	};
	int len;

	// 서버와 데이터 통신
	for (int i = 0; i < 4; i++) {
		// 데이터 입력(시뮬레이션)
		len = (int)strlen(testdata[i]);
    memset(buf, 0, sizeof(buf));
		strncpy(buf, testdata[i], len);

    // 보내기 전 데이터 출력
    printf("[TCP 클라이언트] %s : [Byte 수] %d\n", testdata[i], len);

		// 고정 길이 데이터 보내기
		retval = send(sock, (char *)&len, sizeof(int), 0);
		if (retval == SOCKET_ERROR) {
      err_display("send()");
			break;
		} else {
      printf("[TCP 클라이언트 (고정 길이)] %d바이트를 보냈습니다.\n", retval);
    }
    
		// 가변 길이 데이터 보내기
    retval = send(sock, buf, len, 0);
		if (retval == SOCKET_ERROR) {
			err_display("send()");
			break;
		} else {
      printf("[TCP 클라이언트 (가변 길이)] %d바이트를 보냈습니다.\n", retval);
    }

    printf("[TCP 클라이언트] %lu+%d바이트를 보냈습니다.\n", sizeof(int), len);
	}

	// 소켓 닫기
	close(sock);
	return 0;
}

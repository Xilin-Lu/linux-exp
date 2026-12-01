/* msg_q.c—演示消息队列的写入和读出 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/types.h>
#include <unistd.h>
#define BUFSZ 512

struct msg {                                            /* 消息结构 */
    long type;
    char text[BUFSZ];
};

int main(void)
{
    int qid;                                            /* 队列 ID */
    key_t key;                                          /* 队列键值 */
    int len1, len2;
    struct msg pmsg_w, pmsg_r;

    key = IPC_PRIVATE;
    if ((qid = msgget(key, IPC_CREAT | 0666)) < 0) {    /* 创建队列 */
        perror("msgget:create");
        exit(EXIT_FAILURE);
    }
    puts("Enter message to post:");
    if ((fgets(pmsg_w.text, BUFSZ, stdin)) == NULL) {   /* 获取消息 */
        puts("Wrong,no message to post.");
        exit(EXIT_FAILURE);
    }
    pmsg_w.type = 10;
    len1 = (int)strlen(pmsg_w.text);
    if ((msgsnd(qid, &pmsg_w, (size_t)len1, IPC_NOWAIT)) < 0) { /* 把消息加到队列中 */
        perror("msgsnd");
        exit(EXIT_FAILURE);
    }
    puts("message posted.");
    puts("**************");
    /* 下面是从队列中提取并显示消息 */
    len2 = (int)msgrcv(qid, &pmsg_r, BUFSZ, 10, IPC_NOWAIT | MSG_NOERROR);
    if (len2 > 0) {
        pmsg_r.text[len2] = '\0';
        printf("reading queue id=%05d\n", qid);
        printf("message type=%05ld\n", pmsg_r.type);
        printf("message length=%d bytes\n", len2);
        printf("message text=%s", pmsg_r.text);
    } else {
        perror("msgrcv");
        msgctl(qid, IPC_RMID, NULL);
        exit(EXIT_FAILURE);
    }
    msgctl(qid, IPC_RMID, NULL);
    exit(EXIT_SUCCESS);
}

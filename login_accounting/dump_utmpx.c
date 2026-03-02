/* dump_utmpx.c -- чтение данных из utmp с применением структуры utmpx */
#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <errno.h>

#include <paths.h>
#include <time.h>
#include <utmpx.h>

int main (int argc, char *argv[])
{
	struct utmpx *ut;

	if (argc > 1 && strcmp(argv[1], "--help") == 0) {
		printf ("%s [utmp-pathname]\n", argv[0]);
		return 0;
	}
	if (argc > 1)
		if (utmpxname (argv[1]) == -1) {
			fprintf (stderr, "utmpxname: %s", strerror(errno));
			return 1;
		}

	setutxent ();

	printf ("user     type        PID line    id        host       date/time\n");

	while ((ut = getutxent()) != NULL) {
		printf ("%-8s ", ut->ut_user);
		printf ("%-9.9s ",
			(ut->ut_type == EMPTY) ?	 "EMPTY" :
			(ut->ut_type == RUN_LVL) ?	 "RUN_LVL" :
			(ut->ut_type == BOOT_TIME) ?	 "BOOT_TIME" :
			(ut->ut_type == NEW_TIME) ?	 "NEW_TIME" :
			(ut->ut_type == OLD_TIME) ?	 "OLD_TIME" :
			(ut->ut_type == INIT_PROCESS) ?	 "INIT_PROCESS" :
			(ut->ut_type == LOGIN_PROCESS) ? "LOGIN_PROCESS" :
			(ut->ut_type == USER_PROCESS) ?	 "USER_PROCESS" :
			(ut->ut_type == DEAD_PROCESS) ?	 "DEAD_PROCESS" : "???");
		printf ("%5ld %-6.6s %-3.5s %-9.9s ", (long) ut->ut_pid,
			ut->ut_line, ut->ut_id, ut->ut_host);
		printf ("%s", ctime((time_t *) &(ut->ut_tv.tv_sec)));
	}

	endutxent();

	return 0;
}

/*
$ ./dump_utmpx 
user     type        PID line    id        host       date/time
reboot   BOOT_TIME     0 ~      ~~  6.1.0-40- Sun Dec  4 06:03:17 37214788
runlevel RUN_LVL      53 ~      ~~  6.1.0-40- Mon Aug 10 15:24:29 55970882
LOGIN    LOGIN_PRO   517 ttyS0  tyS0L           Tue Jul 12 15:35:09 59018208
testuser USER_PROC   556 tty1   tty1t           Thu Jun  3 04:29:50 124940483
testuser USER_PROC   560 pts/0  ts/0t 192.168.1 Sat May 29 06:48:41 103279154

$ ./dump_utmpx /var/log/wtmp 
...
shutdown RUN_LVL       0 ~      ~~  6.1.0-40- Sat Oct  6 13:08:24 15453696
reboot   BOOT_TIME     0 ~      ~~  6.1.0-40- Sun Dec  4 06:03:17 37214788
runlevel RUN_LVL      53 ~      ~~  6.1.0-40- Mon Aug 10 15:24:29 55970882
         INIT_PROC   517 ttyS0  tyS0           Tue Jul 12 15:35:09 59018208
         INIT_PROC   516 tty1   tty1           Tue Jul 12 15:35:09 59018208
LOGIN    LOGIN_PRO   516 tty1   tty1L           Tue Jul 12 15:35:09 59018208
LOGIN    LOGIN_PRO   517 ttyS0  tyS0L           Tue Jul 12 15:35:09 59018208
testuser USER_PROC   516 tty1                 Thu Oct 23 05:23:10 85606977
testuser USER_PROC   560 pts/0  ts/0t 192.168.1 Sat May 29 06:48:41 103279154
*/
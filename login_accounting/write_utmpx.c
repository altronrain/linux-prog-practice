/* dump_utmpx.c -- запись данных в utmp и wtmp с применением структуры utmpx */
#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <errno.h>

#include <paths.h>
#include <time.h>
//#include <sys/time.h>
#include <utmpx.h>

int main (int argc, char *argv[])
{
	struct utmpx ut;
	//struct timeval tv;
	char dev[] = "web0";

	if (argc < 2 || strcmp(argv[1], "--help") == 0) {
		printf ("%s username [sleep-time]\n", argv[0]);
		return 0;
	}

	memset (&ut, 0, sizeof (struct utmpx));

	ut.ut_type = USER_PROCESS;
	strncpy (ut.ut_user, argv[1], sizeof (ut.ut_user));
	if (time ((time_t*) &ut.ut_tv.tv_sec) == -1) {
		fprintf (stderr, "time: %s", strerror(errno));
		return 1;
	}
	/*
	if (gettimeofday (&tv, NULL) == -1) {
		fprintf (stderr, "gettimeofday: %s", strerror(errno));
		return 1;
	}
	ut.ut_tv.tv_sec = tv.tv_sec;
	ut.ut_tv.tv_usec = tv.tv_usec;
	*/
	ut.ut_pid  = getpid ();
	strncpy (ut.ut_line, dev, sizeof (ut.ut_line));
	strncpy (ut.ut_id, dev + 3, sizeof (ut.ut_id));

	printf ("Creating login entries in utpm and wtmp\n");
	printf ("\t\tusing pid %ld, line %.*s, id %.*s\n",
		(long) ut.ut_pid, (int) sizeof (ut.ut_line), ut.ut_line,
		(int) sizeof (ut.ut_id), ut.ut_id);

	setutxent ();
	if (pututxline(&ut) == NULL) {
		fprintf (stderr, "pututxline: %s", strerror(errno));
		return 2;
	}
	updwtmpx (_PATH_WTMP, &ut);

	sleep ((argc > 2) ? atoi(argv[2]) : 15);

	ut.ut_type = DEAD_PROCESS;
	time ((time_t*) &ut.ut_tv.tv_sec);
	memset (&ut.ut_user, 0, sizeof (ut.ut_user));

	printf ("Creating logout entries in utmp and wtmp\n");

	setutxent ();
	if (pututxline(&ut) == NULL) {
		fprintf (stderr, "pututxline: %s", strerror(errno));
		return 3;
	}
	updwtmpx (_PATH_WTMP, &ut);
	
	endutxent();

	return 0;
}

/*
$ sudo ./write_utmpx oper 30
Creating login entries in utpm and wtmp
                using pid 783, line web0, id 0
^Z
[1]+  Stopped                 sudo ./write_utmpx oper 30

$ ./dump_utmpx 
...
oper     USER_PROC   783 web0   0             Mon Mar  2 20:02:08 2026

$ fg
sudo ./write_utmpx oper 30
Creating logout entries in utmp and wtmp

$ ./dump_utmpx
...
         DEAD_PROC   783 web0   0             Mon Mar  2 20:03:50 2026

$ ./dump_utmpx /var/log/wtmp
...
oper     USER_PROC   783 web0   0             Mon Mar  2 20:02:08 2026
         DEAD_PROC   783 web0   0             Mon Mar  2 20:03:50 2026
*/
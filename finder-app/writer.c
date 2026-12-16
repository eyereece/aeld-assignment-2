#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <syslog.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    openlog("writer", LOG_PID, LOG_USER);

    // validate args
    if (argc != 3) {
	fprintf(stderr, "Error: writefile and writestr needed\n");
	syslog(LOG_ERR, "invalid num of args");
	closelog();
	return 1;
    }

    const char *writefile = argv[1];
    const char *writestr = argv[2];

    // create or overwrite the file
    int fd = open(writefile,
                  O_WRONLY | O_CREAT | O_TRUNC,
                  0644);

    if (fd == -1) {
	syslog(LOG_ERR, "failed to open %s: %s",
		writefile, strerror(errno));
	closelog();
	return 1;
    }

    // Log the operation
    syslog(LOG_DEBUG, "Writing %s to %s", writestr, writefile);

    // Write the string to the file
    size_t len = strlen(writestr);
    size_t total = 0;

    while (total < len) {
	ssize_t n = write(fd, writestr + total, len - total);

	if (n == -1 && errno == EINTR)
	    continue;

	if (n <= 0) {
	    syslog(LOG_ERR, "failed to write to %s", writefile);
	    close(fd);
	    closelog();
	    return 1;
	}

	total += (size_t)n;
    }

    // Close the file
    if (close(fd) == -1) {
	syslog(LOG_ERR, "failed to close %s: %s", writefile, strerror(errno));
	closelog();
	return 1;
    }

    closelog();
    return 0;
}

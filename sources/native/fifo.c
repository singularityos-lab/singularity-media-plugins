#define _GNU_SOURCE
#include <sys/stat.h>
#include <unistd.h>

/* Makes sure that path is a pipe with a name; anything else there is replaced. */
int singularity_media_fifo(const char *path)
{
	struct stat status;

	if (lstat(path, &status) == 0) {
		if (S_ISFIFO(status.st_mode))
			return 1;
		unlink(path);
	}
	return mkfifo(path, 0600) == 0;
}

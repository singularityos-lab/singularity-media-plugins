#define _GNU_SOURCE
#include <foundation/runtime.h>
#include <limits.h>
#include <stdint.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

/* Makes sure that target is a pipe with a name; anything else there is replaced. */
int32_t singularity_media_fifo(const fdn_string *target)
{
	char path[PATH_MAX];
	struct stat status;

	if (!target->data || target->length == 0 || target->length >= sizeof(path))
		return 0;
	memcpy(path, target->data, target->length);
	path[target->length] = '\0';
	if (lstat(path, &status) == 0) {
		if (S_ISFIFO(status.st_mode))
			return 1;
		unlink(path);
	}
	return mkfifo(path, 0600) == 0;
}

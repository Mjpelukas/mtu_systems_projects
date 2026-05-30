#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/select.h>
#include <errno.h>

#define BUFFER_SIZE 4096
#define PATH_MAX 1024
/* !!! IMPORTANT NOTES
	I use STDIN_FILENO instead of 0 in this program because I am scared of just putting 0
	I used 
!!! END THE NOTES */


/* Function: isDirectory
*    checks if the given path is a directory
* Parameters:
*	path - is the file path being looked at for a directory
*
*Return:
* 	returns nonzero if it is a directory, and returns 0 if not a directory.
*/
int isDirectory(const char *path) {
	struct stat statBuffer;
	if (stat(path, &statBuffer) != 0)
		return 0;
	return S_ISDIR(statBuffer.st_mode);
}

/* Function: createLogFiles
*		creates the log files
* Parameters:
*	dir - the directory
*	fdIn - the int to hold file descriptor for the input
*	fdOut - the int to hold file descriptor for the output
*	fdError - the int to hold file descriptor for the error
*
* Return:
*	Returns 0 if no errors, and -1 if errors making any of the file descriptors 
*/
int createLogFiles(const char *dir, int *fdIn, int *fdOut, int *fdError) {
	char filePath[PATH_MAX];

	//Create input log (0)
	snprintf(filePath, sizeof(filePath), "%s/0", dir);
	*fdIn = open(filePath, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (*fdIn == -1) return -1;

	//Create output log (1)
	snprintf(filePath, sizeof(filePath), "%s/1", dir);
	*fdOut = open(filePath, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (*fdOut == -1) return -1;

	//Create error log (2)
	snprintf(filePath, sizeof(filePath), "%s/2", dir);
	*fdError = open(filePath, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (*fdError == -1) return -1;

	return 0;
}

int main(int argc, char *argv[]) {
	if (argc < 3) {
		fprintf(stderr, "Usage: %s <program> <args...> <directory>\n", argv[0]);
		exit(1);
	}
	//Area for directory
	const char *dir = argv[argc-1];
	
	//Check if directory exists or needs to be created
	if (!isDirectory(dir)) {
		if (mkdir(dir, 0755) == -1) {
			//If file doesn't exist
			if (errno != EEXIST) {
				perror("Error: Failed to create directory");
				exit(1);
			}
			//If it exists but is not a directory, ie file with name of directory, so exit
			if (!isDirectory(dir)) {
				fprintf(stderr, "Error: %s exists but is not a directory\n", dir);
				exit(1);
			}
		}
	}

	//Check all the pipes and exit with error if fails
	int pipeIn[2], pipeOut[2], pipeError[2];
	if (pipe(pipeIn) == -1 || pipe(pipeOut) == -1 || pipe(pipeError) == -1) {
		perror("Error: Failed to create pipes");
		exit(1);
	}

	//Open log files
	int logOut, logError, logIn;
	if (createLogFiles(dir, &logIn, &logOut, &logError) == -1) {
		perror("Error: Failed to create log files");
		exit(1);
	}

	//make the fork and exit on fail
	pid_t pid = fork();
	if (pid == -1) {
		perror("Error: Fork failed");
		exit(1);
	}

	if (pid == 0) {  //Child process
		//Close read ends of output pipes and write end of input pipe
		close(pipeIn[1]);
		close(pipeOut[0]);
		close(pipeError[0]);
		
		//Redirect stdin, stdout, and stderr
		dup2(pipeIn[0], STDIN_FILENO);
		dup2(pipeOut[1], STDOUT_FILENO);
		dup2(pipeError[1], STDERR_FILENO);
		
		//Close remaining pipe ends
		close(pipeIn[0]);
		close(pipeOut[1]);
		close(pipeError[1]);

		//Create new argv array without the directory argument
		char **newArgv = malloc(sizeof(char*) * (argc-1));
		if (!newArgv) {
			perror("Error: Memory allocation failed");
			exit(1);
		}
		
		for (int i = 1; i < argc-1; i++) {
			newArgv[i-1] = argv[i];
		}
		newArgv[argc-2] = NULL;

		execv(argv[1], newArgv);
		perror("Error: Exec failed");
		free(newArgv);
		exit(1);
	}

	//Parent process
	//Close write ends of output pipes and read end of input pipe
	close(pipeIn[0]);
	close(pipeOut[1]);
	close(pipeError[1]);

	//Set pipes to non-blocking mode
	fcntl(STDIN_FILENO, F_SETFL, O_NONBLOCK);
	fcntl(pipeOut[0], F_SETFL, O_NONBLOCK);
	fcntl(pipeError[0], F_SETFL, O_NONBLOCK);

	//Vars for reading
	char buffer[BUFFER_SIZE];
	fd_set readFds;
	int maxFd = -1;

	//While loop for read pipe
	while (1) {
		//Zero and add file descriptors to the set
		FD_ZERO(&readFds);
		FD_SET(pipeOut[0], &readFds);
		FD_SET(pipeError[0], &readFds);
		FD_SET(STDIN_FILENO, &readFds);

		//Ternary expressions to decide pipe
		maxFd = pipeOut[0] > pipeError[0] ? pipeOut[0] : pipeError[0];
		maxFd = maxFd > STDIN_FILENO ? maxFd : STDIN_FILENO;

		int isReady = select(maxFd + 1, &readFds, NULL, NULL, NULL);
		if (isReady == -1) {
			//If true then skip the error and the break
			//Does this in case interrupted by a system call
			if (errno == EINTR) continue;
			perror("Error: Select failed");
			break;
		}

		//Handle stdin
		if (FD_ISSET(STDIN_FILENO, &readFds)) {
			ssize_t readCount = read(STDIN_FILENO, buffer, BUFFER_SIZE);
			//If more than 0, write
			if (readCount > 0) {
				write(pipeIn[1], buffer, readCount);
				write(logIn, buffer, readCount);
			}
			//Exactly zero, close
			if (readCount == 0) {
				close(pipeIn[1]);
				FD_CLR(STDIN_FILENO, &readFds);
			}
		}

		//Handle stdout
		if (FD_ISSET(pipeOut[0], &readFds)) {
			ssize_t readCount = read(pipeOut[0], buffer, BUFFER_SIZE);
			//If more than 0, write
			if (readCount > 0) {
				write(STDOUT_FILENO, buffer, readCount);
				write(logOut, buffer, readCount);
			}
			//Exactly zero, close
			if (readCount == 0) {
				close(pipeOut[0]);
				FD_CLR(pipeOut[0], &readFds);
			}
		}

		//Handle stderr
		if (FD_ISSET(pipeError[0], &readFds)) {
			ssize_t readCount = read(pipeError[0], buffer, BUFFER_SIZE);
			//If more than 0, write
			if (readCount > 0) {
				write(STDERR_FILENO, buffer, readCount);
				write(logError, buffer, readCount);
			}
			//Exactly zero, close
			if (readCount == 0) {
				close(pipeError[0]);
				FD_CLR(pipeError[0], &readFds);
			}
		}

		//Check if all pipes are closed
		if (!FD_ISSET(pipeOut[0], &readFds) && !FD_ISSET(pipeError[0], &readFds) && !FD_ISSET(STDIN_FILENO, &readFds)) {
			break;
		}
	}

	//Close log files
	close(logOut);
	close(logError);
	close(logIn);

	//End Program
	return 0;
}
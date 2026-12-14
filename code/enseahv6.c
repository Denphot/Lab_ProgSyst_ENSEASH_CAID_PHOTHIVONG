#define _POSIX_C_SOURCE 200809L
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <time.h>

#define BUFFER_SIZE 1024
#define MAX_ARGS 64
#define LONG_STR_SIZE 24
#define BASE_10 10
#define MS_PER_SEC 1000L
#define NS_PER_MS 1000000L

#define WELCOME_MSG "Welcome to ENSEA Tiny Shell.\nType 'exit' to quit.\n"
#define DEFAULT_PROMPT "enseash % "
#define PROMPT_START "enseash ["
#define PROMPT_CODE_SEP ":"
#define PROMPT_TIME_SEP "|"
#define PROMPT_TIME_UNIT "ms"
#define PROMPT_END "] % "
#define EXIT_LABEL "exit"
#define SIGN_LABEL "sign"
#define ERR_CMD_NOT_FOUND "Command not found\n"
#define BYE_MSG "Bye bye...\n"

void display_message(const char *msg) {
    write(STDOUT_FILENO, msg, strnlen(msg, BUFFER_SIZE));
}

void display_long(long value) {
    char num_buf[LONG_STR_SIZE];
    int idx = LONG_STR_SIZE - 1;

    if (value <= 0) {
        write(STDOUT_FILENO, "0", 1);
        return;
    }

    while (value > 0 && idx >= 0) {
        num_buf[idx--] = (char)('0' + (value % BASE_10));
        value /= BASE_10;
    }

    write(STDOUT_FILENO, &num_buf[idx + 1], (size_t)(LONG_STR_SIZE - 1 - idx));
}

void display_status(const char *label, int code, long duration_ms) {
    display_message(PROMPT_START);
    display_message(label);
    display_message(PROMPT_CODE_SEP);
    display_long((long)code);
    display_message(PROMPT_TIME_SEP);
    display_long(duration_ms);
    display_message(PROMPT_TIME_UNIT);
    display_message(PROMPT_END);
}

void display_prompt(int has_previous_cmd, int status, long duration_ms) {
    if (!has_previous_cmd) {
        display_message(DEFAULT_PROMPT);
        return;
    }

    if (WIFEXITED(status)) {
        display_status(EXIT_LABEL, WEXITSTATUS(status), duration_ms);
    } else if (WIFSIGNALED(status)) {
        display_status(SIGN_LABEL, WTERMSIG(status), duration_ms);
    }
}

ssize_t read_command(char *buffer) {
    ssize_t bytes_read = read(STDIN_FILENO, buffer, BUFFER_SIZE - 1);
    if (bytes_read > 0) {
        buffer[bytes_read - 1] = '\0';
    }
    return bytes_read;
}

/* Splits the command line into an array of arguments terminated by NULL */
int parse_arguments(char *command, char **args) {
    int argc = 0;
    size_t idx = 0;
    size_t len = strnlen(command, BUFFER_SIZE);

    while (idx < len && argc < MAX_ARGS - 1) {
        while (idx < len && (command[idx] == ' ' || command[idx] == '\t')) {
            command[idx++] = '\0';
        }
        if (idx >= len) {
            break;
        }
        args[argc++] = &command[idx];
        while (idx < len && command[idx] != ' ' && command[idx] != '\t') {
            idx++;
        }
    }
    args[argc] = NULL;
    return argc;
}

long compute_elapsed_ms(struct timespec start, struct timespec end) {
    long sec_diff = end.tv_sec - start.tv_sec;
    long nsec_diff = end.tv_nsec - start.tv_nsec;
    return (sec_diff * MS_PER_SEC) + (nsec_diff / NS_PER_MS);
}

/* Forks and executes a command with its arguments while measuring duration */
int execute_command(char **args, long *duration_ms) {
    struct timespec start_time;
    struct timespec end_time;
    int status = 0;

    clock_gettime(CLOCK_MONOTONIC, &start_time);
    pid_t pid = fork();

    if (pid == 0) {
        execvp(args[0], args);
        display_message(ERR_CMD_NOT_FOUND);
        exit(EXIT_FAILURE);
    } else if (pid > 0) {
        waitpid(pid, &status, 0);
        clock_gettime(CLOCK_MONOTONIC, &end_time);
        *duration_ms = compute_elapsed_ms(start_time, end_time);
    }

    return status;
}

int main(void) {
    char command[BUFFER_SIZE];
    char *args[MAX_ARGS];
    int status = 0;
    long duration_ms = 0;
    int has_previous_cmd = 0;

    display_message(WELCOME_MSG);

    while (1) {
        display_prompt(has_previous_cmd, status, duration_ms);

        ssize_t bytes_read = read_command(command);
        if (bytes_read <= 0) {
            display_message("\n");
            break;
        }

        int argc = parse_arguments(command, args);
        if (argc == 0) {
            continue;
        }
        if (strncmp(args[0], EXIT_LABEL, BUFFER_SIZE) == 0) {
            display_message(BYE_MSG);
            break;
        }

        status = execute_command(args, &duration_ms);
        has_previous_cmd = 1;
    }

    return EXIT_SUCCESS;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <errno.h>

typedef struct {
    int is_running;
    time_t start_timestamp;
    long accumulated_seconds;
} TimerState;

void get_state_path(char *buffer, size_t size) {
    #ifdef _WIN32
        const char *home = getenv("USERPROFILE");
        if (home == NULL) home = "C:\\";
        snprintf(buffer, size, "%s\\timer_state.dat", home);
    #else
        const char *home = getenv("HOME");
        if (home == NULL) home = "/tmp";
        snprintf(buffer, size, "%s/.timer_state.dat", home); 
    #endif
}


void format_duration(long total_seconds, char *buffer, size_t size) {
    int h = total_seconds / 3600;
    int m = (total_seconds % 3600) / 60;
    int s = total_seconds % 60;
    snprintf(buffer, size, "%02d:%02d:%02d", h, m, s);
}

TimerState load_state() {
    char path[512];
    get_state_path(path, sizeof(path));

    TimerState state = {0, 0, 0};
    FILE *fp = fopen(path, "rb");
    if (fp != NULL) {
        if (fread(&state, sizeof(TimerState), 1, fp) != 1) {
            state.is_running = 0;
            state.accumulated_seconds = 0;
        }
        fclose(fp);
    }
    return state;
}

void save_state(TimerState state) {
    char path[512];
    get_state_path(path, sizeof(path));

    FILE *fp = fopen(path, "wb");
    if (fp == NULL) {
        perror("Error saving state file");
        exit(EXIT_FAILURE);
    }
    fwrite(&state, sizeof(TimerState), 1, fp);
    fclose(fp);
}

void handle_start() {
    TimerState state = load_state();

    if (state.is_running) {
        fprintf(stderr, "Error: Timer is already running.\n");
        return;
    }

    time(&state.start_timestamp);
    state.is_running = 1;
    save_state(state);

    char acc_str[20];
    format_duration(state.accumulated_seconds, acc_str, sizeof(acc_str));

    if (state.accumulated_seconds > 0) {
        printf("Timer resumed. Previous duration: %s\n", acc_str);
    } else {
        printf("Timer started.\n");
    }
}

void handle_stop() {
    TimerState state = load_state();

    if (!state.is_running) {
        fprintf(stderr, "Error: Timer is not running.\n");
        return;
    }

    time_t now;
    time(&now);

    long session_seconds = (long)difftime(now, state.start_timestamp);
    state.accumulated_seconds += session_seconds;
    state.is_running = 0;
    
    save_state(state); 

    char total_str[20];
    format_duration(state.accumulated_seconds, total_str, sizeof(total_str));
    
    printf("Timer paused.\n");
    printf("Total Duration: %s\n", total_str);
}

void handle_reset() {
    char path[512];
    get_state_path(path, sizeof(path));

    if (remove(path) == 0) {
        printf("Timer reset. History cleared.\n");
    } else {
        if (errno == ENOENT) {
            printf("Timer is already clean.\n");
        } else {
            perror("Error resetting timer");
        }
    }
}

void handle_status() {
    TimerState state = load_state();
    long total_seconds = state.accumulated_seconds;

    if (state.is_running) {
        time_t now;
        time(&now);
        total_seconds += (long)difftime(now, state.start_timestamp);
    }

    char time_str[20];
    format_duration(total_seconds, time_str, sizeof(time_str));

    printf("Status:        %s\n", state.is_running ? "RUNNING" : "PAUSED");
    printf("Total Elapsed: %s\n", time_str);
}

void print_usage(const char *prog_name) {
    fprintf(stderr, "Usage: %s [start|stop|reset|status]\n", prog_name);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    if (strcmp(argv[1], "start") == 0) {
        handle_start();
    } else if (strcmp(argv[1], "stop") == 0) {
        handle_stop();
    } else if (strcmp(argv[1], "reset") == 0) {
        handle_reset();
    } else if (strcmp(argv[1], "status") == 0) {
        handle_status();
    } else {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
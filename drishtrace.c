#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <curl/curl.h>

#define MAX_SITES 2500
#define THREAD_COUNT 20

typedef struct {
    char name[100];
    char url[400];
} Site;

Site sites[MAX_SITES];
int total_sites = 0;
int current_index = 0;
int found_count = 0;
char target_username[100];
FILE *output_file = NULL;

pthread_mutex_t index_lock = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t print_lock = PTHREAD_MUTEX_INITIALIZER;

size_t discard_data(void *buffer, size_t size, size_t nmemb, void *userp) {
    return size * nmemb;
}

void print_banner() {
    printf("\n\033[1;31m");
    printf("                 .---.\n");
    printf("                /     \\\n");
    printf("               | () () |\n");
    printf("                \\  ^  /\n");
    printf("                 |||||\n");
    printf("                _|||||_\n");
    printf("               / /   \\ \\\n\n");
    printf("\033[1;36m");
    printf("█▀▄ █▀█ █ █▀▀ █ █ ▀█▀ █▀█ ▄▀█ █▀▀ █▀▀\n");
    printf("█▄▀ █▀▄ █ ▀▀█ █▀█  █  █▀▄ █▀█ █   █▀▀\n");
    printf("▀▀  ▀ ▀ ▀ ▀▀▀ ▀ ▀  ▀  ▀ ▀ ▀ ▀ ▀▀▀ ▀▀▀\n");
    printf("\033[1;37m");
    printf("  [ ULTRA-HIGH-SPEED MULTI-THREADED OSINT ]\n");
    printf("\033[1;33m");
    printf("           >>> MADE BY: ARYAN RANA <<<\n");
    printf("\033[1;30m");
    printf("=============================================\033[0m\n");
}

void *worker(void *arg) {
    CURL *curl = curl_easy_init();
    if (!curl) return NULL;

    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, discard_data);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 8L);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "Mozilla/5.0 (X11; Linux x86_64) AppleWebKit/537.36");

    while (1) {
        pthread_mutex_lock(&index_lock);
        if (current_index >= total_sites) {
            pthread_mutex_unlock(&index_lock);
            break;
        }
        int idx = current_index++;
        pthread_mutex_unlock(&index_lock);

        char full_url[512];
        snprintf(full_url, sizeof(full_url), sites[idx].url, target_username);

        curl_easy_setopt(curl, CURLOPT_URL, full_url);
        CURLcode res = curl_easy_perform(curl);

        if (res == CURLE_OK) {
            long http_code = 0;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);

            if (http_code == 200) {
                pthread_mutex_lock(&print_lock);
                found_count++;
                printf("\033[1;32m[+] FOUND on %-18s -> %s\033[0m\n", sites[idx].name, full_url);
                if (output_file) {
                    fprintf(output_file, "[+] %s: %s\n", sites[idx].name, full_url);
                    fflush(output_file);
                }
                pthread_mutex_unlock(&print_lock);
            }
        }
    }

    curl_easy_cleanup(curl);
    return NULL;
}

int main() {
    print_banner();

    printf("\n\033[1;36m[+] Enter target username: \033[0m");
    scanf("%99s", target_username);

    FILE *file = fopen("sites.txt", "r");
    if (!file) {
        printf("\033[1;31m[!] Error: 'sites.txt' not found! Run 'python3 update_sites.py' first.\033[0m\n");
        return 1;
    }

    char line[512];
    while (fgets(line, sizeof(line), file) && total_sites < MAX_SITES) {
        line[strcspn(line, "\r\n")] = 0;
        if (strlen(line) == 0 || line[0] == '#') continue;

        char *saveptr;
char *name = strtok_r(line, "|", &saveptr);
char *url = strtok_r(NULL, "|", &saveptr);

        if (name && url && strstr(url, "%s") != NULL) {
            strncpy(sites[total_sites].name, name, sizeof(sites[total_sites].name) - 1);
            strncpy(sites[total_sites].url, url, sizeof(sites[total_sites].url) - 1);
            total_sites++;
        }
    }
    fclose(file);

    char out_filename[150];
    snprintf(out_filename, sizeof(out_filename), "%s_results.txt", target_username);
    output_file = fopen(out_filename, "w");

    printf("\n\033[1;33m[*] Loaded %d websites. Tracing '%s' using %d threads...\033[0m\n\n", total_sites, target_username, THREAD_COUNT);

    curl_global_init(CURL_GLOBAL_ALL);
    pthread_t threads[THREAD_COUNT];

    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_create(&threads[i], NULL, worker, NULL);
    }
    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    if (output_file) fclose(output_file);
    curl_global_cleanup();

    printf("\n\033[1;30m=============================================\033[0m\n");
    printf("\033[1;32m[*] Trace Complete! Found %d profiles.\033[0m\n", found_count);
    printf("\033[1;36m[*] Results saved to: %s\033[0m\n", out_filename);
    printf("\033[1;33m[*] Made by: Aryan Rana\033[0m\n");
    printf("\033[1;30m=============================================\033[0m\n");
    return 0;
}

#define _XOPEN_SOURCE 600

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stddef.h>
#include <stdint.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
#include <process.h>
#pragma comment(lib, "ws2_32.lib")
#else
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
typedef int SOCKET;
#define closesocket close
#define INVALID_SOCKET (-1)
#endif

#define USERS_FILE "data/users.txt"
#define MAX_USERNAME 64
#define MAX_PASSWORD 128
#define MAX_LINE 256

void remove_newline(char *str)
{
    str[strcspn(str, "\r\n")] = '\0';
}

void print_separator(void)
{
    printf("----------------------------------------\n");
}

void dump_users(void)
{
    FILE *file = fopen(USERS_FILE, "r");
    char line[MAX_LINE];

    printf("\n");
    print_separator();
    printf("USERS FILE CONTENT\n");
    print_separator();

    if (file == NULL) {
        printf("Could not open users file.\n");
        print_separator();
        return;
    }

    while (fgets(line, sizeof(line), file) != NULL)
        printf("%s", line);

    fclose(file);
    print_separator();
    printf("END OF FILE\n");
    print_separator();
}

void authenticated_area(void)
{
    printf("\n");
    print_separator();
    printf("Authentication passed.\n");
    printf("Welcome to the protected area.\n");
    print_separator();
}

void win_authenticated(void)
{
    authenticated_area();
    exit(0);
}

void win_dump_users(void)
{
    dump_users();
    exit(0);
}

int get_password_by_username(const char *username, char *password_output, int output_size)
{
    FILE *file = fopen(USERS_FILE, "r");
    char line[MAX_LINE];
    char file_username[MAX_USERNAME];
    char file_password[MAX_PASSWORD];

    if (file == NULL)
        return 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        remove_newline(line);
        if (sscanf(line, "%63[^:]:%127[^\r\n]", file_username, file_password) == 2) {
            if (strcmp(username, file_username) == 0) {
                strncpy(password_output, file_password, (size_t)output_size - 1);
                password_output[output_size - 1] = '\0';
                fclose(file);
                return 1;
            }
        }
    }

    fclose(file);
    return 0;
}

static int append_user(const char *username, const char *password)
{
    FILE *file;
    FILE *read_file;
    int last_char = '\n';

    read_file = fopen(USERS_FILE, "rb");
    if (read_file != NULL) {
        if (fseek(read_file, 0, SEEK_END) == 0) {
            long end = ftell(read_file);
            if (end > 0 && fseek(read_file, end - 1, SEEK_SET) == 0)
                last_char = fgetc(read_file);
        }
        fclose(read_file);
    }

    file = fopen(USERS_FILE, "ab");
    if (file == NULL)
        return 0;

    if (last_char != '\n' && last_char != '\r')
        fputc('\n', file);

    fprintf(file, "%s:%s\n", username, password);
    fclose(file);
    return 1;
}

void register_user(void)
{
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];
    FILE *file;

    printf("Choose username: ");
    fgets(username, sizeof(username), stdin);
    remove_newline(username);

    printf("Choose password: ");
    fgets(password, sizeof(password), stdin);
    remove_newline(password);

    if (strlen(username) == 0 || strlen(password) == 0) {
        printf("Username and password cannot be empty.\n");
        return;
    }

    if (append_user(username, password))
        printf("User registered successfully.\n");
    else
        printf("Could not register user.\n");
}

void normal_login(void)
{
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];
    char real_password[MAX_PASSWORD];

    printf("Username: ");
    fgets(username, sizeof(username), stdin);
    remove_newline(username);

    printf("Password: ");
    fgets(password, sizeof(password), stdin);
    remove_newline(password);

    if (get_password_by_username(username, real_password, sizeof(real_password)) == 0) {
        printf("Login failed.\n");
        return;
    }

    if (strcmp(password, real_password) == 0)
        authenticated_area();
    else
        printf("Login failed.\n");
}

void variable_overflow_login(void)
{
    struct LoginData {
        char password[16];
        int authenticated;
    };

    struct LoginData data;
    char user_input[256];

    memset(&data, 0, sizeof(data));
    data.authenticated = 0;

    printf("\nVariable overflow demo\n");
    printf("Before input: authenticated = %d\n", data.authenticated);
    printf("Enter password input: ");
    fgets(user_input, sizeof(user_input), stdin);
    remove_newline(user_input);

    strcpy(data.password, user_input);

    printf("After input: authenticated = %d\n", data.authenticated);
    if (data.authenticated != 0)
        authenticated_area();
    else
        printf("Access denied.\n");
}

void return_address_vulnerable(unsigned char *input, size_t input_len)
{
    char buffer[64];

    printf("\nInside vulnerable function.\n");
    printf("Local buffer address: %p\n", (void *)buffer);
    printf("Buffer size: %zu bytes\n", sizeof(buffer));
    printf("Payload size: %zu bytes\n", input_len);

    memcpy(buffer, input, input_len);
    printf("Function returned normally.\n");
}

void return_address_demo(void)
{
    unsigned char input[512];
    char payload_path[256];
    FILE *payload_file;
    size_t bytes_read;

    printf("\nReturn address overwrite demo\n");
    printf("Target function authenticated_area address: %p\n", (void *)authenticated_area);
    printf("Target function dump_users address: %p\n", (void *)dump_users);
    printf("Clean target win_authenticated address: %p\n", (void *)win_authenticated);
    printf("Clean target win_dump_users address: %p\n", (void *)win_dump_users);

    printf("Enter payload file path: ");
    fgets(payload_path, sizeof(payload_path), stdin);
    remove_newline(payload_path);

    payload_file = fopen(payload_path, "rb");
    if (payload_file == NULL) {
        printf("Could not open payload file.\n");
        return;
    }

    bytes_read = fread(input, 1, sizeof(input), payload_file);
    fclose(payload_file);
    printf("Read %zu bytes from payload file.\n", bytes_read);

    return_address_vulnerable(input, bytes_read);
}

#ifdef _WIN32
static void pause_microseconds(long microseconds)
{
    DWORD milliseconds = (DWORD)((microseconds + 999) / 1000);
    if (milliseconds == 0)
        milliseconds = 1;
    Sleep(milliseconds);
}
#else
static void pause_microseconds(long microseconds)
{
    usleep((useconds_t)microseconds);
}
#endif

int insecure_password_compare(const char *real_password, const char *guess)
{
    int i;

    for (i = 0; real_password[i] != '\0' && guess[i] != '\0'; i++) {
        if (real_password[i] != guess[i])
            return 0;
        pause_microseconds(80000);
    }

    if (real_password[i] == '\0' && guess[i] == '\0')
        return 1;

    return 0;
}

long measure_timing_check(const char *username, const char *guess, int *login_result)
{
    char real_password[MAX_PASSWORD];
    struct timespec start_time;
    struct timespec end_time;
    long elapsed_microseconds;

    if (get_password_by_username(username, real_password, sizeof(real_password)) == 0) {
        *login_result = 0;
        return 0;
    }

    clock_gettime(CLOCK_MONOTONIC, &start_time);
    *login_result = insecure_password_compare(real_password, guess);
    clock_gettime(CLOCK_MONOTONIC, &end_time);

    elapsed_microseconds =
        (end_time.tv_sec - start_time.tv_sec) * 1000000L +
        (end_time.tv_nsec - start_time.tv_nsec) / 1000L;

    return elapsed_microseconds;
}

void timing_login_demo(void)
{
    char username[MAX_USERNAME];
    char guess[MAX_PASSWORD];
    long elapsed;
    int result;

    printf("\nTiming attack vulnerable login\n");
    printf("Username: ");
    fgets(username, sizeof(username), stdin);
    remove_newline(username);

    printf("Password guess: ");
    fgets(guess, sizeof(guess), stdin);
    remove_newline(guess);

    elapsed = measure_timing_check(username, guess, &result);
    printf(result ? "Login success.\n" : "Login failed.\n");
    printf("Measured time: %ld microseconds\n", elapsed);
}

static int hex_digit(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static void url_decode(char *text)
{
    char *src = text;
    char *dst = text;

    while (*src) {
        if (*src == '+' && dst != src) {
            *dst++ = ' ';
            src++;
        } else if (*src == '%' && hex_digit(src[1]) >= 0 && hex_digit(src[2]) >= 0) {
            *dst++ = (char)((hex_digit(src[1]) << 4) | hex_digit(src[2]));
            src += 3;
        } else {
            if (dst != src)
                *dst = *src;
            dst++;
            src++;
        }
    }
    *dst = '\0';
}

static char *form_value(char *body, const char *key)
{
    size_t key_len = strlen(key);
    char *cursor = body;

    while ((cursor = strstr(cursor, key)) != NULL) {
        if (cursor == body || cursor[-1] == '&') {
            if (cursor[key_len] == '=')
                return cursor + key_len + 1;
        }
        cursor += key_len;
    }
    return NULL;
}

static void terminate_form_value(char *value)
{
    char *amp = strchr(value, '&');
    if (amp)
        *amp = '\0';
}

#ifdef _WIN32
static SOCKET http_listen_socket;
#else
static int http_listen_socket;
#endif

static void send_response(SOCKET socket_fd, int status_code, const char *status_text,
                         const char *content_type, const char *body)
{
    char header[512];
    int body_length = (int)strlen(body);
    int header_length = snprintf(header, sizeof(header),
        "HTTP/1.1 %d %s\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %d\r\n"
        "Cache-Control: no-store\r\n"
        "Connection: close\r\n"
        "\r\n",
        status_code, status_text, content_type, body_length);

    send(socket_fd, header, header_length, 0);
    send(socket_fd, body, body_length, 0);
}

static const char *find_body(char *request)
{
    char *body = strstr(request, "\r\n\r\n");
    if (body)
        return body + 4;
    return strchr(request, '\n') ? strchr(request, '\n') + 1 : "";
}

static void handle_http_request(SOCKET client_socket, char *request)
{
    char method[16] = {0};
    char path[256] = {0};
    char *body = (char *)find_body(request);

    sscanf(request, "%15s %255s", method, path);

    if (strcmp(method, "GET") == 0 && strcmp(path, "/") == 0) {
        const char *html =
            "<!doctype html><html><head><meta charset='utf-8'><title>Vulnerable Login</title></head><body>"
            "<h1>Vulnerable Login System</h1>"
            "<h2>Register</h2><form method='post' action='/register'>"
            "Username: <input name='username'><br>Password: <input name='password'><br>"
            "<button type='submit'>Register</button></form>"
            "<h2>Login</h2><form method='post' action='/login'>"
            "Username: <input name='username'><br>Password: <input name='password'><br>"
            "<button type='submit'>Login</button></form>"
            "<h2>Timing check</h2><form method='post' action='/timing'>"
            "Username: <input name='username'><br>Guess: <input name='guess'><br>"
            "<button type='submit'>Measure</button></form>"
            "<h2>Variable overflow demo</h2><form method='post' action='/variable-overflow'>"
            "Input: <input name='input'><br><button type='submit'>Submit</button></form>"
            "</body></html>";
        send_response(client_socket, 200, "OK", "text/html; charset=utf-8", html);
    } else if (strcmp(method, "POST") == 0 && strcmp(path, "/register") == 0) {
        char *username = form_value(body, "username");
        char *password = form_value(body, "password");
        if (username == NULL || password == NULL) {
            send_response(client_socket, 400, "Bad Request", "text/plain", "Missing username or password.\n");
            return;
        }
        terminate_form_value(username);
        terminate_form_value(password);
        url_decode(username);
        url_decode(password);

        if (strlen(username) == 0 || strlen(password) == 0 || strlen(username) >= MAX_USERNAME || strlen(password) >= MAX_PASSWORD) {
            send_response(client_socket, 400, "Bad Request", "text/plain", "Invalid username or password length.\n");
            return;
        }

        if (append_user(username, password))
            send_response(client_socket, 200, "OK", "text/plain", "User registered successfully.\n");
        else
            send_response(client_socket, 500, "Server Error", "text/plain", "Could not register user.\n");
    } else if (strcmp(method, "POST") == 0 && strcmp(path, "/login") == 0) {
        char *username = form_value(body, "username");
        char *password = form_value(body, "password");
        char real_password[MAX_PASSWORD];
        if (username == NULL || password == NULL) {
            send_response(client_socket, 400, "Bad Request", "text/plain", "Missing username or password.\n");
            return;
        }
        terminate_form_value(username);
        terminate_form_value(password);
        url_decode(username);
        url_decode(password);

        if (get_password_by_username(username, real_password, sizeof(real_password)) && strcmp(password, real_password) == 0)
            send_response(client_socket, 200, "OK", "text/plain", "Authentication passed.\nWelcome to the protected area.\n");
        else
            send_response(client_socket, 401, "Unauthorized", "text/plain", "Login failed.\n");
    } else if (strcmp(method, "POST") == 0 && strcmp(path, "/timing") == 0) {
        char *username = form_value(body, "username");
        char *guess = form_value(body, "guess");
        char response[128];
        int result;
        long elapsed;

        if (username == NULL || guess == NULL) {
            send_response(client_socket, 400, "Bad Request", "text/plain", "Missing username or guess.\n");
            return;
        }
        terminate_form_value(username);
        terminate_form_value(guess);
        url_decode(username);
        url_decode(guess);

        elapsed = measure_timing_check(username, guess, &result);
        snprintf(response, sizeof(response), "result=%d\ntime=%ld\n", result, elapsed);
        send_response(client_socket, 200, "OK", "text/plain", response);
    } else if (strcmp(method, "POST") == 0 && strcmp(path, "/variable-overflow") == 0) {
        struct LoginData {
            char password[16];
            int authenticated;
        };
        struct LoginData data;
        char *input = form_value(body, "input");

        if (input == NULL) {
            send_response(client_socket, 400, "Bad Request", "text/plain", "Missing input.\n");
            return;
        }
        terminate_form_value(input);
        url_decode(input);

        memset(&data, 0, sizeof(data));
        strcpy(data.password, input);
        if (data.authenticated != 0)
            send_response(client_socket, 200, "OK", "text/plain", "Authentication passed.\nAuthenticated variable changed.\n");
        else
            send_response(client_socket, 403, "Forbidden", "text/plain", "Access denied.\n");
    } else if (strcmp(method, "GET") == 0 && strcmp(path, "/dump") == 0) {
        FILE *file = fopen(USERS_FILE, "r");
        char line[MAX_LINE];
        char dump_output[8192] = {0};

        if (file == NULL) {
            send_response(client_socket, 500, "Server Error", "text/plain", "Could not open users file.\n");
            return;
        }
        while (fgets(line, sizeof(line), file) != NULL)
            strncat(dump_output, line, sizeof(dump_output) - strlen(dump_output) - 1);
        fclose(file);
        send_response(client_socket, 200, "OK", "text/plain", dump_output);
    } else {
        send_response(client_socket, 404, "Not Found", "text/plain", "404 Not Found\n");
    }
}

#ifdef _WIN32
static DWORD WINAPI http_client_thread(LPVOID parameter)
#else
static void *http_client_thread(void *parameter)
#endif
{
#ifdef _WIN32
    SOCKET client_socket = (SOCKET)(uintptr_t)parameter;
#else
    int client_socket = *(int *)parameter;
    free(parameter);
#endif
    char request[16384];
    int received = recv(client_socket, request, sizeof(request) - 1, 0);

    if (received > 0) {
        request[received] = '\0';
        handle_http_request(client_socket, request);
    }

#ifdef _WIN32
    closesocket(client_socket);
    return 0;
#else
    close(client_socket);
    return NULL;
#endif
}

static int run_http_server(int port)
{
#ifdef _WIN32
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        fprintf(stderr, "WSAStartup failed.\n");
        return 1;
    }
#endif

    http_listen_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (http_listen_socket < 0) {
        fprintf(stderr, "Could not create socket.\n");
        return 1;
    }

    struct sockaddr_in address;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_ANY);
    address.sin_port = htons((unsigned short)port);

    if (bind(http_listen_socket, (struct sockaddr *)&address, sizeof(address)) < 0) {
        fprintf(stderr, "Could not bind port %d.\n", port);
        return 1;
    }

    if (listen(http_listen_socket, 20) < 0) {
        fprintf(stderr, "Could not listen on port %d.\n", port);
        return 1;
    }

    printf("HTTP server listening on http://127.0.0.1:%d\n", port);
    printf("Endpoints: /register, /login, /timing, /variable-overflow, /dump\n");

    while (1) {
        struct sockaddr_in client_address;
#ifdef _WIN32
        int client_length = sizeof(client_address);
#else
        socklen_t client_length = sizeof(client_address);
#endif
        SOCKET client_socket = accept(http_listen_socket, (struct sockaddr *)&client_address, &client_length);
        if (client_socket < 0)
            continue;

#ifdef _WIN32
        HANDLE thread_handle = CreateThread(NULL, 0, http_client_thread, (LPVOID)(uintptr_t)client_socket, 0, NULL);
        if (thread_handle)
            CloseHandle(thread_handle);
        else
            closesocket(client_socket);
#else
        pthread_t thread;
        int *client_copy = malloc(sizeof(*client_copy));
        if (!client_copy) {
            close(client_socket);
            continue;
        }
        *client_copy = client_socket;
        if (pthread_create(&thread, NULL, http_client_thread, client_copy) == 0)
            pthread_detach(thread);
        else {
            free(client_copy);
            close(client_socket);
        }
#endif
    }
}

void print_menu(void)
{
    printf("\n");
    printf("========== Vulnerable Login System =========\n");
    printf("1. Register\n");
    printf("2. Normal login\n");
    printf("3. Variable overflow login\n");
    printf("4. Return address overwrite demo\n");
    printf("5. Timing vulnerable login\n");
    printf("6. Exit\n");
    printf("Choose option: ");
}

int handle_command_mode(int argc, char *argv[])
{
    long elapsed;
    int result;

    if (argc == 4 && strcmp(argv[1], "timing") == 0) {
        elapsed = measure_timing_check(argv[2], argv[3], &result);
        printf("result=%d\n", result);
        printf("time=%ld\n", elapsed);
        return 1;
    }

    if (argc == 2 && strcmp(argv[1], "dump") == 0) {
        dump_users();
        return 1;
    }

    return 0;
}

int main(int argc, char *argv[])
{
    int choice;
    char input_line[32];

    if (handle_command_mode(argc, argv))
        return 0;

    if (argc == 2 && strcmp(argv[1], "http") == 0)
        return run_http_server(8080);

    if (argc == 3 && strcmp(argv[1], "http") == 0)
        return run_http_server(atoi(argv[2]) > 0 ? atoi(argv[2]) : 8080);

    printf("Program loaded.\n");
    printf("authenticated_area address: %p\n", (void *)authenticated_area);
    printf("dump_users address:        %p\n", (void *)dump_users);
    printf("win_authenticated address: %p\n", (void *)win_authenticated);
    printf("win_dump_users address:    %p\n", (void *)win_dump_users);

    while (1) {
        print_menu();
        fgets(input_line, sizeof(input_line), stdin);
        choice = atoi(input_line);

        if (choice == 1)
            register_user();
        else if (choice == 2)
            normal_login();
        else if (choice == 3)
            variable_overflow_login();
        else if (choice == 4)
            return_address_demo();
        else if (choice == 5)
            timing_login_demo();
        else if (choice == 6) {
            printf("Goodbye.\n");
            break;
        } else
            printf("Invalid option.\n");
    }

    return 0;
}
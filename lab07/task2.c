#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct {
    float cpu_load;
    uint32_t ram_gb;
    uint16_t rack_id;
    char ip_address[16];
    uint8_t is_online;
} ServerNode;

void print_header(void) {
    printf("+-----+--------+-----------------+----------+----------+---------+\n");
    printf("| Idx | Стійка | IP-адреса       | CPU (%%)  | RAM (ГБ) | Статус  |\n");
    printf("+-----+--------+-----------------+----------+----------+---------+\n");
}

void print_row(size_t idx, const ServerNode *s) {
    printf("| %-3zu | %-6u | %-15s | %7.1f%% | %-8u | %-7s |\n",
           idx,
           s->rack_id,
           s->ip_address,
           s->cpu_load,
           s->ram_gb,
           s->is_online ? "ONLINE" : "OFFLINE");
}

int main(void) {
    FILE *file = fopen("database.bin", "rb");
    if (file == NULL) {
        perror("Помилка відкриття database.bin для читання");
        return 1;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        perror("Помилка позиціонування fseek");
        fclose(file);
        return 1;
    }

    long file_size = ftell(file);
    if (file_size <= 0 || file_size % (long)sizeof(ServerNode) != 0) {
        fprintf(stderr, "Помилка: некоректний розмір файлу (%ld байтів)\n", file_size);
        fclose(file);
        return 1;
    }

    size_t count = (size_t)file_size / sizeof(ServerNode);
    ServerNode *servers = (ServerNode *)malloc(count * sizeof(ServerNode));
    if (servers == NULL) {
        fprintf(stderr, "Помилка виділення оперативної пам'яті\n");
        fclose(file);
        return 1;
    }

    rewind(file);
    size_t read_count = fread(servers, sizeof(ServerNode), count, file);
    if (read_count != count) {
        fprintf(stderr, "Помилка читання: прочитано %zu з %zu записів\n", read_count, count);
        free(servers);
        servers = NULL;
        fclose(file);
        return 1;
    }

    printf("\n=== УСІ СЕРВЕРИ В БАЗІ (%zu записів, %ld байтів) ===\n", count, file_size);
    print_header();
    uint64_t total_ram = 0;
    for (size_t i = 0; i < count; i++) {
        print_row(i, &servers[i]);
        total_ram += servers[i].ram_gb;
    }
    printf("+-----+--------+-----------------+----------+----------+---------+\n");

    printf("\n=== СЕРВЕРИ З НАВАНТАЖЕННЯМ CPU > 90%% ===\n");
    print_header();
    size_t high_cpu_count = 0;
    for (size_t i = 0; i < count; i++) {
        if (servers[i].cpu_load > 90.0f) {
            print_row(i, &servers[i]);
            high_cpu_count++;
        }
    }
    printf("+-----+--------+-----------------+----------+----------+---------+\n");
    if (high_cpu_count == 0) {
        printf("Серверів із навантаженням CPU > 90%% не знайдено.\n");
    }

    double avg_ram = (double)total_ram / (double)count;
    printf("\nСередній обсяг оперативної пам'яті (RAM) по дата-центру: %.2f ГБ\n", avg_ram);

    free(servers);
    servers = NULL;
    fclose(file);
    return 0;
}

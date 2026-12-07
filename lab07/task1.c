#include <stdio.h>
#include <stdint.h>

typedef struct {
    float cpu_load;       // 4 байти
    uint32_t ram_gb;      // 4 байти
    uint16_t rack_id;     // 2 байти
    char ip_address[16];  // 16 байтів
    uint8_t is_online;    // 1 байт (+ 1 байт padding)
} ServerNode;

int main(void) {
    printf("Фізичний розмір структури ServerNode: %zu байтів\n", sizeof(ServerNode));

    ServerNode servers[] = {
        {42.5f,  64,  101, "10.0.1.12", 1},
        {94.8f,  128, 101, "10.0.1.15", 1},
        {15.2f,  32,  102, "10.0.2.10", 1},
        {98.1f,  256, 103, "10.0.3.21", 1},
        {0.0f,   64,  103, "10.0.3.22", 0},
        {91.4f,  128, 104, "10.0.4.08", 1}
    };

    size_t count = sizeof(servers) / sizeof(servers[0]);

    FILE *file = fopen("database.bin", "wb");
    if (file == NULL) {
        perror("Помилка відкриття файлу database.bin для запису");
        return 1;
    }

    size_t written = fwrite(servers, sizeof(ServerNode), count, file);
    if (written != count) {
        fprintf(stderr, "Помилка запису: записано %zu з %zu елементів\n", written, count);
        fclose(file);
        return 1;
    }

    if (fclose(file) != 0) {
        perror("Помилка закриття файлу");
        return 1;
    }

    printf("Успішно збережено %zu записів у database.bin.\n", written);
    return 0;
}

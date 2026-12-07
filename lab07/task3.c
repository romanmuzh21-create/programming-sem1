#include <stdio.h>
#include <stdint.h>

typedef struct {
    float cpu_load;
    uint32_t ram_gb;
    uint16_t rack_id;
    char ip_address[16];
    uint8_t is_online;
} ServerNode;

int main(void) {
    FILE *file = fopen("database.bin", "rb+");
    if (file == NULL) {
        perror("Помилка відкриття database.bin у режимі rb+");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    if (file_size <= 0 || file_size % (long)sizeof(ServerNode) != 0) {
        fprintf(stderr, "Некоректний файл бази даних.\n");
        fclose(file);
        return 1;
    }

    size_t count = (size_t)file_size / sizeof(ServerNode);
    int index = -1;

    printf("У базі знайдено %zu записів (індекси 0..%zu).\n", count, count - 1);
    printf("Введіть індекс запису для редагування: ");
    if (scanf("%d", &index) != 1 || index < 0 || (size_t)index >= count) {
        fprintf(stderr, "Помилка: індекс виходить за межі [0..%zu].\n", count - 1);
        fclose(file);
        return 1;
    }

    long offset = (long)index * (long)sizeof(ServerNode);
    if (fseek(file, offset, SEEK_SET) != 0) {
        perror("Помилка позиціонування fseek");
        fclose(file);
        return 1;
    }

    ServerNode target;
    if (fread(&target, sizeof(ServerNode), 1, file) != 1) {
        fprintf(stderr, "Помилка читання цільового запису.\n");
        fclose(file);
        return 1;
    }

    printf("\nПоточні дані запису [%d] (зміщення %ld байтів):\n", index, offset);
    printf("  Стійка: %u | IP: %s | CPU: %.1f%% | RAM: %u ГБ | Статус: %s\n\n",
           target.rack_id, target.ip_address, target.cpu_load,
           target.ram_gb, target.is_online ? "ONLINE" : "OFFLINE");

    unsigned int new_rack = 0;
    int new_status = 0;

    printf("Введіть новий номер стійки (uint16): ");
    scanf("%u", &new_rack);
    target.rack_id = (uint16_t)new_rack;

    printf("Введіть нову IP-адресу (без пробілів, до 15 символів): ");
    scanf("%15s", target.ip_address);

    printf("Введіть нове навантаження CPU (%%): ");
    scanf("%f", &target.cpu_load);

    printf("Введіть новий обсяг RAM (ГБ): ");
    scanf("%u", &target.ram_gb);

    printf("Введіть статус онлайн (1 - ONLINE, 0 - OFFLINE): ");
    scanf("%d", &new_status);
    target.is_online = (new_status != 0) ? 1 : 0;

    if (fseek(file, offset, SEEK_SET) != 0) {
        perror("Помилка повторного позиціонування fseek");
        fclose(file);
        return 1;
    }

    if (fwrite(&target, sizeof(ServerNode), 1, file) != 1) {
        fprintf(stderr, "Помилка перезапису запису на диск.\n");
        fclose(file);
        return 1;
    }

    fclose(file);
    printf("\nЗапис [%d] успішно оновлено без перезапису всього файлу!\n", index);
    return 0;
}

#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <foundation/runtime.h>
#include <limits.h>
#include <sqlite3.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

int sdb_office_aes_decrypt(const unsigned char *key, int key_len, const unsigned char *iv, unsigned char *data, int len);
int sdb_crypt_set_key(const char *path, const char *password);
void sdb_crypt_clear_key(const char *path);
int sdb_crypt_is_encrypted(const char *path);
int sdb_crypt_set_reserve(sqlite3 *db, int n);

static char *text_of(const fdn_string *value) {
    return strndup(value->data != NULL ? (const char *)value->data : "", value->length);
}

static void give(fdn_string *result, const char *value, size_t length) {
    fdn_string plain = {.data = value, .length = length};
    *result = foundation_runtime_string_copy(&plain);
}

void sinty_database_host_name(fdn_string *result) {
    char name[256] = "";
    if (gethostname(name, sizeof name - 1) != 0 || name[0] == '\0') {
        strcpy(name, "localhost");
    }
    give(result, name, strlen(name));
}

void sinty_database_read_link(const fdn_string *path, fdn_string *result) {
    char target[PATH_MAX];
    char *place = text_of(path);
    ssize_t length = readlink(place, target, sizeof target);
    free(place);
    give(result, target, length > 0 ? (size_t)length : 0);
}

int32_t sinty_database_set_mode(const fdn_string *path, int32_t mode) {
    char *place = text_of(path);
    int32_t code = chmod(place, (mode_t)mode);
    free(place);
    return code;
}

int64_t sinty_database_read_head(const fdn_string *path, void *target, uint64_t count) {
    char *place = text_of(path);
    int file = open(place, O_RDONLY | O_CLOEXEC);
    uint64_t done = 0;
    free(place);
    if (file < 0) {
        return 0;
    }
    while (done < count) {
        ssize_t got = read(file, (char *)target + done, count - done);
        if (got < 0 && errno == EINTR) {
            continue;
        }
        if (got <= 0) {
            break;
        }
        done += (uint64_t)got;
    }
    close(file);
    return (int64_t)done;
}

int32_t sinty_database_decrypt_aes(const void *key, int32_t key_size, const void *chain, void *data, int32_t size) {
    return sdb_office_aes_decrypt(key, key_size, chain, data, size);
}

int32_t sinty_database_crypt_set_key(const fdn_string *path, const fdn_string *password) {
    char *place = text_of(path);
    char *secret = text_of(password);
    int32_t code = sdb_crypt_set_key(place, secret);
    explicit_bzero(secret, strlen(secret));
    free(secret);
    free(place);
    return code;
}

void sinty_database_crypt_clear_key(const fdn_string *path) {
    char *place = text_of(path);
    sdb_crypt_clear_key(place);
    free(place);
}

int32_t sinty_database_crypt_is_encrypted(const fdn_string *path) {
    char *place = text_of(path);
    int32_t held = sdb_crypt_is_encrypted(place);
    free(place);
    return held;
}

int32_t sinty_database_crypt_set_reserve(uint64_t connection, int32_t count) {
    return sdb_crypt_set_reserve((sqlite3 *)(uintptr_t)connection, count);
}

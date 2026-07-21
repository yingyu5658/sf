#include "utils.h"

#include <stdlib.h>
#include <string.h>

int is_debug() {
    char* env = getenv("DEBUG");
    return env && (strcmp(env, "true") == 0 || strcmp(env, "1") == 0);
}

#pragma once

#undef strtok

namespace sjtu {

char *strtok(char * __restrict str, const char * __restrict delim) {
    static char* next_token = nullptr;
    
    if (str == nullptr) {
        str = next_token;
    }
    
    if (str == nullptr) {
        return nullptr;
    }
    
    bool is_delim[256] = {false};
    for (const char* d = delim; *d != '\0'; ++d) {
        is_delim[(unsigned char)*d] = true;
    }
    
    // Find the first character not in delim
    char* token_start = str;
    while (*token_start != '\0' && is_delim[(unsigned char)*token_start]) {
        ++token_start;
    }
    
    if (*token_start == '\0') {
        next_token = nullptr;
        return nullptr;
    }
    
    // Find the first character in delim
    char* token_end = token_start;
    while (*token_end != '\0' && !is_delim[(unsigned char)*token_end]) {
        ++token_end;
    }
    
    if (*token_end == '\0') {
        next_token = nullptr;
    } else {
        *token_end = '\0';
        next_token = token_end + 1;
    }
    
    return token_start;
}

} // namespace sjtu
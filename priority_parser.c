#include <string.h>
#include "priority_parser.h"

int parsePriority(char *headerValue) {
    char *u_pos = strstr(headerValue, "u=");
    if (u_pos != NULL) {
        int urgency = u_pos[2] - '0';
        if (urgency >= 0 && urgency <= 7) {
            return urgency;
        }
    }
    return 7; 
}
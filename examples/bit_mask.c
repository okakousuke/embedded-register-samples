#include <stdio.h>
#include "../registers.h"

int main(void) {
    uint8_t status = BUSY_FLAG | FAULT_FLAG;
    printf("status=0x%02X  equality=%d  masked=%d\n",
           (unsigned)status, status == FAULT_FLAG, has_fault(status));
    return !has_fault(status);
}

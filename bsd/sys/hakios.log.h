/*
 * A driver's log line: to the kernel's log, and the loader's, which survives the run. At most 600 bytes.
 */
#ifndef _SYS_HAKIOS_LOG_H_
#define _SYS_HAKIOS_LOG_H_

#include <sys/cdefs.h>
#include <stdint.h>

int hakios_say(const char *format, ...) __printflike(1, 2);
/* the firmware's log areas (1 secmagic, 2 pstore, 4 seclog, 8/16/32 dss); console's "fwlog" */
void hakios_fwlog_dump(uint32_t mask);
/* one PMU register through the driver's mapping (cpu9820), for the console's "pmu" */
uint32_t hakios_pmu_read(uint32_t off);
#define say hakios_say

#endif /* _SYS_HAKIOS_LOG_H_ */

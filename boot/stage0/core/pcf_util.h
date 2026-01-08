/* PCF Utility Header - Physical Constraints File Parser */
#ifndef PCF_UTIL_H
#define PCF_UTIL_H

/* Parse PCF file and populate constraint list */
int pcf_parse_file(const char *filename);

/* Lookup pin assignment for a signal */
const char *pcf_lookup_pin(const char *signal);

/* Print all constraints (for debugging) */
void pcf_print_constraints(void);

/* Free constraint memory */
void pcf_free_constraints(void);

#endif /* PCF_UTIL_H */

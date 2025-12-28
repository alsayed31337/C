#ifndef CONFIG_H_
#define CONFIG_H_

#include "hash_table.h"

hash_table* GetConfig(void);
void SetConfig(hash_table *config);
bool is_keyword_valid(char *keyword);

#endif // CONFIG_H_
#include <cstdio>
#include "schema_gen.h"
int main(){ std::printf("%.*s:%ld body=%ld tags=%zu\n", (int)kService.size(), kService.data(), kPort, kMaxBody, sizeof(kTags)/sizeof(kTags[0])); return 0; }

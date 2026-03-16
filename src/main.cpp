#include <cstddef>
#include <dlfcn.h>

typedef int (*entryPoint_t)();

int main(void)
{
    void* handles[] = {dlopen("./lib/lib1.so", RTLD_LAZY | RTLD_DEEPBIND), NULL};

    for (int i = 0; handles[i]; i++) {
        entryPoint_t func = (entryPoint_t)dlsym(handles[i], "myEntryPoint");
        func();
        dlclose(handles[i]);
    }
    return 0;
}

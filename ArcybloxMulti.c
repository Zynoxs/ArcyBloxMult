/* Projeto Mutex feito pra Windows (x64).
   Ainda falta fazer mais uma tela melhor XD */

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

static void write_message(DWORD stream, const char *message, DWORD length)
{
    DWORD written;
    WriteFile(GetStdHandle(stream), message, length, &written, NULL);
}

#define PRINT(stream, message) \
    write_message((stream), (message), (DWORD)(sizeof(message) - 1))

void mainCRTStartup(void)
{
    static char input[8];
    DWORD count;
    UINT exit_code = 1;
    HANDLE mutex = CreateMutexA(NULL, TRUE, "ROBLOX_singletonMutex");
    DWORD status = GetLastError();

    if (mutex == NULL) {
        PRINT(STD_ERROR_HANDLE, "Nao foi possivel criar o mutex.\r\n");
    } else if (status == ERROR_ALREADY_EXISTS) {
        PRINT(STD_ERROR_HANDLE, "O mutex ja existe. Feche o Roblox e outras copias do ArcybloxMulti.\r\n");
    } else {
        PRINT(STD_OUTPUT_HANDLE, "ArcybloxMulti iniciado. Mutex criado.\r\n");
        PRINT(STD_OUTPUT_HANDLE, "Mantenha esta janela aberta enquanto usar o programa XD.\r\n");
        PRINT(STD_OUTPUT_HANDLE, "OBS: O funcionamento depende da versao do Roblox, fique de olho no dc da rede.\r\n");
        exit_code = 0;
    }

    PRINT(STD_OUTPUT_HANDLE, "Pressione ENTER para encerrar...\r\n");
    ReadFile(GetStdHandle(STD_INPUT_HANDLE), input, sizeof(input), &count, NULL);

    if (mutex != NULL) {
        if (exit_code == 0) {
            ReleaseMutex(mutex);
        }
        CloseHandle(mutex);
    }

    ExitProcess(exit_code);
}

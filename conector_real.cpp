#include <windows.h>
#include <iostream>
#include <fstream>


struct SPageFilePhysics {
    int packetId;
    float gas; float brake; float fuel;
    int gear; int rpms;
    float steerAngle; float speedKmh;
};

int main() {
  
    HANDLE hMapFile = OpenFileMappingA(FILE_MAP_READ, FALSE, "Local\\acpmf_physics");
    if (hMapFile == NULL) {
        std::cout << "ERROR: Abre Assetto Corsa primero y entra a pista!" << std::endl;
        return 1;
    }

    SPageFilePhysics* physics = (SPageFilePhysics*)MapViewOfFile(hMapFile, FILE_MAP_READ, 0, 0, sizeof(SPageFilePhysics));
    
    
    std::ofstream sqlFile("AWS_REAL.sql", std::ios::app); 
    
    std::cout << "--- CONECTADO: LEYENDO DATOS DEL MOTOR ---" << std::endl;

    while (true) {
        system("cls"); 
        std::cout << "Velocidad: " << (int)physics->speedKmh << " KM/H | RPM: " << physics->rpms << std::endl;

        
        sqlFile << "INSERT INTO telemetria_assetto (timestamp_ms, coche_modelo, velocidad_kmh, rpm) VALUES (" 
                << GetTickCount() << ", 'spa', " << physics->speedKmh << ", " << physics->rpms << ");" << std::endl;

        if (GetAsyncKeyState(VK_ESCAPE)) break; 
        Sleep(100); 
    }

    UnmapViewOfFile(physics);
    CloseHandle(hMapFile);
    sqlFile.close();
    return 0;
}
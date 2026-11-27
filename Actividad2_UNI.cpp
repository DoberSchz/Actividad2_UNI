#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <iostream>
#include <iomanip>
#include <string>

#pragma comment(lib, "odbc32.lib")

bool conectarSQLServer(SQLHENV& hEnv, SQLHDBC& hDbc) {
    if (SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &hEnv) != SQL_SUCCESS) {
        return false;
    }
    SQLSetEnvAttr(hEnv, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);

    if (SQLAllocHandle(SQL_HANDLE_DBC, hEnv, &hDbc) != SQL_SUCCESS) {
        SQLFreeHandle(SQL_HANDLE_ENV, hEnv);
        return false;
    }

    SQLWCHAR connStr[] =
        L"DRIVER={ODBC Driver 17 for SQL Server};"
        L"SERVER=localhost\\SQLEXPRESS01;"
        L"DATABASE=EmpresaUNI;"
        L"Trusted_Connection=Yes;";

    SQLWCHAR outStr[1024];
    SQLSMALLINT outLen = 0;

    SQLRETURN ret = SQLDriverConnectW(
        hDbc,
        NULL,
        connStr,
        SQL_NTS,
        outStr,
        1024,
        &outLen,
        SQL_DRIVER_NOPROMPT
    );

    if (ret != SQL_SUCCESS && ret != SQL_SUCCESS_WITH_INFO) {
        SQLFreeHandle(SQL_HANDLE_DBC, hDbc);
        SQLFreeHandle(SQL_HANDLE_ENV, hEnv);
        return false;
    }
    return true;
}

void imprimirTablasVaciasConEncabezados() {
    // 1. Tabla vacia: Empleados
    std::cout << "\n--- TABLA 1: EMPLEADOS (VACIA) ---\n";
    std::cout << "+--------+--------------------------+------------+---------------+--------------------------+------------------+-----------+\n";
    std::cout << "| " << std::left << std::setw(6) << "NumEmp"
        << " | " << std::setw(24) << "Nombre ApPat ApMat"
        << " | " << std::setw(10) << "FechaNac"
        << " | " << std::setw(13) << "RFC"
        << " | " << std::setw(24) << "NombreCentro"
        << " | " << std::setw(16) << "DescPuesto"
        << " | " << std::setw(9) << "Directivo" << " |\n";
    std::cout << "+--------+--------------------------+------------+---------------+--------------------------+------------------+-----------+\n";

    // 2. Tabla vacia: Directivos
    std::cout << "\n--- TABLA 2: DIRECTIVOS (VACIA) ---\n";
    std::cout << "+--------+-----------------------+-------------------------+\n";
    std::cout << "| " << std::left << std::setw(6) << "NumEmp"
        << " | " << std::setw(21) << "CentroQueSupervisa"
        << " | " << std::setw(23) << "PrestacionCombustible" << " |\n";
    std::cout << "+--------+-----------------------+-------------------------+\n";

    // 3. Tabla vacia: Catalogo de Centros
    std::cout << "\n--- TABLA 3: CATALOGO DE CENTROS (VACIA) ---\n";
    std::cout << "+--------------+--------------------------------+------------+\n";
    std::cout << "| " << std::left << std::setw(12) << "NumeroCentro"
        << " | " << std::setw(30) << "NombreCentro"
        << " | " << std::setw(10) << "Ciudad" << " |\n";
    std::cout << "+--------------+--------------------------------+------------+\n";
}

int main() {
    SQLHENV hEnv = NULL;
    SQLHDBC hDbc = NULL;

    std::cout << "Conectando a la base de datos EmpresaUNI en SQL Server...\n";
    if (conectarSQLServer(hEnv, hDbc)) {
        std::cout << "Conexion establecida correctamente con ODBC.\n";
        imprimirTablasVaciasConEncabezados();

        SQLDisconnect(hDbc);
        SQLFreeHandle(SQL_HANDLE_DBC, hDbc);
        SQLFreeHandle(SQL_HANDLE_ENV, hEnv);
    }
    else {
        std::cout << "No se pudo conectar por ODBC. Revisa el controlador ODBC o el nombre del servidor.\n";
        imprimirTablasVaciasConEncabezados();
    }

    std::cout << "\nPresiona Enter para salir...";
    std::cin.get();
    return 0;
}
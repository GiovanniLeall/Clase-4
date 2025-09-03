#include <stdio.h>  // Para printf, perror
#include <stdlib.h> // Para exit()
#include <fcntl.h>  // Para open(), O_CREAT, O_WRONLY, O_RDONLY, etc.
#include <unistd.h> // Para write(), read(), close()
#include <string.h> // Para strlen()

int main()
{
    int fd;           // Descriptor del archivo
    char texto[200];  // Buffer para el texto del usuario
    char buffer[200]; // Buffer para leer el archivo
    ssize_t bytesEscritos, bytesLeidos;

    // 1. Pedir al usuario que ingrese el texto a guardar
    printf("Digite el texto que desea guardar en el archivo: ");
    fgets(texto, sizeof(texto), stdin); // Leer texto con espacios

    // Quitar el salto de línea '\n' que deja fgets
    texto[strcspn(texto, "\n")] = '\0';

    // 2. Crear o abrir el archivo para escritura
    fd = open("archivo_usuario.txt", O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd == -1)
    {
        perror("Error al crear el archivo");
        exit(1);
    }

    // 3. Escribir el texto en el archivo
    bytesEscritos = write(fd, texto, strlen(texto));
    if (bytesEscritos == -1)
    {
        perror("Error al escribir en el archivo");
        close(fd);
        exit(1);
    }
    printf("Texto guardado correctamente en 'archivo_usuario.txt'.\n");

    // 4. Cerrar el archivo después de escribir
    close(fd);

    // 5. Abrir nuevamente el archivo para leer
    fd = open("archivo_usuario.txt", O_RDONLY);
    if (fd == -1)
    {
        perror("Error al abrir el archivo para lectura");
        exit(1);
    }

    // 6. Leer el contenido del archivo
    bytesLeidos = read(fd, buffer, sizeof(buffer) - 1);
    if (bytesLeidos == -1)
    {
        perror("Error al leer el archivo");
        close(fd);
        exit(1);
    }

    // Aseguramos que la cadena termine en '\0'
    buffer[bytesLeidos] = '\0';

    // 7. Imprimir el contenido leído
    printf("\nContenido del archivo:\n%s\n", buffer);

    // 8. Cerrar el archivo al final
    close(fd);

    return 0;
}

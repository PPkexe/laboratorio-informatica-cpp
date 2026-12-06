# Gestión de laboratorio de informática (C++)

| | |
|---|---|
| **Estudiante** | Ehider Elian Felix Matias |
| **Matrícula** | 2026-1412 |
| **Universidad** | Universidad Central del Este (UCE) |
| **Asignatura** | Lógica de Programación |
| **Sección** | ISW-121-3 |
| **Trabajo** | Caso práctico: Gestión de laboratorio de informática (clases y objetos en C++) |
| **Fecha** | 6 de diciembre de 2026 |

## Descripción del caso

El laboratorio de informática del Centro Educativo Los Sabios controla sus computadoras en un cuaderno y a veces asigna equipos ocupados o dañados. Este programa de consola usa una clase `Computadora` para registrar los equipos y controlar su uso.

## Datos de entrada

- Cantidad de equipos a registrar (mínimo 3).
- Por cada equipo: código, marca y memoria RAM en GB (mayor que cero).
- Opciones del menú y código del equipo a trabajar.

## Proceso

1. Se registran los equipos y se guardan en un `vector<Computadora>` con `push_back()`. Todo equipo inicia disponible y sin daños.
2. En el menú se elige un equipo por su código y se puede: asignarlo, liberarlo, reportar daño, repararlo, ver su información o ver todos los equipos.
3. Cada operación valida el estado del equipo. Por ejemplo, solo se asigna si está disponible y sin daños, y solo se libera si está ocupado. Si no se puede, se muestra un mensaje claro.
4. Los atributos son privados y se accede a ellos con métodos get/set. `setMemoriaRAM()` valida que la RAM sea mayor que cero.

## Salida

Mensajes de cada operación y la lista de equipos con código, marca, RAM, estado (Disponible/Ocupado) y daño (Si/No).

## Capturas de pantalla

**Registro de equipos y menú**

<img width="1255" height="958" alt="captura1" src="https://github.com/user-attachments/assets/055a8e25-c0bf-46bc-9425-14aa3dcde742" />


**Asignar un equipo y error al asignarlo de nuevo**

<img width="1688" height="990" alt="captura2" src="https://github.com/user-attachments/assets/7d894d26-df1a-4286-b2fc-359ff2f3ccec" />


**Reporte de daño y lista final**

<img width="1212" height="924" alt="captura3" src="https://github.com/user-attachments/assets/eb9c4080-73e9-4cc6-a100-9fb9c835e485" />


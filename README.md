# PRACTICA 4 – Gestor de eventos mediante ABB

## DESCRIPCION GENERAL
Este proyecto implementa un gestor de eventos basado en un arbol binario de busqueda.
Cada nodo del arbol representa una fecha distinta y almacena una cola FIFO de eventos
asociados a ese dia. El objetivo es mantener los eventos ordenados cronologicamente
y permitir multiples eventos en una misma fecha respetando el orden de insercion.

---

## ESTRUCTURA DEL PROYECTO
- include/: definicion de los TDAs Evento y ArbolEventos
- src/: implementacion de los TDAs y del programa principal
- datos/: fichero de entrada con los eventos
- doc/: configuracion de doxygen
- build/: ficheros objeto y ejecutable

---

## FUNCIONALIDADES PRINCIPALES
- Carga de eventos desde fichero de texto
- Insercion manual de eventos
- Listado de eventos en orden cronologico (inorden)
- Conteo del numero total de eventos
- Eliminacion de un evento por fecha y descripcion
- Comprobacion del invariante del arbol
- Vaciado completo de la estructura

---

## FORMATO DEL FICHERO DE ENTRADA
Cada linea contiene: dia mes año descripcion

Se permiten:
- Lineas en blanco
- Lineas de comentario que comienzan por #

EJEMPLO:
# Eventos academicos
10 09 2025 Inicio del curso
10 09 2025 Presentacion de asignaturas

---

## COMPILACION
Desde el directorio raiz del proyecto:
```
make
```

---

## EJECUCION
```
./build/main
```

---

## DOCUMENTACION
Para generar la documentacion automaticamente:
```
make doc
```

La documentacion HTML se genera en:
```
doc/output/html/index.html
```
---

## NOTAS DE IMPLEMENTACION
- El arbol no es balanceado; su altura depende del orden de insercion.
- El invariante del ABB se comprueba mediante un recorrido recursivo.
- La liberacion de memoria se gestiona explicitamente para evitar fugas.
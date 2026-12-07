#include <iostream>
#include <string>
using namespace std;

struct Producto{
    string clave;
    string proveedor;
    string nombre;
    int cantidad;
    float precio;
};

string primerasLetras(string proveedor){

    string iniciales = "";

    for (int i = 0; i < 2; i++){
        char letra = proveedor[i];

        if (letra >= 'a' && letra <='z'){
            letra = letra - 32;
        }

        iniciales = iniciales + letra;
    }
    return iniciales;
}

string generarClave(string proveedor, int numero){
    string clave = primerasLetras(proveedor);

    char centenas = (numero / 100) + '0';
    char decenas = (numero / 10) % 10 + '0';
    char unidades = (numero % 10) + '0';

    clave = clave + centenas;
    clave = clave + decenas;
    clave = clave + unidades;

    return clave;
}

int contarLetras(string proveedor){
    int cantidad = 0;
    while(proveedor[cantidad] != '\0'){
        cantidad = cantidad + 1;
    }
    return cantidad;
}

string convertirMinusculas(string texto){
    for (int i = 0; i < contarLetras(texto); i++){
        if (texto[i] >= 'A' && texto[i] <= 'Z'){
            texto[i] = texto[i] + 32;
        }
    }
    return texto;
}

string convertirMayusculas(string texto){
    for (int i = 0; i < contarLetras(texto); i++){
        if (texto[i] >= 'a' && texto[i] <= 'z'){
            texto[i] = texto[i] - 32;
        }
    }
    return texto;
}

int esLetra(char c){
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')){
        return 1;
    }
    return 0;
}

int validarEntero(string numero){
    if (numero == "" || contarLetras(numero) > 9){
        return 0;
    }
    for (int i = 0; i < contarLetras(numero); i++){
        if (numero[i] < '0' || numero[i] > '9'){
            return 0;
        }
    }
    return 1;
}

int convertirEntero(string numero){
    int valor = 0;

    for (int i = 0; i < contarLetras(numero); i++){
        valor = valor * 10 + (numero[i] - '0');
    }

    return valor;
}

int validarPrecio(string numero){
    if (numero == ""){
        return 0;
    }
    int puntos = 0;

    for (int i = 0; i < contarLetras(numero); i++){
        if (numero[i] == '.'){
            puntos = puntos + 1;

            if (puntos > 1){
                return 0;
            }
        } else if (numero[i] < '0' || numero[i] > '9'){
            return 0;
        }
    }
    if (numero[0] == '.' || numero[contarLetras(numero)-1] == '.'){
        return 0;
    }
    return 1;
}

float convertirPrecio(string numero){
    float valor = 0;
    float decimal = 0;
    float divisor = 10;
    int punto = 0;

    for (int i = 0; i < contarLetras(numero); i++){
        if (numero[i] == '.'){
            punto = 1;
        } else if (punto == 0){
            valor = valor * 10 + (numero[i] - '0');
        } else{
            decimal = decimal + (numero[i] - '0') / divisor;
            divisor = divisor * 10;
        }
    }
    return valor + decimal;
}

void MostrarCatalogo(Producto inventario_producto[], int total){
    if (total == 0){
        cout << "Aun no hay productos registrados, almacen vacio." << "\n";

    }else{
        cout << "✿✿✿ CATALOGO DE PRODUCTOS ✿✿✿" << "\n";
        for (int i = 0; i < total; i++){
            cout << "Clave: " << inventario_producto[i].clave << "\n";
            cout << "Proveedor: " << inventario_producto[i].proveedor << "\n";
            cout << "Nombre: " << inventario_producto[i].nombre << "\n";
            cout << "Cantidad: " << inventario_producto[i].cantidad << "\n";
            cout << "Precio: " << inventario_producto[i].precio << "\n";
            cout << "-------------------------" << "\n";
        }
    }
}

void AltaProducto(Producto inventario_producto[], int &total){
    if (total >= 50){
        cout << "Lo sentimos, almacen lleno :(" << "\n";

    } else{
        cout << "✿✿✿ ALTA DE UN PRODUCTO ✿✿✿" << "\n";
        
        string proveedor;
        cout << "Proveedor:" << "\n";
        cin.ignore();
        getline(cin, proveedor);

        while (contarLetras(proveedor) < 2 || esLetra(proveedor[0]) == 0 || esLetra(proveedor[1]) == 0){
            cout << "El proveedor debe empezar con al menos 2 letras, intentalo de nuevo." << "\n";
            getline(cin, proveedor);
        }

        string nombre;
        cout << "Nombre:" << "\n";
        getline(cin, nombre);

        string entradaPrecio;
        float precio;
        cout << "Precio:" << "\n";
        cin >> entradaPrecio;
        while (validarPrecio(entradaPrecio) == 0){
            cout << "El precio no es valido, ingrese un numero positivo." << "\n";
            cin >> entradaPrecio;
        }
        precio = convertirPrecio(entradaPrecio);

        string entradaCantidad;
        int cantidad;
        cout << "Cantidad:" << "\n";
        cin >> entradaCantidad;

        while (validarEntero(entradaCantidad) == 0){
            cout << "Cantidad invalida, ingresa un numero entero positivo." << "\n";
            cin >> entradaCantidad;
        }

        cantidad = convertirEntero(entradaCantidad);

        string respuesta;
        cout << "Proveedor:" << proveedor << "\n";
        cout << "Nombre:" << nombre << "\n";
        cout << "Precio:" << precio << "\n";
        cout << "Cantidad:" << cantidad << "\n";
        cout << "Los datos son correctos? (si o no)" << "\n";
        cin >> respuesta;
        respuesta = convertirMinusculas(respuesta);

        while (respuesta != "si" && respuesta != "no"){
            cout << "Respuesta no valida, escribe si o no." << "\n";
            cin >> respuesta;
            respuesta = convertirMinusculas(respuesta);
        }

        if (respuesta == "si"){
            inventario_producto[total].clave = generarClave(proveedor, total + 1);
            inventario_producto[total].proveedor = proveedor;
            inventario_producto[total].nombre = nombre;
            inventario_producto[total].precio = precio;
            inventario_producto[total].cantidad = cantidad;

            cout << "Producto registrado exitosamente :)" << "\n";
            cout << "Clave asignada:" << inventario_producto[total].clave << "\n";
            total = total + 1;
        }
        else{
            cout << "Registro cancelado." << "\n";
        }
    }
}

void modificarProducto(Producto inventario_producto[], int total){
    if (total == 0){
        cout << "Aun no hay productos registrados en el inventario." << "\n";
        return;
    }

    cout << "✿✿✿ MODIFICAR UN PRODUCTO ✿✿✿" << "\n";
    string ClaveDelProducto;
    cout << "Clave del producto:" << "\n";
    cin >> ClaveDelProducto;

    ClaveDelProducto = convertirMayusculas(ClaveDelProducto);

    int posicionClave = -1;
    for (int i = 0; i < total; i++){
        if (inventario_producto[i].clave == ClaveDelProducto){
            posicionClave = i;
        }
    }
    if (posicionClave == -1){
        cout << "Esa clave no existe" << "\n";
    } else{
        cout << "Datos actuales:" << "\n";
        cout << "Proveedor:" << inventario_producto[posicionClave].proveedor << "\n";
        cout << "Nombre:" << inventario_producto[posicionClave].nombre << "\n";
        cout << "Cantidad:" << inventario_producto[posicionClave].cantidad << "\n";
        cout << "Precio:" << inventario_producto[posicionClave].precio << "\n";

        string proveedor;
        cout << "Proveedor:" << "\n";
        cin.ignore();
        getline(cin, proveedor);

        while (contarLetras(proveedor) < 2 || esLetra(proveedor[0]) == 0 || esLetra(proveedor[1]) == 0){
            cout << "El proveedor debe empezar con al menos 2 letras, intentalo de nuevo." << "\n";
            getline(cin, proveedor);
        }

        string nombre;
        cout << "Nombre:" << "\n";
        getline(cin, nombre);

        string entradaPrecio;
        float precio;

        cout << "Precio:" << "\n";
        cin >> entradaPrecio;

        while (validarPrecio(entradaPrecio) == 0){
            cout << "Precio invalido, ingresa un precio positivo." << "\n";
            cin >> entradaPrecio;
        }

        precio = convertirPrecio(entradaPrecio);

        string entradaCantidad;
        int cantidad;

        cout << "Cantidad:" << "\n";
        cin >> entradaCantidad;

        while (validarEntero(entradaCantidad) == 0){
            cout << "Cantidad invalida, ingresa un numero entero positivo." << "\n";
            cin >> entradaCantidad;
        }
        cantidad = convertirEntero(entradaCantidad);

        inventario_producto[posicionClave].proveedor = proveedor;
        inventario_producto[posicionClave].nombre = nombre;
        inventario_producto[posicionClave].precio = precio;
        inventario_producto[posicionClave].cantidad = cantidad;
        cout << "Producto modificado exitosamente :D" << "\n";
    }
}

void existenciaMenor(Producto inventario_producto[], int total){
    if (total == 0){
        cout << "Aun no hay productos registrados, inventario vacio." << "\n";
        return;
    }
    cout << "✿✿✿ PRODUCTOS CON EXISTENCIA MENOR ✿✿✿" << "\n";
    string entradaExistencia;
    int existencia;

    cout << "Mostrar productos con existencia menor a:" << "\n";
    cin >> entradaExistencia;

    while (validarEntero(entradaExistencia) == 0){
        cout << "Entrada invalida, ingresa un numero entero positivo." << "\n";
        cin >> entradaExistencia;
    }

    existencia = convertirEntero(entradaExistencia);
    int productosEncontrados = 0;

    for (int i = 0; i < total; i++){
        if (inventario_producto[i].cantidad < existencia){
            cout << "Clave: " << inventario_producto[i].clave << "\n";
            cout << "Proveedor: " << inventario_producto[i].proveedor << "\n";
            cout << "Nombre: " << inventario_producto[i].nombre << "\n";
            cout << "Cantidad: " << inventario_producto[i].cantidad << "\n";
            cout << "Precio: " << inventario_producto[i].precio << "\n";
            cout << "-------------------------" << "\n";
            productosEncontrados = productosEncontrados + 1;
        }
    }
    if (productosEncontrados == 0){
        cout << "No hay productos con existencia menor a la que estableciste." << "\n";
    }
}

void productosProveedor(Producto inventario_producto[], int total){
    if (total == 0){
        cout << "Aun no hay productos registrados, inventario vacio." << "\n";
        return;
    }
    cout << "*** PRODUCTOS DE DETERMINADO PROVEEDOR ***" << "\n";
    string proveedorbuscado;
    cout << "Que proveedor buscas?" << "\n";
    cin.ignore();
    getline(cin, proveedorbuscado);

    int productosDelproveedor = 0;

    for (int i = 0; i < total; i++){
        if (convertirMinusculas(inventario_producto[i].proveedor) == convertirMinusculas(proveedorbuscado)){
            cout << "Clave: " << inventario_producto[i].clave << "\n";
            cout << "Proveedor: " << inventario_producto[i].proveedor << "\n";
            cout << "Nombre: " << inventario_producto[i].nombre << "\n";
            cout << "Cantidad: " << inventario_producto[i].cantidad << "\n";
            cout << "Precio: " << inventario_producto[i].precio << "\n";
            cout << "-------------------------" << "\n";
            productosDelproveedor = productosDelproveedor + 1;
        }
    }
    if (productosDelproveedor == 0){
        cout << "Ningun producto en existencia es de ese proveedor" << "\n";
    }
}

void masCaro(Producto inventario_producto[], int total){
    if (total == 0){
        cout << "Aun no hay productos registrados, inventario vacio." << "\n";
        return;
    }
    cout << "✿✿✿ PRODUCTOS CON UN PRECIO MAYOR ✿✿✿" << "\n";
    string entradaPrecio;
    float precioDeterminado;

    cout << "Mostrar productos que cuesten mas de: " << "\n";
    cin >> entradaPrecio;

    while (validarPrecio(entradaPrecio) == 0){
        cout << "Precio invalido, ingresa un precio positivo." << "\n";
        cin >> entradaPrecio;
    }
    precioDeterminado = convertirPrecio(entradaPrecio);

    int productosmasCaros = 0;
    for (int i = 0; i < total; i++){
        if (inventario_producto[i].precio > precioDeterminado){
            cout << "Clave: " << inventario_producto[i].clave << "\n";
            cout << "Proveedor: " << inventario_producto[i].proveedor << "\n";
            cout << "Nombre: " << inventario_producto[i].nombre << "\n";
            cout << "Cantidad: " << inventario_producto[i].cantidad << "\n";
            cout << "Precio: " << inventario_producto[i].precio << "\n";
            cout << "-------------------------" << "\n";
            productosmasCaros = productosmasCaros + 1;
        }
    }
    if (productosmasCaros == 0){
        cout << "Ningun producto es mas alto al precio establecido :)" << "\n";
    }
}

int main(){
    Producto inventario_producto[50];
    int total = 0;
    int opcion;
    string entrada;

    do{
        cout << "✿✿✿ BIENVENIDOS A VIVERO DE HOJA EN HOJA ✿✿✿" << "\n";
        cout << " SELECCIONE EL MOVIMIENTO QUE QUIERE HACER :)" << "\n";
        cout << "1. Alta de producto" << "\n";
        cout << "2. Modificacion de producto" << "\n";
        cout << "3. Mostrar catalogo de productos" << "\n";
        cout << "4. Productos cuya existencia sea menor a un numero determinado por el usuario" << "\n";
        cout << "5. Productos que pertenezcan a un proveedor especifico" << "\n";
        cout << "6. Productos que cuesten mas de un precio determinado por el usuario" << "\n";
        cout << "7. Salir" << "\n";

        cin >> entrada;

        while (validarEntero(entrada) == 0 || contarLetras(entrada) != 1 || entrada[0] < '1' || entrada[0] > '7'){

            cout << "Entrada invalida, ingresa un numero del 1 al 7." << "\n";
            cin >> entrada;
        }

        opcion = convertirEntero(entrada);

        if (opcion == 1){
            AltaProducto(inventario_producto, total);
        } else if (opcion == 2){
            modificarProducto(inventario_producto, total);
        } else if (opcion == 3){
            MostrarCatalogo(inventario_producto, total);
        } else if (opcion == 4){
            existenciaMenor(inventario_producto, total);
        } else if (opcion == 5){
            productosProveedor(inventario_producto, total);
        } else if (opcion == 6){
            masCaro(inventario_producto, total);
        } else if (opcion == 7){
            cout << "✿✿✿ REGRESA PRONTO A VISITAR VIVERO DE HOJA EN HOJA ✿✿✿" << "\n";
        } else {
            cout << "Seleccion invalida." << "\n";
        }
    } while (opcion != 7);
    return 0;
}



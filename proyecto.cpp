//Proyecto: Sistema básico de gestión de productos
#include <iostream>
#include <string>
using namespace std;

int counter = 0;
int maxProducts = 100;

struct Product {
    string name;
    float price;
    int quantity;
};

Product listProduct[100] = {};

//Registrar productos
void registerProducts() {
    int quantityProducts = 0;
    int count = 1;

    cout << "¿Cuántos productos desea registrar? ";
    cin >> quantityProducts;

    int total = counter + quantityProducts;

    if (counter >= maxProducts) { //Validar que no se exceda el límite de productos
        cout << "Límite de productos alcanzado" << endl;
        return;
    }

    for (int i = counter; i < total; i++) { //Registrar productos y validar que no exceda el límite
        if (counter >= maxProducts) {
            cout << "Límite de productos alcanzado" << endl;
            break;
        }

        cout << "\nProducto " << count << endl;
        while (true) {
            cout << "Nombre: ";
            cin >> listProduct[i].name;

            if (listProduct[i].name == "") { //Validar que el nombre no esté vacío
                cout << "El nombre no puede estar vacío." << endl;
                continue;
            }
            break;
        }

        while (true) {
            cout << "Precio: ";
            cin >> listProduct[i].price;

            if (listProduct[i].price <= 0) { //Validar que el precio sea mayor a 0
                cout << "El precio debe ser mayor a 0." << endl;
            } else {
                break;
            }
        }

        while (true) {
            cout << "Cantidad: ";
            cin >> listProduct[i].quantity;

            if (listProduct[i].quantity <= 0) { //Validar que la cantidad sea mayor a 0
                cout << "La cantidad debe ser mayor a 0." << endl;
            } else {
                break;
            }
        }

        counter++;
        count++;
    }
}


//Mostrar productos
void show() {
    cout << "\n===== LISTA DE PRODUCTOS =====\n";
    cout << "Nombre          Precio          Cantidad\n";
    cout << "---------------------------------------\n";

    for (int i = 0; i < counter; i++) { //Recorrer la lista de productos y mostrarlos
        cout << listProduct[i].name << "          " << listProduct[i].price << "          " << listProduct[i].quantity << endl;
    }
}

//Métodos de ordenamiento
//Burbuja
void bubble() {
    Product array[100];

    for (int i = 0; i < counter; i++) //Copiar los productos a un arreglo auxiliar
        array[i] = listProduct[i];

    for (int i = 0; i < counter - 1; i++) { //Recorrer el arreglo y comparar los elementos
        for (int j = 0; j < counter - 1 - i; j++) {
            if (array[j].price > array[j + 1].price) {
                //Intercambiar los valores
                Product aux = array[j];
                array[j] = array[j + 1];
                array[j + 1] = aux;
            }
        }
    }

    cout << "\n===== PRODUCTOS ORDENADOS POR PRECIO CON MÉTODO BURBUJA =====\n";
    for (int i = 0; i < counter; i++) {
        cout << "Nombre: " << array[i].name << endl;
        cout << "Precio: " << array[i].price << endl;
        cout << "Cantidad: " << array[i].quantity << endl << endl;
    }
}


//Selección
void selection() {
    Product array[100];

    for (int i = 0; i < counter; i++) //Copiar los productos a un arreglo auxiliar
        array[i] = listProduct[i];

    for (int i = 0; i < counter; i++) {
        int minIndex = i;
        for (int j = i + 1; j < counter; j++) { //Buscar el índice del elemento mínimo y actualizar su posición
            if (array[j].price < array[minIndex].price) {
                minIndex = j;
            }
        }
        //Intercambiar los valores
        Product aux = array[i];
        array[i] = array[minIndex];
        array[minIndex] = aux;
    }

    cout << "\n===== PRODUCTOS ORDENADOS POR PRECIO CON MÉTODO DE SELECCIÓN =====\n";
    for (int i = 0; i < counter; i++) {
        cout << "Nombre: " << array[i].name << endl;
        cout << "Precio: " << array[i].price << endl;
        cout << "Cantidad: " << array[i].quantity << endl << endl;
    }
}


//Inserción
void insertion() {
    Product array[100];

    for (int i = 0; i < counter; i++) //Copiar los productos a un arreglo auxiliar
        array[i] = listProduct[i];

    for (int i = 1; i < counter; i++) {
        Product aux = array[i];
        int j = i - 1;

        while (j >= 0 && array[j].price > aux.price) { //Mover los elementos hacia la derecha
            array[j + 1] = array[j];
            j--;
        }

        array[j + 1] = aux;
    }

    cout << "\n===== PRODUCTOS ORDENADOS POR PRECIO CON MÉTODO DE INSERCIÓN =====\n";
    for (int i = 0; i < counter; i++) {
        cout << "Nombre: " << array[i].name << endl;
        cout << "Precio: " << array[i].price << endl;
        cout << "Cantidad: " << array[i].quantity << endl << endl;
    }
}


//Buscar producto
void findProduct() {
    string searchName;
    bool found = false;

    cout << "Ingrese el nombre a buscar: ";
    cin >> searchName;

    for (int i = 0; i < counter; i++) {
        if (listProduct[i].name == searchName) {
            cout << "\nProducto encontrado:\n";
            cout << "Nombre: " << listProduct[i].name << endl;
            cout << "Precio: " << listProduct[i].price << endl;
            cout << "Cantidad: " << listProduct[i].quantity << endl;
            found = true;
            break;
        }
    }

    if (!found) { //Si no se encuentra el producto
        cout << "No se encontró el producto" << endl;
    }
}


//Actualizar producto
void update() {
    int index = 0;
    int option = 0;

    while (true) {
        cout << "Índice del producto a actualizar: ";
        cin >> index;

        if (index < 0 || index >= counter) { //Validar que el índice esté dentro del rango
            cout << "Índice inválido" << endl;
        } else {
            break;
        }
    }

    cout << "¿Qué desea actualizar?" << endl;
    cout << "1.- Precio" << endl;
    cout <<"2.- Cantidad" << endl;
    cout << "Opción: ";
    cin >> option;

    switch (option) {
        case 1: //Actualizar precio
            while (true) {
                cout << "Nuevo precio: ";
                cin >> listProduct[index].price;
                if (listProduct[index].price > 0) break;
                cout << "El precio debe ser mayor a 0"<< endl;
            }
            break;

        case 2: //Actualizar cantidad
            while (true) {
                cout << "Nueva cantidad: ";
                cin >> listProduct[index].quantity;
                if (listProduct[index].quantity > 0) break;
                cout << "La cantidad debe ser mayor a 0" << endl;
            }
            break;
    }
}


// Reporte final
void finalReport() {
    if (counter == 0) {
        cout << "No hay productos registrados" << endl;
        return;
    }

    int totalProducts = counter;
    double totalValue = 0;
    string mostProduct = listProduct[0].name;
    int mostQuantity = listProduct[0].quantity;

    for (int i = 0; i < counter; i++) { //Calcular el valor total y encontrar el producto con mayor cantidad
        totalValue += listProduct[i].price * listProduct[i].quantity;

        if (listProduct[i].quantity > mostQuantity) { //Actualizar la información
            mostQuantity = listProduct[i].quantity;
            mostProduct = listProduct[i].name;
        }
    }

    cout << "\n===== REPORTE FINAL =====\n";
    cout << "Total de productos: " << totalProducts << endl;
    cout << "Valor total en inventario: $" << totalValue << endl;
    cout << "Producto con mayor cantidad: " << mostProduct << " (" << mostQuantity << ")" << endl;
}

int main() {
    int option = 0;

    while (true) {
        cout << "\n===== SISTEMA BÁSICO DE GESTIÓN DE PRODUCTOS =====\n";
        cout << "1. Registrar productos" << endl;
        cout << "2. Mostrar productos" << endl;
        cout << "3. Ordenar productos" << endl;
        cout << "4. Buscar producto" << endl;
        cout << "5. Actualizar producto" << endl;
        cout << "6. Generar reporte final" << endl;
        cout << "7. Salir" << endl;
        cout << "Opción: ";
        cin >> option;

        switch (option) {
            case 1: registerProducts(); 
            break;

            case 2: show(); 
            break;

            case 3: {
                int opt;
                cout << "Seleccione el método de ordenamiento:\n";
                cout << "1.- Burbuja" << endl;
                cout << "2.- Selección" << endl;
                cout << "3.- Inserción" << endl;
                cout << "Opción: ";
                cin >> opt;
                switch (opt) {
                    case 1: bubble(); 
                    break;

                    case 2: selection();
                    break;

                    case 3: insertion();
                    break;

                    default:
                        cout << "Opción inválida" << endl;
                        continue;
                }
                break;
            }

            case 4: findProduct(); 
            break;

            case 5: update(); 
            break;

            case 6: finalReport(); 
            break;

            case 7: 
            cout << "Hasta luego!" << endl;
            return 0;

            default: cout << "Opción inválida" << endl;
        }
    }

    return 0;
}
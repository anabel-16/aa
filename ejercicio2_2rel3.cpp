#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;


//Estructura de datos necesaria para resolver el problema:
struct Tarea{
    int num, beneficio, plazo_lim;


    //Función para sobrecargar el operador
    bool operator<(const Tarea& a) const{
        return beneficio > a.beneficio;
    }
};

//F_seleccion
void f_seleccion(vector<Tarea> tareas){
  sort(tareas.begin(), tareas.end());  
}

/**F_factibilidad
bool f_factibilidad(vector<Tarea> tareas, int instante_t){
    int i=0;
    while( i < tareas.size()){
        if(instante_t <=  tareas[i].plazo_lim){
            return true;
        }
        i++;
    }
    return false;
}
*/
bool f_factibilidad(int plazo, const vector<int>& horario, int& instante_asignado) {
    for (int t = plazo; t > 0; t--) { // Miramos desde el plazo hacia atrás
        if (horario[t] == 0) {       // ¿Está el hueco del momento 't' libre?
            instante_asignado = t;   // Si sí, reservamos ese momento
            return true;
        }
    }
    return false; // Si llegamos a t=0 y todo estaba ocupado, no es factible
}
//F_solucion
bool f_solucion(vector<Tarea> tareas, int n){
    return tareas.size() == n; 
}

//F_voraz
// F_voraz: Debe devolver vector<Tarea>, no bool
// Sigue el esquema: C = candidatos, S = solución, x = selección
vector<Tarea> f_voraz(vector<Tarea> C, int n) {
    // 1. S ⟵ ∅ (Conjunto solución vacío)
    vector<Tarea> S;
    
    // Necesitamos el horario para que f_factibilidad sepa qué está libre
    int max_p = 0;
    for(const auto& t : C) if(t.plazo_lim > max_p) max_p = t.plazo_lim;
    
    vector<int> horario(max_p + 1, 0); 

    // Preparamos C (f_seleccion ordena según el criterio voraz: beneficio)
    f_seleccion(C); 

    // 2. while C != ∅ and not es_solución(S)
    // Usamos un índice 'i' para simular C = C - {x}
    int i = 0;
    while (i < C.size() && !f_solucion(S, n)) {
        
        // 3. x ⟵ seleccionar(C)
        Tarea x = C[i]; 
        
        // 4. C = C - {x}
        i++; 

        // 5. if es_factible(S ⋃ {x})
        // En este problema, la factibilidad depende de encontrar un hueco en el horario
        int instante_asignado;
        if (f_factibilidad(x.plazo_lim, horario, instante_asignado)) {
            
            // 6. S ⟵ S ⋃ {x}
            horario[instante_asignado] = x.num; // Marcamos el recurso como ocupado
            S.push_back(x);
        }
    }

    // 7. if es_solución(S) return S else return None
    // Nota: En este problema, a veces la solución óptima no incluye TODAS las tareas,
    // por lo que devolvemos S si contiene al menos los elementos procesados.
    if (!S.empty()) {
        return S;
    } else {
        return {}; // Equivale al "None"
    }
}

    return S; 
}


int main(){

    vector<Tarea> tareas = {{1,50,2},{2,10,1},{3,15,2},{4,30,1}};
    int n = tareas.size();
    cout << "Ejecutando planificador de tareas..." << endl;
    vector<Tarea> seleccionadas = f_voraz(tareas, n);

    cout << "Tareas seleccionadas para el mayor beneficio: " << endl;
    for (const auto& t : seleccionadas) {
        cout << "Tarea " << t.num << " (Beneficio: " << t.beneficio << ", Plazo: " << t.plazo_lim << ")" << endl;
    }
    
    return 0;
}
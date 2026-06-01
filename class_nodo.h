#include <iostream>
#include "class_kit.h"
using namespace std;

class nodo
{
	private:
		// Dichiarazione attributi
		Kit dato;
		nodo *dx;
		nodo *sx;
	
	public:
		// -------------------Costruttori-------------------
		nodo(Kit d)
		{
			dato = d;
			dx = NULL;
			sx = NULL;
		}
		
		nodo(Kit d, nodo *pd, nodo *ps)
		{
			dato = d;
			dx = pd;
			sx = ps;
		}
		// --------------------------------------------
		
		
		// -------------------Getter-------------------
		Kit getDato()
		{
			return dato;
		}
		
		nodo *getSx()
		{
			return sx;
		}
		
		nodo *getDx()
		{
			return dx;
		}
		// --------------------------------------------
		
		
		// -------------------Setter-------------------
		void setDato(Kit d)
		{
			dato = d;
		}
		
		void setSx(nodo *ps)
		{
			sx = ps;
		}
		
		void setDx(nodo *pd)
		{
			dx = pd;
		}
		// --------------------------------------------
};
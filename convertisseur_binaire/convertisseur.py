def convertir_en_binaire(nombre):
    # Gestion de la partie entière
    partie_entiere = int(abs(nombre))
    binaire_entier = bin(partie_entiere)[2:]  # [2:] pour enlever le préfixe '0b'
    
    # Gestion de la partie décimale si c'est un nombre réel
    if isinstance(nombre, float):
        partie_decimale = abs(nombre) - partie_entiere
        if partie_decimale > 0:
            binaire_decimal = ''
            precision = 10  # Nombre de bits pour la partie décimale
            
            for _ in range(precision):
                partie_decimale *= 2
                bit = int(partie_decimale)
                binaire_decimal += str(bit)
                partie_decimale -= bit
                
            resultat = f"{'-' if nombre < 0 else ''}{binaire_entier}.{binaire_decimal}"
        else:
            resultat = f"{'-' if nombre < 0 else ''}{binaire_entier}"
    else:
        resultat = f"{'-' if nombre < 0 else ''}{binaire_entier}"
    
    return resultat

def main():
    while True:
        try:
            nombre = input("Entrez un nombre (ou 'q' pour quitter): ")
            if nombre.lower() == 'q':
                break
                
            # Conversion en float ou int selon le format
            if '.' in nombre:
                nombre = float(nombre)
            else:
                nombre = int(nombre)
                
            resultat = convertir_en_binaire(nombre)
            print(f"Le nombre {nombre} en binaire est : {resultat}")
            
        except ValueError:
            print("Erreur: Veuillez entrer un nombre valide")
        except Exception as e:
            print(f"Une erreur s'est produite: {e}")

if __name__ == "__main__":
    main()
